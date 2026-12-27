#!/usr/bin/env python3
# flatscale_check.py <shots dir> [crops.png]: judges flatscale_test.sh's six shots (oldest first): 0 scale 1, 1 scale 0.5
# Nearest, 2 Bilinear, 3 FSR, 4 NIS, 5 scale 1.5 FSR. Prints one line per check and `flatscale: N passed, M failed`.
# crops.png: the six shots' middles at 1:1, side by side (3 x 2), for a look.
import os, struct, sys, zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import quakeimage

NAMES = ["scale 1", "0.5 Nearest", "0.5 Bilinear", "0.5 FSR", "0.5 NIS", "1.5 FSR"]
VIEW = (0.2, 0.12, 0.8, 0.62)   # the 3D view's middle (x0, y0, x1, y1 as fractions, from the top left)
HUDS = ((0.0, 0.40, 0.06, 0.62), (0.94, 0.42, 1.0, 0.60))  # the visor's side panels (drawn solid by the test)
CROP = 200                      # crops.png: each shot's middle, CROP x CROP pixels


def load(p):
    w, h, rgb = quakeimage.read_rgb(open(p, "rb").read(), "png")
    lum = [0.299 * rgb[3 * i] + 0.587 * rgb[3 * i + 1] + 0.114 * rgb[3 * i + 2] for i in range(w * h)]
    return w, h, rgb, lum


def box(w, h, r):
    return int(r[0] * w), int(r[1] * h), int(r[2] * w), int(r[3] * h)


def shrink(w, h, lum, r, n=8):
    x0, y0, x1, y1 = box(w, h, r)
    out = []
    for by in range(y0, y1 - n + 1, n):
        for bx in range(x0, x1 - n + 1, n):
            s = 0.0
            for y in range(by, by + n):
                row = y * w
                s += sum(lum[row + bx: row + bx + n])
            out.append(s / (n * n))
    return out


def meandiff(a, b):
    return sum(abs(x - y) for x, y in zip(a, b)) / max(1, len(a))


def region(w, h, lum, r):
    x0, y0, x1, y1 = box(w, h, r)
    return [lum[y * w + x] for y in range(y0, y1) for x in range(x0, x1)]


def sharpness(w, h, lum, r):
    x0, y0, x1, y1 = box(w, h, r)
    s = 0.0
    n = 0
    for y in range(y0, y1 - 1):
        row = y * w
        for x in range(x0, x1 - 1):
            v = lum[row + x]
            s += abs(lum[row + x + 1] - v) + abs(lum[row + w + x] - v)
            n += 1
    return s / max(1, n)


def blocky(w, h, lum, r):
    # 2x pixelation: the steps between neighbours split by the parity of their pair's place (x, and y), the larger
    # share over the smaller. Nearest at scale 0.5 steps only across its 2x2 blocks (a large ratio); a filter about
    # alike at both (about 1), however dark the scene.
    x0, y0, x1, y1 = box(w, h, r)
    steps = [0.0, 0.0]
    for y in range(y0, y1 - 1):
        row = y * w
        for x in range(x0, x1 - 1):
            v = lum[row + x]
            steps[x & 1] += abs(lum[row + x + 1] - v)
            steps[y & 1] += abs(lum[row + w + x] - v)
    lo, hi = min(steps), max(steps)
    return hi / max(lo, 1e-6)


def write_png(path, w, h, rgb):
    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xffffffff)
    raw = b"".join(b"\x00" + bytes(rgb[3 * w * y: 3 * w * (y + 1)]) for y in range(h))
    open(path, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0)) +
                           chunk(b"IDAT", zlib.compress(raw, 6)) + chunk(b"IEND", b""))


def crops(path, shots):
    cw = ch = CROP
    W, H = 3 * cw, 2 * ch
    out = bytearray(3 * W * H)
    for k, (w, h, rgb, _) in enumerate(shots):
        ox, oy = (k % 3) * cw, (k // 3) * ch
        sx, sy = w // 2 - cw // 2, int(0.5 * h) - ch // 2
        for y in range(ch):
            src = 3 * ((sy + y) * w + sx)
            dst = 3 * ((oy + y) * W + ox)
            out[dst: dst + 3 * cw] = rgb[src: src + 3 * cw]
    write_png(path, W, H, out)


def main():
    shots_dir = sys.argv[1].strip() if len(sys.argv) > 1 else ""
    # The window tests also save load_panel_*.png here. The scale test
    # captures only e1m1. Still require exactly six frames in that sequence.
    files = sorted((os.path.join(shots_dir, f) for f in os.listdir(shots_dir) if f.lower().startswith("e1m1_") and f.lower().endswith(".png")),
                   key=os.path.getmtime) if os.path.isdir(shots_dir) else []
    if len(files) != 6:
        print("flatscale: %d shots, 6 expected: FAIL" % len(files))
        print("flatscale_check: 0 passed, 1 failed")
        return 1
    shots = [load(f) for f in files]
    w, h = shots[0][0], shots[0][1]
    if any(s[0] != w or s[1] != h for s in shots):
        print("flatscale: the shots' sizes differ: FAIL")
        print("flatscale_check: 0 passed, 1 failed")
        return 1
    if len(sys.argv) > 2:
        crops(sys.argv[2], shots)
    results = []

    def check(name, ok, detail):
        results.append(ok)
        print("flatscale: %-34s %s  (%s)" % (name, "ok" if ok else "FAIL", detail))

    ref = shots[0]
    refShrunk = shrink(w, h, ref[3], VIEW)
    refHud = [region(w, h, ref[3], r) for r in HUDS]
    sharp = [sharpness(w, h, s[3], VIEW) for s in shots]
    block = [blocky(w, h, s[3], VIEW) for s in shots]
    print("flatscale: %dx%d; sharpness %s; pixelation %s" % (w, h, " ".join("%.2f" % v for v in sharp),
                                                            " ".join("%.2f" % v for v in block)))
    for k in range(1, 6):
        d = meandiff(shrink(w, h, shots[k][3], VIEW), refShrunk)
        check("%s: 3D view in place" % NAMES[k], d < 10.0, "8x shrunk vs scale 1: %.2f of 255" % d)
        hd = max(meandiff(region(w, h, shots[k][3], r), refHud[i]) for i, r in enumerate(HUDS))
        check("%s: HUD at full size" % NAMES[k], hd < 3.0, "visor panels vs scale 1: %.2f of 255" % hd)
    check("Nearest pixelated", block[1] > 4.0, "step ratio %.2f" % block[1])
    for k in (2, 3, 4):
        check("%s not pixelated" % NAMES[k], block[k] < 2.0, "step ratio %.2f" % block[k])
    check("FSR sharper than Bilinear", sharp[3] > sharp[2] * 1.08, "%.2f vs %.2f" % (sharp[3], sharp[2]))
    check("NIS sharper than Bilinear", sharp[4] > sharp[2] * 1.04, "%.2f vs %.2f" % (sharp[4], sharp[2]))
    check("1.5 sharper than 0.5 Bilinear", sharp[5] > sharp[2], "%.2f vs %.2f" % (sharp[5], sharp[2]))
    passed = sum(1 for r in results if r)
    print("flatscale_check: %d passed, %d failed" % (passed, len(results) - passed))
    return 0 if passed == len(results) else 1


if __name__ == "__main__":
    sys.exit(main())
