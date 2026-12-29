#!/usr/bin/env python3
"""pack_check.py -- the shader pack tool's own check.

    python Misc/quakevr/vulkan/pack_check.py [forms] [faults] [c] [again] [list] [all] [--out <folder>] [--jobs N]

forms   the texts in Quake/shaders for PC and Quest, textures from the table and in their own set, settings as a constant and baked: they compile,
        pass spirv-val; each texture field's kind and number type is in the pack; the Quest's is medium precision and the PC's isn't
faults  planted faults, one at a time: each is refused, with the file and the line
c       qvk_programs.h as C11 and C++20, a struct that disagrees is refused by its assert; vk/vk_pack.c reads what pack.py wrote
again   nothing changed: nothing done; one text changed: only its stages are compiled; what a second pack changed is found
list    the live Vulkan list against the historical OpenGL dump, by name and defines
all     the historical OpenGL dump and extra source-derived programs through glsl_to_vk.py --prelude and pack.py for both platforms
        (use forms for the current Vulkan shaders)
list and all need --dump <the folder with corpus.json and corpus/>. Without a word: the first four, about 25 seconds.
"""
import argparse
import concurrent.futures
import json
import os
import re
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", "..", ".."))
sys.path[:0] = [HERE, os.path.join(HERE, "..")]
import pack  # noqa: E402
import pack_spirv  # noqa: E402

PACK = os.path.join(HERE, "pack.py")
SHADERS = os.path.join(REPO, "Quake", "shaders")
failed = []


def say(ok, what):
    print(("  ok    " if ok else "  WRONG ") + what, flush=True)
    if not ok:
        failed.append(what)


def run(args, env=None):
    r = subprocess.run([sys.executable, PACK, *args], capture_output=True, text=True, errors="replace", env=dict(os.environ, **(env or {})))
    return r.returncode, r.stdout, r.stderr


def build(out, platform, *more, shaders=SHADERS):
    os.makedirs(out, exist_ok=True)
    return run(["--platform", platform, "--out", out, "--stamp", os.path.join(out, "stamp"), "--shaders", shaders, "--report", os.path.join(out, "report.json"), *more])


def report(out):
    with open(os.path.join(out, "report.json"), encoding="utf-8") as f:
        return json.load(f)


def modules(out, r):
    """The code in shaders.qvkpack itself, by the numbers that a program's `code` has: it is the file's last part."""
    with open(os.path.join(out, "shaders.qvkpack"), "rb") as f:
        data = f.read()
    at, found = len(data) - sum(r["modulesizes"]), []
    for size in r["modulesizes"]:
        found.append(data[at:at + size])
        at += size
    return found


FULL = "layout(location = 0) out vec2 out_uv;\nvoid main()\n{\n    out_uv = vec2(gl_VertexIndex & 1, gl_VertexIndex >> 1);\n    gl_Position = vec4(out_uv, 0.0, 1.0);\n}\n"
FRAG = "layout(location = 0) in vec2 in_uv;\nlayout(location = 0) out vec4 o;\n"


def small(out, name, programs, texts, *more, platform="pc"):
    """pack.py on a folder of a few texts of its own: (exit code, what it said, the folder of its pack)."""
    shaders, folder = os.path.join(out, "small", name, "shaders"), os.path.join(out, "small", name, "out")
    os.makedirs(shaders, exist_ok=True)
    with open(os.path.join(SHADERS, "prelude.glsl"), encoding="utf-8") as f:
        texts = dict(texts, **{"full.vert": FULL, "prelude.glsl": f.read(), "programs.txt": programs})
    for file, text in texts.items():
        with open(os.path.join(shaders, file), "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
    code, said, err = build(folder, platform, "--force", *more, shaders=shaders)
    return code, said + err, folder


# ---- forms

WAYS = [("pc", ()), ("quest", ()), ("pc", ("--textures", "own")), ("quest", ("--textures", "own", "--settings", "baked")), ("pc", ("--settings", "baked")), ("pc", ("--ship",))]

# forms_textures' fields: kind, number type, flags, as textures.frag's macros say.
FIELDS = dict(Flat_=("2d", "float", 0), Layers_=("array", "float", 0), Cube_=("cube", "float", 0), Volume_=("3d", "float", 0), Samples_=("2d", "float", 1), SampleLayers_=("array", "float", 1),
              Counts_=("2d", "uint", 0), Signed_=("2d", "int", 0), Lookup_=("3d", "uint", 0), Shadows_=("2d", "float", 2), Steps_=("2d", "float", 0))


# What the texts do with buffers, images and the view, as bits: forms/store.comp, and forms/mesh.vert with surface.frag with marks and without.
MASKS = {"forms_store": dict(storage=1 << 0 | 1 << 6, written=1 << 6, images=0b111 | 0b111 << 8, readimages=0b110, viewblocks=0, viewstorages=0, viewimages=0),
         "forms_mesh MODE=0 BONES=0 MARKS=1 DIRECT=0": dict(storage=1 << 2 | 1 << 3 | 1 << 9, written=1 << 9, images=0, readimages=0, viewblocks=1 << 2 | 1 << 5, viewstorages=1 << 0,
                                                            viewimages=1 << 0 | 1 << 1 | 1 << 2 | 1 << 3 | 1 << 6 | 1 << 8 | 1 << 17 | 1 << 21),
         "forms_mesh MODE=0 BONES=0 MARKS=0 DIRECT=0": dict(storage=1 << 2 | 1 << 3, written=0)}


def own_places(folder, r):
    """What is wrong with the samplers of --textures own: each module's own, by binding, against the fields of each program that has it."""
    wrong, code = [], modules(folder, r)
    for p in r["programs"].values():
        fields = {f["binding"]: f for f in p["fields"]}
        for m, stage in zip(p["code"], (4, 2) if p["stages"] == 4 else (1, 2)):
            if m == 0xFFFFFFFF:
                continue
            for b in pack_spirv.reflect(code[m])["bindings"]:
                if b["set"] != pack.TEXTURE_SET:
                    continue
                f = fields.get(b["binding"])
                flags = (pack.MS if "ms" in b["flags"] else 0) | (pack.SHADOW if "shadow" in b["flags"] else 0)
                if not f or (b["kind"], b["number"], flags, b["count"]) != (pack.KINDS[f["kind"]], pack.NUMBERS[f["number"]], f["flags"], f["count"]) or (b["live"] and not f["stages"] & stage):
                    wrong.append(f"{p['name']}: binding {b['binding']}: {b['kind']} {b['number']} in the code, {f and f['name']} in the pack")
    return wrong


def forms(out):
    print("forms")
    headers = set()
    for platform, more in WAYS:
        name = " ".join([platform, *more])
        folder = os.path.join(out, "forms_" + re.sub(r"\W+", "_", name))
        code, said, err = build(folder, platform, "--force", *more)
        say(code == 0, f"{name}: " + (said.strip().splitlines() or err.strip().splitlines() or ["?"])[-1])
        if code:
            print(err)
            continue
        r = report(folder)
        got = {}
        for p in r["programs"].values():
            if p["name"] == "forms_textures":
                got = {f["name"]: (pack.KINDS[f["kind"]], pack.NUMBERS[f["number"]], f["flags"]) for f in p["fields"] if f["kind"] != pack.UNUSED}
                bound = {f["name"]: f["binding"] for f in p["fields"]}
        say(got == FIELDS, f"{name}: the kind and number type of each of forms_textures' {len(FIELDS)} fields" + ("" if got == FIELDS else f": {got}"))
        if "own" in more:
            say(sorted(bound.values()) == list(range(len(FIELDS))), f"{name}: each has a place of its own in set 3")
            wrong = own_places(folder, r)
            say(not wrong, f"{name}: the code has each sampler where the pack says" + "".join("\n        " + w for w in wrong[:5]))
        there = {p["name"]: p for p in r["programs"].values()}
        wrong = [f"{n}: {k} {there[n][k]:#x}, not {v:#x}" for n, masks in MASKS.items() for k, v in masks.items() if there[n][k] != v]
        say(not wrong, f"{name}: what is written, read, stored and taken from the view, as the texts say" + "".join("\n        " + w for w in wrong))
        made = [pack_spirv.Module(m) for m in modules(folder, r)]
        # Inspect actual fragment instructions in each shipped layout. The decal
        # quad derivatives must precede clipping, even under the optimizer.
        for program in ("permdecals_bake", "visor_layer"):
            frag = made[there[program]["code"][1]]
            ops = [(frag.words[i] & 0xffff, i) for i in frag.starts]
            implicit, explicit, grad, kill = 87, 88, 4, 252  # OpImageSample*, ImageOperandsGrad, OpKill
            if program == "permdecals_bake":
                clip = next((i for op, i in ops if op == kill), -1)
                before = {op for op, i in ops if i < clip}
                say({207, 208} <= before and any(op == explicit and frag.words[i + 5] & grad for op, i in ops),
                    f"{name}: decal gradients computed before clipping")
            say(all(op != implicit for op, _ in ops) and any(op == explicit for op, _ in ops),
                f"{name}: {program} uses explicit mip selection")
        versions, caps = {tuple(m.version) for m in made}, {c for m in made for c in m.capabilities}
        say(versions == {(1, 3)} and bool(caps & pack.VIEWPORT_INDEX) == (platform == "pc"),
            f"{name}: SPIR-V {', '.join('%d.%d' % v for v in versions)}, a viewport index from the vertex stage in {sum(bool(pack.VIEWPORT_INDEX & set(m.capabilities)) for m in made)} stages")
        relaxed = sum(p["relaxed"] for p in r["programs"].values())
        say((relaxed > 0) == (platform == "quest"), f"{name}: {relaxed} RelaxedPrecision values")
        own = sum(p["name"].startswith("forms_") for p in r["programs"].values())
        want = 17 if platform == "quest" else 12 if "--ship" in more else 18
        say(own == want, f"{name}: {own} programs: " + ("the PC's own one is left out" if platform == "quest" else "the Quest's own ones are " + ("left out" if "--ship" in more else "there too")))
        with open(os.path.join(folder, "qvk_programs.h"), encoding="utf-8") as f:
            headers.add(f.read())
    say(len(headers) == 1, "qvk_programs.h is the same for both platforms and all ways")
    # A field that one stage's text has under an #if that is false: the samplers' places are counted after it.
    both = "QVR_BLOCK\n{\n#if EXTRA\n    QVR_TEX A_;\n#endif\n    QVR_TEX B_;\n    QVR_TEX C_;\n};\n"
    code, said, folder = small(out, "own", "program a vs=v.vert fs=f.frag\n    define EXTRA 0\n", {
        "v.vert": both.replace("#if EXTRA\n    QVR_TEX A_;\n#endif\n", "") + "layout(location = 0) out vec2 out_uv;\nvoid main() { out_uv = texture(QVR_CUBE(C_), vec3(0.0)).xy; gl_Position = vec4(0.0); }\n",
        "f.frag": both + FRAG + "void main() { o = texture(QVR_2D(B_), in_uv) + texture(QVR_CUBE(C_), vec3(in_uv, 1.0)); }\n"}, "--textures", "own")
    wrong = [said] if code else own_places(folder, report(folder))
    say(not wrong, "--textures own: two stages, one with a field under #if 0: the same places in both and in the pack" + "".join("\n        " + w for w in wrong))
    # A define whose value is an axis.
    code, said, folder = small(out, "defines", "program a vs=full.vert fs=f.frag\n    axis SIDE 0 1\n    define WAY SIDE\n",
                               {"f.frag": FRAG + "void main()\n{\n#if WAY\n    o = vec4(1.0);\n#else\n    o = vec4(in_uv, 0.0, 0.0);\n#endif\n}\n"})
    codes = [p["code"][1] for p in report(folder)["programs"].values()] if not code else [said]
    say(len(set(codes)) == 2, f"a define whose value is an axis: a code for each of its values: {codes}")


GLOW, FILTER2 = 1 << 10, 2 << 22  # programs.txt's MODEL_NO_GLOW, and SHADOW_FILTER at 2: the second word that the Quest's copies are made for


# ---- faults: (name, file, text there, what stands there instead, what the message has). The line expected is that of `at`, or of the change.

FAULTS = [
    ("a view block that isn't there", "forms/view.glsl", "QVR_VIEW_BLOCK(QVR_VB_OWN)", "QVR_VIEW_BLOCK(9)", "QVR_VIEW_BLOCK"),
    ("a view buffer that isn't there", "lighting/lights.glsl", "QVR_VIEW_BUFFER(QVR_VS_LIGHTS)", "QVR_VIEW_BUFFER(7)", "QVR_VIEW_BUFFER"),
    ("a view image that isn't there", "forms/surface.frag", "QVR_VIEW_IMAGE(QVR_VI_RAIN_MAP)", "QVR_VIEW_IMAGE(23)", "QVR_VIEW_IMAGE"),
    ("a view image of another kind", "forms/surface.frag", "QVR_VIEW_IMAGE(QVR_VI_LIGHTMAP)", "QVR_VIEW_IMAGE(QVR_VI_DETAIL)", "DETAIL is a sampler2DArray, not a sampler2D"),
    ("a view image of another number type", "forms/surface.frag", "QVR_VIEW_IMAGE(QVR_VI_RAIN_MAP)", "QVR_VIEW_IMAGE(QVR_VI_BOUGH_MAP)", "BOUGH_MAP is a sampler2D, not a isampler2D"),
    ("two images at one number", "forms/surface.frag", "QVR_VIEW_IMAGE(QVR_VI_SHADOWS_STATIC)", "QVR_VIEW_IMAGE(QVR_VI_SHADOWS)", "has that one"),
    ("a buffer where images are", "forms/store.comp", "QVR_BUFFER(6)", "QVR_BUFFER(22)", "QVR_BUFFER(22)"),
    ("a storage image that isn't there", "forms/store.comp", "QVR_STORE(2,", "QVR_STORE(8,", "QVR_STORE"),
    ("another buffer at one number in the two stages", "forms/surface.frag", "QVR_BUFFER(3)", "QVR_BUFFER(2)", "FormsPoses has that one"),
    ("a binding of its own", "forms/tile.frag", "layout(location = 0) in vec2 in_uv;", "layout(set = 1, binding = 3) uniform sampler2D Mine;\nlayout(location = 0) in vec2 in_uv;", "a binding of its own"),
    ("a push constant block of its own", "forms/depth.vert", "QVR_BLOCK\n", "layout(push_constant) uniform Mine\n", "use QVR_BLOCK"),
    ("an output without a location", "forms/mesh.vert", "layout(location = 1) out vec3 out_normal;", "out vec3 out_normal;", "location"),
    ("an input without a location", "forms/tile.frag", "layout(location = 0) in vec2 in_uv;", "in vec2 in_uv;", "location"),
    ("an input that no vertex stage writes", "forms/tile.frag", "layout(location = 0) in vec2 in_uv;", "layout(location = 5) in vec2 in_uv;", "writes nothing there"),
    ("a varying of another type", "forms/surface.frag", "layout(location = 1) in vec3 in_normal;\n", "layout(location = 1) in vec4 in_normal4;\n#define in_normal in_normal4.xyz\n", "is a vec4 here"),
    ("a varying of another number type", "forms/surface.frag", "layout(location = 2) flat in uint in_skin;", "layout(location = 2) flat in int in_skin;", "is a int here"),
    ("gl_FragCoord", "forms/surface.frag", "vec4 at = QVR_FRAGCOORD;", "vec4 at = gl_FragCoord;", "gl_FragCoord: use QVR_FRAGCOORD"),
    ("dFdy", "forms/surface.frag", "QVR_DFDY(in_uv.y)", "dFdy(in_uv.y)", "dFdy: use QVR_DFDY"),
    ("gl_InstanceID", "forms/mesh.vert", "uint(QVR_INSTANCE)", "uint(gl_InstanceID)", "gl_InstanceID: use QVR_INSTANCE"),
    ("a clip distance of its own", "forms/mesh.vert", "QVR_CLIP(0, Exit - at.x);", "gl_ClipDistance[0] = Exit - at.x;", "gl_ClipDistance: use QVR_CLIP"),
    ("a version of its own", "forms/depth.vert", "layout(location = 0) in vec3 in_pos;", "#version 460\nlayout(location = 0) in vec3 in_pos;", "the prelude has them"),
    ("a specialisation constant that nobody sets", "forms/tile.frag", "layout(location = 0) in vec2 in_uv;", "layout(constant_id = 7) const uint Mine = 0u;\nlayout(location = 0) in vec2 in_uv;", "nobody would set"),
    ("a block that isn't the other stage's: a type", "forms/surface.frag", "    vec3 Scale;\n", "    vec4 Scale;\n", "the block isn't forms/mesh.vert's"),
    ("a block that isn't the other stage's: the order", "forms/surface.frag", "    vec4 Offset;\n", "    float First;\n    vec4 Offset;\n", "the block isn't forms/mesh.vert's"),
    ("a block that a variant changes", "forms/mesh.vert", "    vec3 Scale;\n", "#if BONES\n    vec4 Scale4;\n#endif\n    vec3 Scale;\n", "the block isn't", "    vec4 Scale4;"),
    ("a field that C can't have", "forms/big.frag", "float Steps[3];", "float near, Steps[2];", "near: a word of C"),
    ("a view block that differs from another text's", "forms/tile.frag", "layout(location = 0) in vec2 in_uv;",
     "QVR_VIEW_BLOCK(QVR_VB_OWN) FormsView\n{\n    mat4 FormsMatrix;\n    float FormsRadius;\n};\nlayout(location = 0) in vec2 in_uv;", "FormsView isn't what it is in", "    float FormsRadius;",
     ("+ vec4(in_uv, 0.0, 0.0)", "+ vec4(in_uv, FormsRadius, 0.0)")),
    ("a texture that isn't declared as one", "forms/big.frag", "QVR_TEX Source_;", "uint Source_;", "declare it QVR_TEX"),
    ("a texture sampled as two kinds", "forms/textures.frag", "#define Cube QVR_CUBE(Cube_)", "#define Cube QVR_CUBE(Layers_)", "Layers_: sampled as", "    QVR_TEX Layers_;"),
    ("medium precision written out", "forms/textures.frag", "    QVR_MP float Strength;", "    mediump float Strength;", "mediump: use QVR_MP"),
    ("a signed vertex input", "forms/mesh.vert", "layout(location = 3) in vec4 in_weights;", "layout(location = 3) in ivec4 in_weights;", "a signed input"),
    ("a plain mistake in an included text", "forms/view.glsl", "    float FormsRadius;", "    flaot FormsRadius;", "syntax error"),
    ("an include that isn't there", "forms/mesh.vert", '#include "view.glsl"', '#include "viewing.glsl"', "viewing.glsl"),
    ("a program's text that isn't there", "programs.txt", "vs=forms/depth.vert", "vs=forms/deep.vert", "deep.vert"),
    ("two programs of one name", "programs.txt", "program forms_tile ", "program forms_big ", "is there twice"),
    ("a program with qvk.h's name", "programs.txt", "program forms_tile ", "program repeat ", "QVK_REPEAT is something else"),
    ("two settings in one bit", "programs.txt", "setting SHADOW_FILTER 22 2", "setting SHADOW_FILTER 21 2", "that another one has"),
    ("an axis with a gap", "programs.txt", "axis BONES 0 1", "axis BONES 0 2", "as numbers they are"),
    ("a combination of no axis", "programs.txt", "without MODE=holes MARKS=1", "without MODE=water MARKS=1", "without AXIS=value"),
    ("a define for a value of no axis", "programs.txt", "define FORMS_SOLID if MODE=solid", "define FORMS_SOLID if MODE=water", "if AXIS=value"),
    ("the prelude's block's number for a block of its own", "forms/tile.frag", "layout(location = 0) in vec2 in_uv;", "QVR_VIEW_BLOCK(QVR_VB_EYES) Mine { vec4 Radius; };\nlayout(location = 0) in vec2 in_uv;", "the prelude's QvrEyes has that one"),
    ("another buffer at a number of the view's", "forms/tile.frag", "layout(location = 0) in vec2 in_uv;", "QVR_VIEW_BUFFER(QVR_VS_LIGHTS) Others { vec4 Other[]; };\nlayout(location = 0) in vec2 in_uv;", "LightBuffer has that one"),
    ("a prelude's name at another place", "forms/tile.frag", "layout(location = 0) in vec2 in_uv;", "QVR_BUFFER(6) buffer QvrBlock { uint Count; };\nlayout(location = 0) in vec2 in_uv;", "the prelude has that name"),
    ("a matrix of one eye in a view's block", "forms/view.glsl", "mat4 FormsMatrix;", "mat4 ViewProj;", "ViewProj: each eye has its own", "    mat4 ViewProj;", ("FormsMatrix", "ViewProj")),
    ("an eye's place in a pass's own block", "forms/surface.frag", "    vec4 Offset;\n", "    vec4 EyePos;\n", "EyePos: each eye has its own", "    vec4 EyePos;", ("Offset", "EyePos")),
    ("an eye's place in a buffer's struct", "forms/tile.frag", "layout(location = 0) in vec2 in_uv;", "struct Mine { vec4 FrameEyePos; };\nQVR_BUFFER(6) readonly buffer Mines { Mine Of[]; };\nlayout(location = 0) in vec2 in_uv;", "FrameEyePos: each eye has its own", "struct Mine", ("+ vec4(in_uv, 0.0, 0.0)", "+ vec4(in_uv, 0.0, 0.0) + Of[0].FrameEyePos")),
    ("a bit of the settings word that nobody has", "forms/surface.frag", "(QVR_SETTINGS & QVR_MODEL_NO_GLOW)", "(QVR_SETTINGS & 0x100u)", "QVR_SETTINGS: bit 8"),
    ("more bits of the settings word than a setting has", "forms/surface.frag", "(QVR_SHADOW_FILTER > 1u)", "((QVR_SETTINGS >> 7) > 1u)", "QVR_SETTINGS: bit 8"),
    ("a wrong binding under a name like the prelude's", "forms/store.comp", "QVR_BUFFER(6) writeonly buffer FormsOut", "QVR_BUFFER(22) writeonly buffer QvrOut", "QVR_BUFFER(22)"),
]


def headers_dir():
    """Where section 2's headers are: Quake/vk once A1 has them, else this tree's copy of the design's."""
    for d in (os.path.join(REPO, "Quake", "vk"), os.path.join(REPO, "scratch", "headers", "vk")):
        if os.path.isfile(os.path.join(d, "vk_local.h")):
            return d
    raise SystemExit("pack_check.py: no vk_local.h: neither in Quake/vk nor in scratch/headers/vk")


def forms_alone(shaders):
    """A copy of the texts whose programs.txt has the forms only: a fault needn't compile the whole game."""
    shutil.copytree(SHADERS, shaders, dirs_exist_ok=True)
    path = os.path.join(shaders, "programs.txt")
    with open(path, encoding="utf-8") as f:
        text = f.read()
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text[:re.search(r"(?m)^program (?!forms_)", text).start()])


def fault(out, i, f):
    name, file, old, new, expect = f[:5]
    folder = os.path.join(out, "faults", f"{i:02d}")
    shaders = os.path.join(folder, "shaders")
    forms_alone(shaders)
    path = os.path.join(shaders, file)
    with open(path, encoding="utf-8") as h:
        text = h.read()
    if text.count(old) != 1:
        return False, f"{name}: the text to change is {text.count(old)} times in {file}", ""
    at = text.index(old)
    changed = text[:at] + new + text[at + len(old):]
    for a, b in f[6:7]:
        changed = changed.replace(a, b)
    marker = f[5] if len(f) > 5 else None
    if marker:
        line = changed[:changed.index(marker)].count("\n") + 1
    else:  # the first line that differs
        line = next(n for n, (a, b) in enumerate(zip(text.split("\n"), changed.split("\n")), 1) if a != b)
    with open(path, "w", encoding="utf-8", newline="\n") as h:
        h.write(changed)
    made = os.path.join(folder, "out", "shaders.qvkpack")
    before = pack.file_state([made])
    code, said, err = build(os.path.join(folder, "out"), "pc", "--jobs", "4", shaders=shaders)
    hits = [e for e in err.splitlines() if re.search(rf"{re.escape(file)}:{line}: error: .*({'|'.join(re.escape(x) for x in expect.split('|'))})", e)]
    ok = code == 1 and bool(hits) and pack.file_state([made]) == before
    return ok, f"{name}: " + (hits[0][hits[0].index(file):] if hits else f"exit {code}, no line {file}:{line} with \"{expect}\":\n" + "\n".join(err.splitlines()[:6]) + said), err


def faults(out, jobs):
    print("faults")
    os.environ["QVR_PACK_QVK_H"] = os.path.join(headers_dir(), "qvk.h")
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        for ok, what, _ in pool.map(lambda p: fault(out, *p), enumerate(FAULTS)):
            say(ok, what)
    # What takes two texts, or the Quest.
    code, said, _ = small(out, "two_blocks", "program a vs=full.vert fs=a.frag\nprogram b vs=full.vert fs=b.frag\n", {
        "a.frag": FRAG + "QVR_VIEW_BLOCK(QVR_VB_FRAME) FrameA { vec4 A; };\nvoid main() { o = A; }\n",
        "b.frag": FRAG + "QVR_VIEW_BLOCK(QVR_VB_FRAME) FrameB { float B; vec4 C; };\nvoid main() { o = C * B; }\n"})
    hit = re.search(r"b\.frag:3: error: FrameB: set 0, binding 0: FrameA has that one, in .*a\.frag:3", said)
    say(code == 1 and bool(hit), "two names for the view's block 0, laid out differently: " + (hit[0] if hit else said))
    code, said, _ = small(out, "half_texture", "program a vs=v.vert fs=f.frag\n", {
        "v.vert": "QVR_BLOCK { uint A_; };\nlayout(location = 0) out vec2 out_uv;\nvoid main() { out_uv = vec2(A_); gl_Position = vec4(0.0); }\n",
        "f.frag": "QVR_BLOCK { QVR_TEX A_; };\n" + FRAG + "void main() { o = texture(QVR_2D(A_), in_uv); }\n"})
    hit = re.search(r"f\.frag:1: error: A_: a QVR_TEX in one of .* alone", said)
    say(code == 1 and bool(hit), "a field that is a texture in one stage alone: " + (hit[0] if hit else said))
    shaders = os.path.join(out, "faults", "viewport", "shaders")
    forms_alone(shaders)
    with open(os.path.join(shaders, "programs.txt"), encoding="utf-8") as f:
        text = f.read()
    with open(os.path.join(shaders, "programs.txt"), "w", encoding="utf-8", newline="\n") as f:
        f.write(re.sub(r"(program forms_layered .*\n)    only pc.*\n", r"\1", text))
    code, _, err = build(os.path.join(out, "faults", "viewport", "out"), "quest", shaders=shaders)
    hit = re.search(r"forms/mesh\.vert:43: error: gl_ViewportIndex: .*only pc.*", err)
    say(code == 1 and bool(hit), "a viewport index from the vertex stage in the Quest's pack: " + (hit[0] if hit else err))
    # What a Quest isn't asked for: refused in its pack alone, and not where the program is the PC's.
    double = {"f.frag": FRAG + "void main() { o = vec4(float(double(in_uv.x) * 2.0LF)); }\n"}
    code, said, _ = small(out, "double", "program a vs=full.vert fs=f.frag\n", double, platform="quest")
    hit = re.search(r"f\.frag:3: error: SPIR-V's capability 10: .*", said)
    say(code == 1 and bool(hit), "a feature that no Quest is asked for: " + (hit[0] if hit else said))
    codes = [small(out, "double_pc", "program a vs=full.vert fs=f.frag\n", double)[0], small(out, "double_only", "program a vs=full.vert fs=f.frag\n    only pc\n", double, platform="quest")[0]]
    say(codes == [0, 0], f"the same text in the PC's pack, and as `only pc` for the Quest: exit {codes}")
    # Every word that a text may not name, each on a line of its own.
    shaders = os.path.join(out, "faults", "words", "shaders")
    forms_alone(shaders)
    path = os.path.join(shaders, "forms", "depth.vert")
    with open(os.path.join(SHADERS, "forms", "depth.vert"), encoding="utf-8") as f:
        text = f.read()
    first = text.count("\n") + 1
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text + "".join(f"{w}\n" for w in pack.FORBIDDEN))
    _, _, err = build(os.path.join(out, "faults", "words", "out"), "pc", shaders=shaders)
    missing = [w for i, w in enumerate(pack.FORBIDDEN) if f"forms/depth.vert:{first + i}: error: {w}:" not in err]
    say(not missing, f"each of the {len(pack.FORBIDDEN)} words that a text may not name is refused at its line" + (f", but not {missing}" if missing else ""))
    # vk/qvk.h with two of the view's images swapped.
    with open(os.environ["QVR_PACK_QVK_H"], encoding="utf-8") as f:
        text = f.read()
    path = os.path.join(out, "faults", "qvk.h")
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text.replace("QVK_VI_LIGHTMAP, QVK_VI_LIGHTDIRS", "QVK_VI_LIGHTDIRS, QVK_VI_LIGHTMAP"))
    r = run(["--platform", "pc", "--out", os.path.join(out, "faults", "numbers")], {"QVR_PACK_QVK_H": path})
    say(r[0] == 1 and "number 3 is LIGHTDIRS there and LIGHTMAP" in r[2], "a view's number that qvk.h has otherwise: " + r[2].strip().splitlines()[0])
    # No compiler anywhere.
    r = subprocess.run([sys.executable, "-c", f"import sys; sys.path.insert(0, {HERE!r}); import pack; pack.os.path.isfile = lambda p: not p.endswith(('glslc', 'glslc.exe')); pack.shutil.which = lambda t: None; pack.find_sdk()"],
                       capture_output=True, text=True)
    say(r.returncode == 1 and "no shader compiler" in r.stderr, "without a compiler: " + (r.stderr.strip().splitlines() or ["nothing said"])[0])


# ---- C

def compiler():
    if os.name == "nt":
        import qvr_paths
        return os.path.join(qvr_paths.find_llvm(), "clang.exe")
    return shutil.which("clang") or shutil.which("gcc")


def cc(args):
    r = subprocess.run([compiler(), "-Wall", "-Wextra", "-D_CRT_SECURE_NO_WARNINGS", "-DVK_NO_PROTOTYPES", *args], capture_output=True, text=True, errors="replace")
    return r.returncode, r.stdout + r.stderr


def includes(out):
    vk = headers_dir()
    paths = [out, vk, os.path.dirname(vk), os.path.join(REPO, "Quake", "vk"), os.path.join(REPO, "Quake")]
    bundled = os.path.join(REPO, "Quake", "vr", "external", "vulkan")
    sdk = pack.find_sdk()
    sdk = os.path.dirname(os.path.dirname(sdk["glslc"] or sdk["glslangValidator"]))
    paths += [os.path.dirname(bundled)] if os.path.isfile(os.path.join(bundled, "vulkan_core.h")) else [os.path.join(sdk, "Include"), os.path.join(sdk, "include")]
    return ["-I" + p for p in paths]


def reader(out):
    exe = os.path.join(out, "pack_check_main.exe")
    code, said = cc(["-std=c11", *includes(out), os.path.join(REPO, "Quake", "vk", "vk_pack.c"), os.path.join(HERE, "pack_check_main.c"), "-o", exe])
    return exe if code == 0 else None, said


def as_c(r, out):
    """What pack_check_main prints for this report."""
    want = [f"count {r['count']}"]
    for i, p in sorted(((int(k), v) for k, v in r["programs"].items())):
        size = [r["modulesizes"][m] if m != 0xFFFFFFFF else 0 for m in p["code"]]
        numbers = [p["stages"], p["blocksize"], p["storage"], p["written"], p["images"], p["viewimages"], p["settings"], p["viewblocks"], p["viewstorages"], p["planes"], p["flags"], p["outputs"], p["readimages"], len(p["fields"])]
        want.append(f"program {i}|{p['name']}|" + "|".join(map(str, numbers)) + "|" + ",".join(map(str, p["localsize"])) + f"|{size[0]}|{size[1]}|" + ",".join(map(str, p["attributes"])) + "|11")
        want += [f"field {f['name']}|{f['offset']}|{f['count']}|{f['kind']}|{f['number']}|{f['flags']}|{f['stages']}|{f['binding']}" for f in p["fields"]]
    want += [f"view {pack.KINDS.index(k)}|{pack.NUMBERS.index(n)}|{f}" for _, k, n, f in pack.VIEW_IMAGES]
    return want + [f"block {r['viewsizes'].get(str(n), 0)}" for n in range(len(pack.VIEW_BLOCKS))]


def read_back(name, out):
    exe, said = reader(out)
    say(exe is not None and not said.strip(), f"{name}: vk/vk_pack.c compiles without a warning" + (":\n" + said if said.strip() else ""))
    if exe:
        got = subprocess.run([exe, "print"], capture_output=True, text=True, errors="replace").stdout.splitlines()
        want = as_c(report(out), out)
        differ = [(a, b) for a, b in zip(got + [""] * 9, want + [""] * 9) if a != b]
        say(not differ, f"{name}: vk_pack.c reads all {len(want)} lines as pack.py wrote them" + (f": {differ[0]}" if differ else ""))
    return exe


def test_omissions(out):
    # The release and development executables share the ID space. Only the code may disappear.
    names = ("forms_fixture", "scene", "test_fixture", "depth_bits", "finish")
    programs = "".join(f"program {n} vs=full.vert fs={n}.frag\n" for n in names)
    texts = {n + ".frag": FRAG + f"void main() {{ o = vec4(in_uv, {i}.0, 1.0); }}\n" for i, n in enumerate(names)}
    for platform in ("pc", "quest"):
        headers, packs = [], []
        for args in ([], ["--no-tests"]):
            result, said, folder = small(out, "omissions_" + platform, programs, texts, *args, platform=platform)
            if result:
                say(False, said)
                return
            with open(os.path.join(folder, "qvk_programs.h"), "rb") as f:
                headers.append(f.read())
            data = report(folder)
            code = modules(folder, data)
            packs.append({p["name"]: (i, code[p["code"][1]]) for i, p in data["programs"].items()})
        dev, release = packs
        say(headers[0] == headers[1] and dev.keys() == set(names) - {"depth_bits"} and
            release == {n: dev.get(n) for n in ("scene", "finish")},
            f"{platform}: excluding self-tests preserves the header, program numbers and game modules")


def in_c(out):
    print("c")
    test_omissions(out)
    folder = os.path.join(out, "forms_pc")
    if not os.path.isfile(os.path.join(folder, "report.json")):
        build(folder, "pc")
    use = os.path.join(out, "use")
    text = """#include "qvk_programs.h"
int uses (int mode) { qvk_block_forms_mesh b; b.FirstPose = 1; return (int) b.FirstPose + QVK_FORMS_MESH_AT (mode, 1, 0, 0) + (int) sizeof (b) + QVK_FORMS_MESH_MODE_HOLES + (int) QVK_SET_SHADOW_FILTER (2); }
%s
"""
    view = """typedef struct { float FormsMatrix[16], FormsCentre[3], FormsRadius; uint32_t FormsGrid[2], fill%s[2]; float FormsColors[4][4]; } mine_t;
QVK_SAME_AS_FormsView (mine_t)"""
    for std, ext in (("c11", "c"), ("c++20", "cpp")):
        def one(name, more, folder=folder):
            path = f"{use}_{name}.{ext}"
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write(text % more)
            return cc([f"-std={std}", "-Werror", "-fsyntax-only", *includes(folder), path])
        code, said = one("right", view % "")
        say(code == 0, f"qvk_programs.h as {std}, with a struct of our own beside FormsView" + (":\n" + said if code else ""))
        code, said = one("wrong", view.replace("FormsRadius; uint32_t FormsGrid[2]", "FormsRadius; uint32_t extra, FormsGrid[2]") % "")
        hit = re.search(r"forms/view\.glsl: FormsGrid", said)
        say(code != 0 and bool(hit), f"a struct of our own that disagrees is refused as {std}: " + (hit[0] if hit else said[:300]))
        bent = os.path.join(out, "bent")
        os.makedirs(bent, exist_ok=True)
        with open(os.path.join(folder, "qvk_programs.h"), encoding="utf-8") as f:
            h = f.read()
        with open(os.path.join(bent, "qvk_programs.h"), "w", encoding="utf-8", newline="\n") as f:
            f.write(h.replace("    float Scale[3];\n    float Exit;", "    float Exit;\n    float Scale[3];", 1))
        code, said = one("bent", "", bent)
        hit = re.search(r"forms/mesh\.vert: Scale", said)
        say(code != 0 and bool(hit), f"a generated struct that somebody changed is refused as {std}: " + (hit[0] if hit else said[:300]))
    for way in ("forms_pc", "forms_quest_textures_own_settings_baked"):
        if os.path.isfile(os.path.join(out, way, "report.json")):
            exe = read_back(way, os.path.join(out, way))
            if exe and "baked" in way:
                r = report(os.path.join(out, way))
                p = next(k for k, v in r["programs"].items() if v["name"].startswith("forms_mesh MODE=0"))
                size = [subprocess.run([exe, "code", p, "1", w], capture_output=True, text=True).stdout.strip() for w in ("0", str(GLOW | FILTER2), str(GLOW | 3 << 22))]
                baked = {w: r["modulesizes"][c[1]] for w, c in r["programs"][p]["bakes"]}
                plain = r["modulesizes"][r["programs"][p]["code"][1]]
                say(size == [f"code {baked[0]}", f"code {baked[GLOW | FILTER2]}", f"code {plain}"] and max(baked.values()) < plain, f"baked copies: {size[0]} bytes for word 0, {size[1]} for the second, {size[2]} (the one with the constant) for a word without a copy")


# ---- again

def again(out):
    print("again")
    folder, shaders = os.path.join(out, "again"), os.path.join(out, "again_shaders")
    shutil.copytree(SHADERS, shaders, dirs_exist_ok=True)
    code, said, err = build(folder, "pc", "--force", shaders=shaders)
    stamp = os.path.join(folder, "stamp")
    args = ["--platform", "pc", "--out", folder, "--stamp", stamp, "--shaders", shaders]
    say(code == 0, said.strip() or err)
    start = time.perf_counter()
    code, said, _ = run(args)
    say(code == 0 and "nothing changed" in said, f"nothing changed: {time.perf_counter() - start:.2f} s with Python's start: {said.strip()}")
    old = os.path.join(out, "again_old.qvkpack")
    shutil.copyfile(os.path.join(folder, "shaders.qvkpack"), old)
    before = {n: os.stat(os.path.join(folder, n)).st_mtime_ns for n in ("qvk_programs.h", "qvk_pack_data.h", "shaders.qvkpack")}
    exe, said = reader(folder)
    def change(file, what):
        with open(os.path.join(shaders, file), encoding="utf-8") as f:
            text = f.read()
        with open(os.path.join(shaders, file), "w", encoding="utf-8", newline="\n") as f:
            f.write(what(text))
        return text
    # Above the blocks: no line of a text may be in what C compiles.
    for file, stages in (("forms/mesh.vert", 3), ("forms/view.glsl", 9)):
        change(file, lambda t: "// a remark\n" + t)
        code, said, _ = run(args)
        same = all(os.stat(os.path.join(folder, n)).st_mtime_ns == t for n, t in before.items())
        say(code == 0 and f"{stages} compiled" in said and "the same as before" in said and same, f"a remark at the top of {file}: {stages} stages compiled, no file written: {said.strip()}")
    path = os.path.join(shaders, "forms", "tile.frag")
    with open(path, encoding="utf-8") as f:
        text = f.read()
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text.replace("1.0 - ", "2.0 - "))
    code, said, _ = run(args)
    now = {n: os.stat(os.path.join(folder, n)).st_mtime_ns for n in before}
    say(code == 0 and "1 compiled" in said and now["qvk_programs.h"] == before["qvk_programs.h"] and now["qvk_pack_data.h"] != before["qvk_pack_data.h"],
        f"one text changed: one stage compiled, qvk_programs.h stays, qvk_pack_data.h doesn't: {said.strip()}")
    with open(stamp + ".d", encoding="utf-8") as f:
        deps = f.read()
    say(all(n in deps for n in ("programs.txt", "prelude.glsl", "forms/view.glsl", "pack.py")), "the depfile names the list, the prelude, the included text and the tool")
    if exe:
        broken = os.path.join(out, "again_broken.qvkpack")
        with open(old, "rb") as f:
            data = f.read()
        with open(broken, "wb") as f:
            f.write(data[:len(data) // 2])
        r = subprocess.run([exe, "load", os.path.join(folder, "shaders.qvkpack"), broken, old], capture_output=True, text=True).stdout.splitlines()
        loads = [x for x in r if x.startswith("load")]
        say(len(loads) == 3 and loads[0].startswith("load 1") and loads[0][28:] == " forms_tile;" and loads[1].startswith("load 0") and loads[2][28:] == " forms_tile;",
            "a pack loaded while running: only forms_tile changed: " + " / ".join(r))
        # Another block: the running game's structs don't fit any more.
        old = change("forms/big.frag", lambda t: t.replace("{\n    vec4 Weights", "{\n    vec4 Added;\n    vec4 Weights"))
        code, said, err = run(args)
        r = subprocess.run([exe, "load", os.path.join(folder, "shaders.qvkpack")], capture_output=True, text=True).stdout.splitlines()
        say(code == 0 and r[-1].startswith("load 0") and "build it again" in r[0], "a pack with another block is refused: " + " / ".join(r) + err)
        change("forms/big.frag", lambda t: old)
        run(args)
    # --only: checks, and leaves the pack alone.
    before = pack.file_state([os.path.join(folder, n) for n in (*before, "stamp")])
    change("forms/tile.frag", lambda t: t.replace("2.0 - ", "3.0 - "))
    broken = change("forms/big.frag", lambda t: t.replace("vec3 sum", "vce3 sum"))
    first, second = run([*args, "--only", "forms_tile"]), run([*args, "--only", "forms_(tile|big)"])
    say(first[0] == 0 and "1 stages compiled" in first[1] and second[0] == 1 and "forms/big.frag:16: error" in second[2] and pack.file_state(before) == before,
        f"--only: one program is right while another is wrong, and no pack is made: {first[1].strip()} / {second[2].strip().splitlines()[0]}")
    say(run([*args, "--only", "nothing"])[0] == 1, "--only with a name that no program has is an error")
    # A mistake somewhere: what did compile needn't again.
    change("prelude.glsl", lambda t: t + "// changed\n")
    first = run(args)
    change("forms/big.frag", lambda t: broken)
    second = run(args)
    say(first[0] == 1 and second[0] == 0 and " 1 compiled" in second[1], f"all compiled anew with a mistake in one text: after it is mended, one stage is: {second[1].strip()}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("what", nargs="*", choices=["forms", "faults", "c", "again", "list", "all", []])
    ap.add_argument("--out", default=os.path.join(REPO, "build", "pack_check"))
    ap.add_argument("--dump")
    ap.add_argument("--jobs", type=int, default=6)
    args = ap.parse_args()
    what = args.what or ["forms", "faults", "c", "again"]
    out = os.path.abspath(args.out)
    os.makedirs(out, exist_ok=True)
    start = time.perf_counter()
    if "forms" in what:
        forms(out)
    if "faults" in what:
        faults(out, args.jobs)
    if "c" in what:
        in_c(out)
    if "again" in what:
        again(out)
    import pack_check_all
    if "list" in what:
        pack_check_all.check_list(args.dump, say)
    if "all" in what:
        pack_check_all.check(out, args.dump, args.jobs, say, build, report, read_back)
    print(f"pack_check: {'PASSED' if not failed else f'FAILED, {len(failed)} wrong'} ({time.perf_counter() - start:.0f} s)")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
