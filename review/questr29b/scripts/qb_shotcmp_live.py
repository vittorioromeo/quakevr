"""questr29b item 1: the brick scene with the look's tunables changed after the carve (qb_shots/live: the brick
inside's brightness 0.3, its size 1) against the default's (qb_shots/new), in the crater's box of the frame (the
rest of the frame differs a little by the 10 frames between the shots: the map's flickering lights): the pixels that
differ by more than 12 of 255 there, and the mean colour of the box in each."""
import os

from PIL import Image, ImageChops, ImageStat

D = "C:/OHWorkspace/qvr-agents/docroll/scratch/qb_shots"
BOX = (362, 112, 428, 218)  # the crater in view 0's 960x540 frame
for gl in ("pc", "es"):
    a = Image.open(os.path.join(D, "new", "brick_%s.png" % gl)).convert("RGB").crop(BOX)
    b = Image.open(os.path.join(D, "live", "brick_%s.png" % gl)).convert("RGB").crop(BOX)
    diff = ImageChops.difference(a, b).convert("L")
    n = sum(1 for v in diff.tobytes() if v > 12)
    ma, mb = ImageStat.Stat(a).mean, ImageStat.Stat(b).mean
    print("crater box %s, %s: %d of %d pixels differ by more than 12; mean colour default %.0f %.0f %.0f, changed %.0f %.0f %.0f"
          % (BOX, gl, n, a.size[0] * a.size[1], ma[0], ma[1], ma[2], mb[0], mb[1], mb[2]))
