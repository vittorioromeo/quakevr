"""swingdrawn.py <log> [<ent>=<name> ...] [--bound <units>]: where an armed enemy's weapon is DRAWN against where the
game has it (ROUND28 "swings3", "swings4"). Reads a play's `MJ|` lines (vr_armjitter_log 1: each drawn frame, each
armed humanoid: the right weapon's place wanted, `target`, its grip and tip as placed on the solved arm, and what held
the hand off its goal, `why`: reach, shoulder limit, torso clearing, body push, wrist turned back, elbow, skin retry,
the jump ease's share left, the arm retarget's move, the off hand on the second grip (1 + its slide back), the
authored rig's joint limits' move of the weapon off the solved hand; and, where the play was its own server, the weapon in the world as drawn and as the game
has it that frame: the weapon the hit, the parry and the tell read).

For each humanoid, over its frames inside an act (the 'striking' flag):
- the drawn grip from its goal the same frame (units): the most, and 9 of 10 frames;
- the drawn grip from the goal's PATH (the nearest point of the goal's polyline over the frames around): what is left
  when a lag in time is taken out; and that lag in frames where the gap is largest;
- the largest of each `why` amount: which limit held the hand;
- in the world: the drawn grip and the drawn blade (30 units along it) from the game's AT THE TIME DRAWN (a client
  draws the world as it was at its own clock, up to one server frame behind the game's: the game's weapon is taken
  from the frames' own samples at that clock), and from the game's at that moment (the newest: with that delay in).
So a gap that vanishes against the path is a lag (the arm a frame behind a fast goal: the blade passes the same
places, later); a gap that stays is the arm's reach or a limit (the blade is drawn in another place).
- in its blows (the goal moving 3 units a frame or more): the drawn grip from its goal, and of it the LAG: what is
  neither the arm's reach nor the authored rig's joint limits.
--bound: a line `swingdrawn check: PASS|FAIL <name>: ...` per humanoid (in its blows the lag under the bound) and
`swingdrawn: N passed, M failed` (Misc/quakevr/swingdrawn_test.sh).
"""
import math
import sys

POINTS = ["anchor", "chest", "target", "grip", "tip", "wrist", "elbow", "wristL"]
WHY = ["reach", "shoulder", "torso", "body", "wrist back", "elbow", "skin", "ease", "retarget", "second grip", "rig limits"]
WORLD = ["drawnAt", "drawnTip", "gameAt", "gameTip"]
BLOW = 3.0  # a blow: the hand's goal moving this many units a frame or more (its own space)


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
            elif lines and raw and not raw.startswith(("run.ps1", "exit=", "MA|", "sw3_", "sw4_", "SWB|", "swingdrawn")):
                lines[-1] += raw
    for line in lines:
        p = line.split("|")
        if len(p) < 21:
            continue
        try:
            o = vec(p[11])
            row = {"t": float(p[1]), "hf": int(p[2]), "strike": int(p[8]), "msg": float(p[9]), "origin": o[:3], "yaw": o[3]}
            for k, name in enumerate(POINTS):
                row[name] = vec(p[12 + k])
            row["why"] = vec(p[20])
            if len(p) >= 25:
                for k, name in enumerate(WORLD):
                    row[name] = vec(p[21 + k])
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


def game_at(samples, t, key):
    """The game's place `key` at time t: between its samples (each the game's as of its message's time)."""
    lo, hi = 0, len(samples) - 1
    if hi < 0 or t < samples[0]["msg"] - 1e-6 or t > samples[hi]["msg"] + 1e-6:
        return None
    while hi - lo > 1:
        mid = (lo + hi) // 2
        if samples[mid]["msg"] <= t:
            lo = mid
        else:
            hi = mid
    a, b = samples[lo], samples[hi]
    f = 0.0 if b["msg"] <= a["msg"] else max(0.0, min(1.0, (t - a["msg"]) / (b["msg"] - a["msg"])))
    return [x + (y - x) * f for x, y in zip(a[key], b[key])]


def main():
    args = sys.argv[2:]
    bound = None
    if "--bound" in args:
        bound = float(args[args.index("--bound") + 1])
    ents = parse(sys.argv[1])
    names = dict(a.split("=") for a in args if "=" in a and not a.startswith("--"))
    passed = failed = 0
    for ent in sorted(ents):
        rows = sorted(ents[ent], key=lambda r: r["hf"])
        idx = [i for i, r in enumerate(rows) if r["strike"]]
        if len(idx) < 10:
            continue
        gaps, paths, lags = [], [], []
        worst = (0.0, None)
        why = [0.0] * len(WHY)
        wat, wtip, nat, ntip = [], [], [], []
        wworst = (0.0, 0.0)
        samples = []
        for r in rows:
            if "gameAt" in r and (not samples or r["msg"] > samples[-1]["msg"]):
                samples.append(r)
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
            for k in range(min(len(WHY), len(r["why"]))):
                why[k] = max(why[k], abs(r["why"][k]))
            if "gameAt" in r:
                nat.append(dist(r["drawnAt"], r["gameAt"]))
                ntip.append(dist(r["drawnTip"], r["gameTip"]))
                ga, gt = game_at(samples, r["t"], "gameAt"), game_at(samples, r["t"], "gameTip")
                if ga:
                    wat.append(dist(r["drawnAt"], ga))
                    wtip.append(dist(r["drawnTip"], gt))
                    if max(wat[-1], wtip[-1]) > wworst[0]:
                        wworst = (max(wat[-1], wtip[-1]), r["t"])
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
        if wat:
            sa, st = sorted(wat), sorted(wtip)
            print(f"    in the world, drawn from the game's at the time drawn: grip most {sa[-1]:.2f}, 9 of 10 under "
                  f"{p90(sa):.2f}; blade (30 along) most {st[-1]:.2f}, 9 of 10 under {p90(st):.2f} (largest at t "
                  f"{wworst[1]:.2f}); from the game's newest: grip most {max(nat):.2f}, blade most {max(ntip):.2f}")
        # In its blows (the goal moving BLOW units a frame or more): the drawn grip from its goal, and of that what is
        # neither the arm's reach (the solver's own `reach`) nor the authored rig's joint limits' move of the weapon
        # (`rig limits`): both are places the arm cannot go, the same however slowly it is asked; the rest is the lag.
        held = lambda r: abs(r["why"][0]) + (abs(r["why"][10]) if len(r["why"]) > 10 else 0.0)
        blow = [i for i in idx if i > 0 and dist(rows[i]["target"], rows[i - 1]["target"]) >= BLOW]
        bgap = max([dist(rows[i]["grip"], rows[i]["target"]) for i in blow], default=0.0)
        blag = max([dist(rows[i]["grip"], rows[i]["target"]) - held(rows[i]) for i in blow], default=0.0)
        breach = max([abs(rows[i]["why"][0]) for i in blow], default=0.0)
        brig = max([abs(rows[i]["why"][10]) for i in blow if len(rows[i]["why"]) > 10], default=0.0)
        print(f"    in its blows ({len(blow)} frames, the goal moving {BLOW:g} units a frame or more): drawn grip from its "
              f"goal most {bgap:.2f}; of it a lag (neither the arm's reach nor the rig's limits) {blag:.2f}; reach most "
              f"{breach:.2f}, rig limits most {brig:.2f}")
        if bound is not None:
            ok = len(blow) >= 5 and blag < bound
            passed += ok
            failed += not ok
            print(f"swingdrawn check: {'PASS' if ok else 'FAIL'} {name}: in its blows ({len(blow)} frames) the drawn hand "
                  f"keeps up with its goal: {blag:.2f} units behind at most (bound {bound:g}; with the arm's reach and the rig's "
                  f"limits {bgap:.2f})")
    if bound is not None:
        print(f"swingdrawn: {passed} passed, {failed} failed")


if __name__ == "__main__":
    main()
