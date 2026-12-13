"""The armed humanoids' arms as drawn, frame by frame (ROUND28 "meleesmooth"): reads vr_armjitter_log's "MJ|" lines.

Usage: python armjitter.py <label>=<log> [...] [--plot out.png] [--ent N] [--all]

Per log and humanoid, while it moves and is not striking (--all: every frame): each point's change of step a frame (the
second difference, as units at 72 Hz) in the humanoid's own space and in the world: rms, 99 of 100, most; and the same
split by what happened that frame: an animation frame began (10 Hz), a pose message arrived (a server tick), neither.
Points: anchor (the animation's chest vertex), chest (its joint as posed), target (the weapon's place wanted), grip and
tip (the weapon as placed), wrist, elbow, the left wrist. --plot: the tip's and the wrist's height and side in its own
space over time, one row per log.
"""

import math
import sys

POINTS = ["anchor", "chest", "target", "grip", "tip", "wrist", "elbow", "wristL"]
DT72 = 1.0 / 72.0


def vec(s):
    return [float(x) for x in s.split()]


def parse(path):
    ents = {}
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            i = line.find("MJ|")
            if i < 0:
                continue
            p = line[i:].strip().split("|")
            if len(p) < 20:
                continue
            try:
                o = vec(p[11])
                row = {
                    "t": float(p[1]),
                    "hf": int(p[2]),
                    "frame": int(p[4]),
                    "pose1": int(p[5]),
                    "pose2": int(p[6]),
                    "blend": float(p[7]),
                    "strike": int(p[8]),
                    "msg": float(p[9]),
                    "origin": o[:3],
                    "yaw": o[3],
                    "scale": o[4],
                }
                for k, name in enumerate(POINTS):
                    row[name] = vec(p[12 + k])
                row["why"] = vec(p[20]) if len(p) > 20 else []
            except ValueError:
                continue
            ents.setdefault(int(p[3]), []).append(row)
    return ents


def world(r, v):
    c, s = math.cos(math.radians(r["yaw"])), math.sin(math.radians(r["yaw"]))
    x, y, z = (a * r["scale"] for a in v)
    return [r["origin"][0] + c * x - s * y, r["origin"][1] + s * x + c * y, r["origin"][2] + z]


def d2(a, b, c, dt0, dt1):
    k = DT72 * DT72 / (0.5 * (dt0 + dt1))
    return math.sqrt(sum((((c[i] - b[i]) / dt1 - (b[i] - a[i]) / dt0) * k) ** 2 for i in range(3)))


def stats(v):
    if not v:
        return (0, 0.0, 0.0, 0.0)
    v = sorted(v)
    rms = math.sqrt(sum(x * x for x in v) / len(v))
    return (len(v), rms, v[min(len(v) - 1, int(len(v) * 0.99))], v[-1])


def analyse(rows, every):
    out = {}  # (point, space, cause) -> list
    for i in range(2, len(rows)):
        a, b, c = rows[i - 2], rows[i - 1], rows[i]
        if c["hf"] != b["hf"] + 1 or b["hf"] != a["hf"] + 1:
            continue
        dt0, dt1 = b["t"] - a["t"], c["t"] - b["t"]
        if dt0 <= 0 or dt1 <= 0:
            continue
        speed = math.dist(c["origin"], a["origin"]) / (dt0 + dt1)
        if not every and (speed < 40.0 or a["strike"] or b["strike"] or c["strike"]):
            continue
        # (the step that changed between b and c, or a and b)
        cause = "anim" if (c["pose2"] != b["pose2"] or b["pose2"] != a["pose2"]) else (
            "msg" if (c["msg"] != b["msg"]) != (b["msg"] != a["msg"]) else "none")
        for name in POINTS:
            m = d2(a[name], b[name], c[name], dt0, dt1)
            w = d2(world(a, a[name]), world(b, b[name]), world(c, c[name]), dt0, dt1)
            for cz in ("all", cause):
                out.setdefault((name, "own", cz), []).append(m)
                out.setdefault((name, "world", cz), []).append(w)
        w = d2(a["origin"], b["origin"], c["origin"], dt0, dt1)
        for cz in ("all", cause):
            out.setdefault(("origin", "world", cz), []).append(w)
    return out


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    plot = None
    only = None
    every = "--all" in sys.argv
    for i, a in enumerate(sys.argv):
        if a == "--plot":
            plot = sys.argv[i + 1]
            args.remove(plot)
        if a == "--ent":
            only = int(sys.argv[i + 1])
            args.remove(sys.argv[i + 1])
    series = []
    for arg in args:
        label, path = arg.split("=", 1)
        ents = parse(path)
        for ent, rows in sorted(ents.items()):
            if only is not None and ent != only:
                continue
            res = analyse(rows, every)
            n = len(res.get(("wrist", "own", "all"), []))
            fps = (len(rows) - 1) / max(rows[-1]["t"] - rows[0]["t"], 1e-6)
            print(f"== {label} ent {ent}: {len(rows)} frames at {fps:.0f} a second, {n} measured")
            if n == 0:
                continue
            print("   point   space  | all: rms   p99   most | anim frame began: n rms most | message step: n rms most | neither: n rms most")
            for name in POINTS + ["origin"]:
                for space in ("own", "world"):
                    if (name, space, "all") not in res:
                        continue
                    al = stats(res[(name, space, "all")])
                    an = stats(res.get((name, space, "anim"), []))
                    ms = stats(res.get((name, space, "msg"), []))
                    no = stats(res.get((name, space, "none"), []))
                    print(f"   {name:7s} {space:6s} | {al[1]:8.3f} {al[2]:5.2f} {al[3]:6.2f} | {an[0]:5d} {an[1]:6.3f} {an[3]:6.2f} |"
                          f" {ms[0]:5d} {ms[1]:6.3f} {ms[3]:6.2f} | {no[0]:5d} {no[1]:6.3f} {no[3]:6.2f}")
            series.append((f"{label} ent {ent}", rows))
    if plot and series:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
        fig, axes = plt.subplots(len(series), 2, figsize=(15, 3.2 * len(series)), squeeze=False)
        for r, (label, rows) in enumerate(series):
            # the longest run of moving, not striking frames: 1.2 s of it
            t0 = rows[0]["t"]
            best, cur = (0, 0), 0
            for i in range(1, len(rows)):
                moving = math.dist(rows[i]["origin"], rows[i - 1]["origin"]) > 40.0 * max(rows[i]["t"] - rows[i - 1]["t"], 1e-6)
                if moving and not rows[i]["strike"]:
                    cur += 1
                    if cur > best[1] - best[0]:
                        best = (i - cur, i)
                else:
                    cur = 0
            seg = rows[best[0]:best[1]]
            if seg:
                seg = [x for x in seg if x["t"] - seg[0]["t"] <= 1.2]
                t0 = seg[0]["t"]
            ts = [x["t"] - t0 for x in seg]
            for c, (name, axis, what) in enumerate((("tip", 2, "tip height"), ("wrist", 2, "wrist height"))):
                ax = axes[r][c]
                ax.plot(ts, [x[name][axis] for x in seg], ".-", ms=3, lw=0.8, label=f"{what} (own space)")
                ax.plot(ts, [x[name][1] for x in seg], ".-", ms=3, lw=0.8, label=f"{name} side (own space)")
                ax.plot(ts, [x["anchor"][2] for x in seg], "-", lw=0.6, color="gray", label="the animation's chest height")
                for i in range(1, len(seg)):
                    if seg[i]["pose2"] != seg[i - 1]["pose2"]:
                        ax.axvline(ts[i], color="red", lw=0.4, alpha=0.5)
                ax.set_title(f"{label}: {what}; red: an animation frame begins", fontsize=9)
                ax.legend(fontsize=7, loc="upper right")
                ax.grid(alpha=0.3)
        fig.tight_layout()
        fig.savefig(plot, dpi=80)
        print("plot:", plot)


if __name__ == "__main__":
    main()
