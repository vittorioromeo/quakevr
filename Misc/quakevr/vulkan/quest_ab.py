#!/usr/bin/env python3
"""quest_ab.py -- two APKs in turns on a Quest (the 3; any other with --serial and --model), at a fixed render scale by default (DESIGN.md section 10).

  python quest_ab.py run --label L --apk gl=<a.apk> --apk vk=<b.apk> [--launches 3] [--scenes hub,fight,magna] [--holder NAME]
  python quest_ab.py run --label L_noise --apk gl=<a.apk> --apk twin=<a.apk>      the noise: one APK against itself
  python quest_ab.py report --label L [--noise L_noise]                           the table and the verdict (ab_numbers.py)

  python quest_ab.py run --label L_play --apk vk=<b.apk> --live --hz 90 --scenes hub,entrance,sepulcher

  python quest_ab.py run --label L_full --apk vk=<b.apk> --launches 1 --live --hz 120 --scale 1 --scenes eone,e1m2,e1m3

--scale requests a fixed render scale even during live play. A different scale or a range of scales is
flagged in the report. Leave it out to use the scene's scale in still tests or dynamic scaling in live tests.
--hz requests native refresh without SpaceWarp. --live runs real time with dynamic resolution, AI active and
the same posed view. Live blocks use 8 times the requested Hz in waits (72 Hz if omitted). At 90 or 120 Hz
--live defaults to the Quest 3 90 Hz graphics preset. Use --preset to override it.
Live play runs with developer logging off. Use --developer to reproduce older timings with diagnostic
messages enabled. A frozen comparison keeps developer logging on. Use a new label when changing modes.
Display Hz uses OpenXR's median predicted period. App fps uses elapsed time across all timed rows.
XR skips count skipped predicted display intervals. Scale is the median over those same rows.
Scenes eone, entrance and sepulcher start e1m1, ad_magna and ad_sepulcher with their ordinary enemies.
For a moving view, use --live --scenes route_e1m1,route_e3m6,route_e4m8. Each scene flies one desktop
benchmark path across three timed parts with AI enabled. This measures rendering, streaming and the simulation
in god mode and noclip. It does not measure walking collisions or real headset motion. For a strict 1x test use
--scale 1. For the new 120 Hz preset pass --preset Misc/quakevr/bench/quest_preset_quest3_120.cfg --hz 120.
The default at 120 Hz still uses the 90 Hz graphics preset for comparison with older runs.
The magna stress scene wakes all the monsters. For a live stress test, run that scene separately.

Build the APKs with QVR_ANDROID_TESTS=1 (Android/release_apk.sh build): a release without the game's tests has no
vr_test_monsters and no vr_limb_test, and its fights stay empty.

By default a launch plays each scene, freezes it (`pause`) and measures 3 blocks of 360 frames: hub (vrstart, scale 0.80), fight (e1m1,
one of six grunts coming apart close up, stopped 40 frames after the blow, 0.55), magna (Arcane Dimensions' ad_magna, every monster woken, 0.55); the graphics are the Quest
preset's (--scenes tears: ad_tears, for its memory) (Misc/quakevr/bench/quest_preset_quest3_72.cfg, --preset) with the scale held. The numbers are the game's perf
recorder's (a CSV of every frame: GPU from the first to the last timestamp, CPU busy, draws) and the runtime's own GPU time
(VrApi's App=, a line a second). Compare GPU times at matching clocks. For developer headsets use --pin to request
CPU level 4 and GPU level 3 for each launch and restore both previous settings afterwards. Sample the kernel's GPU clock
just after each timed block. VrApi reports a requested clock that can differ. Check the readings and the scene pictures.
It is the headset's own screencap, taken after the blocks: the timed runs never need -eyeshots. The process's memory (dumpsys meminfo) is read then too.

The headset is shared: the lock (qvr-kit/scratch/quest_lock.sh) is taken for a visit of at most --minutes 10 and given back
between visits; a visit puts back the APK that it found (kept in the label's folder; one that can't be kept is not replaced);
where there was none, ours stays. At a visit's end: Home in front, asleep. Below 30 % or above 42 C nothing is started. The log
is read for our app's own user id only, never cleared; a picture is taken only while our app is in front. Another headset than
the usual one wants a lock of its own: QUEST_LOCK_FILE in the environment.
Each APK keeps its finished pipelines in a file of its own on the headset (-vkcache, named after the APK): with one file for both,
two APKs with different shader packs would each start cold after the other, and the compiling would run on into the first scenes.
A launch that found no such file, or whose file grew by more than 1 %, has compiled: it is made again, not counted (three times at
most). Files that no run has written for a day are deleted at the start of a visit.
A run that stopped goes on where it was: the launches already there are not made again. Each launch keeps the md5 of its APK,
its scenes and its preset (build.json): a label whose launches had others is refused, another build wants a label of its own. Nothing is saved in the player's config (-noconfigwrite)."""
import argparse
from contextlib import contextmanager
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
import quest_smoke as q  # noqa: E402  (adb, the package, its data folder)

BASH = "C:/Program Files/Git/bin/bash.exe"
BENCH = os.path.normpath(HERE + "/../bench")
EXPORT = f"/sdcard/Android/data/{q.P}/files/export"
BLOCKS, FRAMES = 3, 360
LAUNCH_LIMIT = 480  # seconds: a first start compiles its shaders for up to 75, six routes play for about 250, old recordings are exported for 30
JUDGED = ("GPU p50", "GPU p99", "CPU p50", "CPU p99", "frame p50")
RATES = ("display Hz", "app fps", "XR skips", "scale")
SEED = "sv_random_seed 7;vr_particle_seed 7;vr_map_seed 7;vr_bench_seed 7"
# Every frame the same game time, or a fight ends differently in every launch (as qvrbench.py on the PC); no tint and no kick
# of the view from a wound: what is measured is the same picture.
VIEW = "gl_polyblend 0;v_kicktime 0;con_notifytime 0;sv_autosave 0;vr_tips 0"
# Fix the placement yaw independently of the player's body, which can turn between
# launches even with the headset on the desk. In e1m1 the posed view faces -Y.
# Both benchmark builds need the yaw argument and vr_debug_head_pose 2.
GRUNTS = ((56, -30), (56, 30), (64, 0), (80, -55), (80, 55), (90, 0))
FIGHT = ("setpos 1312 1150 -240 0 270 0;wait60;" + ";".join(f"vr_physics_spawn monster_army {ahead} {left} 0 270 yaw" for ahead, left in GRUNTS)
         + ";wait30;vr_limb_test 10;wait40")
SCENES = {  # name: (scale, before the map, map, after it)
    "hub": (0.80, "", "vrstart", "setpos -1200 -1310 48 0 90 0;wait30"),
    "fight": (0.55, "", "e1m1", FIGHT),
    "magna": (0.55, "vr_campaign_native ad;skill 2;wait200;", "ad_magna", "vr_test_monsters 4;wait30;vr_test_monsters 2;wait200"),
    "tears": (0.55, "vr_campaign_native ad;skill 2;wait200;", "ad_tears", "wait200"),
    "eone": (0.75, "skill 1;", "e1m1", "wait60"),
    "entrance": (0.55, "vr_campaign_native ad;skill 2;wait200;", "ad_magna", "wait180"),
    "sepulcher": (0.55, "vr_campaign_native ad;skill 2;wait200;", "ad_sepulcher", "wait180"),
}
# All 30 episode entrances, including secret levels. Keep eone as a valid label for older results.
for episode, levels in enumerate((8, 7, 7, 8), 1):
    for number in range(1, levels + 1):
        level = f"e{episode}m{number}"
        SCENES[level] = (0.75, "skill 1;", level, "wait60")
ROUTES = {"route_" + level: SCENES[level] for level in SCENES if re.fullmatch(r"e[1-4]m[1-8]", level)}
ROUTES.update(route_ad_tears=SCENES["tears"], route_ad_sepulcher=SCENES["sepulcher"])
SCENES.update(ROUTES)
DEFAULT_SCENES = "hub,fight,magna"


def route_blocks(level, frames):
    # Reuse the desktop flight's positions and turns. Spread one traversal over the timed wait commands,
    # including both endpoints. A wait advances the command stream, which can run slower than the display.
    from bench import qvrbench
    flight = qvrbench.scenarios()["fly_" + level]
    poses = [s for s in flight.body(0) if s.startswith("setpos ")]
    if len(poses) < 2:
        raise ValueError(f"{level}: missing camera route")
    total = BLOCKS * frames
    return [";".join(poses[i * (len(poses) - 1) // (total - 1)] + ";wait" for i in range(k * frames, (k + 1) * frames))
            for k in range(BLOCKS)]



def block_frames(live=False, hz=None):
    return 8 * (hz or 72) if live else FRAMES


def script(scenes, preset, *, live=False, hz=None, scale=None, developer=None):
    dynamic = live and scale is None
    # Some mods print the same invalid model frames tens of thousands of times in a minute.
    # Preserve the frozen benchmark and allow live runs to reproduce older diagnostic captures.
    if developer is None:
        developer = not live
    clock = "vr_fixed_frames 0" if live else "vr_fixed_frames 1;vr_fixed_frames_rate 72"
    s = ["vr_debug_head_pose 2;vr_debug_hands_front 1", clock, VIEW, f"developer {int(developer)}"]
    # A cold pipeline cache can trip the preset safeguard during loading, even
    # before the first timed block. Keep the requested settings for this launch.
    s.append("vr_preset_revert_fps 0")
    with open(preset, encoding="utf-8") as f:
        for line in f:
            for cmd in line.partition("//")[0].strip().split(";"):
                if cmd and not ((live or scale is not None) and cmd.strip().startswith(("vr_render_scale ", "vr_dynres "))):
                    s.append(cmd)
    if live or scale is not None:
        s.append(f"vr_dynres {int(dynamic)}")
    if live or hz:
        s.append("vr_xr_spacewarp 0")
    if hz:
        s.append(f"vr_xr_refresh_rate {hz}")
    # Live controller positions are posed by debugPose. The runtime's body
    # joints can still move the avatar's arms independently, even on a desk.
    s.append(f"wait30;vr_dynres {int(dynamic)};vr_bodytrack 0;vr_perf_record 1;wait10")
    frames = block_frames(live, hz)
    for name in scenes:
        default, before, level, after = SCENES[name]
        if name in ROUTES and not live:
            raise ValueError("camera routes require --live")
        blocks = route_blocks(level, frames) if name in ROUTES else [f"wait{frames}"] * BLOCKS
        fixed = "" if dynamic else f"vr_render_scale {default if scale is None else scale};"
        pause = "" if live else "pause;"
        s.append(f"{SEED};{fixed}{before}map {level};wait240;god 1;notarget {int(not live)};vr_ao_finish;{after};vr_ao_finish;{pause}wait180")
        for k in range(BLOCKS):
            s.append(f"echo QAB PART {name};vr_perf_mark {name}_{k};{blocks[k]};vr_perf_mark x;echo QAB REST;wait20")
        s.append(f"vr_bench_statehash;echo QAB SHOT {name};wait150")
    s.append("vr_perf_record 0;wait10;vr_android_export perf;vr_android_share export;wait10;echo QAB END")
    out = []
    for c in ";".join(s).split(";"):
        out += ["wait"] * int(c[4:]) if re.fullmatch(r"wait\d+", c) else [c]
    return "\n".join(out) + "\n"


def front():
    """The line of the activity in front (that one alone leaves the headset)."""
    return q.sh("dumpsys activity activities | grep -m1 ResumedActivity")


def usable(model):
    """Why the headset can't be measured now; "": it can."""
    said = q.sh("getprop ro.product.model")
    if said != model:
        return f"the headset says {said!r}, not {model!r} (--model)"
    top = front()
    if top and not any(o in top for o in q.OURS):
        return "another app is in front: " + top
    if q.sh("dumpsys activity activities | grep -m1 'Hist .*USBDebuggingAlertActivity'"):
        return "its prompt \"Allow USB debugging\" waits for an answer: until then the headset starts no app"
    return spent()


def spent():
    """Why the battery forbids a launch; "": it doesn't."""
    said = q.sh("dumpsys battery")
    level, tenths = (int((re.search(k + r": (\d+)", said) or [0, "0"])[1]) for k in ("level", "temperature"))
    return f"the battery is at {level} %" if level < 30 else f"the battery is at {tenths / 10} C" if tenths > 420 else ""


def lock(what, holder, minutes=""):
    r = subprocess.run([BASH, KIT + "/scratch/quest_lock.sh", what, holder, *([str(minutes)] if minutes else [])],
                       capture_output=True, text=True, errors="replace", stdin=subprocess.DEVNULL)
    if what == "acquire" and not r.returncode:  # (two that ask in the same second can both be told yes: the last one's name stands)
        time.sleep(4)
        now = subprocess.run([BASH, KIT + "/scratch/quest_lock.sh", "status"], capture_output=True, text=True, errors="replace", stdin=subprocess.DEVNULL)
        if f"HELD by {holder} " not in now.stdout:
            return 1, "lost to another in the same moment: " + now.stdout.strip()[:120]
    return r.returncode, r.stdout.strip()


def installed():
    """The installed APK's path on the headset and its md5; (None, None): the game isn't on it."""
    said = q.sh("pm path " + q.P)
    if not said and q.sh("echo here") == "here":  # (an adb that fails says so)
        return None, None
    path = re.search(r"package:(\S+)", said)
    total = re.search(r"\b[0-9a-f]{32}\b", q.sh("md5sum " + path[1])) if path else None
    if not total:
        raise RuntimeError(f"the headset doesn't say which APK is on it: {said.strip()[-200:]!r}")
    return path[1], total[0]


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
    if installed()[1] != md5(path):
        raise RuntimeError(f"install {path}: the headset has another APK afterwards")
    print(f"  installed {path}", flush=True)


def battery():
    d = q.sh("dumpsys battery")
    v = {k: (re.search(k + r": (\S+)", d) or [0, "?"])[1] for k in ("level", "temperature", "AC powered", "USB powered", "status")}
    return (f"battery {v['level']}%, {float(v['temperature']) / 10 if v['temperature'].isdigit() else 0:.1f} C, "
            f"charger {'AC' if v['AC powered'] == 'true' else 'USB' if v['USB powered'] == 'true' else 'none'}, status {v['status']}")


@contextmanager
def clock_level(component, level):
    prop = f"debug.oculus.{component}Level"
    old = q.sh("getprop " + prop)
    if not re.fullmatch(r"-?\d+|", old):
        raise RuntimeError(f"cannot read {prop}")
    try:
        q.sh(f"setprop {prop} {level}")
        if q.sh("getprop " + prop) != str(level):
            raise RuntimeError(f"cannot set {prop} to {level}")
        yield
    finally:
        q.sh(f"setprop {prop} '{old}'")
        if q.sh("getprop " + prop) != old:
            raise RuntimeError(f"cannot restore {prop} to {old!r}")


@contextmanager
def clocks(pin):
    if pin:
        with clock_level("cpu", 4), clock_level("gpu", 3):
            yield
    else:
        yield


def pipelines_file(apk):
    """The headset's file with the finished pipelines of this APK (its md5)."""
    return f"{q.DEV}/qab_{apk}.bin"


def forget_pipelines(keep):
    """Deletes the pipelines' files that this script left there and no run wrote for a day (another label may be waiting for its next
    visit), a half-written one (.new) too, but for those in `keep`."""
    for path in q.sh(f"find {q.DEV} -maxdepth 1 -name 'qab_*.bin*' -mtime +0").split():
        if re.fullmatch(r"\S+/qab_[0-9a-f]{32}\.bin(\.new)?", path) and path not in keep:
            q.sh("rm -f " + path)


def size_of(path):
    """The bytes of a file on the headset; 0: there is none."""
    said = q.sh(f"stat -c %s {path}")
    return int(said) if said.isdigit() else 0


def has_compiled(out, before, after):
    """Whether a launch compiled its pipelines, all or many: its file (bytes before and after it) is written while it does, so one that
    a crash or a short scene left half full is taken too, and grows. OpenGL writes none."""
    return started_cold(out) or after > before * 1.01


def started_cold(out):
    """Whether the launch had to compile its pipelines. False too when its log says nothing of pipelines (OpenGL)."""
    made = False
    with open(out + "/qab.log", encoding="utf-8", errors="replace") as f:
        for l in f:
            if "vk: the pipelines' file" in l:
                return "is taken" not in l
            made = made or bool(re.search(r"vk: \d+ pipelines are being made", l))
    return made  # (no file yet: the game says nothing of it)


def play(out, scenes, preset, pipelines, limit=LAUNCH_LIMIT, pin=False, **mode):
    """One launch with the scenes, of at most `limit` seconds: the log and pictures in `out`. True: ran to its end."""
    with open(out + "/qab.cfg", "w", newline="\n") as f:
        f.write(script(scenes, preset, **mode))
    q.adb("push", out + "/qab.cfg", "/data/local/tmp/qab.cfg")
    q.sh(f"mv -f /data/local/tmp/qab.cfg {q.DEV}/qab.cfg && chmod 666 {q.DEV}/qab.cfg")
    q.sh("input keyevent KEYCODE_WAKEUP")
    q.sh("am broadcast -a com.oculus.vrpowermanager.prox_close")  # (an unworn headset sleeps otherwise)
    q.sh("am force-stop " + q.P)
    uid = re.search(r"package:%s uid:(\d+)" % re.escape(q.P), q.sh("pm list packages -U " + q.P))
    now = q.sh("date '+%m-%d %H:%M:%S.000'")
    if not uid or not re.fullmatch(r"[\d: .-]+", now):
        raise RuntimeError(f"no user id of the app ({uid}), or no time ({now!r})")
    q.sh(f"am start -n {q.P}/.QuakeVRActivity --es args '-noconfigwrite -unattended -vkcache {pipelines} +exec qab.cfg'")
    p = subprocess.Popen([q.ADB, "-s", q.SERIAL, "logcat", "-v", "time", "--uid=" + uid[1], "-T", now, "-s", "QuakeVR:*", "DEBUG:*", "libc:*", "VrApi:I"],
                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL, env=q.ENV, text=True, errors="replace")
    lines = queue.Queue()

    def reader():
        with open(out + "/qab.log", "w", encoding="utf-8", newline="\n") as log:
            for l in p.stdout:
                log.write(l)
                lines.put(l)
        lines.put(None)
    thread = threading.Thread(target=reader, daemon=True)
    thread.start()
    rates = {name: [] for name in scenes} if pin else {}
    scene = None
    start, wake, result = time.time(), 0.0, "TIME LIMIT"
    try:
        while time.time() - start < limit:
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
            if pin:
                part = re.search(r"\): QAB PART (\S+)", l)
                if part:
                    scene = part[1]
                elif scene in rates and "): QAB REST" in l:
                    # Keep the adb call outside the timed frames.
                    hz = q.sh("cat /sys/class/kgsl/kgsl-3d0/gpuclk")
                    rates[scene].append(int(hz) if hz.isdigit() else None)
                    scene = None
            m = re.search(r"\): QAB SHOT (\S+)", l)
            if m and q.P not in front():
                print(f"  {m[1]}: no picture, our app isn't in front", flush=True)
            elif m:
                png = subprocess.run([q.ADB, "-s", q.SERIAL, "exec-out", "screencap", "-p"], capture_output=True, env=q.ENV, timeout=60, stdin=subprocess.DEVNULL).stdout
                with open(f"{out}/{m[1]}.png", "wb") as f:
                    f.write(png)
                with open(f"{out}/{m[1]}.meminfo.txt", "w", encoding="utf-8") as f:
                    f.write(q.sh("dumpsys meminfo " + q.P))
            if re.search(r"\): QAB END", l):
                result = "OK"
                break
            if re.search(r"Host_Error|Fatal signal|Abort message", l):
                result = "CRASH " + l.strip()[:200]
                break
    finally:
        p.terminate()
        p.wait(timeout=10)
        thread.join(timeout=10)
        q.sh("am force-stop " + q.P)
    with open(out + "/clocks.json", "w") as f:
        json.dump(rates, f)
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
    return v[min(len(v) - 1, int(p * len(v)))] if v else None


def perf_blocks(out, scenes):
    """The timed rows, excluding both marker frames. Also usable on saved launches."""
    blocks, name, timed = {}, None, 0
    marker = re.compile(r"(?:^|\|)mark:((?:%s)_\d|x):" % "|".join(map(re.escape, scenes)))
    with open(out + "/perf.csv", encoding="utf-8", errors="replace") as f:
        rows = csv.reader(l for l in f if not l.startswith("#"))
        cols = {c: i for i, c in enumerate(next(rows))}
        for r in rows:
            if len(r) < len(cols) - 1:
                continue
            timed += "gpu_span" in cols and r[cols["gpu_span"]] not in ("", "0")
            if r[cols["ev_mark_n"]]:
                event = ",".join(r[cols["events"]:])
                m = marker.search(event)
                if not m:
                    raise RuntimeError(f"{out}: missing or invalid benchmark mark on CSV row {rows.line_num}")
                name = None if m[1] == "x" else m[1]
                continue  # (the mark's own frame belongs to neither side)
            if name:
                blocks.setdefault(name, []).append(r)
    return cols, blocks, timed


def scene_rates(cols, blocks, scene):
    """Use every measured frame across blocks, including the long ones."""
    rows = [r for k in range(BLOCKS) for r in blocks.get(f"{scene}_{k}", [])]

    def samples(col):
        if col not in cols or any(not r[cols[col]] for r in rows):
            return []  # An older recorder may lack the field. Omit partial measurements.
        return [float(r[cols[col]]) for r in rows]

    result = {}
    periods, xr = samples("period"), samples("xr_period")
    missed, scales = samples("xr_missed"), samples("scale")
    if periods and min(periods) > 0:
        result["app fps"] = round(1000 / statistics.mean(periods), 3)
    if xr and min(xr) > 0:
        result["display Hz"] = round(1000 / statistics.median(xr))
        low, high = round(1000 / max(xr)), round(1000 / min(xr))
        if low != high:
            result["Hz range"] = f"{low}..{high}"
    if missed:
        result["XR skips"] = int(sum(missed))
    if scales and min(scales) > 0:
        result["scale"] = statistics.median(scales)
        if min(scales) != max(scales):
            result["scale range"] = f"{min(scales):g}..{max(scales):g}"
    return result


def mode_warning(v, scene, mode):
    warning = rate_warning(v, mode.get("hz"))
    if warning or (mode.get("live") and mode.get("scale") is None) or scene not in SCENES or "scale" not in v:
        return warning
    expected = mode.get("scale") or SCENES[scene][0]
    if v["scale"] != expected or "scale range" in v:
        actual = v.get("scale range", v["scale"])
        return f"requested fixed scale {expected}, measured {actual}"
    return ""


def rate_warning(v, hz):
    if hz and (v.get("display Hz") != hz or "Hz range" in v):
        actual = v.get("Hz range", v.get("display Hz", "unknown"))
        return f"requested {hz} Hz, measured {actual} Hz"
    return ""


def runtime_stats(out, check_focus=True):
    """Use only the game's own VrApi lines inside timed blocks. A pinned
    performance level can still select different CPU frequencies."""
    runtime, clocks, temps, speeds = {}, {}, {}, {}
    pid, scene, session = None, None, "unknown"
    for l in open(out + "/qab.log", encoding="utf-8", errors="replace"):
        m = re.search(r"I/QuakeVR\s*\(\s*(\d+)\)", l)
        pid = m[1] if m else pid
        m = re.search(r"QAB (PART (\S+)|REST)", l)
        if m:
            scene = m[2]
        m = re.search(r"\d session ([A-Z]+)\b", l)
        session = m[1] if m else session
        if check_focus and scene and session != "FOCUSED":
            raise RuntimeError(f"{out}: {scene}: the session was {session}, not FOCUSED: nothing drawn")
        m = re.search(r"VrApi\s*\(\s*(\d+)\): FPS=", l)
        if m and scene and m[1] == pid:
            app = re.search(r"App=([\d.]+)", l)
            if app:
                runtime.setdefault(scene, []).append(float(app[1]))
            c = re.search(r"CPU4/GPU=(\S+?),(\d+)/(\d+)MHz", l)
            clocks.setdefault(scene, set()).add(f"{c[1]} {c[2]}/{c[3]} MHz" if c else "?")
            if c:
                rates = speeds.setdefault(scene, {})
                for key, raw in (("CPU MHz", c[2]), ("GPU MHz", c[3])):
                    rates.setdefault(key, []).append(int(raw))
            temps.setdefault(scene, []).append(float((re.search(r"Temp=([\d.]+)C", l) or [0, "0"])[1]))
    medians = {s: {k: round(statistics.median(v)) for k, v in rates.items()} for s, rates in speeds.items()}
    return runtime, clocks, temps, medians


def measure(out, scenes, **mode):
    """numbers.json of a launch: per scene the figures of its blocks (timings are medians of the blocks' figures). A figure that a
    fifth of a block's frames didn't give (a renderer without a GPU timer) is left out: never a zero. RuntimeError: a block has
    too few frames, the headset's own menu had the focus in it (the game then shows its last frame again and draws nothing), or the
    GPU's timer stopped before its end (a lost GPU context: 72 pictures a second of nothing). The game's own check of the eyes
    decides only where there was no timer at all: it calls an eye with under 2 % of lit pixels BLACK, an empty view too, and
    looks no more once it has its answer for a map."""
    with open(out + "/qab.log", encoding="utf-8", errors="replace") as f:
        looks = [l for l in f if "VR: eyes check: the finished images" in l or "VR: eyes check: a picture" in l]
    black = looks[-1].strip()[-200:] if looks and "BLACK" in looks[-1] else ""
    cols, blocks, timed = perf_blocks(out, scenes)
    if black and not timed:
        raise RuntimeError(f"{out}: the eyes are black, and no GPU time says otherwise: {black}")
    runtime, clocks, temps, speeds = runtime_stats(out)
    res = {}
    frames = block_frames(mode.get("live"), mode.get("hz"))
    for s in scenes:
        per = {}
        for k in range(BLOCKS):
            rows = blocks.get(f"{s}_{k}", [])
            if len(rows) < frames * 0.8:
                raise RuntimeError(f"{out}: {s} block {k}: {len(rows)} frames")
            of = lambda c: [float(r[cols[c]]) for r in rows if r[cols[c]]]  # noqa: E731
            for metric, col, p in (("GPU p50", "gpu_span", 0.5), ("GPU p99", "gpu_span", 0.99), ("CPU p50", "busy", 0.5), ("CPU p99", "busy", 0.99),
                                   ("frame p50", "period", 0.5), ("draws", "draws", 0.5)):
                values = of(col) if col in cols else []
                given = len(values) >= 0.8 * len(rows) and (metric != "GPU p50" and metric != "GPU p99" or max(values) > 0)
                if metric == "GPU p50" and timed and not given:
                    raise RuntimeError(f"{out}: {s} block {k}: the GPU's timer stopped ({len(values)} of {len(rows)} frames): the GPU context is lost")
                per.setdefault(metric, []).append(quantile(values, p) if given else None)
        res[s] = {m: round(statistics.median(v), 3) for m, v in per.items() if None not in v}
        res[s].update(scene_rates(cols, blocks, s))
        if runtime.get(s):
            res[s]["runtime GPU"] = round(statistics.median(runtime[s]), 3)
        res[s].update(speeds.get(s, {}))
        if os.path.exists(f"{out}/{s}.meminfo.txt"):  # (all of the process's, the GPU's part of it too)
            total = re.search(r"TOTAL PSS:\s+(\d+)", open(f"{out}/{s}.meminfo.txt", encoding="utf-8").read())
            if total:
                res[s]["memory MB"] = round(int(total[1]) / 1024)
        res[s]["note"] = f"CPU/GPU levels and clocks {' / '.join(sorted(clocks.get(s, [])))}, {max(temps.get(s, [0])):.0f} C" + ("; the game's check called the eyes BLACK: look at the picture" if black else "")
    if os.path.exists(out + "/clocks.json"):
        with open(out + "/clocks.json") as f:
            for scene, rates in json.load(f).items():
                if scene in res:
                    res[scene]["GPU Hz samples"] = rates
                    res[scene]["note"] += f", kernel GPU Hz {rates}"
    with open(out + "/numbers.json", "w") as f:
        json.dump(res, f, indent=1)
    return res


def about_launch(root, k, n):
    """What a launch with numbers was made with (build.json); of an older label, the APK that apks.json names."""
    if os.path.exists(f"{root}/{k}_{n}/build.json"):
        return json.load(open(f"{root}/{k}_{n}/build.json"))
    old = json.load(open(root + "/apks.json")) if os.path.exists(root + "/apks.json") else {}
    return {"md5": old.get(n, {}).get("md5", "?")}


def refused(root, builds):
    """Why the label can't go on with these builds ({name: build.json's}); None: it can."""
    defaults = {"pin": False, "live": False, "hz": None, "scale": None, "developer": True}
    for d in sorted(os.listdir(root)):
        k, _, n = d.partition("_")
        if not k.isdigit() or not os.path.exists(f"{root}/{d}/numbers.json"):
            continue
        if n not in builds:
            return f"it has launches of {n!r}, which isn't among the APKs now"
        made = defaults | about_launch(root, k, n)
        wanted = defaults | builds[n]
        for what, x in made.items():
            if what not in wanted or x != wanted[what]:
                if what in defaults:
                    return f"launch {d} had a different --{what} setting"
                return f"launch {d} was made with another {what}: {x}, now {wanted.get(what)}"
    return None


def tidy(root, apks, was, holder, visit):
    """A visit's end, whatever happened in it: the APK that was found put back, the lock given back. False: it isn't put back."""
    back = False
    try:
        try:
            q.sh("am force-stop " + q.P)
            if was and installed()[1] != was:
                keep = f"{root}/found_{was}.apk"
                install(keep if os.path.exists(keep) else next(p for p in apks.values() if md5(p) == was))
            q.sh("am broadcast -a com.oculus.vrpowermanager.automation_disable")
            if "com.oculus.vrshell" not in front():
                q.sh("input keyevent KEYCODE_HOME")
            q.sh("input keyevent KEYCODE_SLEEP")
            print(f"visit over after {time.time() - visit:.0f} s; on the headset: {installed()[1]}{'' if was else ' (nothing was before)'}", flush=True)
            back = True
        except Exception as e:  # (the cable: nothing more can be done there)
            print(f"THE HEADSET DOESN'T ANSWER: {type(e).__name__}: {e}" + (
                f"\n  what was on it: md5 {was}; if another is on it now: adb install -r {root}/found_{was}.apk" if was else ""), flush=True)
    finally:
        print("  " + lock("release", holder)[1], flush=True)
    return back


def keep_found(root, apks, path, was):
    """The APK on the headset kept, so that it can be put back. False: it can't be, nothing may be installed. None was there: ours stays."""
    if was is None or was in {md5(p) for p in apks.values()}:
        return True
    keep = f"{root}/found_{was}.apk"
    if not os.path.exists(keep) or md5(keep) != was:
        q.adb("pull", path, keep, timeout=240)
    return os.path.exists(keep) and md5(keep) == was


def run(a):
    root = f"{KIT}/benchresults/{a.label}"
    os.makedirs(root, exist_ok=True)
    apks = dict(x.split("=", 1) for x in a.apk)
    names, scenes = list(apks), a.scenes.split(",")
    for n, path in apks.items():
        if not os.path.exists(path):
            sys.exit(f"no APK {path}")
    mode = {key: getattr(a, key) for key in ("live", "hz", "scale") if getattr(a, key, None)}
    mode["developer"] = a.developer or not a.live
    builds = {n: {"md5": md5(p), "scenes": scenes, "preset": md5(a.preset), "model": a.model, "pin": a.pin, **mode} for n, p in apks.items()}
    why = refused(root, builds)
    if why:
        sys.exit(f"quest_ab.py: label {a.label}: {why}. Take a new label")
    with open(root + "/apks.json", "w") as f:
        json.dump({n: {"path": p, "md5": md5(p)} for n, p in apks.items()} | {"_order": names, "_launches": a.launches, "_scenes": scenes}, f, indent=1)
    files = {n: pipelines_file(b["md5"]) for n, b in builds.items()}
    filling = dict.fromkeys(files.values(), 0)  # launches in a row that compiled
    todo = [(k, n) for k, n in ab_numbers.turns(names, a.launches) if not os.path.exists(f"{root}/{k}_{n}/numbers.json")]
    longest, waited, failed = 240.0, time.time(), 0
    while todo and failed < 2:
        if longest + 40 > a.minutes * 60:
            print(f"NOT RUN: a launch takes up to {longest:.0f} s, a visit of {a.minutes} minutes has no room for one (--minutes)")
            return 4
        code, said = lock("acquire", a.holder, a.minutes)
        if code:
            if time.time() - waited > a.wait * 60:
                print(f"NOT RUN: the headset was not free for {a.wait} minutes ({said})")
                return 4
            print(f"waiting for the headset: {said}", flush=True)
            time.sleep(5)
            continue
        visit, was, back = time.time(), None, True
        try:
            why = usable(a.model)
            if why:
                print(f"NOT RUN ({why})")
                return 4
            path, was = installed()
            if not keep_found(root, apks, path, was):
                print(f"NOT RUN: the APK on the headset ({was}) could not be copied, so it could not be put back")
                was = None  # (nothing was installed)
                return 4
            found = "no Quake VR" if was is None else was + ("" if os.path.exists(f"{root}/found_{was}.apk") else " (one of ours)")
            print(f"visit: {battery()}; found on it: {found}", flush=True)
            forget_pipelines(files.values())
            while todo and not spent() and time.time() - visit + longest + 40 < a.minutes * 60:
                k, n = todo[0]
                t0, out = time.time(), f"{root}/{k}_{n}"
                os.makedirs(out, exist_ok=True)
                install(apks[n])
                state, file = battery(), files[n]
                had = size_of(file)
                # (the lock runs out after --minutes: a launch that hangs ends before that)
                with clocks(a.pin):
                    ok = play(out, scenes, a.preset, file, min(LAUNCH_LIMIT, a.minutes * 60 - 30 - (time.time() - visit)), a.pin, **mode)
                has = size_of(file)
                if ok and has_compiled(out, had, has):
                    filling[file] += 1
                    print(f"  it compiled its pipelines ({had >> 10} KB of them before it, {has >> 10} after): not counted", flush=True)
                    if filling[file] <= 3:
                        os.replace(out + "/qab.log", out + "/cold.log")
                        longest = max(120.0 if longest == 240.0 else longest, time.time() - t0)
                        continue
                    ok = False  # (the file isn't kept, or never complete)
                elif ok:
                    filling[file] = 0
                ok = ok and fetch(out)
                try:
                    res = measure(out, scenes, **mode) if ok else {}
                except RuntimeError as e:  # (too few frames of a block)
                    print(f"  {e}", flush=True)
                    ok = False
                if ok:
                    for s, v in res.items():
                        metrics = JUDGED + ("runtime GPU",) + RATES
                        figures = "  ".join(f"{m} {v[m]:.2f}" if m in v else f"{m} MISSING" for m in metrics)
                        print(f"    {s:6} {figures}  {v['note']}", flush=True)
                        warning = mode_warning(v, s, mode)
                        if warning:
                            print(f"    WARNING {s}: {warning}", flush=True)
                    with open(out + "/build.json", "w") as f:
                        json.dump(builds[n], f)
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
            back = tidy(root, apks, was, a.holder, visit)
        if not back:
            return 5
        waited = time.time()
        if todo and failed < 2:
            time.sleep(60)  # (whoever else waits for the headset gets it)
    print(f"{'STOPPED: two launches failed in a row' if failed >= 2 else 'QUEST_AB DONE'}: {root}")
    return 1 if failed >= 2 else 0


def load(label):
    root = f"{KIT}/benchresults/{label}"
    about = json.load(open(root + "/apks.json"))
    names, numbers, notes, runs, strange, cold = about["_order"], {}, [], 0, [], []
    for k in range(1, about["_launches"] + 1):
        if not all(os.path.exists(f"{root}/{k}_{n}/numbers.json") for n in names):
            continue
        runs += 1
        for n in names:
            build = about_launch(root, k, n)
            made = build["md5"]
            if made != about[n]["md5"]:
                strange.append(f"launch {k}_{n} is of another APK ({made})")
            out = f"{root}/{k}_{n}"
            got = json.load(open(f"{out}/numbers.json"))
            if os.path.isfile(out + "/qab.log") and started_cold(out):  # (a label from before each APK had its file)
                cold.append(f"{k}_{n}")
            if not any("app fps" in v for v in got.values()) and os.path.isfile(out + "/perf.csv"):
                cols, blocks, _ = perf_blocks(out, about["_scenes"])
                for s in got:
                    got[s].update(scene_rates(cols, blocks, s))
            # Older reports kept the GPU frequency alone. Recover CPU frequency
            # from the matching timed log when available, leaving saved runs intact.
            if not any("CPU MHz" in v for v in got.values()) and os.path.isfile(out + "/qab.log"):
                speeds = runtime_stats(out, check_focus=False)[3]
                for s in got:
                    if "CPU MHz" in speeds.get(s, {}):
                        got[s]["CPU MHz"] = speeds[s]["CPU MHz"]
            for s in about["_scenes"]:
                v = got.get(s, {})
                warning = mode_warning(v, s, build)
                if warning:
                    strange.append(f"{k}_{n} {s}: {warning}")
                notes += [f"{k}_{n} {s}: {v['note']}"] if "note" in v else []
                samples = [hz for hz in v.get("GPU Hz samples", []) if hz]
                if samples:
                    v["kernel MHz"] = statistics.median(samples) / 1e6
                metrics = JUDGED + ("runtime GPU", "GPU MHz", "draws", "memory MB") + RATES
                if "CPU MHz" in v:
                    metrics += ("CPU MHz",)
                if samples:
                    metrics += ("kernel MHz",)
                for m in metrics:
                    numbers.setdefault(s, {}).setdefault(m, {}).setdefault(n, []).append(v.get(m))
            notes.append(f"{k}_{n}: " + open(f"{root}/{k}_{n}/state.txt").read().strip())
    return about, names, numbers, notes, runs, strange, cold


def report(a):
    about, names, numbers, notes, runs, strange, cold = load(a.label)
    noise = None
    if a.noise:
        _, tn, twins, *_, twins_cold = load(a.noise)
        noise = ab_numbers.noise_of(twins, tn[0], tn[1])
        cold += [f"{a.noise}/{x}" for x in twins_cold]
    lines, over = ab_numbers.table(numbers, names, noise)
    print("\n".join(lines))
    unit = "launch" if runs == 1 else "launches"
    print(f"\n{runs} {unit} per build, timings in ms. " + ", ".join(f"{n} md5 {about[n]['md5']}" for n in names))
    if len(names) == 2:
        for scene, data in numbers.items():
            clock = "kernel MHz" if "kernel MHz" in data else "GPU MHz"
            for metric in ("display Hz", "scale", "CPU MHz", clock):
                values = [ab_numbers.there(data.get(metric, {}).get(n, [])) for n in names]
                if all(values) and statistics.median(values[0]) != statistics.median(values[1]):
                    print(f"CAUTION {scene} differs in {metric} between builds.")
    if cold:
        print(f"CAUTION these launches started cold and compiled during their first scenes: {', '.join(cold)}.")
    print("XR skips count skipped predicted display intervals. They do not measure compositor repeats.")
    if a.notes:
        print("\n".join("- " + n for n in notes))
    if len(names) == 1 and strange:
        print("NOT COMPLETE: " + "; ".join(strange))
        return 1
    if len(names) > 1:
        lacks = strange + ab_numbers.lacking(numbers, names, about["_scenes"], JUDGED, runs)
        line = ab_numbers.bar_line(over, runs, about["_launches"], lacks)
        print(line)
        return 0 if line.startswith("WITHIN") else 1
    return 0


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run")
    r.add_argument("--label", required=True)
    r.add_argument("--apk", action="append", required=True, help="name=path; one or two")
    r.add_argument("--launches", type=int, default=3)
    r.add_argument("--pin", action="store_true", help="request CPU 4 and GPU 3, read the kernel GPU clock and restore previous levels")
    r.add_argument("--scenes", default=DEFAULT_SCENES, help="of " + ", ".join(SCENES))
    r.add_argument("--preset", help="graphics config (default Quest 3 72, or Quest 3 90 for --live at 90+ Hz)")
    r.add_argument("--live", action="store_true", help="unpaused real time with AI and by default dynamic resolution")
    r.add_argument("--developer", action="store_true", help="enable diagnostic logging during live play as in older runs")
    r.add_argument("--scale", type=float, help="hold this render scale in all scenes, including during --live")
    r.add_argument("--hz", type=int, choices=(72, 80, 90, 120), help="request native refresh with SpaceWarp off")
    r.add_argument("--serial", default=q.SERIAL, help="the headset (adb devices); the Quest 3 of this PC, or $ANDROID_SERIAL, if not given")
    r.add_argument("--model", default="Quest 3", help="what that headset must be (ro.product.model): Quest 3, Quest 3S, Quest Pro, Quest 2")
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
    if a.cmd == "run":  # (quest_smoke's adb names the device by it, the lock's script by the variable)
        if not a.live and any(name in ROUTES for name in a.scenes.split(",")):
            p.error("camera routes require --live")
        if a.scale is not None and not 0.25 <= a.scale <= 2.0:
            p.error("--scale must be between 0.25 and 2.0")
        if a.preset is None:
            rate = 90 if a.live and (a.hz or 72) >= 90 else 72
            a.preset = f"{BENCH}/quest_preset_quest3_{rate}.cfg"
        q.SERIAL = q.ENV["ANDROID_SERIAL"] = os.environ["ANDROID_SERIAL"] = a.serial
    return a.f(a)


if __name__ == "__main__":
    sys.exit(main())
