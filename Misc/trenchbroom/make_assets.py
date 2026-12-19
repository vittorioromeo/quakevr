#!/usr/bin/env python3
"""Makes the TrenchBroom assets that are ours: the game's icon and a small texture WAD.

    python Misc/trenchbroom/make_assets.py [--quake <Quake folder>] [--hub-buttons iron,stone,glass]

- Misc/trenchbroom/QuakeVR/Icon.png: the icon in TrenchBroom's game list (32x32).
- quakevr/wads/quakevr_dev.wad: the example map's textures, drawn here (grids at Quake VR's scale, trims, panels, a
  glowing strip, and the compiler's special textures), and the calibration room's spot (qvrc_pad). Neither id's textures nor any other game's data: a map made
  of them can be committed and shipped, and so can its .bsp (which embeds its textures).
- quakevr/textures/+0hub*.png, +ahub*.png, hub*off.png: the hub's buttons as the game draws them (hub_buttons.py; numpy and PIL).

The WAD's pixels are indices into Quake's palette, which is id's data: it is read from the player's own
id1/pak0.pak (the colours are matched to it), never copied into the repository.
"""

import argparse
import math
import os
import random
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
ICON = os.path.join(HERE, "QuakeVR", "Icon.png")
WAD = os.path.join(ROOT, "quakevr", "wads", "quakevr_dev.wad")
PICTURES = os.path.join(ROOT, "quakevr", "textures")
HUB_BUTTONS = "stone"  # the hub's buttons' styles made (hub_buttons.py STYLES); the map's: vrstart_gen.py TEXN "button"
DEFAULT_QUAKE = r"C:\Program Files (x86)\Steam\steamapps\common\Quake"


def read_palette(quake):
    for name in os.listdir(os.path.join(quake, "id1")):
        if name.lower() != "pak0.pak":
            continue
        with open(os.path.join(quake, "id1", name), "rb") as f:
            magic, off, size = struct.unpack("<4sii", f.read(12))
            f.seek(off)
            d = f.read(size)
            for i in range(0, size, 64):
                n = d[i:i + 56].split(b"\0")[0].decode("latin1").lower()
                if n == "gfx/palette.lmp":
                    pos, ln = struct.unpack("<ii", d[i + 56:i + 64])
                    f.seek(pos)
                    p = f.read(ln)
                    return [tuple(p[j:j + 3]) for j in range(0, 768, 3)]
    sys.exit("no gfx/palette.lmp in %s/id1/pak0.pak" % quake)


class Painter:
    """Draws in RGB, then maps to the palette: 0..223 for lit colours, 224..254 for fullbright ones."""

    def __init__(self, palette):
        self.pal = palette

    def index(self, rgb, fullbright=False):
        lo, hi = (224, 255) if fullbright else (0, 224)
        best, bd = 0, 1e9
        for i in range(lo, hi):
            p = self.pal[i]
            d = (p[0] - rgb[0]) ** 2 * 0.3 + (p[1] - rgb[1]) ** 2 * 0.59 + (p[2] - rgb[2]) ** 2 * 0.11
            if d < bd:
                best, bd = i, d
        return best


def clamp(v):
    return max(0, min(255, int(round(v))))


def shade(c, k):
    return tuple(clamp(x * k) for x in c)


def noise_field(w, h, seed, amp):
    rnd = random.Random(seed)
    return [[1.0 + (rnd.random() - 0.5) * amp for _ in range(w)] for _ in range(h)]


def tex_grid(w, h, base, line, major, step=16, major_step=64, seed=1, amp=0.10, bevel=True):
    """A surface with a line every step units and a stronger one every major_step (the scale grid)."""
    n = noise_field(w, h, seed, amp)
    img = []
    for y in range(h):
        row = []
        for x in range(w):
            c = shade(base, n[y][x])
            if x % major_step == 0 or y % major_step == 0:
                c = major
            elif x % step == 0 or y % step == 0:
                c = line
            elif bevel and (x % major_step == 1 or y % major_step == 1):
                c = shade(c, 1.12)
            row.append((c, False))
        img.append(row)
    return img


def tex_trim(w, h, base, stripe, seed=2):
    """Hazard trim: diagonal stripes between two dark edges."""
    n = noise_field(w, h, seed, 0.08)
    img = []
    for y in range(h):
        row = []
        for x in range(w):
            if y < 2 or y >= h - 2:
                c = (40, 38, 36)
            elif y == 2 or y == h - 3:
                c = (90, 86, 80)
            else:
                c = stripe if ((x + y) // 8) % 2 == 0 else base
                c = shade(c, n[y][x])
            row.append((c, False))
        img.append(row)
    return img


def tex_board(w, h, base, seed, plank=32):
    """Dressed boards with their grain up the picture (as id's wood), tiling: long faint streaks and few dark ones, so
    that words cut into them stay clear."""
    rnd = random.Random(seed)
    streak = [1.0 + (rnd.random() - 0.5) * 0.16 for _ in range(w)]
    tone = [1.0 + (rnd.random() - 0.5) * 0.10 for _ in range(w // plank)]
    marks = {}  # short darker or paler runs along the grain
    for _ in range(w * h // 90):
        x, y, k = rnd.randrange(w), rnd.randrange(h), rnd.choice((0.80, 0.86, 1.08))
        for i in range(rnd.randrange(5, 22)):
            marks[x, (y + i) % h] = k
    img = []
    for y in range(h):
        row = []
        for x in range(w):
            wander = int(1.5 + 1.5 * math.sin(2 * math.pi * (y / h + x // plank * 0.37)))  # the grain's slow bend
            k = streak[(x + wander) % w] * tone[x // plank] * marks.get((x, y), 1.0)
            at = x % plank
            k *= 0.50 if at == 0 else 1.10 if at == 1 else 0.86 if at == plank - 1 else 1.0  # the joint, its lit edge
            row.append((shade(base, k), False))
        img.append(row)
    return img


def tex_panel(w, h, face, frame, seed=3):
    n = noise_field(w, h, seed, 0.08)
    img = []
    for y in range(h):
        row = []
        for x in range(w):
            e = min(x, y, w - 1 - x, h - 1 - y)
            if e < 3:
                c = shade(frame, 0.7 + 0.1 * e)
            elif e == 3:
                c = (30, 28, 26)
            else:
                c = shade(face, n[y][x])
                # rivets
                for cx, cy in ((7, 7), (w - 8, 7), (7, h - 8), (w - 8, h - 8)):
                    if (x - cx) ** 2 + (y - cy) ** 2 <= 2:
                        c = shade(frame, 1.2)
            row.append((c, False))
        img.append(row)
    return img


def tex_light(w, h, glow, rim):
    """A glowing strip: fullbright in the middle, a lit metal rim."""
    img = []
    for y in range(h):
        row = []
        for x in range(w):
            e = min(x, y, w - 1 - x, h - 1 - y)
            if e < 3:
                row.append((shade(rim, 0.8 + 0.1 * e), False))
            else:
                k = 0.85 + 0.15 * math.cos((y - h / 2) / h * math.pi)
                row.append((shade(glow, k), True))
        img.append(row)
    return img


def tex_button(w, h, face):
    img = []
    for y in range(h):
        row = []
        for x in range(w):
            d = math.hypot(x - (w - 1) / 2, y - (h - 1) / 2)
            if d < w * 0.30:
                row.append((shade(face, 1.0 - d / w), True))
            elif d < w * 0.36:
                row.append(((50, 46, 42), False))
            else:
                row.append((shade((110, 104, 96), 1.0 - 0.3 * (d / w)), False))
        img.append(row)
    return img


def tex_special(w, h, a, b, label_rows=None):
    """Checkers for the compiler's special textures (never drawn in the game)."""
    img = []
    for y in range(h):
        row = []
        for x in range(w):
            row.append((a if ((x // 8) + (y // 8)) % 2 == 0 else b, False))
        img.append(row)
    return img


def tex_water(w, h, seed=5):
    img = []
    for y in range(h):
        row = []
        for x in range(w):
            v = 0.5 + 0.25 * math.sin(x / w * 2 * math.pi * 2 + math.sin(y / h * 2 * math.pi) * 1.5) \
                + 0.25 * math.sin(y / h * 2 * math.pi * 3)
            row.append(((clamp(20 + 30 * v), clamp(60 + 50 * v), clamp(70 + 60 * v)), False))
        img.append(row)
    return img


# ---- The calibration room's spot (qvrc_pad: Misc/quakevr/make_vrcalibration_map.py; the room's other textures are
# id's, from Misc/trenchbroom/make_id_wad.py).

def tex_pad(w, h, base, ring, seed):
    """The calibration spot: a dark disc with a glowing ring, a fainter inner ring and four ticks."""
    g = noise_field(w, h, seed, 0.06)
    cx = cy = (w - 1) / 2
    img = []
    for y in range(h):
        row = []
        for x in range(w):
            d = math.hypot(x - cx, y - cy) / (w / 2)
            a = math.atan2(y - cy, x - cx)
            c, full = shade(base, g[y][x] * (1.0 + 0.10 * (1 - d))), False
            if 0.80 <= d <= 0.87:
                c, full = ring, True
            elif 0.78 <= d < 0.80 or 0.87 < d <= 0.89:
                c = shade(ring, 0.45)
            elif 0.50 <= d <= 0.52:
                c, full = shade(ring, 0.75), True
            elif 0.56 <= d <= 0.74 and min(abs(math.sin(a)), abs(math.cos(a))) < 0.035:
                c, full = shade(ring, 0.85), True
            row.append((c, full))
        img.append(row)
    return img


def tex_target(w, h, seed=7):
    """A shooting target: a paper bullseye (rings, a red centre) pinned on a weathered board."""
    n = noise_field(w, h, seed, 0.12)
    img = []
    cx, cy = (w - 1) / 2, (h - 1) / 2
    for y in range(h):
        row = []
        for x in range(w):
            r = math.hypot(x - cx, y - cy) / (w / 2)
            if r > 0.88:
                grain = 0.85 + 0.15 * math.sin(y * 0.9 + math.sin(x * 0.3) * 2)
                c = shade((96, 72, 44), n[y][x] * grain)
            elif r < 0.12:
                c = shade((190, 30, 24), n[y][x])
            else:
                ring = int(r / 0.152)
                c = shade((222, 214, 190) if ring % 2 == 0 else (40, 36, 34), n[y][x])
                if abs(r - 0.152 * round(r / 0.152)) < 0.012:
                    c = (30, 28, 26)
            row.append((c, False))
        img.append(row)
    return img


def tex_lantern(w, h, seed=9):
    """A lantern's glass: warm flame light (fullbright, brightest low in the middle, where the flame is) behind an iron
    frame round the edge and a cross bar (lit metal)."""
    n = noise_field(w, h, seed, 0.10)
    img = []
    for y in range(h):
        row = []
        for x in range(w):
            e = min(x, y, w - 1 - x, h - 1 - y)
            if e < 2 or abs(y - h * 0.38) < 1:
                row.append((shade((70, 62, 54), (0.8 + 0.15 * e) * n[y][x]), False))
                continue
            r = math.hypot((x - (w - 1) / 2) / w, (y - h * 0.62) / h)
            k = max(0.55, 1.15 - 1.4 * r) * n[y][x]
            row.append((shade((255, 196, 110), k), True))
        img.append(row)
    return img


def tex_arrow(w, h, seed=21):
    """A painted floor or wall arrow ('{': the background transparent, palette index 255): a worn yellow arrow with a
    dark rim, pointing to the texture's top (minus V). Laid on a func_detail_illusionary sheet over a floor or a wall
    (vrtutorial_gen.py)."""
    n = noise_field(w, h, seed, 0.18)
    rnd = random.Random(seed)
    wear = [[rnd.random() for _ in range(w)] for _ in range(h)]

    def inside(x, y, grow):
        # the head: a triangle from y 4 (the tip) to y 30, 52 wide; the shaft: 20 wide down to y 60
        u, v = x + 0.5 - w / 2, y + 0.5
        if 4 - grow <= v <= 30 + grow and abs(u) <= (v - 4 + grow * 1.6) * 26 / 26 + grow:
            return True
        return 30 <= v <= 60 + grow and abs(u) <= 10 + grow

    img = []
    for y in range(h):
        row = []
        for x in range(w):
            if inside(x, y, 0):
                k = n[y][x] * (0.78 if wear[y][x] < 0.07 else 1.0)
                row.append((shade((232, 188, 36), k), False))
            elif inside(x, y, 2):
                row.append((shade((36, 32, 28), n[y][x]), False))
            else:
                row.append((None, False))
        img.append(row)
    return img


def tex_hazard(w, h, seed=22):
    """Hazard stripes: worn yellow and black diagonal bands (16 texels a pair), for the edges of obstacles and drops."""
    n = noise_field(w, h, seed, 0.14)
    rnd = random.Random(seed)
    img = []
    for y in range(h):
        row = []
        for x in range(w):
            band = ((x + y) // 16) % 2 == 0
            c = (214, 170, 30) if band else (34, 32, 30)
            if band and rnd.random() < 0.05:
                c = (150, 128, 70)
            e = min(x, y, w - 1 - x, h - 1 - y)
            row.append((shade(c, n[y][x]), False))
        img.append(row)
    return img


TEXTURES = [
    # name, builder
    ("qvr_floor", lambda: tex_grid(64, 64, (74, 72, 70), (60, 58, 56), (96, 88, 70), seed=11)),
    ("qvr_wall", lambda: tex_grid(64, 64, (98, 102, 108), (84, 88, 94), (70, 74, 80), seed=12, amp=0.06)),
    ("qvr_ceiling", lambda: tex_grid(64, 64, (56, 58, 62), (46, 48, 52), (40, 42, 46), seed=13, amp=0.06)),
    ("qvr_trim", lambda: tex_trim(64, 16, (40, 38, 36), (200, 150, 30))),
    ("qvr_panel", lambda: tex_panel(64, 64, (60, 64, 70), (150, 110, 60))),
    ("qvr_light", lambda: tex_light(32, 32, (255, 240, 200), (120, 116, 110))),
    ("qvr_button", lambda: tex_button(32, 32, (255, 90, 40))),
    ("*qvr_water", lambda: tex_water(64, 64)),
    ("clip", lambda: tex_special(64, 64, (120, 60, 140), (90, 40, 110))),
    ("skip", lambda: tex_special(64, 64, (200, 80, 160), (160, 60, 130))),
    ("trigger", lambda: tex_special(64, 64, (220, 130, 40), (180, 100, 30))),
    ("hint", lambda: tex_special(64, 64, (60, 140, 200), (40, 110, 170))),
    ("origin", lambda: tex_special(64, 64, (60, 160, 90), (40, 120, 70))),
    # the calibration room (Misc/quakevr/make_vrcalibration_map.py)
    ("qvrc_pad", lambda: tex_pad(128, 128, (47, 47, 47), (171, 231, 255), 26)),
    ("qvr_target", lambda: tex_target(64, 64)),
    # vrstart's lanterns (Misc/quakevr/maps/vrstart_gen.py)
    ("qvr_lantern", lambda: tex_lantern(32, 32)),
    # ... and the boards its words are cut into, paler and calmer than id's wood
    ("wood_sign", lambda: tex_board(64, 64, (82, 70, 53), 21)),
    ("wood_signdark", lambda: tex_board(64, 64, (34, 29, 22), 21)),  # (beside a fire, where wood_sign goes cream)
    # vrtutorial's painted arrows and hazard stripes (Misc/quakevr/maps/vrtutorial_gen.py)
    ("{qvr_arrow", lambda: tex_arrow(64, 64)),
    ("qvr_hazard", lambda: tex_hazard(64, 64)),
]


def mips(indices, w, h, pal):
    """Mip levels 0..3 by averaging colours (fullbright pixels stay fullbright)."""
    levels = [bytes(indices)]
    cur = [[pal[indices[y * w + x]] for x in range(w)] for y in range(h)]
    fb = [[indices[y * w + x] >= 224 for x in range(w)] for y in range(h)]
    clear = [[indices[y * w + x] == 255 for x in range(w)] for y in range(h)]  # a '{' texture's transparent texels
    cw, ch = w, h
    for _ in range(3):
        nw, nh = cw // 2, ch // 2
        nxt, nfb, nclear = [], [], []
        for y in range(nh):
            row, frow, crow = [], [], []
            for x in range(nw):
                quad = [(j, i) for j in (0, 1) for i in (0, 1)]
                solid = [(j, i) for j, i in quad if not clear[2 * y + j][2 * x + i]]
                if len(solid) < 2:  # mostly transparent: transparent
                    row.append(None)
                    frow.append(False)
                    crow.append(True)
                    continue
                px = [cur[2 * y + j][2 * x + i] for j, i in solid]
                f = sum(fb[2 * y + j][2 * x + i] for j, i in solid) * 2 >= len(solid)
                row.append(tuple(sum(p[k] for p in px) / len(px) for k in range(3)))
                frow.append(f)
                crow.append(False)
            nxt.append(row)
            nfb.append(frow)
            nclear.append(crow)
        cur, fb, clear, cw, ch = nxt, nfb, nclear, nw, nh
        levels.append((cur, fb))
    return levels


def build_wad(pal, textures):
    painter = Painter(pal)
    cache = {}

    def idx(rgb, full):
        if rgb is None:
            return 255  # transparent (a '{' texture)
        key = (rgb, full)
        if key not in cache:
            cache[key] = painter.index(rgb, full)
        return cache[key]

    lumps = []
    for name, make in textures:
        img = make()
        h, w = len(img), len(img[0])
        base = [idx(c, full) for row in img for (c, full) in row]
        data = [bytes(base)]
        levels = mips(base, w, h, pal)
        for cur, fb in levels[1:]:
            data.append(bytes(idx(None if c is None else tuple(clamp(v) for v in c), f)
                              for row, frow in zip(cur, fb) for c, f in zip(row, frow)))
        header = struct.pack("<16sII", name.encode("latin1"), w, h)
        offs, pos = [], 40
        for d in data:
            offs.append(pos)
            pos += len(d)
        lumps.append((name, header + struct.pack("<4I", *offs) + b"".join(data)))

    out = bytearray(b"WAD2" + struct.pack("<ii", len(lumps), 0))
    entries = []
    for name, blob in lumps:
        entries.append((len(out), len(blob), name))
        out += blob
        while len(out) % 4:
            out += b"\0"
    dir_ofs = len(out)
    for pos, size, name in entries:
        out += struct.pack("<iiibbh16s", pos, size, size, 0x44, 0, 0, name.encode("latin1"))
    struct.pack_into("<i", out, 8, dir_ofs)
    return bytes(out)


def build_icon():
    from PIL import Image, ImageDraw

    s = 256
    im = Image.new("RGBA", (s, s), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    d.rounded_rectangle((8, 8, s - 8, s - 8), radius=48, fill=(52, 30, 20, 255), outline=(150, 90, 40, 255), width=10)
    # A headset: the visor, its strap and two lenses.
    d.rounded_rectangle((34, 86, s - 34, 182), radius=34, fill=(196, 120, 48, 255))
    d.rectangle((20, 118, 40, 142), fill=(150, 90, 40, 255))
    d.rectangle((s - 40, 118, s - 20, 142), fill=(150, 90, 40, 255))
    d.ellipse((62, 104, 120, 162), fill=(40, 22, 14, 255))
    d.ellipse((s - 120, 104, s - 62, 162), fill=(40, 22, 14, 255))
    d.polygon([(112, 182), (144, 182), (128, 158)], fill=(52, 30, 20, 255))
    im.resize((32, 32), Image.LANCZOS).save(ICON)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--quake", default=DEFAULT_QUAKE, help="the Quake folder (for id1/pak0.pak's palette)")
    ap.add_argument("--hub-buttons", default=HUB_BUTTONS, help="the hub's buttons' styles, comma-separated (%(default)s)")
    args = ap.parse_args()
    pal = read_palette(args.quake)
    import hub_buttons
    textures = list(TEXTURES)
    for style in args.hub_buttons.split(","):
        for name, state in hub_buttons.frames(style):
            textures.append((name, lambda s=style, f=state: hub_buttons.wad_rows(s, f)))
        print("wrote quakevr/textures: %s" % ", ".join(hub_buttons.write_pictures(style, PICTURES)))
    os.makedirs(os.path.dirname(WAD), exist_ok=True)
    with open(WAD, "wb") as f:
        f.write(build_wad(pal, textures))
    print("wrote %s (%d textures)" % (os.path.relpath(WAD, ROOT), len(textures)))
    try:
        build_icon()
        print("wrote %s" % os.path.relpath(ICON, ROOT))
    except ImportError:
        print("no PIL: %s left as it is" % os.path.relpath(ICON, ROOT))


if __name__ == "__main__":
    main()
