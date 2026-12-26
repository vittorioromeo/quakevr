#!/usr/bin/env python3
"""shaderforms_pack.py -- three of the game's fragment shaders, each with its features switched off in several ways, for
probe_shaderforms: does a driver make the same program from a specialization constant as from an #if?

  python shaderforms_pack.py        writes forms.txt and forms.bin beside the program of each platform

The shaders are the Quest 3's, from the dump (scratch/shaderdump/corpus, MAP_SHADERS.md section 2): the world's without
dynamic lights and decals (what it mostly draws), the world's with both, and the plain model's. Their features are cut
out by `#if`s over QVR_LITE_..., QVR_APLAIN_...; here the same places are written as `if (S_NAME)`, and S_NAME is then

  if_*                the shader as it is, with the switches' #defines or without
  literal_*           const bool S_NAME = true;                              what the rewriting itself costs
  spec_*              a bit of one specialization constant (constant_id 1)
  branch_*            a bit of a push constant: a branch the driver can't decide
  either              a bit of the constant or of the push constant: probe_shaderforms makes one feature a branch with it

"lite": all features off, "half": every second one, "full": none. And made from those by the SDK's spirv-opt: "..._opt" (-O),
"frozen_lite" (the constant set and folded before the driver sees it, then -O).

Each shader draws a full screen of dummy textures and buffers in probe_shaderforms, with the data "on" (the game's own
uniforms ask for the features: only the switches turn them off) or "off" (nobody asks: as in the game when a lite shader
is chosen, where any form gives the same picture). The GLSL and SPIR-V of each stay in scratch/probe/build/forms/.

forms.txt: "shader <name> <switches> <push bytes> <where the switches lie in them> <their names>", and up to the next one its
"vert <offset> <bytes>", "binding <set> <binding> <type> <GLSL type> <name>", "data <set> <binding> <on|off> <offset> <bytes>"
and "form <name> <offset> <bytes> <constant 1, or -1> <pushed switches> <lite|half|full|any>"; offsets into forms.bin.
"""
import argparse
import os
import re
import struct
import subprocess
import sys
from pathlib import Path
from types import SimpleNamespace

import spirv_reflect
from build_probe import OUT, PLATFORMS, SDK, SPIRV_FOR, TREE

sys.path.insert(0, str(TREE / "Misc" / "quakevr" / "vulkan"))
import glsl_to_vk  # noqa: E402

CORPUS = Path(os.environ.get("QVR_SHADER_DUMP", TREE / "scratch" / "shaderdump")) / "corpus"
WORK = OUT / "build" / "forms"
NO_WINDOW = getattr(subprocess, "CREATE_NO_WINDOW", 0)

RETRO_LIGHT = """
#define RetroLightBegin(a, b, c, d, e, f) if (!S_NORETROLIGHT) RetroLightBegin(a, b, c, d, e, f)
#define RetroLightmapUV(uv, s) (S_NORETROLIGHT ? (uv) : RetroLightmapUV(uv, s))
#define RetroLightAt(p, b) (S_NORETROLIGHT ? (p) : RetroLightAt(p, b))
#define RetroShadowAt(p, l) (S_NORETROLIGHT ? (l) : RetroShadowAt(p, l))
#define RetroLightWorld(a, b, c, d) if (!S_NORETROLIGHT) RetroLightWorld(a, b, c, d)
"""

# The world's switches: the #define each stands for. (A name in a macro's own body isn't expanded again.)
WORLD = {"NOPARALLAX": "QVR_LITE_NOPARALLAX", "NOCARVE": "QVR_LITE_NOCARVE", "NOBUMP": "QVR_LITE_NOBUMP", "NOAO": "QVR_LITE_NOAO",
         "NOCAUSTICS": "QVR_LITE_NOCAUSTICS", "NORETROLIGHT": "QVR_LITE_NORETROLIGHT", "NODETAIL": "QVR_LITE_NODETAIL",
         "PLAINLIGHT": "QVR_LITE_PLAINLIGHT"}
WORLD_MACROS = RETRO_LIGHT + """
#define LightTweak vec4(LightTweak.xyz, S_NOBUMP ? 0.0 : LightTweak.w)
#define DynamicAO(p, n, s, c, d) (S_NOAO ? 1.0 : DynamicAO(p, n, s, c, d))
#define LiquidCaustics(p, n) (S_NOCAUSTICS ? 1.0 : LiquidCaustics(p, n))
#define DetailFactor(a, b, c, d, e) (S_NODETAIL ? 1.0 : DetailFactor(a, b, c, d, e))
"""
# (the directive that opens the block, what replaces it, its #else, its #endif)
WORLD_BLOCKS = [
    ("#if defined(QVR_LITE_PLAINLIGHT) || defined(QVR_PROBE_PLAINLIGHT)", "if (S_PLAINLIGHT)", "else {", "}"),
    ("#ifndef QVR_LITE_NOPARALLAX", "if (!S_NOPARALLAX)", None, ""),
]
WORLD_TEXTS = [
    ("\tbool parallax = in_pdepth > 0.;", "\tbool parallax = !S_NOPARALLAX && in_pdepth > 0.;"),
    ("\tif (DecalCarve.x > 0.0 && DecalClock.z > 0.0", "\tif (!S_NOCARVE && DecalCarve.x > 0.0 && DecalClock.z > 0.0"),
]

MODEL = {"NOPARALLAX": "QVR_LITE_NOPARALLAX", "NOAO": "QVR_ALITE_NOAO", "NORETROLIGHT": "QVR_LITE_NORETROLIGHT",
         "PLAINLIGHT": "QVR_LITE_PLAINLIGHT", "NOSKIN": "QVR_APLAIN_NOSKIN", "NOGLOW": "QVR_APLAIN_NOGLOW",
         "NOWOUNDS": "QVR_APLAIN_NOWOUNDS", "NODENTS": "QVR_APLAIN_NODENTS", "NOSTUMP": "QVR_APLAIN_NOSTUMP",
         "NOBUMP": "QVR_APLAIN_NOBUMP", "NOMORPH": "QVR_APLAIN_NOMORPH", "NORIM": "QVR_APLAIN_NORIM", "NOFB": "QVR_APLAIN_NOFB",
         "NODLIGHTS": "QVR_APLAIN_NODLIGHTS"}
MODEL_MACROS = """
#define RetroLightBegin(a, b, c, d, e, f) if (!S_NORETROLIGHT) RetroLightBegin(a, b, c, d, e, f)
#define RetroLightModel(a, b, c) if (!S_NORETROLIGHT) RetroLightModel(a, b, c)
#define GloveSheen(b, c) (S_NOSKIN ? vec3(0.0) : GloveSheen(b, c))
#define NailGloss(b, c, g) (S_NOSKIN ? vec3(0.0) : NailGloss(b, c, g))
#define WoundSheen(w, b) (S_NOWOUNDS ? vec3(0.0) : WoundSheen(w, b))
#define ModelRimReflect(n, b, s, l) (S_NORIM ? vec3(0.0) : ModelRimReflect(n, b, s, l))
#define DynamicAO(p, n, s, c, d) (S_NOAO ? 1.0 : DynamicAO(p, n, s, c, d))
#define ModelDynamicLights(n, b, o, h, s) (S_NODLIGHTS ? ((h) = 1.0, (s) = vec3(0.0), vec3(0.0)) : ModelDynamicLights(n, b, o, h, s))
"""
MODEL_BLOCKS = [
    ("#if defined(QVR_LITE_PLAINLIGHT) && !defined(QVR_PROBE_NOAPLAIN)", "if (S_PLAINLIGHT)", "else {", "}"),
    ("#ifndef QVR_APLAIN_NOSKIN", "if (!S_NOSKIN) {", None, "}"),
    ("#ifndef QVR_APLAIN_NOSKIN", "if (!S_NOSKIN) {", None, "}"),
    ("#ifndef QVR_APLAIN_NOSTUMP", "if (!S_NOSTUMP) {", None, "}"),
    ("#ifndef QVR_APLAIN_NOGLOW", "if (!S_NOGLOW) {", None, "}"),
]
MODEL_TEXTS = [
    ("\tbool gloveShell = uv.x >= 1.5", "\tbool gloveShell = !S_NOSKIN && uv.x >= 1.5"),
    ("\tvec3 morphSeam; // QVR", "\tvec3 morphSeam = vec3(0.0);"),
    ("\tbool morphShown = Morph(morphSeam);", "\tbool morphShown = true; if (!S_NOMORPH) morphShown = Morph(morphSeam);"),
    ("\tif (in_pdepth != 0.) // < 0", "\tif (!S_NOPARALLAX && in_pdepth != 0.) // < 0"),
    ("\tWounds wounds = WoundsAt(uv, result.rgb);", "\tWounds wounds = Wounds(0.0, 0.0, 0.0, result.rgb, 0.0, 0.0, vec3(0.0), vec2(0.0)); "
                                                  "if (!S_NOWOUNDS) wounds = WoundsAt(uv, result.rgb);"),
    ("\tDented dent = DentsAt();", "\tDented dent = Dented(0.0, 0.0, 0.0, 1e9, vec3(0.0)); if (!S_NODENTS) dent = DentsAt();"),
    ("\tfloat bumpk = instances", "\tfloat bumpk = S_NOBUMP ? 0.0 : instances"),
    ("\tQVR_MP vec3 fullbright = Retro > 0 ?", "\tQVR_MP vec3 fullbright = S_NOFB ? vec3(0.0) : Retro > 0 ?"),
]

# The dummy data, by the members' names: (on, off). A wall 256 units before the eye, and a model at 128.
LIGHTS = {f"Lights[{i}].{member}": values for i in range(6) for member, values in {
    "origin": [200.0, -200.0 + 80.0 * i, -100.0 + 50.0 * (i % 3)], "radius": [300.0], "color": [0.9 - 0.1 * i, 0.6, 0.3 + 0.1 * i],
    "minlight": [0.1], "spot": [0.0, 0.0, 0.0, -1.0]}.items()}
OCCLUDERS = {"AOTiles": [0xF] * 1024, "AOSlices": [0xF] * 64}
for i in range(4):
    x, y, z = 240.0, -150.0 + 100.0 * i, -60.0 + 40.0 * i
    OCCLUDERS[f"AOOcc[{i * 6}]"] = [x, y, z, 400.0, 1.0, 0.0, 0.0, -x, 0.0, 1.0, 0.0, -y, 0.0, 0.0, 1.0, -z,
                                    20.0, 30.0, 40.0, 1.0, 0.8, 200.0, 0.0, 99.0]
FRAME = {"Fog": [0.3, 0.3, 0.35, 1e-7], "Time": [1.5], "ZLogScale": [2.0], "ScreenDither": [0.0], "DlightAngle": [1.0],
         "Parallax2": [3.0, 0.0, 0.0, 0.0], "Parallax3": [0.5, 0.0, 0.0, 0.0], "CausticsOrigin": [0.0, 0.0, 0.0, 8.0],
         "CausticsScale": [0.01, 0.01, 0.01, 0.0], "SceneTone": [1.0, 1.0, 0.8, 0.6], "AmbientLight": [0.05, 1.5, 0.2, 0.0],
         "LightmapScale": [1.0, 1.0, 1.0, 1.0]}
FRAME_ON = {"LightTweak": [1.2, 0.5, 0.5, 1.0], "Parallax": [2.0, 4096.0, 16.0, 1.0], "Water2": [0.0, 0.5, 0.0, 0.0],
            "Detail": [0.5, 1024.0, 4096.0, 4.0],
            "RetroLight": [16.0, 0.2, 0.5, 2.0, 1.0, 4.0, 1.0, 4.0, 16.0, 0.5, 0.0, 1.0, 0.0, 0.0, 4.0, 0.0, 16.0, 0.2, 0.5, 2.0, 16.0, 4.0, 1.0, 0.0]}
FRAME_OFF = {"LightTweak": [1.2, 0.0, 0.5, 0.0], "Parallax": [0.0, 0.0, 0.0, 1.0]}
WORLD_DATA = {
    (0, 0): ({**FRAME, **FRAME_ON, "ShadowFlags": [0x84]}, {**FRAME, **FRAME_OFF, "ShadowFlags": [0x04]}),
    (0, 2): ({"AOParams": [1.0], **OCCLUDERS}, {}),
}
WORLD_LIGHTS_DATA = {**WORLD_DATA, (0, 0): tuple({**data, "NumLights": [6]} for data in WORLD_DATA[0, 0]), (0, 16): (LIGHTS, LIGHTS)}
INSTANCE = {"Fog": [0.3, 0.3, 0.35, 1e-7], "instances[0].LightColor": [0.8, 0.8, 0.8, 1.0], "instances[0].Glow": [0.0, 1.5, 0.0, 0.0],
            "instances[0].Ambient": [1.2, 1.1, 1.0, 0.8, 0.8, 0.9, 1.0, 0.0, 1.1, 1.0, 0.9, 0.0, 0.9, 1.0, 1.1, 1.0, 1.2, 1.2, 1.2, 1.0, 0.6, 0.6, 0.6, 1.0]}
INSTANCE_ON = {"instances[0].Surface": [1.0, 0.8, 2.0, 0.0], "instances[0].AO": [1.0, 0.0, 1.0, 0.0], "instances[0].Wound": [1.0, 256.0, 256.0, 1.0],
               "instances[0].SkinTone": [1.0, 0.9, 0.8, 1.0], "instances[0].Nails": [0.8, 0.1, 0.2, 1.5], "instances[0].Dent": [0.0, 1.0, 0.0, 0.0],
               "instances[0].SkinTint": [0.6, 0.5, 0.4, 0.5], "instances[0].SkinTintRange": [1.5, 0.2, 1.0, 2.0]}


def model_frame(values):
    """The frame's block as the model's shader has it: a prefix on what it doesn't read there."""
    own = ("ShadowBias", "DlightAngle", "ZLogScale", "ZLogBias", "NumLights", "ShadowFlags", "LightTweak", "Parallax", "Parallax2",
           "SceneTone", "RetroLight")
    return {name: numbers for name, numbers in values.items() if name in own}


MODEL_DATA = {
    (0, 0): (model_frame({**FRAME, **FRAME_ON, "ShadowFlags": [0x08], "NumLights": [6]}), model_frame({**FRAME, **FRAME_OFF})),
    (0, 2): ({"AOParams": [1.0], **OCCLUDERS}, {}),
    (0, 16): (LIGHTS, LIGHTS),
    (0, 17): ({**INSTANCE, **INSTANCE_ON}, INSTANCE),
    (0, 28): ({"Dents": [0.0, 0.0, 0.0, 40.0, 0.0, 0.0, 1.0, 5.0, 1.0, 0.0, 0.0, 1.5]}, {}),
}

# What the vertex shader hands over; p runs from 0 to 1 over the screen, ON is the data's switch.
WORLD_INPUTS = {
    "in_flags": "2u", "in_alpha": "1.0", "in_pos": "vec3(256.0, (p.x - 0.5) * 512.0, (p.y - 0.5) * 512.0)", "in_uv": "p * 8.0",
    "in_lmuv": "0.1 + p * 0.5", "in_depth": "256.0", "in_coord": "p * vec2(32.0, 16.0)", "in_styles": "vec4(0.5, -1.0, -1.0, -1.0)",
    "in_pdepth": "ON ? 4.0 : 0.0", "in_detail": "vec4(4.0, 4.0, ON ? 0.5 : 0.0, 1.0)", "in_extmat": "vec4(1.0)", "in_retro": "vec4(64.0, 64.0, 0.0, 1.0)"}
MODEL_INPUTS = {
    "in_texcoord": "p * 1.4", "in_color": "vec4(0.7, 0.65, 0.6, 1.0)", "in_pos": "vec3(128.0, (p.x - 0.5) * 128.0, (p.y - 0.5) * 128.0)",
    "in_nor": "vec3(-1.0, p.x - 0.5, p.y - 0.5)", "in_depth": "128.0", "in_coord": "p * vec2(32.0, 16.0)", "in_glow": "ON ? 0.7 : 0.0",
    "in_fbboost": "0.5", "in_pdepth": "ON ? 2.0 : 0.0", "in_bumplight": "vec4(-0.7, 0.5, 0.5, ON ? 1.0 : 0.0)", "in_morphpos": "vec4(p * 20.0, 3.0, 0.5)",
    "in_morph": "ON ? 0.6 : 0.0", "in_vao": "0.8", "in_woundside": "1.0", "in_restpos": "vec3(p * 100.0 - 50.0, 0.0)",
    "in_restnor": "vec4(0.0, 0.0, 1.0, ON ? 1.0 : 0.0)", "in_stump": "vec4(p * 10.0, 3.0, ON ? 0.9 * p.x + 0.3 : 2.0)"}

SHADERS = [  # name, the dump's file, #defines to take out of its head, switches, macros, blocks, texts, data, inputs
    ("world", "f801ea95b783", [], WORLD, WORLD_MACROS, WORLD_BLOCKS, WORLD_TEXTS, WORLD_DATA, WORLD_INPUTS),
    ("world_lights", "f801ea95b783", ["QVR_NOLIGHTS", "QVR_NOMARKS"], WORLD, WORLD_MACROS, WORLD_BLOCKS, WORLD_TEXTS, WORLD_LIGHTS_DATA, WORLD_INPUTS),
    ("model", "4ed5937755c8", [], MODEL, MODEL_MACROS, MODEL_BLOCKS, MODEL_TEXTS, MODEL_DATA, MODEL_INPUTS),
]


def tool(name, *words):
    done = subprocess.run([str(SDK / "Bin" / f"{name}.exe"), *(str(w) for w in words)], capture_output=True, text=True, errors="replace",
                          stdin=subprocess.DEVNULL, creationflags=NO_WINDOW)
    if done.returncode != 0:
        raise RuntimeError(f"{name} {' '.join(str(w) for w in words)}\n{(done.stdout + done.stderr)[:2000]}")
    return done.stdout


def without(text, defines):
    for define in defines:
        text, count = re.subn(rf"^#define {define} 1\n", "", text, count=1, flags=re.M)
        if count != 1:
            raise RuntimeError(f"no #define {define} in the shader's head")
    return text


def rewrite_block(text, directive, opening, middle, end):
    """Turns the first #if block with this directive into plain text: its #else and #endif too."""
    lines = text.split("\n")
    at = lines.index(directive)
    lines[at] = opening
    depth = 0
    for i in range(at + 1, len(lines)):
        word = lines[i].split("//")[0].strip()
        if word.startswith("#if"):
            depth += 1
        elif word.startswith("#endif"):
            if depth == 0:
                lines[i] = end
                return "\n".join(lines)
            depth -= 1
        elif depth == 0 and word.startswith(("#else", "#elif")):
            if middle is None or word != "#else":
                raise RuntimeError(f"an unexpected {word} in {directive}")
            lines[i] = middle
    raise RuntimeError(f"no #endif for {directive}")


def rewritten(text, switches, macros, blocks, texts, declaration):
    """The shader with `if (S_...)` in place of its switches' #ifs."""
    text = without(text, [d for d in switches.values() if f"#define {d} 1\n" in text])
    for directive, opening, middle, end in blocks:
        text = rewrite_block(text, directive, opening, middle, end)
    for old, new in texts:
        if text.count(old) != 1:
            raise RuntimeError(f"{text.count(old)} times in the shader: {old}")
        text = text.replace(old, new)
    text = text.replace("\nprecision highp float;", f"\nprecision highp float; precision highp int;\n{declaration}\n", 1)
    head, main = text.rsplit("\nvoid main()\n", 1)
    return f"{head}\n{macros}\nvoid main()\n{main}"


def compiled(name, text):
    """GLSL as the game has it -> (Vulkan GLSL, SPIR-V, reflection)."""
    source = WORK / f"{name}.raw.frag"
    source.write_text(text, encoding="utf-8", newline="\n")
    plain = re.sub(r"\n\s*\n+", "\n", tool("glslang", "-E", "-S", "frag", source))
    options = SimpleNamespace(target=SPIRV_FOR, push_limit=128, nonuniform=False, zero_base=False)
    out, reflection, issues = glsl_to_vk.transform({"frag": plain}, options)
    if issues:
        print(f"  {name}: {issues[:3]}")
    file = WORK / f"{name}.frag"
    file.write_text(out["frag"], encoding="utf-8", newline="\n")
    tool("glslang", "-V", "--target-env", SPIRV_FOR, "-S", "frag", "-o", f"{file}.spv", file)
    tool("spirv-val", "--target-env", SPIRV_FOR, f"{file}.spv")
    return out["frag"], (WORK / f"{name}.frag.spv").read_bytes(), reflection


def optimised(name, *flags):
    out = WORK / f"{name}.opt.spv"
    tool("spirv-opt", f"--target-env={SPIRV_FOR}", *flags, WORK / f"{name}.frag.spv", "-o", out)
    return out.read_bytes()


def vertex_shader(name, glsl, inputs):
    """A full-screen triangle that hands the fragment shader what it wants."""
    declared = re.findall(r"^layout\(location = (\d+)\) ((?:flat |noperspective |centroid )?)in ((?:mediump |highp |lowp )?)(\w+) (\w+);", glsl, re.M)
    unknown = set(inputs) - {d[4] for d in declared}
    if unknown:
        raise RuntimeError(f"{name}: no inputs {unknown}")
    lines = ["#version 460", "layout(constant_id = 100) const bool ON = true;"]
    lines += [f"layout(location = {location}) {how}out {kind} {n};" for location, how, _, kind, n in declared]
    lines += ["void main()", "{", "    vec2 p = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);",
              "    gl_Position = vec4(p * 2.0 - 1.0, 0.5, 1.0);"]
    lines += [f"    {n} = {inputs.get(n, f'{kind}(0)')};" for _, _, _, kind, n in declared]
    file = WORK / f"{name}.vert"
    file.write_text("\n".join([*lines, "}"]) + "\n", encoding="utf-8", newline="\n")
    tool("glslang", "-V", "--target-env", SPIRV_FOR, "-o", f"{file}.spv", file)
    return Path(f"{file}.spv").read_bytes()


def filled(module, type_id, values, least):
    """A block's bytes with these members set, the rest 0."""
    data = bytearray(least)
    for path, numbers in values.items():
        offset, kind = module.place(type_id, path)
        end = offset + 4 * len(numbers)
        if end > len(data):
            data.extend(bytes(end - len(data)))
        data[offset:end] = struct.pack(f"<{len(numbers)}{ {'float': 'f', 'int': 'i', 'uint': 'I'}[kind]}", *numbers)
    return bytes(data)


def main():
    argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter).parse_args()
    WORK.mkdir(parents=True, exist_ok=True)
    blob, lines = bytearray(), []

    def put(data):
        blob.extend(bytes(-len(blob) % 16))
        blob.extend(data)
        return f"{len(blob) - len(data)} {len(data)}"

    for name, file, cut, switches, macros, blocks, texts, data, inputs in SHADERS:
        raw = without((CORPUS / f"{file}.frag").read_text(encoding="utf-8"), cut)
        every = (1 << len(switches)) - 1
        half = every & 0x5555
        defines = {bit: define for bit, define in enumerate(switches.values())}
        have = [d for d in switches.values() if f"#define {d} 1\n" in raw]
        if len(have) != len(switches):
            raise RuntimeError(f"{name}: the head lacks {set(switches.values()) - set(have)}")

        def bits(form):
            return "\n".join(f"const bool S_{s} = {form(1 << i)};" for i, s in enumerate(switches))

        def with_switches(declaration):
            return rewritten(raw, switches, macros, blocks, texts, declaration)

        modules, reflections = {}, {}
        for form, text in {
                "if_lite": raw,
                "if_half": without(raw, [d for bit, d in defines.items() if not half >> bit & 1]),
                "if_full": without(raw, have),
                "literal_lite": with_switches(bits(lambda bit: "true")),
                "literal_half": with_switches(bits(lambda bit: "true" if half & bit else "false")),
                "literal_full": with_switches(bits(lambda bit: "false")),
                "spec": with_switches("layout(constant_id = 1) const uint QVR_SETTINGS = 0u;\n" + bits(lambda bit: f"(QVR_SETTINGS & {bit}u) != 0u")),
                "branch": with_switches("layout(location = 500) uniform uint QvrSwitches;\n" + "\n".join(
                    f"#define S_{s} ((QvrSwitches & {1 << i}u) != 0u)" for i, s in enumerate(switches))),
                "either": with_switches("layout(constant_id = 1) const uint QVR_SETTINGS = 0u;\nlayout(location = 500) uniform uint QvrSwitches;\n" + "\n".join(
                    f"#define S_{s} ((QVR_SETTINGS & {1 << i}u) != 0u || (QvrSwitches & {1 << i}u) != 0u)" for i, s in enumerate(switches)))}.items():
            glsl, modules[form], reflections[form] = compiled(f"{name}_{form}", text)
        for form in ("if_lite", "if_half", "if_full", "spec"):
            modules[f"{form}_opt"] = optimised(f"{name}_{form}", "-O")
        modules["frozen_lite"] = optimised(f"{name}_spec", f"--set-spec-const-default-value=1:{every}", "--freeze-spec-const",
                                           "--fold-spec-const-op-composite", "-O")
        parsed = {form: spirv_reflect.Module(module) for form, module in modules.items()}
        whole = parsed["if_full"]
        branch = parsed["branch"]
        at, _ = branch.place(branch.push_type(), "QvrSwitches")
        push = max(module.push_bytes() for module in parsed.values())

        lines.append(f"shader {name} {len(switches)} {push} {at} {' '.join(switches)}")
        lines.append(f"vert {put(vertex_shader(name, glsl, inputs))}")
        # One layout for all forms: whatever any of them reaches.
        for group, binding, kind, count in sorted(set().union(*(module.bindings() for module in parsed.values()))):
            found = re.search(rf"layout\([^)]*set = {group}, binding = {binding}\)[^;{{]*?(\w+) (\w+)\s*[;{{]", glsl)
            what = found.group(1) if kind in ("sampled", "store") else kind
            lines.append(f"binding {group} {binding} {kind} {what} {found.group(2)}")
            if kind in ("ubo", "ssbo"):
                type_id = whole.block_type(group, binding)
                least = max(whole.bytes_of(type_id) if kind == "ubo" else 0, 65536)
                for state, values in zip(("on", "off"), data.get((group, binding), ({}, {}))):
                    lines.append(f"data {group} {binding} {state} {put(filled(whole, type_id, values, least))}")
        # A form: module, the constant's value (-1: none), the push constant's, what of the features is left.
        for form, module, constant, pushed, features in [
                ("if_lite", "if_lite", -1, 0, "lite"), ("if_lite_twin", "if_lite", -1, 0, "lite"), ("spec_lite", "spec", every, 0, "lite"),
                ("branch_lite", "branch", -1, every, "lite"), ("literal_lite", "literal_lite", -1, 0, "lite"),
                ("frozen_lite", "frozen_lite", -1, 0, "lite"), ("if_lite_opt", "if_lite_opt", -1, 0, "lite"), ("spec_lite_opt", "spec_opt", every, 0, "lite"),
                ("if_half", "if_half", -1, 0, "half"), ("spec_half", "spec", half, 0, "half"), ("branch_half", "branch", -1, half, "half"),
                ("literal_half", "literal_half", -1, 0, "half"), ("if_half_opt", "if_half_opt", -1, 0, "half"), ("spec_half_opt", "spec_opt", half, 0, "half"),
                ("if_full", "if_full", -1, 0, "full"), ("spec_full", "spec", 0, 0, "full"), ("branch_full", "branch", -1, 0, "full"),
                ("literal_full", "literal_full", -1, 0, "full"), ("if_full_opt", "if_full_opt", -1, 0, "full"), ("spec_full_opt", "spec_opt", 0, 0, "full"),
                ("either", "either", 0, 0, "any")]:
            lines.append(f"form {form} {put(modules[module])} {constant} {pushed} {features}")
        print(f"{name}: " + ", ".join(f"{form} {len(module) // 1024} KB" for form, module in modules.items()))

    for platform in PLATFORMS:
        folder = OUT / "build" / platform / "shaderforms" / "shaders"
        folder.mkdir(parents=True, exist_ok=True)
        (folder / "forms.txt").write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
        (folder / "forms.bin").write_bytes(blob)
    print(f"{len(blob) / 1e6:.1f} MB, the GLSL in {WORK}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
