"""Melee audit (docs/vr-port/archive/MELEE_AUDIT_1211.md), part 2: the player's slashes swept across a standing body.

python slash_sweep.py gen <outdir>      writes the mock hand plays (vr_mock_play files) and run_<set>.txt scripts
python slash_sweep.py report <qlog>...  reads the game's console logs (developer 1, vr_debug_axestick 1) per case

A slash: the main hand swept right to left on an arc about the right shoulder (radius 0.5 m, 120 degrees, level at
chest height), at a hand speed; the blade turned `lead` degrees from the arc's radius toward the way it moves (0: the
edge leads square, the tip moving across the blade; +: the tip leads, so part of its motion is along the blade, as an
arm pushing out through the cut gives; -: the tip trails). `roll` turns the hand about the blade (the axe's edge
leading or not). Then the hand holds 0.4 s past the body and comes back over 0.35 s, as a recovering arm does.
Each case: the scene reset, `echo MACASE <id>`, the play; verdict lines from the embed hold's debug prints.
"""

import math
import os
import re
import sys

SHOULDER = (0.18, 1.35, -0.05)  # tracking space metres: x right, y up, -z forward
RADIUS = 0.5
SPEEDS = [1.5, 3.0, 5.0, 8.0]  # the hand's speed along its arc (m/s)
LEADS = [-30, 0, 20, 35, 50]
ROLLS = [0, 90]
SETS = [  # (id, weapon, target)
    ("sword_knight", "Knight's Sword", "monster_knight"),
    ("sword_grunt", "Knight's Sword", "monster_army"),
    ("axe_knight", "Axe", "monster_knight"),
    ("axe_grunt", "Axe", "monster_army"),
    ("saw_knight", "Chainsaw", "monster_knight"),
    ("saw_grunt", "Chainsaw", "monster_army"),
]


def pose(phi, lead, roll):
    # phi: the arc's angle, + to the left; the hand at the shoulder + RADIUS along it, the blade yawed phi + lead
    x = SHOULDER[0] - RADIUS * math.sin(math.radians(phi))
    z = SHOULDER[2] - RADIUS * math.cos(math.radians(phi))
    return "%.4f %.4f %.4f 0 %.2f %.2f" % (x, SHOULDER[1], z, phi + lead, roll)


def play(speed, lead, roll, grip):
    span = 120.0
    arc = RADIUS * math.radians(span)
    dur = arc / speed
    lines = ["0 main %s" % pose(-60, lead, roll)]
    if grip:
        lines.append("0 grip main 1")
    t = 0.3
    steps = 24
    for i in range(steps + 1):
        lines.append("%.4f main %s" % (t + dur * i / steps, pose(-60 + span * i / steps, lead, roll)))
    t += dur + 0.4
    lines.append("%.4f main %s" % (t, pose(60, lead, roll)))
    lines.append("%.4f main %s" % (t + 0.35, pose(-60, lead, roll)))
    lines.append("%.4f main %s" % (t + 0.6, pose(-60, lead, roll)))
    return "\n".join(lines) + "\n", t + 0.6


def gen(out):
    os.makedirs(out, exist_ok=True)
    for sid, weapon, target in SETS:
        scen = "meleeaudit_slash_" + sid
        grips = [1, 0] if sid.startswith("sword") else [0]
        cmds = ["developer 1", "vr_debug_axestick 1", "vr_scenario " + scen, "wait90"]
        n = 0
        for grip in grips:
            for roll in ROLLS:
                for speed in SPEEDS:
                    for lead in LEADS:
                        cid = "%s_g%d_r%d_s%g_l%d" % (sid, grip, roll, speed, lead)
                        text, length = play(speed, lead, roll, grip)
                        path = os.path.join(out, cid + ".txt").replace("\\", "/")
                        with open(path, "w", newline="\n") as f:
                            f.write(text)
                        if n:
                            cmds += ["vr_scenario reset", "wait60"]
                        cmds += ["echo MACASE " + cid, "vr_mock_play " + path, "wait%d" % int(length * 72 + 30)]
                        n += 1
        cmds += ["echo MACASE end", "toggleconsole", "quit"]
        with open(os.path.join(out, "run_%s.txt" % sid), "w", newline="\n") as f:
            f.write(";".join(cmds))
        print(sid, n, "cases")


PATS = [
    ("blow", re.compile(r"embedhold: blow of hand (\S+) at (.*?), kind (\S+), ([\d.]+) m/s, along ([-\d.]+), point ([-\d.]+): (.*)")),
    ("held", re.compile(r"embedhold: (.*) held by hand (\S+), ([-\d.]+) units in")),
    ("off", re.compile(r"embedhold: hand (\S+) off (.*?): (.*)")),
    ("free", re.compile(r"embedhold: (.*) comes free: (.*), hand (\S+), ([-\d.]+) units in")),
    ("notstuck", re.compile(r"embedhold: blow at (.*) not stuck: (.*)")),
    ("stuck", re.compile(r"axestick: (.*?) (\S+) (\S+) \(kind (\S+)\) at (\d+) u/s")),
]


def report(paths):
    cases = []
    for p in paths:
        cur = None
        with open(p, encoding="utf-8", errors="replace") as f:
            for line in f:
                line = line.rstrip()
                if line.startswith("MACASE "):
                    cur = dict(id=line[7:], ev=[])
                    if cur["id"] != "end":
                        cases.append(cur)
                    continue
                if cur is None:
                    continue
                for name, rx in PATS:
                    m = rx.search(line)
                    if m:
                        cur["ev"].append((name, m.groups(), line))
                        break
    agg = {}
    for c in cases:
        ev = c["ev"]
        blows = [g for n, g, _ in ev if n == "blow"]
        held = any(n == "held" for n, _, _ in ev)
        off = [g for n, g, _ in ev if n == "off"]
        free = [g for n, g, _ in ev if n == "free"]
        kinds = sorted(set(b[2] for b in blows))
        alongs = [float(b[4]) for b in blows]
        why = sorted(set(b[6][:60] for b in blows))
        outcome = "disarmed" if (held and off and not free) else ("stuck, came back" if held and free else (
            "stuck, held" if held else ("hit" if blows else "no blow")))
        c["outcome"] = outcome
        print("%-34s kinds %-8s along %-18s -> %-16s %s%s" % (
            c["id"], ",".join(kinds), ",".join("%.2f" % a for a in alongs[:4]), outcome,
            ("off: " + off[0][2][:70]) if off else "", (" | blow: " + "; ".join(why))[:160] if blows else ""))
        key = c["id"].rsplit("_s", 1)[0]
        speed = c["id"].rsplit("_s", 1)[1].split("_l")[0]
        lead = c["id"].rsplit("_l", 1)[1]
        agg.setdefault(key, {}).setdefault((float(speed), int(lead)), outcome)
    print("\nrate of disarms (D) / stuck-and-held (S) / came back (B) / hit only (h) / no blow (-) per set: rows speed, cols lead")
    code = {"disarmed": "D", "stuck, held": "S", "stuck, came back": "B", "hit": "h", "no blow": "-"}
    for key, grid in agg.items():
        leads = sorted(set(l for _, l in grid))
        speeds = sorted(set(s for s, _ in grid))
        print("%s   lead: %s" % (key, " ".join("%4d" % l for l in leads)))
        for s in speeds:
            print("   %4.1f m/s     %s" % (s, " ".join("%4s" % code.get(grid.get((s, l)), "?") for l in leads)))
        n = len(grid)
        d = sum(1 for v in grid.values() if v == "disarmed")
        print("   disarmed %d of %d" % (d, n))


if __name__ == "__main__":
    if sys.argv[1] == "gen":
        gen(sys.argv[2])
    else:
        report(sys.argv[2:])
