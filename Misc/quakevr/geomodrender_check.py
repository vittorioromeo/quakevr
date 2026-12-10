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


if len(shots) < 4:
    say(False, "four screenshots taken (found %d in %s)" % (len(shots), shots_dir))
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


before, before_fb, after, after_fb = (stats(middle(p)) for p in shots)
print("%s: middle box -- before mean %.1f std %.1f dark %.2f; fullbright mean %.1f std %.1f dark %.2f" % ((label,) + before + before_fb))
print("%s: middle box -- after  mean %.1f std %.1f dark %.2f; fullbright mean %.1f std %.1f dark %.2f" % ((label,) + after + after_fb))
say(after[2] < before[2] + 0.2,
    "the crater is not a black void (dark pixels %.2f, the wall's before %.2f)" % (after[2], before[2]))
say(after[0] >= 0.4 * before[0], "the crater is lit (mean %.1f, the wall's %.1f)" % (after[0], before[0]))
say(after_fb[2] < 0.1, "fullbright: the crater's faces drawn (dark pixels %.2f)" % after_fb[2])
say(after_fb[1] >= 0.5 * before_fb[1] and after_fb[1] >= 6.0,
    "fullbright: the crater shows texture (luminance spread %.1f, the wall's %.1f)" % (after_fb[1], before_fb[1]))
