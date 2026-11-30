"""gen_q_glapi.py [--check]: writes Quake/q_glapi.h, the OpenGL API the engine uses, out of SDL2's SDL_opengl.h and
SDL_opengl_glext.h (Windows/SDL2/include): only the GL enums, types, PFN...PROC typedefs and GL 1.x prototypes that
the engine's sources name (Quake/, Quake/vr/; not the third-party folders), in the headers' order, plus what those
refer to. q_gl.h includes it instead of SDL_opengl.h (15k lines, SDL_config.h, ~20 ms in each of the 256 files that
reach q_gl.h: includes13). A file that starts using a GL name the header lacks fails to compile (undeclared): rerun
this script and commit Quake/q_glapi.h. --check: exit 1 if the committed header is out of date (qvr_checks)."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
SDL_INC = os.path.join(TREE, "Windows", "SDL2", "include")
OUT = os.path.join(TREE, "Quake", "q_glapi.h")
SCAN_SKIP = {os.path.normcase(os.path.join(TREE, "Quake", p)) for p in ("thirdparty", os.path.join("vr", "external"))}
NAME = re.compile(r"\b(?:GL_\w+|gl[A-Z]\w*|PFNGL\w+|GL[a-z]\w*|GLDEBUGPROC\w*)\b")
DEFINE = re.compile(r"^#define\s+(GL_\w+)(\s.*)?$")
TYPEDEF_NAME = re.compile(r"(\w+)\s*\)?\s*(?:\(.*\))?\s*;\s*(?:/\*.*\*/)?\s*$")
PFN_NAME = re.compile(r"\(\s*APIENTRYP\s+(\w+)\s*\)|\(\s*APIENTRY\s*\*\s*(\w+)\s*\)")


def parse(path, start_marker, items, defined):
    """Items in order: (kind, name, text, conditional). Follows #ifndef GL_* guards (the version / extension blocks),
    skips #ifdef GL_GLEXT_PROTOTYPES (glext's prototypes: the engine loads those through PFN pointers) and marks what is
    under any other condition (the generator refuses to emit those)."""
    with open(path, encoding="utf-8") as fh:
        lines = fh.read().split("\n")
    i = next(n for n, l in enumerate(lines) if start_marker in l)
    if lines[i].strip().startswith("#endif"):
        i += 1
    # block comments out, keeping the line numbers
    lines = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), "\n".join(lines), flags=re.S).split("\n")
    stack = []  # "on" / "off" / "unknown"
    pending = None
    while i < len(lines):
        raw = lines[i]
        line = re.sub(r"/\*.*?\*/", "", raw).strip()  # (one-line comments: "glEnableClientState(...);  /* 1.1 */")
        i += 1
        if pending is not None:
            pending.append(line)
            if line.endswith(";"):
                text = " ".join(pending)
                m = re.search(r"(gl\w+)\s*\(", text)
                if "off" not in stack:
                    items.append(("proto", m.group(1), text, "unknown" in stack))
                pending = None
            continue
        if line.startswith("#"):
            d = line[1:].strip()
            if d.startswith("ifndef"):
                name = d.split()[1]
                if name.startswith("GL_") and name not in ("GL_GLEXT_LEGACY",):
                    stack.append("off" if name in defined else "on")
                else:
                    stack.append("unknown")
            elif d.startswith("ifdef") or d.startswith("if"):
                name = d.split()[1] if len(d.split()) > 1 else ""
                stack.append("off" if name == "GL_GLEXT_PROTOTYPES" else "unknown")
            elif d.startswith("else") or d.startswith("elif"):
                if stack and stack[-1] in ("on", "off"):
                    stack[-1] = "off" if stack[-1] == "on" else "unknown"
            elif d.startswith("endif"):
                if not stack:
                    return
                stack.pop()
            elif d.startswith("define"):
                m = DEFINE.match("#" + d)
                if m and "off" not in stack:
                    defined.add(m.group(1))
                    items.append(("define", m.group(1), "#define %s%s" % (m.group(1), (m.group(2) or "").rstrip()),
                                  "unknown" in stack))
            continue
        if "off" in stack:
            continue
        if line.startswith("GLAPI "):
            pending = [line]
            if line.endswith(";"):
                pending = None
                m = re.search(r"(gl\w+)\s*\(", line)
                items.append(("proto", m.group(1), line, "unknown" in stack))
            continue
        if line.startswith("typedef "):
            m = PFN_NAME.search(line)
            if m:
                name = m.group(1) or m.group(2)
            else:
                m = TYPEDEF_NAME.search(line)
                name = m.group(1)
            items.append(("typedef", name, re.sub(r"\s+/\*.*\*/\s*$", "", line), "unknown" in stack))


def used_names():
    names = set()
    for root, dirs, files in os.walk(os.path.join(TREE, "Quake")):
        if os.path.normcase(root) in SCAN_SKIP:
            dirs[:] = []
            continue
        for f in files:
            if not f.endswith((".c", ".h", ".cpp", ".hpp", ".inc")) or f == "q_glapi.h":
                continue
            with open(os.path.join(root, f), encoding="utf-8", errors="replace") as fh:
                names.update(NAME.findall(fh.read()))
    return names


KHRONOS = """\
/* khrplatform.h's types, for the 64-bit targets (Windows x64: LLP64; Android arm64: LP64), as the compiler's own
   <stdint.h> spells them (clang's predefined __INT64_TYPE__ etc.) */
typedef signed char khronos_int8_t;
typedef unsigned char khronos_uint8_t;
typedef signed short int khronos_int16_t;
typedef unsigned short int khronos_uint16_t;
typedef __INT32_TYPE__ khronos_int32_t;
typedef __UINT32_TYPE__ khronos_uint32_t;
typedef __INT64_TYPE__ khronos_int64_t;
typedef __UINT64_TYPE__ khronos_uint64_t;
#if defined(_WIN64)
typedef signed long long int khronos_intptr_t;
typedef unsigned long long int khronos_uintptr_t;
typedef signed long long int khronos_ssize_t;
typedef unsigned long long int khronos_usize_t;
#else
typedef signed long int khronos_intptr_t;
typedef unsigned long int khronos_uintptr_t;
typedef signed long int khronos_ssize_t;
typedef unsigned long int khronos_usize_t;
#endif
typedef float khronos_float_t;
"""


def generate():
    items = []
    defined = set()
    parse(os.path.join(SDL_INC, "SDL_opengl.h"), "#define GL_VERSION_1_1", items, defined)
    parse(os.path.join(SDL_INC, "SDL_opengl_glext.h"), "#endif /* __khrplatform_h_ */", items, defined)
    by_name = {}
    for it in items:
        by_name.setdefault(it[1], it)
    want = {n for n in used_names() if n in by_name}
    # what the wanted items refer to (types in signatures, macros in macro values)
    todo = list(want)
    while todo:
        n = todo.pop()
        for ref in NAME.findall(by_name[n][2].split(None, 2)[-1] if by_name[n][0] == "define" else by_name[n][2]):
            if ref in by_name and ref not in want:
                want.add(ref)
                todo.append(ref)
    bad = sorted(n for n in want if by_name[n][3])
    if bad:
        sys.exit("gen_q_glapi: names under a platform condition in SDL_opengl*.h: %s" % ", ".join(bad))
    out = []
    emitted = set()
    for kind, name, text, _ in items:
        if name in want and name not in emitted:
            emitted.add(name)
            out.append(text)
    head = [
        "/* Quake/q_glapi.h: GENERATED by Misc/quakevr/includes/gen_q_glapi.py; do not edit (rerun the script). */",
        "/* The OpenGL API the engine names, out of SDL2's SDL_opengl.h / SDL_opengl_glext.h (Mesa's gl.h, Khronos'",
        "   glext.h, MIT-style licences: see those headers): %d of their declarations. Included by q_gl.h, which" % len(out),
        "   defines GLAPI / GLAPIENTRY / APIENTRY as SDL_opengl.h did. */",
        "#ifndef Q_GLAPI_H",
        "#define Q_GLAPI_H",
        "/* the real GL headers' guards: a later SDL_opengl.h or GL/gl.h adds nothing. Not khrplatform.h's: EGL/egl.h",
        "   (Android) needs its KHRONOS_APICALL; its khronos_* typedefs are the same types as these below. */",
        "#define __gl_h_",
        "#define __gl_glext_h_",
        "#define __glext_h_",
        "#ifdef __cplusplus",
        'extern "C" {',
        "#endif",
        KHRONOS.rstrip("\n"),
    ]
    tail = ["#ifdef __cplusplus", "}", "#endif", "#endif /* Q_GLAPI_H */", ""]
    return "\n".join(head + out + tail)


text = generate()
if "--check" in sys.argv[1:]:
    try:
        with open(OUT, encoding="utf-8", newline="") as fh:
            cur = fh.read().replace("\r\n", "\n")
    except OSError:
        cur = ""
    if cur != text:
        sys.exit("gen_q_glapi: Quake/q_glapi.h is out of date: run py -3 Misc/quakevr/includes/gen_q_glapi.py")
    print("gen_q_glapi: up to date")
else:
    with open(OUT, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text)
    print("gen_q_glapi: wrote %s (%d lines)" % (OUT, text.count("\n")))
