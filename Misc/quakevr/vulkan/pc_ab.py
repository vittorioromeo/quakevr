#!/usr/bin/env python3
"""pc_ab.py -- the PC's half of the port's speed bar (DESIGN.md section 10): one or two trees' games in turns, on bench's
scenarios, by Misc/quakevr/bench/ab_trees.py (one game at a time, paced, after waiting for an idle machine).

  python pc_ab.py run --label vk_gl --tree gl=vkref --tree twin=vkref            the GL numbers and their noise
  python pc_ab.py run --label vk_1 --tree gl=vkref --tree vk=vulkan              the port against them
  python pc_ab.py report --label vk_1 [--noise vk_gl]                            the table and the verdict (ab_numbers.py)

At night, with nothing else running: a number taken beside other work is worth nothing (--quiet is the CPU load in % that
ab_trees.py waits for, up to 15 minutes a run). Never by day: each run claims the whole PC (run.sh --exclusive), and every
other worker's game waits for it. First the ThinLTO builds: qvr-kit/build.sh <tree> --lto, or the plain release is timed. About 45 s a run; the core group's 13 scenarios, two trees, 3 repeats: an
hour. A run that stopped goes on where it was. Results: qvr-kit/benchresults/<label>/<repeat>_<name>/."""
import argparse
import json
import os
import subprocess
import sys

import ab_numbers

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, os.path.normpath(HERE + "/../bench"))
import qvrbench  # noqa: E402
from qvrtest import KIT  # noqa: E402

FIGURES = (("frame p50", "frame_ms", "p50"), ("frame p99", "frame_ms", "p99"), ("CPU p50", "cpu_busy_ms", "p50"), ("CPU p99", "cpu_busy_ms", "p99"),
           ("GPU p50", "gpu_3d_ms", "p50"), ("GPU p99", "gpu_3d_ms", "p99"), ("draws", "draw_calls", "p50"))


def names_of(scenarios):
    table = qvrbench.scenarios()
    out = []
    for n in scenarios.split(","):
        out += [n] if n in table else [x.name for x in table.values() if n in x.groups]
    return out


def run(a):
    root = f"{KIT}/benchresults/{a.label}"
    os.makedirs(root, exist_ok=True)
    trees = dict(x.split("=", 1) for x in a.tree)
    scenes = names_of(a.scenarios)
    with open(root + "/trees.json", "w") as f:
        json.dump({"trees": trees, "reps": a.reps, "scenes": scenes}, f, indent=1)
    missing = 0
    for k, name in ab_numbers.turns(list(trees), a.reps):
        want = [s for s in scenes if not os.path.exists(f"{root}/{k}_{name}/{trees[name]}/{s}/r1.json")]
        if not want:
            continue
        subprocess.run([sys.executable, qvrbench.__file__.replace("qvrbench.py", "ab_trees.py"), "--label", f"{a.label}/{k}_{name}", "--scenarios",
                        ",".join(want), "--trees", trees[name], "--reps", "1", "--frames", str(a.frames), "--hz", str(a.hz), "--eye", str(a.eye),
                        "--quiet", str(a.quiet)], check=False)
        missing += sum(not os.path.exists(f"{root}/{k}_{name}/{trees[name]}/{s}/r1.json") for s in want)
    print(f"PC_AB {'DONE' if not missing else f'NOT COMPLETE: {missing} runs without a result'}: {root}")
    return 1 if missing else 0


def load(label):
    root = f"{KIT}/benchresults/{label}"
    about = json.load(open(root + "/trees.json"))
    numbers, runs = {}, 0
    for k in range(1, about["reps"] + 1):
        path = lambda n, s: f"{root}/{k}_{n}/{about['trees'][n]}/{s}/r1.json"  # noqa: E731
        whole = True
        for s in about["scenes"]:
            if not all(os.path.exists(path(n, s)) for n in about["trees"]):
                whole = False
                continue
            for n in about["trees"]:
                r = json.load(open(path(n, s)))
                for metric, series, stat in FIGURES:
                    if series in r["frame"]:
                        numbers.setdefault(s, {}).setdefault(metric, {}).setdefault(n, []).append(r["frame"][series][stat])
        runs += whole
    return about, list(about["trees"]), numbers, runs


def report(a):
    about, names, numbers, runs = load(a.label)
    noise = None
    if a.noise:
        _, tn, twins, _ = load(a.noise)
        noise = ab_numbers.noise_of(twins, tn[0], tn[1])
    lines, over = ab_numbers.table(numbers, names, noise)
    print("\n".join(lines))
    print(f"\n{runs} whole repeats; ms, but for draws. " + ", ".join(f"{n}: tree {t}" for n, t in about["trees"].items()))
    if len(names) > 1:
        print(ab_numbers.bar_line(over, runs, about["reps"]))
    return 0


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run")
    r.add_argument("--label", required=True)
    r.add_argument("--tree", action="append", required=True, help="name=a kit tree; one or two")
    r.add_argument("--scenarios", default="core", help="scenarios or groups of qvrbench.py list")
    r.add_argument("--reps", type=int, default=3)
    r.add_argument("--frames", type=int, default=900)
    r.add_argument("--hz", type=int, default=90)
    r.add_argument("--eye", type=int, default=2048)
    r.add_argument("--quiet", type=float, default=25.0)
    r.set_defaults(f=run)
    t = sub.add_parser("report")
    t.add_argument("--label", required=True)
    t.add_argument("--noise", help="the label of a run of one tree against itself")
    t.set_defaults(f=report)
    a = p.parse_args()
    return a.f(a)


if __name__ == "__main__":
    sys.exit(main())
