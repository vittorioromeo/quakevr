"""teleportrender_check.py <screenshots dir> <label> -- teleportrender_test.sh's pixels (teleportrender, ROUND28).

The run's last six screenshots (flat), in the order taken, each spot with and without the player's own models
(vr_portals_debug_hide_own) -- the gates on, as he plays:
  A in front of a skill gate (start: sides 0-2, y 1384, back to back with the hub's gate, side 3, y 1448), facing it;
  C in front of the hub's gate, facing it;
  B in the hub, the skill gates behind.
Weapons drawn at A and C: the own models cover at least 3.5% of the lower middle of the view, where the guns are
(after the fix about 6%; before it the guns were carried off through the gate behind the one in front, only the
bayonet mounts left: 1-2%). Nothing in front at B: the own models change nothing in the middle of the view above the guns
(before the fix the body's shoulders were drawn where the skill gate leads: two shapes floating ahead).
A difference counts where a 3x3 block differs by over 25 (the drifting dust motes and the visor's shimmer left out).
Prints `<label>: PASS|FAIL ...` lines; the shell counts them.
"""
import glob, os, sys

import numpy as np
from PIL import Image

shots_dir, label = sys.argv[1], sys.argv[2]
shots = sorted(glob.glob(os.path.join(shots_dir, "*.png")), key=os.path.getmtime)[-6:]


def say(ok, what):
    print("%s: %s %s" % (label, "PASS" if ok else "FAIL", what))


if len(shots) < 6:
    say(False, "six screenshots taken (found %d in %s)" % (len(shots), shots_dir))
    sys.exit(0)

frames = [np.asarray(Image.open(p).convert("RGB")).astype(np.int16) for p in shots]


def own(i):
    """Where the own models are drawn: the pair's difference, eroded by a 3x3 block."""
    d = np.abs(frames[i] - frames[i + 1]).max(axis=2) > 25
    h, w = d.shape
    out = np.zeros_like(d)
    core = np.ones((h - 2, w - 2), dtype=bool)
    for dy in range(3):
        for dx in range(3):
            core &= d[dy : dy + h - 2, dx : dx + w - 2]
    out[1 : h - 1, 1 : w - 1] = core
    return out


def guns(m):
    h, w = m.shape
    return float(m[h * 45 // 100 :, w // 5 : w * 4 // 5].mean())


a, c, b = own(0), own(2), own(4)
for m, spot in ((a, "facing a skill gate"), (c, "facing the hub's gate")):
    say(guns(m) >= 0.035, "%s: the weapons drawn (own models cover %.3f of the lower middle)" % (spot, guns(m)))
h, w = b.shape
middle = float(b[h // 4 : h // 2, w * 42 // 100 : w * 58 // 100].mean())
say(middle < 0.002,
    "in the hub, the skill gates behind: none of the body drawn ahead (%.4f of the view's middle is own models)"
    % middle)
