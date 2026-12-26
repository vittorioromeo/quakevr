"""Compare the six faces of a held weapon's cube to the masked OpenGL reference.
  python Misc/quakevr/vulkan/envmap_check.py <tree> [--lane 41] [--ref vkref] [--validate]
The mock holds a lightning gun. Runs in sequence, first the reference, then the PC and mobile profiles.
"""

import argparse
import os
from pathlib import Path
import re
import subprocess
import sys

import numpy as np
from PIL import Image

import golden

SCRIPT = ("vr_flat_visor 0;vr_detail 0;vr_shadow_dlights 0;vr_shadow_maplights 0;vr_rain 0;crosshair 0;"
          "r_clearcolor 0;gl_texture_anisotropy 1;vr_gl_sample_shading 0;vr_weapon_reflections 2;vr_retro 1;"
          "vr_water_reflections 1;map vrfiringrange;wait15;god 1;notarget 1;vr_mock_hand main 0.12 1.52 -0.5 0 15 0;"
          "wait10;+grabright;vr_mock_button main grip 1;wait5;vr_test_give_wid 11;impulse 149;wait10;give c 50;"
          "impulse 55;wait60;vr_envmap_dump;wait5;echo ENVMAP_DONE;toggleconsole;quit")


def capture(args, profile):
    tree = args.ref if profile == "reference" else args.tree
    golden.prepare_lane(tree, "qbase", args.lane)
    env = dict(os.environ, QVR_LANE=str(args.lane))
    env.setdefault("SLOTS", "6")
    extra = ["-vkmobile"] if profile == "mobile" else []
    validate = args.validate and profile != "reference"
    if profile == "reference":
        env["QVR_REF_FILES"] = f"@{golden.AGENTS}/{args.tree}/Quake/ported.txt"
    if validate:
        from probe.build_probe import SDK
        env.update(VK_LOADER_LAYERS_DISABLE="~implicit~", VK_INSTANCE_LAYERS="VK_LAYER_KHRONOS_validation",
                   VK_LAYER_VALIDATE_SYNC="1", VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC="1", VK_ADD_LAYER_PATH=str(SDK / "Bin"))
        extra.append("-vkdebug")
    cmd = [golden.BASH, golden.KIT + "/run.sh", tree, "-Draw", "-Full", "-Script", SCRIPT,
           "-Filter", "envmap.tga|ENVMAP_DONE|validation on|vk validation|PIPELINE MISSED|ENGINE|[Ee]rror"]
    if extra:
        cmd += ["-ExtraArgs", " ".join(extra)]
    result = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    log = result.stdout + result.stderr
    wrote = re.search(r"Wrote .*envmap\.tga \(centre ([^)]+)\)", log)
    bad = validate and ("validation on" not in log or "vk validation: 0 errors" not in log)
    if result.returncode or not wrote or "ENVMAP_DONE" not in log or "PIPELINE MISSED" in log or bad:
        sys.exit(f"{profile} failed\n{log[-1200:]}")
    path = Path(golden.KIT) / "bases" / tree / f"qbase.lane{args.lane}/quakevr/envmap.tga"
    with Image.open(path) as image:
        pixels = np.array(image.convert("RGB"), dtype=int)
    if pixels.shape != (64, 384, 3) or np.ptp(pixels) < 32:
        sys.exit(f"{profile} invalid or empty cube")
    return wrote[1], pixels.reshape(64, 6, 64, 3)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("tree")
    parser.add_argument("--ref", default="vkref")
    parser.add_argument("--lane", type=int, default=golden.FIRST_LANE)
    parser.add_argument("--validate", action="store_true")
    args = parser.parse_args()
    centre, ref = capture(args, "reference")
    failed = False
    for profile in ("pc", "mobile"):
        other, pixels = capture(args, profile)
        maxima = np.abs(ref - pixels).max(axis=(0, 2, 3))
        print(f"{profile} centre {other} (reference {centre}), maximum channel error by face {maxima}")
        failed |= centre != other or bool(maxima.any())
    sys.exit(int(failed))


if __name__ == "__main__":
    main()
