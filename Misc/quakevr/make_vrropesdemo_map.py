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
#   2. Lava Gap Momentum Swing: 280-unit lava pit (z = 64, y = 320..600) crossed via a hanging vr_chain
#      anchored to an overhead steel I-beam girder & hoist housing (y = 408, z = 494, length 272).
#   3. Dagger Pedestal + Backlit Rope-Cordoned Archway (y = 600..904): weapon_dagger resting on a
#      spotlighted iron anvil-altar pedestal (y = 720), facing a heavy iron foundry archway cordoned
#      off by 4 taut two-point vr_ropes (y = 888) silhouetted against the glowing chasm.
#   4. Hero Smelter Chasm (y = 904..2168): cantilevered upper overlook (y = 904..1032, z = 224) over a
#      massive lava abyss (z = -384) facing a lower landing platform (y = 1912..2168, z = -128, a lethal
#      352-unit drop). A high horizontal two-point vr_rope (y = 1016..1576, z = 312, 2.5% slack) lets the
#      player monkey-traverse out, cut behind themselves with the dagger, and Tarzan-swing gracefully
#      onto the lower platform unharmed (without overshooting the monkey bars).
#   5. Final Lava Trench (y = 2168..2680): twin parallel horizontal metal vr_poles (x = +-23, 46 apart,
#      86 above floor, y = 2152..2424) suspended from an overhead bolted industrial gantry, monkey-barring
#      across a final lava trench (y = 2168..2408) to a grand vaulted Foundry Shrine overlook (y = 2408..2680).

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

# Volcanic Foundry palette (100% official Quake 1 textures, dark weathered iron & basalt)
WALL_BASALT = "stone1_3"    # 64x64: dark obsidian/basalt foundry stonework (avoids neon red wash)
WALL_BRICK = "wbrick1_5"    # 64x64: dark weathered volcanic foundry brick
WALL_SLATE = "city4_5"      # 64x64: dark slate-charcoal masonry
WALL_ROCK = "rock5_1"       # 64x64: dark heavy chasm masonry
WALL_COP = "cop1_1"         # 64x64: dark patinated copper-iron panels
METAL_BOLT = "metal2_4"     # 64x64: dark bolted foundry iron plates
METAL_RIVET = "metal1_4"    # 64x64: dark riveted bronze-iron plates
METAL_STEEL = "metal1_5"    # 64x64: cool slate-blue riveted steel trim/panels
METAL_STEEL2 = "metal1_6"   # 64x64: cool weathered steel plates
METAL_STUD = "metal2_6"     # 64x64: dark studded iron (brackets, pipes, piers)
METAL_DARK = "metal2_7"     # 64x64: very dark wrought iron (grates, suspension rods)
GIRDER = "mmetal1_1"        # 64x64: heavy dark iron girders & steel I-beams
GIRDER_ALT = "mmetal1_2"    # 64x64: dark riveted beam web
PIPE_TEX = "mmetal1_3"      # 64x64: dark corrugated vertical iron / industrial conduits
TRIM = "metal1_3"           # 64x64: dark riveted iron trim & railings
GRATE_WALL = "cop4_3"       # 64x64: iron furnace bars over ember glow
SHRINE_KEY = "wmet3_1"      # 64x64: sculpted dark steel Quake foundry keystone motif
SHRINE_FRIEZE = "metal4_2"  # 64x64: carved iron cornice frieze
PLAT_SIDE = "plat_side1"    # 64x16: crisp industrial catwalk edge trim
FLOOR_PLATE = "plat_top2"   # 64x64: moody dark industrial steel catwalk floor
FLOOR_HERO = "plat_top1"    # 64x64: crisp accent walkway center strip
FLOOR_DARK = "sfloor4_2"    # 64x64: dark foundry floor plates
FLOOR_MET = "metflor1_2"    # 64x64: heavy bolted iron dais floor
CEIL_DARK = "mmetal1_7"     # 64x64: dark industrial ceiling deck
CEIL_COFFER = "metal5_4"    # 64x64: dark scaled iron vault coffer
SKYLIGHT = "sfloor4_4"      # 64x64: cool frosted foundry clerestory skylight glass
VENT_LIGHT = "tlight05"     # 64x64: cool steel-blue overhead foundry vent fixture
SPOT_LIGHT = "light3_1"     # 64x64: iron recessed spotlight housing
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
T_BASALT = Tex(WALL_BASALT)
T_BRICK = Tex(WALL_BRICK)
T_SLATE = Tex(WALL_SLATE)
T_ROCK = Tex(WALL_ROCK)
T_COP = Tex(WALL_COP)
T_BOLT = Tex(METAL_BOLT)
T_RIVET = Tex(METAL_RIVET)
T_STEEL = Tex(METAL_STEEL)
T_STEEL2 = Tex(METAL_STEEL2)
T_STUD = Tex(METAL_STUD)
T_DARK = Tex(METAL_DARK)
T_GIRDER = Tex(GIRDER)
T_GIRDER_ALT = Tex(GIRDER_ALT)
T_PIPE = Tex(PIPE_TEX)
T_TRIM = Tex(TRIM)
T_GRATE_WALL = Tex(GRATE_WALL)
T_SHRINE_KEY = Tex(SHRINE_KEY, "fit")
T_SHRINE_FRIEZE = Tex(SHRINE_FRIEZE, "fitv")
T_PSIDE = Tex(PLAT_SIDE, "fitv")
T_FLOOR = Tex(FLOOR_PLATE)
T_FLOOR_HERO = Tex(FLOOR_HERO)
T_FLOOR_DARK = Tex(FLOOR_DARK)
T_FLOOR_MET = Tex(FLOOR_MET)
T_CEIL = Tex(CEIL_DARK)
T_COFFER = Tex(CEIL_COFFER)
T_SKY = Tex(SKYLIGHT, "fit")
T_VENT = Tex(VENT_LIGHT, "fit")
T_SPOT = Tex(SPOT_LIGHT, "fit")
T_LAVA = Tex(LAVA)

B = []  # worldspawn structural sealing brushes
D = []  # func_detail architectural & industrial relief (fast vis, crisp lightmap shadows)
E = []  # entities


# ---- architectural & industrial foundry helpers

def add_light(x, y, z, val, color, wait=1.0, **extra):
    d = {"classname": "light", "origin": f"{fmt(x)} {fmt(y)} {fmt(z)}",
         "light": str(int(val)), "wait": fmt(wait), "_color": color}
    for k, v in extra.items():
        d[k] = str(v)
    E.append(entity(d))


def i_beam_x(x0, x1, y, z0, height=32, flange_w=24, web_w=10, flange_h=6):
    """Horizontal steel I-beam spanning X from x0 to x1, centered on y, bottom at z0."""
    D.append(box(x0, y - flange_w / 2, z0, x1, y + flange_w / 2, z0 + flange_h, T_GIRDER))
    D.append(box(x0, y - web_w / 2, z0 + flange_h, x1, y + web_w / 2, z0 + height - flange_h, T_DARK))
    D.append(box(x0, y - flange_w / 2, z0 + height - flange_h, x1, y + flange_w / 2, z0 + height, T_GIRDER))


def i_beam_y(x, y0, y1, z0, height=24, flange_w=18, web_w=8, flange_h=5):
    """Longitudinal steel I-beam / gantry purlin spanning Y from y0 to y1."""
    D.append(box(x - flange_w / 2, y0, z0, x + flange_w / 2, y1, z0 + flange_h, T_GIRDER))
    D.append(box(x - web_w / 2, y0, z0 + flange_h, x + web_w / 2, y1, z0 + height - flange_h, T_DARK))
    D.append(box(x - flange_w / 2, y0, z0 + height - flange_h, x + flange_w / 2, y1, z0 + height, T_GIRDER))


def knee_brace_x(x_wall, side_sign, y, z_beam, reach=48, drop=48, half_y=6):
    """45-degree angled iron knee-brace supporting a transverse roof truss from a side wall."""
    x_in = x_wall + side_sign * reach
    xs = [x_wall, x_wall, x_in, x_in - side_sign * 14]
    zs = [z_beam - drop, z_beam - drop + 18, z_beam, z_beam]
    verts = []
    for x, z in zip(xs, zs):
        verts.append((x, y - half_y, z))
        verts.append((x, y + half_y, z))
    D.append(brush(verts, T_GIRDER, T_STEEL, T_DARK))


def vault_haunch_y(x_wall, side_sign, y0, y1, z_ceil, width=56, drop=56):
    """Continuous sloped steel roof haunch along a side wall to turn flat ceilings into industrial vaults."""
    x_in = x_wall + side_sign * width
    verts = [
        (x_wall, y0, z_ceil), (x_wall, y1, z_ceil),
        (x_in, y0, z_ceil), (x_in, y1, z_ceil),
        (x_wall, y0, z_ceil - drop), (x_wall, y1, z_ceil - drop),
    ]
    D.append(brush(verts, T_COFFER, T_CEIL, T_COFFER))
    # Riveted steel cornice rail along the lower edge of the haunch
    cx0, cx1 = (x_wall, x_wall + 12) if side_sign > 0 else (x_wall - 12, x_wall)
    D.append(box(cx0, y0, z_ceil - drop - 10, cx1, y1, z_ceil - drop, T_STEEL, T_TRIM, T_TRIM))


def skylight_bay(cx, y0, y1, z_ceil, half_w=52, recess=14, cool_light=220, wait=0.65):
    """Recessed overhead foundry clerestory skylight with steel frame, mullions, and cool slate-blue downlight."""
    # Outer dark iron frame projecting down from z_ceil
    frame_z0 = z_ceil - recess
    D.append(box(cx - half_w - 8, y0 - 8, frame_z0, cx - half_w, y1 + 8, z_ceil, T_DARK, T_STEEL, T_STEEL))
    D.append(box(cx + half_w, y0 - 8, frame_z0, cx + half_w + 8, y1 + 8, z_ceil, T_DARK, T_STEEL, T_STEEL))
    D.append(box(cx - half_w, y0 - 8, frame_z0, cx + half_w, y0, z_ceil, T_DARK, T_STEEL, T_STEEL))
    D.append(box(cx - half_w, y1, frame_z0, cx + half_w, y1 + 8, z_ceil, T_DARK, T_STEEL, T_STEEL))
    # Glowing skylight glass panel tucked near top of frame
    D.append(box(cx - half_w, y0, z_ceil - 4, cx + half_w, y1, z_ceil, T_DARK, T_DARK, T_SKY))
    # Cross mullions so it reads as an industrial clerestory vent
    D.append(box(cx - 3, y0, frame_z0 + 2, cx + 3, y1, z_ceil - 4, T_DARK))
    mid_y = (y0 + y1) / 2
    D.append(box(cx - half_w, mid_y - 3, frame_z0 + 2, cx + half_w, mid_y + 3, z_ceil - 4, T_DARK))
    if cool_light > 0:
        add_light(cx, mid_y, frame_z0 - 24, cool_light, C_COOL, wait=wait)


def winch_housing(x, y, z_beam_bot, drop=10):
    """Detailed industrial iron hoist winch & pulley cheek housing mounted on an overhead I-beam."""
    # Mounting plate & side cheek flanges
    D.append(box(x - 22, y - 16, z_beam_bot - 4, x + 22, y + 16, z_beam_bot, T_STEEL, T_TRIM, T_TRIM))
    for sx in (-16, 16):
        D.append(box(x + sx - 4, y - 14, z_beam_bot - drop - 10, x + sx + 4, y + 14, z_beam_bot - 4, T_BOLT, T_TRIM, T_TRIM))
    # Winch drum + axle pin
    D.append(box(x - 12, y - 10, z_beam_bot - drop - 4, x + 12, y + 10, z_beam_bot - 4, T_PIPE, T_DARK, T_DARK))
    # Compact central anchor clevis right at z_beam_bot - drop
    D.append(box(x - 6, y - 6, z_beam_bot - drop, x + 6, y + 6, z_beam_bot - 4, T_DARK))


def pillar(x, y, z0, z1, half=16):
    """Stepped foundry iron pillar with layered plinth base, cool steel collar, and corbelled capital."""
    D.append(box(x - half - 6, y - half - 6, z0, x + half + 6, y + half + 6, z0 + 12, T_DARK, T_TRIM))
    D.append(box(x - half - 3, y - half - 3, z0 + 12, x + half + 3, y + half + 3, z0 + 24, T_STEEL, T_TRIM))
    D.append(box(x - half, y - half, z0 + 24, x + half, y + half, z1 - 24, T_BOLT))
    # Mid-height riveted iron collar band
    zm = (z0 + z1) // 2
    if z1 - z0 > 120:
        D.append(box(x - half - 2, y - half - 2, zm - 6, x + half + 2, y + half + 2, zm + 6, T_STEEL))
    D.append(box(x - half - 3, y - half - 3, z1 - 24, x + half + 3, y + half + 3, z1 - 12, T_STEEL, T_TRIM))
    D.append(box(x - half - 6, y - half - 6, z1 - 12, x + half + 6, y + half + 6, z1, T_DARK, T_TRIM))


def wall_buttress(x_wall, side_sign, y, z0, z1, depth=18, half_y=12):
    """Stepped vertical iron buttress pilaster projecting inward from x_wall (side_sign: +1 west->east, -1 east->west)."""
    def xspan(d):
        return (x_wall, x_wall + d) if side_sign > 0 else (x_wall - d, x_wall)
    # Wide stepped base plinth
    bx0, bx1 = xspan(depth + 6)
    D.append(box(bx0, y - half_y - 4, z0, bx1, y + half_y + 4, z0 + 24, T_DARK, T_STEEL))
    # Main buttress shaft
    sx0, sx1 = xspan(depth)
    D.append(box(sx0, y - half_y, z0 + 24, sx1, y + half_y, z1 - 24, T_GIRDER, T_TRIM, T_TRIM))
    # Recessed cool-steel face strip
    fx0, fx1 = (x_wall + depth - 2, x_wall + depth + 2) if side_sign > 0 else (x_wall - depth - 2, x_wall - depth + 2)
    D.append(box(fx0, y - half_y // 2, z0 + 36, fx1, y + half_y // 2, z1 - 36, T_STEEL))
    # Capital corbel
    cx0, cx1 = xspan(depth + 6)
    D.append(box(cx0, y - half_y - 4, z1 - 24, cx1, y + half_y + 4, z1, T_DARK, T_STEEL, T_TRIM))


def wall_band_y(x_wall, side_sign, y0, y1, z0, z1, depth=6, tex=T_STEEL):
    """Horizontal dado or cornice relief trim running along Y on a side wall."""
    x0, x1 = (x_wall, x_wall + depth) if side_sign > 0 else (x_wall - depth, x_wall)
    D.append(box(x0, y0, z0, x1, y1, z1, tex, T_TRIM, T_DARK))


def wall_pipe_y(x_wall, side_sign, y0, y1, z, radius=5, clamp_step=96):
    """Horizontal industrial foundry pipe/conduit running along Y with periodic iron clamp collars."""
    xc = x_wall + side_sign * (radius + 4)
    D.append(box(xc - radius, y0, z - radius, xc + radius, y1, z + radius, T_PIPE, T_STUD, T_DARK))
    y = y0 + clamp_step // 2
    while y < y1 - 16:
        cx0 = min(x_wall, xc - radius - 2)
        cx1 = max(x_wall, xc + radius + 2)
        D.append(box(cx0, y - 4, z - radius - 2, cx1, y + 4, z + radius + 2, T_DARK, T_STEEL, T_DARK))
        y += clamp_step


def furnace_grate_y(y_face, face_sign, x0, x1, z0, z1, depth=18, bars=5, lava=True):
    """Recessed glowing smelter furnace alcove on a Y-facing wall (face_sign: -1 faces south, +1 faces north)."""
    # Backing lava slab or glowing grate inside the alcove (leaves >=6 units clear behind bars for _surface light)
    if face_sign < 0:
        ly0, ly1 = y_face + depth - 6, y_face + depth
        fy0, fy1 = y_face, y_face + depth
        by0, by1 = y_face + 1, y_face + 5
    else:
        ly0, ly1 = y_face - depth, y_face - depth + 6
        fy0, fy1 = y_face - depth, y_face
        by0, by1 = y_face - 5, y_face - 1
    # Heavy bolted iron frame around alcove
    D.append(box(x0 - 10, fy0, z0, x0, fy1, z1, T_BOLT, T_TRIM, T_TRIM))
    D.append(box(x1, fy0, z0, x1 + 10, fy1, z1, T_BOLT, T_TRIM, T_TRIM))
    D.append(box(x0 - 12, fy0, z1, x1 + 12, fy1, z1 + 14, T_GIRDER, T_STEEL, T_TRIM))
    D.append(box(x0 - 12, fy0, z0 - 8, x1 + 12, fy1, z0, T_DARK, T_STEEL, T_DARK))
    # Glowing core
    B.append(box(x0, ly0, z0, x1, ly1, z1, T_LAVA if lava else T_GRATE_WALL))
    # Physical 3D iron grate bars in front of the glow
    span = x1 - x0
    for i in range(1, bars + 1):
        bx = x0 + round(span * i / (bars + 1))
        D.append(box(bx - 3, by0, z0, bx + 3, by1, z1, T_DARK))
    # Horizontal cross-bar across grate
    zm = (z0 + z1) // 2
    D.append(box(x0, by0, zm - 3, x1, by1, zm + 3, T_DARK))


def furnace_grate_x(x_wall, side_sign, y0, y1, z0, z1, bars=4):
    """Wall-mounted recessed furnace exhaust grate on a West/East wall (side_sign: +1 west wall, -1 east wall)."""
    d_frame = 16
    if side_sign > 0:
        fx0, fx1 = x_wall, x_wall + d_frame
        lx0, lx1 = x_wall, x_wall + 4
        bx0, bx1 = x_wall + 10, x_wall + 14
    else:
        fx0, fx1 = x_wall - d_frame, x_wall
        lx0, lx1 = x_wall - 4, x_wall
        bx0, bx1 = x_wall - 14, x_wall - 10
    D.append(box(fx0, y0 - 10, z0, fx1, y0, z1, T_BOLT, T_TRIM, T_TRIM))
    D.append(box(fx0, y1, z0, fx1, y1 + 10, z1, T_BOLT, T_TRIM, T_TRIM))
    D.append(box(fx0, y0 - 12, z1, fx1, y1 + 12, z1 + 12, T_GIRDER, T_STEEL, T_TRIM))
    D.append(box(fx0, y0 - 12, z0 - 8, fx1, y1 + 12, z0, T_DARK, T_STEEL, T_DARK))
    B.append(box(lx0, y0, z0, lx1, y1, z1, T_LAVA))
    span = y1 - y0
    for i in range(1, bars + 1):
        by = y0 + round(span * i / (bars + 1))
        D.append(box(bx0, by - 3, z0, bx1, by + 3, z1, T_DARK))
    zm = (z0 + z1) // 2
    D.append(box(bx0, y0, zm - 3, bx1, y1, zm + 3, T_DARK))


def lava_spout_x(x_wall, side_sign, y, z_spout, z_lava, spout_reach=28, pour_w=16):
    """Industrial iron molten-metal trough pouring a glowing vertical lava stream from a side wall."""
    # Iron chute hood & trough projecting out from the wall
    if side_sign > 0:
        hx0, hx1 = x_wall, x_wall + spout_reach
        px0, px1 = x_wall + spout_reach - 14, x_wall + spout_reach - 2
    else:
        hx0, hx1 = x_wall - spout_reach, x_wall
        px0, px1 = x_wall - spout_reach + 2, x_wall - spout_reach + 14
    hw = pour_w // 2
    # Heavy bolted spout housing (top hood + side cheeks + lip)
    D.append(box(hx0, y - hw - 8, z_spout + 8, hx1 + side_sign * 4 if side_sign > 0 else hx1, y + hw + 8, z_spout + 24, T_BOLT, T_STEEL, T_DARK))
    D.append(box(hx0, y - hw - 8, z_spout - 6, hx1, y - hw, z_spout + 8, T_GIRDER))
    D.append(box(hx0, y + hw, z_spout - 6, hx1, y + hw + 8, z_spout + 8, T_GIRDER))
    D.append(box(hx0, y - hw - 6, z_spout - 10, hx1, y + hw + 6, z_spout - 4, T_DARK))
    # Glowing molten stream falling into the lava pool
    B.append(box(px0, y - hw + 2, z_lava, px1, y + hw - 2, z_spout + 4, T_LAVA))


def brazier(x, y, z_floor, light_val=260):
    """Stepped dark-iron firebowl with cool steel collar, flickering Quake flame, and warm golden glow."""
    D.append(box(x - 18, y - 18, z_floor, x + 18, y + 18, z_floor + 6, T_DARK, T_STEEL))
    D.append(box(x - 14, y - 14, z_floor + 6, x + 14, y + 14, z_floor + 12, T_BOLT, T_TRIM))
    D.append(box(x - 10, y - 10, z_floor + 12, x + 10, y + 10, z_floor + 24, T_BASALT))
    D.append(box(x - 16, y - 16, z_floor + 24, x + 16, y + 16, z_floor + 32, T_TRIM, T_DARK))
    # Four corner iron prongs on the firebowl rim
    for dx in (-14, 14):
        for dy in (-14, 14):
            D.append(box(x + dx - 2, y + dy - 2, z_floor + 32, x + dx + 2, y + dy + 2, z_floor + 38, T_DARK))
    E.append(entity({"classname": "light_flame_large_yellow", "origin": f"{x} {y} {z_floor + 44}",
                     "light": str(light_val)}))
    E.append(entity({"classname": "light", "origin": f"{x} {y} {z_floor + 62}",
                     "light": str(int(light_val * 0.85)), "wait": "1.2", "_color": C_FIRE}))


def wall_torch(x, y, z, x_wall, side_sign, light_val=200):
    """Iron sconce bracket + Quake small wall torch."""
    x0 = min(x, x_wall)
    x1 = max(x, x_wall)
    if x1 - x0 >= 2:
        D.append(box(x0, y - 4, z - 12, x1, y + 4, z - 4, T_DARK))
        D.append(box(x_wall - 2 if side_sign < 0 else x_wall, y - 8, z - 18,
                     x_wall if side_sign < 0 else x_wall + 2, y + 8, z + 2, T_STEEL))
    E.append(entity({"classname": "light_torch_small_walltorch", "origin": f"{x} {y} {z}",
                     "light": str(light_val)}))
    E.append(entity({"classname": "light", "origin": f"{x + side_sign * 14} {y} {z + 6}",
                     "light": str(int(light_val * 0.8)), "wait": "1.25", "_color": C_FIRE}))


def hanging_lantern(x, y, z_ceil, z_lantern, light_val=160):
    """Decorative iron foundry lantern suspended from the ceiling by a slender iron rod."""
    D.append(box(x - 2, y - 2, z_lantern + 18, x + 2, y + 2, z_ceil, T_DARK))
    D.append(box(x - 10, y - 10, z_lantern + 14, x + 10, y + 10, z_lantern + 18, T_BOLT, T_STEEL))
    D.append(box(x - 8, y - 8, z_lantern - 10, x + 8, y + 8, z_lantern - 6, T_BOLT, T_DARK))
    for dx in (-7, 7):
        for dy in (-7, 7):
            D.append(box(x + dx - 1, y + dy - 1, z_lantern - 6, x + dx + 1, y + dy + 1, z_lantern + 14, T_DARK))
    E.append(entity({"classname": "light_flame_small_yellow", "origin": f"{x} {y} {z_lantern + 4}",
                     "light": str(light_val)}))


def railing_y(x, y0, y1, z_floor, height=34):
    """Industrial iron catwalk railing running along Y."""
    D.append(box(x - 4, y0, z_floor, x + 4, y1, z_floor + 6, T_DARK, T_STEEL))
    D.append(box(x - 3, y0, z_floor + height - 4, x + 3, y1, z_floor + height, T_TRIM))
    D.append(box(x - 2, y0, z_floor + height // 2 - 2, x + 2, y1, z_floor + height // 2 + 2, T_DARK))
    span = y1 - y0
    steps = max(2, int(round(span / 64)))
    for i in range(steps + 1):
        py = y0 + round(span * i / steps)
        D.append(box(x - 4, py - 3, z_floor, x + 4, py + 3, z_floor + height, T_GIRDER))


def railing_x(x0, x1, y, z_floor, height=34):
    """Industrial iron catwalk railing running along X."""
    D.append(box(x0, y - 4, z_floor, x1, y + 4, z_floor + 6, T_DARK, T_STEEL))
    D.append(box(x0, y - 3, z_floor + height - 4, x1, y + 3, z_floor + height, T_TRIM))
    D.append(box(x0, y - 2, z_floor + height // 2 - 2, x1, y + 2, z_floor + height // 2 + 2, T_DARK))
    for px in (x0 + 3, x1 - 3):
        D.append(box(px - 3, y - 4, z_floor, px + 3, y + 4, z_floor + height, T_GIRDER))


# Color palette: strong warm amber-orange vs. cool steel-blue contrast (NO neon red wash!)
C_LAVA = "1 0.40 0.10"
C_FIRE = "1 0.62 0.22"
C_SPOT = "1 0.88 0.62"
C_COOL = "0.42 0.68 1.0"
C_STEEL = "0.55 0.74 0.94"


# ==============================================================================
# BEAT 1: LOWER FOUNDRY CHAMBER -> VERTICAL CHAIN CLIMB (Y = -192 .. 320)
# ==============================================================================
# Watertight outer shell for Beat 1 (X in -224..224, Y in -192..320, Z in -16..544)
T = 32
B.append(box(-224 - T, -192 - T, -16 - T, 224 + T, 320 + T, -16, T_BASALT))  # sub-floor
B.append(box(-224 - T, -192 - T, 544, 224 + T, 320 + T, 544 + T, T_CEIL))    # high roof shell
B.append(box(-224 - T, -192 - T, -16, -224, 320, 544, T_BRICK))              # west wall
B.append(box(224, -192 - T, -16, 224 + T, 320, 544, T_BRICK))                # east wall
B.append(box(-224, -192 - T, -16, 224, -192, 544, T_BASALT))                 # south end wall

# Main lower floor (z = 0) with crisp central steel walkway strip and recessed lava gutters
B.append(box(-176, -192, -16, 176, 320, 0, T_BOLT, T_FLOOR_DARK))
# Flush hero walkway inlay (slightly raised 0-conflict inset? No, keep floor strictly z=0 by splitting floor!)
# Actually keep the single floor box z=-16..0 solid and clean; add low 2-unit bolted iron edge runners at X=+-56
for sx in (-1, 1):
    gx0, gx1 = (-224, -176) if sx < 0 else (176, 224)
    B.append(box(gx0, -192, -16, gx1, 320, -4, T_LAVA))
    # Riveted iron curb separating floor from lava drainage channel
    cx = -176 if sx < 0 else 168
    D.append(box(cx, -192, 0, cx + 8, 256, 8, T_STEEL, T_TRIM))
    # Partial iron grating strips bridging the lava drainage gutters every 48 units
    for gy in range(-144, 240, 48):
        D.append(box(gx0 + 4, gy - 6, 0, gx1 - 4, gy + 6, 3, T_DARK, T_STUD))

# Lower ceiling overhang above spawn (Y = -192..0, z = 208..224) with underside coffers
B.append(box(-224, -192, 208, 224, 0, 224, T_PSIDE, T_FLOOR, T_CEIL))
i_beam_x(-224, 224, 0, 184, height=24, flange_w=20)
i_beam_x(-224, 224, -96, 192, height=16, flange_w=16)
# Side mezzanine ledges flanking the vertical shaft (X = +-160..224, Y = 0..160, z = 208..224)
for sx in (-1, 1):
    mx0, mx1 = (-224, -160) if sx < 0 else (160, 224)
    B.append(box(mx0, 0, 208, mx1, 160, 224, T_PSIDE, T_FLOOR, T_CEIL))

# Upper foundry catwalk / Beat 1 landing & Beat 2 launch deck (Y = 160..320, z = 208..224)
B.append(box(-224, 160, 208, 224, 320, 224, T_PSIDE, T_FLOOR, T_CEIL))
# Heavy stepped iron support columns holding up the upper deck
for px in (-144, 144):
    pillar(px, 176, 0, 208, half=16)
    pillar(px, 0, 0, 208, half=16)

# Back lower wall behind the columns under the upper deck (Y = 272..320, z = 0..208)
# Dark basalt with 3 recessed glowing smelter furnace grates + iron trim bands (replaces flat red wall!)
B.append(box(-224, 272, 0, 224, 320, 208, T_BASALT))
# Horizontal dado & cornice iron trim bands across back wall
D.append(box(-224, 266, 144, 224, 272, 158, T_STEEL, T_TRIM, T_DARK))
D.append(box(-224, 266, 192, 224, 272, 208, T_GIRDER, T_TRIM, T_DARK))
# Central wide smelter furnace grate + two flanking furnace alcoves projecting slightly forward at Y=272
furnace_grate_y(254, -1, -64, 64, 18, 128, depth=18, bars=6, lava=True)
furnace_grate_y(254, -1, -132, -88, 24, 118, depth=18, bars=3, lava=True)
furnace_grate_y(254, -1, 88, 132, 24, 118, depth=18, bars=3, lava=True)
# Vertical iron exhaust pipes flanking the central furnace
for px in (-76, 76):
    D.append(box(px - 5, 258, 0, px + 5, 270, 208, T_PIPE, T_DARK, T_DARK))

# Beat 1 Side Wall Architectural Relief: stepped buttresses, dado/cornice bands, horizontal pipes
for sx, xw in ((1, -224), (-1, 224)):
    wall_band_y(xw, sx, -192, 320, 128, 140, depth=6, tex=T_STEEL)
    wall_band_y(xw, sx, -192, 320, 344, 358, depth=8, tex=T_STEEL)
    wall_pipe_y(xw, sx, -192, 320, 162, radius=5, clamp_step=96)
    wall_pipe_y(xw, sx, -192, 320, 384, radius=6, clamp_step=96)
    vault_haunch_y(xw, sx, -192, 320, 544, width=52, drop=52)
    for ry in (-128, -32, 64, 160, 256):
        wall_buttress(xw, sx, ry, 0, 492, depth=18, half_y=12)

# Vaulted Overhead Roof Trusses, Knee-Braces, Gantry Purlins, and Cool Skylight Wells in Beat 1
for gy in (-64, 136, 256):
    z_truss = 448 if gy == 136 else 492
    i_beam_x(-224, 224, gy, z_truss, height=32, flange_w=28)
    knee_brace_x(-224, 1, gy, z_truss, reach=48, drop=48)
    knee_brace_x(224, -1, gy, z_truss, reach=48, drop=48)
for gx in (-96, 96):
    i_beam_y(gx, -192, 320, 512, height=20, flange_w=16)
skylight_bay(0, 16, 112, 544, half_w=54, recess=14, cool_light=230, wait=0.65)
skylight_bay(0, 168, 240, 544, half_w=54, recess=14, cool_light=210, wait=0.65)

# Beat 1 Hero Chain Winch/Pulley Housing (Y = 136, z = 448..480)
winch_housing(0, 136, 448, drop=10)
# Beat 1 Vertical Iron Chain: EXACT gameplay coords (z = 438, length 404)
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

# Beat 1 Player Spawn + Lighting + Ambient Audio
E.append(entity({"classname": "info_player_start", "origin": "0 -112 26", "angle": "90"}))
E.append(entity({"classname": "ambient_drone", "origin": "0 64 128"}))
wall_torch(-210, -80, 92, -224, 1, 210)
wall_torch(210, -80, 92, 224, -1, 210)
wall_torch(-210, 80, 92, -224, 1, 210)
wall_torch(210, 80, 92, 224, -1, 210)
brazier(-104, 216, 224, 290)
brazier(104, 216, 224, 290)
add_light(0, 112, 376, 300, C_COOL, wait=0.55)   # crisp cool skylight rim on upper chain, winch & catwalk
add_light(0, 80, 176, 210, C_STEEL, wait=0.75)   # cool steel shaft fill so vertical chain gleams
add_light(0, 224, 80, 260, C_LAVA, wait=0.85)    # rich warm smelter glow from the 3 back furnaces
add_light(0, -48, 128, 200, C_FIRE, wait=0.85)   # warm spawn-floor & column fill
add_light(0, 232, 340, 220, C_COOL, wait=0.65)   # upper catwalk vault & rafter rim light


# ==============================================================================
# BEAT 2: LAVA GAP MOMENTUM SWING (Y = 320 .. 600, 280-unit gap)
# ==============================================================================
# Outer shell for Beat 2 (X in -256..256, Y in 320..600, Z in 48..544)
B.append(box(-256 - T, 320 - T, 48 - T, 256 + T, 600 + T, 48, T_BASALT))   # pit subfloor
B.append(box(-256 - T, 320 - T, 544, 256 + T, 600 + T, 544 + T, T_CEIL))   # high roof shell
B.append(box(-256 - T, 320 - T, 48, -256, 600 + T, 544, T_BASALT))         # west wall
B.append(box(256, 320 - T, 48, 256 + T, 600 + T, 544, T_BASALT))           # east wall

# Transition bulkheads sealing Beat 1 (X +-224) to Beat 2 (X +-256) at Y = 320
B.append(box(-256, 288, -16, -224, 320, 544, T_BOLT))
B.append(box(224, 288, -16, 256, 320, 544, T_BOLT))
# Vertical cliff face beneath Beat 1's launch edge (seals lower chamber & lava gutters)
B.append(box(-256, 288, -16, 256, 320, 208, T_BASALT))

# Glowing lava pit across Beat 2 (z = 48..64)
B.append(box(-256, 320, 48, 256, 600, 64, T_LAVA))

# Beat 2 Side Wall Relief: buttresses, pipes, molten lava spill spouts, vaulted ceiling haunches
for sx, xw in ((1, -256), (-1, 256)):
    wall_band_y(xw, sx, 320, 600, 212, 226, depth=8, tex=T_STEEL)
    wall_band_y(xw, sx, 320, 600, 368, 382, depth=8, tex=T_STEEL)
    wall_pipe_y(xw, sx, 320, 600, 404, radius=6, clamp_step=96)
    vault_haunch_y(xw, sx, 320, 600, 544, width=60, drop=60)
    for ry in (352, 464, 568):
        wall_buttress(xw, sx, ry, 64, 484, depth=20, half_y=14)
    # Molten lava spill spouts pouring from iron side-wall chutes into the trench!
    for sy in (408, 516):
        lava_spout_x(xw, sx, sy, z_spout=184, z_lava=64, spout_reach=26, pour_w=18)

# Beat 2 Overhead Crane Boom / Hoist Housing + Roof Trusses + Cool Skylights
for gy in (408, 516):
    i_beam_x(-256, 256, gy, 504, height=32, flange_w=28)
    knee_brace_x(-256, 1, gy, 504, reach=56, drop=56)
    knee_brace_x(256, -1, gy, 504, reach=56, drop=56)
for gx in (-112, 112):
    i_beam_y(gx, 320, 600, 512, height=20, flange_w=16)
skylight_bay(0, 336, 388, 544, half_w=64, recess=14, cool_light=180, wait=0.65)
skylight_bay(0, 428, 496, 544, half_w=64, recess=14, cool_light=180, wait=0.65)
skylight_bay(0, 536, 584, 544, half_w=64, recess=14, cool_light=160, wait=0.65)
winch_housing(0, 408, 504, drop=10)

# Beat 2 Swinging Chain: EXACT gameplay coords (0 408 494, length 272; 88 u past Y=320 launch edge)
E.append(entity({
    "classname": "vr_chain",
    "origin": "0 408 494",
    "rope_length": "272",
    "rope_thickness": "2.5",
    "rope_mass": "20",
}))

# Beat 2 Far Abutment Wall (Y = 600, Z = 64..208): heavy riveted abutment piers & recessed furnace arches
# Replaces the old flat red brick cliff!
for ax in (-192, -64, 64, 192):
    D.append(box(ax - 18, 582, 64, ax + 18, 600, 208, T_BOLT, T_STEEL, T_DARK))
    # Corbelled steel bracket under the Beat 3 catwalk overhang
    D.append(brush([
        (ax - 14, 582, 176), (ax + 14, 582, 176),
        (ax - 14, 582, 208), (ax + 14, 582, 208),
        (ax - 14, 568, 208), (ax + 14, 568, 208),
    ], T_GIRDER, T_STEEL, T_DARK))
# Horizontal iron abutment beam along top of cliff
D.append(box(-256, 586, 196, 256, 600, 208, T_STEEL, T_TRIM, T_DARK))
# Recessed furnace grates tucked between the abutment piers below the deck
furnace_grate_y(592, -1, -38, 38, 86, 168, depth=8, bars=4, lava=False)

# Grand Framed Transition Archway at Y = 600 welcoming the player into Beat 3 (Z = 224..544)
for sx in (-1, 1):
    px0, px1 = (-224, -196) if sx < 0 else (196, 224)
    D.append(box(px0, 588, 224, px1, 616, 464, T_BOLT, T_STEEL, T_DARK))
D.append(box(-224, 588, 464, 224, 616, 496, T_GIRDER, T_STEEL, T_DARK))
# 45-degree chamfered arch gussets in top corners of the Beat 2->3 portal
D.append(brush([(-196, 590, 412), (-196, 614, 412), (-196, 590, 464), (-196, 614, 464),
                (-144, 590, 464), (-144, 614, 464)], T_DARK, T_STEEL, T_DARK))
D.append(brush([(196, 590, 412), (196, 614, 412), (196, 590, 464), (196, 614, 464),
                (144, 590, 464), (144, 614, 464)], T_DARK, T_STEEL, T_DARK))

# Beat 2 Lighting & Ambient Audio
E.append(entity({"classname": "ambient_suck_wind", "origin": "0 460 192"}))
add_light(0, 408, 136, 260, C_LAVA, wait=0.85)
add_light(0, 516, 136, 260, C_LAVA, wait=0.85)
add_light(-152, 460, 144, 210, C_LAVA, wait=0.95)
add_light(152, 460, 144, 210, C_LAVA, wait=0.95)
add_light(0, 548, 152, 180, C_FIRE, wait=0.95)   # highlights the riveted abutment piers & corbels
add_light(0, 408, 424, 300, C_COOL, wait=0.55)
wall_torch(-242, 408, 288, -256, 1, 200)
wall_torch(242, 408, 288, 256, -1, 200)
wall_torch(-242, 516, 288, -256, 1, 200)
wall_torch(242, 516, 288, 256, -1, 200)


# ==============================================================================
# BEAT 3: DAGGER PEDESTAL + BACKLIT ROPE-CORDONED ARCHWAY (Y = 600 .. 904)
# ==============================================================================
# Outer shell for Beat 3 (X in -224..224, Y in 600..904, Z in 208..544)
B.append(box(-224 - T, 600, 208 - T, 224 + T, 904, 208, T_BASALT))      # subfloor
B.append(box(-224 - T, 600, 544, 224 + T, 904, 544 + T, T_CEIL))        # high roof shell
B.append(box(-224 - T, 600, 208, -224, 904, 544, T_SLATE))              # west wall
B.append(box(224, 600, 208, 224 + T, 904, 544, T_SLATE))                # east wall

# Transition bulkheads sealing Beat 2 (X +-256, z 48) to Beat 3 (X +-224, z 224) at Y = 600
B.append(box(-256, 600, 48, -224, 632, 544, T_BOLT))
B.append(box(224, 600, 48, 256, 632, 544, T_BOLT))
B.append(box(-256, 600, 48, 256, 632, 208, T_BASALT))  # far cliff of Beat 2 lava pit

# Beat 3 Foundry Floor (Y = 600..904, z = 208..224)
B.append(box(-224, 600, 208, 224, 904, 224, T_PSIDE, T_FLOOR, T_CEIL))

# Flanking railings & braziers on Beat 3 landing edge
railing_x(-224, -96, 604, 224)
railing_x(96, 224, 604, 224)
brazier(-128, 648, 224, 230)
brazier(128, 648, 224, 230)

# Beat 3 Side Wall Relief, Vaulted Ceiling, Trusses & Hanging Iron Lanterns
for sx, xw in ((1, -224), (-1, 224)):
    wall_band_y(xw, sx, 600, 872, 224, 240, depth=6, tex=T_DARK)
    wall_band_y(xw, sx, 600, 872, 368, 382, depth=8, tex=T_STEEL)
    wall_pipe_y(xw, sx, 600, 872, 412, radius=5, clamp_step=96)
    vault_haunch_y(xw, sx, 600, 872, 544, width=52, drop=52)
    for ry in (664, 760, 840):
        wall_buttress(xw, sx, ry, 224, 492, depth=18, half_y=12)
for gy in (672, 800):
    i_beam_x(-224, 224, gy, 492, height=32, flange_w=24)
    knee_brace_x(-224, 1, gy, 492, reach=44, drop=44)
    knee_brace_x(224, -1, gy, 492, reach=44, drop=44)
for gx in (-96, 96):
    i_beam_y(gx, 600, 872, 512, height=20, flange_w=16)
skylight_bay(0, 616, 664, 544, half_w=48, recess=12, cool_light=150, wait=0.75)
skylight_bay(0, 808, 860, 544, half_w=48, recess=12, cool_light=130, wait=0.8)
# Hanging decorative iron lanterns flanking the pedestal hall (high & wide)
hanging_lantern(-152, 720, 512, 364, light_val=130)
hanging_lantern(152, 720, 512, 364, light_val=130)

# Hero Dagger Anvil-Altar Pedestal (centered at X = 0, Y = 720, EXACT top at z = 260)
PX, PY = 0, 720
# Octagonal/chamfered stepped dark-iron base plinth
D.append(prism([(PX - 28, PY - 20), (PX - 20, PY - 28), (PX + 20, PY - 28), (PX + 28, PY - 20),
                (PX + 28, PY + 20), (PX + 20, PY + 28), (PX - 20, PY + 28), (PX - 28, PY + 20)],
               224, 232, T_DARK, T_STEEL))
# Riveted bronze-iron tapered mid-column + cool steel collar
D.append(box(PX - 16, PY - 16, 232, PX + 16, PY + 16, 240, T_BOLT, T_TRIM))
D.append(box(PX - 12, PY - 12, 240, PX + 12, PY + 12, 252, T_STEEL))
# Anvil-shaped tabletop (wider along X with chamfered horns, top strictly z = 260)
D.append(prism([(PX - 24, PY - 16), (PX - 18, PY - 22), (PX + 18, PY - 22), (PX + 24, PY - 16),
                (PX + 24, PY + 16), (PX + 18, PY + 22), (PX - 18, PY + 22), (PX - 24, PY + 16)],
               252, 260, T_TRIM, T_FLOOR_MET))
# Corner rivet studs on the pedestal base
for dx in (-22, 22):
    for dy in (-22, 22):
        D.append(box(PX + dx - 3, PY + dy - 3, 224, PX + dx + 3, PY + dy + 3, 234, T_STUD))

# Grabbable Quake VR Dagger resting on the pedestal (EXACT coords)
E.append(entity({
    "classname": "weapon_dagger",
    "origin": f"{PX} {PY} 268",
    "angle": "45",
}))
# Overhead iron spotlight housing directly above the dagger pedestal
D.append(box(PX - 20, PY - 20, 520, PX + 20, PY + 20, 544, T_DARK, T_DARK, T_SPOT))
add_light(PX, PY, 360, 290, C_SPOT, wait=1.3)

# Heavy Iron Foundry Archway Wall at Y = 872..904 separating Beat 3 from Beat 4
# Opening: X in -64..64 (128 wide), Z in 224..368 (144 tall)
B.append(box(-384 - T, 872, -400 - T, -64, 904, 608 + T, T_BASALT))  # west pier + chasm seal
B.append(box(64, 872, -400 - T, 384 + T, 904, 608 + T, T_BASALT))    # east pier + chasm seal
B.append(box(-64, 872, 368, 64, 904, 608 + T, T_BASALT))             # header wall above arch
B.append(box(-64, 872, -400 - T, 64, 904, 208, T_BASALT))            # solid rock cliff below arch

# Rich Layered Architectural Relief on Beat 3's North Wall (Y = 872, facing south)
# Horizontal dado & cornice trim bands breaking up the wall
D.append(box(-224, 864, 224, -84, 872, 242, T_DARK, T_STEEL))
D.append(box(84, 864, 224, 224, 872, 242, T_DARK, T_STEEL))
D.append(box(-224, 862, 384, 224, 872, 400, T_STEEL, T_TRIM, T_DARK))
D.append(box(-224, 864, 464, 224, 872, 480, T_GIRDER, T_STEEL, T_DARK))
# Flanking vertical iron pilasters + recessed ember-grate panels on left & right of doorway
for sx in (-1, 1):
    # Inner & outer pilasters framing side wall bays
    for px in (sx * 100, sx * 196):
        D.append(box(px - 10, 860, 224, px + 10, 872, 480, T_BOLT, T_STEEL, T_DARK))
    # Recessed decorative furnace vent grates flanking the doorway
    gx0, gx1 = (-174, -122) if sx < 0 else (122, 174)
    D.append(box(gx0 - 6, 864, 260, gx1 + 6, 872, 356, T_DARK))
    D.append(box(gx0, 866, 266, gx1, 872, 350, T_GRATE_WALL))
    # Vertical iron bars over the vent panel
    for bx in (gx0 + 14, (gx0 + gx1) // 2, gx1 - 14):
        D.append(box(bx - 2, 862, 266, bx + 2, 867, 350, T_DARK))

# Riveted Heavy Bolted Iron Archway Casing (jambs, double-stepped lintel, keystone, corner gussets)
for sx in (-1, 1):
    jx0, jx1 = (-84, -64) if sx < 0 else (64, 84)
    D.append(box(jx0, 860, 224, jx1, 914, 368, T_BOLT, T_STEEL, T_TRIM))
    # Inner steel reveal flange
    rx0, rx1 = (-70, -64) if sx < 0 else (64, 70)
    D.append(box(rx0, 858, 224, rx1, 916, 368, T_STEEL))
D.append(box(-92, 856, 368, 92, 918, 392, T_GIRDER, T_STEEL, T_TRIM))
# Sculpted keystone block centered above the doorway
D.append(box(-24, 852, 368, 24, 920, 416, T_SHRINE_KEY, T_STEEL, T_DARK))
# 45-degree iron arch corner gussets inside the top corners
D.append(brush([(-64, 872, 344), (-64, 904, 344), (-64, 872, 368), (-64, 904, 368),
                (-40, 872, 368), (-40, 904, 368)], T_DARK, T_STEEL, T_DARK))
D.append(brush([(64, 872, 344), (64, 904, 344), (64, 872, 368), (64, 904, 368),
                (40, 872, 368), (40, 904, 368)], T_DARK, T_STEEL, T_DARK))

# 4 Taut Two-Point Ropes Cordoning Off the Archway (EXACT gameplay coords)
CORDON_ROPES = [
    ("cordon_hi",  (-64, 888, 322), (64, 888, 322)),   # upper horizontal
    ("cordon_lo",  (-64, 888, 266), (64, 888, 266)),   # lower horizontal
    ("cordon_x1",  (-64, 888, 340), (64, 888, 248)),   # diagonal top-left -> bottom-right
    ("cordon_x2",  (-64, 888, 248), (64, 888, 340)),   # diagonal bottom-left -> top-right
]
for idx, (tname, p0, p1) in enumerate(CORDON_ROPES):
    for px, py, pz in (p0, p1):
        D.append(box(px - 2, py - 4, pz - 4, px + 2, py + 4, pz + 4, T_STEEL))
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

# Beat 3 Lighting & Ambient Audio: cool moody foreground + warm pedestal spotlight + flaming backlight
E.append(entity({"classname": "ambient_drone", "origin": "0 720 320"}))
wall_torch(-210, 720, 304, -224, 1, 200)
wall_torch(210, 720, 304, 224, -1, 200)
add_light(0, 752, 444, 210, C_COOL, wait=0.65)
add_light(-148, 832, 312, 150, C_FIRE, wait=1.1)  # subtle warm rim on west doorway bay & grate
add_light(148, 832, 312, 150, C_FIRE, wait=1.1)   # subtle warm rim on east doorway bay & grate


# ==============================================================================
# BEAT 4: HERO SMELTER CHASM -- HIGH HORIZONTAL ROPE -> MID-CLIMB CUT TARZAN SWING
# (Y = 904 .. 2168, X = -384 .. 384, Z = -400 .. 608)
# ==============================================================================
B4_Y0 = 904
B4_ROPE_FAR_Y = 1576
B5_DY = 568  # +72 (Beat 2 extension) + 496 (Beat 4 chasm extension: moves 1st lower plat to old finale shrine)
B4_Y1 = 1600 + B5_DY  # 2168

# Grand cavernous outer shell (dark basalt & volcanic masonry -- NO flat red walls!)
B.append(box(-384 - T, B4_Y0 - T, -400 - T, 384 + T, B4_Y1 + T, -400, T_BASALT))  # abyss floor
B.append(box(-384 - T, B4_Y0 - T, 608, 384 + T, B4_Y1 + T, 608 + T, T_CEIL))      # high roof shell
B.append(box(-384 - T, B4_Y0, -400, -384, B4_Y1, 608, T_ROCK))                    # west chasm wall
B.append(box(384, B4_Y0, -400, 384 + T, B4_Y1, 608, T_ROCK))                      # east chasm wall

# Massive molten lava sea far below (z = -400..-384)
B.append(box(-384, B4_Y0, -400, 384, B4_Y1, -384, T_LAVA))

# Monumental Chasm Side Walls: giant iron buttresses, horizontal steel bands, foundry pipes,
# pouring molten lava chutes, recessed furnace arches, and distant silhouette catwalks!
for sx, xw in ((1, -384), (-1, 384)):
    # Horizontal structural steel belt bands & heavy industrial pipes across the chasm walls
    wall_band_y(xw, sx, B4_Y0, B4_Y1, -144, -124, depth=12, tex=T_STEEL)
    wall_band_y(xw, sx, B4_Y0, B4_Y1, 148, 168, depth=12, tex=T_STEEL)
    wall_band_y(xw, sx, B4_Y0, B4_Y1, 412, 432, depth=14, tex=T_GIRDER)
    wall_pipe_y(xw, sx, B4_Y0, B4_Y1, 200, radius=10, clamp_step=128)
    wall_pipe_y(xw, sx, B4_Y0, B4_Y1, 240, radius=8, clamp_step=128)
    vault_haunch_y(xw, sx, B4_Y0, B4_Y1, 608, width=84, drop=84)
    # Massive stepped iron buttresses spanning the full height of the cavern
    for ry in (1000, 1160, 1320, 1480, 1640, 1800, 1960, 2104):
        wall_buttress(xw, sx, ry, -384, 524, depth=28, half_y=18)
    # Pouring molten metal chutes from iron troughs into the lava sea
    for sy in (1080, 1400, 1720, 2032):
        lava_spout_x(xw, sx, sy, z_spout=128, z_lava=-384, spout_reach=32, pour_w=24)
    # Recessed glowing furnace exhaust arches in alternating bays
    for fy0, fy1 in ((1208, 1272), (1528, 1592), (1848, 1912)):
        furnace_grate_x(xw, sx, fy0, fy1, -24, 96, bars=4)
    # Distant high-altitude silhouette maintenance catwalk & decorative hanging chains (far outside player reach!)
    cx0, cx1 = (-360, -296) if sx > 0 else (296, 360)
    D.append(box(cx0, B4_Y0 + 32, 412, cx1, B4_Y1 - 32, 424, T_PSIDE, T_FLOOR_DARK, T_DARK))
    rx = -298 if sx > 0 else 298
    D.append(box(rx - 2, B4_Y0 + 32, 452, rx + 2, B4_Y1 - 32, 456, T_DARK))
    for py in range(B4_Y0 + 64, B4_Y1 - 32, 96):
        D.append(box(rx - 2, py - 2, 424, rx + 2, py + 2, 456, T_DARK))
    # Distant decorative hanging iron chains (visual silhouettes, way out at X = +-280, Z = 260..560)
    for dy in (1096, 1352, 1608, 1864):
        hx = -276 if sx > 0 else 276
        D.append(box(hx - 3, dy - 3, 260, hx + 3, dy + 3, 560, T_DARK))
        D.append(box(hx - 10, dy - 10, 248, hx + 10, dy + 10, 264, T_BOLT, T_STEEL))

# Cathedral-scale Vaulted Steel Roof Trusses, Knee-Braces, Purlins & Cool Clerestory Skylights
for gy in (1032, 1304, B4_ROPE_FAR_Y, 1848, 2104):
    i_beam_x(-384, 384, gy, 560, height=44, flange_w=32, web_w=12, flange_h=8)
    knee_brace_x(-384, 1, gy, 560, reach=72, drop=72, half_y=8)
    knee_brace_x(384, -1, gy, 560, reach=72, drop=72, half_y=8)
for gx in (-160, 160):
    i_beam_y(gx, B4_Y0, B4_Y1, 568, height=28, flange_w=20)
skylight_bay(0, 1080, 1256, 608, half_w=84, recess=16, cool_light=280, wait=0.55)
skylight_bay(0, 1352, 1528, 608, half_w=84, recess=16, cool_light=260, wait=0.55)
skylight_bay(0, 1624, 1800, 608, half_w=84, recess=16, cool_light=260, wait=0.55)
skylight_bay(0, 1896, 2056, 608, half_w=84, recess=16, cool_light=260, wait=0.55)

# Upper Overlook Cantilevered Deck (Y = 904..1032, X = -128..128, EXACT floor top z = 224)
B.append(box(-128, 904, 208, 128, 1032, 224, T_PSIDE, T_FLOOR, T_CEIL))
# Angled steel support struts under the overlook
for sx in (-96, 96):
    D.append(brush([
        (sx - 12, 904, 112), (sx + 12, 904, 112),
        (sx - 12, 904, 144), (sx + 12, 904, 144),
        (sx - 12, 1016, 208), (sx + 12, 1016, 208),
        (sx - 12, 984, 208), (sx + 12, 984, 208),
    ], T_GIRDER))
# Overlook side railings + braziers (completely open panoramic chasm sightline!)
railing_y(-124, 908, 1028, 224)
railing_y(124, 908, 1028, 224)
brazier(-96, 1000, 224, 240)
brazier(96, 1000, 224, 240)

# SLEEK NEAR ROPE ANCHOR: High cantilevered overhead crane jib mounted above the archway (Z = 396..420)
# Completely out of the player's foreground view! No blocky portal posts blocking the camera!
# Wall mounting plate on the north chasm wall at Y = 904, Z = 388..436
D.append(box(-28, 904, 388, 28, 916, 436, T_BOLT, T_STEEL, T_DARK))
# Cantilevered steel jib boom extending cleanly from Y = 904 to Y = 1028 high overhead at Z = 396..418
D.append(box(-10, 904, 396, 10, 1028, 418, T_GIRDER, T_STEEL, T_DARK))
# Diagonal top tension tie-rod from wall (Y = 904, Z = 476) down to jib tip (Y = 1016, Z = 418)
D.append(brush([
    (-5, 904, 468), (5, 904, 468), (-5, 904, 480), (5, 904, 480),
    (-5, 1016, 418), (5, 1016, 418), (-5, 1016, 408), (5, 1016, 408),
], T_DARK, T_STEEL, T_DARK))
# Slim iron pulley bracket & drop clevis down to the exact rope anchor (0, 1016, 312)
D.append(box(-12, 1006, 386, 12, 1026, 396, T_STEEL, T_TRIM, T_DARK))
D.append(box(-4, 1012, 312, 4, 1020, 386, T_DARK))
D.append(box(-7, 1009, 310, 7, 1023, 320, T_BOLT, T_STEEL, T_DARK))

# Far Anchor High Cross-Girder over Chasm (Y = B4_ROPE_FAR_Y, z = 320..356, winch at z = 312)
i_beam_x(-384, 384, B4_ROPE_FAR_Y, 320, height=36, flange_w=28, web_w=10, flange_h=6)
winch_housing(0, B4_ROPE_FAR_Y, 320, drop=8)
# Vertical iron suspension rods connecting the far anchor girder up to the roof truss at z = 560
for sx in (-192, 192):
    D.append(box(sx - 6, B4_ROPE_FAR_Y - 6, 356, sx + 6, B4_ROPE_FAR_Y + 6, 560, T_DARK))

# BEAT 4 HERO HORIZONTAL TWO-POINT ROPE: EXACT gameplay coords (0 1016 312 -> 0 B4_ROPE_FAR_Y 312)
E.append(entity({
    "classname": "vr_rope",
    "origin": "0 1016 312",
    "rope_end": f"0 {B4_ROPE_FAR_Y} 312",
    "rope_slack": "0.025",
    "rope_thickness": "2",
}))

# Lower Foundry Landing Platform (Y = 1912..2168, X = -176..176, EXACT floor top z = -128)
B.append(box(-176, 1344 + B5_DY, -144, 176, 1600 + B5_DY, -128, T_PSIDE, T_FLOOR_HERO, T_CEIL))
# Massive industrial iron piers supporting the lower platform down into the lava sea
for px in (-144, 0, 144):
    for py in (1376 + B5_DY, 1568 + B5_DY):
        pillar(px, py, -384, -144, half=20)
# Cross-bracing beam connecting the front piers under the landing deck
i_beam_x(-160, 160, 1376 + B5_DY, -172, height=28, flange_w=22)
# Side railings & welcoming beacon braziers on the lower landing platform
railing_y(-172, 1348 + B5_DY, 1596 + B5_DY, -128)
railing_y(172, 1348 + B5_DY, 1596 + B5_DY, -128)
railing_x(-172, -88, 1596 + B5_DY, -128)
railing_x(88, 172, 1596 + B5_DY, -128)
brazier(-136, 1384 + B5_DY, -128, 300)
brazier(136, 1384 + B5_DY, -128, 300)
brazier(-136, 1552 + B5_DY, -128, 250)
brazier(136, 1552 + B5_DY, -128, 250)

# Beat 4 Dramatic Smelter Chasm Lighting & Ambient Wind
E.append(entity({"classname": "ambient_suck_wind", "origin": "0 1480 160"}))
# Warm fiery backlight behind Beat 3 archway (makes the 4 doorway ropes pop!)
add_light(0, 968, 296, 320, C_LAVA, wait=0.8)
# Deep volcanic abyss lava glow + pouring lava chute highlights along both chasm walls
for ly in (1220, 1600):
    add_light(0, ly, -180, 440, C_LAVA, wait=0.6)
    add_light(-220, ly, -120, 300, C_LAVA, wait=0.7)
    add_light(220, ly, -120, 300, C_LAVA, wait=0.7)
for sy in (1080, 1400, 1720, 2032):
    for sx in (-1, 1):
        add_light(sx * 310, sy, 64, 240, C_LAVA, wait=0.75)   # molten chute glow on chasm buttresses
        add_light(sx * 310, sy, -160, 220, C_LAVA, wait=0.8)
# Focused warm spotlight on the lower landing platform so the Tarzan target pops unmistakably!
add_light(0, 1456 + B5_DY, 36, 400, C_SPOT, wait=0.75)
add_light(0, 1456 + B5_DY, -48, 220, C_FIRE, wait=0.95)
# Cool slate-blue rim light high up near the cathedral trusses & catwalks
for cy in (1152, 1480, 1820):
    add_light(0, cy, 468, 360, C_COOL, wait=0.45)
for cy in (1360, 1760):
    add_light(-220, cy, 340, 240, C_STEEL, wait=0.55)
    add_light(220, cy, 340, 240, C_STEEL, wait=0.55)


# ==============================================================================
# BEAT 5: FINAL LAVA TRENCH -- TWIN PARALLEL HORIZONTAL METAL POLES (MONKEY BARS)
# + GRAND VAULTED FOUNDRY SHRINE (Y = 2168 .. 2680, X = -256 .. 256, Z = -304 .. 320)
# ==============================================================================
# Portal bulkhead sealing Beat 4 (X +-384, Z -400..608) to Beat 5 (X +-256, Z -304..320) at Y = 2168
B.append(box(-384 - T, 1600 + B5_DY, -400 - T, -256, 1632 + B5_DY, 608 + T, T_BASALT))  # west cheek
B.append(box(256, 1600 + B5_DY, -400 - T, 384 + T, 1632 + B5_DY, 608 + T, T_BASALT))    # east cheek
B.append(box(-256, 1600 + B5_DY, 320, 256, 1632 + B5_DY, 608 + T, T_BASALT))            # high header
B.append(box(-256, 1600 + B5_DY, -400 - T, 256, 1632 + B5_DY, -288, T_BASALT))          # low step up to trench lava
# Framed iron portal arch transitioning from Beat 4 into Beat 5
for sx in (-1, 1):
    px0, px1 = (-256, -232) if sx < 0 else (232, 256)
    D.append(box(px0, 1590 + B5_DY, -128, px1, 1636 + B5_DY, 292, T_BOLT, T_STEEL, T_DARK))
D.append(box(-256, 1590 + B5_DY, 292, 256, 1636 + B5_DY, 320, T_GIRDER, T_STEEL, T_DARK))

# Outer shell for Beat 5 (X in -256..256, Y in 2168..2680, Z in -304..320)
B.append(box(-256 - T, 1600 + B5_DY, -304 - T, 256 + T, 2112 + B5_DY + T, -304, T_BASALT))  # subfloor
B.append(box(-256 - T, 1600 + B5_DY, 320, 256 + T, 2112 + B5_DY + T, 320 + T, T_CEIL))      # high roof shell
B.append(box(-256 - T, 1600 + B5_DY, -304, -256, 2112 + B5_DY + T, 320, T_SLATE))           # west wall
B.append(box(256, 1600 + B5_DY, -304, 256 + T, 2112 + B5_DY + T, 320, T_SLATE))             # east wall
B.append(box(-256, 2112 + B5_DY, -304, 256, 2112 + B5_DY + T, 320, T_BASALT))               # north finale end wall

# Final Lava Trench (Y = 2168..2408, 240 wide, lava surface z = -288)
B.append(box(-256, 1600 + B5_DY, -304, 256, 1840 + B5_DY, -288, T_LAVA))

# Beat 5 Side Wall Relief, Glowing Furnace Exhausts & Vaulted Steel Roof
for sx, xw in ((1, -256), (-1, 256)):
    wall_band_y(xw, sx, 1600 + B5_DY, 2112 + B5_DY, -128, -114, depth=8, tex=T_STEEL)
    wall_band_y(xw, sx, 1600 + B5_DY, 2112 + B5_DY, 136, 150, depth=8, tex=T_STEEL)
    wall_pipe_y(xw, sx, 1600 + B5_DY, 2112 + B5_DY, 176, radius=6, clamp_step=96)
    vault_haunch_y(xw, sx, 1600 + B5_DY, 2112 + B5_DY, 320, width=56, drop=56)
    for ry in (1664 + B5_DY, 1776 + B5_DY, 1904 + B5_DY, 2032 + B5_DY):
        wall_buttress(xw, sx, ry, -288, 264, depth=18, half_y=12)
    # Glowing furnace exhaust grates flanking the lava trench
    furnace_grate_x(xw, sx, 1688 + B5_DY, 1752 + B5_DY, -216, -136, bars=3)

# Overhead Roof Trusses, Knee-Braces, Purlins & Cool Clerestory Skylights in Beat 5
for gy in (1720 + B5_DY, 1920 + B5_DY, 2048 + B5_DY):
    i_beam_x(-256, 256, gy, 272, height=32, flange_w=24)
    knee_brace_x(-256, 1, gy, 272, reach=48, drop=48)
    knee_brace_x(256, -1, gy, 272, reach=48, drop=48)
for gx in (-108, 108):
    i_beam_y(gx, 1600 + B5_DY, 2112 + B5_DY, 288, height=20, flange_w=16)
skylight_bay(0, 1636 + B5_DY, 1700 + B5_DY, 320, half_w=64, recess=14, cool_light=160, wait=0.65)
skylight_bay(0, 1740 + B5_DY, 1804 + B5_DY, 320, half_w=64, recess=14, cool_light=160, wait=0.65)
skylight_bay(0, 1944 + B5_DY, 2032 + B5_DY, 320, half_w=56, recess=14, cool_light=200, wait=0.65)

# Twin Parallel Horizontal Metal Poles (Monkey Bars): EXACT gameplay coords!
POLE_Z = -42
POLE_Y0, POLE_Y1 = 1584 + B5_DY, 1856 + B5_DY
for px in (-14.4, 14.4):
    E.append(entity({
        "classname": "vr_pole",
        "origin": f"{px} {POLE_Y0} {POLE_Z}",
        "rope_end": f"{px} {POLE_Y1} {POLE_Z}",
        "rope_style": "1",
        "rope_thickness": "3",
    }))

# SLEEK OVERHEAD BOLTED INDUSTRIAL GANTRY RIG suspending the monkey bars (NO foreground floor posts!)
# Twin transverse steel gantry beams spanning wall-to-wall high above eye level (Z = 64..92)
for by in (POLE_Y0 - 4, POLE_Y1 + 4):
    i_beam_x(-256, 256, by, 64, height=28, flange_w=20, web_w=8, flange_h=5)
    knee_brace_x(-256, 1, by, 64, reach=44, drop=44, half_y=6)
    knee_brace_x(256, -1, by, 64, reach=44, drop=44, half_y=6)
    # Vertical suspension rods up to roof purlins at Z = 288
    for sx in (-108, 108):
        D.append(box(sx - 4, by - 4, 92, sx + 4, by + 4, 288, T_DARK))
    # Slender vertical hanger rods & compact bolted clamp sockets gripping each pole
    for px in (-14.4, 14.4):
        D.append(box(px - 3, by - 3, POLE_Z + 3, px + 3, by + 3, 64, T_DARK, T_STEEL, T_DARK))
        D.append(box(px - 5, by - 5, POLE_Z - 4, px + 5, by + 5, POLE_Z + 4, T_BOLT, T_STEEL, T_DARK))
# Longitudinal overhead gantry side-rails linking the two transverse beams at X = +-76, Z = 72..86
for sx in (-76, 76):
    D.append(box(sx - 5, POLE_Y0 - 8, 72, sx + 5, POLE_Y1 + 8, 86, T_GIRDER, T_STEEL, T_DARK))

# Finale Foundry Shrine / Overlook Platform (Y = 2408..2680, X = -192..192, EXACT floor top z = -128)
B.append(box(-192, 1840 + B5_DY, -144, 192, 2112 + B5_DY, -128, T_PSIDE, T_FLOOR, T_CEIL))
# Sub-platform dark basalt cliff wall sealing the north side of the lava trench
B.append(box(-256, 1840 + B5_DY, -304, 256, 2112 + B5_DY, -144, T_BASALT))
# Riveted iron abutment piers & corbels beneath the Finale Shrine deck (replaces flat red wall!)
for ax in (-160, -64, 64, 160):
    D.append(box(ax - 16, 1824 + B5_DY, -288, ax + 16, 1840 + B5_DY, -144, T_BOLT, T_STEEL, T_DARK))
    D.append(brush([
        (ax - 12, 1824 + B5_DY, -172), (ax + 12, 1824 + B5_DY, -172),
        (ax - 12, 1824 + B5_DY, -144), (ax + 12, 1824 + B5_DY, -144),
        (ax - 12, 1810 + B5_DY, -144), (ax + 12, 1810 + B5_DY, -144),
    ], T_GIRDER, T_STEEL, T_DARK))
D.append(box(-256, 1828 + B5_DY, -156, 256, 1840 + B5_DY, -144, T_STEEL, T_TRIM, T_DARK))

# Side lava gutters flanking the finale platform (X = +-192..256) with iron grating strips
for sx in (-1, 1):
    gx0, gx1 = (-256, -192) if sx < 0 else (192, 256)
    B.append(box(gx0, 1840 + B5_DY, -144, gx1, 2112 + B5_DY, -132, T_LAVA))
    for gy in range(1872 + B5_DY, 2096 + B5_DY, 48):
        D.append(box(gx0 + 4, gy - 6, -127, gx1 - 4, gy + 6, -124, T_DARK, T_STUD))
railing_y(-188, 1844 + B5_DY, 2108 + B5_DY, -128)
railing_y(188, 1844 + B5_DY, 2108 + B5_DY, -128)

# ==============================================================================
# GRAND VAULTED FOUNDRY SHRINE & LAVA-FALL CENTERPIECE (Y = 2536 .. 2680)
# ==============================================================================
# Stepped iron-trimmed dais
B.append(box(-136, 1968 + B5_DY, -128, 136, 2112 + B5_DY, -120, T_STEEL, T_FLOOR_MET))
B.append(box(-104, 2000 + B5_DY, -120, 104, 2112 + B5_DY, -112, T_BOLT, T_FLOOR_MET))

# Twin monumental shrine columns + vaulted chamfered triumphal arch + sculpted frieze & keystone
pillar(-92, 2048 + B5_DY, -112, 120, half=20)
pillar(92, 2048 + B5_DY, -112, 120, half=20)
# Outer stepped flanking pilasters tying the shrine into the north wall
for sx in (-160, 160):
    D.append(box(sx - 16, 2080 + B5_DY, -128, sx + 16, 2112 + B5_DY, 240, T_BOLT, T_STEEL, T_DARK))
# Heavy arched shrine entablature & carved Quake frieze
D.append(box(-124, 2024 + B5_DY, 120, 124, 2076 + B5_DY, 152, T_SHRINE_FRIEZE, T_STEEL, T_DARK))
D.append(box(-132, 2020 + B5_DY, 152, 132, 2080 + B5_DY, 168, T_GIRDER, T_STEEL, T_DARK))
# Sculpted keystone crest at top center of shrine arch
D.append(box(-28, 2016 + B5_DY, 116, 28, 2082 + B5_DY, 176, T_SHRINE_KEY, T_STEEL, T_DARK))
# Chamfered inner arch gussets framing the glowing lava-fall
D.append(brush([(-72, 2032 + B5_DY, 76), (-72, 2064 + B5_DY, 76), (-72, 2032 + B5_DY, 120), (-72, 2064 + B5_DY, 120),
                (-28, 2032 + B5_DY, 120), (-28, 2064 + B5_DY, 120)], T_DARK, T_STEEL, T_DARK))
D.append(brush([(72, 2032 + B5_DY, 76), (72, 2064 + B5_DY, 76), (72, 2032 + B5_DY, 120), (72, 2064 + B5_DY, 120),
                (28, 2032 + B5_DY, 120), (28, 2064 + B5_DY, 120)], T_DARK, T_STEEL, T_DARK))

# Glowing Molten Lava-Fall Centerpiece recessed in north wall behind an ornate 3D iron filigree grate!
B.append(box(-64, 2096 + B5_DY, -112, 64, 2112 + B5_DY, 128, T_LAVA))
# Deep iron firebox surround
D.append(box(-74, 2084 + B5_DY, -112, -64, 2112 + B5_DY, 128, T_DARK, T_STEEL))
D.append(box(64, 2084 + B5_DY, -112, 74, 2112 + B5_DY, 128, T_DARK, T_STEEL))
D.append(box(-76, 2080 + B5_DY, -112, 76, 2112 + B5_DY, -96, T_BOLT, T_STEEL))
# Ornate 3D iron filigree grate bars (vertical mullions + horizontal transoms + central foundry emblem)
for bx in (-44, -22, 0, 22, 44):
    D.append(box(bx - 3, 2080 + B5_DY, -96, bx + 3, 2086 + B5_DY, 120, T_DARK))
for bz in (-48, 0, 48, 96):
    D.append(box(-64, 2080 + B5_DY, bz - 3, 64, 2086 + B5_DY, bz + 3, T_DARK))
# Central iron medallion in the middle of the lava-fall grate
D.append(prism([(-18, 2076 + B5_DY), (18, 2076 + B5_DY), (18, 2086 + B5_DY), (-18, 2086 + B5_DY)], -14, 14, T_BOLT, T_STEEL, T_DARK))

# Dual flaming braziers flanking the finale shrine dais
brazier(-128, 1920 + B5_DY, -128, 300)
brazier(128, 1920 + B5_DY, -128, 300)

# Beat 5 Lighting & Ambient Audio
E.append(entity({"classname": "ambient_drone", "origin": f"0 {1984 + B5_DY} 32"}))
add_light(0, 1720 + B5_DY, -184, 280, C_LAVA, wait=0.8)
add_light(0, 1720 + B5_DY, 176, 290, C_COOL, wait=0.55)
add_light(0, 2016 + B5_DY, 40, 290, C_SPOT, wait=0.85)
add_light(0, 2016 + B5_DY, 216, 250, C_COOL, wait=0.6)
wall_torch(-242, 1720 + B5_DY, -24, -256, 1, 210)
wall_torch(242, 1720 + B5_DY, -24, 256, -1, 210)

# Controlled global surface emission from *lava1 (rich molten bounce WITHOUT neon red wall wash!)
E.append(entity({
    "classname": "light",
    "_surface": LAVA,
    "light": "75",
    "wait": "1.25",
    "_color": C_LAVA,
    "_surface_offset": "3",
    "origin": "0 1400 -320",
}))

# Cool emission from recessed skylight glass panels so vaulted ceiling coffers & trusses glow crisply
E.append(entity({
    "classname": "light",
    "_surface": SKYLIGHT,
    "light": "135",
    "wait": "0.9",
    "_color": C_COOL,
    "_surface_offset": "3",
    "origin": "0 1400 560",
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
            '"fog" "0.0011 0.06 0.05 0.06"\n'
            '"_vr_debris" "0"\n'
            '"_vr_crates" "0"\n'
            '"_qvr_prelit" "1"\n'
        )
        f.write("\n".join(B) + "\n}\n")
        ent_idx = 1
        if D:
            f.write(f"// entity {ent_idx}\n" + entity({"classname": "func_detail"}, D) + "\n")
            ent_idx += 1
        for e in E:
            f.write(f"// entity {ent_idx}\n{e}\n")
            ent_idx += 1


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
    print(f"wrote {OUT}: {len(B)} worldspawn brushes, {len(D)} func_detail brushes, {len(E)} entities")
    if args.compile:
        compile_map(args.tools, args.work)


if __name__ == "__main__":
    main()
