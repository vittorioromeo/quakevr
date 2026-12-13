"""swingpath_sheet.py <out.png> <old label> <new label> [log folder] [prefix] -- the swing path sheet, drawn with PIL
(ROUND28 "swings3"; swingpath.py is the matplotlib one).

Reads the logs of `vr_rigstudio_test_swingpath 14,16 1` (its `SWP|kind|class|pose|step|time|hand|tip|goal hand|goal
tip` lines, the subject's own space: x forward, y left, z up; and its `worst off its plane` lines), one log a subject
and label named `<prefix>_<label>_<spawn>_<weapon>.log` (prefix `sw3`), and draws for each subject (a row) and strike
the weapon tip's path as the pose sends it, from the front (y, z) and from the side (x, z): the old blend (red) under
the new straight way (blue), dots at the keys' steps left out, with the worst distance of the tip from one plane
between two keys (units), old -> new.
"""
import glob
import os
import re
import sys

from PIL import Image, ImageDraw, ImageFont

out, old, new = sys.argv[1], sys.argv[2], sys.argv[3]
folder = sys.argv[4] if len(sys.argv) > 4 else "."
prefix = sys.argv[5] if len(sys.argv) > 5 else "sw3"
NAMES = {"monster_vr_grunt": "grunt", "monster_vr_enforcer": "enforcer", "monster_vr_knight": "knight",
         "monster_vr_hknight": "death knight"}
WPN = {"13": "sword", "2": "axe"}
POSES = [(14, "overhead"), (16, "horizontal")]
CELL, LEFT, TOP, PAD = 132, 78, 30, 8


def read(path):
    tips, worst = {}, {}
    for line in open(path, encoding="utf-8", errors="replace"):
        line = line.strip()
        if line.startswith("SWP|"):
            f = line.split("|")
            if len(f) < 10:
                continue
            try:
                p = [float(v) for v in f[9].split()]
            except ValueError:
                continue
            if len(p) == 3:
                tips.setdefault(int(f[3]), []).append(p)
        m = re.search(r"pose (\d+): worst off its plane ([0-9.]+)", line)
        if m:
            worst[int(m.group(1))] = float(m.group(2))
    return tips, worst


subjects = []
for path in sorted(glob.glob(os.path.join(folder, "%s_%s_*.log" % (prefix, new)))):
    name = os.path.basename(path)[len("%s_%s_" % (prefix, new)):-4]
    other = os.path.join(folder, "%s_%s_%s.log" % (prefix, old, name))
    if os.path.exists(other) and read(path)[0]:
        subjects.append((name, other, path))
order = list(NAMES)
subjects.sort(key=lambda s: (order.index(s[0].rsplit("_", 1)[0]) if s[0].rsplit("_", 1)[0] in order else 9, s[0]))
if not subjects:
    sys.exit("no logs %s_%s_*.log with %s_%s_*.log in %s" % (prefix, new, prefix, old, folder))
try:
    font = ImageFont.truetype("arial.ttf", 11)
    small = ImageFont.truetype("arial.ttf", 10)
except OSError:
    font = small = ImageFont.load_default()
W, H = LEFT + 4 * CELL, TOP + len(subjects) * CELL + 16
im = Image.new("RGB", (W, H), (255, 255, 255))
d = ImageDraw.Draw(im)
for c, (label, view) in enumerate([("overhead, front", 0), ("overhead, side", 1), ("horizontal, front", 0), ("horizontal, side", 1)]):
    d.text((LEFT + c * CELL + 6, 4), label, fill=(0, 0, 0), font=font)
d.text((6, 4), "tip as sent", fill=(90, 90, 90), font=small)
d.text((6, 16), "old", fill=(215, 40, 40), font=small)
d.text((30, 16), "new", fill=(30, 70, 220), font=small)
for r, (name, po, pn) in enumerate(subjects):
    spawn, wpn = name.rsplit("_", 1)
    to, wo = read(po)
    tn, wn = read(pn)
    y0 = TOP + r * CELL
    d.text((6, y0 + 6), NAMES.get(spawn, spawn), fill=(0, 0, 0), font=font)
    d.text((6, y0 + 20), WPN.get(wpn, wpn), fill=(0, 0, 0), font=font)
    for pi, (pose, pname) in enumerate(POSES):
        if pose in wo and pose in wn:
            d.text((6, y0 + 40 + 26 * pi), pname, fill=(90, 90, 90), font=small)
            d.text((6, y0 + 52 + 26 * pi), "%.2f -> %.2f" % (wo[pose], wn[pose]), fill=(0, 0, 0), font=small)
        pts = to.get(pose, []) + tn.get(pose, [])
        if not pts:
            continue
        for vi in range(2):
            x0 = LEFT + (pi * 2 + vi) * CELL
            d.rectangle([x0, y0, x0 + CELL - 1, y0 + CELL - 1], outline=(200, 200, 200))
            h = [p[1] if vi == 0 else p[0] for p in pts]
            v = [p[2] for p in pts]
            span = max(max(h) - min(h), max(v) - min(v), 1.0)
            sc = (CELL - 2 * PAD) / span
            cx, cy = (max(h) + min(h)) / 2, (max(v) + min(v)) / 2

            def xy(p, x0=x0, y0=y0, vi=vi, sc=sc, cx=cx, cy=cy):
                hh = p[1] if vi == 0 else p[0]
                # (front: the subject's left to the viewer's right; side: forward to the right; up is up)
                return (x0 + CELL / 2 + (hh - cx) * sc, y0 + CELL / 2 - (p[2] - cy) * sc)

            for tips, col, wd in ((to.get(pose, []), (215, 40, 40), 2), (tn.get(pose, []), (30, 70, 220), 2)):
                if len(tips) > 1:
                    d.line([xy(p) for p in tips], fill=col, width=wd)
            d.text((x0 + 4, y0 + CELL - 14), "%.0f u" % span, fill=(150, 150, 150), font=small)
d.text((6, H - 14), "numbers: the tip's worst distance off one plane between two keys, units, old -> new", fill=(90, 90, 90), font=small)
im.save(out, optimize=True)
print("wrote %s (%d x %d, %d subjects)" % (out, W, H, len(subjects)))
