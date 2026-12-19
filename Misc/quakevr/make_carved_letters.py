#!/usr/bin/env python3
"""make_carved_letters.py [--sheet OUT.png]: the hub's carved lettering (hubtext, ROUND28): quakevr/gfx/vr/carved_letters.png and
Quake/vr/vr_carvedtext_glyphs.inc.

Our own letters: each is drawn here as the strokes of a broad chisel (heavy down, light across, flared at the ends),
from the points below; no font file is read or traced. Licence: the repository's own (GPL 2), as the rest of our art.
There are no small letters: the game cuts them as small capitals, as on an old sign.

The picture is a distance field: 128 on a letter's edge, more inside it, 127 over SPREAD texels. The shader takes the
cut's depth from it (a V-shaped groove, deepest along a stroke's middle), its slope and its antialiased edge.

  python Misc/quakevr/make_carved_letters.py            writes both files
  python Misc/quakevr/make_carved_letters.py --sheet s.png   also a lit sheet of them all, to look at
"""
import argparse
import math
import os

import numpy as np
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
PICTURE = os.path.join(ROOT, "quakevr", "gfx", "vr", "carved_letters.png")
TABLE = os.path.join(ROOT, "Quake", "vr", "vr_carvedtext_glyphs.inc")

CAP = 64        # a capital's height in texels
SPREAD = 12     # how far from an edge the distances go, in texels
PAD = 13        # round each letter: the field's reach
BELOW = 14      # under the line: the comma's and the Q's tails
ATLAS_W = 1024
S = 8           # the drawing's samples a texel

HEAVY, LIGHT = 0.185, 0.085   # a stroke's width down and across, in capitals' heights
PEN = math.radians(22)        # the chisel's angle
FLARE = 0.055                 # how much wider each side of a stem is at its end


def catmull(points, n=14):
    """A smooth curve through `points`."""
    p = [points[0]] + list(points) + [points[-1]]
    out = []
    for i in range(1, len(p) - 2):
        for k in range(n):
            t = k / n
            out.append(tuple(0.5 * (2 * p[i][a] + (p[i + 1][a] - p[i - 1][a]) * t
                                    + (2 * p[i - 1][a] - 5 * p[i][a] + 4 * p[i + 1][a] - p[i + 2][a]) * t * t
                                    + (3 * p[i][a] - p[i - 1][a] - 3 * p[i + 1][a] + p[i + 2][a]) * t ** 3)
                             for a in (0, 1)))
    out.append(tuple(points[-1]))
    return out


def arc(cx, cy, rx, ry, a0, a1, n=48):
    """An ellipse's part from a0 to a1 degrees, a little pointed at its top and bottom."""
    out = []
    for i in range(n + 1):
        a = math.radians(a0 + (a1 - a0) * i / n)
        c, s = math.cos(a), math.sin(a)
        out.append((cx + rx * math.copysign(abs(c) ** 1.08, c), cy + ry * s))
    return out


class Glyph:
    """One letter's strokes, y up from the line, a capital 1 tall."""

    def __init__(self):
        self.polys = []

    def stroke(self, pts, flare=(1, 1), width=None, scale=1.0):
        """Along `pts`; `flare` how much each end widens; `width` fixed instead of the chisel's."""
        pts = [p for i, p in enumerate(pts) if i == 0 or math.dist(p, pts[i - 1]) > 1e-6]
        at = [0.0]
        for a, b in zip(pts, pts[1:]):
            at.append(at[-1] + math.dist(a, b))
        total = at[-1]
        if len(pts) == 2:  # (a straight one: cut up, for its flares)
            a, b = pts
            pts = [(a[0] + (b[0] - a[0]) * k / 24, a[1] + (b[1] - a[1]) * k / 24) for k in range(25)]
            at = [total * k / 24 for k in range(25)]
        left, right = [], []
        reach = min(0.2, total * 0.45)
        for i, (x, y) in enumerate(pts):
            a, b = pts[max(i - 1, 0)], pts[min(i + 1, len(pts) - 1)]
            d = math.hypot(b[0] - a[0], b[1] - a[1])
            tx, ty = (b[0] - a[0]) / d, (b[1] - a[1]) / d
            w = width if width else LIGHT + (HEAVY - LIGHT) * abs(math.sin(math.atan2(ty, tx) - PEN)) ** 1.2
            h = w * scale * 0.5
            for end, f in ((at[i], flare[0]), (total - at[i], flare[1])):
                if end < reach:
                    h += FLARE * f * (1 - end / reach) ** 2.2
            left.append((x - ty * h, y + tx * h))
            right.append((x + ty * h, y - tx * h))
        self.polys.append(left + right[::-1])
        return self

    def line(self, x0, y0, x1, y1, flare=(1, 1), width=None, scale=1.0):
        return self.stroke([(x0, y0), (x1, y1)], flare, width, scale)

    def dot(self, x, y, r=0.105):
        """A point cut with four strokes of the chisel: a diamond."""
        self.polys.append([(x - r, y), (x, y + r), (x + r, y), (x, y - r)])
        return self

    def poly(self, *pts):
        self.polys.append(list(pts))
        return self


def letters():
    """Every letter: {character: (glyph, the space kept on its left, on its right)}."""
    g = {}
    str_, rnd, dia = 0.085, 0.055, 0.02  # beside a stem, a bowl, a slope

    def new(c, left=str_, right=str_):
        g[c] = (Glyph(), left, right)
        return g[c][0]

    T = 0.16  # a thin stroke that must be read: bars
    B = 0.115
    new("A", dia, dia).line(0.08, 0, 0.44, 1.0, (1, 0), 0.125).line(0.82, 0, 0.44, 1.0, (1, 0.6)).line(
        0.2, 0.31, 0.68, 0.31, (0, 0), B)
    new("B", str_, rnd).line(0.12, 0, 0.12, 1).stroke(
        [(0.1, 0.945)] + arc(0.28, 0.745, 0.27, 0.2, 90, -90) + [(0.1, 0.545)], (0, 0)).stroke(
        [(0.1, 0.545)] + arc(0.3, 0.3, 0.33, 0.245, 90, -90) + [(0.1, 0.055)], (0, 0))
    new("C", rnd, rnd).stroke(arc(0.5, 0.5, 0.42, 0.455, 48, 312), (1.1, 1.1))
    new("D", str_, rnd).line(0.12, 0, 0.12, 1).stroke(
        [(0.1, 0.945)] + arc(0.28, 0.5, 0.44, 0.445, 90, -90) + [(0.1, 0.055)], (0, 0))
    new("E").line(0.12, 0, 0.12, 1).line(0.1, 0.94, 0.6, 0.94, (0, 1.4), B).line(0.1, 0.52, 0.52, 0.52, (0, 1), B).line(
        0.1, 0.06, 0.63, 0.06, (0, 1.4), B)
    new("F", str_, rnd).line(0.12, 0, 0.12, 1).line(0.1, 0.94, 0.6, 0.94, (0, 1.4), B).line(
        0.1, 0.5, 0.51, 0.5, (0, 1), B)
    new("G", rnd, str_).stroke(arc(0.5, 0.5, 0.42, 0.455, 48, 318), (1.1, 0)).line(0.8, 0.02, 0.8, 0.45, (0, 0.4)).line(
        0.55, 0.45, 0.88, 0.45, (0.7, 0), B)
    new("H").line(0.12, 0, 0.12, 1).line(0.7, 0, 0.7, 1).line(0.1, 0.51, 0.72, 0.51, (0, 0), B)
    new("I").line(0.12, 0, 0.12, 1)
    new("J", dia, str_).stroke([(0.36, 1), (0.36, 0.6), (0.36, 0.3)] + catmull(
        [(0.36, 0.28), (0.31, 0.1), (0.16, 0.045), (0.02, 0.13)]), (1, 0.8))
    new("K", str_, dia).line(0.12, 0, 0.12, 1).line(0.16, 0.42, 0.62, 1, (0, 1), 0.12).line(0.29, 0.58, 0.69, 0, (0, 1))
    new("L", str_, rnd).line(0.12, 0, 0.12, 1).line(0.1, 0.06, 0.6, 0.06, (0, 1.4), B)
    new("M", str_, str_).line(0.1, 0, 0.16, 1, (1, 0.3), 0.125).line(0.17, 1, 0.48, 0.1, (0.3, 0)).line(
        0.79, 1, 0.48, 0.1, (0.3, 0), 0.115).line(0.86, 0, 0.8, 1, (1, 0.3))
    new("N").line(0.11, 0, 0.11, 1, (1, 0.3), 0.125).line(0.12, 1, 0.7, 0.02, (0.4, 0)).line(0.71, 0, 0.71, 1, (0, 1), 0.125)
    new("O", rnd, rnd).stroke(arc(0.5, 0.5, 0.42, 0.455, 90, 456), (0, 0))
    new("P", str_, rnd).line(0.12, 0, 0.12, 1).stroke(
        [(0.1, 0.945)] + arc(0.28, 0.69, 0.31, 0.255, 90, -90) + [(0.1, 0.435)], (0, 0))
    new("Q", rnd, rnd).stroke(arc(0.5, 0.5, 0.42, 0.455, 90, 456), (0, 0)).line(0.52, 0.24, 0.92, -0.14, (0, 0.8), 0.14)
    new("R", str_, dia).line(0.12, 0, 0.12, 1).stroke(
        [(0.1, 0.945)] + arc(0.28, 0.715, 0.29, 0.23, 90, -90) + [(0.1, 0.485)], (0, 0)).line(0.3, 0.5, 0.71, 0, (0, 1))
    spine = catmull([(0.62, 0.83), (0.5, 0.935), (0.34, 0.955), (0.17, 0.885), (0.115, 0.745), (0.2, 0.61), (0.38, 0.51),
                     (0.56, 0.4), (0.625, 0.25), (0.555, 0.105), (0.37, 0.045), (0.2, 0.065), (0.06, 0.185)])
    new("S", rnd, rnd).stroke(spine, (1.2, 1.2))
    new("T", dia + 0.02, dia + 0.02).line(0.38, 0, 0.38, 1, (1, 0)).line(0.02, 0.94, 0.74, 0.94, (1.4, 1.4), B)
    new("U").stroke([(0.12, 1), (0.12, 0.7), (0.12, 0.4)] + arc(0.4, 0.34, 0.28, 0.29, 180, 360) + [(0.68, 0.4), (0.68, 0.7),
                                                                                                (0.68, 1)], (1, 1))
    new("V", dia, dia).line(0.06, 1, 0.43, 0.02, (1, 0)).line(0.79, 1, 0.43, 0.02, (1, 0), 0.125)
    new("W", dia, dia).line(0.06, 1, 0.33, 0.02, (1, 0)).line(0.57, 0.92, 0.33, 0.02, (0, 0), 0.115).line(
        0.55, 0.92, 0.83, 0.02, (0.3, 0)).line(1.09, 1, 0.83, 0.02, (1, 0), 0.125)
    new("X", dia, dia).line(0.08, 1, 0.73, 0, (1, 1)).line(0.71, 1, 0.06, 0, (1, 1), 0.12)
    new("Y", dia, dia).line(0.04, 1, 0.4, 0.46, (1, 0)).line(0.76, 1, 0.4, 0.46, (1, 0), 0.125).line(0.4, 0, 0.4, 0.5, (1, 0))
    new("Z", rnd, rnd).line(0.08, 0.94, 0.66, 0.94, (1.4, 0), B).line(0.64, 0.96, 0.08, 0.04, (0, 0)).line(
        0.06, 0.06, 0.69, 0.06, (0, 1.4), B)

    new("0", rnd, rnd).stroke(arc(0.4, 0.5, 0.31, 0.455, 90, 456), (0, 0))
    new("1", rnd, str_).line(0.3, 0, 0.3, 1, (1, 0)).line(0.3, 0.95, 0.08, 0.78, (0, 0.6), B)
    new("2", rnd, rnd).stroke(catmull([(0.08, 0.76), (0.16, 0.9), (0.34, 0.955), (0.53, 0.88), (0.585, 0.71), (0.5, 0.5),
                                       (0.3, 0.27), (0.1, 0.06)]), (0.9, 0)).line(0.06, 0.065, 0.65, 0.065, (0, 1.4), 0.125)
    new("3", rnd, rnd).stroke(catmull([(0.08, 0.83), (0.2, 0.935), (0.36, 0.95), (0.5, 0.87), (0.515, 0.7), (0.42, 0.57),
                                       (0.24, 0.53)]), (0.9, 0)).stroke(
        catmull([(0.24, 0.53), (0.45, 0.49), (0.57, 0.36), (0.565, 0.19), (0.42, 0.065), (0.22, 0.05), (0.05, 0.15)]), (0, 0.9))
    new("4", rnd, rnd).line(0.51, 0, 0.51, 1, (1, 0)).line(0.5, 0.97, 0.05, 0.3, (0, 0), 0.12).line(0.04, 0.29, 0.74, 0.29, (0, 1), B)
    new("5", rnd, rnd).line(0.17, 0.94, 0.58, 0.94, (0, 1.4), B).line(0.16, 0.97, 0.14, 0.53, (0, 0), 0.125).stroke(
        catmull([(0.13, 0.55), (0.32, 0.6), (0.5, 0.53), (0.59, 0.35), (0.55, 0.16), (0.4, 0.055), (0.2, 0.05), (0.05, 0.15)]), (0, 0.9))
    new("6", rnd, rnd).stroke(catmull([(0.56, 0.95), (0.35, 0.87), (0.18, 0.68), (0.115, 0.42), (0.15, 0.2)]), (0.9, 0)).stroke(
        arc(0.38, 0.31, 0.265, 0.26, 90, 456), (0, 0))
    new("7", rnd, dia).line(0.04, 0.94, 0.63, 0.94, (1.4, 0), 0.125).line(0.6, 0.96, 0.24, 0, (0, 1))
    new("8", rnd, rnd).stroke(arc(0.37, 0.745, 0.22, 0.2, 90, 456), (0, 0)).stroke(arc(0.37, 0.29, 0.275, 0.24, 90, 456), (0, 0))
    new("9", rnd, rnd).stroke(arc(0.36, 0.69, 0.265, 0.26, 90, 456), (0, 0)).stroke(
        catmull([(0.59, 0.8), (0.625, 0.58), (0.56, 0.32), (0.39, 0.13), (0.18, 0.05)]), (0, 0.9))

    new(".", 0.06, 0.06).dot(0.1, 0.08)
    new(",", 0.06, 0.06).poly((0.02, 0.1), (0.12, 0.19), (0.22, 0.08), (0.06, -0.16))
    new(":", 0.07, 0.07).dot(0.1, 0.08).dot(0.1, 0.55)
    new(";", 0.07, 0.07).dot(0.12, 0.55).poly((0.02, 0.1), (0.12, 0.19), (0.22, 0.08), (0.06, -0.16))
    new("!", 0.08, 0.08).poly((0.0, 1.02), (0.22, 1.02), (0.135, 0.28), (0.085, 0.28)).dot(0.11, 0.08)
    new("?", rnd, rnd).stroke(catmull([(0.04, 0.8), (0.14, 0.92), (0.3, 0.955), (0.46, 0.87), (0.49, 0.7), (0.36, 0.53),
                                       (0.26, 0.42), (0.26, 0.27)]), (0.9, 0)).dot(0.26, 0.08)
    new("'", 0.05, 0.05).poly((0.0, 1.0), (0.18, 1.0), (0.07, 0.68))
    new('"', 0.05, 0.05).poly((0.0, 1.0), (0.18, 1.0), (0.07, 0.68)).poly((0.25, 1.0), (0.43, 1.0), (0.32, 0.68))
    new("-", 0.06, 0.06).line(0, 0.46, 0.36, 0.46, (0.6, 0.6), 0.12)
    new("+", 0.06, 0.06).line(0, 0.46, 0.5, 0.46, (0.5, 0.5), 0.12).line(0.25, 0.21, 0.25, 0.71, (0.5, 0.5), 0.12)
    new("/", dia, dia).line(0.02, -0.06, 0.42, 1.04, (0.3, 0.3), 0.12)
    new("(", 0.06, 0.02).stroke(catmull([(0.3, 1.06), (0.13, 0.8), (0.08, 0.5), (0.13, 0.2), (0.3, -0.08)]), (0, 0), scale=0.85)
    new(")", 0.02, 0.06).stroke(catmull([(0.02, 1.06), (0.19, 0.8), (0.24, 0.5), (0.19, 0.2), (0.02, -0.08)]), (0, 0), scale=0.85)
    new("&", rnd, dia).stroke(catmull([(0.8, 0.0), (0.6, 0.22), (0.36, 0.5), (0.22, 0.74), (0.28, 0.91), (0.42, 0.94), (0.52, 0.82),
                                       (0.44, 0.64), (0.22, 0.46), (0.1, 0.27), (0.17, 0.1), (0.34, 0.045), (0.52, 0.1), (0.66, 0.26),
                                       (0.72, 0.46)]), (0.9, 0.9), scale=0.82)
    new("%", rnd, rnd).line(0.12, -0.02, 0.6, 1.02, (0, 0), 0.1).stroke(arc(0.17, 0.77, 0.13, 0.18, 90, 456), (0, 0), 0.09).stroke(
        arc(0.56, 0.23, 0.13, 0.18, 90, 456), (0, 0), 0.09)
    return g


def field(glyph):
    """(the distance field's texels, its left edge in texels from the letter's origin, ink's left and right there)."""
    xs = [p[0] for poly in glyph.polys for p in poly]
    lo, hi = min(xs) * CAP, max(xs) * CAP
    x0, w = math.floor(lo) - PAD, math.ceil(hi) - math.floor(lo) + 2 * PAD
    h = CAP + BELOW + PAD + 6
    top = CAP + 6 + PAD - 6  # the line's distance under the cell's top edge
    img = Image.new("1", (w * S, h * S))
    draw = ImageDraw.Draw(img)
    for poly in glyph.polys:
        draw.polygon([((px * CAP - x0) * S, (top - py * CAP) * S) for px, py in poly], fill=1)
    ink = np.asarray(img, bool)
    # the ink's outline (samples whose neighbour is of the other kind), and each texel's distance to the nearest
    edge = np.zeros_like(ink)
    edge[:, 1:] |= ink[:, 1:] != ink[:, :-1]
    edge[1:, :] |= ink[1:, :] != ink[:-1, :]
    ey, ex = np.nonzero(edge)
    ey, ex = ey.astype(np.float32) / S, ex.astype(np.float32) / S
    ty, tx = np.mgrid[0:h, 0:w].astype(np.float32) + 0.5
    best = np.empty((h, w), np.float32)
    for y in range(h):
        d2 = (tx[y][:, None] - ex[None, :]) ** 2 + (ty[y][:, None] - ey[None, :]) ** 2
        best[y] = np.sqrt(d2.min(1))
    inside = ink[S // 2::S, S // 2::S]
    signed = np.where(inside, best, -best)
    return np.clip(np.round(128 + signed * 127 / SPREAD), 0, 255).astype(np.uint8), x0, lo, hi, top


def sheet(atlas, out):
    """The field lit from the upper left as the game's groove is, on a brown board."""
    d = (atlas.astype(np.float32) - 128) * SPREAD / 127
    depth = np.minimum(np.maximum(d, 0), 8) * 1.1
    gy, gx = np.gradient(depth)
    n = np.dstack([gx, gy, np.ones_like(d)])
    n /= np.linalg.norm(n, axis=2, keepdims=True)
    light = np.array([-0.55, -0.55, 0.63])
    f = np.clip((n @ light) / light[2], 0.1, 2.0) * (1 - 0.05 * depth)
    rgb = np.clip(np.array([112, 84, 58])[None, None] * f[..., None], 0, 255).astype(np.uint8)
    Image.fromarray(rgb).save(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--sheet", help="also write a lit sheet of every letter here")
    args = ap.parse_args()
    cells = []
    for c, (glyph, left, right) in sorted(letters().items()):
        texels, x0, lo, hi, top = field(glyph)
        cells.append((c, texels, x0 - lo + left * CAP, hi - lo + (left + right) * CAP, top))
    row = cells[0][1].shape[0]
    x = y = 0
    placed = []
    for c, texels, origin, advance, top in cells:
        if x + texels.shape[1] > ATLAS_W:
            x, y = 0, y + row
        placed.append((c, x, y, texels, origin, advance))
        x += texels.shape[1]
    atlas = np.zeros((y + row, ATLAS_W), np.uint8)
    for c, x, y, texels, _, _ in placed:
        atlas[y:y + row, x:x + texels.shape[1]] = texels
    os.makedirs(os.path.dirname(PICTURE), exist_ok=True)
    Image.fromarray(atlas).save(PICTURE, optimize=True)
    top = cells[0][4]
    lines = ["// vr_carvedtext_glyphs.inc -- written by Misc/quakevr/make_carved_letters.py: do not edit (edit the script).",
             "// The carved letters' places in gfx/vr/carved_letters.png, in texels: x, y, width; the cell's left edge from",
             "// the pen, and the pen's move on to the next letter.",
             "// clang-format off",
             "inline constexpr int   atlasWidth = %d, atlasHeight = %d, cellHeight = %d;" % (ATLAS_W, atlas.shape[0], row),
             "inline constexpr float capHeight = %d.f, lineAt = %d.f, fieldSpread = %d.f; // (lineAt: the letters' foot under the cell's top)"
             % (CAP, top, SPREAD),
             "inline constexpr Glyph glyphs[]{"]
    for c, x, y, texels, origin, advance in placed:
        name = {"'": "\\'", "\\": "\\\\"}.get(c, c)
        lines.append("    {'%s', %d, %d, %d, %.2ff, %.2ff}," % (name, x, y, texels.shape[1], origin, advance))
    lines.append("};")
    with open(TABLE, "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    print("%d letters, %d x %d, %d KB" % (len(placed), ATLAS_W, atlas.shape[0], os.path.getsize(PICTURE) // 1024))
    if args.sheet:
        sheet(atlas, args.sheet)


if __name__ == "__main__":
    main()
