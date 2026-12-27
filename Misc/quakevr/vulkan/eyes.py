"""eyes.py -- the headset's eyes, held against docs/vr-port/vulkan/MAP_FRAME.md and DESIGN.md, section 3.

  python Misc/quakevr/vulkan/eyes.py [--on plain,mobile] [--no-validation]

Starts this tree's game with the mock headset under the validation layer, as the PC and as the weakest Quest (-vkmobile), twice each:
  - with -vkallpasses: the frame's list of passes (r_passlist) in every form that the eyes have: an eye a pass or both in one pass, into two
    images or into the two layers of one, with four samples and with one, a gate in each eye (vr_allpasses gates), the spectator camera
    beside them, the direct path. Each list is what this file says it is: the gates' views, the left eye, the right, then the post passes left
    and right, then the window. The test triangles in the eyes' images: the same in every form, the right eye's moved by half a cell where one
    pass draws both.
  - as it is: the menu and its keyboard (gfx:: draws in the world) and the lenses' hidden area in both eyes, by one pass and by two, the same
    to the pixel, and not the same in the left eye as in the right.
  - the layer was on and said nothing.
Last line: "eyes: OK" (exit 0) or "eyes: FAILED" (exit 1). About a minute. Pictures: scratch/eyes/.
"""
import argparse
import pathlib
import re
import shutil
import subprocess
import sys
import threading

from PIL import Image, ImageChops

HERE = pathlib.Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parent), str(HERE / "probe")]
import allpasses  # noqa: E402
import golden  # noqa: E402
from allpasses import TREE, chain, direct, fault, line  # noqa: E402
from qvrtest import KIT  # noqa: E402

OUT = TREE / "scratch" / "eyes"
EVERY = {"foam", "late", "oit", "wash", "distances", "opaque", "halfsun", "halfparticles", "haze", "trails", "under", "temporal", "bloom"}
IMAGE = "xr swapchain image (mock)"
SPOT = "setpos 480 -352 88 0 90 0"

# name: the commands that make it, and what it is. layered: one image of two layers; not said: as the device has it
FORMS = [
    ("two", "", dict(layered=False)),
    ("two_layers", "vr_mock_eye_layers 2", dict(layered=True)),
    ("one", "vr_mock_eye_layers 0;vr_stereo_single 1", dict(single=True, layered=True)),
    ("one_images", "vr_mock_eye_layers 1", dict(single=True, layered=False)),
    ("one_images_1x", "vid_fsaa 0", dict(single=True, layered=False, samples=1)),
    ("one_1x", "vr_mock_eye_layers 0", dict(single=True, layered=True, samples=1)),
    ("two_1x", "vr_mock_eye_layers 1;vr_stereo_single 0", dict(layered=False, samples=1)),
    ("gates", "vid_fsaa 4;vr_allpasses gates;vr_window_view 2;vr_spectator_rate 1", dict(layered=False, gates=True, spectator=True)),
    ("gates_one", "vr_mock_eye_layers 0;vr_stereo_single 1", dict(gates=True, spectator=True, single=True, layered=True)),
    ("scaled", "vr_allpasses gates;vr_window_view 1;vr_upscale 0;vr_render_scale 0.75", dict(layered=True, scaled=True, single=True)),
    ("scaled_fsr", "vr_upscale 1", dict(layered=True, scaled=True, fsr=True)),
    ("scaled_two", "vr_upscale 0;vr_stereo_single 0", dict(scaled=True)),
]
DIRECT = "vr_render_scale 1;vr_exposure 1;vr_gamma 1;vr_contrast 1;vr_grade 0;vr_dither 0;vr_bloom 0;r_oit 0"
DIRECT_FORMS = [
    ("direct", DIRECT, dict(direct=True, layered=True)),
    ("direct_one", "vr_stereo_single 1", dict(direct=True, layered=True, single=True)),
    ("direct_1x", "vid_fsaa 0", dict(direct=True, layered=True, single=True, samples=1)),
    # The palette needs the post pass even when the direct path would otherwise be available.
    ("palette_one", "r_softemu 3", dict(palette=True, layered=True, single=True, samples=1)),
    ("palette_two", "vr_stereo_single 0", dict(palette=True, layered=True, samples=1)),
    ("direct_two_1x", "r_softemu 0", dict(direct=True, layered=True, samples=1)),
]
PLAY = [
    ("play_two", "menu_vr", {}),
    ("play_one", "vr_stereo_single 1", {}),
    ("play_one_images", "vr_mock_eye_layers 1", {}),
    # Keep the menu visible without its automatic full-resolution floor hiding the subimage on tilers.
    ("play_part", "vr_mock_eye_layers 0;vr_stereo_single 0;vr_upscale 0;vr_render_scale 0.8;vr_menu_native 0;vr_menu_render_scale 0;vr_eye_subimage 2", {}),
    ("play_part_one", "vr_stereo_single 1", {}),
    ("play_bare", "vr_render_scale 1;vr_menu_render_scale -1;vr_eye_subimage 0;vr_visibility_mask 0;togglemenu;wait5;togglemenu", {}),
    # A mirrored, asymmetric FOV projects the same circular lens into different places in the two eyes.
    # Hold the view and UI still between the next three shots so only the lens mask can change those corners.
    ("unmasked", "vr_mock_fov quest3;vr_stereo_single 0", {}),
    ("masked", "vr_visibility_mask 1", {}),
    ("masked_one", "vr_stereo_single 1", {}),
]

LIVE = [(805, 245, 995, 350), (795, 730, 1005, 765), (490, 280, 560, 320)]  # the menu's frame rate and times, its pulsing link, its blinking cursor: they change by themselves


def drawn(want, eyes, samples, tiler, gate=False):
    # The made-up gates get the stand-in of r_passes_test.c. This spot's eyes and spectator
    # run the real half-resolution shaft pass from vr_amb_sunvol.cpp.
    passes = [l for l in chain(want, eyes, samples, False, tiler) if not l.startswith("DRAWS")]
    return passes if gate else [l.replace('"sun volume"', '"sun volume half"') for l in passes]


def frame(form, tiler):
    """The frame's passes that this form has: DESIGN.md, 3, "The order of a frame"."""
    samples, single = form.get("samples", 4), form.get("single")
    views = [2] if single else [1, 1]
    wanted = [line("before", "shadow atlas", 1, 1, ["shadow atlas clear/store"])]
    if form.get("direct"):
        for e, eyes in enumerate(views):
            wanted += [s.replace("test output", IMAGE) for s in direct({"halfsun"}, eyes, samples) if not s.startswith("DRAWS")]
            if e == 0:  # (direct() has the second eye's layer in a view of one)
                wanted = [s.replace(" layer 1", "") for s in wanted]
        return wanted + [line("window", "window mirror", 1, 1, ["composite colors discard/store"])]
    if form.get("gates"):
        for _ in range(2):
            wanted += drawn(EVERY, 1, samples, tiler, gate=True)
    for eyes in views:
        wanted += drawn(EVERY, eyes, samples, tiler)
    composite = "resolved scene colors" if samples > 1 else "scene colors"
    through = form.get("scaled") or single and not form.get("layered")
    post = "post and UI"
    if through:
        post = "resample and UI"
        for e, eyes in enumerate(views):
            wanted.append(line("views", "window post", eyes, 1, ["stereo resample target discard/store" + (" layer 1" if e else "")]))
    if single and not through:
        wanted.append(line("eyes", post, 2, 1, [IMAGE + " discard/store"], flipped=True))
    else:
        for e in range(2):
            if form.get("fsr"):
                wanted.append(line("eyes", "fsr easu", 1, 1, ["vr upscaled eye discard/store"]))
            wanted.append(line("eyes", post, 1, 1, [IMAGE + " discard/store" + (" layer 1" if e and form.get("layered", tiler) else "")], flipped=True))
    if form.get("spectator"):
        wanted += drawn(EVERY, 1, samples, tiler)
        wanted.append(line("views", "spectator UI", 1, 1, [composite + " load/store"]))
    else:
        wanted.append(line("views", "mirror UI", 1, 1, [composite + " load/store"]))
    return wanted + [line("window", "window mirror", 1, 1, ["composite colors discard/store"])]


def script(forms, before):
    out = ["vr_dynres 0", "vr_foveated 0", "vr_eye_subimage 0", "vid_fsaa 4", *before, "map e1m1", "wait60", "god 1", "notarget", SPOT, "wait30", "pause", "wait10"]
    for name, commands, _ in forms:
        out += [c for c in commands.split(";") if c] + ["wait10", "echo EYES " + name, "r_passlist 1", "wait1", "r_passlist 0", "echo EYES_END", "vr_eyeshot 3", "wait3"]
    return ";".join(out + ["vr_stereo_single_info", "echo EYES_DONE", "toggleconsole", "quit"])


def play(device, kind, forms, validate, results):
    tiler = device == "mobile"
    # (the marks are plain colours: without the glow over them, whose passes are then the stand-ins', and the dither)
    # Background cube updates span several frames and can appear anywhere in a capture of the eye passes.
    before = ["vr_mock_eye_layers 1", "vr_bloom 0", "vr_dither 0", "vr_weapon_reflections 0"] if kind == "passes" else ["vr_mock_hidden_area 1"]
    extra = "-vkdebug -vkgoon" + (" -vkallpasses" if kind == "passes" else "") + (" -vkmobile" if tiler else "")
    env = allpasses.environment(validate)
    lane = {"plain": 0, "mobile": 2}[device] + (kind == "play")
    if lane:
        env["QVR_LANE"] = str(lane)
    folder = pathlib.Path(KIT, "bases", TREE.name, "qbase" + (".lane%d" % lane if lane else ""))
    if lane:
        golden.prepare_lane(TREE.name, "qbase", lane)
    p = subprocess.run([golden.BASH, KIT + "/run.sh", TREE.name, "-Script", script(forms, before), "-ExtraArgs", extra, "-Timeout", "200", "-Filter", "exit"],
                       env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    lines = (folder / "qconsole.log").read_text(encoding="utf-8", errors="replace").splitlines()
    (OUT / ("%s_%s.log" % (device, kind))).write_text("\n".join(lines), encoding="utf-8")
    if "exit=0" not in p.stdout + p.stderr or "EYES_DONE" not in "\n".join(lines):
        fault("%s, %s: the game didn't end well: %s" % (device, kind, (p.stdout + p.stderr)[-300:]))
    results[device, kind] = (lines, folder)


CELLS = (0, 1, 2, 3, 4, 5, 8, 9, 10)  # the scene's passes, oit, wash, post (r_passes_test.c)
# PassMark in r_passes_test.c. The direct path with one sample reads the first
# mark's depth (0.5) on the tile, adds 0.4 * 0.5 green and draws a second mark.
DIRECT_MARKS = {4: [(85, 0, 255)], 1: [(85, 51, 255), (170, 0, 255)]}


def mark(im, cell, shift):
    """The colour inside of a cell's triangle, None if it isn't one colour. The picture's first row is its top."""
    seen = set()
    for a, b in ((0.1, 0.1), (0.3, 0.3), (0.6, 0.2), (0.2, 0.6)):
        x, y = -1 + 0.5 * (cell & 3) + 0.025 + 0.2 * a + shift, -1 + 0.5 * (cell >> 2) + 0.05 + 0.35 * b
        seen.add(im.getpixel((int((x + 1) / 2 * im.width), int((1 - y) / 2 * im.height))))
    return seen.pop() if len(seen) == 1 else None


def picture(path):
    return Image.open(path).convert("RGB")


def differing(a, b, live=()):
    if a.size != b.size:
        return -1
    a, b = a.copy(), b.copy()
    for box in live:
        # Tilers round the height down to a whole tile. Scale each axis of the live UI independently.
        box = tuple(round(v * a.size[i % 2] / 1024) for i, v in enumerate(box))
        a.paste(0, box)
        b.paste(0, box)
    return sum(ImageChops.difference(a, b).convert("L").point(lambda v: 255 if v else 0).histogram()[1:])


def menu(p):
    """How much of the menu's dark red panels and of its red lines is in a picture."""
    r, g, b = p.convert("RGB").split()
    red = ImageChops.subtract(r, ImageChops.lighter(g, b))
    return sum(red.histogram()[25:])


def check(device, kind, forms, lines, folder, validate):
    tiler = device == "mobile"
    text = "\n".join(lines)
    if validate and not re.search(r"^VK_DEVICE.*validation on", text, re.M):
        fault("%s, %s: the validation layer was off" % (device, kind))
    said = re.findall(r"^(?:vk error.*|vk validation: \d+ errors|ALLPASSES (?:FAILED|WRONG).*|.*PIPELINE MISSED(?!.*the warm list has it).*|vk_check.*)", text, re.M)
    print("%s, %s: %s" % (device, kind, "; ".join(s[:160] for s in said[:6])))
    if said != ["vk validation: 0 errors"]:
        fault("%s, %s: %d lines beside the layer's count" % (device, kind, len(said) - 1))
    shots, lists, current = {}, {}, None
    for l in lines:
        if m := re.match(r"EYES (\w+)", l):
            current = m[1]
            lists[current] = []
            listing = True
        elif l.startswith("EYES_END"):
            listing = False
        elif current and re.match(r"PASS|HOOK", l) and listing:
            lists[current].append(l)
        elif current and (m := re.match(r"Wrote (eyeshots/\S+_([LR])\.png)", l)):
            to = OUT / ("%s_%s_%s.png" % (device, current, m[2]))
            shutil.copyfile(folder / "quakevr" / m[1], to)
            shots[current, m[2]] = picture(to)
    for name, _, form in forms:
        if kind == "passes":
            got = [l for l in lists.get(name, []) if not re.match(r'PASS window \S+ "(?!window mirror)', l)]
            if allpasses.compare("%s, %s" % (device, name), got, frame(form, tiler)):
                print("%s, %-14s %2d passes as the table" % (device, name + ":", len(got)))
        if (name, "L") not in shots or (name, "R") not in shots:
            fault("%s, %s: no pictures of the eyes" % (device, name))
    if any((n, e) not in shots for n, _, _ in forms for e in "LR"):
        return
    if kind == "play":
        for e in "LR":
            for name in ("play_one", "play_one_images"):
                n = differing(shots["play_two", e], shots[name, e], LIVE)
                print("%s, %s, eye %s: %d pixels differ from an eye a pass" % (device, name, e, n))
                if n:
                    fault("%s, %s, eye %s: %d pixels" % (device, name, e, n))
            part, one = shots["play_part", e], shots["play_part_one", e]
            n = differing(part, one, LIVE)
            print("%s, a part of the image, eye %s: %dx%d, %d pixels differ from an eye a pass" % (device, e, *part.size, n))
            w, h = shots["play_two", e].size
            expected = round(w * 0.8), round(h * 0.8)
            if device == "mobile":  # The density map requires a whole number of 32-pixel rows.
                expected = expected[0], expected[1] // 32 * 32
            if n or part.size != expected or one.size != expected:
                fault("%s, a part of the image, eye %s: %s, %d pixels" % (device, e, part.size, n))
            n = differing(shots["play_two", e], shots["play_bare", e])
            red = {name: menu(shots[name, e]) for name, _, _ in forms if name.startswith("play_")}
            print("%s, eye %s: %d pixels are the hidden area and the menu; the menu's red: %s" % (device, e, n, red))
            if n < 100000 or min(red[name] for name in red if name != "play_bare") < 20000 or red["play_bare"] > 2000:  # (the word "Paused" stays)
                fault("%s: eye %s: no hidden area, or the menu isn't where it should be" % (device, e))
            visible, masked = shots["unmasked", e], shots["masked", e]
            delta = ImageChops.difference(visible, masked).convert("L").point(lambda x: 255 if x >= 8 else 0)
            w, h = delta.size
            corners = [delta.crop((x, 0, x + w // 3, h)).histogram()[255] for x in (0, w - w // 3)]
            centre = delta.crop((w // 3, h // 3, 2 * w // 3, 2 * h // 3)).histogram()[255]
            print("%s, eye %s: lens mask changes %s pixels at the sides, %s in the centre" % (device, e, corners, centre))
            if sum(corners) < w * h // 100 or centre > w * h // 500:
                fault("%s, eye %s: visibility mask is missing or covers the centre" % (device, e))
            # With asymmetric FOV a few edges round differently. Keep the symmetric tests above bit-exact.
            err = ImageChops.difference(masked, shots["masked_one", e])
            n = sum(sum(channel.histogram()[9:]) for channel in err.split())
            if n:
                fault("%s, eye %s: %d channels of the asymmetric mask differ by more than 8 between stereo modes" % (device, e, n))
        n = differing(shots["play_two", "L"], shots["play_two", "R"])
        print("%s: the eyes differ by %d pixels" % (device, n))
        if n < 50:
            fault("%s: both eyes show the same" % device)
        return
    first = {}  # the marks of the left eye in the first form of the chain, with and without the palette
    for name, _, form in forms:
        left, right = shots[name, "L"], shots[name, "R"]
        direct_marks = DIRECT_MARKS[form.get("samples", 4)] if form.get("direct") else None
        cells = range(len(direct_marks)) if direct_marks else CELLS
        colours = [mark(left, cell, 0) for cell in cells]
        palette = form.get("palette", False)
        want = direct_marks or first.setdefault(palette, colours)
        if palette and colours == first.get(False):
            fault("%s, %s: the palette did not change any mark" % (device, name))
        shift = 0.25 if form.get("single") else 0
        wrong = [c for c, got in zip(cells, colours) if got is None]
        wrong += [c for c, got, w in zip(cells, colours, want) if got and w and max(abs(a - b) for a, b in zip(got, w)) > 1]
        wrong += [c for c, got in zip(cells, colours) if got != mark(right, c, shift)]
        print("%s, %-14s %d marks in each eye, the right one's %s: %d wrong" % (device, name + ":", len(cells), "half a cell on" if shift else "in the same place", len(wrong)))
        if wrong:
            fault("%s, %s: the marks of cells %s" % (device, name, sorted(set(wrong))))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--on", default="plain,mobile", help="plain, mobile (-vkmobile) or both")
    p.add_argument("--no-validation", action="store_true")
    a = p.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    results = {}
    for device in a.on.split(","):  # (two games at once)
        runs = [("passes", FORMS + (DIRECT_FORMS if device == "mobile" else [])), ("play", PLAY)]
        threads = [threading.Thread(target=play, args=(device, kind, forms, not a.no_validation, results)) for kind, forms in runs]
        for t in threads:
            t.start()
        for t in threads:
            t.join()
        for kind, forms in runs:
            if (device, kind) in results:
                check(device, kind, forms, *results[device, kind], not a.no_validation)
            else:
                fault("%s, %s: the game didn't run" % (device, kind))
    print("eyes: %s" % ("FAILED, %d faults" % len(allpasses.faults) if allpasses.faults else "OK"))
    return 1 if allpasses.faults else 0


if __name__ == "__main__":
    sys.exit(main())
