"""questr29b item 5: carvetex's GPU cost on the Quest. Each texab launch's logcat: per view (QR AB <label>) the three
3 s windows' GPU ms (vr_profile_report's frame row: the GPU timer's average), fps, CPU busy, and VrApi's App GPU ms
over the view's seconds (the game's process). Then per view: B and R launch medians, their difference, the spread.
Usage: qb29_texab.py <logcat B/R ...>   (the APK from the file's name: _B_ / _R_)"""
import re
import sys

REP = re.compile(r"vr_profile_report: (\S+), the last ([\d.]+) s: (\d+) frames, ([\d.]+) ms apart \(([\d.]+) fps")
VRAPI = re.compile(r"FPS=(\d+)/(\d+).*?CPU4/GPU=([\d-]+)/([\d-]+),(\d+)/(\d+)MHz.*?Temp=([\d.]+)C.*?App=([\d.]+)ms")


def med(v):
    v = sorted(v)
    return v[len(v) // 2] if v else float("nan")


def mean(v):
    return sum(v) / len(v) if v else float("nan")


def main():
    runs = []  # (apk, name, {view: {"gpu": [], "fps": [], "app": [], "busy": []}}, temp, scale)
    for path in sys.argv[1:]:
        name = path.replace("\\", "/").split("/")[-1]
        apk = "B" if "_B_" in name else "R" if "_R_" in name else name.split("_")[2]  # (else a probe's name)
        raw = [l.rstrip("\n") for l in open(path, encoding="utf-8", errors="replace")]
        pm = next((re.search(r"QuakeVR \(\s*(\d+)\)", r) for r in raw if "I/QuakeVR" in r), None)
        pid = pm.group(1) if pm else "x"
        views, cur, rep, temp, scale = {}, None, False, "?", "?"
        for r in raw:
            if "VrApi" in r:
                m = VRAPI.search(r)
                if m and re.search(r"VrApi\s+\(\s*%s\)" % pid, r) and cur is not None:
                    views[cur]["app"].append(float(m.group(8)))
                    views[cur]["vfps"].append(int(m.group(1)))
                    temp = m.group(7)
                continue
            i = r.find("): ")
            ln = (r[i + 3:] if i >= 0 else r).strip()
            m = re.search(r'"vr_render_scale" is "([\d.]+)"', ln)
            if m:
                scale = m.group(1)
            m = re.search(r"QR AB (\S+)", ln)
            if m and "echo" not in ln:
                cur = m.group(1)
                views.setdefault(cur, {"gpu": [], "fps": [], "app": [], "busy": [], "vfps": []})  # (a label twice: both)
                continue
            if cur is None:
                continue
            m = REP.search(ln)
            if m:
                rep = True
                views[cur]["fps"].append(float(m.group(5)))
                continue
            if rep:
                fm = re.match(r"frame\s+([\d.]+)\s+([\d.]+)\s+[\d.]+%\s+([\d.]+)\s+([\d.]+)", ln)
                if fm:
                    views[cur]["gpu"].append(float(fm.group(3)))
                bm = re.search(r"CPU busy \(less waiting\) ([\d.]+)", ln)
                if bm:
                    views[cur]["busy"].append(float(bm.group(1)))
                if "draw calls" in ln:
                    rep = False
                    if len(views[cur]["gpu"]) >= 3:
                        cur_done = cur
                        cur = None if False else cur
        runs.append((apk, name, views, temp, scale))
        print("%s %s T%s scale %s: %s" % (apk, name.split("_")[1], temp, scale, "; ".join(
            "%s gpu %s fps %.1f app %.2f busy %.1f" % (v, "/".join("%.2f" % g for g in d["gpu"]), mean(d["fps"]),
                                                      med(d["app"]), mean(d["busy"])) for v, d in views.items())))
    labels = []
    for _, _, views, _, _ in runs:
        for v in views:
            if v not in labels:
                labels.append(v)
    tags = []
    for a, _, _, _, _ in runs:
        if a not in tags:
            tags.append(a)
    if set(tags) - set("BR"):  # (the probes' launches: each tag's launch means, GPU timer / VrApi App)
        print("view | " + " | ".join("%s GPU timer (launches) mean; VrApi App" % t for t in tags))
        for v in labels:
            cells = []
            for t in tags:
                g = [mean(views[v]["gpu"]) for a, _, views, _, _ in runs if a == t and v in views and views[v]["gpu"]]
                p = [med(views[v]["app"]) for a, _, views, _, _ in runs if a == t and v in views and views[v]["app"]]
                cells.append("%s = %.2f; %.2f" % (" ".join("%.2f" % x for x in g), mean(g), mean(p)))
            print("%s | %s" % (v, " | ".join(cells)))
        return
    print("view | B GPU timer ms (launch means) | R | B-R (median of launches) | B VrApi App ms | R | B-R")
    for v in labels:
        row = {}
        for apk in "BR":
            row[apk] = [mean(views[v]["gpu"]) for a, _, views, _, _ in runs if a == apk and v in views and views[v]["gpu"]]
            row[apk + "app"] = [med(views[v]["app"]) for a, _, views, _, _ in runs if a == apk and v in views and views[v]["app"]]
        print("%s | %s | %s | %+.2f | %s | %s | %+.2f" % (
            v, " ".join("%.2f" % x for x in row["B"]), " ".join("%.2f" % x for x in row["R"]), med(row["B"]) - med(row["R"]),
            " ".join("%.2f" % x for x in row["Bapp"]), " ".join("%.2f" % x for x in row["Rapp"]),
            med(row["Bapp"]) - med(row["Rapp"])))


main()
