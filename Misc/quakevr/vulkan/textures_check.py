#!/usr/bin/env python3
"""textures_check.py <tree> [maps|dumps|settings|grow|samplers|palette|inplace|seats|memory|load ...] [--ref vkref] [--args=-vkmobile] [--maps e1m1,e1m3,start]

Piece C3's check.

The textures of the Vulkan port against the reference tree's (OpenGL), as bytes; none of it needs a picture:
  maps      each map by itself in a game of its own: `imagehash` line by line; then all of them in one game: every level of every 2D
            texture (`vr_tex_upload_check list`)
  dumps     vr_dump of over twenty textures of every kind, each level, and two sky cubes (their levels are made on the GPU)
  settings  the same after settings that load textures again, in play (gl_fullbrights, vr_alpha_coverage, the sights' and the player's colour) and
            before the map (gl_picmip, gl_max_size)
  grow      the lightmaps made taller twice (vr_brush_grow): the reference's; until D2 has landed without the slots' boxes that it writes
  samplers  vr_tex_sampler_test; gl_texturemode's six, anisotropy, LOD bias and r_softemu's override arrive in the core (vr_vk_samplers); ours alone
  palette   r_softemu's tables: the nearest colour of 128 x 128 x 128 with each metric, the palette under gamma and contrast
  inplace   two map textures' looks baked into the images they have (vr_textweak) = the same looks in a fresh load; ours alone
  seats     two seats' sighted skins: uploaded once a colour, then swapped (vr_seat_opts_test's lines about them); ours alone
  memory    rounds over five maps: no more memory at the same map each time (vr_vk_memory); ours alone
  load      only when it is named, and for a quiet PC: the times of e1m1's textures, six pairs in turns
What other pieces write into textures of the manager's (OTHERS) is named, and doesn't count until they have landed (--strict: it does).
The games run in lanes 11 to 13, at most two at once; logs and dumps in <tree>/scratch/textures. vr_textweak writes into the tree's own
quakevr/data: here into the test file that git ignores, and never in the reference's tree.
"""
import argparse
import collections
import math
import os
import re
import statistics
import struct
import subprocess
import sys
import threading

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
import qvrtest  # noqa: E402

# (name: who writes it; the maps where that shows, None: all)
OTHERS = {"menu emblem": ("C4: gfx::updatePicture", None), "lightmap": ("D2: r_brush_runtime.c's writes", ("e1m1", "start")),
          "luxmap": ("D2: r_brush_runtime.c's writes", ("e1m1", "start"))}
DUMPS = ["vr_bigfont", "vr_fontstyle_gadget", "progs/dog.mdl#limb8:frame0", "progs/hand.mdl:frame0", "progs/v_rock2.mdl:frame0",
         "progs/vrhknight.mdl:frame0_vrnorm", "progs/vr_crate2.mdl_0", "progs/vr_mag_nail.mdl_0_norm_vrnorm", "maps/e1m1.bsp:+2slip",
         "maps/e1m1.bsp:crate0_side_vrnorm", "maps/e1m1.bsp:tech04_2", "vrext/comp1_4_spec", "maps/e1m1.bsp:*water0",
         "owned/mg3/progs/v_hammer_glow.mdl:frame0", "maps/b_bh10.bsp:med100_vrnorm", "maps/b_lnail1.bsp:+3_lava0s_vrnorm",
         "progs/v_lava2.mdl:frame0", "progs/vrpauldron_arm.mdl:frame4", "progs/h_player.mdl:frame6_vrnorm", "vr_gadget_r_ammolava",
         "progs/flame2.mdl:frame0", "progs/hand_rig_00_00_glove_height"]
t = qvrtest.Tally("textures_check")


def waits(s):
    """run.sh expands waitN in a script; nobody does in a .cfg."""
    return re.sub(r"\bwait(\d+)\b", lambda m: ";".join(["wait"] * int(m.group(1))), s)


class Games:
    def __init__(self, a):
        self.a, self.out = a, qvrtest.tree(a.tree) + "/scratch/textures"
        os.makedirs(self.out, exist_ok=True)
        for tree in (a.tree, a.ref):
            subprocess.run([sys.executable, HERE + "/lane_links.py", tree, "11-13"], check=False, capture_output=True)

    def one(self, tree, lane, lines, got, args="", until=""):
        game = "%s/bases/%s/qbase.lane%d" % (qvrtest.KIT, tree, lane)
        os.makedirs(game + "/quakevr", exist_ok=True)
        with open(game + "/quakevr/textures_check.cfg", "w", encoding="utf-8") as f:
            f.write(waits("\n".join(x.replace("%TREE%", tree) for x in lines)) + "\necho ==END\n")
        cmd = [qvrtest.find_bash(), qvrtest.KIT + "/run.sh", tree, "-Draw", "-Script", "exec textures_check.cfg;wait5;toggleconsole;quit", "-Timeout", "400"]
        args = (args + " " + self.a.args if tree == self.a.tree else args).strip()
        if args:
            cmd += ["-ExtraArgs", args]
        if until: # (a test that ends by its own line: the game stays until then)
            cmd[cmd.index("-Script") + 1] = "exec textures_check.cfg"
            cmd += ["-QuitOn", until]
        subprocess.run(cmd, env=dict(os.environ, SLOTS="6", QVR_LANE=str(lane)), capture_output=True, check=False)
        with open(game + "/qconsole.log", encoding="utf-8", errors="replace") as f:
            got[tree] = f.read()
        with open("%s/%s_lane%d.log" % (self.out, tree, lane), "w", encoding="utf-8") as f:
            f.write(got[tree])

    def both(self, lane, lines):
        got = {}
        ts = [threading.Thread(target=self.one, args=(x, lane, lines, got)) for x in (self.a.tree, self.a.ref)]
        for x in ts:
            x.start()
        for x in ts:
            x.join()
        ok = all("==END" in x for x in got.values()) and len(got) == 2
        t.check(ok, "both games ran to their end")
        t.check("TexMgr_ReadLevel: FAIL" not in got[self.a.tree], "every texture was read back")
        return got[self.a.tree], got[self.a.ref]

    def alone(self, lines, args=""):
        got = {}
        self.one(self.a.tree, 13, lines, got, args)
        t.check("==END" in got[self.a.tree], "the game ran to its end")
        return got[self.a.tree]

    def differ(self, names, what):
        """The names that differ on map `what`, without those of other pieces that haven't landed."""
        others = sorted({n for n in names if n in OTHERS and (not OTHERS[n][1] or what in OTHERS[n][1])})
        mine = sorted({n for n in names if n not in others or self.a.strict})
        if others:
            print("  %s: written by other pieces, not counted%s: %s" % (what, " (--strict: counted)" if self.a.strict else "", ", ".join("%s (%s)" % (n, OTHERS[n][0]) for n in others)))
        return mine


def levels_of(text):
    """A log's textures: map -> name -> its (levels, hash)s."""
    maps, cur = {}, {}
    for line in text.splitlines():
        m = re.match(r"==MAP (\S+)", line)
        if m:
            cur = maps.setdefault(m.group(1), collections.defaultdict(list))
        m = re.match(r"  (.*): (\d+) levels ([0-9a-f]{16}) ", line)
        if m:
            cur[m.group(1)].append((int(m.group(2)), m.group(3)))
    return maps


def compare_levels(g, a, b, what):
    a, b = levels_of(a), levels_of(b)
    t.check(bool(a) and a.keys() == b.keys(), "%s: the maps are listed in both" % what)
    for m in a:
        bad = g.differ([n for n in set(a[m]) | set(b.get(m, {})) if sorted(a[m].get(n, [])) != sorted(b[m].get(n, []))], m)
        same = [x for n in a[m] if sorted(a[m][n]) == sorted(b[m].get(n, [])) for x in a[m][n]]
        t.check(not bad and len(same) > 100, "%s, %s: %d textures the same in all their %d levels%s" % (
            what, m, len(same), sum(k for k, _ in same), "; differ: %s" % bad[:12] if bad else ""))


def maps_part(g):
    names = g.a.maps.split(",")
    for m in names:
        for again in range(3):
            for tree in (g.a.tree, g.a.ref):
                f = "%s/bases/%s/qbase.lane12/quakevr/imagehash.txt" % (qvrtest.KIT, tree)
                if os.path.exists(f):
                    open(f, "w", encoding="utf-8").close()
            g.both(12, ["map " + m, "wait90", "imagehash"])
            x = []
            for tree in (g.a.tree, g.a.ref):
                with open("%s/bases/%s/qbase.lane12/quakevr/imagehash.txt" % (qvrtest.KIT, tree), encoding="utf-8", errors="replace") as f:
                    x.append(collections.Counter(f.read().splitlines()))
            has = [{re.sub(r"^\S+ \d+ \d+ \d+ ", "", n) for n in y} for y in x]
            bad = g.differ([re.sub(r"^\S+ \d+ \d+ \d+ ", "", n) for n in list((x[0] - x[1]) + (x[1] - x[0]))], m)
            if not bad or any(n in has[0] and n in has[1] for n in bad):
                break
            print("  %s: only one of the two games made %s (a lamp breaks by chance): played again" % (m, bad[:6]))
        same = sum((x[0] & x[1]).values())
        t.check(not bad and same > 100, "imagehash of %s: %d of %d lines the same as the reference's %d%s" % (
            m, same, sum(x[0].values()), sum(x[1].values()), "; differ: %s" % bad[:12] if bad else ""))
    lines = [x for m in names for x in ("map " + m, "wait90", "echo ==MAP " + m, "vr_tex_upload_check list")]
    compare_levels(g, *g.both(11, lines), "every level")


def settings_part(g):
    after = "gl_fullbrights 0;vr_sight_saturation 1.5;vr_alpha_coverage 0;color 4 11;wait60"
    compare_levels(g, *g.both(11, ["map e1m1", "wait90", after, "echo ==MAP e1m1", "vr_tex_upload_check list",
                                   "gl_fullbrights 1;vr_sight_saturation 0.65;vr_alpha_coverage 1;wait5"]), "loaded again in play")
    compare_levels(g, *g.both(11, ["gl_picmip 1;gl_max_size 256", "map e1m1", "wait90", "echo ==MAP e1m1", "vr_tex_upload_check list"]), "gl_picmip 1, gl_max_size 256")


def samplers_part(g):
    # (each with another anisotropy and bias; the mode is the place in gl_texmgr.c's glmodes)
    modes = ["GL_NEAREST", "GL_NEAREST_MIPMAP_NEAREST", "GL_NEAREST_MIPMAP_LINEAR", "GL_LINEAR", "GL_LINEAR_MIPMAP_NEAREST", "GL_LINEAR_MIPMAP_LINEAR"]
    tiler = "-vkmobile" in g.a.args # (no bias there: OpenGL ES had none)
    steps = [("gl_texturemode %s;gl_texture_anisotropy %d;gl_lodbias %g" % (m, 2 ** (k % 5), -0.25 * k), (k, 2 ** (k % 5), -0.25 * k)) for k, m in enumerate(modes)]
    steps += [("r_softemu 2;gl_texture_anisotropy 4", (2, 8, -1.25)), ("r_softemu 0;gl_texture_anisotropy 16;gl_lodbias 0.5", (5, 16, 0.5))]
    text = g.alone(["map e1m1", "wait30", "vr_tex_sampler_test", "vr_vk_samplers"] + [x for s, _ in steps for x in (s, "wait4", "vr_vk_samplers")] +
                   ["gl_texturemode GL_NEAREST_MIPMAP_LINEAR;gl_texture_anisotropy 16;gl_lodbias auto;wait4", "vr_vk_samplers"])
    m = re.search(r"vr_tex_sampler_test: (\d+) passed, (\d+) failed", text)
    t.check(m is not None and int(m.group(1)) > 800 and m.group(2) == "0", m.group(0) if m else "vr_tex_sampler_test: no verdict")
    got = [(int(a), float(b), float(c)) for a, b, c in re.findall(r"vr_vk_samplers: filter mode (\d), anisotropy (\S+), LOD bias (\S+),", text)]
    want = [(a, float(b), 0.0 if tiler else c) for _, (a, b, c) in steps]
    t.check(got[1:-1] == want, "the settings in the core, %d of them%s" % (len(want), "" if got[1:-1] == want else ": %s, not %s" % (got[1:-1], want)))
    t.check(len(got) == len(want) + 2 and got[0] == got[-1], "and back again: filter mode, anisotropy, bias %s" % (got[-1:] or "missing"))


def grow_part(g):
    names = {"lightmap": 0xff808080, "luxmap": 0xffff8080} # (what the game puts into a slot's box first)
    lines = ["map e1m1", "wait90"] + [dump(g, "image", n, n) for n in names]
    lines += ["vr_brush_grow", "wait10", "vr_brush_grow", "wait10"] + [dump(g, "image", n, n + "_grown") for n in names]
    g.both(11, lines)
    for n in names:
        was, a, b = read(g, g.a.tree, n), read(g, g.a.tree, n + "_grown"), read(g, g.a.ref, n + "_grown")
        # Until D2: the old rows as they were, and of the new ones only the boxes of slots taken after their row was made are missing.
        kept = len(a) == len(b) > len(was) > 0 and a.startswith(was)
        new = [(x, y) for x, y in zip(memoryview(a[len(was):]).cast("I"), memoryview(b[len(was):]).cast("I")) if x != y] if kept else []
        kept = kept and all(x == 0 and y == names[n] for x, y in new)
        t.check(a == b != b"" or (kept and not g.a.strict), "%s grown twice from %d to %d bytes: %s" % (n, len(was), len(a), "the reference's" if a == b else
                "its old rows kept, its new ones the reference's but for %d texels of slots (D2)" % len(new) if kept else "neither the reference's nor its old rows and the uploaded ones"))


def inplace_part(g):
    looks = [("crate0_side", "brightness 0.5 relief 2"), ("tech04_2", "contrast 0.5 saturation 0.2")]
    lists = ["wait60", "echo ==MAP %s", "vr_tex_upload_check list"]
    text = g.alone(["vr_textweaks_file data/texture_tweaks_test.txt"] + ["vr_textweak %s reset" % n for n, _ in looks] +
                   ["map e1m1", "wait90", "echo ==MAP asmade", "vr_tex_upload_check list"] + ["vr_textweak %s %s" % x for x in looks] + [x.replace("%s", "baked") for x in lists] +
                   ["map start", "wait30", "map e1m1", "wait30"] + [x.replace("%s", "loaded") for x in lists] + ["vr_textweak %s reset" % n for n, _ in looks] + ["wait10", "vr_textweaks_file data/texture_tweaks.txt"])
    maps = levels_of(text)
    a, b, c = (maps.get(x, {}) for x in ("asmade", "baked", "loaded"))
    changed = sorted(n for n in a if sorted(a[n]) != sorted(b.get(n, [])))
    t.check(any("crate0_side" in n for n in changed) and any("tech04_2" in n for n in changed) and len(changed) < 20, "the looks changed their textures alone: %s" % changed[:12])
    made = [int(x) for x in re.findall(r"(\d+) written again in place", text)]
    t.check(len(made) > 1 and made[1] - made[0] >= 3, "written into the images they have: %s, then %s" % tuple((made + [None, None])[:2]))
    bad = [n for n in changed if sorted(b[n]) != sorted(c.get(n, []))]
    t.check(bool(changed) and not bad, "baked in place = loaded with the look%s" % ("; differ: %s" % bad[:12] if bad else ""))


def seats_part(g):
    got = {}
    g.one(g.a.tree, 13, ["deathmatch 0; coop 1; maxplayers 4; vr_seat_opts_test 2", "map e1m1"], got, "-flatscreenmode -noudp", "seat_opts_test: [0-9]+ passed")
    found = re.findall(r"seat_opts_test: (PASS|FAIL) (splitprof: .*)", got[g.a.tree])
    t.check(len(found) == 2, "vr_seat_opts_test came to the sighted skins")
    for verdict, what in found:
        t.check(verdict == "PASS", what)


def load_part(g):
    rows = {"textures": r"^\s+textures processed and uploaded \(all\)\s+([\d.]+) ms", "their uploads": r"^\s+textures' uploads \(the .*calls\)\s+([\d.]+) ms",
            "the whole load": r"^vr_startup_times: load 1: ([\d.]+) ms"}
    got = {(tree, r): [] for tree in (g.a.tree, g.a.ref) for r in rows}
    for n in range(7):
        for tree in (g.a.tree, g.a.ref):
            cmd = [qvrtest.find_bash(), qvrtest.KIT + "/run.sh", tree, "-Draw", "-Affinity", "65535", "-Timeout", "100", "-Script", "map e1m1;wait60;vr_startup_times;toggleconsole;quit"]
            cmd += ["-ExtraArgs", g.a.args] if g.a.args and tree == g.a.tree else []
            subprocess.run(cmd, env=dict(os.environ, SLOTS="6", QVR_LANE="11"), capture_output=True, check=False)
            with open("%s/bases/%s/qbase.lane11/qconsole.log" % (qvrtest.KIT, tree), encoding="utf-8", errors="replace") as f:
                text = f.read()
            for r, x in rows.items():
                if n: # (the first of each fills the disk's cache)
                    got[tree, r].append(float((re.findall(x, text, re.M) or ["nan"])[-1]))
    for r in rows:
        a, b = (statistics.median(got[tree, r]) for tree in (g.a.tree, g.a.ref))
        t.check(a <= b, "%s: %.0f ms, OpenGL %.0f (medians of six pairs)" % (r, a, b))


def read(g, tree, k, level=0):
    p = "%s/%s_%s_%d.bin" % (g.out, tree, k, level)
    return open(p, "rb").read() if os.path.exists(p) else b""


def dump(g, kind, name, k, level=0):
    for tree in (g.a.tree, g.a.ref):
        p = "%s/%s_%s_%d.bin" % (g.out, tree, k, level)
        if os.path.exists(p):
            open(p, "wb").close()
    return 'vr_dump %s "%s" %d %s/%%TREE%%_%s_%d.bin' % (kind, name, level, g.out, k, level)


def dumps_part(g):
    # (as many levels as either has: a dump of one too many leaves no file, and both must agree on that)
    lines = ["map e1m1", "wait90"]
    lines += [dump(g, "image", n, k, l) for k, n in enumerate(DUMPS) for l in range(11)]
    for n in ("vs2hub", "qvrday"):
        lines += ["sky " + n, "wait10"] + [dump(g, "image", "gfx/env/" + n, n, l) for l in range(11)]
    g.both(13, lines)
    total = there = 0
    for k, n in [*enumerate(DUMPS), ("vs2hub", "sky vs2hub"), ("qvrday", "sky qvrday")]:
        pairs = [(read(g, g.a.tree, k, l), read(g, g.a.ref, k, l)) for l in range(11)]
        # (three channels there are four here, the last 255)
        pairs = [(a, b"".join(b[i:i + 3] + b"\xff" for i in range(0, len(b), 3)) if a and len(a) * 3 == len(b) * 4 else b) for a, b in pairs]
        bad = ["level %d: %d and %d bytes, %d differ, at most by %d" % (l, len(a), len(b), sum(x != y for x, y in zip(a, b)), max([abs(x - y) for x, y in zip(a, b)] or [0]))
               for l, (a, b) in enumerate(pairs) if a != b]
        if bad or not pairs[0][0]:
            t.check(False, "%s: %s" % (n, "; ".join(bad) or "no such image"))
        there += 1
        total += sum(bool(a) and a == b for a, b in pairs)
    t.check(total > 100, "vr_dump: %d textures, %d levels, byte for byte the reference's" % (there, total))


def nearest(mode, palette):
    """The shader's squared distance from one colour to another (post/palette_init.comp), in double precision."""
    def norm(c):
        c = [x / 255 for x in c]
        if mode == 0:
            return c
        c = [x / 12.92 if x <= 0.04045 else ((x + 0.055) / 1.055) ** 2.4 for x in c]
        if mode == 1:
            return c
        m = ((0.4122214708, 0.5363325363, 0.0514459929), (0.2119034982, 0.6806995451, 0.1073969566), (0.0883024619, 0.2817188376, 0.6299787005))
        c = [math.fsum(x * y for x, y in zip(r, c)) ** (1 / 3) for r in m]
        m = ((0.2104542553, 0.7936177850, -0.0040720468), (1.9779984951, -2.4285922050, 0.4505937099), (0.0259040371, 0.7827717662, -0.8086757660))
        return [math.fsum(x * y for x, y in zip(r, c)) for r in m]

    def dist(at, p):
        gid = (at & 127, at >> 7 & 127, at >> 14)
        a, b = norm([(v << 1) + (v >> 6) for v in gid]), norm([palette[p] >> s & 255 for s in (0, 8, 16)])
        d = [x - y for x, y in zip(a, b)]
        if mode == 1:
            r = (a[0] + b[0]) / 2
            return d[0] ** 2 * (2 + r) + d[1] ** 2 * 4 + d[2] ** 2 * (3 - r)
        return (d[0] * 1.25) ** 2 + d[1] ** 2 + (d[2] * 1.5) ** 2 if mode == 2 else sum(x * x for x in d)
    return dist


def palette_part(g):
    lines = ["map e1m1", "wait30", "r_softemu 1;vid_gamma 0.7;vid_contrast 1.4"]
    for mode in range(3):
        lines += ["r_softemu_metric %d;wait10" % mode, dump(g, "image", "palette lut", "lut%d" % mode)]
    lines += [dump(g, "buffer", "src palette buffer", "source"), dump(g, "buffer", "remapped palette buffer", "remapped"),
              "r_softemu 0;r_softemu_metric -1;vid_gamma 1;vid_contrast 1;wait5"]
    g.both(13, lines)
    for k in ("source", "remapped"):
        a, b = read(g, g.a.tree, k), read(g, g.a.ref, k)
        t.check(len(a) == 1024 and a == b, "the %s palette is the reference's" % k)
    source = read(g, g.a.ref, "source")
    if len(source) != 1024:
        return
    for mode in range(3):
        a, b = read(g, g.a.tree, "lut%d" % mode), read(g, g.a.ref, "lut%d" % mode)
        dist, rest = nearest(mode, struct.unpack("<256I", source)), [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
        off = max([abs(dist(i, a[i]) - dist(i, b[i])) / max(dist(i, a[i]), dist(i, b[i])) for i in rest[:20000]] or [0])
        t.check(len(a) == len(b) == 128 ** 3 and len(rest) < 20000 and off < 1e-5,
                "metric %d: %d of %d nearest colours aren't the reference's; the two are as near, to %.1g of the distance's square" % (mode, len(rest), len(a), off))


def memory_part(g):
    maps, rounds = ["e1m1", "e1m2", "e1m3", "e1m4", "start"], 4
    text = g.alone([x for r in range(rounds) for m in maps for x in ("map " + m, "wait30", "echo ==MAP %s.%d" % (m, r), "vr_vk_memory list")])
    at = {}
    for part in re.split(r"^==MAP ", text, flags=re.M)[1:]:
        m = re.search(r"^vr_vk_memory: (\d+) pieces, (\d+) bytes in use", part, re.M)
        if m:
            at[part.split()[0]] = (int(m.group(1)), int(m.group(2)), collections.Counter(re.findall(r"^  (.*: \d+ bytes)", part, re.M)))
    for m in maps:
        # The first round fills the cache of models, which the game keeps. A thing that comes and goes (one that the game makes at its first use) is no leak: what grows every time is.
        r = [at.get("%s.%d" % (m, k)) for k in range(1, rounds)]
        whole = all(r)
        leak = not whole or any(r[0][k] < r[1][k] < r[2][k] for k in (0, 1)) or max(x[0] for x in r) - min(x[0] for x in r) > 2
        more = (r[2][2] - r[0][2]) + (r[0][2] - r[2][2]) if whole else {}
        t.check(not leak, "memory at %s, each five map changes later: %s%s" % (
            m, "; ".join("%d pieces, %d bytes" % x[:2] for x in r if x), "; came or went: %s" % dict(more.most_common(6)) if more else ""))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parts = {"maps": maps_part, "dumps": dumps_part, "settings": settings_part, "grow": grow_part, "samplers": samplers_part, "palette": palette_part,
             "inplace": inplace_part, "seats": seats_part, "memory": memory_part, "load": load_part}
    p.add_argument("tree")
    p.add_argument("parts", nargs="*", default=[])
    p.add_argument("--ref", default="vkref")
    p.add_argument("--args", default="", help="the tree's further arguments, as --args=-vkmobile")
    p.add_argument("--maps", default="e1m1,e1m3,start")
    p.add_argument("--strict", action="store_true")
    a = p.parse_args()
    unknown = [x for x in a.parts if x not in parts]
    if unknown:
        p.error("no such part: %s" % ", ".join(unknown))
    g = Games(a)
    for x in a.parts or [x for x in parts if x != "load"]:
        parts[x](g)
    return t.verdict()


if __name__ == "__main__":
    sys.exit(main())
