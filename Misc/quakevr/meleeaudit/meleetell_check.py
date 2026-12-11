"""meleetell_check.py <base.log> <scaled.log>: grades a knight's swings (ROUND28 "meleetell", "meleeonly"; the logs:
vr_meleeaudit_log 1 in scene meleeaudit_knight, see meleetell_test.sh).

base (the phase multipliers at 1): the blow later than 550 ms after the act starts, the tip's median peak within the
sword's cap (28 m/s, 25% slack: the cap is estimated from the keys), the chamber in the hold different per direction, a
guard lower than the old candle, and the feet planted (the origin still) from the hold to the end of the strike.
scaled (Phase x Wind-Up 0.5, Strike 2): per direction the blow lands where the multipliers put it. The base blow is
W + H + S (the sword's wind-up W 0.42 s, hold H 0.14 s, S the strike to the blow, per direction): scaled it is
0.5 W + H + 2 S = 2 base - 1.5 W - H, within 45 ms (the logged blow is up to a 72 Hz frame late in each run,
and 2 base doubles the base run's).
Prints one line per check and `meleetell_check: N passed, M failed`.
"""
import math
import os
import statistics
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import swings as sw  # noqa: E402

passed = failed = 0
WINDUP, HOLD = 0.42, 0.14  # (vr_agrunt_tell_windup_sword, _hold_sword; Normal's skill 1)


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
    on, sc = load(sys.argv[1]), load(sys.argv[2])
    check(len(on) >= 5 and len(sc) >= 5, "swings logged: base %d, scaled %d (5 each at least)" % (len(on), len(sc)))
    if not on or not sc:
        print("meleetell_check: %d passed, %d failed" % (passed, failed + 1))
        return
    bOn, pOn = med([s["hit"] for s in on]), med([s["peak"] for s in on])
    check(bOn is not None and bOn > 0.55, "base: the blow %.0f ms after the act (> 550)" % (1000 * (bOn or 0)))
    check(pOn is not None and pOn < 28 * 1.25, "base: the tip peaks at %.1f m/s (median; cap 28, +25%%)" % (pOn or 0))
    gOn = [s["pre"][0.0]["elev"] for s in on]
    check(med(gOn) < 50, "base: a lower guard, the blade %.0f deg up (old candle: 70)" % med(gOn))
    byDir = {}
    for s in on:
        x = at(s["rows"], s["t0"] + 0.5)  # (in the sword's hold: wind-up 0.42 s, hold 0.14)
        byDir.setdefault(s["kind"], []).append(sw.local(x, x["tip"]))
    means = {k: [sum(v[i] for v in vs) / len(vs) for i in range(3)] for k, vs in byDir.items()}
    pairs = [(a, b) for a in means for b in means if a < b]
    least = min((sw.dist(means[a], means[b]) for a, b in pairs), default=0.0)
    check(len(means) >= 3 and least > 10,
          "base: the chamber shows the direction: %d directions, the closest two %.1f u apart (> 10)" % (len(means), least))
    still = []
    for s in on:
        a, b = at(s["rows"], s["t0"] + 0.45), at(s["rows"], s["t0"] + 0.8)
        still.append(math.hypot(a["org"][0] - b["org"][0], a["org"][1] - b["org"][1]))
    check(max(still) < 1.0, "base: planted from the hold to the strike's end (moved %.2f u at most)" % max(still))
    # the scaled run: per direction, the blow where the multipliers put it
    kinds = sorted(set(s["kind"] for s in on) & set(s["kind"] for s in sc))
    worst, seen = 0.0, 0
    for k in kinds:
        b = med([s["hit"] for s in on if s["kind"] == k])
        g = med([s["hit"] for s in sc if s["kind"] == k])
        if b is None or g is None:
            continue
        want = 2 * b - 1.5 * WINDUP - HOLD
        worst = max(worst, abs(g - want))
        seen += 1
        print("meleetell_check: %s: blow base %.0f ms, scaled %.0f ms (want %.0f)" %
              (sw.DIRS.get(k, k), 1000 * b, 1000 * g, 1000 * want))
    check(seen >= 2 and worst < 0.045,
          "scaled (wind-up x0.5, strike x2): the blow where they put it, %d directions, %.0f ms off at most (< 45: the blow is seen up to a frame late, doubled in 2 base)" %
          (seen, 1000 * worst))
    print("meleetell_check: base blow %.0f ms, peak %.1f m/s" % (1000 * bOn, pOn))
    print("meleetell_check: %d passed, %d failed" % (passed, failed))


if __name__ == "__main__":
    main()
