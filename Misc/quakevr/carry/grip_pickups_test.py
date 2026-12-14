"""Stationary direct pickups and handovers, using rendered skin on real mock grabs.

python Misc/quakevr/carry/grip_pickups_test.py <worker> [case ...]
Case names (e.g. rock0, rock0-tilted, stick-bottom) are also replay selectors.
See grip_contacts_test.py for randomized approaches.
"""
import math
import re
import sys
from pathlib import Path

from grip_contacts_test import HANDS, contact_issue
from grip_gap_test import NO_SHAKE, grip, hand, run, waits

# The firing range has small ammo, both health sizes, mega and three armour
# skins. The toolgun can also spawn the large ammo. Cells number in reverse.
RANGE = {f"{kind}{size}": f"maps/b_{kind}{size}.bsp"
         for kind in ("rock", "shell", "nail", "batt") for size in (0, 1)}
RANGE.update({f"bh{n}": f"maps/b_bh{n}.bsp" for n in (10, 25, 100)})
RANGE.update({key: "progs/armor.mdl" for key in ("armor1", "armor2", "armorInv")})
RANGE.update({"lava": "maps/b_lnail0.bsp", "multi": "maps/b_mrock1.bsp", "plasma": "maps/b_plas1.bsp"})
YARD = {"stick": "progs/vr_dynamite.mdl", "bundle": "progs/vr_dynbundle.mdl", "torch": "progs/vrtorch.mdl",
        "brick": "progs/vr_brick1.mdl", "half": "progs/vr_brick3.mdl", "stone": "progs/vr_rock2.mdl"}
FILTER = (r"^CASE |^ONE |^BOTH |^REST |^KEEP |^GQA|vr_rigid_place|rror|Unknown command|^exit=|"
          r"^carry check: (main|off) hand: drawn|^spawntest:|^vr_physics_spawn:")


def trials():
    for key in RANGE:
        if key.startswith("armor"):
            yield key, key, 1, (0, -65, -50), (4, 0, 8)
        else:
            yield key, key, 1, (0, 0, 0), (0, 0, 0)
        yield key + "-tilted", key, 0, (0, 65, 50), (4, 0, 8) if key.startswith("armor") else (0, 0, 0)
    for key in ("stick", "bundle"):
        yield key + "-bottom", key, 1, (0, 0, 0), (0, 0, -3)
        yield key + "-inverted", key, 0, (0, 0, 180), (0, 0, -2.5)
        yield key + "-horizontal", key, 1, (90, 0, 0), (0, 0, -2)
        yield key + "-diagonal", key, 0, (40, 35, -20), (0, 0, 2)
    yield "torch-handle", "torch", 1, (90, 0, 0), (-10, 0, 0)
    yield "torch-head", "torch", 0, (0, 0, 0), (-1, 0, 0)
    yield "torch-mid", "torch", 1, (55, 60, 0), (-5, 0, 0)
    yield "brick-end", "brick", 1, (0, 0, 0), (3, 0, 0)
    yield "brick-short", "brick", 0, (0, 90, 90), (2.5, 0, 0)
    yield "brick-thin", "brick", 0, (0, 0, 90), (-2.5, 0, 0)
    yield "half-thin", "half", 1, (0, 90, 90), (0, 0, 0)
    yield "stone-edge", "stone", 0, (20, 45, 70), (1.5, 0, 0)


def commands(rows, yard):
    cfg = ["developer 1", "sv_random_seed 7", "vr_world_scale 1.2", *NO_SHAKE, "vr_burn_self 0", "vr_walltorch_die_time 0.1",
           "vr_walltorch_relight 0", "vr_prop_two_hands_73 1"]
    if yard:
        cfg += ["setpos -10 563 26 0 0 0"]
    else:
        cfg += ["setpos 316 -556 56 0 0 0", *waits(10), "vr_toolgun_spawn_test 186 189",
                "vr_physics_spawn item_lava_spikes 90 -45", "vr_physics_spawn item_multi_rockets 90 0",
                "vr_physics_spawn item_plasma 90 45"]
    cfg += waits(32)
    for i, (name, key, first, angles, anchor) in enumerate(rows):
        a, b = HANDS[first], HANDS[1-first]
        sign = 1 if first else -1
        x = sign * (.04 if yard else .08)
        prop = "model:" + (YARD if yard else RANGE)[key]
        if key.startswith("armor"):
            prop = "item_" + key
            # The floating display item auto-rotates with server time. Spawn
            # physical armour for each trial, also safe if the last was worn.
            cfg += ["vr_item_float_height 0", "vr_physics_spawn " + prop + " 70 -75", *waits(10)]
        if key == "torch":
            prop = "light_torch_small_walltorch"
        place = "vr_rigid_place %s %s -1.4 0 -2.37 %g %g %g %g %g %g" % (prop, a, *angles, *anchor)
        cfg += ["echo CASE " + name, hand(a, x), hand(b, -sign * .36), *waits(12), place,
                *grip(a, True), *waits(25), "echo ONE", "vr_grip_contacts", "vr_carry_check",
                hand(b, -x, 1.32, -.45, 65, 25 * sign, 20 * sign), *waits(9), *grip(b, True),
                *waits(20), "echo BOTH", "vr_grip_contacts", *waits(29), "echo REST", "vr_grip_contacts",
                *grip(a, False), hand(a, sign * .38), *waits(25), "echo KEEP", "vr_grip_contacts",
                *grip(b, False), *waits(8)]
        park = (-110 + 30 * (i % 7), 490, 36) if yard else (350, -650 + 18 * (i % 10), 36)
        cfg += ["vr_rigid_place %s %d %d %d" % (prop, *park), *waits(6)]
    return cfg


def execute(agent, rows, yard):
    mapname = "vrdestruct" if yard else "vrfiringrange"
    log = run(agent, "grippickups", commands(rows, yard), mapname, FILTER)
    Path("scratch/grippickups_" + mapname + ".log").write_text(log)
    return log



def dot(a, b):
    return sum(x*y for x, y in zip(a, b))


def pose_error(segment, angles, anchor, yard):
    # With setpos yaw 0 and a stationary 70-degree controller the hand axes
    # are world-aligned. Alias pitch is reversed. Compare the rendered axes,
    # including roll, rather than wrapping differences of Euler angles.
    segment = " ".join(segment.split())
    match = re.search(r"drawn in the hand .*? at ([\d. -]+) cm, its x ([\d. -]+), its z\s+([\d. -]+)", segment)
    if not match:
        raise ValueError("missing carry pose")
    pos, x, z = [tuple(map(float, s.split())) for s in match.groups()]
    if any(len(v) != 3 for v in (pos, x, z)):
        raise ValueError("incomplete carry pose")
    y = (z[1]*x[2] - z[2]*x[1], z[2]*x[0] - z[0]*x[2], z[0]*x[1] - z[1]*x[0])
    pitch, yaw, roll = map(math.radians, angles)
    if yard:
        pitch = -pitch
    sp, sy, sr = map(math.sin, (pitch, yaw, roll))
    cp, cy, cr = map(math.cos, (pitch, yaw, roll))
    want_x = (cp*cy, cp*sy, -sp)
    want_y = (sr*sp*cy - cr*sy, sr*sp*sy + cr*cy, sr*cp)
    want_z = (cr*sp*cy + sr*sy, cr*sp*sy - sr*cy, cr*cp)
    cosine = (dot(x, want_x) + dot(y, want_y) + dot(z, want_z) - 1) / 2
    turn = math.degrees(math.acos(max(-1, min(1, cosine))))
    # Ignore the normal push out of the palm. Measure sliding *along*
    # the long axis only, at the same hand point used by vr_rigid_place.
    unit_cm = 3.81 / 1.2
    grip = tuple(v*unit_cm - p for v, p in zip((-1.4, 0, -2.37), pos))
    slide = 0
    if yard:
        slide = abs(dot(x, grip) - anchor[0]*unit_cm) if anchor[0] else abs(dot(z, grip) - anchor[2]*unit_cm)
    return turn, slide


def report(log, rows, yard):
    cases = {s.split()[0]: s for s in re.split(r"(?m)^CASE ", log)[1:]}
    failed, joined, warnings = [], [], 0
    if "exit=0" not in log or "Unknown command" in log or "vr_rigid_place: no such entity" in log:
        failed.append(("mock or placement failed",))
    for name, key, first, angles, anchor in rows:
        model = (YARD if yard else RANGE)[key]
        segments = re.split(r"(?m)^(?:ONE|BOTH|REST|KEEP)\s*$", cases.get(name, ""))
        if len(segments) != 5:
            failed.append((name, "missing samples"))
            continue
        try:
            turn, slide = pose_error(segments[1], angles, anchor, yard)
            print("pose", name, round(turn, 1), "deg", round(slide, 1), "cm")
            if turn > 45:
                failed.append((name, "forced rotation", round(turn, 1), "deg"))
            if slide > 6:
                failed.append((name, "forced slide", round(slide, 1), "cm"))
        except ValueError as exc:
            failed.append((name, str(exc)))
        for stage, segment in zip(("ONE", "BOTH", "REST", "KEEP"), segments[1:]):
            samples = re.findall(r"^GQA (\d) (\S+) (.*)$", segment, re.M)
            hands = {int(h) for h, _, _ in samples}
            want = {"ONE": {first}, "KEEP": {1-first}}.get(stage, {0, 1})
            if stage == "BOTH" and hands == {first}:
                print("miss", name)
                break
            if hands != want or len(samples) != len(want):
                failed.append((name, stage, "wrong hands", hands))
            elif stage == "KEEP":
                joined.append(name)
            for h, actual, values in samples:
                gap = list(map(float, values.split()))
                if actual != model or len(gap) != 6 or not all(map(math.isfinite, gap)):
                    failed.append((name, stage, "bad sample", actual, values))
                    continue
                issue = contact_issue(gap, stage)
                if issue == "depth":
                    warnings += 1
                elif issue:
                    failed.append((name, stage, h, issue, gap))
    if len(joined) < .75*len(rows):
        failed.append(("too few completed transfers", joined))
    for failure in failed:
        print("FAIL", *failure)
    print("grip pickups", len(rows), "cases", len(joined), "handovers", warnings, "depth warnings", len(failed), "failed")
    return bool(failed)


if __name__ == "__main__":
    selected = set(sys.argv[2:])
    unknown = selected - {r[0] for r in trials()}
    if unknown:
        sys.exit("Unknown cases: " + ", ".join(sorted(unknown)))
    failed = False
    for yard in (False, True):
        rows = [r for r in trials() if (r[1] in YARD) == yard and (not selected or r[0] in selected)]
        if rows:
            failed |= report(execute(sys.argv[1], rows, yard), rows, yard)
    sys.exit(failed)
