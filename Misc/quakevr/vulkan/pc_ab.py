#!/usr/bin/env python3
"""pc_ab.py -- the PC's half of the port's speed bar (DESIGN.md section 10): one or two trees' games in turns, on bench's
scenarios, by Misc/quakevr/bench/ab_trees.py (one game at a time, paced, after waiting for an idle machine).

  python pc_ab.py run --label noise --tree a=vulkan --tree twin=vulkan          a build's numbers and their noise
  python pc_ab.py run --label vk_1 --tree old=base --tree new=vulkan            another build against them
  python pc_ab.py run --label t --tree off=vulkan --tree on=vulkan --args-of off=-vknothread     one exe, two command lines
  python pc_ab.py report --label vk_1 [--noise noise]                            the table and the verdict (ab_numbers.py)

At night, with nothing else running: a number taken beside other work is worth nothing (--quiet is the CPU load in % that
ab_trees.py waits for, up to 15 minutes a run). Never by day: each run claims the whole PC (run.sh --exclusive), and every
other worker's game waits for it. First the ThinLTO builds: qvr-kit/build.sh <tree> --lto, or the plain release is timed. About 45 s a run; the core group's 13 scenarios, two trees, 3 repeats: an
hour. A run that stopped goes on where it was; each repeat keeps its tree's commit and the exe's hash (build.json), and a
label whose repeats had others is refused, as is a tree without a ThinLTO build (--plain: the plain release of all). Results: qvr-kit/benchresults/<label>/<repeat>_<name>/."""
import argparse
import hashlib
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


JUDGED = tuple(f[0] for f in FIGURES if f[0] in ab_numbers.JUDGED)


def build_of(tree, plain):
    """What run.sh --exclusive will play of a tree: the ThinLTO exe where there is one, else the release."""
    root = f"C:/OHWorkspace/qvr-agents/{tree}"
    lto = f"{root}/build/win-release-lto/ironwail.exe"
    if os.path.exists(lto) == plain:
        sys.exit(f"pc_ab.py: {tree} has {'a' if plain else 'no'} ThinLTO build, and run.sh takes it where there is one: " +
                 ("leave out --plain" if plain else f"bash {KIT}/build.sh {tree} --lto"))
    with open(f"{root}/build/win-release/ironwail.exe" if plain else lto, "rb") as f:
        exe = hashlib.sha256(f.read()).hexdigest()
    commit = subprocess.run(["git", "-C", root, "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip()
    return {"exe": exe, "commit": commit}


def about_repeat(root, k, name):
    path = f"{root}/{k}_{name}/build.json"
    return json.load(open(path)) if os.path.exists(path) else {"exe": "unknown", "commit": "unknown"}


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
    builds = {n: build_of(t, a.plain) for n, t in trees.items()}
    own = dict(x.split("=", 1) for x in a.args_of)
    if set(own) - set(trees):
        sys.exit(f"pc_ab.py: --args-of {', '.join(set(own) - set(trees))}: no such --tree")
    words = {n: " ".join(x for x in (a.extra_args, own.get(n, "")) if x) for n in trees}
    how = {"frames": a.frames, "hz": a.hz, "eye": a.eye, "extra": words, "affinity": a.affinity}
    old = json.load(open(root + "/trees.json")) if os.path.exists(root + "/trees.json") else None
    if old and any(old.get(x) != y for x, y in dict(how, trees=trees).items()):
        sys.exit(f"pc_ab.py: label {a.label} was run with other trees, frames, rate or eyes. Take a new label")
    for k, name in ab_numbers.turns(list(trees), a.reps):
        if any(os.path.exists(f"{root}/{k}_{name}/{trees[name]}/{s}/r1.json") for s in scenes):
            made = about_repeat(root, k, name)
            if made["exe"] != builds[name]["exe"]:
                sys.exit(f"pc_ab.py: label {a.label}: repeat {k} of {name} was made with another exe ({made['exe'][:12]}, now {builds[name]['exe'][:12]}). Take a new label")
    with open(root + "/trees.json", "w") as f:
        json.dump(dict(how, trees=trees, reps=a.reps, scenes=scenes, builds=builds), f, indent=1)
    missing = 0
    for k, name in ab_numbers.turns(list(trees), a.reps):
        want = [s for s in scenes if not os.path.exists(f"{root}/{k}_{name}/{trees[name]}/{s}/r1.json")]
        if not want:
            continue
        if build_of(trees[name], a.plain)["exe"] != builds[name]["exe"]:
            sys.exit(f"pc_ab.py: {trees[name]} was built anew while its games ran: the label {a.label} ends here")
        os.makedirs(f"{root}/{k}_{name}", exist_ok=True)
        with open(f"{root}/{k}_{name}/build.json", "w") as f:
            json.dump(builds[name], f)
        subprocess.run([sys.executable, qvrbench.__file__.replace("qvrbench.py", "ab_trees.py"), "--label", f"{a.label}/{k}_{name}", "--scenarios",
                        ",".join(want), "--trees", trees[name], "--reps", "1", "--frames", str(a.frames), "--hz", str(a.hz), "--eye", str(a.eye),
                        "--quiet", str(a.quiet), f"--extra-args={words[name]}", "--affinity", str(a.affinity)], check=False)
        missing += sum(not os.path.exists(f"{root}/{k}_{name}/{trees[name]}/{s}/r1.json") for s in want)
    print(f"PC_AB {'DONE' if not missing else f'NOT COMPLETE: {missing} runs without a result'}: {root}")
    return 1 if missing else 0


def load(label):
    root = f"{KIT}/benchresults/{label}"
    about = json.load(open(root + "/trees.json"))
    numbers, runs, strange = {}, 0, []
    for k in range(1, about["reps"] + 1):
        path = lambda n, s: f"{root}/{k}_{n}/{about['trees'][n]}/{s}/r1.json"  # noqa: E731
        whole = True
        for n in about["trees"]:
            made = about_repeat(root, k, n)
            if "builds" in about and os.path.isdir(f"{root}/{k}_{n}") and made["exe"] != about["builds"][n]["exe"]:
                strange.append(f"repeat {k} of {n} is of another exe ({made['exe'][:12]})")
        for s in about["scenes"]:
            if not all(os.path.exists(path(n, s)) for n in about["trees"]):
                whole = False
                continue
            for n in about["trees"]:
                r = json.load(open(path(n, s)))
                for metric, series, stat in FIGURES:
                    x = r["frame"].get(series, {}).get(stat)
                    if metric.startswith("GPU") and not x:
                        x = None  # (no timer: no number, never a zero)
                    numbers.setdefault(s, {}).setdefault(metric, {}).setdefault(n, []).append(x)
        runs += whole
    return about, list(about["trees"]), numbers, runs, strange


def report(a):
    about, names, numbers, runs, strange = load(a.label)
    noise = None
    if a.noise:
        _, tn, twins, _, _ = load(a.noise)
        noise = ab_numbers.noise_of(twins, tn[0], tn[1])
    lines, over = ab_numbers.table(numbers, names, noise)
    print("\n".join(lines))
    print(f"\n{runs} whole repeats; ms, but for draws. " + ", ".join(
        f"{n}: tree {t}, commit {about.get('builds', {}).get(n, {}).get('commit', 'unknown')[:10]}" for n, t in about["trees"].items()))
    if len(names) > 1:
        lacks = strange + ab_numbers.lacking(numbers, names, about["scenes"], JUDGED, runs)
        line = ab_numbers.bar_line(over, runs, about["reps"], lacks)
        print(line)
        return 0 if line.startswith("WITHIN") else 1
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
    r.add_argument("--extra-args", default="-vknocheck", help="for every tree's game; by default without the Vulkan core's developer checks and names, which no release has")
    r.add_argument("--args-of", action="append", default=[], help="name=more of the command line for that name alone")
    r.add_argument("--affinity", type=int, default=65535, help="the processors of both games, a bit each: the author's PC's fast cores, where a game in front runs (a hidden one may be put on the slow ones); 0: Windows' choice")
    r.add_argument("--plain", action="store_true", help="the plain release of every tree (a trial, no number for the bar)")
    r.set_defaults(f=run)
    t = sub.add_parser("report")
    t.add_argument("--label", required=True)
    t.add_argument("--noise", help="the label of a run of one tree against itself")
    t.set_defaults(f=report)
    a = p.parse_args()
    return a.f(a)


if __name__ == "__main__":
    sys.exit(main())
