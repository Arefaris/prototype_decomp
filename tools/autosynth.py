"""Deterministic Capstone micro-synthesizer, owner inferrer, and RTTI class field-layout aggregator (0 GPU, 0 LLM).

	python tools/autosynth.py --scan [--max-size 48] [--version PROTOPC_2025] [--out local/scratch/autosynth_report.json]
	python tools/autosynth.py --cluster-classes [--top-classes 25] [--out local/scratch/autosynth_classes.json]
	python tools/autosynth.py --verify-named [--max-size 32] [--limit 50] [--compile-check] [--workers 8]

Analyzes the remaining unannotated functions of prototypeenginef.dll:
  1. Classifies tiny functions (<= max-size) into deterministic C++ patterns (empty void, const int/zero/float,
     field getters/setters, field address, vector size, tail jmp, deleting destructor, zeroing ctor).
  2. Infers likely owning .cpp files via address-neighbor ranges of existing annotated functions in src/.
  3. Aggregates [this + offset] field accesses across every RTTI vftable class so large (>256B) methods can be
     decompiled with recovered struct layouts first.
  4. Optionally verifies named micro-functions by synthesizing candidate bodies and checking with cl.exe + objcmp.

Read-only with respect to src/ and config/. Reports are written only to the path given by --out (use local/scratch/).
"""

import argparse
import bisect
import collections
from concurrent.futures import ThreadPoolExecutor
import csv
import ctypes
import json
import pathlib
import re
import struct
import subprocess
import sys
import tempfile
import threading
import time

import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "toolchain"))
import autopermute  # noqa: E402
import build  # noqa: E402
import cl8  # noqa: E402
import objcmp  # noqa: E402
import unitcheck  # noqa: E402

_THREAD_LOCAL = threading.local()
_DISP_RE = re.compile(r"(byte|word|dword|qword)?\s*(?:ptr\s*)?\[([a-z0-9]+)(?:\s*([+-])\s*(0x[0-9a-f]+|[0-9]+))?\]")
_THIS_REG_PROLOG_RE = re.compile(r"^mov\s+(esi|edi|ebx),\s*ecx$")
_IMM_RE = re.compile(r"^(0x[0-9a-f]+|-?[0-9]+)$")


def _getDisassembler():
	md = getattr(_THREAD_LOCAL, "md", None)
	if md is None:
		md = Cs(CS_ARCH_X86, CS_MODE_32)
		_THREAD_LOCAL.md = md
	return md


def demangleSymbol(mangled):
	"""Demangle an MSVC symbol via dbghelp.UnDecorateSymbolName when running on Windows."""
	if not mangled or not hasattr(ctypes, "windll"):
		return mangled
	try:
		dbghelp = ctypes.windll.dbghelp
		buf = ctypes.create_string_buffer(2048)
		length = dbghelp.UnDecorateSymbolName(mangled.encode("ascii", errors="ignore"), buf, len(buf), 0)
		if length > 0:
			return buf.value.decode("utf-8", errors="replace")
	except Exception:
		pass
	return mangled


def _parseInt(text):
	text = text.strip()
	if text.startswith("-0x"):
		return -int(text[3:], 16)
	if text.startswith("0x"):
		return int(text, 16)
	return int(text, 10)


def _formatFloat(val):
	if val == 0.0:
		return "0.0f"
	if val == 1.0:
		return "1.0f"
	if val == -1.0:
		return "-1.0f"
	return f"{val:.9g}f"


def _widthFromSizeWord(sizeWord, mnem):
	if sizeWord == "byte":
		return 1
	if sizeWord == "word":
		return 2
	if sizeWord == "qword":
		return 8
	if sizeWord == "dword":
		return 4
	if mnem.startswith(("fld", "fst", "movss", "addss", "subss", "mulss", "divss", "ucomiss", "comiss")):
		return 4
	if mnem.startswith(("movsd", "addsd", "subsd", "mulsd", "divsd", "ucomisd", "comisd")):
		return 8
	return 4


def extractFieldAccesses(insns):
	"""Extract [(offset, width, isFloat, accessKind)] on `this` (`ecx` or copied `esi`/`edi`/`ebx`)."""
	thisRegs = {"ecx"}
	accesses = []
	for insn in insns:
		m = insn.mnemonic
		op = insn.op_str
		# Track `mov reg, ecx` near prologue before reg is overwritten
		if m == "mov":
			pm = _THIS_REG_PROLOG_RE.match(op)
			if pm:
				thisRegs.add(pm.group(1))
				continue
			parts = [p.strip() for p in op.split(",", 1)]
			if len(parts) == 2 and parts[0] in thisRegs and parts[0] != "ecx":
				thisRegs.discard(parts[0])
		elif m in ("pop", "lea") and "," in op:
			dst = op.split(",", 1)[0].strip()
			if dst in thisRegs and dst != "ecx":
				thisRegs.discard(dst)
		elif m == "call":
			# Caller-saved ecx is clobbered after a call
			thisRegs.discard("ecx")
		if not thisRegs:
			continue
		isFloat = m.startswith(("fld", "fst", "fadd", "fsub", "fmul", "fdiv", "fcomp", "movss", "movsd", "addss", "subss", "mulss", "divss", "ucomiss", "comiss"))
		parts = [p.strip() for p in op.split(",")]
		for idx, part in enumerate(parts):
			dm = _DISP_RE.search(part)
			if not dm:
				continue
			sizeWord, baseReg, sign, dispStr = dm.groups()
			if baseReg not in thisRegs:
				continue
			offset = _parseInt(dispStr) if dispStr else 0
			if sign == "-":
				offset = -offset
			if offset < 0 or offset > 0x4000:
				continue
			width = _widthFromSizeWord(sizeWord, m)
			if m == "lea":
				kind = "addr"
			elif idx == 0 and len(parts) >= 2 and not m.startswith(("cmp", "test", "ucom", "comi")):
				kind = "write"
			elif m.startswith(("fst",)):
				kind = "write"
			else:
				kind = "read"
			accesses.append((offset, width, isFloat, kind))
	return accesses


def _inferReturnType(demangled):
	if not demangled:
		return "unknown"
	head = demangled.split("(", 1)[0]
	if re.search(r"\bbool\b", head):
		return "bool"
	if re.search(r"\bfloat\b", head):
		return "float"
	if "*" in head:
		return "ptr"
	if re.search(r"\bvoid\b", head):
		return "void"
	return "int"


def classifyFunction(rawBytes, address, image=None, base=0x10000000, knownByAddr=None, demangled=None):
	"""Classify a small x86-32 function into a deterministic C++ pattern and extract `this` field accesses.

	Returns dict: kind, confidence, cppBody, fieldAccesses, notes, insnCount.
	"""
	md = _getDisassembler()
	insns = list(md.disasm(bytes(rawBytes), address))
	if not insns:
		return {"kind": "empty_bytes", "confidence": 0.0, "cppBody": None, "fieldAccesses": [], "notes": "", "insnCount": 0}
	fieldAccesses = extractFieldAccesses(insns)
	mnems = [i.mnemonic for i in insns]
	ops = [i.op_str for i in insns]
	n = len(insns)
	retType = _inferReturnType(demangled)

	# 1. Single `ret` / `ret N`
	if n == 1 and mnems[0] == "ret":
		return {"kind": "empty_void", "confidence": 1.0, "cppBody": "{}", "fieldAccesses": fieldAccesses, "notes": ops[0], "insnCount": n}

	# 2. Single tail `jmp target`
	if n == 1 and mnems[0] == "jmp":
		note = ops[0]
		if _IMM_RE.match(ops[0]):
			target = _parseInt(ops[0])
			if image is not None:
				target = objcmp.followThunks(image, base, target)
			sym = (knownByAddr or {}).get(target)
			note = f"0x{target:08X} {sym}" if sym else f"0x{target:08X}"
		return {"kind": "tail_jmp", "confidence": 0.9, "cppBody": None, "fieldAccesses": fieldAccesses, "notes": note, "insnCount": n}

	# 3. `xor eax, eax; ret [N]` (or `xor al, al; ret`)
	if n == 2 and mnems[0] == "xor" and ops[0] in ("eax, eax", "al, al") and mnems[1] == "ret":
		lit = "false" if retType == "bool" else ("NULL" if retType == "ptr" else "0")
		return {"kind": "const_zero", "confidence": 1.0, "cppBody": f"{{ return {lit}; }}", "fieldAccesses": fieldAccesses, "notes": ops[1], "insnCount": n}

	# 4. `mov eax, imm; ret [N]`
	if n == 2 and mnems[0] == "mov" and ops[0].startswith("eax, ") and mnems[1] == "ret":
		rhs = ops[0].split(",", 1)[1].strip()
		if _IMM_RE.match(rhs):
			val = _parseInt(rhs)
			if retType == "bool" and val in (0, 1):
				lit = "true" if val == 1 else "false"
			elif val >= 0x1000:
				lit = f"0x{val:X}"
			else:
				lit = str(val)
			return {"kind": "const_int", "confidence": 0.95, "cppBody": f"{{ return {lit}; }}", "fieldAccesses": fieldAccesses, "notes": lit, "insnCount": n}

	# 5. Float constant return: `fldz; ret`, `fld1; ret`, `fld dword ptr [0x...]; ret`
	if n == 2 and mnems[1] == "ret":
		if mnems[0] == "fldz":
			return {"kind": "const_float", "confidence": 1.0, "cppBody": "{ return 0.0f; }", "fieldAccesses": fieldAccesses, "notes": "0.0f", "insnCount": n}
		if mnems[0] == "fld1":
			return {"kind": "const_float", "confidence": 1.0, "cppBody": "{ return 1.0f; }", "fieldAccesses": fieldAccesses, "notes": "1.0f", "insnCount": n}
		if mnems[0] == "fld" and ops[0].startswith("dword ptr [0x") and image is not None:
			m = re.match(r"dword ptr \[(0x[0-9a-f]+)\]", ops[0])
			if m:
				va = int(m.group(1), 16)
				off = va - base
				if 0 <= off <= len(image) - 4:
					val = struct.unpack_from("<f", image, off)[0]
					lit = _formatFloat(val)
					return {"kind": "const_float", "confidence": 0.95, "cppBody": f"{{ return {lit}; }}", "fieldAccesses": fieldAccesses, "notes": f"{lit} @ 0x{va:08X}", "insnCount": n}

	# 6. Direct field getter: `mov eax/al/ax/movzx/movsx/fld [ecx + off]; ret`
	if n == 2 and mnems[1] == "ret":
		if mnems[0] in ("mov", "movzx", "movsx", "fld"):
			dst = ops[0].split(",", 1)[0].strip() if "," in ops[0] else ""
			src = ops[0].split(",", 1)[1].strip() if "," in ops[0] else ops[0]
			dm = _DISP_RE.fullmatch(src)
			if dm and dm.group(2) == "ecx":
				off = _parseInt(dm.group(4)) if dm.group(4) else 0
				if dm.group(3) == "-":
					off = -off
				if mnems[0] == "fld":
					return {"kind": "field_get_f32", "confidence": 0.95, "cppBody": f"{{ return mField_{off:X}; }}", "fieldAccesses": fieldAccesses, "notes": f"+0x{off:X} float", "insnCount": n}
				if dst in ("eax", "al", "ax"):
					w = _widthFromSizeWord(dm.group(1), mnems[0])
					if dst == "al":
						w = 1
					elif dst == "ax":
						w = 2
					kind = f"field_get_{w * 8}"
					return {"kind": kind, "confidence": 0.95, "cppBody": f"{{ return mField_{off:X}; }}", "fieldAccesses": fieldAccesses, "notes": f"+0x{off:X} ({w}B)", "insnCount": n}
		if mnems[0] == "lea" and ops[0].startswith("eax, "):
			src = ops[0].split(",", 1)[1].strip()
			dm = _DISP_RE.fullmatch(src)
			if dm and dm.group(2) == "ecx":
				off = _parseInt(dm.group(4)) if dm.group(4) else 0
				return {"kind": "field_addr", "confidence": 0.95, "cppBody": f"{{ return &mField_{off:X}; }}", "fieldAccesses": fieldAccesses, "notes": f"&this+0x{off:X}", "insnCount": n}

	# 7. Field setter: `mov reg, [esp + 4]; mov [ecx + off], reg; ret 4`
	if n == 3 and mnems[0] == "mov" and mnems[1] == "mov" and mnems[2] == "ret" and ops[2].strip() in ("4", "0x4"):
		dst0, src0 = [p.strip() for p in ops[0].split(",", 1)]
		dst1, src1 = [p.strip() for p in ops[1].split(",", 1)]
		if src0 in ("dword ptr [esp + 4]", "byte ptr [esp + 4]", "word ptr [esp + 4]") and dst0 == src1:
			dm = _DISP_RE.fullmatch(dst1)
			if dm and dm.group(2) == "ecx":
				off = _parseInt(dm.group(4)) if dm.group(4) else 0
				w = _widthFromSizeWord(dm.group(1), "mov")
				return {"kind": "field_set", "confidence": 0.95, "cppBody": f"{{ mField_{off:X} = value; }}", "fieldAccesses": fieldAccesses, "notes": f"+0x{off:X} ({w}B)", "insnCount": n}

	# 8. Vector size getter: `mov eax, [ecx+end]; sub eax, [ecx+beg]; sar eax, k; ret`
	if n == 4 and mnems == ["mov", "sub", "sar", "ret"] and ops[0].startswith("eax, ") and ops[1].startswith("eax, ") and ops[2].startswith("eax, "):
		return {"kind": "vec_size", "confidence": 0.9, "cppBody": None, "fieldAccesses": fieldAccesses, "notes": "; ".join(ops[:3]), "insnCount": n}

	# 9. Scalar/vector deleting destructor pattern (`test byte ptr [esp + ...], 1`)
	if any(m == "test" and "byte ptr [esp +" in o and o.endswith(", 1") for m, o in zip(mnems, ops)):
		return {"kind": "ddtor", "confidence": 0.9, "cppBody": None, "fieldAccesses": fieldAccesses, "notes": "deleting destructor", "insnCount": n}

	# 10. Zeroing default ctor: `mov eax, ecx; (mov [eax+off], 0)+; ret`
	if n >= 3 and mnems[0] == "mov" and ops[0] == "eax, ecx" and mnems[-1] == "ret":
		if all(m == "mov" and o.startswith(("dword ptr [eax", "word ptr [eax", "byte ptr [eax")) and o.endswith(", 0") for m, o in zip(mnems[1:-1], ops[1:-1])):
			return {"kind": "zero_ctor", "confidence": 0.85, "cppBody": None, "fieldAccesses": fieldAccesses, "notes": f"{n - 2} zero stores", "insnCount": n}

	# 11. `mov eax, ecx; jmp target` or `mov ecx, [ecx+off]; jmp target` forwarding thunk
	if n == 2 and mnems[0] in ("mov", "lea", "add", "sub") and mnems[1] == "jmp":
		return {"kind": "adjust_jmp", "confidence": 0.8, "cppBody": None, "fieldAccesses": fieldAccesses, "notes": f"{mnems[0]} {ops[0]}; jmp {ops[1]}", "insnCount": n}

	# 12. Simple return via call wrapper (`push ...; call ...; add esp, ...; ret`)
	if mnems[-1] == "ret" and mnems.count("call") == 1 and n <= 8:
		return {"kind": "call_wrapper", "confidence": 0.6, "cppBody": None, "fieldAccesses": fieldAccesses, "notes": f"{n} insns", "insnCount": n}

	return {"kind": "other", "confidence": 0.0, "cppBody": None, "fieldAccesses": fieldAccesses, "notes": "; ".join(mnems[:6]), "insnCount": n}


def loadRepoState(version="PROTOPC_2025"):
	"""Load annotated addresses, owner intervals, symbols, sizes, image, and RTTI vftable maps."""
	pe = pefile.PE(str(ROOT / "orig" / version / "prototypeenginef.dll"), fast_load=True)
	image = pe.get_memory_mapped_image()
	base = pe.OPTIONAL_HEADER.ImageBase

	sizes = {}
	with (ROOT / "config" / version / "functions.tsv").open(encoding="utf-8") as f:
		for r in csv.DictReader(f, delimiter="\t"):
			sizes[int(r["address"], 16)] = int(r["size"])

	knownByName = {}
	knownByAddr = {}
	hasSize = set()
	symPath = ROOT / "config" / version / "symbols.txt"
	if symPath.exists():
		for line in symPath.read_text(encoding="utf-8").splitlines():
			comment = line.split(";", 1)[1] if ";" in line else ""
			body = line.split(";", 1)[0].strip()
			if not body or "=" not in body:
				continue
			name, addrStr = (p.strip() for p in body.rsplit("=", 1))
			try:
				addr = int(addrStr, 16)
			except ValueError:
				continue
			knownByName[name] = addr
			knownByAddr.setdefault(addr, []).append(name)
			if "size:" in comment:
				hasSize.add(addr)

	annotated = set()
	ownerEntries = []
	for src in sorted((ROOT / "src").rglob("*.cpp")):
		rel = src.relative_to(ROOT).as_posix()
		for a, st in unitcheck.annotations(src):
			if st != "nonmatching":
				annotated.add(a)
				ownerEntries.append((a, rel))
	ownerEntries.sort(key=lambda item: item[0])

	vftByFunc = collections.defaultdict(list)
	rttiClasses = []
	rttiPath = ROOT / "config" / version / "rtti.tsv"
	if rttiPath.exists():
		with rttiPath.open(encoding="utf-8") as f:
			for r in csv.DictReader(f, delimiter="\t"):
				vft = int(r["vftable"], 16)
				slots = int(r["slots"])
				cls = r["class"]
				bases = r.get("bases", "")
				slotAddrs = []
				for idx in range(slots):
					off = vft - base + 4 * idx
					if 0 <= off <= len(image) - 4:
						fn = struct.unpack_from("<I", image, off)[0]
						fn = objcmp.followThunks(image, base, fn)
						slotAddrs.append(fn)
						vftByFunc[fn].append((cls, idx, slots))
				rttiClasses.append({"class": cls, "vftable": vft, "slots": slotAddrs, "bases": bases})

	return {
		"image": image,
		"base": base,
		"sizes": sizes,
		"knownByName": knownByName,
		"knownByAddr": knownByAddr,
		"hasSize": hasSize,
		"annotated": annotated,
		"ownerAddrs": [a for a, _ in ownerEntries],
		"ownerFiles": [p for _, p in ownerEntries],
		"vftByFunc": vftByFunc,
		"rttiClasses": rttiClasses,
	}


def inferOwnerCpp(address, ownerAddrs, ownerFiles, maxGap=0x4000):
	"""Infer the most likely owning .cpp file for an address using sorted neighbor annotations."""
	if not ownerAddrs:
		return None, "none"
	pos = bisect.bisect_left(ownerAddrs, address)
	left = (ownerAddrs[pos - 1], ownerFiles[pos - 1]) if pos > 0 else None
	right = (ownerAddrs[pos], ownerFiles[pos]) if pos < len(ownerAddrs) else None
	if left and right and left[1] == right[1] and (right[0] - left[0]) <= maxGap:
		return left[1], "bracketed"
	best = None
	for item in (left, right):
		if item is not None:
			dist = abs(item[0] - address)
			if dist <= maxGap and (best is None or dist < best[0]):
				best = (dist, item[1])
	if best is not None:
		return best[1], f"nearest+0x{best[0]:X}"
	return None, "far"


def aggregateClassLayouts(state, topClasses=25):
	"""Aggregate [this + offset] field accesses across all vftable methods of RTTI classes with unannotated slots."""
	image = state["image"]
	base = state["base"]
	sizes = state["sizes"]
	annotated = state["annotated"]
	md = _getDisassembler()

	results = []
	for entry in state["rttiClasses"]:
		unannSlots = []
		fields = collections.defaultdict(lambda: {"width": 0, "isFloat": False, "reads": 0, "writes": 0, "addrs": 0, "samples": set()})
		for idx, fn in enumerate(entry["slots"]):
			sz = sizes.get(fn, 0)
			if fn not in annotated and sz > 0:
				unannSlots.append({"slot": idx, "addr": f"0x{fn:08X}", "size": sz})
			if sz <= 0 or sz > 4096:
				continue
			off = fn - base
			if not (0 <= off <= len(image) - sz):
				continue
			insns = list(md.disasm(bytes(image[off:off + sz]), fn))
			for fOff, width, isFloat, kind in extractFieldAccesses(insns):
				rec = fields[fOff]
				rec["width"] = max(rec["width"], width)
				if isFloat:
					rec["isFloat"] = True
				if kind == "read":
					rec["reads"] += 1
				elif kind == "write":
					rec["writes"] += 1
				elif kind == "addr":
					rec["addrs"] += 1
				if len(rec["samples"]) < 3:
					rec["samples"].add(f"0x{fn:08X}")
		if not unannSlots:
			continue
		totalBytes = sum(s["size"] for s in unannSlots)
		fieldList = [
			{
				"offset": f"0x{fOff:X}",
				"width": rec["width"],
				"type": "float" if (rec["isFloat"] and rec["width"] == 4) else f"u{rec['width'] * 8}",
				"reads": rec["reads"],
				"writes": rec["writes"],
				"addrs": rec["addrs"],
				"samples": sorted(rec["samples"]),
			}
			for fOff, rec in sorted(fields.items())
		]
		results.append({
			"class": entry["class"],
			"vftable": f"0x{entry['vftable']:08X}",
			"bases": entry["bases"],
			"unannotatedCount": len(unannSlots),
			"unannotatedBytes": totalBytes,
			"recoveredFields": len(fieldList),
			"unannotatedSlots": unannSlots,
			"fields": fieldList,
		})
	results.sort(key=lambda r: (-r["unannotatedBytes"], -r["unannotatedCount"]))
	return results[:topClasses]


def runScan(state, maxSize=48, outPath=None):
	t0 = time.time()
	image = state["image"]
	base = state["base"]
	sizes = state["sizes"]
	annotated = state["annotated"]
	knownByAddr = state["knownByAddr"]
	knownFirst = {a: ns[0] for a, ns in knownByAddr.items()}
	ownerAddrs, ownerFiles = state["ownerAddrs"], state["ownerFiles"]
	vftByFunc = state["vftByFunc"]

	kindCounts = collections.Counter()
	kindBytes = collections.Counter()
	namedCounts = collections.Counter()
	vftCounts = collections.Counter()
	synthCandidates = []
	total = 0

	for addr, sz in sorted(sizes.items()):
		if addr in annotated or sz > maxSize or sz <= 0:
			continue
		off = addr - base
		if not (0 <= off <= len(image) - sz):
			continue
		total += 1
		raw = image[off:off + sz]
		sym = knownFirst.get(addr)
		dem = demangleSymbol(sym) if sym else None
		info = classifyFunction(raw, addr, image=image, base=base, knownByAddr=knownFirst, demangled=dem)
		k = info["kind"]
		kindCounts[k] += 1
		kindBytes[k] += sz
		if sym:
			namedCounts[k] += 1
		if addr in vftByFunc:
			vftCounts[k] += 1
		if info["cppBody"] is not None or (sym and k in ("tail_jmp", "ddtor", "vec_size", "zero_ctor")):
			owner, ownerConf = inferOwnerCpp(addr, ownerAddrs, ownerFiles)
			synthCandidates.append({
				"addr": f"0x{addr:08X}",
				"size": sz,
				"kind": k,
				"confidence": info["confidence"],
				"sym": sym,
				"demangled": dem,
				"cppBody": info["cppBody"],
				"owner": owner,
				"ownerConf": ownerConf,
				"vft": vftByFunc[addr][0][0] if addr in vftByFunc else None,
				"notes": info["notes"],
			})

	elapsed = time.time() - t0
	print(f"Scanned {total} unannotated functions <= {maxSize}B in {elapsed:.2f}s:")
	print(f"  {'kind':16s} {'count':>6s} {'bytes':>8s} {'named':>6s} {'vft':>6s}")
	for k, c in kindCounts.most_common():
		print(f"  {k:16s} {c:6d} {kindBytes[k]:8d} {namedCounts[k]:6d} {vftCounts[k]:6d}")
	directSynth = sum(v for k, v in kindCounts.items() if k not in ("other", "call_wrapper", "adjust_jmp", "empty_bytes"))
	print(f"\nDirect deterministic pattern matches: {directSynth}/{total} ({100.0 * directSynth / max(total, 1):.1f}%)")
	if outPath:
		p = pathlib.Path(outPath)
		p.parent.mkdir(parents=True, exist_ok=True)
		p.write_text(json.dumps({
			"maxSize": maxSize,
			"total": total,
			"kindCounts": dict(kindCounts),
			"kindBytes": dict(kindBytes),
			"candidates": synthCandidates[:2000],
		}, indent=2), encoding="utf-8", newline="\n")
		print(f"Wrote {p}")


def runVerifyNamed(state, maxSize=32, limit=50, compileCheck=False, workers=8, version="PROTOPC_2025"):
	image = state["image"]
	base = state["base"]
	sizes = state["sizes"]
	annotated = state["annotated"]
	knownByAddr = state["knownByAddr"]
	knownFirst = {a: ns[0] for a, ns in knownByAddr.items()}
	hasSize = state["hasSize"]
	ownerAddrs, ownerFiles = state["ownerAddrs"], state["ownerFiles"]

	items = []
	for addr, sz in sorted(sizes.items()):
		if addr in annotated or sz > maxSize or sz <= 0 or addr not in knownByAddr or addr not in hasSize:
			continue
		sym = knownByAddr[addr][0]
		if sym.startswith(("??_G", "??_E")):
			continue
		off = addr - base
		if not (0 <= off <= len(image) - sz):
			continue
		dem = demangleSymbol(sym)
		info = classifyFunction(image[off:off + sz], addr, image=image, base=base, knownByAddr=knownFirst, demangled=dem)
		if info["cppBody"] is None:
			continue
		owner, conf = inferOwnerCpp(addr, ownerAddrs, ownerFiles)
		items.append((addr, sz, sym, dem, info, owner, conf))
	print(f"Found {len(items)} named unannotated <= {maxSize}B functions with direct synthesized bodies:")
	shown = items[:limit]
	for addr, sz, sym, dem, info, owner, conf in shown:
		print(f"  0x{addr:08X} ({sz:2d}B) [{info['kind']:13s}] owner={owner or '?'} ({conf}) | {dem or sym} => {info['cppBody']}")
	if not compileCheck or not shown:
		return

	# Check exact byte match for synthesized bodies using a minimal standalone compilation probe where possible
	ctx = autopermute.Context(version)
	print(f"\nCompile-checking {len(shown)} synthesized patterns in standalone mode (workers={workers})...")

	def _probe(item):
		addr, sz, sym, dem, info, owner, conf = item
		# Only probe free/simple member patterns that don't require external class layouts
		body = info["cppBody"]
		if "mField_" in body:
			return addr, sym, "needs_struct", 0.0
		with tempfile.TemporaryDirectory() as td:
			cpp = pathlib.Path(td) / "probe.cpp"
			obj = pathlib.Path(td) / "probe.obj"
			retType = _inferReturnType(dem)
			cRet = {"bool": "bool", "float": "float", "ptr": "void*", "void": "void"}.get(retType, "int")
			code = f"{cRet} __cdecl probeFn()\n{body}\n"
			cpp.write_text(code, encoding="utf-8", newline="\n")
			cflags = list(build.CFLAGS)
			proc = subprocess.run([ctx.clExe, "/nologo"] + cflags + [f"/Fo{obj}", str(cpp)], env=ctx.env, capture_output=True, text=True)
			if proc.returncode != 0 or not obj.exists():
				return addr, sym, "compile_err", 0.0
			try:
				coff = objcmp.Coff(obj)
				ours, mask = coff.function("?probeFn@@YA" + {"bool": "_N", "float": "M", "ptr": "PAX", "void": "X"}.get(retType, "H") + "XZ")
			except Exception:
				return addr, sym, "no_sym", 0.0
			orig = image[addr - base:addr - base + sz]
			if len(ours) == len(orig) and all(mask[k] or ours[k] == orig[k] for k in range(sz)):
				return addr, sym, "exact_pattern", 100.0
			same = sum(1 for k in range(min(len(ours), len(orig))) if mask[k] or ours[k] == orig[k])
			return addr, sym, "diff", 100.0 * same / max(len(orig), 1)

	counts = collections.Counter()
	with ThreadPoolExecutor(max_workers=workers) as pool:
		for addr, sym, status, pct in pool.map(_probe, shown):
			counts[status] += 1
			if status == "exact_pattern":
				print(f"  [EXACT 100%] 0x{addr:08X} {sym}")
	print(f"Probe summary: {dict(counts)}")


def main():
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--scan", action="store_true")
	parser.add_argument("--cluster-classes", action="store_true")
	parser.add_argument("--verify-named", action="store_true")
	parser.add_argument("--compile-check", action="store_true")
	parser.add_argument("--max-size", type=int, default=48)
	parser.add_argument("--top-classes", type=int, default=25)
	parser.add_argument("--limit", type=int, default=50)
	parser.add_argument("--workers", type=int, default=8)
	parser.add_argument("--out")
	args = parser.parse_args()

	state = loadRepoState(args.version)
	if args.cluster_classes:
		classes = aggregateClassLayouts(state, topClasses=args.top_classes)
		print(f"Top {len(classes)} RTTI classes with unannotated vftable methods:")
		for c in classes:
			print(f"  {c['unannotatedBytes']:6d}B  {c['unannotatedCount']:3d} methods  {c['recoveredFields']:2d} fields  {c['class']} ({c['vftable']})")
		if args.out:
			p = pathlib.Path(args.out)
			p.parent.mkdir(parents=True, exist_ok=True)
			p.write_text(json.dumps(classes, indent=2), encoding="utf-8", newline="\n")
			print(f"Wrote {p}")
		return
	if args.verify_named:
		runVerifyNamed(state, maxSize=args.max_size, limit=args.limit, compileCheck=args.compile_check, workers=args.workers, version=args.version)
		return
	runScan(state, maxSize=args.max_size, outPath=args.out)


if __name__ == "__main__":
	main()
