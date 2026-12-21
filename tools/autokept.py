"""Find unannotated 100%-matching kept copies already emitted by our compiled objects and annotate their owners.

	python tools/autokept.py [--version PROTOPC_2025] [--filter all|ddtor|template|other]
	                         [--limit N] [--apply] [--verbose]

A kept copy is a function our VS 2005 build already emits into a .text COMDAT section (a compiler-generated
scalar/vector deleting destructor ??_G/??_E, a template instantiation, or an inline member defined in a header)
whose address is mapped with size: in config/<VERSION>/symbols.txt and not yet annotated with `// FUNCTION: ENGINE`.

Each candidate is verified strictly like tools/objcmp.py (exact size, masked byte equality, checkConstants, and
checkTargets). For each matching address, chooseOwner picks ONE logical owning .cpp file so split.py never emits
duplicate symbols. Dry-run by default; pass --apply to append annotations under `// Kept copies ...`.
"""

import argparse
import collections
import csv
import pathlib
import re
import statistics
import struct
import sys
import time

import pefile

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "delink"))
import objcmp  # noqa: E402
import split  # noqa: E402

ANNOTATION_RE = re.compile(r"//\s*FUNCTION:\s*ENGINE\s+(0x[0-9A-Fa-f]+)")
KEPT_HEADER = "// Kept copies of inline functions, template members and compiler-generated destructors this unit emits"


def classifySymbol(name):
	if name.startswith(("??_G", "??_E")):
		return "ddtor"
	if "?$" in name:
		return "template"
	return "other"


def extractClassAndNamespace(name):
	"""Best-effort (classToken, namespaceToken) from an MSVC mangled symbol."""
	m = re.match(r"\?\?_[GE]([A-Za-z0-9_]+)@([A-Za-z0-9_]+)@", name)
	if m:
		return m.group(1), m.group(2)
	m = re.match(r"\?\?[0-9A-Z]([A-Za-z0-9_]+)@([A-Za-z0-9_]+)@", name)
	if m:
		return m.group(1), m.group(2)
	m = re.match(r"\?[A-Za-z0-9_]+@([A-Za-z0-9_]+)@([A-Za-z0-9_]+)@", name)
	if m:
		return m.group(1), m.group(2)
	m = re.match(r"\?[A-Za-z0-9_]+@\?\$([A-Za-z0-9_]+)@", name)
	if m:
		return m.group(1), ""
	return "", ""


def loadPrimaryByAddress(version):
	"""Exact mapping split.py uses: {address: (size, primaryName)} for entries with size > 0."""
	table = split.loadSymbolTable(version)
	byAddress = {entry[0]: (entry[1], entry[2]) for entry in table if entry[1] > 0}
	byName = {}
	for address, (size, name) in byAddress.items():
		byName[name] = (address, size)
	return byAddress, byName


def scanSources(root=ROOT):
	"""Returns (annotatedAddresses, unitStats) where unitStats[relPath] holds addrs, names, textLower, module."""
	annotated = set()
	unitStats = {}
	for path in sorted((root / "src").rglob("*.cpp")):
		rel = path.relative_to(root).as_posix()
		text = path.read_text(encoding="utf-8", errors="replace")
		addrs = [int(m.group(1), 16) for m in ANNOTATION_RE.finditer(text)]
		annotated.update(addrs)
		parts = path.relative_to(root / "src").parts
		module = parts[1] if len(parts) > 1 and parts[0] == "code" else ""
		unitStats[rel] = {
			"path": path,
			"addrs": addrs,
			"minAddr": min(addrs) if addrs else None,
			"maxAddr": max(addrs) if addrs else None,
			"medianAddr": statistics.median(addrs) if addrs else None,
			"stem": path.stem.lower(),
			"module": module.lower(),
			"text": text,
		}
	return annotated, unitStats


def chooseOwner(candidates, name, address, unitStats):
	"""Pick ONE owning source relPath for a verified kept copy.

	candidates: list of source relPaths whose object defines `name` identically.
	"""
	className, namespace = extractClassAndNamespace(name)
	classLower = className.lower()
	nsLower = namespace.lower()
	classRe = re.compile(r"\b" + re.escape(className) + r"\b") if className else None

	def scoreKey(rel):
		info = unitStats.get(rel)
		if info is None:
			return (0, float("inf"), rel)
		score = 0
		if classLower:
			if info["stem"] == classLower:
				score += 1200
			elif classRe is not None and classRe.search(info["text"]):
				score += 1000
		if info["minAddr"] is not None and info["minAddr"] <= address <= info["maxAddr"]:
			score += 500
		if nsLower and info["module"] == nsLower:
			score += 100
		dist = abs(address - info["medianAddr"]) if info["medianAddr"] is not None else float("inf")
		return (-score, dist, rel)

	return min(candidates, key=scoreKey)


def appendAnnotations(sourcePath, addresses):
	"""Append bare `// FUNCTION: ENGINE 0x...` lines under a kept-copy block at EOF (LF, final newline).

	Returns the number of newly added annotations (idempotent against already-present addresses).
	"""
	text = sourcePath.read_text(encoding="utf-8")
	existing = {int(m.group(1), 16) for m in ANNOTATION_RE.finditer(text)}
	newAddrs = [a for a in sorted(set(addresses)) if a not in existing]
	if not newAddrs:
		return 0
	lines = text.splitlines()
	newLines = [f"// FUNCTION: ENGINE 0x{a:08X}" for a in newAddrs]
	hasKeptBlock = any(line.strip().startswith("// Kept copies") for line in lines[-60:])
	if not hasKeptBlock:
		if lines and lines[-1].strip() != "":
			lines.append("")
		lines.append(KEPT_HEADER)
	lines.extend(newLines)
	sourcePath.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
	return len(newAddrs)


def loadTotalFunctions(version):
	path = ROOT / "config" / version / "functions.tsv"
	with open(path, encoding="utf-8") as f:
		return sum(1 for _ in csv.DictReader(f, delimiter="\t"))


def main():
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--filter", choices=("all", "ddtor", "template", "other"), default="all")
	parser.add_argument("--limit", type=int, default=0, help="cap added annotations (0 = unlimited)")
	parser.add_argument("--apply", action="store_true", help="write annotations into owning .cpp files")
	parser.add_argument("--verbose", action="store_true")
	args = parser.parse_args()

	t0 = time.time()
	byAddress, byName = loadPrimaryByAddress(args.version)
	known = objcmp.loadSymbols(args.version)
	annotated, unitStats = scanSources(ROOT)
	totalFuncs = loadTotalFunctions(args.version)

	# Names already claimed by existing annotations per unit (guards against split.py duplicate symbol errors)
	usedNamesPerUnit = {}
	for rel, info in unitStats.items():
		names = set()
		for a in info["addrs"]:
			if a in byAddress:
				names.add(byAddress[a][1])
		usedNamesPerUnit[rel] = names

	pe = pefile.PE(str(ROOT / "orig" / args.version / "prototypeenginef.dll"), fast_load=True)
	image = pe.get_memory_mapped_image()
	base = pe.OPTIONAL_HEADER.ImageBase

	objRoot = ROOT / "build" / args.version / "obj"
	wantedNames = {}
	for address, (size, name) in byAddress.items():
		if address in annotated:
			continue
		cat = classifySymbol(name)
		if args.filter != "all" and cat != args.filter:
			continue
		wantedNames[name] = (address, size, cat)

	# addr -> {"name": name, "size": size, "cat": cat, "owners": [rel, ...]}
	verified = {}
	checkedPairs = 0
	rejected = collections.Counter()

	for objPath in sorted(objRoot.rglob("*.obj")):
		relObj = objPath.relative_to(objRoot).with_suffix(".cpp").as_posix()
		relSrc = f"src/{relObj}"
		if relSrc not in unitStats:
			continue
		try:
			coff = objcmp.Coff(objPath)
		except Exception:
			continue
		for symName, value, section, storage in coff.symbols:
			if section <= 0 or symName not in wantedNames:
				continue
			if not coff.sections[section - 1]["name"].startswith(".text"):
				continue
			address, size, cat = wantedNames[symName]
			if address in verified:
				# Already verified once; check if this unit also holds an identical copy
				try:
					code, mask = coff.function(symName)
				except KeyError:
					continue
				if len(code) != size:
					continue
				original = image[address - base:address - base + len(code)]
				if all(mask[k] or code[k] == original[k] for k in range(len(code))):
					verified[address]["owners"].append(relSrc)
				continue
			try:
				code, mask = coff.function(symName)
			except KeyError:
				continue
			checkedPairs += 1
			if len(code) != size:
				rejected["size_mismatch"] += 1
				continue
			target = address
			if image[target - base] == 0xE9 and code[:1] != b"\xe9":
				target = (target + 5 + struct.unpack_from("<i", image, target - base + 1)[0]) & 0xFFFFFFFF
				if target != address:
					rejected["thunk_addr"] += 1
					continue
			original = image[target - base:target - base + len(code)]
			if not all(mask[k] or code[k] == original[k] for k in range(len(code))):
				rejected["bytes_differ"] += 1
				continue
			if objcmp.checkConstants(coff, symName, original, image, base, known):
				rejected["constants_differ"] += 1
				continue
			if objcmp.checkTargets(coff, symName, original, target, image, base, known):
				rejected["targets_differ"] += 1
				continue
			verified[address] = {"name": symName, "size": size, "cat": cat, "owners": [relSrc]}

	assignments = collections.defaultdict(list)
	cats = collections.defaultdict(lambda: [0, 0])
	skippedDupName = 0
	ordered = sorted(verified.items())
	if args.limit > 0:
		ordered = ordered[:args.limit]

	for address, entry in ordered:
		name = entry["name"]
		candidates = [rel for rel in entry["owners"] if name not in usedNamesPerUnit.get(rel, ())]
		if not candidates:
			skippedDupName += 1
			continue
		owner = chooseOwner(candidates, name, address, unitStats)
		assignments[owner].append(address)
		usedNamesPerUnit[owner].add(name)
		cats[entry["cat"]][0] += 1
		cats[entry["cat"]][1] += entry["size"]
		if args.verbose:
			print(f"  0x{address:08X} ({entry['size']:3d}B) [{entry['cat']:8s}] {name} -> {owner}")

	totalAdded = sum(len(v) for v in assignments.values())
	totalBytes = sum(v[1] for v in cats.values())
	pctGain = 100.0 * totalAdded / totalFuncs if totalFuncs else 0.0

	print(f"Scanned in {time.time() - t0:.2f}s (checked {checkedPairs} candidate definitions, {skippedDupName} dup-name skipped)")
	print(f"Rejected: {dict(rejected)}")
	print(f"Verified 100% kept copies: {totalAdded} functions, {totalBytes} bytes (+{pctGain:.3f}% of {totalFuncs})")
	for cat in ("ddtor", "template", "other"):
		c, b = cats[cat]
		print(f"  {cat:8s}: {c:5d} funcs, {b:7d} bytes")
	print(f"Target units: {len(assignments)}")
	for rel, addrs in sorted(assignments.items(), key=lambda kv: -len(kv[1]))[:15]:
		print(f"  {len(addrs):4d}  {rel}")

	if args.apply:
		written = 0
		for rel, addrs in sorted(assignments.items()):
			written += appendAnnotations(unitStats[rel]["path"], addrs)
		print(f"Applied {written} annotations across {len(assignments)} files. Run `ninja && python tools/unitcheck.py --all`.")
	else:
		print("Dry-run only. Re-run with --apply to write annotations.")


if __name__ == "__main__":
	main()
