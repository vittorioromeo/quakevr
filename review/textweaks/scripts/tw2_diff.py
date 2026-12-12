"""tw2_diff.py <tagA> <tagB> [...more pairs]: whole-image compare of scratch/cmp's shots: pixels that differ, the most by."""
import glob
import os
import sys

import numpy as np
from PIL import Image

D = "C:/OHWorkspace/qvr-agents/fs6base/scratch/cmp/"
args = sys.argv[1:]
for a, b in zip(args[0::2], args[1::2]):
    for p in sorted(glob.glob(D + a + "_*.png")):
        q = p.replace("\\", "/").replace(D + a + "_", D + b + "_")
        name = os.path.basename(p)[len(a) + 1 : -4]
        if not os.path.exists(q):
            print(a, b, name, "MISSING")
            continue
        x, y = (np.asarray(Image.open(f).convert("RGB")).astype(int) for f in (p, q))
        if x.shape != y.shape:
            print(a, b, name, "SIZE", x.shape, y.shape)
            continue
        d = np.abs(x - y).max(axis=2)
        ys, xs = np.nonzero(d)
        box = "" if not len(xs) else " box %d..%d x %d..%d" % (xs.min(), xs.max(), ys.min(), ys.max())
        print("%s %s %-10s %dx%d: %d differ, most by %d%s" % (a, b, name, x.shape[1], x.shape[0], len(xs), d.max(), box))
