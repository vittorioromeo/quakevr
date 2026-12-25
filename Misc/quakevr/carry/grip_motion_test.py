"""grip_motion_test.py -- nothing jumps as a hand takes a thing, as the other hand joins it, or as either lets go (ROUND29
"gripmodel"): the thing and the hands as drawn, frame by frame (vr_debug_carry 2's trace), both controllers held still.

    python grip_motion_test.py <agent> [-n grabs] [--set 'cvar value'] [--lane N] [thing ...]

Each grab: a thing put at one hand (vr_gripscan) and gripped; the other hand comes in from the side and grips where it first
touches; it lets go; it grips again; the first hand lets go. Fails a thing when
  - the thing's origin or a wrist on it moves over STEP cm in one frame at 72 Hz;
  - the thing moves over STILL cm in all as the second hand joins, or as the second hand lets go;
  - the second hand never takes it in over half of its grabs.
The first hand's letting go brings the thing to the second hand's controller: how far is printed, not judged. Nor is "other",
the empty hand that has just let go: held out of the thing by its own collision (vr_hand_collide_props_keep_out).
Verdict: `grip motion: N passed, M failed`, one check a thing.
"""
import argparse
import math
import os
import re
import sys
from pathlib import Path

from grip_gap_test import KIT, NO_SHAKE, grip, hand, run, waits

THINGS = ["debris:progs/vr_rock2.mdl", "debris:progs/vr_brick2.mdl", "gib:progs/h_ogre.mdl", "gib:progs/gib1.mdl",
          "limb:progs/ogre.mdl", "limb:progs/enforcer.mdl", "gib:progs/vr_plank2.mdl", "debris:progs/vr_dynbundle.mdl",
          "item_shells", "item_armor2"]
STEP = 2.0  # cm in one frame
STILL = 0.5  # cm (without the weight's droop, vr_weight_spring_sag: less of it in two hands than in one, by design)
CM = 3.81 / 1.2  # a unit, at the run's world scale
HANDS = ["off", "main"]
INWARD = [.48 - .02 * i for i in range(33)]  # the second hand's way in, metres from the first (a jump would punch it)


def commands(thing, grabs, seed, settings, joined=None):
    """`joined`: per grab, where the second hand first took it (None: the way in, to find that)."""
    cfg = ["developer 1", "sv_random_seed 7", "vr_world_scale 1.2", "vr_fixed_frames 1", "vr_fixed_frames_rate 72", *NO_SHAKE,
           "vr_burn_self 0", "vr_item_float_height 0", "vr_weight_spring_sag 0", *settings, *([] if joined is None else ["vr_debug_carry 2"]), *waits(30)]
    for i in range(grabs):
        h = i % 2
        a, b = HANDS[h], HANDS[1 - h]
        s = 1 if h else -1
        here = hand(a, s * .08, 1.4, -.75)
        there = lambda d: hand(b, s * (.08 - d), 1.4, -.75)
        cfg += ["echo CASE %d" % i, here, there(.5), *waits(12)]
        cfg += ["vr_gripscan %s %s %d" % (thing, a, seed + i), *waits(2), *grip(a, True), *waits(24)]
        if joined is None:
            for k, d in enumerate(INWARD):
                cfg += [there(d), *waits(3), "echo IN %d" % k, *grip(b, True), *waits(3), *grip(b, False), *waits(3)]
        elif joined.get(i) is not None:
            d = INWARD[joined[i]]
            for k in INWARD[:joined[i]]:
                cfg += [there(k), *waits(3)]
            cfg += [there(d), *waits(3), *grip(b, True), *waits(24), *grip(b, False), *waits(24),
                    *grip(b, True), *waits(24), *grip(a, False), *waits(24), *grip(b, False)]
        cfg += [*grip(a, False), *waits(8)]
    return cfg


def length(a, b):
    return math.dist(a, b) * CM


def off_controller(row, start):
    """The drawn wrist from its controller (units)."""
    return [row[start + 7 + k] - row[start + k] for k in range(3)]


def judge(rows):
    """[(what, the most in one frame: thing, its wrist, the other wrist; the thing's move in all)] over the grabs."""
    out, first = [], None
    starts = [i for i in range(1, len(rows)) if rows[i][1:3] != rows[i - 1][1:3]]
    for n, i in enumerate(starts):
        (was, before), (now, ent) = rows[i - 1][1:3], rows[i][1:3]
        if ent != before:
            continue
        if was == -1 and now in (0, 1):
            what, first = "take", now
        elif now == 2 and first is not None:
            what = "join"
        elif was == 2 and now in (0, 1) and first is not None:
            what = "second off" if now == first else "first off"
        else:
            continue
        part = rows[i - 1:min(starts[n + 1] if n + 1 < len(starts) else len(rows), i + 20)]
        went = [length(p[3:6], q[38:41]) for p, q in zip(part, part[1:])]  # (what was the origin: a limb's may be another part's now)
        if what == "take" and i > 1:
            went[0] = length(rows[i][41:44], rows[i][38:41])  # (it still fell or was pushed about: from where the server had it)
        thing = max(went)
        steps = [max(length(off_controller(p, k), off_controller(q, k)) for p, q in zip(part, part[1:])) for k in (24, 10)]
        # (the wrist that holds it; the other, when it joins or has just let go)
        wrist = max(steps) if now == 2 else steps[int(now)]
        other = 0 if now == 2 or what == "take" else steps[1 - int(now)]
        out.append((what, thing, wrist, other, length(part[0][3:6], part[-1][3:6])))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("agent")
    ap.add_argument("things", nargs="*")
    ap.add_argument("-n", type=int, default=8)
    ap.add_argument("-s", type=int, default=1427)
    ap.add_argument("--set", action="append", default=[], metavar="'cvar value'")
    ap.add_argument("--lane", default=os.environ.get("QVR_LANE"))
    a = ap.parse_args()
    folder = "qbase" + (".lane%s" % a.lane if a.lane else "")
    trace = Path(KIT, "bases", a.agent, folder, "quakevr", "carry_trace.txt")
    passed = failed = 0
    for thing in a.things or THINGS:
        log = run(a.agent, "gripmotion", commands(thing, a.n, a.s, a.set), "vrfiringrange",
                  r"^CASE|^IN |^carry: both hands$|exit=", a.lane)
        joined = {}
        for case in re.split(r"(?m)^CASE ", log)[1:]:
            m = re.search(r"IN (\d+)\s+carry: both hands", case)
            joined[int(case.split()[0])] = int(m[1]) if m else None
        log = run(a.agent, "gripmotion", commands(thing, a.n, a.s, a.set, joined), "vrfiringrange", r"exit=|Unknown|gripscan: can.t", a.lane)
        if "exit=0" not in log or "Unknown" in log or "can't make" in log:
            sys.exit("the game did not end cleanly\n" + log[-600:])
        got = judge([list(map(float, l.split())) for l in trace.read_text().splitlines()])
        bad, text = [], []
        for what in ("take", "join", "second off", "first off"):
            some = [m for m in got if m[0] == what]
            if not some:
                bad.append("no " + what)
                continue
            step, wrist, other, move = (max(m[k] for m in some) for k in (1, 2, 3, 4))
            text.append("%s (%d): %.1f, wrist %.1f, other %.1f, in all %.1f" % (what, len(some), step, wrist, other, move))
            if max(step, wrist) > STEP:
                bad.append(what + " jumps")
            if what in ("join", "second off") and move > STILL:
                bad.append(what + " moves it")
        if sum(v is not None for v in joined.values()) * 2 < a.n:
            bad.append("joined in %d of %d" % (sum(v is not None for v in joined.values()), a.n))
        print("%s %-26s %s%s" % ("FAIL" if bad else "ok  ", thing.replace("progs/", "").replace(".mdl", ""), " | ".join(text),
                                 "  <- " + "; ".join(bad) if bad else ""), flush=True)
        passed += not bad
        failed += bool(bad)
    print("grip motion: %d passed, %d failed" % (passed, failed))
    sys.exit(bool(failed))


if __name__ == "__main__":
    main()
