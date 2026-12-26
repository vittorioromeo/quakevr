#!/usr/bin/env python3
"""gate_pictures_test.py <agent> [--mobile]: the hub gate's pictures made in advance (setuppics, ROUND28): Setup's run and the
console command vr_gate_pictures give the same files, byte for byte, whatever the player's settings.

  1. Setup's way (-prepare <file> -preparepictures only,all), at the default settings, into a cache of its own;
  2. flat-screen play on e1m2 with another field of view, graphics preset, third person, difficulty and mutators, saved
     in the config: vr_gate_pictures into another cache. The same files; the map, the place, the settings, the chosen
     campaign and every file of the game folder as they were;
     (Arena Mode's, the hub's choice that is no campaign, is one of them: the last);
  3. missing (nothing to make), cancel, one campaign, a name that isn't one, and in the hub the gate shows it anew;
  4. refused in multiplayer and on Vulkan's mobile profile (--mobile runs just the mobile check);
  5. a campaign whose first map doesn't load: passed over, the others made.
The caches: <tree>/scratch/gate_pictures_setup, _command. Ends "gate_pictures_test: N passed, M failed".
"""
import hashlib
import os
import re
import subprocess
import sys
import time
from pathlib import Path

import qvrtest

SETTINGS = ("fov 130;vr_graphics_preset 0;wait5;chase_active 1;vr_spectator_third 1;skill 3;vr_runpick_enemyrandom 2;"
            "vr_run_enemyrandom 2;vr_run_pickups 2;vr_run_glasscannon 1;gamma 0.6;r_wateralpha 0.2;vr_activestartpaknameidx 1")
ARENA = 100  # vr_activestartpaknameidx: Arena Mode (VR_HUB_ARENA)
STATE = "fov;vr_shadow_dlights;chase_active;skill;vr_run_enemyrandom;vr_run_pickups;vr_run_glasscannon;vr_activestartpaknameidx;vr_campaign;vr_tips;getpos"


def settings(game):
    """STATE's answers: the settings' lines (a cold cache's "baked" lines may come between them)."""
    return "\n".join(l for l in game.said(STATE).splitlines() if l.startswith('"'))


def pictures(cache):
    """{the file's name: its bytes' hash}."""
    return {p.name: hashlib.sha256(p.read_bytes()).hexdigest() for p in Path(cache).glob("gatepictures/*/*.gpc")}


def game_files(tree):
    """The game folder's files (path: size, time) but the caches, screenshots and each run's own logs."""
    root = Path(tree) / "quakevr"
    out = {}
    for base, dirs, files in os.walk(root):
        dirs[:] = [d for d in dirs if d not in ("cache", "screenshots", "relit", "logs")]
        for f in files:
            if f.endswith("_copy.log"):  # (the second copy's start-up)
                continue
            s = os.stat(os.path.join(base, f))
            out[os.path.relpath(os.path.join(base, f), root)] = (s.st_size, s.st_mtime_ns)
    return out


class Game:
    """A game driven through -cmdinbox, its log read as it is written. At a player's frame rate (-RealTime): uncapped, it would
    leave the copy, of a lower priority, nothing."""

    def __init__(self, agent, name, script, extra=""):
        tree = qvrtest.tree(agent)
        self.inbox = "%s/scratch/gate_pictures_%s_inbox.txt" % (tree, name)
        open(self.inbox, "w").close()
        self.log_path = qvrtest.game_dir(agent) + "/qconsole.log"
        self.started, self.at, self.n = time.time(), 0, 0
        self.run = subprocess.Popen([qvrtest.BASH, qvrtest.KIT + "/run.sh", agent, "-Draw", "-Script",
                                     "vr_log_flush_frames 1;developer 1;host_maxfps 72;" + script, "-ExtraArgs",
                                     ("-cmdinbox %s %s" % (self.inbox, extra)).strip(), "-RealTime", "-Timeout", "1500", "-Filter", "."],
                                    stdout=open("%s/scratch/gate_pictures_%s.txt" % (tree, name), "w"), stderr=subprocess.STDOUT)

    def log(self):
        try:
            return open(self.log_path, encoding="latin1").read() if os.path.getmtime(self.log_path) >= self.started else ""
        except OSError:
            return ""

    def wait_for(self, pattern, limit=600.0):
        """The log's next match (the limit: a safety net); its text before it in self.between."""
        end = time.time() + limit
        while time.time() < end:
            text = self.log()
            m = re.compile(pattern).search(text, self.at)
            if m:
                self.between, self.at = text[self.at:m.start()], m.end()
                return m
            if self.run.poll() is not None:
                return None
            time.sleep(0.1)
        return None

    def send(self, line):
        parts = []
        for c in line.split(";"):
            m = re.fullmatch(r"wait(\d+)", c.strip())
            parts += qvrtest.waits(int(m.group(1))) if m else [c]
        with open(self.inbox, "a") as f:
            f.write(";".join(parts) + "\n")

    def said(self, line):
        """What the console says to `line`."""
        self.n += 1
        self.send("echo GP_A%d;%s;wait3;echo GP_B%d" % (self.n, line, self.n))
        self.wait_for("GP_A%d" % self.n)
        return self.between if self.wait_for("GP_B%d" % self.n) else ""

    def quit(self):
        self.send("disconnect;toggleconsole;quit")
        try:
            self.run.wait(timeout=60)
            return True
        except subprocess.TimeoutExpired:
            return False


def prepare(agent, cache, mode):
    """Setup's run of the pictures alone into `cache`: its progress lines."""
    progress = Path(cache) / "setup_prepare.txt"
    qvrtest.run_sh(agent, ["-Script", "developer 1;vr_cache_dir %s" % Path(cache).as_posix(), "-ExtraArgs",
                           "-prepare %s -preparepictures %s -noconfigwrite" % (progress.as_posix(), mode), "-Timeout", "400",
                           "-Filter", "rror"], timeout=500)
    return progress.read_text(encoding="latin1") if progress.exists() else ""


def mobile(agent, check):
    g = Game(agent, "mobile", "map vrstart;wait10;echo GP_READY", "-vkmobile")
    try:
        if check(g.wait_for("GP_READY") is not None, "mobile hub ready"):
            check(re.search(r"^VK_DEVICE: .*\(-vkmobile\)", g.log(), re.M) is not None, "mobile Vulkan profile active")
            check("the arch keeps its shimmer" in g.said("vr_gate_pictures"), "mobile profile keeps the shimmer")
            check("shown none" in g.said("vr_gate_picture"), "no stored picture on the mobile gate")
    finally:
        check(g.quit(), "the mobile game quit")


def main():
    agent = sys.argv[1] if len(sys.argv) > 1 else "round28"
    tally = qvrtest.Tally("gate_pictures_test")
    check = tally.check
    if "--mobile" in sys.argv[2:]:
        mobile(agent, check)
        return tally.verdict()
    tree = qvrtest.tree(agent)
    setup, command = Path(tree) / "scratch/gate_pictures_setup", Path(tree) / "scratch/gate_pictures_command"
    setup.mkdir(parents=True, exist_ok=True)
    command.mkdir(parents=True, exist_ok=True)

    lines = prepare(agent, setup, "only,all")
    n = len(re.findall(r"^picture \S+ made", lines, re.M))
    print(lines)
    check(n >= 2 and "failed=0" in lines and lines.rstrip().endswith("done"), "Setup's run: %d pictures made, none failed" % n)
    check(re.search(r"^step pictures %d %d arena\r?\npicture arena made" % (n, n), lines, re.M) is not None, "Arena Mode's among them, the last")
    wanted = pictures(setup)
    check(len(wanted) >= n, "%d files" % len(wanted))

    g = Game(agent, "flat", "vr_cache_dir %s;%s;map e1m2;wait60;%s;god;notarget;writeconfig;wait10;echo GP_READY"
             % (command.as_posix(), SETTINGS, SETTINGS), "-flatscreenmode")
    try:
        if check(g.wait_for("GP_READY") is not None, "e1m2 in play, flat, the settings changed"):
            before, files = settings(g), game_files(tree)
            g.send("vr_gate_pictures")
            check(g.wait_for(r"Hub pictures: 2 of %d: Scourge of Armagon" % n) is not None, "its progress: 2 of %d: Scourge of Armagon" % n)
            m = g.wait_for(r"Hub pictures: (\d+) made, (\d+) kept, (\d+) not made, in ([\d.]+) s")
            check(m is not None and int(m.group(1)) == n and m.group(3) == "0",
                  "vr_gate_pictures: %s" % (m.group(0) if m else "no result"))
            got = pictures(command)
            same = [k for k in wanted if got.get(k) == wanted[k]]
            check(len(same) == len(wanted) == len(got), "the same files as Setup's, byte for byte: %d of %d" % (len(same), len(wanted)))
            after = settings(g)
            check(before == after and "enemyrandom" in before, "the map, the place and the settings as they were")
            changed = {k: v for k, v in game_files(tree).items() if files.get(k) != v}
            check(not changed, "no file of the game folder written: %s" % (sorted(changed) or "none"))

            g.send("vr_gate_pictures missing")
            m = g.wait_for(r"Hub pictures: (\d+) made, (\d+) kept, (\d+) not made")
            check(m is not None and m.group(1) == "0" and int(m.group(2)) == n, "missing: %s" % (m.group(0) if m else "no result"))
            g.send("vr_gate_pictures")
            g.wait_for(r"Hub pictures: 2 of")
            check("under way already" in g.said("vr_gate_pictures"), "a second one refused while it runs")
            g.send("vr_gate_pictures cancel")
            check(g.wait_for(r"Hub pictures: cancelled; \d+ made", 20) is not None, "cancelled")
            check(set(pictures(command)) == set(wanted), "cancelled: every picture still there")
            check("no campaign \"nonsense\" installed. Installed: id1" in g.said("vr_gate_pictures nonsense"), "not a campaign's name")

            g.send("vr_activestartpaknameidx 0;map vrstart;wait10")
            check(g.wait_for(r"gate picture: id1/start.* shown") is not None, "the hub shows Quake's")
            asked = g.at
            g.send("vr_gate_pictures id1")
            m = g.wait_for(r"Hub pictures: (\d+) made, (\d+) kept, (\d+) not made, in ([\d.]+) s")
            check(m is not None and m.group(1) == "1", "one campaign: %s" % (m.group(0) if m else "no result"))
            done, g.at = g.at, asked  # (its line comes before the summary's or after it)
            check(g.wait_for(r"gate picture: id1/start.* shown", 20) is not None, "made anew from the hub: the gate shows it at once")
            g.at = max(g.at, done)
            check(pictures(command) == wanted, "still Setup's files")

            # Arena Mode chosen in the hub: its picture by name, then all, the choice and the campaign left as they are.
            g.send("vr_activestartpaknameidx %d" % ARENA)
            check(g.wait_for(r"gate picture: id1/vrarena.* shown") is not None, "Arena Mode chosen: the hub shows the arena's, never entered")
            chosen, asked = g.said("vr_activestartpaknameidx;vr_campaign"), g.at
            g.send("vr_gate_pictures arena")
            m = g.wait_for(r"Hub pictures: (\d+) made, (\d+) kept, (\d+) not made, in ([\d.]+) s")
            check(m is not None and m.groups()[:3] == ("1", "0", "0") and "1 of 1: Arena Mode" in g.between,
                  "Arena Mode alone: %s" % (m.group(0) if m else "no result"))
            done, g.at = g.at, asked
            check(g.wait_for(r"gate picture: id1/vrarena.* shown", 20) is not None, "the gate shows it at once")
            g.at = max(g.at, done)
            g.send("vr_gate_pictures missing")
            m = g.wait_for(r"Hub pictures: (\d+) made, (\d+) kept, (\d+) not made")
            check(m is not None and m.groups() == ("0", str(n), "0"), "missing, Arena Mode chosen: %s" % (m.group(0) if m else "no result"))
            check(str(ARENA) in chosen and g.said("vr_activestartpaknameidx;vr_campaign") == chosen, "Arena Mode still the hub's choice")
            check(pictures(command) == wanted, "still Setup's files")

            g.send("disconnect;wait5;maxplayers 4;map e1m1;wait30;echo GP_MP")
            g.wait_for("GP_MP")
            check("not in multiplayer" in g.said("vr_gate_pictures"), "refused in multiplayer")
    finally:
        check(g.quit(), "the game quit")

    mobile(agent, check)

    # Dimension of the Past's first map (the one with a name of its own) hidden by a file that isn't a map, moved out
    # again at the end. (A damaged relit map would not do: the game sets it aside and plays the map as it came.)
    bad = Path(tree) / "quakevr/maps/e5start.bsp"
    if check(not bad.exists() and "picture dopa made" in lines, "Dimension of the Past is installed, its first map its own"):
        bad.parent.mkdir(parents=True, exist_ok=True)
        try:
            bad.write_bytes(b"\x1d\0\0\0" + b"\xff" * 4000)
            lines = prepare(agent, command, "only,missing")
        finally:
            os.replace(bad, Path(tree) / "scratch/gate_pictures_bad_start.bsp")
        check("picture dopa failed" in lines and "kept=%d failed=1" % (n - 1) in lines and lines.rstrip().endswith("done"),
              "a first map that doesn't load: passed over, the others looked at")
        if "kept=%d failed=1" % (n - 1) not in lines:
            print(lines)
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main())
