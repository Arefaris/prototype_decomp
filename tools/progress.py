"""Progress of the decompilation over the whole engine DLL.

    python tools/progress.py [--version PROTOPC_2025] [--markdown docs/progress.md] [--svg docs/progress.svg] [--readme README.md]

Numerator: functions objdiff reports as 100 % matching (build/<VERSION>/report.json, `ninja report`), mapped to
addresses through symbols.txt, except those annotated EQUIVALENT. Denominator: every function of the original (config/<VERSION>/functions.tsv), by
count and by bytes.

The numerator is split by where the matched code comes from: a body written out in a .cpp, an instance the compiler
stamped from one of our templates, an inline member defined in a header, or a function nobody can write at all (the
compiler-made `??_G`/`??_E` deleting destructors). The last three carry a bare annotation with no definition beside
it, so counting them together with hand-written bodies hides what the number is made of.
"""

import argparse
import collections
import csv
import datetime
import json
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "delink"))
import relink  # noqa: E402


def keptCopyAddresses():
	"""Annotated addresses whose annotation carries no definition: the compiler-made or header-defined copies a unit
	emits (the `gjk.cpp` pattern, a block of bare annotations). An annotation is one of those when the next line that
	is neither blank nor a comment is another annotation or the end of the file."""
	kept = set()
	for source in sorted((ROOT / "src").rglob("*.cpp")) + sorted((ROOT / "src").rglob("*.h")):
		lines = source.read_text(encoding="utf-8", errors="replace").splitlines()
		for i, line in enumerate(lines):
			match = re.search(r"//\s*FUNCTION:\s*ENGINE\s+(0x[0-9A-Fa-f]+)", line)
			if not match:
				continue
			for following in lines[i + 1:]:
				text = following.strip()
				if not text:
					continue
				if re.search(r"//\s*FUNCTION:\s*ENGINE", following):
					kept.add(int(match.group(1), 16))
				elif text.startswith("//"):
					continue  # EQUIVALENT / NONMATCHING / an ordinary remark above the definition
				break
			else:
				kept.add(int(match.group(1), 16))  # the last annotation of the file, with nothing after it
	return kept


def keptCopyKind(names):
	"""Why a matched function has no definition of ours, from its mangled names. A compiler-made deleting destructor
	wins over the template test: `??_G?$RefPtr@...` is both, and "nobody can write it" is the stronger statement."""
	if any(n.startswith("??_G") or n.startswith("??_E") for n in names):
		return "compiler"
	if any("?$" in n for n in names):
		return "template"
	return "header"


ORIGINS = [
	("written", "body written in a .cpp", "Written out in a `.cpp`"),
	("template", "instance of one of our templates", "Instance of one of our templates"),
	("header", "inline member defined in a header", "Inline member defined in a header"),
	("compiler", "compiler-made (??_G / ??_E)", "Compiler-made (`??_G` / `??_E`)"),
]


def main():
	parser = argparse.ArgumentParser()
	parser.add_argument("--version", default="PROTOPC_2025")
	parser.add_argument("--markdown")
	parser.add_argument("--svg", help="progress bar image, e.g. docs/progress.svg")
	parser.add_argument("--readme", help="README whose progress block to update")
	args = parser.parse_args()
	config = ROOT / "config" / args.version
	sizes = {}
	with open(config / "functions.tsv", encoding="utf-8") as f:
		for row in csv.DictReader(f, delimiter="\t"):
			sizes[int(row["address"], 16)] = int(row["size"])
	symbols = relink.loadSymbols(args.version)
	report = json.loads((ROOT / "build" / args.version / "report.json").read_text(encoding="utf-8"))
	matched = {}
	perModule = collections.defaultdict(lambda: [0, 0])
	# objdiff takes relocations as wildcards: an EQUIVALENT function that calls another identical copy of a helper
	# than the engine's reads 100 %, but it is not a match
	equivalent = relink.equivalentAddresses()
	for unit in report["units"]:
		module = unit["name"].split("/")[1]
		for function in unit.get("functions", []):
			address = symbols.get(function["name"])
			if address is None or address in equivalent or function.get("fuzzy_match_percent", 0) < 100.0:
				continue
			size = sizes.get(address, int(function["size"]))
			matched[address] = size
			perModule[module][0] += 1
			perModule[module][1] += size
	totalBytes = sum(sizes.values())
	doneBytes = sum(matched.values())
	kept = keptCopyAddresses() & set(matched)
	namesByAddress = collections.defaultdict(list)
	for name, address in symbols.items():
		namesByAddress[address].append(name)
	origin = collections.defaultdict(lambda: [0, 0])
	for address, size in matched.items():
		key = keptCopyKind(namesByAddress.get(address, [])) if address in kept else "written"
		origin[key][0] += 1
		origin[key][1] += size
	lines = [
		f"Functions: {len(matched)} / {len(sizes)} ({100.0 * len(matched) / len(sizes):.3f} %)",
		f"Code:      {doneBytes} / {totalBytes} bytes ({100.0 * doneBytes / totalBytes:.3f} %)",
	]
	for key, label, _ in ORIGINS:
		count, size = origin[key]
		lines.append(f"  {label:34s} {count:6d} functions {size:9d} bytes"
			f"  ({100.0 * count / len(matched):.1f} % of matched)")
	lines.append("")
	for module, (count, size) in sorted(perModule.items()):
		lines.append(f"  {module:14s} {count:6d} functions {size:9d} bytes")
	print("\n".join(lines))
	if args.markdown:
		table = ["| Module | Functions | Bytes |", "|---|---:|---:|"]
		table += [f"| `{m}` | {c} | {s} |" for m, (c, s) in sorted(perModule.items())]
		text = [
			"# Progress", "",
			f"Generated by `tools/progress.py` on {datetime.date.today().isoformat()} for `{args.version}`.", "",
			"| | Matched | Total | |", "|---|---:|---:|---:|",
			f"| Functions | {len(matched)} | {len(sizes)} | {100.0 * len(matched) / len(sizes):.3f} % |",
			f"| Code bytes | {doneBytes} | {totalBytes} | {100.0 * doneBytes / totalBytes:.3f} % |",
			"",
			"Matched means byte-identical to the original with relocations as wildcards (objdiff). The total counts every",
			"function of the original except the incremental link thunks (`config/" + args.version + "/functions.tsv`).", "",
			"### Where the matched code comes from", "",
			"Only the first row is a body someone wrote out in a `.cpp`. The rest carry a bare `// FUNCTION:` annotation",
			"with no definition beside it: the compiler emitted them from a declaration of ours (a template, an inline",
			"member) or made them up itself (the `??_G` / `??_E` deleting destructors, which cannot be written in C++ at",
			"all). Their bytes match only when that declaration is right \u2014 a template's parameters and bodies, a class's",
			"bases, virtual order, field layout and type key \u2014 so they are earned; but one correct template can yield",
			"dozens of instances, where a written body yields one function.", "",
			"| Origin | Functions | Bytes | Share |", "|---|---:|---:|---:|",
		] + [
			f"| {label} | {origin[key][0]} | {origin[key][1]} | {100.0 * origin[key][0] / len(matched):.1f} % |"
			for key, _, label in ORIGINS
		] + [
			"",
		] + table + [""]
		pathlib.Path(args.markdown).write_text("\n".join(text), encoding="utf-8", newline="\n")
	codePercent = 100.0 * doneBytes / totalBytes
	functionPercent = 100.0 * len(matched) / len(sizes)
	if args.svg:
		pathlib.Path(args.svg).write_text(progressSvg(codePercent, functionPercent, doneBytes, totalBytes,
			len(matched), len(sizes)), encoding="utf-8", newline="\n")
	if args.readme:
		updateReadme(pathlib.Path(args.readme), codePercent, functionPercent, len(matched), len(sizes), perModule)


def textBar(percent, width=30):
	filled = round(width * percent / 100.0)
	if percent > 0 and filled == 0:
		filled = 1  # show that something is done
	return "█" * filled + "░" * (width - filled)


def progressSvg(codePercent, functionPercent, doneBytes, totalBytes, doneFunctions, totalFunctions):
	"""Two labelled bars on an opaque background, readable in GitHub's light and dark themes."""
	width, barWidth = 520, 300

	def row(y, label, percent, detail):
		fill = max(2.0, barWidth * percent / 100.0) if percent > 0 else 0
		return (f'<text x="16" y="{y + 14}" class="l">{label}</text>'
			f'<rect x="120" y="{y}" width="{barWidth}" height="18" rx="4" class="t"/>'
			f'<rect x="120" y="{y}" width="{fill:.1f}" height="18" rx="4" class="f"/>'
			f'<text x="{120 + barWidth + 10}" y="{y + 14}" class="v">{percent:.3f} %</text>'
			f'<text x="120" y="{y + 32}" class="d">{detail}</text>')

	return "\n".join([
		f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="112" viewBox="0 0 {width} 112" role="img" aria-label="Decompilation progress: {codePercent:.3f} % of the code">',
		"<style>.l,.v{font:600 13px sans-serif;fill:#e6edf3}.d{font:11px sans-serif;fill:#9da7b3}.t{fill:#30363d}.f{fill:#3fb950}</style>",
		f'<rect width="{width}" height="112" rx="8" fill="#161b22"/>',
		row(14, "Code", codePercent, f"{doneBytes:,} of {totalBytes:,} bytes byte-identical"),
		row(62, "Functions", functionPercent, f"{doneFunctions:,} of {totalFunctions:,} functions"),
		"</svg>", ""])


def updateReadme(path, codePercent, functionPercent, doneFunctions, totalFunctions, perModule):
	"""Replace the block between <!-- progress:start --> and <!-- progress:end --> in the README."""
	block = ["<!-- progress:start -->", "![Decompilation progress](docs/progress.svg)", "",
		"```text",
		f"Code       {textBar(codePercent)} {codePercent:7.3f} %",
		f"Functions  {textBar(functionPercent)} {functionPercent:7.3f} %  ({doneFunctions} / {totalFunctions})"]
	for module, (count, size) in sorted(perModule.items()):
		block.append(f"  {module:<9s}{count:6d} functions matched, {size:,} bytes")
	block += ["```", "", f"Updated {datetime.date.today().isoformat()} by `ninja progress`; details in [docs/progress.md](docs/progress.md).",
		"<!-- progress:end -->"]
	text = path.read_text(encoding="utf-8")
	start, end = text.find("<!-- progress:start -->"), text.find("<!-- progress:end -->")
	if start < 0 or end < 0:
		raise SystemExit(f"{path}: no <!-- progress:start --> / <!-- progress:end --> markers")
	text = text[:start] + "\n".join(block) + text[end + len("<!-- progress:end -->"):]
	path.write_text(text, encoding="utf-8", newline="\n")


if __name__ == "__main__":
	main()
