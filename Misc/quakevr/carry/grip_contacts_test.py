"""Run with py -3 grip_contacts_test.py <worker> [rounds] [seed] [case ...].
Run the original number of rounds and seed with case numbers to replay a subset.
Uses the actual mock controllers, server grab and rendered hand IK in the yard.
"""
import random
import re
import statistics
import sys
from pathlib import Path
from grip_gap_test import hand, waits, grip, run

PROPS = ["vr_dynamite", "vr_dynbundle", "model:progs/vr_rock3.mdl", "light_torch_small_walltorch",
         "model:progs/vr_rock2.mdl", "model:progs/vr_brick3.mdl", "model:progs/vr_brick1.mdl"]
HANDS = ["off", "main"]


def hand_order(i):
    first = (i // len(PROPS) + i % len(PROPS)) % 2
    keep = first if i // len(PROPS) % 4 == 2 else 1 - first
    return first, keep


def cases(rounds, seed, selected):
    cfg = ["developer 1", "vr_debug_grasp 1", "sv_random_seed 7", "setpos -10 563 26 0 0 0", "vr_prop_two_hands_73 1",
           "vr_fatigue_shake 0", "vr_fatigue_shake_angle 0", "vr_walltorch_die_time 0.1", "vr_walltorch_relight 0", "vr_burn_self 0", *waits(32)]
    for i in range(rounds * len(PROPS)):
        if selected and i not in selected:
            continue
        rng = random.Random(seed + i)
        first, keep = hand_order(i)
        a, b = HANDS[first], HANDS[1 - first]
        sign = 1 if first else -1
        prop = PROPS[i % len(PROPS)]
        # Keep the shaft at the hand even though the torch origin is in its head.
        torch = prop.startswith("light")
        pitch = rng.randint(48, 86)
        ang = (rng.randint(-30, 30), 0, 0) if torch else tuple(rng.randint(-90, 90) for _ in range(3))
        place = "vr_rigid_place %s %s %s %d %d %d" % (prop, a, "-1.4 0 -2.37", *ang)
        if torch:
            place += " -10 0 0"
        cfg += ["echo CASE %d" % i, hand(a, sign * .04, pitch=pitch), hand(b, -sign * .32),
                *waits(12), place, *grip(a, True), *waits(23), "echo ONE", "vr_grip_contacts"]
        x = rng.uniform(-.04, .035) * sign
        y = 1.30 + rng.uniform(-.039, .04)
        z = -.45 + rng.uniform(-.03, .03)
        turn = [rng.randint(25, 100), rng.randint(-60, 60), rng.randint(-55, 55)]
        cfg += [hand(b, x, y, z, *turn), *waits(9), *grip(b, True), *waits(20),
                "echo BOTH", "vr_grip_contacts", *waits(29), "echo REST", "vr_grip_contacts"]
        release = HANDS[1 - keep]
        cfg += [*grip(release, False), hand(release, sign * .38 if release == a else -sign * .38),
                *waits(25), "echo KEEP", "vr_grip_contacts", "vr_grasp_bench 3",
                *grip(HANDS[keep], False), *waits(8),
                "vr_rigid_place %s %d 490 36" % (prop, -110 + 30 * (i % len(PROPS))), *waits(6)]
    return cfg


def report(log, expected):
    counts = dict.fromkeys(("ONE", "BOTH", "REST", "KEEP"), 0)
    seen, failures, warnings = set(), [], []
    if "exit=0" not in log or "Unknown command" in log:
        failures.append(("mock did not finish cleanly",))
    for case in re.split(r"(?m)^CASE ", log)[1:]:
        num = int(case.split()[0])
        seen.add(num)
        expected_model = PROPS[num % len(PROPS)].split("/")[-1].split(".")[0]
        if expected_model.startswith("light"):
            expected_model = "vrtorch"
        stages = re.split(r"(?m)^(?:ONE|BOTH|REST|KEEP)\s*$", case)
        if len(stages) != 5:
            failures.append((num, "missing sample"))
            continue
        first, keep = hand_order(num)
        joined = False
        for stage, segment in zip(counts, stages[1:]):
            rows = re.findall(r"^GQA (\d) progs/(\w+)\.mdl (.*)$", segment, re.M)
            hands = {int(row[0]) for row in rows}
            if stage == "BOTH":
                joined = hands == {0, 1}
                if not joined:
                    print("miss", num, expected_model)
                    continue  # Random approaches can miss or be out of reach.
            if stage in ("REST", "KEEP") and not joined:
                continue
            if (stage == "ONE" and hands != {first}) or (stage == "KEEP" and hands != {keep}) or (stage == "REST" and hands != {0, 1}):
                failures.append((num, stage, "wrong or missing hand", hands))
                continue
            counts[stage] += 1
            for h, model, values in rows:
                gap = list(map(float, values.split()))
                if model != expected_model or len(gap) != 6:
                    failures.append((num, stage, h, "unexpected sample", model))
                    continue
                # Allow 5.5 mm for the sparse skin vertices. A wrap can be
                # supported by the palm instead of the thumb. Keep individual
                # deep vertices visible for inspection separately from a whole
                # group of fingers crossing the mesh.
                fingers = sum(d <= .55 for d in gap[1:5])
                reason = ""
                if min(gap) > .55:
                    reason = "floating"
                elif not fingers or (fingers == 1 and gap[0] > .55):
                    reason = "unsupported"
                elif gap[5] > 2.5 and gap[0] > .55:
                    reason = "no palm or thumb opposition"
                elif stage != "BOTH" and sum(d < -1.25 for d in gap[1:5]) >= 2:
                    reason = "multiple fingers inside at rest"
                elif min(gap[:5]) < -1.25:
                    warnings.append((num, stage, h, "depth", gap))
                if reason:
                    failures.append((num, stage, h, reason, gap))
    if seen != expected or not seen:
        failures.append(("missing or unexpected trials", seen ^ expected))
    if counts["BOTH"] < .75 * len(expected) or not counts["KEEP"] == counts["REST"] == counts["BOTH"]:
        failures.append(("too few completed transfers", counts))
    for label, pat in [("fresh finger solve", r"afresh ([\d.]+) us"),
                       ("rest contact check", r"grip check ([\d.]+) us"),
                       ("server fit", r"faces .*? ([\d.]+) us \(shape")]:
        times = sorted(float(x) for x in re.findall(pat, log))
        if times:
            print("%s median %.1f us, p95 %.1f us" % (label, statistics.median(times), times[int(.95 * len(times))]))
    for warning in warnings:
        print("inspect", *warning)
    for failure in failures:
        print("FAIL", *failure)
    print("grip contacts", counts, len(warnings), "depth warnings,", len(failures), "failed")
    return bool(failures)


if __name__ == "__main__":
    agent = sys.argv[1]
    rounds = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    seed = int(sys.argv[3]) if len(sys.argv) > 3 else 1427
    selected = set(map(int, sys.argv[4:]))
    name = "gripcontacts"
    pattern = ("^CASE |^ONE |^BOTH |^REST |^grip check |^KEEP |^GQA|vr_grasp_bench: .*afresh|"
               "gripfit: .*faces|vr_rigid_place|rror|Unknown command|^exit=")
    print("seed", seed, "rounds", rounds)
    log = run(agent, name, cases(rounds, seed, selected), "vrdestruct", pattern)
    Path("scratch/gripcontacts.log").write_text(log)
    sys.exit(report(log, selected or set(range(rounds * len(PROPS)))))
