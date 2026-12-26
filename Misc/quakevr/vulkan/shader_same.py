#!/usr/bin/env python3
"""Proves that the ported shader texts do what OpenGL's did (docs/vr-port/vulkan/DESIGN.md, section 5).

  python Misc/quakevr/vulkan/shader_same.py [--dumps <shader_dump.py's folder>] [--out <folder>] [--only <file or program, a pattern>] [--show] [--jobs N]
  python Misc/quakevr/vulkan/shader_same.py --faults        planted faults: each must be found
  python Misc/quakevr/vulkan/shader_same.py --run ...       proof (c) as well, on WSL's lavapipe (shader_run.py)
After a change of a text: --only <its path or a program's name> --show, and --run if (b) can't tell. A text that is meant to do something else than
OpenGL's did is beyond it: then its own pictures are the proof.

The old side is Quake/shaders at --old (B4's: the C strings' very texts), the new one this tree's. A stage of the old side is a file and the defines that
stood above it: those of --dumps (what the driver got in eleven runs of the game), and those that every program of programs.txt has, alone and with
each of its settings. It is made by glsl_to_vk.py, which changes no word of what a shader works out; the new one as pack.py does it.
(a) Each uniform, block field, buffer, sampler, input and output of the old stages is one of the new ones, of the same type and size, and the other way
    round. RENAMED says what has another name or home now, ADDED what is new, GONE what nobody read.
(b) Both go through spirv-opt, and what each does is written down without names of its own: every output, store, discard and branch as the expression
    that leads to it, down to the names of what it reads. The two must be the same. The view is a number then, and a layer that is the view no part of a place.
(c) What isn't the same that way, and is in LISTED with its reason, runs both ways on made-up inputs.
"""
import argparse, collections, concurrent.futures, difflib, hashlib, itertools, os, pickle, re, struct, subprocess, sys, time

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import glsl_to_vk, pack, shader_move, shader_port

TREE = shader_port.TREE
B4 = "bf773e224b"  # the last commit whose Quake/shaders are OpenGL's
KEEP = "F:/QVR-Work/vktrees/vkb5_out/same"

# ---- what has another name now: a pattern of the new side -> the old side's name. The first that fits.
# (the files, the side: o old, n new, b both; the place's name, V the eye that is looked at; what both are called then). The other eye's keeps its name, so it differs.
RENAMED = [
    ("", "n", r"(\w+)_", r"\1"),
    ("", "b", r"QvrViewProj\[V\]|FrameViewProj\[V\]|FrameViewProj", "ViewProj"), ("", "b", r"QvrEyePos\[V\]|FrameEyePos\[V\]|FrameEyePos", "EyePos"),
    ("", "n", r"QvrTarget", "Target"),
    ("gfx/", "n", r"Mvps\[V\]", "MVP"), ("gfx/", "n", r"Eyes\[V\]", "Eye"), ("gfx/", "n", r"Mvps", "MVP"), ("gfx/", "n", r"Eyes", "Eye"), ("gfx/", "o", r"PortalEye", "Eye"),
    ("post/haze", "o", r"Eye\.3", "Time"), ("post/haze", "o", r"Eye", "EyePos"),
    ("sky/boxside", "o", r"MVP", "ViewProj"), ("sky/boxside", "o", r"BoxEye", "EyePos"), ("post/oit_resolve", "n", r"(\w+)Samples", r"\1"),
    ("lighting/envmap", "n", r"FaceViewProj", "ViewProj"),
    ("", "o", r"QvrTile0", "QvrTileColor"),
    ("scene/distances", "n", r"DepthSamples", "Depth"),
    ("post/mirror", "n", r"Eye", "THE LAYER"),
    # OpenGL's path without handles (QVR_WORLD_ARRAYS) set a DrawID a draw and bound the four arrays
    ("WORLD_ARRAYS", "o", r"DrawID", "THE DRAW"), ("WORLD_ARRAYS", "n", r"FirstCall", "THE DRAW"), ("WORLD_ARRAYS", "n", r"builtin4426", "NOTHING"),
    *(("WORLD_ARRAYS", "n", rf"in_textures\.{i}", x) for i, x in enumerate(("Tex", "FullbrightTex", "NormalTex", "SpecTex"))),
    ("", "n", r"FirstCall", "NOTHING"),  # a command each: the first draw's record
    ("lighting/clusters", "n", r"FirstSlice", "NOTHING"),  # the first eye's
    # GL_DEPTH_RANGE is all of it wherever a text writes its depth (it is less for the player's own weapon and the sky alone)
    ("world/", "o", r"QvrDepthRange\.0", "ZERO"), ("world/", "o", r"QvrDepthRange\.1", "ONE"),
    ("wound_paint", "o", r"ShadowClip\.\d", "ZERO"),  # OpenGL's program never set it
    # the textures' numbers: a handle was two words
    ("", "o", r"(?:txhandle|fbhandle|nmhandle|sphandle)\.1", "SECOND WORD"),
    ("", "o", r"txhandle(?:\.0)?", "tex"), ("", "o", r"fbhandle(?:\.0)?", "fullbright"), ("", "o", r"nmhandle(?:\.0)?", "normalmap"), ("", "o", r"sphandle(?:\.0)?", "specularmap"),
    ("", "o", r"(in|out)_nmsampler\.0", r"\1_textures.2"), ("", "o", r"(in|out)_nmsampler\.2", r"\1_textures.3"), ("", "o", r"(?:in|out)_nmsampler\.[13]", "SECOND WORD"),
    ("", "o", r"(in|out)_sampler\.0", r"\1_texture"), ("", "o", r"(?:in|out)_sampler\.1", "SECOND WORD"),
    ("", "o", r"(in|out)_samplers\.0", r"\1_textures.0"), ("", "o", r"(in|out)_samplers\.2", r"\1_textures.1"), ("", "o", r"(?:in|out)_samplers\.[13]", "SECOND WORD"), ("", "o", r"(in|out)_samplers", r"\1_textures"),
    ("", "o", r"(in|out)_sampler", r"\1_texture"),
    *(("alias/", "n", rf"instances\[#-?\d+\]\.Textures\[{i}\]", x) for i, x in enumerate(("Tex", "FullbrightTex", "NormalTex", "SkinMaskTex", "GloveTex", "GloveHeightTex", "NailTex"))),
    ("alias/alias", "o", r"(Fog|ScreenDither)", r"Batch\1"), ("alias/alias", "o", r"Frame([A-Z]\w+)", r"\1"),  # the batch's own beside the frame's
]
# (a)'s: names of the old side without one on the new: (the files, the name, why)
GONE = [
    ("", r"ViewProj|EyePos|(?:ViewProj|EyePos)Mono", "each eye's are QvrEyes' (the prelude)"),
    ("", r"QvrDepthRange", "all of it, always"),
    ("", r"qvr_unused_\w+", "a loose uniform that this stage does not read: a hole of glsl_to_vk.py's block"),
    ("", r"LightClustersRight", "the back half of LightClusters"),
    ("", r"(?:in|out)_nmsampler", "the last two of in_textures"), ("", r"call_data\[#0\]\.sppadding", "a hole"),
    ("world/world.frag", r"Tex|FullbrightTex|NormalTex|SpecTex", "in_textures: OpenGL's path without handles bound them"),
    ("alias/alias.vert", r"ShadowClip", "the wound paint's: never set"),
]
# ... and of the new side without one on the old
ADDED = [
    ("", r"QvrViewProj|QvrEyePos|Target", "the prelude's"),
    ("alias/", r"instances\[#0\]\.Textures\[7\]", "a hole"),
    ("post/mirror", r"THE LAYER", "which eye the window shows"),
]
# view images that two texts call differently
SAME = [{"LiquidDepth", "SceneDistances", "Distances"}, {"WetRain", "RainMap"}]
# (b) can't show these: (the file, a setting or define, what the old text needs to be the same as the new one, why the two give the same)
LISTED = [
    ("world/world.frag", "QVR_LITE_NODETAIL", ("bool detail_on = Detail.x > 0.", "bool detail_on = false && Detail.x > 0."), "without details the old text still multiplied the colour by mix(1, 1, ...)"),
]
# types that may differ: (the name, old, new, why)
TYPES = [
    (r".*", r"[iu]?sampler(\w+?)", r"[iu]?sampler(\w+?)Array", "a layer an eye"), (r".*", r"[iu]?sampler\w+", r"uint", "a texture's number"),
    (r"LightClusters", r"uimage3D", r"usampler3D", "read as a texture"), (r"MVP|Eye", r".*", r".*\[2\]", "each eye's"),
    (r"call_data\[#0\]\.\w+", r"uvec2|int", r"uint", "a handle; a number from 0"), (r"(?:in|out)_textures?", r"uvec\d", r"uint|uvec\d", "handles"),
]
SETTINGS = {"NO_PARALLAX": ["QVR_LITE_NOPARALLAX"], "NO_CARVE": ["QVR_LITE_NOCARVE"], "NO_NORMALMAPS": ["QVR_LITE_NOBUMP"], "NO_AO": ["QVR_LITE_NOAO", "QVR_ALITE_NOAO"],
            "NO_CAUSTICS": ["QVR_LITE_NOCAUSTICS"], "NO_RETROLIGHT": ["QVR_LITE_NORETROLIGHT"], "NO_DETAIL": ["QVR_LITE_NODETAIL"], "NO_MAPSHADOWS": ["QVR_LITE_NOMAPSHADOW"],
            "NO_DLIGHT_FALLOFF": ["QVR_LITE_NODLFALLOFF"], "NO_PORTALLIGHTS": ["QVR_LITE_NOPORTALLIGHT"], "PLAIN_LIGHTS": ["QVR_LITE_PLAINLIGHT"], "RIG_NOT_ON_WORLD": ["QVR_LITE_RIGNOWORLD"],
            "MODEL_VERTEX_LIGHT": ["QVR_APLAIN_VLIGHT"], "MODEL_NO_FULLBRIGHT": ["QVR_APLAIN_NOFB"],
            **{f"MODEL_NO_{n}": [f"QVR_APLAIN_NO{n}"] for n in ("SKIN", "GLOW", "WOUNDS", "DENTS", "STUMP", "BUMP", "MORPH", "RIM", "AO", "DLIGHTS")}}
IGNORED = {"BINDLESS", "REVERSED_Z", "QVR_MP", "QVR_VIEW", "QVR_MULTIVIEW", "QVR_SHADER_AB", "QVR_FEW_STORAGE_BLOCKS", "QVR_QUEST", "QVR_ES_CHOICE"}


class Bad(Exception):
    pass


# ---- SPIR-V

ELEMENTWISE = {109, 110, 111, 112, 113, 114, 115, 124, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177,
               178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 194, 195, 196, 197, 198, 199, 200, 156, 157, 207, 208, 209, 210, 211, 212, 213, 214, 215}
COMMUTATIVE = {128, 129, 132, 133, 164, 165, 166, 167, 170, 171, 180, 181, 182, 183, 197, 198, 199}
GREATER = {172: 176, 173: 177, 174: 178, 175: 179, 186: 184, 187: 185, 190: 188, 191: 189}  # a > b as b < a
EXT_WHOLE = {33, 34, 35, 36, 52, 53, *range(54, 66), 66, 67, 68, 69, 70, 71, 72}  # GLSL.std.450's that aren't a component at a time
EXT_COMMUTATIVE = {37, 38, 39, 40, 41, 42}
SAMPLES = {87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98}
QUERIES = {103, 104, 105, 106, 107}
GENERIC, IMAGE_WRITE = -1, 99
INT_CASTS = {124}


def words_of(data):
    return struct.unpack(f"<{len(data) // 4}I", data)


def text_at(w):
    return struct.pack(f"<{len(w)}I", *w).split(b"\0", 1)[0].decode("utf-8", "replace")


class Module:
    def __init__(self, data):
        w = words_of(data)
        self.names, self.members, self.decor, self.memberdecor, self.types, self.values, self.globals, self.code, self.entry = {}, {}, collections.defaultdict(dict), collections.defaultdict(dict), {}, {}, {}, [], None
        self.stage, self.spec = None, {}
        i, functions, now = 5, {}, None
        while i < len(w):
            n, op = w[i] >> 16, w[i] & 0xFFFF
            a = w[i + 1:i + n]
            if op == 5:
                self.names[a[0]] = text_at(a[1:])
            elif op == 6:
                self.members[a[0], a[1]] = text_at(a[2:])
            elif op == 71:
                self.decor[a[0]][a[1]] = a[2] if len(a) > 2 else 1
            elif op == 72:
                self.memberdecor[a[0], a[1]][a[2]] = a[3] if len(a) > 3 else 1
            elif op == 15:
                self.stage, self.entry = a[0], a[1]
            elif 19 <= op <= 39:
                self.types[a[0]] = (op, a[1:])
            elif op in (41, 42, 43, 44, 46, 48, 49, 50, 51, 1):
                self.values[a[1]] = (op, a[0], a[2:])
            elif op == 59 and now is None:
                self.globals[a[1]] = (a[0], a[2])
            elif op == 54:
                now = functions.setdefault(a[1], [])
            elif op == 56:
                now = None
            elif now is not None:
                now.append((op, a))
            i += n
        self.functions = functions

    # -- types
    def leaves(self, t):
        """The names of a type's numbers, in order: ['.0', '.1'], ['.Fog.0', ...]."""
        op, a = self.types[t]
        if op in (20, 21, 22):
            return [""]
        if op == 23:
            return [f".{i}" for i in range(a[1])]
        if op == 24:
            return [f"[{i}]{x}" for i in range(a[1]) for x in self.leaves(a[0])]
        if op == 28:
            return [f"[{i}]{x}" for i in range(self.values[a[1]][2][0]) for x in self.leaves(a[0])]
        if op == 30:
            return [f".{self.members.get((t, i), i)}{x}" for i, m in enumerate(a) for x in self.leaves(m)]
        return [""]

    def scalar(self, t):
        op, a = self.types[t]
        while op in (23, 24, 28, 29):
            op, a = self.types[a[0]]
        return {20: "bool", 21: "int" if len(a) > 1 and a[1] else "uint", 22: "float"}.get(op, "?")

    def type_name(self, t):
        op, a = self.types[t]
        if op == 23:
            return {"float": "vec", "int": "ivec", "uint": "uvec", "bool": "bvec"}[self.scalar(t)] + str(a[1])
        if op == 24:
            return f"mat{a[1]}x{self.types[a[0]][1][1]}"
        if op == 28:
            return f"{self.type_name(a[0])}[{self.values[a[1]][2][0]}]"
        if op == 29:
            return f"{self.type_name(a[0])}[]"
        if op == 30:
            return "{" + " ".join(f"{self.type_name(m)} {self.members.get((t, i), i)};" for i, m in enumerate(a)) + "}"
        if op == 27:
            return self.type_name(a[0])
        if op == 25:
            kind = {1: "2D", 2: "3D", 3: "Cube", 0: "1D", 6: "Subpass"}[a[1]] + ("MS" if a[4] else "") + ("Array" if a[3] else "") + ("Shadow" if a[2] == 1 else "")
            return {"float": "", "int": "i", "uint": "u"}[self.scalar(a[0])] + ("image" if a[5] == 2 and a[1] != 6 else "sampler") + kind
        return self.scalar(t) if op in (20, 21, 22) else f"type{op}"


INTERN = {}


def h(*x):
    return hash(x)


def s(text):
    if text not in INTERN:
        INTERN[text] = int.from_bytes(hashlib.blake2b(text.encode(), digest_size=7).digest(), "little")
    return INTERN[text]


class Canon:
    """What a module's one function does, without names of its own."""
    def __init__(self, module, rename, explain=False, view=0, without=(), right=True, halves=False):
        self.halves = halves and view == 1  # the second eye's portals and clusters lie behind the first's here
        self.right = right  # the other side has the second eye's clusters as an image of their own
        self.without = without  # outputs that the other side does not have, by their names on both sides
        self.m, self.rename, self.explain, self.said, self.view = module, rename, explain, {}, view
        self.known, self.index_of, self.sums, self.behind, self.ways = {}, {}, {}, {}, {}
        self.small = set()
        self.mask, self.twenty = self.constant("whole", 0xFFFFF), self.constant("whole", 20)
        self.events = self.work()

    def leaf(self, text):
        k = self.known.get(text)
        if k is None:
            name = self.rename(text)
            k = self.known[text] = CONSTANTS[name](self) if name in CONSTANTS else s("leaf " + name)
            if re.fullmatch(SMALL, name):
                self.small.add(k)
            if self.explain:
                self.said[k] = name
        return k

    def note(self, k, op, *parts):
        if self.explain and k not in self.said:
            self.said[k] = (op, parts)
        return k

    def show(self, k, depth=7):
        x = self.said.get(k)
        if x is None:
            return next((n for n, v in INTERN.items() if v == k), str(k) if abs(k) < 10000 else "?")
        if isinstance(x, str):
            return x
        if not depth:
            return "..."
        return f"{x[0]}(" + ", ".join(self.show(p, depth - 1) for p in x[1]) + ")"

    def work(self):
        m = self.m
        code = m.functions[m.entry]
        blocks, now, first = {}, None, None
        for op, a in code:
            if op == 248:
                now = blocks[a[0]] = []
                first = first or a[0]
            elif now is not None:
                now.append((op, a))
        # the order in which main reaches them
        order, seen, post = [], set(), []

        todo = [(first, iter(after(blocks[first][-1])))]
        seen.add(first)
        while todo:
            b, it = todo[-1]
            for x in it:
                if x not in seen:
                    seen.add(x)
                    todo.append((x, iter(after(blocks[x][-1]))))
                    break
            else:
                post.append(b)
                todo.pop()
        order = post[::-1]
        number = {b: i for i, b in enumerate(order)}
        if self.without:
            order = self.stripped(blocks, order)
            number = {b: i for i, b in enumerate(order)}
        types = {}
        for b in order:
            for op, a in blocks[b]:
                if len(a) > 1 and op not in (62, 63, 249, 250, 251, 246, 247, 252, 253, 254, 99, 228, 224, 225):
                    types[a[1]] = a[0]
        phis = {a[1]: a for b in order for op, a in blocks[b] if op == 245}
        written = set()
        for b in order:
            for op, a in blocks[b]:
                if op in (62, 63) or 227 <= op <= 242:
                    p = a[0] if op in (62, 63, 228) else a[2]
                    while p not in m.globals and p in self.chains(blocks, order):
                        p = self.chains(blocks, order)[p]
                    written.add(p)
        # A phi whose blocks all come before it is known when it is reached; a loop's starts as its place, and each round tells the loops' phis
        # further apart. As many rounds as there are such phis tell all of them.
        self.home = {a[1]: b for b in order for op, a in blocks[b] if op == 245}
        loops = [k for k, a in phis.items() if any(x in number and number[x] >= number[self.home[k]] for x in a[3::2])]
        hashes = {k: tuple(h(s("phi"), number[self.home[k]], i, s(m.scalar(phis[k][0]))) for i in range(len(m.leaves(phis[k][0])))) for k in loops}
        events = []
        for r in range(len(loops) + 1):
            events = self.round(blocks, order, number, hashes, written, types)
            new = {k: self.phi(phis[k], number) for k in loops}
            if new == hashes:
                break
            hashes = new
        self.soft = collections.Counter()  # a texel's number -> how often it is read in medium precision
        for b in order:
            for op, a in blocks[b]:
                if op in SAMPLES and 0 in m.decor.get(a[1], ()):
                    self.soft.update(self.got[a[1]])
        return events

    def stripped(self, blocks, order):
        """Without the branches in which nothing but outputs that the other side lacks was written."""
        m, pointers = self.m, {}
        for b in order:
            for op, a in blocks[b]:
                if op in (65, 66):
                    pointers[a[1]] = pointers.get(a[2], a[2])
        gone = {v for v in m.globals if (names := outputs(m, self.rename, v)) and names <= self.without}
        for b in order:
            blocks[b] = [(op, a) for op, a in blocks[b] if op != 62 or pointers.get(a[0], a[0]) not in gone]
        effects = {59, 62, 63, 99, 224, 225, *range(227, 243), 245}
        for b in reversed(order):
            op, a = blocks[b][-1]
            if op == 250 and all(blocks[x][-1][0] == 249 and not any(o in effects for o, _ in blocks[x]) for x in a[1:3]):
                ends = {blocks[x][-1][1][0] for x in a[1:3]}
                if len(ends) == 1 and not any(o == 245 for o, _ in blocks[next(iter(ends))]):
                    blocks[b][-1] = (249, (ends.pop(),))

        def reached():
            seen, todo = set(), [order[0]]
            while todo:
                b = todo.pop()
                if b not in seen:
                    seen.add(b)
                    todo += after(blocks[b][-1])
            return [b for b in order if b in seen]
        left = reached()
        for b in left:
            while b and blocks[b][-1][0] == 249:  # the only way into the next: one block
                x = blocks[b][-1][1][0]
                if x == b or sum(x in after(blocks[y][-1]) for y in left if y != x) > 1 or any(o == 245 for o, _ in blocks[x]):
                    break
                blocks[b][-1:], blocks[x] = blocks[x], [(253, ())]
                for y in after(blocks[b][-1]):  # (its followers' phis come from here now)
                    blocks[y] = [(o, tuple(b if i > 2 and i % 2 and v == x else v for i, v in enumerate(q)) if o == 245 else q) for o, q in blocks[y]]
        return reached()

    def phi(self, a, number):
        rows = sorted((number[a[i + 1]], a[i]) for i in range(2, len(a), 2) if a[i + 1] in number)
        parts, at = [self.value(v) for _, v in rows], number[self.home[a[1]]]
        return tuple(self.note(h(s("phi"), at, *(x for (p, _), v in zip(rows, parts) for x in (p, v[i]))), f"phi{at}", *(v[i] for v in parts)) for i in range(len(parts[0])))

    def chains(self, blocks, order):
        if not hasattr(self, "base"):
            self.base = {a[1]: a[2] for b in order for op, a in blocks[b] if op in (65, 66, 83)}
        return self.base

    def value(self, k, _=None):
        if k in self.got:
            return self.got[k]
        m = self.m
        if k in m.values:
            op, t, a = m.values[k]
            if op in (44, 51):
                out = tuple(x for v in a for x in self.value(v))
            elif op in (46, 1):
                out = tuple(self.constant(m.scalar(t), 0) for _ in m.leaves(t))
            else:
                out = (self.constant(m.scalar(t), a[0] if op in (43, 50) else int(op in (41, 48))),)
        else:
            out = (h(s("undefined?"), k),)
        self.got[k] = out
        return out

    def constant(self, kind, word):
        if kind in ("int", "uint"):
            kind = "whole"
        k = h(s("constant " + kind), word)
        if self.explain:
            self.said[k] = repr(struct.unpack("<f", struct.pack("<I", word))[0]) if kind == "float" else str(word)
        return k

    def path(self, p):
        """A pointer: (its variable, the text of its place, its type, the hashes in it)."""
        m = self.m
        if p in m.globals:
            t, storage = m.globals[p]
            t = m.types[t][1][1]
            name = m.names.get(p, "")
            if "BuiltIn" in m.decor[p] or 11 in m.decor[p]:
                name = f"builtin{m.decor[p][11]}"
            elif m.types[t][0] == 30 and storage in (2, 9, 12) or not name:
                name = ""  # a block: its fields' names say it
            elif storage == 1 and m.stage == 0 and name.startswith("qvr_"):
                name = name[4:]
            return p, name, t
        if p in self.places:
            return self.places[p]
        raise Bad(f"a pointer from nowhere: {p}")

    def step(self, name, t, i):
        """One index further."""
        m = self.m
        op, a = m.types[t]
        const = m.values[i][2][0] if i in m.values and m.values[i][0] in (43, 46) and m.values[i][2] else 0 if i in m.values else None
        if op == 30:
            if (t, const) in m.memberdecor and 11 in m.memberdecor[t, const]:
                return f"builtin{m.memberdecor[t, const][11]}", a[const]
            member = m.members.get((t, const), const)
            return (f"{name}.{member}" if name else str(member)), a[const]
        inner = a[0]
        if const is not None:
            return f"{name}.{const}" if op == 23 else f"{name}[{const}]", inner
        k = self.value(i)[0]
        self.note(k, "?")
        return f"{name}[#{k}]", inner

    def round(self, blocks, order, number, phis, written, types):
        m = self.m
        self.got, self.places = dict(phis), {}
        locals_, events, epoch, sampled, stored = {}, [], collections.Counter(), {}, {}

        def image(k):
            """The name of the texture behind an image or a sampled image."""
            return sampled[k]

        def place(p):
            var, name, t = self.path(p)
            if var in locals_:
                name = f"local{locals_[var]}{name}"
            return var, name, t
        for b in order:
            n = number[b]
            for op, a in blocks[b]:
                if op == 245:
                    if a[1] not in self.got:
                        self.got[a[1]] = self.phi(a, number)
                    continue
                if op in (246, 247, 0, 317, 8):
                    continue
                if op == 59:
                    self.places[a[1]] = (a[1], "", m.types[a[0]][1][1])
                    continue
                if op in (65, 66):
                    var, name, t = self.path(a[2])
                    if var not in m.globals and var not in locals_:
                        locals_[var] = len(locals_)
                    for i in a[3:]:
                        name, t = self.step(name, t, i)
                    self.places[a[1]] = (var, name, t)
                    continue
                if op == 83 and (a[2] in m.globals or a[2] in self.places):
                    self.places[a[1]] = self.path(a[2])
                    continue
                if op == 61:
                    p = a[2]
                    if p not in m.globals and p not in self.places:
                        raise Bad("a load from nowhere")
                    var, name, t = self.path(p)
                    if var not in m.globals and var not in locals_:
                        locals_[var] = len(locals_)
                    kind = m.types[t][0]
                    if kind in (25, 26, 27):
                        sampled[a[1]] = self.texture(p, name, blocks)
                        continue
                    if var in locals_:
                        name = f"local{locals_[var]}{name}"
                    if var in locals_ or var in written or m.globals[var][1] in (3, 6, 4):
                        ks = tuple(self.note(h(self.leaf(name + x), epoch[var] + epoch[0]), "now", self.leaf(name + x)) for x in m.leaves(t))
                        if var in m.globals and m.globals[var][1] == 3:  # an output read back is what was stored in it
                            last = [stored.get(name + x) for x in m.leaves(t)]
                            ks = tuple(l[1] if l and self.surely(l[0], b, blocks, order) else k for l, k in zip(last, ks))
                    else:
                        ks = tuple(self.leaf(name + x) for x in m.leaves(t))
                    self.got[a[1]] = ks
                    continue
                if op == 86:
                    sampled[a[1]] = sampled[a[2]]
                    continue
                if op == 100:
                    sampled[a[1]] = sampled[a[2]]
                    continue
                if op == 62:
                    var, name, t = self.path(a[0])
                    if var not in m.globals and var not in locals_:
                        locals_[var] = len(locals_)
                    if var in locals_:
                        name = f"local{locals_[var]}{name}"
                    v = self.value(a[1])
                    epoch[var] += 1
                    for x, k in zip(m.leaves(t), v):
                        stored[name + x] = b, k
                        if self.rename(name + x) in ("SECOND WORD", *self.without):
                            continue
                        events.append((n, s("store"), self.leaf(name + x), k))
                    continue
                if op in SAMPLES:
                    name, t = sampled[a[2]]
                    coords = self.value(a[3])
                    coords, name = self.layer(coords, name, t)
                    rest = [self.value(x) for x in ([a[4]] if op in (89, 90, 93, 94, 96, 97) else [])]
                    at = 5 if rest else 4
                    operands = (a[at], *(x for i in a[at + 1:] for x in self.value(i))) if len(a) > at else (0,)
                    if op == 95 and len(a) > 4:  # a fetch: its level or its sample
                        operands = (a[4], *(x for i in a[5:] for x in self.value(i)))
                    if op == 98:  # a read of an image is a fetch of its level 0
                        op, operands = 95, (2, self.constant("whole", 0))
                    k = h(s("sample"), op, name, self.kind(t), *coords, *(x for v in rest for x in v), *operands)
                    self.note(k, f"sample{op}", name, *coords, *(x for v in rest for x in v), *operands[1:])
                    self.got[a[1]] = tuple(self.note(h(k, i), f"comp{i}", k) for i in range(len(m.leaves(a[0]))))
                    continue
                if op in QUERIES:
                    name, t = sampled[a[2]]
                    name = self.layer((), name, t)[1]
                    more = tuple(x for i in a[3:] for x in self.value(i))
                    self.got[a[1]] = tuple(self.note(h(s("query"), op, name, i, *more), f"query{op}.{i}", name, *more) for i in range(len(m.leaves(a[0]))))
                    if self.halves and op == 103 and name == HALVES:
                        self.got[a[1]] = self.got[a[1]][:2] + (LAYERS,)
                    continue
                if op == IMAGE_WRITE:
                    name, t = sampled[a[0]]
                    parts = [self.note(h(s("vec"), *self.value(x)), "vec", *self.value(x)) for x in a[1:3]]
                    events.append((n, s("write"), name, *parts))
                    continue
                if op in (224, 225):
                    epoch[0] += 1
                    events.append((n, s("barrier"), *(self.value(x)[0] for x in a)))
                    continue
                if 227 <= op <= 242 and op != 228:
                    var, name, t = self.path(a[2])
                    epoch[var] += 1
                    k = h(s("atomic"), op, self.leaf(name), epoch[var] + epoch[0], *(x for i in a[5:] for x in self.value(i)))
                    events.append((n, k))
                    self.got[a[1]] = (self.note(k, f"atomic{op}", self.leaf(name)),)
                    continue
                if op == 249:
                    events.append((n, s("goto"), number[a[0]]))
                elif op == 250:
                    events.append((n, s("if"), self.value(a[0])[0], number[a[1]], number[a[2]]))
                elif op == 251:
                    events.append((n, s("switch"), self.value(a[0])[0], number[a[1]], *((x if i % 2 == 0 else number[x]) for i, x in enumerate(a[2:]))))
                elif op in (252, 253, 254, 255, 4416, 5380):
                    events.append((n, s("end"), {5380: 252, 4416: 252}.get(op, op)))
                else:
                    self.got[a[1]] = self.compute(op, a)
        self.sampled = sampled
        return events

    def surely(self, a, b, blocks, order):
        """Whether block a, the last one before b that stored something, is on every way to b and in no loop (what stood before it doesn't come again)."""
        def reached(todo, without):
            seen = set()
            while todo:
                x = todo.pop()
                if x not in seen and x != without:
                    seen.add(x)
                    todo += after(blocks[x][-1])
            return seen
        if (a, b) not in self.ways:
            self.ways[a, b] = b not in reached([order[0]], a) and a not in reached(after(blocks[a][-1]), None)
        return self.ways[a, b]

    def layer(self, coords, name, t):
        """A place in an image of the eyes: without the layer when that is the view's."""
        here = {self.constant("whole", self.view), self.constant("float", 0x3F800000 if self.view else 0), s("leaf THE LAYER")}
        if self.m.types[t][0] == 27:
            t = self.m.types[t][1][0]
        arrayed = self.m.types[t][1][3]
        if arrayed and coords and coords[-1] in here:
            coords = coords[:-1]
        if self.halves and coords and name == HALVES:
            coords, name = ((*coords[:-1], self.behind[coords[-1]]), name) if coords[-1] in self.behind else (coords, s("the first eye's portals"))
        if self.halves and coords and name == CLUSTERS:  # (LIGHT_TILES_Z slices further; they were an image of their own)
            slices, deep = self.sums.get(coords[-1], ()), self.constant("whole", 32)
            coords, name = ((*coords[:-1], next(x for x in slices if x != deep)), RIGHT if self.right else CLUSTERS) if deep in slices else (coords, s("the first eye's clusters"))
        return coords, name

    def texture(self, p, name, blocks):
        """An image loaded from the table: by what its index is; one of its own: by its name."""
        t = self.path(p)[2]
        m = re.fullmatch(r"(?:QvrT\w+|QvrSmp\w*|QvrTextures)\[#(-?\d+)\]", name)
        if not m:
            return self.leaf(name), t
        return self.index(int(m[1])), t

    def kind(self, t):
        """2D, 3D, a cube; many samples; floats or whole numbers."""
        a = self.m.types[self.m.types[t][1][0] if self.m.types[t][0] == 27 else t][1]
        return h(s("kind"), a[1] if a[1] != 6 else 1, a[4], s(self.m.scalar(a[0])))

    def index(self, k):
        """Without the mask, the shift and the casts of a texture's number."""
        return self.index_of.get(k, k)

    def compute(self, op, a):
        m = self.m
        count = len(m.leaves(a[0]))
        if op == 1:
            return tuple(self.constant(m.scalar(a[0]), 0) for _ in range(count))
        if op == 80:
            return tuple(x for i in a[2:] for x in self.value(i))
        if op == 81:
            t, v = self.type_of(a[2]), self.value(a[2])
            at, size = 0, len(v)
            for i in a[3:]:
                kind, x = m.types[t]
                parts = [x[0]] * i if kind in (23, 24, 28) else list(x[:i])
                at += sum(len(m.leaves(y)) for y in parts)
                t = x[0] if kind in (23, 24, 28) else x[i]
            return v[at:at + len(m.leaves(t))]
        if op == 82:
            t, v, w = self.type_of(a[3]), list(self.value(a[3])), self.value(a[2])
            at = 0
            for i in a[4:]:
                kind, x = m.types[t]
                parts = [x[0]] * i if kind in (23, 24, 28) else list(x[:i])
                at += sum(len(m.leaves(y)) for y in parts)
                t = x[0] if kind in (23, 24, 28) else x[i]
            v[at:at + len(w)] = w
            return tuple(v)
        if op == 79:
            v = self.value(a[2]) + self.value(a[3])
            return tuple(v[i] if i < len(v) else 0 for i in a[4:])
        if op in (83, 400):
            return self.value(a[2])
        if op == 142 or op == 143:  # a vector or matrix times a number
            v, x = self.value(a[2]), self.value(a[3])[0]
            return tuple(self.product(c, x) for c in v)
        if op == 124:
            v = self.value(a[2])
            out = []
            for c in v:
                k = c if m.scalar(a[0]) != "float" and self.scalar_of(a[2]) != "float" else h(s("bits"), s(m.scalar(a[0]) == "float" and "f" or "i"), c)
                out.append(self.note(k, "bits", c) if k != c else c)
            return tuple(out)
        if op == 12:
            which, vs = a[3], [self.value(x) for x in a[4:]]
            if which in EXT_WHOLE:
                k = h(s("ext"), which, *(x for v in vs for x in v))
                self.note(k, f"glsl{which}", *(x for v in vs for x in v))
                return tuple(self.note(h(k, i), f"comp{i}", k) for i in range(count)) if count > 1 else (k,)
            out = []
            for i in range(count):
                parts = [v[i] if len(v) > 1 else v[0] for v in vs]
                if which in EXT_COMMUTATIVE:
                    parts.sort()
                out.append(self.note(h(s("ext"), which, *parts), f"glsl{which}", *parts))
            return tuple(out)
        vs = [self.value(x) for x in a[2:]] if op != 68 else []
        if op in ELEMENTWISE:
            if 172 <= op <= 179 and op % 2 and any(v[0] in self.small for v in vs):  # a number of 0 to 255 is the same with and without a sign
                op = {173: 172, 175: 174, 177: 176, 179: 178}[op]
            if op == 111 and vs[0][0] in self.small:
                op = 112
            if op in GREATER:
                op, vs = GREATER[op], vs[::-1]
            if op == 169:
                vs[0] = vs[0] if len(vs[0]) == count else vs[0] * count
            out = []
            for i in range(count):
                parts = [v[i] if len(v) > 1 else v[0] for v in vs]
                if op == 133 or op == 132:
                    out.append(self.product(*parts) if op == 133 else self.note(h(132, *sorted(parts)), "*", *sorted(parts)))
                    continue
                if op in COMMUTATIVE:
                    parts.sort()
                nothing = self.constant("whole" if op in (128, 135) else "float", 0)
                if op == 128:
                    self.sums[h(op, *parts)] = parts
                    if (half := h(135, LAYERS, self.constant("whole", 2))) in parts:
                        self.behind[h(op, *parts)] = next((x for x in parts if x != half), half)
                if op in (111, 112) and parts[0] in self.behind:
                    self.behind[h(op, *parts)] = h(op, self.behind[parts[0]])
                if op in (128, 129) and nothing in parts:
                    out.append(next((x for x in parts if x != nothing), nothing))
                    continue
                k = h(op, *parts)
                out.append(self.note(k, f"op{op}", *parts))
                if op == 199 and self.mask in parts:
                    self.index_of[k] = self.index(next((x for x in parts if x != self.mask), self.mask))
                if op == 194 and parts[1] == self.twenty:
                    self.index_of[k] = self.index(parts[0])
            return tuple(out)
        if op == 148:  # dot
            nothing = self.constant("float", 0)
            if any(set(v) == {nothing} for v in vs):
                return (nothing,)
            pair = sorted([h(*vs[0]), h(*vs[1])])
            self.note(pair[0], "vec", *(vs[0] if h(*vs[0]) == pair[0] else vs[1]))
            self.note(pair[1], "vec", *(vs[1] if h(*vs[1]) == pair[1] else vs[0]))
            return (self.note(h(148, *pair), "dot", *pair),)
        if op == 68:  # a buffer's length
            return (self.leaf("length of " + self.path(a[2])[1] + str(m.members.get((self.path(a[2])[2], a[3]), a[3]))),)
        flat = [x for v in vs for x in v]
        k = h(op, *flat)
        self.note(k, f"op{op}", *flat)
        return tuple(self.note(h(k, i), f"comp{i}", k) for i in range(count)) if count > 1 else (k,)

    def product(self, x, y):
        x, y = sorted((x, y))
        one = self.constant("float", 0x3F800000)
        if one in (x, y):
            return y if x == one else x
        return self.note(h(133, x, y), "*", x, y)

    def scalar_of(self, k):
        return self.m.scalar(self.type_of(k))

    def type_of(self, k):
        if k in self.m.values:
            return self.m.values[k][1]
        if not hasattr(self, "result_types"):
            self.result_types = {a[1]: a[0] for op, a in self.m.functions[self.m.entry] if len(a) > 1 and op not in (62, 63, 249, 250, 251, 246, 247, 254, 99, 224, 225, 228, 248)}
        return self.result_types[k]


# ---- the two sides

SMALL = r"in_(?:styles|indices)\.\d|call_data\[#-?\d+\]\.layer"  # these were signed, and are never below 0
HALVES, CLUSTERS, RIGHT = s("leaf PortalScene"), s("leaf LightClusters"), s("leaf LightClustersRight")
LAYERS = s("how many layers the portals of both eyes have")
CONSTANTS = {"NOTHING": lambda c: c.constant("whole", 0), "ZERO": lambda c: c.constant("float", 0), "ONE": lambda c: c.constant("float", 0x3F800000)}


def undone(side, f, *tags, view=None):
    """What a place of this side and file is called on both. view: the eye that is looked at (None: either)."""
    eye = r"\d" if view is None else str(view)
    rules = [(re.compile(rf"(?<!\w)(?:{a})(?!\w)".replace("[V\\]", f"[{eye}\\]")), b) for files, which, a, b in RENAMED if (f.startswith(files) or files in tags) and which in (side, "b")]

    def go(name):
        for a, b in rules:
            name = a.sub(b, name)
        return b if (b := next((x for x in ("SECOND WORD", "THE LAYER", *CONSTANTS) if x in name), "")) else name
    return go


def after(end):
    """The blocks that a block's last instruction goes to."""
    op, a = end
    return [a[0]] if op == 249 else [a[1], a[2]] if op == 250 else [a[1], *a[3::2]] if op == 251 else []


def outputs(m, rename, v):
    """A stage output's numbers, by their names on both sides."""
    t, storage = m.globals[v]
    return {rename(m.names.get(v, "") + x) for x in m.leaves(m.types[t][1][1])} - {"SECOND WORD"} if storage == 3 and m.types[m.types[t][1][1]][0] != 30 and 11 not in m.decor[v] else set()


class Old:
    """B4's texts as files, made into SPIR-V by glsl_to_vk.py's rules."""
    def __init__(self, ref, out):
        self.folder, self.out = f"{out}/old", out
        texts = shader_port.old_texts(ref) if ref else shader_port.read_folder(self.folder)
        for f in texts if ref else ():  # what the ES text alone said stays where it is the Quest's choice now (shader_port.py)
            texts[f] = re.sub(r"^uniform (mat4|sampler2D)", lambda m: f"layout({'location' if m[1] == 'mat4' else 'binding'}=0) uniform {m[1]}", texts[f], flags=re.M)  # (imgui's: glsl_to_vk.py wants a place)
            texts[f] = re.sub(r"\bGL_ES\b", "QVR_ES_CHOICE" if f in shader_port.QUEST_CHOICE else "QVR_ES_WORDS", texts[f])
        if ref:
            shader_port.put_folder(self.folder, texts)
            os.makedirs(f"{out}/work", exist_ok=True)
        self.files, self.texts, self.said = set(texts), {}, {}
        self.opts = argparse.Namespace(push_limit=256, nonuniform=False, zero_base=False)

    def expanded(self, f):
        if f not in self.texts:
            self.texts[f] = shader_move.expand(self.folder, f)
        return self.texts[f]

    def words(self, f):
        if f not in self.said:
            self.said[f] = set(re.findall(r"[A-Za-z_]\w*", re.sub(r"//[^\n]*", "", self.expanded(f)).replace("QVR_WORLD_ARRAYS", "WORLD_ARRAYS")))
        return self.said[f]

    def text(self, f, defines, mended=False):
        d = dict(defines)
        head = "#version 430\n" + ("#extension GL_OVR_multiview2 : require\nlayout(num_views = 2) in;\n" if "QVR_MULTIVIEW" in d and f.endswith(".vert") else
                                   "#extension GL_OVR_multiview2 : require\n" if "QVR_MULTIVIEW" in d else "")
        d.setdefault("QVR_VIEW", "0")
        return head + "".join(f"#define {k} {v}\n" for k, v in sorted(d.items())) + (self.mended(f, d) if mended else self.expanded(f))

    def mended(self, f, d):
        text = self.expanded(f)
        for file, define, (a, b), _ in LISTED:
            if file == f and define in d:
                if text.count(a) != 1:
                    raise Bad(f"LISTED: {a!r} is {text.count(a)} times in {f}")
                text = text.replace(a, b)
        return text


def cached(out, key, make):
    """A file's bytes by what it is made from."""
    path = f"{out}/cache/{hashlib.sha1(key.encode()).hexdigest()[:20]}"
    for _ in range(20):
        try:
            with open(path, "rb") as f:
                return f.read()
        except FileNotFoundError:
            break
        except PermissionError:  # another process puts it there at this moment (Windows)
            time.sleep(0.05)
    data = make()
    os.makedirs(f"{out}/cache", exist_ok=True)
    temp = f"{path}.{os.getpid()}.{hash(key) & 0xFFFF}"
    with open(temp, "wb") as f:
        f.write(data)
    try:
        os.replace(temp, path)
    except PermissionError:  # another process has just put the same there
        pass
    return data


def tool(sdk, name, *args, data=None):
    r = subprocess.run([os.path.join(os.path.dirname(sdk["glslc"]), name + (".exe" if os.name == "nt" else "")), *args], input=data, capture_output=True)
    if r.returncode:
        raise Bad(f"{name}: " + (r.stderr + r.stdout).decode("utf-8", "replace")[:1500])
    return r.stdout


def old_program(old, sdk, files, mended=False):
    """{ext: (file, defines)} -> {ext: SPIR-V}; mended: with what LISTED says"""
    texts = {}
    for e, (f, d) in files.items():
        text = old.text(f, d, mended)

        def preprocess():
            path = f"{old.out}/work/{os.getpid()}.{e}"
            with open(path, "w", encoding="utf-8", newline="\n") as x:
                x.write(text)
            return tool(sdk, "glslang", "-E", "-S", e, path)
        texts[e] = re.sub(r"\n\s*\n+", "\n", cached(old.out, "E" + text, preprocess).decode("utf-8").replace("\r", ""))
    made, _, issues = glsl_to_vk.transform(texts, old.opts)
    for e, x in made.items():
        if "gl_LastFragDepthARM" in x:
            made[e] = re.sub(r"\bgl_LastFragDepthARM\b", "subpassLoad(QvrTileDepth).r", x).replace("\nlayout(", "\nlayout(input_attachment_index = 1, set = 3, binding = 1) uniform subpassInput QvrTileDepth;\nlayout(", 1)

    def compiled(e, text):
        def go():
            path = f"{old.out}/work/{os.getpid()}.vk.{e}"
            with open(path, "w", encoding="utf-8", newline="\n") as x:
                x.write(text)
            tool(sdk, "glslang", "-V", "--target-env", "vulkan1.1", "-S", e, "-o", path + ".spv", path)
            with open(path + ".spv", "rb") as x:
                return x.read()
        return cached(old.out, f"V{e}" + text, go)
    return {e: compiled(e, t) for e, t in made.items()}


class New:
    def __init__(self, folder):
        self.folder = folder
        self.list = pack.List(f"{folder}/programs.txt", "programs.txt")
        if self.list.errors:
            raise Bad("\n".join(self.list.errors))
        with open(f"{folder}/prelude.glsl", encoding="utf-8") as f:
            self.prelude = f.read()
        self.texts = {}
        fixed = [f"QVR_VB_{n} {i}" for i, n in enumerate(pack.VIEW_BLOCKS)] + [f"QVR_VS_{n} {i}" for i, n in enumerate(pack.VIEW_STORAGES)] + [f"QVR_VI_{n[0]} {i}" for i, n in enumerate(pack.VIEW_IMAGES)]
        self.fixed = fixed + [f"QVR_{n} " + (f"{1 << b}u" if w == 1 else f"((QVR_SETTINGS >> {b}) & {(1 << w) - 1}u)") for n, (b, w) in self.list.settings.items()]

    def text(self, f):
        if f not in self.texts:
            self.texts[f] = pack.Text(self.folder, f, lambda x: x, "programs.txt")
            if self.texts[f].errors:
                raise Bad("\n".join(self.texts[f].errors))
        return self.texts[f]

    def list_file(self, program, ext):
        return next(p for p in self.list.programs if p.name == program).files[{"vert": "vs", "frag": "fs", "comp": "cs"}[ext]]

    def source(self, stage, f, defines, settings, quest, big=False):
        t = self.text(f)
        head = ["#version 460", "#extension GL_GOOGLE_cpp_style_line_directive : require", f"#define QVR_{stage.upper()} 1", "#define QVR_MP" + (" mediump" if quest else "")]
        head += ["#define QVR_QUEST 1", "precision highp float;", "precision highp int;"] if quest else []
        head += [f"#define QVR_BAKED_SETTINGS {settings}u"] + [f"#define {k} {v}" for k, v in sorted(defines.items())] + [f"#define {x}" for x in self.fixed]
        return "\n".join(head + ["#define QVR_BIG_BLOCK 1"] * big) + f"\n{self.prelude}\n{t.text}"


def new_stage(new, out, sdk, stage, f, defines, settings, quest, big=False):
    def go(source):
        r = pack.run([sdk["glslc"], f"-fshader-stage={pack.GLSLC_STAGE[stage]}", f"--target-env={pack.TARGET}", "-O0", "-o", "-", "-"], source.encode())
        if r.returncode:
            raise Bad(f"{f}: " + r.stderr.decode("utf-8", "replace")[:1500])
        return r.stdout
    source = new.source(stage, f, defines, settings, quest, big)
    return cached(out, f"N{stage}" + source, lambda: go(source))


PASSES = ["--set-spec-const-default-value", "0:255 1:0 2:0", "--freeze-spec-const", "--fold-spec-const-op-composite", "--ccp", "--eliminate-dead-branches", "-O", "--ccp", "--eliminate-dead-branches", "--merge-blocks", "-O"]


def optimised(out, sdk, code):
    return cached(out, "O" + " ".join(PASSES) + hashlib.sha1(code).hexdigest(), lambda: tool(sdk, "spirv-opt", "--target-env=vulkan1.1", "--scalar-block-layout", *PASSES, "-", "-o", "-", data=code))


def with_view(code, view):
    """gl_ViewIndex's loads as a constant."""
    w = list(words_of(code))
    i, var, types, ints, at = 5, set(), {}, {}, None
    while i < len(w):
        n, op = w[i] >> 16, w[i] & 0xFFFF
        if op == 71 and w[i + 2] == 11 and w[i + 3] == 4440:
            var.add(w[i + 1])
        elif op == 21:
            types[w[i + 1]] = w[i + 3]
        elif op == 43 and w[i + 1] in types and w[i + 3] == view:
            ints[w[i + 1]] = w[i + 2]
        elif op == 54 and at is None:
            at = i
        i += n
    if not var:
        return code
    add, i = [], 5
    while i < len(w):
        n, op = w[i] >> 16, w[i] & 0xFFFF
        if op == 61 and w[i + 3] in var:
            t = w[i + 1]
            if t not in ints:
                ints[t] = w[3]
                w[3] += 1
                add += [4 << 16 | 43, t, ints[t], view]
            w[i:i + n] = [4 << 16 | 83, t, w[i + 2], ints[t]] + [1 << 16] * (n - 4)
        i += n
    return struct.pack(f"<{len(w) + len(add)}I", *w[:at], *add, *w[at:])


# ---- which new program an old one is

def known_defines(d):
    """An old stage's defines: (those of a program of programs.txt, the names of its settings)."""
    where = {o: n for n, os_ in SETTINGS.items() for o in os_}
    return {k.replace("QVR_WORLD_ARRAYS", "WORLD_ARRAYS"): (v or "1") for k, v in d.items() if k not in IGNORED and k not in where}, sorted({where[k] for k in d if k in where} | ({"NO_MOTION"} if "QVR_MULTIVIEW" in d else set()))


def matches(old, new, files, quest):
    """The variants of programs.txt whose texts and defines these are: [(program, chosen axes, defines)]."""
    out = []
    names = {{"vert": "vs", "frag": "fs", "comp": "cs"}[e]: f for e, (f, _) in files.items()}
    want = {}
    for _, d in files.values():
        want.update(known_defines(dict(d))[0])
    for p in new.list.programs:
        if p.files != names:
            continue
        words = set().union(*(old.words(f) for f in names.values()))
        for number, chosen, only in new.list.variants(p):
            if only and only != ("quest" if quest else "pc"):
                continue
            defines = pack.defines_of(p, chosen)
            defines.update({a.name: str(chosen[a.name]) for a in p.axes})
            for a in p.axes:
                if a.words:
                    defines.update({f"{a.name}_{x.upper()}": str(i) for i, x in enumerate(a.values)})
            if all(defines.get(k, "0") == want.get(k, "0") for k in (set(defines) | set(want)) & words if not any(k.startswith(a.name + "_") for a in p.axes)):
                out.append((p, chosen, defines))
    return out


# ---- (a) and (b) of one program

class Pair:
    """A program of the old side and the new one's variant and settings."""
    def __init__(self, files, quest, program, chosen, defines, settings, where):
        self.files, self.quest, self.program, self.chosen, self.defines, self.settings, self.where = files, quest, program, chosen, defines, settings, where

    def name(self):
        return self.program + "".join(f" {k}={v}" for k, v in self.chosen.items()) + "".join(f" {x}" for x in self.settings) + (" (Quest)" if self.quest else "")


def word_of(new, names):
    out = 0
    for n in names:
        out |= 1 << new.list.settings[n][0]
    return out


def interface(m, rename):
    """What a module declares: {(kind, name on both sides): (type, place, how)}; the names twice there."""
    out, twice = {}, []

    def put(kind, name, *what):
        name = rename(name)
        if name in ("SECOND WORD", *CONSTANTS):
            return
        if (kind, name) in out:
            twice.append(name)
        out[kind, name] = what

    def fields(t, name, block, first):
        for i, x in enumerate(m.types[t][1]):
            op, a = m.types[x]
            inner = m.types[a[0]] if op in (28, 29) else (0,)
            path = f"{name}{m.members[t, i]}"
            place = (*block, i) if first else ("in", i)
            if op in (28, 29) and inner[0] == 30:
                put("field", path, "[]" if op == 29 else m.type_name(x).rsplit("}")[-1], place, "")
                fields(a[0], path + "[#0].", block, False)
            elif m.members[t, i] == "Textures":
                for j in range(m.values[a[1]][2][0]):
                    put("field", f"{path}[{j}]", "uint", place + (j,), "")
            else:
                put("field", path, m.type_name(x), place, "")
    for v, (t, storage) in m.globals.items():
        t = m.types[t][1][1]
        name, d = m.names.get(v, ""), m.decor[v]
        op, a = m.types[t]
        if 11 in d or op == 30 and any(11 in m.memberdecor[t, i] for i in range(len(a))) or re.match(r"QvrT(2D|Array|Cube|3D|MS|MSArray|U2D|I2D|U3D|extures)$|QvrSmp", name):
            continue
        if op == 30:
            fields(t, "", ("own",) if storage == 9 or d.get(33) == 31 else (d.get(34, 0), d.get(33, 0)), True)
        elif storage == 0:
            put("image", name, m.type_name(t), (d.get(34, 0), d.get(33, 0)), "")
        elif storage in (1, 3):
            put("in" if storage == 1 else "out", name[4:] if name.startswith("qvr_") else name, m.type_name(t), (d.get(30, 0), d.get(31, 0)), " ".join(w for n, w in ((14, "flat"), (13, "noperspective"), (16, "centroid"), (17, "sample")) if n in d))
    return out, twice


STATE = {}
VERSION = hashlib.sha1(open(os.path.abspath(__file__), "rb").read()).hexdigest()


def start(out, folder):
    STATE.update(old=Old(None, out), new=New(folder), sdk=pack.find_sdk(), out=out)


def compare(pair, explain=False):
    """(what (b) says of each stage: None or a word about the difference, the two sides' interfaces)"""
    old, new, sdk, out = STATE["old"], STATE["new"], STATE["sdk"], STATE["out"]
    said, faces = {}, {}
    try:
        olds = old_program(old, sdk, pair.files, True)
    except Bad as e:
        return {x: f"the old text: {e}" for x in pair.files}, {}
    for e, (f, d) in pair.files.items():
        try:
            code = new_stage(new, out, sdk, {"vert": "vs", "frag": "fs", "comp": "cs"}[e], new.list_file(pair.program, e), pair.defines, word_of(new, pair.settings), pair.quest)
        except Bad as x:
            said[e] = f"{f}: {x}"
            continue
        modules = [Module(olds[e]), Module(code)]
        fixed = [any(18 in d for k, d in m.memberdecor.items() if d.get(11) == 0) or any(18 in d for d in m.decor.values() if d.get(11) == 0) for m in modules]
        if fixed[0] and not fixed[1]:
            said[e] = f"{f}: gl_Position is no more invariant"
            continue
        tags = [pair.program, *(["WORLD_ARRAYS"] if pair.defines.get("WORLD_ARRAYS", "0") != "0" else [])]
        names = [undone(side, f, *tags) for side in "on"]
        faces[e] = [interface(m, n) for m, n in zip(modules, names)]
        outs = [set().union(*(outputs(m, n, v) for v in m.globals)) if e == "vert" else set() for m, n in zip(modules, names)]
        without = [(outs[i] - outs[1 - i]) for i in (0, 1)]

        def go():
            for view in (0, 1) if e != "comp" else (0,):
                sides = [Canon(Module(optimised(out, sdk, with_view(x, view))), undone("on"[i], f, *tags, view=view), explain, view, without[i], "QVR_MULTIVIEW" in dict(d), i == 1) for i, x in enumerate((olds[e], code))]
                x = difference(*sides, explain) or (hardened(*sides) if pair.quest else None)
                if x:
                    return (f"view {view}: " if view else "") + x
            return ""
        try:
            if explain:
                said[e] = go()
            else:  # what was equal once is, till a text, a rule or this script changes
                said[e] = cached(out, f"B{f} {pair.program} {VERSION}" + hashlib.sha1(olds[e]).hexdigest() + hashlib.sha1(code).hexdigest(), lambda: go().encode()).decode()
        except Bad as x:
            said[e] = str(x)
        said[e] = f"{f}: {said[e]}" if said[e] else None
    return said, faces


class Faces:
    """Proof (a), over all programs."""
    def __init__(self):
        self.wrong, self.all, self.wait, self.places, self.used, self.count = collections.Counter(), collections.defaultdict(set), {}, {}, set(), 0

    def listed(self, table, f, name):
        for i, (files, pattern, *_) in enumerate(table):
            if f.startswith(files) and re.fullmatch(pattern, name):
                self.used.add((id(table), i))
                return True
        return False

    def may(self, name, a, b):
        for i, (names, old, new, _) in enumerate(TYPES):
            x, y = re.fullmatch(old, a), re.fullmatch(new, b)
            if re.fullmatch(names, name) and x and y and x.groups() == y.groups():
                self.used.add((id(TYPES), i))
                return True
        return a == b

    def pair(self, pair, faces):
        for e, ((old, old2), (new, new2)) in faces.items():
            f, said = pair.files[e][0], lambda x: self.wrong.update([f"{f}: {x}"])
            for x in {*old2, *new2} - {"ViewProj", "EyePos", "ViewProjMono", "EyePosMono"}:
                if x not in new2 or not (re.search(r"_resolve|distances", f)):  # (one of many samples and one of one: only one is ever read)
                    said(f"{x} stands for two things")
            self.count += len(old)
            for (kind, name), (kind_type, place, how) in old.items():
                self.all[name].add(kind_type)
                k = next((k for k in ((kind, name), ("field", name)) if k in new and (k[0] == kind or kind == "image")), None)
                if not k:
                    if not self.listed(GONE, f, name):
                        said(f"{kind} {name} ({kind_type}) has no place")
                    continue
                t2, p2, h2 = new[k]
                if not self.may(name, kind_type, t2):
                    said(f"{kind} {name}: {kind_type}, now {t2}")
                if how != h2:
                    said(f"{kind} {name}: {how or 'smooth'}, now {h2 or 'smooth'}")
                if (e, kind) in (("vert", "in"), ("frag", "out")) and place != p2:
                    said(f"{kind} {name}: at {place}, now {p2}")
                if kind == "field" and place[0] == 0 and 16 <= place[1] < 32 and p2[0] == 2 and place[1] - 16 != p2[1]:
                    said(f"{name}: buffer {place[1] - 16}, now {p2[1]}")
            for (kind, name), what in new.items():
                if (kind, name) not in old:
                    self.wait.setdefault((name, what[0]), f)
                if what[1][0] == 0 and what[1][:2] != (0, 2) and kind in ("field", "image") and "[#" not in name:  # a view's (block 2 is each effect's own): one place in all the programs
                    if self.places.setdefault(name, what[1]) != what[1]:
                        said(f"{name} at {what[1]}, elsewhere at {self.places[name]}")
                    if self.places.setdefault(what[1], name) != name and not any({name, self.places[what[1]]} <= x for x in SAME):
                        said(f"{name} at {what[1]}, elsewhere {self.places[what[1]]} is there")
            # the blocks that C fills keep their fields' order
            for where in {(p[:2] if p[0] != "in" else n.rsplit(".", 1)[0]) for (k, n), (_, p, _) in new.items() if k == "field" and p[0] != "own"}:
                names = [n for p, n in sorted((p, n) for (k, n), (_, p, _) in new.items() if k == "field" and (p[:2] if p[0] != "in" else n.rsplit(".", 1)[0]) == where)]
                was = [n for p, n in sorted((p, n) for (k, n), (_, p, _) in old.items() if k == "field" and n in names)]
                if where != "call_data[#0]" and [n for n in names if n in was] != was:  # (a call's record is written anew)
                    said(f"the order of {[n for n in names if n in was]} was {was}")
        if set(faces) == {"vert", "frag"}:
            joins = []
            for side in (0, 1):
                outs = {p: (n, t, h) for (k, n), (t, p, h) in faces["vert"][side][0].items() if k == "out"}
                joins.append(set())
                for (k, n), (t, p, how) in faces["frag"][side][0].items():
                    if k != "in":
                        continue
                    if p in outs:
                        joins[side].add((outs[p][0], n))
                    if side and (p not in outs or outs[p][1] != t):
                        self.wrong.update([f"{pair.files['frag'][0]}: {n} ({t}) at {p} gets {outs.get(p, ('nothing',))[:2]}"])
            both = [{n for (k, n) in faces["frag"][side][0] if k == "in"} for side in (0, 1)]
            if (x := {j for j in joins[0] if j[1] in both[1]} ^ {j for j in joins[1] if j[1] in both[0]}):
                self.wrong.update([f"{pair.files['frag'][0]}: other outputs and inputs meet: {sorted(x)}"])

    def end(self):
        for (name, t), f in self.wait.items():
            if name in self.all:
                if not any(self.may(name, x, t) for x in self.all[name]):
                    self.wrong.update([f"{f}: {name} is {t}, was {sorted(self.all[name])}"])
            elif not self.listed(ADDED, f, name):
                self.wrong.update([f"{f}: {name} ({t}) is new"])
        return [f"a row of {what} fits nothing any more: {row[:2]}" for what, table in (("GONE", GONE), ("ADDED", ADDED), ("TYPES", TYPES)) for i, row in enumerate(table) if (id(table), i) not in self.used]


def difference(a, b, explain):
    if a.events == b.events:
        return None
    at = next((i for i, (x, y) in enumerate(zip(a.events, b.events)) if x != y), min(len(a.events), len(b.events)))
    text = f"{len(a.events)} and {len(b.events)} steps, the first other one {at}"
    if explain and at < min(len(a.events), len(b.events)):
        text += "".join(f"\n    {side} block {c.events[at][0]}: " + " ".join(c.show(k, 3) for k in c.events[at][1:])[:700] for side, c in (("old", a), ("new", b)))
        for x, y in zip(a.events[at], b.events[at]):
            if x != y:
                text += "\n    because " + "\n        and ".join(apart(a, b, x, y))
                break
        if len(a.events) != len(b.events):  # what one has and the other hasn't, blocks' numbers aside
            left, right = ([re.sub(r"\bphi\d+", "phi", c.show(e[1], 1) + " " + " ".join(c.show(k, 3) for k in e[2:3])) for e in c.events] for c in (a, b))
            text += "".join("\n    " + x[:260] for x in list(difflib.unified_diff(left, right, "old", "new", n=1, lineterm=""))[:40])
    return text


def hardened(a, b):
    """The Quest's: what the old text read from a texture in medium precision more often than the new one."""
    lost = [k for k, n in a.soft.items() if n > b.soft[k]]
    return f"{len(lost)} of {len(a.soft)} numbers from textures have lost their medium precision" + "".join(f"\n    {a.show(k, 3)[:300]}" for k in lost[:12] if a.explain) if lost else None


def apart(a, b, x, y):
    """The smallest parts of two expressions that differ."""
    while True:
        p, q = a.said.get(x), b.said.get(y)
        if not isinstance(p, tuple) or not isinstance(q, tuple) or p[0] != q[0] or len(p[1]) != len(q[1]):
            break
        left, right = list(p[1]), list(q[1])
        for k in p[1]:
            if k in right:
                left.remove(k)
                right.remove(k)
        # the two that are of one kind, if there are more
        two = next(((i, j) for i in left for j in right if isinstance(a.said.get(i), tuple) and isinstance(b.said.get(j), tuple) and a.said[i][0] == b.said[j][0]), None)
        if not left:
            break
        x, y = two if two and len(left) > 1 else (left[0], right[0])
    return a.show(x, 4)[:900], b.show(y, 4)[:900]


# ---- all of them

def dump_programs(dumps, out):
    """The programs that OpenGL's driver got in the dumps' runs: [(run, name, {ext: (files with that text, defines)})]."""
    path = f"{out}/programs.pkl"
    if os.path.isfile(path):
        with open(path, "rb") as f:
            return pickle.load(f)
    import shader_dump
    mover = shader_move.Mover(shader_move.Sources(TREE, B4), shader_move.read_table(subprocess.run(["git", "-C", TREE, "show", f"{B4}:{shader_move.TABLE}"], capture_output=True, check=True).stdout.decode()))
    matcher, programs = shader_move.Matcher(mover), []
    for run in shader_dump.SETS:
        for p in shader_dump.load(dumps, run):
            stages = {}
            for ext, (raw, _) in p.stages.items():
                got = matcher.of(ext, raw)
                if got:  # (an empty fragment stage is no file)
                    stages[ext] = (tuple(f for f, _ in got), tuple(sorted(re.findall(r"^#define (\w+)[ \t]*(.*)$", got[0][1], re.M))))
            if stages:
                programs.append((run, p.name, stages))
    with open(path, "wb") as f:
        pickle.dump(programs, f)
    return programs


def dumped_pairs(programs, old, new):
    seen, out, lost = set(), [], []
    for run, name, stages in programs:
        quest = run.startswith("es_")
        key = (tuple(sorted(stages.items())), quest)
        if key in seen:
            continue
        seen.add(key)
        for files in itertools.product(*(stages[e][0] for e in sorted(stages))):
            files = {e: (f, tuple(sorted(dict(stages[e][1], BINDLESS="1", **({"QVR_QUEST": "1", "QVR_ES_CHOICE": "1"} if quest else {})).items()))) for e, f in zip(sorted(stages), files)}
            if (m := matches(old, new, files, quest)):
                out.append(Pair(files, quest, m[0][0].name, m[0][1], m[0][2], sorted(set().union(*(known_defines(dict(d))[1] for _, d in files.values()))), run))
                break
        else:
            lost.append(f"{name} ({run}): no program of programs.txt has its texts and defines")
    return out, lost


def made_pairs(old, new, there):
    """The programs of programs.txt that no run of the game made, and its first and last form with each setting that its texts ask about."""
    out = []
    for p in new.list.programs:
        if p.files.get("vs", p.files.get("cs", "")).startswith("forms/"):
            continue
        if not all(os.path.exists(f"{old.folder}/{f}") for f in p.files.values()):  # (made for Vulkan: the core's self-test)
            continue
        asked = set().union(*(new.text(f).words for f in p.files.values()))
        bits = [n for n in new.list.settings if "QVR_" + n in asked and n in SETTINGS]
        forms = list(new.list.variants(p))
        for i, (_, chosen, only) in enumerate(forms):
            defines = pack.defines_of(p, chosen)
            defines.update({a.name: str(chosen[a.name]) for a in p.axes})
            for a in p.axes:
                if a.words:
                    defines.update({f"{a.name}_{x.upper()}": str(j) for j, x in enumerate(a.values)})
            for quest in ([only == "quest"] if only else [False, True]):
                bits = [x for x in bits if not (x == "MODEL_NO_RIM" and "QVR_ALIAS_LEAN" in defines)]  # (the lean form has no such rim: the old text was never made so)
                for bit in ("", *(bits if i in (0, len(forms) - 1) else ())):
                    if not bit and (p.name, tuple(chosen.items()), quest) in there:
                        continue
                    files = {}
                    for stage, f in p.files.items():
                        text = old.expanded(f)
                        d = {"BINDLESS": "0" if defines.get("WORLD_ARRAYS", "0") != "0" else "1", "REVERSED_Z": "1", "QVR_MP": "", "QVR_FEW_STORAGE_BLOCKS": "0", "QVR_SHADER_AB": "0"}
                        for k, v in defines.items():
                            k = "QVR_WORLD_ARRAYS" if k == "WORLD_ARRAYS" else k
                            if v != "0" or not re.search(rf"#\s*ifn?def\s+{k}\b|defined\s*\(?\s*{k}\b", text):
                                d[k] = v
                        d.update({k: "1" for k in SETTINGS.get(bit, ()) if k in old.words(f)})
                        if quest:
                            d.update(QVR_QUEST="1", QVR_ES_CHOICE="1", QVR_MP="mediump")
                        files[{"vs": "vert", "fs": "frag", "cs": "comp"}[stage]] = (f, tuple(sorted(d.items())))
                    out.append(Pair(files, quest, p.name, chosen, defines, [bit] if bit else [], "made"))
    return out


def all_pairs(dumps, out, old, new):
    pairs, lost = dumped_pairs(dump_programs(dumps, out), old, new) if dumps else ([], [])
    there = {(p.program, tuple(p.chosen.items()), p.quest) for p in pairs}
    return pairs + made_pairs(old, new, there), lost


# ---- planted faults: (what, the file, its text, what stands there then[, a pattern of the programs that it shows in])
FAULTS = [
    ("two fields of a block swapped", "common/framedata.glsl", ("Water;", "Water2;"), ("Water2;", "Water;")),
    ("a buffer at another's number", "alias/alias.vert", ("QVR_BUFFER(2) readonly buffer PoseBuffer",), ("QVR_BUFFER(3) readonly buffer PoseBuffer",)),
    ("a view's image at another's number", "ambient/sunvol.frag", ("QVR_VIEW_IMAGE(QVR_VI_SUN_DUST)",), ("QVR_VIEW_IMAGE(QVR_VI_SUN_VOLUME)",)),
    ("a vertex input at another place", "alias/alias.vert", ("layout(location=2) in vec2 in_uv;",), ("layout(location=5) in vec2 in_uv;",)),
    ("a varying that is no more flat", "alias/alias.vert", ("layout(location=8) flat out vec4 out_bumplight;",), ("layout(location=8) out vec4 out_bumplight;",)),
    ("a sign", "post/haze.frag", ("(z0 - eye.z) / dir.z",), ("(z0 + eye.z) / dir.z",)),
    ("the first eye's distances for both", "post/haze.frag", ("ivec2(0), last), QVR_VIEW), 0)",), ("ivec2(0), last), 0), 0)",)),
    ("a setting the wrong way round", "world/world.frag", ("(QVR_SETTINGS & QVR_NO_PARALLAX) == 0u && in_pdepth",), ("(QVR_SETTINGS & QVR_NO_PARALLAX) != 0u && in_pdepth",)),
    ("the first eye's matrix for both, on the swells", "world/world.vert", ("gl_Position = ViewProj * vec4(LiquidDisplace(",), ("gl_Position = QvrViewProj[0] * vec4(LiquidDisplace(",), r"^world .*MODE=2"),
    ("the first eye's matrix for both, in a pass's own block", "gfx/shade_block.glsl", ("#define MVP Mvps[QVR_VIEW]",), ("#define MVP Mvps[0]",)),
    ("the first eye's place for both", "common/stereo_views.glsl", ("#define EyePos QvrEyePos[QVR_VIEW].xyz",), ("#define EyePos QvrEyePos[0].xyz",), r"^world .*MODE=2"),
    ("the first eye's portals for both", "world/liquid.glsl", ("float(i + QVR_VIEW * (textureSize(PortalScene, 0).z / 2))",), ("float(i)",), r"^world .*MODE=2"),
    ("the first eye's clusters for both", "lighting/cluster_image.glsl", ("ivec3(0, 0, QVR_VIEW * LIGHT_TILES_Z)",), ("ivec3(0)",)),
    ("two textures swapped on their way to the fragments", "world/world.vert", ("out_textures.zw = uvec2(call.normalmap, call.specularmap);",), ("out_textures.zw = uvec2(call.specularmap, call.normalmap);",)),
    ("a texture read back in full precision on the Quest", "alias/alias.frag", ("QVR_MP vec4 result; //",), ("vec4 result; //",), r"MODE=0 .*Quest"),
]


def planted(folder, new_folder, number):
    """A copy of the new texts with this fault."""
    _, file, before, after = FAULTS[number][:4]
    texts = shader_port.read_folder(folder)
    lines = texts[file].split("\n")
    for a, b in zip(before, after):
        at = [i for i, x in enumerate(texts[file].split("\n")) if re.search(rf"(?<!\w){re.escape(a)}", x)]
        if len(at) != 1:
            raise Bad(f"FAULTS: {a!r} is {len(at)} times in {file}")
        lines[at[0]] = re.sub(rf"(?<!\w){re.escape(a)}", lambda _: b, lines[at[0]])
    texts[file] = "\n".join(lines)
    shader_port.put_folder(new_folder, texts)


def users(pairs, new, file, count, fits):
    """Some programs, far apart in the list, one of whose texts is or includes this file."""
    have = [p for p in pairs if re.search(fits, p.name()) and any(f == file or file in new.text(new.list_file(p.program, e)).files for e, (f, _) in p.files.items())]
    return have[::max(1, len(have) // count)][:count + 1]


def prove(pairs, out, folder, jobs, whole=False, show=False):
    """(a) and (b): (the lines that say what is wrong, how many things are, the names, {file: stages that are the same}, {file: ... not})"""
    faces, good, bad, shown, said_ = Faces(), collections.Counter(), collections.Counter(), {}, []
    with concurrent.futures.ProcessPoolExecutor(jobs, initializer=start, initargs=(out, folder)) as pool:
        for p, (said, face) in zip(pairs, pool.map(compare, pairs, chunksize=2)):
            faces.pair(p, face)
            for e, x in said.items():
                (bad if x else good)[p.files[e][0]] += 1
                if x:
                    shown.setdefault(p.files[e][0], []).append((p, x))
        rows = faces.end() if whole else []
        for f, l in sorted(shown.items()):
            said_.append(f"(b) {f}: {bad[f]} of {bad[f] + good[f]} are not the same, the first {l[0][0].name()}: {l[0][1][:700]}")
            if show:
                said_.append("    " + (pool.submit(compare, l[0][0], True).result()[0].get({"t": "vert", "g": "frag", "p": "comp"}[f[-1]]) or "")[:6000])
    said_ += [f"(a) {n} times: {x}" for x, n in faces.wrong.most_common()] + rows
    return said_, sum(bad.values()) + len(faces.wrong) + len(rows), faces, good, bad


def try_faults(pairs, a, new):
    import shader_run
    missed = 0
    for i, (what, file, _, _, *fits) in enumerate(FAULTS):
        folder = f"{a.out}/fault{i}"
        planted(a.shaders, folder, i)
        some = users(pairs, new, file, 6, *(fits or [""]))
        if "SUN_DUST" in FAULTS[i][2][0]:
            some = [p for p in pairs if p.defines.get("SUN_DUST_CACHE", "0") == "1"] + [p for p in pairs if file in str(p.files)][:1]
        good = prove(some, a.out, a.shaders, 4)[1]
        said, wrong, *_ = prove(some, a.out, folder, 4)
        missed += not wrong or bool(good)
        print(f"{'found' if wrong else 'MISSED'}: {what} ({file}, {len(some)} programs{', which are WRONG without it' if good else ''}): {(said or [''])[0][:230]}", flush=True)
        if what == "a sign":
            stage = [(p, "frag") for p in some]
            good, wrong = (shader_run.prove(stage, a.out, x, 16)[0] for x in (a.shaders, folder))
            missed += not wrong or bool(good)
            print(f"{'found' if wrong and not good else 'MISSED'} by (c) too, on lavapipe: {(good or wrong or [''])[0][:230]}", flush=True)
    print(f"shader_same: {len(FAULTS)} faults and one of them on lavapipe, {missed} MISSED" if missed else f"shader_same: all {len(FAULTS)} planted faults found: PASSED")
    return 1 if missed else 0


def run_both(pairs, a):
    """Proof (c): what LISTED names, and of each text the first program, on lavapipe."""
    import shader_run
    seen, todo, listed = set(), [], 0
    for p in pairs:
        for e, (f, d) in p.files.items():
            must = any(f == file and define in dict(d) for file, define, *_ in LISTED)
            if must or f not in seen:
                seen.add(f)
                listed += must
                todo.append((p, e))
    wrong, compared, silent, left, far = shader_run.prove(todo, a.out, a.shaders, a.seeds)
    for x in wrong:
        print(f"(c) {x}")
    for x in silent:
        print(f"note: (c) {x}: these inputs gave the same everywhere, which says little")
    for x in left:
        print(f"note: (c) not run: {x}")
    print(f"(c) {len(todo) - len(left)} stages run both ways, {listed} of them listed: {compared} numbers, {len(wrong)} runs wrong, the farthest apart {far:.1e}")
    missing = sum(any(p.files["frag"][0] == file and p.name() in x for x in left for file, *_ in LISTED) for p, e in todo if e == "frag")
    return len(wrong) + missing + (not listed and not a.only)


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument("--old", default=B4, help="the commit of the old side")
    a.add_argument("--dumps", default="F:/QVR-Work/vktrees/vkb4_out/dump3", help="shader_dump.py's folder; '' for none")
    a.add_argument("--out", default=KEEP)
    a.add_argument("--shaders", default=f"{TREE}/Quake/shaders")
    a.add_argument("--only", default="", help="a pattern: programs whose name or files it fits")
    a.add_argument("--show", action="store_true", help="where a stage that differs does")
    a.add_argument("--faults", action="store_true", help="plants faults and says whether each is found")
    a.add_argument("--run", action="store_true", help="(c) too: runs the listed ones and one program of each text on lavapipe")
    a.add_argument("--seeds", type=int, default=4, help="how many made-up inputs --run gives each")
    a.add_argument("--jobs", type=int, default=max(2, (os.cpu_count() or 4) - 4))
    a = a.parse_args()
    began = time.time()
    a.dumps = a.dumps if a.dumps and os.path.isdir(a.dumps) else ""
    old, new = Old(a.old, a.out), New(a.shaders)
    pairs, lost = all_pairs(a.dumps, a.out, old, new)
    if a.faults:
        return try_faults(pairs, a, new)
    pairs = [p for p in pairs if re.search(a.only, p.name() + " " + " ".join(f for f, _ in p.files.values()))]
    if not pairs:
        print(f"shader_same: no program's name or files fit --only {a.only}: nothing was compared")
        return 2
    print(f"shader_same: {len(pairs)} programs of both sides, {sum(p.where != 'made' for p in pairs)} of them from the game's runs" + ("" if a.dumps else " (no dumps)"), flush=True)
    said, wrong, faces, good, bad = prove(pairs, a.out, a.shaders, a.jobs, not a.only and bool(a.dumps), a.show)
    print("\n".join(said + lost + [f"(a) {faces.count} names of the old side in {sum(good.values()) + sum(bad.values())} stages: {len(faces.wrong)} wrong",
                                    f"(b) {sum(good.values())} stages of {len(set(good) | set(bad))} texts the same, {sum(bad.values())} not; {len(LISTED)} listed for (c)"]), flush=True)
    wrong += len(lost) + (run_both(pairs, a) if a.run else 0)
    print(f"shader_same: {'%d WRONG' % wrong if wrong else 'PASSED'} ({time.time() - began:.0f} s)")
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
