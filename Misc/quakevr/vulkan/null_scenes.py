#!/usr/bin/env python3
"""null_scenes.py -- every golden scene (golden_scenes.py) started, played through its own script and 200 frames more, and
quit, with whatever renders in the tree now. No picture is judged (what isn't ported yet is black): only that the game gets
through the scene and out again by itself with exit code 0, says nothing it shouldn't, and that every picture asked for was written.

  python Misc/quakevr/vulkan/null_scenes.py <tree> [--only RE] [--jobs 2] [--frames 200] [--undrawn] [--flat] [--pre "cmd;cmd"]
                                            [--extra-args "-vkallpasses"]
The window is hidden, but the renderer runs as in play: every pass is gathered and drawn into nothing. --undrawn: as the
undrawn tests run (run.sh -NoDraw), the screen never updated. --flat: the headset's scenes on the
flat screen, as golden.py --flat. --part 1/3: every third scene, for runs side by side.
A line a scene; ends on "null_scenes: N passed, M failed". All 64 take about ten minutes with two games at once.
"""
import argparse
import os
import queue
import re
import subprocess
import sys
import threading
import time

import golden
import lane_links

FILTER = golden.LOG_FILTER + r"|^GL_RENDERER|^VK_DEVICE|^qvk:|NULL_DONE"
BAD = re.compile(golden.BAD_LINES.pattern + r"|^(?:Host_Error.*|qvk: .*|.*GL error.*|.*framebuffer incomplete.*|.*[Ss]hader.*failed.*)$", re.M)


def commands(scene, args):
    text = scene.commands(args.pre)
    if scene.until:  # (a test of the game's, which goes on by itself for as long as it needs: under 3000 frames)
        return text + ";wait%d;echo NULL_DONE;echo GOLDEN_DONE;toggleconsole;quit" % max(3000, args.frames)
    done = "echo GOLDEN_DONE"
    assert text.count(done) == 1
    return text.replace(done, "wait%d;echo NULL_DONE;%s" % (args.frames, done))


def run(scene, args, lane):
    t0 = time.time()
    extra = " ".join(x for x in (args.extra_args, "-flatscreenmode -noudp" if scene.mode == "flat" else "") if x)
    script = commands(scene, args)
    if args.undrawn:  # (its pictures would make run.sh draw)
        script = ";".join(c for c in script.split(";") if c != "screenshot" and not c.startswith("vr_eyeshot"))
    cmd = [golden.BASH, golden.KIT + "/run.sh", args.tree, "-NoDraw" if args.undrawn else "-Draw", "-Base", scene.base, "-Script", script,
           "-Timeout", str(scene.timeout + 60), "-Filter", FILTER] + (["-ExtraArgs", extra] if extra else [])  # (no -QuitOn: it ends the game before its shutdown)
    env = dict({"SLOTS": "6"}, **os.environ)
    env["QVR_LANE"] = str(lane)
    p = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace", check=False)
    text = p.stdout + p.stderr
    os.makedirs(args.logs, exist_ok=True)
    with open("%s/%s.log" % (args.logs, scene.name), "w", encoding="utf-8") as f:
        f.write(text)
    # run.sh's own line. TIMEOUT, a crash's code, or none when no game was started: the console is an older run's then
    ended = re.findall(r"^(?:exit=\S*|TIMEOUT.*)", text, re.M)
    if ended != ["exit=0"]:
        return ["it didn't end by itself with exit=0: %s" % ("; ".join(ended) or "no game ran")] + sorted(set(BAD.findall(text)))[:4], time.time() - t0
    with open("%s/bases/%s/%s.lane%d/qconsole.log" % (golden.KIT, args.tree, scene.base, lane), encoding="utf-8", errors="replace") as f:
        console = f.read()
    problems = [] if re.search(r"^NULL_DONE", console, re.M) else ["it never got to the end of its frames"]
    if scene.until and not re.search(scene.until, console):
        problems.append("no line like %r" % scene.until)
    wrote = len(re.findall(r"^Wrote (?:eyeshots|screenshots)/\S+\.png", console, re.M))
    if not args.undrawn and not scene.until and wrote != len(scene.files()):
        problems.append("%d pictures of %d" % (wrote, len(scene.files())))
    problems += sorted(set(BAD.findall(text + "\n" + console)))[:4]
    return problems, time.time() - t0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tree")
    ap.add_argument("--only", default="")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--first-lane", type=int, default=51)
    ap.add_argument("--frames", type=int, default=200)
    ap.add_argument("--part", default="1/1")
    ap.add_argument("--flat", action="store_true")
    ap.add_argument("--undrawn", action="store_true")
    ap.add_argument("--pre", default="")
    ap.add_argument("--extra-args", default="")
    args = ap.parse_args()
    args.logs = "%s/%s/scratch/null_scenes" % (golden.AGENTS, args.tree)
    part, parts = (int(x) for x in args.part.split("/"))
    for lane in range(args.first_lane, args.first_lane + args.jobs):
        for base in {s.base for s in golden.scenes(args)}:
            lane_links.link(args.tree, base, lane)
    todo = queue.Queue()
    asked = golden.scenes(args)[part - 1 :: parts]
    for s in asked:
        todo.put(s)
    results, lock = [], threading.Lock()

    def worker(lane):
        while True:
            try:
                s = todo.get_nowait()
            except queue.Empty:
                return
            problems, seconds = run(s, args, lane)
            with lock:
                results.append(not problems)
                print("null_scenes: %s %-18s %5.1f s%s" % ("FAIL" if problems else "PASS", s.name, seconds, "  " + "; ".join(problems) if problems else ""), flush=True)

    threads = [threading.Thread(target=worker, args=(args.first_lane + i,)) for i in range(max(1, args.jobs))]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    print("null_scenes: %d passed, %d failed" % (sum(results), len(asked) - sum(results)))  # (a scene without a result failed)
    return 0 if asked and sum(results) == len(asked) else 1


if __name__ == "__main__":
    sys.exit(main())
