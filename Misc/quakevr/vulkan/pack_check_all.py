#!/usr/bin/env python3
"""pack_check_all.py -- compare the live list with the OpenGL inventory and test conversion of that inventory.

The programs: the dump's (corpus.json and corpus/: what the running game handed to the driver, MAP_SHADERS.md) and those that no run
made, put together here from that time's C sources. glsl_to_vk.py --prelude turns them into texts for pack.py.
"""
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", "..", ".."))
sys.path[:0] = [HERE]
import pack  # noqa: E402
import shader_move  # noqa: E402

WITH_TEXTS = "3c7b4a4229"  # a commit that has them: later ones have empty strings (shader_move.py --empty)


def read(*path):
    with open(os.path.join(REPO, *path), encoding="utf-8", errors="replace") as f:
        return f.read()


def not_dumped(corpus, texts, out):
    """[(name, {ext: text})] of the programs that no dump has (MAP_SHADERS.md, "In no dump")."""
    made, seen = [], set()

    def add(name, stages):
        key = tuple(sorted(stages.items()))
        if key not in seen:
            seen.add(key)
            made.append((name, stages))
    # The multiview twin of a text: what GL_ShaderHeader puts there for one.
    twin = {"frag": "#extension GL_OVR_multiview2 : require\n#define QVR_MULTIVIEW 1\n#define QVR_VIEW int(gl_ViewID_OVR)\n",
            "vert": "#extension GL_OVR_multiview2 : require\nlayout(num_views = 2) in;\n#define QVR_MULTIVIEW 1\n#define QVR_VIEW int(gl_ViewID_OVR)\n"}
    have = {(p["name"].split("|")[0].strip(), p["set"][:2], p["mv"]) for p in corpus["programs"]}
    for p in corpus["programs"]:
        family = p["name"].split("|")[0].strip()
        t = {e: texts(i, e) for e, i in p["stages"].items()}

        def after_header(more):
            return {e: re.sub(r"(#define QVR_MP[^\n]*\n)", lambda m, e=e: m[1] + (more[e] if isinstance(more, dict) else more), x, count=1) for e, x in t.items()}
        if family == "alias opaque" or (family == "alias plain" and p["set"].startswith("pc")):
            add(p["name"].replace(family, "alias min"), after_header("#define QVR_PROBE_AMIN 1\n"))
        if family == "ambient sun volume":
            add("ambient sun volume fetch|SUNVOL_FETCH", after_header("#define SUNVOL_FETCH 1\n"))
        # (The unlit world is the Quest's form; the models' are the PC's here.)
        if not p["mv"] and p["set"].startswith("es" if "unlit" in family else "pc") and family in ("alias gore", "alias skin", "alias lean", "world unlit decal retro") and (family, p["set"][:2], True) not in have:
            add(p["name"] + " (multiview)", after_header(twin))
    full = next(p for p in corpus["programs"] if p["name"] == "vr flat look")["stages"]["vert"]
    c = shader_move.Mover(shader_move.Sources(REPO, WITH_TEXTS), shader_move.read_table(read(*shader_move.TABLE.split("/"))))
    add("in-tile grade", {"vert": texts(full, "vert"), "frag": c.value("Quake/vr/iw/gl_shaders_reload.c", "VR_InTileFragmentGLSL()")})
    add("dlss depth copy", {"comp": c.value("Quake/vr/vr_dlss.cpp", "depthCopyCs")})
    add("depth readback", {"vert": c.value("Quake/vr/vr_glutil.cpp", "depthBitsVs"), "frag": c.value("Quake/vr/vr_glutil.cpp", "depthBitsFs")})
    pair = {e: "#version 430\n" + c.value("Quake/thirdparty/imgui/imgui_impl_opengl3.cpp", f"{n}_shader_glsl_410_core") for e, n in (("vert", "vertex"), ("frag", "fragment"))}
    pair["vert"] = pair["vert"].replace("uniform mat4 ProjMtx", "layout(location = 0) uniform mat4 ProjMtx")
    pair["frag"] = pair["frag"].replace("uniform sampler2D Texture", "layout(binding = 0) uniform sampler2D Texture")
    add("imgui", pair)
    return made


def load(dump):
    if not dump or not os.path.isfile(os.path.join(dump, "corpus.json")):
        raise SystemExit("pack_check.py list, all: --dump <the folder with corpus.json and corpus/>")
    with open(os.path.join(dump, "corpus.json"), encoding="utf-8") as f:
        corpus = json.load(f)

    def texts(i, e):
        with open(os.path.join(dump, "corpus", f"{i}.{e}"), encoding="utf-8") as f:
            return f.read()
    return corpus, texts


# These have no GL inventory entry. The remarks on hidden_area and picture describe their use.
VULKAN_ONLY = {"hidden_area", "picture", "rain_splash", "envmap_average", "frame_generation_present", "board_mip", "vr_bezel", "vr_lines",
               "shadow_fence", "gaze_rates"}

# GL names in the list but absent from this corpus, including the lazy GL_WorldDecalRetroProgram(..., pdo=true).
NOT_DUMPED = {"alias min", "ambient sun volume fetch", "vr in-tile grade", "vr dlss depth copy", "readback depth bits", "imgui",
              "world pdo decal retro"}


def check_list(dump, say):
    """Check all active declarations, then compare the GL families and their defines with the dump."""
    print("list")
    corpus, texts = load(dump)
    path = "Quake/shaders/programs.txt"
    lines = read(path).splitlines()
    lst = pack.List(os.path.join(REPO, path), path)
    variants = {p.name: list(lst.variants(p)) for p in lst.programs}
    say(not lst.errors, f"{path}: {len(lst.programs)} programs, {sum(map(len, variants.values()))} with their axes"
        + "".join("\n        " + e for e in lst.errors[:10]))
    from pack_check import headers_dir
    with open(os.path.join(headers_dir(), "qvk.h"), encoding="utf-8") as f:
        clash = pack.name_clashes(lst, path, f.read())
    say(not clash, "no name of them is one of qvk.h's" + "".join("\n        " + e for e in clash))
    families, missing = {}, []
    for p in lst.programs:
        if p.name.startswith(("forms_", "test_")) or p.name in VULKAN_ONLY:
            continue
        label = lines[p.line - 1].partition("#")[2].strip()
        if not label:
            missing.append(f"{path}:{p.line}: {p.name}")
            continue
        # Some particle names contain commas of their own.
        for name in re.split(r",\s*(?=vr )", label):
            families.setdefault(name, []).append(p)
    say(not missing, "GL family labels on all other programs" + "".join("\n        missing: " + m for m in missing))
    # What each program of the dump is made with: the defines in its name, a module's own at the head of its text. The settings aside.
    named = {d for p in lst.programs for d in [x[0] for x in p.defines] + [a.name for a in p.axes]}
    tokens = {t.split()[0] for p in corpus["programs"] for t in p["name"].partition("|")[2].split(";") if t.strip()}
    cut = {t for t in tokens if any(o != t and o.startswith(t) for o in tokens)}  # the long names' ends are cut off in the dump
    dumped = {}
    for p in corpus["programs"]:
        family, _, defines = p["name"].partition("|")
        family, tokens = family.strip(), [d.split() for d in defines.split(";") if d.strip()]
        if tokens and tokens[-1][0] in cut:
            tokens = tokens[:-1]
        if family.startswith("vr "):
            for e, i in p["stages"].items():
                for line in re.sub(r"#ifndef (\w+)\n#define \1 .*\n#endif", "", texts(i, e)).splitlines():  # (a default of the text's own)
                    if line.strip() and not line.startswith(("#", "//", "precision")):
                        break
                    if line.startswith("#define") and line.split()[1] in named:
                        tokens.append(line.split()[1:])
        else:
            named |= {t[0] for t in tokens if "LITE" not in t[0] and "APLAIN" not in t[0]}
        dumped.setdefault(family, set()).add(frozenset((t[0], t[1] if len(t) > 1 else "1") for t in tokens if t[0] in named))
    say(set(dumped) - set(families) == set(), f"all {len(dumped)} names of the dump's programs are in it" + "".join("\n        not there: " + f for f in sorted(set(dumped) - set(families))))
    say(set(families) - set(dumped) == NOT_DUMPED, "and these, which no dump has: " + ", ".join(sorted(set(families) - set(dumped))))
    wrong, right = [], 0
    spoken = {n for m in dumped.values() for d in m for n, _ in d}  # e.g. PARTICLE_FORM is in no dumped name
    # GL_WorldDecalRetroProgram in vr/iw/gl_shaders_programs.c made this family lazily, so check its three forms from source.
    expected = dict(dumped)
    expected["world pdo decal retro"] = {frozenset({("OIT", "0"), ("DITHER", str(d)), ("MODE", "0"), ("PDO", "1")}) for d in range(3)}
    for family, made in expected.items():
        have = []
        programs = families.get(family, [])
        for p in programs:
            for _, chosen, _ in variants[p.name]:
                have.append(dict(pack.defines_of(p, chosen), **{a.name: str(chosen[a.name]) for a in p.axes}))
        if family == "clear indirect draw params":
            # r_world.c passes LitCmds at dispatch time now. The cull/mark shader still needs both modes.
            modes = {frozenset(), frozenset({("QVR_LITSPLIT", "1")})}
            shared = (len(programs) == 1 and programs[0].name == "clear_indirect" and programs[0].only is None
                      and programs[0].files == {"cs": "world/clear_indirect.comp"} and have == [{}])
            say(made == modes and shared, "both GL clear modes map to one shared clear_indirect dispatch"
                + ("" if made == modes and shared else f" (GL {made}, Vulkan {programs})"))
            continue
        for want in made:
            if any({(k, v) for k, v in h.items() if k in spoken} == set(want) for h in have):
                right += 1
            else:
                wrong.append(f"{family}: " + "; ".join(" ".join(x) for x in sorted(want)))
    say(not wrong, f"{right} matching define sets from the dump and the lazy PDO decal forms" + "".join("\n        not there: " + w for w in wrong[:20]))


def check(out, dump, jobs, say, build, read_report, read_back):
    print("all")
    corpus, texts = load(dump)
    stages = os.path.join(out, "all_stages")
    os.makedirs(stages, exist_ok=True)
    distinct = {}
    for p in corpus["programs"]:
        distinct.setdefault(tuple(sorted(p["stages"].items())), p)
    say(len(distinct) == 1325, f"the dump has {len(distinct)} different programs")
    programs = [dict(name=p["name"], stages=p["stages"]) for p in distinct.values()]
    for e, i in {(e, i) for p in programs for e, i in p["stages"].items()}:
        with open(os.path.join(stages, f"{i}.{e}"), "w", encoding="utf-8", newline="\n") as f:
            f.write(texts(i, e))
    extra = not_dumped(corpus, texts, out)
    kinds = {}
    for n, (name, parts) in enumerate(extra):
        kinds.setdefault(name.split("|")[0].strip() + (" (multiview)" if "(multiview)" in name else ""), []).append(name)
        for e, t in parts.items():
            with open(os.path.join(stages, f"extra{n}.{e}"), "w", encoding="utf-8", newline="\n") as f:
                f.write(t)
        programs.append(dict(name=name, stages={e: f"extra{n}" for e in parts}))
    print(f"  {len(extra)} programs that no dump has: " + ", ".join(f"{k} {len(v)}" for k, v in kinds.items()))
    want = {"alias min", "ambient sun volume fetch", "alias gore (multiview)", "alias skin (multiview)", "alias lean (multiview)", "world unlit decal retro (multiview)", "in-tile grade", "dlss depth copy", "depth readback", "imgui"}
    say(want == set(kinds), "all ten kinds of them" + ("" if want == set(kinds) else f": {want ^ set(kinds)}"))
    with open(os.path.join(out, "all.json"), "w", encoding="utf-8") as f:
        json.dump(dict(programs=programs, stages=[]), f)
    shaders = os.path.join(out, "all_shaders")
    sdk = os.path.dirname(os.path.dirname(pack.find_sdk()["glslc"]))
    r = subprocess.run([sys.executable, os.path.join(HERE, "glsl_to_vk.py"), "--programs", os.path.join(out, "all.json"), "--stages", stages, "--out", shaders, "--sdk", sdk, "--prelude", "-j", str(jobs)],
                       capture_output=True, text=True, errors="replace")
    said = (r.stdout + r.stderr).strip().splitlines()
    say(r.returncode == 0, "glsl_to_vk.py --prelude: " + (said[-1] if said else "?"))
    if r.returncode:
        print("\n".join(said[:20]))
        return
    with open(os.path.join(shaders, "programs.txt"), encoding="utf-8") as f:
        lines = f.read().splitlines()
    tile = [a for a, b in zip(lines, lines[1:]) if "QVR_TILE_READS" in b]
    say(any("sun volume fetch" in x for x in tile) and any("in-tile grade" in x for x in tile), f"{len(tile)} of them read their own tile, the sun volume's fetch form and the in-tile grade among them")
    count, layered = int(re.match(r"(\d+)", said[-1])[1]), sum(x.strip() == "only pc" for x in lines)
    say(count == len(programs) and layered > 0, f"{layered} of the {count} write a viewport index in the vertex stage: `only pc`")
    for platform in pack.PLATFORMS:
        folder = os.path.join(out, "all_" + platform)
        code, said, err = build(folder, platform, "--jobs", str(jobs), "--force", "--converted", shaders=shaders)
        say(code == 0, f"{platform}: " + (said.strip() or "\n".join(err.splitlines()[:20])))
        if code:
            continue
        report = read_report(folder)
        want = count - (layered if platform == "quest" else 0)
        say(len(report["programs"]) == want, f"{platform}: {len(report['programs'])} programs in the pack, of {want}")
        say({v for p in report["programs"].values() for v in p["versions"]} == {"1.3"}, f"{platform}: SPIR-V 1.3"
            + ", its capabilities: " + " ".join(map(str, sorted({c for p in report["programs"].values() for c in p["capabilities"]}))))
        fields = [f for p in report["programs"].values() for f in p["fields"]]
        used = [f for f in fields if f["kind"] != pack.UNUSED]
        say(all((f["kind"] == pack.UNUSED) == (f["stages"] == 0) for f in fields), f"{platform}: {len(used)} texture fields with a kind and a number type, {len(fields) - len(used)} that no stage samples")
        read_back(f"{platform}, all programs", folder)
    from pack_check import cc, includes
    path = os.path.join(out, "all_use.c")
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write('#include "qvk_programs.h"\n')
    code, said = cc(["-std=c11", "-Werror", "-fsyntax-only", *includes(os.path.join(out, "all_pc")), path])
    say(code == 0, "qvk_programs.h of all of them as C11: every offset as the shaders have it" + (":\n" + said[:1500] if code else ""))
