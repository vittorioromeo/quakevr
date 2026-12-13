#!/usr/bin/env python3
"""make_vrmelee_map.py -- the melee practice room (quakevr/maps/vrmelee.map; his note vrarena_2026-12-12_21-01-41: "a
small bespoke map just for melee"): one stone hall with a wooden floor, the scenario quakevr/scenarios/highlight_melee.txt
opens it. With --compile it builds the .bsp (qbsp, vis, light), strips id's pixels (bsp_strip_textures.py: the game
fills them in by name) and, with --check <rays>, looks for holes (bsp_holes.py).

    python Misc/quakevr/make_vrmelee_map.py [--compile] [--check 500000]

The room: 768 x 1024 x 256 units (23 x 31 x 8 m), nothing to trip on, no hazards. The player starts at its south end
facing the middle; to his right a panel on a post (func_vr_worldui, page "Melee Practice": the enemy, its weapon, Spawn,
Clear, Refill Health: Quake/vr/vr_meleeroom.cpp); to his left a rack with every melee weapon. The enemy appears on
the spot in the middle (an info_notnull named vr_melee_spot), only when he presses. Textures: Quake's own, all in the
shareware's pak0 (from the player's paks: Misc/trenchbroom/make_id_wad.py writes quakevr/wads/id_textures.wad).
"""
import argparse
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from maps.mapgeom import MapWriter, box  # noqa: E402

ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
NAME = "vrmelee"
OUT = os.path.join(ROOT, "quakevr", "maps", NAME + ".map")
TOOLS = "C:/OHWorkspace/ericw-tools-2.0.0-alpha11-win64"
WADS = ["quakevr/wads/id_textures.wad", "quakevr/wads/quakevr_dev.wad"]
WALL, TRIM, FLOOR, CEIL, BEAM, POST, LAMP = "wiz1_4", "church1_2", "woodflr1_4", "wood1_1", "wizwood1_5", "metal5_1", "light1_5"
HX, HY, H = 384, 512, 256  # the room's half width, half length, height
START = (0, -384)
SPOT = (0, 64)
PANEL_X = 136  # the panel's face (it looks west, at the start); its post behind it
# Every melee weapon (WID_*, weaponflags): axe, Mjolnir, the knight's sword, the death knight's, the chainsaw, the
# crowbar, the super axe. The sword in hand is the scenario's.
WEAPONS = [(2, 0), (3, 0), (13, 0), (13, 1), (14, 0), (17, 0), (18, 0)]
RACK_X0, RACK_X1, RACK_TOP = -216, -184, 36


def write():
    m = MapWriter()
    w = m.world
    # the shell
    w.append(box(-HX - 16, -HY - 16, -16, HX + 16, HY + 16, 0, FLOOR))
    w.append(box(-HX - 16, -HY - 16, H, HX + 16, HY + 16, H + 16, CEIL))
    for x0, y0, x1, y1 in ((-HX - 16, -HY - 16, -HX, HY + 16), (HX, -HY - 16, HX + 16, HY + 16),
                           (-HX, -HY - 16, HX, -HY), (-HX, HY, HX, HY + 16)):
        w.append(box(x0, y0, 0, x1, y1, H, WALL))
    # a trim round the walls' foot and head (flush enough not to catch a foot: 4 units)
    for z0, z1 in ((0, 16), (H - 16, H)):
        for x0, y0, x1, y1 in ((-HX, -HY, -HX + 4, HY), (HX - 4, -HY, HX, HY), (-HX + 4, -HY, HX - 4, -HY + 4),
                               (-HX + 4, HY - 4, HX - 4, HY)):
            w.append(box(x0, y0, z0, x1, y1, z1, TRIM))
    # the ceiling's beams, a lamp's glass under each crossing
    for y in (-384, -128, 128, 384):
        w.append(box(-HX + 4, y - 12, H - 28, HX - 4, y + 12, H, BEAM))
        for x in (-192, 0, 192):
            w.append(box(x - 16, y - 16, H - 32, x + 16, y + 16, H - 28, LAMP))
            m.add({"classname": "light", "origin": "%d %d %d" % (x, y, H - 56), "light": "230", "wait": "0.55",
                   "_color": "1 0.93 0.82"})
    # the rack to the start's left: a board on two posts, the weapons on it
    y0, y1 = START[1] - 36 * (len(WEAPONS) - 1) // 2 - 28, START[1] + 36 * (len(WEAPONS) - 1) // 2 + 28
    w.append(box(RACK_X0, y0, RACK_TOP - 6, RACK_X1, y1, RACK_TOP, BEAM))
    for y in (y0 + 4, y1 - 12):
        w.append(box(RACK_X0 + 4, y, 0, RACK_X1 - 4, y + 8, RACK_TOP - 6, BEAM))
    for i, (weapon, flags) in enumerate(WEAPONS):
        m.add({"classname": "func_weapon_grabbable", "origin": "%d %d %d" % ((RACK_X0 + RACK_X1) // 2, y0 + 28 + 36 * i, RACK_TOP + 10),
               "weapon": str(weapon), "weaponflags": str(flags), "spawnflags": "3", "angles": "0 90 0"})
    # the panel's post to the start's right (the panel a unit in front of it, facing the start)
    w.append(box(PANEL_X + 1, START[1] - 68, 0, PANEL_X + 7, START[1] + 68, 112, POST))
    m.add({"classname": "func_vr_worldui", "origin": "%d %d %d" % (PANEL_X, START[1], 58), "angle": "180",
           "page": "Melee Practice", "clip": "fit", "width": "128", "reach": "150"})
    # the players, and where the enemy appears
    m.add({"classname": "info_player_start", "origin": "%d %d 24" % START, "angle": "90"})
    for dx, dy in ((-64, -64), (64, -64), (0, -96)):
        m.add({"classname": "info_player_coop", "origin": "%d %d 24" % (START[0] + dx, START[1] + dy), "angle": "90"})
    m.add({"classname": "info_notnull", "targetname": "vr_melee_spot", "origin": "%d %d 0" % SPOT})
    m.write(OUT, {"classname": "worldspawn", "mapversion": "220", "wad": ";".join(WADS), "_tb_mod": "hipnotic;rogue;quakevr",
                  "message": "Melee Practice", "worldtype": "0", "light": "45", "_bounce": "1",
                  "_vr_debris": "0", "_vr_crates": "0", "_qvr_prelit": "1"},
            "// Game: Quake VR\n// Format: Valve\n// Generated by Misc/quakevr/make_vrmelee_map.py\n")
    print("%s: %d brushes, %d melee weapons on the rack, the panel, the enemy's spot at %d %d" % (NAME, len(w), len(WEAPONS), SPOT[0], SPOT[1]))


def compile_map(tools, work, check):
    os.makedirs(work, exist_ok=True)
    src, bsp = (os.path.join(work, NAME + ext) for ext in (".map", ".bsp"))
    shutil.copyfile(OUT, src)
    for cmd in ([os.path.join(tools, "qbsp.exe"), "-nolog", "-nopercent", "-wadpath", ROOT, src, bsp],
                [os.path.join(tools, "vis.exe"), "-nolog", "-nopercent", bsp],
                [os.path.join(tools, "light.exe"), "-nolog", "-nopercent", "-extra4", "-dirt", "-dirtscale", "1.2",
                 "-dirtdepth", "96", "-bounce", "-lit", "-lux", "-lightgrid", "-lightgrid_dist", "64", "64", "64", bsp]):
        result = subprocess.run(cmd, capture_output=True, text=True)
        lines = (result.stdout + result.stderr).splitlines()
        with open(os.path.join(work, os.path.basename(cmd[0]) + ".log"), "w") as log:
            log.write("\n".join(lines))
        bad = [l for l in lines if any(k in l.upper() for k in ("WARNING", "ERROR", "LEAK", "NOT FOUND"))]
        print("%s: exit %d%s" % (os.path.basename(cmd[0]), result.returncode, "".join("\n  " + b for b in bad[:12])))
        if result.returncode:
            sys.exit(1)
    for ext in (".bsp", ".lit", ".lux"):
        shutil.copyfile(os.path.join(work, NAME + ext), os.path.join(os.path.dirname(OUT), NAME + ext))
    # the shipped file carries none of id's pixels: their names and sizes only (the game fills them in: vr_maptex.cpp)
    if subprocess.run([sys.executable, os.path.join(HERE, "maps", "bsp_strip_textures.py"),
                       os.path.join(os.path.dirname(OUT), NAME + ".bsp")]).returncode:
        sys.exit(1)
    if check:
        subprocess.run([sys.executable, os.path.join(HERE, "maps", "bsp_holes.py"), bsp, "--rays", str(check), "--show", "10"])


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description="The melee practice room: writes vrmelee.map; --compile builds it.")
    ap.add_argument("--compile", action="store_true")
    ap.add_argument("--check", type=int, default=0, help="after --compile: this many rays looking for holes")
    ap.add_argument("--tools", default=TOOLS)
    ap.add_argument("--work", default=os.path.join(ROOT, "scratch", NAME + "_build"))
    args = ap.parse_args()
    if not os.path.exists(os.path.join(ROOT, WADS[0])):
        sys.exit("no %s: run python Misc/trenchbroom/make_id_wad.py first (id's textures, from your own paks)" % WADS[0])
    write()
    if args.compile:
        compile_map(args.tools, args.work, args.check)
