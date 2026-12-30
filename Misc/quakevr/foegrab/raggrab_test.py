#!/usr/bin/env python3
"""raggrab_test.py <agent> [cases...] -- limb grabs (vr_foegrab_ragdoll; archive/ROUND28.md "grabragdoll") with the mock
headset's hands: a supported monster taken by any limb becomes an active ragdoll held there.

Each case is one game on vrtesthall (its dry floor, setpos -300 0 24): a monster spawned 36 units ahead (vr_test_spawn), the mock hands put on it and
gripped, then a vr_mock_play motion moves them (tracking space: x right, y up, -z forward).

  pose     sample the fitted weapon, gaze, voice and panic fire through two sustained lifts.
  wake     taking an unaware monster by a limb with notarget on, both AI modes.
  fight    pull an armed grunt over by its leg, with held fire on and off.
  liftgun  lift a grunt by its leg and yank its gun, then lift by the arm, let it shoot and knock the gun loose.
  dog      the dog takes a light one-handed pull by a paw, rear leg, chest and head, and gets up.
  arm      a grunt not notarget (it shoots at you): the main hand on its arm, pulled 0.6 m aside fast and held: it
           becomes an active ragdoll (the limb grab line), staggers and falls ("stagger: N fell").
  weak     taken by the arm and let go at once, unmoved: "it recovers", back into its animation ("recovers from its
           stagger") within 0.5 s of the let-go (its stagger's clock: the let-go's and the recovery's), no fall.
  leg1     one hand below its knee, yanked towards you and up: it goes over (fell), held by the leg; then swung aside
           and let go: its pelvis 40+ units from where it stood.
  leg2     both hands on its legs, the same: held by 2 hands.
  lift     both hands at its torso, lifted 0.45 m up and swung aside, let go: held by 2, its pelvis up 15+ units while
           held, then thrown 40+ units aside.
  knight   one hand on the belly of a grunt, then of a knight (vr_test_spawn 5; RAGGRAB_KNIGHT), the same firm pull (0.7 m in
           0.4 s): the grunt goes over, the knight (its Limb Grab Weight and Balance) catches itself and recovers.
  free     taken by the arm and held still: it breaks free (vr_foegrab_raggrab_free 1.5: "breaks free after 1.5 s held by
           a limb") and recovers.
  off      limb grabs disabled: no live grip or stagger.
  scrag    gentle hold, grounded yank, jumping grab, and takeoff with and without headroom.
  split    pull two grunts off their feet at once, then release them independently.
  water    grip a submerged grunt in vrtesthall and verify it paddles while held.
  neck     a fast twist of a fallen grunt's head snaps its neck. A small turn does not.
  save     taken by the arm, saved and loaded mid-grab: no error, it stands again (recovers) after the load.
  zombie   (foelimbs s2) a zombie (vr_test_spawn 2) taken by the belly, the knight case's firm pull: a limb grab, it goes
           over (easier than a grunt) and is not killed.
  mummy    a mummy (vr_physics_spawn monster_mummy: Dissolution of Eternity's, AD's) the same: a limb grab; SKIP if it
           can't be spawned here (its model not installed).
  miniboss a justice knight (ad_monster_justice, AD's) the same: a limb grab, it stands the pull; SKIP likewise.
           (foeshove s0: "very hard to move") its pelvis led at most 14 units by the hand's 27 (a grunt's goes 19; before
           its firm stance it went all 27).
  minithigh the same pull on its thigh: its footing kept (it lost it to a lifted foot before), not fallen.
  kindlook (foeshove s0) each new kind held by the belly and led 0.3 m aside: at three looks its joints at most 1 unit
           apart (no limb drawn stretched: the mesh is drawn from the parts), its start pose within 3 units rms of the
           animation's (no pop as it is taken).
  ogre     both ogre groups struggle when held after a knockdown and respect their own toggle.
           An upright ogre (vr_test_spawn 1) catches itself during a limb grab (heavy, hard to topple).
  hurt     (foelimbs s3: hurt enemies resist less) the knight case's pull on a knight left with a fifth of its health
           (vr_foegrab_hurt 0.2): its resistance 0.52 of its group's, it goes over where the healthy one catches itself.
  kindsave (foeshove s0) each new kind (zombie, mummy, ogre, mini boss) taken by the belly, saved and loaded mid-grab: its
           stagger begun again after the load, no error; it stands again (the zombie, which gives way held or not,
           may lie: its get-up is zombielife's).
  kindkill each new kind killed in the hand (vr_test_kill 1, a body shot of yours): the ogre and the mini boss a corpse
           held on by that hand (the carry "thrown"), lying where it is let go; the zombie and the mummy, which die
           only by gibbing, gibbed out of the hand. No "handslot: mismatch" line, no hand left holding anything.
  zombielife a zombie pulled over by the belly and let go: it rises (its get-up); hurt for 30 it falls its own fall,
           its health 60 again, and rises; hurt for 100 it is gibbed: never dead otherwise.
  zombieheld a zombie held: hurt for 30 it stays held, its health 60; hurt for 100 it is gibbed out of the hand: the
           hand holds nothing, no "handslot: mismatch" line.
  pain     (foelimbs s3's pain share) a knight hurt for 10 (its pain animation) and taken within it: its resistance
           under 0.5 of its group's (pain 1.00), it goes over to the pull a healthy one stands (`knight`).
  slip     (foelimbs s1: a hold that slips) a knight taken by the belly, then the moving stick held back (you walk away
           from it): the hand slips off it ("slips out of hand") within 1 s of the gap passing vr_foegrab_slip, never
           further off than vr_foegrab_slip_far; it recovers and fights on. RAGGRAB_SLIP_OLD=1: the old rule's
           distances (2.74 m for 0.5 s), to see what he saw.
  yank     the same knight, the hand yanked 0.5 m away and back within 0.2 s: no slip, still held.
  slipfar  the hand gone 1.2 m off in one frame: it slips at once.
  drag     a grunt pulled over by a leg, then dragged with the stick held back for 1.5 s: no slip, still held by the
           hand, its pelvis 100+ units on.
           (His note vrtesthall_2026-12-12_23-43-01's take, its 30 s before the note, starts with the grunt already down
           in both his hands, and a replay's stick-driven path drifts 55 units without it: it can't be re-created by
           vr_motion_play. Its numbers are this case's: a downed grunt dragged at a run by the stick, the hands 10-25
           units from it throughout.)
  shove    (foeshove2, foeshove3: it shoves you off, vr_foegrab_shoveoff) each kind that can be held (grunt, enforcer,
           knight, death knight, AD's death guard and crossbow knight, zombie, mummy, ogre, mini boss; SKIP where it
           can't be spawned) taken by the belly and held still, EVERY SETTING AT ITS DEFAULT: at its group's time (a
           grunt's 4 s, a knight's 3.2, a death knight's 2.4, a mini boss's 1.6) it winds up ("shove-off: ... winds
           up": the tell, 0.3 s or more before the push), the push lands, the hand holds nothing, you slid back 10+
           units (the body's slide), it did not fall and is back in its animation. Which arms: the Shove keys for the
           armed kinds, its own arms for the zombie, mummy, ogre and mini boss. (The zombie gives way before its time.)
  shovehand (foeshove3) a grunt and a crossbow knight held by a hand that moves, at the defaults: a natural hand (3 cm
           about, 0.3 m/s at most: his hand's own motion standing with a grip) and a struggling one (12 cm to and fro
           at 1.5 Hz, 1.1 m/s at its peaks): neither is a yank ("yanked" never printed), it shoves at its time, stands
           (the grunt in the struggling hand goes over at about 3 s instead: toppled by the struggle, no shove).
  shovetopple a grunt pulled over (the knight case's pull) and held on past its time: no shove, no break-free, still
           held by the hand.
  shovesteep (these on an enforcer, its time at 1.5 s) held with its lean limit for a shove at a tenth
           (vr_foegrab_shove_lean 0.1): "too steep ... its wind-up waits"; none begun, or only as it stood that straight.
  shoveyank a real yank in its wind-up, at the default speed: the hand 0.6 m aside in 0.2 s (3 m/s): "called off ...
           yanked (the hand ...)", nothing lands within its time from the yank (or the enforcer is over).
  shoveletgo let go of during the wind-up: called off ("let go of"), no push.
  shovesave saved and loaded during the wind-up: no error, nothing lands after the load, no hand holds it, it stands.
  shoveoff vr_foegrab_shoveoff 0: the old timed break-free ("breaks free after 1.5 s held by a limb"), no wind-up.
  pull     (foeshove4: a firm pull's own rule, vr_foegrab_raggrab_pull and _pull_speed times the kind's footing) by the
           belly: a grunt (armed, as a map's) pulled 0.7 m in 0.4 s is "pulled off its feet" and over within 0.6 s of
           the pull's start (origin/next: 2.05 s, a still hand's 2.16), by 0.5 m in 0.25 s too; an enforcer stands
           that shorter pull (no "pulled off") and goes over to the 0.7 m one; a knight and an ogre stand the 0.7 m
           pull, a death knight a 0.6 m jerk in 0.15 s; a grunt led slowly (0.7 m in 1.4 s) and one pulled 0.3 m is
           not "pulled off its feet".
  fiend    (foerigs: the fiend, held by a limb only: nothing else of its is an active ragdoll) taken by the chest, the
           knight case's firm pull: a limb grab, it stands (very heavy) and recovers when let go; at a fifth of its
           health the same pull takes it over, and let go it gets up by the blended get-up (no "rises through"), afoot
           again; both hands on its arms: held by 2 hands; killed
           with no hand on it: its death is not an active one ("active death" never printed), as before.
           Its kindlook, kindsave, kindkill and shove (a thrash, 1.2 s held) run with the other kinds' cases.
  still    (foeshove4) with held fire off, a grunt, an enforcer and an armed knight held 3 times each (TAKES) in a still hand and
           in a slightly moving one (3 cm about): never "pulled off", never over before its time: each shoves at its
           time and stands.
"""
import os
import math
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "testbatch"))
import testbatch  # noqa: E402
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import qvrtest  # noqa: E402  (the tests' library: Misc/quakevr/qvrtest.py)

os.environ.setdefault("TB_NODRAW", "1")

AGENT = sys.argv[1] if len(sys.argv) > 1 else "menuvis"
TREE = f"C:/OHWorkspace/qvr-agents/{AGENT}"
CASES = sys.argv[2:] or ["scrag", "split", "water", "neck", "pull", "still", "shove", "shovehand", "shovetopple", "shovesteep", "shoveyank", "shoveletgo", "shovesave", "shoveoff", "fight", "pose", "wake", "arm", "weak", "leg1", "leg2", "lift", "knight", "free", "off", "save", "slip", "yank", "slipfar",
                         "drag", "zombie", "ogre", "hurt", "mummy", "miniboss", "pain", "kindsave", "kindkill", "zombielife",
                         "zombieheld", "minithigh", "kindlook", "fiend", "liftgun", "dog"]
MOTIONS = os.path.join(TREE, "quakevr", "motions")
SCRATCH = os.path.join(TREE, "scratch")
GRUNT, KNIGHT = 0, int(os.environ.get("RAGGRAB_KNIGHT", "5"))


FIEND = "monster_demon1"
DIST = {FIEND: 44, "monster_dog": 42}  # (units ahead: a fiend's head is 33 units ahead of its origin)


# Frames from the spawn to the take: each finds it at another frame of its idle, so at another part of its body. One take
# alone changes with anything in the map (its entity's number moves its thinks): the hall's buttons gone, 1b82180398.
TAKES = (40, 49, 58)


def pre(mon=GRUNT, notarget=True, extra="", take=40):
    return ("sv_random_seed 7;map vrtesthall;wait60;setpos -300 0 24 0 0 0;wait5;noclip 0;wait10;god;" + ("notarget;" if notarget else "") +
            "developer 1;vr_foegrab_debug 1;vr_knockdown_debug 1;vr_debug_ragdoll 1;vr_foegrab_leniency 8;" +
            (f"vr_test_spawn_facing 1;vr_physics_spawn {mon} {DIST.get(mon, 36)};wait{take}" if isinstance(mon, str) else
             f"vr_test_spawn {mon};vr_test_spawn_dist 36;impulse 241;wait{take}") + (";" + extra if extra else ""))


TALLY = qvrtest.Tally("raggrab")
verdict = TALLY.check
FILTER = ("foegrab|stagger|restagger|knockdown:|recovers|ragdoll \\d|ragdoll: |held by client|ragfire:|MARK|rror|CRASH|"
          "gibbed:|corpse:|test hurt:|handslot:|getup:|vr_ragdoll_list:|joints:|enemy shove:|drive:|active death|"
          "yanked out of its hand|body shield|struggle:|disarmed|gun pose:|held reaction:|notarget OFF")

NEAR = -1.15
ARM = (0.2, 0.82, -1.2)     # its left arm (on your right), at its elbow
SHIN = (0.08, 0.38, -1.2)  # below its left knee
SHIN2 = (-0.08, 0.38, -1.2)
TORSO = (0.09, 0.78, NEAR)
TORSO2 = (-0.09, 0.78, NEAR)
REST = (-0.35, 0.5, -0.3)  # a hand kept away
# (foerigs) A fiend 44 units ahead: its chest's top, its left upper arm (on your right), its right one.
FIEND_CHEST = (0.0, 0.57, -1.2)
FIEND_ARM = (0.50, 0.52, -0.99)
FIEND_ARM2 = (-0.50, 0.40, -1.05)


def run(name, script, timeout=300):
    out = testbatch.run_sh(AGENT, ["-Script", script, "-Filter", FILTER, "-Timeout", str(timeout)]).replace("\r", "")
    with open(os.path.join(SCRATCH, f"raggrab_test_{name}.txt"), "w") as f:
        f.write(out)
    return " ".join(out.split())


def motion(name, keys):
    os.makedirs(MOTIONS, exist_ok=True)
    with open(os.path.join(MOTIONS, name + ".mock"), "w") as f:
        for t, line in sorted(keys, key=lambda k: k[0]):
            f.write(f"{t:.3f} {line}\n")
    return f"quakevr/motions/{name}.mock"


def at(t, hand, p):
    return (t, "%s %.3f %.3f %.3f" % (hand, p[0], p[1], p[2]))


def add(p, d):
    return (p[0] + d[0], p[1] + d[1], p[2] + d[2])


def status(t):
    return [(t, "cmd echo MARK"), (t + 0.01, "cmd vr_ragdoll_list"), (t + 0.02, "cmd vr_foegrab_status")]


def taken(flat):
    m = re.search(r"limb grab: (\S+) \((\d+)\) taken by the \w+ hand", flat)
    return (m.group(1), m.group(2)) if m else (None, None)


def most_hands(flat):
    if "joins the hold" in flat:
        return 2
    return int(taken(flat)[0] is not None)


def bad(flat):
    return "rror" in flat or "CRASH" in flat


def case_fight():
    raised = (0.18, 1.28, -1.14)
    keys = [at(0, "main", SHIN), at(0, "off", REST), (0.3, "cmd +grabmain"),
            at(0.8, "main", SHIN), at(1.05, "main", raised), at(3.9, "main", raised),
            (4.0, "cmd -grabmain"), at(4.2, "main", raised)]
    path = motion("raggrab_fight", keys)
    for enabled in (1, 0):
        flat = run(f"fight{enabled}", "sv_random_seed 7;vr_scenario ragclear;wait70;developer 1;vr_foegrab_debug 1;"
                   "vr_knockdown_debug 1;vr_debug_ragdoll 1;vr_agrunt_debug 2;vr_agrunt_fall_keep_impact 100;"
                   f"vr_foegrab_leniency 8;tune vr_agrunt_ragfire_held {enabled};vr_mock_play {path};wait310;quit")
        held = flat.split("limb grab over", 1)[0]
        shots = held.count("fired as a ragdoll (held)")
        verdict("limb grab:" in held and "fell at" in held and "limb grab over" in flat and
                not bad(flat) and bool(shots) == bool(enabled), f"held fire {enabled}: {shots} shots during leg hold")


def case_pose():
    # The server entity trails the hand by one step. Measure 125 points through the
    # weapon in the current fitted pose against its own chest, legs and head.
    panics = 0
    for name, grip in (("leg", SHIN), ("arm", (0.39, 0.92, -1.16))):
        path = motion("raggrab_pose_" + name, [at(0, "main", grip), at(0, "off", REST),
                      (0.3, "cmd +grabmain"), at(0.8, "main", grip), at(1.15, "main", add(grip, (0, 0.63, 0)))])
        flat = run("pose_" + name, "sv_random_seed 7;vr_scenario ragclear;wait70;developer 1;vr_foegrab_debug 1;"
                   "vr_agrunt_debug 2;vr_knockdown_debug 3;vr_struggle_debug 1;vr_foegrab_leniency 8;"
                   f"vr_agrunt_fall_keep_impact 100;vr_mock_play {path};wait32;" +
                   "vr_ragdoll_list 1;wait6;" * 40 + "-grabmain;wait10;toggleconsole;quit")
        held = flat.split("limb grab over", 1)[0]
        _, ent = taken(held)
        depth = [float(v) for v in re.findall(rf"gun pose: {ent} side 0 depth ([\d.]+)", held)]
        looks = [float(v) for v in re.findall(rf"held reaction: {ent} enemy 1 voices \d+ look ([\d.]+)", held)]
        voices = len(re.findall(rf"struggle: {ent} voice ", held))
        panic = held.count("held panic shot")
        panics += panic
        verdict(not bad(flat) and len(depth) >= 32 and max(depth) < 2.0 and sum(depth)/len(depth) < 0.5,
                f"{name} lift: {len(depth)} poses, deepest {max(depth, default=-1):.2f} u")
        verdict(len(looks) >= 32 and max(looks) > 0.8 and 1 <= voices <= 3 and panic <= 1,
                f"{name} lift: look {max(looks, default=-1):.2f}, cries {voices}, panic shots {panic}")
    verdict(panics > 0, f"{panics} off-angle shots across the two lifts")


def case_wake():
    for enhanced in (0, 1):
        path = motion("raggrab_wake", [at(0, "main", SHIN), at(0, "off", REST), (0.3, "cmd +grabmain"),
                      at(0.8, "main", SHIN), at(1.15, "main", add(SHIN, (0, 0.63, 0)))])
        flat = run(f"wake{enhanced}", f"vr_ai_enhanced {enhanced};" + pre() +
                   f";vr_mock_play {path};wait60;vr_ragdoll_list;wait90;vr_ragdoll_list;"
                   "-grabmain;wait10;notarget;wait10;toggleconsole;quit")
        _, ent = taken(flat)
        wakes = flat.count(f"foegrab: waking {ent} on contact with player 1")
        reactions = flat.count(f"held reaction: {ent} enemy 1 ")
        verdict(not bad(flat) and wakes == 1 and reactions == 2 and "notarget OFF" in flat,
                f"AI {enhanced}: {wakes} wakeups, {reactions}/2 samples targeting holder, notarget retained {'notarget OFF' in flat}")


def case_liftgun():
    for name, grip in (("leg", SHIN), ("arm", (0.39, 0.92, -1.16))):
        keys = [at(0, "main", grip), at(0, "off", REST), (0.3, "cmd +grabmain"),
                at(0.8, "main", grip), at(1.15, "main", add(grip, (0, 0.63, 0)))]
        path = motion("raggrab_liftgun_" + name, keys)
        yank = ("vr_mock_hand_to off agweaponpalm 0.4;wait3;+graboff;wait15;vr_mock_hand_glide 0.22;"
                "vr_mock_hand_to off -302 25 46;wait60;-graboff;")
        # Close the fist well away from the body, then swing through the drawn barrel.
        strike = ("vr_mock_hand off -0.95 1.15 -0.1;wait10;+graboff;wait40;vr_mock_hand_to off agweaponpalm 0.65 60;"
                  "wait9;vr_mock_hand_glide 0.12;vr_mock_hand_to off agweaponpalm 0.65 -15;wait40;-graboff;")
        flat = run("liftgun_" + name, "sv_random_seed 7;vr_scenario ragclear;wait70;developer 1;vr_foegrab_debug 1;"
                   "vr_knockdown_debug 1;vr_debug_ragdoll 1;vr_agrunt_debug 2;vr_debug_shots 2;vr_foegrab_leniency 8;"
                   f"vr_mock_play {path};wait200;vr_ragdoll_list;" + (yank if name == "leg" else strike) +
                   "-grabmain;wait10;toggleconsole;quit")
        held = flat.split("limb grab over", 1)[0]
        won = "yanked out of its hand by player (hand 0)" in held
        struck = "m/s strike on its weapon" in held and "disarmed (" in held
        shots = held.count("fired as a ragdoll (held)")
        shield = "monster_army held by player takes it (body shield)" in held
        # A suspended body flails in the fall drive until it lands. A landed one struggles.
        active = "drive: falling" in held or "drive: struggle" in held
        verdict("limb grab:" in held and "fell at" in held and active and not bad(flat) and
                not shield and (won if name == "leg" else shots > 0 and struck),
                f"straight lift by {name}: active {active}, {shots} held shots, self-shield {shield}, yanked {won}, struck {struck}")


def case_dog():
    for part, grip in (("lowerleg_fl", (0.23, 0.24, -1.35)), ("thigh_bl", (0.23, 0.24, -1.97)),
                       ("chest", (0, 0.62, -1.2)), ("head", (0, 0.7, -0.65))):
        raised = add(grip, (0, 0.65, 0.14))
        keys = [at(0, "main", grip), at(0, "off", REST), (0.3, "cmd +grabmain"), at(1, "main", grip),
                at(1.4, "main", raised), at(2.2, "main", raised), (2.3, "cmd -grabmain"), at(2.6, "main", raised)]
        flat = play("dog_" + part, "monster_dog", keys + status(0.8) + status(2.0), wait=520)
        taken_part = re.search(r"part \d+ \((\w+)\) held on by hand 1", flat)
        fell = re.search(r"fell at ([\d.]+) s", flat)
        up = "monster_dog gets up after" in flat
        verdict(taken(flat)[0] == "monster_dog" and taken_part and taken_part.group(1) == part and
                "drive: stagger" in flat and fell and 0.7 < float(fell.group(1)) < 1.4 and
                "limb grab over (let go)" in flat and up and not bad(flat),
                f"dog by {part}: held {taken_part.group(1) if taken_part else '-'}, fell {bool(fell)}, up {up}")


def case_arm():
    keys = [at(0, "main", ARM), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", ARM),
            at(0.95, "main", add(ARM, (0.6, 0.0, 0.1)))]
    path = motion("raggrab_arm", keys)
    flat = run("arm", pre(notarget=False) + f";vr_mock_play {path};wait400;-grabmain;wait5;toggleconsole;quit")
    cls, num = taken(flat)
    fell = num and re.search(rf"stagger: {num} fell", flat)
    verdict(cls == "monster_army" and fell and not bad(flat), f"arm pull: taken {cls}, fell {bool(fell)}")


def case_weak():
    keys = [at(0, "main", ARM), at(0, "off", REST), (0.3, "cmd +grabmain"), (0.6, "cmd -grabmain")]
    path = motion("raggrab_weak", keys)
    flat = run("weak", pre() + f";vr_mock_play {path};wait300;toggleconsole;quit")
    cls, num = taken(flat)
    rel = re.search(r"limb grab over \(let go\): \S+ \(\d+\) moving ([\d.]+) m/s at ([\d.]+) s into its stagger: it recovers", flat)
    rec = num and re.search(rf"stagger: {num} recovered at ([\d.]+) s", flat)
    gap = float(rec.group(1)) - float(rel.group(2)) if rel and rec else 99.0
    fell = num and re.search(rf"stagger: {num} fell", flat)
    afoot = "recovers from its stagger" in flat
    verdict(cls and rel and rec and gap <= 0.5 and not fell and afoot and not bad(flat),
            f"weak let-go: taken {cls}, let go at {rel.group(1) if rel else '?'} m/s, recovered {gap:.2f} s later, "
            f"back in its animation {afoot}, fell {bool(fell)}")


def pelvis_moves(flat):
    """(vr_ragdoll_list's pelvis x y z, units) in order."""
    return [tuple(float(x) for x in m) for m in
            re.findall(r"ragdoll \d+ monster_\w+: .*? pelvis ([-\d.]+) ([-\d.]+) ([-\d.]+),", flat)]


def level(a, b):
    return ((a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2) ** 0.5


def case_leg(hands):
    keys = [at(0, "main", SHIN), at(0, "off", SHIN2 if hands == 2 else REST), (0.3, "cmd +grabmain")]
    if hands == 2:
        keys.append((0.3, "cmd +graboff"))
    yank = (0.0, 0.35, 0.45)
    keys += status(0.5)
    keys += [at(0.8, "main", SHIN), at(1.0, "main", add(SHIN, yank))]
    if hands == 2:
        keys += [at(0.8, "off", SHIN2), at(1.0, "off", add(SHIN2, yank))]
    keys += status(1.6)
    swing = (-1.2, 0.3, 0.3)
    keys += [at(1.8, "main", add(SHIN, yank)), at(2.1, "main", add(add(SHIN, yank), swing)), (2.1, "cmd -grabmain")]
    if hands == 2:
        keys += [at(1.8, "off", add(SHIN2, yank)), at(2.1, "off", add(add(SHIN2, yank), swing)), (2.1, "cmd -graboff")]
    keys += status(4.0)
    name = f"leg{hands}"
    path = motion("raggrab_" + name, keys)
    flat = run(name, pre() + f";vr_mock_play {path};wait500;toggleconsole;quit")
    cls, num = taken(flat)
    held = most_hands(flat)
    fell = num and re.search(rf"stagger: {num} fell", flat)
    pm = pelvis_moves(flat)
    moved = level(pm[-1], pm[0]) if len(pm) >= 2 else 0.0
    verdict(cls and fell and held == hands and moved >= 40 and not bad(flat),
            f"leg grab {hands}H: taken {cls}, held by {held}, fell {bool(fell)}, thrown "
            f"{moved:.0f} units")


def case_lift():
    keys = [at(0, "main", TORSO), at(0, "off", TORSO2), (0.3, "cmd +grabmain"), (0.3, "cmd +graboff")]
    up = (0.0, 0.8, 0.1)  # (a lift to his chest)
    keys += status(0.5)
    keys += [at(0.8, "main", TORSO), at(0.8, "off", TORSO2), at(1.1, "main", add(TORSO, up)), at(1.1, "off", add(TORSO2, up))]
    keys += status(1.5)
    swing = (1.2, 0.2, -0.2)
    keys += [at(1.7, "main", add(TORSO, up)), at(1.7, "off", add(TORSO2, up)),
             at(1.95, "main", add(add(TORSO, up), swing)), at(1.95, "off", add(add(TORSO2, up), swing)),
             (1.95, "cmd -grabmain"), (1.95, "cmd -graboff")]
    keys += status(4.0)
    path = motion("raggrab_lift", keys)
    flat = run("lift", pre(extra=os.environ.get("RAGGRAB_LIFT_EXTRA", "")) + f";vr_mock_play {path};wait500;toggleconsole;quit")
    cls, num = taken(flat)
    held = most_hands(flat)
    pm = pelvis_moves(flat)
    up_u = pm[1][2] - pm[0][2] if len(pm) >= 3 else -99.0
    moved = level(pm[-1], pm[0]) if len(pm) >= 3 else 0.0
    verdict(cls and held == 2 and up_u >= 15 and moved >= 40 and not bad(flat),
            f"2H torso lift: taken {cls}, held by {held}, pelvis {up_u:.0f} up held, thrown "
            f"{moved:.0f} units")


def led(mon, name, more="", hold=None, take=40):
    arm = hold or TORSO  # (its belly: the same part on both, a knight's forearm is not where a grunt's is)
    keys = [at(0, "main", arm), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", arm),
            at(1.2, "main", add(arm, (0.7, 0.0, 0.0)))]  # (a firm pull: 0.7 m in 0.4 s)
    keys += status(0.75) + status(1.3)
    path = motion("raggrab_" + name, keys)
    flat = run(name, pre(mon, extra="tune vr_foegrab_raggrab_free 10" + more, take=take) + f";vr_mock_play {path};wait200;-grabmain;wait5;"
               "toggleconsole;quit")
    cls, num = taken(flat)
    pm = pelvis_moves(flat)
    return cls, flat, level(pm[1], pm[0]) if len(pm) >= 2 else 0.0


def resist(flat):
    m = re.search(r"limb grab: its resistance ([\d.]+) of its group's \(health lost ([\d.]+), pain ([\d.]+)\)", flat)
    return float(m.group(1)) if m else -1.0


def case_zombie():
    cls, flat, st = led(2, "zombie")
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    killed = bool(re.search(r"\b(killed|dies|died)\b", flat))
    verdict(cls == "monster_zombie" and fell and not killed and not bad(flat),
            f"zombie, the knight case's pull: taken {cls}, fell {fell} (led {st:.1f} units), killed {killed}")


def by_class(name, spawn, cls_want, stands, hold=None, led_most=None, part=None):
    cls, flat, st = led(spawn, name, hold=hold)
    if cls is None and "limb grab" not in flat:
        print(f"raggrab: SKIP {name}: no {cls_want} taken (not spawned here, or out of the hand's reach): "
              f"{'spawn lines: ' + str(len(re.findall(cls_want, flat))) }")
        return
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    on = part is None or bool(re.search(rf"part \d+ \({part}\w*\) held on by hand", flat))
    verdict(cls == cls_want and (not fell if stands else True) and (led_most is None or st <= led_most) and on and not bad(flat),
            f"{name}, the knight case's pull: taken {cls}{' by its ' + part + ': ' + str(on) if part else ''}, fell {fell} "
            f"(led {st:.1f} units{', at most ' + str(led_most) if led_most else ''})")


def ogre_struggle():
    # Drop in place so the mock can actually reach the chest. The two groups share a classname.
    for group, mon in (("armedogre", "monster_vr_ogre"), ("ogre", "monster_ogre")):
        for enabled in (True, False):
            disable = "" if enabled else f"vr_mgrp_{group}_struggle 0;"
            flat = run(f"{group}_struggle_{int(enabled)}", "vr_agogre 0;" + pre(mon) +
                       f";{disable}vr_struggle_debug 2;vr_knockdown_test 32;wait30;"
                       "vr_mock_hand_to main ragdoll chest;wait2;+grabmain;wait58;vr_struggle_status;"
                       "-grabmain;wait40;vr_struggle_status;quit")
            held = bool(re.search(r"ragdoll: \d+ part \d+ held ", flat))
            started = bool(re.search(r"struggle: \d+ begins", flat))
            released = bool(re.search(r"struggle: \d+ ends .*let go", flat))
            verdict(held and started == enabled and released == enabled and not bad(flat),
                    f"{group} struggle {enabled}: held {held}, started {started}, released {released}")


def case_ogre():
    ogre_struggle()
    stood = 0
    takes = TAKES + (67,)
    for take in takes:
        cls, flat, st = led(1, f"ogre_{take}", take=take)
        fell = bool(re.search(r"stagger: \d+ fell", flat))
        up = "it recovers" in flat or bool(re.search(r"stagger: \d+ recovered", flat))
        # (Taken at frame 8 of its idle, one of nine, it is led out over its feet and slips out of the hand leaning past
        # vr_foegrab_slip_lean: over by that rule, a knockdown.)
        slip = re.search(r"limb grab slipped: \S+ \(\d+\) leaning ([\d.]+) degrees \(it catches itself under ([\d.]+)\)", flat)
        over = bool(slip) and float(slip.group(1)) > float(slip.group(2)) and "it goes over" in flat
        stood += up
        verdict(cls == "monster_ogre" and not fell and (up or over) and not bad(flat),
                f"ogre, the same pull (taken {take} frames on): taken {cls}, fell in the hand {fell}, recovered {up}, slipped out "
                f"leaning {slip.group(1) + ' of ' + slip.group(2) if slip else '-'} degrees (led {st:.1f} units)")
    verdict(stood >= len(takes) - 1, f"ogre, the same pull: stood {stood} takes of {len(takes)} (all but one at least)")


def case_hurt():
    cls, flat, st = led(KNIGHT, "hurt", more=";vr_foegrab_hurt 0.2;wait5")
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    r = resist(flat)
    verdict(cls in ("monster_knight", "monster_hell_knight") and fell and 0.45 <= r <= 0.6 and not bad(flat),
            f"a knight at a fifth of its health, the pull a healthy one stands: taken {cls}, its resistance {r:.2f}, fell {fell} "
            f"(led {st:.1f} units)")


def case_knight():
    g_cls, g_flat, g_st = led(GRUNT, "knight_grunt")
    k_cls, k_flat, k_st = led(KNIGHT, "knight_knight")
    # (Its belly held, its pelvis follows the hand on both; the knight's footing (its Balance) and weight hold it up:
    # the same firm pull topples the grunt, the knight catches itself.)
    g_fell = bool(re.search(r"stagger: \d+ fell", g_flat))
    k_fell = bool(re.search(r"stagger: \d+ fell", k_flat))
    k_up = "it recovers" in k_flat or bool(re.search(r"stagger: \d+ recovered", k_flat))
    ok = g_cls == "monster_army" and k_cls in ("monster_knight", "monster_hell_knight") and \
        g_fell and not k_fell and k_up and not bad(g_flat) and not bad(k_flat)
    verdict(ok, f"same pull: the grunt fell {g_fell} (led {g_st:.1f} units), the {k_cls} fell {k_fell}, "
                f"recovered {k_up} (led {k_st:.1f})")


def case_free():
    keys = [at(0, "main", ARM), at(0, "off", REST), (0.3, "cmd +grabmain")]
    path = motion("raggrab_free", keys)
    flat = run("free", pre(extra="tune vr_foegrab_raggrab_free 1.5;vr_foegrab_shoveoff 0") + f";vr_mock_play {path};wait300;-grabmain;wait5;"
               "toggleconsole;quit")
    cls, num = taken(flat)
    broke = re.search(r"breaks free after ([\d.]+) s held by a limb", flat)
    afoot = "recovers from its stagger" in flat or "down already" in flat  # (its break-free: up again, or let go of on the floor)
    verdict(cls and broke and 1.4 <= float(broke.group(1)) <= 1.7 and afoot and not bad(flat),
            f"held still: broke free after {broke.group(1) if broke else '-'} s, back on its feet {afoot}")


def case_split():
    spawn = "wait5;vr_test_spawn 0;vr_test_spawn_dist 36;impulse 241;wait8;"

    def hands(y):
        return f"vr_mock_hand main 0.49 {y:.3f} -1.15;vr_mock_hand off -0.49 {y:.3f} -1.15;"

    lift = "".join(hands(0.98 + step * 0.042) + "wait4;" for step in range(1, 11))
    flat = run("split", pre().split("vr_test_spawn 0;")[0] +
               "setpos -300 19 24 0 0 0;" + spawn + "setpos -300 -19 24 0 0 0;" + spawn +
               "setpos -300 0 24 0 0 0;wait5;noclip 0;wait35;" + hands(0.98) +
               "wait10;+grabmain;+graboff;wait15;" + lift +
               "wait34;echo MARK1;vr_foegrab_status;-grabmain;wait10;echo MARK2;"
               "vr_foegrab_status;-graboff;wait30;echo MARK3;vr_foegrab_status;wait5;quit")

    def grips(n):
        segment = flat.partition(f"MARK{n}")[2].partition(f"MARK{n+1}")[0]
        return dict(re.findall(r"player 1 (off|main) hand holds (\d+) part", segment))

    a, b, c = map(grips, (1, 2, 3))
    fell = set(re.findall(r"stagger: (\d+) fell", flat.partition("MARK1")[0]))
    verdict(len(set(a.values())) == 2 and set(a.values()) <= fell and b == {"off": a["off"]}
            and not c and "foegrab: no enemy held" in flat.partition("MARK3")[2] and not bad(flat),
            f"independent grips: {a} -> {b} -> {c}")


def case_scrag():
    ground = ("sv_random_seed 7;map vrtesthall;wait60;god;notarget;developer 1;vr_foegrab_debug 1;"
              "vr_knockdown_debug 2;vr_test_spawn_facing 2;setpos -300 0 75 0 0 0;wait5;"
              "vr_physics_spawn monster_wizard 56;wait24;setpos -300 0 24 0 0 0;wait5;noclip 0;wait13;"
              "vr_mock_hand_to_absolute 1;vr_mock_hand_to main -271 0 54;wait3;+grabmain;wait10;"
              "vr_foegrab_status;vr_ragdoll_list;wait90;vr_foegrab_status;vr_ragdoll_list;echo MARKHELD;")
    for mode, move in (("gentle", "-grabmain;wait35;"),
                       ("yank", "vr_mock_hand_glide 0.16;vr_mock_hand_to main -271 0 31;wait55;")):
        flat = run("scrag_" + mode, ground + move + "vr_ragdoll_list;wait5;quit")
        before, _, after = flat.partition("MARKHELD")
        cls, num = taken(before)
        p = pelvis_moves(before)
        verdict(cls == "monster_wizard" and before.count(f"main hand holds {num} part") == 2 and
                len(p) == 2 and p[0][2] > 65 and abs(p[0][2] - p[1][2]) < 6 and
                "pulled out of flight" not in before and not bad(flat), f"scrag {mode}: holds altitude {p}")
        if mode == "gentle":
            verdict("monster_wizard returns to flight" in after and "vr_ragdoll_list: 0 ragdolls" in after,
                    "scrag released gently resumes flight immediately")
        else:
            p = pelvis_moves(after)
            verdict("pulled out of flight (yank)" in after and p and p[0][2] < 30, "grounded yank brings the scrag down")

    # The tracking-space hand follows the player back down after the jump.
    # No extra grip leniency. Take the tip of the animated tail behind it.
    start = ("sv_random_seed 7;map vrtesthall;wait60;god;notarget;developer 1;vr_foegrab_debug 1;"
             "vr_knockdown_debug 2;vr_debug_ragdoll 1;vr_test_spawn_facing 2;setpos -300 0 103 0 0 0;wait5;"
             "vr_physics_spawn monster_wizard 64;wait24;setpos -300 0 24 0 0 0;wait5;noclip 0;wait1;"
             "vr_mock_hand_to_absolute 1;+jump;wait12;vr_mock_hand_to main -271 0 82;wait3;+grabmain;wait5;"
             "-jump;vr_foegrab_status;vr_ragdoll_list;")
    # Allow for the descent from the apex before checking the landing.
    pull = ("vr_mock_hand main 0 1.30 -0.95;wait8;vr_mock_hand main 0 1.02 -0.95;wait8;"
            "vr_mock_hand main 0 0.79 -0.95;wait8;vr_mock_hand main 0 0.65 -0.95;wait36;")
    landed = "vr_foegrab_status;vr_ragdoll_list;"
    # Keep the player directly overhead to block the return to flight.
    blocked = ("-grabmain;wait80;setpos -231 4 84 0 0 0;wait150;vr_ragdoll_list;"
               "echo MARKCLEAR;setpos -300 0 24 0 0 0;wait5;noclip 0;")
    for mode, script in (("blocked", start + pull + landed + blocked),
                         ("held", "vr_knockdown_keep_max 0;vr_knockdown_time_min 0.4;vr_knockdown_time_max 0.4;"
                          + start + "wait60;" + landed + "wait70;vr_foegrab_status;echo MARKCLEAR;-grabmain;")):
        flat = run("scrag_" + mode, script + "wait150;vr_ragdoll_list;wait5;quit")
        before, _, after = flat.partition("MARKCLEAR")
        cls, num = taken(before)
        flight = "monster_wizard returns to flight"
        pelvis = pelvis_moves(before)
        pulled = len(pelvis) >= 2 and pelvis[0][2] > 85 and pelvis[1][2] < 30
        grips = before.count(f"main hand holds {num} part")
        waited = f"{num} no room to resume flight" in before if mode == "blocked" else grips == 3
        verdict(cls == "monster_wizard" and "(tail4) held on by hand" in before and grips >= 2 and pulled
                and (mode == "blocked" or "pulled out of flight (fall)" in before)
                and f"{num} down alive in the air" in before and waited and flight not in before
                and flight in after and "vr_ragdoll_list: 0 ragdolls" in after and not bad(flat),
                f"scrag {mode}: tail pull {pulled}, waited {waited}, resumed flight {flight in after}")


def case_water():
    flat = run("water", pre(take=20).replace("-300 0 24", "384 -256 -80") +
               ";vr_mock_hand main 0.2 0.82 -1.2;vr_mock_hand off -0.35 0.5 -0.3;wait22;"
               "+grabmain;wait25;vr_foegrab_status;wait10;-grabmain;wait15;quit")
    cls, num = taken(flat)
    verdict(cls == "monster_army" and f"{num} down alive in water" in flat and
            f"main hand holds {num} part" in flat and "limb grab over (let go)" in flat and not bad(flat),
            f"submerged: {cls} #{num} held, swimming and released")


def case_neck():
    for degrees in (15, 110):
        name = f"neck_{degrees}"
        keys = [(0, "cmd vr_mock_hand_to main ragdoll head 0"), (0, "cmd vr_mock_hand_to off ragdoll head 0"),
                (0.03, "rel main 0 0 0"), (0.03, "rel off 0 0 0"),
                (0.1, "rel main 0.09 0 0"), (0.1, "rel off -0.09 0 0"),
                (0.12, "cmd +grabmain"), (0.12, "cmd +graboff"), (0.3, "cmd vr_foegrab_status")]
        for step in range(11):
            angle = math.radians(degrees) * step / 10
            for hand, r in (("main", 0.09), ("off", -0.09)):
                keys.append((0.35 + step * 0.01, f"rel {hand} {r * math.cos(angle):.4f} 0 {r * math.sin(angle):.4f}"))
        path = motion(name, keys)
        flat = run(name, pre() + ";vr_knockdown_push 0;vr_knockdown_time_min 12;vr_knockdown_time_max 12;"
                   "vr_knockdown_test 0;wait60;vr_mock_walk_to nearest monster_army 24;wait200;vr_mock_walk_to off;"
                   f"wait90;vr_mock_play {path};wait100;-graboff;-grabmain;wait10;quit")
        snap = "both hands snap monster_army" in flat
        verdict(flat.count("hand holds ") >= 2 and snap == (degrees == 110) and not bad(flat),
                f"{degrees} degree neck turn, snapped {snap}")


def case_off():
    keys = [at(0, "main", ARM), at(0, "off", REST), (0.3, "cmd +grabmain")]
    path = motion("raggrab_off", keys)
    flat = run("off", pre(extra="vr_foegrab_ragdoll 0") + f";vr_mock_play {path};wait100;-grabmain;wait5;toggleconsole;quit")
    hold = "hand takes hold of monster_army" in flat
    verdict(not hold and "limb grab" not in flat and "stagger:" not in flat and not bad(flat),
            f"off: no live hold {not hold}")


def case_save():
    keys = [at(0, "main", ARM), at(0, "off", REST), (0.3, "cmd +grabmain"), (0.7, "cmd save raggrab_test"),
            (0.9, "cmd load raggrab_test")]
    path = motion("raggrab_save", keys)
    flat = run("save", pre() + f";vr_mock_play {path};wait300;-grabmain;wait60;toggleconsole;quit")
    cls, num = taken(flat)
    after = flat[flat.find("a loaded game"):] if "a loaded game" in flat else ""
    afoot = "recovers from its stagger" in after or "recovered" in after
    verdict(cls and "a loaded game" in flat and afoot and not bad(flat),
            f"saved and loaded mid-grab: taken {cls}, stands again after the load {afoot}")


def gaps(flat):
    """(vr_ragdoll_list's holds: units from the hand) in order."""
    return [float(x) for x in re.findall(r"held by client \d's \w+ hand: part \d+ \(\w+\), ([-\d.]+) units from the hand", flat)]


UNITS_CM = 100.0 / 26.2467  # (a unit in cm at world scale 1)
SLIP_OLD = "vr_foegrab_slip 274;vr_foegrab_slip_far 274;vr_foegrab_slip_time 0.5"


def slipped(flat):
    m = re.search(r"slips out of hand \d: (\d+) cm off it(, at once)? \(slips past (\d+) cm for ([\d.]+) s, at once past (\d+)\)", flat)
    return (int(m.group(1)), bool(m.group(2)), int(m.group(3)), int(m.group(5))) if m else None


def case_slip():
    old = os.environ.get("RAGGRAB_SLIP_OLD") == "1"
    keys = [at(0, "main", TORSO), at(0, "off", REST), (0.3, "cmd +grabmain"), (0.8, "cmd vr_mock_stick off 0 -1")]
    for i in range(12):
        keys += status(0.85 + 0.25 * i)
    keys += [(3.9, "cmd vr_mock_stick off 0 0")]
    path = motion("raggrab_slip", keys)
    flat = run("slip", pre(KNIGHT, extra="tune vr_foegrab_raggrab_free 10" + (";" + SLIP_OLD if old else "")) +
               f";vr_mock_play {path};wait400;-grabmain;wait5;toggleconsole;quit")
    cls, num = taken(flat)
    sl = slipped(flat)
    gp = gaps(flat)
    most = max(gp or [0.0]) * UNITS_CM
    over = re.search(r"limb grab over \(slipped\): \S+ \(\d+\) moving [\d.]+ m/s at [\d.]+ s into its stagger: (it recovers|it goes over)", flat)
    lean = re.search(r"limb grab slipped: \S+ \(\d+\) leaning ([\d.]+) degrees \(it catches itself under ([\d.]+)\)", flat)
    # (His answer D: it recovers and fights on, unless it leans too far to: then over.)
    up = over and lean and (("recovers from its stagger" in flat and float(lean.group(1)) <= float(lean.group(2))) if
                            over.group(1) == "it recovers" else float(lean.group(1)) > float(lean.group(2)))
    if old:
        print(f"raggrab: (old rule) taken {cls}: the hand's gap got to {most:.0f} cm; slipped {sl}")
        verdict(cls and most > 100 and not bad(flat), f"old rule: the hand still held it {most:.0f} cm off (what he saw)")
        return
    verdict(cls and sl and sl[0] <= sl[3] + 15 and most <= sl[3] + 15 and over and up and not bad(flat),
            f"slip: taken {cls}, slipped {sl[0] if sl else '-'} cm off (far {sl[3] if sl else '-'}), the gap seen at most {most:.0f} cm, "
            f"leaning {lean.group(1) if lean else '-'} deg (catches itself under {lean.group(2) if lean else '-'}): "
            f"{over.group(1) if over else '-'}, as its lean says {bool(up)}")


def case_yank():
    out = add(TORSO, (0.5, 0.0, 0.0))
    keys = [at(0, "main", TORSO), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", TORSO), at(0.9, "main", out),
            at(1.0, "main", TORSO)]
    keys += status(0.95) + status(1.6)
    path = motion("raggrab_yank", keys)
    flat = run("yank", pre(KNIGHT, extra="tune vr_foegrab_raggrab_free 10") + f";vr_mock_play {path};wait200;-grabmain;wait5;"
               "toggleconsole;quit")
    cls, num = taken(flat)
    gp = gaps(flat)
    verdict(cls and len(gp) == 2 and not slipped(flat) and "slips out" not in flat and not bad(flat),
            f"sharp yank out and back: taken {cls}, no slip {'slips out' not in flat}, the gap {gp[0] * UNITS_CM if gp else -1:.0f} cm "
            f"mid-yank, {gp[-1] * UNITS_CM if gp else -1:.0f} cm after, still held {len(gp) == 2}")


def case_slipfar():
    keys = [at(0, "main", TORSO), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", TORSO),
            at(0.81, "main", add(TORSO, (1.2, 0.0, 0.0)))]
    keys += status(1.2)
    path = motion("raggrab_slipfar", keys)
    flat = run("slipfar", pre(KNIGHT, extra="tune vr_foegrab_raggrab_free 10") + f";vr_mock_play {path};wait200;-grabmain;wait5;"
               "toggleconsole;quit")
    cls, num = taken(flat)
    sl = slipped(flat)
    verdict(cls and sl and sl[1] and not gaps(flat) and not bad(flat),
            f"the hand 1.2 m off in a frame: taken {cls}, slipped at once {bool(sl and sl[1])} ({sl[0] if sl else '-'} cm)")


def case_drag():
    yank = (0.0, 0.35, 0.45)
    keys = [at(0, "main", SHIN), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", SHIN), at(1.0, "main", add(SHIN, yank))]
    keys += status(1.9) + [(2.0, "cmd vr_mock_stick off 0 -1")]
    for i in range(6):
        keys += status(2.2 + 0.25 * i)
    keys += [(3.5, "cmd vr_mock_stick off 0 0")] + status(3.6)
    path = motion("raggrab_drag", keys)
    flat = run("drag", pre(extra="tune vr_foegrab_raggrab_free 10") + f";vr_mock_play {path};wait400;-grabmain;wait5;toggleconsole;quit")
    cls, num = taken(flat)
    fell = num and re.search(rf"stagger: {num} fell", flat)
    pm = pelvis_moves(flat)
    moved = level(pm[-1], pm[0]) if len(pm) >= 2 else 0.0
    gp = gaps(flat)
    verdict(cls and fell and len(gp) == 8 and "slips out" not in flat and moved >= 100 and not bad(flat),
            f"dragged by a leg with the stick: taken {cls}, fell {bool(fell)}, no slip {'slips out' not in flat}, held at "
            f"{len(gp)} of 8 looks (the gap at most {max(gp or [0]) * UNITS_CM:.0f} cm), dragged {moved:.0f} units")


# (foeshove s0) The kinds foelimbs s2 added: (vr_test_spawn's number or a class to spawn, its class, where its belly is).
KINDS = {"zombie": (2, "monster_zombie", TORSO), "mummy": ("monster_mummy", "monster_mummy", TORSO),
         "ogre": (1, "monster_ogre", TORSO), "miniboss": ("ad_monster_justice", "monster_justice", (0.09, 1.1, NEAR)),
         "fiend": (FIEND, FIEND, FIEND_CHEST)}
if os.environ.get("RAGGRAB_KINDS"):  # (only these kinds' kindlook, kindsave, kindkill: a comma list)
    KINDS = {k: v for k, v in KINDS.items() if k in os.environ["RAGGRAB_KINDS"].split(",")}
GIB_ONLY = ("zombie", "mummy")  # (these die only by gibbing)


def marks(flat):
    """{name: the console between `MARK name`'s status lines (vr_ragdoll_list, vr_foegrab_status) and the next mark}"""
    return {m.group(1): m.group(2) for m in re.finditer(r"MARK (\w+) (.*?)(?=MARK \w+ |$)", flat)}


def named(t, name):
    return [(t, "cmd echo MARK " + name), (t + 0.01, "cmd vr_ragdoll_list"), (t + 0.02, "cmd vr_foegrab_status")]


def play(name, mon, keys, wait=400, extra="", take=40):
    path = motion("raggrab_" + name, keys)
    return run(name, pre(mon, extra="tune vr_foegrab_raggrab_free 10" + extra, take=take) +
               f";vr_mock_play {path};wait{wait};-grabmain;wait5;toggleconsole;quit")


def skipped(name, kind, cls, flat):
    if cls is None and "limb grab" not in flat:
        print(f"raggrab: SKIP {name} {kind}: not taken (not spawned here: its model not installed)")
        return True
    return False


def case_kindlook():
    for kind, (spawn, want, belly) in KINDS.items():
        keys = [at(0, "main", belly), at(0, "off", REST), (0.3, "cmd +grabmain")] + named(0.9, "taken") + \
               [at(1.0, "main", belly), at(1.6, "main", add(belly, (0.3, 0.0, 0.0)))] + named(1.3, "led") + named(2.2, "held")
        flat = play("kindlook_" + kind, spawn, keys, wait=200)
        cls, num = taken(flat)
        if skipped("kindlook", kind, cls, flat):
            continue
        apart = [float(x) for x in re.findall(r"joints: at most ([\d.]+) units apart", flat)]
        first_frame = r"first drawn: the animated mesh \(poses [^)]*\) to the ragdoll's: ([\d.]+) units rms, ([\d.]+) at most"
        first = re.search(first_frame, flat)
        rms = float(first.group(1)) if first else 99.0
        verdict(cls == want and len(apart) >= 3 and max(apart) <= 1.0 and rms <= 3.0 and not bad(flat),
                f"{kind} held and led aside: its joints at most {max(apart or [99.0]):.2f} units apart at {len(apart)} looks, taken "
                f"{rms:.2f} units rms from its animation's pose ({first.group(2) if first else '-'} at most)")
        if kind == "miniboss":
            # Halfway through the sword swing the alias mesh is shorter than its rigid bones.
            swing = play("kindlook_swing", spawn, keys, wait=200, take=43)
            mid = re.search(first_frame, swing)
            verdict(taken(swing)[0] == want and mid and float(mid[1]) <= 3 and float(mid[2]) <= 20 and not bad(swing),
                    f"sword swing to a limb grab: {mid[0] if mid else 'no drawn handoff'}")


def case_kindsave():
    for kind, (spawn, want, belly) in KINDS.items():
        keys = [at(0, "main", belly), at(0, "off", REST), (0.3, "cmd +grabmain"), (0.7, f"cmd save raggrab_{kind}"),
                (0.9, f"cmd load raggrab_{kind}")] + named(4.5, "end")
        flat = play("kindsave_" + kind, spawn, keys)
        cls, num = taken(flat)
        if skipped("kindsave", kind, cls, flat):
            continue
        again = "stagger begun again (a loaded game)" in flat
        after = flat[flat.find("a loaded game"):] if again else ""
        afoot = "recovers from its stagger" in after or bool(re.search(r"stagger: \d+ recovered", after))
        down = bool(re.search(r"stagger: \d+ fell", after))
        held = "holds " + want in marks(flat).get("end", "holds " + want)
        verdict(cls == want and again and (afoot or (kind == "zombie" and down)) and not held and not bad(flat),
                f"{kind} saved and loaded mid-grab: taken {cls}, its stagger begun again {again}, stands again {afoot}"
                f"{' (gave way: ' + str(down) + ')' if kind == 'zombie' else ''}, no hand holds it {not held}")


def case_kindkill():
    for kind, (spawn, want, belly) in KINDS.items():
        aside = (belly[0] + 0.4, belly[1], belly[2] + 0.15)
        keys = [at(0, "main", belly), at(0, "off", REST), (0.3, "cmd +grabmain"), (0.8, "cmd vr_test_kill 1")] + named(1.0, "held") + \
               [at(2.0, "main", belly), at(2.2, "main", aside), (2.3, "cmd -grabmain")] + named(4.5, "end")
        flat = play("kindkill_" + kind, spawn, keys)
        cls, num = taken(flat)
        if skipped("kindkill", kind, cls, flat):
            continue
        mk = marks(flat)
        held, end = mk.get("held", ""), mk.get("end", "")
        mismatch = "handslot: mismatch" in flat
        none_held = "holds " + want not in end
        if kind in GIB_ONLY:
            gibbed = f"gibbed: {want}" in flat
            verdict(cls == want and gibbed and "holds " + want not in held and "vr_ragdoll_list: 0 ragdolls" in end and none_held and
                    not mismatch and not bad(flat),
                    f"{kind} killed in the hand: taken {cls}, gibbed {gibbed} (it dies no other way), the hand holds nothing "
                    f"{'holds ' + want not in held}, no handslot mismatch {not mismatch}")
        else:
            corpse = f"corpse: {want} dying" in flat
            body = bool(re.search(rf"holds {want} \(\d+\) on as a ragdoll \(thrown\) with 1 hand", held))
            lies = bool(re.search(rf"ragdoll \d+ {want}: ", end)) and "held by client" not in end
            verdict(cls == want and corpse and body and lies and none_held and not mismatch and not bad(flat),
                    f"{kind} killed in the hand: taken {cls}, a corpse {corpse} held on by the hand {body}, lying let go of {lies}, "
                    f"no handslot mismatch {not mismatch}")


def hurts(flat):
    """(test hurt's lines: damage, health before, after) in order."""
    return [(float(a), float(b), float(c)) for a, b, c in
            re.findall(r"test hurt: \S+ ([\d.]+) damage, health (-?[\d.]+) -> (-?[\d.]+)", flat)]


def case_zombielife():
    pull = add(TORSO, (0.7, 0.0, 0.0))
    keys = [at(0, "main", TORSO), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", TORSO), at(1.2, "main", pull),
            (1.6, "cmd -grabmain")] + named(7.0, "risen") + [(7.1, "cmd vr_test_hurt 30")] + named(11.0, "again") + \
           [(11.1, "cmd vr_test_hurt 100")] + named(13.0, "end")
    flat = play("zombielife", 2, keys, wait=1000)
    cls, num = taken(flat)
    mk = marks(flat)
    fell = bool(num and re.search(rf"stagger: {num} fell", flat))
    first = flat[:flat.find("MARK risen")] if "MARK risen" in flat else ""
    rose = "monster_zombie rises through its get-up" in first
    mid = flat[flat.find("MARK risen"):flat.find("MARK again")] if "MARK again" in flat else ""
    own = "falls as a ragdoll (its own fall)" in mid
    rose2 = "getup: " in mid and "rises through frames" in mid
    hs = hurts(flat)
    kept = len(hs) == 2 and hs[0][1] == hs[0][2] and hs[0][2] > 0
    early = "gibbed:" in flat[:flat.find("MARK again")] if "MARK again" in flat else True
    gibbed = "gibbed: monster_zombie" in flat[flat.find("MARK again"):] if "MARK again" in flat else False
    gone = "vr_ragdoll_list: 0 ragdolls" in mk.get("end", "")
    verdict(cls == "monster_zombie" and fell and rose and own and rose2 and kept and not early and gibbed and gone and
            len(hs) == 2 and hs[1][2] <= 0 and "handslot: mismatch" not in flat and not bad(flat),
            f"a zombie after a hold: pulled over {fell}, rises {rose}; hurt 30: its own fall {own}, health kept "
            f"{hs[0][1:] if hs else '-'}, rises again {rose2}; hurt 100: gibbed {gibbed} (not before: {not early}), gone {gone}")


def case_zombieheld():
    keys = [at(0, "main", TORSO), at(0, "off", REST), (0.3, "cmd +grabmain"), (0.8, "cmd vr_test_hurt 30")] + named(1.5, "hurt") + \
           [(2.5, "cmd vr_test_hurt 100")] + named(3.2, "end")
    flat = play("zombieheld", 2, keys, wait=300)
    cls, num = taken(flat)
    mk = marks(flat)
    hs = hurts(flat)
    kept = len(hs) == 2 and hs[0][1] == hs[0][2] and hs[0][2] > 0
    held = "holds monster_zombie" in mk.get("hurt", "")
    gibbed = "gibbed: monster_zombie" in flat
    end = mk.get("end", "holds monster_zombie")
    free = "holds monster_zombie" not in end and "vr_ragdoll_list: 0 ragdolls" in end
    mismatch = "handslot: mismatch" in flat
    verdict(cls == "monster_zombie" and kept and held and gibbed and free and not mismatch and not bad(flat),
            f"a held zombie: hurt 30, health kept {hs[0][1:] if hs else '-'}, still held {held}; hurt 100: gibbed {gibbed}, the hand "
            f"holds nothing {free}, no handslot mismatch {not mismatch}")


def case_pain():
    # (The hurt lands 0.1 s before the grip closes: its pain animation runs as it is taken.)
    arm = TORSO
    keys = [at(0, "main", arm), at(0, "off", REST), (0.2, "cmd vr_test_hurt 10"), (0.3, "cmd +grabmain"), at(0.8, "main", arm),
            at(1.2, "main", add(arm, (0.7, 0.0, 0.0)))] + status(1.3)
    flat = play("pain", KNIGHT, keys, wait=200)
    cls, num = taken(flat)
    m = re.search(r"limb grab: its resistance ([\d.]+) of its group's \(health lost ([\d.]+), pain ([\d.]+)\)", flat)
    r, lost, pain = (float(m.group(1)), float(m.group(2)), float(m.group(3))) if m else (-1.0, -1.0, -1.0)
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    verdict(cls in ("monster_knight", "monster_hell_knight") and pain >= 0.9 and 0.3 <= r <= 0.5 and lost < 0.3 and fell and
            not bad(flat),
            f"a knight taken in its pain animation, the pull a healthy one stands: taken {cls}, its resistance {r:.2f} (health lost "
            f"{lost:.2f}, pain {pain:.2f}), fell {fell}")


# (foeshove2) It shoves you off: every kind that can be held: (what to spawn, its class, where its belly is, its Shove keys).
SHOVERS = {"grunt": ("monster_army", "monster_army", ARM, True), "enforcer": ("monster_enforcer", "monster_enforcer", TORSO, True),
           "knight": (KNIGHT, "monster_knight", TORSO, None), "armedknight": ("monster_knight", "monster_knight", TORSO, True),
           "deathknight": ("monster_hell_knight", "monster_hell_knight", TORSO, True),
           "deathguard": ("ad_monster_dguard", "monster_knight", TORSO, True),
           "crossbowknight": ("ad_monster_dcrossbow", "monster_knight", TORSO, True),
           "zombie": (2, "monster_zombie", TORSO, False), "mummy": ("monster_mummy", "monster_mummy", TORSO, False),
           "ogre": (1, "monster_ogre", TORSO, False), "miniboss": ("ad_monster_justice", "monster_justice", (0.09, 1.1, NEAR), False),
           "fiend": (FIEND, FIEND, FIEND_ARM, False)}


ENFORCER = "monster_enforcer"  # (it stands held still in the mock's rigid hand, where a grunt goes over by itself)


def shove_lines(flat):
    """(the wind-up's line, the landing's, the push in units, the player's slide in units)"""
    wind = re.search(r"shove-off: (\S+) \((\d+)\) winds up after ([\d.]+) s held, leaning ([\d.]+) of ([\d.]+) degrees: the push in "
                     r"([\d.]+) s \(([^)]*)\)", flat)
    land = re.search(r"shove-off: \S+ \(\d+\) lands ([\d.]+) s in on (\d+) holder", flat)
    push = re.search(r"breaks free: pushes you back (\d+) units", flat)
    slid = re.search(r"enemy shove: the player slid ([\d.]+) units", flat)
    return wind, land, float(push.group(1)) if push else 0.0, float(slid.group(1)) if slid else 0.0


def shove_play(name, spawn, belly, keys_more=(), extra="", wait=330, free=1.5, end=4.2, take=40):
    """(`free` None: its group's own time, every setting at its default)"""
    keys = [at(0, "main", belly), at(0, "off", REST), (0.3, "cmd +grabmain")] + list(keys_more) + named(end, "end")
    path = motion("raggrab_" + name, keys)
    tune = (f"tune vr_foegrab_raggrab_free {free}" if free is not None else "") + extra
    return run(name, pre(spawn, extra=tune.lstrip(";"), take=take) +
               f";vr_mock_play {path};wait{wait};-grabmain;wait5;toggleconsole;quit")


def shove_verdict(kind, want, keyed, flat, how="held still"):
    cls, num = taken(flat)
    wind, land, push, slid = shove_lines(flat)
    tell = float(wind.group(6)) if wind else 0.0
    arms = wind.group(7) if wind else "-"
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    afoot = "recovers from its stagger" in flat or bool(re.search(r"stagger: \d+ recovered", flat))
    held = "holds " + want in marks(flat).get("end", "holds " + want)
    right = keyed is None or arms.startswith("the Shove keys") == keyed  # (None: either, said in the line)
    yanked = "yanked" in flat
    verdict(cls == want and wind and land and tell >= 0.3 and push >= 10 and slid >= 10 and not fell and afoot and
            not held and right and not yanked and not bad(flat),
            f"{kind} {how}, at the defaults: shoves you off after {wind.group(3) if wind else '-'} s held (the tell {tell:.2f} s, "
            f"{arms}), lands {bool(land)}, pushed {push:.0f} units, you slid {slid:.1f}, fell {fell}, back in its animation "
            f"{afoot}, no hand holds it {not held}, read as a yank {yanked}")


def case_shove():
    only = os.environ.get("RAGGRAB_SHOVERS", "")
    for kind, (spawn, want, belly, keyed) in SHOVERS.items():
        if only and kind not in only.split(","):
            continue
        # (Every setting at its default: its group's own time (the longest a grunt's 4 s: held 6.4 s). Before foeshove3
        # a grunt in the mock's still hand walked itself over in 1.2 to 2.7 s and a crossbow knight's own sway read as
        # yanks: their cases ran with both gates open and the time at 1 s.)
        flat = shove_play("shove_" + kind, spawn, belly, free=None, wait=460, end=6.0)
        cls, num = taken(flat)
        if skipped("shove", kind, cls, flat):
            continue
        wind, land, push, slid = shove_lines(flat)
        fell = bool(re.search(r"stagger: \d+ fell", flat))
        if kind == "zombie" and fell and not wind:
            # (a zombie gives way held or not, its Balance under the give-way's: down before its time, it never shoves)
            verdict(cls == want and not land and not bad(flat), f"zombie held still: gave way before its time (down: no shove) {fell}")
            continue
        shove_verdict(kind, want, keyed, flat)


def shovehand_take(kind, how, want, keyed, take, flat):
    cls, num = taken(flat)
    if skipped("shovehand", kind, cls, flat):
        return
    if kind == "grunt" and how == "struggling" and re.search(r"stagger: \d+ fell", flat):
        # (The lightest kind: a hand working it 12 cm to and fro uses its steps up and takes it over at about
        # 3 s, before its 4: toppled by the struggle, which is no yank and no shove.)
        wind, land, push, slid = shove_lines(flat)
        verdict(cls == want and not land and "yanked" not in flat and not bad(flat),
                f"grunt in a struggling hand, at the defaults: taken over by the struggle before its time (fell True), "
                f"no push landed {not land}, read as a yank {'yanked' in flat}")
        return
    shove_verdict(kind, want, keyed, flat, how=f"in a {how} hand (taken {take} frames on)")


def case_shovehand():
    for kind in ("grunt", "crossbowknight"):
        spawn, want, belly, keyed = SHOVERS[kind]
        for how in ("natural", "struggling"):
            keys, t = [], 0.6
            while t < 6.0:
                u = t - 0.6
                k = min(u / 0.5, 1.0)  # (eased in from the still hand that took it)
                if how == "natural":   # (3 cm about, slow: 0.3 m/s at most)
                    d = (0.03 * math.sin(2 * math.pi * 0.7 * u), 0.015 * math.sin(2 * math.pi * 1.3 * u + 1.0),
                         0.025 * math.sin(2 * math.pi * 0.9 * u + 2.0))
                else:                  # (12 cm to and fro sideways at 1.5 Hz, 8 cm at 1.1 Hz back and forth)
                    d = (0.12 * math.sin(2 * math.pi * 1.5 * u), 0.0, 0.08 * math.sin(2 * math.pi * 1.1 * u))
                keys.append(at(t, "main", add(belly, (k * d[0], k * d[1], k * d[2]))))
                t += 1.0 / 72
            # (The grunt fires at you, and its blast knocks you back, your hand with you: no yank either; it was in 1 take
            # of 4, 40 and 57 among them.)
            for take in (TAKES + (57,) if kind == "grunt" and how == "natural" else TAKES[:1]):
                shovehand_take(kind, how, want, keyed, take, shove_play(
                    f"shovehand_{kind}_{how}_{take}", spawn, belly, keys, free=None, wait=460, end=6.0, take=take))


def case_shovetopple():
    keys = [at(0.8, "main", TORSO), at(1.2, "main", add(TORSO, (0.7, 0.0, 0.0)))]
    flat = shove_play("shovetopple", GRUNT, TORSO, keys, free=1.0, wait=400)
    cls, num = taken(flat)
    wind, land, push, slid = shove_lines(flat)
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    broke = "breaks free after" in flat
    held = "holds monster_army" in marks(flat).get("end", "")
    verdict(cls == "monster_army" and fell and not wind and not land and not broke and held and not bad(flat),
            f"pulled over and held on: fell {fell}, a shove begun {bool(wind)}, broke free {broke}, still held {held}")


def case_shovesteep():
    flat = shove_play("shovesteep", ENFORCER, TORSO, extra=";tune vr_foegrab_shove_lean 0.1")
    cls, num = taken(flat)
    wind, land, push, slid = shove_lines(flat)
    again = re.search(r"shove-off: \S+ \(\d+\) too steep \(leaning ([\d.]+) of ([\d.]+) degrees, the hand [\d.]+ m/s\): its wind-up waits", flat)
    held = "holds monster_enforcer" in marks(flat).get("end", "")
    # (It sways: standing straighter than a tenth of its limit for a moment, its wind-up begins, as it should. Leaning
    # more than that as it begins is the failure. The lines round to a degree.)
    lean = re.search(r"winds up after [\d.]+ s held, leaning ([\d.]+) of ([\d.]+) degrees", flat)
    straight = bool(lean) and float(lean.group(1)) <= 0.1 * float(lean.group(2)) + 0.5
    waited = bool(again) and float(again.group(1)) > 0.1 * float(again.group(2))
    verdict(cls == "monster_enforcer" and waited and (straight if wind else (not land and held)) and not bad(flat),
            f"too steep to push from (the limit at a tenth): its wind-up waits {waited} (leaning "
            f"{again.group(1) if again else '-'} of {again.group(2) if again else '-'}); "
            + (f"begun once it stood straight {straight} (leaning {lean.group(1) if lean else '-'})" if wind else f"none begun, still held {held}"))


def case_shoveyank():
    # (its wind-up begins 1.5 s after the take at about 0.3: at 1.8; the yank at 1.9, in its tell: the hand 0.6 m aside
    # in 0.2 s, 3 m/s, held there. The yank's speed at its default: the hand's, evened over a tenth of a second.)
    keys = [at(1.9, "main", TORSO), at(2.1, "main", add(TORSO, (0.6, 0.0, 0.0)))]
    flat = shove_play("shoveyank", ENFORCER, TORSO, keys)
    cls, num = taken(flat)
    wind, land, push, slid = shove_lines(flat)
    off = re.search(r"shove-off: \S+ \(\d+\) called off ([\d.]+) s in: yanked \(the hand ([\d.]+) m/s\)", flat)
    winds = [float(x) for x in re.findall(r"winds up after ([\d.]+) s held", flat)]  # (s held as each wind-up began)
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    slipped = "limb grab slipped" in flat or "slips out of hand" in flat
    # (Called off, its time begun again: its next wind-up, if it is still held and standing, a whole time (1.5 s) on.)
    later = len(winds) < 2 or winds[1] >= winds[0] + 1.5
    verdict(cls == "monster_enforcer" and wind and off and later and (len(winds) > 1 or not land) and not bad(flat),
            f"a real yank in its wind-up (the hand 0.6 m in 0.2 s): called off {bool(off)} at {off.group(1) if off else '-'} s "
            f"in, the hand {off.group(2) if off else '-'} m/s; its wind-ups began {winds} s held (the next a whole time on "
            f"{later}), fell {fell}, slipped out of the hand {slipped}")


def case_shoveletgo():
    flat = shove_play("shoveletgo", ENFORCER, TORSO, [(1.95, "cmd -grabmain")])
    cls, num = taken(flat)
    wind, land, push, slid = shove_lines(flat)
    off = "called off" in flat and "let go of" in flat[flat.find("called off"):]
    afoot = "recovers from its stagger" in flat or bool(re.search(r"stagger: \d+ recovered", flat))
    verdict(cls == "monster_enforcer" and wind and off and not land and push == 0 and afoot and not bad(flat),
            f"let go of in its wind-up: called off {off}, a push landed {bool(land)}, pushed {push:.0f} units, it recovers {afoot}")


def case_shovesave():
    flat = shove_play("shovesave", ENFORCER, TORSO, [(1.95, "cmd save raggrab_shove"), (2.15, "cmd load raggrab_shove")])
    cls, num = taken(flat)
    wind = "winds up" in flat
    loaded = "a loaded game" in flat
    after = flat[flat.find("a loaded game"):] if loaded else ""
    landed = "lands" in after or "pushes you back" in after
    afoot = "recovers from its stagger" in after or bool(re.search(r"stagger: \d+ recovered", after))
    held = "holds monster_enforcer" in marks(flat).get("end", "holds monster_enforcer")
    verdict(cls == "monster_enforcer" and wind and loaded and not landed and afoot and not held and not bad(flat),
            f"saved and loaded in its wind-up: begun {wind}, loaded {loaded}, a push after the load {landed}, stands again "
            f"{afoot}, no hand holds it {not held}")


def pull_play(name, mon, way, dur, hold=2.2):
    """taken by the belly at 0.3 s, the hand `way` m to the side in `dur` s from 0.8 s; (class, fell s after the pull's
    start or None, "pulled off its feet" printed, the console)"""
    keys = [at(0, "main", TORSO), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", TORSO),
            at(0.8 + dur, "main", add(TORSO, (way, 0.0, 0.0)))]
    path = motion("raggrab_" + name, keys)
    flat = run(name, pre(mon, extra="tune vr_foegrab_raggrab_free 10") +
               f";vr_mock_play {path};wait{int(hold * 72)};-grabmain;wait5;toggleconsole;quit")
    cls, num = taken(flat)
    fell = re.search(r"stagger: \d+ fell at ([\d.]+) s", flat)
    # (the stagger's clock begins at the take, 0.5 s before the pull)
    return cls, (float(fell.group(1)) - 0.5 if fell else None), "pulled off its feet" in flat, flat


def case_pull():
    def line(kind, what, cls, fell, off):
        return f"{kind} {what}: taken {cls}, pulled off its feet {off}, over {'%.2f s after the pull began' % fell if fell is not None else 'never'}"
    for name, mon, want, way, dur, what in (("pull_grunt", "monster_army", "monster_army", 0.7, 0.4, "pulled 0.7 m in 0.4 s"),
                                            ("pull_grunt2", "monster_army", "monster_army", 0.5, 0.25, "pulled 0.5 m in 0.25 s"),
                                            ("pull_plain", GRUNT, "monster_army", 0.7, 0.4, "(the plain test one) pulled 0.7 m in 0.4 s"),
                                            ("pull_enforcer2", ENFORCER, "monster_enforcer", 0.7, 0.4, "pulled 0.7 m in 0.4 s")):
        cls, fell, off, flat = pull_play(name, mon, way, dur)
        verdict(cls == want and off and fell is not None and fell <= 0.6 and not bad(flat),
                line(want, what, cls, fell, off) + " (within 0.6 s)")
    for name, mon, want, way, dur, what in (("pull_enforcer", ENFORCER, "monster_enforcer", 0.5, 0.25, "pulled 0.5 m in 0.25 s (a grunt's pull)"),
                                            ("pull_knight", "monster_knight", "monster_knight", 0.7, 0.4, "pulled 0.7 m in 0.4 s"),
                                            ("pull_ogre", 1, "monster_ogre", 0.7, 0.4, "pulled 0.7 m in 0.4 s"),
                                            ("pull_hknight", "monster_hell_knight", "monster_hell_knight", 0.6, 0.15, "jerked 0.6 m in 0.15 s"),
                                            ("pull_slow", "monster_army", "monster_army", 0.7, 1.4, "led 0.7 m in 1.4 s"),
                                            ("pull_short", "monster_army", "monster_army", 0.3, 0.15, "pulled 0.3 m in 0.15 s")):
        cls, fell, off, flat = pull_play(name, mon, way, dur, hold=1.9)
        # (not by the pull's rule, and not over within a second of the pull: later its own steps may still take a
        # led grunt over, the old way)
        verdict(cls == want and not off and (fell is None or fell > 1.0) and not bad(flat),
                line(want, what, cls, fell, off) + " (no pull: stands a second at least)")


def case_still():
    only = os.environ.get("RAGGRAB_SHOVERS", "")
    for kind in ("grunt", "enforcer", "armedknight"):
        if only and kind not in only.split(","):
            continue
        spawn, want, belly, keyed = SHOVERS[kind]
        for how in ("still", "slightly moving"):
            for take in TAKES:
                keys, t = [], 0.6
                while how != "still" and t < 6.0:
                    u = t - 0.6
                    k = min(u / 0.5, 1.0)
                    d = (0.03 * math.sin(2 * math.pi * 0.7 * u), 0.015 * math.sin(2 * math.pi * 1.3 * u + 1.0),
                         0.025 * math.sin(2 * math.pi * 0.9 * u + 2.0))
                    keys.append(at(t, "main", add(belly, (k * d[0], k * d[1], k * d[2]))))
                    t += 1.0 / 72
                # Isolate balance under 3 cm of hand wobble from aiming, shooting and
                # hit reactions. Fight and liftgun cover live fire separately.
                flat = shove_play(f"still_{kind}_{how.split()[0]}_{take}", spawn, belly, keys, free=None, wait=460, end=6.0,
                                  extra=";tune vr_agrunt_ragfire_held 0", take=take)
                cls, num = taken(flat)
                if skipped("still", kind, cls, flat):
                    continue
                off = "pulled off its feet" in flat
                shove_verdict(kind, want, keyed, flat, how=f"in a {how} hand (held fire off, taken {take} frames on, pulled off its feet {off})")
                if off:
                    verdict(False, f"{kind} in a {how} hand (taken {take} frames on): pulled off its feet by a hand that did not pull")


def case_fiend():
    """(foerigs) The fiend's own cases; its kindlook, kindsave, kindkill and shove are the kinds' (KINDS, SHOVERS)."""
    # the firm pull, healthy: it stands and recovers
    cls, flat, st = led(FIEND, "fiend_pull", hold=FIEND_CHEST)
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    up = "it recovers" in flat or bool(re.search(r"stagger: \d+ recovered", flat))
    back = "recovers from its stagger" in flat
    verdict(cls == FIEND and not fell and up and back and not bad(flat),
            f"fiend, the knight case's pull: taken {cls}, fell {fell}, recovered {up}, back in its animation {back} (led {st:.1f} units)")
    # at a fifth of its health: over, then up by the blended get-up
    keys = [at(0, "main", FIEND_CHEST), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", FIEND_CHEST),
            at(1.2, "main", add(FIEND_CHEST, (0.7, 0.0, 0.0))), (2.2, "cmd -grabmain")] + named(2.4, "down") + named(9.5, "end")
    flat = play("fiend_hurt", FIEND, keys, wait=720, extra=";vr_foegrab_hurt 0.2;wait5")
    cls, num = taken(flat)
    r = resist(flat)
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    active_up = "rises through its get-up" in flat or "rises through frames" in flat
    end = marks(flat).get("end", "")
    afoot = "vr_ragdoll_list: 0 ragdolls" in end
    verdict(cls == FIEND and 0.45 <= r <= 0.6 and fell and not active_up and afoot and not bad(flat),
            f"fiend at a fifth of its health, the same pull: its resistance {r:.2f}, fell {fell}, its get-up an active one "
            f"{active_up} (the blended one, as after any knockdown of its), afoot again {afoot}")
    # both hands on its arms
    keys = [at(0, "main", FIEND_ARM), at(0, "off", FIEND_ARM2), (0.3, "cmd +grabmain"), (0.35, "cmd +graboff")] + named(0.9, "held") + \
           [(1.0, "cmd -graboff"), (1.05, "cmd -grabmain")] + named(3.0, "end")
    flat = play("fiend_2h", FIEND, keys, wait=260)
    cls, num = taken(flat)
    hands = most_hands(flat)
    back = "recovers from its stagger" in flat
    verdict(cls == FIEND and hands == 2 and back and not bad(flat),
            f"fiend, both hands on its arms: taken {cls}, held by {hands} hands, let go: back in its animation {back}")
    # killed with no hand on it: no active death (nothing of its but the limb grab is driven); an ogre's is one
    drives = {}
    for kind, mon in (("fiend", FIEND), ("ogre", 1)):
        keys = [at(0, "main", REST), at(0, "off", REST), (0.5, "cmd vr_test_kill 1")] + named(0.75, "dying") + named(3.0, "end")
        flat = play("fiend_death_" + kind, mon, keys, wait=260)
        # (the log's "ragdoll: N active death ..." line, and vr_ragdoll_list's "drive:" of its corpse at the end)
        last = re.findall(r"drive: (\w+)", flat)
        drives[kind] = (bool(re.search(r"ragdoll: \d+ active death", flat)), last[-1] if last else "no ragdoll",
                        "limb grab" in flat or bad(flat))
    verdict(not drives["fiend"][0] and drives["fiend"][1] == "none" and drives["ogre"][0] and not drives["fiend"][2] and
            not drives["ogre"][2],
            f"fiend killed with no hand on it: an active death {drives['fiend'][0]}, its corpse's drive: {drives['fiend'][1]} "
            f"(limp, as before); an ogre's the same way: an active death {drives['ogre'][0]}, drive: {drives['ogre'][1]}")


def case_shoveoff():
    flat = shove_play("shoveoff", GRUNT, TORSO, extra=";vr_foegrab_shoveoff 0")
    cls, num = taken(flat)
    wind, land, push, slid = shove_lines(flat)
    broke = re.search(r"breaks free after ([\d.]+) s held by a limb", flat)
    verdict(cls == "monster_army" and broke and 1.4 <= float(broke.group(1)) <= 1.7 and not wind and "shoved you off" not in flat and
            not bad(flat),
            f"the shove off: broke free after {broke.group(1) if broke else '-'} s by its time alone, a wind-up {bool(wind)}")


if __name__ == "__main__":  # (limbrip_test.py takes its room, hands and motions from here)
    for c in CASES:
        {"scrag": case_scrag, "split": case_split, "water": case_water, "neck": case_neck, "pose": case_pose, "wake": case_wake, "fight": case_fight, "pull": case_pull, "still": case_still, "shove": case_shove, "shovetopple": case_shovetopple, "shovesteep": case_shovesteep, "shoveyank": case_shoveyank,
         "shoveletgo": case_shoveletgo, "shovesave": case_shovesave, "shoveoff": case_shoveoff, "shovehand": case_shovehand,
         "mummy": lambda: by_class("mummy", "monster_mummy", "monster_mummy", False),
         "miniboss": lambda: by_class("miniboss", "ad_monster_justice", "monster_justice", True, hold=(0.09, 1.1, NEAR), led_most=14),
         "minithigh": lambda: by_class("minithigh", "ad_monster_justice", "monster_justice", True, hold=(0.09, 0.78, NEAR), part="thigh"),
         "kindlook": case_kindlook, "zombie": case_zombie, "ogre": case_ogre, "hurt": case_hurt, "slip": case_slip, "yank": case_yank, "slipfar": case_slipfar, "drag": case_drag, "arm": case_arm, "weak": case_weak, "leg1": lambda: case_leg(1), "leg2": lambda: case_leg(2), "lift": case_lift,
         "knight": case_knight, "free": case_free, "off": case_off, "save": case_save, "pain": case_pain,
         "kindsave": case_kindsave, "kindkill": case_kindkill, "zombielife": case_zombielife,
         "zombieheld": case_zombieheld, "fiend": case_fiend, "dog": case_dog, "liftgun": case_liftgun}[c]()
    TALLY.verdict()
