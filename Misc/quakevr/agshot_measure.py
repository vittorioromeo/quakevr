"""agshot_measure.py -- the armed humanoids' shots against their guns' drawn lines (vr_agrunt_shot_drawn; agshotmeasure,
archive/ROUND26.md): seeded fights against the mock player (god mode), every shot recorded (vr_agshot_start .. vr_agshot_dump:
as fired and as the other setting would fire it), over vr_agrunt_test 235's 30 s census (his damage, hits, their shots,
a hash of the game). A measurement: it changes nothing.
  python Misc/quakevr/agshot_measure.py run <outdir> <label> <scenario> <seed> [cvar=value ...]
  python Misc/quakevr/agshot_measure.py table <csv> [<csv> ...]       (the per-weapon table, markdown)
  python Misc/quakevr/agshot_measure.py same <base.csv> <other.csv>    (two runs' shots row by row: the drawn turn's spread)
Runs through the kit's run.sh (fast mode: every frame 1/72 s of game time)."""
import csv
import math
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import qvrtest  # noqa: E402

TREE = os.path.basename(os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..")))
W = "vr_waituntil host_framerate == 99 %d"
SEEDS = "sv_random_seed {s};vr_particle_seed {s};vr_map_seed {s};vr_bench_seed {s};skill 2;developer 0"
MELEE = ("fists", "axe", "sword", "dagger", "crowbar", "chainsaw", "shadowaxe", "adsword")
GUNS_ONLY = ";".join("vr_agrunt_w_%s 0" % w for w in MELEE)
KINDS = ("monster_vr_grunt", "monster_vr_enforcer", "monster_vr_knight", "monster_vr_hknight")
KINDS_AD = ("monster_vr_dguard", "monster_vr_dcrossbow")


def ranged(kinds, rows):
    """4 a row, each row farther (160 units on, 150 apart): short, medium and long range."""
    out = []
    for i in range(4 * rows):
        out.append("vr_physics_spawn %s %d %g" % (kinds[i % len(kinds)], 160 + (i // 4) * 150, ((i % 4) - 1.5) * 96))
    return ";".join(out)


SCEN = {
    # 24 armed humanoids (grunts, enforcers, knights, death knights) at 160..910 units, guns only, in front of him
    "range24": "map vrfiringrange;" + W % 120 + ";god 1;vr_agshot_start;" + GUNS_ONLY + ";" + ranged(KINDS, 6) + ";" + W % 90,
    # AD's death guard and crossbow knight rows (12), guns only
    "adrigs": "map vrfiringrange;" + W % 120 + ";god 1;vr_agshot_start;" + GUNS_ONLY + ";" + ranged(KINDS_AD, 3) + ";" + W % 90,
    # one armed grunt 600 units off (no infighting: the game the same however it's drawn, cvar 0), guns only
    "solo": "map vrfiringrange;" + W % 120 + ";god 1;vr_agshot_start;" + GUNS_ONLY + ";vr_physics_spawn monster_vr_grunt 600 0;" + W % 90,
    # ... him looking back at once (it out of his view: the arms' LOD's unseen tier)
    "solobehind": "map vrfiringrange;" + W % 120 + ";god 1;vr_agshot_start;" + GUNS_ONLY +
                  ";vr_physics_spawn monster_vr_grunt 600 0;vr_mock_look 0 180;" + W % 90,
    # the same, the pool as it ships (melee too)
    "pool24": "map vrfiringrange;" + W % 120 + ";god 1;vr_agshot_start;" + ranged(KINDS, 6) + ";" + W % 90,
    # questopt2's scene: hip1m1, every monster brought in and woken onto him (40 armed humanoids)
    "hip1m1": "map hip1m1;" + W % 180 + ";god 1;vr_agshot_start;vr_test_monsters 4;" + W % 30 + ";vr_test_monsters 2;" + W % 300,
}
FIELDS = ("think_lod", "frames", "dmg", "hits", "shots", "kills", "skips", "monsters", "game")


def run(outdir, label, scen, seed, extra):
    os.makedirs(outdir, exist_ok=True)
    path = os.path.join(outdir, label + ".csv").replace("\\", "/")
    pre = SEEDS.format(s=seed) + "".join(";" + e.replace("=", " ") for e in extra)
    end = ("vr_agrunt_test 235;vr_waitprint 9000 \"aglod census\";vr_agshot_stop;vr_agarms_cost;vr_agshot_dump %s;"
           "vr_agshot_report;toggleconsole;quit" % path)
    text = qvrtest.run_sh(TREE, ["-Timeout", "700", "-QuitOn", "agshot report", "-Filter",
                                 "aglod census|agshot report|agshot:.*written|agarms cost|low-impact|Host_Error|SV_Error|TIMEOUT",
                                 "-Script", pre + ";" + SCEN[scen] + ";" + end], timeout=780)
    m = re.search(r"aglod census: " + r"\s+".join(f + r"\s+(-?[0-9.]+)" for f in FIELDS), text)
    r = re.search(r"agshot report: (.*)", text)
    census = dict(zip(FIELDS, m.groups())) if m else None
    for extra_line in re.findall(r"(agarms cost: .*|.*low-impact.*)", text):
        print("agshot_measure %s: %s" % (label, extra_line))
    print("agshot_measure %s: census %s" % (label, census))
    print("agshot_measure %s: %s" % (label, r.group(1) if r else "NO REPORT"))
    with open(os.path.join(outdir, "runs.tsv"), "a", encoding="utf-8") as f:
        f.write("\t".join([label, scen, str(seed), " ".join(extra), str(census), r.group(1) if r else "NO REPORT"]) + "\n")


def load(paths):
    rows = []
    for p in paths:
        with open(p, encoding="utf-8") as f:
            rows += list(csv.DictReader(f))
    return rows


def pct(xs, q):
    if not xs:
        return float("nan")
    xs = sorted(xs)
    return xs[min(len(xs) - 1, int(q * (len(xs) - 1) + 0.5))]


def mean(xs):
    return sum(xs) / len(xs) if xs else float("nan")


def rng(r):
    d = float(r["range"])
    return "short" if d < 300 else "medium" if d < 700 else "long"


def summary(rows):
    n = len(rows)
    dr = [r for r in rows if r["drawn"] == "1"]
    ap = [r for r in rows if r["applies"] == "1"]
    turn = [float(r["turn"]) for r in dr]
    sh = [float(r["shift"]) for r in ap]
    gap = [float(r["gap"]) for r in rows]
    h0 = sum(r["hit0"] == "1" for r in rows)
    h1 = sum(r["hit1"] == "1" for r in rows)
    vis0 = [float(r["vis0"]) for r in rows if float(r["vis0"]) >= 0]
    vis1 = [float(r["vis1"]) for r in rows if float(r["vis1"]) >= 0]
    return {
        "n": n,
        "notdrawn": 100.0 * (n - len(dr)) / n if n else 0,
        "cap": 100.0 * sum(float(r["turn"]) >= 30 for r in dr) / n if n else 0,
        "turn": (mean(turn), pct(turn, 0.95), max(turn) if turn else float("nan")),
        "shift": (mean(sh), pct(sh, 0.95), max(sh) if sh else float("nan")),
        "miss": (mean([float(r["miss0"]) for r in rows]), mean([float(r["miss1"]) for r in rows])),
        "gap": (mean(gap), pct(gap, 0.95), max(gap) if gap else float("nan")),
        "hit": (100.0 * h0 / n if n else 0, 100.0 * h1 / n if n else 0),
        "flip": sum(r["hit0"] != r["hit1"] for r in rows),
        "vis": (mean(vis0), mean(vis1)),
    }


def line(name, s):
    return ("| %s | %d | %.0f%% | %.0f%% | %.1f / %.1f / %.1f | %.1f / %.1f / %.1f | %.1f / %.1f | %.2f / %.2f / %.2f | "
            "%.0f%% / %.0f%% (%d) | %.1f / %.1f |" % ((name, s["n"], s["notdrawn"], s["cap"]) + s["turn"] + s["shift"] +
                                                    s["miss"] + s["gap"] + s["hit"] + (s["flip"],) + s["vis"]))


def table(paths):
    rows = [r for r in load(paths) if r["stance"] != "ragdoll"]
    rag = [r for r in load(paths) if r["stance"] == "ragdoll"]
    print("| group | shots | not drawn | >=30 cap | turn deg mean/p95/max | muzzle shift u mean/p95/max | miss at him "
          "u (0 / 1) | lines apart at him u mean/p95/max | reach him 0 / 1 (flips) | off the drawn gun deg (0 / 1) |")
    print("|---|---|---|---|---|---|---|---|---|---|")
    print(line("ALL", summary(rows)))
    for key, title in (("weapon", "weapon"), ("rig", "rig"), ("stance", "stance")):
        for v in sorted(set(r[key] for r in rows)):
            print(line("%s %s" % (title, v.replace("progs/", "")), summary([r for r in rows if r[key] == v])))
    for v in ("short", "medium", "long"):
        sel = [r for r in rows if rng(r) == v]
        if sel:
            print(line("range %s" % v, summary(sel)))
    print("ragdoll shots (never turned): %d" % len(rag))
    sl = [r for r in rows if "slip" in r and float(r["slip"]) >= 0]
    if sl:
        print()
        print("| group (converged shots) | shots | slip deg mean/p95/max | off the drawn gun deg: fired / meant | "
              "miss at him u: fired / meant | reach him: fired / meant |")
        print("|---|---|---|---|---|---|")

        def act(r, k):
            return r[k + ("1" if r["turned"] == "1" else "0")]

        def slipline(name, g):
            s = [float(r["slip"]) for r in g]
            vf = [float(act(r, "vis")) for r in g if float(act(r, "vis")) >= 0]
            vm = [float(r["visfix"]) for r in g if float(r["visfix"]) >= 0]
            print("| %s | %d | %.1f / %.1f / %.1f | %.1f / %.1f | %.1f / %.1f | %.0f%% / %.0f%% |" % (
                name, len(g), mean(s), pct(s, 0.95), max(s), mean(vf), mean(vm),
                mean([float(act(r, "miss")) for r in g]), mean([float(r["missfix"]) for r in g]),
                100.0 * sum(act(r, "hit") == "1" for r in g) / len(g), 100.0 * sum(r["hitfix"] == "1" for r in g) / len(g)))
        slipline("ALL", sl)
        for v in sorted(set(r["weapon"] for r in sl)):
            slipline("weapon " + v, [r for r in sl if r["weapon"] == v])
    pe = [float(r["pred_err"]) for r in rows]
    print("check: the fired line off the predicted one for the setting in force: max %.3f deg (99: muzzle off)" % max(pe))


def same(a, b):
    ra, rb = load([a]), load([b])
    n = min(len(ra), len(rb))
    for i in range(n):  # (the shots before the two games part: the same shot, two ways of drawing it)
        if ra[i]["weapon"] != rb[i]["weapon"] or abs(float(ra[i]["range"]) - float(rb[i]["range"])) > 0.5:
            n = i
            break
    keyd = sum(ra[i]["weapon"] != rb[i]["weapon"] or abs(float(ra[i]["range"]) - float(rb[i]["range"])) > 0.5
               for i in range(n))
    both = [(float(ra[i]["turn"]), float(rb[i]["turn"])) for i in range(n)
            if ra[i]["drawn"] == "1" and rb[i]["drawn"] == "1"]
    only = sum((ra[i]["drawn"] == "1") != (rb[i]["drawn"] == "1") for i in range(n))
    dt = [abs(x - y) for x, y in both]
    ap = sum((ra[i]["applies"] == "1") != (rb[i]["applies"] == "1") for i in range(n))
    print("same %s vs %s: shots %d / %d, shots differing (weapon or range) %d; drawn in one only %d; applies differ %d; "
          "turn diff where both drawn (n %d): mean %.2f p95 %.2f max %.2f deg" %
          (os.path.basename(a), os.path.basename(b), len(ra), len(rb), keyd, only, ap, len(both), mean(dt),
           pct(dt, 0.95), max(dt) if dt else float("nan")))


if __name__ == "__main__":
    if sys.argv[1] == "run":
        run(sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5], sys.argv[6:])
    elif sys.argv[1] == "table":
        table(sys.argv[2:])
    elif sys.argv[1] == "same":
        same(sys.argv[2], sys.argv[3])
