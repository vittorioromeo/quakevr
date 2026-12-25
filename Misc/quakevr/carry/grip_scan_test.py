"""grip_scan_test.py -- random grabs of everything a hand can hold: what is held is held by what is drawn of it, never
floating by the fist (ROUND29 "gripmodel"; grip_contacts_test.py's method for any thing).

    python grip_scan_test.py <agent> [-n grabs] [-s seed] [-j games] [--map name] [thing or class ...]

Each grab (vr_gripscan): the thing put with a random point of its drawn surface at the closing fingers of one hand (the
hands take turns), turned at random with that side to the palm; the grip pressed; the hand's skin as drawn measured
against the drawn triangles (vr_grip_contacts), then again with the hand moved and turned. A hand that takes nothing is
a miss (not a failure; at least half must take it).

One line a thing: the gap (cm) from the hand, from the palm and from each finger to what it holds, and how deep the
deepest finger is in. Fails when a hold floats (LIMIT_HAND: no part of the hand on it), when more than SHARE_PALM of a
thing's holds have the palm further than PALM off it, SHARE_FINGERS fewer than two fingers (the thumb too) on it, or
SHARE_DEEP a finger deeper than DEEP in it.
Verdict: `grip scan: N passed, M failed`, one check a thing.
"""
import argparse
import queue
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from grip_gap_test import NO_SHAKE, grip, hand, run, waits

HANDS = ["off", "main"]
LIMIT_HAND = 0.5  # cm: the nearest skin's gap
NEAR = 1.0  # cm: the table's shares: a palm or a finger further off is not on it
PALM = 1.5  # cm: the palm may be this far off for a finger that can open no further (vr_gripfit.cpp backMost)
TOUCH = 0.55  # cm (grip_contacts_test: the skin's vertices are sparse)
SHARE_PALM = 0.10
SHARE_FINGERS = 0.15
DEEP = 1.5  # cm: a finger in it
SHARE_DEEP = 0.25


def mdl(kind, *names):
    return ["%s:progs/%s.mdl" % (kind, n) for n in names]


# class: its things (vr_gripscan's names)
THINGS = {
    "limbs": ["limb:progs/%s.mdl" % m for m in ("soldier", "enforcer", "vrenforcer", "vrgrunt", "knight", "hknight", "ogre",
                                               "demon", "dog", "zombie", "wizard", "shambler")],
    "heads": mdl("gib", "h_guard", "h_mega", "h_knight", "h_hellkn", "h_ogre", "h_demon", "h_dog", "h_zombie", "h_wizard",
                 "h_shams", "h_shal", "h_player"),
    "gibs": mdl("gib", "gib1", "gib2", "gib3", "zom_gib", "gib_brain1", "gib_brain2", "gib_brain3"),
    "rocks": mdl("debris", *["vr_rock%d" % i for i in range(1, 6)], *["vr_brick%d" % i for i in range(1, 5)]),
    "planks": mdl("gib", *["vr_plank%d" % i for i in range(1, 5)]),
    "dynamite": mdl("debris", "vr_dynamite", "vr_dynbundle"),
    "crates": ["vr_crate"],
    "torches": ["light_torch_small_walltorch"],
    "magazines": mdl("gib", "vr_mag_nail", "vr_mag_snail", "vr_mag_light", "vr_mag_npistol", "v_nailpistol_mag", "vr_shell",
                     "vr_shell_pair", "vr_round_rocket", "grenade"),
    "armour": ["item_armor1", "item_armor2", "item_armorInv"] + mdl(
        "gib", "vrbarmor_demon_0", "vrbarmor_demon_4", "vrbarmor_dog_0", "vrbarmor_dog_6", "vrbarmor_ogre_0", "vrbarmor_ogre_4",
        "vrbarmor_ogre_7_shin_r", "vrbarmor_wizard_0", "vrbarmor_wizard_8_tail2"),
    "boxes": ["item_health", "item_shells", "item_spikes", "item_rockets", "item_cells"],
    "weapons": ["weapon_supershotgun", "weapon_nailgun", "weapon_supernailgun", "weapon_grenadelauncher",
                "weapon_rocketlauncher", "weapon_lightning"],
}
# Measured, not judged: the limbs (round 2: the jointed ones); the weapons, which are wielded as they are taken, in the
# authored grip of each (every grab the same), not laid by what is drawn of them.
EXPECTED = {"limbs", "weapons"}


SETTINGS = []  # --set


def commands(thing, grabs, seed):
    cfg = ["developer 1", "sv_random_seed 7", *NO_SHAKE, "vr_burn_self 0", "vr_walltorch_die_time 0.1", "vr_walltorch_relight 0",
           "vr_item_float_height 0", *SETTINGS, *waits(30)]
    z = -1.3 if thing in THINGS["crates"] else -.6  # (a big thing clear of the body, which holds it off the hand)
    for i in range(grabs):
        h = i % 2
        a, b = HANDS[h], HANDS[1 - h]
        sign = 1 if h else -1
        cfg += ["echo CASE %d" % i, hand(a, sign * .10, 1.6, z), hand(b, -sign * .40), *waits(10),
                "vr_gripscan %s %s %d" % (thing, a, seed + i), *grip(a, True), *waits(36), "echo ONE", "vr_grip_contacts 30",
                hand(a, sign * .20, 1.45, z, 40, 25 * sign, 35), *waits(36), "echo MOVED", "vr_grip_contacts 30",
                *grip(a, False), *waits(5)]
    return cfg


def measure(agent, thing, grabs, seed, mapname, lane):
    name = "gripscan_" + re.sub(r"\W+", "_", thing)
    log = run(agent, name, commands(thing, grabs, seed), mapname,
              r"^CASE |^ONE|^MOVED|^GQA|gripscan:|gripseat:|^grasp|thumb|grip: (taken|caught)|rror|Unknown command|^exit=|taken at|held at|^handslide|TIMEOUT|DENIED", lane)
    Path("scratch").mkdir(exist_ok=True)
    Path("scratch/%s.log" % name).write_text(log)
    return log


def rows_of(log):
    """[(case, hand, stage, [thumb..little, palm])], misses, problems"""
    rows, misses, bad = [], 0, []
    if "exit=0" not in log or "Unknown command" in log:
        bad.append("the game did not end cleanly")
    bad += sorted(set(re.findall(r"gripscan: .*FAIL", log)))
    cases = re.split(r"(?m)^CASE ", log)[1:]
    for case in cases:
        num = int(case.split()[0])
        taken = False
        parts = re.split(r"(?m)^(ONE|MOVED)\s*$", case)
        for stage, text in zip(parts[1::2], parts[2::2]):
            for h, _, values in re.findall(r"^GQA (\d) (\S+) (.*)$", text, re.M):
                if int(h) == num % 2:
                    taken = True
                    rows.append((num, int(h), stage, [float(v) for v in values.split()]))
        misses += not taken
    return rows, misses, len(cases), bad


def judge(thing, rows, misses, cases, bad):
    n = len(rows)
    if n == 0:
        return "%-34s nothing held (%d grabs) %s" % (thing, cases, "; ".join(bad)), ["nothing held"], None
    palm = [r[3][5] for r in rows]
    near = [min(r[3]) for r in rows]
    on = [sum(v <= TOUCH for v in r[3][:5]) for r in rows]
    deepest = [-min(r[3]) for r in rows]
    palm_off = sum(v > PALM for v in palm) / n
    few = sum(v < 2 for v in on) / n
    off = sum(v > NEAR for r in rows for v in r[3][:5]) / (5 * n)
    if max(near) > LIMIT_HAND:
        bad.append("%d hold(s) float" % sum(v > LIMIT_HAND for v in near))
    if palm_off > SHARE_PALM:
        bad.append("palm off")
    if few > SHARE_FINGERS:
        bad.append("fingers off")
    if sum(v > DEEP for v in deepest) / n > SHARE_DEEP:
        bad.append("fingers in it")
    if misses * 2 > cases:
        bad.append("%d of %d grabs missed" % (misses, cases))
    worst = max(rows, key=lambda r: (min(r[3]), r[3][5]))
    line = ("%-34s %3d held %3d miss | hand worst %5.1f | palm worst %5.1f, >1 cm %3.0f%% | fingers >1 cm %3.0f%%, "
            "under two on it %3.0f%% | deep worst %4.1f, >%.2f cm %3.0f%% | worst: grab %d%s" %
            (thing.replace("progs/", "").replace(".mdl", ""), len({r[0] for r in rows}), misses, max(near), max(palm),
             100 * sum(v > NEAR for v in palm) / n, 100 * off, 100 * few, max(deepest), DEEP, 100 * sum(v > DEEP for v in deepest) / n, worst[0],
             "" if not bad else "  <- " + "; ".join(bad)))
    return line, bad, worst


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("agent")
    ap.add_argument("things", nargs="*")
    ap.add_argument("-n", type=int, default=50)
    ap.add_argument("-s", type=int, default=1427)
    ap.add_argument("-j", type=int, default=3)
    ap.add_argument("--map", default="vrfiringrange")
    ap.add_argument("--logs", action="store_true", help="judge the logs of the last run again")
    ap.add_argument("--set", action="append", default=[], metavar="'cvar value'", help="a console line run first")
    a = ap.parse_args()
    SETTINGS.extend(a.set)
    asked = a.things or list(THINGS)
    things = [t for k in asked for t in THINGS.get(k, [k])]
    unjudged = {t for k in EXPECTED for t in THINGS[k]}

    lanes = queue.Queue()  # (run.sh's game folders: each game its own)
    for lane in range(1, a.j + 1):
        lanes.put(lane)

    def one(thing):
        if a.logs:
            return Path("scratch/gripscan_%s.log" % re.sub(r"\W+", "_", thing)).read_text()
        lane = lanes.get()
        try:
            return measure(a.agent, thing, a.n, a.s, a.map, lane)
        finally:
            lanes.put(lane)

    passed = failed = 0
    with ThreadPoolExecutor(a.j) as pool:
        for thing, log in zip(things, pool.map(one, things)):
            line, bad, _ = judge(thing, *rows_of(log))
            print(("note " if thing in unjudged else "FAIL " if bad else "ok   ") + line, flush=True)
            if thing not in unjudged:
                passed += not bad
                failed += bool(bad)
    print("grip scan: %d passed, %d failed" % (passed, failed))
    sys.exit(bool(failed))


if __name__ == "__main__":
    main()
