"""ragspring_plot.py -- plots of test 264's per-frame traces (vr_agrunt_test 264 with scratch2 1: `rsptrace:` lines).

Usage: python ragspring_plot.py out.png before.txt [after.txt]
Each panel a case (rows: the rigs, columns: step, firing, moving): the gun's line off you (deg, top, 0..60) and its hand's
height (units about its mean, bottom, +-10), before in light colours, after in dark; ticks at its shots. PIL only.
"""
import sys
from PIL import Image, ImageDraw

RIGS = ["grunt rifle", "enforcer rifle", "crossbow knight"]
SCENES = ["step", "firing", "moving"]
W, H = 420, 260
T = 3.0


def load(path):
    cases = {}
    for line in open(path, encoding="utf-8", errors="replace"):
        i = line.find("rsptrace:")
        if i < 0:
            continue
        w = line[i + 9:].split()
        if len(w) < 11:
            continue
        c = int(w[0])
        cases.setdefault(c, []).append((float(w[1]), float(w[2]), float(w[9]), int(w[10])))
    return cases


def panel(d, x0, y0, rows, err_col, z_col):
    if not rows:
        return
    zs = [r[2] for r in rows]
    zm = sum(zs) / len(zs)
    top_h, bot_h = 150, 80
    pts = [(x0 + 30 + r[0] / T * (W - 40), y0 + 20 + top_h - min(r[1], 60.0) / 60.0 * top_h) for r in rows]
    d.line(pts, fill=err_col, width=2)
    zb = y0 + 20 + top_h + 10 + bot_h / 2
    pts = [(x0 + 30 + r[0] / T * (W - 40), zb - max(-10.0, min(10.0, r[2] - zm)) / 10.0 * (bot_h / 2)) for r in rows]
    d.line(pts, fill=z_col, width=2)
    last = rows[0][3]
    for r in rows:
        if r[3] != last:
            x = x0 + 30 + r[0] / T * (W - 40)
            d.line([(x, y0 + 20), (x, y0 + 32)], fill=err_col, width=2)
            last = r[3]


def main():
    out, files = sys.argv[1], sys.argv[2:]
    img = Image.new("RGB", (W * 3, H * 3 + 20), "white")
    d = ImageDraw.Draw(img)
    colours = [((150, 170, 230), (150, 210, 150)), ((20, 40, 160), (20, 120, 20))]
    for k, f in enumerate(files):
        cases = load(f)
        for c, rows in cases.items():
            r, s = divmod(c, 3)
            panel(d, s * W, r * H, rows, *colours[k if len(files) > 1 else 1])
    for r in range(3):
        for s in range(3):
            x0, y0 = s * W, r * H
            d.rectangle([x0, y0, x0 + W - 1, y0 + H - 1], outline=(180, 180, 180))
            d.text((x0 + 4, y0 + 4), "%s, %s" % (RIGS[r], SCENES[s]), fill="black")
            for deg in (0, 10, 20, 40, 60):
                y = y0 + 20 + 150 - deg / 60.0 * 150
                d.line([(x0 + 26, y), (x0 + 30, y)], fill="black")
                d.text((x0 + 2, y - 5), str(deg), fill="black")
            d.text((x0 + 2, y0 + 205), "z", fill="black")
    d.text((4, H * 3 + 4), "gun off you deg (blue), hand height +-10 u (green), 3 s; light: " +
           (files[0] if len(files) > 1 else "") + "  dark: " + files[-1], fill="black")
    img.save(out)


if __name__ == "__main__":
    main()
