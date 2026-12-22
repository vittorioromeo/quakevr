# Isolating our changes to Ironwail's files

The rules for editing one of Ironwail's own files: how a change is marked, and which files are ours to format and tidy.
A current guide for anyone who touches the engine side. What the changes are, and why some code stays inline, is in
[IRONWAIL_DIFF.md](IRONWAIL_DIFF.md). The audit of 2026-12-01 and the plan of moves that followed (all done) are in
[archive/IRONWAIL_ISOLATION_LOG.md](archive/IRONWAIL_ISOLATION_LOG.md).

## What counts as an Ironwail file

The base is `1eabd0df` ("Change version to 0.8.2", `git merge-base HEAD ironwail/master`). The 179 files at
`Quake/<name>` there (top level; Ironwail has no subfolder of its own) are the set, minus `thirdparty/`, `vr/` and
`game/`.

`python Misc/quakevr/iw_diff.py` measures the changes to them: `--files` per file, `--md N` as a table, `--check` and
`--strict` the marker rules. It sorts hunks into classes by heuristics: a = a hook (1-3 added lines that call `VR_*`);
b = a block of 4 or more lines that could move behind a hook; c = a logic change that has to stay; d = whitespace or a
small change with no VR reference: revert it, or send it upstream. Read the counts as where to look, not as verdicts.

## The marker convention (one)

A "marked" hunk has a line
(or its neighbour line) carrying `QVR`, or lies inside a BEGIN/END pair.

| Case | Form |
|---|---|
| A hook (1-3 lines) | the line itself: `VR_Foo (); // QVR: why` (why in 3-8 words) |
| A removed or replaced upstream line | `// QVR: was <old text or reason>` in its place |
| A block of 4+ lines (not whole functions) | `// QVR BEGIN: why` ... `// QVR END` (own lines, same indent) |
| A whole function or struct of ours | `// QVR: why` above it (or `// QVR BEGIN/END` if it spans several definitions) |
| Inside a macro | `/* QVR: why */` (a `//` would eat the continuation) |
| Makefile / shell | `# QVR: why`; project files `<!-- QVR -->` |
| Includes | `#include "vr/x.h" // QVR: why`; a file whose include list was split (quakedef.h) gets ONE `// QVR BEGIN: includes (includes-N)` ... `// QVR END` around the list |
| Whitespace-only edits | none allowed: revert them (class d) |

Rules: the marker says why Quake VR needs the change, never what the code does. Block code that is whole top-level
definitions moves to `Quake/vr/iw/<file>_<what>.c` (included at the same place: `iw/README.md`) or to a `vr_*.cpp`
behind a hook; a block that stays inline is bracketed. `iw_diff.py --check` fails on a changed hunk with no marker;
`--check --strict` also fails on a 4+ line block with only a one-line marker. The build runs
both (`qvr_checks iw_markers`).

## First-party code that is not in `Quake/vr/vr_*`

| Where | Files (2026-12-01) | Verdict for format/tidy |
|---|---:|---|
| `Quake/vr/vr_*.{cpp,hpp,h,c,inc}` | 1116 | in scope (the core of it); `.inc` files are data-like: tables get `clang-format off` gates |
| `Quake/vr/{cvars,tunables}/*.hpp` | 135 | in scope by path; **generated** (`gen_tunable_areas.py`, cvars lists): exclude the generated ones or regenerate formatted |
| `Quake/vr/iw/*.c` | about 150 | **out**: Ironwail-style C moved as-is (included into Ironwail's files; they compile as part of them) |
| `Quake/game/**` (QuakeC-turned-C++) | 523 top + 134 `ad` + 58 `copper` + 9 + 6 + 5 | in scope by path, no rename (they are not `vr_`-prefixed on purpose: the game's own namespace) |
| `Quake/game/gview/*.h` (706), `Quake/game/decls/*.h` (123) | 829 | **generated** (`game_gview.py`): exclude |
| `Quake/q_*.h`, `client_seat.h`, `cvar_type.h`, `download.h`, `edict.h` (Ironwail's types as they were: not formatted), `filelist.h`, `host.h`, `keys_seat.h`, `pr_bicore.h`, `progs_private.h`, `refdef.h`, `savedata.h`, `vid_rect.h` | 27 | first-party headers split out of Ironwail's; keep the names (Ironwail's files include them: a `vr_` prefix would make every include line a diff): include in scope by path |
| `Quake/vr/external/**`, `Quake/thirdparty/**` | ~1370 + 17 | third-party: out (a `.clang-format-ignore`/path exclusion) |
| `Windows/OpenXR`, `Android`, `Installer` (C#) | | out of the C++ scope (Installer has its own C# rules, if any) |
| `Tools/qvr_checks/*.{cpp,hpp}` | 9 | in scope |
| `Misc/quakevr` (Python, shell, blends) | | Python/shell: not clang's; out |

Only five files in `Quake/vr/` are not `vr_*`: `vr.cmake`, `vr.mk`, `qvr_buildinfo.cmake`, `qvr_game_unity.cmake`,
`.gitignore` (build files: not formatted). No top-level `.cpp` of ours exists beside Ironwail's `.c` files. So the scope
is by path: `Quake/vr/vr_*`, `Quake/vr/{cvars,tunables}` (non-generated), `Quake/game` (non-generated), the 25 added
headers, `Tools/qvr_checks`; not Ironwail's own files (formatting them would drown the diff with upstream) and not
`external/`, `thirdparty/`. `Quake/vr/iw/*.c` and the hooks inside Ironwail's files are never reformatted: they are
Ironwail-style by design (clang-format only touches whole first-party files; tidy's header filter excludes the engine).
