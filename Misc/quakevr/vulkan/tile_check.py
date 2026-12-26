"""Exercise Vulkan's direct, in-place and private tile paths against full compositing.

Run after the desktop build. Uses the Quest profile on the mock headset, both
one pass per eye and multiview. For physical headset comparisons see quest_ab.py.
"""
import os
import pathlib
import re
import shutil
import subprocess
import sys

from PIL import Image, ImageChops, ImageStat

HERE = pathlib.Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parent), str(HERE / "probe")]
import allpasses  # noqa: E402
import golden  # noqa: E402
from allpasses import TREE  # noqa: E402
from qvrtest import KIT  # noqa: E402

OUT = TREE / "scratch" / "tile_check"
SETUP = ("vr_retro 0;vr_detail 0;vr_shadow_dlights 0;vr_shadow_maplights 0;vr_rain 0;crosshair 0;"
         "r_clearcolor 0;gl_texture_anisotropy 1;vr_gl_sample_shading 0;vid_fsaa 0;r_oit 0;"
         "vr_bloom 0;vr_heat_haze 0;vr_dither 1;vr_grade 1;vr_render_scale 0.75;vr_dynres 0;"
         "vr_multiview 0;vr_taa 0;vr_mirror_hz 0;vr_eye_subimage 1;vr_upscale 0;"
         "vr_mock_eye_size 768;vr_fixed_frames 1;map start;wait40;notarget;god;"
         "setpos 544 420 24 0 270 0;wait20;pause;wait10")
FORMS = [("composite", -1, 0), ("inplace", 1, 3), ("private", 2, 4)]


def script():
    steps = [SETUP]
    for both in (0, 1):
        for name, mode, _ in FORMS:
            steps += [f"echo TILE {both} {name}", f"vr_multiview {both}", f"vr_tile_grade {mode}",
                      "wait5", "vr_eyeshot 3", "wait6", "vr_stereo_single_info"]
    steps += ["echo TILE msaa", "vr_grade 0", "vr_dither 0", "vr_tile_grade 0", "wait5",
              "vid_fsaa 2", "wait10", "vid_fsaa 4", "wait10", "vr_grade 1", "wait6", "echo TILE_DONE", "quit"]
    return ";".join(steps)


def compare(label, left, right):
    if left.size != right.size or left.width < 256:
        raise ValueError(f"{label} bad image dimensions {left.size} {right.size}")
    if max(ImageStat.Stat(left).stddev) < 8:
        raise ValueError(f"{label} image missing scene content")
    diff = ImageChops.difference(left, right)
    r, g, b = diff.split()
    count = sum(ImageChops.lighter(r, ImageChops.lighter(g, b)).histogram()[9:])
    share = 100 * count / (left.width * left.height)
    mean = sum(ImageStat.Stat(diff).mean) / 3
    print(f"{label}: mean delta {mean:.4f}, {share:.3f}% pixels over 8")
    if share > 0.2 or mean > 0.65:
        raise ValueError(f"{label} excessive difference")


def check(text, folder):
    if not (re.search(r"^VK_DEVICE.*validation on", text, re.M) and "vk validation: 0 errors" in text):
        raise ValueError("the Vulkan validation layer did not complete successfully")
    bad = re.search(r"^(?:vk error|vk_check|PIPELINE MISSED(?!.*the warm list has it)|Host_Error).*", text, re.M)
    if bad:
        raise ValueError(bad[0])
    shots, mode = {}, None
    for part in text.split("\nTILE ")[1:]:
        if part.startswith("msaa"):
            if "(form 2)" not in part or "MSAA with a post-process finish" not in part:
                raise ValueError("missing MSAA direct or grade fallback")
            continue
        key = part.splitlines()[0].split()
        both, name = int(key[0]), key[1]
        expect = next(value for label, _, value in FORMS if name == label)
        for line in part.splitlines():
            if "eyes through the post-process" in line:
                mode = 0
            elif m := re.search(r"eyes drawn straight .*\(form (\d)\)", line):
                mode = int(m[1])
            elif m := re.match(r"Wrote (eyeshots/\S+_([LR])\.png)", line):
                # If startup was already compositing, the first forced composite logs no transition.
                if mode != expect and not (mode is None and expect == 0):
                    raise ValueError(f"{name} expected path {expect}, got {mode}")
                dst = OUT / f"{both}_{name}_{m[2]}.png"
                shutil.copyfile(folder / "quakevr" / m[1], dst)
                shots[both, name, m[2]] = Image.open(dst).convert("RGB")
        info = re.search(r"(\d+) of (\d+) frames single-pass", part)
        if not info or int(info[2]) < 5 or bool(int(info[1])) != bool(both):
            raise ValueError(f"{name} multiview status does not match {both}")
    if len(shots) != 12:
        raise ValueError(f"got {len(shots)} of 12 eye images")
    for eye in "LR":
        for both in (0, 1):
            for name in ("inplace", "private"):
                compare(f"{eye} multiview {both} {name}", shots[both, "composite", eye], shots[both, name, eye])
        for name, _, _ in FORMS:
            compare(f"{eye} stereo {name}", shots[0, name, eye], shots[1, name, eye])


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    env = allpasses.environment(True)
    lane = int(os.environ.get("QVR_LANE", 239))
    env["QVR_LANE"] = str(lane)
    golden.prepare_lane(TREE.name, "qbase", lane)
    folder = pathlib.Path(KIT, "bases", TREE.name, f"qbase.lane{lane}")
    result = subprocess.run([golden.BASH, KIT + "/run.sh", TREE.name, "-Script", script(), "-ExtraArgs",
                             "-novkwindow -vkmobile -vkdebug -vkgoon", "-Timeout", "210", "-Filter", "exit"],
                            env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    text = (folder / "qconsole.log").read_text(encoding="utf-8", errors="replace")
    (OUT / "run.log").write_text(text, encoding="utf-8")
    if "exit=0" not in result.stdout + result.stderr or "TILE_DONE" not in text:
        raise ValueError("game did not finish: " + (result.stdout + result.stderr)[-300:])
    check(text, folder)
    print("tile_check: OK")


if __name__ == "__main__":
    main()
