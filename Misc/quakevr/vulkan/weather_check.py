"""Check the rain grid (including the wet reach), its two light layers and detail textures.
  python Misc/quakevr/vulkan/weather_check.py <tree> [--lane 41] [--ref vkref] [--validate]
Sequential runs of the headless mock. Binary dumps go to scratch/weather_check in the tree being tested.
"""

import argparse
import os
from pathlib import Path
import re
import subprocess
import sys

import golden

IMAGES = ("vr rain map", "vr rain light", "detail textures")


def capture(args, profile):
    tree = args.ref if profile == "reference" else args.tree
    golden.prepare_lane(tree, "qbase", args.lane)
    root = Path(golden.AGENTS) / args.tree
    out = root / "scratch/weather_check"
    out.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, QVR_LANE=str(args.lane))
    env.setdefault("SLOTS", "6")
    extra = ["-vkmobile"] if profile == "mobile" else []
    validate = args.validate and profile != "reference"
    if profile == "reference":
        env["QVR_REF_FILES"] = f"@{root.as_posix()}/Quake/ported.txt"
    if validate:
        from probe.build_probe import SDK
        env.update(VK_LOADER_LAYERS_DISABLE="~implicit~", VK_INSTANCE_LAYERS="VK_LAYER_KHRONOS_validation",
                   VK_LAYER_VALIDATE_SYNC="1", VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC="1", VK_ADD_LAYER_PATH=str(SDK / "Bin"))
        extra.append("-vkdebug")
    paths = {name: out / f"{profile}{i}.bin" for i, name in enumerate(IMAGES)}
    script = ("vr_detail 1;vr_retro_world_detail 1;vr_shadow_dlights 0;vr_shadow_maplights 0;vr_rain 1;"
              "sv_random_seed 1;vr_particle_seed 1;map e1m1;wait15;god 1;notarget 1;wait100;vr_rain_info;")
    script += "".join(f'vr_dump image "{name}" 0 {path.as_posix()};' for name, path in paths.items())
    cmd = [golden.BASH, golden.KIT + "/run.sh", tree, "-Draw", "-Full", "-Script", script + "echo WEATHER_DONE;toggleconsole;quit",
           "-Filter", "vr_dump|vr_rain_info|WEATHER_DONE|validation on|vk validation|PIPELINE MISSED|ENGINE|[Ee]rror"]
    if extra:
        cmd += ["-ExtraArgs", " ".join(extra)]
    result = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    log = result.stdout + result.stderr
    bad = validate and ("validation on" not in log or "vk validation: 0 errors" not in log)
    sizes = dict(re.findall(r'vr_dump: "([^"]+)" level 0: .*?: (\d+) bytes, hash', log))
    if (result.returncode or bad or "WEATHER_DONE" not in log or "PIPELINE MISSED" in log
            or not re.search(r"0 under a roof; [1-9]\d* splashes", log) or set(sizes) != set(paths)):
        sys.exit(f"{profile} failed\n{log[-1200:]}")
    data = {name: path.read_bytes() for name, path in paths.items()}
    for name, raw in data.items():
        if len(raw) != int(sizes[name]) or not raw or raw.count(raw[:1]) == len(raw):
            sys.exit(f"{profile} empty, uniform or incomplete {name}")
    return data


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("tree")
    parser.add_argument("--ref", default="vkref")
    parser.add_argument("--lane", type=int, default=golden.FIRST_LANE)
    parser.add_argument("--validate", action="store_true")
    args = parser.parse_args()
    ref = capture(args, "reference")
    failed = False
    for profile in ("pc", "mobile"):
        for name, raw in capture(args, profile).items():
            same = raw == ref[name]
            print(f"{profile} {name} {len(raw)} bytes, {'identical' if same else 'DIFFERS'}")
            failed |= not same
    sys.exit(int(failed))


if __name__ == "__main__":
    main()
