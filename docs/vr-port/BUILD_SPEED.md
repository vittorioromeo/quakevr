# Build speed

How the Windows build works, what keeps it fast, and how to measure and debug it. A current guide for anyone who builds
the engine or changes the build; the compiler flags and the tool scripts are in [BUILDING.md](../BUILDING.md), Linux in
[LINUX.md](LINUX.md), Android in [ANDROID_RELEASE.md](ANDROID_RELEASE.md).

**To go fast:** make a set of related edits, then build once; go on working while it builds. One build with
`build.sh <tree>` and a smoke run is enough before the change's own tests. `--lto` is for timings, which run overnight, and
for releases.

Every measurement round behind it (2026-11-22 to 2026-12-09: tables, what was tried, the author's words) is in
[archive/BUILD_SPEED_LOG.md](archive/BUILD_SPEED_LOG.md). Code comments that cite a round by its task name (buildtu,
bs3game, includes-3, zanclelib...) mean a section there; the table at the end lists them.

**Rough costs** (32 threads, a shared machine, 2026-12-02 and 12-09): a clean build 35-50 s without a cache, 12 s from a
warm ccache; nothing to do 0.5 s; one VR file 3 s; one game file 5 s; `vr_hands.hpp`, included nearly everywhere, 20 s.
Most of the compile CPU is code generation (664 of 895 CPU-s in the 12-09 profile), not parsing.

## Building with CMake on Windows

CMake + Ninja + Visual Studio's own clang-cl and lld-link. This is the only build system on Windows: the Visual Studio
projects were removed on 2026-12-01.

```
cmake --preset release            # configure: build/win-release
cmake --build --preset release    # ironwail.exe, qvr_dlss.dll, qvr_doom.dll and the run-time DLLs there
```

- **No developer prompt is needed.** `Windows/cmake/clangcl-toolchain.cmake` finds clang-cl, lld-link, llvm-rc and
  llvm-lib in Visual Studio's `VC/Tools/Llvm/x64/bin` (`VSINSTALLDIR`, else vswhere; `QVR_LLVM_DIR` overrides) and Ninja
  beside Visual Studio's CMake. Any CMake from 3.21 on works.
- **In Visual Studio:** File > Open > Folder on the repository root. It reads `CMakePresets.json`, builds with the same
  Ninja and debugs `ironwail.exe` with its `.pdb`. Give the game's arguments in the launch settings (`args`,
  `currentDir`).
- **Presets** (each has its own folder, `build/win-<preset>`, so switching recompiles nothing; their descriptions are
  in `CMakePresets.json`):

| Preset | For |
|---|---|
| `release` | Everyday development, no ThinLTO |
| `debug` | Unoptimised, asserts on (its debug C runtime can open an assert dialog) |
| `release-lto` | ThinLTO: timings |
| `release-dist` | What a release ships: `release-lto` with `QVR_RELEASE` and `QVR_NO_TESTS` |
| `release-check`, `release-check-tests` | Compile checks of a release's code, one game file a compile, without and with the tests |
| `release-tracy`, `release-tracyfull` | The Tracy profiler ([TRACY.md](TRACY.md)) |
| `dedicated` | The dedicated server ([DEDICATED.md](DEDICATED.md)) |
| `compdb` | Configure only: `compile_commands.json` for clangd and the clang tools |

- **Scripts** ask `Misc/quakevr/qvr_paths.py` for a build folder, an exe or CMake (`bindir|exe [preset]`, `cmake`,
  `build [preset]`, `checks [--build]`, `presets`) instead of spelling the path.
- **Run-time files** are copied beside the exe after each link: the codecs, SDL2, Steam Audio, the OpenXR loader,
  `Quake/ironwail.pak`, and NVIDIA's DLSS DLLs when the SDK is on the machine (`QVR_DLSS_SDK`, else
  `C:/OHWorkspace/tools/DLSS`). Packages leave every `nvngx_*` file out.
- **The kit's `build.sh <tree> [--lto|--debug]`** (the agents' and the ship's build) runs the same presets with ccache,
  the source checks (`qvr_checks all`) beside the compile, and a shared CPU pool (`QVR_NO_POOL=1`: every core).

### qvr.ps1

`qvr.ps1` at the repository root builds and runs any preset from a plain PowerShell. Once, in `$PROFILE`:
`. C:\OHWorkspace\quakevr-iw\Misc\quakevr\qvr_profile.ps1` (the `qvr` alias with tab completion; `qb`, `qr`, `qbr`).

```
qvr build [config]                          # release unless given (qvr default <config> changes it)
qvr br [config] [-Flat|-VR] [-- game args]  # build, then run if it built (qvr run: run only)
qvr rebuild [config] / qvr clean [config]   # Ninja's clean (stays configured); qvr configure [config] [-Fresh]
qvr configs                                 # the presets, built when, the default
qvr mode flat|vr                            # the default mode for run/br (-Flat/-VR for one run)
qvr basedir <Quake folder>                  # else QVR_BASEDIR, else Steam's Quake folder
qvr help                                    # everything, with compdb, format and tidy
```

A run streams the console log until the game exits and returns the game's exit code; `-NoWait` returns at once,
`-Headless` runs as the tests do (hidden window, no error dialog, the mock headset in VR mode). Arguments after `--` go
to the game. To debug, attach Visual Studio to the process, or open the folder as above.

### clangd and compile_commands.json

clangd reads a `compile_commands.json` at the repository root (git-ignored). `Misc/quakevr/compile_db.py` writes it from
the preset `compdb` (no unity groups, no precompiled header, so every source has its own entry); `qvr compdb` does the
same, and every `qvr configure`, `build` and `rebuild` refreshes it (`QVR_COMPDB=0`: not those). To check a file:
`clangd --check-locations=false --check=<file>` from the root.

## Unity builds for the whole engine

On by default in every preset but `compdb`: a clean build is about 1.5x faster from a cold cache and 2.5x from a warm
one, and one edited VR file costs the same.

- **How:** CMake's own unity build in `GROUP` mode for the VR module's `.cpp` files and Ironwail's `.c` files
  (`UNITY_BUILD_RELOCATABLE`, so two worktrees' unity files share the cache), `BATCH` mode for Zancle. Options:
  `-DQVR_UNITY=OFF` (one file a compile, for a debugging session or a puzzling error) and `-DQVR_UNITY_BATCH=N`
  (default 8: about N files' compile weight a group, at most 2N files; 4 measured no better).
- **Why the groups are chosen:** in one translation unit a file sees what the files before it left behind, and the VR
  files share many file-local names (`State`, `test_f`, `check`, `using namespace qvr;`). `Misc/quakevr/engine_unity.py`
  scans the files and never groups two that clash: internal names, leftover macros, using-directives, namespaces only
  `.cpp` files open. A file that configures a header, or includes one inside a namespace, compiles alone; one that
  includes `<windows.h>` closes its group. The script's header lists the rules.
- **Kept current:** a build that changed an engine source works the groups out again first. When they change, that
  build stops once with `QVR-GAMEUNITY: ... build again` (`build.sh` and `qvr.ps1` retry by themselves).
- **A clash the script misses** shows as "ambiguous" or "redefinition" in `CMakeFiles/*/Unity/unity_qvr_cxx_*.cxx`:
  rename the file-local name, or teach the script the case.
- **The check** `qvr_checks engine_unity` fails when the groups average under 2.5 files, and names what splits them.

## Unity groups for the game code

`Quake/game/` (769 files, 108 groups on 2026-12-22) has its own groups, on Windows only: `-DQVR_GAME_UNITY=N`, default
8, 0 for one file a compile (the default elsewhere). `Misc/quakevr/game_unity.py` writes
`build/win-<preset>/gameunity/gu_<member>.cpp`. CMake's unity build can't do this part: every game file defines the same
file-local namespaces (`g`, `fld`, `qb`, `fnum`, `qstr`), which the script renames per member with macros.

- Groups are consecutive files balanced by **compile weight** (9 x functions + 2 x statements), at most 2N files. Eight
  files at a time left one group of 3,114 small functions that took 9 s alone.
- **Tests group among themselves and compile unoptimised** (`QVR_GAME_TESTS_O0`; 50 -> 15 CPU-s). Release builds have
  none.
- A member's other includes are hoisted into the unity file, only headers with an include guard and no file-scope
  `static` variable; a file that includes anything else stays alone.
- Unity stays on even with ccache (measured on 2026-12-01): an edit always misses the cache, and an edited game header
  costs 36 group compiles instead of 80. One file a compile wins only for a single game `.cpp`, by a few seconds.

### unityfix

The check `qvr_checks game_unity` (`game_unity.py --check`) fails when the groups average under 4 files. It exists
because one alias added to every file (`namespace bi = game::bi;`) once read as a name clash and quietly split 91 groups
into 701: nothing failed, builds were only slower. An alias to the same target is now allowed in one group. If the check
fails, its message names the clashing names: rename them in the files that define them.

### Line tables only for the game code

Game files compile with `/clang:-gline-tables-only` (the author's choice, for faster compiles). Call stacks,
breakpoints and stepping work; local variables are not in the debugger. To see them, take the flag out of
`Quake/vr/vr.cmake` for the debugging session.

## ccache

The kit's `build.sh` compiles through ccache unless `QVR_CCACHE=0`. One cache serves every worktree
(`F:\ccache\cache`, 40 GB; `QVR_CCACHE_DIR` for another), so the first build after a branch switch is mostly hits.

- CMake's side is `-DQVR_CCACHE=<ccache.exe>` with `-DQVR_PCH=OFF`. The objects are made independent of the tree's path
  (`/Brepro`, compile folder `.`, no command line in the debug records; ccache's `base_dir` is the tree), so a hit from
  another tree is byte-identical to what this one would have compiled.
- **No precompiled header under a cache.** A `.pch` names its headers by absolute path: one served to another tree
  built against the first tree's headers.
- **Header dependencies come from `/showIncludes`,** not CMake's default `.d` file: ccache does not write that file on a
  hit, so an edited header rebuilt nothing.
- Not for the author's own Visual Studio builds: the debugger would find sources relative to the tree.
- Without the precompiled header, a file that uses a header it does not include fails there and not in a plain build.
  `Misc/quakevr/check_nopch.sh` checks that without the kit.

### sccache

Only Android has a switch for it: `QVR_SCCACHE=<sccache.exe> Android/build_native.sh` (off by default; the server's
settings come from `SCCACHE_DIR` and `SCCACHE_BASEDIRS`). On Windows ccache replaced it.

## Includes

Every file includes only what it uses, and headers forward-declare where they can. The rules that came out of the
untangling:

- `quakedef.h` and `vr_engine.hpp` are umbrellas for the precompiled headers. A file includes the engine header it
  needs (`q_limits.h`, `q_items.h`, `host.h`...) or a part of `vr_engine_*.hpp` (render, draw, console, server, sound,
  zone).
- `vr_cvars`, `vr_tunables` and `vr_api` are split by area: include the areas you read. The cvar and tunable areas are
  generated under `<build>/gameviews/vr` by `gen_cvar_areas.py` and `gen_tunable_areas.py`. Use `--check --out`
  with the corresponding cvars or tunables output directory to verify the build products. Source checks reject
  copies that would shadow them.
- The renderer comes through `vk/qvk.h` (Vulkan's own headers only in `vk/` and the few files that hand its objects to other libraries: `vk/vk_native.h`), SDL through the SDL header a file calls or `q_sdl.h`.
- The C library's math and string functions are Zancle macros (`ZA_MATH_SQRTF`, `ZA_STRCMP`); `zancle_builtins.py`
  converts a file.

The tools are in `Misc/quakevr/includes/`, each documented at its top. The usual ones: `include_check.py <files>`
(clang-include-cleaner: what to drop and add; `--edit` applies), `header_cost.py <header>` (what a header costs alone,
the steadiest measure on a busy machine), `header_prune.py` (a header's own unused includes, users repaired),
`syntax_check.py`, and `obj_compare.py <rev>` (compiles before and after: the objects must be identical. Run it after
an include change; it caught `USE_SIMD` silently lost from `gl_rmisc.c`).

### Every changed file compiles alone

The unity groups hide a missing include or `using` line: a neighbour in the group has it. Android compiles every game
file alone and stops on it. `python Misc/quakevr/includes/syntax_check.py --changed` finds it here: each file changed
since the merge base with `origin/next` (`--base REF`: another), and each file whose includes reach a changed one
(`--no-includers`: not those), is compiled alone with its own flags, syntax only; exit 1 when one fails. `--all` does it
for all our own files (about 1,900, one and a half to two minutes). The kit's `build.sh` runs it
with `--no-includers` after a good release compile: enough while you work. The ship (`ship_any.sh`) runs the full
`--changed`, which also finds a changed header that breaks an unchanged file; a merge done by hand runs it before `next`
is pushed. `--all`: after a merge of many branches, before a Quest build. Neither sees the code under `__ANDROID__` or the
link: that is the Android build's, and `release-check`'s at the ship.

### windows.h behind vr_platform.h

`Quake/vr/vr_platform.h` (`qvr::plat`, plain types only) gives libraries, processes, threads, files, crash guards, the
wgl context and the registry without `<windows.h>`; `vr_platform_win.cpp` and `vr_platform_posix.cpp` implement it. Add
to it rather than including `<windows.h>` in a new file. What still includes it is genuinely Win32 (crash and run
logs, Direct3D, DLSS and Reflex, OpenXR, OBS, the network files' Winsock, `sys_sdl_win.c`, `pl_win.c`); to list it:
`git grep -nE 'include [<"](windows|q_windows|q_winsock)\.h'`.

### Zancle builtins

`strchr`, `tanhf`, `isfinite` and the like have Zancle versions written for this project (`ZA_STRCHR`,
`ZA_MATH_TANHF`...). `ZA_ISFINITE_BITS` reads the exponent bits, so it stays right under `-ffinite-math-only`, where
`ZA_ISFINITE` folds to true.

### glmvendor

`Quake/vr/external/glm` is our fork of GLM 1.0.3 without standard library headers (they cost 0.35 s in every file that
used a vector). Its `README.QVR.md` says what changed and how to update; `Misc/quakevr/glm_check/glm_check.sh` proves
the results bit-exact against upstream.

### globsplit

The game's globals are one struct of thousands of members, too slow to parse in every file. Each game file includes a
view instead (`gview/<file>.h`): the globals it names, at their real offsets and types, so `G->name` reads the same.
The build makes the views (`<build>/gameviews`, by `Misc/quakevr/game_gview.py`) before the game compiles, so a file may
name another global, or a setting (`qvr::vr_x`, `::skill`), without a further step. A build needs Python for it, on every platform. `Quake/game/gview` must not
exist: a merge that brings it back (an older branch) stops the build; delete the folder.

The build also reads the game declaration headers to expand `QCPP_FUNCTIONS` and `QCPP_TESTS` in
`game_table.cpp`. Editing a declaration reruns the generator. If the registration and views stay the same,
the generated files keep their timestamps.

## The heaviest TUs' backend

What keeps the longest compiles short. Keep these when you edit there:

- `vr_menu.cpp`: every row is data, one `constexpr` table made from `vr_menu_rows.inc`, not a switch of ~2,800 cases
  (13.5 -> 3.3 s). The menu files also compile with `/Ob1` and `-O1`.
- `view::ViewEntity` and `vr_mpavatar.cpp`'s `Copies`, `AvatarHistory` and `Drawn` have out-of-line
  `[[gnu::noinline]]` constructors: arrays of them no longer unroll in every file.
- Large steps with one caller are `[[gnu::noinline]]` in `buildShell` (vr_agarmor) and `VR_SetupViewEntities`
  (vr_view): they run once a frame or less, so the call costs nothing.

To find a file's heavy functions, look for `OptFunction` events in its `-ftime-trace` output.

## Measuring a build

`powershell Misc/quakevr/cba_report.ps1 [-NoPch] [-Preset release] [-OutDir <dir>] [-Open]` rebuilds the checkout with
`-ftime-trace` (no kit CPU pool, no ccache) and writes `build/cba/<date_time>/report.md`: wall time, compile CPU-s, top
files, headers, templates, functions, and the change since the previous run there. It needs ClangBuildAnalyzer
(`$env:QVR_CBA`). `Misc/quakevr/includes/profile_build.sh <tree> <label>` is the same for a worktree, and
`unity_bench.py` compares the game's unity groups on and off. Reference reports: `archive/build_reports/`.

- **Measure overnight,** not while others work: their builds swing CPU-s and wall time by 20% or more. Read CPU-s and
  per-header averages, interleave A and B, take medians.
- **A benchmark must change code:** a comment-only edit is a ccache hit.
- **Don't pass flags through `_CL_`:** under Ninja, clang-cl of Visual Studio 2026 takes its tokens for input files. The
  scripts pass them through `CMAKE_CXX_FLAGS`.
- Numbers from before 2026-12-01 are MSBuild's and not comparable.

## Linting and dead code

`qvr tidy` and `qvr format` (`Misc/quakevr/clang_checks.py`) run clang-tidy and clang-format over the files in
`Misc/quakevr/clang_scope.txt` ([CODE_STYLE.md](CODE_STYLE.md)). They read `compile_db.py`'s `compile_commands.json`.
Unused locals and file-local functions are already compile errors (`/W3 /WX`). The linker's `/VERBOSE` list of discarded
functions is mostly inlining noise: of 420 in the VR module, 4 were really dead (2026-11-29).

## Measured and not done

- **Library unity or splitting Opus:** all libraries together are ~41 CPU-s and never the critical path.
- **A precompiled header for the game files:** about 7 CPU-s, and they are ccache's best hits.
- **Smaller or larger game groups:** 16 and more only lengthen the longest group.
- **Splitting `game_globals.h` by area:** the views above replaced the idea.

## Where a cited round is in the log

| Cited as | Section of [archive/BUILD_SPEED_LOG.md](archive/BUILD_SPEED_LOG.md) |
|---|---|
| buildaudit, buildspeed, buildspeed2, buildprof | The first five sections (MSBuild and generated QuakeC) |
| buildprof2, gamedebug | "buildprof2: re-profile after the C++ switch", "Line tables only for the game code" |
| includes-1 to includes-9, includes11, includes12 | "Includes"; 11 and 12 follow "The heaviest TUs' backend" |
| includes10, bs3headers | "windows.h behind vr_platform.h", "The intrinsics headers..." |
| includes13, includes14, depaudit | The sections of those names, "Dependency audit" |
| zanclelib, glmvendor, glmup | "Zancle builtins...", "GLM fork", "GLM 1.0.3..." |
| buildtu, buildtu2, bs3game, unitybench, unityfix, unityall | "The heaviest TUs' backend", "Game unity groups by compile weight", and the sections of those names |
| cmakeninja, qvrps1, msbuildout | "Building with CMake on Windows", "MSBuild retired" |
| cleanup4 | "The fresh compile-time baseline" |
