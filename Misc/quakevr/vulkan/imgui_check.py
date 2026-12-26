#!/usr/bin/env python3
"""imgui_check.py <tree> [draw] [pictures] [resize] [edit] [hdr] [--hdr-screen] [--ref vkref] [--forms plain,mobile] [--out folder] [--keep-ref]: Dear ImGui's
windows, drawn over qvk (piece F7's check), under the validation layer.

  draw      the game's own `vr_imgui_draw_test`: lists drawn into pictures of its own and read back
  pictures  the tools' windows on the flat screen compared with the reference's: the Texture Studio's list, its large picture, its paint
            view and screens, the Weather Studio's map, the Loadout Studio
  resize    a window open while the game's window changes its size, is minimised and brought back, on a desktop of its own
            (own_desktop.py): never on the author's
  edit      PC: Texture Studio's window by mock mouse and keys, including painting and screen masks
  hdr       PC: the Texture Studio in the real RGBA16F window target, resolved to SDR even without an HDR screen
            (--hdr-screen: also require an HDR swapchain and a switch back to SDR)

Only the windows' own files draw in the reference beside those of the tree's Quake/ported.txt. Every part also fails if a pipeline of ImGui's
isn't in pipelines.txt. Ends with "imgui_check: PASS" or what failed."""
import argparse
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE / "probe"), str(HERE.parent)]
import golden  # noqa: E402
import golden_scenes  # noqa: E402
import own_desktop  # noqa: E402
import window_check  # noqa: E402
from window_check import check, layer, validated  # noqa: E402

LIMIT = 0.002  # as golden.py's: the share of pixels off by more than 8 of 255
FLAT = "-flatscreenmode -noudp"
PATIENT = " -vkrecordpipelines %s"  # (waits for each pipeline: right after a build a driver takes seconds over them, and their draws are left out. Writes those that pipelines.txt lacks)
# Use identical texture filtering and sample shading behind the studios. Keep comparing
# every pixel: the tall e1m1 view fills the space below the tools with the player's weapon.
START = ("gl_texture_anisotropy 1;vr_gl_sample_shading 0;sv_random_seed 1;vr_particle_seed 1;vr_dither 0;vr_dynres 0;con_notifytime 0;vr_tips 0;r_clearcolor 0;" + golden.LOOK_OFF +
         ";" + golden_scenes.E1M1 + ";wait60")
TALL = "vid_unlock;vid_width 1280;vid_height 1360;vid_restart;wait10;"  # (the windows larger, and the mouse, in the middle of the game's, over none of them that has tips)
SHOTS = (("weather", "vr_weatherstudio;wait30"),
         ("loadout", "vr_weatherstudio;wait2;vr_loadoutstudio;wait30"),
         ("list", "vr_loadoutstudio;wait2;vr_texstudio open;wait30"),
         ("texture", "vr_texstudio tech04_3;wait30"),
         ("screens", "vr_texstudio screens slipbotsd;wait30"),
         ("paint", "vr_texstudio paint slipside;wait30"),
         ("texels", "vr_texstudio over 8 8 40;wait30"))  # (sharp, zoomed in: its texels far larger than the screen's. It leaves ImGui's mouse there: last, or tips come up)
# The weather's map lies below its window's lower edge; the reference's has no command that scrolls there: its colours alone are checked.
MAP = "vr_texstudio close;setpos 0 900 100 0 90 0;wait2;vr_weatherstudio map;wait30;screenshot;wait2"


def play(tree, lane, script, words, env, seen=False, timeout=300):
    """(the console's log, whether it ended by itself)"""
    golden.prepare_lane(tree, "qbase", lane)
    cmd = [golden.BASH, golden.KIT + "/run.sh", tree, "-Draw", "-Clean", "-Script", script, "-ExtraArgs", words, "-Timeout", str(timeout - 40),
           "-Filter", "exit=|TIMEOUT|ENGINE"] + (["-Visible"] if seen else [])
    if seen:
        text = own_desktop.run(cmd, env, timeout)[1]
    else:
        p = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=timeout)
        text = p.stdout + p.stderr
    with open("%s/bases/%s/qbase.lane%d/qconsole.log" % (golden.KIT, tree, lane), encoding="utf-8", errors="replace") as f:
        return f.read(), "exit=0" in text


def picture(tree, lane, name):
    with Image.open("%s/bases/%s/qbase.lane%d/quakevr/screenshots/%s" % (golden.KIT, tree, lane, name)) as f:
        return np.asarray(f.convert("RGB")).astype(np.int16)


def patient(a, part, form):
    """(the words, the file of the pipelines that the list lacks, emptied: the game adds to it)"""
    path = "%s/%s_%s_pipelines.txt" % (a.out, part, form)
    os.makedirs(a.out, exist_ok=True)
    with open(path, "w", encoding="utf-8"):
        pass
    return PATIENT % path, path


def listed(text, what, form):
    """A pipeline that the list lacks is a tool's window that is missing at first, in a game that doesn't wait for it."""
    lacks = [line for line in text.splitlines() if re.search(r"\s+imgui\s", line) and "the warm list has it" not in line and "|GUI|" in line]
    if form == "mobile":  # (a Quest's list: the Wave Editor's panel. It has no Texture Studio, whose pictures aren't blended, and no HDR window)
        lacks = [line for line in lacks if "CANVAS|" in line and "RGBA8/" in line]
    check(not lacks, "%s %s: pipelines.txt has ImGui's pipelines%s" % (what, form, "".join("; not " + line.strip() for line in sorted(set(lacks)))))


def text_of(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        return f.read()


def draw(a, form):
    env, words = layer(form, a.lane)
    log, ended = play(a.tree, a.lane, "vr_imgui_draw_test;wait5;vr_imgui_draw_test;wait5;toggleconsole;quit", words + " " + FLAT, env)
    check(ended, "the game ended by itself")
    for line in re.findall(r"^(?:vr_imgui_draw_test: .*|qvk: .*|.*VUID.*)$", log, re.M)[:12]:
        print("    " + line[:240])
    said = re.findall(r"^vr_imgui_draw_test: (\d+) passed, (\d+) failed", log, re.M)
    check(len(said) == 2 and all(int(p) >= 29 and f == "0" for p, f in said), "vr_imgui_draw_test, twice: %s" % said)
    listed("\n".join(line for line in log.splitlines() if "PIPELINE MISSED" in line), "draw", form)
    validated(log, "draw " + form)


def shoot(tree, lane, words, env):
    script = ";".join([START + ";" + TALL + "wait30"] + [commands + ";screenshot;wait2" for _, commands in SHOTS] + [MAP, "toggleconsole", "quit"])
    log, ended = play(tree, lane, script, words, env)
    names = re.findall(r"^Wrote screenshots/(\S+)", log, re.M)
    return log, ended, [picture(tree, lane, n) for n in names]


def pictures(a, form):
    env, words = layer(form, a.lane)
    out = "%s/%s" % (a.out, form)
    os.makedirs(out, exist_ok=True)
    refs = ["%s/ref_%s.png" % (a.out, name) for name, _ in SHOTS]
    waits, lacking = patient(a, "pictures", form)
    with ThreadPoolExecutor(a.jobs) as pool:
        mine = pool.submit(shoot, a.tree, a.lane, words + " " + FLAT + waits, env)
        ref = None
        if not (a.keep_ref or form != a.forms.split(",")[0]) or not all(map(os.path.isfile, refs)):
            mask = "@%s/%s/Quake/ported.txt" % (golden.AGENTS, a.tree)
            ref = pool.submit(shoot, a.ref, a.lane + 1, FLAT, dict(os.environ, SLOTS="6", QVR_LANE=str(a.lane + 1), QVR_REF_FILES=mask))
        log, ended, got = mine.result()
        if ref:
            reflog, refended, want = ref.result()
            check(refended and len(want) >= len(SHOTS), "the reference's pictures")
            for path, p in zip(refs, want):
                Image.fromarray(p.astype(np.uint8)).save(path)
        else:
            want = [np.asarray(Image.open(p).convert("RGB")).astype(np.int16) for p in refs]
    check(ended, "the game ended by itself")
    if check(len(got) == len(SHOTS) + 1, "%d pictures of %d" % (len(got), len(SHOTS) + 1)):
        Image.fromarray(got[-1].astype(np.uint8)).save("%s/weathermap.png" % out)
        p = got[-1][554:874, 852:1172]  # (the map in its window)
        none, water = (p == 24).all(axis=2), p[..., 2] > p[..., 0] + 25
        ground = ~none & ~water & (p[..., 1] >= p[..., 0]) & (p.max(axis=2) < 130)
        check(none.sum() > 50000 and water.sum() > 1000 and ground.sum() > 8000 and water[:160].sum() > water[160:].sum(),
              "the weather's map: %d pixels of the open ground, %d of water, north of you, %d without a sky" % (ground.sum(), water.sum(), none.sum()))
    for (name, _), x, y in zip(SHOTS, want, got):
        Image.fromarray(y.astype(np.uint8)).save("%s/%s.png" % (out, name))
        if not check(x.shape == y.shape, "%s: %s in the reference, %s here" % (name, x.shape, y.shape)):
            continue
        m = golden.measure(x, y, 8)
        Image.fromarray(np.concatenate([x, y, np.clip(np.abs(x - y) * 8, 0, 255)], axis=1).astype(np.uint8)).save("%s/%s_diff.png" % (out, name))
        check(m["over"] <= LIMIT and m["luma_b"] > 1, "%-8s max %d, over 8: %.3f%%, mean %.4f, brightness %.1f and %.1f" % (
            name, m["max"], m["over"] * 100, m["mean"], m["luma_a"], m["luma_b"]))
    same = ["%s = %s" % (SHOTS[i][0], SHOTS[k][0]) for k in range(len(SHOTS)) for i in range(k) if k < min(len(got), len(want)) and
            (np.array_equal(got[i], got[k]) or np.array_equal(want[i], want[k]))]
    check(not same, "no two of the pictures are the same: %s" % same)
    listed(text_of(lacking), "pictures", form)
    validated(log, "pictures " + form)


def resize(a, form):
    env, words = layer(form, a.lane)
    waits, lacking = patient(a, "resize", form)
    small = "vid_unlock;" + ";".join("vid_width %d;vid_height %d;vid_restart;screenshot;wait%d;screenshot;wait2" % (w, h, n) for w, h, n in ((800, 600, 5), (1280, 720, 5), (640, 400, 5), (960, 540, 5)))
    script = ";".join([START, "vr_weatherstudio;wait30", "screenshot;wait2", small, "vr_debug_window minimize;wait20", "vr_debug_window show;wait20;screenshot;wait2",
                       "vk_window_lose;wait10;screenshot;wait2", "vr_weatherstudio;wait5;vr_texstudio;wait20;screenshot;wait2", "toggleconsole", "quit"])
    log, ended = play(a.tree, a.lane, script, words + " " + FLAT + waits, env, seen=True, timeout=300)
    check(ended, "the game ended by itself")
    check("not visible 1" in log or ", minimized" in log, "the window was really minimised")
    shots = [picture(a.tree, a.lane, n) for n in re.findall(r"^Wrote screenshots/(\S+)", log, re.M)]
    modes = [(960, 540), (800, 600), (1280, 720), (640, 400), (960, 540)]
    want = [modes[0]] + [s for k in (1, 2, 3, 4) for s in (None, modes[k])] + [modes[0]] * 3  # (None: right behind the change, the old mode's or the new one's)
    os.makedirs(a.out, exist_ok=True)
    for k, s in enumerate(shots):
        Image.fromarray(s.astype(np.uint8)).save("%s/resize_%s_%02d.png" % (a.out, form, k))
    got = [s.shape[1::-1] for s in shots]
    check(len(got) == len(want) and all(w is None or g == w for g, w in zip(got, want)), "each picture has its window's size: %s" % got)
    title = np.array([41, 74, 122])  # (ImGui's dark theme: the title bar of the window in front)
    for k, s in enumerate(shots):
        if k in (0, 2, 4, 6, 8, 9, 10, 11):
            n = int((np.abs(s - title).max(axis=2) <= 2).sum())
            check(n > 500, "picture %d (%dx%d) shows the tool's window: %d pixels of its title bar" % (k, s.shape[1], s.shape[0], n))
    listed(text_of(lacking), "resize", form)
    validated(log, "resize " + form)


def edit(a, form):
    env, words = layer(form, a.lane)
    waits, lacking = patient(a, "edit", form)
    # The window queues movement commands. A plain wait would stop those too.
    # The screens check finishes in the window. Leave its separate shooting and
    # save/load test (queued behind the script) to the gameplay tests.
    script = (START + ";vr_flat_visor 0;vr_rain 0;vr_test_quiton texstudio: [0-9]+ passed;vr_texstudio test;"
              "vr_waitquiton 3600;wait30;vr_texstudio test screens;wait360;vr_texstudio test done;wait10;toggleconsole;quit")
    log, ended = play(a.tree, a.lane, script, words + " " + FLAT + waits, env, timeout=760)
    check(ended, "the game ended by itself")
    for test, minimum in (("texstudio", 257), ("texstudio_screens", 92)):
        said = re.findall(r"^%s: (\d+) passed, (\d+) failed" % test, log, re.M)
        check(len(said) == 1 and int(said[0][0]) >= minimum and said[0][1] == "0", "%s: %s" % (test, said))
    listed(text_of(lacking), "edit", form)
    validated(log, "edit " + form)


def hdr(a, form):
    env, words = layer(form, a.lane)
    waits, lacking = patient(a, "hdr", form)
    path = (Path(a.out).resolve() / "hdr.bin").as_posix()
    # match compares a still view in SDR and in the float target, including the tool.
    # Inspect the latter too: a window absent from both could otherwise pass.
    switch = "vr_flat_hdr_force 1;wait6;vr_flathdr_info;vr_flathdr_test switch;wait110;vr_flat_hdr_force 2;wait12;" if a.hdr_screen else ""
    script = (START + ";vr_flat_tonemap 1;vr_flat_hdr 1;vr_flat_visor 0;vr_rain 0;pause;" + TALL +
              "vr_texstudio tech04_3;wait30;" + switch +
              'vr_flathdr_test match;wait60;vr_flathdr_info;vr_dump image vr_flat_hdr_target 0 "' + path +
              '";vr_flat_hdr_force 0;vr_flat_hdr 0;wait5;vr_flathdr_info;toggleconsole;quit')
    log, ended = play(a.tree, a.lane, script, words + " " + FLAT + waits, env)
    check(ended, "the game ended by itself")
    said = re.findall(r"^vr_flathdr_test: (\d+) passed, (\d+) failed", log, re.M)
    check(len(said) == 1 + a.hdr_screen and all(int(p) > 0 and f == "0" for p, f in said) and
          "flathdr_test: match - 1280x1360" in log, "vr_flathdr_test: %s" % said)
    if a.hdr_screen:
        check(re.search(r"^vr_flathdr_info: .*presenting (scRGB|HDR10)", log, re.M), "an HDR swapchain")
    check(re.search(r"^vr_flathdr_info: .*HDR output off .*presenting SDR", log, re.M), "back to SDR")
    dumped = re.search(r'^vr_dump: "vr_flat_hdr_target" level 0: 2D 1280x1360x1, 1 level, RGBA16F: .*written to ', log, re.M)
    if check(dumped and os.path.isfile(path) and os.path.getsize(path) == 1280 * 1360 * 8, "read the float window target"):
        pixels = np.fromfile(path, dtype="<f2").reshape(1360, 1280, 4)[::-1]  # bottom up
        bar = pixels[15:40, 620:1265, :3].astype(np.float32) * 255
        n = int((np.abs(bar - [41, 74, 122]).max(axis=2) <= 2).sum())
        check(n > 500, "Texture Studio in the float target: %d pixels of its title bar" % n)
    listed(text_of(lacking), "hdr", form)
    validated(log, "hdr " + form)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("tree")
    p.add_argument("parts", nargs="*", default=[])
    p.add_argument("--ref", default="vkref")
    p.add_argument("--lane", type=int, default=63)
    p.add_argument("--jobs", type=int, choices=(1, 2), default=2, help="run the port and reference sequentially with 1")
    p.add_argument("--hdr-screen", action="store_true", help="also test switching the hidden window to HDR on capable displays")
    p.add_argument("--forms", default="plain,mobile")
    p.add_argument("--out", default="F:/QVR-Work/vktrees/imgui_check")
    p.add_argument("--keep-ref", action="store_true")
    a = p.parse_args()
    for part in a.parts or ["draw", "pictures", "resize", "edit", "hdr"]:
        for form in a.forms.split(","):
            if part in ("edit", "hdr") and form == "mobile":  # no Texture Studio or HDR window on Quest
                continue
            print("== %s, %s" % (part, form), flush=True)
            {"draw": draw, "pictures": pictures, "resize": resize, "edit": edit, "hdr": hdr}[part](a, form)
    bad = window_check.bad
    print("imgui_check: " + ("PASS" if not bad else "FAIL: " + "; ".join(bad)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
