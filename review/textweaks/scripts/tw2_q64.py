"""tw2_q64.py <in.bsp> <out.bsp>: a version 29 map written as a Quake 64 one (each miptex with its `shift` field, the light
as 16-bit RGB), to check that its textures' recorded file offsets hold their texels."""
import struct
import sys

TEXTURES, FACES, LIGHTING = 2, 7, 8
b = open(sys.argv[1], "rb").read()
assert struct.unpack_from("<i", b)[0] == 29
lumps = [list(struct.unpack_from("<ii", b, 4 + 8 * i)) for i in range(15)]
data = [bytearray(b[o : o + n]) for o, n in lumps]

t = data[TEXTURES]
n = struct.unpack_from("<i", t)[0]
ofs = struct.unpack_from("<%di" % n, t, 4)
order = sorted(o for o in ofs if o >= 0) + [len(t)]
new = {}
body = bytearray()
for k, o in enumerate(order[:-1]):
    if o in new:
        continue
    end = order[k + 1] if order[k + 1] > o else next(x for x in order if x > o)
    m = t[o:end]
    while len(body) % 4:
        body.append(0)
    new[o] = 4 + 4 * n + len(body)
    mips = [x + 4 if x else 0 for x in struct.unpack_from("<4I", m, 24)]
    body += m[:24] + struct.pack("<I", 0) + struct.pack("<4I", *mips) + m[40:]
data[TEXTURES] = bytearray(struct.pack("<i%di" % n, n, *[new.get(o, -1) for o in ofs])) + body

f = data[FACES]
for i in range(0, len(f), 20):
    at = struct.unpack_from("<i", f, i + 16)[0]
    if at >= 0:
        struct.pack_into("<i", f, i + 16, at * 2)
light = bytearray()
for v in data[LIGHTING]:
    c = v >> 3
    light += bytes([(c << 3) | (c >> 2), ((c & 3) << 6) | (c << 1)])
data[LIGHTING] = light

out = bytearray(4 + 8 * 15)
out[0:4] = struct.pack("<I", (ord("Q") << 24) | (ord("6") << 16) | (ord("4") << 8) | ord(" "))
for i, d in enumerate(data):
    while len(out) % 4:
        out.append(0)
    struct.pack_into("<ii", out, 4 + 8 * i, len(out), len(d))
    out += d
open(sys.argv[2], "wb").write(out)
print("wrote", sys.argv[2], len(out), "bytes,", len(new), "textures")
