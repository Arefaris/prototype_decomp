"""A/B memory snapshot and diff tool for comparing original vs relinked prototypeenginef.dll .data/.bss state.

    python tools/re/memdiff.py snapshot OUT_PREFIX [--copy DIR] [--version PROTOPC_2025] [--quiet] [--hour H] [--keys SCRIPT]
    python tools/re/memdiff.py diff ORIG_PREFIX OURS_PREFIX [--baseline ORIG2_PREFIX] [--version PROTOPC_2025] [--relink JSON] [--top 50]

Snapshots read the engine .data/.bss region via ReadProcessMemory (and optional gamectl Lua telemetry) into
<prefix>.bin + <prefix>.json. `diff` masks out naturally varying bytes via --baseline and maps differing ranges
back to symbols.txt and relink.json ([ours] vs [engine]).
"""

import argparse
import bisect
import ctypes
import json
import os
import pathlib
import re
import struct
import sys
import time

import pefile

ROOT = pathlib.Path(__file__).resolve().parents[2]


def loadSymbolsByAddr(version):
	"""Sorted [(address, name, size_or_none)] for data symbols in symbols.txt."""
	entries = []
	path = ROOT / "config" / version / "symbols.txt"
	for line in path.read_text(encoding="utf-8").splitlines():
		match = re.match(r"\s*(\S+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;\s*data\b(?:\s+size:(0x[0-9A-Fa-f]+|\d+))?", line)
		if match:
			name = match.group(1)
			addr = int(match.group(2), 16)
			size = int(match.group(3), 0) if match.group(3) else None
			entries.append((addr, name, size))
	entries.sort()
	return entries


def nearestSymbol(va, symbolsByAddr, symbolStarts):
	"""Return (name, symAddr, offset) for the nearest preceding symbol at or before `va`, or None."""
	k = bisect.bisect_right(symbolStarts, va) - 1
	if k < 0:
		return None
	symAddr, name, _ = symbolsByAddr[k]
	return name, symAddr, va - symAddr


def diffMemory(origBytes, oursBytes, dataStart, symbolsByAddr, replacedAddrs=None, baselineBytes=None):
	"""Compare `origBytes` vs `oursBytes` (optionally masking out bytes where `origBytes != baselineBytes`).
	Returns (totalDiffBytes, maskedBytes, ranges) where each range is
	(startVa, length, origSlice, oursSlice, symName, symAddr, symOffset, isOurs)."""
	n = min(len(origBytes), len(oursBytes))
	if baselineBytes is not None:
		n = min(n, len(baselineBytes))
	diffOffsets = []
	masked = 0
	for i in range(n):
		if origBytes[i] != oursBytes[i]:
			if baselineBytes is not None and origBytes[i] != baselineBytes[i]:
				masked += 1
				continue
			diffOffsets.append(i)
	if not diffOffsets:
		return 0, masked, []
	groups = []
	start = prev = diffOffsets[0]
	for off in diffOffsets[1:]:
		if off - prev <= 3 and (off // 4) == (prev // 4):
			prev = off
		elif off == prev + 1:
			prev = off
		else:
			groups.append((start, prev + 1))
			start = prev = off
	groups.append((start, prev + 1))
	symbolStarts = [entry[0] for entry in symbolsByAddr]
	replaced = replacedAddrs or set()
	ranges = []
	for s, e in groups:
		va = dataStart + s
		sym = nearestSymbol(va, symbolsByAddr, symbolStarts)
		if sym is not None:
			symName, symAddr, symOff = sym
			isOurs = symAddr in replaced
		else:
			symName, symAddr, symOff, isOurs = "(unknown)", 0, 0, False
		ranges.append((va, e - s, origBytes[s:e], oursBytes[s:e], symName, symAddr, symOff, isOurs))
	return len(diffOffsets), masked, ranges


def loadMapAddresses(mapPath):
	"""Parse `prototypeenginef.map` and return {symbolName: liveVa} for data symbols defined outside image.obj."""
	result = {}
	for line in pathlib.Path(mapPath).read_text(encoding="latin-1").splitlines():
		parts = line.split()
		if len(parts) < 4 or ":" not in parts[0] or parts[-1] == "image.obj" or " f " in line:
			continue
		if re.fullmatch(r"[0-9a-fA-F]{8}", parts[2]):
			result[parts[1]] = int(parts[2], 16)
	return result


def overlayReplacedData(buf, dataStart, symbolsByAddr, mapAddrs, readFn):
	"""Overlay live values of replaced globals from their new addresses onto their original .data offsets."""
	dataEnd = dataStart + len(buf)
	count = 0
	for origAddr, name, size in symbolsByAddr:
		if name not in mapAddrs or not (dataStart <= origAddr < dataEnd):
			continue
		sz = min(size or 4, dataEnd - origAddr)
		chunk = readFn(mapAddrs[name], sz)
		if chunk is not None and len(chunk) == sz:
			off = origAddr - dataStart
			buf[off:off + sz] = chunk
			count += 1
	return count


def dataSectionLayout(version):
	"""Return (imageBase, dataRva, dataVirtualSize) of orig/<version>/prototypeenginef.dll."""
	pe = pefile.PE(str(ROOT / "orig" / version / "prototypeenginef.dll"), fast_load=True)
	base = pe.OPTIONAL_HEADER.ImageBase
	dataSec = next(s for s in pe.sections if s.Name.rstrip(b"\0") == b".data")
	return base, dataSec.VirtualAddress, dataSec.Misc_VirtualSize


def readChunks(handle, probeMod, address, size, chunkSize=0x10000):
	"""Read `size` bytes at `address` via ReadProcessMemory in 64 KiB chunks."""
	parts = []
	for off in range(0, size, chunkSize):
		want = min(chunkSize, size - off)
		chunk = probeMod.read(handle, address + off, want)
		if chunk is None or len(chunk) != want:
			raise SystemExit(f"ReadProcessMemory failed at 0x{address + off:08X} ({len(chunk) if chunk else 0}/{want})")
		parts.append(chunk)
	return b"".join(parts)


def snapshot(args):
	if args.copy:
		os.environ["OP_ORIGINAL_DIR"] = args.copy
	sys.path.insert(0, str(ROOT / "tools" / "re"))
	import probe  # noqa: E402
	import gamectl  # noqa: E402

	if args.quiet:
		gamectl.quiet()
	if args.hour is not None:
		gamectl.hour(args.hour, freeze=True)
	if args.keys:
		gamectl.press(args.keys, wait=True)

	telemetry = {}
	try:
		pos, yaw = gamectl.where()
		telemetry["position"] = list(pos)
		telemetry["yaw"] = yaw
		telemetry["hudLoaded"] = gamectl.luaValue("return fe_GetHudLoaded()")
		telemetry["hour"] = gamectl.luaValue("return tod_GetTimeOfDay()")
	except Exception as exc:
		telemetry["error"] = str(exc)

	base, dataRva, dataSize = dataSectionLayout(args.version)
	handle = probe.openProcess(write=False)
	overlaid = 0
	try:
		raw = readChunks(handle, probe, base + dataRva, dataSize)
		if args.relink_map and pathlib.Path(args.relink_map).exists():
			buf = bytearray(raw)
			mapAddrs = loadMapAddresses(args.relink_map)
			symbolsByAddr = loadSymbolsByAddr(args.version)
			overlaid = overlayReplacedData(buf, base + dataRva, symbolsByAddr, mapAddrs,
				lambda va, sz: probe.read(handle, va, sz))
			raw = bytes(buf)
	finally:
		probe.kernel32.CloseHandle(handle)

	outPrefix = pathlib.Path(args.out_prefix)
	outPrefix.parent.mkdir(parents=True, exist_ok=True)
	outPrefix.with_suffix(".bin").write_bytes(raw)
	meta = {
		"base": base,
		"dataRva": dataRva,
		"dataSize": dataSize,
		"version": args.version,
		"copy": str(probe.GAME_DIR),
		"timestamp": time.strftime("%Y-%m-%d %H:%M:%S"),
		"overlaidSymbols": overlaid,
		"telemetry": telemetry,
	}
	outPrefix.with_suffix(".json").write_text(json.dumps(meta, indent=2), encoding="utf-8")
	print(f"snapshot: {outPrefix.with_suffix('.bin')} ({len(raw)} bytes, overlaid={overlaid}), telemetry={telemetry}")


def formatSlice(raw):
	hexStr = raw[:16].hex() + ("..." if len(raw) > 16 else "")
	if len(raw) == 4:
		u32 = struct.unpack_from("<I", raw, 0)[0]
		f32 = struct.unpack_from("<f", raw, 0)[0]
		return f"{hexStr} (u32=0x{u32:08X} f={f32:.4g})"
	return hexStr


def formatDiffReport(origPrefix, oursPrefix, baseline=None, version="PROTOPC_2025", relink=None, top=50):
	"""Compare saved snapshots and return formatted diff lines."""
	origPrefix = pathlib.Path(origPrefix)
	oursPrefix = pathlib.Path(oursPrefix)
	origBytes = origPrefix.with_suffix(".bin").read_bytes()
	oursBytes = oursPrefix.with_suffix(".bin").read_bytes()
	origMeta = json.loads(origPrefix.with_suffix(".json").read_text(encoding="utf-8"))
	oursMeta = json.loads(oursPrefix.with_suffix(".json").read_text(encoding="utf-8"))
	baselineBytes = pathlib.Path(baseline).with_suffix(".bin").read_bytes() if baseline else None

	dataStart = origMeta["base"] + origMeta["dataRva"]
	symbolsByAddr = loadSymbolsByAddr(version)
	replacedAddrs = set()
	relinkPath = pathlib.Path(relink) if relink else ROOT / "build" / version / "relink" / "relink.json"
	if relinkPath.exists():
		report = json.loads(relinkPath.read_text(encoding="utf-8"))
		replacedAddrs = set(report.get("replaced", {}).values())

	totalDiff, masked, ranges = diffMemory(origBytes, oursBytes, dataStart, symbolsByAddr, replacedAddrs, baselineBytes)
	lines = [f"diff: {totalDiff} differing bytes across {len(ranges)} ranges (masked {masked} baseline-noise bytes)"]
	if origMeta.get("telemetry") != oursMeta.get("telemetry"):
		lines.append(f"  telemetry orig: {origMeta.get('telemetry')}")
		lines.append(f"  telemetry ours: {oursMeta.get('telemetry')}")
	for va, length, oSlice, uSlice, symName, symAddr, symOff, isOurs in ranges[:top]:
		tag = "[ours]" if isOurs else "[engine]"
		lines.append(f"  0x{va:08X} (+0x{length:X}) {tag:8s} {symName}+0x{symOff:X}: "
			f"orig={formatSlice(oSlice)} vs ours={formatSlice(uSlice)}")
	return lines


def diffCommand(args):
	for line in formatDiffReport(args.orig_prefix, args.ours_prefix, args.baseline, args.version, args.relink, args.top):
		print(line)


def main(argv=None):
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	sub = parser.add_subparsers(dest="cmd", required=True)

	pSnap = sub.add_parser("snapshot", help="Capture .data/.bss memory and telemetry from a running game")
	pSnap.add_argument("out_prefix")
	pSnap.add_argument("--copy", help="Game folder (sets OP_ORIGINAL_DIR)")
	pSnap.add_argument("--version", default="PROTOPC_2025")
	pSnap.add_argument("--quiet", action="store_true")
	pSnap.add_argument("--hour", type=float)
	pSnap.add_argument("--keys")
	pSnap.add_argument("--relink-map", help="Optional prototypeenginef.map to overlay replaced globals")

	pDiff = sub.add_parser("diff", help="Compare two snapshots with optional baseline noise masking")
	pDiff.add_argument("orig_prefix")
	pDiff.add_argument("ours_prefix")
	pDiff.add_argument("--baseline")
	pDiff.add_argument("--version", default="PROTOPC_2025")
	pDiff.add_argument("--relink")
	pDiff.add_argument("--top", type=int, default=50)

	args = parser.parse_args(argv)
	if args.cmd == "snapshot":
		snapshot(args)
	else:
		diffCommand(args)


if __name__ == "__main__":
	main()
