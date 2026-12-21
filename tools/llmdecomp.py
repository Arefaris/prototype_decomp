"""Pipelined cloud/local LLM decompiler combining simindex RAG, Best-of-N, evolutionary diff-repair, and autopermute v2.

	python tools/llmdecomp.py SOURCE.cpp 0xADDRESS [--provider opencode] [--model opencode-go/muse-ember-1.1]
	                          [--best-of-n 2] [--rounds 2] [--parallel-llm 2] [--workers 8] [--permute-budget 40] [--apply]
	python tools/llmdecomp.py --sweep-equivalent [--provider opencode] [--min-pct 50] [--max-pct 98]
	                          [--max-size 200] [--limit-funcs 10] [--best-of-n 2] [--rounds 2] [--apply]
	python tools/llmdecomp.py --sweep-twins [--min-sim 0.88] [--limit-funcs 20]

How it works:
  1. Disassembles the target function with resolved symbol names (following incremental thunks) and inline
     float/double/string constant notes.
  2. Retrieves top-K structurally closest 100%-matched functions from this same engine via tools/simindex.py (RAG).
  3. Dispatches N diverse candidates concurrently to OpenCode (`opencode-go/muse-ember-1.1` by default),
     DeepSeek API, OpenAI-compatible API, or optional local Ollama while CPU cores compile, score via objcmp,
     and run autopermute v2 bursts on promising candidates.
  4. Performs evolutionary diff-repair rounds feeding (best compilable C++ + unified objcmp diff + diagnostic hints
     + any compiler error) back to the model to climb 30% -> 60% -> 85% -> 100%.
  5. Saves safe partial progress (>= save-draft-min, default 50%) under local/scratch/llmdecomp_drafts/ and updates
     local/scratch/llmdecomp_scoreboard.json.

Only a strict 100.0% match verified on the FULL .cpp translation unit is promoted when --apply is passed.
When --apply-drafts is passed for new unmapped drafts, code is strictly wrapped in `#ifdef NONMATCHING` with
`// DRAFT: ENGINE 0x...` (never `// FUNCTION: ENGINE`).
API keys are read strictly from environment variables (e.g. DEEPSEEK_API_KEY) and never logged.
"""

import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
import json
import os
import pathlib
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import threading
import time
import urllib.error
import urllib.request

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import autopermute  # noqa: E402
import build  # noqa: E402
import objcmp  # noqa: E402
import simindex  # noqa: E402
import unitcheck  # noqa: E402

SCRATCH_DIR = ROOT / "local" / "scratch"
DRAFTS_DIR = SCRATCH_DIR / "llmdecomp_drafts"
SCOREBOARD_PATH = SCRATCH_DIR / "llmdecomp_scoreboard.json"
LIVE_LOG_PATH = SCRATCH_DIR / "llmdecomp_live.log"
OPENCODE_CWD = SCRATCH_DIR / "opencode_cwd"

_LIVE_LOCK = threading.Lock()
_LIVE_FH = None

PROVIDER_DEFAULTS = {
	"opencode": {
		"url": "",
		"model": "opencode-go/muse-ember-1.1",
		"apiKeyEnv": "",
		"wire": "opencode",
	},
	"deepseek": {
		"url": "https://api.deepseek.com/v1/chat/completions",
		"model": "deepseek-chat",
		"apiKeyEnv": "DEEPSEEK_API_KEY",
		"wire": "openai",
	},
	"openai": {
		"url": "https://api.openai.com/v1/chat/completions",
		"model": "gpt-4o-mini",
		"apiKeyEnv": "OPENAI_API_KEY",
		"wire": "openai",
	},
	"ollama": {
		"url": "http://127.0.0.1:11434/api/chat",
		"model": "proto-qwen14",
		"apiKeyEnv": "",
		"wire": "ollama",
	},
}

ANGLE_HINTS = [
	"Focus on minimal, idiomatic MSVC 8.0 code matching exact local variable lifetimes and register reuse.",
	"Try alternative control flow (if/else polarity, early return vs ternary, loop form) to match branch layout.",
	"Pay special attention to signed/unsigned types, casts, pointer vs index arithmetic, and operand order.",
	"Try inlining single-use temporaries or introducing explicit locals to shift stack frame and scheduling.",
]

_THINK_RE = re.compile(r"<think>.*?</think>", re.DOTALL | re.IGNORECASE)
_FENCE_RE = re.compile(r"```(?:cpp|c\+\+|c)?\s*\n(.*?)```", re.DOTALL | re.IGNORECASE)
_HEX_RE = re.compile(r"0x([0-9a-f]{8})")
_THREAD_LOCAL = threading.local()

SYSTEM_PROMPT = (
	"You are an expert Visual Studio 2005 SP1 (MSVC 8.0) x86-32 decompilation engineer reconstructing "
	"Prototype (2009) prototypeenginef.dll compiled with /O2 /Ob1 /arch:SSE /fp:fast /GS- /GR /MD /Gy.\n"
	"Rules:\n"
	"- Output ONLY valid VS 2005 C++ (NO auto, NO nullptr, NO range-for, NO lambdas, NO constexpr, NO C++11).\n"
	"- Output ONLY the function body enclosed in `{ ... }` inside a single ```cpp code block.\n"
	"- Do NOT emit includes, class definitions, comments, or the function signature.\n"
	"- Match exact integer signedness, float vs double literals (0.0f vs 0.0), branch structure, and local ordering.\n"
)


def _getDisassembler():
	md = getattr(_THREAD_LOCAL, "md", None)
	if md is None:
		md = Cs(CS_ARCH_X86, CS_MODE_32)
		_THREAD_LOCAL.md = md
	return md


def findOpenCodeCmd():
	"""Resolve npm v2 native `opencode.exe` cleanly when available on PATH."""
	found = shutil.which("opencode")
	if found:
		native = pathlib.Path(found).parent / "node_modules" / "@opencode" / "cli" / "bin" / "opencode.exe"
		if native.exists():
			return [str(native)]
		if found.lower().endswith(".ps1"):
			return ["powershell", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", found]
		return [found]
	exe = shutil.which("opencode.exe")
	return [exe] if exe else None


def parseOpenCodeStream(lines):
	"""Parse JSONL output lines from `opencode run --format json`.

	Returns (text, errEvents, tokens).
	"""
	textChunks = []
	errEvents = []
	tokens = {"input": 0, "output": 0, "reasoning": 0, "cache_read": 0}
	for rawLine in lines:
		line = rawLine.strip()
		if not line:
			continue
		try:
			ev = json.loads(line)
		except json.JSONDecodeError:
			continue
		if not isinstance(ev, dict):
			continue
		evType = ev.get("type")
		part = ev.get("part") or {}
		pType = (part.get("type") if isinstance(part, dict) else None) or evType
		if evType == "error" or pType == "error":
			errObj = ev.get("error") or (part.get("error") if isinstance(part, dict) else None) or ev
			errEvents.append(json.dumps(errObj, ensure_ascii=False)[:300])
		elif evType == "text" or pType == "text":
			txt = (part.get("text") if isinstance(part, dict) else None) or ev.get("text") or ""
			if txt:
				textChunks.append(txt)
		elif evType == "step_finish" or pType == "step-finish":
			toks = (part.get("tokens") if isinstance(part, dict) else None) or {}
			tokens["input"] += int(toks.get("input") or 0)
			tokens["output"] += int(toks.get("output") or 0)
			tokens["reasoning"] += int(toks.get("reasoning") or 0)
			cache = toks.get("cache") or {}
			tokens["cache_read"] += int(cache.get("read") or 0)
	return "".join(textChunks), errEvents, tokens


def extractCppCandidate(replyText):
	"""Extract a clean `{ ... }` function body from an LLM response (strips <think>, markdown fences, signature)."""
	if not replyText:
		return None
	cleaned = _THINK_RE.sub("", replyText).strip()
	m = _FENCE_RE.search(cleaned)
	if m:
		code = m.group(1).strip()
	else:
		code = cleaned
	if not code:
		return None
	openIdx = code.find("{")
	if openIdx == -1:
		return None
	closeIdx = autopermute.findMatching(code, openIdx, "{", "}")
	if closeIdx == -1:
		return None
	body = code[openIdx:closeIdx + 1].strip()
	if len(body) < 2:
		return None
	return body


def formatSafeDraft(address, signature, body, pct, reason="llmdecomp partial draft"):
	"""Format a partial draft strictly inside #ifdef NONMATCHING with `// DRAFT: ENGINE` (never `// FUNCTION: ENGINE`)."""
	return (
		"#ifdef NONMATCHING\n"
		f"// DRAFT: ENGINE 0x{address:08X} ({pct:.1f}% - {reason})\n"
		f"{signature.strip()}\n"
		f"{body.strip()}\n"
		"#endif\n"
	)


def _describeOperand(image, base, knownByAddr, value):
	if 0x10000000 <= value < 0x10F00000:
		target = objcmp.followThunks(image, base, value)
		names = knownByAddr.get(target)
		if names:
			return names[0]
	off = value - base
	if not (0 <= off < len(image) - 8):
		return None
	raw = image[off:off + 48]
	text = raw.split(b"\0", 1)[0]
	if len(text) >= 4 and all(32 <= c < 127 for c in text):
		return repr(text.decode("latin-1"))
	fVal = struct.unpack_from("<f", raw)[0]
	dVal = struct.unpack_from("<d", raw)[0]
	uVal = struct.unpack_from("<I", raw)[0]
	return f"[{uVal:#010x} f={fVal:.6g} d={dVal:.6g}]"


def disassembleAnnotated(ctx, address, origSize):
	"""Return annotated x86-32 disassembly string with resolved symbol names and constant values."""
	knownByAddr = {}
	for n, a in ctx.known.items():
		knownByAddr.setdefault(a, []).append(n)
	off = address - ctx.base
	raw = bytes(ctx.image[off:off + origSize])
	md = _getDisassembler()
	lines = []
	for insn in md.disasm(raw, address):
		notes = []
		for m in _HEX_RE.finditer(insn.op_str):
			note = _describeOperand(ctx.image, ctx.base, knownByAddr, int(m.group(1), 16))
			if note:
				notes.append(note)
		cmt = f"  ; {', '.join(notes[:2])}" if notes else ""
		lines.append(f"  {insn.address:08x}  {insn.mnemonic:8s} {insn.op_str}{cmt}")
	return "\n".join(lines)


def findGhidraSnippet(address):
	"""Look up cached Ghidra pseudocode for address under local/ if present."""
	hexLower = f"{address:08x}"
	for baseDir in (ROOT / "local" / "ghidra", ROOT / "local" / "scratch" / "local_loop"):
		if not baseDir.exists():
			continue
		for pat in (f"*{hexLower}*.c", f"*0x{hexLower}*.c"):
			hits = list(baseDir.rglob(pat))
			if hits:
				try:
					return hits[0].read_text(encoding="utf-8", errors="replace")[:2500]
				except OSError:
					continue
	return ""


def buildInitialPrompt(disasm, signature, currentBody, startPct, diffText, hints, twins, ghidraText, fileContext):
	parts = [
		f"Target signature:\n```cpp\n{signature}\n```",
		f"Target x86-32 disassembly:\n```asm\n{disasm}\n```",
	]
	if ghidraText:
		parts.append(f"Ghidra pseudocode hint:\n```c\n{ghidraText}\n```")
	if currentBody:
		parts.append(f"Current compilable attempt ({startPct:.1f}% byte match):\n```cpp\n{currentBody}\n```")
	if diffText:
		hintLine = f"Diagnostic hints: {', '.join(sorted(hints))}\n" if hints else ""
		parts.append(f"{hintLine}Current objcmp disassembly diff (original vs ours):\n```diff\n{diffText[:2500]}\n```")
	if twins:
		ragLines = []
		for i, t in enumerate(twins[:3], 1):
			ragLines.append(f"// Twin #{i} (sim={t['score']:.3f}, {t['src']}):\n{t['sig']}\n{t['body'][:600]}")
		parts.append("Similar 100%-matched functions from this same engine:\n```cpp\n" + "\n\n".join(ragLines) + "\n```")
	if fileContext:
		parts.append(f"Nearby declarations/context from the same .cpp file:\n```cpp\n{fileContext[:1200]}\n```")
	parts.append("Rewrite the function body `{ ... }` to match 100.0% of the original bytes under VS 2005 SP1 /O2 /Ob1 /arch:SSE /fp:fast.")
	return "\n\n".join(parts)


def buildRepairPrompt(disasm, signature, bestBody, bestPct, codeLen, origSize, diffText, hints, compileErr=""):
	parts = [
		f"Target signature:\n```cpp\n{signature}\n```",
		f"Best candidate so far: {bestPct:.1f}% byte match (code size {codeLen}B vs original {origSize}B).",
		f"```cpp\n{bestBody}\n```",
	]
	if compileErr:
		parts.append(f"Previous candidate failed to compile with cl.exe:\n```\n{compileErr[:1000]}\n```")
	if diffText:
		hintLine = f"Diagnostic hints: {', '.join(sorted(hints))}\n" if hints else ""
		parts.append(f"{hintLine}Unified asm diff (original vs ours):\n```diff\n{diffText[:3000]}\n```")
	parts.append(f"Original disassembly:\n```asm\n{disasm[:2500]}\n```")
	parts.append("Fix the specific differences above to reach 100.0% byte-identical VS 2005 SP1 output. Emit ONLY the `{ ... }` body in a ```cpp block.")
	return "\n\n".join(parts)


def parseChatResponse(data, wire="openai"):
	"""Extract assistant text from either OpenAI-compatible (DeepSeek/OpenAI) or Ollama /api/chat JSON responses."""
	if not isinstance(data, dict):
		return ""
	if wire == "openai":
		choices = data.get("choices") or []
		if not choices or not isinstance(choices[0], dict):
			return ""
		msg = choices[0].get("message") or {}
		return msg.get("content", "") if isinstance(msg, dict) else ""
	msg = data.get("message") or {}
	return msg.get("content", "") if isinstance(msg, dict) else ""


def _openLiveLog(path):
	global _LIVE_FH
	logPath = pathlib.Path(path)
	logPath.parent.mkdir(parents=True, exist_ok=True)
	with _LIVE_LOCK:
		if _LIVE_FH is not None:
			try:
				_LIVE_FH.close()
			except OSError:
				pass
		_LIVE_FH = logPath.open("w", encoding="utf-8", errors="replace", buffering=1)


def _closeLiveLog():
	global _LIVE_FH
	with _LIVE_LOCK:
		if _LIVE_FH is not None:
			try:
				_LIVE_FH.close()
			except OSError:
				pass
			_LIVE_FH = None


def _logRaw(text):
	if not text:
		return
	with _LIVE_LOCK:
		sys.stdout.write(text)
		sys.stdout.flush()
		if _LIVE_FH is not None:
			_LIVE_FH.write(text)
			_LIVE_FH.flush()


def _log(msg):
	stamp = time.strftime("%H:%M:%S")
	_logRaw(f"[{stamp}] {msg}\n")


def opencodeGenerate(prompt, model="opencode-go/muse-ember-1.1", timeout=180, title="", angleHint="",
                     streamLive=True, showThinking=True, candLabel=""):
	"""Run one stateless `opencode run --standalone --archived --auto --format json` turn, streaming thinking/text live."""
	baseCmd = findOpenCodeCmd()
	if not baseCmd:
		return None, "opencode CLI not found on PATH"
	OPENCODE_CWD.mkdir(parents=True, exist_ok=True)
	header = (
		"STRICT STATELESS MODE: You MUST NOT call any tools, read files, list directories, or run commands.\n"
		"Use ONLY the context provided below and output ONLY the `{ ... }` function body inside a single ```cpp code block.\n"
	)
	fullPrompt = header + "\n" + SYSTEM_PROMPT
	if angleHint:
		fullPrompt += f"\nVariation strategy: {angleHint}\n"
	fullPrompt += "\n=== USER ===\n" + prompt

	cmd = baseCmd + [
		"run", "--standalone", "--archived", "--auto",
		"--log-level", "error", "-m", model, "--format", "json",
	]
	if showThinking:
		cmd.append("--thinking")
	if title:
		cmd.extend(["--title", title])

	try:
		proc = subprocess.Popen(
			cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
			text=True, encoding="utf-8", errors="replace", cwd=str(OPENCODE_CWD),
		)
	except OSError as exc:
		return None, f"failed to launch opencode: {exc}"

	timedOut = [False]

	def onTimeout():
		timedOut[0] = True
		try:
			proc.kill()
		except OSError:
			pass

	timer = threading.Timer(timeout, onTimeout)
	timer.start()
	stderrChunks = []

	def drainStderr():
		stderrChunks.append(proc.stderr.read())

	errThread = threading.Thread(target=drainStderr, daemon=True)
	errThread.start()
	tag = candLabel or title or model
	textChunks = []
	errEvents = []
	inThinking = False
	streamedAny = False
	lastChunk = ""
	try:
		proc.stdin.write(fullPrompt)
		proc.stdin.close()
		for rawLine in proc.stdout:
			line = rawLine.strip()
			if not line:
				continue
			try:
				ev = json.loads(line)
			except json.JSONDecodeError:
				continue
			if not isinstance(ev, dict):
				continue
			evType = ev.get("type")
			part = ev.get("part") or {}
			pType = (part.get("type") if isinstance(part, dict) else None) or evType
			if evType == "error" or pType == "error":
				errObj = ev.get("error") or (part.get("error") if isinstance(part, dict) else None) or ev
				errEvents.append(json.dumps(errObj, ensure_ascii=False)[:300])
			elif pType in ("reasoning", "thinking"):
				txt = (part.get("text") if isinstance(part, dict) else None) or ev.get("text") or ""
				if txt and streamLive:
					if not inThinking:
						_logRaw(f"\n[{tag} thinking]\n")
						inThinking = True
					_logRaw(txt)
					streamedAny = True
					lastChunk = txt
			elif evType == "text" or pType == "text":
				txt = (part.get("text") if isinstance(part, dict) else None) or ev.get("text") or ""
				if txt:
					if inThinking and streamLive:
						_logRaw(f"\n[/{tag} thinking]\n")
						inThinking = False
					textChunks.append(txt)
					if streamLive:
						_logRaw(txt)
						streamedAny = True
						lastChunk = txt
		proc.wait()
		errThread.join(timeout=5)
	except OSError as exc:
		return None, f"opencode pipe error: {exc}"
	finally:
		timer.cancel()

	if streamLive:
		if inThinking:
			_logRaw(f"\n[/{tag} thinking]\n")
		elif streamedAny and not lastChunk.endswith("\n"):
			_logRaw("\n")

	if timedOut[0]:
		return None, f"opencode CLI timed out after {timeout}s ({model})"
	text = "".join(textChunks)
	stderrText = "".join(stderrChunks).strip()
	if proc.returncode != 0 or errEvents:
		msg = (" | ".join(errEvents) or stderrText or f"exit code {proc.returncode}")[:320]
		return None, f"opencode CLI error ({model}): {msg}"
	return text, ""


def llmGenerate(prompt, model="opencode-go/muse-ember-1.1", temperature=0.35, url="",
                timeout=180, numPredict=1024, numCtx=8192, wire="opencode", apiKey="",
                title="", angleHint="", streamLive=True, candLabel=""):
	"""Send a chat-completion request via OpenCode CLI, OpenAI-compatible HTTP API, or Ollama."""
	if wire == "opencode":
		return opencodeGenerate(
			prompt, model=model, timeout=timeout, title=title, angleHint=angleHint,
			streamLive=streamLive, showThinking=streamLive, candLabel=candLabel,
		)
	messages = [
		{"role": "system", "content": SYSTEM_PROMPT},
		{"role": "user", "content": prompt},
	]
	headers = {"Content-Type": "application/json"}
	if wire == "openai":
		payload = {
			"model": model,
			"stream": False,
			"messages": messages,
			"temperature": temperature,
			"max_tokens": numPredict,
		}
		if apiKey:
			headers["Authorization"] = f"Bearer {apiKey}"
	else:
		payload = {
			"model": model,
			"stream": False,
			"messages": messages,
			"options": {
				"temperature": temperature,
				"num_predict": numPredict,
				"num_ctx": numCtx,
			},
		}
	req = urllib.request.Request(
		url,
		data=json.dumps(payload).encode("utf-8"),
		headers=headers,
		method="POST",
	)
	try:
		with urllib.request.urlopen(req, timeout=timeout) as resp:
			data = json.loads(resp.read().decode("utf-8"))
	except urllib.error.HTTPError as exc:
		detail = ""
		try:
			detail = exc.read().decode("utf-8", errors="replace").strip()
		except Exception:
			pass
		return None, f"{exc} ({detail})" if detail else str(exc)
	except (urllib.error.URLError, TimeoutError, OSError) as exc:
		return None, str(exc)
	return parseChatResponse(data, wire=wire), ""


def ollamaGenerate(prompt, model="proto-qwen14", temperature=0.35, url="http://127.0.0.1:11434/api/chat", timeout=180, numPredict=1024, numCtx=8192):
	return llmGenerate(prompt, model=model, temperature=temperature, url=url, timeout=timeout, numPredict=numPredict, numCtx=numCtx, wire="ollama", apiKey="")


def saveDraft(result, sourcePath, signature):
	DRAFTS_DIR.mkdir(parents=True, exist_ok=True)
	addr = result["address"]
	stem = f"0x{addr:08X}"
	(DRAFTS_DIR / f"{stem}.cpp").write_text(
		formatSafeDraft(addr, signature, result["bestBody"], result["bestPct"], f"{result['model']} round {result['rounds']}"),
		encoding="utf-8",
		newline="\n",
	)
	(DRAFTS_DIR / f"{stem}.json").write_text(
		json.dumps({
			"address": stem,
			"source": str(sourcePath),
			"status": result["status"],
			"startPct": round(result["startPct"], 2),
			"bestPct": round(result["bestPct"], 2),
			"size": result["size"],
			"model": result["model"],
			"rounds": result["rounds"],
			"evals": result["evals"],
			"elapsed": round(result["elapsed"], 2),
			"diff": result.get("diff", "")[:4000],
		}, indent=2),
		encoding="utf-8",
		newline="\n",
	)


def updateScoreboard(entry):
	SCRATCH_DIR.mkdir(parents=True, exist_ok=True)
	records = []
	if SCOREBOARD_PATH.exists():
		try:
			records = json.loads(SCOREBOARD_PATH.read_text(encoding="utf-8"))
		except Exception:
			records = []
	key = f"0x{entry['address']:08X}"
	row = {
		"address": key,
		"source": entry["source"],
		"status": entry["status"],
		"startPct": round(entry["startPct"], 2),
		"bestPct": round(entry["bestPct"], 2),
		"size": entry["size"],
		"model": entry["model"],
		"rounds": entry["rounds"],
		"evals": entry["evals"],
		"elapsed": round(entry["elapsed"], 2),
		"timestamp": time.strftime("%Y-%m-%d %H:%M:%S"),
	}
	records = [r for r in records if r.get("address") != key] + [row]
	records.sort(key=lambda r: (-r["bestPct"], r["address"]))
	SCOREBOARD_PATH.write_text(json.dumps(records, indent=2), encoding="utf-8", newline="\n")


def _isBetter(candPct, candFit, bestPct, bestFit):
	"""Prefer strictly higher bytePct, breaking ties by composite fitness."""
	if candPct > bestPct + 1e-6:
		return True
	return abs(candPct - bestPct) <= 1e-6 and candFit > bestFit


def _extractFileContext(text, info, maxChars=1200):
	start = max(0, info["annLineStart"] - maxChars)
	return text[start:info["annLineStart"]].strip()


def solveFunction(ctx, simIdx, sourcePath, address, model="opencode-go/muse-ember-1.1", bestOfN=2, rounds=2,
                  parallelLlm=2, workers=8, permuteThreshold=75.0, permuteBudget=40,
                  saveDraftMin=50.0, url="", timeout=180, wire="opencode", apiKey="", streamLive=True):
	t0 = time.time()
	text = sourcePath.read_text(encoding="utf-8", errors="replace")
	info = autopermute.extractFunction(text, address)
	if info is None:
		return {"status": "no_body", "address": address, "source": str(sourcePath), "startPct": 0.0, "bestPct": 0.0, "size": 0, "model": model, "rounds": 0, "evals": 0, "elapsed": 0.0}

	cflags = build.cflagsFor(sourcePath)
	fullPrefix = text[:info["bodyOpen"]]
	initBody = text[info["bodyOpen"]:info["bodyClose"] + 1]
	fullSuffix = text[info["bodyClose"] + 1:]
	signature = text[info["sigStart"]:info["bodyOpen"]].strip()
	origSize = ctx.sizes.get(address, 0)

	def renderFull(body):
		return fullPrefix + body + fullSuffix

	with tempfile.TemporaryDirectory(dir=sourcePath.parent) as td:
		tempDir = pathlib.Path(td)
		d0 = ctx.compileAndScoreDetailed(renderFull(initBody), cflags, address, tempDir, 0)
		if d0["matched"]:
			return {
				"status": "already_100", "address": address, "source": str(sourcePath),
				"startPct": 100.0, "bestPct": 100.0, "bestBody": initBody, "size": origSize,
				"model": model, "rounds": 0, "evals": 1, "elapsed": time.time() - t0,
				"info": info, "text": text, "signature": signature, "diff": "",
			}

		activePrefix, activeSuffix = fullPrefix, fullSuffix
		usedFragment = False
		if d0["fitness"] >= 0 and len(text) > 4000:
			frag = autopermute.buildFragment(text, info)
			if frag is not None:
				fPref, _, fSuff = frag
				df = ctx.compileAndScoreDetailed(fPref + initBody + fSuff, cflags, address, tempDir, 1)
				if df["fitness"] >= 0 and abs(df["fitness"] - d0["fitness"]) < 0.01 and df["codeLen"] == d0["codeLen"]:
					activePrefix, activeSuffix = fPref, fSuff
					usedFragment = True

		def renderTrial(body):
			return activePrefix + body + activeSuffix

		disasm = disassembleAnnotated(ctx, address, origSize)
		twins = []
		if simIdx is not None and origSize > 0:
			off = address - ctx.base
			twins = simIdx.query(ctx.image[off:off + origSize], address, topK=3, excludeAddr=address)
		ghidraText = findGhidraSnippet(address)
		fileCtx = _extractFileContext(text, info)

		relSrc = sourcePath.relative_to(ROOT).as_posix() if sourcePath.is_relative_to(ROOT) else str(sourcePath)
		_log(f"[start] 0x{address:08X} ({origSize}B) start={d0['bytePct']:.1f}% frag={'yes' if usedFragment else 'no'} twins={len(twins)}  {relSrc}")
		if d0["diff"]:
			preview = [l for l in d0["diff"].splitlines() if l.strip()][:8]
			for pl in preview:
				_log(f"    | {pl}")

		best = {
			"fitness": d0["fitness"],
			"bytePct": d0["bytePct"],
			"codeLen": d0["codeLen"],
			"body": initBody,
			"diff": d0["diff"],
			"hints": d0["hints"],
			"stderr": d0.get("stderr", ""),
		}
		seenBodies = {initBody}
		evals = 1
		slotLock = threading.Lock()
		slotCounter = [10]

		def nextSlot():
			with slotLock:
				slotCounter[0] += 1
				return slotCounter[0]

		temps = [0.15, 0.35, 0.55, 0.75]
		roundsRun = 0
		lastCompileErr = d0.get("stderr", "")
		llmErrors = []

		with ThreadPoolExecutor(max_workers=max(parallelLlm, 1)) as llmPool, \
				ThreadPoolExecutor(max_workers=max(workers, 1)) as cpuPool:
			for r in range(1, rounds + 1):
				roundsRun = r
				if r == 1:
					prompt = buildInitialPrompt(disasm, signature, initBody, d0["bytePct"], d0["diff"], d0["hints"], twins, ghidraText, fileCtx)
				else:
					prompt = buildRepairPrompt(disasm, signature, best["body"], best["bytePct"], best["codeLen"], origSize, best["diff"], best["hints"], lastCompileErr)

				_log(f"  [r{r}] dispatching {bestOfN} candidates to {model}...")
				dispatchT0 = time.time()
				llmFuts = {
					llmPool.submit(
						llmGenerate, prompt, model, temps[i % len(temps)], url, timeout, 1024, 8192, wire, apiKey,
						f"decomp-0x{address:08X}-r{r}c{i + 1}", ANGLE_HINTS[i % len(ANGLE_HINTS)],
						streamLive, f"r{r} c{i + 1}",
					): i + 1
					for i in range(bestOfN)
				}
				cpuFuts = []
				for lf in as_completed(llmFuts):
					candIdx = llmFuts[lf]
					dt = time.time() - dispatchT0
					reply, err = lf.result()
					if err:
						llmErrors.append(err)
						if len(llmErrors) <= 2:
							_log(f"  [r{r} c{candIdx}] llm err ({dt:.1f}s): {err}")
						continue
					if not reply:
						_log(f"  [r{r} c{candIdx}] empty reply ({dt:.1f}s)")
						continue
					candBody = extractCppCandidate(reply)
					if not candBody:
						_log(f"  [r{r} c{candIdx}] reply {len(reply)} chars ({dt:.1f}s) -> no cpp body extracted")
						continue
					if candBody in seenBodies:
						_log(f"  [r{r} c{candIdx}] reply {len(reply)} chars ({dt:.1f}s) -> duplicate body, skipped")
						continue
					_log(f"  [r{r} c{candIdx}] reply {len(reply)} chars ({dt:.1f}s) -> compiling...")
					seenBodies.add(candBody)
					cpuFuts.append((candIdx, candBody, cpuPool.submit(ctx.compileAndScoreDetailed, renderTrial(candBody), cflags, address, tempDir, nextSlot())))
				if not cpuFuts and llmErrors and evals == 1:
					break

				for candIdx, candBody, cf in cpuFuts:
					d = cf.result()
					evals += 1
					if d["fitness"] < 0:
						firstErr = ""
						if d.get("stderr"):
							lastCompileErr = d["stderr"]
							firstErr = next((l.strip() for l in d["stderr"].splitlines() if "error" in l.lower()), d["stderr"].splitlines()[0].strip())
						_log(f"  [r{r} c{candIdx}] compile fail" + (f": {firstErr[:120]}" if firstErr else ""))
						continue
					hintsStr = ",".join(sorted(d["hints"])) if d["hints"] else "-"
					_log(f"  [r{r} c{candIdx}] {d['bytePct']:5.1f}% ({d['codeLen']}B vs {origSize}B) hints={hintsStr}")
					if d["matched"]:
						if usedFragment:
							dv = ctx.compileAndScoreDetailed(renderFull(candBody), cflags, address, tempDir, nextSlot())
							if not dv["matched"]:
								d = dv
						if d["matched"]:
							res = {
								"status": "matched", "address": address, "source": str(sourcePath),
								"startPct": d0["bytePct"], "bestPct": 100.0, "bestBody": candBody,
								"size": origSize, "model": model, "rounds": roundsRun, "evals": evals,
								"elapsed": time.time() - t0, "info": info, "text": text, "signature": signature,
								"diff": "", "usedFragment": usedFragment,
							}
							_log(f"[done] 0x{address:08X} status=matched {d0['bytePct']:.1f}% -> 100.0% ({evals} evals, {res['elapsed']:.1f}s)")
							updateScoreboard(res)
							return res
					if _isBetter(d["bytePct"], d["fitness"], best["bytePct"], best["fitness"]):
						best = {
							"fitness": d["fitness"],
							"bytePct": d["bytePct"],
							"codeLen": d["codeLen"],
							"body": candBody,
							"diff": d["diff"],
							"hints": d["hints"],
							"stderr": "",
						}
						if d["diff"]:
							for pl in [l for l in d["diff"].splitlines() if l.strip()][:8]:
								_log(f"    | {pl}")
					if permuteBudget > 0 and d["bytePct"] >= permuteThreshold:
						pRes = _polishWithPermuter(ctx, sourcePath, text, info, candBody, cflags, address, activePrefix, activeSuffix, fullPrefix, fullSuffix, usedFragment, permuteBudget, workers, tempDir, nextSlot)
						evals += pRes["evals"]
						_log(f"  [r{r} c{candIdx} permute] ran {pRes['evals']} evals -> {pRes['bytePct']:5.1f}%")
						if pRes["matched"]:
							res = {
								"status": "matched", "address": address, "source": str(sourcePath),
								"startPct": d0["bytePct"], "bestPct": 100.0, "bestBody": pRes["body"],
								"size": origSize, "model": model, "rounds": roundsRun, "evals": evals,
								"elapsed": time.time() - t0, "info": info, "text": text, "signature": signature,
								"diff": "", "usedFragment": usedFragment,
							}
							_log(f"[done] 0x{address:08X} status=matched (permute) {d0['bytePct']:.1f}% -> 100.0% ({evals} evals, {res['elapsed']:.1f}s)")
							updateScoreboard(res)
							return res
						if _isBetter(pRes["bytePct"], pRes["fitness"], best["bytePct"], best["fitness"]):
							best["fitness"] = pRes["fitness"]
							best["bytePct"] = pRes["bytePct"]
							best["body"] = pRes["body"]
							best["diff"] = pRes["diff"]
							best["hints"] = pRes["hints"]

		status = "improved" if best["bytePct"] > d0["bytePct"] + 0.01 else "stuck"
		res = {
			"status": status, "address": address, "source": str(sourcePath),
			"startPct": d0["bytePct"], "bestPct": best["bytePct"], "bestBody": best["body"],
			"size": origSize, "model": model, "rounds": roundsRun, "evals": evals,
			"elapsed": time.time() - t0, "info": info, "text": text, "signature": signature,
			"diff": best["diff"], "usedFragment": usedFragment,
		}
		_log(f"[done] 0x{address:08X} status={status} {d0['bytePct']:.1f}% -> {best['bytePct']:.1f}% ({evals} evals, {res['elapsed']:.1f}s)")
		updateScoreboard(res)
		if best["bytePct"] >= saveDraftMin:
			saveDraft(res, sourcePath, signature)
		return res


def _polishWithPermuter(ctx, sourcePath, text, info, seedBody, cflags, address, activePrefix, activeSuffix, fullPrefix, fullSuffix, usedFragment, budget, workers, tempDir, nextSlot):
	import random
	rng = random.Random(address & 0xFFFF)
	bestBody = seedBody
	evals = 0
	dCur = ctx.compileAndScoreDetailed(activePrefix + seedBody + activeSuffix, cflags, address, tempDir, nextSlot())
	evals += 1
	bestFit, bestPct, bestDiff, bestHints = dCur["fitness"], dCur["bytePct"], dCur["diff"], dCur["hints"]
	if dCur["matched"]:
		if not usedFragment or ctx.compileAndScoreDetailed(fullPrefix + seedBody + fullSuffix, cflags, address, tempDir, nextSlot())["matched"]:
			return {"matched": True, "fitness": 100.0, "bytePct": 100.0, "body": seedBody, "diff": "", "hints": set(), "evals": evals}
	muts = autopermute.generateMutations(bestBody, rng, maxCandidates=budget, hints=bestHints)
	if not muts:
		return {"matched": False, "fitness": bestFit, "bytePct": bestPct, "body": bestBody, "diff": bestDiff, "hints": bestHints, "evals": evals}
	with ThreadPoolExecutor(max_workers=max(workers, 1)) as pool:
		futs = []
		for _, candBody in muts[:budget]:
			futs.append((candBody, pool.submit(ctx.compileAndScoreDetailed, activePrefix + candBody + activeSuffix, cflags, address, tempDir, nextSlot())))
		for candBody, fut in futs:
			d = fut.result()
			evals += 1
			if d["matched"]:
				if usedFragment:
					if not ctx.compileAndScoreDetailed(fullPrefix + candBody + fullSuffix, cflags, address, tempDir, nextSlot())["matched"]:
						continue
				return {"matched": True, "fitness": 100.0, "bytePct": 100.0, "body": candBody, "diff": "", "hints": set(), "evals": evals}
			if _isBetter(d["bytePct"], d["fitness"], bestPct, bestFit):
				bestFit, bestPct, bestBody, bestDiff, bestHints = d["fitness"], d["bytePct"], candBody, d["diff"], d["hints"]
	return {"matched": False, "fitness": bestFit, "bytePct": bestPct, "body": bestBody, "diff": bestDiff, "hints": bestHints, "evals": evals}


def _loadOptionalSimIndex():
	try:
		return simindex.SimIndex.load()
	except FileNotFoundError:
		return None


def main():
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("source", nargs="?")
	parser.add_argument("address", nargs="?")
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--provider", choices=sorted(PROVIDER_DEFAULTS), default="opencode")
	parser.add_argument("--model")
	parser.add_argument("--url")
	parser.add_argument("--api-key-env")
	parser.add_argument("--timeout", type=int, default=180)
	parser.add_argument("--best-of-n", type=int, default=2)
	parser.add_argument("--rounds", type=int, default=2)
	parser.add_argument("--parallel-llm", "--parallel-gpu", dest="parallel_llm", type=int, default=2)
	parser.add_argument("--workers", type=int, default=8)
	parser.add_argument("--permute-threshold", type=float, default=75.0)
	parser.add_argument("--permute-budget", type=int, default=40)
	parser.add_argument("--save-draft-min", type=float, default=50.0)
	parser.add_argument("--apply", action="store_true", help="promote strictly 100%-verified matches")
	parser.add_argument("--apply-drafts", action="store_true", help="update EQUIVALENT body when improved (never removes // EQUIVALENT)")
	parser.add_argument("--sweep-equivalent", action="store_true")
	parser.add_argument("--min-pct", type=float, default=50.0)
	parser.add_argument("--max-pct", type=float, default=98.0)
	parser.add_argument("--max-size", type=int, default=200)
	parser.add_argument("--limit-funcs", type=int, default=10)
	parser.add_argument("--sweep-twins", action="store_true")
	parser.add_argument("--min-sim", type=float, default=0.88)
	parser.add_argument("--no-stream", action="store_true", help="disable live streaming of model thinking/reply")
	parser.add_argument("--log-file", default=str(LIVE_LOG_PATH), help="path for live tee log")
	args = parser.parse_args()

	if args.sweep_twins:
		idx = _loadOptionalSimIndex()
		if idx is None:
			sys.exit("simindex not built yet; run: python tools/simindex.py --build")
		simindex.findTwins(idx, args.version, minSim=args.min_sim, maxSize=args.max_size, limit=args.limit_funcs)
		return

	pdef = PROVIDER_DEFAULTS[args.provider]
	model = args.model or pdef["model"]
	url = args.url or pdef["url"]
	wire = pdef["wire"]
	apiKeyEnv = args.api_key_env if args.api_key_env is not None else pdef["apiKeyEnv"]
	apiKey = os.environ.get(apiKeyEnv, "").strip() if apiKeyEnv else ""
	if wire == "openai" and not apiKey:
		sys.exit(f"Missing API key: set environment variable {apiKeyEnv} for --provider {args.provider}")

	streamLive = not args.no_stream
	_openLiveLog(args.log_file)
	try:
		ctx = autopermute.Context(args.version)
		simIdx = _loadOptionalSimIndex()
		if simIdx is not None:
			_log(f"Loaded simindex ({len(simIdx.meta)} matched RAG functions)")
		else:
			_log("simindex not found (RAG disabled); build with: python tools/simindex.py --build")

		if args.sweep_equivalent:
			objRoot = ROOT / "build" / args.version / "obj"
			targets = []
			for src in sorted((ROOT / "src").rglob("*.cpp")):
				if not src.exists() or (src.name.startswith("ap_") and src.parent.name.startswith("tmp")):
					continue
				try:
					ann = [(a, st) for a, st in unitcheck.annotations(src) if st == "equivalent"]
				except OSError:
					continue
				if not ann:
					continue
				objPath = objRoot / src.relative_to(ROOT / "src").with_suffix(".obj")
				if not objPath.exists():
					continue
				for a, _ in ann:
					d = ctx.scoreObjectDetailed(objPath, a)
					if d["fitness"] >= 0 and not d["matched"] and args.min_pct <= d["bytePct"] <= args.max_pct and d["origSize"] <= args.max_size:
						targets.append((d["bytePct"], d["origSize"], src, a))
			targets.sort(key=lambda item: (-item[0], item[1]))
			selected = targets[:args.limit_funcs] if args.limit_funcs > 0 else targets
			_log(f"Sweeping {len(selected)}/{len(targets)} EQUIVALENT functions (provider={args.provider}, model={model}, N={args.best_of_n}, rounds={args.rounds}, log={args.log_file})")
			matched = improved = stuck = 0
			for i, (pct, sz, src, a) in enumerate(selected, 1):
				res = solveFunction(
					ctx, simIdx, src, a, model=model, bestOfN=args.best_of_n, rounds=args.rounds,
					parallelLlm=args.parallel_llm, workers=args.workers, permuteThreshold=args.permute_threshold,
					permuteBudget=args.permute_budget, saveDraftMin=args.save_draft_min, url=url, timeout=args.timeout,
					wire=wire, apiKey=apiKey, streamLive=streamLive,
				)
				rel = src.relative_to(ROOT).as_posix()
				_log(f"  [{i}/{len(selected)}] {res['status']:10s} 0x{a:08X} ({sz:3d}B) {pct:5.1f}% -> {res['bestPct']:5.1f}% ({res['evals']} evals, {res['elapsed']:.1f}s)  {rel}")
				if res["status"] in ("matched", "already_100"):
					matched += 1
					if args.apply:
						autopermute.applyPromotion(res)
				elif res["status"] == "improved":
					improved += 1
					if args.apply_drafts and res["bestPct"] > res["startPct"] + 1.0:
						info = res["info"]
						text = res["text"]
						updated = text[:info["bodyOpen"]] + res["bestBody"] + text[info["bodyClose"] + 1:]
						src.write_text(updated, encoding="utf-8", newline="\n")
				else:
					stuck += 1
			_log(f"Summary: matched={matched}, improved={improved}, stuck={stuck}. Scoreboard: {SCOREBOARD_PATH}")
			return

		if not args.source or not args.address:
			parser.error("provide SOURCE.cpp ADDRESS, --sweep-equivalent, or --sweep-twins")
		srcPath = pathlib.Path(args.source).resolve()
		addr = int(args.address, 16)
		res = solveFunction(
			ctx, simIdx, srcPath, addr, model=model, bestOfN=args.best_of_n, rounds=args.rounds,
			parallelLlm=args.parallel_llm, workers=args.workers, permuteThreshold=args.permute_threshold,
			permuteBudget=args.permute_budget, saveDraftMin=args.save_draft_min, url=url, timeout=args.timeout,
			wire=wire, apiKey=apiKey, streamLive=streamLive,
		)
		_log(f"{res['status']}: 0x{addr:08X} {res['startPct']:.1f}% -> {res['bestPct']:.1f}% ({res['evals']} evals, {res['elapsed']:.1f}s)")
		if res["status"] in ("matched", "already_100") and args.apply:
			autopermute.applyPromotion(res)
			_log(f"Promoted 100.0% match in {srcPath}")
		elif res["bestPct"] >= args.save_draft_min and res["status"] not in ("matched", "already_100"):
			_log(f"Saved partial draft to {DRAFTS_DIR / f'0x{addr:08X}.cpp'}")
	finally:
		_closeLiveLog()


if __name__ == "__main__":
	main()
