"""load_mean.py <typeperf.csv>: the mean machine load (% processor time) of a typeperf log, or "?"."""
import csv
import sys

vals = []
try:
    with open(sys.argv[1], newline="") as f:
        for row in list(csv.reader(f))[1:]:
            try:
                vals.append(float(row[1]))
            except (ValueError, IndexError):
                pass
except OSError:
    pass
print(round(sum(vals) / len(vals)) if vals else "?")
