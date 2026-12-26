#!/usr/bin/env python3
"""Turns the OpenGL texts of Quake/shaders (as shader_move.py writes them) into the prelude's forms (Quake/shaders/prelude.glsl).

What a rule can say is done here, for every text the same; what only a person can say stands in port_patches/<text>.patch, one unified diff
a text, laid over what the rules give. So the ported texts can be made again from the old ones, and shader_merge.py does the same with
what `next` changes.

  shader_port.py --old <folder> --out <folder>          the rules and the patches
  shader_port.py --old <folder> --out <folder> --bare   the rules alone
  shader_port.py --old <folder> --record                the tree's texts are right: write their differences from the rules' as patches
  shader_port.py --old <folder> --check                 do the rules and the patches give the tree's texts?
<folder> is Quake/shaders as `shader_move.py --ref <commit> --out <folder>` gives it, or a commit of this repository (--old bf773e224b).

The rules:
  1  #ifs of names that have one value now (BINDLESS, REVERSED_Z, OpenGL ES, the probes' switches) are settled; #ifdef of a program's own define -> #if.
  2  #version, #extension, precision, restrict, highp go. Functions that take a texture stand once and take its index (common/texture_form.glsl).
  3  Loose uniforms and samplers -> the program's one QVR_BLOCK (BLOCKS: a file of its own where both stages have some); the view's samplers, blocks and
     buffers -> their numbers.
  4  Images that have a layer an eye (LAYERED) are read at QVR_VIEW.
  5  Varyings share locations in the families of PACKED, and have some everywhere.
  6  gl_VertexID, gl_FragCoord, dFdy, clip distances ... -> the prelude's words.
"""
import argparse, collections, difflib, os, re, subprocess, sys, tempfile

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.normpath(os.path.join(HERE, "..", "..", "..")).replace("\\", "/")
PATCHES = os.path.join(HERE, "port_patches")
OURS = ("prelude.glsl", "programs.txt", "moved.txt", "pipelines.txt")  # the port's own
AS_IT_IS = ("common/constants.glsl",)                  # C's numbers


class Bad(Exception):
    pass


# ---- 1: conditions

ONE = {"BINDLESS": 1, "REVERSED_Z": 1}
GONE = re.compile(r"QVR_PROBE_(?!AMIN$)\w+|QVR_NO_SSBO_\w+|QVR_FEW_STORAGE_BLOCKS|QVR_NO_CALL_BLOCKS|QVR_NOPERSP_W|QVR_MULTIVIEW|QVR_LITE_NORETRO|QVR_ALITE_NORETRO")
DEFINES = {"PDO", "LAYERED", "WOUNDPAINT", "QVR_ALIAS_OPAQUE", "QVR_ALIAS_LEAN", "QVR_PROBE_AMIN", "PARTICLE_TRIM", "PARTICLE_WASTE", "PARTICLE_PLAIN", "PARTICLE_RETRO_GRID",
           "PARTICLE_RETRO_CENTRE_NEAR", "HALFRES", "TUBE_PATTERN", "SUN_DUST_CACHE", "SUNVOL_FETCH", "GRASS_SHADOW", "QVR_HOLES", "MULTISAMPLED", "QVR_LITSPLIT", "QVR_NOLIGHTS",
           "QVR_NOMARKS", "QVR_BOUGHS_LIVE", "NO_DECAL_RETRO", "RETRO", "NIS_WINDOW", "WORLD_ARRAYS"}
RENAMED = {"QVR_WORLD_ARRAYS": "WORLD_ARRAYS"}
# Where OpenGL ES's form leaves an effect out (the Quest's choice) and isn't about the language.
QUEST_CHOICE = {"ambient/flash_open.glsl", "ambient/flash_plant.glsl", "world/flash_liquid.glsl", "world/world.vert", "world/world.frag", "world/liquid.glsl", "gfx/shade.frag"}
WORD = re.compile(r"\s*(defined\s*\(\s*\w+\s*\)|defined\s+\w+|\w+|&&|\|\||==|!=|>=|<=|[!()<>+\-*/%])")


class Condition:
    """An #if's expression with what is known put in: .value (True, False, None: open) and .text."""
    def __init__(self, text, file):
        self.file, self.tokens, at = file, [], 0
        text = text.strip()
        while at < len(text):
            m = WORD.match(text, at)
            if not m:
                raise Bad(f"{file}: #if {text}: not understood")
            self.tokens.append(m[1])
            at = m.end()
        self.i = 0
        self.value, self.text = self.either()
        if self.i != len(self.tokens):
            raise Bad(f"{file}: #if {text}: not understood")

    def take(self, *what):
        if self.i < len(self.tokens) and self.tokens[self.i] in what:
            self.i += 1
            return self.tokens[self.i - 1]
        return None

    def chain(self, below, sign, ends):
        parts = [below()]
        while self.take(sign):
            parts.append(below())
        if any(v is ends for v, _ in parts):
            return ends, ""
        left = [t for v, t in parts if v is None]
        if not left:
            return (not ends), ""
        return None, f" {sign} ".join(left)

    def either(self):
        return self.chain(self.both, "||", True)

    def both(self):
        return self.chain(self.compared, "&&", False)

    def compared(self):
        v, t = self.single()
        while op := self.take("==", "!=", ">", "<", ">=", "<=", "+", "-", "*", "/", "%"):
            w, u = self.single()
            t, v = f"{t if v is None else int(v)} {op} {u if w is None else int(w)}", None
        return v, t

    def single(self):
        if self.take("!"):
            v, t = self.single()
            return (None if v is None else not v), "!" + t
        if self.take("("):
            v, t = self.either()
            if not self.take(")"):
                raise Bad(f"{self.file}: a bracket is open")
            return v, f"({t})"
        w = self.tokens[self.i]
        self.i += 1
        m = re.match(r"defined\W+(\w+)", w)
        n = m[1] if m else w
        n = RENAMED.get(n, n)
        if n == "GL_ES":
            return (None, "defined(QVR_QUEST)") if self.file in QUEST_CHOICE else (False, "")
        if n in ONE:
            return bool(ONE[n]), ""
        if GONE.fullmatch(n):
            return False, ""
        if n in DEFINES:
            return None, n
        return None, f"defined({n})" if m else n


def directive(word, text):
    m = re.fullmatch(r"(!?)defined\((\w+)\)", text)
    if m and word == "if":
        return f"#if{'n' if m[1] else ''}def {m[2]}"
    return f"#{word} {text}"


def settled(lines, file):
    out, stack = [], []  # of an #if: [was it alive outside, has it a line in the output, was a branch taken for certain, is this branch alive]
    for line in lines:
        m = re.match(r"\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*?)\s*(//.*)?$", line)
        alive = all(s[3] for s in stack)
        if not m:
            if alive:
                out.append(line)
            continue
        word, note = m[1], f" {m[3]}" if m[3] else ""
        if word in ("ifdef", "ifndef", "if"):
            if not alive:
                stack.append([False, False, True, False])
                continue
            c = Condition({"ifdef": f"defined({m[2].strip()})", "ifndef": f"!defined({m[2].strip()})"}.get(word, m[2]), file)
            stack.append([True, c.value is None, c.value is True, c.value is not False])
            if c.value is None:
                out.append(directive("if", c.text) + note)
            continue
        s = stack[-1]
        if word == "endif":
            stack.pop()
            if s[1]:
                out.append("#endif" + note)
        elif not s[0]:
            continue
        elif s[2]:
            s[3] = False
        elif word == "elif":
            c = Condition(m[2], file)
            s[3] = c.value is not False
            if c.value is None:
                out.append(directive("elif" if s[1] else "if", c.text) + note)
                s[1] = True
            elif c.value:
                s[2] = True
                if s[1]:
                    out.append("#else" + note)
        else:
            s[3] = True
            if s[1]:
                out.append("#else" + note)
    if stack:
        raise Bad(f"{file}: an #if without its #endif")
    return tidy(out)


def tidy(lines):
    """Without #ifs round nothing, and without `#if !X, #define X 0, #endif` of a program's define: #if takes an absent one for 0."""
    again = True
    while again:
        again, i = False, 0
        while i < len(lines):
            m = re.match(r"\s*#\s*if\s+!(\w+)\s*(?://.*)?$", lines[i])
            if m and m[1] in DEFINES and re.match(rf"\s*#\s*define\s+{m[1]}\s+0\b", lines[i + 1]) and re.match(r"\s*#\s*endif", lines[i + 2]):
                del lines[i:i + 3]
                again = True
            elif re.match(r"\s*#\s*if", lines[i]):
                k = i + 1
                while k < len(lines) and not lines[k].strip():
                    k += 1
                if k < len(lines) and re.match(r"\s*#\s*endif", lines[k]):
                    del lines[i:k + 1]
                    again = True
                else:
                    i += 1
            else:
                i += 1
    return lines


# ---- 2: functions that take a texture (QVR_S tex), written out for sampler2D and again for sampler2DArray: once, their texture an index

TWIN = re.compile(r"(?:[ \t]*// the functions reading a texture, twice [^\n]*\n(?:[ \t]*//[^\n]*\n)*)?#define QVR_S sampler2D\n#define QVR_UV\(x\) \(x\)\n(.*?)#undef QVR_S\n#undef QVR_UV\n"
                  r"#if WORLD_ARRAYS\n#ifndef QVR_WLAYER_DECL\n#define QVR_WLAYER_DECL\nfloat WLayer = 0\.0;\n#endif\n#define QVR_S sampler2DArray\n.*?#undef QVR_S\n#undef QVR_UV\n#endif\n", re.S)


def once(text):
    text = TWIN.sub(lambda m: '#include "common/texture_form.glsl"\n' + m[1], text)
    if not re.search(r"\(QVR_S tex\b", text):
        return text
    return re.sub(r"\b(texture\w*|texelFetch)\(tex\b", r"\1(QVR_T(tex)", text)


# ---- 3: uniforms, samplers, blocks, buffers

VIEW_IMAGE = {"ShadowAtlas": "SHADOWS", "ShadowStatic": "SHADOWS_STATIC", "LMTex": "LIGHTMAP", "LuxTex": "LIGHTDIRS", "DlightTex": "DLIGHTMAP", "LiquidVolume": "LIQUID_VOLUME",
              "SunVolume": "SUN_VOLUME", "SunDust": "SUN_DUST", "DetailTex": "DETAIL", "DecalAtlas": "DECAL_ATLAS", "PermDecalAtlas": "PERMDECAL_ATLAS", "WoundMasks": "WOUNDS",
              "WoundMasksFine": "WOUNDS_FINE", "WoundBloodFine": "WOUNDS_BLOOD", "EnvCube": "ENV_CUBE", "LiquidCube": "LIQUID_CUBE", "PortalScene": "PORTALS", "GatePictureTex": "GATE_PICTURE",
              "WetRain": "RAIN_MAP", "RainMap": "RAIN_MAP", "BoughMap": "BOUGH_MAP", "LiquidScene": "OPAQUE_SCENE", "LiquidDepth": "DISTANCES", "SceneDistances": "DISTANCES", "Distances": "DISTANCES"}
NOT_THE_VIEWS = {("decals/permdecals_bake.frag", "DecalAtlas"), ("lighting/envmap.frag", "LMTex")}  # drawn outside a view
VIEW_BUFFER = {"LightBuffer": "LIGHTS", "ShadowFaceBuffer": "SHADOWFACES", "DecalBuffer": "DECALS", "DecalGridBuffer": "DECALGRID", "DecalReachBuffer": "DECALREACH",
               "PermDecalTableBuffer": "PERMDECALS", "WorldHoleBuffer": "HOLES"}
VIEW_BLOCK = {"FrameDataUBO": "FRAME", "FrameCullUBO": "CULL", "RetroUBO": "RETRO", "BoughBlock": "BOUGHS", "WetBlock": "WET", "TemporalBlock": "TEMPORAL", "CarvedTextUBO": "OWN",
              "GrassUBO": "OWN", "MossUBO": "OWN", "AOBlock": "OWN"}
FORM = {"sampler2D": "2D", "sampler2DArray": "ARRAY", "samplerCube": "CUBE", "sampler3D": "3D", "sampler2DMS": "MS", "sampler2DMSArray": "MS_ARRAY", "usampler2D": "U2D", "isampler2D": "I2D",
        "usampler3D": "U3D", "sampler2DShadow": "2D_SHADOW"}

# A block both stages have, or several programs' texts: its file -> the texts whose uniforms go into it. A text that has uniforms and is in no line
# gets its block in place, with its includes' uniforms.
BLOCKS = {
    "gfx/shade_block.glsl": ["gfx/triangles.vert", "gfx/tube.vert", "gfx/particles.vert", "gfx/flatfov.glsl", "gfx/shade.frag"],
    "gfx/bent_block.glsl": ["gfx/bent.vert", "gfx/bent.frag"],
    "ambient/shafts_block.glsl": ["ambient/shafts.vert", "ambient/shafts.frag"],
    "post/haze_block.glsl": ["post/haze.vert", "post/haze.frag"],
    "post/bttrails_block.glsl": ["post/bttrails.vert", "post/bttrails.frag"],
    "post/postprocess.glsl": ["post/postprocess.glsl", "post/postprocess.frag"],
    "sky/boxside_block.glsl": ["sky/boxside.vert", "sky/boxside.frag"],
    "particles/engine_block.glsl": ["particles/engine.vert", "particles/engine.frag"],
    "lighting/envmap_block.glsl": ["lighting/envmap.vert", "lighting/envmap.frag"],
    "alias/wound_paint_block.glsl": ["alias/wound_paint_box.vert", "alias/wound_paint.frag"],
    "common/imgui_block.glsl": ["common/imgui.vert", "common/imgui.frag"],
}
# Fields of one of the block's programs alone: those that a text has and gfx/shade.frag asks for in no other program.
SECTIONS = {"gfx/tube.vert": "TUBE_PATTERN", "gfx/particles.vert": "PARTICLES"}
OF_THE_CALL = {"world/world.frag": {"Tex", "FullbrightTex", "NormalTex", "SpecTex"}, "world/water.frag": {"Tex"}, "alias/alias.frag": {"Tex", "FullbrightTex", "NormalTex", "SkinMaskTex", "GloveTex",
               "GloveHeightTex", "NailTex"}, "sky/layers.frag": {"SolidLayer", "AlphaLayer"}, "common/retro.glsl": {"RetroLUT"}}  # samplers whose indices stand in records: by hand

OF_THE_EYES = {("post/haze.vert", "ViewProj"), ("post/haze.frag", "ViewProj"), ("post/bttrails.vert", "ViewProj"), ("post/bttrails.frag", "ViewProj")}  # the view's own: common/stereo_views.glsl's

UNIFORM = re.compile(r"\s*(?:layout\s*\((?P<layout>[^)]*)\)\s*)?uniform\s+(?P<quals>(?:(?:QVR_MP|highp|mediump|lowp|writeonly|readonly|LIGHT_CLUSTER_IMAGE_MODE)\s+)*)(?P<type>\w+)\s+(?P<name>\w+)\s*"
                     r"(?P<array>\[[^\]]+\])?\s*;(?P<rest>.*)$")
BUFFER = re.compile(r"(\s*)layout\s*\(\s*std430\s*,\s*binding\s*=\s*(\d+)\s*\)\s*((?:(?:restrict|readonly|writeonly|coherent)\s+)*)buffer\s+(\w+)(.*)$")
BLOCK = re.compile(r"(\s*)layout\s*\(\s*std140\s*,\s*binding\s*=\s*\d+\s*\)\s*uniform\s+(\w+)(.*)$")

# ---- 4: images with a layer an eye: (text, sampler)

LAYERED = {("bloom/bright.frag", "Scene"), ("bloom/down.frag", "Source"), ("bloom/mean.frag", "Source"), ("bloom/up.frag", "Smaller"), ("bloom/up.frag", "Own"), ("bloom/up.frag", "Mean"),
           ("post/postprocess.frag", "GammaTexture"), ("post/postprocess.glsl", "BloomTexture"), ("post/postprocess.glsl", "WaterScene"), ("post/flatlook.frag", "Scene"), ("post/flatlook.frag", "Glow"),
           ("post/gatepicture.frag", "Colour"), ("post/gatepicture.frag", "Depth"), ("post/haze.frag", "Scene"), ("post/bttrails.frag", "Scene"), ("post/mirror.frag", "Scene"), ("post/mirror.frag", "Bloom"),
           ("post/warpscale.frag", "Tex"), ("post/oit_resolve.frag", "TexAccum"), ("post/oit_resolve.frag", "TexReveal"), ("scene/distances.frag", "Depth"), ("ambient/sunvol_composite.frag", "HalfSun"),
           ("gfx/half.frag", "Half"), ("gfx/half_depth.frag", "Half"), ("gfx/half_depth.frag", "Depth"), ("gfx/under.frag", "Under"), ("gfx/under_mark.frag", "Under"),
           ("temporal/resolve.comp", "SceneColor"), ("temporal/resolve.comp", "SceneDepth"), ("temporal/resolve.comp", "Motion"), ("temporal/spacewarp.frag", "SceneDepth"),
           ("temporal/spacewarp.frag", "Motion"), ("upscale/fsr_easu.frag", "Source"), ("upscale/compose.frag", "Source"), ("upscale/nis.comp", "in_texture"),
           ("upscale/dlss_depth.comp", "Depth"), ("upscale/dlss_depth.comp", "Color"), ("upscale/dlss_depth.comp", "Motion")}
LAYERED_VIEW = {"OPAQUE_SCENE", "DISTANCES"}
ONE_MORE = {"sampler2D": "sampler2DArray", "sampler2DMS": "sampler2DMSArray"}
SAMPLING = {"texture": "vec3", "textureLod": "vec3", "textureGrad": "vec3", "textureGather": "vec3", "texelFetch": "ivec3"}


def matching(text, i):
    """The place of the bracket that closes the one at i."""
    depth = 0
    for k in range(i, len(text)):
        depth += (text[k] in "([{") - (text[k] in ")]}")
        if not depth:
            return k
    raise Bad("a bracket is open: " + text[i:i + 60])


def arguments(text, i):
    """The arguments of the call whose '(' is at i, and the place of its ')'."""
    end, out, depth, start = matching(text, i), [], 0, i + 1
    for k in range(i + 1, end):
        depth += (text[k] in "([{") - (text[k] in ")]}")
        if text[k] == "," and not depth:
            out.append(text[start:k])
            start = k + 1
    return out + [text[start:end]], end


def calls(text, name, change):
    """Each call name(...) replaced by what change(arguments) gives (None: left), from the last to the first."""
    for m in reversed(list(re.finditer(rf"\b{name}\s*\(", text))):
        args, end = arguments(text, m.end() - 1)
        new = change(args)
        if new is not None:
            text = text[:m.start()] + new + text[end + 1:]
    return text


def outside_comments(text, change):
    """change(text) with the comments out of its sight (they come back at their places)."""
    kept = []

    def hide(m):
        kept.append(m[0])
        return f"\x01{len(kept) - 1}\x02"
    text = change(re.sub(r"//[^\n]*|/\*.*?\*/", hide, text, flags=re.S))
    return re.sub("\x01(\\d+)\x02", lambda m: kept[int(m[1])], text)


def layered(text, names, comp):
    """The calls that read one of these samplers, with the eye's layer."""
    layer = "0" if comp else "QVR_VIEW"
    for f, vec in SAMPLING.items():
        text = calls(text, f, lambda a: f"{f}({a[0]}, {vec}({a[1].strip()}, {layer})" + "".join("," + x for x in a[2:]) + ")" if a[0].strip() in names else None)
    return calls(text, "textureSize", lambda a: f"textureSize({','.join(a)}).xy" if a[0].strip() in names else None)


# ---- 5: varyings

VARYING = re.compile(r"(?P<pre>^\s*|;)(?:layout\s*\(\s*location\s*=\s*(?P<loc>\d+)\s*\)\s*)?(?P<q1>(?:(?:flat|smooth|centroid|noperspective|QVR_MP|highp|mediump|lowp)\s+)*)(?P<dir>in|out)\s+"
                     r"(?P<q2>(?:(?:QVR_MP|highp|mediump|lowp)\s+)*)(?P<type>\w+)\s+(?P<name>\w+)\s*;", re.M)
SIZE = {"float": 1, "int": 1, "uint": 1, **{f"{p}vec{n}": n for p in ("", "i", "u") for n in (2, 3, 4)}}
# The families that have more than 14 varyings: name (without in_, out_) -> its place, (location, first component). What shares a location has one
# interpolation and one kind of number (GLSL's rule). The previous place's is the same in all of them: one text reads it.
WORLD_PLACES = {
    "pos": (0, 0), "depth": (0, 3), "uv": (1, 0), "lmuv": (2, 0), "coord": (3, 0), "boxpos": (4, 0), "rim": (4, 3), "grime": (5, 0), "boughuv": (5, 2), "prevclip": (6, 0),
    "flags": (7, 0), "textures": (8, 0), "styles": (9, 0), "uvclamp": (10, 0), "detail": (11, 0), "extmat": (12, 0), "wound": (13, 0), "retro": (14, 0),
    "alpha": (15, 0), "lmofs": (15, 1), "glow": (15, 2), "pdepth": (15, 3), "aoself": (16, 0), "layer": (16, 1), "puddle": (16, 2), "grimepages": (17, 0), "bough": (17, 2)}
WATER_PLACES = {"pos": (0, 0), "rim": (0, 3), "uv": (1, 0), "alpha": (2, 0), "texture": (3, 0), "flags": (3, 1), "prevclip": (6, 0)}
ALIAS_PLACES = {
    "texcoord": (0, 0), "color": (1, 0), "pos": (2, 0), "depth": (2, 3), "nor": (3, 0), "vao": (3, 3), "coord": (4, 0), "instance": (5, 0), "prevclip": (6, 0),
    "glow": (7, 0), "fbboost": (7, 1), "pdepth": (7, 2), "morph": (7, 3), "bumplight": (8, 0), "woundside": (9, 0), "retroset": (9, 1), "morphpos": (10, 0),
    "restpos": (11, 0), "restnor": (12, 0), "stump": (13, 0), "vlight": (14, 0), "vdyn": (15, 0)}
PACKED = {**dict.fromkeys(("world/world.vert", "world/world.frag", "world/depth.frag", "world/depth_holes.frag"), WORLD_PLACES),
          **dict.fromkeys(("world/water.vert", "world/water.frag"), WATER_PLACES), "alias/alias.vert": ALIAS_PLACES, "alias/alias.frag": ALIAS_PLACES,
          "common/temporal_out.glsl": {"prevclip": (6, 0)}, **dict.fromkeys(("gfx/tube.vert", "gfx/shade.frag"), {"tubeWear": (14, 0), "tubeEnd": (14, 2)}),
          **dict.fromkeys(("gfx/bent.vert", "gfx/bent.frag"), {"fromEye": (1, 0)})}


def packed(text, f):
    """The varyings of a family's text at their places."""
    way = "out" if f.endswith(".vert") else "in"

    def put(m):
        at = PACKED[f].get(re.sub("^(in|out)_", "", m["name"]))
        if m["dir"] != way or not at:
            return m[0]
        return f"{m['pre']}layout(location={at[0]}{f', component={at[1]}' if at[1] else ''}) {m['q1']}{m['dir']} {m['q2']}{m['type']} {m['name']};"
    return VARYING.sub(put, text) if f in PACKED else text


# ---- 6: words

WORDS = [(r"\bgl_BaseInstance(?:ARB)?\s*\+\s*gl_InstanceID\b", "gl_InstanceIndex"), (r"\bgl_InstanceID\b", "QVR_INSTANCE"), (r"\bgl_VertexID\b", "gl_VertexIndex"), (r"\bgl_DrawIDARB\b", "gl_DrawID"),
         (r"\bgl_BaseInstanceARB\b", "gl_BaseInstance"), (r"\bgl_FragCoord\b", "QVR_FRAGCOORD"), (r"\bdFdy\b", "QVR_DFDY"), (r"\b(?:mediump|lowp)\b", "QVR_MP"), (r"\b(?:highp|restrict)\s+", ""),
         (r"\bgl_DepthRange\.near \+ gl_DepthRange\.diff \* ndc\b", "ndc"), (r"\bgl_ClipDistance\[(\d)\] = ([^;]+);", r"QVR_CLIP(\1, \2);"), (r"\bQVR_WORLD_ARRAYS\b", "WORLD_ARRAYS"),
         (r"\s*#define QVR_WUV\(x\) \(x\)", ""), (r"\bQVR_WUV\(", "QVR_UV("), (r"\n\s*sampler2D (\w+) = sampler2D\([^;]*\);[^\n]*", "")]


class Port:
    def __init__(self, old):
        """old: {file: text}."""
        self.old, self.notes = old, []
        self.named = collections.defaultdict(dict)  # a family's varyings without a location: name -> the one they get
        self.lines = {f: once("\n".join(settled(t.split("\n"), f))).split("\n") for f, t in old.items() if f not in OURS + AS_IT_IS}
        self.stage = self.stages()
        self.takers = sorted({n for ls in self.lines.values() for x in ls for n in re.findall(r"\b(\w+)\(QVR_S tex\b", x)})

    def includes(self, f):
        out, todo = [], [f]
        while todo:
            f = todo.pop(0)
            for line in self.lines.get(f, ()):
                m = re.match(r'\s*#\s*include\s+"([^"]+)"', line)
                if m and m[1] not in out:
                    out.append(m[1])
                    todo.append(m[1])
        return out

    def stages(self):
        """Which stage each piece is compiled in: {file: {'vert', 'frag', 'comp'}}."""
        out = collections.defaultdict(set)
        for f in self.lines:
            ext = f.rsplit(".", 1)[1]
            if ext != "glsl":
                for x in [f] + self.includes(f):
                    out[x].add(ext)
        return out

    def texts(self):
        self.uniforms()
        self.varyings()
        out = {}
        for f, lines in self.lines.items():
            text = outside_comments("\n".join(lines), lambda t: self.words(t, f))
            out[f] = re.sub(r"\n{3,}", "\n\n", text).strip("\n") + "\n"
            out[f] = packed(out[f], f)
        for f in self.old:
            if f in AS_IT_IS:
                out[f] = self.old[f]
        return out

    # -- uniforms
    def uniforms(self):
        homes = {t: b for b, texts in BLOCKS.items() for t in texts}
        fields = collections.defaultdict(list)  # home -> [(text, uniform)]
        layers = collections.defaultdict(set)
        for f in sorted(self.lines):
            stage = f.rsplit(".", 1)[1]
            if f not in homes:
                if stage == "glsl":  # an include's uniforms go into the block of each text that includes it
                    homes[f] = None
                else:
                    homes[f] = f
            kept, notes, first = [], [], {}
            for line in self.lines[f]:
                m = UNIFORM.match(line)
                b, s = BLOCK.match(line), BUFFER.match(line)
                if m:
                    u = m.groupdict()
                    u["file"] = f
                    kind = self.sampler(f, u, layers) if "sampler" in u["type"] else self.image(f, u) if "image" in u["type"] else None
                    if kind == "gone":
                        continue
                    if kind is not None:
                        kept.append(kind)
                        continue
                    if (f, u["name"]) in OF_THE_EYES:
                        continue
                    u["notes"] = []
                    above = len(kept)
                    while above and re.match(r"\s*//", kept[above - 1]):
                        above -= 1
                    if any(re.match(r"\s*[^#\s]", x) for x in kept[:above]):  # what is said right above goes with it, unless it is the text's own head
                        u["notes"] = ["\t" + x.strip() for x in kept[above:]]
                        del kept[above:]
                    if f not in first:
                        first[f] = True
                        kept.append("\x03")  # the block's place
                    fields[homes[f] or f].append(u)
                    continue
                if b:
                    if b[2] in VIEW_BLOCK:
                        line = f"{b[1]}QVR_VIEW_BLOCK(QVR_VB_{VIEW_BLOCK[b[2]]}) {b[2]}{b[3]}"
                    else:
                        self.notes.append(f"{f}: block {b[2]}: by hand")
                elif s:
                    q = " ".join(x for x in s[3].split() if x != "restrict")
                    line = f"{s[1]}QVR_VIEW_BUFFER(QVR_VS_{VIEW_BUFFER[s[4]]}) {s[4]}{s[5]}" if s[4] in VIEW_BUFFER else f"{s[1]}QVR_BUFFER({s[2]}) {q + ' ' if q else ''}buffer {s[4]}{s[5]}"
                elif re.match(r"\s*#\s*(version|extension)\b|\s*precision\s", line):
                    continue
                elif re.match(r"\s*(mat4\s+(Frame)?ViewProj|vec3\s+(Frame)?EyePos)\s*;", line):
                    continue  # the prelude's QvrEyes has them
                kept.append(line)
            self.lines[f] = tidy(kept)
        self.layers = layers
        shared = {t: self.includes(t) for t in homes if homes[t] == t and not t.endswith(".glsl")}  # before the blocks' files are among them
        for home in [*BLOCKS, *sorted(shared)]:
            here = fields.get(home, []) + [u for x in shared.get(home, ()) if homes.get(x, 0) is None for u in fields.get(x, [])]
            if here:
                self.place(home, self.block(home, here), BLOCKS.get(home, [home]))
        for f in self.lines:
            self.lines[f] = [x for x in self.lines[f] if x != "\x03"]

    def sampler(self, f, u, layers):
        n, t = u["name"], u["type"]
        if n in OF_THE_CALL.get(f, ()):
            return "gone"
        image = VIEW_IMAGE.get(n) if (f, n) not in NOT_THE_VIEWS else None
        if (f, n) in LAYERED or image in LAYERED_VIEW:
            t = u["type"] = ONE_MORE[t] if t in ONE_MORE else t
            layers[f].add(n)
        if image:
            q = "QVR_MP " if u["quals"].strip() in ("QVR_MP", "mediump", "lowp") else ""
            return f"QVR_VIEW_IMAGE(QVR_VI_{image}) {q}{t} {n};{u['rest']}"
        return None

    def image(self, f, u):
        m = re.search(r"\b(r\w*\d+\w*)\b", u["layout"].replace("binding", ""))
        b = re.search(r"binding\s*=\s*(\d+)", u["layout"])
        if not m or not b:
            self.notes.append(f"{f}: image {u['name']}: by hand")
            return "gone"
        return f"QVR_STORE({b[1]}, {m[1]}) {u['quals'].replace('highp', '').strip()}{' ' if u['quals'].strip() else ''}{u['type']} {u['name']};{u['rest']}"

    def block(self, home, us):
        """The lines of a block of these uniforms: wide ones first, textures last."""
        order = {"mat4": 0, "vec4": 1, "ivec4": 1, "uvec4": 1, "vec3": 2, "vec2": 3}
        seen, common, sections, samplers = {}, [], collections.defaultdict(list), []
        section = {}
        for u in us:
            section.setdefault(u["name"], set()).add(SECTIONS.get(u["file"]) if home == "gfx/shade_block.glsl" else None)
        for u in us:
            if u["name"] in seen:
                if (u["type"], u["array"]) != (seen[u["name"]]["type"], seen[u["name"]]["array"]):
                    self.notes.append(f"{home}: {u['name']}: {u['type']} and {seen[u['name']]['type']}: by hand")
                continue
            seen[u["name"]] = u
            where = sorted(x for x in section[u["name"]] if x)
            if "sampler" in u["type"]:
                samplers.append(u)
            elif where:
                for w in where:
                    sections[w].append(u)
            else:
                common.append(u)

        def rows(fields):
            out = []
            for u in sorted(fields, key=lambda u: order.get(u["type"], 4)):
                q = "QVR_MP " if "mediump" in u["quals"] or "QVR_MP" in u["quals"] else ""
                out += u["notes"] + [f"\t{q}{u['type']} {u['name']}{u['array'] or ''};{u['rest']}"]
            return out
        out = ["QVR_BLOCK", "{", *rows(common)]
        for u in samplers:
            out += u["notes"] + [f"\tQVR_TEX {u['name']}_;{u['rest']}"]
        for w, fields in sections.items():
            out += [f"#if {w}", *rows(fields), "#endif"]
        out.append("};")
        out += [f"#define {u['name']} QVR_{FORM[u['type']]}({u['name']}_)" if u["type"] in FORM else f"#error {u['type']} {u['name']}" for u in samplers]
        return out

    def place(self, home, block, texts):
        if home in BLOCKS and home not in self.lines:
            self.lines[home] = block
            self.stage[home] = {"vert", "frag"}
        for f in texts:
            lines = self.lines[f]
            if "\x03" not in lines and not (f == home):
                continue
            at = lines.index("\x03") if "\x03" in lines else 0
            carriers = [i for i, x in enumerate(lines) if (m := re.match(r'\s*#\s*include\s+"([^"]+)"', x)) and m[1] in self.lines and "\x03" in self.lines[m[1]]]
            at = min([at] + carriers) if f != home or home not in BLOCKS else at
            depth, open_at = 0, None  # out of any #if
            for i, x in enumerate(lines[:at]):
                if re.match(r"\s*#\s*if", x):
                    open_at = i if not depth else open_at
                    depth += 1
                elif re.match(r"\s*#\s*endif", x):
                    depth -= 1
            at = open_at if depth else at
            if f != home and home in self.includes(f):  # (it had it before)
                continue
            put = block if f == home else [f'#include "{home}"']
            if any(x[0] == f for x in OF_THE_EYES):
                put = ['#include "common/stereo_views.glsl"', *put]
            if f != home and f.endswith(".glsl"):
                continue  # whoever includes it has the block
            self.lines[f] = lines[:at] + put + lines[at:]

    # -- varyings
    def varyings(self):
        programs = []
        with open(f"{TREE}/Quake/shaders/programs.txt", encoding="utf-8") as f:
            for line in f:
                m = re.match(r"(?:# )?program \w+ vs=(\S+) fs=(\S+)", line)
                if m and m[1] in self.lines:
                    programs.append((m[1], m[2]))
        for vs, fs in dict.fromkeys(programs):  # those without a location: by name
            names = {}
            for f in (vs, fs):
                for x in [f] + self.includes(f):
                    for m in VARYING.finditer("\n".join(self.lines.get(x, ()))):
                        if m["dir"] == ("out" if f == vs else "in") and not m["loc"]:
                            names[m["name"]] = None
            if names:
                self.by_name(vs, fs, names)

    def by_name(self, vs, fs, names):
        group = "gfx" if vs.startswith("gfx/") else vs
        table = self.named[group]
        for n in names:
            if n not in table:
                table[n] = len(table)
        for f in (vs, fs):
            want = "out" if f == vs else "in"
            for x in [f] + self.includes(f):
                if x not in self.lines:
                    continue

                def put(m):
                    if m["loc"] or m["dir"] != want or m["name"] not in table:
                        return m[0]
                    return f"{m['pre']}layout(location = {table[m['name']]}) {m['q1']}{m['dir']} {m['q2']}{m['type']} {m['name']};"
                self.lines[x] = VARYING.sub(put, "\n".join(self.lines[x])).split("\n")

    # -- words
    def words(self, text, f):
        names = set().union(*(self.layers.get(x, set()) for y in [f] + self.includes(f) for x in BLOCKS.get(y, [y])))
        if names:
            text = layered(text, names, f.endswith(".comp"))
        text = re.sub(rf"\b({'|'.join(self.takers)})\((?!tex\b|QVR_)(?!{'|'.join(VIEW_IMAGE)})([A-Z]\w*)\b", r"\1(\2_", text)  # a function that takes a texture: its index
        for a, b in WORDS:
            text = re.sub(a, b, text)
        if f.endswith(".vert") or self.stage[f] == {"vert"}:  # vertices hold floats and uints
            text = re.sub(r"(layout\s*\([^)]*\)\s*in\s+)ivec", r"\1uvec", text)
        if self.stage[f] == {"frag"}:  # a colour without a location
            text = re.sub(r"(?m)^(\s*)out (\w+ \w+;)", r"\1layout(location = 0) out \2", text)
        return text


# ---- files

def read_folder(folder):
    out = {}
    for root, _, files in os.walk(folder):
        for n in files:
            f = os.path.relpath(os.path.join(root, n), folder).replace("\\", "/")
            if not f.startswith("forms/"):
                with open(os.path.join(root, n), encoding="utf-8") as h:
                    out[f] = h.read()
    return out


def old_texts(where):
    if os.path.isdir(where):
        return read_folder(where)
    r = subprocess.run(["git", "-C", TREE, "ls-tree", "-r", "--name-only", where, "--", "Quake/shaders"], capture_output=True, text=True)
    if r.returncode or not r.stdout:
        raise Bad(f"{where}: neither a folder nor a commit with Quake/shaders")
    names = [n for n in r.stdout.split("\n") if n and "/forms/" not in n]
    r = subprocess.run(["git", "-C", TREE, "cat-file", "--batch"], input="".join(f"{where}:{n}\n" for n in names).encode(), capture_output=True)
    out, at = {}, 0
    for n in names:
        end = r.stdout.index(b"\n", at)
        size = int(r.stdout[at:end].split()[2])
        out[n[len("Quake/shaders/"):]] = r.stdout[end + 1:end + 1 + size].decode()
        at = end + 1 + size + 1
    return out


def patch_file(f):
    return os.path.join(PATCHES, f.replace("/", "_") + ".patch")


def patched(texts):
    """The hand's changes laid over the rules' texts."""
    out = dict(texts)
    if not os.path.isdir(PATCHES):
        return out
    for n in sorted(os.listdir(PATCHES)):
        with open(os.path.join(PATCHES, n), encoding="utf-8") as h:
            patch = h.read()
        f = re.search(r"^\+\+\+ (\S+)", patch, re.M)[1]
        out[f] = applied(out.get(f, ""), patch, f)
        if not out[f]:
            del out[f]
    return out


def applied(text, patch, name):
    lines, out, at = text.splitlines(True), [], 0
    for part in re.split(r"(?m)^(?=@@ )", patch)[1:]:
        head, _, body = part.partition("\n")
        a, n = re.match(r"@@ -(\d+)(?:,(\d+))? ", head).groups()
        start = int(a) - (1 if n != "0" else 0)
        rows = [r for r in body.splitlines(True) if r[:1] in " +-"]
        was = [r[1:] for r in rows if r[0] in " -"]
        if lines[start:start + len(was)] != was:
            raise Bad(f"{name}: its patch doesn't fit at line {a}: {''.join(was[:3])!r}")
        out += lines[at:start] + [r[1:] for r in rows if r[0] in " +"]
        at = start + len(was)
    return "".join(out + lines[at:])


def ported(old, bare=False):
    p = Port(old)
    texts = p.texts()
    return (texts if bare else patched(texts)), p.notes


def put_folder(folder, texts):
    for f, t in texts.items():
        os.makedirs(os.path.dirname(os.path.join(folder, f)) or folder, exist_ok=True)
        with open(os.path.join(folder, f), "w", encoding="utf-8", newline="\n") as h:
            h.write(t)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--old", required=True)
    ap.add_argument("--out")
    ap.add_argument("--bare", action="store_true")
    ap.add_argument("--record", action="store_true")
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args()
    try:
        texts, notes = ported(old_texts(args.old), args.bare or args.record)
        for n in notes:
            print("note: " + n)
        if args.out:
            put_folder(args.out, texts)
            print(f"{len(texts)} texts written to {args.out}")
        mine = {f: t for f, t in read_folder(f"{TREE}/Quake/shaders").items() if f not in OURS}
        if args.record:
            os.makedirs(PATCHES, exist_ok=True)
            count = 0
            for f in sorted(set(mine) | set(texts)):
                a, b = texts.get(f, ""), mine.get(f, "")
                patch = "".join(difflib.unified_diff(a.splitlines(True), b.splitlines(True), f, f, n=1))
                if patch or os.path.exists(patch_file(f)):
                    with open(patch_file(f), "w", encoding="utf-8", newline="\n") as h:
                        h.write(patch or f"--- {f}\n+++ {f}\n")
                    count += bool(patch)
            print(f"{count} patches of {len(mine)} texts")
        if args.check:
            bad = [f for f in sorted(set(mine) | set(texts)) if mine.get(f) != texts.get(f)]
            for f in bad:
                print(f"DIFFERENT {f}")
            print(f"{len(mine)} texts, {len(bad)} are not what the rules and patches give")
            return 1 if bad else 0
        return 0
    except Bad as e:
        print(f"shader_port.py: {e}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
