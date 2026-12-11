"""vrarms_check.py <eyeshots dir> -- vrarms_test.sh's pixels (vrarms, ROUND28).

The run's last six eye pairs (vr_eyeshot: each shot's left and right eye), in the order taken:
  1 the default body, 2 its gadget shrunk, 3 only hands (vr_body_mode 0), 4 his body calibration (shoulders_back 10),
  5 his calibration with the wrist gadget shrunk, 6 his calibration with only hands.
Per eye: the arms and torso (1 against 3, 4 against 6) cover at least ARMS of the view's lower 60%, his calibration's
at least half the default body's (before the fix: only the hands, his arms 10 m behind him); the wrist gadget (1
against 2, 4 against 5) at least GADGET of the view. A difference counts where a 3x3 block differs by over 25.
Prints `vrarms: PASS|FAIL ...` lines; the shell counts them.
"""
import glob, os, sys

import numpy as np
from PIL import Image

ARMS = 0.03
GADGET = 0.02

shots_dir = sys.argv[1]
files = sorted(glob.glob(os.path.join(shots_dir, "*.png")), key=lambda p: (os.path.getmtime(p), p))[-12:]


def say(ok, what):
    print("vrarms: %s %s" % ("PASS" if ok else "FAIL", what))


if len(files) < 12:
    say(False, "six eye pairs saved (found %d images in %s)" % (len(files), shots_dir))
    sys.exit(0)

# Each shot's pair: its two names sorted (_L before _R).
pairs = [sorted(files[i : i + 2]) for i in range(0, 12, 2)]
print("vrarms: eyes " + " ".join(os.path.basename(p[0]) for p in pairs))
frames = [[np.asarray(Image.open(p).convert("RGB")).astype(np.int16) for p in pair] for pair in pairs]


def diff(a, b, eye):
    d = np.abs(frames[a][eye] - frames[b][eye]).max(axis=2) > 25
    h, w = d.shape
    core = np.ones((h - 2, w - 2), dtype=bool)
    for dy in range(3):
        for dx in range(3):
            core &= d[dy : dy + h - 2, dx : dx + w - 2]
    out = np.zeros_like(d)
    out[1 : h - 1, 1 : w - 1] = core
    return out


for eye, name in ((0, "left eye"), (1, "right eye")):
    arms = diff(0, 2, eye)
    h = arms.shape[0]
    a_def = float(arms[h * 4 // 10 :].mean())
    a_his = float(diff(3, 5, eye)[h * 4 // 10 :].mean())
    g_his = float(diff(3, 4, eye).mean())
    g_def = float(diff(0, 1, eye).mean())
    say(a_def >= ARMS, "%s: the default body's arms drawn (%.3f of the lower view)" % (name, a_def))
    say(a_his >= ARMS and a_his >= 0.5 * a_def,
        "%s: his calibration (shoulders_back 10): the arms drawn (%.3f of the lower view, default %.3f)"
        % (name, a_his, a_def))
    say(g_def >= GADGET, "%s: the default body's wrist gadget drawn (%.4f of the view)" % (name, g_def))
    say(g_his >= GADGET, "%s: his calibration: the wrist gadget drawn (%.4f of the view)" % (name, g_his))
