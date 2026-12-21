"""A minimal writer for i386 COFF object files, enough to hand a delinked image to link.exe."""

import struct

IMAGE_FILE_MACHINE_I386 = 0x14C
IMAGE_REL_I386_DIR32 = 0x06
IMAGE_REL_I386_REL32 = 0x14
IMAGE_SCN_CNT_CODE = 0x00000020
IMAGE_SCN_CNT_INITIALIZED_DATA = 0x00000040
IMAGE_SCN_LNK_COMDAT = 0x00001000
IMAGE_SCN_ALIGN_16BYTES = 0x00500000
IMAGE_COMDAT_SELECT_NODUPLICATES = 1
IMAGE_SCN_ALIGN_4096BYTES = 0x00D00000
IMAGE_SCN_LNK_NRELOC_OVFL = 0x01000000
IMAGE_SCN_MEM_EXECUTE = 0x20000000
IMAGE_SCN_MEM_READ = 0x40000000
IMAGE_SCN_MEM_WRITE = 0x80000000
IMAGE_SYM_CLASS_EXTERNAL = 2
IMAGE_SYM_CLASS_STATIC = 3
IMAGE_SYM_DTYPE_FUNCTION = 0x20

CODE = IMAGE_SCN_CNT_CODE | IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_READ | IMAGE_SCN_ALIGN_4096BYTES
RDATA = IMAGE_SCN_CNT_INITIALIZED_DATA | IMAGE_SCN_MEM_READ | IMAGE_SCN_ALIGN_4096BYTES
DATA = IMAGE_SCN_CNT_INITIALIZED_DATA | IMAGE_SCN_MEM_READ | IMAGE_SCN_MEM_WRITE | IMAGE_SCN_ALIGN_4096BYTES


class Section:
	def __init__(self, name, data, flags):
		self.name = name
		self.data = bytearray(data)
		self.flags = flags
		self.relocations = []  # (offset, symbol index, type)
		self.number = 0
		self.selection = 0  # COMDAT selection (IMAGE_COMDAT_SELECT_*) when flags has IMAGE_SCN_LNK_COMDAT


class CoffWriter:
	def __init__(self):
		self.sections = []
		self.symbols = []  # (name, value, section number, type, storage class, aux bytes)
		self.symbolIndex = {}
		self.symbolCount = 0

	def addSection(self, name, data, flags):
		section = Section(name, data, flags)
		self.sections.append(section)
		section.number = len(self.sections)
		return section

	def _addSymbol(self, name, value, section, symType, storage, aux=b""):
		index = self.symbolCount
		self.symbolCount += 1 + len(aux) // 18
		self.symbols.append((name, value, section, symType, storage, aux))
		self.symbolIndex[name] = index
		return index

	def sectionSymbol(self, section):
		"""The section's static symbol (with its section-definition aux record). For a COMDAT section, call this right
		before defining the COMDAT symbol: COFF wants that symbol to follow the section symbol."""
		key = f"$section:{section.number}"
		if key not in self.symbolIndex:
			index = self.symbolCount
			self.symbolCount += 2
			self.symbols.append((section.name, 0, section.number, 0, IMAGE_SYM_CLASS_STATIC, bytes(18)))
			self.symbolIndex[key] = index
		return self.symbolIndex[key]

	def external(self, name):
		if name not in self.symbolIndex:
			self._addSymbol(name, 0, 0, IMAGE_SYM_DTYPE_FUNCTION, IMAGE_SYM_CLASS_EXTERNAL)
		return self.symbolIndex[name]

	def define(self, name, section, offset, function=False):
		if name in self.symbolIndex:
			raise ValueError(f"symbol {name} defined twice")
		return self._addSymbol(name, offset, section.number, IMAGE_SYM_DTYPE_FUNCTION if function else 0, IMAGE_SYM_CLASS_EXTERNAL)

	def write(self, path):
		for section in self.sections:
			self.sectionSymbol(section)
		headerSize = 20 + 40 * len(self.sections)
		blobs = []
		offset = headerSize
		layout = []
		packReloc = struct.Struct("<IIH").pack_into
		packSym = struct.Struct("<IhHBB").pack_into
		packU32x2 = struct.Struct("<II").pack_into
		for section in self.sections:
			raw = section.data
			relocs = sorted(section.relocations)
			count = len(relocs)
			flags = section.flags
			overflow = 1 if count > 0xFFFF else 0
			if overflow:
				flags |= IMAGE_SCN_LNK_NRELOC_OVFL
			relocBytes = bytearray((count + overflow) * 10)
			pos = 0
			if overflow:
				packReloc(relocBytes, 0, count + 1, 0, 0)
				pos = 10
			for at, symbol, kind in relocs:
				packReloc(relocBytes, pos, at, symbol, kind)
				pos += 10
			rawOffset = offset
			relocOffset = rawOffset + len(raw) if relocs else 0
			offset += len(raw) + len(relocBytes)
			layout.append((section, rawOffset, relocOffset, min(count, 0xFFFF), flags, len(raw)))
			blobs.append(raw)
			blobs.append(relocBytes)
		symtabOffset = offset
		strings = bytearray(4)
		totalRecords = sum(1 + (1 if aux else 0) for _, _, _, _, _, aux in self.symbols)
		symbolBytes = bytearray(totalRecords * 18)
		pos = 0
		for name, value, number, symType, storage, aux in self.symbols:
			encoded = name.encode("latin-1")
			if len(encoded) <= 8:
				symbolBytes[pos:pos + len(encoded)] = encoded
			else:
				packU32x2(symbolBytes, pos, 0, len(strings))
				strings += encoded + b"\0"
			if aux:
				section = self.sections[number - 1]
				count = len(section.relocations)
				packSym(symbolBytes, pos + 8, value, number, symType, storage, 1)
				struct.pack_into("<IHHIHB", symbolBytes, pos + 18, len(section.data), min(count, 0xFFFF), 0, 0, 0, section.selection)
				pos += 36
			else:
				packSym(symbolBytes, pos + 8, value, number, symType, storage, 0)
				pos += 18
		struct.pack_into("<I", strings, 0, len(strings))
		numberOfSymbols = len(symbolBytes) // 18
		with open(path, "wb") as f:
			f.write(struct.pack("<HHIIIHH", IMAGE_FILE_MACHINE_I386, len(self.sections), 0, symtabOffset, numberOfSymbols, 0, 0))
			for section, rawOffset, relocOffset, count, flags, size in layout:
				f.write(struct.pack("<8sIIIIIIHHI", section.name.encode("latin-1").ljust(8, b"\0"), 0, 0, size, rawOffset, relocOffset, 0, count, 0, flags))
			for blob in blobs:
				f.write(blob)
			f.write(symbolBytes)
			f.write(strings)
