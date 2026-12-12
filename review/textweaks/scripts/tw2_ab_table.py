"""textweaks: tw2_ab.out's table: per launch the mean of its three windows; per variant and map the median, the spread and
the difference from next (A). GPU and main-thread ms a frame, the frame's ms, the map's load (start-up log)."""
import re
import statistics as st
import sys

T = {"A": "next", "N0": "branch, none", "NS": "branch, 12", "NA": "branch, all 95"}
d, cur, looks = {}, None, {}


def add(k, x):
    cur[2].setdefault(k, []).append(x)


runs = []
for ln in open(sys.argv[1] if len(sys.argv) > 1 else "C:/OHWorkspace/qvr-agents/fs6base/scratch/tw2_ab.out", encoding="utf-8", errors="replace"):
    m = re.search(r"TWAB (A|N0|NS|NA) (\w+) ", ln)
    if m:
        cur = (m.group(1), m.group(2), {})
        runs.append(cur)
        continue
    if not cur:
        continue
    m = re.search(r"map load \(.*\) end \(took ([\d.]+) ms\)", ln)
    if m:
        add("load", float(m.group(1)))
    m = re.search(r"frame\s+([\d.]+)\s+([\d.]+)\s+[\d.]+%\s+([\d.]+)\s+([\d.]+)", ln)
    if m:
        add("frame", float(m.group(1)))
        add("gpu", float(m.group(3)))
    m = re.search(r"CPU busy \(less waiting\) ([\d.]+)", ln)
    if m:
        add("cpu", float(m.group(1)))
    m = re.search(r"vr_textweaks_reload: (\d+) textures", ln)
    if m:
        looks.setdefault(cur[0], set()).add(int(m.group(1)))
    if "TIMEOUT" in ln or "ENGINE" in ln:
        print("?", cur[:2], ln.strip()[:120])
for v, m, g in runs:
    for k, x in g.items():
        d.setdefault((k, m, v), []).append(sum(x) / len(x))
print("launches:", len(runs), "looks read:", looks)
for k, t in (("gpu", "GPU, ms a frame"), ("cpu", "main thread busy, ms a frame"), ("frame", "frame, ms"), ("load", "map load, ms")):
    print("\n" + t)
    for m in ("e1m1", "vrstart"):
        a = d.get((k, m, "A"))
        for v in T:
            x = d.get((k, m, v))
            if x and a:
                print("  %-8s %-15s median %9.3f  (%9.3f to %9.3f, %d launches)  against next %+.3f" % (
                    m, T[v], st.median(x), min(x), max(x), len(x), st.median(x) - st.median(a)))
