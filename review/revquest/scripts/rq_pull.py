"""revquest: the eyeshots a pix launch's log names (or the xplat dumps), pulled into scratch/rq_shots/<run>. <run>"""
import os
import re
import subprocess
import sys
ADB = "C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
DEV = "/sdcard/Android/data/com.vittorioromeo.quakevr/files/quakevr"
S = "C:/OHWorkspace/qvr-agents/round25/scratch"
run = sys.argv[1]
out = "%s/rq_shots/%s" % (S, run)
os.makedirs(out, exist_ok=True)
log = open("%s/rq_logs/%s.log" % (S, run), encoding="utf-8", errors="replace").read()
names = ["eyeshots/" + n for n in re.findall(r"Wrote eyeshots/(\S+\.png)", log)]
names += ["xplat_%s.txt" % n for n in re.findall(r"files/quakevr/xplat_(\w+)\.txt", log)]
n = 0
for f in dict.fromkeys(names):
    r = subprocess.run([ADB, "-s", "2G0YC1ZF7L01NQ", "pull", "%s/%s" % (DEV, f), out + "/" + os.path.basename(f)], capture_output=True, text=True)
    n += r.returncode == 0
print("pulled %d of %d for %s" % (n, len(dict.fromkeys(names)), run))
