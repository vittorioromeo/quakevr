# grassfire: review/grassfire/pair_<variant>.png: the strip before (left) beside the strip now (right), labelled; and
# beside_moss.png: the moss burning (moss_now.png) over the grass burning by a torch and by day.
import os
import sys

from PIL import Image, ImageDraw

D = 'C:/OHWorkspace/qvr-agents/mp/review/grassfire/'
TIMES = {6: ['before the burn', '0.15 s', '0.5 s', '1.0 s', '1.8 s', '3.0 s'], 4: ['before', 'catching (0.2 s)', 'mid-burn (0.8 s)', 'after (4 s)']}


def labelled(path, title, shots):
    im = Image.open(path).convert('RGB')
    d = ImageDraw.Draw(im)
    w, h = im.size
    rows = (shots + 1) // 2
    for i, t in enumerate(TIMES.get(shots, [])):
        x = (i % 2) * (w // 2) + w // 4 - 40
        y = (i // 2) * (h // rows) + 4
        d.rectangle((x - 3, y - 1, x + 8 * len(t) + 3, y + 13), fill=(0, 0, 0))
        d.text((x, y), t, fill=(255, 255, 255))
    out = Image.new('RGB', (w, h + 18), (0, 0, 0))
    out.paste(im, (0, 18))
    ImageDraw.Draw(out).text((6, 3), title, fill=(255, 255, 0))
    return out


for v in sys.argv[1:]:
    b, a = D + 'before_%s.png' % v, D + 'after_%s.png' % v
    if not (os.path.exists(b) and os.path.exists(a)):
        print('missing', v)
        continue
    shots = 4 if v == 'torch' else 6
    L = labelled(b, 'BEFORE (%s)' % v, shots)
    R = labelled(a, 'NOW (%s)' % v, shots)
    sheet = Image.new('RGB', (L.size[0] + R.size[0] + 8, max(L.size[1], R.size[1])), (60, 60, 60))
    sheet.paste(L, (0, 0))
    sheet.paste(R, (L.size[0] + 8, 0))
    sheet.save(D + 'pair_%s.png' % v)
    print('wrote pair_%s.png' % v, sheet.size)

if os.path.exists(D + 'moss_now.png'):
    parts = [labelled(D + 'moss_now.png', 'MOSS (a held torch)', 4), labelled(D + 'after_torch.png', 'GRASS NOW (a held torch)', 4),
             labelled(D + 'after_sun.png', 'GRASS NOW (an explosion, by day)', 6)]
    W = sum(p.size[0] for p in parts) + 8 * (len(parts) - 1)
    H = max(p.size[1] for p in parts)
    sheet = Image.new('RGB', (W, H), (60, 60, 60))
    x = 0
    for p in parts:
        sheet.paste(p, (x, 0))
        x += p.size[0] + 8
    sheet.save(D + 'beside_moss.png')
    print('wrote beside_moss.png', sheet.size)
