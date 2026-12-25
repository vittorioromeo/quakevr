#!/usr/bin/env python3
"""hub_transition_test.py <agent> [flat|vr]: from one level to the next (hubgate, mapfade, ROUND28; vr_gatetransition.cpp).

On a flat screen (or in the mock headset): the player walks into the portal with no picture of the place yet (the
violet), then with one (the picture; in the headset he arrives facing the way it stood in the room, his head turned on
the way), into Arena Mode and into a campaign with a game folder of its own; the view is covered before the load, and free
again after it. Ways that bring no map (a campaign that is refused, a map that isn't there) leave nothing over the view.

Then the ways out through black: a level's exit (covered before its intermission, nothing hurting the player meanwhile; the
intermission left by a press), an episode's gate, a hub's button, a map that isn't there, a save loaded right after each of
the two. A typed changelevel has no cover.

Each way plays one of Quake's own teleport sounds, and the load doesn't stop it.

Every step waits for the game's own line. Its own cache folder (vr_cache_dir: <tree>/scratch/hub_transition_cache_<mode>).
Ends "hub_transition_test: N passed, M failed".
"""
import os
import re
import subprocess
import sys
import time
from pathlib import Path

import hub_mode_test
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
                            "-Sound", "-ExtraArgs", extra, "-Timeout", "900", "-Filter", "gate transition|rror"],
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
        heard(what)
        check(wait_for(r"gate transition: over") is not None, "%s: the map uncovered" % what)
        send("-forward")
        idle(what)

    def heard(what):
        """The slipgate's sound went on through the load: as much of it heard as time has passed since the step."""
        m = wait_for(r"gate transition: its sound at ([\d.]+) of ([\d.]+) s, ([\d.]+) s after the step")
        at, whole, passed = (float(v) for v in m.groups()) if m else (0.0, 0.0, 0.0)
        check(0.7 < whole < 2.1 and abs(at - min(passed, whole)) < 0.2,
              "%s: its sound not stopped by the load (%.2f of %.2f s heard, %.2f s after the step)" % (what, at, whole, passed))

    def shown():
        """The arch has its picture (read on the pool: a step before that rightly takes the violet)."""
        state["at"] = state["hub"]
        check(wait_for(r"gate picture: id1/start.* shown") is not None, "the arch shows its picture")

    def over(what, arrival):
        """Covered, loaded, arrived, uncovered: the rest of a way out already begun."""
        m = wait_for(r"gate transition: covered ([\d.]+) s after")
        check(m is not None and float(m.group(1)) < 1.0, "%s: covered before the load (%s s)" % (what, m and m.group(1)))
        m = wait_for(r"gate transition: arrived in (\w+), the load ([\d.]+) s")
        check(m is not None and re.fullmatch(arrival, m.group(1)) is not None, "%s: arrived in %s" % (what, m and m.group(1)))
        heard(what)
        check(wait_for(r"gate transition: over") is not None, "%s: the map uncovered" % what)

    def stepped(what, where):
        m = wait_for(r"gate transition: stepping in \((.*?)\): (.*)")
        check(m is not None and m.group(1) == "black" and re.match(where, m.group(2).replace('"', '')) is not None,
              "%s: into the black (%s)" % (what, m and m.group(0)[-60:]))

    def status():
        send("vr_mp_status")
        return wait_for(r"mp_status: .* map=(\S+) .*intermission=(\d) health=(-?\d+)")

    fire = ("+attack", "-attack") if flat else ("vr_mock_button main trigger 1", "vr_mock_button main trigger 0")

    def exits():
        """The ways out through black."""
        send("map e1m1;wait60;save hub_transition_test")
        mark()
        send("vr_goto_exit;wait3;vr_hurt 1000")
        stepped("a level's exit", "the intermission")
        m = wait_for(r"gate transition: the intermission, ([\d.]+) s after")
        check(m is not None and 0.3 < float(m.group(1)) < 0.9, "... its intermission %s s after" % (m and m.group(1)))
        check(wait_for(r"gate transition: over") is not None, "... uncovered")
        m = status()
        check(m is not None and m.group(2) == "1" and int(m.group(3)) > 0,
              "... the intermission on, the player unhurt (%s)" % (m and m.group(0)[-30:]))
        at = state["at"]
        for _ in range(6):  # (QC takes a press 2 s into it at the earliest)
            send("%s;wait10;%s;wait50" % fire)
            mark()
            if "stepping in" in log()[at:]:
                break
        state["at"] = at
        stepped("the intermission left", "changelevel e1m2")
        over("the intermission left", "e1m2")
        idle("the intermission left")

        send("map start;wait60;vr_goto_exit 0 e2m1")
        stepped("an episode's gate", "changelevel e2m1")
        over("an episode's gate", "e2m1")
        idle("an episode's gate")

        send("load hub_transition_test;wait60")
        mark()
        send("vr_goto_exit;wait5;load hub_transition_test;wait60")
        stepped("a save loaded as an exit is taken", "the intermission")
        text = mark()
        m = status()
        check("covered" not in text and m is not None and (m.group(1), m.group(2)) == ("e1m1", "0"),
              "... the save's own level (%s)" % (m and m.group(0)[-60:]))
        idle("a save loaded as an exit is taken")
        send("vr_gate_step go changelevel e1m2;load hub_transition_test;wait60")
        stepped("a save loaded right after a level", "changelevel e1m2")
        mark()
        m = status()
        check(m is not None and m.group(1) == "e1m1", "... the save's own level (%s)" % (m and m.group(1)))
        idle("a save loaded right after a level")

        hub(0)
        lo, hi = places["skill 0; map vrtutorial"]
        x, y, z = (lo[0] + hi[0]) / 2, lo[1], (lo[2] + hi[2]) / 2
        if flat:
            send("setpos %g %g %g 0 90 0;noclip 0;+forward" % (x, y - 60, z + 4))
        else:
            send("setpos %g %g %g 0 90 0;noclip;wait5;vr_mock_hand_to main %g %g %g;wait20;vr_mock_hand_to main %g %g %g" %
                 (x, y - 30, z + 4, x, y - 14, z, x, y + 3, z))
        stepped("the tutorial's button", "map vrtutorial")
        send("-forward")
        over("the tutorial's button", "vrtutorial")
        idle("the tutorial's button")

        send("map e1m1;wait60;vr_gate_step go map nosuchmap")
        stepped("a map that isn't there", "map nosuchmap")
        check(wait_for(r"gate transition: no map came") is not None, "... no map came")
        check(wait_for(r"gate transition: uncovered") is not None, "... uncovered")
        send("map e1m1;wait60")
        mark()
        idle("the next map after it")

    places = hub_mode_test.buttons(tree)
    picture = "the picture"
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
            if flat:
                through(WALK, "with its picture", picture, "start")
            else:  # (a head turned on the way in, and more before the map is there)
                at = state["at"]
                through(WALK.replace(" 90 0;", " 70 0;"), "with its picture", picture, "start")
                state["at"], end = at, state["at"]
                m = wait_for(r"the head (-?[\d.]+) degrees off the arrival's way, the picture's way in the room (-?[\d.]+) off")
                check(m is not None and 5.0 < abs(float(m.group(1))) < 45.0 and abs(float(m.group(2))) < 0.5,
                      "... facing the picture's way in the room, the head as far off it as it was (%s)" % (m and m.groups(),))
                state["at"] = end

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
            exits()
    finally:
        send("-forward;disconnect;quit")
    try:
        run.wait(timeout=60)
    except subprocess.TimeoutExpired:
        check(False, "the game quit")
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main())
