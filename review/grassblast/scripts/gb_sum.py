# grassblast: the blast logs' table. Usage: gb_sum.py <log>...   (gb_blast_<tag>.log)
# Per blast window: the profile's grass row max (CPU), the frame's max period, geomodx's frame CPU worst, the slowest
# carve refresh; then the map load's time and the idle window's frame average.
import re
import sys


def parse(path):
    txt = open(path, "rb").read().decode("utf-8", "replace")
    txt = re.sub(r" ?\r?\n(?=ms\)|written|buffers|checked|\(0\.|[0-9]+\.[0-9]+ ms)", " ", txt)  # (the wrapped lines)
    out = {"file": path.replace("\\", "/").split("/")[-1], "win": {}}
    m = re.search(r"gbload1: [0-9.]+ s since start, ([0-9.]+) s since the last", txt)
    out["load"] = float(m.group(1)) if m else -1
    m = re.search(r"streamed: (\d+) chunks kept of (\d+) \((\d+) blades", txt)
    out["chunks"] = m.group(1) + "/" + m.group(2) if m else "?"
    cur = "pre"
    refresh = {}
    for line in txt.splitlines():
        m = re.match(r"GB (\w+) begin", line)
        if m:
            cur = m.group(1)
            out["win"][cur] = {"grass": 0.0, "frame": 0.0, "cpu": 0.0, "refresh": 0.0, "avg": 0.0}
            continue
        if line.startswith("GB idle end"):
            cur = "idle"
        w = out["win"].get(cur)
        m = re.search(r"carve refresh (\d+) .*?([0-9.]+) ms in all", line)
        if m:
            refresh[int(m.group(1))] = (cur, float(m.group(2)))
        if w is None:
            if cur == "idle":
                m = re.match(r"frame\s+([0-9.]+)\s+([0-9.]+)", line)
                if m:
                    out["idle"] = (float(m.group(1)), float(m.group(2)))
            continue
        m = re.match(r"  grass\s+([0-9.]+)\s+([0-9.]+)", line)
        if m:
            w["grass"] = float(m.group(2))
        m = re.match(r"frame\s+([0-9.]+)\s+([0-9.]+)", line)
        if m:
            w["avg"], w["frame"] = float(m.group(1)), float(m.group(2))
        m = re.search(r"frame CPU worst ([0-9.]+) ms", line)
        if m:
            w["cpu"] = float(m.group(1))
    for n, (c, ms) in refresh.items():
        if c in out["win"]:
            out["win"][c]["refresh"] = max(out["win"][c]["refresh"], ms)
    m = re.search(r"vr_grass_carve_check: (.*)", txt)
    out["check"] = m.group(1).strip() if m else "-"
    out["tout"] = "TIMEOUT" in txt or "ENGINE" in txt
    return out


rows = [parse(p) for p in sys.argv[1:]]
for key, title in (("grass", "the profile's grass row, max ms (CPU: stream + carved + frame + draws)"),
                   ("refresh", "the slowest carve refresh, ms"),
                   ("frame", "the frame's max period, ms"),
                   ("cpu", "geomodx's frame CPU worst, ms"),
                   ("avg", "the window's average frame, ms")):
    print(title)
    for r in rows:
        print("  %-28s" % r["file"][9:-4] + " ".join("%s %6.2f" % (k, v[key]) for k, v in r["win"].items()))
print("map load (s), idle window frame avg/max (ms), chunks, the carve check")
for r in rows:
    print("  %-28s load %.3f  idle %s  chunks %s  %s%s" % (r["file"][9:-4], r["load"], r.get("idle", "?"), r["chunks"],
                                                        r["check"], "  TIMEOUT/ENGINE" if r["tout"] else ""))
