#!/usr/bin/env python3
"""flash_level_test.py <agent> -- the flashlight put out at every level change (ROUND28 "flashobs"; his words 2026-12-17:
"enemies are alerted when they see a beam of light. I will make the player's flashlight automatically start off after
every level transition").

Lit, then a changelevel (the console's, and a level's exit through its intermission, as play leaves a level): off
after, left where it was. In each mode: Immersive (vr_flashlight 1) on the belt and held in a hand, Always on Head
(vr_flashlight 2: worn, put out), and flat play (-flatscreenmode, F's vr_flashlight_toggle). A save made lit and loaded
keeps it lit. Reads `vr_flashlight_probe` (torchprobe <tag> mode <m> holder <h> placed <p> on <0|1> ...).

Runs e1m1.. (id1) in the kit's mock, fixed frames. Prints "flash_level_test: N passed, M failed" (exit status 1 on a
failure).
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import qvrtest  # noqa: E402


def W(n):
    return ["wait"] * n


def probe(tag):
    return W(10) + [f"vr_flashlight_probe {tag}"]


def level(cmd):
    """A level change and the new level's first frames (its restore done)."""
    return [cmd] + W(120)


def through_exit(nextmap):
    """The level's exit walked into (vr_goto_exit: the engine's own touch), its intermission begun, then the level
    changed from it (ExitIntermission's changelevel, as a press there sends: the mock's jump does not reach it)."""
    return ["vr_goto_exit"] + W(200) + level(f"changelevel {nextmap}")


def save_load(name):
    return [f"save {name}"] + W(10) + [f"load {name}"] + W(120)


SETUP = ["developer 1", "vr_fixed_frames 1", "vr_mock_fast 2", "r_norefresh 1"]


def vr_cmds():
    c = SETUP + ["vr_flashlight 1", "map e1m1"] + W(90) + ["god", "notarget"]
    # Immersive: lit on the belt; a changelevel.
    c += ["vr_flashlight_toggle"] + probe("belt_lit") + level("changelevel e1m2") + probe("belt_level")
    # Held in the off hand, lit; a changelevel.
    c += ["vr_flashlight_give left"] + W(10) + ["vr_flashlight_toggle"] + probe("held_lit")
    c += level("changelevel e1m3") + probe("held_level")
    # Lit, saved and loaded: kept lit; then out through the level's exit (its intermission).
    c += ["vr_flashlight_toggle"] + probe("save_lit") + save_load("flashobs_lvl") + probe("save_load")
    c += through_exit("e1m4") + probe("exit_level")
    # Always on Head: worn and lit from a fresh start; a changelevel; lit, saved, loaded; the exit.
    c += ["vr_flashlight 2", "map e1m1"] + W(90) + ["god", "notarget"] + probe("head_lit")
    c += level("changelevel e1m2") + probe("head_level")
    c += ["vr_flashlight_toggle"] + probe("head_save_lit") + save_load("flashobs_head") + probe("head_load")
    c += through_exit("e1m3") + probe("head_exit")
    return c


def flat_cmds():
    c = SETUP + ["vr_flashlight 1", "map e1m1"] + W(90) + ["god", "notarget"]
    c += ["vr_flashlight_toggle"] + probe("flat_lit") + level("changelevel e1m2") + probe("flat_level")
    c += ["vr_flashlight_toggle"] + probe("flat_save_lit") + save_load("flashobs_flat") + probe("flat_load")
    return c


def run(agent, name, cmds, extra=None):
    base = qvrtest.game_dir(agent)
    os.makedirs(f"{base}/id1", exist_ok=True)
    with open(f"{base}/id1/{name}.cfg", "w", newline="\n") as f:
        f.write("\n".join(cmds + ["toggleconsole", "quit"]) + "\n")
    args = ["-Script", f"exec {name}.cfg", "-Filter", "^$", "-Timeout", "600"]
    if extra:
        args += ["-ExtraArgs", extra]
    qvrtest.run_sh(agent, args)
    with open(f"{base}/qconsole.log", encoding="latin-1") as f:
        log = f.readlines()
    with open(f"{base}/{name}.log", "w", encoding="latin-1") as f:
        f.writelines(log)
    got = {}
    for l in log:
        m = re.search(r"torchprobe (\S+) mode (\S+) holder (-?\d+) placed \d+ on (\d)", l)
        if m:
            got[m.group(1)] = (m.group(2), int(m.group(3)), int(m.group(4)))
    maps = [m.group(1) for l in log for m in [re.search(r"vr_goto_exit: .* in the exit to (\S+)", l)] if m]
    maps += ["intermission"] * sum("put out for the level change (intermission)" in l for l in log)
    return got, maps


def main():
    agent = sys.argv[1] if len(sys.argv) > 1 else "dlsscpu"
    tally = qvrtest.Tally("flash_level_test")
    check = tally.check

    def want(got, tag, on, mode=None):
        g = got.get(tag)
        check(g is not None and g[2] == on and (mode is None or g[0] == mode),
              f"{tag}: {'lit' if on else 'out'}{' ' + mode if mode else ''} (got {g})")

    got, maps = run(agent, "flashobs_lvl", vr_cmds())
    want(got, "belt_lit", 1, "mounted")
    want(got, "belt_level", 0, "mounted")
    want(got, "held_lit", 1, "held")
    want(got, "held_level", 0, got.get("held_lit", ("held",))[0])
    want(got, "save_lit", 1)
    want(got, "save_load", 1, got.get("save_lit", ("?",))[0])
    want(got, "exit_level", 0)
    want(got, "head_lit", 1, "onhead")
    want(got, "head_level", 0, "onhead")
    want(got, "head_save_lit", 1, "onhead")
    want(got, "head_load", 1, "onhead")
    want(got, "head_exit", 0, "onhead")
    check(len(maps) == 4, f"both exits walked into and left from their intermission (vr_goto_exit: {maps})")

    got, _ = run(agent, "flashobs_flat", flat_cmds(), "-flatscreenmode")
    want(got, "flat_lit", 1)
    want(got, "flat_level", 0)
    want(got, "flat_save_lit", 1)
    want(got, "flat_load", 1)

    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main())
