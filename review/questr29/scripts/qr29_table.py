"""questr29: the carve scenes' rows, one a label a launch. Usage: qr29_table.py [--hitches] <logcat> [...]
row: label | carve p99 / worst ms (carveperf_sum) | the worst carve frame's top steps | carve frames' CPU p99 / worst |
hole frames max (ms max; mean frames / ms; holes) | frame period worst, frames over 27.8 of N | fps before -> after,
GPU ms before -> after | fence timeouts in the block. --hitches: the block's hitch lines over 27.8 ms (top scopes)."""
import re
import sys

REP = re.compile(r"vr_profile_report: (\S+), the last ([\d.]+) s: (\d+) frames, ([\d.]+) ms apart \(([\d.]+) fps; "
                 r"worst ([\d.]+)\).*?; (\d+) missed a refresh, (\d+) hitches")


def body(ln):
    i = ln.find("): ")
    return ln[i + 3:] if i >= 0 else ln


def main():
    args = sys.argv[1:]
    hit = "--hitches" in args
    rows = []
    for path in [a for a in args if not a.startswith("--")]:
        name = path.replace("\\", "/").split("/")[-1].replace(".log", "")
        raw = [l.rstrip("\n") for l in open(path, encoding="utf-8", errors="replace")]
        cur, base, rep, inblock = None, None, None, False
        pend = None
        for r in raw:
            ln = body(r).strip()
            if "FenceChecker" in r and "timed out" in r and cur is not None and inblock:
                cur["fence"] += 1
                continue
            m = re.search(r"QR T (\S+)", ln)
            if m and "echo" not in ln:
                cur = {"label": m.group(1), "launch": name, "fence": 0, "hitches": [], "base": base}
                rows.append(cur)
                inblock = True
                continue
            m = REP.search(ln)
            if m:
                rep = {"fps": m.group(5), "worst": m.group(6)}
                continue
            if rep is not None:
                fm = re.match(r"frame\s+([\d.]+)\s+([\d.]+)\s+[\d.]+%\s+([\d.]+)\s+([\d.]+)", ln)
                if fm:
                    rep["gpu"] = fm.group(3)
                if re.search(r"draw calls (\d+)/(\d+)", ln):
                    if inblock or cur is None:
                        base = rep if not inblock else base
                    if cur is not None and not inblock and "after" not in cur:
                        cur["after"] = rep
                    if cur is None or "after" in (cur or {}):
                        base = rep
                    rep = None
                continue
            if cur is None:
                continue
            m = re.search(r"hitch ([\d.]+) ms \([\d.]+ budgets\), \S+ (.*)", ln)
            if m and inblock and float(m.group(1)) >= 27.8:
                cur["hitches"].append("%s: %s" % (m.group(1), m.group(2)[:90]))
            m = re.search(r"carveperf_sum \S+: frames (\d+), carve frames (\d+), carve ms sum ([\d.]+) mean [\d.]+ p50 [\d.]+ "
                          r"p99 ([\d.]+) worst ([\d.]+); those frames' cpu p50 [\d.]+ p99 ([\d.]+) worst ([\d.]+)", ln)
            if m:
                cur.update(frames=m.group(1), cf=m.group(2), csum=m.group(3), p99=m.group(4), worst=m.group(5),
                           cpu99=m.group(6), cpuw=m.group(7))
                inblock = False
            m = re.search(r"carveperf_worst .*?ms\):(.*)", ln)
            if m:
                st = sorted(((float(v), k) for k, v in re.findall(r"(\w+) ([\d.]+)", m.group(1))), reverse=True)[:2]
                cur["steps"] = " ".join("%s %.1f" % (k, v) for v, k in st)
            m = re.search(r"hole after (\d+) server frames at most", ln)
            if m:
                cur["hf"] = m.group(1)
            m = re.search(r"hole after ([\d.]+) ms at most \(the last [\d.]+\); (\d+) holes, mean ([\d.]+) frames ([\d.]+) ms", ln)
            if m:
                cur.update(hms=m.group(1), holes=m.group(2), hfm=m.group(3), hmsm=m.group(4))
            m = re.search(r"frame period worst ([\d.]+) ms, (\d+) of (\d+) frames over 27.8", ln)
            if m:
                cur.update(pw=m.group(1), over=m.group(2), of=m.group(3))
            m = re.search(r"geomodx: sweep -- (\d+) spheres bored, (\d+) refused", ln)
            if m:
                cur["sweep"] = "%s bored %s refused" % (m.group(1), m.group(2))
            m = re.search(r"geomodnet_hash: .*pieces=(\d+).*hash=(\w+)", ln)
            if m and rows:
                rows[-1]["hash"] = "%s/%s" % (m.group(2), m.group(1))
    g = lambda d, k: d.get(k, "-") if d else "-"
    for c in rows:
        b, a = c.get("base"), c.get("after")
        print("%s %s | carve p99 %s worst %s (%s) | cpu p99 %s worst %s | hole %s fr %s ms (mean %s fr %s ms, %s) | "
              "period worst %s, %s/%s over | fps %s->%s gpu %s->%s | fence %d%s%s"
              % (c["launch"].split("_")[0], c["label"], g(c, "p99"), g(c, "worst"), g(c, "steps"), g(c, "cpu99"),
                 g(c, "cpuw"), g(c, "hf"), g(c, "hms"), g(c, "hfm"), g(c, "hmsm"), g(c, "holes"), g(c, "pw"),
                 g(c, "over"), g(c, "of"), g(b, "fps"), g(a, "fps"), g(b, "gpu"), g(a, "gpu"), c["fence"],
                 " | " + c["sweep"] if "sweep" in c else "", " | " + c["hash"] if "hash" in c else ""))
        if hit:
            for h in c["hitches"][:6]:
                print("      hitch " + h)


main()
