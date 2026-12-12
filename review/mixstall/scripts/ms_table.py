"""mixstall: the before/after table of Quest (or PC) launches. Per log and blast block ("QR T <label>" .. "QR E",
the *_idle blocks left out): snd_mixstats' worst mix and worst join's wait, underruns, the profile report's `sound`
row max and worst frame, the hitch lines naming sound in the block (the largest `sound` ms), the longest traced mix's
CPU ms and preemptions. Then per variant (the log name's last _<X>) and block: each launch's values and the median.
Usage: ms_table.py <log> [<log> ...]"""
import re
import statistics
import sys

R_OPEN = re.compile(r"QR T (\S+)")
R_CLOSE = re.compile(r"QR E (\S+)")
R_WORST = re.compile(r"the worst: a mix ([\d.]+) ms, a join's wait ([\d.]+) ms")
R_STATS = re.compile(r"snd_mixstats: .*?(\d+) paints, (\d+) underruns")
R_SOUNDROW = re.compile(r":\s+sound\s+([\d.]+)\s+([\d.]+)\s")
R_REPORT = re.compile(r"vr_profile_report: .*?(\d+) frames, .*?worst ([\d.]+)\)")
R_HITCH = re.compile(r"vr_profile: hitch ([\d.]+) ms.*?[ ,]sound ([\d.]+)")
R_LONGEST = re.compile(r"mixtrace longest paint \d+: ([\d.]+) ms on (.*?),")
R_THREAD = re.compile(r"mixtrace   thread: cpu (-?[\d.]+) ms, preempted (-?\d+)")
R_PERF = re.compile(r"geomodx: perf \S+ -- .*?worst frame ([\d.]+) ms|geomodx_perf\w*: .*worst ([\d.]+) ms")
R_POOL = re.compile(r"of (\d+) workers busy")
R_HOLE = re.compile(r"hole after ([\d.]+) ms at most")
R_CPUWORST = re.compile(r"frame CPU worst ([\d.]+) ms")
R_PERIOD = re.compile(r"frame period worst ([\d.]+) ms")

data = {}  # variant -> block -> list of dicts
for path in sys.argv[1:]:
    name = path.replace("\\", "/").split("/")[-1].replace(".log", "")
    variant = name.split("_")[-1]
    block = None
    after = None
    cur = None
    longest = False
    for ln in open(path, errors="replace"):
        m = R_OPEN.search(ln)
        if m:
            block, after = m.group(1), None
            cur = {"log": name, "hitch": 0.0, "workers": None}
            if not block.endswith("_idle"):
                data.setdefault(variant, {}).setdefault(block, []).append(cur)
            continue
        m = R_CLOSE.search(ln)
        if m:
            after, block = block, None
            continue
        if cur is None:
            continue
        if block:
            for key, rx in (("hole", R_HOLE), ("cpuworst", R_CPUWORST), ("period", R_PERIOD)):
                m = rx.search(ln)
                if m:
                    cur[key] = float(m.group(1))
            m = R_HITCH.search(ln)
            if m:
                cur["hitch"] = max(cur["hitch"], float(m.group(2)))
            m = R_POOL.search(ln)
            if m:
                cur["workers"] = int(m.group(1))
        if after:
            m = R_WORST.search(ln)
            if m and "mix" not in cur:
                cur["mix"], cur["join"] = float(m.group(1)), float(m.group(2))
            m = R_STATS.search(ln)
            if m and "under" not in cur:
                cur["under"] = int(m.group(2))
            m = R_SOUNDROW.search(ln)
            if m and "sound" not in cur and "spatial" not in ln:
                cur["sound"] = float(m.group(2))
            m = R_REPORT.search(ln)
            if m and "frame" not in cur:
                cur["frame"] = float(m.group(2))
            m = R_LONGEST.search(ln)
            if m:
                longest = True
                continue
            m = R_THREAD.search(ln)
            if m and longest and "cpu" not in cur:
                cur["cpu"], cur["pre"] = float(m.group(1)), int(m.group(2))
                longest = False


def row(vals, fmt="%.2f"):
    v = [x for x in vals if x is not None]
    if not v:
        return "-"
    return " ".join(fmt % x for x in v) + "  (median " + fmt % statistics.median(v) + ", max " + fmt % max(v) + ")"


def mm(vals, fmt="%.2f"):
    v = [x for x in vals if x is not None]
    if not v:
        return "-"
    return (fmt + "/" + fmt) % (statistics.median(v), max(v))


import os
if os.environ.get("COMPACT"):
    print("median/max over the launches of each launch's worst; ms")
    print("%-8s %-16s %2s %-12s %-12s %-12s %-10s %-12s %-12s %s" % (
        "variant", "block", "n", "mix", "join", "sound", "hole", "period", "frame CPU", "underruns"))
    for variant in sorted(data):
        for block, runs in data[variant].items():
            if block.endswith("_idle"):
                continue
            print("%-8s %-16s %2d %-12s %-12s %-12s %-10s %-12s %-12s %s" % (
                variant, block, len(runs), mm([r.get("mix") for r in runs]), mm([r.get("join") for r in runs]),
                mm([r.get("sound") for r in runs]), mm([r.get("hole") for r in runs], "%.0f"),
                mm([r.get("period") for r in runs]), mm([r.get("cpuworst") for r in runs]),
                mm([r.get("under") for r in runs], "%d")))
    sys.exit(0)

for variant in sorted(data):
    print("=== variant %s" % variant)
    for block, runs in data[variant].items():
        print("  %s  [%d launches; pool workers %s]" % (block, len(runs), sorted(set(r["workers"] for r in runs if r["workers"]))))
        print("    worst mix ms        : " + row([r.get("mix") for r in runs]))
        print("    ... its cpu ms      : " + row([r.get("cpu") for r in runs]))
        print("    ... preempted       : " + row([r.get("pre") for r in runs], "%d"))
        print("    worst join wait ms  : " + row([r.get("join") for r in runs]))
        print("    profile sound max ms: " + row([r.get("sound") for r in runs]))
        print("    hitch lines' sound  : " + row([r.get("hitch") for r in runs]))
        print("    worst frame ms      : " + row([r.get("frame") for r in runs]))
        print("    frame period worst  : " + row([r.get("period") for r in runs]))
        print("    frame CPU worst ms  : " + row([r.get("cpuworst") for r in runs]))
        print("    hole after ms       : " + row([r.get("hole") for r in runs], "%.0f"))
        print("    underruns           : " + row([r.get("under") for r in runs], "%d"))
