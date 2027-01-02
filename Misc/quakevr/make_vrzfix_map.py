# make_vrzfix_map.py -- writes quakevr/maps/vrzfix.map, the test hall for gl_zfix on static brush entities
# (func_illusionary; Quake/r_world.c R_AddBModelPassCalls; Misc/quakevr/zfix_static_test.sh), and with --compile builds
# it (qbsp, vis, light) and copies the .bsp/.lit beside it. quakevr_dev.wad textures only.
#
#   python Misc/quakevr/make_vrzfix_map.py [--compile] [--tools DIR] [--work DIR]
#
# One hall (2048 x 1504, 256 high; floor z 0; north = +y). The player starts at (0, -664) facing the north wall, 1400
# units away: far enough for gl_zfix's push back (1/4096 of the distance: a third of a unit there) to matter. On that
# wall, left to right (x -360, -180, 0, 180, 360; each 96 wide, z 24 to 120), five func_illusionary (static entities):
#   1. proud: an opaque slab 1 unit proud of the wall (a sign, a panel): seen with and without the push;
#   2. decal: an alpha-tested one ({qvr_arrow) an eighth of a unit proud (a decal): never pushed, so seen from afar;
#   3. thin: an opaque one a quarter of a unit proud: pushed behind the wall from about 1024 units away, as a func_wall
#      there is (the price of the push; before Ironwail's fix for its issue 584 a static entity got none);
#   4. glass: a translucent one (alpha 0.5) whose face lies in the wall's own plane;
#   5. flush: an opaque one in the wall's own plane: both lose to the wall here, with the push or without.
# Keep the order in step with zfix_static_test.sh / zfix_static_shots.py (they find the first three by their places,
# left to right, and want no other).
import argparse
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
DEFAULT_TOOLS = "C:/OHWorkspace/ericw-tools-2.0.0-alpha11-win64"
NAME = "vrzfix"
OUT = os.path.join(ROOT, "quakevr", "maps", NAME + ".map")


def box(x0, y0, z0, x1, y1, z1, tex, top=None):
    top = top or tex
    return "\n".join([
        "{",
        f"( {x0} {y0} {z0} ) ( {x0} {y0+1} {z0} ) ( {x0} {y0} {z0+1} ) {tex} [ 0 -1 0 0 ] [ 0 0 -1 0 ] 0 1 1",
        f"( {x0} {y0} {z0} ) ( {x0} {y0} {z0+1} ) ( {x0+1} {y0} {z0} ) {tex} [ 1 0 0 0 ] [ 0 0 -1 0 ] 0 1.5 1.5",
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

X0, X1, Y0, Y1, Z1, ZB = -1024, 1024, -768, 736, 256, -32
B.append(box(X0 - 16, Y0 - 16, Z1, X1 + 16, Y1 + 16, Z1 + 16, "qvr_ceiling"))
B.append(box(X0 - 16, Y0 - 16, ZB, X0, Y1 + 16, Z1, WALL))
B.append(box(X1, Y0 - 16, ZB, X1 + 16, Y1 + 16, Z1, WALL))
B.append(box(X0, Y0 - 16, ZB, X1, Y0, Z1, WALL))
B.append(box(X0, Y1, ZB, X1, Y1 + 16, Z1, WALL))
B.append(box(X0, Y0, ZB, X1, Y1, 0, WALL, FLOOR))

# ---- the five static entities on the north wall (its face at y = Y1), left to right
PLAYER_Y = Y1 - 1400
PATCHES = [  # (x, the face's y, the box's far y, texture, extra keys)
    (-360, Y1 - 1, Y1, "qvr_target", {}),            # 1. proud
    (-180, Y1 - 0.125, Y1, "{qvr_arrow", {}),        # 2. decal
    (0, Y1 - 0.25, Y1, "qvr_hazard", {}),            # 3. thin
    (180, Y1, Y1 + 8, "qvr_button", {"alpha": "0.5"}),  # 4. glass (in the wall's plane)
    (360, Y1, Y1 + 8, "qvr_panel", {}),              # 5. flush (in the wall's plane)
]
for (x, face, far, tex, keys) in PATCHES:
    E.append(entity({"classname": "func_illusionary", **keys}, [box(x - 48, face, 24, x + 48, far, 120, tex)]))

# ---- player, lights
E.append(entity({"classname": "info_player_start", "origin": f"0 {PLAYER_Y} 24", "angle": "90"}))
for x in range(-768, 769, 384):
    for y in (-512, 0, 512):
        B.append(box(x - 48, y - 8, Z1 - 4, x + 48, y + 8, Z1, "qvr_light"))
        E.append(entity({"classname": "light", "origin": f"{x} {y} {Z1 - 40}", "light": "260", "wait": "0.5", "_color": "1 0.96 0.9"}))


def write(path):
    with open(path, "w", newline="\n") as f:
        f.write('// Game: Quake VR\n// Format: Valve\n// Written by Misc/quakevr/make_vrzfix_map.py: edit that, not this.\n'
                '// entity 0\n{\n"classname" "worldspawn"\n"mapversion" "220"\n'
                '"wad" "quakevr/wads/quakevr_dev.wad"\n"_tb_mod" "hipnotic;rogue;quakevr"\n'
                '"message" "Static Entities by a Wall"\n"worldtype" "2"\n"light" "60"\n"_vr_debris" "0"\n"_qvr_prelit" "1"\n')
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
