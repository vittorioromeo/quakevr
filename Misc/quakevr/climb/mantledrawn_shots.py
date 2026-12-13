"""mantledrawn_shots.py <before log> <after log>: mantledrawn_test.sh's fire case. Each log holds vr_debug_shots' lines
("shot: from x y z dir x y z: ...") of hang_fire.txt's three shots on vrmantle's 48 block (top z 48, lip y 2, the way
out -y): one before the hold, one hanging with the controller level, one with the wrist turned down; "before" with the
hands as they were (vr_climb_debug_drawn 4), "after" as they are. Prints "ok <text>" or "bad <text>" per check:
the shots fired; a resting shot starts outside the block (over its top or out past its lip); its direction is the
controller's (the same as before, where the hand is not moved); its start within NEAR units of before's (the drawn
muzzle moved with the hand, no further); the level shot's line stays over the top across the block."""
import re
import sys

TOP, LIP_Y, DEPTH, NEAR = 48.0, 2.0, 64.0, 12.0
PAT = re.compile(r"shot: from (\S+) (\S+) (\S+) dir (\S+) (\S+) (\S+):(.*)")


def shots(path):
    out = []
    for l in open(path, errors="replace"):
        m = PAT.search(l)
        if m:
            v = [float(x) for x in m.groups()[:6]]
            out.append((v[:3], v[3:], m.group(7).strip()))
    return out


def say(ok, text):
    print(("ok " if ok else "bad ") + text)


def outside(p):
    return p[2] >= TOP or p[1] <= LIP_Y


def place(p):
    return "(%.1f %.1f %.1f): %.1f over the top, %.1f in from the lip" % (p[0], p[1], p[2], p[2] - TOP, p[1] - LIP_Y)


def main():
    b, a = shots(sys.argv[1]), shots(sys.argv[2])
    say(len(a) == 3 and len(b) == 3, "three shots fired, the hands as they are (%d) and as before (%d)" % (len(a), len(b)))
    if len(a) != 3 or len(b) != 3:
        return
    for i, name in ((1, "hanging, the controller level"), (2, "hanging, the wrist turned down")):
        (pa, da, ha), (pb, db, _) = a[i], b[i]
        say(outside(pa), "%s: the shot starts outside the block %s (before %s)" % (name, place(pa), place(pb)))
        turn = max(abs(x - y) for x, y in zip(da, db))
        say(turn <= 0.002, "%s: its direction the controller's (%.3f %.3f %.3f; %.4f off before's)" % (name, da[0], da[1], da[2], turn))
        moved = sum((x - y) ** 2 for x, y in zip(pa, pb)) ** 0.5
        say(moved <= NEAR, "%s: it starts %.1f units from where it did before (the drawn muzzle, moved with the hand; at most %g): %s" % (name, moved, NEAR, ha))
    (pa, da, _) = a[1]
    flat = (da[0] ** 2 + da[1] ** 2) ** 0.5
    end = pa[2] + da[2] / max(flat, 1e-6) * DEPTH
    say(flat > 0.5 and end >= TOP, "the level shot's line stays over the top across the block (%.1f over it %g units on)" % (end - TOP, DEPTH))
    turn = max(abs(x - y) for x, y in zip(a[0][1], b[0][1]))
    move = sum((x - y) ** 2 for x, y in zip(a[0][0], b[0][0])) ** 0.5
    say(turn <= 0.002 and move <= 0.1, "the shot before the hold is the same shot as before (%.2f units, %.4f off)" % (move, turn))


if __name__ == "__main__":
    main()
