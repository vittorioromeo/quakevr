# make_vrcrush_map.py -- writes quakevr/maps/vrcrush.map, the test hall for ragdolls crushed by doors (vr_ragdoll_crush;
# Quake/vr/vr_box3d_crush.cpp, QC vr_crush.qc and vr_crush_test.qc; archive/ROUND26.md, "doorcrush"), and with --compile builds
# it (qbsp, vis, light) and copies the .bsp/.lit beside it. quakevr_dev.wad textures only.
#
#   python Misc/quakevr/make_vrcrush_map.py [--compile] [--tools DIR] [--work DIR]
#
# One hall (1536 x 1024, 256 high; floor z 0; north = +y), the player at (0, -400) facing north. Its brush entities are
# func_walls parked high along the north wall (z 160 up); vr_crush_test moves each where a case wants it (setorigin, then
# SUB_CalcMove: a door's, a lift's move) and back. Their targetnames (the test finds them so; keep them in step):
#   - crush_small: a 16 x 16 x 64 block (a door's edge on an arm, on a head);
#   - crush_big: a 112 x 112 x 64 slab (a whole body; a near miss beside one);
#   - crush_pair_a, crush_pair_b: two 16 x 16 x 48 slabs (a double door closing across a limb);
#   - crush_lift: a 128 x 128 x 16 platform (a body carried up on a lift, no ceiling above it).
# Each case's body lies on the open floor of its own place (x -512, -256, 0, 256, 512 along y 0).
import argparse
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
DEFAULT_TOOLS = "C:/OHWorkspace/ericw-tools-2.0.0-alpha11-win64"
NAME = "vrcrush"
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


def board(text, x, y, z, angle, scale="0.35"):
    E.append(entity({"classname": "func_worldtext_banner", "worldtext": text.replace("\n", "\\n"), "worldtext_halign": "1",
                     "worldtext_scale": scale, "angle": str(angle), "origin": f"{x} {y} {z}"}))


X0, X1, Y0, Y1, Z1, ZB = -768, 768, -512, 512, 256, -32
B.append(box(X0 - 16, Y0 - 16, Z1, X1 + 16, Y1 + 16, Z1 + 16, "qvr_ceiling"))
B.append(box(X0 - 16, Y0 - 16, ZB, X0, Y1 + 16, Z1, WALL))
B.append(box(X1, Y0 - 16, ZB, X1 + 16, Y1 + 16, Z1, WALL))
B.append(box(X0, Y0 - 16, ZB, X1, Y0, Z1, WALL))
B.append(box(X0, Y1, ZB, X1, Y1 + 16, Z1, WALL))
B.append(box(X0, Y0, ZB, X1, Y1, 0, WALL, FLOOR))

# ---- the movers, parked high along the north wall
MOVERS = [("crush_small", (-600, 440, 160, -584, 456, 224)),
          ("crush_big", (-420, 380, 160, -308, 492, 224)),
          ("crush_pair_a", (-200, 440, 160, -184, 456, 208)),
          ("crush_pair_b", (-120, 440, 160, -104, 456, 208)),
          ("crush_lift", (100, 360, 160, 228, 488, 176))]
for (name, (x0, y0, z0, x1, y1, z1)) in MOVERS:
    E.append(entity({"classname": "func_wall", "targetname": name}, [box(x0, y0, z0, x1, y1, z1, PANEL)]))
board("RAGDOLLS CRUSHED BY DOORS\nvr_crush_test 1 (Debug > Gore Tests)", 0, Y1 - 4, 120, 270)

# ---- player, lights
E.append(entity({"classname": "info_player_start", "origin": "0 -400 24", "angle": "90"}))
for x in range(-640, 641, 256):
    for y in (-384, 0, 384):
        B.append(box(x - 48, y - 8, Z1 - 4, x + 48, y + 8, Z1, "qvr_light"))
        E.append(entity({"classname": "light", "origin": f"{x} {y} {Z1 - 40}", "light": "220", "wait": "0.6", "_color": "1 0.96 0.9"}))


def write(path):
    with open(path, "w", newline="\n") as f:
        f.write('// Game: Quake VR\n// Format: Valve\n// Written by Misc/quakevr/make_vrcrush_map.py: edit that, not this.\n'
                '// entity 0\n{\n"classname" "worldspawn"\n"mapversion" "220"\n'
                '"wad" "quakevr/wads/quakevr_dev.wad"\n"_tb_mod" "hipnotic;rogue;quakevr"\n'
                '"message" "Crushed by Doors"\n"worldtype" "2"\n"light" "60"\n"_vr_debris" "0"\n"_qvr_prelit" "1"\n')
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
