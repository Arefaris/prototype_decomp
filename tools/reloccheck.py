"""Check our functions' relocations against the ones the original image carries (the hard-coded address check).

	python tools/reloccheck.py [--version PROTOPC_2025] [--all] [--equivalent] [--quiet] [FILE.cpp ...]

objcmp compares the bytes a relocation covers as wildcards, because they hold an address the linker fills in. That
leaves two mistakes invisible to it and to unitcheck:

  - a literal where the engine holds an address: `return 282678117;` compiles to the same `mov eax, 0x10D902E5` as
    `return (int)&global;`, byte for byte, but carries no relocation. The engine's word is in the base relocation
    table, ours is not, so our copy breaks as soon as the image is loaded anywhere but its preferred base;
  - an address where the engine holds a literal: our word points at a symbol, the engine's is a constant that only
    looks like an address. checkTargets catches this one only when symbols.txt places the symbol.

Both are an exact comparison: a DIR32 relocation of our object is an absolute address, so the image must relocate
that word, and every word the image relocates inside the function must be one of ours. REL32 (a call) is relative
and never appears in the base relocation table, so it is left out.

Checks every function a source annotates and neither NONMATCHING nor EQUIVALENT (--equivalent adds those: their
code differs by design, so a difference there is a report, not a verdict). Exit status 1 when anything is reported.
"""

import argparse
import bisect
import pathlib
import struct
import sys

import pefile

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import autocluster  # noqa: E402
import objcmp  # noqa: E402
import unitcheck  # noqa: E402


def relocatedOffsets(relocated, address, size):
	"""The offsets inside [address, address + size) whose word the image relocates."""
	start = bisect.bisect_left(relocated, address)
	end = bisect.bisect_left(relocated, address + size)
	return {va - address for va in relocated[start:end]}


def ourOffsets(coff, symbol, size):
	"""The offsets of the function's own DIR32 relocations (absolute addresses the linker fills in)."""
	return {offset for offset, name, kind in coff.relocations(symbol) if kind == 0x06 and 0 <= offset < size}


def problems(coff, symbol, address, size, image, base, relocated):
	"""[(offset, description)] where our relocations and the image's disagree inside the function."""
	theirs = relocatedOffsets(relocated, address, size)
	ours = ourOffsets(coff, symbol, size)
	found = []
	for offset in sorted(theirs - ours):
		word = struct.unpack_from("<I", image, address - base + offset)[0]
		found.append((offset, f"+0x{offset:X}: the engine relocates this word (it holds 0x{word:08X}), our object"
			" does not: a hard-coded address, not a value"))
	for offset in sorted(ours - theirs):
		target = next((n for o, n, k in coff.relocations(symbol) if o == offset and k == 0x06), "?")
		found.append((offset, f"+0x{offset:X}: our object relocates this word against {target}, the engine does not:"
			" the engine's word is a value, not an address"))
	return found


def main():
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("files", nargs="*")
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--all", action="store_true", help="check every source under src/ (the default with no files)")
	parser.add_argument("--equivalent", action="store_true", help="report EQUIVALENT functions too")
	parser.add_argument("--quiet", action="store_true", help="only the summary")
	parser.add_argument("--stamp", help="file to touch when nothing is reported (for ninja)")
	args = parser.parse_args()

	sources = [pathlib.Path(f).resolve() for f in args.files] if args.files else sorted((ROOT / "src").rglob("*.cpp"))
	names = unitcheck.namesByAddress(args.version)
	pe = pefile.PE(str(ROOT / "orig" / args.version / "prototypeenginef.dll"), fast_load=True)
	image = pe.get_memory_mapped_image()
	base = pe.OPTIONAL_HEADER.ImageBase
	relocated = autocluster.loadBaseRelocations(pe, base)

	wantedStatus = ("match", "equivalent") if args.equivalent else ("match",)
	checked = failed = functions = 0
	for source in sources:
		objectPath = ROOT / "build" / args.version / "obj" / source.relative_to(ROOT / "src").with_suffix(".obj")
		wanted = [(a, s) for a, s in unitcheck.annotations(source) if s in wantedStatus]
		if not wanted:
			continue
		if not objectPath.exists():
			print(f"{source.relative_to(ROOT)}: no object {objectPath.relative_to(ROOT)} (build it first)")
			failed += 1
			continue
		coff = objcmp.Coff(objectPath)
		defined = {n for n, v, s, st in coff.symbols if s > 0 and coff.sections[s - 1]["name"].startswith(".text")}
		for address, status in wanted:
			candidates = [n for n in names.get(address, []) if n in defined]
			if not candidates:
				continue  # unitcheck is the authority on a function the object does not define
			symbol = candidates[0]
			code, _ = coff.function(symbol)
			# No thunk following: unitcheck compares our bytes at `address` itself, so the relocations of the
			# same span are the ones to compare. A function of ours that is a tail `jmp` is relative on both
			# sides, which is why REL32 is left out instead.
			found = problems(coff, symbol, address, len(code), image, base, relocated)
			checked += 1
			if not found:
				continue
			failed += len(found)
			functions += 1
			if not args.quiet:
				print(f"{symbol} vs 0x{address:08X} ({len(code)} bytes)"
					+ (" [EQUIVALENT]" if status == "equivalent" else "")
					+ f"  [{source.relative_to(ROOT)}]")
				for _, description in found:
					print("  " + description)

	print(f"{checked} functions checked, {functions} with a relocation the engine's does not match ({failed} word(s))")
	if args.stamp and not failed:
		pathlib.Path(args.stamp).touch()
	sys.exit(1 if failed else 0)


if __name__ == "__main__":
	main()
