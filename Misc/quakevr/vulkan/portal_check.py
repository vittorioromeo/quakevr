"""Check the real gate cameras and their coloured depth marks on both mock Vulkan profiles.

python Misc/quakevr/vulkan/portal_check.py TREE [--validate] [--lane N]
See golden.py for image comparisons of these same cameras.
"""
import argparse
import os
from pathlib import Path
import re
import subprocess

import golden

COMMON = ("sv_random_seed 1;vr_particle_seed 1;vr_dither 0;vr_dynres 0;con_notifytime 0;vr_tips 0;"
          "vr_foveated 0;vr_mock_eye_size 1024;vr_mirror_hz 0;vr_gate_picture off;vid_fsaa 0;"
          "vr_rain 0;vr_detail 0;crosshair 0;r_clearcolor 0;gl_texture_anisotropy 1;vr_gl_sample_shading 0;")
CALM = "wait15;god 1;notarget 1;"
# Name, script up to the test frame, multiview, root eyes that must have a gate, deepest required view.
CASES = (
    ("left", "vr_multiview 1;map start;" + CALM + "setpos 544 1320 24 0 24 0;wait100;", 1, {0}, 1),
    ("right", "setpos 544 1320 24 0 156 0;wait30;", 1, {1}, 1),
    ("centre", "setpos 544 1320 24 0 90 0;wait30;", 1, {0, 1}, 1),
    ("msaa", "vid_fsaa 4;wait30;", 1, {0, 1}, 1),
    ("loop", "vid_fsaa 0;vr_multiview 0;map vrteleporters;" + CALM + "setpos -1560 560 24 0 180 0;wait60;", 0, {0, 1}, 3),
    ("both", "vr_multiview 1;wait15;", 1, {0, 1}, 3),
)


def check(lines, path):
    def require(ok, what):
        if not ok:
            raise SystemExit(f"{what} (see {path})")

    for name, _, stereo, eyes, deepest in CASES:
        frame = lines.split("PORTAL_" + name)[-1].split("PORTAL_")[0]
        require(f'"vr_stereo_single_ran" is "{stereo}"' in frame, name + " stereo mode")
        views = [(int(depth), int(eye)) for depth, eye in re.findall(
            r"view \d+: (\d+) gates? deep through side \d+, for view \d+ \(eye (\d+)\)", frame)]
        require({e for d, e in views if d == 1} == eyes, name + " visible gate eyes")
        require(max(d for d, _ in views) >= deepest, name + " recursion depth")
        marks = re.search(r"vr_portals_marks: (\d+) views through gates\s+vr_portals_marks: (\d+) passed, 0 failed", frame)
        require(marks and int(marks[1]) == len(views) and int(marks[2]) > 0, name + " marks")
        print(f"{path.stem} {name}: {marks[1]} views, {marks[2]} checks passed")


def run(args, profile):
    out = Path(golden.AGENTS) / args.tree / "scratch/portal_check"
    out.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, QVR_LANE=str(args.lane))
    env.setdefault("SLOTS", "6")
    extra = ["-vkrecordpipelines", (out / (profile + ".txt")).as_posix()]
    if profile == "mobile":
        extra.append("-vkmobile")
    if args.validate:
        from probe.build_probe import SDK
        env.update(VK_LOADER_LAYERS_DISABLE="~implicit~", VK_INSTANCE_LAYERS="VK_LAYER_KHRONOS_validation",
                   VK_LAYER_VALIDATE_SYNC="1", VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC="1", VK_ADD_LAYER_PATH=str(SDK / "Bin"))
        extra.append("-vkdebug")
    script = COMMON
    for name, before, *_ in CASES:
        script += before + f"echo PORTAL_{name};vr_stereo_single_ran;vr_portals_view;vr_portals_marks;wait50;"
    script += "echo PORTAL_DONE;toggleconsole;quit"
    cmd = [golden.BASH, golden.KIT + "/run.sh", args.tree, "-Draw", "-Full", "-Script", script, "-Timeout", "320",
           "-Filter", "PORTAL_|vr_portals_marks|VR portals:|for view|vr_stereo_single_ran|validation|Unknown command|VUID-|Host_Error",
           "-ExtraArgs", " ".join(extra)]
    result = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    log = result.stdout + result.stderr
    path = out / (profile + ".log")
    path.write_text(log, encoding="utf-8")
    if result.returncode or "PORTAL_DONE" not in log or "Unknown command" in log:
        raise SystemExit(f"portal run failed (see {path})")
    if args.validate and not ("validation on" in log and "vk validation: 0 errors" in log):
        raise SystemExit(f"validation failed (see {path})")
    check(log, path)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("tree")
    parser.add_argument("--lane", type=int, default=golden.FIRST_LANE)
    parser.add_argument("--validate", action="store_true")
    args = parser.parse_args()
    golden.prepare_lane(args.tree, "qbase", args.lane)
    for profile in ("pc", "mobile"):
        run(args, profile)
    print("portal_check PASS")


if __name__ == "__main__":
    main()
