"""flatflame_check.py <run.log> -- flatflame_test.sh's verdict: a held torch's flame, unfollowed and followed."""
import re
import sys

LINE = re.compile(r"walltorch flametrace: follow ([\d.]+) frames (\d+) held (\d+) gap ([\d.]+) drawn ([\d.]+)")


def main():
    runs = {}
    grip = False
    with open(sys.argv[1], encoding="utf-8", errors="replace") as f:
        for line in f:
            grip = grip or "walltorch grip result: detached=1 held=1" in line
            m = LINE.search(line)
            if m:
                runs[float(m.group(1))] = (int(m.group(2)), int(m.group(3)), float(m.group(4)), float(m.group(5)))
    passed = failed = 0

    def check(ok, what):
        nonlocal passed, failed
        print(("PASS " if ok else "FAIL ") + what)
        if ok:
            passed += 1
        else:
            failed += 1

    check(grip, "the wall torch taken in the main hand")
    have = 0.0 in runs and 1.0 in runs
    check(have, "two flametraces (follow 0 and 1): %s" % sorted(runs))
    if have:
        old, new = runs[0.0], runs[1.0]
        check(old[1] >= 140 and new[1] >= 140, "held on (nearly) every frame: %d and %d of 144" % (old[1], new[1]))
        check(new[3] >= 1.0, "the drawn torch moved off the game's place: at most %.2f units (at least 1)" % new[3])
        check(old[2] >= 1.0, "unfollowed (as before), the flame lagged off the drawn head: %.2f units" % old[2])
        check(new[2] <= 1.0, "followed, the flame stays on the drawn head: %.3f units at most (within 1)" % new[2])
    print("flatflame: %d passed, %d failed" % (passed, failed))


main()
