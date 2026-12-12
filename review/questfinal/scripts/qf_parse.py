"""questfinal: the perf launches' tables. Each window is "QF T <scene>" ... "vr_profile_report:"; per launch and scene the
windows' mean (worst: their max), then per scene A's and B's launches: median [min..max], A - B. The eyes' scale is
vr_dynres_log 2's. Hitches over 20 ms in the windows are listed by their top scopes. The build is the run's name's
part after the first "_": p_<n>_<A|B>.log. Usage: qf_parse.py <log> ..."""
import collections
import re
import statistics as st
import sys

COLS = ["fps", "late%", "worst", "p_busy", "busyworst", "gpu", "gpumax", "app", "scale"]
data = collections.OrderedDict()
hitches = {"A": collections.Counter(), "B": collections.Counter()}
longest = {}
info = []
for path in sys.argv[1:]:
    run = path.replace("\\", "/").split("/")[-1][:-4]
    arm = run.split("_")[-1]
    wins, cur, scale, app = [], None, None, []
    temp = clk = "?"
    for raw in open(path, encoding="utf-8", errors="replace"):
        raw = raw.rstrip()
        m = re.search(r"VrApi.*?CPU4/GPU=\S+?,(\d+/\d+)MHz.*?Temp=([\d.]+)C.*?App=([\d.]+)ms", raw)
        if m:
            clk, temp = m.group(1), m.group(2)
            app.append(float(m.group(3)))
            continue
        i = raw.find("): ")
        s = raw[i + 3:] if i >= 0 else raw
        m = re.match(r"dynres: at ([\d.]+)|dynres: [\d.]+ -> ([\d.]+)", s)
        if m:
            scale = float(m.group(1) or m.group(2))
            if cur is not None:
                cur["scales"].append(scale)
        m = re.match(r"QF T (\w+)", s)
        if m:
            cur = {"scene": m.group(1), "scales": [scale] if scale else []}
            app = []
            rep = False
            continue
        if cur is None:
            continue
        m = re.search(r"vr_profile: hitch ([\d.]+) ms \([\d.]+ budgets\), \S+: (.*)", s)
        if m and not rep:
            ms = float(m.group(1))
            if ms >= 20.0:
                top = re.findall(r"([a-z][a-z0-9 /&-]*?) ([\d.]+)(?:,|$)", m.group(2))
                big = [k for k, v in top if k != "xr wait frame"][:1] or ["?"]
                wait = sum(float(v) for k, v in top if k == "xr wait frame")
                name = "runtime's wait (GPU)" if wait > 0.4 * ms else big[0]
                hitches[arm][(cur["scene"], name)] += 1
                key = (arm, cur["scene"], name)
                if ms > longest.get(key, (0, ""))[0]:
                    longest[key] = (ms, m.group(2)[:110])
        m = re.match(r"vr_profile_report: \S+, the last ([\d.]+) s: (\d+) frames, ([\d.]+) ms apart \(([\d.]+) fps; worst ([\d.]+)\).*?(\d+) missed", s)
        if m:
            rep = True
            cur["fps"], cur["worst"] = float(m.group(4)), float(m.group(5))
            cur["late%"] = 100.0 * int(m.group(6)) / max(1, int(m.group(2)))
            cur["app"] = st.median(app) if app else float("nan")
            if cur["scales"]:
                cur["scale"] = st.mean(cur["scales"])
            continue
        m = re.match(r"frame +[\d.]+ +[\d.]+ +[\d.]+% +([\d.]+) +([\d.]+)", s)
        if m and rep and "gpu" not in cur:
            cur["gpu"], cur["gpumax"] = float(m.group(1)), float(m.group(2))
        m = re.search(r"CPU busy \(less waiting\) ([\d.]+), worst ([\d.]+)", s)
        if m and rep and "p_busy" not in cur:
            cur["p_busy"], cur["busyworst"] = float(m.group(1)), float(m.group(2))
            wins.append(cur)
            cur = None
    info.append("%s: %d windows, end %s MHz %s C" % (run, len(wins), clk, temp))
    by = collections.OrderedDict()
    for w in wins:
        by.setdefault(re.sub(r"(blast|wall)\d", r"\1", w["scene"]), []).append(w)
    for sc, ws in by.items():
        row = {}
        for c in COLS:
            v = [w[c] for w in ws if c in w and w[c] == w[c]]
            if v:
                row[c] = max(v) if c in ("worst", "busyworst", "gpumax") else st.mean(v)
        data.setdefault(sc, {"A": [], "B": []})[arm].append(row)
print("\n".join(info))
for sc, arms in data.items():
    print("\n== %s (A %d launches, B %d): B -> A, medians [each side's range]; A - B" % (sc, len(arms["A"]), len(arms["B"])))
    for c in COLS:
        a = [r[c] for r in arms["A"] if c in r]
        b = [r[c] for r in arms["B"] if c in r]
        f = lambda v: "%8.2f [%6.2f..%6.2f]" % (st.median(v), min(v), max(v)) if v else "      - "
        print("  %-9s %s -> %s  %s" % (c, f(b), f(a), "%+.2f" % (st.median(a) - st.median(b)) if a and b else ""))
for arm in "BA":
    print("\nhitches over 20 ms, %s:" % arm)
    for (sc, name), n in sorted(hitches[arm].items()):
        ms, what = longest[(arm, sc, name)]
        print("  %-10s x%-4d %-24s longest %.1f: %s" % (sc, n, name, ms, what))
