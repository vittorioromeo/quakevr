#!/usr/bin/env python3
# make_adplasma.py -- Arcane Dimensions' enemy-dropped plasma rifle (WID_ADPLASMA, progs/v_gruntgun.mdl#adv2) as a
# game-ready low-poly model of its own, built from the mockup sheet (plasma_mockup.jpg):
#   progs/vr_adplasma.mdl                (embedded 256x256 Quake-palette skin with fullbright blue-white plasma)
#   progs/vr_adplasma.mdl_0_norm.png     (256x256 RGBA: OpenGL tangent-space normal map RGB + height in Alpha)
#   Misc/quakevr/models_src/adplasma/
#     adplasma_color.png                 (256x256 RGB, Quake-palette hand-painted pixel-art skin)
#     adplasma_emissive.png              (256x256 RGB, emissive/glow mask for plasma cell, core, prong tips)
#     adplasma_height.png                (256x256 L, greyscale height map: white raised, black grooves)
#     adplasma_normal.png                (256x256 RGB, OpenGL tangent-space normal map, green up)
#
# Laid in the AD rifle variants' model space (+x barrel forward, +z up, +y left; pistol grip near origin) and packed
# from the same corner (x -29.9, y -6.170675, z -4.6) as v_gruntgun.mdl / vr_adrifle_base.mdl so slot 27's weapon
# settings, muzzle anchor (33.15, 0.02, 8.08), off-hand foregrip and armed humanoid grips align cleanly.
#
# Usage: python Misc/quakevr/make_adplasma.py [--out progs_dir] [--src src_dir]
import math
import os
import sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import genguard  # noqa: E402
from mdlgen import Mesh, add, cross, dot, mul, norm, sub, write_mdl  # noqa: E402

REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
PALETTE = os.path.join(HERE, "blender", "addons", "quakevr_models", "palettes", "quake.pal")
CORNER = (-29.9, -6.170675, -4.6)  # v_gruntgun.mdl's (the AD variants') scale_origin
SKIN_SIZE = 256
SKIN_LIGHT = 0.62  # lit texel scale (Quake's model lighting brightens skins up to ~2x)
NORMAL_STRENGTH = 4.5  # Sobel height-to-normal slope strength

# ---------------------------------------------------------------------------------------------------------------------
# Deterministic noise, colour helpers, and Quake 256-colour palette quantizer.


def hash2(x, y, seed=0):
    h = (int(x) * 374761393 + int(y) * 668265263 + int(seed) * 2147483647) & 0xFFFFFFFF
    h = ((h ^ (h >> 13)) * 1274126177) & 0xFFFFFFFF
    return ((h ^ (h >> 16)) & 0xFFFF) / 65535.0


def vnoise(x, y, seed=0):
    xi, yi = math.floor(x), math.floor(y)
    fx, fy = x - xi, y - yi
    fx, fy = fx * fx * (3.0 - 2.0 * fx), fy * fy * (3.0 - 2.0 * fy)
    a, b = hash2(xi, yi, seed), hash2(xi + 1, yi, seed)
    c, d = hash2(xi, yi + 1, seed), hash2(xi + 1, yi + 1, seed)
    return (a * (1.0 - fx) + b * fx) * (1.0 - fy) + (c * (1.0 - fx) + d * fx) * fy


def mix(a, b, t):
    return (a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t)


def shade(c, k):
    return (min(1.0, max(0.0, c[0] * k)), min(1.0, max(0.0, c[1] * k)), min(1.0, max(0.0, c[2] * k)))


def clamp01(v):
    return 0.0 if v < 0.0 else (1.0 if v > 1.0 else v)


def load_palette():
    lines = open(PALETTE).read().split("\n")[3:259]
    return [tuple(int(c) / 255.0 for c in line.split()) for line in lines]


class Quantizer:
    """Nearest Quake palette index.
    kind '': lit metal/rust/copper ramps (excludes skin/pink/cyan ramps that look odd on rusty iron).
    kind 'b': lit cobalt/electric blues (208..223) + cool blue-greys (32..47).
    kind 'g': fullbright electric blue-white (244, 245, 246, 254).
    """

    def __init__(self):
        self.pal = load_palette()
        self.memo = {}
        lit = [i for i in range(1, 208) if not (32 <= i < 48 or 112 <= i < 208)]
        blue = list(range(208, 224)) + list(range(32, 48))
        glow_blue = [244, 245, 246, 254]
        self.sets = {"": lit, "b": blue, "g": glow_blue}

    def __call__(self, c, kind=""):
        key = (kind, int(clamp01(c[0]) * 63 + 0.5), int(clamp01(c[1]) * 63 + 0.5), int(clamp01(c[2]) * 63 + 0.5))
        hit = self.memo.get(key)
        if hit is None:
            r, g, b = key[1] / 63.0, key[2] / 63.0, key[3] / 63.0
            best, bd = self.sets[kind][0], 1e9
            for i in self.sets[kind]:
                p = self.pal[i]
                d = 2.0 * (p[0] - r) ** 2 + 4.0 * (p[1] - g) ** 2 + 3.0 * (p[2] - b) ** 2
                if d < bd:
                    best, bd = i, d
            hit = self.memo[key] = best
        return hit


# ---------------------------------------------------------------------------------------------------------------------
# Materials: each returns (rgb, height_0_1, emissive_rgb, pal_kind).
# Flat-lit hand-painted pixel-art palette matching plasma_mockup.jpg:
#   - Pitted rusty iron / dark gunmetal plates with worn steel edges and rivets
#   - Warm burnished copper / bronze induction coils and emitter prong brackets
#   - Vibrant electric blue-white plasma cell with crackling lightning arcs and glowing emitter core

STEEL = (0.34, 0.32, 0.30)
RUST = (0.44, 0.24, 0.12)
RUST_DEEP = (0.30, 0.14, 0.07)
DARK_IRON = (0.17, 0.15, 0.14)
COPPER = (0.64, 0.34, 0.14)
COPPER_DARK = (0.28, 0.14, 0.06)
COPPER_HI = (0.78, 0.46, 0.22)
NO_GLOW = (0.0, 0.0, 0.0)


def rusty_base(x, y, base=RUST, steel=STEEL, seed=1, rust_amt=0.58):
    n = vnoise(x / 5.5, y / 5.5, seed) * 0.6 + vnoise(x / 2.2, y / 2.2, seed + 7) * 0.4
    c = mix(steel, base, clamp01((n - (1.0 - rust_amt) * 0.6) * 2.0))
    r = vnoise(x / 3.8, y / 3.8, seed + 17)
    if r > 0.60:
        c = mix(c, RUST_DEEP, clamp01((r - 0.60) * 3.2))
    h = 0.50 + (n - 0.5) * 0.14
    k = 0.88 + 0.24 * hash2(x, y, seed + 3)
    pit = hash2(x, y, seed + 11)
    if pit > 0.93:
        k *= 0.55
        h -= 0.18
    elif hash2(x, y, seed + 13) > 0.96:
        c = mix(c, (0.70, 0.42, 0.20), 0.55)
        h += 0.08
    return shade(c, k), clamp01(h)


def edge_bevel(c, h, at, px=1.2):
    if "t" in at:
        e = min(at["t"], 1.0 - at["t"]) * at["rh"]
    else:
        e = min(at["u"], at["rw"] - at["u"], at["v"], at["rh"] - at["v"])
    if e < px:
        return shade(c, 0.50), clamp01(h - 0.34)
    if e < px * 2.1:
        return shade(c, 1.13), clamp01(h + 0.20)
    return c, h


def add_rivets(c, h, at, spacing_u=11.0, rows=(0.16, 0.84)):
    if "theta" in at:
        cnt = max(4, int(round(at["rw"] / spacing_u)))
        u_pos = at["theta"] * cnt
        du = (u_pos - round(u_pos)) * (at["rw"] / cnt)
        best_d2, best_du, best_dv = 999.0, 0.0, 0.0
        for row in rows:
            dv = (at["t"] - row) * at["rh"]
            d2 = du * du + dv * dv
            if d2 < best_d2:
                best_d2, best_du, best_dv = d2, du, dv
    else:
        cnt = max(2, int(round(at["rw"] / spacing_u)))
        u_pos = (at["u"] / max(1.0, at["rw"])) * cnt - 0.5
        du = (u_pos - round(u_pos)) * (at["rw"] / cnt)
        best_d2, best_du, best_dv = 999.0, 0.0, 0.0
        for row in rows:
            dv = at["v"] - at["rh"] * row
            d2 = du * du + dv * dv
            if d2 < best_d2:
                best_d2, best_du, best_dv = d2, du, dv
    if best_d2 < 2.1:
        c = shade(mix(c, (0.56, 0.50, 0.42), 0.48), 1.18 if best_du + best_dv < 0 else 0.85)
        h = clamp01(0.96 - best_d2 * 0.12)
    elif best_d2 < 4.5 and best_du + best_dv > 0:
        c = shade(c, 0.48)
        h = clamp01(h - 0.18)
    return c, h


def m_steel(seed=1, rust_amt=0.58, do_rivets=False, rivet_rows=(0.2, 0.8)):
    def f(x, y, at):
        c, h = rusty_base(x, y, seed=seed, rust_amt=rust_amt)
        c, h = edge_bevel(c, h, at)
        if do_rivets:
            c, h = add_rivets(c, h, at, rows=rivet_rows)
        return c, h, NO_GLOW, ""
    return f


def m_dark_metal(seed=4):
    def f(x, y, at):
        c, h = rusty_base(x, y, base=(0.24, 0.16, 0.11), steel=DARK_IRON, seed=seed, rust_amt=0.38)
        c, h = edge_bevel(c, h, at, px=1.0)
        return c, h, NO_GLOW, ""
    return f


def m_grip(x, y, at):
    """Dark iron pistol grip with subtle diagonal knurling."""
    c, h = rusty_base(x, y, base=(0.22, 0.15, 0.11), steel=(0.17, 0.16, 0.15), seed=19, rust_amt=0.30)
    u, v = at["u"], at["v"]
    if 2.0 < u < at["rw"] - 2.0 and 2.0 < v < at["rh"] - 2.0:
        g1 = abs(((u + v) % 3.0) - 1.5)
        g2 = abs(((u - v) % 3.0) - 1.5)
        if g1 < 0.45 or g2 < 0.45:
            c = shade(c, 0.68)
            h = clamp01(h - 0.22)
        else:
            h = clamp01(h + 0.12)
    c, h = edge_bevel(c, h, at, px=1.0)
    return c, h, NO_GLOW, ""


def m_front_receiver_side(x, y, at):
    """Front receiver side plate: riveted rusty steel with 4 vertical cooling vent slots (mockup landmark!)."""
    c, h = rusty_base(x, y, seed=21, rust_amt=0.52)
    u_frac = at["u"] / max(1.0, at["rw"])
    v_frac = at["v"] / max(1.0, at["rh"])
    # 4 vertical vents centered in the middle-forward zone of the plate
    if 0.22 <= u_frac <= 0.78 and 0.24 <= v_frac <= 0.72:
        slot = (u_frac - 0.22) / (0.78 - 0.22) * 4.0
        sf = slot - math.floor(slot)
        if 0.22 <= sf <= 0.72:
            # Deep dark recessed vent slot
            c = (0.05, 0.05, 0.05)
            h = 0.05
            if 0.24 <= v_frac <= 0.30 or 0.66 <= v_frac <= 0.72:
                c = (0.10, 0.09, 0.08)
                h = 0.18
            return c, h, NO_GLOW, ""
        elif 0.10 <= sf < 0.22 or 0.72 < sf <= 0.84:
            # Raised steel louver rim around each vent
            c = shade(c, 1.25)
            h = 0.86
    # Horizontal panel seam below vents
    if abs(v_frac - 0.82) * at["rh"] < 0.8:
        c = shade(c, 0.45)
        h = 0.12
    c, h = edge_bevel(c, h, at, px=1.2)
    c, h = add_rivets(c, h, at, spacing_u=6.5, rows=(0.13, 0.88))
    return c, h, NO_GLOW, ""


def m_copper_coil(coils=5):
    """Prominent multi-ribbed burnished copper induction coil windings."""
    def f(x, y, at):
        t = at["t"]  # 0..1 along barrel
        phase = t * coils
        pf = phase - math.floor(phase)  # 0..1 within one coil winding
        # Rounded ridge profile: 0 at valleys, 1 at crest
        ridge = math.sin(pf * math.pi)
        n = vnoise(x / 3.5, y / 3.5, 33)
        c = mix(COPPER_DARK, COPPER, 0.25 + 0.75 * ridge)
        if ridge > 0.72:
            c = mix(c, COPPER_HI, (ridge - 0.72) * 2.4)
        # Subtle dark patina/grime in the coil valleys
        if ridge < 0.22:
            c = shade(c, 0.45)
        c = shade(c, 0.88 + 0.22 * hash2(x, y, 34) + (n - 0.5) * 0.16)
        h = clamp01(0.10 + 0.88 * (ridge ** 0.8) + (n - 0.5) * 0.06)
        return c, h, NO_GLOW, ""
    return f


def m_copper_prong(hot_tip=False):
    """Chunky burnished copper/rusty emitter prong bracket; optional glowing blue-white inner tip."""
    def f(x, y, at):
        c, h = rusty_base(x, y, base=COPPER, steel=(0.56, 0.34, 0.18), seed=41, rust_amt=0.65)
        if hot_tip:
            u_frac = at["u"] / max(1.0, at["rw"])
            if u_frac < 0.32:
                glow_t = clamp01((0.32 - u_frac) / 0.32)
                em = mix((0.35, 0.65, 1.0), (0.95, 0.98, 1.0), glow_t)
                return em, clamp01(0.75 + 0.2 * glow_t), em, "g"
        c, h = edge_bevel(c, h, at, px=1.0)
        c, h = add_rivets(c, h, at, spacing_u=6.0, rows=(0.5,))
        return c, h, NO_GLOW, ""
    return f


def m_plasma_cell(x, y, at):
    """Glowing blue-white plasma energy cylinder with crackling white/ice-blue electric arcs inside."""
    t = at["t"]      # 0..1 along cell length
    th = at["theta"]  # 0..1 around cylinder
    # Dark end collars at very ends of the glass cylinder
    if t < 0.06 or t > 0.94:
        return (0.14, 0.14, 0.16), 0.78, NO_GLOW, ""
    if t < 0.09 or t > 0.91:
        return (0.06, 0.08, 0.22), 0.35, NO_GLOW, "b"
    # Two intertwined jagged electric lightning arcs running along the cell
    u = t * 9.0
    i0 = math.floor(u)
    fu = u - i0
    arc1 = 0.25 + 0.11 * math.sin(t * math.pi * 6.0) + (hash2(i0, 1, 71) * (1 - fu) + hash2(i0 + 1, 1, 71) * fu - 0.5) * 0.12
    arc2 = 0.75 + 0.11 * math.cos(t * math.pi * 5.0) + (hash2(i0, 2, 72) * (1 - fu) + hash2(i0 + 1, 2, 72) * fu - 0.5) * 0.12
    arc3 = 0.50 + 0.13 * math.sin(t * math.pi * 4.0 + 1.1)
    d1 = min(abs(th - arc1), 1.0 - abs(th - arc1))
    d2 = min(abs(th - arc2), 1.0 - abs(th - arc2))
    d3 = min(abs(th - arc3), 1.0 - abs(th - arc3))
    d = min(d1, d2, d3)
    core_band = math.sin(t * math.pi)
    n = vnoise(x / 3.0, y / 3.0, 73)
    # Smooth glass height (no lumpy lightning bumps in normal map)
    glass_h = 0.52
    if d < 0.038:
        em = (0.97, 0.99, 1.0)
        return em, glass_h, em, "g"
    if d < 0.095:
        em = (0.62, 0.86, 1.0)
        return em, glass_h, em, "g"
    if core_band > 0.40 and (d < 0.16 or n > 0.62):
        em = (0.45, 0.72, 1.0)
        return em, glass_h, em, "g"
    # Deep electric cobalt blue plasma glow around arcs
    c = mix((0.08, 0.12, 0.58), (0.28, 0.42, 0.96), clamp01(0.30 + 0.55 * n + 0.25 * core_band))
    em = mix((0.08, 0.16, 0.58), (0.28, 0.48, 0.96), clamp01(0.25 + 0.6 * core_band))
    return c, glass_h, em, "b"


def m_emitter_core(x, y, at):
    """Intense glowing blue-white central plasma emitter core at the muzzle."""
    t = at["t"] if "t" in at else (at["v"] / max(1.0, at["rh"]))
    # Brightest pure white-cyan at the front tip, electric blue toward the back
    hot = clamp01(1.0 - abs(t - 0.55) * 1.6)
    n = vnoise(x / 2.2, y / 2.2, 81)
    if hot + n * 0.25 > 0.68:
        em = (0.98, 0.99, 1.0)
        return em, 0.85, em, "g"
    if hot + n * 0.25 > 0.35:
        em = (0.58, 0.84, 1.0)
        return em, 0.72, em, "g"
    em = (0.35, 0.58, 1.0)
    return em, 0.60, em, "g"


def m_chamber_inside(x, y, at):
    """Dark recessed emitter chamber with soft blue plasma bounce glow deep inside."""
    t = at["t"]
    if t > 0.55:
        g = clamp01((t - 0.55) / 0.45)
        c = mix((0.10, 0.12, 0.35), (0.38, 0.56, 1.0), g)
        em = mix((0.0, 0.0, 0.0), (0.32, 0.52, 0.95), g)
        return c, 0.30, em, "b"
    return shade(DARK_IRON, 0.65 + 0.2 * hash2(x, y, 88)), 0.22, NO_GLOW, ""


# ---------------------------------------------------------------------------------------------------------------------
# Mesh + non-overlapping 256x256 UV atlas builder.


class Build:
    def __init__(self, density=4.15):
        self.density = density
        self.mesh = Mesh(SKIN_SIZE, SKIN_SIZE, {})
        self.pending = []  # [w, h, painter, faces_list[(pts, norm_uvs, out)]]
        self.rects = []  # (rx, ry, rw, rh, painter)
        self.shelf_y = 0

    def alloc_group(self, w, h, painter):
        w = max(4, min(SKIN_SIZE, int(round(w))))
        h = max(4, min(SKIN_SIZE, int(round(h))))
        group = [w, h, painter, []]
        self.pending.append(group)
        return group

    def face(self, pts, uvs, outward):
        n = cross(sub(pts[1], pts[0]), sub(pts[2], pts[0])) if len(pts) == 3 else \
            cross(sub(pts[2], pts[0]), sub(pts[3], pts[1]))
        if dot(n, n) < 1e-12:
            return
        n = norm(n)
        if dot(n, outward) < 0:
            n = mul(n, -1.0)
            pts, uvs = pts[::-1], uvs[::-1]
        base = len(self.mesh.verts)
        for p, uv in zip(pts, uvs):
            s = max(0, min(SKIN_SIZE - 1, int(round(uv[0]))))
            t = max(0, min(SKIN_SIZE - 1, int(round(uv[1]))))
            self.mesh.verts.append((p, n, (s, t)))
        self.mesh.tris.append((base, base + 2, base + 1))
        if len(pts) == 4:
            self.mesh.tris.append((base, base + 3, base + 2))

    def finalize_uvs(self):
        """Pack all UV islands sorted by height descending onto 256x256 shelves with zero overlap."""
        order = sorted(range(len(self.pending)), key=lambda i: (-self.pending[i][1], -self.pending[i][0]))
        shelves = []  # [y, h, x_used]
        self.shelf_y = 0
        self.rects = []
        for idx in order:
            w, h, painter, faces = self.pending[idx]
            placed = None
            for s in shelves:
                if s[2] + w <= SKIN_SIZE and h <= s[1]:
                    placed = (s[2], s[0], w, h)
                    s[2] += w
                    break
            if placed is None:
                s = [self.shelf_y, h, w]
                shelves.append(s)
                placed = (0, self.shelf_y, w, h)
                self.shelf_y += h
            assert self.shelf_y <= SKIN_SIZE, f"Atlas overflow: {self.shelf_y} > {SKIN_SIZE} (lower density!)"
            rx, ry, rw, rh = placed
            self.rects.append((rx, ry, rw, rh, painter))
            for pts, nuvs, out in faces:
                uvs = [(rx + (rw - 1) * u, ry + (rh - 1) * v) for u, v in nuvs]
                self.face(pts, uvs, out)

    def lathe(self, a, d, profile, sides, up=(0.0, 0.0, 1.0), phase=0.5, dens=1.0, h_mult=1.0):
        d = norm(d)
        e1 = norm(sub(up, mul(d, dot(up, d))))
        e2 = cross(d, e1)

        def ring_dir(k):
            ang = 2.0 * math.pi * (k - 0.5 + phase) / sides
            return add(mul(e1, math.cos(ang)), mul(e2, math.sin(ang)))

        for i in range(len(profile) - 1):
            s0, r0, mat = profile[i]
            s1, r1 = profile[i + 1][0], profile[i + 1][1]
            if mat is None or (r0 == 0 and r1 == 0):
                continue
            seg = math.hypot(s1 - s0, r1 - r0)
            circ = 2.0 * math.pi * max(r0, r1)
            w = max(8, circ * self.density * dens)
            h = max(4, seg * self.density * dens * h_mult)

            def painter(x, y, rx, ry, rw, rh, s0=s0, s1=s1, r0=r0, r1=r1, mat=mat, seg=seg):
                t = (y - ry + 0.5) / rh
                th = (x - rx + 0.5) / rw
                return mat(x, y, {"theta": th, "t": t, "seg": seg, "s": s0 + (s1 - s0) * t,
                                  "r": r0 + (r1 - r0) * t, "rw": rw, "rh": rh})
            grp = self.alloc_group(w, h, painter)
            for k in range(sides):
                c0, c1 = ring_dir(k), ring_dir(k + 1)
                mid = norm(add(c0, c1))
                out = add(mul(d, -(r1 - r0)), mul(mid, s1 - s0))
                p00 = add(add(a, mul(d, s0)), mul(c0, r0))
                p01 = add(add(a, mul(d, s0)), mul(c1, r0))
                p10 = add(add(a, mul(d, s1)), mul(c0, r1))
                p11 = add(add(a, mul(d, s1)), mul(c1, r1))
                u0, u1 = k / sides, (k + 1) / sides
                if r0 == 0:
                    grp[3].append(([add(a, mul(d, s0)), p11, p10], [((u0 + u1) * 0.5, 0.0), (u1, 1.0), (u0, 1.0)], out))
                elif r1 == 0:
                    grp[3].append(([p00, p01, add(a, mul(d, s1))], [(u0, 0.0), (u1, 0.0), ((u0 + u1) * 0.5, 1.0)], out))
                else:
                    grp[3].append(([p00, p01, p11, p10], [(u0, 0.0), (u1, 0.0), (u1, 1.0), (u0, 1.0)], out))

    def box(self, corners, mats, dens=1.0):
        """Hexahedron from 8 corners: (-x: (y-,z-),(y+,z-),(y+,z+),(y-,z+)), then (+x: same).
        mats: single material or 6 materials for (-x, +x, -y, +y, -z, +z)."""
        if not isinstance(mats, (list, tuple)):
            mats = [mats] * 6
        lo, hi = corners[:4], corners[4:]
        centre = mul(add(add(lo[0], lo[2]), add(hi[0], hi[2])), 0.25)
        faces = [
            lo,
            hi,
            [lo[0], lo[3], hi[3], hi[0]],  # -y (right side)
            [lo[1], lo[2], hi[2], hi[1]],  # +y (left side)
            [lo[0], lo[1], hi[1], hi[0]],  # -z (bottom)
            [lo[3], lo[2], hi[2], hi[3]],  # +z (top)
        ]
        for f, mat in zip(faces, mats):
            if mat is None:
                continue
            fc = mul(add(add(f[0], f[1]), add(f[2], f[3])), 0.25)
            out = sub(fc, centre)
            if f is faces[2] or f is faces[3]:
                f = [f[2], f[1], f[0], f[3]]
            fw = math.sqrt(dot(sub(f[1], f[0]), sub(f[1], f[0])))
            fh = math.sqrt(dot(sub(f[3], f[0]), sub(f[3], f[0])))

            def painter(x, y, rx, ry, rw, rh, mat=mat):
                return mat(x, y, {"u": x - rx + 0.5, "v": y - ry + 0.5, "rw": rw, "rh": rh})
            grp = self.alloc_group(fw * self.density * dens, fh * self.density * dens, painter)
            grp[3].append((f, [(0.0, 0.0), (1.0, 0.0), (1.0, 1.0), (0.0, 1.0)], out))

    def abox(self, lo, hi, mats, dens=1.0):
        x0, x1 = min(lo[0], hi[0]), max(lo[0], hi[0])
        y0, y1 = min(lo[1], hi[1]), max(lo[1], hi[1])
        z0, z1 = min(lo[2], hi[2]), max(lo[2], hi[2])
        self.box([(x0, y0, z0), (x0, y1, z0), (x0, y1, z1), (x0, y0, z1),
                  (x1, y0, z0), (x1, y1, z0), (x1, y1, z1), (x1, y0, z1)], mats, dens=dens)

    def bar(self, p0, p1, side, hw, hh, mats, dens=1.0):
        d = norm(sub(p1, p0))
        sv = norm(sub(side, mul(d, dot(side, d))))
        uv = cross(d, sv)
        c = []
        for p in (p0, p1):
            for sy, sn in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
                c.append(add(add(p, mul(sv, sy * hw)), mul(uv, sn * hh)))
        self.box(c, mats, dens=dens)

    def sweep(self, pts, radius, sides, mat, side=(0.0, 1.0, 0.0), dens=0.8):
        along = [0.0]
        for i in range(1, len(pts)):
            along.append(along[-1] + math.sqrt(dot(sub(pts[i], pts[i - 1]), sub(pts[i], pts[i - 1]))))
        circ = 2.0 * math.pi * radius

        def painter(x, y, rx, ry, rw, rh):
            return mat(x, y, {"theta": (x - rx + 0.5) / rw, "t": (y - ry + 0.5) / rh,
                              "seg": along[-1], "r": radius, "rw": rw, "rh": rh})
        grp = self.alloc_group(max(6, circ * self.density * dens), max(6, along[-1] * self.density * dens), painter)
        rings = []
        for i, p in enumerate(pts):
            t = norm(sub(pts[min(i + 1, len(pts) - 1)], pts[max(i - 1, 0)]))
            e1 = norm(sub(side, mul(t, dot(side, t))))
            e2 = norm(cross(t, e1))
            rings.append([add(p, mul(add(mul(e1, math.cos(2.0 * math.pi * k / sides)),
                                         mul(e2, math.sin(2.0 * math.pi * k / sides))), radius))
                          for k in range(sides + 1)])
        for i in range(len(pts) - 1):
            v0, v1 = along[i] / along[-1], along[i + 1] / along[-1]
            for k in range(sides):
                q = [rings[i][k], rings[i][k + 1], rings[i + 1][k + 1], rings[i + 1][k]]
                out = sub(mul(add(q[0], q[1]), 0.5), pts[i])
                u0, u1 = k / sides, (k + 1) / sides
                grp[3].append((q, [(u0, v0), (u1, v0), (u1, v1), (u0, v1)], out))

    def render_maps(self):
        """Render 256x256 Quake-palette skin, RGB colour, emissive mask, height map, and OpenGL normal map."""
        q = Quantizer()
        n = SKIN_SIZE * SKIN_SIZE
        skin_idx = bytearray(n)
        color_rgb = [(24, 20, 18)] * n
        emissive_rgb = [(0, 0, 0)] * n
        height_f = [0.5] * n
        rect_id = [-1] * n

        for rid, (rx, ry, rw, rh, painter) in enumerate(self.rects):
            for y in range(ry, ry + rh):
                for x in range(rx, rx + rw):
                    idx = y * SKIN_SIZE + x
                    rect_id[idx] = rid
                    rgb, h, em, kind = painter(x, y, rx, ry, rw, rh)
                    j = (hash2(x, y, 77) - 0.5) * 0.05
                    k = 1.0 if kind == "g" else SKIN_LIGHT
                    pi = q((rgb[0] * k + j, rgb[1] * k + j, rgb[2] * k + j), kind)
                    skin_idx[idx] = pi
                    # Colour PNG uses the exact Quake palette colour (hand-painted 256-colour skin!)
                    pr, pg, pb = q.pal[pi]
                    color_rgb[idx] = (int(round(pr * 255)), int(round(pg * 255)), int(round(pb * 255)))
                    emissive_rgb[idx] = (int(round(clamp01(em[0]) * 255)),
                                         int(round(clamp01(em[1]) * 255)),
                                         int(round(clamp01(em[2]) * 255)))
                    height_f[idx] = clamp01(h)

        # Compute OpenGL tangent-space normal map (+X right = Red, +Y up = Green, +Z out = Blue)
        # Clamped strictly inside each UV island rect so seams never bleed!
        normal_rgb = [(128, 128, 255)] * n
        normal_rgba = [(128, 128, 255, 128)] * n

        def sample_h(x, y, rid, fallback):
            if 0 <= x < SKIN_SIZE and 0 <= y < SKIN_SIZE and rect_id[y * SKIN_SIZE + x] == rid:
                return height_f[y * SKIN_SIZE + x]
            return fallback

        for y in range(SKIN_SIZE):
            for x in range(SKIN_SIZE):
                idx = y * SKIN_SIZE + x
                rid = rect_id[idx]
                hc = height_f[idx]
                ha = int(round(hc * 255))
                if rid < 0:
                    normal_rgba[idx] = (128, 128, 255, ha)
                    continue
                # 3x3 Sobel kernel
                tl = sample_h(x - 1, y - 1, rid, hc)
                tc = sample_h(x,     y - 1, rid, hc)
                tr = sample_h(x + 1, y - 1, rid, hc)
                ml = sample_h(x - 1, y,     rid, hc)
                mr = sample_h(x + 1, y,     rid, hc)
                bl = sample_h(x - 1, y + 1, rid, hc)
                bc = sample_h(x,     y + 1, rid, hc)
                br = sample_h(x + 1, y + 1, rid, hc)
                # dH/du (+x right), dH/dv (+y UP = top minus bottom!)
                dh_du = (tr + 2.0 * mr + br - (tl + 2.0 * ml + bl)) * 0.25
                dh_dv = (tl + 2.0 * tc + tr - (bl + 2.0 * bc + br)) * 0.25
                nx = -dh_du * NORMAL_STRENGTH
                ny = -dh_dv * NORMAL_STRENGTH
                nz = 1.0
                inv = 1.0 / math.sqrt(nx * nx + ny * ny + nz * nz)
                r = int(round(clamp01(nx * inv * 0.5 + 0.5) * 255))
                g = int(round(clamp01(ny * inv * 0.5 + 0.5) * 255))
                b = int(round(clamp01(nz * inv * 0.5 + 0.5) * 255))
                normal_rgb[idx] = (r, g, b)
                normal_rgba[idx] = (r, g, b, ha)

        height_u8 = [int(round(v * 255)) for v in height_f]
        return bytes(skin_idx), color_rgb, emissive_rgb, height_u8, normal_rgb, normal_rgba


# ---------------------------------------------------------------------------------------------------------------------
# Plasma Rifle geometry from plasma_mockup.jpg (side, top, and front views).
# Side view pixel coords: muzzle core (415, 100), prong tips x=398, grip middle (800, 188), buttplate x=968.
# Scale K = 0.088 places muzzle core at x=+33.88, z=+7.74 (matching slot 27's muzzle_av 33.15, 0.02, 8.08)
# and pistol grip centered at origin (x -3.2..+1.8, z -2.6..+3.5), well inside CORNER (-29.9, -6.17, -4.6).

K = 0.088
GX, GY = 795.0, 188.0


def X(px):
    return (GX - px) * K


def Z(py):
    return (GY - py) * K


def R(px):
    return px * K


def build_plasma_rifle(density=4.55):
    b = Build(density=density)
    za = Z(100)  # barrel / emitter / plasma cell centerline (+7.74)
    ax = (1.0, 0.0, 0.0)
    a = (0.0, 0.0, za)

    steel_riv = m_steel(seed=11, rust_amt=0.58, do_rivets=True)
    steel_plain = m_steel(seed=13, rust_amt=0.55, do_rivets=False)
    steel_dark = m_dark_metal(seed=17)
    steel_butt = m_steel(seed=23, rust_amt=0.68, do_rivets=True, rivet_rows=(0.25, 0.75))

    # 1. REAR STOCK: heavy raked rusty buttplate + horizontal rods + curved lower support bars
    bw = R(24)
    b.box([
        (X(956), -bw, Z(162)), (X(956), bw, Z(162)), (X(972), bw, Z(64)), (X(972), -bw, Z(64)),
        (X(918), -bw, Z(156)), (X(918), bw, Z(156)), (X(930), bw, Z(62)), (X(930), -bw, Z(62)),
    ], steel_butt, dens=0.95)
    # Upper-side twin structural rods + central thicker tube + lower angled support tubes
    for sy in (-1.0, 1.0):
        b.bar((X(924), sy * R(13), Z(80)), (X(860), sy * R(13), Z(74)), (0.0, 1.0, 0.0), R(4.5), R(4.5),
              [None, None, steel_dark, steel_dark, steel_dark, steel_dark], dens=0.7)
        b.bar((X(918), sy * R(12), Z(140)), (X(888), sy * R(12), Z(126)), (0.0, 1.0, 0.0), R(4.2), R(4.2),
              [None, None, steel_dark, steel_dark, steel_dark, steel_dark], dens=0.7)
        b.bar((X(888), sy * R(12), Z(126)), (X(860), sy * R(12), Z(116)), (0.0, 1.0, 0.0), R(4.2), R(4.2),
              [None, None, steel_dark, steel_dark, steel_dark, steel_dark], dens=0.7)
    b.lathe(a, ax, [(X(926), R(8.5), steel_dark), (X(858), R(8.5), None)], 6, dens=0.7)

    # 2. REAR RECEIVER BLOCK & HEAVY RIVETED COLLAR
    b.abox((X(864), -R(28), Z(136)), (X(816), R(28), Z(66)), steel_riv, dens=0.95)
    # Heavy riveted rear collar framing the back of the plasma cell bay
    b.abox((X(818), -R(36), Z(150)), (X(766), R(36), Z(56)), steel_riv, dens=1.05)

    # 3. PISTOL GRIP & TRIGGER
    gw = R(17)
    b.box([
        (X(828), -gw, Z(218)), (X(828), gw, Z(218)), (X(802), gw, Z(148)), (X(802), -gw, Z(148)),
        (X(796), -gw, Z(218)), (X(796), gw, Z(218)), (X(768), gw, Z(148)), (X(768), -gw, Z(148)),
    ], [steel_dark, steel_dark, m_grip, m_grip, steel_dark, None], dens=0.95)
    # Trigger blade ahead of grip
    b.bar((X(766), 0.0, Z(150)), (X(758), 0.0, Z(168)), (0.0, 1.0, 0.0), R(4), R(4), steel_dark, dens=0.6)

    # 4. GLOWING PLASMA CELL BAY (open on BOTH sides and through top slot!)
    # Lower receiver spine under plasma cell
    b.abox((X(768), -R(31), Z(150)), (X(666), R(31), Z(126)),
           [None, None, steel_riv, steel_riv, steel_plain, steel_dark], dens=0.95)
    # Twin upper side rails framing the plasma cell (leaving central top slot open so plasma glows from top too!)
    for sy in (-1.0, 1.0):
        y0, y1 = (R(15), R(31)) if sy > 0 else (-R(31), -R(15))
        b.abox((X(768), y0, Z(82)), (X(666), y1, Z(62)),
               [None, None, steel_riv, steel_riv, steel_dark, steel_plain], dens=0.9)
    # Central glowing blue-white plasma cylinder (visible from left, right, AND top!)
    b.lathe((0.0, 0.0, Z(104)), ax, [(X(767), R(22), m_plasma_cell), (X(667), R(22), None)], 8, dens=1.25)
    # Rear top conduit rail connecting carry handle back to rear collar
    b.bar((X(768), 0.0, Z(58)), (X(726), 0.0, Z(52)), (0.0, 1.0, 0.0), R(6.5), R(4.5), steel_dark, dens=0.7)
    b.bar((X(726), 0.0, Z(52)), (X(692), 0.0, Z(58)), (0.0, 1.0, 0.0), R(6.5), R(4.5), steel_dark, dens=0.7)

    # 5. TOP CARRY HANDLE / SIGHT RAIL
    hw = R(13)
    b.abox((X(692), -hw, Z(49)), (X(602), hw, Z(36)), steel_riv, dens=0.95)
    b.abox((X(692), -hw, Z(64)), (X(674), hw, Z(48)), [steel_plain, steel_plain, steel_plain, steel_plain, None, None], dens=0.8)
    b.abox((X(620), -hw, Z(64)), (X(602), hw, Z(48)), [steel_plain, steel_plain, steel_plain, steel_plain, None, None], dens=0.8)

    # 6. FRONT RECEIVER HOUSING (riveted steel with 4 vertical cooling vents on both sides!)
    b.abox((X(668), -R(34), Z(150)), (X(590), R(34), Z(60)),
           [steel_plain, None, m_front_receiver_side, m_front_receiver_side, steel_plain, steel_riv], dens=1.15)
    # Heavy front riveted flange collar
    b.abox((X(592), -R(38), Z(154)), (X(558), R(38), Z(56)), steel_riv, dens=1.05)

    # 7. STEPPED UNDER-BARREL FOREGRIP / BATTERY HOUSING + LOWER FEED CONDUIT PIPE
    # Front riveted vertical strap block
    b.abox((X(608), -R(27), Z(194)), (X(578), R(27), Z(150)), steel_riv, dens=0.9)
    # Main stepped under-barrel battery housing (off-hand foregrip!)
    b.abox((X(736), -R(26), Z(194)), (X(606), R(26), Z(150)), steel_riv, dens=0.95)
    # Raised central riveted clamp band on the under-barrel block
    b.abox((X(680), -R(30), Z(198)), (X(638), R(30), Z(148)), steel_riv, dens=0.95)
    # Curved lower feed pipe from under-barrel front forward to copper coil collar
    pipe_pts = [(X(580), 0.0, Z(168)), (X(548), 0.0, Z(168)), (X(522), 0.0, Z(156)), (X(504), 0.0, Z(134))]
    b.sweep(pipe_pts, R(6.5), 4, steel_dark, dens=0.65)

    # 8. FORWARD BARREL NECK & COPPER INDUCTION COIL COLLAR
    # Transition barrel drum between front flange and coils
    b.lathe(a, ax, [(X(560), R(32), steel_dark), (X(526), R(32), None)], 8, dens=0.9)
    # Prominent multi-ribbed copper induction coil collar (beveled ends, rich copper windings)
    coil_mat = m_copper_coil(coils=5)
    b.lathe(a, ax, [
        (X(528), R(28), steel_dark),
        (X(526), R(36), m_copper_prong(False)),
        (X(520), R(41), coil_mat),
        (X(488), R(41), m_copper_prong(False)),
        (X(482), R(35), steel_dark),
        (X(480), R(26), None),
    ], 10, dens=1.1, h_mult=2.2)
    # Front iron collar ahead of copper coils
    b.lathe(a, ax, [
        (X(482), R(26), steel_riv),
        (X(462), R(26), steel_dark),
        (X(462), R(20), None),
    ], 8, dens=0.9)

    # 9. FRONT EMITTER CHAMBER, GLOWING CENTRAL PLASMA CORE & 4 DIAGONAL COPPER-TIPPED PRONGS
    # Outer emitter housing ring
    b.lathe(a, ax, [
        (X(464), R(21), steel_riv),
        (X(432), R(23), steel_dark),
        (X(432), R(18), None),
    ], 8, dens=0.9)
    # Recessed inner emitter chamber wall (facing inward/forward, blue bounce glow deep inside)
    b.lathe(a, ax, [
        (X(432), R(18), m_chamber_inside),
        (X(456), R(16), m_chamber_inside),
        (X(456), 0.0, None),
    ], 8, dens=0.8)
    # Glowing blue-white central plasma emitter core (clearly visible in side, top, front & FP views!)
    b.lathe(a, ax, [
        (X(446), 0.0, m_emitter_core),
        (X(440), R(9.5), m_emitter_core),
        (X(422), R(12.5), m_emitter_core),
        (X(408), R(7.0), m_emitter_core),
        (X(404), 0.0, None),
    ], 8, dens=1.15)
    # 4 chunky riveted copper-tipped emitter prongs at 45°, 135°, 225°, 315°
    # (Matches front view's 4 diagonal brackets AND projects to top/bottom in side view & left/right in top view!)
    prong_mat = m_copper_prong(hot_tip=False)
    prong_tip = m_copper_prong(hot_tip=True)
    for k in range(4):
        ang = math.radians(45.0 + 90.0 * k)
        cy, cz = math.cos(ang), math.sin(ang)
        rad = (0.0, cy, cz)
        tang = (0.0, -cz, cy)
        # Rear bracket arm extending forward from emitter neck
        p0 = (X(458), cy * R(22), za + cz * R(22))
        p1 = (X(412), cy * R(24), za + cz * R(24))
        b.bar(p0, p1, tang, R(7.5), R(5.5),
              [None, prong_mat, prong_mat, prong_mat, prong_mat, prong_mat], dens=0.85)
        # Front inward-hooked copper emitter tip framing the glowing core
        p2 = (X(414), cy * R(23), za + cz * R(23))
        p3 = (X(398), cy * R(16), za + cz * R(16))
        b.bar(p2, p3, tang, R(7.0), R(5.2),
              [None, prong_tip, prong_mat, prong_mat, prong_tip, prong_mat], dens=0.85)

    b.finalize_uvs()
    anchors = {
        "muzzle_core": (X(415), 0.0, za),
        "prong_tips": (X(398), 0.0, za),
        "foregrip": (X(660), 0.0, Z(194)),
        "grip": (X(798), 0.0, Z(184)),
    }
    return b, anchors


def save_rgb_png(path, size, pixels):
    im = Image.new("RGB", (size, size))
    im.putdata(pixels)
    im.save(path)


def save_rgba_png(path, size, pixels):
    im = Image.new("RGBA", (size, size))
    im.putdata(pixels)
    im.save(path)


def save_l_png(path, size, pixels):
    im = Image.new("L", (size, size))
    im.putdata(pixels)
    im.save(path)


def main():
    args = sys.argv[1:]
    out_dir = os.path.join(REPO, "quakevr", "progs")
    src_dir = os.path.join(REPO, "Misc", "quakevr", "models_src", "adplasma")
    if "--out" in args:
        i = args.index("--out")
        out_dir = args[i + 1]
        del args[i:i + 2]
    if "--src" in args:
        i = args.index("--src")
        src_dir = args[i + 1]
        del args[i:i + 2]

    os.makedirs(out_dir, exist_ok=True)
    os.makedirs(src_dir, exist_ok=True)

    mdl_path = os.path.join(out_dir, "vr_adplasma.mdl")
    progs_norm_path = os.path.join(out_dir, "vr_adplasma.mdl_0_norm.png")
    color_path = os.path.join(src_dir, "adplasma_color.png")
    emissive_path = os.path.join(src_dir, "adplasma_emissive.png")
    height_path = os.path.join(src_dir, "adplasma_height.png")
    normal_path = os.path.join(src_dir, "adplasma_normal.png")

    all_outputs = [mdl_path, progs_norm_path, color_path, emissive_path, height_path, normal_path]
    guard = genguard.Guard("make_adplasma.py", all_outputs)

    b, anchors = build_plasma_rifle()
    ntris = len(b.mesh.tris)
    nverts = len(b.mesh.verts)
    assert 400 <= ntris <= 900, f"Triangle count {ntris} outside 400..900!"

    skin_idx, color_rgb, emissive_rgb, height_u8, normal_rgb, normal_rgba = b.render_maps()
    write_mdl(mdl_path, b.mesh, [skin_idx], "gun", origin=CORNER, flags=0)
    save_rgba_png(progs_norm_path, SKIN_SIZE, normal_rgba)
    save_rgb_png(color_path, SKIN_SIZE, color_rgb)
    save_rgb_png(emissive_path, SKIN_SIZE, emissive_rgb)
    save_l_png(height_path, SKIN_SIZE, height_u8)
    save_rgb_png(normal_path, SKIN_SIZE, normal_rgb)

    lo = [min(v[0][k] for v in b.mesh.verts) for k in range(3)]
    hi = [max(v[0][k] for v in b.mesh.verts) for k in range(3)]
    used_px = sum(rw * rh for _, _, rw, rh, _ in b.rects)
    print(f"vr_adplasma.mdl: {ntris} triangles, {nverts} vertices, skin {SKIN_SIZE}x{SKIN_SIZE} "
          f"(shelf_y={b.shelf_y}/{SKIN_SIZE}, fill={100.0 * used_px / (SKIN_SIZE * SKIN_SIZE):.1f}%)")
    print(f"  box: {' '.join(f'{v:.2f}' for v in lo)} .. {' '.join(f'{v:.2f}' for v in hi)}")
    for k, v in anchors.items():
        print(f"  {k}: {v[0]:.4f} {v[1]:.4f} {v[2]:.4f}")

    guard.finish()


if __name__ == "__main__":
    main()
