#!/usr/bin/env python3
"""quest_ab.py -- two APKs in turns on the Quest 3, at a fixed render scale (DESIGN.md section 10, "How it is measured").

  python quest_ab.py run --label L --apk gl=<a.apk> --apk vk=<b.apk> [--launches 3] [--scenes hub,fight,magna] [--holder NAME]
  python quest_ab.py run --label L_noise --apk gl=<a.apk> --apk twin=<a.apk>      the noise: one APK against itself
  python quest_ab.py report --label L [--noise L_noise]                           the table and the verdict (ab_numbers.py)

Build the APKs with QVR_ANDROID_TESTS=1 (Android/release_apk.sh build): a release without the game's tests has no
vr_test_monsters and no vr_limb_test, and its fights stay empty.

A launch plays each scene, freezes it (`pause`) and measures 3 blocks of 360 frames: hub (vrstart, scale 0.80), fight (e1m1,
one of six grunts coming apart close up, stopped 40 frames after the blow, 0.55), magna (Arcane Dimensions' ad_magna, every monster woken, 0.55); the graphics are the Quest
preset's (Misc/quakevr/bench/quest_preset_quest3_72.cfg, --preset) with the scale held. The numbers are the game's perf
recorder's (a CSV of every frame: GPU from the first to the last timestamp, CPU busy, draws) and the runtime's own GPU time
(VrApi's App=, a line a second). The headset lowers the GPU's clock when a scene has room: two GPU times compare only at the
same "GPU MHz" (640 is the top one; the fight's went between 456 and 640). A picture of each scene is kept: look at it before believing a number.

The headset is shared: the lock (qvr-kit/scratch/quest_lock.sh) is taken for a visit of at most --minutes 10 and given back
between visits; a visit puts back the APK that it found (kept in the label's folder). A run that stopped goes on where it
was: the launches already there are not made again. Nothing is saved in the player's config (-noconfigwrite)."""
import argparse
import csv
import hashlib
import json
import os
import queue
import re
import statistics
import subprocess
import sys
import threading
import time

import ab_numbers

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from qvrtest import KIT  # noqa: E402

sys.path.insert(0, KIT + "/scratch")
import quest_smoke as q  # noqa: E402  (adb, the package, its data folder, whether the headset can be used)

BASH = "C:/Program Files/Git/bin/bash.exe"
BENCH = os.path.normpath(HERE + "/../bench")
EXPORT = f"/sdcard/Android/data/{q.P}/files/export"
BLOCKS, FRAMES = 3, 360
LAUNCH_LIMIT = 330  # seconds: a first start compiles its shaders for up to 75, a launch then plays for about 100
SEED = "sv_random_seed 7;vr_particle_seed 7;vr_map_seed 7;vr_bench_seed 7"
# Every frame the same game time, or a fight ends differently in every launch (as qvrbench.py on the PC); no tint and no kick
# of the view from a wound: what is measured is the same picture.
STILL = "vr_fixed_frames 1;vr_fixed_frames_rate 72;gl_polyblend 0;v_kicktime 0;con_notifytime 0;developer 1;sv_autosave 0;vr_tips 0"
# Distances below 0: `ahead` is the player's body, which a headset lying there has the other way round than the posed head
# (vr_debug_head_pose). With the plain ones the six stood behind the view, and an empty hall was measured.
GRUNTS = ((56, -30), (56, 30), (64, 0), (80, -55), (80, 55), (90, 0))
FIGHT = ("setpos 1312 1150 -240 0 270 0;wait60;" + ";".join(f"vr_physics_spawn monster_army {-ahead} {-left}" for ahead, left in GRUNTS)
         + ";wait30;vr_limb_test 10;wait40")
SCENES = {  # name: (scale, before the map, map, after it)
    "hub": (0.80, "", "vrstart", "wait30"),
    "fight": (0.55, "", "e1m1", FIGHT),
    "magna": (0.55, "vr_campaign_native ad;skill 2;wait200;", "ad_magna", "vr_test_monsters 4;wait30;vr_test_monsters 2;wait200"),
}


def script(scenes, preset):
    s = ["vr_debug_head_pose 1;vr_debug_hands_front 1;" + STILL]
    s += [l.split("//")[0].strip() for l in open(preset, encoding="utf-8") if l.split("//")[0].strip()]
    s.append("wait30;vr_dynres 0;vr_perf_record 1;wait10")
    for name in scenes:
        scale, before, level, after = SCENES[name]
        s.append(f"{SEED};vr_render_scale {scale};{before}map {level};wait240;god 1;notarget 1;vr_ao_finish;{after};vr_ao_finish;pause;wait180")
        for k in range(BLOCKS):
            s.append(f"echo QAB PART {name};vr_perf_mark {name}_{k};wait{FRAMES};vr_perf_mark x;echo QAB REST;wait20")
        s.append(f"echo QAB SHOT {name};wait150")
    s.append("vr_perf_record 0;wait10;vr_android_export perf;vr_android_share export;wait10;echo QAB END")
    out = []
    for c in ";".join(s).split(";"):
        out += ["wait"] * int(c[4:]) if re.fullmatch(r"wait\d+", c) else [c]
    return "\n".join(out) + "\n"


def lock(what, holder, minutes=""):
    r = subprocess.run([BASH, KIT + "/scratch/quest_lock.sh", what, holder, *([str(minutes)] if minutes else [])],
                       capture_output=True, text=True, errors="replace", stdin=subprocess.DEVNULL)
    return r.returncode, r.stdout.strip()


def installed():
    """The installed APK's path on the headset and its md5."""
    path = q.sh("pm path " + q.P).split("package:")[-1].strip().splitlines()[0]
    return path, q.sh("md5sum " + path).split()[0]


def md5(path):
    h = hashlib.md5()
    with open(path, "rb") as f:
        for part in iter(lambda: f.read(1 << 22), b""):
            h.update(part)
    return h.hexdigest()


def install(path):
    """`install -r`: the game's data stays."""
    if installed()[1] == md5(path):
        return
    out = q.adb("install", "-r", path, timeout=240)
    if "Success" not in out:
        raise RuntimeError(f"install {path}: {out[-300:]}")
    print(f"  installed {path}", flush=True)


def battery():
    d = q.sh("dumpsys battery")
    v = {k: (re.search(k + r": (\S+)", d) or [0, "?"])[1] for k in ("level", "temperature", "AC powered", "USB powered", "status")}
    return (f"battery {v['level']}%, {float(v['temperature']) / 10 if v['temperature'].isdigit() else 0:.1f} C, "
            f"charger {'AC' if v['AC powered'] == 'true' else 'USB' if v['USB powered'] == 'true' else 'none'}, status {v['status']}")


def play(out, scenes, preset):
    """One launch with the scenes: the log and pictures in `out`. True: ran to its end."""
    with open(out + "/qab.cfg", "w", newline="\n") as f:
        f.write(script(scenes, preset))
    q.adb("push", out + "/qab.cfg", "/data/local/tmp/qab.cfg")
    q.sh(f"mv -f /data/local/tmp/qab.cfg {q.DEV}/qab.cfg && chmod 666 {q.DEV}/qab.cfg")
    q.sh("input keyevent KEYCODE_WAKEUP")
    q.sh("am broadcast -a com.oculus.vrpowermanager.prox_close")  # (an unworn headset sleeps otherwise)
    q.sh("am force-stop " + q.P)
    q.adb("logcat", "-c")
    q.sh(f"am start -n {q.P}/.QuakeVRActivity --es args '-noconfigwrite -unattended +exec qab.cfg'")
    p = subprocess.Popen([q.ADB, "-s", q.SERIAL, "logcat", "-v", "time", "-s", "QuakeVR:*", "DEBUG:*", "libc:*", "VrApi:I"],
                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL, env=q.ENV, text=True, errors="replace")
    lines = queue.Queue()

    def reader():
        with open(out + "/qab.log", "w", encoding="utf-8", newline="\n") as log:
            for l in p.stdout:
                log.write(l)
                lines.put(l)
        lines.put(None)
    threading.Thread(target=reader, daemon=True).start()
    start, wake, result = time.time(), 0.0, "TIME LIMIT"
    while time.time() - start < LAUNCH_LIMIT:
        if time.time() - wake > 3:
            wake = time.time()
            q.sh("input keyevent KEYCODE_WAKEUP")
        try:
            l = lines.get(timeout=1)
        except queue.Empty:
            continue
        if l is None:
            result = "LOG ENDED"
            break
        m = re.search(r"\): QAB SHOT (\S+)", l)
        if m:
            png = subprocess.run([q.ADB, "-s", q.SERIAL, "exec-out", "screencap", "-p"], capture_output=True, env=q.ENV, timeout=60, stdin=subprocess.DEVNULL).stdout
            with open(f"{out}/{m[1]}.png", "wb") as f:
                f.write(png)
        if re.search(r"\): QAB END", l):
            result = "OK"
            break
        if re.search(r"Host_Error|Fatal signal|Abort message", l):
            result = "CRASH " + l.strip()[:200]
            break
    p.terminate()
    q.sh("am force-stop " + q.P)
    print(f"  {os.path.basename(out)}: {result} ({time.time() - start:.0f} s)", flush=True)
    return result == "OK"


def fetch(out):
    """The launch's CSV from the headset."""
    log = open(out + "/qab.log", encoding="utf-8", errors="replace").read()
    m = re.search(r"vr_perf_record: recording to \S*/(perf_\S+\.csv)", log)
    if not m:
        return False
    for at in (f"{EXPORT}/{m[1]}", f"{EXPORT}/perf/{m[1]}"):
        q.adb("pull", at, out + "/perf.csv")
        if os.path.exists(out + "/perf.csv"):
            return True
    return False


def quantile(v, p):
    v = sorted(v)
    return v[min(len(v) - 1, int(p * len(v)))] if v else 0.0


def measure(out, scenes):
    """numbers.json of a launch: per scene the figures of its blocks (each figure the median of the blocks')."""
    blocks, name = {}, None
    with open(out + "/perf.csv", encoding="utf-8", errors="replace") as f:
        rows = csv.reader(l for l in f if not l.startswith("#"))
        cols = {c: i for i, c in enumerate(next(rows))}
        for r in rows:
            if len(r) < len(cols) - 1:
                continue
            event = ",".join(r[cols["events"]:]) if r[cols["ev_mark_n"]] else ""
            m = re.search(r"\b((?:%s)_\d|x)\b" % "|".join(scenes), event)
            if m:
                name = None if m[1] == "x" else m[1]
                continue  # (the mark's own frame belongs to neither side)
            if name:
                blocks.setdefault(name, []).append(r)
    runtime, clocks, mhz, temps, pid, scene = {}, {}, {}, {}, None, None
    for l in open(out + "/qab.log", encoding="utf-8", errors="replace"):
        m = re.search(r"I/QuakeVR\s*\(\s*(\d+)\)", l)
        pid = m[1] if m else pid
        m = re.search(r"QAB (PART (\S+)|REST)", l)
        if m:
            scene = m[2]
        m = re.search(r"VrApi\s*\(\s*(\d+)\): FPS=", l)
        if m and scene and m[1] == pid:
            runtime.setdefault(scene, []).append(float(re.search(r"App=([\d.]+)", l)[1]))
            c = re.search(r"CPU4/GPU=(\S+?),(\d+)/(\d+)MHz", l)
            clocks.setdefault(scene, set()).add(f"{c[1]} {c[3]} MHz" if c else "?")
            if c:
                mhz.setdefault(scene, []).append(float(c[3]))
            temps.setdefault(scene, []).append(float((re.search(r"Temp=([\d.]+)C", l) or [0, "0"])[1]))
    res = {}
    for s in scenes:
        per = {}
        for k in range(BLOCKS):
            rows = blocks.get(f"{s}_{k}", [])
            if len(rows) < FRAMES * 0.8:
                raise RuntimeError(f"{out}: {s} block {k}: {len(rows)} frames")
            of = lambda c: [float(r[cols[c]]) for r in rows if r[cols[c]]]  # noqa: E731
            for metric, col, p in (("GPU p50", "gpu_span", 0.5), ("GPU p99", "gpu_span", 0.99), ("CPU p50", "busy", 0.5), ("CPU p99", "busy", 0.99),
                                   ("frame p50", "period", 0.5), ("draws", "draws", 0.5)):
                per.setdefault(metric, []).append(quantile(of(col), p))
        res[s] = {m: round(statistics.median(v), 3) for m, v in per.items()}
        if runtime.get(s):
            res[s]["runtime GPU"] = round(statistics.median(runtime[s]), 3)
        if mhz.get(s):
            res[s]["GPU MHz"] = round(statistics.median(mhz[s]))
        res[s]["note"] = f"GPU level and clock {' / '.join(sorted(clocks.get(s, [])))}, {max(temps.get(s, [0])):.0f} C"
    with open(out + "/numbers.json", "w") as f:
        json.dump(res, f, indent=1)
    return res


def run(a):
    root = f"{KIT}/benchresults/{a.label}"
    os.makedirs(root, exist_ok=True)
    apks = dict(x.split("=", 1) for x in a.apk)
    names, scenes = list(apks), a.scenes.split(",")
    for n, path in apks.items():
        if not os.path.exists(path):
            sys.exit(f"no APK {path}")
    with open(root + "/apks.json", "w") as f:
        json.dump({n: {"path": p, "md5": md5(p)} for n, p in apks.items()} | {"_order": names, "_launches": a.launches, "_scenes": scenes}, f, indent=1)
    todo = [(k, n) for k, n in ab_numbers.turns(names, a.launches) if not os.path.exists(f"{root}/{k}_{n}/numbers.json")]
    longest, waited, failed = 240.0, time.time(), 0
    while todo and failed < 2:
        code, said = lock("acquire", a.holder, a.minutes)
        if code:
            if time.time() - waited > a.wait * 60:
                print(f"NOT RUN: the headset was not free for {a.wait} minutes ({said})")
                return 4
            time.sleep(30)
            continue
        visit, was = time.time(), None
        try:
            why = q.usable()
            if why:
                print(f"NOT RUN ({why})")
                return 4
            path, was = installed()
            keep = f"{root}/found_{was}.apk"
            known = {md5(p) for p in apks.values()}
            if was not in known and not os.path.exists(keep):
                q.adb("pull", path, keep, timeout=240)
            print(f"visit: {battery()}; found on it: {was}{' (one of ours)' if was in known else ''}", flush=True)
            while todo and time.time() - visit + longest + 40 < a.minutes * 60:
                k, n = todo[0]
                t0, out = time.time(), f"{root}/{k}_{n}"
                os.makedirs(out, exist_ok=True)
                install(apks[n])
                state = battery()
                ok = play(out, scenes, a.preset) and fetch(out)
                if ok:
                    res = measure(out, scenes)
                    for s, v in res.items():
                        print(f"    {s:6} GPU {v['GPU p50']:.2f} / {v['GPU p99']:.2f}  CPU {v['CPU p50']:.2f} / {v['CPU p99']:.2f}  "
                              f"runtime's GPU {v.get('runtime GPU', 0):.2f}  {v['note']}", flush=True)
                    with open(out + "/state.txt", "w") as f:
                        f.write(f"{time.strftime('%Y-%m-%d %H:%M')} {state} -> {battery()}\n")
                    todo.pop(0)
                    failed = 0
                else:
                    failed += 1
                    if failed == 2:
                        break
                longest = max(120.0, time.time() - t0) if longest == 240.0 else max(longest, time.time() - t0)
        finally:
            q.sh("am force-stop " + q.P)
            keep = f"{root}/found_{was}.apk"
            if was and installed()[1] != was:
                back = keep if os.path.exists(keep) else next((p for p in apks.values() if md5(p) == was), None)
                if back:
                    install(back)
            print(f"visit over after {time.time() - visit:.0f} s; on the headset: {installed()[1]}", flush=True)
            q.sh("am broadcast -a com.oculus.vrpowermanager.automation_disable")
            print("  " + lock("release", a.holder)[1], flush=True)
        waited = time.time()
        if todo and failed < 2:
            time.sleep(60)  # (whoever else waits for the headset gets it)
    print(f"{'STOPPED: two launches failed in a row' if failed >= 2 else 'QUEST_AB DONE'}: {root}")
    return 1 if failed >= 2 else 0


def load(label):
    root = f"{KIT}/benchresults/{label}"
    about = json.load(open(root + "/apks.json"))
    names, numbers, notes, runs = about["_order"], {}, [], 0
    for k in range(1, about["_launches"] + 1):
        if not all(os.path.exists(f"{root}/{k}_{n}/numbers.json") for n in names):
            continue
        runs += 1
        for n in names:
            for s, v in json.load(open(f"{root}/{k}_{n}/numbers.json")).items():
                for m, x in v.items():
                    if m == "note":
                        notes.append(f"{k}_{n} {s}: {x}")
                    else:
                        numbers.setdefault(s, {}).setdefault(m, {}).setdefault(n, []).append(x)
            notes.append(f"{k}_{n}: " + open(f"{root}/{k}_{n}/state.txt").read().strip())
    return about, names, numbers, notes, runs


def report(a):
    about, names, numbers, notes, runs = load(a.label)
    noise = None
    if a.noise:
        _, tn, twins, _, _ = load(a.noise)
        noise = ab_numbers.noise_of(twins, tn[0], tn[1])
    lines, over = ab_numbers.table(numbers, names, noise)
    print("\n".join(lines))
    print(f"\n{runs} launches of each; ms, but for draws. " + "; ".join(f"{n}: md5 {about[n]['md5']}" for n in names))
    if a.notes:
        print("\n".join("- " + n for n in notes))
    if len(names) > 1:
        print(ab_numbers.bar_line(over, runs, about["_launches"]))
    return 0


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run")
    r.add_argument("--label", required=True)
    r.add_argument("--apk", action="append", required=True, help="name=path; one or two")
    r.add_argument("--launches", type=int, default=3)
    r.add_argument("--scenes", default=",".join(SCENES))
    r.add_argument("--preset", default=BENCH + "/quest_preset_quest3_72.cfg")
    r.add_argument("--holder", default="quest_ab")
    r.add_argument("--minutes", type=int, default=10, help="the longest the lock is held at a time")
    r.add_argument("--wait", type=int, default=60, help="minutes to wait for the headset before giving up")
    r.set_defaults(f=run)
    t = sub.add_parser("report")
    t.add_argument("--label", required=True)
    t.add_argument("--noise", help="the label of a run of one APK against itself")
    t.add_argument("--notes", action="store_true", help="each launch's clocks, temperature, battery and charger")
    t.set_defaults(f=report)
    a = p.parse_args()
    return a.f(a)


if __name__ == "__main__":
    sys.exit(main())
