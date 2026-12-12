"""questfinal: the game's warnings and errors in the launches' logs, each once with its count (numbers made #), and the
system's (libc, DEBUG, ActivityManager about the app). Usage: qf_errs.py <log> ..."""
import collections
import re
import sys
pat = re.compile(r"warning|error|fail|couldn't|could not|unable|not found|missing|missed the|invalid|overflow|GL_|leak|unknown command|refused|\bbad\b", re.I)
skip = re.compile(r"missed a refresh|vr_profile|GL error 0x0|settle: \d+ passed, 0 failed")
seen = collections.OrderedDict()
for p in sys.argv[1:]:
    run = p.replace("\\", "/").split("/")[-1][:-4]
    for l in open(p, encoding="utf-8", errors="replace"):
        i = l.find("): ")
        if i < 0:
            continue
        tag = l[19:i].split("(")[0].strip()
        s = l[i + 3:].rstrip()
        if "QuakeVR" in tag and pat.search(s) and not skip.search(s) or tag[:1] in "EF" and "VrApi" not in tag:
            k = tag + " | " + re.sub(r"\d+(\.\d+)?", "#", s)[:170]
            seen.setdefault(k, collections.Counter())[run] += 1
for k, c in seen.items():
    print(sum(c.values()), "in", len(c), "runs:", k)
