"""game_types_strict.py -- which game files still lean on game_types.h's implicit int conversions (GAME_CPP_IDIOMS.md
step 3): each file compiled alone, syntax only, with the game's flags (the last build's clang-cl command line, from the
tlog) and QVR_GAME_TYPES_STRICT (the conversions explicit, no Ent/Fn/Str == int); prints each file's error count, a
total, and writes every error line to scratch/game_types_strict.txt.

    python Misc/quakevr/game_types_strict.py [--plain] [-j N] [files ...]   (default: every Quake/game/*.cpp but the tables)
      --plain   without QVR_GAME_TYPES_STRICT (the transitional build: what does not compile at all)
      --list    only the files with errors, one per line (the list GAME_CPP_IDIOMS.md keeps)
"""
import concurrent.futures
import glob
import os
import re
import shlex
import subprocess
import sys

TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
VS = os.path.join(TREE, 'Windows', 'VisualStudio')
TABLES = ('game_table.cpp', 'game_defs.cpp', 'game_frames.cpp')


def clang_cmd():
    tlog = os.path.join(VS, 'Build-ironwail/x64/Release/obj/ironwail.tlog/clang-cl.command.1.tlog')
    lines = open(tlog, encoding='utf-16-le').read().split('\n')
    for k, l in enumerate(lines):
        if l.strip().upper().endswith('\\QUAKE\\GAME\\GAME_TABLE.CPP'):
            cmd = lines[k + 1].strip()
            break
    else:
        sys.exit('game_types_strict: no game_table.cpp line in the last build\'s tlog (build first)')
    args = shlex.split(cmd, posix=False)
    exe = None
    for c in ('F:/VS2026/VC/Tools/Llvm/x64/bin/clang-cl.exe',):
        if os.path.isfile(c):
            exe = c
    if not exe:
        sys.exit('game_types_strict: clang-cl not found')
    keep = [a for a in args[1:] if not a.upper().endswith('.CPP') and not a.upper().startswith(('/FO', '/FD', '/FP'))
            and a.upper() not in ('/Z7', '/ZI')]
    return [exe] + keep + ['/Zs', '/clang:-ferror-limit=0']


def main():
    argv = sys.argv[1:]
    strict = '--plain' not in argv
    only_list = '--list' in argv
    jobs = os.cpu_count() or 8
    files = []
    i = 0
    while i < len(argv):
        a = argv[i]
        if a == '-j':
            jobs = int(argv[i + 1])
            i += 1
        elif not a.startswith('--'):
            files.append(a)
        i += 1
    if not files:
        files = sorted(os.path.relpath(f, TREE).replace('\\', '/') for f in glob.glob(os.path.join(TREE, 'Quake/game/**/*.cpp'), recursive=True)
                       if os.path.basename(f) not in TABLES)
    cmd = clang_cmd() + (['/DQVR_GAME_TYPES_STRICT'] if strict else [])

    def one(f):
        r = subprocess.run(cmd + [os.path.join(TREE, f)], cwd=VS, capture_output=True, text=True, errors='replace')
        errs = [l for l in (r.stdout + r.stderr).split('\n') if re.search(r'\berror\b', l)]
        return f, errs

    out = open(os.path.join(TREE, 'scratch', 'game_types_strict.txt'), 'w', encoding='utf-8')
    total = 0
    bad = []
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for f, errs in ex.map(one, files):
            for e in errs:
                out.write(e + '\n')
            if errs:
                bad.append((f, len(errs)))
                total += len(errs)
    for f, n in bad:
        print(f if only_list else '%s %d' % (f, n))
    if not only_list:
        print('game_types_strict: %d of %d files, %d errors (%s)' % (len(bad), len(files), total,
                                                                    'strict' if strict else 'plain'))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
