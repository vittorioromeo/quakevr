"""The headset's 2D canvas (menus and console, drawn into an image of their own, their alpha read by the panel's draw): it is drawn
and, with --ref, colours and alpha are another checkout's (an earlier build). No flat scene shows it, nor QVK_BLEND_CANVAS, its blend.
  python canvas_check.py <tree> [--ref <tree>] [--jobs 1] [--lane 4] [--pre "commands"] [--out <folder for the raw images>] [--keep-ref]
Ends with "canvas_check: N passed, M failed" and exit code 1 if one failed. --keep-ref: the last run's reference again."""
import argparse
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

import numpy as np

import golden

LIMIT = 0.002    # as golden.py's: the share of pixels off by more than 8 of 255 in a channel, alpha among them
SHOTS = (("main", "menu_main;wait20"),
         ("search", "menu_vr title Search;wait20;vr_mock_key text water;wait20"),  # (the clip rectangle cuts its last card)
         ("ungrouped", "vr_draw_merge 0;menu_main;wait20;vr_draw_merge 2"),
         ("console", "togglemenu;wait5;toggleconsole;wait10;clear;wait30"))


def run(tree, lane, out, pre):
    golden.prepare_lane(tree, "qbase", lane)
    script = ["r_clearcolor 0", "gl_lodbias 0", "gl_texture_anisotropy 1", "vr_menu_resolution 1", pre, "map e1m1", "wait60"]
    for name, commands in SHOTS:
        script += [commands, 'vr_dump image "panel canvas" 0 %s_%s.bin' % (out, name)]
    env = dict({"SLOTS": "6"}, **os.environ, QVR_LANE=str(lane))
    r = subprocess.run([golden.BASH, golden.KIT + "/run.sh", tree, "-Draw", "-Script", ";".join([s for s in script if s] + ["echo CANVAS_DONE", "toggleconsole", "quit"]),
                        "-Timeout", "300", "-Filter", "vr_dump|MISSED|Unknown|ENGINE|CANVAS_DONE"], env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    return [line for line in (r.stdout + r.stderr).splitlines() if re.search("MISSED|Unknown|ENGINE|TIMEOUT|can't|no image", line)]


def main():
    p = argparse.ArgumentParser()
    p.add_argument("tree")
    p.add_argument("--ref", default="", help="another tree, built: its canvas is compared with")
    p.add_argument("--jobs", type=int, choices=(1, 2), default=2, help="run the tree and the reference sequentially with 1")
    p.add_argument("--lane", type=int, help="the tree's lane (the reference uses the next one)")
    p.add_argument("--pre", default="")
    p.add_argument("--out", default="F:/QVR-Work/vktrees/canvas_check")
    p.add_argument("--keep-ref", action="store_true")
    a = p.parse_args()
    os.makedirs(a.out, exist_ok=True)
    mine, ref = "%s/%s" % (a.out, a.tree), "%s/ref_%s" % (a.out, a.ref)
    fresh = [mine] if a.keep_ref or not a.ref else [mine, ref]
    for path in (f"{o}_{name}.bin" for o in fresh for name, _ in SHOTS):
        open(path, "wb").close()  # (an old run's picture must not stand in for one that this run didn't write)
    lane, reflane = (45, 89) if a.lane is None else (a.lane, a.lane + 1)
    with ThreadPoolExecutor(a.jobs) as pool:
        jobs = [pool.submit(run, a.tree, lane, mine, a.pre)] + ([] if a.keep_ref or not a.ref else [pool.submit(run, a.ref, reflane, ref, a.pre)])
        for line in (line for j in jobs for line in j.result()):
            print("   ", line[:200])
    failed = 0
    for name, _ in SHOTS:
        x, y = (np.fromfile("%s_%s.bin" % (o, name), np.uint8) if os.path.isfile("%s_%s.bin" % (o, name)) else np.empty(0, np.uint8) for o in (ref if a.ref else mine, mine))
        ok, said = False, "%d bytes in the reference, %d here" % (x.size, y.size)
        if x.size and x.size == y.size:
            x, y = x.reshape(-1, 4), y.reshape(-1, 4)
            d = np.abs(x.astype(int) - y).max(axis=1)
            over, shown = float((d > 8).mean()), float((x[:, 3] > 0).mean())
            ok = over <= LIMIT and shown > 0.01
            said = "max %d, over 8: %.3f%%, drawn: %.1f%% of the canvas" % (d.max(), over * 100, shown * 100)
        failed += not ok
        print("%s %-10s %s" % ("ok  " if ok else "FAIL", name, said))
    print("canvas_check: %d passed, %d failed" % (len(SHOTS) - failed, failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
