"""Summarize Tracked Feet motion CSVs, one intended action per take."""
import argparse
import csv
import math
from pathlib import Path

EXPECTED = dict(front=19, side=19, thai=19, shin=113, sweep=113, stomp=114,
                nudge=0, step=0, pose=0, no=0)
NAMES = {19: "kick", 113: "sweep", 114: "stomp", 0: "no strike"}
# foot_no_<strike>: a movement that could be taken for that strike and must give nothing.
NOT_A = dict(front="front kick", side="side kick", thai="roundhouse", shin="shin sweep", sweep="crouched sweep", stomp="stomp")


def review(path):
    detail = path.stem.split("_")[1]
    expected = EXPECTED.get(detail)
    with path.open(encoding="utf-8-sig") as src:
        reader = csv.DictReader(line for line in src if not line.startswith("#"))
        if "sl_seq" not in (reader.fieldnames or []):
            raise ValueError("no tracked foot columns")
        samples, events, strikes = {}, [], []
        total = live = 0
        for row in reader:
            if row["phase"] == "pre":
                continue
            total += 1
            if row["events"]:
                events.extend(row["events"].split(";"))
            if row["sl_live"] != "1" or row["sl_aligned"] != "1":
                continue
            live += 1
            seq = row["sl_seq"]
            samples.setdefault(seq, row)
            if int(row["sl_impulse"]) and (not strikes or strikes[-1]["sl_seq"] != seq):
                strikes.append(row)
    print(path.name)
    if not samples:
        print("  No aligned live input. Check VMC, tracking mode and alignment.")
        return
    rows = list(samples.values())
    got = [int(r["sl_impulse"]) for r in strikes]
    want = [expected] if expected else []
    status = "unlabelled" if expected is None else "match" if got == want else "mismatch"
    taken = ", ".join(NAMES.get(i, str(i)) for i in got)
    if detail == "no":
        meant = NOT_A.get(path.stem.split("_")[2])
        print(f"  Recognition {status}, not a {meant or 'strike'}: "
              f"{'wrongly taken for a ' + taken if got else 'nothing registered, as it should'}")
    else:
        print(f"  Recognition {status}, expected {NAMES.get(expected, 'unspecified')}, got {taken or 'no strike'}")
    for r in strikes:
        side = "left" if r["sl_striker"] == "1" else "right"
        print(f"  {r['t']}s {side} power {r['sl_power']}")
    first = rows[0]
    print(f"  Live and aligned {live/total:.0%}, {len(rows)} updates, "
          f"speed threshold {first['sl_speed']} m/s, reach {first['sl_reach']} m, "
          f"sweep ceiling {first['sl_sweep']} m, smoothing {first['sl_smooth']} s, "
          f"stretch {float(first.get('sl_stretch', 0)):.0%}")
    for side in ("l", "r"):
        p = f"sl_{side}_"
        reach = height = speed = down = lag = 0
        ready = 0
        for r in rows:
            def vector(key):
                return tuple(float(r[p+key+"_"+a]) for a in "xyz")
            ankle = vector("ankle")
            v = vector("v")
            scale = max(.05, float(r["sl_clock"]))
            speed = max(speed, math.hypot(*v[:2])/scale)
            down = max(down, -v[2]/scale)
            reach = max(reach, math.hypot(*ankle[:2]))
            height = max(height, ankle[2]-float(r["sl_drop"]))
            lag = max(lag, math.dist(ankle, vector("filtered")))
            ready += r["sl_allowed"] == r[p+"armed"] == "1"
        print(f"  {side.upper()} peaks: horizontal {speed:.2f}, down {down:.2f} m/s, "
              f"reach {reach:.2f}, height {height:.2f}, filter difference {lag:.3f} m, "
              f"{ready} ready updates")
    print("  Game events:", "; ".join(events) or "none recorded")
    if detail == "nudge" and not any(e.startswith("sole:") for e in events):
        print("  No sole contact recorded. Check Foot Contacts and distance to the prop.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("paths", nargs="*", type=Path, default=[Path("quakevr/motions")])
    paths = parser.parse_args().paths
    files = [f for p in paths for f in (sorted(p.glob("foot_*.csv")) if p.is_dir() else [p])]
    if not files:
        parser.error("no foot takes found")
    for path in files:
        try:
            review(path)
        except (OSError, ValueError, IndexError, KeyError, TypeError) as e:
            print(f"{path}: {e}")
            return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
