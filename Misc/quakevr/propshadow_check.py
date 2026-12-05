# propshadow_check.py <eyeshots dir> <started marker> <out dir> -- propshadow_test.sh's four eyeshots compared (the
# left eye's, taken after the marker, in their numbered order): A models off / B on with your shadow, C on / D off
# without it. Prints PASS/FAIL lines and `propshadow: N passed, M failed`; exits 1 on a failure.
import os
import shutil
import sys

import numpy as np
from PIL import Image

shots_dir, marker, out_dir = sys.argv[1], sys.argv[2], sys.argv[3]
passed = failed = 0


def check(ok, text):
    global passed, failed
    print(f"propshadow: {'PASS' if ok else 'FAIL'} {text}")
    passed, failed = passed + ok, failed + (not ok)


since = os.path.getmtime(marker)
names = sorted(n for n in os.listdir(shots_dir) if n.endswith("_L.png") and os.path.getmtime(os.path.join(shots_dir, n)) >= since)
check(len(names) == 4, f"four eyeshots taken ({len(names)})")
if len(names) == 4:
    lum = []
    for tag, n in zip("ABCD", names):
        shutil.copy(os.path.join(shots_dir, n), os.path.join(out_dir, f"{tag}.png"))
        lum.append(np.asarray(Image.open(os.path.join(shots_dir, n)).convert("L"), dtype=np.float32))
    a, b, c, d = lum

    def darker(off, on):  # the share of the pixels the setting darkens by a quarter or more (lit ones)
        return float(np.mean((off > 12) & (on < 0.75 * off)))

    def brighter(off, on):
        return float(np.mean(on > off * 1.05 + 3))

    shadow, lit, alone = darker(a, b), brighter(a, b), darker(d, c)
    check(shadow >= 0.003, f"your shadow darkens the crate with the setting on: {shadow:.4f} of the pixels (at least 0.003)")
    check(lit < 0.0005, f"nothing gets brighter with it: {lit:.4f} of the pixels (under 0.0005)")
    check(alone < 0.0005 and alone < shadow / 10, f"without your shadow it changes next to nothing (no model shadows itself): {alone:.4f} (under 0.0005)")
    # How dark: what the shadow leaves of the light on the crate (B over A) and on the floor (A, your shadow, over D)
    on_crate = (a > 12) & (b < 0.75 * a)
    on_floor = (d > 12) & (a < 0.75 * d)
    keep_crate = float(np.median(b[on_crate] / a[on_crate])) if on_crate.any() else 0.0
    keep_floor = float(np.median(a[on_floor] / d[on_floor])) if on_floor.any() else 0.0
    check(keep_floor > 0 and 0.5 * keep_floor <= keep_crate <= 2.0 * keep_floor,
          f"as dark on the crate as on the floor: {keep_crate:.3f} of the light left there, {keep_floor:.3f} on the floor (0.5 to 2 times)")
print(f"propshadow: {passed} passed, {failed} failed")
sys.exit(1 if failed else 0)
