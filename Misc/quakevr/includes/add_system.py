"""add_system.py [--apply] <files...>: adds the C library headers a file uses (clang-include-cleaner's "+ <...>"
insertions) that q_stdinc.h does not already bring (it has stdio, stdlib, string, stdint, stddef, stdarg, limits,
float, ctype, sys/types), after the file's q_stdinc.h include (or before its first include). For files that dropped
quakedef.h (replace_umbrella.py): mathlib.h's <math.h> and the like came with it."""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
TOOL = "F:/VS2026/VC/Tools/Llvm/x64/bin/clang-include-cleaner.exe"
STDINC = {"stdio.h", "stdlib.h", "string.h", "stdint.h", "stddef.h", "stdarg.h", "limits.h", "float.h", "ctype.h",
          "sys/types.h", "corecrt.h", "vcruntime.h", "corecrt_malloc.h", "corecrt_memory.h", "corecrt_wstring.h",
          "corecrt_wstdio.h", "corecrt_search.h", "corecrt_math.h", "vcruntime_string.h", "stdbool.h"}
apply = "--apply" in sys.argv
files = [os.path.abspath(a) for a in sys.argv[1:] if not a.startswith("--")]
n = 0
for f in files:
    r = subprocess.run([TOOL, "-p", TREE, "--print=changes", f], capture_output=True, text=True, check=False)
    adds = [h for h in re.findall(r"^\+ <([^>]+)>", r.stdout, re.M) if h not in STDINC]
    if "corecrt_math.h" in r.stdout and "math.h" not in adds:
        adds.append("math.h")
    if not adds:
        continue
    text = open(f, encoding="utf-8", newline="").read()
    present = set(re.findall(r"^\s*#\s*include\s*<([^>]+)>", text, re.M))
    adds = [h for h in sorted(set(adds)) if h not in present]
    if not adds:
        continue
    n += 1
    print("%s: + %s" % (os.path.relpath(f, TREE).replace("\\", "/"), " ".join(adds)))
    if apply:
        nl = "\r\n" if "\r\n" in text else "\n"
        m = re.search(r'^#include "q_stdinc\.h"[^\n]*\n', text, re.M) or re.search(r"^#\s*include[^\n]*\n", text, re.M)
        pos = m.end() if m.group(0).startswith('#include "q_stdinc.h"') else m.start()
        text = text[:pos] + "".join("#include <%s>%s" % (h, nl) for h in adds) + text[pos:]
        open(f, "w", encoding="utf-8", newline="").write(text)
print("add_system: %d files" % n)
