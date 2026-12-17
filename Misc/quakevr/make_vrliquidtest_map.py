# make_vrliquidtest_map.py -- writes quakevr/maps/vrliquidtest.map, an 8-bay lab for testing liquid propagation
# combined with world destruction (vr_geomod 1), and with --compile builds it (qbsp, vis, light) and copies
# the .bsp/.lit beside it. Uses quakevr_dev.wad textures only (no id assets required).
#
#   python Misc/quakevr/make_vrliquidtest_map.py [--compile] [--tools DIR] [--work DIR]
#
# Launch in-game via:  vr_scenario liquid_propagation   (or: vr_geomod 1; map vrliquidtest)
#
# Layout: one sealed hall (x -1344..1344, y -768..768, z -208..384), central spine corridor (y -192..192, floor z 0)
# with spawn & tools at x 0, an upper observation catwalk (z 144) along both sides (stairs at x -640 and +640), and
# 8 isolated test bays (4 north, 4 south; 640-unit pitch, thick walls between bays):
#   North row (west -> east):
#     1. Shared Wall          (x -960): two rooms sharing one 16u destructible wall; west water (z 0..96), east dry
#     2. Closed Tunnel        (x -320): two rooms joined by a 128u tunnel plugged at both ends by 16u walls
#     3. Floating Pool        (x +320): suspended pool (z 144..224, 16u bottom) floating above a closed room (z 0..128)
#     4. Stepped Terraces     (x +960): 3 descending tiers (z 128 -> 64 -> 0) separated by 16u dams
#   South row (west -> east):
#     5. Split-Channel Fork   (x -960): one reservoir feeding two plugged branches: shallow (z 48) vs deep (z -48)
#     6. Multi-Height Wall    (x -320): tall water tank (z 0..128) beside dry room; 3 marked breach bands (low/mid/high)
#     7. U-Tube Conduit       (x +320): submerged U-bend (z -64) with plugs at both ends (no-pressure sanity check)
#     8. Floor Drain & Pillars(x +960): shallow pool (z 0..48) over lower chamber (z -144..-16) with pillar, half-wall & sealed pocket

import argparse
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
DEFAULT_TOOLS = "C:/OHWorkspace/ericw-tools-2.0.0-alpha11-win64"
NAME = "vrliquidtest"
OUT = os.path.join(ROOT, "quakevr", "maps", NAME + ".map")

WALL = "qvr_wall"
FLOOR = "qvr_floor"
CEIL = "qvr_ceiling"
PANEL = "qvr_panel"
TRIM = "qvr_trim"
HAZARD = "qvr_hazard"
TARGET = "qvr_target"
LIGHT = "qvr_light"
BUTTON = "qvr_button"
WATER = "*qvr_water"
N = "\\n"

ITEM_RESTS = 8192
PLACED_BY_HANDLE = 3

B = []
E = []


def box(x0, y0, z0, x1, y1, z1, tex, top=None, bottom=None):
    assert x1 > x0 and y1 > y0 and z1 > z0, f"degenerate box {(x0, y0, z0, x1, y1, z1)}"
    top = top or tex
    bottom = bottom or tex
    return "\n".join([
        "{",
        f"( {x0} {y0} {z0} ) ( {x0} {y0 + 1} {z0} ) ( {x0} {y0} {z0 + 1} ) {tex} [ 0 -1 0 0 ] [ 0 0 -1 0 ] 0 1 1",
        f"( {x0} {y0} {z0} ) ( {x0} {y0} {z0 + 1} ) ( {x0 + 1} {y0} {z0} ) {tex} [ 1 0 0 0 ] [ 0 0 -1 0 ] 0 1 1",
        f"( {x0} {y0} {z0} ) ( {x0 + 1} {y0} {z0} ) ( {x0} {y0 + 1} {z0} ) {bottom} [ -1 0 0 0 ] [ 0 -1 0 0 ] 0 1 1",
        f"( {x1} {y1} {z1} ) ( {x1} {y1 + 1} {z1} ) ( {x1 + 1} {y1} {z1} ) {top} [ 1 0 0 0 ] [ 0 -1 0 0 ] 0 1 1",
        f"( {x1} {y1} {z1} ) ( {x1 + 1} {y1} {z1} ) ( {x1} {y1} {z1 + 1} ) {tex} [ -1 0 0 0 ] [ 0 0 -1 0 ] 0 1 1",
        f"( {x1} {y1} {z1} ) ( {x1} {y1} {z1 + 1} ) ( {x1} {y1 + 1} {z1} ) {tex} [ 0 1 0 0 ] [ 0 0 -1 0 ] 0 1 1",
        "}",
    ])


def entity(keys, brushes=()):
    return "{\n" + "".join(f'"{k}" "{v}"\n' for k, v in keys.items()) + "".join(b + "\n" for b in brushes) + "}"


def ent(cls, x, y, z, **keys):
    k = {"classname": cls, "origin": f"{x:g} {y:g} {z:g}"}
    for a, b in keys.items():
        k[a] = str(b)
    E.append(entity(k))


def board(lines, x, y, z, angle, scale="0.32"):
    ent("func_worldtext_banner", x, y, z, worldtext=N.join(lines), worldtext_halign=1, worldtext_scale=scale, angle=angle)


def light(x, y, z, value=280, wait="0.65"):
    ent("light", x, y, z, light=value, wait=wait)


def minus(area, holes):
    """Subtract axis-aligned (x0, y0, x1, y1) holes from an area rectangle."""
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


def add_stairs_x(x_start, x_end, y0, y1, z0, z1, steps=9):
    """Axis-aligned stairs rising from z0 at x_start to z1 at x_end."""
    dx = (x_end - x_start) / steps
    dz = (z1 - z0) / steps
    for i in range(steps):
        a = round(x_start + dx * i)
        b = round(x_start + dx * (i + 1))
        lo, hi = (a, b) if a < b else (b, a)
        top_z = round(z0 + dz * (i + 1))
        B.append(box(lo, y0, z0, hi, y1, top_z, TRIM, FLOOR))


def add_open_tank_walls(x0, y0, x1, y1, z0, z1, t=16, tex=WALL, skip=()):
    """Four walls around an interior cavity [x0..x1] x [y0..y1] from z0 to z1."""
    if "W" not in skip:
        B.append(box(x0 - t, y0 - t, z0, x0, y1 + t, z1, tex))
    if "E" not in skip:
        B.append(box(x1, y0 - t, z0, x1 + t, y1 + t, z1, tex))
    if "S" not in skip:
        B.append(box(x0, y0 - t, z0, x1, y0, z1, tex))
    if "N" not in skip:
        B.append(box(x0, y1, z0, x1, y1 + t, z1, tex))


def add_ceiling_light(x, y, z_ceil, value=280, wait="0.65"):
    B.append(box(x - 48, y - 8, z_ceil - 4, x + 48, y + 8, z_ceil, LIGHT))
    light(x, y, z_ceil - 36, value, wait)


# ---- Hall dimensions ----
HX0, HX1 = -1344, 1344
HY0, HY1 = -768, 768
HZ_BOT, HZ_TOP = -208, 384

# Bays that excavate below z = 0 need cutouts in the main z = -208..0 floor slab:
#   Bay 5 (x -960, south): deep basin x -928..-736, y -640..-384, floor z -48
#   Bay 7 (x +320, south): U-tube trench x +224..+416, y -576..-448, floor z -64
#   Bay 8 (x +960, south): subterranean chamber x +736..+1184, y -672..-352, floor z -144
FLOOR_HOLES = [
    (-928, -640, -736, -384),   # Bay 5 deep basin
    (224, -576, 416, -448),     # Bay 7 U-tube sump
    (736, -672, 1184, -352),    # Bay 8 lower cavern
]


def build_shell_and_catwalks():
    # Outer sealed box
    B.append(box(HX0 - 32, HY0 - 32, HZ_TOP, HX1 + 32, HY1 + 32, HZ_TOP + 32, CEIL))
    B.append(box(HX0 - 32, HY0 - 32, HZ_BOT - 32, HX1 + 32, HY1 + 32, HZ_BOT, WALL))
    B.append(box(HX0 - 32, HY0 - 32, HZ_BOT, HX0, HY1 + 32, HZ_TOP, WALL))
    B.append(box(HX1, HY0 - 32, HZ_BOT, HX1 + 32, HY1 + 32, HZ_TOP, WALL))
    B.append(box(HX0, HY0 - 32, HZ_BOT, HX1, HY0, HZ_TOP, WALL))
    B.append(box(HX0, HY1, HZ_BOT, HX1, HY1 + 32, HZ_TOP, WALL))

    # Main floor z = -208..0 minus the 3 recessed pit holes
    for x0, y0, x1, y1 in minus((HX0, HY0, HX1, HY1), FLOOR_HOLES):
        B.append(box(x0, y0, HZ_BOT, x1, y1, 0, WALL, FLOOR))

    # Solid 32u divider walls between bays (north & south rows) so blasts never bleed across bays
    for bx in (-640, 0, 640):
        B.append(box(bx - 16, 256, 0, bx + 16, HY1, HZ_TOP, WALL))
        B.append(box(bx - 16, HY0, 0, bx + 16, -256, HZ_TOP, WALL))

    # Upper observation catwalks at z = 136..144 running along the spine (y = 144..224 north, y = -224..-144 south)
    # with cross-bridges at x = -640 and +640 and stairs down to the central corridor at x = -1120 and +1120.
    CW_Z0, CW_Z1 = 136, 144
    B.append(box(-1024, 144, CW_Z0, 1024, 224, CW_Z1, TRIM, FLOOR))
    B.append(box(-1024, -224, CW_Z0, 1024, -144, CW_Z1, TRIM, FLOOR))
    # Cross bridges
    for bx in (-640, 640):
        B.append(box(bx - 48, -144, CW_Z0, bx + 48, 144, CW_Z1, TRIM, FLOOR))
    # Support pillars under catwalks
    for px in (-1008, -640, 0, 640, 1008):
        for py in (-160, 160):
            B.append(box(px - 8, py - 8, 0, px + 8, py + 8, CW_Z0, TRIM))
    # Stairs from corridor z=0 up to catwalk z=144 at both ends (west and east)
    add_stairs_x(-1248, -1024, 144, 224, 0, CW_Z1, steps=12)
    add_stairs_x(-1248, -1024, -224, -144, 0, CW_Z1, steps=12)
    add_stairs_x(1248, 1024, 144, 224, 0, CW_Z1, steps=12)
    add_stairs_x(1248, 1024, -224, -144, 0, CW_Z1, steps=12)

    # Spine lighting
    for x in (-960, -320, 320, 960):
        add_ceiling_light(x, 0, HZ_TOP, value=280, wait="0.6")
        add_ceiling_light(x, 512, HZ_TOP, value=300, wait="0.6")
        add_ceiling_light(x, -512, HZ_TOP, value=300, wait="0.6")


def build_spawn_and_tools():
    ent("info_player_start", 0, 0, 28, angle=90)

    # Tool benches (west: drills & dynamite, east: rocket/grenade launchers & restocking rockets)
    # West bench
    B.append(box(-112, -48, 0, -64, 48, 32, TRIM, PANEL))
    for y in (-32, 0, 32):
        ent("weapon_drill", -88, y, 42, angles="0 0 0", spawnflags=PLACED_BY_HANDLE)
    # Dynamite table (south of spawn)
    B.append(box(-56, -104, 0, 56, -64, 32, TRIM, PANEL))
    for x in (-40, -20, 0, 20, 40):
        ent("vr_debris_piece", x, -76, 33.25, model="progs/vr_dynamite.mdl", angles="0 90 90")
        ent("vr_debris_piece", x, -94, 37, model="progs/vr_dynbundle.mdl", angle=90)
    # East bench
    B.append(box(64, -48, 0, 112, 48, 32, TRIM, PANEL))
    ent("weapon_rocketlauncher", 88, -24, 40, angle=180, spawnflags=ITEM_RESTS)
    ent("weapon_grenadelauncher", 88, 24, 40, angle=180, spawnflags=ITEM_RESTS)
    ent("item_rockets", 72, 56, 0)
    ent("func_vr_restock", 88, 72, 0, contents="item_rockets", count=1, wait=4, distance=48)
    ent("item_rockets", -104, 56, 0)
    ent("func_vr_restock", -88, 72, 0, contents="item_rockets", count=1, wait=4, distance=48)

    # Reset button stand north of spawn (reloads liquid_propagation scenario)
    B.append(box(-36, 92, 0, 36, 108, 64, TRIM, PANEL))
    E.append(entity(
        {
            "classname": "func_button",
            "buttonEffect": "3",
            "targetname": "vr_scenario liquid_propagation\\n",
            "worldtext": "RESET" + N + "LAB",
            "worldtext_halign": "1",
            "worldtext_scale": "0.22",
            "angle": "270",
            "wait": "1",
            "speed": "50",
            "lip": "4",
            "sounds": "1",
        },
        [box(-20, 84, 24, 20, 92, 56, BUTTON)],
    ))
    board(
        ["LIQUID PROPAGATION LAB", "8 destruction + fluid bays (4 North, 4 South)", "Use catwalks (z=144) for top-down views."],
        0, 112, 104, 270, "0.32",
    )


# ---- NORTH ROW (y = 288..736, facing south into corridor) ----

def bay1_shared_wall():
    """Drawing #1: Two rooms sharing a single 16u destructible wall. West room has water, east room is empty."""
    cx = -960
    y0, y1 = 352, 672
    # West wet room: x = cx-240 .. cx-8 (232 wide); shared wall: x = cx-8 .. cx+8 (16 thick); east dry room: cx+8 .. cx+240
    B.append(box(cx - 256, y0 - 16, 0, cx - 240, y1 + 16, 160, WALL))  # W outer
    B.append(box(cx + 240, y0 - 16, 0, cx + 256, y1 + 16, 160, WALL))  # E outer
    B.append(box(cx - 240, y1, 0, cx + 240, y1 + 16, 160, WALL))       # N back
    # South front walls: solid across wet room, doorway opening (80 wide, z 0..104) into dry room?
    # Keep a low 128u front wall on both rooms so water stays contained in the dry room too!
    # Player enters the dry room from the catwalk (or via a short stair over the south wall).
    B.append(box(cx - 240, y0 - 16, 0, cx + 240, y0, 128, WALL))       # S containment wall
    # Shared destructible partition wall (16u thick, hazard-striped)
    B.append(box(cx - 8, y0, 0, cx + 8, y1, 144, HAZARD))
    # Water in west room: z = 0..96
    B.append(box(cx - 240, y0, 0, cx - 8, y1, 96, WATER))
    # Access stairs from catwalk (y=224, z=144) onto bay deck (y=224..336)
    B.append(box(cx - 240, 224, 136, cx + 240, 336, 144, TRIM, FLOOR))
    board(
        ["1. SHARED WALL (Drawing #1)", "West: water (z=96) | East: dry", "Break the 16u wall below, at, or above waterline."],
        cx, 230, 196, 270, "0.28",
    )


def bay2_closed_tunnel():
    """Drawing #2: Two rooms connected by a horizontal tunnel plugged at BOTH ends by 16u destructible walls."""
    cx = -320
    y0, y1 = 352, 672
    # West wet room: cx-256..cx-64 (192 wide)
    # Tunnel gap:    cx-64..cx+64 (128 long); plugs at cx-64..cx-48 and cx+48..cx+64; tunnel cavity cx-48..cx+48, y 480..544, z 24..72
    # East dry room: cx+64..cx+256 (192 wide)
    # West room walls
    add_open_tank_walls(cx - 256, y0, cx - 64, y1, 0, 144, t=16, tex=WALL, skip=("E",))
    # West room east wall with 64x48 opening for tunnel (y 480..544, z 24..72)
    B.append(box(cx - 64, y0 - 16, 0, cx - 48, 480, 144, WALL))
    B.append(box(cx - 64, 544, 0, cx - 48, y1 + 16, 144, WALL))
    B.append(box(cx - 64, 480, 0, cx - 48, 544, 24, WALL))
    B.append(box(cx - 64, 480, 72, cx - 48, 544, 144, WALL))
    # Wet-side destructible plug (16u thick)
    B.append(box(cx - 64, 480, 24, cx - 48, 544, 72, HAZARD))

    # East room walls
    add_open_tank_walls(cx + 64, y0, cx + 256, y1, 0, 144, t=16, tex=WALL, skip=("W",))
    # East room west wall with matching tunnel opening
    B.append(box(cx + 48, y0 - 16, 0, cx + 64, 480, 144, WALL))
    B.append(box(cx + 48, 544, 0, cx + 64, y1 + 16, 144, WALL))
    B.append(box(cx + 48, 480, 0, cx + 64, 544, 24, WALL))
    B.append(box(cx + 48, 480, 72, cx + 64, 544, 144, WALL))
    # Dry-side destructible plug (16u thick)
    B.append(box(cx + 48, 480, 24, cx + 64, 544, 72, HAZARD))

    # Enclosed horizontal tunnel tube between plugs (x = cx-48..cx+48, interior y 480..544, z 24..72)
    B.append(box(cx - 48, 464, 8, cx + 48, 560, 24, PANEL))    # tunnel floor
    B.append(box(cx - 48, 464, 72, cx + 48, 560, 88, PANEL))   # tunnel roof (breakable from above!)
    B.append(box(cx - 48, 464, 24, cx + 48, 480, 72, PANEL))   # tunnel south wall
    B.append(box(cx - 48, 544, 24, cx + 48, 560, 72, PANEL))   # tunnel north wall

    # Water in west room: z = 0..112 (well above tunnel top z=72)
    B.append(box(cx - 256, y0, 0, cx - 64, y1, 112, WATER))
    # Observation deck from catwalk
    B.append(box(cx - 256, 224, 136, cx + 256, 336, 144, TRIM, FLOOR))
    board(
        ["2. CLOSED TUNNEL (Drawing #2)", "Two 16u plugs seal the z=24..72 tunnel.", "Break wet end, dry end, or tunnel roof."],
        cx, 230, 196, 270, "0.28",
    )


def bay3_floating_pool():
    """Drawing #3: A floating pool suspended above a larger closed room. Break the pool floor to drain down."""
    cx = 320
    # Lower closed room: x = cx-240..cx+240 (480 wide), y = 320..704 (384 deep), floor z=0, walls up to z=128
    # (Leave an open doorway on the south wall at z=0..104? Wait: keep a 64u high flood sill on south wall
    #  with a stepped entry over it so water pools visibly on the lower room floor without escaping into the corridor!)
    rx0, rx1, ry0, ry1 = cx - 240, cx + 240, 320, 704
    B.append(box(rx0 - 16, ry0 - 16, 0, rx0, ry1 + 16, 144, WALL))   # W wall
    B.append(box(rx1, ry0 - 16, 0, rx1 + 16, ry1 + 16, 144, WALL))   # E wall
    B.append(box(rx0, ry1, 0, rx1, ry1 + 16, 144, WALL))             # N wall
    B.append(box(rx0, ry0 - 16, 0, rx1, ry0, 64, WALL))              # S containment sill (z=0..64)
    # Stairs over the south sill so player can walk right under the floating pool and look up!
    add_stairs_x(cx - 64, cx - 16, ry0 - 48, ry0 - 16, 0, 64, steps=4)
    add_stairs_x(cx + 64, cx + 16, ry0, ry0 + 32, 0, 64, steps=4)

    # Floating pool centered above the room: interior x = cx-128..cx+128 (256), y = 416..608 (192)
    # Destructible bottom slab: z = 128..144 (16u thick, hazard/target)
    # Pool walls: z = 144..248 (16u thick); water: z = 144..224 (80u deep)
    px0, px1, py0, py1 = cx - 128, cx + 128, 416, 608
    B.append(box(px0 - 16, py0 - 16, 128, px1 + 16, py1 + 16, 144, HAZARD, TARGET, TARGET))  # breakable bottom!
    add_open_tank_walls(px0, py0, px1, py1, 144, 248, t=16, tex=WALL)
    B.append(box(px0, py0, 144, px1, py1, 224, WATER))
    # Corner struts only on the outside (purely visual/structural framing, clear underneath the pool)
    for sx in (px0 - 16, px1):
        for sy in (py0 - 16, py1):
            B.append(box(sx, sy, 0, sx + 16, sy + 16, 128, TRIM))
    light(cx, 512, 108, 220, "0.8")  # light underneath the floating pool
    board(
        ["3. FLOATING POOL (Drawing #3)", "Pool (z=144..224) over lower room.", "Walk under or climb catwalk & break floor."],
        cx, 230, 196, 270, "0.28",
    )


def bay4_stepped_terraces():
    """Three descending terraces separated by 16u dams: Top (z=128) -> Mid (z=64) -> Low (z=0)."""
    cx = 960
    y0, y1 = 352, 672
    # West top basin:  cx-256..cx-96 (160 wide), floor z=128, water z=128..208
    # Dam 1:           cx-96..cx-80  (16 thick, z=128..224)
    # Mid dry basin:   cx-80..cx+80  (160 wide), floor z=64
    # Dam 2:           cx+80..cx+96  (16 thick, z=64..160)
    # East low basin:  cx+96..cx+256 (160 wide), floor z=0
    # Solid stepped floor pedestals
    B.append(box(cx - 256, y0, 0, cx - 80, y1, 128, WALL, FLOOR))
    B.append(box(cx - 80, y0, 0, cx + 96, y1, 64, WALL, FLOOR))
    # Outer containment walls
    B.append(box(cx - 272, y0 - 16, 0, cx - 256, y1 + 16, 240, WALL))  # W
    B.append(box(cx + 256, y0 - 16, 0, cx + 272, y1 + 16, 160, WALL))  # E
    B.append(box(cx - 256, y1, 0, cx + 256, y1 + 16, 240, WALL))       # N
    B.append(box(cx - 256, y0 - 16, 0, cx - 80, y0, 224, WALL))        # S top
    B.append(box(cx - 80, y0 - 16, 0, cx + 96, y0, 160, WALL))         # S mid
    B.append(box(cx + 96, y0 - 16, 0, cx + 256, y0, 128, WALL))        # S low
    # Two destructible dams
    B.append(box(cx - 96, y0, 128, cx - 80, y1, 224, HAZARD))          # Dam 1
    B.append(box(cx + 80, y0, 64, cx + 96, y1, 160, HAZARD))           # Dam 2
    # Water in top basin
    B.append(box(cx - 256, y0, 128, cx - 96, y1, 208, WATER))
    # Observation deck
    B.append(box(cx - 256, 224, 136, cx + 256, 336, 144, TRIM, FLOOR))
    board(
        ["4. STEPPED TERRACES", "3 tiers: z=128 -> z=64 -> z=0.", "Break Dam 1, then Dam 2, for cascading drops."],
        cx, 230, 196, 270, "0.28",
    )


# ---- SOUTH ROW (y = -736..-288, facing north into corridor) ----

def bay5_split_fork():
    """One reservoir with two plugged exits: West shallow basin (z=48) vs East deep basin (z=-48)."""
    cx = -960
    # Center reservoir: x = cx-80..cx+80 (160 wide), y = -672..-384 (288 deep), floor z=0, water z=0..112
    # West shallow room: x = cx-256..cx-96 (160 wide), y = -640..-384, floor z=48
    # East deep room:    x = cx+96..cx+256 (160 wide), y = -640..-384, floor z=-48 (uses FLOOR_HOLES[0]: -928..-736 -> wait!)
    # Check FLOOR_HOLES[0]: cx = -960, so East deep room is x = -928..-736? Wait: cx+96 = -864, cx+256 = -704.
    # Let's align East deep room strictly with FLOOR_HOLES[0] = (-928, -640, -736, -384):
    #   West shallow room: x = -1216..-1072 (144 wide), floor z=48
    #   West plug wall:    x = -1072..-1056 (16 thick)
    #   Center reservoir:  x = -1056..-944  (112 wide), floor z=0, water z=0..112
    #   East plug wall:    x = -944..-928   (16 thick)
    #   East deep room:    x = -928..-736   (192 wide), floor z=-48 (matches FLOOR_HOLES[0]!)
    y0, y1 = -640, -384
    # Deep basin bottom slab (z = -208..-48)
    B.append(box(-928, y0, HZ_BOT, -736, y1, -48, WALL, PANEL))
    # Shallow basin raised floor (z = 0..48)
    B.append(box(-1216, y0, 0, -1072, y1, 48, WALL, FLOOR))
    # Outer walls
    B.append(box(-1232, y0 - 16, 0, -1216, y1 + 16, 144, WALL))     # W
    B.append(box(-736, y0 - 16, -48, -720, y1 + 16, 144, WALL))     # E
    B.append(box(-1216, y0 - 16, -48, -736, y0, 144, WALL))         # S
    B.append(box(-1216, y1, -48, -736, y1 + 16, 128, WALL))         # N
    # Two destructible 16u walls
    B.append(box(-1072, y0, 48, -1056, y1, 144, HAZARD))            # W wall (shallow side)
    B.append(box(-944, y0, 0, -928, y1, 144, HAZARD))               # E wall (deep side)
    # Water in center reservoir
    B.append(box(-1056, y0, 0, -944, y1, 112, WATER))
    # Observation deck
    B.append(box(-1216, -368, 136, -736, -224, 144, TRIM, FLOOR))
    board(
        ["5. SPLIT FORK (SHALLOW vs DEEP)", "Center water (z=112) between two 16u walls.", "West floor z=48 | East pit floor z=-48."],
        cx, -230, 196, 90, "0.28",
    )


def bay6_multi_height_wall():
    """Tall tank (z=0..160, water z=144) beside dry room; shared wall has 3 marked height bands (low/mid/high)."""
    cx = -320
    y0, y1 = -672, -352
    # West tall wet tank: cx-240..cx-8, water z=0..144
    # Shared 16u wall: cx-8..cx+8, z=0..176 with 3 target bands (low z=8..40, mid z=64..96, high z=112..144)
    # East dry room: cx+8..cx+240, floor z=0
    B.append(box(cx - 256, y0 - 16, 0, cx - 240, y1 + 16, 192, WALL))  # W
    B.append(box(cx + 240, y0 - 16, 0, cx + 256, y1 + 16, 192, WALL))  # E
    B.append(box(cx - 240, y0 - 16, 0, cx + 240, y0, 192, WALL))       # S
    B.append(box(cx - 240, y1, 0, cx + 240, y1 + 16, 176, WALL))       # N
    # Shared wall stacked in bands so players have clear visual height targets
    B.append(box(cx - 8, y0, 0, cx + 8, y1, 8, WALL))
    B.append(box(cx - 8, y0, 8, cx + 8, y1, 40, TARGET))      # Low band
    B.append(box(cx - 8, y0, 40, cx + 8, y1, 64, WALL))
    B.append(box(cx - 8, y0, 64, cx + 8, y1, 96, HAZARD))     # Mid band
    B.append(box(cx - 8, y0, 96, cx + 8, y1, 112, WALL))
    B.append(box(cx - 8, y0, 112, cx + 8, y1, 144, TARGET))   # High band (just below z=144 waterline)
    B.append(box(cx - 8, y0, 144, cx + 8, y1, 176, WALL))
    # Water
    B.append(box(cx - 240, y0, 0, cx - 8, y1, 144, WATER))
    # Observation deck (raised slightly to view tall tank)
    B.append(box(cx - 240, -336, 136, cx + 240, -224, 144, TRIM, FLOOR))
    board(
        ["6. BREACH HEIGHT / LIP TEST", "Waterline z=144. Wall has Low/Mid/High bands.", "Test partial draining vs full-column spill."],
        cx, -230, 196, 90, "0.28",
    )


def bay7_utube_conduit():
    """Submerged U-tube (sump at z=-64) connecting wet basin to dry basin: tests no-pressure gravity vs flood-fill."""
    cx = 320
    # Matches FLOOR_HOLES[1] = (224, -576, 416, -448)
    # West wet basin: x = 96..256 (160 wide), y = -640..-384, floor z=0 (except sump shaft x=224..256, y=-544..-480)
    # East dry basin: x = 384..544 (160 wide), y = -640..-384, floor z=0 (except sump shaft x=384..416, y=-544..-480)
    # Sump trench below z=0: x = 224..416, y = -576..-448, bottom floor z=-64
    #   Sump interior: x = 224..416, y = -544..-480, z = -64..0 (capped by solid roof z=-16..0 over middle x=256..384!)
    #   Two 16u destructible floor plugs seal the two vertical shafts at z = -16..0!
    B.append(box(224, -576, HZ_BOT, 416, -448, -64, WALL, PANEL))       # sump floor at z=-64
    B.append(box(224, -576, -64, 416, -544, 0, WALL))                   # sump south wall
    B.append(box(224, -480, -64, 416, -448, 0, WALL))                   # sump north wall
    B.append(box(256, -544, -16, 384, -480, 0, PANEL, FLOOR))           # sump center roof
    # Two horizontal destructible plugs at z = -16..0 sealing the wet shaft (x=224..256) and dry shaft (x=384..416)
    B.append(box(224, -544, -16, 256, -480, 0, HAZARD, TARGET, TARGET))
    B.append(box(384, -544, -16, 416, -480, 0, HAZARD, TARGET, TARGET))
    # West & East basin walls
    add_open_tank_walls(96, -640, 256, -384, 0, 128, t=16, tex=WALL)
    add_open_tank_walls(384, -640, 544, -384, 0, 128, t=16, tex=WALL)
    # Water in west basin: z = 0..96
    B.append(box(96, -640, 0, 256, -384, 96, WATER))
    # Keep the sealed sump cavity hollow in qbsp's FillOutside (hull 1/2 collision).
    ent("info_notnull", 320, -512, -40)
    # Observation deck
    B.append(box(96, -368, 136, 544, -224, 144, TRIM, FLOOR))
    board(
        ["7. U-TUBE / SUMP CONDUIT", "Submerged U-bend (z=-64) with 2 floor plugs.", "Tests gravity-only sump vs connected-level rise."],
        cx, -230, 196, 90, "0.28",
    )


def bay8_floor_drain_obstacles():
    """Shallow pool (z=0..48) over a subterranean chamber (z=-144..-16) with pillar, half-wall, and sealed pocket."""
    cx = 960
    # Matches FLOOR_HOLES[2] = (736, -672, 1184, -352)
    x0, x1, y0, y1 = 736, 1184, -672, -352
    # Lower chamber floor z = -208..-144
    B.append(box(x0, y0, HZ_BOT, x1, y1, -144, WALL, FLOOR))
    # Lower chamber walls (already bounded by main floor slab from -144..0, add inner lining only for dividers)
    # Obstacles inside lower chamber (z = -144..-16):
    #   1. Solid 32x32 pillar in west half (flow must split around it)
    B.append(box(832, -528, -144, 864, -496, -16, TRIM))
    #   2. Half-height divider wall across x = 944..960, z = -144..-80 (water fills west side then overtops!)
    B.append(box(944, y0, -144, 960, y1, -80, PANEL))
    #   3. Thin 16u full-height sealed pocket wall at x = 1072..1088, z = -144..-16 (water must NOT leak into x=1088..1184!)
    B.append(box(1072, y0, -144, 1088, y1, -16, HAZARD))
    # Breakable 16u floor slab separating upper pool from lower chamber (z = -16..0)
    # Leave a dry viewing shaft on the north-west corner (x 736..816, y -432..-352) with stairs down into the cellar?
    # Keep the breakable slab under the entire pool (x 736..1072, y -672..-352) and solid floor over sealed pocket (x 1072..1184)
    B.append(box(x0, y0, -16, 1072, y1, 0, HAZARD, TARGET, TARGET))
    B.append(box(1072, y0, -16, x1, y1, 0, WALL, FLOOR))
    # Upper shallow pool containment walls (x 736..1072, y -672..-352, z 0..64)
    add_open_tank_walls(x0, y0, 1072, y1, 0, 64, t=16, tex=WALL)
    # Water in upper pool: z = 0..48
    B.append(box(x0, y0, 0, 1072, y1, 48, WATER))
    # Lighting inside the subterranean chamber so you can see the pillar, half-wall, and sealed pocket.
    # Also place info_notnull markers in each sealed compartment: qbsp ignores light entities during FillOutside,
    # which otherwise fills the entire lower chamber as CONTENTS_SOLID in collision hulls 1 & 2.
    light(792, -512, -32, 220, "0.8")
    light(1016, -512, -32, 220, "0.8")
    light(1136, -512, -32, 180, "0.8")
    ent("info_notnull", 792, -512, -80)
    ent("info_notnull", 1016, -512, -80)
    ent("info_notnull", 1136, -512, -80)
    # Observation deck
    B.append(box(x0, -336, 136, x1, -224, 144, TRIM, FLOOR))
    board(
        ["8. FLOOR DRAIN + OBSTACLES", "Break z=-16..0 pool floor into cavern (z=-144).", "Tests pillar wrap, half-wall overtop & 16u seal."],
        cx, -230, 196, 90, "0.28",
    )


def build():
    build_shell_and_catwalks()
    build_spawn_and_tools()
    bay1_shared_wall()
    bay2_closed_tunnel()
    bay3_floating_pool()
    bay4_stepped_terraces()
    bay5_split_fork()
    bay6_multi_height_wall()
    bay7_utube_conduit()
    bay8_floor_drain_obstacles()


def write(path):
    with open(path, "w", newline="\n") as f:
        f.write(
            "// Game: Quake VR\n// Format: Valve\n"
            "// Written by Misc/quakevr/make_vrliquidtest_map.py: edit that, not this.\n"
            "// entity 0\n{\n"
            '"classname" "worldspawn"\n'
            '"mapversion" "220"\n'
            '"wad" "quakevr/wads/quakevr_dev.wad"\n'
            '"_tb_mod" "hipnotic;rogue;quakevr"\n'
            '"message" "Liquid Propagation Lab"\n'
            '"worldtype" "2"\n'
            '"light" "65"\n'
            '"_vr_debris" "0"\n'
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
        [os.path.join(tools, "light.exe"), "-nolog", "-nopercent", "-extra4", "-lit", bsp],
    ):
        result = subprocess.run(cmd, capture_output=True, text=True)
        lines = (result.stdout + result.stderr).splitlines()
        warnings = [l for l in lines if "WARNING" in l.upper() or "ERROR" in l.upper() or "LEAK" in l.upper()]
        print(f"{os.path.basename(cmd[0])}: exit {result.returncode}" + "".join("\n  " + w for w in warnings[:12]))
        if result.returncode:
            sys.exit(1)
    for ext in (".bsp", ".lit"):
        shutil.copyfile(os.path.join(work, NAME + ext), os.path.join(os.path.dirname(OUT), NAME + ext))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--compile", action="store_true")
    parser.add_argument("--tools", default=DEFAULT_TOOLS)
    parser.add_argument("--work", default=os.path.join(ROOT, "scratch", NAME + "_build"))
    args = parser.parse_args()
    build()
    write(OUT)
    print(f"wrote {OUT}: {len(B)} brushes, {len(E)} entities")
    if args.compile:
        compile_map(args.tools, args.work)


if __name__ == "__main__":
    main()
