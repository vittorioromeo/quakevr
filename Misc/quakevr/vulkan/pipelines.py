#!/usr/bin/env python3
"""pipelines.py -- Quake/shaders/pipelines.txt from the GL golden runs: every (program, state, pass) that OpenGL drew with
(docs/vr-port/vulkan/DESIGN.md section 5, "Pipelines").

  python golden.py record --tree vkref --label ref_flat --flat --pipelines ...        the runs: a .tsv a scene (vr/vr_ref_pipelines.cpp)
  python pipelines.py --play SET... --quest SET... --start FILE... [--out FILE]       their union, named as the port names things
  python pipelines.py --check [--out FILE]                                            the file's lines read again: form, names, doubles

SET: a label of golden.py's with a pipelines folder. FILE: the .tsv of a run without a map (loading picture, menu)."""
import argparse
import collections
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from qvrtest import KIT  # noqa: E402

ROOT = KIT + "/bases/vulkan_golden"
OUT = os.path.normpath(HERE + "/../../../Quake/shaders/pipelines.txt")
DEBUG_SCENES = {"world_debug"}
GROUPS = ("start", "play", "quest", "mobile", "debug")

ZERO, ONE, SA, ISA, SC, ISC, DC, IDA = "0x0", "0x1", "0x302", "0x303", "0x300", "0x301", "0x306", "0x305"
ADD, MIN, MAX, REVSUB = "0x8006", "0x8007", "0x8008", "0x800B"
BLENDS = {  # source and destination: colour, alpha; the equation: qvk_blend's names
    (ONE, ZERO, ONE, ZERO, ADD): "NONE", (SA, ISA, SA, ISA, ADD): "ALPHA", (SA, ISA, ONE, ISA, ADD): "CANVAS", (ONE, ISA, ONE, ISA, ADD): "PREMUL",
    (ONE, ONE, ONE, ONE, ADD): "ADD", (SA, ONE, SA, ONE, ADD): "ALPHA_ADD", (ZERO, SC, ZERO, SC, ADD): "MUL", (DC, ISA, DC, ISA, ADD): "MOD",
    (DC, SC, DC, SC, ADD): "MOD2X", (IDA, ONE, IDA, ONE, ADD): "UNDER"}
OIT = (("0x1", "0x1", "0x1", "0x1", ADD), ("0x0", ISC, "0x0", ISC, ADD))
MASKS = {0: "NO_COLOR", 15: "RGBA", 1: "R", 2: "G", 4: "B", 8: "A", 7: "RGB"}

F, B, UB, US, UI = "0x1406", "0x1400", "0x1401", "0x1403", "0x1405"


def attributes(*items):
    """index:size,type,normalised,integer,stride,offset,divisor of each"""
    return ";".join(items)


WORLD4 = f"0:3,{F},0,0,68,0,0;1:4,{F},0,0,68,12,0;2:1,{F},0,0,68,28,0;3:4,{UB},0,1,68,32,0"
WIND = WORLD4 + f";4:1,{F},0,0,68,36,0;5:3,{F},0,0,68,40,0"
VERTICES = {  # the layouts of DESIGN.md section 2, by what GL has set
    "none": "NONE", WORLD4: "WORLD", WIND: "WORLD_WIND", WIND + f";6:4,{F},0,0,68,52,0": "WORLD_DECALS",
    WORLD4 + f";4:4,{UB},1,0,8,0,0;5:4,{UB},1,0,8,4,0": "ENVMAP",
    f"0:3,{F},0,0,40,0,0;1:4,{F},0,0,40,12,0;2:1,{F},0,0,40,28,0;3:4,{UB},0,1,40,32,0;4:1,{F},0,0,40,36,0": "LIQUID",
    f"0:3,{F},0,0,68,0,0": "SHADOW", f"0:1,{UI},0,1,0,0,1;1:3,{F},0,0,68,0,0": "SHADOW_FACES", f"0:1,{UI},0,1,4,0,1;1:3,{F},0,0,68,0,0": "SHADOW_FACES",
    f"0:3,{F},0,0,32,0,0;1:4,{B},1,0,32,12,0;2:2,{F},0,0,32,16,0;3:4,{UB},1,0,32,24,0;4:4,{UB},0,1,32,28,0": "IQM",
    f"0:2,{F},0,0,8,0,0": "MDL", f"0:2,{F},0,0,20,0,0;1:2,{F},0,0,20,8,0;2:4,{UB},1,0,20,16,0": "GUI",
    f"0:3,{F},0,0,20,0,0;1:2,{F},0,0,20,12,0": "POS_UV", f"0:3,{F},0,0,16,0,0;1:4,{UB},1,0,16,12,0": "POS_COLOR",
    f"0:3,{F},0,0,16,0,1;1:4,{UB},1,0,16,12,1": "POINTS",
    f"0:3,{F},0,0,40,0,0;1:2,{F},0,0,40,12,0;2:4,{F},0,0,40,20,0;3:1,{F},0,0,40,36,0": "GFX",
    f"0:3,{F},0,0,40,0,0": "GFX",  # (the triangles' own motion: gfx's vertices, their place alone read)
    f"0:3,{F},0,0,28,0,0;1:2,{F},0,0,28,12,0;2:4,{UB},1,0,28,20,0;3:1,{F},0,0,28,24,0": "WEB",
    f"0:3,{F},0,0,56,0,0;1:2,{F},0,0,56,12,0;2:3,{F},0,0,56,20,0;3:3,{F},0,0,56,32,0;4:3,{F},0,0,56,44,0": "CARVED",
    f"0:4,{F},0,0,16,0,0": "VEC4", f"0:4,{F},0,0,32,0,0;1:4,{F},0,0,32,16,0": "VEC4_2",
    f"0:4,{F},0,0,48,0,0;1:4,{F},0,0,48,16,0;2:4,{F},0,0,48,32,0": "VEC4_3",
    f"0:4,{F},0,0,64,0,0;1:4,{F},0,0,64,16,0;2:4,{F},0,0,64,32,0;3:4,{F},0,0,64,48,0": "VEC4_4",
    f"0:4,{F},0,0,72,0,1;1:4,{F},0,0,72,16,1;2:4,{F},0,0,72,32,1;3:4,{F},0,0,72,48,1;4:4,{US},0,0,72,64,1": "BLADES"}

# The words a line may have (qvk.h, qvk_vertex.inc): what --check holds it against.
BLEND_NAMES = set(BLENDS.values()) | {"REVSUB", "MIN", "MAX", "OIT"}
MASK_NAMES = {"+".join(c for c in "RGBA" if bits >> "RGBA".index(c) & 1) for bits in range(1, 16)} | set(MASKS.values())
FLAG_NAMES = ("WIRE", "DEPTH_CLAMP", "COVERAGE", "NOT_PER_SAMPLE", "MOTION", "FULL_RATE")
TOPOLOGIES = {"POINTS", "LINES", "TRIANGLES"}
FORMATS = {"RGBA8", "SRGB8_A8", "RGBA8_SRGB", "BGRA8", "RGB10_A2", "RGBA16F", "RGBA32F", "R11G11B10F", "R8", "RG8", "R8UI", "R32UI", "R16F", "R32F", "RG16F", "RG32UI",
           "RGBA16I", "RGBA32UI"}
DEPTHS = {"-", "D16", "D24", "D32F", "D24S8", "D32FS8"}

UI_PROGRAMS = {"gui", "postprocess", "vr flat look", "vr visor layer", "view warp/scale"}
KINDS = (("oit ", "oit"), ("vr bloom", "bloom"), ("vr scene distances", "distances"), ("vr permanent decals", "decals"), ("vr envmap", "cube"),
         ("vr water cube", "cube"), ("vr sun volume half", "half"), ("vr particles (half", "half"), ("wound", "wounds"), ("taa", "temporal"),
         ("vr taa", "temporal"), ("xr swapchain", "eye"), ("vr visor", "canvas"), ("visor", "canvas"), ("ammo screen", "canvas"), ("panel", "canvas"),
         ("world menu", "canvas"), ("gadget", "canvas"), ("scene ", "scene"), ("resolved scene", "scene"), ("stereo layered", "scene"), ("vr stereo", "scene"))


PASS_KINDS = {kind for _, kind in KINDS} | {"window", "shadow", "post"}


def kind_of(d, program):
    """The pass's kind, from the labels of what is drawn into."""
    if d["fbo"] == "window":
        return "window"
    if d["colour"] == "none":
        return "shadow"
    label, form = d["colour"].split("/")[0].split("|")[:2]
    if label.startswith("composite"):
        return "post" if program in UI_PROGRAMS else "scene"
    for start, kind in KINDS:
        if label.startswith(start):
            return kind
    if d["zs"] != "none":
        return "scene?"
    return {"RGBA8": "canvas", "R11G11B10F": "bloom", "R32F": "distances", "RGB10_A2": "canvas"}.get(form, "post") + "?"  # (no label yet: by its format)


def program_name(label):
    name, _, options = label.partition("|")
    name = re.sub(r"\s+", "_", name.strip())
    opts = [re.sub(r"\s+", "=", o.strip()) for o in options.split(";") if o.strip()]
    return name + (f"[{','.join(opts)}]" if opts else "")


# What GL compiles out by a define, as the settings word's bits (Quake/shaders/programs.txt; VR_GLESWorldLite, gl_shaders_async.c).
# Bit 6, medium precision, is in no name: the Quest's whole pack is built with it.
LITE = {"LITE_NOPARALLAX": 0, "LITE_NOCARVE": 1, "LITE_NOBUMP": 2, "LITE_NOAO": 3, "ALITE_NOAO": 3, "LITE_NOCAUSTICS": 4, "LITE_NORETROLIGHT": 5,
        "LITE_NODETAIL": 7, "APLAIN_NOSKIN": 9, "APLAIN_NOGLOW": 10, "APLAIN_NOWOUNDS": 11, "APLAIN_NODENTS": 12, "APLAIN_NOSTUMP": 13,
        "APLAIN_NOBUMP": 14, "APLAIN_NOMORPH": 15, "APLAIN_NORIM": 16, "APLAIN_NOAO": 17, "APLAIN_NODLIGHTS": 18, "LITE_NOMAPSHADOW": 19,
        "LITE_NODLFALLOFF": 20, "LITE_SHADOWFILT": 21, "LITE_NOPORTALLIGHT": 24, "LITE_ONEFILTER": 25, "LITE_PLAINLIGHT": 26,
        "LITE_RIGNOWORLD": 27, "APLAIN_VLIGHT": 28, "APLAIN_NOFB": 29}


def settings_of(program):
    """(the name without the options that are settings, the settings word that they are)"""
    word = 0
    for what, value in re.findall(r"QVR_((?:LITE|ALITE|APLAIN)_\w+)=(\d+)", program):
        word |= 1 << LITE[what] | (int(value) << 22 if what == "LITE_SHADOWFILT" else 0)
    name = re.sub(r",?QVR_(?:LITE|ALITE|APLAIN)_\w+=\d+", "", program).replace("[,", "[").replace("[]", "")
    return name, f"{word:#x}" if word else "-"


def line_of(d):
    """(program, settings, planes, state, pass) of a recorded draw or dispatch."""
    program, settings = settings_of(program_name(d["program"]))
    if d["mode"] == "dispatch":
        return program, settings, "-", "-", "dispatch"
    if d["site"].startswith("vr_imgui.cpp"):  # (noted before ImGui sets its own state)
        d = dict(d, blend=f"{SA},{ISA},{ONE},{ISA},{ADD},{ADD}", cmask="15", depth="off", wire="0", atoc="0", clamp="0", clips="0",
                 layout=f"0:2,{F},0,0,20,0,0;1:2,{F},0,0,20,8,0;2:4,{UB},1,0,20,16,0")
    masks = [int(x) for x in d["cmask"].split("/")]
    colours = [] if d["colour"] == "none" else d["colour"].split("/") if d["colour"] == "window" or d["colour"].count("|") > 3 else [d["colour"]]
    drawn = min(int(d["drawn"]), len(colours))
    rows = [tuple(b.split(",")[:5]) for b in d["blend"].split("/")]
    if not drawn or not masks[0]:
        blend, mask = "NONE", "NO_COLOR"
    else:
        blend = "OIT" if tuple(rows[:2]) == OIT else BLENDS.get(rows[0]) or {MIN: "MIN", MAX: "MAX", REVSUB: "REVSUB"}.get(rows[0][4]) or "?" + d["blend"].split("/")[0]
        mask = MASKS.get(masks[0], str(masks[0]))
    samples, views = 1, 1
    shape = "window"
    if d["fbo"] != "window":
        atts = colours + ([d["zs"]] if d["zs"] != "none" else [])
        samples = max(int(a.split("|")[2]) for a in atts)
        views = max(int(a.split("|")[3]) for a in atts)
        forms = "+".join(a.split("|")[1] for a in colours) or "-"
        shape = f"{forms}/{d['zs'].split('|')[1] if d['zs'] != 'none' else '-'}"
    flags = [w for w, on in (("WIRE", d["wire"] == "1"), ("DEPTH_CLAMP", d["clamp"] == "1"), ("COVERAGE", d["atoc"] == "1" and samples > 1),
                             ("NOT_PER_SAMPLE", d["shading"] == "0" and samples > 1)) if on]
    topology = {0: "POINTS", 1: "LINES", 2: "LINES", 3: "LINES"}.get(int(d["mode"], 16), "TRIANGLES")
    vertex = VERTICES.get(d["layout"], "?" + d["layout"])
    state = "|".join((blend, mask, "+".join(flags) or "-", vertex, topology))
    planes = "+".join(str(b) for b in range(8) if int(d["clips"]) >> b & 1) or "-"
    return program, settings, planes, state, f"{kind_of(d, program.partition('[')[0].replace('_', ' '))}:{shape}/x{samples}/v{views}"


HEAD = """\
# pipelines.txt -- the pipelines that are made before they are needed (DESIGN.md section 5): one a line,
#   group  program  settings  planes  state  pass      # where OpenGL drew it; the golden scenes it was seen in
#
# First made from the GL golden runs of the reference tree by Misc/quakevr/vulkan/pipelines.py ({date}); from then on the
# golden runs of the port add what is missing (-vkrecordpipelines).
#
# THE PROGRAM NAMES ARE OPENGL'S, blanks as '_', their options in brackets: programs.txt has that name behind each program ("#
# world decal retro"), and the option's axis or define. Whoever ports a program puts its name in programs.txt here instead.
#
# group     start: the loading picture and the menu. play: a PC's game. quest: a Quest's (the ES profile and the Standalone
#           preset's settings, recorded on a PC: there the eyes went through the composite, so the direct path, the
#           world drawn straight into the eye's picture, is NOT in here: the port records it on the headset). mobile: what
#           no Standalone preset draws (by_hand in pipelines.py). debug: debug views. A Quest makes start and quest, and
#           mobile once a frame needs it; a PC start and play, under -vkmobile start, quest and mobile.
# settings  the settings word (programs.txt's `setting` bits: what the Quest's presets leave out of a shader); "-": none, 0
# planes    the clip planes that apply: 0 a light's exit, 1 a teleporter's half, 2 the relief's split; "-": none
# state     blend|colours written|flags|vertex layout|topology's class (qvk.h's names, without QVK_). Cull, front face, depth
#           test, stencil and offset are dynamic and not here
# pass      kind:colour formats/depth format/x samples/v views (GL's: a layered draw of both eyes counts its layers). The
#           kind says which pass it is, for people; "dispatch": a compute program. What GL doesn't know, as the port writes it:
#           a chain's steps with ">" between them, each with its formats, its depth and its samples, then /rHH what it reads in
#           the tile (qvk_pass.tile_reads, hexadecimal; +10: a colour that it draws into, too) and /eHH what it resolves (bit 7: the depth); behind the last one the
#           views and any of /stepN (which step draws, from 0), /shadingNN (the least share of the samples shaded, in %), /map
#           (a density map), /rate (a shading rate image), /flipped (qvk_pass.flipped), /viewports (16 of them).
#           Without /flipped it is made not flipped: a line for each, where both are drawn
"""


def read(paths):
    """{key: (sites, scenes, only debug)}"""
    seen = {}
    for path in paths:
        scene = os.path.basename(path)[:-4]
        with open(path, encoding="utf-8", errors="replace") as f:
            for text in f:
                d = dict(x.split("=", 1) for x in text.rstrip("\n").split("\t") if "=" in x)
                if "mode" not in d or "site" not in d or (d["mode"] != "dispatch" and "zs" not in d):
                    continue  # (a line cut off as its game was stopped)
                sites, scenes = seen.setdefault(line_of(d), (set(), set()))
                sites.add(re.sub(r"^.*/", "", d["site"]))
                scenes.add(scene)
    # A target drawn into before its label was written: the same pass as the one with a label, if there is one.
    for key in [k for k in seen if "?:" in k[4]]:
        shape = key[4].split(":")[1]
        same = next((k for k in seen if k[:4] == key[:4] and "?:" not in k[4] and k[4].endswith(":" + shape)), key[:4] + (key[4].replace("?:", ":"),))
        for old, more in zip(seen.setdefault(same, (set(), set())), seen.pop(key)):
            old |= more
    return seen


def make(a):
    import time
    tsv = lambda sets: [p for s in sets for p in sorted(glob.glob(f"{ROOT}/{s}/pipelines/*.tsv"))]  # noqa: E731
    start, play, quest = read(a.start), read(tsv(a.play)), read(tsv(a.quest))
    rows = []
    for key, v in start.items():
        rows.append(("start", key, v))
    for group, seen in (("play", play), ("quest", quest)):
        for key, v in seen.items():
            if key in start:
                continue
            debug = v[1] <= DEBUG_SCENES
            if not (debug and group == "quest"):
                rows.append(("debug" if debug else "mobile" if group == "quest" and by_hand(key[0], key[1], key[4]) else group, key, v))
    rows.sort(key=lambda r: (GROUPS.index(r[0]), r[1]))
    width = [min(max(len(r[1][i]) for r in rows), 90) for i in range(5)]  # (a few names are far longer)
    lines = [HEAD.format(date=time.strftime("%Y-%m-%d"))]
    for group, key, (sites, scenes) in rows:
        seen_in = ", ".join(sorted(scenes)) if len(scenes) <= 3 else f"{len(scenes)} scenes"
        lines.append(f"{group:5}  " + "  ".join(k.ljust(w) for k, w in zip(key, width)) + f"  # {', '.join(sorted(sites)[:3])}; {seen_in}")
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    with open(a.out, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    count = collections.Counter(r[0] for r in rows)
    unknown = [r[1] for r in rows if "?" in r[1][3]]
    print(f"pipelines.txt: {len(rows)} lines ({', '.join(f'{count[g]} {g}' for g in GROUPS)}), {len({r[1][0].split('[')[0] for r in rows})} programs -> {a.out}")
    for u in unknown:
        print("  UNNAMED STATE:", *u)
    return 1 if unknown else 0


def vertex_names():
    """The layouts of Quake/vk/qvk_vertex.inc; before that is in the tree, the ones here."""
    inc = os.path.normpath(HERE + "/../../../Quake/vk/qvk_vertex.inc")
    if os.path.isfile(inc):
        with open(inc, encoding="utf-8") as f:
            return set(re.findall(r"^\s*V\s*\(\s*(\w+)", f.read(), re.M))
    return set(VERTICES.values())


RETRO_READERS = re.compile(r"alias(_opaque|_plain|_gore|_skin|_lean|_min)?|world(_(unlit|pdo|decal|boughs)\w*)?")
VOLUME = re.compile(r"light_shafts|sun_volume\w*")


def by_hand(program, settings, target):
    """A headset's line that none of its Standalone presets draws: the group `mobile`, not `quest`."""
    name, word = program.partition("[")[0], 0 if settings == "-" else int(settings, 16)
    if RETRO_READERS.fullmatch(name):
        off = 1 << 5 if "POSEVERTTYPE=2" in program else 1 << 5 | 1 << 6  # NO_RETROLIGHT; NO_RETRO, which that form doesn't read
        if word & off != off:
            return True
    if VOLUME.fullmatch(name) or "/r80" in target:  # the sun's volume and shafts (ambshafts::allowed)
        return True
    # An eye drawn straight into the headset's image without foveation. (A wound's skin has the same shape.)
    kind, _, shape = target.partition(":")
    if kind not in ("scene", "eye") or re.search(r"/(map|rate)\b", shape):
        return False
    steps = shape.split(">")
    return steps[0].startswith("RGBA8/D24S8/") or (len(steps) > 1 and re.match(r"RGBA8/-/x\d+/r1?1/", steps[-1]) is not None)


def faults(words, vertices):
    """Check the six pipeline fields and the optional warm-up priority."""
    if len(words) == 7 and words[6] != "first":
        return [f"unknown priority {words[6]}"]
    if len(words) not in (6, 7):
        return [f"expected six fields and optional 'first', got {len(words)}"]
    group, program, settings, planes, state, target = words[:6]
    out = [] if group in GROUPS else [f"no group {group}"]
    if not re.fullmatch(r"[^\[\]]+(\[[^\[\]]*\])?", program):
        out.append("the program's brackets")
    if not re.fullmatch(r"-|0x[0-9a-f]+", settings):
        out.append(f"settings {settings}")
    elif group in ("quest", "mobile") and (group == "mobile") != by_hand(program, settings, target):
        out.append("no Standalone preset draws it: group mobile" if group == "quest" else "a Standalone preset draws it: group quest")
    if target == "dispatch":
        return out + ([] if planes == state == "-" else ["a dispatch has no planes and no state"])
    if not re.fullmatch(r"-|[0-7](\+[0-7])*", planes):
        out.append(f"planes {planes}")
    parts = state.split("|")
    if len(parts) != 5:
        return out + [f"state of {len(parts)} parts, not 5"]
    blend, mask, flags, vertex, topology = parts
    for what, word, known in (("blend", blend, BLEND_NAMES), ("mask", mask, MASK_NAMES), ("vertex layout", vertex, vertices), ("topology", topology, TOPOLOGIES)):
        if word not in known:
            out.append(f"no {what} {word}")
    out += [f"no flag {f}" for f in flags.split("+") if flags != "-" and f not in FLAG_NAMES]
    m = re.fullmatch(r"(\w+):(.+)/v(\d+)((?:/(?:step[0-3]|shading\d+|map|rate|flipped|viewports))*)", target)
    if not m:
        return out + [f"pass {target}"]
    if m[1] not in PASS_KINDS:
        out.append(f"no kind of pass {m[1]}")
    steps = m[2].split(">")
    for step in steps:
        s = re.fullmatch(r"(window|([\w+-]+)/([\w-]+))/x(\d+)(/r[0-9a-f]+)?(/e[0-9a-f]+)?", step)
        if not s:
            out.append(f"step {step}")
            continue
        if s[2]:
            out += [f"no format {f}" for f in s[2].split("+") if f != "-" and f not in FORMATS] + ([] if s[3] in DEPTHS else [f"no depth format {s[3]}"])
        if int(s[4]) not in (1, 2, 4, 8):
            out.append("samples")
    at = re.search(r"/step(\d)", m[4])
    if len(steps) > 4 or (at and int(at[1]) >= len(steps)):
        out.append("a step that there isn't")
    return out + ([] if int(m[3]) in (1, 2, 4) else ["views"])


def check(a):
    bad, seen, vertices = 0, set(), vertex_names()
    for n, line in enumerate(open(a.out, encoding="utf-8"), 1):
        words = line.split("#")[0].split()
        if not words:
            continue
        key = tuple(words[:6])  # A pipeline has the same key at either priority.
        wrong = faults(words, vertices) + (["there twice"] if key in seen else [])
        seen.add(key)
        if wrong:
            bad += 1
            print(f"{a.out}:{n}: {'; '.join(wrong)}: {line.strip()}")
    print(f"pipelines.txt: {len(seen)} lines read, {bad} bad")
    return 1 if bad or not seen else 0


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--play", nargs="*", default=[])
    p.add_argument("--quest", nargs="*", default=[])
    p.add_argument("--start", nargs="*", default=[])
    p.add_argument("--out", default=OUT)
    p.add_argument("--check", action="store_true")
    a = p.parse_args()
    return check(a) if a.check else make(a)


if __name__ == "__main__":
    sys.exit(main())
