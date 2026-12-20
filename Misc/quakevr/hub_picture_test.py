#!/usr/bin/env python3
"""hub_picture_test.py <agent>: the hub's teleporter showing the place it leads to (hubportal, ROUND28).

Driven through -cmdinbox (as hub_start_test.py): the picture is packed, written and read on the job pool, so each step
waits for the game's own line. Its own cache folder (vr_cache_dir: <tree>/scratch/hub_picture_cache), kept between
runs; the pictures there are cut in half first, so a run starts with none, or with damaged ones.

  1. the hub, no picture (or a damaged one): the shimmer;
  2. Quake's start entered: the picture taken, packed and kept;
  3. the hub again: the gate draws it (the gate's pixels against the same view with it hidden);
  4. Scourge of Armagon chosen: never Quake's picture, the shimmer; Quake chosen again: its picture back;
  5. Scourge of Armagon's start entered: its own picture, another one than Quake's;
  6. Quake's start entered again: kept already, not taken anew;
  7. Arena Mode chosen (hubmode): never Quake's or Armagon's picture, the shimmer; the arena entered: its own picture.
  8. Quake's made in advance (vr_gate_pictures id1, as Setup does: gate_pictures_test.py): another file, the same place,
     shown by the gate as soon as it is made; a visit then keeps it.
The tips are off: the torches' hangs before the gate in a window shot (never in the gate's picture: tutorial_steps_test.sh).
Ends "hub_picture_test: N passed, M failed". Needs Scourge of Armagon's data (the kit's qbase finds the rerelease).
"""
import os
import re
import subprocess
import sys
import time
from pathlib import Path

import numpy as np
from PIL import Image

import qvrtest

FRONT = "god;notarget;setpos -1150 -110 154 0 90 0"  # (the gate straight ahead, filling the window's middle)


def gate(path):
    """The gate's pixels in a window shot from FRONT: the middle of its opening."""
    img = np.asarray(Image.open(path).convert("RGB"), np.float32)
    h, w = img.shape[:2]
    return img[int(h * 0.25):int(h * 0.8), int(w * 0.37):int(w * 0.63)]


def apart(a, b):
    """How far two gates' pictures are: the mean difference of blocks of pixels (the shimmer's stars averaged out)."""
    def blocks(i):
        n = 40
        h, w = i.shape[0] // n * n, i.shape[1] // n * n
        return i[:h, :w].reshape(h // n, n, w // n, n, 3).mean((1, 3))
    return float(np.abs(blocks(a) - blocks(b)).mean())


def main():
    agent = sys.argv[1] if len(sys.argv) > 1 else "round28"
    tree = qvrtest.tree(agent)
    cache = Path(tree) / "scratch" / "hub_picture_cache"
    cache.mkdir(parents=True, exist_ok=True)
    for p in cache.glob("gatepictures/*/*.gpc"):
        data = p.read_bytes()
        p.write_bytes(data[:len(data) // 2])
    inbox = tree + "/scratch/hub_picture_inbox.txt"
    out = tree + "/scratch/hub_picture_run.txt"
    game = qvrtest.game_dir(agent)
    log_path = game + "/qconsole.log"
    open(inbox, "w").close()
    run = subprocess.Popen([qvrtest.BASH, qvrtest.KIT + "/run.sh", agent, "-Script",
                            "vr_log_flush_frames 1;developer 1;vr_tips 0;vr_cache_dir %s;vr_activestartpaknameidx 0;map vrstart;"
                            "wait10;echo HP_READY" % cache.as_posix(),
                            "-ExtraArgs", "-cmdinbox " + inbox, "-Timeout", "600", "-Filter", "."],
                           stdout=open(out, "w"), stderr=subprocess.STDOUT)
    started = time.time()
    state = {"at": 0, "n": 0, "maps": 0}

    def log():
        try:
            if os.path.getmtime(log_path) < started:
                return ""
            return open(log_path, encoding="latin1").read()
        except OSError:
            return ""

    def wait_for(pattern, limit=120.0):
        """The log's next match after the last one waited for (the harness's safety net: a limit, never a sleep)."""
        end = time.time() + limit
        while time.time() < end:
            m = re.compile(pattern).search(log(), state["at"])
            if m:
                state["at"] = m.end()
                return m
            if run.poll() is not None:
                return None
            time.sleep(0.1)
        return None

    def send(line):
        parts = []
        for c in line.split(";"):
            m = re.fullmatch(r"wait(\d+)", c.strip())
            parts += qvrtest.waits(int(m.group(1))) if m else [c]
        with open(inbox, "a") as f:
            f.write(";".join(parts) + "\n")

    def shown():
        """vr_gate_picture's line: (wanted, shown)."""
        send("vr_gate_picture")
        m = wait_for(r"gate picture: gate (.*?), wanted (.*), shown (\w+)")
        return (m.group(2), m.group(3), m.group(1)) if m else ("?", "?", "?")

    def shot():
        send("%s;wait60;screenshot" % FRONT)  # (the fade is 0.5 s: 36 frames)
        m = wait_for(r"Wrote (screenshots/\S+\.png)")
        state["n"] += 1
        send("wait5;echo HP_SHOT%d" % state["n"])
        wait_for("HP_SHOT%d" % state["n"])
        return gate(os.path.join(game, "quakevr", m.group(1))) if m else None

    def go(name):
        # (then the search goes back to where it was sent: the gate's lines come before or after the echo)
        sent = state["at"]
        state["maps"] += 1
        send("map %s;wait10;echo HP_MAP_%d" % (name, state["maps"]))
        there = wait_for("HP_MAP_%d\\b" % state["maps"]) is not None
        state["at"] = sent
        return there

    tally = qvrtest.Tally("hub_picture_test")
    check = tally.check

    try:
        qvrtest.wait_began(run, log_path, started)
        if check(wait_for("HP_READY", 200) is not None, "vrstart loaded"):
            send("wait150;echo HP_LOOKED")  # (over the second in which a damaged file is read and dropped)
            wait_for("HP_LOOKED")
            wanted, what, where = shown()
            check(where != "none", "the hub's gate found (%s)" % where)
            check(wanted.startswith("id1/start") and what == "none", "no picture yet: %s, %s" % (wanted, what))

            check(go("start"), "Quake's start entered")
            check(wait_for(r"gate picture: id1/start.* packed, [1-9]") is not None, "its picture taken and kept")

            check(go("vrstart"), "the hub again")
            check(wait_for(r"gate picture: id1/start.* shown") is not None, "the picture read")
            quake = shot()
            send("vr_gate_picture off")
            shimmer = shot()
            send("vr_gate_picture on")
            again = shot()
            d, same = apart(quake, shimmer), apart(quake, again)
            check(d > 6.0 and d > 4.0 * same, "the gate draws it: %.1f from the shimmer, %.1f from itself" % (d, same))

            send("vr_activestartpaknameidx 1;wait90;echo HP_OTHER")
            wait_for("HP_OTHER")
            wanted, what, _ = shown()
            check(wanted.startswith("hipnotic/start") and what == "none", "Armagon chosen: %s, %s" % (wanted, what))
            other = shot()
            d, q = apart(other, shimmer), apart(other, quake)
            check(q > 6.0 and q > 2.0 * d, "the shimmer, not Quake's picture: %.1f from it, %.1f from the picture" % (d, q))
            send("vr_activestartpaknameidx 0")
            check(wait_for(r"gate picture: id1/start.* shown") is not None, "Quake chosen again: its picture back")

            send("vr_activestartpaknameidx 1")
            check(go("start"), "Armagon's start entered")
            check(wait_for(r"gate picture: hipnotic/start.* packed, [1-9]") is not None, "its own picture taken")
            go("vrstart")
            send("vr_activestartpaknameidx 1")
            check(wait_for(r"gate picture: hipnotic/start.* shown") is not None, "the hub shows Armagon's")
            armagon = shot()
            d = apart(armagon, quake)
            check(d > 6.0, "another picture than Quake's: %.1f apart" % d)

            send("vr_activestartpaknameidx 0")
            check(go("start"), "Quake's start entered again")
            m = wait_for(r"gate picture: id1/start.* (is kept already|taken)")
            check(m is not None and m.group(1) == "is kept already", "its picture kept, not taken anew")

            go("vrstart")
            check(wait_for(r"gate picture: id1/start.* shown") is not None, "the hub: Quake's shown")
            send("vr_activestartpaknameidx 100;wait90;echo HP_ARENA")
            wait_for("HP_ARENA")
            wanted, what, _ = shown()
            check(wanted.startswith("id1/vrarena") and what == "none", "Arena Mode chosen: %s, %s" % (wanted, what))
            other = shot()
            d, q, a = apart(other, shimmer), apart(other, quake), apart(other, armagon)
            check(min(q, a) > 6.0 and min(q, a) > 2.0 * d,
                  "the shimmer, no other map's picture: %.1f from it, %.1f and %.1f from Quake's and Armagon's" % (d, q, a))
            check(go("vrarena"), "the arena entered")
            check(wait_for(r"gate picture: id1/vrarena.* packed, [1-9]") is not None, "its own picture taken")
            go("vrstart")
            check(wait_for(r"gate picture: id1/vrarena.* shown") is not None, "the hub shows the arena's")
            arena = shot()
            q, a, d = apart(arena, quake), apart(arena, armagon), apart(arena, shimmer)
            check(min(q, a, d) > 6.0, "its own picture: %.1f from Quake's, %.1f from Armagon's, %.1f from the shimmer" % (q, a, d))
            send("vr_activestartpaknameidx 0")
            check(wait_for(r"gate picture: id1/start.* shown") is not None, "Quake chosen again: its picture back")

            # (two of his clocks: the visit's picture has his settings and moment, the one in advance the defaults')
            check(go("vrstart"), "the hub once more")
            check(wait_for(r"gate picture: id1/start.* shown") is not None, "Quake's picture, from the visit")
            visit, files = shot(), {f: f.read_bytes() for f in cache.glob("gatepictures/*/*.gpc")}
            send("vr_gate_pictures id1")
            check(wait_for(r"Hub pictures: 1 of 1: Quake", 240) is not None, "made in advance")
            check(wait_for(r"gate picture: id1/start.* shown", 240) is not None, "the gate shows it, the hub not left")
            changed = [f.name for f in cache.glob("gatepictures/*/*.gpc") if files.get(f) != f.read_bytes()]
            check(len(changed) == 1, "one file made anew: %s" % changed)
            d = apart(shot(), visit)
            check(d < 6.0, "the place as the visit showed it: %.1f apart" % d)
            wait_for(r"Hub pictures: 1 made", 60)
            check(go("start"), "Quake's start entered")
            m = wait_for(r"gate picture: id1/start.* (is kept already|taken)")
            check(m is not None and m.group(1) == "is kept already", "the one made in advance kept")
    finally:
        send("reset vr_tips;disconnect;quit")
    try:
        run.wait(timeout=60)
    except subprocess.TimeoutExpired:
        check(False, "the game quit")
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main())
