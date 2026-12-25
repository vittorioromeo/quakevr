"""grip_caught_test.py -- what a force grab brings is in the hand, not floating by the fist (ROUND29 "flatgrab").

    python grip_caught_test.py <agent> [--ways fg h vr] [--logs folder] [--only regex] [--seeds n]

Every monster's head, each gib model, the lineup's limbs (grip_scan_test.py's lists) and small gibs as a hit tears them out
(scraps of meat, chunks of brain, a tooth) taken from the floor: on the flat screen by the force grab's key and by H, in the
mock headset by the grip (squeezed, flicked, kept closed). Then the drawn hand against the thing's drawn triangles
(vr_grip_contacts): the gaps in cm of the thumb, the four fingers and the palm (negative: in it).
Each thing once, or as --seeds of the ways it can lie. A line a thing; one fails when any way fewer than TWO of the six are within NEAR of it, or nothing was held.
Verdict: `grip caught: N passed, M failed`.
"""
import argparse
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from grip_scan_test import THINGS
from qvrtest import Tally, lane_env, run_sh

NEAR, TWO = 1.0, 2
SMALL = [("smallgib:" + what, seed) for what, seeds in (("meat", 4), ("brain", 4), ("tooth", 2)) for seed in range(1, seeds + 1)]
LIST = [(t, 1) for t in THINGS["heads"] + THINGS["gibs"] + THINGS["limbs"]] + SMALL
A_GAME = 7
KEYS = {"fg": "mouse4", "h": "h"}


def script(way, things):
    c = ["developer 1", "vr_grab_gibs 2", "vr_fatigue_shake 0", "vr_fatigue_shake_angle 0", "vr_smallgibs_time 60",
         *(["vr_forcegrab_button 1", "vr_forcegrab_leniency 2"] if way == "vr" else
           ["vr_flat_grab_hold 0", "vr_flat_grab_reach 1.25", "vr_flat_bob 0", "vr_flat_sway 0"])]
    at = "setpos -280 -200 25 0 90 0"
    for thing, seed in things:
        c += ["map vrtesthall", "wait30", "god", "notarget", "noclip 0", "echo CAUGHT CASE %s#%d" % (thing, seed), "impulse 150", "impulse 170", at]
        if way == "vr":
            c += ["vr_mock_hand off -.4 1.2 -.2 40 0 0", "vr_mock_hand main .1 1.2 -.45 45 0 0", "wait20", "sv_random_seed %d" % (6 + seed),
                  "vr_gripscan %s floor %d 60" % (thing, seed), "wait100", "+grabright", "vr_mock_button main grip 1", "wait12",
                  "vr_mock_hand main .1 1.3 -.40 -20 0 0", "wait4", "vr_mock_hand main .1 1.35 -.35 0 0 0", "wait100", "vr_grip_contacts 30",
                  "-grabright", "vr_mock_button main grip 0", "wait5"]
        else:
            key = KEYS[way]
            c += ["wait20", "sv_random_seed %d" % (6 + seed), "vr_gripscan %s floor %d 22" % (thing, seed), "wait70", "vr_gripscan look", "wait120",
                  "vr_mock_key %s down" % key, "wait4", "vr_mock_key %s up" % key, "wait60", at, "wait60", "vr_grip_contacts 30"]
    return c


def lane(a, k, way, things):
    out = ""
    for i in range(0, len(things), A_GAME):
        out += run_sh(a.agent, [*([] if way == "vr" else ["-ExtraArgs", "-flatscreenmode -loopbackonly"]), "-Timeout", "240", "-Draw", "-Script",
                                "map vrtesthall;wait30;" + ";".join(script(way, things[i:i + A_GAME])) + ";echo CAUGHT DONE;toggleconsole;quit",
                                "-Filter", r"^CAUGHT|^GQA|gripseat: (main|off|client)|gripscan|force grab: caught|Unknown command|ERROR|exit="], None, lane_env(k))
    return out


def cases(log):
    out = {}
    for part in re.split(r"(?m)^CAUGHT CASE ", log)[1:]:
        m = re.search(r"(?m)^GQA 1 (\S+)((?: -?[\d.]+){6})", part)
        out[part.split()[0]] = [float(v) for v in m[2].split()] if m else None
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("agent")
    ap.add_argument("--ways", nargs="+", default=["fg", "h", "vr"], choices=["fg", "h", "vr"])
    ap.add_argument("--logs")
    ap.add_argument("--only", default="")
    ap.add_argument("--seeds", type=int, default=1)
    a = ap.parse_args()
    things = [t for t in LIST + [(t, s) for t, first in LIST if not t.startswith("smallgib") for s in range(2, a.seeds + 1)] if re.search(a.only, "%s#%d" % t)]
    jobs, got = [], {}
    chunks = [(way, things[i:i + A_GAME]) for way in a.ways for i in range(0, len(things), A_GAME)]
    with ThreadPoolExecutor(4) as pool:  # (each lane its own games, one after another)
        for k in range(4):
            mine = chunks[k::4]
            jobs.append(pool.submit(lambda k=k, mine=mine: [(way, lane(a, k + 1, way, some)) for way, some in mine]))
        logs = [r for j in jobs for r in j.result()]
    for way in a.ways:
        text = "".join(log for w, log in logs if w == way)
        got[way] = cases(text)
        if a.logs:
            Path(a.logs).mkdir(parents=True, exist_ok=True)
            Path(a.logs, way + ".log").write_text(text, encoding="utf-8")
    tally = Tally("grip caught")
    for thing, seed in things:
        name, parts, ok = "%s#%d" % (thing, seed), [], True
        for way in a.ways:
            gaps = got[way].get(name)
            held = gaps is not None and sum(v <= NEAR for v in gaps) >= TWO
            ok = ok and held
            parts.append("%s %s%s" % (way, " ".join("%5.1f" % v for v in gaps) if gaps else "nothing held", "" if held else " <-"))
        tally.check(ok, "%-30s %s" % (name, " | ".join(parts)))
    sys.exit(tally.verdict())


if __name__ == "__main__":
    main()
