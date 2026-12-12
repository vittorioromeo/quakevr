# make_vrmantle_map.py [--compile]: writes quakevr/maps/vrmantle.map, the flatscreen mantle's test map (vr_flatmantle_test,
# archive/ROUND24.md "Flatscreen mantle"), and with --compile builds it (qbsp, vis, light; C:\OHWorkspace\ericw-tools-2.0.0-alpha11-win64).
# A row of level blocks along x, each 96 wide and deep with a 64 gap, the lip along y 0 (facing -y), their tops at the
# heights in LIPS over the floor (z 0). Stand in front of block i: `setpos <i * 160 + 48> -18 24 0 90 0`.
# (vrmantle, ROUND28: Automatic Mantling and the way out of water; climb/vrmantle_test.sh) Behind the player's start:
#   a second row, its lips along y ROW2 (stand at `setpos <i * 160 + 48> <ROW2 - 18> 24 0 90 0`): 0 a waist-high block
#   (32), 1 a brush ladder (a wall with 8-deep rungs every 24 units), 2 a thin trim (a 4-deep ledge 48 up a wall);
#   a row of pools sunk into the floor, their north edges along y POOL_Y1 (the floor's top, z 0): POOLS' (the water's
#   surface under the edge, its depth). Swim in pool i at `setpos <i * 192 + 64> <POOL_Y1 - 20> <-surface - 10> 0 90 0`.
import os, shutil, subprocess, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
OUT = os.path.join(ROOT, "quakevr", "maps", "vrmantle.map")
TOOLS = r"C:\OHWorkspace\ericw-tools-2.0.0-alpha11-win64"

LIPS = [48, 64, 80, 96, 128, 160]  # (vr_flatmove.cpp mantleCases: the same order)
WIDTH, DEPTH, GAP = 96, 96, 64
ROW2 = -400  # the second row's lips
POOLS = [(8, 96), (16, 96), (24, 96), (32, 96), (16, 40)]  # (the surface under the edge, the water's depth)
POOL_Y0, POOL_Y1, POOL_W, POOL_GAP, POOL_FLOOR = -656, -528, 128, 64, -480  # (POOL_FLOOR: the solid mass's north side)
MASS_Z = -176  # the pools' mass's underside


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


B = []
X0, X1 = -64, len(LIPS) * (WIDTH + GAP) + 64
Y0, Y1, Z0, Z1 = -704, DEPTH + 64, -16, 320
B.append(box(X0 - 16, Y0 - 16, Z1, X1 + 16, Y1 + 16, Z1 + 16, "qvr_ceiling"))
B.append(box(X0 - 16, POOL_FLOOR, Z0, X1 + 16, Y1 + 16, 0, "qvr_floor"))
# the pools' mass: solid from MASS_Z to the floor's top but for the pools, each with water in it
B.append(box(X0 - 16, Y0 - 16, MASS_Z, X1 + 16, POOL_Y0, 0, "qvr_wall", "qvr_floor"))
B.append(box(X0 - 16, POOL_Y1, MASS_Z, X1 + 16, POOL_FLOOR, 0, "qvr_wall", "qvr_floor"))
x = X0 - 16
for i, (surface, depth) in enumerate(POOLS):
    px = i * (POOL_W + POOL_GAP)
    B.append(box(x, POOL_Y0, MASS_Z, px, POOL_Y1, 0, "qvr_wall", "qvr_floor"))
    B.append(box(px, POOL_Y0, MASS_Z, px + POOL_W, POOL_Y1, -surface - depth, "qvr_wall", "qvr_floor"))
    B.append(box(px, POOL_Y0, -surface - depth, px + POOL_W, POOL_Y1, -surface, "*04water1"))
    x = px + POOL_W
B.append(box(x, POOL_Y0, MASS_Z, X1 + 16, POOL_Y1, 0, "qvr_wall", "qvr_floor"))
# the second row: a waist-high block, a brush ladder, a thin trim
B.append(box(0, ROW2, 0, WIDTH, ROW2 + DEPTH, 32, "qvr_wall", "qvr_floor"))
lx = WIDTH + GAP
B.append(box(lx, ROW2 + 8, 0, lx + WIDTH, ROW2 + DEPTH, 160, "qvr_wall", "qvr_floor"))
for top in range(32, 160, 24):
    B.append(box(lx + 16, ROW2, top - 8, lx + WIDTH - 16, ROW2 + 8, top, "qvr_wall", "qvr_floor"))
tx = 2 * (WIDTH + GAP)
B.append(box(tx, ROW2 + 4, 0, tx + WIDTH, ROW2 + DEPTH, 160, "qvr_wall", "qvr_floor"))
B.append(box(tx, ROW2, 40, tx + WIDTH, ROW2 + 4, 48, "qvr_wall", "qvr_floor"))
B.append(box(X0 - 16, Y0 - 16, Z0, X0, Y1 + 16, Z1, "qvr_wall"))
B.append(box(X1, Y0 - 16, Z0, X1 + 16, Y1 + 16, Z1, "qvr_wall"))
B.append(box(X0, Y0 - 16, Z0, X1, Y0, Z1, "qvr_wall"))
B.append(box(X0, Y1, Z0, X1, Y1 + 16, Z1, "qvr_wall"))
for i, lip in enumerate(LIPS):
    x0 = i * (WIDTH + GAP)
    B.append(box(x0, 0, 0, x0 + WIDTH, DEPTH, lip, "qvr_wall", "qvr_floor"))

ents = ['{\n"classname" "info_player_start"\n"origin" "48 -100 24"\n"angle" "90"\n}']
for i in range(len(LIPS) + 1):
    ents.append(f'{{\n"classname" "light"\n"origin" "{i * (WIDTH + GAP) - GAP / 2} -60 240"\n"light" "300"\n}}')
    ents.append(f'{{\n"classname" "light"\n"origin" "{i * (WIDTH + GAP) - GAP / 2} -440 240"\n"light" "300"\n}}')
    ents.append(f'{{\n"classname" "light"\n"origin" "{i * (WIDTH + GAP) - GAP / 2} -592 200"\n"light" "300"\n}}')

with open(OUT, "w", newline="\n") as f:
    f.write('// Game: Quake VR\n// Format: Valve\n// entity 0\n{\n"classname" "worldspawn"\n"mapversion" "220"\n'
            '"wad" "quakevr/wads/quakevr_dev.wad;quakevr/wads/id_textures.wad"\n"_tb_mod" "hipnotic;rogue;quakevr"\n'
            '"message" "Quake VR flatscreen mantle test"\n"worldtype" "2"\n"light" "120"\n')
    f.write("\n".join(B) + "\n}\n")
    for i, e in enumerate(ents):
        f.write(f"// entity {i + 1}\n{e}\n")
for i, lip in enumerate(LIPS):
    print(f"lip {lip}: setpos {i * (WIDTH + GAP) + WIDTH // 2} -18 24 0 90 0")
for i, (surface, depth) in enumerate(POOLS):
    print(f"pool {i} (edge {surface} over the water, {depth} deep): setpos {i * (POOL_W + POOL_GAP) + POOL_W // 2} {POOL_Y1 - 20} {-surface - 10} 0 90 0")

if "--compile" in sys.argv:
    work = os.path.join(ROOT, "scratch", "vrmantle_build")
    os.makedirs(work, exist_ok=True)
    src, bsp = os.path.join(work, "vrmantle.map"), os.path.join(work, "vrmantle.bsp")
    shutil.copyfile(OUT, src)
    for cmd in ([os.path.join(TOOLS, "qbsp.exe"), "-nolog", "-nopercent", "-wadpath", ROOT, src, bsp],
                [os.path.join(TOOLS, "vis.exe"), "-nolog", "-nopercent", bsp],
                [os.path.join(TOOLS, "light.exe"), "-nolog", "-nopercent", "-lit", bsp]):
        r = subprocess.run(cmd, capture_output=True, text=True)
        lines = (r.stdout + r.stderr).splitlines()
        bad = [l for l in lines if "WARNING" in l.upper() or "ERROR" in l.upper()]
        print(f"{os.path.basename(cmd[0])}: exit {r.returncode}" + "".join("\n  " + w for w in bad[:8]))
        if r.returncode:
            sys.exit(1)
    for ext in (".bsp", ".lit"):
        shutil.copyfile(os.path.join(work, "vrmantle" + ext), os.path.join(os.path.dirname(OUT), "vrmantle" + ext))
