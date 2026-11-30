"""sdl_users.py [--apply] [files...]: the engine files that use SDL's API beyond the few SDL headers quakedef.h has
(SDL_stdinc, SDL_assert, SDL_atomic, SDL_version, SDL_opengl and what they include), and so must include "q_sdl.h"
(all of SDL) themselves. Default file set: Quake/*.c, *.cpp and Quake/vr/*.cpp, *.c that include quakedef.h or
vr_engine.hpp and not SDL.h / q_sdl.h already. --apply adds `#include "q_sdl.h"` after the file's quakedef.h /
vr_engine.hpp include."""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
SDLINC = os.path.join(TREE, "Windows", "SDL2", "include")
CORE = ["SDL_stdinc.h", "SDL_assert.h", "SDL_atomic.h", "SDL_version.h", "SDL_opengl.h", "SDL_opengl_glext.h",
        "SDL_config.h", "SDL_config_windows.h", "SDL_platform.h", "begin_code.h", "close_code.h"]
ident = re.compile(r"\bSDL_\w+")
core = set()
for h in CORE:
    p = os.path.join(SDLINC, h)
    if os.path.exists(p):
        core |= set(ident.findall(open(p, encoding="utf-8", errors="replace").read()))
apply = "--apply" in sys.argv
files = [a for a in sys.argv[1:] if not a.startswith("--")]
if not files:
    files = []
    for pat in ("Quake/*.c", "Quake/*.cpp", "Quake/vr/*.c", "Quake/vr/*.cpp"):
        files += glob.glob(os.path.join(TREE, pat))
inc_core = re.compile(r'^\s*#\s*include\s*"(quakedef\.h|vr_engine\.hpp|\.\./quakedef\.h)"', re.M)
# (a file that already includes SDL headers of its own is left to the build: sdl_narrow.py picked them)
inc_sdl = re.compile(r'^\s*#\s*include\s*[<"](SDL2/)?(SDL\w*\.h|q_sdl\.h)[>"]', re.M)
comment = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)
string = re.compile(r'"(?:\\.|[^"\\\n])*"')
n = 0
for f in sorted(files):
    text = open(f, encoding="utf-8", errors="replace").read()
    m = inc_core.search(text)
    if not m or inc_sdl.search(text):
        continue
    code = string.sub('""', comment.sub(" ", text))
    extra = sorted(set(ident.findall(code)) - core)
    if not extra:
        continue
    n += 1
    print("%s: %s" % (os.path.relpath(f, TREE).replace("\\", "/"), " ".join(extra[:6])))
    if apply:
        end = text.index("\n", m.end()) + 1
        text = text[:end] + '#include "q_sdl.h"\n' + text[end:]
        with open(f, "w", encoding="utf-8", newline="") as fh:
            fh.write(text)
print("sdl_users: %d files need q_sdl.h%s" % (n, " (added)" if apply else ""))
