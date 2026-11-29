#!/usr/bin/env python3
"""qc_image.py <progs.dat> <out.cpp> [--full] [--flavour tests|release] -- the built-in progs image (QC_TO_CPP.md section 6, step 2): the server's
progs as C++ data, so PR_LoadProgs builds the server's VM from the engine itself (vr_qc_builtin_progs, 1 by default in
the C++ build; vr_qccpp.cpp VR_QCCpp_BuiltinProgs) with no progs.dat on disk: the same globals' initial values,
strings, function, field and global definitions (saves, MP, the engine's name lookups and spawn by classname
unchanged), and progs.dat's own CRC (qcpp_image_crc: the save header's "progs %04x", the server's welcome line).

Stripped (qcvm.nobytecode; QC_TO_CPP.md section 9): the statements only the interpreter runs are left out (16.6 MB ->
3.6 MB: 29,373 of 840,046 statements kept). Kept, in their order: statement 0, every function's first (a frame
function's OP_STATE), and every statement with an operand that is a frame function's global (a def of type function
whose first statement is an OP_STATE) or holds a ".mdl" string's offset -- a superset of what
vr_mdldequant.cpp's loops read (stateOf, buildQcLoops: the operands naming a model or a frame function, by function),
so its loops are the same. Each function's first_statement is renumbered to its kept statement; the sections after the
statements move down. --full: progs.dat's bytes as they are (the interpreter can run them).

Run by the C++ build (ironwail.vcxproj QvrQcCppImage, after the QuakeC compile; Misc/cmake/QuakeC.cmake); rewrites the
file only when its text changed.
"""
import binascii
import os
import struct
import sys

HDR = 60          # dprograms_t: 15 ints
EXT = 32          # dprograms_ext_t: 8 ints after it (FTE's version 7)
SECONDARY32 = 0x65167402  # PROG_SECONDARYVERSION32 (pr_comp.h)
EV_FUNCTION = 6
DEF_SAVEGLOBAL = 1 << 15
MAX_QPATH = 64
OP_STATE = 60      # (pr_comp.h)


def strip(data):
    """progs.dat's bytes without the statements only the interpreter needs (see the module's comment); None: kept
    whole (not FTE's 32-bit version 7: our progs always is)."""
    h = list(struct.unpack_from("<15i", data, 0))
    (version, _crc, ofs_st, num_st, ofs_gd, num_gd, _ofs_fd, _num_fd, ofs_fn, num_fn, ofs_str, num_str,
     ofs_gl, num_gl, _entityfields) = h
    if version != 7 or len(data) < HDR + EXT:
        return None
    ext = list(struct.unpack_from("<8i", data, HDR))
    if ext[6] or ext[7] != SECONDARY32:
        return None
    strings = data[ofs_str:ofs_str + num_str]
    gl = struct.unpack_from("<%di" % num_gl, data, ofs_gl)
    interesting = bytearray(num_gl)
    for g, v in enumerate(gl):  # a ".mdl" string's offset (the start of a string, as buildQcLoops tests)
        if 0 < v < num_str and strings[v - 1] == 0:
            end = strings.find(b"\0", v)
            s = strings[v:end if end >= 0 else num_str]
            if 5 <= len(s) < MAX_QPATH and s[-4:].lower() == b".mdl":
                interesting[g] = 1
    funcs = [list(struct.unpack_from("<7i8B", data, ofs_fn + f * 36)) for f in range(num_fn)]
    for d in range(num_gd):  # a frame function's global def (its first statement an OP_STATE: stateOf)
        typ, ofs, _name = struct.unpack_from("<IIi", data, ofs_gd + d * 12)
        if (typ & ~DEF_SAVEGLOBAL) == EV_FUNCTION and ofs < num_gl and 0 < gl[ofs] < num_fn:
            first = funcs[gl[ofs]][0]
            if 0 < first < num_st and struct.unpack_from("<I", data, ofs_st + first * 16)[0] == OP_STATE:
                interesting[ofs] = 1
    keep = bytearray(num_st)
    keep[0] = 1
    for fn in funcs:
        if 0 < fn[0] < num_st:
            keep[fn[0]] = 1
    for s in range(1, num_st):
        if not keep[s]:
            _op, a, b, c = struct.unpack_from("<4I", data, ofs_st + s * 16)
            if (a < num_gl and interesting[a]) or (b < num_gl and interesting[b]) or (c < num_gl and interesting[c]):
                keep[s] = 1
    newidx = [0] * num_st
    out_st = bytearray()
    n = 0
    for s in range(num_st):
        if keep[s]:
            newidx[s] = n
            out_st += data[ofs_st + s * 16:ofs_st + s * 16 + 16]
            n += 1
    delta = (num_st - n) * 16
    tail_from = ofs_st + num_st * 16
    body = bytearray(data[:ofs_st]) + out_st + bytearray(data[tail_from:])

    def moved(o):
        return o - delta if o >= tail_from else o

    h[3] = n
    for i in (4, 6, 8, 10, 12):  # ofs_globaldefs, ofs_fielddefs, ofs_functions, ofs_strings, ofs_globals
        h[i] = moved(h[i])
    for i in (0, 1, 2, 4):  # ofsfiles, ofslinenums, ofsbodylessfuncs, ofs_types
        if ext[i]:
            ext[i] = moved(ext[i])
    struct.pack_into("<15i", body, 0, *h)
    struct.pack_into("<8i", body, HDR, *ext)
    for f, fn in enumerate(funcs):
        if 0 < fn[0] < num_st:
            struct.pack_into("<i", body, h[8] + f * 36, newidx[fn[0]])
    return bytes(body), n, num_st


def main():
    src, dst = sys.argv[1], sys.argv[2]
    full = "--full" in sys.argv[3:]
    with open(src, "rb") as fh:
        data = fh.read()
    crc = binascii.crc_hqx(data, 0xFFFF)  # CRC_Block (crc.c: CCITT, 0xffff, no final xor)
    stripped = None if full else strip(data)
    note = "whole (the interpreter can run it)"
    if stripped:
        image, kept, total = stripped
        note = "stripped: %d of %d statements kept" % (kept, total)
    else:
        image = data
    size = len(image)
    pad = image + b"\0" * (-size % 4)
    words = struct.unpack("<%dI" % (len(pad) // 4), pad)
    # the flavour the build compiled (--flavour tests|release, the vcxproj's QvrQcFlavour: "release" is -DQVR_NO_TESTS,
    # no QC tests): vr_qc_cpp_info prints it, Android/check_apk.sh release looks for "qvr-qc-flavour:release"
    args = sys.argv[3:]
    flavour = args[args.index("--flavour") + 1] if "--flavour" in args else "tests"
    out = ["// Generated by Misc/quakevr/qc_convert/qc_image.py from progs.dat: do not edit.",
           "// The built-in progs image (vr_qc_builtin_progs; vr_qccpp.cpp VR_QCCpp_BuiltinProgs): %s." % note,
           "extern const char qcpp_image_flavour[] = \"qvr-qc-flavour:%s\";" % flavour,
           "extern const unsigned qcpp_image_crc = %du; // progs.dat's CRC (%d bytes)" % (crc, len(data)),
           "extern const int qcpp_image_stripped = %d;" % (1 if stripped else 0),
           "extern const unsigned qcpp_image_size = %du;" % size,
           "extern const unsigned qcpp_image_words[%d] = {" % len(words)]
    for i in range(0, len(words), 12):
        out.append(",".join("0x%x" % w for w in words[i:i + 12]) + ",")
    out.append("};")
    text = "\n".join(out) + "\n"
    what = "qc_image: %s (%d bytes from progs.dat's %d, CRC %04x, %s flavour; %s)" % (dst, size, len(data), crc, flavour, note)
    if os.path.exists(dst):
        with open(dst, encoding="ascii") as fh:
            if fh.read() == text:
                print(what.replace("qc_image: ", "qc_image: unchanged ", 1))
                return 0
    with open(dst, "w", encoding="ascii", newline="\n") as fh:
        fh.write(text)
    print(what.replace("qc_image: ", "qc_image: written ", 1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
