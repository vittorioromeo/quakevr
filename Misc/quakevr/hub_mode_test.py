#!/usr/bin/env python3
"""hub_mode_test.py <agent> [vr | flat | split]: the hub's choice of a mode (hubmode, ROUND28), pressed as a player would.

Driven through -cmdinbox (as hub_start_test.py), both runs at once, in two of the kit's lanes. The buttons' places are
read from the map in the tree (quakevr/maps/vrstart.bsp).

  vr: the chosen campaign's pillar is lit as the map starts; a hand on ARENA MODE only selects it (the map stays, no
      menu), the ray goes over to its pillar, on one alone, the Next Run panel has the arena's rows; a
      campaign's button brings the campaign's rows back; Arena Mode again, then into the teleporter: the arena, with the
      panel's Glass Cannon; the hub again: Arena Mode still the choice; the headset's session over while in the hub (vr_enabled 0): VR CALIBRATION
      greyed and dead, then VR again: as ever, and a hand on it: its map.
  flat (a button is pressed by walking up to it, the hand reaching): VR CALIBRATION is not reached for, and walking
      against it does nothing; the same walk at ARENA MODE selects it, at PLAY TUTORIAL starts its map.
  split (coopnextrun; co-op, two seats): player 1's picks made at the panel after the hub's map began are the run's,
      player 2 walking in, then player 1, then both at once: one start, both players in the run, their names kept.
Ends "hub_mode_test: N passed, M failed".
"""
import os
import re
import struct
import subprocess
import sys
import threading
import time

import qvrtest


def buttons(tree):
    """(target -> (lowest corner, highest corner)) of vrstart's buttons."""
    with open(tree + "/quakevr/maps/vrstart.bsp", "rb") as f:
        data = f.read()
    lumps = [struct.unpack_from("<ii", data, 4 + 8 * i) for i in range(15)]
    text = data[lumps[0][0]:lumps[0][0] + lumps[0][1]].decode("latin1")
    found = {}
    for block in re.findall(r"\{([^{}]*)\}", re.sub(r'"[^"]*"', lambda m: m.group(0).replace("{", "<").replace("}", ">"), text)):
        keys = dict(re.findall(r'"([^"]*)" "([^"]*)"', block))
        if keys.get("classname") == "func_button" and "model" in keys and "targetname" in keys:
            at = lumps[14][0] + 64 * int(keys["model"][1:])
            box = struct.unpack_from("<6f", data, at)
            found[keys["targetname"].replace("\\n", "")] = (box[:3], box[3:])
    return found


class Game:
    """One game driven through its -cmdinbox."""

    def __init__(self, agent, tree, name, lane, args):
        self.inbox = tree + "/scratch/hub_mode_%s_inbox.txt" % name
        self.log_path = qvrtest.game_dir(agent, lane) + "/qconsole.log"
        self.marks = 0
        open(self.inbox, "w").close()
        self.run = subprocess.Popen(
            [qvrtest.BASH, qvrtest.KIT + "/run.sh", agent, "-Script", "vr_log_flush_frames 1;map vrstart;wait10;echo HM_READY",
             "-ExtraArgs", (args + " -cmdinbox " + self.inbox).strip(), "-Timeout", "300", "-Filter", "."],
            stdout=open(tree + "/scratch/hub_mode_%s_run.txt" % name, "w"), stderr=subprocess.STDOUT,
            env=qvrtest.lane_env(lane))
        self.started = time.time()

    def log(self):
        try:
            if os.path.getmtime(self.log_path) < self.started:
                return ""
            return open(self.log_path, encoding="latin1").read()
        except OSError:
            return ""

    def wait_for(self, pattern, start=0, limit=120.0):
        """The log from `start` on once `pattern` shows in it (None: it never did)."""
        end = time.time() + limit
        while time.time() < end:
            text = self.log()[start:]
            if re.search(pattern, text):
                return text
            if self.run.poll() is not None:
                break
            time.sleep(0.1)
        return None

    def send(self, line):
        parts = []
        for c in line.split(";"):
            m = re.fullmatch(r"wait(\d+)", c.strip())
            parts += qvrtest.waits(int(m.group(1))) if m else [c]
        with open(self.inbox, "a") as f:
            f.write(";".join(parts) + "\n")

    def do(self, line, until=None):
        """Sends it, then the log from there to its end's mark, or to `until`."""
        start = len(self.log())
        self.marks += 1
        self.send(line + ("" if until else ";echo HM_MARK%d" % self.marks))
        return self.wait_for(until or r"HM_MARK%d" % self.marks, start) or ""

    def end(self):
        self.send("disconnect;quit")
        try:
            self.run.wait(timeout=60)
            return True
        except subprocess.TimeoutExpired:
            return False


def stand(box, back):
    """In front (south) of a button, facing it, its middle straight ahead."""
    lo, hi = box
    return (lo[0] + hi[0]) / 2, lo[1] - back, (lo[2] + hi[2]) / 2


def lit(text):
    """The pillars with a mark on them: {choice: level}."""
    return {int(c): float(v) for c, v in re.findall(r"hub mark: \w+ on pillar (\d+) at [-\d ]+, level ([\d.]+)", text)}


def rows(text):
    m = re.search(r"Next Run panel: (.*)", text)
    return [r.strip() for r in m.group(1).split("|")] if m else []


def embers_out(text, place):
    """Whether the button at `place` was drawn with its embers out, by vr_hub_mark's report in `text`."""
    x, y, z = stand(place, 0)
    return any(abs(int(a) - x) < 8 and abs(int(b) - y) < 12 and abs(int(c) - z) < 8
               for a, b, c in re.findall(r"embers out at (-?\d+) (-?\d+) (-?\d+)", text))


def held_in(text, places):
    """The buttons drawn pressed in, by vr_hub_mark's report in `text`: their commands' campaigns (or the commands)."""
    out = []
    for a, b, c in re.findall(r"button in at (-?\d+) (-?[\d.]+) (-?\d+)", text):
        for command, place in places.items():
            x, y, z = stand(place, 0)
            if abs(int(a) - x) < 8 and -2 < float(b) - y < 14 and abs(int(c) - z) < 8:
                m = re.match(r"vr_activestartpaknameidx (\d+);", command)
                out.append(int(m.group(1)) if m else command)
    return out


def as_labelled(text):
    """As many buttons with their embers out as labels greyed (vr_flatpress_report and vr_hub_mark in `text`)."""
    return len(re.findall("embers out at", text)) == len(re.findall("greyed label:", text))


def play_vr(agent, tree, places, check):
    g = Game(agent, tree, "vr", 1, "")
    qvrtest.wait_began(g.run, g.log_path, g.started)
    if not check(g.wait_for("HM_READY", limit=200.0) is not None, "VR: the hub loaded"):
        return g.end()

    def press(target, until=None):
        # (the hand beside the button's face, then through it, then away)
        x, y, z = stand(places[target], 0)
        return g.do("setpos %g %g %g 0 90 0;noclip;wait5;vr_mock_hand_to main %g %g %g;wait20;vr_mock_hand_to main %g %g %g;"
                    "wait20;vr_mock_hand_to main %g %g %g;wait10;noclip" %
                    (x, y - 30, z + 4, x, y - 14, z, x, y + 3, z, x, y - 14, z), until)

    arena = next(t for t in places if t.startswith("vr_activestartpaknameidx 100;"))
    quake = next(t for t in places if t.startswith("vr_activestartpaknameidx 0;"))
    seen = lit(g.do("god;notarget;vr_activestartpaknameidx 0;wait60;vr_hub_mark"))
    check(seen == {0: 1.0}, "VR: the chosen campaign's pillar is lit, alone (%s)" % seen)
    text = g.do("vr_hub_mark")
    check(held_in(text, places) == [0], "VR: ... its button is in, alone (%s)" % held_in(text, places))
    text = press(quake) + g.do("wait60;vr_hub_mark")
    check("Quake selected" not in text and held_in(text, places) == [0], "VR: a hand on it there: nothing, it stays in")
    text = g.do("vr_runsetup rows")
    campaign = rows(text)
    check("Ironman" in text and "Arena Mode" not in campaign, "VR: the panel has a campaign's rows (%d)" % len(campaign))

    text = press(arena)
    check("Arena Mode selected" in text, "VR: a hand on ARENA MODE selects it")
    text = g.do("wait40;vr_hub_mark;vr_runsetup rows;status")
    check(lit(text) == {100: 1.0}, "VR: its pillar is lit, alone (%s)" % lit(text))
    text = g.do("wait100;vr_hub_mark")  # (past the second after which a button comes out again)
    check(held_in(text, places) == [100], "VR: its button stays in, Quake's is out (%s)" % held_in(text, places))
    text = g.do("vr_hub_mark;vr_runsetup rows;status")
    check(re.search(r"map:\s+vrstart", text) is not None, "VR: still in the hub, no menu's arena")
    got = rows(text)
    check(got[:1] == ["Arena Mode"] and any("Glass Cannon" in r for r in got) and not any("Ironman" in r for r in got),
          "VR: the panel has the arena's rows (%s)" % " | ".join(got))

    text = press(quake)
    text += g.do("wait40;vr_hub_mark;vr_runsetup rows")
    check(lit(text) == {0: 1.0} and rows(text) == campaign, "VR: a campaign's button: its pillar and rows again (%s)" % lit(text))
    text = g.do("vr_activestartpaknameidx 1;wait60;vr_hub_mark")
    check(held_in(text, places) == [1], "VR: chosen without a button (the menu): Armagon's goes in, Quake's comes out")
    text = g.do("save hubmode_test;wait10;vr_activestartpaknameidx 0;wait60;load hubmode_test", r"Using protocol")
    text = g.do("wait90;vr_hub_mark;vr_activestartpaknameidx")
    now = re.search(r'"vr_activestartpaknameidx" is "(\d+)"', text)
    check(now is not None and held_in(text, places) == [int(now.group(1))] and list(lit(text)) == [int(now.group(1))],
          "VR: a saved game loaded: the button and the ray are the choice's as it is then (%s)" % held_in(text, places))

    # A map loaded with the choice made: lit at once, nothing to grow.
    text = g.do("vr_activestartpaknameidx 100;vr_runpick_glasscannon 1;map vrstart;wait10;vr_hub_mark")
    check(lit(text) == {100: 1.0}, "VR: the map loaded anew: Arena Mode's pillar is lit from the start (%s)" % lit(text))
    check(held_in(text, places) == [100], "VR: ... and its button in (%s)" % held_in(text, places))

    text = g.do("setpos -1150 46 154 0 90 0;noclip", r"(?s)Run Setup: the portal starts Arena Mode.*Using protocol")
    check(bool(text), "VR: into the teleporter: Arena Mode starts, no screen in between")
    text = g.do("wait30;status;vr_run_glasscannon;vr_activestartpaknameidx")
    check(re.search(r"map:\s+vrarena", text) is not None, "VR: the arena's map")
    check(re.search(r'"vr_run_glasscannon" is "1"', text) is not None, "VR: ... with the panel's Glass Cannon")
    check(re.search(r'"vr_activestartpaknameidx" is "100"', text) is not None, "VR: ... the hub's choice kept")
    text = g.do("vr_runpick_glasscannon 0;map vrstart;wait10;vr_hub_mark;vr_activestartpaknameidx 0")
    check(lit(text) == {100: 1.0}, "VR: back in the hub: Arena Mode still chosen")

    # The headset's session over with the player standing there ("playing flat"), then back: no map loaded between.
    x, y, z = stand(places["map vrcalibration"], 40)
    against = "setpos %g %g %g 0 90 0;noclip;wait20;+forward;wait60;-forward" % (x, y, z - 12)
    text = g.do("map vrstart;wait10;god;notarget;vr_flatpress_report;vr_hub_mark")
    check("greyed label: VR CALIBRATION" not in text, "VR: its label is not greyed")
    cal = places["map vrcalibration"]
    check(not embers_out(text, cal), "... its embers glow")
    check(as_labelled(text), "VR: embers out on the greyed labels' buttons alone (%d)" % text.count("embers out at"))
    start = len(g.log())
    text = g.do("vr_enabled 0;wait20;vr_flatpress_report;vr_hub_mark;" + against + ";wait30;viewpos")
    at = re.search(r"Player pos: \((-?\d+) (-?\d+)", text)
    check("greyed label: VR CALIBRATION" in text, "the headset gone: its label greyed")
    check(embers_out(text, cal) and as_labelled(text), "... its embers out")
    check(at is not None and 4 < y + 40 - int(at.group(2)) < 24, "... he walked against it (%s)" % (at.group(0) if at else "no position"))
    text = g.do("wait30;status")
    check(re.search(r"map:\s+vrstart", text) is not None, "... it does nothing")
    text = g.do("setpos -1200 -1310 50 0 90 0;noclip;wait20;vr_enabled 1;wait60;vr_flatpress_report;vr_hub_mark;viewpos")
    check("greyed label: VR CALIBRATION" not in text, "the headset back: its label as ever")
    check(not embers_out(text, cal) and as_labelled(text), "... its embers glow again")
    check("Using protocol" not in g.log()[start:], "... all in the one hub, no map loaded between")
    text = press("map vrcalibration", r"Using protocol")
    text = g.do("wait10;status") if text else ""
    check(re.search(r"map:\s+vrcalibration", text) is not None, "VR: a hand on VR CALIBRATION: its room")
    return g.end()


def play_flat(agent, tree, places, check):
    g = Game(agent, tree, "flat", 2, "-flatscreenmode")
    qvrtest.wait_began(g.run, g.log_path, g.started)
    if not check(g.wait_for("HM_READY", limit=200.0) is not None, "flat: the hub loaded"):
        return g.end()

    def aim(target, back=40):
        x, y, z = stand(places[target], back)
        return "setpos %g %g %g 0 90 0;noclip;wait40;vr_flatpress_report" % (x, y, z - 12)  # (his feet just over the floor)

    def reached(text):
        m = re.search(r"flatpress: .* button (\d+),", text)
        return int(m.group(1)) if m else -1

    arena = next(t for t in places if t.startswith("vr_activestartpaknameidx 100;"))
    text = g.do("god;notarget;vr_activestartpaknameidx 0;" + aim("map vrcalibration") + ";vr_hub_mark")
    check("greyed label: VR CALIBRATION" in text, "flat: VR CALIBRATION's label is greyed")
    check(embers_out(text, places["map vrcalibration"]) and as_labelled(text),
          "flat: ... its embers out, as every greyed label's button's alone (%d)" % text.count("embers out at"))
    check(reached(text) == 0, "flat: the hand has nothing to reach for at VR CALIBRATION (%d)" % reached(text))
    walk = "+forward;wait60;-forward"
    text = g.do(walk + ";wait60;viewpos;status")
    x, y, _ = stand(places["map vrcalibration"], 0)
    at = re.search(r"Player pos: \((-?\d+) (-?\d+)", text)
    check(at is not None and abs(int(at.group(1)) - x) < 12 and 4 < y - int(at.group(2)) < 24,
          "flat: ... he walked against it (%s)" % (at.group(0) if at else "no position"))
    text += g.do("wait30;status")
    check(re.findall(r"map:\s+(\w+)", text) == ["vrstart", "vrstart"] and "Using protocol" not in text,
          "flat: walking up to it and against it: still the hub")
    quake = next(t for t in places if t.startswith("vr_activestartpaknameidx 0;"))
    text = g.do("vr_activestartpaknameidx 100;wait60;" + aim(quake))
    there = reached(text)
    text = g.do("vr_activestartpaknameidx 0;wait60;vr_flatpress_report;vr_hub_mark")
    check(there > 0 and reached(text) != there and held_in(text, places) == [0],
          "flat: the hand reaches for QUAKE, and no more once it is chosen and in (%d, %d)" % (there, reached(text)))
    text = g.do(walk + ";wait60;vr_hub_mark")
    check("Quake selected" not in text and held_in(text, places) == [0], "flat: walking against it there: nothing, it stays in")
    text = g.do(aim(arena))
    check(reached(text) > 0, "flat: the hand reaches for ARENA MODE (%d)" % reached(text))
    # (its command runs once the console holds nothing else: waited for on its own)
    text = g.do(walk, r"Arena Mode selected")
    text += g.do("wait60;vr_hub_mark")
    check("Arena Mode selected" in text and lit(text) == {100: 1.0}, "flat: the same walk there selects it, its pillar is lit (%s)" % lit(text))
    check(held_in(text, places) == [100], "flat: ... its button is in, alone (%s)" % held_in(text, places))
    tutorial = next(t for t in places if "map vrtutorial" in t)
    g.do(aim(tutorial))
    text = g.do(walk, r"Using protocol")
    text = g.do("wait10;status") if text else ""
    check(re.search(r"map:\s+vrtutorial", text) is not None, "flat: ... and at PLAY TUTORIAL: its map")
    return g.end()


def play_split(agent, tree, places, check):
    g = Game(agent, tree, "split", 3, "-flatscreenmode -noudp")
    qvrtest.wait_began(g.run, g.log_path, g.started)
    if not check(g.wait_for("HM_READY", limit=200.0) is not None, "split: the hub loaded"):
        return g.end()
    picks = ("glasscannon", "pickups", "meleeonly", "enemycount")

    def players(text):
        return sorted(re.findall(r"#\d+\s+(.+?)\s+-?\d+\s+\d+:\d+:\d+", text))

    def hub(values):
        """The hub's map anew for both, then player 1's picks (vr_runpick_*), as clicked on the panel."""
        g.do("map vrstart", r"Using protocol")
        for _ in range(40):
            text = g.do("wait10;status")
            if len(players(text)) == 2 and re.search(r"map:\s+vrstart", text):
                break
        g.do("god;notarget;seat 2 god;vr_activestartpaknameidx 0;setpos -1150 -330 176 0 90 0;seat 2 setpos -1250 -330 176 0 90 0;"
             "wait30;" + ";".join("vr_runpick_%s %d" % pv for pv in zip(picks, values)))
        return players(g.do("wait10;status"))

    def run(walk):
        """Walked in -> (the log to the next map, the run's values, the players there, the map)."""
        start = len(g.log())
        text = g.do(walk, r"(?s)Using protocol|spawns with")
        for _ in range(60):
            now = g.do("wait10;status")
            if len(players(now)) == 2 and not re.search(r"map:\s+vrstart", now):
                break
        text = g.log()[start:]
        got = g.do("wait10;" + ";".join("vr_run_%s" % p for p in picks) + ";status")
        values = tuple(int(float(v)) for p in picks for v in re.findall(r'"vr_run_%s" is "([^"]*)"' % p, got))
        where = re.search(r"map:\s+(\w+)", got)
        return text, values, players(got), where.group(1) if where else "?"

    into = "setpos -1150 46 154 0 90 0"
    g.do("disconnect;maxplayers 2;coop 1;deathmatch 0;skill 1;seat_mockpad 0 1;" +
         ";".join("vr_runpick_%s 0" % p for p in picks) + ";map vrstart", r"Using protocol")
    g.do("wait30;seat_join 0", r"seat 2")
    for what, walk, values in (("player 2 walks in", "seat 2 " + into, (1, 2, 0, 1)),
                               ("player 1 walks in", into, (0, 1, 1, 2)),
                               ("both at once", into + ";seat 2 " + into, (1, 0, 0, 0))):
        were = hub(values)
        check(len(were) == 2, "split: both players in the hub (%s)" % were)
        text, got, there, where = run(walk)
        check(where == "start", "split: %s: the campaign's start map (%s)" % (what, where))
        check(got == values, "split: ... the run as player 1's panel says (%s, the panel %s)" % (got, values))
        check(there == were, "split: ... both players there by their names (%s, %s in the hub)" % (there, were))
        check(text.count("Run Setup: the portal starts the run") == 1 and text.count("exited the level") >= 1,
              "split: ... one start (%d)" % text.count("Run Setup: the portal starts the run"))
    hub((0, 0, 0, 0))
    text, _, _, _ = run(into)
    hub((1, 0, 0, 0))
    g.do("vr_worldui 0;wait10")
    text, got, there, where = run("seat 2 " + into)
    check(where == "start" and got == (0, 0, 0, 0) and len(there) == 2 and "Run Setup: the portal" not in text,
          "split: no panel (vr_worldui 0): the plain level change, the run as it was, no screen (%s, %s)" % (where, got))
    return g.end()


def main():
    agent = sys.argv[1] if len(sys.argv) > 1 else "round25"
    only = sys.argv[2] if len(sys.argv) > 2 else ""
    tree = qvrtest.tree(agent)
    os.makedirs(tree + "/scratch", exist_ok=True)
    tally = qvrtest.Tally("hub_mode_test")
    lock = threading.Lock()

    def check(ok, what):
        with lock:
            tally.check(ok, what)
        return ok

    places = buttons(tree)
    if not check(any(t.startswith("vr_activestartpaknameidx 100;") for t in places),
                 "the tree's vrstart.bsp has ARENA MODE as a choice (compile it: maps/vrstart_gen.py --compile)"):
        return tally.verdict()
    plays = [p for name, p in (("vr", play_vr), ("flat", play_flat), ("split", play_split)) if only in ("", name)]
    threads = [threading.Thread(target=lambda p=p: check(p(agent, tree, places, check), "the game quit")) for p in plays]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main())
