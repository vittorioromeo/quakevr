"""flatholdview_test.py -- flat screen: a big thing held in one hand leaves the view free (ROUND29 "flatgrab").

    python flatholdview_test.py <agent> [--shots folder] [--logs folder] [--only regex]

Every monster's head, each gib model and the lineup's limbs (carry/grip_scan_test.py's lists) taken by the force grab's key and
by H from the floor of an empty map; `vr_gripscan view` then says how much of a 16:9 screen the thing covers, and of the
screen's middle third both ways, at fov 90 and 110. A line a thing; one fails when with either key, at either fov, it
  - covers more than SHARE percent of the screen, or any more than MIDDLE of its middle;
  - covers less than LEAST: put out of sight (the brain's chunks lie in the palm, that small);
  - is no longer in the hand after a blow with it in the open (the main hand's fire button);
  - is held by H more than TOL_CM or TOL_DEG off the force grab's hold (vr_hold_place).
--shots: a picture of each hold at fov 90, <folder>/<fg|h>_<model>.png.
Verdict: `flatholdview: N passed, M failed`.
"""
import argparse
import re
import shutil
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "carry"))
from flatsamehold_test import FILTER, KEYS, TOL_CM, TOL_DEG, apart, place
from grip_scan_test import THINGS
from qvrtest import Tally, game_dir, lane_env, run_sh

SHARE, MIDDLE, LEAST = 25.0, 0.5, 1.0
FOVS = (90, 110)
LIST = THINGS["heads"] + THINGS["gibs"] + THINGS["limbs"]
A_GAME = 6


def script(how, things, shots):
    c = ["developer 1", "vr_grab_gibs 2", "vr_flat_grab_hold 0", "vr_fatigue_shake 0", "vr_fatigue_shake_angle 0", "vr_flat_grab_reach 1.25",
         "vr_flat_bob 0", "vr_flat_sway 0", *(["crosshair 0"] if shots else [])]
    key, at = KEYS[how], "setpos -280 -200 25 0 90 0"
    for i, thing in enumerate(things):
        c += ["map vrtesthall", "wait30", "god", "notarget", "noclip 0", "echo SAMEHOLD CASE %d %s" % (i, thing), "impulse 150", "impulse 170", at,
              "wait20", "sv_random_seed 7", "vr_gripscan %s floor 1 22" % thing, "wait70", "vr_gripscan look", "wait120",
              "vr_mock_key %s down" % key, "wait4", "vr_mock_key %s up" % key, "wait60", at, "wait60", "vr_hold_place"]
        for fov in FOVS:
            c += ["fov %d" % fov, "wait40", "vr_gripscan view %d" % fov]
            if shots and fov == FOVS[0]:
                c += ["screenshot", "wait3"]
        c += ["+attack", "wait3", "-attack", "wait90", "echo SAMEHOLD STRUCK", "vr_hold_place"]
    return c


def lane(a, k, how, things):
    out = ""
    for i in range(0, len(things), A_GAME):
        some, began = things[i:i + A_GAME], time.time()
        out += run_sh(a.agent, ["-ExtraArgs", "-flatscreenmode -loopbackonly", "-Timeout", "240", "-Script",
                                "map vrtesthall;wait30;" + ";".join(script(how, some, a.shots)) + ";echo SAMEHOLD DONE;toggleconsole;quit",
                                "-Filter", FILTER + "|^gripscan view", "-Draw" if a.shots else "-NoDraw"], None, lane_env(k))
        if a.shots:
            got = sorted((f for f in Path(game_dir(a.agent, k)).rglob("*.png") if f.stat().st_mtime >= began), key=lambda f: f.name)
            Path(a.shots).mkdir(parents=True, exist_ok=True)
            for thing, f in zip(some, got):
                shutil.copy(f, Path(a.shots, "%s_%s.png" % (how, thing.split("/")[-1][:-4] + ("_limb" if thing[:4] == "limb" else ""))))
    return out


def cases(log):
    out = {}
    for part in re.split(r"(?m)^SAMEHOLD CASE \d+ ", log)[1:]:
        views = re.findall(r"gripscan view: \S+ fov (\d+) covers ([\d.]+) of the screen, ([\d.]+) of its middle", " ".join(part.split()))
        part, _, struck = part.partition("SAMEHOLD STRUCK")
        out[part.split()[0]] = (place(part, "thing"), place(struck, "thing") is not None, {int(f): (float(s), float(m)) for f, s, m in views})
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("agent")
    ap.add_argument("--shots")
    ap.add_argument("--logs")
    ap.add_argument("--only", default="")
    a = ap.parse_args()
    things = [t for t in LIST if re.search(a.only, t)]
    half = (len(things) + 1) // 2
    with ThreadPoolExecutor(4) as pool:
        jobs = [(how, pool.submit(lane, a, k, how, p))
                for k, (how, p) in enumerate(((how, p) for how in KEYS for p in (things[:half], things[half:]) if p), 1)]
        logs = {how: "".join(j.result() for h, j in jobs if h == how) for how in KEYS}
    if a.logs:
        Path(a.logs).mkdir(parents=True, exist_ok=True)
        for how, log in logs.items():
            Path(a.logs, how + ".log").write_text(log, encoding="utf-8")
    fg, h = cases(logs["fg"]), cases(logs["h"])
    tally = Tally("flatholdview")
    for t in things:
        f, g = fg.get(t), h.get(t)
        if not f or not g or not f[0] or not g[0] or len(f[2]) < len(FOVS) or len(g[2]) < len(FOVS):
            tally.check(False, "%-26s <- not held or no reading (force grab %s, H %s)" % (t, bool(f and f[0]), bool(g and g[0])))
            continue
        cm, deg = apart(f[0][1], g[0][1])
        ok = all((LEAST <= s or "brain" in t) and s <= SHARE and m <= MIDDLE for c in (f, g) for s, m in c[2].values())
        text = "; ".join("%s %s" % (n, ", ".join("%d: %4.1f / %5.1f" % (v, *c[2][v]) for v in FOVS)) for n, c in (("force grab", f), ("H", g)))
        same = f[0][0] == g[0][0] and cm <= TOL_CM and deg <= TOL_DEG
        tally.check(ok and same and f[1] and g[1], "%-26s %s; apart %.1f cm %.1f deg%s%s%s" % (t, text, cm, deg, "" if ok else "  <- in the view, or out of sight",
                                                                           "" if same else "  <- held differently",
                                                                                                 "" if f[1] and g[1] else "  <- lost by a blow"))
    sys.exit(tally.verdict())


if __name__ == "__main__":
    main()
