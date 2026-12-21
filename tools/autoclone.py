"""Zero-LLM synthesizer and twin-cloner driving cl.exe + objcmp + autopermute v2 over worklist_57k.

	python tools/autoclone.py [--worklist local/scratch/worklist_57k/all_functions.tsv]
	                          [--tiers T1_micro_named,T2_twin92_named] [--limit 250]
	                          [--workers 10] [--permute-budget 30] [--min-draft-pct 50]
	                          [--unnamed-sandbox] [--out-dir local/scratch/autoclone_results] [--apply]

For each named unannotated function in the worklist:
  1. Synthesizes a valid VS 2005 C++ signature from the MSVC demangled symbol (reusing parameter names from a
     matched twin when available) and handles multi-level nested namespaces (e.g. proto::fightitems::motion).
  2. Generates candidate bodies: deterministic autosynth stubs (including raw-offset casts for field getters/setters),
     direct matched twin clones from tools/simindex.py, and Capstone immediate-adapted twin variants.
  3. Compiles candidates directly into the inferred owning .cpp (or twin's .cpp) in isolated temp dirs across
     multiple CPU cores, scores strictly via objcmp (exact size, masked bytes, checkConstants, checkTargets), and runs
     a fast diff-guided autopermute v2 burst on promising (>= permute-threshold) drafts.
  4. Saves safe partial drafts (>= min-draft-pct) and ready-to-feed warm LLM batch packs (`warm_batches/*.md`)
     containing already-compiling C++ + clean relocation-patched objcmp diffs.

In --unnamed-sandbox mode (0 LLM), compiles minimal standalone probe functions in an isolated TemporaryDirectory
(never touching src/ or config/) and scores COMDAT bytes directly against the original DLL image bytes.

Dry-run by default. Pass --apply ONLY to insert strictly verified 100.0% full-TU matches into src/.
"""

import argparse
import collections
from concurrent.futures import ThreadPoolExecutor, as_completed
import csv
import difflib
import json
import math
import pathlib
import random
import re
import struct
import subprocess
import sys
import tempfile
import threading
import time

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import autopermute  # noqa: E402
import build  # noqa: E402
import llmdecomp  # noqa: E402
import objcmp  # noqa: E402
import simindex  # noqa: E402

_THREAD_LOCAL = threading.local()
_ACCESS_RE = re.compile(r"^\s*(?:public|protected|private):\s*")
_IMM_TOKEN_RE = re.compile(r"(?<![A-Za-z0-9_])(0x[0-9a-f]+|\d+)(?![A-Za-z0-9_])", re.IGNORECASE)
_CPP_SKIP_RE = re.compile(
	r"//[^\n]*|/\*[\s\S]*?\*/|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'|([{}])"
)
_PROBE_DISP_RE = re.compile(r"\[([a-z0-9]+)(?:\s*([+-])\s*(0x[0-9a-f]+|[0-9]+))?\]", re.IGNORECASE)
_CALL_IDENT_RE = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(")
_C_KEYWORDS = {"if", "else", "for", "while", "switch", "return", "sizeof", "static_cast", "reinterpret_cast", "const_cast"}
_PRIMITIVE_TYPES = {
	"void", "bool", "char", "signed char", "unsigned char",
	"short", "unsigned short", "short int", "unsigned short int",
	"int", "unsigned int", "unsigned", "signed", "long", "unsigned long",
	"float", "double",
}


def _getDisassembler():
	md = getattr(_THREAD_LOCAL, "md", None)
	if md is None:
		md = Cs(CS_ARCH_X86, CS_MODE_32)
		_THREAD_LOCAL.md = md
	return md


def _splitParams(paramStr):
	s = paramStr.strip()
	if not s or s == "void":
		return []
	parts = []
	depth = 0
	last = 0
	for i, ch in enumerate(s):
		if ch in "<([":
			depth += 1
		elif ch in ">)]":
			depth = max(0, depth - 1)
		elif ch == "," and depth == 0:
			parts.append(s[last:i].strip())
			last = i + 1
	tail = s[last:].strip()
	if tail:
		parts.append(tail)
	return parts


def _extractTwinParamNames(twinSig):
	if not twinSig:
		return []
	openP = twinSig.find("(")
	closeP = twinSig.rfind(")")
	if openP == -1 or closeP == -1 or closeP <= openP:
		return []
	names = []
	for p in _splitParams(twinSig[openP + 1:closeP]):
		p = p.split("=", 1)[0].strip()
		m = re.search(r"([A-Za-z_][A-Za-z0-9_]*)\s*$", p)
		if m:
			names.append(m.group(1))
		else:
			return []
	return names


def _cleanType(text):
	t = re.sub(r"\b(class|struct|enum)\s+", "", text)
	t = re.sub(r"\s*([*&])\s*", r"\1 ", t)
	t = re.sub(r"\s+", " ", t).strip()
	# Fix trailing space before pointer/ref chains like `int *` -> `int*`
	t = t.replace(" * ", "* ").replace(" & ", "& ")
	return t.rstrip()


def _findMatchingParenReverse(text, closeIdx):
	depth = 0
	for i in range(closeIdx, -1, -1):
		if text[i] == ")":
			depth += 1
		elif text[i] == "(":
			depth -= 1
			if depth == 0:
				return i
	return -1


def buildSignatureFromDemangled(demangled, stripNs="", twinSig=None):
	"""Build a VS 2005 C++ function definition signature from an MSVC demangled name.

	Returns (signatureStr, namespaceName) or (None, "").
	"""
	if not demangled or "`" in demangled or "<" in demangled and "operator<" not in demangled:
		return None, ""
	s = _ACCESS_RE.sub("", demangled.strip())
	s = re.sub(r"\b(virtual|static)\s+", "", s)
	s = re.sub(r"\b(__thiscall|__cdecl|__stdcall|__fastcall)\s+", "", s)
	s = re.sub(r"\s+", " ", s).strip()

	isConst = False
	if s.endswith("const"):
		isConst = True
		s = s[:-5].strip()
	elif s.endswith(")const"):
		isConst = True
		s = s[:-5].strip()

	closeP = s.rfind(")")
	if closeP == -1 or closeP < len(s) - 2:
		return None, ""
	openP = _findMatchingParenReverse(s, closeP)
	if openP == -1:
		return None, ""
	head = s[:openP].strip()
	rawParams = s[openP + 1:closeP].strip()
	if not head or "operator" in head:
		return None, ""

	# Split head into (retType, qualName)
	tokens = head.split(" ")
	qualName = tokens[-1]
	retPart = " ".join(tokens[:-1]).strip()
	# Detect constructors / destructors (no return type)
	parts = qualName.split("::")
	isCtorDtor = len(parts) >= 2 and (parts[-1] == parts[-2] or parts[-1] == "~" + parts[-2])
	if isCtorDtor:
		retType = ""
	else:
		if not retPart:
			return None, ""
		retType = _cleanType(retPart)

	nsName = ""
	if stripNs:
		nsName = stripNs
	elif len(parts) >= 2:
		nsLimit = len(parts) - 2 if isCtorDtor else len(parts) - 1
		nsParts = []
		for seg in parts[:nsLimit]:
			if seg and (seg[0].isalpha() or seg[0] == "_") and seg.islower():
				nsParts.append(seg)
			else:
				break
		if nsParts:
			nsName = "::".join(nsParts)

	if nsName and qualName.startswith(nsName + "::"):
		displayName = qualName[len(nsName) + 2:]
	else:
		displayName = qualName

	paramTypes = [_cleanType(p) for p in _splitParams(rawParams)]
	twinNames = _extractTwinParamNames(twinSig)
	useNames = twinNames if len(twinNames) == len(paramTypes) else [f"a{i}" for i in range(len(paramTypes))]
	paramList = ", ".join(f"{pt} {nm}" for pt, nm in zip(paramTypes, useNames))
	constSuffix = " const" if isConst else ""
	if isCtorDtor:
		return f"{displayName}({paramList})", nsName
	return f"{retType} {displayName}({paramList}){constSuffix}", nsName


def _findNamespaceBlocks(text, start, end, targetName):
	"""Yield (openIdx, closeIdx) for top-level `namespace targetName { ... }` blocks inside text[start:end]."""
	pat = re.compile(r"(?<![A-Za-z0-9_])namespace\s+" + re.escape(targetName) + r"\s*$")
	stack = []
	depth = 0
	for m in _CPP_SKIP_RE.finditer(text, start, end):
		ch = m.group(1)
		if ch == "{":
			isMatch = False
			if depth == 0:
				head = text[max(start, m.start() - 120):m.start()]
				if pat.search(head):
					isMatch = True
			stack.append((m.start(), isMatch))
			depth += 1
		elif ch == "}":
			if stack:
				openIdx, isMatch = stack.pop()
				depth -= 1
				if isMatch:
					yield openIdx, m.start()


def _findBestNamespaceInsert(text, nsParts, start, end, depth=0):
	"""Find the deepest matching nested namespace chain in text[start:end].

	Returns (matchedDepth, insertPos) where insertPos is the index of the closing '}' of the deepest
	matched namespace block (or `end` when matchedDepth == 0).
	"""
	if depth >= len(nsParts):
		return depth, end
	target = nsParts[depth]
	bestDepth = depth
	bestClose = end
	for openIdx, closeIdx in _findNamespaceBlocks(text, start, end, target):
		d, pos = _findBestNamespaceInsert(text, nsParts, openIdx + 1, closeIdx, depth + 1)
		if d > bestDepth or (d == bestDepth and bestDepth == depth and bestClose == end):
			bestDepth = d
			bestClose = pos
		if bestDepth == len(nsParts):
			break
	return bestDepth, bestClose


def _wrapNestedNamespaces(nsParts, funcCode, baseIndent=0):
	body = funcCode.strip("\n")
	if not nsParts:
		return body
	innerIndent = "\t" * (baseIndent + len(nsParts))
	wrapped = "\n".join((innerIndent + line.lstrip("\t")) if line.strip() else "" for line in body.splitlines())
	for i in range(len(nsParts) - 1, -1, -1):
		pad = "\t" * (baseIndent + i)
		wrapped = f"{pad}namespace {nsParts[i]}\n{pad}{{\n{wrapped}\n{pad}}}"
	return wrapped


def insertIntoUnit(unitText, nsName, funcCode):
	"""Insert `funcCode` inside (potentially nested) `namespace a::b::c { ... }`, opening missing levels cleanly."""
	nsParts = [p.strip() for p in (nsName or "").split("::") if p.strip()]
	if nsParts:
		matchedDepth, closeIdx = _findBestNamespaceInsert(unitText, nsParts, 0, len(unitText))
		remaining = nsParts[matchedDepth:]
		if matchedDepth > 0:
			block = _wrapNestedNamespaces(remaining, funcCode, baseIndent=matchedDepth) if remaining else funcCode.strip("\n")
			prefix = unitText[:closeIdx].rstrip()
			closingPad = "\t" * max(matchedDepth - 1, 0)
			if remaining or matchedDepth > 1:
				return prefix + "\n\n" + block + "\n" + closingPad + unitText[closeIdx:]
			return prefix + "\n\n" + block + "\n" + unitText[closeIdx:]
		sep = "\n" if unitText.endswith("\n") else "\n\n"
		return unitText + f"{sep}\n{_wrapNestedNamespaces(nsParts, funcCode, baseIndent=0)}\n"
	sep = "\n" if unitText.endswith("\n") else "\n\n"
	return unitText + f"{sep}\n{funcCode.strip(chr(10))}\n"


def adaptTwinBody(twinBody, twinBytes, twinAddr, targetBytes, targetAddr, maxVariants=4):
	"""Compare twin and target x86 disassembly and produce immediate/offset-adapted twin body variants."""
	md = _getDisassembler()
	tInsns = list(md.disasm(bytes(twinBytes), twinAddr))
	qInsns = list(md.disasm(bytes(targetBytes), targetAddr))
	if not tInsns or len(tInsns) != len(qInsns):
		return []

	diffs = []
	seenPair = set()
	for ti, qi in zip(tInsns, qInsns):
		if ti.mnemonic != qi.mnemonic:
			continue
		if ti.mnemonic.startswith(("j", "call", "ret")):
			continue
		if "esp" in ti.op_str or "esp" in qi.op_str:
			continue
		if ti.op_str == qi.op_str:
			continue
		tImms = _IMM_TOKEN_RE.findall(ti.op_str)
		qImms = _IMM_TOKEN_RE.findall(qi.op_str)
		if len(tImms) != len(qImms):
			continue
		for a, b in zip(tImms, qImms):
			if a == b:
				continue
			try:
				va = int(a, 16) if a.lower().startswith("0x") else int(a, 10)
				vb = int(b, 16) if b.lower().startswith("0x") else int(b, 10)
			except ValueError:
				continue
			if va == vb or va >= 0x10000000 or vb >= 0x10000000:
				continue
			if (va, vb) not in seenPair:
				seenPair.add((va, vb))
				diffs.append((va, vb))

	if not diffs:
		return []

	def _replaceVal(text, oldVal, newVal):
		hexPat = re.compile(rf"(?<![A-Za-z0-9_])0x{oldVal:x}(?![A-Za-z0-9_])", re.IGNORECASE)
		updated = hexPat.sub(f"0x{newVal:X}", text)
		if updated == text and oldVal >= 4:
			decPat = re.compile(rf"(?<![A-Za-z0-9_]){oldVal}(?![A-Za-z0-9_])")
			updated = decPat.sub(str(newVal), text)
		return updated

	variants = []
	seenBodies = {twinBody}
	# Variant 1: apply all differing immediates at once
	allBody = twinBody
	for va, vb in diffs:
		allBody = _replaceVal(allBody, va, vb)
	if allBody not in seenBodies:
		seenBodies.add(allBody)
		variants.append(("twin_adapt_all", allBody))
	# Variants 2..N: apply single immediate substitutions
	for va, vb in diffs:
		if len(variants) >= maxVariants:
			break
		oneBody = _replaceVal(twinBody, va, vb)
		if oneBody not in seenBodies:
			seenBodies.add(oneBody)
			variants.append((f"twin_imm_{va:X}_to_{vb:X}", oneBody))
	return variants


def _synthOffsetBody(row):
	pattern = row.get("pattern") or ""
	dem = row.get("demangled") or ""
	notes = row.get("notes") or ""
	m = re.search(r"\+0x([0-9A-Fa-f]+)", notes)
	if not m:
		return None
	off = int(m.group(1), 16)
	retHead = dem.split("(", 1)[0]
	if pattern == "field_get_f32":
		return f"{{ return *(float*)((char*)this + 0x{off:X}); }}"
	if pattern == "field_get_8":
		ctype = "bool" if re.search(r"\bbool\b", retHead) else "unsigned char"
		return f"{{ return *({ctype}*)((char*)this + 0x{off:X}); }}"
	if pattern == "field_get_16":
		return f"{{ return *(unsigned short*)((char*)this + 0x{off:X}); }}"
	if pattern == "field_get_32":
		if "*" in retHead:
			ptrType = _cleanType(retHead)
			return f"{{ return *({ptrType}*)((char*)this + 0x{off:X}); }}"
		return f"{{ return *(int*)((char*)this + 0x{off:X}); }}"
	if pattern == "field_addr":
		return f"{{ return (void*)((char*)this + 0x{off:X}); }}"
	return None


def _buildCandidates(row, twinByAddr, ctx):
	"""Return list of (tag, body, twinSig) candidates for one worklist row."""
	cands = []
	synth = (row.get("synth_cpp") or "").strip()
	pattern = row.get("pattern") or ""
	if synth and "mField_" not in synth:
		cands.append((f"synth_{pattern}", synth, None))
	elif pattern in ("field_get_32", "field_get_16", "field_get_8", "field_get_f32", "field_addr"):
		offBody = _synthOffsetBody(row)
		if offBody:
			cands.append((f"offset_{pattern}", offBody, None))

	twinAddrStr = row.get("twin_addr") or ""
	twinScore = float(row.get("twin_score") or 0.0)
	if twinAddrStr and twinScore >= 0.85:
		tAddr = int(twinAddrStr, 16)
		twin = twinByAddr.get(tAddr)
		if twin is not None:
			tBody = twin["body"]
			tSig = twin["sig"]
			cands.append(("twin_raw", tBody, tSig))
			qAddr = int(row["address"], 16)
			qSz = int(row["size"])
			tSz = int(twin["size"])
			qOff = qAddr - ctx.base
			tOff = tAddr - ctx.base
			if 0 <= qOff <= len(ctx.image) - qSz and 0 <= tOff <= len(ctx.image) - tSz:
				for tag, vBody in adaptTwinBody(tBody, ctx.image[tOff:tOff + tSz], tAddr, ctx.image[qOff:qOff + qSz], qAddr):
					cands.append((tag, vBody, tSig))
	return cands


def _formatFuncBlock(address, sig, body):
	return f"\t// FUNCTION: ENGINE 0x{address:08X}\n\t{sig}\n\t{body}"


# --- Unnamed sandbox mode (0 LLM, isolated TemporaryDirectory) -------------------------------------------------------

def _parseIntLiteral(text):
	s = text.strip()
	if s.lower().startswith("-0x"):
		return -int(s[3:], 16)
	if s.lower().startswith("0x"):
		return int(s, 16)
	return int(s, 10)


def parseRetPopBytes(insns):
	"""Return callee stack pop size in bytes from the trailing `ret [N]` instruction, or None."""
	if not insns or insns[-1].mnemonic != "ret":
		return None
	op = insns[-1].op_str.strip()
	if not op:
		return 0
	try:
		val = _parseIntLiteral(op)
	except ValueError:
		return None
	return val if val >= 0 else None


def _extractDispFromInsn(opStr, reg="ecx"):
	m = _PROBE_DISP_RE.search(opStr)
	if not m or m.group(1).lower() != reg:
		return None
	if not m.group(3):
		return 0
	off = _parseIntLiteral(m.group(3))
	return -off if m.group(2) == "-" else off


def _formatProbeFloat(val):
	if not math.isfinite(val):
		return None
	if val == 0.0:
		return "-0.0f" if math.copysign(1.0, val) < 0 else "0.0f"
	if val == 1.0:
		return "1.0f"
	if val == -1.0:
		return "-1.0f"
	return f"{val:.9g}f"


def _makeStandaloneProbe(retType, params, body, isThiscall):
	bodyStr = body.strip()
	if not bodyStr.startswith("{"):
		bodyStr = "{ " + bodyStr + " }"
	if isThiscall:
		return (
			"struct __AutoProbe\n"
			"{\n"
			f"\t{retType} Probe({params});\n"
			"};\n\n"
			f"{retType} __AutoProbe::Probe({params})\n"
			f"{bodyStr}\n"
		)
	return (
		f"{retType} __cdecl AutoProbe({params})\n"
		f"{bodyStr}\n"
	)


def _isPrimitiveType(typeStr):
	t = _cleanType(typeStr)
	t = re.sub(r"\bconst\b", "", t)
	t = t.replace("*", " ").strip()
	t = re.sub(r"\s+", " ", t)
	return t in _PRIMITIVE_TYPES


def _isSelfContainedTwin(twinSig, twinBody):
	"""Return (retType, paramList, isThiscall) if a twin signature + body can compile standalone, else None."""
	if not twinSig or not twinBody:
		return None
	if any(tok in twinBody for tok in ("::", "namespace ", "class ", "struct ", "#include", "new ", "delete ", "->")):
		return None
	for m in _CALL_IDENT_RE.finditer(twinBody):
		if m.group(1) not in _C_KEYWORDS:
			return None
	s = _ACCESS_RE.sub("", twinSig.strip())
	s = re.sub(r"^\s*(?:inline|virtual|static)\s+", "", s)
	s = re.sub(r"\b(__thiscall|__cdecl|__stdcall|__fastcall)\s+", "", s).strip()
	if s.startswith("namespace ") or "<" in s or "`" in s or "~" in s or "operator" in s:
		return None
	if s.endswith("const"):
		s = s[:-5].strip()
	closeP = s.rfind(")")
	if closeP == -1 or closeP < len(s) - 1:
		return None
	openP = _findMatchingParenReverse(s, closeP)
	if openP == -1:
		return None
	head = s[:openP].strip()
	rawParams = s[openP + 1:closeP].strip()
	tokens = head.split()
	if len(tokens) < 2:
		return None
	funcName = tokens[-1]
	retType = _cleanType(" ".join(tokens[:-1]))
	if not _isPrimitiveType(retType):
		return None
	isThiscall = ("::" in funcName) or ("this" in twinBody)
	if funcName.count("::") > 1:
		return None
	paramsOut = []
	for i, p in enumerate(_splitParams(rawParams)):
		p = p.split("=", 1)[0].strip()
		m = re.match(r"^(.*?)\b([A-Za-z_][A-Za-z0-9_]*)$", p)
		if m and m.group(1).strip():
			pType = _cleanType(m.group(1))
			pName = m.group(2)
		else:
			pType = _cleanType(p)
			pName = f"a{i}"
		if not _isPrimitiveType(pType):
			return None
		paramsOut.append(f"{pType} {pName}")
	return retType, ", ".join(paramsOut), isThiscall


def buildUnnamedProbeCandidates(row, rawBytes, address, image=None, base=0x10000000, twinByAddr=None):
	"""Return (candidates, skipReason) where candidates is [(sourceText, tag, callingConv)]."""
	md = _getDisassembler()
	insns = list(md.disasm(bytes(rawBytes), address))
	if not insns:
		return [], "empty_bytes"
	retPop = parseRetPopBytes(insns)
	if retPop is None or retPop % 4 != 0 or retPop > 64:
		return [], "unsupported_ret"
	nStackArgs = retPop // 4
	defParams = ", ".join(f"int a{i}" for i in range(nStackArgs))
	pattern = row.get("pattern") or ""
	notes = row.get("notes") or ""
	hasVft = bool(row.get("vft_class"))
	cands = []

	def _emit(retType, params, body, isThiscall, tag):
		cc = "__thiscall" if isThiscall else "__cdecl"
		cands.append((_makeStandaloneProbe(retType, params, body, isThiscall), tag, cc))

	def _getOffset():
		if insns:
			off = _extractDispFromInsn(insns[0].op_str, "ecx")
			if off is not None:
				return off
		m = re.search(r"([+-]?0x[0-9A-Fa-f]+)", notes)
		return _parseIntLiteral(m.group(1)) if m else None

	if pattern == "empty_void":
		_emit("void", defParams, "{}", (nStackArgs > 0 or hasVft), "sandbox_empty_void")
		return cands, ""

	if pattern == "const_zero":
		isByte = (insns[0].mnemonic == "xor" and insns[0].op_str == "al, al")
		_emit("bool" if isByte else "int", defParams, "{ return false; }" if isByte else "{ return 0; }", (nStackArgs > 0 or hasVft), "sandbox_const_zero")
		return cands, ""

	if pattern == "const_int":
		val = None
		if insns[0].mnemonic == "mov" and insns[0].op_str.startswith("eax, "):
			try:
				val = _parseIntLiteral(insns[0].op_str.split(",", 1)[1])
			except ValueError:
				val = None
		if val is None and notes:
			try:
				val = _parseIntLiteral(notes)
			except ValueError:
				val = None
		if val is None:
			return [], "no_const_val"
		isThis = (nStackArgs > 0 or hasVft)
		if val >= 0x80000000 or val < 0:
			_emit("unsigned int", defParams, f"{{ return 0x{val & 0xFFFFFFFF:X}u; }}", isThis, "sandbox_const_uint")
		else:
			_emit("int", defParams, f"{{ return {val}; }}", isThis, "sandbox_const_int")
		return cands, ""

	if pattern == "const_float":
		lit = None
		if insns[0].mnemonic == "fldz":
			lit = "0.0f"
		elif insns[0].mnemonic == "fld1":
			lit = "1.0f"
		elif insns[0].mnemonic == "fld" and image is not None:
			m = re.search(r"dword ptr \[(0x[0-9a-f]+)\]", insns[0].op_str, re.IGNORECASE)
			if m:
				va = int(m.group(1), 16)
				off = va - base
				if 0 <= off <= len(image) - 4:
					lit = _formatProbeFloat(struct.unpack_from("<f", image, off)[0])
		if lit is None and notes:
			m = re.match(r"(-?[0-9.eE+-]+f?)", notes.strip())
			if m:
				s = m.group(1)
				lit = s if s.endswith("f") else s + "f"
		if lit is None:
			return [], "no_float_val"
		_emit("float", defParams, f"{{ return {lit}; }}", (nStackArgs > 0 or hasVft), "sandbox_const_float")
		return cands, ""

	if pattern == "field_get_32":
		off = _getOffset()
		if off is None:
			return [], "no_offset"
		_emit("int", defParams, f"{{ return *(int*)((char*)this + 0x{off:X}); }}", True, "sandbox_field_get_32")
		return cands, ""

	if pattern == "field_get_f32":
		off = _getOffset()
		if off is None:
			return [], "no_offset"
		_emit("float", defParams, f"{{ return *(float*)((char*)this + 0x{off:X}); }}", True, "sandbox_field_get_f32")
		return cands, ""

	if pattern == "field_get_16":
		off = _getOffset()
		if off is None:
			return [], "no_offset"
		mnem = insns[0].mnemonic
		if mnem == "movsx":
			_emit("int", defParams, f"{{ return *(short*)((char*)this + 0x{off:X}); }}", True, "sandbox_field_get_16s")
		elif mnem == "movzx":
			_emit("int", defParams, f"{{ return *(unsigned short*)((char*)this + 0x{off:X}); }}", True, "sandbox_field_get_16u")
		else:
			_emit("unsigned short", defParams, f"{{ return *(unsigned short*)((char*)this + 0x{off:X}); }}", True, "sandbox_field_get_16")
		return cands, ""

	if pattern == "field_get_8":
		off = _getOffset()
		if off is None:
			return [], "no_offset"
		mnem = insns[0].mnemonic
		if mnem == "movsx":
			_emit("int", defParams, f"{{ return *(signed char*)((char*)this + 0x{off:X}); }}", True, "sandbox_field_get_8s")
		elif mnem == "movzx":
			_emit("int", defParams, f"{{ return *(unsigned char*)((char*)this + 0x{off:X}); }}", True, "sandbox_field_get_8u")
		else:
			_emit("unsigned char", defParams, f"{{ return *(unsigned char*)((char*)this + 0x{off:X}); }}", True, "sandbox_field_get_8")
		return cands, ""

	if pattern == "field_addr":
		off = _getOffset()
		if off is None:
			return [], "no_offset"
		body = "{ return this; }" if off == 0 else f"{{ return (void*)((char*)this + 0x{off:X}); }}"
		_emit("void*", defParams, body, True, "sandbox_field_addr")
		return cands, ""

	if pattern == "field_set":
		off = None
		valType = "int"
		if len(insns) >= 2:
			off = _extractDispFromInsn(insns[1].op_str, "ecx")
			op0 = insns[0].op_str.lower()
			if "byte ptr" in op0 or insns[0].mnemonic == "mov" and op0.startswith(("al,", "cl,", "dl,")):
				valType = "unsigned char"
			elif "word ptr" in op0 and "dword" not in op0:
				valType = "unsigned short"
			elif insns[0].mnemonic in ("movss", "fld"):
				valType = "float"
		if off is None:
			m = re.search(r"\+0x([0-9A-Fa-f]+)", notes)
			if m:
				off = int(m.group(1), 16)
			if "(1B)" in notes:
				valType = "unsigned char"
			elif "(2B)" in notes:
				valType = "unsigned short"
		if off is None or nStackArgs < 1:
			return [], "unsupported_setter"
		pList = [f"{valType} a0"] + [f"int a{i}" for i in range(1, nStackArgs)]
		_emit("void", ", ".join(pList), f"{{ *({valType}*)((char*)this + 0x{off:X}) = a0; }}", True, "sandbox_field_set")
		return cands, ""

	if pattern == "zero_ctor" and len(insns) >= 3 and insns[0].mnemonic == "mov" and insns[0].op_str == "eax, ecx":
		stmts = []
		for insn in insns[1:-1]:
			if insn.mnemonic != "mov" or not insn.op_str.endswith(", 0"):
				stmts = []
				break
			off = _extractDispFromInsn(insn.op_str, "eax")
			if off is None:
				stmts = []
				break
			if insn.op_str.startswith("byte ptr"):
				stmts.append(f"*(unsigned char*)((char*)this + 0x{off:X}) = 0;")
			elif insn.op_str.startswith("word ptr"):
				stmts.append(f"*(unsigned short*)((char*)this + 0x{off:X}) = 0;")
			else:
				stmts.append(f"*(int*)((char*)this + 0x{off:X}) = 0;")
		if stmts:
			body = "{ " + " ".join(stmts) + " return this; }"
			_emit("__AutoProbe*", defParams, body, True, "sandbox_zero_ctor")
			return cands, ""

	if pattern == "vec_size" and len(insns) == 4 and [i.mnemonic for i in insns] == ["mov", "sub", "sar", "ret"]:
		oEnd = _extractDispFromInsn(insns[0].op_str, "ecx")
		oBeg = _extractDispFromInsn(insns[1].op_str, "ecx")
		if oEnd is not None and oBeg is not None and insns[2].op_str.startswith("eax, "):
			try:
				shift = _parseIntLiteral(insns[2].op_str.split(",", 1)[1])
			except ValueError:
				shift = None
			if shift is not None and 0 <= shift <= 16:
				body = f"{{ return (*(int*)((char*)this + 0x{oEnd:X}) - *(int*)((char*)this + 0x{oBeg:X})) >> {shift}; }}"
				_emit("int", defParams, body, True, "sandbox_vec_size")
				return cands, ""

	# Fallback for T3_twin92_unnamed: try a self-contained twin body when it needs no external headers
	twinAddrStr = row.get("twin_addr") or ""
	twinScore = float(row.get("twin_score") or 0.0)
	if twinByAddr and twinAddrStr and twinScore >= 0.90:
		tAddr = int(twinAddrStr, 16)
		twin = twinByAddr.get(tAddr)
		if twin is not None:
			parsed = _isSelfContainedTwin(twin.get("sig") or "", twin.get("body") or "")
			if parsed is not None:
				retType, paramList, isThis = parsed
				tBody = twin["body"]
				if nStackArgs > 0:
					isThis = True
				_emit(retType, paramList, tBody, isThis, "sandbox_twin_raw")
				if image is not None:
					tSz = int(twin["size"])
					tOff = tAddr - base
					if 0 <= tOff <= len(image) - tSz:
						for vTag, vBody in adaptTwinBody(tBody, image[tOff:tOff + tSz], tAddr, rawBytes, address, maxVariants=2):
							_emit(retType, paramList, vBody, isThis, f"sandbox_{vTag}")
				return cands, ""
			return [], "skipped_needs_headers"

	return [], "unsupported_pattern"


def buildUnnamedStubSource(row, rawBytes, address, image=None, base=0x10000000, twinByAddr=None):
	"""Return (sourceText, tag, callingConv) for the primary standalone probe, or (None, reason, '')."""
	cands, reason = buildUnnamedProbeCandidates(row, rawBytes, address, image=image, base=base, twinByAddr=twinByAddr)
	if not cands:
		return None, reason, ""
	return cands[0]


def findProbeComdat(coff, preferredPrefix="AutoProbe"):
	"""Locate the emitted COMDAT function symbol name inside a standalone probe COFF object."""
	fallback = None
	for name, value, section, storage in coff.symbols:
		if section > 0 and storage == 2 and coff.sections[section - 1]["name"].startswith(".text"):
			if preferredPrefix in name or "Probe" in name:
				return name
			if fallback is None:
				fallback = name
	return fallback


def scoreBytesAgainstOriginal(code, mask, original, origSize=None, coff=None, symbol=None, image=None, base=0x10000000):
	"""Score compiled COMDAT bytes directly against original DLL image bytes (ignoring relocations)."""
	if origSize is None:
		origSize = len(original)
	cmpLen = min(len(code), len(original))
	same = sum(1 for k in range(cmpLen) if mask[k] or code[k] == original[k])
	denom = max(len(code), origSize)
	bytePct = 100.0 * same / denom if denom else 0.0
	exact = (len(code) == origSize and cmpLen == origSize and same == origSize)
	constProblems = []
	if exact and coff is not None and symbol is not None and image is not None:
		constProblems = objcmp.checkConstants(coff, symbol, original[:origSize], image, base)
		if constProblems:
			exact = False
			bytePct = 100.0 * max(origSize - 1, 0) / origSize if origSize else 0.0
	return {
		"exact": exact,
		"bytePct": bytePct,
		"codeLen": len(code),
		"origSize": origSize,
		"same": same,
		"constProblems": constProblems,
	}


def processUnnamedRow(row, twinByAddr, ctx):
	"""Compile and score standalone probes for an unnamed function in an isolated TemporaryDirectory."""
	t0 = time.time()
	addr = int(row["address"], 16)
	origSize = ctx.sizes.get(addr, int(row["size"]))
	off = addr - ctx.base
	if origSize <= 0 or off < 0 or off + origSize > len(ctx.image):
		return {
			"address": row["address"], "tier": row["tier"], "size": origSize,
			"pattern": row.get("pattern") or "", "demangled": row.get("demangled") or "",
			"status": "no_candidate", "reason": "bad_range", "bestPct": 0.0,
			"unit": "", "evals": 0, "elapsed": time.time() - t0,
		}
	rawBytes = bytes(ctx.image[off:off + origSize])
	cands, reason = buildUnnamedProbeCandidates(row, rawBytes, addr, image=ctx.image, base=ctx.base, twinByAddr=twinByAddr)
	if not cands:
		status = "skipped_needs_headers" if reason == "skipped_needs_headers" else "no_candidate"
		return {
			"address": row["address"], "tier": row["tier"], "size": origSize,
			"pattern": row.get("pattern") or "", "demangled": row.get("demangled") or "",
			"status": status, "reason": reason, "bestPct": 0.0,
			"unit": "", "evals": 0, "elapsed": time.time() - t0,
		}

	best = None
	evals = 0
	lastErr = ""
	cflags = list(build.CFLAGS)
	md = _getDisassembler()
	with tempfile.TemporaryDirectory() as td:
		tempDir = pathlib.Path(td)
		for slot, (sourceText, tag, cc) in enumerate(cands, 1):
			cpp = tempDir / f"sb_{slot}.cpp"
			obj = tempDir / f"sb_{slot}.obj"
			cpp.write_text(sourceText, encoding="utf-8", newline="\n")
			proc = subprocess.run(
				[ctx.clExe, "/nologo"] + cflags + [f"/Fo{obj}", str(cpp)],
				env=ctx.env, capture_output=True, text=True,
			)
			evals += 1
			if proc.returncode != 0 or not obj.exists():
				stderr = (proc.stderr or "") + (proc.stdout or "")
				if stderr.strip():
					firstErr = next((l.strip() for l in stderr.splitlines() if "error" in l.lower()), stderr.splitlines()[0].strip())
					lastErr = firstErr[:140]
				continue
			try:
				coff = objcmp.Coff(obj)
				symName = findProbeComdat(coff)
				if not symName:
					lastErr = "no COMDAT symbol emitted"
					continue
				code, mask = coff.function(symName)
			except Exception as exc:
				lastErr = str(exc)[:140]
				continue
			sc = scoreBytesAgainstOriginal(code, mask, rawBytes, origSize=origSize, coff=coff, symbol=symName, image=ctx.image, base=ctx.base)
			if sc["exact"]:
				return {
					"address": row["address"], "tier": row["tier"], "size": origSize,
					"pattern": row.get("pattern") or "", "demangled": row.get("demangled") or "",
					"status": "exact_bytes_100", "bestPct": 100.0, "unit": "",
					"callingConv": cc, "sig": f"{cc} probe", "body": sourceText.strip(),
					"tag": tag, "codeLen": sc["codeLen"], "diff": "",
					"evals": evals, "elapsed": time.time() - t0,
				}
			if best is None or sc["bytePct"] > best["bestPct"]:
				ourDis = [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(code, addr)]
				origDis = [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(rawBytes, addr)]
				diffText = "\n".join(difflib.unified_diff(origDis, ourDis, "original", "ours", n=2, lineterm=""))
				best = {
					"address": row["address"], "tier": row["tier"], "size": origSize,
					"pattern": row.get("pattern") or "", "demangled": row.get("demangled") or "",
					"status": "compiled", "bestPct": sc["bytePct"], "unit": "",
					"callingConv": cc, "sig": f"{cc} probe", "body": sourceText.strip(),
					"tag": tag, "codeLen": sc["codeLen"], "diff": diffText,
					"evals": evals, "elapsed": time.time() - t0,
				}
				if sc["constProblems"]:
					best["constProblems"] = sc["constProblems"]

	if best is None:
		return {
			"address": row["address"], "tier": row["tier"], "size": origSize,
			"pattern": row.get("pattern") or "", "demangled": row.get("demangled") or "",
			"status": "compile_fail", "bestPct": 0.0, "unit": "",
			"error": lastErr, "evals": evals, "elapsed": time.time() - t0,
		}
	best["evals"] = evals
	best["elapsed"] = time.time() - t0
	if best["bestPct"] >= 70.0:
		best["status"] = "warm_70_99"
	elif best["bestPct"] >= 50.0:
		best["status"] = "warm_50_69"
	else:
		best["status"] = "compiled_under_50"
	return best


def processRow(row, twinByAddr, ctx, permuteThreshold=70.0, permuteBudget=30):
	t0 = time.time()
	addr = int(row["address"], 16)
	origSize = ctx.sizes.get(addr, int(row["size"]))
	dem = row.get("demangled") or ""
	cands = _buildCandidates(row, twinByAddr, ctx)
	if not cands:
		return {"address": row["address"], "tier": row["tier"], "size": origSize, "demangled": dem, "status": "no_candidate", "bestPct": 0.0, "unit": "", "elapsed": time.time() - t0, "evals": 0}

	unitChoices = []
	for u in (row.get("owner_cpp") or "", row.get("twin_src") or ""):
		if u and u not in unitChoices and (ROOT / u).exists():
			unitChoices.append(u)
	if not unitChoices:
		return {"address": row["address"], "tier": row["tier"], "size": origSize, "demangled": dem, "status": "no_unit", "bestPct": 0.0, "unit": "", "elapsed": time.time() - t0, "evals": 0}

	best = None
	evals = 0
	lastErr = ""
	for relUnit in unitChoices:
		srcPath = ROOT / relUnit
		unitText = srcPath.read_text(encoding="utf-8", errors="replace")
		if re.search(rf"//\s*FUNCTION:\s*ENGINE\s+0x{addr:08X}\b", unitText, re.IGNORECASE):
			return {"address": row["address"], "tier": row["tier"], "size": origSize, "demangled": dem, "status": "already_present", "bestPct": 0.0, "unit": relUnit, "elapsed": time.time() - t0, "evals": evals}
		cflags = build.cflagsFor(srcPath)
		with tempfile.TemporaryDirectory(dir=srcPath.parent) as td:
			tempDir = pathlib.Path(td)
			slot = 0
			for tag, body, twinSig in cands:
				sig, nsName = buildSignatureFromDemangled(dem, twinSig=twinSig)
				if not sig:
					continue
				slot += 1
				funcBlock = _formatFuncBlock(addr, sig, body)
				rendered = insertIntoUnit(unitText, nsName, funcBlock)
				d = ctx.compileAndScoreDetailed(rendered, cflags, addr, tempDir, slot)
				evals += 1
				if d["fitness"] < 0:
					if d.get("stderr"):
						firstErr = next((l.strip() for l in d["stderr"].splitlines() if "error" in l.lower()), d["stderr"].splitlines()[0].strip())
						lastErr = firstErr[:140]
					continue
				if d["matched"]:
					return {
						"address": row["address"], "tier": row["tier"], "size": origSize, "demangled": dem,
						"status": "matched_100", "bestPct": 100.0, "fitness": 100.0, "unit": relUnit,
						"nsName": nsName, "sig": sig, "body": body, "tag": tag, "diff": "",
						"evals": evals, "elapsed": time.time() - t0,
					}
				if best is None or llmdecomp._isBetter(d["bytePct"], d["fitness"], best["bestPct"], best["fitness"]):
					best = {
						"address": row["address"], "tier": row["tier"], "size": origSize, "demangled": dem,
						"status": "compiled", "bestPct": d["bytePct"], "fitness": d["fitness"], "unit": relUnit,
						"nsName": nsName, "sig": sig, "body": body, "tag": tag, "diff": d["diff"],
						"hints": d["hints"], "evals": evals, "elapsed": time.time() - t0,
					}
			# Run a quick autopermute v2 burst on the best compiled candidate if >= threshold
			if best is not None and best["unit"] == relUnit and permuteBudget > 0 and best["bestPct"] >= permuteThreshold:
				rng = random.Random(addr & 0xFFFF)
				muts = autopermute.generateMutations(best["body"], rng, maxCandidates=permuteBudget, hints=best["hints"])
				for mTag, mBody in muts[:permuteBudget]:
					slot += 1
					rendered = insertIntoUnit(unitText, best["nsName"], _formatFuncBlock(addr, best["sig"], mBody))
					d = ctx.compileAndScoreDetailed(rendered, cflags, addr, tempDir, slot)
					evals += 1
					if d["fitness"] < 0:
						continue
					if d["matched"]:
						return {
							"address": row["address"], "tier": row["tier"], "size": origSize, "demangled": dem,
							"status": "matched_100", "bestPct": 100.0, "fitness": 100.0, "unit": relUnit,
							"nsName": best["nsName"], "sig": best["sig"], "body": mBody, "tag": f"{best['tag']}+{mTag}",
							"diff": "", "evals": evals, "elapsed": time.time() - t0,
						}
					if llmdecomp._isBetter(d["bytePct"], d["fitness"], best["bestPct"], best["fitness"]):
						best["bestPct"] = d["bytePct"]
						best["fitness"] = d["fitness"]
						best["body"] = mBody
						best["diff"] = d["diff"]
						best["hints"] = d["hints"]
						best["tag"] = f"{best['tag']}+{mTag}"
		if best is not None:
			break

	if best is None:
		return {"address": row["address"], "tier": row["tier"], "size": origSize, "demangled": dem, "status": "compile_fail", "bestPct": 0.0, "unit": unitChoices[0], "error": lastErr, "evals": evals, "elapsed": time.time() - t0}
	best["evals"] = evals
	best["elapsed"] = time.time() - t0
	if best["bestPct"] >= 70.0:
		best["status"] = "warm_70_99"
	elif best["bestPct"] >= 50.0:
		best["status"] = "warm_50_69"
	else:
		best["status"] = "compiled_under_50"
	best.pop("hints", None)
	return best


def writeWarmOutputs(results, outDir, minDraftPct=50.0, batchSize=10, mode="named"):
	outDir = pathlib.Path(outDir)
	draftsDir = outDir / "drafts"
	warmDir = outDir / "warm_batches"
	draftsDir.mkdir(parents=True, exist_ok=True)
	warmDir.mkdir(parents=True, exist_ok=True)

	warm = [r for r in results if r["status"] in ("warm_70_99", "warm_50_69") and r["bestPct"] >= minDraftPct]
	warm.sort(key=lambda r: (-r["bestPct"], r.get("unit") or "", r["address"]))
	for r in warm:
		addr = int(r["address"], 16)
		where = r.get("unit") or "unnamed_sandbox"
		(draftsDir / f"{r['address']}.cpp").write_text(
			llmdecomp.formatSafeDraft(addr, r["sig"], r["body"], r["bestPct"], f"autoclone {r['tag']} -> {where}"),
			encoding="utf-8",
			newline="\n",
		)

	batchCount = 0
	for start in range(0, len(warm), batchSize):
		batchCount += 1
		chunk = warm[start:start + batchSize]
		lines = [
			f"# Warm LLM Batch {batchCount:03d} ({len(chunk)} already-compiling functions, 0-LLM pre-matched)",
			"",
			"Each function below ALREADY compiles in VS 2005 SP1. Fix ONLY the remaining asm diff to reach 100.0%.",
			"",
		]
		for i, r in enumerate(chunk, 1):
			where = r.get("unit") or "sandbox"
			lines.extend([
				f"## {i}. `{r['address']}` ({r['size']}B, **{r['bestPct']:.1f}%**) in `{where}`",
				f"- Demangled: `{r['demangled']}`",
				f"- Strategy: `{r['tag']}`",
				"",
				"```cpp",
				r["sig"],
				r["body"],
				"```",
				"",
			])
			if r.get("diff"):
				lines.extend(["```diff", r["diff"][:2000], "```", ""])
		(warmDir / f"warm_batch_{batchCount:03d}.md").write_text("\n".join(lines), encoding="utf-8", newline="\n")

	counts = collections.Counter(r["status"] for r in results)
	tierCounts = collections.defaultdict(lambda: collections.Counter())
	for r in results:
		tierCounts[r["tier"]][r["status"]] += 1
	report = {
		"mode": mode,
		"tested": len(results),
		"exact_bytes_100": counts["exact_bytes_100"],
		"matched_100": counts["matched_100"],
		"warm_70_99": counts["warm_70_99"],
		"warm_50_69": counts["warm_50_69"],
		"compiled_under_50": counts["compiled_under_50"],
		"compile_fail": counts["compile_fail"],
		"counts": dict(counts),
		"tierCounts": {t: dict(c) for t, c in sorted(tierCounts.items())},
		"warmBatches": batchCount,
		"results": results,
	}
	reportPath = outDir / "report.json"
	reportPath.write_text(json.dumps(report, indent=2), encoding="utf-8", newline="\n")
	return counts, batchCount, reportPath


def _selectRowsByTier(worklistPath, wantedTiers, limit):
	byTier = collections.defaultdict(list)
	with pathlib.Path(worklistPath).open(encoding="utf-8") as f:
		for r in csv.DictReader(f, delimiter="\t"):
			if r["tier"] not in wantedTiers:
				continue
			if r.get("pattern") == "ddtor":
				continue
			byTier[r["tier"]].append(r)
	if len(wantedTiers) > 1 and limit > 0:
		tierOrder = [t for t in sorted(wantedTiers) if byTier[t]]
		rows = []
		idx = 0
		while len(rows) < limit:
			added = False
			for t in tierOrder:
				if idx < len(byTier[t]):
					rows.append(byTier[t][idx])
					added = True
					if len(rows) >= limit:
						break
			if not added:
				break
			idx += 1
		return rows
	rows = [r for t in sorted(wantedTiers) for r in byTier[t]]
	return rows[:limit] if limit > 0 else rows


def main():
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--worklist", default=str(ROOT / "local" / "scratch" / "worklist_57k" / "all_functions.tsv"))
	parser.add_argument("--tiers", default="T1_micro_named,T2_twin92_named")
	parser.add_argument("--limit", type=int, default=250)
	parser.add_argument("--workers", type=int, default=10)
	parser.add_argument("--permute-threshold", type=float, default=70.0)
	parser.add_argument("--permute-budget", type=int, default=30)
	parser.add_argument("--min-draft-pct", type=float, default=50.0)
	parser.add_argument("--out-dir", default=str(ROOT / "local" / "scratch" / "autoclone_results"))
	parser.add_argument("--unnamed-sandbox", action="store_true", help="compile standalone probes in isolated temp dirs (never touches src/ or config/)")
	parser.add_argument("--apply", action="store_true", help="insert strictly verified 100.0%% matches into src/")
	args = parser.parse_args()

	if args.unnamed_sandbox and args.apply:
		sys.exit("--apply cannot be combined with --unnamed-sandbox")

	t0 = time.time()
	wantedTiers = {t.strip() for t in args.tiers.split(",") if t.strip()}
	rows = _selectRowsByTier(args.worklist, wantedTiers, args.limit)
	selectedTierCounts = collections.Counter(r["tier"] for r in rows)

	ctx = autopermute.Context(args.version)
	simIdx = simindex.SimIndex.load()
	twinByAddr = {m["addr"]: m for m in simIdx.meta}
	mode = "unnamed_sandbox" if args.unnamed_sandbox else "named"
	print(f"Running 0-LLM autoclone ({mode}) on {len(rows)} functions (tiers={dict(sorted(selectedTierCounts.items()))}, workers={args.workers}, permute_budget={args.permute_budget})...", flush=True)

	results = []
	liveCounts = collections.Counter()
	with ThreadPoolExecutor(max_workers=max(args.workers, 1)) as pool:
		if args.unnamed_sandbox:
			futs = {pool.submit(processUnnamedRow, r, twinByAddr, ctx): r for r in rows}
		else:
			futs = {pool.submit(processRow, r, twinByAddr, ctx, args.permute_threshold, args.permute_budget): r for r in rows}
		done = 0
		for fut in as_completed(futs):
			res = fut.result()
			results.append(res)
			liveCounts[res["status"]] += 1
			done += 1
			if res["status"] in ("matched_100", "warm_70_99", "warm_50_69") or (res["status"] == "exact_bytes_100" and liveCounts["exact_bytes_100"] <= 30):
				where = res.get("unit") or res.get("pattern") or res["tier"]
				print(f"  [{done}/{len(rows)}] {res['status']:15s} {res['address']} ({res['size']:3d}B) {res['bestPct']:5.1f}% [{res.get('tag','')}]  {where}", flush=True)
			elif done % 50 == 0 or done == len(rows):
				print(f"  [{done}/{len(rows)}] progress: {dict(liveCounts)}", flush=True)

	counts, batchCount, reportPath = writeWarmOutputs(results, args.out_dir, minDraftPct=args.min_draft_pct, mode=mode)
	if args.apply:
		applied = 0
		byUnit = collections.defaultdict(list)
		for r in results:
			if r["status"] == "matched_100":
				byUnit[r["unit"]].append(r)
		for relUnit, items in byUnit.items():
			p = ROOT / relUnit
			text = p.read_text(encoding="utf-8", errors="replace")
			for r in items:
				addr = int(r["address"], 16)
				if re.search(rf"//\s*FUNCTION:\s*ENGINE\s+0x{addr:08X}\b", text, re.IGNORECASE):
					continue
				text = insertIntoUnit(text, r["nsName"], _formatFuncBlock(addr, r["sig"], r["body"]))
				applied += 1
			p.write_text(text, encoding="utf-8", newline="\n")
		print(f"Applied {applied} strictly 100.0%-verified matches to src/.")

	elapsed = time.time() - t0
	print(f"\nSummary ({elapsed:.1f}s total, 0 LLM calls, mode={mode}):")
	print(f"  tested:            {len(results)}")
	if args.unnamed_sandbox:
		print(f"  exact_bytes_100:   {counts['exact_bytes_100']}")
	else:
		print(f"  matched_100:       {counts['matched_100']}")
	print(f"  warm_70_99:        {counts['warm_70_99']}")
	print(f"  warm_50_69:        {counts['warm_50_69']}")
	print(f"  compiled_under_50: {counts['compiled_under_50']}")
	print(f"  compile_fail:      {counts['compile_fail']}")
	print(f"  skipped/no_cand:   {counts['skipped_needs_headers'] + counts['no_candidate'] + counts['no_unit']}")
	print(f"  warm_batches:      {batchCount}")
	print(f"  report:            {reportPath}")


if __name__ == "__main__":
	main()
