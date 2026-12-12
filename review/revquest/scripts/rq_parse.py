"""revquest: the perf launches' logs: per 3 s window the arm (A next, B the patch) and its numbers; per launch A-B of
the windows' means; per scene those differences' mean and range over the launches, and the noise (the launches' spread
of one arm's own windows). Usage: rq_parse.py <log> ..."""
import re
import sys

COLS = ["us", "bytes", "uploads", "busy", "render", "world", "gpu", "gpumax", "app", "missed"]


def mean(v):
    return sum(v) / len(v) if v else float("nan")


scenes = {}
for path in sys.argv[1:]:
    name = path.replace("\\", "/").split("/")[-1]
    raw = [l.rstrip("\r\n") for l in open(path, encoding="utf-8", errors="replace")]
    pid = next((re.search(r"QuakeVR \(\s*(\d+)\)", r).group(1) for r in raw if "I/QuakeVR" in r), "x")
    wins, cur, app, temp, clk = [], None, [], "?", "?"
    for r in raw:
        if "VrApi" in r:
            m = re.search(r"CPU4/GPU=\S+?,(\d+/\d+)MHz.*?Temp=([\d.]+)C.*?App=([\d.]+)ms", r)
            if m and re.search(r"VrApi\s+\(\s*%s\)" % pid, r):
                app.append(float(m.group(3)))
                clk, temp = m.group(1), m.group(2)
            continue
        s = r[r.find("): ") + 3:]
        if s.startswith("QR AB"):
            app = []
        m = re.match(r"TMPP10 (\w+)_([AB]) on=\d frames=\d+ uploads=([\d.]+) bytes=(\d+) us=([\d.]+)", s)
        if m:
            scene = m.group(1)
            cur = {"arm": m.group(2), "uploads": float(m.group(3)), "bytes": float(m.group(4)), "us": float(m.group(5)),
                   "app": mean(sorted(app)[len(app) // 2:len(app) // 2 + 1]), "clk": clk, "temp": temp}
            wins.append(cur)
            continue
        if cur is None:
            continue
        m = re.search(r"([\d.]+) fps.*?(\d+) missed a refresh", s)
        if m and "fps" not in cur:
            cur["fps"], cur["missed"] = float(m.group(1)), float(m.group(2))
        m = re.match(r"(frame|render|  world|waiting) +([\d.]+) +([\d.]+) +[\d.]+%(?: +([\d.]+) +([\d.]+))?", s)
        if m:
            k = m.group(1).strip()
            if k not in cur:
                cur[k] = float(m.group(2))
                if k == "frame" and m.group(4):
                    cur["gpu"], cur["gpumax"] = float(m.group(4)), float(m.group(5))
        m = re.search(r"CPU busy \(less waiting\) ([\d.]+), worst ([\d.]+)", s)
        if m and "busy" not in cur:
            cur["busy"], cur["busyworst"] = float(m.group(1)), float(m.group(2))
    if not wins:
        print(name, "no windows")
        continue
    row = {}
    for a in "AB":
        row[a] = {c: mean([w[c] for w in wins if w["arm"] == a and c in w]) for c in COLS}
    sp = {c: max(max(v) - min(v) for v in ([w[c] for w in wins if w["arm"] == a and c in w] or [0] for a in "AB")) for c in COLS}
    scenes.setdefault(scene, []).append((name, row, sp))
    print("%-22s %d windows, fps %.1f, %s MHz, %s C" % (name[:22], len(wins), mean([w.get("fps", 0) for w in wins]), wins[-1]["clk"], wins[-1]["temp"]))
    for a in "AB":
        print("   %s " % a + "  ".join("%s %.3f" % (c, row[a][c]) if c not in ("bytes",) else "bytes %.0f" % row[a][c] for c in COLS))
print()
for sc, runs in scenes.items():
    print("== %s (%d launches): next -> patch; next - patch: mean [each launch]; widest spread of one arm's windows in a launch" % (sc, len(runs)))
    for c in COLS:
        d = [r["A"][c] - r["B"][c] for _, r, _ in runs]
        print("   %-8s %10.3f -> %10.3f   %+9.3f [%s]   spread %.3f" % (
            c, mean([r["A"][c] for _, r, _ in runs]), mean([r["B"][c] for _, r, _ in runs]), mean(d),
            " ".join("%+.3f" % x for x in d), max(s[c] for _, _, s in runs)))
