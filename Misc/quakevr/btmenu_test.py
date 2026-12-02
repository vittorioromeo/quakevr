# btmenu_test.py <screenshots dir>: the last 3 screenshots of the btmenu run (see btmenu_test.sh): menu with bullet time
# off, bullet time on without the menu, menu with bullet time on. The tint must be off the menu (its pixels unchanged
# but for animated bits) and on the world. Prints "btmenu_test: N passed, M failed".
import sys, glob, os
from PIL import Image, ImageChops

fs = sorted(glob.glob(os.path.join(sys.argv[1], "*.png")), key=os.path.getmtime)[-3:]
im = [Image.open(f).convert("RGB") for f in fs]


def diff(a, b):
    m = ImageChops.difference(a, b).point(lambda v: 255 if v > 3 else 0).convert("L")
    return sum(1 for v in m.tobytes() if v)


total = im[0].width * im[0].height
menu = diff(im[0], im[2])
world = diff(im[1], im[0])
ok = [menu < total * 0.03, world > total * 0.3]
print("btmenu_test: menu differs by %d of %d px (want <3%%), the world under bullet time by %d (want >30%%)" % (menu, total, world))
print("btmenu_test: %d passed, %d failed" % (sum(ok), 2 - sum(ok)))
sys.exit(0 if all(ok) else 1)
