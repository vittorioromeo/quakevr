"""Run with py -3 Misc/quakevr/carry/grip_join_test.py <worker>.

Measure the drawn wrist relative to its live controller on the first frames of
a second-hand grab. These approaches hold both controllers still during the join.
"""
import math
import os
from pathlib import Path
import sys

from grip_contacts_test import cases
from grip_gap_test import KIT, run


def correction(row, start):
    # carry_trace writes object, main controller/wrist, off controller/wrist.
    distance = math.dist(row[start:start + 3], row[start + 7:start + 10])
    dot = sum(row[k] * row[k + 7] for k in range(start + 3, start + 7))
    angle = math.degrees(2 * math.acos(min(1, abs(dot))))
    return distance, angle


def main(agent):
    folder = "qbase" + (".lane" + os.environ["QVR_LANE"] if os.environ.get("QVR_LANE") else "")
    trace = Path(KIT, "bases", agent, folder, "quakevr", "carry_trace.txt")
    old = trace.stat().st_mtime_ns if trace.exists() else None
    cfg = ["vr_fixed_frames 1", "vr_fixed_frames_rate 90", "vr_debug_carry 2",
           *cases(1, 1427, {2, 5, 6}), "vr_debug_carry 0", "wait"]
    log = run(agent, "gripjoin", cfg, "vrdestruct", "vr_rigid_place|rror|Unknown command|exit=")
    if "exit=0" not in log or "Unknown command" in log or not trace.exists() or trace.stat().st_mtime_ns == old:
        raise SystemExit("Missing or stale carry trace\n" + log[-900:])
    rows = [list(map(float, s.split())) for s in trace.read_text().splitlines()]
    joins = 0
    for i, row in enumerate(rows):
        if i == 0 or row[1] != 2 or rows[i - 1][1] == 2:
            continue
        joins += 1
        segment = rows[i:i + 15]
        if len(segment) != 15 or any(r[1:3] != row[1:3] for r in segment):
            raise SystemExit("Lost two-hand grip during transition")
        for start in (10, 24):
            distance, angle = zip(*(correction(r, start) for r in segment))
            previous = correction(rows[i-1], start)
            print(f"join {joins} hand {int(start == 10)}: {distance[0]:.2f} -> {distance[-1]:.2f} units, "
                  f"{angle[0]:.1f} -> {angle[-1]:.1f} degrees")
            # No instant correction or one-frame jump delayed until after pickup.
            for values, before, tolerance in ((distance, previous[0], .05), (angle, previous[1], .25)):
                if not all(map(math.isfinite, values)) or abs(values[0] - before) > tolerance:
                    raise SystemExit("Wrist jumped on entry")
                if max(abs(a - b) for a, b in zip(values, values[1:])) > max(values) * .35 + tolerance:
                    raise SystemExit("Wrist jumped during join")
    if joins != 3:
        raise SystemExit(f"Expected 3 rock and brick joins, got {joins}")


if __name__ == "__main__":
    main(sys.argv[1])
