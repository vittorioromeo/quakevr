"""mixworkers: from the Quest logs, per variant (the log name's last _<X>):
- the ordinary-play blocks (*_play): the profile report's frames, ms apart, worst frame, refreshes missed, hitches,
  the frame row's cpu avg/max and the main thread's work (frame avg - waiting avg);
- the first-use check: each blast block's profile rows `grass`, `world`, `render` (cpu max) and its worst hitch line,
  the session's first crater (vrstart_grenade) beside the same blast repeated (vrstart_grenade2);
- the control (TW): the block where vr_geomod is turned on in play.
Usage: ms3_play.py <logs...>   (median / max over the launches)"""
import re
import statistics
import sys

R_OPEN = re.compile(r"QR T (\S+)")
R_REPORT = re.compile(r"vr_profile_report: .*?: (\d+) frames, ([\d.]+) ms apart \(([\d.]+) fps; worst ([\d.]+)\).*?(\d+) missed a refresh, (\d+) hitches")
R_ROW = re.compile(r"\):\s+([a-z/ ]+?)\s+([\d.]+)\s+([\d.]+)\s+[\d.]+%")
R_HITCH = re.compile(r"vr_profile: hitch ([\d.]+) ms \([\d.]+ budgets\), \w+: (.*)")

data = {}  # variant -> block -> list of dict
for path in sys.argv[1:]:
    variant = path.replace("\\", "/").split("/")[-1].rsplit(".", 1)[0].split("_")[-1]
    block = None
    cur = None
    inblock = False
    for ln in open(path, errors="replace"):
        m = R_OPEN.search(ln)
        if m:
            inblock = True
            block = m.group(1)
            cur = {"rows": {}, "hitch": (0.0, "")}
            data.setdefault(variant, {}).setdefault(block, []).append(cur)
            continue
        if cur is None:
            continue
        m = R_REPORT.search(ln)
        if m and "frames" not in cur:
            cur.update(frames=int(m.group(1)), apart=float(m.group(2)), worst=float(m.group(4)),
                       missed=int(m.group(5)), hitches=int(m.group(6)))
            continue
        if "QR E " in ln:
            inblock = False
        m = R_HITCH.search(ln)
        if m and not inblock:
            continue
        if m and float(m.group(1)) > cur["hitch"][0]:
            cur["hitch"] = (float(m.group(1)), m.group(2).strip()[:90])
            continue
        m = R_ROW.search(ln)
        if m and "frames" in cur:
            name = m.group(1).strip()
            if name not in cur["rows"]:
                cur["rows"][name] = (float(m.group(2)), float(m.group(3)))


def mm(v, fmt="%.2f"):
    v = [x for x in v if x is not None]
    return "-" if not v else (fmt + " / " + fmt) % (statistics.median(v), max(v))


def row(r, name, i):
    return r["rows"].get(name, (None, None))[i]


print("== ordinary play, no carve (median / max over the launches)")
print("%-4s %-13s %2s %-15s %-15s %-9s %-9s %-15s %-15s %-15s" % (
    "var", "block", "n", "ms apart", "worst frame", "missed", "hitches", "frame cpu max", "main work avg", "sound max"))
for variant in sorted(data):
    for block, runs in data[variant].items():
        if not block.endswith("_play"):
            continue
        runs = [r for r in runs if "frames" in r]
        work = [row(r, "frame", 0) - row(r, "waiting", 0) for r in runs if row(r, "frame", 0) is not None and row(r, "waiting", 0) is not None]
        print("%-4s %-13s %2d %-15s %-15s %-9s %-9s %-15s %-15s %-15s" % (
            variant, block, len(runs), mm([r["apart"] for r in runs]), mm([r["worst"] for r in runs]),
            mm([r["missed"] for r in runs], "%d"), mm([r["hitches"] for r in runs], "%d"),
            mm([row(r, "frame", 1) for r in runs]), mm(work), mm([row(r, "sound", 1) for r in runs])))

print()
print("== first use: a blast block's profile rows, cpu max (median / max over the launches)")
print("%-4s %-17s %2s %-15s %-15s %-15s %-15s %-15s" % ("var", "block", "n", "carved world", "world", "render", "frame", "worst hitch"))
for variant in sorted(data):
    for block, runs in data[variant].items():
        if block.endswith("_play") or block.endswith("_idle"):
            continue
        runs = [r for r in runs if "frames" in r]
        print("%-4s %-17s %2d %-15s %-15s %-15s %-15s %-15s" % (
            variant, block, len(runs), mm([row(r, "carved world", 1) for r in runs]), mm([row(r, "world", 1) for r in runs]),
            mm([row(r, "render", 1) for r in runs]), mm([row(r, "frame", 1) for r in runs]),
            mm([r["hitch"][0] for r in runs], "%.1f")))
print()
print("== the worst hitch line of the first crater and of its repeat, per launch")
for variant in sorted(data):
    for block in ("geomod_on", "vrstart_grenade", "vrstart_grenade2"):
        for r in data[variant].get(block, []):
            if r["hitch"][0] > 0:
                print("%-4s %-17s %5.1f ms: %s" % (variant, block, r["hitch"][0], r["hitch"][1]))
