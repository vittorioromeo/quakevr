#!/usr/bin/env python3
"""compare_runs.py -- two runs of a probe side by side: does the second say what the first said?

  python compare_runs.py FOLDER OTHER        folders of run_probe.py's results (or their results.jsonl)
  python compare_runs.py hello windows windows11   the newest run of each kind of a probe
  python compare_runs.py passes quest quest11 --missing 11   so many checks may be missing in the second

Checks and deliberate faults: one that only one run has, or that passes in one alone. Values that are texts or counts: those
that differ (times and other measured numbers do in every run: --numbers prints them, with their ratio). Exit code: 0
when the second run ended well, no check of it fails and no more of the first run's checks are missing in it than --missing
says. The missing ones are listed, and what the second device lacks: whether that explains them is the reader's to judge.
"""
import argparse
import sys
from pathlib import Path

from build_probe import OUT
from run_probe import read_lines


def newest(probe, kind):
    folders = sorted((p for p in (OUT / "results" / probe).glob(f"{kind}_*") if (p / "results.jsonl").is_file()), key=lambda p: p.stat().st_mtime)
    if not folders:
        raise SystemExit(f"no run of {probe} on {kind}")
    return folders[-1]


def lines_of(path):
    path = Path(path)
    return read_lines(path if path.is_file() else path / "results.jsonl")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("what", nargs="+", help="two folders, or a probe and two kinds of run")
    parser.add_argument("--numbers", action="store_true", help="the measured numbers too")
    parser.add_argument("--missing", type=int, default=0, help="how many of the first run's checks the second may lack (default: 0)")
    arguments = parser.parse_args()
    folders = [newest(arguments.what[0], kind) for kind in arguments.what[1:]] if len(arguments.what) == 3 else arguments.what
    first, second = (lines_of(folder) for folder in folders)
    print(f"{folders[0]}\n{folders[1]}")

    def judged(lines):
        return {line["name"]: line.get("ok", line.get("reported")) for line in lines if line["kind"] in ("check", "fault")}

    def values(lines):
        return {line["name"]: line["value"] for line in lines if line["kind"] == "value"}

    a, b = judged(first), judged(second)
    failed = [name for name, good in b.items() if not good]
    missing = a.keys() - b.keys()
    print(f"{len(a)} and {len(b)} checks and faults, {len(a.keys() & b.keys())} of the same name")
    for name in failed:
        print(f"  FAILS in the second{' (and in the first)' if a.get(name) is False else ''}: {name}")
    for title, names in (("only in the first", missing), ("only in the second", b.keys() - a.keys())):
        for name in sorted(names):
            print(f"  {title}: {name}")
    if missing:
        lacks = [next((set(line["lacks"]) for line in lines if line["kind"] == "device" and "lacks" in line), set()) for lines in (first, second)]
        print(f"  the second lacks, and the first doesn't: {', '.join(sorted(lacks[1] - lacks[0])) or 'nothing'}")
    a, b = values(first), values(second)
    for name in sorted(a.keys() & b.keys()):
        x, y = a[name], b[name]
        if x == y:
            continue
        if isinstance(x, str) or isinstance(y, str):
            print(f"  value {name}: {x} | {y}")
        elif arguments.numbers:
            print(f"  value {name}: {x:.4g} | {y:.4g}" + (f" (x{y / x:.3f})" if x else ""))
    times = [{(line["what"], line["variant"]): line for line in lines if line["kind"] == "time"} for lines in (first, second)]
    if arguments.numbers:
        for key in times[0].keys() & times[1].keys():
            print(f"  ratio {key[0]}, {key[1]}: x{times[0][key]['ratio']:.3f} | x{times[1][key]['ratio']:.3f}")
    ends = [next((line for line in reversed(lines) if line["kind"] == "end"), None) for lines in (first, second)]
    print("  " + " | ".join("no end line" if end is None else f"ok {end['ok']}, {end['validation_errors']} validation errors" for end in ends))
    if len(missing) > arguments.missing:
        print(f"  {len(missing)} missing, {arguments.missing} allowed (--missing)")
    return 0 if ends[1] is not None and ends[1]["ok"] and not failed and len(missing) <= arguments.missing else 1


if __name__ == "__main__":
    sys.exit(main())
