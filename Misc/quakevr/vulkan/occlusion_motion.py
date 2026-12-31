#!/usr/bin/env python3
"""Compare motion, culling decisions and watched poses with and without early alias filtering.

python -B Misc/quakevr/vulkan/occlusion_motion.py --tree vulkan --lane 30
Two serial golden recordings per case, reusing one lane. --only hall skips AD.
"""

import argparse
from collections import Counter
from pathlib import Path
import re
import sys

import golden
import golden_scenes as scenes
import occlusion_check as occ


# Two eyes separately so a fully framed alias normally contributes two instances.
# Shadow transforms can sample a monster even when it is hidden in both eyes.
COMMON = ("vr_stereo_single 0;vr_mock_eye_layers 1;vr_shadow_dlights 0;vr_shadow_maplights 0;"
          "vr_debug_lift 0;reset vr_debug_drawn_moves;" + occ.LIT)
GEAR = re.compile(r"(?:^|/)(?:vrgadget(?:_strap)?|legholster|vrpouch(?:_ammo)?|v_shot)\.", re.I)
BATCH = re.compile(r"^[ \t]*alias\s+(.+?)\s+(\d+) inst\s+(\d+) draws (shade|depth) ent -?\d+ ", re.M)
PASS = re.compile(r"vr_gl_passes: (\d+) alias batches\b(.*?)vr_gl_passes: \d+ passes and ", re.S)
DENSE = 20


def probe(tag):
    # beginFrame prints the previous frame's batches.
    return f"echo OCC_{tag};vr_gl_passes 1;@shot {tag}"


def batches(log, tags):
    blocks = re.findall(r"^OCC_(\w+)[ \t]*\n(.*?)(?=^OCC_|\Z)", log, re.M | re.S)
    if [tag for tag, _ in blocks] != tags:
        raise ValueError(f"expected probes {tags}, got {[tag for tag, _ in blocks]}")
    result = {}
    for tag, block in blocks:
        passes = PASS.findall(block)
        if len(passes) != 1:
            raise ValueError(f"{tag}: expected one vr_gl_passes trace, got {len(passes)}")
        count, text = passes[0]
        rows = BATCH.findall(text)
        if len(rows) != int(count):
            raise ValueError(f"{tag}: parsed only {len(rows)}/{count} alias batches")
        result[tag] = Counter()
        for model, n, draws, kind in rows:
            if kind == "shade" and int(draws):
                result[tag][model] += int(n)
    return result


def watch(label):
    return f"vr_drawnlerp_watch monster_dog;wait30;vr_drawnlerp_watch 0 motion_{label}"


def hall(reference):
    # The mock eye moves independently of the body and server PVS. At +3 m the
    # whole loadout is in front at yaw 0 and behind at 180. No portals here.
    def turn(yaw):
        return f"vr_mock_camera 0 1.65 3 0 {yaw}"

    # r_perf_off does NOT bypass VR_AliasShown's frustum test. A nonmatching
    # drawn-moves filter disables that path via R_AliasTransformsUnlogged, even
    # in the buggy build. Do not have a watch active during any gear probe.
    # Hide hands and held parts only. Leave the unposed wrist gadget and hip
    # holsters in the list, with enough bricks to enter the early cull.
    cmds = [COMMON, "r_perf_off 4194304", "vr_body_mode 0", "vr_hud_mode 1", "vr_shot_hide 2",
            "vr_leg_holster_model_enabled 1", "vr_ammo_pouch_show 0", scenes.HALL,
            "vr_debug_drawn_moves motion_nomatch" if reference else "reset vr_debug_drawn_moves",
            "vr_mock_hand main 0.15 1.35 -0.45 0 0 0", "vr_mock_hand off -0.2 1.35 -0.4 -40 40 60",
            "wait30", "vr_physics_spawn monster_dog 180 0 0 90 yaw", "wait100", turn(0), "wait10",
            f"vr_physics_bigpile {DENSE} 340 bricks", "wait40", "vr_ao_finish",
            probe("front"), watch("front"), turn(35), "wait", turn(55), probe("edge"),
            turn(90), "wait", turn(135), "wait", turn(180), "wait4", probe("away"), watch("away"),
            turn(90), "wait", turn(55), probe("returning"), turn(0), probe("back"), watch("back")]
    return ";".join(cmds)


def magna(reference):
    # Use a busy map and verify actual savings, even during movement.
    # Allow for restRounds (90) + keepFrames (16) before moving. Sample the
    # first frame at each stop, including the reversal, without a long settle.
    _, start, _, places = occ.MAPS[0]
    cmds = [COMMON, f"r_perf_off {4194304 if reference else 0}", "skill 2", start, scenes.CALM, "noclip"]
    for i, point in enumerate([None, places[0], places[1]]):
        if point:
            cmds += ["vr_mock_camera", "setpos %d %d %d 0 %d 0" % point]
        cmds += ["vr_mock_camera 0 1.65 0 0 0", "wait140", probe(f"p{i}_start")]
        previous = 0
        for j, target in enumerate((0.5, -0.5, 0.5)):
            for step in (1, 2, 3, 4):
                x = previous + (target - previous) * step / 4
                cmds += [f"vr_mock_camera {x:g} 1.65 0 0 {x * 50:g}", "wait" if step != 4 else probe(f"p{i}_{j}")]
            previous = target
    return ";".join(cmds)


def record(args, name, script, label):
    scenes.SCENES.clear()
    games = occ.MAPS[0][2] if name == "magna" else ""
    scenes.add("motion_" + name, "moving alias cull", script, timeout=220, games=games)
    sys.argv[1:] = ["record", "--tree", args.tree, "--first-lane", str(args.lane), "--jobs", "1",
                    "--label", label, "--expect", "GOLDEN_DONE"]
    if golden.main():
        raise ValueError(f"{label} recording failed")
    log = (Path(golden.KIT) / "bases" / args.tree / f"qbase.lane{args.lane}" / "qconsole.log").read_text(
        encoding="utf-8", errors="replace")
    # Keep the complete diagnostics before the next run reuses the lane.
    (Path(golden.ROOT) / label / "motion_console.log").write_text(log, encoding="utf-8")
    tags = re.findall(r"echo OCC_(\w+)", script)
    if not tags:
        raise ValueError(f"{label}: no probes")
    return batches(log, tags), log


def gear(counts):
    return Counter({m: n for m, n in counts.items() if GEAR.search(m)})


def check_hall(ref, run, errors):
    watches = {}
    for label, (counts, log) in (("slow", ref), ("normal", run)):
        frames = {}
        for tag in ("front", "away", "back"):
            found = re.findall(rf"drawnlerp: motion_{tag}: (\d+) frames,", log)
            if len(found) != 1:
                errors.append(f"{label}: missing or duplicate {tag} watch")
            else:
                frames[tag] = int(found[0])
        watches[label] = frames
        print(f"{label}: monster_dog watch steps {frames}, front gear {gear(counts['front'])}, "
              f"away gear {gear(counts['away'])}")
        # The diagnostic counts consecutive pairs, not draws. In a hidden
        # segment the 'shape' line can quite correctly have zero captures.
        if frames and (min(frames.values()) < 8 or max(frames.values()) - min(frames.values()) > 1):
            errors.append(f"{label}: lost watched frames {frames}")
        if not gear(counts["front"]) or not gear(counts["back"]):
            errors.append(f"{label}: no visible gear control")
        if gear(counts["away"]):
            errors.append(f"{label}: out-of-frustum gear submitted {gear(counts['away'])}")
        if not re.search(r"vr_physics_spawn: \d+ monster_dog at ", log):
            errors.append(f"{label}: dog did not spawn")
        if sum(n for m, n in counts["front"].items() if "vr_brick" in m) != 2 * DENSE:
            errors.append(f"{label}: expected {DENSE} visible bricks in each eye")
    if watches["slow"] != watches["normal"]:
        errors.append(f"watch counts changed {watches}")
    slow, normal = ref[0], run[0]
    # Count all submitted meshes, including any parts attached to the moving dog.
    for tag in slow:
        if slow[tag] != normal[tag]:
            errors.append(f"{tag}: extra shade instances {normal[tag] - slow[tag]}, missing {slow[tag] - normal[tag]}")


def check_magna(ref, run, errors):
    disabled, enabled = ref[0], run[0]
    saved = {k: sum(disabled[k].values()) - sum(enabled[k].values()) for k in disabled}
    print(f"magna: shade instances saved {saved}")
    if not any(n > 0 and not k.endswith("_start") for k, n in saved.items()):
        errors.append("magna: no evidence of active occlusion during motion")
    for tag, counts in enabled.items():
        if not disabled[tag]:
            errors.append(f"magna {tag}: empty reference")
        extra = counts - disabled[tag]
        if extra:
            errors.append(f"magna {tag}: extra shade instances {extra}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tree", default="vulkan")
    ap.add_argument("--lane", "--first-lane", type=int, default=30)
    ap.add_argument("--label", default="occlusion_motion")
    ap.add_argument("--only", choices=["hall", "magna"])
    args = ap.parse_args()
    if not re.fullmatch(r"[\w-]+", args.label):
        ap.error("bad label")
    errors = []
    for name in ([args.only] if args.only else ["hall", "magna"]):
        a, b = (f"{args.label}_{name}_{side}" for side in ("ref", "run"))
        try:
            ref = record(args, name, hall(True) if name == "hall" else magna(True), a)
            run = record(args, name, hall(False) if name == "hall" else magna(False), b)
            if name == "hall":
                check_hall(ref, run, errors)
            else:
                check_magna(ref, run, errors)
            sys.argv[1:] = ["compare", a, b, "--limit", "0.0001"]
            if golden.main():
                errors.append(f"{name}: stereo comparison failed")
        except (OSError, ValueError) as exc:
            errors.append(f"{name}: {exc}")
    for error in errors:
        print("FAIL", error)
    print(f"occlusion_motion: {len(errors)} failures" if errors else "occlusion_motion: PASS")
    return int(bool(errors))


if __name__ == "__main__":
    sys.exit(main())
