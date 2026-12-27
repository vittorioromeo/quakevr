#!/usr/bin/env python3
"""runload_test.py <agent> -- what loading a saved game does to the settings the player changed (issue 93, "weapon
reloading settings resets on death"; docs/vr-port/MUTATORS.md, "Saved games"). Flat screen, muted, undrawn, driven
through -cmdinbox as deathload_test.py (a script's own waits hold the autoload back):
  death     a Start (Unleashed), reloading and bullet time turned off, a save, then reloading changed again; a real death
            and Respawn: every setting as it was at the death, the one changed since the save too
  load      the same by `load`
  another   another run started (Classic) and its settings changed; the first run's save: its presets, and what was
            changed in it when it was saved; the other run's back the same way
  old       a save without the `// qvr_settings` line: its run's presets alone, as before
  continue  the program started again (its config read back): the first run's save changes nothing
Ends "runload_test: N passed, M failed".
"""
import os
import re
import subprocess
import sys
import time

import qvrtest

AGENT = sys.argv[1]
TREE = qvrtest.tree(AGENT)
GAME = qvrtest.game_dir(AGENT)
LOG = GAME + "/qconsole.log"
SAVES = GAME + "/quakevr/"
SHOW = ("vr_reload_mode", "vr_bullettime_enabled", "vr_nav", "vr_run_style", "vr_run_settings_id")
CFG = "logs/runload.cfg"
t = qvrtest.Tally("runload_test")
check = t.check


class Game:
    """One run of the game, its commands sent through its inbox."""

    def __init__(self, name, first):
        self.inbox = "%s/scratch/runload_%s_inbox.txt" % (TREE, name)
        open(self.inbox, "w").close()
        self.started = time.time()
        self.marks = 0
        self.run = subprocess.Popen(
            [qvrtest.BASH, qvrtest.KIT + "/run.sh", AGENT, "-Script",
             "vr_log_flush_frames 1;vr_enabled 0;developer 1;reset vr_death_menu;%secho RL_READY" % first,
             "-ExtraArgs", "-cmdinbox " + self.inbox, "-NoDraw", "-Timeout", "180", "-Filter", "."],
            stdout=open("%s/scratch/runload_%s.txt" % (TREE, name), "w"), stderr=subprocess.STDOUT)
        qvrtest.wait_began(self.run, LOG, self.started)
        self.wait("RL_READY", 1, 60)

    def log(self):
        try:
            return open(LOG, encoding="latin1").read() if os.path.getmtime(LOG) >= self.started else ""
        except OSError:
            return ""

    def wait(self, text, count=1, limit=40):
        t0 = time.time()
        while time.time() - t0 < limit:
            if self.log().count(text) >= count:
                return True
            if self.run.poll() is not None:
                break
            time.sleep(0.05)
        return check(False, "%r seen in the log" % text)

    def send(self, line):
        parts = []
        for c in line.split(";"):
            m = re.fullmatch(r"wait(\d+)", c)
            parts += qvrtest.waits(int(m.group(1))) if m else [c]
        with open(self.inbox, "a") as f:
            f.write(";".join(parts) + "\n")

    def do(self, line, until=None):
        """Sends a line; with `until`, waits for that text to show once more; then the settings (SHOW) as they are."""
        seen = self.log().count(until) if until else 0
        self.send(line)
        if until:
            self.wait(until, seen + 1)
        return self.settings()

    def settings(self):
        self.marks += 1
        self.send("wait30;echo RL_A%d;%s;echo RL_B%d" % (self.marks, ";".join(SHOW), self.marks))
        self.wait("RL_B%d" % self.marks)
        text = self.log().rsplit("RL_A%d" % self.marks, 1)[-1]
        got = dict(re.findall(r'"(vr_\w+)" is "([^"]*)"', text))
        return tuple(got.get(n, "?") for n in SHOW)

    def quit(self):
        self.send("disconnect;quit")
        try:
            self.run.wait(timeout=60)
        except subprocess.TimeoutExpired:
            check(False, "the game quit")


def same(got, want, what):
    """got's settings (without the run's number) as want's."""
    check(got[:4] == want, "%s: %s" % (what, ", ".join("%s %s" % p for p in zip(SHOW, got))))


os.makedirs(SAVES + "logs", exist_ok=True)
LOADED = "Run setup: the saved game's run"
MAP = "Using protocol"

# ---- death, load, another run, an old save
g = Game("one", "")
g.do("vr_runpick_style 3;vr_run start;map e1m1", MAP)
a = g.do("vr_reload_mode 0;vr_bullettime_enabled 0;wait5;save logs/runload_a", "Saving game to")
same(a, ("0", "0", "1", "3"), "a run (Unleashed), reloading and bullet time off")
g.do("vr_reload_mode 2")
g.do("vr_hurt 500;wait150;vr_mock_key mouse1 down;wait5;vr_mock_key mouse1 up", "Death menu: opening")
time.sleep(0.5)  # (the death menu's guard against a press meant for the game)
dead = g.do("wait10;vr_mock_key enter", LOADED)
same(dead, ("2", "0", "1", "3"), "death: Respawn loads the save, every setting as at the death")
check(dead[4] == a[4], "death: the same run")
same(g.do("vr_reload_mode 1;load logs/runload_a", LOADED), ("1", "0", "1", "3"), "load: the settings as they were")

g.do("vr_runpick_style 1;vr_run start;map e1m2", MAP)
b = g.do("vr_reload_mode 3;wait5;save logs/runload_b", "Saving game to")
same(b, ("3", "0", "0", "1"), "another run (Classic), reloading on")
check(b[4] != a[4], "another run: another number")
back = g.do("load logs/runload_a", LOADED)
same(back, ("0", "0", "1", "3"), "another run's save: its Style, and what was changed in it")
check(back[4] == a[4], "another run's save: that run is played now")
same(g.do("load logs/runload_b", LOADED), ("3", "0", "0", "1"), "... and back")

with open(SAVES + "logs/runload_a.sav", encoding="latin1", newline="") as f:
    text = f.read()
with open(SAVES + "logs/runload_old.sav", "w", encoding="latin1", newline="") as f:
    f.write(re.sub(r"// qvr_settings [^\n]*\n", "", text, count=1))
line = re.search(r"// qvr_settings [^\n]*", text)
check(bool(line) and sorted(line.group(0).split()[3:]) == ["vr_bullettime_enabled=0", "vr_reload_mode=0"],
      "the save's line: the two settings changed alone (%s)" % (line.group(0).strip() if line else "none"))
same(g.do("load logs/runload_old", LOADED), ("3", "1", "1", "3"), "old: a save without the line: its Style alone")

# ---- the program started again
g.do("load logs/runload_a", LOADED)
for number in (16777215, 14503935):  # (the biggest, and an odd one over 2^23: a rounded read makes it another run's)
    with open(SAVES + "logs/runload_n.sav", "w", encoding="latin1", newline="") as f:
        f.write(re.sub(r"// qvr_settings \d+", "// qvr_settings %d" % number, text, count=1))
    got = g.do("load logs/runload_n;wait30;save logs/runload_n", LOADED)
    with open(SAVES + "logs/runload_n.sav", encoding="latin1") as f:
        saved = re.search(r"// qvr_settings (\d+)", f.read())
    check(got[4] == str(number) and bool(saved) and saved.group(1) == got[4], "a run's number read back exactly: %s" % got[4])
g.do("load logs/runload_a", LOADED)
g.do("vr_reload_mode 2;wait5;writeconfig %s" % CFG)
g.quit()
g = Game("two", "exec %s;" % CFG)
same(g.settings(), ("2", "0", "1", "3"), "continue: the settings read back from the config")
again = g.do("load logs/runload_a", LOADED)
same(again, ("2", "0", "1", "3"), "continue: the run's save changes nothing")
check(again[4] == a[4], "continue: the same run")
g.quit()
sys.exit(t.verdict())
