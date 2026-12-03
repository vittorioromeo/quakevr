#!/usr/bin/env python3
# make_addefender.py -- Arcane Dimensions' Defender's Shotgun (WID_ADDEFENDER, progs/v_gruntgun.mdl#adv3) as a
# game-ready low-poly model of its own, built from the mockup sheet (defender_mockup.jpg):
#   progs/vr_addefender.mdl                (embedded 256x256 Quake-palette hand-painted skin)
#   progs/vr_addefender.mdl_0_norm.png     (256x256 RGBA: OpenGL tangent-space normal map RGB + height in Alpha)
#   Misc/quakevr/models_src/addefender/
#     addefender_color.png                 (256x256 RGB, Quake-palette hand-painted pixel-art skin)
#     addefender_height.png                (256x256 L, greyscale height map: white raised, black grooves)
#     addefender_normal.png                (256x256 RGB, OpenGL tangent-space normal map, green up)
#
# Laid in the AD rifle variants' model space (+x barrel forward, +z up, +y left; grip/wrist near origin) and packed
# from the same corner (x -29.9, y -6.170675, z -4.6) as v_gruntgun.mdl / vr_adrifle_base.mdl so slot 28's weapon
# settings, muzzle anchor (33.15, 0.02, 8.08), off-hand foregrip and armed humanoid grips align cleanly.
#
# Usage: python Misc/quakevr/make_addefender.py [--out progs_dir] [--src src_dir]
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
    kind '': lit iron/rust/wood ramps (greys 1..15, warm browns 16..31, olive/bronze 48..111, deep rust 144..159).
    kind 'r': crimson/red paint + iron/rust wear (adds 64..79 red ramp).
    """

    def __init__(self):
        self.pal = load_palette()
        self.memo = {}
        # Exclude cyan/blue-grey (32..47) and flesh/pink/purple/pale (112..207)
        lit = list(range(1, 32)) + list(range(48, 64)) + list(range(80, 112))
        red = lit + list(range(64, 80))
        self.sets = {"": lit, "r": red}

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
# Materials: each returns (rgb, height_0_1, pal_kind).
# Flat-lit hand-painted pixel-art palette matching defender_mockup.jpg:
#   - Heavy pitted dark rusty iron barrels, collars, latch, trigger guard, buttplate
#   - Weathered crimson/red painted receiver middle band with chipped steel edges & rivets
#   - Dark weathered wood stock with crisp wood grain ridges & cracks
#   - Chunky ribbed dark brown leather/wood pump foregrip

STEEL = (0.36, 0.34, 0.31)
RUST = (0.44, 0.25, 0.13)
RUST_DEEP = (0.28, 0.14, 0.07)
DARK_IRON = (0.18, 0.15, 0.13)
CRIMSON = (0.50, 0.11, 0.07)
CRIMSON_DARK = (0.26, 0.05, 0.03)
WOOD_MID = (0.36, 0.21, 0.11)
WOOD_DARK = (0.16, 0.09, 0.04)
WOOD_HI = (0.48, 0.31, 0.17)
GRIP_MID = (0.38, 0.19, 0.10)
GRIP_DARK = (0.15, 0.07, 0.03)


def rusty_base(x, y, base=RUST, steel=STEEL, seed=1, rust_amt=0.58):
    n = vnoise(x / 5.5, y / 5.5, seed) * 0.6 + vnoise(x / 2.2, y / 2.2, seed + 7) * 0.4
    c = mix(steel, base, clamp01((n - (1.0 - rust_amt) * 0.6) * 2.0))
    r = vnoise(x / 3.8, y / 3.8, seed + 17)
    if r > 0.58:
        c = mix(c, RUST_DEEP, clamp01((r - 0.58) * 3.0))
    h = 0.50 + (n - 0.5) * 0.14
    k = 0.88 + 0.24 * hash2(x, y, seed + 3)
    pit = hash2(x, y, seed + 11)
    if pit > 0.92:
        k *= 0.55
        h -= 0.18
    elif hash2(x, y, seed + 13) > 0.96:
        c = mix(c, (0.66, 0.42, 0.22), 0.50)
        h += 0.08
    return shade(c, k), clamp01(h)


def edge_bevel(c, h, at, px=1.2):
    if "t" in at:
        e = min(at["t"], 1.0 - at["t"]) * at["rh"]
    else:
        e = min(at["u"], at["rw"] - at["u"], at["v"], at["rh"] - at["v"])
    if e < px:
        return shade(c, 0.48), clamp01(h - 0.36)
    if e < px * 2.1:
        return shade(c, 1.15), clamp01(h + 0.22)
    return c, h


def add_rivets(c, h, at, spacing_u=9.0, rows=(0.18, 0.82)):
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
    if best_d2 < 2.2:
        c = shade(mix(c, (0.58, 0.52, 0.44), 0.52), 1.18 if best_du + best_dv < 0 else 0.84)
        h = clamp01(0.96 - best_d2 * 0.12)
    elif best_d2 < 4.8 and best_du + best_dv > 0:
        c = shade(c, 0.46)
        h = clamp01(h - 0.18)
    return c, h


def m_steel(seed=1, rust_amt=0.58, do_rivets=False, rivet_rows=(0.22, 0.78), spacing=9.0):
    def f(x, y, at):
        c, h = rusty_base(x, y, seed=seed, rust_amt=rust_amt)
        c, h = edge_bevel(c, h, at)
        if do_rivets:
            c, h = add_rivets(c, h, at, spacing_u=spacing, rows=rivet_rows)
        return c, h, ""
    return f


def m_collar_band(seed=14, rust_amt=0.48, rows=(0.5,), spacing=6.5):
    """Heavy riveted iron strap / collar band (barrel clamp, receiver collars, wrist strap, buttplate)."""
    def f(x, y, at):
        c, h = rusty_base(x, y, base=(0.40, 0.25, 0.14), steel=(0.42, 0.39, 0.36), seed=seed, rust_amt=rust_amt)
        c, h = edge_bevel(c, h, at, px=1.1)
        c, h = add_rivets(c, h, at, spacing_u=spacing, rows=rows)
        return c, h, ""
    return f


def m_barrel(seed=5):
    """Heavy dark rusty iron shotgun barrel with subtle longitudinal wear streaks and muzzle soot."""
    def f(x, y, at):
        c, h = rusty_base(x, y, base=(0.42, 0.24, 0.12), steel=(0.30, 0.28, 0.26), seed=seed, rust_amt=0.64)
        t = at.get("t", 0.5)
        # Subtle lengthwise brushed iron grain + soot darkening near muzzle (t near 1)
        streak = vnoise(at.get("theta", 0.5) * 18.0, t * 4.0, seed + 29)
        c = shade(c, 0.86 + 0.28 * streak)
        h = clamp01(h + (streak - 0.5) * 0.10)
        if t > 0.84:
            soot = clamp01((t - 0.84) / 0.16)
            c = shade(c, 1.0 - 0.35 * soot)
        c, h = edge_bevel(c, h, at, px=0.9)
        return c, h, ""
    return f


def m_bore(x, y, at):
    """Deep dark soot-black hollow barrel bore."""
    t = at.get("t", 0.5)
    k = 0.04 + 0.06 * (1.0 - t) + 0.02 * hash2(x, y, 91)
    return (k, k * 0.9, k * 0.85), 0.05, ""


def m_dark_metal(seed=4):
    def f(x, y, at):
        c, h = rusty_base(x, y, base=(0.24, 0.16, 0.11), steel=DARK_IRON, seed=seed, rust_amt=0.38)
        c, h = edge_bevel(c, h, at, px=1.0)
        return c, h, ""
    return f


def m_crimson_receiver(seed=27, do_rivets=False):
    """Weathered crimson/red painted iron receiver band with chipped rusty edges & grime streaks."""
    def f(x, y, at):
        n = vnoise(x / 4.2, y / 4.2, seed) * 0.65 + vnoise(x / 1.9, y / 1.9, seed + 5) * 0.35
        wear = vnoise(x / 3.0, y / 6.5, seed + 13)
        c = mix(CRIMSON_DARK, CRIMSON, clamp01(0.30 + 0.75 * n))
        h = 0.52 + (n - 0.5) * 0.12
        # Vertical grime & chipped paint revealing underlying dark iron/rust
        if wear > 0.74:
            chip = clamp01((wear - 0.74) / 0.26)
            iron_c, iron_h = rusty_base(x, y, seed=seed + 31, rust_amt=0.55)
            c = mix(c, iron_c, chip * 0.85)
            h = clamp01(h - 0.12 * chip)
        # Edge chipping along panel borders
        if "t" in at:
            e = min(at["t"], 1.0 - at["t"]) * at["rh"]
        else:
            e = min(at["u"], at["rw"] - at["u"], at["v"], at["rh"] - at["v"])
        if e < 1.2:
            c = shade(mix(c, DARK_IRON, 0.7), 0.55)
            h = clamp01(h - 0.34)
        elif e < 2.5 and hash2(x, y, seed + 19) > 0.45:
            c = mix(c, STEEL, 0.55)
            h = clamp01(h + 0.14)
        else:
            c = shade(c, 0.90 + 0.20 * hash2(x, y, seed + 9))
        if do_rivets:
            c, h = add_rivets(c, h, at, spacing_u=8.0, rows=(0.18, 0.82))
        return c, clamp01(h), "r"
    return f


def m_wood(seed=41):
    """Dark weathered shotgun stock wood with crisp horizontal wood grain ridges, knots, and dark cracks."""
    def f(x, y, at):
        u = at["u"] if "u" in at else at["theta"] * at["rw"]
        v = at["v"] if "v" in at else at["t"] * at["rh"]
        # Long wood grain fibers running along u (length of stock)
        warp = vnoise(u / 9.0, v / 5.0, seed + 3) * 2.4
        grain = vnoise(u / 11.0, (v + warp) / 1.7, seed) * 0.65 + vnoise(u / 4.5, (v + warp) / 1.1, seed + 7) * 0.35
        c = mix(WOOD_DARK, WOOD_MID, clamp01(grain * 1.25))
        h = 0.45 + (grain - 0.5) * 0.34
        # Occasional raised grain highlight & dark deep wood cracks
        if grain > 0.68:
            c = mix(c, WOOD_HI, clamp01((grain - 0.68) * 2.5))
            h += 0.14
        crack = vnoise(u / 14.0, (v + warp * 0.6) / 1.2, seed + 19)
        if crack < 0.20:
            c = shade(WOOD_DARK, 0.48)
            h = 0.10
        c = shade(c, 0.90 + 0.20 * hash2(x, y, seed + 11))
        c, h = edge_bevel(c, h, at, px=1.0)
        return c, clamp01(h), ""
    return f


def m_pump_half_rib(rising=True, seed=53):
    """Half of a chunky ribbed leather/wood pump foregrip segment (valley->crest or crest->valley)."""
    def f(x, y, at):
        t = at["t"]
        ridge = math.sin(t * math.pi * 0.5) if rising else math.cos(t * math.pi * 0.5)
        n = vnoise(x / 3.5, y / 2.5, seed)
        c = mix(GRIP_DARK, GRIP_MID, 0.18 + 0.82 * ridge)
        if ridge > 0.72:
            c = mix(c, WOOD_HI, (ridge - 0.72) * 1.9)
        if ridge < 0.25:
            c = shade(c, 0.42)
        c = shade(c, 0.88 + 0.24 * hash2(x, y, seed + 5) + (n - 0.5) * 0.16)
        h = clamp01(0.08 + 0.88 * (ridge ** 0.78) + (n - 0.5) * 0.08)
        return c, h, ""
    return f


# ---------------------------------------------------------------------------------------------------------------------
# Mesh + non-overlapping 256x256 UV atlas builder.


class Build:
    def __init__(self, density=3.95):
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

    def chamfer_prism(self, x0, x1, y_hw, z_lo, z_hi, ch_top, ch_bot, mat_side, mat_cap0=None, mat_cap1=None, dens=1.0):
        """8-sided chamfered rectangular prism along +x (matches the chunky bevelled receiver & collars!)."""
        pts2d = [
            (-y_hw + ch_bot, z_lo),
            (y_hw - ch_bot, z_lo),
            (y_hw, z_lo + ch_bot),
            (y_hw, z_hi - ch_top),
            (y_hw - ch_top, z_hi),
            (-y_hw + ch_top, z_hi),
            (-y_hw, z_hi - ch_top),
            (-y_hw, z_lo + ch_bot),
        ]
        cy = 0.0
        cz = 0.5 * (z_lo + z_hi)
        perim = 0.0
        for k in range(8):
            a2, b2 = pts2d[k], pts2d[(k + 1) % 8]
            perim += math.hypot(b2[0] - a2[0], b2[1] - a2[1])
        length = abs(x1 - x0)
        w = max(8, perim * self.density * dens)
        h = max(4, length * self.density * dens)

        def painter(x, y, rx, ry, rw, rh, mat=mat_side):
            t = (y - ry + 0.5) / rh
            th = (x - rx + 0.5) / rw
            return mat(x, y, {"theta": th, "t": t, "rw": rw, "rh": rh})

        grp = self.alloc_group(w, h, painter)
        acc = 0.0
        for k in range(8):
            a2, b2 = pts2d[k], pts2d[(k + 1) % 8]
            elen = math.hypot(b2[0] - a2[0], b2[1] - a2[1])
            u0, u1 = acc / perim, (acc + elen) / perim
            acc += elen
            p00 = (x0, a2[0], a2[1])
            p01 = (x0, b2[0], b2[1])
            p11 = (x1, b2[0], b2[1])
            p10 = (x1, a2[0], a2[1])
            my = 0.5 * (a2[0] + b2[0]) - cy
            mz = 0.5 * (a2[1] + b2[1]) - cz
            out = (0.0, my, mz)
            grp[3].append(([p00, p01, p11, p10], [(u0, 0.0), (u1, 0.0), (u1, 1.0), (u0, 1.0)], out))

        for xm, mat_cap, sx in ((x0, mat_cap0, -1.0), (x1, mat_cap1, 1.0)):
            if mat_cap is None:
                continue
            cw = max(6, 2.0 * y_hw * self.density * dens * 0.7)
            ch = max(6, (z_hi - z_lo) * self.density * dens * 0.7)

            def cpainter(x, y, rx, ry, rw, rh, mat=mat_cap):
                return mat(x, y, {"u": x - rx + 0.5, "v": y - ry + 0.5, "rw": rw, "rh": rh})
            cgrp = self.alloc_group(cw, ch, cpainter)
            mid = (xm, cy, cz)
            for k in range(8):
                a2, b2 = pts2d[k], pts2d[(k + 1) % 8]
                ua = (a2[0] + y_hw) / (2.0 * y_hw)
                va = (z_hi - a2[1]) / (z_hi - z_lo)
                ub = (b2[0] + y_hw) / (2.0 * y_hw)
                vb = (z_hi - b2[1]) / (z_hi - z_lo)
                cgrp[3].append(([mid, (xm, a2[0], a2[1]), (xm, b2[0], b2[1])],
                                [(0.5, 0.5), (ua, va), (ub, vb)], (sx, 0.0, 0.0)))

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

    def render_maps(self):
        """Render 256x256 Quake-palette skin, RGB colour, greyscale height map, and OpenGL normal map."""
        q = Quantizer()
        n = SKIN_SIZE * SKIN_SIZE
        skin_idx = bytearray(n)
        color_rgb = [(24, 20, 18)] * n
        height_f = [0.5] * n
        rect_id = [-1] * n

        for rid, (rx, ry, rw, rh, painter) in enumerate(self.rects):
            for y in range(ry, ry + rh):
                for x in range(rx, rx + rw):
                    idx = y * SKIN_SIZE + x
                    rect_id[idx] = rid
                    rgb, h, kind = painter(x, y, rx, ry, rw, rh)
                    j = (hash2(x, y, 77) - 0.5) * 0.05
                    pi = q((rgb[0] * SKIN_LIGHT + j, rgb[1] * SKIN_LIGHT + j, rgb[2] * SKIN_LIGHT + j), kind)
                    skin_idx[idx] = pi
                    pr, pg, pb = q.pal[pi]
                    color_rgb[idx] = (int(round(pr * 255)), int(round(pg * 255)), int(round(pb * 255)))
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
                tl = sample_h(x - 1, y - 1, rid, hc)
                tc = sample_h(x,     y - 1, rid, hc)
                tr = sample_h(x + 1, y - 1, rid, hc)
                ml = sample_h(x - 1, y,     rid, hc)
                mr = sample_h(x + 1, y,     rid, hc)
                bl = sample_h(x - 1, y + 1, rid, hc)
                bc = sample_h(x,     y + 1, rid, hc)
                br = sample_h(x + 1, y + 1, rid, hc)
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
        return bytes(skin_idx), color_rgb, height_u8, normal_rgb, normal_rgba


# ---------------------------------------------------------------------------------------------------------------------
# Defender's Shotgun geometry from defender_mockup.jpg (side, top, front, and first-person views).
# Side view pixel coords: muzzle face x=397, clamp band x=450..484, ribbed pump x=493..605,
# receiver x=618..752 (crimson band x=642..695, top latch x=622..728, trigger guard x=635..705),
# angled wrist collar x=782..814, wooden buttstock x=815..955, steel buttplate x=955..988.
# Scale K = 0.095, GX = 746, GY = 183 places muzzle face at x=+33.16, upper barrel centerline at z=+8.08
# (matching slot 28's muzzle_av 33.15, 0.02, 8.08), wrist/grip near origin, well inside CORNER (-29.9, -6.17, -4.6).

K = 0.095
GX, GY = 746.0, 183.0


def X(px):
    return (GX - px) * K


def Z(py):
    return (GY - py) * K


def R(px):
    return px * K


def build_defender_shotgun(density=3.75):
    b = Build(density=density)
    ax = (1.0, 0.0, 0.0)
    z_bar = Z(98)   # upper double-barrel centerline (+8.075, matches muzzle_av.z 8.08!)
    z_tube = Z(160)  # under-barrel tube & pump foregrip centerline (+2.185)

    barrel_mat = m_barrel(seed=5)
    collar_mat = m_collar_band(seed=14, rust_amt=0.48, rows=(0.5,), spacing=6.5)
    collar_2r = m_collar_band(seed=18, rust_amt=0.52, rows=(0.24, 0.76), spacing=7.5)
    steel_riv = m_steel(seed=11, rust_amt=0.56, do_rivets=True)
    steel_plain = m_steel(seed=13, rust_amt=0.54, do_rivets=False)
    steel_dark = m_dark_metal(seed=17)
    crimson_mat = m_crimson_receiver(seed=27, do_rivets=False)
    wood_mat = m_wood(seed=41)
    pump_rise = m_pump_half_rib(rising=True, seed=53)
    pump_fall = m_pump_half_rib(rising=False, seed=59)

    # 1. DOUBLE BARRELS (SIDE-BY-SIDE, chunky 8-sided octagonal iron with deep dark hollow bores!)
    # Placed symmetrically at y = +/- R(26.0), outer radius R(29.0), inner bore radius R(19.5).
    # Bore back face ends at X(444) (ahead of clamp band cap at X(448)) so bores stay cleanly hollow & black!
    for sy in (-1.0, 1.0):
        ba = (0.0, sy * R(26.0), z_bar)
        b.lathe(ba, ax, [
            (X(624), R(29.0), barrel_mat),   # outer octagonal barrel wall back to receiver
            (X(397), R(29.0), steel_dark),   # muzzle bevel lip
            (X(397), R(19.5), m_bore),       # deep dark hollow bore wall
            (X(444), R(17.5), m_bore),       # bore back face (deep inside)
            (X(444), 0.0, None),
        ], 8, phase=0.5, dens=0.92)

    # 2. UNDER-BARREL MAGAZINE / SUPPORT TUBE (centered under the double barrels, flush with muzzle)
    ta = (0.0, 0.0, z_tube)
    b.lathe(ta, ax, [
        (X(624), R(23.5), barrel_mat),
        (X(397), R(23.5), steel_dark),
        (X(397), R(15.0), m_bore),
        (X(416), R(13.5), m_bore),
        (X(416), 0.0, None),
    ], 8, phase=0.5, dens=0.85)

    # 3. HEAVY RIVETED IRON BARREL CLAMP BAND (wraps BOTH barrels AND under-barrel tube near muzzle!)
    # Upper collar wrapping tightly around both side-by-side barrels
    b.chamfer_prism(X(486), X(448), R(58), Z(132), Z(62), R(14), R(14),
                    collar_2r, steel_dark, steel_dark, dens=0.92)
    # Lower strap of clamp band wrapping the under-barrel tube
    b.abox((X(486), -R(28), Z(194)), (X(448), R(28), Z(130)),
           [steel_dark, steel_dark, collar_mat, collar_mat, collar_mat, None], dens=0.9)

    # 4. CHUNKY RIBBED LEATHER/WOOD PUMP FOREGRIP (around under-barrel tube ahead of receiver)
    # Geometric bevel caps + 5 chunky ridges so both 3D silhouette and height/normal maps pop!
    pump_prof = [(X(608), R(23.5), steel_dark), (X(604), R(29.0), steel_dark), (X(598), R(27.5), pump_rise)]
    n_geo_ribs = 5
    for k in range(n_geo_ribs):
        px_hi = 598.0 - k * (96.0 / n_geo_ribs)
        px_mid = px_hi - 0.5 * (96.0 / n_geo_ribs)
        px_lo = px_hi - (96.0 / n_geo_ribs)
        pump_prof.append((X(px_mid), R(32.5), pump_fall))
        pump_prof.append((X(px_lo), R(27.5), pump_rise if k + 1 < n_geo_ribs else steel_dark))
    pump_prof.extend([
        (X(496), R(29.0), steel_dark),
        (X(490), R(23.5), None),
    ])
    b.lathe(ta, ax, pump_prof, 8, phase=0.5, dens=0.82, h_mult=1.35)

    # 5. HEAVY BOXED RECEIVER (front riveted collar + crimson middle band + rear riveted collar + rear block)
    # 5a. Front riveted steel collar (slightly proud of crimson housing, chamfered upper corners!)
    b.chamfer_prism(X(644), X(616), R(57), Z(182), Z(60), R(13), R(10),
                    collar_2r, steel_dark, steel_dark, dens=0.95)
    # 5b. Weathered crimson-red painted center housing (wraps sides, top, bottom!)
    b.chamfer_prism(X(696), X(644), R(54), Z(178), Z(63), R(12), R(9),
                    crimson_mat, None, None, dens=1.05)
    # 5c. Rear riveted steel collar
    b.chamfer_prism(X(722), X(696), R(56), Z(176), Z(61), R(13), R(10),
                    collar_2r, steel_dark, steel_dark, dens=0.95)
    # 5d. Tapered rear receiver housing (slopes down into the wooden wrist!)
    rw0, rw1 = R(50), R(38)
    b.box([
        (X(758), -rw1, Z(168)), (X(758), rw1, Z(168)), (X(758), rw1, Z(92)), (X(758), -rw1, Z(92)),
        (X(720), -rw0, Z(168)), (X(720), rw0, Z(168)), (X(720), rw0, Z(68)), (X(720), -rw0, Z(68)),
    ], [steel_dark, None, steel_riv, steel_riv, steel_plain, steel_riv], dens=0.95)

    # 6. TRIGGER GUARD & TRIGGER (underneath the crimson receiver)
    tgw = R(13)
    b.bar((X(638), 0.0, Z(176)), (X(652), 0.0, Z(204)), (0.0, 1.0, 0.0), tgw, R(4.5), steel_dark, dens=0.7)
    b.bar((X(650), 0.0, Z(204)), (X(696), 0.0, Z(204)), (0.0, 1.0, 0.0), tgw, R(4.5), steel_dark, dens=0.7)
    b.bar((X(694), 0.0, Z(204)), (X(710), 0.0, Z(174)), (0.0, 1.0, 0.0), tgw, R(4.5), steel_dark, dens=0.7)
    # Curved trigger blade inside guard
    b.bar((X(676), 0.0, Z(176)), (X(682), 0.0, Z(194)), (0.0, 1.0, 0.0), R(4.0), R(4.0), steel_dark, dens=0.6)

    # 7. TOP BREAK-ACTION / COCKING LEVER LATCH (iconic silhouette landmark in side, top, front & FP views!)
    # 7a. Front riveted hinge block / sight bracket centered on top of receiver
    b.abox((X(664), -R(22), Z(66)), (X(624), R(22), Z(42)),
           [steel_plain, steel_plain, collar_mat, collar_mat, None, collar_mat], dens=0.95)
    # 7b. Transverse pivot bolt sticking out slightly on both sides of hinge block
    b.lathe((X(644), 0.0, Z(52)), (0.0, 1.0, 0.0), [
        (-R(27), 0.0, steel_dark),
        (-R(27), R(8.5), steel_plain),
        (R(27), R(8.5), steel_dark),
        (R(27), 0.0, None),
    ], 6, up=(1.0, 0.0, 0.0), dens=0.7)
    # 7c. Angled cocking lever arm sloping up-and-back from hinge to thumb tab
    b.bar((X(648), 0.0, Z(46)), (X(714), 0.0, Z(26)), (0.0, 1.0, 0.0), R(10.5), R(6.5),
          [steel_plain, steel_plain, steel_riv, steel_riv, steel_dark, steel_riv], dens=0.9)
    # 7d. Flared thumb tab at back end of lever
    b.bar((X(710), 0.0, Z(27)), (X(732), 0.0, Z(22)), (0.0, 1.0, 0.0), R(13.5), R(5.5),
          [steel_plain, steel_plain, steel_plain, steel_plain, steel_dark, collar_mat], dens=0.85)
    # 7e. Low central receiver top spine rib behind hinge block
    b.abox((X(722), -R(14), Z(66)), (X(662), R(14), Z(55)),
           [steel_dark, None, steel_dark, steel_dark, None, steel_plain], dens=0.8)

    # 8. WOODEN SHOTGUN STOCK, ANGLED RIVETED WRIST COLLAR, & CHUNKY RIVETED STEEL BUTTPLATE
    # 8a. Angled dark wooden wrist connecting rear receiver to narrow waist
    b.bar((X(816), 0.0, Z(146)), (X(754), 0.0, Z(130)), (0.0, 1.0, 0.0), R(33), R(33),
          [None, None, wood_mat, wood_mat, wood_mat, wood_mat], dens=1.0)

    # 8b. Riveted angled iron wrist collar wrapping the waist where wrist meets buttstock!
    wc0, wc1 = R(34), R(35)
    b.box([
        (X(824), -wc1, Z(179)), (X(824), wc1, Z(179)), (X(834), wc1, Z(107)), (X(834), -wc1, Z(107)),
        (X(796), -wc0, Z(177)), (X(796), wc0, Z(177)), (X(806), wc0, Z(113)), (X(806), -wc0, Z(113)),
    ], [steel_dark, steel_dark, collar_mat, collar_mat, collar_mat, collar_mat], dens=0.95)

    # 8c. Tapered weathered wooden buttstock (flares in height and width toward buttplate!)
    s0, s1 = R(33), R(44)
    b.box([
        (X(956), -s1, Z(217)), (X(956), s1, Z(217)), (X(956), s1, Z(91)),  (X(956), -s1, Z(91)),
        (X(822), -s0, Z(174)), (X(822), s0, Z(174)), (X(830), s0, Z(106)), (X(830), -s0, Z(106)),
    ], [None, None, wood_mat, wood_mat, wood_mat, wood_mat], dens=1.05)

    # 8d. Chunky riveted steel buttplate capping the rear of the stock
    bp0, bp1 = R(47), R(47)
    b.box([
        (X(988), -bp1, Z(220)), (X(988), bp1, Z(220)), (X(988), bp1, Z(89)), (X(988), -bp1, Z(89)),
        (X(954), -bp0, Z(219)), (X(954), bp0, Z(219)), (X(954), bp0, Z(90)), (X(954), -bp0, Z(90)),
    ], [steel_riv, steel_dark, collar_mat, collar_mat, collar_mat, collar_mat], dens=0.95)

    b.finalize_uvs()
    anchors = {
        "muzzle": (X(397), 0.0, z_bar),
        "foregrip": (X(550), 0.0, z_tube),
        "wrist": (X(775), 0.0, Z(142)),
        "trigger": (X(678), 0.0, Z(188)),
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
    src_dir = os.path.join(REPO, "Misc", "quakevr", "models_src", "addefender")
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

    mdl_path = os.path.join(out_dir, "vr_addefender.mdl")
    progs_norm_path = os.path.join(out_dir, "vr_addefender.mdl_0_norm.png")
    color_path = os.path.join(src_dir, "addefender_color.png")
    height_path = os.path.join(src_dir, "addefender_height.png")
    normal_path = os.path.join(src_dir, "addefender_normal.png")

    all_outputs = [mdl_path, progs_norm_path, color_path, height_path, normal_path]
    guard = genguard.Guard("make_addefender.py", all_outputs)

    b, anchors = build_defender_shotgun()
    ntris = len(b.mesh.tris)
    nverts = len(b.mesh.verts)
    assert 400 <= ntris <= 900, f"Triangle count {ntris} outside 400..900!"

    skin_idx, color_rgb, height_u8, normal_rgb, normal_rgba = b.render_maps()
    write_mdl(mdl_path, b.mesh, [skin_idx], "gun", origin=CORNER, flags=0)
    save_rgba_png(progs_norm_path, SKIN_SIZE, normal_rgba)
    save_rgb_png(color_path, SKIN_SIZE, color_rgb)
    save_l_png(height_path, SKIN_SIZE, height_u8)
    save_rgb_png(normal_path, SKIN_SIZE, normal_rgb)

    lo = [min(v[0][k] for v in b.mesh.verts) for k in range(3)]
    hi = [max(v[0][k] for v in b.mesh.verts) for k in range(3)]
    assert lo[0] >= CORNER[0] and lo[1] >= CORNER[1] and lo[2] >= CORNER[2], f"Vertex past CORNER: {lo} vs {CORNER}"
    used_px = sum(rw * rh for _, _, rw, rh, _ in b.rects)
    print(f"vr_addefender.mdl: {ntris} triangles, {nverts} vertices, skin {SKIN_SIZE}x{SKIN_SIZE} "
          f"(shelf_y={b.shelf_y}/{SKIN_SIZE}, fill={100.0 * used_px / (SKIN_SIZE * SKIN_SIZE):.1f}%)")
    print(f"  box: {' '.join(f'{v:.2f}' for v in lo)} .. {' '.join(f'{v:.2f}' for v in hi)}")
    for k, v in anchors.items():
        print(f"  {k}: {v[0]:.4f} {v[1]:.4f} {v[2]:.4f}")

    guard.finish()


if __name__ == "__main__":
    main()
