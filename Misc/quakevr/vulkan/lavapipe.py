#!/usr/bin/env python3
"""lavapipe.py -- the game for Linux on lavapipe, Mesa's Vulkan on the processor, in WSL: the golden scenes against its own pictures (a third
driver, without a graphics card), and a real window of X11's. Nothing shows on the desktop (Xvfb), nothing is installed.

  python lavapipe.py build <tree>                       its game for Linux, tests included (Misc/linux/lavapipe.sh build)
  python lavapipe.py record <tree> --label a [--only RE] [--jobs 2] [--no-validation] [--extra-args "..."]
                                                        the scenes of SCENES below, and the page of vr_gfx_selftest: <root>/<label>/
  python lavapipe.py stability a b                      two sets of one build: what differs from run to run -> <root>/stability.json
  python lavapipe.py compare a b [--only RE] [--all]    two builds, golden.py's judgement against that noise; the page cell by cell
  python lavapipe.py against <golden.py's set> a        a second look: a graphics card's pictures (F:'s or the kit's), with wide limits
  python lavapipe.py window <tree>                      -vkselftest window, hidden and shown; the game: vid_vsync 1, -1 and 0, resized, its surface lost
  python lavapipe.py check <tree>                       build, record a and b, stability, compare, window: ends with "lavapipe: PASS"

A LATER PIECE'S SCENES: add their names to SCENES when what they show is drawn, record a new `a`; golden_scenes.py has them all.

<root>: QVR_LAVAPIPE_ROOT, else F:/QVR-Work/vktrees/lavapipe_golden (its stability.json is never the graphics card's). A game counts as one of
the PC's six (slots.sh); each has four threads of lavapipe's and a low priority. Every game quits by itself, with exit code 0 and
`vk validation: 0 errors`: the layer checks lavapipe's runs with synchronisation, unless --no-validation."""
import argparse
import json
import os
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import golden  # noqa: E402
from golden import AGENTS, BASH, KIT  # noqa: E402

# The flat screen's scenes that show something without the world (2D: C5), and the ones whose world is drawn, as it is ported.
SCENES = ["flat_menus", "flat_console", "flat_split", "flat_menuclip", "flat_loading", "flat_e1m1", "flat_water"]
PAGE = "gfx_page"  # vr_gfx_selftest's, as a scene of its own
WSL = "archlinux"
KIT_ROOT = golden.ROOT
ROOT = os.environ.get("QVR_LAVAPIPE_ROOT", "F:/QVR-Work/vktrees/lavapipe_golden")
LAYER = {"VK_INSTANCE_LAYERS": "VK_LAYER_KHRONOS_validation", "VK_LAYER_VALIDATE_SYNC": "1", "VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC": "1"}
SLOT = 'source "$1" lavapipe; acquire_shared; trap release EXIT; shift; "$@"'  # (slots.sh: one of the games that may run at once)


def linux(path):
    p = os.path.realpath(path).replace("\\", "/")
    return "/mnt/" + p[0].lower() + p[2:]


def lane_folder(tree, lane):
    return "//wsl.localhost/%s/var/tmp/qvr-lavapipe/%s/lane%d" % (WSL, os.path.basename(os.path.realpath("%s/%s" % (AGENTS, tree))), lane)


def expand(script):
    """A script's commands as autoexec.cfg's lines, what run.ps1 makes of them."""
    # (vr_model_watch: over WSL's way to Windows' disks its look at the models' files takes half a second, and the log says so on the screen)
    out = ["vr_backend mock", "sv_autosave 0", "vr_mock_fast 1", "vr_fixed_frames 1", "vr_model_watch 0"]
    for c in (c.strip() for c in script.split(";")):
        waits = re.fullmatch(r"wait(\d+)", c)
        out += ["wait"] * int(waits[1]) if waits else ["disconnect"] + ["wait"] * 5 + ["quit"] if c == "quit" else [c] if c else []
    return "\n".join(out) + "\n"


def wsl(words, env, timeout):
    """(exit code, output) of lavapipe.sh"""
    p = subprocess.run(["wsl", "-d", WSL, "--cd", "/", "--", "env", *("%s=%s" % e for e in env.items()), *words], capture_output=True, timeout=timeout)
    return p.returncode, (p.stdout + p.stderr).decode("utf-8", "replace")


def play(a, name, script, lane, timeout, extra="", env=None, log="qconsole.log"):
    """One game: (exit code, its console's log, seconds). All that it said: <label>/logs/<name>.log"""
    out = "%s/%s" % (ROOT, a.label)
    os.makedirs(out + "/logs", exist_ok=True)
    cfg = "%s/logs/%s.cfg" % (out, name)
    with open(cfg, "w", encoding="ascii", newline="\n") as f:
        f.write(expand(script))
    env = {**(env or {}), **({} if a.no_validation else LAYER), "LP_NUM_THREADS": "4"}
    words = ["bash", linux("%s/%s/Misc/linux/lavapipe.sh" % (AGENTS, a.tree)), "run", linux("%s/%s" % (AGENTS, a.tree)), linux(KIT + "/qbase/id1"),
             str(lane), str(timeout), linux(cfg), "-flatscreenmode", "-noudp", *([] if a.no_validation else ["-vkdebug"]), *extra.split()]
    cmd = ["wsl", "-d", WSL, "--cd", "/", "--", "env", *("%s=%s" % e for e in env.items()), *words]
    t0 = time.time()
    p = subprocess.run([BASH, "-c", SLOT, "bash", KIT + "/slots.sh", *cmd], capture_output=True, timeout=timeout + 3600,
                       env={"SLOTS": "6", **os.environ, "MSYS_NO_PATHCONV": "1", "MSYS2_ARG_CONV_EXCL": "*"})
    texts = {"lavapipe.sh": (p.stdout + p.stderr).decode("utf-8", "replace")}
    for file in ("qconsole.log", "stdout.log"):  # (the second: what a crash or the loader said, and all of a self-test)
        with open("%s/%s" % (lane_folder(a.tree, lane), file), encoding="utf-8", errors="replace") as f:
            texts[file] = f.read()
    with open("%s/logs/%s.log" % (out, name), "w", encoding="utf-8") as f:
        f.write("".join("==== %s\n%s\n" % t for t in texts.items()))
    return p.returncode, texts["lavapipe.sh"] + "\n" + texts[log], time.time() - t0


def problems(a, code, log):
    """What is wrong with a game that should have ended by itself."""
    out = [] if code == 0 else ["it ended with exit code %d%s" % (code, " (too slow)" if code == 124 else "")]
    if not re.search(r"^VK_DEVICE: .*llvmpipe", log, re.M):
        out.append("it isn't lavapipe that drew: " + (re.search(r"^VK_DEVICE.*|$", log, re.M)[0] or "no VK_DEVICE line"))
    if not a.no_validation:
        count = re.search(r"vk validation: (\d+) errors", log)
        if not count or count[1] != "0" or not re.search(r"^VK_DEVICE:.*validation on", log, re.M):
            out.append(count[0] if count else "the validation layer's count never came")
    if first := re.search(r"^(?:qvk: |PIPELINE MISSED |Sys_Error: ).+", log, re.M):
        out.append(first[0].split("; called by ")[0])
    return out + sorted(set(golden.BAD_LINES.findall(log)))[:4]


# ---- the scenes

def chosen(only):
    names = "^(%s)$" % "|".join(SCENES)
    return [s for s in golden.scenes(argparse.Namespace(only=names, flat=False)) if not only or re.search(only, s.name)]


def scene(a, s, lane):
    out = "%s/%s" % (ROOT, a.label)
    look = golden.may_draw(argparse.Namespace(files=[], without=[], tree=a.tree), golden.LOOK)
    script = s.commands("", look)
    if s.until:
        script = s.ending(script, "echo GOLDEN_DONE;toggleconsole;quit")
    code, log, seconds = play(a, s.name, script, lane, 900, a.extra_args)
    bad = problems(a, code, log)
    if s.until and not re.search(s.until, log):
        bad.append("no line like %r" % s.until)
    want, labels = s.files(), {label for label, _ in s.shots}
    # (a step of the loading that is over in no time elsewhere has its panel here, too: the ones that golden_scenes.py names count)
    wrote = [w for w in re.findall(r"^(?:Wrote|loading panel: saved) (screenshots/\S+\.png)", log, re.M) if not (m := re.search(r"/load_panel_(\w+)\.png", w)) or m[1] in labels]
    if len(wrote) != len(want):
        bad.append("%d pictures of %d" % (len(wrote), len(want)))
    for src, (name, _) in zip(wrote, want):
        golden.copy("%s/quakevr/%s" % (lane_folder(a.tree, lane), src), "%s/%s" % (out, name))
        luma = float(golden.load("%s/%s" % (out, name)).mean())
        if luma < golden.BLACK:
            bad.append("%s is black (mean %.2f)" % (name, luma))
    return s.name, len(wrote), seconds, bad


def page(a, lane):
    """The page of all that gfx:: draws, as a dump."""
    code, log, seconds = play(a, PAGE, "map e1m1;wait60;vr_gfx_selftest;wait30;vr_gfx_selftest;wait5;vr_dump image vr_gfx_selftest 0 gfx_page.bin;wait5;toggleconsole;quit", lane, 600, a.extra_args)
    bad = problems(a, code, log)
    if "written to gfx_page.bin" not in log:
        return PAGE, 0, seconds, bad + ["no page: " + " ".join(re.findall(r"^vr_(?:dump|gfx_selftest).*$", log, re.M))[:200]]
    golden.copy(lane_folder(a.tree, lane) + "/gfx_page.bin", "%s/%s/%s.bin" % (ROOT, a.label, PAGE))
    return PAGE, 1, seconds, bad


def record(a):
    todo = [(lambda lane, s=s: scene(a, s, lane)) for s in chosen(a.only)]
    if not a.only or re.search(a.only, PAGE):
        todo.append(lambda lane: page(a, lane))
    if not todo:
        sys.exit("lavapipe.py: no scene of SCENES matches %r" % a.only)
    lanes, t0 = list(range(a.first_lane, a.first_lane + max(1, min(a.jobs, 4)))), time.time()

    def one(job):
        lane = lanes.pop()
        try:
            name, pictures, seconds, bad = job(lane)
        finally:
            lanes.append(lane)
        print("%-14s %5.0f s  %d pictures%s" % (name, seconds, pictures, "  PROBLEM: " + "; ".join(bad) if bad else ""), flush=True)
        return name if bad else ""
    with ThreadPoolExecutor(len(lanes)) as pool:
        bad = [n for n in pool.map(one, todo) if n]
    print("lavapipe record %s: %d scenes, %d with problems%s, %.0f s -> %s/%s" % (a.label, len(todo), len(bad), " (%s)" % ", ".join(bad) if bad else "", time.time() - t0, ROOT, a.label))
    return 1 if bad else 0


def judged(a):
    """golden.py's arguments for its own comparison"""
    names = "^(%s)$" % "|".join(s.name for s in chosen(a.only))
    return argparse.Namespace(only=names, flat=False, threshold=8, limit=a.limit, psnr=a.psnr, allow_empty=False, all=a.all)


def stability(a):
    b = judged(a)
    b.labels = a.labels
    code = golden.stability(b) if chosen(a.only) else 0
    # (a noisy picture hides what compare looks for: only a scene that golden_scenes.py calls unstable may be one)
    scenes = chosen(a.only)
    if scenes:
        with open(ROOT + "/stability.json", encoding="utf-8") as f:
            noise = json.load(f)
    noisy = [f for s in scenes if not s.unstable for f, _ in s.files() if noise.get(f, {}).get("over_slack", 1.0) > a.limit]
    if noisy:
        print("lavapipe stability: too noisy to judge by: " + ", ".join(noisy))
        code = 1
    for label in a.labels[1:]:
        code |= pages("%s/%s" % (ROOT, a.labels[0]), "%s/%s" % (ROOT, label), a, 0.0, 99.0)
    return code


def pages(a, b, args, limit, psnr):
    if args.only and not re.search(args.only, PAGE):
        return 0
    for folder in (a, b):
        if not os.path.isfile(os.path.join(folder, PAGE + ".bin")):
            print("lavapipe: no graphics page in", folder)
            return 1
    return golden.page(argparse.Namespace(a="%s/%s.bin" % (a, PAGE), b="%s/%s.bin" % (b, PAGE), picture="%s/%s_diff.png" % (b, PAGE), threshold=8, limit=limit, psnr=psnr))


def compare(a):
    b = judged(a)
    b.a, b.b = a.labels
    code = golden.compare(b) if chosen(a.only) else 0
    return code | pages("%s/%s" % (ROOT, b.a), "%s/%s" % (ROOT, b.b), a, a.limit, a.psnr)


def against(a):
    """No verdict of the renderer: another rasteriser puts edges elsewhere. It finds what is missing, upside down or of another colour."""
    theirs = next((r for r in (ROOT, KIT_ROOT) if os.path.isdir("%s/%s" % (r, a.labels[0]))), None)
    if not theirs:
        sys.exit("lavapipe.py: no set %s" % a.labels[0])
    failed = 0
    for s in chosen(a.only):
        for f, _ in s.files():
            m = golden.measure_pair("%s/%s/%s" % (theirs, a.labels[0], f), "%s/%s/%s" % (ROOT, a.labels[1], f), 24)
            ok = "over" in m and m["over_slack"] <= a.wide and m["psnr"] >= 22
            failed += not ok
            print("%-4s %-34s %s" % ("ok" if ok else "FAIL", f, golden.fmt(m)))
    print("lavapipe against %s: %d failed (limits: %.1f%% of the pixels by more than 24 of 255 with a pixel's slack, 22 dB)" % (a.labels[0], failed, 100 * a.wide))
    return 1 if failed else 0


# ---- a real window

def window(a):
    import window_check
    a.label = "window"
    bad = []

    def check(ok, what):
        print(("  ok    " if ok else "  FAIL  ") + what, flush=True)
        if not ok:
            bad.append(what)
    for seen in ("", " -vkseen"):
        code, log, seconds = play(a, "selftest" + seen.strip(), "quit", a.first_lane, 900, "-vkselftest window -vkseed 1" + seen, log="stdout.log")
        for line in re.findall(r"^(?:window: .*|VK_DEVICE.*|VKSELFTEST.*|.*FAIL.*|.*VUID.*)$", log, re.M)[:14]:
            print("    " + line[:220])
        check(code == 0 and "VKSELFTEST window: PASS" in log and "vk validation: 0 errors" in log, "-vkselftest window%s: exit %d, %.0f s" % (seen, code, seconds))
    # The game: numbered corners shown, screenshots compared with them.
    steps = "vk_window_corners;vid_unlock;map e1m1;wait30;screenshot;wait2;vid_vsync 1;wait10;vk_window_count;vid_vsync -1;wait10;vk_window_count;vid_vsync 0;wait10;" \
            "vk_window_count;vid_width 800;vid_height 600;vid_restart;wait10;screenshot;wait2;vk_window_lose;wait10;vk_window_count;screenshot;wait2;toggleconsole;quit"
    code, log, seconds = play(a, "game", steps, a.first_lane, 900)
    wrong = problems(a, code, log)
    check(not wrong, "the game: %s, %.0f s%s" % (" ".join(re.findall(r"^VK_WINDOW:.*$", log, re.M)[:1]), seconds, ": " + "; ".join(wrong) if wrong else ""))
    counts = [(how, int(n)) for how, n in re.findall(r"vk_window_test: \d+ swapchains, the last \S+ (\w+); (\d+) frames shown", log)]
    check([c[0] for c in counts[:3]] == ["FIFO", "FIFO_RELAXED", "IMMEDIATE"] and all(q[1] > p[1] for p, q in zip(counts, counts[1:])) and len(counts) == 4,
          "vsync 1, -1, 0, then its surface lost, frames shown: " + " ".join("%s:%d" % c for c in counts))
    shots = re.findall(r"^Wrote (screenshots/\S+)", log, re.M)
    for name, size in zip(shots, ((960, 540), (800, 600), (800, 600))):
        got = golden.load("%s/quakevr/%s" % (lane_folder(a.tree, a.first_lane), name)).astype(np.int32)
        if got.shape[1::-1] != size:
            check(False, "%s is %dx%d, not %dx%d" % (name, *got.shape[1::-1], *size))
            continue
        want, either = window_check.wanted(*size)
        off = ((np.abs(got - want).max(axis=2) > 1) & ~either).sum()
        check(off == 0, "%s, %dx%d: the numbered corners, %d pixels differ" % (name, *size, off))
    check(len(shots) == 3, "%d screenshots of 3" % len(shots))
    print("lavapipe window: " + ("PASS" if not bad else "FAIL, %d wrong" % len(bad)))
    return 1 if bad else 0


# ----

def build(a):
    code, said = wsl(["bash", linux("%s/%s/Misc/linux/lavapipe.sh" % (AGENTS, a.tree)), "build", linux("%s/%s" % (AGENTS, a.tree))], {"JOBS": str(a.compile_jobs)}, 3600)
    print("\n".join(line for line in said.splitlines() if not line.startswith("wsl:")))
    return code


def whole(a):
    code = build(a)
    if code:
        print("lavapipe: FAIL: no game")
        return code
    results = {}
    for a.label in ("check_a", "check_b"):
        results["record " + a.label] = record(a)
        # A failed run can leave a picture from an older build in the folder.
        # Never judge it, and keep the first engine diagnostic as the failure.
        if results["record " + a.label]:
            print("lavapipe: FAIL recording", a.label)
            return 1
    a.labels = ["check_a", "check_b"]
    results["stability"] = stability(a)
    results["compare"] = compare(a)
    results["window"] = window(a)
    failed = [k for k, v in results.items() if v]
    print("lavapipe: " + ("PASS" if not failed else "FAIL: " + ", ".join(failed)))
    return 1 if failed else 0


def main():
    golden.ROOT = ROOT
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("what", choices=["build", "record", "stability", "compare", "against", "window", "check"])
    p.add_argument("names", nargs="+", help="the tree, or the sets")
    p.add_argument("--label", default="a")
    p.add_argument("--only", default="")
    p.add_argument("--jobs", type=int, default=2)
    p.add_argument("--first-lane", type=int, default=1)
    p.add_argument("--compile-jobs", type=int, default=12)
    p.add_argument("--no-validation", action="store_true")
    p.add_argument("--extra-args", default="")
    p.add_argument("--limit", type=float, default=0.002)
    p.add_argument("--psnr", type=float, default=38.0)
    p.add_argument("--wide", type=float, default=0.02, help="against: the share of pixels that may be off")
    p.add_argument("--all", action="store_true", help="compare: the pictures that pass too")
    a = p.parse_args()
    sets = a.what in ("stability", "compare", "against")
    if len(a.names) < 2 if sets else len(a.names) != 1:
        p.error("%s wants %s" % (a.what, "two sets" if sets else "one tree"))
    a.tree, a.labels = a.names[0], a.names
    return {"build": build, "record": record, "stability": stability, "compare": compare, "against": against, "window": window, "check": whole}[a.what](a)


if __name__ == "__main__":
    sys.exit(main())
