#!/usr/bin/env python3
"""zfix_static_shots.py <screenshot dir> <label> [<picture out>] - zfix_static_test.sh's image measure on vrzfix.

Of the newest 3 screenshots, oldest first: W (no entities drawn: the bare wall), F0 (gl_zfix 0), F1 (gl_zfix 1), the
same view. The static entities (make_vrzfix_map.py: proud, decal, thin, left to right; glass and flush, in the wall's
own plane, lose to the wall and never show) are found in F0, where nothing is pushed back: the columns that differ from
W, in the rows the middle one spans (so the hands or a weapon lower in the view, and the flat screen's holsters at the
picture's edges, are left out). For each it prints

  <label> <name>: seen0 <pixels differing from W in F0> seen1 <the same in F1> moved <pixels differing F0 to F1>

and then "<label> found <n>". With a third argument: W, F0 and F1's band of rows, enlarged, one under another, as a
picture (PNG; needs Pillow, left out without it).
"""
import glob
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pixdiff_ab import read_png  # noqa: E402

NAMES = ("proud", "decal", "thin", "glass", "flush")
THRESH = 24  # a channel's difference that counts (the frames are not bit-equal: dither, exposure)


def differs(a, b, i):
    return abs(a[i] - b[i]) > THRESH or abs(a[i + 1] - b[i + 1]) > THRESH or abs(a[i + 2] - b[i + 2]) > THRESH


def main():
    files = sorted(glob.glob(os.path.join(sys.argv[1], "*.png")), key=os.path.getmtime)[-3:]
    label = sys.argv[2]
    (w, h, pw), (_, _, p0), (_, _, p1) = (read_png(f) for f in files)

    # (the view is level: the wall's band lies about the picture's middle, the entity in the middle of it)
    rows = [y for y in range(h * 3 // 10, h * 7 // 10)
            if sum(differs(pw, p0, (y * w + x) * 3) for x in range(w * 7 // 20, w * 13 // 20)) >= 2]
    if not rows:
        print("%s found 0" % label)
        return
    # (the longest run of such rows nearest the middle: the wall's band)
    runs, start = [], rows[0]
    for a, b in zip(rows, rows[1:] + [None]):
        if b != a + 1:
            runs.append((start, a))
            start = b
    y0, y1 = max(runs, key=lambda r: (r[1] - r[0], -abs((r[0] + r[1]) / 2 - h / 2)))

    cols = [x for x in range(w * 2 // 25, w * 23 // 25) if any(differs(pw, p0, (y * w + x) * 3) for y in range(y0, y1 + 1))]
    spans, start = [], cols[0]
    for a, b in zip(cols, cols[1:] + [None]):
        if b is None or b > a + 6:  # (a gap of up to 6 columns inside one: an alpha-tested texture's holes)
            spans.append((start, a))
            start = b
    counts = []
    for (x0, x1) in spans:
        seen0 = seen1 = moved = 0
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                i = (y * w + x) * 3
                seen0 += differs(pw, p0, i)
                seen1 += differs(pw, p1, i)
                moved += differs(p0, p1, i)
        counts.append((seen0, seen1, moved))
    # (an entity is a patch of the wall: a thing a fifth of the largest's pixels or less, a hand's marker, is none)
    least = max(c[0] for c in counts) / 5
    counts = [c for c in counts if c[0] > least]
    for name, c in zip(NAMES, counts):
        print("%s %s: seen0 %d seen1 %d moved %d" % ((label, name) + c))
    print("%s found %d (rows %d-%d of %d, %d wide)" % (label, len(counts), y0, y1, h, w))

    if len(sys.argv) > 3:
        try:
            from PIL import Image
        except ImportError:
            return
        pad = 6
        top, bottom = max(0, y0 - pad), min(h, y1 + 1 + pad)
        scale = max(1, 1920 // w)
        strips = [Image.frombytes("RGB", (w, h), bytes(p)).crop((0, top, w, bottom)).resize((w * scale, (bottom - top) * scale), Image.NEAREST)
                  for p in (pw, p0, p1)]
        out = Image.new("RGB", (w * scale, sum(s.height for s in strips) + 4 * (len(strips) - 1)), (255, 0, 255))
        y = 0
        for s in strips:
            out.paste(s, (0, y))
            y += s.height + 4
        out.save(sys.argv[3])


if __name__ == "__main__":
    main()
