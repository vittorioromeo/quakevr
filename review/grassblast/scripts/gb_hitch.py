# grassblast: a hitch file's rows over <ms> (default 8), each row's systems over 0.5 ms and its scopes.
# Usage: gb_hitch.py <hitches csv> [ms]
import csv
import sys

rows = [r for r in csv.reader(open(sys.argv[1], encoding="utf-8", errors="replace")) if r and not r[0].startswith("#")]
head = rows[0]
lim = float(sys.argv[2]) if len(sys.argv) > 2 else 8.0
print("columns:", ",".join(head[:6]), "...", head[-1])
pi = next(i for i, h in enumerate(head) if "period" in h)
for r in rows[1:]:
    try:
        if float(r[pi]) < lim:
            continue
    except ValueError:
        continue
    parts = []
    for h, v in zip(head, r):
        try:
            if h != head[-1] and float(v) >= 0.5 and h not in (head[0],):
                parts.append("%s=%s" % (h, v))
        except ValueError:
            pass
    print(" | ".join(parts)[:420])
    print("    scopes:", r[-1][:300])
