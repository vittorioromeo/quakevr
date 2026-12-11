"""brushgrow_check.py <screenshots dir> <label> -- brushgrow_test.sh's pixels (brushgrow, ROUND28).

The run's last six screenshots, in the order taken: lit, lit 2 frames later (the control: what the frames alone
change, the lights' styles, the liquids), lit after the brush reserve grew (vr_brush_grow) 2 frames later still;
then the same three under r_lightmap 1 (the lightmap alone) about a second growth. A growth in place keeps the world's
lightmap rows and vertices and makes the texture taller: the frame after it must look as the frames before it. Prints
`<label>: PASS|FAIL ...` lines; the shell counts them.
"""
import glob, os, sys

import numpy as np
from PIL import Image

shots_dir, label = sys.argv[1], sys.argv[2]
# (the run's six by write time, then in the order taken: their names; the writes are async, so mtimes can swap)
shots = sorted(sorted(glob.glob(os.path.join(shots_dir, "*.png")), key=os.path.getmtime)[-6:])


def say(ok, what):
    print("%s: %s %s" % (label, "PASS" if ok else "FAIL", what))


if len(shots) < 6:
    say(False, "6 screenshots taken (found %d in %s)" % (len(shots), shots_dir))
    sys.exit(0)


def load(path):
    """The frame's middle box (a third of each side: the crater; the hands, the HUD and the torches outside it)."""
    img = np.asarray(Image.open(path).convert("RGB")).astype(np.int32)
    h, w = img.shape[:2]
    return img[h // 3 : 2 * h // 3, w // 3 : 2 * w // 3]


def changed(a, b):
    """The share of pixels whose channels differ by more than 24 in all (of 765), and the mean difference."""
    d = np.abs(a - b).sum(axis=2)
    return float((d > 24).mean()), float(d.mean())


for name, (s0, s1, s2) in (("lit", shots[0:3]), ("lightmap", shots[3:6])):
    a, b, c = load(s0), load(s1), load(s2)
    if a.shape != b.shape or b.shape != c.shape:
        say(False, "%s: the shots the same size" % name)
        continue
    ctrl_share, ctrl_mean = changed(a, b)
    grow_share, grow_mean = changed(b, c)
    print("%s: %s: control %.4f%% of pixels changed (mean %.3f), across the growth %.4f%% (mean %.3f)"
          % (label, name, ctrl_share * 100.0, ctrl_mean, grow_share * 100.0, grow_mean))
    # (a scene that moves by itself -- vrstart's water, flames, smoke -- changes up to twice its control's share:
    # 1.2-2.2% between two frames of vrstart without a growth; a broken lightmap or slot changes 60% and more)
    room = max(0.002, ctrl_share)
    say(grow_share <= ctrl_share + room and grow_mean <= ctrl_mean + max(0.5, ctrl_mean * 0.5),
        "%s: the frame across the growth changed no more than the control's frames (%.4f%% vs %.4f%%, +%.2f%% allowed)"
        % (name, grow_share * 100.0, ctrl_share * 100.0, room * 100.0))
    say(float(c.max()) > 16.0, "%s: the frame after the growth is drawn (not black)" % name)
