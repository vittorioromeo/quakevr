"""legs_strip.py <out.png> <label>=<log> [<label>=<log> ...]: frame strips of the legs from vr_legs_test strip's
`legstrip` lines (legs, archive/ROUND26.md "legs"): for each log, walking and running, the legs seen from the side (along the
way, up) and from above (along the way, across), every second frame of the first second drawn over each other at its
place in the world, the left leg blue and the right red, older frames fainter. A planted foot that holds shows as one
dark footprint; one that skates smears along the floor."""
import sys
from PIL import Image, ImageDraw

SCALE = 90  # pixels a metre
W, H = 1500, 170


def load(path):
    # (the console wraps long lines: read the words after each `legstrip`)
    rows = {}
    words = open(path, encoding='utf-8', errors='replace').read().split()
    for i, w in enumerate(words):
        if w != 'legstrip' or i + 28 > len(words):
            continue
        try:
            v = [float(x) for x in words[i + 3:i + 28]]
        except ValueError:
            continue
        rows.setdefault(words[i + 1], []).append([(v[j], v[j + 1], v[j + 2]) for j in range(0, 24, 3)])
    return rows


def panel(frames, title, view):
    img = Image.new('RGB', (W, H), 'white')
    d = ImageDraw.Draw(img)
    d.text((6, 4), title, fill='black')
    frames = frames[:36]
    for k, f in enumerate(frames):
        fade = 0.25 + 0.75 * k / max(1, len(frames) - 1)
        for side, base in ((0, (40, 90, 220)), (1, (220, 50, 40))):
            col = tuple(int(255 - (255 - c) * fade) for c in base)
            pts = f[side * 4:side * 4 + 4]
            if view == 'side':
                xy = [(20 + p[0] * SCALE, H - 15 - p[2] * SCALE) for p in pts]
            else:
                xy = [(20 + p[0] * SCALE, H / 2 - p[1] * SCALE * 1.6) for p in pts]
            d.line(xy, fill=col, width=2)
            d.ellipse([xy[2][0] - 2, xy[2][1] - 2, xy[2][0] + 2, xy[2][1] + 2], fill=col)
    if view == 'side':
        d.line([(0, H - 15), (W, H - 15)], fill=(150, 150, 150))
    return img


def main():
    out = sys.argv[1]
    panels = []
    for arg in sys.argv[2:]:
        label, path = arg.split('=', 1)
        rows = load(path)
        for phase in ('walk', 'run'):
            if phase in rows:
                for view in ('side', 'top'):
                    panels.append(panel(rows[phase], '%s %s, from the %s' % (label, phase, 'side' if view == 'side' else 'top'), view))
    sheet = Image.new('RGB', (W, H * len(panels)), 'white')
    for i, p in enumerate(panels):
        sheet.paste(p, (0, i * H))
    sheet.save(out)
    print('wrote', out, len(panels), 'panels')


main()
