#!/usr/bin/env python3
# make_agarmor.py -- the skins of the armour plates, armed humanoids' and the player's alike (Quake/vr/vr_agarmor.cpp;
# archive/ROUND22.md, "Armour for armed humanoids, P0"; archive/ROUND24.md, "The armour's look"): quakevr/progs/vragarmor.mdl, a
# placeholder quad carrying nine skins in the game's palette, type - 1 + 3 x wear (0 green, 1 yellow, 2 red; wear 0 whole, 1 dented and
# scratched, 2 battered, chipped and scorched), a broken plate's debris the same; and vragarmor.mdl_0_norm.png, the relief (rivets,
# pits, scratches, the plates' edges; heights in its alpha) of them all. In the palette, each texel its own colour: vr_retro has nothing
# to pull or dither (its ordered dither's checker on a full-colour skin's in-between colours), the grain the paint's own.
#
# All painted here from nothing but noise and shapes. The plates' shapes are not made here: the engine cuts them from
# the wearer's own body when it loads "<model>#armor" (vr_agarmor.cpp platesOf) and maps each onto one TILE of this atlas.
# The atlas's layout is shared with vr_agarmor.cpp: keep both alike.
#
#   plates  (0, 0)-(160, 128): TILES_X x TILES_Y tiles, one plate each: the bevel on the tile's outer BEVEL share, the
#            top of the tile the plate's top (the end under the plate above); the hero plates' (WIDE) tiles two of a row each
#   helmet  (160, 0)-(256, 64): the helmet's walls (vr_agarmor.cpp `helmetOf`: the Ranger's helmet), mirrored left
#            and right: a from the front's middle (0) round the side to the back's (1), b down its rows; the columns'
#            and rows' places are HELM_U and HELM_V (vr_agarmor.cpp's helmU and helmV: keep them alike)
#   cap     (160, 64)-(192, 96): the helmet's flat top seen from above, the front at +a
#   lining  (192, 64)-(224, 96): the helmet's open edges (round the face, under the guards): b 0 outer .. 1 inner
#   joint   (224, 64)-(256, 96): an elbow's or a knee's sleeve (vr_agarmor.cpp `sleeveOf`): leather bellows, a round it, b down
#            to the joint
#   inner   (160, 96)-(208, 128): the padding inside (dark leather)
#   rim     (208, 96)-(256, 128): the plates' sides, down into the gaps: b 0 the outer edge .. 1 the inner (grime)
# (Texels of the 256 x 128 skin; the full-colour skins and relief are SCALE times that.)
#
# Usage: py -3.13 Misc/quakevr/make_agarmor.py [output progs folder]   (deterministic: the same bytes every run; needs numpy)

import os
import struct
import sys
import zlib

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import genguard  # noqa: E402
import mdlgen  # noqa: E402
from mdlpolish import palette  # noqa: E402

SKIN_W, SKIN_H = 256, 128
SCALE = 2
W, H = SKIN_W * SCALE, SKIN_H * SCALE
REGIONS = {
    "whole": (0, 0, 256, 128),  # (the placeholder's quad: every texel in its one island, for the relief's parallax)
}
BLOCKS = {
    "plates": (0, 0, 160, 128),
    "helmet": (160, 0, 256, 64),
    "cap": (160, 64, 192, 96),
    "lining": (192, 64, 224, 96),
    "joint": (224, 64, 256, 96),
    "inner": (160, 96, 208, 128),
    "rim": (208, 96, 256, 128),
}
TILES_X, TILES_Y = 5, 6  # (vr_agarmor.cpp plateTilesX, plateTilesY)
BEVEL = 0.12             # (vr_agarmor.cpp plateBevelUv)
# What each tier's skin may use of the palette: its own family, so a shade or a stain never turns another colour.
GREYS, BROWNS = list(range(0, 13)), list(range(16, 23))  # (no white; the dark browns: rust, grime, leather)
OLIVES = list(range(49, 60))  # (the palette's olive row, its darks: with the sage row an olive drab)
MAROONS = list(range(150, 158))  # (the pink row's dark end: with the pure reds and the red-browns a deep brick, held back)
TIER_COLOURS = {1: list(range(176, 192)) + OLIVES + GREYS + BROWNS, 2: list(range(16, 32)) + list(range(201, 208)) + GREYS, 3: list(range(64, 80)) + list(range(96, 104)) + MAROONS[-3:] + GREYS + BROWNS}

# The paint, full colour (armourstyle, archive/ROUND26.md: his "after": muted, darker, dirty, still three types at a glance). A dull
# painted metal: a military olive drab (the sage and olive rows' texels side by side), a mustard ochre (the tan row's top and
# the yellow row's darks), a deep brick red (the pure reds' darks and the red-browns), and still three hues told apart in the
# dark (vr_agarmor_look_check's hue distance). sRGB, 0..255. Each tier stays near its own rows of Quake's palette.
PAINT = {1: (70, 88, 50), 2: (138, 108, 38), 3: (114, 26, 26)}
PAIR_SPREAD = {1: 0.2, 2: 1.0, 3: 1.0}  # (to_palette: green's pairs may be far apart: the sage and olive rows' texels together its olive drab)
DARK_STEEL = (60, 56, 50)  # the metal under chipped paint at the edges: dull, never a bright line
RUST = {1: (62, 56, 34), 2: (100, 72, 28), 3: (80, 30, 24)}  # (each near its own hue: an accent, and no tier's plates turn another's colour)
GRIME = (26, 22, 18)
RUST_SHARE = {1: 0.42, 2: 0.5, 3: 0.5}  # how far a patch of rust goes over the paint
# Blood and dirt specks, the bare grunt's own skin's reds and browns (Quake's dark reds and brown row): dried blood, wet blood, mud.
SPECK = ((46, 8, 4), (66, 10, 6), (50, 38, 22))
SPECK_COLOURS = list(range(64, 72)) + list(range(16, 23))
LEATHER_DARK = (46, 40, 26)
LEATHER_BROWN = (62, 42, 26)

# The plates' look (archive/ROUND24.md, "Armour look: fewer, bigger plates"; his mockup, 2026-11-08): bright faces in the tier's paint, a
# darker trim round each plate's sides and lower edge (gold-brown on yellow), rivets at the corners alone, a near-black under-layer
# at each tile's top (the gap under the row above, so the rows read as separate pieces), and the tiles' kinds, which vr_agarmor.cpp
# puts by place (its tile* constants: keep both alike): plain ones (by chance), the chest's panel (its recess on the tile's u = 0
# side: the seam's), the belly's ribs (likewise), the cuffs' and shins' vents, the emblem, the elbows' and knees' cop.
TILE_PANEL, TILE_PANELS, TILE_VENT, TILE_VENTS, TILE_RIB, TILE_RIBS, TILE_EMBLEM, TILE_COP = 20, 3, 23, 3, 26, 2, 28, 29
# The hero plates' wide tiles (archive/ROUND24.md, "Armour look: hero plates"; vr_agarmor.cpp tileWide*, heroSpan): WIDE_SPAN tiles of a row
# each, named by the first: the breastplate (a recessed panel in its middle, on the cuirass's seam), a plain one (a pauldron's: a small
# recessed window), the emblem's, a cop's (a boss across it). The rest of tiles 0-19 plain (vr_agarmor.cpp plainTiles).
TILE_WIDE_BREAST, TILE_WIDE_PLAIN, TILE_WIDE_EMBLEM, TILE_WIDE_COP = 10, 12, 15, 17
WIDE_SPAN = 2
WIDE = (TILE_WIDE_BREAST, TILE_WIDE_PLAIN, TILE_WIDE_EMBLEM, TILE_WIDE_COP)
WIDE_HIGH = 0.4  # a pauldron's big plate's height over its width (three of six columns round the upper arm): the emblem round on it
UNDER_V = 0.15            # the under-layer's share of a tile's top
UNDER = (30, 25, 18)      # (not the armour's paint: the same under every tier)
TRIM_DARK = 0.55          # the trim: the paint this much darker ...
TRIM_TINT = {1: 0.1, 2: 0.3, 3: 0.15}  # ... and this much towards TRIM_BROWN
TRIM_BROWN = (92, 64, 26)
TRIM_SHARE = 0.85         # the trim's strength over the paint (0: none)
TRIM_REACH = 1.15         # the trim's width, of BEVEL (past the bevel onto the face)
# An elite's plates (archive/ROUND26.md, "elite2"; his ask 2026-11-28: a gold trim, the tier's colour still clearly read): skins 9..17, the
# same nine with the trim a bright gold instead of the darker paint (the faces untouched: the tier's colour), its texels quantised
# with the gold rows too (Quake's tan-gold and yellow rows' lighter half). vr_agarmor.cpp relink draws them on an elite (vr_elite_trim).
ELITE_TRIM = (250, 200, 84)
ELITE_TRIM_SHARE = 1.0
ELITE_GOLDS = list(range(96, 108)) + list(range(192, 202))
# The emblem: a rune (a ring, a stem and two arms raised; our own, not id's logo), dark red on green and yellow, near black on red. Its
# texels quantised with the reds too (to_palette): no tier's own rows have a red.
EMBLEM = {1: (118, 20, 14), 2: (124, 18, 12), 3: (30, 22, 16)}
EMBLEM_REDS = list(range(68, 80)) + list(range(98, 104))

# The helmet's columns (the front's middle, the front chamfer's ends, the back chamfer's ends, the back's middle) and
# rows (the top's edge, below its chamfer, the bucket's brow, the ledge under it, the cheekbones, the jaw and nape).
HELM_U = [0.0, 0.16, 0.3, 0.7, 0.84, 1.0]
HELM_V = [0.0, 0.08, 0.38, 0.46, 0.7, 1.0]


def noise_grid(w, h, cell, seed):
    """Smooth value noise, 0..1, `cell` texels a lattice step."""
    rng = np.random.RandomState(seed)
    gw, gh = w // cell + 2, h // cell + 2
    grid = rng.random_sample((gh, gw))
    y, x = np.mgrid[0:h, 0:w]
    fx, fy = x / cell, y / cell
    ix, iy = fx.astype(int), fy.astype(int)
    tx, ty = fx - ix, fy - iy
    tx = tx * tx * (3 - 2 * tx)
    ty = ty * ty * (3 - 2 * ty)
    a = grid[iy, ix] * (1 - tx) + grid[iy, ix + 1] * tx
    b = grid[iy + 1, ix] * (1 - tx) + grid[iy + 1, ix + 1] * tx
    return a * (1 - ty) + b * ty


def fractal(w, h, cell, seed, octaves=3):
    out = np.zeros((h, w))
    amp, total = 1.0, 0.0
    for o in range(octaves):
        out += amp * noise_grid(w, h, max(1, cell >> o), seed + o * 17)
        total += amp
        amp *= 0.5
    return out / total


def white(w, h, seed):
    return np.random.RandomState(seed).random_sample((h, w))


def smooth(e0, e1, x):
    t = np.clip((x - e0) / (e1 - e0), 0.0, 1.0)
    return t * t * (3 - 2 * t)


def mix(a, b, t):
    """a to b by t (h x w), a and b h x w x 3 or colours."""
    t = t[..., None]
    return a * (1 - t) + np.asarray(b, dtype=float) * t


class Layers:
    """The atlas being painted, as full-colour paint's shares and shading, then its height."""

    def __init__(self):
        # Shared by the tiers: where the wear is, so a tier's upgrade keeps its plates' marks.
        self.fine = white(W, H, 11)
        self.mottle = fractal(W, H, 32, 21)
        self.blotch = fractal(W, H, 20, 31)
        self.grain = fractal(W, H, 4, 41, 2)
        self.rustmask = fractal(W, H, 16, 51)
        self.pits = 0.6 * noise_grid(W, H, 3, 61) + 0.4 * white(W, H, 62)
        self.scratch = self.scratches(71)
        # (armourstyle) The grime's grit at the texel's own scale, its darker blotches, the chips' shapes along the edges, the specks.
        self.grit = 0.55 * white(W, H, 81) + 0.45 * noise_grid(W, H, 2, 82)
        self.smudge = fractal(W, H, 6, 91, 3)
        self.chips = 0.6 * fractal(W, H, 5, 111, 2) + 0.4 * white(W, H, 112)
        self.speck, self.speck_kind = self.specks(121)
        self.bev = np.zeros((H, W))      # the bevels' light: + a lighter line along a plate's edge, - its underside
        # What each texel is: 0 paint's share of the base (shade), rust, steel, grime, and its height.
        self.shade = np.ones((H, W))
        self.edge = np.zeros((H, W))     # the worn metal's reach, before its noise
        self.rust = np.zeros((H, W))     # rust's reach, before its noise
        self.grime = np.zeros((H, W))
        self.rivet = np.zeros((H, W))    # a rivet's dome (0..1)
        self.height = np.ones((H, W))
        self.tone = np.ones((H, W, 3))   # a plate's own tone
        self.nopaint = np.zeros((H, W))  # leather: not armour's paint
        self.leather = np.zeros((H, W, 3))
        self.trim = np.zeros((H, W))     # the plates' darker trim
        self.vent = np.zeros((H, W))     # vents' and grooves' dark insides
        self.emblem = np.zeros((H, W))   # the emblem's paint

    @staticmethod
    def scratches(seed):
        """Thin bright lines, a handful of slants."""
        rng = np.random.RandomState(seed)
        out = np.zeros((H, W))
        for _ in range(110):
            x, y = rng.randint(0, W), rng.randint(0, H)
            ang = rng.uniform(0.0, np.pi)
            n = rng.randint(6, 22)
            amp = rng.uniform(0.4, 1.0)
            for k in range(n):
                px, py = int(x + np.cos(ang) * k) % W, int(y + np.sin(ang) * k) % H
                out[py, px] = max(out[py, px], amp)
        return out

    @staticmethod
    def specks(seed):
        """Blood and dirt spattered in clusters: (each texel's share, its kind: 0 dried blood, 1 wet blood, 2 mud)."""
        rng = np.random.RandomState(seed)
        share = np.zeros((H, W))
        kind = np.zeros((H, W), dtype=np.int8)
        for _ in range(45):
            cx, cy = rng.uniform(0, W), rng.uniform(0, H)
            k = rng.choice(3, p=(0.45, 0.2, 0.35))
            for _ in range(rng.randint(3, 14)):
                x, y = cx + rng.normal(0.0, 7.0), cy + rng.normal(0.0, 5.0)
                r = rng.uniform(0.9, 2.3)
                x0, x1 = max(0, int(x - r)), min(W, int(x + r) + 2)
                y0, y1 = max(0, int(y - r)), min(H, int(y + r) + 2)
                if x0 >= x1 or y0 >= y1:
                    continue
                ys, xs = np.mgrid[y0:y1, x0:x1]
                m = np.clip(1.6 - np.hypot(xs + 0.5 - x, ys + 0.5 - y) / r, 0.0, 1.0)
                hit = m > share[y0:y1, x0:x1]
                share[y0:y1, x0:x1] = np.where(hit, m, share[y0:y1, x0:x1])
                kind[y0:y1, x0:x1] = np.where(hit, k, kind[y0:y1, x0:x1])
        return share, kind


def box_of(block):
    s0, t0, s1, t1 = BLOCKS[block]
    return s0 * SCALE, t0 * SCALE, s1 * SCALE, t1 * SCALE


def paint_rivet(lay, cx, cy, r):
    """A dome at (cx, cy) in the atlas's full-size texels."""
    x0, x1 = int(cx - r - 1), int(cx + r + 2)
    y0, y1 = int(cy - r - 1), int(cy + r + 2)
    for y in range(max(0, y0), min(H, y1)):
        for x in range(max(0, x0), min(W, x1)):
            d = np.hypot(x + 0.5 - cx, y + 0.5 - cy) / r
            if d < 1.0:
                lay.rivet[y, x] = max(lay.rivet[y, x], np.sqrt(1.0 - d * d))
            elif d < 1.5:
                lay.grime[y, x] = max(lay.grime[y, x], 0.45 * (1.5 - d) * 2.0)  # the dirt round it


def seg_dist(u, v, a, b):
    """Distance from (u, v) to the segment a-b (tile units)."""
    ax, ay = a
    bx, by = b
    dx, dy = bx - ax, by - ay
    t = np.clip(((u - ax) * dx + (v - ay) * dy) / max(dx * dx + dy * dy, 1e-9), 0.0, 1.0)
    return np.hypot(u - ax - t * dx, v - ay - t * dy)


def band(x, lo, hi):
    """1 for lo <= x < hi (crisp: the skin's chunky, Quake-sized texels)."""
    return ((x >= lo) & (x < hi)).astype(float)


def recess(lay, ys, xs, u, v, u1, v0, v1, floor):
    """A recessed panel from the tile's u = 0 side (the seam's: vr_agarmor.cpp flips the tile so the two plates either side of it make
    one panel) to u1, v0..v1: its floor darker, a shadow under its top edge and inside its far side, its lower lip lit; the trim and
    the worn edge off it. Returns its mask."""
    m = band(u, -1.0, u1) * band(v, v0, v1)
    lay.shade[ys, xs] *= 1.0 - (1.0 - floor) * m
    lay.shade[ys, xs] *= 1.0 - 0.4 * m * band(v, v0, v0 + 0.07) - 0.25 * m * band(u, u1 - 0.05, u1)
    lay.shade[ys, xs] *= 1.0 + 0.3 * band(v, v1, v1 + 0.05) * band(u, -1.0, u1 + 0.03)
    lay.trim[ys, xs] *= 1.0 - m
    lay.edge[ys, xs] *= 1.0 - m
    lay.height[ys, xs] -= 0.45 * m
    return m


def recess_box(lay, ys, xs, u, v, u0, u1, v0, v1, floor):
    """A recessed panel u0..u1, v0..v1 inside a tile (a hero plate's: its middle): its floor darker, a shadow under its top edge and
    inside its left side, its lower lip and right side lit; the trim and the worn edge off it. Returns its mask."""
    m = band(u, u0, u1) * band(v, v0, v1)
    lay.shade[ys, xs] *= 1.0 - (1.0 - floor) * m
    lay.shade[ys, xs] *= 1.0 - 0.4 * m * band(v, v0, v0 + 0.07) - 0.25 * m * band(u, u0, u0 + 0.05)
    lay.shade[ys, xs] *= 1.0 + 0.3 * band(v, v1, v1 + 0.05) * band(u, u0 - 0.03, u1 + 0.03) + 0.2 * band(u, u1, u1 + 0.04) * band(v, v0, v1)
    lay.trim[ys, xs] *= 1.0 - m
    lay.edge[ys, xs] *= 1.0 - m
    lay.height[ys, xs] -= 0.45 * m
    return m


def paint_tiles(lay):
    """One plate a tile: its own tone, a bright face with a shadow under the lip above and the dark under-layer at its very top, the
    darker trim round its sides and lower edge with the worn metal on its bevel, dirt in its corners, rivets at its corners, its
    rust where the wet gets in; then its kind's detail (TILE_*)."""
    x0, y0, x1, y1 = box_of("plates")
    tw, th = (x1 - x0) / TILES_X, (y1 - y0) / TILES_Y
    rng = np.random.RandomState(101)
    for ty in range(TILES_Y):
        for tx in range(TILES_X):
            tile = ty * TILES_X + tx
            # (each tile's chances drawn in the same order whatever it is: a wide tile's second half draws its own and is skipped,
            # so the other tiles stay as they were)
            tone = rng.uniform(0.93, 1.05)
            warm = rng.uniform(-0.012, 0.012)
            dx, dy = rng.uniform(0.25, 0.75), rng.uniform(0.3, 0.8)
            dr = rng.uniform(0.1, 0.22)
            dent = rng.uniform(0.2, 1.0)
            patch = rng.uniform() < 0.4
            px, py, pr = (rng.uniform(0.2, 0.8), rng.uniform(0.3, 0.85), rng.uniform(0.12, 0.22)) if patch else (0.0, 0.0, 1.0)
            if tile - 1 in WIDE:
                continue
            # (u across the tile in a plain tile's widths: 0 .. span; a wide tile's bevel, trim and rivets the size of a plain one's)
            span = WIDE_SPAN if tile in WIDE else 1
            ax, ay = x0 + tx * tw, y0 + ty * th
            xs, ys = np.meshgrid(np.arange(int(ax), int(ax + tw * span)), np.arange(int(ay), int(ay + th)))
            u, v = (xs + 0.5 - ax) / tw, (ys + 0.5 - ay) / th
            e = np.minimum(np.minimum(u, span - u), np.minimum(v, 1 - v))  # 0 the tile's edge
            side = np.minimum(np.minimum(u, span - u), 1 - v)              # (its sides and lower edge: its top's under the row above)
            # The plate's own tone: a little darker or lighter, warmer or cooler.
            lay.tone[ys, xs] = (tone * (1 + warm), tone, tone * (1 - warm))
            # A bright face, lighter to its lower lip; the shadow of the lip above just under the under-layer.
            # (armourstyle: the row above's overlap baked deeper and longer, so the plates read as thick metal laid over each other)
            lay.shade[ys, xs] = 1.0 + 0.1 * v - 0.55 * smooth(UNDER_V + 0.34, UNDER_V, v)
            corner = np.minimum(np.minimum(np.hypot(u, v), np.hypot(span - u, v)), np.minimum(np.hypot(u, 1 - v), np.hypot(span - u, 1 - v)))
            lay.shade[ys, xs] *= 1.0 - 0.3 * smooth(0.26, 0.05, corner)
            # The bevel's light (armourstyle): a slightly lighter line where the face turns into it, its underside (the lower edge's,
            # over the next row) darker, its sides a little; no bright rim line.
            lay.bev[ys, xs] = (0.1 * band(side, BEVEL * 0.95, BEVEL * 1.3) - 0.38 * smooth(BEVEL * 0.95, BEVEL * 0.1, 1 - v)
                               - 0.14 * smooth(BEVEL * 0.95, BEVEL * 0.1, np.minimum(u, span - u)))
            # A dent or a crease, its own for each plate.
            dd = smooth(1.0, 0.0, np.hypot(u - dx * span, v - dy) / dr)
            lay.height[ys, xs] -= 0.35 * dd * dent
            # The bevel's worn metal; the trim over the bevel and a little way onto the face, and a thin line of it under the
            # under-layer (the face's top edge).
            lay.edge[ys, xs] = smooth(BEVEL * 1.0, BEVEL * 0.45, side)
            lay.trim[ys, xs] = np.maximum(smooth(BEVEL * TRIM_REACH, BEVEL * (TRIM_REACH - 0.25), side), band(v, UNDER_V, UNDER_V + 0.05))
            # The dirt: near its edges inside the bevel, in its corners, under the lip above.
            lay.grime[ys, xs] = np.maximum(lay.grime[ys, xs], 0.36 * smooth(BEVEL * 2.4, BEVEL * 1.1, e) * (e > BEVEL * 0.7))
            lay.grime[ys, xs] = np.maximum(lay.grime[ys, xs], 0.42 * smooth(0.36, 0.08, corner))
            lay.grime[ys, xs] = np.maximum(lay.grime[ys, xs], 0.5 * smooth(UNDER_V + 0.14, UNDER_V, v))
            # The rust's reach: along its edges, a low corner; a patch on some plates.
            r = 0.55 * smooth(BEVEL * 2.8, BEVEL * 0.8, e) + 0.5 * smooth(0.5, 0.15, np.hypot(1 - v, np.minimum(u, span - u)))
            if patch:
                r = r + 0.9 * smooth(1.0, 0.2, np.hypot(u - px * span, v - py) / pr)
            lay.rust[ys, xs] = r
            # The bevel's height: down to the tile's edge (the geometry's bevel a little further).
            lay.height[ys, xs] -= 0.5 * smooth(BEVEL * 1.5, BEVEL * 0.4, e)
            # The under-layer: near black, not the paint (the gap under the row above: the rows read as separate plates).
            under = smooth(UNDER_V + 0.015, UNDER_V - 0.015, v)
            lay.nopaint[ys, xs] = np.maximum(lay.nopaint[ys, xs], under)
            lay.leather[ys, xs] = np.asarray(UNDER, dtype=float)[None, None] * (0.8 + 0.4 * lay.grain[ys, xs])[..., None]
            lay.height[ys, xs] -= 0.6 * under
            # Rivets: at its corners alone (not on a recess's seam side).
            seam = TILE_PANEL <= tile < TILE_PANEL + TILE_PANELS or TILE_RIB <= tile < TILE_RIB + TILE_RIBS
            spots = [(span - 0.16, UNDER_V + 0.09), (span - 0.16, 0.84)] + ([] if seam else [(0.16, UNDER_V + 0.09), (0.16, 0.84)])
            mid = span * 0.5
            # The kind's detail.
            if tile == TILE_WIDE_BREAST:
                # The breastplate: a recessed panel in its middle (on the cuirass's seam: the plate's crease runs down it), a slot
                # across its top, two rivets at its lower corners.
                recess_box(lay, ys, xs, u, v, mid - 0.46, mid + 0.46, 0.3, 0.82, 0.68)
                lay.vent[ys, xs] = np.maximum(lay.vent[ys, xs], band(u, mid - 0.3, mid + 0.3) * band(v, 0.4, 0.46))
                lay.shade[ys, xs] *= 1.0 + 0.3 * band(u, mid - 0.3, mid + 0.3) * band(v, 0.46, 0.5)
                spots += [(mid - 0.34, 0.72), (mid + 0.34, 0.72)]
            elif tile == TILE_WIDE_PLAIN:
                # A pauldron's big plate: a small recessed window in its middle, two bars across it.
                recess_box(lay, ys, xs, u, v, mid - 0.24, mid + 0.24, 0.38, 0.8, 0.66)
                for gv in (0.52, 0.66):
                    lay.vent[ys, xs] = np.maximum(lay.vent[ys, xs], band(u, mid - 0.16, mid + 0.16) * band(v, gv - 0.03, gv + 0.01))
                    lay.shade[ys, xs] *= 1.0 + 0.35 * band(u, mid - 0.16, mid + 0.16) * band(v, gv + 0.01, gv + 0.05)
            elif tile == TILE_WIDE_EMBLEM:
                # The emblem on a pauldron's big plate: bigger than a plate's own, round on a plate WIDE_HIGH times as tall as wide.
                cu, cv, rv = mid, 0.58, 0.3
                ru = rv * span * WIDE_HIGH
                ring = np.abs(np.hypot((u - cu) / ru, (v - cv) / rv) - 1.0) * rv
                d = np.minimum(ring, seg_dist(u, v, (cu, cv - rv * 0.8), (cu, cv + rv * 0.85)))
                d = np.minimum(d, seg_dist(u, v, (cu, cv), (cu - ru * 0.55, cv - rv * 0.6)))
                d = np.minimum(d, seg_dist(u, v, (cu, cv), (cu + ru * 0.55, cv - rv * 0.6)))
                glyph = smooth(0.06, 0.04, d)
                lay.emblem[ys, xs] = glyph * np.clip(0.55 + 1.2 * (lay.blotch[ys, xs] - 0.3), 0.35, 1.0)
            elif tile == TILE_WIDE_COP:
                # A cop over the elbow's or the knee's point: a raised boss across its middle (lit on its left, its right in shade, its
                # edges lit above and dark below), a big rivet on it.
                b0, b1 = 0.3, span - 0.3
                m = band(u, b0, b1) * band(v, 0.3, 0.84)
                lay.shade[ys, xs] *= 1.0 + m * (0.14 - 0.3 * smooth(mid - 0.08, mid + 0.08, u))
                lay.shade[ys, xs] *= 1.0 + 0.3 * band(u, b0, b1) * band(v, 0.27, 0.3) - 0.35 * band(u, b0, b1) * band(v, 0.84, 0.88)
                lay.trim[ys, xs] = np.maximum(lay.trim[ys, xs], 0.8 * (band(u, b0 - 0.03, b0) + band(u, b1, b1 + 0.03)) * band(v, 0.27, 0.88))
                lay.height[ys, xs] += 0.4 * m
                spots += [(mid, 0.57)]
            elif TILE_PANEL <= tile < TILE_PANEL + TILE_PANELS:
                k = tile - TILE_PANEL
                u1, v0, v1 = (0.62, 0.66, 0.56)[k], (0.3, 0.34, 0.28)[k], (0.8, 0.78, 0.84)[k]
                recess(lay, ys, xs, u, v, u1, v0, v1, 0.68)
                if k == 1:  # (a slot across it)
                    lay.vent[ys, xs] = np.maximum(lay.vent[ys, xs], band(u, -1.0, u1 - 0.14) * band(v, 0.52, 0.58))
                if k == 2:  # (two rivets inside it)
                    spots += [(u1 - 0.1, v0 + 0.12), (u1 - 0.1, v1 - 0.1)]
            elif TILE_RIB <= tile < TILE_RIB + TILE_RIBS:
                k = tile - TILE_RIB
                v0, v1 = 0.24, 0.88
                m = recess(lay, ys, xs, u, v, 0.72, v0, v1, 0.7)
                n = (3, 4)[k]
                for g in range(n):
                    gv = v0 + (v1 - v0) * (g + 0.7) / (n + 0.4)
                    lay.vent[ys, xs] = np.maximum(lay.vent[ys, xs], m * band(v, gv - 0.035, gv + 0.01))
                    lay.shade[ys, xs] *= 1.0 + 0.35 * m * band(v, gv + 0.01, gv + 0.05)
            elif TILE_VENT <= tile < TILE_VENT + TILE_VENTS:
                k = tile - TILE_VENT
                n = (3, 3, 4)[k]
                v0, v1 = (0.36, 0.4, 0.38)[k], (0.78, 0.74, 0.76)[k]
                for g in range(n):
                    cu = 0.5 + (g - (n - 1) * 0.5) * 0.15
                    slot = band(u, cu - 0.04, cu + 0.04) * band(v, v0, v1)
                    lay.vent[ys, xs] = np.maximum(lay.vent[ys, xs], slot)
                    lay.shade[ys, xs] *= 1.0 + 0.35 * band(u, cu - 0.05, cu + 0.05) * band(v, v1, v1 + 0.05)
                    lay.height[ys, xs] -= 0.7 * slot
            elif tile == TILE_EMBLEM:
                # (the plate's taller than its tile's 3 : 2: the ring an ellipse here, round on the plate)
                cu, cv, ru, rv = 0.5, 0.57, 0.3, 0.26
                ring = np.abs(np.hypot((u - cu) / ru, (v - cv) / rv) - 1.0) * rv
                d = np.minimum(ring, seg_dist(u, v, (cu, cv - rv * 0.8), (cu, cv + rv * 0.85)))
                d = np.minimum(d, seg_dist(u, v, (cu, cv), (cu - ru * 0.55, cv - rv * 0.6)))
                d = np.minimum(d, seg_dist(u, v, (cu, cv), (cu + ru * 0.55, cv - rv * 0.6)))
                glyph = smooth(0.056, 0.036, d)
                # (worn: patches of it scuffed thin, as the mockup's)
                lay.emblem[ys, xs] = glyph * np.clip(0.55 + 1.2 * (lay.blotch[ys, xs] - 0.3), 0.35, 1.0)
            elif tile == TILE_COP:
                # A raised boss down its middle: lit on its left, its right in shade, its edges lit above and dark below; a big rivet.
                m = band(u, 0.24, 0.76) * band(v, 0.3, 0.84)
                lay.shade[ys, xs] *= 1.0 + m * (0.14 - 0.3 * smooth(0.46, 0.54, u))
                lay.shade[ys, xs] *= 1.0 + 0.3 * band(u, 0.24, 0.76) * band(v, 0.27, 0.3) - 0.35 * band(u, 0.24, 0.76) * band(v, 0.84, 0.88)
                lay.trim[ys, xs] = np.maximum(lay.trim[ys, xs], 0.8 * (band(u, 0.21, 0.24) + band(u, 0.76, 0.79)) * band(v, 0.27, 0.88))
                lay.height[ys, xs] += 0.4 * m
                spots += [(0.5, 0.57)]
            for su, sv in spots:
                big = (tile == TILE_COP and su == 0.5) or (tile == TILE_WIDE_COP and su == mid)
                paint_rivet(lay, ax + su * tw, ay + sv * th, 3.6 if tile == TILE_WIDE_COP and big else 3.2 if big else 2.4)


def helmet_shade(a, b):
    """The walls' shade: a flat-faced bucket over the crown (its top chamfer lit, its lower edge a lit lip over a dark
    ledge), the cheek guards under it (lit edges at the face and the jaw, three slanted vents low on the side). As before; the
    full-colour paint and its wear over it."""
    U, V = HELM_U, HELM_V
    du, dv = 1.0 / 96.0, 1.0 / 64.0
    facet = [0.06, 0.02, -0.02, -0.08, -0.12][min(4, sum(1 for x in U[1:-1] if a >= x))]
    if b < V[1]:
        shade = 0.88 + facet
        if b > V[1] - 1.5 * dv:
            shade = 1.0
    elif b < V[2]:
        shade = 0.62 + facet + 0.1 * (V[2] - b) / (V[2] - V[1])
        if b < V[1] + 1.2 * dv:
            shade = 0.45
        if b > V[2] - 2.2 * dv:
            shade = 0.95 if b > V[2] - 1.2 * dv else 0.8
    elif b < V[3]:
        shade = 0.12
    else:
        shade = 0.52 + facet - 0.12 * (b - V[3]) / (1.0 - V[3])
        if b < V[3] + 1.5 * dv:
            shade = 0.2
        if b > 1.0 - 1.6 * dv:
            shade = 0.85
        elif b > 1.0 - 2.8 * dv:
            shade = 0.3
        if U[1] <= a < U[1] + 1.3 * du:
            shade = 0.9
        x, y = (a - 0.33) / 0.17, (b - 0.74) / 0.2
        if 0.0 <= x <= 1.0 and 0.0 <= y <= 1.0:
            k = (x * 3.0 + y * 1.2) % 1.0
            band = int(x * 3.0 + y * 1.2)
            if band < 3 and 0.12 < y < 0.92:
                if k < 0.42:
                    shade = 0.02
                elif k < 0.6:
                    shade = 0.85
    if b >= V[1] + 1.2 * dv and not (V[2] - 2.2 * dv < b < V[3] + 1.5 * dv) and b < 1.0 - 2.8 * dv:
        for x in U[1:-1]:
            if abs(a - x) < 0.6 * du and not (x == U[1] and b > V[3]):
                shade = max(shade, 0.78 + facet)
    return shade


def paint_helmet(lay):
    x0, y0, x1, y1 = box_of("helmet")
    for y in range(y0, y1):
        for x in range(x0, x1):
            a, b = (x + 0.5 - x0) / (x1 - x0), (y + 0.5 - y0) / (y1 - y0)
            s = helmet_shade(a, b)
            lay.shade[y, x] = 0.3 + 0.95 * s
            lay.height[y, x] = 0.55 + 0.45 * min(1.0, s * 1.3)
            lay.edge[y, x] = 0.65 if s >= 0.78 else 0.0                  # the lit edges, worn
            lay.grime[y, x] = 0.5 if s < 0.25 else 0.0                   # the ledge's and the vents' dirt
    lay.rust[y0:y1, x0:x1] = 0.28
    # The brow band's rivets, and down the guards.
    for k in range(5):
        ax = x0 + (0.06 + 0.2 * k) * (x1 - x0)
        paint_rivet(lay, ax, y0 + 0.3 * (y1 - y0), 1.7)
        paint_rivet(lay, ax, y0 + 0.62 * (y1 - y0), 1.7)
    # The flat top, a dent; the side block, a frame round a slot.
    x0, y0, x1, y1 = box_of("cap")
    ys, xs = np.mgrid[y0:y1, x0:x1]
    aa, bb = (xs + 0.5 - x0) / (x1 - x0) * 2 - 1, (ys + 0.5 - y0) / (y1 - y0) * 2 - 1
    lay.shade[ys, xs] = 1.0 + 0.1 * aa - 0.1 * np.hypot(aa, bb)
    dent = smooth(0.2, 0.0, np.hypot(aa + 0.3, bb - 0.25))
    lay.height[ys, xs] -= 0.4 * dent
    lay.rust[ys, xs] = 0.3


def paint_leather_and_gaps(lay):
    # The padding inside: dark leather, quilted.
    x0, y0, x1, y1 = box_of("inner")
    ys, xs = np.mgrid[y0:y1, x0:x1]
    aa = (xs + 0.5 - x0) / (x1 - x0)
    quilt = np.sin(np.pi * ((aa * 6.0) % 1.0))
    lay.nopaint[ys, xs] = 1.0
    lay.leather[ys, xs] = np.asarray(LEATHER_DARK, dtype=float)[None, None] * (0.55 + 0.4 * quilt)[..., None] * (0.8 + 0.4 * lay.grain[ys, xs])[..., None]
    lay.height[ys, xs] = 0.7 + 0.3 * quilt
    # An elbow's or a knee's sleeve: dark leather bellows, folds round the joint (lit on their tops, near black in their creases),
    # stitched along each fold: not a plate, the joint plain to see.
    x0, y0, x1, y1 = box_of("joint")
    ys, xs = np.mgrid[y0:y1, x0:x1]
    aa, bb = (xs + 0.5 - x0) / (x1 - x0), (ys + 0.5 - y0) / (y1 - y0)
    fold = 0.5 - 0.5 * np.cos(2 * np.pi * ((bb * 4.0) % 1.0))
    stitch = ((np.abs(((bb * 4.0) % 1.0) - 0.5) < 0.06) & (((aa * 24.0) % 1.0) < 0.5)).astype(float)
    lay.nopaint[ys, xs] = 1.0
    lay.leather[ys, xs] = np.asarray(LEATHER_DARK, dtype=float)[None, None] * (0.25 + 0.95 * fold + 0.35 * stitch)[..., None] * (0.85 + 0.3 * lay.grain[ys, xs])[..., None]
    lay.height[ys, xs] = 0.35 + 0.65 * fold
    # The helmet's lining: dark brown leather, its outer edge lighter.
    x0, y0, x1, y1 = box_of("lining")
    ys, xs = np.mgrid[y0:y1, x0:x1]
    bb = (ys + 0.5 - y0) / (y1 - y0)
    lay.nopaint[ys, xs] = 1.0
    lay.leather[ys, xs] = np.asarray(LEATHER_BROWN, dtype=float)[None, None] * np.where(bb < 0.22, 1.3, 0.75)[..., None] * (0.8 + 0.4 * lay.grain[ys, xs])[..., None]
    # The plates' sides, down into the gaps: the paint under grime, near black at their foot.
    x0, y0, x1, y1 = box_of("rim")
    ys, xs = np.mgrid[y0:y1, x0:x1]
    bb = (ys + 0.5 - y0) / (y1 - y0)
    # (armourstyle: dark down into the gap; its outer edge a little lighter, chipped, never a bright line)
    lay.shade[ys, xs] = 0.52 - 0.4 * bb + 0.12 * smooth(0.2, 0.05, bb)
    lay.grime[ys, xs] = 0.4 + 0.55 * bb
    lay.edge[ys, xs] = 0.35 * smooth(0.25, 0.05, bb)
    lay.rust[ys, xs] = 0.5


def dents_of(level, seed):
    """P2's dents over the whole atlas: (shading, height), hollows dark above, lit below."""
    shade = np.zeros((H, W))
    height = np.zeros((H, W))
    rng = np.random.RandomState(seed)
    count = 60 if level == 1 else 110
    for _ in range(count):
        cx, cy = rng.uniform(0, W), rng.uniform(0, H)
        r = rng.uniform(3.5, 9.0)
        x0, x1 = max(0, int(cx - r)), min(W, int(cx + r) + 1)
        y0, y1 = max(0, int(cy - r)), min(H, int(cy + r) + 1)
        ys, xs = np.mgrid[y0:y1, x0:x1]
        dx, dy = xs + 0.5 - cx, ys + 0.5 - cy
        q = np.hypot(dx, dy) / r
        depth = np.clip(1.0 - q, 0.0, 1.0)
        shade[y0:y1, x0:x1] += 0.5 * depth * dy / r - 0.15 * depth
        height[y0:y1, x0:x1] -= 0.45 * depth
    return shade, height


def paint(lay, armor, level, elite=False):
    """A skin: tier `armor`, wear `level` (an elite's: the trim gold); full colour, H x W x 3, 0..255."""
    base = np.asarray(PAINT[armor], dtype=float)
    img = base[None, None] * lay.tone
    # The paint's own mottling and fine grain.
    # (armourstyle, archive/ROUND26.md: his "after": muted paint under heavy grime, chipped and rusted at the edges, blood and dirt
    # specks, baked occlusion, soft bevels, rivets as small dark and light dots: the bare grunt's skin's value and grit)
    img = img * (0.86 + 0.26 * lay.mottle)[..., None] * (0.92 + 0.16 * lay.grain)[..., None]
    # The trim: the paint darker and browner, shaded as the plate is (an elite's: gold).
    trim_col = np.asarray(base, dtype=float) * TRIM_DARK * (1 - TRIM_TINT[armor]) + np.asarray(TRIM_BROWN, dtype=float) * TRIM_TINT[armor]
    if elite:
        trim_col = np.asarray(ELITE_TRIM, dtype=float)
    t = (lay.trim * (ELITE_TRIM_SHARE if elite else TRIM_SHARE))[..., None]
    img = img * (1 - t) + trim_col[None, None] * lay.tone * (0.9 + 0.2 * lay.mottle)[..., None] * t
    img = img * np.clip(lay.shade * (1.0 + lay.bev), 0.0, 1.5)[..., None]
    # The emblem, under the wear.
    em = lay.emblem[..., None]
    img = img * (1 - em) + np.asarray(EMBLEM[armor], dtype=float)[None, None] * np.clip(lay.shade, 0.0, 1.3)[..., None] * (0.8 + 0.3 * lay.pits)[..., None] * em
    wear = level * 0.22
    # Rust: an accent. Its reach by the plate (its edges and low corners most), its shape by noise, a tier's own share of the paint.
    rust = smooth(0.52 - wear, 0.7 - wear, lay.rust * 0.7 + lay.rustmask * 0.72)
    rust = rust * (0.65 + 0.35 * lay.pits)
    rust_col = np.asarray(RUST[armor], dtype=float)[None, None] * (0.55 + 0.8 * lay.pits)[..., None]
    img = img * (1 - (rust * RUST_SHARE[armor])[..., None]) + rust_col * (rust * RUST_SHARE[armor])[..., None]
    # The grime: in the corners and under the laps (the plate's own), dark smudges anywhere.
    g = lay.grime * (0.6 + 0.9 * lay.blotch) + 0.3 * smooth(0.5, 0.82, lay.smudge) + 0.14 * smooth(0.5, 0.9, lay.blotch)
    img = mix(img, base * 0.2 + np.asarray(GRIME, dtype=float) * 0.45, np.clip(g, 0.0, 0.92))  # (the dirt a little of the paint's own hue: dark, not brown)
    # Chipped paint along the edges and corners: the dull metal under it, rust round each chip; and the scratches, dull.
    reach = np.clip(lay.edge * 1.6, 0.0, 1.0)
    cut = 0.9 - 0.2 * reach - 0.45 * wear
    chip = smooth(cut, cut + 0.04, lay.chips) * (reach > 0.05)
    halo = smooth(cut - 0.08, cut - 0.02, lay.chips) * (reach > 0.05) * (1 - chip)
    dark_steel = np.asarray(DARK_STEEL, dtype=float)[None, None] * (0.75 + 0.5 * lay.pits)[..., None]
    img = mix(img, np.asarray(RUST[armor], dtype=float) * 0.8, halo * 0.7)
    img = img * (1 - chip[..., None]) + dark_steel * chip[..., None]
    scr = 0.45 * lay.scratch * (lay.mottle > 0.42 - wear)
    img = img * (1 - scr[..., None]) + dark_steel * 1.15 * scr[..., None]
    # Rivets: small dark domes, a lighter dot where the light catches them (the relief too).
    riv = np.clip(lay.rivet * 2.0, 0.0, 1.0)
    rcol = np.asarray(DARK_STEEL, dtype=float)[None, None] * (0.7 + 0.9 * lay.rivet ** 3)[..., None]
    img = img * (1 - riv[..., None]) + rcol * riv[..., None]
    # Vents' and grooves' insides: near black.
    img = mix(img, base * 0.14, lay.vent * 0.92)  # (the tier's own hue, darkened: its tiles stay one hue)
    # Blood and dirt specks (the bare grunt's own reds and browns).
    sp = np.clip(lay.speck * 1.4, 0.0, 1.0) * (1 - lay.vent)
    scol = np.asarray(SPECK, dtype=float)[lay.speck_kind] * (0.8 + 0.4 * lay.pits)[..., None]
    img = img * (1 - sp[..., None]) + scol * sp[..., None]
    # The grit: heavy, at the texel's own scale.
    img = img * (0.8 + 0.36 * lay.grit)[..., None] * (0.97 + 0.06 * lay.fine)[..., None]
    if level >= 1:
        dshade, _ = lay.dents[level]
        img = img * np.clip(1.0 + dshade, 0.3, 1.5)[..., None]
        # more scratches, the metal showing
        extra = lay.scratch2[level] * (lay.blotch > 0.4 - 0.08 * level)
        img = img * (1 - extra[..., None] * 0.7) + dark_steel * 1.3 * (extra[..., None] * 0.7)
    if level >= 2:
        # chips to the bare metal, soot and scorch
        chips = (fractal(W, H, 10, 201) > 0.68) & (white(W, H, 202) > 0.45)
        img = np.where(chips[..., None], dark_steel * 1.2, img)
        scorch = lay.scorch
        soot = smooth(0.52, 0.68, scorch)
        img = mix(img, (18, 16, 15), soot * 0.85)
    # Leather and padding aren't the armour's paint.
    img = img * (1 - lay.nopaint[..., None]) + lay.leather * lay.nopaint[..., None]
    return np.clip(img, 0.0, 255.0)


def relief(lay):
    """The normal map (+x right, +y up the texture as bake_normals.py's) with the heights in its alpha, 255 the surface."""
    h = lay.height.copy()
    # pits where rust lives, the rivets' domes, the scratches' grooves
    # (no texel-fine noise here: lit by the normal map at a texel a pixel it read as a woven mesh over the plates)
    h -= 0.12 * smooth(0.45, 0.85, lay.rust * 0.62 + lay.rustmask * 0.75) * lay.blotch
    h -= 0.12 * lay.scratch
    h += 1.3 * lay.rivet
    h -= 0.3 * lay.vent
    h = h * (1 - lay.nopaint) + (0.75 + 0.25 * lay.grain) * lay.nopaint
    # (texels to slope: a texel of this atlas is about 0.15 model units on a plate; heights' 1 about 0.3 units)
    k = 3.0
    gx = (np.roll(h, -1, 1) - np.roll(h, 1, 1)) * 0.5 * k
    gy = (np.roll(h, -1, 0) - np.roll(h, 1, 0)) * 0.5 * k
    n = np.stack((-gx, gy, np.ones_like(h)), axis=2)
    n /= np.linalg.norm(n, axis=2, keepdims=True)
    rgb = (n * 0.5 + 0.5) * 255.0
    a = np.clip((h - h.min()) / max(h.max() - h.min(), 1e-6), 0.0, 1.0) * 255.0
    return np.dstack((rgb, a))


def write_png(path, arr):
    """arr: H x W x (3|4), 0..255: a plain PNG (deterministic bytes, no library but zlib)."""
    h, w, c = arr.shape
    raw = np.clip(arr + 0.5, 0, 255).astype(np.uint8)
    body = b"".join(b"\0" + raw[y].tobytes() for y in range(h))

    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xffffffff)

    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n")
        f.write(chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6 if c == 4 else 2, 0, 0, 0)))
        f.write(chunk(b"IDAT", zlib.compress(body, 9)))
        f.write(chunk(b"IEND", b""))


class PairQuantiser:
    """A colour to one of a pair of the palette's (`table`, their indices `ids`): the pair whose mix comes nearest it, less a
    little for pairs far apart (no black and white for a grey), in a distance where hue counts for more than brightness (the
    red-green and green-blue differences too); the pair's second where the noise is under its share of the mix."""

    def __init__(self, table, ids, spread=1.0):
        self.spread = spread  # (how much a pair's own distance counts against it)
        self.ids = np.asarray(ids)
        t = self.feature(np.asarray(table, dtype=float))
        a, b = np.triu_indices(len(t))
        self.a, self.b = a, b
        self.p, self.d = t[a], t[b] - t[a]
        self.dd = np.maximum((self.d ** 2).sum(axis=1), 1e-6)

    @staticmethod
    def feature(c):
        k = np.sqrt(1.5)
        return np.concatenate((c, k * (c[..., 0:1] - c[..., 1:2]), k * (c[..., 1:2] - c[..., 2:3])), axis=-1)

    def row(self, colours, noise):
        c = self.feature(colours)[:, None, :] - self.p[None]
        t = np.clip((c * self.d[None]).sum(axis=2) / self.dd[None], 0.0, 1.0)
        err = ((c - t[..., None] * self.d[None]) ** 2).sum(axis=2) + self.spread * self.dd[None] * t * (1.0 - t)
        best = err.argmin(axis=1)
        n = np.arange(len(colours))
        return np.where(noise < t[n, best], self.ids[self.b[best]], self.ids[self.a[best]])


def to_palette(img, armor, emblem, trim=None):
    """The skin in 8 bits, the game's own size: each 2 x 2 texels' mean, a little irregular noise (the paint's grain, never a
    regular dither), the nearest colour of the tier's rows of the palette; leather and grime may use the browns and greys; the
    emblem's and the blood and dirt specks' texels (`emblem`: Layers.accent, full size) the reds too (EMBLEM_REDS on green and
    yellow; SPECK_COLOURS on every tier); an elite's gold trim's texels (`trim`: Layers.trim, full size) the golds too."""
    pal = np.asarray(palette(), dtype=float)
    allowed = sorted(set(TIER_COLOURS[armor]))
    red_allowed = np.asarray(sorted(set(allowed + (EMBLEM_REDS if armor != 3 else []) + SPECK_COLOURS)))
    red_table = pal[red_allowed]
    red_texels = emblem.reshape(SKIN_H, SCALE, SKIN_W, SCALE).mean(axis=(1, 3)) > 0.4
    table = pal[allowed]
    small = img.reshape(SKIN_H, SCALE, SKIN_W, SCALE, 3).mean(axis=(1, 3))
    # A little irregular grain, then each texel one of the pair of the tier's colours whose mix is nearest its own, picked by
    # white noise in their mix's share (armourstyle: the colours between the palette's rows, an olive drab of the sage and the
    # olive rows' texels, a brick of the pure reds' and the red-browns', in an irregular grain; never a regular dither).
    grain = (0.25 * noise_grid(SKIN_W, SKIN_H, 3, 410 + armor) + 0.75 * white(SKIN_W, SKIN_H, 400 + armor) - 0.5)[..., None] * np.asarray((1.0, 1.0, 1.0)) * 3.0
    small = small + grain
    pick = white(SKIN_W, SKIN_H, 420 + armor)
    idx = np.zeros((SKIN_H, SKIN_W), dtype=np.uint8)
    plain, reds = PairQuantiser(table, np.asarray(allowed), PAIR_SPREAD[armor]), PairQuantiser(red_table, red_allowed)
    for y in range(SKIN_H):
        idx[y] = plain.row(small[y], pick[y])
        if red_texels[y].any():
            idx[y] = np.where(red_texels[y], reds.row(small[y], pick[y]), idx[y])
    if trim is not None:
        gold_allowed = np.asarray(sorted(set(ELITE_GOLDS + GREYS + BROWNS)))  # (not the tier's rows: no green or red speckle in the gold)
        golds = PairQuantiser(pal[gold_allowed], gold_allowed)
        gold_texels = (trim.reshape(SKIN_H, SCALE, SKIN_W, SCALE).mean(axis=(1, 3)) > 0.35) & ~red_texels
        for y in range(SKIN_H):
            if gold_texels[y].any():
                idx[y] = np.where(gold_texels[y], golds.row(small[y], pick[y]), idx[y])
    # (the top-left texel black: the engine's Mod_FloodFillSkin floods the region of the top-left texel's colour with black unless
    # it's black already, which took the dark under-layer along the atlas's top out of its tiles)
    idx[0, 0] = 0
    return idx.tobytes()


def build():
    lay = Layers()
    paint_tiles(lay)
    paint_helmet(lay)
    paint_leather_and_gaps(lay)
    lay.dents = {1: dents_of(1, 301), 2: dents_of(2, 302)}
    lay.scratch2 = {1: Layers.scratches(311), 2: np.maximum(Layers.scratches(312), Layers.scratches(313))}
    lay.scorch = fractal(W, H, 28, 321)
    lay.accent = np.maximum(lay.emblem, np.clip(lay.speck * 1.4, 0.0, 1.0) * (1 - lay.vent))  # (to_palette's reds: the emblem, the specks)
    return lay


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "..", "..", "quakevr", "progs")
    lay = build()
    # Nine skins: type - 1 + 3 x wear (0 whole, 1 at two thirds of its pool, 2 at a third: vr_agarmor.cpp relink); then the same
    # nine with an elite's gold trim (9 + the same: elite2).
    images = [paint(lay, armor, level) for level in (0, 1, 2) for armor in (1, 2, 3)]
    armors = [armor for level in (0, 1, 2) for armor in (1, 2, 3)]
    skins = [to_palette(img, armor, lay.accent) for img, armor in zip(images, armors)]
    elites = [paint(lay, armor, level, elite=True) for level in (0, 1, 2) for armor in (1, 2, 3)]
    skins += [to_palette(img, armor, lay.accent, lay.trim) for img, armor in zip(elites, armors)]
    mesh = mdlgen.Mesh(SKIN_W, SKIN_H, REGIONS)
    mesh.box((0.0, 0.0, 0.0), (1.0, 1.0, 1.0), "whole")  # (a placeholder: only the skins are used)
    path = os.path.join(out, "vragarmor.mdl")
    paths = [path, os.path.join(out, "vragarmor.mdl_0_norm.png")]
    guard = genguard.Guard("make_agarmor.py", paths)
    mdlgen.write_mdl(path, mesh, skins, "vragarmor")
    write_png(os.path.join(out, "vragarmor.mdl_0_norm.png"), relief(lay))
    guard.finish()
    print("vragarmor.mdl: %dx%d, %d skins -> %s" % (SKIN_W, SKIN_H, len(skins), os.path.normpath(path)))


if __name__ == "__main__":
    main()
