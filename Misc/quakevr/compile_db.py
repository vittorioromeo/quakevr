#!/usr/bin/env python3
"""compile_db.py [--config Release] [--out compile_commands.json]: a clang compilation database from the last MSBuild
build's own command lines (the clang-cl tracking log of ironwail.vcxproj), for clang-tidy, clangd and
clang-include-cleaner (docs/vr-port/BUILD_SPEED.md, "Linting and dead code").

MSBuild has no compile_commands.json export; its tracking log (Build-ironwail/x64/<config>/obj/ironwail.tlog/
clang-cl.command.1.tlog) holds every file's exact clang-cl options. The precompiled header options (/Yu, /Yc, /Fp) are
dropped (a tool parses the forced-include header instead of loading clang-cl's .pch), as are the object and PDB paths,
/c and /WX (a tool's own warnings must not become errors that stop it).
Build the configuration first (the kit's build.sh, or Visual Studio). Writes <repo>/compile_commands.json by default
(git-ignored: build/ or the repo root's ignore list), which clangd finds by itself.
"""
import argparse
import json
import os
import re
import sys

REPO = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
VS = os.path.join(REPO, 'Windows', 'VisualStudio')
DROP = re.compile(r'\s/(?:Yu|Yc|Fp|Fo|Fd)(?:"[^"]*"|\S*)|\s/(?:c|WX)(?=\s)', re.I)
# (the log has the paths upper-cased: Windows doesn't mind, clang warns that the case differs)
EXTRA = '-Wno-nonportable-include-path'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--config', default='Release')
    ap.add_argument('--out', default=os.path.join(REPO, 'compile_commands.json'))
    ap.add_argument('--clang-cl', default='F:/VS2026/VC/Tools/Llvm/x64/bin/clang-cl.exe')
    a = ap.parse_args()
    tlog = os.path.join(VS, 'Build-ironwail', 'x64', a.config, 'obj', 'ironwail.tlog', 'clang-cl.command.1.tlog')
    if not os.path.isfile(tlog):
        sys.exit(f'compile_db: no {tlog}: build the {a.config} configuration first')
    entries = []
    lines = open(tlog, encoding='utf-16').read().splitlines()
    for i, l in enumerate(lines):
        # an entry: ^SOURCE[|SOURCE...] then the command line (the sources at its end)
        if not l.startswith('^') or i + 1 >= len(lines):
            continue
        cmd = DROP.sub('', ' ' + lines[i + 1]).strip()
        for src in l[1:].split('|'):
            # the command's trailing source names (upper-cased in the log key, as given on the line)
            m = re.search(re.escape(src), cmd, re.I)
            if m:
                base = (cmd[:m.start()] + cmd[m.end():]).replace('""', '').strip()
            else:
                base = cmd
            base = re.sub(r'\s"?[A-Za-z]:[^"\s]*\.(?:c|cpp|cc)"?(?=\s|$)', '', base, flags=re.I)
            entries.append({'directory': VS, 'file': os.path.normpath(src),
                            'command': f'"{a.clang_cl}" {base} {EXTRA} "{os.path.normpath(src)}"'})
    if not entries:
        sys.exit('compile_db: no entries in the tracking log')
    with open(a.out, 'w', encoding='utf-8') as f:
        json.dump(entries, f, indent=1)
    print(f'compile_db: {len(entries)} files -> {a.out}')


if __name__ == '__main__':
    main()
