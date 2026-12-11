# vrmessages_check.py <eyeshots dir>: vrmessages_test.sh's verdicts, from the run's 10 left-eye images (vr_eyeshot 3,
# the UI in them; 1024x1024 mock eyes): per window view (0, 2) the wrist before and after a print, the view ahead
# before and after a centre print; then Recording Mode before and after a print. Changes are counted in each message's
# own region (the torches, the sky and the gadget's glitches change elsewhere from frame to frame).
# Prints "vrmessages_test: N passed, M failed".
import glob
import os
import sys

from PIL import Image, ImageChops

shots = sorted(glob.glob(os.path.join(sys.argv[1], "*_L.png")), key=os.path.getmtime)[-10:]
shots.sort()
if len(shots) < 10:
    print("vrmessages_test: only %d eye images" % len(shots))
    print("vrmessages_test: 0 passed, 1 failed")
    sys.exit(1)
im = [Image.open(f).convert("RGB") for f in shots]
scale = im[0].size[0] / 1024.0

# (x0, y0, x1, y1) at 1024x1024: the hologram over the gadget (looking 40 degrees down at it), the centre panel
# straight ahead, Recording Mode's reminder (beside the takes' light: vr_takes_light_*).
HOLO = (300, 395, 724, 620)
CENTER = (350, 400, 674, 560)
REMIND = (250, 330, 800, 395)


def changed(a, b, box):
    """The pixels in `box` clearly changed from a to b (any channel by more than 48)."""
    box = tuple(int(v * scale) for v in box)
    d = ImageChops.difference(a.crop(box), b.crop(box)).convert("L").point(lambda v: 255 if v > 48 else 0)
    return sum(1 for v in d.tobytes() if v)


passed = failed = 0


def check(ok, what):
    global passed, failed
    print("vrmessages_test: %s %s" % ("ok  " if ok else "FAIL", what))
    passed += 1 if ok else 0
    failed += 0 if ok else 1


for i, view in enumerate((0, 2)):
    w0, w1, v0, v1 = im[4 * i : 4 * i + 4]
    n = changed(w0, w1, HOLO)
    check(n > 1000, "window view %d: a print on the wrist's hologram (%d px, want > 1000)" % (view, n))
    n = changed(v0, v1, CENTER)
    check(n > 200, "window view %d: a centre print on the centre panel ahead (%d px, want > 200)" % (view, n))

c0, c1 = im[8], im[9]
n = changed(c0, c1, HOLO)
check(n < 50, "recording mode: no hologram (%d px, want < 50)" % n)
n = changed(c0, c1, REMIND)
check(n > 60, "recording mode: its reminder in the headset (%d px, want > 60)" % n)
print("vrmessages_test: %d passed, %d failed" % (passed, failed))
sys.exit(0 if failed == 0 else 1)
