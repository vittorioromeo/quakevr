#!/usr/bin/env python3
# make_fuelguns.py -- AD's fuelled guns as models of their own (the fumigator's poison sprayer; the pyro's flamethrower
# next), built from the author's mockups (Vittorio, 2026-12-03: "make it look as similar and good as possible like the
# mockup"): low-poly, faceted parts (lathed tubes, boxes, swept hoses) on one hand-painted-looking skin in the Quake
# palette (rusty iron, rivets, brass, a red valve, green glass with its liquid's level), every texel painted here.
#
# Laid in the AD rifle variants' model space (vr_adgunart.cpp: +x the barrel, +z up, +y the gun's left; the pistol grip
# about the origin as the burst rifle's is, x -3.4..2.6, its bottom z -4.2) and packed from the same corner (x -29.9,
# y -6.170675, z -4.6: the scale_origin its weapon settings scale about), so slot 31's settings (and the armed
# humanoids' grips) hold it as they held the old green rifle; its muzzle, hand and off-hand anchors are printed for
# quakevr/data/weapons.txt. vr_adgunart.cpp (variantFile) loads it for "progs/v_gruntgun.mdl#adv7".
#
# Each part is drawn from the mockup's side view in its pixels (K units a pixel; the grip's middle at the origin), so a
# part is easy to move against the picture (C:/OHWorkspace/qvr-kit/review/poisonmodel/mockup.png, side view at
# x 590..1345, y 25..335).
#
# Usage: python Misc/quakevr/make_fuelguns.py [poison] [--out progs folder] [--skin preview.png]
import math
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import genguard  # noqa: E402
from mdlgen import Mesh, add, cross, dot, mul, norm, sub, write_mdl  # noqa: E402

REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
PALETTE = os.path.join(HERE, "blender", "addons", "quakevr_models", "palettes", "quake.pal")
CORNER = (-29.9, -6.170675, -4.6)  # v_gruntgun.mdl's (the AD variants') scale_origin
DENSITY = 2.2  # texels a unit (the mockup's chunky texels: about 2 a unit)
SKIN_W = 256
SKIN_LIGHT = 0.8  # the painted colours' share kept in the skin


# ---------------------------------------------------------------------------------------------------------------------
# Paint: colours 0..1, a texel's noise, the palette.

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
    """Nearest of the palette's lit colours (0..223: no fullbrights), remembered."""

    def __init__(self):
        self.pal = load_palette()
        self.memo = {}

    def __call__(self, c):
        key = tuple(int(max(0.0, min(1.0, c[k])) * 63 + 0.5) for k in range(3))
        hit = self.memo.get(key)
        if hit is None:
            r, g, b = (key[k] / 63.0 for k in range(3))
            best, bd = 0, 1e9
            for i in range(1, 224):
                if 32 <= i < 48 or 112 <= i < 192 or 192 <= i:
                    # (the blue-greys, the skin tones, the purples and pinks, the pink beiges, the grey-greens (cyan on
                    # a model), the yellows, the blues: none on these guns)
                    continue
                p = self.pal[i]
                # (weighted: green counts most, as the eye does)
                d = 2 * (p[0] - r) ** 2 + 4 * (p[1] - g) ** 2 + 3 * (p[2] - b) ** 2
                if d < bd:
                    best, bd = i, d
            hit = self.memo[key] = best
        return hit


# Materials: each a function (texel x, y in the skin, the surface's place) -> colour. `at` holds the surface's
# coordinates: for a lathe band `theta` (0..1 round its axis, 0 up), `r` (units from the axis), `s` (units along it),
# `t` (0..1 across the band), `seg` (the band's length); for a box face `a`, `b` (units across, along), `w`, `h`.
RUST = (0.40, 0.25, 0.15)
RUST_RED = (0.50, 0.24, 0.14)
IRON = (0.36, 0.33, 0.29)
DARK = (0.16, 0.13, 0.10)
BRASS = (0.66, 0.50, 0.24)
CREAM = (0.80, 0.76, 0.64)
RED = (0.60, 0.13, 0.07)
# (Quake's palette has no bright green: the liquid is its olive ramp (48..63) dithered with the grey-greens (176..191))
LIQUID = (0.44, 0.50, 0.10)
LIQUID_DARK = (0.22, 0.27, 0.06)
GLASS = (0.47, 0.47, 0.22)


def rusty(x, y, base=RUST, iron=IRON, seed=1):
    """Rusty iron: blotches of red-brown rust (the palette's 96..111) and brown over grey iron, specks, the light
    varying."""
    n = vnoise(x / 5.0, y / 5.0, seed) * 0.65 + vnoise(x / 2.0, y / 2.0, seed + 7) * 0.35
    c = mix(iron, base, min(1.0, max(0.0, (n - 0.12) * 1.8)))
    r = vnoise(x / 3.5, y / 3.5, seed + 17)
    if r > 0.62:
        c = mix(c, RUST_RED, min(1.0, (r - 0.62) * 4.0))
    k = 0.82 + 0.36 * hash2(x, y, seed + 3)
    if hash2(x, y, seed + 11) > 0.93:
        k *= 0.55  # pits
    elif hash2(x, y, seed + 13) > 0.95:
        c = mix(c, (0.75, 0.45, 0.22), 0.6)  # bright rust flecks
    return shade(c, k)


def edged(c, at, px=1.0):
    """Darkened along a band's or face's edges (its rims read)."""
    if "t" in at:
        e = min(at["t"], 1 - at["t"]) * at["seg"] * DENSITY
    else:
        e = min(at["a"], at["w"] - at["a"], at["b"], at["h"] - at["b"]) * DENSITY
    if e < px:
        return shade(c, 0.55)
    if e < px * 2:
        return shade(c, 1.15)
    return c


def rivets(c, x, y, at, count, row=0.5, every=None):
    """Rivets round a band (`count` of them, in its middle row) or along a face (`every` units)."""
    if "theta" in at:
        u = at["theta"] * count
        du = (u - round(u)) * (2 * math.pi * at["r"] / count) * DENSITY
        dv = (at["t"] - row) * at["seg"] * DENSITY
    else:
        u = at["a"] / every
        du = (u - round(u)) * every * DENSITY
        dv = (at["b"] - at["h"] * row) * DENSITY
    d = du * du + dv * dv
    if d < 1.3:
        return shade(mix(c, (0.62, 0.55, 0.45), 0.5), 1.35 if du + dv < 0 else 0.9)
    if d < 3.2 and du + dv > 0:
        return shade(c, 0.5)  # its shadow
    return c


def m_iron(x, y, at):
    return edged(rusty(x, y), at)


def m_iron_rivets(n, every=2.6):
    """Riveted iron: `n` rivets round a band, or one every `every` units along a face."""
    def f(x, y, at):
        return rivets(edged(rusty(x, y, seed=2), at), x, y, at, n, every=every)
    return f


def m_dark(x, y, at):
    return edged(rusty(x, y, base=(0.26, 0.18, 0.12), iron=(0.2, 0.19, 0.18), seed=4), at)


def m_ribs(n):
    """A ribbed collar: `n` rings, dark grooves between them."""
    def f(x, y, at):
        c = rusty(x, y, base=(0.45, 0.32, 0.18), seed=5)
        g = (at["t"] * n) % 1.0
        if g < 0.12 or g > 0.94:
            return shade(c, 0.35)
        if g < 0.22:
            return shade(c, 1.2)
        return c
    return f


def m_brass(x, y, at):
    c = rusty(x, y, base=(0.48, 0.30, 0.14), iron=BRASS, seed=6)
    return edged(c, at)


def m_bell(holes_rows, holes_round):
    """The nozzle's flared bell: rusty brass with rows of round holes."""
    def f(x, y, at):
        c = rusty(x, y, base=RUST_RED, iron=(0.44, 0.32, 0.18), seed=8)
        u = at["theta"] * holes_round + 0.5 * (int(at["t"] * holes_rows) % 2)
        v = at["t"] * holes_rows
        du = (u % 1.0 - 0.5) * (2 * math.pi * at["r"] / holes_round)
        dv = (v % 1.0 - 0.5) * (at["seg"] / holes_rows)
        d = math.sqrt(du * du + dv * dv)
        hole = 0.3 * min(2 * math.pi * at["r"] / holes_round, at["seg"] / holes_rows)
        if d < hole:
            return (0.05, 0.04, 0.03)
        if d < hole + 0.35:
            return shade(c, 0.6)
        return edged(c, at)
    return f


def m_mouth(ring_holes, ring_at):
    """The bell's mouth: a disc, a ring of round holes and one in the middle, dark inside."""
    def f(x, y, at):
        ang = at["theta"] * 2 * math.pi
        px, py = at["r"] * math.sin(ang), at["r"] * math.cos(ang)
        c = rusty(x, y, base=(0.36, 0.24, 0.12), iron=(0.42, 0.33, 0.2), seed=9)
        hole = 0.62
        pts = [(0.0, 0.0)] + [(ring_at * math.sin(2 * math.pi * i / ring_holes), ring_at * math.cos(2 * math.pi * i / ring_holes))
                              for i in range(ring_holes)]
        for hx, hy in pts:
            d = math.hypot(px - hx, py - hy)
            if d < hole:
                return (0.03, 0.03, 0.02)
            if d < hole + 0.3:
                return shade(c, 0.5)
        return c
    return f


def m_glass(level):
    """The glass tube: green-yellow liquid up to `level` (-1 bottom .. 1 top), pale glass above, a highlight."""
    def f(x, y, at):
        z = math.cos(at["theta"] * 2 * math.pi)
        wave = 0.08 * math.sin(at["s"] * 1.7 + 0.5)
        if z < level + wave:
            n = vnoise(x / 3.0, y / 3.0, 21)
            c = mix(LIQUID_DARK, LIQUID, min(1.0, 0.35 + n * 0.9 + (z + 1) * 0.25))
            if z > level + wave - 0.12:
                c = shade(mix(c, (0.55, 0.58, 0.14), 0.6), 1.1)  # the surface
            return shade(c, 0.9 + 0.2 * hash2(x, y, 22))
        c = mix(GLASS, (0.36, 0.36, 0.16), vnoise(x / 4.0, y / 4.0, 23))
        if 0.55 < z < 0.75:
            c = mix(c, (0.66, 0.64, 0.50), 0.5)  # the highlight
        return shade(c, 0.9 + 0.15 * hash2(x, y, 24))
    return f


def m_red(x, y, at):
    c = mix(RED, (0.42, 0.10, 0.06), vnoise(x / 3.0, y / 3.0, 31))
    if hash2(x, y, 32) > 0.9:
        c = mix(c, RUST, 0.6)
    return edged(shade(c, 0.9 + 0.2 * hash2(x, y, 33)), at)


def m_wheel(spokes):
    """The valve wheel's faces: a rim, `spokes` spokes and a hub, the gaps between them dark."""
    def f(x, y, at):
        c = m_red(x, y, {"a": 5, "b": 5, "w": 10, "h": 10})
        R = at["R"]
        if at["r"] > 0.72 * R or at["r"] < 0.3 * R:
            return c
        u = (at["theta"] * spokes) % 1.0
        w = 0.5 * 0.8 / (at["r"] * 2 * math.pi / spokes)
        return c if abs(u - 0.5) < max(w, 0.1) else (0.08, 0.05, 0.04)
    return f


def m_dial(x, y, at):
    """The pressure gauge's face: a cream dial, ticks, a red needle, a brass bezel."""
    R = at["R"]
    r, th = at["r"], at["theta"]
    if r > 0.8 * R:
        return m_brass(x, y, {"a": 5, "b": 5, "w": 10, "h": 10})
    c = shade(CREAM, 0.92 + 0.12 * hash2(x, y, 41))
    if r < 0.12 * R:
        return (0.1, 0.08, 0.06)
    if 0.6 * R < r < 0.76 * R and (th * 12) % 1.0 < 0.22 and not 0.4 < th < 0.6:
        return (0.12, 0.1, 0.08)  # the ticks
    if abs(((th - 0.36 + 0.5) % 1.0) - 0.5) < 0.03 and r < 0.68 * R:
        return (0.55, 0.08, 0.05)  # the needle
    return c


def m_hose(rib):
    def f(x, y, at):
        c = mix((0.16, 0.24, 0.10), (0.24, 0.32, 0.14), vnoise(x / 3.0, y / 3.0, 51))
        if (at["s"] / rib) % 1.0 < 0.25:
            c = shade(c, 0.65)
        return shade(c, 0.85 + 0.25 * hash2(x, y, 52))
    return f


# ---------------------------------------------------------------------------------------------------------------------
# The build: parts' faces on an atlas of rects, each painted with its material.

class Build:
    def __init__(self):
        self.mesh = Mesh(SKIN_W, 0, {})
        self.rects = []  # (x, y, w, h, painter(x, y) -> colour)
        self.shelves = []  # [y, height, x used, height used]: a rect goes into the first shelf it fits
        self.shelf_y = self.shelf_h = 0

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
        self.shelf_h = 0
        self.rects.append(r + (painter,))
        return r

    def face(self, pts, uvs, outward):
        """A flat face (3 or 4 corners, their skin coordinates), wound clockwise seen from `outward`'s side (Quake's)."""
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

    def lathe(self, a, d, profile, sides, up=(0.0, 0.0, 1.0), phase=0.5, R=None):
        """A part turned about the line from `a` along `d`: `profile` its corners (s along, r out, material of the band
        from this corner to the next); `up` where theta 0 is; `phase` the facets' turn (0.5: a flat facet on top)."""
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
            w, h = max(8, circ * DENSITY), max(3, seg * DENSITY)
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

    def box(self, corners, mats):
        """A hexahedron from its 8 corners (x-, x+ pairs: [lo face: (y-, z-), (y+, z-), (y+, z+), (y-, z+)] then the
        hi face's the same), each face its material (one, or six: -x, +x, -y, +y, -z, +z)."""
        if not isinstance(mats, (list, tuple)):
            mats = [mats] * 6
        lo, hi = corners[:4], corners[4:]
        centre = mul(add(add(lo[0], lo[2]), add(hi[0], hi[2])), 0.25)
        # (corners 0 (y-, z-), 1 (y+, z-), 2 (y+, z+), 3 (y-, z+); each face's winding set by face())
        faces = [lo, hi, [lo[0], lo[3], hi[3], hi[0]], [lo[1], lo[2], hi[2], hi[1]],
                 [lo[0], lo[1], hi[1], hi[0]], [lo[3], lo[2], hi[2], hi[3]]]
        for f, mat in zip(faces, mats):
            fc = mul(add(add(f[0], f[1]), add(f[2], f[3])), 0.25)
            out = sub(fc, centre)
            fw = math.sqrt(dot(sub(f[1], f[0]), sub(f[1], f[0])))
            fh = math.sqrt(dot(sub(f[3], f[0]), sub(f[3], f[0])))

            def painter(x, y, rx, ry, rw, rh, mat=mat, fw=fw, fh=fh):
                return mat(x, y, {"a": (x - rx + 0.5) / rw * fw, "b": (y - ry + 0.5) / rh * fh, "w": fw, "h": fh})
            rx, ry, rw, rh = self.alloc(fw * DENSITY, fh * DENSITY, painter)
            self.face(f, [(rx, ry), (rx + rw, ry), (rx + rw, ry + rh), (rx, ry + rh)], out)

    def abox(self, lo, hi, mats):
        """An axis-aligned box."""
        (x0, y0, z0), (x1, y1, z1) = lo, hi
        self.box([(x0, y0, z0), (x0, y1, z0), (x0, y1, z1), (x0, y0, z1),
                  (x1, y0, z0), (x1, y1, z0), (x1, y1, z1), (x1, y0, z1)], mats)

    def beam(self, p0, p1, half_y, half_n, mats):
        """A box from p0 to p1 (in the xz plane), `half_y` wide each side, `half_n` thick across the line."""
        d = norm(sub(p1, p0))
        nrm = (-d[2], 0.0, d[0])
        c = []
        for p in (p0, p1):
            for sy, sn in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
                c.append(add(add(p, (0.0, sy * half_y, 0.0)), mul(nrm, sn * half_n)))
        self.box(c, mats)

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
            e1 = norm(side)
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

    def skin(self):
        h = self.shelf_y + self.shelf_h
        h = (h + 7) // 8 * 8
        self.mesh.skin_h = h
        q = Quantizer()
        px = bytearray(SKIN_W * h)
        for rx, ry, rw, rh, painter in self.rects:
            for y in range(ry, ry + rh):
                for x in range(rx, rx + rw):
                    # (a little noise before the nearest colour: neighbours dither between the palette's)
                    c = painter(x, y, rx, ry, rw, rh)
                    # (and a little darker than painted: Quake's model light brightens a skin up to twice)
                    j = (hash2(x, y, 77) - 0.5) * 0.07
                    px[y * SKIN_W + x] = q((c[0] * SKIN_LIGHT + j, c[1] * SKIN_LIGHT + j, c[2] * SKIN_LIGHT + j))
        return bytes(px), q.pal


# ---------------------------------------------------------------------------------------------------------------------
# The fumigator's poison sprayer (review/poisonmodel/mockup.png, its side view).

K = 0.085  # units a mockup pixel
GRIP_PX = (720.0, 272.0)  # the grip's middle (the origin)
AXIS_PY = 165.0  # the tank's and the barrel's line


def X(px):
    return (px - GRIP_PX[0]) * K


def Z(py):
    return (GRIP_PX[1] - py) * K


def R(px):
    return px * K


def poison():
    b = Build()
    za = Z(AXIS_PY)
    a = (0.0, 0.0, za)
    ax = (1.0, 0.0, 0.0)

    # The back: the hose's fitting (where the back tank's hose comes in) and the rear block, a chamfered octagon.
    b.lathe(a, ax, [(X(648), 0.0, m_dark), (X(648), R(22), m_iron), (X(678), R(22), m_dark),
                    (X(678), R(29), m_iron_rivets(8)), (X(702), R(29), None)], 8)
    b.lathe(a, ax, [(X(700), 0.0, m_iron), (X(700), R(48), m_iron), (X(709), R(61), m_iron_rivets(8)),
                    (X(781), R(61), m_iron), (X(790), R(48), m_iron), (X(790), 0.0, None)], 8)
    # The neck into the cage, the cage's back and front rings (riveted), the glass tube between them.
    b.lathe(a, ax, [(X(788), R(40), m_dark), (X(838), R(40), None)], 8)
    b.lathe(a, ax, [(X(834), R(45), m_iron), (X(834), R(58), m_iron_rivets(8)), (X(860), R(58), m_iron),
                    (X(860), R(45), None)], 8)
    b.lathe(a, ax, [(X(858), R(47), m_glass(-0.05)), (X(1035), R(47), None)], 8)
    b.lathe(a, ax, [(X(1033), R(45), m_iron), (X(1033), R(58), m_iron_rivets(8)), (X(1060), R(58), m_iron),
                    (X(1060), R(45), None)], 8)
    # Forward: a neck, a collar block, the ribbed collar, the flared bell with its holes, its mouth.
    b.lathe(a, ax, [(X(1058), R(31), m_dark), (X(1222), R(31), None)], 8)
    b.lathe(a, ax, [(X(1093), R(33), m_iron), (X(1093), R(46), m_iron_rivets(8)), (X(1137), R(46), m_iron),
                    (X(1137), R(33), None)], 8)
    b.lathe(a, ax, [(X(1150), R(34), m_iron), (X(1150), R(47), m_ribs(3)), (X(1218), R(47), m_iron),
                    (X(1218), R(34), None)], 8)
    b.lathe(a, ax, [(X(1216), R(31), m_bell(3, 9)), (X(1330), R(54), m_iron), (X(1324), R(45), m_mouth(7, R(27))),
                    (X(1324), 0.0, None)], 8)
    # The cage's straps along the glass's top and bottom; the rail under it from the rear block to the front lug.
    b.abox((X(858), -R(7), Z(AXIS_PY - 47) - R(3)), (X(1035), R(7), Z(AXIS_PY - 47) + R(8)), m_iron_rivets(1))
    b.abox((X(786), -R(9), Z(224)), (X(1040), R(9), Z(AXIS_PY + 44)), m_iron)
    # The front lug hanging under the front ring (the off hand's hold), a brace up to the collar.
    b.abox((X(1028), -R(14), Z(244)), (X(1054), R(14), Z(206)), m_iron)
    b.beam((X(1052), 0.0, Z(236)), (X(1102), 0.0, Z(204)), R(9), R(7), m_iron)
    # The top rail: the rear riser on the block, the rail, the valve's block on the glass, the brace down to the collar.
    b.abox((X(728), -R(14), Z(104)), (X(778), R(14), Z(36)), m_iron_rivets(1))
    b.abox((X(722), -R(11), Z(96)), (X(1066), R(11), Z(77)), m_iron)
    b.abox((X(960), -R(13), Z(122)), (X(1006), R(13), Z(72)), m_iron_rivets(1))
    b.beam((X(1058), 0.0, Z(86)), (X(1114), 0.0, Z(136)), R(10), R(9), m_iron)
    # The pressure gauge on the rail (its dial on both sides), the valve's stem and its red wheel lying flat on top.
    gr = R(34)
    b.lathe((X(846), -R(15), Z(68)), (0.0, 1.0, 0.0),
            [(0.0, 0.0, m_dial), (0.0, gr, m_brass), (R(30), gr, m_dial), (R(30), 0.0, None)], 8, R=gr)
    b.lathe((X(984), 0.0, Z(76)), (0.0, 0.0, 1.0), [(0.0, R(9), m_iron), (Z(30) - Z(76), R(9), None)], 6,
            up=(1.0, 0.0, 0.0))
    wr = R(50)
    b.lathe((X(984), 0.0, Z(34)), (0.0, 0.0, 1.0),
            [(0.0, 0.0, m_wheel(6)), (0.0, wr, m_red), (R(9), wr, m_wheel(6)), (R(9), 0.0, None)], 6,
            up=(1.0, 0.0, 0.0), phase=0.0, R=wr)
    # The pistol grip under the rear block, raked back; a trigger ahead of it.
    gy = R(20)
    b.box(grip_corners(gy), [m_dark, m_dark, m_iron, m_iron, m_dark, m_dark])
    b.beam((X(770), 0.0, Z(228)), (X(764), 0.0, Z(252)), R(4), R(4), m_dark)
    # (the back tank's hose comes into the fitting at the back: vr_adgunart.cpp poisonInlet)
    return b, {"muzzle": (X(1322), 0.0, za), "inlet": (X(648), 0.0, za),
               "front_lug": (X(1041), 0.0, Z(244)), "grip": (X(720), 0.0, Z(272))}


def grip_corners(gy):
    """The pistol grip's 8 corners (box order: the back face's then the front face's), raked as the mockup's."""
    back_top, back_bot = (X(700), Z(226)), (X(683), Z(318))
    front_top, front_bot = (X(757), Z(226)), (X(737), Z(318))
    # (each face: (y-, low), (y+, low), (y+, high), (y-, high); "x-" the back, "x+" the front)
    return [(back_bot[0], -gy, back_bot[1]), (back_bot[0], gy, back_bot[1]), (back_top[0], gy, back_top[1]),
            (back_top[0], -gy, back_top[1]),
            (front_bot[0], -gy, front_bot[1]), (front_bot[0], gy, front_bot[1]), (front_top[0], gy, front_top[1]),
            (front_top[0], -gy, front_top[1])]


GUNS = {"poison": ("vr_poisonsprayer.mdl", poison)}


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
        write_mdl(path, b.mesh, [skin], "gun", origin=CORNER)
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
            im.putdata([tuple(int(c * 255) for c in pal[i]) for i in skin])
            im.resize((SKIN_W * 3, b.mesh.skin_h * 3), Image.NEAREST).save(preview)
    guard.finish()


if __name__ == "__main__":
    main()
