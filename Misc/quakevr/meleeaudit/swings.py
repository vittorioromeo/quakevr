"""Melee audit (docs/vr-port/archive/MELEE_AUDIT_1211.md): the armed humanoids' swings from vr_meleeaudit_log lines.

Usage: python swings.py <kind>=<log> [...] [--sheet out.png --guard out.png --shots <dir with <kind>/ folders>]

Each log holds "MA|" lines (vr_meleeaudit.cpp) and, with vr_meleeaudit_shots, "MASHOT|<time>|<n>" lines naming
screenshots/meleeaudit_<n>_0000.jpg. Prints per swing and per kind: the act's start (the attack decision, VR_AGP_Begin)
to the blade tip's peak speed, to the blow (vr_ag_act_hit) and to its closest pass by the player; the peak speed; when
the tip first leaves the guard; the guard held before (tip and hand in the humanoid's own frame) by the swing's kind.
"""

import math
import os
import statistics
import sys

UNIT_M = 0.0381  # metres per unit (vr_world_scale 1)
ACTS = {1: "punch", 2: "swing", 3: "saw", 4: "shove", 5: "cast", 6: "thrust"}
DIRS = {0: "overhead", 1: "diag R->L", 2: "flat R->L", 3: "rising L->R"}


def vec(s):
    return [float(x) for x in s.split()]


def parse(path):
    rows, shots = {}, []
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            line = line.strip()
            if line.startswith("MASHOT|"):
                p = line.split("|")
                shots.append((float(p[1]), int(p[2])))
                continue
            if not line.startswith("MA|"):
                continue
            p = line.split("|")
            if len(p) < 14:
                continue
            o = vec(p[9])
            rows.setdefault(int(p[2]), []).append(
                dict(t=float(p[1]), cls=p[3], act=int(float(p[4])), at=float(p[5]), kind=int(float(p[6])),
                     hit=int(float(p[7])), org=o[:3], yaw=o[3], hand=vec(p[10]), tip=vec(p[11]), gap=float(p[12]),
                     eye=vec(p[13])))
    return rows, shots


def local(r, p):
    d = [p[i] - r["org"][i] for i in range(3)]
    y = math.radians(r["yaw"])
    return [d[0] * math.cos(y) + d[1] * math.sin(y), -d[0] * math.sin(y) + d[1] * math.cos(y), d[2]]


def dist(a, b):
    return math.sqrt(sum((a[i] - b[i]) ** 2 for i in range(3)))


def angle(u, v):
    nu, nv = math.sqrt(sum(x * x for x in u)), math.sqrt(sum(x * x for x in v))
    if nu == 0 or nv == 0:
        return 0.0
    return math.degrees(math.acos(max(-1.0, min(1.0, sum(u[i] * v[i] for i in range(3)) / (nu * nv)))))


def nearest(rows, t):
    return min(rows, key=lambda r: abs(r["t"] - t))


def swings(rows):
    out, seen = [], set()
    for i, r in enumerate(rows):
        if r["act"] == 0 or r["at"] <= 0 or (r["at"], r["act"]) in seen:
            continue
        if r["at"] - rows[0]["t"] < 0.6:  # (its guard before not logged)
            continue
        seen.add((r["at"], r["act"]))
        t0 = r["at"]
        seg = [x for x in rows if t0 - 0.6 <= x["t"] <= t0 + 1.2]
        cur = [x for x in seg if x["t"] >= t0 and x["at"] == t0]
        if len(cur) < 10:
            continue
        # tip speed (world, m/s) frame to frame
        best, tpk = 0.0, None
        for a, b in zip(cur, cur[1:]):
            dt = b["t"] - a["t"]
            if dt <= 0:
                continue
            v = dist(a["tip"], b["tip"]) / dt * UNIT_M
            if v > best:
                best, tpk = v, b["t"] - t0
        g0 = nearest(seg, t0)
        g0tip = local(g0, g0["tip"])
        leave = next((x["t"] - t0 for x in cur if dist(local(x, x["tip"]), g0tip) > 4.0), None)
        hit = next((x["t"] - t0 for x in cur if x["hit"]), None)
        mg = min(cur[: int(0.9 * 72)], key=lambda x: x["gap"])
        pre = {}
        for dtm in (-0.5, -0.25, 0.0):
            x = nearest(seg, t0 + dtm)
            blade = [x["tip"][k] - x["hand"][k] for k in range(3)]
            toeye = [x["eye"][k] - x["hand"][k] for k in range(3)]
            pre[dtm] = dict(tip=local(x, x["tip"]), hand=local(x, x["hand"]),
                            elev=math.degrees(math.asin(max(-1, min(1, blade[2] / max(1e-6, math.sqrt(sum(c * c for c in blade))))))),
                            ateye=angle(blade, toeye), still=None)
        # stillness just before: the tip's local travel over the 250 ms before
        a, b = nearest(seg, t0 - 0.25), nearest(seg, t0)
        moved = dist(local(a, a["tip"]), local(b, b["tip"]))
        out.append(dict(t0=t0, act=r["act"], kind=r["kind"], peak=best, tpk=tpk, leave=leave, hit=hit, gap=mg["gap"],
                        tgap=mg["t"] - t0, pre=pre, moved=moved, cls=r["cls"]))
    return out


def fmt(v, mult=1000.0, d=0):
    return "-" if v is None else ("%.*f" % (d, v * mult))


def med(xs):
    xs = [x for x in xs if x is not None]
    return statistics.median(xs) if xs else None


def spread(xs):
    xs = [x for x in xs if x is not None]
    return (max(xs) - min(xs)) if len(xs) > 1 else 0.0


def main():
    args = sys.argv[1:]
    opts = {}
    logs = []
    i = 0
    while i < len(args):
        if args[i].startswith("--"):
            opts[args[i][2:]] = args[i + 1]
            i += 2
        else:
            k, p = args[i].split("=", 1)
            logs.append((k, p))
            i += 1
    table, picks, guards = [], [], []
    for kind, path in logs:
        rows, shots = parse(path)
        allsw = []
        for ent, rs in rows.items():
            allsw += swings(rs)
        allsw.sort(key=lambda s: s["t0"])
        print("== %s: %d acts" % (kind, len(allsw)))
        for s in allsw:
            p0 = s["pre"][0.0]
            print("  t0 %.2f %-6s dir %d (%s): leave %s ms, peak %.1f m/s at %s ms, blow %s ms, closest %.0f u at %s ms;"
                  " guard tip fwd/left/up %.0f %.0f %.0f elev %.0f deg, blade-to-eye %.0f deg, tip moved %.1f u in the 250 ms before"
                  % (s["t0"], ACTS.get(s["act"], s["act"]), s["kind"], DIRS.get(s["kind"], "?"), fmt(s["leave"]), s["peak"],
                     fmt(s["tpk"]), fmt(s["hit"]), s["gap"], fmt(s["tgap"]), p0["tip"][0], p0["tip"][1], p0["tip"][2],
                     p0["elev"], p0["ateye"], s["moved"]))
        sw = [s for s in allsw if s["act"] in (1, 2, 3, 6)]
        if sw:
            table.append((kind, sw[0]["cls"], len(sw), med([s["tpk"] for s in sw]), spread([s["tpk"] for s in sw]),
                          med([s["hit"] for s in sw]), spread([s["hit"] for s in sw]), med([s["peak"] for s in sw]),
                          max(s["peak"] for s in sw), med([s["leave"] for s in sw]), med([s["moved"] for s in sw])))
            # guard by direction
            bydir = {}
            for s in sw:
                bydir.setdefault((s["act"], s["kind"]), []).append(s)
            for (act, d), ss in sorted(bydir.items()):
                for dtm in (-0.5, -0.25, 0.0):
                    tips = [x["pre"][dtm]["tip"] for x in ss]
                    m = [statistics.mean(c) for c in zip(*tips)]
                    guards.append((kind, ACTS.get(act, act), DIRS.get(d, d) if act == 2 else d, len(ss), dtm, m,
                                   statistics.mean(x["pre"][dtm]["elev"] for x in ss),
                                   statistics.mean(x["pre"][dtm]["ateye"] for x in ss)))
            # the contact sheet's picks: up to 2 swings of different directions, and one of each direction for the guard
            got = {}
            covered = [s for s in sw if shots and shots[0][0] <= s["t0"] - 0.5 and s["t0"] + 0.6 <= shots[-1][0]]
            for s in covered or sw:
                if s["kind"] not in got:
                    got[s["kind"]] = s
            picks.append((kind, list(got.values()), shots))
    print("\n| kind | entity | acts | decision->peak ms (median, spread) | ->blow ms (median, spread) | peak tip m/s (median, max) | tip leaves guard ms | tip travel in 250 ms before (u) |")
    print("|---|---|---|---|---|---|---|---|")
    for k, cls, n, tpk, tsp, hit, hsp, pk, pmax, leave, moved in table:
        print("| %s | %s | %d | %s (%s) | %s (%s) | %.1f (%.1f) | %s | %.1f |" % (
            k, cls, n, fmt(tpk), fmt(tsp), fmt(hit), fmt(hsp), pk, pmax, fmt(leave), moved))
    print("\nguard (tip in its own frame: fwd, left, up units; blade elevation; blade-to-player's-eye angle) by act/direction:")
    for k, act, d, n, dtm, m, el, ae in guards:
        print("  %-10s %-6s %-12s n=%d at %+4d ms: tip %5.1f %5.1f %5.1f  elev %3.0f  to-eye %3.0f" % (
            k, act, d, n, int(dtm * 1000), m[0], m[1], m[2], el, ae))
    if "sheet" in opts and "shots" in opts:
        sheets(picks, opts)


def sheets(picks, opts):
    from PIL import Image, ImageDraw

    root = opts["shots"]
    tw, th = 144, 120
    cols = [-0.5, -0.25, 0.0] + [0.05 * i for i in range(1, 13)]

    def shot(kind, shots, t):
        if not shots:
            return None
        tt, n = min(shots, key=lambda s: abs(s[0] - t))
        if abs(tt - t) > 0.04:
            return None
        p = os.path.join(root, kind, "meleeaudit_%04d_0000.jpg" % n)
        if not os.path.exists(p):
            return None
        im = Image.open(p)
        w, h = im.size
        box = (int(w * 0.22), int(h * 0.3), int(w * 0.78), int(h * 0.97))  # (the middle: the humanoid ahead)
        return im.crop(box).resize((tw, th))

    def compose(rows, colsel, out, label):
        lw = 170
        img = Image.new("RGB", (lw + tw * len(colsel), 18 + th * len(rows)), (20, 20, 20))
        d = ImageDraw.Draw(img)
        for j, c in enumerate(colsel):
            d.text((lw + j * tw + 4, 3), "%+d ms" % int(round(c * 1000)), fill=(255, 255, 0))
        for i, (kind, s, shots) in enumerate(rows):
            y = 18 + i * th
            d.text((4, y + 4), kind, fill=(255, 255, 255))
            d.text((4, y + 20), "%s %s" % (ACTS.get(s["act"], s["act"]), DIRS.get(s["kind"], s["kind"]) if s["act"] == 2 else s["kind"]), fill=(200, 200, 200))
            d.text((4, y + 36), "peak %.1f m/s @%s ms" % (s["peak"], fmt(s["tpk"])), fill=(200, 200, 200))
            d.text((4, y + 52), "blow @%s ms" % fmt(s["hit"]), fill=(200, 200, 200))
            for j, c in enumerate(colsel):
                im = shot(kind, shots, s["t0"] + c)
                if im is not None:
                    img.paste(im, (lw + j * tw, y))
        img.save(out)
        print("%s: %s (%d rows)" % (label, out, len(rows)))

    rows = []
    for kind, ss, shots in picks:
        for s in ss[:2]:
            rows.append((kind, s, shots))
    compose(rows, cols, opts["sheet"], "contact sheet")
    if "guard" in opts:
        rows = [(kind, s, shots) for kind, ss, shots in picks for s in ss]
        compose(rows, [-0.5, -0.25, 0.0, 0.15, 0.3], opts["guard"], "guard sheet")


if __name__ == "__main__":
    main()
