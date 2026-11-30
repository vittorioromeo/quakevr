"""sdl_narrow.py [--apply] [files...]: replaces a file's `#include "SDL.h"` / `#include "q_sdl.h"` (all of SDL: ~280 ms
on Windows, where SDL_audio.h -> SDL_endian.h brings <intrin.h>) with the SDL headers it actually uses, as
clang-include-cleaner finds them (its "+ SDL_xxx.h" insertions for that file). Skips the platform layers and any file
with a non-Windows branch (__ANDROID__, __linux__, __APPLE__, __unix__, !_WIN32), whose other branches the tool, seeing
the Windows build only, cannot check. Without --apply it only lists. Default files: every Quake/*.c and Quake/vr/*.cpp
that includes SDL.h or q_sdl.h."""
import glob
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
TOOL = "F:/VS2026/VC/Tools/Llvm/x64/bin/clang-include-cleaner.exe"
PLATFORM = {"main_sdl.c", "sys_sdl_win.c", "sys_sdl_unix.c", "pl_win.c", "pl_linux.c", "in_sdl.c", "gl_vidsdl.c",
            "snd_sdl.c", "vr_android.cpp"}
inc_rx = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"](?:SDL2/)?(?:SDL\.h|q_sdl\.h)[>"][^\n]*\n', re.M)
other_os = re.compile(r"__ANDROID__|__linux__|__APPLE__|__unix__|!\s*defined\s*\(?\s*_WIN32|#\s*ifndef\s+_WIN32")
apply = "--apply" in sys.argv
files = [os.path.abspath(a) for a in sys.argv[1:] if not a.startswith("--")]
if not files:
    files = glob.glob(os.path.join(TREE, "Quake", "*.c")) + glob.glob(os.path.join(TREE, "Quake", "vr", "*.cpp"))
done = skipped = 0
for f in sorted(files):
    text = open(f, encoding="utf-8", errors="replace", newline="").read()
    m = inc_rx.search(text)
    rel = os.path.relpath(f, TREE).replace("\\", "/")
    if not m:
        continue
    if os.path.basename(f) in PLATFORM or other_os.search(text):
        skipped += 1
        continue
    r = subprocess.run([TOOL, "-p", TREE, "--print=changes", f], capture_output=True, text=True, check=False)
    if r.returncode != 0:
        print("%s: include-cleaner failed" % rel)
        continue
    sdl = sorted({mm.group(1) for mm in re.finditer(r'^\+ "(SDL_\w+\.h)"', r.stdout, re.M)})
    # the core headers come with quakedef.h / vr_engine.hpp already
    sdl = [h for h in sdl if h not in ("SDL_stdinc.h", "SDL_assert.h", "SDL_atomic.h", "SDL_version.h",
                                         "SDL_opengl.h", "SDL_platform.h", "SDL_config.h", "SDL_main.h")]  # (SDL_main.h #defines main)
    nl = "\r\n" if m.group(0).endswith("\r\n") else "\n"
    repl = "".join('#include "%s"%s' % (h, nl) for h in sdl)
    print("%s: SDL.h -> %s" % (rel, " ".join(sdl) if sdl else "(nothing beyond quakedef.h's)"))
    done += 1
    if apply:
        text = text[:m.start()] + repl + text[m.end():]
        with open(f, "w", encoding="utf-8", newline="") as fh:
            fh.write(text)
print("sdl_narrow: %d files narrowed%s, %d skipped (platform layers / other-OS branches)" % (
    done, "" if apply else " (dry run)", skipped))
