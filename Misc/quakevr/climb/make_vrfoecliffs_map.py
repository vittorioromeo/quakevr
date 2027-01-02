# make_vrfoecliffs_map.py [--compile] [--test]: writes quakevr/maps/vrfoecliffs.map, the walls fiends climb (docs/vr-port/
# FOE_TACTICS.md, "Fiends climb walls"), and with --compile builds it (make_vrslopes_map.py's tools). --test: its places put
# into vr_foeai_climb_test.cpp's table.
# A row of bays along x, each a cliff across its back 192 high, you on top of it (facing -y, over the edge) and the floor
# before it: a rough cliff of many faces, 60 and 75 degrees, an overhang of 25 degrees over an upright foot, a stepped one,
# a rounded top, a broken edge, a slab with nothing under it (a balcony). Low walls between the bays, one plateau above: you walk along the top and look down into them.
import math, os, random, re, shutil, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
ARGS = sys.argv[1:]
OUT = os.path.join(ROOT, "quakevr", "maps", "vrfoecliffs.map")
TOOLS = r"C:\OHWorkspace\ericw-tools-2.0.0-alpha11-win64"

WIDE, GAP, TOP, BACK, FRONT, SKY = 256, 32, 192, 224, -320, 448
ROCK, FLOOR, WALL = "qvr_wall", "qvr_floor", "qvr_wall"


def cross(a, b): return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
def sub(a, b): return [a[i] - b[i] for i in range(3)]
def dot(a, b): return sum(a[i] * b[i] for i in range(3))


def plane(a, b, c, inside, tex):
    """The face through three points, its outside away from `inside`."""
    n = cross(sub(c, a), sub(b, a))
    if dot(n, sub(inside, a)) > 0:
        b, c = c, b
        n = cross(sub(c, a), sub(b, a))
    l = math.sqrt(dot(n, n))
    n = [x / l for x in n]
    u = [1, 0, 0] if abs(n[2]) > 0.9 or abs(n[1]) > 0.5 else [0, 1, 0]
    v = [0, -1, 0] if abs(n[2]) > 0.9 else [0, 0, -1]
    f = lambda p: " ".join(f"{x:.6g}" for x in p)
    return f"( {f(a)} ) ( {f(b)} ) ( {f(c)} ) {tex} [ {f(u)} 0 ] [ {f(v)} 0 ] 0 1 1"


def brush(faces):
    return "{\n" + "\n".join(faces) + "\n}"


def prism(poly, x0, x1, tex=ROCK, top=FLOOR):
    """A (y, z) polygon (convex) drawn out along x; faces that look up take `top`."""
    my, mz = sum(p[0] for p in poly) / len(poly), sum(p[1] for p in poly) / len(poly)
    mid = [(x0 + x1) / 2, my, mz]
    fs = [plane([x0, 0, 0], [x0, 1, 0], [x0, 0, 1], mid, tex), plane([x1, 0, 0], [x1, 1, 0], [x1, 0, 1], mid, tex)]
    for i, (y, z) in enumerate(poly):
        y2, z2 = poly[(i + 1) % len(poly)]
        fs.append(plane([x0, y, z], [x1, y, z], [x0, y2, z2], mid, top if z == z2 and z > mz else tex))
    return brush(fs)


def box(x0, y0, z0, x1, y1, z1, tex=WALL, top=None):
    return prism([(y0, z0), (y1, z0), (y1, z1), (y0, z1)], x0, x1, tex, top or tex)


def tri_column(a, b, c, back, tex):
    """A wedge from a front triangle to the plane y = back."""
    pa, pb, pc = [[p[0], back, p[2]] for p in (a, b, c)]
    mid = [sum(p[i] for p in (a, b, c, pa, pb, pc)) / 6 for i in range(3)]
    return brush([plane(a, b, c, mid, tex), plane(pa, pb, pc, mid, tex), plane(a, b, pa, mid, tex), plane(b, c, pb, mid, tex), plane(c, a, pc, mid, tex)])


def rough(x0, x1):
    """Rock of many faces: a grid of points pushed in and out by up to 14 units, leaning back a little."""
    rnd = random.Random(7)
    B = []
    nx, nz = 8, 6
    P = [[[x0 + (x1 - x0) * i / nx, -10 + 24 * j / nz + (rnd.randint(-14, 14) if 0 < j < nz else rnd.randint(-5, 5)), TOP * j / nz] for i in range(nx + 1)]
         for j in range(nz + 1)]
    for j in range(nz):
        for i in range(nx):
            a, b, c, d = P[j][i], P[j][i + 1], P[j + 1][i + 1], P[j + 1][i]
            for t in ((a, b, c), (a, c, d)) if (i + j) % 2 else ((a, b, d), (b, c, d)):
                B.append(tri_column(*t, 64, ROCK))
    B.append(box(x0, 64, 0, x1, BACK, TOP, ROCK, FLOOR))
    return B


def leaning(x0, x1, deg):
    run = TOP / math.tan(math.radians(deg))
    return [prism([(-run, 0), (BACK, 0), (BACK, TOP), (0, TOP)], x0, x1)]


def overhang(x0, x1):
    out = (TOP - 64) * math.tan(math.radians(25))
    return [prism([(out, 0), (BACK, 0), (BACK, 64), (out, 64)], x0, x1), prism([(out, 64), (BACK, 64), (BACK, TOP), (0, TOP)], x0, x1)]


def stepped(x0, x1):
    return [prism([(0, 0), (BACK, 0), (BACK, 80), (0, 80)], x0, x1), prism([(16, 80), (BACK, 80), (BACK, 136), (16, 136)], x0, x1),
            prism([(36, 136), (BACK, 136), (BACK, TOP), (36, TOP)], x0, x1)]


def rounded(x0, x1):
    r = 56
    arc = [(r - r * math.cos(math.radians(a)), TOP - r + r * math.sin(math.radians(a))) for a in (0, 18, 36, 54, 72, 90)]
    return [prism([(0, 0), (BACK, 0), (BACK, TOP)] + arc[::-1], x0, x1)]


def broken(x0, x1):
    rnd = random.Random(3)
    B = [prism([(0, 0), (BACK, 0), (BACK, 136), (0, 136)], x0, x1), prism([(48, 136), (BACK, 136), (BACK, TOP), (48, TOP)], x0, x1)]
    x = x0
    while x < x1:
        w = min(rnd.choice((20, 28, 36)), x1 - x)
        y, d = rnd.choice((0, 6, 14, 24)), rnd.choice((0, 0, 8, 18))
        B.append(prism([(y, 136), (48, 136), (48, TOP), (y + 8, TOP - d)], x, x + w))
        x += w
    return B


def slab(x0, x1):
    return [prism([(0, TOP - 32), (BACK, TOP - 32), (BACK, TOP), (0, TOP)], x0, x1), prism([(120, 0), (BACK, 0), (BACK, TOP - 32), (120, TOP - 32)], x0, x1)]


def railing(x0, x1):
    return [prism([(0, 0), (BACK, 0), (BACK, TOP), (0, TOP)], x0, x1), prism([(2, TOP), (8, TOP), (8, TOP + 30), (2, TOP + 30)], x0, x1)]


def lava(x0, x1):
    return [prism([(0, 0), (BACK, 0), (BACK, TOP), (0, TOP)], x0, x1), box(x0, FRONT, 0, x1, 0, 40, "*lava1")]


def stair(x0, x1):
    return [prism([(0, 0), (BACK, 0), (BACK, 96), (0, 96)], x0, x1)] + [box(x0, -18 * (i + 1), 0, x0 + 80, -18 * i, 96 - 12 * (i + 1), ROCK, FLOOR) for i in range(7)]


BAYS = [("a rough cliff", rough, 70), ("60 degrees", lambda a, b: leaning(a, b, 60), 80), ("75 degrees", lambda a, b: leaning(a, b, 75), 80), ("an overhang", overhang, 70),
        ("steps", stepped, 100), ("a rounded top", rounded, 110), ("a broken edge", broken, 100), ("a balcony", slab, 60),
        # only leapt down from (vr_foeai_climb_down_test.cpp)
        ("a railing", railing, 80), ("a lava pit", lava, 80), ("a stair", stair, 80)]
CLIMBED = 8

B, E, PLACES = [], [], []
X1 = len(BAYS) * (WIDE + GAP) - GAP
B.append(box(-GAP, FRONT - 32, -32, X1 + GAP, BACK + 32, 0, FLOOR))
B.append(box(-GAP, FRONT - 32, SKY, X1 + GAP, BACK + 32, SKY + 32, "qvr_ceiling"))
B.append(box(-GAP, FRONT - 32, 0, X1 + GAP, FRONT, SKY))
B.append(box(-GAP, BACK, 0, X1 + GAP, BACK + 32, SKY))
for i, (what, make, y) in enumerate(BAYS):
    x0 = i * (WIDE + GAP)
    B.append(box(x0 - GAP, FRONT, 0, x0, 0, 96 if i else SKY))
    B.append(box(x0 - GAP, 0, 0, x0, BACK, TOP if i else SKY, ROCK, FLOOR))
    B += make(x0, x0 + WIDE)
    mx = x0 + WIDE // 2
    PLACES.append((what, (mx, y, TOP + 25), (mx - 40, FRONT + 70, 26)))
    for ly, lz in ((-200, 330), (-60, 120), (120, 380)):
        E.append(f'{{\n"classname" "light"\n"origin" "{mx} {ly} {lz}"\n"light" "310"\n}}')
B.append(box(X1, FRONT, 0, X1 + GAP, BACK, SKY))
E.insert(0, f'{{\n"classname" "info_player_start"\n"origin" "{PLACES[0][1][0]} {PLACES[0][1][1]} {PLACES[0][1][2]}"\n"angle" "270"\n}}')

with open(OUT, "w", newline="\n") as f:
    f.write('// Game: Quake VR\n// Format: Valve\n// entity 0\n{\n"classname" "worldspawn"\n"mapversion" "220"\n"wad" "quakevr/wads/quakevr_dev.wad"\n'
            '"_tb_mod" "hipnotic;rogue;quakevr"\n"message" "Quake VR fiends\' cliffs"\n"worldtype" "2"\n"light" "120"\n')
    f.write("\n".join(B) + "\n}\n")
    for i, e in enumerate(E):
        f.write(f"// entity {i + 1}\n{e}\n")
rows = []
for what, you, fiend in PLACES[:CLIMBED]:
    print(f"{what}: setpos {you[0]} {you[1]} {you[2]} 0 270 0, a fiend at {fiend[0]} {fiend[1]} {fiend[2]}")
    rows.append('    {"%s", {%d.0f, %d.0f, %d.0f}, {%d.0f, %d.0f, %d.0f}},' % ((what,) + you + fiend))

if "--test" in ARGS:
    p = os.path.join(ROOT, "Quake", "game", "vr_foeai_climb_test.cpp")
    s = open(p, encoding="utf-8", newline="").read()
    s = re.sub(r"(constexpr Cliff kCliffs\[\] = \{\n).*?(\};)", lambda m: m.group(1) + "\n".join(rows) + "\n" + m.group(2), s, count=1, flags=re.S)
    open(p, "w", encoding="utf-8", newline="").write(s)

if "--compile" in ARGS:
    work = os.path.join(ROOT, "scratch", "vrfoecliffs_build")
    os.makedirs(work, exist_ok=True)
    src, bsp = os.path.join(work, "vrfoecliffs.map"), os.path.join(work, "vrfoecliffs.bsp")
    shutil.copyfile(OUT, src)
    for cmd in ([os.path.join(TOOLS, "qbsp.exe"), "-nolog", "-nopercent", "-wadpath", ROOT, src, bsp],
                [os.path.join(TOOLS, "vis.exe"), "-nolog", "-nopercent", bsp],
                [os.path.join(TOOLS, "light.exe"), "-nolog", "-nopercent", "-lit", bsp]):
        r = subprocess.run(cmd, capture_output=True, text=True)
        lines = (r.stdout + r.stderr).splitlines()
        bad = [l for l in lines if "WARNING" in l.upper() or "ERROR" in l.upper() or "LEAK" in l.upper()]
        print(f"{os.path.basename(cmd[0])}: exit {r.returncode}" + "".join("\n  " + w for w in bad[:8]))
        if r.returncode:
            sys.exit(1)
    for ext in (".bsp", ".lit"):
        shutil.copyfile(os.path.join(work, "vrfoecliffs" + ext), os.path.join(os.path.dirname(OUT), "vrfoecliffs" + ext))
