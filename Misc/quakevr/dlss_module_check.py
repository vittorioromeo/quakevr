"""dlss_module_check.py <qvr_dlss.dll> -- the DLSS module is only our code (dlssgpl, docs/vr-port/TEMPORAL.md 3.3b).

Reads the DLL's PE import table and prints one line per imported DLL; fails when any import is NVIDIA's (nv*, *ngx*)
or when the file carries the NGX SDK library's own strings (a build that linked nvsdk_ngx_*.lib). Prints
"dlss_module_check: OK (<n> imports: ...)" or "dlss_module_check: FAIL <why>"; exit 0/1. No dumpbin needed.
"""
import struct
import sys

# Strings only NVIDIA's NGX static library puts in a binary (its source path and its loader's log lines)
SDK_MARKERS = [b"nvsdk_ngx_vk_lib", b"nvsdk_ngx_d3d12_lib", b"NGXCore not found next to the application", b"Loaded NGXCore from path"]


def imports(data):
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe:pe + 4] != b"PE\0\0":
        raise ValueError("not a PE file")
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    optsize = struct.unpack_from("<H", data, pe + 20)[0]
    opt = pe + 24
    magic = struct.unpack_from("<H", data, opt)[0]
    ddir = opt + (112 if magic == 0x20B else 96)
    imp_rva = struct.unpack_from("<I", data, ddir + 8)[0]
    secs = []
    for i in range(nsec):
        s = opt + optsize + 40 * i
        vsize, va, rawsize, rawptr = struct.unpack_from("<IIII", data, s + 8)
        secs.append((va, max(vsize, rawsize), rawptr))

    def off(rva):
        for va, size, raw in secs:
            if va <= rva < va + size:
                return rva - va + raw
        raise ValueError("rva outside the sections")

    names = []
    d = off(imp_rva)
    while True:
        name_rva = struct.unpack_from("<I", data, d + 12)[0]
        if not name_rva:
            break
        o = off(name_rva)
        names.append(data[o:data.index(b"\0", o)].decode("ascii"))
        d += 20
    return names


def main():
    data = open(sys.argv[1], "rb").read()
    names = imports(data)
    bad = [n for n in names if n.lower().startswith("nv") or "ngx" in n.lower()]
    markers = [m.decode() for m in SDK_MARKERS if m in data]
    if bad or markers:
        print("dlss_module_check: FAIL NVIDIA imports %s, NGX SDK strings %s" % (bad, markers))
        return 1
    print("dlss_module_check: OK (%d imports: %s)" % (len(names), ", ".join(names)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
