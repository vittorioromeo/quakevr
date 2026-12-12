"""questfinal: shots side by side, PC L R then Quest L R, a row a shot (gamma >1 lifts the dark ones).
Usage: qf_side.py <out> <cell> <gamma> <pc run> <quest run> name ..."""
import sys
from PIL import Image, ImageDraw
S = "C:/OHWorkspace/qvr-agents/round25/scratch/qf_shots/"
out, cell, gamma, pc, q = sys.argv[1], int(sys.argv[2]), float(sys.argv[3]), sys.argv[4], sys.argv[5]
names = sys.argv[6:]


def files(run):
    return {l.split()[0]: l.split()[1:] for l in open(S + run + "/names.txt")}


P, Q = files(pc), files(q)
lut = [min(255, int(255 * (i / 255) ** (1 / gamma) + 0.5)) for i in range(256)] * 3
W = Image.new("RGB", (4 * cell, len(names) * (cell + 14)), (30, 30, 30))
d = ImageDraw.Draw(W)
for r, n in enumerate(names):
    for c, (run, t, i, who) in enumerate(((pc, P, 0, "PC L"), (pc, P, 1, "PC R"), (q, Q, 0, "Quest L"), (q, Q, 1, "Quest R"))):
        if n in t:
            im = Image.open(S + run + "/" + t[n][i]).convert("RGB")
            w, h = im.size
            s = min(w, h)
            im = im.crop(((w - s) // 2, (h - s) // 2, (w + s) // 2, (h + s) // 2)).resize((cell - 2, cell)).point(lut)
            W.paste(im, (c * cell, r * (cell + 14) + 14))
        d.text((c * cell + 3, r * (cell + 14) + 1), n + " " + who, fill=(255, 255, 255))
W.save(out)
print(W.size)
