# make_vrdestruct_map.py -- writes quakevr/maps/vrdestruct.map, the destruction yard (the sandbox of the destructible
# world, opened by the scenario quakevr/scenarios/highlight_destruction.txt), and with --compile builds it (qbsp, vis,
# light) and copies the .bsp/.lit/.lux beside it.
#
#   python Misc/quakevr/make_vrdestruct_textures.py                       (its textures: drawn by us, no id asset)
#   python Misc/quakevr/make_vrdestruct_map.py [--compile] [--fast] [--check RAYS] [--tools DIR] [--work DIR]
#
# An old yard in a rocky hollow, by day (the ground at z 0; 32.8 units a metre). It is drawn here with the start in the
# south (x east, y north) and turned by half at the end (turn()). Each place is made of one material and asks to be
# broken in its own way:
#   the shelter (south, the start)  timber and shingles; drills, launchers and rockets that come back, the START OVER
#                                   buttons, the welcome board
#   the store (west)                brick; an unlocked double door; a room behind thin boards, light through their gaps
#   the chapel (east)               stone; slim columns that come down when cut, torches, a flame on a pedestal, and a
#                                   cellar under its thin floor (stairs lead out of it)
#   the stream (across the middle)  earth banks, a board bridge and a stone one; a hole blasted under the water floods
#   the bunker (north-west)         concrete; a locked door: its wall only strips. The key, or another wall, gets in
#   the container (north)           corrugated steel with two explosive boxes inside
#   the outcrop (north-east)        rock; a cave behind a thin cracked face, light in the cracks: the key is inside
#   the ground                      grass over earth
#
# What the engine does that shaped it: only small things come loose (vr_geomod_island_max: a block of 32, within the
# crater's reach), so the columns and the bridge's boards are slim enough to fall; a big roof stays up whatever is cut
# under it. A button, a key door are protected (vr_geomod_protect): the buttons stand apart from what is to be broken.
import argparse
import math
import os
import random
import shutil
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(HERE, "maps"))
import mapgeom  # noqa: E402
from mapgeom import MapWriter, Tex, beam, box, cylinder, hull  # noqa: E402

DEFAULT_TOOLS = "C:/OHWorkspace/ericw-tools-2.0.0-alpha11-win64"
NAME = "vrdestruct"
# (yardmaps) id's textures from the player's own paks (make_id_wad.py; git-ignored), ours for what id has none of
WADS = ["quakevr/wads/id_textures.wad", "quakevr/wads/qvr_destruct.wad", "quakevr/wads/quakevr_dev.wad"]
RND = random.Random(1218)  # the rocks' seed: qbsp drops a sliver of some others' cliffs (--check finds those holes)
N = "\\n"

# (yardmaps, his note vrdestruct_2026-12-12_23-47-09: "replace most of these textures with the Quake ones that match
# ... only keep the custom textures for specific ones that don't have a Quake equivalent") Quake's own, all of them in
# the shareware's pak0 (every install has them: the game fills them in by name, vr_maptex.cpp; the .bsp carries none of
# their pixels, bsp_strip_textures.py). Ours stay for the concrete (id has none), the wooden double door (id's wooden
# doors are arched pictures of a whole doorway, 128 x 192: they don't fit a leaf) and the sky's name. Each one's
# material is read off its name, or its mark in quakevr/data/geomod_textures.txt (wiz1_4, afloor3_1, edoor01_1).
BRICK, STONE, TILE, TRIM = "city2_1", "wiz1_4", "afloor3_1", "church1_2"
CONC, CONCFL = "qd_concrete", "qd_concretefl"
PANEL, MTRIM, CORR, MFLOOR = "mmetal1_2", "metal5_1", "wizmet1_3", "metal2_6"
PLANK, TIMBER, SHINGLE = "wood1_1", "wizwood1_5", "woodflr1_4"
ROCK, GRASS, DIRT, LAMP, WATER, SKY = "rock1_2", "ground1_6", "ground1_2", "light1_5", "*water0", "sky_qd"
WOODDOOR, METALDOOR = "qd_wooddoor", "edoor01_1"
LIGHTPANEL, LIGHTSTRIP = "qd_lightpanel", "qd_lightstrip"  # (skylight) the lights room's glowing textures: ours

W, S_, N_ = 896, -768, 832      # the yard: x -W..W, y S_..N_
DEEP = -208                     # the ground's underside
SKY_TOP = 640
STREAM = (96, 256)              # its y
BED, SURFACE = -176, -132
ITEM_RESTS = 8192               # an item's spawnflag: it lies on its table, not floating over it
PLACED_BY_HANDLE = 3            # func_weapon_grabbable's: as its angles turn it, taken by its handle

mw = MapWriter()


def wood(name, a, b, uoff=0):
    """A timber or boards, the grain along a..b."""
    return Tex(name, mode="grain", axis=mapgeom.sub(b, a), uoff=uoff, end=Tex(TIMBER, 0.5))


def top(tex, upper):
    """`upper` on the faces looking up, `tex` on the others."""
    t, u = mapgeom.as_texfn(tex), mapgeom.as_texfn(upper)
    return lambda n, c: u(n, c) if n[2] > 0.7 else t(n, c)


def fitted(name, size, lo, hi, flip=False):
    """One copy of a texture fitted to a box's upright faces (a door's leaf); its edges plain."""
    tw, th = size

    def spec(n, c):
        sv = (hi[2] - lo[2]) / th
        for axis, along in ((1, 0), (0, 1)):
            if abs(n[axis]) > 0.9 and hi[along] - lo[along] > hi[axis] - lo[axis]:
                su = (hi[along] - lo[along]) / tw
                u = [0.0, 0.0, 0.0]
                u[along] = -1.0 if flip else 1.0
                return (name, tuple(u), (0.0, 0.0, -1.0), (hi[along] if flip else -lo[along]) / su, hi[2] / sv, su, sv)
        return Tex(TIMBER if "wood" in name else MTRIM).spec(n, c)
    return spec


def ent(cls, x, y, z, **keys):
    k = {"classname": cls, "origin": "%g %g %g" % (x, y, z)}
    k.update({a: str(b) for a, b in keys.items()})
    mw.add(k)


def light(x, y, z, value, color, wait=1.0, **keys):
    ent("light", x, y, z, light=value, _color=color, wait=wait, **keys)


WARM, LAMPLIGHT, FIRE = "1 0.82 0.56", "1 0.88 0.68", "1 0.58 0.26"


def board(lines, x, y, z, angle, scale="0.3"):
    ent("func_worldtext_banner", x, y, z, worldtext=N.join(lines), worldtext_halign=1, worldtext_scale=scale, angle=angle)


def restock(contents, x, y, z, count=1, wait=6, distance=48, flags=None):
    k = {"contents": contents, "count": count, "wait": wait, "distance": distance}
    if flags is not None:
        k["contentsflags"] = flags
    ent("func_vr_restock", x, y, z, **k)


def rockets(x, y, z):
    """A small box of rockets that comes back (its classes' corner is its origin, the restock's its middle)."""
    ent("item_rockets", x - 16, y - 16, z)
    restock("item_rockets", x, y, z)


def torch(x, y, z, nx, ny, out, *, sconce=False):
    """A wall torch on its bracket; (x, y) on the wall's face, (nx, ny) out of the wall."""
    if sconce:
        # Outdoor entrances: show a plate sunk into the masonry and a braced arm
        # wrapping the torch's handle (seven units out, fourteen below the flame).
        def point(d, dz):
            return x + nx * d, y + ny * d, z + dz

        out.append(beam(point(-1, -8), point(3, -8), 14, 22, MTRIM))
        out.append(beam(point(2, -8), point(11, -8), 8, 4, MTRIM))
        out.append(beam(point(1, -16), point(9, -8), 4, 3, MTRIM))
    else:
        out.append(beam((x - nx, y - ny, z - 4), (x + nx * 6, y + ny * 6, z - 4), 3, 3, MTRIM))
    ent("light_torch_small_walltorch", x + nx * 7, y + ny * 7, z, angle=round(math.degrees(math.atan2(ny, nx))),
        light=80, _color=FIRE, wait="1.1")


def lamp(x, y, z, out, value=200, half=12):
    """A caged lamp under a ceiling at z, its light just below it (blasted: the light goes out)."""
    k = half / 32  # the 64 texels of its glass (light1_5) over its width

    def glass(n, c):
        return (LAMP, (1.0, 0.0, 0.0), (0.0, -1.0, 0.0), -(x - half) / k, (y + half) / k, k, k)
    out.append(box(x - half, y - half, z - 6, x + half, y + half, z, MTRIM, lambda n, c: glass if n[2] < -0.9 else None))
    light(x, y, z - 14, value, LAMPLIGHT)


# ---- the ground: boxes round its holes
def minus(area, holes):
    """The rectangle `area` (x0, y0, x1, y1) less `holes`, as few rectangles as the holes' edges allow."""
    rects = [area]
    for hx0, hy0, hx1, hy1 in holes:
        nxt = []
        for x0, y0, x1, y1 in rects:
            if hx0 >= x1 or hx1 <= x0 or hy0 >= y1 or hy1 <= y0:
                nxt.append((x0, y0, x1, y1))
                continue
            if y0 < hy0:
                nxt.append((x0, y0, x1, hy0))
            if hy1 < y1:
                nxt.append((x0, hy1, x1, y1))
            yy0, yy1 = max(y0, hy0), min(y1, hy1)
            if x0 < hx0:
                nxt.append((x0, yy0, hx0, yy1))
            if hx1 < x1:
                nxt.append((hx1, yy0, x1, yy1))
        rects = nxt
    return rects


CHAPEL = (384, -480, 768, -96)
CELLAR = (432, -424, 720, -120)          # its hole in the ground, the stairs' shaft with it
STAIRS_S = (-320, 56, -96, 96)           # the bank's steps, south and north
STAIRS_N = (96, 256, 320, 296)


def ground():
    out = mw.world
    for a in minus((-W, S_, W, STREAM[0]), [CELLAR, STAIRS_S]) + minus((-W, STREAM[1], W, N_), [STAIRS_N]):
        out.append(box(a[0], a[1], DEEP, a[2], a[3], 0, top(DIRT, GRASS)))
    out.append(box(-W, STREAM[0], DEEP, W, STREAM[1], BED, DIRT))
    out.append(box(-W, STREAM[0], BED, W, STREAM[1], SURFACE, WATER))
    # steps out of the stream, cut into each bank
    for (x0, y0, x1, y1), up in ((STAIRS_S, 1), (STAIRS_N, -1)):
        n = 11
        w = (x1 - x0) / n
        for k in range(n):
            a = x0 + w * k if up > 0 else x1 - w * (k + 1)
            out.append(box(a, y0, DEEP, a + w, y1, BED + 16 * (k + 1), top(DIRT, TILE)))


def path(points, width):
    """A worn path: flat slabs of earth 1.5 high along `points`, their edges uneven (neighbours share their ends)."""
    out = mw.detail("path_%d_%d" % points[0])
    sides = []
    for i, p in enumerate(points):
        a, b = points[max(0, i - 1)], points[min(len(points) - 1, i + 1)]
        l = math.hypot(b[0] - a[0], b[1] - a[1])
        nx, ny = -(b[1] - a[1]) / l, (b[0] - a[0]) / l
        wl, wr = width / 2 + RND.uniform(-7, 9), width / 2 + RND.uniform(-7, 9)
        sides.append(((round(p[0] + nx * wl), round(p[1] + ny * wl)), (round(p[0] - nx * wr), round(p[1] - ny * wr))))
    for (l0, r0), (l1, r1) in zip(sides, sides[1:]):
        out.append(hull([(x, y, z) for x, y in (l0, r0, l1, r1) for z in (0, 1.5)], Tex(DIRT)))


# ---- the cliffs: a wall of solid rock and, on its face, triangles of relief reaching into the yard
def cliffs():
    out = mw.detail("cliffs")
    sides = [((-W, S_), (W, S_), (0, 1)), ((W, S_), (W, N_), (-1, 0)), ((W, N_), (-W, N_), (0, -1)),
             ((-W, N_), (-W, S_), (1, 0))]
    for k, ((ax, ay), (bx, by), (nx, ny)) in enumerate(sides):  # (the sun's two sides, south and west, stay low)
        length = math.hypot(bx - ax, by - ay)
        cols = round(length / 176)
        tops = [RND.choice((208, 224, 240, 264) if k in (0, 3) else (288, 320, 352, 384, 416)) for _ in range(cols + 1)]
        grid = []
        for i in range(cols + 1):
            t = i / cols
            if 0 < i < cols:
                t += RND.uniform(-0.18, 0.18) / cols
            px, py = ax + (bx - ax) * t, ay + (by - ay) * t
            col = []
            for level, z in enumerate((DEEP, 24, 168, tops[i])):
                reach = (64, 52, 30, 10)[level] + RND.uniform(-14, 18) * (1 if level < 3 else 0.5)
                zz = z + (RND.uniform(-22, 22) if level in (1, 2) else 0)
                col.append(((round(px), round(py), round(zz)), (round(px + nx * reach), round(py + ny * reach), round(zz))))
            grid.append(col)
        for i in range(cols):
            lo_top = min(tops[i], tops[i + 1])
            xs = [grid[i][0][0][0], grid[i + 1][0][0][0]]
            ys = [grid[i][0][0][1], grid[i + 1][0][0][1]]
            mw.world.append(box(min(xs) if nx == 0 else min(xs[0], xs[0] - nx * 64),
                                min(ys) if ny == 0 else min(ys[0], ys[0] - ny * 64), DEEP,
                                max(xs) if nx == 0 else max(xs[0], xs[0] - nx * 64),
                                max(ys) if ny == 0 else max(ys[0], ys[0] - ny * 64), lo_top, Tex(ROCK, 1.5, "face")))
            for j in range(3):
                q = (grid[i][j], grid[i + 1][j], grid[i + 1][j + 1], grid[i][j + 1])
                for tri in (((0, 1, 2), (0, 2, 3)) if (i + j) % 2 else ((0, 1, 3), (1, 2, 3))):
                    pts = [p for k in tri for p in q[k]]
                    out.append(hull(pts, Tex(ROCK, 1.5, "face")))
    for x, y in ((-W - 64, S_ - 64), (W, S_ - 64), (W, N_), (-W - 64, N_)):
        mw.world.append(box(x, y, DEEP, x + 64, y + 64, 224, ROCK))
    # the shell: bedrock under it all, the sky round and over it
    X, Y0, Y1 = W + 64, S_ - 64, N_ + 64
    mw.world.append(box(-X, Y0, DEEP - 32, X, Y1, DEEP, ROCK))
    mw.world.append(box(-X, Y0, SKY_TOP, X, Y1, SKY_TOP + 16, SKY))
    for a in ((-X - 16, Y0, -X, Y1), (X, Y0, X + 16, Y1), (-X - 16, Y0 - 16, X + 16, Y0), (-X - 16, Y1, X + 16, Y1 + 16)):
        mw.world.append(box(a[0], a[1], DEEP - 32, a[2], a[3], SKY_TOP + 16, SKY))


def boulder(x, y, r, h, out, tex=None, z=-14):
    """A lump of rock: two uneven rings and a small top."""
    pts = []
    for rr, zz, k in ((r * 0.95, z, 7), (r, z + h * 0.45, 7), (r * 0.5, z + h, 5)):
        for i in range(k):
            a = 2 * math.pi * (i + RND.uniform(-0.2, 0.2)) / k
            q = rr * RND.uniform(0.86, 1.1)
            pts.append((round(x + q * math.cos(a)), round(y + q * math.sin(a)), round(zz + RND.uniform(-3, 3))))
    out.append(hull(pts, tex or Tex(ROCK, 1.0, "face")))


def dead_tree(x, y, h, out):
    top_ = (x + RND.uniform(-14, 14), y + RND.uniform(-14, 14), h)
    out.append(cylinder((x, y, -8), top_, 7, 6, wood(TIMBER, (x, y, 0), top_)))
    for k in range(4):
        t = 0.45 + 0.14 * k
        a = RND.uniform(0, 6.28) + k * 1.9
        p = tuple(p0 + (q - p0) * t for p0, q in zip((x, y, -8), top_))
        l = h * (0.45 - 0.07 * k)
        q = (p[0] + math.cos(a) * l, p[1] + math.sin(a) * l, p[2] + l * RND.uniform(0.45, 0.85))
        out.append(beam(p, q, 4.5, 4.5, wood(TIMBER, p, q)))


# ---- the places
def table(x0, y0, x1, y1, h, out):
    out.append(box(x0, y0, h - 4, x1, y1, h, wood(PLANK, (x0, y0, 0), (x0, y1, 0))))
    for x in (x0 + 2, x1 - 8):
        for y in (y0 + 6, y1 - 12):
            out.append(box(x, y, 0, x + 6, y + 6, h - 4, wood(TIMBER, (0, 0, 0), (0, 0, 1))))


def shelter():
    """The start: an open roof on posts, the tools on two benches, the stand with the buttons beside the way out."""
    out = mw.detail("shelter")
    x, y0, y1, eave = 176, -680, -496, 124
    for sx in (-1, 1):
        for y in (y0, (y0 + y1) / 2, y1):
            out.append(box(sx * x - 6, y - 6, -8, sx * x + 6, y + 6, eave, wood(TIMBER, (0, 0, 0), (0, 0, 1))))
        out.append(box(sx * x - 6, y0 - 16, eave, sx * x + 6, y1 + 16, eave + 10, wood(TIMBER, (0, 0, 0), (0, 1, 0))))
        # a slope of the roof: shingles 6 thick from the eaves up to the ridge
        a, b = (sx * (x + 28), eave + 2), (0, eave + 66)
        out.append(hull([(px, py, pz + dz) for px, pz in (a, b) for py in (y0 - 24, y1 + 24) for dz in (0, 7)],
                        Tex(SHINGLE, 1.0, "face")))
    for y in (y0, (y0 + y1) / 2, y1):
        out.append(box(-x, y - 5, eave, x, y + 5, eave + 10, wood(TIMBER, (0, 0, 0), (1, 0, 0))))
        out.append(box(-5, y - 5, eave + 10, 5, y + 5, eave + 62, wood(TIMBER, (0, 0, 0), (0, 0, 1))))
    floor = mw.detail("shelter_floor")
    floor.append(box(-x + 12, y0 - 8, 0, x - 12, y1 + 8, 2, wood(PLANK, (0, 0, 0), (1, 0, 0))))
    # the west bench: drills; the east one: launchers; rockets on both
    table(-164, -664, -128, -512, 32, out)
    table(128, -664, 164, -512, 32, out)
    for y in (-640, -592, -544):
        ent("weapon_drill", -146, y, 42, angles="0 90 0", spawnflags=PLACED_BY_HANDLE)
    ent("weapon_rocketlauncher", 146, -632, 40, angle=90, spawnflags=ITEM_RESTS)
    ent("weapon_grenadelauncher", 146, -576, 40, angle=90, spawnflags=ITEM_RESTS)
    rockets(146, -532, 34)
    rockets(-104, -668, 4)
    rockets(104, -668, 4)
    for sx in (-1, 1):  # a lamp over each bench, one light for the boards and the way out
        lamp(sx * 110, (y0 + y1) / 2, eave, out, 230, 10)
    light(0, -530, 100, 230, WARM)
    # Keep the stock behind spawn, away from stray blasts in the practice area.
    table(-60, -678, 60, -646, 32, out)
    for x in range(-50, 51, 20):
        ent("vr_debris_piece", x, -655, 33.25, model="progs/vr_dynamite.mdl", angles="0 90 90")
        ent("vr_debris_piece", x, -670, 37, model="progs/vr_dynbundle.mdl", angle=90)
    # the stand: two buttons that load the yard again (the scenario does, so its settings always come back after)
    stand = mw.detail("stand")
    sx, sy = 84, -428
    stand.append(box(sx, sy, 0, sx + 96, sy + 12, 64, wood(PLANK, (0, 0, 0), (0, 0, 1))))
    for px in (sx, sx + 90):
        stand.append(box(px, sy + 12, -8, px + 6, sy + 18, 70, wood(TIMBER, (0, 0, 0), (0, 0, 1))))

    def face(bx):
        return lambda n, c: ("qvr_button", (1.0, 0.0, 0.0), (0.0, 0.0, -1.0), -(bx - 16), 58, 1, 1)
    for label, scene, bx in (("START" + N + "OVER", "highlight_destruction", sx + 24),
                             ("EXTREME", "highlight_destruction_extreme", sx + 72)):
        mw.add({"classname": "func_button", "buttonEffect": "3", "targetname": "vr_scenario " + scene + "\\n",
                "worldtext": label, "worldtext_halign": "1", "worldtext_scale": "0.2", "angle": "90", "wait": "1",
                "speed": "50", "lip": "4", "sounds": "1"},
               [box(bx - 16, sy - 8, 26, bx + 16, sy, 58, MTRIM, lambda n, c, bx=bx: face(bx) if n[1] < -0.9 else None)])
    light(sx + 48, sy - 44, 84, 190, LAMPLIGHT)
    board(["EXTREME: start over with nothing", "protected, locked doors too."], sx + 48, sy + 2, 84, 270, "0.28")
    board(["THE DESTRUCTION YARD", "", "Walls, floors and ground all break.", "Take a tool from the benches.",
           "Rockets come back."], -132, sy, 74, 285, "0.45")


def store():
    """The brick store: an unlocked double door, and at its back a room closed off by thin boards, lit from inside."""
    out = mw.detail("store")
    x0, y0, x1, y1, h, t = -768, -448, -384, -96, 168, 16
    dy0, dy1, dh = -336, -208, 128
    b = Tex(BRICK)
    for y in (dy0 - 44, dy1 + 44):
        torch(x1, y, 48, 1, 0, out, sconce=True)
    out.append(box(x0, y0, -16, x1, y0 + t, h, b))
    out.append(box(x0, y1 - t, -16, x1, y1, h, b))
    for wy0, wy1 in ((y0 + t, -300), (-244, y1 - t)):  # the west wall, round a window
        out.append(box(x0, wy0, -16, x0 + t, wy1, h, b))
    out.append(box(x0, -300, -16, x0 + t, -244, 72, b))
    out.append(box(x0, -300, 120, x0 + t, -244, h, b))
    out.append(box(x1 - t, y0 + t, -16, x1, dy0, h, b))
    out.append(box(x1 - t, dy1, -16, x1, y1 - t, h, b))
    out.append(box(x1 - t, dy0, dh, x1, dy1, h, b))
    out.append(box(x1 - t - 2, dy0 - 10, dh, x1 + 4, dy1 + 10, dh + 12, wood(TIMBER, (0, 0, 0), (0, 1, 0))))  # its lintel
    out.append(box(x0 + t, y0 + t, 0, x1 - t, y1 - t, 2, Tex(TILE)))
    out.append(box(x1 - t, dy0, -8, x1, dy1, 2, Tex(TRIM)))
    # the roof: boards on beams, a low brick edge
    for k in range(5):
        y = y0 + 56 + 60 * k
        out.append(box(x0 + t, y - 5, h - 12, x1 - t, y + 5, h, wood(TIMBER, (0, 0, 0), (1, 0, 0))))
    out.append(box(x0, y0, h, x1, y1, h + 6, wood(PLANK, (0, 0, 0), (0, 1, 0))))
    for a in ((x0, y0, x1, y0 + 12), (x0, y1 - 12, x1, y1), (x0, y0 + 12, x0 + 12, y1 - 12), (x1 - 12, y0 + 12, x1, y1 - 12)):
        out.append(box(a[0], a[1], h + 6, a[2], a[3], h + 22, b))
    lamp(-464, -272, h - 12, out, 210)
    # a lamp on an arm over its door: this front looks away from the sun
    out.append(beam((x1 - 2, -272, 156), (x1 + 34, -272, 156), 4, 4, wood(TIMBER, (0, 0, 0), (1, 0, 0))))
    lamp(x1 + 26, -272, 154, out, 220, 8)
    # the boards across its back third, 2 apart
    bx = -648
    for k in range(20):
        a = y0 + t + 16 * k
        out.append(box(bx, a, 2, bx + 6, a + 14, h - 12, wood(PLANK, (0, 0, 0), (0, 0, 1), uoff=16 * k - a)))
    for z in (36, 112):
        out.append(box(bx + 6, y0 + t, z, bx + 10, y1 - t, z + 10, wood(TIMBER, (0, 0, 0), (0, 1, 0))))
    light(-704, -340, 72, 220, LAMPLIGHT)
    light(-704, -190, 72, 220, LAMPLIGHT)
    rockets(-704, -272, 4)
    for x, y, a in ((-712, -404, 10), (-704, -136, 70), (-420, -416, 25)):
        ent("vr_crate", x, y, 4, angle=a, skin=1)
    for k, (a, b_, yaw) in enumerate(((dy0, -272, 270), (-272, dy1, 90))):
        lo, hi = (x1 - 14, a, 2), (x1 - 2, b_, dh)
        mw.add({"classname": "func_door", "angle": str(yaw), "speed": "110", "wait": "3", "lip": "6", "sounds": "2"},
               [box(*lo, *hi, fitted(WOODDOOR, (64, 128), lo, hi, flip=k == 1))])
    board(["DOORS", "It opens by itself. Or blow it to bits,", "or cut away its frame: it falls out.", "A drill only grinds it."],
          x1 + 10, -138, 76, 0, "0.36")


def column(x, y, z, h, out):
    """A short slim round column: cut through, what is over the cut comes down (what comes loose is under a block of 32
    and within about 32 of the crater: a taller one's top would hang in the air)."""
    out.append(box(x - 14, y - 14, z, x + 14, y + 14, z + 8, Tex(TRIM)))
    out.append(cylinder((x, y, z + 8), (x, y, h - 6), 9, 8, Tex(TRIM, 1.0, "face")))
    out.append(box(x - 12, y - 12, h - 6, x + 12, y + 12, h, Tex(TRIM)))


def chapel():
    """The roofless chapel: torches, a flame on a pedestal, columns; its floor is thin over a cellar."""
    out = mw.detail("chapel")
    x0, y0, x1, y1, t = *CHAPEL, 16  # (one rocket goes through)
    s = Tex(STONE)
    ax0, ax1, ah = -344, -248, 128  # the west arch (y), the way in
    for y in (ax0 - 32, ax1 + 32):
        torch(x0, y, 48, -1, 0, out, sconce=True)
    # walls of uneven height, as a ruin's
    for a, b, z in ((x0, 496, 176), (496, 640, 216), (640, x1, 136)):
        out.append(box(a, y0, -16, b, y0 + t, z, s))
    for a, b, z in ((x0, 560, 208), (560, 656, 152), (656, x1, 104)):
        out.append(box(a, y1 - t, -16, b, y1, z, s))
    out.append(box(x0, y0 + t, -16, x0 + t, ax0, 192, s))
    out.append(box(x0, ax1, -16, x0 + t, y1 - t, 208, s))
    out.append(box(x0, ax0, ah, x0 + t, ax1, 192, s))
    for ya, sy in ((ax0, 1), (ax1, -1)):  # the arch's haunches
        out.append(hull([(x, ya + sy * d, z) for x in (x0, x0 + t) for d, z in ((0, ah), (0, ah - 36), (34, ah))], s))
    for a, b, z0, z1 in ((y0 + t, -340, -16, 152), (-340, -252, -16, 56), (-340, -252, 136, 168), (-252, y1 - t, -16, 152)):
        out.append(box(x1 - t, a, z0, x1, b, z1, s))
    # the floor: flagstones 12 thick over the cellar, resting on the ground round it
    cx0, cy0, cx1, cy1 = CELLAR
    wall_y, shaft_y = -184, -168
    out.append(box(cx0, cy0, -14, cx1, shaft_y, 2, top(STONE, TILE)))
    for a in minus((x0 + t, y0 + t, x1 - t, y1 - t), [CELLAR]):
        out.append(box(a[0], a[1], 0, a[2], a[3], 2, Tex(TILE)))
    # the cellar: lined with stone; its stairs under the north wall, down from the east
    bottom = -144
    w = mw.world
    w.append(box(cx0, cy0, DEEP, cx1, cy1, bottom, top(STONE, TILE)))
    for a in ((cx0, cy0, cx0 + 8, cy1), (cx1 - 8, cy0, cx1, shaft_y), (cx0 + 8, cy0, cx1 - 8, cy0 + 8), (cx0 + 8, cy1 - 8, cx1, cy1)):
        out.append(box(a[0], a[1], bottom, a[2], a[3], -14 if a[3] <= shaft_y else 0, s))
    out.append(box(cx0 + 64, wall_y, bottom, cx1 - 8, shaft_y, -14, s))
    for k in range(9):
        a = cx0 + 64 + 24 * k
        out.append(box(a, shaft_y, bottom, cx1 if k == 8 else a + 24, cy1 - 8, bottom + 16 * (k + 1), top(STONE, TILE)))
    out.append(box(cx0 + 8, shaft_y - 2, 0, cx0 + 14, cy1 - 8, 30, Tex(TRIM)))      # a kerb round the open shaft
    out.append(box(cx0 + 14, shaft_y - 8, 2, cx1 - 24, shaft_y - 2, 30, Tex(TRIM)))
    torch(cx1 - 8, -300, -80, -1, 0, out)
    torch(cx0 + 8, -360, -80, 1, 0, out)
    light(576, -304, -50, 170, WARM)
    rockets(664, -392, bottom + 2)
    ent("item_artifact_super_damage", 576, -300, bottom + 24)
    for x in (480, 640):
        for y in (-400, -232):
            column(x, y, 2, 84 if (x < 600) == (y < -300) else 72, out)
    # the pedestal and its flame at the east end; torches on the walls
    out.append(box(704, -312, 2, 736, -280, 10, Tex(TRIM)))
    out.append(box(709, -307, 10, 731, -285, 38, Tex(STONE, 0.5)))
    out.append(box(704, -312, 38, 736, -280, 44, Tex(TRIM)))
    ent("light_flame_large_yellow", 720, -296, 52, light=120, _color=FIRE, wait="0.9")
    for x in (500, 620):
        torch(x, y0 + t, 88, 0, 1, out)
    torch(520, y1 - t, 88, 0, -1, out)
    board(["Torches and flames go with", "what holds them up.", "", "The floor here sounds hollow..."], x0 - 8, -388, 72, 180, "0.36")


def bridges():
    out = mw.detail("bridge_wood")
    y0, y1 = STREAM
    for x in (-26, 18):
        out.append(box(x, y0 - 20, -12, x + 8, y1 + 20, -4, wood(TIMBER, (0, 0, 0), (0, 1, 0))))
        for y in (y0 + 52, y1 - 52):
            out.append(box(x, y - 4, BED, x + 8, y + 4, -12, wood(TIMBER, (0, 0, 0), (0, 0, 1))))
    for k in range(16):
        y = y0 - 16 + 12 * k
        out.append(box(-34, y, -4, 34, y + 11, 0, wood(PLANK, (0, 0, 0), (1, 0, 0), uoff=16 * (k % 8) - y)))
    for sx in (-1, 1):
        for y in (y0 - 10, (y0 + y1) / 2, y1 + 10):
            out.append(box(sx * 32 - 2, y - 2, 0, sx * 32 + 2, y + 2, 36, wood(TIMBER, (0, 0, 0), (0, 0, 1))))
        out.append(box(sx * 32 - 1.5, y0 - 14, 32, sx * 32 + 1.5, y1 + 14, 36, wood(TIMBER, (0, 0, 0), (0, 1, 0))))
    out = mw.detail("bridge_stone")
    s = Tex(STONE)
    x0, x1 = 504, 600
    out.append(box(x0, y0 - 8, -14, x1, y1 + 8, 2, top(STONE, TILE)))
    for y, sy in ((y0, 1), (y1, -1)):
        out.append(hull([(x, y + sy * d, z) for x in (x0, x1) for d, z in ((0, -14), (0, -72), (14, -72), (56, -14))], s))
    for x in (x0, x1 - 10):
        out.append(box(x, y0 - 8, 2, x + 10, y1 + 8, 26, Tex(TRIM)))


def bunker():
    """Concrete, a locked steel door: the door's own wall is reinforced, the other three are not."""
    out = mw.detail("bunker")
    x0, y0, x1, y1, t, h = -720, 432, -304, 720, 24, 160
    dx0, dx1, dh = -576, -448, 128
    c = Tex(CONC)
    out.append(box(x0, y0, -16, dx0, y0 + t, h, c))
    out.append(box(dx1, y0, -16, x1, y0 + t, h, c))
    out.append(box(dx0, y0, dh, dx1, y0 + t, h, c))
    out.append(box(x0, y1 - t, -16, x1, y1, h, c))
    out.append(box(x0, y0 + t, -16, x0 + t, y1 - t, h, c))
    out.append(box(x1 - t, y0 + t, -16, x1, y1 - t, h, c))
    out.append(box(x0 - 8, y0 - 8, h, x1 + 8, y1 + 8, h + 16, c))
    out.append(box(x0 + t, y0 + t, 0, x1 - t, y1 - t, 2, Tex(CONCFL)))
    out.append(box(dx0, y0, -8, dx1, y0 + t, 2, Tex(MFLOOR)))
    for x in (dx0 - 8, dx1):
        out.append(box(x, y0 - 4, 0, x + 8, y0, dh + 8, Tex(MTRIM)))
    out.append(box(dx0, y0 - 4, dh, dx1, y0, dh + 8, Tex(MTRIM)))
    for x in (-620, -404):
        lamp(x, 588, h, out, 270)
    # steel racks with rockets along the back
    for x in (-640, -384):
        out.append(box(x - 44, y1 - t - 30, 28, x + 44, y1 - t, 32, Tex(MFLOOR)))
        for lx in (x - 44, x + 40):
            out.append(box(lx, y1 - t - 30, 2, lx + 4, y1 - t, 28, Tex(MTRIM)))
        rockets(x, y1 - t - 16, 34)
    ent("weapon_rocketlauncher", -512, 640, 24)
    lo, hi = (dx0, y0 + 6, 2), (dx1, y0 + 18, dh)
    mw.add({"classname": "func_door", "angle": "180", "speed": "80", "wait": "-1", "lip": "8", "sounds": "2",
            "spawnflags": "16", "message": "You need the silver key"},
           [box(*lo, *hi, fitted(METALDOOR, (128, 128), lo, hi))])
    board(["LOCKED", "This wall is reinforced: it only strips.", "The key is in the rock across the yard.",
           "Or try another wall."], dx1 + 76, y0 - 10, 76, 270, "0.36")


COOL = "0.5 0.66 1"


def lightsroom():
    """(skylight) The lights room: closed and rather dark, lit by two glowing ceiling panels (warm) and two glowing
    wall strips (blue), each with a light of its own that reaches only its part of the room: break one and that part
    goes dark. A weak light no lamp owns is left to see by. Its door looks at the main path, the board beside it.

    A light belongs to the glowing surfaces it faces within 64 units (vr_lightfixtures.cpp) and goes out when half of
    all their points are gone: so each light is 12-14 units before its own lamp and more than 64 from every other."""
    out = mw.detail("lightsroom")
    x0, y0, x1, y1, t, h = 88, -256, 312, -112, 16, 112
    dy0, dy1, dh = -200, -136, 102
    c = Tex(CONC)
    out.append(box(x0, y0, -16, x1, y0 + t, h, c))
    out.append(box(x0, y1 - t, -16, x1, y1, h, c))
    out.append(box(x1 - t, y0 + t, -16, x1, y1 - t, h, c))
    out.append(box(x0, y0 + t, -16, x0 + t, dy0, h, c))
    out.append(box(x0, dy1, -16, x0 + t, y1 - t, h, c))
    out.append(box(x0, dy0, dh, x0 + t, dy1, h, c))
    out.append(box(x0 - 4, y0 - 4, h, x1 + 4, y1 + 4, h + 8, c))                 # the roof: one rocket opens it
    out.append(box(x0 + t, y0 + t, 0, x1 - t, y1 - t, 2, Tex(CONCFL)))
    out.append(box(x0, dy0, -8, x0 + t, dy1, 2, Tex(MFLOOR)))
    for y in (dy0 - 6, dy1):
        out.append(box(x0 - 3, y, 0, x0, y + 6, dh + 6, Tex(MTRIM)))
    out.append(box(x0 - 3, dy0, dh, x0, dy1, dh + 6, Tex(MTRIM)))
    # the ceiling panels: 32 square, 6 down from the ceiling, their light 14 under them
    for x in (148, 244):
        y, half, k = -184, 16, 1.0

        def glass(n, c, x=x, y=y, half=half, k=k):
            return (LIGHTPANEL, (1.0, 0.0, 0.0), (0.0, -1.0, 0.0), -(x - half) / k, (y + half) / k, k, k)
        out.append(box(x - half, y - half, h - 6, x + half, y + half, h, MTRIM, lambda n, c, g=glass: g if n[2] < -0.9 else None))
        light(x, y, h - 20, 230, LAMPLIGHT, wait=2.0, _dirt=-1)
    # the wall strips: 40 x 12, 4 out of the wall, their light 12 before them
    z0, z1, k = 30, 42, 0.75
    sx = 200  # on the north wall, between the panels

    def north(n, c):
        return (LIGHTSTRIP, (1.0, 0.0, 0.0), (0.0, 0.0, -1.0), -(sx - 20) / (40 / 64), z1 / k, 40 / 64, k)
    out.append(box(sx - 20, y1 - t - 4, z0, sx + 20, y1 - t, z1, MTRIM, lambda n, c: north if n[1] < -0.9 else None))
    light(sx, y1 - t - 16, (z0 + z1) / 2, 170, COOL, wait=2.5, _dirt=-1)
    sy = -184  # on the east wall

    def east(n, c):
        return (LIGHTSTRIP, (0.0, 1.0, 0.0), (0.0, 0.0, -1.0), -(sy - 20) / (40 / 64), z1 / k, 40 / 64, k)
    out.append(box(x1 - t - 4, sy - 20, z0, x1 - t, sy + 20, z1, MTRIM, lambda n, c: east if n[0] < -0.9 else None))
    light(x1 - t - 16, sy, (z0 + z1) / 2, 170, COOL, wait=2.5, _dirt=-1)
    # what is left to see by when they are all out (20-25 on the floor and the walls: he must still find his way): one
    # light no lamp owns, more than 64 units from every lamp, at the middle of the south wall, fading slowly. The room's
    # lights are compiled without dirt (the compiler's shading of corners): a lamp's light as compiled is then what the
    # relight takes away when it goes out (with dirt it took more than was there, and the edges went black).
    light(200, y0 + t + 10, 40, 26, "0.7 0.8 1", wait=0.06, _dirt=-1)
    # its door: one leaf, shut to the day (it casts the compiler's shadow) until he walks up
    lo, hi = (x0 + 2, dy0, 2), (x0 + 14, dy1, dh)
    mw.add({"classname": "func_door", "angle": "270", "speed": "110", "wait": "3", "lip": "6", "sounds": "2", "_shadow": "1"},
           [box(*lo, *hi, fitted(WOODDOOR, (64, 128), lo, hi))])
    board(["LIGHTS OUT", "", "Break the lamps", "in here, and watch", "the room go dark."], x0 - 8, -228, 76, 180, "0.32")


def container():
    out = mw.detail("container")
    x0, y0, x1, y1, h, t = -112, 584, 80, 680, 92, 8
    m = Tex(CORR)
    # (its sides end at the corner posts)
    out.append(box(x0 + 4, y0, 4, x1 - 4, y0 + t, h, m))
    out.append(box(x0 + 4, y1 - t, 4, x1 - 4, y1, h, m))
    out.append(box(x0, y0 + 4, 4, x0 + t, y1 - 4, h, m))
    out.append(box(x0, y0, h, x1, y1, h + 4, Tex(PANEL)))
    out.append(box(x0, y0, 0, x1, y1, 4, Tex(MFLOOR)))
    out.append(box(x1 - t, y0 + 4, 4, x1, y0 + 44, h, Tex(PANEL)))  # one of its doors shut, the other open
    out.append(box(x1 + 2, y1 - 5, 4, x1 + 42, y1, h, Tex(PANEL)))
    for x in (x0 - 2, x1 - 4):
        for y in (y0 - 2, y1 - 4):
            out.append(box(x, y, 0, x + 6, y + 6, h + 6, Tex(MTRIM)))
    light(-16, 632, 70, 230, WARM)
    for x, y in ((-76, 616), (-76, 650)):
        ent("misc_explobox", x - 16, y - 16, 6)
    # a steel wall of plates beside it, to drill
    for k in range(3):
        a = 136 + 64 * k
        out.append(box(a + 4, 640, -8, a + 60, 652, 112, Tex(PANEL)))
        out.append(box(a - 4, 636, -8, a + 4, 656, 118, Tex(MTRIM)))
    out.append(box(324, 636, -8, 332, 656, 118, Tex(MTRIM)))


def outcrop():
    """A shoulder of the cliff with a cave in it, closed by a thin cracked face: light in the cracks."""
    out = mw.detail("outcrop")
    r = Tex(ROCK, 1.25, "face")
    x0, y0, y1, h = 496, 416, 712, 120      # the cave: x 560..816, y 464..664, z 0..h
    ex0, ex1, eh = 632, 704, 92             # its mouth
    cx0, cx1, cy0, cy1 = 560, 816, 464, 664

    def mass(poly_low, poly_high, z1):
        out.append(hull([(x, y, -16) for x, y in poly_low] + [(x, y, z1) for x, y in poly_high], r))
    mass([(x0, y0 + 14), (ex0, y0), (ex0, cy0), (cx0, cy0), (cx0, cy1), (x0 - 12, cy1)],
         [(x0 + 22, y0 + 30), (ex0, y0 + 16), (ex0, cy0), (cx0, cy0), (cx0, cy1), (x0 + 16, cy1)], h)
    mass([(ex1, y0), (cx1 + 30, y0 - 12), (cx1 + 30, cy0), (ex1, cy0)],
         [(ex1, y0 + 16), (cx1 + 30, y0 + 6), (cx1 + 30, cy0), (ex1, cy0)], h)
    mass([(x0 - 12, cy1), (cx1 + 40, cy1), (cx1 + 40, y1 + 22), (x0 + 10, y1)],
         [(x0 + 16, cy1), (cx1 + 40, cy1), (cx1 + 40, y1 + 6), (x0 + 30, y1 - 14)], h)
    mass([(cx1, cy0), (cx1 + 40, cy0), (cx1 + 40, cy1), (cx1, cy1)], [(cx1, cy0), (cx1 + 40, cy0), (cx1 + 40, cy1), (cx1, cy1)], h)
    out.append(hull([(x, y, z) for x in (ex0, ex1) for y, z in ((y0 + 12, eh), (cy0, eh), (y0 + 16, h), (cy0, h))], r))
    # its back: two humps over the cave
    out.append(hull([(x0 + 18, y0 + 18, h), (cx1 + 30, y0 + 8, h), (cx1 + 30, y1 + 4, h), (x0 + 32, y1 - 16, h),
                     (x0 + 70, y0 + 60, h + 66), (cx1 + 26, y0 + 40, h + 96), (cx1 + 26, y1 - 30, h + 110), (x0 + 84, y1 - 60, h + 52)], r))
    # the face across its mouth: three pieces 9 thick, 2 apart along two jagged cracks
    f0, f1 = y0 + 22, y0 + 31
    cracks = [[(652, -8), (660, 30), (650, 58), (658, eh)], [(682, -8), (676, 34), (688, 62), (680, eh)]]
    for k in range(3):
        for j in range(3):
            left = [(ex0, cracks[0][j][1]), (ex0, cracks[0][j + 1][1])] if k == 0 else \
                [(cracks[k - 1][j][0] + 2, cracks[k - 1][j][1]), (cracks[k - 1][j + 1][0] + 2, cracks[k - 1][j + 1][1])]
            right = [(ex1, left[0][1]), (ex1, left[1][1])] if k == 2 else [cracks[k][j], cracks[k][j + 1]]
            right = [(right[0][0], left[0][1]), (right[1][0], left[1][1])]
            out.append(hull([(x, y, z) for x, z in left + right for y in (f0, f1)], r))
    out.append(box(cx0, cy0, 0, cx1, cy1, 2, Tex(DIRT)))
    out.append(box(ex0, y0 + 12, 0, ex1, cy0, 2, Tex(DIRT)))
    # inside: the key on a stone, a lantern's light
    boulder(752, 568, 26, 44, out, z=-8)
    ent("item_key1", 752, 568, 46)
    light(668, 560, 84, 300, WARM, 0.8)
    light(664, 478, 50, 150, WARM, 1.2)
    rockets(612, 628, 2)
    board(["Light in the cracks: the rock is thin.", "Drill in, or blast it."], 576, y0 - 22, 72, 270, "0.36")


def scenery():
    out = mw.detail("boulders")
    for x, y, r, h in ((-800, -600, 46, 66), (-716, -652, 26, 34), (792, -620, 52, 78), (700, -676, 24, 30), (-252, -668, 30, 38),
                       (808, 40, 40, 58), (-812, 36, 44, 52), (-196, 380, 22, 28), (404, 372, 30, 44), (440, 596, 24, 34),
                       (-800, 400, 34, 46), (236, 748, 36, 50), (-212, 744, 40, 54), (332, -600, 24, 30)):
        boulder(x, y, r, h, out)
    for x, y, r in ((-560, 200, 22), (-420, 150, 16), (240, 130, 18), (740, 190, 24)):  # in the stream
        boulder(x, y, r, 52, out, z=BED - 8)
    # an earth mound to tunnel through, turf on it
    mound = mw.detail("mound")
    for (x, y, rx, ry, h) in ((228, 452, 104, 72, 76), (-240, -190, 66, 52, 34), (300, -60, 60, 44, 30)):
        low = [(round(x + rx * math.cos(a) * RND.uniform(0.92, 1.06)), round(y + ry * math.sin(a) * RND.uniform(0.92, 1.06)), -8)
               for a in (2 * math.pi * i / 9 for i in range(9))]
        mid = [(round(x + (p[0] - x) * 0.74), round(y + (p[1] - y) * 0.74), round(h * 0.62)) for p in low]
        hi = [(round(x + (p[0] - x) * 0.36), round(y + (p[1] - y) * 0.36), h) for p in low]
        mound.append(hull(low + mid + hi, Tex(GRASS, 1.0)))
    trees = mw.detail("trees")
    for x, y, h in ((-300, -560, 150), (332, -380, 168), (-244, 340, 140), (420, 730, 150), (-820, -20, 130)):
        dead_tree(x, y, h, trees)
    # a broken brick wall by the store and a length of stone one by the chapel
    ruins = mw.detail("ruins")
    for k, h in enumerate((72, 88, 56, 34)):
        ruins.append(box(-360 + 40 * k, -20, -8, -320 + 40 * k, -8, h, Tex(BRICK)))
    for k, h in enumerate((40, 62, 78)):
        ruins.append(box(800, -470 + 48 * k, -8, 816, -422 + 48 * k, h, Tex(STONE)))


# the classes whose box's corner, not its middle, is their origin
CORNER = {"item_rockets": 32, "misc_explobox": 32}


def turn():
    """Turns the whole yard by half: it is drawn with the start in the south, and the sky's sun stands in the
    north-east; turned, the player starts with the sun behind him and every front he comes to is lit."""
    def flat(v):
        return (-v[0], -v[1], v[2])
    for brushes in [mw.world] + [b for _, b in mw.entities]:
        for b in brushes:
            b.faces = [(flat(p0), flat(p1), flat(p2), (name, flat(u), flat(v), uo, vo, su, sv))
                       for p0, p1, p2, (name, u, v, uo, vo, su, sv) in b.faces]
    for keys, _ in mw.entities:
        if "origin" in keys:
            x, y, z = (float(c) for c in keys["origin"].split())
            c = CORNER.get(keys["classname"], 0)
            keys["origin"] = "%g %g %g" % (-x - c, -y - c, z)
        if "angle" in keys:
            keys["angle"] = "%g" % ((float(keys["angle"]) + 180) % 360)
        if "angles" in keys:
            pitch, yaw, roll = (float(c) for c in keys["angles"].split())
            keys["angles"] = "%g %g %g" % (pitch, (yaw + 180) % 360, roll)


def build():
    ground()
    cliffs()
    path([(0, -488), (6, -400), (-4, -300), (4, -180), (-2, -60), (0, 74)], 76)
    path([(-38, -276), (-120, -268), (-230, -278), (-320, -270), (-384, -272)], 62)
    path([(40, -300), (130, -306), (240, -292), (320, -300), (384, -296)], 62)
    path([(0, 278), (-6, 350), (4, 430), (-8, 520), (-4, 576)], 72)
    path([(-40, 372), (-150, 380), (-280, 366), (-400, 384), (-512, 372), (-514, 428)], 60)
    path([(38, 340), (160, 346), (300, 338), (440, 352), (580, 344), (668, 366), (668, 420)], 56)
    shelter()
    store()
    chapel()
    bridges()
    bunker()
    lightsroom()  # (no path of its own to its door: a path's slanted sides cut slivers out of the cliffs, --check)
    container()
    outcrop()
    scenery()
    ent("info_player_start", 0, -560, 28, angle=90)
    ent("ambient_suck_wind", 0, 160, 200)
    turn()


WORLD_KEYS = {
    "classname": "worldspawn", "mapversion": "220", "wad": ";".join(WADS), "_tb_mod": "hipnotic;rogue;quakevr",
    "message": "The Destruction Yard", "worldtype": "0", "sounds": "3",
    "sky": "qvrday", "light": "6", "_minlight_color": "0.7 0.8 1",
    "_sunlight": "230", "_sunlight_mangle": "222 -50 0", "_sunlight_color": "1 0.93 0.78",
    "_sunlight2": "260", "_sunlight2_color": "0.62 0.74 1.0", "_bounce": "1",
    "_vr_debris": "0.4", "_vr_crates": "0", "_qvr_prelit": "1",
}


# ---- compiling (MAPPING.md's "Full" profile)
def compile_map(tools, work, fast, check, name, out):
    os.makedirs(work, exist_ok=True)
    src, bsp = os.path.join(work, name + ".map"), os.path.join(work, name + ".bsp")
    shutil.copyfile(out, src)
    flags = ["-lit", "-lux", "-lightgrid", "-lightgrid_dist"] + (["128"] * 3 if fast else ["64"] * 3)
    if not fast:
        flags = ["-extra4", "-dirt", "-dirtscale", "1.5", "-dirtdepth", "96", "-bounce"] + flags
    for cmd in ([os.path.join(tools, "qbsp.exe"), "-nolog", "-nopercent", "-wadpath", ROOT, src, bsp],
                [os.path.join(tools, "vis.exe"), "-nolog", "-nopercent"] + (["-fast"] if fast else []) + [bsp],
                [os.path.join(tools, "light.exe"), "-nolog", "-nopercent"] + flags + [bsp]):
        result = subprocess.run(cmd, capture_output=True, text=True)
        lines = (result.stdout + result.stderr).splitlines()
        stage = os.path.basename(cmd[0])[:-4]
        with open(os.path.join(work, stage + ".log"), "w") as f:
            f.write("\n".join(lines))
        bad = [l for l in lines if any(w in l.upper() for w in ("WARNING", "ERROR", "LEAK", "NOT FOUND"))]
        print("%s: exit %d%s" % (stage, result.returncode, "".join("\n  " + l for l in bad[:12])))
        if result.returncode:
            sys.exit(1)
    for ext in (".bsp", ".lit", ".lux"):
        shutil.copyfile(os.path.join(work, name + ext), os.path.join(os.path.dirname(out), name + ext))
    # (yardmaps) the shipped file carries none of id's pixels: their names and sizes only (the game fills them in)
    if subprocess.run([sys.executable, os.path.join(HERE, "maps", "bsp_strip_textures.py"),
                       os.path.join(os.path.dirname(out), name + ".bsp")]).returncode:
        sys.exit(1)
    with open(bsp, "rb") as f:
        d = f.read()
    sizes = {29: 20, 844124994: 28}.get(struct.unpack("<i", d[:4])[0])
    if sizes:
        print("%d faces, %d models, %.1f MB" % (struct.unpack("<i", d[4 + 7 * 8 + 4:4 + 7 * 8 + 8])[0] // sizes,
                                              struct.unpack("<i", d[4 + 14 * 8 + 4:4 + 14 * 8 + 8])[0] // 64, len(d) / 1e6))
    if check:
        subprocess.run([sys.executable, os.path.join(HERE, "maps", "bsp_holes.py"), bsp, "--rays", str(check), "--show", "10"])


def main(name=NAME, make_scene=build, world_keys=WORLD_KEYS):
    out = os.path.join(ROOT, "quakevr", "maps", name + ".map")
    ap = argparse.ArgumentParser()
    ap.add_argument("--compile", action="store_true", help="also build the .bsp, .lit and .lux (ericw-tools 2.0)")
    ap.add_argument("--fast", action="store_true", help="while iterating: vis -fast, no bounce, dirt or extra samples")
    ap.add_argument("--check", type=int, default=0, help="rays of the hole test (maps/bsp_holes.py) after it")
    ap.add_argument("--tools", default=DEFAULT_TOOLS)
    ap.add_argument("--work", default=os.path.join(tempfile.gettempdir(), name + "_build"), help="the compile's folder")
    args = ap.parse_args()
    if not os.path.exists(os.path.join(ROOT, WADS[0])):
        sys.exit("no %s: run python Misc/trenchbroom/make_id_wad.py first (id's textures, from your own paks)" % WADS[0])
    if not os.path.exists(os.path.join(ROOT, WADS[1])):
        sys.exit("no %s: run python Misc/quakevr/make_vrdestruct_textures.py first" % WADS[1])
    make_scene()
    mw.write(out, world_keys, "// Game: Quake VR\n// Format: Valve\n"
             f"// Written by Misc/quakevr/make_{name}_map.py: edit that, not this.\n")
    brushes = len(mw.world) + sum(len(b) for _, b in mw.entities)
    print("wrote %s: %d brushes (%d structural), %d entities" % (out, brushes, len(mw.world), len(mw.entities)))
    if args.compile:
        compile_map(args.tools, args.work, args.fast, args.check, name, out)


if __name__ == "__main__":
    main()
