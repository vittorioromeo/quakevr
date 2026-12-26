#!/usr/bin/env python3
"""world_buffers.py [maps] [grow] [changes] [cpu] [--tree vkd0] [--ref vkref] [--forms pc,quest] [--no-validation] [--jobs 2]

The brush models' buffers and the lightmap pages (r_brush.c, vr/iw/r_brush_runtime.c) as the reference tree makes them on OpenGL,
byte for byte (vr_dump on both sides). The first three without a name. Prints PASS and FAIL lines, the last one the numbers of both.

  maps     five maps at their load: e1m1, e4m7 (id's biggest), vrstart (BSP2), ad_sepulcher (the most commands of any map
           installed) and qvr_many, made here from vrtesthall: its world's faces as brush models over and over, more than 4096
           commands of the map's own
  grow     e1m1, a rocket's crater in its wall, the room for brushes doubled in place twice, more craters in the frame of the
           second growth; the 300 frames after it, of flickering lights and of walls whose new light fades in: the port's pages against
           the CPU's copies at 60 of them (vr_lightmap_check), against the reference's at 11 (a fade's step comes when a worker is
           done, on either side: a page with a fade under way in one of them is counted, not failed), then 300 after
           another load, the view on, for the styles' levels (vr_lightstyle_rate: they weigh the pages in the shader, no texel changes)
  changes  (the port alone) five map changes and back: every object there again, and the memory
  cpu      (only by name; no validation) four pairs of runs of 12 craters and their fading light, one side after the other: the main
           thread's ms in the steps that write buffers and pages, and in three that call no graphics at all (vr_geomod_perf): those say
           whether both sides had the same CPU. With the mock headset: Windows puts a hidden flat window on the slow cores
           (fullSpeedInBackground). Rough on a busy PC: numbers, no verdict

forms: pc: the port against the reference as they start; quest: -vkmobile against -glescompat (the split world, the still brush
models, the vertex commands). The port runs under the validation layer; 0 errors only counts where it was on.
What a growth leaves unwritten (a slot that no brush has had) is anything in both: those words are counted, not compared."""
import argparse
import collections
import concurrent.futures
import os
import re
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, HERE + "/probe"]
import golden  # noqa: E402
from build_probe import SDK  # noqa: E402

BUFFERS = ("brushverts", "bmodel_indices", "bmodel_indirect_cmds", "bmodel_surfs", "bmodel_marksurfs")
PAGES = ("lightmap", "luxmap")
UNWRITTEN = b"\xcd\xcd\xcd\xcd"  # (qvk_buffer_grow, a developer build)
FORMS = {"pc": ("", {}, ""), "quest": ("-vkmobile", {"QVR_GLES_COMPAT": "1", "QVR_GLES_CLIP_CONTROL": "1"}, "-vkmobile")}
START = "sv_random_seed 1;vr_particle_seed 1;r_norefresh 1;"  # (no view drawn: the reference's cull writes into these buffers)
MANY = "qvr_many"
passed = failed = 0


def check(good, text):
    global passed, failed
    passed, failed = passed + bool(good), failed + (not good)
    print(("PASS " if good else "FAIL ") + text, flush=True)
    return good


def make_many(source, target):
    """A map with over 4096 draw commands: `source` with its world's faces as a brush model of their own, many times."""
    data = open(source, "rb").read()
    lumps = [list(struct.unpack_from("<ii", data, 4 + 8 * i)) for i in range(15)]
    faces, texinfo = lumps[7], lumps[6]
    big = data[:4] != b"\x1d\0\0\0"
    models = data[lumps[14][0]:lumps[14][0] + lumps[14][1]]
    first, count = struct.unpack_from("<ii", models, 56)
    size, at, kind = (28, 16, "<i") if big else (20, 10, "<h")
    used = {struct.unpack_from("<i", data, texinfo[0] + 40 * struct.unpack_from(kind, data, faces[0] + size * f + at)[0] + 32)[0]
            for f in range(first, first + count)}
    # (the first brush model's tree: with the world's own vr_geomod.cpp's classifyWorld takes these for its neighbours and crashes)
    more = (models[64:120] + models[56:64]) * (5000 // len(used) + 1)
    lumps[14] = [len(data), len(models) + len(more)]
    head = data[:4] + b"".join(struct.pack("<ii", *l) for l in lumps)
    os.makedirs(os.path.dirname(target), exist_ok=True)
    with open(target, "wb") as f:
        f.write(head + data[len(head):] + models + more)
    return len(more) // 64 * len(used)


class Side:
    def __init__(self, args, form, ref, lane):
        self.args, self.form, self.ref, self.lane = args, form, ref, lane
        self.tree = args.ref if ref else args.tree
        self.out = "%s/%s_%s" % (args.out, "ref" if ref else "vk", form)
        self.base = "%s/bases/%s/qbase.lane%d" % (golden.KIT, self.tree, lane)

    def dump(self, tag, names):
        kinds = [("buffer" if n not in PAGES else "image", n) for n in names]
        return ";".join("vr_dump %s %s 0 %s/%s_%s.bin" % (k, n, self.out, tag, n) for k, n in kinds)

    def run(self, name, script, games="-game hipnotic -game rogue -game quakevr", extra="", timeout=300, layer=True):
        """The console's text."""
        os.makedirs(self.out, exist_ok=True)
        golden.prepare_lane(self.tree, "qbase", self.lane)
        if MANY in script:  # (the lane's id1 is a folder of its own)
            make_many("%s/%s/quakevr/maps/vrtesthall.bsp" % (golden.AGENTS, self.tree), "%s/id1/maps/%s.bsp" % (self.base, MANY))
        mobile, gles, _ = FORMS[self.form]
        env = {k: v for k, v in os.environ.items() if not k.startswith("VK_")}
        env.update(SLOTS=os.environ.get("SLOTS", "6"), QVR_LANE=str(self.lane))
        if self.ref:
            env.update(gles)
        else:
            extra += " " + mobile
            if layer and not self.args.no_validation:
                env.update(VK_LOADER_LAYERS_DISABLE="~implicit~", VK_INSTANCE_LAYERS="VK_LAYER_KHRONOS_validation", VK_LAYER_VALIDATE_SYNC="1",
                           VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC="1", VK_ADD_LAYER_PATH=str((SDK / "Bin").resolve()))
                extra += " -vkdebug"
        cmd = [golden.BASH, golden.KIT + "/run.sh", self.tree, "-NoDraw", "-Games", games, "-Script", START + script + ";echo WORLD_BUFFERS_DONE;toggleconsole;quit",
               "-Timeout", str(timeout), "-Filter", "WORLD_BUFFERS|ENGINE"] + (["-ExtraArgs", extra.strip()] if extra.strip() else [])
        p = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
        with open(self.base + "/qconsole.log", encoding="utf-8", errors="replace") as f:
            console = f.read()
        with open("%s/%s.log" % (self.out, name), "w", encoding="utf-8") as f:
            f.write(p.stdout + p.stderr + "\n---- the console\n" + console)
        who = "%s %s, %s" % (self.form, "the reference" if self.ref else "the port", name)
        check("\nWORLD_BUFFERS_DONE" in console and "Couldn't spawn" not in console and "vr_dump: FAIL" not in console.replace("vr_dump: FAIL no image \"luxmap\"", ""), who + ": ran to its end, every dump written")
        if not self.ref and layer and not self.args.no_validation:
            on = re.search(r"^VK_DEVICE: .*validation on", console, re.M)
            said = re.findall(r"^vk validation: \d+ errors.*$", console, re.M)
            check(on and said and said[-1].startswith("vk validation: 0 errors") and not re.search(r"^vk error", console, re.M), who + ": %s, %s" %
                  ("validation on" if on else "NO VALIDATION", said[-1] if said else "no verdict"))
        return console


def compare(sides, tag, names, grown=False):
    """The files of both sides: equal but for the words that a growth left unwritten."""
    said, good = [], True
    for name in names:
        a, b = [], []
        for side, to in zip(sides, (a, b)):
            path = "%s/%s_%s.bin" % (side.out, tag, name)
            if os.path.isfile(path) and os.path.getmtime(path) >= side.started:
                to.append(open(path, "rb").read())
        if not a and not b and name == "luxmap":
            continue
        if not a or not b:
            good = False
            said.append("%s: only %s has it" % (name, "the port" if a else "the reference" if b else "neither"))
            continue
        a, b = a[0], b[0]
        if a == b:
            said.append("%s %d" % (name, len(a)))
            continue
        import numpy
        words = [numpy.frombuffer(x[:len(x) // 4 * 4], "<u4") for x in (a, b)]
        if len(a) != len(b):
            good = False
            said.append("%s: %d bytes, the reference's %d" % (name, len(a), len(b)))
            continue
        other = numpy.flatnonzero(words[0] != words[1])
        real = other[words[0][other] != struct.unpack("<I", UNWRITTEN)[0]] if grown else other
        good = good and not len(real)
        said.append("%s %d%s" % (name, len(a), ", %d words OTHER, the first at %d (%08x, the reference's %08x)" % (
            len(real), real[0] * 4, words[0][real[0]], words[1][real[0]]) if len(real) else ", but %d words nobody wrote" % len(other)))
    return check(good, "%s %s: the reference's bytes: %s" % (sides[0].form, tag, "; ".join(said)))


def names_of(form):
    return BUFFERS + (("bmodel_vertex_commands",) if form == "quest" else ()) + PAGES


def both(args, form, lane, name, script, **more):
    import time
    sides = [Side(args, form, False, lane), Side(args, form, True, lane)]
    for s in sides:
        s.started = time.time() - 2
    consoles = [s.run(name, script(s), **more) for s in sides]
    return sides, consoles


def commands_of(side, tag):
    return os.path.getsize("%s/%s_bmodel_indirect_cmds.bin" % (side.out, tag)) // 20


def maps(args, form, lane):
    names = names_of(form)

    def script(own):
        return lambda s: ";".join("map %s;wait30;%s" % (m, s.dump(m, names)) for m in own)
    for group, games in ((("e1m1", "e4m7", "vrstart", MANY), "-game hipnotic -game rogue -game quakevr"), (("ad_sepulcher",), "-game ad -game quakevr")):
        sides, _ = both(args, form, lane, "maps_" + group[0], script(group), games=games, timeout=400)
        for m in group:
            compare(sides, m, names)
        if MANY in group:
            n = commands_of(sides[0], MANY)
            more = n - commands_of(sides[0], "e1m1")  # (the rest are mostly the runtime brushes', as many in every map)
            check(more > 4096, "%s %s: %d commands, %d more than e1m1" % (form, MANY, n, more))


def grow(args, form, lane):
    names = names_of(form)
    test = "vr_geomodx_test "

    def script(s):
        every = ";".join(["wait5" if s.ref else "vr_lightmap_check;wait5"] * 6)
        frames = ";".join("%s;%s" % (s.dump("flicker%d" % (30 * k), PAGES), every) for k in range(11))
        return ("vr_geomod 1;vr_geomod_protect 0;map e1m1;wait15;god;notarget;impulse 9;" + test + "find;" + test + "blastat 0;" + test + "settle;developer 1;wait5;" +
                s.dump("crater", names) + ";vr_brush_grow;wait2;" + s.dump("grown", names) + ";" + test + "blastat 1;" + test + "settle;vr_brush_grow;" +
                test + "blastat 2;" + frames + ";" + test + "settle;wait60;" + s.dump("grown2", names) + ";r_norefresh 0;map e1m1;wait60;vr_lightstyle_rate 4;wait300")
    sides, consoles = both(args, form, lane, "grow", script, extra="-flatscreenmode", timeout=400)
    for tag, grown in (("crater", False), ("grown", True), ("grown2", True)):
        compare(sides, tag, names, grown)
    said = re.findall(r"^vr_lightmap_check: .*: (-?\d+) texels, (-?\d+) directions$", consoles[0], re.M)
    check(len(said) == 66 and set(said) == {("0", "0")}, "%s: the port's pages are their copies' in %d of 66 frames looked at" % (form, said.count(("0", "0"))))
    pages = [[[open("%s/flicker%d_%s.bin" % (s.out, 30 * k, n), "rb").read() for n in PAGES] for k in range(11)] for s in sides]
    same = [a == b for a, b in zip(*pages)]
    still = [all(p[k] == p[10] for p in pages) for k in range(11)]
    check(all(s for s, at_rest in zip(same, still) if at_rest) and still.count(True) >= 5 and all(a[1] == b[1] for a, b in zip(*pages)),
          "%s: the reference's pages in %d of 11 frames; a fade was under way in %d (%d of them the same all the same)" % (
              form, same.count(True), still.count(False), sum(s for s, at_rest in zip(same, still) if not at_rest)))
    for who, c in zip(("the port", "the reference"), consoles):
        check(len(re.findall(r"^brushes: grown in place", c, re.M)) >= 2 and not re.search(r"^brushes: rebuilt", c, re.M), "%s, %s: grown in place twice, nothing rebuilt" % (form, who))
    rates = [[re.sub(r"\|[^|]*s wall$", "", line) for line in re.findall(r"^LSRATE\|.*$", c, re.M)] for c in consoles]
    check(rates[0] and rates[0] == rates[1] and "LSRATE|done" in rates[0], "%s: %d lines of the lights' levels over 4 s, the reference's" % (form, len(rates[0])))
    lights = {p[0] for p in pages[0]}
    check(len(lights) > 1, "%s: the pages changed in these frames (%d different ones of 11)" % (form, len(lights)))


def changes(args, form, lane):
    side = Side(args, form, False, lane)
    order = ("e1m1", "e1m2", "e4m7", "vrstart", "e2m1", "e1m1")
    console = side.run("changes", ";".join("map %s;wait30;vr_dump memory;vr_dump list %s/list%d.txt" % (m, side.out, i) for i, m in enumerate(order)), timeout=400)
    memory = [tuple(map(int, m)) for m in re.findall(r"^vr_dump: memory: (\d+) pieces, (\d+) KB", console, re.M)]
    check(len(memory) == 6 and memory[0] == memory[5], "%s: pieces and KB of memory at %s" % (form, ", ".join("%s %d %d" % ((m,) + n) for m, n in zip(order, memory))))
    lists = [collections.Counter(line.rsplit("\t", 1)[0] for line in open("%s/list%d.txt" % (side.out, i), encoding="utf-8", errors="replace")) for i in (0, 5)]
    check(lists[0] == lists[1] and lists[0], "%s: %d images and buffers after five map changes, the same names and sizes%s" % (
        form, sum(lists[1].values()), "" if lists[0] == lists[1] else ": " + "; ".join(sorted(((lists[1] - lists[0]) + (lists[0] - lists[1])).keys())[:6]).replace("\t", " ")))


def cpu(args, form, lane):
    sides = [Side(args, form, False, lane), Side(args, form, True, lane)]
    test = "vr_geomodx_test "
    script = ("vr_geomod 1;vr_geomod_protect 0;map e1m1;wait60;god;notarget;impulse 9;" + test + "find;vr_geomod_perf reset;" +
              "".join("%sblastat %d;%ssettle;wait30;" % (test, i % 4, test) for i in range(12)) + "wait120;vr_geomod_perf sum d0")
    got = {}
    for turn in range(4):
        for i in ((0, 1) if turn % 2 == 0 else (1, 0)):
            console = sides[i].run("cpu%d" % turn, script, layer=False)
            for step, total, worst in re.findall(r" (upload|lightmap|relight|merge|cut|create) ([\d.]+)/([\d.]+)", "".join(re.findall(r"^carveperf_steps d0.*$", console, re.M))):
                got.setdefault(step, ([], []))[i].append((float(total), float(worst)))
    check(len(got) == 6 and all(len(s) == 4 for pair in got.values() for s in pair), "%s: the six steps timed in every run" % form)
    for step, pair in got.items():
        print("%s %s, ms a run (worst frame): the port %s; the reference %s" % ((form, step) + tuple(", ".join("%.2f (%.2f)" % n for n in s) for s in pair)))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("what", nargs="*", metavar="maps|grow|changes|cpu")
    p.add_argument("--tree", default=os.path.basename(os.path.dirname(os.path.dirname(os.path.dirname(HERE)))))
    p.add_argument("--ref", default="vkref")
    p.add_argument("--forms", default="pc,quest")
    p.add_argument("--no-validation", action="store_true")
    p.add_argument("--jobs", type=int, default=2)
    p.add_argument("--first-lane", type=int, default=61)
    p.add_argument("--out", default="")
    args = p.parse_args()
    args.out = (args.out or "F:/QVR-Work/vktrees/%s_out/world_buffers" % args.tree).replace("\\", "/")
    tasks = [(f, form) for f in (maps, grow, changes) if not args.what or f.__name__ in args.what for form in args.forms.split(",")]
    if "cpu" in args.what:  # (alone: nothing of ours beside what is timed)
        tasks, args.jobs = tasks + [(cpu, form) for form in args.forms.split(",")], 1
    if not tasks:
        p.error("nothing named: maps, grow, changes, cpu")
    with concurrent.futures.ThreadPoolExecutor(max(1, min(args.jobs, 2))) as pool:
        for r in [pool.submit(f, args, form, args.first_lane + i) for i, (f, form) in enumerate(tasks)]:
            r.result()
    print("world_buffers: %d passed, %d failed" % (passed, failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
