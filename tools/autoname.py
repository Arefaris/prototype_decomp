"""Zero-LLM binary name recovery for unnamed functions using RTTI, vftables, .rdata tables, strings, and template twins.

	python tools/autoname.py [--version PROTOPC_2025] [--out-dir local/scratch/autoname]

Runs 5 deterministic read-only passes against orig/<VERSION>/prototypeenginef.dll:
  1. passVftableInherit     — propagate real base-class method names down RTTI vftable hierarchies
  2. passVftableWrites      — identify constructors, destructors, and deleting destructors from vftable stores
  3. passRegistrationTables — scan .rdata for { char* name, void* fn } tables (Lua/GFx/reflection/commands)
  4. passStringXrefs        — match push/mov refs to `Class::Method` strings in .rdata
  5. passTemplateTwins      — propagate template names from high-similarity (>=0.96) twins + RTTI TypeDescriptors

Strictly read-only with respect to src/ and config/symbols.txt. Writes summary.md, recovered_names.tsv,
and high_confidence.tsv under --out-dir (default local/scratch/autoname).
"""

import argparse
import collections
import csv
import pathlib
import re
import struct
import sys
import time

import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import autopermute  # noqa: E402
import autosynth  # noqa: E402
import objcmp  # noqa: E402

PASS_PRIORITY = {
	"vft_ddtor": 9,
	"reg_table": 8,
	"vft_inherit": 7,
	"vft_ctor": 6,
	"vft_dtor": 5,
	"string_xref": 4,
	"template_twin": 3,
	"vft_ctor_or_dtor": 2,
	"vft_slot": 1,
}

_PLACEHOLDER_METHOD_RE = re.compile(r"^(Slot\d+|Unknown[0-9A-Fa-f]+|Func[0-9A-Fa-f]+|Sub[0-9A-Fa-f]+|OnDBSlot\d+|Apply[0-9A-Fa-f]+)$")
_REG_IDENT_RE = re.compile(rb"^[A-Za-z_][A-Za-z0-9_.:-]{2,63}$")
_CLASS_METHOD_RE = re.compile(rb"([A-Za-z_][A-Za-z0-9_]{1,40}::[A-Za-z_~][A-Za-z0-9_]{1,40})")
_VFT_STORE_RE = re.compile(r"^dword ptr \[(ecx|esi|edi|ebx|eax)(?:\s*\+\s*0x[0-9a-f]+)?\],\s*(0x[0-9a-f]{8})$")


def _shortClassName(cls):
	"""Return the unqualified base identifier of a class name, stripping template arguments cleanly."""
	if not cls:
		return ""
	depth = 0
	buf = []
	for ch in cls:
		if ch == "<":
			depth += 1
		elif ch == ">":
			depth = max(0, depth - 1)
		elif depth == 0:
			buf.append(ch)
	clean = "".join(buf).strip()
	return clean.split("::")[-1].strip()


def _extractMethodName(demangled):
	if not demangled:
		return None
	s = re.sub(r"^\s*(?:public|protected|private):\s*", "", demangled)
	s = re.sub(r"\b(virtual|static|__thiscall|__cdecl|__stdcall|__fastcall)\s+", "", s)
	closeP = s.rfind(")")
	if closeP != -1:
		depth = 0
		openP = -1
		for i in range(closeP, -1, -1):
			if s[i] == ")":
				depth += 1
			elif s[i] == "(":
				depth -= 1
				if depth == 0:
					openP = i
					break
		if openP != -1:
			s = s[:openP].strip()
	tokens = s.split()
	if not tokens:
		return None
	qual = tokens[-1]
	name = qual.split("::")[-1].strip()
	if not name or "`" in name or "'" in name or name.startswith("~") or _PLACEHOLDER_METHOD_RE.match(name):
		return None
	if name == qual.split("::")[-2] if "::" in qual else False:
		return None
	return name


def _loadSections(pe, base):
	secs = {}
	for s in pe.sections:
		nm = s.Name.rstrip(b"\0").decode("latin-1")
		va = base + s.VirtualAddress
		secs[nm] = (va, va + s.Misc_VirtualSize)
	return secs


def _readCString(image, base, va, maxLen=128):
	off = va - base
	if not (0 <= off < len(image)):
		return None
	end = image.find(b"\0", off, min(len(image), off + maxLen))
	if end == -1:
		return None
	return bytes(image[off:end])


def _isDdtorBytes(md, raw, addr):
	for insn in md.disasm(bytes(raw), addr):
		if insn.mnemonic == "test" and "byte ptr [esp +" in insn.op_str and insn.op_str.endswith(", 1"):
			return True
	return False


def _record(store, addr, passName, confidence, name, evidence):
	rank = (confidence, PASS_PRIORITY.get(passName, 0))
	prev = store.get(addr)
	if prev is None or rank > (prev["confidence"], PASS_PRIORITY.get(prev["pass"], 0)):
		store[addr] = {
			"address": addr,
			"pass": passName,
			"confidence": confidence,
			"proposed_name": name,
			"evidence": evidence,
		}


def passVftableInherit(store, image, base, sizes, knownByAddr, rttiRows, md):
	"""Pass 1: propagate real base-class method names down RTTI vftable hierarchies."""
	primaryByClass = {}
	knownSlotMethod = {}
	for r in rttiRows:
		if int(r["offset"]) != 0:
			continue
		cls = r["class"]
		vft = int(r["vftable"], 16)
		slots = int(r["slots"])
		bases = [b.strip() for b in (r.get("bases") or "").split(";") if b.strip()]
		slotAddrs = []
		for idx in range(slots):
			off = vft - base + 4 * idx
			if 0 <= off <= len(image) - 4:
				fn = objcmp.followThunks(image, base, struct.unpack_from("<I", image, off)[0])
			else:
				fn = 0
			slotAddrs.append(fn)
			names = knownByAddr.get(fn)
			if names:
				dem = autosynth.demangleSymbol(names[0])
				mName = _extractMethodName(dem)
				if mName:
					knownSlotMethod.setdefault((cls, idx), (mName, fn))
		primaryByClass[cls] = {"vft": vft, "slots": slotAddrs, "bases": bases}

	count = 0
	for cls, info in primaryByClass.items():
		for idx, fn in enumerate(info["slots"]):
			if fn in knownByAddr or fn not in sizes:
				continue
			sz = sizes[fn]
			off = fn - base
			if not (0 <= off <= len(image) - sz):
				continue
			if idx == 0 and sz <= 64 and _isDdtorBytes(md, image[off:off + sz], fn):
				_record(store, fn, "vft_ddtor", 0.99, f"{cls}::`scalar deleting destructor'", f"vftable 0x{info['vft']:08X} slot 0")
				count += 1
				continue
			inherited = None
			for bCls in info["bases"]:
				hit = knownSlotMethod.get((bCls, idx))
				if hit and hit[1] != fn:
					inherited = (bCls, hit[0])
					break
			if inherited:
				_record(store, fn, "vft_inherit", 0.95, f"{cls}::{inherited[1]}", f"inherited from {inherited[0]}::{inherited[1]} slot {idx}")
				count += 1
			else:
				_record(store, fn, "vft_slot", 0.60, f"{cls}::Slot{idx}", f"vftable 0x{info['vft']:08X} slot {idx}/{len(info['slots'])}")
				count += 1
	return count


def passVftableWrites(store, image, base, sizes, knownByAddr, rttiRows, md):
	"""Pass 2: identify constructors, destructors, and deleting destructors from `mov [reg], vft_va`."""
	primaryVftToClass = {}
	for r in rttiRows:
		if int(r["offset"]) == 0:
			primaryVftToClass[int(r["vftable"], 16)] = r["class"]
	if not primaryVftToClass:
		return 0
	minVft = min(primaryVftToClass)
	maxVft = max(primaryVftToClass)
	vftBytesSet = {struct.pack("<I", v) for v in primaryVftToClass}
	count = 0
	for addr, sz in sizes.items():
		if addr in knownByAddr or sz < 6 or sz > 4096:
			continue
		off = addr - base
		if not (0 <= off <= len(image) - sz):
			continue
		raw = bytes(image[off:off + sz])
		# Fast prefilter before invoking Capstone
		hit = False
		for k in range(len(raw) - 3):
			# Quick byte range guard on high word (little-endian 0x10xx)
			if raw[k + 3] == 0x10 and raw[k:k + 4] in vftBytesSet:
				hit = True
				break
		if not hit:
			continue
		insns = list(md.disasm(raw, addr))
		writes = []
		hasDeleteTest = False
		returnsThis = False
		hasCall = False
		for insn in insns:
			m = insn.mnemonic
			op = insn.op_str
			if m == "mov":
				wm = _VFT_STORE_RE.match(op)
				if wm:
					va = int(wm.group(2), 16)
					if va in primaryVftToClass:
						writes.append(primaryVftToClass[va])
				elif op in ("eax, ecx", "eax, esi", "eax, edi", "eax, ebx"):
					returnsThis = True
			elif m == "test" and "byte ptr [esp +" in op and op.endswith(", 1"):
				hasDeleteTest = True
			elif m == "call":
				hasCall = True
		if not writes:
			continue
		firstCls = writes[0]
		lastCls = writes[-1]
		shortCls = _shortClassName(lastCls)
		shortFirst = _shortClassName(firstCls)
		if hasDeleteTest:
			_record(store, addr, "vft_ddtor", 0.98, f"{lastCls}::`scalar deleting destructor'", f"writes vft {lastCls} + test [esp+],1")
		elif len(writes) >= 2 and firstCls != lastCls:
			if returnsThis:
				_record(store, addr, "vft_ctor", 0.92, f"{lastCls}::{shortCls}", f"base->derived vft writes: {firstCls} -> {lastCls}")
			else:
				_record(store, addr, "vft_dtor", 0.90, f"{firstCls}::~{shortFirst}", f"derived->base vft writes: {firstCls} -> {lastCls}")
		elif returnsThis and not hasCall:
			_record(store, addr, "vft_ctor", 0.90, f"{lastCls}::{shortCls}", f"single vft write {lastCls} + returns this")
		elif hasCall and not returnsThis:
			_record(store, addr, "vft_dtor", 0.80, f"{firstCls}::~{shortFirst}", f"single vft write {firstCls} + calls")
		else:
			_record(store, addr, "vft_ctor_or_dtor", 0.75, f"{lastCls}::ctor_or_dtor", f"single vft write {lastCls}")
		count += 1
	return count


def passRegistrationTables(store, image, base, sizes, knownByAddr, secs):
	"""Pass 3: scan .rdata for contiguous { char* name, void* fn } tables (stride 8 and 12)."""
	rdataStart, rdataEnd = secs[".rdata"]
	textStart, textEnd = secs[".text"]
	count = 0
	for stride in (8, 12):
		va = rdataStart
		visited = set()
		while va <= rdataEnd - stride * 2:
			if va in visited:
				va += 4
				continue
			run = []
			cur = va
			while cur <= rdataEnd - stride:
				off = cur - base
				namePtr, fnPtr = struct.unpack_from("<II", image, off)
				if not (rdataStart <= namePtr < rdataEnd and textStart <= fnPtr < textEnd):
					break
				rawStr = _readCString(image, base, namePtr, 68)
				if not rawStr or not _REG_IDENT_RE.match(rawStr):
					break
				fn = objcmp.followThunks(image, base, fnPtr)
				if fn not in sizes:
					break
				run.append((cur, rawStr.decode("ascii"), fn))
				visited.add(cur)
				cur += stride
			# Validate: either null-terminated run >= 2 or plain run >= 3
			valid = False
			if len(run) >= 3:
				valid = True
			elif len(run) == 2 and cur <= rdataEnd - 8:
				z0, z1 = struct.unpack_from("<II", image, cur - base)
				if z0 == 0 and z1 == 0:
					valid = True
			if valid:
				tableVa = run[0][0]
				for idx, (_, ident, fn) in enumerate(run):
					if fn not in knownByAddr:
						_record(store, fn, "reg_table", 0.95, ident, f"table @ 0x{tableVa:08X} stride={stride} [{idx}/{len(run)}]")
						count += 1
				va = cur + stride
			else:
				va += 4
	return count


def passStringXrefs(store, image, base, sizes, knownByAddr, secs):
	"""Pass 4: find unnamed functions pushing/loading `Class::Method` strings from .rdata."""
	rdataStart, rdataEnd = secs[".rdata"]
	strVaToName = {}
	offStart = rdataStart - base
	offEnd = rdataEnd - base
	pos = offStart
	while pos < offEnd:
		end = image.find(b"\0", pos, offEnd)
		if end == -1:
			break
		if 6 <= end - pos <= 200:
			chunk = bytes(image[pos:end])
			if b"::" in chunk and all(32 <= b < 127 for b in chunk):
				m = _CLASS_METHOD_RE.search(chunk)
				if m:
					label = m.group(1).decode("ascii")
					if not label.startswith(("std::", "boost::")):
						strVaToName[base + pos] = label
		pos = end + 1
	if not strVaToName:
		return 0
	vaBytesMap = {struct.pack("<I", va): (va, nm) for va, nm in strVaToName.items()}
	prefixes = {0x68, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC7}
	count = 0
	for addr, sz in sizes.items():
		if addr in knownByAddr or sz < 8:
			continue
		off = addr - base
		if not (0 <= off <= len(image) - sz):
			continue
		raw = bytes(image[off:off + sz])
		hits = {}
		for k in range(1, len(raw) - 3):
			if raw[k + 3] in (0x10, 0x11) and raw[k - 1] in prefixes:
				hit = vaBytesMap.get(raw[k:k + 4])
				if hit:
					hits[hit[1]] = hit[0]
		if len(hits) == 1:
			name, strVa = next(iter(hits.items()))
			_record(store, addr, "string_xref", 0.90, name, f"str @ 0x{strVa:08X}")
			count += 1
	return count


def passTemplateTwins(store, image, base, sizes, knownByAddr, secs):
	"""Pass 5: propagate template names from high-similarity (>=0.96) twins + RTTI TypeDescriptor VAs."""
	wlPath = ROOT / "local" / "scratch" / "worklist_57k" / "all_functions.tsv"
	if not wlPath.exists():
		return 0
	dataStart, dataEnd = secs[".data"]
	tdToClass = {}
	classesPath = ROOT / "config" / "PROTOPC_2025" / "classes.tsv"
	if classesPath.exists():
		with classesPath.open(encoding="utf-8") as f:
			for r in csv.DictReader(f, delimiter="\t"):
				va = int(r["type_descriptor"], 16)
				if dataStart <= va < dataEnd:
					tdToClass[va] = r.get("class") or r.get("mangled") or ""
	if not tdToClass:
		return 0
	tdBytesMap = {struct.pack("<I", va): cls for va, cls in tdToClass.items() if cls}
	count = 0
	with wlPath.open(encoding="utf-8") as f:
		for r in csv.DictReader(f, delimiter="\t"):
			if r.get("symbol"):
				continue
			try:
				sim = float(r.get("twin_score") or 0.0)
			except ValueError:
				continue
			if sim < 0.96 or not r.get("twin_addr"):
				continue
			tAddr = int(r["twin_addr"], 16)
			tNames = knownByAddr.get(tAddr)
			if not tNames or "?$" not in tNames[0]:
				continue
			dem = autosynth.demangleSymbol(tNames[0])
			if "<" not in dem:
				continue
			addr = int(r["address"], 16)
			sz = int(r["size"])
			off = addr - base
			if not (0 <= off <= len(image) - sz):
				continue
			raw = bytes(image[off:off + sz])
			tds = set()
			for k in range(len(raw) - 3):
				if raw[k + 3] in (0x10, 0x11):
					cls = tdBytesMap.get(raw[k:k + 4])
					if cls:
						tds.add(cls)
			if len(tds) == 1:
				cls = next(iter(tds))
				baseTmpl = dem.split("<", 1)[0].split()[-1]
				_record(store, addr, "template_twin", 0.85, f"{baseTmpl}<{cls}>", f"sim={sim:.3f} twin 0x{tAddr:08X}")
				count += 1
	return count


def main():
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--out-dir", default=str(ROOT / "local" / "scratch" / "autoname"))
	args = parser.parse_args()

	t0 = time.time()
	pe = pefile.PE(str(ROOT / "orig" / args.version / "prototypeenginef.dll"), fast_load=True)
	image = pe.get_memory_mapped_image()
	base = pe.OPTIONAL_HEADER.ImageBase
	secs = _loadSections(pe, base)
	sizes = autopermute.loadFunctionSizes(args.version)

	knownByAddr = {}
	for n, a in objcmp.loadSymbols(args.version).items():
		knownByAddr.setdefault(a, []).append(n)

	rttiRows = []
	rttiPath = ROOT / "config" / args.version / "rtti.tsv"
	if rttiPath.exists():
		with rttiPath.open(encoding="utf-8") as f:
			rttiRows = list(csv.DictReader(f, delimiter="\t"))

	md = Cs(CS_ARCH_X86, CS_MODE_32)
	store = {}

	p1 = passVftableInherit(store, image, base, sizes, knownByAddr, rttiRows, md)
	t1 = time.time()
	print(f"Pass 1 (vftable inherit/ddtor): {p1:5d} hits ({t1 - t0:.2f}s)", flush=True)

	p2 = passVftableWrites(store, image, base, sizes, knownByAddr, rttiRows, md)
	t2 = time.time()
	print(f"Pass 2 (vftable ctor/dtor):     {p2:5d} hits ({t2 - t1:.2f}s)", flush=True)

	p3 = passRegistrationTables(store, image, base, sizes, knownByAddr, secs)
	t3 = time.time()
	print(f"Pass 3 (.rdata reg tables):     {p3:5d} hits ({t3 - t2:.2f}s)", flush=True)

	p4 = passStringXrefs(store, image, base, sizes, knownByAddr, secs)
	t4 = time.time()
	print(f"Pass 4 (Class::Method strings): {p4:5d} hits ({t4 - t3:.2f}s)", flush=True)

	p5 = passTemplateTwins(store, image, base, sizes, knownByAddr, secs)
	t5 = time.time()
	print(f"Pass 5 (template twins+RTTI):   {p5:5d} hits ({t5 - t4:.2f}s)", flush=True)

	outDir = pathlib.Path(args.out_dir)
	outDir.mkdir(parents=True, exist_ok=True)
	records = sorted(store.values(), key=lambda r: (-r["confidence"], -PASS_PRIORITY.get(r["pass"], 0), r["address"]))
	highConf = [r for r in records if r["confidence"] >= 0.85]

	def _writeTsv(path, rows):
		with path.open("w", encoding="utf-8", newline="\n") as f:
			f.write("address\tsize\tpass\tconfidence\tproposed_name\tevidence\n")
			for r in rows:
				sz = sizes.get(r["address"], 0)
				ev = r["evidence"].replace("\t", " ").replace("\n", " ")
				nm = r["proposed_name"].replace("\t", " ").replace("\n", " ")
				f.write(f"0x{r['address']:08X}\t{sz}\t{r['pass']}\t{r['confidence']:.2f}\t{nm}\t{ev}\n")

	_writeTsv(outDir / "recovered_names.tsv", records)
	_writeTsv(outDir / "high_confidence.tsv", highConf)

	byPass = collections.Counter(r["pass"] for r in records)
	bytesByPass = collections.Counter()
	for r in records:
		bytesByPass[r["pass"]] += sizes.get(r["address"], 0)

	lines = [
		"# AutoName Report (0-LLM Binary Name Recovery)",
		"",
		f"- Total unique unnamed functions named: **{len(records):,}** ({sum(bytesByPass.values()):,} bytes)",
		f"- High confidence (`>= 0.85`): **{len(highConf):,}** ({sum(sizes.get(r['address'], 0) for r in highConf):,} bytes)",
		f"- Elapsed: **{time.time() - t0:.2f}s** (0 LLM calls)",
		"",
		"## Breakdown by Pass (after merge priority)",
		"",
		"| Pass | Functions | Bytes |",
		"|---|---:|---:|",
	]
	for passName, c in byPass.most_common():
		lines.append(f"| `{passName}` | {c:,} | {bytesByPass[passName]:,} |")

	for passName in ("reg_table", "vft_ddtor", "vft_inherit", "vft_ctor", "vft_dtor", "string_xref", "template_twin", "vft_ctor_or_dtor"):
		samples = [r for r in records if r["pass"] == passName][:15]
		if not samples:
			continue
		lines.extend(["", f"## Samples: `{passName}` ({byPass[passName]:,} total)", "", "| Address | Size | Proposed Name | Evidence |", "|---|---:|---|---|"])
		for r in samples:
			lines.append(f"| `0x{r['address']:08X}` | {sizes.get(r['address'], 0)}B | `{r['proposed_name']}` | {r['evidence']} |")

	summaryPath = outDir / "summary.md"
	summaryPath.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
	print(f"\nTOTAL: {len(records):,} unique unnamed functions named ({len(highConf):,} high-confidence >= 0.85) in {time.time() - t0:.2f}s")
	print(f"Summary: {summaryPath}")


if __name__ == "__main__":
	main()
