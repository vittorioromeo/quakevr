# make_vrropesdemo_map.py -- writes quakevr/maps/vrropesdemo.map, a Volcanic Foundry / Smelter Chasm
# showcase map for Quake VR's climbable chains, swinging, dagger rope-cutting, mid-climb Tarzan cut,
# and twin metal monkey-bar poles, and with --compile builds it (qbsp, vis, light) and copies the
# .bsp/.lit/.lux beside it.
#
#   python Misc/trenchbroom/make_id_wad.py                       (once: id's textures from your own paks)
#   python Misc/quakevr/make_vrropesdemo_map.py [--compile] [--tools DIR] [--work DIR]
#
# Five linear showcase beats progressing north (+Y), centered on X = 0:
#   1. Lower Foundry Chamber (z = 0) -> vertical iron vr_chain climb through an open gantry shaft
#      up to the upper foundry catwalk (z = 224).
#   2. Lava Gap Momentum Swing: 208-unit lava pit (z = 64) crossed via a hanging vr_chain anchored
#      to an overhead steel I-beam girder (y = 408, z = 504, length 272).
#   3. Dagger Pedestal + Backlit Rope-Cordoned Archway: weapon_dagger resting on a spotlighted iron
#      anvil pedestal, facing a heavy iron foundry archway cordoned off by 4 taut two-point vr_ropes
#      (anchored wall-to-wall with info_notnull targets) silhouetted against the glowing chasm beyond.
#   4. Hero Smelter Chasm: cantilevered upper overlook (z = 224) over a massive lava abyss (z = -384)
#      facing a lower landing platform (z = -128, a lethal 352-unit drop). A high horizontal two-point
#      vr_rope (y = 944..1408, z = 312, 2.5% slack) lets the player monkey-traverse out, cut behind
#      themselves with the dagger, and Tarzan-swing gracefully onto the lower platform unharmed.
#   5. Final Lava Trench: twin parallel horizontal metal vr_poles (x = +-23, 46 apart, 86 above floor)
#      mounted in iron portal brackets, monkey-barring across a final lava trench to a brazier-lit
#      foundry shrine.

import argparse
import itertools
import math
import os
import shutil
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
DEFAULT_TOOLS = "C:/OHWorkspace/ericw-tools-2.0.0-alpha11-win64"
NAME = "vrropesdemo"
OUT = os.path.join(ROOT, "quakevr", "maps", NAME + ".map")
WADS = ["quakevr/wads/id_textures.wad"]
EPS = 1e-6


# ---- textures from id_textures.wad (never committed; embedded into compiled .bsp)

def wad_sizes():
    sizes = {}
    for rel in WADS:
        path = os.path.join(ROOT, rel)
        if not os.path.exists(path):
            sys.exit(f"{rel} is missing: python Misc/trenchbroom/make_id_wad.py makes it from your id1 paks")
        with open(path, "rb") as f:
            d = f.read()
        n, ofs = struct.unpack("<ii", d[4:12])
        for i in range(n):
            pos, _, _, _, _, _, name = struct.unpack("<iiibbh16s", d[ofs + 32 * i: ofs + 32 * i + 32])
            w, h = struct.unpack("<II", d[pos + 16:pos + 24])
            sizes.setdefault(name.split(b"\0")[0].decode("latin1").lower(), (w, h))
    return sizes


TEXSIZE = wad_sizes()

# Volcanic Foundry palette (100% official Quake 1 textures)
WALL_BRICK = "wbrick1_4"    # 64x64: dark volcanic foundry brick/stone walls
WALL_STONE = "stone1_5"     # 64x64: heavy lower smelter chasm stonework
WALL_COP = "cop1_1"         # 64x64: heavy dark copper-iron wall panels
METAL_PLATE = "metal1_1"    # 64x64: classic riveted Quake bronze-iron plates
METAL_ALT = "metal1_2"      # 64x64: riveted iron plate variation
METAL_DARK = "metal2_1"     # 64x64: dark studded iron (pillars, braziers, brackets)
GIRDER = "mmetal1_1"        # 64x64: heavy dark iron girders & steel I-beams
TRIM = "metal1_3"           # 64x64: riveted iron trim & railings
PLAT_SIDE = "plat_side1"    # 64x16: crisp industrial catwalk edge trim
FLOOR_PLATE = "plat_top1"   # 64x64: industrial steel catwalk floor
FLOOR_DARK = "sfloor4_2"    # 64x64: foundry floor plates
CEIL = "ceiling5"           # 64x64: dark vaulted industrial ceiling
LAVA = "*lava1"             # 64x64: glowing molten smelter lava


# ---- vector & brush helpers (Valve 220 format)

def sub(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def unit(a):
    n = math.sqrt(dot(a, a))
    return (a[0] / n, a[1] / n, a[2] / n)


class Tex:
    def __init__(self, name, mode="world", scale=1.0, anchor=(0, 0, 0), reps=(0, 1), rot=False):
        self.name, self.mode, self.scale, self.anchor, self.reps, self.rot = name, mode, scale, anchor, reps, rot


def axes(n, rot):
    if abs(n[2]) > 0.75:
        u, v = (1.0, 0.0, 0.0), (0.0, -1.0, 0.0)
    else:
        u = unit((-n[1], n[0], 0.0))
        v = cross(u, n)
    if rot:
        u, v = v, (-u[0], -u[1], -u[2])
    return u, v


def fmt(x):
    r = round(x)
    return str(int(r)) if abs(x - r) < 1e-4 else f"{x:.4f}".rstrip("0").rstrip(".")


def fitted(extent, size, reps, scale):
    reps = reps or max(1, round(extent / (size * scale)))
    return extent / (size * reps)


def face_line(pts, n, tex, on_plane):
    u, v = axes(n, tex.rot)
    tw, th = TEXSIZE[tex.name.lower()]
    us = [dot(p, u) for p in on_plane]
    vs = [dot(p, v) for p in on_plane]
    su = sv = tex.scale
    ou, ov = -dot(tex.anchor, u) / su, -dot(tex.anchor, v) / sv
    if tex.mode in ("fit", "fitu"):
        su = fitted(max(us) - min(us), tw, tex.reps[0], tex.scale)
        ou = -min(us) / su
    if tex.mode in ("fit", "fitv"):
        sv = fitted(max(vs) - min(vs), th, tex.reps[1], tex.scale)
        ov = -min(vs) / sv
        if tex.mode == "fitv":
            su = sv
            ou = -dot(tex.anchor, u) / su
    ou, ov = ou % tw, ov % th
    p = " ".join("( " + " ".join(fmt(c) for c in q) + " )" for q in pts)
    return (f"{p} {tex.name} [ {fmt(u[0])} {fmt(u[1])} {fmt(u[2])} {fmt(ou)} ] "
            f"[ {fmt(v[0])} {fmt(v[1])} {fmt(v[2])} {fmt(ov)} ] 0 {fmt(su)} {fmt(sv)}")


def brush(verts, side, top=None, bottom=None):
    top, bottom = top or side, bottom or side
    centre = tuple(sum(v[k] for v in verts) / len(verts) for k in range(3))
    planes = []
    for a, b, c in itertools.combinations(verts, 3):
        nn = cross(sub(b, a), sub(c, a))
        if dot(nn, nn) < EPS:
            continue
        n = unit(nn)
        d = dot(n, a)
        if dot(n, centre) > d:
            n, d = (-n[0], -n[1], -n[2]), -d
        if any(dot(n, q) - d > 1e-4 for q in verts):
            continue
        if any(dot(n, m) > 1 - 1e-6 and abs(d - e) < 1e-4 for m, e in planes):
            continue
        planes.append((n, d))
    lines = ["{"]
    for n, d in planes:
        on = [q for q in verts if abs(dot(n, q) - d) < 1e-4]
        p1 = on[0]
        p2 = max(on, key=lambda q: dot(sub(q, p1), sub(q, p1)))
        p3 = max(on, key=lambda q: dot(cross(sub(p2, p1), sub(q, p1)), cross(sub(p2, p1), sub(q, p1))))
        if dot(cross(sub(p3, p1), sub(p2, p1)), n) < 0:
            p2, p3 = p3, p2
        tex = top if n[2] > 0.75 else bottom if n[2] < -0.75 else side
        lines.append(face_line((p1, p2, p3), n, tex, on))
    lines.append("}")
    return "\n".join(lines)


def prism(poly, z0, z1, side, top=None, bottom=None):
    return brush([(x, y, z0) for x, y in poly] + [(x, y, z1) for x, y in poly], side, top, bottom)


def box(x0, y0, z0, x1, y1, z1, side, top=None, bottom=None):
    assert x1 > x0 and y1 > y0 and z1 > z0, f"degenerate box {(x0, y0, z0, x1, y1, z1)}"
    return prism([(x0, y0), (x1, y0), (x1, y1), (x0, y1)], z0, z1, side, top, bottom)


def entity(keys, brushes=()):
    return "{\n" + "".join(f'"{k}" "{v}"\n' for k, v in keys.items()) + "".join(b + "\n" for b in brushes) + "}"


# Common Tex instances
T_BRICK = Tex(WALL_BRICK)
T_STONE = Tex(WALL_STONE)
T_COP = Tex(WALL_COP)
T_METAL = Tex(METAL_PLATE)
T_METAL_ALT = Tex(METAL_ALT)
T_DARK = Tex(METAL_DARK)
T_GIRDER = Tex(GIRDER)
T_TRIM = Tex(TRIM)
T_PSIDE = Tex(PLAT_SIDE, "fitv")
T_FLOOR = Tex(FLOOR_PLATE)
T_FLOOR_DARK = Tex(FLOOR_DARK)
T_CEIL = Tex(CEIL)
T_LAVA = Tex(LAVA)

B = []  # worldspawn brushes
E = []  # entities


# ---- architectural building blocks

def i_beam_x(x0, x1, y, z0, height=32, flange_w=24, web_w=10, flange_h=6):
    """Horizontal steel I-beam spanning X from x0 to x1, centered on y, bottom at z0."""
    B.append(box(x0, y - flange_w / 2, z0, x1, y + flange_w / 2, z0 + flange_h, T_GIRDER))
    B.append(box(x0, y - web_w / 2, z0 + flange_h, x1, y + web_w / 2, z0 + height - flange_h, T_DARK))
    B.append(box(x0, y - flange_w / 2, z0 + height - flange_h, x1, y + flange_w / 2, z0 + height, T_GIRDER))


def anchor_bracket(x, y, z_top, drop=12):
    """Riveted iron mounting bracket hanging down from an overhead girder to z_top - drop."""
    B.append(box(x - 14, y - 14, z_top - 4, x + 14, y + 14, z_top, T_TRIM))
    B.append(box(x - 8, y - 8, z_top - drop, x + 8, y + 8, z_top - 4, T_DARK))


def pillar(x, y, z0, z1, half=16):
    """Stepped foundry iron pillar with base plinth and top capital."""
    B.append(box(x - half - 4, y - half - 4, z0, x + half + 4, y + half + 4, z0 + 16, T_DARK, T_TRIM))
    B.append(box(x - half, y - half, z0 + 16, x + half, y + half, z1 - 16, T_METAL))
    B.append(box(x - half - 4, y - half - 4, z1 - 16, x + half + 4, y + half + 4, z1, T_DARK, T_TRIM))


def wall_rib(x_wall, side_sign, y, z0, z1, depth=16, half_y=12):
    """Vertical iron buttress rib projecting inward from a wall at x_wall (side_sign: +1 right, -1 left)."""
    x0 = x_wall if side_sign > 0 else x_wall - depth
    x1 = x_wall + depth if side_sign > 0 else x_wall
    B.append(box(x0, y - half_y, z0, x1, y + half_y, z1, T_GIRDER, T_TRIM, T_TRIM))


def brazier(x, y, z_floor, light_val=300):
    """Stepped iron/stone firebowl with a flickering Quake large flame and warm glow."""
    B.append(box(x - 16, y - 16, z_floor, x + 16, y + 16, z_floor + 8, T_DARK, T_TRIM))
    B.append(box(x - 12, y - 12, z_floor + 8, x + 12, y + 12, z_floor + 24, T_BRICK))
    B.append(box(x - 16, y - 16, z_floor + 24, x + 16, y + 16, z_floor + 32, T_TRIM, T_DARK))
    E.append(entity({"classname": "light_flame_large_yellow", "origin": f"{x} {y} {z_floor + 44}",
                     "light": str(light_val)}))
    E.append(entity({"classname": "light", "origin": f"{x} {y} {z_floor + 60}",
                     "light": str(int(light_val * 0.9)), "wait": "1.1", "_color": "1 0.52 0.16"}))


def wall_torch(x, y, z, x_wall, side_sign, light_val=240):
    """Iron sconce bracket + Quake small wall torch."""
    x0 = min(x, x_wall)
    x1 = max(x, x_wall)
    if x1 - x0 >= 2:
        B.append(box(x0, y - 4, z - 12, x1, y + 4, z - 4, T_DARK))
    E.append(entity({"classname": "light_torch_small_walltorch", "origin": f"{x} {y} {z}",
                     "light": str(light_val)}))
    E.append(entity({"classname": "light", "origin": f"{x + side_sign * 14} {y} {z + 6}",
                     "light": str(int(light_val * 0.85)), "wait": "1.2", "_color": "1 0.58 0.2"}))


def railing_y(x, y0, y1, z_floor, height=34):
    """Industrial iron catwalk railing running along Y."""
    B.append(box(x - 4, y0, z_floor, x + 4, y1, z_floor + 6, T_DARK, T_TRIM))  # kick curb
    B.append(box(x - 3, y0, z_floor + height - 4, x + 3, y1, z_floor + height, T_TRIM))  # top rail
    B.append(box(x - 2, y0, z_floor + height // 2 - 2, x + 2, y1, z_floor + height // 2 + 2, T_DARK))  # mid rail
    span = y1 - y0
    steps = max(2, int(round(span / 64)))
    for i in range(steps + 1):
        py = y0 + round(span * i / steps)
        B.append(box(x - 4, py - 3, z_floor, x + 4, py + 3, z_floor + height, T_GIRDER))


def railing_x(x0, x1, y, z_floor, height=34):
    """Industrial iron catwalk railing running along X."""
    B.append(box(x0, y - 4, z_floor, x1, y + 4, z_floor + 6, T_DARK, T_TRIM))
    B.append(box(x0, y - 3, z_floor + height - 4, x1, y + 3, z_floor + height, T_TRIM))
    B.append(box(x0, y - 2, z_floor + height // 2 - 2, x1, y + 2, z_floor + height // 2 + 2, T_DARK))
    for px in (x0 + 3, x1 - 3):
        B.append(box(px - 3, y - 4, z_floor, px + 3, y + 4, z_floor + height, T_GIRDER))


def add_light(x, y, z, val, color, wait=1.0):
    E.append(entity({"classname": "light", "origin": f"{x} {y} {z}", "light": str(val),
                     "wait": fmt(wait), "_color": color}))


# Colors
C_LAVA = "1 0.32 0.08"
C_WARM = "1 0.62 0.24"
C_SPOT = "1 0.85 0.55"
C_COOL = "0.42 0.62 0.88"


# ==============================================================================
# BEAT 1: LOWER FOUNDRY CHAMBER -> VERTICAL CHAIN CLIMB (Y = -192 .. 320)
# ==============================================================================
# Outer shell for Beat 1 (X in -224..224, Y in -192..320, Z in -16..544)
T = 32
B.append(box(-224 - T, -192 - T, -16 - T, 224 + T, 320 + T, -16, T_STONE))  # sub-floor
B.append(box(-224 - T, -192 - T, 544, 224 + T, 320 + T, 544 + T, T_CEIL))   # high ceiling
B.append(box(-224 - T, -192 - T, -16, -224, 320, 544, T_BRICK))              # west wall
B.append(box(224, -192 - T, -16, 224 + T, 320, 544, T_BRICK))                # east wall
B.append(box(-224, -192 - T, -16, 224, -192, 544, T_BRICK))                  # south end wall

# Main lower floor (z = 0) with recessed glowing lava gutters along X = +-176..224
B.append(box(-176, -192, -16, 176, 320, 0, T_METAL, T_FLOOR_DARK))
for sx in (-1, 1):
    gx0, gx1 = (-224, -176) if sx < 0 else (176, 224)
    B.append(box(gx0, -192, -16, gx1, 320, -4, T_LAVA))
    # Iron curb separating floor from lava gutter
    cx = -176 if sx < 0 else 168
    B.append(box(cx, -192, 0, cx + 8, 160, 8, T_TRIM))

# Lower ceiling overhang above spawn (Y = -192..0, z = 208..224) for industrial compression
B.append(box(-224, -192, 208, 224, 0, 224, T_PSIDE, T_FLOOR, T_CEIL))
i_beam_x(-224, 224, 0, 184, height=24, flange_w=20)
# Side mezzanine ledges flanking the vertical shaft (X = +-160..224, Y = 0..160, z = 208..224)
for sx in (-1, 1):
    mx0, mx1 = (-224, -160) if sx < 0 else (160, 224)
    B.append(box(mx0, 0, 208, mx1, 160, 224, T_PSIDE, T_FLOOR, T_CEIL))

# Upper foundry catwalk / Beat 1 landing & Beat 2 launch deck (Y = 160..320, z = 208..224)
B.append(box(-224, 160, 208, 224, 320, 224, T_PSIDE, T_FLOOR, T_CEIL))
# Heavy iron support columns holding up the upper deck
for px in (-144, 144):
    pillar(px, 176, 0, 208, half=16)
    pillar(px, 0, 0, 208, half=16)
# Back lower wall behind the columns under the upper deck (Y = 256..320, z = 0..208) with recessed furnace alcove
B.append(box(-224, 272, 0, -96, 320, 208, T_STONE))
B.append(box(96, 272, 0, 224, 320, 208, T_STONE))
B.append(box(-96, 296, 0, 96, 320, 208, T_STONE))
B.append(box(-88, 272, 0, 88, 296, 12, T_LAVA))          # glowing smelter lava trough below the deck
B.append(box(-96, 264, 0, 96, 272, 16, T_DARK, T_TRIM))  # iron curb in front of smelter trough

# Wall ribs & overhead roof trusses in Beat 1
for ry in (-128, -32, 64, 160, 256):
    wall_rib(-224, 1, ry, 0, 544)
    wall_rib(224, -1, ry, 0, 544)
for gy in (-64, 256):
    i_beam_x(-224, 224, gy, 504, height=36)

# Beat 1 Hero Chain Girder + Bracket (Y = 136, z = 448..480)
i_beam_x(-224, 224, 136, 448, height=32, flange_w=28)
anchor_bracket(0, 136, 448, drop=10)
# Beat 1 Vertical Iron Chain: hangs from z = 438 down to z = 34 (length 404), 24 units in front of catwalk edge Y = 160
E.append(entity({
    "classname": "vr_chain",
    "origin": "0 136 438",
    "rope_length": "404",
    "rope_thickness": "2.5",
    "rope_mass": "24",
}))

# Upper catwalk railings framing the climb shaft & Beat 2 launch edge
railing_x(-224, -72, 164, 224)
railing_x(72, 224, 164, 224)
railing_y(-160, 164, 316, 224)
railing_y(160, 164, 316, 224)
railing_x(-160, -88, 316, 224)
railing_x(88, 160, 316, 224)

# Beat 1 Player Spawn + Lighting (warm torches & lava below, beacon brazier up on catwalk, cool rim up high)
E.append(entity({"classname": "info_player_start", "origin": "0 -112 26", "angle": "90"}))
wall_torch(-210, -80, 92, -224, 1, 220)
wall_torch(210, -80, 92, 224, -1, 220)
wall_torch(-210, 80, 92, -224, 1, 220)
wall_torch(210, 80, 92, 224, -1, 220)
brazier(-104, 216, 224, 280)
brazier(104, 216, 224, 280)
add_light(0, 136, 360, 240, C_COOL, wait=0.7)  # cool rim light silhouetting the vertical chain
add_light(0, 248, 72, 260, C_LAVA, wait=0.75)  # fiery smelter backlight behind the lower chain!
add_light(0, -48, 152, 160, C_WARM, wait=0.9)  # spawn room fill


# ==============================================================================
# BEAT 2: LAVA GAP MOMENTUM SWING (Y = 320 .. 528)
# ==============================================================================
# Outer shell for Beat 2 (X in -256..256, Y in 320..528, Z in 48..544)
B.append(box(-256 - T, 320 - T, 48 - T, 256 + T, 528 + T, 48, T_STONE))   # pit subfloor
B.append(box(-256 - T, 320 - T, 544, 256 + T, 528 + T, 544 + T, T_CEIL))  # ceiling
B.append(box(-256 - T, 320 - T, 48, -256, 528 + T, 544, T_BRICK))         # west wall
B.append(box(256, 320 - T, 48, 256 + T, 528 + T, 544, T_BRICK))           # east wall

# Transition bulkheads sealing Beat 1 (X +-224) to Beat 2 (X +-256) at Y = 320
B.append(box(-256, 288, -16, -224, 320, 544, T_METAL))
B.append(box(224, 288, -16, 256, 320, 544, T_METAL))
# Vertical cliff face beneath Beat 1's launch edge (Y = 288..320, z = -16..208: seals lower chamber & lava gutters!)
B.append(box(-256, 288, -16, 256, 320, 208, T_STONE))

# Glowing lava pit across Beat 2 (z = 48..64)
B.append(box(-256, 320, 48, 256, 528, 64, T_LAVA))

# Side iron ribs & lava sluice accents on Beat 2 walls
for ry in (368, 424, 480):
    wall_rib(-256, 1, ry, 64, 544)
    wall_rib(256, -1, ry, 64, 544)

# Beat 2 Overhead Steel Girder + Bracket (Y = 408, z = 504..536)
i_beam_x(-256, 256, 408, 504, height=32, flange_w=28)
anchor_bracket(0, 408, 504, drop=10)
# Beat 2 Swinging Chain: 88 units past launch edge (Y=320), 120 before far landing (Y=528), bottom at z = 222
E.append(entity({
    "classname": "vr_chain",
    "origin": "0 408 494",
    "rope_length": "272",
    "rope_thickness": "2.5",
    "rope_mass": "20",
}))

# Beat 2 Lighting: fiery lava uplight + cool overhead girder rim light
add_light(0, 424, 144, 320, C_LAVA, wait=0.7)
add_light(-128, 424, 144, 220, C_LAVA, wait=0.8)
add_light(128, 424, 144, 220, C_LAVA, wait=0.8)
add_light(0, 408, 430, 300, C_COOL, wait=0.55)
wall_torch(-242, 396, 280, -256, 1, 220)
wall_torch(242, 396, 280, 256, -1, 220)


# ==============================================================================
# BEAT 3: DAGGER PEDESTAL + BACKLIT ROPE-CORDONED ARCHWAY (Y = 528 .. 832)
# ==============================================================================
# Outer shell for Beat 3 (X in -224..224, Y in 528..832, Z in 208..544)
B.append(box(-224 - T, 528, 208 - T, 224 + T, 832, 208, T_STONE))      # subfloor
B.append(box(-224 - T, 528, 544, 224 + T, 832, 544 + T, T_CEIL))       # ceiling
B.append(box(-224 - T, 528, 208, -224, 832, 544, T_BRICK))             # west wall
B.append(box(224, 528, 208, 224 + T, 832, 544, T_BRICK))               # east wall

# Transition bulkheads sealing Beat 2 (X +-256, z 48) to Beat 3 (X +-224, z 224) at Y = 528
B.append(box(-256, 528, 48, -224, 560, 544, T_METAL))
B.append(box(224, 528, 48, 256, 560, 544, T_METAL))
B.append(box(-256, 528, 48, 256, 560, 208, T_STONE))  # far cliff of Beat 2 lava pit

# Beat 3 Foundry Floor (Y = 528..832, z = 208..224)
B.append(box(-224, 528, 208, 224, 832, 224, T_PSIDE, T_FLOOR, T_CEIL))

# Flanking railings & braziers on Beat 3 landing edge
railing_x(-224, -96, 532, 224)
railing_x(96, 224, 532, 224)
brazier(-128, 576, 224, 260)
brazier(128, 576, 224, 260)

# Wall ribs & ceiling beams in Beat 3
for ry in (592, 688, 768):
    wall_rib(-224, 1, ry, 224, 544)
    wall_rib(224, -1, ry, 224, 544)
i_beam_x(-224, 224, 640, 504, height=36)
i_beam_x(-224, 224, 752, 504, height=36)

# Hero Dagger Anvil Pedestal (centered at X = 0, Y = 648, top at z = 260: waist height)
PX, PY = 0, 648
B.append(box(PX - 24, PY - 24, 224, PX + 24, PY + 24, 232, T_DARK, T_TRIM))
B.append(box(PX - 14, PY - 14, 232, PX + 14, PY + 14, 256, T_METAL))
B.append(box(PX - 20, PY - 20, 256, PX + 20, PY + 20, 260, T_TRIM, T_DARK))
# Grabbable Quake VR Dagger resting on the pedestal (angled diagonally for crisp silhouette)
E.append(entity({
    "classname": "weapon_dagger",
    "origin": f"{PX} {PY} 268",
    "angle": "45",
}))
# Dedicated spotlight above the dagger pedestal so the blade gleams
add_light(PX, PY, 352, 300, C_SPOT, wait=1.2)

# Heavy Iron Foundry Archway Wall at Y = 800..832 separating Beat 3 from the Beat 4 Smelter Chasm
# Opening: X in -64..64 (128 wide), Z in 224..368 (144 tall) with chamfered top corners
B.append(box(-384 - T, 800, -400 - T, -64, 832, 608 + T, T_BRICK))  # west pier + chasm seal
B.append(box(64, 800, -400 - T, 384 + T, 832, 608 + T, T_BRICK))    # east pier + chasm seal
B.append(box(-64, 800, 368, 64, 832, 608 + T, T_BRICK))             # header wall above arch
B.append(box(-64, 800, -400 - T, 64, 832, 208, T_STONE))            # solid rock cliff below arch

# Riveted iron archway casing (jambs, header, chamfered corner gussets)
for sx in (-1, 1):
    jx0, jx1 = (-80, -64) if sx < 0 else (64, 80)
    B.append(box(jx0, 792, 224, jx1, 840, 368, T_METAL_ALT, T_TRIM, T_TRIM))
B.append(box(-80, 792, 368, 80, 840, 384, T_GIRDER, T_TRIM, T_TRIM))
# 45-degree iron arch corner gussets inside the top corners
B.append(brush([(-64, 800, 344), (-64, 832, 344), (-64, 800, 368), (-64, 832, 368),
                (-40, 800, 368), (-40, 832, 368)], T_DARK))
B.append(brush([(64, 800, 344), (64, 832, 344), (64, 800, 368), (64, 832, 368),
                (40, 800, 368), (40, 832, 368)], T_DARK))

# 4 Taut Two-Point Ropes Cordoning Off the Archway (Y = 816, wall-to-wall with info_notnull targets)
# Silhouetted crisply against the fiery orange Beat 4 smelter chasm directly behind!
CORDON_ROPES = [
    ("cordon_hi",  (-64, 816, 322), (64, 816, 322)),   # upper horizontal
    ("cordon_lo",  (-64, 816, 266), (64, 816, 266)),   # lower horizontal
    ("cordon_x1",  (-64, 816, 340), (64, 816, 248)),   # diagonal top-left -> bottom-right
    ("cordon_x2",  (-64, 816, 248), (64, 816, 340)),   # diagonal bottom-left -> top-right
]
for idx, (tname, p0, p1) in enumerate(CORDON_ROPES):
    # Small iron anchor ring plates on the archway jambs
    for px, py, pz in (p0, p1):
        rx0 = px - 2 if px < 0 else px - 2
        B.append(box(px - 2, py - 4, pz - 4, px + 2, py + 4, pz + 4, T_TRIM))
    E.append(entity({
        "classname": "vr_rope",
        "origin": f"{p0[0]} {p0[1]} {p0[2]}",
        "target": tname,
        "rope_slack": "0.005",
        "rope_thickness": "2",
    }))
    E.append(entity({
        "classname": "info_notnull",
        "targetname": tname,
        "origin": f"{p1[0]} {p1[1]} {p1[2]}",
    }))

# Beat 3 Lighting: cool dim foreground + warm torches flanking the pedestal so the backlit archway POPS
wall_torch(-210, 648, 304, -224, 1, 200)
wall_torch(210, 648, 304, 224, -1, 200)
add_light(0, 680, 440, 170, C_COOL, wait=0.75)


# ==============================================================================
# BEAT 4: HERO SMELTER CHASM -- HIGH HORIZONTAL ROPE -> MID-CLIMB CUT TARZAN SWING
# (Y = 832 .. 1600, X = -384 .. 384, Z = -400 .. 608)
# ==============================================================================
# Grand cavernous outer shell
B.append(box(-384 - T, 832 - T, -400 - T, 384 + T, 1600 + T, -400, T_STONE))  # abyss floor
B.append(box(-384 - T, 832 - T, 608, 384 + T, 1600 + T, 608 + T, T_CEIL))     # vaulted roof
B.append(box(-384 - T, 832, -400, -384, 1600, 608, T_STONE))                  # west chasm wall
B.append(box(384, 832, -400, 384 + T, 1600, 608, T_STONE))                    # east chasm wall

# Massive molten lava sea far below (z = -400..-384)
B.append(box(-384, 832, -400, 384, 1600, -384, T_LAVA))

# Giant industrial iron buttresses along the cavernous chasm walls + glowing vertical lava chutes
for ry in (928, 1088, 1248, 1408, 1536):
    wall_rib(-384, 1, ry, -384, 608, depth=28, half_y=18)
    wall_rib(384, -1, ry, -384, 608, depth=28, half_y=18)
# Glowing lava pours recessed between the chasm buttresses (pure visual drama + warm rim!)
for sy in (1008, 1328):
    for sx in (-1, 1):
        lx0, lx1 = (-384, -372) if sx < 0 else (372, 384)
        B.append(box(lx0, sy - 20, -384, lx1, sy + 20, 128, T_LAVA))
        # Iron chute hood at top of lava pour
        hx0, hx1 = (-384, -356) if sx < 0 else (356, 384)
        B.append(box(hx0, sy - 28, 128, hx1, sy + 28, 152, T_DARK, T_TRIM))

# Overhead cathedral-scale steel roof trusses
for gy in (960, 1184, 1408, 1536):
    i_beam_x(-384, 384, gy, 560, height=44, flange_w=32, web_w=12, flange_h=8)

# Upper Overlook Cantilevered Deck (Y = 832..960, X = -128..128, floor top z = 224)
B.append(box(-128, 832, 208, 128, 960, 224, T_PSIDE, T_FLOOR, T_CEIL))
# Angled steel support struts under the overlook
for sx in (-96, 96):
    B.append(brush([
        (sx - 12, 832, 112), (sx + 12, 832, 112),
        (sx - 12, 832, 144), (sx + 12, 832, 144),
        (sx - 12, 944, 208), (sx + 12, 944, 208),
        (sx - 12, 912, 208), (sx + 12, 912, 208),
    ], T_GIRDER))
# Overlook side railings + torches
railing_y(-124, 836, 956, 224)
railing_y(124, 836, 956, 224)
brazier(-96, 928, 224, 280)
brazier(96, 928, 224, 280)

# Near Anchor Portal Frame at Upper Overlook (Y = 944, high beam at z = 340..364 for open chasm sightline)
# Posts sit wide at X = +-112 so the player walks cleanly between them!
for sx in (-112, 112):
    B.append(box(sx - 10, 934, 224, sx + 10, 954, 364, T_GIRDER))
i_beam_x(-122, 122, 944, 340, height=24, flange_w=20, web_w=8, flange_h=5)
# Slim iron drop-hanger down to the rope anchor at z = 312
B.append(box(-6, 938, 312, 6, 950, 340, T_DARK, T_TRIM, T_TRIM))

# Far Anchor High Cross-Girder over Lower Landing Platform (Y = 1408, z = 320..356, bracket at z = 312)
i_beam_x(-384, 384, 1408, 320, height=36, flange_w=28, web_w=10, flange_h=6)
anchor_bracket(0, 1408, 320, drop=8)
# Vertical iron suspension rods connecting the far anchor girder up to the roof truss at z = 560
for sx in (-192, 192):
    B.append(box(sx - 8, 1400, 356, sx + 8, 1416, 560, T_DARK))

# BEAT 4 HERO HORIZONTAL TWO-POINT ROPE (Y = 944..1408, Z = 312, 2.5% slack)
# Pendulum math:
#   Upper overlook floor z = 224 (rope 88 units overhead: effortless grab).
#   Lower platform floor z = -128 (352-unit lethal drop; front edge at Y = 1344, spans to Y = 1600).
#   Far anchor at (0, 1408, 312). Cut anywhere in Y = 1040..1150 -> radius R = 260..368:
#   lowest point of arc at Y = 1408 puts feet at z = -119..-25, sweeping gracefully over z = -128
#   with zero fall damage and clear of both the cliff lip (Y = 1344) and lava (z = -384)!
E.append(entity({
    "classname": "vr_rope",
    "origin": "0 944 312",
    "rope_end": "0 1408 312",
    "rope_slack": "0.025",
    "rope_thickness": "2",
}))

# Lower Foundry Landing Platform (Y = 1344..1600, X = -176..176, floor top z = -128)
B.append(box(-176, 1344, -144, 176, 1600, -128, T_PSIDE, T_FLOOR, T_CEIL))
# Massive industrial iron piers supporting the lower platform down into the lava sea
for px in (-144, 0, 144):
    for py in (1376, 1568):
        pillar(px, py, -384, -144, half=20)
# Side railings & welcoming beacon braziers on the lower landing platform
railing_y(-172, 1348, 1596, -128)
railing_y(172, 1348, 1596, -128)
railing_x(-172, -88, 1596, -128)
railing_x(88, 172, 1596, -128)
brazier(-136, 1384, -128, 340)
brazier(136, 1384, -128, 340)
brazier(-136, 1552, -128, 280)
brazier(136, 1552, -128, 280)

# Beat 4 Dramatic Smelter Chasm Lighting:
# Warm fiery orange-red uplighting from the lava chasm (also backlights Beat 3's archway!)
add_light(0, 900, 290, 340, C_LAVA, wait=0.75)       # warm backlight right behind Beat 3 archway!
add_light(0, 1140, -180, 480, C_LAVA, wait=0.55)     # huge chasm lava glow
add_light(-220, 1140, -120, 340, C_LAVA, wait=0.65)
add_light(220, 1140, -120, 340, C_LAVA, wait=0.65)
add_light(0, 1460, -40, 260, C_WARM, wait=0.8)       # highlight the lower landing platform clearly
# Cool slate-blue rim light high up near the trusses so the horizontal rope silhouettes crisply!
add_light(0, 1120, 450, 320, C_COOL, wait=0.55)
add_light(0, 1408, 450, 280, C_COOL, wait=0.6)


# ==============================================================================
# BEAT 5: FINAL LAVA TRENCH -- TWIN PARALLEL HORIZONTAL METAL POLES (MONKEY BARS)
# + FINALE FOUNDRY SHRINE (Y = 1600 .. 2112, X = -256 .. 256, Z = -304 .. 320)
# ==============================================================================
# Portal bulkhead sealing Beat 4 (X +-384, Z -400..608) to Beat 5 (X +-256, Z -304..320) at Y = 1600
B.append(box(-384 - T, 1600, -400 - T, -256, 1632, 608 + T, T_BRICK))  # west cheek
B.append(box(256, 1600, -400 - T, 384 + T, 1632, 608 + T, T_BRICK))    # east cheek
B.append(box(-256, 1600, 320, 256, 1632, 608 + T, T_BRICK))            # high header
B.append(box(-256, 1600, -400 - T, 256, 1632, -288, T_STONE))          # low step up to trench lava

# Outer shell for Beat 5 (X in -256..256, Y in 1600..2112, Z in -304..320)
B.append(box(-256 - T, 1600, -304 - T, 256 + T, 2112 + T, -304, T_STONE))  # subfloor
B.append(box(-256 - T, 1600, 320, 256 + T, 2112 + T, 320 + T, T_CEIL))     # ceiling
B.append(box(-256 - T, 1600, -304, -256, 2112 + T, 320, T_BRICK))          # west wall
B.append(box(256, 1600, -304, 256 + T, 2112 + T, 320, T_BRICK))            # east wall
B.append(box(-256, 2112, -304, 256, 2112 + T, 320, T_BRICK))               # north finale end wall

# Final Lava Trench (Y = 1600..1840, 240 wide, lava surface z = -288)
B.append(box(-256, 1600, -304, 256, 1840, -288, T_LAVA))

# Wall ribs & overhead trusses in Beat 5
for ry in (1664, 1776, 1904, 2032):
    wall_rib(-256, 1, ry, -288, 320)
    wall_rib(256, -1, ry, -288, 320)
for gy in (1720, 1920, 2048):
    i_beam_x(-256, 256, gy, 280, height=36)

# Twin Parallel Horizontal Metal Poles (Monkey Bars):
# X = -23 and X = +23 (46 units apart: shoulder-width!), Z = -42 (86 units above floor z = -128)
# Spanning Y = 1584..1856 (16 units over each edge for effortless grab & dismount)
POLE_Z = -42
POLE_Y0, POLE_Y1 = 1584, 1856
for px in (-23, 23):
    E.append(entity({
        "classname": "vr_pole",
        "origin": f"{px} {POLE_Y0} {POLE_Z}",
        "rope_end": f"{px} {POLE_Y1} {POLE_Z}",
        "rope_style": "1",
        "rope_thickness": "3",
    }))

# Sleek Iron End-Bracket Portal Frames holding both monkey bars cleanly on each side
# Wide side posts (X = +-68) + high crossbar (z = POLE_Z + 32) + slim hanger rods leave both poles unobstructed!
for by in (POLE_Y0 - 4, POLE_Y1 + 4):
    for sx in (-68, 68):
        B.append(box(sx - 6, by - 6, -128, sx + 6, by + 6, POLE_Z + 44, T_GIRDER))
    # High overhead crossbar well above eye level
    B.append(box(-74, by - 6, POLE_Z + 32, 74, by + 6, POLE_Z + 44, T_DARK, T_TRIM))
    # Slender vertical iron hanger rods & compact end sockets gripping each pole
    for px in (-23, 23):
        B.append(box(px - 2, by - 2, POLE_Z + 3, px + 2, by + 2, POLE_Z + 32, T_DARK))
        B.append(box(px - 4, by - 4, POLE_Z - 3, px + 4, by + 4, POLE_Z + 3, T_TRIM))

# Finale Foundry Shrine / Exit Gantry Platform (Y = 1840..2112, X = -192..192, floor top z = -128)
B.append(box(-192, 1840, -144, 192, 2112, -128, T_PSIDE, T_FLOOR, T_CEIL))
# Sub-platform stone cliff wall sealing the north side of the lava trench
B.append(box(-256, 1840, -304, 256, 2112, -144, T_STONE))
# Side lava gutters flanking the finale platform (X = +-192..256)
for sx in (-1, 1):
    gx0, gx1 = (-256, -192) if sx < 0 else (192, 256)
    B.append(box(gx0, 1840, -144, gx1, 2112, -132, T_LAVA))
railing_y(-188, 1844, 2108, -128)
railing_y(188, 1844, 2108, -128)

# Monumental Foundry Shrine Backdrop & Triumphal Iron Arch at the north end (Y = 2048..2112)
# Raised dais steps
B.append(box(-128, 1968, -128, 128, 2112, -120, T_DARK, T_FLOOR_DARK))
B.append(box(-96, 2000, -120, 96, 2112, -112, T_TRIM, T_FLOOR_DARK))
# Twin heavy iron shrine pillars + arch lintel
pillar(-88, 2048, -112, 112, half=18)
pillar(88, 2048, -112, 112, half=18)
B.append(box(-112, 2028, 112, 112, 2072, 144, T_GIRDER, T_TRIM, T_TRIM))
# Glowing recessed forge hearth in the north wall behind the shrine arch
B.append(box(-56, 2096, -112, 56, 2112, 96, T_LAVA))
# Twin large flame braziers flanking the finale shrine
brazier(-128, 1920, -128, 340)
brazier(128, 1920, -128, 340)

# Beat 5 Lighting: warm lava uplight under monkey bars + cool overhead rim + dramatic shrine glow
add_light(0, 1720, -180, 340, C_LAVA, wait=0.65)
add_light(0, 1720, 160, 220, C_COOL, wait=0.7)
add_light(0, 2020, 48, 280, C_WARM, wait=0.8)
add_light(0, 2020, 220, 200, C_COOL, wait=0.7)
wall_torch(-242, 1720, -24, -256, 1, 220)
wall_torch(242, 1720, -24, 256, -1, 220)

# Global surface light emission from all *lava1 brushes (smooth realistic foundry bounce!)
E.append(entity({
    "classname": "light",
    "_surface": LAVA,
    "light": "135",
    "wait": "1.1",
    "_color": C_LAVA,
    "_surface_offset": "6",
    "origin": "0 1120 -320",
}))


def write(path):
    with open(path, "w", newline="\n") as f:
        f.write(
            '// Game: Quake VR\n'
            '// Format: Valve\n'
            '// Written by Misc/quakevr/make_vrropesdemo_map.py: edit that, not this.\n'
            '// entity 0\n'
            '{\n'
            '"classname" "worldspawn"\n'
            '"mapversion" "220"\n'
            f'"wad" "{";".join(WADS)}"\n'
            '"_tb_mod" "hipnotic;rogue;quakevr"\n'
            '"message" "Volcanic Foundry - Ropes Showcase"\n'
            '"worldtype" "0"\n'
            '"sounds" "7"\n'
            '"light" "18"\n'
            '"fog" "0.0012 0.14 0.08 0.05"\n'
            '"_vr_debris" "0"\n'
            '"_vr_crates" "0"\n'
            '"_qvr_prelit" "1"\n'
        )
        f.write("\n".join(B) + "\n}\n")
        for i, e in enumerate(E):
            f.write(f"// entity {i + 1}\n{e}\n")


def compile_map(tools, work):
    os.makedirs(work, exist_ok=True)
    src = os.path.join(work, NAME + ".map")
    bsp = os.path.join(work, NAME + ".bsp")
    shutil.copyfile(OUT, src)
    for cmd in (
        [os.path.join(tools, "qbsp.exe"), "-nolog", "-nopercent", "-wadpath", ROOT, src, bsp],
        [os.path.join(tools, "vis.exe"), "-nolog", "-nopercent", bsp],
        [os.path.join(tools, "light.exe"), "-nolog", "-nopercent", "-extra4", "-dirt", "-dirtscale", "1.5",
         "-dirtdepth", "96", "-bounce", "-lit", "-lux", "-lightgrid", "-lightgrid_dist", "32", "32", "32", bsp],
    ):
        result = subprocess.run(cmd, capture_output=True, text=True)
        lines = (result.stdout + result.stderr).splitlines()
        warnings = [l for l in lines if "WARNING" in l.upper() or "ERROR" in l.upper() or "LEAK" in l.upper()]
        print(f"{os.path.basename(cmd[0])}: exit {result.returncode}" + "".join("\n  " + w for w in warnings[:12]))
        if result.returncode:
            print("\n".join(lines[-30:]))
            sys.exit(1)
    for ext in (".bsp", ".lit", ".lux"):
        shutil.copyfile(os.path.join(work, NAME + ext), os.path.join(os.path.dirname(OUT), NAME + ext))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--compile", action="store_true", help="also build the .bsp, .lit and .lux (ericw-tools 2.0)")
    parser.add_argument("--tools", default=DEFAULT_TOOLS)
    parser.add_argument("--work", default=os.path.join(ROOT, "scratch", NAME + "_build"))
    args = parser.parse_args()
    write(OUT)
    print(f"wrote {OUT}: {len(B)} brushes, {len(E)} entities")
    if args.compile:
        compile_map(args.tools, args.work)


if __name__ == "__main__":
    main()
