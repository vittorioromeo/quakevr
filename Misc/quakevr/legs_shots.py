"""legs_shots.py <log> <shots dir> <out dir> <label> [crop]: the strips of `vr_legs_test shots` (legs3, archive/ROUND26.md "legs3").

The run's `legshot <case> <view> <k> <name>` lines, in order, name its screenshots (the shots folder's .png files by name,
the last as many as there are lines: run it with run.sh -Clean). Writes one strip a case and view to
<out dir>/<label>_<case>_<view>.png (the frames side by side, cropped about the middle: `crop` the share of the width
kept, 0.5 by default) and prints `<case> <view> <file> <name>` lines for the review page."""
import os
import sys
from PIL import Image

HEIGHT = 260


def main():
    log, shots, out, label = sys.argv[1:5]
    crop = float(sys.argv[5]) if len(sys.argv) > 5 else 0.5
    lines = []
    for line in open(log, encoding='utf-8', errors='replace'):
        w = line.split()
        if len(w) >= 5 and w[0] == 'legshot':
            lines.append((int(w[1]), w[2], int(w[3]), ' '.join(w[4:])))
    # (the shots folder, or a run's game folders' parent: every <game>/quakevr/screenshots under it, newest last)
    # (a run's game folders can share one screenshots folder: each file once, by its name)
    byName = {}
    for root, _dirs, names in os.walk(shots):
        for f in names:
            if f.lower().endswith('.png') and 'screenshots' in root:
                byName.setdefault(f, os.path.join(root, f))
    found = sorted(byName.values(), key=lambda p: (os.path.getmtime(p), os.path.basename(p)))
    files = found[-len(lines):] if lines else []
    if len(files) != len(lines):
        print('legs_shots: %d shots for %d lines' % (len(files), len(lines)))
        return 1
    os.makedirs(out, exist_ok=True)
    strips = {}
    for (case, view, k, name), f in zip(lines, files):
        strips.setdefault((case, view, name), []).append(f)
    for (case, view, name), paths in sorted(strips.items()):
        frames = []
        for p in paths:
            im = Image.open(p).convert('RGB')
            w, h = im.size
            cw = int(w * crop)
            im = im.crop(((w - cw) // 2, 0, (w - cw) // 2 + cw, h))
            im = im.resize((int(cw * HEIGHT / h), HEIGHT))
            frames.append(im)
        sheet = Image.new('RGB', (sum(f.size[0] for f in frames), HEIGHT), 'white')
        x = 0
        for f in frames:
            sheet.paste(f, (x, 0))
            x += f.size[0]
        dest = os.path.join(out, '%s_%02d_%s.png' % (label, case, view))
        sheet.save(dest)
        print('%d %s %s %s' % (case, view, os.path.basename(dest), name))
    return 0


if __name__ == '__main__':
    sys.exit(main())
