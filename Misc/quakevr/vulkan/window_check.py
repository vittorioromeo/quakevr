#!/usr/bin/env python3
"""window_check.py <tree> [selftest] [game] [loads] [--lane 61] [--forms plain,mobile] [--seeds 1,2]: the window and what is shown in it,
of a tree's game under the validation layer (piece C2's check).

  selftest  `-vkselftest window` in the game's own program: a real window, hidden and seen: what the screen's image holds, 150 frames of
            it resized, minimised, its vsync, its picture's format and its surface changed at random
  game      the game itself in a window that is seen: numbered corners shown (vk_window_corners), its `screenshot`s compared with them
            pixel by pixel, over changes of the mode and vsync, minimised and back, the surface lost; the loading panel over them
  loads     20 maps one after another, the headset's mock up, hidden

A window that is seen stands on a desktop of its own (own_desktop.py): never on the author's. The pictures: <kit>/bases/<tree>/
qbase.lane<lane>/quakevr/screenshots. Ends with "window_check: PASS" or what failed."""
import argparse
import os
import re
import subprocess
import sys
import time
from pathlib import Path

import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE / "probe"), str(HERE.parent)]
import lane_links  # noqa: E402
import own_desktop  # noqa: E402
from build_probe import SDK  # noqa: E402
from qvrtest import KIT  # noqa: E402

BASH = "C:/Program Files/Git/bin/bash.exe"
AGENTS = "C:/OHWorkspace/qvr-agents"
W, H = 80, 60  # vk_window_corners' picture
DIGITS = ((2, 6, 2, 2, 7), (7, 1, 7, 4, 7), (7, 1, 7, 1, 7), (5, 5, 7, 1, 1))
bad = []


def check(ok, what):
    print(("  ok    " if ok else "  FAIL  ") + what)
    if not ok:
        bad.append(what)
    return ok


def corners():
    """The picture, its top row first."""
    p = np.zeros((H, W, 3), np.int32)
    p[..., 0], p[..., 1], p[..., 2] = np.arange(W) * 3, np.arange(H)[:, None] * 4, 90
    for k, digit in enumerate(DIGITS):
        for y in range(15):
            for x in range(9):
                if digit[y // 3] >> (2 - x // 3) & 1:
                    p[(H - 3 if k & 2 else 17) - y, (W - 12 if k & 1 else 3) + x] = 255
    return p[::-1]


def wanted(w, h):
    """It scaled to w x h, and which pixels lie between two of its own (either is right there)."""
    x, y = (2 * np.arange(w) + 1) * W, (2 * np.arange(h) + 1) * H
    return corners()[y // (2 * h)][:, x // (2 * w)], (x % (2 * w) == 0)[None, :] | (y % (2 * h) == 0)[:, None]


def layer(form, lane):
    env = {k: v for k, v in os.environ.items() if not k.startswith("VK_")}
    env.update(VK_LOADER_LAYERS_DISABLE="~implicit~", VK_INSTANCE_LAYERS="VK_LAYER_KHRONOS_validation", VK_LAYER_VALIDATE_SYNC="1",
               VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC="1", VK_ADD_LAYER_PATH=str((SDK / "Bin").resolve()), SLOTS="6", QVR_LANE=str(lane))
    return env, "-vkdebug" + (" -vkmobile" if form == "mobile" else "")


def validated(text, what):
    errors = re.search(r"vk validation: (\d+) errors", text)
    check(re.search(r"^VK_DEVICE:.*validation on", text, re.M) is not None, what + ": the validation layer is on")
    check(errors is not None and errors[1] == "0", "%s: %s" % (what, errors[0] if errors else "the validation layer's count never came"))


def selftest(a, form):
    env, words = layer(form, a.lane)
    exe = "%s/%s/build/win-release/ironwail.exe" % (AGENTS, a.tree)
    base = "%s/bases/%s/qbase" % (KIT, a.tree)
    for seen in ("", " -vkseen"):
        for seed in a.seeds.split(","):
            what = "selftest %s%s seed %s" % (form, seen, seed)
            t0 = time.time()
            code, text = own_desktop.run([exe, "-basedir", base, "-nosound", "-vkselftest", "window", "-vkseed", seed, *words.split(), *seen.split()], env, 400, base)  # (115 swapchains; the driver takes up to half a second for one on a busy PC)
            for line in re.findall(r"^(?:window: .*|VKSELFTEST.*|.*FAIL.*|.*VUID.*)$", text, re.M)[:12]:
                print("    " + line)
            print("    %.1f s, its last line: %s" % (time.time() - t0, text.strip().split("\n")[-1][:160]))
            check(code == 0 and re.search(r"VKSELFTEST window: PASS", text) is not None, "%s: passed (ended with %s)" % (what, code))
            validated(text, what)


def play(a, form, script, seen, more="", timeout=300):
    """(the console's log, run.sh's output)"""
    env, words = layer(form, a.lane)
    lane_links.link(a.tree, "qbase", a.lane)
    cmd = [BASH, KIT + "/run.sh", a.tree, "-Draw", "-Clean", "-Script", script, "-ExtraArgs", (words + " " + more).strip(), "-Timeout", str(timeout - 40),
           "-Filter", "exit=|TIMEOUT|ENGINE"] + (["-Visible"] if seen else [])
    if seen:
        code, text = own_desktop.run(cmd, env, timeout)
    else:
        p = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=timeout)
        code, text = p.returncode, p.stdout + p.stderr
    with open("%s/bases/%s/qbase.lane%d/qconsole.log" % (KIT, a.tree, a.lane), encoding="utf-8", errors="replace") as f:
        log = f.read()
    check("exit=0" in text, "the game ended by itself: " + " ".join(text.split())[-160:])
    return log


def picture(a, name):
    with Image.open("%s/bases/%s/qbase.lane%d/quakevr/screenshots/%s" % (KIT, a.tree, a.lane, name)) as f:
        return np.asarray(f.convert("RGB")).astype(np.int32)


def game(a, form):
    steps = ["vk_window_corners", "vid_unlock", "map e1m1", "wait30", "screenshot", "wait2",
             "vid_width 800", "vid_height 600", "vid_restart", "screenshot", "wait10", "screenshot", "wait2",
             "vid_vsync 1", "wait10", "vk_window_count",
             "vid_vsync 2", "wait2", "vid_vsync 3", "wait2", "vid_vsync 4", "wait2", "vk_window_count",
             "vid_vsync -1", "wait10", "vk_window_count", "vid_vsync 0", "wait10", "vk_window_count",
             "vr_debug_window minimize", "wait10", "vk_window_count", "wait30", "vk_window_count", "vr_debug_window show", "wait20", "vk_window_count", "screenshot", "wait2",
             "vk_window_lose", "wait10", "vk_window_count", "screenshot", "wait2",
             "vid_width 1024", "vid_height 512", "vid_restart", "wait10", "vr_load_panel_shot 0.5", "map e1m2", "wait30", "vr_load_panel_shot 0", "screenshot", "wait2",
             "vr_load_panel_wrapped", "wait2", "vk_window_corners", "wait10", "vk_window_count", "toggleconsole", "quit"]
    log = play(a, form, ";".join(steps), True, "-flatscreenmode -noudp")
    validated(log, "game " + form)
    shots = re.findall(r"^Wrote screenshots/(\S+)", log, re.M)
    sizes = [(960, 540), (960, 540), (800, 600), (800, 600), (800, 600), (1024, 512)]
    check(len(shots) == len(sizes), "%d screenshots of %d" % (len(shots), len(sizes)))
    for name, size in zip(shots, sizes):
        got = picture(a, name)
        if not check(got.shape[1::-1] == size, "%s is %dx%d" % (name, got.shape[1], got.shape[0])):
            continue
        if name == shots[1]:  # taken right behind the mode's change: no frame has the new size yet
            check(not got.any(), "%s: no frame of the new mode yet: black" % name)
            continue
        want, either = wanted(*size)
        wrong = (np.abs(got - want).max(axis=2) > 1) & ~either
        check(not wrong.any(), "%s: the corners, 3 and 4 on top: %d pixels differ" % (name, wrong.sum()))
    counts = [(int(n), how, int(shown)) for n, how, shown in re.findall(r"vk_window_test: (\d+) swapchains, the last \S+ (\w+); (\d+) frames shown", log)]
    print("    " + " ".join("%d:%s:%d" % c for c in counts))
    if check(len(counts) == 9, "%d counts of 9" % len(counts)):
        check(counts[0][:2] == counts[1][:2], "legacy intervals 2, 3 and 4 keep the same FIFO swapchain")
        counts = counts[1:]  # Keep the last On sample for the mode and window checks below.
        check([c[1] for c in counts[:3]] == ["FIFO", "FIFO_RELAXED", "IMMEDIATE"], "vsync 1, -1, 0 are " + ", ".join(c[1] for c in counts[:3]))
        check(counts[4][2] == counts[3][2], "minimised, no frame is shown: %d" % (counts[4][2] - counts[3][2]))
        check(counts[5][2] > counts[4][2] + 5, "back again, %d are" % (counts[5][2] - counts[4][2]))
        check(counts[6][2] > counts[5][2], "after the surface was lost, %d are" % (counts[6][2] - counts[5][2]))
    check("not visible 1" in log and ", minimized" in log, "the window was really minimised")
    wrapped = re.findall(r"^vr_load_panel_wrapped: .*$", log, re.M)
    check(len(wrapped) == 1 and ": PASS:" in wrapped[0], "the loading panel in a runtime's image: " + (wrapped[0] if wrapped else "no word"))
    panels = sorted(set(re.findall(r"saved screenshots/(\S+_window\.png)", log)))
    check(len(panels) > 0, "the loading panel's frames saved: %s" % ", ".join(panels))
    for name in panels[:3]:
        got = picture(a, name)
        h, w = got.shape[:2]
        want, either = wanted(w, h)
        wrong = (np.abs(got - want // 2).max(axis=2) > 2) & ~either
        ys, xs = np.nonzero(wrong)
        inside = wrong.any() and abs(xs.min() + xs.max() + 1 - w) <= 4 and xs.max() - xs.min() < w // 2 + 2 and abs(ys.min() + ys.max() + 1 - h) <= h // 8
        check(bool(inside), "%s (%dx%d): the last picture at half its light, the panel in its middle%s" %
              (name, w, h, ": x %d to %d, y %d to %d" % (xs.min(), xs.max(), ys.min(), ys.max()) if wrong.any() else ", but none is there"))


def loads(a, form):
    maps = "map e1m1;wait20;map e1m2;wait20;map e1m3;wait20;map e1m4;wait20;map start;wait20;vk_window_count;vr_vk_memory;"
    log = play(a, form, maps * 4 + "echo LOADS_DONE;toggleconsole;quit", False, timeout=580)
    validated(log, "20 loads " + form)
    check("LOADS_DONE" in log, "all 20 maps came up")
    begun = len(re.findall(r"^VK_DEVICE:", log, re.M))
    check(begun == 1, "one device for all of them (%d)" % begun)
    check(not re.search(r"^(?:vk: .*(?:memory|lost)|.*Couldn't load).*$", log, re.M | re.I), "nothing lost, no memory short")
    shown = [int(n) for n in re.findall(r"^vk_window_test: .*; (\d+) frames shown", log, re.M)]
    check(len(shown) == 4 and all(b > a for a, b in zip(shown, shown[1:])), "frames are shown in every round of the five maps: %s" % shown)
    used = [(int(n), int(b)) for n, b in re.findall(r"^vr_vk_memory: (\d+) pieces, (\d+) bytes in use", log, re.M)]
    check(len(used) == 4 and used[3][1] <= used[1][1] * 1.01 and used[3][0] <= used[1][0] * 1.01,
          "the core's memory doesn't grow from the second round to the fourth: %s" % ", ".join("%d pieces, %.1f MB" % (n, b / 1048576) for n, b in used))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("tree")
    p.add_argument("parts", nargs="*", default=[])
    p.add_argument("--lane", type=int, default=61)
    p.add_argument("--forms", default="plain,mobile")
    p.add_argument("--seeds", default="1")
    a = p.parse_args()
    for part in a.parts or ["selftest", "game", "loads"]:
        for form in a.forms.split(","):
            print("== %s, %s" % (part, form), flush=True)
            {"selftest": selftest, "game": game, "loads": loads}[part](a, form)
    print("window_check: " + ("PASS" if not bad else "FAIL: " + "; ".join(bad)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
