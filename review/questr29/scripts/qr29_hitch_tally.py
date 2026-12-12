"""questr29: the frames over 27.8 ms inside the carve blocks, by their top scope (vr_profile's hitch lines), summed
over the launches given: label | frames | top scopes with counts (xr wait frame = the runtime's wait: GPU-bound) |
the longest. Usage: qr29_hitch_tally.py <logcat> [...]"""
import collections
import re
import sys

tal = collections.OrderedDict()
for path in sys.argv[1:]:
    cur, inblock = None, False
    for r in open(path, encoding="utf-8", errors="replace"):
        i = r.find("): ")
        ln = (r[i + 3:] if i >= 0 else r).strip()
        m = re.search(r"QR T (\S+)", ln)
        if m and "echo" not in ln:
            cur, inblock = tal.setdefault(m.group(1), {"n": 0, "top": collections.Counter(), "max": (0.0, ""), "gpu": 0}), True
            continue
        if "carveperf_sum" in ln:
            inblock = False
        m = re.search(r"hitch ([\d.]+) ms \([\d.]+ budgets\), \S+ (.*)", ln)
        if m and inblock and cur is not None and float(m.group(1)) >= 27.8:
            ms = float(m.group(1))
            scopes = re.findall(r"([a-z][a-z0-9 /&-]*?) ([\d.]+)(?:,|$)", m.group(2))
            top = scopes[0][0] if scopes else "?"
            cur["n"] += 1
            cur["top"][top] += 1
            wait = sum(float(v) for k, v in scopes if k == "xr wait frame")
            cur["gpu"] += 1 if wait >= 0.4 * ms else 0
            if ms > cur["max"][0]:
                cur["max"] = (ms, m.group(2)[:80])
for lab, c in tal.items():
    print("%s | %d frames over 27.8 (%d mostly the runtime's wait) | %s | longest %.1f: %s"
          % (lab, c["n"], c["gpu"], ", ".join("%s x%d" % kv for kv in c["top"].most_common(4)), c["max"][0], c["max"][1]))
