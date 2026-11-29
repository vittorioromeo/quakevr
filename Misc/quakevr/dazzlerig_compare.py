#!/usr/bin/env python3
"""dazzlerig_compare.py <old log> <new log> [--most U] [--most-turn D]: the dazzle sweep's drawn shield pose per kind and
weapon (its "dzr" lines: the shielding elbow E, wrist W, hand H and hand turn Hq, the gun G and its line Gf, two weapons'
shielding weapon L, Lf, Lu; body space) of one sweep run (vr_rigstudio_test_dazzlesweep; until dazzlerig2 the Dazzle Studio's
sweep, its old path dazzle.txt) against another: before and after a change to the Rig Studio's Dazzle Shield keys or the shield's code. Prints the worst per kind and the verdict "dazzlerig compare: N passed, M failed" (a weapon
passes when every place is within --most units and every direction/turn within --most-turn degrees). ROUND26 "dazzlerig", "dazzlerig2"."""
import math
import re
import sys

LABEL = re.compile(r"dazzle4: (.+)$")
DZR = re.compile(r"dzr (\w+) (.+)$")


def read(path):
    out, label, restless = {}, None, False
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            line = line.rstrip()
            if "not quite still" in line:
                restless = True  # (the next weapon measured while its pose still moves: where in its motion varies)
                continue
            m = LABEL.search(line)
            if m and not m.group(1).startswith("(") and "could not" not in m.group(1) and "weapons to sweep" not in m.group(1):
                label = m.group(1)
                out[label] = {"restless": [1.0]} if restless else {}
                restless = False
                continue
            m = DZR.search(line)
            if m and label:
                out[label][m.group(1)] = [float(x) for x in m.group(2).split()]
    return out


def unit(a):
    la = math.sqrt(sum(x * x for x in a))
    return [x / la for x in a] if la > 1e-9 else a


def deg_vec(a, b):
    # (the chord's angle: an acos of a dot near 1 turns the prints' 5 decimals into half a degree)
    c = min(2.0, math.dist(unit(a), unit(b)))
    return math.degrees(2.0 * math.asin(c / 2.0))


def deg_quat(a, b):
    a, b = unit(a), unit(b)
    c = min(math.dist(a, b), math.dist(a, [-x for x in b]))
    return math.degrees(4.0 * math.asin(min(1.0, c / 2.0)))


def main():
    args = sys.argv[1:]
    most, most_turn = 0.05, 0.5
    if "--most" in args:
        i = args.index("--most")
        most = float(args[i + 1])
        del args[i:i + 2]
    if "--most-turn" in args:
        i = args.index("--most-turn")
        most_turn = float(args[i + 1])
        del args[i:i + 2]
    old, new = read(args[0]), read(args[1])
    passed = failed = 0
    worst = {}
    for label, a in old.items():
        b = new.get(label)
        km = re.match(r"(.+? (?:single|dual)) ", label)
        kind = km.group(1) if km else label
        w = worst.setdefault(kind, [0.0, 0.0, 0, ""])
        if "restless" in a or (b is not None and "restless" in b):
            print("dazzlerig compare: skipped %s: measured while still moving (restless) in a run" % label)
            continue
        if b is None or set(a) != set(b):
            failed += 1
            print("dazzlerig compare: FAIL %s: not measured alike (%s / %s)" % (label, sorted(a), sorted(b or {})))
            continue
        place = max((math.dist(a[k], b[k]) for k in ("E", "W", "H", "G", "L") if k in a), default=0.0)
        turn = max([deg_vec(a[k], b[k]) for k in ("Gf", "Lf", "Lu") if k in a] + ([deg_quat(a["Hq"], b["Hq"])] if "Hq" in a else []))
        w[2] += 1
        if place > w[0]:
            w[0], w[3] = place, label
        w[1] = max(w[1], turn)
        ok = place <= most and turn <= most_turn
        passed += ok
        failed += not ok
        if not ok:
            print("dazzlerig compare: FAIL %s: %.4f units, %.3f deg apart" % (label, place, turn))
    for label in new:
        if label not in old:
            failed += 1
            print("dazzlerig compare: FAIL %s: only in the new run" % label)
    for kind, (p, t, n, lab) in sorted(worst.items()):
        print("dazzlerig compare worst %s: %.4f units (%s), %.3f deg; %d weapons" % (kind, p, lab, t, n))
    print("dazzlerig compare: %d passed, %d failed" % (passed, failed))
    return 0 if failed == 0 and passed > 0 else 1


if __name__ == "__main__":
    sys.exit(main())
