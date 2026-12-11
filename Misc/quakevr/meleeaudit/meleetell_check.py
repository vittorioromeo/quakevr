"""meleetell_check.py <on.log> <off.log>: grades a knight's swings with the readable swing on and off (ROUND28
"meleetell"; the logs: vr_meleeaudit_log 1 in scene meleeaudit_knight, see meleetell_test.sh).

Off must be the old swing (the audit's numbers, MELEE_AUDIT_1211.md: the blow 384 ms after the act starts, the tip
peaking at 36-89 m/s, one guard for every direction). On: the blow later than 550 ms, the tip's median peak within the
sword's cap (28 m/s, 25% slack: the cap is estimated from the keys), the chamber in the hold different per direction,
a guard lower than the old candle, and the feet planted (the origin still) from the hold to the end of the strike.
Prints one line per check and `meleetell_check: N passed, M failed`.
"""
import math
import os
import statistics
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import swings as sw  # noqa: E402

passed = failed = 0


def check(ok, what):
    global passed, failed
    if ok:
        passed += 1
    else:
        failed += 1
    print("meleetell_check: %s %s" % ("ok    " if ok else "FAILED", what))


def load(path):
    # (run.sh wraps long console lines: a line not starting with a marker continues the one before)
    lines = []
    for line in open(path, encoding="utf-8", errors="replace"):
        line = line.rstrip("\r\n")
        if line.startswith(("MA|", "MASHOT|", "exit=", "TIMEOUT", "ENGINE")) or not lines:
            lines.append(line)
        else:
            lines[-1] += line
    joined = path + ".joined"
    with open(joined, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    rows, _ = sw.parse(joined)
    out = []
    for rs in rows.values():
        for s in sw.swings(rs):
            if s["act"] == 2:
                s["rows"] = rs
                out.append(s)
    return out


def at(rs, t):
    return sw.nearest(rs, t)


def med(xs):
    xs = [x for x in xs if x is not None]
    return statistics.median(xs) if xs else None


def main():
    on, off = load(sys.argv[1]), load(sys.argv[2])
    check(len(on) >= 5 and len(off) >= 5, "swings logged: on %d, off %d (5 each at least)" % (len(on), len(off)))
    if not on or not off:
        print("meleetell_check: %d passed, %d failed" % (passed, failed + 1))
        return
    bOff, bOn = med([s["hit"] for s in off]), med([s["hit"] for s in on])
    pOff, pOn = med([s["peak"] for s in off]), med([s["peak"] for s in on])
    check(bOff is not None and abs(bOff - 0.384) < 0.03, "off: the blow %.0f ms after the act (old 384)" % (1000 * (bOff or 0)))
    check(pOff is not None and pOff > 36, "off: the tip peaks at %.1f m/s (old 59 median)" % (pOff or 0))
    check(bOn is not None and bOn > 0.55, "on: the blow %.0f ms after the act (> 550)" % (1000 * (bOn or 0)))
    check(pOn is not None and pOn < 28 * 1.25, "on: the tip peaks at %.1f m/s (median; cap 28, +25%%)" % (pOn or 0))
    # the guard at the act's start, and the chamber in the hold, by direction (the humanoid's own frame)
    gOff = {}
    for s in off:  # (each direction's mean guard, from swings begun at rest: a chained one starts mid-recovery)
        if s["moved"] < 3:
            gOff.setdefault(s["kind"], []).append(s["pre"][0.0]["tip"])
    most = 6.0
    if len(gOff) < 2:  # (too few begun at rest: every swing, a looser bound)
        gOff, most = {}, 9.0
        for s in off:
            gOff.setdefault(s["kind"], []).append(s["pre"][0.0]["tip"])
    gOff = [[sum(v[i] for v in vs) / len(vs) for i in range(3)] for vs in gOff.values()]
    gOn = [s["pre"][0.0]["elev"] for s in on]
    spreadOff = max(sw.dist(a, b) for a in gOff for b in gOff)
    check(spreadOff < most, "off: one guard for every direction (the directions' means %.1f u apart at most)" % spreadOff)
    check(med(gOn) < 50, "on: a lower guard, the blade %.0f deg up (old candle: 70)" % med(gOn))
    byDir = {}
    for s in on:
        x = at(s["rows"], s["t0"] + 0.5)  # (in the sword's hold: wind-up 0.42 s, hold 0.14)
        byDir.setdefault(s["kind"], []).append(sw.local(x, x["tip"]))
    means = {k: [sum(v[i] for v in vs) / len(vs) for i in range(3)] for k, vs in byDir.items()}
    pairs = [(a, b) for a in means for b in means if a < b]
    least = min((sw.dist(means[a], means[b]) for a, b in pairs), default=0.0)
    check(len(means) >= 3 and least > 10,
          "on: the chamber shows the direction: %d directions, the closest two %.1f u apart (> 10)" % (len(means), least))
    still = []
    for s in on:
        a, b = at(s["rows"], s["t0"] + 0.45), at(s["rows"], s["t0"] + 0.8)
        still.append(math.hypot(a["org"][0] - b["org"][0], a["org"][1] - b["org"][1]))
    check(max(still) < 1.0, "on: planted from the hold to the strike's end (moved %.2f u at most)" % max(still))
    print("meleetell_check: on blow %.0f ms, peak %.1f m/s; off blow %.0f ms, peak %.1f m/s" %
          (1000 * bOn, pOn, 1000 * bOff, pOff))
    print("meleetell_check: %d passed, %d failed" % (passed, failed))


if __name__ == "__main__":
    main()
