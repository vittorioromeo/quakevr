"""cb_ab_table.py <cb_ab.out>: per scenario and number of the carveperf_ lines, the median (range) of A's runs and B's."""
import re
import statistics
import sys

runs = {}
build = scene = None
for line in open(sys.argv[1], encoding="utf-8", errors="replace"):
    m = re.match(r"CBAB (A|B) (\S+)", line)
    if m:
        build, scene = m.groups()
        continue
    m = re.match(r"(carveperf_\w+) [^:]*: (.*)", line)
    if not m or build is None:
        continue
    head, rest = m.groups()
    for i, (word, num) in enumerate(re.findall(r"([A-Za-z][\w ]*?)?\s*(-?\d+(?:\.\d+)?)", rest)):
        runs.setdefault((scene, head, i, (word or "").strip()), {}).setdefault(build, []).append(float(num))
for (scene, head, i, word), by in runs.items():
    if len(by) == 2:
        show = lambda v: "%.3g (%.3g-%.3g)" % (statistics.median(v), min(v), max(v))
        print("%-14s %-22s %-18s A %-26s B %s" % (scene, head, word or i, show(by["A"]), show(by["B"])))
