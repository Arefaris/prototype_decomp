"""Check that a relinked prototypeenginef.dll is the original with only the intended differences.

    python tools/delink/verify.py [DLL] [--version PROTOPC_2025]

For .text, .rdata and .data: every byte outside the original's base relocation sites must be identical at the same
RVA, except inside replaced functions (listed by the relink .map's symbols that config symbols.txt maps). Each
relocation site must point at the same thing in both images: the same section offset, or the same import.
"""

import argparse
import json
import pathlib
import re
import struct
import sys

import pefile

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import relink  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parents[2]
MAP_LINE_RE = re.compile(r"\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s")


def imports(pe):
	slots = {}
	for entry in pe.DIRECTORY_ENTRY_IMPORT:
		dll = entry.dll.decode("latin-1").lower()
		for imp in entry.imports:
			slots[imp.address] = (dll, imp.name or imp.ordinal)
	return slots


def sections(pe):
	base = pe.OPTIONAL_HEADER.ImageBase
	return {s.Name.rstrip(b"\0").decode(): (base + s.VirtualAddress, s.Misc_VirtualSize) for s in pe.sections}


def classify(value, secs, slots, imageSecs):
	"""What an absolute value points at. imageSecs: the original's sections, used for the relinked ".o" section,
	which holds the original .text/.rdata/.data at their original addresses."""
	if value in slots:
		return ("import",) + slots[value]
	for name, (start, size) in secs.items():
		if start <= value <= start + size:
			if name == ".o":
				for origName, (origStart, origSize) in imageSecs.items():
					if origStart <= value <= origStart + origSize:
						return (origName, value - origStart)
			return (name, value - start)
	return ("absolute", value)


def loadPe(path):
	pe = pefile.PE(str(path), fast_load=True)
	pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
	return pe


def diffMaskedBytes(a, b, maskedSites, limit=10):
	"""Compare bytes a and b ignoring 4-byte spans starting at each offset in maskedSites.
	Returns (totalDiffs, firstDiffs) where firstDiffs has up to `limit` (offset, byteA, byteB) tuples."""
	ba = bytearray(a)
	bb = bytearray(b)
	size = len(ba)
	zeros = b"\x00\x00\x00\x00"
	for at in maskedSites:
		if at + 4 <= size:
			ba[at:at + 4] = zeros
			bb[at:at + 4] = zeros
		elif at < size:
			n = size - at
			ba[at:size] = bytes(n)
			bb[at:size] = bytes(n)
	if ba == bb:
		return 0, []
	total = 0
	first = []
	for start in range(0, size, 4096):
		end = start + 4096
		ca = ba[start:end]
		cb = bb[start:end]
		if ca == cb:
			continue
		for k in range(len(ca)):
			if ca[k] != cb[k]:
				total += 1
				if len(first) < limit:
					first.append((start + k, ca[k], cb[k]))
	return total, first


def mapAddresses(path):
	"""Public symbol -> address from a link.exe /MAP file ("Publics by Value" lines)."""
	addresses = {}
	if path.exists():
		inPublics = False
		match = MAP_LINE_RE.match
		for line in path.read_text(encoding="latin-1").splitlines():
			if not inPublics:
				if "Publics by Value" in line:
					inPublics = True
				continue
			m = match(line)
			if m:
				addresses[m.group(1)] = int(m.group(2), 16)
	return addresses


def main():
	parser = argparse.ArgumentParser()
	parser.add_argument("dll", nargs="?")
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--stamp", help="file to touch when the DLL verifies (for ninja)")
	args = parser.parse_args()
	ours = loadPe(args.dll or str(ROOT / "build" / args.version / "relink" / "prototypeenginef.dll"))
	orig = loadPe(str(ROOT / "orig" / args.version / "prototypeenginef.dll"))
	origSecs, ourSecs = sections(orig), sections(ours)
	origSlots, ourSlots = imports(orig), imports(ours)
	origImage, ourImage = orig.get_memory_mapped_image(), ours.get_memory_mapped_image()
	base = orig.OPTIONAL_HEADER.ImageBase
	ok = True
	sites = relink.readBaseRelocRvas(orig)
	imageSecs = {name: origSecs[name] for name in (".text", ".rdata", ".data")}
	if ".o" not in ourSecs or ourSecs[".o"][0] != origSecs[".text"][0]:
		sys.exit(f"the image section .o is not at 0x{origSecs['.text'][0]:08X}: {ourSecs.get('.o')}")
	# Replaced functions: the original address and our symbol's address in the relinked DLL
	relinkDir = pathlib.Path(args.dll).parent if args.dll else ROOT / "build" / args.version / "relink"
	report = json.loads((relinkDir / "relink.json").read_text(encoding="utf-8")) if (relinkDir / "relink.json").exists() else {"replaced": {}, "redirects": []}
	mapped = mapAddresses(relinkDir / "prototypeenginef.map")
	# identical functions the engine's linker folded carry several names at one address (and ours may fold them too):
	# a reference counts as the same when the names at both ends share one
	origReplaced = {}
	ourReplaced = {}
	for name, address in report["replaced"].items():
		origReplaced.setdefault(address, set()).add(name)
		ourReplaced.setdefault(mapped[name], set()).add(name)
	rel32 = {r["site"] - base: r["symbol"] for r in report["redirects"] if r["kind"] == "rel32"}
	# References inside a replaced data object (relink.py: "offset"): the original's pointed at the member of its own
	# object, ours must point at the same member of our copy
	interior = {r["site"] - base: (r["symbol"], r["offset"]) for r in report["redirects"] if r.get("offset")}
	unpackI32 = struct.Struct("<i").unpack_from
	unpackU32 = struct.Struct("<I").unpack_from
	replacedMap = report["replaced"]
	badRedirects = 0
	for name in (".text", ".rdata", ".data"):
		start, size = origSecs[name]
		rva = start - base
		a = origImage[rva:rva + size]
		b = ourImage[rva:rva + size]
		maskedSites = []
		appendMask = maskedSites.append
		badRelocs = 0
		for siteRva, symbol in rel32.items():
			at = siteRva - rva
			if 0 <= at < size:
				appendMask(at)
				destination = (base + siteRva + 4 + unpackI32(b, at)[0]) & 0xFFFFFFFF
				if destination != mapped[symbol]:
					badRedirects += 1
					print(f"  rel32 at 0x{base + siteRva:08X} goes to 0x{destination:08X}, not {symbol}")
		for site in sites:
			at = site - rva
			if 0 <= at < size:
				appendMask(at)
				va = unpackU32(a, at)[0]
				vb = unpackU32(b, at)[0]
				if site in interior:
					symbol, offset = interior[site]
					ca = ("replaced", symbol, offset) if va == replacedMap[symbol] + offset else ("?", va)
					cb = ("replaced", symbol, offset) if vb == mapped[symbol] + offset else ("?", vb)
				else:
					ca = ("replaced", min(origReplaced[va])) if va in origReplaced else classify(va, origSecs, origSlots, imageSecs)
					cb = ("replaced", min(ourReplaced[vb])) if vb in ourReplaced else classify(vb, ourSecs, ourSlots, imageSecs)
					if va in origReplaced and vb in ourReplaced and origReplaced[va] & ourReplaced[vb]:
						cb = ca
				if ca != cb:
					badRelocs += 1
					if badRelocs <= 10:
						print(f"  {name} reloc at 0x{site + base:08X}: {ca} -> {cb}")
		diffCount, firstDiffs = diffMaskedBytes(a, b, maskedSites)
		print(f"{name}: {size} bytes, {diffCount} differing bytes outside relocations, {badRelocs} relocations pointing elsewhere")
		for k, byteA, byteB in firstDiffs:
			print(f"  0x{start + k:08X}: {byteA:02X} -> {byteB:02X}")
		ok = ok and diffCount == 0 and not badRelocs
	ok = ok and not badRedirects
	print(f"{len(report['replaced'])} replaced functions, {len(report['redirects'])} references redirected to them")
	print("IDENTICAL (modulo relocation targets and replaced functions)" if ok else "DIFFERENT")
	if ok and args.stamp:
		pathlib.Path(args.stamp).touch()
	sys.exit(0 if ok else 1)


if __name__ == "__main__":
	main()
