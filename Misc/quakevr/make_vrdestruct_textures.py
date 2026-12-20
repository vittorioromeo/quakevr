#!/usr/bin/env python3
"""Draws vrdestruct's textures into quakevr/wads/qvr_destruct.wad (make_vrdestruct_map.py's map embeds them).

    python Misc/quakevr/make_vrdestruct_textures.py [--quake <Quake folder>] [--sheet out.png]

Every picture is drawn here from noise and shapes (fixed seeds: the same bytes every time), none is id's or any other
game's: the map made of them can be committed and shipped. The pixels are indices into Quake's palette, read from your
own id1/pak0.pak as Misc/trenchbroom/make_assets.py does (its WAD reader and palette are used), never copied here.

The names matter: the destructible world reads a wall's material off them (vr_blastkinds.cpp's patterns: *brick*,
*stone*, *concrete*, *metal*, *wood*, *rock*, *dirt*, *grass*), and so what a crater shows inside it
(quakevr/data/geomod_insides.txt). A lamp's name has "light" in it: blasted, its light goes out (vr_lightfixtures.hpp).
All tile at their size, a texel a unit, as the craters' insides do.
"""
import argparse
import os
import struct
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "Misc", "trenchbroom"))
import make_assets  # noqa: E402  (read_palette, DEFAULT_QUAKE)

WAD = os.path.join(ROOT, "quakevr", "wads", "qvr_destruct.wad")


# ---- tiling noise
def noise(w, h, seed, scale, stretch=(1.0, 1.0)):
    """Smooth noise that tiles (filtered in the frequency domain), about `scale` texels a blob, mean 0, deviation 1.
    `stretch` (x, y): the smaller, the longer the blobs that way."""
    rnd = np.random.default_rng(seed)
    f = np.fft.fft2(rnd.standard_normal((h, w)))
    fy = np.fft.fftfreq(h)[:, None] / stretch[1]
    fx = np.fft.fftfreq(w)[None, :] / stretch[0]
    f *= np.exp(-(fx * fx + fy * fy) * (scale * 2.2) ** 2)
    f[0, 0] = 0
    n = np.real(np.fft.ifft2(f))
    return n / (n.std() + 1e-9)


def fbm(w, h, seed, scale, octaves=4, stretch=(1.0, 1.0)):
    out = np.zeros((h, w))
    for i in range(octaves):
        out += noise(w, h, seed + 31 * i, max(scale / 2 ** i, 0.3), stretch) * 0.6 ** i
    return out / out.std()


def grey(w, h, rgb):
    return np.broadcast_to(np.array(rgb, float), (h, w, 3)).copy()


def lit(img, k):
    """Every texel times k (an (h, w) field)."""
    return img * np.asarray(k)[..., None]


def mix(a, b, t):
    t = np.clip(np.asarray(t, float), 0, 1)[..., None]
    return a * (1 - t) + np.asarray(b, float) * t


def bumps(height, strength):
    """Shading of a height field lit from the upper left (tiling)."""
    dx = height - np.roll(height, 1, 1)
    dy = height - np.roll(height, 1, 0)
    return 1.0 + (dx + dy) * strength


# ---- masonry: rows of blocks; each block's own tint, chipped edges, the joints between
def masonry(w, h, rows, seed, joint, edge=1.6, rough=0.10, tint=0.10):
    """`rows`: a list of (height, [widths], offset). Returns (shade, is_joint, block id field)."""
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    dist = np.full((h, w), 1e9)
    ident = np.zeros((h, w), int)
    y0, n = 0, 0
    for rh, widths, off in rows:
        x = off
        for bw in widths:
            n += 1
            u = (xs - x) % w
            inside = (ys >= y0) & (ys < y0 + rh) & (u < bw)
            d = np.minimum(np.minimum(u, bw - 1 - u), np.minimum(ys - y0, y0 + rh - 1 - ys))
            dist = np.where(inside, d, dist)
            ident = np.where(inside, n, ident)
            x += bw
        y0 += rh
    assert y0 == h, "the rows fill the picture"
    wob = noise(w, h, seed + 7, 2.2) * 0.45
    d = dist + wob
    isjoint = d < joint
    rnd = np.random.default_rng(seed + 1)
    tints = 1 + (rnd.random(n + 1) - 0.5) * 2 * tint
    height = np.clip((d - joint) / edge, 0, 1)
    shade = tints[ident] * bumps(height + fbm(w, h, seed + 2, 3) * 0.10, 0.30) * (1 + fbm(w, h, seed + 3, 5) * rough)
    return shade, isjoint, ident


def tex_brick():
    w = h = 128
    rows = [(16, [32] * 4, 0 if i % 2 else 16) for i in range(8)]
    shade, joint, ident = masonry(w, h, rows, 101, 1.0, edge=1.3, rough=0.09, tint=0.20)
    rnd = np.random.default_rng(5)
    hue = rnd.random(ident.max() + 1)[ident]
    c = mix(grey(w, h, (124, 62, 44)), (98, 58, 50), hue * 1.2 - 0.2)
    c = mix(c, (70, 52, 46), (fbm(w, h, 6, 18) - 0.9) * 0.6)  # soot
    c = lit(c, shade)
    mortar = lit(grey(w, h, (92, 84, 74)), 0.80 + 0.08 * noise(w, h, 9, 0.8))
    return np.where(joint[..., None], mortar, c)


def tex_stone():
    w = h = 128
    rows = [(32, [48, 32, 48], 0), (32, [40, 56, 32], 20), (32, [56, 40, 32], 50), (32, [32, 48, 48], 8)]
    shade, joint, _ = masonry(w, h, rows, 201, 1.0, edge=2.6, rough=0.10, tint=0.13)
    c = mix(grey(w, h, (118, 110, 94)), (96, 96, 92), fbm(w, h, 12, 14) * 0.5 + 0.4)
    c = mix(c, (70, 78, 52), (fbm(w, h, 13, 10) - 1.1) * 0.7)  # lichen
    c = lit(c, shade)
    mortar = lit(grey(w, h, (50, 47, 42)), 0.9 + 0.12 * noise(w, h, 15, 1.0))
    return np.where(joint[..., None], mortar, c)


def tex_stonetile():
    w = h = 128
    rows = [(64, [64, 64], 0), (64, [64, 64], 32)]
    shade, joint, _ = masonry(w, h, rows, 301, 1.0, edge=1.8, rough=0.08, tint=0.12)
    c = mix(grey(w, h, (104, 98, 86)), (86, 86, 84), fbm(w, h, 16, 12) * 0.5 + 0.4)
    c = lit(c, shade * (1 - 0.22 * (np.abs(noise(w, h, 18, 7)) < 0.035)))  # hairline cracks
    return np.where(joint[..., None], lit(grey(w, h, (52, 48, 42)), 0.9 + 0.1 * noise(w, h, 19, 1)), c)


def tex_stonetrim():
    w, h = 128, 32
    shade, joint, _ = masonry(w, h, [(32, [64, 64], 0)], 401, 0.8, edge=3.2, rough=0.07, tint=0.06)
    c = lit(mix(grey(w, h, (132, 124, 106)), (110, 108, 100), fbm(w, h, 22, 9) * 0.5 + 0.4), shade)
    return np.where(joint[..., None], grey(w, h, (58, 54, 48)), c)


def tex_concrete():
    w = h = 128
    c = mix(grey(w, h, (112, 112, 108)), (92, 92, 90), fbm(w, h, 31, 22) * 0.5 + 0.5)
    c = lit(c, 1 + 0.05 * fbm(w, h, 32, 2) + 0.03 * noise(w, h, 33, 14, (0.2, 2.0)))
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    streak = np.clip(noise(w, h, 34, 5, (1.0, 0.05)) - 1.1, 0, 1)
    c = mix(c, (70, 66, 58), streak * 0.5)
    for seam in (0, 64):
        c[seam, :] *= 0.62
        c[(seam + 1) % h, :] *= 1.10
    c[:, 0] *= 0.62
    c[:, 1] *= 1.10
    for cx in (32, 96):  # the form ties' holes
        for cy in (16, 48, 80, 112):
            r = np.hypot(xs - cx, ys - cy)
            c[r < 2.6] *= 0.45
            c[(r >= 2.6) & (r < 3.8)] *= 1.10
            run = (np.abs(xs - cx) < 1.2) & (ys > cy) & (ys < cy + 14)
            c[run] *= 0.86
    return c


def tex_concretefloor():
    w = h = 128
    c = mix(grey(w, h, (96, 95, 90)), (76, 75, 72), fbm(w, h, 41, 16) * 0.5 + 0.5)
    c = lit(c, 1 + 0.07 * fbm(w, h, 42, 1.4))
    c = mix(c, (46, 42, 38), (fbm(w, h, 43, 12) - 1.4) * 0.8)  # oil
    for s in (0,):
        c[s, :] *= 0.6
        c[:, s] *= 0.6
    return c


def rivets(c, spots, r=1.8):
    h, w = c.shape[:2]
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    for cx, cy in spots:
        dx, dy = xs - cx, ys - cy
        d = np.hypot(dx, dy)
        c[d < r + 0.9] *= 0.72
        c[(d < r) & (dx + dy <= 0)] *= 1.95
        c[(d < r) & (dx + dy > 0)] *= 1.45
    return c


def rust(c, seed, amount=0.9):
    h, w = c.shape[:2]
    t = fbm(w, h, seed, 9, 5)
    c = mix(c, (96, 52, 26), (t - amount) * 1.3)
    return mix(c, (62, 38, 24), (t - amount - 0.7) * 1.4)


def tex_metalpanel():
    w = h = 128
    c = lit(grey(w, h, (84, 88, 92)), 1 + 0.06 * noise(w, h, 51, 3, (0.08, 1.5)) + 0.05 * fbm(w, h, 52, 14))
    c = rust(c, 53, 1.0)
    for s in (0, 64):
        c[s, :] *= 0.45
        c[(s + 1) % h, :] *= 1.30
        c[:, s] *= 0.45
        c[:, (s + 1) % w] *= 1.30
    spots = [(x + dx, y + dy) for x in (0, 64) for y in (0, 64) for dx, dy in
             ((7, 7), (32, 7), (57, 7), (7, 32), (57, 32), (7, 57), (32, 57), (57, 57))]
    return rivets(c, spots)


def tex_metaltrim():
    w = h = 64
    ys = np.arange(h)[:, None] * np.ones((1, w))
    c = lit(grey(w, h, (74, 70, 66)), 1 + 0.07 * fbm(w, h, 61, 4))
    c = rust(c, 62, 0.8)
    band = (ys % 32 < 2)
    c[band] *= 0.5
    c[(ys % 32 >= 2) & (ys % 32 < 4)] *= 1.3
    return rivets(c, [(x, y) for x in (16, 48) for y in (17, 49)], 2.2)


def tex_metalcorr():
    w = h = 64
    xs = np.ones((h, 1)) * np.arange(w)[None, :]
    wave = np.cos(xs / 16 * 2 * np.pi)
    c = lit(grey(w, h, (52, 84, 88)), 1 + 0.30 * wave + 0.05 * fbm(w, h, 71, 3))
    c = rust(c, 72, 0.9)
    c = mix(c, (74, 46, 28), np.clip(noise(w, h, 73, 3, (1.0, 0.06)) - 1.2, 0, 1) * 0.8)
    return c


def tex_metalfloor():
    w = h = 64
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    c = lit(grey(w, h, (78, 76, 72)), 1 + 0.06 * fbm(w, h, 81, 5))
    for cx in range(0, 64, 16):
        for cy in range(0, 64, 16):
            flip = ((cx + cy) // 16) % 2
            dx, dy = (xs - cx - 8), (ys - cy - 8)
            a, b = (dx + dy, dx - dy) if flip else (dx - dy, dx + dy)
            c[(np.abs(a) < 3) & (np.abs(b) < 11)] *= 1.35
            c[(np.abs(a - 3) < 1) & (np.abs(b) < 11)] *= 0.6
    return rust(c, 82, 1.1)


def tex_metaldoor():
    """The locked door: a steel leaf, a hazard band across it and a silver key plate."""
    w = h = 128
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    c = lit(grey(w, h, (92, 96, 102)), 1 + 0.05 * noise(w, h, 91, 3, (1.5, 0.08)) + 0.04 * fbm(w, h, 92, 10))
    c = rust(c, 93, 1.3)
    band = (ys >= 52) & (ys < 76)
    stripe = ((xs + ys) // 12) % 2 == 0
    k = (1 + 0.10 * noise(w, h, 94, 1))[..., None]
    c = np.where((band & stripe)[..., None], np.array((190, 146, 28)) * k, c)
    c = np.where((band & ~stripe)[..., None], np.array((34, 32, 30)) * k, c)
    e = np.minimum(np.minimum(xs, w - 1 - xs), np.minimum(ys, h - 1 - ys))
    c[e < 6] *= 0.72
    c[e == 6] *= 0.45
    c[e == 7] *= 1.35
    for (x0, y0, x1, y1) in ((16, 14, 112, 44), (16, 84, 112, 114)):
        r = np.maximum(np.maximum(x0 - xs, xs - x1), np.maximum(y0 - ys, ys - y1))
        c[r == 0] *= 0.5
        c[r == 1] *= 1.25
    plate = (np.abs(xs - 64) < 11) & (np.abs(ys - 64) < 11)
    c[plate] = np.array((176, 180, 190)) * k[plate]
    hole = (np.hypot(xs - 64, ys - 61) < 3.2) | ((np.abs(xs - 64) < 1.6) & (ys >= 61) & (ys < 70))
    c[hole] = (18, 18, 20)
    return rivets(c, [(11, y) for y in (11, 64, 117)] + [(117, y) for y in (11, 64, 117)], 2.2)


def wood(w, h, seed, base, dark, board, gap=True, rough=0.12):
    """Boards `board` wide, their grain down the picture (V)."""
    xs = np.ones((h, 1), int) * np.arange(w)[None, :]
    n = w // board
    ident = xs // board
    rnd = np.random.default_rng(seed)
    out = np.zeros((h, w, 3))
    for i in range(n):
        grain = noise(w, h, seed + 11 * i + 1, 1.6, (1.0, 0.07)) * 0.6 + noise(w, h, seed + 11 * i + 2, 5, (1.0, 0.10)) * 0.7
        c = mix(grey(w, h, base), dark, grain * 0.35 + 0.35)
        kx, ky = i * board + board * (0.3 + 0.4 * rnd.random()), h * rnd.random()  # a knot
        dy = (np.arange(h)[:, None] - ky + h / 2) % h - h / 2
        r = np.hypot((xs - kx) * 1.6, dy * 0.8)
        c = mix(c, np.array(dark) * 0.55, np.clip(1.3 - r / 3.2, 0, 1) * (0.9 if board > 12 else 0.5))
        c = lit(c, (0.88 + 0.24 * rnd.random()) * (1 + rough * 0.4 * noise(w, h, seed + 3, 1.0)))
        out = np.where((ident == i)[..., None], c, out)
    if gap:
        u = xs % board
        out[u == 0] *= 0.32
        out[u == 1] *= 1.18
        out[u == board - 1] *= 0.72
    return out


def tex_woodplank():
    c = wood(128, 128, 501, (126, 92, 56), (74, 50, 30), 16)
    for i, y in enumerate((20, 84, 52, 116, 4, 68, 36, 100)):  # the boards' ends, nailed
        x0 = i * 16
        c[y, x0:x0 + 16] *= 0.35
        for dy in (-4, 4):
            for x in (x0 + 4, x0 + 11):
                c[(y + dy) % 128, x] *= 0.4
    return c


def tex_woodbeam():
    c = wood(64, 128, 551, (98, 70, 44), (52, 36, 24), 64, gap=False, rough=0.2)
    crack = np.clip(noise(64, 128, 560, 2.0, (1.4, 0.05)) - 1.5, 0, 1)
    return mix(c, (26, 18, 12), crack)


def tex_wooddoor():
    """One leaf: upright boards, two iron straps, a ring."""
    w, h = 64, 128
    c = wood(w, h, 601, (112, 72, 40), (62, 38, 22), 16)
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    iron = lit(grey(w, h, (58, 56, 56)), 1 + 0.10 * fbm(w, h, 610, 3))
    e = np.minimum(np.minimum(xs, w - 1 - xs), np.minimum(ys, h - 1 - ys))
    c[e < 4] *= 0.62
    c[e == 4] *= 0.5
    for cy in (24, 100):
        m = np.abs(ys - cy) < 5
        c = np.where(m[..., None], iron, c)
        c[ys == cy - 5] *= 1.4
        c[ys == cy + 5] *= 0.45
    ring = np.abs(np.hypot(xs - 50, ys - 66) - 5) < 1.4
    c[ring] = (120, 112, 96)
    return rivets(c, [(x, y) for x in (8, 24, 40, 56) for y in (24, 100)], 1.6)


def tex_woodshingle():
    w = h = 128
    c = wood(w, h, 651, (96, 74, 54), (54, 42, 34), 16, gap=False, rough=0.2)
    ys = np.arange(h)[:, None] * np.ones((1, w), int)
    xs = np.ones((h, 1), int) * np.arange(w)[None, :]
    row = ys // 16
    u = (xs + (row % 2) * 8) % 16
    rnd = np.random.default_rng(652)
    tint = 0.78 + 0.40 * rnd.random((8, 9))
    c = lit(c, tint[row, ((xs + (row % 2) * 8) // 16) % 8])
    c[u == 0] *= 0.4
    v = ys % 16
    c = lit(c, 0.70 + 0.45 * v / 15.0)
    c[v == 0] *= 0.4
    return c


def tex_rock():
    w = h = 128
    ridge = 1 - np.abs(fbm(w, h, 701, 17, 5, (0.55, 1.5)))
    fine = fbm(w, h, 702, 4, 4, (0.7, 1.3))
    height = ridge * 1.5 + fine * 0.35
    c = mix(grey(w, h, (112, 98, 80)), (78, 72, 66), fbm(w, h, 703, 20, 3, (0.5, 1.6)) * 0.5 + 0.5)
    c = lit(c, np.clip(bumps(height, 0.42) * (0.94 + 0.10 * np.tanh(ridge)), 0.35, 1.7))
    return mix(c, (30, 27, 24), np.clip(np.abs(ridge - 1) < 0.02, 0, 1) * 0.5)


def tex_grass():
    w = h = 128
    c = mix(grey(w, h, (78, 72, 30)), (54, 52, 22), fbm(w, h, 801, 14) * 0.5 + 0.5)
    c = mix(c, (96, 80, 46), (fbm(w, h, 802, 11) - 0.9) * 0.6)
    blade = noise(w, h, 803, 0.9, (1.3, 0.45))
    return lit(c, np.clip(1 + 0.20 * blade + 0.10 * noise(w, h, 804, 2.5), 0.45, 1.7))


def tex_dirt():
    w = h = 128
    c = mix(grey(w, h, (102, 78, 52)), (74, 56, 38), fbm(w, h, 851, 15) * 0.5 + 0.5)
    c = lit(c, bumps(fbm(w, h, 852, 2.2, 3), 0.10))
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    rnd = np.random.default_rng(853)
    for _ in range(46):  # pebbles
        cx, cy, r = rnd.random() * w, rnd.random() * h, 0.9 + rnd.random() * 1.9
        dx = (xs - cx + w / 2) % w - w / 2
        dy = (ys - cy + h / 2) % h - h / 2
        d = np.hypot(dx, dy * 1.3)
        c[d < r + 0.8] *= 0.80
        stone = np.array((128, 116, 98)) * (0.75 + 0.4 * rnd.random())
        c[d < r] = stone
        c[(d < r) & (dx + dy > 0.5)] *= 0.78
    return c


def tex_light():
    """A caged lamp: the glass fullbright, its rim and bars lit metal. The second picture: the fullbright texels."""
    w = h = 32
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    e = np.minimum(np.minimum(xs, w - 1 - xs), np.minimum(ys, h - 1 - ys))
    bar = (e < 4) | (np.abs(xs - 15.5) < 1) | (np.abs(ys - 15.5) < 1)
    r = np.hypot(xs - 15.5, ys - 15.5) / 16
    c = lit(grey(w, h, (255, 226, 160)), np.clip(1.12 - 0.35 * r, 0, 1))
    c[bar] = (84, 78, 70)
    c[e == 0] = (40, 36, 32)
    c[e == 3] = (46, 42, 38)
    return c, ~bar


def tex_lightpanel():
    """(skylight) A ceiling panel of the lights room: a warm white diffuser in a thin metal frame, all of it but the
    frame fullbright."""
    w = h = 32
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    e = np.minimum(np.minimum(xs, w - 1 - xs), np.minimum(ys, h - 1 - ys))
    frame = e < 3
    rib = (xs % 8 == 7) & ~frame
    c = lit(grey(w, h, (255, 236, 190)), np.clip(1.0 - 0.012 * np.abs(ys - 15.5), 0, 1))
    c[rib] = (236, 210, 150)
    c[frame] = (78, 74, 68)
    c[e == 0] = (38, 36, 33)
    return c, ~frame


def tex_lightstrip():
    """(skylight) A wall strip of the lights room: a blue tube behind glass in a metal frame, the tube fullbright."""
    w, h = 64, 16
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    e = np.minimum(np.minimum(xs, w - 1 - xs), np.minimum(ys, h - 1 - ys))
    frame = e < 3
    core = np.clip(1.0 - np.abs(ys - 7.5) / 6.0, 0, 1)
    c = mix(grey(w, h, (70, 110, 255)), (190, 215, 255), core ** 2)
    c[frame] = (70, 72, 78)
    c[e == 0] = (34, 35, 38)
    return c, ~frame


def tex_sky():
    """Quake's sky (two layers side by side, 256 x 128), for a client that has no sky box: pale clouds on blue."""
    back = mix(grey(128, 128, (104, 128, 158)), (164, 172, 180), fbm(128, 128, 901, 22, 5) * 0.4 + 0.3)
    return np.concatenate([back, back], 1)


def tex_water():
    w = h = 64
    xs, ys = np.meshgrid(np.arange(w) / w * 2 * np.pi, np.arange(h) / h * 2 * np.pi)
    v = np.sin(xs * 2 + np.sin(ys) * 1.6) + np.sin(ys * 3 + np.sin(xs * 2) * 1.2) + 0.7 * fbm(w, h, 951, 5)
    return mix(grey(w, h, (26, 52, 54)), (62, 92, 84), v * 0.22 + 0.4)


TEXTURES = [
    ("qd_brickred", tex_brick), ("qd_stonewall", tex_stone), ("qd_stonetile", tex_stonetile),
    ("qd_stonetrim", tex_stonetrim), ("qd_concrete", tex_concrete), ("qd_concretefl", tex_concretefloor),
    ("qd_metalpanel", tex_metalpanel), ("qd_metaltrim", tex_metaltrim), ("qd_metalcorr", tex_metalcorr),
    ("qd_metalfloor", tex_metalfloor), ("qd_metaldoor", tex_metaldoor), ("qd_woodplank", tex_woodplank),
    ("qd_woodbeam", tex_woodbeam), ("qd_wooddoor", tex_wooddoor), ("qd_woodshingle", tex_woodshingle),
    ("qd_rockcliff", tex_rock), ("qd_grass", tex_grass), ("qd_dirtpath", tex_dirt), ("qd_metallight", tex_light),
    ("qd_lightpanel", tex_lightpanel), ("qd_lightstrip", tex_lightstrip),
    ("sky_qd", tex_sky), ("*qd_water", tex_water),
]


# ---- the palette and the WAD
class Quantizer:
    def __init__(self, palette, only=None):
        """only: the lit texels' entries to choose from (default: all 224)."""
        self.pal = np.array(palette, float)
        self.weight = np.array((0.30, 0.59, 0.11))
        self.lit = np.arange(224) if only is None else np.array(only)

    def __call__(self, img, full):
        """Nearest palette entries: 0..223 for lit texels, 224..254 for the fullbright ones."""
        flat = np.clip(img, 0, 255).reshape(-1, 3)
        d = (((flat[:, None, :] - self.pal[None, :255, :]) ** 2) * self.weight).sum(-1)
        lit_i = self.lit[d[:, self.lit].argmin(1)]
        full_i = d[:, 224:].argmin(1) + 224
        return np.where(full.reshape(-1), full_i, lit_i).astype(np.uint8)


def miptex(name, img, full, quant):
    h, w = img.shape[:2]
    assert len(name) < 16 and w % 16 == 0 and h % 16 == 0, name
    data, cur, fb = [], img, full
    for level in range(4):
        data.append(quant(cur, fb).tobytes())
        if level < 3:
            cur = (cur[0::2, 0::2] + cur[1::2, 0::2] + cur[0::2, 1::2] + cur[1::2, 1::2]) / 4
            f = fb.astype(int)
            fb = (f[0::2, 0::2] + f[1::2, 0::2] + f[0::2, 1::2] + f[1::2, 1::2]) >= 2
    offs, pos = [], 40
    for d in data:
        offs.append(pos)
        pos += len(d)
    return struct.pack("<16sII4I", name.encode("latin1"), w, h, *offs) + b"".join(data)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--quake", default=make_assets.DEFAULT_QUAKE, help="the Quake folder (for id1/pak0.pak's palette)")
    ap.add_argument("--sheet", help="also draw every texture, as quantized, into this PNG")
    args = ap.parse_args()
    palette = make_assets.read_palette(args.quake)
    quant = Quantizer(palette)
    out, entries, tiles = bytearray(b"WAD2" + struct.pack("<ii", len(TEXTURES), 0)), [], []
    for name, draw in TEXTURES:
        got = draw()
        img, full = got if isinstance(got, tuple) else (got, np.zeros(got.shape[:2], bool))
        blob = miptex(name, img, full, quant)
        entries.append((len(out), len(blob), name))
        out += blob
        out += b"\0" * (-len(out) % 4)
        tiles.append((name, quant(img, full).reshape(img.shape[:2])))
    directory = len(out)
    for pos, size, name in entries:
        out += struct.pack("<iiibbh16s", pos, size, size, 0x44, 0, 0, name.encode("latin1"))
    struct.pack_into("<i", out, 8, directory)
    with open(WAD, "wb") as f:
        f.write(out)
    print("wrote %s (%d textures, %d bytes)" % (os.path.relpath(WAD, ROOT), len(TEXTURES), len(out)))
    if args.sheet:
        from PIL import Image
        pal = np.array(palette, np.uint8)
        sheet = np.zeros((4 * 136, 7 * 136, 3), np.uint8)
        x = y = 0
        for name, idx in tiles:
            h, w = idx.shape
            if x + w > sheet.shape[1]:
                x, y = 0, y + 136
            tile = pal[np.tile(idx, (max(1, 128 // h), max(1, 128 // w)))][:128, :256]
            if x + tile.shape[1] > sheet.shape[1]:
                x, y = 0, y + 136
            sheet[y:y + tile.shape[0], x:x + tile.shape[1]] = tile
            x += tile.shape[1] + 8
        Image.fromarray(sheet).save(args.sheet)
        print("wrote %s" % args.sheet)


if __name__ == "__main__":
    main()
