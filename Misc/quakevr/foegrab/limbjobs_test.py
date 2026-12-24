#!/usr/bin/env python3
"""limbjobs_test.py <agent> [cases...] -- what a torn-off limb did as one stiff piece it does with its joints (ROUND29.md
"limbsys, the rest of the list"), with limbrip_test.py's room, mock hands and motions (one game a case;
LIMBJOBS_SHOW=1 prints their lines):

  gun     the arm that holds the gun, torn off a living grunt with Quad Damage: the gun comes away.
  strike  a grunt's arm in the hand swung through another grunt: the fist that holds it hurts him (the limb itself strikes nothing).

Its wear and breaking apart: limb_wear_test.sh. The plates a cut knocks off: vr_agarmor_fx_test.cpp.
"""
import re
import sys

import limbrip_test as lr
from limbrip_test import bad, GRUNT, HARD, HELD, QUAD, UPPER, YANK, ZOMBIE, go, go_rel, pull, qvrtest, rg  # noqa: E402

CASES, lr.WANTED = lr.WANTED, []
rg.FILTER += "|gib: |agarmor: |agrunt|gun|force grab|melee|burn|carry|weapon|hurt|damage|smallgib|vr_limb"
TALLY = qvrtest.Tally("limbjobs")
check = TALLY.check
OFF = HELD + 0.6  # (torn off, the hand still at YANK)
ASIDE = "setpos -300 -200 24 0 0 0;noclip 0"  # (setpos leaves him in noclip: he would grip nothing)
CLEAR = [(OFF, "cmd " + ASIDE)]  # (away from the body)
KEY = re.compile(r"gib: |handslot: main|agarmor: |Burst Rifle (?:not )?taken|force grab|carry: |melee event|test hurt|health|MARK|throw hit|hit for|died|dies|wound: |limb \d+ ")
SHOW, SEED = rg.os.environ.get("LIMBJOBS_SHOW", ""), rg.os.environ.get("LIMBJOBS_SEED", "7")


def say(name, flat):
    if SHOW:
        for l in open(rg.os.path.join(rg.SCRATCH, "raggrab_test_rip_%s.txt" % name)):
            if KEY.search(l) and "not taken by" not in l:
                print("   ", l.strip()[:200])
    check(lr.torn(flat)[0] == 1 and lr.in_hand(flat) == 1 and not bad(flat), "%s: a limb torn off, in the hand; errors %s" % (name[4:], bad(flat)))
    return flat[flat.find("hand takes vr_limb"):]


def case_gun():
    flat = say("job_gun", go("job_gun", GRUNT, pull({"main": UPPER}, {"main": YANK}, 0.15) + [(3.0, "cmd -grabmain")], QUAD))
    check(re.search(r"(weapon: Burst Rifle taken|thrown: Burst Rifle|throw hit: Burst Rifle)", flat), "gun: it comes away from the torn arm, loose, to be taken")


def case_strike():
    other = "sv_random_seed " + SEED + ";" + ASIDE + ";wait5;vr_test_spawn 0;vr_test_spawn_dist 44;impulse 241;wait40;setpos -300 0 24 0 0 0;noclip 0;wait10"
    keys = HARD + CLEAR + [go_rel(OFF + 1.0, "main", YANK), go_rel(OFF + 1.3, "main", (0.6, 0.45, 0.0)), go_rel(OFF + 1.7, "main", (0.6, 0.45, 0.0)),
                           go_rel(OFF + 1.85, "main", (-0.6, 0.35, -0.1))]
    flat = say("job_strike", go("job_strike", ZOMBIE, keys, other, wait=300))
    hits = re.findall(r"wound: monster_army bled first: ([\d.]+) damage from (\S+)|melee event: ([^;]*?monster_army)", flat)
    check(hits, "strike: the limb in the hand hits the other grunt (%s)" % "; ".join(" ".join(h).strip() for h in hits[:3]))


def main():
    TALLY.reset()
    for c in CASES or [n[5:] for n in list(globals()) if n.startswith("case_")]:
        globals()["case_" + c]()
    return TALLY.verdict()


if __name__ == "__main__":
    sys.exit(main())
