#!/usr/bin/env python3
"""compile_db.py [--preset compdb] [--out compile_commands.json]: a clang compilation database of the Windows build, for
clang-tidy, clangd and clang-include-cleaner (docs/vr-port/BUILD_SPEED.md, "Linting and dead code").

CMake writes it (CMAKE_EXPORT_COMPILE_COMMANDS): the preset compdb (CMakePresets.json) is the release build's settings
with every game file compiled on its own (QVR_GAME_UNITY=0: the files, not their unity groups) and no precompiled
header (QVR_PCH=OFF: each entry stands alone). This configures it (Misc/quakevr/qvr_paths.py), generates the build's
own headers (qvr_buildver.h, the shader pack's and the game's views: qvr_buildinfo, qvr_shaderpack, qvr_game_views; no C is compiled) and copies its compile_commands.json, /WX
dropped (a tool's own warnings must not become errors that stop it), to <repo>/compile_commands.json by default
(git-ignored), which clangd finds by itself. Any preset works (--preset release: the unity groups, as built).
Each entry has both of the format's forms: `command` (CMake's own line) and `arguments` (the same as a list, which the
tools of Misc/quakevr/includes take apart: argv_of).
As a module: compile_db.write(preset, out) returns the file written; entries(preset) the database itself.
"""
import argparse
import ctypes
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import qvr_paths  # noqa: E402

DROP = re.compile(r'\s/WX(?=\s|$)', re.I)
CLANG_CL = re.compile(r'^\s*("?)([^"\s]*?clang-cl(?:\.exe)?)\1', re.I)


def _newest(parent, need):
    """The newest versioned subfolder of parent that has the subfolder need, or None."""
    try:
        subs = sorted(os.listdir(parent), key=lambda v: [int(x) if x.isdigit() else 0 for x in v.split('.')])
    except OSError:
        return None
    for v in reversed(subs):
        if os.path.isdir(os.path.join(parent, v, need)):
            return os.path.join(parent, v)
    return None


def system_includes(compiler):
    """The MSVC STL and Windows SDK include folders that clang-cl itself finds from Visual Studio. Listed as -imsvc in the
    database, a clangd that is not Visual Studio's own (MSYS2's) resolves <initializer_list>, <sys/types.h>... without
    having to locate the install."""
    vs = os.path.normpath(os.path.join(os.path.dirname(compiler), *['..'] * 5))  # <VS>/VC/Tools/Llvm/x64/bin
    out = []
    msvc = _newest(os.path.join(vs, 'VC', 'Tools', 'MSVC'), 'include')
    if msvc:
        out += [os.path.join(msvc, 'include'), os.path.join(msvc, 'atlmfc', 'include')]
    kits = os.environ.get('WindowsSdkDir') or os.path.join(
        os.environ.get('ProgramFiles(x86)', r'C:\Program Files (x86)'), 'Windows Kits', '10')
    sdk = _newest(os.path.join(kits, 'Include'), 'ucrt')
    if sdk:
        out += [os.path.join(sdk, d) for d in ('ucrt', 'um', 'shared', 'winrt')]
    return [d for d in out if os.path.isdir(d)]


SPELL = {'-c': '/c', '-Z7': '/Z7', '-TP': '/TP', '-TC': '/TC'}


def argv_of(command):
    """A clang-cl command line of CMake's as a list, split as Windows splits it (paths with spaces): the source last and
    without the `--` before it, no /Fo or /Fd (each tool names its own outputs), and the options the tools look for in
    the one spelling they look for."""
    split = ctypes.windll.shell32.CommandLineToArgvW
    split.argtypes = [ctypes.c_wchar_p, ctypes.POINTER(ctypes.c_int)]
    split.restype = ctypes.POINTER(ctypes.c_wchar_p)
    n = ctypes.c_int()
    v = split(command, ctypes.byref(n))
    args = [v[i] for i in range(n.value)]
    ctypes.windll.kernel32.LocalFree(ctypes.cast(v, ctypes.c_void_p))
    return [SPELL.get(a, a) for a in args if a != '--' and not a.startswith(('/Fo', '/Fd'))]


def entries(preset='compdb', quiet=True):
    """The preset's compile_commands.json (configured and qvr_buildver.h generated first), /WX dropped."""
    if qvr_paths.needs_configure(preset) and qvr_paths.configure(preset, quiet=quiet):
        sys.exit(f'compile_db: configuring the preset {preset} failed')
    if qvr_paths.build(preset, targets=['qvr_buildinfo', 'qvr_shaderpack', 'qvr_game_views'], quiet=quiet):
        sys.exit('compile_db: generating qvr_buildver.h or the shader pack failed')
    src = os.path.join(qvr_paths.bin_dir(preset), 'compile_commands.json')
    if not os.path.isfile(src):
        sys.exit(f'compile_db: no {src} (CMAKE_EXPORT_COMPILE_COMMANDS)')
    db = json.load(open(src, encoding='utf-8'))
    inc = {}
    for e in db:
        if 'command' in e:
            e['command'] = DROP.sub('', e['command'])
            m = CLANG_CL.match(e['command'])
            if m:
                if m.group(2) not in inc:
                    inc[m.group(2)] = ' '.join(f'-imsvc"{d}"' for d in system_includes(m.group(2)))
                e['command'] = e['command'][:m.end()] + ' ' + inc[m.group(2)] + e['command'][m.end():]
        if 'arguments' in e:
            e['arguments'] = [a for a in e['arguments'] if a.upper() != '/WX']
            if e['arguments'] and 'clang-cl' in e['arguments'][0].lower():
                e['arguments'][1:1] = [f'-imsvc{d}' for d in system_includes(e['arguments'][0])]
        elif CLANG_CL.match(e.get('command', '')):
            e['arguments'] = argv_of(e['command'])
    return db


def write(preset='compdb', out=None):
    out = out or os.path.join(qvr_paths.REPO, 'compile_commands.json')
    db = entries(preset)
    with open(out, 'w', encoding='utf-8') as f:
        json.dump(db, f, indent=1)
    print(f'compile_db: {len(db)} files -> {out}')
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--preset', default='compdb')
    ap.add_argument('--out', default=os.path.join(qvr_paths.REPO, 'compile_commands.json'))
    a = ap.parse_args()
    write(a.preset, a.out)


if __name__ == '__main__':
    main()
