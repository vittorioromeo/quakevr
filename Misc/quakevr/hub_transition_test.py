#!/usr/bin/env python3
"""hub_transition_test.py <agent> [flat|vr]: stepping into the hub's portal (hubgate, ROUND28; vr_gatetransition.cpp).

On a flat screen (or in the mock headset): the player walks into the portal with no picture of the place yet (the
violet), then with one (the picture; a headset keeps the violet), into Arena Mode and into a campaign with a game folder
of its own; the view is covered before the load, and free again after it. Ways that bring no map (a campaign that is
refused, a map that isn't there) leave nothing over the view. An ordinary level change has no cover.

Every step waits for the game's own line. Its own cache folder (vr_cache_dir: <tree>/scratch/hub_transition_cache_<mode>).
Ends "hub_transition_test: N passed, M failed".
"""
import os
import re
import subprocess
import sys
import time
from pathlib import Path

import qvrtest

WALK = "setpos -1150 -24 154 0 90 0;noclip 0;+forward"  # (south of the arch, facing it)


def main():
    agent = sys.argv[1] if len(sys.argv) > 1 else "round28"
    flat = not (len(sys.argv) > 2 and sys.argv[2] == "vr")
    mode = "flat" if flat else "vr"
    tree = qvrtest.tree(agent)
    cache = Path(tree) / "scratch" / ("hub_transition_cache_" + mode)
    cache.mkdir(parents=True, exist_ok=True)
    for p in cache.glob("gatepictures/*/*.gpc"):  # (damaged: as none, until taken again)
        p.write_bytes(p.read_bytes()[:64])
    inbox = "%s/scratch/hub_transition_inbox_%s.txt" % (tree, mode)
    log_path = qvrtest.game_dir(agent) + "/qconsole.log"
    open(inbox, "w").close()
    extra = "-cmdinbox " + inbox + (" -flatscreenmode" if flat else "")
    run = subprocess.Popen([qvrtest.BASH, qvrtest.KIT + "/run.sh", agent, "-Script",
                            "vr_log_flush_frames 1;developer 1;vr_cache_dir %s;vr_activestartpaknameidx 0;map vrstart;"
                            "wait10;echo HT_READY" % cache.as_posix(),
                            "-ExtraArgs", extra, "-Timeout", "600", "-Filter", "."],
                           stdout=open("%s/scratch/hub_transition_run_%s.txt" % (tree, mode), "w"), stderr=subprocess.STDOUT)
    started = time.time()
    state = {"at": 0, "n": 0}

    def log():
        try:
            return open(log_path, encoding="latin1").read() if os.path.getmtime(log_path) >= started else ""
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

    def mark():
        """Everything sent before is done; the log up to here since the last mark."""
        state["n"] += 1
        before = state["at"]
        send("wait5;echo HT_MARK_%d." % state["n"])
        wait_for(r"HT_MARK_%d\." % state["n"])
        return log()[before:state["at"]]

    tally = qvrtest.Tally("hub_transition_test")
    check = tally.check

    def idle(what):
        send("vr_gate_step;vr_comfort_fade_info")
        m = wait_for(r"gate transition: (\w+), \w+, (\d+) done, (\d+) with no map")
        b = wait_for(r"comfortfade: .* blend alpha ([\d.]+)")
        check(m is not None and m.group(1) == "idle" and b is not None and float(b.group(1)) < 0.5,
              "%s: nothing over the view (%s, blend %s)" % (what, m and m.group(1), b and b.group(1)))

    def hub(choice):
        state["hub"] = state["at"]
        send("-forward;map vrstart;vr_activestartpaknameidx %d;wait30" % choice)
        mark()

    def through(how, what, cover, arrival):
        """The portal taken with `how`: covered, loaded, arrived, uncovered, in that order."""
        send(how)
        m = wait_for(r"gate transition: stepping in \((.*?)\): (.*)")
        check(m is not None and m.group(1) == cover, "%s: stepping in, %s (%s)" % (what, cover, m and m.group(1)))
        m = wait_for(r"gate transition: covered ([\d.]+) s after")
        check(m is not None, "%s: covered before the load (%s s)" % (what, m and m.group(1)))
        m = wait_for(r"gate transition: arrived in (\w+), the load ([\d.]+) s")
        check(m is not None and re.fullmatch(arrival, m.group(1)) is not None, "%s: arrived in %s" % (what, m and m.group(1)))
        check(wait_for(r"gate transition: over") is not None, "%s: the map uncovered" % what)
        send("-forward")
        idle(what)

    def shown():
        """The arch has its picture (read on the pool: a step before that rightly takes the violet)."""
        state["at"] = state["hub"]
        check(wait_for(r"gate picture: id1/start.* shown") is not None, "the arch shows its picture")

    picture = "the picture" if flat else "violet"
    try:
        if check(wait_for("HT_READY", 1200) is not None, "vrstart loaded"):
            send("wait150")
            mark()
            if not flat:
                send("vr_gate_step eyes")
                m = wait_for(r"gate transition: eyes filled (\d), (\d+) (\d+) (\d+)")
                rgb = [int(v) for v in m.groups()[1:]] if m else [0, 0, 0]
                check(m is not None and m.group(1) == "1" and rgb[2] > rgb[0] > rgb[1], "the eyes' images filled with the violet %s" % rgb)
            sent = state["at"]
            through(WALK, "no picture yet", "violet", "start")
            state["at"] = sent  # (packed on the pool: before or after the view is free)
            check(wait_for(r"gate picture: id1/start.* packed, [1-9]") is not None, "its picture taken on the way out")

            hub(0)
            shown()
            send("wait60")
            mark()
            through(WALK, "with its picture", picture, "start")

            send("changelevel e1m1")
            wait_for(r"gate picture|spawns with: ")
            check("stepping in" not in mark(), "an ordinary level change: none")

            hub(100)
            through(WALK, "Arena Mode", "violet", "vrarena")
            hub(1)
            through(WALK, "Scourge of Armagon", "violet", "start")

            hub(0)
            send("wait60;vr_gate_step go vr_campaign_select quoth")
            check(wait_for(r"gate transition: no map came") is not None, "a campaign refused: no map came")
            check(wait_for(r"gate transition: uncovered") is not None, "... the hub uncovered")
            idle("a campaign refused")
            send("vr_gate_step go changelevel nosuchmap;wait60")
            text = mark()
            check("cannot find map" in text, "a map that isn't there: the error as before")
            idle("a map that isn't there")
            hub(0)
            shown()
            send("wait60")
            through("vr_gate_step go changelevel start", "after the failures", picture, "start")
    finally:
        send("-forward;disconnect;quit")
    try:
        run.wait(timeout=60)
    except subprocess.TimeoutExpired:
        check(False, "the game quit")
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main())
