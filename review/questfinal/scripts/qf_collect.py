"""questfinal: a picture run's eyeshots gathered into scratch/qf_shots/<run> with names.txt (shot -> files).
Usage: qf_collect.py pc <run> <log> | quest <run>   (pc: the kit's log of the run and the tree's quakevr/eyeshots)"""
import os
import re
import shutil
import subprocess
import sys

S = "C:/OHWorkspace/qvr-agents/round25/scratch"
ADB = "C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
DEV = "/sdcard/Android/data/com.vittorioromeo.quakevr/files/quakevr"
kind, run = sys.argv[1], sys.argv[2]
log = sys.argv[3] if len(sys.argv) > 3 else "%s/qf_logs/%s.log" % (S, run)
out = "%s/qf_shots/%s" % (S, run)
os.makedirs(out, exist_ok=True)
cur, names, n = None, {}, 0
for l in open(log, encoding="utf-8", errors="replace"):
    m = re.search(r"QF SHOT (\w+)", l)
    if m:
        cur = m.group(1)
    m = re.search(r"Wrote (eyeshots/(\S+_([LR])\.png))", l)
    if m and cur:
        names.setdefault(cur, {})[m.group(3)] = m.group(2)
        dst = out + "/" + m.group(2)
        if kind == "pc":
            src = "C:/OHWorkspace/qvr-agents/round25/quakevr/" + m.group(1)
            if os.path.isfile(src):
                shutil.copyfile(src, dst)
        else:
            subprocess.run([ADB, "-s", "2G0YC1ZF7L01NQ", "pull", DEV + "/" + m.group(1), dst], capture_output=True)
        n += os.path.isfile(dst)
open(out + "/names.txt", "w", newline="\n").write("".join("%s %s %s\n" % (k, v.get("L", "-"), v.get("R", "-")) for k, v in names.items()))
print("collected", n, "for", len(names), "shots")
