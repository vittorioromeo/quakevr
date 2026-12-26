#!/usr/bin/env python3
"""Proof (c) of shader_same.py: a stage of the old texts and its new form run on the same made-up inputs, on lavapipe in WSL (probe/probe_same.cpp).

shader_same.py --run calls this. Each input has a value made from its name on both sides (shader_same.py's RENAMED), a seed and an eye, so the two forms
get the same numbers wherever they keep them: blocks, buffers, vertices, varyings, and textures by their names. A fragment stage paints 16 x 16 pixels, of a
vertex stage 48 vertices are captured, a compute stage runs 2 x 2 groups; what comes out (colours, depth, captured outputs, buffers, storage images)
is compared by name.
"""
import collections, functools, hashlib, math, os, re, struct, subprocess, sys

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(1, HERE + "/probe")
import shader_same as same

SIZE, VERTICES, ELEMENTS, TABLE = 16, 48, 64, 128
plain_kind = (1, False, 0, 0, False, "float", 0)  # a picture
F32, U32, I32, D32 = 109, 107, 108, 126  # VkFormat: four floats, four uints, four ints, depth
STORES = {0: (F32, 16), 1: (F32, 16), 2: (97, 8), 3: (100, 4), 4: (37, 4), 5: (38, 4), 6: (103, 8), 7: (83, 4), 8: (122, 4), 9: (76, 2), 11: (64, 4), 13: (16, 2), 15: (9, 1), 30: (U32, 16), 31: (95, 8), 32: (41, 4), 33: (98, 4), 35: (101, 8), 38: (74, 2), 39: (13, 1),
          21: (I32, 16), 24: (99, 4)}  # SPIR-V's image formats: (VkFormat, its bytes)
CLEAR = struct.pack("<4f", *[12345.0] * 4)


class Skip(Exception):
    pass


def number(*what):
    return int.from_bytes(hashlib.blake2b(repr(what).encode(), digest_size=8).digest(), "little")


class Values:
    """What an input is, by its name on both sides."""
    def __init__(self, seed, view, eyed, handles):
        self.seed, self.view, self.eyed, self.handles = seed, view, eyed, handles
        self.word = functools.lru_cache(None)(self.word)

    def word(self, name, scalar, element, eye):
        if name in ("SECOND WORD", "NOTHING", "ZERO", "THE DRAW"):
            return 0
        if name == "ONE":
            return 0x3F800000
        if name == "THE LAYER":
            return struct.unpack("<I", struct.pack("<f", self.view))[0] if scalar == "float" else self.view
        if name in self.handles:
            return self.handles[name]
        r = number(self.seed, name, element, eye)
        if scalar == "float":
            kind, x = r % 16, (r >> 8) % 20001 / 10000 - 1
            x = (0.0, 1.0, 2.0, 0.5)[kind] if kind < 4 else abs(x) if kind < 10 else x * (1, 1, 8, 200)[number(self.seed, name.rsplit(".", 1)[0]) % 4]
            return struct.unpack("<I", struct.pack("<f", x))[0]
        if re.search(r"[Ff]lags|[Mm]ask|[Bb]its", name):
            return (r >> 8) & (r >> 24) & 0xFFFFFFFF
        return (r >> 8) % 8


def fields(m, t, name, at, row=False):
    """The numbers of a block: (name, element of its array, scalar, byte), an array's first ELEMENTS."""
    op, a = m.types[t]
    if op in (20, 21, 22):
        yield name, 0, m.scalar(t), at
    elif op == 23:
        for i in range(a[1]):
            yield f"{name}.{i}", 0, m.scalar(t), at + 4 * i
    elif op == 24:
        for i in range(a[1]):
            for j in range(m.types[a[0]][1][1]):
                yield f"{name}[{i}].{j}", 0, "float", at + (row * i + (not row) * j) * 4 + (row * j + (not row) * i) * 16
    elif op in (28, 29):
        n, stride = m.values[a[1]][2][0] if op == 28 else ELEMENTS, m.decor[t].get(6, 16)
        if m.types[a[0]][0] == 30 or op == 29:
            for i in range(min(n, ELEMENTS)):
                for x, _, s, p in fields(m, a[0], f"{name}[#0]", at + i * stride, row):
                    yield x, i + 1, s, p
        else:
            for i in range(min(n, 4 * ELEMENTS)):
                yield from ((x, 0, s, p) for x, _, s, p in fields(m, a[0], f"{name}[{i}]", at + i * stride, row))
    elif op == 30:
        for i, x in enumerate(a):
            d, member = m.memberdecor[t, i], m.members.get((t, i), i)
            yield from fields(m, x, f"{name}.{member}" if name else str(member), at + d.get(35, 0), 4 in d)


def size_of(m, t):
    op, a = m.types[t]
    if op == 28:
        return m.values[a[1]][2][0] * m.decor[t].get(6, 16)
    if op == 29:
        return ELEMENTS * m.decor[t].get(6, 16)
    if op == 30:
        return max((m.memberdecor[t, i].get(35, 0) + size_of(m, x) for i, x in enumerate(a)), default=0)
    if op == 24:
        return a[1] * 16
    return 4 * len(m.leaves(t))


EYED = re.compile(r"(QvrViewProj|QvrEyePos|FrameViewProj|FrameEyePos|Mvps|Eyes)\[(\d)\]")


class Side:
    """One form of the stage: what it needs, and where what comes out of it lies."""
    def __init__(self, code, rename):
        self.code, self.m, self.rename = code, same.Module(code), functools.lru_cache(None)(rename)
        self.canon = same.Canon(self.m, rename, True)
        self.kinds = {}  # name of a texture's number -> its image type
        for k, t in self.canon.sampled.values():
            said = self.canon.said.get(k)
            if isinstance(said, str) and self.m.types[t][0] != 26:
                self.kinds[re.sub(r"\[#-?\d+\]", "[#0]", said)] = self.image(t)

    def image(self, t):
        """(dim, depth, arrayed, many samples, stored, scalar, format)"""
        t = self.m.types[t][1][0] if self.m.types[t][0] == 27 else t
        a = self.m.types[t][1]
        return a[1], a[2] == 1, a[3], a[4], a[5] == 2, self.m.scalar(a[0]), a[6]

    def variables(self):
        for v, (t, storage) in sorted(self.m.globals.items()):
            yield v, self.m.names.get(v, ""), storage, self.m.types[t][1][1], self.m.decor[v]


class Job:
    def __init__(self):
        self.lines, self.reads = [], []


class Batch:
    """The jobs of one run of the probe and the bytes that they read."""
    def __init__(self, folder):
        self.folder, self.data, self.lines, self.jobs, self.images, self.where, self.shaders = folder, bytearray(), [], [], {}, {}, set()
        os.makedirs(folder, exist_ok=True)

    def put(self, data):
        key = hashlib.sha1(data).digest()
        if key not in self.where:
            self.data += b"\0" * (-len(self.data) % 16)
            self.where[key] = len(self.data)
            self.data += data
        return self.where[key]

    def shader(self, code):
        name = hashlib.sha1(code).hexdigest()[:16] + ".spv"
        if name not in self.shaders:
            with open(f"{self.folder}/{name}", "wb") as f:
                f.write(code)
            self.shaders.add(name)
        return name

    def image(self, name, kind, seed, view, fresh=None):
        """The number of an image with this name's texels; of an array each layer has its own, and one that is none has the view's."""
        dim, shadow, arrayed, many, stored, scalar, fmt = kind
        key = (name, kind, seed, view, fresh)
        if key in self.images:
            return self.images[key]
        if dim not in (1, 2, 3):
            raise Skip(f"{name}: a kind of image that the probe does not make")
        layers = (6 if dim == 3 else 1) * (4 if arrayed else 1)
        depth = 8 if dim == 2 else 1
        texels, size = [], 16
        if stored:
            if fmt not in STORES:
                raise Skip(f"{name}: a storage format that the probe does not know ({fmt})")
            vk, size = STORES[fmt] if fmt or scalar == "float" else (U32 if scalar == "uint" else I32, 16)
        else:
            vk, size = (D32, 4) if shadow else ({"float": F32, "uint": U32, "int": I32}[scalar], 16)
        count, far = 1 if many else SIZE * SIZE * depth, 200 if vk == F32 and number(seed, name) % 4 == 0 else 1  # (some hold distances)
        if vk in (F32, U32, I32, D32, 98, 99, 100, 101, 103):  # (another format starts empty)
            for l in range(layers):
                l = l if arrayed else (view * 6 + l if dim == 3 else view)
                w = struct.unpack(f"<{4 * count}I", b"".join(hashlib.blake2b(repr((seed, name, l, i)).encode(), digest_size=64).digest() for i in range(count // 4 + 1))[:16 * count])
                w = [x for i in range(count) for x in w[4 * i:4 * i + size // 4]]
                texels.append(struct.pack(f"<{len(w)}f", *((x >> 8) / (1 << 24) * far for x in w)) if scalar == "float" else struct.pack(f"<{len(w)}I", *((x & x >> 7 & x >> 13) if scalar == "uint" else x % 8 for x in w)))
            data = b"".join(texels)
        else:
            data = bytes(size * count * layers)
        self.lines.append(f"image {dim} {vk} {SIZE} {depth} {layers} {4 if many else 1} {int(bool(arrayed))} {int(stored)} {self.put(data)} {len(data)}")
        self.images[key] = len(self.images)
        return self.images[key]

    def add(self, sdk, side, stage, values, common):
        """One side's job; its reads are [(kind of output, name, scalar, where)]."""
        m, seed, view = side.m, values.seed, values.view
        lines, reads, tables, vertices, colours, outs = [], [], {}, [], [], []
        code, patch = side.code, {}

        def bound(set_, binding, kind, count):
            tables.setdefault((set_, binding), f"table {set_} {binding} {kind} {count}")

        def words(t, name):
            size = size_of(m, t)
            data = bytearray((size + 15) // 16 * 16)
            for raw, element, scalar, at in fields(m, t, name, 0):
                n = side.rename(raw)
                eye = e[2] if (e := EYED.search(raw)) else str(view) if n.split("[")[0].split(".")[0] in values.eyed else ""
                struct.pack_into("<I", data, at, values.word(n, scalar, element, eye))
            return bytes(data)
        for v, name, storage, t, d in side.variables():
            op, a = m.types[t]
            set_, binding = d.get(34, 0), d.get(33, 0)
            if storage == 9:
                data = words(t, "")
                lines.append(f"push {self.put(data)} {len(data)}")
            elif storage in (2, 12) and op == 30:
                data = words(t, "")
                written = storage == 12 and not all(24 in m.memberdecor[t, i] for i in range(len(a))) and 24 not in d
                bound(set_, binding, "uniform" if storage == 2 and 3 not in m.decor[t] else "buffer", 1)
                lines.append(f"buffer {set_} {binding} {len(data)} {self.put(data)} {int(written)}")
                if written:
                    reads.append(("buffer", len(data), [(side.rename(n) + f"@{e}", s, p) for n, e, s, p in fields(m, t, "", 0)]))
            elif storage == 0:
                count = 1
                if op in (28, 29):
                    count = m.values[a[1]][2][0] if op == 28 else TABLE
                    t = a[0]
                    op, a = m.types[t]
                if op == 26:
                    bound(set_, binding, "sampler", max(count, 64))
                    continue
                kind = side.image(t)
                if kind[0] == 6:
                    raise Skip("it reads the tile")
                bound(set_, binding, "storage" if kind[4] else "combined" if op == 27 else "sampled", count)
                if name.startswith("QvrT") and count > 1:  # the table: all that has a number, where the kind is the entry's
                    lines += [f"item {set_} {binding} {i} {self.image(n, k, seed, view)}" for i, (n, k) in common.items() if i < count and (op != 27 or k == plain_kind)]
                else:
                    n = side.rename(name)
                    i = self.image(n, kind, seed, view, len(self.jobs) if kind[4] else None)
                    lines.append(f"item {set_} {binding} 0 {i}")
                    if kind[4] and 24 not in d:
                        size = STORES[kind[6]][1]
                        reads.append(("image", size * SIZE * SIZE * (8 if kind[0] == 2 else 4 if kind[2] else 1), n))
                        lines.append(f"readimage {i}")
            elif storage in (1, 3) and 11 not in d and not (op == 30 and any(11 in m.memberdecor[t, i] for i in range(len(a)))):
                raw = name[4:] if name.startswith("qvr_") else name
                (vertices if storage == 1 else outs).append((d.get(30, 0), d.get(31, 0), side.rename(raw), t, d, v, raw))
            elif storage == 3 and op == 30:
                for i in range(len(a)):
                    if m.memberdecor[t, i].get(11) in (0, 3) and stage == "vert":
                        outs.append((None, i, {0: "gl_Position", 3: "gl_ClipDistance"}[m.memberdecor[t, i][11]], a[i], d, t, ""))
            elif storage == 3 and d.get(11) == 22:
                pass  # (the depth is read of every fragment stage: a discarded pixel leaves none)
        if stage == "vert":
            stride, data, attributes = 0, [], []
            for loc, comp, name, t, d, _, raw in vertices:
                leaves = m.leaves(t)
                if m.types[t][0] not in (20, 21, 22, 23):
                    raise Skip(f"{name}: a vertex input that is no vector")
                scalar = m.scalar(t)
                attributes.append(f"attribute {loc} {({'float': 100, 'uint': 98, 'int': 99}[scalar]) + 3 * (len(leaves) - 1)} {stride}")
                data.append([(side.rename(raw + x), scalar) for x in leaves])
                stride += 4 * len(leaves)
            flat = [x for l in data for x in l]
            block = b"".join(struct.pack("<I", values.word(n, s, i + 1, "")) for i in range(VERTICES) for n, s in flat)
            lines += attributes + [f"vertices {stride} {self.put(block or bytes(16))} {len(block) or 16}"]
            offset, got, wanted = 0, [], []
            for loc, comp, name, t, d, v, raw in outs:
                n = len(m.leaves(t))
                got += [(side.rename(raw + x) if raw else name + x, m.scalar(t), offset + 4 * i) for i, x in enumerate(m.leaves(t))]
                wanted.append((v, comp if loc is None else None, offset))
                offset += 4 * n
            code = captured(code, wanted, offset)
            lines += [f"capture {offset}", f"shader vert {self.shader(code)}"]
            reads.insert(0, ("capture", offset * VERTICES, (offset, got)))
        elif stage == "frag":
            text, k, block = ["#version 460", "layout(set = 4, binding = 0, std430) readonly buffer V { uint v[]; };"], 0, []
            body = ["void main()", "{", "\tint at = gl_VertexIndex * STRIDE;", "\tgl_Position = vec4(gl_VertexIndex == 1 ? 3.0 : -1.0, gl_VertexIndex == 2 ? 3.0 : -1.0, 0.5, 1.0);"]
            for loc, comp, name, t, d, _, raw in vertices:
                leaves, scalar = m.leaves(t), m.scalar(t)
                kind = m.type_name(t)
                if m.types[t][0] not in (20, 21, 22, 23):
                    raise Skip(f"{name}: an input that is no vector")
                how = "flat " if 14 in d else "noperspective " if 13 in d else ""
                text.append(f"layout(location = {loc}, component = {comp}) {how}out {kind} o{k};")
                cast = {"float": "uintBitsToFloat", "uint": "uint", "int": "int"}[scalar]
                body.append(f"\to{k} = {kind}({', '.join(f'{cast}(v[at + {k + i}])' for i in range(len(leaves)))});")
                block += [(side.rename(raw + x), scalar) for x in leaves]
                k += len(leaves)
            data = b"".join(struct.pack("<I", values.word(n, s, 100 + i, "")) for i in range(3) for n, s in block) or bytes(16)
            bound(4, 0, "buffer", 1)
            lines.append(f"buffer 4 0 {len(data)} {self.put(data)} 0")
            source = "\n".join(text + body + ["}"]).replace("STRIDE", str(max(k, 1)))

            def made():
                path = f"{self.folder}/pass.{os.getpid()}.vert"
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(source)
                same.tool(sdk, "glslang", "-V", "--target-env", "vulkan1.1", "-S", "vert", "-o", path + ".spv", path)
                with open(path + ".spv", "rb") as f:
                    return f.read()
            lines.append(f"shader vert {self.shader(same.cached(same.STATE['out'], 'P' + source, made))}")
            lines.append("depth")
            reads.append(("depth", 4 * SIZE * SIZE, None))
            colour = {}
            for loc, comp, name, t, d, v, raw in outs:
                loc += 4 * d.get(32, 0)  # blending's second source: a target of its own here
                if d.get(32, 0):
                    patch[v] = loc
                colour.setdefault(loc, []).append((side.rename(raw), m.scalar(t), comp, len(m.leaves(t))))
            for loc, l in sorted(colour.items()):
                lines.append(f"colour {loc} { {'float': F32, 'uint': U32, 'int': I32}[l[0][1]]}")
                reads.append(("colour", 16 * SIZE * SIZE, l))
            lines.append(f"shader frag {self.shader(second_source(code, patch) if patch else code)}")
        else:
            lines.append(f"shader comp {self.shader(code)}")
        self.lines += [f"job {len(self.jobs)}", *tables.values(), *lines, "end"]
        self.jobs.append(sorted(reads, key=lambda r: ("colour", "depth", "capture", "buffer", "image").index(r[0])))

    def run(self):
        """The bytes that came out, a list a job."""
        import build_probe
        program = build_probe.build("same", "linux")
        for name, data in (("data.bin", self.data), ("jobs.txt", "\n".join(self.lines + [""]).encode())):
            with open(f"{self.folder}/{name}", "wb") as f:
                f.write(data)
        jobs, first = [], 0
        while first < len(self.jobs):  # (a job that doesn't end is left out, and the rest go on behind it)
            r = subprocess.run(["wsl", "-d", build_probe.WSL, "--cd", build_probe.wsl_path(self.folder), "--", "env", "VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json", "LP_NUM_THREADS=1", "timeout", "900",
                                build_probe.wsl_path(program), "--with=robustBufferAccess", "--shaders=.", "--json=results.jsonl", f"--first={first}"], capture_output=True, stdin=subprocess.DEVNULL)
            with open(f"{self.folder}/said.txt", "wb") as f:
                f.write(r.stdout + r.stderr)
            with open(f"{self.folder}/out.bin", "rb") as f:
                out, at = f.read(), 0
            for reads in self.jobs[first:]:
                size = sum(x[1] for x in reads)
                if at + size > len(out):
                    break
                jobs.append([])
                for read in reads:
                    jobs[-1].append(out[at:at + read[1]])
                    at += read[1]
            first = len(jobs)
            if first < len(self.jobs):
                if b"has not finished" not in r.stderr + r.stdout:
                    raise same.Bad(f"probe_same ended with {r.returncode} in job {first} of {len(self.jobs)}; see {self.folder}/said.txt")
                jobs.append(None)
                first += 1
        return jobs


def captured(code, wanted, stride):
    """A vertex stage whose outputs transform feedback writes: [(variable, or block and its member, byte)]."""
    w = list(same.words_of(code))
    i, out, marks = 5, [], []
    entry = next(w[j + 2] for j in heads(w) if w[j] & 0xFFFF == 15)
    for v, member, at in wanted:
        for what, x in ((36, 0), (37, stride), (35, at)):
            marks += [4 << 16 | 71, v, what, x] if member is None else [5 << 16 | 72, v, member, what, x]
    said = False
    out = w[:5] + [2 << 16 | 17, 53]
    for i in heads(w):
        n, op = w[i] >> 16, w[i] & 0xFFFF
        if op == 71 and not said:
            out, said = out + marks, True
        out += w[i:i + n]
        if op == 15:
            out += [3 << 16 | 16, entry, 11]
    return struct.pack(f"<{len(out)}I", *out)


def second_source(code, places):
    w = list(same.words_of(code))
    for i in heads(w):
        if w[i] & 0xFFFF == 71 and w[i + 1] in places and w[i + 2] in (30, 32):
            w[i + 3] = places[w[i + 1]] if w[i + 2] == 30 else 0
    return struct.pack(f"<{len(w)}I", *w)


def heads(w):
    i = 5
    while i < len(w):
        yield i
        i += w[i] >> 16


def numbers(reads, blobs):
    """What came out by name: {(output, place): (scalar, word)}"""
    out = {}
    for (kind, _, what), data in zip(reads, blobs):
        if kind == "colour":
            w = struct.unpack(f"<{len(data) // 4}I", data)
            for name, scalar, comp, n in what:
                for p in range(SIZE * SIZE):
                    for i in range(n):
                        out[f"{name}.{i}", p] = scalar, w[4 * p + comp + i]
        elif kind == "depth":
            out.update({("gl_FragDepth", p): ("float", x) for p, x in enumerate(struct.unpack(f"<{SIZE * SIZE}I", data))})
        elif kind == "capture":
            stride, fields_ = what
            out.update({(name, v): (scalar, struct.unpack_from("<I", data, v * stride + at)[0]) for v in range(VERTICES) for name, scalar, at in fields_})
        elif kind == "buffer":
            out.update({(name, at): (scalar, struct.unpack_from("<I", data, at)[0]) for name, scalar, at in what})
        else:
            out.update({(what, p): ("bytes", data[p:p + 4]) for p in range(0, len(data), 4)})
    return out


def apart(a, b):
    """How far two numbers are from each other: 0 the very same, inf no way near."""
    if a == b:
        return 0.0
    if a[0] != "float" or b[0] != "float":
        return math.inf
    x, y = (struct.unpack("<f", struct.pack("<I", w[1]))[0] for w in (a, b))
    if math.isnan(x) and math.isnan(y) or x == y:
        return 0.0
    return abs(x - y) / max(1.0, abs(x), abs(y)) if math.isfinite(x) and math.isfinite(y) else math.inf


NEAR = 1e-5  # of the greater of the two and 1: a multiplication by 1 that is written out


def prove(pairs, out, folder, seeds=4, quiet=False):
    """Runs both sides of [(pair, stage)]; returns (the wrong ones, how many were compared, how many said nothing, [why one was left out])."""
    if not same.STATE or same.STATE["new"].folder != folder:
        same.start(out, folder)
    old, new, sdk = same.STATE["old"], same.STATE["new"], same.STATE["sdk"]
    batch, tests, left = Batch(f"{out}/run{os.getpid()}"), [], []
    for pair, stage in pairs:
        f, d = pair.files[stage]
        try:
            def made(big):
                return same.new_stage(new, out, sdk, {"vert": "vs", "frag": "fs", "comp": "cs"}[stage], new.list_file(pair.program, stage), pair.defines, same.word_of(new, pair.settings), pair.quest, big)
            texts = {"o": same.old_program(old, sdk, pair.files)[stage], "n": made(False)}
            m = same.Module(texts["n"])
            if any(storage == 9 and size_of(m, m.types[t][1][1]) > 128 for t, storage in m.globals.values()):
                texts["n"] = made(True)  # (as pack.py does it)
            sides = {}
            for view in (0, 1) if stage != "comp" else (0,):
                arrays = ["WORLD_ARRAYS"] if pair.defines.get("WORLD_ARRAYS", "0") != "0" else []
                for x in "on":
                    sides[x] = Side(same.optimised(out, sdk, same.with_view(texts[x], view)), same.undone(x, f, pair.program, *arrays))
                if view and {"PortalScene", "LightClusters"} & {n for x in "on" for n in [*sides[x].kinds, *(sides[x].rename(v[1]) for v in sides[x].variables())]}:
                    continue  # (the second eye's half of an image: (b) says that the place is the right one)
                kinds = {**sides["o"].kinds, **sides["n"].kinds}
                fields_ = {sides[x].rename(raw) for x in "on" for _, _, storage, t, _ in sides[x].variables() if storage in (1, 2, 9, 12) for raw in names_of(sides[x], t, _)}
                fields_ |= {sides[x].rename((v[1][4:] if v[1].startswith("qvr_") else v[1]) + l) for x in "on" for v in sides[x].variables() if v[2] == 1 for l in sides[x].m.leaves(v[3])}
                handles = {n: 16 + i | (1 << 20 if kinds[n][1] or sides["o"].kinds.get(n, kinds[n])[1] else 0) for i, n in enumerate(sorted(n for n in kinds if n in fields_ or n in sides["n"].kinds))}
                plain = plain_kind
                common = {i: (f"table {i}", plain) for i in range(16)} | {i & 0xFFFFF: (n, (kinds[n][0], bool(i >> 20), *kinds[n][2:])) for n, i in handles.items()}
                loose = {n for x in "on" for n in names_all(sides[x]) if re.search(r"(?:^|\.)(?:tex|fullbright|normalmap|specularmap)$|_textures?(?:\.\d)?$|Textures\[\d\]$", n)}
                handles.update({n: same_number(n) for n in loose if n not in handles})
                eyed = {sides["n"].rename(raw).split("[")[0].split(".")[0] for raw in raw_names(sides["n"]) if EYED.search(raw)}
                for seed in range(seeds):
                    values = Values(seed, view, eyed, handles)
                    before = (len(batch.lines), len(batch.jobs))
                    try:
                        for x in "on":
                            batch.add(sdk, sides[x], stage, values, common)
                    except Skip:
                        del batch.lines[before[0]:], batch.jobs[before[1]:]
                        raise
                    tests.append((pair, stage, view, seed))
        except (Skip, same.Bad) as e:
            left.append(f"{f} in {pair.name()}: {str(e)[:200]}")
    if not tests:
        return [], 0, [], left, 0.0
    results = batch.run()
    wrong, compared, far = [], 0, 0.0
    shown = collections.defaultdict(set)
    for i, (pair, stage, view, seed) in enumerate(tests):
        name = f"{pair.files[stage][0]} in {pair.name()}"
        ends = [results[2 * i + x] is not None for x in (0, 1)]
        if not all(ends):
            (wrong if any(ends) else left).append(f"{name}, eye {view}, inputs {seed}: " + ("only one of the two came to an end" if any(ends) else "neither comes to an end on them"))
            continue
        a, b = (numbers(batch.jobs[2 * i + x], results[2 * i + x]) for x in (0, 1))
        both = [k for k in a if k in b]
        compared += len(both)
        shown[name].update((k[0], a[k]) for k in both[::7])
        off = [(apart(a[k], b[k]), k) for k in both]
        far = max([far, *(x for x, _ in off if x <= NEAR)])
        if not both or (bad := [(x, k) for x, k in off if x > NEAR]):
            wrong.append(f"{name}, eye {view}, inputs {seed}: " + (f"{len(bad)} of {len(both)} numbers differ, {bad[0][1]}: {a[bad[0][1]]} and {b[bad[0][1]]}" if both else "nothing came out on both sides"))
    return wrong, compared, [n for n, l in shown.items() if len(l) == len({k for k, _ in l})], left, far


def names_of(side, t, _):
    return [n for n, e, _, _ in fields(side.m, t, "", 0) if e < 2] if side.m.types[t][0] == 30 else []


def raw_names(side):
    return [n for _, _, storage, t, _ in side.variables() if storage in (2, 9, 12) for n in names_of(side, t, _)]


def names_all(side):
    return {side.rename(n) for n in raw_names(side)} | {side.rename((v[1][4:] if v[1].startswith("qvr_") else v[1]) + l) for v in side.variables() if v[2] == 1 for l in side.m.leaves(v[3])}


def same_number(name):
    return number(name) % 16
