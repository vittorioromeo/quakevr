"""Shots push the crates (ROUND28 "cratefeel"): python crateshot_test.py <agent> [--measure]

On vrragtriggers (an open floor, crates of both sizes), each case puts a small (40 kg) or a large (65 kg) crate 160 units
ahead of the player, lets it lie still, fires at it from the eyes (vr_physics_fire) and reads how far it went and turned
once it is asleep again (vr_physics_list). One game, fixed frames, fixed seed. `--measure` prints the table alone.

Checks: every kind of shot moves the crate away along the shot; a large one less than a small one; a shotgun blast more than
a pellet; nothing is launched (it stays on the floor, under a stride); a hit off its middle turns it; a nail into a stack of
three leaves it standing. Verdict: `crateshot: N passed, M failed`.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from qvrtest import Tally, run_sh, tree  # noqa: E402

AGENT = sys.argv[1] if len(sys.argv) > 1 else "carvedidx"
MEASURE = "--measure" in sys.argv[2:]
T = Tally("crateshot")
SMALL, LARGE, THIRD = 40, 41, 43  # vrragtriggers' crates by entity (fixed seed): small, large, small
HALF = {SMALL: 16, LARGE: 24}
ROW = re.compile(r"^\s+(\d+) vr_crate (-?[\d.]+) (-?[\d.]+) (-?[\d.]+) angles (-?\d+) (-?\d+) (-?\d+) vel (\d+) (\w+)", re.M)
KINDS = [("pellet", 10, 1, 0), ("4 pellets (24 N s)", 10, 4, 0), ("shotgun (6 pellets)", 10, 6, 0), ("super shotgun (14)", 10, 14, 0), ("nail", 1, 1, 0),
         ("nailgun, 1 s (10)", 1, 10, 7), ("super nail", 3, 1, 0), ("super nailgun, 1 s (10)", 3, 10, 7)]


def shots(kind, count, gap, x, y, z):
    one = "vr_physics_fire %d %g %g %g" % (kind, x, y, z)
    return ";".join([one + (";wait%d" % gap if gap else "")] * count)


def listed(tag):
    return "echo CASE %s;vr_physics_list vr_crate;wait2" % tag


def place(num, count=1):
    return "vr_physics_stack %s %d 0 160 0.2;wait100" % (num, count)


cmds = ["developer 1", "vr_debug_shots 1", "vr_debug_box3d 1", "sv_random_seed 3", "vr_fresh_map_seeds 0", "vr_crate_health 1000", "map vrragtriggers", "wait60",
        "god", "notarget"]
for num in (SMALL, LARGE):
    for name, kind, count, gap in KINDS:
        tag = "%d_%d_%d" % (num, kind, count)
        cmds += [place(num), listed("before " + tag), shots(kind, count, gap, 0, 160, HALF[num]), "wait150", listed("after " + tag)]
    cmds.append("vr_physics_stack %d 1 400 400 0.2;wait20" % num)  # out of the way
cmds += [place(SMALL), listed("before edge"), shots(1, 10, 7, 13, 160, 16), "wait150", listed("after edge")]
# A stack: the large crate, the small ones on it.
cmds += ["vr_physics_stack %d 1 0 160 0.2" % LARGE, "vr_physics_stack %d 1 0 160 48.6" % SMALL,
         "vr_physics_stack %d 1 0 160 81" % THIRD, "wait150", listed("before stack"), shots(1, 1, 0, 0, 160, 64), "wait150",
         listed("after stack")]
# Lightning, from the gun itself (vr_physics_fire has none): the trigger held for a second, aimed at the crate's middle.
cmds += ["vr_physics_stack %d 1 %d 400 0.2;wait20" % (n, x) for n, x in ((LARGE, 400), (SMALL, 480), (THIRD, 560))]
cmds += ["impulse 9", "wait5", "impulse 162", "wait40"]
for num, pitch in ((SMALL, 10.6), (LARGE, 7.8)):
    cmds += ["setpos 0 0 24 %g 90 0;wait5" % pitch, place(num), listed("before lightning%d" % num),
             "+attack;wait72;-attack;wait150", listed("after lightning%d" % num),
             "vr_physics_stack %d 1 400 400 0.2;wait20" % num]
script = ";".join(cmds) + ";echo crateshot: run over;wait5;toggleconsole;quit"
out = run_sh(AGENT, ["-ExtraArgs", "-flatscreenmode", "-Filter", r"^CASE |^ +[0-9]+ vr_crate|crateshot|Unknown command|^shot push|^box3d: [0-9]+ pushed|^vr_physics_stack",
                     "-QuitOn", "crateshot: run over", "-Timeout", "240", "-Script", script])

with open(os.path.join(tree(AGENT), "scratch", "crateshot.log"), "w", encoding="utf-8") as f:
    f.write(out)

cases = {}
for part in out.split("CASE ")[1:]:
    tag, _, rest = part.partition("\n")
    cases[tag.strip()] = {int(m.group(1)): ([float(m.group(i)) for i in (2, 3, 4)], [int(m.group(i)) for i in (5, 6, 7)],
                                            m.group(9)) for m in ROW.finditer(rest)}


def moved(tag, num):
    """(units along the shot, sideways, up, degrees turned about the vertical) of a crate over a case; None: not listed."""
    a, b = cases.get("before " + tag, {}).get(num), cases.get("after " + tag, {}).get(num)
    if not a or not b:
        return None
    turn = abs((b[1][1] - a[1][1] + 180) % 360 - 180)
    return b[0][1] - a[0][1], b[0][0] - a[0][0], b[0][2] - a[0][2], turn


print("%-26s %-34s %s" % ("units: along, side, up, turn", "small crate, 40 kg", "large crate, 65 kg"))
for name, kind, count, _ in KINDS:
    print("%-26s %-34s %s" % (name, moved("%d_%d_%d" % (SMALL, kind, count), SMALL),
                              moved("%d_%d_%d" % (LARGE, kind, count), LARGE)))
bolts = {num: moved("lightning%d" % num, num) or (0, 0, 0, 0) for num in (SMALL, LARGE)}
print("%-26s %-34s %s" % ("lightning gun, 1 s", bolts[SMALL], bolts[LARGE]))
print("off its middle (10 nails): ", moved("edge", SMALL))
print("a stack, one nail:         ", [moved("stack", n) for n in (LARGE, SMALL, THIRD)])
if MEASURE:
    sys.exit(0)

rows = {(num, kind, count): moved("%d_%d_%d" % (num, kind, count), num) or (0, 0, 0, 0)
        for num in (SMALL, LARGE) for _, kind, count, _ in KINDS}
along = {k: v[0] for k, v in rows.items()}
T.check(all(along[SMALL, kind, count] >= 0.5 for kind, count in ((1, 1), (3, 1), (10, 6), (10, 14))),
        "a nail, a super nail, a shotgun and a super shotgun each move a small crate along the shot")
T.check(all(along[LARGE, kind, count] >= 0.2 for kind, count in ((1, 1), (3, 1), (10, 6), (10, 14))), "and a large one")
T.check(all(along[LARGE, kind, count] < along[SMALL, kind, count] for _, kind, count, _ in KINDS), "the large one less, by its mass")
T.check(along[SMALL, 10, 1] < along[SMALL, 10, 6] < along[SMALL, 10, 14], "a blast's pellets add up")
T.check(all(abs(along[n, 10, 4] - along[n, 3, 1]) <= 0.2 for n in (SMALL, LARGE)),
        "four pellets transfer the same momentum as one super nail at the same spot")
T.check(bolts[SMALL][0] > bolts[LARGE][0] >= 0.5, "a second of lightning moves both, the large one less")
T.check(all(v[0] < 40 and abs(v[1]) < 2 and abs(v[2]) < 1 for v in [*rows.values(), *bolts.values()]), "none is launched: on the floor, under 40 units")
edge = moved("edge", SMALL) or (0, 0, 0, 0)
T.check(edge[3] >= 4, "hit off its middle it turns (%d degrees)" % edge[3])
stack = [moved("stack", n) for n in (LARGE, SMALL, THIRD)]
T.check(all(s and abs(s[0]) < 1 and abs(s[1]) < 1 and abs(s[2]) < 0.5 for s in stack), "a nail into a stack of three leaves it standing")
still = cases.get("after stack", {})
T.check(all(still.get(n, (0, 0, ""))[2] == "asleep" for n in (LARGE, SMALL, THIRD)), "and at rest")
sys.exit(T.verdict())
