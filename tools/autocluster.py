"""Place sandbox-verified micro functions into the .cpp their address brackets and map them in symbols.txt (0 LLM).

	python tools/autocluster.py [--version PROTOPC_2025] [--report local/scratch/autoclone_unnamed_all/report.json]
	                           [--worklist local/scratch/worklist_57k/all_functions.tsv]
	                           [--patterns empty_void,const_zero,const_int,const_float,vec_size]
	                           [--conv __cdecl] [--owner-conf bracketed] [--limit N] [--units N]
	                           [--workers 6] [--out-dir local/scratch/autocluster] [--apply]

tools/autoclone.py --unnamed-sandbox proves in an isolated temp directory that a tiny body (an empty function, a
constant return, a field accessor) compiles to the original's bytes, but it never writes anything: the function has
no name in symbols.txt and no owning translation unit. This pass closes both gaps for the free (`__cdecl`) ones:

  1. Owner: the .cpp whose annotated addresses bracket the function (the nearest annotated address below and above
     belong to the same unit, no more than 0x4000 apart) - inside one MSVC translation unit the linker keeps the
     functions together, so a bracketed address is almost certainly that unit's.
  2. Namespace: the namespace chain of the annotated neighbours' own symbols, kept only when the unit really opens
     that chain.
  3. Name: `Unknown<ADDRESS>`, the repository's convention for a function the binary does not name.
  4. Mangling: never spelled by hand - the unit is compiled with the function in it and the decorated name is read
     back out of the object, so symbols.txt holds exactly what cl.exe emits (tools/namecheck.py stays clean).

Every function is verified like tools/objcmp.py (exact size, masked bytes, checkConstants, checkTargets) AND
against the original's base relocations: where the engine relocates a word our object must relocate it too, so a
function that returns a hard-coded address (`mov eax, 0x10D902E5`) is rejected instead of counted as a match. Every
other annotated function of the unit is re-checked in the same object, so an inlining regression reverts the unit.

Dry-run by default: the unit is restored after the check. --apply keeps the insertions and appends symbols.txt.
"""

import argparse
import bisect
import collections
from concurrent.futures import ThreadPoolExecutor, as_completed
import csv
import json
import pathlib
import re
import subprocess
import sys
import time

import pefile

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import autoclone  # noqa: E402
import autopermute  # noqa: E402
import build  # noqa: E402
import namecheck  # noqa: E402
import objcmp  # noqa: E402
import unitcheck  # noqa: E402

ANNOTATION_RE = re.compile(r"//\s*FUNCTION:\s*ENGINE\s+(0x[0-9A-Fa-f]+)")
PROBE_RE = re.compile(
	r"^(?P<ret>[A-Za-z_][A-Za-z0-9_ \*]*?)\s+__cdecl\s+AutoProbe\((?P<params>[^)]*)\)\s*(?P<body>\{[\s\S]*\})\s*$"
)
# A mangled name's scope components: "?Name@Class@ns@@QAE..." -> ["Name", "Class", "ns"]
SCOPE_RE = re.compile(r"^\?{1,2}([A-Za-z0-9_]+(?:@[A-Za-z0-9_]+)*)@@")
IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
TOP_NAMESPACE_RE = re.compile(r"(?m)^namespace\s+([A-Za-z_][A-Za-z0-9_]*)\s*$")
SAFE_PATTERNS = ("empty_void", "const_zero", "const_int", "const_float", "vec_size")


def loadBaseRelocations(pe, base):
	"""The sorted virtual addresses the image relocates (a word of code or data that holds an address)."""
	relocated = set()
	pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_BASERELOC"]])
	for block in getattr(pe, "DIRECTORY_ENTRY_BASERELOC", []):
		for entry in block.entries:
			if entry.type:
				relocated.add(entry.rva + base)
	return sorted(relocated)


def relocationProblems(coff, symbol, address, size, relocated):
	"""Where the engine relocates a word inside the function our object must relocate it too.

	A literal that happens to spell an engine address (`return 282678117;` for `mov eax, 0x10D902E5`) compares byte
	for byte but carries no relocation, so it breaks as soon as the image is loaded anywhere else. Returns a list of
	mismatch descriptions."""
	ours = set()
	for offset, _, kind in coff.relocations(symbol):
		if kind in (0x06, 0x14) and offset >= 0:
			ours.update(range(offset, offset + 4))
	problems = []
	start = bisect.bisect_left(relocated, address)
	for va in relocated[start:bisect.bisect_left(relocated, address + size)]:
		if (va - address) not in ours:
			problems.append(f"+0x{va - address:X}: the engine relocates this word, our object does not"
				" (a hard-coded address, not a value)")
	return problems


def splitTopLevel(text, separator):
	"""Split on `separator` outside template arguments: "om::Meta<a::b>::Get" -> ["om", "Meta<a::b>", "Get"]."""
	parts = []
	depth = 0
	at = 0
	i = 0
	while i < len(text):
		char = text[i]
		if char == "<":
			depth += 1
		elif char == ">":
			depth -= 1
		elif depth == 0 and text.startswith(separator, i):
			parts.append(text[at:i])
			i += len(separator)
			at = i
			continue
		i += 1
	parts.append(text[at:])
	return parts


def scopeComponents(symbol):
	"""["ns", "Class"] (outermost first) of a mangled name: the scopes it is declared in, the function name left out.

	dbghelp undecorates the name, which handles templates and back references the mangling is full of; the leading
	plain-identifier components are the candidate namespaces (a template instantiation is a class, and so is
	everything nested in it)."""
	try:
		text = namecheck.undecorate(symbol)
	except (AttributeError, OSError):
		text = symbol  # no dbghelp (not Windows): fall back to the plain-name path below
	if "::" not in text:
		match = SCOPE_RE.match(symbol)
		if not match:
			return None
		parts = match.group(1).split("@")[1:]
		return list(reversed(parts)) if parts and all(IDENT_RE.match(p) for p in parts) else None
	depth = 0
	cut = len(text)
	for i, char in enumerate(text):
		if char == "<":
			depth += 1
		elif char == ">":
			depth -= 1
		elif char == "(" and depth == 0:
			cut = i
			break
	head = text[:cut].strip()
	tokens = [t for t in splitTopLevel(head, " ") if "::" in t]
	if not tokens:
		return None
	components = splitTopLevel(tokens[-1], "::")[:-1]
	chain = []
	for component in components:
		if not IDENT_RE.match(component.strip()):
			break
		chain.append(component.strip())
	return chain or None


def namespaceOf(chain, unitText, cache=None):
	"""The longest prefix of `chain` the unit really opens as `namespace a { namespace b { ... } }`."""
	key = tuple(chain)
	if cache is not None and key in cache:
		return cache[key]
	result = ""
	for end in range(len(chain), 0, -1):
		parts = chain[:end]
		depth, _ = autoclone._findBestNamespaceInsert(unitText, parts, 0, len(unitText))
		if depth == len(parts):
			result = "::".join(parts)
			break
	if cache is not None:
		cache[key] = result
	return result


def unitNamespaces(unitText):
	"""The namespaces the unit opens at the top level (the style puts the brace on the next line)."""
	return sorted({m.group(1) for m in TOP_NAMESPACE_RE.finditer(unitText)})


def inferNamespace(address, unitAddrs, namesByAddr, unitText, cache=None, neighbours=3):
	"""The namespace to put a new function of `address` in, or None when the unit leaves it ambiguous.

	First vote: the nearest annotated neighbours' own symbols, kept only where the unit opens that chain. When no
	neighbour names one (their namespace is one the unit only uses, as a template argument), the unit's own single
	top-level namespace stands in; "" is the answer for a unit that opens none at all (global scope)."""
	near = sorted(unitAddrs, key=lambda a: abs(a - address))[:neighbours * 2]
	votes = collections.Counter()
	for neighbour in near:
		for name in namesByAddr.get(neighbour, []):
			chain = scopeComponents(name)
			if not chain:
				continue
			namespace = namespaceOf(chain, unitText, cache)
			if namespace:
				votes[namespace] += 1
				break
	if votes:
		return max(votes.items(), key=lambda kv: (kv[1], len(kv[0])))[0]
	opened = unitNamespaces(unitText)
	if len(opened) == 1:
		return opened[0]
	if not opened:
		return ""
	return None


def functionBlock(address, retType, body, name, indent=0):
	"""The source of one new function: its annotation, signature and Allman body, tabs for indentation."""
	inner = body.strip()
	if inner.startswith("{"):
		inner = inner[1:]
	if inner.endswith("}"):
		inner = inner[:-1]
	inner = inner.strip()
	pad = "\t" * indent
	lines = [f"{pad}// FUNCTION: ENGINE 0x{address:08X}", f"{pad}{retType} {name}()", pad + "{"]
	if inner:
		lines.append(pad + "\t" + inner)
	lines.append(pad + "}")
	return "\n".join(lines)


def loadCandidates(reportPath, patterns, convs):
	"""The sandbox's strictly byte-identical probes, as {address: {...}}."""
	report = json.loads(pathlib.Path(reportPath).read_text(encoding="utf-8"))
	candidates = {}
	for row in report.get("results", []):
		if row.get("status") != "exact_bytes_100":
			continue
		if convs and row.get("callingConv") not in convs:
			continue
		if patterns and row.get("pattern") not in patterns:
			continue
		match = PROBE_RE.match((row.get("body") or "").strip())
		if not match or match.group("params").strip():
			continue
		candidates[int(row["address"], 16)] = {
			"address": int(row["address"], 16),
			"size": int(row["size"]),
			"pattern": row.get("pattern") or "",
			"tag": row.get("tag") or "",
			"retType": match.group("ret").strip(),
			"body": match.group("body"),
		}
	return candidates


def loadOwners(worklistPath, wantedConf):
	"""{address: (relCpp, conf)} of the worklist rows that name an owning .cpp with an accepted confidence."""
	owners = {}
	with open(worklistPath, encoding="utf-8") as handle:
		for row in csv.DictReader(handle, delimiter="\t"):
			owner = (row.get("owner_cpp") or "").strip()
			conf = (row.get("owner_conf") or "").strip()
			if not owner or (wantedConf and conf not in wantedConf):
				continue
			owners[int(row["address"], 16)] = (owner, conf)
	return owners


def annotatedAddresses(root=ROOT):
	"""Every address any source annotates, NONMATCHING and EQUIVALENT blocks included, and the addresses per unit."""
	everywhere = set()
	perUnit = {}
	for path in sorted((root / "src").rglob("*.cpp")):
		rel = path.relative_to(root).as_posix()
		addrs = [int(m.group(1), 16) for m in ANNOTATION_RE.finditer(path.read_text(encoding="utf-8", errors="replace"))]
		everywhere.update(addrs)
		perUnit[rel] = addrs
	return everywhere, perUnit


def readSource(path):
	"""The source exactly as it is on disk: newline="" keeps the CRLF a unit of ours still has, so a restore is a
	restore and not a reformatting."""
	with path.open(encoding="utf-8", newline="") as handle:
		return handle.read()


def writeSource(path, text, attempts=6, delay=0.3):
	"""Write a source file back unchanged (no newline translation), retrying: on Windows a scanner can hold a file
	cl.exe has just read (OSError 22)."""
	for attempt in range(attempts):
		try:
			path.write_text(text, encoding="utf-8", newline="")
			return
		except OSError:
			if attempt == attempts - 1:
				raise
			time.sleep(delay * (attempt + 1))


def compileUnit(sourcePath, objPath, ctx):
	"""Compile one source with its own CFLAGS into objPath; returns (ok, firstError)."""
	flags = build.cflagsFor(sourcePath)
	proc = subprocess.run([ctx.clExe, "/nologo"] + flags + [f"/Fo{objPath}", str(sourcePath)],
		env=ctx.env, capture_output=True, text=True)
	if proc.returncode != 0 or not objPath.exists():
		output = (proc.stderr or "") + (proc.stdout or "")
		first = next((l.strip() for l in output.splitlines() if "error" in l.lower()), output.strip().splitlines()[:1])
		return False, (first if isinstance(first, str) else (first[0] if first else "compile failed"))[:200]
	return True, ""


def verifyNewFunction(coff, symbol, address, size, ctx, relocated):
	"""(ok, reason) for one newly inserted function, checked exactly like objcmp plus the base relocations."""
	code, mask = coff.function(symbol)
	if len(code) != size:
		return False, f"size {len(code)} != {size}"
	original = ctx.image[address - ctx.base:address - ctx.base + len(code)]
	if not all(mask[k] or code[k] == original[k] for k in range(len(code))):
		return False, "bytes differ"
	problems = objcmp.checkConstants(coff, symbol, original, ctx.image, ctx.base, ctx.known)
	if problems:
		return False, "constant: " + problems[0]
	problems = objcmp.checkTargets(coff, symbol, original, address, ctx.image, ctx.base, ctx.known)
	if problems:
		return False, "target: " + problems[0]
	problems = relocationProblems(coff, symbol, address, size, relocated)
	if problems:
		return False, problems[0]
	return True, ""


def regressions(coff, sourceText, newAddrs, namesByAddr, ctx):
	"""The unit's other annotated functions that no longer match in this object."""
	defined = {n for n, v, s, st in coff.symbols if s > 0 and coff.sections[s - 1]["name"].startswith(".text")}
	broken = []
	checked = 0
	for address, status in unitcheck.annotations(_TextFile(sourceText)):
		if status != "match" or address in newAddrs:
			continue
		candidates = [n for n in namesByAddr.get(address, []) if n in defined]
		if not candidates:
			continue  # the unit does not define it (a header-only name): unitcheck --all is the authority
		checked += 1
		best = 0.0
		for name in candidates:
			ratio = unitcheck.compare(coff, name, address, ctx.image, ctx.base, ctx.known)[0]
			best = max(best, ratio)
			if ratio == 1.0:
				break
		if best < 1.0:
			broken.append((address, candidates[0], best))
	return broken, checked


class _TextFile:
	"""unitcheck.annotations() reads a path; this hands it text we already have."""

	def __init__(self, text):
		self._text = text

	def read_text(self, *args, **kwargs):
		return self._text


def processUnit(relUnit, items, ctx, namesByAddr, relocated, tempRoot, apply, backupRoot=None):
	"""Insert every candidate of one unit, compile, verify, and keep or restore the source."""
	started = time.time()
	path = ROOT / relUnit
	result = {"unit": relUnit, "requested": len(items), "accepted": [], "rejected": [], "error": "",
		"rechecked": 0, "elapsed": 0.0}
	if not path.exists():
		result["error"] = "no such source"
		return result
	original = readSource(path)
	backup = (backupRoot / relUnit.replace("/", "_")) if backupRoot is not None else None
	unitAddrs = [int(m.group(1), 16) for m in ANNOTATION_RE.finditer(original)]
	objPath = tempRoot / (relUnit.replace("/", "_") + ".obj")

	pending = []
	cache = {}
	for item in sorted(items, key=lambda i: i["address"]):
		namespace = inferNamespace(item["address"], unitAddrs, namesByAddr, original, cache)
		if namespace is None:
			result["rejected"].append({**_brief(item), "reason": "the unit opens several namespaces and no"
				" neighbour names one of them"})
			continue
		pending.append({**item, "namespace": namespace, "name": f"Unknown{item['address']:08X}"})
	if not pending:
		result["elapsed"] = time.time() - started
		return result

	keep = list(pending)
	if backup is not None:
		backup.write_text(original, encoding="utf-8", newline="")
	try:
		for attempt in range(2):
			text = original
			for item in keep:
				depth = len([p for p in item["namespace"].split("::") if p])
				text = autoclone.insertIntoUnit(text, item["namespace"],
					functionBlock(item["address"], item["retType"], item["body"], item["name"], indent=depth))
			writeSource(path, text)
			ok, error = compileUnit(path, objPath, ctx)
			if not ok:
				result["error"] = error
				keep = []
				break
			coff = objcmp.Coff(objPath)
			defined = {n for n, v, s, st in coff.symbols if s > 0 and coff.sections[s - 1]["name"].startswith(".text")}
			failed = []
			accepted = []
			for item in keep:
				symbol = next((n for n in defined if item["name"] in n), None)
				if symbol is None:
					failed.append((item, "no COMDAT symbol emitted"))
					continue
				good, reason = verifyNewFunction(coff, symbol, item["address"], item["size"], ctx, relocated)
				if good:
					accepted.append({**item, "symbol": symbol})
				else:
					failed.append((item, reason))
			broken, rechecked = regressions(coff, original, {i["address"] for i in keep}, namesByAddr, ctx)
			result["rechecked"] = rechecked
			if broken:
				result["error"] = (f"{len(broken)} already matching function(s) regressed, e.g. 0x{broken[0][0]:08X}"
					f" {broken[0][1]} at {broken[0][2]:.1%}")
				keep = []
				break
			for item, reason in failed:
				result["rejected"].append({**_brief(item), "reason": reason})
			if not failed:
				result["accepted"] = accepted
				break
			keep = [i for i in keep if all(i["address"] != f[0]["address"] for f in failed)]
			if not keep:
				break
	finally:
		if not (apply and result["accepted"]):
			try:
				writeSource(path, original)
			except OSError as exc:
				result["error"] = (f"could not restore the source ({exc}); it is backed up at "
					f"{backup.as_posix() if backup else 'nowhere'}")
				result["accepted"] = []
				backup = None  # keep it: the source still holds the insertions
		if backup is not None and backup.exists():
			backup.unlink()
		if objPath.exists():
			objPath.unlink()
	result["elapsed"] = time.time() - started
	return result


def _brief(item):
	return {"address": f"0x{item['address']:08X}", "size": item["size"], "pattern": item["pattern"]}


def appendSymbols(accepted, version):
	"""Append one `name = 0xADDRESS ; function size:0xN | note` line per accepted function."""
	lines = []
	for item in sorted(accepted, key=lambda i: i["address"]):
		qualified = f"{item['namespace']}::{item['name']}" if item["namespace"] else item["name"]
		lines.append(f"{item['symbol']} = 0x{item['address']:08X} ; function size:0x{item['size']:X} | "
			f"{qualified} ({item['pattern']}: name, unit and free-function signature are guesses)")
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
	parser.add_argument("--patterns", default=",".join(SAFE_PATTERNS))
	parser.add_argument("--conv", default="__cdecl", help="comma separated calling conventions to accept")
	parser.add_argument("--owner-conf", default="bracketed", help="comma separated worklist owner_conf values to accept")
	parser.add_argument("--limit", type=int, default=0, help="cap functions (0 = all)")
	parser.add_argument("--units", type=int, default=0, help="cap units (0 = all), biggest first")
	parser.add_argument("--only-unit", default="", help="restrict to one src/... path")
	parser.add_argument("--workers", type=int, default=6)
	parser.add_argument("--out-dir", default=str(ROOT / "local" / "scratch" / "autocluster"))
	parser.add_argument("--apply", action="store_true", help="keep the insertions and append symbols.txt")
	args = parser.parse_args()

	started = time.time()
	patterns = {p.strip() for p in args.patterns.split(",") if p.strip()}
	convs = {c.strip() for c in args.conv.split(",") if c.strip()}
	wantedConf = {c.strip() for c in args.owner_conf.split(",") if c.strip()}

	outDir = pathlib.Path(args.out_dir)
	tempRoot = outDir / "obj"
	backupRoot = outDir / "backup"
	for directory in (outDir, tempRoot, backupRoot):
		directory.mkdir(parents=True, exist_ok=True)
	leftover = sorted(backupRoot.glob("*"))
	if leftover:
		print(f"WARNING: {len(leftover)} source backup(s) of an interrupted run are in {backupRoot.as_posix()};"
			" the sources they belong to may still hold insertions (git status / git checkout -- src/).")

	candidates = loadCandidates(args.report, patterns, convs)
	owners = loadOwners(args.worklist, wantedConf)
	annotated, _ = annotatedAddresses()
	ctx = autopermute.Context(args.version)
	namesByAddr = unitcheck.namesByAddress(args.version)
	relocated = loadBaseRelocations(ctx.pe, ctx.base)

	byUnit = collections.defaultdict(list)
	skipped = collections.Counter()
	for address, item in sorted(candidates.items()):
		if address % 4:
			# 631 rows of functions.tsv start off a four-byte boundary; docs/core_worklist.md calls them misaligned
			# starts of the table, not functions of their own (a `ret` of padding or inside another function).
			skipped["misaligned start (a functions.tsv artifact)"] += 1
			continue
		if address in annotated:
			skipped["already annotated"] += 1
			continue
		if address in namesByAddr:
			skipped["already named in symbols.txt"] += 1
			continue
		if address not in owners:
			skipped["no bracketed owner"] += 1
			continue
		size = ctx.sizes.get(address, item["size"])
		if size != item["size"]:
			skipped["size disagrees with symbols.txt"] += 1
			continue
		unit = owners[address][0]
		if args.only_unit and unit != args.only_unit:
			continue
		byUnit[unit].append(item)

	units = sorted(byUnit.items(), key=lambda kv: -len(kv[1]))
	if args.units > 0:
		units = units[:args.units]
	if args.limit > 0:
		trimmed = []
		budget = args.limit
		for unit, items in units:
			if budget <= 0:
				break
			trimmed.append((unit, items[:budget]))
			budget -= len(trimmed[-1][1])
		units = trimmed

	total = sum(len(items) for _, items in units)
	print(f"{len(candidates)} sandbox-verified probes, {total} to place across {len(units)} unit(s) "
		f"({dict(skipped)} skipped){' [APPLY]' if args.apply else ' [dry run]'}", flush=True)

	results = []
	accepted = []
	done = 0
	with ThreadPoolExecutor(max_workers=max(args.workers, 1)) as pool:
		futures = {pool.submit(processUnit, unit, items, ctx, namesByAddr, relocated, tempRoot, args.apply,
			backupRoot): unit for unit, items in units}
		for future in as_completed(futures):
			try:
				result = future.result()
			except Exception as exc:  # one unit must never abandon the others' restores
				result = {"unit": futures[future], "requested": 0, "accepted": [], "rejected": [],
					"error": f"{type(exc).__name__}: {exc}", "rechecked": 0, "elapsed": 0.0}
			results.append(result)
			accepted.extend(result["accepted"])
			done += 1
			mark = "ok  " if result["accepted"] and not result["error"] else "----"
			print(f"  [{done}/{len(units)}] {mark} {len(result['accepted']):4d}/{result['requested']:4d} "
				f"{result['unit']} ({result['elapsed']:.1f}s){(' ' + result['error']) if result['error'] else ''}",
				flush=True)

	rejected = collections.Counter()
	for result in results:
		for item in result["rejected"]:
			rejected[item["reason"].split(":")[0][:60]] += 1

	written = appendSymbols(accepted, args.version) if (args.apply and accepted) else 0
	report = {
		"apply": args.apply,
		"requested": total,
		"accepted": len(accepted),
		"units": len(units),
		"unitsWithMatches": sum(1 for r in results if r["accepted"]),
		"symbolsWritten": written,
		"rejected": dict(rejected),
		"skipped": dict(skipped),
		"results": [{k: v for k, v in r.items() if k != "accepted"} | {"accepted": [
			{"address": f"0x{i['address']:08X}", "size": i["size"], "symbol": i["symbol"],
				"namespace": i["namespace"], "pattern": i["pattern"]} for i in r["accepted"]]} for r in results],
	}
	reportPath = outDir / "report.json"
	reportPath.write_text(json.dumps(report, indent=1), encoding="utf-8", newline="\n")

	print(f"\nSummary ({time.time() - started:.1f}s, 0 LLM calls):")
	print(f"  placed:   {len(accepted)} / {total} in {report['unitsWithMatches']} unit(s)")
	print(f"  rechecked: {sum(r['rechecked'] for r in results)} already matching function(s) of those units")
	print(f"  rejected: {dict(rejected)}")
	print(f"  symbols:  {written} appended to config/{args.version}/symbols.txt")
	print(f"  report:   {reportPath}")
	if args.apply and accepted:
		print("Now run: ninja <changed objects>; python tools/unitcheck.py <changed sources>; python tools/namecheck.py")
	elif not args.apply:
		print("Dry run: every source was restored. Re-run with --apply to keep the insertions.")


if __name__ == "__main__":
	main()
