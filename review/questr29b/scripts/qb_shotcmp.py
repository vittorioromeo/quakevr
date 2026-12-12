"""questr29b item 1: the crater shots of two builds compared pixel by pixel (scratch/qb_shots/<tag>/<scene>_<gl>.png):
old (the parent commit) against new, and new against new2 (the same build shot twice: the scene's own noise).
Prints, per scene: the pixels that differ at all, by more than 2 of 255 in a channel, and the largest difference."""
import os
import sys

from PIL import Image, ImageChops

D = "C:/OHWorkspace/qvr-agents/docroll/scratch/qb_shots"
bad = 0
for a, b in (("old", "new"), ("new", "new2")):
    for scene in ("rules", "brick"):
        for gl in ("pc", "es"):
            pa, pb = (os.path.join(D, t, "%s_%s.png" % (scene, gl)) for t in (a, b))
            if not (os.path.isfile(pa) and os.path.isfile(pb)):
                print("%s vs %s %s %s: MISSING" % (a, b, scene, gl))
                bad += 1
                continue
            ia, ib = Image.open(pa).convert("RGB"), Image.open(pb).convert("RGB")
            if ia.size != ib.size:
                print("%s vs %s %s %s: sizes differ %s %s" % (a, b, scene, gl, ia.size, ib.size))
                bad += 1
                continue
            diff = ImageChops.difference(ia, ib)
            px = list(diff.getdata())
            anyd = sum(1 for p in px if max(p) > 0)
            big = sum(1 for p in px if max(p) > 2)
            mx = max(max(p) for p in px)
            print("%s vs %s %-5s %s: %d x %d, %d pixels differ (%d by more than 2), largest %d"
                  % (a, b, scene, gl, ia.size[0], ia.size[1], anyd, big, mx))
print("qb_shotcmp: done, %d missing" % bad)
sys.exit(0)
