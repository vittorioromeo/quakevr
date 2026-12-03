#!/usr/bin/env python3
# make_adcenturion.py -- Arcane Dimensions' Centurion's Plasma Gun (WID_ADCENTURION, progs/v_gruntgun.mdl#adv5,
# also used by legacy #adv4 Eliminator via variantOf) as a game-ready low-poly model of its own, built from
# centurion_mockup.jpg:
#   progs/vr_adcenturion.mdl                (embedded 256x256 Quake-palette skin with fullbright blue-white plasma)
#   progs/vr_adcenturion.mdl_0_norm.png     (256x256 RGBA: OpenGL tangent-space normal map RGB + height in Alpha)
#   Misc/quakevr/models_src/adcenturion/
#     adcenturion_color.png                 (256x256 RGB, Quake-palette hand-painted pixel-art skin)
#     adcenturion_emissive.png              (256x256 RGB, emissive/glow mask for plasma core bays & prong tips)
#     adcenturion_height.png                (256x256 L, greyscale height map: white raised, black grooves)
#     adcenturion_normal.png                (256x256 RGB, OpenGL tangent-space normal map, green up)
#
# Laid in the AD rifle variants' model space (+x barrel forward, +z up, +y left; pistol grip near origin) and packed
# from the same corner (x -29.9, y -6.170675, z -4.6) as v_gruntgun.mdl / vr_adrifle_base.mdl so slot 29's weapon
# settings, muzzle anchor (33.15, 0.02, 8.08), off-hand foregrip and armed humanoid grips align cleanly.
#
# Usage: python Misc/quakevr/make_adcenturion.py [--out progs_dir] [--src src_dir]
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
    kind '': lit iron/rust/bronze ramps (greys 1..15, warm browns 16..31, olive/bronze 48..63, rust/gold 80..111).
    kind 'r': weathered dark crimson accent band + rusty steel (adds 64..79 red ramp).
    kind 'b': lit cobalt/electric blues (208..223) + cool blue-greys (32..47).
    kind 'g': fullbright electric blue-white (244, 245, 246, 254).
    """

    def __init__(self):
        self.pal = load_palette()
        self.memo = {}
        lit = list(range(1, 32)) + list(range(48, 64)) + list(range(80, 112))
        red = lit + list(range(64, 80))
        blue = list(range(208, 224)) + list(range(32, 48))
        glow_blue = [244, 245, 246, 254]
        self.sets = {"": lit, "r": red, "b": blue, "g": glow_blue}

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
# Flat-lit hand-painted pixel-art palette matching centurion_mockup.jpg:
#   - Heavy pitted rusty iron / dark gunmetal armor plates with worn edges and rivets
#   - Weathered dark crimson collar band + pale chalky stencil/rune side markings
#   - Warm burnished copper/bronze diagonal emitter claws with glowing pale-blue/white energized tips
#   - 3-bay glowing electric blue-white plasma core behind heavy riveted dark iron cage straps
#   - Slotted dorsal heat-sink spine & ribbed dark corrugated power conduit hoses

STEEL = (0.34, 0.31, 0.28)
RUST = (0.43, 0.24, 0.12)
RUST_DEEP = (0.28, 0.13, 0.06)
DARK_IRON = (0.16, 0.14, 0.13)
CRIMSON = (0.48, 0.11, 0.07)
CRIMSON_DARK = (0.24, 0.05, 0.03)
COPPER = (0.66, 0.35, 0.14)
COPPER_DARK = (0.26, 0.13, 0.05)
COPPER_HI = (0.80, 0.48, 0.22)
CHALK = (0.82, 0.78, 0.70)
NO_GLOW = (0.0, 0.0, 0.0)


def rusty_base(x, y, base=RUST, steel=STEEL, seed=1, rust_amt=0.60):
    n = vnoise(x / 5.2, y / 5.2, seed) * 0.6 + vnoise(x / 2.1, y / 2.1, seed + 7) * 0.4
    c = mix(steel, base, clamp01((n - (1.0 - rust_amt) * 0.6) * 2.0))
    r = vnoise(x / 3.6, y / 3.6, seed + 17)
    if r > 0.58:
        c = mix(c, RUST_DEEP, clamp01((r - 0.58) * 3.0))
    h = 0.50 + (n - 0.5) * 0.14
    k = 0.88 + 0.24 * hash2(x, y, seed + 3)
    pit = hash2(x, y, seed + 11)
    if pit > 0.92:
        k *= 0.54
        h -= 0.18
    elif hash2(x, y, seed + 13) > 0.96:
        c = mix(c, (0.68, 0.42, 0.20), 0.52)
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
        c = shade(mix(c, (0.58, 0.52, 0.44), 0.50), 1.18 if best_du + best_dv < 0 else 0.84)
        h = clamp01(0.96 - best_d2 * 0.12)
    elif best_d2 < 4.6 and best_du + best_dv > 0:
        c = shade(c, 0.46)
        h = clamp01(h - 0.18)
    return c, h


def m_steel(seed=1, rust_amt=0.60, do_rivets=False, rivet_rows=(0.20, 0.80), spacing=9.0):
    def f(x, y, at):
        c, h = rusty_base(x, y, seed=seed, rust_amt=rust_amt)
        c, h = edge_bevel(c, h, at)
        if do_rivets:
            c, h = add_rivets(c, h, at, spacing_u=spacing, rows=rivet_rows)
        return c, h, NO_GLOW, ""
    return f


def m_collar_band(seed=14, rust_amt=0.52, rows=(0.5,), spacing=7.0):
    """Heavy riveted iron collar / cage strap band."""
    def f(x, y, at):
        c, h = rusty_base(x, y, base=(0.40, 0.24, 0.13), steel=(0.38, 0.35, 0.32), seed=seed, rust_amt=rust_amt)
        c, h = edge_bevel(c, h, at, px=1.0)
        c, h = add_rivets(c, h, at, spacing_u=spacing, rows=rows)
        return c, h, NO_GLOW, ""
    return f


def m_dark_metal(seed=4):
    def f(x, y, at):
        c, h = rusty_base(x, y, base=(0.24, 0.15, 0.10), steel=DARK_IRON, seed=seed, rust_amt=0.38)
        c, h = edge_bevel(c, h, at, px=1.0)
        return c, h, NO_GLOW, ""
    return f


def m_bore(x, y, at):
    """Deep dark soot-black octagonal cannon bore."""
    t = at.get("t", 0.5)
    k = 0.03 + 0.05 * (1.0 - t) + 0.02 * hash2(x, y, 91)
    return (k, k * 0.9, k * 0.85), 0.05, NO_GLOW, ""


def m_crimson_band(seed=27):
    """Weathered dark crimson painted iron band on the front collar with chipped steel edges & rivets."""
    def f(x, y, at):
        n = vnoise(x / 4.0, y / 4.0, seed) * 0.65 + vnoise(x / 1.8, y / 1.8, seed + 5) * 0.35
        wear = vnoise(x / 2.8, y / 5.5, seed + 13)
        c = mix(CRIMSON_DARK, CRIMSON, clamp01(0.28 + 0.72 * n))
        h = 0.54 + (n - 0.5) * 0.12
        if wear > 0.70:
            chip = clamp01((wear - 0.70) / 0.30)
            iron_c, iron_h = rusty_base(x, y, seed=seed + 31, rust_amt=0.55)
            c = mix(c, iron_c, chip * 0.85)
            h = clamp01(h - 0.12 * chip)
        if "t" in at:
            e = min(at["t"], 1.0 - at["t"]) * at["rh"]
        else:
            e = min(at["u"], at["rw"] - at["u"], at["v"], at["rh"] - at["v"])
        if e < 1.1:
            c = shade(mix(c, DARK_IRON, 0.72), 0.52)
            h = clamp01(h - 0.34)
        elif e < 2.2 and hash2(x, y, seed + 19) > 0.45:
            c = mix(c, STEEL, 0.50)
            h = clamp01(h + 0.14)
        else:
            c = shade(c, 0.90 + 0.20 * hash2(x, y, seed + 9))
        c, h = add_rivets(c, h, at, spacing_u=7.5, rows=(0.5,))
        return c, clamp01(h), NO_GLOW, "r"
    return f


def m_rune_side(seed=29):
    """Riveted rusty steel front receiver side plate with pale stencil/rune markings (mockup landmark!)."""
    # Small 9x15 pixel-art rune stencil glyph (two stacked runic sigils like centurion_mockup.jpg)
    glyph = [
        "011000110",
        "001101100",
        "000111000",
        "001010100",
        "010010010",
        "000111000",
        "000010000",
        "000000000",
        "001111100",
        "010010010",
        "000111000",
        "001010100",
        "010010010",
        "011010110",
        "000010000",
    ]
    gh, gw = len(glyph), len(glyph[0])

    def f(x, y, at):
        c, h = rusty_base(x, y, seed=seed, rust_amt=0.58)
        u_frac = at["u"] / max(1.0, at["rw"])
        v_frac = at["v"] / max(1.0, at["rh"])
        # Place stencil centered horizontally, spanning middle vertically
        if 0.24 <= u_frac <= 0.76 and 0.22 <= v_frac <= 0.78:
            gx = int((u_frac - 0.24) / (0.76 - 0.24) * gw)
            gy = int((v_frac - 0.22) / (0.78 - 0.22) * gh)
            if 0 <= gx < gw and 0 <= gy < gh and glyph[gy][gx] == "1":
                wear = 0.72 + 0.28 * hash2(x, y, seed + 41)
                c = mix(c, CHALK, wear * 0.82)
                h = clamp01(h + 0.06)
        c, h = edge_bevel(c, h, at, px=1.2)
        c, h = add_rivets(c, h, at, spacing_u=7.0, rows=(0.12, 0.88))
        return c, h, NO_GLOW, ""
    return f


def m_dorsal_radiator(slots=6, seed=35):
    """Slotted dorsal heat-sink / radiator housing: 6 dark recessed vent slots across the top with raised riveted ribs."""
    def f(x, y, at):
        c, h = rusty_base(x, y, base=(0.38, 0.22, 0.11), steel=(0.32, 0.30, 0.28), seed=seed, rust_amt=0.54)
        u_frac = at["u"] / max(1.0, at["rw"])  # across gun width (y- -> y+)
        v_frac = at["v"] / max(1.0, at["rh"])  # along gun length (x- -> x+)
        # 6 transverse vent slots spaced along length (v_frac), spanning across width (u_frac)
        if 0.15 <= u_frac <= 0.85 and 0.08 <= v_frac <= 0.92:
            pos = (v_frac - 0.08) / (0.92 - 0.08) * slots
            sf = pos - math.floor(pos)
            if 0.22 <= sf <= 0.72:
                # Deep dark recessed vent slot
                c = (0.04, 0.04, 0.04)
                h = 0.04
                if u_frac < 0.22 or u_frac > 0.78:
                    c = (0.10, 0.09, 0.08)
                    h = 0.18
                return c, h, NO_GLOW, ""
            elif 0.10 <= sf < 0.22 or 0.72 < sf <= 0.84:
                # Raised armored rib bevel edge
                c = shade(c, 1.24)
                h = 0.88
            else:
                h = 0.76
        c, h = edge_bevel(c, h, at, px=1.1)
        c, h = add_rivets(c, h, at, spacing_u=7.5, rows=(0.07, 0.93))
        return c, h, NO_GLOW, ""
    return f


def m_dorsal_radiator_side(slots=6, seed=36):
    """Side wall of the dorsal radiator housing: 6 dark vertical cooling slot cutouts visible in side view!"""
    def f(x, y, at):
        c, h = rusty_base(x, y, base=(0.38, 0.22, 0.11), steel=(0.32, 0.30, 0.28), seed=seed, rust_amt=0.54)
        u_frac = at["u"] / max(1.0, at["rw"])  # along gun length
        v_frac = at["v"] / max(1.0, at["rh"])  # vertical height
        if 0.08 <= u_frac <= 0.92 and 0.08 <= v_frac <= 0.80:
            pos = (u_frac - 0.08) / (0.92 - 0.08) * slots
            sf = pos - math.floor(pos)
            if 0.24 <= sf <= 0.72:
                c = (0.04, 0.04, 0.04)
                h = 0.04
                return c, h, NO_GLOW, ""
            elif 0.12 <= sf < 0.24 or 0.72 < sf <= 0.84:
                c = shade(c, 1.22)
                h = 0.86
        c, h = edge_bevel(c, h, at, px=1.0)
        return c, h, NO_GLOW, ""
    return f


def m_copper_claw(hot_tip=False, seed=41):
    """Chunky curved bronze/copper-rust emitter claw; optional crisp glowing pale-blue/white energized tip edge."""
    def f(x, y, at):
        c, h = rusty_base(x, y, base=COPPER, steel=(0.54, 0.30, 0.14), seed=seed, rust_amt=0.68)
        n = vnoise(x / 3.0, y / 3.0, seed + 9)
        if n > 0.65:
            c = mix(c, COPPER_HI, (n - 0.65) * 1.8)
        if hot_tip:
            v_frac = at["v"] / max(1.0, at["rh"])
            # Crisp energized pale-blue/white glow only at the very front tip (top ~24%)
            if v_frac > 0.76:
                glow_t = clamp01((v_frac - 0.76) / 0.24)
                em = mix((0.46, 0.76, 1.0), (0.96, 0.99, 1.0), glow_t)
                return em, clamp01(0.78 + 0.18 * glow_t), em, "g"
        c, h = edge_bevel(c, h, at, px=1.0)
        c, h = add_rivets(c, h, at, spacing_u=6.0, rows=(0.5,))
        return c, h, NO_GLOW, ""
    return f


def m_copper_claw_side(hot_tip=False, seed=43):
    """Side face of curved claw tip: warm bronze/copper with a crisp glowing pale-blue/white leading tip bevel."""
    def f(x, y, at):
        c, h = rusty_base(x, y, base=COPPER, steel=(0.54, 0.30, 0.14), seed=seed, rust_amt=0.66)
        n = vnoise(x / 3.0, y / 3.0, seed + 9)
        if n > 0.65:
            c = mix(c, COPPER_HI, (n - 0.65) * 1.8)
        if hot_tip:
            # Side face of bar: u runs along the claw length (0=front tip, 1=back joint)
            u_frac = at["u"] / max(1.0, at["rw"])
            if u_frac < 0.26:
                glow_t = clamp01((0.26 - u_frac) / 0.26)
                em = mix((0.46, 0.76, 1.0), (0.96, 0.99, 1.0), glow_t)
                return em, clamp01(0.78 + 0.18 * glow_t), em, "g"
        c, h = edge_bevel(c, h, at, px=1.0)
        return c, h, NO_GLOW, ""
    return f


def m_claw_tip_face(x, y, at):
    """Bright glowing pale-blue/white energized inner tip face of each diagonal emitter claw."""
    u_frac = at["u"] / max(1.0, at["rw"])
    v_frac = at["v"] / max(1.0, at["rh"])
    center = 1.0 - math.hypot((u_frac - 0.5) * 1.6, (v_frac - 0.5) * 1.4)
    if center > 0.35:
        em = (0.96, 0.99, 1.0)
        return em, 0.88, em, "g"
    if center > 0.05:
        em = (0.58, 0.85, 1.0)
        return em, 0.74, em, "g"
    em = (0.36, 0.62, 1.0)
    return em, 0.62, em, "g"


def m_plasma_core(x, y, at):
    """3-bay segmented glowing blue-white plasma core cylinder with electric arcs & subtle containment ribs."""
    t = at["t"]      # 0..1 along core length (3 bays!)
    th = at["theta"]  # 0..1 around cylinder
    # Dark end collars at very ends
    if t < 0.03 or t > 0.97:
        return (0.14, 0.14, 0.16), 0.72, NO_GLOW, ""
    # Local coordinate within each of the 3 plasma bays (bay dividers at t = 1/3 and t = 2/3)
    bay_pos = t * 3.0
    bf = bay_pos - math.floor(bay_pos)  # 0..1 within one bay
    # Dark shadow bands right under the 2 iron cage straps
    if bf < 0.11 or bf > 0.89:
        return (0.07, 0.11, 0.34), 0.30, (0.05, 0.10, 0.32), "b"
    # Vertical bright white-blue core band in center of each bay + horizontal containment ribs around theta
    bay_center = math.sin(clamp01((bf - 0.11) / 0.78) * math.pi)
    u = th * 14.0
    i0 = math.floor(u)
    fu = u - i0
    jitter = (hash2(i0, int(bay_pos), 71) * (1.0 - fu) + hash2(i0 + 1, int(bay_pos), 71) * fu - 0.5) * 0.14
    arc_d = abs(bf - (0.50 + jitter))
    # Subtle horizontal electric ribs around the cylinder (visible in side view!)
    rib_phase = (th * 16.0) % 1.0
    dark_rib = rib_phase < 0.14
    n = vnoise(x / 2.6, y / 2.6, 73)
    glass_h = 0.52
    if dark_rib and bay_center < 0.85:
        c = mix((0.10, 0.22, 0.65), (0.28, 0.50, 0.95), bay_center)
        return c, glass_h, c, "b"
    if arc_d < 0.085 or (bay_center > 0.86 and not dark_rib):
        em = (0.97, 0.99, 1.0)
        return em, glass_h, em, "g"
    if arc_d < 0.18 or bay_center > 0.64:
        em = (0.60, 0.84, 1.0)
        return em, glass_h, em, "g"
    if bay_center > 0.36 and n > 0.45:
        em = (0.38, 0.66, 1.0)
        return em, glass_h, em, "g"
    # Deep electric cobalt blue plasma glow toward bay edges
    c = mix((0.08, 0.16, 0.62), (0.28, 0.48, 0.96), clamp01(0.24 + 0.50 * n + 0.32 * bay_center))
    em = mix((0.08, 0.18, 0.60), (0.28, 0.50, 0.96), clamp01(0.22 + 0.58 * bay_center))
    return c, glass_h, em, "b"


def m_corrugated_hose(ribs=11, seed=61):
    """Dark ribbed/corrugated flexible power conduit hose."""
    def f(x, y, at):
        t = at["t"]
        phase = t * ribs
        pf = phase - math.floor(phase)
        ridge = math.sin(pf * math.pi)
        n = vnoise(x / 3.0, y / 3.0, seed)
        c = mix((0.10, 0.08, 0.07), (0.38, 0.24, 0.14), 0.15 + 0.85 * ridge)
        if ridge < 0.24:
            c = shade(c, 0.40)
        elif ridge > 0.78:
            c = mix(c, (0.50, 0.38, 0.26), (ridge - 0.78) * 1.8)
        c = shade(c, 0.88 + 0.22 * hash2(x, y, seed + 3) + (n - 0.5) * 0.14)
        h = clamp01(0.08 + 0.86 * (ridge ** 0.78) + (n - 0.5) * 0.06)
        return c, h, NO_GLOW, ""
    return f


def m_grip(x, y, at):
    """Dark iron pistol grip with diagonal knurling."""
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


# ---------------------------------------------------------------------------------------------------------------------
# Mesh + non-overlapping 256x256 UV atlas builder.


class Build:
    def __init__(self, density=3.75):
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
        """8-sided chamfered rectangular prism along +x."""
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

    def sweep(self, pts, radius, sides, mat, side=(0.0, 1.0, 0.0), dens=0.8):
        along = [0.0]
        for i in range(1, len(pts)):
            along.append(along[-1] + math.sqrt(dot(sub(pts[i], pts[i - 1]), sub(pts[i], pts[i - 1]))))
        circ = 2.0 * math.pi * radius

        def painter(x, y, rx, ry, rw, rh):
            return mat(x, y, {"theta": (x - rx + 0.5) / rw, "t": (y - ry + 0.5) / rh,
                              "seg": along[-1], "r": radius, "rw": rw, "rh": rh})
        grp = self.alloc_group(max(6, circ * self.density * dens), max(8, along[-1] * self.density * dens), painter)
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
                    pr, pg, pb = q.pal[pi]
                    color_rgb[idx] = (int(round(pr * 255)), int(round(pg * 255)), int(round(pb * 255)))
                    emissive_rgb[idx] = (int(round(clamp01(em[0]) * 255)),
                                         int(round(clamp01(em[1]) * 255)),
                                         int(round(clamp01(em[2]) * 255)))
                    height_f[idx] = clamp01(h)

        # OpenGL tangent-space normal map (+X right = Red, +Y up = Green, +Z out = Blue)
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
        return bytes(skin_idx), color_rgb, emissive_rgb, height_u8, normal_rgb, normal_rgba


# ---------------------------------------------------------------------------------------------------------------------
# Centurion Plasma Gun geometry from centurion_mockup.jpg (side, top, front, FP & Centurion-held views).
# Side view pixel coords (in 1024x935 sheet):
#   claw tips x=30, muzzle bore face x=92, front riveted collar x=124..152, tapered barrel x=152..200,
#   crimson band x=200..218, rune side housing x=218..272, 3-bay plasma core x=272..428,
#   dorsal radiator spine x=214..366, angled rear-top hood x=366..428, under-barrel loop x=214..326,
#   rear ribbed core collar x=428..495, rear riveted flange x=495..538, rear power block x=538..592.
#   barrel/core axis y=610.
# Scale K = 0.082, GX = 465.0, GY = 708.5 places:
#   muzzle bore face at x=+30.59, muzzle_av (+33.15, 0.02, +8.08) right inside the claw embrace,
#   claw tips at x=+35.67, barrel axis at z=+8.08, pistol grip centered near origin, well inside CORNER!

K = 0.082
GX, GY = 465.0, 708.5


def X(px):
    return (GX - px) * K


def Z(py):
    return (GY - py) * K


def R(px):
    return px * K


def build_centurion_gun(density=4.65):
    b = Build(density=density)
    za = Z(610)  # barrel / octagonal bore / plasma core centerline (+8.08)
    ax = (1.0, 0.0, 0.0)
    a = (0.0, 0.0, za)

    steel_riv = m_steel(seed=11, rust_amt=0.60, do_rivets=True)
    steel_plain = m_steel(seed=13, rust_amt=0.56, do_rivets=False)
    steel_dark = m_dark_metal(seed=17)
    collar_1r = m_collar_band(seed=14, rust_amt=0.52, rows=(0.5,), spacing=7.0)
    collar_2r = m_collar_band(seed=18, rust_amt=0.54, rows=(0.24, 0.76), spacing=7.5)
    crimson_mat = m_crimson_band(seed=27)
    rune_mat = m_rune_side(seed=29)
    radiator_mat = m_dorsal_radiator(slots=6, seed=35)
    radiator_side = m_dorsal_radiator_side(slots=6, seed=36)
    claw_base = m_copper_claw(hot_tip=False, seed=41)
    claw_tip = m_copper_claw(hot_tip=True, seed=43)
    claw_tip_side = m_copper_claw_side(hot_tip=True, seed=45)
    hose_mat = m_corrugated_hose(ribs=11, seed=61)
    hose_top_mat = m_corrugated_hose(ribs=8, seed=63)

    # 1. FRONT RIVETED BARREL DRUM, COLLAR & DEEP DARK OCTAGONAL CANNON BORE (x: px=198..92)
    b.lathe(a, ax, [
        (X(202), R(54.0), steel_riv),    # tapered rear drum meeting crimson collar
        (X(152), R(46.0), collar_2r),    # step up to front riveted collar
        (X(150), R(50.0), collar_2r),    # heavy front riveted collar band
        (X(124), R(50.0), steel_dark),   # collar front bevel step
        (X(122), R(43.0), steel_riv),    # muzzle barrel ring
        (X(96),  R(42.0), steel_dark),   # muzzle front rim face
        (X(94),  R(31.0), m_bore),       # deep dark octagonal cannon bore wall
        (X(148), R(26.0), m_bore),       # deep bore back cap
        (X(148), 0.0, None),
    ], 8, phase=0.5, dens=0.88)

    # 2. 4 CURVED DIAGONAL COPPER/BRONZE CLAW PRONGS AT 45/135/225/315 DEG (glowing blue-white inner tips!)
    for k in range(4):
        ang = math.radians(45.0 + 90.0 * k)
        cy, cz = math.cos(ang), math.sin(ang)
        tang = (0.0, -cz, cy)
        # Base claw arm flaring outward from front muzzle ring
        p0 = (X(126), cy * R(40.0), za + cz * R(40.0))
        p1 = (X(68),  cy * R(49.0), za + cz * R(49.0))
        b.bar(p0, p1, tang, R(12.5), R(10.0),
              [None, claw_base, claw_base, claw_base, claw_base, claw_base], dens=0.78)
        # Curved inward tapered claw tip with crisp glowing pale-blue/white energized leading tip
        p2 = (X(71),  cy * R(48.0), za + cz * R(48.0))
        p3 = (X(30),  cy * R(30.0), za + cz * R(30.0))
        d = norm(sub(p3, p2))
        sv = norm(sub(tang, mul(d, dot(tang, d))))
        uv = cross(d, sv)
        c_tip = []
        for p, hw_c, hh_c in ((p2, R(11.5), R(9.5)), (p3, R(6.0), R(4.8))):
            for sy, sn in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
                c_tip.append(add(add(p, mul(sv, sy * hw_c)), mul(uv, sn * hh_c)))
        b.box(c_tip, [None, m_claw_tip_face, claw_tip_side, claw_tip_side, claw_tip, claw_base], dens=0.82)

    # 3. WEATHERED CRIMSON ACCENT BAND & FRONT RECEIVER RUNE HOUSING (px=200..274)
    # 3a. Crimson painted octagonal collar band (wraps sides, top & bottom!)
    b.chamfer_prism(X(218), X(198), R(56.0), Z(672), Z(548), R(16.0), R(16.0),
                    crimson_mat, None, steel_dark, dens=0.95)
    # 3b. Front receiver housing with pale stencil/rune marks on both sides
    b.abox((X(274), -R(54.0), Z(670)), (X(218), R(54.0), Z(554)),
           [steel_dark, None, rune_mat, rune_mat, steel_plain, steel_riv], dens=1.05)

    # 4. 3-BAY SEGMENTED GLOWING BLUE-WHITE PLASMA CORE & 2 RIVETED IRON CAGE STRAPS (px=272..428)
    # Central glowing plasma cylinder (visible on BOTH sides and peeking through top-rear!)
    b.lathe(a, ax, [
        (X(428), R(41.0), m_plasma_core),
        (X(272), R(41.0), None),
    ], 8, phase=0.5, dens=1.20)
    # 2 heavy riveted dark iron cage straps dividing the core into 3 bright bays
    for cx in (326.0, 380.0):
        b.lathe(a, ax, [
            (X(cx + 8.0), R(41.0), steel_dark),
            (X(cx + 7.0), R(46.0), collar_1r),
            (X(cx - 7.0), R(46.0), steel_dark),
            (X(cx - 8.0), R(41.0), None),
        ], 8, phase=0.5, dens=0.72)
    # Lower riveted chassis spine beneath the plasma core
    b.abox((X(428), -R(46.0), Z(674)), (X(272), R(46.0), Z(646)),
           [steel_dark, None, collar_1r, collar_1r, steel_riv, steel_dark], dens=0.88)
    # Twin upper side framing rails alongside the dorsal radiator (stopping at px=366 so rear core peeks out!)
    for sy in (-1.0, 1.0):
        y0, y1 = (R(34.0), R(50.0)) if sy > 0 else (-R(50.0), -R(34.0))
        b.abox((X(368), y0, Z(574)), (X(272), y1, Z(554)),
               [steel_dark, None, collar_1r, collar_1r, steel_dark, steel_plain], dens=0.78)

    # 5. SLOTTED DORSAL RADIATOR / HEAT-SINK SPINE & ANGLED REAR-TOP HOOD (px=214..428)
    # Prominent raised top housing with 6 dark horizontal vent slots (landmark in side, top & FP views!)
    b.abox((X(366), -R(36.0), Z(568)), (X(214), R(36.0), Z(540)),
           [steel_dark, steel_dark, radiator_side, radiator_side, None, radiator_mat], dens=1.12)
    # Angled armored rear-top hood sloping down behind radiator (narrower than core so plasma glows past its edges!)
    b.box([
        (X(426), -R(24.0), Z(574)), (X(426), R(24.0), Z(574)), (X(426), R(20.0), Z(552)), (X(426), -R(20.0), Z(552)),
        (X(364), -R(36.0), Z(568)), (X(364), R(36.0), Z(568)), (X(364), R(36.0), Z(540)), (X(364), -R(36.0), Z(540)),
    ], [steel_dark, None, steel_riv, steel_riv, None, steel_riv], dens=0.90)

    # 6. UNDER-BARREL LOOP HANDLE / FOREGRIP GUARD (px=214..326)
    hw_loop = R(19.0)
    b.bar((X(216), 0.0, Z(668)), (X(240), 0.0, Z(710)), (0.0, 1.0, 0.0), hw_loop, R(9.5),
          [steel_dark, steel_dark, steel_riv, steel_riv, steel_dark, steel_dark], dens=0.72)
    b.bar((X(238), 0.0, Z(710)), (X(306), 0.0, Z(710)), (0.0, 1.0, 0.0), hw_loop, R(9.5),
          [None, None, steel_riv, steel_riv, steel_dark, steel_dark], dens=0.75)
    b.bar((X(304), 0.0, Z(710)), (X(324), 0.0, Z(670)), (0.0, 1.0, 0.0), hw_loop, R(9.5),
          [steel_dark, steel_dark, steel_riv, steel_riv, steel_dark, steel_dark], dens=0.72)

    # 7. REAR RIBBED CORE COLLAR & HEAVY STEPPED OCTAGONAL REAR POWER HOUSING (px=428..592)
    # Ribbed bronze/iron rear core collar with stepped rings
    b.lathe(a, ax, [
        (X(496), R(42.0), steel_dark),
        (X(494), R(46.0), collar_1r),
        (X(476), R(46.0), steel_dark),
        (X(474), R(41.0), steel_dark),
        (X(460), R(41.0), steel_dark),
        (X(458), R(47.0), claw_base),
        (X(438), R(47.0), steel_dark),
        (X(428), R(42.0), None),
    ], 8, phase=0.5, dens=0.80)
    # Heavy riveted rear octagonal collar flange
    b.chamfer_prism(X(538), X(494), R(52.0), Z(668), Z(552), R(16.0), R(16.0),
                    collar_2r, steel_dark, steel_dark, dens=0.90)
    # Stepped rear octagonal power block
    b.chamfer_prism(X(592), X(538), R(39.0), Z(654), Z(566), R(13.0), R(13.0),
                    steel_riv, steel_riv, None, dens=0.88)

    # 8. CURVED CORRUGATED CONDUIT HOSES (top-rear & bottom-rear loops!)
    # Top-rear central corrugated power conduit looping from rear-top hood to rear flange
    top_hose = [
        (X(422), 0.0, Z(556)),
        (X(446), 0.0, Z(548)),
        (X(472), 0.0, Z(554)),
        (X(496), 0.0, Z(570)),
    ]
    b.sweep(top_hose, R(11.0), 6, hose_top_mat, dens=0.72)
    # Twin lower-side corrugated power conduits dipping down from under-core chassis to rear flange
    for sy in (-1.0, 1.0):
        bot_hose = [
            (X(392), sy * R(22.0), Z(664)),
            (X(422), sy * R(26.0), Z(686)),
            (X(458), sy * R(28.0), Z(682)),
            (X(496), sy * R(26.0), Z(652)),
        ]
        b.sweep(bot_hose, R(10.5), 5, hose_mat, dens=0.68)

    # 9. PISTOL GRIP & TRIGGER (underneath rear housing, centered near origin)
    gw = R(17.5)
    b.box([
        (X(490), -gw, Z(746)), (X(490), gw, Z(746)), (X(474), gw, Z(666)), (X(474), -gw, Z(666)),
        (X(454), -gw, Z(746)), (X(454), gw, Z(746)), (X(440), gw, Z(666)), (X(440), -gw, Z(666)),
    ], [steel_dark, steel_dark, m_grip, m_grip, steel_dark, None], dens=0.88)
    # Trigger blade ahead of grip
    b.bar((X(440), 0.0, Z(672)), (X(432), 0.0, Z(692)), (0.0, 1.0, 0.0), R(4.2), R(4.2), steel_dark, dens=0.55)

    b.finalize_uvs()
    anchors = {
        "muzzle_bore": (X(94), 0.0, za),
        "prong_tips": (X(30), 0.0, za),
        "foregrip": (X(272), 0.0, Z(710)),
        "grip": (X(465), 0.0, Z(708.5)),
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
    src_dir = os.path.join(REPO, "Misc", "quakevr", "models_src", "adcenturion")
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

    mdl_path = os.path.join(out_dir, "vr_adcenturion.mdl")
    progs_norm_path = os.path.join(out_dir, "vr_adcenturion.mdl_0_norm.png")
    color_path = os.path.join(src_dir, "adcenturion_color.png")
    emissive_path = os.path.join(src_dir, "adcenturion_emissive.png")
    height_path = os.path.join(src_dir, "adcenturion_height.png")
    normal_path = os.path.join(src_dir, "adcenturion_normal.png")

    all_outputs = [mdl_path, progs_norm_path, color_path, emissive_path, height_path, normal_path]
    guard = genguard.Guard("make_adcenturion.py", all_outputs)

    b, anchors = build_centurion_gun()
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
    print(f"vr_adcenturion.mdl: {ntris} triangles, {nverts} vertices, skin {SKIN_SIZE}x{SKIN_SIZE} "
          f"(shelf_y={b.shelf_y}/{SKIN_SIZE}, fill={100.0 * used_px / (SKIN_SIZE * SKIN_SIZE):.1f}%)")
    print(f"  box: {' '.join(f'{v:.2f}' for v in lo)} .. {' '.join(f'{v:.2f}' for v in hi)}")
    for k, v in anchors.items():
        print(f"  {k}: {v[0]:.4f} {v[1]:.4f} {v[2]:.4f}")

    guard.finish()


if __name__ == "__main__":
    main()
