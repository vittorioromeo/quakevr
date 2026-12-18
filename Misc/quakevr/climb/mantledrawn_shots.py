"""mantledrawn_shots.py <log>: mantledrawn_test.sh's fire case. The log holds vr_debug_shots' lines
("shot: from x y z dir x y z: ...") of hang_fire.txt's three shots on vrmantle's 48 block (top z 48, lip y 2, the way
out -y): one before the hold, one hanging with the controller level, one with the wrist turned down. Prints "ok <text>"
or "bad <text>" per check: the shots fired; a resting shot starts outside the block (over its top or out past its
lip); the level shot's line stays over the top across the block."""
import re
import sys

TOP, LIP_Y, DEPTH = 48.0, 2.0, 64.0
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
    a = shots(sys.argv[1])
    say(len(a) == 3, "three shots fired (%d)" % len(a))
    if len(a) != 3:
        return
    for i, name in ((1, "hanging, the controller level"), (2, "hanging, the wrist turned down")):
        pa, _, ha = a[i]
        say(outside(pa), "%s: the shot starts outside the block %s: %s" % (name, place(pa), ha))
    (pa, da, _) = a[1]
    flat = (da[0] ** 2 + da[1] ** 2) ** 0.5
    end = pa[2] + da[2] / max(flat, 1e-6) * DEPTH
    say(flat > 0.5 and end >= TOP, "the level shot's line stays over the top across the block (%.1f over it %g units on)" % (end - TOP, DEPTH))


if __name__ == "__main__":
    main()
