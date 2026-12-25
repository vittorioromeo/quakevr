#!/usr/bin/env python3
"""limbblade_test.py <agent> [cases...] -- cut-off limbs and heads on a blade in the player's hand (vr_skewer.cpp, vr_box3d_limb.cpp;
archive/ROUND29.md "limbsys"). The hand is the mock headset's, so the client draws the blade where the server has it: both are read.

  sword_limb  sword_head  axe_limb  axe_head
      put on the blade as a stab (the sword) or a cut (the axe) puts it (vr_limb_test 47, 48), then:
      rest    the blade runs through its flesh; the parts past the joint hang below it; drawn where the server has it.
      slow    carried and swung 0.3 m each way at 0.6 m/s, and turned: still on it, the joints whole.
      off     swung 1.2 m in 0.12 s and stopped dead: what was cut onto the axe's edge flies off (vr_embed_cuton_fling); what a
              sword went through stays on (it comes off by hand or with a switch: vr_skewer.cpp).
      hand    the other hand takes it (on the axe, put on again): in that hand, off the blade.
"""
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import qvrtest  # noqa: E402

AGENT = sys.argv[1]
TALLY = qvrtest.Tally("limbblade")
DRAW = "-Draw" in sys.argv
CASES = [a for a in sys.argv[2:] if not a.startswith("-")] or ["sword_limb", "sword_head", "axe_limb", "axe_head"]
FILTER = "limbblade:|^limb \\d|drawn limb|skewer:|handslot:|MARK|rror|CRASH|carry:"
MOTIONS = os.path.join(qvrtest.tree(AGENT), "quakevr", "motions")
HAND = (0.2, 1.25, -0.45)
ALONG = {"swo": 0.71, "axe": 0.90}  # (the piece on the weapon, from the handle to the tip)
TURN = "-55 25 0"  # (the blade up and across: what is on it hangs beside it)


def look(t, mark):
    # (One line: a frame's commands each go ahead of the one before, so that as lines of their own they ran last first and
    # each look was read as the mark's before it.)
    return [(t, "cmd echo MARK %s;vr_limb_list;vr_limb_test 49;vr_limb_drawn" % mark)]


def motion(case):
    put = "cmd vr_limb_test %d" % (48 if "head" in case else 47)
    rel = lambda t, d: (t, "rel main %.3f %.3f %.3f" % d)
    keys = [(0, "cmd vr_mock_hand main %.3f %.3f %.3f" % HAND), (0.05, "cmd vr_mock_hand_turn main " + TURN), (0.3, put)] + look(2.4, "rest")
    if DRAW:
        keys += [(2.45, "cmd screenshot")]
    # (The hand's turn is by so much more each time: 30 degrees in half a second.)
    keys += [rel(2.6, (0, 0, 0)), rel(3.1, (0.3, 0, 0)), rel(4.1, (-0.3, 0, 0)), rel(4.6, (0, 0, 0))]
    keys += [(4.7 + 0.05 * i, "cmd vr_mock_hand_turn main 0 3 0") for i in range(1, 11)]
    keys += look(6.7, "calm") + look(6.75, "slow")
    keys += [rel(7.6, (0, 0, 0)), rel(7.72, (-1.2, 0, 0)), rel(8.1, (-1.2, 0, 0)), rel(8.6, (0, 0, 0))] + look(9.6, "off")
    if case == "axe_head":  # (the head thrown off bursts on the wall: another's)
        keys += [(10.0, "cmd vr_embed_cuton 0"), (10.1, "cmd vr_decap_test 1"), (10.9, "cmd vr_embed_cuton 1")]
    keys += ([(11.0, put)] if case.startswith("axe") else []) + look(12.0, "again")
    # (The hand glides there: put there at once, it strikes what is on the blade off it.)
    near = "cmd vr_mock_hand_to off nearest %s 0 palm" % ("vr_limb" if "limb" in case else "monster_army")
    keys += [(12.05, "cmd vr_mock_hand_glide 0.6"), (12.1, "cmd vr_mock_hand_to off held %.2f" % ALONG[case[:3]]), (12.8, near), (13.5, "cmd +graboff")]
    keys += [(13.9, "cmd vr_mock_hand_glide 0.15"), (13.92, "cmd vr_mock_hand_to off by -6 18 -4")] + look(14.8, "hand")
    name = "limbblade_" + case
    os.makedirs(MOTIONS, exist_ok=True)
    with open(os.path.join(MOTIONS, name + ".mock"), "w") as f:
        f.writelines("%.3f %s\n" % k for k in sorted(keys, key=lambda k: k[0]))
    return "quakevr/motions/%s.mock" % name


def play(case):
    scene = "limb_blade_axe" if case.startswith("axe") else "vr_skewer_snap"
    cut = "vr_decap_test 1;wait20;vr_test_kill 1;wait120;vr_limb_test 3"
    script = ("sv_random_seed 7;vr_scenario %s;wait150;god;notarget;developer 1;vr_debug_carry 1;vr_test_spawn_dead 0;vr_embed_cuton 0;%s;wait250;vr_embed_cuton 1;vr_mock_play %s;"
              "wait1180;toggleconsole;quit" % (scene, cut, motion(case)))
    args = ["-Script", script, "-Filter", FILTER, "-Timeout", "200"] + (["-Draw", "-Out", "limbblade_%s.png" % case] if DRAW else [])
    out = qvrtest.run_sh(AGENT, args).replace("\r", "")
    with open(os.path.join(qvrtest.tree(AGENT), "scratch", "limbblade_%s.txt" % case), "w") as f:
        f.write(out)
    return case, " ".join(out.split())


def places(text):
    return {int(b): tuple(float(x) for x in (x, y, z)) for b, x, y, z in re.findall(r"\[(\d) at (\S+) (\S+) ([-\d.]+)\]", text)}


def read(flat, mark, num):
    """(on the blade?, flesh's distance from its place, that from the blade's line, the joints' gap, {part: server}, {part: drawn})"""
    part = re.search(r"MARK %s (.*?)(?=MARK|$)" % mark, flat)
    part = part.group(1) if part else ""
    on = re.search(r"limbblade: %d on the blade in hand 1[^:]*: its flesh (\S+) units .*?that (\S+) off" % num, part)
    srv = re.search(r"(?<!drawn )limb %d (.*?)(?=(?<!drawn )limb \d|vr_limb_list|drawn limb|limbblade|MARK|$)" % num, part)
    cl = re.search(r"drawn limb %d (.*?)(?=drawn limb|MARK|limb \d|$)" % num, part)
    gap = re.search(r"gap ([\d.]+)", srv.group(1)) if srv else None
    return (on is not None, float(on.group(1)) if on else 99, float(on.group(2)) if on else 99, float(gap.group(1)) if gap else 0,
            places(srv.group(1)) if srv else {}, places(cl.group(1)) if cl else {})


def far(a, b):
    return max((sum((p - q) ** 2 for p, q in zip(a[k], b[k])) ** 0.5 for k in a if k in b), default=99)


def bent(a, b):
    """How far apart the two shapes are, wherever they are: the distances between their parts compared."""
    d = lambda s, i, k: sum((p - q) ** 2 for p, q in zip(s[i], s[k])) ** 0.5
    return max((abs(d(a, i, k) - d(b, i, k)) for i in a for k in a if i < k and i in b and k in b), default=99)


def judge(case, flat):
    puts = re.findall(r"limbblade: (?:limb|head) (\d+) (on|NOT on) the", flat)
    TALLY.check(len(puts) == (2 if case.startswith("axe") else 1) and all(p[1] == "on" for p in puts), "%s: goes on (%s)" % (case, puts))
    if not puts:
        return
    num, again = int(puts[0][0]), int(puts[-1][0])
    limb = "limb" in case
    on, flesh, line, gap, srv, cl = read(flat, "rest", num)
    TALLY.check(on and flesh < 0.3 and line < 2.5, "%s: at rest on it: its flesh %.2f units from its place, %.2f off the blade's line" % (case, flesh, line))
    if limb:
        root = re.search(r"MARK rest .*?limb %d \S+ \d+ parts, root (\w+)" % num, flat)
        hang = min((v[2] for v in srv.values()), default=99) - (max((v[2] for v in srv.values()), default=0))
        TALLY.check(len(srv) >= 2 and hang < -2 and gap < 0.3, "%s: hangs by its %s: the other part %.1f units lower, the joint %.2f apart" % (case, root.group(1) if root else "-", -hang, gap))
        TALLY.check(far(srv, cl) < 0.5, "%s: drawn where the server has it (%.2f units off at most)" % (case, far(srv, cl)))
    on, flesh, line, gap, srv, cl = read(flat, "slow", num)
    TALLY.check(on and flesh < 0.3 and gap < 0.3, "%s: carried, swung slowly and turned: on it %s, its flesh %.2f units off its place, the joint %.2f apart" % (case, on, flesh, gap))
    if limb:
        moved = far(read(flat, "calm", num)[4], srv)
        TALLY.check(moved < 0.5, "%s: 1.2 s after the turn it hangs still (%.2f units in 0.05 s)" % (case, moved))
        # (Drawn on the blade as it is drawn, that knocked by what it met (vr_held.cpp's skewered gibs): the shape as the
        # server's a frame ago, the place as far off as the blade.)
        TALLY.check(bent(srv, cl) < 1 and far(srv, cl) < 4, "%s: drawn bent as the server has it after that too (%.2f; its place %.2f off)" % (case, bent(srv, cl), far(srv, cl)))
    on = read(flat, "off", num)[0]
    if case.startswith("axe"):
        TALLY.check(not on, "%s: a hard swing stopped dead: off it (%s)" % (case, "; ".join(re.findall(r"skewer: \S+ (?:flung off the edge: [\d.]+ m/s|falls off)", flat))))
    else:
        TALLY.check(on, "%s: a hard swing stopped dead: speared, it stays on" % case)
    tail = flat[flat.find("MARK again"):]
    TALLY.check(read(flat, "again", again)[0] and not read(flat, "hand", again)[0] and re.search(r"skewer: \S+ taken by hand 0", tail),
                "%s: the other hand takes it off (%s)" % (case, "; ".join(re.findall(r"skewer: \S+ (?:held|taken|tugged)[^:]*?hand \d|handslot: off hand takes \S+", tail))))
    TALLY.check(not re.search(r"Host_Error|SV_Error|CRASH", flat), "%s: no errors" % case)


with ThreadPoolExecutor(3) as ex:
    for got in ex.map(play, CASES):
        judge(*got)
sys.exit(TALLY.verdict())
