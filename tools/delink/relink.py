"""Relink prototypeenginef.dll from the original image plus our reconstructed objects.

    python tools/delink/relink.py [OBJ ...] [--version PROTOPC_2025] [--out build/PROTOPC_2025/relink]

The original .text, .rdata and .data become one object ("the image object") whose sections keep their exact sizes and
contents. Every absolute address the original's base relocation table lists becomes a DIR32 relocation against the
section it points into, an import's __imp_ symbol or __ImageBase. The linker then lays the image object out first, at
the original addresses, and appends our objects.

A function is replaced when one of OBJs defines a symbol that config/<VERSION>/symbols.txt maps to an address: every
reference to that address in the image (absolute pointers, and rel32 calls and jumps, which with the original's
incremental link table are mostly the table's own jmp) is redirected to the symbol, so the linker binds it to our
code. The original bytes stay in the image as dead code. `// EQUIVALENT` functions are always left to the engine
(only 100 % matches replace engine code). Other names of symbols.txt are defined in the image object so our code can
call and read what is not reconstructed yet.

Output: <out>/prototypeenginef.dll (+ .map), and the generated image object, import libraries, .def and .res.
"""

import argparse
import bisect
import concurrent.futures
import json
import os
import pathlib
import re
import struct
import subprocess
import sys

import pefile

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import coff  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import objcmp  # noqa: E402  (its COFF reader)

CL8 = ROOT / "tools" / "toolchain" / "cl8.py"


def runTool(tool, args, cwd):
	# A command line is limited to 32767 characters: a long argument list goes through a response file
	if sum(len(a) + 1 for a in args) > 16000:
		response = pathlib.Path(cwd) / f"{tool}.rsp"
		response.write_text("\n".join('"' + a + '"' for a in args), encoding="ascii")
		args = [f"@{response.name}"]
	code = subprocess.call([sys.executable, str(CL8), tool] + args, cwd=cwd)
	if code != 0:
		sys.exit(f"{tool} failed ({code})")


def loadDataSizes(version, sized=True):
	"""The sizes symbols.txt gives data symbols ('name = 0x... ; data size:0xN | ...'); with sized False, every data
	symbol (size None where the line gives none)."""
	path = ROOT / "config" / version / "symbols.txt"
	sizes = {}
	if path.exists():
		for line in path.read_text(encoding="utf-8").splitlines():
			match = re.match(r"\s*(\S+)\s*=\s*0x[0-9A-Fa-f]+\s*;\s*data(?:\s+size:(0x[0-9A-Fa-f]+|\d+))?", line)
			if match and (match.group(2) or not sized):
				sizes[match.group(1)] = int(match.group(2), 0) if match.group(2) else None
	return sizes


def loadSymbols(version):
	"""symbols.txt: one 'name = 0xADDRESS  ; comment' per line."""
	path = ROOT / "config" / version / "symbols.txt"
	symbols = {}
	if path.exists():
		for line in path.read_text(encoding="utf-8").splitlines():
			line = line.split(";", 1)[0].strip()
			if not line:
				continue
			name, address = (part.strip() for part in line.rsplit("=", 1))
			symbols[name] = int(address, 16)
	return symbols


def importSymbol(dllName, imp):
	"""The __imp_ symbol lib.exe generates for a .def entry (x86 decorates undecorated names with '_')."""
	if imp.name is None:
		stem = re.sub(r"\W", "_", dllName.rsplit(".", 1)[0])
		return f"__imp__{stem}_ord{imp.ordinal}", f"{stem}_ord{imp.ordinal} @{imp.ordinal} NONAME"
	name = imp.name.decode("latin-1")
	return ("__imp_" + name if name.startswith("?") else "__imp__" + name), name


def readBaseRelocRvas(pe):
	"""Decode IMAGE_REL_BASED_HIGHLOW (type 3) RVAs directly from the PE base relocation table."""
	directory = pe.OPTIONAL_HEADER.DATA_DIRECTORY[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_BASERELOC"]]
	if not directory.VirtualAddress or not directory.Size:
		return []
	data = pe.get_data(directory.VirtualAddress, directory.Size)
	limit = len(data)
	unpackBlock = struct.Struct("<II").unpack_from
	rvas = []
	append = rvas.append
	pos = 0
	while pos + 8 <= limit:
		pageRva, blockSize = unpackBlock(data, pos)
		if blockSize < 8:
			break
		end = min(pos + blockSize, limit)
		count = (end - pos - 8) // 2
		if count > 0:
			for entry in struct.unpack_from(f"<{count}H", data, pos + 8):
				if (entry >> 12) == 3:
					append(pageRva + (entry & 0x0FFF))
		pos += blockSize
	return rvas


def buildInteriorIndex(interiors):
	"""Precompute parallel start and running-max-end arrays for O(log N) interior lookups."""
	starts = []
	prefixMaxEnd = []
	maxEnd = -1
	for start, end, _ in interiors:
		starts.append(start)
		if end > maxEnd:
			maxEnd = end
		prefixMaxEnd.append(maxEnd)
	return starts, prefixMaxEnd


def findInterior(value, interiors, starts, prefixMaxEnd):
	"""First (name, value - start) in sorted interiors with start < value < end, matching linear scan."""
	idx = bisect.bisect_left(starts, value) - 1
	if idx < 0 or prefixMaxEnd[idx] <= value:
		return None, None
	found = None
	j = idx
	while j >= 0 and prefixMaxEnd[j] > value:
		start, end, name = interiors[j]
		if start < value < end:
			found = (name, value - start)
		j -= 1
	return found if found is not None else (None, None)


def buildImportLibraries(pe, out, origPath=None):
	"""One import library per DLL, from the original's import table; returns {IAT slot VA: __imp_ symbol}."""
	cachePath = out / "imports.cache.json"
	stamp = None
	size = None
	if origPath is not None:
		st = pathlib.Path(origPath).stat()
		stamp = st.st_mtime_ns
		size = st.st_size
	if cachePath.exists() and stamp is not None and size is not None:
		try:
			cached = json.loads(cachePath.read_text(encoding="utf-8"))
			if cached.get("origStamp") == stamp and cached.get("origSize") == size:
				libs = [pathlib.Path(p) for p in cached.get("libraries", [])]
				if libs and all(p.exists() for p in libs):
					slots = {int(k): v for k, v in cached["slots"].items()}
					return slots, libs
		except (ValueError, KeyError, OSError):
			pass
	base = pe.OPTIONAL_HEADER.ImageBase
	slots = {}
	libraries = []
	for entry in pe.DIRECTORY_ENTRY_IMPORT:
		dllName = entry.dll.decode("latin-1")
		lines = [f"LIBRARY {dllName}", "EXPORTS"]
		for imp in entry.imports:
			symbol, defLine = importSymbol(dllName, imp)
			slots[imp.address] = symbol
			lines.append("\t" + defLine)
		stem = dllName.rsplit(".", 1)[0].lower()
		(out / f"{stem}.def").write_text("\n".join(lines) + "\n", encoding="latin-1")
		runTool("lib", ["/machine:x86", f"/def:{stem}.def", f"/out:{stem}.lib"], out)
		libraries.append(out / f"{stem}.lib")
	if stamp is not None and size is not None:
		cache = {
			"origStamp": stamp,
			"origSize": size,
			"slots": {str(k): v for k, v in slots.items()},
			"libraries": [str(p) for p in libraries],
		}
		cachePath.write_text(json.dumps(cache, separators=(",", ":")), encoding="utf-8")
	return slots, libraries


def buildExportDef(pe, out, dllName):
	base = pe.OPTIONAL_HEADER.ImageBase
	textStart = base + pe.sections[0].VirtualAddress
	textEnd = textStart + pe.sections[0].Misc_VirtualSize
	lines = [f"LIBRARY {dllName}", "EXPORTS"]
	exports = []
	for exp in pe.DIRECTORY_ENTRY_EXPORT.symbols:
		name = exp.name.decode("latin-1")
		va = base + exp.address
		symbol = name if name.startswith("?") else "_" + name
		data = "" if textStart <= va < textEnd else " DATA"
		# link.exe decorates an undecorated .def name with '_' itself, so no "name=internal" alias
		lines.append(f"\t{name} @{exp.ordinal}{data}")
		exports.append((symbol, va))
	(out / "exports.def").write_text("\n".join(lines) + "\n", encoding="latin-1")
	return exports


def buildResources(pe, out):
	"""Write the original's resources (version info, manifest) as a .res file for link.exe."""
	entries = []
	for typeEntry in pe.DIRECTORY_ENTRY_RESOURCE.entries:
		for nameEntry in typeEntry.directory.entries:
			for langEntry in nameEntry.directory.entries:
				data = pe.get_data(langEntry.data.struct.OffsetToData, langEntry.data.struct.Size)
				entries.append((typeEntry, nameEntry, langEntry.id, data))

	def idField(entry):
		if entry.name is not None:
			return (str(entry.name) + "\0").encode("utf-16-le")
		return struct.pack("<HH", 0xFFFF, entry.id)

	res = bytearray(struct.pack("<II", 0, 32) + struct.pack("<HHHH", 0xFFFF, 0, 0xFFFF, 0) + bytes(16))
	for typeEntry, nameEntry, language, data in entries:
		header = idField(typeEntry) + idField(nameEntry)
		header += b"\0" * (-(8 + len(header)) % 4)
		header += struct.pack("<IHHII", 0, 0x1030, language, 0, 0)
		res += struct.pack("<II", len(data), 8 + len(header)) + header + data + b"\0" * (-len(data) % 4)
	(out / "resources.res").write_bytes(res)


REL32_RE = re.compile(rb"[\xE8\xE9]|\x0F[\x80-\x8F]")
FUNCTION_RE = re.compile(r"\s*//\s*FUNCTION:\s*ENGINE\s+(0x[0-9A-Fa-f]+)")
NONMATCHING_RE = re.compile(r"\s*//\s*NONMATCHING")
EQUIVALENT_RE = re.compile(r"\s*//\s*EQUIVALENT")


def scanRel32(text, textVa, targets, occupied=None):
	"""Sites of rel32 calls / jumps (E8, E9, 0F 8x) in .text whose destination is one of targets."""
	sites = []
	if not targets:
		return sites
	textLen = len(text)
	unpackI = struct.Struct("<i").unpack_from
	append = sites.append
	for m in REL32_RE.finditer(text):
		at = m.end()
		if at + 4 > textLen:
			continue
		if occupied is not None and (occupied[at] or occupied[at + 1] or occupied[at + 2] or occupied[at + 3]):
			continue
		destination = (textVa + at + 4 + unpackI(text, at)[0]) & 0xFFFFFFFF
		if destination in targets:
			append((at, destination))
	return sites


def annotationAddresses():
	"""Single walk over src/ returning (equivalent, nonmatching) address sets."""
	equivalent = set()
	nonmatching = set()
	for dirpath, _, filenames in os.walk(ROOT / "src"):
		for filename in filenames:
			dot = filename.rfind(".")
			suffix = filename[dot:] if dot != -1 else ""
			isEqFile = suffix in (".cpp", ".c", ".h", ".inl")
			isNmFile = suffix.startswith(".c")
			if not isEqFile and not isNmFile:
				continue
			path = os.path.join(dirpath, filename)
			with open(path, "r", encoding="utf-8", errors="replace") as f:
				text = f.read()
			if "FUNCTION:" not in text:
				continue
			lines = text.splitlines()
			for i, line in enumerate(lines):
				if "FUNCTION:" not in line:
					continue
				match = FUNCTION_RE.match(line)
				if not match:
					continue
				address = int(match.group(1), 16)
				stopEq = not isEqFile
				stopNm = not isNmFile
				for following in lines[i + 1:i + 12]:
					if not following.strip().startswith("//"):
						break
					if not stopEq and "FUNCTION:" in following:
						stopEq = True
					if not stopEq and EQUIVALENT_RE.match(following):
						equivalent.add(address)
						stopEq = True
					if not stopNm and NONMATCHING_RE.match(following):
						nonmatching.add(address)
						stopNm = True
					if stopEq and stopNm:
						break
	return equivalent, nonmatching


def nonmatchingAddresses():
	"""Addresses whose `// FUNCTION: ENGINE` annotation is followed by `// NONMATCHING` in its comment block."""
	return annotationAddresses()[1]


def equivalentAddresses():
	"""Addresses whose `// FUNCTION: ENGINE` annotation is followed by `// EQUIVALENT` in its comment block."""
	return annotationAddresses()[0]


_UNPACK_SYM = struct.Struct("<8sIhHBB").unpack_from
_UNPACK_HDR = struct.Struct("<HHIIIHH").unpack_from
_UNPACK_SEC = struct.Struct("<8sIIIIIIHHI").unpack_from
_UNPACK_U32 = struct.Struct("<I").unpack_from
_PACK_U32 = struct.Struct("<I").pack_into
_PACK_SYM = struct.Struct("<8sIhHBB").pack


def _patchObjectAndCollect(path, hidden, statics, out):
	"""Patch one COFF object and return (resultingPath, definedExternalSymbols) in a single read."""
	data = bytearray(path.read_bytes())
	_, nSections, _, symtab, nSymbols, optSize, _ = _UNPACK_HDR(data, 0)
	strtab = symtab + 18 * nSymbols
	redirected = {}  # old symbol index -> (raw name field, type)
	defined = set()
	extClass = coff.IMAGE_SYM_CLASS_EXTERNAL
	staticClass = coff.IMAGE_SYM_CLASS_STATIC
	i = 0
	while i < nSymbols:
		at = symtab + 18 * i
		raw, value, section, kind, storage, aux = _UNPACK_SYM(data, at)
		if section > 0 and (storage == extClass or storage == staticClass):
			if raw[:4] == b"\0\0\0\0":
				offset = _UNPACK_U32(raw, 4)[0]
				name = data[strtab + offset:data.index(b"\0", strtab + offset)].decode("latin-1")
			else:
				name = raw.rstrip(b"\0").decode("latin-1")
			if storage == extClass:
				if name in hidden:
					redirected[i] = (raw, kind)
					data[at + 16] = staticClass
				else:
					defined.add(name)
			elif aux == 0 and name in statics:
				redirected[i] = (raw, kind)
		i += 1 + aux
	if not redirected:
		return path, defined
	# the new externals go behind the symbol table; their names stay where they are in the string table (a short
	# name is copied as it is), so the string table only moves
	newIndex = {}
	extra = bytearray()
	for k, (old, (raw, kind)) in enumerate(sorted(redirected.items())):
		newIndex[old] = nSymbols + k
		extra += _PACK_SYM(raw, 0, 0, kind, extClass, 0)
	for s in range(nSections):
		at = 20 + optSize + 40 * s
		_, _, _, _, _, relocs, _, nRelocs, _, _ = _UNPACK_SEC(data, at)
		for r in range(nRelocs):
			relAt = relocs + 10 * r + 4
			index = _UNPACK_U32(data, relAt)[0]
			if index in newIndex:
				_PACK_U32(data, relAt, newIndex[index])
	_PACK_U32(data, 12, nSymbols + len(redirected))
	data[strtab:strtab] = extra
	out.write_bytes(data)
	return out, defined


def patchObject(path, hidden, statics, out):
	"""A copy of the object at path in which every relocation against one of these symbols refers instead to a new
	undefined external of the same name, which the image object defines at the engine's address:
	- the external definitions of `hidden` (functions to leave to the engine), which become static symbols of their
	  section (the code stays, dead);
	- the static data of `statics`, names symbols.txt maps: a file's `static` variable or a function's local static
	  is the engine's object, which the unit's functions that are not ours (NONMATCHING, EQUIVALENT left to the engine,
	  not reconstructed) keep using, so ours must use it too. The original declares them static (the compiler moves
	  their stores as it may only for a static), so the source cannot make them external.
	Returns the copy's path, or path itself when nothing is redirected."""
	out.parent.mkdir(parents=True, exist_ok=True)
	return _patchObjectAndCollect(path, hidden, statics, out)[0]


def definedSymbols(objects):
	names = set()
	for path in objects:
		obj = objcmp.Coff(path)
		for name, value, section, storage in obj.symbols:
			if section > 0 and storage == coff.IMAGE_SYM_CLASS_EXTERNAL:
				names.add(name)
	return names


def buildImageObject(pe, slots, exports, symbols, replaced, path, dataSizes=None):
	base = pe.OPTIONAL_HEADER.ImageBase
	image = pe.get_memory_mapped_image()
	writer = coff.CoffWriter()
	layout = []  # (start VA, end VA, Section or None)
	# The image's sections must stay apart from our objects' .text/.rdata/.data (and from the import tables link.exe
	# merges into .rdata), first and contiguous, at the original addresses whatever we add. link.exe's own section
	# ordering depends on section flags, so they use its documented grouping instead: ".o$1", ".o$2", ".o$3" become
	# one output section ".o", ordered by the suffix, each part page-aligned like the original sections.
	# The output section is read/write/execute; tools/delink/relink.py does not split it again.
	flagsByName = {".text": (".o$1", coff.CODE | coff.IMAGE_SCN_MEM_WRITE | coff.IMAGE_SCN_CNT_INITIALIZED_DATA),
		".rdata": (".o$2", coff.DATA | coff.IMAGE_SCN_MEM_EXECUTE | coff.IMAGE_SCN_CNT_CODE),
		".data": (".o$3", coff.DATA | coff.IMAGE_SCN_MEM_EXECUTE | coff.IMAGE_SCN_CNT_CODE)}
	for s in pe.sections:
		name = s.Name.rstrip(b"\0").decode()
		start = base + s.VirtualAddress
		end = start + s.Misc_VirtualSize
		if name in flagsByName:
			data = image[s.VirtualAddress:s.VirtualAddress + s.Misc_VirtualSize]
			section = writer.addSection(flagsByName[name][0], data, flagsByName[name][1])
			layout.append((start, end, section))
		else:
			layout.append((start, end, None))

	validLayout = [(start, end, section) for start, end, section in layout if section is not None]

	def place(va):
		for start, end, section in validLayout:
			if start <= va < end:
				return section, va - start
		for start, end, section in validLayout:  # one-past-the-end pointers
			if va == end:
				return section, va - start
		return None, None

	byAddress = {address: name for name, address in replaced.items()}
	# A replaced data object larger than a word is referenced inside too (a struct's members, an array's elements):
	# those references must reach our copy at the same offset, or the object is split between ours and the original's
	interiors = sorted((address, address + dataSizes[name], name) for name, address in replaced.items()
		if dataSizes and dataSizes.get(name, 0) > 1)
	interiorStarts, interiorMaxEnd = buildInteriorIndex(interiors)

	stats = {"section": 0, "import": 0, "imagebase": 0, "replaced": 0, "interior": 0, "unresolved": 0}
	redirects = []  # image sites now pointing at our code, for verify.py
	appendRedirect = redirects.append
	dir32 = coff.IMAGE_REL_I386_DIR32
	external = writer.external
	sectionSymbol = writer.sectionSymbol
	unpackU32 = _UNPACK_U32
	packU32 = _PACK_U32
	baseEnd = base + 0x1000
	hasInteriors = bool(interiors)
	for relocRva in readBaseRelocRvas(pe):
		siteVa = base + relocRva
		site, siteOffset = place(siteVa)
		if site is None:
			stats["unresolved"] += 1
			continue
		value = unpackU32(site.data, siteOffset)[0]
		if value in byAddress:
			name = byAddress[value]
			packU32(site.data, siteOffset, 0)
			site.relocations.append((siteOffset, external(name), dir32))
			stats["replaced"] += 1
			appendRedirect({"site": siteVa, "kind": "dir32", "symbol": name})
		else:
			if hasInteriors:
				intName, intOff = findInterior(value, interiors, interiorStarts, interiorMaxEnd)
			else:
				intName = None
			if intName is not None:
				packU32(site.data, siteOffset, intOff)  # x86 COFF DIR32: the addend is in place
				site.relocations.append((siteOffset, external(intName), dir32))
				stats["interior"] += 1
				appendRedirect({"site": siteVa, "kind": "dir32", "symbol": intName, "offset": intOff})
			elif value in slots:
				packU32(site.data, siteOffset, 0)
				site.relocations.append((siteOffset, external(slots[value]), dir32))
				stats["import"] += 1
			else:
				target, targetOffset = place(value)
				if target is not None:
					packU32(site.data, siteOffset, targetOffset)
					site.relocations.append((siteOffset, sectionSymbol(target), dir32))
					stats["section"] += 1
				elif base <= value < baseEnd:
					packU32(site.data, siteOffset, value - base)
					site.relocations.append((siteOffset, external("___ImageBase"), dir32))
					stats["imagebase"] += 1
				else:
					stats["unresolved"] += 1
					print(f"  unresolved absolute value 0x{value:08X} at 0x{siteVa:08X}")

	text = layout[0][2]
	textVa = layout[0][0]
	# A byte E8 / E9 inside the four bytes of an absolute reference already placed is an operand, not a call
	occupied = bytearray(len(text.data))
	for site, _, _ in text.relocations:
		occupied[site:site + 4] = b"\x01\x01\x01\x01"
	for at, destination in scanRel32(text.data, textVa, set(byAddress), occupied):
		struct.pack_into("<i", text.data, at, 0)
		text.relocations.append((at, writer.external(byAddress[destination]), coff.IMAGE_REL_I386_REL32))
		stats["replaced"] += 1
		appendRedirect({"site": textVa + at, "kind": "rel32", "symbol": byAddress[destination]})

	entry = base + pe.OPTIONAL_HEADER.AddressOfEntryPoint
	section, offset = place(entry)
	writer.define("_DllEntry@12", section, offset, function=True)
	for symbol, va in exports:
		if symbol in replaced:
			# an exported function of the engine that one of our objects defines: the object provides the export
			continue
		section, offset = place(va)
		writer.define(symbol, section, offset, function=section is text)
	exported = {symbol for symbol, _ in exports}
	if hasattr(pe, "DIRECTORY_ENTRY_LOAD_CONFIG"):
		section, offset = place(base + pe.OPTIONAL_HEADER.DATA_DIRECTORY[10].VirtualAddress)
		writer.define("__load_config_used", section, offset)
	# __fltused: every object with floating point references it so the CRT's float support is linked; the CRT is
	# already inside the image and the symbol's value is never read, so any address in the data does
	if "__fltused" not in symbols:
		section, offset = place(layout[2][0])
		writer.define("__fltused", section, offset)
	for name, va in symbols.items():
		if name in replaced or name in exported:
			continue
		section, offset = place(va)
		if section is not None:
			writer.define(name, section, offset, function=section is text)
	writer.write(path)
	return stats, redirects


def hiddenSymbols(symbols, equivalent, leaveToEngine=None):
	excluded = set(equivalent)
	if leaveToEngine:
		excluded |= set(leaveToEngine)
	return {name for name, address in symbols.items() if address in excluded}


def main():
	# @file reads the arguments from a file, one per line: the object list outgrows the Windows command line
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter,
		fromfile_prefix_chars="@")
	parser.add_argument("objects", nargs="*")
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--out")
	parser.add_argument("--no-equivalent", action="store_true",
		help="deprecated: EQUIVALENT functions are always left to the engine")
	parser.add_argument("--leave-to-engine", metavar="FILE",
		help="keep the engine's code for the functions at these addresses (one per line), e.g. to bisect a fault")
	args = parser.parse_args()
	out = pathlib.Path(args.out or ROOT / "build" / args.version / "relink").resolve()
	out.mkdir(parents=True, exist_ok=True)
	objects = [pathlib.Path(o).resolve() for o in args.objects]

	dllName = "prototypeenginef.dll"
	origPath = ROOT / "orig" / args.version / dllName
	pe = pefile.PE(str(origPath), fast_load=True)
	pe.parse_data_directories(directories=[
		pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"],
		pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXPORT"],
		pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_RESOURCE"],
		pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG"],
	])
	symbols = loadSymbols(args.version)
	equivalent, nonmatching = annotationAddresses()
	chosen = None
	if args.leave_to_engine:
		chosen = {int(line, 16) for line in pathlib.Path(args.leave_to_engine).read_text(encoding="utf-8").split() if line}
	hidden = hiddenSymbols(symbols, equivalent, chosen)
	print(f"{len(equivalent)} EQUIVALENT functions keep the engine's code ({len(hidden)} names)")
	if chosen:
		print(f"{len(chosen)} chosen functions keep the engine's code")
	statics = set(loadDataSizes(args.version, sized=False))
	patchedDir = out / "patched"
	patchedDir.mkdir(parents=True, exist_ok=True)
	with concurrent.futures.ThreadPoolExecutor() as executor:
		results = list(executor.map(
			lambda item: _patchObjectAndCollect(item[1], hidden, statics, patchedDir / f"{item[0]}_{item[1].name}"),
			enumerate(objects),
		))
	patched = [res[0] for res in results]
	ours = set()
	for _, defined in results:
		ours |= defined
	print(f"{sum(1 for a, b in zip(objects, patched) if a != b)} objects patched (statics shared with the engine, EQUIVALENT functions left to it)")
	objects = patched
	replaced = {name: symbols[name] for name in ours if name in symbols}
	print(f"{len(symbols)} known symbols, {len(replaced)} replaced by {len(objects)} objects")
	# a NONMATCHING function keeps the original; a definition left outside its #ifdef (an empty body) would replace it
	leaked = sorted((address, name) for name, address in replaced.items() if address in nonmatching)
	if leaked:
		for address, name in leaked:
			print(f"error: 0x{address:08X} {name} is NONMATCHING but our objects define it; put the whole definition"
				" inside #ifdef NONMATCHING")
		sys.exit(1)
	leakedEq = sorted((address, name) for name, address in replaced.items() if address in equivalent)
	if leakedEq:
		for address, name in leakedEq:
			print(f"error: 0x{address:08X} {name} is EQUIVALENT but our objects still define it")
		sys.exit(1)

	slots, libraries = buildImportLibraries(pe, out, origPath=origPath)
	exports = buildExportDef(pe, out, dllName)
	buildResources(pe, out)
	stats, redirects = buildImageObject(pe, slots, exports, symbols, replaced, out / "image.obj",
		loadDataSizes(args.version))
	print("relocations:", ", ".join(f"{k} {v}" for k, v in stats.items()))
	report = {"replaced": {name: address for name, address in sorted(replaced.items())}, "redirects": redirects}
	(out / "relink.json").write_text(json.dumps(report, separators=(",", ":")), encoding="utf-8")

	linkArgs = ["/DLL", "/NODEFAULTLIB", "/SAFESEH:NO", "/INCREMENTAL:NO", "/OPT:NOREF", "/OPT:NOICF",
		f"/BASE:0x{pe.OPTIONAL_HEADER.ImageBase:08X}", "/ENTRY:DllEntry", "/DEF:exports.def", "/MANIFEST:NO",
		f"/OUT:{dllName}", "/MAP:prototypeenginef.map", "/SUBSYSTEM:WINDOWS", "image.obj"]
	linkArgs += [str(o) for o in objects] + [str(lib) for lib in libraries] + ["resources.res"]
	runTool("link", linkArgs, out)
	stampLikeOriginal(pe, out / dllName)
	print(f"wrote {out / dllName}")


def stampLikeOriginal(original, path):
	"""Give the relinked DLL the original's COFF time stamp: tools (the d3d9 proxy's control channel among them)
	recognise the engine build by it, and our DLL is meant to stand in for that build."""
	stamp = original.FILE_HEADER.TimeDateStamp
	data = bytearray(path.read_bytes())
	peOffset = struct.unpack_from("<I", data, 0x3C)[0]
	struct.pack_into("<I", data, peOffset + 8, stamp)
	ours = pefile.PE(data=bytes(data), fast_load=True)
	ours.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXPORT"]])
	exportDirectory = ours.DIRECTORY_ENTRY_EXPORT.struct.get_file_offset()
	struct.pack_into("<I", data, exportDirectory + 4, original.DIRECTORY_ENTRY_EXPORT.struct.TimeDateStamp)
	path.write_bytes(data)


if __name__ == "__main__":
	main()
