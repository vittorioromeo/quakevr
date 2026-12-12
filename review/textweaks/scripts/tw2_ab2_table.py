"""textweaks: tw2_ab2.out: next against the branch untouched on e1m1: each launch's busy ms, and the profile rows that moved."""
import re
import statistics as st

runs, cur = [], None
for ln in open("C:/OHWorkspace/qvr-agents/fs6base/scratch/tw2_ab2.out", encoding="utf-8", errors="replace"):
    m = re.search(r"TWAB (A|N0) e1m1", ln)
    if m:
        cur = (m.group(1), {})
        runs.append(cur)
        continue
    if not cur:
        continue
    m = re.search(r"CPU busy \(less waiting\) ([\d.]+)", ln)
    if m:
        cur[1].setdefault("= busy", []).append(float(m.group(1)))
        continue
    m = re.match(r"(\s*\S.*?)\s+([\d.]+)\s+([\d.]+)\s+[\d.]+%", ln)
    if m:
        cur[1].setdefault(m.group(1).rstrip(), []).append(float(m.group(2)))
v = {k: {} for k in ("A", "N0")}
for n, g in runs:
    for k, x in g.items():
        v[n].setdefault(k, []).append(sum(x) / len(x))
for n in ("A", "N0"):
    print(n, "busy by launch:", " ".join("%.3f" % x for x in v[n]["= busy"]), "median %.3f" % st.median(v[n]["= busy"]))
a = {k: st.median(x) for k, x in v["A"].items() if k in v["N0"]}
rows = sorted(a, key=lambda k: -abs(st.median(v["N0"][k]) - a[k]))[:14]
for k in rows:
    print("%-44s next %.3f  branch %.3f  %+.3f" % (k[:44], a[k], st.median(v["N0"][k]), st.median(v["N0"][k]) - a[k]))
