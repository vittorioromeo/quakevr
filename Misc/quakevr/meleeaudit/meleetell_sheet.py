"""meleetell_sheet.py <kind> <off.log> <off shots dir> <on.log> <on shots dir> <out.png> [--until 1.0] [--step 0.05]

The readable swing's contact sheet (ROUND28 "meleetell"): for one kind, each swing direction off then on, eye-view shots
(vr_meleeaudit_shots) every `step` seconds from -0.25 s to `until` after the act's start, cropped to the humanoid.
The logs: vr_meleeaudit_log lines (run.sh's wrapped lines are joined); a shots dir holds meleeaudit_<n>_0000.jpg.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import swings as sw  # noqa: E402
from PIL import Image, ImageDraw  # noqa: E402


def load(path):
    lines = []
    for line in open(path, encoding="utf-8", errors="replace"):
        line = line.rstrip("\r\n")
        if line.startswith(("MA|", "MASHOT|", "exit=", "TIMEOUT", "ENGINE")) or not lines:
            lines.append(line)
        else:
            lines[-1] += line
    joined = path + ".joined"
    with open(joined, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    rows, shots = sw.parse(joined)
    out = []
    for rs in rows.values():
        out += [s for s in sw.swings(rs) if s["act"] == 2]
    return out, shots


def main():
    a = sys.argv[1:]
    opts = {}
    while len(a) > 6 and a[-2].startswith("--"):
        opts[a[-2][2:]] = float(a[-1])
        a = a[:-2]
    kind, offLog, offDir, onLog, onDir, out = a[:6]
    until, step = opts.get("until", 1.0), opts.get("step", 0.05)
    cols = [-0.25 + step * i for i in range(int(round((until + 0.25) / step)) + 1)]
    tw, th, lw = 112, 96, 150
    rows = []
    for tag, log, d in (("off", offLog, offDir), ("on", onLog, onDir)):
        ss, shots = load(log)
        covered = [s for s in ss if shots and shots[0][0] <= s["t0"] - 0.25 and s["t0"] + until <= shots[-1][0]]
        got = {}
        for s in covered:
            got.setdefault(s["kind"], s)
        for k, s in got.items():
            rows.append((k, tag, s, shots, d))
    rows.sort(key=lambda r: (r[0], r[1] != "off"))
    img = Image.new("RGB", (lw + tw * len(cols), 18 + th * len(rows)), (20, 20, 20))
    dr = ImageDraw.Draw(img)
    for j, c in enumerate(cols):
        dr.text((lw + j * tw + 4, 3), "%+d ms" % int(round(c * 1000)), fill=(255, 255, 0))
    for i, (k, tag, s, shots, d) in enumerate(rows):
        y = 18 + i * th
        dr.text((4, y + 4), "%s  %s" % (kind, tag.upper()), fill=(255, 255, 255) if tag == "on" else (180, 180, 180))
        dr.text((4, y + 20), sw.DIRS.get(k, k), fill=(200, 200, 200))
        dr.text((4, y + 36), "peak %.1f m/s @%s ms" % (s["peak"], sw.fmt(s["tpk"])), fill=(200, 200, 200))
        dr.text((4, y + 52), "blow @%s ms" % sw.fmt(s["hit"]), fill=(200, 200, 200))
        for j, c in enumerate(cols):
            t = s["t0"] + c
            tt, n = min(shots, key=lambda q: abs(q[0] - t))
            p = os.path.join(d, "meleeaudit_%04d_0000.jpg" % n)
            if abs(tt - t) > 0.04 or not os.path.exists(p):
                continue
            im = Image.open(p)
            w, h = im.size
            im = im.crop((int(w * 0.22), int(h * 0.25), int(w * 0.78), int(h * 0.97))).resize((tw, th))
            img.paste(im, (lw + j * tw, y))
            if s["hit"] is not None and abs(c - s["hit"]) < step / 2:
                dr.rectangle([lw + j * tw, y, lw + (j + 1) * tw - 1, y + th - 1], outline=(255, 60, 60), width=2)
    img.save(out)
    print("meleetell_sheet: %s (%d rows, %d columns)" % (out, len(rows), len(cols)))


if __name__ == "__main__":
    main()
