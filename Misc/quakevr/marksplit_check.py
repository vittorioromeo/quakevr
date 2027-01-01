"""marksplit_check.py <run log> <its pictures' folder> -- marksplit_test.sh's eye pictures of a run ("Wrote eyeshots/<map>_NNN_[LR].png" in its
log), four a view: 0 split, 1 whole, 2 split again, 3 no marks drawn. Prints each view's largest difference of a channel
and the pixels over 3 (split against whole; split against split again: the scene's own; whole against no marks: the
marks'); its last line "same" when every view's split and whole differ by 3 at most in every pixel but 0.001% of them
(the two programs' rounding: the PC's own GLSL gives 0, the ES profile's up to 3) and its marks show, else "differs"."""
import re
import sys

import numpy as np
from PIL import Image

shots = []
for m in re.finditer(r"Wrote eyeshots/(\w+_\d+_[LR]\.png)", open(sys.argv[1], errors="replace").read()):
    if m.group(1) not in shots:
        shots.append(m.group(1))
eyes = {"L": [], "R": []}
for s in shots:
    eyes[s[-5]].append(s)


def load(p):
    return np.asarray(Image.open(sys.argv[2] + "/" + p).convert("RGB")).astype(int)


good = bool(shots)
for eye, names in eyes.items():
    if sys.argv[3:] == ["torch"]:
        if len(names) != 2:
            good = False
            continue
        wall, cut = map(load, names)
        # Allow a moving flame, loose chips and the hole itself. Losing
        # light on the surrounding rectangle darkened ~2% of each eye.
        darker = (wall[:, :, 0] - cut[:, :, 0] > 96).mean()
        print("eye %s: %.3f%% much darker after impact" % (eye, 100 * darker))
        good = good and darker < 0.01
        continue
    if not names or len(names) % 4:
        print("eye %s: %d pictures" % (eye, len(names)))
        good = False
    for v in range(0, len(names) - 3, 4):
        a, b, c, d = (load(n) for n in names[v:v + 4])
        line = []
        for what, x, y in (("split/whole", a, b), ("split/split", a, c), ("whole/no marks", b, d)):
            diff = np.abs(x - y).max(axis=2)
            line.append((what, int(diff.max()), int((diff > 3).sum()), int((diff > 24).sum())))
        print("eye %s view %d: " % (eye, v // 4) + "; ".join("%s largest %d, %d pixels over 3, %d over 24" % t for t in line))
        good = good and line[0][2] <= a.shape[0] * a.shape[1] * 1e-5 and line[2][3] > 200
print("same" if good else "differs")
