"""allpasses.py -- the renderer's passes held against the tables of docs/vr-port/vulkan/DESIGN.md, section 3.

  python Misc/quakevr/vulkan/allpasses.py [--on plain,mobile] [--no-validation]
  python Misc/quakevr/vulkan/allpasses.py --scenes [--jobs 2]      the flat golden scenes instead, plain and with -vkallpasses

Starts this tree's game with -vkallpasses under the validation layer, as the PC and as the weakest Quest (-vkmobile), and checks:
  - the made-up views of vr_allpasses (Quake/r_passes_test.c): one, two and four samples, one eye and two, the chain and the direct
    path. Each one's printed list of passes, with their sample shading and foveation and with the hooks that would draw in each, is what
    the tables say for what it asks for; a direct view is one pass whatever is wanted; every pass's triangle was read back where it
    belongs, the reactive mark where it belongs in the stencil; the frustum of two eyes holds each eye's corners
  - the game's own view with every pass in it, with four samples and with one: its list, and the triangles in the images that
    vr_dump writes, read here
  - splitscreen with one seat under water: the window's post pass wobbles that seat's tile and no other
  - what no view uses any more is freed: the eyes' targets after VR, those of several samples after MSAA, an effect's after the effect
  - the layer was on and said nothing.
--scenes: each flat scene of golden_scenes.py (null_scenes.py) as it is, then with every pass in it, layer on and silent.
Last line: "allpasses: OK" (exit 0) or "allpasses: FAILED" (exit 1). About a minute each.
"""
import argparse
import os
import pathlib
import re
import struct
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
TREE = HERE.parents[2]
sys.path[:0] = [str(HERE), str(HERE.parent), str(HERE / "probe")]
import golden  # noqa: E402
import null_scenes  # noqa: E402
from build_probe import SDK  # noqa: E402
from qvrtest import KIT  # noqa: E402

faults = []


def fault(text):
    faults.append(text)
    if len(faults) <= 40:
        print("WRONG", text)


# ---- the tables, by hand

OPAQUE = ["VR_HiddenArea", "VR_PortalMask", "R_AliasNear", "R_WorldPrepass", "R_World", "R_Alias", "R_Sprites", "R_Particles", "VR_SceneOpaque"]
BLENDED = ["R_WaterTranslucent", "R_AliasTranslucent", "R_ParticlesTranslucent"]


def line(stream, name, eyes, samples, targets, step="1/1", flipped=False, scene=""):
    """scene: how a pass of the scene's is shaded (shaded's)."""
    return 'PASS %s %s "%s" views %d samples %d%s%s; %s' % (stream, step, name, eyes, samples, scene, " flipped" if flipped else "", "; ".join(targets))


def shaded(want, samples):
    return (" shading 0.5" if "shade" in want and samples > 1 else "") + (" rate" if "rate" in want else "")


def chain(want, eyes, samples, motion, tiler, scene="scene colors", bloom="test bloom", still=True):
    """V1 to V7 of a view that wants these: names of what lies between the scene's passes, and foam, late, oit, wash, shade, rate, ghost."""
    several = samples > 1
    how = shaded(want, samples)
    scenes = []  # (index in the list, name, reads its depth) of the scene's passes: what the last one stores is known at the end
    out = []
    hooks = []  # that draw in the pass that is open

    def add(text):
        if hooks:
            out.append("DRAWS " + " ".join(hooks))
            hooks.clear()
        if text != "":
            out.append(text)

    def scene_pass(name, reads=False):
        add("")
        scenes.append((len(out), name, reads))
        out.append(None)

    def between(*names):
        for n in names:
            if n not in want:
                continue
            if n == "distances":
                add(line("views", "distances", eyes, 1, ["vr scene distances discard/store"]))  # V2
            elif n == "opaque":
                add("HOOK opaque copy")  # V2b
            elif n == "halfsun":
                add(line("views", "sun volume", eyes, 1, ["vr sun volume half clear/store"]))  # V3
            elif n == "halfparticles":
                add(line("views", "particles (half size)", eyes, 1, ["vr particles (half size) clear/store"]))
            elif n == "under" and not several:  # V5u
                add(line("views", "particles (reverse order)", eyes, 1, ["test particles under clear/store", "scene depth/stencil load/store readonly"]))
            elif n in ("haze", "trails"):
                add("HOOK %s copy" % n)  # V5h

    of_distances = ("halfsun", "halfparticles", "under")
    scene_pass("opaque")
    hooks += OPAQUE + ["R_Sky"]
    if "foam" in want:  # V1a
        add(line("views", "distances", eyes, 1, ["vr scene distances discard/store"]))
        scene_pass("opaque liquids")
    hooks.append("R_WaterOpaque")
    before = len(out)
    between("distances", "opaque")
    if "late" not in want:
        between(*of_distances)
    if "oit" in want:  # V4
        add(line("views", "oit", eyes, samples, ["oit accum clear/store", "oit revealage clear/store", "scene depth/stencil load/store" + ("" if "ghost" in want else " readonly")], scene=how))
        hooks += BLENDED
    if len(out) > before:
        scene_pass("effects")
    if "oit" not in want:
        hooks += BLENDED
    for split, hook in (("haze", "VR_Haze"), ("trails", "VR_BulletTrails")):
        if split in want:
            between(split)
            scene_pass("effects")
        hooks.append(hook)
    hooks.append("VR_SceneEffects")
    if "late" in want:
        add(line("views", "distances", eyes, 1, ["vr scene distances discard/store"]))
        between(*of_distances)
    reads = "halfparticles" in want and not several  # their edges by the depth
    if reads or "late" in want:
        scene_pass("effects (depth read)" if reads else "effects", reads)
    hooks += ["VR_SunVolume", "VR_SceneTranslucent"]
    if reads:
        scene_pass("effects")
    hooks += ["VR_ArenaXray", "R_ViewModel", "R_DebugLines"]
    add("")
    for i, (at, name, reads) in enumerate(scenes):
        last = i == len(scenes) - 1
        load = "clear" if not i else "load"
        color = depth = mot = "store"
        if last and tiler:  # nobody reads the samples any more, nor the depth but for the temporal passes
            color = mot = "drop" if several else "store"
            depth = "store" if (motion or still) and not several else "drop"  # still cameras also consume depth
        resolve = last and several
        targets = ["%s %s/%s%s" % (scene, load, color, " > resolved scene colors" if resolve else "")]
        if motion:
            targets.append("taa motion%s %s/%s%s" % (" (samples)" if several else "", load, mot, " > taa motion" if resolve else ""))
        targets.append("scene depth/stencil %s/%s%s%s" % (load, depth, " readonly" if reads else "", " > resolved depth/stencil" if resolve and motion else ""))
        out[at] = line("views", name, eyes, samples, targets, scene=how)
    if "temporal" in want:
        add("HOOK temporal")  # V6
    if "wash" in want:  # V6w
        add(line("views", "wash", eyes, 1, ["resolved scene colors load/store" if several else scene + " load/store"]))
        hooks.append("VR_Wash")
        add("")
    if "bloom" in want:  # V7
        out += [line("views", "bloom " + way, eyes, 1, ["%s %s discard/store" % (bloom, way)]) for way in ("down",) * 3 + ("up",) * 3]
    return out


def direct(want, eyes, samples):
    """The direct path's steps: one pass, whatever is wanted beside the volume and the finish. Opaque things before the sky, all of them."""
    several = samples > 1
    volume, finish, tile = "halfsun" in want and not several, "finish" in want and not several, "tile" in want and not several
    layer = " layer 1" if eyes == 1 else ""
    first, later = ("scene colors clear/drop", "scene colors load/drop") if tile or several else ("test output clear/store", "test output load/store")
    steps = [("direct", [first + layer + (" > test output" + layer if several else ""), "scene depth/stencil clear/drop"])]
    draws = [OPAQUE + ["R_WaterOpaque", "R_Sky"] + BLENDED + ["VR_SceneEffects"]]
    if volume:
        steps.append(("direct: volume", [later + layer, "scene depth/stencil load/drop readonly tile"]))
        draws.append(["VR_SunVolume"])
    draws[-1] += ["VR_SceneTranslucent", "VR_ArenaXray"]
    if volume:  # stand-in weapon writes depth after the tile read
        steps.append(("direct: view model", [later + layer, "scene depth/stencil load/drop"]))
        draws.append([])
    draws[-1] += ["R_ViewModel", "R_DebugLines"]
    if finish:
        steps.append(("direct: finish", ["test output %s/store%s tile" % ("discard" if tile else "load", layer)]))
        draws.append(["VR_Finish"])
    draws[-1] += ["VR_Wash", "VR_Ui"]
    return [line("eyes", name, eyes, samples, targets, "%d/%d" % (i + 1, len(steps)), True, shaded(want, samples)) for i, (name, targets) in enumerate(steps)] + ["DRAWS " + " ".join(d) for d in draws]


def literal():
    """Two of the lists written out, against a mistake in the two functions above."""
    everything = {"foam", "late", "oit", "wash", "distances", "opaque", "halfsun", "halfparticles", "haze", "trails", "under", "temporal", "bloom"}
    assert [re.sub(r'PASS \S+ (\S+) "([^"]*)".*', r"\1 \2", s) for s in chain(everything, 2, 1, False, False) if not s.startswith("DRAWS")] == [
        "1/1 opaque", "1/1 distances", "1/1 opaque liquids", "1/1 distances", "HOOK opaque copy", "1/1 oit", "1/1 effects", "HOOK haze copy", "1/1 effects", "HOOK trails copy", "1/1 effects",
        "1/1 distances", "1/1 sun volume", "1/1 particles (half size)", "1/1 particles (reverse order)", "1/1 effects (depth read)", "1/1 effects", "HOOK temporal", "1/1 wash", "1/1 bloom down", "1/1 bloom down", "1/1 bloom down",
        "1/1 bloom up", "1/1 bloom up", "1/1 bloom up"]
    in_order = "VR_HiddenArea VR_PortalMask R_AliasNear R_WorldPrepass R_World R_Alias R_Sprites R_Particles VR_SceneOpaque R_Sky R_WaterOpaque R_WaterTranslucent R_AliasTranslucent R_ParticlesTranslucent " \
               "VR_Haze VR_BulletTrails VR_SceneEffects VR_SunVolume VR_SceneTranslucent VR_ArenaXray R_ViewModel R_DebugLines"
    assert chain({"shade"}, 1, 4, False, False) == [
        'PASS views 1/1 "opaque" views 1 samples 4 shading 0.5; scene colors clear/store > resolved scene colors; scene depth/stencil clear/store', "DRAWS " + in_order]
    assert " ".join(s[6:] for s in chain(everything, 2, 1, False, False) if s.startswith("DRAWS")) == in_order + " VR_Wash"


# ---- the game

def environment(validate):
    env = {k: v for k, v in os.environ.items() if not k.startswith("VK_")}
    env["VK_LOADER_LAYERS_DISABLE"] = "~implicit~"
    env.setdefault("SLOTS", "6")
    if validate:
        env.update(VK_INSTANCE_LAYERS="VK_LAYER_KHRONOS_validation", VK_LAYER_VALIDATE_SYNC="1", VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC="1", VK_ADD_LAYER_PATH=str((SDK / "Bin").resolve()))
    return env


def flat_scenes(jobs, validate):
    os.environ.update(environment(validate))
    consoles, scene_run = {}, null_scenes.run

    def run(scene, args, lane):  # (the lane's console is the next scene's after this)
        result = scene_run(scene, args, lane)
        consoles[scene.name] = pathlib.Path(KIT, "bases", args.tree, "%s.lane%d" % (scene.base, lane), "qconsole.log").read_text(encoding="utf-8", errors="replace")
        return result

    null_scenes.run = run
    for extra in ("-vkdebug -vkgoon", "-vkdebug -vkgoon -vkallpasses"):
        print("---- the flat scenes, %s" % extra, flush=True)
        consoles.clear()
        sys.argv = ["null_scenes.py", TREE.name, "--only", "^flat_", "--jobs", str(jobs), "--extra-args=" + extra]
        if null_scenes.main():
            fault("%s: a scene failed" % extra)
        silent = 0
        for name, text in consoles.items():
            said = re.findall(r"^(?:vk error.*|vk validation: \d+ errors|ALLPASSES (?:FAILED|WRONG).*)", text, re.M)
            on = re.search(r"^VK_DEVICE.*validation on", text, re.M)
            if said != ["vk validation: 0 errors"] or validate and not on or "-vkallpasses" in extra and "ALLPASSES OK" not in text:
                fault("%s, %s: layer %s; %s" % (extra, name, "on" if on else "off", "; ".join(said)[:300] or "no count of its errors"))
            else:
                silent += 1
        print("%s: %d scenes, %d with the layer on and 0 errors" % (extra, len(consoles), silent), flush=True)


def play(device, dumps, validate):
    shots = ["viewsize 130", "con_notifytime 0", "wait10"]  # (no status bar over the marks)
    for samples in (1, 4):  # (one first: the side targets of several would have the same names)
        shots += ["vid_fsaa %d" % (samples if samples > 1 else 0), "wait10", "echo PLAY samples %d" % samples, "r_passlist 1", "wait1", "r_passlist 0"]
        for image in IMAGES:
            if image == "resolved scene colors" and samples == 1 or image.startswith("oit") and samples > 1:
                continue
            shots.append("vr_dump image %s 0 %s/%s_%d_%s.bin" % (image.replace(" ", "_"), dumps.as_posix(), device, samples, image.replace(" ", "_")))
    lists = lambda name: "vr_dump list %s/%s_%s.tsv" % (dumps.as_posix(), device, name)  # noqa: E731
    # Then what goes away again: the stand-ins while the view stays (its own glass would keep the OIT images), VR, four samples.
    shots += [lists("all"), "vr_allpasses off", "r_oit 0", "wait%d" % IDLE, lists("off"), "vr_enabled 1", "wait30", lists("vr"), "vr_enabled 0", "vid_fsaa 0", "wait%d" % IDLE, lists("flat")]
    # Two seats, the first's view under water: with its wobble and without.
    shots += ["disconnect", "wait5", "deathmatch 0", "coop 1", "maxplayers 4", "map e1m1", "wait90", "seat_mockpad 0 1", "seat_join 0", "wait160", "vr_allpasses on", "vr_water_seat_test 1 hold", "wait20",
              "vr_dump image window 0 %s/%s_seat_wet.bin" % (dumps.as_posix(), device), "vr_water_wobble 0", "wait3", "vr_dump image window 0 %s/%s_seat_dry.bin" % (dumps.as_posix(), device)]
    # (the visor and the status bar would lie over a corner's mark; light shafts and soft particles want side targets of their own)
    script = ";".join(["vr_enabled 0", "vr_flat_visor 0", "viewsize 130", "vr_amb_shafts 0", "vr_soft_particles 0", "gamma 1", "contrast 1", "vid_fsaa 0", "map e1m1", "wait60", *shots, "echo ALLPASSES_DONE", "toggleconsole", "quit"])
    p = subprocess.run([golden.BASH, KIT + "/run.sh", TREE.name, "-Script", script, "-ExtraArgs", "-vkdebug -vkgoon -vkallpasses" + (" -vkmobile" if device == "mobile" else ""),
                        "-Timeout", "200", "-Filter", "exit"], env=environment(validate), capture_output=True, text=True, encoding="utf-8", errors="replace")
    log = pathlib.Path(KIT, "bases", TREE.name, "qbase", "qconsole.log")
    if "exit=0" not in p.stdout + p.stderr:
        fault("%s: the game didn't end well: %s" % (device, (p.stdout + p.stderr)[-300:]))
    return log.read_text(encoding="utf-8", errors="replace").splitlines()


IDLE = 320  # frames: more than r_passes_local.h's R_IDLE_FRAMES


def check_seats(device, dumps):
    """The window's two dumps, seat 1's tile above seat 2's (GL's rows: the last half of the bytes is the upper)."""
    wet, dry = ((dumps / ("%s_seat_%s.bin" % (device, k))).read_bytes() for k in ("wet", "dry"))
    middle = len(wet) // 2
    first, second = (sum(a != b for a, b in zip(wet[at:at + middle], dry[at:at + middle])) for at in (middle, 0))
    print("%s: one seat of two under water: its wobble changes %d bytes of its tile, %d of the other's" % (device, first, second))
    if first < 1000 or second * 20 > first:
        fault("%s: the wobble of a seat under water isn't in its tile, or not there alone" % device)


def check_freed(device, dumps):
    """The four lists of images at the end of play()."""
    def images(name):
        rows = [r.split("\t") for r in (dumps / ("%s_%s.tsv" % (device, name))).read_text(encoding="utf-8", errors="replace").splitlines()]
        return [r for r in rows if len(r) > 3]

    names = {n: [" ".join(r) for r in images(n)] for n in ("all", "off", "vr", "flat")}
    has = lambda n, what: [r for r in names[n] if re.search(what, r) and "image empty" not in r]  # noqa: E731  (the core's own black ones)
    side = r"oit accum|oit revealage|vr scene distances|vr sun volume half|vr particles \(half size\)|vr opaque scene"
    for n, what, wanted in (("all", side, True), ("all", r"scene colors.*2DMS", True), ("off", side, False), ("off", r"scene colors.*2DMS", True), ("vr", r"scene colors.*2DMS", True),
                            ("flat", r"2DMS", False), ("flat", r"scene colors|resolved depth|taa motion", False)):
        found = has(n, what)
        if bool(found) != wanted:
            fault("%s: the list \"%s\" has %s of /%s/%s" % (device, n, len(found), what, ": " + found[0][:120] if found else ""))
    sizes = {n: len(rows) for n, rows in names.items()}
    print("%s: images and buffers with every pass %d, without the stand-ins %d, in VR %d, flat with one sample %d" % (device, sizes["all"], sizes["off"], sizes["vr"], sizes["flat"]))


IMAGES = ("resolved scene colors", "oit accum", "oit revealage", "composite colors", "window")
CELL = {"oit": 8, "wash": 9, "post": 10}


def half(h):
    return struct.unpack("<e", struct.pack("<H", h))[0]


def pixel(data, kind, width, x, y):
    if kind == "RGB10_A2":
        v = struct.unpack_from("<I", data, (y * width + x) * 4)[0]
        return [(v & 1023) / 1023, (v >> 10 & 1023) / 1023, (v >> 20 & 1023) / 1023]
    if kind == "RGBA16F":
        return [half(h) for h in struct.unpack_from("<3H", data, (y * width + x) * 8)]
    if kind == "R8":
        return [data[y * width + x] / 255] * 3
    if kind in ("RGBA8", "SRGB8_A8"):
        return [b / 255 for b in data[(y * width + x) * 4:][:3]]
    raise SystemExit("allpasses.py: a dump of the format " + kind)


def mark_color(cell):
    return [0, 1, 1] if cell == CELL["oit"] else [((cell + 1) & 3) / 3, ((cell + 1) >> 2) / 3, 1]


def check_dump(device, samples, image, text, path):
    m = re.search(r"level 0: 2D\S* (\d+)x(\d+)x\d+, 1 level, (\w+)", text)
    if not m:
        return fault("%s: %s" % (device, text))
    width, height, kind = int(m[1]), int(m[2]), m[3]
    data = path.read_bytes()
    scene = {0: mark_color(0), 1: mark_color(1), 2: mark_color(2), 3: mark_color(3), 4: mark_color(4), 5: mark_color(5), **({6: mark_color(6)} if samples == 1 else {}), 8: mark_color(8), 9: mark_color(9)}
    wanted = {"oit accum": {8: mark_color(8)}, "oit revealage": {8: [0, 0, 0]}, "window": {**scene, 10: mark_color(10)}}.get(image, scene)
    wrong = 0
    for cell, color in wanted.items():
        for part, inside in ((0.25, True), (0.75, False)):
            x, y = -1 + 0.5 * (cell & 3) + 0.025 + 0.2 * part, -1 + 0.5 * (cell >> 2) + 0.05 + 0.35 * part
            got = pixel(data, kind, width, int((x + 1) / 2 * width), int((y + 1) / 2 * height))
            if all(abs(g - c) < 0.012 for g, c in zip(got, color)) != inside:
                wrong += 1
                fault("%s, %d samples, \"%s\", cell %d, %s the triangle: %s" % (device, samples, image, cell, "in" if inside else "beside", " ".join("%.3f" % g for g in got)))
    print("%s, %d samples: \"%s\" (%dx%d %s): %d triangles, %d wrong" % (device, samples, image, width, height, kind, len(wanted), wrong))


def compare(where, got, wanted):
    if got == wanted:
        return True
    for i in range(max(len(got), len(wanted))):
        a, b = got[i] if i < len(got) else "(nothing)", wanted[i] if i < len(wanted) else "(nothing)"
        if a != b:
            fault("%s: pass %d is\n      %s\n   instead of\n      %s" % (where, i + 1, a, b))
            break
    return False


def check(device, lines, dumps, validate):
    tiler = device == "mobile"
    cases = {"chain": 0, "direct": 0}
    seen = {"shade": 0, "rate": 0, "ghost": 0, "motion": 0}
    good, verdict, on, errors = 0, None, None, None
    i = 0
    while i < len(lines):
        text = lines[i]
        i += 1
        m = re.match(r"ALLPASSES case (\w+) samples (\d) eyes (\d)(.*)", text)
        play_samples = re.match(r"PLAY samples (\d)", text)
        if m or play_samples:
            got = []
            while i < len(lines) and not re.match(r"ALLPASSES|PLAY|vr_dump", lines[i]):
                if re.match(r"PASS|HOOK|DRAWS", lines[i]):
                    got.append(lines[i])
                i += 1
            if play_samples:
                got = [g for g in got if '"2D"' not in g]  # (where there is something to draw)
                samples = int(play_samples[1])
                want = {"foam", "late", "oit", "wash", "distances", "opaque", "halfsun", "halfparticles", "haze", "trails", "under", "temporal", "bloom"}
                # The live map draws the single-sample shadow atlas before the view, even under MSAA.
                wanted = [line("before", "shadow atlas", 1, 1, ["shadow atlas clear/store"])]
                wanted += [w for w in chain(want, 1, samples, False, tiler, still=False) if not w.startswith("DRAWS")]  # (in play the hooks really draw)
                wanted += [line("views", "warp and scale", 1, 1, ["composite colors discard/store"])] if samples > 1 else []
                wanted += [line("window", "window post", 1, 1, ["window discard/store"])]
                if samples == 1:  # (nothing to resolve: the scene is drawn into the window's composite itself)
                    wanted = [w.replace("scene colors", "composite colors").replace("scene depth/stencil", "composite depth/stencil") for w in wanted]
                got = [g for g in got if " \"2D\" " not in g]  # (the 2D layer's, not the view's)
                if compare("%s, the game's view, %d samples" % (device, samples), got, wanted):
                    print("%s, %d samples: the game's view: %d passes as the table" % (device, samples, len(got)))
                continue
            kind, samples, eyes, want = m[1], int(m[2]), int(m[3]), set(m[4].split())
            cases[kind] += 1
            for one in want & seen.keys():
                seen[one] += 1
            if kind == "direct":
                wanted = direct(want, eyes, samples)
            else:
                wanted = chain(want, eyes, samples, "motion" in want, tiler)
                wanted.append(line("eyes", "post and UI", eyes, 1, ["test eyes discard/store" + (" layer 1" if eyes == 1 else "")], flipped=True))  # V8
                wanted.append("DRAWS VR_Post VR_Ui")
                if eyes == 1:
                    wanted += [line("window", "window post", 1, 1, ["test window discard/store"]), "DRAWS VR_Post"]
            good += compare("%s: %s" % (device, text), got, wanted)
            continue
        if re.match(r"ALLPASSES (OK|FAILED)", text):
            verdict = text
        elif text.startswith("ALLPASSES samples") or text.startswith("ALLPASSES eyes"):
            fault("%s: not tried: %s" % (device, text))
        elif text.startswith("ALLPASSES WRONG") or re.match(r"vk error", text):
            fault("%s: %s" % (device, text[:400]))
        elif text.startswith("VK_DEVICE"):
            on = "validation on" in text
        elif re.match(r"vk validation: \d+ errors", text):
            errors = text
        elif text.startswith("vr_dump: ") and "ALLPASSES" not in text:
            f = re.search(r"written to (\S+)", text)
            if not f:
                if "FAIL" in text:
                    fault("%s: %s" % (device, text))
                continue
            path = pathlib.Path(f[1])
            if "_seat_" in path.stem:
                continue  # (check_seats)
            _, samples, image = path.stem.split("_", 2)
            check_dump(device, int(samples), image.replace("_", " "), text, path)
    print("%s: the made-up views' lists: %d of the chain and %d direct, %d as the tables" % (device, cases["chain"], cases["direct"], good))
    print("%s: of them %s" % (device, ", ".join("%d with %s" % (n, k) for k, n in seen.items())))
    check_freed(device, dumps)
    check_seats(device, dumps)
    print("%s: %s" % (device, verdict))
    print("%s: layer on: %s; %s" % (device, on, errors))
    if not verdict or " OK" not in verdict:
        fault("%s: vr_allpasses' own verdict" % device)
    if cases["chain"] != 48 or cases["direct"] != 36:
        fault("%s: not all the views: 48 and 36 are meant" % device)
    if seen["shade"] != 30 or seen["ghost"] != 6 or seen["motion"] != 18 or seen["rate"] != 30 and not tiler:
        fault("%s: sample shading, foveation, the ghost hand or motion was not tried in every shape" % device)
    if validate and (not on or errors != "vk validation: 0 errors"):
        fault("%s: the layer was off or found something" % device)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--on", default="plain,mobile", help="plain, mobile (-vkmobile) or both")
    p.add_argument("--no-validation", action="store_true")
    p.add_argument("--scenes", action="store_true")
    p.add_argument("--jobs", type=int, default=2)
    p.add_argument("--log", help="read this console log instead of running (with one --on)")
    a = p.parse_args()
    literal()
    dumps = TREE / "scratch" / "allpasses"
    dumps.mkdir(parents=True, exist_ok=True)
    if a.scenes:
        flat_scenes(a.jobs, not a.no_validation)
    for device in [] if a.scenes else a.on.split(","):
        lines = pathlib.Path(a.log).read_text(encoding="utf-8", errors="replace").splitlines() if a.log else play(device, dumps, not a.no_validation)
        if not a.log:
            (dumps / (device + ".log")).write_text("\n".join(lines), encoding="utf-8")
        check(device, lines, dumps, not a.no_validation)
    print("allpasses: %s" % ("FAILED, %d faults" % len(faults) if faults else "OK"))
    return 1 if faults else 0


if __name__ == "__main__":
    sys.exit(main())
