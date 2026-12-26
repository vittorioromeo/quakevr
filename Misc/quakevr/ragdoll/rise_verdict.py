"""rise_verdict.py <log>... -- rise_test.sh's reading of the get-ups' "risecheck" lines (vr_knockdown_debug 1), the
console's wrapped lines joined. Each "== <case>" of the log: its rises, the worst of each figure, the bad ones; PASS or
FAIL a case (LIMITED=<regex>: the cases the limits are for; the others are numbers only), the count last."""

import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import qvrtest  # noqa: E402

LIMITS = {"over": 4.0, "feet": 0.1, "up": 60.0}  # units over its standing height, s, units/s
LINE = re.compile(
    r"risecheck: (\d+) (\S+) (risen|lost) from its (\w+): over (-?[\d.]+) \(its clip.s (-?[\d.]+)\) at ([\d.]+), up (-?\d+) pelvis (-?\d+), "
    r"air ([\d.]+), feet ([\d.]+), upright (-?[\d.]+) \(its clip.s (-?[\d.]+)\), took ([\d.]+), turned over (\d)"
)


def main():
    limited = re.compile(os.environ.get("LIMITED", "."))
    verbose = "-v" in sys.argv
    tally = qvrtest.Tally("rise_test")
    every = []
    for path in [a for a in sys.argv[1:] if a != "-v"]:
        text = open(path, encoding="utf-8", errors="replace").read()
        for part in re.split(r"^== ", text, flags=re.M)[1:]:
            name, _, body = part.partition("\n")
            body = re.sub(r"\s+", " ", body)
            begun = len(re.findall(r"getup: \d+ rises through", body))
            rises = []
            for m in LINE.finditer(body):
                r = {
                    "how": m[3], "lay": m[4], "over": float(m[5]), "clipover": float(m[6]), "at": float(m[7]),
                    "up": float(m[8]), "pelvis": float(m[9]), "air": float(m[10]), "feet": float(m[11]),
                    "upright": float(m[12]), "clip": float(m[13]), "took": float(m[14]), "rolled": m[15] == "1",
                }  # fmt: skip
                # (Its hips upside down while up. At -0.67 its legs were over its head: the clip's own -0.56 is no
                # excuse, that is a curl on its back, its hips on the floor and not counted.)
                r["flip"] = r["upright"] < -0.35
                r["bad"] = [k for k, most in LIMITS.items() if r[k] > most]
                r["bad"] += ["flip"] if r["flip"] else []
                r["bad"] += ["lost"] if r["how"] == "lost" else []
                rises.append(r)
            every += rises
            n = max(len(rises), 1)
            bad = [r for r in rises if r["bad"]]
            most = {k: max((r[k] for r in rises), default=0.0) for k in ("over", "up", "pelvis", "air", "feet", "took")}
            print(
                f"{name}: {len(rises)} rises of {begun} begun; over {most['over']:.1f}, up {most['up']:.0f} "
                f"(pelvis {most['pelvis']:.0f}), air {most['air']:.2f}, feet {most['feet']:.2f}, "
                f"upright {min((r['upright'] for r in rises), default=0.0):.2f}, "
                f"took {sum(r['took'] for r in rises) / n:.2f} (most {most['took']:.2f}); {len(bad)} bad"
            )
            for r in rises if verbose else bad:
                print(
                    f"    from its {r['lay']:5s} rolled {int(r['rolled'])}: over {r['over']:.1f} (clip {r['clipover']:.1f}) at {r['at']:.2f}, "
                    f"up {r['up']:.0f} pelvis {r['pelvis']:.0f}, air {r['air']:.2f}, feet {r['feet']:.2f}, "
                    f"upright {r['upright']:.2f} (clip {r['clip']:.2f}), took {r['took']:.2f} {' '.join(r['bad'])}"
                )
            if limited.search(name):
                ok = bool(rises) and not bad and begun == len(rises)
                tally.check(ok, f"{name}: every rise clean")
    for rolled in (False, True):
        some = [r for r in every if r["rolled"] == rolled]
        if some:
            print(
                f"{'rolled over first' if rolled else 'no roll'}: {len(some)} rises, {sum(bool(r['bad']) for r in some)} "
                f"bad, {sum(r['flip'] for r in some)} flips, took {sum(r['took'] for r in some) / len(some):.2f} s"
            )
    return tally.verdict()


sys.exit(main())
