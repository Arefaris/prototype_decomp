"""Place sandbox-verified `__thiscall` micro functions as methods of the real class their unit names (0 LLM).

	python tools/automethod.py [--version PROTOPC_2025] [--report local/scratch/autoclone_unnamed_all/report.json]
	                          [--worklist local/scratch/worklist_57k/all_functions.tsv]
	                          [--max-gap 0x200] [--limit N] [--units N] [--only-unit src/...]
	                          [--workers 6] [--out-dir local/scratch/automethod] [--apply]

autocluster.py places the free (`__cdecl`) probes; a `__thiscall` one needs a class, and inventing one is out
(docs/workflow.md: a small function goes only on a class a caller, vftable, RTTI or assert names). This pass uses
the class the unit itself already names:

  1. The unit comes from the worklist's bracketed owner (the annotated addresses around it belong to one .cpp).
  2. Inside that unit, the nearest annotated function below and the nearest above must be methods of the SAME
     class - MSVC emits a translation unit's functions in source order, so the function between them is a method
     of that class too. Templates are left out (a member cannot be added to one instantiation) and so is
     zero_ctor (a function that zeroes fields and returns `this` is a constructor, not a method).
  3. That class must have exactly one declaration in src/, inside the namespace chain its qualified name spells.
  4. The declaration gets `<ret> Unknown<ADDRESS>(<params>);` in a public section, the unit gets the definition.
     A non-virtual member changes neither the layout nor the vftable, so no other function of any unit can move.
  5. The unit is compiled and the function verified like objcmp (exact size, masked bytes, checkConstants,
     checkTargets) plus reloccheck's base relocation test, and every other annotated function of the unit is
     re-checked in the same object.

Headers are edited once, before any compile, so units that share a header never race. Dry run by default: every
file is restored. --apply keeps the edits and appends symbols.txt; run `ninja`, `unitcheck --all` (a header
changed), `namecheck`, `vtcheck` and `reloccheck` after it.
"""

import argparse
import bisect
import collections
from concurrent.futures import ThreadPoolExecutor, as_completed
import csv
import json
import pathlib
import re
import struct
import sys
import time

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import autocluster  # noqa: E402
import autoclone  # noqa: E402
import autopermute  # noqa: E402
import namecheck  # noqa: E402
import objcmp  # noqa: E402
import unitcheck  # noqa: E402

PROBE_RE = re.compile(
	r"struct\s+__AutoProbe\s*\{[\s\S]*?\};\s*"
	r"(?P<ret>[A-Za-z_][A-Za-z0-9_ \*]*?)\s+__AutoProbe::Probe\((?P<params>[^)]*)\)\s*(?P<body>\{[\s\S]*\})\s*$"
)
CLASS_RE = r"(?<![A-Za-z0-9_:])(?:class|struct)\s+{name}\b\s*(?::[^;{{]*)?\{{"
SKIPPED_PATTERNS = ("zero_ctor",)
# "// RTTI: engine::VariableSimRate (3 vftable slots, 0x10 bytes)" or "(9 vftable slots, size 0x2C)"
RTTI_SIZE_RE = r"RTTI:\s*{name}\s*\([^)]*?(?:size\s+0x(?P<size1>[0-9A-Fa-f]+)|0x(?P<size2>[0-9A-Fa-f]+)\s+bytes)\)"
FIELD_RE = re.compile(r"\*\((?P<type>[A-Za-z_][A-Za-z0-9_ ]*\*?)\*\)\(\(char\*\)this \+ (?P<offset>0x[0-9A-Fa-f]+)\)")
WIDTHS = {"char": 1, "signed char": 1, "unsigned char": 1, "short": 2, "unsigned short": 2}
# "Sequencer* effect;  // +0x34": the offsets our own reconstruction of a class records
FIELD_DECL_RE = re.compile(r"^\s*(?P<decl>[A-Za-z_][^;=]*?)\s+(?P<name>[A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])?\s*;"
	r"\s*//\s*\+0x(?P<offset>[0-9A-Fa-f]+)", re.M)
DECL_WIDTHS = {"bool": 1, "char": 1, "signed char": 1, "unsigned char": 1, "short": 2, "unsigned short": 2,
	"int": 4, "unsigned int": 4, "unsigned": 4, "long": 4, "unsigned long": 4, "float": 4}


def classOfAddress(address, namesByAddr, cache):
	"""The qualified class an annotated address's symbol belongs to, or None when it is a free function."""
	if address in cache:
		return cache[address]
	result = None
	for symbol in namesByAddr.get(address, []):
		chain = autocluster.scopeComponents(symbol)
		if chain and chain[-1][:1].isupper():
			result = "::".join(chain)
		break
	cache[address] = result
	return result


def unitLocalClass(address, unitAddrs, namesByAddr, cache, maxGap):
	"""The class of the nearest annotated function below AND above inside the same unit, when they agree.

	Returns (class, gap) or (None, reason)."""
	position = bisect.bisect_left(unitAddrs, address)
	if position == 0 or position >= len(unitAddrs):
		return None, "at the edge of the unit"
	below, above = unitAddrs[position - 1], unitAddrs[position]
	gap = max(address - below, above - address)
	if gap > maxGap:
		return None, "the annotated functions of the unit around it are farther than --max-gap"
	classBelow = classOfAddress(below, namesByAddr, cache)
	classAbove = classOfAddress(above, namesByAddr, cache)
	if classBelow is None or classAbove is None:
		return None, "a neighbour in the unit is a free function"
	if classBelow != classAbove:
		return None, ("the neighbours in the unit are methods of different classes", classBelow, classAbove, gap)
	if "<" in classBelow:
		return None, "the neighbours' class is a template instantiation"
	return classBelow, gap


def declaredFields(text, openIndex, closeIndex):
	"""{offset: width} of the fields our reconstruction of that class records (width None when the type is a class)."""
	fields = {}
	for match in FIELD_DECL_RE.finditer(text, openIndex, closeIndex):
		declaration = " ".join(match.group("decl").split())
		if declaration.startswith(("virtual", "static", "typedef", "friend", "return")):
			continue
		width = 4 if declaration.endswith("*") else DECL_WIDTHS.get(declaration.replace("const ", "").strip())
		fields[int(match.group("offset"), 16)] = width
	return fields


def fieldAccesses(body):
	"""[(offset, width)] the body reads or writes on `this`."""
	return [(int(m.group("offset"), 16), WIDTHS.get(m.group("type").strip(), 4)) for m in FIELD_RE.finditer(body)]


def touchedOffsets(classes, ctx, namesByAddr, annotated, cache):
	"""{class: {(offset, width)}} the already matched methods of each class touch in the original's own code."""
	import autosynth
	from capstone import Cs, CS_ARCH_X86, CS_MODE_32
	wanted = set(classes)
	methods = collections.defaultdict(list)
	for address in annotated:
		qualified = classOfAddress(address, namesByAddr, cache)
		if qualified in wanted:
			methods[qualified].append(address)
	disassembler = Cs(CS_ARCH_X86, CS_MODE_32)
	result = {}
	for qualified, addresses in methods.items():
		offsets = set()
		for address in addresses:
			size = ctx.sizes.get(address, 0)
			start = address - ctx.base
			if size <= 0 or size > 8192 or not (0 <= start <= len(ctx.image) - size):
				continue
			instructions = list(disassembler.disasm(bytes(ctx.image[start:start + size]), address))
			for offset, width, isFloat, kind in autosynth.extractFieldAccesses(instructions):
				offsets.add((offset, width))
		result[qualified] = offsets
	return result


def classEvidence(accesses, fields, classSize, touched):
	"""What a class says about the fields a body touches.

	"excluded": the access is past the end of the class, so it cannot be this one. "declared": our reconstruction
	records a field of that width exactly there. "conflict": it records a field there of ANOTHER width.
	"seen": the class's own matched methods touch that offset and width. "silent": the class has field knowledge
	(declared fields, or methods that touch fields) and none of it covers this offset. "unknown": we know nothing
	about its fields, which is not evidence of absence."""
	if classSize is not None and any(offset + width > classSize for offset, width in accesses):
		return "excluded"
	if fields and all(fields.get(offset) == width for offset, width in accesses):
		return "declared"
	if fields and all(offset in fields and fields[offset] is not None for offset, width in accesses) and any(
		fields[offset] != width for offset, width in accesses):
		return "conflict"
	if touched and all((offset, width) in touched for offset, width in accesses):
		return "seen"
	if fields or touched:
		return "silent"
	return "unknown"


def decideBoundary(evidence):
	"""The one class of a pair the evidence picks, with the reason, or (None, None).

	Real evidence on BOTH sides is the bar: one class must record the field, the other must be ruled out. "The
	other class says nothing" is not evidence, which is why a lone positive decides nothing (an access at +0x0
	would otherwise "decide" every pair)."""
	for qualified, verdict in evidence.items():
		others = [v for q, v in evidence.items() if q != qualified]
		if len(others) != 1:
			continue
		other = others[0]
		if verdict == "declared" and other in ("excluded", "conflict"):
			return qualified, "our reconstruction declares that field and the other class cannot hold it"
		if verdict == "seen" and other == "excluded":
			return qualified, "its own matched methods touch that field and the other class is too small"
	return None, None


def classBodyEnd(text, openIndex):
	"""The index of the `}` closing the class body that opens at openIndex (comments and literals skipped)."""
	depth = 0
	for match in autoclone._CPP_SKIP_RE.finditer(text, openIndex):
		char = match.group(1)
		if char == "{":
			depth += 1
		elif char == "}":
			depth -= 1
			if depth == 0:
				return match.start()
	return -1


def namespaceSpans(text, chain):
	"""[(start, end)] of the innermost blocks of `namespace a { namespace b { ... } }` in text."""
	spans = [(0, len(text))]
	for name in chain:
		nested = []
		for start, end in spans:
			# past the opening brace: _findNamespaceBlocks counts braces from `start`, and the block's own
			# would make everything inside it one level too deep to match
			nested.extend((openIndex + 1, closeIndex)
				for openIndex, closeIndex in autoclone._findNamespaceBlocks(text, start, end, name))
		if not nested:
			return []
		spans = nested
	return spans


def findDeclaration(qualified, sources):
	"""(path, openIndex, closeIndex) of the one declaration of a qualified class, or (None, reason)."""
	parts = qualified.split("::")
	name, chain = parts[-1], parts[:-1]
	pattern = re.compile(CLASS_RE.format(name=re.escape(name)))
	hits = []
	for path, text in sources.items():
		matches = list(pattern.finditer(text))
		if not matches:
			continue
		spans = namespaceSpans(text, chain) if chain else [(0, len(text))]
		for match in matches:
			openIndex = match.end() - 1
			if not any(start <= openIndex < end for start, end in spans):
				continue  # a class of the same name under another scope
			closeIndex = classBodyEnd(text, openIndex)
			if closeIndex > 0:
				hits.append((path, openIndex, closeIndex))
	if not hits:
		return None, "no declaration of the class in src/ under that namespace"
	if len(hits) > 1:
		return None, f"the class is declared {len(hits)} times in src/"
	return hits[0], ""


def classSizeFrom(text, qualified):
	"""The size our RTTI comment records for a class, or None."""
	match = re.search(RTTI_SIZE_RE.format(name=re.escape(qualified)), text)
	return int(match.group("size1") or match.group("size2"), 16) if match else None


def loadVftableSlots(image, base, version="PROTOPC_2025"):
	"""Set of function addresses referenced by any RTTI vftable slot in config/<version>/rtti.tsv."""
	path = ROOT / "config" / version / "rtti.tsv"
	if not path.exists() or image is None or base is None:
		return set()
	slots = set()
	with path.open(encoding="utf-8", newline="") as handle:
		for row in csv.DictReader(handle, delimiter="\t"):
			table = int(row["vftable"], 16)
			count = int(row["slots"])
			for idx in range(count):
				at = table + 4 * idx - base
				if not (0 <= at <= len(image) - 4):
					continue
				target = struct.unpack_from("<I", image, at)[0]
				if target:
					slots.add(objcmp.followThunks(image, base, target))
	return slots


def fieldProblems(body, classSize):
	"""The field accesses of a body that reach past the end of the class: the class cannot be the right one."""
	if classSize is None:
		return []
	problems = []
	for match in FIELD_RE.finditer(body):
		width = WIDTHS.get(match.group("type").strip(), 4)
		offset = int(match.group("offset"), 16)
		if offset + width > classSize:
			problems.append(f"reads {width} byte(s) at +0x{offset:X} of a class of 0x{classSize:X} bytes")
	return problems


def declarationLine(retType, name, params, indent):
	return f"{indent}{retType} {name}({params});"


def insertDeclaration(text, closeIndex, lines):
	"""Put a public section holding `lines` right before the class body's closing brace."""
	lineStart = text.rfind("\n", 0, closeIndex) + 1
	indent = text[lineStart:closeIndex]
	if indent.strip() != "":
		indent = ""  # the closing brace shares its line with code: keep the members at the class's own level
	inner = indent + "\t"
	block = ("\n" + indent + "public:\n" + "\n".join(inner + line for line in lines) + "\n")
	return text[:lineStart] + block + text[lineStart:]


def definitionBlock(address, retType, className, name, params, body, indent):
	"""`// FUNCTION: ENGINE 0x...` plus the out-of-line definition, Allman braces, tabs."""
	inner = body.strip()
	if inner.startswith("{"):
		inner = inner[1:]
	if inner.endswith("}"):
		inner = inner[:-1]
	inner = inner.strip()
	pad = "\t" * indent
	lines = [f"{pad}// FUNCTION: ENGINE 0x{address:08X}", f"{pad}{retType} {className}::{name}({params})", pad + "{"]
	if inner:
		lines.append(pad + "\t" + inner)
	lines.append(pad + "}")
	return "\n".join(lines)


def loadCandidates(reportPath, patterns=None):
	"""The sandbox's byte-identical `__thiscall` probes, as {address: {...}}."""
	report = json.loads(pathlib.Path(reportPath).read_text(encoding="utf-8"))
	candidates = {}
	for row in report.get("results", []):
		if row.get("status") != "exact_bytes_100" or row.get("callingConv") != "__thiscall":
			continue
		if row.get("pattern") in SKIPPED_PATTERNS or (patterns and row.get("pattern") not in patterns):
			continue
		match = PROBE_RE.match((row.get("body") or "").strip())
		if not match:
			continue
		candidates[int(row["address"], 16)] = {
			"address": int(row["address"], 16),
			"size": int(row["size"]),
			"pattern": row.get("pattern") or "",
			"retType": match.group("ret").strip(),
			"params": match.group("params").strip(),
			"body": match.group("body"),
		}
	return candidates


def plan(args, ctx, namesByAddr, sources):
	"""[(unit, [placement, ...])] plus the counters of everything left out."""
	candidates = loadCandidates(args.report)
	owners = autocluster.loadOwners(args.worklist, {"bracketed"})
	annotated, perUnit = autocluster.annotatedAddresses()
	vftSlots = (loadVftableSlots(ctx.image, ctx.base, args.version)
		if hasattr(ctx, "image") and hasattr(ctx, "base") else set())
	skipped = collections.Counter()
	cache = {}
	declarations = {}
	byUnit = collections.defaultdict(list)
	boundary = []

	def profile(qualified):
		"""((path, open, close), {offset: width}, classSize) of a class, or (None, reason, None)."""
		if qualified not in declarations:
			where, reason = findDeclaration(qualified, sources)
			if where is None:
				declarations[qualified] = (None, reason, None)
			else:
				text = sources[where[0]]
				declarations[qualified] = (where, declaredFields(text, where[1], where[2]),
					classSizeFrom(text, qualified))
		return declarations[qualified]

	def place(address, item, unit, qualified, note):
		where, fields, classSize = profile(qualified)
		if where is None:
			skipped[fields] += 1
			return False
		if fieldProblems(item["body"], classSize):
			skipped["the body reads past the end of that class"] += 1
			return False
		byUnit[unit].append({**item, "class": qualified, "header": where[0], "closeIndex": where[2],
			"classSize": classSize, "note": note, "name": f"Unknown{address:08X}"})
		return True

	unitAddrs = {unit: sorted(set(addrs)) for unit, addrs in perUnit.items()}
	for address, item in sorted(candidates.items()):
		if address % 4:
			skipped["misaligned start (a functions.tsv artifact)"] += 1
			continue
		if address in annotated or address in namesByAddr:
			skipped["already annotated or named"] += 1
			continue
		if address in vftSlots:
			skipped["virtual method (sits in an RTTI vftable)"] += 1
			continue
		if address not in owners:
			skipped["no bracketed owner unit"] += 1
			continue
		unit = owners[address][0]
		if args.only_unit and unit != args.only_unit:
			continue
		if ctx.sizes.get(address, item["size"]) != item["size"]:
			skipped["size disagrees with symbols.txt"] += 1
			continue
		qualified, info = unitLocalClass(address, unitAddrs.get(unit, []), namesByAddr, cache, args.max_gap)
		if qualified is not None:
			place(address, item, unit, qualified, "the class is the one its unit's neighbours have")
			continue
		if isinstance(info, tuple):
			if args.boundary:
				boundary.append((address, item, unit, info[1], info[2]))
			else:
				skipped[info[0]] += 1
			continue
		skipped[info] += 1

	if boundary:
		# The function sits between two classes of the unit. The fields it touches decide, but only when both
		# sides say something: one class records the field, the other is ruled out. Such functions come in runs
		# between the same two classes; a run whose decided members agree carries the rest of the run with it.
		classes = {qualified for _, _, _, below, above in boundary for qualified in (below, above)}
		touched = touchedOffsets(classes, ctx, namesByAddr, annotated, cache)
		runs = collections.defaultdict(list)
		for address, item, unit, below, above in boundary:
			runs[(unit, below, above)].append((address, item))
		for (unit, below, above), members in runs.items():
			decisions = {}
			for address, item in members:
				accesses = fieldAccesses(item["body"])
				if not accesses:
					continue
				evidence = {}
				for qualified in (below, above):
					where, fields, classSize = profile(qualified)
					evidence[qualified] = classEvidence(accesses, fields if where else None, classSize,
						touched.get(qualified, set()))
				chosen, reason = decideBoundary(evidence)
				if chosen is not None:
					decisions[address] = (chosen, reason)
			agreed = {chosen for chosen, _ in decisions.values()}
			if len(agreed) != 1:
				skipped["between two classes of the unit and the fields decide neither" if not agreed
					else "between two classes of the unit and its own functions disagree"] += len(members)
				continue
			qualified = agreed.pop()
			for address, item in members:
				if address in decisions:
					place(address, item, unit, qualified, f"between two classes of the unit, {decisions[address][1]}")
				else:
					place(address, item, unit, qualified,
						"between two classes of the unit, in a run of them its decided members place")

	units = sorted(byUnit.items(), key=lambda kv: -len(kv[1]))
	if args.units > 0:
		units = units[:args.units]
	if args.limit > 0:
		trimmed, budget = [], args.limit
		for unit, items in units:
			if budget <= 0:
				break
			trimmed.append((unit, items[:budget]))
			budget -= len(trimmed[-1][1])
		units = trimmed
	return units, skipped


def applyEdits(units, originals):
	"""Write every header and unit edit. originals keeps each file's text as it was."""
	byHeader = collections.defaultdict(list)
	for unit, items in units:
		for item in items:
			byHeader[item["header"]].append(item)
	for header, items in byHeader.items():
		path = ROOT / header
		text = originals.setdefault(header, autocluster.readSource(path))
		byClose = collections.defaultdict(list)
		for item in items:
			byClose[item["closeIndex"]].append(item)
		# The last class body first, so the indices of the earlier ones stay valid
		for closeIndex in sorted(byClose, reverse=True):
			lines = [declarationLine(i["retType"].replace("__AutoProbe", i["class"]), i["name"], i["params"], "")
				for i in sorted(byClose[closeIndex], key=lambda i: i["address"])]
			text = insertDeclaration(text, closeIndex, lines)
		autocluster.writeSource(path, text)
	for unit, items in units:
		path = ROOT / unit
		text = originals.setdefault(unit, autocluster.readSource(path))
		for item in sorted(items, key=lambda i: i["address"]):
			namespace = "::".join(item["class"].split("::")[:-1])
			depth = len([p for p in namespace.split("::") if p])
			block = definitionBlock(item["address"], item["retType"].replace("__AutoProbe", item["class"]),
				item["class"].split("::")[-1], item["name"], item["params"], item["body"], depth)
			text = autoclone.insertIntoUnit(text, namespace, block)
		autocluster.writeSource(path, text)


def verifyUnit(unit, items, ctx, namesByAddr, relocated, tempRoot):
	"""Compile one unit and verify its new methods and every function it already matched."""
	started = time.time()
	path = ROOT / unit
	objPath = tempRoot / (unit.replace("/", "_") + ".obj")
	result = {"unit": unit, "requested": len(items), "accepted": [], "rejected": [], "error": "", "rechecked": 0,
		"elapsed": 0.0}
	ok, error = autocluster.compileUnit(path, objPath, ctx)
	if not ok:
		result["error"] = error
		result["elapsed"] = time.time() - started
		return result
	try:
		coff = objcmp.Coff(objPath)
		defined = {n for n, v, s, st in coff.symbols if s > 0 and coff.sections[s - 1]["name"].startswith(".text")}
		for item in items:
			symbol = next((n for n in defined if item["name"] in n), None)
			if symbol is None:
				result["rejected"].append({**_brief(item), "reason": "no COMDAT symbol emitted"})
				continue
			good, reason = autocluster.verifyNewFunction(coff, symbol, item["address"], item["size"], ctx, relocated)
			if good:
				result["accepted"].append({**item, "symbol": symbol})
			else:
				result["rejected"].append({**_brief(item), "reason": reason})
		broken, rechecked = autocluster.regressions(coff, autocluster.readSource(path),
			{i["address"] for i in items}, namesByAddr, ctx)
		result["rechecked"] = rechecked
		if broken:
			result["error"] = (f"{len(broken)} already matching function(s) regressed, e.g. 0x{broken[0][0]:08X}"
				f" {broken[0][1]} at {broken[0][2]:.1%}")
			result["rejected"].extend({**_brief(i), "reason": "the unit regressed"} for i in result["accepted"])
			result["accepted"] = []
	finally:
		if objPath.exists():
			objPath.unlink()
	result["elapsed"] = time.time() - started
	return result


def _brief(item):
	return {"address": f"0x{item['address']:08X}", "size": item["size"], "pattern": item["pattern"],
		"class": item["class"]}


def appendSymbols(accepted, version):
	lines = []
	for item in sorted(accepted, key=lambda i: i["address"]):
		lines.append(f"{item['symbol']} = 0x{item['address']:08X} ; function size:0x{item['size']:X} | "
			f"{item['class']}::{item['name']} ({item['pattern']}: {item['note']}, the method name is a guess)")
	path = ROOT / "config" / version / "symbols.txt"
	text = path.read_text(encoding="utf-8")
	if text and not text.endswith("\n"):
		text += "\n"
	path.write_text(text + "\n".join(lines) + "\n", encoding="utf-8", newline="\n")
	return len(lines)


def main():
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--report", default=str(ROOT / "local" / "scratch" / "autoclone_unnamed_all" / "report.json"))
	parser.add_argument("--worklist", default=str(ROOT / "local" / "scratch" / "worklist_57k" / "all_functions.tsv"))
	parser.add_argument("--max-gap", type=lambda s: int(s, 0), default=0x200,
		help="how far the annotated neighbours of the unit may be (default 0x200)")
	parser.add_argument("--limit", type=int, default=0)
	parser.add_argument("--units", type=int, default=0)
	parser.add_argument("--only-unit", default="")
	parser.add_argument("--workers", type=int, default=6)
	parser.add_argument("--out-dir", default=str(ROOT / "local" / "scratch" / "automethod"))
	parser.add_argument("--boundary", action="store_true",
		help="also place functions between two classes of the unit, when the fields they touch decide which")
	parser.add_argument("--plan-only", action="store_true", help="print what would be placed and stop")
	parser.add_argument("--apply", action="store_true")
	args = parser.parse_args()

	started = time.time()
	outDir = pathlib.Path(args.out_dir)
	tempRoot = outDir / "obj"
	for directory in (outDir, tempRoot):
		directory.mkdir(parents=True, exist_ok=True)

	ctx = autopermute.Context(args.version)
	namesByAddr = unitcheck.namesByAddress(args.version)
	relocated = autocluster.loadBaseRelocations(ctx.pe, ctx.base)
	sources = {}
	for path in sorted(list((ROOT / "src").rglob("*.h")) + list((ROOT / "src").rglob("*.cpp"))):
		sources[path.relative_to(ROOT).as_posix()] = path.read_text(encoding="utf-8", errors="replace")

	units, skipped = plan(args, ctx, namesByAddr, sources)
	total = sum(len(items) for _, items in units)
	headers = {i["header"] for _, items in units for i in items}
	print(f"{total} methods to place on {len({i['class'] for _, items in units for i in items})} classes in "
		f"{len(units)} unit(s), {len(headers)} header(s){' [APPLY]' if args.apply else ' [dry run]'}", flush=True)
	for reason, count in skipped.most_common():
		print(f"  skipped {count:5d}: {reason}")
	if not units or args.plan_only:
		return

	originals = {}
	results = []
	accepted = []
	try:
		applyEdits(units, originals)
		done = 0
		with ThreadPoolExecutor(max_workers=max(args.workers, 1)) as pool:
			futures = {pool.submit(verifyUnit, unit, items, ctx, namesByAddr, relocated, tempRoot): unit
				for unit, items in units}
			for future in as_completed(futures):
				try:
					result = future.result()
				except Exception as exc:
					result = {"unit": futures[future], "requested": 0, "accepted": [], "rejected": [],
						"error": f"{type(exc).__name__}: {exc}", "rechecked": 0, "elapsed": 0.0}
				results.append(result)
				done += 1
				mark = "ok  " if result["accepted"] and not result["error"] else "----"
				print(f"  [{done}/{len(units)}] {mark} {len(result['accepted']):3d}/{result['requested']:3d} "
					f"{result['unit']} ({result['elapsed']:.1f}s)"
					f"{(' ' + result['error']) if result['error'] else ''}", flush=True)

		accepted = [item for result in results for item in result["accepted"]]
		rejectedAddrs = {int(r["address"], 16) for result in results for r in result["rejected"]}
		if args.apply and rejectedAddrs:
			# Re-edit from the originals with only the accepted functions, so nothing unverified stays behind
			for relPath, text in originals.items():
				autocluster.writeSource(ROOT / relPath, text)
			keep = [(unit, [i for i in items if i["address"] not in rejectedAddrs]) for unit, items in units]
			applyEdits([(u, i) for u, i in keep if i], {})
	finally:
		if not args.apply:
			for relPath, text in originals.items():
				autocluster.writeSource(ROOT / relPath, text)

	written = appendSymbols(accepted, args.version) if (args.apply and accepted) else 0
	rejected = collections.Counter(r["reason"].split(":")[0][:70] for result in results for r in result["rejected"])
	report = {
		"apply": args.apply, "requested": total, "accepted": len(accepted), "units": len(units),
		"headers": sorted(headers), "symbolsWritten": written, "rejected": dict(rejected), "skipped": dict(skipped),
		"results": [{k: v for k, v in r.items() if k != "accepted"} | {"accepted": [
			{"address": f"0x{i['address']:08X}", "symbol": i["symbol"], "class": i["class"], "size": i["size"],
				"pattern": i["pattern"], "header": i["header"]} for i in r["accepted"]]} for r in results],
	}
	(outDir / "report.json").write_text(json.dumps(report, indent=1), encoding="utf-8", newline="\n")
	print(f"\nSummary ({time.time() - started:.1f}s, 0 LLM calls):")
	print(f"  placed:    {len(accepted)} / {total} on {len({i['class'] for i in accepted})} class(es)")
	print(f"  rechecked: {sum(r['rechecked'] for r in results)} already matching function(s) of those units")
	print(f"  rejected:  {dict(rejected)}")
	print(f"  symbols:   {written} appended")
	print(f"  report:    {(outDir / 'report.json').as_posix()}")
	if args.apply:
		print("Now: ninja; python tools/unitcheck.py --all (a header changed); namecheck; vtcheck; reloccheck")
	else:
		print("Dry run: every file was restored.")


if __name__ == "__main__":
	main()
