#!/usr/bin/env python3
"""golden.py -- the golden image set of the Vulkan migration: every renderer feature drawn in fixed scenes
(golden_scenes.py), saved as PNGs, and two such sets compared (docs/vr-port/vulkan/MAP_TESTS.md).

  python golden.py list [--only RE]             the scenes, what each exercises
  python golden.py record --label vk --extra-args "-vulkan" [--only RE] [--jobs 4] [--tree vulkan] [--env K=V ...] [--pre "cmd;cmd"]
                                                runs the tree's game, writes <root>/<label>/<scene>__<shot>[_L|_R].png
  python golden.py stability gl gl_b [gl_c...]  sets of ONE renderer against the first: its own noise -> <root>/stability.json
  python golden.py compare gl vk [--only RE]    two renderers, judged against that noise; exit 1 on a difference
  python golden.py sheet gl [--only RE]         contact sheets of a set (<root>/sheets/<label>_<n>.png)

A scene is one game: a mock headset (both eyes, 1024 square, vr_eyeshot) or the flat screen (960x540, screenshot), the
clock fixed (vr_fixed_frames 1, run.ps1), the server's and the particles' random numbers seeded, the last dither off,
dynamic resolution and foveation off unless the scene is about them. At most 4 games at once, each in a lane (a game
folder) of its own. --pre: commands before each scene's (a preset: "vr_standalone_preset 2"). --expect: a line the log
must have, so that a set asked of one renderer isn't drawn by another unnoticed.

Compared per picture: the largest difference of a channel, the share of pixels that differ by more than --threshold of
255, the same with a tolerance of one pixel in place (an edge rasterised one pixel off isn't counted), the mean
difference, the PSNR; a scene's float picture (.pfm) by its share of pixels more than 5% apart. A picture that fails
gets <root>/diff_<a>_<b>/<picture>.png: a, b, their difference times 8. Nothing is ever deleted.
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
STEADY = 0.0005  # the share of pixels past the threshold up to which a picture counts as steady from run to run
LOG_FILTER = r"^Wrote (eyeshots|screenshots)/|ENGINE|exit=|TIMEOUT|Unknown command|couldn't|can't find|rror|not found"
BAD_LINES = re.compile(r"^(?:ENGINE.*|TIMEOUT.*|Unknown command.*|.*VUID-.*|.*SYNC-HAZARD.*)$", re.M)


class Scene:
    def __init__(self, name, features, script, mode, base, timeout, unstable, until):
        self.until = until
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

    def commands(self, pre):
        first = ["sv_random_seed 1", "vr_particle_seed 1", "vr_dither 0", "vr_dynres 0", "con_notifytime 0", "vr_tips 0"]
        if self.mode == "vr":
            first += ["vr_foveated 0", "vr_mock_eye_size 1024", "vr_mirror_hz 0", "vr_gate_picture off"]  # (the hub gate's still: from the disk, if an earlier run made it)
        return ";".join(first + ([pre] if pre else []) + [self.script] + ([] if self.until else ["echo GOLDEN_DONE", "toggleconsole", "quit"]))

    def files(self):
        """[(file name, kind)]"""
        out = []
        for label, kind in self.shots:
            out += [("%s__%s%s.png" % (self.name, label, e), kind) for e in (("",) if kind == "win" else ("_L", "_R"))]
        return out


def scenes(only):
    return [s for s in (Scene(**d) for d in golden_scenes.SCENES) if not only or re.search(only, s.name)]


# ---- recording

def copy(src, dst):
    with open(src, "rb") as f, open(dst, "wb") as g:
        g.write(f.read())


def record_one(scene, args, lane, out):
    """Runs a scene's game, files its pictures into `out`."""
    t0 = time.time()
    extra = " ".join(x for x in (args.extra_args, "-flatscreenmode -noudp" if scene.mode == "flat" else "") if x)
    cmd = [BASH, KIT + "/run.sh", args.tree, "-Draw", "-Base", scene.base, "-Script", scene.commands(args.pre), "-Timeout",
           str(scene.timeout), "-QuitOn", scene.until or "GOLDEN_DONE", "-Filter", LOG_FILTER] + (["-ExtraArgs", extra] if extra else [])
    env = dict({"SLOTS": "6"}, **os.environ)  # (slots.sh: six games at once on this PC, the other sessions' counted)
    env.update({"QVR_LANE": str(lane)}, **dict(e.split("=", 1) for e in args.env))
    p = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    text = p.stdout + p.stderr
    os.makedirs(out + "/logs", exist_ok=True)
    with open("%s/logs/%s.log" % (out, scene.name), "w", encoding="utf-8") as f:
        f.write(text)
    base = "%s/bases/%s/%s.lane%d" % (KIT, args.tree, scene.base, lane)
    game = base + "/quakevr/"
    with open(base + "/qconsole.log", encoding="utf-8", errors="replace") as f:  # (the whole log: run.ps1 leaves out what is before autoexec.cfg)
        console = f.read()
    wrote = re.findall(r"^Wrote ((?:eyeshots|screenshots)/\S+\.png)", text, re.M)
    want = scene.files()
    problems = [] if len(wrote) == len(want) else ["%d pictures of %d" % (len(wrote), len(want))]
    for src, (name, kind) in zip(wrote, want):
        try:
            copy(game + src, out + "/" + name)
            if kind == "hdr":
                copy(game + src[:-4] + ".pfm", out + "/" + name[:-4] + ".pfm")
            luma = float(load(out + "/" + name).mean())
            if luma < 0.3:
                problems.append("%s is black (mean %.2f)" % (name, luma))
        except OSError as e:
            problems.append(str(e))
    problems += sorted(set(BAD_LINES.findall(text + "\n" + console)))[:4]
    if args.expect and not re.search(args.expect, console):
        problems.append("the log has no line like %r: drawn by another renderer?" % args.expect)
    renderer = re.search(r"^(?:GL_RENDERER|VK_DEVICE):.*", console, re.M)
    return {"scene": scene.name, "seconds": round(time.time() - t0, 1), "pictures": [n for n, _ in want[:len(wrote)]], "problems": problems,
            "renderer": renderer.group(0) if renderer else ""}


def record(args):
    out = "%s/%s" % (ROOT, args.label)
    os.makedirs(out, exist_ok=True)
    todo = queue.Queue()
    for s in sorted(scenes(args.only), key=lambda s: -s.timeout):
        todo.put(s)
    results, lock, t0 = [], threading.Lock(), time.time()

    def worker(lane):
        while True:
            try:
                s = todo.get_nowait()
            except queue.Empty:
                return
            r = record_one(s, args, lane, out)
            with lock:
                results.append(r)
                print("%-18s %5.1f s  %d pictures%s" % (r["scene"], r["seconds"], len(r["pictures"]),
                                                        "  PROBLEM: " + "; ".join(r["problems"]) if r["problems"] else ""), flush=True)
    threads = [threading.Thread(target=worker, args=(args.first_lane + i,)) for i in range(max(1, min(args.jobs, 4)))]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    tree = "%s/%s" % (AGENTS, args.tree)
    git = subprocess.run(["git", "-C", tree, "log", "-1", "--format=%H %cd"], capture_output=True, text=True).stdout.strip()
    with open(tree + "/build/win-release/ironwail.exe", "rb") as f:
        exe = hashlib.sha256(f.read()).hexdigest()
    meta_path = out + "/meta.json"
    meta = {"scenes": {}}
    if os.path.exists(meta_path):
        with open(meta_path, encoding="utf-8") as f:
            meta = json.load(f)
    meta.update(label=args.label, commit=git, exe_sha256=exe, extra_args=args.extra_args, env=args.env, pre=args.pre,
                recorded=time.strftime("%Y-%m-%d %H:%M:%S"))
    for r in results:
        meta["scenes"][r["scene"]] = r
    with open(meta_path, "w", encoding="utf-8") as f:
        json.dump(meta, f, indent=1)
    bad = [r["scene"] for r in results if r["problems"]]
    print("golden record %s: %d scenes, %d pictures, %d with problems%s, %.0f s -> %s" % (
        args.label, len(results), sum(len(r["pictures"]) for r in results), len(bad), " (" + ", ".join(bad) + ")" if bad else "",
        time.time() - t0, out))
    return 1 if bad else 0


# ---- comparing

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


def measure_all(a, b, only, threshold):
    """[(scene, file, numbers)]"""
    items = [(s, f) for s in scenes(only) for f, _ in s.files()]
    with ThreadPoolExecutor(6) as ex:
        numbers = ex.map(lambda i: measure_pair("%s/%s/%s" % (ROOT, a, i[1]), "%s/%s/%s" % (ROOT, b, i[1]), threshold), items)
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


def stability(args):
    path = ROOT + "/stability.json"
    data = {}
    if args.only and os.path.exists(path):
        with open(path, encoding="utf-8") as f:
            data = json.load(f)
    seen = {}
    for b in args.labels[1:]:
        for s, f, m in measure_all(args.labels[0], b, args.only, args.threshold):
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
    noise = {}
    if os.path.exists(ROOT + "/stability.json"):
        with open(ROOT + "/stability.json", encoding="utf-8") as f:
            noise = json.load(f)
    out = "%s/diff_%s_%s" % (ROOT, args.a, args.b)
    os.makedirs(out, exist_ok=True)
    rows, failed = [], 0
    for s, f, m in measure_all(args.a, args.b, args.only, args.threshold):
        n = noise.get(f, {})
        ok = "over" in m
        if ok:  # (within the limits, or within 1.5 times the first renderer's own noise)
            ok = (m["over_slack"] <= max(args.limit, 1.5 * n.get("over_slack", 0)) and m["psnr"] >= min(args.psnr, n.get("psnr", 99) - 3)
                  and m.get("float_over", 0) <= max(5 * args.limit, 1.5 * n.get("float_over", 0)))
            if not ok:
                side_by_side(load("%s/%s/%s" % (ROOT, args.a, f)), load("%s/%s/%s" % (ROOT, args.b, f)), out + "/" + f,
                             "%s: %s | %s | difference x8   %s" % (f, args.a, args.b, fmt(m)))
        failed += not ok
        rows.append("%-4s %-42s %s%s" % ("ok" if ok else "FAIL", f, fmt(m), "  (noisy by itself: %.3f%%)" % (100 * n["over"]) if n.get("over", 0) > STEADY else ""))
    rows.append("golden compare %s %s: %d passed, %d failed; differences: %s" % (args.a, args.b, len(rows) - failed, failed, out))
    print("\n".join(rows if args.all else [r for r in rows if not r.startswith("ok ")]))
    with open(out + "/report.txt", "w", encoding="utf-8") as f:
        f.write("\n".join(rows) + "\n")
    return 1 if failed else 0


def sheet(args):
    files = [f for s in scenes(args.only) for f, _ in s.files() if not f.endswith("_R.png") and os.path.exists("%s/%s/%s" % (ROOT, args.a, f))]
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
    chosen = scenes(args.only)
    for s in chosen:
        print("%-18s %-4s %-5s %2d  %s%s" % (s.name, s.mode, s.base, len(s.files()), s.features, "  [unstable: %s]" % s.unstable if s.unstable else ""))
    print("%d scenes, %d pictures" % (len(chosen), sum(len(s.files()) for s in chosen)))
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    commands = {}
    for name, fn in (("list", show), ("record", record), ("stability", stability), ("compare", compare), ("sheet", sheet)):
        commands[name] = sub.add_parser(name)
        commands[name].set_defaults(fn=fn)
        commands[name].add_argument("--only", default="", help="a regular expression of scene names")
    p = commands["record"]
    p.add_argument("--label", required=True)
    p.add_argument("--jobs", type=int, default=4)
    p.add_argument("--first-lane", type=int, default=FIRST_LANE)
    p.add_argument("--tree", default="vulkan")
    p.add_argument("--extra-args", default="", help="for the game's command line (the renderer)")
    p.add_argument("--env", nargs="*", default=[])
    p.add_argument("--pre", default="", help="game commands before each scene's")
    p.add_argument("--expect", default="", help="a regular expression that the game's log must match (the renderer's line)")
    commands["stability"].add_argument("labels", nargs="+")
    for name in ("compare", "sheet"):
        commands[name].add_argument("a")
    commands["compare"].add_argument("b")
    for name in ("stability", "compare"):
        commands[name].add_argument("--threshold", type=int, default=8)
    commands["compare"].add_argument("--limit", type=float, default=0.002)
    commands["compare"].add_argument("--psnr", type=float, default=38.0)
    commands["compare"].add_argument("--all", action="store_true", help="print the pictures that pass too")
    args = ap.parse_args()
    return args.fn(args)


if __name__ == "__main__":
    sys.exit(main())
