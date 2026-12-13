"""wriststrip.py: an enemy's hand on its weapon through a blow, close up, one way against another (ROUND28 "swings5").

  wriststrip.py windows <log> [<ent>=<name> ...] [--min <degrees>] [--frames <n>]
      From a play's `MJ|` lines (vr_armjitter_log 1): for each armed humanoid, its act with the wrist furthest past its
      most (the `why` list's fifth number, degrees) and the frames around it. Prints the table and one line of
      `vr_swingdrawn_cam <ent> <from> <to>;` commands for the picture plays.
  wriststrip.py strip <out.png> <eyeshots dir> <name>[:<ent>]=<logA>,<logB>[,...] [...] [--eye L|R] [--size <pixels>]
                      [--across <units>] [--labels a,b,...] [--peak <n>]
      From two or more picture plays' logs (the `SWC|` lines and the eyeshots' `Wrote eyeshots/...` lines; each play's
      eyeshots copied to <dir>/<tag of the log>/): per subject a row of frames per log, one over the other,
      each cut around the wrist where it is in that image (the eye's place and angles are in the log). --eye LR: both
      eyes side by side; --peak <n>: only the n frames from the one with the wrist furthest past its most.
"""
import math
import os
import re
import sys

TAN = math.tan(0.8)  # the mock eye's half field (Fov{}: 0.8 rad each way)


def vec(s):
    return [float(x) for x in s.split()]


HEADS = ("MJ|", "SWC|", "Wrote ", "run.ps1", "exit=", "sw5_", "[startup", "MA|", "MB|", "swingdrawn", "TIMEOUT", "ENGINE")


def whole(path):
    """The log's lines, a wrapped one made whole (the run's output wraps long lines)."""
    lines = []
    with open(path, encoding="utf-8", errors="replace") as f:
        for raw in f:
            raw = raw.rstrip("\r\n")
            if raw.startswith(HEADS) or not lines:
                lines.append(raw)
            elif raw:
                lines[-1] += raw
    return lines


def mj(path):
    ents = {}
    for raw in whole(path):
        if True:
            if not raw.startswith("MJ|"):
                continue
            p = raw.split("|")
            if len(p) < 21:
                continue
            try:
                ents.setdefault(int(p[3]), []).append(
                    {"t": float(p[1]), "hf": int(p[2]), "strike": int(p[8]), "why": vec(p[20]), "target": vec(p[14])})
            except ValueError:
                continue
    return ents


def windows(args):
    names = dict(a.split("=") for a in args[1:] if "=" in a and not a.startswith("--"))
    least = float(args[args.index("--min") + 1]) if "--min" in args else 1.0
    frames = int(args[args.index("--frames") + 1]) if "--frames" in args else 8
    cmds = []
    for ent, rows in sorted(mj(args[0]).items()):
        rows.sort(key=lambda r: r["hf"])
        # (acts: runs of striking frames)
        acts, cur = [], []
        for r in rows:
            if r["strike"]:
                cur.append(r)
            elif cur:
                acts.append(cur)
                cur = []
        if cur:
            acts.append(cur)
        name = names.get(str(ent), f"ent {ent}")
        best = None
        for a in acts:
            past = [r for r in a if r["why"][4] >= least]
            most = max((r["why"][4] for r in a), default=0.0)
            print(f"{name}: act t {a[0]['t']:.2f}..{a[-1]['t']:.2f} ({len(a)} frames): wrist past its most on "
                  f"{len(past)} frames, {most:.1f} degrees at most")
            if past and (best is None or most > best[0]):
                best = (most, past, a)
        if not best:
            print(f"{name}: its wrist never past its most by {least:g} degrees in an act")
            continue
        most, past, a = best
        peak = max(past, key=lambda r: r["why"][4])
        k = a.index(peak)
        lo = max(0, min(k - frames // 2, len(a) - frames))
        hi = min(len(a) - 1, lo + frames - 1)
        print(f"    -> window t {a[lo]['t']:.3f}..{a[hi]['t']:.3f}: degrees past by frame: "
              + " ".join(f"{r['why'][4]:.0f}" for r in a[lo:hi + 1]))
        cmds.append(f"vr_swingdrawn_cam {ent} {a[lo]['t'] - 0.002:.3f} {a[hi]['t'] + 0.002:.3f}")
    print("CAMS " + "; ".join(cmds) + ";")


def shots(path):
    """[(time, ent, wrist, turned, {side: (file, eye place, eye angles)})] of a picture play's log."""
    out, cur = [], None
    wrote = re.compile(r"Wrote (eyeshots/\S+_(\d+)_([LR]))\.png \(the eye at (\S+) (\S+) (\S+), angles (\S+) (\S+) (\S+)\)")
    for raw in whole(path):
        if True:
            if raw.startswith("SWC|"):
                p = raw.split("|")
                cur = {"t": float(p[1]), "ent": int(p[3]), "wrist": vec(p[4]), "grip": vec(p[5]), "turned": float(p[7]),
                       "eyes": {}}
                out.append(cur)
                continue
            m = wrote.search(raw)
            if m and cur is not None:
                cur["eyes"][m.group(3)] = (os.path.basename(m.group(1)) + ".png", [float(m.group(i)) for i in (4, 5, 6)],
                                          [float(m.group(i)) for i in (7, 8, 9)])
    return [s for s in out if s["eyes"]]


def project(p, eye, angles, w, h):
    pitch, yaw = math.radians(angles[0]), math.radians(angles[1])
    fw = [math.cos(pitch) * math.cos(yaw), math.cos(pitch) * math.sin(yaw), -math.sin(pitch)]
    right = [math.sin(yaw), -math.cos(yaw), 0.0]
    up = [fw[1] * right[2] - fw[2] * right[1], fw[2] * right[0] - fw[0] * right[2], fw[0] * right[1] - fw[1] * right[0]]
    up = [-x for x in up]
    d = [a - b for a, b in zip(p, eye)]
    z = sum(a * b for a, b in zip(d, fw))
    if z < 1.0:
        return None
    x = sum(a * b for a, b in zip(d, right)) / z / TAN
    y = sum(a * b for a, b in zip(d, up)) / z / TAN
    return (w * 0.5 * (1 + x), h * 0.5 * (1 - y), z)


def strip(args):
    from PIL import Image, ImageDraw
    out, root = args[0], args[1]
    side = args[args.index("--eye") + 1] if "--eye" in args else "L"
    size = int(args[args.index("--size") + 1]) if "--size" in args else 120
    labels = args[args.index("--labels") + 1].split(",") if "--labels" in args else ["before", "now"]
    across = float(args[args.index("--across") + 1]) if "--across" in args else 16.0
    peak = int(args[args.index("--peak") + 1]) if "--peak" in args else 0  # only this many frames from the worst on
    sides = ["L", "R"] if side == "LR" else [side]
    subjects = [a.split("=") for a in args[2:] if "=" in a and not a.startswith("--")]
    rows = []
    for name, logs in subjects:
        ent = None
        if ":" in name:
            name, ent = name.split(":")
            ent = int(ent)
        for label, log in zip(labels, logs.split(",")):
            tag = os.path.splitext(os.path.basename(log))[0]
            cells = []
            mine = [s for s in shots(log) if ent is None or s["ent"] == ent]
            if peak and mine:
                k = max(range(len(mine)), key=lambda i: mine[i]["turned"])
                mine = mine[k:k + peak]
            for s, side in [(s, e) for s in mine for e in sides]:
                if side not in s["eyes"]:
                    continue
                file, eye, angles = s["eyes"][side]
                path = os.path.join(root, tag, file)
                if not os.path.exists(path):
                    continue
                im = Image.open(path).convert("RGB")
                mid = [(a + b) * 0.5 for a, b in zip(s["wrist"], s["grip"])]
                at = project(mid, eye, angles, im.width, im.height)
                if at is None:
                    continue
                # (the cut: `across` units across at the wrist's distance)
                half = max(8.0, across * 0.5 / at[2] / TAN * im.width * 0.5)
                box = [int(at[0] - half), int(at[1] - half), int(at[0] + half), int(at[1] + half)]
                cells.append((im.crop(box).resize((size, size), Image.LANCZOS), s))
            rows.append((f"{name}, {label}", cells))
    cols = max((len(c) for _, c in rows), default=0)
    sheet = Image.new("RGB", (cols * size, len(rows) * (size + 12)), (20, 20, 20))
    draw = ImageDraw.Draw(sheet)
    for j, (label, cells) in enumerate(rows):
        y = j * (size + 12)
        for i, (im, s) in enumerate(cells):
            sheet.paste(im, (i * size, y + 12))
            draw.text((i * size + 2, y + 1), f"{s['turned']:.0f}", fill=(255, 220, 120))
        draw.text((24, y + 1), label, fill=(230, 230, 230))
        print(f"{label}: {len(cells)} frames; degrees past the wrist's most: " + " ".join(f"{s['turned']:.0f}" for _, s in cells))
    sheet.save(out, quality=82) if out.lower().endswith((".jpg", ".jpeg")) else sheet.save(out)
    print(f"wrote {out} ({sheet.width}x{sheet.height}, {os.path.getsize(out) // 1024} KB)")


if __name__ == "__main__":
    if len(sys.argv) >= 3 and sys.argv[1] == "windows":
        windows(sys.argv[2:])
    elif len(sys.argv) >= 5 and sys.argv[1] == "strip":
        strip(sys.argv[2:])
    else:
        print(__doc__)
