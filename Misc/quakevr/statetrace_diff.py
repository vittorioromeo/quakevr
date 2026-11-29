#!/usr/bin/env python3
"""statetrace_diff.py <a.txt> <b.txt> [--all] -- two vr_bench_statetrace files compared tick by tick (qcleak, ROUND26).

Prints the first tick whose state differs (its host frame, server time, tick length, realtime on each side), the fields
whose hashes differ there and the edicts that differ, and whether the clocks on the tick lines (server time, tick
length) were already apart before it. --all: every differing tick's line (not just the first). Ends with
"statetrace_diff: same" (N ticks) or "statetrace_diff: differ at tick N".
"""
import sys


def ticks(path):
    names, out, cur = [], [], None
    with open(path) as f:
        for line in f:
            kind, _, rest = line.rstrip("\n").partition(" ")
            if kind == "n":
                names = rest.split()
            elif kind == "t":
                frame, svtime, dt, real, edicts, h = rest.split()
                cur = {"frame": int(frame), "sv": float.fromhex(svtime), "dt": float.fromhex(dt),
                       "real": float.fromhex(real), "edicts": int(edicts), "hash": h}
                out.append(cur)
            elif kind == "f" and cur is not None:
                cur["fields"] = rest.split()
            elif kind == "e" and cur is not None:
                cur["ents"] = rest.split()
    return names, out


def main():
    a_names, a = ticks(sys.argv[1])
    _, b = ticks(sys.argv[2])
    show_all = "--all" in sys.argv
    first = None
    clocks = None
    for i, (x, y) in enumerate(zip(a, b)):
        if clocks is None and (x["sv"] != y["sv"] or x["dt"] != y["dt"]):
            clocks = i
        same = x["hash"] == y["hash"] and x["edicts"] == y["edicts"]
        if same:
            continue
        if first is None:
            first = i
        if not show_all and i > first:
            break
        print(f"tick {i}: frame {x['frame']}/{y['frame']} sv {x['sv']!r}/{y['sv']!r} dt {x['dt']!r}/{y['dt']!r} "
              f"real {x['real']!r}/{y['real']!r} edicts {x['edicts']}/{y['edicts']}")
        if i == first:
            fx, fy = x.get("fields", []), y.get("fields", [])
            diff = [a_names[k] if k < len(a_names) else str(k) for k in range(min(len(fx), len(fy))) if fx[k] != fy[k]]
            print(f"  {len(diff)} fields differ: {' '.join(diff[:40])}")
            ex, ey = x.get("ents", []), y.get("ents", [])
            ents = [k for k in range(max(len(ex), len(ey))) if (ex[k] if k < len(ex) else "-") != (ey[k] if k < len(ey) else "-")]
            print(f"  {len(ents)} edicts differ: {' '.join(map(str, ents[:40]))}")
    if clocks is not None:
        print(f"clocks (server time or tick length) first apart at tick {clocks}: "
              f"sv {a[clocks]['sv']!r}/{b[clocks]['sv']!r} dt {a[clocks]['dt']!r}/{b[clocks]['dt']!r}")
    if len(a) != len(b):
        print(f"tick counts differ: {len(a)} / {len(b)}")
    if first is None and len(a) == len(b):
        print(f"statetrace_diff: same ({len(a)} ticks)")
        return 0
    print(f"statetrace_diff: differ at tick {first if first is not None else min(len(a), len(b))}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
