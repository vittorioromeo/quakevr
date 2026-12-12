"""textweaks: the Quest's cost table. Per launch (…_<X|N0|NS|NA>.log): each view (QR AB <map>_<k>: three windows) the GPU
timer's frame average, the main thread's busy ms, the frames' spacing; each load (QR L <map>_<k>) from its `map` command to
the loading panel's end, by the log's clock. Then per map the launches' means, medians, and each variant less next.
Usage: twq_table.py <logs...>"""
import datetime
import re
import statistics as st
import sys

VARS = ["E0", "EA", "EC", "LN"] if "/D_" in sys.argv[1].replace("\\", "/") else ["X", "N0", "NS", "NA"]
TITLES = {"X": "next", "N0": "branch, none", "NS": "branch, 12 of 95", "NA": "branch, all 95", "E0": "none", "EA": "all 95", "EC": "all 95, colours", "LN": "new looks"}
data = {v: {} for v in VARS}  # variant -> (map, what) -> [per launch value]
order = []


def stamp(ln):
    m = re.match(r"(\d\d)-(\d\d) (\d\d):(\d\d):(\d\d)\.(\d+)", ln)
    if not m:
        return None
    a = [int(x) for x in m.groups()]
    return datetime.datetime(2026, a[0], a[1], a[2], a[3], a[4], a[5] * 1000)


for path in sys.argv[1:]:
    name = path.replace("\\", "/").split("/")[-1].replace(".log", "")
    v = name.split("_")[-1]
    got, view, load, looks, temp, done = {}, None, None, "", "?", False
    for ln in open(path, encoding="utf-8", errors="replace"):
        if "VrApi" in ln:
            m = re.search(r"Temp=([\d.]+)C", ln)
            temp = m.group(1) if m else temp
            m = re.search(r"App=([\d.]+)ms", ln)
            if m and view:
                got.setdefault((view, "app"), []).append(float(m.group(1)))
            continue
        if "I/QuakeVR" not in ln:
            continue
        m = re.search(r"\): QR L (\w+)_(\d)", ln)
        if m:
            load, view = (m.group(1), m.group(2), stamp(ln)), None
            continue
        m = re.search(r"loading panel: (\w+)'s load", ln)
        if m and load and m.group(1) == load[0]:
            got.setdefault((load[0], "load" + load[1]), []).append((stamp(ln) - load[2]).total_seconds() * 1000)
            load = None
            continue
        m = re.search(r"\): QR AB (\w+)_(\d)", ln)
        if m:
            view = m.group(1)
            continue
        m = re.search(r"vr_textweaks_reload: (\d+) textures", ln)
        looks = m.group(1) if m else looks
        done = done or "): QR DONE" in ln
        if not view:
            continue
        m = re.search(r"\): frame\s+([\d.]+)\s+([\d.]+)\s+[\d.]+%\s+([\d.]+)\s+([\d.]+)", ln)
        if m:
            got.setdefault((view, "gpu"), []).append(float(m.group(3)))
            got.setdefault((view, "period"), []).append(float(m.group(1)))
        m = re.search(r"CPU busy \(less waiting\) ([\d.]+)", ln)
        if m:
            got.setdefault((view, "cpu"), []).append(float(m.group(1)))
    order.append("%s%s" % (v, "" if done else "(not done)"))
    for k, x in got.items():
        data[v].setdefault(k, []).append(sum(x) / len(x))
    print("%-12s looks %-3s T%s %s" % (name, looks, temp, " ".join("%s.%s=%.2f" % (k[0], k[1], sum(x) / len(x)) for k, x in got.items())))
print("\nlaunch order:", " ".join(order))
for what, title in (("gpu", "GPU timer, ms a frame"), ("app", "VrApi App GPU, ms"), ("cpu", "main thread busy, ms a frame"),
                    ("period", "frame spacing, ms"), ("load1", "map load, first in the launch, ms"), ("load2", "map load, again, ms")):
    print("\n%s" % title)
    for m in ("e1m1", "vrstart"):
        b = data[VARS[0]].get((m, what), [])
        for v in VARS:
            x = data[v].get((m, what), [])
            if x:
                print("  %-8s %-17s %s | median %.2f | range %.2f | %+.2f" % (
                    m, TITLES[v], " ".join("%.2f" % q for q in x), st.median(x), max(x) - min(x),
                    st.median(x) - (st.median(b) if b else float("nan"))))
