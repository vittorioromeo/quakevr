"""questr29: a smoke launch's logcat in a few lines: each verdict (counted), every FAIL line once, the lines named by
the extra regex, the hashes, unknown commands, engine errors, the profile reports' fps. Usage: qr29_smoke_sum.py <log> [regex]"""
import collections
import re
import sys

keep = re.compile(sys.argv[2]) if len(sys.argv) > 2 else None
ver, fails, other = collections.OrderedDict(), collections.OrderedDict(), []
for r in open(sys.argv[1], encoding="utf-8", errors="replace"):
    if "QuakeVR" not in r and not re.search(r"Fatal signal|Abort message|lowmemorykiller", r):
        continue
    i = r.find("): ")
    ln = (r[i + 3:] if i >= 0 else r).strip()
    m = re.match(r"(\w+): (\d+) passed, (\d+) failed", ln)
    if m:
        k = "%s %s/%s" % m.groups()
        ver[k] = ver.get(k, 0) + 1
    elif "FAIL" in ln:
        fails[ln[:170]] = fails.get(ln[:170], 0) + 1
    elif re.search(r"Unknown command|geomodnet_hash|Host_Error|SV_Error|Fatal signal|Abort message|QR T|vr_profile_report:|Loading game|Saving game|Couldn't|ERROR", ln) or (
            keep and keep.search(ln)):
        other.append(ln[:230])
print("verdicts: " + ", ".join("%s%s" % (k, " x%d" % n if n > 1 else "") for k, n in ver.items()))
for k, n in fails.items():
    print("  %s%s" % (k, " x%d" % n if n > 1 else ""))
for ln in other:
    print("  . " + ln)
