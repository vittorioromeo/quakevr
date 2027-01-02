# make_vrfoewalls_map.py [--compile]: writes quakevr/maps/vrfoewalls.map, the walls a shambler breaks or leaves alone
# (docs/vr-port/FOE_TACTICS.md; test 324, scenes foe_breach_*), and with --compile builds it (as make_vrslopes_map.py).
# A hall, and off it closed cells behind walls of 16, 48, 96, 160 and 224 units, one with a core nothing breaks and one
# more of 16; on its other side a room with its doorway round the corner, and one with a long winding way to its own.
import os, shutil, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
OUT = os.path.join(ROOT, "quakevr", "maps", "vrfoewalls.map")
TOOLS = r"C:\OHWorkspace\ericw-tools-2.0.0-alpha11-win64"
HIGH, EDGE = 176, 32
WALLS = [16, 48, 96, 160, 224, 64, 16]  # a cell each, APART from one to the next (the walls between too thick)
APART = 400
CORE = 5

air = [(0, 0, 2800, 400)]  # the hall
air += [(i * APART, 400 + t, i * APART + 224, 624 + t) for i, t in enumerate(WALLS)]
air += [(0, -280, 384, -48), (288, -48, 384, 0)]  # the room with a short way
air += [(640, -280, 864, -48), (704, -296, 800, -280), (640, -416, 1536, -296), (1416, -432, 1536, -416),  # ... a long one
        (640, -552, 1536, -432), (640, -568, 760, -552), (640, -688, 2800, -568), (2680, -568, 2800, 0)]
core = (CORE * APART - 16, 424, CORE * APART + 240, 440)
air.append(core)

FACES = [((0, 1, 2), (-1, 0, 0)), ((3, 4, 5), (1, 0, 0)), ((0, 1, 2), (0, -1, 0)), ((3, 4, 5), (0, 1, 0)), ((0, 1, 2), (0, 0, -1)), ((3, 4, 5), (0, 0, 1))]


def box(b, tex):
    out = []
    for pick, n in FACES:
        p = [b[i] for i in pick]
        u = (0, 1, 0) if n[0] else (1, 0, 0)
        v = (0, 1, 0) if n[2] else (0, 0, 1)
        c = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
        if sum(c[i] * n[i] for i in range(3)) > 0:  # outward = (p2 - p0) x (p1 - p0)
            a, e = v, u
        else:
            a, e = u, v
        pts = [p, [p[i] + 64 * a[i] for i in range(3)], [p[i] + 64 * e[i] for i in range(3)]]
        down = [-x for x in v]
        out.append(" ".join("( %g %g %g )" % tuple(q) for q in pts) + " %s [ %g %g %g 0 ] [ %g %g %g 0 ] 0 1 1" % (tex, *u, *down))
    return "{\n" + "\n".join(out) + "\n}"


x0, y0 = min(a[0] for a in air) - EDGE, min(a[1] for a in air) - EDGE
x1, y1 = max(a[2] for a in air) + EDGE, max(a[3] for a in air) + EDGE
xs = sorted({x0, x1} | {a[i] for a in air for i in (0, 2)})
ys = sorted({y0, y1} | {a[i] for a in air for i in (1, 3)})
solid = {}  # the rows of solid, merged along x, then the same spans along y
for j in range(len(ys) - 1):
    start = None
    for i in range(len(xs)):
        filled = i < len(xs) - 1 and not any(a[0] <= xs[i] < a[2] and a[1] <= ys[j] < a[3] for a in air)
        if filled and start is None:
            start = xs[i]
        if not filled and start is not None:
            solid.setdefault((start, xs[i]), []).append([ys[j], ys[j + 1]])
            start = None
B = [box((x0, y0, -EDGE, x1, y1, 0), "qvr_floor"), box((x0, y0, HIGH, x1, y1, HIGH + EDGE), "qvr_ceiling")]
for (a, b), spans in solid.items():
    runs = []
    for s in spans:
        if runs and runs[-1][1] == s[0]:
            runs[-1][1] = s[1]
        else:
            runs.append(list(s))
    B += [box((a, s, 0, b, e, HIGH), "qvr_wall") for s, e in runs]

ents = ['{\n"classname" "info_player_start"\n"origin" "900 200 24"\n"angle" "90"\n}',
        '{\n"classname" "func_wall"\n"targetname" "core"\n' + box((core[0], core[1], 0, core[2], core[3], HIGH), "qvr_wall") + '\n}']
# (a start in each cell: without one the compiler fills it for the player's size)
ents += ['{\n"classname" "info_player_deathmatch"\n"origin" "%g %g 24"\n"angle" "270"\n}' % (a[0] + 112, a[3] - 60) for a in air[1:1 + len(WALLS)]]
for a in air[:-1]:
    w, d = a[2] - a[0], a[3] - a[1]
    if min(w, d) < 100:
        continue
    nx, ny = max(1, round(w / 300)), max(1, round(d / 300))
    for i in range(nx):
        for j in range(ny):
            ents.append('{\n"classname" "light"\n"origin" "%g %g 150"\n"light" "300"\n}' % (a[0] + w * (i + .5) / nx, a[1] + d * (j + .5) / ny))
with open(OUT, "w", newline="\n") as f:
    f.write('// Game: Quake VR\n// Format: Valve\n// entity 0\n{\n"classname" "worldspawn"\n"mapversion" "220"\n'
            '"wad" "quakevr/wads/quakevr_dev.wad"\n"_tb_mod" "hipnotic;rogue;quakevr"\n'
            '"message" "Walls for a shambler"\n"worldtype" "2"\n"light" "70"\n')
    f.write("\n".join(B) + "\n}\n")
    for i, e in enumerate(ents):
        f.write(f"// entity {i + 1}\n{e}\n")
print(len(B), "brushes")

if "--compile" in sys.argv:
    work = os.path.join(ROOT, "scratch", "vrfoewalls_build")
    os.makedirs(work, exist_ok=True)
    src, bsp = os.path.join(work, "vrfoewalls.map"), os.path.join(work, "vrfoewalls.bsp")
    shutil.copyfile(OUT, src)
    for cmd in ([os.path.join(TOOLS, "qbsp.exe"), "-nolog", "-nopercent", "-wadpath", ROOT, src, bsp],
                [os.path.join(TOOLS, "vis.exe"), "-nolog", "-nopercent", bsp],
                [os.path.join(TOOLS, "light.exe"), "-nolog", "-nopercent", "-lit", bsp]):
        r = subprocess.run(cmd, capture_output=True, text=True)
        bad = [l for l in (r.stdout + r.stderr).splitlines() if "WARNING" in l.upper() or "ERROR" in l.upper() or "LEAK" in l.upper()]
        print(f"{os.path.basename(cmd[0])}: exit {r.returncode}" + "".join("\n  " + w for w in bad[:8]))
        if r.returncode:
            sys.exit(1)
    for ext in (".bsp", ".lit"):
        shutil.copyfile(os.path.join(work, "vrfoewalls" + ext), os.path.join(os.path.dirname(OUT), "vrfoewalls" + ext))
