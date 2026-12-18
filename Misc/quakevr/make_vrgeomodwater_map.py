# make_vrgeomodwater_map.py -- writes quakevr/maps/vrgeomodwater.map, the test room for floors over a pool blasted open
# (geomodwater3: Quake/vr/vr_geomod_water.cpp, "lids" and roofed liquids; Misc/quakevr/geomodwater_test.sh), and with
# --compile builds it (qbsp, vis, light) and copies the .bsp/.lit beside it. quakevr_dev.wad textures only.
#
#   python Misc/quakevr/make_vrgeomodwater_map.py [--compile] [--tools DIR] [--work DIR]
#
# One room (1024 x 768, 256 high; floor z 0; north = +y), the player at (0, -300) facing north, a pool in its middle
# (x -320..320, y -192..192, its floor z -128, the water's top z -16) crossed by two slabs, their tops the room's floor:
#   - "sunk" (y 64..128, z -24..0): it sinks 8 into the water, as e2m1's walkways do (the water under it ends at its
#     underside, 8 under the pool's surface: no surface of the water exists under it in the BSP);
#   - "flush" (y -128..-64, z -16..0): its underside is the water's top (the water's top face under it culled).
# vr_geomodwater_test finds them by these coordinates (keep them in step): blast water sunk / blast water flush.
# North of it, sealed off, the stack (reviewrest; fluidprop_test.sh's "stacked"; x -96..96, y 640..832): two pools one
# over the other over a dry basement: the upper's water z 0..48 on a slab 16 thick, air 32 high, the lower's z -96..-48
# on a slab 16 thick, the basement z -312..-112 (room for both).
import argparse
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
DEFAULT_TOOLS = "C:/OHWorkspace/ericw-tools-2.0.0-alpha11-win64"
NAME = "vrgeomodwater"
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
WALL, FLOOR = "qvr_wall", "qvr_floor"

X0, X1, Y0, Y1, Z1, ZB = -512, 512, -384, 384, 256, -144
PX0, PY0, PX1, PY1, POOL_FLOOR, WATER_TOP = -320, -192, 320, 192, -128, -16
B.append(box(X0 - 16, Y0 - 16, Z1, X1 + 16, Y1 + 16, Z1 + 16, "qvr_ceiling"))
B.append(box(X0 - 16, Y0 - 16, ZB - 16, X1 + 16, Y1 + 16, ZB, WALL))
B.append(box(X0 - 16, Y0 - 16, ZB, X0, Y1 + 16, Z1, WALL))
B.append(box(X1, Y0 - 16, ZB, X1 + 16, Y1 + 16, Z1, WALL))
B.append(box(X0, Y0 - 16, ZB, X1, Y0, Z1, WALL))
B.append(box(X0, Y1, ZB, X1, Y1 + 16, Z1, WALL))
# the floor (z 0) round the pool's hole, the pool's floor, the water
B.append(box(X0, Y0, ZB, X1, PY0, 0, WALL, FLOOR))
B.append(box(X0, PY1, ZB, X1, Y1, 0, WALL, FLOOR))
# (geoflood m2, vr_geomodwater_test lightcheck: a flood's light as its pool's) west of the pool a trough 40 wide
# (x -464..-424, y -128..128: narrower than the light fix's two insets), east of it a small pool lit from one end (a
# low light over its south end: its light falls off along it), both the water's top at z -16
TX0, TX1, TY0, TY1, T_FLOOR = -464, -424, -128, 128, -64
UX0, UX1, UY0, UY1, U_FLOOR = 368, 480, -128, 128, -80
for hx0, hx1, hy0, hy1, hfloor, sx0, sx1 in ((TX0, TX1, TY0, TY1, T_FLOOR, X0, PX0), (UX0, UX1, UY0, UY1, U_FLOOR, PX1, X1)):
    B.append(box(sx0, PY0, ZB, hx0, PY1, 0, WALL, FLOOR))
    B.append(box(hx1, PY0, ZB, sx1, PY1, 0, WALL, FLOOR))
    B.append(box(hx0, PY0, ZB, hx1, hy0, 0, WALL, FLOOR))
    B.append(box(hx0, hy1, ZB, hx1, PY1, 0, WALL, FLOOR))
    B.append(box(hx0, hy0, ZB, hx1, hy1, hfloor, WALL, "qvr_panel"))
    B.append(box(hx0, hy0, hfloor, hx1, hy1, WATER_TOP, "*qvr_water"))
E.append(entity({"classname": "light", "origin": f"{(UX0 + UX1) // 2} {UY0 + 16} 40", "light": "200", "wait": "1.5"}))
B.append(box(PX0, PY0, ZB, PX1, PY1, POOL_FLOOR, WALL, "qvr_panel"))
B.append(box(PX0, PY0, POOL_FLOOR, PX1, PY1, WATER_TOP, "*qvr_water"))
# the slabs across the pool (their tops the floor's)
B.append(box(PX0, 64, WATER_TOP - 8, PX1, 128, 0, WALL, FLOOR))    # sunk
B.append(box(PX0, -128, WATER_TOP, PX1, -64, 0, WALL, FLOOR))      # flush

E.append(entity({"classname": "info_player_start", "origin": "0 -300 24", "angle": "90"}))
for x in (-320, 0, 320):
    for y in (-224, 224):
        B.append(box(x - 48, y - 8, Z1 - 4, x + 48, y + 8, Z1, "qvr_light"))
        E.append(entity({"classname": "light", "origin": f"{x} {y} {Z1 - 40}", "light": "260", "wait": "0.6"}))

# the stack: its shell (walls, roof, the basement's floor), then the two slabs and their water
SX0, SX1, SY0, SY1, S_TOP, S_BOTTOM = -96, 96, 640, 832, 160, -312
B.append(box(SX0 - 16, SY0 - 16, S_BOTTOM - 16, SX1 + 16, SY1 + 16, S_BOTTOM, WALL))
B.append(box(SX0 - 16, SY0 - 16, S_TOP, SX1 + 16, SY1 + 16, S_TOP + 16, WALL))
B.append(box(SX0 - 16, SY0 - 16, S_BOTTOM, SX0, SY1 + 16, S_TOP, WALL))
B.append(box(SX1, SY0 - 16, S_BOTTOM, SX1 + 16, SY1 + 16, S_TOP, WALL))
B.append(box(SX0, SY0 - 16, S_BOTTOM, SX1, SY0, S_TOP, WALL))
B.append(box(SX0, SY1, S_BOTTOM, SX1, SY1 + 16, S_TOP, WALL))
for s_floor in (0, -96):
    B.append(box(SX0, SY0, s_floor - 16, SX1, SY1, s_floor, WALL, "qvr_panel"))
    B.append(box(SX0, SY0, s_floor, SX1, SY1, s_floor + 48, "*qvr_water"))
# (a light in each part: an entity in it also keeps qbsp from filling a sealed room in as outside)
for s_light in (120, -32, -200):
    E.append(entity({"classname": "light", "origin": f"0 736 {s_light}", "light": "200"}))


def write(path):
    with open(path, "w", newline="\n") as f:
        f.write('// Game: Quake VR\n// Format: Valve\n// Written by Misc/quakevr/make_vrgeomodwater_map.py: edit that, not this.\n'
                '// entity 0\n{\n"classname" "worldspawn"\n"mapversion" "220"\n'
                '"wad" "quakevr/wads/quakevr_dev.wad"\n"_tb_mod" "hipnotic;rogue;quakevr"\n'
                '"message" "Floors over Water"\n"worldtype" "2"\n"light" "60"\n"_vr_debris" "0"\n"_qvr_prelit" "1"\n')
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
