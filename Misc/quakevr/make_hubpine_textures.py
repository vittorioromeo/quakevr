#!/usr/bin/env python3
"""make_hubpine_textures.py -- the hub's (vrstart's) pines: bark, needles and a ragged bough, all drawn here.

    python Misc/quakevr/make_hubpine_textures.py [--quake <Quake folder>] [--sheet out.png]

Writes quakevr/wads/qvr_hubpine.wad (for vrstart_gen.py's compile; its .bsp embeds them), in Quake's palette:
    qvr_pinebark    old bark: long cracked plates (64 x 64, tiles)
    qvr_pineneedle  hanging clumps of needles, for solid faces (64 x 64, tiles)
    {qvr_pinebough  a bough from above, its tip at the top, its outline ragged (48 x 96, cut out)
    {qvr_pinetwig   the same for the small boughs near a pine's top (16 x 32, cut out)
Deterministic.
"""
import argparse
import math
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

WAD = os.path.join(ROOT, "quakevr", "wads", "qvr_hubpine.wad")

BARK = (60, 45, 32)      # (as dark, and cracked no deeper, than the hub's logs: id's cliff2_1)
CRACK = (24, 17, 10)
# id's olive, darker than its grass, with a dry needle here and there. (Not a blue-green: the game raises the light to
# a power, each colour by itself, and under the hub's bluish moon it would turn cyan.)
DEEP = (15, 15, 2)       # between the needles
NEEDLE = (43, 44, 7)     # old needles...
FRESH = (78, 79, 12)     # ...and the tips
DRY = (62, 46, 24)
WOOD = (52, 38, 26)


def bark():
    w = h = 64
    xs, ys = np.meshgrid(np.arange(w), np.arange(h))
    warp = noise(w, h, 6101, 9, (1.0, 0.45)) * 2.6
    ridge = np.abs(((xs + warp) / w * 6 + 0.5) % 1 - 0.5) * 2             # 0 in a long crack, 1 on a plate
    across = np.clip(noise(w, h, 6102, 2.6, (0.35, 1.0)) - 1.2, 0, 1)     # plates broken across
    height = np.clip(ridge * 1.7 - across * 1.2, 0, 1)
    grain = fbm(w, h, 6103, 2.2, 3, (1.0, 0.4))
    col = lit(grey(w, h, BARK), (0.62 + 0.45 * height) * (1 + 0.13 * grain) * mdt.bumps(height, 0.8))
    return mix(col, CRACK, np.clip(1 - height * 2.2, 0, 1) * 0.85)


def strokes(w, h, seed, count, long, wrap, where):
    """Needles drawn one over another, the lower (later) over the upper: (how fresh each texel is or -1 for none)."""
    rnd = np.random.default_rng(seed)
    tone = np.full((h, w), -1.0)
    for k in range(count):
        got = where(rnd, k / count)
        if got is None:
            continue
        x, y, a = got
        ln, base = long * rnd.uniform(0.6, 1.1), rnd.uniform(0.0, 0.45)
        for s in np.arange(0, ln, 0.5):
            px, py = int(math.floor(x + math.cos(a) * s)), int(math.floor(y + math.sin(a) * s))
            if wrap:
                px, py = px % w, py % h
            elif not (0 <= px < w and 0 <= py < h):
                break
            tone[py, px] = base + 0.55 * s / ln
    return tone


def colour(tone, seed):
    h, w = tone.shape
    t = np.clip(tone, 0, 1)
    col = mix(grey(w, h, DEEP), NEEDLE, np.clip(t * 2.2, 0, 1))
    col = mix(col, FRESH, np.clip(t * 1.5 - 0.75, 0, 1))
    col = lit(col, 1 + 0.10 * fbm(w, h, seed, 6, 2))
    dry = (np.random.default_rng(seed + 1).random((h, w)) < 0.07) & (t > 0.15)
    col[dry] = np.array(DRY) * (0.55 + 0.9 * t[dry])[:, None]
    return col


def needles():
    w = h = 64

    def where(rnd, k):
        row = int(k * 8)                                       # eight rows of clumps, hanging one over the other
        c = rnd.integers(0, 5)
        cx = (c + 0.5 * (row % 2) + 0.5) * w / 5
        return cx + rnd.normal(0, 1.2), row * 8 + rnd.uniform(-1, 1), math.pi / 2 + rnd.uniform(-0.95, 0.95)

    return colour(strokes(w, h, 6201, 900, 11, True, where), 6202)


def bough(w, h, seed, count, long):
    """A bough seen from above, the stem up the middle (its root at the picture's foot, the tip at its head): side twigs
    sweeping to the tip, each a clump of needles. The outline stays inside the brush's (vrstart_gen.py's bough(): a kite,
    widest at 0.55 of its length from the tip), so that needles end it and not the brush's straight edge."""
    wide = 0.55 * h

    def half(y):  # the kite's half-width at a row
        return (w / 2) * max(0.0, y / wide if y < wide else 1 - (y - wide) / (h - wide))

    twigs = max(7, h // 11)

    def where(rnd, k):
        y0 = h * (1.0 - k * 0.97)                              # from the root to the tip: the tip's lie on top
        t = round(y0 / h * twigs) / twigs * h                  # the twig it belongs to
        side = 1 if rnd.random() < 0.5 else -1
        u = rnd.random() ** 0.8
        reach = half(t) * (0.58 if int(t / h * twigs + 0.5) % 3 == (side > 0) else 0.90)
        x = w / 2 + side * u * max(reach - (long * 0.35 if w > 16 else 0), 0.5)
        y = t - u * reach * 0.55 + rnd.uniform(-1.5, 1.5)
        return x, y, -math.pi / 2 + side * (0.95 + rnd.uniform(-0.75, 0.6))

    tone = strokes(w, h, seed, count, long, False, where)
    # the needles past the kite go, each texel row a little further in or out; the root stays whole (the trunk hides it)
    ys, xs = np.mgrid[0:h, 0:w]
    edge = np.array([half(y) for y in range(h)])[:, None] - 1.0 - np.abs(noise(w, h, seed + 3, 1.3)) * w * 0.035
    tone[(np.abs(xs + 0.5 - w / 2) > np.maximum(edge, 1.5)) & (ys < h * 0.93)] = -1
    col = colour(tone, seed + 1)
    stem = np.zeros((h, w), bool)
    stem[int(h * 0.30):, w // 2 - (1 if w < 48 else 2):w // 2 + 1] = True
    rnd = np.random.default_rng(seed + 2)
    stem &= rnd.random((h, w)) < 0.55
    col[stem] = WOOD
    return col, (tone < 0) & ~stem


def cutout_miptex(name, img, clear, quant):
    """A '{' texture: palette index 255 where clear; a smaller level's texel is clear if most of its four are."""
    h, w = clear.shape
    data, cur, gone = [], img, clear
    for level in range(4):
        idx = quant(cur, np.zeros(gone.shape, bool)).reshape(gone.shape)
        data.append(np.where(gone, 255, idx).astype(np.uint8).tobytes())
        if level < 3:
            k = (~gone)[..., None].astype(float)
            def four(a):
                return a[0::2, 0::2] + a[1::2, 0::2] + a[0::2, 1::2] + a[1::2, 1::2]
            n = four(k)
            cur, gone = four(cur * k) / np.maximum(n, 1), n[..., 0] < 2
    offs, pos = [], 40
    for d in data:
        offs.append(pos)
        pos += len(d)
    return struct.pack("<16sII4I", name.encode("latin1"), w, h, *offs) + b"".join(data)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--quake", default=mdt.make_assets.DEFAULT_QUAKE, help="the Quake folder (for its palette)")
    ap.add_argument("--sheet", help="also draw the textures, as in the WAD, into this PNG")
    args = ap.parse_args()
    palette = mdt.make_assets.read_palette(args.quake)
    quant, pal = mdt.Quantizer(palette), np.array(palette, np.uint8)
    lumps, tiles = [], []
    for name, got in (("qvr_pinebark", bark()), ("qvr_pineneedle", needles()),
                      ("{qvr_pinebough", bough(48, 96, 6301, 1100, 9)),
                      ("{qvr_pinetwig", bough(16, 32, 6401, 420, 5))):
        col, clear = got if isinstance(got, tuple) else (got, np.zeros(got.shape[:2], bool))
        blob = (cutout_miptex if name[0] == "{" else mdt.miptex)(name, col, clear, quant)
        lumps.append((name, blob))
        picture = pal[quant(col, np.zeros(clear.shape, bool)).reshape(clear.shape)]
        print("%-15s %s average %s, %d%% clear" % (name, clear.shape[::-1],
                                                   np.round(picture[~clear].mean(0)).astype(int), 100 * clear.mean()))
        picture[clear] = (120, 60, 140)
        tiles.append(picture)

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
        sheet = np.zeros((128, len(tiles) * 136, 3), np.uint8)
        for k, t in enumerate(tiles):
            rep = np.tile(t, (128 // t.shape[0], max(1, 128 // t.shape[1]) if k < 2 else 1, 1))
            sheet[:rep.shape[0], k * 136:k * 136 + rep.shape[1]] = rep
        Image.fromarray(sheet).resize((sheet.shape[1] * 3, 384), Image.NEAREST).save(args.sheet)


if __name__ == "__main__":
    main()
