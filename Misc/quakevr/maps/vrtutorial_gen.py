# vrtutorial_gen.py -- writes quakevr/maps/vrtutorial.map, Quake VR's tutorial (a military base by day), and with
# --compile builds it (qbsp 0.18.1, ericw-tools 2.0's vis and light; presets "fast" and "final", as vrstart_gen.py).
#
#   python Misc/quakevr/maps/vrtutorial_gen.py [--compile [--preset fast|final] [--check RAYS]] [--tools DIR] [--qbsp EXE]
#   (first: python Misc/trenchbroom/make_id_wad.py, the id textures' WAD; the sky: make_day_sky.py)
#
# Everything in the map is made here (reproducible; the .map opens in TrenchBroom): edit this script, not the .map.
#
# How it is built (MAPPING.md, "vrtutorial"):
#   - the rooms, halls, doorways and pools are boxes of AIR (Air); the structural world is their shells (each box grown
#     by the walls' thickness T on every side) minus every air box, cut into disjoint boxes (carve()) and at the walls'
#     bands' heights. Each face's texture is the style of the air it faces (Air.face_spec): floors, ceilings, the wall's
#     band (skirting, panels, rail, upper wall), a doorway's jambs and lintel, a pool's tiles, the sky; laid with
#     Valve 220 axes from the room's corners, so panels, tiles and trims fit their faces (the rooms' sizes are
#     multiples of the panels' 128, the doorways on the panels' grid);
#   - curved halls are annular sectors (arc_hall), their walls banded too, the textures running on round the curve;
#   - fittings (door frames, lamps, pipes, vents, railings, ladders, signs...) are func_detail, painted arrows
#     func_detail_illusionary sheets ('{qvr_arrow');
#   - every point on the 1/8 grid (mapgeom.py), the rooms on 16: no slivers, no nearly coplanar faces.
#
# Layout (x east, y north; 32.8 units a metre): rooms 1-4 on the upper floors (z 0 and 240), a shaft down to the lower
# floor (z -144) and rooms 5-12 there, the arena last. Room by room: build_room1() ... (the ROOMS table's order).
import argparse
import math
import os
import random
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mapgeom  # noqa: E402
from mapgeom import MapWriter, hull, cylinder, beam, norm, cross, dot, sub, add, mul  # noqa: E402

ROOT = os.path.normpath(os.path.join(HERE, "..", "..", ".."))
DEFAULT_TOOLS = "C:/OHWorkspace/ericw-tools-2.0.0-alpha11-win64"  # vis, light
# qbsp: ericw-tools 0.18.1's, as vrstart's (the author's decision, 2026-10-07: 2.0-alpha11's lost faces at slivers;
# 0.18.1's makes faces by CSG). archive/ROUND21.md, "vrstart2 on ericw-tools 2.0 again".
DEFAULT_QBSP = "C:/OHWorkspace/ericw-tools-v0.18.1-32-g6660c5f-win64/bin/qbsp.exe"
MAPNAME = "vrtutorial"
OUT = os.path.join(ROOT, "quakevr", "maps", MAPNAME + ".map")
WADS = ["quakevr/wads/id_textures.wad", "quakevr/wads/quakevr_dev.wad"]

T = 16      # the walls', floors' and ceilings' thickness
N = "\\n"   # a new line in an entity's text


# ---------------------------------------------------------------------------------------------------------------------
# Textures: id's own (quakevr/wads/id_textures.wad, made from the player's paks by make_id_wad.py; the compiled map
# embeds them: the author's decision for our maps) and Quake VR's (quakevr_dev.wad: the arrows, the hazard stripes).
def wad_sizes():
    sizes = {}
    for rel in WADS:
        path = os.path.join(ROOT, rel)
        if not os.path.exists(path):
            sys.exit("%s is missing: python Misc/trenchbroom/make_id_wad.py makes it from your id1 paks" % rel)
        with open(path, "rb") as f:
            d = f.read()
        n, ofs = struct.unpack("<ii", d[4:12])
        for i in range(n):
            pos, _, _, _, _, _, name = struct.unpack("<iiibbh16s", d[ofs + 32 * i: ofs + 32 * i + 32])
            w, h = struct.unpack("<II", d[pos + 16:pos + 24])
            sizes.setdefault(name.split(b"\0")[0].decode("latin1").lower(), (w, h))
    return sizes


TEXSIZE = wad_sizes()


def tsize(name):
    return TEXSIZE[name.lower()]


def spec(name, u, v, org, su=1.0, sv=None):
    """Valve 220 axes `u`, `v` (unit vectors), texel 0 at the point `org`, `su`/`sv` units a texel."""
    sv = su if sv is None else sv
    w, h = tsize(name)
    return (name, u, v, (-dot(org, u) / su) % w, (-dot(org, v) / sv) % h, su, sv)


def right_of(n):
    """The way to the right on a vertical face seen from in front of it (looking along -n)."""
    return (-n[1], n[0], 0.0)


DOWN = (0.0, 0.0, -1.0)
X = (1.0, 0.0, 0.0)
MY = (0.0, -1.0, 0.0)


def wall_spec(name, n, left, ztop, su=1.0, sv=None):
    """A vertical face's texture: texel 0 at the face's `left` coordinate along right_of(n) and at height `ztop`."""
    u = right_of(n)
    org = mul(u, left)
    return spec(name, u, DOWN, (org[0], org[1], ztop), su, sv)


def flat_spec(name, x0, y1, su=1.0):
    return spec(name, X, MY, (x0, y1, 0.0), su)


class Box:
    """A detail brush's texturing: per face direction ('top', 'bottom', 'side', or '+x', '-x', '+y', '-y') a texture
    name, laid from the box's own corner (fit=True: stretched to one copy across the face)."""

    def __init__(self, lo, hi, tex, fit=(), anchor=None):
        self.lo, self.hi, self.tex, self.fit = lo, hi, tex, fit
        self.anchor = anchor  # (x, y, z): texel 0 there instead of the box's corner

    def name_for(self, n):
        key = "top" if n[2] > 0.5 else "bottom" if n[2] < -0.5 else (
            ("+x" if n[0] > 0 else "-x") if abs(n[0]) > abs(n[1]) else ("+y" if n[1] > 0 else "-y"))
        if isinstance(self.tex, str):
            return self.tex, key
        for k in (key, "side" if key not in ("top", "bottom") else key, "all"):
            if k in self.tex:
                return self.tex[k], key
        return self.tex.get("side", "black"), key

    def __call__(self, n, c):
        name, key = self.name_for(n)
        lo, hi = self.lo, self.hi
        w, h = tsize(name)
        fit = key in self.fit or "all" in self.fit
        if key in ("top", "bottom"):
            org = self.anchor or (lo[0], hi[1], 0.0)
            su = (hi[0] - lo[0]) / w if fit else 1.0
            sv = (hi[1] - lo[1]) / h if fit else 1.0
            return spec(name, X, MY, org, su, sv)
        u = right_of(n)
        corners = [(x, y) for x in (lo[0], hi[0]) for y in (lo[1], hi[1])]
        left = min(c_[0] * u[0] + c_[1] * u[1] for c_ in corners)
        width = max(c_[0] * u[0] + c_[1] * u[1] for c_ in corners) - left
        if self.anchor:
            left = self.anchor[0] * u[0] + self.anchor[1] * u[1]
        ztop = self.anchor[2] if self.anchor else hi[2]
        su = width / w if fit else 1.0
        sv = (hi[2] - lo[2]) / h if fit else 1.0
        return wall_spec(name, n, left, ztop, su, sv)


def dbox(out, lo, hi, tex, fit=(), anchor=None):
    """A detail box from `lo` to `hi` into the brush list `out`."""
    b = mapgeom.box(lo[0], lo[1], lo[2], hi[0], hi[1], hi[2], Box(lo, hi, tex, fit, anchor))
    out.append(b)
    return b


# The palette (id's base textures: a well-kept military base)
TX = {
    "floor": "sfloor4_2", "floor2": "metflor2_1", "floor3": "sfloor4_6", "ceiling": "sfloor4_1",
    "skirting": "tech04_1", "rail": "tech04_1", "strip_v": "tech04_3", "upper": "metal1_2",
    "panel": "tech14_1", "panel2": "tech06_1", "panel3": "tech08_2", "panel4": "tech09_3", "panel5": "tech07_2",
    "jamb": "tech04_3", "lintel": "tech04_1", "threshold": "metal1_3",
    "pool": "sfloor4_5", "water": "*04water1", "sky": "sky1",
    "lamp": "light3_3", "lampwall": "tlight01", "lamp_frame": "metal1_1", "pipe": "metal5_1", "vent": "comp1_4",
    "door": "tech06_2", "door_frame": "tech04_3", "hazard": "qvr_hazard", "arrow": "{qvr_arrow", "skip": "skip",
    "rung": "metal1_1", "rail_post": "metal1_1", "crate": "crate0_side", "dark": "metal4_4", "dark2": "metal2_4", "dark_upper": "tech10_2",
    "button": "+0basebtn", "shoot": "+0shoot", "trigger": "trigger", "clip": "clip", "black": "black",
    "target": "qvr_target", "wood": "wood1_1", "window": "sfloor4_4", "teleport": "*teleport", "court": "city4_2", "court_floor": "afloor1_8",
}


# ---------------------------------------------------------------------------------------------------------------------
# Air: rooms, halls, doorways, pools. The structural world is carved round them.
class Style:
    """How a room's surfaces look: its floor's and ceiling's textures and its walls' bands, (z0, z1, texture) from its
    floor up (the last band up to the ceiling: z1 None)."""

    def __init__(self, floor=None, ceiling=None, bands=None, sky=False, jamb=None):
        self.floor = floor or TX["floor"]
        self.ceiling = ceiling or TX["ceiling"]
        self.bands = bands or [(0, 16, TX["skirting"]), (16, 144, TX["panel"]), (144, 160, TX["rail"]),
                               (160, None, TX["upper"])]
        self.sky = sky
        self.jamb = jamb


def bands(panel, upper=None, floor=None, ceiling=None, sky=False, rail=None):
    return Style(floor, ceiling, [(0, 16, TX["skirting"]), (16, 144, panel), (144, 160, rail or TX["rail"]),
                                  (160, None, upper or TX["upper"])], sky)


class Air:
    """A box of air (lo, hi): a room, a hall, a doorway through a wall, a pool, a shaft. `shell`: walls round it
    (T thick; `open` names the sides left without: '+x', '-y'...); `floor`: its bands' base height; `align`: ((x0, y0),
    (x1, y1)), another room's floor whose walls' texture alignment its walls take (a wall that runs on into that
    room's)."""

    PRIORITY = {"door": 0, "pool": 1, "shaft": 2, "room": 3}

    def __init__(self, name, lo, hi, kind="room", style=None, shell=True, open=(), floor=None, align=None):
        self.name, self.lo, self.hi, self.kind = name, tuple(lo), tuple(hi), kind
        self.style = style or Style()
        self.shell = shell and kind != "door"
        self.open = set(open)
        self.floor = lo[2] if floor is None else floor
        self.align = align
        self.runs = {}   # (nx, ny) -> a wall run's piece (wall_run): that wall's texture laid along the run

    def contains(self, p):
        return all(self.lo[i] < p[i] < self.hi[i] for i in range(3))

    def face_spec(self, n, c):
        st = self.style
        lo, hi = self.lo, self.hi
        if self.kind == "door":
            # the doorway's passage: its thin axis is the wall's
            thin = 0 if hi[0] - lo[0] < hi[1] - lo[1] else 1
            if n[2] > 0.5:
                return flat_spec(TX["threshold"], lo[0], hi[1])
            if n[2] < -0.5:
                # the lintel's underside: the strip along the opening, its 16 across the wall
                if thin == 0:
                    return spec(TX["lintel"], (0.0, 1.0, 0.0), (1.0, 0.0, 0.0), (lo[0], lo[1], 0.0))
                return spec(TX["lintel"], X, (0.0, 1.0, 0.0), (lo[0], lo[1], 0.0))
            jamb = st.jamb or TX["jamb"]
            u = right_of(n)
            left = min(lo[0] * u[0] + lo[1] * u[1], hi[0] * u[0] + hi[1] * u[1])
            return wall_spec(jamb, n, left, hi[2])
        if n[2] > 0.5:
            name = TX["pool"] if self.kind == "pool" else st.floor
            return flat_spec(name, lo[0], hi[1])
        if n[2] < -0.5:
            if st.sky:
                return spec(TX["sky"], X, MY, (0.0, 0.0, 0.0))
            return flat_spec(st.ceiling, lo[0], hi[1])
        u = right_of(n)
        alo, ahi = self.align or (lo, hi)
        left = min(alo[0] * u[0] + alo[1] * u[1], ahi[0] * u[0] + ahi[1] * u[1])
        run = self.runs.get((round(n[0]), round(n[1])))

        def ws(name, ztop):
            if run:   # a wall of a run (wall_run): its texture carried on from the run's start, scaled to whole panels
                return run_spec(name, u, run, ztop)
            return wall_spec(name, n, left, ztop)
        if self.kind == "pool":
            return wall_spec(TX["pool"], n, left, self.hi[2])
        z = c[2] - self.floor
        for z0, z1, name in st.bands:
            top = hi[2] - self.floor if z1 is None else z1
            if z0 <= z < top:
                if z1 is None:  # the upper wall: whole tiles down from the ceiling
                    return ws(name, hi[2])
                return ws(name, self.floor + z1)
        return ws(st.bands[-1][2], hi[2])


AIRS = []
SOLIDS = []      # extra structural boxes (platforms, blocks, steps): (lo, hi)
WATER = []       # water boxes (lo, hi)
CLIPS = []       # player clip boxes (lo, hi): structural, in the clipping hulls only


def air(name, lo, hi, **kw):
    a = Air(name, lo, hi, **kw)
    AIRS.append(a)
    return a


def door_air(name, lo, hi, style=None):
    return air(name, lo, hi, kind="door", style=style)


def air_at(p):
    best = None
    for a in AIRS:
        if a.contains(p) and (best is None or Air.PRIORITY.get(a.kind, 3) < Air.PRIORITY.get(best.kind, 3)):
            best = a
    return best


def box_sub(b, a):
    """Box b minus box a: disjoint boxes (z first: floors and ceilings stay whole slabs)."""
    bl, bh = b
    al, ah = a
    if any(ah[i] <= bl[i] or al[i] >= bh[i] for i in range(3)):
        return [b]
    out = []
    lo, hi = list(bl), list(bh)
    for i in (2, 0, 1):
        if al[i] > lo[i]:
            h2 = hi[:]
            h2[i] = al[i]
            out.append((tuple(lo), tuple(h2)))
            lo[i] = al[i]
        if ah[i] < hi[i]:
            l2 = lo[:]
            l2[i] = ah[i]
            out.append((tuple(l2), tuple(hi)))
            hi[i] = ah[i]
    return out


def overlaps(a, b):
    return all(a[0][i] < b[1][i] and b[0][i] < a[1][i] for i in range(3))


def world_tex(n, c):
    """A structural face's texture: the style of the air in front of it (none: a face qbsp removes)."""
    a = air_at(add(c, mul(n, 0.5)))
    if a is None:
        return mapgeom.Tex(TX["black"]).spec(n, c)
    return a.face_spec(n, c)


def piece_tex(lo, hi):
    """world_tex for the faces of the structural box lo..hi. A face whose centre is behind another box but part of
    which is in front of air (a floor slab's side across a pit and its bridge, a wall along two rooms) takes the style
    of the air in front of most of it, not black (the author, 2026-11-23: black stripes round lesson 13's pits)."""
    def tex(n, c):
        if air_at(add(c, mul(n, 0.5))) is not None:
            return world_tex(n, c)
        axis = max(range(3), key=lambda i: abs(n[i]))
        i, j = [k for k in range(3) if k != axis]
        seen = {}
        for a in range(8):
            for b in range(8):
                p = list(c)
                p[axis] = c[axis] + n[axis] * 0.5
                p[i] = lo[i] + (hi[i] - lo[i]) * (a + 0.5) / 8
                p[j] = lo[j] + (hi[j] - lo[j]) * (b + 0.5) / 8
                air_here = air_at(p)
                if air_here is not None:
                    seen.setdefault(air_here.name, [air_here, 0])[1] += 1
        if not seen:
            return world_tex(n, c)
        return max(seen.values(), key=lambda s: s[1])[0].face_spec(n, c)   # (the face lies in one band: carve)
    return tex


def carve():
    """The structural world: every shell minus every air box, as disjoint boxes, cut at the bands' heights."""
    pieces = []
    for a in AIRS:
        if not a.shell:
            continue
        lo = [a.lo[i] - T for i in range(3)]
        hi = [a.hi[i] + T for i in range(3)]
        for i, ax in enumerate("xyz"):
            if "-" + ax in a.open:
                lo[i] = a.lo[i]
            if "+" + ax in a.open:
                hi[i] = a.hi[i]
        frags = [(tuple(lo), tuple(hi))]
        for b in AIRS:
            frags = [f for g in frags for f in box_sub(g, (b.lo, b.hi))]
        for p in pieces:
            if any(overlaps(f, p) for f in frags):
                frags = [f for g in frags for f in box_sub(g, p)]
        pieces += frags
    for s in SOLIDS:
        frags = [s]
        for p in pieces:
            if any(overlaps(f, p) for f in frags):
                frags = [f for g in frags for f in box_sub(g, p)]
        pieces += frags
    # the bands' heights: every room's (a face then lies in one band)
    levels = sorted({a.floor + z for a in AIRS if a.kind == "room" for z0, z1, _ in a.style.bands for z in (z0, z1)
                     if z is not None and z > 0})
    out = []
    for lo, hi in pieces:
        cuts = [z for z in levels if lo[2] < z < hi[2]]
        zs = [lo[2]] + cuts + [hi[2]]
        for z0, z1 in zip(zs, zs[1:]):
            out.append(((lo[0], lo[1], z0), (hi[0], hi[1], z1)))
    return out


# ---------------------------------------------------------------------------------------------------------------------
# Curved halls: an annular sector round (cx, cy) from angle a0 to a1 (degrees), radii r0..r1, floor z0, ceiling z1;
# walls, floor and ceiling as segment prisms, the walls banded as a room's and their textures running on round it.
CURVED = []      # (brush) structural


def arc_point(cx, cy, r, a):
    return (cx + r * math.cos(math.radians(a)), cy + r * math.sin(math.radians(a)))


ARC_SEGS = 16    # a curved hall's segments (16 to the quarter turn: its walls' panels bend smoothly round it)


def arc_len(r, a0, a1, segs=ARC_SEGS):
    """The length of arc_hall's wall at radius r (its segments' chords)."""
    return segs * 2 * r * math.sin(math.radians(abs(a1 - a0)) / (2 * segs))


def run_spec(name, u, run, ztop, sv=1.0):
    """A wall's texture as a piece of a run (wall_run): run = (a, la, sign, su), the piece's start `a` (x, y), the
    run's length there, whether the texture's u runs with the run (+1) or against it (-1), and its scale along it."""
    a, la, sign, su = run
    org = (a[0] - u[0] * sign * la, a[1] - u[1] * sign * la, ztop)
    return spec(name, u, DOWN, org, su, sv)


def arc_hall(cx, cy, r0, r1, a0, a1, z0, z1, style, segs=ARC_SEGS, run=None, flat_org=(0, 0)):
    """`run`: {"in": (l0, su), "out": (l0, su)}: the inner (r0) and outer (r1) walls' texture as pieces of a longer
    wall run (the run's length at a0, the scale along it: build_bend); `flat_org`: the floor's and ceiling's texture
    origin (the halls' it joins)."""
    angs = [a0 + (a1 - a0) * i / segs for i in range(segs + 1)]
    run = run or {}

    def ring(r):
        return [arc_point(cx, cy, r, a) for a in angs]

    def prism(pts2, zlo, zhi, texfn):
        return hull([(p[0], p[1], z) for p in pts2 for z in (zlo, zhi)], texfn)

    def floor_fn(n, c):
        if n[2] > 0.5:
            return flat_spec(style.floor, flat_org[0], flat_org[1])
        if n[2] < -0.5:
            return spec(TX["sky"], X, MY, (0, 0, 0)) if style.sky else flat_spec(style.ceiling, flat_org[0], flat_org[1])
        return mapgeom.Tex(TX["upper"]).spec(n, c)
    ri, ro = ring(r0), ring(r1)
    rii, roo = ring(r0 - T), ring(r1 + T)
    levels = [z0 + b[0] for b in style.bands if z0 + b[0] < z1] + [z1]
    for wall, (ra, rb), inner in (("in", (rii, ri), True), ("out", (ro, roo), False)):
        l0, su = run.get(wall, (0.0, 1.0))
        # cumulative lengths along the wall's face (the face on the hall's side)
        face = rb if inner else ra
        L = [l0]
        for i in range(segs):
            L.append(L[-1] + math.hypot(face[i + 1][0] - face[i][0], face[i + 1][1] - face[i][1]))
        for i in range(segs):
            p, q = face[i], face[i + 1]
            d = norm((q[0] - p[0], q[1] - p[1], 0.0))
            mid = ((p[0] + q[0]) / 2, (p[1] + q[1]) / 2)
            nrm = norm((-d[1], d[0], 0.0))
            # the face's normal points into the hall: away from the centre for the inner wall, towards it for the outer
            away = (mid[0] - cx, mid[1] - cy)
            if (nrm[0] * away[0] + nrm[1] * away[1] > 0) != inner:
                nrm = mul(nrm, -1)
            u = right_of(nrm)
            sign = 1.0 if dot(u, d) > 0 else -1.0
            for b, (bz0, bz1, name) in enumerate(style.bands):
                zlo = z0 + bz0
                zhi = z1 if bz1 is None else min(z1, z0 + bz1)
                if zhi <= zlo:   # (a band over the ceiling: the upper wall of a hall as high as its rail)
                    continue
                ztop = z1 if bz1 is None else z0 + bz1
                piece = (p, L[i], sign, su)

                def fn(n, c, name=name, piece=piece, nrm=nrm, u=u, ztop=ztop):
                    if dot(n, nrm) > 0.99:
                        return run_spec(name, u, piece, ztop)
                    return mapgeom.Tex(TX["upper"]).spec(n, c)
                CURVED.append(prism([ra[i], ra[i + 1], rb[i + 1], rb[i]], zlo, zhi, fn))
            # the walls' feet and tops (under the floor, over the ceiling)
            CURVED.append(prism([ra[i], ra[i + 1], rb[i + 1], rb[i]], z0 - T, z0, floor_fn))
            CURVED.append(prism([ra[i], ra[i + 1], rb[i + 1], rb[i]], z1, z1 + T, floor_fn))
    for i in range(segs):
        quad = [ri[i], ri[i + 1], ro[i + 1], ro[i]]
        CURVED.append(prism(quad, z0 - T, z0, floor_fn))
        CURVED.append(prism(quad, z1, z1 + T, floor_fn))
    return levels


# ---------------------------------------------------------------------------------------------------------------------
# Entities and fittings
ENTS = []        # (keys, brushes)
DETAIL = []      # func_detail brushes (one TrenchBroom group per room: DETAIL_GROUPS)
DETAIL_GROUPS = []
ILLUSION = []    # func_detail_illusionary: painted arrows, signs
WALL_LAMPS = []  # (lo, hi): the wall lamps (check_fixtures)
WINDOWS = []     # (lo, hi): the courtyards' windows' frames (room_trims; check_fixtures)
FILL_MOVED = {}  # a courtyard's fill light (room_trims) at (x, y) moved to (x', y'): out of a block (room 10's)
WINDOW_PARTS = []  # their frames' and panes' boxes
RND = random.Random(2026)


def group(name):
    g = (name, [])
    DETAIL_GROUPS.append(g)
    return g[1]


LATE = []        # entities written after all the others (late())
_late = [False]


class late:
    """Entities made inside `with late():` are written after every other: added to a room after the playthrough's
    takes were recorded, they leave the others' edict numbers (and the free slots the game's own spawns take, its
    physics' order) as they were (vrtutorial_playtest.py's gates are sensitive to them)."""

    def __enter__(self):
        _late[0] = True

    def __exit__(self, *a):
        _late[0] = False


def ent(cls, x, y, z, **keys):
    k = {"classname": cls, "origin": "%g %g %g" % (x, y, z)}
    k.update({a: str(b) for a, b in keys.items()})
    (LATE if _late[0] else ENTS).append((k, []))
    return k


def item(cls, x, y, z, **keys):
    """An item standing at (x, y, z): ammo and health boxes have their origin at a corner (id's 0 0 0 .. 32 32 56)."""
    corner = cls in ("item_shells", "item_spikes", "item_rockets", "item_cells", "item_health")
    return ent(cls, x - 16 if corner else x, y - 16 if corner else y, z, **keys)


def bent(cls, brushes, **keys):
    k = {"classname": cls}
    k.update({a: str(b) for a, b in keys.items()})
    (LATE if _late[0] else ENTS).append((k, brushes))
    return k


WHITE = "0.96 0.97 1"


def light(x, y, z, value=220, color=WHITE, **kw):
    return ent("light", x, y, z, light=value, _color=color, **kw)


def banner(text, x, y, z, angle, scale="0.3", speed=None):
    """A text board (func_worldtext_banner) facing `angle`; lines split with N, pages with $."""
    title = text.split(N)[0]
    flat = FLAT_BANNERS.get(title)
    if flat is not None:
        _flat_used.add(title)
    k = {"worldtext": with_flat(text, N.join(flat) if flat is not None else None), "worldtext_halign": "1",
         "worldtext_scale": scale, "angle": angle}
    if speed:
        k["speed"] = speed
    return ent("func_worldtext_banner", x, y, z, **k)


# Every tip's reach (its "distance") times this: the author, 2026-10-10, "appear a tiny bit sooner and with slightly
# increased range (maybe 15%)" (with vr_tips_delay 0.5 -> 0.35 s, vr_cvars.inc).
TIP_REACH = 1.15
ANYWHERE = 3500   # a tip's distance that covers the upper lessons (1 to 4): with ANYANGLE, it waits for a moment with no
                  # nearer tip (the map's order: those written last come last)

# The flat screen's wording (no headset: the author, 2026-11-23, "detect flat-screen mode and use flat wording; show the
# player's actual binds"). A tip's or a board's text is its headset wording, "{flat}", then this; "{key:<cvar or
# command>}" is the player's key for it as the message shows (Quake/vr/vr_msgtokens.hpp: G in a keycap, a mouse
# button's icon and words, or "[...: not bound]", following a rebind). A tip or board not here reads the same in both. FLAT_TIPS by tipname, FLAT_BANNERS by the
# board's first line.
def K(what):
    return "{key:%s}" % what


GRAB, DROP, PUNCH, FIRE = K("vr_flat_key_grab"), K("vr_flat_key_throw"), K("vr_flat_key_punch"), K("+attack")
THROW = K("vr_flat_key_throw")  # (tap drops, held winds up and throws: FLATPLAY.md, "The throw key")
JUMP, AIMKEY = K("+jump"), K("+offhandattack")

FLAT_TIPS = {
    "t2_move": "Walk with " + K("+forward") + " " + K("+moveleft") + " " + K("+back") + " " + K("+moveright") + ";" + N +
               "turn with the mouse.",
    "t2_turn": "The hall bends: turn with the mouse" + N + "to follow it.",
    "t2_button": "Walk into the button" + N + "to press it.",
    "t2_jump": "Press " + JUMP + " to jump." + N + "Jump over the yellow barriers.",
    "t2_climb": "Walk into the rungs to climb them;" + N + "back (or look down) climbs down.",
    "t2_mantle": "Jump at the fence and keep the jump" + N + "held, looking up a little, to mantle over.",
    "t2_catch": "Jump, hold " + JUMP + " and look up at the" + N + "edge: you pull yourself up onto it.",
    "t2_swim": "Swim where you look with the move" + N + "keys; hold " + JUMP + " to rise.",
    "t2_out": "Climb out: swim at the edge" + N + "and jump, or swim to the steps.",
    "t2_health": "You are hurt. Walk over a health" + N + "kit to use it.",
    "t2_forcegrab": "Point at the kit on the shelf and" + N + "press " + GRAB + ": it flies to you.",
    "t2_wrist": "The fall hurt. Your health is" + N + "at the top left of the screen.",
    "t2_punch": "Press " + PUNCH + " (or " + FIRE + ") to punch;" + N + "break the crate.",
    "t2_key": "A keycard! Walk over it" + N + "to keep it.",
    "t2_key_held": "Don't carry it in your hand: " + DROP + N + "lets go; walk over it to keep it.",
    "t2_rifle": "ONE USE: an enemy's gun has one load." + N + "Its amber screen counts down; a red X" + N +
                "and sparks: empty, drop it (" + DROP + ").",
    "t2_oneuse": "Empty, a one-use gun sparks: drop it" + N + "(" + DROP + "). A chainsaw out of fuel sparks" + N +
                 "too, its cord hanging out.",
    "t1_crouch": "CROUCH: hold " + K("vr_flat_key_crouch") + "." + N + "Running, it slides.",
    "t1_spectator": "Recording a video? The menu's" + N + "Recording settings tune the window.",
    "t3_kick": "KICK: press " + K("vr_flat_key_kick") + ". Look down at a" + N + "fallen enemy and kick: a stomp.",
    "t3_chainsaw": "CHAINSAW: " + FIRE + " runs it; its amber" + N + "screen is its fuel. Dry, it sparks" + N +
                   "and its cord hangs out.",
    "t2_disarm": "Its rifle drops when it dies:" + N + "take it then.",
    "t2_shotgun": "Press " + GRAB + " at the shotgun" + N + "to take it.",
    "t2_shells": "Shells: walk over the box (or press" + N + GRAB + " at it): they go to your ammo.",
    "t2_reload": "To load: press " + K("vr_flat_key_reload") + ".",
    "t2_range": "Each target needs a good hit. The gun" + N + "holds 8 shells: " + K("vr_flat_key_reload") +
                " reloads.",
    "t2_torch": "It's dark: press " + K("vr_flat_key_flashlight") + N + "to switch on your flashlight.",
    "t2_flip": K("vr_flat_key_flashlight") + " switches your flashlight" + N + "on and off.",
    "t2_clipgun": "Your flashlight lights where you" + N + "look: aim where you shoot.",
    "t2_cliphead": "Your flashlight is at your temple:" + N + "both hands stay free.",
    "t2_throw": "Take a rock (" + GRAB + " at it). Hold " + THROW + N + "and let go to throw: hit the button.",
    "t2_grenade": "Take the rockets (walk over the box)." + N + "Then press " + K("vr_flat_key_grenade") +
                  ": a grenade in a free" + N + "hand. " + FIRE + " arms it; let go to throw.",
    "t2_torch_take": "Press " + GRAB + " at a torch" + N + "to take it off the wall.",
    "t2_burn": "Touch the crates with the flame" + N + "or hit them with the torch (" + FIRE + ").",
    "t3_blades": "Take a blade (" + GRAB + " at it), then" + N + FIRE + " swings it through the dummy.",
    "t3_stab": "A point that sticks in stays there:" + N + "force-grab it (" + GRAB + ") to pull it out.",
    "t3_reverse": K("vr_flat_key_ammo") + " turns the dagger point down," + N + "for stabbing down.",
    "t3_axe": "Throw the axe at the target: hold " + THROW + N + "and let go. " + GRAB + " pulls it back out.",
    "t3_bash": "Press " + K("vr_flat_key_shove") + " to shove:" + N + "push it off the bridge!",
    "t3_disarm": "It holds an axe: shove it off" + N + "the bridge, or beat it.",
    "t3_bat": "Swing your weapon (" + FIRE + ") or punch" + N + "(" + PUNCH + ") as the spike comes: it flies back.",
    "t3_catch": "A grenade! Get clear" + N + "before it bursts.",
    "t3_rope": "Jump into the rope, swing it with" + N + K("+moveleft") + " " + K("+moveright") + ", then " + JUMP +
               " to let go.",
    "t3_armor": "Walk over the armour" + N + "to put it on.",
    "t3_bullettime": "Too many at once? Press" + N + K("vr_flat_key_bullettime") + ": bullet time.",
    "t1_menu": "The menu: press " + K("togglemenu") + ".",
}

FLAT_BANNERS = {
    "LESSON 1: MOVING": ["LESSON 1: MOVING", "", "MOVE: " + K("+forward") + " " + K("+moveleft") + " " + K("+back") +
                         " " + K("+moveright") + ".", "TURN: the mouse.", "", "Follow the yellow arrows.", "",
                         "To run, hold " + K("+speed") + "."],
    "LESSON 2: BUTTONS": ["LESSON 2: BUTTONS", "", "Push the button beside the door.", "Walk into it, or touch it",
                          "with what you hold."],
    "FORCE GRAB: TRY IT HERE": ["FORCE GRAB: TRY IT HERE", "", "Look at a rock on the near table", "and press " + GRAB +
                                ":", "it flies to you.", "", "The far table needs some steps.", "",
                                "DROP: " + DROP + " lets go of it."],
    "LESSON 3: JUMPING AND CLIMBING": ["LESSON 3: JUMPING AND CLIMBING", "", "JUMP: press " + JUMP + ".",
                                       "Jump the low barriers."],
    "MANTLE: {btn:grip}grip the fence's top,": ["MANTLE: jump at the fence, keep", "the jump held and look up a",
                                                "little: up and over you go.", "Try its three heights."],
    "CLIMB: {btn:grip}grip a rung or a": ["CLIMB: walk into the rungs: forward", "climbs, back climbs down.",
                                          "At the top you climb onto it."],
    "TOO HIGH TO REACH?": ["TOO HIGH TO REACH?", "Jump, hold " + JUMP + " and look", "up: you pull yourself up."],
    "LESSON 4: SWIMMING": ["LESSON 4: SWIMMING", "", "Dive in, swim down into the passage,",
                           "round the corner and up into the next room.", "", "Swim where you look;",
                           JUMP + " held swims up."],
    "LESSON 5: HEALING": ["LESSON 5: HEALING", "", "The fall hurt you.", "Health kits mend you:",
                          "walk over one to use it.", "", "The kits are on the table", "behind you."],
    "GRAB: close your hand round it.": ["FORCE GRAB: point at something far", "and press " + GRAB + ": it flies to you.",
                                        "A kit or a box is taken at once.", "",
                                        "DROP: " + DROP + " lets go of what you hold."],
    "LESSON 6: MELEE": ["LESSON 6: MELEE", "", "Punch the crate until it breaks:", PUNCH + ", or " + FIRE,
                        "with empty hands."],
    "LESSON 7: FIGHT": ["LESSON 7: FIGHT", "", "WARNING: AN ENEMY IS COMING!", "Fight it with your fists:",
                        PUNCH + " or " + FIRE + " punches.", "", "Once it is dead, take its rifle",
                        "and shoot the three targets to go on."],
    "GET PHYSICAL": ["GET PHYSICAL", "", "SHOVE: " + K("vr_flat_key_shove") + " staggers it.",
                     "KICK: " + K("vr_flat_key_kick") + ".", "Look down at a fallen enemy", "and kick: a stomp.", "",
                     "Grabbing an enemy by hand", "needs a headset."],
    "PARRY": ["PARRY", "", "With one melee weapon in hand,", "hold " + AIMKEY + " to guard.",
              "A blocked blow staggers the enemy.", "", "Strike back within a second:", "a counter, 1.75x the damage."],
    "LESSON 8: WEAPONS": ["LESSON 8: WEAPONS", "", "Take the shotgun from the bench:", "press " + GRAB + " at it.",
                          "Reload with " + K("vr_flat_key_reload") + ".", "Destroy every target to go on."],
    "HOLSTERS: let go of a gun at your hip": ["HOLSTERS: " + K("vr_flat_key_holster_right") + " puts the gun away,",
                                              K("vr_flat_key_cycle_right") + " draws the next one;",
                                              K("vr_flat_key_holster_menu") + " held: the holster menu."],
    "TWO HANDS: {btn:grip_l}grip the gun's front with": ["TWO HANDS: your free hand steadies", "the gun by itself.",
                                             "AIM: hold " + AIMKEY + " for the sights."],
    "LESSON 9: DARKNESS": ["LESSON 9: DARKNESS", "", "Your flashlight is at your temple:",
                           K("vr_flat_key_flashlight") + " switches it on or off."],
    "LESSON 10: THROWING": ["LESSON 10: THROWING", "", "Go left: the grenades' table,", "then the button behind the bars.",
                            "It is out of reach: throw a rock", "or a brick at it: " + GRAB + " to take",
                            "one, hold " + THROW + ", let go."],
    "GRENADES": ["GRENADES", "With rockets in your pack, press " + K("vr_flat_key_grenade") + ":",
                 "a grenade in a free hand. " + FIRE + " arms it;", "hold to wind up, let go to throw."],
    "LESSON 11: FIRE": ["LESSON 11: FIRE", "", "Take a torch off the wall:", "press " + GRAB + " at it.",
                        "Set the crates alight and watch it spread.", "Enemies burn too. So do you: careful!"],
    "LESSON 12: BLADES": ["LESSON 12: BLADES", "", "Take a blade: " + GRAB + " at it.", FIRE + " swings: the edge cuts,",
                          "the point sticks in.", "", K("vr_flat_key_ammo") + ": the dagger point down.", "",
                          "THROW: hold " + THROW + ", let go.", "Throw an axe into the target to go on."],
    "BAYONETS": ["BAYONETS", "", "Hold a gun and a bayonet (or a dagger),", "one in each hand, and press " +
                 K("vr_flat_key_attach") + ":", "it goes on the gun. Daggers go on the shotguns.", "",
                 "Stab with it (" + PUNCH + "): it sticks in,", "and the gun still fires.", "",
                 "TAKE IT OFF: your other hand empty,", "press " + K("vr_flat_key_attach") + "."],
    "LESSON 13: BASH AND BAT": ["LESSON 13: BASH AND BAT", "", "SHOVE: " + K("vr_flat_key_shove") +
                                " pushes an open hand out.", "Shove the enemy off the bridge!", "",
                                "BAT: press for a spike, swing through it.", "Press for a grenade: get clear!"],
    "LESSON 14: ROPES": ["LESSON 14: ROPES", "", "Walk or jump into the rope: you hang on.",
                         "Forward climbs, back slides down.", "The strafe keys swing it higher;",
                         JUMP + " lets go: you fly across.", "", "Fall in? The ladder brings you back up."],
    "ARMOUR": ["ARMOUR", "", "Walk over it to put it on.", "(Only if it beats what you wear.)"],
    "BULLET TIME": ["BULLET TIME", "", "Press " + K("vr_flat_key_bullettime") + ":", "time slows down.",
                    "Press it again to stop it.", "It runs down: damaging", "enemies recharges it."],
}
_flat_used = set()

# An entity's value is at most 1023 characters to the engine (com_token): both wordings together stay under it.
MAX_TEXT = 1000


def with_flat(text, flat):
    """`text` with its flat wording (vr_msgtokens.hpp's "{flat}")."""
    if flat is None:
        return text
    out = text + "{flat}" + flat
    assert len(out) <= MAX_TEXT, "too long for an entity's value (%d): %s" % (len(out), text[:40])
    return out


# The world menu panels the tutorial may have: the engine draws each in a menu instance of its own and has 12
# (Quake/vr/vr_menu.hpp menu::worldInstances; more are left out); the world UI tests add one here (vr_worldui.cpp
# testPanel). tutbinds: it has 8 (Turning, Moving, the two keys panels, Controller Bindings, the pool's, the range's, the
# darkness lesson's), vrmantle a ninth (room 3's Mantling), gripgrab a tenth: at most 11, so the tests' panel still fits; raise
# worldInstances before going past that.
WORLDUI_MAX_PANELS = 11


def check_worldui_panels():
    n = sum(1 for k, _ in ENTS + LATE if k.get("classname") == "func_vr_worldui")
    assert n <= WORLDUI_MAX_PANELS, ("%d func_vr_worldui panels: the engine has %d world menu instances "
                                     "(vr_menu.hpp menu::worldInstances, one kept for the tests' panel); raise it first" % (n, WORLDUI_MAX_PANELS + 1))


def check_flat_wording():
    """Every flat wording used (a renamed tip or a retitled board would leave its wording behind)."""
    unused = (set(FLAT_TIPS) | set(FLAT_BANNERS)) - _flat_used
    assert not unused, "flat wording for no tip or board: %s" % sorted(unused)



# tipcut (2026-12-22): the tips that still show: what no board says. The others said it a second time; they stay in the map
# with the OFF flag (32: a save's entities keep their numbers, vr_tips_test shows them). HEADSET_TIPS: the HEADSET flag
# (64), nothing new in them for a flat-screen player.
HEADSET_TIPS = {"t1_menu", "t1_spectator", "t2_wrist", "t2_key"}
SHOWN_TIPS = HEADSET_TIPS | {"t1_crouch", "t2_rifle", "t2_beam", "t3_chainsaw", "t3_kick"}


def tip(name, message, x, y, z, distance=200, target=None, size=None, flags=0, delay=None, trig=None):
    """A map tip (func_vr_tip), shown within `distance` (times TIP_REACH). `trig`: shown only once that targetname is
    fired (QC: its TRIGGERED flag, 8)."""
    if name in FLAT_TIPS:
        _flat_used.add(name)
    k = {"tipname": name, "message": with_flat(message, FLAT_TIPS.get(name)),
         "distance": int(distance * TIP_REACH + 0.5)}
    if name not in SHOWN_TIPS:
        flags |= 32
    elif name in HEADSET_TIPS:
        flags |= 64
    if trig:
        k["targetname"] = trig
        flags |= 8
    if target:
        k["target"] = target
    if size:
        k["tip_size"] = size
    if flags:
        k["spawnflags"] = flags
    if delay is not None:
        k["tip_delay"] = delay
    return ent("func_vr_tip", x, y, z, **k)


BUTTON_TEX = 32      # +0basebtn's size (vrstart_gen.py's button_tex: one copy fitted to the front)
BUTTON_BAND = 4


def button_tex(lo, hi, d, name):
    right = (d[1], -d[0], 0.0)
    corners = [(x, y, z) for x in (lo[0], hi[0]) for y in (lo[1], hi[1]) for z in (lo[2], hi[2])]
    r0, r1 = min(dot(c, right) for c in corners), max(dot(c, right) for c in corners)
    d0, d1 = min(dot(c, d) for c in corners), max(dot(c, d) for c in corners)
    z1 = hi[2]
    w = tsize(name)[0]
    su, sv, sd = (r1 - r0) / w, (hi[2] - lo[2]) / w, (d1 - d0) / BUTTON_BAND

    def off(o, sc):
        return (-o / sc) % w

    def fn(n, c):
        if abs(dot(n, d)) > 0.9:
            return (name, right, DOWN, off(r0, su), off(-z1, sv), su, sv)
        if abs(n[2]) > 0.9:
            return (name, right, d, off(r0, su), off(d0, sd), su, sd)
        return (name, d, DOWN, off(d0, sd), off(-z1, sv), sd, sv)
    return fn


def button(label, command, x, y, z, angle, depth=6, size=18, scale="0.2", target=None, tex=None, **keys):
    """A func_button on a wall: (x, y) the middle of its back on the wall, z its centre, pushed towards `angle` (it
    faces the opposite way). `command`: a console command (buttonEffect 3) or None (it fires `target`)."""
    a = math.radians(angle)
    d = (round(math.cos(a)), round(math.sin(a)), 0.0)
    h = size / 2
    rx, ry = abs(d[1]) * h, abs(d[0]) * h
    fx, fy = x - d[0] * depth, y - d[1] * depth
    lo = (min(x, fx) - rx, min(y, fy) - ry, z - h)
    hi = (max(x, fx) + rx, max(y, fy) + ry, z + h)
    k = {"angle": angle, "wait": "1", "speed": "50", "lip": "4", "sounds": "1"}
    if label:
        k.update({"worldtext": label, "worldtext_halign": "1", "worldtext_scale": scale})
    if command:
        k.update({"buttonEffect": "3", "targetname": command + "\\n"})
    if target:
        k["target"] = target
    k.update(keys)
    b = mapgeom.box(lo[0], lo[1], lo[2], hi[0], hi[1], hi[2], button_tex(lo, hi, d, tex or TX["button"]))
    return bent("func_button", [b], **k)


def setting_button(label, key, x, y, z, angle):
    return button(label, "vr_setup_option " + key, x, y, z, angle, depth=8)


# ---- fittings ----------------------------------------------------------------------------------------------------
def wall_axes(side):
    """For a wall on `side` of a room ('-x' the west wall...): its inward normal and the axis along it."""
    n = {"-x": (1, 0), "+x": (-1, 0), "-y": (0, 1), "+y": (0, -1)}[side]
    return n


RIVET = 16   # the riveted strips' rivet spacing (tech04_3 down, tech04_1 along: one row of rivets each)


def frame_tex(lo, hi, thin, vertical):
    """A door frame member's texturing (the author, 2026-11-30: "the door frames should only have one set of rivets";
    "rivets consistently placed in a single row with the right width"): its front and back (facing the rooms) one
    riveted strip, a jamb's down it (tech04_3, 16 wide: the member's width), the header's along it (tech04_1, 16 high,
    stretched to whole rivet spacings); every other face (the reveal round the opening, its ends, the top) the plain
    strip (tech04_2) laid along the face's long side: the opening's only rivets are the doorway's own, one row."""
    along = 1 - thin
    ax = [(1.0, 0.0, 0.0), (0.0, 1.0, 0.0)]

    def fn(n, c):
        if abs(n[thin]) > 0.5:   # the front or the back
            u = right_of(n)
            corners = [(x, y) for x in (lo[0], hi[0]) for y in (lo[1], hi[1])]
            left = min(p[0] * u[0] + p[1] * u[1] for p in corners)
            width = max(p[0] * u[0] + p[1] * u[1] for p in corners) - left
            if vertical:
                return wall_spec(TX["strip_v"], n, left, hi[2])
            su = width / (RIVET * max(1, round(width / RIVET))) if width > 0 else 1.0
            return wall_spec(TX["lintel"], n, left, hi[2], su, (hi[2] - lo[2]) / tsize(TX["lintel"])[1])
        plain = "tech04_2"
        if abs(n[2]) > 0.5:      # top or underside: the strip along the member
            return spec(plain, ax[along], ax[thin], lo)
        # an end or the reveal's side: the strip up the face
        return spec(plain, DOWN, ax[thin], hi)
    return fn


def door_frame(out, door, sides=("in", "out")):
    """A door frame round a doorway (an Air of kind door): on both faces of the wall, jambs 16 wide from the floor up
    to the header's top and a header 16 high between them (as wide as the opening: its strip one copy across a
    128 doorway), all 8 deep; textured by frame_tex."""
    lo, hi = door.lo, door.hi
    thin = 0 if hi[0] - lo[0] < hi[1] - lo[1] else 1
    along = 1 - thin
    for face in (lo[thin] - 8, hi[thin]):
        def B(a0, a1, z0, z1, vertical):
            l, h = [0, 0, z0], [0, 0, z1]
            l[thin], h[thin] = face, face + 8
            l[along], h[along] = a0, a1
            b = mapgeom.box(l[0], l[1], l[2], h[0], h[1], h[2], frame_tex(tuple(l), tuple(h), thin, vertical))
            out.append(b)
            return b
        B(lo[along] - 16, lo[along], lo[2], hi[2] + 16, True)
        B(hi[along], hi[along] + 16, lo[2], hi[2] + 16, True)
        B(lo[along], hi[along], hi[2], hi[2] + 16, False)


def sliding_door(door, name=None, keys=None, tex=None, wait=-1, speed=100):
    """Two leaves in the middle of the doorway, sliding apart into the wall (func_door; `name`: its targetname, opened
    by what targets it; None: it opens when the player comes near). The door texture (128 square) once across both
    leaves, from the doorway's left edge and top: the leaves part along its middle."""
    lo, hi = door.lo, door.hi
    thin = 0 if hi[0] - lo[0] < hi[1] - lo[1] else 1
    along = 1 - thin
    mid = (lo[thin] + hi[thin]) / 2
    centre = (lo[along] + hi[along]) / 2
    tex = tex or TX["door"]
    for leaf, (a0, a1) in enumerate(((lo[along], centre), (centre, hi[along]))):
        l, h = [0, 0, lo[2]], [0, 0, hi[2]]
        l[thin], h[thin] = mid - 4, mid + 4
        l[along], h[along] = a0, a1

        def fn(n, c, l=tuple(l), h=tuple(h)):
            if abs(n[2]) > 0.5 or abs(n[along]) > 0.5:
                return Box(l, h, TX["lamp_frame"])(n, c)
            u = right_of(n)
            left = min(lo[0] * u[0] + lo[1] * u[1], hi[0] * u[0] + hi[1] * u[1])
            w = tsize(tex)[0]
            return wall_spec(tex, n, left, hi[2], (hi[along] - lo[along]) / w, (hi[2] - lo[2]) / tsize(tex)[1])
        b = mapgeom.box(l[0], l[1], l[2], h[0], h[1], h[2], fn)
        # the leaves move apart along the wall: the far one towards +along, the near one the other way
        ang = (0 if along == 0 else 90) if leaf == 1 else (180 if along == 0 else 270)
        k = {"angle": ang, "speed": speed, "wait": wait, "lip": 4, "sounds": 3}
        if name:
            k["targetname"] = name
        if keys:
            k.update(keys)
        bent("func_door", [b], **k)


def ceiling_lamp(out, x, y, zc, w=64, d=32, value=200, color=WHITE, dark=False):
    """A flat lamp under a ceiling at zc: a frame and a glowing panel, a light below."""
    if any(sx0 - 40 < x < sx1 + 40 and sy0 - 24 < y < sy1 + 24 for sx0, sy0, sx1, sy1 in SKYLIGHTS):
        return  # (a skylight there)
    dbox(out, (x - w / 2 - 4, y - d / 2 - 4, zc - 4), (x + w / 2 + 4, y + d / 2 + 4, zc), TX["lamp_frame"])
    dbox(out, (x - w / 2, y - d / 2, zc - 6), (x + w / 2, y + d / 2, zc - 4),
         {"bottom": TX["lamp"], "side": TX["lamp_frame"], "top": TX["lamp_frame"]}, fit=("bottom",))
    if not dark:
        light(x, y, zc - 24, value, color, wait="0.55")   # (a slower falloff: the floor 200 below well lit)


def wall_lamp(out, side, x, y, z, value=150, color=WHITE):
    """A small round lamp on a wall (side: the wall's side of the room; (x, y) on the wall's face)."""
    n = wall_axes(side)
    if n[0]:
        dbox(out, (x if n[0] > 0 else x - 4, y - 8, z - 8), (x + 4 if n[0] > 0 else x, y + 8, z + 8),
             {"+x": TX["lampwall"], "-x": TX["lampwall"], "side": TX["lamp_frame"], "top": TX["lamp_frame"],
              "bottom": TX["lamp_frame"]}, fit=("+x", "-x"))
    else:
        dbox(out, (x - 8, y if n[1] > 0 else y - 4, z - 8), (x + 8, y + 4 if n[1] > 0 else y, z + 8),
             {"+y": TX["lampwall"], "-y": TX["lampwall"], "side": TX["lamp_frame"], "top": TX["lamp_frame"],
              "bottom": TX["lamp_frame"]}, fit=("+y", "-y"))
    WALL_LAMPS.append(((x - 8 if not n[0] else x - 4, y - 8 if n[0] else y - 4, z - 8),
                       (x + 8 if not n[0] else x + 4, y + 8 if n[0] else y + 4, z + 8)))
    light(x + n[0] * 16, y + n[1] * 16, z, value, color, wait="0.8")


def pipe_run(out, p, q, r=4, brackets=96):
    """A pipe from p to q (horizontal), with brackets back to the wall every `brackets` units."""
    out.append(cylinder(p, q, r, 8, mapgeom.Tex(TX["pipe"], mode="grain", axis=norm(sub(q, p)), scale=0.5)))


def floor_arrow(x, y, z, yaw, size=48):
    """A painted arrow on the floor at (x, y, z) pointing `yaw` degrees (0 east, 90 north): a 1-unit sheet
    (func_detail_illusionary) the arrow texture fitted to its top, its other faces skip."""
    h = size / 2
    ux, uy = round(math.cos(math.radians(yaw)), 6), round(math.sin(math.radians(yaw)), 6)
    name = TX["arrow"]
    w = tsize(name)[0]
    # the texture's top (minus V) towards the arrow's way: V = -(ux, uy); U = (uy, -ux) (right, seen from above)
    u = (uy, -ux, 0.0)
    v = (-ux, -uy, 0.0)
    org = (x - u[0] * h - v[0] * h, y - u[1] * h - v[1] * h, 0.0)

    def fn(n, c):
        if n[2] > 0.5:
            return spec(name, u, v, org, size / w)
        return mapgeom.Tex(TX["skip"]).spec(n, c)
    if abs(ux) < 1e-6 or abs(uy) < 1e-6:
        ILLUSION.append(mapgeom.box(x - h, y - h, z, x + h, y + h, z + 1, fn))
        return
    # turned: the sheet turned with the arrow (an axis-aligned square round a turned arrow showed the copies next to it
    # in its corners), half a unit inside the texture's copy (its corners on the 1/8 grid)
    k = h - 0.5
    corners = [(x + su * k * u[0] + sv * k * v[0], y + su * k * u[1] + sv * k * v[1]) for su in (-1, 1) for sv in (-1, 1)]
    ILLUSION.append(mapgeom.hull([(cx, cy, zz) for cx, cy in corners for zz in (z, z + 1)], fn))


def wall_arrow(side, x, y, z, yaw_dir, size=48):
    """A painted arrow on a wall (side as wall_lamp: the room's side the wall is on; (x, y) on its face), pointing
    'left', 'right' (seen facing the wall), 'up' or 'down'."""
    n = wall_axes(side)
    h = size / 2
    name = TX["arrow"]
    w = tsize(name)[0]
    nn = (float(n[0]), float(n[1]), 0.0)
    r = right_of(nn)
    ways = {"up": ((r[0], r[1], 0.0), DOWN), "down": ((-r[0], -r[1], 0.0), (0.0, 0.0, 1.0)),
            "right": ((0.0, 0.0, -1.0), (-r[0], -r[1], 0.0)), "left": ((0.0, 0.0, 1.0), (r[0], r[1], 0.0))}
    u, v = ways[yaw_dir]
    org = (x - r[0] * h, y - r[1] * h, z + h)
    # texel 0 at the sheet's top-left (seen facing it) for 'up'; the other ways turn about the middle
    cx, cy, cz = x, y, z
    org = (cx - u[0] * h - v[0] * h, cy - u[1] * h - v[1] * h, cz - u[2] * h - v[2] * h)

    def fn(nf, c):
        if dot(nf, nn) > 0.5:
            return spec(name, u, v, org, size / w)
        return mapgeom.Tex(TX["skip"]).spec(nf, c)
    if n[0]:
        x0 = x if n[0] > 0 else x - 1
        ILLUSION.append(mapgeom.box(x0, y - h, z - h, x0 + 1, y + h, z + h, fn))
    else:
        y0 = y if n[1] > 0 else y - 1
        ILLUSION.append(mapgeom.box(x - h, y0, z - h, x + h, y0 + 1, z + h, fn))


def hazard_edge(out, lo, hi):
    dbox(out, lo, hi, TX["hazard"])


def hazard_lip(out, lo, hi, side, h=8, d=16):
    """A structural block lo..hi (SOLIDS) whose top edge on `side` ("-x", "+x", "-y", "+y": the face climbed) is a cap of
    hazard stripes `h` high and `d` deep over the top, flush with that face: the lip to mantle onto marked, nothing
    standing out of the face for a head to catch under (the author, 2026-11-26: room 3's jump wall's strip, 2 out of the
    wall, was jumped into from below by a player hugging the wall)."""
    ax = 0 if side[1] == "x" else 1
    neg = side[0] == "-"
    cap_lo, cap_hi = list(lo), list(hi)
    cap_lo[2] = hi[2] - h
    rest_lo, rest_hi = list(lo), list(hi)     # the block behind the cap, its full height
    if neg:
        cap_hi[ax] = rest_lo[ax] = lo[ax] + d
    else:
        cap_lo[ax] = rest_hi[ax] = hi[ax] - d
    under_lo, under_hi = list(cap_lo), list(cap_hi)   # the block under the cap
    under_lo[2], under_hi[2] = lo[2], hi[2] - h
    SOLIDS.append((tuple(rest_lo), tuple(rest_hi)))
    SOLIDS.append((tuple(under_lo), tuple(under_hi)))
    dbox(out, tuple(cap_lo), tuple(cap_hi), TX["hazard"])


def railing(out, p, q, z, h=40, every=64, post=3):
    """A steel railing from p to q (2D) on the floor at z: posts every `every` units, a top rail and a mid rail."""
    L = math.hypot(q[0] - p[0], q[1] - p[1])
    n = max(1, int(round(L / every)))
    tex = TX["rail_post"]
    for i in range(n + 1):
        t = i / n
        x, y = p[0] + (q[0] - p[0]) * t, p[1] + (q[1] - p[1]) * t
        dbox(out, (x - post / 2, y - post / 2, z), (x + post / 2, y + post / 2, z + h), tex)
    for zz in (z + h - 3, z + h / 2):
        out.append(beam((p[0], p[1], zz + 1.5), (q[0], q[1], zz + 1.5), 3, 3, tex))


# ---------------------------------------------------------------------------------------------------------------------
# The rooms
#
# Each build_roomN() makes its air (room(), doorway(), ...), its fittings (into its TrenchBroom group) and its
# entities. Coordinates: rooms on the 16 grid, their sizes multiples of 128 (the panels), doorways 128 wide on the
# panels' grid; upper floors at z 0 (rooms 1-3) and 240 (rooms 3's top, 4), the lower floor at z -144 (rooms 5-12).
LOW = -144      # the lower floor
ITEM_RESTS = 8192   # an item's spawnflag: it rests on its table, not vr_item_float_height over it (the author, 2026-11-30: the guns floated ~26 over the tables)
UP = 256        # room 4's floor (room 3's top: the jump wall, 112 over the ladder block)


def room(name, x0, y0, x1, y1, z, top, style, **kw):
    a = air(name, (x0, y0, z), (x1, y1, top), style=style, **kw)
    a.trim = True   # its corner columns and crown moulding (room_trims)
    return a


SKYLIGHTS = []   # (x0, y0, x1, y1): no ceiling lamp under them (ceiling_lamp)


def skylight(x0, y0, x1, y1, ztop, depth=64):
    """A light well in a ceiling at ztop: a shaft `depth` high open to the sky, its sides plain metal, a frame round
    its mouth. The sun comes down it."""
    air("skylight_%d_%d" % (x0, y0), (x0, y0, ztop), (x1, y1, ztop + depth),
        style=Style(TX["floor2"], None, [(0, None, TX["upper"])], sky=True))
    SKYLIGHTS.append((x0, y0, x1, y1))
    out = group("skylight_%d_%d" % (x0, y0))
    fr = {"side": TX["lamp_frame"], "bottom": TX["lamp_frame"], "top": TX["lamp_frame"]}
    dbox(out, (x0 - 8, y0 - 8, ztop - 4), (x1 + 8, y0, ztop), fr)
    dbox(out, (x0 - 8, y1, ztop - 4), (x1 + 8, y1 + 8, ztop), fr)
    dbox(out, (x0 - 8, y0, ztop - 4), (x0, y1, ztop), fr)
    dbox(out, (x1, y0, ztop - 4), (x1 + 8, y1, ztop), fr)
    # cross bars over the opening (a grille: daylight through it, nothing falls in)
    for x in range(x0 + 32, x1, 32):
        dbox(out, (x - 2, y0, ztop + 8), (x + 2, y1, ztop + 12), TX["rail_post"])


def room_trims():
    """Every room's corner columns (16 square, floor to ceiling: the riveted strip) and its crown moulding (8 by 8
    along the walls at the ceiling; a courtyard's: a cornice 16 high under its top), all detail; none where a
    doorway, window or alcove meets them."""
    out = group("trims")
    doors = [(a.lo, a.hi) for a in AIRS if a.kind == "door"]
    others = [(a.lo, a.hi) for a in AIRS if a.kind != "door"]

    def clear(lo, hi, room):
        g = ((lo[0] - 1, lo[1] - 1, lo[2] - 1), (hi[0] + 1, hi[1] + 1, hi[2] + 1))
        if any(overlaps(g, d) for d in doors):
            return False
        # (not into another air box but its own: an alcove, a pool, a skylight beside it)
        return not any(overlaps((lo, hi), o) for o in others if o != (room.lo, room.hi))

    col = {"side": TX["strip_v"], "top": TX["lamp_frame"], "bottom": TX["lamp_frame"]}
    for a in AIRS:
        if a.kind != "room" or not getattr(a, "trim", False):
            continue
        (x0, y0, z0), (x1, y1, z1) = a.lo, a.hi
        for (cx, cy) in ((x0, y0), (x1 - 16, y0), (x0, y1 - 16), (x1 - 16, y1 - 16)):
            lo, hi = (cx, cy, z0), (cx + 16, cy + 16, z1)
            if clear(lo, hi, a):
                dbox(out, lo, hi, col)
        if a.style.sky:
            zc0, zc1, d = z1 - 48, z1 - 32, 8
        else:
            zc0, zc1, d = z1 - 8, z1, 8
        crown = {"side": TX["lamp_frame"], "top": TX["lamp_frame"], "bottom": TX["lamp_frame"]}
        for lo, hi in (((x0 + 16, y0, zc0), (x1 - 16, y0 + d, zc1)), ((x0 + 16, y1 - d, zc0), (x1 - 16, y1, zc1)),
                       ((x0, y0 + 16, zc0), (x0 + d, y1 - 16, zc1)), ((x1 - d, y0 + 16, zc0), (x1, y1 - 16, zc1))):
            if clear(lo, hi, a):
                dbox(out, lo, hi, crown)
        # services under an indoor room's ceiling: a pipe along each long wall on brackets, wall vents at the ends
        if not a.style.sky and z1 - z0 >= 192:
            long_x = (x1 - x0) >= (y1 - y0)
            pz = z1 - 30
            for side in (0, 1):
                if long_x:
                    wy = y0 if side == 0 else y1
                    py = wy + (10 if side == 0 else -10)
                    plo, phi = (x0 + 24, min(wy, py) - 6, pz - 6), (x1 - 24, max(wy, py) + 6, pz + 6)
                    if clear(plo, phi, a):
                        out.append(cylinder((x0 + 24, py, pz), (x1 - 24, py, pz), 4, 8, TX["pipe"]))
                        for bx in range(x0 + 64, x1 - 32, 128):
                            dbox(out, (bx - 2, min(wy, py), pz - 2), (bx + 2, max(wy, py), pz + 2), TX["rail_post"])
                else:
                    wx = x0 if side == 0 else x1
                    px = wx + (10 if side == 0 else -10)
                    plo, phi = (min(wx, px) - 6, y0 + 24, pz - 6), (max(wx, px) + 6, y1 - 24, pz + 6)
                    if clear(plo, phi, a):
                        out.append(cylinder((px, y0 + 24, pz), (px, y1 - 24, pz), 4, 8, TX["pipe"]))
                        for by in range(y0 + 64, y1 - 32, 128):
                            dbox(out, (min(wx, px), by - 2, pz - 2), (max(wx, px), by + 2, pz + 2), TX["rail_post"])
            # a vent in the middle of each short wall, under the pipes
            vz0, vz1 = z1 - 72, z1 - 48
            for side in (0, 1):
                if long_x:
                    vx = x0 if side == 0 else x1
                    cy = (y0 + y1) // 2
                    lo = (vx if side == 0 else vx - 2, cy - 24, vz0)
                    hi = (vx + 2 if side == 0 else vx, cy + 24, vz1)
                else:
                    vy = y0 if side == 0 else y1
                    cx = (x0 + x1) // 2
                    lo = (cx - 24, vy if side == 0 else vy - 2, vz0)
                    hi = (cx + 24, vy + 2 if side == 0 else vy, vz1)
                if clear(lo, hi, a):
                    dbox(out, lo, hi, {"side": TX["vent"], "top": TX["lamp_frame"], "bottom": TX["lamp_frame"]},
                         fit=("+x", "-x", "+y", "-y"))
        # a courtyard's daylight in its shade: the sky's light off the walls, soft fill lights high over the yard (the
        # sky dome alone left the shaded walls near black under the ambient occlusion)
        if a.style.sky:
            # (at least one row: room 3's narrow yard keeps its three)
            for fx in list(range(x0 + 192, x1 - 96, 384)) or [(x0 + x1) // 2]:
                for fy in list(range(y0 + 192, y1 - 96, 384)) or [(y0 + y1) // 2]:
                    lx, ly = FILL_MOVED.get((fx, fy), (fx, fy))
                    light(lx, ly, z1 - 96, 160, "0.85 0.9 1", wait="0.3", _dirt="-1", _shadow="0")
        # a courtyard's windows: rows of daylit panes in its walls (the base's offices round the yard), on the panels'
        # grid, none over a doorway or another room's opening
        for wz in getattr(a, "windows", ()):
            zl, zh = z0 + wz, z0 + wz + 48
            for along in range(128, 100000, 128):
                for side in ("-y", "+y", "-x", "+x"):
                    if side in ("-y", "+y"):
                        if x0 + along + 56 > x1 - 64:
                            continue
                        cx = x0 + along
                        yy = y0 if side == "-y" else y1
                        s = 1 if side == "-y" else -1
                        lo = (cx - 28, min(yy, yy + 3 * s), zl - 4)
                        hi = (cx + 28, max(yy, yy + 3 * s), zh + 4)
                        glass_lo, glass_hi = (cx - 24, min(yy, yy + 4 * s), zl), (cx + 24, max(yy, yy + 4 * s), zh)
                    else:
                        if y0 + along + 56 > y1 - 64:
                            continue
                        cy = y0 + along
                        xx = x0 if side == "-x" else x1
                        s = 1 if side == "-x" else -1
                        lo = (min(xx, xx + 3 * s), cy - 28, zl - 4)
                        hi = (max(xx, xx + 3 * s), cy + 28, zh + 4)
                        glass_lo, glass_hi = (min(xx, xx + 4 * s), cy - 24, zl), (max(xx, xx + 4 * s), cy + 24, zh)
                    probe = ((lo[0] - 8, lo[1] - 8, lo[2] - 8), (hi[0] + 8, hi[1] + 8, hi[2] + 8))
                    if not clear(probe[0], probe[1], a) or any(overlaps((lo, hi), s_) for s_ in SOLIDS):
                        continue
                    dbox(out, lo, hi, TX["lamp_frame"])
                    WINDOWS.append((lo, hi))
                    face = {"+x": TX["window"], "-x": TX["window"], "+y": TX["window"], "-y": TX["window"],
                            "top": TX["lamp_frame"], "bottom": TX["lamp_frame"]}
                    dbox(out, glass_lo, glass_hi, face, fit=("+x", "-x", "+y", "-y"))
                    WINDOW_PARTS.extend([(lo, hi), (glass_lo, glass_hi)])


def doorway(name, x0, y0, x1, y1, z, out, h=128, frames=True):
    d = door_air(name, (x0, y0, z), (x1, y1, z + h))
    if frames:
        door_frame(out, d)
    return d


def lamp_grid(out, x0, y0, x1, y1, zc, nx, ny, value=200, **kw):
    for i in range(nx):
        for j in range(ny):
            ceiling_lamp(out, x0 + (i + 0.5) * (x1 - x0) / nx, y0 + (j + 0.5) * (y1 - y0) / ny, zc, value=value, **kw)


def arrows(points, z, size=48):
    """Floor arrows along a path of (x, y) points, each pointing to the next."""
    for (x, y), (x2, y2) in zip(points, points[1:]):
        floor_arrow(x, y, z, math.degrees(math.atan2(y2 - y, x2 - x)), size)


def checkpoint(name, x, y, z, angle, distance=96):
    """Where the player comes back after dying (QC info_vr_checkpoint: taken when he comes within `distance`)."""
    ent("info_vr_checkpoint", x, y, z + 24, angle=angle, distance=distance, targetname=name)


def restock(contents, x, y, z, count=1, wait=4, distance=96, **keys):
    """A QC func_vr_restock: puts a new `contents` (a classname) here when fewer than `count` are within `distance`."""
    return ent("func_vr_restock", x, y, z, contents=contents, count=count, wait=wait, distance=distance, **keys)


def trigger(name, lo, hi, cls="trigger_once", **keys):
    tex = mapgeom.Tex(TX["trigger"])
    return bent(cls, [mapgeom.box(lo[0], lo[1], lo[2], hi[0], hi[1], hi[2], tex)], **keys)


def table(out, x0, y0, x1, y1, z, h=32, top=None):
    """A steel table: a top 4 thick and four legs."""
    top = top or TX["floor2"]
    dbox(out, (x0, y0, z + h - 4), (x1, y1, z + h), {"top": top, "side": TX["lamp_frame"], "bottom": TX["lamp_frame"]})
    for x in (x0 + 2, x1 - 6):
        for y in (y0 + 2, y1 - 6):
            dbox(out, (x, y, z), (x + 4, y + 4, z + h - 4), TX["lamp_frame"])


# ---- Room 1: locomotion and turning. A plain room (nothing to touch), a board, arrows to a bending hall.
def build_room1():
    out = group("room1")
    room("room1", 0, 0, 640, 512, 0, 224, bands(TX["panel"]))
    d = doorway("room1_exit", 640, 192, 656, 320, 0, out)
    lamp_grid(out, 0, 0, 640, 512, 224, 3, 2)
    ent("info_player_start", 96, 256, 24, angle=0)
    checkpoint("cp1", 96, 256, 0, 0)
    # (the welcome is the view's text now: target_vr_message, WELCOME; the author's wording, 2026-10-10)
    banner(N.join(["LESSON 1: MOVING", "", "MOVE: {btn:stick_l}left thumbstick.", "TURN: {btn:stick_r}right thumbstick.",
                   "Or simply turn your head and body.", "", "Follow the yellow arrows.", "",
                   "To run, hold the {btn:click_l}left thumbstick down."]), 634, 256, 180, 180, "0.72")
    # (over the way out, straight ahead of the start; at 0.32 beside the door it was too small to read on a flat
    # screen: the author, 2026-12-06)
    arrows([(176, 256), (272, 256), (368, 256), (464, 256), (560, 256), (650, 256)], 0)
    tip("t2_move", "Push the {btn:stick_l}left stick to walk." + N + "Push the {btn:stick_r}right stick sideways to turn.", 220, 256, 60, 220)
    return d


# ---- The bending hall: east from room 1, a curve north, a curve east, into room 2's vestibule.
def build_bend():
    st = bands(TX["panel3"])
    # Each side's wall is one run (the author, 2026-11-30: "misaligned textures and visible texture seams in the first
    # hallway ... some textures repeat a bit too early"): its panels, skirting and rail carried on from the hall's
    # start through the straights and both curves (the left wall: the first curve's inner, the second's outer; the
    # right: the other way round), stretched a little so the run holds whole panels (no half panel at a join).
    a_in, a_out = arc_len(128, -90, 0), arc_len(256, -90, 0)
    total = 3 * 64 + a_in + a_out
    su = total / (round(total / 128) * 128)
    flat_org = (656, 320)   # (the straights' floor and ceiling texture origin, mod 64: the curves take it)
    a = air("bend_a", (656, 192, 0), (720, 320, 160), style=st, open=("+x",))
    a.runs = {(0, -1): ((656, 320), 0, 1, su), (0, 1): ((656, 192), 0, -1, su)}
    arc_hall(720, 448, 128, 256, -90, 0, 0, 160, st, run={"in": (64, su), "out": (64, su)}, flat_org=flat_org)
    b = air("bend_b", (848, 448, 0), (976, 512, 160), style=st, open=("-y", "+y"))
    b.runs = {(1, 0): ((848, 448), 64 + a_in, 1, su), (-1, 0): ((976, 448), 64 + a_out, -1, su)}
    arc_hall(1104, 512, 128, 256, 180, 90, 0, 160, st, run={"out": (128 + a_in, su), "in": (128 + a_out, su)},
             flat_org=flat_org)
    c = air("bend_c", (1104, 640, 0), (1168, 768, 160), style=st, open=("-x",))
    c.runs = {(0, -1): ((1104, 768), 128 + a_in + a_out, 1, su), (0, 1): ((1104, 640), 128 + a_out + a_in, -1, su)}
    out = group("bend")
    pts = [(688, 256)] + [arc_point(720, 448, 192, a) for a in (-75, -45, -15)] + [(912, 480)] + \
          [arc_point(1104, 512, 192, a) for a in (165, 135, 105)] + [(1136, 704), (1180, 704)]
    arrows(pts, 0, 40)
    for (x, y) in ((688, 256), (912, 480), (1136, 704)):
        ceiling_lamp(out, x, y, 160, 32, 32, 200)
    for a, (cx, cy) in ((-45, (720, 448)), (135, (1104, 512))):
        px, py = arc_point(cx, cy, 192, a)
        light(px, py, 130, 200)
    tip("t2_turn", "The hall bends: turn with the {btn:stick_r}right stick" + N + "(or turn your body) to follow it.",
        700, 256, 60, 160)


# The settings room's old south-wall menu panel (removed 2026-11-30; the world UI tests' own copy of it, vr_worldui.cpp
# testPanel, keeps these): its page, the part shown (menu coordinates) and its size.
WORLDUI_PAGE = "Locomotion"
WORLDUI_CLIP = "-40 -44 350 46"
WORLDUI_WIDTH = 96
WORLDUI_Z = 60
# The settings' two panels (the old setting buttons' wall): their pages, each one's width, the gap and their middles' height.
WORLDUI_TURNING = "Turning and Looking"
WORLDUI_MOVING = "Moving"
WORLDUI_PAIR_WIDTH = 104
WORLDUI_PAIR_GAP = 16
WORLDUI_PAIR_Z = 64
WORLDUI_PAIR_X = 1600   # (tutbinds: the pair's middle, left of the wall's; the keys on the rest of it)
# The keys' wall (tutbinds): a flat screen's two keys panels (vr_menu_pages.inc pageTutorialKeysMoving / _Hands, the
# keyboard and mouse's session) or, a controller in use, the Controller Bindings screen (vr_bindsetup.cpp worldDraw) in
# their place; their middle across, each keys panel's width, the screen's, their middles' height (their own titles and hints
# say what to do: no board over them).
WORLDUI_KEYS_MOVING = "Keys: Moving and Fighting"
WORLDUI_KEYS_HANDS = "Keys: Hands and More"
WORLDUI_BINDINGS = "Controller Bindings"
WORLDUI_KEYS_X = 1904
WORLDUI_KEYS_WIDTH = 140
WORLDUI_BINDINGS_WIDTH = 320
WORLDUI_KEYS_Z = 112
WORLDUI_KEYS_MENUHEIGHT = 360  # (its page laid out taller: every row shown, none scrolled out)
# The pool's, the firing range's and the darkness lesson's panels (tutpanels; his VR notes 2026-11-30 16:46, 16:51, 16:51):
# bespoke pages (vr_menu_pages.inc pageTutorialSwimming / _Weapons / _Flashlight), each mode's own rows, fitted.
WORLDUI_SWIM = "Swimming Style"
WORLDUI_MANTLE = "Mantling"   # (vrmantle: room 3's, vr_menu_pages.inc pageTutorialMantling)
WORLDUI_WEAPONS = "Weapon Settings"
WORLDUI_TORCH = "Flashlight and Darkness"
WORLDUI_PANEL_WIDTH = 112
# The force grab's corner in the settings room (gripgrab, his note vrstart_2026-12-20_04-03-08: "on the right side of the
# room that currently has nothing ... the force grab settings there in a separate screen and have a table with a bunch of
# rocks or bricks ... and explain how the force grab works again"): a panel (vr_menu_pages.inc pageTutorialForceGrab) on
# the south wall, its board beside it and two tables east of it, the first 7 m from where the panel is used (in reach as
# made, on a flat screen too: 7.5 m there), the second 15 m (more leniency, or some steps). Off the way through (the
# arrows' line, y 704), and clear of the tests' panel (1776 385: vr_worldui.cpp testPanel).
WORLDUI_FORCEGRAB = "Force Grab Practice"
FG_PANEL_X = 1660
FG_BOARD_X = 1536
# (x0 y0 x1 y1, what is on it; the far one beside the near one as seen from the panel, not behind it)
FG_TABLES = ((1824, 396, 1864, 540, ("vr_rock1", "vr_brick1", "vr_rock3", "vr_brick2")),
             (2040, 544, 2076, 612, ("vr_rock5", "vr_brick1")))
FG_LAMP = 275   # (the near table's middle at the bake's most, about 1.9 times the grid's light alone; its dim end 2.6)


# ---- Room 2: buttons. A vestibule (a closed door, a button beside it), then the settings room.
def build_room2():
    out = group("room2")
    room("room2a", 1184, 512, 1440, 896, 0, 224, bands(TX["panel2"]))
    doorway("room2a_in", 1168, 640, 1184, 768, 0, out)
    d = doorway("room2_door", 1440, 640, 1456, 768, 0, out)
    sliding_door(d, "r2_door")
    checkpoint("cp2", 1232, 704, 0, 0)
    button("PUSH", None, 1440, 592, 56, 0, target="r2_door", size=20, wait="-1")
    lamp_grid(out, 1184, 512, 1440, 896, 224, 1, 3)
    banner(N.join(["LESSON 2: BUTTONS", "", "Push the button beside the door.", "Your hand, anything you hold, your body",
                   "or something you throw presses a button."]), 1432, 704, 176, 180, "0.42")
    tip("t2_button", "Reach out and push the button" + N + "with your hand.", 1428, 592, 76, 285)   # (seen before walking up: 1.9x)
    # ---- the settings room: moving and turning
    room("room2b", 1456, 384, 2096, 1024, 0, 256, bands(TX["panel"]))
    skylight(1712, 640, 1840, 768, 256)
    doorway("room2b_exit", 2096, 640, 2112, 768, 0, out)
    lamp_grid(out, 1456, 384, 2096, 1024, 256, 3, 3)
    # The settings: two menu panels side by side on the north wall (the author, 2026-12-01: "replace the wall of
    # buttons in the vrtutorial map with a bespoke world-space menu panel ... Consider putting two world-space panels
    # side by side"): the turning and the moving settings (vr_menu_pages.inc pageTutorialTurning / _Moving: each mode's
    # own rows; their part shown fits the rows, clip "fit"). They replace the old row of setting buttons and their tips.
    # The south wall's clipped Locomotion panel (the first world panel) is gone (the author, 2026-11-30: "get rid of
    # the temporary panel ... Let's keep the right side of the room empty"): the world UI tests put a copy of it back
    # there for themselves (vr_worldui.cpp testPanel: WORLDUI_PAGE, _CLIP, _WIDTH, _Z at 1776 385, facing north).
    # (tutbinds, his note vrtutorial_2026-12-06_01-03-35: "the turning and looking and the moving panels get moved
    # towards the left ... in the remaining space of the wall ... two taller panels with all the flat screen bindings";
    # "selectively replace the screen depending on the session type ... only one wall": the keys' two panels on a flat
    # screen with the keyboard and mouse, the Controller Bindings screen in their place with a headset or a gamepad.)
    banner(N.join(["MOVING AND TURNING", "Point at a setting and press to change it.", "More: {menu:Locomotion}"]),
           WORLDUI_PAIR_X, 1020, 116, 270, "0.3")
    for page, x in ((WORLDUI_TURNING, WORLDUI_PAIR_X - WORLDUI_PAIR_GAP / 2 - WORLDUI_PAIR_WIDTH / 2),
                    (WORLDUI_MOVING, WORLDUI_PAIR_X + WORLDUI_PAIR_GAP / 2 + WORLDUI_PAIR_WIDTH / 2)):
        ent("func_vr_worldui", int(x), 1023, WORLDUI_PAIR_Z, angle=270, page=page, clip="fit", width=WORLDUI_PAIR_WIDTH)
    # (late: the map's other panels keep their numbers, vrtutorial_playtest.py's vr_worldui_point 2 is the swim panel)
    with late():
        for page, x in ((WORLDUI_KEYS_MOVING, WORLDUI_KEYS_X - WORLDUI_PAIR_GAP / 2 - WORLDUI_KEYS_WIDTH / 2),
                        (WORLDUI_KEYS_HANDS, WORLDUI_KEYS_X + WORLDUI_PAIR_GAP / 2 + WORLDUI_KEYS_WIDTH / 2)):
            ent("func_vr_worldui", int(x), 1023, WORLDUI_KEYS_Z, angle=270, page=page, clip="fit",
                width=WORLDUI_KEYS_WIDTH, menuheight=WORLDUI_KEYS_MENUHEIGHT, session="keyboard")
        ent("func_vr_worldui", WORLDUI_KEYS_X, 1023, WORLDUI_KEYS_Z, angle=270, page=WORLDUI_BINDINGS, clip="fit",
            width=WORLDUI_BINDINGS_WIDTH, session="controller")
    # the force grab's corner (late: as the panels above)
    with late():
        ent("func_vr_worldui", FG_PANEL_X, 385, WORLDUI_PAIR_Z, angle=90, page=WORLDUI_FORCEGRAB, clip="fit",
            width=WORLDUI_PAIR_WIDTH)
        banner(N.join(["FORCE GRAB: TRY IT HERE", "", "{fg:Aim} a rock on a table", "until a green line joins it to",
                       "your hand and it lights up.", "Hold the {fg:button},", "flick your hand up: it flies.",
                       "{fg:catch}", "", "Set it up on the panel here.", "The far table needs more", "leniency, or some steps."]),
               FG_BOARD_X, 388, 76, 90, "0.42")
        for x0, y0, x1, y1, things in FG_TABLES:
            table(out, x0, y0, x1, y1, 0, 32)
            # (a lamp of the room's own kind over each: their props were hard to make out beside the bright boards)
            ceiling_lamp(out, (x0 + x1) / 2, (y0 + y1) / 2, 256, w=32, d=64, value=FG_LAMP)
            step = (y1 - y0) / len(things)
            for i, mdl in enumerate(things):
                # (each with a supply of its own: thrown away or fallen, another comes in its place)
                at, model = (x0 + 16, y0 + step * (i + 0.5), 40), "progs/%s.mdl" % mdl
                ent("vr_debris_piece", *at, model=model, angle=45 * i)
                restock("vr_debris_piece", *at, distance=20, wait=4, model=model)
    arrows([(1520, 704), (1648, 704), (1776, 704), (1904, 704), (2032, 704), (2104, 704)], 0)


# ---- Room 3: jumping and climbing (a courtyard). Low barriers to jump, a wall to climb by its ladder, a wall whose top
# is caught at the top of a jump; the way on at its top (z 240).
# (Its south half dropped, the doorway now in its south-west corner: the author, 2026-12-06, "The rooms with the
# screens could be much less wide ... we only need the left half ... the screen would be much easier to see": was y0
# 448, y1 960. The lessons' line stays at y 704, the board on the north wall ahead and to the left of the way in.)
R3 = dict(x0=2256, y0=640, x1=3408, y1=896)
R3_B1, R3_B2 = 2448, 2608     # the barriers' west faces
R3_PLAT, R3_WALL = 2960, 3168  # the ladder block's west face, the jump wall's
R3_PLAT_Z = 156                # its top (the author, 2026-10-08: the jump wall over it 12 lower, 100 high)
# (vrmantle, his VR note 2026-12-12 17:25: "extra obstacles there that you need to be mantling over") A fence to mantle
# over, across the court (the player walks into it: beside the lessons' line it was missed). It stands after the two
# barriers and before the ladder (yardmaps, his note 2026-12-12 22:43: "they would see the lesson 3 banner and the
# small obstacle that they can jump over. And then after that it would be the mantle and then ... the rest of the room
# with the ladder": it was before the first barrier, the lesson's own board and its jump behind it). 32 deep, in three stretches (y0, y1, its top): chest high across the doorway's width and the lessons' line (too high
# to jump: gripped and pulled over, or the flat mantle), waist high beside it (a jump clears it: nobody is stuck here
# with mantling off), over the head by the north wall. Its board on the north wall beside it (after the lesson's own
# board, which is the first thing seen from the door), its settings panel on the south wall before it.
R3_FENCE = dict(x0=2784, x1=2816, parts=((640, 768, 52), (768, 832, 36), (832, 896, 84)))
COURT = Style(TX["court_floor"], None, [(0, 16, TX["skirting"]), (16, 144, TX["panel4"]), (144, 160, TX["rail"]),
                                         (160, None, TX["court"])], sky=True)


def build_room3():
    out = group("room3")
    r = R3
    air("hall23", (2112, 640, 0), (2240, 768, 160), style=bands(TX["panel3"]))
    doorway("room3_in", 2240, 640, 2256, 768, 0, out)
    room("room3", r["x0"], r["y0"], r["x1"], r["y1"], 0, 480, COURT).windows = (208, 352)
    checkpoint("cp3", 2320, 704, 0, 0)
    # the barriers (detail: hazard stripes): 32 and 40 high, across the court
    dbox(out, (R3_B1, r["y0"], 0), (R3_B1 + 16, r["y1"], 32), TX["hazard"])
    dbox(out, (R3_B2, r["y0"], 0), (R3_B2 + 32, r["y1"], 40), TX["hazard"])
    f = R3_FENCE
    for y0, y1, top in f["parts"]:
        dbox(out, (f["x0"], y0, 0), (f["x1"], y1, top), TX["hazard"])
    # (at eye height on the wall to his left as he lands past the second barrier, 190 units from the lessons' line: 0.6
    # to the lesson's own board's 0.7: at 0.5 its words were small from the path on a flat screen. Its words go by the shipped options: Automatic Mantling only with a weapon in the hand,
    # and he has none yet here.)
    banner(N.join(["MANTLE: {btn:grip}grip the fence's top,", "pull down: up and over you go.",
                   "Holding a weapon? Push it down", "on the top and keep pushing."]),
           2726, r["y1"] - 4, 112, 270, "0.6")
    with late():   # (the map's other panels keep their numbers)
        ent("func_vr_worldui", 2712, r["y0"] + 1, 64, angle=90, page=WORLDUI_MANTLE, clip="fit", width=WORLDUI_PANEL_WIDTH)
    tip("t2_mantle", "{btn:grip}Grip the fence's top with an empty" + N + "hand and pull down to climb over it.",
        2716, 704, 56, 76)   # (from the landing past the second barrier to the fence)
    # the ladder block (structural: its faces in the court's bands) and the jump wall's block, hazard stripes on their
    # lips (flush with the faces: hazard_lip)
    hazard_lip(out, (R3_PLAT, r["y0"], 0), (R3_WALL, r["y1"], R3_PLAT_Z), "-x")
    hazard_lip(out, (R3_WALL, r["y0"], 0), (r["x1"], r["y1"], UP), "-x")
    # the ladder: rungs every 20 units from 16 (vrclimb's), 6 off the wall, between two stiles
    ly0, ly1 = 680, 728
    for z in range(16, R3_PLAT_Z, 20):
        out.append(cylinder((R3_PLAT - 7, ly0, z), (R3_PLAT - 7, ly1, z), 1.75, 8, TX["rung"]))
    for y in (ly0 - 4, ly1):
        dbox(out, (R3_PLAT - 10, y, 0), (R3_PLAT, y + 4, R3_PLAT_Z + 24), TX["rung"])
    # the exit, up top
    doorway("room3_exit", r["x1"], 640, r["x1"] + 16, 768, UP, out)
    # wall lamps round the court (the sun does the rest)
    for x in (2448, 2592, 2880):       # (clear of the Mantling panel)
        wall_lamp(out, "-y", x, r["y0"], 120, 160)
    for x, z in ((2320, 120), (2726, 152), (2880, 120)):     # (clear of the boards: the second over the MANTLE board)
        wall_lamp(out, "+y", x, r["y1"], z, 160)
    wall_lamp(out, "-y", 3352, r["y0"], UP + 100, 160)    # (between the windows: check_fixtures)
    wall_lamp(out, "+y", 3352, r["y1"], UP + 100, 160)
    arrows([(2336, 704), (2400, 704)], 0)
    arrows([(2520, 704), (2568, 704)], 0)
    arrows([(2680, 704), (2740, 704)], 0)
    arrows([(2864, 704), (2928, 704)], 0)
    arrows([(3040, 704), (3120, 704)], R3_PLAT_Z)
    arrows([(3248, 704), (3328, 704), (3400, 704)], UP)
    wall_arrow("-x", R3_PLAT, 768, 96, "up", 40)
    banner(N.join(["LESSON 3: JUMPING AND CLIMBING", "", "JUMP: press {btn:a}A (the right controller).",
                   "Or jump for real: you jump in the game.", "Jump the low barriers."]),
           2510, r["y1"] - 4, 120, 270, "0.7")   # (jumping in the room: vr_roomscale_jump, on as shipped)
    # (the first thing in view from the doorway, 35 degrees left, the first barrier under it; the boards 1.5 to 1.7 times as big as they were: the author,
    # 2026-12-06, "very unreadable in flat screen")
    banner(N.join(["CLIMB: {btn:grip}grip a rung or a", "ledge with an empty hand and",
                   "pull yourself up, hand over hand.", "Pull up at the top to climb onto it."]),
           R3_PLAT - 4, 816, 112, 180, "0.42")
    banner(N.join(["TOO HIGH TO REACH?", "Jump, and grab the edge", "at the top of the jump."]),
           R3_WALL - 4, 800, R3_PLAT_Z + 120, 180, "0.45")
    tip("t2_jump", "Press {btn:a}A, or jump for real, to jump." + N + "Jump over the yellow barriers.", 2376, 704, 56, 60)   # (before the first barrier)
    tip("t2_climb", "{btn:grip}Grip a rung with an empty hand, pull" + N + "down; {btn:grip}grip the next one with the other.",
        R3_PLAT - 16, 704, 70, 150)
    tip("t2_catch", "Jump, reach up and {btn:grip}grip the edge" + N + "as you rise: then pull yourself up.",
        R3_WALL - 24, 704, R3_PLAT_Z + 60, 160)


# ---- Room 4: swimming. A pool, a passage under water (down, round a corner, up into the next room's pool), then a room
# with a hole in its floor down to the lower floor (a fall that hurts).
R4A = dict(x0=3568, y0=448, x1=4080, y1=960)
R4B = dict(x0=3952, y0=1008, x1=4336, y1=1392)   # (its back wall as far behind pool B as its north side is: the
# author, 2026-11-30, "very, very big for no reason ... the same margin that is on the sides of the pool"; was x0 3568)
R4C = dict(x0=4496, y0=1008, x1=4880, y1=1392)
POOL_A = ((3824, 704), (4016, 896))
POOL_B = ((4064, 1088), (4256, 1280))
POOL_FLOOR = 64
WATER_Z = UP - 12
SHAFT = ((4640, 1152), (4736, 1248))


def build_room4():
    out = group("room4")
    air("hall34", (3424, 640, UP), (3552, 768, UP + 160), style=bands(TX["panel3"]))
    doorway("room4_in", 3552, 640, 3568, 768, UP, out)
    pool_st = bands(TX["panel5"])
    r = R4A
    room("room4a", r["x0"], r["y0"], r["x1"], r["y1"], UP, UP + 256, pool_st)
    checkpoint("cp4", 3632, 704, UP, 0)
    (px0, py0), (px1, py1) = POOL_A
    air("pool_a", (px0, py0, POOL_FLOOR), (px1, py1, UP), kind="pool")
    WATER.append(((px0, py0, POOL_FLOOR), (px1, py1, WATER_Z)))
    # the passage: north under the walls, then east, into pool B
    air("swim_1", (3872, py1, POOL_FLOOR), (3968, 1184, POOL_FLOOR + 96), kind="pool")
    air("swim_2", (3968, 1088, POOL_FLOOR), (POOL_B[0][0], 1184, POOL_FLOOR + 96), kind="pool")
    WATER.append(((3872, py1, POOL_FLOOR), (3968, 1184, POOL_FLOOR + 96)))
    WATER.append(((3968, 1088, POOL_FLOOR), (POOL_B[0][0], 1184, POOL_FLOOR + 96)))
    # steps out of pool A (its south-west corner): 48 x 48 blocks
    # steps out of the pools: 16 high (a step up), 24 deep, the top one 16 under the floor
    for i in range(4):
        SOLIDS.append(((px0, py0, POOL_FLOOR), (px0 + 24 * (i + 1), py0 + 64, UP - 16 * (i + 1))))
    railing(out, (px0 + 64, py0 - 8), (px1, py0 - 8), UP)
    railing(out, (px1 + 8, py0), (px1 + 8, py1), UP)
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], UP + 256, 2, 2, 260)
    light((px0 + px1) / 2, (py0 + py1) / 2, POOL_FLOOR + 40, 260, "0.7 0.85 1", wait="0.6")
    light(3920, 1040, POOL_FLOOR + 48, 220, "0.7 0.85 1")
    light(4016, 1136, POOL_FLOOR + 48, 220, "0.7 0.85 1")
    ent("func_vr_worldui", 3656, r["y1"] - 1, UP + 64, angle=270, page=WORLDUI_SWIM, clip="fit",
        width=WORLDUI_PANEL_WIDTH)
    banner(N.join(["LESSON 4: SWIMMING", "", "Dive in, swim down into the passage,",
                   "round the corner and up into the next room.", "", "Immersive: stroke with your arms.", "",
                   "Vanilla: the {btn:stick_l}stick moves you where you look;", "A swims up."]),
           r["x1"] - 4, 704, UP + 136, 180, "0.8")   # (straight ahead of the way in, over the pool, big: the author,
    # 2026-12-06, "the swimming instructions should also be directly in the front when the player enters the room";
    # it was on the north wall over the panel, at 0.28)
    tip("t2_swim", "Immersive swimming: pull your arms" + N + "through the water like a breast stroke." + N +
        "Vanilla (on the panel): the {btn:stick_l}stick instead.", 3760, r["y1"] - 30, UP + 64, 200)
    tip("t2_dive", "Dive in here: the way on is" + N + "under the water, to the north.", px0 + 96, py0 + 96, UP + 40,
        200)
    arrows([(3632, 704), (3728, 800), (3800, 800)], UP)
    # ---- room 4b: pool B, then on east
    r = R4B
    room("room4b", r["x0"], r["y0"], r["x1"], r["y1"], UP, UP + 224, pool_st)
    (qx0, qy0), (qx1, qy1) = POOL_B
    air("pool_b", (qx0, qy0, POOL_FLOOR), (qx1, qy1, UP), kind="pool")
    WATER.append(((qx0, qy0, POOL_FLOOR), (qx1, qy1, WATER_Z)))
    for i in range(4):
        SOLIDS.append(((qx1 - 24 * (i + 1), qy1 - 64, POOL_FLOOR), (qx1, qy1, UP - 16 * (i + 1))))
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], UP + 224, 2, 2, 240)
    light((qx0 + qx1) / 2, (qy0 + qy1) / 2, POOL_FLOOR + 40, 260, "0.7 0.85 1", wait="0.6")
    doorway("room4b_exit", r["x1"], 1136, r["x1"] + 16, 1264, UP, out)
    air("hall4bc", (4352, 1136, UP), (R4C["x0"] - 16, 1264, UP + 160), style=bands(TX["panel3"]))
    doorway("room4c_in", R4C["x0"] - 16, 1136, R4C["x0"], 1264, UP, out)
    tip("t2_out", "Climb out: {btn:grip}grip the edge and pull," + N + "or swim to the steps.", qx0 + 96, qy0 + 96, UP + 30, 200)
    arrows([(4280, 1200), (4344, 1200)], UP)    # (from the steps to the door: no turned one over the pool's edge)
    # ---- room 4c: the hole
    r = R4C
    room("room4c", r["x0"], r["y0"], r["x1"], r["y1"], UP, UP + 224, bands(TX["panel2"]))
    (sx0, sy0), (sx1, sy1) = SHAFT
    air("shaft", (sx0, sy0, 64), (sx1, sy1, UP), kind="shaft", style=Style(bands=[(0, None, TX["upper"])]))
    for (lo, hi) in (((sx0 - 16, sy0 - 16), (sx1 + 16, sy0)), ((sx0 - 16, sy1), (sx1 + 16, sy1 + 16)),
                     ((sx0 - 16, sy0), (sx0, sy1)), ((sx1, sy0), (sx1 + 16, sy1))):
        dbox(out, (lo[0], lo[1], UP), (hi[0], hi[1], UP + 1), TX["hazard"])
    railing(out, (sx0 - 24, sy0 - 24), (sx1 + 24, sy0 - 24), UP)
    railing(out, (sx0 - 24, sy1 + 24), (sx1 + 24, sy1 + 24), UP)
    railing(out, (sx1 + 24, sy0 - 24), (sx1 + 24, sy1 + 24), UP)
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], UP + 224, 2, 2)
    banner(N.join(["THE ONLY WAY ON IS DOWN", "Jump into the hole.", "A long fall hurts a little:",
                   "the next room has health."]), r["x1"] - 4, 1200, UP + 104, 180, "0.75")   # (was 0.3)
    tip("t2_hole", "Step into the hole. Falling this far" + N + "costs you a little health.", sx0 - 40, 1200,
        UP + 50, 180)
    arrows([(4528, 1200), (4592, 1200)], UP)


# ---- Room 5: healing and props (under room 4c). Health kits; grabbing, force grabbing, putting away; a door that opens
# only at full health.
R5 = dict(x0=4432, y0=960, x1=4944, y1=1472)


def build_room5():
    out = group("room5")
    r = R5
    room("room5", r["x0"], r["y0"], r["x1"], r["y1"], LOW, 64, bands(TX["panel"]))
    checkpoint("cp5", 4688, 1200, LOW, 0, 128)
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], 64, 2, 2)
    # the health kits: on a table (by hand), on the floor (walked over), out of reach on a shelf (force grab)
    # (tables 40 deep, things to take 16 in from the near edge: in reach of a player against it, leaning a little)
    table(out, 4480, 1376, 4608, 1416, LOW)
    for x in (4512, 4576):
        item("item_health", x, 1392, LOW + 34, spawnflags=1)
    item("item_health", 4560, 1040, LOW + 2, spawnflags=1)
    # the shelf: in the north-east corner, round its column, just over head height (seen from across the room)
    sz = LOW + 64
    shelf = {"side": TX["lamp_frame"], "top": TX["floor2"], "bottom": TX["lamp_frame"]}
    dbox(out, (4864, 1408, sz - 4), (4928, r["y1"], sz), shelf)
    dbox(out, (4928, 1408, sz - 4), (r["x1"], r["y1"] - 16, sz), shelf)
    for lo, hi in (((4872, r["y1"] - 4, sz - 24), (4876, r["y1"], sz - 4)), ((r["x1"] - 4, 1416, sz - 24),
                                                                             (r["x1"], 1420, sz - 4))):
        dbox(out, lo, hi, TX["lamp_frame"])
    item("item_health", 4896, 1440, sz + 2, spawnflags=1)
    with late():
        wall_lamp(out, "+y", 4896, r["y1"], sz + 44, 200)    # (the corner was in the dark)
        light(4872, 1400, sz - 24, 160)
    restock("item_health", 4544, 1392, LOW + 34, contentsflags=1, distance=128, wait=6)
    # (ahead of the fall's landing, left of the exit door, big; the kits' table named: the author, 2026-12-06, "should
    # be right after you drop, should be on the left of the door ... tell the player that there are medkits on the
    # table behind". It was on the north wall over the table, at 0.28.)
    banner(N.join(["LESSON 5: HEALING", "", "The fall hurt you. Health", "kits mend you: they are on",
                   "the table behind you.", "{btn:grip}Grip one and hold", "it to your body, or put it",
                   "in a holster: at your hips,", "over your shoulders."]), r["x1"] - 4, 1376, LOW + 150, 180, "0.55")
    # (right of the exit door, seen from the room: it covered the door)
    banner(N.join(["GRAB: close your hand round it.", "", "FORCE GRAB: {fg:aim}", "something far away,",
                   "hold the {fg:button} and", "{fg:board}", "", "COLLECT: put it in a holster,",
                   "your pouch, or over your shoulder", "into your pack."]),
           r["x1"] - 4, 1056, LOW + 80, 180, "0.42")
    tip("t2_health", "You are hurt. Take a health kit:" + N + "{btn:grip}grip it, then hold it to your belly" + N +
        "or a holster.", 4544, 1380, LOW + 70, 200)
    # ({fg:...}: the force grab's button and aim as he set them; vr_msgtokens.hpp)
    tip("t2_forcegrab", "{fg:Aim} the kit on the shelf," + N + "hold the {fg:button} and flick your hand up:" + N +
        "it flies to you. {fg:catch}", 4880, 1400,
        LOW + 76, 220)
    # where the fall lands: the wrist gadget
    with late():
        tip("t2_wrist", "The fall hurt. Look at your wrist:" + N + "raise your forearm as if reading a watch." + N +
            "The gadget there shows your health.", 4688, 1112, LOW + 60, 120)
    # the door: opens only at full health (QC trigger_vr_health_gate, in front of it)
    d = doorway("room5_exit", r["x1"], 1152, r["x1"] + 16, 1280, LOW, out)
    sliding_door(d, "r5_door")
    trigger("r5_gate", (r["x1"] - 64, 1152, LOW), (r["x1"], 1280, LOW + 96), "trigger_vr_health_gate",
            target="r5_door", message="Heal to full health (100) first:" + N + "take a health kit.")
    banner(N.join(["THIS DOOR OPENS", "ONLY AT FULL HEALTH"]), r["x1"] - 4, 1216, LOW + 174, 180, "0.6")
    arrows([(4700, 1216), (4800, 1216), (4900, 1216)], LOW)


# ---- Room 6: melee and the keycard. A crate holds the key; punch it open, take the card, open the door.
R6 = dict(x0=4960, y0=1088, x1=5472, y1=1472)
R6_CRATE_HP = 0.7   # the keycard crate's health, of a crate's (Crates' settings)
R6_CRATE = (5408, 1216)   # the keycard crate: in line with the way in, under the board on the east wall


def key_panel(out, side, x, y, z, tex="key01_1", size=32):
    """A keycard sign on a wall beside a key door (id's own: key01_1 the blue/silver card, key01_2 the gold): the card's
    texture once across a plate `size` square, in a metal frame, its middle at (x, y, z) on the wall `side`."""
    n = wall_axes(side)                       # the wall's inward normal
    front = {(1, 0): "+x", (-1, 0): "-x", (0, 1): "+y", (0, -1): "-y"}[n]
    for depth, half, tx in ((2, size / 2 + 4, TX["lamp_frame"]), (3, size / 2, tex)):
        p = (x, y)
        q = (x + n[0] * depth, y + n[1] * depth)
        lo = [min(p[i], q[i]) - (half if n[i] == 0 else 0) for i in (0, 1)] + [z - half]
        hi = [max(p[i], q[i]) + (half if n[i] == 0 else 0) for i in (0, 1)] + [z + half]
        dbox(out, tuple(lo), tuple(hi), {front: tx, "side": TX["lamp_frame"], "top": TX["lamp_frame"],
                                         "bottom": TX["lamp_frame"]}, fit=(front,) if tx == tex else ())


def build_room6():
    out = group("room6")
    r = R6
    room("room6", r["x0"], r["y0"], r["x1"], r["y1"], LOW, 64, bands(TX["panel4"]))
    skylight(5152, 1280, 5280, 1408, 64)
    checkpoint("cp6", 5024, 1216, LOW, 0)
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], 64, 2, 2)
    # The one crate, the keycard's: a small one, at 70% of a crate's health (vr_hpscale) so it breaks sooner here (the
    # author, 2026-11-30: "remove the other crates ... make it a normal crate and not a big one ... 70% of the normal HP").
    # The board straight ahead of the way in (the east wall), the crate right under it (the author, 2026-12-06: "put the
    # Lesson 6 melee banner directly in front when the player enters the room ... the crate will also be placed right
    # underneath the banner, so the player cannot miss it"; they were by the north wall at x 5216).
    ent("vr_crate", R6_CRATE[0], R6_CRATE[1], LOW + 2, angle=20, skin=1, contents="item_key1", contents_name="r6_key",
        target="r6_crate", vr_hpscale=R6_CRATE_HP)
    banner(N.join(["LESSON 6: MELEE", "", "Make a fist and punch the crate", "until it breaks. Swing hard!", "",
                   "You can also grab the crate", "with both hands and throw it."]),
           r["x1"] - 4, R6_CRATE[1], LOW + 104, 180, "0.8")
    tip("t2_punch", "Make a fist ({btn:grip}grip and {btn:trigger}trigger)" + N + "and punch the crate until it breaks.",
        R6_CRATE[0] - 28, R6_CRATE[1], LOW + 60, 200)
    tip("t2_key", "A keycard! {btn:grip}Grip it, then hold it" + N + "to a holster to keep it.", R6_CRATE[0] - 8,
        R6_CRATE[1], LOW + 40, 300, delay=0, trig="r6_crate")
    # On the card once it is in a hand (GRABBED 16, ANYANGLE 4; gone as it is kept): players carried it to the door
    # instead of keeping it (the author, 2026-11-09: "a common mistake users make").
    tip("t2_key_held", "Don't carry it to the door: let go of it" + N + "at a holster first, to keep it.", R6_CRATE[0],
        R6_CRATE[1], LOW + 40, 150, target="r6_key", flags=4 | 16, delay=0)
    d = doorway("room6_exit", 5152, r["y0"] - 16, 5280, r["y0"], LOW, out)
    sliding_door(d, None, keys={"spawnflags": 16})
    # the blue keycard's sign either side of it, as id's key doors have (the author, 2026-11-30)
    for kx in (5152 - 16 - 40, 5280 + 16 + 40):
        key_panel(out, "-y", kx, r["y0"], LOW + 64)
    banner(N.join(["KEYCARD DOOR", "Walk up to it with the card."]), 5216, r["y0"] + 4, LOW + 160, 90, "0.5")




# ---- Room 7: a fist fight. A warning, a grunt from the alcove, its rifle, three targets to shoot, a button for another.
R7 = dict(x0=4896, y0=416, x1=5536, y1=928)
R7_BOARDS = (5060, 5372)               # x: the middles of the south wall west and east of the way out
R7_PILLAR = (5152, 5280, 736, 768)     # x0, x1, y0, y1: 160 in from the door (the ceiling lamps' row at 800 clear)


def build_room7():
    out = group("room7")
    r = R7
    air("hall67", (5152, 944, LOW), (5280, 1072, LOW + 160), style=bands(TX["panel3"]))
    doorway("room7_in", 5152, 928, 5280, 944, LOW, out)
    room("room7", r["x0"], r["y0"], r["x1"], r["y1"], LOW, LOW + 288, bands(TX["panel2"]))
    checkpoint("cp7", 5216, 880, LOW, 270)
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], LOW + 288, 3, 2, 220)
    # a pillar in the middle just inside the door (the author, 2026-10-10: he faces the board as soon as he is in), the
    # room's walls' bands on it (structural); 256 clear on either side, the alcove's way to him and the targets clear
    px0, px1, py0, py1 = R7_PILLAR
    SOLIDS.append(((px0, py0, LOW), (px1, py1, LOW + 288)))
    banner(N.join(["LESSON 7: FIGHT", "", "WARNING: AN ENEMY IS COMING!", "Fight it with your fists:",
                   "block its blows, then strike.", "", "Once it is dead, take its rifle",
                   "and shoot the three targets to go on."]),
           (px0 + px1) / 2, py1 + 4, LOW + 104, 90, "0.45")   # (on the pillar's face to the door)
    # the alcove the grunts come from (a spawner in it); the button for another
    air("r7_alcove", (r["x1"], 608, LOW), (r["x1"] + 64, 736, LOW + 128), style=bands(TX["panel5"]))
    door_frame(out, door_air("r7_alcove_mouth", (r["x1"], 608, LOW), (r["x1"] + 1, 736, LOW + 128)))
    wall_lamp(out, "+x", r["x1"] + 64, 672, LOW + 100, 120, "1 0.5 0.4")
    # a lamp over where the enemy comes from (the author, 2026-11-23: the alcove was too dark to see it in)
    ceiling_lamp(out, r["x1"] + 32, 672, LOW + 128, w=32, d=64, value=260)
    ent("func_vr_spawner", r["x1"] + 32, 672, LOW + 32, weapon=0, vr_spawn_arm=15,
        angle=180, spawnflags=3, targetname="r7_spawn",
        target="r7_dead", message="Finish this one first.")
    trigger("r7_start", (5152, 800, LOW), (5280, 928, LOW + 96), target="r7_spawn", delay=2)
    button("ANOTHER" + N + "ENEMY", None, 5408, r["y1"], LOW + 52, 90, target="r7_spawn", size=20)
    tip("t2_newenemy", "Out of bullets, or want practice?" + N + "Press for another enemy.", 5408, r["y1"] - 20,
        LOW + 76, 150)
    # Either side of the way out, read on the way to it (tutwalls: the author, 2026-12-24, wall texts "near the exit door"
    # instead of floating tips): parrying (vr_parry, vr_parry_unarmed's crossed forearms; vr_counter_window 1 s,
    # vr_counter_damage 1.75), and holding enemies (vr_foegrab_ragdoll's limb grabs, the neck snap; vr_bash's open palm).
    banner(N.join(["PARRY", "", "With a weapon: hold it across", "the enemy's blow.",
                   "With empty hands: cross your", "forearms in an X.", "The enemy staggers.", "",
                   "Strike back within a second:", "a counter, 1.75x the damage."]),
           R7_BOARDS[0], r["y0"] + 4, LOW + 104, 90, "0.45")
    banner(N.join(["GET PHYSICAL", "", "GRAB: {btn:grip}grip an arm or a leg", "with an empty hand and pull.",
                   "THROW: both hands on its body,", "lift it, swing and let go.",
                   "NECK SNAP: both hands on its", "head, twist hard.",
                   "SHOVE: push it hard with", "an open palm."]),
           R7_BOARDS[1], r["y0"] + 4, LOW + 104, 90, "0.45")
    # (crouchtut: the one-use guns' amber screen and its red X, oneusescreen)
    tip("t2_rifle", "ONE USE: an enemy's gun has one load." + N + "Its amber screen counts down; a red X" + N +
        "and sparks: empty, let go of it.", 5216, 640, LOW + 40, 500, delay=0, trig="r7_dead")
    # three targets to shoot (shootable buttons) on the west wall
    for y in (544, 672, 800):
        button("", None, r["x0"], y, LOW + 120, 180, size=28, target="r7_count", tex=TX["shoot"], health=1,
               wait="-1")
    ent("trigger_counter", 5216, 672, LOW + 64, count=3, targetname="r7_count", target="r7_open")
    banner(N.join(["SHOOT ALL THREE TARGETS", "with the enemy's rifle"]), r["x0"] + 4, 672, LOW + 200, 0, "0.45")
    d = doorway("room7_exit", 5152, r["y0"] - 16, 5280, r["y0"], LOW, out)
    sliding_door(d, "r7_open")


# ---- Room 8: weapons and reloading. A shotgun and shells on the bench; a firing range of targets that take more
# shots than the gun holds (it must be reloaded); holsters, two-handed aiming; weapon settings.
R8 = dict(x0=4768, y0=-544, x1=5664, y1=400)
R8_COUNTER = 144    # the counter's south face (the stand is north of it)
R8_TARGETS = [(4880, -64, 48), (5040, -224, 64), (5200, -96, 40), (5360, -320, 72), (5520, -160, 56),
              (4960, -400, 80), (5280, -464, 48), (5600, -416, 96), (5120, -32, 88), (5440, 16, 60)]


def build_room8():
    out = group("room8")
    r = R8
    room("room8", r["x0"], r["y0"], r["x1"], r["y1"], LOW, LOW + 256, bands(TX["panel"]))
    for sx in (4992, 5376):
        skylight(sx, -352, sx + 128, -224, LOW + 256)
    checkpoint("cp8", 5216, 352, LOW, 270)
    lamp_grid(out, r["x0"], R8_COUNTER, r["x1"], r["y1"], LOW + 256, 4, 1, 200)
    lamp_grid(out, r["x0"], r["y0"], r["x1"], R8_COUNTER, LOW + 256, 3, 3, 220)
    # the counter, and a clip wall over it to the ceiling (shots pass, the player doesn't)
    dbox(out, (r["x0"], R8_COUNTER, LOW), (r["x1"], R8_COUNTER + 16, LOW + 40),
         {"top": TX["floor2"], "side": TX["hazard"]})
    CLIPS.append(((r["x0"], R8_COUNTER, LOW + 40), (r["x1"], R8_COUNTER + 16, LOW + 256)))
    # the bench: the shotgun and shells
    table(out, 4832, 352, 5088, 392, LOW, 36)
    ent("weapon_shotgun", 4880, 368, LOW + 40, spawnflags=ITEM_RESTS)
    for x in (4976, 5040):
        item("item_shells", x, 368, LOW + 40)
    restock("weapon_shotgun", 4880, 368, LOW + 40, distance=128, wait=8, contentsflags=ITEM_RESTS)
    restock("item_shells", 5008, 368, LOW + 40, count=2, distance=96, wait=6)
    # the targets: boards on posts (QC func_vr_target), each needing a hit
    for i, (x, y, z) in enumerate(R8_TARGETS):
        dbox(out, (x - 2, y - 2, LOW), (x + 2, y + 2, LOW + z - 16), TX["rail_post"])
        lo, hi = (x - 16, y - 2, LOW + z - 16), (x + 16, y + 2, LOW + z + 16)
        b = mapgeom.box(lo[0], lo[1], lo[2], hi[0], hi[1], hi[2],
                        Box(lo, hi, {"+y": TX["target"], "-y": TX["target"], "side": TX["wood"], "top": TX["wood"],
                                     "bottom": TX["wood"]}, fit=("+y", "-y")))
        bent("func_vr_target", [b], health=10, target="r8_count")
    ent("trigger_counter", 5216, 0, LOW + 64, count=len(R8_TARGETS), targetname="r8_count", target="r8_open")
    # weapon settings on the north wall: a menu panel (tutpanels; the old five buttons' and more)
    ent("func_vr_worldui", 5504, r["y1"] - 1, LOW + 64, angle=270, page=WORLDUI_WEAPONS, clip="fit",
        width=WORLDUI_PANEL_WIDTH)
    banner(N.join(["LESSON 8: WEAPONS", "", "Take the shotgun from the bench: {btn:grip}grip it.", "Load shells: take one from the pouch at",
                   "your belly, push it into the gun's port.", "Destroy every target to go on."]),
           5216, r["y0"] + 4, LOW + 150, 90, "1")   # (the range's far wall, ahead of the way in; under its vent)
    banner(N.join(["HOLSTERS: let go of a gun at your hip", "or shoulder to put it away; {btn:grip}grip there",
                   "to draw it again.", "", "CHAIN: hold a gun at its holster and", "click the {btn:click_l}left stick. Let go of it",
                   "anywhere: it flies back to you."]), 4928, r["y1"] - 4, LOW + 112, 270, "0.38")
    # (tutwalls: the chain, vr_magholster_button 0: either stick's click; at 150 up it was over the view of whoever
    # stood at the bench)
    banner(N.join(["TWO HANDS: {btn:grip_l}grip the gun's front with", "your other hand to steady it. Virtual",
                   "stock: hold it to your shoulder."]), 5504, r["y1"] - 4, LOW + 150, 270, "0.38")
    tip("t2_shotgun", "{btn:grip}Grip the shotgun to take it.", 4880, 350, LOW + 70, 160)
    tip("t2_shells", "Shells: {btn:grip}grip the box and hold it to" + N + "a holster (or your belly): they go" + N +
        "to your ammo pouch.", 5008, 350, LOW + 70, 160)
    tip("t2_reload", "To load: with your other hand {btn:grip_l}grip at" + N + "your belly pouch for a shell, then push it" + N +
        "into the port under the gun.", 5216, 260, LOW + 60, 200)
    tip("t2_range", "Each target needs a good hit. The gun" + N + "holds 8 shells: reload when it clicks.",
        5216, 190, LOW + 64, 220)
    d = doorway("room8_exit", r["x0"] - 16, 224, r["x0"], 352, LOW, out)
    sliding_door(d, "r8_open")


# ---- Room 9: darkness. A lit hall (the flashlight's tips), then a dark course: a serpentine with blocks to climb.
R9V = dict(x0=4528, y0=160, x1=4752, y1=352)
R9 = dict(x0=3456, y0=-352, x1=4512, y1=352)
# (the author, 2026-10-08: the computer walls did not fit; it stays pitch black) steel plate to 80 (the blocks' sides),
# a rail, riveted panels over it
DARK = Style(TX["dark2"], TX["dark2"], [(0, 16, TX["skirting"]), (16, 80, TX["dark"]), (80, 96, TX["rail"]),
                                         (96, None, TX["dark_upper"])])
R9_WALLS = [(4256, -224, 352), (4000, -352, 224), (3744, -224, 352)]     # (x, y0, y1): 16 thick
# (lo, hi, height[, the side of a hazard_lip]). The third, climbed: 64 high and its lip striped (the author, 2026-11-26:
# at 48 it was "slightly taller than what you could jump onto", not plainly a mantle)
R9_BLOCKS = [((4272, -32), (4512, 16), 40), ((4016, -128), (4256, 96), 40), ((3760, 32), (4000, 80), 64, "+y"),
             ((3456, -160), (3744, -112), 40), ((3456, -112), (3744, 64), 80)]


def build_room9():
    out = group("room9")
    r = R9V
    room("room9v", r["x0"], r["y0"], r["x1"], r["y1"], LOW, LOW + 192, bands(TX["panel2"]))
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], LOW + 192, 1, 1, 260)
    checkpoint("cp9", 4704, 288, LOW, 180)
    banner(N.join(["LESSON 9: DARKNESS", "", "Your flashlight hangs on your torso:", "{btn:grip}grip it; pull the {btn:trigger}trigger to switch",
                   "it on or off.", "", "Hold it to your temple", "(helmet) or to a gun in your other hand",
                   "and release: it clips on.", "", "Press {btn:b}B/{btn:y}Y to unclip it from guns."]), 4640, r["y0"] + 4, LOW + 120, 90, "0.42")
    # (a tip shows through a closed door: each in this room and the course waits till the player is in it)
    with late():
        trigger("r9v_in", (4544, 176, LOW), (4736, 336, LOW + 96), target="r9v_in")
    tip("t2_torch", "Take your flashlight: {btn:grip}grip it on your torso" + N + "(its side: on the panel), {btn:trigger}trigger" +
        N + "to switch it on.", 4640, 200, LOW + 60, 200, trig="r9v_in", flags=4)   # (to his left as he walks through)
    ent("func_vr_worldui", 4640, r["y1"] - 1, LOW + 64, angle=270, page=WORLDUI_TORCH, clip="fit",
        width=WORLDUI_PANEL_WIDTH)
    d = doorway("room9_in", R9["x1"], 192, R9["x1"] + 16, 320, LOW, out)
    sliding_door(d, None)
    # the course: no lamps; dark metal
    r = R9
    room("room9", r["x0"], r["y0"], r["x1"], r["y1"], LOW, LOW + 192, DARK)
    for (x, y0, y1) in R9_WALLS:
        SOLIDS.append(((x, y0, LOW), (x + 16, y1, LOW + 192)))
    for (lo, hi, h, *lip) in R9_BLOCKS:
        if lip:
            hazard_lip(out, (lo[0], lo[1], LOW), (hi[0], hi[1], LOW + h), lip[0])
        else:
            SOLIDS.append(((lo[0], lo[1], LOW), (hi[0], hi[1], LOW + h)))
    with late():
        trigger("r9_in", (4288, 176, LOW), (4480, 336, LOW + 96), target="r9_in")
    tip("t2_flip", "Press {btn:b}B or {btn:y}Y with the flashlight in hand" + N + "to flip it round in your fist.", 4400, 200,
        LOW + 60, 160, trig="r9_in", flags=4)
    tip("t2_clipgun", "Hold the flashlight to a gun in your other" + N + "hand and press {btn:b}B or {btn:y}Y: it clips on.",
        4136, -260, LOW + 60, 160)
    tip("t2_cliphead", "Hold it to your temple and press {btn:b}B or {btn:y}Y:" + N + "a head torch, both hands free.",
        3880, 260, LOW + 60, 160)
    tip("t2_climbdark", "Climb in the dark: light the edge first.", 3600, -200, LOW + 60, 160)
    d = doorway("room9_exit", r["x0"] - 16, 192, r["x0"], 320, LOW, out)
    sliding_door(d, None)


# ---- Room 10: throwing (a courtyard). A button too high to reach; rocks and bricks to throw at it. Rockets, grenades.
R10 = dict(x0=2560, y0=-352, x1=3440, y1=352)
R10_GRATE = (2880, 2976)      # the barred opening in the south wall (x), the button 48 behind it
R10_BLOCK = (3184, -48)       # the block's east face (x) and south face (y): the yard west of x and north of y is solid


def build_room10():
    out = group("room10")
    r = R10
    room("room10", r["x0"], r["y0"], r["x1"], r["y1"], LOW, 352, COURT).windows = (240, 368)
    # A block of building fills the yard's north-west (the author, 2026-12-06: "there should be like a wall that forces
    # them to go left and meet the grenades table and this wall should also force them to go right and meet the button
    # and the bricks and rocks ... a wall that's the best option"): the yard is an L, south from the way in (the
    # rockets' table at its corner), then west past the rocks' table and the grate to the way out. The lesson's board
    # on the block's face, straight ahead of the way in.
    bx0, by0 = R10_BLOCK
    SOLIDS.append(((r["x0"], by0, LOW), (bx0, r["y1"], 352)))
    checkpoint("cp10", 3380, 256, LOW, 180)
    wall_lamp(out, "-y", 3000, r["y0"], LOW + 120, 160)
    wall_lamp(out, "+y", 3312, r["y1"], LOW + 120, 160)
    # (the yard's fill lights over the block go to the way in: room_trims; as many lights, in the same order, as
    # before: the playthrough's gates are sensitive to the edicts' order, class late)
    FILL_MOVED.update({(2752, 224): (3312, 224), (3136, 224): (3312, 32)})
    # the button, out of reach behind a grate in the south wall (an alcove 48 deep): a thrown rock goes through the bars
    gx0, gx1 = R10_GRATE
    door_frame(out, door_air("r10_grate", (gx0, r["y0"] - 16, LOW + 16), (gx1, r["y0"], LOW + 112)))
    air("r10_alcove", (gx0, r["y0"] - 64, LOW), (gx1, r["y0"] - 16, LOW + 128), style=bands(TX["panel5"]))
    for x in range(gx0 + 12, gx1, 24):   # (bars 24 apart: a rock goes between them, the player does not)
        out.append(cylinder((x, r["y0"] - 8, LOW + 16), (x, r["y0"] - 8, LOW + 112), 2, 8, TX["rung"]))
    bx = (gx0 + gx1) // 2
    dbox(out, (bx - 32, r["y0"] - 64, LOW + 32), (bx + 32, r["y0"] - 62, LOW + 96), TX["hazard"])
    button("HIT ME", None, bx, r["y0"] - 62, LOW + 64, 270, depth=8, size=40, target="r10_open", wait="-1",
           scale="0.3")
    wall_lamp(out, "-y", bx, r["y0"] - 64, LOW + 112, 120)
    # the rocks and bricks on a table beside it, more as they go
    table(out, 2752, -320, 2848, -280, LOW, 32)
    for i, mdl in enumerate(("vr_rock1", "vr_brick1", "vr_rock3", "vr_brick2", "vr_rock5")):
        ent("vr_debris_piece", 2768 + 16 * i, -296, LOW + 40, model="progs/%s.mdl" % mdl, angle=RND.randrange(360))
    restock("vr_debris_piece", 2784, -296, LOW + 40, count=3, distance=64, wait=3, model="progs/vr_rock3.mdl")
    restock("vr_debris_piece", 2816, -296, LOW + 40, count=3, distance=64, wait=3, model="progs/vr_brick1.mdl")
    banner(N.join(["LESSON 10: THROWING", "", "Go left: the grenades' table,", "then the button behind the bars.",
                   "It is out of reach: throw a rock", "or a brick at it: {btn:grip}grip,", "swing, let go."]),
           bx0 + 4, 248, LOW + 120, 0, "0.55")   # (on the block, facing the way in; was over the grate, at 0.3)
    tip("t2_throw", "{btn:grip}Grip a rock, swing your arm and let go" + N + "as it comes forward. Hit the button.",
        2800, -260, LOW + 70, 200)
    # rockets: the back pouch, grenades
    table(out, 3200, -320, 3328, -280, LOW, 32)
    for x in (3232, 3296):
        item("item_rockets", x, -296, LOW + 36)
    restock("item_rockets", 3264, -296, LOW + 36, distance=96, wait=8)
    banner(N.join(["GRENADES", "With rockets in your pack, reach behind you:", "the pouch on your lower back gives a grenade.",
                   "{btn:trigger}Trigger pulls the pin; throw it.", "Or drop one, pin in, where they will come:",
                   "a trap you can shoot to set off. No launcher needed."]),
           3264, r["y0"] + 4, LOW + 120, 90, "0.7")
    tip("t2_grenade", "Take the rockets (hold the box to a holster)." + N + "Then reach for the pouch on your lower" + N + "back: a grenade.",
        3264, -296, LOW + 64, 180)
    d = doorway("room10_exit", r["x0"] - 16, -256, r["x0"], -128, LOW, out)
    sliding_door(d, "r10_open")
    # windows into room 11 (high, barred): openings in the shared wall (the one at y 96 went with the block)
    for y in (-96,):
        door_air("r10_window_%d" % y, (r["x0"] - 16, y - 48, LOW + 128), (r["x0"], y + 48, LOW + 192))
        for yy in range(y - 40, y + 41, 16):
            out.append(cylinder((r["x0"] - 8, yy, LOW + 128), (r["x0"] - 8, yy, LOW + 192), 1.5, 8, TX["rung"]))


# ---- Room 11: fire. Wall torches; a passage stacked with crates: burn it. Beyond: torches, a nailgun, nails.
R11A = dict(x0=2160, y0=-288, x1=2544, y1=288)
R11B = dict(x0=1664, y0=-288, x1=2032, y1=288)
TORCH = {"light": "200", "_color": "1 0.6 0.28", "wait": "1.1"}


def wall_torch(out, side, x, y, z):
    """A wall torch (QC light_torch_small_walltorch: taken off its bracket by hand) on a bracket from the wall."""
    n = wall_axes(side)
    yaw = math.degrees(math.atan2(n[1], n[0]))
    out.append(beam((x - n[0] * 1, y - n[1] * 1, z - 4), (x + n[0] * 6, y + n[1] * 6, z - 4), 3, 3, TX["rung"]))
    ent("light_torch_small_walltorch", x + n[0] * 7, y + n[1] * 7, z, angle=round(yaw), **TORCH)


def build_room11():
    out = group("room11")
    r = R11A
    room("room11a", r["x0"], r["y0"], r["x1"], r["y1"], LOW, LOW + 256, bands(TX["panel3"]))
    checkpoint("cp11", 2480, -256, LOW, 180)
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], LOW + 256, 2, 2, 200)
    for (side, x, y) in (("-y", 2272, r["y0"]), ("-y", 2432, r["y0"]), ("+y", 2272, r["y1"]), ("+y", 2432, r["y1"])):
        wall_torch(out, side, x, y, LOW + 64)
    # the passage, stacked with crates
    doorway("r11_pass_in", r["x0"] - 16, -64, r["x0"], 64, LOW, out)
    air("r11_pass", (2048, -64, LOW), (r["x0"] - 16, 64, LOW + 128), style=bands(TX["panel5"]))
    doorway("r11_pass_out", 2032, -64, 2048, 64, LOW, out)
    k = 0
    for zl in (0, 48):
        for x in (2072, 2120):
            for y in (-42, 0, 42):
                ent("vr_crate", x, y, LOW + 2 + zl, spawnflags=1, angle=(k * 7) % 20, skin=k % 3)
                k += 1
    for (x, y) in ((2190, -100), (2190, 100), (2220, -128)):
        ent("vr_barrel", x, y, LOW + 18, skin=k % 3)
        k += 1
    banner(N.join(["LESSON 11: FIRE", "", "Take a torch off the wall: {btn:grip}grip it.", "Set the crates alight and watch it spread.",
                   "Enemies burn too. So do you: careful!"]), r["x0"] + 4, -192, LOW + 118, 0, "0.45")  # (facing the door in)
    tip("t2_torch_take", "{btn:grip}Grip a torch and pull it off the wall.", 2272, r["y0"] + 24, LOW + 64, 160)
    tip("t2_burn", "Touch the crates with the flame" + N + "or hit them with the torch.", 2200, 0, LOW + 64, 160)
    # ---- beyond: the nailgun
    r = R11B
    room("room11b", r["x0"], r["y0"], r["x1"], r["y1"], LOW, LOW + 256, bands(TX["panel"]))
    skylight(1792, -64, 1920, 64, LOW + 256)
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], LOW + 256, 2, 2, 220)
    for (side, x, y) in (("-x", r["x0"], -128), ("-x", r["x0"], 128)):
        wall_torch(out, side, x, y, LOW + 64)
    table(out, 1760, 192, 1920, 232, LOW, 36)
    ent("weapon_nailgun", 1792, 208, LOW + 40, spawnflags=ITEM_RESTS)
    for x in (1856, 1888):
        item("item_spikes", x, 208, LOW + 40)
    restock("item_spikes", 1872, 208, LOW + 40, count=2, distance=128, wait=6)
    restock("weapon_nailgun", 1792, 208, LOW + 40, distance=128, wait=8, contentsflags=ITEM_RESTS)
    banner(N.join(["LAVA NAILS", "Fire nails through a torch's flame:", "they come out burning.",
                   "(Dissolution of Eternity's lava nails)"]), 1840, r["y1"] - 4, LOW + 120, 270, "0.42")
    tip("t2_lavanails", "Hold a torch in front of the nailgun" + N + "and fire through the flame.", 1840, 200,
        LOW + 70, 180)
    d = doorway("room11_exit", 1792, r["y0"] - 16, 1920, r["y0"], LOW, out)
    sliding_door(d, None)


# ---- Room 12: the arena (a courtyard). The door shuts, a countdown, three waves; then the way out to the teleporter.
R12 = dict(x0=256, y0=-1536, x1=1408, y1=-384)
PIT = ((640, -1152), (1024, -768))
ARENA_POOL = ((704, -1120), (960, -992))
MEZZ_N = ((256, -512), (1408, -384))
MEZZ_W = ((256, -1408), (384, -512))
MEZZ_Z = LOW + 176
MEZZ_N_GAP = (688, 768)  # the north mezzanine railing's gap over its ladder (x 704-752)


def build_room12():
    out = group("room12")
    # the hall from lesson 14's room (its north-west doorway) up to the arena's door (tutorial5: lessons 12-14 now
    # come between room 11b and here; were hall_12a down from room 11b's door and hall_12b west to this door)
    # room 14's walls and their texture alignment: its west wall runs on into the hall's (the author, 2026-11-23: two
    # wall textures that did not match there)
    air("hall_15", (HALL15[0], HALL15[1], LOW), (HALL15[2], HALL15[3], LOW + 160), style=bands(TX["panel"]),
        align=((R14["x0"], R14["y0"]), (R14["x1"], R14["y1"])))
    r = R12
    room("room12", r["x0"], r["y0"], r["x1"], r["y1"], LOW, 400, COURT).windows = (272, 416)
    d = doorway("room12_in", r["x1"], -656, r["x1"] + 16, -528, LOW, out)
    # the door stays open until he is in, then shuts (START_OPEN, used once)
    sliding_door(d, "r12_shut", keys={"spawnflags": 1}, wait=-1)
    # The arena's checkpoint, in the hall before its door (was 1340 -592, inside): SAVE (QC info_vr_checkpoint's flag
    # 1): taken, the game is saved; a death in the arena loads that save, the arena as it was before and the player
    # here with what he had (his note vrtutorial_2026-11-22_15-34-20: "autosaved before the arena").
    ent("info_vr_checkpoint", 1488, -624, LOW + 24, angle=180, distance=64, targetname="cp15", spawnflags=1,
        message="Saved. If you die in the arena," + N + "you come back here.")
    # the mezzanines (structural), their ladders
    for lo, hi in (MEZZ_N, MEZZ_W):
        SOLIDS.append(((lo[0], lo[1], LOW), (hi[0], hi[1], MEZZ_Z)))
    for z in range(16, MEZZ_Z - LOW, 20):
        out.append(cylinder((704, -519, LOW + z), (752, -519, LOW + z), 1.75, 8, TX["rung"]))
        out.append(cylinder((391, -1000, LOW + z), (391, -952, LOW + z), 1.75, 8, TX["rung"]))
    # (on the north mezzanine's edge, its posts 0.5 in from it: at -520 it stood 8 out, in the air off the ledge; the
    # author, 2026-10-10: "detached from the actual ledge")
    # A gap where the ladder (x 704-752) arrives, 16 clear each side of it: the climb's top step leads straight on
    # (the author, 1.0.1: the railing over the ladder's top made him climb over it). West of it posts every 76 (304
    # long: whole-unit posts), east of it every 64 as before.
    for x0, x1, every in ((384, MEZZ_N_GAP[0], 76), (MEZZ_N_GAP[1], 1408, 64)):
        railing(out, (x0, MEZZ_N[0][1] + 2), (x1, MEZZ_N[0][1] + 2), MEZZ_Z, 36, every)
    # the pit, its stairs, the pool at its bottom
    (px0, py0), (px1, py1) = PIT
    air("arena_pit", (px0, py0, LOW - 128), (px1, py1, LOW), style=bands(TX["panel5"]))
    for i in range(8):
        SOLIDS.append(((768, py1 - 24 * (i + 1), LOW - 128), (896, py1 - 24 * i, LOW - 16 * (i + 1))))
    (qx0, qy0), (qx1, qy1) = ARENA_POOL
    air("arena_pool", (qx0, qy0, LOW - 240), (qx1, qy1, LOW - 128), kind="pool")
    WATER.append(((qx0, qy0, LOW - 240), (qx1, qy1, LOW - 140)))
    for (a, b) in (((px0, py0 - 8), (px1, py0 - 8)), ((px0 - 8, py0), (px0 - 8, py1)),
                   ((px1 + 8, py0), (px1 + 8, py1))):
        railing(out, a, b, LOW, 36)
    # cover: blocks and crates
    for (x, y, w, h) in ((1152, -1296, 64, 64), (448, -800, 64, 96), (1200, -896, 96, 48), (496, -1344, 48, 48)):
        SOLIDS.append(((x, y, LOW), (x + w, y + w, LOW + h)))
    for (x, y, sk) in ((1100, -760, 0), (1140, -760, 1), (1120, -720, 2), (600, -1460, 0), (420, -1200, 1)):
        ent("vr_crate", x, y, LOW + 2, angle=RND.randrange(30), skin=sk)
    for (x, y) in ((1300, -1450), (1330, -1430), (300, -650)):
        ent("vr_barrel", x, y, LOW + 18)
    # weapons and supplies by the entrance; health round the walls
    table(out, 1352, -800, 1392, -672, LOW, 36)
    ent("weapon_shotgun", 1368, -700, LOW + 40, angle=90, spawnflags=ITEM_RESTS)
    ent("weapon_nailgun", 1368, -768, LOW + 40, angle=90, spawnflags=ITEM_RESTS)
    table(out, 1352, -960, 1392, -832, LOW, 36)
    for (cls, y) in (("item_shells", -856), ("item_spikes", -896), ("item_rockets", -936)):
        item(cls, 1368, y, LOW + 40)
    restock("item_shells", 1368, -856, LOW + 40, distance=32, wait=10)
    restock("item_spikes", 1368, -896, LOW + 40, distance=32, wait=10)
    restock("weapon_shotgun", 1368, -700, LOW + 40, distance=128, wait=10, contentsflags=ITEM_RESTS)
    for (x, y) in ((300, -1500), (1370, -1500), (448, -560), (830, -1110)):
        item("item_health", x, y, LOW + 2)
    restock("item_health", 1370, -1500, LOW + 2, distance=96, wait=15)
    item("item_health", 330, -460, MEZZ_Z + 2, spawnflags=2)  # a megahealth on the mezzanine
    for x in (512, 832, 1152):
        wall_lamp(out, "-y", x, r["y0"], LOW + 140, 180)
    # the fight: shut the door, count down, three waves (QC func_vr_spawner: each fires its target when its monsters
    # are dead; a trigger_counter per wave)
    # (well in: the weapons' tables by the door are taken first)
    trigger("r12_enter", (1024, -768, LOW), (1152, -512, LOW + 96), target="r12_go")
    ent("trigger_relay", 1300, -600, LOW + 40, targetname="r12_go", target="r12_shut")
    for i, (msg, t) in enumerate((("Get ready...", 1), ("3", 3), ("2", 4), ("1", 5), ("FIGHT!", 6))):
        k = {"targetname": "r12_go", "delay": t, "message": msg}
        if msg == "FIGHT!":
            k["target"] = "r12_w1"
        ent("trigger_relay", 1300, -600, LOW + 48 + 8 * i, **k)
    # (all on the floor: one up on a mezzanine could keep out of sight and hold the wave up)
    # (the author, 2026-10-11: "just a little bit easier": two dogs fewer, 9 monsters, not 11: wave 2's from the far
    # side of the pit (the one that could strand in it) and wave 3's, which came at him while both enforcers shot)
    waves = [
        [(0, 1200, -1300, 135), (0, 450, -1200, 45), (0, 830, -620, 270)],
        [(0, 440, -640, 0), (7, 1300, -1000, 180), (0, 1100, -620, 270)],
        [(8, 440, -900, 0), (8, 1220, -1100, 180), (0, 830, -1450, 90)],
    ]
    for w, spawns in enumerate(waves):
        name = "r12_w%d" % (w + 1)
        for (mon, x, y, a) in spawns:
            z = LOW
            ent("func_vr_spawner", x, y, z + 32, weapon=mon, angle=a, spawnflags=2, targetname=name,
                target=name + "_done")
        nxt = "r12_w%d" % (w + 2) if w + 1 < len(waves) else "r12_won"
        ent("trigger_counter", 830, -900, LOW + 64, count=len(spawns), targetname=name + "_done", spawnflags=1,
            target=name + "_next")
        k = {"targetname": name + "_next", "delay": 3, "target": nxt}
        if w + 1 < len(waves):
            k["message"] = "Wave %d!" % (w + 2)
        ent("trigger_relay", 830, -900, LOW + 72, **k)
    ent("trigger_relay", 830, -900, LOW + 80, targetname="r12_won", target="r12_exit",
        message="Arena cleared! The way out is open.")
    banner(N.join(["LESSON 15: THE ARENA", "", "When you step in, the door shuts", "and enemies come in waves.",
                   "Use the weapons on the tables!"]), 1400, -800, LOW + 130, 180, "0.45")
    tip("t2_arena", "Take a gun and ammunition here" + N + "before you step further in.", 1340, -760, LOW + 70,
        200)
    # the way out: to the teleporter room
    d = doorway("room12_exit", 768, r["y0"] - 16, 896, r["y0"], LOW, out)
    sliding_door(d, "r12_exit")
    room("teleporter", 640, -1856, 1024, -1552, LOW, LOW + 224, bands(TX["panel"]))
    lamp_grid(out, 640, -1856, 1024, -1552, LOW + 224, 2, 1, 220)
    # the teleporter: a frame on the south wall, its surface, the changelevel to the hub
    gx0, gx1, gy = 768, 896, -1856
    dbox(out, (gx0 - 16, gy, LOW), (gx0, gy + 16, LOW + 144), TX["strip_v"])
    dbox(out, (gx1, gy, LOW), (gx1 + 16, gy + 16, LOW + 144), TX["strip_v"])
    dbox(out, (gx0 - 16, gy, LOW + 128), (gx1 + 16, gy + 16, LOW + 144), TX["lintel"])
    dbox(out, (gx0, gy, LOW), (gx1, gy + 4, LOW + 128), TX["black"])   # (the void behind the translucent surface)
    surf = mapgeom.box(gx0, gy + 4, LOW, gx1, gy + 12, LOW + 128, mapgeom.Tex(TX["teleport"]))
    bent("func_illusionary", [surf])
    trigger("to_hub", (gx0, gy, LOW), (gx1, gy + 24, LOW + 128), "trigger_changelevel", map="vrstart", spawnflags=1)
    light(832, -1830, LOW + 64, 250, "0.8 0.6 1")
    banner(N.join(["WELL DONE!", "You know the basics. The teleporter", "takes you to the hub: the campaigns,",
                   "the settings, the firing range."]), 832, gy + 20, LOW + 176, 90, "0.45")


# ---- tutorial5: lessons 12-14 (the arena became 15), between room 11b and the arena: blades; bash and batting; ropes
# and armour. Written last (late(): the playthrough's edict numbers kept). archive/ROUND25.md, "tutorial5".
R12B = dict(x0=1664, y0=-816, x1=2176, y1=-304)   # blades: through room 11b's south door
R13 = dict(x0=2192, y0=-880, x1=2832, y1=-368)    # bash and batting: east of it
R14 = dict(x0=1424, y0=-1408, x1=2448, y1=-896)   # ropes and armour: south of both
HALL15 = (1424, -880, 1552, -528)                 # x0, y0, x1, y1: room 14's north-west doorway up to the arena's door
R12B_TARGET = 1920       # x: the throwing target, high on room 12b's south wall
R13_PIT = (2448, 2640)   # x: the deadly pit across room 13 ...
R13_BRIDGE = (-672, -576)  # ... its bridge (y)
R14_PIT = (1792, 2048)   # x: the pit across room 14 (192 deep); the rope and the chain 8 out from its east edge (in reach)
R14_ROPE_X = R14_PIT[1] - 8
R14_ROPE_Y = (-1104, -1200)  # the rope's y, the chain's
R14_ROPE_TOP = LOW + 438     # (just under the beam they hang from; the ceiling at LOW + 448)


def build_room12b():
    out = group("room12b")
    r = R12B
    room("room12b", r["x0"], r["y0"], r["x1"], r["y1"], LOW, LOW + 256, bands(TX["panel4"]))
    checkpoint("cp12", 1856, -376, LOW, 270)
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], LOW + 256, 2, 2, 210)
    # a sword, a dagger and an axe on a table by the west wall, more as they go
    tx = r["x0"] + 46   # (10 in from the table's front: in reach of a player at it)
    table(out, r["x0"] + 16, -608, r["x0"] + 56, -416, LOW, 36)
    for (cls, y, keys) in (("weapon_knight_sword", -448, {}), ("weapon_dagger", -512, {"targetname": "r12_dagger"}),
                           ("weapon_axe", -576, {})):
        ent(cls, tx, y, LOW + 40, angle=90, **keys)
        restock(cls, tx, y, LOW + 40, distance=48, wait=6)
    # a training dummy to cut and stab (QC vr_dummy: it takes no harm and shows every hit)
    ent("vr_dummy", 1920, -560, LOW + 24, angle=90)
    # the target: high on the south wall, out of reach (a button: a thrown axe presses it, as a thrown rock does)
    bx = R12B_TARGET
    dbox(out, (bx - 48, r["y0"], LOW + 128), (bx + 48, r["y0"] + 2, LOW + 224), TX["hazard"])
    button("THROW" + N + "HERE", None, bx, r["y0"] + 2, LOW + 176, 270, depth=8, size=64, target="r12b_open",
           wait="-1", scale="0.25")
    banner(N.join(["LESSON 12: BLADES", "", "Swing the edge hard: it cuts.", "Thrust the point: it sticks in.",
                   "{btn:grip}Grip the handle again to pull it out.", "", "{btn:b}B ({btn:y}Y on the off hand) turns the blade",
                   "point down: a reverse grip.", "", "Throw an axe into the target to go on."]),
           1760, r["y0"] + 4, LOW + 112, 90, "0.45")
    tip("t3_blades", "Take a blade by its handle and swing" + N + "the edge through the dummy.", tx + 40, -512,
        LOW + 60, 160)
    tip("t3_stab", "Thrust the point in: it sticks." + N + "{btn:grip}Grip the handle again to pull it out.", 1920, -520,
        LOW + 60, 110)
    # on the dagger once it is in a hand (GRABBED 16, ANYANGLE 4)
    tip("t3_reverse", "{btn:b}B ({btn:y}Y on the off hand) turns the dagger" + N + "point down, for stabbing down.", tx, -512,
        LOW + 40, 150, target="r12_dagger", flags=4 | 16, delay=0)
    tip("t3_axe", "Throw the axe at the target: swing and" + N + "let go. {btn:grip}Grip it to pull it back out.", bx, -690,
        LOW + 60, 160)
    d = doorway("room12b_exit", r["x1"], -512, r["x1"] + 16, -384, LOW, out)
    sliding_door(d, "r12b_open")
    # Bayonets: a second table on the left (the east wall, south of the door), a shotgun, a nailgun, two bayonets and
    # two daggers on it and a board on putting them on and taking them off (the author, 2026-11-30: "add another table
    # on the left hand side that explains bayonets ... a shotgun, a nailgun, two normal bayonets, two daggers").
    # (late(): after every other entity, the playthrough's edict numbers kept)
    bx0 = r["x1"] - 56
    table(out, bx0, -784, r["x1"] - 16, -560, LOW, 36)
    with late():
        ex = bx0 + 10   # (10 in from the table's front, as the blades')
        ent("weapon_shotgun", ex + 6, -600, LOW + 40, angle=90, spawnflags=ITEM_RESTS)
        ent("weapon_nailgun", ex + 6, -672, LOW + 40, angle=90, spawnflags=ITEM_RESTS)
        for y, cls in ((-724, "vr_bayonet"), (-760, "weapon_dagger")):
            for x in (ex, ex + 16):
                ent(cls, x, y, LOW + 40, angle=90)
        banner(N.join(["BAYONETS", "", "Hold a bayonet to the front of a gun,", "pointing the way the gun points:",
                       "it snaps on. Daggers go on the shotguns.", "", "Stab with it: it sticks in, and the gun",
                       "still fires.", "", "TAKE IT OFF: {btn:grip_l}grip it with your free hand", "and press {btn:b}B ({btn:y}Y on the off hand)."]),
               r["x1"] - 4, -672, LOW + 116, 180, "0.42")


def build_room13():
    out = group("room13")
    r = R13
    room("room13", r["x0"], r["y0"], r["x1"], r["y1"], LOW, LOW + 256, bands(TX["panel2"]))
    checkpoint("cp13", 2256, -448, LOW, 0)
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], LOW + 256, 3, 2, 210)
    # the pit across the room, deadly (an enemy shoved in dies; so would he), a bridge over it, no railings
    px0, px1 = R13_PIT
    by0, by1 = R13_BRIDGE
    for (name, y0, y1) in (("r13_pit_s", r["y0"], by0), ("r13_pit_n", by1, r["y1"])):
        air(name, (px0, y0, LOW - 128), (px1, y1, LOW), style=bands(TX["panel5"]))
        trigger(name + "_hurt", (px0, y0, LOW - 128), (px1, y1, LOW - 96), "trigger_hurt", dmg=1000)
        for x in (px0 - 8, px1):
            hazard_edge(out, (x, y0, LOW), (x + 8, y1, LOW + 1))
    for y in (by0, by1 - 8):
        hazard_edge(out, (px0, y, LOW), (px1, y + 8, LOW + 1))
    # the enemy: an armed grunt with an axe (func_vr_spawner's vr_spawn_arm, a weapon code) from the far side
    ent("func_vr_spawner", 2768, -624, LOW + 32, weapon=0, vr_spawn_arm=2, angle=180, spawnflags=3,
        targetname="r13_spawn", target="r13_open", message="Finish this one first.")
    trigger("r13_start", (r["x0"], r["y0"], LOW), (px0 - 64, r["y1"], LOW + 96), target="r13_spawn", delay=4)
    button("ANOTHER" + N + "ENEMY", None, r["x0"], -800, LOW + 52, 180, target="r13_spawn", size=20)
    # batting and catching: a spike and a grenade fired at him from the east wall (QC trap_vr_shooter), a second
    # after he presses their buttons
    ent("trap_vr_shooter", r["x1"] - 16, -448, LOW + 56, targetname="r13_spike", style=0)
    ent("trap_vr_shooter", r["x1"] - 16, -416, LOW + 80, targetname="r13_grenade", style=1)
    button("SPIKE", None, 2272, r["y1"], LOW + 52, 90, target="r13_spike", size=20, delay=1)
    button("GRENADE", None, 2368, r["y1"], LOW + 52, 90, target="r13_grenade", size=20, delay=1)
    item("item_health", 2232, -840, LOW + 2)
    restock("item_health", 2232, -840, LOW + 2, distance=64, wait=10)
    banner(N.join(["LESSON 13: BASH AND BAT", "", "BASH: hold a weapon level across (a guard)",
                   "and push forward hard. An open hand shoves.", "Shove the enemy off the bridge!",
                   "Or disarm it: {btn:grip}grip its axe and pull.", "", "BAT: press for a spike, swing through it.",
                   "Press for a grenade: catch it, throw it back."]), 2320, r["y1"] - 4, LOW + 150, 270, "0.42")
    tip("t3_bash", "From a guard (a weapon level across)," + N + "push hard: a bash. Shove it off!", px0 - 48,
        -624, LOW + 60, 220)
    tip("t3_disarm", "Disarm it: {btn:grip}grip its axe and pull hard." + N + "It holds on: a tug of war.", px0 - 48, -624,
        LOW + 40, 300, delay=3, trig="r13_spawn")
    tip("t3_bat", "Swing your weapon or fist through" + N + "the spike to send it back.", 2272, -420, LOW + 60, 160,
        delay=0, trig="r13_spike")
    tip("t3_catch", "Catch the grenade with an empty hand" + N + "and throw it back before it bursts.", 2368, -420,
        LOW + 40, 160, delay=0, trig="r13_grenade")
    d = doorway("room13_exit", 2208, r["y0"] - 16, 2336, r["y0"], LOW, out)
    sliding_door(d, "r13_open")


def build_room14():
    out = group("room14")
    r = R14
    room("room14", r["x0"], r["y0"], r["x1"], r["y1"], LOW, LOW + 448, bands(TX["panel"]))
    checkpoint("cp14", 2272, -960, LOW, 270)
    lamp_grid(out, r["x0"], r["y0"], r["x1"], r["y1"], LOW + 448, 4, 2, 300)
    # the pit across the room (192: no climbing out but by the ladder up its near wall; no fall damage)
    px0, px1 = R14_PIT
    air("r14_pit", (px0, r["y0"], LOW - 192), (px1, r["y1"], LOW), style=bands(TX["panel5"]))
    for x in (px0 - 8, px1):
        hazard_edge(out, (x, r["y0"], LOW), (x + 8, r["y1"], LOW + 1))
    # (the author, 2026-11-26: the pit and its rope too dark; the ceiling's lamps light it 600 down and a rope is lit
    # as the floor under it) lamps on the pit's walls, half way down, and on the room's long walls by the rope
    for y in (r["y0"] + 96, (r["y0"] + r["y1"]) / 2, r["y1"] - 96):
        wall_lamp(out, "-x", px0, y, LOW - 96, 200)
        if not (y - 40 < -1304 < y + 40):   # (not over the ladder at y -1328..-1280)
            wall_lamp(out, "+x", px1, y, LOW - 96, 200)
    for side, y in (("-y", r["y0"]), ("+y", r["y1"])):
        wall_lamp(out, side, (px0 + px1) / 2, y, LOW + 160, 220)
    ly0, ly1 = -1328, -1280   # (rungs every 20 from 16, 7 off the wall, between two stiles: room 3's)
    for z in range(16, 192, 20):
        out.append(cylinder((px1 - 7, ly0, LOW - 192 + z), (px1 - 7, ly1, LOW - 192 + z), 1.75, 8, TX["rung"]))
    for y in (ly0 - 4, ly1):
        dbox(out, (px1 - 10, y, LOW - 192), (px1, y + 4, LOW + 24), TX["rung"])
    # the rope and the chain, from a beam under the ceiling (QC vr_rope, vr_chain: ROPES.md); their ends over the pit
    dbox(out, (R14_ROPE_X - 8, r["y0"], LOW + 440), (R14_ROPE_X + 8, r["y1"], LOW + 448), TX["lamp_frame"])
    ent("vr_rope", R14_ROPE_X, R14_ROPE_Y[0], R14_ROPE_TOP, rope_length=430, rope_thickness=2)
    ent("vr_chain", R14_ROPE_X, R14_ROPE_Y[1], R14_ROPE_TOP, rope_length=430)
    banner(N.join(["LESSON 14: ROPES", "", "{btn:grip}Grip the rope with both hands", "and step off: you hang on it.",
                   "Pull down to climb, push up to slide.", "Push the {btn:stick_l}stick to swing it higher,",
                   "then jump to let go and fly across.", "", "Fall in? The ladder brings you back up."]),
           2272, r["y0"] + 4, LOW + 140, 90, "0.45")
    tip("t3_rope", "{btn:grip}Grip the rope, step off the edge, push" + N + "the {btn:stick_l}stick to swing, then jump.", px1 + 32,
        R14_ROPE_Y[0], LOW + 60, 150)
    # armour past the pit, before the arena
    table(out, 1536, -1392, 1664, -1352, LOW, 36)
    item("item_armor1", 1600, -1372, LOW + 40)
    restock("item_armor1", 1600, -1372, LOW + 40, distance=64, wait=10)
    banner(N.join(["ARMOUR", "", "Take it and hold it to your chest,", "then let go: you wear it.",
                   "(Only if it beats what you wear.)"]), 1600, r["y0"] + 4, LOW + 120, 90, "0.45")
    tip("t3_armor", "Hold the armour to your chest" + N + "and let go to put it on.", 1600, -1340, LOW + 60, 150)
    doorway("room14_exit", HALL15[0], r["y1"], HALL15[2], r["y1"] + 16, LOW, out)


def build_lessons_12_14():
    with late():
        build_room12b()
        build_room13()
        build_room14()
        # disarming (always on), where the first armed grunt comes: lesson 7's, once it is out
        tip("t2_disarm", "Or disarm it: {btn:grip}grip its rifle while it" + N + "lives and pull hard.", 5216, 720, LOW + 50,
            260, delay=4, trig="r7_spawn")
        # bullet time at the arena's fight, as its door shuts (one tip; the hall's board says how)
        tip("t3_bullettime", "Too many at once? Double-tap your" + N + "wrist gadget: bullet time.", 1100, -640,
            LOW + 60, 400, delay=3, trig="r12_go")


# ---- The music and the welcome. Quake's CD tracks (id1's, Nine Inch Nails' soundtrack: 2 to 11; only references:
# they play from the player's own Quake, its music folders, at his music volume; none there: silence). The author asked
# (2026-10-10) for something atmospheric through the tutorial, something pumping in the arena, and back after it; then
# (2026-10-11) for Scourge of Armagon's "Ranger Infiltration" in the arena, when the player has it (else no change: the
# tutorial's track plays on). Its CD's track 4 (the soundtrack's third; the rerelease's hipnotic/music/track04.ogg).
MUSIC = 3                       # "Aftermath": an ambient drone, unsettling but calm (worldspawn's "sounds")
MUSIC_ARENA = 4                 # "Ranger Infiltration" ...
MUSIC_ARENA_FOLDER = "hipnotic" # ... Scourge of Armagon's own (target_vr_music's "music_folder")
WELCOME = ["Welcome to the tutorial!", "", "In this short level, you'll learn", "how to play Quake VR: UNLEASHED.", "",
           "You can skip the tutorial from the", "main menu's VR Hub (not recommended", "for first-time players)."]


def build_extras():
    # (written last, as late() has them: the playthrough's edict numbers stay as they were)
    with late():
        # the arena's track from the moment the door shuts (r12_go) until it is cleared (r12_won): the map's again
        ent("target_vr_music", 1300, -600, LOW + 96, targetname="r12_go", sounds=MUSIC_ARENA,
            music_folder=MUSIC_ARENA_FOLDER)
        ent("target_vr_music", 830, -900, LOW + 96, targetname="r12_won", sounds=0)
        # the welcome in the middle of the view as soon as he is in (before any tip: a tip waits 0.35 s), for 8 s (no
        # tip meanwhile: vr_tips.cpp)
        ent("target_vr_message", 96, 256, 64, message=N.join(WELCOME), wait=8, delay=0.1)
        # bullet time, before the arena (the author, 2026-10-10): on hall_15's north wall, ahead of him as he comes
        # up it (east of the arena's door). The gadget's gesture as vr_bullettime_tap_gesture 1 has it (shipped): a
        # double tap on its screen, by the other hand (or the butt of the gun in it); the meter
        # (vr_bullettime_duration, vr_bullettime_recharge) runs down and fills again.
        banner(N.join(["BULLET TIME", "", "Double-tap your wrist", "gadget's screen with your", "other hand: time slows",
                       "down. Double-tap again", "to stop it. It runs down:", "damaging enemies", "recharges it."]),
               1499, HALL15[3] - 4, LOW + 96, 270, "0.42")
        # the hall to the arena (hall_15): lamps (lit by nothing but the arena's door, it was near black)
        out = group("halls12")
        ceiling_lamp(out, 1488, -800, LOW + 160, 32, 64, 200)
        ceiling_lamp(out, 1488, -608, LOW + 160, 32, 64, 200)
        # lesson 1's hall, before its board: how to open the menu (1.0.1: a player's Pico under SteamVR had no menu
        # button reaching the game; vr_menu_button's stick chord does). Last of all, so that a 1.0.0 save's edicts
        # keep their numbers.
        tip("t1_menu", "The menu: the {btn:menu}menu button," + N + "or click both sticks ({btn:click_l}{btn:click_r}) together.", 520, 256, 60, 160)


def build_crouchtut():
    """crouchtut (2026-12-18, his words to a player: magnetic holsters "supposed to be explained in the tutorial", a
    crouch button, "I'll try to improve the tutorial explanations"): steps where the map has their props. Point
    entities only, written after every other (late(): a save's and the playthrough's edict numbers kept).
    tuttips (2026-12-20, his question: "I cannot find these in the tutorial map"): a walking player never saw most of
    them (out of the 35 degrees looked at, behind him, or a delay that asked for 10 s of looking at one spot). Those
    about no thing in a place show wherever he looks (flags=4, ANYANGLE); a delay runs from the trigger (vr_tips.cpp)."""
    with late():
        # lesson 1's room, by the menu's tip: the crouch (vr_crouch_button 1: the turning stick pulled down) and the
        # Spectator Camera for recording (flashobs' tip says the same where OBS runs)
        tip("t1_crouch", "CROUCH: pull the {btn:stick_r}right stick down;" + N + "again to stand. Running, it slides.",
            560, 400, 60, ANYWHERE, flags=4)
        tip("t1_spectator", "Recording a video? Switch on the" + N + "Spectator Camera (bottom left of the" + N +
            "menu); Recording settings tune it.", 1776, 704, 60, 300, flags=4)   # (the settings room)
        # lesson 7: the rifle's spent tell (oneusecues), once it is dead and the rifle's tip has been up a while
        tip("t2_oneuse", "Empty, a one-use gun sparks: let it" + N + "go. A chainsaw out of fuel sparks too," + N +
            "its cord hanging out.", 5216, 600, LOW + 40, 500, delay=12, trig="r7_dead", flags=4)
        # lesson 9, the dark course: the beam alerts enemies (flashobs: off at each level change)
        tip("t2_beam", "Careful: enemies see your beam and" + N + "come for it. It starts off on each" + N +
            "new level: switch it on when you need it.", 4380, 120, LOW + 40, 600, trig="r9_in", delay=6, flags=4)
        # lesson 12, blades: a chainsaw on the floor by the blades' table (its amber fuel screen, the dry cord)
        ent("weapon_chainsaw", R12B["x0"] + 40, -384, LOW + 28, angles="0 60 90", spawnflags=1,
            targetname="r12_chainsaw")   # (AS_PLACED, on its side, falling to the floor: at 8 up and any way
        # round it was sunk in the floor but for its handle: tuttips)
        tip("t3_chainsaw", "CHAINSAW: pull its cord to start it;" + N + "its amber screen is its fuel. Dry, it" + N +
            "sparks and its cord hangs out.", R12B["x0"] + 40, -384, LOW + 40, 200, flags=4)   # (seen from any angle, from the way in on)
        # lesson 13, the bridge: the kick (RTHUMB vr_kick) and the stomp (the kick looking down)
        tip("t3_kick", "KICK: click the {btn:click_r}right stick. Look" + N + "down at a fallen enemy and kick:" + N +
            "a stomp.", 2400, -540, LOW + 50, 400, delay=8, trig="r13_spawn", flags=4)


ROOMS = [build_room1, build_bend, build_room2, build_room3, build_room4, build_room5, build_room6, build_room7,
         build_room8, build_room9, build_room10, build_room11, build_room12, build_extras, build_lessons_12_14,
         build_crouchtut]


WORLD_KEYS = {
    "classname": "worldspawn", "mapversion": "220", "wad": ";".join(WADS),
    "_tb_mod": "hipnotic;rogue;quakevr", "message": "Quake VR: Tutorial", "worldtype": "2", "sounds": str(MUSIC),
    "sky": "qvrday", "light": "0", "_sunlight": "260", "_sunlight_mangle": "225 -55 0",
    "_sunlight_color": "1 0.96 0.88", "_sunlight2": "420", "_sunlight2_color": "0.6 0.72 1.0", "_bounce": "1",
    "_vr_debris": "0", "_vr_crates": "0", "_qvr_prelit": "1",
    # each start of the tutorial (map, the hub's button, the menu, a new game) shows every tip again, each once in that
    # play; a saved game of it keeps the tips its play has shown (the author, 2026-10-09: not every time he comes near)
    "_vr_tips_reset_on_start": "1",
}


def check_layout():
    """Air boxes of different rooms must not overlap (but a doorway, a pool or a shaft may touch its room), and rooms
    not joined by a doorway must keep a wall's thickness apart."""
    bad = 0
    rooms = [a for a in AIRS if a.kind != "door"]
    for i, a in enumerate(rooms):
        for b in rooms[i + 1:]:
            if overlaps((a.lo, a.hi), (b.lo, b.hi)):
                print("layout: %s overlaps %s" % (a.name, b.name))
                bad += 1
    if bad:
        sys.exit("layout: %d overlaps" % bad)


def brush_bounds(b):
    pts = [p for f in b.faces for p in f[:3]]
    return tuple(min(p[i] for p in pts) for i in range(3)), tuple(max(p[i] for p in pts) for i in range(3))


# The force grab's tokens' longest words (Quake/vr/vr_msgtokens.cpp forceGrabWords), for a board's size.
FG_WORDS = {"{fg:button}": "{btn:trigger}trigger", "{fg:catch}": "{btn:grip}Grip as it arrives.",
            "{fg:board}": "flick your hand up; {btn:grip}grip" + N + "as it reaches you to catch it.",
            "{fg:aim}": "turn your palm to", "{fg:Aim}": "Turn your palm to"}


def banner_bounds(k):
    """A func_worldtext_banner's board as a flat box (vr_text3d.cpp's boards: 8 units a character at scale 1, 1.2
    characters of margin and bezel round the text; its longest page)."""
    sc = float(k.get("worldtext_scale", "1"))
    # (both wordings as pages, a key as long as most: a mouse button's icon (2 columns) and its words, 'Left Click')
    # (a controller button's icon: 2 columns)
    text = k["worldtext"]
    for token, words in FG_WORDS.items():
        text = text.replace(token, words)
    text = re.sub(r"\{key:[^}]*\}", "  Left Click", text.replace("{flat}", "$"))
    text = re.sub(r"\{btn:[^}]*\}", "  ", text)
    pages = [pg.split(N) for pg in text.split("$")]
    cols = max(len(line) for pg in pages for line in pg)
    rows = max(len(pg) for pg in pages)
    hw, hh = 8 * sc * (cols / 2 + 1.2), 8 * sc * (rows / 2 + 1.2)
    x, y, z = (float(v) for v in k["origin"].split())
    across = 0 if int(k["angle"]) % 180 == 0 else 1
    lo, hi = [x, y, z - hh], [x, y, z + hh]
    lo[1 - across], hi[1 - across] = (x, y)[1 - across] - hw, (x, y)[1 - across] + hw
    lo[across], hi[across] = (x, y)[across] - 2, (x, y)[across] + 2
    return tuple(lo), tuple(hi)


def check_fixtures():
    """Nothing on a wall over a window: no fitting (detail brush), button, lamp or text board within 4 units of a
    window's frame; no text board over a doorway or its frame."""
    def grow(b, g):
        return tuple(v - g for v in b[0]), tuple(v + g for v in b[1])

    parts = {(tuple(map(float, lo)), tuple(map(float, hi))) for lo, hi in WINDOW_PARTS}
    bad = []
    things = [("%s brush" % name, brush_bounds(b)) for name, bs in DETAIL_GROUPS for b in bs]
    things += [("%s" % k["classname"], brush_bounds(b)) for k, bs in ENTS + LATE for b in bs]
    things += [("banner '%s'" % k["worldtext"][:24], banner_bounds(k)) for k, _ in ENTS + LATE
               if k["classname"] == "func_worldtext_banner"]
    for w in WINDOWS:
        wg = grow(w, 4)
        for what, b in things:
            if overlaps(b, wg) and (tuple(map(float, b[0])), tuple(map(float, b[1]))) not in parts:
                bad.append("%s at %s overlaps the window at %s" % (what, b[0], w[0]))
    doors = [a for a in AIRS if a.kind == "door"]
    for what, b in things:
        if not what.startswith("banner"):
            continue
        for d in doors:
            thin = 0 if d.hi[0] - d.lo[0] < d.hi[1] - d.lo[1] else 1
            lo, hi = list(d.lo), list(d.hi)
            lo[thin], hi[thin] = lo[thin] - 24, hi[thin] + 24
            lo[1 - thin], hi[1 - thin], hi[2] = lo[1 - thin] - 16, hi[1 - thin] + 16, hi[2] + 16
            if overlaps(b, (tuple(lo), tuple(hi))):
                bad.append("%s at %s overlaps the doorway %s" % (what, b[0], d.name))
    for line in bad:
        print("fixtures: " + line)
    if bad:
        sys.exit("fixtures: %d over windows or doorways" % len(bad))


def check_banners():
    """Every text board inside one room's air (not into a wall, floor or ceiling) and clear of everything else: no
    fitting (detail brush, painted arrow), block, brush entity (a button, a door; not a trigger), world menu panel or
    other board where it is (the author, 2026-12-06, the boards half as big again: "make sure that they still are in a
    position where they don't intersect with anything else or penetrate any geometry")."""
    rooms = [(a.lo, a.hi) for a in AIRS if a.kind != "door"]
    def deep(k):
        """Its board, deepened to the wall behind it (4 off it): over a vent or a lamp there is over it."""
        lo, hi = map(list, banner_bounds(k))
        thin = 0 if int(k["angle"]) % 180 == 0 else 1
        lo[thin], hi[thin] = lo[thin] - 1.9, hi[thin] + 1.9
        return tuple(lo), tuple(hi)
    boards = [(k, deep(k)) for k, _ in ENTS + LATE if k["classname"] == "func_worldtext_banner"]
    things = [("%s brush" % name, brush_bounds(b)) for name, bs in DETAIL_GROUPS for b in bs]
    things += [("painted arrow", brush_bounds(b)) for b in ILLUSION]
    things += [("block", s) for s in SOLIDS]
    things += [(k["classname"], brush_bounds(b)) for k, bs in ENTS + LATE for b in bs
               if not k["classname"].startswith("trigger")]
    for k, _ in ENTS + LATE:
        if k["classname"] == "func_vr_worldui":   # (its rows' height unknown here: 0.8 of its width)
            x, y, z = (float(v) for v in k["origin"].split())
            hw = float(k["width"]) / 2
            across = 0 if int(k["angle"]) % 180 == 0 else 1
            lo, hi = [x, y, z - 0.8 * hw], [x, y, z + 0.8 * hw]
            lo[1 - across], hi[1 - across] = (x, y)[1 - across] - hw, (x, y)[1 - across] + hw
            lo[across], hi[across] = (x, y)[across] - 2, (x, y)[across] + 2
            things.append(("world panel '%s'" % k["page"], (tuple(lo), tuple(hi))))
    bad = []
    for i, (k, b) in enumerate(boards):
        name = "banner '%s'" % k["worldtext"].split(N)[0][:32]
        if not any(all(r[0][j] <= b[0][j] and b[1][j] <= r[1][j] for j in range(3)) for r in rooms):
            bad.append("%s at %s, %s is not inside a room" % (name, b[0], b[1]))
        for what, t in things + [("banner '%s'" % k2["worldtext"].split(N)[0][:32], b2) for k2, b2 in boards[i + 1:]]:
            if overlaps(b, t):
                bad.append("%s at %s overlaps %s at %s" % (name, b[0], what, t[0]))
    for line in bad:
        print("banners: " + line)
    if bad:
        sys.exit("banners: %d in walls or over other things" % len(bad))


def write_map():
    t0 = time.time()
    for build in ROOMS:
        build()
    room_trims()
    check_layout()
    check_fixtures()
    check_banners()
    check_flat_wording()
    check_worldui_panels()
    mw = MapWriter()
    for lo, hi in carve():
        mw.world.append(mapgeom.box(lo[0], lo[1], lo[2], hi[0], hi[1], hi[2], piece_tex(lo, hi)))
    mw.world.extend(CURVED)
    for lo, hi in WATER:
        mw.world.append(mapgeom.box(lo[0], lo[1], lo[2], hi[0], hi[1], hi[2], mapgeom.Tex(TX["water"])))
    for lo, hi in CLIPS:
        mw.world.append(mapgeom.box(lo[0], lo[1], lo[2], hi[0], hi[1], hi[2], mapgeom.Tex(TX["clip"])))
    for name, brushes in DETAIL_GROUPS:
        if brushes:
            mw.detail(name).extend(brushes)
    if ILLUSION:
        mw.detail("painted", classname="func_detail_illusionary").extend(ILLUSION)
    for keys, brushes in ENTS + LATE:
        mw.add(keys, brushes)
    header = "// Game: Quake VR\n// Format: Valve\n// Written by Misc/quakevr/maps/vrtutorial_gen.py: edit that, not this.\n"
    mw.write(OUT, WORLD_KEYS, header)
    nb = len(mw.world) + sum(len(b) for _, b in mw.groups) + sum(len(b) for _, b in mw.entities)
    print("wrote %s: %d brushes (%d structural), %d entities (%.1f s)" % (OUT, nb, len(mw.world), len(mw.entities),
                                                                      time.time() - t0))


# Compiling (as vrstart_gen.py): qbsp 0.18.1 -bsp2, then 2.0's vis and light.
QBSP_ARGS = ["-bsp2"]
PRESETS = {
    "fast": dict(vis=["-fast"], light=["-lit", "-lux", "-lightgrid", "-lightgrid_dist", "128", "128", "128"]),
    "final": dict(vis=[], light=["-extra4", "-dirt", "-dirtscale", "1.5", "-dirtdepth", "96", "-bounce", "-lit", "-lux",
                                 "-lightgrid", "-lightgrid_dist", "64", "64", "64"]),
}


def compile_map(tools, work, preset, check=0, qbsp=DEFAULT_QBSP):
    """qbsp (0.18.1's), vis and light (ericw-tools 2.0 in `tools`) in `work`, the .bsp, .lit and .lux copied next to
    the .map. Prints each stage's time and its warnings; `check`: rays of the hole test (bsp_holes.py)."""
    os.makedirs(work, exist_ok=True)
    src = os.path.join(work, MAPNAME + ".map")
    bsp = os.path.join(work, MAPNAME + ".bsp")
    shutil.copyfile(OUT, src)
    pr = PRESETS[preset]
    cmds = [[qbsp, "-nopercent"] + QBSP_ARGS + ["-wadpath", ROOT, src, bsp],
            [os.path.join(tools, "vis.exe"), "-nolog", "-nopercent"] + pr["vis"] + [bsp],
            [os.path.join(tools, "light.exe"), "-nolog", "-nopercent"] + pr["light"] + [bsp]]
    total = time.time()
    for cmd in cmds:
        t0 = time.time()
        result = subprocess.run(cmd, capture_output=True, text=True)
        lines = (result.stdout + result.stderr).splitlines()
        name = os.path.basename(cmd[0])[:-4]
        warnings = [l for l in lines if ("WARNING" in l.upper() or "ERROR" in l.upper() or "LEAK" in l.upper()
                                         or "not found" in l or "couldn't create" in l.lower())]
        print("%s: exit %d (%.0f s)%s" % (name, result.returncode, time.time() - t0,
                                         "".join("\n  " + w_ for w_ in warnings[:15])))
        with open(os.path.join(work, name + ".log"), "w") as f:
            f.write("\n".join(lines))
        if result.returncode:
            sys.exit(1)
    print("compiled (%s) in %.0f s" % (preset, time.time() - total))
    for ext in (".bsp", ".lit", ".lux"):
        if os.path.exists(os.path.join(work, MAPNAME + ext)):
            shutil.copyfile(os.path.join(work, MAPNAME + ext), os.path.join(os.path.dirname(OUT), MAPNAME + ext))
    if check:
        subprocess.run([sys.executable, os.path.join(HERE, "bsp_holes.py"), bsp, "--rays", str(check), "--show", "10"])


def update_entities(work, qbsp=DEFAULT_QBSP):
    """Only the shipped .bsp's entities rewritten from the .map (qbsp -onlyents): point entities changed, the brushes
    not (the .lit and .lux stay as they are). Seconds instead of the final light's minutes."""
    os.makedirs(work, exist_ok=True)
    src = os.path.join(work, MAPNAME + ".map")
    bsp = os.path.join(work, MAPNAME + ".bsp")
    shipped = os.path.join(os.path.dirname(OUT), MAPNAME + ".bsp")
    shutil.copyfile(OUT, src)
    shutil.copyfile(shipped, bsp)
    result = subprocess.run([qbsp, "-onlyents", "-nopercent"] + QBSP_ARGS + ["-wadpath", ROOT, src, bsp],
                            capture_output=True, text=True)
    print("qbsp -onlyents: exit %d" % result.returncode)
    if result.returncode:
        print((result.stdout + result.stderr)[-2000:])
        sys.exit(1)
    # (Its entity lump only, into the shipped one: -onlyents drops the BSPX lumps, light's LIGHTGRID_OCTREE.)
    subprocess.run([sys.executable, os.path.join(HERE, "bsp_entities.py"), shipped, bsp], check=True)


def main():
    ap = argparse.ArgumentParser(
        description="Writes quakevr/maps/vrtutorial.map; with --compile also its .bsp, .lit and .lux (qbsp 0.18.1, "
                    "2.0's vis and light).",
        epilog="Presets (--preset): fast = vis -fast, light -lit -lux and a 128-unit light grid; final = full vis, "
               "light %s: the shipped build. Check a build for holes: --check 1000000 (bsp_holes.py)."
               % " ".join(PRESETS["final"]["light"]))
    ap.add_argument("--compile", action="store_true", help="also build the .bsp, .lit and .lux")
    ap.add_argument("--entities", action="store_true",
                    help="only rewrite the shipped .bsp's entities (qbsp -onlyents: point entities changed, no brushes)")
    ap.add_argument("--preset", choices=sorted(PRESETS), default="final", help="the compile preset (default: final)")
    ap.add_argument("--fast", action="store_true", help="the same as --preset fast")
    ap.add_argument("--check", type=int, default=0, metavar="RAYS", help="after compiling, the hole test with RAYS rays")
    ap.add_argument("--tools", default=DEFAULT_TOOLS, help="ericw-tools 2.0's folder (vis, light)")
    ap.add_argument("--qbsp", default=DEFAULT_QBSP, help="the qbsp.exe (0.18.1's)")
    ap.add_argument("--work", default=os.path.join(tempfile.gettempdir(), MAPNAME + "_build"))
    args = ap.parse_args()
    write_map()
    if args.entities:
        update_entities(args.work, args.qbsp)
    elif args.compile:
        compile_map(args.tools, args.work, "fast" if args.fast else args.preset, args.check, args.qbsp)


if __name__ == "__main__":
    main()
