#!/usr/bin/env python3
"""limbrip_test.py <agent> [cases...] -- a held enemy's limb torn off by the hands (vr_foegrab_rip; archive/ROUND29.md "limbrip"),
with raggrab_test.py's room, mock hands and motions (one game a case; vr_mock_play, tracking space: x right, y up).

Torn (the limb in the hand, the enemy dead, one kill, a zombie for good):
  arm      a zombie's arm, one hand, 0.9 m away in 0.15 s (6 m/s).
  arm2     the same arm pulled 0.4 m in 0.2 s (2 m/s) with the other hand on its chest and going the other way the same.
  leg      its lower leg yanked.          head     its head yanked.
  both     both arms: each hand in turn tears its own (the second off the body the first killed).
  elbow    both hands on one arm, pulled apart: it gives at the elbow, or higher.
  quad     a grunt's arm with Quad Damage.   berserk  with Berserk (vr_foegrab_berserk).
  ogre     armed and stock ogres require Quad Damage or Berserk in powerup mode.
  kinds    a knight's, an enforcer's, a death knight's, AD's death guard's and crossbow knight's arm with Quad: torn;
           with no powerup: not.
  always   a grunt's arm at Tear Limbs Off: Always.
  slow     the zombie's arm at a 0.3 time scale: the hand's own speed counts, the same yank (slowed once it is held).
  seat2    flat, by the second seat of a splitscreen coop game.
  flat     flat-screen play: a zombie knocked down, held with Grab, the punch key.
Not torn:
  none     a grunt's arm, the hard yank, no powerup: "it holds".     off   a zombie's, at Off.
  pull     a zombie's arm pulled 0.7 m in 0.4 s (1.75 m/s), and arm2's motion with one hand only.
  together a zombie by the chest and an arm, both hands thrown the same way at 4 m/s (a throw).
  drag     a zombie dragged by the arm with the stick for 1.5 s.   turn  held by the arm, stick turns, smooth and snapped.
  spin     held by the arm at arm's length, the player turning round on the spot, 300 degrees a second.
  flatnone flat-screen play: a grunt held so, no powerup: "it holds".
  corpsedrag, corpselift, corpsethrow   a grunt's corpse at Always: dragged by the arm with the stick, lifted by it with both
           hands and held up, lifted and thrown: it keeps the arm.
  corpsenone   a grunt's corpse yanked, no powerup: "it holds".
Torn off a body that was dead when it was taken (vrtesthall_2026-12-24_20-28-23), no kill more:
  bend, bendcorpse, bendzombie   the arm torn off a living grunt, a grunt's corpse and a zombie bends at its elbow in the hand,
           within its limit, its joints together, and comes to rest on the floor let go of (limbsys).
  bendsave   the bends through a save and its load.   bendtwo   held by both its parts, a hand each: it bends between them.
  corpse   a grunt's corpse, at Always.   corpseberserk  with Berserk.   corpsezombie   a zombie whose arm was torn off (it died
           of it), let go of, its other arm taken where it lies and yanked.
"""
import math
import re
import sys

sys.argv[2:], WANTED = [], sys.argv[2:]  # (raggrab_test reads its cases from here: none)
import raggrab_test as rg  # noqa: E402
from raggrab_test import GRUNT, REST, TORSO2, bad, motion, qvrtest  # noqa: E402

ZOMBIE = 2
ARM, OTHER_ARM, UPPER, SHIN, HEAD, CHEST = "forearm_l", "forearm_r", "upperarm_l", "shin_l", "head", "chest"
HELD = 0.95  # s: the hands are on (hold)
rg.FILTER += "|limbs:|decap:|carry:|kills|frothing|limb \\d|limb:|vr_limb_list"
TALLY = qvrtest.Tally("limbrip")
verdict = TALLY.check
EXTRA = "vr_foegrab_rip 1;tune vr_foegrab_raggrab_free 10;tune vr_debug_carry 2;vr_debug_carry 2;vr_foegrab_debug 2"


def hold(spots, anchor=TORSO2):
    """The keys that put each hand of `spots` ({"main" or "off": the ragdoll part its name begins with}) on that part: the off
    hand takes the chest first (it becomes a ragdoll), then the main hand its part, then the off hand its own (CHEST: it
    stays) or lets go. All done at HELD s."""
    put = lambda hand, p: "cmd vr_mock_hand %s %.3f %.3f %.3f" % (hand, *p)  # (a hand's motion keys are all rel or none)
    keys = [(0, put("main", REST)), (0, put("off", anchor)), (0.25, "cmd +graboff")]
    keys += [(0.45, "cmd vr_mock_hand_to main ragdoll " + spots["main"]), (0.48, "cmd +grabmain")]
    if spots.get("off") != CHEST:
        keys += [(0.6, "cmd -graboff")]
        keys += [(0.7, "cmd vr_mock_hand_to off ragdoll " + spots["off"]), (0.73, "cmd +graboff")] if spots.get("off") else [(0.62, put("off", REST))]
    return keys


def go_rel(t, hand, d):
    return (t, "rel %s %.3f %.3f %.3f" % (hand, *d))


def go(name, mon, keys, extra="", wait=260, end="", before=""):
    path = motion("limbrip_" + name, keys)
    return rg.run("rip_" + name, before + rg.pre(mon, extra=EXTRA + (";" + extra if extra else "")) +
                  f";vr_mock_play {path};wait{wait};{end}echo MARK end;vr_ragdoll_list;wait600;echo MARK late;vr_ragdoll_list;"
                  "toggleconsole;quit")


def pull(spots, moves, dur, t0=HELD):
    keys = hold(spots)
    for hand, d in moves.items():
        keys += [go_rel(t0, hand, (0, 0, 0)), go_rel(t0 + dur, hand, d)]
    return keys


def torn(flat):
    """(tears, of them killing, the kills after the last)"""
    lines = re.findall(r"pulls at .*? ahead of it: (torn off, it dies|torn off|it holds[^;]*); (\d+) kills", flat)
    t = [l for l in lines if l[0].startswith("torn")]
    return len(t), sum(1 for l in t if "dies" in l[0]), int(t[-1][1]) if t else 0


def in_hand(flat, what="vr_limb"):
    return len(re.findall(r"handslot: \w+ hand takes " + what, flat))


def is_torn(name, flat, mon, n=1, piece="vr_limb", kills=1):
    cls, num = rg.taken(flat)
    tears, dead, count = torn(flat)
    back = "rises through its get-up" in flat[flat.find("pulls at"):]
    verdict(cls and tears == n and dead == 1 and count == kills and in_hand(flat, piece) == n and not back and
            "clash" not in flat and "mismatch" not in flat and not bad(flat),
            f"{name}: {cls} taken, {tears} of {n} torn off, {dead} dying of it, {count} kills, {in_hand(flat, piece)} in the hands, "
            f"rises again {back}, errors {bad(flat)}")


def not_torn(name, flat, held=None):
    cls, num = rg.taken(flat)
    tears = torn(flat)[0]
    ok = held is None or (held in flat)
    verdict(cls and not tears and not re.search(r"limbs: \S+'s limb|beheaded", flat) and ok and not bad(flat),
            f"{name}: {cls} taken, {tears} torn off{'' if held is None else ', ' + held + ': ' + str(ok)}, errors {bad(flat)}")


YANK = (0.75, 0.25, 0.42)  # 0.9 m
HARD = pull({"main": ARM}, {"main": YANK}, 0.15)
GRUNT_HARD = pull({"main": UPPER}, {"main": YANK}, 0.15)  # (its forearm holds its gun: the hand may take that)
PART = {"main": (0.4, 0.05, 0.0), "off": (-0.4, 0.0, 0.05)}
QUAD = "impulse 255"


def case_arm():
    is_torn("a zombie's arm, a hard yank", go("arm", ZOMBIE, HARD), ZOMBIE)


def case_arm2():
    is_torn("its arm, the hands parting", go("arm2", ZOMBIE, pull({"main": ARM, "off": CHEST}, PART, 0.2)), ZOMBIE)


def case_leg():
    is_torn("its leg", go("leg", ZOMBIE, pull({"main": SHIN}, {"main": (0.2, -0.05, 0.9)}, 0.15)), ZOMBIE)


def case_head():
    is_torn("its head", go("head", ZOMBIE, pull({"main": HEAD}, {"main": (0.1, 0.75, 0.5)}, 0.15)), ZOMBIE, piece="monster_zombie .kind 1")


def case_both():
    keys = pull({"main": ARM, "off": OTHER_ARM}, {"main": YANK}, 0.15)
    keys += [go_rel(HELD + 0.3, "off", (0, 0, 0)), go_rel(HELD + 0.45, "off", (-0.75, 0.25, 0.42))]
    is_torn("both its arms, one after the other", go("both", ZOMBIE, keys), ZOMBIE, n=2)


def case_elbow():
    flat = go("elbow", ZOMBIE, pull({"main": ARM, "off": UPPER}, {"main": (0.35, -0.3, 0.1), "off": (-0.35, 0.2, 0.0)}, 0.2))
    is_torn("both hands on one arm, parting", flat, ZOMBIE)


def case_quad():
    is_torn("a grunt's arm with Quad Damage", go("quad", GRUNT, GRUNT_HARD, QUAD), GRUNT)


def case_berserk():
    is_torn("a grunt's arm with Berserk", go("berserk", GRUNT, GRUNT_HARD, "vr_foegrab_berserk 60"), GRUNT)


def case_ogre():
    # Moving the mock hand instantly to the upper arm can itself register as a yank.
    # Arm the detector after both grips have settled and before the measured pull.
    arm = GRUNT_HARD
    leg = pull({"main": SHIN}, {"main": (0.2, -0.05, 0.9)}, 0.15)
    enable = [(HELD - 0.2, "cmd vr_foegrab_rip 1")]
    for model, mon in (("vrogre", "monster_vr_ogre"), ("ogre", "monster_ogre")):
        for label, power, keys in (("quad", QUAD, arm), ("berserk", "vr_foegrab_berserk 60", arm),
                                   ("none", "", arm), ("leg", QUAD, leg)):
            name = model + "_" + label
            flat = go(name, mon, keys + enable, "vr_foegrab_rip 0;" + power, before="vr_agogre 0;")
            if power:
                is_torn(name, flat, mon)
                verdict(f"progs/{model}.mdl#limb" in flat, f"{name}: piece from the expected ogre model")
                if label == "leg":
                    verdict("held by its shin_l" in flat, f"{name}: the hand kept the leg")
            else:
                not_torn(name, flat, held="it holds (no Quad Damage, no Berserk)")


def case_kinds():
    """Each kind with Quad Damage: torn; with no powerup: it holds. (AD's two are knights by class here, by their own
    models: drawn from "<name>.mdl", its rig made once a game.)"""
    knight = pull({"main": "arm_l"}, {"main": YANK}, 0.15)  # (its rig has one part an arm)
    for name, mon in (("knight", 5), ("enforcer", 8), ("hknight", "monster_hell_knight"), ("dguard", "ad_monster_dguard"),
                      ("dcrossbow", "ad_monster_dcrossbow")):
        hard = knight if name == "knight" else GRUNT_HARD
        flat = go("kind_" + name, mon, hard, QUAD)
        if name.startswith("d") and name + ".mdl" not in flat:
            verdict(False, f"{name}: {rg.taken(flat)[0]} taken, not its model")
        is_torn(f"{name}'s arm with Quad Damage", flat, mon)
        not_torn(f"{name}'s arm, no powerup", go("kind_" + name + "_none", mon, hard), held="it holds (no Quad Damage, no Berserk)")


def case_always():
    is_torn("a grunt's arm, at Always", go("always", GRUNT, GRUNT_HARD, "vr_foegrab_rip 2"), GRUNT)


def case_slow():
    is_torn("a zombie's arm in slow motion", go("slow", ZOMBIE, HARD + [(HELD - 0.05, "cmd vr_timescale 0.3")], wait=800), ZOMBIE)


def case_none():
    not_torn("a grunt's arm, no powerup", go("none", GRUNT, GRUNT_HARD), held="it holds (no Quad Damage, no Berserk)")


def case_off():
    not_torn("a zombie's arm, at Off", go("off", ZOMBIE, HARD, "vr_foegrab_rip 0"))


def case_pull():
    not_torn("a zombie's arm, a firm pull", go("pull", ZOMBIE, pull({"main": ARM}, {"main": (0.55, 0.2, 0.38)}, 0.4)))
    not_torn("one hand of the two hands' pull", go("pull1", ZOMBIE, pull({"main": ARM}, {"main": PART["main"]}, 0.2)))


def case_together():
    d = (0.7, 0.0, 0.4)
    not_torn("both hands thrown the same way", go("together", ZOMBIE, pull({"main": ARM, "off": CHEST}, {"main": d, "off": d}, 0.2)))


def case_drag():
    keys = hold({"main": ARM}) + [(HELD, "cmd vr_mock_stick off 0 -1"), (HELD + 1.5, "cmd vr_mock_stick off 0 0")]
    not_torn("dragged by the arm with the stick", go("drag", ZOMBIE, keys, wait=300))


def case_turn():
    keys = hold({"main": ARM}) + [(HELD, "cmd vr_mock_stick main 1 0"), (HELD + 0.5, "cmd vr_mock_stick main 0 0")]
    not_torn("turning with the stick", go("turn", ZOMBIE, keys, "vr_snap_turn 0;vr_turn_speed 8"))
    not_torn("a snap turn", go("snapturn", ZOMBIE, keys, "vr_snap_turn 90"))


def case_spin():
    keys = hold({"main": ARM})
    r = 0.9  # (the arm held this far ahead of the head)
    for i in range(0, 11):  # (the head turns with the hand: 180 degrees to the right in 0.6 s)
        a = math.radians(18 * i)
        t = HELD + 0.06 * i
        keys += [go_rel(t, "main", (r * math.sin(a), 0, r - r * math.cos(a))), (t, f"cmd vr_mock_look 0 {-18 * i}")]
    not_torn("the player turning round on the spot", go("spin", ZOMBIE, keys))


DEAD = "vr_test_kill 1;wait300;setpos -196 -8 24 0 0 0"  # (shot, lying still; the player beside it)


def grab_dead(part, both=False):
    """The main hand (`both`: the off hand on the other arm too) takes the lying body's `part`; done at HELD s."""
    put = lambda hand, p: "cmd vr_mock_hand %s %.3f %.3f %.3f" % (hand, *p)
    keys = [(0, put("main", REST)), (0, put("off", REST)), (0.45, "cmd vr_mock_hand_to main ragdoll " + part), (0.48, "cmd +grabmain")]
    return keys + ([(0.5, "cmd vr_mock_hand_to off ragdoll " + OTHER_ARM), (0.53, "cmd +graboff")] if both else [])


def corpse_torn(name, flat, tears=1):
    t, dead, _ = torn(flat)
    verdict(t == tears and dead == 0 and in_hand(flat) == tears and "clash" not in flat and not bad(flat),
            f"{name}: {t} of {tears} torn off, {dead} dying of it, {in_hand(flat)} in the hands, errors {bad(flat)}")


def corpse_whole(name, flat, held=None):
    holds = len(re.findall(r"held by client", flat))
    verdict(not torn(flat)[0] and "limbs: monster_army's limb" not in flat and holds and (held is None or held in flat) and not bad(flat),
            f"{name}: {torn(flat)[0]} torn off, held at {holds} looks, errors {bad(flat)}")


def look(t):
    return (t, "cmd vr_ragdoll_list")


BENDS = re.compile(r"limb (\d+) \S+: (\d+) parts, root (\w+), (\w+)(, asleep)?, gap ([\d.]+);((?: \w+ -?\d+ deg \([^)]*\))*)")


def bends(flat):
    """vr_limb_list's looks, in order: (root part, held/loose/stiff, asleep, widest gap, {part: (bend, lower, upper)})."""
    out = []
    for m in BENDS.finditer(flat):
        parts = {n: (float(a), float(lo), float(hi)) for n, a, lo, hi in
                 re.findall(r"(\w+) (-?\d+) deg \(\w+ (-?\d+)\.\.(-?\d+)\)", m.group(7))}
        out.append((m.group(3), m.group(4), bool(m.group(5)), float(m.group(6)), parts))
    return out


def bend_keys(keys, t):
    """Torn off, the main hand holds still, turned over twice, a look each 0.1 s; let go of at t + 3."""
    looks = [(t + 0.1 * i, "cmd vr_limb_list") for i in range(1, 30)]
    turns = [(t + 0.8, "cmd vr_mock_hand_turn main 0 0 90"), (t + 1.6, "cmd vr_mock_hand_turn main 80 0 0"), (t + 2.3, "cmd vr_mock_hand_turn main -80 0 0")]
    return keys + looks + turns + [(t + 3.0, "cmd -grabmain")] + [(t + 3.0 + i, "cmd vr_limb_list") for i in range(1, 8)]


def bent(name, flat, elbow="forearm"):
    looks = bends(flat)
    held = [l for l in looks if l[1] == "held"]
    angles = [(p[0], max(abs(p[1]), abs(p[2]))) for l in looks for n, p in l[4].items() if n.startswith(elbow)]
    most = max((a for a, _ in angles), default=0)
    over = max((a - top for a, top in angles), default=0)
    gap = max((l[3] for l in looks), default=99)
    verdict(torn(flat)[0] == 1 and len(held) > 10 and most > 25 and over < 8 and gap < 1.5 and looks[-1][1] == "loose" and looks[-1][2]
            and not bad(flat),
            f"{name}: {len(held)} looks in the hand by its {held[-1][0] if held else '-'}, the elbow bent {most:.0f} deg at most "
            f"({over:.0f} past its limit), joints {gap:.2f} units apart at most, at rest on the floor: {bool(looks) and looks[-1][2]}")


def case_bend():
    flat = go("bend", GRUNT, bend_keys(GRUNT_HARD, HELD + 0.6), QUAD, wait=900)
    bent("a living grunt's arm torn off", flat)


def case_bendcorpse():
    yank = grab_dead(UPPER) + [go_rel(HELD, "main", (0, 0, 0)), go_rel(HELD + 0.15, "main", YANK)]
    bent("a grunt's corpse's arm", go("bendcorpse", GRUNT, bend_keys(yank, HELD + 0.6), "vr_foegrab_rip 2;" + DEAD, wait=900))


def case_bendzombie():
    bent("a zombie's arm", go("bendzombie", ZOMBIE, bend_keys(HARD, HELD + 0.6), wait=900))


def case_bendsave():
    """Let go of and at rest, saved and loaded: the same bends."""
    flat = go("bendsave", ZOMBIE, bend_keys(HARD, HELD + 0.6), wait=900, end="vr_limb_list;save limbbend;wait10;load limbbend;wait3;vr_limb_list;")
    looks = bends(flat)
    before = [l for l in looks[:-1] if l[1] == "loose"][-1:] or [("-", "-", False, 0, {})]
    after = looks[-1] if looks else ("-", "-", False, 0, {})
    off = max((abs(after[4][n][0] - before[0][4][n][0]) for n in before[0][4] if n in after[4]), default=999)
    verdict(len(looks) > 2 and off <= 4 and after[0] == before[0][0] and not bad(flat),
            f"a zombie's arm on the floor saved and loaded: its {after[0]} the part it is, its bends {off:.0f} deg off what they were "
            f"({ {n: p[0] for n, p in before[0][4].items()} })")


def case_bendtwo():
    """Held by its forearm, the other hand takes the upper arm: both keep it, and it bends as the hands come together."""
    t = HELD + 0.6
    keys = HARD + [(HELD + 0.25, "cmd vr_mock_hand_turn main 180 0 0"), (t, "cmd vr_mock_hand_to off ragdoll " + UPPER), (t + 0.1, "cmd +graboff")]  # (out of its middle first: a palm on it)
    keys += [go_rel(t + 0.02, "off", (0, 0, 0)), go_rel(t + 0.08, "off", (0.0, 0.0, 0.0))]
    keys += [(t + 0.5, "cmd echo MARK apart"), (t + 0.5, "cmd vr_limb_list"), (t + 0.5, "cmd vr_foegrab_status")]
    # (4 units left, 3 up; keys of the motion's own: a glide's end puts the hand back where the motion has it.)
    keys += [go_rel(t + 0.6, "off", (0, 0, 0)), go_rel(t + 0.95, "off", (-0.10, 0.075, 0.0))]
    keys += [(t + 1.6, "cmd echo MARK together"), (t + 1.6, "cmd vr_limb_list")]
    keys += [(t + 1.8, "cmd -grabmain"), (t + 2.2, "cmd echo MARK one"), (t + 2.2, "cmd vr_limb_list")]
    flat = go("bendtwo", ZOMBIE, keys, "vr_gib_destroy 0;vr_carry_two_hands_drift 30;tune vr_carry_two_hands_drift 30", wait=400)  # (the hand leaps to it: no blow)
    looks = bends(flat) + [("-", "-", False, 99, {})] * 3
    a, b, c = ([l] for l in looks[:3])
    turn = max((abs(a[0][4][n][0] - b[0][4][n][0]) for n in a[0][4] if n in b[0][4]), default=0)
    verdict(a[0][1] == b[0][1] == c[0][1] == "held" and turn > 15 and max(a[0][3], b[0][3]) < 1.5 and "dropped" not in flat and not bad(flat),
            f"a zombie's arm in both hands: {a[0][1]}, {b[0][1]}, then in one {c[0][1]}; the elbow turned {turn:.0f} deg as the hands "
            f"moved, its joints {max(a[0][3], b[0][3]):.2f} units apart at most")


def case_corpse():
    yank = grab_dead(UPPER) + [go_rel(HELD, "main", (0, 0, 0)), go_rel(HELD + 0.15, "main", YANK)]
    corpse_torn("a grunt's corpse, its arm yanked", go("corpse", GRUNT, yank, "vr_foegrab_rip 2;" + DEAD))


def case_corpseberserk():
    yank = grab_dead(UPPER) + [go_rel(HELD, "main", (0, 0, 0)), go_rel(HELD + 0.15, "main", YANK)]
    corpse_torn("a grunt's corpse with Berserk", go("corpseberserk", GRUNT, yank, DEAD + ";vr_foegrab_berserk 60"))


def case_corpsenone():
    yank = grab_dead(UPPER) + [look(HELD - 0.02), go_rel(HELD, "main", (0, 0, 0)), go_rel(HELD + 0.15, "main", YANK)]
    corpse_whole("a grunt's corpse, no powerup", go("corpsenone", GRUNT, yank, DEAD), "it holds (no Quad Damage, no Berserk)")


def case_corpsezombie():
    keys = HARD + [(HELD + 0.6, "cmd -grabmain"), (HELD + 2.8, "cmd setpos -268 -44 24 0 0 0"), (HELD + 3.0, "cmd vr_ragdoll_list")]
    keys += [(HELD + 3.05, "cmd vr_mock_hand_to off ragdoll " + "upperarm_r"), (HELD + 3.1, "cmd +graboff"),
             go_rel(HELD + 3.6, "off", (0, 0, 0)), go_rel(HELD + 3.75, "off", (-0.75, 0.25, 0.42))]
    flat = go("corpsezombie", ZOMBIE, keys, wait=520)
    t, dead, kills = torn(flat)
    verdict(t == 2 and dead == 1 and kills == 1 and in_hand(flat) == 2 and not bad(flat),
            f"a dead zombie's other arm: {t} of 2 torn off, {dead} dying of it, {kills} kills, {in_hand(flat)} in the hands")


def case_corpsedrag():
    keys = grab_dead(ARM) + [(HELD, "cmd vr_mock_stick off 0 -1")] + [look(HELD + 0.3 * i) for i in range(1, 6)]
    keys += [(HELD + 1.6, "cmd vr_mock_stick off 0 0")]
    corpse_whole("a corpse dragged by the arm", go("corpsedrag", GRUNT, keys, "vr_foegrab_rip 2;" + DEAD, wait=300))


def corpse_lifted(both):
    keys = grab_dead(ARM, both)
    for hand in ("main", "off") if both else ("main",):
        keys += [go_rel(HELD, hand, (0, 0, 0)), go_rel(HELD + 0.6, hand, (0, 0.75, 0.1)), go_rel(HELD + 1.6, hand, (0, 0.75, 0.1))]
    return keys + [look(HELD + 0.4), look(HELD + 1.2)]


def case_corpselift():
    for both in (False, True):
        corpse_whole(f"a corpse lifted by {'both arms' if both else 'the arm'}",
                     go(f"corpselift{int(both)}", GRUNT, corpse_lifted(both), "vr_foegrab_rip 2;" + DEAD, wait=320))


def case_corpsethrow():
    for both in (False, True):
        for dist, dur in ((0.8, 0.3), (0.9, 0.22)):
            keys = corpse_lifted(both)
            for hand in ("main", "off") if both else ("main",):
                keys += [go_rel(HELD + 1.7, hand, (0, 0.75, 0.3)), go_rel(HELD + 1.7 + dur, hand, (0, 0.95, 0.3 - dist)),
                         (HELD + 1.7 + dur, "cmd -grab" + hand)]
            corpse_whole(f"a corpse thrown by {'both arms' if both else 'the arm'} at {dist / dur:.1f} m/s",
                         go(f"corpsethrow{int(both)}{int(dur * 100)}", GRUNT, keys, "vr_foegrab_rip 2;" + DEAD, wait=360))


def flatscreen(name, mon, seat=0):
    """Flat-screen play: `mon` knocked down and held with Grab (both hands), then the punch key; `seat` 2: by the
    second splitscreen seat of a local coop game (the first stands by)."""
    by = f"seat {seat} " if seat else ""
    begin = f"coop 1;maxplayers 4;map vrtesthall;wait60;setpos -360 0 24 35 0 0;seat_fill {seat};wait150;god;notarget;" if seat else "map vrtesthall;wait60;"
    script = (f"sv_random_seed 7;{begin}{by}setpos -300 0 24 35 0 0;wait5;{by}noclip 0;wait10;{by}god;{by}notarget;developer 1;"
              f"{EXTRA};vr_test_spawn_facing 1;{by}vr_physics_spawn {mon} 44;wait40;vr_knockdown_test 0;"
              f"wait110;{by}setpos -116 -2 24 60 0 0;wait10;{by}impulse 96;wait40;{by}vr_flat_punch main;wait60;echo MARK end;wait600;"
              "vr_ragdoll_list;toggleconsole;quit")
    out = rg.testbatch.run_sh(rg.AGENT, ["-ExtraArgs", "-flatscreenmode -noudp" if seat else "-flatscreenmode", "-Script", script, "-Filter", rg.FILTER + "|flat grab",
                                         "-Timeout", "300"]).replace("\r", "")
    with open(rg.os.path.join(rg.SCRATCH, f"raggrab_test_rip_{name}.txt"), "w") as f:
        f.write(out)
    return " ".join(out.split())


def case_flat():
    flat = flatscreen("flat", "monster_zombie")
    tears, dead, count = torn(flat)
    verdict(tears == dead == count == in_hand(flat) == 1 and "rises through its get-up" not in flat[flat.find("pulls at"):] and not bad(flat),
            f"flat-screen, a held zombie, the punch key: {tears} torn off, {dead} dying of it, {count} kills, {in_hand(flat)} in the hands")


def case_seat2():
    flat = flatscreen("seat2", "monster_zombie", seat=2)
    is2 = "player 2's" in flat
    tears, dead, count = torn(flat)
    verdict(tears == dead == count == 1 and is2 and not bad(flat),
            f"splitscreen's second seat, a held zombie, the punch key: {tears} torn off, by the second seat {is2}, {count} kills")


def case_flatnone():
    flat = flatscreen("flatnone", "monster_army")
    held = "it holds (no Quad Damage, no Berserk)" in flat
    verdict(held and not torn(flat)[0] and not bad(flat), f"flat-screen, a held grunt, no powerup: it holds {held}, {torn(flat)[0]} torn off")


def main():
    TALLY.reset()
    for c in WANTED or [n[5:] for n in list(globals()) if n.startswith("case_")]:
        globals()["case_" + c]()
    return TALLY.verdict()


if __name__ == "__main__":
    sys.exit(rg.testbatch.two_pass(rg.AGENT, "limbrip_test", main))
