#!/usr/bin/env python3
"""make_profile.py -- the Quest release's profile made again: Android/quakevr.profdata (docs/vr-port/ANDROID_RELEASE.md, "The profile").

  QVR_ANDROID_PROFILE=generate QVR_ANDROID_TESTS=1 Android/release_apk.sh build build-android-release/counting
  python Android/make_profile.py build-android-release/counting/apk/QuakeVR.apk [--keep <folder>]

Installs that counting APK over the game (adb install -r: saves and settings stay), runs the scenes below unattended, each in its own
launch, pulls their counts, takes them off the headset and merges them: the play counts 10 times the loads (a load's long loops would
else make the fights look rarely run). The headset: connected, awake or asleep, not in use, the game's data on it (the AD maps too).
The counting APK stays installed: put the release back after. ANDROID_NDK_HOME (or QVR_ANDROID_DEV_DIR's, default F:/QuakeVRDev) for
llvm-profdata, ADB for adb (default: the one on the path)."""
import argparse
import glob
import os
import re
import subprocess
import sys
import tempfile
import time
import uuid

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = HERE + "/quakevr.profdata"
APP = "com.vittorioromeo.quakevr"
FILES = "/sdcard/Android/data/%s/files" % APP
ADB = os.environ.get("ADB", "adb")
ENV = dict(os.environ, MSYS_NO_PATHCONV="1")
MINUTES = 15  # a scene's most

# The hub's two views; a fight in e1m1 and in three of AD's largest maps, every monster awake, each weapon fired.
SETUP = "vr_preset_revert_fps 0;vr_standalone_preset 0;vr_debug_head_pose 1;vr_debug_hands_front 1;skill 2"
SHOTS = "impulse 9;wait10;" + "".join("impulse %d;wait20;+attack;wait30;-attack;wait5;" % w for w in range(2, 9))
FIGHT = ("god 1;notarget 1;wait150;notarget 0;vr_test_monsters 4;wait30;vr_test_monsters 2;wait300;" + SHOTS + "wait60")
AD = "vr_campaign_native ad;wait200;"
SCENES = [
    ("hub", "", "vrstart", "setpos -1400 -900 40 0 90 0;wait200;setpos -769 -164 152 0 15 0;wait200"),
    ("e1m1", "", "e1m1", FIGHT),
    ("magna", AD, "ad_magna", FIGHT),
    ("sepulcher", AD, "ad_sepulcher", FIGHT),
    ("tears", AD, "ad_tears", FIGHT),
]


def adb(*a, timeout=300, required=True):
    r = subprocess.run([ADB, *a], capture_output=True, text=True, errors="replace", env=ENV, timeout=timeout, stdin=subprocess.DEVNULL)
    if required:
        r.check_returncode()
    return (r.stdout + r.stderr).strip()


def script(name, before, level, play):
    s = ("%s;%svr_android_profile start;map %s;wait200;vr_android_profile write %s_load;vr_android_profile start;%s;"
         "vr_android_profile write %s_play;vr_android_share export;wait20;echo PROFILE DONE") % (SETUP, before, level, name, play, name)
    lines = []
    for c in s.split(";"):
        m = re.fullmatch(r"wait(\d+)", c)
        lines += ["wait"] * int(m.group(1)) if m else [c]
    return "\n".join(lines) + "\n"


def run(name, before, level, play, keep):
    """The scene in its own launch; its two files of counts, or None."""
    # Both the device and --keep can contain files left by interrupted runs.
    generation = name + "_" + uuid.uuid4().hex
    text = script(generation, before, level, play)
    local = os.path.join(keep, "profile.cfg")
    with open(local, "w", newline="\n") as f:
        f.write(text)
    adb("push", local, "/data/local/tmp/qvr_profile.cfg")
    adb("shell", "mv -f /data/local/tmp/qvr_profile.cfg %s/quakevr/qvr_profile.cfg && chmod 666 %s/quakevr/qvr_profile.cfg" % (FILES, FILES))
    adb("shell", "am force-stop " + APP)
    adb("logcat", "-c")
    adb("shell", "input keyevent KEYCODE_WAKEUP", required=False)
    adb("shell", "am start -n %s/.QuakeVRActivity --es args '-noconfigwrite -unattended +exec qvr_profile.cfg'" % APP)
    end = time.time() + MINUTES * 60
    while "PROFILE DONE" not in (log := adb("logcat", "-d", "-s", "QuakeVR:*")):
        if time.time() > end:
            print("%s: not done in %d minutes" % (name, MINUTES))
            return None
        time.sleep(5)
    adb("shell", "am force-stop " + APP)
    parts = ("load", "play")
    names = [f"{generation}_{part}.profraw" for part in parts]
    for f in names:
        if not any("vr_android_profile: " in line and line.rstrip().endswith(f"/export/{f} written")
                   for line in log.splitlines()):
            print(f"{name}: no successful profile write for {f}")
            return None

    # Publish both counts in one rename on the same filesystem.
    dest = os.path.join(keep, generation)
    files = []
    with tempfile.TemporaryDirectory(dir=keep) as staging:
        pair = os.path.join(staging, "pair")
        os.mkdir(pair)
        for part, f in zip(parts, names):
            leaf = f"{name}_{part}.profraw"
            staged = os.path.join(pair, leaf)
            adb("pull", f"{FILES}/export/{f}", staged)
            if not os.path.isfile(staged) or not os.path.getsize(staged):
                print("%s: no counts (is it the counting APK?)" % name)
                return None
            files.append(os.path.join(dest, leaf))
        os.replace(pair, dest)
    for f in names:
        adb("shell", f"rm -f {FILES}/export/{f}", required=False)
    print("%s: counted" % name, flush=True)
    return files


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("apk")
    ap.add_argument("--keep", help="raw counts, one subdirectory per successful scene run (default: temporary)")
    a = ap.parse_args()
    ndk = os.environ.get("ANDROID_NDK_HOME") or max(glob.glob(os.environ.get("QVR_ANDROID_DEV_DIR", "F:/QuakeVRDev") + "/android-sdk/ndk/*"), default="")
    tool = glob.glob(ndk + "/toolchains/llvm/prebuilt/*/bin/llvm-profdata*")
    if not tool:
        sys.exit("make_profile: no llvm-profdata (ANDROID_NDK_HOME)")
    keep = os.path.abspath(a.keep) if a.keep else tempfile.mkdtemp(prefix="qvr_profile_")
    os.makedirs(keep, exist_ok=True)
    said = adb("install", "-r", a.apk)
    if "Success" not in said:
        sys.exit("make_profile: not installed: " + said)
    counts = []
    adb("shell", "am broadcast -a com.oculus.vrpowermanager.prox_close")
    try:
        for name, before, level, play in SCENES:
            files = run(name, before, level, play, keep)
            if not files:
                sys.exit("make_profile: %s failed: the profile is as it was" % name)
            counts += ["-weighted-input=1," + files[0], "-weighted-input=10," + files[1]]
    finally:
        adb("shell", "am force-stop " + APP, required=False)
        adb("shell", "rm -f %s/quakevr/qvr_profile.cfg" % FILES, required=False)
        adb("shell", "am broadcast -a com.oculus.vrpowermanager.automation_disable", required=False)
    subprocess.run([tool[0], "merge", "--sparse", *counts, "-o", OUT], check=True, stdin=subprocess.DEVNULL)
    print("make_profile: %s, %.1f MB (counts in %s)" % (OUT, os.path.getsize(OUT) / 1e6, keep))


if __name__ == "__main__":
    main()
