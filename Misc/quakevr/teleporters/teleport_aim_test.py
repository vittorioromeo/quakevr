#!/usr/bin/env python3
"""teleport_aim_test.py <agent> [case ...]: the teleport's aim through teleporters (throughgate, ROUND29; the author's note
vrteleporters_2026-12-24_20-32-20), headless, on the real buttons: the mock's hand aims, +teleport held, let go.

Each case stands him at a place, aims, and checks the aim (mp_teleport: valid, its spot, the teleporters it goes through)
and then where he is: on the spot shown (2 units), in the room it leads to, his view turned as walking through turns it.
Whole and blasted frames, near and far, at an angle, crouched, two in a row, turned exits, sills; beside a gate, a shut gate
and one too small for him: not through; walking through switched off: Quake's teleport takes him from inside it.
Ends "teleport_aim_test: N passed, M failed".
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import qvrtest

P, T = "vr_portals_turned_test", "vr_geomodwater_test"
STAND, LOW = "vr_mock_hand head", "vr_mock_hand head 0 1.0 0"


def carve(x, y, z, nx, ny, nz):
    return "%s carve %d %d %d %d %d %d 120" % (T, x, y, z, nx, ny, nz)


# gate side 2 (x -256) and side 4 (x 0, the scene telecarve_arc's), their whole frames blasted away
FRAME2 = ";".join([carve(-256, 616, 0, 0, 0, 1), carve(-304, 640, 48, 0, -1, 0), carve(-208, 640, 48, 0, -1, 0), carve(-256, 640, 110, 0, -1, 0)])
FRAME4 = ";".join([carve(0, 616, 0, 0, 0, 1), carve(-80, 640, 60, 0, -1, 0), carve(80, 640, 60, 0, -1, 0), carve(0, 640, 170, 0, -1, 0)])

# name: (map, before, x y z yaw, the hand's pitch, teleporters gone through, the box x0 x1 y0 y1 he ends in, his view's turn)
FB = (-700, 600, 940, 1400)
CASES = {
    # (the start map's skill gates, over a sill: Normal's hall behind the middle one; first: after a test map "start" is another campaign's)
    "skill": ("start", "skill 3", (544, 1330, 60, 90), 68, 1, (300, 800, 1448, 2400), 0),
    "near": ("vrteleporters", "", (-256, 560, 28, 90), 66, 1, FB, 0),
    "far": ("vrteleporters", "", (-256, 400, 28, 90), 66, 1, FB, 0),
    "angle": ("vrteleporters", "", (-316, 566, 28, 50), 66, 1, FB, 0),
    "near_smooth": ("vrteleporters", "vr_teleport_enabled 2", (-256, 560, 28, 90), 66, 1, FB, 0),
    "blasted_near": ("vrteleporters", FRAME2, (-256, 500, 28, 90), 66, 1, FB, 0),
    "blasted_far": ("vrteleporters", FRAME4, (0, 440, 28, 90), 66, 1, FB, 0),
    "blasted_angle": ("vrteleporters", FRAME4, (-90, 500, 28, 60), 66, 1, FB, 0),
    "sill": ("vrteleporters", "", (1180, 440, 28, 90), 66, 1, (900, 2100, 940, 1400), 0),
    "high_sill": ("vrteleporters", "", (1360, 440, 28, 90), 67, 1, (900, 2100, 940, 1400), 0),
    "turn90": ("vrteleporters", "", (-1280, 690, 28, 90), 66, 1, (-1500, -976, 1056, 1600), 90),
    "turn135": ("vrteleporters", "", (-1400, 456, 28, 225), 66, 1, (-1500, -976, 1056, 1600), -135),
    "two_in_a_row": ("vrteleporters", "vr_teleport_range 1200", (-1400, 560, 28, 180), 68.45, 2, (-1600, -960, 300, 768), 0),
    "crouched": ("vrteleporters", LOW, (1040, -304, 24, 0), 67, 1, (400, 1152, -384, 200), 90),
    "too_small": ("vrteleporters", "", (1040, -304, 28, 0), 68, 0, (400, 1152, -384, 200), 0),
    "beside": ("vrteleporters", "", (-150, 500, 28, 90), 68, 0, (-700, 600, 300, 640), 0),
    # (not seamless: the spot is in the teleporter, he comes out where it leads, facing as it says)
    "plain": ("vrteleporters", "vr_portals_walk 0", (-256, 500, 28, 90), 67, 0, FB, 0),
    "shut": ("vrteleporters", P + " lock 2", (-256, 500, 28, 90), 68, 0, (-700, 600, 300, 640), 0),
}


def script(name):
    level, before, (x, y, z, yaw), pitch, *_ = CASES[name]
    hand = "vr_mock_hand off -0.2 %s -0.3 %s 0 0" % ("0.7" if before == LOW else "1.2", pitch)
    smooth = "1" if "vr_teleport_enabled" not in before else "2"
    return ("echo CASE %s;map %s;wait30;god;notarget;%s;vr_teleport_enabled %s;%s;setpos %g %g %g 0 %g 0;wait5;noclip 0;wait15;%s;wait10;"
            "+teleport;wait8;echo AIMED;viewpos;vr_mp_status;-teleport;wait25;echo ENDED;viewpos;vr_mp_status;skill;vr_portals_walk 1;vr_mock_hand off;vr_teleport_range 400"
            % (name, level, STAND, smooth, before or "echo whole", x, y, z, yaw, hand))


def numbers(pattern, text):
    m = re.search(pattern, text)
    return [float(v) for v in m.groups()] if m else None


def main():
    agent = sys.argv[1] if len(sys.argv) > 1 else "round29"
    names = sys.argv[2:] or list(CASES)
    tally = qvrtest.Tally("teleport_aim_test")
    out = qvrtest.run_sh(agent, ["-Script", "developer 1;vr_geomod 1;vr_fixed_frames 1;" + ";".join(script(n) for n in names) + ";echo AIM_END;toggleconsole;quit",
                                 "-Filter", "^CASE|^\"skill|^AIMED|^ENDED|mp_teleport:|mp_player: .*self=1|^Player pos|teleport:|carried edict 1|^AIM_END",
                                 "-QuitOn", "^AIM_END", "-Timeout", "600"])
    text = out if isinstance(out, str) else out.stdout
    parts = {m.group(1): m.group(2) for m in re.finditer(r"CASE (\w+)(.*?)(?=CASE \w|AIM_END|\Z)", text, re.S)}
    for name in names:
        *_, gates, (x0, x1, y0, y1), turn = CASES[name]
        aimed, _, ended = parts.get(name, "").partition("ENDED")
        spot = numbers(r"mp_teleport: aiming=1 valid=1 .*?impact=([-\d.]+) ([-\d.]+) ([-\d.]+)", aimed)
        through = numbers(r"mp_teleport: .*through=(\d+)", aimed)
        org = numbers(r"org=([-\d.]+) ([-\d.]+) ([-\d.]+)", ended)
        yaws = [numbers(r"Player pos: \(.*?\) +[-\d.]+ +([-\d.]+)", part) for part in (aimed, ended)]
        tally.check(spot is not None and through == [gates], "%s: a valid aim through %d (%s, spot %s)" % (name, gates, through, spot))
        there = org is not None and x0 <= org[0] <= x1 and y0 <= org[1] <= y1
        tally.check(there, "%s: he ends in the room (%s)" % (name, org))
        off = max(abs(a - b) for a, b in zip(spot, org)) if spot and org else None
        # (Quake's own teleport throws him on, 300 units a second: some 75 to where he stops)
        tally.check(off is not None and off <= (90.0 if name == "plain" else 2.0), "%s: on the spot shown (off by %s)" % (name, off))
        got = ((yaws[1][0] - yaws[0][0] + 180) % 360 - 180) if all(yaws) else None
        tally.check(got is not None and abs((got - turn + 180) % 360 - 180) < 1.0, "%s: his view turned %s (%d)" % (name, got, turn))
        if name == "skill":
            skill = re.search(r'"skill" is "(\d)"', ended)
            tally.check(skill and skill.group(1) != "3", "skill: the gate's skill is set (%s)" % (skill and skill.group(0)))
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main())
