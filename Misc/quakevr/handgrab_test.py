"""handgrab_test.py -- H (flat screen's Grab) takes things by hand (ROUND "handgrab").

    python handgrab_test.py <agent> [hand|cross|live|still|gun|fly ...] [--logs folder]

hand   a rock, a brick, a gib, a limb and a torch at the feet: the hand reaches out and takes each; nothing of the force
       grab in the log (its launch, catch, buzz); a rock too far for an arm stays where it lies.
cross  a grid of things (a rock, a crate, a dead grunt), places and view angles: how often the left hand is drawn right of
       the right one, in the hold and on the way to it. Prints the shares; fails above CROSS_MOST.
live   H takes a grunt with both free hands or just the empty hand when armed. H again releases both.
fly    A held scrag hovers until a downward flick or a fast retreat.
still  a grunt held by the chest, the view still: nothing counts as a pull, and it breaks free when it does of a VR hand (4 s).
gun    H on the gun in its hands: VR's tug; let go of with H, or torn loose by stepping back; aimed just past the gun: the body.
Verdict: `handgrab: N passed, M failed`.
"""
import argparse
import math
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from qvrtest import Tally, lane_env, run_sh

# Of the grabs, with the wrists crossed as held or on the way. Measured 2026-12-26: 12% held, 27% on the way before each hand
# took its own side; none of 25 since a held hand looks for a better place on its own side only. One of 25 is let pass.
CROSS_MOST = 0.05
STILL_TIME = 4.0   # s a grunt is held by a still VR hand before he shoves it off (raggrab_test.py shove, seeds 7 8 9)
CROSS_UNITS = 1.0  # a left hand this far right of the right one: crossed (4 cm)
THINGS = {
    "rock": "debris:progs/vr_rock2.mdl",
    "brick": "debris:progs/vr_brick2.mdl",
    "gib": "gib:progs/gib1.mdl",
    "limb": "limb:progs/soldier.mdl",
    "torch": "light_torch_small_walltorch",
    "crate": "vr_crate",
}
FILTER = "|".join((r"^HANDGRAB", r"^flat grab:", r"^force grab", r"^hold place", r"across the view", r"foegrab:", r"tug", r"its weapon", r"yanked", r"winds up", r"limb grab", r"Unknown command",
                   r"gripscan: ", r"^ragdoll \d+ monster_wizard", r"^knockdown:", r"ERROR", r"exit="))
START = ["god", "notarget", "impulse 150", "impulse 170", "noclip 0"]
PRESS = ["vr_mock_key h down", "wait4", "vr_mock_key h up"]
AT = "setpos -280 -200 25 0 90 0"


def play(agent, lane, script):
    text = ";".join(["map vrtesthall", "wait30", "developer 1", "vr_flat_grab_hold 0", "vr_grab_gibs 2", "vr_flat_bob 0", *script,
                     "echo HANDGRAB DONE", "toggleconsole", "quit"])
    return run_sh(agent, ["-ExtraArgs", "-flatscreenmode -loopbackonly", "-Timeout", "200", "-NoDraw", "-Script", text, "-Filter", FILTER],
                  None, lane_env(lane))


def cases(log):
    return {p.partition("\n")[0].strip(): p.partition("\n")[2] for p in re.split(r"(?m)^HANDGRAB CASE ", log)[1:]}


def hand(agent, tally, logs):
    s = []
    for name, far in [(n, 18) for n in ("rock", "brick", "gib", "limb", "torch")] + [("rock", 44)]:
        s += ["map vrtesthall", "wait30", *START, AT, "wait20", "sv_random_seed 7", "vr_gripscan %s floor 1 %d" % (THINGS[name], far), "wait60",
              "vr_gripscan look", "wait30", "echo HANDGRAB CASE %s %d" % (name, far), *PRESS, "wait60", "vr_hold_place"]
    log = play(agent, 1, s)
    logs["hand"] = log
    got = cases(log)
    for name in ("rock", "brick", "gib", "limb", "torch"):
        t = got.get(name + " 18", "")
        tally.check("hand reaches for" in t and re.search(r"flat grab: took .* with", t) and re.search(r"hold place: \w+ \d", t),
                    "%s: reached for and held" % name)
        tally.check(t and "force grab" not in t, "%s: nothing of the force grab" % name)
    t = got.get("rock 44", "")
    tally.check(t and "nothing grabbable" in t and not re.search(r"hold place: \w+ \d", t), "a rock past the arm's reach stays there")


def live(agent, tally, logs):
    """Check actual grips, including the free hand when armed."""
    spots = {"arm": (30, 90), "chest": (16, 90), "upper chest": (5, 90), "gun arm": (32, 78)}  # the view's pitch and yaw
    spots["armed"] = spots["chest"]
    s = []
    for name, (pitch, yaw) in spots.items():
        weapon = ["vr_test_give_wid 4", "impulse 149", "wait10"] if name == "armed" else []
        s += ["map vrtesthall", "wait30", *START, *weapon, "vr_foegrab_debug 1", "vr_agrunt_debug 2", AT, "wait20", "sv_random_seed 7", "vr_test_spawn 0", "vr_test_spawn_dist 34",
              "impulse 241", "wait30", "setpos -280 -200 25 %.1f %.1f 0" % (pitch, yaw), "noclip 0", "wait10", "echo HANDGRAB CASE %s" % name,
              *PRESS, "wait30", "vr_foegrab_status", "vr_flat_fg_report", "echo HANDGRAB CASE %s let go" % name, *PRESS, "wait30", "vr_foegrab_status"]
    log = play(agent, 1, s)
    logs["live"] = log
    got = cases(log)
    for name in spots:
        t = got.get(name, "")
        hands = dict(re.findall(r"(off|main) hand holds (\d+) part", t))
        want = {"off"} if name == "armed" else {"off", "main"}
        tally.check(set(hands) == want and len(set(hands.values())) == 1, "%s: same grunt held by %s" % (name, hands))
        tally.check(t and "force grab" not in t, "%s: nothing of the force grab" % name)
        t = got.get(name + " let go", "")
        tally.check("no enemy held" in t, "%s: H again releases every grip" % name)


def fly(agent, tally, logs):
    s = []
    moves = {"yank": ["cl_pitchspeed 480", "+lookdown", "wait12", "-lookdown"],
             "speed": ["cl_backspeed 320", "+back", "wait22", "-back"], "fall": ["-jump", "wait35"]}
    for mode, move in moves.items():
        height = 104 if mode == "fall" else 64
        jump = ["+jump", "wait10"] if mode == "fall" else []
        s += ["sv_random_seed 7", "map vrtesthall", "wait60", *START, "vr_foegrab_debug 1", "vr_knockdown_debug 2",
              "vr_test_spawn_facing 2", f"setpos -300 0 {height} 0 0 0", "wait5", "vr_physics_spawn monster_wizard 38",
              "wait24", "setpos -300 0 24 -27 0 0", "wait5", "noclip 0", "wait11", *jump, "echo HANDGRAB CASE hover " + mode,
              *PRESS, "wait16" if jump else "wait75", "vr_foegrab_status", "vr_ragdoll_list", "echo HANDGRAB CASE " + mode,
              *move, "wait40", "vr_ragdoll_list", *PRESS, "wait35", "vr_ragdoll_list"]
    logs["fly"] = play(agent, 1, s)
    got = cases(logs["fly"])
    for mode in moves:
        t = got.get("hover " + mode, "")
        held = dict(re.findall(r"(off|main) hand holds (\d+) part", t))
        z = re.search(r"pelvis [-\d.]+ [-\d.]+ ([-\d.]+),", t)
        tally.check(len(held) == 2 and held["off"] == held["main"] and z and float(z[1]) > (95 if mode == "fall" else 58)
                    and "pulled out of flight" not in t,
                    mode + ": a two-handed hold stays airborne")
        t = got.get(mode, "")
        heights = re.findall(r"pelvis [-\d.]+ [-\d.]+ ([-\d.]+),", t)
        tally.check("pulled out of flight (%s)" % mode in t and heights and float(heights[-1 if mode == "speed" else 0]) < 30,
                    mode + ": loses lift and ends up on the floor")


def still(agent, tally, logs):
    """A grunt held with the view still: the hand's own way there (its reach, the lean) is no pull, which would begin his time anew."""
    s = ["map vrtesthall", "wait30", *START, "vr_foegrab_debug 1", AT, "wait20", "tune vr_agrunt_ragfire_held 0", "vr_test_spawn 0",
         "vr_test_spawn_dist 34", "impulse 241", "wait30", "setpos -280 -200 25 16 90 0", "noclip 0", "sv_random_seed 7", "wait10",
         "echo HANDGRAB CASE still", *PRESS, "wait400"]
    log = play(agent, 1, s)
    logs["still"] = log
    t = cases(log).get("still", "")
    wind = re.search(r"winds up after ([\d.]+) s", t)
    tally.check("limb grab: monster_army" in t and "yanked (" not in t, "a still view: held, and nothing of it counts as a pull")
    tally.check(wind and abs(float(wind[1]) - STILL_TIME) < 0.3, "a still view: he winds up after %s s (a VR hand: %.1f)" % (wind[1] if wind else "-", STILL_TIME))


def gun(agent, tally, logs):
    """The armed grunt of the scene flat_grab_live: H on its launcher, and on the leg behind it, which the launcher keeps the hand off."""
    pull = ["cl_backspeed 200", "+back", "wait100", "-back", "wait10"]
    s = []
    for name, pitch, yaw, then in (("gun", 34, 86, PRESS), ("gun pulled", 34, 86, pull), ("beside the gun", 30, 88, PRESS)):
        s += ["map vrtesthall", "wait30", "vr_agrunt_debug 1", "vr_foegrab_debug 1", "vr_knockdown_debug 1", "vr_scenario flat_grab_live", "wait60",
              "setpos 0 -288 25 %d %d 0" % (pitch, yaw), "noclip 0", "wait20", "echo HANDGRAB CASE %s" % name, *PRESS, "wait30",
              "echo HANDGRAB CASE %s then" % name, *then, "wait30"]
    log = play(agent, 1, s)
    logs["gun"] = log
    got = cases(log)
    held = "holds on to the enemy's weapon"
    tally.check(held in got.get("gun", "") and "tug won" not in got["gun"], "the gun: held, still in its hands with the hand still")
    tally.check("(let go;" in got.get("gun then", ""), "the gun: H again lets go")
    tally.check(held in got.get("gun pulled", "") and "yanked out of its hand by player" in got.get("gun pulled then", ""), "the gun: torn loose by stepping back")
    tally.check("limb grab: monster_army" in got.get("beside the gun", ""), "beside the gun: the body, though the gun is in the way")


def grid(name):
    """Spots left of, behind and right of the thing, the view turned a little off it each way."""
    s = []
    ahead, y = (22, -102) if name == "corpse" else (18, -200)
    for dx in (-10, 0, 10):
        for off in (-6, 0, 6):
            bearing = math.degrees(math.atan2(ahead, -dx))
            pitch = math.degrees(math.atan2(44 if name != "crate" else 30, math.hypot(ahead, dx)))
            yaw = bearing + off / max(math.cos(math.radians(pitch)), 0.3)
            s += ["map vrtesthall", "wait30", *START, AT, "wait20", "sv_random_seed 7"]
            if name == "corpse":
                s += ["vr_test_spawn 0", "vr_test_spawn_dist 40", "impulse 241", "wait10", "vr_test_kill 1", "wait120", "impulse 170"]
            else:
                s += ["vr_gripscan %s floor 1 18" % THINGS[name], "wait60"]
            s += ["setpos %d %d 25 %.1f %.1f 0" % (-280 + dx, y, pitch, yaw), "wait40", "vr_flat_fg_report",
                  "echo HANDGRAB CASE %s %d %d" % (name, dx, off), *PRESS, "wait50", "vr_flat_fg_report"]
    return s


def cross(agent, tally, logs):
    names = ("rock", "crate", "corpse")
    with ThreadPoolExecutor(2) as pool:
        out = list(pool.map(lambda k: play(agent, k + 1, grid(names[k])), range(len(names))))
    logs["cross"] = "".join(out)
    held = way = n = 0
    for name, log in zip(names, out):
        h = w = m = 0
        for case, t in cases(log).items():
            r = re.search(r"left hand is (-?[\d.]+) units right of the right one, (-?[\d.]+) at most", t)
            if not r or not re.search(r"flat grab: (took|drags|equipped|grabbed|carries)", t):
                continue
            m += 1
            h += float(r[1]) > CROSS_UNITS
            w += float(r[2]) > CROSS_UNITS
        print("  %-7s %2d grabs: %2d crossed as held, %2d crossed on the way" % (name, m, h, w))
        held, way, n = held + h, way + w, n + m
    print("  all     %2d grabs: %.0f%% crossed as held, %.0f%% on the way" % (n, 100 * held / max(n, 1), 100 * way / max(n, 1)))
    tally.check(n >= 18, "enough of the grid was grabbed (%d of 27)" % n)
    tally.check(n and held <= CROSS_MOST * n and way <= CROSS_MOST * n, "the hands stay on their own sides")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("agent")
    ap.add_argument("what", nargs="*")
    ap.add_argument("--logs")
    a = ap.parse_args()
    tally, logs = Tally("handgrab"), {}
    for what in a.what or ("hand", "cross", "live", "still", "gun", "fly"):
        {"hand": hand, "cross": cross, "live": live, "still": still, "gun": gun, "fly": fly}[what](a.agent, tally, logs)
    if a.logs:
        Path(a.logs).mkdir(parents=True, exist_ok=True)
        for k, v in logs.items():
            Path(a.logs, k + ".log").write_text(v, encoding="utf-8")
    sys.exit(tally.verdict())


if __name__ == "__main__":
    main()
