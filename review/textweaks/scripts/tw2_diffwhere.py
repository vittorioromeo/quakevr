"""Where vrstart's still shots differ: the pixels off by more than 1 for each pair of runs, grouped in 24-pixel cells."""
import itertools

import numpy as np
from PIL import Image

D = "C:/OHWorkspace/qvr-agents/fs6base/scratch/cmp/"
im = lambda t, v: np.asarray(Image.open(D + "%s_vrstart_%s.png" % (t, v)).convert("RGB")).astype(int)
spots = {}
for v in ("flat1", "flat2", "flat3", "flat4", "mock1"):
    for a, b in itertools.combinations(("B1", "B2", "S1", "S2"), 2):
        d = np.abs(im(a, v) - im(b, v)).max(axis=2)
        ys, xs = np.nonzero(d > 1)
        cells = sorted({(int(x) // 24 * 24, int(y) // 24 * 24) for x, y in zip(xs, ys)})
        print("%-6s %s-%s: by 1: %3d, more: %2d %s" % (v, a, b, int((d == 1).sum()), len(xs), cells))
        for c in cells:
            spots.setdefault((v, c), []).append(a + b)
tiles = []
for (v, (x, y)), _ in list(spots.items())[:4]:
    img = Image.open(D + "B1_vrstart_%s.png" % v).convert("RGB")
    tiles.append(img.crop((x - 60, y - 40, x + 84, y + 64)).resize((432, 312), Image.NEAREST))
if tiles:
    out = Image.new("RGB", (432 * len(tiles), 312))
    for i, t in enumerate(tiles):
        out.paste(t, (432 * i, 0))
    out.save(D + "where.png")
