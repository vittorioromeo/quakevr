#!/usr/bin/env python3
"""glsl_to_vk.py -- the game's GLSL (the exact text the OpenGL driver gets, PC or ES form) turned into Vulkan GLSL and SPIR-V.

A prototype for the Vulkan port (docs/vr-port/vulkan/MAP_SHADERS.md): it works on a PROGRAM (its stages together), since
the loose uniforms' block and the varyings' locations must agree between the stages.

What it does to each stage, after glslang's own preprocessor (-E: only the variant's active code is left):
  1  #version -> 460 (the ES text too: its precision statements and qualifiers stay, glslang turns mediump into
     RelaxedPrecision); the OpenGL-only #extension lines dropped, Vulkan's added.
  2  loose uniforms (all have an explicit location) -> one block for the whole program: push constants when they fit
     (--push-limit), else a uniform block (std140, set 3 binding 0). The reflection gives each GL location its offset.
  3  resources: GL's four binding name spaces -> descriptor sets (GL's numbers kept, no renumbering by hand):
       set 0  uniform block N -> N, storage block N -> 16 + N
       set 1  sampler unit N -> N,  image unit N -> 64 + N
       set 2  binding 0: the texture table (bindless)
       set 3  binding 0: the loose uniforms that do not fit in push constants
  4  sampler2D(uvec2 handle) (GL_ARB_bindless_texture) -> QvrTextures[handle.x]: the buffers hold a table index where they
     held the handle; a sampler local variable (illegal in Vulkan) -> a #define until its function's end.
  5  gl_VertexID -> gl_VertexIndex; gl_BaseInstance + gl_InstanceID -> gl_InstanceIndex, any other gl_InstanceID ->
     (gl_InstanceIndex - gl_BaseInstance); gl_DrawIDARB, gl_BaseInstanceARB -> their core names.
  6  GL_OVR_multiview2 -> GL_EXT_multiview: gl_ViewID_OVR -> gl_ViewIndex, layout(num_views) dropped.
  7  gl_DepthRange -> a vec2 (near, diff) in the loose uniforms' block (Vulkan GLSL has none).
  8  varyings and fragment outputs without a location -> locations given by name across the stages.
  9  framebuffer fetch (GL_EXT_shader_framebuffer_fetch, an `inout` output) -> a subpass input (set 1, 80 + location) read at
     main's start; the pass must declare the attachment as an input too (noted in the report).
 10  gl_ClipDistance[N] = x -> x only where bit N of the specialization constant 0 (QvrClipPlanes) is set, else 1: Vulkan has
     no glEnable(GL_CLIP_DISTANCEn), every plane written clips. The pipeline's key takes GL's enabled planes.
 11  a signed integer vertex attribute -> unsigned, read back through a macro: the game feeds them unsigned bytes, and
     Vulkan wants the format's and the shader's signedness equal.
Not touched: gl_FragCoord, dFdy, texture coordinates. They stay right when every offscreen image keeps OpenGL's row
order (a positive viewport height: row 0 is NDC y = -1 in both APIs); only the front face's winding turns over and the
last blit to the screen or the headset flips. See the map.

With --prelude it writes the port's own form instead (Quake/shaders/prelude.glsl; to_prelude below): a folder of texts and a
programs.txt that pack.py compiles. The loose uniforms become the block, samplers its fields or the view's images by their names,
storage goes to its numbers. One text a variant and nothing said about the layers of the view's images: that is piece B5's work. It
shows that pack.py and the prelude take everything the game has today.

Use:
  glsl_to_vk.py --programs corpus.json --stages <folder> --out <folder> --prelude
  glsl_to_vk.py --programs corpus.json --stages <folder of <id>.<ext>> --out <folder> [-j N] [--spirv-val] [--opt]
  glsl_to_vk.py --files a.vert a.frag --out <folder>
Writes <key>.<ext> (Vulkan GLSL), <key>.<ext>.spv and report.json (per program: reflection, errors).
Needs glslang.exe (and spirv-val, spirv-opt) of a Vulkan SDK: --sdk or VULKAN_SDK.
"""
import argparse
import collections
import concurrent.futures
import hashlib
import json
import os
import re
import subprocess
import sys

UBO_SET, UBO_BASE, SSBO_BASE = 0, 0, 16
TEX_SET, SAMPLER_BASE, IMAGE_BASE, TILE_BASE = 1, 0, 64, 80
BINDLESS_SET, LOOSE_SET = 2, 3
BINDLESS_COUNT = 4096
DEPTH_RANGE_LOCATION = -1  # the reflection's location of the (near, diff) that stands for gl_DepthRange

DROP_EXTENSIONS = {
    "GL_ARB_bindless_texture", "GL_ARB_shader_draw_parameters", "GL_OVR_multiview", "GL_OVR_multiview2",
    "GL_EXT_clip_cull_distance", "GL_NV_shader_noperspective_interpolation", "GL_EXT_shader_framebuffer_fetch", "GL_ARM_shader_framebuffer_fetch_depth_stencil",
    "GL_NV_gpu_shader5", "GL_ARB_gpu_shader5",
}
QUAL = r"(?:highp|mediump|lowp|restrict|readonly|writeonly|coherent|volatile|flat|smooth|noperspective|centroid|sample|invariant|precise)"
SCALARS = {"float": 1, "int": 1, "uint": 1, "bool": 1}


def type_layout(t, count, std140):
    """(alignment, size) in bytes of a member of type t, count > 0 an array."""
    if t in SCALARS:
        a, s = 4, 4
    elif re.fullmatch(r"[iub]?vec[234]", t):
        n = int(t[-1])
        a, s = (8, 8) if n == 2 else (16, 4 * n)
    elif re.fullmatch(r"mat[234](x[234])?", t):
        m = re.fullmatch(r"mat([234])(?:x([234]))?", t)
        cols, rows = int(m[1]), int(m[2] or m[1])
        ca = 8 if rows == 2 and not std140 else 16
        a, s = ca, ca * cols
    else:
        raise ValueError(f"type {t}")
    if count:
        if std140:
            a = max(a, 16)
        stride = (s + a - 1) // a * a
        s = stride * count
    return a, s


def top_level(text):
    """The text cut into top-level pieces: ('#', line) | ('stmt', 'decl;') | ('body', 'head { ... } name;' or a function)."""
    out, i, n = [], 0, len(text)
    while i < n:
        while i < n and text[i].isspace():
            i += 1
        if i >= n:
            break
        if text[i] == "#":
            j = text.find("\n", i)
            j = n if j < 0 else j
            out.append(("#", text[i:j].strip()))
            i = j
            continue
        depth, j, body = 0, i, False
        while j < n:
            ch = text[j]
            if ch in "{(":
                depth += 1
                body = body or ch == "{"
            elif ch in "})":
                depth -= 1
                if ch == "}" and depth == 0:
                    head = text[i:text.index("{", i)]
                    if re.search(r"\)\s*$", head):  # a function: no ';' after its body
                        j += 1
                        break
            elif ch == ";" and depth == 0:
                j += 1
                break
            j += 1
        out.append(("body" if body else "stmt", text[i:j]))
        i = j
    return out


def strip_comments(t):
    return re.sub(r"/\*.*?\*/|//[^\n]*", " ", t, flags=re.S)


class Stage:
    def __init__(self, ext, text):
        self.ext, self.pieces = ext, top_level(strip_comments(text))
        self.issues, self.uniforms, self.resources = [], [], []
        self.varyings = []  # (piece index, direction, name, type, count, qualifiers, location or None)
        self.bindless = self.multiview = self.depth_range = self.viewport_index = False


LAYOUT = r"(?:layout\s*\(([^)]*)\)\s*)?"


def scan(st):
    """The declarations of a stage: what the program-wide choices need."""
    for k, (kind, p) in enumerate(st.pieces):
        if kind == "#":
            m = re.match(r"#extension\s+(\w+)\s*:", p)
            if m and m[1] == "GL_ARB_bindless_texture":
                st.bindless = True
            elif m and m[1].startswith("GL_OVR_multiview"):
                st.multiview = True
            elif m and m[1] == "GL_EXT_shader_framebuffer_fetch":
                st.issues.append("framebuffer fetch (inout output) made a subpass input: its render pass must give the colour attachment as an input attachment too")
            elif m and m[1] not in DROP_EXTENSIONS and "viewport" not in m[1]:
                st.issues.append(f"unknown extension {m[1]}")
            continue
        s = re.sub(r"\s+", " ", p).strip()
        if kind == "stmt":
            m = re.match(rf"{LAYOUT}((?:{QUAL} )*)uniform ((?:{QUAL} )*)(\w+) (.*);$", s)
            if m:
                lay, q, typ, rest = m[1] or "", (m[2] + m[3]).split(), m[4], m[5]
                if re.search(r"sampler|image|atomic", typ):
                    b = re.search(r"binding\s*=\s*(\d+)", lay)
                    nm = re.match(r"(\w+)\s*(?:\[(\d*)\])?$", rest)
                    if not b or not nm:
                        st.issues.append(f"resource not understood: {s[:120]}")
                        continue
                    st.resources.append(dict(kind="image" if "image" in typ else "sampler", type=typ, binding=int(b[1]),
                                             name=nm[1], count=int(nm[2] or 0), piece=k, layout=lay, quals=q))
                else:
                    loc = re.search(r"location\s*=\s*(\d+)", lay)
                    if "=" in rest:
                        st.issues.append(f"uniform initialiser: {s[:120]}")
                    for one in rest.split(","):
                        nm = re.match(r"\s*(\w+)\s*(?:\[\s*(\d+)\s*\])?", one)
                        if not loc or not nm:
                            st.issues.append(f"loose uniform not understood: {s[:120]}")
                            continue
                        st.uniforms.append(dict(location=int(loc[1]), type=typ, name=nm[1], count=int(nm[2] or 0), piece=k,
                                                precision=[x for x in q if x in ("highp", "mediump", "lowp")]))
                continue
            m = re.match(rf"{LAYOUT}((?:{QUAL} )*)(in|out|inout) ((?:{QUAL} )*)(\w+) (.*);$", s)
            if m:
                loc = re.search(r"location\s*=\s*(\d+)", m[1] or "")
                for one in m[6].split(","):
                    nm = re.match(r"\s*(\w+)\s*(?:\[\s*(\d+)\s*\])?", one)
                    if nm and not nm[1].startswith("gl_"):
                        st.varyings.append(dict(piece=k, dir=m[3], name=nm[1], type=m[5], count=int(nm[2] or 0),
                                                quals=(m[2] + m[4]).split(), layout=m[1] or "", location=int(loc[1]) if loc else None))
        elif kind == "body":
            m = re.match(rf"{LAYOUT}((?:{QUAL} )*)(uniform|buffer) (\w+) ?\{{", s)
            if m:
                b = re.search(r"binding\s*=\s*(\d+)", m[1] or "")
                if not b:
                    st.issues.append(f"block without a binding: {s[:80]}")
                    continue
                st.resources.append(dict(kind="ubo" if m[3] == "uniform" else "ssbo", type=m[4], binding=int(b[1]), name=m[4], count=0,
                                         piece=k, layout=m[1], quals=m[2].split()))
        if "gl_DepthRange" in p:
            st.depth_range = True
        if "gl_ViewportIndex" in p:
            st.viewport_index = True


def locations_of(t, count):
    n = 1
    m = re.fullmatch(r"mat([234])(?:x[234])?", t)
    if m:
        n = int(m[1])
    return n * max(count, 1)


def plan_uniforms(stages, push_limit):
    """The program's loose uniforms, by location, with one layout for all stages."""
    table, issues = {}, []
    for st in stages.values():
        for u in st.uniforms:
            t = table.get(u["location"])
            if t is None:
                table[u["location"]] = dict(location=u["location"], type=u["type"], count=u["count"], precision=u["precision"], names={st.ext: u["name"]})
            else:
                if (t["type"], t["count"]) != (u["type"], u["count"]):
                    issues.append(f"uniform location {u['location']}: {t['type']}[{t['count']}] and {u['type']}[{u['count']}] in one program")
                t["names"][st.ext] = u["name"]
    if any(st.depth_range for st in stages.values()):
        table[DEPTH_RANGE_LOCATION] = dict(location=DEPTH_RANGE_LOCATION, type="vec2", count=0, precision=[], names={e: "QvrDepthRange" for e, s in stages.items() if s.depth_range})
    if not table:
        return [], 0, None, issues

    def place(std140):
        def key(u):
            a, s = type_layout(u["type"], u["count"], std140)
            return (-a if not (u["type"].endswith("vec3") and not u["count"]) else -15.5, -s, u["location"])
        off, out = 0, []
        rows = sorted(table.values(), key=key)
        scalars = [u for u in rows if type_layout(u["type"], u["count"], std140) == (4, 4)]
        for u in rows:
            a, s = type_layout(u["type"], u["count"], std140)
            if (a, s) == (4, 4):
                continue
            off = (off + a - 1) // a * a
            out.append((u, off))
            off += s
            if s == 12 and scalars:  # a scalar in a vec3's fourth word
                out.append((scalars.pop(0), off))
                off += 4
        for u in scalars:
            out.append((u, off))
            off += 4
        return out, off

    rows, size = place(False)
    where = "push"
    if size > push_limit:
        rows, size = place(True)
        where = "ubo"
    return rows, size, where, issues


def emit(st, uniforms, where, names, opts):
    """The stage's Vulkan GLSL."""
    head = ["#version 460"]
    if st.multiview:
        head.append("#extension GL_EXT_multiview : require")
    if st.viewport_index:
        head.append("#extension GL_ARB_shader_viewport_layer_array : require")
    if st.bindless and opts.nonuniform:
        head.append("#extension GL_EXT_nonuniform_qualifier : require")
    drop_uniform = {u["piece"] for u in st.uniforms}
    res = {r["piece"]: r for r in st.resources}
    var = collections.defaultdict(list)
    for v in st.varyings:
        var[v["piece"]].append(v)
    precision, code, tiles = [], [], []
    for k, (kind, p) in enumerate(st.pieces):
        if kind == "#":
            if p.startswith("#line") or re.match(r"#(version|extension)", p):
                continue
            code.append(p)
            continue
        s = p.strip()
        if s.startswith("precision "):
            precision.append(s)
            continue
        if k in drop_uniform or re.match(r"layout\s*\(\s*num_views\s*=\s*\d+\s*\)\s*in\s*;", s):
            continue
        if k in res:
            r = res[k]
            sets = {"ubo": (UBO_SET, UBO_BASE), "ssbo": (UBO_SET, SSBO_BASE), "sampler": (TEX_SET, SAMPLER_BASE), "image": (TEX_SET, IMAGE_BASE)}
            dset, base = sets[r["kind"]]
            s = re.sub(r"binding\s*=\s*\d+", f"set = {dset}, binding = {base + r['binding']}", s, count=1)
        elif k in var and var[k][0]["dir"] == "inout":  # framebuffer fetch: the attachment as a subpass input, read at main's start
            v = var[k][0]
            loc = v["location"] or 0
            s = (f"layout(location = {loc}) out {v['type']} {v['name']};\n"
                 f"layout(input_attachment_index = {loc}, set = {TEX_SET}, binding = {TILE_BASE + loc}) uniform subpassInput QvrTile{loc};")
            tiles.append(f"\n\t{v['name']} = subpassLoad(QvrTile{loc});")
        elif k in var and st.ext == "vert" and var[k][0]["dir"] == "in" and re.fullmatch(r"int|ivec[234]", var[k][0]["type"]):
            v = var[k][0]
            u = v["type"].replace("ivec", "uvec").replace("int", "uint")
            s = re.sub(rf"\b{v['type']}\s+{v['name']}\b", f"{u} qvr_{v['name']}", s) + f"\n#define {v['name']} {v['type']}(qvr_{v['name']})"
        elif k in var and any(v["location"] is None for v in var[k]):
            lines = []
            for v in var[k]:
                q = " ".join(v["quals"])
                lay = re.sub(r"\s", "", v["layout"])
                loc = names[(st.ext, v["dir"], v["name"])]
                arr = f"[{v['count']}]" if v["count"] else ""
                lines.append(f"layout(location = {loc}{', ' + lay if lay else ''}) {q + ' ' if q else ''}{v['dir']} {v['type']} {v['name']}{arr};")
            s = "\n".join(lines)
        code.append(s)
    out = head + precision
    if st.bindless and any("sampler2D(" in re.sub(r"sampler2D\s+\(", "sampler2D(", c) for c in code):
        out.append(f"layout(set = {BINDLESS_SET}, binding = 0) uniform sampler2D QvrTextures[{'' if opts.nonuniform else BINDLESS_COUNT}];")
    mine = [u for u, _ in uniforms if st.ext in u["names"]]
    if mine:
        lay = "layout(push_constant, std430)" if where == "push" else f"layout(set = {LOOSE_SET}, binding = 0, std140)"
        out.append(f"{lay} uniform QvrLoose\n{{")
        for u, off in uniforms:
            name = u["names"].get(st.ext, f"qvr_unused_{u['location'] if u['location'] >= 0 else 'dr'}")
            arr = f"[{u['count']}]" if u["count"] else ""
            pre = u["precision"][0] + " " if u["precision"] else ""
            out.append(f"\tlayout(offset = {off}) {pre}{u['type']} {name}{arr};")
        out.append("};")
    if tiles:
        code = [re.sub(r"(\bvoid\s+main\s*\(\s*(?:void)?\s*\)\s*\{)", lambda m: m[1] + "".join(tiles), c) for c in code]
    text = "\n".join(code)

    # bindless: a sampler local -> a macro until the function's end (the same name is a parameter elsewhere)
    if st.bindless:
        idx = "nonuniformEXT(%s)" if opts.nonuniform else "%s"
        parts = []
        for c in code:
            locs = re.findall(r"\bsampler2D\s+(\w+)\s*=\s*sampler2D\s*\(\s*([\w.\[\]]+)\s*\)\s*;", c)
            for name, handle in locs:
                h = re.sub(r"\.(xy|zw)$", lambda m: "." + m[1][0], handle)
                h = h if h != handle else handle + ".x"
                c = re.sub(rf"\bsampler2D\s+{name}\s*=\s*sampler2D\s*\([^)]*\)\s*;", f"\n#define {name} QvrTextures[{idx % ('int(' + h + ')')}]\n", c)
            if locs:
                c += "".join(f"\n#undef {name}" for name, _ in locs)
            parts.append(c)
        text = "\n".join(parts)
        if re.search(r"\bsampler\w+\s*\(\s*\w", text):
            st.issues.append("a bindless constructor is left")

    text = re.sub(r"\bgl_BaseInstance(ARB)?\s*\+\s*gl_InstanceID\b", "gl_InstanceIndex", text)
    text = re.sub(r"\bgl_InstanceID\b", "gl_InstanceIndex" if opts.zero_base else "(gl_InstanceIndex - gl_BaseInstance)", text)
    text = re.sub(r"\bgl_VertexID\b", "gl_VertexIndex", text)
    text = re.sub(r"\bgl_DrawIDARB\b", "gl_DrawID", text)
    text = re.sub(r"\bgl_BaseInstanceARB\b", "gl_BaseInstance", text)
    text = re.sub(r"\bint\s*\(\s*gl_ViewID_OVR\s*\)", "gl_ViewIndex", text)
    text = re.sub(r"\bgl_ViewID_OVR\b", "uint(gl_ViewIndex)", text)
    text = re.sub(r"\bgl_DepthRange\s*\.\s*near\b", "QvrDepthRange.x", text)
    text = re.sub(r"\bgl_DepthRange\s*\.\s*diff\b", "QvrDepthRange.y", text)
    text = re.sub(r"\bgl_DepthRange\s*\.\s*far\b", "(QvrDepthRange.x + QvrDepthRange.y)", text)
    text, clips = re.subn(r"\bgl_ClipDistance\s*\[\s*(\d+)\s*\]\s*=\s*([^;]+);",
                          r"gl_ClipDistance[\1] = (QvrClipPlanes & (1u << \1)) != 0u ? (\2) : 1.0;", text)
    if clips:
        out.append("layout(constant_id = 0) const uint QvrClipPlanes = 0u; // GL's enabled clip planes, a bit each")
    out.append(text)
    return "\n".join(out) + "\n"


def link_varyings(stages):
    """Locations for the varyings and outputs that have none, by name across the stages. {(ext, dir, name): location}"""
    names, issues = {}, []
    if "vert" in stages and "frag" in stages:
        vs, fs = stages["vert"], stages["frag"]
        taken = set()
        for st, d in ((vs, "out"), (fs, "in")):
            for v in st.varyings:
                if v["dir"] == d and v["location"] is not None:
                    taken |= set(range(v["location"], v["location"] + locations_of(v["type"], v["count"])))
        nxt, by_name = 0, {}
        for st, d in ((vs, "out"), (fs, "in")):
            for v in st.varyings:
                if v["dir"] != d or v["location"] is not None:
                    continue
                if v["name"] not in by_name:
                    n = locations_of(v["type"], v["count"])
                    while any(x in taken for x in range(nxt, nxt + n)):
                        nxt += 1
                    by_name[v["name"]] = nxt
                    nxt += n
                names[(st.ext, d, v["name"])] = by_name[v["name"]]
        outs = {v["name"]: v for v in vs.varyings if v["dir"] == "out"}
        locs = {v["location"] for v in outs.values() if v["location"] is not None}
        for v in fs.varyings:
            if v["dir"] == "in" and ((v["location"] is None and v["name"] not in outs) or (v["location"] is not None and v["location"] not in locs)):
                issues.append(f"fragment input {v['name']} (location {v['location']}) has no vertex output")
    for st in stages.values():
        for d in ("in", "out", "inout"):
            free, used = 0, {v["location"] for v in st.varyings if v["dir"] == d and v["location"] is not None}
            for v in st.varyings:
                if v["dir"] == d and v["location"] is None and (st.ext, d, v["name"]) not in names:
                    while free in used:
                        free += 1
                    names[(st.ext, d, v["name"])] = free
                    used.add(free)
    return names, issues


def transform(texts, opts):
    """texts: {ext: preprocessed GLSL}. Returns ({ext: Vulkan GLSL}, reflection, issues)."""
    stages = {e: Stage(e, t) for e, t in texts.items()}
    for st in stages.values():
        scan(st)
    uniforms, size, where, issues = plan_uniforms(stages, opts.push_limit)
    names, more = link_varyings(stages)
    out = {e: emit(st, uniforms, where, names, opts) for e, st in stages.items()}
    refl = dict(
        loose=dict(where=where, bytes=size, uniforms=[dict(location=u["location"], type=u["type"], count=u["count"], offset=o, stages=sorted(u["names"]), name=next(iter(u["names"].values()))) for u, o in uniforms]),
        resources={e: [dict(kind=r["kind"], binding=r["binding"], name=r["name"], type=r["type"], layout=r["layout"], quals=r["quals"], count=r["count"]) for r in st.resources] for e, st in stages.items()},
        bindless=any(st.bindless for st in stages.values()), multiview=any(st.multiview for st in stages.values()))
    return out, refl, issues + more + [f"{e}: {i}" for e, st in stages.items() for i in st.issues]


# ---- the port's own form (--prelude)

# Samplers and buffers that the view holds, by today's names.
VIEW_IMAGE = {"ShadowAtlas": "SHADOWS", "ShadowStatic": "SHADOWS_STATIC", "LMTex": "LIGHTMAP", "LuxTex": "LIGHTDIRS", "DlightTex": "DLIGHTMAP", "LiquidVolume": "LIQUID_VOLUME",
              "SunVolume": "SUN_VOLUME", "SunDust": "SUN_DUST", "DetailTex": "DETAIL", "DecalAtlas": "DECAL_ATLAS", "PermDecalAtlas": "PERMDECAL_ATLAS", "WoundMasks": "WOUNDS",
              "WoundMasksFine": "WOUNDS_FINE", "WoundBloodFine": "WOUNDS_BLOOD", "EnvCube": "ENV_CUBE", "LiquidCube": "LIQUID_CUBE", "PortalScene": "PORTALS", "GatePictureTex": "GATE_PICTURE",
              "WetRain": "RAIN_MAP", "RainMap": "RAIN_MAP", "BoughMap": "BOUGH_MAP"}
VIEW_BUFFER = {"LightBuffer": "LIGHTS", "ShadowFaces": "SHADOWFACES", "DecalBuffer": "DECALS", "DecalGridBuffer": "DECALGRID", "DecalReachBuffer": "DECALREACH", "DecalReach": "DECALREACH",
               "PermDecalTableBuffer": "PERMDECALS", "PermDecalTable": "PERMDECALS", "WorldHoleBuffer": "HOLES"}
# The buffer textures of the ES form, back at the storage numbers they came from (vr/vr_gltexels.cpp).
TEXEL_BUFFER = {"SmoothRest": 8, "SmoothSwing": 9, "PoseFrac": 11, "Dents": 12, "MotionPrev": 14, "HumMasks": 4, "vert_cmd": 5, "cmd_call": 6}
FORM = {"sampler2D": "2D", "sampler2DArray": "ARRAY", "samplerCube": "CUBE", "sampler3D": "3D", "sampler2DMS": "MS", "sampler2DMSArray": "MS_ARRAY", "usampler2D": "U2D", "isampler2D": "I2D",
        "usampler3D": "U3D", "sampler2DShadow": "2D_SHADOW"}
PLAIN_QUALIFIERS = r"\b(?:highp|lowp|restrict)\s+"


def matching(text, i):
    """The place of the bracket that closes the one at i."""
    depth = 0
    for k in range(i, len(text)):
        depth += (text[k] in "([{") - (text[k] in ")]}")
        if not depth:
            return k
    raise ValueError("brackets")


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
    """Each call name(...) replaced by change(arguments), from the last to the first."""
    for m in reversed(list(re.finditer(rf"\b{name}\s*\(", text))):
        args, end = arguments(text, m.end() - 1)
        new = change([a.strip() for a in args])
        if new is not None:
            text = text[:m.start()] + new + text[end + 1:]
    return text


def compact_varyings(stages, names):
    """Keep the original interstage links but close gaps such as GL's out_prevclip at 29.
    Vertex attributes and colour attachments have fixed locations and must stay put."""
    links, used = [], set()
    for ext, direction in (("vert", "out"), ("frag", "in")):
        if ext not in stages:
            continue
        for v in stages[ext].varyings:
            if v["dir"] != direction:
                continue
            loc = v["location"]
            if loc is None:
                loc = names[ext, direction, v["name"]]
            links.append((v, loc))
            used.update(range(loc, loc + locations_of(v["type"], v["count"])))
    packed = {loc: i for i, loc in enumerate(sorted(used))}
    for v, loc in links:
        v["location"] = packed[loc]


def to_prelude(texts):
    """texts: {ext: preprocessed GLSL}. Returns ({ext: a text for pack.py}, the program's defines, issues)."""
    stages = {e: Stage(e, t) for e, t in texts.items()}
    for st in stages.values():
        scan(st)
    uniforms, _, _, issues = plan_uniforms(stages, 1 << 30)
    names, more = link_varyings(stages)
    compact_varyings(stages, names)
    issues, defines = issues + more, []
    taking = {}  # functions that are handed samplers: name -> {argument: its types}. Two of one name for two types get two names
    for st in stages.values():
        for kind, p in st.pieces:
            m = re.match(r"[\w\s]*?\b(\w+)\s*\(", p) if kind == "body" else None
            if m and re.search(r"\)\s*$", p[:p.index("{")]):
                for i, a in enumerate(arguments(p, m.end() - 1)[0]):
                    t = re.search(r"\b([iu]?sampler\w+)\s+(\w+)\s*$", a)
                    if t and t[1] != "sampler2DShadow":
                        taking.setdefault(m[1], {}).setdefault(i, set()).add(t[1])

    def named(f, i, t):
        return f"{f}_{FORM[t]}" if len(taking[f][i]) > 1 and t != "sampler2D" else f
    handed = set()  # what is handed to them can't be one of the view's own samplers
    for st in stages.values():
        for kind, p in st.pieces:
            for f, places in taking.items():
                calls(p, f, lambda a, places=places: handed.update(a[i] for i in places if i < len(a) and re.fullmatch(r"\w+", a[i])))
    fields, reads = {}, {}
    for e, st in stages.items():
        for q in st.resources:
            n = q["name"]
            q["to"] = None
            if q["kind"] == "sampler" and "Buffer" in q["type"]:
                q["to"] = "texels"
            elif q["kind"] == "sampler":
                image = VIEW_IMAGE.get(n) if q["binding"] and n not in handed else None
                q["to"] = f"QVR_VIEW_IMAGE(QVR_VI_{image}) {q['type']} {n};" if image else "field"
            elif q["kind"] == "image" and "writeonly" not in q["quals"] + q["layout"].split() and st.ext == "frag" and n.startswith("LightClusters"):
                q["to"] = "QVR_VIEW_IMAGE(QVR_VI_CLUSTERS) usampler3D LightClusters;" if n == "LightClusters" else "field"
                q["type"] = "usampler3D"
                reads[(e, n)] = True
            if q["to"] == "field":
                if fields.setdefault(n, (q["type"], q["count"])) != (q["type"], q["count"]):
                    issues.append(f"{n}: a {q['type']} here and a {fields[n][0]} there")

    # The block: the vectors first, as plan_uniforms puts them, then the textures.
    rows, renamed = [], {e: {} for e in stages}
    for u, _ in uniforms:
        n = next(iter(u["names"].values())) + ("_" if next(iter(u["names"].values())) in ("near", "far", "small") else "")
        for e, own in u["names"].items():
            if own != n:
                renamed[e][own] = n
        mp = "QVR_MP " if "mediump" in u["precision"] or "lowp" in u["precision"] else ""
        rows.append(f"    {mp}{u['type']} {n}{'[%d]' % u['count'] if u['count'] else ''};")
    block = [f"    QVR_TEX {n}_{'[%d]' % c if c else ''};" for n, (_, c) in sorted(fields.items())]
    block = ["QVR_BLOCK", "{", *rows, *block, "};"] if rows or block else []

    out = {}
    for e, st in stages.items():
        head = list(block) if any(u["names"].get(e) for u, _ in uniforms) or any(q["to"] == "field" for q in st.resources) else []
        head += [f"#define {a} {b}" for a, b in renamed[e].items()]
        gone = {u["piece"] for u in st.uniforms}
        res = {q["piece"]: q for q in st.resources}
        var = collections.defaultdict(list)
        for v in st.varyings:
            var[v["piece"]].append(v)
        code, start = [], ""
        for k, (kind, p) in enumerate(st.pieces):
            if kind == "#":
                if not re.match(r"#(line|version|extension)", p):
                    code.append(p)
                continue
            s = p.strip()
            if k in gone or s.startswith("precision ") or re.match(r"layout\s*\(\s*num_views", s) or re.match(r"(out\s+)?float\s+gl_ClipDistance", s) or re.search(r"\bout\s+float\s+gl_ClipDistance", s):
                continue
            if k in res:
                q = res[k]
                quals = " ".join(x for x in q["quals"] if x in ("readonly", "writeonly", "coherent"))
                if q["to"] == "texels":
                    word = q["type"].startswith("u")
                    where = f"QVR_VIEW_BUFFER(QVR_VS_{VIEW_BUFFER[q['name']]})" if q["name"] in VIEW_BUFFER else f"QVR_BUFFER({TEXEL_BUFFER[q['name']]}) readonly buffer"
                    code.append(f"{where} {q['name']}Buffer {{ {'uint' if word else 'vec4'} {q['name']}[]; }};")
                elif q["to"] == "field":
                    code.append(f"#define {q['name']} QVR_{FORM[q['type']]}({q['name']}_)" if not q["count"] else f"#define {q['name']}(i) QVR_{FORM[q['type']]}({q['name']}_[i])")
                    if q["count"]:
                        issues.append(f"{q['name']}: an array of samplers")
                elif q["to"]:
                    code.append(q["to"])
                elif q["kind"] == "image":
                    form = next(x for x in re.split(r"[\s,]+", q["layout"]) if re.fullmatch(r"r\w*\d+\w*", x))
                    code.append(f"QVR_STORE({q['binding']}, {form}) {quals + ' ' if quals else ''}{q['type']} {q['name']};")
                elif q["name"] == "QvrStereoUBO":
                    continue  # the prelude's QvrEyes
                else:
                    body = s[s.index("{"):]
                    if q["kind"] == "ubo":
                        n = q["name"]
                        if n in ("FrameDataUBO", "FrameCullUBO"):  # one block in several forms today: here each is one of its own
                            n += "_" + hashlib.sha1(re.sub(r"\s+|highp|mediump", "", body).encode()).hexdigest()[:4]
                        code.append(f"QVR_VIEW_BLOCK({q['binding']}) {n}\n{body}")
                    elif q["name"] in VIEW_BUFFER:
                        code.append(f"QVR_VIEW_BUFFER(QVR_VS_{VIEW_BUFFER[q['name']]}) {q['name']}\n{body}")
                    else:
                        code.append(f"QVR_BUFFER({q['binding']}) {quals + ' ' if quals else ''}buffer {q['name']}\n{body}")
                continue
            if k in var:
                v = var[k][0]
                if v["dir"] == "inout":
                    code.append(f"layout(location = {v['location'] or 0}) out {v['type']} {v['name']};")
                    start += f"\n    {v['name']} = subpassLoad(QvrTileColor);"
                    continue
                if st.ext == "vert" and v["dir"] == "in" and re.fullmatch(r"int|ivec[234]", v["type"]):
                    u = v["type"].replace("ivec", "uvec").replace("int", "uint")
                    code.append(f"layout(location = {v['location'] if v['location'] is not None else names[(e, 'in', v['name'])]}) in {u} raw_{v['name']};\n#define {v['name']} {v['type']}(raw_{v['name']})")
                    continue
                for v in var[k]:
                    quals = " ".join(x for x in v["quals"] if x not in ("highp", "mediump", "lowp"))
                    mp = "QVR_MP " if "mediump" in v["quals"] or "lowp" in v["quals"] else ""
                    lay = re.sub(r"location\s*=\s*\d+", "", v["layout"]).strip(" ,")
                    loc = v["location"] if v["location"] is not None else names[(e, v["dir"], v["name"])]
                    code.append(f"layout(location = {loc}{', ' + lay if lay else ''}) {quals + ' ' if quals else ''}{v['dir']} {mp}{v['type']} {v['name']}{'[%d]' % v['count'] if v['count'] else ''};")
                continue
            # Code. Locals that are samplers, functions that are handed some, and their calls.
            undo, own = [], {}
            for name, handle in re.findall(r"\bsampler2D\s+(\w+)\s*=\s*sampler2D\s*\(\s*([\w.\[\]]+)\s*\)\s*;", s):
                index = re.sub(r"\.(xy|zw)$", lambda m: "." + m[1][0], handle)
                index = index if index != handle else handle + ".x"
                s = re.sub(rf"\bsampler2D\s+{name}\s*=\s*sampler2D\s*\([^)]*\)\s*;", f"\n#define {name}_ ({index})\n#define {name} QVR_2D({name}_)\n", s)
                undo += [name, name + "_"]
            m = re.match(r"[\w\s]*?\b(\w+)\s*\(", s) if kind == "body" else None
            if m and m[1] in taking and re.search(r"\)\s*$", s[:s.index("{")]):
                open_, inner = s.index("{"), []
                top = s[:open_]
                for a in reversed(list(re.finditer(r"\b(?:(?:highp|mediump|lowp)\s+)?([iu]?sampler\w+)\s+(\w+)", top))):
                    t = a[1]
                    if t == "sampler2DShadow":
                        continue
                    own[a[2]] = t
                    top = top[:a.start()] + f"QVR_TEX {a[2]}_" + top[a.end():]
                    top = re.sub(rf"\b{m[1]}\s*\(", named(m[1], next(iter(taking[m[1]])), t) + "(", top)
                    a = (None, a[2])
                    inner.append(f"#define {a[1]} QVR_{FORM[t]}({a[1]}_)")
                    undo.append(a[1])
                s = top + "{\n" + "\n".join(inner) + "\n" + s[open_ + 1:]
            body_at = s.index("{") if kind == "body" and "{" in s else 0

            def call(f, a):
                i = next(iter(taking[f]))
                t = own.get(a[i]) or fields.get(a[i], ("sampler2D",))[0]
                return named(f, i, t) + "(" + ", ".join(x + "_" if k in taking[f] else x for k, x in enumerate(a)) + ")"
            for f in taking:
                s = s[:body_at] + calls(s[body_at:], f, lambda a, f=f: call(f, a))
            for n in TEXEL_BUFFER.keys() | {"DecalReach", "PermDecalTable"}:
                q = next((q for q in st.resources if q["name"] == n and q["to"] == "texels"), None)
                if q:
                    word = q["type"].startswith("u")
                    s = re.sub(rf"\btextureSize\s*\(\s*{n}\s*\)", f"int({n}.length())", s)
                    while re.search(rf"\btexelFetch\s*\(\s*{n}\b", s):
                        i = re.search(rf"\btexelFetch\s*\(\s*{n}\b", s)
                        a, end = arguments(s, s.index("(", i.start()))
                        s = s[:i.start()] + (f"uvec4({n}[{a[1].strip()}], 0u, 0u, 1u)" if word else f"{n}[{a[1].strip()}]") + s[end + 1:]
            for n in ("LightClusters", "LightClustersRight"):
                if (e, n) in reads:
                    s = calls(s, "imageLoad", lambda a, n=n: f"texelFetch({n}, {a[1]}, 0)" if a[0] == n else None)
                    s = calls(s, "imageSize", lambda a, n=n: f"textureSize({n}, 0)" if a[0] == n else None)
            code.append(s + "".join(f"\n#undef {n}" for n in undo))
        text = "\n".join(code)
        if start:
            text = re.sub(r"(\bvoid\s+main\s*\(\s*(?:void)?\s*\)\s*\{)", lambda m: m[1] + start, text)
        text = re.sub(r"\bgl_LastFragDepthARM\b", "subpassLoad(QvrTileDepth).r", text)
        text = re.sub(r"\bgl_BaseInstance(ARB)?\s*\+\s*gl_InstanceID\b", "gl_InstanceIndex", text)
        text = re.sub(r"\bint\s*\(\s*gl_ViewID_OVR\s*\)", "QVR_VIEW", text)
        for a, b in (("gl_InstanceID", "QVR_INSTANCE"), ("gl_VertexID", "gl_VertexIndex"), ("gl_DrawIDARB", "gl_DrawID"), ("gl_BaseInstanceARB", "gl_BaseInstance"), ("gl_ViewID_OVR", "uint(QVR_VIEW)"),
                     ("gl_FragCoord", "QVR_FRAGCOORD"), ("dFdy", "QVR_DFDY"), ("mediump", "QVR_MP"), ("lowp", "QVR_MP")):
            text = re.sub(rf"\b{a}\b", b, text)
        text = re.sub(PLAIN_QUALIFIERS, "", text)
        text = re.sub(r"\bgl_DepthRange\s*\.\s*near\b", "QvrDepthRange.x", text)
        text = re.sub(r"\bgl_DepthRange\s*\.\s*diff\b", "QvrDepthRange.y", text)
        text = re.sub(r"\bgl_DepthRange\s*\.\s*far\b", "(QvrDepthRange.x + QvrDepthRange.y)", text)
        text = re.sub(r"\bgl_ClipDistance\s*\[\s*(\d+)\s*\]\s*=\s*([^;]+);", r"QVR_CLIP(\1, (\2));", text)
        if "QvrTile" in text and "QVR_TILE_READS" not in defines:
            defines.append("QVR_TILE_READS")
        out[e] = "\n".join(head + [text]).replace("QvrDepthRange", "DepthRange") + "\n"
    return out, defines, issues + [f"{e}: {i}" for e, st in stages.items() for i in st.issues if "framebuffer fetch" not in i and "QVR" not in i]


def write_prelude(progs, pp, folder):
    """A folder that pack.py takes: prelude.glsl, the texts, programs.txt. Returns the number of programs with issues."""
    os.makedirs(os.path.join(folder, "t"), exist_ok=True)
    here = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", "Quake", "shaders", "prelude.glsl")
    with open(here, encoding="utf-8") as f:
        prelude = f.read()

    def put(path, text):
        with open(os.path.join(folder, path), "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
    put("prelude.glsl", prelude)
    lines, bad, stages = [], 0, set()
    for i, p in enumerate(progs, 1):
        texts, defines, issues = to_prelude({e: pp[f] for e, f in p["files"].items()})
        bad += bool(issues)
        for x in issues[:3]:
            print(f"  {p['name'][:80]}: {x[:160]}")
        files = {}
        for e, t in texts.items():
            key = hashlib.sha1((e + t).encode()).hexdigest()[:12]
            files[e] = f"t/{key}.{e}"
            if files[e] not in stages:
                stages.add(files[e])
                put(files[e], t)
        name = re.sub(r"[^a-z0-9]+", "_", p["name"].split("|")[0].lower()).strip("_")
        lines.append(f"program {name}_{i} " + " ".join(f"{s}={files[e]}" for s, e in (("vs", "vert"), ("fs", "frag"), ("cs", "comp")) if e in files) + f"   # {p['name']}")
        lines += [f"    define {d}" for d in defines]
        if re.search(r"\bgl_(ViewportIndex|Layer)\s*=", texts.get("vert", "")):
            lines.append("    only pc")
    put("programs.txt", "\n".join(lines) + "\n")
    print(f"{len(progs)} programs, {len(stages)} different texts in the prelude's form, {bad} programs with notes")
    return bad


class Tools:
    def __init__(self, sdk):
        x = ".exe" if os.name == "nt" else ""
        b = os.path.join(sdk, "Bin" if os.path.isdir(os.path.join(sdk, "Bin")) else "bin")
        self.glslang, self.val, self.opt = (os.path.join(b, n + x) for n in ("glslang", "spirv-val", "spirv-opt"))

    def run(self, *a):
        r = subprocess.run(a, capture_output=True, text=True, errors="replace")
        return r.returncode, r.stdout + r.stderr


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--programs", help="corpus.json: {'programs': [{'name', 'stages': {ext: id}}]}")
    ap.add_argument("--stages", help="the folder of <id>.<ext>")
    ap.add_argument("--files", nargs="+", help="one program's stage files")
    ap.add_argument("--out", required=True)
    ap.add_argument("--sdk", default=os.environ.get("VULKAN_SDK", ""))
    ap.add_argument("--target", default="vulkan1.1")
    ap.add_argument("--push-limit", type=int, default=128)
    ap.add_argument("--nonuniform", action="store_true", help="index the texture table with nonuniformEXT (a runtime array; descriptor indexing)")
    ap.add_argument("--zero-base", action="store_true", help="gl_InstanceID -> gl_InstanceIndex (right only where every draw's firstInstance is 0)")
    ap.add_argument("--spirv-val", action="store_true")
    ap.add_argument("--opt", action="store_true", help="also spirv-opt -O (<key>.<ext>.opt.spv)")
    ap.add_argument("--no-compile", action="store_true", help="the GLSL and the report only")
    ap.add_argument("--prelude", action="store_true", help="write a folder of texts and a programs.txt for pack.py; compiles nothing")
    ap.add_argument("-j", type=int, default=8)
    opts = ap.parse_args()
    tools = Tools(opts.sdk)
    os.makedirs(opts.out, exist_ok=True)
    os.makedirs(os.path.join(opts.out, "pp"), exist_ok=True)
    if opts.files:
        progs = [dict(name=os.path.basename(opts.files[0]), files={f.rsplit(".", 1)[1]: f for f in opts.files})]
    else:
        progs, seen = [], set()
        for p in json.load(open(opts.programs))["programs"]:
            key = tuple(sorted(p["stages"].items()))
            if key not in seen:
                seen.add(key)
                progs.append(dict(name=p["name"], files={e: f"{opts.stages}/{h}.{e}" for e, h in p["stages"].items()}))
    pool = concurrent.futures.ThreadPoolExecutor(opts.j)

    def preprocess(path):
        ext = path.rsplit(".", 1)[1]
        dst = os.path.join(opts.out, "pp", os.path.basename(path))
        if not os.path.exists(dst):
            r = subprocess.run([tools.glslang, "-E", "-S", ext, path], capture_output=True, text=True, errors="replace")
            if r.returncode:
                raise RuntimeError(f"-E {path}: {r.stderr[:300]}")
            open(dst, "w", encoding="utf-8", newline="\n").write(re.sub(r"\n\s*\n+", "\n", r.stdout))
        return path, open(dst, encoding="utf-8").read()

    pp = dict(pool.map(preprocess, sorted({f for p in progs for f in p["files"].values()})))
    if opts.prelude:
        return 1 if write_prelude(progs, pp, opts.out) else 0
    texts, jobs = {}, {}
    for p in progs:
        out, refl, issues = transform({e: pp[f] for e, f in p["files"].items()}, opts)
        p.update(reflection=refl, issues=issues, stages={})
        for e, t in out.items():
            key = hashlib.sha1((e + t).encode()).hexdigest()[:12]
            p["stages"][e] = key
            jobs[(key, e)] = t

    def build(item):
        (key, e), t = item
        base = os.path.join(opts.out, f"{key}.{e}")
        open(base, "w", encoding="utf-8", newline="\n").write(t)
        r = dict(ok=False, error="", bytes=0)
        if opts.no_compile:
            r["ok"] = True  # (not judged: the summary says so)
            return (key, e), r
        rc, o = tools.run(tools.glslang, "-V", "--target-env", opts.target, "-S", e, "-o", base + ".spv", base)
        if rc:
            r["error"] = "\n".join(x for x in o.splitlines() if "ERROR" in x)[:1500]
            return (key, e), r
        r.update(ok=True, bytes=os.path.getsize(base + ".spv"))
        if opts.spirv_val:
            rc, o = tools.run(tools.val, "--target-env", opts.target, base + ".spv")
            r["val"] = "" if rc == 0 else o[:600]
        if opts.opt:
            rc, o = tools.run(tools.opt, "-O", "--target-env=" + opts.target, base + ".spv", "-o", base + ".opt.spv")
            r["opt_bytes"] = os.path.getsize(base + ".opt.spv") if rc == 0 else 0
        return (key, e), r

    built = dict(pool.map(build, jobs.items()))
    report = dict(programs=[dict(name=p["name"], stages=p["stages"], source={e: os.path.basename(f) for e, f in p["files"].items()}, reflection=p["reflection"], issues=p["issues"]) for p in progs],
                  stages={f"{k}.{e}": r for (k, e), r in built.items()})
    json.dump(report, open(os.path.join(opts.out, "report.json"), "w"), indent=0)
    ok = sum(r["ok"] for r in built.values())
    bad = [k for k, r in built.items() if not r["ok"] or r.get("val")]
    good = sum(all(built[(k, e)]["ok"] and not built[(k, e)].get("val") for e, k in p["stages"].items()) for p in progs)
    noted = sum(bool(p["issues"]) for p in progs)
    if opts.no_compile:
        print(f"{len(progs)} programs, {len(built)} distinct stages written, nothing compiled (--no-compile); {noted} programs with notes")
    else:
        valid = f"{sum(1 for r in built.values() if r['ok'] and not r.get('val'))} also valid" if opts.spirv_val else "not validated (no --spirv-val)"
        print(f"{len(progs)} programs, {len(built)} distinct stages: {ok} compiled, {valid}; {good} programs whole; {noted} programs with notes")
    errs = collections.Counter()
    eg = {}
    for k in bad:
        r = built[k]
        first = re.sub(r"ERROR: \S*?:\d+: ", "", (r["error"] or r.get("val", "")).splitlines()[0]) if (r["error"] or r.get("val")) else "?"
        errs[first[:170]] += 1
        eg.setdefault(first[:170], f"{k[0]}.{k[1]}")
    for m, n in errs.most_common(25):
        print(f"  {n:5d}  {m}   [{eg[m]}]")
    notes = collections.Counter(re.sub(r"\d+", "N", i) for p in progs for i in p["issues"])
    for m, n in notes.most_common(20):
        print(f"  note {n:5d}  {m[:170]}")
    return 0 if not bad else 1


if __name__ == "__main__":
    sys.exit(main())
