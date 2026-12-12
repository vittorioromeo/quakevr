"""questfinal: the soak's two odd stalls with the lines round them, and its memory per lap (the same maps each lap)."""
import re
S = "C:/OHWorkspace/qvr-agents/round25/scratch"
lines = open(S + "/qf_logs/soak2.log", encoding="utf-8", errors="replace").read().split("\n")
for pat, before, after in ((r"hitch 116\.1 ms", 10, 4), (r"hitch 3203\.1 ms", 14, 3), (r"hitch 60\.5 ms", 5, 2)):
    k = next(i for i, l in enumerate(lines) if re.search(pat, l))
    print("----", pat)
    for l in lines[k - before:k + after + 1]:
        if "VrApi" not in l and "ASW=" not in l:
            print(" ", l[6:18], l[l.find("): ") + 3:][:420])
t0 = {}
lap = -1
for l in lines:
    m = re.search(r"QF T lap(\d)_0", l)
    if m:
        t0[int(m.group(1))] = l[6:14]
print("laps from", t0)


def sec(t):
    h, m, s = t.split(":")
    return int(h) * 3600 + int(m) * 60 + int(s)


rows = {}
for l in open(S + "/qf_logs/soak2.mem", encoding="utf-8"):
    m = re.match(r"(\d\d:\d\d:\d\d).*Native Heap: (\d+).*Graphics: (\d+).*TOTAL PSS: (\d+)", l)
    if m:
        k = max([k for k in t0 if sec(t0[k]) <= sec(m.group(1))], default=-1)
        rows.setdefault(k, []).append([int(x) / 1024 for x in m.groups()[1:]])
for k, v in rows.items():
    print("lap", k + 1, "n", len(v), "mean native %.0f graphics %.0f total %.0f MB" % tuple(sum(c) / len(v) for c in zip(*v)),
          "least total %.0f most %.0f" % (min(r[2] for r in v), max(r[2] for r in v)))
cur = None
for l in lines:
    m = re.search(r"vr_memstats #(\d+), map \"maps/(\w+)", l)
    if m:
        cur = m.groups()
    m = re.search(r"\):\s+(hunk .*|textures \(managed\).*|GL    .*)", l)
    if m and cur and cur[1] in ("vrstart", "e2m3"):
        print(cur, m.group(1)[:130])
