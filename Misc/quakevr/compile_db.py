#!/usr/bin/env python3
"""compile_db.py [--preset compdb] [--out compile_commands.json]: a clang compilation database of the Windows build, for
clang-tidy, clangd and clang-include-cleaner (docs/vr-port/BUILD_SPEED.md, "Linting and dead code").

CMake writes it (CMAKE_EXPORT_COMPILE_COMMANDS): the preset compdb (CMakePresets.json) is the release build's settings
with every game file compiled on its own (QVR_GAME_UNITY=0: the files, not their unity groups) and no precompiled
header (QVR_PCH=OFF: each entry stands alone). This configures it (Misc/quakevr/qvr_paths.py), generates the build's
own header (qvr_buildver.h: the target qvr_buildinfo; nothing is compiled) and copies its compile_commands.json, /WX
dropped (a tool's own warnings must not become errors that stop it), to <repo>/compile_commands.json by default
(git-ignored), which clangd finds by itself. Any preset works (--preset release: the unity groups, as built).
As a module: compile_db.write(preset, out) returns the file written; entries(preset) the database itself.
"""
import argparse
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import qvr_paths  # noqa: E402

DROP = re.compile(r'\s/WX(?=\s|$)', re.I)


def entries(preset='compdb', quiet=True):
    """The preset's compile_commands.json (configured and qvr_buildver.h generated first), /WX dropped."""
    if qvr_paths.needs_configure(preset) and qvr_paths.configure(preset, quiet=quiet):
        sys.exit(f'compile_db: configuring the preset {preset} failed')
    if qvr_paths.build(preset, targets=['qvr_buildinfo'], quiet=quiet):
        sys.exit('compile_db: generating qvr_buildver.h failed')
    src = os.path.join(qvr_paths.bin_dir(preset), 'compile_commands.json')
    if not os.path.isfile(src):
        sys.exit(f'compile_db: no {src} (CMAKE_EXPORT_COMPILE_COMMANDS)')
    db = json.load(open(src, encoding='utf-8'))
    for e in db:
        if 'command' in e:
            e['command'] = DROP.sub('', e['command'])
        if 'arguments' in e:
            e['arguments'] = [a for a in e['arguments'] if a.upper() != '/WX']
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
