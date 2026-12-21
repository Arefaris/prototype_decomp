"""Zero-marker multi-core VS 2005 C++ mutation permuter and EQUIVALENT promoter.

	python tools/autopermute.py SOURCE.cpp ADDRESS [--budget 80] [--workers 8] [--seed 1] [--out best.cpp] [--apply]
	python tools/autopermute.py --sweep-equivalent [--min-pct 85] [--max-size 120] [--limit-funcs 30]
	                            [--budget 60] [--workers 8] [--seed 1] [--apply]

Unlike tools/permute.py, no manual PERMUTE_* markers are required: autopermute extracts the function under
`// FUNCTION: ENGINE 0x...` automatically, applies 12 semantics-preserving C++ mutation operators (statement
reordering, declaration split/merge/reorder, operand commutation, comparison flips, if/else polarity, bool forms,
compound assignments and inc/dec forms, loop conversions, ternary/if conversions, && splitting, local int/uint
toggles, and float/return micro-transforms), compiles candidates directly with cl.exe in parallel, and scores them
in-process with objcmp (exact size, masked byte equality, checkConstants, checkTargets).

A function is promoted to a match ONLY when it passes the full 100.0% strict objcmp gate. Dry-run by default.
"""

import argparse
from concurrent.futures import ThreadPoolExecutor
import difflib
import hashlib
import os
import pathlib
import random
import re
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
import build  # noqa: E402
import cl8  # noqa: E402
import objcmp  # noqa: E402
import unitcheck  # noqa: E402

FUNC_ANN_RE = re.compile(r"//\s*FUNCTION:\s*ENGINE\s+(0x[0-9A-Fa-f]+)", re.IGNORECASE)
_THREAD_LOCAL = threading.local()


def _getDisassembler():
	md = getattr(_THREAD_LOCAL, "md", None)
	if md is None:
		md = Cs(CS_ARCH_X86, CS_MODE_32)
		_THREAD_LOCAL.md = md
	return md


# --- C++ lexical helpers (comments, strings, balanced delimiters) ---------------------------------------------------

def scanForwardCode(text, start, end=None):
	"""Yield (index, char) for characters outside string/char literals and // or /* */ comments."""
	if end is None:
		end = len(text)
	i = start
	while i < end:
		ch = text[i]
		if ch == "/" and i + 1 < end:
			nxt = text[i + 1]
			if nxt == "/":
				nl = text.find("\n", i + 2, end)
				i = end if nl == -1 else nl + 1
				continue
			if nxt == "*":
				close = text.find("*/", i + 2, end)
				i = end if close == -1 else close + 2
				continue
		if ch in ('"', "'"):
			quote = ch
			i += 1
			while i < end:
				if text[i] == "\\":
					i += 2
					continue
				if text[i] == quote:
					i += 1
					break
				i += 1
			continue
		yield i, ch
		i += 1


def findMatching(text, openIndex, openCh="{", closeCh="}"):
	"""Index of the matching closeCh for openCh at openIndex, or -1."""
	if openIndex < 0 or openIndex >= len(text) or text[openIndex] != openCh:
		return -1
	depth = 0
	for i, ch in scanForwardCode(text, openIndex):
		if ch == openCh:
			depth += 1
		elif ch == closeCh:
			depth -= 1
			if depth == 0:
				return i
	return -1


def splitTopLevel(expr, op):
	"""Split expr on top-level occurrences of operator `op` (respecting parens/brackets and avoiding longer ops)."""
	parts = []
	last = 0
	paren = bracket = brace = 0
	opLen = len(op)
	for i, ch in scanForwardCode(expr, 0):
		if ch == "(":
			paren += 1
		elif ch == ")":
			paren -= 1
		elif ch == "[":
			bracket += 1
		elif ch == "]":
			bracket -= 1
		elif ch == "{":
			brace += 1
		elif ch == "}":
			brace -= 1
		elif paren == 0 and bracket == 0 and brace == 0 and expr.startswith(op, i):
			prev = expr[i - 1] if i > 0 else ""
			nxt = expr[i + opLen] if i + opLen < len(expr) else ""
			if op in ("+", "*", "&", "|", "^") and (nxt == "=" or prev == op or nxt == op):
				continue
			if op == "+" and prev in ("", "(", ",", "=", "?", ":", "+", "-", "*", "/", "%", "<", ">", "!", "&", "|", "^"):
				continue
			parts.append(expr[last:i].strip())
			last = i + opLen
	parts.append(expr[last:].strip())
	return parts


def extractFunction(text, address):
	"""Locate the function annotated with `// FUNCTION: ENGINE 0xADDRESS`.

	Returns dict with keys: annLineStart, bodyOpen, bodyClose (inclusive of braces), equivRange (start, end or None),
	or None if not found / no function body (e.g. guarded out or declaration only).
	"""
	target = int(address, 16) if isinstance(address, str) else address
	found = None
	for m in FUNC_ANN_RE.finditer(text):
		if int(m.group(1), 16) == target:
			found = m
			break
	if found is None:
		return None
	lineStart = text.rfind("\n", 0, found.start()) + 1
	pos = found.end()
	nl = text.find("\n", pos)
	if nl == -1:
		return None
	pos = nl + 1

	equivRange = None
	while pos < len(text):
		lineEnd = text.find("\n", pos)
		if lineEnd == -1:
			lineEnd = len(text)
		line = text[pos:lineEnd]
		stripped = line.strip()
		if stripped == "" or stripped.startswith("//"):
			if re.match(r"^\s*//\s*EQUIVALENT\b", line):
				startEq = pos
				endEq = lineEnd + (1 if lineEnd < len(text) else 0)
				# Also eat wrapped continuation comment lines immediately following
				scan = endEq
				while scan < len(text):
					sEnd = text.find("\n", scan)
					if sEnd == -1:
						sEnd = len(text)
					sLine = text[scan:sEnd]
					sStrip = sLine.strip()
					if sStrip.startswith("//") and not FUNC_ANN_RE.search(sLine) and not re.match(r"^\s*//\s*(NONMATCHING|EQUIVALENT)\b", sLine):
						endEq = sEnd + (1 if sEnd < len(text) else 0)
						scan = endEq
					else:
						break
				equivRange = (startEq, endEq)
				pos = endEq
				continue
			pos = lineEnd + (1 if lineEnd < len(text) else 0)
			continue
		if stripped.startswith("#"):
			pos = lineEnd + (1 if lineEnd < len(text) else 0)
			continue
		break

	# Scan forward from signature start to '{' (abort if ';' appears first at paren depth 0)
	paren = 0
	bodyOpen = -1
	for i, ch in scanForwardCode(text, pos):
		if ch == "(":
			paren += 1
		elif ch == ")":
			paren -= 1
		elif paren == 0 and ch == "{":
			bodyOpen = i
			break
		elif paren == 0 and ch == ";":
			return None
	if bodyOpen == -1:
		return None
	bodyClose = findMatching(text, bodyOpen, "{", "}")
	if bodyClose == -1:
		return None
	return {
		"annLineStart": lineStart,
		"sigStart": pos,
		"bodyOpen": bodyOpen,
		"bodyClose": bodyClose,
		"equivRange": equivRange,
	}


def stripEquivalentComments(text, equivRange):
	if equivRange is None:
		return text
	start, end = equivRange
	return text[:start] + text[end:]


def splitStatements(blockContent):
	"""Split the interior of a { ... } block into top-level statements preserving raw text/whitespace."""
	stmts = []
	start = 0
	paren = bracket = brace = 0
	i = 0
	n = len(blockContent)
	while i < n:
		ch = blockContent[i]
		if ch == "/" and i + 1 < n:
			if blockContent[i + 1] == "/":
				nl = blockContent.find("\n", i + 2)
				i = n if nl == -1 else nl + 1
				continue
			if blockContent[i + 1] == "*":
				close = blockContent.find("*/", i + 2)
				i = n if close == -1 else close + 2
				continue
		if ch in ('"', "'"):
			quote = ch
			i += 1
			while i < n:
				if blockContent[i] == "\\":
					i += 2
					continue
				if blockContent[i] == quote:
					i += 1
					break
				i += 1
			continue
		if ch == "(":
			paren += 1
		elif ch == ")":
			paren -= 1
		elif ch == "[":
			bracket += 1
		elif ch == "]":
			bracket -= 1
		elif ch == "{":
			brace += 1
		elif ch == "}":
			brace -= 1
			if paren == 0 and bracket == 0 and brace == 0:
				# Peek ahead to keep trailing `else ...` or `while (...);` attached to the same statement
				j = i + 1
				while j < n and blockContent[j] in " \t\r\n":
					j += 1
				if blockContent.startswith("else", j) and (j + 4 >= n or not (blockContent[j + 4].isalnum() or blockContent[j + 4] == "_")):
					i = j
					continue
				if blockContent.startswith("while", j) and (j + 5 >= n or not (blockContent[j + 5].isalnum() or blockContent[j + 5] == "_")):
					i = j
					continue
				stmts.append(blockContent[start:i + 1])
				start = i + 1
		elif ch == ";" and paren == 0 and bracket == 0 and brace == 0:
			stmts.append(blockContent[start:i + 1])
			start = i + 1
		i += 1
	tail = blockContent[start:]
	if tail.strip():
		stmts.append(tail)
	return stmts


def _isSimpleStmt(stmt):
	s = stmt.strip()
	if not s or s.startswith(("#", "//", "/*", "case ", "default:")):
		return False
	if re.match(r"^(if|for|while|do|switch|return|break|continue|goto)\b", s):
		return False
	return s.endswith(";") and "{" not in s and "}" not in s


# --- 12 Semantics-preserving VS 2005 mutation operators ---------------------------------------------------------------

DECL_RE = re.compile(
	r"^([ \t]*)((?:const\s+|static\s+|volatile\s+|unsigned\s+|signed\s+)*"
	r"[A-Za-z_][A-Za-z0-9_:<>]*\s*\*?\s*&?\s*)([A-Za-z_][A-Za-z0-9_]*)\s*=\s*([^;]+);\s*$",
	re.M,
)
BARE_DECL_RE = re.compile(
	r"^([ \t]*)((?:const\s+|static\s+|volatile\s+|unsigned\s+|signed\s+)*"
	r"[A-Za-z_][A-Za-z0-9_:<>]*\s*\*?\s*&?\s*)([A-Za-z_][A-Za-z0-9_]*)\s*;\s*$",
	re.M,
)
ASSIGN_RE = re.compile(r"^([ \t]*)([A-Za-z_][A-Za-z0-9_]*)\s*=\s*([^;]+);\s*$")


def _extractBlocks(body):
	"""Return list of (innerStart, innerEnd) for all { ... } blocks inside body (including outer body)."""
	blocks = []
	stack = []
	for i, ch in scanForwardCode(body, 0):
		if ch == "{":
			stack.append(i + 1)
		elif ch == "}" and stack:
			blocks.append((stack.pop(), i))
	return blocks


def mutateSwapStatements(body):
	"""1. Swap adjacent simple statements or move a statement within a block."""
	results = []
	for bStart, bEnd in _extractBlocks(body):
		inner = body[bStart:bEnd]
		stmts = splitStatements(inner)
		if len(stmts) < 2:
			continue
		for i in range(len(stmts) - 1):
			if not (_isSimpleStmt(stmts[i]) and _isSimpleStmt(stmts[i + 1])):
				continue
			swapped = list(stmts)
			swapped[i], swapped[i + 1] = swapped[i + 1], swapped[i]
			cand = body[:bStart] + "".join(swapped) + body[bEnd:]
			if cand != body:
				results.append(("swap_stmt", cand))
		# Also try moving a simple statement 2 positions earlier/later
		for i in range(len(stmts)):
			if not _isSimpleStmt(stmts[i]):
				continue
			for j in (i - 2, i + 2):
				if 0 <= j < len(stmts) and _isSimpleStmt(stmts[j]):
					moved = list(stmts)
					item = moved.pop(i)
					moved.insert(j, item)
					cand = body[:bStart] + "".join(moved) + body[bEnd:]
					if cand != body:
						results.append(("move_stmt", cand))
	return results


def mutateDecls(body):
	"""2. Split `Type x = expr;` <-> `Type x; x = expr;` and reorder consecutive declarations."""
	results = []
	for m in DECL_RE.finditer(body):
		indent, typePart, name, expr = m.groups()
		if typePart.strip().startswith(("const ", "static ")) or typePart.strip().endswith("&"):
			continue
		if typePart.strip() in ("return", "else", "case", "goto"):
			continue
		if any(kw in typePart for kw in ("return", "delete", "throw")):
			continue
		repl = f"{indent}{typePart}{name};\n{indent}{name} = {expr.strip()};"
		results.append(("split_decl", body[:m.start()] + repl + body[m.end():]))
	# Merge bare decl immediately followed by assignment to same name
	for bStart, bEnd in _extractBlocks(body):
		inner = body[bStart:bEnd]
		stmts = splitStatements(inner)
		for i in range(len(stmts) - 1):
			m1 = BARE_DECL_RE.match(stmts[i].lstrip("\r\n"))
			m2 = ASSIGN_RE.match(stmts[i + 1].lstrip("\r\n"))
			if m1 and m2 and m1.group(3) == m2.group(2):
				indent, typePart, name = m1.groups()
				if typePart.strip() in ("return", "else", "case", "goto"):
					continue
				merged = list(stmts)
				lead = stmts[i][:len(stmts[i]) - len(stmts[i].lstrip("\r\n"))]
				merged[i] = f"{lead}{indent}{typePart}{name} = {m2.group(3).strip()};"
				merged.pop(i + 1)
				results.append(("merge_decl", body[:bStart] + "".join(merged) + body[bEnd:]))
		# Reorder adjacent declarations
		for i in range(len(stmts) - 1):
			s1 = stmts[i].lstrip("\r\n")
			s2 = stmts[i + 1].lstrip("\r\n")
			if (BARE_DECL_RE.match(s1) or DECL_RE.match(s1)) and (BARE_DECL_RE.match(s2) or DECL_RE.match(s2)):
				if not any(kw in s1 for kw in ("return", "goto")) and not any(kw in s2 for kw in ("return", "goto")):
					swapped = list(stmts)
					swapped[i], swapped[i + 1] = swapped[i + 1], swapped[i]
					cand = body[:bStart] + "".join(swapped) + body[bEnd:]
					if cand != body:
						results.append(("reorder_decl", cand))
	return results


def mutateCommuteBinops(body):
	"""3. Swap operands of +, *, ==, !=, &, |, ^ inside assignments, returns, and if-conditions."""
	results = []
	for pattern in (
		re.compile(r"(=|\breturn\b)\s*([^;{}\n]+);"),
		re.compile(r"(\bif\s*\(|\bwhile\s*\()([^\n;{}]+)(\))"),
	):
		for m in pattern.finditer(body):
			expr = m.group(2)
			for op in ("==", "!=", "+", "*", "&", "|", "^"):
				parts = splitTopLevel(expr, op)
				if len(parts) >= 2 and all(parts):
					for k in range(len(parts) - 1):
						swapped = list(parts)
						swapped[k], swapped[k + 1] = swapped[k + 1], swapped[k]
						newExpr = f" {op} ".join(swapped)
						if newExpr == expr.strip():
							continue
						cand = body[:m.start(2)] + newExpr + body[m.end(2):]
						results.append((f"commute_{op}", cand))
	return results


def mutateComparisons(body):
	"""4. Flip < <-> >, <= <-> >= and toggle !(a op b)."""
	results = []
	# Flip binary comparisons inside (...)
	compRe = re.compile(r"\b([A-Za-z0-9_.\->\[\]]+)\s*(<=|>=|<|>)\s*([A-Za-z0-9_.\->\[\]]+)\b")
	flip = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
	negFlip = {"<": ">=", "<=": ">", ">": "<=", ">=": "<"}
	for m in compRe.finditer(body):
		lhs, op, rhs = m.groups()
		# Avoid C++ template angle brackets like Array<int> or stream <<
		if lhs in ("template", "static_cast", "reinterpret_cast", "const_cast", "dynamic_cast"):
			continue
		if m.start() > 0 and body[m.start() - 1] in ("<", ">"):
			continue
		if m.end() < len(body) and body[m.end()] in ("<", ">"):
			continue
		repl = f"{rhs} {flip[op]} {lhs}"
		results.append(("flip_cmp", body[:m.start()] + repl + body[m.end():]))
	# Toggle !(a < b) <-> a >= b
	negRe = re.compile(r"!\s*\(\s*([^()]+?)\s*(<=|>=|<|>)\s*([^()]+?)\s*\)")
	for m in negRe.finditer(body):
		lhs, op, rhs = m.groups()
		repl = f"{lhs.strip()} {negFlip[op]} {rhs.strip()}"
		results.append(("deneg_cmp", body[:m.start()] + repl + body[m.end():]))
	ifCompRe = re.compile(r"(\bif\s*\(\s*)([A-Za-z0-9_.\->\[\]]+)\s*(<=|>=|<|>)\s*([A-Za-z0-9_.\->\[\]]+)(\s*\))")
	for m in ifCompRe.finditer(body):
		p1, lhs, op, rhs, p2 = m.groups()
		repl = f"{p1}!({lhs} {negFlip[op]} {rhs}){p2}"
		results.append(("neg_cmp", body[:m.start()] + repl + body[m.end():]))
	return results


def mutateIfElse(body):
	"""5. Toggle if (c) { A } else { B } <-> if (!c) { B } else { A }, and if/return forms."""
	results = []
	for m in re.finditer(r"\bif\s*\(", body):
		condOpen = m.end() - 1
		condClose = findMatching(body, condOpen, "(", ")")
		if condClose == -1:
			continue
		cond = body[condOpen + 1:condClose].strip()
		negCond = cond[2:-1].strip() if (cond.startswith("!(") and findMatching(cond, 1, "(", ")") == len(cond) - 1) else (
			cond[1:].strip() if (cond.startswith("!") and re.match(r"^[A-Za-z_][A-Za-z0-9_.\->]*$", cond[1:].strip())) else f"!({cond})"
		)
		j = condClose + 1
		while j < len(body) and body[j] in " \t\r\n":
			j += 1
		if j >= len(body) or body[j] != "{":
			continue
		thenClose = findMatching(body, j, "{", "}")
		if thenClose == -1:
			continue
		thenBody = body[j + 1:thenClose]
		k = thenClose + 1
		while k < len(body) and body[k] in " \t\r\n":
			k += 1
		if body.startswith("else", k) and (k + 4 >= len(body) or not (body[k + 4].isalnum() or body[k + 4] == "_")):
			eStart = k + 4
			while eStart < len(body) and body[eStart] in " \t\r\n":
				eStart += 1
			if eStart < len(body) and body[eStart] == "{":
				elseClose = findMatching(body, eStart, "{", "}")
				if elseClose != -1:
					elseBody = body[eStart + 1:elseClose]
					swapped = f"if ({negCond})\n\t{{{elseBody}}}\n\telse\n\t{{{thenBody}}}"
					results.append(("flip_ifelse", body[:m.start()] + swapped + body[elseClose + 1:]))
					# If then-branch ends with return, also try dropping `else`
					if re.search(r"\breturn\b[^;]*;\s*$", thenBody):
						flat = f"if ({cond})\n\t{{{thenBody}}}\n\t{elseBody.strip()}"
						results.append(("drop_else", body[:m.start()] + flat + body[elseClose + 1:]))
		else:
			# Check `if (c) { return A; } return B;`
			rm = re.match(r"^\s*return\s+([^;]+);\s*$", thenBody)
			bm = re.match(r"^\s*return\s+([^;]+);\s*", body[thenClose + 1:])
			if rm and bm:
				a, b = rm.group(1).strip(), bm.group(1).strip()
				results.append(("add_else_ret", body[:m.start()] + f"if ({cond})\n\t{{ return {a}; }}\n\telse\n\t{{ return {b}; }}" + body[thenClose + 1 + bm.end():]))
				results.append(("flip_ret", body[:m.start()] + f"if ({negCond})\n\t{{ return {b}; }}\n\treturn {a};" + body[thenClose + 1 + bm.end():]))
	return results


def mutateBoolForms(body):
	"""6. Toggle x != 0 <-> x, x == 0 <-> !x, x == false <-> !x, 0 == x <-> x == 0."""
	results = []
	pairs = [
		(re.compile(r"([A-Za-z_][A-Za-z0-9_.\->]*)\s*!=\s*0\b"), r"\1", "neq0_to_bool"),
		(re.compile(r"([A-Za-z_][A-Za-z0-9_.\->]*)\s*==\s*0\b"), r"!\1", "eq0_to_not"),
		(re.compile(r"([A-Za-z_][A-Za-z0-9_.\->]*)\s*==\s*false\b"), r"!\1", "eqfalse_to_not"),
		(re.compile(r"([A-Za-z_][A-Za-z0-9_.\->]*)\s*!=\s*false\b"), r"\1", "neqfalse_to_bool"),
		(re.compile(r"!\s*([A-Za-z_][A-Za-z0-9_.\->]*)"), r"\1 == 0", "not_to_eq0"),
		(re.compile(r"\b0\s*==\s*([A-Za-z_][A-Za-z0-9_.\->]*)"), r"\1 == 0", "flip_0eq"),
		(re.compile(r"\b0\s*!=\s*([A-Za-z_][A-Za-z0-9_.\->]*)"), r"\1 != 0", "flip_0neq"),
		(re.compile(r"\b(if|while)\s*\(\s*([A-Za-z_][A-Za-z0-9_.\->]*)\s*\)"), r"\1 (\2 != 0)", "bool_to_neq0"),
	]
	for pat, repl, tag in pairs:
		for m in pat.finditer(body):
			if tag == "not_to_eq0" and m.start() > 0 and body[m.start() - 1] == "!":
				continue
			results.append((tag, body[:m.start()] + m.expand(repl) + body[m.end():]))
	return results


def mutateCompoundAssign(body):
	"""7. Toggle x op= y <-> x = x op y and ++x / x++ / x += 1 / x = x + 1."""
	results = []
	for op in ("+", "-", "*", "|", "&"):
		pat = re.compile(rf"([A-Za-z_][A-Za-z0-9_.\->\[\]]*)\s*\{op}=\s*([^;\n]+);")
		for m in pat.finditer(body):
			lhs, rhs = m.group(1), m.group(2).strip()
			results.append((f"expand_{op}=", body[:m.start()] + f"{lhs} = {lhs} {op} ({rhs});" + body[m.end():]))
		pat2 = re.compile(rf"([A-Za-z_][A-Za-z0-9_.\->\[\]]*)\s*=\s*\1\s*\{op}\s*([^;\n]+);")
		for m in pat2.finditer(body):
			lhs, rhs = m.group(1), m.group(2).strip()
			results.append((f"fold_{op}=", body[:m.start()] + f"{lhs} {op}= {rhs};" + body[m.end():]))
	for m in re.finditer(r"\+\+([A-Za-z_][A-Za-z0-9_.\->\[\]]*)", body):
		v = m.group(1)
		results.append(("pre_to_post_inc", body[:m.start()] + f"{v}++" + body[m.end():]))
	for m in re.finditer(r"([A-Za-z_][A-Za-z0-9_.\->\[\]]*)\+\+", body):
		v = m.group(1)
		results.append(("post_to_pre_inc", body[:m.start()] + f"++{v}" + body[m.end():]))
	for m in re.finditer(r"([A-Za-z_][A-Za-z0-9_.\->\[\]]*)\s*\+=\s*1\s*;", body):
		v = m.group(1)
		results.append(("pluseq1_to_inc", body[:m.start()] + f"++{v};" + body[m.end():]))
	for m in re.finditer(r"--([A-Za-z_][A-Za-z0-9_.\->\[\]]*)", body):
		v = m.group(1)
		results.append(("pre_to_post_dec", body[:m.start()] + f"{v}--" + body[m.end():]))
	for m in re.finditer(r"([A-Za-z_][A-Za-z0-9_.\->\[\]]*)--", body):
		v = m.group(1)
		results.append(("post_to_pre_dec", body[:m.start()] + f"--{v}" + body[m.end():]))
	return results


def mutateLoops(body):
	"""8. Convert for <-> while and while <-> if+do-while."""
	results = []
	for m in re.finditer(r"\bfor\s*\(", body):
		openP = m.end() - 1
		closeP = findMatching(body, openP, "(", ")")
		if closeP == -1:
			continue
		header = body[openP + 1:closeP]
		parts = splitTopLevel(header, ";")
		if len(parts) != 3:
			continue
		init, cond, step = parts
		j = closeP + 1
		while j < len(body) and body[j] in " \t\r\n":
			j += 1
		if j >= len(body) or body[j] != "{":
			continue
		bClose = findMatching(body, j, "{", "}")
		if bClose == -1:
			continue
		inner = body[j + 1:bClose]
		if "continue" in inner:
			continue
		w = f"{init};\n\twhile ({cond})\n\t{{{inner}\n\t\t{step};\n\t}}" if init else f"while ({cond})\n\t{{{inner}\n\t\t{step};\n\t}}"
		results.append(("for_to_while", body[:m.start()] + w + body[bClose + 1:]))
	for m in re.finditer(r"\bwhile\s*\(", body):
		openP = m.end() - 1
		closeP = findMatching(body, openP, "(", ")")
		if closeP == -1:
			continue
		cond = body[openP + 1:closeP].strip()
		j = closeP + 1
		while j < len(body) and body[j] in " \t\r\n":
			j += 1
		if j >= len(body) or body[j] != "{":
			continue
		bClose = findMatching(body, j, "{", "}")
		if bClose == -1:
			continue
		inner = body[j + 1:bClose]
		dow = f"if ({cond})\n\t{{\n\t\tdo\n\t\t{{{inner}}}\n\t\twhile ({cond});\n\t}}"
		results.append(("while_to_dowhile", body[:m.start()] + dow + body[bClose + 1:]))
	return results


def mutateTernary(body):
	"""9. Toggle return c ? a : b; <-> if/return and x = c ? a : b; <-> if/else."""
	results = []
	for m in re.finditer(r"\breturn\s+([^;?:]+?)\s*\?\s*([^;:]+?)\s*:\s*([^;]+?)\s*;", body):
		c, a, b = m.group(1).strip(), m.group(2).strip(), m.group(3).strip()
		results.append(("tern_ret_to_if", body[:m.start()] + f"if ({c}) return {a}; return {b};" + body[m.end():]))
		results.append(("tern_ret_to_ifelse", body[:m.start()] + f"if ({c}) return {a}; else return {b};" + body[m.end():]))
	for m in re.finditer(r"([A-Za-z_][A-Za-z0-9_.\->\[\]]*)\s*=\s*([^;?:]+?)\s*\?\s*([^;:]+?)\s*:\s*([^;]+?)\s*;", body):
		lhs, c, a, b = m.group(1), m.group(2).strip(), m.group(3).strip(), m.group(4).strip()
		results.append(("tern_assign_to_if", body[:m.start()] + f"if ({c}) {lhs} = {a}; else {lhs} = {b};" + body[m.end():]))
	for m in re.finditer(r"\bif\s*\(([^()]+)\)\s*return\s+([^;]+);\s*(?:else\s+)?return\s+([^;]+);", body):
		c, a, b = m.group(1).strip(), m.group(2).strip(), m.group(3).strip()
		results.append(("if_ret_to_tern", body[:m.start()] + f"return ({c}) ? ({a}) : ({b});" + body[m.end():]))
	return results


def mutateSplitAnd(body):
	"""10. Toggle if (A && B) { body } <-> if (A) { if (B) { body } }."""
	results = []
	for m in re.finditer(r"\bif\s*\(", body):
		openP = m.end() - 1
		closeP = findMatching(body, openP, "(", ")")
		if closeP == -1:
			continue
		cond = body[openP + 1:closeP]
		parts = splitTopLevel(cond, "&&")
		if len(parts) == 2:
			j = closeP + 1
			while j < len(body) and body[j] in " \t\r\n":
				j += 1
			if j < len(body) and body[j] == "{":
				bClose = findMatching(body, j, "{", "}")
				if bClose != -1:
					k = bClose + 1
					while k < len(body) and body[k] in " \t\r\n":
						k += 1
					if not body.startswith("else", k):
						inner = body[j + 1:bClose]
						nested = f"if ({parts[0]})\n\t{{\n\t\tif ({parts[1]})\n\t\t{{{inner}}}\n\t}}"
						results.append(("split_and", body[:m.start()] + nested + body[bClose + 1:]))
	return results


def mutateIntTypes(body):
	"""11. Toggle local int <-> unsigned int, short <-> unsigned short, char <-> unsigned char, size_t <-> unsigned int."""
	results = []
	swaps = [
		(re.compile(r"\bunsigned\s+int\b"), "int", "uint_to_int"),
		(re.compile(r"(?<!unsigned\s)(?<!signed\s)\bint\b"), "unsigned int", "int_to_uint"),
		(re.compile(r"\bunsigned\s+short\b"), "short", "ushort_to_short"),
		(re.compile(r"(?<!unsigned\s)(?<!signed\s)\bshort\b"), "unsigned short", "short_to_ushort"),
		(re.compile(r"\bunsigned\s+char\b"), "char", "uchar_to_char"),
		(re.compile(r"(?<!unsigned\s)(?<!signed\s)\bchar\b"), "unsigned char", "char_to_uchar"),
		(re.compile(r"\bsize_t\b"), "unsigned int", "sizet_to_uint"),
	]
	for pat, repl, tag in swaps:
		for m in pat.finditer(body):
			results.append((tag, body[:m.start()] + repl + body[m.end():]))
	return results


def mutateFloatAndReturn(body):
	"""12. Float micro-transforms (-x <-> 0.0f - x, /2 <-> *0.5) and redundant return-local elimination."""
	results = []
	for m in re.finditer(r"/\s*2\.0f\b", body):
		results.append(("div2_to_mul05", body[:m.start()] + "* 0.5f" + body[m.end():]))
	for m in re.finditer(r"/\s*4\.0f\b", body):
		results.append(("div4_to_mul025", body[:m.start()] + "* 0.25f" + body[m.end():]))
	for m in re.finditer(r"\*\s*0\.5f\b", body):
		results.append(("mul05_to_div2", body[:m.start()] + "/ 2.0f" + body[m.end():]))
	for m in re.finditer(r"0\.0f\s*-\s*([A-Za-z_][A-Za-z0-9_.\->\[\]]*)", body):
		results.append(("sub0_to_neg", body[:m.start()] + f"-{m.group(1)}" + body[m.end():]))
	# Redundant local right before return: `Type r = expr; return r;` -> `return expr;`
	retLocalRe = re.compile(
		r"([ \t]*)([A-Za-z_][A-Za-z0-9_:*&<> ]*?)\s+([A-Za-z_][A-Za-z0-9_]*)\s*=\s*([^;]+);\s*\n\s*return\s+\3\s*;"
	)
	for m in retLocalRe.finditer(body):
		indent, _, _, expr = m.groups()
		results.append(("inline_ret_local", body[:m.start()] + f"{indent}return {expr.strip()};" + body[m.end():]))
	return results


def mutateIndexing(body):
	"""13. Toggle arr[idx] <-> *(arr + idx) <-> *(idx + arr) <-> idx[arr] for simple expressions."""
	results = []
	idxRe = re.compile(r"\b([A-Za-z_][A-Za-z0-9_.\->]*)\s*\[\s*([A-Za-z_][A-Za-z0-9_.\->]*)\s*\]")
	for m in idxRe.finditer(body):
		arr, idx = m.group(1), m.group(2)
		if arr in ("return", "sizeof", "delete", "new"):
			continue
		for tag, repl in (
			("idx_to_deref", f"*({arr} + {idx})"),
			("idx_to_deref_rev", f"*({idx} + {arr})"),
			("idx_swap", f"{idx}[{arr}]"),
		):
			results.append((tag, body[:m.start()] + repl + body[m.end():]))
	derefRe = re.compile(r"\*\s*\(\s*([A-Za-z_][A-Za-z0-9_.\->]*)\s*\+\s*([A-Za-z_][A-Za-z0-9_.\->]*)\s*\)")
	for m in derefRe.finditer(body):
		a, b = m.group(1), m.group(2)
		results.append(("deref_to_idx", body[:m.start()] + f"{a}[{b}]" + body[m.end():]))
		results.append(("deref_rev", body[:m.start()] + f"*({b} + {a})" + body[m.end():]))
	return results


def mutateLocalInline(body):
	"""14. Inline a single-use local `Type v = expr;` into its sole use, and toggle `const ` on local decls."""
	results = []
	for m in re.finditer(r"([ \t]*)([A-Za-z_][A-Za-z0-9_:*&<> ]+?)\s+([A-Za-z_][A-Za-z0-9_]*)\s*=\s*([^;{}\n]+);\s*\n", body):
		indent, typePart, var, expr = m.groups()
		tClean = typePart.strip()
		if tClean in ("return", "else", "case", "goto") or "static" in tClean or tClean.endswith("&"):
			continue
		rest = body[m.end():]
		uses = list(re.finditer(r"\b" + re.escape(var) + r"\b", rest))
		# Safe single-use inline only when var appears once in rest and isn't reassigned / address-taken
		if len(uses) == 1:
			u = uses[0]
			before = rest[max(0, u.start() - 2):u.start()]
			after = rest[u.end():u.end() + 2]
			if not before.endswith(("&", ".", ">")) and not after.lstrip().startswith(("=", "+", "-")):
				inlined = rest[:u.start()] + f"({expr.strip()})" + rest[u.end():]
				results.append(("inline_local", body[:m.start()] + inlined))
		if tClean.startswith("const "):
			results.append(("drop_const", body[:m.start(2)] + tClean[6:] + body[m.end(2):]))
		else:
			results.append(("add_const", body[:m.start(2)] + f"const {tClean}" + body[m.end(2):]))
	return results


ALL_MUTATORS = [
	mutateSwapStatements,
	mutateDecls,
	mutateCommuteBinops,
	mutateComparisons,
	mutateIfElse,
	mutateBoolForms,
	mutateCompoundAssign,
	mutateLoops,
	mutateTernary,
	mutateSplitAnd,
	mutateIntTypes,
	mutateFloatAndReturn,
	mutateIndexing,
	mutateLocalInline,
]


def generateMutations(body, rng, maxCandidates=120):
	"""Return deduplicated [(desc, newBody)] from all 12 mutators, shuffled for diversity."""
	seen = {body}
	out = []
	for mutator in ALL_MUTATORS:
		try:
			for desc, cand in mutator(body):
				if cand not in seen:
					seen.add(cand)
					out.append((desc, cand))
		except Exception:
			continue
	rng.shuffle(out)
	return out[:maxCandidates]


# --- Compiler & in-process scorer ------------------------------------------------------------------------------------

class Context:
	def __init__(self, version="PROTOPC_2025"):
		self.version = version
		self.env, self.binDir = cl8.environment()
		self.clExe = str(self.binDir / "cl.exe")
		self.pe = pefile.PE(str(ROOT / "orig" / version / "prototypeenginef.dll"), fast_load=True)
		self.image = self.pe.get_memory_mapped_image()
		self.base = self.pe.OPTIONAL_HEADER.ImageBase
		self.known = objcmp.loadSymbols(version)
		self.names = unitcheck.namesByAddress(version)
		self.sizes = {}
		for line in (ROOT / "config" / version / "functions.tsv").read_text(encoding="utf-8").splitlines()[1:]:
			parts = line.split("\t")
			self.sizes[int(parts[0], 16)] = int(parts[1])

	def scoreObject(self, objPath, address):
		"""Return (fitness, isExactMatch, bytePct, codeLen, origSize)."""
		try:
			coff = objcmp.Coff(objPath)
		except Exception:
			return -1.0, False, 0.0, 0, self.sizes.get(address, 0)
		defined = {n for n, v, s, st in coff.symbols if s > 0}
		candNames = [n for n in self.names.get(address, []) if n in defined]
		if not candNames:
			return -1.0, False, 0.0, 0, self.sizes.get(address, 0)
		name = candNames[0]
		try:
			code, mask = coff.function(name)
		except KeyError:
			return -1.0, False, 0.0, 0, self.sizes.get(address, 0)
		origSize = self.sizes.get(address, len(code))
		original = self.image[address - self.base:address - self.base + len(code)]
		same = sum(1 for k in range(len(code)) if mask[k] or code[k] == original[k])
		bytePct = 100.0 * same / len(code) if code else 0.0
		if same == len(code) and len(code) == origSize:
			if not objcmp.checkConstants(coff, name, original, self.image, self.base, self.known) \
					and not objcmp.checkTargets(coff, name, original, address, self.image, self.base, self.known):
				return 100.0, True, 100.0, len(code), origSize
		# Smooth composite fitness so hill-climbing handles register shifts
		md = _getDisassembler()
		ourInsns = [i.mnemonic for i in md.disasm(bytes(code), address)]
		origInsns = [i.mnemonic for i in md.disasm(bytes(self.image[address - self.base:address - self.base + origSize]), address)]
		mnemRatio = difflib.SequenceMatcher(None, origInsns, ourInsns).ratio()
		lenDenom = max(len(origInsns), len(ourInsns), 1)
		insnRatio = 1.0 - abs(len(origInsns) - len(ourInsns)) / lenDenom
		sizeRatio = min(len(code), origSize) / max(len(code), origSize, 1)
		fitness = min(99.95, 0.50 * bytePct + 30.0 * mnemRatio + 15.0 * insnRatio + 5.0 * sizeRatio)
		return fitness, False, bytePct, len(code), origSize

	def compileAndScore(self, sourceText, cflags, address, tempDir, slotId):
		cpp = tempDir / f"ap_{slotId}.cpp"
		obj = tempDir / f"ap_{slotId}.obj"
		try:
			cpp.write_text(sourceText, encoding="utf-8", newline="\n")
			proc = subprocess.run(
				[self.clExe, "/nologo"] + cflags + [f"/Fo{obj}", str(cpp)],
				env=self.env, capture_output=True, text=True,
			)
			if proc.returncode != 0 or not obj.exists():
				return -1.0, False, 0.0, 0, self.sizes.get(address, 0)
			return self.scoreObject(obj, address)
		finally:
			for p in (cpp, obj):
				try:
					p.unlink(missing_ok=True)
				except OSError:
					pass


def searchFunction(ctx, sourcePath, address, budget=80, workers=8, seed=1, beamWidth=4):
	"""Beam + hill-climbing search for a 100.0% exact match. Returns result dict."""
	t0 = time.time()
	text = sourcePath.read_text(encoding="utf-8", errors="replace")
	info = extractFunction(text, address)
	if info is None:
		return {"status": "no_body", "address": address, "source": str(sourcePath), "evals": 0, "elapsed": 0.0}
	cflags = build.cflagsFor(sourcePath)
	prefix = text[:info["bodyOpen"]]
	initBody = text[info["bodyOpen"]:info["bodyClose"] + 1]
	suffix = text[info["bodyClose"] + 1:]
	rng = random.Random(seed)
	cache = {}
	evals = 0
	counter = 0

	def render(body):
		return prefix + body + suffix

	with tempfile.TemporaryDirectory(dir=sourcePath.parent) as td:
		tempDir = pathlib.Path(td)
		fit0, ok0, pct0, sz0, origSz = ctx.compileAndScore(render(initBody), cflags, address, tempDir, 0)
		evals += 1
		cache[hashlib.sha1(initBody.encode("utf-8")).hexdigest()] = (fit0, ok0, pct0)
		if ok0:
			return {
				"status": "already_100",
				"address": address,
				"source": str(sourcePath),
				"startPct": pct0,
				"bestPct": 100.0,
				"bestBody": initBody,
				"path": [],
				"info": info,
				"text": text,
				"evals": evals,
				"elapsed": time.time() - t0,
				"size": origSz,
			}
		if fit0 < 0:
			return {"status": "compile_fail", "address": address, "source": str(sourcePath), "evals": evals, "elapsed": time.time() - t0}

		best = (fit0, pct0, initBody, [])
		beam = [(fit0, pct0, initBody, [])]
		batchSize = max(workers * 2, 8)

		with ThreadPoolExecutor(max_workers=workers) as pool:
			while evals < budget:
				queue = []
				for _, _, bBody, bPath in beam:
					for desc, candBody in generateMutations(bBody, rng, maxCandidates=60):
						h = hashlib.sha1(candBody.encode("utf-8")).hexdigest()
						if h in cache:
							continue
						cache[h] = None
						queue.append((desc, candBody, bPath + [desc]))
				if not queue:
					break
				rng.shuffle(queue)
				queue = queue[:min(len(queue), budget - evals, batchSize * 2)]
				futures = []
				for desc, candBody, path in queue:
					counter += 1
					futures.append((desc, candBody, path, pool.submit(ctx.compileAndScore, render(candBody), cflags, address, tempDir, counter)))
				evals += len(futures)
				scored = []
				for desc, candBody, path, fut in futures:
					fit, ok, pct, _, _ = fut.result()
					h = hashlib.sha1(candBody.encode("utf-8")).hexdigest()
					cache[h] = (fit, ok, pct)
					if ok:
						return {
							"status": "matched",
							"address": address,
							"source": str(sourcePath),
							"startPct": pct0,
							"bestPct": 100.0,
							"bestBody": candBody,
							"path": path,
							"info": info,
							"text": text,
							"evals": evals,
							"elapsed": time.time() - t0,
							"size": origSz,
						}
					if fit > 0:
						scored.append((fit, pct, candBody, path))
				if not scored:
					break
				poolCandidates = beam + scored
				poolCandidates.sort(key=lambda item: (-item[0], -item[1], len(item[3])))
				dedup = []
				seenBody = set()
				for item in poolCandidates:
					if item[2] not in seenBody:
						seenBody.add(item[2])
						dedup.append(item)
					if len(dedup) >= beamWidth:
						break
				if dedup[0][0] > best[0]:
					best = dedup[0]
				beam = dedup

	return {
		"status": "improved" if best[1] > pct0 else "stuck",
		"address": address,
		"source": str(sourcePath),
		"startPct": pct0,
		"bestPct": best[1],
		"bestBody": best[2],
		"path": best[3],
		"info": info,
		"text": text,
		"evals": evals,
		"elapsed": time.time() - t0,
		"size": origSz,
	}


def applyPromotion(result):
	"""Replace the function body and remove its `// EQUIVALENT` comment block."""
	text = result["text"]
	info = result["info"]
	updated = text[:info["bodyOpen"]] + result["bestBody"] + text[info["bodyClose"] + 1:]
	updated = stripEquivalentComments(updated, info["equivRange"])
	pathlib.Path(result["source"]).write_text(updated, encoding="utf-8", newline="\n")


def promoteAlready100(sourcePath, address):
	"""Re-read sourcePath and remove the `// EQUIVALENT` block for `address` (safe for multiple edits per file)."""
	text = sourcePath.read_text(encoding="utf-8", errors="replace")
	info = extractFunction(text, address)
	if info is None or info["equivRange"] is None:
		return False
	updated = stripEquivalentComments(text, info["equivRange"])
	sourcePath.write_text(updated, encoding="utf-8", newline="\n")
	return True


def sweepEquivalent(ctx, args):
	t0 = time.time()
	objRoot = ROOT / "build" / args.version / "obj"
	already100 = []
	candidates = []
	for src in sorted((ROOT / "src").rglob("*.cpp")):
		ann = [(a, st) for a, st in unitcheck.annotations(src) if st == "equivalent"]
		if not ann:
			continue
		objPath = objRoot / src.relative_to(ROOT / "src").with_suffix(".obj")
		if not objPath.exists():
			continue
		for a, _ in ann:
			fit, ok, pct, codeLen, origSz = ctx.scoreObject(objPath, a)
			if fit < 0:
				continue
			if ok:
				already100.append((src, a, origSz))
			elif args.min_pct <= pct <= args.max_pct and origSz <= args.max_size:
				candidates.append((pct, origSz, src, a))

	print(f"Pre-scan in {time.time() - t0:.2f}s: {len(already100)} EQUIVALENT already 100.0% exact, {len(candidates)} candidates ({args.min_pct:.0f}%..{args.max_pct:.0f}%, <={args.max_size}B)")
	promotedExisting = 0
	for src, a, sz in already100:
		rel = src.relative_to(ROOT).as_posix()
		if args.apply and promoteAlready100(src, a):
			promotedExisting += 1
			print(f"  [PROMOTED 100%] 0x{a:08X} ({sz:3d}B) {rel}")
		elif promotedExisting < 20 or not args.apply:
			if len(already100) <= 20 or already100.index((src, a, sz)) < 20:
				print(f"  [ALREADY 100%]  0x{a:08X} ({sz:3d}B) {rel}")
	if not args.apply and len(already100) > 20:
		print(f"  ... and {len(already100) - 20} more already-100% EQUIVALENT functions")

	candidates.sort(key=lambda item: (-item[0], item[1]))
	selected = candidates[:args.limit_funcs] if args.limit_funcs > 0 else candidates
	print(f"Searching {len(selected)} functions (budget={args.budget}, workers={args.workers})...")

	matched = []
	improved = []
	stuck = 0
	for idx, (pct, sz, src, a) in enumerate(selected, 1):
		res = searchFunction(ctx, src, a, budget=args.budget, workers=args.workers, seed=args.seed)
		rel = src.relative_to(ROOT).as_posix()
		if res["status"] in ("matched", "already_100"):
			matched.append(res)
			print(f"  [{idx}/{len(selected)}] MATCHED 0x{a:08X} ({sz:3d}B) {pct:5.1f}% -> 100.0% in {res['evals']} evals ({res['elapsed']:.1f}s) path={res['path']}  {rel}", flush=True)
			if args.apply:
				applyPromotion(res)
		elif res["status"] == "improved":
			improved.append(res)
			print(f"  [{idx}/{len(selected)}] improved 0x{a:08X} ({sz:3d}B) {pct:5.1f}% -> {res['bestPct']:5.1f}% in {res['evals']} evals ({res['elapsed']:.1f}s)  {rel}", flush=True)
		else:
			stuck += 1
			print(f"  [{idx}/{len(selected)}] stuck    0x{a:08X} ({sz:3d}B) {pct:5.1f}% in {res['evals']} evals ({res['elapsed']:.1f}s)  {rel}", flush=True)

	print(f"\nSummary ({time.time() - t0:.1f}s total): already_100={len(already100)} (promoted={promotedExisting}), search_matched={len(matched)}, improved={len(improved)}, stuck={stuck}")
	if not args.apply and (matched or already100):
		print("Dry-run only. Re-run with --apply to promote matched functions.")


def main():
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("source", nargs="?")
	parser.add_argument("address", nargs="?")
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--budget", type=int, default=80)
	parser.add_argument("--workers", type=int, default=8)
	parser.add_argument("--seed", type=int, default=1)
	parser.add_argument("--out")
	parser.add_argument("--apply", action="store_true")
	parser.add_argument("--sweep-equivalent", action="store_true")
	parser.add_argument("--min-pct", type=float, default=85.0)
	parser.add_argument("--max-pct", type=float, default=99.99)
	parser.add_argument("--max-size", type=int, default=120)
	parser.add_argument("--limit-funcs", type=int, default=30)
	args = parser.parse_args()

	ctx = Context(args.version)
	if args.sweep_equivalent:
		sweepEquivalent(ctx, args)
		return
	if not args.source or not args.address:
		parser.error("provide SOURCE.cpp ADDRESS or --sweep-equivalent")
	sourcePath = pathlib.Path(args.source).resolve()
	address = int(args.address, 16)
	res = searchFunction(ctx, sourcePath, address, budget=args.budget, workers=args.workers, seed=args.seed)
	print(f"{res['status']}: 0x{address:08X} {res.get('startPct', 0):.1f}% -> {res.get('bestPct', 0):.1f}% in {res['evals']} evals ({res['elapsed']:.1f}s)")
	if res.get("path"):
		print(f"path: {' -> '.join(res['path'])}")
	if res["status"] in ("matched", "already_100") and args.apply:
		applyPromotion(res)
		print(f"Applied to {sourcePath}")
	elif args.out and "bestBody" in res:
		text = res["text"]
		info = res["info"]
		outText = text[:info["bodyOpen"]] + res["bestBody"] + text[info["bodyClose"] + 1:]
		if res["status"] in ("matched", "already_100"):
			outText = stripEquivalentComments(outText, info["equivRange"])
		pathlib.Path(args.out).write_text(outText, encoding="utf-8", newline="\n")
		print(f"Wrote {args.out}")


if __name__ == "__main__":
	main()
