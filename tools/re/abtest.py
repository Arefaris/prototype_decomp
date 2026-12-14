"""Non-intrusive background A/B test runner: compares original vs relinked prototypeenginef.dll on the same save.

    python tools/re/abtest.py [--copy D:/PrototypeRecomp] [--dll build/PROTOPC_2025/relink_noeq/prototypeenginef.dll]
                              [--out local/scratch/abtest] [--save 0] [--skip-baseline] [--visible]

Runs in the background without stealing focus, mouse, or keyboard (by pushing the window off-screen with
WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW and driving input strictly through the d3d9.dll DirectInput hook and Lua IPC).
Writes the combined behavioral comparison and memdiff report to <out>/report.txt.
"""

import argparse
import ctypes
import ctypes.wintypes as wt
import math
import os
import pathlib
import subprocess
import sys
import threading
import time

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "re"))
import memdiff  # noqa: E402

GWL_EXSTYLE = -20
WS_EX_TOOLWINDOW = 0x00000080
WS_EX_NOACTIVATE = 0x08000000
HWND_BOTTOM = wt.HWND(1)
SWP_NOSIZE = 0x0001
SWP_NOACTIVATE = 0x0010
SWP_NOOWNERZORDER = 0x0200
OFFSCREEN_XY = -30000


def hideGameWindow(hwnd):
	"""Move `hwnd` off-screen at the bottom of Z-order without activating or minimizing (keeps D3D9 rendering)."""
	user32 = ctypes.windll.user32
	style = user32.GetWindowLongW(hwnd, GWL_EXSTYLE)
	wanted = style | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE
	if style != wanted:
		user32.SetWindowLongW(hwnd, GWL_EXSTYLE, wanted)
	user32.SetWindowPos(hwnd, HWND_BOTTOM, OFFSCREEN_XY, OFFSCREEN_XY, 0, 0,
		SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER)


class WindowHider:
	"""Background thread keeping the game window off-screen and non-activating during a test run."""

	def __init__(self, enabled=True):
		self.enabled = enabled
		self._stop = threading.Event()
		self._thread = None

	def __enter__(self):
		if self.enabled:
			self._thread = threading.Thread(target=self._loop, daemon=True)
			self._thread.start()
		return self

	def __exit__(self, *_):
		self._stop.set()
		if self._thread is not None:
			self._thread.join(timeout=2.0)

	def _loop(self):
		import keys
		user32 = ctypes.windll.user32
		rect = wt.RECT()
		while not self._stop.is_set():
			try:
				hwnd = keys.game_window()
				if hwnd and user32.GetWindowRect(hwnd, ctypes.byref(rect)):
					if rect.left != OFFSCREEN_XY or rect.top != OFFSCREEN_XY:
						hideGameWindow(hwnd)
			except Exception:
				pass
			self._stop.wait(0.02)


class ProxyIniGuard:
	"""Temporarily sets [proxy] windowed=1, keepActive=1, background=1 in opprobe_d3d9.ini and restores afterwards."""

	def __init__(self, copyDir, enabled=True):
		self.iniPath = pathlib.Path(copyDir) / "opprobe_d3d9.ini"
		self.enabled = enabled
		self._previous = None

	def __enter__(self):
		if self.enabled:
			self._previous = self.iniPath.read_bytes() if self.iniPath.exists() else None
			self.iniPath.write_text("[proxy]\nwindowed=1\nkeepActive=1\nbackground=1\n", encoding="utf-8")
		return self

	def __exit__(self, *_):
		if self.enabled:
			if self._previous is not None:
				self.iniPath.write_bytes(self._previous)
			else:
				self.iniPath.unlink(missing_ok=True)


def captureFailureShot(copyDir, outPath, timeout=2.5):
	"""Requests a diagnostic screenshot via opprobe_shot.request if the game is running."""
	import gamectl
	if gamectl.running() is None:
		return False
	outPath = pathlib.Path(outPath)
	outPath.parent.mkdir(parents=True, exist_ok=True)
	outPath.unlink(missing_ok=True)
	reqPath = pathlib.Path(copyDir) / "opprobe_shot.request"
	reqPath.write_text(str(outPath) + "\n", encoding="utf-8")
	deadline = time.time() + timeout
	while time.time() < deadline:
		if outPath.exists() and not reqPath.exists():
			return True
		time.sleep(0.05)
	reqPath.unlink(missing_ok=True)
	return outPath.exists()


def swapDll(copyDir, dllPath, isOriginal):
	cmd = [sys.executable, str(ROOT / "tools" / "re" / "testcopy.py"), "--copy", str(copyDir)]
	cmd += ["--original"] if isOriginal else ["--dll", str(dllPath)]
	subprocess.run(cmd, check=True)


def runOnce(label, dllPath, isOriginal, args, outDir):
	os.environ["OP_ORIGINAL_DIR"] = str(args.copy)
	os.environ["OP_BACKGROUND"] = "0" if args.visible else "1"
	import gamectl

	began = time.time()
	gamectl.stop()
	swapDll(args.copy, dllPath, isOriginal)
	with ProxyIniGuard(args.copy, enabled=not args.visible), WindowHider(enabled=not args.visible):
		try:
			gamectl.launch(args.save)
			gamectl.quiet()
			gamectl.hour(12.0, freeze=True)
			gamectl.teleport(300.0, 30.0, -400.0, 0.0)

			# 1. Drift check (no input for 4 s)
			pos0, yaw0 = gamectl.where()
			time.sleep(4.0)
			pos1, yaw1 = gamectl.where()
			driftM = math.hypot(pos1[0] - pos0[0], pos1[2] - pos0[2])

			# 2. Walk forward (1 s)
			gamectl.press("w:1.0,:0.5", wait=True)
			posWalk, yawWalk = gamectl.where()
			walkM = math.hypot(posWalk[0] - pos1[0], posWalk[2] - pos1[2])

			# 3. Charged jump (hold space 0.8 s, track peak height)
			yBefore = posWalk[1]
			maxJumpY = 0.0
			gamectl.press("space:0.8", wait=False)
			for _ in range(18):
				time.sleep(0.1)
				p, _ = gamectl.where()
				maxJumpY = max(maxJumpY, p[1] - yBefore)
			time.sleep(0.5)

			# 4. Attack & power switch
			gamectl.press("lmb:0.3,:0.6,f2:0.2,:0.4,f1:0.2,:0.4", wait=True)
			posFinal, yawFinal = gamectl.where()

			# 5. Memory snapshot
			snapArgs = ["snapshot", str(outDir / label), "--copy", str(args.copy), "--version", args.version]
			mapPath = pathlib.Path(dllPath).with_suffix(".map")
			if not isOriginal and mapPath.exists():
				snapArgs += ["--relink-map", str(mapPath)]
			memdiff.main(snapArgs)
		except KeyboardInterrupt:
			raise
		except BaseException:
			failShot = outDir / f"fail_{label}.bmp"
			if captureFailureShot(args.copy, failShot):
				print(f"[{label}] failure screenshot saved: {failShot}")
			raise
		finally:
			gamectl.stop()

	return {
		"label": label,
		"driftM": driftM,
		"walkM": walkM,
		"maxJumpY": maxJumpY,
		"pos0": pos0,
		"pos1": pos1,
		"posWalk": posWalk,
		"posFinal": posFinal,
		"yawFinal": yawFinal,
		"elapsed": time.time() - began,
	}


def formatBehavioralSummary(runs):
	"""Return (lines, passed) summarizing behavioral metrics and regressions vs orig1."""
	lines = ["=== Behavioral A/B Summary ==="]
	for r in runs:
		lines.append(
			f"  {r['label']:6s}: drift={r['driftM']:.3f}m, walk={r['walkM']:.3f}m, "
			f"jump={r['maxJumpY']:.3f}m, final=({r['posFinal'][0]:.2f}, {r['posFinal'][1]:.2f}, "
			f"{r['posFinal'][2]:.2f}) yaw={r['yawFinal']:.1f} ({r['elapsed']:.1f}s)"
		)
	orig = next((r for r in runs if r["label"] == "orig1"), None)
	ours = next((r for r in runs if r["label"] == "ours"), None)
	issues = []
	if orig and ours:
		if ours["driftM"] > 0.5:
			issues.append(f"DRIFT: ours moved {ours['driftM']:.3f}m without input (orig1 {orig['driftM']:.3f}m)")
		if abs(ours["walkM"] - orig["walkM"]) > 1.5:
			issues.append(f"WALK: ours={ours['walkM']:.3f}m vs orig1={orig['walkM']:.3f}m")
		if abs(ours["maxJumpY"] - orig["maxJumpY"]) > 1.0:
			issues.append(f"JUMP: ours={ours['maxJumpY']:.3f}m vs orig1={orig['maxJumpY']:.3f}m")
	if issues:
		lines.append("BEHAVIORAL REGRESSIONS:")
		lines.extend("  " + item for item in issues)
		return lines, False
	lines.append("BEHAVIORAL CHECK: PASS")
	return lines, True


def main(argv=None):
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("--copy", default=r"D:\PrototypeRecomp")
	parser.add_argument("--dll", default=str(ROOT / "build" / "PROTOPC_2025" / "relink_noeq" / "prototypeenginef.dll"))
	parser.add_argument("--out", default=str(ROOT / "local" / "scratch" / "abtest"))
	parser.add_argument("--save", type=int, default=0)
	parser.add_argument("--skip-baseline", action="store_true")
	parser.add_argument("--visible", action="store_true")
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--top", type=int, default=60)
	args = parser.parse_args(argv)

	outDir = pathlib.Path(args.out)
	outDir.mkdir(parents=True, exist_ok=True)
	dllPath = pathlib.Path(args.dll)
	runs = []
	try:
		runs.append(runOnce("orig1", dllPath, True, args, outDir))
		if not args.skip_baseline:
			runs.append(runOnce("orig2", dllPath, True, args, outDir))
		runs.append(runOnce("ours", dllPath, False, args, outDir))
	finally:
		swapDll(args.copy, dllPath, False)

	summaryLines, _ = formatBehavioralSummary(runs)
	baseline = None if args.skip_baseline else str(outDir / "orig2")
	relinkJson = dllPath.parent / "relink.json"
	diffLines = memdiff.formatDiffReport(
		outDir / "orig1", outDir / "ours", baseline=baseline,
		version=args.version, relink=str(relinkJson), top=args.top,
	)
	report = "\n".join(summaryLines + ["", "=== Memory Diff (.data/.bss) ==="] + diffLines) + "\n"
	(outDir / "report.txt").write_text(report, encoding="utf-8")
	print(report)
	print(f"Report written to {outDir / 'report.txt'}")


if __name__ == "__main__":
	main()
