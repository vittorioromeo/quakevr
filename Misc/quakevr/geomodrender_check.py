"""geomodrender_check.py <screenshots dir> <log> <label> -- geomodrender_test.sh's pixels (geomodfix, ROUND28).

The run's last four screenshots, in the order taken: the wall before the blast (lit, then fullbright), the crater after
it from the same place (lit, fullbright). The middle of the frame (the crater: the view looks at the blast's point) is
judged against the wall before: a crater drawn has its pieces' texture and light there, a void (the pieces not drawn:
the world cut away, nothing in its place) is black. Prints `<label>: PASS|FAIL ...` lines; the shell counts them.
"""
import glob, os, sys

import numpy as np
from PIL import Image

shots_dir, log_path, label = sys.argv[1], sys.argv[2], sys.argv[3]
shots = sorted(glob.glob(os.path.join(shots_dir, "*.png")), key=os.path.getmtime)[-4:]


def say(ok, what):
    print("%s: %s %s" % (label, "PASS" if ok else "FAIL", what))


need = 2 if sys.argv[4:5] in (["--floor"], ["--same"]) else 4
if len(shots) < need:
    say(False, "%d screenshots taken (found %d in %s)" % (need, len(shots), shots_dir))
    sys.exit(0)


def middle(path):
    """The frame's middle box (a third of each side; a VR frame's left eye: the composed shot's left half)."""
    img = np.asarray(Image.open(path).convert("RGB")).astype(np.float32)
    h, w = img.shape[:2]
    if w > 2 * h:  # (two eyes side by side: the left one)
        w //= 2
        img = img[:, :w]
    return img[h // 3 : 2 * h // 3, w // 3 : 2 * w // 3]


def stats(box):
    lum = box @ np.array([0.299, 0.587, 0.114], dtype=np.float32)
    dark = float((box.max(axis=2) < 12.0).mean())
    return float(lum.mean()), float(lum.std()), dark


def left_eye(path):
    img = np.asarray(Image.open(path).convert("RGB")).astype(np.float32)
    h, w = img.shape[:2]
    return img[:, : w // 2] if w > 2 * h else img


def crater_shape(before_img, after_img, grid=96):
    """geomodsquares: the changed region round the frame's middle (the crater), on a coarse grid: its fill of its own
    bounding box and its fullest edge band. A crater is roundish (fill well under 1, no edge band full); a box-sized
    square (a promoted brush retextured, relit or cut whole) fills its box, its edges straight rows of change.
    Returns (fill, band, cells, box w, box h) or None when nothing changed there."""
    h, w = before_img.shape[:2]
    gh = max(8, grid * h // w)
    lum = np.array([0.299, 0.587, 0.114], dtype=np.float32)

    def small(img):
        im = Image.fromarray(np.clip(img @ lum, 0, 255).astype(np.uint8))
        return np.asarray(im.resize((grid, gh), Image.BOX)).astype(np.float32)

    changed = np.abs(small(after_img) - small(before_img)) > 18.0
    # (the HUD's corners and the hands at the bottom are not the wall's: the middle 70% x 72% only)
    keep = np.zeros_like(changed)
    keep[int(gh * 0.08) : int(gh * 0.80), int(grid * 0.15) : int(grid * 0.85)] = True
    changed &= keep
    ys, xs = np.nonzero(changed)
    if len(ys) == 0:
        return None
    # the changed cells joined (4-neighbours) to the changed cell nearest the middle
    k = int(np.argmin((ys - gh // 2) ** 2 + (xs - grid // 2) ** 2))
    seen = np.zeros_like(changed)
    stack = [(int(ys[k]), int(xs[k]))]
    seen[stack[0]] = True
    while stack:
        y, x = stack.pop()
        for ny, nx in ((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)):
            if 0 <= ny < gh and 0 <= nx < grid and changed[ny, nx] and not seen[ny, nx]:
                seen[ny, nx] = True
                stack.append((ny, nx))
    ys, xs = np.nonzero(seen)
    box = seen[ys.min() : ys.max() + 1, xs.min() : xs.max() + 1]
    bh, bw = box.shape
    t, s = max(1, bh // 8), max(1, bw // 8)
    band = max(float(box[:t].mean()), float(box[-t:].mean()), float(box[:, :s].mean()), float(box[:, -s:].mean()))
    return float(box.mean()), band, int(seen.sum()), bw, bh


def judge_shape(what, before_img, after_img):
    r = crater_shape(before_img, after_img)
    if r is None:
        say(False, "%s: the crater changed the frame's middle" % what)
        return
    fill, band, cells, bw, bh = r
    # (the fill only: a small crater's 1/8 edge band is one row of cells, easily full. The pieces' check in the engine
    # -- vr_geomod_test squares: every face on the wall the wall's texture -- is what tells a square from a crater; this
    # one only a whole box-sized patch filled)
    say(cells < 12 or fill < 0.88,
        "%s: the crater is round, not a box-sized square (%d cells in %dx%d, fill %.2f, fullest edge band %.2f)"
        % (what, cells, bw, bh, fill, band))


if len(sys.argv) > 4 and sys.argv[4] == "--pairs":
    # (calibration: each named image a before|after pair side by side, as scratch contact sheets)
    for p in sys.argv[5:]:
        img = np.asarray(Image.open(p).convert("RGB")).astype(np.float32)
        half = img.shape[1] // 2
        judge_shape(os.path.basename(p), img[:, :half], img[:, half : 2 * half])
    sys.exit(0)

if len(sys.argv) > 8 and sys.argv[4] == "--same":
    # darksquare: an untouched part of a wall beside a carve (--same x0 y0 x1 y1, shares of the frame), the last two shots
    # under r_lightmap 1 from one place: as light as before the carve.
    x0, y0, x1, y1 = (float(v) for v in sys.argv[5:9])
    a, b = (left_eye(p) @ np.array([0.299, 0.587, 0.114], dtype=np.float32) for p in shots[-2:])
    h, w = a.shape
    box = (slice(int(h * y0), int(h * y1)), slice(int(w * x0), int(w * x1)))
    ma, mb = float(a[box].mean()), float(b[box].mean())
    ratio = mb / max(ma, 1.0)
    say(0.95 <= ratio <= 1.05, "r_lightmap 1: the untouched wall beside the hole as light as it was (%.1f, after %.1f: x%.2f)"
        % (ma, mb, ratio))
    sys.exit(0)

if len(sys.argv) > 4 and sys.argv[4] == "--floor":
    # geomoddraw: the e2m1 floor case, its last two shots under r_lightmap 1 from one place (his view: the rocket into
    # the floor at his feet): before the blast, then 600 frames after it settled. The crater's cell -- the box round the
    # frame's middle and below it, where the blast's pieces lie from there -- as light as the floor it replaced was:
    # its mean luminance against the same box's before. The "dark square": the map lights' shadows of the cell's own
    # group of pieces fell on the pieces (x0.72 of before at 600 frames, darker with time). Too bright is wrong too (the bake's fill).
    a, b = (left_eye(p) @ np.array([0.299, 0.587, 0.114], dtype=np.float32) for p in shots[-2:])
    h, w = a.shape
    box = (slice(int(h * 0.36), int(h * 0.84)), slice(int(w * 0.33), int(w * 0.67)))
    ma, mb = float(a[box].mean()), float(b[box].mean())
    ratio = mb / max(ma, 1.0)
    print("%s: floor -- the crater's cell: before %.1f, after %.1f (x%.2f)" % (label, ma, mb, ratio))
    say(ratio >= 0.85, "r_lightmap 1: the crater's cell no darker than the floor was (x%.2f; the dark square: x0.72)" % ratio)
    say(ratio <= 1.25, "r_lightmap 1: the crater's cell no brighter than the floor was by a quarter (x%.2f)" % ratio)
    sys.exit(0)

before, before_fb, after, after_fb = (stats(middle(p)) for p in shots)
print("%s: middle box -- before mean %.1f std %.1f dark %.2f; fullbright mean %.1f std %.1f dark %.2f" % ((label,) + before + before_fb))
print("%s: middle box -- after  mean %.1f std %.1f dark %.2f; fullbright mean %.1f std %.1f dark %.2f" % ((label,) + after + after_fb))
say(after[2] < before[2] + 0.2,
    "the crater is not a black void (dark pixels %.2f, the wall's before %.2f)" % (after[2], before[2]))
say(after[0] >= 0.4 * before[0], "the crater is lit (mean %.1f, the wall's %.1f)" % (after[0], before[0]))
say(after_fb[2] < 0.1, "fullbright: the crater's faces drawn (dark pixels %.2f)" % after_fb[2])
judge_shape("lit", left_eye(shots[0]), left_eye(shots[2]))
judge_shape("fullbright", left_eye(shots[1]), left_eye(shots[3]))
say(after_fb[1] >= 0.5 * before_fb[1] and after_fb[1] >= 6.0,
    "fullbright: the crater shows texture (luminance spread %.1f, the wall's %.1f)" % (after_fb[1], before_fb[1]))
