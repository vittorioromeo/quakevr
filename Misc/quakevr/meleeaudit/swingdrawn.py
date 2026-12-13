"""swingdrawn.py <log> [--out sheet.png]: where an armed enemy's weapon is DRAWN against where the game has it
(ROUND28 "swings3"). Reads a play's `MJ|` lines (vr_armjitter_log 1: each drawn frame, each armed humanoid: the right
weapon's place wanted, `target`, its grip and tip as placed on the solved arm, and what held the hand off its goal,
`why`: reach, shoulder limit, torso clearing, body push, wrist turned back, elbow, skin retry).

For each humanoid, over its frames inside an act (the 'striking' flag):
- the drawn grip from its goal the same frame (units): the most, and 9 of 10 frames;
- the drawn grip from the goal's PATH (the nearest point of the goal's polyline over the frames around): what is left
  when a lag in time is taken out; and that lag in frames where the gap is largest;
- the largest of each `why` amount: which limit held the hand.
So a gap that vanishes against the path is a lag (the arm a frame behind a fast goal: the blade passes the same
places, later); a gap that stays is the arm's reach or a limit (the blade is drawn in another place).
"""
import math
import sys

POINTS = ["anchor", "chest", "target", "grip", "tip", "wrist", "elbow", "wristL"]
WHY = ["reach", "shoulder", "torso", "body", "wrist back", "elbow", "skin"]


def vec(s):
    return [float(x) for x in s.split()]


def parse(path):
    ents = {}
    lines = []
    with open(path, encoding="utf-8", errors="replace") as f:
        for raw in f:
            raw = raw.rstrip("\r\n")
            if raw.startswith("MJ|"):
                lines.append(raw)
            elif lines and raw and not raw.startswith(("run.ps1", "exit=", "MA|", "sw3_", "SWB|")):
                lines[-1] += raw
    for line in lines:
        p = line.split("|")
        if len(p) < 21:
            continue
        try:
            o = vec(p[11])
            row = {"t": float(p[1]), "hf": int(p[2]), "strike": int(p[8]), "origin": o[:3], "yaw": o[3]}
            for k, name in enumerate(POINTS):
                row[name] = vec(p[12 + k])
            row["why"] = vec(p[20])
        except ValueError:
            continue
        ents.setdefault(int(p[3]), []).append(row)
    return ents


def dist(a, b):
    return math.sqrt(sum((x - y) ** 2 for x, y in zip(a, b)))


def seg_dist(p, a, b):
    ab = [y - x for x, y in zip(a, b)]
    l2 = sum(x * x for x in ab)
    if l2 < 1e-12:
        return dist(p, a), 0.0
    t = max(0.0, min(1.0, sum((x - y) * z for x, y, z in zip(p, a, ab)) / l2))
    return dist(p, [x + t * z for x, z in zip(a, ab)]), t


def main():
    ents = parse(sys.argv[1])
    names = dict(a.split("=") for a in sys.argv[2:] if "=" in a and not a.startswith("--"))
    for ent in sorted(ents):
        rows = sorted(ents[ent], key=lambda r: r["hf"])
        idx = [i for i, r in enumerate(rows) if r["strike"]]
        if len(idx) < 10:
            continue
        gaps, paths, lags = [], [], []
        worst = (0.0, None)
        why = [0.0] * 7
        for i in idx:
            r = rows[i]
            g = dist(r["grip"], r["target"])
            best, lag = g, 0.0
            for j in range(max(0, i - 6), min(len(rows) - 1, i + 2)):
                d, t = seg_dist(r["grip"], rows[j]["target"], rows[j + 1]["target"])
                if d < best:
                    best, lag = d, i - (j + t)
            gaps.append(g)
            paths.append(best)
            lags.append(lag)
            if g > worst[0]:
                worst = (g, (r["t"], best, lag, list(r["why"])))
            for k in range(min(7, len(r["why"]))):
                why[k] = max(why[k], abs(r["why"][k]))
        gs, ps = sorted(gaps), sorted(paths)
        p90 = lambda a: a[min(len(a) - 1, int(len(a) * 0.9))]
        name = names.get(str(ent), f"ent {ent}")
        print(f"{name}: {len(idx)} act frames; drawn grip from its goal: most {gs[-1]:.2f}, 9 of 10 under {p90(gs):.2f}; "
              f"from the goal's path: most {ps[-1]:.2f}, 9 of 10 under {p90(ps):.2f}")
        if worst[1]:
            t, best, lag, w = worst[1]
            print(f"    at its largest (t {t:.2f}): {best:.2f} from the path, {lag:.1f} frames behind; why: "
                  + ", ".join(f"{n} {v:.2f}" for n, v in zip(WHY, w) if abs(v) > 0.005))
        print("    largest of each limit over the acts: " + ", ".join(f"{n} {v:.2f}" for n, v in zip(WHY, why)))


if __name__ == "__main__":
    main()
