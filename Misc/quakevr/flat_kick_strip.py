"""flat_kick_strip.py <shots dir> <out.png>: the 12 newest screenshots of a `vr_flat_kick_test shots` run
(6 side view, then 6 first person) as a 2-row strip: top his own view, bottom from his side."""
import glob
import os
import sys

from PIL import Image, ImageDraw

src, out = sys.argv[1], sys.argv[2]
files = sorted(glob.glob(os.path.join(src, "*.png")) + glob.glob(os.path.join(src, "*.tga")) + glob.glob(os.path.join(src, "*.jpg")),
               key=os.path.getmtime)[-12:]
if len(files) < 12:
    print("only", len(files), "shots")
    sys.exit(1)
side, fp = files[:6], files[6:]
w = 400
ims = [Image.open(f).convert("RGB") for f in fp + side]
h = int(ims[0].height * w / ims[0].width)
strip = Image.new("RGB", (w * 6, h * 2), (0, 0, 0))
labels = ["half up", "chamber peak", "half out", "full extension", "half back", "half down"]
for i, im in enumerate(ims):
    x, y = (i % 6) * w, (i // 6) * h
    strip.paste(im.resize((w, h)), (x, y))
    ImageDraw.Draw(strip).text((x + 6, y + 6), ("first person: " if i < 6 else "side: ") + labels[i % 6], fill=(255, 255, 0))
strip.save(out)
print("strip", out, strip.size, [os.path.basename(f) for f in files])
