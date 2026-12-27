#!/usr/bin/env python3
"""golden.py -- the golden image set of the Vulkan migration: every renderer feature drawn in fixed scenes
(golden_scenes.py), saved as PNGs, and two such sets compared (docs/vr-port/vulkan/MAP_TESTS.md).

  python golden.py list [--only RE]             the scenes, what each exercises
  python golden.py record --label vk --extra-args "-vulkan" [--only RE] [--jobs 4] [--tree vulkan] [--env K=V ...] [--pre "cmd;cmd"]
                                                runs the tree's game, writes <root>/<label>/<scene>__<shot>[_L|_R].png
  python golden.py repeat gl gl_b vk vk_b      show each renderer against itself, then across renderers, without changing stability.json
  python golden.py stability gl gl_b [gl_c...]  sets of ONE renderer against the first: its own noise -> <root>/stability.json
  python golden.py compare gl vk [--only RE]    two renderers, judged against that noise; exit 1 on a difference
  python golden.py sheet gl [--only RE]         contact sheets of a set (<root>/sheets/<label>_<n>.png)
  python golden.py page a.bin b.bin [p.png]     two dumps of vr_gfx_selftest's page, cell by cell (DUMP_NAMES.md)
  python golden.py lane vkref 51 [qbase]        a lane's folder made ready for run.sh by hand (prepare_lane)
  python golden.py sources ref_a [--flat]       which source files draw in each scene (of the reference tree, --count or a mask)

--flat (every command): the headset's scenes drawn on the flat screen, for the port until it draws both eyes. A scene's
eye picture is then the window's, <scene>__<shot>_F.png; what only a headset has (mock hands and head, the eyes'
settings) is left out, a head's look put into the scene's setpos. The flat scenes are what they are without it.
The flat look (vr/vr_flatlook.cpp: glow, tone, grade) is off in these scenes: with it the view goes into that file's own
texture, and a renderer or a mask without the file never shows the scene, on either side. In the flat_ scenes it is off
too as long as vr_flatlook.cpp may not draw: it isn't in the mask, or not in the tree's Quake/ported.txt.

--single (record): the headset's scenes with both eyes in one pass (vr_stereo_single 1): the pictures keep their names, so
the set is compared with the same reference. A shot that was drawn an eye a pass all the same is said, with the reason.

--files (record): the reference tree's file mask (agent/vkref, vr/vr_ref.cpp): only these source files may draw.
A name (r_world.c, vr/vr_water.cpp), or a list of them in a .txt (Quake/ported.txt). --without: every file but these.
Names given themselves, not through a list, are the piece's own: when none of them draws in any scene, record fails.
  python golden.py record --tree vkref --label ref_c2 --flat --files Quake/ported.txt r_sprite.c --only particles

A scene is one game: a mock headset (both eyes, 1024 square, vr_eyeshot) or the flat screen (960x540, screenshot), the
clock fixed (vr_fixed_frames 1, run.ps1), the server's and the particles' random numbers seeded, the last dither off,
dynamic resolution and foveation off unless the scene is about them. At most 4 games at once, each in a lane (a game
folder) of its own. --pre: commands before each scene's (a preset: "vr_standalone_preset 2"). --expect: a line the log
must have, so that a set asked of one renderer isn't drawn by another unnoticed. --to-end: the game quits by itself and
must do so with exit code 0; without it the game is stopped at the last picture, before the lines of its shutdown (the
validation layer's count).

Compared per picture: the largest difference of a channel, the share of pixels that differ by more than --threshold of
255, the same with a tolerance of one pixel in place (an edge rasterised one pixel off isn't counted), the mean
difference, the PSNR; a scene's float picture (.pfm) by its share of pixels more than 5% apart. A picture that fails
gets <root>/diff_<a>_<b>/<picture>.png: a, b, their difference times 8. Nothing is ever deleted. Two black pictures
say nothing: EMPTY, no pass (--allow-empty: they don't fail the run). So does a picture older than its scene's last run.
"""
import argparse
import hashlib
import json
import os
import queue
import re
import subprocess
import sys
import threading
import time
import traceback
from concurrent.futures import ThreadPoolExecutor

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

import golden_scenes

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from qvrtest import KIT  # noqa: E402

AGENTS = "C:/OHWorkspace/qvr-agents"
ROOT = KIT + "/bases/vulkan_golden"
BASH = "C:/Program Files/Git/bin/bash.exe"
FIRST_LANE = 41  # (run_baseline.py 0-8, run.sh's own 11-16, check.py 17-18, the online suite 22-27)
LANE_OWN = ("cache", "screenshots", "eyeshots", "profile", "diagnostics", "logs", "crash", "relit_custom", "scratch", "saves")  # (run.ps1's $laneWritable)
STEADY = 0.0005  # the share of pixels past the threshold up to which a picture counts as steady from run to run
FLAT = "_F"      # (the file name's end of a headset scene's picture taken on the flat screen)
BLACK = 0.3      # the mean brightness under which a picture counts as black
LOOK = "vr/vr_flatlook.cpp"
LOOK_OFF = "vr_flat_grade 0;vr_flat_vignette 0;vr_flat_bloom 0;vr_flat_tonemap 0"
VR_ONLY = re.compile(r"vr_mock_|vr_waituntil |vr_stereo_single|vr_window_view |\+grabright|-grabright")  # commands --flat leaves out
LOG_FILTER = r"^Wrote (eyeshots|screenshots)/|^loading panel: saved |ENGINE|exit=|TIMEOUT|Unknown command|couldn't|can't find|rror|not found"
BAD_LINES = re.compile(r"^(?:ENGINE.*|TIMEOUT.*|Unknown command.*|.*VUID-.*|.*SYNC-HAZARD.*|Shader pack .*)$", re.M)  # (the last: -vkpack's was refused, the game went on with its own)


def flatten(script):
    """A headset scene's script for the flat screen: every picture the window's, the headset's own commands left out; the
    head's look (vr_mock_look) goes into the last setpos."""
    out, place, looked, look = [], None, "", (0.0, 0.0)
    for cmd in (c.strip() for c in script.split(";")):
        word = cmd.split()
        if cmd.startswith("@"):
            out.append("@win " + word[1])
        elif cmd.startswith("setpos ") and len(word) == 7:
            place, look = word, (0.0, 0.0) if place is None else look
            out.append(turned(place, look))
        elif cmd.startswith("vr_mock_look "):
            look = float(word[1]), float(word[2])
            if place:
                out.append(turned(place, look))
        elif cmd.startswith("map ") or cmd.startswith("vr_scenario "):
            place, look = None, (0.0, 0.0)
            out.append(cmd)
        elif cmd.startswith("vr_waituntil "):
            out.append("wait60")
        elif not VR_ONLY.match(cmd):
            out.append(cmd)
    return ";".join(out)


def turned(place, look):
    return "setpos %s %g %g %s" % (" ".join(place[1:4]), float(place[4]) + look[0], float(place[5]) + look[1], place[6])


class Scene:
    def __init__(self, name, features, script, mode, base, timeout, unstable, until, flat=None, on_flat=False, games="", cfg=""):
        self.until, self.games, self.cfg = until, games, cfg
        self.as_flat = on_flat and mode == "vr"  # (a headset scene on the flat screen)
        if self.as_flat:
            script, mode = flatten(flat or script), "flat"
        self.name, self.features, self.mode, self.base, self.timeout, self.unstable = name, features, mode, base, timeout, unstable
        self.shots = []  # (label, kind: eye | win | hdr), in the order the script takes them
        out = []
        for cmd in (c.strip() for c in script.split(";")):
            if not cmd.startswith("@"):
                out += [cmd] if cmd else []
                continue
            what, label = cmd.split()
            window = what in ("@win", "@expect") or (what == "@shot" and mode == "flat")
            self.shots.append((label, "win" if window else "hdr" if what == "@hdr" else "eye"))
            if what != "@expect":
                out += ["screenshot", "wait2"] if window else ["vr_eyeshot " + {"@ui": "3", "@hdr": "2"}.get(what, "1"), "wait3"]
        self.script = ";".join(out)

    def commands(self, pre, look=True, single=False, masked=False):
        """look: vr_flatlook.cpp may draw; single: both eyes in one pass; masked: the mask's counts at the end."""
        first = ["sv_random_seed 1", "vr_particle_seed 1", "vr_dither 0", "vr_dynres 0", "con_notifytime 0", "vr_tips 0",
                 "r_clearcolor 0"]  # (where no view covers the window: behind the reference's mask nobody asks OpenGL for the colour)
        if self.mode == "vr" or self.as_flat:
            first += ["vr_gate_picture off"]  # (the hub gate's still: from the disk, if an earlier run made it)
        if self.mode == "vr":
            first += ["vr_foveated 0", "vr_mock_eye_size 1024", "vr_mirror_hz 0"]
        if self.as_flat or (self.mode == "flat" and not look):
            first += [LOOK_OFF]
        script = self.script
        if single and self.mode == "vr":
            first += ["vr_stereo_single 1"]
            script = re.sub(r"(vr_eyeshot \d)", r"echo GOLDEN_SHOT;vr_stereo_single_ran;vr_stereo_single_info;\1", script)
        last = ["vr_ref_files"] if masked else []
        return ";".join(first + ([pre] if pre else []) + [script] + ([] if self.until else last + ["echo GOLDEN_DONE", "toggleconsole", "quit"]))

    def ending(self, script, last):
        """A script of commands() of a scene with `until`, which the test's line ends: the game goes on to `last` by itself then. (No plain waits:
        they would hold the test's own commands too.)"""
        return "vr_test_quiton %s;%s;vr_waitquiton 6000;wait30;%s" % (self.until, script, last)

    def files(self):
        """[(file name, kind)]"""
        out = []
        for label, kind in self.shots:
            out += [("%s__%s%s.png" % (self.name, label, e), kind)
                    for e in ((FLAT,) if self.as_flat else ("",) if kind == "win" else ("_L", "_R"))]
        return out


def scenes(args):
    chosen = [s for s in (Scene(on_flat=args.flat, **d) for d in golden_scenes.SCENES) if not args.only or re.search(args.only, s.name)]
    if not chosen:
        sys.exit("golden.py: no scene matches %r" % args.only)
    return chosen


# ---- recording

def copy(src, dst):
    with open(src, "rb") as f, open(dst, "wb") as g:
        g.write(f.read())


def prepare_lane(tree, base, lane, data_tree=None):
    """The lane's links to the tree's data, before run.ps1 makes them: for a tree that lies on another drive behind a
    junction (F:, the port's), PowerShell gives their target without its drive and run.ps1's links all fail, the game then
    without maps and models. With data_tree set, use its read-only game directories in a dedicated lane so a
    reference binary frozen at an earlier revision sees the current maps. Leave existing links alone on mismatch."""
    import _winapi
    src = "%s/%s/quakevr" % (AGENTS, data_tree or tree)
    dst = "%s/bases/%s/%s.lane%d/quakevr" % (KIT, tree, base, lane)
    if not os.path.isdir("%s/bases/%s/%s" % (KIT, tree, base)):
        sys.exit("golden.py: no game folder bases/%s/%s in the kit" % (tree, base))
    os.makedirs(dst, exist_ok=True)
    for name in os.listdir(src):
        source, target = src + "/" + name, dst + "/" + name
        if not os.path.isdir(source) or name in LANE_OWN:
            continue
        if not os.path.lexists(target):
            _winapi.CreateJunction(os.path.realpath(source), target)
        elif data_tree and not os.path.samefile(source, target):
            sys.exit("golden.py: %s belongs to different game data. Choose a fresh lane." % target)


def mask_words(args):
    """QVR_REF_FILES' value (vr/vr_ref.cpp) from --files and --without; "" no mask."""
    def word(f):
        path = f if os.path.isfile(f) else "%s/%s/%s" % (AGENTS, args.tree, f)
        return "@" + os.path.abspath(path).replace("\\", "/") if f.endswith(".txt") else f
    if args.files and args.without:
        sys.exit("golden.py: --files or --without, not both")
    for f in args.files:
        if f.endswith(".txt") and not os.path.isfile(word(f)[1:]):
            sys.exit("golden.py: no list %s" % f)
    return ";".join([word(f) for f in args.files] + ["-" + f for f in args.without])


def listed(path):
    """The names in a list file, as vr_ref.cpp reads it."""
    with open(path, encoding="utf-8") as f:
        return re.findall(r"[^\s;,]+", re.sub(r"#.*", "", f.read()))


def may_draw(args, file):
    """Whether `file` (vr/vr_flatlook.cpp) draws in the tree's game: by the mask, or in the port by what is ported."""
    def named(names):
        return any(("/quake/" + file.lower()).endswith("/" + n.lower().replace("\\", "/")) for n in names)
    words = [w for w in mask_words(args).split(";") if w]
    if args.without:
        return not named([w[1:] for w in words])
    ported = "%s/%s/Quake/ported.txt" % (AGENTS, args.tree)
    if not words:
        return not os.path.isfile(ported) or named(listed(ported))
    return named([n for w in words for n in (listed(w[1:]) if w[0] == "@" else [w])])


def drawn_by(console):
    """({name of the mask: draws its files asked for}, {file that drew: draws}) from vr_ref_files' last report; None, None: there is
    none after the first (a scene that a test of the game ends)."""
    said = re.split(r"^vr_ref_files: ", console, flags=re.M)[1:]
    if len(said) < 2:
        return None, None
    drew = {}
    for n, path in re.findall(r"^  drew (\d+) (\S+)$", said[-1], re.M):
        name = re.sub(r"^.*/quake/", "", path)
        drew[name] = drew.get(name, 0) + int(n)
    return {n: int(c) for n, c in re.findall(r"^  (\S+): (\d+) draws$", said[-1], re.M)}, drew


def single_problems(console, shots):
    """(problems, notes) of a --single run: which shots were drawn an eye a pass all the same, and why."""
    said = re.split(r"^GOLDEN_SHOT *$", console, flags=re.M)[1:]
    if len(said) != shots:
        return ["vr_stereo_single: %d of %d shots said how they were drawn" % (len(said), shots)], []
    notes = []
    for n, text in enumerate(said, 1):
        ran = re.search(r'"vr_stereo_single_ran" is "(\d)"', text)
        if not ran:
            return ["the game has no vr_stereo_single_ran"], []
        if ran[1] == "0":
            why = re.search(r"^vr_stereo_single \S+ (.*)", text, re.M)
            notes.append("shot %d an eye a pass: %s" % (n, why[1][:160] if why else "no reason given"))
    return [n for n in notes if "compiling" in n], notes  # (still compiling: record it again; anything else is the renderer's choice)


def record_one(scene, args, lane, out):
    """Runs a scene's game, files its pictures into `out`."""
    t0 = time.time()
    prepare_lane(args.tree, scene.base, lane)
    if scene.cfg:
        os.makedirs("%s/bases/%s/%s.lane%d/id1" % (KIT, args.tree, scene.base, lane), exist_ok=True)
        with open("%s/bases/%s/%s.lane%d/id1/golden.cfg" % (KIT, args.tree, scene.base, lane), "w", encoding="ascii") as f:
            f.write(scene.cfg)
    mask, look = mask_words(args) or ("-nothing" if args.count else ""), may_draw(args, LOOK)
    extra = " ".join(x for x in (args.extra_args, "-flatscreenmode -noudp" if scene.mode == "flat" else "") if x)
    script, stop = scene.commands(args.pre, look, args.single, bool(mask)), ["-QuitOn", scene.until or "GOLDEN_DONE"]
    if args.to_end:
        stop = []
        if scene.until:
            script = scene.ending(script, "echo GOLDEN_DONE;toggleconsole;quit")
    cmd = [BASH, KIT + "/run.sh", args.tree, "-Draw", "-Base", scene.base, "-Script", script, "-Timeout",
           str(scene.timeout + 60 * args.to_end), *stop, "-Filter", LOG_FILTER] + (["-ExtraArgs", extra] if extra else []) + (["-Games", scene.games] if scene.games else [])
    env = dict({"SLOTS": "6"}, **os.environ)  # (slots.sh: six games at once on this PC, the other sessions' counted)
    env.update({"QVR_LANE": str(lane)}, **dict(e.split("=", 1) for e in args.env))
    if mask:
        env["QVR_REF_FILES"] = mask
    if args.pipelines:  # (every draw's state, for pipelines.py)
        os.makedirs(out + "/pipelines", exist_ok=True)
        env["QVR_REF_PIPELINES"] = "%s/pipelines/%s.tsv" % (out, scene.name)
        open(env["QVR_REF_PIPELINES"], "w").close()  # (the game adds to it)
    p = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    text = p.stdout + p.stderr
    os.makedirs(out + "/logs", exist_ok=True)
    with open("%s/logs/%s.log" % (out, scene.name), "w", encoding="utf-8") as f:
        f.write(text)
    base = "%s/bases/%s/%s.lane%d" % (KIT, args.tree, scene.base, lane)
    game = base + "/quakevr/"
    with open(base + "/qconsole.log", encoding="utf-8", errors="replace") as f:  # (the whole log: run.ps1 leaves out what is before autoexec.cfg)
        console = f.read()
    wrote = re.findall(r"^(?:Wrote|loading panel: saved) ((?:eyeshots|screenshots)/\S+\.png)", text, re.M)
    want = scene.files()
    problems = [] if len(wrote) == len(want) else ["%d pictures of %d" % (len(wrote), len(want))]
    for src, (name, kind) in zip(wrote, want):
        try:
            copy(game + src, out + "/" + name)
            if kind == "hdr":
                copy(game + src[:-4] + ".pfm", out + "/" + name[:-4] + ".pfm")
            luma = float(load(out + "/" + name).mean())
            if luma < BLACK:
                problems.append("%s is black (mean %.2f)" % (name, luma))
        except OSError as e:
            problems.append(str(e))
    problems += sorted(set(BAD_LINES.findall(text + "\n" + console)))[:4]
    if mask and "vr_ref_files:" not in console:
        problems.append("the game knows no file mask (--files, --without, --count: the reference tree's, vkref)")
    draws, drew = drawn_by(console) if mask else (None, None)
    notes = []
    if args.single and scene.mode == "vr":
        wrong, notes = single_problems(console, sum(kind != "win" for _, kind in scene.shots))
        problems += wrong
    ended = re.findall(r"^(?:exit=\S*|TIMEOUT.*)", text, re.M)
    if args.to_end and ended != ["exit=0"]:
        problems.append("it didn't end by itself with exit=0: %s" % (", ".join(ended) or "no game ran"))
    if args.to_end and scene.until and not re.search(scene.until, console):
        problems.append("no line like %r" % scene.until)
    if args.expect and not re.search(args.expect, console):
        problems.append("the log has no line like %r: drawn by another renderer?" % args.expect)
    renderer = re.search(r"^(?:GL_RENDERER|VK_DEVICE):.*", console, re.M)
    return {"scene": scene.name, "seconds": round(time.time() - t0, 1), "pictures": [n for n, _ in want[:len(wrote)]], "problems": problems,
            "renderer": renderer.group(0) if renderer else "", "look": look or scene.mode == "vr" or scene.as_flat, "notes": notes, "draws": draws, "drew": drew}


def silent_names(args, results):
    """(the names given themselves whose files drew in no scene, whether that is all of them): the piece's own files."""
    own = [f.lower().replace("\\", "/") for f in args.files + args.without if not f.endswith(".txt")]
    counted = [r["draws"] for r in results if r.get("draws") is not None]
    if not own or not counted:
        return [], False
    silent = [f for f in own if not any(d.get(f, 0) for d in counted)]
    return silent, len(silent) == len(own)


def record(args):
    out = "%s/%s" % (ROOT, args.label)
    tree = "%s/%s" % (AGENTS, args.tree)
    git = subprocess.run(["git", "-C", tree, "log", "-1", "--format=%H %cd"], capture_output=True, text=True).stdout.strip()
    with open(tree + "/build/win-release/ironwail.exe", "rb") as f:
        exe = hashlib.sha256(f.read()).hexdigest()
    os.makedirs(out, exist_ok=True)
    todo = queue.Queue()
    asked = scenes(args)
    for s in sorted(asked, key=lambda s: -s.timeout):
        todo.put(s)
    results, lock, t0 = [], threading.Lock(), time.time()

    def worker(lane):
        while True:
            try:
                s = todo.get_nowait()
            except queue.Empty:
                return
            try:
                r = record_one(s, args, lane, out)
            except (Exception, SystemExit) as e:  # (in a thread both would only lose the scene)
                if not isinstance(e, SystemExit):
                    traceback.print_exc()
                r = {"scene": s.name, "seconds": 0.0, "pictures": [], "problems": ["%s: %s" % (type(e).__name__, e)], "renderer": ""}
            r.update(exe=exe[:16], extra_args=args.extra_args, pre=args.pre, mask=mask_words(args), single=args.single)
            with lock:
                results.append(r)
                print("%-18s %5.1f s  %d pictures%s" % (r["scene"], r["seconds"], len(r["pictures"]),
                                                        "  PROBLEM: " + "; ".join(r["problems"]) if r["problems"] else ""), flush=True)
                for note in r.get("notes", []):
                    print("    " + note, flush=True)
    threads = [threading.Thread(target=worker, args=(args.first_lane + i,)) for i in range(max(1, min(args.jobs, 4)))]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    meta_path = out + "/meta.json"
    meta = {"scenes": {}}
    if os.path.exists(meta_path):
        with open(meta_path, encoding="utf-8") as f:
            meta = json.load(f)
    meta.update(label=args.label, commit=git, exe_sha256=exe, extra_args=args.extra_args, env=args.env, pre=args.pre, flat=args.flat, mask=mask_words(args),
                recorded=time.strftime("%Y-%m-%d %H:%M:%S"))
    for r in results:
        meta["scenes"][r["scene"]] = r
    with open(meta_path, "w", encoding="utf-8") as f:
        json.dump(meta, f, indent=1)
    bad = [r["scene"] for r in results if r["problems"]]
    print("golden record %s: %d scenes, %d pictures, %d with problems%s, %.0f s -> %s" % (
        args.label, len(results), sum(len(r["pictures"]) for r in results), len(bad), " (" + ", ".join(bad) + ")" if bad else "",
        time.time() - t0, out))
    silent, all_silent = silent_names(args, results)
    if silent:
        print("golden record %s: %s: no draw in any of these scenes%s" % (
            args.label, ", ".join(silent), ": THE SET DOESN'T SHOW THESE FILES (their names? the scenes?)" if all_silent else ""))
    return 1 if bad or all_silent or len(results) < len(asked) else 0


# ---- comparing

def scene_records(label):
    """{scene: its entry of the set's meta.json}"""
    path = "%s/%s/meta.json" % (ROOT, label)
    if not os.path.isfile(path):
        return {}
    with open(path, encoding="utf-8") as f:
        return json.load(f)["scenes"]


def load(path):
    return np.asarray(Image.open(path).convert("RGB"), dtype=np.int16)


def load_pfm(path):
    with open(path, "rb") as f:
        kind, size, scale = f.readline().strip(), f.readline().split(), float(f.readline())
        data = np.frombuffer(f.read(), dtype="<f4" if scale < 0 else ">f4")
    return data.reshape(int(size[1]), int(size[0]), 3 if kind == b"PF" else 1)


def measure(a, b, threshold):
    """The numbers of two pictures of one size."""
    d = np.abs(a - b)
    worst = d.max(axis=2)
    mse = float((d.astype(np.float64) ** 2).mean())

    def outside(p, q):  # (q's pixels outside the range of p's 3 x 3 pixels round them, give or take the threshold)
        im = Image.fromarray(p.astype(np.uint8))
        lo = np.asarray(im.filter(ImageFilter.MinFilter(3)), dtype=np.int16) - threshold
        hi = np.asarray(im.filter(ImageFilter.MaxFilter(3)), dtype=np.int16) + threshold
        return ((q < lo) | (q > hi)).any(axis=2)
    slack = outside(a, b) | outside(b, a)
    return {"max": int(d.max()), "mean": round(float(d.mean()), 4), "differ": round(float((worst > 0).mean()), 6),
            "over": round(float((worst > threshold).mean()), 6), "over_slack": round(float(slack.mean()), 6),
            "psnr": 99.0 if mse == 0 else round(min(99.0, float(10 * np.log10(255 * 255 / mse))), 2),
            "luma_a": round(float(a.mean()), 2), "luma_b": round(float(b.mean()), 2)}


def measure_pair(pa, pb, threshold):
    missing = [p for p in (pa, pb) if not os.path.exists(p)]
    if missing:
        return {"missing": missing}
    a, b = load(pa), load(pb)
    if a.shape != b.shape:
        return {"sizes": [list(a.shape), list(b.shape)]}
    m = measure(a, b, threshold)
    fa, fb = pa[:-4] + ".pfm", pb[:-4] + ".pfm"
    if os.path.exists(fa) and os.path.exists(fb):
        x, y = load_pfm(fa), load_pfm(fb)
        m["float_over"] = 1.0 if x.shape != y.shape else round(float((np.abs(x - y) > 0.05 * np.maximum(x, y) + 0.01).any(axis=2).mean()), 6)
    return m


def measure_all(a, b, args):
    """[(scene, file, numbers)]"""
    items = [(s, f) for s in scenes(args) for f, _ in s.files()]
    with ThreadPoolExecutor(6) as ex:
        numbers = ex.map(lambda i: measure_pair("%s/%s/%s" % (ROOT, a, i[1]), "%s/%s/%s" % (ROOT, b, i[1]), args.threshold), items)
        return [(s, f, m) for (s, f), m in zip(items, numbers)]


def fmt(m):
    if "missing" in m:
        return "missing: " + ", ".join(m["missing"])
    if "sizes" in m:
        return "sizes %s" % m["sizes"]
    return "max %3d  over %.3f%%  with slack %.3f%%  mean %.3f  psnr %.1f%s" % (
        m["max"], 100 * m["over"], 100 * m["over_slack"], m["mean"], m["psnr"], "  float %.3f%%" % (100 * m["float_over"]) if "float_over" in m else "")


def worse(old, new):
    if "over" not in new or "over" not in old:
        return new if "over" not in new else old
    return {k: (min if k == "psnr" else max)(old.get(k, v), v) if k not in ("luma_a", "luma_b") else v for k, v in new.items()}


def repeat(args):
    """Diagnose noise with two launches of each renderer. Does not change the acceptance limits or the noise file."""
    labels = [args.a, args.aa, args.b, args.bb]
    if len(set(labels)) != 4:
        print("repeat needs four distinct captures")
        return 1
    records = [scene_records(label) for label in labels]
    count = errors = exact_a = exact_b = 0
    print("Share of pixels over %d/255. Stable gap requires the two pairs' channel ranges to be disjoint by more than this." % args.threshold)
    print("%-42s %10s %10s %10s %10s  %8s" % ("image", "A vs A", "B vs B", "A vs B", "stable gap", "mean A/B"))
    for s in scenes(args):
        meta = [r.get(s.name, {}) for r in records]
        if any(not m or m.get("problems") or not m.get("exe") for m in meta):
            print("MISSING or failed launch", s.name, [name for name, m in zip(labels, meta) if not m or m.get("problems") or not m.get("exe")])
            errors += 1
            continue
        keys = ("exe", "extra_args", "pre", "look", "single", "mask")
        changed = [key for key in keys if any(meta[i].get(key) != meta[i + 1].get(key) for i in (0, 2))]
        if changed:
            print("REPEAT CHANGED", s.name, changed)
            errors += 1
            continue
        for f, _ in s.files():
            paths = [os.path.join(ROOT, label, f) for label in labels]
            if any(f not in m["pictures"] or not os.path.isfile(p) for m, p in zip(meta, paths)):
                print("MISSING or stale", f)
                errors += 1
                continue
            images = [load(p) for p in paths]
            if len({im.shape for im in images}) > 1 or any(im.mean() < BLACK for im in images):
                print("SIZE or empty image", f)
                errors += 1
                continue
            a, aa, b, bb = images
            exact_a += int(np.array_equal(a, aa))
            exact_b += int(np.array_equal(b, bb))
            # The smallest separation, channel by channel, of the two measured ranges.
            # A large change within one pair can hide a real difference, so this is a
            # diagnostic for investigation only. Always show the raw numbers alongside.
            gap = np.maximum(np.minimum(a, aa) - np.maximum(b, bb), np.minimum(b, bb) - np.maximum(a, aa))
            def pct(d):
                return 100 * (d > args.threshold).any(axis=2).mean()
            ab = np.abs(a - b)
            count += 1
            print("%-42s %9.4f%% %9.4f%% %9.4f%% %9.4f%%  %8.4f" % (
                f, pct(np.abs(a - aa)), pct(np.abs(b - bb)), pct(ab), pct(gap), ab.mean()))
    print("golden repeat %s: %d pictures, identical repeats %d A and %d B, %d errors" % (
        " ".join(labels), count, exact_a, exact_b, errors))
    return int(errors > 0 or count == 0)


def stability(args):
    path = ROOT + "/stability.json"
    data = {}
    if os.path.exists(path):
        with open(path, encoding="utf-8") as f:
            data = json.load(f)
        if not args.only:  # (a whole set: the flat screen's pictures of the headset's scenes are a set of their own)
            data = {k: v for k, v in data.items() if k.endswith(FLAT + ".png") != args.flat}
    seen = {}
    for b in args.labels[1:]:
        for s, f, m in measure_all(args.labels[0], b, args):
            seen[f] = worse(seen[f], m) if f in seen else m
    count = dict.fromkeys(("identical", "steady", "UNSTABLE", "MISSING"), 0)
    for f, m in seen.items():
        word = "MISSING" if "over" not in m else "identical" if m["max"] == 0 else "steady" if m["over"] <= STEADY else "UNSTABLE"
        count[word] += 1
        print("%-9s %-42s %s" % (word, f, fmt(m)))
    data.update(seen)
    with open(path, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=0, sort_keys=True)
    print("golden stability: %d pictures: %s -> %s" % (len(seen), ", ".join("%d %s" % (n, w) for w, n in count.items()), path))
    return 1 if count["MISSING"] else 0


def side_by_side(a, b, path, text):
    diff = np.clip(np.abs(a - b) * 8, 0, 255)
    h, w = a.shape[:2]
    im = Image.new("RGB", (w * 3 + 8, h + 16))
    for i, p in enumerate((a, b, diff)):
        im.paste(Image.fromarray(p.astype(np.uint8)), (i * (w + 4), 16))
    ImageDraw.Draw(im).text((4, 2), text, fill=(255, 255, 255))
    im.save(path)


def compare(args):
    noise, about = {}, [scene_records(args.a), scene_records(args.b)]
    if os.path.exists(ROOT + "/stability.json"):
        with open(ROOT + "/stability.json", encoding="utf-8") as f:
            noise = json.load(f)
    out = "%s/diff_%s_%s" % (ROOT, args.a, args.b)
    os.makedirs(out, exist_ok=True)
    rows, failed, empty = [], 0, 0
    for s, f, m in measure_all(args.a, args.b, args):
        n = noise.get(f, {})
        ok = "over" in m
        mine = [r[s.name] for r in about if s.name in r]
        why = next(("%s is not from the scene's last run (it failed)" % f for r in mine if f not in r["pictures"]), "")
        if len({r.get("look", True) for r in mine}) > 1:
            why = "one set has the flat look (vr_flatlook.cpp), the other not"
        if ok and why:
            failed += 1
            rows.append("FAIL %-42s %s" % (f, why))
            continue
        if ok and max(m["luma_a"], m["luma_b"]) < BLACK:
            empty += 1
            rows.append("EMPTY %-41s both pictures are black" % f)
            continue
        if ok:  # (within the limits, or within 1.5 times the first renderer's own noise)
            ok = (m["over_slack"] <= max(args.limit, 1.5 * n.get("over_slack", 0)) and m["psnr"] >= min(args.psnr, n.get("psnr", 99) - 3)
                  and m.get("float_over", 0) <= max(5 * args.limit, 1.5 * n.get("float_over", 0)))
            if not ok:
                side_by_side(load("%s/%s/%s" % (ROOT, args.a, f)), load("%s/%s/%s" % (ROOT, args.b, f)), out + "/" + f,
                             "%s: %s | %s | difference x8   %s" % (f, args.a, args.b, fmt(m)))
        failed += not ok
        rows.append("%-4s %-42s %s%s" % ("ok" if ok else "FAIL", f, fmt(m), "  (noisy by itself: %.3f%%)" % (100 * n["over"]) if n.get("over", 0) > STEADY else ""))
    for label, r in zip((args.a, args.b), about):
        builds = {x["exe"] for x in (r.get(s.name) for s in scenes(args)) if x and "exe" in x}
        if len(builds) > 1:
            rows.append("NOTE the set %s holds scenes of %d different builds (exe %s)" % (label, len(builds), ", ".join(sorted(builds))))
    count = sum(r.startswith("ok ") for r in rows)
    rows.append("golden compare %s %s: %d passed, %d failed%s; differences: %s" % (args.a, args.b, count, failed, ", %d empty" % empty if empty else "", out))
    print("\n".join(rows if args.all else [r for r in rows if not r.startswith("ok ")]))
    with open(out + "/report.txt", "w", encoding="utf-8") as f:
        f.write("\n".join(rows) + "\n")
    return 1 if failed or (empty and not args.allow_empty) or not count + empty else 0


def sources(args):
    """Which files draw or dispatch in each scene, their start included, by the counts that the set was recorded with."""
    total, about = {}, scene_records(args.a)
    for s in scenes(args):
        files = sorted((about.get(s.name, {}).get("drew") or {}))
        print("%-18s %s" % (s.name, " ".join(files) or "not counted (record --count)"))
        for f in files:
            total.setdefault(f, []).append(s.name)
    print("\nfile: in how many of these scenes")
    for f, where in sorted(total.items(), key=lambda x: (-len(x[1]), x[0])):
        print("  %-34s %2d%s" % (f, len(where), "  " + ", ".join(where) if len(where) <= 6 else ""))
    return 0


def sheet(args):
    files = [f for s in scenes(args) for f, _ in s.files() if not f.endswith("_R.png") and os.path.exists("%s/%s/%s" % (ROOT, args.a, f))]
    os.makedirs(ROOT + "/sheets", exist_ok=True)
    cols, rows, w, h = 5, 4, 384, 384
    for n in range(0, len(files), cols * rows):
        part = files[n:n + cols * rows]
        im = Image.new("RGB", (cols * w, -(-len(part) // cols) * (h + 14)))
        draw = ImageDraw.Draw(im)
        for i, f in enumerate(part):
            p = Image.open("%s/%s/%s" % (ROOT, args.a, f)).convert("RGB")
            p.thumbnail((w, h))
            x, y = (i % cols) * w, (i // cols) * (h + 14)
            im.paste(p, (x, y + 14))
            draw.text((x + 2, y + 1), f[:-4], fill=(255, 255, 0))
        path = "%s/sheets/%s_%d.png" % (ROOT, args.a, n // (cols * rows))
        im.save(path)
        print(path)
    return 0


def show(args):
    chosen = scenes(args)
    for s in chosen:
        print("%-18s %-4s %-5s %2d  %s%s" % (s.name, s.mode, s.base, len(s.files()), s.features, "  [unstable: %s]" % s.unstable if s.unstable else ""))
    print("%d scenes, %d pictures" % (len(chosen), sum(len(s.files()) for s in chosen)))
    return 0


def page(args):
    """Two dumps of vr_gfx_selftest's page (RGBA8, its first row the bottom), judged cell by cell as compare judges a picture."""
    def read(path):
        raw = np.fromfile(path, dtype=np.uint8)
        side = int((raw.size // 4) ** 0.5)
        if side == 0 or side * side * 4 != raw.size:
            sys.exit("golden.py: %s is no square RGBA8 page" % path)
        return raw.reshape(side, side, 4)[::-1].astype(np.int16)
    a, b = read(args.a), read(args.b)
    if a.shape != b.shape:
        sys.exit("golden.py: pages of %d and %d" % (a.shape[0], b.shape[0]))
    for path, p in ((args.a, a), (args.b, b)):
        if int(p[:, :, :3].max()) == int(p[:, :, :3].min()):
            sys.exit("golden.py: nothing is drawn on %s" % path)
    n = a.shape[0] // 8
    bad, same = [], 0
    for cell in range(64):
        y, x = (7 - cell // 8) * n, cell % 8 * n
        pa, pb = a[y:y + n, x:x + n], b[y:y + n, x:x + n]
        same += bool((pa == pb).all())
        for what, qa, qb in (("colour", pa[:, :, :3], pb[:, :, :3]), ("alpha", pa[:, :, 3:].repeat(3, axis=2), pb[:, :, 3:].repeat(3, axis=2))):
            m = measure(qa, qb, args.threshold)
            if m["over_slack"] > args.limit or m["psnr"] < args.psnr:
                bad.append(cell)
                print("FAIL cell %2d %-6s %s" % (cell, what, fmt(m)))
    if args.picture:
        side_by_side(a[:, :, :3], b[:, :, :3], args.picture, "%s | %s | difference x8" % (args.a, args.b))
    print("golden page: %d cells of 64 the same to the bit, %d within the limits, %d failed" % (same, 64 - same - len(set(bad)), len(set(bad))))
    return 1 if bad else 0


def lane_ready(args):
    prepare_lane(args.tree, args.base, args.lane)
    print("bases/%s/%s.lane%d is ready" % (args.tree, args.base, args.lane))
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    commands = {}
    for name, fn in (("list", show), ("record", record), ("stability", stability), ("repeat", repeat), ("compare", compare), ("sheet", sheet), ("sources", sources)):
        commands[name] = sub.add_parser(name)
        commands[name].set_defaults(fn=fn)
        commands[name].add_argument("--only", default="", help="a regular expression of scene names")
        commands[name].add_argument("--flat", action="store_true", help="the headset's scenes on the flat screen")
    p = sub.add_parser("lane")
    p.set_defaults(fn=lane_ready)
    p.add_argument("tree")
    p.add_argument("lane", type=int)
    p.add_argument("base", nargs="?", default="qbase")
    p = sub.add_parser("page")
    p.set_defaults(fn=page)
    p.add_argument("a")
    p.add_argument("b")
    p.add_argument("picture", nargs="?", help="a PNG: both and their difference")
    p.add_argument("--threshold", type=int, default=8)
    p.add_argument("--limit", type=float, default=0.002)
    p.add_argument("--psnr", type=float, default=38.0)
    p = commands["record"]
    p.add_argument("--label", required=True)
    p.add_argument("--jobs", type=int, default=4)
    p.add_argument("--first-lane", type=int, default=FIRST_LANE)
    p.add_argument("--tree", default="vulkan")
    p.add_argument("--extra-args", default="", help="for the game's command line (the renderer)")
    p.add_argument("--env", nargs="*", default=[])
    p.add_argument("--pre", default="", help="game commands before each scene's")
    p.add_argument("--expect", default="", help="a regular expression that the game's log must match (the renderer's line)")
    p.add_argument("--to-end", action="store_true", help="the game quits by itself, with exit code 0 (for --expect of a line of its shutdown)")
    p.add_argument("--files", nargs="*", default=[], help="the reference tree: only these source files draw (names, or lists in .txt files)")
    p.add_argument("--without", nargs="*", default=[], help="the reference tree: every source file but these draws")
    p.add_argument("--single", action="store_true", help="both eyes in one pass (vr_stereo_single 1)")
    p.add_argument("--count", action="store_true", help="the reference tree: which files drew, for golden.py sources")
    p.add_argument("--pipelines", action="store_true", help="the reference tree: every draw's state into <label>/pipelines/ (pipelines.py)")
    commands["stability"].add_argument("labels", nargs="+")
    for name in ("compare", "sheet", "sources"):
        commands[name].add_argument("a")
    commands["compare"].add_argument("b")
    for label in ("a", "aa", "b", "bb"):
        commands["repeat"].add_argument(label)
    for name in ("stability", "compare", "repeat"):
        commands[name].add_argument("--threshold", type=int, default=8)
    commands["compare"].add_argument("--limit", type=float, default=0.002)
    commands["compare"].add_argument("--psnr", type=float, default=38.0)
    commands["compare"].add_argument("--allow-empty", action="store_true", help="two black pictures don't fail the run")
    commands["compare"].add_argument("--all", action="store_true", help="print the pictures that pass too")
    args = ap.parse_args()
    return args.fn(args)


if __name__ == "__main__":
    sys.exit(main())
