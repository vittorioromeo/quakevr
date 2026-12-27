#!/usr/bin/env python3
"""pack.py -- the shader pack: Quake/shaders/programs.txt and the texts beside it into SPIR-V, checked, for one platform.

    python Misc/quakevr/vulkan/pack.py --platform pc|quest --out <folder> --stamp <file>

Into <folder>: qvk_programs.h (ids, blocks as C structs; the same on every platform), qvk_pack_data.h (puts shaders.qvkpack into
vk/vk_pack.c), shaders.qvkpack, and cache.bin (what was compiled: only what changed is compiled again). A file whose content stays
isn't written. The stamp is touched at the end; <stamp>.d lists what was read (a Makefile's rule, for Ninja's depfile).
Anything wrong with a text: `Quake/shaders/bloom/down.frag:12: error: ...` and exit code 1; cache.bin alone is written then.
It needs glslc (the Vulkan SDK's, the NDK's; Linux: the packages shaderc or glslc) or glslangValidator (Linux: glslang, glslang-tools), and
spirv-val (the SDK's; Linux: spirv-tools). Without spirv-val, as in the Flatpak's SDK, it says so and packs what every other build has checked.
A shader changed while the game runs: the same command again, then vk_pack_load (vk/vk_pack.h) on the new shaders.qvkpack.
Both packs are SPIR-V 1.3 for Vulkan 1.1 (docs/vr-port/vulkan/DECISIONS.md, 4), and the Quest's asks for no more than all Quests have.

Options: --shaders <folder>       other texts (default Quake/shaders)
         --only <regex>           checks these programs alone, while others are still wrong: makes no pack and no header
         --no-tests               omit the developer self-test modules, preserving program numbers and the C interface
         --ship                   the PC's pack without the code that is `only quest` (else it is there: -vkmobile runs the Quest's path)
         --textures table|own     a block's textures from the table (default), or as samplers in a set of the draw's own, 3
         --settings constant|baked  the settings as a specialisation constant (default), or also a copy of the code for each `bake` word
         --report <json>          everything known of each program
         --converted              test the historical GL corpus, with its old view layouts and per-eye fields
         --jobs N, --force (compile all again)

programs.txt (# starts a comment):
    setting NO_PARALLAX 0                       bit 0 of the settings word: QVR_NO_PARALLAX in a text, QVK_SET_NO_PARALLAX in C
    setting SHADOW_FILTER 22 2                  two bits from 22 on: QVR_SHADOW_FILTER is their value, QVK_SET_SHADOW_FILTER(n) in C
    bake quest 0x141 0x40                       words that --settings baked makes copies for
    program bloom_down vs=common/fullscreen.vert fs=bloom/down.frag     (or cs=; a program that only writes depth has no fs)
        define NAME [value]                     for its texts; or only where an axis has a value: define NAME 1 if MODE=solid
        axis MODE solid alphatest water         a text gets MODE 0, 1 or 2 and MODE_SOLID 0, ...; C gets QVK_BLOOM_DOWN_AT(mode, ...)
        axis MARKS 0 1
        only quest DIRECT 0 1                   an axis that is always 0 on the other platform
        only quest                              the whole program is for one platform; what is `only pc` has no code in the Quest's pack
        without MODE=water MARKS=1              a combination that isn't there; its number stays free
"""
import argparse
import collections
import concurrent.futures
import hashlib
import itertools
import json
import os
import pickle
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", "..", ".."))
sys.path[:0] = [HERE, os.path.join(HERE, "..")]
import pack_spirv  # noqa: E402

FORMAT = 1  # of shaders.qvkpack: vk_pack.c has the same number
PLATFORMS = ("pc", "quest")
STAGES = ("vs", "fs", "cs")
GLSLC_STAGE = {"vs": "vertex", "fs": "fragment", "cs": "compute"}
PUSH_LIMIT = 128
STORES = 16  # set 2: storage images from here on
TEXTURE_SET = 3  # --textures own: a block's textures, in its order
KINDS = ("2d", "array", "cube", "3d")
NUMBERS = ("float", "int", "uint")
MS, SHADOW = 1, 2
UNUSED = 255
WHOLE_WORD = 0xFFFFFFFF
TARGET = "vulkan1.1"  # both platforms': the PC runs what the headsets run
# SPIR-V's capabilities for gl_Layer and gl_ViewportIndex out of a vertex shader (VK_EXT_shader_viewport_index_layer): the Quest Pro and the Quest 2 lack it.
VIEWPORT_INDEX = {69, 70, 5254}
# What a Quest's module may ask for: what every device has (Matrix, Shader, InputAttachment, Sampled1D, Image1D, SampledBuffer, ImageBuffer, ImageQuery, DerivativeControl), and by the features
# of DESIGN.md, section 8: Geometry (gl_PrimitiveID), ClipDistance, SampleRateShading, StorageImageExtendedFormats, DrawParameters, MultiView, ShaderNonUniform, RuntimeDescriptorArray,
# SampledImageArrayNonUniformIndexing.
QUEST_HAS = {0, 1, 40, 43, 44, 46, 47, 50, 51, 2, 32, 35, 49, 4427, 4439, 5301, 5302, 5307}

# The view's numbers, as in vk/qvk.h (compared with it), and what each image is.
VIEW_BLOCKS = "FRAME CULL OWN RETRO BOUGHS EYES WET TEMPORAL".split()
VIEW_STORAGES = "LIGHTS SHADOWFACES DECALS DECALGRID DECALREACH PERMDECALS HOLES".split()
VIEW_IMAGES = [("SHADOWS", "2d", "float", SHADOW), ("SHADOWS_STATIC", "2d", "float", SHADOW), ("CLUSTERS", "3d", "uint", 0), ("LIGHTMAP", "2d", "float", 0),
               ("LIGHTDIRS", "2d", "float", 0), ("DLIGHTMAP", "2d", "float", 0), ("OPAQUE_SCENE", "array", "float", 0), ("DISTANCES", "array", "float", 0),
               ("LIQUID_VOLUME", "3d", "float", 0), ("SUN_VOLUME", "3d", "float", 0), ("SUN_DUST", "3d", "float", 0), ("DETAIL", "array", "float", 0),
               ("DECAL_ATLAS", "2d", "float", 0), ("PERMDECAL_ATLAS", "array", "float", 0), ("WOUNDS", "array", "float", 0), ("WOUNDS_FINE", "array", "float", 0),
               ("WOUNDS_BLOOD", "array", "float", 0), ("ENV_CUBE", "cube", "float", 0), ("LIQUID_CUBE", "cube", "float", 0), ("PORTALS", "array", "float", 0),
               ("GATE_PICTURE", "2d", "float", 0), ("RAIN_MAP", "2d", "int", 0), ("BOUGH_MAP", "2d", "float", 0)]

TABLE_FORMS = {"2D": ("sampler2D", "2d", "float", 0), "ARRAY": ("sampler2DArray", "array", "float", 0), "CUBE": ("samplerCube", "cube", "float", 0),
               "3D": ("sampler3D", "3d", "float", 0), "MS": ("sampler2DMS", "2d", "float", MS), "MS_ARRAY": ("sampler2DMSArray", "array", "float", MS),
               "U2D": ("usampler2D", "2d", "uint", 0), "I2D": ("isampler2D", "2d", "int", 0), "U3D": ("usampler3D", "3d", "uint", 0),
               "2D_SHADOW": ("sampler2DShadow", "2d", "float", SHADOW), "2D_MIXED": ("sampler2D", "2d", "float", 0)}

# What a text may not name, and what stands for it.
FORBIDDEN = {
    "gl_FragCoord": "QVR_FRAGCOORD (a pass into the headset's own image is drawn upside down)",
    "dFdy": "QVR_DFDY (a pass into the headset's own image is drawn upside down)", "dFdyFine": "QVR_DFDY", "dFdyCoarse": "QVR_DFDY",
    "gl_InstanceID": "QVR_INSTANCE, or gl_InstanceIndex, which has the draw's first instance in it", "gl_VertexID": "gl_VertexIndex",
    "gl_DrawIDARB": "gl_DrawID", "gl_BaseInstanceARB": "gl_BaseInstance", "gl_BaseVertexARB": "gl_BaseVertex",
    "gl_ViewID_OVR": "QVR_VIEW", "gl_ViewIndex": "QVR_VIEW", "gl_ClipDistance": "QVR_CLIP(plane, distance)", "gl_CullDistance": "QVR_CLIP(plane, distance)",
    "gl_DepthRange": "a number: the depth range is a state of the draw", "gl_LastFragDepthARM": "subpassLoad (QvrTileDepth), with QVR_TILE_READS",
    "gl_LastFragData": "subpassLoad (QvrTileColor), with QVR_TILE_READS", "gl_LastFragColorARM": "subpassLoad (QvrTileColor), with QVR_TILE_READS",
    "gl_PointCoord": "nothing: no points are drawn", "gl_SamplePosition": "nothing: its rows turn over in a flipped pass", "interpolateAtOffset": "nothing: its rows turn over in a flipped pass",
    "gl_FragColor": "an `out` with a location", "mediump": "QVR_MP: it is empty in the PC's pack", "lowp": "QVR_MP: it is empty in the PC's pack", "precision": "QVR_MP at each value",
    "push_constant": "QVR_BLOCK", "constant_id": "a `setting` line in programs.txt: nobody would set this one", "subpassInput": "QVR_TILE_READS",
}
# A C struct can't have these as field names: words of C and C++, and what windows.h makes of others.
C_WORDS = set("""alignas alignof and asm auto bool break case catch char class const constexpr continue default delete do double else enum explicit extern false float for friend goto if inline int
long mutable namespace near far new not operator or private protected public register restrict return short signed sizeof static struct switch template this throw true try typedef typename union unsigned
using virtual void volatile while small interface near far""".split())

# The names that the prelude declares itself; own_textures adds the QvrS_ ones.
PRELUDE_NAME = re.compile(r"Qvr(Eyes|Block|TileColor|TileDepth|Smp|SmpShadow|S_\w+|T(2D|Array|Cube|3D|MS|MSArray|U2D|I2D|U3D))")
PRELUDE_FIELD = re.compile(r"Qvr(ViewProj|EyePos|Target)")  # QvrEyes'
PRELUDE_AT = {"QvrEyes": (0, VIEW_BLOCKS.index("EYES")), "QvrBlock": (2, 31), "QvrTileColor": (2, 24), "QvrTileDepth": (2, 25), "QvrSmp": (1, 1), "QvrSmpShadow": (1, 1)}


def is_prelude(name, where, binding):
    """Whether what has one of the prelude's names is the prelude's own."""
    if name in PRELUDE_AT:
        return PRELUDE_AT[name] == (where, binding)
    return where == TEXTURE_SET if name.startswith("QvrS_") else (where, binding) == (1, 0)


Program = collections.namedtuple("Program", "name files line defines axes only without base count")
Axis = collections.namedtuple("Axis", "name values words only")


class Bad(Exception):
    """A text or programs.txt is wrong; its message has the place."""


# ---- programs.txt

class List:
    def __init__(self, path, shown):
        self.programs, self.settings, self.bakes = [], {}, {p: [] for p in PLATFORMS}
        self.errors = []
        used, at, names = 0, None, set()

        def bad(n, what):
            self.errors.append(f"{shown}:{n}: error: {what}")

        def close():
            nonlocal at
            if at:
                count = 1
                for a in at["axes"]:
                    count *= len(a.values)
                base = self.programs[-1].base + self.programs[-1].count if self.programs else 1  # 0 is no program
                self.programs.append(Program(at["name"], at["files"], at["line"], at["defines"], at["axes"], at["only"], at["without"], base, count))
                at = None

        with open(path, encoding="utf-8") as f:
            lines = f.read().splitlines()
        for n, line in enumerate(lines, 1):
            words = line.split("#", 1)[0].split()
            if not words:
                continue
            what, rest = words[0], words[1:]
            if what == "setting":
                if len(rest) not in (2, 3) or not all(r.isdigit() for r in rest[1:]) or not re.fullmatch(r"[A-Z]\w*", rest[0]):
                    bad(n, "setting NAME bit [width]")
                    continue
                bit, width = int(rest[1]), int(rest[2]) if len(rest) > 2 else 1
                mask = ((1 << width) - 1) << bit
                if rest[0] in self.settings or bit + width > 32 or width < 1:
                    bad(n, f"setting {rest[0]}: there twice, or past the word's 32 bits")
                elif used & mask:
                    bad(n, f"setting {rest[0]}: bits of the settings word that another one has")
                else:
                    used |= mask
                    self.settings[rest[0]] = (bit, width)
            elif what == "bake":
                try:
                    if rest[0] not in PLATFORMS:
                        raise ValueError
                    self.bakes[rest[0]] += [int(w, 0) for w in rest[1:]]
                except (ValueError, IndexError):
                    bad(n, "bake pc|quest word ...")
            elif what == "program":
                close()
                files = dict(r.split("=", 1) for r in rest[1:] if "=" in r)
                if not rest or not re.fullmatch(r"[a-z][a-z0-9_]*", rest[0]) or len(files) != len(rest) - 1 or set(files) not in ({"vs", "fs"}, {"vs"}, {"cs"}):
                    bad(n, "program name vs=file [fs=file], or cs=file")
                    continue
                if rest[0] in names:
                    bad(n, f"program {rest[0]} is there twice")
                    continue
                names.add(rest[0])
                at = dict(name=rest[0], files=files, line=n, defines=[], axes=[], only=None, without=[])
            elif at is None:
                bad(n, f"`{what}`: before any program, or after a broken one")
            elif what in ("define", "without") and rest:
                name, where = rest[0], rest
                if what == "define":
                    rest, where = (rest[:rest.index("if")], rest[rest.index("if") + 1:]) if "if" in rest else (rest, None)
                pairs = dict(w.split("=", 1) for w in where or () if "=" in w)
                axes = {a.name: a for a in at["axes"]}
                if where is not None and (not where or len(pairs) != len(where) or any(k not in axes or v not in axes[k].values for k, v in pairs.items())):
                    bad(n, f"{'define NAME [value] if' if what == 'define' else what} AXIS=value ...: of the axes above it")
                elif what == "without":
                    at["without"].append(pairs)
                elif name in axes or any(d[0] == name and not (d[2] and pairs) for d in at["defines"]):
                    bad(n, f"{name} is there twice")
                else:
                    at["defines"].append((name, " ".join(rest[1:]) or "1", pairs))
            elif what == "axis" or (what == "only" and len(rest) > 1):
                only = None
                if what == "only":
                    only, rest = rest[0], rest[1:]
                    if only not in PLATFORMS:
                        bad(n, "only pc|quest [AXIS value ...]")
                        continue
                values = rest[1:]
                numbers = all(v.isdigit() for v in values)
                if len(values) < 2 or not re.fullmatch(r"[A-Z]\w*", rest[0]) or (numbers and [int(v) for v in values] != list(range(len(values)))):
                    bad(n, f"{what}: a name in capitals and two values or more; as numbers they are 0 1 2 ...")
                elif rest[0] in [d[0] for d in at["defines"]] or any(a.name == rest[0] for a in at["axes"]):
                    bad(n, f"{rest[0]} is there twice")
                else:
                    at["axes"].append(Axis(rest[0], values, not numbers, only))
            elif what == "only" and len(rest) == 1 and rest[0] in PLATFORMS:
                at["only"] = rest[0]
            else:
                bad(n, f"`{what}`: not known, or nothing after it")
        close()
        if self.programs and self.programs[-1].base + self.programs[-1].count > 0xFFFF:
            self.errors.append(f"{shown}: error: over 65535 programs")

    def variants(self, p):
        """(number, {axis: value}, the platform it is for or None) of each combination that is there."""
        for i, values in enumerate(itertools.product(*(range(len(a.values)) for a in p.axes))):
            chosen = {a.name: a.values[v] for a, v in zip(p.axes, values)}
            if any(all(chosen[k] == v for k, v in w.items()) for w in p.without):
                continue
            only = p.only
            for a, v in zip(p.axes, values):
                if a.only and v:
                    only = a.only if only in (None, a.only) else "nobody"
            if only != "nobody":
                yield p.base + i, dict(zip((a.name for a in p.axes), values)), only


def defines_of(p, chosen):
    """A program's `define` lines that hold for these values of its axes ({axis: number})."""
    words = {a.name: a.values[chosen[a.name]] for a in p.axes}
    return {name: value for name, value, where in p.defines if all(words[k] == v for k, v in where.items())}


# ---- texts

def without_comments(text):
    return re.sub(r"//[^\n]*|/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S)


class Text:
    """A stage's text with its includes in place: lines of (file, number, line without comments), a file by its path in the folder."""
    def __init__(self, root, name, shown, asked):
        self.root, self.shown, self.files, self.lines, self.errors, once = root, shown, [], [], [], set()
        out = []

        def read(name, seen, asked):
            path = os.path.join(root, name)
            try:
                with open(path, encoding="utf-8") as f:
                    raw = f.read()
            except (OSError, UnicodeDecodeError) as e:
                self.errors.append(f"{asked}: error: {name}: {e.strerror if isinstance(e, OSError) else 'not UTF-8'}")
                return
            if name not in self.files:
                self.files.append(name)
            label = shown(name)
            out.append(f'#line 1 "{label}"')
            clean = without_comments(raw).split("\n")
            for n, (line, bare) in enumerate(zip(raw.split("\n"), clean), 1):
                m = re.match(r'\s*#\s*include\s+"([^"]+)"', bare)
                if m:
                    beside = os.path.normpath(os.path.join(os.path.dirname(name), m[1])).replace("\\", "/")
                    inner = beside if os.path.isfile(os.path.join(root, beside)) else m[1]
                    if inner in seen:
                        self.errors.append(f"{label}:{n}: error: {inner} includes itself")
                    elif inner not in once:
                        read(inner, seen + [inner], f"{label}:{n}")
                    out.append(f'#line {n + 1} "{label}"')
                    continue
                if re.match(r"\s*#\s*pragma\s+once\b", bare):
                    once.add(name)
                    line = ""
                out.append(line)
                self.lines.append((name, n, bare))

        read(name, [name], asked)
        self.name, self.text = name, "\n".join(out) + "\n"
        self.words = set(re.findall(r"[A-Za-z_]\w*", "\n".join(line for _, _, line in self.lines)))
        self.check()
        whole = "\n".join(line for _, _, line in self.lines)
        block = re.search(r"\bQVR_BLOCK\s*\{(.*?)\n?\s*\}", whole, re.S)
        self.textures = dict((n, a) for n, a in re.findall(r"\bQVR_TEX\s+(\w+)\s*(\[[^\]]*\])?\s*;", block[1])) if block else {}

    def check(self):
        for name, n, line in self.lines:
            def bad(what):
                self.errors.append(f"{self.shown(name)}:{n}: error: {what}")
            for w in re.findall(r"[A-Za-z_]\w*", line):
                if w in FORBIDDEN:
                    bad(f"{w}: use {FORBIDDEN[w]}" if not FORBIDDEN[w].startswith("nothing") else f"{w}: {FORBIDDEN[w][9:]}")
            if re.match(r"\s*#\s*(version|extension)\b", line):
                bad(f"{line.strip().split()[0]}: the prelude has them")
            m = re.search(r"\blayout\s*\(([^)]*)\)", line)
            if m and re.search(r"\b(set|binding|input_attachment_index)\s*=", m[1]):
                bad("a set or a binding of its own: use QVR_BLOCK, QVR_VIEW_BLOCK, QVR_VIEW_BUFFER, QVR_VIEW_IMAGE, QVR_BUFFER or QVR_STORE")

    def find(self, name):
        """(file, line) where a name is declared, as well as that can be seen."""
        if PRELUDE_NAME.fullmatch(name) or PRELUDE_FIELD.fullmatch(name):
            return "prelude.glsl", 1
        first = None
        for file, n, line in self.lines:
            if re.search(rf"\b{re.escape(name)}\b", line):
                if re.search(rf"^\s*(layout|QVR_|flat|in\b|out\b|uniform|buffer|struct|\w+\s+{re.escape(name)}\s*[;\[])", line):
                    return file, n
                first = first or (file, n)
        return first or (self.name, 1)

    def place(self, name):
        file, n = self.find(name)
        return f"{self.shown(file)}:{n}"

    def home(self, name):
        """The file alone, for qvk_programs.h: with a line in it, a remark in a text would compile every C file again."""
        return self.find(name)[0]


def own_textures(text, fields):
    """The text with its block's textures as samplers of their own (set 3). Indices from records stay the table's.
    The numbers here are not the last ones: which fields a block really has shows when #if is done (compile_one)."""
    seen, order = {}, list(fields)

    def one(m):
        form, field = m[1], m[2]
        if form not in TABLE_FORMS or field not in fields:
            return m[0]
        seen.setdefault(field, form)
        return f"QvrS_{field}"

    def index(m):  # (2D_MIXED: it differs inside one draw)
        return f"[nonuniformEXT({m[3][1:-1]})]" if m[3] and m[1] == "2D_MIXED" else m[3]
    out = []
    for line in text.split("\n"):  # (`#define Scene QVR_2D(Scene_)` is a line too)
        out.append(re.sub(r"\bQVR_(2D_SHADOW|2D_MIXED|MS_ARRAY|2D|ARRAY|CUBE|3D|MS|U2D|I2D|U3D)\s*\(\s*(\w+)\s*(?=[)\[])((?:\[[^\]]*\])?)\s*\)", lambda m: one(m) + (index(m) if m[2] in seen else ""), line))
    head = "".join(f"layout(set = {TEXTURE_SET}, binding = {order.index(f)}) uniform {TABLE_FORMS[form][0]} QvrS_{f}{fields[f]};\n" for f, form in seen.items())
    return head + "\n".join(out)


# ---- compiling

def find_sdk():
    """Prefer a matched compiler and validator. Explicit SDKs, PATH and the NDK take priority."""
    exe = ".exe" if os.name == "nt" else ""
    folders = []
    for key in ("VULKAN_SDK", "QVR_VULKAN_SDK"):
        if os.environ.get(key):
            folders += [os.path.join(os.environ[key], d) for d in ("Bin", "bin")]
    on_path = shutil.which("glslc")
    if on_path:
        folders.append(os.path.dirname(on_path))
    for root in (os.environ.get("ANDROID_NDK_HOME"), os.environ.get("ANDROID_NDK_ROOT"), os.environ.get("ANDROID_NDK")):
        if root and os.path.isdir(os.path.join(root, "shader-tools")):
            folders += [os.path.join(root, "shader-tools", d) for d in os.listdir(os.path.join(root, "shader-tools"))]
    if os.name == "nt":
        from qvr_paths import KIT_VULKAN_SDK
        folders.append(os.path.join(KIT_VULKAN_SDK, "Bin"))
    for d in folders:
        if all(os.path.isfile(os.path.join(d, t + exe)) for t in ("glslc", "spirv-val")):
            return {t: os.path.join(d, t + exe) for t in ("glslc", "spirv-val", "spirv-opt")}
    sdk = {t: shutil.which(t) or "" for t in ("glslc", "glslangValidator", "spirv-val", "spirv-opt")}
    if sdk["glslc"] or sdk["glslangValidator"]:
        return sdk
    raise SystemExit("pack.py: error: no shader compiler: glslc and spirv-val are neither in VULKAN_SDK (" + (os.environ.get("VULKAN_SDK") or "not set") +
                     "), QVR_VULKAN_SDK, the PATH nor the NDK's shader-tools, and the PATH has no glslangValidator.\n"
                     "Install the Vulkan SDK (https://vulkan.lunarg.com; its core is enough) or point VULKAN_SDK at one.\n"
                     "Linux: Arch `shaderc spirv-tools`, Debian and Ubuntu `glslc spirv-tools`, Fedora `glslc spirv-tools`; `glslang` (Debian: `glslang-tools`) does for glslc.\n"
                     "Or a finished pack of the same sources: cmake -DQVR_VK_PACK_FROM=<the folder qvr_shaders of a build that has one>.")


def run(cmd, data):
    return subprocess.run(cmd, input=data, capture_output=True, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))


def glslang(sdk, stage, source):
    """What glslc does, by glslangValidator: the same compiler, asked by files. Its messages in glslc's form."""
    with tempfile.TemporaryDirectory(prefix="qvkpack") as d:
        text, made = os.path.join(d, "text"), os.path.join(d, "code")
        with open(text, "wb") as f:
            f.write(source.encode())
        r = run([sdk["glslangValidator"], "-V", "--quiet", "--target-env", TARGET, "-S", {"vs": "vert", "fs": "frag", "cs": "comp"}[stage], "-o", made, text], b"")
        said = []
        everything = (r.stdout + b"\n" + r.stderr).decode("utf-8", "replace").strip()  # (which of the two has the errors depends on --quiet)
        for line in everything.splitlines():
            m = re.match(r"(ERROR|WARNING): (.+:\d+): (.*)", line)
            if m:
                said.append(f"{m[2]}: {m[1].lower()}: {m[3]}")
        code = b""
        if not r.returncode and os.path.isfile(made):
            with open(made, "rb") as f:
                code = f.read()
        return code, "\n".join(said) or ("" if code else everything or "glslangValidator gave nothing")


def compile_stage(sdk, stage, source, bake):
    """(SPIR-V or None, what the compiler said). glslc's way reads and writes pipes: no files."""
    if sdk["glslc"]:
        r = run([sdk["glslc"], f"-fshader-stage={GLSLC_STAGE[stage]}", f"--target-env={TARGET}", "-O0", "-o", "-", "-"], source.encode())
        code, said = b"" if r.returncode else r.stdout, r.stderr.decode("utf-8", "replace").strip()
    else:
        code, said = glslang(sdk, stage, source)
    if not code:
        return None, said or "glslc gave nothing"
    if bake:  # a constant word's branches go, as #if would have it
        r = run([sdk["spirv-opt"], f"--target-env={TARGET}", "--scalar-block-layout", "--eliminate-dead-branches", "--merge-blocks", "--eliminate-dead-functions", "--eliminate-dead-variables",
                 "--eliminate-dead-const", "-", "-o", "-"], code)
        if r.returncode or not r.stdout:
            return None, "spirv-opt: " + r.stderr.decode("utf-8", "replace").strip()
        code = r.stdout
    if not sdk["spirv-val"]:
        return code, said
    r = run([sdk["spirv-val"], "--target-env", TARGET, "--scalar-block-layout", "--uniform-buffer-standard-layout", "-"], code)
    if r.returncode:
        return None, "spirv-val: " + (r.stderr + r.stdout).decode("utf-8", "replace").strip()
    return code, said


# One stage: the text, its defines, whether the settings are baked in.
class Stage:
    def __init__(self, key, stage, text, source, big_source, bake, who):
        self.key, self.stage, self.text, self.source, self.big_source, self.bake, self.who = key, stage, text, source, big_source, bake, who
        self.code = self.info = None


def textures_of(block, text):
    """A compiled block's fields that are textures, in its order: the order of their bindings in a set of their own."""
    return [name for name, _, _ in block["type"][2] if name in text.textures] if block else []


def compile_one(sdk, s):
    """Fills what the cache keeps: the code without names, and what it says of itself. Or errors."""
    code, said = compile_stage(sdk, s.stage, s.source, s.bake)
    if code is None:
        return None, None, said
    info = pack_spirv.reflect(code)
    if info["block"] and pack_spirv.size_of(info["block"]["type"]) > PUSH_LIMIT:
        code, said = compile_stage(sdk, s.stage, s.big_source, s.bake)
        if code is None:
            return None, None, said
        info = pack_spirv.reflect(code)
    if any(b["name"].startswith("QvrS_") for b in info["bindings"]):
        code = pack_spirv.rebound(code, {f"QvrS_{f}": k for k, f in enumerate(textures_of(info["block"], s.text))})
        info = pack_spirv.reflect(code)
    for b in info["bindings"]:  # --textures own: the fields' samplers
        if b["name"].startswith("QvrS_"):
            info["textures"].append([b["name"][5:], [[b["kind"], b["number"], b["flags"]]]])
    return pack_spirv.stripped(code), info, said


# ---- the checks of one stage, of a program, of the whole pack

def type_name(t):
    if t[0] == "a":
        return f"{type_name(t[3])}[{t[1] or ''}]"
    if t[0] == "s":
        return t[1]
    _, scalar, bits, rows, columns = t[:5]
    if columns > 1:
        return f"mat{columns}" if rows == columns else f"mat{columns}x{rows}"
    return scalar if rows == 1 else {"float": "", "int": "i", "uint": "u", "bool": "b"}[scalar] + f"vec{rows}"


def differs(a, b):
    """The first field that two blocks don't share, or None."""
    for x, y in itertools.zip_longest(a[2], b[2]):
        if x is None or y is None:
            return (x or y)[0], "only one has it"
        if x[0] != y[0] or x[1] != y[1]:
            return y[0], f"`{type_name(x[2])} {x[0]}` at {x[1]} here, `{type_name(y[2])} {y[0]}` at {y[1]} there"
        if x[2] != y[2]:
            return y[0], f"{type_name(x[2])} here, {type_name(y[2])} there"
    return None


# What each eye has its own of. A copy in another block would be one eye's: both would be drawn with it.
EACH_EYES = ("ViewProj", "EyePos", "FrameViewProj", "FrameEyePos")


def members_of(t):
    """The names of a type's members, and of theirs."""
    while t[0] == "a":
        t = t[3]
    return [n for m in t[2] for n in (m[0], *members_of(m[2]))] if t[0] == "s" else []


def check_stage(s, bad, settings, converted=False):
    """The bindings against the prelude's, the textures against their fields. Errors go to bad(place, what). settings: programs.txt's."""
    info, place = s.info, s.text.place
    slots = {}
    for b in info["bindings"]:
        where, n, what, name = b["set"], b["binding"], b["what"], b["name"]
        shown = f"{name}: set {where}, binding {n}"
        if PRELUDE_NAME.fullmatch(name):
            if not is_prelude(name, where, n):
                bad(next((f"{s.text.shown(f)}:{k}" for f, k, line in s.text.lines if re.search(rf"\b{name}\b", line)), place(name)), f"{shown}: the prelude has that name, for another place")
            continue
        if where == 0 and what == "uniform":
            if n >= len(VIEW_BLOCKS):
                bad(place(name), f"{shown}: QVR_VIEW_BLOCK({n}): there are {len(VIEW_BLOCKS)} (QVR_VB_*)")
            elif PRELUDE_AT["QvrEyes"] == (where, n):
                bad(place(name), f"{shown}: the prelude's QvrEyes has that one")
        elif where == 0 and what == "buffer":
            if not 8 <= n < 8 + len(VIEW_STORAGES):
                bad(place(name), f"{shown}: QVR_VIEW_BUFFER({n - 8}): there are {len(VIEW_STORAGES)} (QVR_VS_*)")
        elif where == 0 and what == "sampled":
            if not 16 <= n < 16 + len(VIEW_IMAGES):
                bad(place(name), f"{shown}: QVR_VIEW_IMAGE({n - 16}): there are {len(VIEW_IMAGES)} (QVR_VI_*)")
            else:
                image = VIEW_IMAGES[n - 16]
                flags = (MS if "ms" in b["flags"] else 0) | (SHADOW if "shadow" in b["flags"] else 0)
                if (b["kind"], b["number"]) != image[1:3] or (flags & MS) or (flags & SHADOW and not image[3] & SHADOW) or b["count"] != 1:
                    bad(place(name), f"{name}: the view's image {image[0]} is a {kind_name(*image[1:])}, not a {kind_name(b['kind'], b['number'], flags)}")
        elif where == 2 and what == "buffer":
            if n >= STORES:
                bad(place(name), f"{shown}: QVR_BUFFER({n}): 0 to {STORES - 1}")
        elif where == 2 and what == "store":
            if not STORES <= n < STORES + 8:
                bad(place(name), f"{shown}: QVR_STORE({n - STORES}, ...): 0 to 7")
        else:
            bad(place(name), f"{shown}: a {what} has no place there: use the prelude's forms")
        other = slots.setdefault((where, n), name)
        if other != name:
            bad(place(name), f"{shown}: {other} has that one")
    # The converted GL dump tests compilation only. It still carries the original per-eye
    # copies, including those in draw blocks. Every live Vulkan variant must use QvrEyes.
    if not converted:
        for t in [b["type"] for b in info["bindings"] if b["what"] in ("uniform", "buffer") and not is_prelude(b["name"], b["set"], b["binding"])] + ([info["block"]["type"]] if info["block"] else []):
            for name in sorted({*members_of(t)} & {*EACH_EYES}):
                bad(place(name), f"{name}: each eye has its own, in the prelude's QvrEyes: use common/stereo_views.glsl's {name.removeprefix('Frame')}, or name another view's otherwise")
    fields = {f[0]: f for f in info["block"]["type"][2]} if info["block"] else {}
    for name, kinds in info["textures"]:
        if name not in s.text.textures:
            bad(place(name), f"{name}: used as a texture: declare it QVR_TEX, so that it is known as one")
        if len(kinds) > 1:
            bad(place(name), f"{name}: sampled as " + " and as ".join(kind_name(k, n, (MS if "ms" in f else 0) | (SHADOW if "shadow" in f else 0)) for k, n, f in kinds))
    for name, (_, _, t) in fields.items():
        if name in C_WORDS:
            bad(place(name), f"{name}: a word of C, C++ or windows.h, and the block is a C struct as well: name it otherwise")
        if name in s.text.textures and (t[3] if t[0] == "a" else t)[1:4] != ["uint", 32, 1]:
            bad(place(name), f"{name}: a QVR_TEX is a uint")
    for n, name in info["constants"]:
        bad(place(name), f"{name}: specialisation constant {n}: nobody sets it")
    strange = info["settings"] & ~sum(((1 << width) - 1) << bit for bit, width in settings.values())
    if strange and info["settings"] != WHOLE_WORD:
        asks = [(any(f"QVR_{n}" in line for n in settings), f"{s.text.shown(f)}:{k}") for f, k, line in s.text.lines if re.search(r"\bQVR_SETTINGS\b", line)]
        bad(min(asks, key=lambda a: a[0])[1] if asks else place("QVR_SETTINGS"),
            "QVR_SETTINGS: bit " + ", ".join(str(b) for b in range(32) if strange >> b & 1) + ": no `setting` line of programs.txt has it: nobody would set it")
    for v in info["inputs"] + info["outputs"]:
        if v["location"] is None:
            bad(place(v["name"]), f"{v['name']}: no location")


def kind_name(kind, number, flags):
    return {"int": "i", "uint": "u"}.get(number, "") + "sampler" + {"2d": "2D", "array": "2DArray", "cube": "Cube", "3d": "3D"}.get(kind, kind) + ("MS" if flags & MS else "") + ("Shadow" if flags & SHADOW else "")


def slots_of(t):
    if t[0] == "a":
        return t[1] * slots_of(t[3])
    return t[4] if t[0] == "n" else sum(slots_of(m[2]) for m in t[2])


def check_pair(vs, fs, bad):
    """What the vertex stage hands over is what the fragment stage takes."""
    given = {}
    for v in vs.info["outputs"]:
        if v["location"] is not None:
            for k in range(slots_of(v["type"])):
                given.setdefault(v["location"] + k, []).append((v, k))
    for v in fs.info["inputs"]:
        if v["location"] is None:
            continue
        there = [o for o, k in given.get(v["location"], []) if k == 0 and o["component"] == v["component"]]
        if not given.get(v["location"]):
            bad(fs.text.place(v["name"]), f"{v['name']}: location {v['location']}: {vs.text.name} writes nothing there")
        elif not there or there[0]["type"] != v["type"]:
            o = given[v["location"]][0][0]
            bad(fs.text.place(v["name"]), f"{v['name']}: location {v['location']} is a {type_name(v['type'])} here, and in {vs.text.place(o['name'])} `{o['name']}` is a {type_name(o['type'])}")


# The Quest's driver breaks (no error, wrong picture) on a varying above location 26; above 14 it costs, so those are named (DESIGN.md, section 5).
LAST_VARYING, MANY_VARYINGS = 26, 14


def last_varying(s, bad):
    """The highest location a vertex stage writes."""
    at = [(v["location"] + slots_of(v["type"]) - 1, v["name"]) for v in s.info["outputs"] if v["location"] is not None]
    for k, name in at:
        if k > LAST_VARYING:
            bad(s.text.place(name), f"{name}: location {k}: the Quest's driver takes none above {LAST_VARYING} (floats may share one: component =)")
    return max(at)[0] if at else -1


def check_block(a, b, bad):
    """Two stages or two variants of a program have the same block, or one has none."""
    if a.info["block"] and b.info["block"]:
        d = differs(a.info["block"]["type"], b.info["block"]["type"])
        if d:
            bad(b.text.place(d[0]), f"{d[0]}: the block isn't {a.text.name}'s ({a.who}): {d[1]} (there: this text)")
        for f in sorted(set(textures_of(a.info["block"], a.text)) ^ set(textures_of(b.info["block"], b.text))) if not d else ():
            bad(b.text.place(f), f"{f}: a QVR_TEX in one of {a.text.name} and {b.text.name} alone")


def check_buffers(vs, fs, bad):
    """One number of the draw's own is one buffer in both stages."""
    given = {b["binding"]: b for b in vs.info["bindings"] if b["set"] == 2 and b["what"] in ("buffer", "store")}
    for b in fs.info["bindings"]:
        o = given.get(b["binding"]) if b["set"] == 2 else None
        if o and (o["name"], o["what"], o.get("type")) != (b["name"], b["what"], b.get("type")):
            what = f"{o['name']} has that one in {vs.text.place(o['name'])}" if o["name"] != b["name"] else f"it isn't what it is in {vs.text.place(o['name'])}"
            bad(fs.text.place(b["name"]), f"{b['name']}: set 2, binding {b['binding']}: {what}")


# ---- C

def c_type(t, name, pad="    ", structs=None):
    """A field of a C struct with the same bytes."""
    if t[0] == "n":
        base = {"float": "float", "int": "int32_t", "uint": "uint32_t", "bool": "uint32_t"}[t[1]]
        n = t[3] if t[4] == 1 else t[5] // 4 * t[4]
        return f"{base} {name}" + (f"[{n}]" if n > 1 else "")
    if t[0] == "s":
        return f"{structs(t)} {name}"
    count, stride, inner = t[1:]
    size = pack_spirv.size_of(inner)
    if size == stride:
        m = c_type(inner, f"{name}[{count}]", pad, structs)
        return m
    return f"struct {{ {c_type(inner, 'v', pad, structs)}; uint32_t pad[{(stride - size) // 4}]; }} {name}[{count}]"


class Header:
    def __init__(self):
        self.out, self.structs = [], {}

    def struct(self, name, t, textures, where, size=None):
        """typedef struct {...} name; and an assert for each field, whose text says where the shader has it."""
        lines, at, pads, asserts = [], 0, 0, []

        def inner(s):
            cname = f"{name}_{s[1]}"
            if cname not in self.structs:
                self.structs[cname] = s
                self.struct(cname, s, {}, where, None)
            return cname
        for field, offset, ft in t[2]:
            if offset > at:
                lines.append(f"    uint32_t qvk_pad{pads}[{(offset - at) // 4}];")
                pads += 1
            if ft[0] == "a" and not ft[1]:
                break  # an endless array ends a buffer: its element has a struct of its own
            if field in textures:
                lines.append(f"    qvk_tex {field}" + (f"[{ft[1]}]" if ft[0] == "a" else "") + ";")
            else:
                lines.append("    " + c_type(ft, field, structs=inner) + ";")
            at = offset + (ft[1] * ft[2] if ft[0] == "a" else pack_spirv.size_of(ft))
            asserts.append(f"QVK_SAME (offsetof ({name}, {field}) == {offset}, \"{where(field)}: {field}\");")
        whole = size or (at + 15) // 16 * 16 if size != 0 else at
        if size and size > at:
            lines.append(f"    uint32_t qvk_pad{pads}[{(size - at) // 4}];")
        else:
            whole = at
        if lines:
            asserts.append(f"QVK_SAME (sizeof ({name}) == {whole}, \"{name}\");")
            self.out += ["typedef struct {", *lines, f"}} {name};", *asserts]

    def element(self, t):
        """The endless array's element of a buffer, or None."""
        last = t[2][-1][2] if t[2] else None
        return last if last and last[0] == "a" and not last[1] else None


def header(lst, blocks, views):
    """qvk_programs.h: the same on every platform, so `blocks` and `views` come from all variants."""
    h = Header()
    o = h.out
    o += ["// Made by Misc/quakevr/vulkan/pack.py from Quake/shaders/programs.txt: change that, or the texts. Not in git.", "#ifndef QVK_PROGRAMS_H", "#define QVK_PROGRAMS_H",
          "#include <stddef.h>", "#include <stdint.h>", '#include "vk/qvk.h"', "#ifdef __cplusplus", "#define QVK_SAME(what, where) static_assert (what, where)", "#else",
          "#define QVK_SAME(what, where) _Static_assert (what, where)", "#endif", "", "// Programs. 0 is none. One with axes: QVK_NAME_AT(axis, ...), each from 0 on in the axis's order.", "typedef enum {",
          "    QVK_NO_PROGRAM = 0,"]
    o += [f"    QVK_{p.name.upper()} = {p.base}," for p in lst.programs]
    last = lst.programs[-1].base + lst.programs[-1].count if lst.programs else 1
    o += [f"    QVK_PROGRAM_COUNT = {last}", "} qvk_program_id;"]
    for p in lst.programs:
        if not p.axes:
            continue
        up = p.name.upper()
        terms, step = [], p.count
        for a in p.axes:
            step //= len(a.values)
            terms.append(f"({a.name.lower()})" + (f" * {step}" if step > 1 else ""))
        o.append(f"#define QVK_{up}_AT({', '.join(a.name.lower() for a in p.axes)}) ((uint16_t) (QVK_{up} + {' + '.join(terms)}))")
        for a in p.axes:
            if a.words:
                o.append("enum { " + ", ".join(f"QVK_{up}_{a.name}_{v.upper()}" for v in a.values) + " };")
    if lst.settings:
        o += ["", "// The settings word (qvk_constants)."]
        for name, (bit, width) in lst.settings.items():
            o.append(f"#define QVK_SET_{name} {1 << bit:#x}u" if width == 1 else f"#define QVK_SET_{name}(n) (((uint32_t) (n) & {(1 << width) - 1}u) << {bit})")
    o += ["", "// Blocks: the shaders' bytes, each offset checked. An assert's text says where the shader has the field."]
    for p in lst.programs:
        b = blocks.get(p.name)
        if b:
            h.struct(f"qvk_block_{p.name}", b["type"], b["textures"], b["where"])
            o.append("")
    o += ["// The view's blocks and buffers (set 0), and what a program's own buffers are made of: qvk_data_<block>; of an endless array, one element.",
          "// A struct of the engine's own: QVK_SAME_AS_<block>(its name) asserts that each field is where the shader has it."]
    for name, v in views.items():
        t = v["type"]
        element = h.element(t)
        if element:
            e = element[3]
            if e[0] != "s":
                o.append(f"typedef {c_type(e, 'qvk_data_' + name)}; // {element[2]} bytes apart")
                continue
            t, size = e, element[2]
        else:
            size = (pack_spirv.size_of(t) + 15) // 16 * 16 if v["uniform"] else None
        h.struct(f"qvk_data_{name}", t, {}, v["where"], size)
        o.append(f"#define QVK_SAME_AS_{name}(S) " + " ".join(f"QVK_SAME (offsetof (S, {f}) == {ofs}, \"{v['where'](f)}: {f}\");" for f, ofs, ft in t[2] if ft[0] != "a" or ft[1]))
    o += ["", "#endif", ""]
    return "\n".join(o)


# ---- the pack

def mask(bits):
    return sum(1 << b for b in set(bits))


def attribute(t):
    """One vertex input: number of components, and 0x10 for a uint."""
    return t[3] | (0x10 if t[1] == "uint" else 0)


def interface_of(text):
    """What the C side was built with, as 8 bytes: the header without its asserts' words, which only say where a text has a field."""
    # The generated structs cannot describe the contents of a runtime-sized array. FaceDraws
    # now carries mesh offsets before each group of faces. Reject a reload using the old layout.
    storage = b"alias.FaceDraws=2\0"
    return hashlib.sha256(storage + re.sub(r'"[^"]*"', '""', text).encode()).digest()[:8]


def write_pack(platform, args, count, records, names, modules, views, interface):
    """shaders.qvkpack. Everything little-endian, 4-byte aligned; vk_pack.c reads it (struct vk_pack_header and the ones after it)."""
    strings, at = bytearray(b"\0"), {}

    def text(s):
        if s not in at:
            at[s] = len(strings)
            strings.extend(s.encode() + b"\0")
        return at[s]
    fields, bakes, programs = bytearray(), bytearray(), bytearray()
    numfields = numbakes = 0
    for i in range(count):
        r = records.get(i)
        if not r:
            programs += struct.pack("<3I", text(names.get(i, "")), 0xFFFFFFFF, 0xFFFFFFFF) + bytes(64)  # its name, for whoever asks for it all the same
            continue
        programs += struct.pack("<3I", text(r["name"]), r["code"][0], r["code"][1])
        programs += struct.pack("<8H4I", r["stages"], r["blocksize"], r["storage"], r["written"], r["images"], len(r["fields"]), r["readimages"], r["outputs"],
                                numfields, r["viewimages"], r["settings"], numbakes)
        programs += struct.pack("<8B4H16B", r["planes"], r["viewblocks"], r["viewstorages"], r["flags"], len(r["bakes"]), 0, 0, 0, *r["localsize"], 0, *r["attributes"])
        for f in r["fields"]:
            fields += struct.pack("<I2H8B", text(f["name"]), f["offset"], f["count"], f["kind"], f["number"], f["flags"], f["stages"], f["binding"], 0, 0, 0)
            numfields += 1
        for word, codes in r["bakes"]:
            bakes += struct.pack("<3I", word, *codes)
            numbakes += 1
    table, code = bytearray(), bytearray()
    for m in modules:
        table += struct.pack("<2I", len(code), len(m))
        code += m
    images = b"".join(struct.pack("<4B", KINDS.index(k), NUMBERS.index(n), f, 0) for _, k, n, f in VIEW_IMAGES)
    sizes = struct.pack("<8I", *(views.get(n, 0) for n in range(8)))
    while len(strings) % 4:
        strings += b"\0"
    parts = [bytes(programs), bytes(fields), bytes(bakes), bytes(table), images, sizes, bytes(strings), bytes(code)]
    body, offsets = b"", []
    head = 4 * (10 + 2 * len(parts))
    for p in parts:
        offsets += [head + len(body), len(p)]
        body += p
    flags = (1 if args.textures == "own" else 0) | (2 if args.settings == "baked" else 0) | (4 if args.ship else 0)
    digest = hashlib.sha256(struct.pack("<2I", PLATFORMS.index(platform), flags) + interface + body).digest()[:8]
    return b"QVKP" + struct.pack("<3I", FORMAT, PLATFORMS.index(platform), flags) + interface + digest + struct.pack("<2I", count, len(modules)) + struct.pack(f"<{len(offsets)}I", *offsets) + body, digest


def write_if_new(path, data):
    data = data if isinstance(data, bytes) else data.encode()
    try:
        with open(path, "rb") as f:
            if f.read() == data:
                return False
    except OSError:
        pass
    temp = f"{path}.{os.getpid()}.new"
    with open(temp, "wb") as f:
        f.write(data)
    os.replace(temp, path)
    return True


# ---- all together

def view_numbers(errors, lst, shown):
    """The view's numbers are written twice, here and in vk/qvk.h: they agree, or nothing is made. Nor may a program take a name of its."""
    path = os.environ.get("QVR_PACK_QVK_H") or os.path.join(REPO, "Quake", "vk", "qvk.h")  # (the variable: pack_check.py's)
    if not os.path.isfile(path):
        return None
    with open(path, encoding="utf-8") as f:
        text = without_comments(f.read())
    for prefix, names in (("QVK_VB_", VIEW_BLOCKS), ("QVK_VS_", VIEW_STORAGES), ("QVK_VI_", [i[0] for i in VIEW_IMAGES])):
        there = re.search(r"enum\s*\{\s*(" + prefix + r"[^}]*)\}", text)
        have = re.findall(prefix + r"(\w+)", there[1]) if there else []
        if have != names:
            k = next((i for i, (a, b) in enumerate(itertools.zip_longest(have, names)) if a != b), 0)
            errors.append(f"Quake/vk/qvk.h: error: {prefix}*: number {k} is {(have + [None] * 99)[k]} there and {(names + [None] * 99)[k]} in Misc/quakevr/vulkan/pack.py")
    errors += name_clashes(lst, shown("programs.txt"), text)
    return path


def name_clashes(lst, shown, qvk):
    taken = set(re.findall(r"\bQVK_\w+", qvk)) | {"QVK_PROGRAM_COUNT", "QVK_NO_PROGRAM", "QVK_SAME"}
    return [f"{shown}:{p.line}: error: program {p.name}: QVK_{p.name.upper()} is something else already in vk/qvk.h: another name" for p in lst.programs if "QVK_" + p.name.upper() in taken]


def file_state(paths):
    out = {}
    for p in paths:
        try:
            s = os.stat(p)
            out[p] = (s.st_mtime_ns, s.st_size)
        except OSError:
            out[p] = None
    return out


def main(argv=None):
    started = time.perf_counter()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--platform", choices=PLATFORMS, required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--stamp")
    ap.add_argument("--shaders", default=os.path.join(REPO, "Quake", "shaders"))
    ap.add_argument("--only")
    ap.add_argument("--ship", action="store_true")
    ap.add_argument("--no-tests", action="store_true")
    ap.add_argument("--textures", choices=("table", "own"), default="table")
    ap.add_argument("--settings", choices=("constant", "baked"), default="constant")
    ap.add_argument("--report")
    ap.add_argument("--converted", action="store_true")
    ap.add_argument("--jobs", type=int, default=min(12, os.cpu_count() or 4))
    ap.add_argument("--force", action="store_true")
    args = ap.parse_args(argv)
    platform, out, root = args.platform, os.path.abspath(args.out), os.path.abspath(args.shaders)
    os.makedirs(out, exist_ok=True)
    try:  # (real paths: a tree may be a link to another drive, and has two names then)
        top = os.path.relpath(os.path.realpath(root), os.path.realpath(REPO)).replace("\\", "/")
    except ValueError:  # another drive
        top = ".."
    if top.startswith(".."):
        top = root.replace("\\", "/")

    def shown(name):
        return f"{top}/{name}"

    tool = [os.path.join(HERE, "pack.py"), os.path.join(HERE, "pack_spirv.py")]
    made = [os.path.join(out, n) for n in ("qvk_programs.h", "qvk_pack_data.h", "shaders.qvkpack")]
    cache_path = os.path.join(out, "cache.bin")
    options = [platform, args.ship, args.no_tests, args.textures, args.settings, args.converted, root, os.environ.get("VULKAN_SDK"), os.environ.get("QVR_VULKAN_SDK")]
    cache = {}
    if not args.force:
        try:
            with open(cache_path, "rb") as f:
                cache = pickle.load(f)  # our own file, in the build's folder
        except (OSError, EOFError, pickle.UnpicklingError, AttributeError, ValueError):
            cache = {}
    last = cache.get("last")
    if last and last["options"] == options and not args.report and not args.only and last["inputs"] == file_state(last["inputs"]) and all(os.path.isfile(m) for m in made):
        touch(args.stamp, last["inputs"], out)
        print(f"pack {platform}: nothing changed ({time.perf_counter() - started:.2f} s)")
        return 0

    def fail(errors):
        count = collections.Counter(errors)
        for e in list(count)[:200]:
            print(e + (f" [{count[e]} times]" if count[e] > 1 else ""), file=sys.stderr)
        print(f"pack {platform}: {len(count)} errors, nothing written", file=sys.stderr)
        return 1

    def save(last, spent):
        """cache.bin: what this run used and, for a few runs that `spent` it (another branch, a change taken back), what it didn't."""
        keep = {s.key: (s.code, s.info) for s in stages.values() if s.info}
        old = {k: v for k, v in cache.get("stages", {}).items() if k not in keep}
        ages = {k: cache.get("ages", {}).get(k, 0) + spent for k in old}
        keep.update({k: v for k, v in old.items() if ages[k] <= 5})
        write_if_new(cache_path, pickle.dumps(dict(stages=keep, ages={k: a for k, a in ages.items() if a <= 5}, last=last)))

    errors = []
    lst = List(os.path.join(root, "programs.txt"), shown("programs.txt"))
    qvk = view_numbers(errors, lst, shown)
    errors += lst.errors
    try:
        with open(os.path.join(root, "prelude.glsl"), encoding="utf-8") as f:
            prelude = f.read()
    except OSError as e:
        errors.append(f"{shown('prelude.glsl')}: error: {e.strerror}")
    if errors:
        return fail(errors)
    sdk = find_sdk()
    if args.settings == "baked" and not os.path.isfile(sdk["spirv-opt"]):
        raise SystemExit("pack.py: error: --settings baked needs spirv-opt, and the SDK found has none: " + (sdk["glslc"] or sdk["glslangValidator"]))
    if not sdk["spirv-val"]:
        print("pack: no spirv-val here: what the compiler makes isn't checked", file=sys.stderr)

    # The compiler and this tool are part of every key; so is that nothing was checked.
    first = sdk["glslc"] or sdk["glslangValidator"]
    compiler = f"{first} {file_state([first])}" + ("" if sdk["spirv-val"] else " unchecked")
    base = hashlib.sha256((compiler + prelude + f"{platform == 'quest'}").encode())
    for t in tool:
        with open(t, "rb") as f:
            base.update(f.read())

    fixed = [f"QVR_VB_{n} {i}" for i, n in enumerate(VIEW_BLOCKS)] + [f"QVR_VS_{n} {i}" for i, n in enumerate(VIEW_STORAGES)] + [f"QVR_VI_{n[0]} {i}" for i, n in enumerate(VIEW_IMAGES)]
    fixed += [f"QVR_{n} " + (f"{1 << bit}u" if width == 1 else f"((QVR_SETTINGS >> {bit}) & {(1 << width) - 1}u)") for n, (bit, width) in lst.settings.items()]
    fixed = [(d.split()[0], d) for d in fixed]
    texts, stages = {}, {}

    def stage_of(p, stage, defines, bake, who):
        """The stage for these defines: the same one for all programs that would get the same text."""
        name = p.files[stage]
        t = texts.get(name)
        if t is None:
            t = texts[name] = Text(root, name, shown, f"{shown('programs.txt')}:{p.line}")
            errors.extend(t.errors)
        if t.errors:
            return None
        words, taken = t.words | {"QVR_TILE_READS"}, {}
        while more := {k: v for k, v in defines.items() if k in words and k not in taken}:
            taken.update(more)  # a define's value may name another one, or an axis
            words = words.union(*(re.findall(r"[A-Za-z_]\w*", v) for v in more.values()))
        mine = tuple(f"{k} {v}" for k, v in sorted(taken.items()))
        at = (name, stage, mine, bake)
        if at in stages:
            return stages[at]
        body = own_textures(t.text, t.textures) if args.textures == "own" else t.text
        head = ["#version 460", "#extension GL_GOOGLE_cpp_style_line_directive : require", f"#define QVR_{stage.upper()} 1", "#define QVR_MP" + (" mediump" if platform == "quest" else "")]
        if platform == "quest":
            head += ["#define QVR_QUEST 1", "precision highp float;", "precision highp int;"]  # what they are anyway: glslang wants it said where mediump is
        if bake is not None:
            head.append(f"#define QVR_BAKED_SETTINGS {bake}u")
        head += [f"#define {d}" for d in mine] + [f"#define {d}" for w, d in fixed if w in words]
        head = "\n".join(head) + "\n"
        tail = f'#line 1 "{shown("prelude.glsl")}"\n{prelude}\n{body}'
        key = base.copy()
        key.update((stage + head + tail).encode())
        s = stages[at] = Stage(key.hexdigest(), stage, t, head + tail, head + "#define QVR_BIG_BLOCK 1\n" + tail, bake is not None, who)
        return s

    picked = re.compile(args.only) if args.only else None
    variants, bakes = [], sorted(set(lst.bakes[platform])) if args.settings == "baked" else []
    if picked and not any(picked.search(p.name) for p in lst.programs):
        return fail([f"{shown('programs.txt')}:1: error: --only {args.only}: no program has such a name"])
    elsewhere = set()  # programs that this pack has no code for. They are compiled all the same: their blocks are in the header, which is one for all
    for p in lst.programs:
        if picked and not picked.search(p.name):
            continue
        for number, chosen, only in lst.variants(p):
            # Keep the depth readback ID reserved and the same generated headers in both builds.
            unused = p.name == "depth_bits" or (args.no_tests and p.name.startswith(("forms_", "test_")))
            if (unused and not args.converted) or (only and only != platform and (platform == "quest" or args.ship)):
                elsewhere.add(number)
            defines = defines_of(p, chosen)
            for a in p.axes:
                defines[a.name] = str(chosen[a.name])
                if a.words:
                    defines.update({f"{a.name}_{w.upper()}": str(i) for i, w in enumerate(a.values)})
            who = p.name + "".join(f" {k}={v}" for k, v in chosen.items())
            of = {s: stage_of(p, s, defines, None, who) for s in p.files}
            baked = [(w, {s: stage_of(p, s, defines, w, who) for s in p.files}) for w in bakes]
            variants.append((p, number, who, of, baked))
    if errors:
        return fail(errors)

    have = cache.get("stages", {})
    todo = {}
    for s in stages.values():
        if s.key in have:
            s.code, s.info = have[s.key]
        else:
            todo.setdefault(s.key, []).append(s)
    warnings = []
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        work = {pool.submit(compile_one, sdk, same[0]): same for same in todo.values()}
        for job in concurrent.futures.as_completed(work):
            same = work[job]
            code, info, said = job.result()
            if code is None:
                for line in said.splitlines():
                    if re.match(r".+:\d+: (error|warning)", line):
                        errors.append(line)
                    elif not re.match(r"\d+ (error|warning)s? generated", line):
                        errors.append(f"{shown(same[0].text.name)}:1: error: {line} ({same[0].who})")
                continue
            if said:
                warnings += said.splitlines()
            for s in same:
                s.code, s.info = code, info
    for w in sorted(set(w for w in warnings if "warning" in w))[:50]:
        print(w, file=sys.stderr)

    def bad(where, what):
        errors.append(f"{where}: error: {what}")

    done = [s for s in stages.values() if s.info]
    for s in done:
        check_stage(s, bad, lst.settings, args.converted)
    relaxed = [s for s in done if "QVR_MP" in s.text.words]
    if platform == "quest" and relaxed and not any(s.info["relaxed"] for s in relaxed):
        bad(shown(relaxed[0].text.name) + ":1", "QVR_MP is in the texts and no value is RelaxedPrecision")

    # What each program and each view block looks like, from all its variants.
    records, blocks, views, viewsizes, modules, places = {}, {}, {}, {}, [], {}

    def module(s):
        if s is None:
            return 0xFFFFFFFF
        if s.code not in places:
            places[s.code] = len(modules)
            modules.append(s.code)
        return places[s.code]

    pairs, parts, many = set(), {}, {}
    fieldkinds, storages = {}, {}
    for p, number, who, of, baked in variants:
        if any(s.info is None for s in of.values()) or any(s.info is None for _, b in baked for s in b.values()):
            continue
        if "fs" in of and (of["vs"].key, of["fs"].key) not in pairs:
            pairs.add((of["vs"].key, of["fs"].key))
            check_pair(of["vs"], of["fs"], bad)
            check_buffers(of["vs"], of["fs"], bad)
        if platform == "quest" and number not in elsewhere and "vs" in of and (k := last_varying(of["vs"], bad)) > MANY_VARYINGS:
            many[p.name] = max(k, many.get(p.name, 0))
        for s in of.values():
            strange = set(s.info["capabilities"]) - QUEST_HAS if platform == "quest" and number not in elsewhere else set()
            if strange - VIEWPORT_INDEX:
                bad(s.text.place("main"), f"SPIR-V's capability {', '.join(map(str, sorted(strange - VIEWPORT_INDEX)))}: DESIGN.md, section 8, asks for no such feature on a Quest ({who})")
            if strange & VIEWPORT_INDEX:
                name = next((w for w in ("gl_ViewportIndex", "gl_Layer") if w in s.text.words), "gl_Layer")
                bad(s.text.place(name), f"{name}: the Quest Pro and the Quest 2 can't write it in a vertex shader: `only pc` in programs.txt ({who})")
            if s.info["block"]:
                first = blocks.setdefault(p.name, dict(type=s.info["block"]["type"], stage=s, textures=textures_of(s.info["block"], s.text), where=s.text.home))
                if first["stage"] is not s:
                    check_block(first["stage"], s, bad)
            for name, kinds in s.info["textures"]:
                k, n, f = kinds[0]
                kind = (k, n, (MS if "ms" in f else 0) | (SHADOW if "shadow" in f else 0))
                there = fieldkinds.setdefault((p.name, name), (kind, s))
                if there[0] != kind:
                    bad(s.text.place(name), f"{name}: a {kind_name(*kind)} here and a {kind_name(*there[0])} in {there[1].text.place(name)}")
            for b in s.info["bindings"]:
                if b["what"] not in ("uniform", "buffer") or (PRELUDE_NAME.fullmatch(b["name"]) and b["name"] != "QvrEyes"):
                    continue
                name = b["name"] if b["set"] == 0 else f"{p.name}_{b['name']}"
                if b["set"] == 2:  # a program's variants may have a buffer each in its own way (poses): then there is no struct
                    if storages.setdefault(name, dict(type=b["type"], uniform=False, where=s.text.home))["type"] != b["type"]:
                        storages[name]["type"] = None
                    continue
                first = views.setdefault(name, dict(type=b["type"], stage=s, binding=b["binding"], uniform=b["what"] == "uniform", where=s.text.home))
                d = None if first["stage"] is s else differs(first["type"], b["type"])
                if d:
                    bad(s.text.place(d[0]), f"{d[0]}: {name} isn't what it is in {first['stage'].text.name}: {d[1]} (there: this text)")
                elif first["binding"] != b["binding"]:
                    bad(s.text.place(name), f"{name}: the view's number {first['binding']} in {first['stage'].text.name}, {b['binding']} here")
                # One number is one block for the whole game. Block 2 is each effect's own (DESIGN.md, 4); the core's self-test has made-up ones.
                if b["binding"] != VIEW_BLOCKS.index("OWN") and not p.name.startswith("test_") and not (args.converted and b["binding"] < 2):
                    there = parts.setdefault(b["binding"], (name, s))
                    if there[0] != name:
                        bad(s.text.place(name), f"{name}: set 0, binding {b['binding']}: {there[0]} has that one, in {there[1].text.place(there[0])}")
                if b["what"] == "uniform":
                    viewsizes[b["binding"]] = max(viewsizes.get(b["binding"], 0), (pack_spirv.size_of(b["type"]) + 15) // 16 * 16)
    if errors:
        save(last, 0)  # what did compile needn't again
        return fail(errors)

    for p, number, who, of, baked in variants:
        if number in elsewhere:
            continue
        infos = {s: st.info for s, st in of.items()}
        live = [b for i in infos.values() for b in i["bindings"] if b["live"]]
        block = blocks.get(p.name)
        pick = collections.defaultdict(int)
        fields = []
        if block:
            for name, offset, t in block["type"][2]:
                if name not in block["textures"]:
                    continue
                kind = fieldkinds.get((p.name, name), (None,))[0]
                fields.append(dict(name=name, offset=offset, count=t[1] if t[0] == "a" else 1, kind=KINDS.index(kind[0]) if kind else UNUSED, number=NUMBERS.index(kind[1]) if kind else UNUSED,
                                   flags=kind[2] if kind else 0, stages=sum(1 << STAGES.index(s) for s, i in infos.items() if any(name == n for n, _ in i["textures"])
                                                                           or any(b["name"] == "QvrS_" + name and b["live"] for b in i["bindings"])),
                                   binding=block["textures"].index(name) if args.textures == "own" else 0))
        first = module(of.get("vs") or of.get("cs"))
        for b in live:
            if b["set"] == 2 and b["what"] == "buffer":
                pick["storage"] |= 1 << b["binding"]
                pick["written"] |= (1 << b["binding"]) if b["writes"] else 0
            elif b["what"] == "store":
                n = b["binding"] - STORES
                pick["images"] |= 1 << n | ((1 << (n + 8)) if b["writes"] else 0)
                pick["readimages"] |= (1 << n) if b["reads"] else 0
            elif b["set"] == 0:
                pick[{"uniform": "viewblocks", "buffer": "viewstorages", "sampled": "viewimages"}[b["what"]]] |= 1 << (b["binding"] - {"uniform": 0, "buffer": 8, "sampled": 16}[b["what"]])
        inputs = [0] * 16
        for v in infos.get("vs", {}).get("inputs", []):
            t = v["type"][3] if v["type"][0] == "a" else v["type"]
            if v["location"] is None or v["location"] + slots_of(v["type"]) > 16:
                bad(of["vs"].text.place(v["name"]), f"{v['name']}: a vertex has 16 inputs")
                continue
            if t[1] == "int":
                bad(of["vs"].text.place(v["name"]), f"{v['name']}: a signed input: vertices hold floats and uints (vk/qvk_vertex.inc)")
            for k in range(slots_of(v["type"])):
                inputs[v["location"] + k] = attribute(t)
        local = next((i["localsize"] for i in infos.values() if i["localsize"]), None) or [0, 0, 0]
        flags = (1 if any(i["flipped"] for i in infos.values()) else 0) | (2 if any(b["what"] == "tile" for b in live) else 0) | \
                (4 if any(i["loose"] for i in infos.values()) else 0) | (8 if block and pack_spirv.size_of(block["type"]) > PUSH_LIMIT else 0) | \
                (16 if any(VIEWPORT_INDEX & {*i["capabilities"]} for i in infos.values()) else 0)
        records[number] = dict(
            name=who, code=(first, module(of.get("fs"))), stages=sum(1 << STAGES.index(s) for s in of), blocksize=pack_spirv.size_of(block["type"]) if block else 0,
            storage=pick["storage"], written=pick["written"], images=pick["images"], fields=fields, readimages=pick["readimages"],
            outputs=mask(v["location"] for v in infos.get("fs", {}).get("outputs", [])), viewimages=pick["viewimages"], viewblocks=pick["viewblocks"], viewstorages=pick["viewstorages"],
            settings=mask(b for i in infos.values() for b in range(32) if i["settings"] >> b & 1), planes=mask(b for i in infos.values() for b in range(8) if i["planes"] >> b & 1),
            flags=flags, localsize=local, attributes=inputs, bakes=[(w, (module(b.get("vs") or b.get("cs")), module(b.get("fs")))) for w, b in baked],
            loose=sorted({k for i in infos.values() for k in i["loose"]}), relaxed=sum(i["relaxed"] for i in infos.values()),
            versions=sorted({"%d.%d" % tuple(i["version"]) for i in infos.values()}), capabilities=sorted({c for i in infos.values() for c in i["capabilities"]}))
    if errors:
        save(last, 0)
        return fail(errors)
    if args.report:
        write_if_new(args.report, json.dumps(dict(platform=platform, programs={str(k): v for k, v in records.items()}, modules=len(modules), modulesizes=[len(m) for m in modules],
                                                  blocks={n: b["type"] for n, b in blocks.items()}, viewsizes=viewsizes, count=lst.programs[-1].base + lst.programs[-1].count if lst.programs else 1), indent=1))
    if many:
        print(f"varyings above location {MANY_VARYINGS} (up to): " + ", ".join(f"{n} {k}" for n, k in many.items()))
    if picked:
        save(last, 0)
        print(f"pack {platform}: --only {args.only}: {len(records)} programs are right, {len(todo)} stages compiled, no pack made, {time.perf_counter() - started:.1f} s")
        return 0

    views.update({n: v for n, v in storages.items() if v["type"]})
    text = header(lst, blocks, {n: views[n] for n in sorted(views)})
    interface = interface_of(text)
    count = lst.programs[-1].base + lst.programs[-1].count if lst.programs else 1
    data, digest = write_pack(platform, args, count, records, {number: who for _, number, who, _, _ in variants}, modules, viewsizes, interface)
    pack_file = made[2].replace("\\", "/")
    embed = f"""// Made by Misc/quakevr/vulkan/pack.py, for vk/vk_pack.c alone. Its text changes when the pack does, so that vk_pack.c is compiled again.
#define QVK_PACK_FILE "{pack_file}"
#define QVK_PACK_SIZE {len(data)}
#define QVK_PACK_HASH 0x{int.from_bytes(digest, 'little'):016x}ull
#define QVK_INTERFACE_HASH 0x{int.from_bytes(interface, 'little'):016x}ull
"""
    fresh = [write_if_new(made[0], text), write_if_new(made[2], data), write_if_new(made[1], embed)]
    inputs = [os.path.join(root, "programs.txt"), os.path.join(root, "prelude.glsl")] + [os.path.join(root, f) for f in sorted({f for t in texts.values() for f in t.files})] + tool + ([qvk] if qvk else [])
    save(dict(options=options, inputs=file_state(inputs)), 1)
    touch(args.stamp, inputs, out)
    print(f"pack {platform}: {len(records)} programs of {len(lst.programs)} lines, {len(modules)} different stages, {len(todo)} compiled, "
          + (f"{sum(1 for s in relaxed if s.info['relaxed'])} of {len(relaxed)} stages with QVR_MP relaxed, " if relaxed else "")
          + f"{len(data) / 1e6:.1f} MB{'' if any(fresh) else ', the same as before'}, {time.perf_counter() - started:.1f} s")
    return 0


def touch(stamp, inputs, out):
    if not stamp:
        return
    os.makedirs(os.path.dirname(os.path.abspath(stamp)), exist_ok=True)
    with open(stamp, "w", encoding="utf-8") as f:
        f.write("made by pack.py\n")

    def rule(p):
        return p.replace("\\", "/").replace(" ", "\\ ")
    with open(stamp + ".d", "w", encoding="utf-8", newline="\n") as f:
        f.write(rule(stamp) + ": " + " \\\n  ".join(rule(p) for p in inputs) + "\n")


if __name__ == "__main__":
    sys.exit(main())
