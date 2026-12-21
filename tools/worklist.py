"""Zero-LLM full-engine worklist generator across all remaining unannotated functions (~57k).

	python tools/worklist.py [--version PROTOPC_2025] [--out-dir local/scratch/worklist_57k]
	                         [--emit-batches 25] [--batch-size 12] [--twin-threshold 0.92]

Combines tools/autosynth.py (Capstone micro-patterns, address-neighbor .cpp owner inference, RTTI/vftable slots,
and demangled names), tools/autopermute.py (authoritative symbols.txt size overrides), and tools/simindex.py
(vectorized BLAS twin search against all matched .cpp bodies) to produce in one fast offline pass:
  1. all_functions.tsv   — every remaining unannotated function ranked by tier and twin similarity
  2. summary.md          — tier breakdown, top .cpp owners, top RTTI classes, and top named twins
  3. batches/batch_*.md  — self-contained multi-function prompt packs grouped by .cpp for single-shot LLM batching

Read-only with respect to src/ and config/. All outputs go under --out-dir (default local/scratch/worklist_57k).
"""

import argparse
import collections
import pathlib
import re
import struct
import sys
import time

import numpy as np
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import autopermute  # noqa: E402
import autosynth  # noqa: E402
import objcmp  # noqa: E402
import simindex  # noqa: E402

TIER_ORDER = [
	"T1_micro_named",
	"T2_twin92_named",
	"T3_twin92_unnamed",
	"T4_micro_vft",
	"T5_micro_free",
	"T6_named_other",
	"T7_vft_other",
	"T8_unnamed_other",
]
_TIER_RANK = {name: i for i, name in enumerate(TIER_ORDER)}
_DIRECT_MICRO_KINDS = {
	"empty_void", "const_zero", "const_int", "const_float",
	"field_get_32", "field_get_16", "field_get_8", "field_get_f32",
	"field_addr", "field_set", "vec_size", "zero_ctor",
}
_HEX_RE = re.compile(r"0x([0-9a-f]{8})")

TSV_COLUMNS = [
	"tier", "address", "size", "symbol", "demangled", "owner_cpp", "owner_conf",
	"vft_class", "vft_slot", "pattern", "synth_cpp",
	"twin_score", "twin_cos", "twin_addr", "twin_size", "twin_src", "notes",
]


def _tsvClean(value):
	if value is None:
		return ""
	return str(value).replace("\t", " ").replace("\r", " ").replace("\n", " ").strip()


def assignTier(rec, twinThreshold=0.92):
	"""Classify one unannotated function record into T1..T8 priority tiers."""
	hasName = bool(rec.get("symbol"))
	sz = int(rec.get("size") or 0)
	pattern = rec.get("pattern") or ""
	hasSynth = bool(rec.get("synth_cpp")) or (pattern in _DIRECT_MICRO_KINDS or pattern in ("ddtor", "tail_jmp"))
	twinScore = float(rec.get("twin_score") or 0.0)
	hasVft = bool(rec.get("vft_class"))

	if hasName and sz <= 48 and hasSynth:
		return "T1_micro_named"
	if hasName and twinScore >= twinThreshold:
		return "T2_twin92_named"
	if (not hasName) and twinScore >= twinThreshold and sz >= 16:
		return "T3_twin92_unnamed"
	if (not hasName) and hasVft and sz <= 48 and pattern in (_DIRECT_MICRO_KINDS | {"ddtor", "tail_jmp"}):
		return "T4_micro_vft"
	if (not hasName) and (not hasVft) and sz <= 48 and pattern in (_DIRECT_MICRO_KINDS | {"ddtor", "tail_jmp"}):
		return "T5_micro_free"
	if hasName:
		return "T6_named_other"
	if hasVft:
		return "T7_vft_other"
	return "T8_unnamed_other"


def _describeOperand(image, base, knownFirst, value):
	if 0x10000000 <= value < 0x10F00000:
		target = objcmp.followThunks(image, base, value)
		name = knownFirst.get(target)
		if name:
			return name
	off = value - base
	if not (0 <= off < len(image) - 8):
		return None
	raw = image[off:off + 48]
	text = raw.split(b"\0", 1)[0]
	if len(text) >= 4 and all(32 <= c < 127 for c in text):
		return repr(text.decode("latin-1"))
	fVal = struct.unpack_from("<f", raw)[0]
	uVal = struct.unpack_from("<I", raw)[0]
	return f"[{uVal:#010x} f={fVal:.6g}]"


def _disassembleCompact(md, image, base, knownFirst, address, size, maxInsns=60):
	off = address - base
	if not (0 <= off <= len(image) - size):
		return ""
	lines = []
	for idx, insn in enumerate(md.disasm(bytes(image[off:off + size]), address)):
		if idx >= maxInsns:
			lines.append(f"  ... (+ more instructions, total {size}B)")
			break
		notes = []
		for m in _HEX_RE.finditer(insn.op_str):
			note = _describeOperand(image, base, knownFirst, int(m.group(1), 16))
			if note:
				notes.append(note)
		cmt = f"  ; {', '.join(notes[:2])}" if notes else ""
		lines.append(f"  {insn.address:08x}  {insn.mnemonic:8s} {insn.op_str}{cmt}")
	return "\n".join(lines)


def formatBatchMarkdown(batchId, ownerCpp, items, simMeta, disasmByAddr):
	"""Format a self-contained Markdown prompt pack for batch-decompiling related functions in one LLM call."""
	lines = [
		f"# Batch {batchId:03d} — `{ownerCpp}` ({len(items)} functions)",
		"",
		"Reconstruct each function below as valid Visual Studio 2005 SP1 (MSVC 8.0, x86-32, `/O2 /Ob1 /arch:SSE /fp:fast`) C++.",
		"No C++11 (`auto`, `nullptr`, range-for, `constexpr`). Annotate each with `// FUNCTION: ENGINE 0x...`.",
		"Use the provided matched twin code directly when similarity is high (adapt field offsets, constants, and calls).",
		"",
	]
	for idx, rec in enumerate(items, 1):
		addr = rec["address"]
		label = rec.get("demangled") or rec.get("symbol") or "(unnamed)"
		lines.append(f"## {idx}. `{addr}` ({rec['size']}B, `{rec['tier']}`)")
		lines.append(f"- Symbol: `{rec.get('symbol') or ''}`")
		lines.append(f"- Demangled: `{label}`")
		if rec.get("vft_class"):
			lines.append(f"- RTTI vftable: `{rec['vft_class']}` slot {rec.get('vft_slot')}")
		if rec.get("pattern") and rec.get("pattern") != "other":
			synth = f" -> `{rec['synth_cpp']}`" if rec.get("synth_cpp") else ""
			lines.append(f"- Pattern: `{rec['pattern']}`{synth} ({rec.get('notes', '')})")
		if float(rec.get("twin_score") or 0.0) > 0.0 and rec.get("twin_addr"):
			lines.append(
				f"- Twin: `{rec['twin_addr']}` ({rec.get('twin_size')}B, sim={float(rec['twin_score']):.3f}) in `{rec.get('twin_src')}`"
			)
		asm = disasmByAddr.get(addr, "")
		if asm:
			lines.extend(["", "```asm", asm, "```"])
		tIdx = rec.get("_twinIdx")
		if tIdx is not None and 0 <= tIdx < len(simMeta) and float(rec.get("twin_score") or 0.0) >= 0.80:
			twin = simMeta[tIdx]
			body = twin["body"][:900]
			lines.extend(["", "Matched twin reference:", "```cpp", f"// {twin['src']} @ 0x{twin['addr']:08X}", twin["sig"], body, "```"])
		lines.append("")
	return "\n".join(lines)


def scanAllUnannotated(version="PROTOPC_2025", twinThreshold=0.92, batchSizeVec=1024):
	t0 = time.time()
	state = autosynth.loadRepoState(version)
	sizes = autopermute.loadFunctionSizes(version)
	state["sizes"] = sizes
	try:
		simIdx = simindex.SimIndex.load()
	except FileNotFoundError:
		print("simindex not built yet; building now...")
		simIdx = simindex.buildIndex(version)

	image = state["image"]
	base = state["base"]
	annotated = state["annotated"]
	knownByAddr = state["knownByAddr"]
	knownFirst = {a: ns[0] for a, ns in knownByAddr.items()}
	ownerAddrs, ownerFiles = state["ownerAddrs"], state["ownerFiles"]
	vftByFunc = state["vftByFunc"]

	targets = []
	for addr, sz in sorted(sizes.items()):
		if addr in annotated or sz <= 0:
			continue
		off = addr - base
		if 0 <= off <= len(image) - sz:
			targets.append((addr, sz, off))

	# Demangle only the ~2,600 named functions up front
	demangledCache = {}
	for addr, _, _ in targets:
		sym = knownFirst.get(addr)
		if sym:
			demangledCache[addr] = autosynth.demangleSymbol(sym)

	md = Cs(CS_ARCH_X86, CS_MODE_32)
	matT = simIdx.vecs.T
	idxSizes = simIdx.sizes
	idxMeta = simIdx.meta
	totalPairs = 0
	records = []

	for start in range(0, len(targets), batchSizeVec):
		chunk = targets[start:start + batchSizeVec]
		qMat = np.vstack([simindex.extractFeatures(image[off:off + sz], addr, md=md) for addr, sz, off in chunk])
		cosMat = qMat @ matT
		totalPairs += cosMat.shape[0] * cosMat.shape[1]
		bestCols = np.argmax(cosMat, axis=1)

		for rowIdx, (addr, sz, off) in enumerate(chunk):
			col = int(bestCols[rowIdx])
			cosVal = float(cosMat[rowIdx, col]) if len(idxMeta) else 0.0
			twin = idxMeta[col] if len(idxMeta) else None
			if twin is not None:
				denom = max(float(sz), float(idxSizes[col]), 1.0)
				szRatio = min(float(sz), float(idxSizes[col])) / denom
				twinScore = 0.85 * cosVal + 0.15 * szRatio
			else:
				twinScore = 0.0

			sym = knownFirst.get(addr, "")
			dem = demangledCache.get(addr, "")
			owner, ownerConf = autosynth.inferOwnerCpp(addr, ownerAddrs, ownerFiles)
			vftEntries = vftByFunc.get(addr)
			vftCls = vftEntries[0][0] if vftEntries else ""
			vftSlot = str(vftEntries[0][1]) if vftEntries else ""

			pattern = ""
			synthCpp = ""
			notes = ""
			if sz <= 64:
				info = autosynth.classifyFunction(image[off:off + sz], addr, image=image, base=base, knownByAddr=knownFirst, demangled=dem or None)
				pattern = info["kind"]
				synthCpp = info["cppBody"] or ""
				notes = info["notes"]

			rec = {
				"address": f"0x{addr:08X}",
				"_addr": addr,
				"size": sz,
				"symbol": sym,
				"demangled": dem,
				"owner_cpp": owner or "",
				"owner_conf": ownerConf,
				"vft_class": vftCls,
				"vft_slot": vftSlot,
				"pattern": pattern,
				"synth_cpp": synthCpp,
				"twin_score": round(twinScore, 4),
				"twin_cos": round(cosVal, 4),
				"twin_addr": f"0x{twin['addr']:08X}" if twin is not None else "",
				"twin_size": twin["size"] if twin is not None else 0,
				"twin_src": twin["src"] if twin is not None else "",
				"_twinIdx": col if twin is not None else None,
				"notes": notes,
			}
			rec["tier"] = assignTier(rec, twinThreshold=twinThreshold)
			records.append(rec)

	records.sort(key=lambda r: (_TIER_RANK.get(r["tier"], 99), -r["twin_score"], r["owner_cpp"], r["_addr"]))
	elapsed = time.time() - t0
	return records, state, simIdx, totalPairs, elapsed, knownFirst


def writeOutputs(records, state, simIdx, totalPairs, elapsed, knownFirst, outDir, emitBatches=25, batchSize=12):
	outDir = pathlib.Path(outDir)
	outDir.mkdir(parents=True, exist_ok=True)
	tsvPath = outDir / "all_functions.tsv"
	with tsvPath.open("w", encoding="utf-8", newline="\n") as f:
		f.write("\t".join(TSV_COLUMNS) + "\n")
		for r in records:
			f.write("\t".join(_tsvClean(r.get(c, "")) for c in TSV_COLUMNS) + "\n")

	totalFuncs = len(records)
	totalBytes = sum(r["size"] for r in records)
	tierCounts = collections.Counter()
	tierBytes = collections.Counter()
	ownerStats = collections.defaultdict(lambda: {"count": 0, "bytes": 0, "named": 0, "twins": 0})
	vftStats = collections.defaultdict(lambda: {"count": 0, "bytes": 0})

	for r in records:
		t = r["tier"]
		tierCounts[t] += 1
		tierBytes[t] += r["size"]
		if r["owner_cpp"] and t in ("T1_micro_named", "T2_twin92_named", "T3_twin92_unnamed", "T4_micro_vft", "T5_micro_free", "T6_named_other"):
			st = ownerStats[r["owner_cpp"]]
			st["count"] += 1
			st["bytes"] += r["size"]
			if r["symbol"]:
				st["named"] += 1
			if r["twin_score"] >= 0.90:
				st["twins"] += 1
		if r["vft_class"]:
			vst = vftStats[r["vft_class"]]
			vst["count"] += 1
			vst["bytes"] += r["size"]

	summaryLines = [
		"# Full Unannotated Worklist (0-LLM Scan)",
		"",
		f"- Total unannotated functions: **{totalFuncs:,}** ({totalBytes:,} bytes)",
		f"- Pairwise twin comparisons: **{totalPairs:,}** ({len(simIdx.meta):,} matched `.cpp` bodies)",
		f"- Scan time: **{elapsed:.2f}s** (0 LLM calls)",
		"",
		"## Tier Breakdown",
		"",
		"| Tier | Functions | % Count | Bytes | % Bytes |",
		"|---|---:|---:|---:|---:|",
	]
	for t in TIER_ORDER:
		c = tierCounts[t]
		b = tierBytes[t]
		summaryLines.append(f"| `{t}` | {c:,} | {100.0 * c / max(totalFuncs, 1):.1f}% | {b:,} | {100.0 * b / max(totalBytes, 1):.1f}% |")

	summaryLines.extend(["", "## Top 25 `.cpp` Owners (Actionable T1–T6)", "", "| Unit | Actionable | Named | Twins >= 0.90 | Bytes |", "|---|---:|---:|---:|---:|"])
	for unit, st in sorted(ownerStats.items(), key=lambda kv: (-kv[1]["named"], -kv[1]["twins"], -kv[1]["bytes"]))[:25]:
		summaryLines.append(f"| `{unit}` | {st['count']} | {st['named']} | {st['twins']} | {st['bytes']:,} |")

	summaryLines.extend(["", "## Top 20 RTTI Classes with Unannotated Vftable Slots", "", "| Class | Methods | Bytes |", "|---|---:|---:|"])
	for cls, vst in sorted(vftStats.items(), key=lambda kv: (-kv[1]["bytes"], -kv[1]["count"]))[:20]:
		summaryLines.append(f"| `{cls}` | {vst['count']} | {vst['bytes']:,} |")

	summaryLines.extend(["", "## Top 20 Named Twin Matches (`T2_twin92_named`)", "", "| Sim | Address | Size | Name | Twin |", "|---:|---|---:|---|---|"])
	t2 = [r for r in records if r["tier"] == "T2_twin92_named"][:20]
	for r in t2:
		summaryLines.append(f"| {r['twin_score']:.3f} | `{r['address']}` | {r['size']}B | `{r['demangled'] or r['symbol']}` | `{r['twin_addr']}` (`{r['twin_src']}`) |")

	summaryPath = outDir / "summary.md"
	summaryPath.write_text("\n".join(summaryLines) + "\n", encoding="utf-8", newline="\n")

	# Emit ready-to-feed LLM batch Markdown packs grouped by owning .cpp
	batchesWritten = []
	if emitBatches > 0:
		batchesDir = outDir / "batches"
		batchesDir.mkdir(parents=True, exist_ok=True)
		grouped = collections.defaultdict(list)
		for r in records:
			if not r["owner_cpp"]:
				continue
			if r["size"] > 512 or r["pattern"] == "ddtor":
				continue
			if r["tier"] in ("T1_micro_named", "T2_twin92_named", "T3_twin92_unnamed", "T6_named_other"):
				grouped[r["owner_cpp"]].append(r)

		rankedUnits = sorted(
			grouped.items(),
			key=lambda kv: (
				-sum(1 for x in kv[1] if x["symbol"]),
				-sum(1 for x in kv[1] if x["tier"] in ("T1_micro_named", "T2_twin92_named", "T3_twin92_unnamed")),
				-len(kv[1]),
			),
		)
		md = Cs(CS_ARCH_X86, CS_MODE_32)
		image = state["image"]
		base = state["base"]
		batchId = 0
		for ownerCpp, items in rankedUnits:
			for start in range(0, len(items), batchSize):
				if batchId >= emitBatches:
					break
				batchId += 1
				sliceItems = items[start:start + batchSize]
				disasmByAddr = {
					r["address"]: _disassembleCompact(md, image, base, knownFirst, r["_addr"], r["size"])
					for r in sliceItems
				}
				stem = pathlib.Path(ownerCpp).stem
				outFile = batchesDir / f"batch_{batchId:03d}_{stem}.md"
				outFile.write_text(formatBatchMarkdown(batchId, ownerCpp, sliceItems, simIdx.meta, disasmByAddr), encoding="utf-8", newline="\n")
				batchesWritten.append(outFile)
			if batchId >= emitBatches:
				break

	print(f"Wrote {totalFuncs:,} rows -> {tsvPath}")
	print(f"Wrote summary ({totalPairs:,} pairs in {elapsed:.2f}s) -> {summaryPath}")
	if batchesWritten:
		print(f"Wrote {len(batchesWritten)} LLM batch packs -> {outDir / 'batches'}")
	return tsvPath, summaryPath, batchesWritten


def main():
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--out-dir", default=str(ROOT / "local" / "scratch" / "worklist_57k"))
	parser.add_argument("--emit-batches", type=int, default=25)
	parser.add_argument("--batch-size", type=int, default=12)
	parser.add_argument("--twin-threshold", type=float, default=0.92)
	args = parser.parse_args()

	records, state, simIdx, totalPairs, elapsed, knownFirst = scanAllUnannotated(
		version=args.version,
		twinThreshold=args.twin_threshold,
	)
	writeOutputs(
		records, state, simIdx, totalPairs, elapsed, knownFirst,
		outDir=args.out_dir,
		emitBatches=args.emit_batches,
		batchSize=args.batch_size,
	)


if __name__ == "__main__":
	main()
