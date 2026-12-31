#!/usr/bin/env python3
"""pipelines_pack.py -- the game's shader programs as sets of two files for probe_pipelines.

  python pipelines_pack.py                             quest_pack and pc_pack: the packs that pack.py makes of this tree's shaders
  python pipelines_pack.py --packs quest=DIR,pc=DIR    the shaders.qvkpack in these folders instead, as <name>_pack

A program that reads which eye it draws is there twice, for one view and for both.

Output, in scratch/probe/build/<platform>/pipelines/shaders/: <set>.bin, all modules one after the other, and <set>.txt:

  set <name> <programs> <modules>
  program <index> <class> <blend> <depth> <samplerate> <views> <drawn> <push bytes> <name>
  stage <vert|frag|comp> <offset in .bin> <bytes>          the lines up to the next program are this one's
  binding <set> <binding> <type> <count>                   live in one of its stages (spirv_reflect.py)
  input <location> <scalar><components>                    vertex attributes
  output <location> <scalar><components>

The state is a plausible one, by the program's name: the game's own states aren't in the pack. The class says which pass
it draws in (docs/vr-port/vulkan/MAP_FRAME.md section 2); probe_pipelines knows the formats and samples of each.
"""
import argparse
import re
import struct
import subprocess
import sys
from pathlib import Path

import spirv_reflect
from build_probe import OUT, PLATFORMS, TREE

# (name, class, blend, depth): the first pattern that is found in "family|defines" wins. Depth: rw, r (tested only), - (none).
STATES = [
    (r"^oit resolve", "scene", "alpha", "r"),
    (r"^(alias depth layered|vr shadow depth|vr rope shadow|grass shadow)", "shadow", "none", "rw"),
    (r"^(world depth|alias depth|sky stencil)", "scene", "none", "rw"),
    (r"^(world|alias)\b.*MODE 2", "scene", "alpha", "r"),
    (r"^(world|alias)", "scene", "none", "rw"),
    (r"^(sky|grass(?! contact)|moss|vr mirror|vr bent mesh|vr triangles\|?$)", "scene", "none", "rw"),
    (r"^vr triangles' own motion", "motion", "none", "r"),
    (r"^vr envmap", "cube", "none", "rw"),
    (r"^vr bloom", "bloom", "none", "-"),
    (r"^vr scene distances", "distance", "none", "-"),
    (r"^(wound paint|vr permanent decals bake)", "bake", "alpha", "-"),
    (r"half size\)|^ambient sun volume(?! composite)|reverse order, opaque", "half", "alpha", "r"),
    (r"^(gui|viewblend|view warp|postprocess|vr flat|vr visor|vr upscale|vr fsr|vr taa apply|vr foveated debug|vr dynres)", "post", "alpha", "-"),
    (r"", "scene", "alpha", "r"),  # water, particles, sprites, beams, motes, rain, webs, text, haze, trails, ...
]


def state_of(name, outputs, views):
    group, blend, depth = next((g, b, d) for pattern, g, b, d in STATES if re.search(pattern, name))
    if [o[1:3] for o in outputs] == [("float", 4), ("float", 1)]:
        group, blend, depth = "oit", "oit", "r"
    return group, blend, depth


def pack(programs, code):
    """(text lines, binary); code: a stage's bytes by its name"""
    lines, blob, places, modules = [], bytearray(), {}, {}
    for index, p in enumerate(programs):
        stages = {}
        for e in ("vert", "frag", "comp"):
            if e in p["stages"]:
                name = f"{p['stages'][e]}.{e}"
                if name not in places:
                    data = code(name)
                    places[name] = (len(blob), len(data))
                    modules[name] = spirv_reflect.Module(data)
                    blob += data
                stages[e] = name
        bindings, types = {}, {}
        for name in stages.values():
            for group, binding, kind, count in modules[name].bindings():
                if types.setdefault((group, binding), kind) != kind:
                    raise ValueError(f"{p['name']}: set {group} binding {binding} is {types[(group, binding)]} and {kind}")
                bindings[(group, binding)] = max(count, bindings.get((group, binding), 0))
        outputs = modules[stages["frag"]].interface(spirv_reflect.OUTPUT) if "frag" in stages else []
        inputs = modules[stages["vert"]].interface(spirv_reflect.INPUT) if "vert" in stages else []
        group, blend, depth = ("compute", "none", "-") if "comp" in stages else state_of(p["name"], outputs, p["views"])
        rate = int("frag" in stages and 18 in modules[stages["frag"]].builtins(spirv_reflect.INPUT))  # (SampleId)
        push = max(modules[name].push_bytes() for name in stages.values())
        lines.append(f"program {index} {group} {blend} {depth} {rate} {p['views']} {int(p['drawn'])} {push} {p['name']}")
        lines += [f"stage {e} {places[name][0]} {places[name][1]}" for e, name in stages.items()]
        lines += [f"binding {s} {b} {types[(s, b)]} {count}" for (s, b), count in sorted(bindings.items())]
        lines += [f"input {location} {scalar}{size}" for location, scalar, size, _ in inputs]
        lines += [f"output {location} {scalar}{size}" for location, scalar, size, _ in outputs]
    return [f"{len(programs)} {len(places)}", *lines], bytes(blob)


def write(label, lines, blob):
    counts, *lines = lines
    text = "\n".join([f"set {label} {counts}", *lines]) + "\n"
    for platform in PLATFORMS:
        folder = OUT / "build" / platform / "pipelines" / "shaders"
        folder.mkdir(parents=True, exist_ok=True)
        (folder / f"{label}.txt").write_text(text, encoding="utf-8", newline="\n")
        (folder / f"{label}.bin").write_bytes(blob)
    print(f"{label}: {counts.split()[0]} programs, {counts.split()[1]} modules, {len(blob) / 1e6:.1f} MB")


def programs_of_pack(path, names):
    """A shaders.qvkpack's programs and {stage's name: bytes} (pack.py's write_pack says how it is written)."""
    data = path.read_bytes()
    if data[:4] != b"QVKP":
        raise ValueError(f"{path} is no pack")
    count, _, *parts = struct.unpack_from("<18I", data, 32)
    (programs_at, programs_size), _, _, (table_at, _), _, _, (strings_at, _), (code_at, _) = zip(parts[::2], parts[1::2])
    codes, out = {}, []

    def code(number):
        at, size = struct.unpack_from("<2I", data, table_at + 8 * number)
        return data[code_at + at:code_at + at + size]
    for i in range(count):
        at = programs_at + i * (programs_size // count)
        name, *stages = struct.unpack_from("<3I", data, at)
        name = data[strings_at + name:].split(b"\0", 1)[0].decode() if name else ""
        if not name or stages[0] == 0xFFFFFFFF:
            continue
        made = {}
        for number in stages:
            if number != 0xFFFFFFFF:
                module = spirv_reflect.Module(code(number))
                made[module.stage] = str(number)
                codes[f"{number}.{module.stage}"] = code(number)
        family, _, axes = name.partition(" ")
        said = names.get(family, family) + (" (half size)" if "PARTICLE_HALF=1" in axes else "") + "|" + axes.replace("=", " ")
        both = any(4440 in spirv_reflect.Module(codes[f"{n}.{e}"]).builtins(spirv_reflect.INPUT) for e, n in made.items())  # (ViewIndex)
        out += [{"name": said, "views": views, "drawn": True, "stages": made} for views in ((1, 2) if both else (1,))]
    return out, codes


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--packs", default="", help="<name>=<folder with a shaders.qvkpack>, comma separated (default: packs made here)")
    arguments = parser.parse_args()
    packs = dict(one.split("=", 1) for one in arguments.packs.split(",") if one)
    if not packs:
        packs = {platform: OUT / "build" / "packs" / platform for platform in ("quest", "pc")}
        for platform, folder in packs.items():
            subprocess.run([sys.executable, str(TREE / "Misc" / "quakevr" / "vulkan" / "pack.py"), "--platform", platform, "--out", str(folder)], check=True)
    text = (TREE / "Quake" / "shaders" / "programs.txt").read_text(encoding="utf-8")
    names = {m[1]: m[2].split(",")[0].strip() for m in re.finditer(r"^program (\w+)[^#\n]*#\s*([^\n]+)", text, re.M)}
    for name, folder in packs.items():
        programs, codes = programs_of_pack(Path(folder) / "shaders.qvkpack", names)
        write(f"{name}_pack", *pack(programs, codes.__getitem__))
    return 0


if __name__ == "__main__":
    sys.exit(main())
