"""flatreloadpath_check.py <log> <gun> -- flatfix4 (his words 2026-11-28 item 8): reads one real procedural reload's free-hand
path (vr_flat_prl_path: "fprl_path: <time> <trip|end|after> <key> <share> at x y z drawn x y z grip d held h seated n look l s",
off the eyes in the body's facing: forward, right, up) and checks the drawn hand from the reload's end (its first "end" line:
the last round in) to where it settles (the last line): it goes straight there, never back down by the body's side first.
- away: how far it ever moves off its destination again past the nearest it had come (straight: ~0);
- drop: how far it ever goes below both where it set off and where it settles (the body's side: 15-20 units down).
A gun whose free hand settles off the gun (no look, no grip: one-handed) is noted, not checked.
Prints "ok <message>" / "fail <message>" lines (flatreloadpath_test.sh counts them)."""
import math
import re
import sys

AWAY_MOST = 2.0  # units
DROP_MOST = 5.0  # units: the gun's own keys tilt it (the super shotgun's return: 3.6); the body's side was 15-18 down
SIDE_LEAST = 12.0  # units: a gun the stance's look draws the hand on: the nearest the drawn hand comes to its own pose (the
# body's side, where it hangs: its "at" once the trip is over); the detour came within 3-6

LINE = re.compile(r"fprl_path: [\d.]+ (trip|end|after) (\S+) [-\d.]+ at ([-\d.]+) ([-\d.]+) ([-\d.]+) drawn ([-\d.]+) ([-\d.]+) ([-\d.]+) "
                  r"grip ([-\d.]+) held (\d) seated \d+ look (\d) ([-\d.]+)")


def main():
    log, gun = sys.argv[1:3]
    rows = []
    for ln in open(log, encoding="utf-8", errors="replace"):
        m = LINE.search(ln)
        if m:
            rows.append((m.group(1), m.group(2), tuple(float(m.group(i)) for i in (6, 7, 8)), int(m.group(10)), float(m.group(12)),
                         tuple(float(m.group(i)) for i in (3, 4, 5))))
    done = any("fprl_path: done" in ln for ln in open(log, encoding="utf-8", errors="replace"))
    print(f"{'ok' if done else 'fail'} {gun}: the path trace ended ({len(rows)} frames)")
    start = next((i for i, r in enumerate(rows) if r[0] == "end"), -1)
    if start < 0:
        print(f"fail {gun}: no reload's end in the trace")
        return
    path = [r[2] for r in rows[start:]]
    last = rows[-1]
    if last[3] == 0 and last[4] <= 0.0:
        print(f"ok {gun}: one-handed (the free hand settles off the gun): not checked")
        return
    dest = path[-1]
    dist = [math.dist(p, dest) for p in path]
    away, nearest = 0.0, dist[0]
    for d in dist:
        nearest = min(nearest, d)
        away = max(away, d - nearest)
    low = min(p[2] for p in path)
    drop = min(path[0][2], dest[2]) - low
    how = "held" if last[3] else f"look {last[4]:.2f}"
    print(f"{'ok' if away <= AWAY_MOST else 'fail'} {gun}: straight to the grip ({how}): off its way back at most {away:.2f} "
          f"(<= {AWAY_MOST}) over {len(path)} frames, from {path[0][0]:.1f} {path[0][1]:.1f} {path[0][2]:.1f} to "
          f"{dest[0]:.1f} {dest[1]:.1f} {dest[2]:.1f}")
    print(f"{'ok' if drop <= DROP_MOST else 'fail'} {gun}: never down towards the body's side: lowest {low:.2f}, {drop:.2f} "
          f"below both ends (<= {DROP_MOST})")
    if not last[3]:
        side = last[5]
        near = min(math.dist(p, side) for p in path)
        print(f"{'ok' if near >= SIDE_LEAST else 'fail'} {gun}: never near the body's side ({side[0]:.1f} {side[1]:.1f} "
              f"{side[2]:.1f}): {near:.2f} at the nearest (>= {SIDE_LEAST})")


main()
