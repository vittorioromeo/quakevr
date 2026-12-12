"""cb_ab_table.py <cb_ab.out>: per scenario and number of the carveperf_ lines (which the console wraps: joined here),
the median (range) of A's runs and of B's."""
import re
import statistics
import sys

entries = []  # (build, scenario, text)
build = scene = None
for line in open(sys.argv[1], encoding="utf-8", errors="replace"):
    line = line.rstrip("\r\n")
    m = re.match(r"CBAB (A|B) (\S+)", line)
    if m:
        build, scene = m.groups()
        entries.append(None)
    elif build and line.startswith("carveperf_"):
        entries.append([build, scene, line])
    elif entries and entries[-1]:
        entries[-1][2] += " " + line
runs = {}
for e in entries:
    m = e and re.match(r"(carveperf_\w+) \S+?:? (?:\([^)]*\):? ?)?(.*)", e[2])
    if not m:
        continue
    text = m.group(2)
    if m.group(1) in ("carveperf_steps", "carveperf_pool", "carveperf_worst"):
        for word, num in re.findall(r"([A-Za-z][\w-]*) (\d+(?:\.\d+)?(?:/\d+(?:\.\d+)?)?)", text):
            for k, v in enumerate(num.split("/")):
                runs.setdefault((e[1], m.group(1), word, k), {}).setdefault(e[0], []).append(float(v))
    else:
        for k, (word, v) in enumerate(re.findall(r"([A-Za-z][\w' ]*?) (\d+(?:\.\d+)?)", text)):
            runs.setdefault((e[1], m.group(1), word.strip(), k), {}).setdefault(e[0], []).append(float(v))
for (scene, head, word, k), by in runs.items():
    if len(by) == 2 and max(map(max, by.values())) > 0.0:
        a, b = (("%.4g (%.4g-%.4g) n%d" % (statistics.median(v), min(v), max(v), len(v))) for v in (by["A"], by["B"]))
        print("%-14s %-18s %-20s A %-28s B %s" % (scene, head[10:], "%s.%d" % (word, k), a, b))
