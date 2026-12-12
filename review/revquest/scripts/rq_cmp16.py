"""revquest: 8 shots of next (A) against 8 of the patch (B), per view and eye: pixels the same in all 16, pixels whose A and
B values do not overlap in some channel (the arms told apart), and as the null the most such pixels over 34 other even
splits of the same 16 shots. <shots folder> <log>"""
import itertools
import os
import random
import re
import sys
import numpy as np
from PIL import Image
folder, log = sys.argv[1:3]
shots, cur = {}, None
for l in open(log, encoding="utf-8", errors="replace"):
    m = re.search(r"QR SHOT (\S+)_([AB])(\d)", l)
    if m:
        cur = m.groups()
    m = re.search(r"Wrote eyeshots/(\S+)_([LR])\.png", l)
    if m and cur:
        shots.setdefault((cur[0], m.group(2)), []).append((cur[1], os.path.join(folder, "%s_%s.png" % m.groups())))


def apart(v, a):
    A, B = v[a], v[~a]
    return int((((A.max(0) < B.min(0)) | (A.min(0) > B.max(0))).any(-1)).sum())


for (lab, eye), s in shots.items():
    im = np.stack([np.asarray(Image.open(f).convert("RGB")) for _, f in s])
    a = np.array([x == "A" for x, _ in s])
    ch = (im != im[0]).any(0).any(-1)
    v = im[:, ch]  # only the pixels that change at all
    spread = int((v.max(0).astype(int) - v.min(0)).max()) if v.size else 0
    rnd, null = random.Random(1), []
    for _ in range(34):
        q = np.zeros(len(s), bool)
        q[rnd.sample(range(len(s)), int(a.sum()))] = True
        if (q == a).all() or (q == ~a).all():
            continue
        null.append(apart(v, q) if v.size else 0)
    print("%-10s %s: %d A + %d B shots, mean %.0f; %d of %d px change at all (most %d); A and B apart: %d px; other splits: most %d" % (
        lab, eye, a.sum(), (~a).sum(), im[0].mean(), ch.sum(), ch.size, spread, apart(v, a) if v.size else 0, max(null)))
