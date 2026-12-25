#!/usr/bin/env python3
"""limbjobs_test.py <agent> [cases...] -- what a torn-off limb did as one stiff piece it does with its joints (archive/ROUND29.md
"limbsys, the rest of the list"), with limbrip_test.py's room, mock hands and motions (one game a case;
LIMBJOBS_SHOW=1 prints their lines):

  gun     the arm that holds the gun, torn off a living grunt with Quad Damage: the gun comes away.
  strike  a zombie's arm in the hand swung through a grunt: the fist that holds it hurts him (the limb itself strikes nothing),
          and it weighs what an arm does there (its skinned copy's box once made it too heavy for the hand to swing).
          strikeoff: in the off hand; strikestiff: vr_limbs_jointed_max 0; strikehead: the head.
  floor   a limb cut off a grunt, lying on the floor: force grabbed into the hand (vr_grab_gibs 2, which lets gibs be).
  plates  the arm of a grunt in full armour torn off: its two plates come off, as a cut arm's (vr_agarmor_test 5).

Its wear and breaking apart: limb_wear_test.sh. The plates a cut knocks off: vr_agarmor_fx_test.cpp.
"""
import re
import sys

import limbrip_test as lr
from limbrip_test import ARM, bad, GRUNT, HEAD, HELD, QUAD, UPPER, YANK, ZOMBIE, go, go_rel, pull, qvrtest, rg  # noqa: E402

CASES, lr.WANTED = lr.WANTED, []
rg.FILTER += "|gib: |agarmor: |agrunt|gun|force grab|melee|burn|carry|weapon|hurt|damage|smallgib|vr_limb|hand (?:main|off): " + rg.os.environ.get("LIMBJOBS_FILTER", "")
TALLY = qvrtest.Tally("limbjobs")
check = TALLY.check
OFF = HELD + 0.6  # (torn off, the hand still at YANK)
ASIDE = "setpos -300 -200 24 0 0 0;noclip 0"  # (setpos leaves him in noclip: he would grip nothing)
CLEAR = [(OFF, "cmd " + ASIDE)]  # (away from the body)
KEY = re.compile(r"gib: |handslot: main|agarmor: |Burst Rifle (?:not )?taken|force grab|carry: |melee event|test hurt|health|MARK|throw hit|hit for|died|dies|wound: |limb \d+ ")
SHOW, SEED = rg.os.environ.get("LIMBJOBS_SHOW", ""), rg.os.environ.get("LIMBJOBS_SEED", "7")


def show(name):
    if SHOW:
        for l in open(rg.os.path.join(rg.SCRATCH, "raggrab_test_rip_%s.txt" % name)):
            if KEY.search(l) and "not taken by" not in l:
                print("   ", l.strip()[:200])


def say(name, flat, piece="vr_limb (kind 1)"):
    show(name)
    check(lr.torn(flat)[0] == 1 and "hand takes " + piece in flat and not bad(flat), "%s: a limb torn off, in the hand; errors %s" % (name[4:], bad(flat)))
    return flat


def case_gun():
    flat = say("job_gun", go("job_gun", GRUNT, pull({"main": UPPER}, {"main": YANK}, 0.15) + [(3.0, "cmd -grabmain")], QUAD))
    check(re.search(r"(weapon: Burst Rifle taken|thrown: Burst Rifle|throw hit: Burst Rifle)", flat), "gun: it comes away from the torn arm, loose, to be taken")


def strike(name, part=ARM, extra="", other=False, piece="vr_limb (kind 1)", shift=(0.0, 0.0, 0.0)):
    """The piece torn off in the hand (`other`: the off hand), then that hand swung through another grunt
    (`shift`: right, up and back, from where a zombie's left forearm is taken to where this part is)."""
    more = "sv_random_seed " + SEED + ";" + ASIDE + ";wait5;vr_test_spawn 0;vr_test_spawn_dist 44;impulse 241;wait40;setpos -300 0 24 0 0 0;noclip 0;wait10"
    keys = pull({"main": part}, {"main": YANK}, 0.15) + CLEAR + [(OFF + 0.05, "cmd vr_freeze_monsters 1"), (OFF + 0.9, "cmd vr_weight_table"), go_rel(OFF + 1.0, "main", YANK)]
    x = -0.6 if other else 0.6  # (across the body, each hand from its own side)
    start, end = (shift[0] + x, shift[1] + 0.45, shift[2]), (shift[0] - x, shift[1] + 0.35, shift[2] - 0.1)
    keys += [go_rel(OFF + 1.8, "main", start), go_rel(OFF + 2.1, "main", start), go_rel(OFF + 2.25, "main", end)]
    if other:  # (every key's hand the other one)
        swap = {"main": "off", "off": "main"}
        keys = [(t, re.sub(r"(?<![a-z])((?:[+-]grab)?)(main|off)\b", lambda m: m.group(1) + swap[m.group(2)], k)) for t, k in keys]
    flat = say("job_" + name, go("job_" + name, ZOMBIE, keys, more + (";" + extra if extra else ""), wait=300), piece)
    hits = re.findall(r"wound: monster_army bled first: ([\d.]+) damage from (\S+)|melee event: ([^;]*?monster_army)", flat)
    kg = re.search(r"hand %s: \S+ ([\d.]+) kg" % ("off" if other else "main"), flat)
    check(hits, "%s: the hand that holds it hits the other grunt (%s)" % (name, "; ".join(" ".join(h).strip() for h in hits[:3])))
    check(kg and 0.1 < float(kg.group(1)) < 15, "%s: its weight in the hand %s kg (0.1 to 15)" % (name, kg and kg.group(1)))


def case_strike():
    strike("strike")


def case_strikeoff():
    strike("strikeoff", other=True, shift=(-0.4, 0.0, -0.15))


def case_strikestiff():
    strike("strikestiff", extra="vr_limbs_jointed_max 0")


def case_strikehead():
    strike("strikehead", part=HEAD, piece="monster_zombie (kind 1)", shift=(0.2, -0.75, -0.2))


def case_floor():
    """A limb cut off a grunt, lying on the floor 70 units ahead: pointed at, flicked and caught (grip_gap_test.py's take)."""
    down, up = "main 0.100 1.300 -0.450 36 0 0", "main 0.100 1.600 -0.450 36 0 0"
    keys = [(0, "off -0.350 1.100 -0.200 70 0 0"), (0, "main 0.100 1.300 -0.450 70 0 0"), (0.2, "cmd vr_rigid_place vr_limb main 70 0 0"),
            (1.6, "main 0.100 1.300 -0.450 70 0 0"), (1.8, down), (2.0, "cmd +attack"), (2.7, down), (2.8, up), (3.0, "cmd +grabright"),
            (3.0, "cmd vr_mock_button main grip 1"), (4.4, "cmd vr_weight_table"), (4.5, "cmd vr_limb_list"), (4.6, up)]
    flat = go("job_floor", GRUNT, keys, "vr_limb_test 4;wait60;" + ASIDE + ";wait10;vr_grab_gibs 2", wait=400)
    kg = re.search(r"hand main: (\S+) ([\d.]+) kg", flat)
    show("job_floor")
    check("force grab: caught" in flat and "main hand takes vr_limb (kind 1)" in flat and kg and "#limb" in kg.group(1) and not bad(flat),
          "floor: a limb on the floor force grabbed into the hand (%s kg); errors %s" % (kg and kg.group(2), bad(flat)))


def case_plates():
    """An armoured grunt's arm torn off: its two plates come off, as a cut arm's."""
    armour = ASIDE + ";wait5;vr_agarmor_test 2;wait40;setpos -208 -200 24 0 0 0;noclip 0;wait10;" + QUAD
    flat = say("job_plates", go("job_plates", GRUNT, pull({"main": UPPER}, {"main": YANK}, 0.15), armour))
    off = re.search(r"agarmor: monster_army's cut dislodged (\d+) plates \(pieces (\d+) -> left (\d+)\)", flat)
    check(off and off.group(1) == "2", "plates: the torn arm's two come off (%s)" % (off and off.group(0)))


def main():
    TALLY.reset()
    for c in CASES or [n[5:] for n in list(globals()) if n.startswith("case_")]:
        globals()["case_" + c]()
    return TALLY.verdict()


if __name__ == "__main__":
    sys.exit(main())
