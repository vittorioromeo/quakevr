"""Measure the transition from physics to authored animation on the knight rig.

Run directly on an isolated base or via active_regression.py. The release
sample is the last physics pose. The target is the authored frame in the
same world coordinates. Speeds are in units/s, angles in degrees.
"""
import argparse
from collections import defaultdict
from itertools import pairwise
from math import acos, degrees, dist, isfinite, sqrt
from pathlib import Path
import re
from statistics import mean


def diff(a, b):
    return tuple(x - y for x, y in zip(a, b))


def dot(a, b):
    return sum(x * y for x, y in zip(a, b))


def angle(a, b):
    return degrees(2 * acos(min(1., abs(dot(a, b)) / sqrt(dot(a, a) * dot(b, b)))))


def bone_steps(section):
    frames = defaultdict(dict)
    for line in section.splitlines():
        if line.startswith("risebone: "):
            _, num, t, phase, bone, *data = line.split()
            values = tuple(map(float, data))
            if len(values) != 10 or not all(isfinite(x) for x in values):
                raise ValueError(line)
            frames[(phase, float(t))][bone] = values
    return frames


def tip_to_leg(frame):
    """Minimum distance to the knee, shin or thigh axis, before mesh thickness."""
    tip = frame["weapon"][3:6]
    result = float("inf")
    for bone in ("thigh_l", "thigh_r", "shin_l", "shin_r"):
        start = frame[bone][:3]
        segment = diff(frame[bone][3:6], start)
        along = min(1., max(0., dot(diff(tip, start), segment) / dot(segment, segment)))
        result = min(result, dist(tip, [a + along*b for a, b in zip(start, segment)]))
    return result


def metrics(section):
    frames = bone_steps(section)
    target, = (m for (phase, _), m in frames.items() if phase == "target")
    (handoff, release), = ((t, m) for (phase, t), m in frames.items() if phase == "release")
    gap, avg = re.search(r'animated frame \d+: ([\d.]+) units at most, ([\d.]+) mean', section).groups()
    feet = ("foot_l", "foot_r")
    hands = ("hand_l", "hand_r")
    data = [(t, m) for (phase, t), m in frames.items() if phase != "target"]
    if len(data) < 12 or sum(p == "blend" for p, _ in frames) < 5:
        raise AssertionError("incomplete get-up trace")

    # During the last 120 ms of support and first 100 ms before gameplay starts
    # a stride, measure sliding of low toes and time with ankles reversed.
    floor = min(target[b][5] for b in feet)
    axis = diff(target["thigh_l"][:2], target["thigh_r"][:2])
    slip = {b: 0. for b in feet}
    crossed = tip = 0.
    clearance = float("inf")
    rotations = []
    for (t1, a), (t2, b) in pairwise(data):
        dt = t2 - t1
        if dt <= 0:
            continue
        if handoff - .12 <= t1 and t2 <= handoff + .1:
            if dot(diff(b["foot_l"][:2], b["foot_r"][:2]), axis) < 0:
                crossed += dt
            for f in feet:
                if max(a[f][5], b[f][5]) < floor + 3:
                    slip[f] += dist(a[f][3:5], b[f][3:5])
        if t1 > handoff:
            # Remove whole-body translation when measuring the blade.
            p = diff(a["weapon"][3:6], a["pelvis"][:3])
            q = diff(b["weapon"][3:6], b["pelvis"][:3])
            tip = max(tip, dist(p, q) / dt)
            clearance = min(clearance, tip_to_leg(b))
        rotations.append([angle(a[j][6:], b[j][6:]) / dt for j in (*hands, *feet, "head")])

    # RMS frame-to-frame change in angular speed. Compare at the same tick rate.
    jitter = sqrt(mean((v - u)**2 for a, b in pairwise(rotations) for u, v in zip(a, b)))
    return dict(gap=float(gap), avg=float(avg), wrist=max(angle(target[b][6:], release[b][6:]) for b in hands),
                hand=max(dist(target[b][3:6], release[b][3:6]) for b in hands),
                head=dist(target["head"][3:6], release["head"][3:6]), slip=max(slip.values()),
                crossed=crossed, tip=tip, jitter=jitter, clearance=clearance)


def report(log):
    return [metrics(section) for section in re.split(r"^getup: \d+ rises through frames", log, flags=re.M)[1:]]


def summary(rows):
    for kind in (mean, max):
        def aggregate(key):
            return (min if key == "clearance" and kind is max else kind)(r[key] for r in rows)
        print(kind.__name__ if kind is mean else "worst", ' '.join(f'{k}={aggregate(k):.2f}' for k in rows[0]))


def check(args, seeds, run):
    rows = []
    for seed in seeds:
        scene = (f"sv_random_seed {seed};map vrfiringrange;wait30;god;notarget;developer 1;vr_knockdown_debug 4;"
                 "vr_knockdown_surprise 0;vr_knockdown_chance 100")
        for facing in (1, 2, 4, 5):
            scene += (f";setpos 316 -556 56 0 180 0;vr_test_spawn_facing {facing};vr_physics_spawn monster_knight 70;"
                      "wait40;vr_knockdown_test 22;wait700;vr_knockdown_test 20;wait5")
        log = run(args, f"rise-knight-{seed}", scene)
        cases = report(log)
        if len(cases) != 4 or log.count("rises through frames 39 to 41") != 4:
            raise AssertionError(f"seed {seed}: expected four complete knight recoveries")
        rows.extend(cases)
    summary(rows)
    # Catch the old one-tick sword reversal, crossed legs, and large corrections.
    for index, row in enumerate(rows):
        if (row["tip"] > 1500 or row["clearance"] < 4 or row["crossed"] > .05 or row["gap"] > 30
                or row["slip"] > 12 or row["wrist"] > 135 or row["hand"] > 29 or row["jitter"] > 400):
            raise AssertionError(f"knight rise {index + 1}: {row}")
    print(f"PASS {len(rows)} knight transitions")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", required=True, type=Path)
    parser.add_argument("--exe", required=True, type=Path)
    parser.add_argument("--out", default=Path("scratch/active-regression"), type=Path)
    parser.add_argument("--seeds", nargs="+", type=int, default=[1, 2, 3])
    args = parser.parse_args()
    args.out.mkdir(exist_ok=True, parents=True)
    import sys
    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
    from fixed_scene import run
    check(args, args.seeds, run)
