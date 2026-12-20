"""Builds the two shortcuts' icons: the Quake VR icon with a badge in its lower right corner, a headset (Play in VR) or a
monitor (Play on Flat Screen). Windows/QuakeVR-VR.ico and Windows/QuakeVR-Flat.ico, shipped beside the exe
(package-quakevr.ps1) and set on the shortcuts by Setup (ShortcutPlanner.cs).

Usage: python Misc/quakevr/make_mode_icons.py [--sheet sheet.png]

The logo's sizes are make_exe_icon.py's. The badges are drawn here, light on a dark plate with a light rim (so it shows on
any wallpaper): up to 24 pixels from the pixel maps below, each pixel placed, the badge larger for its icon and with
fewer details; from 32 up as shapes drawn 8 times larger and scaled down. --sheet: every size of both, real pixels and
enlarged, on a light and a dark background. Needs Pillow with WebP support.
"""
import os
import sys

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import make_exe_icon  # noqa: E402

ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
LOGO = os.path.join(ROOT, "docs", "images", "quakevr-unleashed-icon.webp")
OUT = {"headset": os.path.join(ROOT, "Windows", "QuakeVR-VR.ico"), "monitor": os.path.join(ROOT, "Windows", "QuakeVR-Flat.ico")}
SIZES = make_exe_icon.SIZES
PLATE = (18, 14, 16, 255)
RIM = (236, 226, 208, 255)
LIGHT = (255, 250, 240, 255)

# The glyphs pixel by pixel ('#': light), for the icons up to the size they are listed under.
PIXELS = {
    "headset": {
        20: [".#######.",
             "#########",
             "#########",
             "#########",
             "###...###",
             ".##...##."],
        24: ["..#########..",
             ".#.........#.",
             "#############",
             "#############",
             "#############",
             "#############",
             "#####...#####",
             ".###.....###."],
    },
    "monitor": {
        20: ["#########",
             "#.......#",
             "#.......#",
             "#.......#",
             "#########",
             "....#....",
             "..#####.."],
        24: ["#############",
             "#...........#",
             "#...........#",
             "#...........#",
             "#...........#",
             "#...........#",
             "#############",
             "......#......",
             "...#######..."],
    },
}


def pixel_badge(kind, size):
    """The small icons' badge: the glyph's pixels on its plate (a pixel of margin, no rim: it would take the glyph's room)."""
    rows = PIXELS[kind][min(k for k in PIXELS[kind] if k >= size)]
    w, h = len(rows[0]) + 2, len(rows) + 2
    im = Image.new("RGBA", (w, h), PLATE)
    for x, y in ((0, 0), (w - 1, 0), (0, h - 1), (w - 1, h - 1)):
        im.putpixel((x, y), (0, 0, 0, 0))
    for y, row in enumerate(rows):
        for x, c in enumerate(row):
            if c == "#":
                im.putpixel((x + 1, y + 1), LIGHT)
    return im


def headset(d, box):
    """A headset from the front: the visor, wide, with its nose notch, and the strap's loop behind it."""
    x0, y0, x1, y1 = box
    w, h = x1 - x0, y1 - y0
    X = lambda v: x0 + w * v
    Y = lambda v: y0 + h * v
    thick = max(1, round(w * 0.085))
    d.rounded_rectangle([X(0.09), Y(0.14), X(0.91), Y(0.75)], radius=w * 0.22, outline=LIGHT, width=thick)
    d.rounded_rectangle([X(0.0), Y(0.36), X(1.0), Y(0.86)], radius=w * 0.14, fill=LIGHT)
    d.polygon([(X(0.33), Y(0.87)), (X(0.43), Y(0.67)), (X(0.57), Y(0.67)), (X(0.67), Y(0.87))], fill=PLATE)


def monitor(d, box):
    """A monitor: a frame around a dark screen, its neck and its foot."""
    x0, y0, x1, y1 = box
    w, h = x1 - x0, y1 - y0
    X = lambda v: x0 + w * v
    Y = lambda v: y0 + h * v
    d.rounded_rectangle([X(0.0), Y(0.10), X(1.0), Y(0.74)], radius=w * 0.07, fill=LIGHT)
    d.rounded_rectangle([X(0.10), Y(0.10) + w * 0.10, X(0.90), Y(0.74) - w * 0.10], radius=w * 0.02, fill=PLATE)
    d.rectangle([X(0.43), Y(0.74), X(0.57), Y(0.88)], fill=LIGHT)
    d.rounded_rectangle([X(0.24), Y(0.84), X(0.76), Y(0.94)], radius=w * 0.04, fill=LIGHT)


def shape_badge(kind, size):
    """The larger icons' badge: a share of the icon that shrinks as it grows."""
    share = 0.56 if size <= 32 else 0.50 if size <= 48 else 0.46 if size <= 64 else 0.42
    side, s = round(size * share), 8
    big = side * s
    im = Image.new("RGBA", (big, big), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    rim = s * max(1, round(size / 64))
    d.rounded_rectangle([0, 0, big - 1, big - 1], radius=big * 0.2, fill=RIM)
    d.rounded_rectangle([rim, rim, big - 1 - rim, big - 1 - rim], radius=big * 0.2 - rim, fill=PLATE)
    inset = rim + big * (0.10 if size <= 48 else 0.13)
    box = (inset, inset, big - inset, big - inset)
    if kind == "headset":
        headset(d, box)
    else:
        monitor(d, box)
    return im.resize((side, side), Image.Resampling.LANCZOS)


def badge(kind, size):
    return pixel_badge(kind, size) if size <= 24 else shape_badge(kind, size)


def frame(logo, kind, size):
    im = make_exe_icon.make_frame(logo, size)
    b = badge(kind, size)
    im.alpha_composite(b, (size - b.width, size - b.height))
    return im


def sheet(frames, path):
    shown = (16, 24, 32, 48, 64, 128, 256)
    rows = []
    for bg in ((238, 238, 240, 255), (30, 32, 38, 255)):
        for kind in ("headset", "monitor"):
            by = {f.width: f for f in frames[kind]}
            row = Image.new("RGBA", (1900, 272), bg)
            x = 8
            for s in shown:
                row.alpha_composite(by[s], (x, 8))
                x += s + 12
            x += 20
            for s, scale in ((16, 12), (24, 9), (32, 7), (48, 5)):
                big = by[s].resize((s * scale, s * scale), Image.Resampling.NEAREST)
                row.alpha_composite(big, (x, 8))
                x += big.width + 16
            rows.append(row)
    out = Image.new("RGBA", (rows[0].width, sum(r.height for r in rows)))
    y = 0
    for r in rows:
        out.paste(r, (0, y))
        y += r.height
    out.convert("RGB").save(path)


def main():
    logo = Image.open(LOGO).convert("RGBA")
    if logo.width != logo.height:
        side = max(logo.size)
        square = Image.new("RGBA", (side, side), (0, 0, 0, 0))
        square.paste(logo, ((side - logo.width) // 2, (side - logo.height) // 2))
        logo = square
    frames = {kind: [frame(logo, kind, s) for s in SIZES] for kind in OUT}
    for kind, path in OUT.items():
        make_exe_icon.write_ico(frames[kind], path)
        print("wrote", os.path.relpath(path, ROOT), [f.width for f in frames[kind]])
    if "--sheet" in sys.argv:
        sheet(frames, sys.argv[sys.argv.index("--sheet") + 1])


if __name__ == "__main__":
    main()
