"""questfinal: the soak's log: per lap and scene the hitches over 20 ms by their main-thread time (the frame less the
runtime's wait) and named scopes, the first use apart from the later laps; memory (dumpsys every 30 s, the game's own
vr_memstats at each scene's end). Usage: qf_soak.py <log> <mem>"""
import collections
import re
import sys
NAMES = {"0": "vrstart+fire", "1": "vrdestruct blasts", "2": "melee crowd", "3": "e1m1 rocket", "4": "e1m3 grass fire",
         "5": "vrtutorial", "6": "e2m3 moss fire", "7": "highlight melee"}
lap = scene = None
hit = collections.OrderedDict()
big = []
mem = collections.OrderedDict()
since = None
start = None
for l in open(sys.argv[1], encoding="utf-8", errors="replace"):
    m = re.match(r"\d\d-\d\d (\d\d):(\d\d):([\d.]+)", l)
    if m:
        now = int(m.group(1)) * 3600 + int(m.group(2)) * 60 + float(m.group(3))
        start = start or now
    i = l.find("): ")
    s = l[i + 3:].rstrip() if i >= 0 else ""
    m = re.match(r"QF T lap(\d)_(\d)", s)
    if m:
        lap, scene = int(m.group(1)), m.group(2)
        continue
    if lap is None:
        continue
    m = re.search(r"vr_profile: hitch ([\d.]+) ms \([\d.]+ budgets\), \S+: (.*)", s)
    if m:
        ms = float(m.group(1))
        top = [(k.strip(), float(v)) for k, v in re.findall(r"([a-z][a-z0-9 /&-]*?) ([\d.]+)(?:,|$)", m.group(2))]
        wait = sum(v for k, v in top if k.startswith("xr wait"))
        own = ms - wait
        h = hit.setdefault((lap, scene), [0, 0, 0.0])
        h[0] += ms > 20
        h[1] += own > 20
        h[2] = max(h[2], ms)
        if own > 20:
            big.append((lap, scene, ms, own, m.group(2)[:120], now - start))
    if re.match(r"vr_memstats|.*(working set|RSS|resident|heap|private)", s) and lap is not None:
        mem.setdefault((lap, scene), []).append(s[:170])
print("hitches: lap x scene: over 20 ms in all / over 20 ms of the game's own time / the longest")
for sc in NAMES:
    print("  %-18s %s" % (NAMES[sc], "   ".join("%3d/%2d/%6.1f" % tuple(hit.get((lp, sc), [0, 0, 0.0])) for lp in range(5))))
print("\nthe game's own time over 20 ms:")
for lp, sc, ms, own, what, at in big:
    print("  %6.1f s lap %d %-18s %6.1f ms (own %.1f): %s" % (at, lp + 1, NAMES[sc], ms, own, what))
print("\nvr_memstats at each scene's end (its first memory lines):")
for (lp, sc), v in mem.items():
    if sc in "07":
        print("  lap %d %-18s %s" % (lp + 1, NAMES[sc], " | ".join(v[:4])[:420]))
print("\ndumpsys meminfo, every 30 s:")
for l in open(sys.argv[2], encoding="utf-8"):
    print("  " + l.strip()[:200])
