# tutorial_steps_check.py <composed png> -- tutorial_steps_test.sh's picture check: its first two pictures are the same
# view with the crouch tip up and at once without it (run.ps1 -Out: two 480 x 270 tiles side by side). What differs must
# be a screen's worth of pixels, whole inside the view, and greener with the tip. Prints "ok ..." or "bad ...".
# With --texts <tree>: every tip, the OFF ones too, as a flat-screen player would read it (the maps' func_vr_tip, vr_tips.cpp's own) has words for a flat
# screen: none of a headset's buttons, sticks, grips, triggers, pouches or holsters in what he reads.
import glob
import os
import re
import struct
import sys

from PIL import Image

W, H = 480, 270
LEAST = 1500     # changed pixels (a screen of three short lines at this size has several thousand)
DIFF = 24        # a channel's change that counts (the hands' sway and the grain stay under it)


HEADSET = re.compile(r"\{btn:|\{fg:|\b(?:grip|stick|click|trigger|holster|pouch|belly|wrist)\b", re.I)


def texts(tree):
    tips = []
    for f in sorted(glob.glob(tree + "/quakevr/maps/*.map")):
        s = open(f, encoding="latin1").read()
        tips += [("%s:%s" % (os.path.basename(f), m[0]), m[1]) for m in
                 re.findall(r'"classname" "func_vr_tip"\n(?:"[^"]*" "[^"]*"\n)*?"tipname" "([^"]*)"\n'
                            r'(?:"[^"]*" "[^"]*"\n)*?"message" "([^"]*)"', s)]
    src = open(tree + "/Quake/vr/vr_tips.cpp", encoding="utf-8").read()
    own = src[src.index("constexpr Tip tips[]"):src.index("constexpr int tipCount")]
    tips += [("built-in:" + n, "".join(re.findall(r'"([^"]*)"', t))) for n, t in
             re.findall(r'\{"(\w+)",((?:\s*"[^"]*")+)', own)]
    bad = [(n, t) for n, t in ((n, t.split("{flat}")[-1]) for n, t in tips) if HEADSET.search(t) and not t.startswith("In a headset")]
    for n, t in bad:
        print("  %s: %s" % (n, t))
    print("%s: %d tips, %d with a headset's words on a flat screen" % ("bad" if bad or len(tips) < 50 else "ok", len(tips),
                                                                        len(bad)))


def main():
    if sys.argv[1] == "--texts":
        texts(sys.argv[2])
        return
    img = Image.open(sys.argv[1]).convert("RGB")
    a, b = img.crop((0, 0, W, H)).load(), img.crop((W, 0, 2 * W, H)).load()
    xs, ys, green = [], [], 0
    for y in range(H * 3 // 4):     # (the hands are under it)
        for x in range(W):
            p, q = a[x, y], b[x, y]
            if max(abs(p[i] - q[i]) for i in range(3)) >= DIFF:
                xs.append(x)
                ys.append(y)
                green += (p[1] - q[1]) - ((p[0] - q[0]) + (p[2] - q[2])) / 2 > 0
    if len(xs) < LEAST:
        print("bad: %d pixels differ, at least %d wanted" % (len(xs), LEAST))
        return
    xs.sort()
    n = len(xs)
    x0, x1 = xs[n // 50], xs[n - 1 - n // 50]    # (strays left out)
    ok = green > n / 2 and x0 > 4 and x1 < W - 5
    print("%s: %d pixels, %d%% greener, across %d to %d of %d" % ("ok" if ok else "bad", n, 100 * green // n, x0, x1, W))


main()
