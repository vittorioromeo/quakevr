#!/usr/bin/env python3
"""pipelines.py -- the check of Quake/shaders/pipelines.txt, the pipelines that are made before they are needed (its head;
docs/vr-port/vulkan/DESIGN.md section 5, "Pipelines").

  python pipelines.py --check [--out FILE]      the file's lines read again: form, names, doubles

A golden run finds what the file lacks: golden.py record --extra-args "-vkrecordpipelines FILE" writes those lines, as they go into it."""
import argparse
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.normpath(HERE + "/../../../Quake/shaders/pipelines.txt")
VERTEX_INC = os.path.normpath(HERE + "/../../../Quake/vk/qvk_vertex.inc")
GROUPS = ("start", "play", "quest", "mobile", "debug")

# The words a line may have (qvk.h, qvk_vertex.inc): what --check holds it against.
BLEND_NAMES = {"NONE", "ALPHA", "CANVAS", "PREMUL", "ADD", "ALPHA_ADD", "MUL", "MOD", "MOD2X", "UNDER", "REVSUB", "MIN", "MAX", "OIT"}
MASK_NAMES = {"+".join(c for c in "RGBA" if bits >> "RGBA".index(c) & 1) for bits in range(1, 16)} | {"NO_COLOR", "RGBA", "RGB"}
FLAG_NAMES = ("WIRE", "DEPTH_CLAMP", "COVERAGE", "NOT_PER_SAMPLE", "MOTION", "FULL_RATE")
TOPOLOGIES = {"POINTS", "LINES", "TRIANGLES"}
FORMATS = {"RGBA8", "SRGB8_A8", "RGBA8_SRGB", "BGRA8", "RGB10_A2", "RGBA16F", "RGBA32F", "R11G11B10F", "R8", "RG8", "R8UI", "R32UI", "R16F", "R32F", "RG16F", "RG32UI",
           "RGBA16I", "RGBA32UI"}
DEPTHS = {"-", "D16", "D24", "D32F", "D24S8", "D32FS8"}

PASS_KINDS = {"oit", "bloom", "distances", "decals", "cube", "half", "wounds", "temporal", "eye", "canvas", "scene", "window", "shadow", "post"}


def vertex_names():
    """The layouts of Quake/vk/qvk_vertex.inc."""
    with open(VERTEX_INC, encoding="utf-8") as f:
        return set(re.findall(r"^\s*V\s*\(\s*(\w+)", f.read(), re.M))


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
    p.add_argument("--out", default=OUT)
    p.add_argument("--check", action="store_true", help="what it does without the word too")
    return check(p.parse_args())


if __name__ == "__main__":
    sys.exit(main())
