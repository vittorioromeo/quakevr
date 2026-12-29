"""flatbeambob_check.py <run.log> -- flatbeambob_test.sh's verdict: the bobtraces with vr_flat_flashlight_bob 1 (before),
0.5 and the default (0.02): the old bob is there, half of it at 0.5, the default's at most 5% of it."""
import re
import sys

LINE = re.compile(r"flashlight bobtrace: bob ([\d.]+) frames (\d+) lens [\d.]+ [\d.]+ [\d.]+ max ([\d.]+) beam ([\d.]+) ([\d.]+)")


BOLT = re.compile(r"flatbolt: hand ([01]) count (\d+) offset ([\d.]+) gap ([\d.]+) aim ([\d.]+)")


def main():
    runs = {}
    bolts = [[], []]
    with open(sys.argv[1], encoding="utf-8", errors="replace") as f:
        for line in f:
            shot = BOLT.search(line)
            if shot:
                bolts[int(shot[1])].append(tuple(map(float, shot.groups()[1:])))
            m = LINE.search(line)
            if m:
                runs[float(m.group(1))] = (int(m.group(2)), float(m.group(3)), max(float(m.group(4)), float(m.group(5))))
    passed = failed = 0

    def check(ok, what):
        nonlocal passed, failed
        print(("PASS " if ok else "FAIL ") + what)
        if ok:
            passed += 1
        else:
            failed += 1

    have = all(k in runs for k in (1.0, 0.5, 0.02))
    check(have, "three bobtraces (1, 0.5, 0.02): %s" % sorted(runs))
    if have:
        old, half, new = runs[1.0], runs[0.5], runs[0.02]
        check(old[0] == 144 and new[0] == 144, "144 frames each")
        check(old[1] >= 0.5, "the old bob: the lens moved %.3f units against the view (at least 0.5)" % old[1])
        check(new[1] <= 0.05 * old[1] + 0.01, "the default's lens: %.3f, %.1f%% of the old (at most 5%%)" % (new[1], 100 * new[1] / max(old[1], 1e-6)))
        check(new[2] <= 0.05 * old[2] + 0.001, "the default's beam turn: %.4f against the old %.4f (at most 5%%)" % (new[2], old[2]))
        check(abs(half[1] - 0.5 * old[1]) <= 0.15 * old[1], "0.5 keeps about half: %.3f of %.3f" % (half[1], old[1]))
    for hand, samples in enumerate(bolts):
        label = f"Thunderbolt in hand {hand}"
        check(len(samples) >= 90, f"{label} visible for {len(samples)} frames")
        if samples:
            count, offset, gap, aim = map(max, zip(*samples))
            check(count > 2 and offset > 2, f"{label} visibly moves off the steady shot by {offset:.3f} units")
            check(gap < 0.01, f"{label} muzzle gap at most {gap:.4f} units")
            check(aim < 0.02, f"{label} misses its steady endpoint by at most {aim:.4f} units")
    print("flatbeambob: %d passed, %d failed" % (passed, failed))
    return int(failed != 0)


sys.exit(main())
