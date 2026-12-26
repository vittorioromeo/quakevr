"""Compare particle raster counts to GL and check the soft sprite, sun and direct passes.

Run with python Misc/quakevr/vulkan/particle_check.py TREE [--validate] [--lane N].
All four runs are serial. The mock uses a fixed eye size, no foveation and no dynamic scaling.
"""
import argparse
import os
from pathlib import Path
import re
import subprocess

import golden

COMMON = ("sv_random_seed 1;vr_particle_seed 7;vr_dither 0;vr_dynres 0;con_notifytime 0;vr_tips 0;"
          "vr_foveated 0;vr_mock_eye_size 1024;vr_mirror_hz 0;vr_gate_picture off;vr_retro 0;vid_fsaa 0;"
          "r_clearcolor 0;gl_texture_anisotropy 1;vr_gl_sample_shading 0;vr_rain 0;vr_fire_particles 0;"
          "vr_particles 1;vr_soft_particles 1;")
# Count coverage before the alpha cutoff. Even rounding the filtered alpha differently can change the
# skipped fragments of all earlier particles in a stack. The sun scene exercises the usual opaque marks.
COUNTS = ("vr_debug_particle_waste 1;vr_particle_halfres 0;vr_particle_saturate 0;vr_particle_saturate_opacity 1;"
          "map vrfiringrange;wait60;god 1;notarget 1;vr_particle_waste_report;"
          "echo COUNT_FULL;vr_particle_test 4 80;wait8;vr_particle_waste_report;"
          "echo COUNT_HALF;vr_particle_halfres 1;vr_particle_halfres_force 1;vr_particle_test 1 80;wait8;vr_particle_waste_report;"
          "echo COUNT_UNDER;vr_particle_halfres 0;vr_particle_saturate 1;vr_particle_saturate_cover 0;"
          "vr_particle_test 11 80;wait8;vr_particle_waste_report;"
          "echo COUNT_SPLIT;vr_particle_halfres 1;vr_particle_halfres_pixels 30;vr_particle_test 4 80;wait8;vr_particle_waste_report;")
PASSES = ("vr_debug_particle_waste 0;vr_particle_saturate_opacity 0.999;vr_multiview 1;"
          "vr_scenario ambshafts_sky_e1m4;wait110;vr_particle_test 4 140;vr_particle_test quake;wait5;"
          "echo CHECK_SUN;r_passlist 1;wait;r_passlist 0;echo END_SUN;")
DIRECT = ("vr_render_scale 1;vr_exposure 1;vr_gamma 1;vr_contrast 1;vr_grade 0;vr_dither 0;vr_bloom 0;r_oit 0;"
          "vr_tile_grade 1;vr_water_refraction 0;vr_water_foam 0;map e1m1;wait60;vr_particle_test 4 140;"
          "vr_particle_test quake;wait5;echo CHECK_DIRECT;r_passlist 1;wait;r_passlist 0;echo END_DIRECT;")


def require(ok, message):
    if not ok:
        raise SystemExit("FAIL " + message)


def run(args, profile):
    tree = args.ref if profile == "reference" else args.tree
    golden.prepare_lane(tree, "qbase", args.lane)
    root = Path(golden.AGENTS) / args.tree
    out = root / "scratch/particle_check"
    out.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, QVR_LANE=str(args.lane))
    env.setdefault("SLOTS", "6")
    extra = []
    script = COMMON
    if profile == "reference":
        env["QVR_REF_FILES"] = f"@{root.as_posix()}/Quake/ported.txt"
    else:
        script += "vr_multiview %d;" % int(profile == "multiview")
        extra = ["-vkrecordpipelines", (out / (profile + ".txt")).as_posix()]
        if profile == "mobile":
            extra.append("-vkmobile")
        if args.validate:
            from probe.build_probe import SDK
            env.update(VK_LOADER_LAYERS_DISABLE="~implicit~", VK_INSTANCE_LAYERS="VK_LAYER_KHRONOS_validation",
                       VK_LAYER_VALIDATE_SYNC="1", VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC="1", VK_ADD_LAYER_PATH=str(SDK / "Bin"))
            extra.append("-vkdebug")
    script += COUNTS
    if profile in ("pc", "mobile"):
        script += PASSES
    if profile == "mobile":
        script += DIRECT
    script += "echo PARTICLES_DONE;toggleconsole;quit"
    cmd = [golden.BASH, golden.KIT + "/run.sh", tree, "-Draw", "-Full", "-Script", script, "-Timeout", "180",
           "-Filter", "COUNT_|total .*shaded|CHECK_|END_|PASS |PARTICLES_DONE|validation|Unknown command|VUID-|Host_Error"]
    if extra:
        cmd += ["-ExtraArgs", " ".join(extra)]
    result = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    log = result.stdout + result.stderr
    path = out / (profile + ".log")
    path.write_text(log, encoding="utf-8")
    reason = f"{profile} (see {path})"
    require(not result.returncode and "PARTICLES_DONE" in log and "Unknown command" not in log, reason)
    if "-vkdebug" in extra:
        require("validation on" in log and "vk validation: 0 errors" in log, reason)
    counts = [int(x) for x in re.findall(r"COUNT_\w+\s+total\s+(\d+) shaded", log)]
    require(len(counts) == 4 and min(counts) > 0, "missing particle counts " + reason)
    print(profile, "full, half, reverse, split", *counts)
    if profile in ("pc", "mobile"):
        sun = log.split("CHECK_SUN")[-1].split("END_SUN")[0]
        names = re.findall(r'PASS views \d+/\d+ "([^"]+)"', sun)
        expected = ["distances", "effects", "distances", "sun volume half", "particles (half size)",
                    "particles (reverse order)", "particles (reverse order, marks)"]
        seen = iter(names)
        require(all(name in seen for name in expected), "soft sprite and sun pass order " + reason)
    if profile == "mobile":
        direct = log.split("CHECK_DIRECT")[-1].split("END_DIRECT")[0]
        require('"direct" views 2' in direct and '"particles (' not in direct, "direct particle path " + reason)
    return counts


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("tree")
    parser.add_argument("--ref", default="vkref")
    parser.add_argument("--lane", type=int, default=golden.FIRST_LANE)
    parser.add_argument("--validate", action="store_true")
    args = parser.parse_args()
    ref = run(args, "reference")
    for profile in ("pc", "multiview", "mobile"):
        require(run(args, profile) == ref, profile + " particle raster counts")
    print("particle_check PASS")


if __name__ == "__main__":
    main()
