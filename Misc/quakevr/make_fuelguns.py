#!/usr/bin/env python3
# make_fuelguns.py -- AD's fuelled guns as models of their own, built from the author's mockups (Vittorio, 2026-12-03:
# "make it look as similar and good as possible like the mockup"; then "a bit more detailed and refined, with very
# slightly higher-poly geometry, and real holes for the muzzle holes and the valve"):
#   poison  the fumigator's poison sprayer (progs/vr_poisonsprayer.mdl; review/poisonmodel/mockup.png)
#   flame   the pyro's flamethrower (progs/vr_flamethrower.mdl; review/flamemodel/mockup.png)
# Low-poly, faceted parts (lathed tubes, chamfered rings, boxes and bars, swept pipes; about 1000 triangles a gun) on one
# skin painted here texel by texel in the Quake palette (rusty iron, rivets, brass, red valves, hazard stripes, soot, the
# poison's olive liquid with its level, the flame bell's glowing throat in fullbright colours). Real holes: the models are
# MF_HOLEY (their skin's index 255 is see-through), so the nozzle's and the heat shield's holes are cut through (an inner
# wall or barrel seen behind them), the valve wheels are a rim and spokes with open gaps, and the flamethrower's pilot
# flame is a crossed card of fullbright flame with nothing round it.
#
# Laid in the AD rifle variants' model space (vr_adgunart.cpp: +x the barrel, +z up, +y the gun's left; the pistol grip
# about the origin as the burst rifle's is, its bottom about z -4.2) and packed from the same corner (x -29.9,
# y -6.170675, z -4.6: the scale_origin its weapon settings scale about), so slots 30/31's settings and the armed
# humanoids' grips hold them as they held the old recoloured rifle; the anchors printed go to quakevr/data/weapons.txt and
# vr_adgunart.cpp. vr_adgunart.cpp (variantFile) loads them for "progs/v_gruntgun.mdl#adv6" and "#adv7".
#
# Each part is drawn from its mockup's side view in its pixels (K units a pixel; the pistol grip's middle at the origin),
# so a part is easy to move against the picture.
#
# Usage: python Misc/quakevr/make_fuelguns.py [poison] [flame] [--out progs folder] [--skin preview prefix]
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import genguard  # noqa: E402
from mdlgen import Mesh, add, cross, dot, mul, norm, sub, write_mdl  # noqa: E402

REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
PALETTE = os.path.join(HERE, "blender", "addons", "quakevr_models", "palettes", "quake.pal")
CORNER = (-29.9, -6.170675, -4.6)  # v_gruntgun.mdl's (the AD variants') scale_origin
MF_HOLEY = 0x4000
DENSITY = 3.0  # texels a unit (the holed parts: twice that, their holes round)
SKIN_W = 320
SKIN_LIGHT = 0.8  # the painted colours' share kept in the skin (Quake's model light brightens a skin up to twice)
HOLE = "hole"  # a material's colour for a see-through texel (index 255)


# ---------------------------------------------------------------------------------------------------------------------
# Paint: colours 0..1 (a 4th item: "y" may use the palette's yellows, "g" its fullbright colours), noise, the palette.

def hash2(x, y, seed=0):
    h = (x * 374761393 + y * 668265263 + seed * 2147483647) & 0xFFFFFFFF
    h = ((h ^ (h >> 13)) * 1274126177) & 0xFFFFFFFF
    return ((h ^ (h >> 16)) & 0xFFFF) / 65535.0


def vnoise(x, y, seed=0):
    """Value noise (smooth) at (x, y) in its cells."""
    xi, yi = math.floor(x), math.floor(y)
    fx, fy = x - xi, y - yi
    fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
    a, b = hash2(xi, yi, seed), hash2(xi + 1, yi, seed)
    c, d = hash2(xi, yi + 1, seed), hash2(xi + 1, yi + 1, seed)
    return (a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy


def mix(a, b, t):
    return tuple(a[k] + (b[k] - a[k]) * t for k in range(3))


def shade(c, k):
    return tuple(min(1.0, max(0.0, c[k2] * k)) for k2 in range(3))


def load_palette():
    """Quake's palette (the Blender add-on's JASC copy: a header of 3 lines, then 256 "r g b" lines)."""
    lines = open(PALETTE).read().split("\n")[3:259]
    return [tuple(int(c) / 255.0 for c in line.split()) for line in lines]


class Quantizer:
    """Nearest palette colour, remembered. Lit colours: none of the blue-greys (32..47), the skin tones, purples, pinks
    and pink beiges (112..175), the grey-greens (176..191: cyan on a model), the yellows (192..207, unless asked for)
    or the blues; the fullbright ones (224..254) only when asked for."""

    def __init__(self):
        self.pal = load_palette()
        self.memo = {}
        lit = [i for i in range(1, 224) if not (32 <= i < 48 or 112 <= i < 208)]
        self.sets = {"": lit, "y": lit + list(range(192, 208)), "g": list(range(224, 255))}

    def __call__(self, c, kind=""):
        key = (kind,) + tuple(int(max(0.0, min(1.0, c[k])) * 63 + 0.5) for k in range(3))
        hit = self.memo.get(key)
        if hit is None:
            r, g, b = (key[k + 1] / 63.0 for k in range(3))
            best, bd = 0, 1e9
            for i in self.sets[kind]:
                p = self.pal[i]
                d = 2 * (p[0] - r) ** 2 + 4 * (p[1] - g) ** 2 + 3 * (p[2] - b) ** 2
                if d < bd:
                    best, bd = i, d
            hit = self.memo[key] = best
        return hit


# Materials: each a function (texel x, y in the skin, the surface's place) -> colour. `at` holds the surface's
# coordinates: for a lathe band `theta` (0..1 round its axis, 0 up), `r` (units from the axis), `s` (units along it),
# `t` (0..1 across the band), `seg` (the band's length), `R`; for a box face `a`, `b` (units across, along), `w`, `h`.
RUST = (0.40, 0.25, 0.15)
RUST_RED = (0.50, 0.24, 0.14)
IRON = (0.36, 0.33, 0.29)
DARK = (0.16, 0.13, 0.10)
BRASS = (0.66, 0.50, 0.24)
CREAM = (0.80, 0.76, 0.64)
RED = (0.60, 0.13, 0.07)
# (Quake's palette has no bright green: the liquid is its olive ramp (48..63), dithered)
LIQUID = (0.44, 0.50, 0.10)
LIQUID_DARK = (0.22, 0.27, 0.06)
GLASS = (0.47, 0.47, 0.22)
SOOT = (0.09, 0.08, 0.07)


def rusty(x, y, base=RUST, iron=IRON, seed=1, red=RUST_RED, redness=0.62):
    """Rusty iron: blotches of red-brown rust and brown over grey iron, crisp pits and flecks."""
    n = vnoise(x / 6.0, y / 6.0, seed) * 0.6 + vnoise(x / 2.5, y / 2.5, seed + 7) * 0.4
    c = mix(iron, base, min(1.0, max(0.0, (n - 0.12) * 1.8)))
    r = vnoise(x / 4.0, y / 4.0, seed + 17)
    if r > redness:
        c = mix(c, red, min(1.0, (r - redness) * 4.0))
    k = 0.88 + 0.24 * hash2(x, y, seed + 3)
    if hash2(x, y, seed + 11) > 0.94:
        k *= 0.55  # pits
    elif hash2(x, y, seed + 13) > 0.965:
        c = mix(c, (0.72, 0.42, 0.20), 0.6)  # bright flecks
    return shade(c, k)


def edged(c, at, px=1.0):
    """A dark line along a band's or face's edges, a light one inside it (its rims read crisply)."""
    if "t" in at:
        e = min(at["t"], 1 - at["t"]) * at["seg"] * DENSITY
    else:
        e = min(at["a"], at["w"] - at["a"], at["b"], at["h"] - at["b"]) * DENSITY
    if e < px:
        return shade(c, 0.5)
    if e < px * 2:
        return shade(c, 1.2)
    return c


def rivets(c, at, count, row=0.5, every=2.6):
    """Rivets round a band (`count` of them, in its row `row`) or along a face (one every `every` units)."""
    if "theta" in at:
        u = at["theta"] * count
        du = (u - round(u)) * (2 * math.pi * at["r"] / count) * DENSITY
        dv = (at["t"] - row) * at["seg"] * DENSITY
    else:
        u = at["a"] / every
        du = (u - round(u)) * every * DENSITY
        dv = (at["b"] - at["h"] * row) * DENSITY
    d = du * du + dv * dv
    if d < 1.6:
        return shade(mix(c, (0.66, 0.58, 0.46), 0.55), 1.4 if du + dv < 0 else 0.95)
    if d < 3.6 and du + dv > 0:
        return shade(c, 0.45)  # its shadow
    return c


def m_iron(x, y, at):
    return edged(rusty(x, y), at)


def m_iron_rivets(n, every=2.6):
    """Riveted iron: `n` rivets round a band, or one every `every` units along a face."""
    def f(x, y, at):
        return rivets(edged(rusty(x, y, seed=2), at), at, n, every=every)
    return f


def m_dark(x, y, at):
    return edged(rusty(x, y, base=(0.26, 0.18, 0.12), iron=(0.2, 0.19, 0.18), seed=4), at)


# Poison sprayer's metal: weathered olive-tinted iron with chemical patina and muted rust (consistent with its green
# hose and tank, distinct from the flamethrower's reddish-orange rust).
POISON_IRON = (0.24, 0.31, 0.15)
POISON_RUST = (0.27, 0.31, 0.11)
POISON_PATINA = (0.35, 0.27, 0.12)


def m_poison_iron(x, y, at):
    return edged(rusty(x, y, base=POISON_RUST, iron=POISON_IRON, seed=1, red=POISON_PATINA, redness=0.68), at)


def m_poison_rivets(n, every=2.6):
    """Riveted weathered-green iron for the poison sprayer."""
    def f(x, y, at):
        return rivets(edged(rusty(x, y, base=POISON_RUST, iron=POISON_IRON, seed=2, red=POISON_PATINA, redness=0.68), at),
                      at, n, every=every)
    return f


def m_poison_dark(x, y, at):
    return edged(rusty(x, y, base=(0.18, 0.21, 0.13), iron=(0.14, 0.18, 0.13), seed=4, red=POISON_PATINA, redness=0.78), at)


def m_soot(x, y, at):
    return shade(mix(SOOT, (0.2, 0.15, 0.1), vnoise(x / 3.0, y / 3.0, 61)), 0.9 + 0.2 * hash2(x, y, 62))


def m_brass(x, y, at):
    return edged(rusty(x, y, base=(0.48, 0.30, 0.14), iron=BRASS, seed=6), at)


def holes_grid(at, rows, round_, size, row0=0.0, row1=1.0, stagger=True):
    """How near this place of a band is to the middle of one of its holes (`rows` rows between t row0..row1,
    `round_` round it; `size` the hole's share of its cell): 0 its middle, 1 its edge, more outside."""
    if not row0 <= at["t"] <= row1:
        return 9.0
    v = (at["t"] - row0) / (row1 - row0) * rows
    u = at["theta"] * round_ + (0.5 * (int(v) % 2) if stagger else 0.0)
    cu = 2 * math.pi * at["r"] / round_
    cv = at["seg"] * (row1 - row0) / rows
    du, dv = (u % 1.0 - 0.5) * cu, (v % 1.0 - 0.5) * cv
    return math.sqrt(du * du + dv * dv) / (0.5 * size * min(cu, cv))


def m_holed(base, rows, round_, size=0.62, row0=0.0, row1=1.0, stagger=True):
    """A surface cut by round holes (see-through), each with a dark lip."""
    def f(x, y, at):
        d = holes_grid(at, rows, round_, size, row0, row1, stagger)
        if d < 1.0:
            return HOLE
        c = base(x, y, at)
        return shade(c, 0.5) if d < 1.3 else c
    return f


def m_bell_poison(x, y, at):
    return edged(rusty(x, y, base=POISON_RUST, iron=(0.24, 0.32, 0.14), seed=8, red=POISON_PATINA, redness=0.68), at)


def m_mouth(ring_holes, ring_at, hole):
    """A nozzle's face: a disc with a ring of round holes and one in the middle, cut through."""
    def f(x, y, at):
        ang = at["theta"] * 2 * math.pi
        px, py = at["r"] * math.sin(ang), at["r"] * math.cos(ang)
        c = rusty(x, y, base=(0.36, 0.24, 0.12), iron=(0.42, 0.33, 0.2), seed=9)
        pts = [(0.0, 0.0)] + [(ring_at * math.sin(2 * math.pi * i / ring_holes), ring_at * math.cos(2 * math.pi * i / ring_holes))
                              for i in range(ring_holes)]
        for hx, hy in pts:
            d = math.hypot(px - hx, py - hy)
            if d < hole:
                return HOLE
            if d < hole + 0.3:
                return shade(c, 0.45)
        return c
    return f


def m_glass(level):
    """A glass tube: olive liquid up to `level` (-1 bottom .. 1 top), pale olive glass above, a highlight."""
    def f(x, y, at):
        z = math.cos(at["theta"] * 2 * math.pi)
        wave = 0.08 * math.sin(at["s"] * 1.7 + 0.5)
        if z < level + wave:
            n = vnoise(x / 3.0, y / 3.0, 21)
            c = mix(LIQUID_DARK, LIQUID, min(1.0, 0.35 + n * 0.9 + (z + 1) * 0.25))
            if z > level + wave - 0.12:
                c = shade(mix(c, (0.55, 0.58, 0.14), 0.6), 1.1)  # the surface
            return shade(c, 0.92 + 0.16 * hash2(x, y, 22))
        c = mix(GLASS, (0.36, 0.36, 0.16), vnoise(x / 4.0, y / 4.0, 23))
        if 0.55 < z < 0.75:
            c = mix(c, (0.64, 0.62, 0.34), 0.45)  # the highlight
        return shade(c, 0.92 + 0.12 * hash2(x, y, 24))
    return f


def m_red(x, y, at):
    c = mix(RED, (0.42, 0.10, 0.06), vnoise(x / 3.0, y / 3.0, 31))
    if hash2(x, y, 32) > 0.92:
        c = mix(c, RUST, 0.6)
    return edged(shade(c, 0.92 + 0.16 * hash2(x, y, 33)), at)


def m_dial(face, ticks=12, needle=0.36):
    """A pressure gauge's face: a cream dial, ticks, a red needle (and a short black hand), the brass bezel past
    `face`."""
    def f(x, y, at):
        R = at["R"]
        r, th = at["r"], at["theta"]
        if r > face * R:
            return m_brass(x, y, {"a": 5, "b": 5, "w": 10, "h": 10})
        c = shade(CREAM, 0.94 + 0.1 * hash2(x, y, 41))
        if r < 0.1 * R:
            return (0.1, 0.08, 0.06)
        if 0.62 * face * R < r < 0.9 * face * R and (th * ticks) % 1.0 < 0.2:
            return (0.12, 0.1, 0.08)  # the ticks
        if abs(((th - needle + 0.5) % 1.0) - 0.5) < 0.025 and r < 0.75 * face * R:
            return (0.6, 0.08, 0.05)  # the needle
        if abs(((th - needle - 0.42 + 0.5) % 1.0) - 0.5) < 0.03 and r < 0.5 * face * R:
            return (0.1, 0.08, 0.06)  # the short hand
        return c
    return f


def m_hose(rib, colour=(0.16, 0.24, 0.10), light=(0.24, 0.32, 0.14)):
    def f(x, y, at):
        c = mix(colour, light, vnoise(x / 3.0, y / 3.0, 51))
        g = (at["s"] / rib) % 1.0
        if g < 0.22:
            c = shade(c, 0.55)
        elif g < 0.35:
            c = shade(c, 1.3)
        return shade(c, 0.88 + 0.2 * hash2(x, y, 52))
    return f


def m_hazard(period, other):
    """Worn diagonal yellow and black hazard stripes (yellow from the palette's yellows), rust breaking through, on a
    band's sides (its top and bottom `other`)."""
    def f(x, y, at):
        if abs(math.cos(at["theta"] * 2 * math.pi)) > 0.5:
            return other(x, y, at)
        p = (at["s"] + at["theta"] * 2 * math.pi * at["r"]) / period
        if vnoise(x / 2.5, y / 2.5, 71) > 0.75:
            return rusty(x, y, seed=72)
        if (p % 1.0) < 0.5:
            return shade((0.78, 0.62, 0.10), 0.88 + 0.2 * hash2(x, y, 73)) + ("y",)
        return shade((0.08, 0.07, 0.06), 0.88 + 0.2 * hash2(x, y, 73))
    return f


def m_flame_metal(soot=0.0):
    """The flamethrower's iron: orange-brown rust over dark iron, soot (`soot` its share) blotched over it."""
    def f(x, y, at):
        c = rusty(x, y, base=(0.48, 0.29, 0.15), iron=(0.40, 0.37, 0.33), seed=81, red=(0.60, 0.28, 0.12),
                  redness=0.55)
        if soot > 0 and vnoise(x / 3.0, y / 3.0, 82) < soot:
            c = mix(c, SOOT, 0.75)
        return edged(c, at)
    return f


def m_flame_rivets(n, soot=0.0, every=2.6):
    base = m_flame_metal(soot)

    def f(x, y, at):
        return rivets(base(x, y, at), at, n, every=every)
    return f


def m_canister(bands):
    """The fuel canister: rusty orange, red bands at its `bands` shares of its length."""
    base = m_flame_metal(0.1)

    def f(x, y, at):
        c = base(x, y, at)
        for b in bands:
            if abs(at["t"] - b) * at["seg"] < 0.55:
                return shade(mix((0.52, 0.05, 0.03), c, 0.25 * vnoise(x / 2.0, y / 2.0, 91)), 0.9 + 0.2 * hash2(x, y, 92))
        return c
    return f


def m_throat(x, y, at):
    """The flame bell's inside: glowing orange (fullbright) deep in its throat, black soot at its lip."""
    t = at["t"]  # (0 at the mouth's lip .. 1 deep inside)
    n = vnoise(x / 2.5, y / 2.5, 101)
    if t < 0.25 + 0.15 * n:
        return shade(SOOT, 0.9 + 0.3 * hash2(x, y, 102))
    hot = min(1.0, (t - 0.25) * 1.6 + 0.2 * n)
    return mix((0.55, 0.16, 0.02), (1.0, 0.62, 0.18), hot) + ("g",)


def m_pilot(x, y, at):
    """The pilot flame's card: a blue root, a yellow-orange tongue, see-through round it (fullbright)."""
    u, v = at["a"] / at["w"] - 0.5, 1.0 - at["b"] / at["h"]  # (v 0 at its root .. 1 its tip)
    width = 0.42 * max(0.0, 1.0 - v) ** 0.7 * (0.9 + 0.2 * vnoise(x / 1.5, y / 1.5, 111))
    if abs(u) > width or v > 0.95:
        return HOLE
    if v < 0.6:
        return (0.35, 0.55, 1.0, "g") if abs(u) > width * 0.45 else (0.75, 0.85, 1.0, "g")
    return (1.0, 0.85, 0.35, "g") if abs(u) < width * 0.5 else (1.0, 0.5, 0.12, "g")


# ---------------------------------------------------------------------------------------------------------------------
# The build: parts' faces on an atlas of rects, each painted with its material.

class Build:
    def __init__(self):
        self.mesh = Mesh(SKIN_W, 0, {})
        self.rects = []  # (x, y, w, h, painter(x, y) -> colour)
        self.shelves = []  # [y, height, x used]: a rect goes into the first shelf it fits
        self.shelf_y = 0

    def alloc(self, w, h, painter):
        w, h = max(2, min(SKIN_W, int(round(w)))), max(2, int(round(h)))
        for s in self.shelves:
            if s[2] + w <= SKIN_W and h <= s[1]:
                r = (s[2], s[0], w, h)
                s[2] += w
                break
        else:
            if self.shelves and self.shelves[-1][2] + w <= SKIN_W:
                s = self.shelves[-1]  # (the last shelf grows taller)
                s[1] = max(s[1], h)
            else:
                s = [self.shelf_y, h, 0]
                self.shelves.append(s)
            r = (s[2], s[0], w, h)
            s[2] += w
            self.shelf_y = s[0] + s[1]
        self.rects.append(r + (painter,))
        return r

    def face(self, pts, uvs, outward, both=False):
        """A flat face (3 or 4 corners, their skin coordinates), wound clockwise seen from `outward`'s side (Quake's);
        `both`: its back too."""
        n = cross(sub(pts[1], pts[0]), sub(pts[2], pts[0])) if len(pts) == 3 else \
            cross(sub(pts[2], pts[0]), sub(pts[3], pts[1]))
        if dot(n, n) < 1e-12:
            return
        n = norm(n)
        if dot(n, outward) < 0:
            n = mul(n, -1.0)
            pts, uvs = pts[::-1], uvs[::-1]
        # (pts now counter-clockwise seen from outside: the triangles take them the other way round)
        base = len(self.mesh.verts)
        for p, uv in zip(pts, uvs):
            self.mesh.verts.append((p, n, (int(round(uv[0])), int(round(uv[1])))))
        self.mesh.tris.append((base, base + 2, base + 1))
        if len(pts) == 4:
            self.mesh.tris.append((base, base + 3, base + 2))
        if both:
            self.face(pts, uvs, mul(n, -1.0))

    def lathe(self, a, d, profile, sides, up=(0.0, 0.0, 1.0), phase=0.5, R=None, dens=1.0):
        """A part turned about the line from `a` along `d`: `profile` its corners (s along, r out, material of the band
        from this corner to the next; listed from its back to its front for an outer shell); `up` where theta 0 is;
        `phase` the facets' turn (0.5: a flat facet on top); `dens` its texels' density's share."""
        d = norm(d)
        e1 = norm(sub(up, mul(d, dot(up, d))))
        e2 = cross(d, e1)

        def ring_dir(k):
            ang = 2 * math.pi * (k - 0.5 + phase) / sides
            return add(mul(e1, math.cos(ang)), mul(e2, math.sin(ang)))

        for i in range(len(profile) - 1):
            s0, r0, mat = profile[i]
            s1, r1 = profile[i + 1][0], profile[i + 1][1]
            if mat is None or (r0 == 0 and r1 == 0):
                continue
            seg = math.hypot(s1 - s0, r1 - r0)
            circ = 2 * math.pi * max(r0, r1)
            w, h = max(8, circ * DENSITY * dens), max(3, seg * DENSITY * dens)
            Rm = R if R is not None else max(r0, r1)

            def painter(x, y, rx, ry, rw, rh, s0=s0, s1=s1, r0=r0, r1=r1, mat=mat, seg=seg, Rm=Rm):
                t = (y - ry + 0.5) / rh
                th = (x - rx + 0.5) / rw
                return mat(x, y, {"theta": th, "t": t, "seg": seg, "s": s0 + (s1 - s0) * t, "r": r0 + (r1 - r0) * t,
                                  "R": Rm})
            rx, ry, rw, rh = self.alloc(w, h, painter)
            for k in range(sides):
                c0, c1 = ring_dir(k), ring_dir(k + 1)
                mid = norm(add(c0, c1))
                out = add(mul(d, -(r1 - r0)), mul(mid, s1 - s0))
                p00 = add(add(a, mul(d, s0)), mul(c0, r0))
                p01 = add(add(a, mul(d, s0)), mul(c1, r0))
                p10 = add(add(a, mul(d, s1)), mul(c0, r1))
                p11 = add(add(a, mul(d, s1)), mul(c1, r1))
                u0, u1 = rx + rw * k / sides, rx + rw * (k + 1) / sides
                v0, v1 = ry, ry + rh
                if r0 == 0:
                    self.face([add(a, mul(d, s0)), p11, p10], [((u0 + u1) / 2, v0), (u1, v1), (u0, v1)], out)
                elif r1 == 0:
                    self.face([p00, p01, add(a, mul(d, s1))], [(u0, v0), (u1, v0), ((u0 + u1) / 2, v1)], out)
                else:
                    self.face([p00, p01, p11, p10], [(u0, v0), (u1, v0), (u1, v1), (u0, v1)], out)

    def ring(self, a, d, s0, s1, ri, ro, bevel, sides, mat, mat_side=None, dens=1.0, up=(0.0, 0.0, 1.0)):
        """A collar ring round the line (from s0 to s1 along it, s0 < s1; radius ri in, ro out), its outer edges
        chamfered by `bevel`."""
        ms = mat_side or mat
        if s1 < s0:
            s0, s1 = s1, s0
        prof = [(s0, ri, ms), (s0, ro - bevel, ms if bevel else mat)]
        if bevel:
            prof += [(s0 + bevel, ro, mat), (s1 - bevel, ro, ms)]
        else:
            prof += [(s1, ro, ms)]
        prof += [(s1, ro - bevel, ms), (s1, ri, None)] if bevel else [(s1, ri, None)]
        self.lathe(a, d, prof, sides, up=up, dens=dens)

    def box(self, corners, mats):
        """A hexahedron from its 8 corners (the x- face's (y-, z-), (y+, z-), (y+, z+), (y-, z+), then the x+ face's),
        each face its material (one, or six: -x, +x, -y, +y, -z, +z)."""
        if not isinstance(mats, (list, tuple)):
            mats = [mats] * 6
        lo, hi = corners[:4], corners[4:]
        centre = mul(add(add(lo[0], lo[2]), add(hi[0], hi[2])), 0.25)
        faces = [lo, hi, [lo[0], lo[3], hi[3], hi[0]], [lo[1], lo[2], hi[2], hi[1]],
                 [lo[0], lo[1], hi[1], hi[0]], [lo[3], lo[2], hi[2], hi[3]]]
        for f, mat in zip(faces, mats):
            if mat is None:
                continue
            fc = mul(add(add(f[0], f[1]), add(f[2], f[3])), 0.25)
            out = sub(fc, centre)
            fw = math.sqrt(dot(sub(f[1], f[0]), sub(f[1], f[0])))
            fh = math.sqrt(dot(sub(f[3], f[0]), sub(f[3], f[0])))

            def painter(x, y, rx, ry, rw, rh, mat=mat, fw=fw, fh=fh):
                return mat(x, y, {"a": (x - rx + 0.5) / rw * fw, "b": (y - ry + 0.5) / rh * fh, "w": fw, "h": fh})
            rx, ry, rw, rh = self.alloc(fw * DENSITY, fh * DENSITY, painter)
            self.face(f, [(rx, ry), (rx + rw, ry), (rx + rw, ry + rh), (rx, ry + rh)], out)

    def abox(self, lo, hi, mats):
        """An axis-aligned box (corners in any order)."""
        (x0, y0, z0), (x1, y1, z1) = [tuple(min(p[k], q[k]) for k in range(3)) for p, q in ((lo, hi),)][0], \
            tuple(max(lo[k], hi[k]) for k in range(3))
        self.box([(x0, y0, z0), (x0, y1, z0), (x0, y1, z1), (x0, y0, z1),
                  (x1, y0, z0), (x1, y1, z0), (x1, y1, z1), (x1, y0, z1)], mats)

    def bar(self, p0, p1, side, hw, hh, mats):
        """A box from p0 to p1, `hw` wide each way along `side`, `hh` thick each way across both."""
        d = norm(sub(p1, p0))
        sv = norm(sub(side, mul(d, dot(side, d))))
        uv = cross(d, sv)
        c = []
        for p in (p0, p1):
            for sy, sn in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
                c.append(add(add(p, mul(sv, sy * hw)), mul(uv, sn * hh)))
        self.box(c, mats)

    def beam(self, p0, p1, half_y, half_n, mats):
        """A box from p0 to p1 (in the xz plane), `half_y` wide each side, `half_n` thick across the line."""
        self.bar(p0, p1, (0.0, 1.0, 0.0), half_y, half_n, mats)

    def sweep(self, pts, radius, sides, mat, side=(0.0, 1.0, 0.0)):
        """A tube along the polyline `pts` (open ends), `side` across its plane."""
        along = [0.0]
        for i in range(1, len(pts)):
            along.append(along[-1] + math.sqrt(dot(sub(pts[i], pts[i - 1]), sub(pts[i], pts[i - 1]))))
        circ = 2 * math.pi * radius

        def painter(x, y, rx, ry, rw, rh):
            return mat(x, y, {"theta": (x - rx + 0.5) / rw, "s": (y - ry + 0.5) / rh * along[-1], "t": 0.5,
                              "seg": along[-1], "r": radius})
        rx, ry, rw, rh = self.alloc(max(8, circ * DENSITY), along[-1] * DENSITY, painter)
        rings = []
        for i, p in enumerate(pts):
            t = norm(sub(pts[min(i + 1, len(pts) - 1)], pts[max(i - 1, 0)]))
            e1 = norm(sub(side, mul(t, dot(side, t))))
            e2 = norm(cross(t, e1))
            rings.append([add(p, mul(add(mul(e1, math.cos(2 * math.pi * k / sides)), mul(e2, math.sin(2 * math.pi * k / sides))),
                                     radius)) for k in range(sides + 1)])
        for i in range(len(pts) - 1):
            v0, v1 = ry + rh * along[i] / along[-1], ry + rh * along[i + 1] / along[-1]
            for k in range(sides):
                q = [rings[i][k], rings[i][k + 1], rings[i + 1][k + 1], rings[i + 1][k]]
                out = sub(mul(add(q[0], q[1]), 0.5), pts[i])
                u0, u1 = rx + rw * k / sides, rx + rw * (k + 1) / sides
                self.face(q, [(u0, v0), (u1, v0), (u1, v1), (u0, v1)], out)

    def wheel(self, centre, axis, radius, thick, spokes, mat, up):
        """A valve wheel lying across `axis`: a rim (an 8-sided ring), `spokes` spokes through a hub, open between."""
        d = norm(axis)
        a = sub(centre, mul(d, thick / 2))
        self.ring(a, d, 0.0, thick, radius * 0.74, radius, 0.0, 10, mat, up=up)
        e1 = norm(sub(up, mul(d, dot(up, d))))
        e2 = cross(d, e1)
        n = (spokes + 1) // 2
        for k in range(n):
            ang = math.pi * k / n
            v = add(mul(e1, math.cos(ang)), mul(e2, math.sin(ang)))
            r = radius * 0.8
            self.bar(sub(centre, mul(v, r)), add(centre, mul(v, r)), d, thick * 0.42, radius * 0.07, mat)
        self.lathe(sub(centre, mul(d, thick * 0.7)), d, [(0.0, 0.0, mat), (0.0, radius * 0.2, mat),
                                                         (thick * 1.4, radius * 0.2, mat), (thick * 1.4, 0.0, None)], 4,
                   up=up)

    def gauge(self, centre, radius, thick, dial, sides=12):
        """A round gauge facing +-y (its dial on both faces, a raised bezel), at `centre`."""
        T, lip = thick, thick * 0.22
        a = sub(centre, (0.0, T / 2, 0.0))
        self.lathe(a, (0.0, 1.0, 0.0),
                   [(lip, 0.0, dial), (lip, 0.8 * radius, m_brass), (0.0, radius, m_brass), (T, radius, m_brass),
                    (T - lip, 0.8 * radius, dial), (T - lip, 0.0, None)],
                   sides, R=radius)

    def card(self, centre, w, h, mat):
        """A crossed pair of upright cards (seen from every side) at `centre`, `w` wide and `h` tall."""
        for side in ((1.0, 0.0, 0.0), (0.0, 1.0, 0.0)):
            n = cross(side, (0.0, 0.0, 1.0))
            p = [add(centre, add(mul(side, sx * w / 2), (0.0, 0.0, sz * h / 2))) for sx, sz in ((-1, -1), (1, -1), (1, 1), (-1, 1))]

            def painter(x, y, rx, ry, rw, rh, mat=mat):
                return mat(x, y, {"a": (x - rx + 0.5) / rw * w, "b": (y - ry + 0.5) / rh * h, "w": w, "h": h})
            rx, ry, rw, rh = self.alloc(w * DENSITY * 3, h * DENSITY * 3, painter)
            uvs = [(rx, ry + rh), (rx + rw, ry + rh), (rx + rw, ry), (rx, ry)]
            self.face(p, uvs, n, both=True)

    def skin(self):
        h = (self.shelf_y + 7) // 8 * 8
        self.mesh.skin_h = h
        q = Quantizer()
        px = bytearray(SKIN_W * h)
        for rx, ry, rw, rh, painter in self.rects:
            for y in range(ry, ry + rh):
                for x in range(rx, rx + rw):
                    c = painter(x, y, rx, ry, rw, rh)
                    if c == HOLE:
                        px[y * SKIN_W + x] = 255
                        continue
                    kind = c[3] if len(c) > 3 else ""
                    # (a little noise before the nearest colour: neighbours dither between the palette's; a little
                    # darker than painted, but the fullbright colours as they are)
                    j = (hash2(x, y, 77) - 0.5) * 0.06
                    k = 1.0 if kind == "g" else SKIN_LIGHT
                    px[y * SKIN_W + x] = q((c[0] * k + j, c[1] * k + j, c[2] * k + j), kind)
        return bytes(px), q.pal


# ---------------------------------------------------------------------------------------------------------------------
# The fumigator's poison sprayer (review/poisonmodel/mockup.png, its side view: x 590..1345, y 25..335; the nozzle right).

K = 0.085  # units a mockup pixel


def poison():
    gx, gy = 720.0, 272.0  # the grip's middle (the origin)

    def X(px):
        return (px - gx) * K

    def Z(py):
        return (gy - py) * K

    def R(px):
        return px * K

    b = Build()
    za = Z(165)  # the tank's and the barrel's line
    a = (0.0, 0.0, za)
    ax = (1.0, 0.0, 0.0)
    S = 12
    # The back: the hose's fitting (the back tank's hose comes in there), the rear block (a chamfered octagon).
    b.lathe(a, ax, [(X(648), 0.0, m_poison_dark), (X(648), R(23), m_poison_iron), (X(676), R(23), m_poison_dark),
                    (X(676), R(29), m_poison_rivets(10)), (X(702), R(29), None)], 8)
    b.lathe(a, ax, [(X(700), 0.0, m_poison_iron), (X(700), R(48), m_poison_iron), (X(709), R(61), m_poison_rivets(8)),
                    (X(781), R(61), m_poison_iron), (X(790), R(48), m_poison_iron), (X(790), 0.0, None)], 8)
    # The neck into the cage, the cage's riveted rings, the glass tube between them.
    b.lathe(a, ax, [(X(788), R(40), m_poison_dark), (X(838), R(40), None)], 8)
    b.ring(a, ax, X(834), X(860), R(44), R(58), R(4), S, m_poison_rivets(10), m_poison_iron)
    b.lathe(a, ax, [(X(858), R(47), m_glass(-0.05)), (X(1035), R(47), None)], 16)
    b.ring(a, ax, X(1033), X(1060), R(44), R(58), R(4), S, m_poison_rivets(10), m_poison_iron)
    # Forward: a neck, a collar block, the three rings of the ribbed collar, the flared bell (holed), its mouth.
    b.lathe(a, ax, [(X(1058), R(31), m_poison_dark), (X(1222), R(31), None)], 8)
    b.ring(a, ax, X(1093), X(1137), R(30), R(46), R(4), S, m_poison_rivets(10), m_poison_iron)
    for x0 in (1150, 1173, 1196):
        b.ring(a, ax, X(x0), X(x0 + 21), R(30), R(48), 0.0, S, m_poison_iron)
    holed = m_holed(m_bell_poison, 3, 10, 0.6, 0.12, 0.92)
    b.lathe(a, ax, [(X(1216), R(31), holed), (X(1330), R(54), m_poison_iron), (X(1328), R(48), None)], S, dens=2.0)
    b.lathe(a, ax, [(X(1328), R(50), m_soot), (X(1220), R(28), None)], S)  # (its inside, seen through its holes)
    b.lathe(a, ax, [(X(1310), 0.0, m_mouth(7, R(26), R(8))), (X(1310), R(49), None)], S, dens=2.0)
    b.lathe(a, ax, [(X(1300), 0.0, m_soot), (X(1300), R(46), None)], S)  # (behind its holes: dark)
    # The cage's straps along the glass's top and bottom; the rail under it from the rear block to the front lug.
    b.abox((X(858), -R(7), Z(165 - 47) - R(3)), (X(1035), R(7), Z(165 - 47) + R(8)), m_poison_rivets(1))
    b.abox((X(786), -R(9), Z(224)), (X(1040), R(9), Z(165 + 44)), m_poison_rivets(1, 3.2))
    # The front lug hanging under the front ring (the off hand's hold), a brace up to the collar.
    b.abox((X(1028), -R(14), Z(244)), (X(1054), R(14), Z(206)), m_poison_rivets(1, 2.0))
    b.beam((X(1052), 0.0, Z(236)), (X(1102), 0.0, Z(204)), R(9), R(7), m_poison_iron)
    # The top rail: the rear riser on the block, the rail, the valve's block on the glass, the brace down to the collar.
    b.abox((X(728), -R(14), Z(104)), (X(778), R(14), Z(36)), m_poison_rivets(1))
    b.abox((X(722), -R(11), Z(96)), (X(1066), R(11), Z(77)), m_poison_rivets(1, 3.0))
    b.abox((X(960), -R(13), Z(122)), (X(1006), R(13), Z(72)), m_poison_rivets(1))
    b.beam((X(1058), 0.0, Z(86)), (X(1114), 0.0, Z(136)), R(10), R(9), m_poison_iron)
    # The pressure gauge on the rail (its dial on both sides), the valve's stem and its red wheel lying flat on top.
    b.gauge((X(846), 0.0, Z(68)), R(34), R(30), m_dial(0.8))
    b.lathe((X(984), 0.0, Z(76)), (0.0, 0.0, 1.0), [(0.0, R(9), m_poison_iron), (Z(30) - Z(76), R(9), None)], 8,
            up=(1.0, 0.0, 0.0))
    b.wheel((X(984), 0.0, Z(30)), (0.0, 0.0, 1.0), R(50), R(9), 6, m_red, (1.0, 0.0, 0.0))
    # The pistol grip under the rear block, raked back; a trigger ahead of it.
    gw = R(20)
    b.box([(X(683), -gw, Z(318)), (X(683), gw, Z(318)), (X(700), gw, Z(226)), (X(700), -gw, Z(226)),
           (X(737), -gw, Z(318)), (X(737), gw, Z(318)), (X(757), gw, Z(226)), (X(757), -gw, Z(226))],
          [m_poison_dark, m_poison_dark, m_poison_iron, m_poison_iron, m_poison_dark, m_poison_dark])
    b.beam((X(770), 0.0, Z(228)), (X(764), 0.0, Z(252)), R(4), R(4), m_poison_dark)
    return b, {"muzzle_av": (X(1310), 0.0, za), "hose inlet": (X(648), 0.0, za),
               "front lug (off hand)": (X(1041), 0.0, Z(244))}


# ---------------------------------------------------------------------------------------------------------------------
# The pyro's flamethrower (review/flamemodel/mockup.png, its side view: x 680..1500, y 60..300; the nozzle LEFT).

def flame():
    gx, gy = 1335.0, 246.0  # the rear pistol grip's middle (the origin)

    def X(px):
        return (gx - px) * K

    def Z(py):
        return (gy - py) * K

    def R(px):
        return px * K

    b = Build()
    za = Z(178)  # the barrel's line
    a = (0.0, 0.0, za)
    ax = (1.0, 0.0, 0.0)
    S = 12
    # (profiles back to front: x grows towards the nozzle, the mockup's x falls)
    # The receiver: a chamfered octagon, its sides hazard-striped; the collars ahead of it, the front one with a latch.
    rec = m_flame_rivets(8, 0.05)
    b.lathe((0.0, 0.0, Z(166)), ax, [(X(1245), 0.0, rec), (X(1245), R(40), rec), (X(1238), R(50), m_hazard(R(44), rec)),
                                      (X(1142), R(50), rec), (X(1135), R(40), rec), (X(1135), 0.0, None)], 8)
    b.ring(a, ax, X(1137), X(1095), R(30), R(43), R(4), S, m_flame_rivets(10, 0.1), m_flame_metal(0.1))
    b.ring(a, ax, X(1097), X(1050), R(30), R(40), R(3), S, m_flame_metal(0.15))
    b.abox((X(1076), -R(43), Z(188)), (X(1060), R(43), Z(170)), m_flame_metal(0.1))  # (the latch, both sides)
    # The barrel inside its heat shield (rows of holes cut through: the barrel seen through them), the shield's end rings.
    b.lathe(a, ax, [(X(1052), R(22), m_soot), (X(790), R(22), None)], 8)
    shield = m_holed(m_flame_metal(0.15), 8, 8, 0.58, 0.05, 0.95, stagger=False)
    b.lathe(a, ax, [(X(1046), R(37), shield), (X(820), R(37), None)], 8, dens=2.0)
    b.lathe(a, ax, [(X(820), R(36), m_soot), (X(1046), R(36), None)], 8)  # (its inside)
    b.ring(a, ax, X(1056), X(1040), R(20), R(40), 0.0, S, m_flame_metal(0.2))
    b.ring(a, ax, X(828), X(812), R(20), R(40), 0.0, S, m_flame_metal(0.4))
    # The neck to the bell, the pilot light's pipe along its top, the scorched bell (its throat glowing), the pilot flame.
    b.lathe(a, ax, [(X(814), R(28), m_flame_metal(0.6)), (X(786), R(28), None)], S)
    pilot_tip = (X(803), 0.0, Z(148))
    b.lathe((X(834), 0.0, Z(148)), ax, [(0.0, R(5), m_dark), (X(803) - X(834), R(5), m_dark),
                                       (X(803) - X(834), 0.0, None)], 4)
    b.lathe(a, ax, [(X(790), R(34), m_flame_metal(0.35)), (X(692), R(54), m_soot), (X(695), R(47), None)], S)
    b.lathe(a, ax, [(X(694), R(48), m_throat), (X(785), R(26), m_throat), (X(785), 0.0, None)], S)
    b.card(add(pilot_tip, (R(4), 0.0, R(9))), R(14), R(22), m_pilot)
    # The carry handle over the barrel.
    hm = m_flame_metal(0.3)
    b.abox((X(1080), -R(6), Z(120)), (X(966), R(6), Z(109)), hm)
    b.abox((X(1080), -R(6), Z(143)), (X(1068), R(6), Z(118)), [hm, hm, hm, hm, None, None])
    b.abox((X(978), -R(6), Z(143)), (X(966), R(6), Z(118)), [hm, hm, hm, hm, None, None])
    # On top: the gauge on its stem, the valve's block, stem and red wheel lying flat.
    b.abox((X(1142), -R(5), Z(126)), (X(1128), R(5), Z(114)), m_dark)
    b.gauge((X(1135), 0.0, Z(99)), R(24), R(14), m_dial(0.82, 12, 0.6))
    b.abox((X(1230), -R(18), Z(116)), (X(1186), R(18), Z(97)), m_flame_rivets(1, 0.1, 2.0))
    b.lathe((X(1208), 0.0, Z(98)), (0.0, 0.0, 1.0), [(0.0, R(8), m_iron), (Z(66) - Z(98), R(8), None)], 8,
            up=(1.0, 0.0, 0.0))
    b.wheel((X(1208), 0.0, Z(63)), (0.0, 0.0, 1.0), R(34), R(8), 6, m_red, (1.0, 0.0, 0.0))
    # The rear: the block behind the receiver, the riveted plate box on it, the hose's fitting block at the back (the
    # back tank's hose comes in there), the pistol grip under it and a trigger.
    b.abox((X(1320), -R(40), Z(212)), (X(1243), R(40), Z(136)), m_flame_rivets(1, 0.1, 2.6))
    b.abox((X(1316), -R(32), Z(138)), (X(1260), R(32), Z(90)), m_flame_rivets(1, 0.05, 2.0))
    b.abox((X(1372), -R(30), Z(186)), (X(1318), R(30), Z(100)), m_flame_rivets(1, 0.0, 2.0))
    b.lathe((X(1390), 0.0, Z(132)), ax, [(0.0, 0.0, m_dark), (0.0, R(17), m_dark), (X(1370) - X(1390), R(17), None)], 6)
    gw = R(20)
    b.box([(X(1356), -gw, Z(292)), (X(1356), gw, Z(292)), (X(1350), gw, Z(186)), (X(1350), -gw, Z(186)),
           (X(1320), -gw, Z(292)), (X(1320), gw, Z(292)), (X(1316), gw, Z(186)), (X(1316), -gw, Z(186))],
          [m_dark, m_dark, m_flame_metal(0.2), m_flame_metal(0.2), m_dark, m_dark])
    b.beam((X(1308), 0.0, Z(210)), (X(1302), 0.0, Z(226)), R(4), R(4), m_dark)  # (the trigger)
    # The fuel canister slung under the receiver (red bands, chamfered ends), its strap; the feed pipe to it.
    cz = Z(258)
    can = m_flame_metal(0.1)
    b.lathe((0.0, 0.0, cz), ax, [(X(1300), 0.0, can), (X(1300), R(24), can), (X(1288), R(38), m_canister((0.08, 0.82))),
                                 (X(1124), R(38), can), (X(1112), R(24), can), (X(1112), 0.0, None)], S)
    b.lathe((0.0, 0.0, cz), ax, [(X(1286), R(40), m_flame_metal(0.1)), (X(1272), R(40), None)], S)
    b.abox((X(1286), -R(6), Z(221)), (X(1272), R(6), Z(210)), m_dark)
    b.lathe((0.0, 0.0, cz), ax, [(X(1114), R(12), m_dark), (X(1094), R(12), None)], 6)
    pts = [(X(px), 0.0, Z(py)) for px, py in ((1016, 205), (1022, 232), (1040, 254), (1070, 260), (1100, 258))]
    b.sweep(pts, R(9), 6, m_hose(R(8), (0.05, 0.05, 0.05), (0.14, 0.13, 0.12)))
    # The front grip under the barrel (the off hand's hold), slanted forward.
    fw = R(15)
    b.box([(X(1060), -fw, Z(272)), (X(1060), fw, Z(272)), (X(1080), fw, Z(214)), (X(1080), -fw, Z(214)),
           (X(1040), -fw, Z(272)), (X(1040), fw, Z(272)), (X(1062), fw, Z(214)), (X(1062), -fw, Z(214))],
          [m_dark, m_dark, m_flame_metal(0.2), m_flame_metal(0.2), m_dark, m_dark])
    return b, {"muzzle_av": (X(694), 0.0, za), "pilot tip": pilot_tip, "hose inlet": (X(1390), 0.0, Z(132)),
               "front grip (off hand)": (X(1060), 0.0, Z(243))}


GUNS = {"poison": ("vr_poisonsprayer.mdl", poison), "flame": ("vr_flamethrower.mdl", flame)}


def main():
    args = sys.argv[1:]
    out_dir = os.path.join(REPO, "quakevr", "progs")
    preview = None
    if "--out" in args:
        i = args.index("--out")
        out_dir = args[i + 1]
        del args[i:i + 2]
    if "--skin" in args:
        i = args.index("--skin")
        preview = args[i + 1]
        del args[i:i + 2]
    names = args or list(GUNS)
    paths = [os.path.join(out_dir, GUNS[n][0]) for n in names]
    guard = genguard.Guard("make_fuelguns.py", paths)
    for n, path in zip(names, paths):
        b, anchors = GUNS[n][1]()
        skin, pal = b.skin()
        write_mdl(path, b.mesh, [skin], "gun", origin=CORNER, flags=MF_HOLEY)
        lo = [min(v[0][k] for v in b.mesh.verts) for k in range(3)]
        hi = [max(v[0][k] for v in b.mesh.verts) for k in range(3)]
        print("%s: %d triangles, %d vertices, skin %dx%d, box %s .. %s" % (
            os.path.basename(path), len(b.mesh.tris), len(b.mesh.verts), SKIN_W, b.mesh.skin_h,
            " ".join("%.2f" % v for v in lo), " ".join("%.2f" % v for v in hi)))
        for k, v in anchors.items():
            print("  %s %.4f %.4f %.4f" % (k, *v))
        if preview:
            from PIL import Image
            im = Image.new("RGB", (SKIN_W, b.mesh.skin_h))
            im.putdata([(255, 0, 255) if i == 255 else tuple(int(c * 255) for c in pal[i]) for i in skin])
            im.resize((SKIN_W * 2, b.mesh.skin_h * 2), Image.NEAREST).save("%s_%s.png" % (preview, n))
    guard.finish()


if __name__ == "__main__":
    main()
