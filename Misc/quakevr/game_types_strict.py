"""game_types_strict.py -- which game files still lean on game_types.h's implicit int conversions (GAME_CPP_IDIOMS.md
step 3): each file compiled alone, syntax only, with its own flags (its clang-cl command line in CMake's
compile_commands.json: Misc/quakevr/compile_db.py, the preset compdb) and QVR_GAME_TYPES_STRICT (the conversions explicit, no Ent/Fn/Str == int); prints each file's error count, a
total, and writes every error line to scratch/game_types_strict.txt.

    python Misc/quakevr/game_types_strict.py [--plain] [-j N] [files ...]   (default: every Quake/game/*.cpp but the tables)
      --plain   without QVR_GAME_TYPES_STRICT (the transitional build: what does not compile at all)
      --list    only the files with errors, one per line (the list GAME_CPP_IDIOMS.md keeps)
"""
import concurrent.futures
import functools
import glob
import os
import re
import subprocess
import sys
import threading

TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
TABLES = ('game_table.cpp', 'game_defs.cpp')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import compile_db  # noqa: E402
import qvr_paths  # noqa: E402

CWD = qvr_paths.bin_dir('compdb')  # (the entries' own folder: their relative paths are from there)


_ONE = threading.Lock()


def commands():
    """Each source's own command line. Made once: the tools ask from many threads, and two CMakes in one folder clash."""
    with _ONE:
        return _commands()


@functools.lru_cache(1)
def _commands():
    return {os.path.normcase(os.path.abspath(e['file'])): e['arguments']
            for e in compile_db.entries('compdb') if 'arguments' in e}  # (the .rc has none)


def clang_cmd(path):
    """The file's own command line, the file itself left off (a test's flags are not game_table.cpp's)."""
    args = commands().get(os.path.normcase(os.path.abspath(path)))
    if not args:
        sys.exit('game_types_strict: no %s in compile_commands.json (compile_db.py, the preset compdb)' % path)
    keep = [a for a in args[1:] if not a.upper().endswith('.CPP') and not a.upper().startswith(('/FO', '/FD', '/FP'))
            and a.upper() not in ('/Z7', '/ZI', '/C')]
    return [args[0]] + keep + ['/Zs', '/clang:-ferror-limit=0']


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
    extra = ['/DQVR_GAME_TYPES_STRICT'] if strict else []

    def one(f):
        path = os.path.join(TREE, f)
        r = subprocess.run(clang_cmd(path) + extra + [path], cwd=CWD, capture_output=True, text=True, errors='replace')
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
