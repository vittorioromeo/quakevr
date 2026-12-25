"""The hands on a held enemy's limb, and on one torn off (ROUND29 "limbrip"; vr_view_hands.cpp reposeOnSurface, vr_foegrab_rip):
python limbhands_test.py <agent> [case ...]

Each case takes a zombie's limb with the mock's hands, leads it to an arm's reach and reads the drawn hand there, tears the
limb off and reads the hand on the torn piece:
  arm, leg, head   the right hand's.
  left             an arm in the left hand.
  both             an arm in each hand.
  loose            a torn arm dropped and picked up again: the measure the torn piece in the hand is held to.
  rock             a rock picked up: the same.
  kinds            a grunt's, a knight's, an enforcer's and a death knight's upper arm (Tear Limbs Off at Always).
  flat, seat2      flat-screen play: a zombie knocked down and held with Grab / Pull, then the punch key; by the second
                   seat of a splitscreen game.

Read (vr_ragdoll_hand_probe, vr_body_wrist_info): the gap between the drawn hand's wrist and the drawn forearm's end, the palm's and the
nearest fingertips' distance from the surface, how far the fingers are closed (0 open .. 4 a fist) and how deep the hand's mesh
is in it. Before 2026-12-23: a torn arm hung 25 cm off
the palm, a leg 11, the fist 7 to 8 cm inside a held head; a hand that took a limb past its arm's reach left the wrist (48 to 59 cm off it).
Needs the hands posed (-Draw). ~10 s a case."""
import os
import re
import sys

os.environ["TB_NODRAW"] = "0"
sys.argv[2:], WANTED = [], sys.argv[2:]  # (raggrab_test reads its cases from here: none)
import raggrab_test as rg  # noqa: E402
from raggrab_test import qvrtest  # noqa: E402

TALLY = qvrtest.Tally("limbhands")
CARRIED = 8.5   # cm: ... from a piece in the hand: a loose limb picked up reads 4.1 to 8.2, lying in its fingers, so:
CARRYTIPS = 3   # fingertips on it, at least
GRIP = 3.0      # cm: the palm's middle from the surface, at most (it is hollow: a rock in the hand reads 2.8)
SINK = 2.5      # cm: the hand's mesh in it, at most (a loose limb picked up: 1.8)
SINK_THUMB = 4.5  # cm: ... where the thumb alone goes in (known: 3.4 under an enforcer's shoulder plate, 4.3 in a zombie's
#                   ragged chest, flat-screen's grip)
WRIST = 1.0     # cm: the wrist past the end of its forearm, at most
CLOSED = 1.0    # the fingers' closure, at least, unless they all lie on it, or
ONIT = 1.0      # cm: all four fingertips this near what is drawn, and the thumb's or the palm
TWO = 2         # fingertips within TIP cm of the surface or more (a fist round a thin limb closes past it)
TIP = 2.8  # (2.7: the little finger on a knight's sleeve)
FIST = 2.9      # closed as far as this with the palm within ROUND cm: a whole fist round a limb thinner than its hollow (a
ROUND = 2.0     # zombie's forearm), whose fingertips meet the palm beyond it, not the limb:
FISTTIP = 6.0   # three of them this near it at least (6.3 to 7.8: the fist is past its end)
EXTRA = "tune vr_foegrab_raggrab_free 30;vr_foegrab_shoveoff 0;vr_shot_hide 1;vr_foegrab_debug 1;tune vr_foegrab_rip_yank 2.5" + os.environ.get("LIMBHANDS_EXTRA", "")
ZOMBIE = 2
REST = {"main": (0.35, 0.5, -0.3), "off": (-0.35, 0.5, -0.3)}
SHOTS = [c for c in os.environ.get("LIMBHANDS_SHOTS", "").split("|") if c]  # "x y z pitch yaw|...": pictures at each reading
OTHER = {"main": "off", "off": "main"}


def put(hand, p):
    return "cmd vr_mock_hand %s %.3f %.3f %.3f" % (hand, *p)


def grip(t, hand, on):
    """The button and the grip's own reading (the fingers follow it: vr_mock's stays 0 with the button alone)."""
    return [(t - 0.01, f"grip {hand} {0 if on else 1}"), (t, f"cmd {'+' if on else '-'}grab{hand}"), (t + 0.02, f"grip {hand} {1 if on else 0}")]


def read(t, tag):
    return [(t, "cmd echo MARK " + tag), (t + 0.03, "cmd vr_ragdoll_hand_probe"), (t + 0.05, "cmd vr_body_wrist_info"), (t + 0.06, "cmd vr_grip_contacts 30"), (t + 0.08, "cmd echo MARK end")] + [
        k for i, c in enumerate(SHOTS) for k in ((t + 0.1 + 0.08 * i, "cmd vr_mock_camera " + c), (t + 0.15 + 0.08 * i, "cmd screenshot"))]


def side(hand, p):
    return (p[0] if hand == "main" else -p[0], p[1], p[2])


def rel(t, hand, d):
    return (t, "rel %s %.3f %.3f %.3f" % (hand, *side(hand, d)))


def hold(spots, lead):
    """`spots`: {hand: the ragdoll part}, each led by `lead` in 1.4 s (tracking space, the right hand's; the left's mirrored)."""
    first = "main" if "main" in spots else "off"
    other = OTHER[first]
    keys = [(0, put(first, REST[first])), (0, put(other, (rg.TORSO2[0] if other == 'off' else -rg.TORSO2[0], *rg.TORSO2[1:])))] + grip(0.25, other, True)
    keys += [(0.45, f"cmd vr_mock_hand_to {first} ragdoll {spots[first]}")] + grip(0.48, first, True) + grip(0.6, other, False)
    if other in spots:
        keys += [(0.7, f"cmd vr_mock_hand_to {other} ragdoll {spots[other]}")] + grip(0.73, other, True)
    else:
        keys += [(0.63, put(other, REST[other]))]
    for h in spots:
        keys += [rel(1.45, h, (0, 0, 0)), rel(2.85, h, lead)]
    return keys + read(0.95, "taken") + read(3.35, "held")


def tear(spots, lead, d):
    """The yank, 3.75 to 3.9 s: read in the pull, at 3.81 (it gives at 3.86 at the soonest), as it has torn and
    is in the hand (the piece moves there over 0.3 s at most: carryEaseTime), and after."""
    keys = [(3.65, "cmd vr_foegrab_rip 2")]
    for h in spots:
        keys += [rel(3.75, h, lead), rel(3.9, h, [a + b for a, b in zip(lead, d)])]
    return keys + read(3.78, "pull") + read(4.25, "tore") + read(4.65, "torn")


PROBED = ("|^grip|MARK|ragdoll hand|hand main|hand off|drawn .* degrees|grasp|limb's|cm from|deepest|pulls at|vr_mock_hand_to|"
          "^wrist [01]|wrist off|the hand's|the wrist|^GQA")


def go(name, plays, spawn=None, mon=ZOMBIE):
    script = rg.pre(mon, extra=EXTRA) if spawn is None else f"map vrtesthall;wait60;setpos -300 0 24 0 0 0;wait5;noclip 0;wait10;god;developer 1;{EXTRA};{spawn}"
    for i, keys in enumerate(plays):
        script += f";vr_mock_play {rg.motion(f'limbhands_{name}{i}', keys)};wait{int(72 * max(k[0] for k in keys)) + 40}"
    args = ["-Script", script + ";toggleconsole;quit", "-Filter",
            rg.FILTER + PROBED, "-Timeout", "300", "-Draw"]
    out = rg.testbatch.run_sh(rg.AGENT, args).replace("\r", "")
    with open(os.path.join(rg.SCRATCH, f"limbhands_test_{name}.txt"), "w") as f:
        f.write(out)
    return " ".join(out.split())


def fits(flat, tag, hand):
    """(the palm's, the fingertips' distances, the closure, the mesh's depth, the wrist's gap) as read at `tag`; None: not held."""
    m = re.search(rf"MARK {tag} (.*?)MARK end", flat)
    body = m.group(1) if m else ""
    mine = " ".join(p for p in re.split(r"(?=ragdoll hand (?:main|off))", body) if p.startswith("ragdoll hand " + hand))
    fit = re.search(r"drawn curl ([\d.]+) .*?palm (-?[\d.]+) cm from the limb's surface; fingertips ([-\d. ]+) cm", mine)
    sink = re.search(r"mesh ([\d.]+) cm in it", mine)
    wrist = re.search(r"wrist %d: rig .*?arm's wrist off the hand's (-?[\d.]+) mm" % (hand == "main"), body)
    if not fit:
        return None
    return (float(fit.group(2)), [float(x) for x in fit.group(3).split()], float(fit.group(1)), float(sink.group(1)) if sink else 0.0,
            float(wrist.group(1)) / 10 if wrist else -1.0)  # (-1: no arm drawn)


def skin(flat, tag, hand):
    """The gaps of the thumb's to the little finger's and the palm's skin (vr_grip_contacts, cm; negative: in it); None: not read."""
    m = re.search(rf"MARK {tag} (.*?)MARK end", flat)
    g = re.findall(r"GQA %d \S+ ([-\d. ]+)" % (hand == "main"), m.group(1) if m else "")
    g = [float(x) for x in g[-1].split()] if g else []
    return g if len(g) == 6 else None


def joined(name, flat, tag, hand):
    f = fits(flat, tag, hand)
    TALLY.check(bool(f) and 0.0 <= f[4] <= WRIST, f"{name}, {tag}, {hand} hand: " + (f"wrist {f[4]:.2f} cm off its arm" if f else "nothing held"))


def good(name, flat, tag, hand, deep=SINK):
    f = fits(flat, tag, hand)
    if not f:
        TALLY.check(False, f"{name}, {tag}, {hand} hand: nothing held")
        return
    palm, tips, closed, sink, wrist = f
    near = sum(abs(t) <= TIP for t in tips)
    touch = skin(flat, tag, hand)
    held = touch is not None and max(touch) <= ONIT  # (laid on it with all its skin: the palm's middle is hollow, the thumb lies on its side)
    carried = abs(palm) > GRIP and tag in ("tore", "torn", "loose")
    TALLY.check(abs(palm) <= (CARRIED if carried else GRIP) and (near >= (CARRYTIPS if carried else TWO) or closed >= FIST and abs(palm) <= ROUND and sum(abs(t) <= FISTTIP for t in tips) >= 3) and (closed >= CLOSED or near == 5 or all(abs(t) <= ONIT for t in tips[1:]) and min(abs(tips[0]), abs(palm)) <= ONIT or held) and sink <= deep and 0.0 <= wrist <= WRIST,
                f"{name}, {tag}, {hand} hand: palm {palm:.1f} cm off, fingertips {' '.join('%.1f' % t for t in tips)} ({near} on it), closed {closed:.2f}, "
                f"{sink:.1f} cm in it, wrist {wrist:.2f} cm off its arm, skin {' '.join('%.1f' % t for t in touch) if touch else 'not read'}")


ARM, LEG, HEAD, UPPER = "forearm_l", "shin_l", "head", "upperarm_l"
KNIGHTS = "arm_l"
FLAT_X = int(os.environ.get("LIMBHANDS_FLAT_X", "-98"))
LEAD = {ARM: (-0.05, 0.35, 0.75), LEG: (0.0, 0.4, 0.8), HEAD: (0.1, -0.1, 0.65)}  # to an arm's reach
NEAR = (0.25, 1.05, -0.55)
YANK = {ARM: (0.1, 0.6, 0.3), LEG: (0.3, 0.35, 0.5), HEAD: (0.25, 0.15, 0.6)}  # (in the arm's reach all the way)


def case_part(name, spots, yank=None):
    part = next(iter(spots.values()))
    flat = go(name, [hold(spots, LEAD[part]) + tear(spots, LEAD[part], yank or YANK[part])])
    n = len(re.findall(r"ahead of it: torn off", flat))
    TALLY.check(n >= 1, f"{name}: {n} torn off")  # (the first kills it: the other hand may keep hold of the body)
    for hand in spots:  # (taken 1.2 m off, past an arm's reach: the hand stays on the arm, short of the limb)
        joined(name, flat, "taken", hand)
    for tag in ("held", "pull", "tore", "torn"):
        for hand in spots:
            if tag == "pull" and len(spots) > 1:
                continue  # (two hands parting: one has torn its limb off by then)
            good(name, flat, tag, hand)


def case_arm():
    case_part("arm", {"main": ARM})


def case_leg():
    case_part("leg", {"main": LEG})


def case_head():
    case_part("head", {"main": HEAD})
    # (a head comes off in one part; the death knight's, over 40 cm wide with its helm, hung by its neck's edge)
    for name, mon in (("grunt", 0), ("knight", 5), ("death knight", "monster_hell_knight")):
        flat = go("head_" + name.replace(" ", "_"), [hold({"main": HEAD}, LEAD[HEAD]) + tear({"main": HEAD}, LEAD[HEAD], YANK[HEAD])], mon=mon)
        n = len(re.findall(r"ahead of it: torn off", flat))
        TALLY.check(n == 1, f"{name}'s head: {n} torn off")
        for tag in ("tore", "torn"):
            good(f"{name}'s head", flat, tag, "main", SINK)
            touch = skin(flat, tag, "main")
            TALLY.check(bool(touch) and max(touch) <= ONIT, f"{name}'s head, {tag}: the furthest skin " + (f"{max(touch):.1f} cm off" if touch else "not read"))


def case_left():
    case_part("left", {"off": "forearm_r"})


def case_both():
    case_part("both", {"main": ARM, "off": "forearm_r"}, (0.45, 0.35, 0.2))


def case_kinds():
    # (the upper arm: a grunt's forearm holds its gun, and the hand may take that; a knight's body has none by that name)
    for name, mon, part in (("grunt", 0, UPPER), ("knight", 5, KNIGHTS), ("enforcer", 8, UPPER), ("death knight", "monster_hell_knight", UPPER)):
        spots = {"main": part}
        flat = go("kind_" + name.replace(" ", "_"), [hold(spots, LEAD[ARM]) + tear(spots, LEAD[ARM], YANK[ARM])], mon=mon)
        n = len(re.findall(r"ahead of it: torn off", flat))
        TALLY.check(n == 1, f"{name}: {n} torn off")
        for tag in ("held", "pull", "tore", "torn"):
            good(name, flat, tag, "main", SINK_THUMB)


def flatscreen(name, seat=0):
    by = f"seat {seat} " if seat else ""
    begin = (f"coop 1;maxplayers 4;map vrtesthall;wait60;setpos -360 0 24 35 0 0;seat_fill {seat};wait150;god;notarget;" if seat
             else "map vrtesthall;wait60;")
    probe = lambda tag: f"echo MARK {tag};{by}vr_ragdoll_hand_probe;{by}vr_body_wrist_info;wait2;echo MARK end;" + "".join(
        f"{by}vr_mock_camera {c};wait3;screenshot;" for c in SHOTS)
    script = (f"sv_random_seed 7;{begin}{by}setpos -300 0 24 35 0 0;wait5;{by}noclip 0;wait10;{by}god;{by}notarget;developer 1;"
              f"{EXTRA};vr_foegrab_rip 1;vr_test_spawn_facing 1;{by}vr_physics_spawn monster_zombie 44;wait40;vr_knockdown_test 0;"
              f"wait110;{by}setpos {FLAT_X} -2 24 60 0 0;wait10;{by}impulse 96;wait60;{probe('held')}{by}vr_flat_punch main;wait28;"
              f"{probe('tore')}wait60;{probe('torn')}toggleconsole;quit")
    out = rg.testbatch.run_sh(rg.AGENT, ["-ExtraArgs", "-flatscreenmode -noudp" if seat else "-flatscreenmode", "-Script", script, "-Filter",
                                         rg.FILTER + PROBED + "|flat grab", "-Timeout", "300", "-Draw"]).replace("\r", "")
    with open(os.path.join(rg.SCRATCH, f"limbhands_test_{name}.txt"), "w") as f:
        f.write(out)
    flat = " ".join(out.split())
    n = len(re.findall(r"ahead of it: torn off", flat))
    TALLY.check(n == 1, f"{name}: {n} torn off")
    hands = [h for h in ("main", "off") if fits(flat, "held", h)]
    TALLY.check(bool(hands), f"{name}: held by {' and '.join(hands) or 'no hand'}")
    for h in hands:
        good(name, flat, "held", h, SINK_THUMB)
    for tag in ("tore", "torn"):
        good(name, flat, tag, "main", SINK_THUMB)


def case_flat():
    flatscreen("flat")


def case_seat2():
    flatscreen("seat2", seat=2)


def pick(cls):
    """Let go of what is held, and the nearest `cls` picked up off the floor."""
    keys = [(0, put("off", REST["off"]))] + grip(0.1, "main", False)
    keys += [(1.5, f"cmd vr_mock_hand_to main nearest {cls} 12"), (1.6, f"cmd vr_mock_hand_to main nearest {cls} 12")] + grip(1.7, "main", True)
    keys += [(1.74 + 0.04 * i, f"cmd vr_mock_hand_to main nearest {cls} {10 - 2 * i} palm") for i in range(6)]
    return keys + [(2.05, put("main", NEAR))] + read(3.2, "loose")


def case_loose():
    flat = go("loose", [hold({"main": ARM}, LEAD[ARM]) + tear({"main": ARM}, LEAD[ARM], YANK[ARM]), pick("vr_limb")])
    good("loose", flat, "loose", "main")


def case_rock():
    flat = go("rock", [pick("vr_rock")], "vr_physics_spawn vr_debris_piece 24;wait60")
    good("rock", flat, "loose", "main")


LEAD.update({"forearm_r": LEAD[ARM]})
YANK.update({"forearm_r": YANK[ARM]})


def main():
    TALLY.reset()
    for c in WANTED or ["arm", "leg", "head", "left", "both", "loose", "rock", "kinds", "flat", "seat2"]:
        globals()["case_" + c]()
    return TALLY.verdict()


if __name__ == "__main__":
    sys.exit(main())
