#!/usr/bin/env python3
"""pack_spirv.py -- what pack.py must know of a SPIR-V module: its block, bindings, varyings, which field is sampled as
what, which settings it reads. No SDK needed. As a tool: `pack_spirv.py a.spv` prints it.

A type is ["n", scalar, bits, rows, columns, matrix stride], ["a", count (0: runtime), stride, type] or
["s", name, [[member, offset, type], ...]].
"""
import bisect
import json
import struct
import sys

NAME, MEMBER_NAME, EXT_INST, ENTRY_POINT, EXECUTION_MODE, CAPABILITY = 5, 6, 12, 15, 16, 17
T_VOID, T_BOOL, T_INT, T_FLOAT, T_VECTOR, T_MATRIX, T_IMAGE, T_SAMPLER, T_SAMPLED, T_ARRAY, T_RUNTIME, T_STRUCT, T_POINTER = 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 32
CONSTANT, SPEC_TRUE, SPEC_FALSE, SPEC, SPEC_OP = 43, 48, 49, 50, 52
FUNCTION, PARAMETER, FUNCTION_END, CALL, VARIABLE, TEXEL_POINTER, LOAD, STORE, COPY_MEMORY, CHAIN, CHAIN_IN, ARRAY_LENGTH = 54, 55, 56, 57, 59, 60, 61, 62, 63, 65, 66, 68
DECORATE, MEMBER_DECORATE, SHUFFLE, EXTRACT, COPY_OBJECT, SAMPLED_IMAGE = 71, 72, 79, 81, 83, 86
BITCAST, SELECT, SHIFT_RIGHT, BIT_AND, ATOMIC_LOAD, ATOMIC_STORE, ATOMIC_LAST, PHI, SWITCH, RETURN_VALUE = 124, 169, 194, 199, 227, 228, 242, 245, 251, 254
D_RELAXED, D_SPEC_ID, D_BLOCK, D_ROW_MAJOR, D_ARRAY_STRIDE, D_MATRIX_STRIDE, D_BUILTIN, D_FLAT, D_NONWRITABLE, D_NONREADABLE = 0, 1, 2, 4, 6, 7, 11, 14, 24, 25
D_LOCATION, D_COMPONENT, D_BINDING, D_SET, D_OFFSET = 30, 31, 33, 34, 35
S_CONSTANT, S_INPUT, S_UNIFORM, S_OUTPUT, S_PUSH, S_STORAGE = 0, 1, 2, 3, 9, 12
STAGE = {0: "vert", 4: "frag", 5: "comp"}
# Debug text that no driver needs: OpSourceContinued, OpSource, OpSourceExtension, OpName, OpMemberName, OpString, OpLine, OpNoLine, OpModuleProcessed.
DEBUG = {2, 3, 4, 5, 6, 7, 8, 317, 330}
FORMATS = {0: "", 1: "rgba32f", 2: "rgba16f", 3: "r32f", 4: "rgba8", 6: "rg32f", 7: "rg16f", 8: "r11f_g11f_b10f", 9: "r16f", 11: "rgb10_a2", 13: "rg8", 15: "r8",
           21: "rgba32i", 22: "rgba16i", 24: "r32i", 30: "rgba32ui", 33: "r32ui", 35: "rg32ui", 38: "r16ui", 39: "r8ui"}


def text_at(words, i, end):
    return struct.pack(f"<{end - i}I", *words[i:end]).split(b"\0", 1)[0].decode("utf-8", "replace")


def stripped(data):
    """The module without its names and lines."""
    words = memoryview(data).cast("I")
    out, start, i, n = [data[:20]], 5, 5, len(words)
    while i < n:
        w = words[i]
        if (w & 0xFFFF) in DEBUG:
            out.append(data[start * 4:i * 4])
            start = i + (w >> 16)
        elif (w & 0xFFFF) == FUNCTION:
            break
        i += w >> 16
    out.append(data[start * 4:])
    return b"".join(out)


def rebound(data, places):
    """The module with other bindings for the variables named here: {name: binding}."""
    m, words = Module(data), list(memoryview(data).cast("I"))
    for at in m.starts:
        if words[at] & 0xFFFF == DECORATE and words[at + 2] == D_BINDING and m.names.get(words[at + 1]) in places:
            words[at + 3] = places[m.names[words[at + 1]]]
    return struct.pack(f"<{len(words)}I", *words)


def size_of(t):
    if t[0] == "n":
        return t[2] // 8 * t[3] if t[4] == 1 else t[5] * t[4]
    if t[0] == "a":
        return t[1] * t[2]
    return max((o + size_of(m) for _, o, m in t[2]), default=0)


class Module:
    def __init__(self, data):
        if len(data) < 20 or len(data) % 4 or struct.unpack_from("<I", data)[0] != 0x07230203:
            raise ValueError("not SPIR-V")
        words = struct.unpack(f"<{len(data) // 4}I", data)
        self.words, self.starts = words, []
        self.names, self.members, self.types, self.constants, self.variables = {}, {}, {}, {}, {}
        self.deco, self.mdeco, self.spec, self.result = {}, {}, {}, {}
        self.stores, self.calls, self.params, self.localsize = {}, {}, {}, None
        self.sampled = []  # (sampled image type, image)
        self.version, self.capabilities = [words[1] >> 16 & 255, words[1] >> 8 & 255], []
        reads, called, writes = {}, {}, {}
        entry, here, arg, i, n = None, None, 0, 5, len(words)
        starts, result, deco, mdeco = self.starts, self.result, self.deco, self.mdeco
        while i < n:
            head = words[i]
            count, op = head >> 16, head & 0xFFFF
            if not count or i + count > n:
                raise ValueError("cut or broken module")
            starts.append(i)
            if here is not None:
                if op == LOAD:
                    result[words[i + 2]] = i
                    reads[here].add(words[i + 3])
                elif op == CHAIN or op == CHAIN_IN:
                    result[words[i + 2]] = i
                    reads[here].add(words[i + 3])
                elif op == STORE:
                    self.stores.setdefault(words[i + 1], []).append(words[i + 2])
                    writes[here].add(words[i + 1])
                elif op == CALL:
                    called[here].add(words[i + 3])
                    self.calls.setdefault(words[i + 3], []).append(words[i + 4:i + count])
                    reads[here].update(words[i + 4:i + count])
                elif op == PARAMETER:
                    self.params[words[i + 2]] = (here, arg)
                    arg += 1
                elif op == FUNCTION_END:
                    here = None
                elif op in (BIT_AND, COPY_OBJECT, SELECT, PHI, BITCAST, SHIFT_RIGHT):
                    result[words[i + 2]] = i
                elif op == SAMPLED_IMAGE:
                    self.sampled.append((words[i + 1], words[i + 3]))
                elif op in (TEXEL_POINTER, ARRAY_LENGTH):
                    result[words[i + 2]] = i
                    reads[here].add(words[i + 3])
                elif op == ATOMIC_STORE:
                    writes[here].add(words[i + 1])
                elif ATOMIC_LOAD <= op <= ATOMIC_LAST:
                    (reads if op == ATOMIC_LOAD else writes)[here].add(words[i + 3])
                elif op == COPY_MEMORY:
                    writes[here].add(words[i + 1])
                    reads[here].add(words[i + 2])
            elif op == FUNCTION:
                here, arg = words[i + 2], 0
                reads[here], called[here], writes[here] = set(), set(), set()
            elif op == NAME:
                self.names[words[i + 1]] = text_at(words, i + 2, i + count)
            elif op == MEMBER_NAME:
                self.members.setdefault(words[i + 1], {})[words[i + 2]] = text_at(words, i + 3, i + count)
            elif op == DECORATE:
                deco.setdefault(words[i + 1], {})[words[i + 2]] = words[i + 3] if count > 3 else True
            elif op == MEMBER_DECORATE:
                mdeco.setdefault(words[i + 1], {}).setdefault(words[i + 2], {})[words[i + 3]] = words[i + 4] if count > 4 else True
            elif T_VOID <= op <= T_POINTER:
                self.types[words[i + 1]] = (op, words[i + 2:i + count])
            elif op == CONSTANT:
                self.constants[words[i + 2]] = words[i + 3]
            elif op in (SPEC, SPEC_TRUE, SPEC_FALSE):
                self.spec[words[i + 2]] = words[i + 3] if op == SPEC else int(op == SPEC_TRUE)
            elif op == SPEC_OP:
                result[words[i + 2]] = i
            elif op == VARIABLE:
                self.variables[words[i + 2]] = (words[i + 1], words[i + 3])
            elif op == ENTRY_POINT:
                self.stage, entry = STAGE[words[i + 1]], words[i + 2]
            elif op == CAPABILITY:
                self.capabilities.append(words[i + 1])
            elif op == EXECUTION_MODE and words[i + 2] == 17:
                self.localsize = list(words[i + 3:i + 6])
            i += count
        reach, todo = set(), [entry]
        while todo:
            f = todo.pop()
            if f not in reach:
                reach.add(f)
                todo.extend(called[f])
        self.live, self.written = set(), set()
        for f in reach:
            self.live.update(v for p in reads[f] if (v := self.root(p)) is not None)
            self.written.update(v for p in writes[f] if (v := self.root(p)) is not None)
        self.live |= self.written

    def root(self, pointer):
        """The global variable behind a pointer, or None."""
        while pointer not in self.variables:
            at = self.result.get(pointer)
            if at is None or (self.words[at] & 0xFFFF) not in (CHAIN, CHAIN_IN, TEXEL_POINTER, COPY_OBJECT):
                return None
            pointer = self.words[at + 3]
        return pointer

    def d(self, id_, decoration, default=None):
        return self.deco.get(id_, {}).get(decoration, default)

    def pointee(self, variable):
        return self.types[self.variables[variable][0]][1][1]

    def type_of(self, t, stride=0):
        op, w = self.types[t]
        if op in (T_INT, T_FLOAT, T_BOOL):
            return ["n", "float" if op == T_FLOAT else "bool" if op == T_BOOL else "int" if w[1] else "uint", w[0] if w else 32, 1, 1, 0]
        if op == T_VECTOR:
            inner = self.type_of(w[0])
            return ["n", inner[1], inner[2], w[1], 1, 0]
        if op == T_MATRIX:
            inner = self.type_of(w[0])
            return ["n", inner[1], inner[2], inner[3], w[1], stride]
        if op == T_ARRAY:
            return ["a", self.constants.get(w[1], 0), self.d(t, D_ARRAY_STRIDE, 0), self.type_of(w[0], stride)]
        if op == T_RUNTIME:
            return ["a", 0, self.d(t, D_ARRAY_STRIDE, 0), self.type_of(w[0], stride)]
        if op == T_STRUCT:
            names, places = self.members.get(t, {}), self.mdeco.get(t, {})
            return ["s", self.names.get(t, ""), [[names.get(k, f"member{k}"), places.get(k, {}).get(D_OFFSET, 0), self.type_of(m, places.get(k, {}).get(D_MATRIX_STRIDE, 0))]
                                                 for k, m in enumerate(w)]]
        raise ValueError(f"type {op} in a block")

    # What an index into the table was made from: a set of (field, element or -1), with None for whatever is no field of the block.
    def origins(self, value, seen):
        if value in seen:
            return set()
        seen.add(value)
        if value in self.constants:
            return set()
        if value in self.params:
            f, k = self.params[value]
            return set().union(*(self.origins(a[k], seen) for a in self.calls.get(f, [])))
        at = self.result.get(value)
        if at is None:
            return {None}
        w, op = self.words, self.words[at] & 0xFFFF
        if op in (BIT_AND, SHIFT_RIGHT, COPY_OBJECT, BITCAST):
            return self.origins(w[at + 3], seen) | (self.origins(w[at + 4], seen) if op == BIT_AND else set())
        if op == SELECT:
            return self.origins(w[at + 4], seen) | self.origins(w[at + 5], seen)
        if op == PHI:
            return set().union(*(self.origins(w[k], seen) for k in range(at + 3, at + (w[at] >> 16), 2)))
        if op == LOAD:
            return self.origins_behind(w[at + 3], seen)
        return {None}

    def origins_behind(self, pointer, seen):
        if pointer in self.params:
            f, k = self.params[pointer]
            out = set()
            for a in self.calls.get(f, []):
                out |= self.origins_behind(a[k], seen)
            return out | self.stored(pointer, seen)
        at = self.result.get(pointer)
        if at is None:  # a variable: of a function's own, or a varying
            return self.stored(pointer, seen) if pointer not in self.variables else {None}
        base = self.words[at + 3]
        if base in self.variables and self.d(self.pointee(base), D_BLOCK) and self.names.get(self.pointee(base)) == "QvrBlock":
            index = self.words[at + 4:at + (self.words[at] >> 16)]
            member = self.members[self.pointee(base)][self.constants[index[0]]]
            element = self.constants.get(index[1], -1) if len(index) == 2 else -1
            return {(member, element)} if len(index) <= 2 else {None}
        return {None}

    def stored(self, pointer, seen):
        key = ("stored", pointer)
        if key in seen:
            return set()
        seen.add(key)
        return set().union(*(self.origins(v, seen) for v in self.stores.get(pointer, [])))

    def constant_mask(self, id_, shift=0):
        """Which bits of a specialisation constant are read: all of them where it isn't plain to see."""
        words, mask, i = self.words, 0, 5
        every = (0xFFFFFFFF << shift) & 0xFFFFFFFF
        while True:
            try:
                i = words.index(id_, i)
            except ValueError:
                return mask
            at = self.starts[bisect.bisect_right(self.starts, i) - 1]
            place, op = i - at, words[at] & 0xFFFF
            i += 1
            if op == SPEC_OP:
                if place < 4:
                    continue
                op, place = words[at + 3], place - 1
            elif op <= CONSTANT or op in (SPEC, SPEC_TRUE, SPEC_FALSE, DECORATE, MEMBER_DECORATE, VARIABLE, FUNCTION, SHUFFLE, LOAD, 246, 247, 248, 249) or 86 <= op <= 107:
                continue  # numbers and labels that only look like it
            if (op == STORE and place == 2) or op == RETURN_VALUE:
                mask |= every
                continue
            if place < 3 or (op == EXTRACT and place > 3) or (op == SWITCH and place > 1):
                continue
            first = at + (4 if (words[at] & 0xFFFF) == SPEC_OP else 3)
            other = words[first + 1] if words[first] == id_ else words[first]
            if op == BIT_AND and other in self.constants:
                mask |= (self.constants[other] << shift) & 0xFFFFFFFF
            elif op == SHIFT_RIGHT and words[first] == id_ and other in self.constants:
                mask |= self.constant_mask(words[at + 2], shift + self.constants[other])
            else:
                mask |= every

    def image_of(self, type_id):
        """(kind, number, flags) of an image type: kind 2d, array, cube, 3d, tile."""
        op, w = self.types[type_id]
        if op == T_SAMPLED:
            op, w = self.types[w[0]]
        inner = self.type_of(w[0])
        dim, depth, arrayed, ms = w[1:5]
        kind = {1: "array" if arrayed else "2d", 2: "3d", 3: "cube", 5: "texels", 6: "tile"}.get(dim, f"dimension {dim}")
        return [kind, inner[1], (["ms"] if ms else []) + (["shadow"] if depth == 1 else [])]

    def reflect(self):
        out = dict(stage=self.stage, inputs=[], outputs=[], bindings=[], block=None, textures=[], loose=[], settings=0, planes=0, flipped=False, constants=[], relaxed=0,
                   localsize=self.localsize, tables=False, version=self.version, capabilities=self.capabilities)
        out["relaxed"] = sum(1 for m in self.deco.values() if D_RELAXED in m)
        for v, (t, storage) in self.variables.items():
            name, inner = self.names.get(v, ""), self.pointee(v)
            live = v in self.live
            if storage in (S_INPUT, S_OUTPUT):
                if self.d(v, D_BUILTIN) is not None:
                    pass
                elif self.types[inner][0] == T_STRUCT and any(D_BUILTIN in m for m in self.mdeco.get(inner, {}).values()):
                    pass  # gl_PerVertex
                else:
                    out["inputs" if storage == S_INPUT else "outputs"].append(
                        dict(name=name, location=self.d(v, D_LOCATION), component=self.d(v, D_COMPONENT, 0), type=self.type_of(inner), flat=bool(self.d(v, D_FLAT)), live=live))
            elif storage == S_PUSH:
                out["block"] = dict(type=self.type_of(inner), big=False, live=live)
            elif storage in (S_CONSTANT, S_UNIFORM, S_STORAGE):
                b = dict(set=self.d(v, D_SET, 0), binding=self.d(v, D_BINDING, 0), name=name, live=live)
                op, w = self.types[inner]
                b["count"] = 1
                if storage == S_CONSTANT and op in (T_ARRAY, T_RUNTIME):
                    b["count"] = self.constants[w[1]] if op == T_ARRAY else 0
                    inner = w[0]
                    op, w = self.types[inner]
                if storage == S_CONSTANT:
                    if op == T_SAMPLER:
                        b["what"] = "sampler"
                    else:
                        kind, number, flags = self.image_of(inner)
                        b.update(kind=kind, number=number, flags=flags, what="tile" if kind == "tile" else "sampled" if op == T_SAMPLED else "store" if w[5] == 2 else "table")
                        if b["what"] == "store":
                            b.update(format=FORMATS.get(w[6], str(w[6])), reads=not self.d(v, D_NONREADABLE), writes=not self.d(v, D_NONWRITABLE))
                else:
                    b.update(name=self.names.get(inner, name), type=self.type_of(inner), what="buffer" if storage == S_STORAGE else "uniform", writes=v in self.written)
                    b["readonly"] = all(D_NONWRITABLE in self.mdeco.get(inner, {}).get(k, {}) for k in range(len(w)))
                    if b["name"] == "QvrBlock":
                        out["block"] = dict(type=b["type"], big=True, live=live)
                out["bindings"].append(b)
        used = {}
        # A depth compare shows at the sampled image's type alone: its sampler is QvrSmpShadow's.
        compared = {self.words[self.result[image] + 3] for t, image in self.sampled if image in self.result and self.types[self.types[t][1][0]][1][2] == 1}
        for at in self.starts:
            op = self.words[at] & 0xFFFF
            if op not in (CHAIN, CHAIN_IN):
                continue
            base = self.words[at + 3]
            if base in self.variables and self.d(base, D_SET) == 1 and self.d(base, D_BINDING) == 0:
                inner = self.types[self.pointee(base)][1][0]
                out["tables"] = True
                kind, number, flags = self.image_of(inner)
                if self.words[at + 2] in compared:
                    flags.append("shadow")
                for origin in self.origins(self.words[at + 4], set()):
                    if origin is None:
                        used.setdefault(None, set()).add(kind)
                    else:
                        used.setdefault(origin[0], set()).add((kind, number, tuple(flags)))
        out["textures"] = [[f, sorted([list(k[:2]) + [list(k[2])] for k in kinds])] for f, kinds in used.items() if f is not None]
        out["loose"] = sorted(used.get(None, ()))
        for id_ in self.spec:
            n = self.d(id_, D_SPEC_ID)
            mask = self.constant_mask(id_)
            if n == 0:
                out["planes"] = mask
            elif n == 1:
                out["settings"] = mask
            elif n == 2:
                out["flipped"] = mask != 0
            elif n is not None:
                out["constants"].append([n, self.names.get(id_, "")])
        return out


def reflect(data):
    return Module(data).reflect()


if __name__ == "__main__":
    for path in sys.argv[1:]:
        with open(path, "rb") as f:
            print(json.dumps(reflect(f.read()), indent=1))
