#!/usr/bin/env python3
"""make_hubground_textures.py -- the hub's (vrstart's) own ground and water: dark flagstones that belong together, a
trodden earth path and a dark lake, all drawn here (nobody else's picture).

    python Misc/quakevr/make_hubground_textures.py [--quake <Quake folder>] [--sheet out.png]

- quakevr/wads/qvr_hubground.wad: the textures in Quake's palette (for vrstart_gen.py's compile; its .bsp embeds them):
    qvr_hubstone1   the terrace's flags: irregular, worn (256 x 256)
    qvr_hubstone2   the way to the arch and the bridge: dressed slabs, smoother where people walk (128 x 256)
    qvr_hubstone3   the terrace's border: a course of small setts (128 x 32)
    qvr_hubdirt     the paths: dark trodden earth, flat stones sunk in it (128 x 128)
    *qvr_hubwater   the lake: nearly black blue-green, little contrast (64 x 64)
- quakevr/textures_quetoo/qvr_hub*: each ground texture's material, read by the game's external maps (vr_extmaps.cpp;
  Quetoo's own files there are not touched): _norm.png (the bumps, the height in its alpha), _spec.png (how wet each
  texel is: the paving's stones under a film of water, the joints dry), .mat (how bright and how tight the shine, and
  `wet 1` for the paving), and the picture itself, which the game compares with the texture drawn.

The renderer's own sheen does the rest: a map compiled with -lux knows where its light comes from, so a wet stone
shines towards the fire or the moon that lights it, more the flatter one looks over it (`wet`: QVR_WORLD_FS_WET,
vr_glsl_world.h). Deterministic.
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

STONE = (13, 9, 6)       # one quarry: every stone texture's colour
JOINT = (4, 4, 4)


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
    """Colour, height (0..1), shine (0..1) and each texel's tilt of a paving from its joints' distances. It is wet all
    over: a film of water on the stones' crowns, which shines, broken by the joints and by worn patches, which don't."""
    h, w = dist.shape
    rnd = np.random.default_rng(seed)
    dist = dist + noise(w, h, seed + 1, 2.0) * 0.5
    crown = np.clip((dist - joint) / edge, 0, 1)
    crown = crown * crown * (3 - 2 * crown)
    level = rnd.uniform(-1, 1, n)[ident]                       # each stone a little higher or lower
    hollow = fbm(w, h, seed + 2, 22, 3)                        # worn hollows across a stone
    grain = fbm(w, h, seed + 3, 2.4, 3)
    pits = np.clip(noise(w, h, seed + 4, 1.6) - 2.1, 0, 1)
    height = crown * (0.80 + 0.07 * level + 0.05 * hollow * (1 - wear) + 0.018 * grain - 0.14 * pits)
    height = np.clip(height, 0, 1)
    hue = rnd.normal(0, 1, n)[ident]
    tone = (1 + tint * rnd.uniform(-1, 1, n)[ident]) * (1 + 0.09 * grain + 0.05 * hollow + 0.10 * wear)
    tone = tone * mdt.bumps(height, 1.1) * (1 - 0.35 * pits)
    col = lit(grey(w, h, STONE) + hue[..., None] * np.array((0.7, 0.0, -0.7)), tone)
    col = mix(col, JOINT, (1 - crown) * 0.92)
    # the film: thicker where the stone sank or is hollow, in broad soft patches (a fine grain here would sparkle)
    film = np.clip(0.55 - 0.26 * level - 0.20 * hollow + 0.30 * fbm(w, h, seed + 8, 40, 2), 0.06, 1) * crown ** 2
    # no two stones lie quite level: each throws the same fire back a little elsewhere
    tilt = rnd.normal(0, TILT, (n, 2))[ident]
    return col, height, film, tilt


def soft(a, times):
    """A field that tiles, blurred: `times` passes of 1 2 1 each way."""
    for _ in range(times):
        a = (np.roll(a, 1, 0) + 2 * a + np.roll(a, -1, 0)) / 4
        a = (np.roll(a, 1, 1) + 2 * a + np.roll(a, -1, 1)) / 4
    return a


def normals(height, depth, film, tilt=None):
    """RGBA: the bumps of a height field `depth` texels deep, the fine ones gone under the film of water, each stone
    tilted by `tilt`; the height in the alpha."""
    k = np.clip(film * 1.6, 0, 1)
    z = (height * (1 - k) + soft(height, 12) * k) * depth
    dx = (np.roll(z, -1, 1) - np.roll(z, 1, 1)) / 2
    dy = (np.roll(z, -1, 0) - np.roll(z, 1, 0)) / 2
    if tilt is not None:
        dx, dy = dx + tilt[..., 0] * k, dy + tilt[..., 1] * k
    n = np.dstack((-dx, dy, np.ones_like(z)))
    n /= np.sqrt((n * n).sum(-1, keepdims=True))
    a = 0.5 + 0.5 * height                                     # (the surface 255; as deep as pbr_generate.py's bound)
    return np.dstack((np.round((n * 0.5 + 0.5) * 255), np.round(a * 255))).clip(0, 255).astype(np.uint8)


def hubstone1():
    d, i, n = flags(256, 256, 9, 9, 4101, jitter=0.28)
    return stone(d, i, n, 4110, joint=0.7, edge=2.4, tint=0.13)


def hubstone2():
    # three slabs wide, seven courses: 64 units across at scale 0.5, the way's width
    d, i, n = slab_rows(128, [(36, [46, 40, 42], 0), (37, [38, 48, 42], 22), (36, [44, 36, 48], 6), (37, [50, 40, 38], 28),
                              (36, [40, 46, 42], 12), (37, [44, 44, 40], 34), (37, [36, 48, 44], 18)])
    return stone(d, i, n, 4210, joint=1.1, edge=2.8, tint=0.12, wear=0.6)


def hubstone3():
    d, i, n = slab_rows(128, [(32, [26, 25, 27, 24, 26], 0)])
    return stone(d, i, n, 4310, joint=1.5, edge=4.0, tint=0.14)


def hubdirt():
    w = h = 128
    d, i, n = flags(w, h, 4, 4, 4401, jitter=0.45)
    rnd = np.random.default_rng(4402)
    there = (rnd.random(n) < 0.6)[i] & (d > 2.5)              # the stones that show, the rest trodden over
    grain, lumps = fbm(w, h, 4403, 2.2, 3), fbm(w, h, 4404, 12, 3)
    height = np.clip(0.42 + 0.06 * grain + 0.09 * lumps, 0, 1)
    col = lit(grey(w, h, (36, 29, 23)), 1 + 0.14 * grain + 0.10 * lumps)
    col2, height2 = stone(np.where(there, d - 2.0, 0), i, n, 4410)[:2]
    col2 = lit(col2, 1.6)                                      # (dry, unlike the terrace's)
    k = np.clip((d - 2.5) / 2.0, 0, 1) * there
    height = height * (1 - k) + np.maximum(height2, height) * k
    col = col * (1 - k[..., None]) + col2 * k[..., None]
    damp = np.clip(0.28 - 0.30 * lumps, 0, 0.8)
    k = np.clip((damp - 0.45) / 0.5, 0, 1)
    return lit(col, 1 - 0.2 * damp), height, k * k * (3 - 2 * k), None


def hubwater():
    w = h = 64
    xs, ys = np.meshgrid(np.arange(w) / w * 2 * np.pi, np.arange(h) / h * 2 * np.pi)
    v = np.sin(xs + np.sin(ys) * 1.3) + np.sin(ys * 2 + np.sin(xs) * 1.2) + 0.6 * fbm(w, h, 4501, 7)
    return mix(grey(w, h, (7, 13, 18)), (16, 27, 35), v * 0.20 + 0.45)


# the sheen's colour: less green, so that a fire's stays orange and the arch's violet where they are strong
SHEEN = (1.0, 0.60, 0.76)
TILT = 0.07                                # a stone's slope, a typical one's

# name, builder, the bumps' depth in texels, .mat's specularity (times the wet map) and hardness (times Blinn's 32)
GROUND = [("qvr_hubstone1", hubstone1, 2.0, 2.40, 1.10), ("qvr_hubstone2", hubstone2, 1.8, 3.00, 0.88),
          ("qvr_hubstone3", hubstone3, 2.2, 2.21, 1.10), ("qvr_hubdirt", hubdirt, 2.6, 0.4, 1.0)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--quake", default=mdt.make_assets.DEFAULT_QUAKE, help="the Quake folder (for its palette)")
    ap.add_argument("--sheet", help="also draw the textures, as in the WAD, into this PNG")
    args = ap.parse_args()
    palette = mdt.make_assets.read_palette(args.quake)
    quant, pal = mdt.Quantizer(palette), np.array(palette, np.uint8)
    lumps, tiles = [], []
    for name, draw, depth, specularity, hardness in GROUND:
        col, height, shine, tilt = draw()
        none = np.zeros(height.shape, bool)
        lumps.append((name, mdt.miptex(name, col, none, quant)))
        picture = pal[quant(col, none).reshape(height.shape)]
        tiles.append((name, picture))
        base = os.path.join(MATS, name)
        Image.fromarray(picture).save(base + ".png", optimize=True)
        Image.fromarray(normals(height, depth, shine, tilt), "RGBA").save(base + "_norm.png", optimize=True)
        shine = 0.02 + 0.98 * shine
        spec = np.dstack([np.round(shine * 255 * k) for k in SHEEN]).clip(0, 255).astype(np.uint8)
        Image.fromarray(spec).save(base + "_spec.png", optimize=True)
        with open(base + ".mat", "w", newline="\n") as f:
            f.write("{\n\tdiffusemap %s\n\thardness %.2f\n\tspecularity %.2f\n%s}\n" % (
                name, hardness, specularity, "" if tilt is None else "\twet 1\n"))
        print("%-14s %s average %s" % (name, height.shape[::-1], np.round(picture.reshape(-1, 3).mean(0)).astype(int)))
    col = hubwater()
    none = np.zeros(col.shape[:2], bool)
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
