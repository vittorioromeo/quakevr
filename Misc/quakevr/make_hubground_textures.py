#!/usr/bin/env python3
"""make_hubground_textures.py -- the hub's (vrstart's) own ground and water: dark flagstones that belong together, a
trodden earth path and a dark lake, all drawn here (nobody else's picture).

    python Misc/quakevr/make_hubground_textures.py [--quake <Quake folder>] [--sheet out.png]

- quakevr/wads/qvr_hubground.wad: the textures in Quake's palette (for vrstart_gen.py's compile; its .bsp embeds them):
    qvr_hubstone1   the terrace's flags: irregular, worn (256 x 256)
    qvr_hubstone2   the way to the arch and the bridge: dressed slabs, smoother where people walk (128 x 256)
    qvr_hubstone3   the terrace's border: a course of small setts (128 x 32)
    qvr_hubdirt     the paths: dark trodden earth, flat stones sunk in it (128 x 128)
    *qvr_hubwater   the lake: dark blue, one brightness all over (256 x 256)
- quakevr/textures_quetoo/qvr_hub*: each ground texture's material, read by the game's external maps (vr_extmaps.cpp;
  Quetoo's own files there are not touched): _norm.png (the bumps, the height in its alpha; RELIEF times the
  picture's size), _spec.png (the little gloss dry stone has, none in joints and pits), .mat (how bright and how tight
  it is), and the picture itself, which the game compares with the texture drawn.

The stone is meant to stand beside Quake's own (wswamp2_1, the pillars' and the rim's): its texel size, near-black joints
and pits, its relief's slopes. It is dry: wetness is the game's to add, not the texture's. Deterministic.
"""
import argparse
import os
import struct
import sys

import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
import make_vrdestruct_textures as mdt  # noqa: E402  (its noise, palette and miptex helpers)
from make_vrdestruct_textures import fbm, grey, lit, mix, noise  # noqa: E402

WAD = os.path.join(ROOT, "quakevr", "wads", "qvr_hubground.wad")
MATS = os.path.join(ROOT, "quakevr", "textures_quetoo")

STONE = (25, 18, 12)     # one quarry: every stone texture's colour
JOINT = (3, 3, 3)
# The lake's palette entries: two dark blues as bright as each other, (19, 19, 27) and (19, 19, 31). The palette's next
# darker blue is 11, its next brighter one 27: any step between them is a hard-edged blotch on the water, repeated with
# the texture (and with all its entries to choose from a fifth of the texels were green).
WATER_ENTRIES = (33, 222)
RELIEF = 2               # the normal maps' texels to one of the texture's (its neighbours' have 4)


def flags(w, h, nx, ny, seed, jitter=0.36, power=3.5):
    """Irregular flagstones that tile: (distance to the nearest joint in texels, stone index field, stones)."""
    rnd = np.random.default_rng(seed)
    cw, ch = w / nx, h / ny
    pts = []
    for j in range(ny):
        for i in range(nx):
            pts.append(((i + 0.5 + (0.25 if j % 2 else -0.25) + rnd.uniform(-jitter, jitter)) * cw,
                        (j + 0.5 + rnd.uniform(-jitter, jitter)) * ch))
    xs, ys = np.meshgrid(np.arange(w) + 0.5, np.arange(h) + 0.5)
    xs, ys = xs + noise(w, h, seed + 5, 7) * 1.3, ys + noise(w, h, seed + 6, 7) * 1.3  # (no ruler-straight edges)
    d = []
    for px, py in pts:
        dx = np.abs((xs - px + w / 2) % w - w / 2)
        dy = np.abs((ys - py + h / 2) % h - h / 2)
        d.append((dx ** power + dy ** power) ** (1 / power))
    d = np.array(d)
    order = np.sort(d, 0)
    return (order[1] - order[0]) / 2, d.argmin(0), len(pts)


def slab_rows(w, spec):
    """Dressed slabs: rows of (height, [widths], offset), one under the other. The same fields as flags()."""
    h, n, y = sum(r[0] for r in spec), 0, 0
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    dist, ident = np.zeros((h, w)), np.zeros((h, w), int)
    for rh, widths, off in spec:
        x = off
        for bw in widths:
            u = (xs - x) % w
            inside = (ys >= y) & (ys < y + rh) & (u < bw)
            e = np.minimum(np.minimum(u, bw - 1 - u), np.minimum(ys - y, y + rh - 1 - ys)) + 0.5
            dist, ident = np.where(inside, e, dist), np.where(inside, n, ident)
            x += bw
            n += 1
        y += rh
    return dist, ident, n


def stone(dist, ident, n, seed, joint=1.8, edge=4.5, tint=0.13, wear=0.0):
    """Colour and height (0..1) of a paving from its joints' distances: dry stone beside the pillars' (wswamp2_1), so
    with its grain, its pits and cracks near black, its broken edges; `wear`: the hollows walked smooth."""
    h, w = dist.shape
    rnd = np.random.default_rng(seed)
    dist = dist + noise(w, h, seed + 1, 2.0) * 0.7 + noise(w, h, seed + 5, 0.8) * 0.15      # edges broken, not drawn
    crown = np.clip((dist - joint) / edge, 0, 1)
    crown = crown * crown * (3 - 2 * crown)
    level = rnd.uniform(-1, 1, n)[ident]                       # each stone a little higher or lower
    hollow = fbm(w, h, seed + 2, 22, 3)                        # worn hollows across a stone
    lumps = fbm(w, h, seed + 6, 7, 2)                          # the cut face's knobs, as on the pillars' blocks
    grain = fbm(w, h, seed + 3, 1.6, 2)
    pits = np.clip(fbm(w, h, seed + 4, 2.4, 2) - 1.9, 0, 1)
    crack = np.clip(1 - np.abs(noise(w, h, seed + 7, 9)) * 9, 0, 1) * (rnd.random(n) < 0.45)[ident]
    cut = np.clip(pits + 0.8 * crack, 0, 1.4)
    height = crown * (0.74 + 0.06 * level + 0.05 * hollow * (1 - wear) + (0.09 - 0.03 * wear) * lumps + 0.012 * grain
                      - 0.30 * cut)
    height = np.clip(height, 0, 1)
    hue = rnd.normal(0, 1, n)[ident]
    tone = (1 + tint * rnd.uniform(-1, 1, n)[ident]) * (1 + 0.15 * grain + 0.17 * lumps + 0.06 * hollow + 0.06 * wear)
    tone = np.clip(tone * mdt.bumps(height, 2.2), 0.12, 2.2) * (1 - 0.75 * np.clip(cut, 0, 1))
    col = lit(grey(w, h, STONE) + hue[..., None] * np.array((1.2, 0.0, -1.2)), tone)
    return mix(col, JOINT, np.clip((1 - crown) * 1.05, 0, 1)), height


def finer(a, seed, rough):
    """A tiling field at RELIEF times its size (smooth between the texels), with `rough` of grain finer than a texel."""
    h, w = a.shape
    f = np.fft.fft2(a)
    big = np.zeros((h * RELIEF, w * RELIEF), complex)
    for ys in (slice(0, h // 2), slice(-(h // 2), None)):
        for xs in (slice(0, w // 2), slice(-(w // 2), None)):
            big[ys, xs] = f[ys, xs]
    b = np.real(np.fft.ifft2(big)) * RELIEF * RELIEF
    return np.clip(b + rough * fbm(w * RELIEF, h * RELIEF, seed, 2.2, 2) * np.clip(b * 2.5, 0, 1), 0, 1)


def normals(height, depth):
    """RGBA: the bumps of a height field (RELIEF times the texture's size) `depth` texels deep; the height in the alpha."""
    z = height * depth * RELIEF
    dx = (np.roll(z, -1, 1) - np.roll(z, 1, 1)) / 2
    dy = (np.roll(z, -1, 0) - np.roll(z, 1, 0)) / 2
    n = np.dstack((-dx, dy, np.ones_like(z)))
    n /= np.sqrt((n * n).sum(-1, keepdims=True))
    a = 0.5 + 0.5 * height                                     # (the surface 255; as deep as pbr_generate.py's bound)
    return np.dstack((np.round((n * 0.5 + 0.5) * 255), np.round(a * 255))).clip(0, 255).astype(np.uint8)


def hubstone1():
    d, i, n = flags(256, 256, 9, 9, 4101, jitter=0.28)
    return stone(d, i, n, 4110, joint=0.2, edge=2.0, tint=0.13)


def hubstone2():
    # three slabs wide, seven courses: 64 units across at scale 0.5, the way's width
    d, i, n = slab_rows(128, [(36, [46, 40, 42], 0), (37, [38, 48, 42], 22), (36, [44, 36, 48], 6), (37, [50, 40, 38], 28),
                              (36, [40, 46, 42], 12), (37, [44, 44, 40], 34), (37, [36, 48, 44], 18)])
    return stone(d, i, n, 4210, joint=0.5, edge=2.2, tint=0.12, wear=0.6)


def hubstone3():
    d, i, n = slab_rows(128, [(32, [26, 25, 27, 24, 26], 0)])
    return stone(d, i, n, 4310, joint=0.5, edge=2.2, tint=0.14)


def hubdirt():
    w = h = 128
    d, i, n = flags(w, h, 4, 4, 4401, jitter=0.45)
    rnd = np.random.default_rng(4402)
    there = (rnd.random(n) < 0.6)[i] & (d > 2.5)              # the stones that show, the rest trodden over
    grain, lumps = fbm(w, h, 4403, 2.2, 3), fbm(w, h, 4404, 12, 3)
    height = np.clip(0.42 + 0.06 * grain + 0.09 * lumps, 0, 1)
    col = lit(grey(w, h, (36, 29, 23)), 1 + 0.14 * grain + 0.10 * lumps)
    col2, height2 = stone(np.where(there, d - 2.0, 0), i, n, 4410)
    k = np.clip((d - 2.5) / 2.0, 0, 1) * there
    height = height * (1 - k) + np.maximum(height2, height) * k
    col = col * (1 - k[..., None]) + col2 * k[..., None]
    return lit(col, 1 - 0.2 * np.clip(0.28 - 0.30 * lumps, 0, 0.8)), height


def hubwater():
    # broad drifts of the two blues and nothing else: the ripples, the moon and the rain on it are the game's to draw
    v = noise(256, 256, 71, 14)
    return np.where((v < np.quantile(v, 0.4))[..., None], (19.0, 19.0, 27.0), (19.0, 19.0, 31.0))


# name, builder, the bumps' depth in texels, .mat's specularity (times the gloss map) and hardness (times Blinn's 32)
GROUND = [("qvr_hubstone1", hubstone1, 5.0, 0.5, 0.6), ("qvr_hubstone2", hubstone2, 5.0, 0.5, 0.6),
          ("qvr_hubstone3", hubstone3, 5.0, 0.5, 0.6), ("qvr_hubdirt", hubdirt, 4.0, 0.3, 0.6)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--quake", default=mdt.make_assets.DEFAULT_QUAKE, help="the Quake folder (for its palette)")
    ap.add_argument("--sheet", help="also draw the textures, as in the WAD, into this PNG")
    args = ap.parse_args()
    palette = mdt.make_assets.read_palette(args.quake)
    quant, pal = mdt.Quantizer(palette), np.array(palette, np.uint8)
    lumps, tiles = [], []
    for name, draw, depth, specularity, hardness in GROUND:
        col, height = draw()
        none = np.zeros(height.shape, bool)
        lumps.append((name, mdt.miptex(name, col, none, quant)))
        picture = pal[quant(col, none).reshape(height.shape)]
        tiles.append((name, picture))
        base = os.path.join(MATS, name)
        Image.fromarray(picture).save(base + ".png", optimize=True)
        fine = finer(height, 4600 + len(lumps), 0.012)
        Image.fromarray(normals(fine, depth), "RGBA").save(base + "_norm.png", optimize=True)
        # dry: a little gloss on the knobs, none in joints and pits, as the pillars' stone (wet is the game's to add)
        gloss = np.clip(8 + 70 * np.clip(fine - 0.5, 0, 1), 0, 60)
        spec = np.dstack([np.round(gloss)] * 3).astype(np.uint8)
        Image.fromarray(spec).save(base + "_spec.png", optimize=True)
        with open(base + ".mat", "w", newline="\n") as f:
            f.write("{\n\tdiffusemap %s\n\thardness %.2f\n\tspecularity %.2f\n}\n" % (name, hardness, specularity))
        print("%-14s %s average %s" % (name, height.shape[::-1], np.round(picture.reshape(-1, 3).mean(0)).astype(int)))
    col = hubwater()
    none = np.zeros(col.shape[:2], bool)
    quant = mdt.Quantizer(palette, WATER_ENTRIES)
    lumps.append(("*qvr_hubwater", mdt.miptex("*qvr_hubwater", col, none, quant)))
    tiles.append(("*qvr_hubwater", pal[quant(col, none).reshape(none.shape)]))

    out, entries = bytearray(b"WAD2" + struct.pack("<ii", len(lumps), 0)), []
    for name, blob in lumps:
        entries.append((len(out), len(blob), name))
        out += blob
        out += b"\0" * (-len(out) % 4)
    directory = len(out)
    for pos, size, name in entries:
        out += struct.pack("<iiibbh16s", pos, size, size, 0x44, 0, 0, name.encode("latin1"))
    struct.pack_into("<i", out, 8, directory)
    with open(WAD, "wb") as f:
        f.write(out)
    print("wrote %s (%d textures, %d bytes)" % (os.path.relpath(WAD, ROOT), len(lumps), len(out)))
    if args.sheet:
        sheet = np.zeros((520, 5 * 264, 3), np.uint8)
        for k, (_, t) in enumerate(tiles):
            rep = np.tile(t, (512 // t.shape[0], 256 // t.shape[1], 1))
            sheet[:rep.shape[0], k * 264:k * 264 + 256] = rep
        Image.fromarray(sheet).save(args.sheet)


if __name__ == "__main__":
    main()
