"""flatreloadpath_strip.py <log> <screenshots dir> <out.png> <gun> -- flatfix4: lays a vr_flat_prl_path 2 run's screenshots (every
4th frame from the procedural reload's end: the last round in, the free hand back to the gun) out in rows of 8, each cell named
by its "fprl_path: shot N <key> <share>" line, in the order taken (the shots sorted by time)."""
import os
import re
import sys

from PIL import Image, ImageDraw

W, H = 320, 240
LABEL = 18
PER_ROW = 8


def main():
    log, shots_dir, out, gun = sys.argv[1:5]
    names = []
    for ln in open(log, encoding="utf-8", errors="replace"):
        m = re.search(r"fprl_path: shot (\d+) (\S+) ([-\d.]+)", ln)
        if m:
            names.append(f"{m.group(1)}: {m.group(2)} {m.group(3)}")
    files = []
    if shots_dir and os.path.isdir(shots_dir):
        files = sorted((os.path.join(shots_dir, f) for f in os.listdir(shots_dir) if f.lower().endswith(".png")),
                       key=os.path.getmtime)
    n = min(len(files), len(names))
    if n == 0:
        print(f"flatreloadpath_strip.py: {gun}: no shots")
        return
    rows = (n + PER_ROW - 1) // PER_ROW
    sheet = Image.new("RGB", (PER_ROW * W, rows * (H + LABEL) + LABEL), (24, 24, 24))
    d = ImageDraw.Draw(sheet)
    d.text((4, 2), f"{gun}: the free hand from the last round in back to the gun (every 4th frame)", fill=(255, 255, 255))
    for i in range(n):
        im = Image.open(files[i]).convert("RGB")
        w, h = im.size
        im = im.crop((int(0.15 * w), int(0.25 * h), int(0.85 * w), h)).resize((W, H))
        x, y = (i % PER_ROW) * W, LABEL + (i // PER_ROW) * (H + LABEL)
        sheet.paste(im, (x, y + LABEL))
        d.text((x + 4, y + 2), names[i], fill=(255, 255, 0))
    sheet.save(out)
    print(f"flatreloadpath_strip.py: {gun}: {n} shots in {out}")


main()
