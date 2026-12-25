#!/usr/bin/env python3
"""spirv_reflect.py -- what a SPIR-V module of one entry point asks of a pipeline: its live resources, vertex inputs,
fragment outputs, push constants and specialization constants. For the probes' tools (pipelines_pack.py); no SDK needed.

Live means what Vulkan calls statically used: some instruction names the variable in a function that main() can reach,
whatever the branches say. A layout made from these is right for the module and leaves out what the text only declares.
"""
import re
import struct

# SPIR-V's numbers, as far as they are needed here.
OP_NAME, OP_MEMBER_NAME = 5, 6
OP_ENTRY_POINT, OP_TYPE_BOOL, OP_TYPE_INT, OP_TYPE_FLOAT, OP_TYPE_VECTOR, OP_TYPE_MATRIX = 15, 20, 21, 22, 23, 24
OP_TYPE_IMAGE, OP_TYPE_SAMPLER, OP_TYPE_SAMPLED_IMAGE, OP_TYPE_ARRAY, OP_TYPE_RUNTIME_ARRAY, OP_TYPE_STRUCT, OP_TYPE_POINTER = 25, 26, 27, 28, 29, 30, 32
OP_CONSTANT, OP_SPEC_CONSTANT_TRUE, OP_SPEC_CONSTANT_FALSE, OP_SPEC_CONSTANT = 43, 48, 49, 50
OP_FUNCTION, OP_FUNCTION_END, OP_FUNCTION_CALL, OP_VARIABLE, OP_DECORATE, OP_MEMBER_DECORATE = 54, 56, 57, 59, 71, 72
SPEC_ID, BLOCK, BUFFER_BLOCK, ARRAY_STRIDE, MATRIX_STRIDE, BUILT_IN, LOCATION, BINDING, DESCRIPTOR_SET, OFFSET = 1, 2, 3, 6, 7, 11, 30, 33, 34, 35
INPUT, UNIFORM, OUTPUT, PUSH_CONSTANT, STORAGE_BUFFER = 1, 2, 3, 9, 12
STAGES = {0: "vert", 4: "frag", 5: "comp"}

# Which operand words (counted behind the opcode's own) are pointers, for the instructions that can take a global variable.
POINTERS = {61: (2,), 62: (0, 1), 63: (0, 1), 64: (0, 1), 65: (2,), 66: (2,), 67: (2,), 68: (2,), 70: (2,), 60: (2,), 83: (2,),
            **{op: (2,) for op in (227, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242)}, 228: (0,)}


def text_of(words):
    return struct.pack(f"<{len(words)}I", *words).split(b"\0", 1)[0].decode("utf-8", "replace")


class Module:
    def __init__(self, data):
        if len(data) < 20 or struct.unpack("<I", data[:4])[0] != 0x07230203:
            raise ValueError("not SPIR-V")
        words = struct.unpack(f"<{len(data) // 4}I", data)
        self.types, self.constants, self.variables, self.decorations, self.members = {}, {}, {}, {}, {}
        self.spec, self.stage, entry = {}, None, None
        self.names, self.member_names = {}, {}
        functions, called, used, here = [], {}, {}, None
        i = 5
        while i < len(words):
            count, op = words[i] >> 16, words[i] & 0xFFFF
            if count == 0 or i + count > len(words):
                raise ValueError("cut or broken module")
            w = words[i + 1:i + count]
            if op == OP_ENTRY_POINT:
                self.stage, entry = STAGES[w[0]], w[1]
            elif op == OP_NAME:
                self.names[w[0]] = text_of(w[1:])
            elif op == OP_MEMBER_NAME:
                self.member_names.setdefault(w[0], {})[w[1]] = text_of(w[2:])
            elif op == OP_DECORATE:
                self.decorations.setdefault(w[0], {})[w[1]] = w[2] if len(w) > 2 else True
            elif op == OP_MEMBER_DECORATE:
                self.members.setdefault(w[0], {}).setdefault(w[1], {})[w[2]] = w[3] if len(w) > 3 else True
            elif OP_TYPE_BOOL <= op <= OP_TYPE_POINTER:
                self.types[w[0]] = (op, w[1:])
            elif op in (OP_CONSTANT, OP_SPEC_CONSTANT):
                self.constants[w[1]] = w[2]
            if op in (OP_SPEC_CONSTANT, OP_SPEC_CONSTANT_TRUE, OP_SPEC_CONSTANT_FALSE):
                self.spec[w[1]] = w[2] if op == OP_SPEC_CONSTANT else int(op == OP_SPEC_CONSTANT_TRUE)
            if op == OP_FUNCTION:
                here = w[1]
                functions.append(here)
                called[here], used[here] = set(), set()
            elif op == OP_FUNCTION_END:
                here = None
            elif op == OP_VARIABLE and here is None:
                self.variables[w[1]] = (w[0], w[2])
            elif here is not None:
                if op == OP_FUNCTION_CALL:
                    called[here].add(w[2])
                    used[here].update(w[3:])  # (a pointer handed over counts as used)
                elif op in POINTERS:
                    used[here].update(w[k] for k in POINTERS[op] if k < len(w))
            i += count
        reach, todo = set(), [entry]
        while todo:
            f = todo.pop()
            if f not in reach:
                reach.add(f)
                todo.extend(called.get(f, ()))
        self.functions, self.reached = len(functions), len(reach)
        self.live = {v for f in reach for v in used.get(f, ()) if v in self.variables}

    def pointee(self, variable):
        return self.types[self.types[self.variables[variable][0]][1][1]]

    def of(self, variable, decoration):
        return self.decorations.get(variable, {}).get(decoration)

    def bindings(self):
        """[(set, binding, type, count)]: Vulkan's descriptor type by a short name; count 0 is a runtime array."""
        out = []
        for v in self.live:
            group = self.of(v, DESCRIPTOR_SET)
            if group is None:
                continue
            storage = self.variables[v][1]
            type_id = self.types[self.variables[v][0]][1][1]
            op, w = self.types[type_id]
            count = 1
            while op in (OP_TYPE_ARRAY, OP_TYPE_RUNTIME_ARRAY):
                count = count * self.constants[w[1]] if op == OP_TYPE_ARRAY else 0
                type_id = w[0]
                op, w = self.types[type_id]
            if op == OP_TYPE_SAMPLED_IMAGE:
                kind = "texel" if self.types[w[0]][1][1] == 5 else "sampled"  # (dimension 5: a buffer)
            elif op == OP_TYPE_IMAGE:
                kind = "tile" if w[1] == 6 else "texelstore" if w[1] == 5 else "store" if w[5] == 2 else "image"
            elif op == OP_TYPE_SAMPLER:
                kind = "sampler"
            elif storage == STORAGE_BUFFER or BUFFER_BLOCK in self.decorations.get(type_id, {}):
                kind = "ssbo"
            else:
                kind = "ubo"
            out.append((group, self.of(v, BINDING) or 0, kind, count))
        return sorted(out)

    def bytes_of(self, type_id, stride=None):
        """A type's size with the module's own offsets and strides."""
        op, w = self.types[type_id]
        if op in (OP_TYPE_INT, OP_TYPE_FLOAT):
            return w[0] // 8
        if op == OP_TYPE_VECTOR:
            return self.bytes_of(w[0]) * w[1]
        if op == OP_TYPE_MATRIX:
            return (stride or 16) * w[1]
        if op == OP_TYPE_ARRAY:
            return self.decorations[type_id][ARRAY_STRIDE] * self.constants[w[1]]
        if op == OP_TYPE_STRUCT:
            m = self.members.get(type_id, {})
            return max((m[k][OFFSET] + self.bytes_of(t, m[k].get(MATRIX_STRIDE)) for k, t in enumerate(w)), default=0)
        raise ValueError(f"no size for type {op}")

    def block_type(self, group, binding):
        """The struct behind a descriptor, live or only declared."""
        for v in self.variables:
            if self.of(v, DESCRIPTOR_SET) == group and (self.of(v, BINDING) or 0) == binding:
                return self.types[self.variables[v][0]][1][1]
        raise KeyError(f"no set {group} binding {binding}")

    def push_type(self):
        return next(self.types[t][1][1] for t, storage in self.variables.values() if storage == PUSH_CONSTANT)

    def place(self, type_id, path):
        """(offset, scalar kind) of a member by its name's path: "LightTweak", "Lights[2].origin", "Ambient[0][3]"."""
        offset = 0
        for name, index in re.findall(r"(\w+)(?![\w\]])|\[(\d+)\]", path):
            op, w = self.types[type_id]
            if name:
                k = next((k for k, n in self.member_names.get(type_id, {}).items() if n == name), None)
                if k is None:
                    raise KeyError(f"no member {name} in {path}")
                offset += self.members[type_id][k][OFFSET]
                type_id = w[k]
            elif op in (OP_TYPE_ARRAY, OP_TYPE_RUNTIME_ARRAY):
                offset += int(index) * self.decorations[type_id][ARRAY_STRIDE]
                type_id = w[0]
            elif op in (OP_TYPE_VECTOR, OP_TYPE_MATRIX):
                offset += int(index) * (4 if op == OP_TYPE_VECTOR else 16)
                type_id = w[0]
        op, w = self.types[type_id]
        while op in (OP_TYPE_VECTOR, OP_TYPE_MATRIX, OP_TYPE_ARRAY, OP_TYPE_RUNTIME_ARRAY):
            op, w = self.types[w[0]]
        return offset, "float" if op == OP_TYPE_FLOAT else "int" if op == OP_TYPE_INT and w[1] else "uint"

    def push_bytes(self):
        """The end of the push constant block, live or not (0: none)."""
        ends = [self.bytes_of(self.types[t][1][1]) for t, storage in self.variables.values() if storage == PUSH_CONSTANT]
        return max(ends, default=0)

    def interface(self, storage):
        """[(location, scalar, components, bits)] of the inputs or outputs with a location, declared ones too."""
        out = []
        for v, (t, where) in self.variables.items():
            location = self.of(v, LOCATION)
            if where != storage or location is None:
                continue
            type_id = self.types[t][1][1]
            op, w = self.types[type_id]
            count = 1
            if op == OP_TYPE_ARRAY:
                count = self.constants[w[1]]
                op, w = self.types[w[0]]
            columns = 1
            if op == OP_TYPE_MATRIX:
                columns = w[1]
                op, w = self.types[w[0]]
            size = 1
            if op == OP_TYPE_VECTOR:
                size = w[1]
                op, w = self.types[w[0]]
            scalar = "float" if op == OP_TYPE_FLOAT else "int" if w[1] else "uint"
            for k in range(count * columns):
                out.append((location + k, scalar, size, w[0]))
        return sorted(out)

    def builtins(self, storage):
        return sorted(self.of(v, BUILT_IN) for v, (_, where) in self.variables.items()
                      if where == storage and self.of(v, BUILT_IN) is not None)

    def spec_constants(self):
        """{constant_id: default}"""
        return {self.of(k, SPEC_ID): value for k, value in self.spec.items() if self.of(k, SPEC_ID) is not None}
