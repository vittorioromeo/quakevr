#!/usr/bin/env python3
"""deathload_test.py <agent> [id1|hipnotic|rogue ...]: dying after an autosave loads that autosave, for each campaign
started from the hub (his note 2026-12-01: Dissolution of Eternity chosen with vrstart's buttons, through the
portal, episode 1, died in r1m1 with its autosave there: back on Quake's start map instead).

The game is driven through its -cmdinbox (as hub_start_test.py), not a start-up script: QC's respawn queues its
`restart` (localcmd) and the autoload its `load` at the end of the command buffer, behind whatever a script still holds,
so a script's later waits would hold them back; with the buffer empty they run as in real play.

Each campaign:
  1. vrstart; the campaign's lectern command (vr_activestartpaknameidx N), the player set in the teleporter; the Run
     Setup screen opens (its cursor on Start), A pressed: the campaign's start map;
  2. the first episode's map (changelevel, as its episode gate does); the level-start autosave (sv_autosave 1,
     vr_autosave_level_start 1) written: autosave/<map> (Quake's) or autosave/<folder>~<map>;
  3. vr_hurt 500 (dead), then the trigger pressed as a player would: QC's respawn, its restart, the autoload;
  4. "Loading game from autosave/..." and `status` says the episode's map, the active campaign still the campaign.
Ends "deathload_test: N passed, M failed".
"""
import os
import re
import subprocess
import sys
import time

import qvrtest

# (campaign folder, lectern index, its first episode's map, its autosave's name)
CAMPAIGNS = {
    "id1": (0, "e1m1", "autosave/e1m1.sav"),
    "hipnotic": (1, "hip1m1", "autosave/hipnotic~hip1m1.sav"),
    "rogue": (2, "r1m1", "autosave/rogue~r1m1.sav"),
}


def main():
    agent = sys.argv[1] if len(sys.argv) > 1 else "questi"
    flat = "--flat" in sys.argv[2:]
    which = [a for a in sys.argv[2:] if a != "--flat"] or list(CAMPAIGNS)
    tree = qvrtest.tree(agent)
    os.makedirs(tree + "/scratch", exist_ok=True)
    inbox = tree + "/scratch/deathload_inbox.txt"
    out = tree + "/scratch/deathload_run.txt"
    log_path = qvrtest.game_dir(agent) + "/qconsole.log"
    open(inbox, "w").close()
    # (flat: his note's game, the keyboard and mouse; VR: the mock headset's buttons. The death menu on, as shipped.)
    press = "vr_mock_key mouse1 down;wait5;vr_mock_key mouse1 up" if flat else \
        "vr_mock_button main trigger 1;wait5;vr_mock_button main trigger 0"
    accept = "vr_mock_key enter" if flat else "vr_mock_button main primary 1;wait5;vr_mock_button main primary 0"
    run = subprocess.Popen([qvrtest.BASH, qvrtest.KIT + "/run.sh", agent, "-Script",
                            "vr_log_flush_frames 1;%sdeveloper 1;reset vr_death_menu;echo DL_READY" % ("vr_enabled 0;" if flat else ""),
                            "-ExtraArgs", "-cmdinbox " + inbox, "-Timeout", str(150 + 150 * len(which)), "-Filter", "."],
                           stdout=open(out, "w"), stderr=subprocess.STDOUT)
    started = time.time()

    def log():
        try:
            return open(log_path, encoding="latin1").read()
        except OSError:
            return ""

    def wait_for(pattern, count=1, limit=120.0):
        # (the harness's own safety net: the game's log read until the line shows, never a fixed sleep)
        t0 = time.time()
        while time.time() - t0 < limit:
            text = log()
            if text.count(pattern) >= count and os.path.getmtime(log_path) >= started:
                return text
            if run.poll() is not None:
                break
            time.sleep(0.1)
        return None

    def send(line):
        # (waitN as run.sh spells it: N wait commands, a frame each)
        parts = []
        for c in line.split(";"):
            m = re.fullmatch(r"wait(\d+)", c.strip())
            parts += qvrtest.waits(int(m.group(1))) if m else [c]
        with open(inbox, "a") as f:
            f.write(";".join(parts) + "\n")

    tally = qvrtest.Tally("deathload_test")
    check = tally.check

    check(wait_for("DL_READY", 1, 200) is not None, "the game started")
    for n, name in enumerate(which):
        index, first, save = CAMPAIGNS[name]
        tag = "DL_%s_" % name.upper()
        # 1. vrstart, the lectern's command, the teleporter (the Run Setup screen, A on Start)
        protocols = log().count("Using protocol")
        send("map vrstart;wait10;echo %sHUB" % tag)
        if not wait_for(tag + "HUB", 1, 120):
            check(False, "%s: vrstart loaded" % name)
            continue
        protocols = log().count("Using protocol")
        send("vr_activestartpaknameidx %d;setpos -1150 46 154 0 90 0;noclip;wait30;echo %sASKED" % (index, tag))
        wait_for(tag + "ASKED")
        send("wait2;%s;echo %sPRESSED" % (accept, tag))
        landed = wait_for("Using protocol", protocols + 1, 120)
        check(bool(landed), "%s: the portal: its start map loaded" % name)
        if not landed:
            continue
        send("wait30;vr_campaign_probe maps/start.bsp;vr_campaign_status;echo %sSTART" % tag)
        text = (wait_for(tag + "START") or log()).split(tag + "PRESSED", 1)[-1]
        check(re.search(r"maps/start\.bsp -> \S*[/\\]%s[/\\]" % name, text) is not None,
              "%s: the start map is the campaign's own" % name)
        check(re.search(r"VR active campaign: %s \(" % name, text) is not None, "%s: the active campaign is %s" % (name, name))
        # 2. the first episode's map (its episode gate's changelevel), an autosave there (the game's own name for it)
        saves = log().count("Saving game to " + save[:-4])
        protocols = log().count("Using protocol")
        send("wait30;noclip;changelevel %s" % first)  # (alone: the server's reconnect runs next, as in play)
        wait_for("Using protocol", protocols + 1, 120)
        send("wait200;vr_autosave_now")  # (the game's autosave, made now: its name, its rotation)
        saved = wait_for("Saving game to " + save[:-4], saves + 1, 120)
        check(bool(saved), "%s: %s's autosave written (%s)" % (name, first, save))
        if not saved:
            continue
        # 3. dead; a press asks for the death menu (shipped on); its Respawn (the first row): QC's respawn, its restart,
        # the autoload. (Each step its own line: QC's localcmd goes behind whatever a line still holds.)
        loads = log().count("Loading game from")
        opened = log().count("Death menu: opening")
        send("wait10;echo %sDYING;vr_hurt 500;wait150;%s" % (tag, press))
        check(bool(wait_for("Death menu: opening", opened + 1, 60)), "%s: dead, a press: the death menu" % name)
        time.sleep(0.5)  # deliberate input after the death menu opening guard
        send("wait10;" + accept)
        loaded = wait_for("Loading game from", loads + 1, 60)
        text = log()
        after = text.split(tag + "DYING", 1)[-1]
        check(re.search(r"Loading game from\s+" + re.escape(save), after) is not None,
              "%s: the respawn loaded %s" % (name, save))
        check("Autoload failed" not in after, "%s: no \"Autoload failed!\"" % name)
        # 4. where the player is now
        send("wait30;status;vr_campaign_status;echo %sAFTER" % tag)
        done = wait_for(tag + "AFTER", 1, 60)
        after = (done or log()).split(tag + "DYING", 1)[-1]
        m = re.findall(r"map:\s+(\S+)", after)
        check(bool(m) and m[-1] == first, "%s: back on %s after the respawn (status: %s)" % (name, first, m[-1] if m else "none"))
        check(re.search(r"VR active campaign: %s \(" % name, after) is not None, "%s: the active campaign still %s" % (name, name))
    send("disconnect;quit")
    try:
        run.wait(timeout=60)
    except subprocess.TimeoutExpired:
        check(False, "the game quit")
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main())
