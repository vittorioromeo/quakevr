"""geomodsmall_check.py <screenshots dir> <log> <label> <bores> -- geomodsmall_test.sh's pixels (geomodslot, ROUND28).

The run's last 3 x <bores> screenshots, in the order taken: each bore's spot twice before it (30 frames apart: what
moves on its own -- water, sky, flames -- changes between them and is left out) and once after it, from the same place,
fullbright (flat: the frame is the view). The log's "geomodsmall: wall at <d> units, fov <fov_x>" (vr_geomodsmall_test
aim) and "geomodsmall: bore <shape> r <radius>" lines (one a bore) give the hole's size in pixels about the frame's
middle (the view looks at the spot): a small carve changes the frame within its hole only. A slot (the wall's face
gone the hole's width up and down it: geomodslot) changes it far outside. Prints `<label>: PASS|FAIL ...` lines.
"""
import glob, math, os, re, sys

import numpy as np
from PIL import Image

shots_dir, log_path, label, bores_n = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])


def say(ok, what):
    print("%s: %s %s" % (label, "PASS" if ok else "FAIL", what))


def load(path):
    return np.asarray(Image.open(path).convert("RGB")).astype(np.int32)


def grow(mask, n):
    """The mask grown by n pixels (each way: a square)."""
    out = mask.copy()
    for _ in range(n):
        g = out.copy()
        g[1:, :] |= out[:-1, :]
        g[:-1, :] |= out[1:, :]
        g[:, 1:] |= out[:, :-1]
        g[:, :-1] |= out[:, 1:]
        out = g
    return out


shots = sorted(glob.glob(os.path.join(shots_dir, "*.png")), key=os.path.getmtime)[-3 * bores_n :]
log = open(log_path, encoding="utf-8", errors="replace").read().replace("\r", "")
walls = re.findall(r"geomodsmall: wall at ([0-9.]+) units, fov ([0-9.]+)", log)
bores = re.findall(r"geomodsmall: bore (\w+) r ([0-9.]+)", log)
if len(shots) < 3 * bores_n or len(walls) < bores_n or len(bores) < bores_n:
    say(False, "%d bores' shots, walls and bores (found %d shots, %d walls, %d bores)" % (bores_n, len(shots), len(walls), len(bores)))
    sys.exit(0)
walls, bores = walls[-bores_n:], bores[-bores_n:]

for i in range(bores_n):
    still, before, after = load(shots[3 * i]), load(shots[3 * i + 1]), load(shots[3 * i + 2])
    h, w = before.shape[:2]
    dist, fov = float(walls[i][0]), float(walls[i][1])
    shape, radius = bores[i][0], float(bores[i][1])
    # the hole's radius in pixels at the spot (the frame's middle), and the room a slanted or tilted hole takes
    r_px = radius / (dist * math.tan(math.radians(fov) / 2.0)) * (w / 2.0)
    keep_r = 1.6 * r_px + 6.0
    ys, xs = np.mgrid[0:h, 0:w]
    rr = np.hypot(xs - w / 2.0, ys - h / 2.0)
    # the middle half of the frame (the HUD's corners and the hands are not the wall's), outside the hole's room, less
    # what moved on its own between the two shots before
    moving = grow(np.abs(before - still).sum(axis=2) > 30, 3)
    box = (xs > w * 0.25) & (xs < w * 0.75) & (ys > h * 0.25) & (ys < h * 0.75)
    out = box & (rr > keep_r) & ~moving
    changed = (np.abs(after - before).sum(axis=2) > 60) & out
    n, m = int(changed.sum()), int(out.sum())
    cy, cx = np.nonzero(changed)
    reach = (max(abs(cy - h / 2.0).max(), abs(cx - w / 2.0).max()) / r_px) if n else 0.0
    what = "bore %d (%s r %.2f, %.0f units off, the hole %.0f px): %d of %d pixels outside the hole changed" % (
        i + 1, shape, radius, dist, r_px, n, m)
    if n:
        what += " (reaching %.1f hole radii out)" % reach
    if int(moving[box].sum()):
        what += ", %d moving on their own left out" % int((moving & box).sum())
    say(n <= max(20, m // 2000), what + " (want next to none: no slot)")
    hole = (np.abs(after - before).sum(axis=2) > 60) & (rr <= r_px * 0.7)
    say(int(hole.sum()) > 0.1 * math.pi * (r_px * 0.7) ** 2, "bore %d: the hole itself seen (%d pixels changed in it)" % (i + 1, int(hole.sum())))
