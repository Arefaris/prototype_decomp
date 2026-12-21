"""Vectorized opcode/CFG similarity index and billion-pair twin search over matched functions in src/.

	python tools/simindex.py --build [--version PROTOPC_2025]
	python tools/simindex.py --query 0xADDRESS [--top-k 5]
	python tools/simindex.py --find-twins [--min-sim 0.85] [--min-size 16] [--max-size 512]
	                                      [--named-only] [--limit 50] [--out local/scratch/simindex_twins.json]

Extracts deterministic L2-normalized 512-dim float32 feature vectors (structural ratios + hashed mnemonic unigrams
and bigrams) for every matched `.cpp` function body in src/, stores the index under local/scratch/, and uses numpy
BLAS matrix multiplication (Q @ M.T) to compare all remaining unannotated functions against all matched functions
in seconds (billions of pairwise comparisons). Used by tools/gpudecomp.py for engine-native RAG retrieval.
"""

import argparse
import csv
import json
import math
import pathlib
import re
import sys
import time
import zlib

import numpy as np
import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import autopermute  # noqa: E402
import objcmp  # noqa: E402
import unitcheck  # noqa: E402

DIM = 512
SCALAR_SLOTS = 16
UNIGRAM_START = 16
UNIGRAM_BUCKETS = 256
BIGRAM_START = 272
BIGRAM_BUCKETS = 240

CACHE_DIR = ROOT / "local" / "scratch"
VECS_FILE = "simindex_vecs.npy"
META_FILE = "simindex_meta.json"

_FUNC_LINE_RE = re.compile(r"//\s*FUNCTION:\s*ENGINE\s+(0x[0-9A-Fa-f]+)", re.IGNORECASE)
_STATUS_LINE_RE = re.compile(r"^\s*//\s*(NONMATCHING|EQUIVALENT)\b", re.IGNORECASE)


def _hashBucket(token, numBuckets):
	h = zlib.crc32(token.encode("utf-8")) & 0xFFFFFFFF
	bucket = h % numBuckets
	sign = 1.0 if ((h >> 31) & 1) == 0 else -1.0
	return bucket, sign


def extractFeatures(rawBytes, address=0, md=None):
	"""Return L2-normalized 512-dim float32 feature vector for x86-32 machine code bytes."""
	if md is None:
		md = Cs(CS_ARCH_X86, CS_MODE_32)
	vec = np.zeros(DIM, dtype=np.float32)
	rawLen = len(rawBytes)
	if rawLen == 0:
		return vec
	insns = list(md.disasm(bytes(rawBytes), address))
	n = len(insns)
	if n == 0:
		return vec

	invN = 1.0 / n
	nCall = nJmp = nMov = nFloat = nCmp = nStack = nEsp = nEcx = nRetImm = 0
	mnems = []
	for insn in insns:
		m = insn.mnemonic
		op = insn.op_str
		mnems.append(m)
		if m == "call":
			nCall += 1
		elif m.startswith("j"):
			nJmp += 1
		elif m in ("mov", "movzx", "movsx", "lea"):
			nMov += 1
		elif m.startswith(("fld", "fst", "fadd", "fsub", "fmul", "fdiv", "fcomp")) or "ss" in m or "sd" in m or "ps" in m:
			nFloat += 1
		elif m in ("cmp", "test"):
			nCmp += 1
		elif m in ("push", "pop"):
			nStack += 1
		if "esp" in op:
			nEsp += 1
		if "ecx" in op:
			nEcx += 1
		if m == "ret" and op:
			nRetImm += 1

	vec[0] = math.log2(rawLen + 1.0) * 0.25
	vec[1] = math.log2(n + 1.0) * 0.25
	vec[2] = nCall * invN
	vec[3] = nJmp * invN
	vec[4] = nMov * invN
	vec[5] = nFloat * invN
	vec[6] = nCmp * invN
	vec[7] = nStack * invN
	vec[8] = nEsp * invN
	vec[9] = nEcx * invN
	vec[10] = 1.0 if nRetImm > 0 else 0.0
	vec[11] = (rawLen / max(n, 1)) * 0.25

	for m in mnems:
		b, s = _hashBucket(m, UNIGRAM_BUCKETS)
		vec[UNIGRAM_START + b] += s
	for i in range(n - 1):
		b, s = _hashBucket(mnems[i] + ">" + mnems[i + 1], BIGRAM_BUCKETS)
		vec[BIGRAM_START + b] += s

	# Sublinear scaling on hashed counts so dominant `mov` doesn't drown rare opcodes
	counts = vec[SCALAR_SLOTS:]
	vec[SCALAR_SLOTS:] = np.sign(counts) * np.sqrt(np.abs(counts))

	norm = float(np.linalg.norm(vec))
	if norm > 0.0:
		vec /= norm
	return vec


def scanSourceBodies(text, relPath):
	"""Linearly extract all matched function bodies in one .cpp file (skips NONMATCHING/EQUIVALENT and kept copies)."""
	out = []
	n = len(text)
	for m in _FUNC_LINE_RE.finditer(text):
		addr = int(m.group(1), 16)
		nl = text.find("\n", m.end())
		if nl == -1:
			continue
		pos = nl + 1
		skip = False
		while pos < n:
			lineEnd = text.find("\n", pos)
			if lineEnd == -1:
				lineEnd = n
			line = text[pos:lineEnd]
			stripped = line.strip()
			if stripped == "":
				pos = lineEnd + 1
				continue
			if stripped.startswith("//"):
				if _STATUS_LINE_RE.match(line):
					skip = True
					break
				if _FUNC_LINE_RE.search(line):
					skip = True
					break
				pos = lineEnd + 1
				continue
			if stripped.startswith("#"):
				pos = lineEnd + 1
				continue
			break
		if skip or pos >= n:
			continue
		# Find '{' before ';' at paren depth 0, limited to 400 chars for speed
		limit = min(n, pos + 600)
		paren = 0
		bodyOpen = -1
		for i, ch in autopermute.scanForwardCode(text, pos, limit):
			if ch == "(":
				paren += 1
			elif ch == ")":
				paren -= 1
			elif paren == 0 and ch == "{":
				bodyOpen = i
				break
			elif paren == 0 and ch == ";":
				break
		if bodyOpen == -1:
			continue
		bodyClose = autopermute.findMatching(text, bodyOpen, "{", "}")
		if bodyClose == -1:
			continue
		sig = text[pos:bodyOpen].strip()
		body = text[bodyOpen:bodyClose + 1]
		if len(body) > 4000:
			body = body[:4000] + "\n/* ... truncated ... */\n}"
		out.append({"addr": addr, "src": relPath, "sig": sig, "body": body})
	return out


class SimIndex:
	def __init__(self, vecs, meta):
		self.vecs = vecs
		self.meta = meta
		self.sizes = np.array([m.get("size", 0) for m in meta], dtype=np.float32)

	@classmethod
	def load(cls, cacheDir=CACHE_DIR):
		cacheDir = pathlib.Path(cacheDir)
		vecsPath = cacheDir / VECS_FILE
		metaPath = cacheDir / META_FILE
		if not vecsPath.exists() or not metaPath.exists():
			raise FileNotFoundError(f"simindex not built at {cacheDir}; run: python tools/simindex.py --build")
		vecs = np.load(str(vecsPath))
		meta = json.loads(metaPath.read_text(encoding="utf-8"))
		return cls(vecs, meta)

	def save(self, cacheDir=CACHE_DIR):
		cacheDir = pathlib.Path(cacheDir)
		cacheDir.mkdir(parents=True, exist_ok=True)
		np.save(str(cacheDir / VECS_FILE), self.vecs)
		(cacheDir / META_FILE).write_text(json.dumps(self.meta), encoding="utf-8")

	def queryVector(self, qvec, qSize, topK=5, excludeAddr=None):
		if len(self.meta) == 0:
			return []
		cos = self.vecs @ qvec
		if qSize > 0:
			denom = np.maximum(self.sizes, float(qSize))
			numer = np.minimum(self.sizes, float(qSize))
			szRatio = np.where(denom > 0, numer / denom, 0.0)
			scores = 0.85 * cos + 0.15 * szRatio
		else:
			scores = cos
		k = min(topK + (1 if excludeAddr is not None else 0), len(scores))
		idx = np.argpartition(-scores, k - 1)[:k]
		idx = idx[np.argsort(-scores[idx])]
		results = []
		for i in idx:
			m = self.meta[int(i)]
			if excludeAddr is not None and m["addr"] == excludeAddr:
				continue
			results.append({
				"score": float(scores[i]),
				"cos": float(cos[i]),
				"addr": m["addr"],
				"size": m["size"],
				"src": m["src"],
				"sym": m.get("sym", ""),
				"sig": m["sig"],
				"body": m["body"],
			})
			if len(results) >= topK:
				break
		return results

	def query(self, rawBytes, address=0, topK=5, excludeAddr=None, md=None):
		qvec = extractFeatures(rawBytes, address, md=md)
		return self.queryVector(qvec, len(rawBytes), topK=topK, excludeAddr=excludeAddr)


def buildIndex(version="PROTOPC_2025", cacheDir=CACHE_DIR):
	t0 = time.time()
	pe = pefile.PE(str(ROOT / "orig" / version / "prototypeenginef.dll"), fast_load=True)
	image = pe.get_memory_mapped_image()
	base = pe.OPTIONAL_HEADER.ImageBase

	sizes = {}
	with (ROOT / "config" / version / "functions.tsv").open(encoding="utf-8") as f:
		for r in csv.DictReader(f, delimiter="\t"):
			sizes[int(r["address"], 16)] = int(r["size"])
	byAddr = {}
	for n, a in objcmp.loadSymbols(version).items():
		byAddr.setdefault(a, n)

	md = Cs(CS_ARCH_X86, CS_MODE_32)
	vecs = []
	meta = []
	seen = set()
	srcRoot = ROOT / "src"
	for src in sorted(srcRoot.rglob("*.cpp")):
		rel = src.relative_to(ROOT).as_posix()
		text = src.read_text(encoding="utf-8", errors="replace")
		for item in scanSourceBodies(text, rel):
			addr = item["addr"]
			if addr in seen:
				continue
			sz = sizes.get(addr, 0)
			if sz <= 0:
				continue
			off = addr - base
			if not (0 <= off <= len(image) - sz):
				continue
			seen.add(addr)
			vec = extractFeatures(image[off:off + sz], addr, md=md)
			vecs.append(vec)
			meta.append({
				"addr": addr,
				"size": sz,
				"src": rel,
				"sym": byAddr.get(addr, ""),
				"sig": item["sig"],
				"body": item["body"],
			})
	mat = np.vstack(vecs).astype(np.float32) if vecs else np.zeros((0, DIM), dtype=np.float32)
	index = SimIndex(mat, meta)
	index.save(cacheDir)
	elapsed = time.time() - t0
	print(f"Built simindex: {len(meta)} matched .cpp function bodies in {elapsed:.2f}s -> {cacheDir}")
	return index


def findTwins(index, version="PROTOPC_2025", minSim=0.88, minSize=20, maxSize=512, namedOnly=False, limit=50, outPath=None):
	t0 = time.time()
	pe = pefile.PE(str(ROOT / "orig" / version / "prototypeenginef.dll"), fast_load=True)
	image = pe.get_memory_mapped_image()
	base = pe.OPTIONAL_HEADER.ImageBase

	annotated = set()
	for src in (ROOT / "src").rglob("*.cpp"):
		for a, st in unitcheck.annotations(src):
			if st != "nonmatching":
				annotated.add(a)
	byAddr = {}
	for n, a in objcmp.loadSymbols(version).items():
		byAddr.setdefault(a, n)

	queries = []
	with (ROOT / "config" / version / "functions.tsv").open(encoding="utf-8") as f:
		for r in csv.DictReader(f, delimiter="\t"):
			a = int(r["address"], 16)
			sz = int(r["size"])
			if a in annotated or sz < minSize or sz > maxSize:
				continue
			if namedOnly and a not in byAddr:
				continue
			off = a - base
			if 0 <= off <= len(image) - sz:
				queries.append((a, sz, off))

	md = Cs(CS_ARCH_X86, CS_MODE_32)
	twins = []
	totalPairs = 0
	batchSize = 1024
	matT = index.vecs.T
	idxSizes = index.sizes
	for start in range(0, len(queries), batchSize):
		batch = queries[start:start + batchSize]
		qMat = np.vstack([extractFeatures(image[off:off + sz], a, md=md) for a, sz, off in batch])
		cosMat = qMat @ matT
		totalPairs += cosMat.shape[0] * cosMat.shape[1]
		bestCols = np.argmax(cosMat, axis=1)
		for rowIdx, (a, sz, _) in enumerate(batch):
			col = int(bestCols[rowIdx])
			cosVal = float(cosMat[rowIdx, col])
			if cosVal < minSim:
				continue
			m = index.meta[col]
			denom = max(float(sz), float(idxSizes[col]), 1.0)
			szRatio = min(float(sz), float(idxSizes[col])) / denom
			score = 0.85 * cosVal + 0.15 * szRatio
			if score >= minSim:
				twins.append({
					"score": round(score, 4),
					"cos": round(cosVal, 4),
					"addr": f"0x{a:08X}",
					"size": sz,
					"sym": byAddr.get(a, ""),
					"twinAddr": f"0x{m['addr']:08X}",
					"twinSize": m["size"],
					"twinSrc": m["src"],
					"twinSym": m.get("sym", ""),
				})

	twins.sort(key=lambda t: (-t["score"], -t["size"]))
	elapsed = time.time() - t0
	print(f"Compared {len(queries)} unannotated x {len(index.meta)} matched = {totalPairs:,} pairs in {elapsed:.2f}s")
	print(f"Found {len(twins)} twin candidates with sim >= {minSim:.2f} ({minSize}..{maxSize}B):")
	for t in twins[:limit]:
		label = t["sym"] or "(unnamed)"
		print(f"  {t['score']:.3f}  {t['addr']} ({t['size']:3d}B) {label[:38]:38s}  ~=  {t['twinAddr']} ({t['twinSize']:3d}B) {t['twinSrc']}")
	if outPath:
		p = pathlib.Path(outPath)
		p.parent.mkdir(parents=True, exist_ok=True)
		p.write_text(json.dumps({"pairs": totalPairs, "elapsed": elapsed, "minSim": minSim, "twins": twins[:2000]}, indent=2), encoding="utf-8", newline="\n")
		print(f"Wrote {p}")
	return twins


def main():
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--build", action="store_true")
	parser.add_argument("--query")
	parser.add_argument("--top-k", type=int, default=5)
	parser.add_argument("--find-twins", action="store_true")
	parser.add_argument("--min-sim", type=float, default=0.88)
	parser.add_argument("--min-size", type=int, default=20)
	parser.add_argument("--max-size", type=int, default=512)
	parser.add_argument("--named-only", action="store_true")
	parser.add_argument("--limit", type=int, default=50)
	parser.add_argument("--out")
	args = parser.parse_args()

	if args.build:
		buildIndex(args.version)
		return
	index = SimIndex.load()
	if args.query:
		addr = int(args.query, 16)
		pe = pefile.PE(str(ROOT / "orig" / args.version / "prototypeenginef.dll"), fast_load=True)
		image = pe.get_memory_mapped_image()
		base = pe.OPTIONAL_HEADER.ImageBase
		sz = 0
		with (ROOT / "config" / args.version / "functions.tsv").open(encoding="utf-8") as f:
			for r in csv.DictReader(f, delimiter="\t"):
				if int(r["address"], 16) == addr:
					sz = int(r["size"])
					break
		if sz == 0:
			sys.exit(f"Address 0x{addr:08X} not found in functions.tsv")
		hits = index.query(image[addr - base:addr - base + sz], addr, topK=args.top_k, excludeAddr=addr)
		print(f"Top {len(hits)} matched twins for 0x{addr:08X} ({sz}B):")
		for h in hits:
			print(f"  {h['score']:.3f} (cos={h['cos']:.3f})  0x{h['addr']:08X} ({h['size']:3d}B)  {h['src']}  {h['sym'] or h['sig'][:50]}")
		return
	if args.find_twins:
		findTwins(index, args.version, minSim=args.min_sim, minSize=args.min_size, maxSize=args.max_size, namedOnly=args.named_only, limit=args.limit, outPath=args.out)
		return
	parser.error("specify --build, --query 0xADDR, or --find-twins")


if __name__ == "__main__":
	main()
