"""Tests of the delinking tools on synthetic data (no original binary needed).

    python -m unittest discover tests
"""

import json
import pathlib
import struct
import sys
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "delink"))

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

import autokept  # noqa: E402
import autoclone  # noqa: E402
import autocluster  # noqa: E402
import automethod  # noqa: E402
import autoname  # noqa: E402
import autopermute  # noqa: E402
import autosynth  # noqa: E402
import coff  # noqa: E402
import datacheck  # noqa: E402
import llmdecomp  # noqa: E402
import objcmp  # noqa: E402
import reloccheck  # noqa: E402
import relink  # noqa: E402
import simindex  # noqa: E402
import verify  # noqa: E402
import worklist  # noqa: E402

sys.path.insert(0, str(ROOT / "tools" / "re"))
import abtest  # noqa: E402
import memdiff  # noqa: E402


class CoffWriterTest(unittest.TestCase):
	def writeAndRead(self, writer):
		with tempfile.TemporaryDirectory() as directory:
			path = pathlib.Path(directory) / "t.obj"
			writer.write(path)
			return objcmp.Coff(path)

	def testFunctionWithRelocations(self):
		writer = coff.CoffWriter()
		code = bytes.fromhex("e800000000c3")  # call rel32; ret
		text = writer.addSection(".text", code, coff.CODE)
		writer.sectionSymbol(text)
		writer.define("?f@@YAXXZ", text, 0, function=True)
		text.relocations.append((1, writer.external("?g@@YAXXZ"), coff.IMAGE_REL_I386_REL32))
		read = self.writeAndRead(writer)
		body, mask = read.function("?f@@YAXXZ")
		self.assertEqual(body, code)
		self.assertEqual(bytes(mask), bytes([0, 1, 1, 1, 1, 0]))
		names = [s[0] for s in read.symbols]
		self.assertIn("?g@@YAXXZ", names)

	def testRelocationOverflow(self):
		writer = coff.CoffWriter()
		data = writer.addSection(".data", bytes(4 * 70000), coff.DATA)
		symbol = writer.sectionSymbol(data)
		for k in range(70000):
			data.relocations.append((4 * k, symbol, coff.IMAGE_REL_I386_DIR32))
		with tempfile.TemporaryDirectory() as directory:
			path = pathlib.Path(directory) / "t.obj"
			writer.write(path)
			raw = path.read_bytes()
		_, _, _, _, _, relocs, _, count, _, flags = struct.unpack_from("<8sIIIIIIHHI", raw, 20)
		self.assertEqual(count, 0xFFFF)
		self.assertTrue(flags & coff.IMAGE_SCN_LNK_NRELOC_OVFL)
		self.assertEqual(struct.unpack_from("<I", raw, relocs)[0], 70001)

	def testComdatSymbolFollowsSectionSymbol(self):
		writer = coff.CoffWriter()
		text = writer.addSection(".text", b"\xc3", coff.CODE | coff.IMAGE_SCN_LNK_COMDAT)
		text.selection = coff.IMAGE_COMDAT_SELECT_NODUPLICATES
		sectionIndex = writer.sectionSymbol(text)
		functionIndex = writer.define("_f", text, 0, function=True)
		self.assertEqual(functionIndex, sectionIndex + 2)


class ImportNamingTest(unittest.TestCase):
	class Imp:
		def __init__(self, name, ordinal=None):
			self.name = name
			self.ordinal = ordinal

	def testNames(self):
		self.assertEqual(relink.importSymbol("KERNEL32.dll", self.Imp(b"Sleep"))[0], "__imp__Sleep")
		self.assertEqual(relink.importSymbol("MSVCR80.dll", self.Imp(b"_stricmp"))[0], "__imp___stricmp")
		self.assertEqual(relink.importSymbol("MSVCR80.dll", self.Imp(b"??2@YAPAXI@Z"))[0], "__imp_??2@YAPAXI@Z")
		symbol, line = relink.importSymbol("XINPUT1_3.dll", self.Imp(None, 2))
		self.assertEqual(symbol, "__imp__XINPUT1_3_ord2")
		self.assertTrue(line.endswith("@2 NONAME"))


class DatacheckUndersizedTest(unittest.TestCase):
	def setUp(self):
		self.base = 0x10000000
		self.textStart = 0x10001000
		self.textEnd = 0x10001100
		self.md = Cs(CS_ARCH_X86, CS_MODE_32)
		self.md.detail = True

	def check(self, image, funcs, relocs, address, extent):
		funcStarts = [f[0] for f in funcs]
		return datacheck.checkObjectAccesses(address, extent, relocs, image, self.base,
			self.textStart, self.textEnd, funcs, funcStarts, self.md, {}, {})

	def testThisPointerCatchesUndersizedSingleton(self):
		image = bytearray(0x1100)
		# 0x10001000: mov ecx, 0x11327664; call 0x10001014; ret
		caller = bytes.fromhex("B9 64 76 32 11 E8 0A 00 00 00 C3")
		# 0x10001014: mov [ecx], eax; mov [ecx+0x10], eax; ret
		ctor = bytes.fromhex("89 01 89 41 10 C3")
		image[0x1000:0x1000 + len(caller)] = caller
		image[0x1014:0x1014 + len(ctor)] = ctor
		funcs = [(0x10001000, len(caller)), (0x10001014, len(ctor))]
		relocs = {0x11327664: [0x10001001]}
		self.assertIsNotNone(self.check(image, funcs, relocs, 0x11327664, 1))
		self.assertIsNotNone(self.check(image, funcs, relocs, 0x11327664, 4))
		self.assertIsNone(self.check(image, funcs, relocs, 0x11327664, 0x14))

	def testThisPointerFollowsThunk(self):
		image = bytearray(0x1100)
		# 0x10001000: mov ecx, 0x11327664; call 0x10001010; ret
		caller = bytes.fromhex("B9 64 76 32 11 E8 06 00 00 00 C3")
		# 0x10001010: jmp 0x10001020
		thunk = bytes.fromhex("E9 0B 00 00 00")
		# 0x10001020: mov [ecx], eax; mov [ecx+0x10], eax; ret
		ctor = bytes.fromhex("89 01 89 41 10 C3")
		image[0x1000:0x1000 + len(caller)] = caller
		image[0x1010:0x1010 + len(thunk)] = thunk
		image[0x1020:0x1020 + len(ctor)] = ctor
		funcs = [(0x10001000, len(caller)), (0x10001020, len(ctor))]
		relocs = {0x11327664: [0x10001001]}
		self.assertIsNotNone(self.check(image, funcs, relocs, 0x11327664, 1))
		self.assertIsNone(self.check(image, funcs, relocs, 0x11327664, 0x14))

	def testWiderDirectMemoryAccess(self):
		image = bytearray(0x1100)
		# 0x10001000: mov eax, dword ptr [0x11200000]; lea edx, [0x11200004]; ret
		code = bytes.fromhex("A1 00 00 20 11 8D 15 04 00 20 11 C3")
		image[0x1000:0x1000 + len(code)] = code
		funcs = [(0x10001000, len(code))]
		relocs = {0x11200000: [0x10001001], 0x11200004: [0x10001007]}
		self.assertIsNotNone(self.check(image, funcs, relocs, 0x11200000, 1))
		self.assertIsNone(self.check(image, funcs, relocs, 0x11200000, 4))
		self.assertIsNone(self.check(image, funcs, relocs, 0x11200004, 1))

	def testSplitInteriorTableCaught(self):
		funcs = [(0x10D40000, 0x80), (0x10D40100, 0x40)]
		funcStarts = [0x10D40000, 0x10D40100]
		# Same function 0x10D40000 references 0x1131DAA0 and 0x1131DAA8 (interior)
		relocs = {0x1131DAA0: [0x10D40010], 0x1131DAA8: [0x10D40030],
			# Different function 0x10D40100 references 0x11275B94 (not the caller of 0x11275B90)
			0x11275B90: [0x10D40050], 0x11275B94: [0x10D40110]}
		mappedSet = {0x1131DAA0, 0x11275B90}
		found = datacheck.findSplitInterior(0x1131DAA0, 8, 0x20, None, relocs, mappedSet, funcs, funcStarts)
		self.assertIsNotNone(found)
		self.assertEqual(found[0], [0x1131DAA8])
		self.assertIsNone(datacheck.findSplitInterior(0x1131DAA0, 0x20, 0x20, None, relocs, mappedSet, funcs, funcStarts))
		self.assertIsNone(datacheck.findSplitInterior(0x11275B90, 4, 8, None, relocs, mappedSet, funcs, funcStarts))


class MemdiffTest(unittest.TestCase):
	def testDiffGroupsAndMapsSymbols(self):
		orig = bytearray(64)
		ours = bytearray(64)
		orig[0x10:0x18] = b"\x01\x02\x03\x04\x05\x06\x07\x08"
		orig[0x24:0x28] = b"\xAA\xBB\xCC\xDD"
		syms = [(0x11000010, "?gTable@engine@@3PAUEnumEntry@fight@@A", 8),
			(0x11000020, "?gFlags@engine@@3PAHA", 16)]
		total, masked, ranges = memdiff.diffMemory(bytes(orig), bytes(ours), 0x11000000, syms, {0x11000010})
		self.assertEqual(total, 12)
		self.assertEqual(masked, 0)
		self.assertEqual(len(ranges), 2)
		self.assertEqual(ranges[0][:2], (0x11000010, 8))
		self.assertTrue(ranges[0][7])
		self.assertEqual(ranges[0][4], "?gTable@engine@@3PAUEnumEntry@fight@@A")
		self.assertEqual(ranges[1][:2], (0x11000024, 4))
		self.assertEqual(ranges[1][6], 4)
		self.assertFalse(ranges[1][7])

	def testBaselineNoiseMasking(self):
		orig = bytearray(16)
		base = bytearray(16)
		ours = bytearray(16)
		# Timer byte at +0 differs between orig and baseline -> masked noise
		orig[0] = 10
		base[0] = 11
		ours[0] = 99
		# Real bug at +8: orig == base != ours -> reported
		orig[8:12] = b"\x01\x00\x00\x00"
		base[8:12] = b"\x01\x00\x00\x00"
		ours[8:12] = b"\x00\x00\x00\x00"
		syms = [(0x11000000, "?gTimer@engine@@3IA", 4), (0x11000008, "?gBug@engine@@3IA", 4)]
		total, masked, ranges = memdiff.diffMemory(bytes(orig), bytes(ours), 0x11000000, syms, set(), bytes(base))
		self.assertEqual(masked, 1)
		self.assertEqual(total, 1)
		self.assertEqual(len(ranges), 1)
		self.assertEqual(ranges[0][0], 0x11000008)

	def testOverlayReplacedData(self):
		buf = bytearray(32)
		buf[16:20] = b"\x05\x00\x00\x00"  # unreplaced global kept as-is
		syms = [(0x11000004, "?gTable@engine@@3PAHA", 8), (0x11000010, "?gOther@engine@@3HA", 4)]
		mapAddrs = {"?gTable@engine@@3PAHA": 0x11900000}
		live = {0x11900000: b"\x11\x22\x33\x44\x55\x66\x77\x88"}
		count = memdiff.overlayReplacedData(buf, 0x11000000, syms, mapAddrs, lambda va, sz: live[va][:sz])
		self.assertEqual(count, 1)
		self.assertEqual(bytes(buf[4:12]), b"\x11\x22\x33\x44\x55\x66\x77\x88")
		self.assertEqual(bytes(buf[16:20]), b"\x05\x00\x00\x00")


class AbtestSummaryTest(unittest.TestCase):
	def testBehavioralSummaryDetectsRegression(self):
		orig = {"label": "orig1", "driftM": 0.01, "walkM": 4.2, "maxJumpY": 3.5,
			"posFinal": (300.0, 30.0, -395.8), "yawFinal": 0.0, "elapsed": 40.0}
		good = {"label": "ours", "driftM": 0.02, "walkM": 4.1, "maxJumpY": 3.4,
			"posFinal": (300.0, 30.0, -395.9), "yawFinal": 0.0, "elapsed": 41.0}
		lines, ok = abtest.formatBehavioralSummary([orig, good])
		self.assertTrue(ok)
		self.assertIn("BEHAVIORAL CHECK: PASS", lines[-1])

		bad = {"label": "ours", "driftM": 5.4, "walkM": 1.0, "maxJumpY": 0.2,
			"posFinal": (300.0, 30.0, -390.0), "yawFinal": 0.0, "elapsed": 42.0}
		lines, ok = abtest.formatBehavioralSummary([orig, bad])
		self.assertFalse(ok)
		joined = "\n".join(lines)
		self.assertIn("DRIFT:", joined)
		self.assertIn("WALK:", joined)
		self.assertIn("JUMP:", joined)

	def testProxyIniGuardCreateAndRestore(self):
		with tempfile.TemporaryDirectory() as directory:
			copyDir = pathlib.Path(directory)
			iniPath = copyDir / "opprobe_d3d9.ini"

			# Case 1: absent before run -> created with background=1 and removed on exit
			with abtest.ProxyIniGuard(copyDir, enabled=True):
				content = iniPath.read_text(encoding="utf-8")
				self.assertIn("background=1", content)
				self.assertIn("windowed=1", content)
				self.assertIn("keepActive=1", content)
			self.assertFalse(iniPath.exists())

			# Case 2: already present -> overwritten temporarily and original bytes restored on exit
			original = b"[proxy]\nwindowed=0\nbackground=0\n"
			iniPath.write_bytes(original)
			with abtest.ProxyIniGuard(copyDir, enabled=True):
				self.assertIn("background=1", iniPath.read_text(encoding="utf-8"))
			self.assertEqual(iniPath.read_bytes(), original)


class RelinkEquivalentTest(unittest.TestCase):
	def testHiddenSymbolsAlwaysIncludesEquivalent(self):
		symbols = {
			"?matched@@YAXXZ": 0x10001000,
			"?equiv@@YAXXZ": 0x10002000,
			"?equivAlias@@YAXXZ": 0x10002000,
			"?chosen@@YAXXZ": 0x10003000,
		}
		self.assertEqual(
			relink.hiddenSymbols(symbols, {0x10002000}),
			{"?equiv@@YAXXZ", "?equivAlias@@YAXXZ"},
		)
		self.assertEqual(
			relink.hiddenSymbols(symbols, {0x10002000}, {0x10003000}),
			{"?equiv@@YAXXZ", "?equivAlias@@YAXXZ", "?chosen@@YAXXZ"},
		)

	def testPatchObjectStripsHiddenEquivalentSymbols(self):
		writer = coff.CoffWriter()
		text = writer.addSection(".text", b"\xc3\xc3", coff.CODE)
		writer.sectionSymbol(text)
		writer.define("?matched@@YAXXZ", text, 0, function=True)
		writer.define("?equiv@@YAXXZ", text, 1, function=True)
		with tempfile.TemporaryDirectory() as directory:
			srcObj = pathlib.Path(directory) / "unit.obj"
			outObj = pathlib.Path(directory) / "patched.obj"
			writer.write(srcObj)
			hidden = relink.hiddenSymbols({"?matched@@YAXXZ": 0x10001000, "?equiv@@YAXXZ": 0x10002000}, {0x10002000})
			patched = relink.patchObject(srcObj, hidden, set(), outObj)
			defined = relink.definedSymbols([patched])
			self.assertIn("?matched@@YAXXZ", defined)
			self.assertNotIn("?equiv@@YAXXZ", defined)

	def testNoCliFlagToReenableEquivalent(self):
		source = (ROOT / "tools" / "delink" / "relink.py").read_text(encoding="utf-8")
		self.assertNotIn("--with-equivalent", source)
		self.assertNotIn("--include-equivalent", source)


class RelinkFastPathsTest(unittest.TestCase):
	def testFindInteriorMatchesLinearScanDisjointAndOverlapping(self):
		def naive(value, interiors):
			for start, end, name in interiors:
				if start < value < end:
					return name, value - start
			return None, None

		# Empty
		starts, maxEnd = relink.buildInteriorIndex([])
		self.assertEqual(relink.findInterior(0x100, [], starts, maxEnd), (None, None))

		# Disjoint + overlapping + nested + identical starts
		interiors = sorted([
			(0x1000, 0x1010, "a"),
			(0x1010, 0x1020, "b"),
			(0x2000, 0x2050, "outer"),
			(0x2010, 0x2020, "inner_short"),
			(0x2010, 0x2040, "inner_long"),
			(0x2025, 0x2030, "deep"),
			(0x3000, 0x3008, "tail"),
		])
		starts, maxEnd = relink.buildInteriorIndex(interiors)
		probes = [
			0x0FFF, 0x1000, 0x1001, 0x100F, 0x1010, 0x1011, 0x101F, 0x1020,
			0x1FFF, 0x2000, 0x2001, 0x2010, 0x2011, 0x201F, 0x2020, 0x2025,
			0x2026, 0x2030, 0x203F, 0x2040, 0x204F, 0x2050,
			0x2FFF, 0x3000, 0x3007, 0x3008, 0x9000,
		]
		for value in probes:
			self.assertEqual(
				relink.findInterior(value, interiors, starts, maxEnd),
				naive(value, interiors),
				msg=f"mismatch for value=0x{value:X}",
			)

	def testReadBaseRelocRvasParsesHighlowBlocks(self):
		class FakeDir:
			def __init__(self, rva, size):
				self.VirtualAddress = rva
				self.Size = size

		class FakeOpt:
			def __init__(self, dirs):
				self.DATA_DIRECTORY = dirs

		class FakePe:
			def __init__(self, data, rva=0x5000):
				self._data = data
				dirs = [FakeDir(0, 0)] * 16
				dirs[relink.pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_BASERELOC"]] = FakeDir(rva, len(data))
				self.OPTIONAL_HEADER = FakeOpt(dirs)

			def get_data(self, rva, size):
				return self._data[:size]

		# Empty table
		self.assertEqual(relink.readBaseRelocRvas(FakePe(b"", rva=0)), [])

		# Block 1: page 0x1000, entries: HIGHLOW +0x04, ABSOLUTE +0x00, DIR64(type 10) +0x08, HIGHLOW +0x20
		entries1 = struct.pack("<HHHH", (3 << 12) | 0x04, (0 << 12) | 0x00, (10 << 12) | 0x08, (3 << 12) | 0x20)
		block1 = struct.pack("<II", 0x1000, 8 + len(entries1)) + entries1
		# Block 2: page 0x2000, entries: HIGHLOW +0xABC, ABSOLUTE padding +0x00
		entries2 = struct.pack("<HH", (3 << 12) | 0xABC, 0)
		block2 = struct.pack("<II", 0x2000, 8 + len(entries2)) + entries2
		# Sentinel zero block terminator
		sentinel = struct.pack("<II", 0, 0)

		rvas = relink.readBaseRelocRvas(FakePe(block1 + block2 + sentinel))
		self.assertEqual(rvas, [0x1004, 0x1020, 0x2ABC])

	def testVerifyDiffMaskedBytes(self):
		a = bytearray(range(256)) * 40  # 10240 bytes (> 2 chunks of 4096)
		b = bytearray(a)

		# Exact match
		self.assertEqual(verify.diffMaskedBytes(a, b, []), (0, []))

		# Diff inside masked 4-byte span is ignored
		b[10:14] = b"\xFF\xEE\xDD\xCC"
		self.assertEqual(verify.diffMaskedBytes(a, b, [10]), (0, []))

		# Diff outside masked span is detected across chunk boundary
		b[5000] ^= 0xFF
		b[9000] ^= 0x01
		count, first = verify.diffMaskedBytes(a, b, [10])
		self.assertEqual(count, 2)
		self.assertEqual(first, [(5000, a[5000], b[5000]), (9000, a[9000], b[9000])])

		# Truncates firstDiffs to limit while counting all diffs
		c = bytearray(a)
		for idx in range(15):
			c[100 + idx * 10] ^= 0x55
		count, first = verify.diffMaskedBytes(a, c, [], limit=10)
		self.assertEqual(count, 15)
		self.assertEqual(len(first), 10)
		self.assertEqual(first[0][0], 100)

	def testVerifyMapAddressesSkipsHeaderBeforePublicsByValue(self):
		mapText = (
			" prototypeenginef\n"
			" 0001:00000000 00000010 ?ShouldIgnore@@YAXXZ 10001000 f\n"
			"\n"
			"  Address         Publics by Value              Rva+Base       Lib:Object\n"
			"\n"
			" 0001:00000000       ?Kept@@YAXXZ              10001000 f   a.obj\n"
		)
		with tempfile.TemporaryDirectory() as td:
			p = pathlib.Path(td) / "test.map"
			p.write_text(mapText, encoding="latin-1")
			addrs = verify.mapAddresses(p)
		self.assertEqual(addrs, {"?Kept@@YAXXZ": 0x10001000})


class AutoKeptTest(unittest.TestCase):
	def testChooseOwnerPrefersClassAndAddressRange(self):
		unitStats = {
			"src/code/audio/other.cpp": {
				"minAddr": 0x105D0000, "maxAddr": 0x105D1000, "medianAddr": 0x105D0500,
				"stem": "other", "module": "audio", "text": "void foo() {}",
			},
			"src/code/music/cell.cpp": {
				"minAddr": 0x105DF000, "maxAddr": 0x105E1000, "medianAddr": 0x105E0000,
				"stem": "cell", "module": "music", "text": "class MGraphCell {};",
			},
		}
		owner = autokept.chooseOwner(
			["src/code/audio/other.cpp", "src/code/music/cell.cpp"],
			"??_GMGraphCell@music@@UAEPAXI@Z",
			0x105E0240,
			unitStats,
		)
		self.assertEqual(owner, "src/code/music/cell.cpp")

	def testAppendAnnotationsIdempotentAndLF(self):
		with tempfile.TemporaryDirectory() as directory:
			path = pathlib.Path(directory) / "unit.cpp"
			path.write_text("void f() {}\n", encoding="utf-8", newline="\n")
			added1 = autokept.appendAnnotations(path, [0x10002000, 0x10001000])
			added2 = autokept.appendAnnotations(path, [0x10001000, 0x10003000])
			self.assertEqual(added1, 2)
			self.assertEqual(added2, 1)
			raw = path.read_bytes()
			self.assertNotIn(b"\r\n", raw)
			self.assertTrue(raw.endswith(b"\n"))
			text = raw.decode("utf-8")
			self.assertEqual(text.count("// Kept copies"), 1)
			self.assertIn("// FUNCTION: ENGINE 0x10001000", text)
			self.assertIn("// FUNCTION: ENGINE 0x10002000", text)
			self.assertIn("// FUNCTION: ENGINE 0x10003000", text)


class AutoPermuteTest(unittest.TestCase):
	def testExtractFunctionFindsBodyAndEquivComment(self):
		src = (
			"// FUNCTION: ENGINE 0x10123450\n"
			"// EQUIVALENT: register scheduling\n"
			"// continuation line\n"
			"int Add(int a, int b)\n"
			"{\n"
			"\tif (a > 0) { return a + b; }\n"
			"\treturn b;\n"
			"}\n"
		)
		info = autopermute.extractFunction(src, 0x10123450)
		self.assertIsNotNone(info)
		self.assertIsNotNone(info["equivRange"])
		body = src[info["bodyOpen"]:info["bodyClose"] + 1]
		self.assertTrue(body.startswith("{"))
		self.assertTrue(body.endswith("}"))
		stripped = autopermute.stripEquivalentComments(src, info["equivRange"])
		self.assertNotIn("EQUIVALENT", stripped)
		self.assertNotIn("continuation line", stripped)
		self.assertIn("// FUNCTION: ENGINE 0x10123450", stripped)

	def testMutationOperatorsGenerateValidVariants(self):
		body = "{\n\tint x = a + b;\n\tif (x != 0)\n\t{\n\t\treturn x < 10 ? 1 : 0;\n\t}\n\treturn 0;\n}"
		self.assertTrue(any("+" in tag for tag, _ in autopermute.mutateCommuteBinops(body)))
		self.assertTrue(any(tag == "split_decl" for tag, _ in autopermute.mutateDecls(body)))
		self.assertTrue(any(tag == "neq0_to_bool" for tag, _ in autopermute.mutateBoolForms(body)))
		self.assertTrue(any(tag == "flip_cmp" for tag, _ in autopermute.mutateComparisons(body)))
		self.assertTrue(any(tag == "tern_ret_to_if" for tag, _ in autopermute.mutateTernary(body)))
		self.assertTrue(any(tag == "int_to_uint" for tag, _ in autopermute.mutateIntTypes(body)))
		idxBody = "{\n\tint c = s[i];\n\treturn c;\n}"
		self.assertTrue(any(tag == "idx_to_deref_rev" for tag, _ in autopermute.mutateIndexing(idxBody)))
		self.assertTrue(any(tag == "idx_swap" for tag, _ in autopermute.mutateIndexing(idxBody)))
		self.assertTrue(any(tag == "inline_local" for tag, _ in autopermute.mutateLocalInline(idxBody)))
		self.assertTrue(any(tag == "add_const" for tag, _ in autopermute.mutateLocalInline(idxBody)))


class AutoPermuteV2Test(unittest.TestCase):
	def testAnalyzeDiffDetectsHints(self):
		orig = [("movsx", "eax, byte ptr [ecx + 4]"), ("ucomiss", "xmm0, xmm1"), ("je", "0x1000"), ("sub", "esp, 0x10")]
		ours = [("movzx", "eax, byte ptr [ecx + 4]"), ("ucomiss", "xmm1, xmm0"), ("jne", "0x1000"), ("sub", "esp, 0x14")]
		diffText, hints = autopermute.analyzeDiff(orig, ours, origSize=20, codeLen=22)
		self.assertIn("@@", diffText)
		self.assertIn("signedness", hints)
		self.assertIn("float_cmp", hints)
		self.assertIn("branch_polarity", hints)
		self.assertIn("stack_frame", hints)
		self.assertIn("size_delta", hints)

	def testNewMutatorsAndHintPriority(self):
		import random
		body = "{\n\tint x = (int)v;\n\tif (p != NULL)\n\t{\n\t\tx = x >> 2;\n\t\treturn true;\n\t}\n\treturn false;\n}"
		self.assertTrue(any(tag == "cast_int_to_uint" for tag, _ in autopermute.mutateSignedCasts(body)))
		self.assertTrue(any(tag == "neq_null_to_0" for tag, _ in autopermute.mutateNullAndZero(body)))
		self.assertTrue(any(tag == "ret_true_to_1" for tag, _ in autopermute.mutateNullAndZero(body)))
		scopedBody = "{\n\ta = 1;\n\tb = 2;\n\treturn a + b;\n}"
		self.assertTrue(any(tag == "wrap_scope" for tag, _ in autopermute.mutateScopes(scopedBody)))
		rng = random.Random(42)
		cands = autopermute.generateMutations(body, rng, maxCandidates=10, hints={"signedness"})
		self.assertTrue(cands)
		firstTags = [d for d, _ in cands[:4]]
		self.assertTrue(any("int" in t or "cast" in t for t in firstTags))

	def testBuildFragmentPreservesNamespaceAndTarget(self):
		text = (
			"#include \"a.h\"\n"
			"namespace ns\n"
			"{\n"
			"// FUNCTION: ENGINE 0x10001000\n"
			"int First() { return 1; }\n"
			"// FUNCTION: ENGINE 0x10002000\n"
			"int Target()\n"
			"{\n"
			"\treturn 2;\n"
			"}\n"
			"}\n"
		)
		info = autopermute.extractFunction(text, 0x10002000)
		frag = autopermute.buildFragment(text, info)
		self.assertIsNotNone(frag)
		pref, body, suff = frag
		joined = pref + body + suff
		self.assertIn("namespace ns", joined)
		self.assertNotIn("First()", joined)
		self.assertIn("Target()", joined)
		self.assertEqual(joined.count("{"), joined.count("}"))

	def testPatchCodeForDisasmResolvesRelocations(self):
		# `call rel32 (0); push imm32 (0); ret` at 0x10001000
		code = b"\xE8\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3"
		relocs = [(1, "?Callee@@YAXXZ", 0x14), (6, "?gData@@3HA", 0x06)]
		known = {"?Callee@@YAXXZ": 0x10002000, "?gData@@3HA": 0x10D00000}
		patched = autopermute.patchCodeForDisasm(code, relocs, 0x10001000, code, None, 0x10000000, known)
		md = Cs(CS_ARCH_X86, CS_MODE_32)
		insns = [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(patched, 0x10001000)]
		self.assertEqual(insns[0], "call 0x10002000")
		self.assertEqual(insns[1], "push 0x10d00000")
		self.assertEqual(insns[2], "ret")

	def testParseSymbolSizesOverridesTruncatedSize(self):
		text = (
			"?ResolveTarget@Reference@fight@@QAEPAVBranch@2@XZ = 0x105AA410 ; function size:0x64 | fight::Reference::ResolveTarget()\n"
			"?Global@engine@@3HA = 0x10D00000 ; data size:0x4\n"
		)
		parsed = autopermute.parseSymbolSizes(text)
		self.assertEqual(parsed, {0x105AA410: 0x64})


class AutoSynthTest(unittest.TestCase):
	def testClassifyCommonMicroPatterns(self):
		self.assertEqual(autosynth.classifyFunction(b"\xC3", 0x1000)["kind"], "empty_void")
		self.assertEqual(autosynth.classifyFunction(b"\x33\xC0\xC3", 0x1000)["kind"], "const_zero")
		rConst = autosynth.classifyFunction(b"\xB8\x40\x00\x00\x00\xC3", 0x1000)
		self.assertEqual(rConst["kind"], "const_int")
		self.assertEqual(rConst["cppBody"], "{ return 64; }")
		rGet = autosynth.classifyFunction(b"\x8B\x41\x10\xC3", 0x1000)
		self.assertEqual(rGet["kind"], "field_get_32")
		self.assertEqual(rGet["fieldAccesses"][0], (0x10, 4, False, "read"))
		rAddr = autosynth.classifyFunction(b"\x8D\x41\x04\xC3", 0x1000)
		self.assertEqual(rAddr["kind"], "field_addr")
		rFlt = autosynth.classifyFunction(b"\xD9\x41\x08\xC3", 0x1000)
		self.assertEqual(rFlt["kind"], "field_get_f32")
		self.assertTrue(rFlt["fieldAccesses"][0][2])
		rSet = autosynth.classifyFunction(b"\x8B\x44\x24\x04\x89\x41\x0C\xC2\x04\x00", 0x1000)
		self.assertEqual(rSet["kind"], "field_set")
		self.assertEqual(rSet["fieldAccesses"][0], (0x0C, 4, False, "write"))


class SimIndexTest(unittest.TestCase):
	def testExtractFeaturesAndNearestNeighbor(self):
		import numpy as np
		aBytes = b"\x56\x8B\xF1\x8B\x46\x08\x85\xC0\x74\x05\xE8\x00\x00\x00\x00\x5E\xC3"
		aTwin = b"\x56\x8B\xF1\x8B\x46\x0C\x85\xC0\x74\x05\xE8\x10\x00\x00\x00\x5E\xC3"
		bBytes = b"\xD9\x41\x04\xD8\x41\x08\xD9\x59\x0C\xC3"
		v1 = simindex.extractFeatures(aBytes, 0x1000)
		v2 = simindex.extractFeatures(aTwin, 0x2000)
		v3 = simindex.extractFeatures(bBytes, 0x3000)
		self.assertAlmostEqual(float(np.linalg.norm(v1)), 1.0, places=4)
		idx = simindex.SimIndex(
			np.vstack([v2, v3]),
			[
				{"addr": 0x2000, "size": len(aTwin), "src": "a.cpp", "sym": "TwinA", "sig": "void A()", "body": "{}"},
				{"addr": 0x3000, "size": len(bBytes), "src": "b.cpp", "sym": "OtherB", "sig": "float B()", "body": "{}"},
			],
		)
		hits = idx.query(aBytes, 0x1000, topK=2)
		self.assertEqual(hits[0]["addr"], 0x2000)
		self.assertGreater(hits[0]["score"], hits[1]["score"])


class LlmDecompTest(unittest.TestCase):
	def testExtractCppCandidateStripsThinkAndSignature(self):
		reply = (
			"<think>analyze registers carefully</think>\n"
			"Here is the body:\n"
			"```cpp\n"
			"int Foo::Bar(int x)\n"
			"{\n"
			"\tif (x > 0) { return x; }\n"
			"\treturn 0;\n"
			"}\n"
			"```\n"
		)
		body = llmdecomp.extractCppCandidate(reply)
		self.assertIsNotNone(body)
		self.assertTrue(body.startswith("{"))
		self.assertTrue(body.endswith("}"))
		self.assertNotIn("Foo::Bar", body)
		self.assertIn("return x;", body)

	def testFormatSafeDraftUsesNonmatchingAndDraftMarker(self):
		draft = llmdecomp.formatSafeDraft(0x10123450, "int Foo()", "{ return 1; }", 72.5, "test")
		self.assertIn("#ifdef NONMATCHING", draft)
		self.assertIn("// DRAFT: ENGINE 0x10123450", draft)
		self.assertNotIn("// FUNCTION: ENGINE", draft)
		self.assertIn("#endif", draft)

	def testParseChatResponseOpenAiAndOllama(self):
		openaiData = {"choices": [{"message": {"content": "```cpp\n{ return 42; }\n```"}}]}
		ollamaData = {"message": {"content": "```cpp\n{ return 7; }\n```"}}
		self.assertEqual(llmdecomp.parseChatResponse(openaiData, wire="openai"), "```cpp\n{ return 42; }\n```")
		self.assertEqual(llmdecomp.parseChatResponse(ollamaData, wire="ollama"), "```cpp\n{ return 7; }\n```")
		self.assertEqual(llmdecomp.parseChatResponse({}, wire="openai"), "")
		self.assertEqual(llmdecomp.parseChatResponse({}, wire="ollama"), "")

	def testParseOpenCodeStream(self):
		lines = [
			"not json noise",
			'{"type":"text","part":{"type":"text","text":"```cpp\\n{ "}}',
			'{"type":"text","text":"return 1; }\\n```"}',
			'{"type":"step_finish","part":{"tokens":{"input":120,"output":25,"reasoning":10,"cache":{"read":40}}}}',
		]
		text, errs, tokens = llmdecomp.parseOpenCodeStream(lines)
		self.assertEqual(text, "```cpp\n{ return 1; }\n```")
		self.assertEqual(errs, [])
		self.assertEqual(tokens["input"], 120)
		self.assertEqual(tokens["output"], 25)
		self.assertEqual(tokens["reasoning"], 10)
		self.assertEqual(tokens["cache_read"], 40)
		_, errs2, _ = llmdecomp.parseOpenCodeStream(['{"type":"error","error":{"message":"rate limit"}}'])
		self.assertEqual(len(errs2), 1)

	def testIsBetterPrefersHigherBytePct(self):
		self.assertFalse(llmdecomp._isBetter(97.9, 99.5, 100.0, 95.0))
		self.assertTrue(llmdecomp._isBetter(100.0, 95.0, 97.9, 99.5))
		self.assertTrue(llmdecomp._isBetter(96.0, 97.0, 96.0, 96.5))
		self.assertFalse(llmdecomp._isBetter(96.0, 96.0, 96.0, 96.5))


class WorklistTest(unittest.TestCase):
	def testAssignTierAllCategories(self):
		self.assertEqual(worklist.assignTier({"symbol": "?Foo@@YAXXZ", "size": 4, "pattern": "empty_void", "synth_cpp": "{}"}), "T1_micro_named")
		self.assertEqual(worklist.assignTier({"symbol": "?Bar@@YAXXZ", "size": 120, "twin_score": 0.95}), "T2_twin92_named")
		self.assertEqual(worklist.assignTier({"symbol": "", "size": 80, "twin_score": 0.94}), "T3_twin92_unnamed")
		self.assertEqual(worklist.assignTier({"symbol": "", "size": 8, "vft_class": "Foo", "pattern": "field_get_32"}), "T4_micro_vft")
		self.assertEqual(worklist.assignTier({"symbol": "", "size": 8, "vft_class": "", "pattern": "const_zero"}), "T5_micro_free")
		self.assertEqual(worklist.assignTier({"symbol": "?Big@@YAXXZ", "size": 300, "twin_score": 0.50}), "T6_named_other")
		self.assertEqual(worklist.assignTier({"symbol": "", "size": 300, "vft_class": "Foo", "twin_score": 0.50}), "T7_vft_other")
		self.assertEqual(worklist.assignTier({"symbol": "", "size": 300, "vft_class": "", "twin_score": 0.50}), "T8_unnamed_other")

	def testFormatBatchMarkdownIncludesDisasmAndTwin(self):
		simMeta = [{"addr": 0x10002000, "src": "src/code/a.cpp", "sig": "int Twin()", "body": "{ return 42; }"}]
		items = [{
			"address": "0x10001000", "size": 6, "tier": "T2_twin92_named",
			"symbol": "?Foo@@YAHXZ", "demangled": "int Foo()",
			"vft_class": "Cls", "vft_slot": "3", "pattern": "const_int",
			"synth_cpp": "{ return 42; }", "notes": "42",
			"twin_score": 0.98, "twin_addr": "0x10002000", "twin_size": 6,
			"twin_src": "src/code/a.cpp", "_twinIdx": 0,
		}]
		mdText = worklist.formatBatchMarkdown(1, "src/code/a.cpp", items, simMeta, {"0x10001000": "  10001000  mov eax, 0x2a"})
		self.assertIn("# Batch 001", mdText)
		self.assertIn("0x10001000", mdText)
		self.assertIn("mov eax, 0x2a", mdText)
		self.assertIn("Matched twin reference:", mdText)
		self.assertIn("return 42;", mdText)


class AutoNameTest(unittest.TestCase):
	def testShortClassNameStripsTemplates(self):
		self.assertEqual(autoname._shortClassName("GImage"), "GImage")
		self.assertEqual(autoname._shortClassName("proto::fightitems::Action"), "Action")
		self.assertEqual(autoname._shortClassName("Closure4<class proto::TimeBubbleManager,int,float>"), "Closure4")
		self.assertEqual(autoname._shortClassName("fight::PropertyBranch<class proto::scenario::Transition>"), "PropertyBranch")

	def testExtractMethodNameFiltersPlaceholdersAndDestructors(self):
		self.assertEqual(autoname._extractMethodName("public: virtual void __thiscall engine::Behaviour::Update(float)"), "Update")
		self.assertIsNone(autoname._extractMethodName("public: virtual void __thiscall engine::Behaviour::Slot7(void)"))
		self.assertIsNone(autoname._extractMethodName("public: virtual void * __thiscall Foo::`scalar deleting destructor'(unsigned int)"))
		self.assertIsNone(autoname._extractMethodName("public: void __thiscall Foo::destructor'()"))

	def testRecordKeepsHigherConfidenceAndPriority(self):
		store = {}
		autoname._record(store, 0x10001000, "vft_slot", 0.60, "Foo::Slot0", "low")
		autoname._record(store, 0x10001000, "reg_table", 0.95, "appendText", "table")
		autoname._record(store, 0x10001000, "vft_inherit", 0.95, "Foo::Other", "inherit")
		self.assertEqual(store[0x10001000]["proposed_name"], "appendText")
		self.assertEqual(store[0x10001000]["pass"], "reg_table")


class AutoCloneTest(unittest.TestCase):
	def testBuildSignatureFromDemangled(self):
		sig1, ns1 = autoclone.buildSignatureFromDemangled("void __cdecl audio::SetToolMode(bool)")
		self.assertEqual(sig1, "void SetToolMode(bool a0)")
		self.assertEqual(ns1, "audio")
		sig2, ns2 = autoclone.buildSignatureFromDemangled(
			"public: void __thiscall audio::MixStrip::SetMuted(bool)",
			twinSig="void MixStrip::SetMuted(bool muted)",
		)
		self.assertEqual(sig2, "void MixStrip::SetMuted(bool muted)")
		self.assertEqual(ns2, "audio")
		sig3, ns3 = autoclone.buildSignatureFromDemangled("public: virtual int __thiscall fight::Foo::Bar(void)const")
		self.assertEqual(sig3, "int Foo::Bar() const")
		self.assertEqual(ns3, "fight")

	def testInsertIntoUnitPlacesInsideNamespace(self):
		text = "namespace foo\n{\n\tint A() { return 1; }\n}\n"
		updated = autoclone.insertIntoUnit(text, "foo", "\tint B() { return 2; }")
		self.assertLess(updated.index("int B()"), updated.rindex("}"))
		self.assertEqual(updated.count("{"), updated.count("}"))

	def testAdaptTwinBodyReplacesDifferingImmediate(self):
		# `mov eax, [ecx + 0x10]; ret` vs `mov eax, [ecx + 0x14]; ret`
		twinBytes = b"\x8B\x41\x10\xC3"
		targBytes = b"\x8B\x41\x14\xC3"
		twinBody = "{ return *(int*)((char*)this + 0x10); }"
		variants = autoclone.adaptTwinBody(twinBody, twinBytes, 0x1000, targBytes, 0x2000)
		self.assertTrue(variants)
		self.assertTrue(any("0x14" in body for _, body in variants))

	def testBuildSignatureNestedNamespaces(self):
		sig1, ns1 = autoclone.buildSignatureFromDemangled(
			"public: virtual bool __thiscall proto::fightitems::motion::GrabButtonStruggleAction::Slot5(int,float)"
		)
		self.assertEqual(ns1, "proto::fightitems::motion")
		self.assertEqual(sig1, "bool GrabButtonStruggleAction::Slot5(int a0, float a1)")

		sig2, ns2 = autoclone.buildSignatureFromDemangled(
			"public: void __thiscall pure3d::visibility::BitSet::CopyFrom(struct pure3d::visibility::BitSet const *)"
		)
		self.assertEqual(ns2, "pure3d::visibility")
		self.assertEqual(sig2, "void BitSet::CopyFrom(pure3d::visibility::BitSet const* a0)")

		sig3, ns3 = autoclone.buildSignatureFromDemangled(
			"public: virtual __thiscall proto::fightitems::motion::Track::~Track(void)"
		)
		self.assertEqual(ns3, "proto::fightitems::motion")
		self.assertEqual(sig3, "Track::~Track()")

		sig4, ns4 = autoclone.buildSignatureFromDemangled(
			"public: void __thiscall OuterClass::InnerClass::Run(void)"
		)
		self.assertEqual(ns4, "")
		self.assertEqual(sig4, "void OuterClass::InnerClass::Run()")

	def testInsertIntoUnitNestedNamespaces(self):
		# Multiple sibling proto blocks: must pick the one containing fightitems::motion (ignoring comments)
		text = (
			"// namespace proto { namespace fightitems { namespace motion { } } }\n"
			"namespace proto\n{\n\tnamespace other\n\t{\n\t\tint X() { return 0; }\n\t}\n}\n"
			"namespace proto\n{\n\tnamespace fightitems\n\t{\n\t\tnamespace motion\n\t\t{\n\t\t\tint A() { return 1; }\n\t\t}\n\t}\n}\n"
		)
		updated = autoclone.insertIntoUnit(text, "proto::fightitems::motion", "\t\t\tint B() { return 2; }")
		self.assertEqual(updated.count("{"), updated.count("}"))
		self.assertGreater(updated.index("int B()"), updated.index("int A()"))
		self.assertLess(updated.index("int B()"), updated.rindex("}"))

		# Partially existing namespace: opens only missing innermost segment
		partial = "namespace proto\n{\n\tnamespace fightitems\n\t{\n\t\tint A() { return 1; }\n\t}\n}\n"
		updatedPartial = autoclone.insertIntoUnit(partial, "proto::fightitems::motion", "\tint B() { return 2; }")
		self.assertEqual(updatedPartial.count("{"), updatedPartial.count("}"))
		self.assertIn("namespace motion", updatedPartial)
		self.assertEqual(updatedPartial.count("namespace proto"), 1)
		self.assertEqual(updatedPartial.count("namespace fightitems"), 1)

		# Missing namespace chain: opens all levels cleanly
		empty = "int Top() { return 0; }\n"
		updatedEmpty = autoclone.insertIntoUnit(empty, "proto::fightitems::motion", "\tint C() { return 3; }")
		self.assertEqual(updatedEmpty.count("{"), updatedEmpty.count("}"))
		self.assertIn("namespace proto", updatedEmpty)
		self.assertIn("namespace fightitems", updatedEmpty)
		self.assertIn("namespace motion", updatedEmpty)

	def testUnnamedSandboxStubGeneration(self):
		# empty_void with ret 4 -> __thiscall with 1 arg
		src, tag, cc = autoclone.buildUnnamedStubSource({"pattern": "empty_void", "notes": "4"}, b"\xC2\x04\x00", 0x1000)
		self.assertEqual(cc, "__thiscall")
		self.assertIn("void Probe(int a0);", src)
		# empty_void with ret -> __cdecl with 0 args
		src, tag, cc = autoclone.buildUnnamedStubSource({"pattern": "empty_void"}, b"\xC3", 0x1000)
		self.assertEqual(cc, "__cdecl")
		self.assertIn("void __cdecl AutoProbe()", src)
		# const_zero / const_int / const_float
		src, _, _ = autoclone.buildUnnamedStubSource({"pattern": "const_zero"}, b"\x33\xC0\xC3", 0x1000)
		self.assertIn("return 0;", src)
		src, _, _ = autoclone.buildUnnamedStubSource({"pattern": "const_int", "notes": "64"}, b"\xB8\x40\x00\x00\x00\xC3", 0x1000)
		self.assertIn("return 64;", src)
		src, _, _ = autoclone.buildUnnamedStubSource({"pattern": "const_float", "notes": "1.0f"}, b"\xD9\xE8\xC3", 0x1000)
		self.assertIn("return 1.0f;", src)
		# field_get_32 / 16 / 8 / f32 / addr / set
		src, _, _ = autoclone.buildUnnamedStubSource({"pattern": "field_get_32", "notes": "+0x18 (4B)"}, b"\x8B\x41\x18\xC3", 0x1000)
		self.assertIn("*(int*)((char*)this + 0x18)", src)
		src, _, _ = autoclone.buildUnnamedStubSource({"pattern": "field_get_16", "notes": "+0x4 (2B)"}, b"\x66\x8B\x41\x04\xC3", 0x1000)
		self.assertIn("*(unsigned short*)((char*)this + 0x4)", src)
		src, _, _ = autoclone.buildUnnamedStubSource({"pattern": "field_get_16", "notes": "+0x24 (2B)"}, b"\x0F\xBF\x41\x24\xC3", 0x1000)
		self.assertIn("*(short*)((char*)this + 0x24)", src)
		src, _, _ = autoclone.buildUnnamedStubSource({"pattern": "field_get_8", "notes": "+0xD1 (1B)"}, b"\x8A\x81\xD1\x00\x00\x00\xC3", 0x1000)
		self.assertIn("*(unsigned char*)((char*)this + 0xD1)", src)
		src, _, _ = autoclone.buildUnnamedStubSource({"pattern": "field_get_f32", "notes": "+0x4 float"}, b"\xD9\x41\x04\xC3", 0x1000)
		self.assertIn("*(float*)((char*)this + 0x4)", src)
		src, _, _ = autoclone.buildUnnamedStubSource({"pattern": "field_addr", "notes": "&this+0xB0"}, b"\x8D\x81\xB0\x00\x00\x00\xC3", 0x1000)
		self.assertIn("(void*)((char*)this + 0xB0)", src)
		src, _, _ = autoclone.buildUnnamedStubSource({"pattern": "field_set", "notes": "+0x10 (4B)"}, b"\x8B\x44\x24\x04\x89\x41\x10\xC2\x04\x00", 0x1000)
		self.assertIn("void Probe(int a0);", src)
		self.assertIn("*(int*)((char*)this + 0x10) = a0;", src)
		# field_set 1B
		src, _, _ = autoclone.buildUnnamedStubSource({"pattern": "field_set", "notes": "+0x8E (1B)"}, b"\x8A\x44\x24\x04\x88\x81\x8E\x00\x00\x00\xC2\x04\x00", 0x1000)
		self.assertIn("void Probe(unsigned char a0);", src)
		self.assertIn("*(unsigned char*)((char*)this + 0x8E) = a0;", src)

	def testUnnamedSandboxTwinHandlingAndScoring(self):
		# Self-contained twin builds standalone probe; external-header twin skips cleanly
		twins = {
			0x2000: {"addr": 0x2000, "size": 4, "sig": "int Add(int a, int b)", "body": "{ return a + b; }"},
			0x3000: {"addr": 0x3000, "size": 8, "sig": "math::Triangle Foo::Get()", "body": "{ math::Triangle t; return t; }"},
		}
		srcOk, tagOk, ccOk = autoclone.buildUnnamedStubSource(
			{"pattern": "other", "twin_addr": "0x2000", "twin_score": "0.95"},
			b"\x8B\x44\x24\x04\x03\x44\x24\x08\xC3", 0x1000, twinByAddr=twins,
		)
		self.assertIsNotNone(srcOk)
		self.assertEqual(ccOk, "__cdecl")
		self.assertIn("return a + b;", srcOk)

		srcSkip, reasonSkip, _ = autoclone.buildUnnamedStubSource(
			{"pattern": "other", "twin_addr": "0x3000", "twin_score": "0.95"},
			b"\xC3", 0x1000, twinByAddr=twins,
		)
		self.assertIsNone(srcSkip)
		self.assertEqual(reasonSkip, "skipped_needs_headers")

		# Exact match ignoring relocation mask bytes
		sc1 = autoclone.scoreBytesAgainstOriginal(b"\xD9\x05\x00\x00\x00\x00\xC3", bytearray([0, 0, 1, 1, 1, 1, 0]), b"\xD9\x05\xE0\x77\xD9\x10\xC3")
		self.assertTrue(sc1["exact"])
		self.assertEqual(sc1["bytePct"], 100.0)

		# Size mismatch -> not exact
		sc2 = autoclone.scoreBytesAgainstOriginal(b"\x8B\x41\x10\xC3", bytearray(4), b"\x8B\x41\x10\xC2\x04\x00")
		self.assertFalse(sc2["exact"])
		self.assertAlmostEqual(sc2["bytePct"], 50.0, places=3)

		# One-byte diff -> not exact
		sc3 = autoclone.scoreBytesAgainstOriginal(b"\x8B\x41\x10\xC3", bytearray(4), b"\x8B\x41\x14\xC3")
		self.assertFalse(sc3["exact"])
		self.assertAlmostEqual(sc3["bytePct"], 75.0, places=3)

		# findProbeComdat finds emitted .text function symbol
		writer = coff.CoffWriter()
		text = writer.addSection(".text", b"\xC3", coff.CODE | coff.IMAGE_SCN_LNK_COMDAT)
		writer.sectionSymbol(text)
		writer.define("?Probe@__AutoProbe@@QAEXXZ", text, 0, function=True)
		with tempfile.TemporaryDirectory() as td:
			objPath = pathlib.Path(td) / "probe.obj"
			writer.write(objPath)
			self.assertEqual(autoclone.findProbeComdat(objcmp.Coff(objPath)), "?Probe@__AutoProbe@@QAEXXZ")


class AutoClusterTest(unittest.TestCase):
	def testScopeComponentsOfQualifiedAndTemplateNames(self):
		if sys.platform != "win32":
			self.skipTest("scopeComponents undecorates with dbghelp")
		self.assertEqual(autocluster.scopeComponents("?InvSqrt@math@@YAMM@Z"), ["math"])
		self.assertEqual(autocluster.scopeComponents(
			"?GetType@?$MetaEnum@W4AudioFileType@audio@@@om@@UAEPBVtype_info@@XZ"), ["om"])
		# Every plain-identifier scope, the class included: namespaceOf keeps only what the unit opens
		self.assertEqual(autocluster.scopeComponents(
			"?Slot5@GrabButtonStruggleAction@motion@fightitems@proto@@UAE_NHM@Z"),
			["proto", "fightitems", "motion", "GrabButtonStruggleAction"])
		self.assertEqual(autocluster.scopeComponents("?Get@Inner@Outer@ns@@QAEHXZ"), ["ns", "Outer", "Inner"])
		# A template instantiation is where the chain stops: nothing nested in it can be a namespace
		self.assertEqual(autocluster.scopeComponents(
			"?Invoke@?$MetaMethod1@VFoo@audio@@@om@@QAEXXZ"), ["om"])

	def testNamespaceOfKeepsOnlyChainsTheUnitOpens(self):
		text = "namespace proto\n{\n\tnamespace motion\n\t{\n\t\tint A() { return 1; }\n\t}\n}\n"
		self.assertEqual(autocluster.namespaceOf(["proto", "motion"], text), "proto::motion")
		self.assertEqual(autocluster.namespaceOf(["proto", "fightitems"], text), "proto")
		self.assertEqual(autocluster.namespaceOf(["audio"], text), "")

	def testInferNamespaceVotesWithNearestNeighbours(self):
		text = "namespace om\n{\n\tint A() { return 1; }\n}\n\nnamespace audio\n{\n\tint B() { return 2; }\n}\n"
		names = {0x1000: ["?A@om@@YAHXZ"], 0x1010: ["?B@audio@@YAHXZ"], 0x1020: ["?C@audio@@YAHXZ"]}
		self.assertEqual(autocluster.inferNamespace(0x1018, [0x1000, 0x1010, 0x1020], names, text), "audio")
		self.assertEqual(autocluster.inferNamespace(0x900, [0x1000], names, text), "om")
		# A neighbour whose namespace the unit only uses gives no vote: two opened namespaces leave it ambiguous
		self.assertIsNone(autocluster.inferNamespace(0x1018, [0x2000], {0x2000: ["?D@mgraph@@YAHXZ"]}, text))
		# With one opened namespace that one stands in, with none the global scope is the answer
		single = "namespace proto\n{\n\tint A() { return 1; }\n}\n"
		self.assertEqual(autocluster.inferNamespace(0x1018, [0x2000], {0x2000: ["?D@mgraph@@YAHXZ"]}, single), "proto")
		self.assertEqual(autocluster.inferNamespace(0x1018, [0x2000], {0x2000: ["?D@mgraph@@YAHXZ"]}, "int A();\n"), "")
		self.assertEqual(autocluster.unitNamespaces(text), ["audio", "om"])

	def testFunctionBlockIsAllmanAndIndented(self):
		block = autocluster.functionBlock(0x10AB6580, "int", "{ return 0; }", "Unknown10AB6580", indent=1)
		self.assertEqual(block.splitlines(), [
			"\t// FUNCTION: ENGINE 0x10AB6580",
			"\tint Unknown10AB6580()",
			"\t{",
			"\t\treturn 0;",
			"\t}",
		])
		empty = autocluster.functionBlock(0x10AB6590, "void", "{}", "Unknown10AB6590")
		self.assertEqual(empty.splitlines(), ["// FUNCTION: ENGINE 0x10AB6590", "void Unknown10AB6590()", "{", "}"])

	def testRelocationProblemsRejectHardCodedAddresses(self):
		class FakeCoff:
			def __init__(self, relocs):
				self._relocs = relocs

			def relocations(self, symbol):
				return self._relocs

		# `mov eax, 0x10D902E5; ret`: the engine relocates the word at +1, a literal of ours does not
		problems = autocluster.relocationProblems(FakeCoff([]), "?f@@YAHXZ", 0x10AB7C20, 6, [0x10AB7C21])
		self.assertEqual(len(problems), 1)
		self.assertIn("hard-coded address", problems[0])
		# `fld dword ptr [__real@...]`: our object relocates the same word, so it is a value we can compare
		ours = FakeCoff([(2, "__real@00000000", 0x06)])
		self.assertEqual(autocluster.relocationProblems(ours, "?f@@YAMXZ", 0x104541A0, 10, [0x104541A2]), [])
		# A relocation outside the function is none of its business
		self.assertEqual(autocluster.relocationProblems(FakeCoff([]), "?f@@YAXXZ", 0x1000, 4, [0x1004, 0x2000]), [])

	def testLoadCandidatesKeepsOnlyParameterlessProbesOfWantedPatterns(self):
		report = {"results": [
			{"status": "exact_bytes_100", "callingConv": "__cdecl", "pattern": "empty_void", "address": "0x10001000",
				"size": 1, "tag": "sandbox_empty_void", "body": "void __cdecl AutoProbe()\n{}"},
			{"status": "exact_bytes_100", "callingConv": "__cdecl", "pattern": "const_zero", "address": "0x10001010",
				"size": 3, "tag": "sandbox_const_zero", "body": "int __cdecl AutoProbe()\n{ return 0; }"},
			# a probe with parameters: the free-function signature would be a second guess
			{"status": "exact_bytes_100", "callingConv": "__cdecl", "pattern": "empty_void", "address": "0x10001020",
				"size": 1, "tag": "x", "body": "void __cdecl AutoProbe(int a0)\n{}"},
			# a method probe, and a pattern we did not ask for
			{"status": "exact_bytes_100", "callingConv": "__thiscall", "pattern": "field_get_32",
				"address": "0x10001030", "size": 4, "tag": "x", "body": "struct __AutoProbe {};"},
			{"status": "exact_bytes_100", "callingConv": "__cdecl", "pattern": "zero_ctor", "address": "0x10001040",
				"size": 8, "tag": "x", "body": "void __cdecl AutoProbe()\n{}"},
			# not verified
			{"status": "warm_70_99", "callingConv": "__cdecl", "pattern": "empty_void", "address": "0x10001050",
				"size": 1, "tag": "x", "body": "void __cdecl AutoProbe()\n{}"},
		]}
		with tempfile.TemporaryDirectory() as directory:
			path = pathlib.Path(directory) / "report.json"
			path.write_text(json.dumps(report), encoding="utf-8")
			candidates = autocluster.loadCandidates(path, {"empty_void", "const_zero"}, {"__cdecl"})
		self.assertEqual(sorted(candidates), [0x10001000, 0x10001010])
		self.assertEqual(candidates[0x10001000]["retType"], "void")
		self.assertEqual(candidates[0x10001010]["retType"], "int")
		self.assertEqual(candidates[0x10001010]["body"], "{ return 0; }")


class RelocCheckTest(unittest.TestCase):
	class FakeCoff:
		def __init__(self, relocs):
			self._relocs = relocs

		def relocations(self, symbol):
			return self._relocs

	def testRelocatedOffsetsAreTheWordsInsideTheFunction(self):
		relocated = [0x1000, 0x1004, 0x1010, 0x2000]
		self.assertEqual(reloccheck.relocatedOffsets(relocated, 0x1000, 0x12), {0, 4, 0x10})
		self.assertEqual(reloccheck.relocatedOffsets(relocated, 0x1005, 0x10), {0xB})
		self.assertEqual(reloccheck.relocatedOffsets(relocated, 0x1100, 0x10), set())

	def testOurOffsetsKeepDir32Only(self):
		# REL32 (a call) is relative and never appears in the base relocation table
		coff = self.FakeCoff([(1, "?f@@YAXXZ", 0x14), (6, "?g@@3HA", 0x06), (0x40, "?h@@3HA", 0x06)])
		self.assertEqual(reloccheck.ourOffsets(coff, "?x@@YAXXZ", 0x20), {6})

	def testProblemsReportBothDirections(self):
		image = bytearray(0x40)
		image[0x11:0x15] = (0x10D902E5).to_bytes(4, "little")
		# `mov eax, 0x10D902E5; ret` of ours is a literal, the engine relocates the word
		found = reloccheck.problems(self.FakeCoff([]), "?f@@YAHXZ", 0x10010, 6, image, 0x10000, [0x10011])
		self.assertEqual(len(found), 1)
		self.assertEqual(found[0][0], 1)
		self.assertIn("hard-coded address", found[0][1])
		# ours points at a symbol where the engine holds a value
		found = reloccheck.problems(self.FakeCoff([(4, "??_7X@@6B@", 0x06)]), "??0X@@QAE@XZ", 0x10010, 9,
			image, 0x10000, [])
		self.assertEqual(len(found), 1)
		self.assertIn("??_7X@@6B@", found[0][1])
		self.assertIn("not an address", found[0][1])
		# both sides relocate the same word: nothing to report
		self.assertEqual(reloccheck.problems(self.FakeCoff([(1, "?g@@3HA", 0x06)]), "?f@@YAHXZ", 0x10010, 6,
			image, 0x10000, [0x10011]), [])
		# a call is relative on both sides
		self.assertEqual(reloccheck.problems(self.FakeCoff([(1, "?g@@YAXXZ", 0x14)]), "?f@@YAXXZ", 0x10010, 5,
			image, 0x10000, []), [])


class AutoMethodTest(unittest.TestCase):
	HEADER = (
		"namespace proto\n"
		"{\n"
		"\tnamespace motion\n"
		"\t{\n"
		"\t\t// RTTI: proto::motion::ThrowAction\n"
		"\t\tclass ThrowAction : public fight::Action\n"
		"\t\t{\n"
		"\t\tpublic:\n"
		"\t\t\tvirtual void Run();\n"
		"\n"
		"\t\t\tint priority;  // +0x40\n"
		"\t\t};\n"
		"\t}\n"
		"}\n"
	)

	def testNamespaceSpansFindTheNestedChain(self):
		spans = automethod.namespaceSpans(self.HEADER, ["proto", "motion"])
		self.assertEqual(len(spans), 1)
		start, end = spans[0]
		self.assertIn("class ThrowAction", self.HEADER[start:end])
		self.assertEqual(automethod.namespaceSpans(self.HEADER, ["proto", "fightitems"]), [])

	def testFindDeclarationNeedsTheRightNamespace(self):
		sources = {"a.h": self.HEADER}
		where, reason = automethod.findDeclaration("proto::motion::ThrowAction", sources)
		self.assertEqual(reason, "")
		path, openIndex, closeIndex = where
		self.assertEqual(path, "a.h")
		self.assertEqual(self.HEADER[openIndex], "{")
		self.assertEqual(self.HEADER[closeIndex], "}")
		# the same class name under another namespace is not it
		where, reason = automethod.findDeclaration("audio::motion::ThrowAction", sources)
		self.assertIsNone(where)
		# two declarations are no declaration
		where, reason = automethod.findDeclaration("proto::motion::ThrowAction", {"a.h": self.HEADER, "b.h": self.HEADER})
		self.assertIsNone(where)
		self.assertIn("2 times", reason)

	def testClassBodyEndSkipsNestedBracesAndLiterals(self):
		text = "struct X\n{\n\tvoid f() { if (0) { } }\n\tconst char* s = \"}\";\n};\n"
		openIndex = text.index("{")
		closeIndex = automethod.classBodyEnd(text, openIndex)
		self.assertEqual(text[closeIndex:closeIndex + 2], "};")

	def testInsertDeclarationKeepsTheClosingBraceIndented(self):
		where, _ = automethod.findDeclaration("proto::motion::ThrowAction", {"a.h": self.HEADER})
		updated = automethod.insertDeclaration(self.HEADER, where[2], ["int Unknown10001000();"])
		self.assertIn("\n\t\tpublic:\n\t\t\tint Unknown10001000();\n\t\t};", updated)
		self.assertEqual(updated.count("{"), updated.count("}"))

	def testDefinitionBlockIsQualifiedAndAllman(self):
		block = automethod.definitionBlock(0x10001000, "int", "ThrowAction", "Unknown10001000", "",
			"{ return *(int*)((char*)this + 0x40); }", 2)
		self.assertEqual(block.splitlines(), [
			"\t\t// FUNCTION: ENGINE 0x10001000",
			"\t\tint ThrowAction::Unknown10001000()",
			"\t\t{",
			"\t\t\treturn *(int*)((char*)this + 0x40);",
			"\t\t}",
		])

	def testUnitLocalClassNeedsTheSameClassOnBothSides(self):
		names = {
			0x1000: ["?Run@ThrowAction@motion@proto@@UAEXXZ"],
			0x1030: ["?Stop@ThrowAction@motion@proto@@QAEXXZ"],
			0x1060: ["?Go@OtherAction@motion@proto@@QAEXXZ"],
			0x1090: ["?Free@@YAXXZ"],
		}
		addrs = sorted(names)
		cache = {}
		self.assertEqual(automethod.unitLocalClass(0x1010, addrs, names, cache, 0x200)[0], "proto::motion::ThrowAction")
		self.assertIsNone(automethod.unitLocalClass(0x1040, addrs, names, cache, 0x200)[0])
		self.assertIsNone(automethod.unitLocalClass(0x1070, addrs, names, cache, 0x200)[0])
		self.assertIsNone(automethod.unitLocalClass(0x1010, addrs, names, cache, 0x8)[0])
		self.assertIsNone(automethod.unitLocalClass(0x900, addrs, names, cache, 0x200)[0])

	def testFieldProblemsRejectAnAccessPastTheClass(self):
		header = "// RTTI: engine::VariableSimRate (3 vftable slots, 0x10 bytes)\nclass VariableSimRate\n{\n};\n"
		self.assertEqual(automethod.classSizeFrom(header, "engine::VariableSimRate"), 0x10)
		self.assertIsNone(automethod.classSizeFrom(header, "engine::Other"))
		sizeHeader = "// RTTI: engine::animation::ExpressionAnimationAction (9 vftable slots, size 0x2C)\n"
		self.assertEqual(automethod.classSizeFrom(sizeHeader, "engine::animation::ExpressionAnimationAction"), 0x2C)
		bytesHeader = "// RTTI: engine::animation::ExpressionAnimationAction (9 vftable slots, 0x2C bytes)\n"
		self.assertEqual(automethod.classSizeFrom(bytesHeader, "engine::animation::ExpressionAnimationAction"), 0x2C)
		# a word at +0x14 cannot be a field of a class of 0x10 bytes: the class is the wrong one
		self.assertEqual(len(automethod.fieldProblems("{ return *(int*)((char*)this + 0x14); }", 0x10)), 1)
		self.assertEqual(len(automethod.fieldProblems("{ return *(int*)((char*)this + 0x10); }", 0x10)), 1)
		# the width counts: one byte at +0x31 fits a class of 0x34 bytes
		self.assertEqual(automethod.fieldProblems("{ return *(unsigned char*)((char*)this + 0x31); }", 0x34), [])
		self.assertEqual(automethod.fieldProblems("{ return *(int*)((char*)this + 0xC); }", 0x10), [])
		# no size recorded: nothing to check against
		self.assertEqual(automethod.fieldProblems("{ return *(int*)((char*)this + 0x40); }", None), [])

	def testDeclaredFieldsReadsTheOffsetComments(self):
		body = ("class A\n{\n\tengine::TrackWatch watch;  // +0x1C\n\tSequencer* effect;  // +0x34\n"
			"\tfloat duration;  // +0x38\n\tbool fired;  // +0x54\n\tvirtual void Slot1();  // +0x00\n};\n")
		fields = automethod.declaredFields(body, 0, len(body))
		self.assertEqual(fields, {0x1C: None, 0x34: 4, 0x38: 4, 0x54: 1})

	def testClassEvidenceTellsSilenceFromIgnorance(self):
		accesses = [(0x38, 4)]
		self.assertEqual(automethod.classEvidence([(0x60, 4)], {0x38: 4}, 0x40, set()), "excluded")
		self.assertEqual(automethod.classEvidence(accesses, {0x38: 4}, 0x40, set()), "declared")
		self.assertEqual(automethod.classEvidence(accesses, {0x38: 1}, 0x40, set()), "conflict")
		# composite/struct fields (width None) are neither a primitive match nor a width conflict
		self.assertEqual(automethod.classEvidence([(0x1C, 4)], {0x1C: None}, 0x2C, set()), "silent")
		self.assertEqual(automethod.classEvidence([(0x1C, 4), (0x20, 4)], {0x1C: None, 0x20: 4}, 0x2C, set()), "silent")
		self.assertEqual(automethod.classEvidence([(0x1C, 4), (0x20, 4)], {0x1C: None, 0x20: 1}, 0x2C, set()), "silent")
		self.assertEqual(automethod.classEvidence(accesses, {}, None, {(0x38, 4)}), "seen")
		# the class has field knowledge and none of it covers the offset
		self.assertEqual(automethod.classEvidence(accesses, {0x10: 4}, None, set()), "silent")
		# nothing is known about its fields: not evidence of absence
		self.assertEqual(automethod.classEvidence(accesses, {}, None, set()), "unknown")
		self.assertEqual(automethod.classEvidence(accesses, None, None, set()), "unknown")

	def testDecideBoundaryNeedsEvidenceOnBothSides(self):
		# one class records the field, the other cannot hold it
		chosen, reason = automethod.decideBoundary({"A": "declared", "B": "excluded"})
		self.assertEqual(chosen, "A")
		self.assertIn("declares that field", reason)
		self.assertEqual(automethod.decideBoundary({"A": "seen", "B": "excluded"})[0], "A")
		self.assertEqual(automethod.decideBoundary({"A": "declared", "B": "conflict"})[0], "A")
		# a lone positive decides nothing: silence or ignorance on the other side is not evidence
		self.assertEqual(automethod.decideBoundary({"A": "declared", "B": "unknown"})[0], None)
		self.assertEqual(automethod.decideBoundary({"A": "declared", "B": "silent"})[0], None)
		self.assertEqual(automethod.decideBoundary({"A": "seen", "B": "silent"})[0], None)
		self.assertEqual(automethod.decideBoundary({"A": "declared", "B": "declared"})[0], None)
		self.assertEqual(automethod.decideBoundary({"A": "excluded", "B": "excluded"})[0], None)

	def testFieldAccessesReadsOffsetsAndWidths(self):
		self.assertEqual(automethod.fieldAccesses("{ return *(int*)((char*)this + 0x10); }"), [(0x10, 4)])
		self.assertEqual(automethod.fieldAccesses("{ return *(unsigned char*)((char*)this + 0x31); }"), [(0x31, 1)])
		self.assertEqual(automethod.fieldAccesses("{}"), [])

	def testLoadCandidatesParsesMethodProbesAndSkipsConstructors(self):
		report = {"results": [
			{"status": "exact_bytes_100", "callingConv": "__thiscall", "pattern": "field_get_32",
				"address": "0x10001000", "size": 4,
				"body": "struct __AutoProbe\n{\n\tint Probe();\n};\n\nint __AutoProbe::Probe()\n"
					"{ return *(int*)((char*)this + 0x10); }"},
			{"status": "exact_bytes_100", "callingConv": "__thiscall", "pattern": "field_set",
				"address": "0x10001010", "size": 7,
				"body": "struct __AutoProbe\n{\n\tvoid Probe(int a0);\n};\n\nvoid __AutoProbe::Probe(int a0)\n"
					"{ *(int*)((char*)this + 0x20) = a0; }"},
			{"status": "exact_bytes_100", "callingConv": "__thiscall", "pattern": "zero_ctor",
				"address": "0x10001020", "size": 9,
				"body": "struct __AutoProbe\n{\n\t__AutoProbe* Probe();\n};\n\n__AutoProbe* __AutoProbe::Probe()\n"
					"{ return this; }"},
			{"status": "exact_bytes_100", "callingConv": "__cdecl", "pattern": "empty_void",
				"address": "0x10001030", "size": 1, "body": "void __cdecl AutoProbe()\n{}"},
		]}
		with tempfile.TemporaryDirectory() as directory:
			path = pathlib.Path(directory) / "report.json"
			path.write_text(json.dumps(report), encoding="utf-8")
			candidates = automethod.loadCandidates(path)
		self.assertEqual(sorted(candidates), [0x10001000, 0x10001010])
		self.assertEqual(candidates[0x10001010]["params"], "int a0")
		self.assertEqual(candidates[0x10001000]["retType"], "int")

	def testLoadVftableSlotsFollowsThunksAndFiltersOutOfRange(self):
		import struct
		from unittest import mock
		base = 0x10000000
		image = bytearray(0x200)
		# Slot 0 -> direct function at 0x10000100
		struct.pack_into("<I", image, 0x40, base + 0x100)
		# Slot 1 -> jmp rel32 thunk at 0x10000080 jumping to 0x10000120
		struct.pack_into("<I", image, 0x44, base + 0x80)
		image[0x80] = 0xE9
		struct.pack_into("<i", image, 0x81, 0x120 - (0x80 + 5))
		# Slot 2 -> null pointer (ignored)
		struct.pack_into("<I", image, 0x48, 0)
		with tempfile.TemporaryDirectory() as directory:
			root = pathlib.Path(directory)
			cfg = root / "config" / "TESTVER"
			cfg.mkdir(parents=True)
			(cfg / "rtti.tsv").write_text(
				"vftable\tslots\toffset\tclass\tbases\n"
				f"0x{base + 0x40:08X}\t3\t0\tfoo::Bar\t\n"
				f"0x{base + 0x500:08X}\t2\t0\tfoo::OutOfRange\t\n",
				encoding="utf-8",
			)
			with mock.patch.object(automethod, "ROOT", root):
				slots = automethod.loadVftableSlots(image, base, "TESTVER")
		self.assertEqual(slots, {base + 0x100, base + 0x120})

	def testPlanSkipsVftableSlots(self):
		import struct
		import types
		from unittest import mock
		base = 0x10000000
		image = bytearray(0x200)
		struct.pack_into("<I", image, 0x40, base + 0x100)
		report = {"results": [
			{"status": "exact_bytes_100", "callingConv": "__thiscall", "pattern": "const_zero",
				"address": f"0x{base + 0x100:08X}", "size": 3,
				"body": "struct __AutoProbe\n{\n\tbool Probe();\n};\n\nbool __AutoProbe::Probe()\n{ return false; }"},
		]}
		with tempfile.TemporaryDirectory() as directory:
			root = pathlib.Path(directory)
			cfg = root / "config" / "TESTVER"
			cfg.mkdir(parents=True)
			(cfg / "rtti.tsv").write_text(
				f"vftable\tslots\toffset\tclass\tbases\n0x{base + 0x40:08X}\t1\t0\tfoo::Bar\t\n",
				encoding="utf-8",
			)
			reportPath = root / "report.json"
			reportPath.write_text(json.dumps(report), encoding="utf-8")
			args = types.SimpleNamespace(
				version="TESTVER", report=str(reportPath), worklist="unused",
				max_gap=0x200, limit=0, units=0, only_unit="", boundary=False,
			)
			ctx = types.SimpleNamespace(image=image, base=base, sizes={})
			with mock.patch.object(automethod, "ROOT", root), \
				mock.patch.object(automethod.autocluster, "loadOwners", return_value={}), \
				mock.patch.object(automethod.autocluster, "annotatedAddresses", return_value=(set(), {})):
				units, skipped = automethod.plan(args, ctx, {}, {})
		self.assertEqual(units, [])
		self.assertEqual(skipped["virtual method (sits in an RTTI vftable)"], 1)


if __name__ == "__main__":
	unittest.main()
