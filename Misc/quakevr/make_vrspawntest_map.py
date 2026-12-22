# make_vrspawntest_map.py -- writes quakevr/maps/vrspawntest.map, the test room for players arriving where another stands
# (spawnspread: Quake/game/vr_spawnplace.cpp, Quake/vr/vr_spawnspread_test.cpp vr_spawn_spread_test,
# Misc/quakevr/spawn_spread_test.sh; docs/vr-port/archive/ROUND28.md "spawnspread"), and with --compile builds it (qbsp, vis,
# light) and copies the .bsp/.lit beside it. quakevr_dev.wad textures only.
#
#   python Misc/quakevr/make_vrspawntest_map.py [--compile] [--tools DIR] [--work DIR]
#
# One room (x -512..512, y -384..384, 192 high; floor z 0; north = +y) with ONE info_player_start and no coop starts, on
# the open floor at (256, -192) facing north. The test moves that start to its two stations (by these coordinates:
# keep them in step with vr_spawnspread_test.cpp) and respawns every seat there, each facing north:
#   - spawntest_hazards at (-256, 0): what a place beside a start must not be, each in a place the search tries before
#     the free ones (48 apart; the start's row, then the row before it):
#       right 1 (+48, 0)   a crucified zombie (a monster: solid, and it stays where it is)
#       left 1 (-48, 0)    a pit (96 deep)
#       right 2 (+96, 0)   a pillar (a wall; right 3 lies behind it)
#       left 2 (-96, 0)    water, 16 deep
#       left 3 (-144, 0)   a trigger_teleport (to spawntest_dest)
#       before (0, +48)    a trigger_changelevel (to vrstart: a player put in it ends the test's map)
#     free: (+48, +48), (-48, +48), (-96, +48) and the rows beyond.
#   - spawntest_closet at (256, 192): a closet 64 x 64 inside, its south wall a func_wall (qbsp fills a closet sealed
#     by the world's own brushes, in the player's hull too, as outside the map): no place beside its middle.
import argparse
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
DEFAULT_TOOLS = "C:/OHWorkspace/ericw-tools-2.0.0-alpha11-win64"
NAME = "vrspawntest"
OUT = os.path.join(ROOT, "quakevr", "maps", NAME + ".map")


def box(x0, y0, z0, x1, y1, z1, tex, top=None):
    top = top or tex
    return "\n".join([
        "{",
        f"( {x0} {y0} {z0} ) ( {x0} {y0+1} {z0} ) ( {x0} {y0} {z0+1} ) {tex} [ 0 -1 0 0 ] [ 0 0 -1 0 ] 0 1 1",
        f"( {x0} {y0} {z0} ) ( {x0} {y0} {z0+1} ) ( {x0+1} {y0} {z0} ) {tex} [ 1 0 0 0 ] [ 0 0 -1 0 ] 0 1 1",
        f"( {x0} {y0} {z0} ) ( {x0+1} {y0} {z0} ) ( {x0} {y0+1} {z0} ) {tex} [ -1 0 0 0 ] [ 0 -1 0 0 ] 0 1 1",
        f"( {x1} {y1} {z1} ) ( {x1} {y1+1} {z1} ) ( {x1+1} {y1} {z1} ) {top} [ 1 0 0 0 ] [ 0 -1 0 0 ] 0 1 1",
        f"( {x1} {y1} {z1} ) ( {x1+1} {y1} {z1} ) ( {x1} {y1} {z1+1} ) {tex} [ -1 0 0 0 ] [ 0 0 -1 0 ] 0 1 1",
        f"( {x1} {y1} {z1} ) ( {x1} {y1} {z1+1} ) ( {x1} {y1+1} {z1} ) {tex} [ 0 1 0 0 ] [ 0 0 -1 0 ] 0 1 1",
        "}"])


def entity(keys, brushes=()):
    return "{\n" + "".join(f'"{k}" "{v}"\n' for k, v in keys.items()) + "".join(b + "\n" for b in brushes) + "}"


B = []
E = []
WALL, FLOOR, PANEL = "qvr_wall", "qvr_floor", "qvr_panel"
X0, X1, Y0, Y1, Z1 = -512, 512, -384, 384, 192
PIT = 96  # the pit's depth
ZB = -PIT - 16

# ---- the room: ceiling, walls, the pit's floor under everything
B.append(box(X0 - 16, Y0 - 16, Z1, X1 + 16, Y1 + 16, Z1 + 16, "qvr_ceiling"))
B.append(box(X0 - 16, Y0 - 16, ZB, X0, Y1 + 16, Z1, WALL))
B.append(box(X1, Y0 - 16, ZB, X1 + 16, Y1 + 16, Z1, WALL))
B.append(box(X0, Y0 - 16, ZB, X1, Y0, Z1, WALL))
B.append(box(X0, Y1, ZB, X1, Y1 + 16, Z1, WALL))
B.append(box(X0, Y0, ZB, X1, Y1, -PIT, WALL, FLOOR))

# ---- the hazards' station; the floor round its pit
HX, HY = -256, 0
PX0, PX1, PY0, PY1 = HX - 72, HX - 24, HY - 24, HY + 24
B.append(box(X0, Y0, -PIT, PX0, Y1, 0, WALL, FLOOR))
B.append(box(PX1, Y0, -PIT, X1, Y1, 0, WALL, FLOOR))
B.append(box(PX0, Y0, -PIT, PX1, PY0, 0, WALL, FLOOR))
B.append(box(PX0, PY1, -PIT, PX1, Y1, 0, WALL, FLOOR))
B.append(box(HX + 80, HY - 24, 0, HX + 112, HY + 24, Z1, PANEL))                      # right 2: the pillar
B.append(box(HX - 120, HY - 24, 0, HX - 72, HY + 24, 16, "*qvr_water"))               # left 2: water
E.append(entity({"classname": "monster_zombie", "spawnflags": "1", "origin": f"{HX + 48} {HY} 24", "angle": "90"}))
E.append(entity({"classname": "trigger_teleport", "target": "spawntest_dest"},
                [box(HX - 168, HY - 24, 0, HX - 120, HY + 24, 64, "trigger")]))       # left 3
E.append(entity({"classname": "info_teleport_destination", "targetname": "spawntest_dest", "origin": "0 -320 24",
                 "angle": "90"}))
E.append(entity({"classname": "trigger_changelevel", "map": "vrstart"},
                [box(HX - 24, HY + 24, 0, HX + 24, HY + 72, 64, "trigger")]))         # before the start

# ---- the closet: 64 x 64 inside, sealed
CX, CY, CH = 256, 192, 96
B.append(box(CX - 48, CY - 48, 0, CX - 32, CY + 48, CH, PANEL))
B.append(box(CX + 32, CY - 48, 0, CX + 48, CY + 48, CH, PANEL))
E.append(entity({"classname": "func_wall"}, [box(CX - 32, CY - 48, 0, CX + 32, CY - 32, CH, PANEL)]))  # the south wall
B.append(box(CX - 32, CY + 32, 0, CX + 32, CY + 48, CH, PANEL))
B.append(box(CX - 48, CY - 48, CH, CX + 48, CY + 48, CH + 16, PANEL))
E.append(entity({"classname": "light", "origin": f"{CX} {CY} 80", "light": "120", "wait": "1"}))

# ---- the player (the map's only start), lights
E.append(entity({"classname": "info_player_start", "origin": "256 -192 24", "angle": "90"}))
for x in range(-384, 385, 256):
    for y in (-256, 0, 256):
        B.append(box(x - 48, y - 8, Z1 - 4, x + 48, y + 8, Z1, "qvr_light"))
        E.append(entity({"classname": "light", "origin": f"{x} {y} {Z1 - 40}", "light": "220", "wait": "0.6", "_color": "1 0.96 0.9"}))


def write(path):
    with open(path, "w", newline="\n") as f:
        f.write('// Game: Quake VR\n// Format: Valve\n// Written by Misc/quakevr/make_vrspawntest_map.py: edit that, not this.\n'
                '// entity 0\n{\n"classname" "worldspawn"\n"mapversion" "220"\n'
                '"wad" "quakevr/wads/quakevr_dev.wad"\n"_tb_mod" "hipnotic;rogue;quakevr"\n'
                '"message" "Arriving Side by Side"\n"worldtype" "2"\n"light" "60"\n"_vr_debris" "0"\n"_qvr_prelit" "1"\n')
        f.write("\n".join(B) + "\n}\n")
        for i, e in enumerate(E):
            f.write(f"// entity {i + 1}\n{e}\n")


def compile_map(tools, work):
    os.makedirs(work, exist_ok=True)
    src = os.path.join(work, NAME + ".map")
    bsp = os.path.join(work, NAME + ".bsp")
    shutil.copyfile(OUT, src)
    for cmd in ([os.path.join(tools, "qbsp.exe"), "-nolog", "-nopercent", "-wadpath", ROOT, src, bsp],
                [os.path.join(tools, "vis.exe"), "-nolog", "-nopercent", bsp],
                [os.path.join(tools, "light.exe"), "-nolog", "-nopercent", "-extra4", "-lit", bsp]):
        result = subprocess.run(cmd, capture_output=True, text=True)
        lines = (result.stdout + result.stderr).splitlines()
        warnings = [l for l in lines if "WARNING" in l.upper() or "ERROR" in l.upper() or "LEAK" in l.upper()]
        print(f"{os.path.basename(cmd[0])}: exit {result.returncode}" + "".join("\n  " + w for w in warnings[:12]))
        if result.returncode:
            sys.exit(1)
    for ext in (".bsp", ".lit"):
        shutil.copyfile(os.path.join(work, NAME + ext), os.path.join(os.path.dirname(OUT), NAME + ext))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--compile", action="store_true")
    parser.add_argument("--tools", default=DEFAULT_TOOLS)
    parser.add_argument("--work", default=os.path.join(ROOT, "scratch", NAME + "_build"))
    args = parser.parse_args()
    write(OUT)
    print(f"wrote {OUT}: {len(B)} brushes, {len(E)} entities")
    if args.compile:
        compile_map(args.tools, args.work)


if __name__ == "__main__":
    main()
