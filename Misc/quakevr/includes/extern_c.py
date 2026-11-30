"""extern_c.py [--apply] [headers...]: gives engine headers their own C linkage guard, so that a C++ file (the VR module)
can include them directly instead of through vr/vr_engine.hpp's `extern "C" { #include "quakedef.h" }`:

    #ifdef __cplusplus
    extern "C" {
    #endif
    ...
    #ifdef __cplusplus
    }
    #endif

The opening goes after the header's leading preprocessor block (include guard, #includes, macros, at #if depth 0), so
its own #includes stay outside; the closing before the include guard's #endif (or at the end with #pragma once). A
header that the VR module used to get only inside vr_engine.hpp's extern "C" is therefore declared exactly as before.
Skipped: headers that already have an `extern "C" {` around everything, and the third-party ones. Default headers:
quakedef.h's (nested includes expanded). Prints what it would change, then a summary line."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
Q = os.path.join(TREE, "Quake")
THIRD = {"stb_image.h", "stb_image_write.h", "miniz.h", "lodepng.h", "jsmn.h", "filenames.h", "anorms.h",
         "anorm_dots.h", "gl_warp_sin.h", "strl_fn.h", "platform.h"}
OPEN = "#ifdef __cplusplus{nl}extern \"C\" {{{nl}#endif{nl}"
CLOSE = "#ifdef __cplusplus{nl}}}{nl}#endif{nl}"


def read(p):
    with open(p, encoding="utf-8", errors="replace", newline="") as fh:
        return fh.read()


def expand(name, seen, order):
    p = os.path.join(Q, name)
    if name in seen or not os.path.exists(p):
        return
    seen.add(name)
    for m in re.finditer(r'^\s*#\s*include\s*"([^"/]+\.h)"', read(p), re.M):
        expand(m.group(1), seen, order)
    order.append(name)


def wrap(text):
    """The text with the guard, or None when it cannot place it."""
    nl = "\r\n" if "\r\n" in text else "\n"
    lines = text.splitlines(keepends=True)
    i = 0
    depth = 0
    in_comment = False
    last_ok = None  # index after which the opening goes (a line at depth 0)
    guard = None
    pragma_once = False
    cont = False
    while i < len(lines):
        s = lines[i].strip()
        if cont:  # a continued preprocessor line
            cont = s.endswith("\\")
            i += 1
            if not cont and depth == 0:
                last_ok = i
            continue
        if in_comment:
            if "*/" in s:
                in_comment = False
                rest = s.split("*/", 1)[1].strip()
                if rest:
                    break
            i += 1
            continue
        if not s or s.startswith("//"):
            i += 1
            continue
        if s.startswith("/*"):
            if "*/" not in s[2:]:
                in_comment = True
            elif s.split("*/", 1)[1].strip() and not s.split("*/", 1)[1].strip().startswith("//"):
                break
            i += 1
            continue
        if s.startswith("#"):
            d = re.match(r"#\s*(\w+)", s)
            kw = d.group(1) if d else ""
            if kw in ("if", "ifdef", "ifndef"):
                if guard is None and kw == "ifndef" and depth == 0 and not pragma_once:
                    guard = re.match(r"#\s*ifndef\s+(\w+)", s).group(1)
                    i += 1
                    continue  # the guard itself: depth stays 0 inside it
                depth += 1
            elif kw == "endif":
                depth -= 1
            elif kw == "pragma" and "once" in s:
                pragma_once = True
            cont = s.endswith("\\")
            i += 1
            if depth == 0 and not cont:
                last_ok = i
            continue
        break
    if last_ok is None or (guard is None and not pragma_once):
        return None
    # the closing: before the guard's #endif (the last #endif) or at the end
    if guard is not None:
        end = None
        for j in range(len(lines) - 1, -1, -1):
            if re.match(r"\s*#\s*endif", lines[j]):
                end = j
                break
            if lines[j].strip() and not lines[j].strip().startswith("//") and not lines[j].strip().startswith("/*"):
                return None
        if end is None or end < last_ok:
            return None
    else:
        end = len(lines)
    if lines and not lines[-1].endswith(("\n", "\r")):
        lines[-1] += nl
    out = lines[:last_ok] + [nl, OPEN.format(nl=nl)] + lines[last_ok:end] + [CLOSE.format(nl=nl)] + lines[end:]
    return "".join(out)


def main():
    args = sys.argv[1:]
    apply = "--apply" in args
    names = [os.path.basename(a) for a in args if not a.startswith("--")]
    if not names:
        order = []
        expand("quakedef.h", set(), order)
        names = order
    done = skipped = 0
    for name in names:
        p = os.path.join(Q, name)
        text = read(p)
        if name in THIRD or re.search(r'extern\s+"C"\s*\{', text):
            skipped += 1
            print("%s: skipped (third-party or has its own extern \"C\" {)" % name)
            continue
        new = wrap(text)
        if new is None:
            skipped += 1
            print("%s: skipped (no include guard found)" % name)
            continue
        done += 1
        if apply:
            with open(p, "w", encoding="utf-8", newline="") as fh:
                fh.write(new)
    print("extern_c: %d headers%s, %d skipped" % (done, "" if apply else " (dry run)", skipped))


main()
