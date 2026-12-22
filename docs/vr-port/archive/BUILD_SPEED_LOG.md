# BUILD_SPEED: the log (archived 2026-12-22)

Every round of build-time work from 2026-11-22 to 2026-12-09, verbatim: measurements, what was tried, what landed. MSBuild, the .vcxproj files and QuakeC it speaks of are gone.
The live document is [BUILD_SPEED.md](../BUILD_SPEED.md).

# Build speed

What a Quake VR build costs on the development PC, where the time goes, what has been done about it and what is left.
Earlier rounds (the no-LTO dev build, the VR precompiled header, vr_menu.cpp split into page groups, the hot headers
split): archive/ROUND22.md "Build speed" (three sections) and archive/ROUND24.md "Build speed: the hot headers split". Grep them.

**Since the source switch (qcswitch, 2026-11-29; QC_TO_CPP.md section 10)** there is no QuakeC step: no FTEQCC
compile, no generated C++ (build/qccpp), so the QuakeC-specific parts below (QvrQcCppKeepTimes, QvrQcCppUnity and
qc_unity.py, the QC compile skip in the kit's build.sh) are history. The game code is plain source in `Quake/game/`
(710 files, a qvr-items list in quakevr.props), compiled one file a translation unit: an edit compiles its own file;
a whole rebuild compiles all of them (a unity grouping could come back as an option if full rebuilds matter more).

**Build report script** (2026-12-01): `powershell Misc/quakevr/cba_report.ps1` (options `-NoPch`, `-Configuration`,
`-OutDir`, `-Open`) rebuilds the checkout it sits in with `-ftime-trace` (no kit pool, no ccache) and writes
`build/cba/<date_time>/` (gitignored): `trace.cba`, `analyze.txt`, `cpu.txt` and `report.md` (wall, compile CPU-s, top
files by frontend/backend, top headers, templates, functions, deltas against the previous run there). It needs
ClangBuildAnalyzer (`$env:QVR_CBA`, default `C:\OHWorkspace\tools\ClangBuildAnalyzer\build\Release\`). The parsing is
`Misc/quakevr/includes/cba_report.py` (with `cpu_sum.py`, `top_headers.py`), which the kit-side `profile_build.sh`
now uses too. Reference report: `archive/build_reports/cba_2026-12-01.md`.

## The build

- Workers and ships: the kit's `build.sh <tree>` (Release x64, no ThinLTO: `-p:QvrNoLto=1`). In order: the QC hash
  (`qc_hash.py`), the QC compile (patched fteqcc; any warning fails), the fteqcc regression tests (only when the
  compiler or the tests change), `qvr_checks all` in the background, MSBuild of `ironwail.sln`, then the checks' and
  the log's results. `ship_any.sh` runs build.sh once; `ship_next.sh` skips the integ build when integ has exactly
  the sources the tree built (`ship_stamp.sh`), so a ship builds once.
- Inside MSBuild, before the engine's compiles: `QvrBuildVersion` (git: `qvr_buildver.h`), `QvrCompileQC` (only when
  a QC input is newer than progs.dat; after build.sh's own compile it never is), `QvrQcTrackingLogs`; after the link
  the run-time DLLs are copied next to the exe.
- 875 translation units: ironwail 616 (472 of them Quake/vr), opus 137, qvr_doom 83, recast 17, zancle 11,
  rnnoise 10, mimalloc 1. Linked by lld-link (no incremental linking: lld has none).

## Measurements (2026-11-22)

The machine: 32 threads, 64 GB, with 3-6 other workers building and running tests the whole time (Windows' CPU load
readings 0-80% from one run to the next). Every number is a wall time from one such run, so read the ranges, not the
digits.

**A process start is the expensive thing here.** One start costs 0.1-2.7 s, and starts are mostly serialised:

| test | serial | in parallel |
|---|---|---|
| 16 x `where.exe /?` (a tiny native exe) | 17.3-18.5 s | 5.6-12.8 s |
| 8 x `clang-cl --version` | 9.5-14.2 s | 4.3-7.2 s |
| 10 x `/usr/bin/true` (Git Bash) | 0.8-1.4 s each | |
| an MSBuild `Exec` of `exit 0` (one cmd.exe) | 0.6-3.9 s | |

Memory (17 GB free, no paging) and disk (1% busy) are not the cause, and Defender's real-time scanning is off. Something
on this PC slows process creation; which program is not known. So every process a build starts costs about a second,
and a build's fixed cost is mostly process starts, not compiling.

**A no-op `build.sh` (old kit script, old project): 22.8-28.3 s**, timed step by step (`PS4='+ $EPOCHREALTIME' bash -x`):

| step | s |
|---|---|
| ~20 small processes in the script (cat, grep, head, tail, mkdir, cygpath, cksum, find, python) and ~10 subshells | ~12 |
| fteqcc (the QC compiled again although nothing changed) | 6.4 |
| MSBuild with nothing to do; of it `QvrBuildVersion` (four `Exec`s: four cmd.exe and four git) | 9.4; 8.9 |
| MSBuild's post-build `copy` of the 15 DLLs (one cmd.exe) | 1.3 |
| `qvr_checks all` (in parallel with MSBuild; its slowest checks: release_qc 3.1, fgd 2.5) | (3.1) |

**A full rebuild** (`-t:Rebuild`, the whole sln, `-ftime-trace`): **350 s wall** for **327 CPU-s** of compiling
(frontend 122, backend 183) under that load. With 32 threads that is ~10 s of compiler work: the other ~340 s are
875 clang-cl starts and waiting for CPU. (On 2026-10-25, on a quieter machine, the same rebuild took 21 s.) The first
build after a worker's tree moves to a new branch is close to this: 5 min 15 s today in this tree.

**Incremental builds** (the full build.sh, 1-3 runs each):

| change | old build.sh, old project (A) | patched build.sh, new project (C) |
|---|---|---|
| nothing | 22.8-28.3 s | 5.5-9.2 s |
| `vr_held.cpp` touched | 32.7-38.1 s | 6.0-10.8 s |
| a QC file edited (a comment added) | 36.0 s | 12.3 s |
| that edit undone | 31.5 s | 14.1 s |
| `vr_hands.hpp` touched (81 including files) | 165.5 s | 98.0 s |

(B, the old build.sh with the new project: 22-68 s no-op, too noisy to separate; the project change alone is measured
at the MSBuild level below.)

**Top 20 translation units** (CPU seconds in clang, from `-ftime-trace`; summed with a small script,
ClangBuildAnalyzer-style):

| TU | total s | frontend s | backend s |
|---|---|---|---|
| vr_menu | 10.46 | 1.76 | 8.67 |
| imgui | 4.42 | 1.09 | 3.31 |
| vr_agarmor | 3.63 | 0.36 | 3.24 |
| vr_view | 3.57 | 0.60 | 2.93 |
| imgui_draw | 3.26 | 0.38 | 2.87 |
| static (mimalloc) | 3.09 | 0.43 | 2.65 |
| vr_hull | 2.85 | 0.71 | 2.11 |
| imgui_widgets | 2.79 | 0.83 | 1.95 |
| vr_menu_pages_debug | 2.55 | 1.03 | 1.51 |
| image | 2.10 | 0.13 | 1.95 |
| vr_motion_review | 1.98 | 0.56 | 1.39 |
| vr_rigstudio | 1.89 | 0.29 | 1.57 |
| vr_agarmor_check | 1.80 | 0.19 | 1.57 |
| vr_ragdoll | 1.72 | 0.34 | 1.27 |
| vr_menu_pages_props | 1.71 | 0.84 | 0.86 |
| vr_nav | 1.71 | 0.37 | 1.26 |
| vr_avatar | 1.66 | 0.40 | 1.08 |
| vr_box3d_ragdoll | 1.66 | 0.53 | 1.06 |
| vr_view_hands | 1.61 | 0.44 | 1.13 |
| vr_menu_pages_settings | 1.61 | 0.97 | 0.63 |

**Top 20 headers by inclusion cost** (parse time summed over every TU that parses it, nested headers counted in their
includers too; the precompiled headers' contents count once, in the PCH's own TU). Input for the include trimming
(the zancle worker); this branch changes no source include.

| header | total s | TUs | per TU ms |
|---|---|---|---|
| um/windows.h | 11.3 | 49 | 231 |
| vr/vr_box3d_internal.hpp | 6.7 | 26 | 257 |
| immintrin.h | 6.3 | 31 | 203 |
| vr/vr_cvars.hpp | 5.6 | 395 | 14 |
| intrin.h | 5.0 | 25 | 199 |
| x86intrin.h | 4.9 | 25 | 195 |
| vr/vr_menu_internal.hpp | 4.7 | 8 | 588 |
| vr/vr_cvars.inc | 4.5 | 399 | 11 |
| vr/vr_flatplay.hpp | 4.2 | 55 | 76 |
| vr/vr_engine.hpp | 3.8 | 8 | 474 |
| um/winsock2.h | 3.8 | 9 | 421 |
| span | 3.7 | 55 | 67 |
| xutility | 3.5 | 65 | 54 |
| um/winbase.h | 3.4 | 50 | 69 |
| vr/vr_tunables.hpp | 3.3 | 175 | 19 |
| vr/vr_tunables.inc | 3.1 | 353 | 9 |
| vr/external/glm/glm.hpp | 3.1 | 8 | 388 |
| net_sys.h | 3.1 | 6 | 511 |
| vr/vr_backend.hpp | 2.9 | 228 | 13 |
| vr/vr_aggrip.hpp | 2.6 | 19 | 138 |

Notes for trimming: windows.h/winsock2.h come in through 42 files under Quake/ that include them directly; the
intrinsics headers through vr_ao.cpp, vr_crash.cpp, vr_findradius.cpp, vr_sha256.cpp and Box3D; vr_box3d_internal.hpp
(26 includers, 257 ms each) is the heaviest VR header that is not in a PCH; vr_cvars.hpp + vr_cvars.inc (~395 TUs,
25 ms each) and vr_tunables.hpp + .inc (~175-353 TUs) are cheap per file but everywhere. The heaviest template
instantiations are glm's (mat4, vec3, operator*: 0.6-0.7 s each in total), small. Backend (codegen) time is larger
than frontend time (183 vs 122 CPU-s): vr_menu (8.7 s backend at /Ob1) is the single long pole.

## What landed (branch agent/buildaudit)

1. **The version step in one `Exec`** (`quakevr.props`, `QvrBuildVersion`): one cmd.exe running three git calls (log
   for the date and hashes, rev-list for the count, status for "-dirty") instead of four `Exec`s (four cmd.exe, four
   gits). Same header text: the 8-character hash of `QVR_BUILD_VERSION` is what `--abbrev=8` gives (the 7-character
   abbreviation when git had to lengthen it, else the full hash's first 8). No-op MSBuild, 3 runs each: the step's
   median 2.9 s -> 1.9 s (1.5/10.0/2.9 -> 3.3/1.9/1.6). It runs before any compile, in every build: build.sh, F5, ships.
2. **The run-time DLLs by MSBuild's `Copy`** (`QvrCopyRuntimeDlls`, before `PostBuildEvent`): only the DLLs that
   changed, no cmd.exe. Was the post-build event's `copy` of all 15 on every build: 163-225 ms (1.3 s under heavy load)
   -> 11-12 ms. Same 15 files in `bin\x64\Release`.
3. **`/p:QvrSkipQcCompile=1`** (`ironwail.vcxproj`, `QvrCompileQC`): for a caller that compiles the QC itself (the
   patched build.sh below). Without it nothing changes.

Checked: the header identical in its clean and dirty forms, build.sh `built` (qvr_checks pass, 0 QC warnings), smoke
run (`map e1m1`) exit 0.

## Proposed

**The kit's build.sh and qc_hash.py: `C:\OHWorkspace\qvr-kit\scratch\buildaudit_kit.patch`** (`git -C qvr-kit apply`;
measured above as C, it is most of the gain: no-op 23-28 s -> 5.5-9 s, a one-file edit 33-38 s -> 6-11 s):
- The QC compile is skipped when the last one compiled the same inputs (the QC hash) with the same compiler and flags,
  without an error or warning, and progs.dat is not newer than that compile's stamp (`scratch/.qc_built`); then it
  says "QC unchanged since its last clean compile: progs.dat kept". The shipped-compiler comparison still forces a
  compile whenever it is due. `qc_hash.py` now also hashes what the QC compile reads beyond QC/: the engine headers the
  QC includes (`Quake/vr/*_shared.h`, `vr_weapon_ids.h`) and the tree's fteqcc, so the precedence check and the
  compiler comparison rerun on those changes too (they didn't before: a stale-check bug).
- MSBuild gets `-p:QvrSkipQcCompile=1`, so a touched-but-unchanged QC file is not compiled there either.
- Stamps read with `read`, outputs scanned with bash regexes and `mapfile`, `cygpath` replaced by string edits, the
  fteqcc test and qvr_checks staleness by `-nt` tests: no cat, grep, head, tail, cksum, find or cygpath unless there is
  something to print. The remaining processes in a no-op build: python (the hash), qvr_checks, MSBuild.
- Risk: the skip trusts the hash; a QC input outside it (none known: progs.src lists only QC/ files and the two header
  globs) would not trigger a compile. Emptying `scratch/.qc_built` (or any QC edit) forces one. The fteqcc test stamp
  moved to time stamps (`scratch/.qcc_tests_pass_t`): a compiler replaced by an older-dated copy would not rerun them
  (git always writes new times).

**Not done, for the author:**
- **Find what slows process creation** (the biggest lever by far: ~1 s a process, serialised; a full rebuild is 875
  clang-cl starts). Something hooks process starts (endpoint protection, monitoring or RGB software: iCUE and
  Afterburner top the CPU list). A system setting, so not touched here. Expected: the full rebuild back towards 21 s,
  every build's fixed cost under 3 s.
- **Unity (jumbo) builds** for Quake/vr and the libraries (opus 137 files, qvr_doom 83): ~10x fewer clang-cl starts,
  so most of a branch switch's 5 minutes. Costs: a one-file edit recompiles its whole chunk (a few seconds of CPU),
  and file-local names (anonymous namespaces, statics, `using`) collide across files, which needs source renames:
  wait for the include/std:: trimming to land, then try it on one folder.
- **ccache/sccache-style caching** (clang-cl works with sccache): a tree switching branches would fetch objects
  compiled by any other tree. Needs an install. Large gain for branch switches (every worker task starts with one).
- **`qvr_checks`'s release_qc** compiles the QC again on every build (3.1 s of a CPU, in parallel with MSBuild, so off
  the critical path today); it could key on the QC hash as the precedence check does once MSBuild's own fixed cost
  falls under 3 s.
- **The version step without git** when HEAD and the index haven't changed (reading `.git` files from MSBuild): saves
  the remaining ~1-2 s, but "dirty" still needs `git status`; small gain, more fragile. Not proposed.
- lld-link's `/DEBUG:GHASH` (with `-gcodeview-ghash`): the link is 1-2 s; small gain.

## Unity builds, compile caches and linting (branch agent/buildspeed, 2026-11-29)

Since the C++ QuakeC became the default build (QC_TO_CPP.md), every build also compiles `build/qccpp`: FTEQCC's
`-cppout` writes **823 .cpp files (48 MB)**, and each one parses the same ~2.5 MB of generated headers (`qc_funcs.h`
1.3 MB, `qc_globals.h` 1.1 MB, `qc_fields.h`). That, not the engine, is now the big cost of a clean build and of a QC
edit.

### Measured (2026-11-29, tree posebake, Release no-LTO)

Wall times from one run each, with other workers building and testing (Windows CPU load 2-99% from run to run: read
the ranges, not the digits). build.sh rows are the full kit `build.sh`; "rebuild" is MSBuild `-t:Rebuild` of the sln
with build.sh's arguments.

| change | default | `QvrQcCppKeepTimes=1` | `QvrQcCppUnity=32` (+ keep-times) |
|---|---|---|---|
| clean rebuild (whole sln) | **227 s** | (same as default) | **86 s** |
| first build.sh after a branch switch (everything stale) | 158 s | | |
| no-op build.sh | 9-27 s | | 9 s |
| `vr_held.cpp` touched | 10 s | | |
| `vr_hands.hpp` touched (81 including files) | 37 s | | |
| QC edit inside one function (no new constant or local) | **96-148 s** (all 823 generated files recompile) | **26 s** (3 files) | 36 s (one group of ~26 files) |
| QC edit adding a local and a new constant | 102-104 s | 100-103 s (736 files: the globals shift) | **49 s** (all 32 groups) |

- **Why a QC edit recompiled everything (a bug, fixed behind the switch):** FTEQCC's `-cppout` keeps a file untouched
  when its text is unchanged (`cg_writefile`), but it compares its raw output with the file on disk, which
  `qc_passes.py flow` rewrote last time: so every file the pass changes is written twice on every QC compile and gets a
  new time, and MSBuild compiles all 823. `qc_passes.py --keep-times` (`/p:QvrQcCppKeepTimes=1`) gives a file whose
  final text equals the last run's its old time back (`build/qccpp/.qc_passes_times.json`: name -> hash, time).
- **What still recompiles everything:** a QC edit that adds a local, a parameter or a new constant value shifts the
  global offsets: `qc_globals.h` (included by every generated file) changes, and ~90% of the files' own text too. Only
  the unity build helps there (32 large compiles instead of 823 small ones).
- **Unity (`/p:QvrQcCppUnity=N`):** `Misc/quakevr/qc_convert/qc_unity.py` joins the generated files into N files
  `build/qccpp/qcu_NN.cpp` (the includes once, the union of the files' `constexpr int` constants, then each file's code
  behind a `#line`, so errors name the original file). A file's group is a hash of its name, so a QC edit rewrites only
  the groups whose members changed. qc_table.cpp and qc_image.cpp stay separate. Nothing had to change in the
  generated code: the only file-local names are the anonymous namespace's constants (sub-namespaces g, fld, qb), and
  across all 823 files no name has two values (checked by the script on every run: the build fails if one does).
  Group sizes with N=32: 0.3-1.9 MB (mean 1.1 MB); the largest group sets the floor of a full QC recompile. Checked:
  `qc_convert.py posebake smoke` on the unity exe, both modes: 38 cases, 0 differ (PASS).
- **Engine unity (Quake/vr, 513 files): not tried.** A rough count (`file-scope static` and anonymous-namespace names):
  1,243 names are defined in 2 or more files, touching 445 of the 513 (the test files' `test_f`, `info_f`,
  `clientStateReset` and `scratch` patterns alone are 40+ each). Quake/ (88 C files): 26 names in 11 files. Making
  Quake/vr unity-safe means renaming file-local names across most of the module; the engine's clean compile is the
  smaller half now (227 - 86 s), and its incremental builds (10-37 s) are already per file. An automatic grouping that
  only joins files without shared names is possible (the count above as input) but not done. MSBuild's own
  `EnableUnitySupport` is not used: the QC files are generated at build time and need the constants merged.

### Compile caches across the worktrees (not installed: needs his approval)

No ccache, sccache or buildcache is on the PC (cargo is, but `cargo install` is an install); nothing was downloaded.
What was checked without one:
- **MSBuild's ClangCL toolset runs one clang-cl per source file** (the tracking log has one command per file) and the
  project already uses `/Z7` (debug info in the object, no PDB server): both are what sccache/ccache need. The
  precompiled header (`/Yc`/`/Yu`, vr_pch.hpp) is not cacheable by sccache (it skips /Yu compiles); ccache 4.6+ supports
  MSVC-style PCH only in its own modes. With a cache, `/p:QvrNoPch=1` is likely the better setting (its own folders).
- **Are objects interchangeable between trees?** One TU (vr_held.cpp) compiled in this tree and in a copy at another
  path (`scratch/bs_tree2`): the objects differ in the default build, because the MSVC ABI names anonymous namespaces
  by a hash of the main file's path (`?A0x60F3AE32` vs `?A0xB98A0057`) and the debug info records the paths and the
  `-cc1` command line. **Byte-identical** objects need all of: the source passed by a relative path (MSBuild passes
  absolute ones), `/clang:-ffile-prefix-map=<tree>=.`, `-fdebug-compilation-dir=.`, `/clang:-gno-codeview-command-line`
  and `/Brepro` (no time stamp). The preprocessed text is identical only with the relative source path.
- **So:** a cache keyed on the preprocessed text and the command line (sccache) misses across trees unless it rewrites
  the tree's base path (sccache's base-directory option in its newer releases; ccache's `base_dir`). A hit from
  another tree is still a correct object (the anonymous-namespace hash only has to be consistent inside one object);
  the debug info then points at the other tree's paths unless the prefix-map flags above are used.
- **Setup to try (after approval):** a portable sccache or ccache under `C:\OHWorkspace\tools\`, copied as
  `clang-cl.exe` into a folder of its own (masquerade mode) and that folder passed as `/p:CLToolPath=<folder>`
  (`CLToolExe` stays clang-cl.exe); the real clang-cl found by the tool, a cache directory shared by every tree
  (`SCCACHE_DIR` / `CCACHE_DIR`), base directory `C:\OHWorkspace` (both trees and his checkout under it). Android: CMake
  3.22's `-DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache` in `Android/build_native.sh` (NDK
  clang with Ninja: ccache's best-supported case). Expected gain: the first build after a branch switch (158 s here;
  5 min under load) towards the no-op cost, for every worker task; each cache hit still costs one process start (the
  wrapper), which on this PC is the expensive thing (section "Measurements" above).

### Linting and dead code

- **`Misc/quakevr/compile_db.py`** writes `compile_commands.json` (git-ignored) from the last MSBuild build's own
  command lines (the clang-cl tracking log: MSBuild has no export), without the PCH, `/c` and `/WX` options. It is the
  input for clang-tidy, clangd and clang-include-cleaner, which are already in VS 2026's LLVM (22.1.3:
  `F:\VS2026\VC\Tools\Llvm\x64\bin`).
- **clang-tidy over 12 Quake/vr files** (vr_held, vr_hands, vr_menu_pages_debug, vr_nav, vr_ragdoll, vr_view,
  vr_avatar, vr_hull, vr_rigstudio, vr_motion_review, vr_agarmor, vr_flatplay; 8 in parallel: 4 s): 317 warnings with
  misc-unused-*, bugprone-* (minus the three noisiest), readability-redundant-*, plus `-Wunused`, `-Wunused-member-
  function`, `-Wunused-template`, `-Wunreachable-code`, `-Wunused-macros`. The `-Wunused*` family found nothing: clang-cl
  `/W3` is `-Wall` and the build has `/WX`, so unused locals and file-local functions are already errors. The rest is
  mostly noise or style: readability-redundant-declaration 178 (repeated extern declarations in vr_engine.hpp and
  friends), bugprone-misplaced-widening-cast 49 (`static_cast<za::SizeT>(int)` loops), unchecked atof 22, `+ 0.5`
  roundings 15, redundant casts 15, sizeof on pointers 9 (all deliberate: hashing a pointer value, byte pointers), 2
  unused parameters. No real bug in the sample.
- **Linker report (`lld-link /VERBOSE`, the Release objects relinked into scratch):** 4,220 functions discarded by
  `/OPT:REF`; 420 are defined in Quake/vr and 291 in Quake/, but nearly all were discarded because every call was
  inlined (`/Ob3`), not because they are unused. Filtered by a source search (the name appears no more often than its
  declarations), **4 are really dead**: `qvr::gfxpresets::applyStandalone`, `qvr::ragactive::clearGoals`,
  `qvr::imgui::idCheck` (a test aid, named in its header's comments) and `qvr::weaponwheel::setProvider`. The filter
  misses names shared with other uses (`add`, `reset`), so it under-reports.
- **Proposed kit check (not added):** a weekly, not per-build, `compile_db.py` + clang-tidy run with a small check
  list that found real issues elsewhere (`bugprone-use-after-move`, `bugprone-dangling-handle`,
  `bugprone-undefined-memory-manipulation`, `misc-unused-using-decls`, `misc-unused-alias-decls`) reporting only new
  findings against a committed baseline; and the linker dead-function list from a `/Ob0` link (the Debug configuration's
  objects relinked with `/OPT:REF /VERBOSE`), which would remove the inlining noise. clang-include-cleaner (unused includes) is
  the zancle/include-trimming job's tool.

### Recommendation

1. **Turn on `QvrQcCppKeepTimes=1` by default** (no risk: a timestamp kept only for byte-identical files; a QC body
   edit 96-148 s -> 26 s).
2. **Turn on `QvrQcCppUnity=32` by default** (clean build 227 -> 86 s, a QC edit that shifts globals 103 -> 49 s; a
   body edit 26 -> 36 s, the price of a 26-file group). Before that: rerun the full QC compare/suite in both modes
   once (only the smoke set ran), and the Android build (vr.cmake still compiles the 823 files: an
   `option(QVR_QC_CPP_UNITY)` reading `qcu_sources.txt` is the matching change, not done).
3. **A compile cache**: approve a portable sccache or ccache in `C:\OHWorkspace\tools`; then measure a second tree's
   first build with a warm cache (the setup above). Biggest win for workers (every task starts with a branch switch).
4. **Engine unity: no** for now (1,243 clashing names); revisit only with an automatic clash-free grouping.
5. **Linting**: compile_db.py + an occasional clang-tidy sweep with a short check list and a baseline; delete the 4
   dead functions after a look.

Switches: `QvrQcCppKeepTimes` and `QvrQcCppUnity` are MSBuild properties, so `/p:` or the environment: e.g.
`QvrQcCppUnity=32 QvrQcCppKeepTimes=1 bash <kit>/build.sh <tree>`. Pitfall seen: `-t:Rebuild` with
`/p:QvrSkipQcCompile=1` deletes `quakevr/progs.dat` (its tracking log names it an output) and does not make it again.

## Defaults, explicit project lists, sccache (branch agent/buildspeed2, 2026-11-30)

His answers (2026-11-30): keep-times on, unity 32 on after a full compare, sccache tried from a portable copy.

### What is on by default now

- **`QvrQcCppKeepTimes` 1** (ironwail.vcxproj; `/p:QvrQcCppKeepTimes=0` turns it off; the kit's build.sh passes 1 for
  older trees too). Android doesn't run the passes (it compiles the PC build's build/qccpp), so nothing to do there.
- **`QvrQcCppUnity` 32** (ironwail.vcxproj; `/p:QvrQcCppUnity=0`: the ~820 files one by one). Checked on the unity
  build: qc_cpp_compare 6/0 (all 6 scenes, state hashes; `--no-profile`, the counts differ by design since QC_TO_CPP
  step 1.6) and the whole qc_convert suite in both modes (2026-11-30, 2 lanes, 2.5 h): smoke 38 cases 0 differ,
  agrunt 232 cases 3 differ, consc 46 cases 1 differ, suite 43 cases 3 differ. Rerun twice in both modes, agrunt_20,
  agrunt_74 and agrunt_202 passed every time (flaky; qtune's older non-unity run had 20 and 74 the way this run's C++
  did); arena_6 was a VM-side timeout (C++ passed); xr_runtime fails in both modes (the mock's OpenXR runtime, not the
  QC); turned_box (no C++ result line) and reload (C++ 115/1) not confirmed by a rerun: it ran out of time.
- **Android: `QVR_QC_CPP_UNITY` ON** (vr.cmake; `QVR_QC_CPP_UNITY=0 Android/build_native.sh` turns it off): the PC
  build's qcu_sources.txt, used only when it is at least as new as qc_sources.txt (a PC build with unity off leaves the
  unity files stale). Checked: `Android/build_native.sh` (Release, "QVR_QC_CPP: the C++ QuakeC from
  build/qccpp/qcu_sources.txt", 704 steps, 106 s incremental), package_apk.sh, check_apk.sh 22/0 (no headset install).

### Explicit file lists in the Visual Studio projects (no wildcards)

VS 2026 warned "Wildcards in project items are not supported in VC projects" for ironwail (quakevr.props' `*.cpp`,
`*.h`, Box3D, mimalloc headers) and for zancle, mimalloc, recast, rnnoise and opus. Every such item is now an explicit
list written by **`Misc/quakevr/gen_vcxproj_items.py`**: the item keeps its wildcards in its Label
(`<ClCompile Label="qvr-items: ..\..\Quake\vr\*.cpp => VR" Include="...">`), the script fills Include (or Update)
and, for ironwail, the Solution Explorer folders in ironwail.vcxproj.filters (VR, VR\box3d, VR\mimalloc: the 1,000-odd
VR files are no longer loose at the project's root). The QC inputs (QvrQcSource) are listed by a target now.

Adding or removing a file stays free: each project has a generated check (`QvrItemsCheck`, before ClCompile, MSBuild
only, no process) that compares the wildcards with the lists; on a difference it runs the script and stops with
"QVR-ITEMS: ... build again" (Visual Studio reloads the project; the kit's build.sh builds again by itself, once). A
file added with Visual Studio's "Add > New Item" (a plain item in ironwail.vcxproj) is moved into the list, where it
gets the folder's options (C++23, the PCH...). `python Misc/quakevr/gen_vcxproj_items.py --check` reports without
writing. `/p:QvrItemsCheck=0` skips the check. To add a folder: a new item with a `qvr-items:` Label, then run the
script.

**Intermediate folders: `Build-<project>\x64\<config>\obj\`** (all 7 projects; OutDir, `Build-<project>\bin\...`, and
so the exe's place, unchanged). VS 2026 warned MSB8028 ("the intermediate directory (Build-ironwail\x64\Release\)
contains files shared from another project (zancle.vcxproj)"): a `zancle.tlog` (and zancle's object folders) left in
ironwail's folder by an older layout, when zancle compiled there. The projects already had folders of their own; the
new `obj\` leaf leaves such leftovers behind (the old folders can be deleted by hand). Readers updated: compile_db.py
(`obj\ironwail.tlog`), check_nopch.sh's note (`obj\nopch`), make_release.ps1 (`obj\qvr_buildver.h`). The first build
after it compiles everything once.

### sccache (opt-in: `QVR_SCCACHE=1 bash <kit>/build.sh <tree>`)

Setup (done once, nothing installed): sccache 0.19.0 (mozilla/sccache's official release, 2026-10-24: the newest one
older than two weeks), `sccache-v0.19.0-x86_64-pc-windows-msvc.zip`, SHA-256 `28be8c61...cbeac1` checked against the
release's .sha256 file and GitHub's digest, unpacked in `C:\OHWorkspace\tools\sccache\`; `tools\sccache\masq\clang-cl.exe`
is a copy of sccache.exe (its masquerade mode: it runs the real clang-cl found on the toolset's PATH).
- **The projects** (`Windows/VisualStudio/quakevr.cache.props`, imported by all 7): `/p:QvrSccache=<masq folder>` sets
  `CLToolPath` to it, one clang-cl per file (`MultiProcessorCompilation`: the ClangCL toolset otherwise compiles a
  library's files in one call, which sccache can't cache) and the flags that make an object independent of the tree's
  path: `/clang:-ffile-prefix-map=<tree>=.`, `/clang:-fdebug-compilation-dir=.`, `/clang:-gno-codeview-command-line`,
  `/Brepro`. Without the property (Visual Studio, his checkout) nothing changes.
- **The kit's build.sh** with `QVR_SCCACHE=1`: the cache in `F:\sccache\cache` (40 GB cap; `QVR_SCCACHE_DIR` for another),
  one server per tree (port 4300 + a hash of the tree's name; `SCCACHE_BASEDIRS` = the tree, so another tree's
  compiles hash the same), started from the tools folder (not inside the tree), ending 5 minutes after its last
  compile; and `/p:QvrNoPch=1` (sccache passes every `/Yu` compile through uncached; with the cache the no-PCH objects
  go to `nopch\`, the exe stays where run.sh looks). Without sccache.exe, or in a tree without quakevr.cache.props:
  the plain build.
- **Android**: `QVR_SCCACHE=<sccache.exe> Android/build_native.sh` (CMake's compiler launcher; Ninja's depfiles keep
  incremental builds right there); the server's settings from the environment (`SCCACHE_DIR`, `SCCACHE_BASEDIRS`=the
  tree). Not measured.

Measured (2026-11-30, two fresh copies of this branch: tree B `posebake\scratch\bs2_treeB` and tree C
`posebake\scratch\bs2_qvr-iw`, another path and name like his checkout's; the full build.sh, wall times from one run
each while the QC suite ran on 2 lanes beside them, so read the ratios; the object folders empty where it says clean):

| build | plain (PCH) | sccache (no PCH) | sccache: requests, hits |
|---|---|---|---|
| tree C, clean object folders | 182.7 s | **86.4 s** (cache warm from tree B) | 951 requests, 838 hits, 0 misses (100%) |
| tree B, clean, empty cache | (171.7 s, its very first build) | 118.2 s | 838 misses, 113 non-cacheable calls |
| no-op | 8.2-16.1 s | **59.0-72.7 s** | 838 hits (every file again) |
| `vr_held.cpp` touched | ~10 s (above) | 57.9 s | 838 hits |

- **Objects identical across trees**: `vr_held.obj` of B and C byte-identical (`cmp`), so a hit from another tree is
  exactly the object that tree would have compiled.
- The 113 non-cacheable calls per build are the compiles sccache passes through (the resource compile and the like);
  all 838 C/C++ compiles are cacheable once every project compiles one file per call.
- The no-PCH build had six missing declarations on next (vr_animsmooth.hpp's `struct qmodel_s` in its namespace,
  vr_bindsetup, vr_coopmarkers, vr_gfxpresets, vr_seatview, vr_text3d.hpp): fixed here (`Misc/quakevr/check_nopch.sh`
  checks it).

**Why it is not the default: MSBuild's file tracker.** MSBuild decides what to recompile from tracking logs that
FileTracker writes by watching the compiler's own file reads. With sccache the reads happen in its server, which the
tracker doesn't watch: the logs name no header, so MSBuild treats every file compiled through the cache as out of
date on every build (checked on recast: a no-op build sent all 17 files to the cache again). It is never wrong (no
stale object), but every no-op or one-file build costs every file's cache lookup (a client process and a preprocessor
run each). The ClangCL toolset has no other dependency source (cl.exe's `/sourceDependencies` path isn't wired for
clang-cl). Fixes, none done: tracking logs written from clang's own dependency output (clang-scan-deps over
compile_commands.json, one process) after a cached build; or ccache instead (no server: its preprocessor and compiler
runs are children the tracker follows; needs his approval for the download). Tried: next section.

## ccache (branch agent/ccache, 2026-11-29; opt-in: `QVR_CCACHE=1 bash <kit>/build.sh <tree>`)

Setup (nothing downloaded): ccache 4.14 was already on the machine (his MSYS2, `C:\msys64\clang64\bin`, package
`mingw-w64-clang-x86_64-ccache 4.14-1`, a native Windows build); `C:\OHWorkspace\tools\ccache\masq\` holds a copy of
ccache.exe, the same copy named `clang-cl.exe` (masquerade mode: it runs the real clang-cl found on the toolset's PATH)
and the seven DLLs it loads from clang64 (libc++, libfmt-12, libxxhash, libblake3-0, libhiredis, libzstd, libtbb12).
The cache lives in `F:\ccache\cache` (40 GB cap).
- **The projects** (`Windows/VisualStudio/quakevr.cache.props`): `/p:QvrCcache=<masq folder>`, like `QvrSccache`
  (CLToolPath, one clang-cl per file, `/Brepro`, `-fdebug-compilation-dir=.`, no CodeView command line) but without
  the prefix map: ccache with `base_dir` = the tree runs clang-cl with paths relative to the project folder, so the
  objects are tree-independent anyway, and a prefix-map argument naming the tree would itself split the hash.
  **No precompiled header under the cache (since buildprof2, 2026-11-30)**: a `.pch` names its headers by absolute
  path, so one served from the cache to another tree broke that tree's build (see "buildprof2" below).
- **The kit's build.sh** block (QVR_CCACHE=1): `CCACHE_DIR` (`QVR_CCACHE_DIR` for another folder under `F:\ccache`),
  `CCACHE_BASEDIR`=the tree, `CCACHE_NOHASHDIR` (the working folder isn't in the objects), `CCACHE_DEPEND` (depend
  mode: a miss compiles once, no separate preprocessor run: cold builds 303 s without it, 200 s with), the sloppiness
  above, and **the build's TEMP/TMP set to `F:\ccache` with `MSBUILDDISABLENODEREUSE=1`**. The last is the trick that
  makes it work: FileTracker logs ccache's own reads and writes too, including the cache's stats counters that change
  on every compile, so every file looked out of date again (a "no-op" recompiled 570 files). FileTracker never logs
  files under the temp folder (MSBuild's FileIsExcludedFromDependencies), so the cache sits under the build's temp
  folder; fresh nodes because a reused MSBuild node keeps the temp folder it started with. (`ExcludePath` /
  `ExcludedInputPaths` didn't help: the ClangCL MultiToolTask still compared the stats files.)

Measured (2026-11-29, fresh clones of this branch under `quest\scratch\`, the full build.sh, Release no-LTO, one build
at a time but other workers building beside them; "cold" = an empty cache, "warm" = a fresh clone at another path
whose cache was filled by the cold one; the incremental rows alternate a plain and a ccache tree; the "edit" rows
append a comment line):

| build | plain (PCH) | ccache (PCH, depend mode) | ccache hits | sccache (no PCH, BUILD_SPEED above) |
|---|---|---|---|---|
| fresh tree, cold cache | 169 s, 181 s (463 s outlier: machine load) | 198 s, 201 s | 0 / 955 | 118 s |
| fresh tree, warm cache (another tree's) | (same as above) | **95 s, 113 s** | 955 / 955 | 86 s |
| no-op | 14 s, 6 s | 15 s, 7 s | (nothing compiled) | 59-73 s |
| `vr_held.cpp` touched | 10 s, 9 s | 10 s, 10 s | 1 / 1 | 58 s |
| `vr_menu.hpp` touched (47 files) | 30 s, 28 s | **14 s, 14 s** | 47 / 47 | - |
| `vr_held.cpp`, a comment added | 10 s, 10 s | 12 s, 11 s | 1 miss + 1 / 1 | - |
| `vr_menu.hpp`, a comment added | 29 s, 30 s | **18 s, 16 s** | 47 / 47 | - |

- **Objects identical across trees**: all 955 objects of two ccache trees at different paths byte-identical (the exe
  differs only by its PDB path, as plain builds do). A plain and a ccache object differ (`/Brepro`, relative paths).
- **Incremental builds stay incremental**: no-op and one-file builds compile what plain builds compile; a touched
  header (or a comment-only edit, which leaves the preprocessed text the same) is served from the cache.
- **Smoke**: the final block on the quest tree: a cold build into `F:\ccache\cache` (171 s, 955 misses), a no-op
  (7 s, nothing compiled), and the exe loads e1m1 and runs (run.sh smoke). (run.sh can't run a nested tree name such
  as `quest/scratch/x`: its lock folder isn't created with -p and it waits 40 min.)
- A real code edit in a header is a miss for every file including it: about the plain time plus ccache's lookups.
- Earlier attempts in the same tree, kept for the record: without depend mode a cold build took 303 s (a separate
  preprocessor run per file, the PCH-heavy Quake/vr files preprocessed in full); without `NOHASHDIR` and with the
  prefix map, another tree got 0 hits.

**Recommendation.** Not a clear win on all five measures (a cold build is ~18% slower: one clang-cl per file and the
cache writes), so it stays opt-in here. For the workers it is worth turning on in the kit (`QVR_CCACHE=1` by
default): the cache is shared by every worktree, so a cold build happens once per compiler or flag change while a
new or re-synced worktree's first build halves (95-113 s vs 169-181 s), header touches halve, and no-op and one-file
builds cost the same. Not for his Visual Studio builds: the debugger needs absolute source paths (`/Brepro` and
relative paths make it look relative to the tree), it needs the kit's temp-folder setup that the IDE doesn't do, and
his checkout rarely builds from scratch. sccache stays wired but is superseded (its server defeats the tracker).

## Compile-time profile and his Visual Studio build (branch agent/buildprof, 2026-11-30)

His question: why does a full build take ~3 minutes when the code avoids the standard library? Measured on next
(09580a08a) in tree menuvis with his exact path: `ironwail.sln`, Release|x64, VS 2026's MSBuild, `-m` (all 32 threads,
as the IDE: CL_MPCount unset = 32), `-t:Rebuild` after touching `QC/progs.src` (so the QC steps run too), binary log
(`/bl`) + `/clp:PerformanceSummary`; clang `-ftime-trace` (granularity 500 us) through `_CL_` in a second rebuild;
ClangBuildAnalyzer (Vittorio's build in `C:\OHWorkspace\tools\ClangBuildAnalyzer`, commit fe1dd44 of 2026-03-19:
nothing downloaded). Other workers were building the whole time: Windows CPU load 55-86% mean per run (14-32 other
clang-cl processes running), so read ratios, not digits. Traces, logs and binlogs: `F:\qvr_buildprof\`. The binlogs
were read with a 60-line C# replayer on MSBuild's own `BinaryLogReplayEventSource` (`F:\qvr_buildprof\tools\bp_binlog.cs`, with the
analysis scripts used below; compiled with the .NET Framework's csc: one CSV row per project/target/task with its start and end).

### Where the 167 s of his full build go (run A: rebuild + QC edit, load 55%)

| phase (critical path, in order) | s | what |
|---|---|---|
| referenced libraries | 15 | ironwail's `ResolveProjectReferences` waits for mimalloc, zancle, recast, opus, rnnoise; **opus (137 C files) is the long pole**: the ClangCL toolset compiles a library without MultiProcessorCompilation in **one serial clang-cl call** (13.7 s; 25-58 s under heavier load) |
| `QvrCompileQC` (FTEQCC -> progs.dat) | 5.2 | |
| `QvrQcCppGenerate`: FTEQCC again with `-cppout` | 6.4 | **the same compile a second time** (it writes the same progs.dat, byte-identical) |
| `QvrQcCppGenerate`: `qc_passes.py` | 11.3 | 823 files x 3 passes, one Python process, each file read and written 3 times |
| unity files, built-in image | 0.9 | |
| `ClCompile`: MultiToolTask batch 1 (PrecompiledHeader=Use: ~580 engine files) | 77 | |
| `ClCompile`: MultiToolTask batch 2 (NotUsing: the 34 generated QC C++ files, vr_menu*, misc) | 45 | starts only when batch 1 has ended |
| resources + link (lld-link, no LTO in Release) | 3.3 | the link is not a cost |

(qvr_doom builds beside ironwail, not on its path. The kit's build.sh path is the same MSBuild with
`QvrSkipQcCompile=1`: build.sh compiles the QC itself with the same FTEQCC, so it also compiles the QC twice; its own
steps add ~5-9 s on a no-op, measured in the sections above.)

### What the compiler does (ClangBuildAnalyzer / -ftime-trace, run B)

956 TUs, **914 CPU-s: frontend (parsing) 243, backend (optimisation + codegen) 641**. By part:

| part | TUs | CPU-s | frontend | backend | longest TU |
|---|---|---|---|---|---|
| generated QC C++ (`build/qccpp`: 32 unity files + qc_table + qc_image) | 34 | **422** | 70 | **351** | 18.6 |
| Quake/vr (engine VR module) | 516 | 395 | 134 | 235 | 9.6 (vr_menu) |
| Quake/ (C engine) + misc | 140 | 40 | 14 | 25 | 2.2 |
| imgui | 7 | 14 | 3 | 11 | 4.2 |
| opus / qvr_doom / mimalloc / zancle / recast / rnnoise | 259 | 43 | 22 | 19 | 6.1 (mimalloc static.c) |

- **The generated game code is now the biggest single cost: 46% of all compile CPU, 83% of it backend** (24,836 small
  functions at /O2 /Ob3 with full /Z7 debug info). It is spread thin: the slowest single generated function is
  `qc::SUB_CopyEntity` at 0.6 s. Variants of `qcu_10.cpp` (the slowest, 18.6 s; one run each under load, ±20%):
  /Ob2 17.6 s, **line tables only (`-gline-tables-only`) 14.3 s (object 8.9 -> 5.2 MB)**, no debug info 15.1 s, /O1
  21.0 s, as built again 15.0 s. Only the debug-info cut is clearly real (~20%).
- **The standard library is not the problem.** 466 of 931 TUs parse at least one MSVC STL header, but nearly all of
  it is one chain: **GLM's `detail/compute_vector_relational.hpp` includes `<limits>`, whose `<cwchar>` pulls the
  UCRT's `wchar.h` -> `intrin.h` -> `immintrin.h`** (17.3 s over the 33 generated unity files, 0.52 s each, through
  `qccpp_rt.h` -> `vec3.hpp`; 2.5 s more in the 9 engine TUs that include glm.hpp outside the PCH). Other STL entries are
  small: zancle's ThreadPool.cpp (concurrentqueue: `<algorithm>`, `<chrono>`, `<mutex>`, `<thread>`: 2.7 s, one TU),
  NIS_Config.h `<algorithm>` (vr_upscale, 0.26 s), glm `<cmath>`/`<cstddef>`/`<type_traits>` (~0.8 s each in total).
  No `<functional>`, `<string>`, `<vector>` or `<map>` in any TU's top includes.
- **windows.h**: 50 TUs, 14.5 s in total (29 include it directly: pl_win, sys_sdl_win, vr_alloccount...; net_sys.h
  -> winsock2.h 6; vr_backend_openxr_internal.hpp 5; zancle's WindowsHeader.hpp 3).
- Other expensive headers: `qccpp_rt.h` 26.9 s (34 x 0.79 s: GLM + quakedef.h), `vr_cvars.hpp`+`.inc` 17.6 s (438
  includers x 40 ms), `vr_box3d_internal.hpp` 9.0 s (27 x 334 ms), `vr_tunables.hpp`+`.inc` 13 s, `qc_funcs.h` 7.0 s,
  `vr_menu_internal.hpp` 5.9 s (8 x 740 ms). Heaviest engine functions: `menu_detail::row` 2.3 s, mpavatar `copies()`
  2.0 s, `VR_SetupViewEntities` 1.5 s, rigstudio `pushAimUndo` 1.3 s (all big functions with many inlined calls).

### Why 914 CPU-s on 32 threads take ~120 s of ClCompile (the schedule)

From the traces' start times (`bp_sched.py`): **during batch 1 only 3-9 clang-cl compile at once on average**
(of 32 slots), during batch 2 ~30. The engine files are short (0.6 s of CPU each) and MultiToolTask starts them at
~10-20 a second: each compile is **two processes, Tracker.exe and the clang-cl it injects** (the file tracker MSBuild
needs for incremental builds), started one after another by the MSBuild node. So the engine batch is bound by process
starts, not by the CPU (load stayed under 100%), and the 422 CPU-s of generated code then runs as a separate batch
after it. Process creation itself is fast again now (`clang-cl --version` 80 ms each, 16 in parallel 0.3 s; it was ~1 s
on 2026-11-22).

### Tried and dropped (measured)

- **Libraries with MultiProcessorCompilation** (one clang-cl per file, in parallel): **slower**: opus 13.7 s -> 28.8 s
  (137 tiny files: the per-file Tracker + clang-cl start costs more than compiling them serially in one process).
  Reverted.
- **Every ironwail compile in one MultiToolTask call** (a target turning `PrecompiledHeader=Use` into `/Yu` in the
  options, the generated files first): built and correct (all 582 PCH users kept their /Yu and /Fp), but three
  back-to-back ironwail rebuilds gave ClCompile 87 s and 106 s (one batch) vs 97 s (two batches): no gain beyond the
  noise: the 34 long files take the 32 slots first and the engine's starts wait behind them. Not kept; an interleaved
  order (a generated file after every ~10 engine files) or a slot count above the cores for ironwail only would be the
  next try.

### What landed

| change | before | after |
|---|---|---|
| **One QC compile in the IDE build**: in the C++ QuakeC build (QvrQcCpp 1) `QvrCompileQC` no longer compiles; `QvrQcCppGenerate`'s -cppout compile writes the same progs.dat (checked byte-identical) and now runs the progs-format check; its Outputs include progs.dat, so a rebuild that deleted progs.dat regenerates it | FTEQCC twice per QC edit (5.2 + 6.4 s) | once (-5 s per QC-edit build in VS) |
| **`qc_passes.py` in parallel**: each generated file read and written once (all passes in memory), the files spread over up to 16 worker processes (`--jobs N`, `--jobs 1` = in-process); same output (diff of a fresh -cppout run through the old script and the new one, serial and parallel: identical, same counts line) | 12.2 s | **2.5 s** (every QC edit, VS and build.sh) |

Together a QC-edit build saves ~15 s before the first compile starts (A: QC steps 22.9 s; A2 with both: 15.5 s
under heavier load, the FTEQCC run itself 10.4 s there).

### Ranked fixes not done (estimates for his full build, 167 s)

1. **Fewer, larger compiles for the engine** (the batch-1 bottleneck is ~650 process pairs): unity groups for
   Quake/*.c (88 C files, few clashing names: 26 in 11 files, see "Unity builds" above) and a clash-free automatic
   grouping for Quake/vr. Estimate: batch 1 77 s -> ~20-30 s. Biggest lever; needs renames, a design pass first.
2. **DONE (gamedebug, 2026-11-30, his go: "drop the debug info for 20% faster compile time")**: the game code
   (Quake/game/*.cpp, no longer generated) compiles with `/clang:-gline-tables-only` (quakevr.props, the Game
   items' AdditionalOptions) instead of full /Z7. See "Line tables only for the game code" below.
3. **Overlap the generated code with the engine batch** (the dropped one-batch change, with an interleaved order):
   up to the whole batch 2 (31-45 s) if the starts and the long files share the slots well; measured nothing yet.
4. **Libraries in parallel without per-file processes**: split opus into 3-4 projects (or one clang-cl call per
   folder) so the 15 s serial call becomes ~4-5 s: -10 s on every full build's critical path. Or drop the
   ProjectReference wait: ironwail's compile doesn't need the libraries, only its link does.
5. ~~GLM without `<limits>`~~: done, our own GLM fork ("GLM fork" below); intrin.h then comes through SDL instead.
6. **Merge the kit's QC compile into MSBuild's** (build.sh compiles progs.dat, then MSBuild's -cppout compiles it
   again): -6-10 s per QC edit for workers; a kit change (build.sh keeps its warning check by reading MSBuild's FTEQCC
   output instead).
7. Small: windows.h out of the 29 direct includers that only need a type or two (~8 CPU-s); a PCH for
   `qccpp_rt.h` (27 CPU-s; also puts the generated files into the PCH batch, see 3).

## GLM fork (branch agent/glmvendor, 2026-11-30)

His words: "Fork and vendor GLM and remove limits, also see if you can apply additional compile-time optiomizations."
`Quake/vr/external/glm` is now **our fork of GLM 1.0.1** (its README.QVR.md says what changed and how to update):
the core includes no standard header (`<limits>`, `<cmath>`, `<cfloat>`, `<climits>`, `<cstddef>`, `<cstdint>`,
`<cstring>`, `<type_traits>` gone; `<cassert>` -> `<assert.h>`); the pieces it used come from `detail/qvr_std.hpp`
(Zancle's limits, integer types and `__make_unsigned`; the math functions as overloads on clang's builtins, the same C
functions the standard overloads call). **Bit-exact**: `Misc/quakevr/glm_check/glm_check.sh` runs the GLM functions
Quake VR uses on fixed inputs and special values (96 functions, 256 inputs each, hashed) against the same program built
with upstream GLM (`glm_check_upstream.txt`): 96/96; `--all-headers` compiles every ext/gtc/gtx header too.

**What the user code lost**: every VR file had `<cmath>`'s float overloads (`sin(float)`...) through GLM; a C++ file
calling the unqualified C name with a float would now silently take the double function. A syntax-only compile of every
C++ file (VR and game code) with those global float overloads declared deleted found one such call: the voice meter's
`exp` (now `za::exp`, the float one it had); three `fabs` calls (exact either way) stay. Nothing else needed an include.

### Numbers

One file's parse (clang-cl `/Zs`, best of 7, loaded machine):

| includes | before | after |
|---|---|---|
| `glm/vec3.hpp` (every game-code file, through `game_rt.h`) | 582 ms, 230 headers (184 system) | **44 ms**, 35 (6) |
| `glm.hpp` + `gtc/quaternion.hpp` (the VR PCH's GLM) | 727 ms, 410 (195) | **164 ms**, 197 (6) |

His full build path (`ironwail.sln` Release|x64 `-t:Rebuild`, VS 2026 MSBuild `-m`, `-ftime-trace`, other workers
building: the wall times are not comparable, the CPU-s are):

| | before (origin/next a2651ca43) | after |
|---|---|---|
| compiles | 1631 | 1628 |
| frontend (parsing) | 838.9 CPU-s | **763.4** (-75) |
| backend | 548.2 CPU-s | 521.5 (noise: nothing changed there) |
| wall (machine's mean CPU load) | 349 s (67%) | 158 s (56%) |

Top 10 headers by include cost (ClangBuildAnalyzer; total ms = count x avg):

| before | after |
|---|---|
| game_rt.h 710 x 625 ms | game_rt.h 710 x 563 |
| **intrin.h 735 x 352** (709 via glm `<limits>` -> `<cwchar>` -> wchar.h) | quakedef.h 719 x 518 |
| game_funcs.h 709 x 145 | **intrin.h 736 x 326** (now via quakedef.h -> SDL) |
| quakedef.h 719 x 131 | game_funcs.h 709 x 141 |
| game_globals.h 708 x 79 | game_globals.h 708 x 77 |
| SDL.h 756 x 36 | SDL.h 756 x 36 |
| stdio.h 854 x 16 (via glm `<limits>` -> `<cstdio>`) | stdio.h 854 x 16 |
| `<cstdio>` 720 x 19 (glm) | windows.h 50 x 233 |
| windows.h 50 x 272 | string.h 1019 x 10 |
| vr_cvars.hpp 438 x 20 | stdlib.h 921 x 9 |

**Why only -75 CPU-s**: since qcswitch the game code is 710 files (`Quake/game`), each including `game_rt.h` ->
`quakedef.h`, and intrin.h (~0.27 s of clang's every-x86-intrinsic headers in MSVC mode) didn't go away: it was first
reached through GLM's `<limits>`, now through `quakedef.h` -> `q_stdinc.h` -> `SDL_endian.h` (and `SDL.h` ->
`SDL_cpuinfo.h`), both `#include <intrin.h>` under `_MSC_VER`. The STL headers GLM pulled (`<limits>`, `<cwchar>`,
`<cstdio>`, `<cmath>`, `<xtr1common>`...) are gone from every file; intrin.h moved.

### For the build worker that follows (unity/PCH/project settings were left to it)

1. **The game code's 710 files parse ~0.78 s each before their own code** (game_rt.h 0.56 + game_funcs.h 0.14 +
   game_globals.h 0.08: ~550 of the 763 frontend CPU-s). A PCH for the game files (`game_rt.h`, `game_funcs.h`,
   `game_globals.h`, `game_fields.h`: generated, but they change together with every QC edit anyway) would cut most of
   it; or unity groups of them.
2. **intrin.h through SDL** (736 files x 0.33 s = ~240 CPU-s): q_stdinc.h includes `SDL_endian.h` for the byte order
   and swaps (clang has `__BYTE_ORDER__` and `__builtin_bswap*`), and quakedef.h includes `SDL.h` and `SDL_opengl.h`
   for the whole engine. A game-code engine header without SDL (the game uses edicts, progs, cvars, the console,
   mathlib, sounds: none of SDL or GL) would take intrin.h, SDL.h and SDL_opengl.h out of 710 files. A refactor of the
   engine's header hub: a design pass first.
3. windows.h: 50 files x 0.23 s (~12 CPU-s), unchanged: small.

### Line tables only for the game code (branch agent/gamedebug, 2026-11-30)

Quake/game/*.cpp (46% of compile CPU, 83% of it backend) now compiles with `-gline-tables-only` instead of full /Z7
(`/clang:-gline-tables-only` in the Game items' AdditionalOptions, Windows/VisualStudio/quakevr.props; the last -g option
wins over the /Z7 the props set for everything). The engine and libraries are unchanged; the CMake/Makefile/Android
builds carry no debug-info flag for the game code, so there was nothing to drop there.
- Checked in the linked pdb (llvm-pdbutil): a game object's functions (`qc::...`) have line info (file:line in stacks,
  breakpoints by line, line stepping) and **0 S_LOCAL records** (no local variables or types in the debugger there).
- Compile time: measured on the shared machine (other workers building, load 50-85% the whole time), game-only rebuilds
  (touching Quake/game/game_rt.h, which every game file includes): before 104 / 156 / 185 s, after 205 s (load 85%): the
  noise (+-50%) swamps a 20% effect, so no clean wall figure; the earlier controlled -ftime-trace measurement of the
  slowest file (qcu_10: 17.6 -> 14.3 s, object 8.9 -> 5.2 MB) stands as the estimate (~20%). Re-measure on an idle machine.
- Debugging game code in Visual Studio: breakpoints and stepping work; to inspect locals, remove the flag for the file
  (or the whole Game item group) for a debugging session.

## buildprof2: re-profile after the C++ switch; ccache fixed; one batch; game unity; libraries at link time (2026-11-30)

Tree menuvis, his path: `ironwail.sln` Release|x64, VS 2026 MSBuild, `-m` (all 32 threads), no compile cache,
`-ftime-trace` through `_CL_` (`scratch/bp2_ms.sh` in the tree). Other workers built the whole time: **machine load
51-77% per run**, so the main figure is compile CPU-s (the sum of the traces' per-TU times, which load inflates too) and
the A/B runs alternate. Logs, binlogs, traces: `F:\qvr_buildprof\bp2\`.

**ClangBuildAnalyzer report**: `docs/vr-port/archive/build_reports/cba_2026-11-30.txt` (full `--analyze` of the non-unity
rebuild, next 8d1631a2f, before glmvendor's GLM):

| | value |
|---|---|
| TUs / compile CPU | 1,628 TUs: frontend 730 s, backend 439 s |
| game code (711 TUs) | 792 CPU-s, **589 of it parsing** (0.83 s a file, before its own code) |
| `game_rt.h` | 422 CPU-s (711 x 593 ms): mostly `intrin.h` (249 CPU-s; then via GLM `<limits>`, since glmvendor via SDL) |
| `game_funcs.h` / `game_globals.h` / `quakedef.h` | 89 / 50 / 88 CPU-s |
| engine VR (579 TUs) | 360 CPU-s (vr_menu 9.9 s, the longest TU) |
| libraries (opus 137 TUs, qvr_doom, mimalloc, recast, rnnoise, zancle) | 25 CPU-s |
| slowest functions | `menu_detail::row` 3.3 s, mpavatar `seat::part` 1.7 s, `ImFontAtlasBuildUpdateBasicTexData` 1.0 s |

Schedule of that rebuild (273 s, load 54%; binlog replayed with `bp_binlog.exe`): libraries 0.6-18 s (opus 17 s, four
serial clang-cl calls, one per folder; ironwail's compile waited for them), the engine batch (PCH users) 20-83 s, then
**the 711 game files as a second batch, 83-269 s** (186 s for 792 CPU-s: ~4 files started a second), link 3 s.

**What changed (each measured; all on by default now):**
- **ccache fixed, on again in the kit** (`QVR_CCACHE=0`: plain). Cause: a `.pch` served from the shared cache names its
  headers by absolute path; menuvis got tree quest's `vr_pch.pch` ("previous definition is here:
  C:\OHWorkspace\qvr-agents\quest\...\glm\detail\qualifier.hpp") and GLM's `#pragma once` didn't match the local copy;
  with include guards it would have built against the other tree's headers, and failed once that tree changed or went.
  Fix: no precompiled header under a cache (quakevr.cache.props `QvrCacheNoPch`: every Create/Use becomes NotUsing,
  quakedef.c's C PCH too; the kit passes `QvrNoPch=1`, and uses the cache only in trees that have the target). Proof:
  menuvis cold (1,373 misses, rc 0; 1,456 s only because the kit's CPU pool gave it 2 threads), a fresh clone at another
  path warm (152 s, 1,631 hits / 1 miss, rc 0), a `vr_menu.hpp` touch (47 hits, 9.5 s), smoke runs.
- **One compile batch** (`QvrOneBatch`; `/p:QvrOneBatch=0` off): the PCH users' `/Yu` and `/Fp` go into their options,
  so every ironwail file is in one MultiToolTask batch, the game files first; the .pch is still created before it.
- **Game unity groups of 8** (`QvrGameUnity`; `/p:QvrGameUnity=N`, 0 off): `Misc/quakevr/game_unity.py` joins the game
  files 8 at a time in path order into `$(IntDir)gameunity\gu_<member>.cpp`, each member with `g`/`fld`/`qb` (its
  file-local constant namespaces) #defined to names of its own; game_table.cpp stays alone; files rewritten only when
  their text changes; skipped for the IDE's single-file compile. Errors still name the game file (it is #included).
- **Libraries at link time** (command-line builds; `/p:QvrLibsLinkOnly=0` off): ironwail's `ResolveProjectReferences`
  only asks for the library paths, and a target before Link builds them with the standard reference properties (in a
  solution build MSBuild just waits for the build another node already did). The IDE orders projects itself: unchanged.

| full `-t:Rebuild` (his path) | wall | load | compile CPU-s | game TUs / CPU-s |
|---|---|---|---|---|
| base (libraries first, two batches, no unity) A / B | 377.6 / 231.0 s | 63 / 55% | 1,645 / 1,326 | 711 / 1,207, 897 |
| libraries at link time only | 290.2 s | 52% | 1,239 | 711 / 827 |
| one batch only | 175.5 s | 60% | 1,423 | 711 / 1,019 |
| unity 8 only | 121.0 s | 51% | 762 | 90 / 382 |
| **all four** A / B | **170.7 / 113.1 s** | 55 / 57% | 862 / 890 | 90 / 459, 457 |
| after merging glmvendor: base A / B | 208.0 / 188.2 s | 52 / 57% | 1,164 / 1,322 | 712 / 735, 930 |
| after merging glmvendor: **all four** A / B | **116.0 / 54.0 s** | 64 / 77% | 863 / 942 | 91 / 391, 380 |

| game group size (game-only rebuild: game_rt.h touched) | wall | load | game CPU-s | longest TU |
|---|---|---|---|---|
| none (one file a TU) | 91.6 / 112.5 / 89.9 s | 54-55% | 792 / 763 / 768 | 4.0 s |
| **8** | 37.1 s | 77% | 376 | 11.0 s |
| 16 | 37.7 / 34.3 s | 76-83% | 583 / 381 | 24.6 s |
| 32 | 46.2 s | 75% | 446 | 34.4 s |
| 64 | 67.1 s | 70% | 352 | 57.3 s |

One-game-file edit (`world.cpp` touched, Build): one file a TU 8.8 s (0.5 CPU-s compiled); groups of 8 12.4 / 8.9 s (its
group 2.5 CPU-s; an average group 4.2, the largest 12); groups of 16 14.5 s. Groups of 8: a game-only rebuild 2.4x faster
at half the CPU, an edit within a few seconds of before; bigger groups only make the longest group the tail.

- **Line tables only (gamedebug), game-only rebuild, interleaved**: with the flag 788 / 850 game CPU-s, with `/Z7`
  appended after it (`_CL_`) 853 / 877: ~5%, inside the noise; the game backend is small now (206-216 CPU-s) next to its
  parsing (and not checked that the appended /Z7 really restored full debug info).
- **Opus split: not done.** With the libraries off ironwail's critical path in command-line builds (they finish long
  before the link, even opus at 70 s under load) a split changes no wall time there; only the IDE, which still waits for
  the libraries, would gain (four opus part projects in the solution, or an instance per folder via `AdditionalProperties`).
- Next levers: `intrin.h` through SDL in every game file (glmvendor's item 2: a game-side engine header without SDL);
  `game_funcs.h` + `game_globals.h` (now parsed once a group); vr_menu (9.9 s, the longest TU, the tail of a rebuild).

## Includes (branch agent/includes-N, from 2026-11-30): every file includes only what it needs

His ask (2026-11-30): untangle the include graph, no umbrella headers, SDL only where it is called, a tool-driven loop.
One phase a branch, each mechanical (include lines and header splits, no behaviour change), built on PC and Android.

**The loop** (`Misc/quakevr/includes/`):
- `make_compile_commands.py`: `compile_commands.json` (git-ignored) from MSBuild itself (the C++ targets'
  `GetClCommandLines`, what IntelliSense asks for; Release|x64, one file a compile, no PCH; the C++ standard added back).
- `include_check.py <files|dirs>`: clang-include-cleaner (VS 2026's LLVM, the build's clang) over them: per file the
  includes it would drop (`-`) and add (`+`); `--edit` applies. include-what-you-use was not needed.
- `header_cost.py [--c] [--like FILE] <header>`: what including a header costs alone (best of 3, -ftime-trace) and its
  include tree's expensive nodes. The cheapest, steadiest measure while other workers build.
- `profile_build.sh <tree> <label> [msbuild args]`: a timed `-t:Rebuild` of ironwail.sln as buildprof2 measured it (his
  path: Release, PCH on, -m, no cache), `-ftime-trace` on every compile; `cpu_sum.py` adds the CPU-s by part,
  ClangBuildAnalyzer ranks the headers (`top_headers.py`). Output in `scratch/inc_prof/`.
- `sdl_users.py` / `sdl_narrow.py`: the files that call SDL beyond quakedef.h's core headers; replace a file's `SDL.h`
  with the SDL headers it uses (include-cleaner's insertions), skipping platform layers and files with other-OS branches.

**includes-1** (quakedef.h, q_stdinc.h, SDL, windows.h):
- quakedef.h cost 238 -> 88 ms in a C++ file, 203 -> 76 ms in a C file (header_cost, quiet machine; interleaved under
  load: 446 -> 112 and 287 -> 91). Of the 238 ms, 146 were `SDL_endian.h` -> `<intrin.h>` through q_stdinc.h: byte
  order and swaps now come from compiler builtins (`q_endian.h`). The full `SDL.h` (its SDL_audio.h brings
  SDL_endian.h again) is no longer in quakedef.h for any file: only SDL_stdinc/assert/atomic/version/opengl, as the VR
  module already had. game_rt.h alone: ~590 ms (CBA avg in a game group) -> 105 ms.
- quakedef.h's own declarations moved to `q_version.h` (also the .rc's and CMake's version source), `q_limits.h`,
  `q_items.h`, `host.h`, `filelist.h`, `download.h`; quakedef.h includes them (no includer changed yet).
- SDL: 9 engine files that call SDL include `q_sdl.h` (all of SDL); 40 more replaced `SDL.h` with the SDL headers they
  call (`SDL_timer.h`, `SDL_video.h`, `SDL_gamecontroller.h`, ...). Left with all of SDL: the platform layers
  (main/sys/pl/in/snd/gl_vidsdl), files with non-Windows branches (host.c, host_cmd.c, vr_main, vr_glutil, ...), and
  steam.c / vr_voicenotes (SDL_Quit / SDL_InitSubSystem live in SDL.h itself).
- windows.h: the 26 engine files that call the Windows API include `q_windows.h` (WIN32_LEAN_AND_MEAN, NOMINMAX).

| full rebuild (his path, profile_build.sh) | wall | machine load | compile CPU-s | frontend | game frontend |
|---|---|---|---|---|---|
| before (next 1fa2ad9c2) | 58.4 s | 72% | 952 | 293 | 105 |
| quakedef.h / q_stdinc.h / SDL core | 77.5 s | 58% | 773 | 229 | 70 |
| + SDL narrowed | 55.4 s | 72% | 897 | 269 | 71 |
| + merged next 1bb4eb1da | 81.0 s | 50% | 677 | 193 | 58 |

Other workers built throughout (the load column is the whole machine's), so wall and CPU-s swing by +-20%; the game
frontend (91 unity groups, each parsing game_rt.h once) is the steadiest line: 105 -> 58-71 CPU-s. Top headers before:
quakedef.h 54.8 s (x101, 542 ms), game_rt.h 53.9, intrin.h 37.6, windows.h 15.5, game_funcs.h 15.3; after: game_rt.h
17.6 (191 ms), immintrin.h 15.8, quakedef.h 15.7 (155 ms), intrin.h 15.2 (x69: SDL video/audio users, verstable.h),
game_funcs.h 12.2, windows.h 11.7, SDL.h 7.7 (x27). In the kit's ccache build (no PCH) every engine and VR file parses
quakedef.h, so the per-file saving (~150 ms) applies to ~660 files there.

Next (includes-2...): replace `#include "quakedef.h"` in each engine file with what it uses (include_check.py), moving
SDL_opengl.h to the GL files; vr_engine.hpp (glm 84 ms + quakedef.h); the game headers once vmimage ships.

**includes-2** (engine headers self-contained, engine C files without quakedef.h, OpenGL in q_gl.h):
- `header_fix.py` made every quakedef.h header (and the codec, net, json, steam, vr_api headers) compile on its own:
  it compiles a header alone, adds the earlier header that defines the first unknown name (a symbol index of
  Quake/*.h; SDL core names, GL names -> `q_gl.h`, C library names -> q_stdinc.h) and repeats. `header_selfcheck.py`:
  59 -> 9 headers not self-contained (the rest are data tables and internals: anorms.h, gl_warp_sin.h, qs_bmp.h, ...).
- `q_gl.h`: SDL_opengl.h with the APIENTRY trick, included by the GL headers (gl_model.h, glquake.h, gl_texmgr.h ...).
- `replace_umbrella.py`: 72 of the 84 engine C files include what they use instead of quakedef.h (clang-include-cleaner's
  insertions; `add_system.py` adds the C library headers quakedef.h brought, e.g. math.h; each file includes its own
  header). Skipped: 12 files with non-Windows branches, which the tool cannot see (host.c, sys_sdl_unix.c, net_bsd.c ...).
- `obj_compare.py <rev>` proves the change mechanical: each file compiled before and after (Release, /Brepro, no debug
  info) gives a byte-identical object: 68 of 72; zone.c, bgmusic.c, snd_dma.c, snd_mix.c differ only in `__LINE__`
  constants (asserts; the include lines moved). It caught one the build could not: gl_rmisc.c without mathlib.h lost
  `USE_SIMD` (r_simd silently compiled out). Run it after every include change.
- The engine C PCH stays for his path (`QvrEnginePch` in quakevr.props): quakedef.h forced in (/FI) like vr_pch.hpp,
  so the files' own includes are checked only by builds without it (the kit's ccache build, QvrNoPch=1). Without the
  forcing his path's engine C went 30 -> 45 CPU-s (each file parsed its headers); with it, 30 as before.
- Profiled rebuild after merging next: 777 CPU-s at load 55% (engine-vr 368, game 350, engine-c 30), wall 69 s:
  in the noise of includes-1's runs; this phase's gain is in builds without the PCH (kit, ccache) and in what an edit
  recompiles. Top headers: game_rt.h 21.2 s, quakedef.h 18.9, immintrin.h 17.5, intrin.h 17.1, game_funcs.h 17.0,
  windows.h 12.9, game_globals.h 9.1, vr_cvars.hpp 8.0, SDL.h 7.7, q_stdinc.h 7.5.
- Next (includes-3): vr_engine.hpp (glm + all of quakedef.h in each of the 582 VR files without PCH): the engine headers
  need their own `extern "C"` before a VR file can include them directly; then the game headers after vmimage.

**includes-3** (engine headers with their own `extern "C"`, VR files without vr_engine.hpp, the 12 skipped engine files):
- `extern_c.py`: the 45 quakedef.h headers carry `#ifdef __cplusplus extern "C" {` after their leading #includes (zone.h's
  partial one widened), so C++ includes them directly; declarations keep the C linkage vr_engine.hpp gave them.
- vr_engine.hpp's own declarations are split by subsystem: `vr_engine_{render,draw,console,server,sound,zone}.hpp`, each
  including only the engine headers its types need. vr_engine.hpp is now an umbrella (glm, quakedef.h, the six parts)
  used only by vr_pch.hpp (his path's PCH). glm's `countof` is parenthesised (the engine's `countof` macro broke it
  when glm came after an engine header), so include order no longer matters.
- `replace_vr_engine.py`: each of the 468 VR files that included vr_engine.hpp includes what it uses instead
  (clang-include-cleaner's insertions: `<glm/glm.hpp>` and `<glm/gtc/quaternion.hpp>` only where used, engine headers
  in quakedef.h's order, the vr_engine_* parts, C library headers as `<x.h>`, never the SDK's). `--transitive` (the
  tool run with vr_engine.hpp forced in) does the 342 files that got the engine through a header. .cpp files with .inc
  pieces were analysed with the pieces inlined (scratch-only helper). vr_api.h / vr_api_render.h use one include list
  for C and C++.
- The 12 engine files with other-OS branches (host.c, host_cmd.c, gl_vidsdl.c, in_sdl.c, keys.c, main_sdl.c, net_dgrm.c,
  snd_mp3.c, pl_linux.c, net_bsd.c, net_udp.c, sys_sdl_unix.c) dropped quakedef.h: the Windows tool's insertions united
  with a token index of quakedef.h's headers that sees every branch; the Android build (OpenXR on: unix files, Android
  branches) checks them. Only quakedef.c (the engine PCH) and vr_engine.hpp still include quakedef.h.
- `obj_compare.py --old-tree --align-lines`: the old side compiles against the base revision's headers (exported to
  scratch once), the new side gets a `#line` so __LINE__ matches, both from one path (anonymous namespaces' mangled
  names hash it). Two samples, 199 files: 189 byte-identical; the rest: comdat order of glm instantiations (same code),
  a missing `/FAILIFMISMATCH` stdio directive (no `<stdio.h>`), host.c's `__TIME__`; vr_crash.cpp and two OpenXR files
  could not build their old side (qvr_buildver.h is generated; the export has no OpenXR headers).
- Result: the cost moved, it did not shrink. Frontend /Zs of 30 VR files, best of 3: 315 -> 312 ms a file (1%). Profiled
  rebuild without PCH: 1014 -> 1053 CPU-s (load 63 -> 73%: noise), vr_engine.hpp 147 s (x508) gone, quakedef.h 98 -> 19 s
  (x607 -> x95: game groups and quakedef.c), but glm.hpp 84 s (x434), q_gl.h 22 s (x614), gl_model.h 18 s (x614),
  progs.h 12 s (x609). His path (PCH): 906 CPU-s at load 73% (777 at 55% before): unchanged, the PCH serves every file.
  Why: nearly every VR file includes vr_backend.hpp / vr_seat.hpp / vr_cvars.hpp / vr_main.hpp, which include glm,
  gl_model.h, progs.h, client.h, glquake.h, so the engine and glm still reach ~610 TUs; the VR files' own code is most
  of their 300 ms (vr_gunsfx.cpp: 308 ms, its headers ~90).
- Next: the widely included VR headers (vr_backend.hpp, vr_seat.hpp, vr_cvars.hpp, vr_main.hpp, vr_mem.hpp): forward
  declarations and opaque types instead of engine headers and glm in their interfaces, then re-run replace_vr_engine's
  `--transitive` pass; glm (87 ms alone) out of headers that only pass vectors; then the game headers (vmimage shipped).

**includes-4** (the game headers: game_funcs.h split by group, game_rt.h without quakedef.h, progs.h without SDL):
- `game_funcs.h` (24,844 functions and 24,826 table thunks, ~81 ms a parse) is split into 123 `Quake/game/decls/<group>.h`:
  a group is a file-name prefix (`decls/ad_mon_golem.h`, `decls/vr_mg3.h`, `decls/copper_cu_m.h`; the small ones pooled
  in their parent: `decls/vr.h`, `decls/base.h`), split until a group declares <= 1500 functions, siblings under 150
  pooled. Each game file includes the decls headers of the qc::/qct:: names it uses (its own group first);
  `game_funcs.h` includes them all (game_table.cpp only). game_unity.py's unity file includes the union of its members'
  decls headers: a group parses ~25% of the declarations it did. A declaration edit now recompiles its users only.
  (The one-off splitter was scratch-only: its input, the old game_funcs.h, is gone; CODE_STYLE.md says where a new
  function's declaration goes.)
- `game_rt.h` includes `progs.h` + `server.h` (the VM, edicts, builtins, `sv.state`) instead of quakedef.h (86 ms);
  two game files that call `Con_Printf`/`Cbuf_AddText` include console.h/cmd.h.
- `savedata_t` (its `SDL_atomic_t`) moves from progs.h to `savedata.h` (host_cmd.c, pr_edict.c, quakedef.h include it):
  progs.h and its ~600 includers no longer parse SDL_atomic.h/SDL_stdinc.h (~13 ms each).
- obj_compare (--old-tree --align-lines): 35 + 51 + 18 sampled files, all byte-identical.
- What is left in a game file's headers (header_cost, quiet-ish): game_rt.h ~88 ms (progs.h 60: common.h -> q_stdinc.h's
  C library 30, protocol.h -> mathlib.h's emmintrin.h 9, glm/vec3.hpp 15), game_globals.h ~42 ms (one struct of every
  global: G->name needs it whole; splitting means changing the accesses), decls ~10 ms, game_fields.h ~5 ms.

| full rebuild (his path, profile_build.sh, QVR_NO_POOL=1) | wall | load | compile CPU-s | game frontend | game_rt.h | game_funcs.h / decls | game_globals.h |
|---|---|---|---|---|---|---|---|
| before (next c379473ce) | 82.3 s | 54% | 780 | 76.6 | 22.7 s | 16.6 s | 8.6 s |
| after (2e5bc6ef8) | 63.4 s | 70% | 849 | 68.0 | 18.2 s | 5.1 s | 10.2 s |

Other workers built throughout: the second run's load was higher (engine-vr's frontend 137 -> 162 CPU-s, game_globals.h,
unchanged, 8.6 -> 10.2 s: ~+19%). Scaled by that, the game frontend is 76.6 -> ~57 CPU-s, game_rt.h 22.7 -> ~15 s,
game_funcs.h 16.6 -> ~4.3 s (decls).
- Next (includes-5): the VR side (vr_seat.hpp's client.h/render.h/keys.h: the seat structs it embeds by value need
  small headers of their own, e.g. a `client_seat.h`; vr_cvars.hpp: 54 ms x 418, its ~5000 externs and q_stdinc.h;
  vr_backend.hpp's glm: Pose/quat members, the minimal glm headers save only 121 -> 93 ms), then `--transitive` again.

**includes-5** (the widely shared VR headers: vr_seat.hpp, vr_cvars.hpp, vr_main.hpp, vr_backend.hpp's Hand):
- Small engine headers for what those headers embed or declare: `q_types.h` (byte, qboolean, vec3_t...: no C library;
  q_stdinc.h includes it), `vid_rect.h` (vrect_t), `refdef.h` (refdef_t), `client_seat.h` (kbutton_t, cshift_t, the
  seat's seatinput_t/seatview_t/seathud_t, MAX_SPLITSEATS, CL_SeatEffectFirst), `keys_seat.h` (MAX_KEYS, keydest_t,
  seatkeys_t), `cvar_type.h` (cvarflags_t, cvar_t: no includes). The big headers include them; nothing moved in meaning.
- vr_seat.hpp includes client_seat.h / keys_seat.h / refdef.h (cvar_t, entity_t, clientseat_t declared only), not
  client.h / keys.h / render.h / cvar.h / q_stdinc.h. vr_cvars.hpp includes cvar_type.h, not q_stdinc.h + cvar.h.
  vr_main.hpp declares TrackingState / FrameState / Backend instead of including vr_backend.hpp (glm); `vr_hand.hpp`
  holds the Hand enum alone.
- `replace_vr_engine.py --transitive --drop --force=vr_backend.hpp`: with vr_engine.hpp and vr_backend.hpp forced in, each
  VR .cpp/.hpp gets the includes it uses directly (502 files), and (`--drop`, new) a .cpp loses the project headers the
  tool finds unused, except files with .inc pieces, other-OS branches, an unmapped insertion, or an #if on a macro of
  that header; never in .hpp files (a first try dropping in headers broke the `_internal.hpp` bundles: their .cpp files'
  `using namespace` and GL types). C library insertions are written `<x.h>` (std_uses allows the C library, not `<cx>`).
- Proof: obj_compare --old-tree --align-lines, 60 sampled changed .cpp files: 58 byte-identical, 2 OpenXR files without
  an old side (as in includes-3).
- Each header alone (header_cost, like vr_gunsfx.cpp, best of 3; the machine loaded by an Android build, so ~3x a quiet
  run's): vr_seat.hpp 220 -> 19 ms, vr_cvars.hpp 195 -> 59 ms (the externs alone now), vr_main.hpp 422 -> 61 ms.

| full rebuild (profile_build.sh, QVR_NO_POOL=1) | wall | load | compile CPU-s | frontend | engine-vr fe | game fe | engine-c fe |
|---|---|---|---|---|---|---|---|
| his path (PCH), before (next 1d2a58baf) | 162.7 s | 70% | 792 | 241 | | | |
| his path (PCH), after | 100.5 s | 71% | 889 | 275 | | | |
| no PCH, before | 131.5 s | 67% | 948 | 396 | 292 | 58 | 29 |
| no PCH, after | 126.0 s | 63% | 1004 | 427 | 319 | 68 | 22 |

- Result: the headers themselves are 4-10x cheaper, but the whole build did not shrink (both runs within the +-15% that
  other workers' builds swing; the game frontend, untouched, moved 58 -> 68 too). The expensive headers still reach
  nearly every VR file by its own direct includes: glm.hpp x435 -> x431 (360 VR .cpp and 218 .hpp include glm
  themselves: they do vector math), q_stdinc.h x683 -> x681 (280 VR files include it, and every engine header does),
  progs.h x613 -> x610 (226 VR files include it directly). What this phase buys is the dependency graph: an edit of
  client.h, keys.h, render.h, cvar.h or vr_backend.hpp no longer recompiles every vr_seat.hpp / vr_cvars.hpp /
  vr_main.hpp user, only the files that use them.
- Next: the cost is now the headers every file genuinely uses: (1) glm (166 ms a file without PCH, x431): a slim
  `glm/core` in the vendored fork (vec2/3/4, quat, mat4 and the functions the VR code calls; no gtx, no matrix_*
  extensions) used instead of glm.hpp + quaternion.hpp; (2) q_stdinc.h's C library (74 ms, x681): headers that only need
  the types include q_types.h (cvar.h, mathlib.h, protocol.h, common.h's declarations), the C library only where called;
  (3) progs.h (38 ms, x610) for the VR files that only need edict_t / the field accessors: a progs_types.h; (4) the
  vr_cvars.hpp split by area (now 5000 externs, ~20 ms clean): generated per-prefix headers with a qvr_checks sync check,
  worth it only after (1)-(3).

**includes-6** (GLM by use, q_stdinc.h split, SDL_endian.h without `<intrin.h>`):
- GLM fork (`Quake/vr/external/glm`): `matrix.hpp` no longer includes the nine matrix types. Each `detail/type_matCxR.inl`
  includes it, so one `mat4` brought all nine (~80 ms); its functions are templates on `mat<C, R, T, Q>`, complete only
  where instantiated. mat4x4.hpp alone 79 -> 53 ms, gtc/quaternion.hpp 101 -> 70 ms (A/B, best of 7). glm_check 96/0.
- `replace_glm.py`: every VR .cpp/.hpp (575 files) includes the public GLM headers it uses instead of `<glm/glm.hpp>`
  (+ `gtc/quaternion.hpp`): clang-include-cleaner's insertions (GLM's internal headers mapped back: `ext/vector_float3.hpp`
  -> `<glm/vec3.hpp>`, `ext/matrix_float4x4.hpp` -> `<glm/mat4x4.hpp>`, `ext/quaternion_*` -> `<glm/gtc/quaternion.hpp>`;
  the GLSL function headers `geometric/common/trigonometric/matrix/...`, `ext/*`, `gtc/*` as named). .inc pieces (data
  tables) add the headers of the `glm::` names they spell. Only vr_pch.hpp / vr_engine.hpp (his path's PCH) keep glm.hpp.
  A vector file now parses `vec3.hpp + geometric.hpp` (~25 ms quiet; 85 vs 240 ms for glm.hpp + quaternion under load).
- `q_defs.h`: q_stdinc.h without `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<ctype.h>`, `<sys/types.h>` (Windows); q_stdinc.h
  is q_defs.h plus them (99 -> 24 ms under load). `replace_stdinc.py`: 349 engine/VR files (the engine headers too) include
  q_defs.h and the C library headers they call (the tool's insertions; UCRT internals mapped: `vcruntime_string.h` ->
  `<string.h>` ...); files with other-OS branches, unmapped insertions or C-library-calling pieces (.inc, vr/iw/*.c: 24
  files) keep q_stdinc.h; game_rt.h includes it for the game code. common.h: q_defs.h + stdio/stdlib; sys.h: + stdio/time.
- **PATH_MAX**: q_stdinc.h took Windows' `PATH_MAX` from `_MAX_PATH`, which is `<stdlib.h>`'s: without it, PATH_MAX
  became 1024 instead of 780, so `MAX_OSPATH` struct members (client/seat state) changed size in the files that lost
  stdlib.h, a silent layout mismatch between files. The build passed; obj_compare caught it (21 of 42 sampled objects:
  field offsets +0xF0). q_defs.h now pins `(260 * 3)` on Windows; q_stdinc.h asserts `PATH_MAX == _MAX_PATH * 3`.
- SDL: `Windows/SDL2/include/SDL_endian.h` skips its `<intrin.h>` under clang-cl (it swaps with `__builtin_bswap*`; MSVC's
  `_byteswap_*` only without clang): SDL_video/events/mouse/audio users (~20 TUs) no longer parse every intrinsic header.
  `Windows/SDL2/README.QVR.md` records the patch. `SDL.h` -> `SDL_cpuinfo.h` still brings it (q_sdl.h users).
- Proof: obj_compare (--old-tree --align-lines, base = the step's parent): 51/51, 39/45 (host.c `__TIME__`, 3 OpenXR files
  without an old side, 2 more below), 41/41 + 94/98, 55/55 byte-identical. cd_null.c / snd_modplug.c differ only in the
  UCRT's unused inline stdio functions they no longer parse. `obj_compare.py --od` (new): both sides at /Od, to tell an
  inliner-order difference from a real one. (origin/next moved under the worktree mid-run: compare against the branch
  point, never `origin/next`.)

| full rebuild (profile_build.sh, QVR_NO_POOL=1) | wall | load | compile CPU-s | frontend | engine-vr fe | game fe | engine-c fe |
|---|---|---|---|---|---|---|---|
| no PCH, before (includes-5 after) | 126.0 s | 63% | 1004 | 427 | 319 | 68 | 22 |
| no PCH, GLM + SDL + q_defs (first pass) | 96.5 s | 80% | 1161 | 469 | | | |
| no PCH, after (1b6d0f987) | 102.8 s | 49% | 793 | 311 | 233 | 49 | 15 |
| his path (PCH), before (includes-5 after) | 100.5 s | 71% | 889 | 275 | | | |
| his path (PCH), after | 81.2 s | 67% | 836 | 251 | 158 | 61 | 14 |

- No-PCH top-10 after: gtc/quaternion.hpp 17.2 s (x361, 47 ms), common.h 16.4, mathlib.h 14.7, game_rt.h 14.5, gl_model.h
  14.4, progs.h 14.3, q_gl.h 14.3, immintrin.h 13.4 (x61), protocol.h 13.1, q_defs.h 12.2 (x682, 17 ms). Before: glm.hpp
  71.7 s, q_stdinc.h 50.6 s at the top; both gone (the first pass, before the .inc and common.h/sys.h fixes, still had
  glm.hpp x279 through vr_progs.hpp and q_stdinc.h x670 through common.h/sys.h). Load differs (49% vs 63%), so the 21%
  CPU-s drop is partly the machine; the frontend lines (engine-vr 319 -> 233) are the steadier measure.
- His path top-5: immintrin.h 17.2 s, game_rt.h 16.9, intrin.h 15.4, windows.h 14.7, SDL.h 11.0 (the PCH holds GLM and the
  engine headers).
- Next: gtc/quaternion.hpp (x361: type_quat.hpp pulls gtc/matrix_transform, constants and mat3/mat4 for its casts; a
  quat-only header without the matrix casts), `SDL.h`'s `SDL_cpuinfo.h` (narrow the 29 q_sdl.h users), imgui_internal.h
  (6 TUs), mathlib.h/protocol.h/progs.h (~25 ms each x600: their own declarations now), the vr_cvars.hpp split by area.

**includes-7** (quaternions without matrices, SDL_cpuinfo.h, and the expensive leaves under mathlib.h / gl_model.h /
vr_api.h / sys.h). Each step: a syntax-only compile of all 1380 files (`syntax_check.py "Quake"`, new: clang-cl `/Zs`
with compile_commands.json's flags, ~4 min for all, the fastest "does everything still compile" loop), then obj_compare
against the step's parent (`--old-tree`), then commit.
- GLM fork: `detail/type_quat.hpp` and `gtc/quaternion.hpp` no longer include `gtc/matrix_transform.hpp`, the mat3x3/mat4x4
  types or `gtc/constants.hpp` (the matrix casts take/return `mat<>`, forward-declared in qualifier.hpp; their bodies are
  templates). gtc/quaternion.hpp alone 70 -> 60 ms, over a vector file's base (vec3+vec4+geometric) +45 -> +16..20 ms
  (loaded machine). One file needed `<glm/mat4x4.hpp>` (vr_agarmor_check.cpp). glm_check --all-headers 96/0. README.QVR.md.
- `SDL_cpuinfo.h` (Windows/SDL2, README.QVR.md): no `<intrin.h>` / intrinsic headers under clang-cl, its `__SSE*__`
  defines kept. SDL.h users (platform layers, the OpenXR backend through vr_backend_openxr_internal.hpp) no longer parse
  them (the intrinsics were most of SDL.h's cost; the q_sdl.h users were not narrowed further).
- `q_simd.h`: mathlib.h's `USE_SIMD` / `USE_SSE2` without `<emmintrin.h>`; the five C files with SSE2 code include it.
- `q_gltypes.h`: gl_model.h stores `GLuint`s with the four Khronos scalar typedefs instead of q_gl.h (SDL_opengl.h + glext)
  for its ~520 includers (world.h, the VR headers); `vr_api.h` forward-declares `gltexture_t` instead of including
  gl_texmgr.h (-> q_gl.h). q_gl.h x521 -> x255 TUs. No file needed a new include (the GL files include q_gl.h already).
- `sys.h` without `SDL_assert.h` (SDL_stdinc.h + SDL_config.h, ~15 ms x668): `Sys_Error`'s breakpoint is
  `Q_TriggerBreakpoint()`, which expands as SDL's macro does on MSVC/clang-cl (`__debugbreak`) and clang
  (`__builtin_debugtrap`), else falls back to SDL_assert.h.
- Proof: obj_compare 39/40 (host.c `__TIME__`; the six OpenXR files have no old side), 13/13, 14/14, 22/22, 29/29
  byte-identical. Built on PC (kit ccache build) and Android (build_native.sh).

| full rebuild (profile_build.sh, QVR_NO_POOL=1) | wall | load | compile CPU-s | frontend |
|---|---|---|---|---|
| no PCH, before (includes-6 after, 1b6d0f987) | 102.8 s | 49% | 793 | 311 |
| no PCH, before (includes-6 first pass) | 96.5 s | 80% | 1161 | 469 |
| no PCH, midway (quat, SDL, simd, gltypes) | 48.2 s | 78% | 951 | 368 |
| no PCH, after | 64.9 s | 78% | 1034 | 452 |
| his path (PCH), before (includes-6 after) | 81.2 s | 67% | 836 | 251 |
| his path (PCH), after | 73.2 s | 78% | 1028 | 290 |

- The machine was at 78% load from other workers for every run here (includes-6's best was 49%), so the whole-build
  CPU-s are not comparable (the same tree measured 368 and 452 frontend CPU-s minutes apart). The per-header lines are
  the measure: q_gl.h x521 -> x255; intrin.h / immintrin.h out of the no-PCH top list (were 12.0 s x53 and 13.4 s x61);
  his path's immintrin.h x61 -> x31 and intrin.h x53 -> x22 (before: top-5 with SDL.h 11.0 s; SDL.h now off the list);
  mathlib.h, gl_model.h, sys.h out of the no-PCH top list.
- No-PCH top-10 after (load 78%, avg ms ~2x a quiet run's): q_defs.h 26.0 s (x683), common.h 21.9, gtc/quaternion.hpp
  21.5 (x361), glm/vec3.hpp 19.5, stdio.h 16.4 (x814), mat3x3.hpp 16.3 (x350: files that name mat3 themselves),
  windows.h 16.3 (x50, 326 ms), vr_hands.hpp 14.9 (x283), Zancle Vector.hpp 13.9 (x470), geometric.hpp 13.8.
  His path top: windows.h 17.6, game_rt.h 17.3, vr_box3d_internal.hpp 11.3 (x27, 416 ms), vr_cvars.hpp 11.2 (x435),
  q_stdinc.h 11.2 (x149), game_globals.h 11.0, vr_cvars.inc 10.6, q_windows.h 10.3, vr_tunables.hpp 9.9, immintrin.h 9.6.
- What is left is the floor every file pays (q_defs.h's C headers ~12 ms quiet, stdio/stdlib ~13 ms through common.h,
  the GLM vector core) plus a few fat leaves. Next: (1) windows.h (x50, 0.33 s each: the q_windows.h users; a
  narrower Win32 subset or moving calls behind sys_*), (2) vr_box3d_internal.hpp (x27, 0.4 s: box3d's headers with
  their intrinsics), (3) vr_cvars.hpp / vr_cvars.inc split by area (x435), (4) common.h without stdio.h/stdlib.h for
  the files that only need its types (FILE users are few), (5) vr_hands.hpp (x283) and vr_tunables.hpp (x204),
  (6) imgui_internal.h (6 TUs), (7) progs.h's common.h for the VR files that need only edict_t.

**includes-8** (Winsock over the lean windows.h, FILE without stdio.h, vr_cvars.hpp by area). Each step: syntax_check.py
over all 1380 files, obj_compare against the step's parent (`--old-tree --align-lines`, an explicit sha: `HEAD` reuses a
stale `tree_HEAD` export from an earlier run), commit. Kit build (ccache, no PCH) and Android build_native.sh (OpenXR on) at
the end. No tests (his words: build only).
- `q_winsock.h`: Winsock 2 on q_windows.h's lean windows.h. `<winsock2.h>` alone includes all of windows.h (OLE, RPC,
  shell...): 291 -> 146 ms (header_cost). net_sys.h (the net C files) and the curl users (host_cmd.c, net_main.c: curl.h
  includes winsock2.h itself) include it. Objects: same code; only `/DEFAULTLIB:uuid.lib` left their .drectve (full
  windows.h's OLE headers asked for it; the link does not need it). windows.h no-PCH: avg 326 -> 258 ms (still x50: the
  other 42 files call Win32 themselves; NOGDI/NOUSER would save only ~20 ms more, not done).
- `q_filefwd.h`: FILE declared without `<stdio.h>` (the C library's own typedef repeated: `_iobuf` on the UCRT, `__sFILE`
  on bionic/Apple, `_IO_FILE` on glibc, else stdio.h), for the headers that only pass a `FILE *` along: common.h, sys.h,
  cvar.h, keys.h, client.h, savedata.h, vr_api.h, vr_api_render.h, vr_flatplay.hpp, vr_files.hpp. common.h also lost
  `<stdlib.h>` (unused). One file needed `<stdio.h>` (vr_avatar_pitch.cpp: includes-6 had given the rest theirs).
  Objects: 78/110 sampled identical, 28 C++ files differ only by the UCRT's `/FAILIFMISMATCH:_CRT_STDIO_ISO_WIDE_SPECIFIERS`
  directive (no stdio.h), 2 C files only by the UCRT's unused inline stdio functions (sprintf...) they no longer emit.
- vr_cvars.hpp by area: `Misc/quakevr/includes/gen_cvar_areas.py` writes `Quake/vr/cvars/vr_cvars_<area>.hpp` (80 headers:
  the word after `vr_`, areas under 20 cvars merged by first letter into vr_cvars_misc_<letter>.hpp; the pasted
  QVR_AGHOLD/QVR_AGGUN families expanded) from vr_cvars.inc; a header is rewritten only when it changes. qvr_checks
  `cvar_areas` (gen_cvar_areas.py --check) fails the build when they are out of date. `replace_vr_cvars.py`: 392 files
  include the areas whose cvars they name instead of vr_cvars.hpp (162 one area, 94 two); 24 keep it (they use QVR_RULE
  and the kinds, recordingClean, reloadModeBest, vr_backend, or read more than 24 areas: vr_cvars.cpp, the menu pages).
  Three by hand: vr_fontstyle.cpp (names by token pasting), vr_coopsave.cpp / vr_renderdoc.cpp (InitializerList.hpp).
  Objects: 380/380 identical (5 OpenXR files have no old side).

| full rebuild (profile_build.sh, QVR_NO_POOL=1) | wall | load | compile CPU-s | frontend |
|---|---|---|---|---|
| no PCH, before (includes-7 after) | 64.9 s | 78% | 1034 | 452 |
| no PCH, after | 56.4 s | 76% | 947 | 342 |
| his path (PCH), before (includes-7 after) | 73.2 s | 78% | 1028 | 290 |
| his path (PCH), after | 79.1 s | 83% | 930 | 274 |

- Per header (no PCH): stdio.h x814 16.4 s -> x454 8.4 s; stdlib.h x873 12.6 s -> x653 8.2 s; common.h 21.9 s and
  vr_cvars.hpp 13.4 s (x435) -> off the list (under its 8.2 s cut-off); windows.h 16.3 -> 12.9 s. His path:
  vr_cvars.hpp 11.2 s -> under 4.6 s (off the list); stdio.h 9.3 s x407 (the PCH's files).
- No-PCH top-10 after (load 76%): q_defs.h 17.4 s (x683), glm/vec3.hpp 13.8, game_rt.h 13.8, q_stdinc.h 13.3 (x176),
  windows.h 12.9 (x50), gtc/quaternion.hpp 12.8, q_gl.h 11.2, mat3x3.hpp 11.2, q_windows.h 10.4 (x36), vr_hands.hpp 9.8.
  His path top: windows.h 14.8, game_rt.h 14.6, stdlib.h 11.6 (x602), q_stdinc.h 11.6, q_windows.h 11.4, immintrin.h 9.8,
  game_globals.h 9.5, stdio.h 9.3, vr_tunables.hpp 9.0, vr_box3d_internal.hpp 9.0.
- Not done: vr_box3d_internal.hpp (x27, ~0.3 s: the cost is spread over ~90 includes the integration files mostly use;
  header_cost shows no single fat child), vr_hands.hpp / vr_tunables.hpp (vr_tunables.inc: 3091 entries expanded twice;
  an area split like the cvars' is the way), imgui_internal.h, q_defs.h. windows.h's 42 genuine Win32 files: moving their
  calls behind sys wrappers changes code (not obj-provable), left for a decision.
- Next: (1) vr_tunables.hpp by area (as gen_cvar_areas.py: x204, 44 ms), (2) q_stdinc.h's last 176 users (game_rt.h x97:
  the game groups), (3) vr_hands.hpp (x283: its glm::mat3 members), (4) windows.h wrappers if he wants code moved.

**includes-9** (vr_tunables.hpp by area, game_rt.h without q_stdinc.h, the game files compile alone, a few fat leaves).
Each step: syntax_check.py, obj_compare against the step's parent (`--old-tree --align-lines`, an explicit sha), commit.
No tests (his words: build only).
- vr_tunables.hpp by area: `Misc/quakevr/includes/gen_tunable_areas.py` writes `Quake/vr/tunables/vr_tunables_<area>.hpp`
  (52 areas + `vr_tunables_all.hpp`; areas as the cvars': the word after `vr_`, under 20 merged by first letter) from
  vr_tunables.inc. Each defines its constants as vr_tunables.hpp did: `tunables[<number>]` references (a development
  build), constexpr Tunables with the default (QVR_RELEASE). vr_tunables.hpp keeps the TunableId enum and includes them
  all; vr_tunable_type.hpp holds Tunable/tunableValue with no includes. qvr_checks `tunable_areas` (--check) and
  vr_tunables.cpp's static_asserts (each name's number in a development build, its default and name in a release)
  catch a stale header; tune_promote.py reruns the generator after writing defaults. `replace_vr_tunables.py`: 191
  files include the areas they read (128 one area), +vr_tunables_api.hpp where they call its functions; one keeps
  vr_tunables.hpp (vr_menu_pages_debug.cpp: the numbers). An edit of a default now recompiles one area's users.
  Objects 33/33 identical (both flavours syntax-checked: `syntax_check.py --define QVR_RELEASE`, new).
- game_rt.h: q_defs.h + `<string.h>` (QCPP_SEQ's strcmp) instead of q_stdinc.h; all 714 game files compile alone
  without it (the few that call stdio include it). header_cost 64 -> 48 ms (game_rt.h alone, like a game file).
  13 game files that never touch `G` lose game_globals.h. Objects: 25/25 identical but for the UCRT's
  `/FAILIFMISMATCH:_CRT_STDIO_ISO_WIDE_SPECIFIERS` directive (no stdio.h).
- game_globals.h (42 ms a parse: 35,291 members, one struct): not split. game_defs.cpp names every member
  (offsetof for the globals table), and the code reads 25,679 of them by name (73%): a slim struct for the code with
  the rest as padding would save ~10 ms a group and need a second type and a generator; a split by area cannot keep
  `G->name` on one type. Only 13 of 713 game files never touch G (above). The lever left is the unity groups'
  count (97 groups x ~100 ms of game_rt.h + game_globals.h each): game_unity.py's group size, not an include change.
- The 10 game files that failed syntax_check alone (ad_client, cu_client, honey_subs, orig_mon_wizard...) lose 35
  unused `constexpr int` offsets (fld/qb constants no code names; -Wunused-const-variable): syntax_check 1380/1380.
- vr_units.hpp without `<cstdlib>` (stdlib.h x123 through it): the bot eye height (atof of vr_world_scale's default)
  moves to `vr_units_bot.hpp` for its 3 users. Objects 161/161 identical.
- imgui_internal.h under clang: `<xmmintrin.h>` (ImRsqrt) instead of `<immintrin.h>` (7 TUs, 7/7 identical). Box3D's
  verstable.h under clang-cl: no `<intrin.h>` (_BitScanForward64/Reverse64 are clang builtins; 64/65 identical,
  physics_world.c's old side does not build in the export). Both marked QVR.

| full rebuild (profile_build.sh, QVR_NO_POOL=1) | wall | load | compile CPU-s | frontend |
|---|---|---|---|---|
| his path (PCH), before (includes-8 after) | 79.1 s | 83% | 930 | 274 |
| his path (PCH), midway (tunables, game_rt.h) | 87.2 s | 74% | 887 | 250 |
| his path (PCH), after | 61.3 s | 55% | 698 | 188 |
| no PCH, before (includes-8 after) | 56.4 s | 76% | 947 | 342 |
| no PCH, after | 78.4 s | 45% | 703 | 229 |

- The load fell from ~80% to ~50% between the runs, so part of the CPU-s drop is the machine (the same headers'
  avg ms fell ~25% too). Per header, his path: game_rt.h 14.6 s (x97) -> 8.1 s (83 ms); vr_tunables.hpp 9.0 s, q_stdinc.h
  11.6 s, immintrin.h 9.8 s (x31) and intrin.h off the top-10; stdlib.h 11.6 s x602 -> 4.9 s x379. No PCH:
  q_stdinc.h 13.3 s x176 and vr_hands.hpp off the list; game_rt.h 13.8 -> 8.8 s.
- His path top-10 after: windows.h 11.1 s (x50), q_windows.h 9.2 (x36), game_rt.h 8.1, game_globals.h 7.1, stdio.h 6.6
  (x400), string.h 5.8 (x588), vr_box3d_internal.hpp 5.4 (x27), vr_api.h 4.9 (x360), stdlib.h 4.9 (x379),
  vr_menu_internal.hpp 3.7 (x8, 465 ms). No PCH: q_defs.h 11.1 (x683), glm/vec3.hpp 9.8, game_rt.h 8.8,
  gtc/quaternion.hpp 8.0, windows.h 8.0, game_globals.h 7.7, mat3x3.hpp 7.4, q_gl.h 7.2, vr_box3d_internal.hpp 6.6,
  geometric.hpp 6.6.
- Next: (1) windows.h / q_windows.h (x50 / x36: the Win32 callers; wrappers change code: his call), (2) the game's
  unity group count (game_unity.py: fewer, larger groups parse game_rt.h + game_globals.h fewer times), (3) vr_api.h
  (x360, 13 ms: split by hook area like the cvars), (4) vr_menu_internal.hpp (x8, 465 ms), (5) q_stdinc.h's last 80
  direct users (30 engine C files with other-OS branches, 50 VR files with C-library .inc pieces: replace_stdinc.py's
  skips), (6) glm's vec3 core (type_vec3.hpp is the cost; `ext/vector_float3.hpp` alone is no cheaper).

## The heaviest TUs' backend (branch agent/buildtu, 2026-11-30)

His words (words_1201g.md, his cba_report.ps1 run 2026-11-30_121059): "Backend: vr_menu 10.0 s (menu_detail::row 3.5 s),
gu_ad_mon_dfury 7.8, golem 5.8, vr_arena_perks 5.4." Functions: row 3.5 s, `seat::part<Copies>` 1.4 s, VR_CVars_InitGenerated
1.2 s, buildShell 1.1 s. Each found with `-ftime-trace`'s OptFunction events (scratch/buildtu_tu.py: a TU's top functions).

Done (engine side, no behaviour change):
- **vr_menu.cpp `row(opt::Id)`**: a ~2800-case switch, each case building its Item inline (cycle choices in a Vector, help,
  extent). Now `rowSpecs[]`, one `constexpr` table made from vr_menu_rows.inc by the same X-macros (each cycle's choices a
  `constexpr Choice[]` in `namespace rowchoices`), and row() a lookup and four calls (toggle, slider, cycle, key). A
  `static_assert` keeps the table one per `opt::Id`. vr_menu_rows.inc unchanged.
- **vr_mpavatar.cpp `seat::part<Copies>`**: Copies' construction (the avatars, their histories, ~50 Drawn each with ~40
  ViewEntity) was inlined and unrolled into part<Copies>. Copies, AvatarHistory and Drawn have out-of-line
  `[[gnu::noinline]]` default constructors, and so does **view::ViewEntity** (vr_view.hpp, defined in vr_view.cpp: every
  array of them, in any file, no longer unrolls entity_t's clearing).
- **vr_agarmor.cpp `buildShell`**: its big one-caller steps (helmetOf, platesOf, bridgesOf, clipPiece, fillRadii, buildBody,
  buildSkeletalBody, girdleShells) are `[[gnu::noinline]]`: inlined, they made one huge function.

Backend, cba_report.ps1 on the tree before (2026-11-30_124032) and after (_125740, after merging origin/next): the machine
was shared with other builds (load differs between the runs: untouched game TUs read 5-25% lower in the second), so the
headline totals are not mine alone (wall 202 -> 175 s, compile CPU 849 -> 652 s, backend 568 -> 455 s; the frontend drop is
next's include work).

| TU | before | after | function | before | after |
|---|---|---|---|---|---|
| vr_menu | 13.5 s | 3.3 s | row() | 3.9 s | < 0.05 s |
| vr_mpavatar | 4.6 s | 0.9 s | part<Copies> | 3.1 s | (gone; Drawn() 0.9 s before ViewEntity's) |
| vr_agarmor | 5.5 s | 3.6 s | buildShell | 1.6 s | 0.13 s |
| vr_view | 4.4 s | 3.8 s | | | |
| vr_flatsight | 6.1 s | 3.2 s | (ViewEntity arrays) | | |

Planned, not done (game side: Quake/game and its unity groups wait for qcidiom7):
- **The AD monster unity groups** (gu_ad_mon_dfury 8.8 s, golem 6.9, bossmammoth 5.8, xmas_snowman 5.7...): no heavy
  function (the costliest ~150 ms); the cost is their number: dfury's group holds 3114 functions (each monster frame a
  function). Across the 89 groups backend correlates with the function count (0.91), much less with bytes (0.75).
  game_unity.py groups 8 consecutive files; grouping consecutive files by function count instead (the same 89 groups, at
  most 16 files) makes the largest 720 functions instead of 3114: the longest game TU ~2-3 s instead of ~9 s, for the same
  total. (scratch/buildtu_unity_plan.py in the agent's tree measured it.) A file-count cap keeps an edit's rebuild small.
- **VR_CVars_InitGenerated** (vr_cvars_gen.cpp, 0.6-1.2 s): 2333 `VR_CVar_Make` calls in one function, each three VM
  stores and a call. The translator (or the QC) could emit a table of {string, global} pairs and one loop.
- **gu_vr_arena_perks** (4.5-6.1 s): the same as the monster groups (many small functions); the grouping above covers it.

Left for another pass (engine, not in the brief): VR_SetupViewEntities 1.0-1.2 s, ImFontAtlasBuildUpdateBasicTexData 1.0 s
(Dear ImGui's), agarmor's lookCheck_f / checkModel (0.6-0.8 s each, debug commands).

**includes11** (2026-11-30: unused includes by tool, the internal headers). His words (2026-12-01, items 1 and 5): "There are
still headers to untangle (remove dependencies, replace `#include` with forward-declarations when possible, move
definitions of functions from headers to source files ...)" and "Some includes seem to be unused, e.g. `#include
"vr_zancle.hpp"` in `vr_box3d_internal.hpp`. ... Use a tool like IWYU or clang-tidy and iteratively clean up unused
includes." Build only, no tests (his rule for include work, 2026-11-30). The tool: clang-include-cleaner (VS 2026's LLVM,
the include_check.py loop); IWYU was not needed.
- `header_prune.py [--apply] [--keep RE] <header>`: drops a header's own unused includes (the tool on the header as its
  main file; `<system>`/glm kept, as the tool maps those names to detail headers), gives each user (direct or through
  another header) the headers it used through them and the pruned header no longer brings (the tool's insertions on the
  user, minus the kept includes' /showIncludes closure), then syntax-checks the users and puts back the dropped header
  that declares each name an error asks for (the tool misses names in `.inc` pieces, macros, using-directives).
- `drop_unused.py [--apply] <include_check output>`: removes the "-" includes of .c/.cpp files, removal only; a file is
  kept changed only if it compiles in both flavours (dev, QVR_RELEASE), else put back whole. Never: system/glm, bases
  and platform layers (q_defs/q_stdinc/q_windows/q_sdl/SDL/q_gl), PCH sources (quakedef.c, vr_pch.cpp), files with
  other-OS branches (an #ifdef _WIN32 counts: 11 files put back after the Android build caught one) or .inc pieces.
- `hoist_inc_includes.py`: a `.inc` included inside `namespace menu_detail` that includes Zancle headers must find them
  already included at file scope, or `za::` lands in `menu_detail::za` (the menu pages, once vr_menu_internal.hpp stopped
  bringing them).
- Done: vr_box3d_internal.hpp 95 -> 44 includes (vr_zancle.hpp, vr_main, vr_portals, vr_weapons, vr_props... and 25
  Zancle algorithm/math headers its users include themselves); vr_menu_internal.hpp 92 -> 28; vr_view_internal.hpp
  127 -> ~41; vr_particles/hitmodel/hull/hitreact/audio/foegrab_internal.hpp ~30 each. 148 VR and engine files lost 324
  unused includes. Objects: 148/148 identical for the removals; the pruned headers' 67 users identical or the same
  symbols (llvm-nm) in a different layout (declaration order). Kit build, his-path rebuild and Android build_native.sh.
- Function bodies out of headers: the internal headers' inline functions are small (box3d's 19 are accessors and
  templates its parts call per contact); none moved. Forward declarations: vr_api.h's includes (progs.h, world.h,
  q_sound.h, modelgen.h, wad.h, zone.h, sys.h, cvar.h, pr_comp.h) are needed only as type names (edict_t x24, trace_t
  x16, portable_samplepair_t x9, channel_t x5, qpic_t, sfx_t, stvert_t, dtriangle_t, trivertx_t, cache_user_t, func_t,
  qfileofs_t), but six are anonymous structs (`typedef struct {...} trace_t;`): forward typedefs need tags on them first,
  and the 357 users then include what they used through vr_api.h (header_prune.py's user plan). vr_api.h alone is ~43 ms
  (header_cost), q_defs.h 15 and progs.h 10 of it, its 860 declarations ~10: not done here (next, with an area split).

| full rebuild (cba_report.ps1, his path: Release, PCH) | wall | compile CPU-s | frontend | backend |
|---|---|---|---|---|
| before (origin/next 2026-11-30 12:27) | 198.2 s | 1086 | 301 | 758 |
| after includes11 (+ merged next) | 190.2 s | 690 | 186 | 480 |

- The machine was heavily loaded by other workers' builds in both runs (2x his 104 s wall); the backend's own -37% shows
  most of the CPU-s drop is load, not this change. Per header (CBA, same runs): vr_box3d_internal.hpp 6.4 s (x27, 238 ms)
  -> 3.3 s (122 ms); vr_menu_internal.hpp 5.5 s (x8, 688 ms) -> 3.0 s (375 ms); vr_api.h 6.0 -> 4.5 s (unchanged; load).
  Interleaved header_cost (steadier): vr_box3d_internal.hpp 307/260 -> 232/240 ms, vr_menu_internal.hpp 385/378 ->
  289/313 ms alone (their users include most of what was dropped themselves, so a user saves less than that).
- Next: (1) vr_api.h: tags on the six anonymous engine structs, forward typedefs, then a split by hook area (its section
  comments) with replace_vr_cvars.py-style user rewriting; (2) drop_unused's 16 put-back files want the tool's
  insertions applied with the removals; (3) header_prune.py over the remaining many-include headers (vr_*.hpp with 25+
  includes) and a second include_check pass over the sources after it.

**includes12** (2026-11-30: vr_api.h forward-declared and split by area; the game headers measured). His words as
includes11's; build only.
- Tags: trace_t, qpic_t, channel_t, portable_samplepair_t, stvert_t, trivertx_t were anonymous; each is now tagged with
  its typedef's own name (`typedef struct trace_t {...} trace_t;`), so a C++ signature's mangled name is unchanged.
- vr_api.h without progs.h, world.h, q_sound.h, modelgen.h, wad.h, zone.h, sys.h, pr_comp.h, cvar.h, render.h: forward
  typedefs (edict_t, trace_t, qpic_t, sfx_t, channel_t, portable_samplepair_t, stvert_t, dtriangle_t, trivertx_t,
  cache_user_t; func_t and qfileofs_t repeated, legal in C11/C++), cvar_type.h for cvar_t, `struct entity_s;`. It keeps
  q_defs.h, q_filefwd.h, cvar_type.h. `header_prune.py --drop REGEX` (new) drops includes the header still uses (run it
  before adding the forward declarations); its user plan now adds only headers the whole header used to bring
  (`reach_old`): 81 includes in 74 files (most users had them through quakedef.h or their own includes).
- vr_api.h by area (`split_vr_api.py`): vr_api_types.h (the base above) and nine areas cut at its section comments:
  core (liquids, the VR protocol's flags and version), host, runtime, fs, progs, proto, phys, client, content (limits,
  audio, campaigns, continue, music); vr_api.h is the umbrella. 332 users include the areas they name (a regex over
  their text; 192 need one area, 84 two); `fix_vr_api_areas.py` adds an area to a file a syntax_check error shows
  needing one (4 files: vr/iw pieces, a macro's use); 3 users naming none lost the include, 2 menu pages keep the
  umbrella. vr_api_render.h unchanged.
- Checks: syntax_check 1388/1388 (both flavours for the vr_api users), kit build, obj_compare against 572b115f7
  (`--old-tree --align-lines`): 323 identical, host.c identical at /Od (declaration order), 3 old-side export
  failures (openxr include path, vr_crash.cpp); Android build_native.sh.
- Interleaved header_cost (like a game file): vr_api.h whole was 36-42 ms with q_defs.h 11-17 of it; now the umbrella is
  24-28 ms with q_defs.h 20-22 the same run, one area 20-21, two 22: a user pays ~0-2 ms over q_defs.h, was ~25.
- The game headers: game_rt.h's own text is ~6 ms of its 48-54 (glm vec3 15, q_defs.h 11, string.h 6, progs.h 7: all
  used by the game code); nothing to forward-declare. game_globals.h (35,291 members) costs 85-185 ms over game_types.h;
  the same struct without its comments costs the same, with its game::Ent/Str/Fn members as plain int 40-140 ms less:
  the cost is the ~30,000 class-typed members (likely their default member initializers: each a non-trivial field;
  not isolated), not the text. Not changed here: a fix keeps `G->name` typed (e.g. a trivial storage type for the struct's members that
  converts to Ent/Str/Fn, or Ent/Str/Fn trivially default-constructible, which changes what an unset local holds); his call.
- Not done: drop_unused's 16 put-back files and header_prune over more headers (brief item 3; budget).
- trivtypes (2026-12-01, his call: "make Ent/Str/Fn trivially constructible"): done, and the guess above was wrong.
  Interleaved header_cost on a quiet machine (16 rounds, median): game_globals.h over game_types.h 59 ms with the
  initialisers, 58 ms trivial, 37 ms with its members as plain int; world.cpp / weapons.cpp unchanged (163 / 352 ms).
  The ~21 ms is the class-typed members themselves, not their constructors; the earlier 40-140 ms was load noise.

| full rebuild (cba_report.ps1, Release, PCH) | wall | compile CPU-s | frontend | backend |
|---|---|---|---|---|
| before (origin/next 572b115f7) | 229.7 s | 915 | 197 | 697 |
| after includes12 | 174.1 s | 643 | 169 | 452 |

- The backend fell 35% with no codegen change: most of the drop is the machine's load. Per header (CBA, same runs):
  vr_api.h 4.1 s (x359, 11 ms) -> off the top-10 (under 3.1 s; its areas below the list); game_globals.h 14.1 -> 9.7 s
  and game_rt.h 10.8 -> 9.0 s (unchanged: load).

## The globals split by usage (globsplit, 2026-12-01)

His words (2026-12-01): "The type-safety seems worth it. Can we keep the type-safety but optimize compilation in some other way? Can we split the huge struct in a reasonable way?" Build only, plus the game proofs.

- Census (Misc/quakevr game files, `G->x` / `g.x` / `qglobals::x` by name; unity groups as game_unity.py makes them,
  N=8, 88 groups): of qglobals' 35,535 members (23,288 game::Fn, 6,640 float, 4,359 int, 648 vec3, 493 Ent, 91 Str)

| named by | 0 | 1 | 2 | 3-5 | 6-20 | 21-100 | >100 |
|---|---|---|---|---|---|---|---|
| functions | 12,180 | 15,257 | 4,485 | 2,576 | 826 | 149 | 46 |
| files | 12,180 | 18,524 | 3,071 | 1,292 | 325 | 99 | 28 |
| unity groups | 12,180 | 18,856 | 2,971 | 1,125 | 305 | 78 | 4 |

  A file names a median 38 globals (p90 147; vr_cvars_gen.cpp 2,333), a unity group 371. The shared ones are few
  (TRUE_ 619 files, self 605, time 577, cVR_OffHand 537, world 516...); the Fn members are mostly one file's own
  functions (14,027 one file, 8,947 none).
- The split: one view a file, no shared header (a view holds the shared globals its file names: 42,341 members in all
  700 views, against 35,535 x ~100 TUs). `gview/<path>.h` (`Quake/game/gview/`, generated by
  `Misc/quakevr/game_gview.py`) is `struct qgv_<path>`: the globals the file names, each at its qglobals offset
  (padding between), same names and types, and `#define QG_VIEW qgv_<path>` outside its include guard. game_rt.h's
  QCPP_ENTERF / QCPP_VM declare `QG_VIEW *const G`, so `G->name` is unchanged in all 1.2 M lines. In a unity group each
  member's view include re-points QG_VIEW right before its code (game_unity.py keeps view includes in place, never
  hoisted; it hoists game_globals.h only for a member that includes it). `game::glob<QG_VIEW> ()` (game_ent.h, was
  `glob ()`) is the view as a reference; game::self () / other () read a 2-member view (`game::SelfOther`), so game_ent.h
  no longer includes game_globals.h (it was what kept the whole struct in 105 TUs). The 10 files that named qglobals
  (pointer-to-member tables, tests' helpers) say QG_VIEW; game_defs.cpp (offsetof for the globals table) keeps the whole
  struct. `game_gview_check.cpp` (generated, on its own) static_asserts every view member's offset and type against
  qglobals (42,343 checks, 0.9 s). qvr_checks `game_gview` runs `game_gview.py --check` (a stale view; a global named
  without rerunning it is a compile error in that file anyway); a new file that includes game_globals.h gets its view
  from the next `game_gview.py` run. The VM layout, saves and the engine's globals table are untouched.
- Interleaved header_cost (8 rounds, median, like a game file): game_rt.h 45.2 ms; + game_globals.h 102.0 (57 over);
  + gview/world.h 46.2, + gview/weapons.h 47.0 (1-2 over). Whole files, before (game_globals.h) / after (their view):
  world.cpp 173.6 / 104.5 ms, weapons.cpp 379.5 / 317.6, vr_cvars_gen.cpp 143.8 / 79.9.

| full rebuild (cba_report.ps1, Release, PCH) | wall | compile CPU-s | game frontend | game TUs | game_globals.h |
|---|---|---|---|---|---|
| before (origin/next 95eb071a4) | 76.1 s | 867 | 63.7 s | 107 | 14.4 s (x106) |
| after globsplit | 55.5 s | 829 | 45.7 s | 108 | off the list (2 TUs) |

- The longest game TUs' frontend: before gu_vr_ad_enemyguns 1,088 ms, game_defs 1,075; after game_defs 1,058 (the
  whole struct, as before), gu_vr_playerdisarm 918, game_gview_check 915. Wall and total CPU are the machine's load.
- Proofs: the 5 game_idiom_hash scenes identical to the base (run first: e1m1_run ee73db8401f1cad4, hip1m1_fight
  5647a37608b43698, beasts_bare 2ca190b29f2f1334, armed_mix16 74298de8ad17bac8, crowd_ad b09bbbcf531f8a7d); saveload
  30/0; syntax_check "Quake.game" 716/716 (every game file alone).

## windows.h behind vr_platform.h (includes10, 2026-11-30)

His words (2026-12-01, item 4 of his ClangBuildAnalyzer notes): "`windows.h` and `q_windows.h` are used in quite a few
files, see if there is any common functionality shared between them (e.g. file opening, enviroment variables, etc) and
extract it to a bespoke lightweight header that isolates the platform-specific code behind a single TU, with an API that
doesn't expose any platform-specific type."

- `Quake/vr/vr_platform.h` (`qvr::plat`, plain types only: `void*` handles, `za::U64`, small structs): libraries
  (`libOpen`, `libFindLoaded`, `libSymbol`, `libClose`, `lastError`), process and thread (`processCpuSeconds`,
  `processAgeSeconds`, `threadCycles`, `comInitThread`, `hiResSleep`), files (`fileIdentity`, `dirWatchOpen` /
  `dirWatchChanged` / `dirWatchClose`), crashes caught (`Fault`, `guardedRun`: the SEH `__try` now lives only here,
  `describeFault`, `guardPageAlloc` / `guardPageFree`), desktop (`foregroundWindow`, `localTime`, `shellOpen`), the wgl
  context (`glCurrentContext`, `glCurrentDC`, `glMakeCurrent`), the registry (`registryString`, `registrySubkey`).
  One TU per OS: `vr_platform_win.cpp` (the only one of them with `<windows.h>`), `vr_platform_posix.cpp` (Linux,
  Android: what each caller did there before, mostly nothing; renderdoc's `dlopen(RTLD_NOLOAD)`, fscache's `stat`).
- Moved off `<windows.h>` (15 TUs): the OpenXR backend header (`vr_backend_openxr_internal.hpp`: its 4 other TUs; the
  Win32 binding `XR_USE_PLATFORM_WIN32` is now `vr_backend_openxr.cpp`'s alone, defined before the header; `glDC` /
  `glRC` are `void*`), `vr_startup`, `vr_voicechat`, `vr_voicenotes`, `vr_bench`, `vr_renderdoc`, `vr_fscache`,
  `vr_audio_cmds` (vr_snd_wav_check's guard page and SEH), `vr_xr_stall`, `vr_modelwatch`, `vr_doom` (its DLL, the GOG
  and Steam registry keys, the WAD folder's "open"), `vr_sleep` (the frame cap's high-resolution timer).
- Measured (cba_report.ps1 on the worker tree, Release, PCH, a busy machine: wall and total CPU are load noise there,
  152 -> 210 s wall and 1306 -> 803 CPU-s, not this change): windows.h 16.4 s x50 -> 9.9 s x36; q_windows.h 13.4 s
  x36 -> 6.6 s x22.
- Still on `<windows.h>` (each genuinely Win32, its calls not shared): `vr_crash` (the crash handler: SEH, minidumps,
  Toolhelp, threads), `vr_diagnostics` (vectored handler for OutputDebugString, SRW locks, `_putenv_s` in ucrtbase),
  `vr_discord` (named pipes, overlapped I/O), `vr_gpustats` (PDH counters), `vr_alloccount` (stack traces, dbghelp),
  `vr_xr_runtime` (the OpenXR runtime registry, env, modules), `vr_runlogs` (file finds, MessageBox, registry),
  `vr_files` (the file layer itself: wide-char paths), `vr_obs` / the net files (Winsock: `winsock2.h` is windows.h
  anyway; net_sys.h's TUs), `vr_backend_openxr.cpp` (the Win32 binding, wgl interop), `vr_platform_win.cpp`, engine `sys_sdl_win.c`, `pl_win.c`,
  and third-party code (Zancle's own platform TUs, mimalloc, imgui, box3d, opus, doomgeneric).

- **bs3headers** (2026-11-30, his words 2026-12-01: "new build time report, please look into it and see if we can
  optimize further"): `plat::spawn` / `spawnRunning` / `spawnKill` / `spawnStop` / `spawnId` / `spawnCloseJob` /
  `findOnPath` (CreateProcessW with a log file, an added environment, a job object; posix_spawn elsewhere) took
  `vr_blender`, `vr_motion_child`, `vr_relight_process` off `<windows.h>`; `plat::resolveIpv4` (getaddrinfo) took
  `vr_netlookup`; net_defs.h names `sys_socket_t` itself on Windows (net_sys.h asserts it is SOCKET), so `net_loop.c`
  no longer parses Winsock. windows.h x36 -> x31.

## The intrinsics headers, the glm instantiations, vr_hands.hpp / vr_backend.hpp (bs3headers, 2026-11-30)

His words as above. Build only (his rule for include work); measured with cba_report.ps1 on the worker tree, Release, PCH
(wall and total CPU move with the machine's load: per-header averages and counts are the comparison).
- `<immintrin.h>`: clang's includes every x86 extension's header (~280 ms). `vr_ao.cpp`'s AVX rays use `vr_avx.hpp`
  (the dozen operations, each written as clang's avxintrin.h defines it: the same builtin or vector expression and
  attributes), `vr_sha256.cpp`'s SHA-NI blocks the same (its own `ni::` helpers; `<cpuid.h>` for the check),
  `vr_findradius.cpp`'s clock `__builtin_ia32_rdtsc` (what `__rdtsc` is). Objects disassembled before and after:
  identical (0 differing lines in all three). Other compilers than clang keep the intrinsics. immintrin.h x16 -> x12;
  the rest: box3d (its SIMD), stb_image, mimalloc, rnnoise, Zancle's threadpool (concurrentqueue's `<algorithm>`), and
  windows.h's (vr_crash, vr_gpustats, vr_crtheap_info) and NIS_Config.h's `<algorithm>` (vr_upscale).
- glm: the VR PCH (vr_pch.hpp) now makes vec2/3/4, ivec2/3, mat3/4 and quat complete (a static_assert on their sizes)
  and uses the common operators in an inline function (clang-cl's PCH instantiates templates: -fpch-instantiate-
  templates by default with /Yc). Before, each VR file instantiated them in its first header holding one. Templates
  (CBA): glm::mat<4,4> 1.7 s (x357), operator* 1.7 s (x628), vec<3> 1.5 s (x529), qua 0.7 s -> together ~0.2 s.
- vr_hands.hpp (x260) 27 -> 9 ms a file and vr_backend.hpp (x192) 36 -> 6 ms: their cost was the glm classes'
  instantiation (now the PCH's), the overload resolution of `glm::vec3{0.f}` member initializers against glm's
  constructor templates (now `{}`: glm's default constructor is defaulted, so value-initialization is the same zero),
  and vr_backend.hpp's two inline helpers (`placeRuntimePanel`: 10 ms of za::atan2 and angleAxis; `legacyGripInRaw`),
  now `vr_backend_place.hpp`, included by the five backend files that call them.
- Not done: glm/vec3.hpp (x136, 25 ms) is the game's (game_rt.h, 127 unity TUs without a PCH: bs3game's split); an
  extern template does not help glm (every member is inline). vr_geom.hpp (x228, 17 ms) is next in line.

| cba_report.ps1 (worker tree) | wall | compile CPU-s | frontend | backend |
|---|---|---|---|---|
| before (origin/next 5bcdbeb5d) | 84.2 s | 905 | 295 | 566 |
| after bs3headers | 56.4 s | 689 | 177 | 485 |

## Zancle builtins for `<math.h>` / `<string.h>` / `<stdint.h>` / `<float.h>` (branch agent/zanclelib, 2026-11-30)

His words (2026-12-01, with his cba_report.ps1 run):

> 2. Replace uses of `<math.h>` and `<string.h>` with Zancle builtins wherever possible, preferring the use of the macro
> version to the template versions. E.g. `sqrt(some_float)` becomes `ZA_MATH_SQRTF(some_float)`. E.g. `strcmp(a, b)`
> becomes `ZA_STRCMP(a, b)`, etc.
> 3. `<float.h>` and `<stdint.h>` could also be replaced by Zancle's `IntTypes.hpp` and `FloatTypes.hpp`. Update the
> vendored version of Zancle to the one in C:\OHWorkspace/SFML if some files are msissing.

- **Vendored Zancle**: his SFML checkout is at `e1737e7a`, the commit the vendored tree matches; only files were
  missing, none changed (no `--update`: that would overwrite the local changes). Added: `Base/FloatTypes.hpp`,
  `Base/Strncpy.hpp`, `Math/Cosh.hpp`, `Frexp.hpp`, `Ldexp.hpp`, `Nextafter.hpp`, `Rint.hpp` (zancle.vcxproj's lists
  regenerated; Zancle's README).
- **Quake/vr's C++ (every .cpp/.hpp; no other engine C++ exists outside Quake/vr and imgui)**, three commits:
  - math: 287 suffixed calls (`sqrtf(x)` -> `ZA_MATH_SQRTF(x)`: the same builtin, exact) and 51 unsuffixed ones.
    Unsuffixed calls were resolved by the compiler, not guessed: a probe build renamed them to `ZLP_<name>` overloads
    tagged `[[deprecated("ZLP F/D/L")]]` (the overload `<cmath>` would pick: float, double/integer, long double), and
    the warnings' file:line:col chose `ZA_MATH_X` / `ZA_MATH_XF`. All 51 were on doubles, so each became the double
    macro: the same function the C call ran (exact on every build). Left alone: 7 `log(...)` calls that are local
    lambdas (vr_goresound.cpp, vr_gadget.cpp), and calls with no Zancle macro (`tanhf`, `isfinite`: `ZA_ISFINITE` folds
    to true under fast-math, not a drop-in), `M_PI` (a double; `za::pi` is a float).
  - strings: 91 calls (`strcmp` 36, `strstr` 15, `strlen` 15, `strncmp` 9, `memcpy` 7, `memmove` 5, `strncpy` 3,
    `memset` 1) -> `ZA_STRCMP` .. (`__builtin_strcmp` ..: the same functions). `strchr` (130 calls), `strrchr` (50),
    `strcspn` (33), `strspn`, `strcpy` have no Zancle macro: they keep `<string.h>` in 88 VR files.
  - `<stdint.h>`: in the files that include it themselves, `uint32_t` .. -> `za::U32` .. (968) and `uintptr_t` ->
    `za::UIntPtrT` (53): the very same types (`__UINT32_TYPE__` ..). Kept in 5 files (`intptr_t`, `INT32_MIN`).
  - `<float.h>`: `FLT_MAX` .. -> `ZA_FLOAT_MAX` .. (18) and `<math.h>`'s `INFINITY` -> `ZA_FLOAT_INFINITY` (9), from
    `Base/Limits.hpp` (the compiler's `__FLT_MAX__` ..). Not `FloatTypes.hpp`: its `za::F32` is C++23's `_Float32`, a
    type distinct from `float` (overloads, conversions): it replaces nothing in `<float.h>`.
  - Includes in Quake/ (direct includers; Quake/vr's C++ in brackets), origin/next -> now: `<math.h>`/`<cmath>` 94 (62)
    -> 43 (11), `<string.h>`/`<cstring>` 200 (129) -> 159 (88), `<stdint.h>`/`<cstdint>` 114 (110) -> 9 (5),
    `<float.h>`/`<cfloat>` 6 (5) -> 1 (0). Each file gets the Zancle header of each macro it now calls.
- **Not converted**: C files (the math macros' headers are C++: `Math/Priv/Impl.hpp`'s templates; the string ones would
  drop nothing: every C file still calls `strchr`/`strcpy`/`q_strlcpy`'s neighbours through quakedef.h's
  `<string.h>`); the GLSL in `vr_glsl_*.h` (shader text); imgui (third-party); Quake/game/ (waits for qcidiom7, which
  changes every game file now: the same script, `Misc/quakevr/includes/zancle_builtins.py`, runs there next).
- **Measured** (`Misc/quakevr/cba_report.ps1`, Release, this tree, before 2026-11-30_123333 / after 2026-11-30_125620;
  the machine shared with other build workers, so wall and CPU totals are noise: wall 117.1 -> 163.9 s, compile CPU
  1047 -> 702 s): `ucrt/string.h` 7.3 s in 591 TUs -> 5.5 s in 545 (-1.8 s CPU); `<math.h>`, `<stdint.h>`,
  `<float.h>` are under ClangBuildAnalyzer's listing threshold both times (cheap headers: the gain is the explicit
  Zancle includes, not time). The rest of `<string.h>`'s cost comes through quakedef.h / q_stdinc.h (the C engine).
- Checks: Release builds (ccache, no PCH: the missing-include check) after each batch, the full PCH rebuild (the
  report's), the Android build once. No tests (his rule for include/build work).

### zanclelib, part 2: the leftovers into Zancle, and Quake/game/ (2026-12-01)

His words (words_1201l.md), on the leftovers (strchr, strrchr, strcspn, strspn, strcpy; isfinite, M_PI, tanhf):

> Can you add these to Zancle (both in the SFML folder and in the vendored folder) using the same pattern as the
> existing utilities (prefer builtins, avoid dependencies and standard library, etc), and then update the remaining
> files in our Quake VR project?

- **New in Zancle** (written in his `C:/OHWorkspace/SFML` checkout, not committed there; copied byte for byte into
  the vendored tree): `Base/Strchr.hpp`, `Strrchr.hpp`, `Strcspn.hpp`, `Strspn.hpp`, `Strcpy.hpp` (`ZA_STRCHR` ..,
  `Strncpy.hpp`'s pattern: `__builtin_*`, `<cstring>` only in the no-builtin fallback), `Math/Tanh.hpp`
  (`ZA_MATH_TANH`/`F`/`L`, `Cosh.hpp`'s pattern), `Base/IsFiniteBits.hpp` (`ZA_ISFINITE_BITS(x)`: float or double,
  the exponent bits through `ZA_BIT_CAST`, so it stays right under `-ffinite-math-only`, where `ZA_ISFINITE` folds to
  true) and `Math/Constants.hpp`'s `za::piDouble` (`static_assert(za::piDouble == M_PI)`).
- Checked (`scratch/zl_newtest.cpp`, clang-cl -O2 and the NDK's clang -O2): `tanhf` and `ZA_MATH_TANHF` agree on every
  4097th float bit pattern (the same libm function: on the Quest the compiler merges the two calls into one);
  `ZA_ISFINITE_BITS` matches `isfinite` on those floats and on doubles; the string macros return what the C library's do.
- **Quake/vr**: 227 more string calls (`strchr` 130, `strrchr` 49, `strcspn` 34, `strspn` 7, `strcpy` 7), 2 `tanhf`,
  25 `isfinite`/`M_PI`. `<math.h>` is now in no VR C++ file (11 -> 0), `<string.h>` in 9 (86 -> 9: `wcsncmp`,
  `strnlen`, `strtok`, `strpbrk`, `_stricmp`, `strdup` left).
- **Quake/game/**: its unqualified `floor`/`rint`/`sin` .. are the QC builtins (`qbi::`, float in, float out: game_rt.h),
  not the C library's, so they stay; the C library calls inside those wrappers (`::sqrt ((double)..)` ..: 8) became
  `ZA_MATH_SQRT` .. (the same double functions), `strcmp` (6, with `QCPP_SEQ`/`QCPP_SNE`) `ZA_STRCMP`. game_rt.h
  (99 TUs) no longer includes `<math.h>` or `<string.h>`. The 5 `game_idiom_hash.sh` scenes: see the result line below.
- `Misc/quakevr/includes/zancle_builtins.py` knows the new macros (and `tanh` in the probe).
- Result: the 5 game_idiom_hash scenes identical to the base run (e1m1_run daf4b5931e155447, hip1m1_fight 5647a37608b43698, beasts_bare 2ca190b29f2f1334, armed_mix16 74298de8ad17bac8, crowd_ad b09bbbcf531f8a7d), which also covers part 2's Quake/vr conversion (same build). Release and Android builds pass.

## Game unity groups by compile weight; cvar handles as a table (branch agent/buildtu2, 2026-11-30)

Follows "The heaviest TUs' backend" (its "Planned, not done" items). Build only, no tests (his rule, words_1130o.md); the
5 game_idiom_hash.sh scenes identical before and after (the regrouping changes the TUs and link order: e1m1_run,
hip1m1_fight, beasts_bare, armed_mix16, crowd_ad), cvarlist identical (4634 cvars; names, values, flags).

- **game_unity.py groups by compile weight**, not 8 files at a time: the same ceil(files/8) = 88 groups of consecutive
  files (a folder's files together), each up to 2N = 16 files, with the smallest per-group weight limit that needs no
  more groups (`balanced_groups`; a file heavier than the limit alone: vr_arena_test). The weight is
  9 x functions + 2 x statements (`;` outside comments), fitted on two runs' 177 groups: a group's backend ~1.4 ms a
  function + 0.3 ms a statement (correlation 0.94; functions alone 0.71, bytes 0.77). Functions alone (the first try)
  only moved the problem: the largest group 729 functions instead of 3122, but gu_vr_dmloose (564 functions, 13918
  statements) took 6.5 s. File-local names: no clash in any new group (scratch/buildtu2_locals.py: the anonymous
  namespaces' names outside g/fld/qb/fnum and file-scope statics; only `using game::Ent`, which may repeat).
- **VR_CVars_InitGenerated** (vr_cvars_gen.cpp): the 2333 unrolled `VR_CVar_Make` calls are `cvarHandleMakes[]`, a
  constexpr table of {name's string global, statement, `&qglobals::cvarh_<name>`}, and one loop doing the same three
  stores and call in the same order (the one name with no string global, vr_agrunt_ragfire_rate, made by
  PR_SetEngineString as before: row name 0). A new handle is a row (QUAKEC_MIGRATION.md 3.5). Converted once
  (scratch/buildtu2_cvartable.py); since the C++ switch the file is the source, no generator writes it.
- **VR_SetupViewEntities** (vr_view.cpp): its big one-caller steps `[[gnu::noinline]]` (updateFingerFrames,
  setupPosing, setupHolsters, setupAttachments, setupMagazines, setupAmmoPouch, setupGadget, gadgetTouches,
  setupWorldWeapons, drawHandBones, drawTuningAids, selfCollideDrawn): once a frame each, the calls cost nothing.

cba_report.ps1, Release, full rebuild; a shared machine (other workers' builds), the load differs between runs:

| | before (origin/next 4bed4a3, _134843) | groups by functions (_134413) | after (_140756) |
|---|---|---|---|
| wall | 285 s | 226 s | 233 s |
| compile CPU (fe / be) | 679 s (185 / 469) | 773 s (218 / 525) | 677 s (180 / 473) |
| longest game TU (backend) | 8.81 s gu_ad_mon_dfury | 6.48 s gu_vr_dmloose | 3.60 s gu_vr_mg3_supershambler |
| game TUs over 3 s / over 2 s | 23 / 42 | 28 / 45 | 17 / 68 |
| game backend total | 211 s | 225 s | 211 s |
| VR_CVars_InitGenerated | 0.68 s | 0.003 s | 0.003 s |
| VR_SetupViewEntities (vr_view TU) | 1.07 s (3.58 s) | 0.99 s (4.37 s) | 0.57 s (3.29 s) |

The middle run was the most loaded (engine TUs 15-30% slower: imgui 3.24 / 5.15 / 3.90 s). The total game backend does
not change (the same code, regrouped); the longest TU, which bounds a full build's tail, is 2.4x shorter. The engine's
longest backends are now vr_menu (5.2 s), vr_flatsight (4.0), imgui (3.9), vr_agarmor (3.7).

## Game TUs back in their groups; tests unoptimised; a cheap gview check (branch agent/bs3game, 2026-12-01)

His report 2026-11-30_203857 against _151023: game backend 203 -> 274 s, game TUs 98 -> 127. Measured on one tree,
one after another (cba_report.ps1, Release, nothing else building; CPU-s of the game part, cpu_sum.py):

| tree | game TUs | game fe s | game be s |
|---|---|---|---|
| a084d7314 (the code of his _151023 run) | 108 | 59.8 | 255.4 |
| origin/next before (5bcdbeb5d) | 127 | 52.8 | 245.9 |
| + hoisted includes, name clashes kept apart, tests grouped apart | 94 | 42.8 | 236.4 |
| + the tests' groups unoptimised (QvrGameTestsO0) | 94 | 41.1 | 195.3 |

- **The backend "regression" was load:** the same code as his 15:10 run costs as much or more here (255 s); his
  _151023 run and _203857 ran under other workers' load (wall 107 / 99 s, ours ~50 s). The game code did not grow
  (bs3g weight: 1.24 M before and after; the +42k statements were game_gview_check.cpp's asserts).
- **The TU count was real:** game_unity.py left a member out of the groups when it included anything but the game
  headers; includes-8/9 (cvars/tunables by area: `vr_tunables_nav.hpp`...), qcprofile (`vr/vr_tracy.h` in 13 files)
  and console.h/cmd.h in tests put 22 more files on their own. Now a member's other includes are hoisted into the unity
  file after the game headers (before the renaming macros; only headers with an include guard and no file-scope
  `static` variable, else the file stays alone): 3 files alone (game_defs, game_table, game_gview_check), 91 groups.
- **File-local name clashes:** files that were alone before (vr_crucified + its test: `flMonster`; the newer tests:
  `Step`, `check`, `giveUp`...) define names at namespace scope outside g/fld/qb/fnum. local_names() collects every
  file's namespace-scope definitions (column 0, comments stripped; a function counts when defined) and pack() starts
  a new group rather than put two definitions of one name together (16 such names today, all in tests and
  vr_crucified/vr_embedhold).
- **Tests apart and unoptimised:** the *_test.cpp files group among themselves (26 groups), and each test group's
  own code compiles under `#pragma clang optimize off` (after the hoisted headers, so header inline code is as
  before): game test backend 50 -> 15 s. Precise FP and -ffp-contract=off: the float steps are the same. A release
  build (QVR_NO_TESTS) has no tests anyway. `/p:QvrGameTestsO0=0` optimises them again.
- **game_gview_check.cpp** (42,000 static_asserts, 1.4 s frontend in every build) is 13 asserts: the layout model's
  compiler-side facts (each qglobals member type's sizeof is its model size and its alignment divides 4; sizeof
  (qglobals) is the model's total; SelfOther's two members). With layout()'s offset-comment check and every view
  written from the same model (qvr_checks game_gview: no view differs), each view member is at qglobals' offset with
  qglobals' type, as before.
- **game_rt.h** (95 includes after the regrouping, 7.6 s, 81 ms each) has ~9 ms of its own: the rest is glm/vec3.hpp
  (~42 ms with the CRT base it brings first), progs.h (~26: protocol.h, mathlib.h, common.h) and q_defs.h (~22, the
  C headers). Nothing most game files don't need: no split. The lever left is a game precompiled header (~7 s CPU),
  not done (the game files are ccache's best hits).
- The heaviest game backends now: gu_ad_client_ghook 4.9 s, gu_ad_ai_ammoresist 4.7, gu_ad_hipspawn 4.5,
  gu_ad_traps 4.2 (the weight model under-rates some AD files); the test groups are all under 1 s.
- Checked: game_idiom_hash.sh's 5 scenes identical to origin/next (beasts_bare, armed_mix16, crowd_ad, e1m1_run,
  hip1m1_fight).

## unitybench: game unity groups vs ccache (branch agent/unitybench, 2026-12-01)

His words (2026-12-01): "Is using unity builds actually a positive if we're using ccache now? Maybe it's better to
disable them? Please do a quick benchmarking test."

**Answer: yes, still a positive; unity stays on (`QvrGameUnity` 8, no default changed).** The only unity switch is the
game's (`QvrGameUnity`): the engine and the libraries have none, so the engine cases below are controls. ccache can't
replace it: an edit always misses (the edited text is new), and a warm-cache full rebuild costs per file (ccache's
lookup, MSBuild's process start), so fewer, larger TUs win there too.

Method: two checkouts of the same commit (this tree ON, `scratch/ub_off` with `-p:QvrGameUnity=0` OFF, so both stay
incremental), `Misc/quakevr/includes/unity_bench.py` (each build in a Windows job object: wall and the CPU of every
process it started; ccache hits/misses from a separate `--stats` pass). **kit path**: the kit's MSBuild call and
ccache environment (Release no-LTO, no PCH, the shared F:\ccache\cache; cold = `CCACHE_RECACHE=1`); **VS path**: his
(Release no-LTO, PCH, no cache). Edits append a new unused constant (a code change). 3 reps, A/B interleaved (order
alternating), medians; a shared machine (other workers' rebuilds: 9-70% load from other processes, so single runs vary
2x; read the medians and the CPU column).

| case | path | ON wall | OFF wall | ON CPU-s | OFF CPU-s | ccache misses ON / OFF |
|---|---|---|---|---|---|---|
| full rebuild, cold cache | kit | **257** | 336 | 1064 | 1162 | 1031 / 1660 (all) |
| full rebuild, warm cache | kit | **175** | 209 | 213 | 278 | 0 / 0 (1031 / 1660 hits) |
| full rebuild | VS | **150** | 281 | 698 | 838 | - |
| one engine .cpp (vr_hands.cpp) | kit / VS | 11.4 / 9.4 | 11.9 / 13.2 | 19 / 18 | 23 / 21 | 1 / 1 |
| VR header (vr_hands.hpp, 260 TUs) | kit / VS | 109 / 61 | 107 / 54 | 436 / 237 | 431 / 258 | 260 / 260 |
| one game .cpp (combat.cpp) | kit / VS | 23.0 / 14.0 | **17.0** / 15.5 | 22 / 18 | 22 / 18 | 1 / 1 |
| game header (decls/vr_melee.h, 80 files) | kit / VS | **18.2 / 34.3** | 40.9 / 46.3 | 89 / 76 | 80 / 66 | 36 / 80 |

- **Full builds**: ON 1.3x (kit cold), 1.2x (kit warm), 1.9x (VS) faster in wall, with less CPU.
- **A game header edit** (the common loop for game work): ON 2.2x (kit) / 1.35x (VS) faster: 36 group compiles
  instead of 80 files, each parsing game_rt.h and the decls once.
- **One game .cpp**: the only case OFF can win, by a few seconds: the edited file's whole group compiles (combat.cpp,
  238 KB, is in gu_buttons with buttons.cpp and client.cpp, both large). Pairs (ON / OFF): kit 8.8 / 8.6, 23.4 / 17.1, 23.0 / 17.0; VS 8.4 / 15.5,
  22.0 / 18.0, 14.0 / 11.2; the total CPU the same (MSBuild and the link dominate an incremental build).
- **Engine cases**: the same both ways (as expected: no engine unity). Side finding: a widely used engine header costs
  ~1.8x more on the kit path than the VS path (no PCH under ccache: 436 vs 237 CPU-s for the same 260 TUs).
- **ccache hit rates**: cold 0%, warm 100% (both), one .cpp 1 miss, a header all its includers miss. A comment-only
  edit is a preprocessed-mode hit (only the preprocessor runs), so benchmarks must change code.
- **Decision**: OFF doesn't win his everyday loop clearly (a few seconds on a single game .cpp, lost on any game header
  and every full build): unchanged. If single-file edits ever dominate, a smaller group size (`/p:QvrGameUnity=4`) is
  the middle ground; it was not measured here.
- **cba_report.ps1**, one full rebuild each (his path, back to back on a quieter machine; ON `build/cba/2026-12-01_003343`,
  OFF from the ub_off checkout with `QvrGameUnity=0` in the environment): ON **66 s** wall, game 94 TUs, 288 CPU-s
  (fe 46, be 241, longest 6.3 s); OFF **216 s**, game 723 TUs, 275 CPU-s (fe 88, be 181, longest 2.9 s). The traced
  compile CPU of the game is about the same (unity halves the parsing, the bigger TUs cost a bit more codegen); the
  wall difference is the per-file cost the traces don't show (723 clang-cl starts, MSBuild scheduling them).
  (ON's engine part ran under more load: engine-vr 530 vs 313 CPU-s for the same files.)

## GLM 1.0.3 and lighter GLM function headers (branch agent/glmup, 2026-11-30)

His words (words_1201p, item 2): "Since we have forked GLM, is there anything that we can optimize further there in terms of compilation times? At
the same time, also manually upgrade GLM to 1.0.3 (https://github.com/g-truc/glm/releases/tag/1.0.3) which seems to
be the latest version. Do not reintroduce expensive standard library includes."

- **1.0.3**: the official release archive (C:/OHWorkspace/tools/glm-1.0.3), merged into the fork by
  `Misc/quakevr/glm_check/glm_update.py` (a 3-way merge against 1.0.1 after giving both releases the fork's mechanical
  edits; README.QVR.md, "Updating from upstream"). No standard header came back: 1.0.3's vec3/vec4 operators go through a
  new `detail/compute_vector_decl.hpp` that includes `<functional>` (its `std::plus`... are now `glm::qstd::plus`...).
- **Same results as before**: glm_check 104/0 against upstream 1.0.1 (8 new operator checks). Pristine 1.0.3 differs in
  4: `dot(vec4)` sums left to right whenever `_MSC_VER` is defined (clang-cl defines it; Android never did), `vec4 *
  mat4` uses that `dot`, and `-vec3` became `0 - v` (`-(+0)` is `+0`, not `-0`: the sign reaches atan2). The fork keeps
  1.0.1's `type_vec3.inl`, `type_vec4.inl`, `type_mat3x3.inl`, `type_mat4x4.inl` and the pairwise `dot` under clang;
  the rest of 1.0.3 is in (README.QVR.md lists what).
- **Compile time of 1.0.3 itself** (A/B micro TUs, -ftime-trace totals, 9-11 interleaved runs, median; machine shared):
  1.0.3's own vector operators cost +4-6 ms in every file that includes a vector (vec3 TU 19.4 ms with 1.0.1's
  operators vs 25.6 with 1.0.3's) - another reason to keep 1.0.1's.
- **Function headers without the vector types**: `exponential.hpp`, `common.hpp` (func_common.inl), `geometric.hpp`
  and `matrix.hpp` included vec1-4 / vec3 / vec2-4 only to declare templates on `vec<L, T, Q>`; now vec1 only (the
  scalar overloads use it) or nothing. No-PCH rebuild (cba_report.ps1 -NoPch, runs A (before), B, B again; header rows
  of ClangBuildAnalyzer): geometric.hpp x415 7.0 -> 4.9 / 5.8 s, matrix.hpp x366 6.8 -> 4.0 / 4.7, mat3x3.hpp x356 7.9 ->
  5.1 / 5.9, common.hpp x417 4.7 -> below the list's threshold; glm rows together 44 -> 31 / 36 s. Whole-build CPU
  620 / 585 / 646 s: the machine's load swings more than that. Micro TU "VR file without the PCH" (vec3, vec2,
  geometric, common, trigonometric): 86 -> 65 ms median. **With the PCH** (vr_pch.hpp on PC and Android: glm.hpp whole)
  the VR files don't parse these headers at all: this helps the no-PCH builds and the include tools, not the default
  build. The game files (no PCH on PC) include only vec3.hpp, unchanged.
- Measured, no gain (not done): `GLM_FORCE_XYZW_ONLY`, `GLM_FORCE_INLINE`, constexpr off (`GLM_CONSTEXPR` empty): all
  within noise on the vec3 / VR-file / mat4 micro TUs. `GLM_FORCE_PURE`: nothing to gain (GLM_ARCH is already "unknown",
  GLM_CONFIG_SIMD 0: no intrinsic headers). The quaternion headers keep vec3/vec4 (their bodies and relational results
  need them). A lighter `fwd.hpp`: its 24 includers are PCH files. Unused GLM files cost nothing (never opened).
- Left: GLM's cost now is vec3.hpp in the game TUs (~17 ms each, about half of it setup.hpp + the CRT's assert.h, which
  the game's C headers bring anyway) and the PCH's glm.hpp (once per build).
- Checked: build (Release) 0 warnings, Android build_native.sh, glm_check 104/0 (and --all-headers), no-PCH rebuild 0
  errors. No game tests (his build-only rule, words_1130o; the fork's results are 1.0.1's by glm_check).

## Dependency audit: headers to split, windows.h and SDL, the C/C++ library left (branch agent/depaudit, 2026-12-01)

His words (words_1201p.md, items 5-7):

> 5. Any other header that could be split in smaller ones to untangle the include tree further?
>
> 6. Could `windows.h`  or expensive dependencies such as SDL be isolated/optimized further? Are we using the same tricks
> that Zancle's `WindowHeader.hpp` uses to mimize the overhead of including `windows.h`?
>
> 7. Is there any remaining C or C++ Standard Library dependency?

Build only (his rule for include work, words_1130o.md: "I don't want the worker to run any tests. I just want it to
actually just build the code"). Measured with `Misc/quakevr/cba_report.ps1` (fresh full rebuilds, with and without the
PCH: his Visual Studio build uses the PCH, the kit's ccache builds don't) and the standalone `header_cost.py`; the
machine was shared (an Android build, other workers), so per-header totals and counts are the comparison, not wall.
Scripts (scratch, not committed): a /showIncludes census of all 1401 compile_commands files, a per-declaration
breakdown of a header's parse time from the -ftime-trace files, and interleaved clang-cl timings of header variants.

### 5. Headers: the ten worth splitting (ranked by TUs x parse cost, both builds)

`cba_report.ps1` before the fixes (origin/next 910f6989): PCH build 878 compile CPU-s (frontend 269), no-PCH 865
(frontend 324). "PCH" / "no-PCH": avg ms a TU as ClangBuildAnalyzer charges it (inclusive of what it drags in first).

| header | TUs | PCH | no-PCH | what costs | proposal |
|---|---|---|---|---|---|
| game/game_rt.h | 95 (unity) | 246 | 98 | glm/vec3.hpp 83 ms a game TU (no PCH in the game), progs.h, server.h | the game's vec3 without glm's relational/bool vectors (glm worker), a game-only server.h slice (edicts, globals) |
| q_defs.h | 691 | (PCH) | 33 | the CRT base: limits/stddef/stdarg/float/stdint/sys/types.h pull vcruntime.h, sal.h, corecrt.h | compiler builtins (Zancle Limits/IntTypes/SizeT, `__builtin_va_list`); pays only where a TU then reaches no other CRT header (see 7) |
| q_gl.h | 256 | (PCH) | 46 | SDL_opengl.h 20 ms: SDL_opengl_glext.h 13, SDL_config.h 4 | a generated `q_glapi.h` with only the GL enums / PFN typedefs the engine uses; no SDL under the GL headers |
| gl_texmgr.h | 239 | (PCH) | 42 | q_gl.h 18 + q_defs.h 12 | `gl_texmgr_fwd.h` (gltexture_t and the calls without GL types) for the VR files that only hold texture pointers |
| host.h | 277 | - | 41 standalone | SDL_assert.h 20 ms (for Host_Error's breakpoint) | **done** |
| vr_hands.hpp | 260 | 10 | 41 | glm mat/quat classes and their operators | hands::State (data) apart from the functions; most includers read the State only |
| vr_geom.hpp | 228 | 21 | 17 | the inline bodies' glm template overload resolution: yawOf's glm::degrees 4.8 ms a TU, closestOnSegment 4, safeNormalize 2.8, closestOnTriangle 2, ...; glm/geometric.hpp 21 ms standalone | **done** |
| vr_mem.hpp | 194 | 6 | 36 | AnkerlUnorderedDense.hpp 18 ms, for the `heldBytes` overloads of ankerl map/set/pair | forward-declare ankerl's map/set/pair (a Zancle `AnkerlUnorderedDenseFwd.hpp`, its versioned namespace); the full header only in files that own a map. Not done: the overloads must all be declared before the templates (they find each other for nested containers) |
| vr_backend.hpp | 192 | 8 | 38 | glm mat4/quat, the backend types | the pose types (`vr_backend_types.hpp`) apart from the backend interface; bs3headers already moved its inline helpers out |
| vr_ragdoll.hpp / vr_box3d.hpp / vr_box3d_internal.hpp | 117 / 94 / 27 | 19 / 19 / 204 | 64 / 61 / 209 | box3d's public header, ankerl, the cvar/tunable areas, progs/world | a `vr_b3fwd.hpp` of the box3d handle types for the 117 ragdoll includers; vr_box3d_internal.hpp split by its four users' needs (diag, props, ragdoll, debris) |

Also high per TU, few TUs: vr_menu_internal.hpp (8 TUs, ~500 ms: the menu's page tables), vr_rigstudio_internal.hpp
(9, 274 ms), q_windows.h / q_winsock.h / net_sys.h (below).

**Done (clear wins):**
- **host.h** no longer includes SDL_assert.h (SDL_stdinc.h, SDL_config.h, ~20 ms of its 41 standalone): `Host_Error`
  breaks with sys.h's `Q_TriggerBreakpoint()` (`__debugbreak` / `__builtin_debugtrap`: what `SDL_TriggerBreakpoint`
  expands to on these compilers). The one file that had SDL_assert from it (gl_rmain.c, for common.h's `VEC_POP`)
  includes it itself.
- **vr_geom.hpp split**: `vr_geom_closest.hpp` holds `safeNormalize` and the segment / triangle closest points (the
  ones needing glm's geometric functions), included by the 30 files that call them; vr_geom.hpp keeps the scalar and
  vec3 basics on `<glm/vec3.hpp>` alone, and `yawOf` multiplies by glm::degrees' own factor (the same float) instead of
  instantiating it. 3 files that used nothing from it dropped the include. The canonical-helpers allowlist follows
  (vr_geom.hpp 7 sites, vr_geom_closest.hpp 4).
- **Measured** (cba_report.ps1 full rebuilds, a very busy machine: walls 180-290 s, so wall and total CPU are load;
  the header rows are the comparison):
  - no-PCH, base / new interleaved, medians of 3: host.h 1.3 s (x277) -> under the listing threshold; SDL_stdinc.h
    reached by 314 TUs (1.2 s) -> 80 (0.4 s); vr_geom.hpp 2.2 s (x228) -> 0.9 s (x224) + vr_geom_closest.hpp 0.4 s
    (x34). glm/geometric.hpp is still reached by 413 TUs through other headers (vr_hands.hpp, vr_backend.hpp...), so
    without the PCH the split saves vr_geom's own text, not geometric.hpp.
  - PCH (his Visual Studio build), one run against the audit's base run: vr_geom.hpp 4.9 s (x228, 21 ms) -> 0.85 s
    (x224, 3 ms) + vr_geom_closest.hpp 0.5 s (x34): ~3.5 CPU-s less, the inline bodies' glm overload resolution.
  - Together a few CPU-s of ~600-900: a step, not a cure. The bigger remaining items are the proposals above
    (q_gl.h's SDL_opengl.h 256 x 20 ms, vr_mem.hpp's ankerl 194 x 18 ms, game_rt.h's glm).

### 6. windows.h and SDL

- **Zancle's `Base/WindowsHeader.hpp`** sets `WIN32_LEAN_AND_MEAN` and `NOMINMAX` (both already in `q_windows.h`), plus
  `_WIN32_WINNT` / `WINVER` / `_WIN32_WINDOWS` 0x0602 and `UNICODE` / `_UNICODE`. Those four select APIs, not parse
  cost: `UNICODE` would turn every `CreateFile`/`MessageBox` macro we call into the W version, so they are not copied.
  It forward-declares no handles; SFML's `Window/WindowHandle.hpp` does (`struct HWND__`), and our equivalent is
  `vr_platform.h` (includes10): `void*` handles and plain types, `<windows.h>` in `vr_platform_win.cpp` only.
- **The other `NO*` macros** (clang-cl /Zs of a one-line file, interleaved, medians of 21, a busy machine): lean
  windows.h is 141-221 ms over an empty file (34.7k lines); `NOGDI NOUSER` drops 8k lines and measured 0-30 ms; the
  rest (`NOSERVICE NOMCX NOIME NOKANJI NOHELP NOPROFILER NOCOMM NOSOUND`) within the noise. The base (winnt.h,
  winbase.h) is the cost and no macro removes it. With 18 TUs on q_windows.h that is under 0.5 CPU-s a build: not
  applied (each of those TUs would have to prove it uses no GDI/USER call).
- **What is still on windows.h** (18 q_windows.h TUs + 6 q_winsock.h): each genuinely Win32 (includes10's list:
  crash handler, diagnostics, discord pipes, PDH, dbghelp, OpenXR runtime registry, run logs, the file layer, OBS /
  Winsock, the OpenXR Win32 binding, vr_platform_win.cpp, sys_sdl_win.c, pl_win.c). Moving more of them behind
  vr_platform.h saves ~0.3 CPU-s each but no wall time (they compile in parallel with 1000 others).
- **SDL**: Quake/game reaches none. 52 Quake/vr files include an SDL header directly, each only the piece it calls
  (sdl_narrow.py: window, events, GL context, audio, clipboard, timer, the studios' windows); vr_engine.hpp's
  quakedef.h brings SDL_stdinc/assert/atomic/version, but only into the PCH (vr_pch.hpp: parsed once) and one other file.
  The wide one left is **q_gl.h's SDL_opengl.h** (256 TUs, 20 ms each without the PCH; proposal in 5). Smaller:
  download.h / savedata.h (SDL_atomic.h for their atomics), host.h (done above). `SDL.h` itself: only the C engine's
  platform, input, video and sound files.

### 7. The C and C++ standard library left

C++ standard headers: **none in our code**. Quake/vr, Quake/game and the C engine include no C++ library header
directly. Transitively (a /showIncludes census of all 1401 TUs), 482 of 532 VR TUs reach exactly one: `<initializer_list>`
(with `yvals_core.h`, `<cstddef>`), through Zancle's `Base/InitializerList.hpp`, deliberately: MSVC's STL lays
`std::initializer_list` out as two pointers, so on Windows Zancle must use the real one (its own definition is used
on Android's libc++). Zancle's other `<type_traits>`, `<bit>`, `<new>` includes are fallbacks for compilers without the
builtins (not taken with clang). The rest is third-party: imgui (`<cstdio>`, `<cstdlib>` in 25 / 14 VR TUs), box3d,
mimalloc, opus, recast, rnnoise, NIS_Config.h (`<algorithm>`: vr_upscale), Zancle's threadpool (concurrentqueue).

C headers, direct includes (files) by area, and what keeps them:

| header | engine C | Quake/vr | game | Zancle | third-party | what our code calls (VR, calls) | Zancle has |
|---|---|---|---|---|---|---|---|
| `<stdio.h>` | 40 | 156 | 3 | 4 | 119 | fprintf 208, snprintf 138, fclose 133, fopen 100, sscanf 59, fread 58, fwrite 39, fseek 37 | no: needed (Con_Printf's vsnprintf, the FILE layer) |
| `<stdlib.h>` | 36 | 143 | | 3 | 103 | atoi 166, atof 121, getenv 47, abs 47, strtol 29, strtof 29, free 29, strtod 21, malloc 8, qsort 4 | `abs` only (`Math/Abs.hpp`); parsing, getenv, the heap: needed |
| `<string.h>` | 63 | 1 | | 17 | 108 | (zanclelib converted Quake/vr: one file left) | yes (`ZA_STR*`, `ZA_MEM*`) |
| `<time.h>` | 8 | 33 | | 4 | 9 | time 59, localtime 25, strftime 25 | no: needed |
| `<math.h>` | 36 | | | 38 | 45 | (the C engine: mathlib.h) | yes for C++ (`ZA_MATH_*`); the C engine's are C |
| `<ctype.h>` | 3 | 18 | | | 13 | tolower 26, isdigit 19, isalnum 7 | no |
| `<stdarg.h>` | 2 | 18 | 1 | | 23 | va_list 24, va_start 22 | no (clang's own header, cheap) |
| `<stddef.h>` | 4 | 15 | 2 | 2 | 48 | offsetof 46 | `SizeT`, `PtrDiffT`; `offsetof` no (clang's own) |
| `<stdint.h>` | 9 | 5 | | 2 | 54 | intptr_t, INT32_MIN | yes (`IntTypes.hpp`; zanclelib left these 5) |
| `<limits.h>` | 4 | 7 | | 1 | 20 | PATH_MAX 7, INT_MAX 3, INT_MIN 3 | `ZA_INT_MAX` / `ZA_INT_MIN` (`Base/Limits.hpp`); PATH_MAX is POSIX |
| `<errno.h>`, `<signal.h>`, `<wchar.h>` | 6, 0, 0 | 4, 2, 2 | | | | errno 11; signal/raise (crash tests); wcslen | no |

Transitively nearly every TU still reaches the CRT base (vcruntime.h, sal.h, corecrt.h: 1398 of 1401), `<time.h>`
(1303: sys.h, for `Sys_GetFileTime`'s `time_t`), `<math.h>` (1234: the C engine's mathlib.h, through protocol.h) and
`<assert.h>` (1170: glm's setup.hpp). Standalone, each C header costs 10-40 ms over an empty file, but they share
the base: stdio + stdlib + string + time + math together measured the same as any one of them. So dropping one C
header from a TU saves little unless it drops the last one; the two that would make most TUs CRT-free are sys.h's
`<time.h>` (its `time_t` is already defined by q_defs.h's `<sys/types.h>` on both platforms) and mathlib.h's
`<math.h>` (its macros could use `__builtin_sqrtf` ...). Proposed, not done: each needs a pass over the files that
call `time()` / `sqrt()` through them.

## includes13: the audit's proposals done (branch agent/includes13, 2026-12-01)

q_gl.h on a generated `q_glapi.h` (gen_q_glapi.py; qvr_checks `gl_api`), vr_mem.hpp on Zancle's
`AnkerlUnorderedDenseFwd.hpp`, sys.h without `<time.h>`, mathlib.h without `<math.h>`. No-PCH A/B, medians of 11:

| header | TUs | base ms | new ms | change | how |
|---|---|---|---|---|---|
| q_gl.h (C, like gl_texmgr.c) | 256 | 33.6 | 7.0 | -26.6 | generated `q_glapi.h` instead of SDL_opengl.h |
| q_gl.h (C++, like vr_menu.cpp) | 256 | 31.1 | 6.4 | -24.6 | (same) |
| gl_texmgr.h (C) | 245 | 44.6 | 23.5 | -21.1 | through q_gl.h; what is left is q_defs.h (19 of it) |
| vr_mem.hpp (C++) | 195 | 43.4 | 34.1 | -9.3 | ankerl forward-declared (Zancle `AnkerlUnorderedDenseFwd.hpp`) |
| sys.h (C++, like game world.cpp) | 1302 | 32.8 | 27.5 | -5.4 | no `<time.h>` (time_t from q_defs.h's `<sys/types.h>`) |
| mathlib.h (C++, like world.cpp) | 1232 | 31.3 | 30.6 | -0.6 | no `<math.h>` (noise: it shares the CRT base with q_defs.h) |
| sys.h + mathlib.h (C, like cl_main.c) | ~1300 | 33.7 | 27.5 | -6.3 | both |
| game/game_rt.h (a game TU's base) | 95 | 58.7 | 49.0 | -9.7 | sys.h, mathlib.h, q_gl-free already |

Left: gl_texmgr_fwd.h (no longer worth it), the glm-bound splits (vr_hands / vr_backend / vr_ragdoll / box3d: glm
worker), q_defs.h's CRT base. archive/ROUND26.md "includes13" has the checks.

## includes14: no C runtime base in 750 of 1409 TUs (branch agent/includes14, 2026-12-01)

q_defs.h no longer held stdio/stdlib/string/ctype/time (includes-6 moved them to q_stdinc.h); what it still brought on
clang-cl was the runtime's base: clang's `<stdint.h>` / `<limits.h>` / `<float.h>` #include_next the UCRT's, which bring
vcruntime.h, sal.h and corecrt.h (~6 ms of its ~17). Removing it from q_defs.h alone made 8 TUs runtime-free: the next
providers were GLM's `<assert.h>` (setup.hpp: 1006 TUs) and q_filefwd.h's `<sys/types.h>` (889), so all three went:

- `Quake/q_cbase.h` (new): the stdint types, the integer limits and the float limits from compiler builtins on clang-cl
  (the same text as clang's limits.h / float.h; the typedefs name the same types as the UCRT's); stddef.h / stdarg.h are
  clang's own. A file that includes a real header after it gets the same definitions (the runtime's redefinitions sit in
  system headers; `SIZE_MAX` guarded, the UCRT's limits.h has it too). Android and other compilers: the real headers.
- `q_filefwd.h`: on clang-cl FILE (`struct _iobuf`) and time_t (64-bit) without `<sys/types.h>`.
- GLM fork: its `assert()` calls are `GLM_QVR_ASSERT()`, and setup.hpp includes `<assert.h>` only without NDEBUG.
- Census (`/showIncludes`, every compile_commands TU, the first vcruntime.h / corecrt.h): runtime-free 8 -> 750
  (game 0 -> 719 of 723, VR 4 -> 25, engine C 4 -> 6). What brings it now: Zancle's `<initializer_list>` (394 VR TUs:
  MSVC's layout, deliberate), stdio.h 56, stdlib.h 48, q_stdinc.h 46, box3d 13, string.h 11, imgui's float.h 9.

No PCH, interleaved A/B (base origin/next 599be2c0c), medians of 11, a busy machine:

| header | base ms | new ms | change |
|---|---|---|---|
| q_defs.h (C, like cl_main.c) | 16.6 | 10.7 | -5.8 |
| q_defs.h (C++, like world.cpp) | 17.9 | 12.0 | -5.9 |
| q_filefwd.h (C++) | 9.5 | 5.2 | -4.3 |
| sys.h (C++) | 19.1 | 12.3 | -6.8 |
| glm/vec3.hpp (C++) | 19.0 | 14.7 | -4.3 |
| game/game_rt.h (a game TU's base) | 37.2 | 29.9 | -7.3 |
| vr_api.h (C++, like vr_move.cpp) | 22.5 | 16.4 | -6.1 |
| quakedef.h (C; still reaches the runtime via q_stdinc.h) | 35.4 | 32.5 | -2.9 |
| whole TU game/world.cpp | 103.4 | 98.2 | -5.2 |
| whole TU vr/vr_move.cpp | 82.4 | 74.8 | -7.6 |
| whole TU gl_warp.c | 17.8 | 11.1 | -6.6 |

| full rebuild (cba_report.ps1, Release, PCH) | wall | compile CPU-s | frontend | backend |
|---|---|---|---|---|
| before (origin/next 599be2c0c) | 145 s | 670 | 231 | 413 |
| after includes14 | 171 s | 600 | 208 | 368 |

- Load noise again (the backend fell 11% with no codegen change; wall rose). Per header (CBA, same runs): game_rt.h
  43.4 s (x705, 61 ms) -> 36.0 s (51 ms), glm/vec3.hpp 18.2 s (x713, 25 ms) -> 13.5 s (18 ms); ucrt/stdio.h 15.4 ->
  18.9 s (x1017: where it is now the first runtime header it pays the base). Expected: ~5 CPU-s a full no-PCH build
  (750 TUs x ~6.5 ms).
- Next: q_stdinc.h's 46 C files and the VR files' stdio/stdlib (only where they reach nothing else); Zancle's
  initializer_list on Windows (a declaration with MSVC's two-pointer layout, if it never meets the STL's own in a TU).

## unityfix: the game unity groups back from 701 to 91 (branch agent/unityfix, 2026-12-01)

His words (2026-12-01; his Release build printed `game_unity: 720 files in 701 groups`): "can you see if it can be
optimized?"

- **Cause:** qcidiom8 put `namespace bi = game::bi;` in the file-local namespace of every game file (701 of 720).
  local_names() (bs3game) read it as a file-local definition, so pack() started a new group at every member: one
  member a group, the unity build gone. It only showed as a slower build; nothing failed. The qcidiom12-14 batches
  were not the cause.
- **Fix (game_unity.py):** an alias (`namespace X = Y;`, `using T = U;`) is recorded as `name=target`, and
  `clashes()` lets two members alias one name to the same target (C++ allows redeclaring an alias as what it already
  denotes); a different target, or an alias against another definition, still splits. **91 groups** (720 files, 3 on
  their own), as bs3game had (94 game TUs). The names still splitting are real clashes (`check` x7, `Step`, `finish`...
  in tests).
- **Guard:** `game_unity.py --check` (qvr_checks `game_unity`, in `all`, fatal; ~1.6 s on its thread): the groups at
  QvrGameUnity=8 over Quake/game/**/*.cpp must average 4 files or more; a failure names the names splitting them.
  Today 7.9.
- **Timings** (his VS path: Release no-LTO, PCH, no cache, `-m`; scratch/unityfix_bench.py; wall, two runs each, a
  shared machine):

| case | before (701 groups) | after (91 groups) |
|---|---|---|
| full `-t:Rebuild` | 69.9 / 52.3 s | **46.1 / 43.7 s** |
| one game .cpp edit (combat.cpp + a constant), build | 7.8 / 7.8 s | 7.7 / 7.8 s |

  The single-file edit is MSBuild and the link either way (combat.cpp's group, 8 files, compiles in ~3 s alongside).
  Checked: the 5 game_idiom_hash.sh scenes identical to qcidiom14's (idiom_hash_m2), saveload 30/0.
- **Where a full build goes now** (cba_report.ps1, `build/cba/2026-12-01_121232`: wall 52 s, 708 compile CPU-s, 1040
  TUs): engine-vr 414 CPU-s (603 TUs; backend 264), game 245 (94 TUs; backend 201), engine-c 21, the libraries ~30.
  Longest TUs: vr_menu (1.8 s parse + 5.1 s codegen), vr_flatsight 4.8 s codegen, the AD groups (gu_ad_hipspawn 4.1,
  gu_ad_traps 3.9, gu_ad_client_ghook 3.7 s). Headers: ucrt/stdio.h 8.6 s (x406), windows.h 7.0 s (x35, 198 ms),
  stdlib.h 5.9 s (x385), game_rt.h 5.2 s (x95), vr_box3d_internal.hpp 5.0 s (x27, 184 ms), q_windows.h 4.7 s (x22),
  vr_menu_internal.hpp 3.8 s (x8, 471 ms). Notes only: nothing else changed here.

## Building with CMake on Windows (branch agent/cmakeninja, 2026-12-01)

The whole Windows x64 game builds with CMake + Ninja + Visual Studio's own clang-cl, MSBuild not involved: the same
compiler and settings as the Visual Studio projects, the same unity groups, the same files.

```
cmake --preset release            # configure: build/win-release (debug: build/win-debug; release-lto: ThinLTO)
cmake --build --preset release    # ironwail.exe, qvr_dlss.dll, qvr_doom.dll and the run-time DLLs there
```

No developer prompt is needed: `Windows/cmake/clangcl-toolchain.cmake` finds clang-cl, lld-link, llvm-rc and llvm-lib
in Visual Studio's `VC/Tools/Llvm/x64/bin` (VSINSTALLDIR, else vswhere; QVR_LLVM_DIR overrides) and Ninja beside
Visual Studio's CMake; clang-cl finds the C++ library and the Windows SDK itself. Any CMake 3.21+ works (VS2026's is
`Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe`, 4.3). In Visual Studio: File > Open > Folder on the
repository root; it reads CMakePresets.json (release, debug, release-lto), builds with the same Ninja, and debugs
ironwail.exe with its .pdb (/Z7 objects, lld-link's /DEBUG, ironwail.natvis linked in). Give the debug target the
game's arguments in its launch settings (Debug and Launch Settings for ironwail.exe: `args`, `currentDir`).

What the CMake build does as the projects do (CMakeLists.txt, Quake/vr/vr.cmake, the QVR_WINCLANG parts):
- Release: `/O2 /Oi /Gy /GF /GS- /Ob3 /Gw`, /MT (Debug /MTd; /MD until 2026-12-20), /Z7, `/DEBUG /OPT:REF /OPT:ICF`; the engine's files /W3 /WX, C17,
  ironwail.vcxproj's defines; quakedef.h's PCH for the engine's C files (not miniz, strlcat, strlcpy) and vr_pch.hpp's
  for the VR files; the menu files /Ob1 /clang:-O1; ImGui /clang:-O1 /Ob1 with no warnings; Box3D, Zancle, mimalloc,
  Recast, Opus, RNNoise, stb_vorbis as their projects. `QVR_LTO=ON` (preset release-lto): ThinLTO with its cache.
- The game code: Misc/quakevr/game_unity.py's groups, 8 files a group (QVR_GAME_UNITY, 0 for one file a compile), the
  tests' groups unoptimised (QVR_GAME_TESTS_O0), C++23, no FMA contraction, line tables only. The groups are written at
  configure and again before a build that changed a game file (Quake/vr/qvr_game_unity.cmake); a change in the set of
  groups stops that build once ("QVR-GAMEUNITY: ... build again") and the next configures anew. Checked: the 91 groups
  are the MSBuild build's, member for member.
- qvr_buildver.h: the very header quakevr.props writes (QVR_BUILD_VERSION, QVR_BUILD_INFO with " no-LTO",
  QVR_BUILD_LTO; QVR_STABLE_DATE=1 in the environment: "dev" for the date, as build.sh's /p:QvrStableDate=1).
- qvr_dlss.dll (always optimised, /MT; Misc/quakevr/dlss_module_check.py after each link) and qvr_doom.dll
  (C, /MT, warnings off, qvr_doom_force.h; mus2mid.c left out as in its project).
- The run-time DLLs (codecs, SDL2, Steam Audio, OpenXR's loader) copied beside the exe when it links.

(Retired with the projects by agent/msbuildout, below.) The sync check: Misc/quakevr/build_sync_check.py compared what each build compiled, per binary (ironwail.exe with its
static libraries, qvr_dlss.dll, qvr_doom.dll), the projects' items (less those excluded from x64 Release and the
Tracy-only ones) against the list a configure writes (build/win-*/qvr_sources.txt). Every Windows configure runs it
and stops on a difference (QVR_SYNC_CHECK=OFF to go on); `--selftest` checks the checker (5 cases).

### Command line (no Visual Studio): qvr.ps1 (branch agent/qvrps1, 2026-12-01)

`qvr.ps1` at the repository root builds and runs any preset from a plain PowerShell (5.1 or 7; no developer prompt, no
admin): Visual Studio's CMake and Ninja are found by vswhere, clang-cl by the toolchain file. Once, in `$PROFILE`:
`. C:\OHWorkspace\quakevr-iw\Misc\quakevr\qvr_profile.ps1` (the `qvr` alias with tab completion; `qb`, `qr`, `qbr`).

```
qvr build [config]                          # release unless given (qvr default <config> changes it)
qvr br [config] [-Flat|-VR] [-- game args]  # build, then run if it built (qvr run: run only)
qvr rebuild [config] / qvr clean [config]   # Ninja's clean (stays configured); qvr configure [config] [-Fresh]
qvr configs                                 # the presets, built when, the default
qvr mode flat|vr                            # the default mode for run/br (build/qvr.json; -Flat/-VR for one run)
qvr basedir <Quake folder>                  # else QVR_BASEDIR, else Steam's Quake folder
qvr help                                    # everything (Get-Help .\qvr.ps1 -Detailed)
```

Configurations: release, debug, release-lto, release-tracy (ThinLTO + Tracy: Release-Tracy) and release-tracyfull (Tracy
with call stacks 8 and system tracing, no ThinLTO: Release-TracyFull; vr.cmake QVR_TRACY, QVR_TRACY_CALLSTACK,
QVR_TRACY_SYSTEM_TRACING). A configuration is configured on first use and again when CMakePresets.json or the toolchain
file changed (Ninja itself reconfigures on a CMakeLists or .cmake change); a "QVR-GAMEUNITY" stop is built again once.
Ninja's progress shows on one line, compiler errors in full; the build stops at the first failure with "BUILD FAILED".

A run is Visual Studio's debugger setup (ironwail.vcxproj.user): in the game folder, `-basedir <it> -game quakevr`, plus
`-flatscreenmode` in flat mode; it prints the configuration, mode and command line, streams the console log
(`-condebug` into build/win-<config>/qconsole.log) until the game exits, and ends with its exit code (also the script's).
Arguments after `--` go to the game as they are (`qvr br -Flat -- -window +map e1m1`); `-NoWait` returns at once.
`-Headless` runs as the tests do: hidden window, no error dialog, and the mock headset in VR mode (`+vr_backend mock`).
To debug: run, then Visual Studio's Debug > Attach to Process (or open the folder: BUILD_SPEED.md above).

### Timings (2026-12-01, same tree and machine, back to back, other workers building meanwhile: rough)

| | MSBuild (ironwail.sln Release, plain: no ccache, PCH on) | CMake + Ninja (preset release) |
|---|---|---|
| clean build | 94.6 s | 38.4 s (+ configure 7.4 s) |
| no-op build | 17.0 s first, then 6.9 s, 3.9 s | 0.6-0.8 s |
| one game file touched (ai.cpp: its group) | 12.8 s | 5.9 s |
| one VR file touched (vr_weapons.cpp) | 5.6 s | 3.2 s |
| sccache as CMAKE_<LANG>_COMPILER_LAUNCHER (QVR_PCH=OFF) | - | clean 104 s with an empty cache, 21.3 s from a warm one |

Both compile the same 1,040-odd objects; the difference is MSBuild's own work (project evaluation, the file tracker,
the targets around the compile, the libraries' projects) and its batching: Ninja keeps every core busy from the first
file to the last. The debug preset builds too (25 s clean); its exe was not run (a debug C runtime can pop up a dialog).
With a compiler launcher no target-level PCH is used (sccache cannot cache /Yu): configure with -DQVR_PCH=OFF.

### Not ported (yet)

- make_release.ps1 (unchanged): it would need `cmake --preset release-lto -DQVR_RELEASE=ON -DQVR_NO_TESTS=ON` (the
  /p:QvrReleaseVersion equivalents; the VERSION check is the script's), the exe and .pdb from build/win-release-lto, the
  header check on build/win-release-lto/qvr_gen/qvr_buildver.h, warnings counted as clang's "warning:" in the Ninja log,
  qvr_checks built by MSBuild or ported to CMake, and package-quakevr.ps1 reading the exe folder it is given.
- qvr_checks (Tools/qvr_checks: its own vcxproj, run by build.sh), and the kit (build.sh, run.ps1's exe path). (The
  Tracy configurations are presets since agent/qvrps1: release-tracy, release-tracyfull.)

### Retire the .vcxproj?

Yes, after one round of the two side by side: Ninja is 2-2.5x faster on every measured case, the no-op build is
instant, the file lists are wildcards again (no gen_vcxproj_items.py, no QvrItemsCheck, no 3,300-line props), and
Visual Studio opens the folder with the same debugger. Before the projects go: the kit's build.sh and run.ps1 on
build/win-release, make_release.ps1 and the Tracy builds on CMake (above), and his F5 habits checked in Open Folder for a
few days. Until then the sync check keeps the two from drifting.

## MSBuild retired: every Windows tool on CMake + Ninja (branch agent/msbuildout, 2026-12-01)

His ask (2026-12-01): "Port the release script, Tracy and checks to CMake + Ninja. Let's try to remove dependency on
MSBuild everywhere." Done: the Visual Studio projects (Windows/VisualStudio/*.vcxproj, .filters, .sln, the .props),
gen_vcxproj_items.py, build_sync_check.py (and vr.cmake's sync check), Tools/qvr_checks' and fakexr's projects are
gone. **Visual Studio 2026 opens the CMake folder directly** (File > Open > Folder on the repository root: the presets
in its toolbar, Ninja builds, the same debugger with ironwail.natvis, now Windows/ironwail.natvis); `qvr.ps1` does the
same from a plain PowerShell. His local `*.vcxproj.user` files and old `Windows/VisualStudio/Build-*` folders stay where
they are (still git-ignored).

One helper knows every build folder: **Misc/quakevr/qvr_paths.py** (`bindir|exe [preset]`, `cmake`, `build [preset]
[-D VAR=VALUE] [--clean-first]`, `checks [--build]`, `presets`; also a module). The presets' folders are
build/win-<preset>.

| Tool | Now |
|---|---|
| Release (Misc/release/make_release.ps1) | `qvr_paths.py build release-dist`: the new preset **release-dist** = release-lto + `QVR_RELEASE` + `QVR_NO_TESTS` (the old ReleaseLTO + /p:QvrReleaseVersion); the exe, .pdb and qvr_gen/qvr_buildver.h from build/win-release-dist; VERSION must equal -Version (the old project's check); warnings counted as clang's "warning:" |
| Package (Windows/package-quakevr.ps1) | default bin build/win-release-dist (-WithTests: release-lto); -Build builds that preset. The file list is the MSBuild package's, line for line (4549 paths): CMake now copies Quake/ironwail.pak beside the exe as the project did |
| Tracy (Misc/quakevr/build_tracy.ps1, TRACY.md) | the presets release-tracy / release-tracyfull; -CallstackDepth / -SystemTracing become QVR_TRACY_CALLSTACK / QVR_TRACY_SYSTEM_TRACING |
| qvr_checks | Tools/qvr_checks/CMakeLists.txt, its own small project (same flags: C++23, /O2, /W4, static CRT) into build/qvr_checks/qvr_checks.exe as before: `qvr_paths.py checks --build` |
| compile_commands.json (compile_db.py, make_compile_commands.py, game_types_strict.py, include_check.py) | CMake's own export: the preset **compdb** (configure only: QVR_GAME_UNITY=0, QVR_PCH=OFF), /WX dropped; every preset exports its own too |
| game_unity.py | items relative to the repository root (vr.cmake runs it there), not Windows/VisualStudio: the same 91 groups |
| ccache | `-DQVR_CCACHE=<ccache.exe>` (CMake's compiler launcher, /Brepro and the tree-independent debug info the cache props set); with QVR_PCH=OFF |
| Build profiling (cba_report.ps1, profile_build.sh, cpu_sum.py, unity_bench.py) | the preset's settings in a folder of their own (build/cba/obj-<preset>, build/prof, build/ub-*), cpu_sum.py reads CMakeFiles/<target>.dir |
| check_nopch.sh, fakexr/build.sh (fakexr/CMakeLists.txt) | CMake + Ninja on Windows too |
| Exe paths (mp_test.py, mp_local.ps1, trenchbroom/install.ps1, qvrprof.sh, package_dlss_test.sh, check_shadow_casters.py) | build/win-release (and build/win-release-lto where they preferred ReleaseLTO) |

The kit (build.sh, run.ps1/run.sh, eval, HANDOFF/README) is shared with the live ship pipeline and is switched by the
coordinator after this lands (scratch/msbuildout_kit.md in the branch's worktree has each replacement). Left on
purpose: the installer's .NET build (Installer/*.sln, Directory.Build.props: the .NET SDK's own MSBuild, not the C++
projects), and the history above (timings and notes that name the old projects).

### clangd and compile_commands.json (agent/msbuildout, his ask 2026-12-01: "clangd errors in VSCode")

Every Windows preset exports `compile_commands.json` into its own folder (CMAKE_EXPORT_COMPILE_COMMANDS, set on release
and inherited). The one clangd reads is a copy at the **repository root** (git-ignored; clangd finds it for every file
under the root, no `--compile-commands-dir` needed; his .vscode/settings.json has no clangd arguments that would point
elsewhere). It comes from the preset **compdb** (configure only: QVR_GAME_UNITY=0, QVR_PCH=OFF), so every real source
has its own entry: each Quake/game/*.cpp (not only the unity groups' gu_*.cpp), the engine's C files and the VR files
without a precompiled header to load (clangd can't use clang-cl's .pch); /WX is dropped. Headers get their command from
the nearest source (clangd's own interpolation). Written by `Misc/quakevr/compile_db.py` (only what changed is
reconfigured; the build's qvr_buildver.h generated, nothing compiled), and by qvr.ps1: `qvr compdb [config]` (a config:
that preset's own export instead), and after every `qvr configure`, `qvr build` and `qvr rebuild` (QVR_COMPDB=0: not
those). A new source file joins at the next refresh (the preset's globs are CONFIGURE_DEPENDS).

Check (VS 2026's clangd 22, `clangd --check-locations=false --check=<file>` from the root; errors as clangd counts them):

| file | no database (before) | root database (after) |
|---|---|---|
| Quake/vr/vr_hands.cpp | 21 | 0 |
| Quake/sv_phys.c | 0 (warnings only) | 0 |
| Quake/game/combat.cpp (a unity member) | 21 | 0 |
| Quake/vr/vr_hands.hpp | 21 | 0 |

(Without `--check-locations=false`, clangd's per-token self-test also counts its own SwapBinaryOperands tweak failures
as "errors" (732 on combat.cpp): not diagnostics, and not something an editor shows.)

### DLSS runtime beside the CMake exe (agent/msbuildout, his ask 2026-12-01: "qvr run: the DLSS dlls are not found")

The projects never copied NVIDIA's DLLs: they had been put in Build-ironwail/bin/x64/Release by hand. CMakeLists.txt now
copies the DLSS SDK's x64 release DLLs (nvngx_dlss.dll, nvngx_dlssd.dll, nvngx_dlssg.dll) beside the exe after every
link of every Windows preset, when the SDK is on the machine (QVR_DLSS_SDK: cache or environment; else
C:/OHWorkspace/tools/DLSS, the 310.9.16 tag). Packages still leave every nvngx_* out (package-quakevr.ps1's $dlssNever:
Setup's optional "NVIDIA DLSS" component downloads it), as before. nvngx_dlssnr.dll and nvngx.dll_dlssnr.dll in his old
MSBuild folder came with the third-party DLSS/ReShade mod files there (RenoDX DLSS5, GITC-Uplift "DLSS Neural
Rendering"): nothing of Quake VR loads them, so they are not copied. The rest of that folder's extras (ReShade.ini,
dxgi.dllx, *.addon64, reshade-shaders) are that mod's too; the only Quake VR file the CMake folder lacked was ironwail.pak
(copied since msbuildout).

## Unity builds for the whole engine (branch agent/unityall, 2026-12-02)

His words (2026-12-02): "I've noticed that builds with qvr tool don't seem to use unity builds, CMake has built-in
support for that though". Until now only the game code (Quake/game) was unity-built, by our own game_unity.py; the VR
module (Quake/vr/*.cpp, ~540 files), Ironwail's C files (Quake/*.c) and Zancle compiled one file a translation unit.

**What landed (on by default, every preset but compdb):**
- **CMake's own unity build** (`UNITY_BUILD`, `UNITY_BUILD_MODE GROUP`, `UNITY_BUILD_RELOCATABLE`) on the `ironwail`
  target for the VR module's .cpp files and Ironwail's .c files (C and C++ in separate unity files, as CMake does), and
  `BATCH` mode (16 a batch) for Zancle's library. Options: `-DQVR_UNITY=OFF` (one file a compile) and
  `-DQVR_UNITY_BATCH=N` (default 8: groups of about N files' compile weight, at most 2N files). The compdb preset sets
  `QVR_UNITY=OFF`, so clangd/clang-tidy still get one entry per file (checked: 1679 entries, no unity file).
- **Why GROUP mode, not BATCH:** BATCH joins any N neighbours, and in one translation unit a file sees what the files
  before it left behind. On this code that fails at once: 518 of the 546 VR files have an anonymous namespace, the same
  helper names recur (`State` in 20+ files, the tests' `test_f`/`info_f`/`check`, `scratch`), 125 files say
  `using namespace qvr;` at file scope, a few include `<windows.h>` (its `near`/`far` macros) and some
  `#define WIN32_LEAN_AND_MEAN`-style configuration before an include. Renaming that across hundreds of files would
  conflict with every other branch, so the groups are chosen instead: `Misc/quakevr/engine_unity.py` scans the files
  (cached by time and size) and gives each one its `UNITY_GROUP`. A file joins the oldest of the last 16 open groups it
  fits without a conflict:
  - an internal name (anonymous namespace, file-scope `static`) another member defines too, or an internal function
    it calls unqualified (overload resolution could quietly pick the other file's);
  - a member's leftover macro it mentions; a type/alias/variable both define in one named namespace;
  - a using-directive of the group's (its own or from a VR header it includes: 7 `*_internal.hpp` have one) that it
    doesn't have itself, and top-level names of the members it mentions while it has a using-directive;
  - a namespace only .cpp files open (vr_audiotest.cpp's `qvr::audio::testkit`) whose name it uses.
  A file whose own names a VR header declares in a namespace it uses (vr_rangerhead.cpp's `Pose` against `qvr::Pose`;
  an index of the VR headers' declarations) starts a group, so no earlier member's includes come before it. A file
  that configures a header (a macro left defined before an include that reads it), includes a header inside a
  namespace, or has `#pragma init_seg` compiles alone; one that includes `<windows.h>` (q_windows.h, q_winsock.h), X11 or GLX
  (Linux: X.h's `Success`) closes its group. Today: 587 of 619 files in 175 groups (the C++ 526 in 167, ~3.1 a group; Ironwail's C 61 in 8), 32 alone; the
  menu, game, allocator and vr_qccpp files keep their own options and compile alone as before.
- **Kept current on every build:** like the game's groups, a build that changed an engine source reruns the script
  first (`Quake/vr/qvr_engine_unity.cmake`; ~0.1 s when nothing changed, ~0.6 s after an edit: one file rescanned).
  When an edit changes the groups (a new clash, a file added), that build stops once with
  `QVR-GAMEUNITY: the engine's unity groups changed ... build again` (the marker build.sh and qvr.ps1 already retry
  on) and the next configures anew. Weights are kept in half-octave steps, so an ordinary edit doesn't move a
  boundary.
- **Check:** `qvr_checks engine_unity` (`engine_unity.py --check`, in `all`): the groups at N=8 must average 2.5 files
  or more; a failure names the names cutting them (e.g. a using-directive or helper name every file gains).
- **Game code: stays on game_unity.py.** Its files all define the same file-local namespaces (`g`, `fld`, `qb`,
  `fnum`, `qstr`) that the unity files rename per member with macros, and it hoists includes; CMake's unity files can't
  do either (only `UNITY_BUILD_CODE_BEFORE/AFTER_INCLUDE`, the same text for every member), so moving the game onto
  CMake's support would mean renaming those namespaces in 720 files for no gain.
- **ccache across trees:** `UNITY_BUILD_RELOCATABLE` makes the unity files include `"Quake/vr/x.cpp"` (relative), so
  two worktrees' unity files are the same text and share the cache.
- If a clash the script misses ever breaks a unity file (an "ambiguous" or "redefinition" error in
  `CMakeFiles/ironwail.dir/Unity/unity_qvr_cxx_*.cxx`): rename the file-local name, or teach engine_unity.py the case
  (its header lists the rules); `-DQVR_UNITY=OFF` builds per file meanwhile. Found and taught while landing this:
  `scratch`, `Mode` (a file-scope using-declaration), `Kind`/`edictAt` (header using-directives), `bench`/`testkit`
  (namespace names), `replayRows` (a variable without const/static), `near`/`far` (windows.h).

**Timings** (scratch/ua_bench.py: two build folders of the same commit, preset release with `-B`, interleaved, Ninja
-j 24, a shared machine; best of 3 (median); "TUs" the compiles Ninja ran; edits append a new constant, so ccache misses):

| case | ccache (kit, no PCH): unity N=8 | N=4 | off (before) | plain (PCH, no cache): unity | off (before) |
|---|---|---|---|---|---|
| clean, cache cold (CCACHE_RECACHE) | **51.3** (61.5), 627 TUs | 54.5 (58.8), 656 | 75.9 (77.7), 1048 | - | - |
| clean, cache warm | **12.3** (12.8) | 13.9 (16.7) | 31.4 (34.1) | - | - |
| clean (plain) | - | - | - | **41.0** (43.6), 632 TUs | 48.3 (54.8), 1050 |
| no-op | 0.5 | 0.5 | 0.5 | 0.5 | 0.5 |
| one VR .cpp (vr_weapons.cpp) | 2.8 (2.9) | 2.8 (2.9) | 2.6 (2.8) | 2.8 (2.9) | 2.6 (7.4*) |
| one game .cpp (combat.cpp) | 5.1 (5.2) | 4.9 (5.3) | 5.1 (5.4) | - | - |
| wide VR header (vr_hands.hpp) | **22.2** (25.1), 150 TUs | 22.1 (24.8), 166 | 29.4 (30.2), 267 | 19.3 (23.0), 149 | **17.2** (20.1), 266 |

(*: that run reconfigured once, engine_unity.py had been edited meanwhile. Plain columns: best of 2.)

- **Defaults from the numbers:** unity on. Under ccache (the kit's path) a clean build is ~1/3 faster cold and ~2.5x
  faster warm (627 instead of 1048 TUs: ccache's per-file cost and the header parsing both shrink), a wide header edit
  ~25% faster (150 group compiles instead of 267 files, each parsing the headers once), a no-op and a game edit the
  same, and a one-VR-file edit within noise (its group of ~3 files compiles, plus the 0.6 s rescan). Without the cache
  and with the precompiled header (a plain `cmake --build`), a clean build is ~15% faster and a wide header edit
  ~2 s slower (the PCH already makes each file's parse cheap, and a group recompiles its members that don't include
  the header too). N=4 measured no better than 8 (the clashes, not N, set most group sizes): 8 stays.
- **Debug:** on too (the debug preset inherits release's defaults). Unoptimised compiles are mostly parsing, which is
  what unity saves; breakpoints and stepping work by the original file and line. `-DQVR_UNITY=OFF` if a debugging
  session prefers one file a TU.
- Correctness: the 5 seeded state-hash scenes (game_idiom_hash.sh) give the same hashes with unity on and off.

## The fresh compile-time baseline, the _CL_ trap, and what is left (2026-12-09, agent/cleanup4)

The first full-tree ClangBuildAnalyzer data after unity and the source switch (preset release, clean, -ftime-trace
granularity 500, PCH on, no ccache, a shared machine; two runs agreeing -- a scratch script 34.9 s, the fixed
cba_report.ps1 35.9 s): wall 34.9-35.9 s, compile CPU 895 s (frontend 218 / backend 664), 649 TUs. By part:
engine-c 468.4 (202 TU), game 313.1 (110), engine-vr 72.3 (86), opus 13.2 (137), doom 9.4 (83), the rest ~19 -- the
libraries total ~41 CPU-s, off the critical path (the opus-split deprioritisation holds; library unity is not worth
it). The backend is now 3x the frontend: what is left is /O2 codegen, not parsing. Top headers: ucrt/stdio.h 10.2 s
x384, um/windows.h 10.2 x34, q_windows.h 7.7 x22, game_rt.h 6.4 x111, ucrt/stdlib.h 5.9 x354, q_stdinc.h 4.4 x70,
ucrt/string.h 4.3 x403, vr_menu_internal.hpp 3.7 x8, intrin.h 3.7 x12, glm vec3.hpp 3.2 x119. The 2026-11-22 table
above is superseded: windows.h is behind vr_platform.h (34 direct, all genuine Win32), and the tunables area split
landed (59 headers, 264 users, 2 umbrella includers -- the "next" list's item 1, merged after that note). Full
numbers: scratch/inc_prof/reports/2026-12-09_032327_overnight02/report.md; the summary and the prep reports (Family
D's two-stage plan, the QC-compat inventory, the normalmap mode-2 scoping): docs/vr-port/archive/OVERNIGHT_REPORT_2026-12-09.md.

**_CL_ is broken under ninja with VS2026's clang-cl** (reproduced from PowerShell and from bash): a build that
exports `_CL_="/clang:-ftime-trace ..."` has clang-cl read the variable and take its tokens for input files ("no
such file or directory: '/clang:-ftime-trace'"), while a direct clang-cl call with the same environment applies them
(the trace JSONs appear). cba_report.ps1 and profile_build.sh now pass the flags inline through
-DCMAKE_CXX_FLAGS/-DCMAKE_C_FLAGS (the defines repeated are CMake's MSVC-like defaults, the cache's values) instead;
cba_report.ps1's PS 5.1 trap too (Stop + `*>` made cmake's deprecation warning fatal mid-configure) is fixed, and
the script verified end-to-end (exit 0, 35.9 s). The root cause inside clang-cl's env parsing is unknown.
