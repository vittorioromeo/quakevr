"""flatsamehold_test.py -- a thing taken by H (Grab / Pull) is held, struck with and thrown as one force-grabbed
(ROUND29 "flatgrab").

    python flatsamehold_test.py <agent> [--seeds n] [--shots folder] [--logs folder] [--read folder] [thing ...]

Flat screen, both hands empty, the map anew for each. Each thing is laid on the floor 22 units ahead (vr_gripscan <thing> floor <seed>: the same
way each time), looked at, and taken: in one game by the force grab's key, in the other by H. Then `vr_hold_place` (the
thing in the hand as drawn, the hand in the view), a blow by the fire button at a grunt ahead, and a throw (B held).
A check fails when
  - the hands differ, the thing lies over TOL_CM or TOL_DEG off its place in the hand after a force grab, or the hand
    itself is that far off its place in the view;
  - the blow does not start, or does not hurt the grunt, after H while it does after the force grab;
  - the throw does not leave after H, or the hand still holds the thing.
Things H drags by their surface (a crate) are only checked for both hands on them.
--shots: a picture of each hold, <folder>/<fg|h>_<thing>_<seed>.png.
Verdict: `flatsamehold: N passed, M failed`.
"""
import argparse
import math
import re
import shutil
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from qvrtest import Tally, game_dir, lane_env, run_sh

TOL_CM, TOL_DEG = 1.0, 3.0
THINGS = {
    "brick": "debris:progs/vr_brick2.mdl",
    "rock": "debris:progs/vr_rock2.mdl",
    "gib": "gib:progs/gib1.mdl",
    "gib3": "gib:progs/gib3.mdl",
    "brain": "gib:progs/gib_brain1.mdl",
    "limb": "limb:progs/enforcer.mdl",
    "gruntlimb": "limb:progs/soldier.mdl",
    "ogrelimb": "limb:progs/ogre.mdl",
    "head": "gib:progs/h_ogre.mdl",
    "torch": "light_torch_small_walltorch",
    "dynamite": "debris:progs/vr_dynamite.mdl",
    "crate": "vr_crate",
}
DRAGGED = {"crate"}
KEYS = {"fg": "mouse4", "h": "h"}
FILTER = "|".join((r"^SAMEHOLD", r"^hold ", r"^flat grab:", r"^force grab: caught", r"^flat throw:", r"^flatplay: (main|off) punch",
                   r"^Damage:", r"Unknown command", r"gripscan: ", r"ERROR", r"exit="))


def waits(n):
    return ["wait%d" % n]


def script(how, things, seeds, shots):
    # (vr_grab_gibs 2: gibs, heads and limbs force-grabbed too, or there is nothing to compare H with)
    c = ["developer 1", "vr_flatplay_debug 1", "vr_grab_gibs 2", "vr_flat_grab_hold 0", "vr_burn_self 0", "vr_debug_damage_numbers 1",
         "vr_fatigue_shake 0", "vr_fatigue_shake_angle 0", "vr_flat_grab_reach 1.25", "vr_flat_bob 0", "vr_flat_sway 0",
         *(["r_drawviewmodel 1", "crosshair 0"] if shots else []), *waits(15)]
    key = KEYS[how]
    at = "setpos -280 -200 25 0 90 0"
    for name in things:
        for seed in range(1, seeds + 1):
            take = [at, *waits(20), "sv_random_seed 7", "vr_gripscan %s floor %d 22" % (THINGS[name], seed), *waits(70),
                    "vr_gripscan look", *waits(200), "vr_mock_key %s down" % key, *waits(4), "vr_mock_key %s up" % key, *waits(60),
                    at, *waits(50)]
            # (the map anew: the last case's corpse, its gun or a burst gib's pieces would be what H takes)
            c += ["map vrtesthall", *waits(30), "god", "notarget", "noclip 0", "echo SAMEHOLD CASE %s %d" % (name, seed), "impulse 150", "impulse 170", *take, "vr_hold_place"]
            if shots:
                c += ["screenshot", *waits(3)]
            if name in DRAGGED:
                c += ["vr_mock_key %s down" % key, *waits(4), "vr_mock_key %s up" % key, *waits(20), "echo SAMEHOLD END"]
                continue
            c += ["echo SAMEHOLD THROW", "vr_mock_key b down", *waits(80), "vr_mock_key b up", *waits(50), "vr_hold_place",
                  *waits(60), *take, "echo SAMEHOLD BLOW", "vr_test_spawn 0", "vr_test_spawn_dist 16", "impulse 241", *waits(5),
                  "+attack", *waits(3), "-attack", *waits(50), "vr_test_kill 1", *waits(10), "impulse 47", *waits(10),
                  "echo SAMEHOLD END"]
    return c


def run(agent, k, how, things, seeds, shots):
    """One game, in lane k."""
    text = ";".join(script(how, things, seeds, shots))
    args = ["-ExtraArgs", "-flatscreenmode -loopbackonly", "-Timeout", "240", "-Script",
            "map vrtesthall;wait30;" + text + ";echo SAMEHOLD DONE;toggleconsole;quit", "-Filter", FILTER]
    began = time.time()
    out = run_sh(agent, args + ["-Draw" if shots else "-NoDraw"], None, lane_env(k))
    if shots:
        got = sorted((f for f in Path(game_dir(agent, k)).rglob("*.png") if f.stat().st_mtime >= began), key=lambda f: f.name)
        Path(shots).mkdir(parents=True, exist_ok=True)
        for (n, s), f in zip([(n, s) for n in things for s in range(1, seeds + 1)], got):
            shutil.copy(f, Path(shots, "%s_%s_%d.png" % (how, n, s)))
    return out


def place(text, what):
    m = re.search(r"hold (off|main) %s: %s x %s z %s" % (what, *[" ".join([r"(-?[\d.]+)"] * 3)] * 3), text)
    return None if not m else (m[1], [float(v) for v in m.groups()[1:]])


def apart(a, b):
    """cm between two places, degrees between their turns."""
    # (The chord between the two turns: an arc cosine reads the four printed digits' rounding as 0.9 degrees.)
    axes = []
    for p in (a, b):
        x, z = p[3:6], p[6:9]
        axes.append((x, [z[1] * x[2] - z[2] * x[1], z[2] * x[0] - z[0] * x[2], z[0] * x[1] - z[1] * x[0]], z))
    chord = math.sqrt(sum((u - v) ** 2 for p, q in zip(*axes) for u, v in zip(p, q)))
    return math.dist(a[:3], b[:3]), math.degrees(2 * math.asin(min(1.0, chord / math.sqrt(8))))


def cases(log):
    out = {}
    for part in re.split(r"(?m)^SAMEHOLD CASE ", log)[1:]:
        head, _, rest = part.partition("\n")
        if len(head.split()) != 2:
            continue
        name, seed = head.split()
        hold, _, rest = rest.partition("SAMEHOLD THROW")
        throw, _, blow = rest.partition("SAMEHOLD BLOW")
        out[name, int(seed)] = dict(thing=place(hold, "thing"), hand=place(hold, "hand"), blow="melee" in blow,
                                    hurt=sum(1 for _ in re.finditer(r"(?m)^Damage: \S+ to monster_army .*melee:", blow)),
                                    threw=bool(re.search(r"flat throw: .*thrown by", throw)),
                                    empty=len(re.findall(r"hold place: \w+ nothing", throw)) == 2,
                                    both=hold.count("nothing") == 0, drags="flat grab: drags" in hold and "both hands" in hold)
    return out


def lane(a, k, how, things):
    """The things one game after another, a few in each: a longer script is cut short by the console, its quit with it."""
    n = max(1, 6 // a.seeds)
    return "".join(run(a.agent, k, how, things[i:i + n], a.seeds, a.shots) for i in range(0, len(things), n))


def play(a, things):
    """Both ways of taking, the things in two lanes each: {way: log}."""
    half = (len(things) + 1) // 2
    parts = [p for p in (things[:half], things[half:]) if p]
    with ThreadPoolExecutor(4) as pool:
        jobs = [(how, pool.submit(lane, a, k, how, p))
                for k, (how, p) in enumerate(((how, p) for how in KEYS for p in parts), 1)]
        logs = {how: "".join(j.result() for h, j in jobs if h == how) for how in KEYS}
    if a.logs:
        Path(a.logs).mkdir(parents=True, exist_ok=True)
        for how, log in logs.items():
            Path(a.logs, how + ".log").write_text(log, encoding="utf-8")
    return logs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("agent")
    ap.add_argument("things", nargs="*")
    ap.add_argument("--seeds", type=int, default=2)
    ap.add_argument("--shots")
    ap.add_argument("--logs", help="write the filtered logs here")
    ap.add_argument("--read", help="judge the logs in this folder (--logs's), play nothing")
    a = ap.parse_args()
    things = a.things or list(THINGS)
    if a.read:
        logs = {how: Path(a.read, how + ".log").read_text(encoding="utf-8") for how in KEYS}
    else:
        logs = play(a, things)
    fg, h = cases(logs["fg"]), cases(logs["h"])
    tally = Tally("flatsamehold")
    for name in things:
        for seed in range(1, a.seeds + 1):
            f, g = fg.get((name, seed)), h.get((name, seed))
            bad, text = [], ""
            if not f or not g:
                bad = ["no reading"]
            elif name in DRAGGED:
                text = "H: %s" % ("dragged with both hands" if g["drags"] else "?")
                bad = [] if g["drags"] else ["not dragged with both hands"]
            elif not f["thing"] or not g["thing"]:
                bad = ["%s holds nothing" % " and ".join(k for k, v in (("force grab", f), ("H", g)) if not v["thing"])]
            else:
                (cm, deg), (hcm, hdeg) = apart(f["thing"][1], g["thing"][1]), apart(f["hand"][1], g["hand"][1])
                text = "%s/%s, in the hand %5.1f cm %5.1f deg, hand in the view %5.1f cm %5.1f deg; blow %d/%d hurt %d/%d; thrown %d/%d" % (
                    f["thing"][0], g["thing"][0], cm, deg, hcm, hdeg, f["blow"], g["blow"], f["hurt"], g["hurt"], f["threw"], g["threw"])
                if f["thing"][0] != g["thing"][0]:
                    bad.append("another hand")
                if cm > TOL_CM or deg > TOL_DEG:
                    bad.append("held differently")
                if hcm > TOL_CM or hdeg > TOL_DEG:
                    bad.append("the hand elsewhere")
                if f["blow"] and not g["blow"]:  # (dynamite strikes no blow: its button lights it)
                    bad.append("no blow")
                if f["hurt"] and not g["hurt"]:
                    bad.append("the blow missed")
                if not g["threw"] or not g["empty"]:
                    bad.append("not thrown")
            tally.check(not bad, "%-10s %d %s%s" % (name, seed, text, "  <- " + "; ".join(bad) if bad else ""))
    sys.exit(tally.verdict())


if __name__ == "__main__":
    main()
