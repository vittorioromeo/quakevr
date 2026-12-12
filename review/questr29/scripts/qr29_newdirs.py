"""questr29: the tree's quakevr/ folders the headset does not have at all (quest_data_sync.py's plan skips a file
whose folder is not on the headset: the drill's sounds, sound/vr/ambient, sound/vr/amb were never pushed).
  list   the missing folders and their tracked files' count
  push   each missing folder's tracked files pushed (/data/local/tmp/qr29_new/<n>, then mv into place); the folders
         made are written to F:/QVR-Work/questr29/newdirs.txt (top-most new folder of each)
  park   every folder of newdirs.txt moved to /data/local/tmp/questr29_parked/newdirs/ (the headset as before)
Usage: qr29_newdirs.py list|push|park"""
import os
import subprocess
import sys

ADB = "C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
T = "C:/OHWorkspace/qvr-agents/docroll"
DEV = "/sdcard/Android/data/com.vittorioromeo.quakevr/files"
REC = "F:/QVR-Work/questr29/newdirs.txt"
PARK = "/data/local/tmp/questr29_parked/newdirs"
ENV = dict(os.environ, MSYS_NO_PATHCONV="1")


def sh(cmd):
    return subprocess.run([ADB, "shell", cmd], capture_output=True, text=True, env=ENV).stdout.replace("\r", "")


def missing():
    rels = subprocess.run(["git", "-C", T, "ls-files", "quakevr"], capture_output=True, text=True).stdout.split("\n")
    have = set(l[len(DEV) + 1:] for l in sh("find %s/quakevr -type d" % DEV).split("\n") if l.startswith(DEV + "/"))
    by = {}
    for r in rels:
        d = os.path.dirname(r)
        if r and d not in have:
            by.setdefault(d, []).append(r)
    return by, have


def top_new(d, have):
    """The top-most folder of d that the headset lacks."""
    parts = d.split("/")
    for i in range(1, len(parts) + 1):
        if "/".join(parts[:i]) not in have:
            return "/".join(parts[:i])
    return d


def main():
    what = sys.argv[1]
    if what == "park":
        sh("mkdir -p %s" % PARK)
        for i, d in enumerate(l.strip() for l in open(REC) if l.strip()):
            out = sh("[ -d '%s/%s' ] && mv '%s/%s' '%s/%d_%s' && echo parked" % (DEV, d, DEV, d, PARK, i, os.path.basename(d)))
            print(d, out.strip() or "NOT THERE")
        return
    by, have = missing()
    for d in sorted(by):
        print("%4d  %s" % (len(by[d]), d))
    print("%d folders, %d files" % (len(by), sum(len(v) for v in by.values())))
    if what != "push":
        return
    by = {d: v for d, v in by.items() if d.startswith("quakevr/sound/")}  # (the sounds only: the smoke's)
    tops = sorted(set(top_new(d, have) for d in by))
    with open(REC, "w", newline="\n") as f:
        f.write("\n".join(tops) + "\n")
    sh("mkdir -p /data/local/tmp/qr29_new")
    n = bad = 0
    for d in sorted(by):
        sh("mkdir -p '%s/%s'" % (DEV, d))
        for r in by[d]:
            tmp = "/data/local/tmp/qr29_new/f%d" % n
            p = subprocess.run([ADB, "push", os.path.join(T, r), tmp], capture_output=True, text=True, env=ENV)
            out = sh("mv '%s' '%s/%s' && chmod 666 '%s/%s' && echo ok" % (tmp, DEV, r, DEV, r))
            n += 1
            bad += 0 if (p.returncode == 0 and "ok" in out) else 1
    print("pushed %d files, %d failed; new top folders: %s" % (n, bad, ", ".join(tops)))


main()
