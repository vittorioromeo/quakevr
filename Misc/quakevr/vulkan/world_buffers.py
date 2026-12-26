#!/usr/bin/env python3
"""world_buffers.py [maps] [grow] [late] [regions] [changes] [views] [clusters] [dlightmap] [cpu] [lightcost] [--tree vkd0] [--ref vkref] [--forms pc,quest] [--no-validation] [--jobs 2]

The brush models' buffers and the lightmap pages (r_brush.c, vr/iw/r_brush_runtime.c), the views' light grids (gl_rlight.c) and the
dynamic lightmap (vr/vr_dlightmap.cpp) as the reference tree makes them on OpenGL, byte for byte (vr_dump on both sides). All but cpu and lightcost without a name. Prints PASS and FAIL lines, the last one the numbers of both.

  maps     five maps at their load: e1m1, e4m7 (id's biggest), vrstart (BSP2), ad_sepulcher (the most commands of any map
           installed) and qvr_many, made here from vrtesthall: its world's faces as brush models over and over, more than 4096
           commands of the map's own
  grow     e1m1 with room for 16 brushes, a crater in its wall and two more: the room grows in place, twice, and the pieces fill
           what is new; then grown once more in the frame of a fourth, and 300 frames of new light that fades in: the port's pages
           against the CPU's copies at 60 of them (vr_lightmap_check). Then 300 after another load, the view on, for the styles'
           levels (vr_lightstyle_rate: they weigh the pages in the shader, no texel changes)
  late     the pages made taller while light fades in, so that parts are written in the very frame of a growth
  regions  (the port alone) the index regions of 1, 2 and 5 views, after a growth and after a map change: no two commands of any two
           views share an index, none lies in the static ones or past the buffer's end
  changes  (the port alone) twice round five maps: after the second round every object of the first is there again, and the memory
  views    both eyes' culled world commands, including the split's lit commands, against the reference
  clusters each view's own light grid, nine lights and the map's: two seats' views in one frame against the reference's last one, which is
           all that its one texture keeps (so it runs twice, the seats changing places); and the headset's two eyes, as a view each
           and both in one view (vr_clusters_both and the real single-pass draw), against the reference's single pass
  dlightmap the dynamic lights' texture while lights come, move, flicker, go and the map changes, its uploads merged and not, and what
           the GPU has against the CPU's copy (vr_gl_world_dlmap_verify)
  cpu      (only by name; no validation, no checker: a player's build has neither) four pairs of runs of 12 craters and their fading
           light, one side after the other: the main thread's ms in the steps that write buffers and pages, and in three that call no
           graphics at all (vr_geomod_perf): those say whether both sides had the same CPU. Fails when the port takes over OPENING more a
           frame. With the mock headset: Windows puts a hidden flat window on the slow cores (fullSpeedInBackground). Rough on a busy PC
  lightcost (only by name, as cpu) four pairs again: the main thread's ms a frame in the lights and their grids, and in the dynamic
           lightmap's uploads while a light moves. No verdict but that both sides sent the same: it prints them

forms: pc: the port against the reference as they start; quest: -vkmobile against -glescompat (the split world, the still brush
models, the vertex commands). The port runs under the validation layer; 0 errors only counts where it was on.
Two things are the CPU's business on either side, and not compared. How far the light's worker threads are in some frame: a dump waits till
it is at rest (REST). And what nothing draws: words that a growth left unwritten, where no command leads to them, and the light of a slot whose
piece is gone (its commands empty), which stays as far as it had faded in."""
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

REGION = 64  # (a view's index region begins on so many: 256 bytes, the most a device asks of a storage binding; the room before it is the port's alone)
BUFFERS = ("brushverts", "bmodel_indices", "bmodel_indirect_cmds", "bmodel_surfs", "bmodel_marksurfs")
PAGES = ("lightmap", "luxmap")
IMAGES = PAGES + ("dynamic_lightmap",)
UNWRITTEN = b"\xcd\xcd\xcd\xcd"  # (qvk_buffer_grow, a developer build)
FORMS = {"pc": ("", {}, ""), "quest": ("-vkmobile", {"QVR_GLES_COMPAT": "1", "QVR_GLES_CLIP_CONTROL": "1"}, "-vkmobile")}
REST = "vr_brush_rebake check;wait5;"  # (`vr_geomodx_test settle` waits for the carving alone)
OPENING = 0.012  # ms: the frame's first upload opens a command buffer, whoever makes it (GL's driver does that on a thread of its own)
SLOT_CMDS, SLOT_VERTS, SLOT_LMW, SLOT_LMH, VERTEX_WORDS, VERTEX_LIGHT = 8, 96, 64, 32, 17, 5  # (vr_api_render.h, glvert_t: its words, st[2]'s)
START = "sv_random_seed 1;vr_particle_seed 1;r_norefresh 1;"  # (no view drawn: the reference's cull writes into these buffers)
DRAWN = "sv_random_seed 1;vr_particle_seed 1;"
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
        kinds = [("buffer" if n not in IMAGES else "image", n) for n in names]
        return ";".join("vr_dump %s %s 0 %s/%s_%s.bin" % (k, n, self.out, tag, n) for k, n in kinds)

    def run(self, name, script, games="-game hipnotic -game rogue -game quakevr", extra="", timeout=300, layer=True, draw=False):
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
        cmd = [golden.BASH, golden.KIT + "/run.sh", self.tree, "-Draw" if draw else "-NoDraw", "-Games", games, "-Script", (DRAWN if draw else START) + script + ";echo WORLD_BUFFERS_DONE;toggleconsole;quit",
               "-Timeout", str(timeout), "-Filter", "WORLD_BUFFERS|ENGINE"] + (["-ExtraArgs", extra.strip()] if extra.strip() else [])
        p = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
        # A skipped or refused run can leave the previous game's successful qconsole.log in the lane.
        # Require the marker from this invocation before reading the log or accepting its timings.
        console = ""
        if p.returncode == 0 and "exit=0" in p.stdout and "\nWORLD_BUFFERS_DONE" in p.stdout:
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


def words_of(side, tag, name):
    import numpy
    data = open("%s/%s_%s.bin" % (side.out, tag, name), "rb").read()
    return numpy.frombuffer(data[:len(data) // 4 * 4], "<u4")


def slots_dump(side, tag, names):
    """... and where the slots lie then, for unread(), and the groups' runs of commands, for group_runs()."""
    return ("" if side.ref else "echo SLOTS_%s;vr_brush_regions;" % tag) + "echo GROUPS_%s;vr_brush_groups;" % tag + side.dump(tag, names)


def slots_of(side, tag):
    """How many slots, and which command, vertex and light they start from."""
    said = re.search(r"^SLOTS_%s\s+vr_brush_regions: .* (\d+) slots from command (\d+), vertex (\d+), light (\d+)x(\d+)" % tag, side.console, re.M)
    return tuple(map(int, said.groups()))


def group_runs(sides, tag):
    """The groups' commands (copies of their pieces'): where their room begins and ends, whether each live group has the same ones on
    both sides, and that side's room with the live ones alone. A group takes a free run of the room anew at each change: which one,
    and what an old one keeps, goes by the frame a cut was done in, and that by the threads."""
    import numpy
    slots, first, _, _, _ = slots_of(sides[0], tag)
    begin, end = first + slots * SLOT_CMDS, first + slots * SLOT_CMDS * 3
    groups, live = [], []
    for s in sides:
        said = s.console.split("\nGROUPS_%s" % tag, 1)[1].split("vr_dump", 1)[0]
        runs = re.findall(r"^  group \d+: cell (-?\d+ -?\d+ -?\d+), \d+ members \(\d+ drawn\), run (-?\d+)\+(\d+)( dirty)?,", said, re.M)
        rows = words_of(s, tag, "bmodel_indirect_cmds").reshape(-1, 5)
        mask = numpy.zeros(len(rows), bool)
        for _, at, n, _ in runs:
            mask[begin + int(at):begin + int(at) + int(n)] = int(n) > 0
        groups.append({cell: dirty or rows[begin + int(at):begin + int(at) + int(n)].tolist() for cell, at, n, dirty in runs})
        live.append(mask)
    same = bool(groups[0]) and any(groups[0].values()) and groups[0] == groups[1] and " dirty" not in groups[0].values()
    return begin, end, same, live[0], len(groups[0])


def drawn_slots(side, tag):
    """For each slot whether it has commands."""
    slots, first, _, _, _ = slots_of(side, tag)
    return words_of(side, tag, "bmodel_indirect_cmds").reshape(-1, 5)[first:first + slots * SLOT_CMDS, 0].reshape(-1, SLOT_CMDS).any(axis=1)


def unread(side, tag, name, live):
    """Which words of a buffer or page nothing drawn reads: the commands lead to indices, those to vertices, a slot's vertices to its light.
    live: the commands that aren't an old run's of a group."""
    import numpy
    words = words_of(side, tag, name)
    if name in PAGES:
        _, _, first, width, height = slots_of(side, tag)
        page = numpy.zeros(len(words), bool).reshape(-1, width)
        vertices = words_of(side, tag, "brushverts").reshape(-1, VERTEX_WORDS)
        for slot in numpy.flatnonzero(~drawn_slots(side, tag)):
            v = vertices[first + slot * SLOT_VERTS]
            if v[0] != struct.unpack("<I", UNWRITTEN)[0]:  # (it had a piece: its first vertex says where its rectangle is)
                s, t = v[VERTEX_LIGHT:VERTEX_LIGHT + 2].view("<f4")
                x, y = int(s * width) // SLOT_LMW * SLOT_LMW, int(t * height) // SLOT_LMH * SLOT_LMH
                page[y:y + SLOT_LMH, x:x + SLOT_LMW] = True
        return page.reshape(-1)
    if name not in ("bmodel_indices", "brushverts", "bmodel_vertex_commands"):
        return numpy.zeros(len(words), bool)
    indices = words_of(side, tag, "bmodel_indices")
    read = numpy.zeros(len(indices), bool)
    for count, _, first, _, _ in words_of(side, tag, "bmodel_indirect_cmds").reshape(-1, 5)[live]:
        read[first:first + count] = True
    if name == "bmodel_indices":
        return ~read
    each = VERTEX_WORDS if name == "brushverts" else 1
    vertices = numpy.zeros(len(words) // each, bool)
    own = numpy.unique(indices[read])
    vertices[own[own < len(vertices)]] = True
    return numpy.repeat(~vertices, each)


def compare(sides, tag, names, grown=False):
    """The files of both sides: equal but (`grown`) for words that nothing reads."""
    said, good = [], True
    if grown:
        begin, end, same, live, many = group_runs(sides, tag)
        live[:begin] = live[end:] = True
        good = same
        said.append("%d groups' commands%s" % (many, "" if same else " OTHER"))
    for name in names:
        there = [os.path.isfile(p) and os.path.getmtime(p) >= s.started for s in sides for p in ["%s/%s_%s.bin" % (s.out, tag, name)]]
        if not any(there) and name == "luxmap":
            continue
        if not all(there):
            good = False
            said.append("%s: only %s has it" % (name, "the port" if there[0] else "the reference" if there[1] else "neither"))
            continue
        import numpy
        a, b = (words_of(s, tag, name) for s in sides)
        if name == "bmodel_indices" and 0 < len(a) - len(b) < REGION and not len(a) % REGION:
            a = a[:len(b)]
        if len(a) != len(b):
            good = False
            said.append("%s: %d bytes, the reference's %d" % (name, len(a) * 4, len(b) * 4))
            continue
        other = numpy.flatnonzero(a != b)
        if not len(other):
            said.append("%s %d" % (name, len(a) * 4))
            continue
        passes = numpy.zeros(len(a), bool)
        if grown and name == "bmodel_indirect_cmds":  # (the groups' room is looked at group by group, above)
            passes[begin * 5:end * 5] = True
        elif grown:
            passes = unread(sides[0], tag, name, live)[:len(a)] & ((a == struct.unpack("<I", UNWRITTEN)[0]) | (name in PAGES))
        real = other[~passes[other]]
        good = good and not len(real)
        said.append("%s %d%s" % (name, len(a) * 4, ", %d words OTHER, the first at %d (%08x, the reference's %08x)" % (
            len(real), real[0] * 4, a[real[0]], b[real[0]]) if len(real) else ", but %d words nobody reads" % len(other)))
    return check(good, "%s %s: the reference's bytes: %s" % (sides[0].form, tag, "; ".join(said)))


def names_of(form):
    return BUFFERS + (("bmodel_vertex_commands",) if form == "quest" else ()) + PAGES


def both(args, form, lane, name, script, **more):
    import time
    sides = [Side(args, form, False, lane), Side(args, form, True, lane)]
    for s in sides:
        s.started = time.time() - 2
    for s in sides:
        s.console = s.run(name, script(s), **more)
    return sides, [s.console for s in sides]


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


TEST = "vr_geomodx_test "
CARVE = "developer 1;vr_geomod 1;vr_geomod_protect 0;vr_brush_slots_start %d;vr_brush_slots_start_carving %d;map e1m1;wait15;god;notarget;impulse 9;" + TEST + "find;"


def pages_right(console):
    """How often vr_lightmap_check looked, how often the pages were their copies, and the parts written behind a growth."""
    said = re.findall(r"^vr_lightmap_check: .*: (-?\d+) texels, (-?\d+) directions; (\d+) parts", console, re.M)
    return len(said), sum(s[:2] == ("0", "0") for s in said), int(said[-1][2]) if said else 0


def grown_in_place(form, consoles, least):
    for who, c in zip(("the port", "the reference"), consoles):
        rooms = re.findall(r"^brushes: grown in place (\d+) -> (\d+)", c, re.M)
        check(len(rooms) >= least and not re.search(r"^brushes: rebuilt", c, re.M), "%s, %s: grown in place, nothing rebuilt: %s" % (
            form, who, ", ".join("%s to %s" % r for r in rooms)))


def grow(args, form, lane):
    names = names_of(form)

    def script(s):
        every = ";".join(["wait5" if s.ref else "vr_lightmap_check;wait5"] * 6)
        return (CARVE % (16, 16) + TEST + "blastat 0;" + TEST + "settle;" + REST + slots_dump(s, "crater", names) + ";" + TEST + "blastat 1;" + TEST + "settle;" +
                TEST + "blastat 2;" + TEST + "settle;" + REST + slots_dump(s, "grown", names) + ";vr_brush_grow;" + TEST + "blastat 3;" + ";".join([every] * 10) + ";" +
                TEST + "settle;" + REST + slots_dump(s, "grown2", names) + ";r_norefresh 0;map e1m1;wait60;" + s.dump("still0", PAGES) + ";vr_lightstyle_rate 4;wait300;" +
                s.dump("still300", PAGES))
    sides, consoles = both(args, form, lane, "grow", script, extra="-flatscreenmode", timeout=400)
    for tag in ("crater", "grown", "grown2"):
        compare(sides, tag, names, True)
    grown_in_place(form, consoles, 3)
    drawn = drawn_slots(sides[0], "grown")
    check(drawn[16:].sum() >= 16 and drawn[64:].any(), "%s: %d slots of %d drawn, %d of them in the first growth's room, %d in the second's" % (
        form, drawn.sum(), len(drawn), drawn[16:64].sum(), drawn[64:].sum()))
    looks, right, _ = pages_right(consoles[0])
    check(looks == 60 and right == 60, "%s: the port's pages are their copies' in %d of 60 frames looked at" % (form, right))
    rates = [[re.sub(r"\|[^|]*s wall$", "", line) for line in re.findall(r"^LSRATE\|.*$", c, re.M)] for c in consoles]
    check(rates[0] and rates[0] == rates[1] and "LSRATE|done" in rates[0], "%s: %d lines of the lights' levels over 4 s, the reference's" % (form, len(rates[0])))
    for tag in ("still0", "still300"):
        compare(sides, tag, PAGES)
    check(all((words_of(s, "still0", "lightmap") == words_of(s, "still300", "lightmap")).all() for s in sides), "%s: 300 frames of flickering lights change no texel" % form)


def late(args, form, lane):
    names = names_of(form)

    def script(s):
        look = "" if s.ref else "vr_lightmap_check;"
        # (room for 200: twice that needs more rows. A fade of 5 s with a step in every frame: one is under way when craters have
        # filled the room and it grows by itself, which it does ahead of that frame's fades. Looked at in each frame: the next one's
        # step would cover a wrong texel)
        return (CARVE % (200, 200) + "vr_brush_bake_world_fade 5;vr_brush_bake_world_steps 20000;" +
                "".join(TEST + "blastat %d;" % n + (look + "wait1;") * 20 + TEST + "settle;" for n in range(12)) + REST + look + slots_dump(s, "late", names))
    sides, consoles = both(args, form, lane, "late", script, extra="-flatscreenmode", timeout=400)
    looks, right, behind = pages_right(consoles[0])
    check(looks == 241 and right == 241 and behind > 0, "%s: the port's pages are their copies' in %d of 241 frames looked at, %d parts written in the frame of a growth" % (form, right, behind))
    grown_in_place(form, consoles, 1)
    compare(sides, "late", names, True)


def regions(args, form, lane):
    side = Side(args, form, False, lane)
    looks = []

    def look(tag, ask=""):
        looks.append(tag)
        return "vr_brush_regions %s;wait2;%s;" % (ask, side.dump("regions_" + tag, BUFFERS[1:3]))
    script = (CARVE % (16, 16) + look("none") + look("one", "1") + look("two", "2") + look("five", "5") + look("fewer", "3") + TEST + "blastat 0;" + TEST + "settle;" + REST +
              look("grown") + "map e1m2;wait30;" + look("map") + look("maptwo", "2") + "vr_gl_pc_forms 4;" + look("asked") + "map e1m1;wait30;" + look("split", "2"))
    console = side.run("regions", script, extra="-flatscreenmode")
    said = re.split(r"^(?=vr_brush_regions: \d+ views)", console, flags=re.M)[1:]
    if not check(len(said) == len(looks), "%s: %d answers of vr_brush_regions" % (form, len(said))):
        return
    views, splits, wrong, held = [], [], [], 0
    for tag, text in zip(looks, said):
        n, static, culled, lit, firstlit, split = map(int, re.match(r"vr_brush_regions: (\d+) views, (\d+) static bytes, (\d+) culled commands, lit (\d+) from (-?\d+), split (\d)", text).groups())
        views.append(n)
        splits.append(split)
        size = len(words_of(side, "regions_" + tag, "bmodel_indices"))
        cmds = [tuple(int(x) for x in c) for c in words_of(side, "regions_" + tag, "bmodel_indirect_cmds").reshape(-1, 5)]
        taken = [(0, static // 4, "the static ones")]
        at = re.findall(r"^vr_brush_regions: view (\d+): culled (\d+), lit (\d+)", text, re.M)
        for v, a, b in at:
            taken += [((c[2] + int(a)) % 2 ** 32, c[0], "view %s, command %d" % (v, i)) for i, c in enumerate(cmds[:culled])]
            taken += [((cmds[firstlit + i][2] + int(b)) % 2 ** 32, cmds[i][0], "view %s, lit command %d" % (v, i)) for i in range(lit)]
        taken = sorted(x for x in taken if x[1])
        held += len(taken)
        wrong += ["%s: %s reaches into %s" % (tag, p[2], q[2]) for p, q in zip(taken, taken[1:]) if p[0] + p[1] > q[0]]
        if len(at) != n or not 0 <= size - taken[-1][0] - taken[-1][1] < 2 * REGION or (split == 1) != (lit > 0):
            wrong.append("%s: %d views told, the last index at %d of %d, split %d with %d lit commands" % (tag, len(at), taken[-1][0] + taken[-1][1], size, split, lit))
    want = ([0, 1, 2, 5, 5, 5, 0, 2, 2, 2], [0] * 9 + [1] if form == "pc" else [1] * 10)
    check((views, splits) == want, "%s: views with a region %s, the split forms %s: made anew with a map, and the setting counts from a load on" % (form, views, splits))
    check(not wrong, "%s: %d ranges of commands and views apart, to the buffer's last index%s" % (form, held, ": " + "; ".join(wrong[:4]) if wrong else ""))


def changes(args, form, lane):
    side = Side(args, form, False, lane)
    # (the first round fills the cache of models with their textures: the second is what is compared, from e1m1 to e1m1. Looked at
    # when a view's targets that nobody used since the load are gone: R_IDLE_FRAMES)
    order = ("e1m1", "e1m2", "e4m7", "vrstart", "e2m1") * 2 + ("e1m1",)
    console = side.run("changes", ";".join("map %s;wait330;vr_dump memory;vr_dump list %s/list%d.txt" % (m, side.out, i) for i, m in enumerate(order)), timeout=400)
    memory = [tuple(map(int, m)) for m in re.findall(r"^vr_dump: memory: (\d+) pieces, (\d+) KB", console, re.M)]
    check(len(memory) == 11 and memory[5] == memory[10], "%s: pieces and KB of memory at %s" % (form, ", ".join("%s %d %d" % ((m,) + n) for m, n in zip(order, memory))))
    lists = [collections.Counter(line.rsplit("\t", 1)[0] for line in open("%s/list%d.txt" % (side.out, i), encoding="utf-8", errors="replace")) for i in (5, 10)]
    check(lists[0] == lists[1] and lists[0], "%s: %d images and buffers after five map changes, the same names and sizes%s" % (
        form, sum(lists[1].values()), "" if lists[0] == lists[1] else ": " + "; ".join(sorted(((lists[1] - lists[0]) + (lists[0] - lists[1])).keys())[:6]).replace("\t", " ")))


def grid_of(side, tag, eye=0):
    """The lights' masks of an eye's 32 x 16 x 32 cells."""
    if not os.path.isfile("%s/grid_%s.bin" % (side.out, tag)):  # (its run has said so: no light then, which is a FAIL)
        import numpy
        return numpy.zeros((16 * 32 * 32, 2), "<u4")
    words = words_of(side, "grid", tag)
    each = 4 if side.ref and side.form == "quest" else 2  # (OpenGL ES has no RG32UI images)
    return words.reshape(-1, 16 * 32 * 32, each)[eye, :, :2]


def same_grid(form, what, got, want, order=False):
    """order: the reference had the map's lights in another order (they come as each seat first sees them): light by light, then."""
    import numpy
    moved = 0
    if order:
        cells = [[numpy.packbits((g[:, k // 32] >> (k % 32) & 1).astype(bool)).tobytes() for k in range(64)] for g in (got, want)]
        moved = sum(a != b for a, b in zip(*cells))
        if sorted(cells[0]) == sorted(cells[1]):  # (the same lights with the same cells, each of them once)
            want = got
    lit, other = int(want.any(axis=1).sum()), int((got != want).any(axis=1).sum())
    names = sum(bool((want[:, k // 32] >> (k % 32) & 1).any()) for k in range(64))
    check(not other and lit and names > 1, "%s: %s: the reference's grid: %d cells of %d with a light, %d lights%s%s" % (
        form, what, lit, len(want), names, ", %d of them in another place of the list" % moved if moved else "", ", %d CELLS OTHER" % other if other else ""))


def cull_views(sides, name):
    """Compare every culled command, including the split's noncontiguous tail. No image tolerance."""
    port, ref = sides
    path = "%s/%s.txt" % (port.out, name)
    if not os.path.isfile(path) or os.path.getmtime(path) < port.started:
        check(False, "%s %s: cull written" % (port.form, name))
        return
    with open(path, encoding="utf-8") as f:
        views = f.read().split("view frame ")[1:]
    check(len(views) == 2, "%s %s: two eyes (%d)" % (port.form, name, len(views)))
    eyes = []
    for eye, view in zip("LR", views):
        where = "%s %s %s" % (port.form, name, eye)
        head, *lines = view.splitlines()
        count, lit = map(int, re.search(r"commands (\d+) lit (\d+)", head).groups())
        pairs = [tuple(map(int, line.split())) for line in lines]
        eyes.append(pairs)
        want = words_of(ref, name + eye, "bmodel_indirect_cmds").reshape(-1, 5)[:, 0]
        ids = list(range(count)) + list(range(len(want) - lit, len(want)))
        check(count > 0 and [i for i, _ in pairs] == ids, where + ": every command, in order")
        bad = [(i, n, int(want[i]) if i < len(want) else None) for i, n in pairs if i >= len(want) or n != want[i]]
        check(not bad and any(n for _, n in pairs), "%s: %d counts, %d differ %s" % (where, len(pairs), len(bad), bad[:3]))
        if port.form == "quest" and name == "lamps":
            filled = sum(n > 0 for _, n in pairs[count:])
            check(filled > 0, "%s: lit commands in use (%d of %d)" % (where, filled, lit))
    if name == "fences":
        check(len(eyes) == 2 and eyes[0] != eyes[1], port.form + ": different commands in the two eyes")


def views(args, form, lane):
    def script(side):
        def look(name, eye, offset):
            # GL's last eye at the mock left eye: move back by the IPD, with the same symmetric projection.
            grab = side.dump(name + eye, ("bmodel_indirect_cmds",)) if side.ref else "vr_world_culled %s/%s.txt" % (side.out, name)
            return "vr_mock_camera %s 1.65 0 0 0;wait5;%s;wait5;" % (offset, grab)

        def shot(name):
            return (look(name, "L", "-0.064") if side.ref else "") + look(name, "R", "0") + "vr_mock_camera;"

        return ('vr_dynres 0;vr_stereo_single 0;vr_mock_fov "45 45 45 45";vr_foveated 0;vid_fsaa 0;'
                "vr_shadow_maplights 0;vr_shadow_dlights 0;vr_gl_world_dlmap 0;vr_gl_world_unlit 2;vr_rig_lights_world 0;"
                "map e1m2;wait15;god 1;notarget 1;wait60;" + shot("fences") +
                "map e1m1;wait15;god 1;notarget 1;wait60;setpos 1312 1150 -240 0 270 0;wait100;" + shot("room") +
                "vr_gl_world_dlmap_testlight 1312 1000 -200 220 2 1 0.5;wait50;" + shot("lamps"))

    sides, _ = both(args, form, lane, "views", script, extra="+vr_mock_eye_size 768", draw=True)
    check(not re.search(r"^PIPELINE MISSED \w+ +(?:cull_|world)", sides[0].console, re.M), form + ": every world pipeline ready")
    for name in ("fences", "room", "lamps"):
        cull_views(sides, name)


def clusters(args, form, lane):
    def dump(side, tag, image):
        return 'vr_dump image "%s%s" 0 %s/grid_%s.bin' % (image, "" if side.ref or "both" in image else "#new", side.out, tag)

    # Two seats of a split screen: a view each. Nobody's lights reach the other's room.
    seats = ("setpos 330 575 30 0 180 0", "setpos -272 2928 -40 0 0 0")
    lights = ("vr_gl_world_dlmap_testlight 230 575 60 300 2 1 0.5", "vr_gl_world_dlmap_testlight -172 2928 0 180 2 1 0.5")
    many = ("vr_test_dlights 8 150 160", "vr_test_dlights 5 90 120")

    def split(places):
        out = "deathmatch 0;coop 1;maxplayers 2;map e1m1;wait120;seat_fill 2;wait400;"
        for i, k in enumerate(places):
            out += "seat %d god;seat %d notarget;seat %d %s;" % (i + 1, i + 1, i + 1, seats[k])
        out += "wait200;"
        for i, k in enumerate(places):
            out += "seat %d %s;seat %d %s;" % (i + 1, lights[k], i + 1, many[k])
        return out + "wait30;"
    more = dict(extra="-flatscreenmode -noudp", draw=True)
    port, ref = Side(args, form, False, lane), Side(args, form, True, lane)
    port.console = port.run("clusters_seats", split((0, 1)) + dump(port, "seat0", "light clusters") + ";" + dump(port, "seat1", "light clusters, view 2"), **more)
    ref.run("clusters_seats1", split((0, 1)) + dump(ref, "seat1", "light clusters"), **more)
    ref.run("clusters_seats0", split((1, 0)) + dump(ref, "seat0", "light clusters"), **more)
    for k in (0, 1):
        same_grid(form, "seat %d of two in a frame" % (k + 1), grid_of(port, "seat%d" % k), grid_of(ref, "seat%d" % k), order=k == 0)
    check((grid_of(port, "seat0") != grid_of(port, "seat1")).any(), "%s: the seats' grids aren't each other's" % form)

    # The headset's eyes.
    scene = ("map e1m1;wait15;god 1;notarget 1;setpos 1312 1150 -240 0 270 0;wait100;%svr_gl_world_dlmap_testlight 1312 1000 -200 220 2 1 0.5;vr_test_dlights 8 150 160;wait30;")
    port.run("clusters_eyes", scene % "vr_stereo_single 0;vr_clusters_both 1;" + ";".join(dump(port, *d) for d in (
        ("left", "light clusters"), ("right", "light clusters, view 2"), ("both", "light clusters, both eyes"))), draw=True)
    # The real path too: one image with a second bank of slices, read by both eyes in the same scene pass.
    # vr_clusters_both above asks for an extra dispatch into a separate image that no draw samples.
    stereo = "vr_stereo_single 1;vr_waituntil vr_stereo_single_ran == 1 20000;"
    port.run("clusters_stereo", scene % stereo + dump(port, "stereo", "light clusters"), draw=True)
    stereo_path = "%s/grid_stereo.bin" % port.out
    size = os.path.getsize(stereo_path) if os.path.isfile(stereo_path) else 0
    two = check(size == 2 * 32 * 16 * 32 * 8, "%s: both eyes in the drawn light grid (%d bytes)" % (form, size))
    # (without glTextureView, as under -glescompat, the reference has no single pass: its own form shows the eye that is drawn last)
    single = Side(args, "pc", True, lane)
    single.run("clusters_eyes_" + form, scene % stereo + ";".join(dump(single, *d) for d in (
        ("left_" + form, "light clusters"), ("right_" + form, "light clusters (right eye)"))), draw=True)
    if form == "quest":
        ref.run("clusters_eyes", scene % "" + dump(ref, "last", "light clusters"), draw=True)
        same_grid(form, "the right eye, a view of its own, beside this form's", grid_of(port, "right"), grid_of(ref, "last"))
    for e, eye in enumerate(("left", "right")):
        same_grid(form, "the %s eye, a view of its own" % eye, grid_of(port, eye), grid_of(single, eye + "_" + form))
        same_grid(form, "the %s eye, of a view of both" % eye, grid_of(port, "both", e), grid_of(single, eye + "_" + form))
        if two:
            same_grid(form, "the %s eye of the single-pass draw" % eye, grid_of(port, "stereo", e), grid_of(single, eye + "_" + form))
    check((grid_of(port, "left") != grid_of(port, "right")).any(), "%s: the eyes' grids aren't each other's" % form)


def dlightmap(args, form, lane):
    tags = []
    light = "vr_gl_world_dlmap_testlight %d %d %d %d %g %g %g;"

    def script(s):
        tags.clear()

        def look(tag):
            tags.append(tag)
            return s.dump(tag, ("dynamic_lightmap",)) + ";echo LOOK_%s;vr_gl_world_dlmap_info;" % tag + ("" if s.ref else "vr_gl_world_dlmap_verify;")
        out = "vr_gl_pc_forms 4;vr_gl_world_dlmap 1;map e1m1;wait60;god 1;notarget 1;setpos 1312 1150 -240 0 270 0;wait60;" + look("dark")
        out += light % (1312, 1000, -200, 250, 1, 0.5, 0.2) + "wait10;" + look("one") + "vr_test_dlights 8 200 160;wait10;" + look("nine")
        for merged in (0, 256):
            out += "vr_gl_world_dlmap_coalesce %d;" % merged
            for k in range(6):  # (each frame another place, brightness and size; looked at in the third and the last)
                out += light % (1312 + 40 * k, 1000 - 25 * k, -200, 180 + 20 * k, 1 - 0.1 * k, 0.5, 0.1 * k) + "wait1;" + (look("moved%d_%d" % (merged, k)) if k in (2, 5) else "")
        out += "vr_gl_world_dlmap_rate 36;" + "".join(light % (1400, 900, -200, 250, 1 - 0.03 * k, 0.5, 0.2) + "wait1;" for k in range(5)) + look("flicker") + "vr_gl_world_dlmap_rate 0;"
        out += light % (0, 0, 0, 0, 0, 0, 0) + "vr_test_dlights 0;wait10;" + look("gone")
        return out + "map e1m2;wait60;" + look("map") + "vr_test_dlights 4 300 100;wait10;" + look("maplit")
    sides, consoles = both(args, form, lane, "dlightmap", script, draw=True)
    sums = {}
    for tag in tags:
        compare(sides, tag, ("dynamic_lightmap",))
        sums[tag] = int((words_of(sides[1], tag, "dynamic_lightmap") & 0x3fffffff).astype(bool).sum())
    lit = [n for t, n in sums.items() if t not in ("dark", "gone", "map", "maplit")]
    check(sums["dark"] == sums["gone"] and min(lit) > sums["dark"] + 1000 and sums["maplit"] > sums["map"] + 1000, "%s: texels with light: %d of the map's own, %s with ours, %d without; the next map %d and %d" % (
        form, sums["dark"], lit, sums["gone"], sums["map"], sums["maplit"]))
    said = re.findall(r"^vr_gl_world_dlmap_verify: (.*)$", consoles[0], re.M)
    check(len(said) == len(tags) and all(s.startswith("same") for s in said), "%s: the texture is the CPU's copy in %d of %d looks" % (form, sum(s.startswith("same") for s in said), len(tags)))


def cpu(args, form, lane):
    sides = [Side(args, form, False, lane), Side(args, form, True, lane)]
    script = ("vr_geomod 1;vr_geomod_protect 0;map e1m1;wait60;god;notarget;impulse 9;" + TEST + "find;vr_geomod_perf reset;" +
              "".join("%sblastat %d;%ssettle;wait30;" % (TEST, i % 4, TEST) for i in range(12)) + "wait120;vr_geomod_perf sum d0")
    got, over = {}, []
    for turn in range(4):
        for i in ((0, 1) if turn % 2 == 0 else (1, 0)):
            console = sides[i].run("cpu%d" % turn, script, layer=False, extra="" if i else "-vknocheck")
            for step, total, worst in re.findall(r" (upload|lightmap|relight|merge|cut|create) ([\d.]+)/([\d.]+)", "".join(re.findall(r"^carveperf_steps d0.*$", console, re.M))):
                got.setdefault(step, ([], []))[i].append((float(total), float(worst)))
            frames = re.search(r"^carveperf_sum d0: frames \d+, carve frames (\d+)", console, re.M)
            if not i:
                over.append(int(frames.group(1)) if frames else 0)
    if not check(len(got) == 6 and all(len(s) == 4 for pair in got.values() for s in pair) and all(over), "%s: the six steps timed in every run" % form):
        return
    for step, pair in got.items():
        print("%s %s, ms a run (worst frame): the port %s; the reference %s" % ((form, step) + tuple(", ".join("%.2f (%.2f)" % n for n in s) for s in pair)))
    more = sorted(sum(got[step][0][k][0] - got[step][1][k][0] for step in ("upload", "lightmap", "relight")) / over[k] for k in range(4))
    check((more[1] + more[2]) / 2 <= OPENING, "%s: what writes takes the port %s ms more a frame of carving than the reference (at most %.3f in the middle)" % (
        form, ", ".join("%.4f" % m for m in more), OPENING))


def lightcost(args, form, lane):
    sides = [Side(args, form, False, lane), Side(args, form, True, lane)]
    script = ("vr_gl_pc_forms 4;vr_gl_world_dlmap 1;map e1m1;wait60;god 1;notarget 1;setpos 1312 1150 -240 0 270 0;wait60;vr_test_dlights 8 150 160;vr_gl_world_dlmap_info;" +
              "".join("vr_gl_world_dlmap_testlight %d %d -200 220 2 1 0.5;wait1;" % (1250 + k * 7 % 120, 960 + k * 3 % 80) for k in range(120)) +
              "vr_gl_world_dlmap_info;vr_profile 1;wait900;vr_profile_dump")
    sent = ([], [])
    measured = 0
    for turn in range(4):
        for i in ((0, 1) if turn % 2 == 0 else (1, 0)):
            console = sides[i].run("lightcost%d" % turn, script, layer=False, extra="" if i else "-vknocheck", draw=True)
            lights = re.findall(r"^ +lights +([\d.]+)", console, re.M)
            calls = re.findall(r"^vr_gl_world_dlmap uploads: ([\d.]+ calls, \d+ texels) a frame", console, re.M)[-1:]
            ms = re.findall(r"^vr_gl_world_dlmap uploads: ([\d.]+) ms a frame", console, re.M)[-1:]
            if lights and calls and ms and float(calls[0].split()[0]) > 0 and int(calls[0].split()[2]) > 0:
                measured += 1
            sent[i].extend(calls)
            print("%s %s: the lights %s ms a frame; the lightmap's %s: %s ms" % (form, "the reference" if i else "the port", " + ".join(lights), "".join(calls), "".join(ms)))
    check(measured == 8, "%s: timed nonempty lightmap uploads in %d of 8 runs" % (form, measured))
    check(len(sent[0]) == len(sent[1]) == 4 and len(set(sent[0] + sent[1])) == 1, "%s: both sides sent %s a frame in every run" % (form, " or ".join(sorted(set(sent[0] + sent[1])))))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("what", nargs="*", metavar="maps|grow|late|regions|changes|views|clusters|dlightmap|cpu|lightcost")
    p.add_argument("--tree", default=os.path.basename(os.path.dirname(os.path.dirname(os.path.dirname(HERE)))))
    p.add_argument("--ref", default="vkref")
    p.add_argument("--forms", default="pc,quest")
    p.add_argument("--no-validation", action="store_true")
    p.add_argument("--jobs", type=int, default=2)
    p.add_argument("--first-lane", type=int, default=61)
    p.add_argument("--out", default="")
    args = p.parse_args()
    args.out = (args.out or "F:/QVR-Work/vktrees/%s_out/world_buffers" % args.tree).replace("\\", "/")
    tasks = [(f, form) for f in (maps, grow, late, regions, changes, views, clusters, dlightmap) if not args.what or f.__name__ in args.what for form in args.forms.split(",")]
    timed = [(f, form) for f in (cpu, lightcost) if f.__name__ in args.what for form in args.forms.split(",")]
    if timed:  # (alone: nothing of ours beside what is timed)
        tasks, args.jobs = tasks + timed, 1
    if not tasks:
        p.error("nothing named: maps, grow, late, regions, changes, views, clusters, dlightmap, cpu, lightcost")
    with concurrent.futures.ThreadPoolExecutor(max(1, min(args.jobs, 2))) as pool:
        for r in [pool.submit(f, args, form, args.first_lane + i) for i, (f, form) in enumerate(tasks)]:
            r.result()
    print("world_buffers: %d passed, %d failed" % (passed, failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
