# IRONWAIL_ISOLATION: the log (archived 2026-12-22)

The audit of 2026-12-01 and the plan of moves that followed (all done), verbatim.
The live document is [IRONWAIL_ISOLATION.md](../IRONWAIL_ISOLATION.md).

# Isolating our changes to Ironwail's files

Audit of 2026-12-01 (brief `iwaudit`; prepares the clang-format / clang-tidy scope: first-party code only). The tool is
`py -3 Misc/quakevr/iw_diff.py` (about 0.4 s; `--files`, `--md N`, `--batches`, `--check`, `--strict`). The older
`IRONWAIL_DIFF.md` says where blocks went (`Quake/vr/iw/`) and why some code stays inline; this file is the plan for the
rest, and its totals replace that file's stale "Now" row.

## What counts as an Ironwail file

Base = `1eabd0df` ("Change version to 0.8.2", `git merge-base HEAD ironwail/master`; upstream master has moved on to
`3fa96fe3`, not merged: not needed for this audit). The 179 files at `Quake/<name>` (top level; upstream has no
subfolder there) at the base are the set, minus `thirdparty/`, `vr/`, `game/`. We deleted three (`Makefile.w32`,
`build_cross_win32*.sh`) and renamed none.

## Totals (2026-12-01, after iwmove9: B8 still pending)

| | |
|---|---:|
| Ironwail files touched | 151 of 179 (3 of them deleted) |
| Lines added / removed | +21098 / -7272 |
| Hunks | 4110 |
| Hunks carrying a `QVR` marker | 3986 (97%); 98% of the changed lines |
| Unmarked hunks | 124 (33 are `#include`-only), all in B8's files |
| Blocks of 4+ lines with a one-line marker only | 101 (B8 only) |
| Class a hook / b block / c logic / d tidy | 2420 / 1151 / 464 / 75 |
(The audit's first numbers were +28277/-7107, 58% marked, 1201 class d.)

Why it grew from `IRONWAIL_DIFF.md`'s 73 files: (1) the includes rounds (`includes-6`..`includes14`, 2026-11-30/12-01)
replaced `#include "quakedef.h"` in 54 files by explicit lists, with `quakedef.h` (-370) and `q_stdinc.h` (-235) split
into 25 new top-level headers (`q_*.h`...); (2) splitscreen's per-seat state touched keys, menu, console, client, host;
(3) the QuakeC-to-C++ conversion hooks (`pr_*.c`).

Hunk classes are heuristics (`iw_diff.py` header): a = 1-3 added lines that call `VR_*`/`vr_*` (a hook); b = 4+ added
lines that mention VR (or a 10+ line pure addition): could move behind a hook; c = in-place logic change that has to stay;
d = whitespace/comment-only or a small change with no VR reference and no marker: revert or upstream. Read the counts as
"where to look", not as verdicts: a move brief confirms each by eye.

## The marker convention (one)

Already in use (3044 `// QVR:` in `Quake/*.c|h`); this fixes the rest and adds block brackets. A "marked" hunk has a line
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
`--check --strict` also fails on a 4+ line block with only a one-line marker. Both stay off until the move batches are
done (below, the last step turns them on in `qvr_checks` as `iw_markers`).

## Per file (top 30 by changed lines)

| # | file | +/- | hunks | marked | a hook | b block | c logic | d tidy |
|--:|------|----:|------:|-------:|-------:|--------:|--------:|-------:|
| 1 | menu.c | +2010/-1432 | 350 | 46% | 102 | 73 | 40 | 135 |
| 2 | r_alias.c | +1939/-103 | 98 | 90% | 41 | 46 | 4 | 7 |
| 3 | net_dgrm.c | +1774/-236 | 136 | 51% | 26 | 47 | 14 | 49 |
| 4 | console.c | +1505/-157 | 145 | 43% | 29 | 38 | 17 | 61 |
| 5 | r_world.c | +1454/-74 | 111 | 74% | 36 | 48 | 2 | 25 |
| 6 | zone.c | +629/-682 | 137 | 19% | 12 | 26 | 47 | 52 |
| 7 | gl_shaders.h | +1084/-132 | 202 | 83% | 89 | 79 | 5 | 29 |
| 8 | in_sdl.c | +917/-257 | 164 | 35% | 31 | 26 | 12 | 95 |
| 9 | gl_shaders.c | +1086/-40 | 40 | 90% | 18 | 18 | 3 | 1 |
| 10 | gl_screen.c | +827/-81 | 111 | 64% | 50 | 25 | 1 | 35 |
| 11 | world.c | +865/-34 | 55 | 71% | 19 | 23 | 0 | 13 |
| 12 | snd_dma.c | +820/-46 | 86 | 77% | 42 | 25 | 1 | 18 |
| 13 | host.c | +680/-131 | 140 | 87% | 76 | 45 | 7 | 12 |
| 14 | pr_edict.c | +639/-109 | 87 | 61% | 32 | 30 | 6 | 19 |
| 15 | host_cmd.c | +626/-66 | 115 | 65% | 64 | 35 | 4 | 12 |
| 16 | gl_model.c | +562/-129 | 134 | 54% | 59 | 32 | 4 | 39 |
| 17 | common.c | +582/-80 | 105 | 36% | 46 | 14 | 6 | 39 |
| 18 | snd_mix.c | +583/-61 | 41 | 66% | 12 | 20 | 2 | 7 |
| 19 | pr_exec.c | +145/-476 | 23 | 17% | 2 | 3 | 10 | 8 |
| 20 | gl_rmain.c | +536/-63 | 113 | 78% | 62 | 30 | 1 | 20 |
| 21 | pr_cmds.c | +375/-194 | 124 | 33% | 33 | 14 | 10 | 67 |
| 22 | keys.c | +299/-265 | 110 | 20% | 10 | 14 | 15 | 71 |
| 23 | gl_texmgr.c | +512/-33 | 75 | 71% | 40 | 24 | 0 | 11 |
| 24 | gl_vidsdl.c | +478/-28 | 77 | 74% | 38 | 27 | 0 | 12 |
| 25 | cmd.c | +416/-48 | 58 | 91% | 36 | 19 | 1 | 2 |
| 26 | sv_main.c | +372/-84 | 94 | 77% | 54 | 22 | 2 | 16 |
| 27 | cl_main.c | +363/-38 | 58 | 84% | 34 | 18 | 2 | 4 |
| 28 | quakedef.h | +29/-370 | 14 | 14% | 2 | 0 | 8 | 4 |
| 29 | gl_mesh.c | +386/-9 | 21 | 67% | 9 | 9 | 0 | 3 |
| 30 | sv_phys.c | +330/-48 | 100 | 83% | 65 | 21 | 1 | 13 |

The least marked: `zone.c` 19%, `keys.c` 20%, `pr_exec.c` 17%, `quakedef.h` 14%, `menu.c` 46%, `console.c` 43%, `in_sdl.c`
35%, `pr_cmds.c` 33%, `common.c` 36%. Most of their unmarked hunks are the include-list rewrite, struct/typedef
reshuffles (`zone.c`'s memblock/hunk code is reordered, -682: check what is ours and what is moved text), and
splitscreen's per-seat renames.

## The plan: batches for the move briefs

Each batch is a disjoint file set (`BATCHES` in `iw_diff.py`; `--batches` prints the live numbers: today below). One
brief per batch, in this order (biggest win first; B1-B3 carry the most unmarked and class-b/d hunks).

| Batch | Files (n) | +/- | Marked now | b / c+d hunks |
|---|---|---|---:|---:|
| B1 menu | menu.c, menu.h (2) | +1204/-1499 | 100% | 66 / 37 |
| B2 console/input/view | console, keys, in_sdl, input.h, sbar, view, cl_input, chase (12) | +2275/-929 | 100% | 114 / 72 |
| B6 core + includes | zone, common, cmd, cvar, quakedef.h, q_stdinc.h, sys, mathlib, wad, json... (24) | +1531/-1642 | 100% | 87 / 110 |
| B7 server/QuakeC | world, sv_*, pr_*, progs.h (13) | +2727/-1034 | 100% | 148 / 101 |
| B3 net/client | net_*, host_cmd, cl_*, client.h, protocol.h (23) | +2630/-534 | 100% | 151 / 94 |
| B5 GL glue | gl_shaders, glquake.h, gl_rmain/rmisc/screen/draw/vidsdl/texmgr, image (15) | +4091/-450 | 100% | 250 / 9 |
| B4 model/world drawing | r_alias, r_world, r_brush, r_sprite, r_part, gl_mesh, gl_model, gl_rlight... (14) | +3375/-388 | 100% | 180 / 15 |
| B8 host + audio | host.c, snd_*, bgmusic (27) | +2771/-347 | 66% (iwmove8 pending) | 116 / 96 |
| B9 platform/build/rest | main_sdl, sys_sdl_*, pl_*, steam, Makefile*, build scripts, tiny headers (21) | +494/-449 | 100% | 39 / 5 |

(Status after iwmove9, 2026-12-01: B1-B7 and B9 are done. B9 had 50% marked: its include rewrites got `QVR BEGIN/END:
includes` pairs and the one-line hooks `// QVR: ...`; `Makefile.w64`'s cosmetic win32 -> win64 comment edit was reverted.
`iw_diff.py` now counts a deleted file's removal as marked: there is nothing to mark in it.)

(The table is in the order of the work, not the B-numbers; B4 and B5 are hot-path files: render paths stay inline per
`IRONWAIL_DIFF.md` "What stays inline", only whole definitions move to `vr/iw/`.)

Every batch brief does the same five things to its files, in this order, with its files only:
1. Class d: revert whitespace/cosmetic/include-only churn and unmarked upstream-style edits (or keep and mark when VR
   needs it). Include lists rewritten by the includes rounds stay (they are the split headers' doing) but get one
   `QVR BEGIN/END: includes` pair.
2. Class b: move whole definitions to `Quake/vr/iw/<file>_<what>.c` or a `vr_*.cpp` behind a hook; bracket what stays.
3. Class a/c: add the one-line `// QVR: why` marker where missing; `// QVR: was ...` for removed upstream lines.
4. Confirm with `iw_diff.py --files` that its files read 100% marked (the batch's row in `--batches`).
5. Build, `py -3 Misc/quakevr/tests_for.py <the batch's files>` (the cases it maps) plus a smoke run, as in the kit rules;
   no behaviour change: a move is `git diff --color-moved` clean.

Acceptance per batch: its files 100% marked in `iw_diff.py`, `--check --strict` has no line for them, 0 build warnings,
the `tests_for.py` list green. Time: B1, B2, B6, B7 about 2-3 h each (split B1/B2 in two if a worker hits 3 h: `menu.c`
alone is +2010/-1432), the others 1-2 h; B8 and B9 are mostly marking.

Last, after B9 (done: `iw_markers` is in `qvr_checks`, fatal since B8 (iwmove8, 2026-12-01): every batch 100% marked; remaining text kept as the plan): `Tools/qvr_checks` gets `iw_markers` (runs `iw_diff.py --check --strict`; it needs
    `ironwail`'s base commit in the clone: use the committed base sha `1eabd0df2`, available since the repo history
    contains it), and `IRONWAIL_DIFF.md`'s totals are regenerated from this tool.

An independent, smaller brief should come first or alongside: **the quakedef.h split** (25 new top-level `q_*.h` headers
that exist only because we split Ironwail's `quakedef.h`/`q_stdinc.h`): decide whether those headers are kept (they are
first-party: include them in the format/tidy scope by path, see below) and that `quakedef.h` stays a thin umbrella so
Ironwail's own files can again `#include "quakedef.h"` only (that would revert most of the 123 include-only hunks).

## First-party code that is not in `Quake/vr/vr_*`

| Where | Files | Verdict for format/tidy |
|---|---:|---|
| `Quake/vr/vr_*.{cpp,hpp,h,c,inc}` | 1116 | in scope (the core of it); `.inc` files are data-like: tables get `clang-format off` gates |
| `Quake/vr/{cvars,tunables}/*.hpp` | 135 | in scope by path; **generated** (`gen_tunable_areas.py`, cvars lists): exclude the generated ones or regenerate formatted |
| `Quake/vr/iw/*.c` | 19 | **out**: Ironwail-style C moved as-is (included into Ironwail's files; they compile as part of them) |
| `Quake/game/**` (QuakeC-turned-C++) | 523 top + 134 `ad` + 58 `copper` + 9 + 6 + 5 | in scope by path, no rename (they are not `vr_`-prefixed on purpose: the game's own namespace) |
| `Quake/game/gview/*.h` (706), `Quake/game/decls/*.h` (123) | 829 | **generated** (`game_gview.py`): exclude |
| `Quake/q_*.h`, `client_seat.h`, `cvar_type.h`, `download.h`, `filelist.h`, `host.h`, `keys_seat.h`, `pr_bicore.h`, `refdef.h`, `savedata.h`, `vid_rect.h` | 25 | first-party headers split out of Ironwail's; keep the names (Ironwail's files include them: a `vr_` prefix would make every include line a diff): include in scope by path, after the quakedef.h brief |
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
