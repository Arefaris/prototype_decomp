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
import json
import pathlib
import re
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
# "// RTTI: engine::VariableSimRate (3 vftable slots, 0x10 bytes)", the size our own reconstruction recorded
RTTI_SIZE_RE = r"RTTI:\s*{name}\s*\([0-9]+ vftable slots?, 0x(?P<size>[0-9A-Fa-f]+) bytes\)"
FIELD_RE = re.compile(r"\*\((?P<type>[A-Za-z_][A-Za-z0-9_ ]*\*?)\*\)\(\(char\*\)this \+ (?P<offset>0x[0-9A-Fa-f]+)\)")
WIDTHS = {"char": 1, "signed char": 1, "unsigned char": 1, "short": 2, "unsigned short": 2}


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
		return None, "the neighbours in the unit are methods of different classes"
	if "<" in classBelow:
		return None, "the neighbours' class is a template instantiation"
	return classBelow, gap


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
	return int(match.group("size"), 16) if match else None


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
	skipped = collections.Counter()
	cache = {}
	declarations = {}
	byUnit = collections.defaultdict(list)

	unitAddrs = {unit: sorted(set(addrs)) for unit, addrs in perUnit.items()}
	for address, item in sorted(candidates.items()):
		if address % 4:
			skipped["misaligned start (a functions.tsv artifact)"] += 1
			continue
		if address in annotated or address in namesByAddr:
			skipped["already annotated or named"] += 1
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
		if qualified is None:
			skipped[info] += 1
			continue
		if qualified not in declarations:
			declarations[qualified] = findDeclaration(qualified, sources)
		where, reason = declarations[qualified]
		if where is None:
			skipped[reason] += 1
			continue
		classSize = classSizeFrom(sources[where[0]], qualified)
		beyond = fieldProblems(item["body"], classSize)
		if beyond:
			skipped["the body reads past the end of that class"] += 1
			continue
		byUnit[unit].append({**item, "class": qualified, "gap": info, "header": where[0], "closeIndex": where[2],
			"classSize": classSize, "name": f"Unknown{address:08X}"})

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
			f"{item['class']}::{item['name']} ({item['pattern']}: the class is the one its unit's neighbours"
			" have, the method name is a guess)")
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
