# tutorial_steps_check.py <composed png> -- tutorial_steps_test.sh's picture check: its first two pictures are the same
# view with the crouch tip up and at once without it (run.ps1 -Out: two 480 x 270 tiles side by side). What differs must
# be a screen's worth of pixels, whole inside the view, and greener with the tip. Prints "ok ..." or "bad ...".
import sys

from PIL import Image

W, H = 480, 270
LEAST = 1500     # changed pixels (a screen of three short lines at this size has several thousand)
DIFF = 24        # a channel's change that counts (the hands' sway and the grain stay under it)


def main():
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
