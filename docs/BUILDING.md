# Building Quake VR from source

How to build the engine (its game code included) and the release package, and what the tool scripts in `Misc/quakevr/`
do. To understand the code, start with [vr-port/ARCHITECTURE.md](vr-port/ARCHITECTURE.md); how the build works and what
keeps it fast is in [vr-port/BUILD_SPEED.md](vr-port/BUILD_SPEED.md).

On Windows, in short: `cmake --preset release`, then `cmake --build --preset release`; the exe and its DLLs are in
`build\win-release`.

## What you need

**On Linux**, the packages and two commands in [vr-port/LINUX.md](vr-port/LINUX.md#build) build the engine (OpenXR VR
and the game code included): `cmake --preset linux-release`, then `cmake --build --preset linux-release`. The rest of this
section is Windows.

- **Windows x64** and **Visual Studio 2022 or 2026** with the C++ desktop workload and its **C++ Clang tools for Windows**
  (the ClangCL toolset: the whole engine is built by clang-cl and linked by lld-link). The VR code is C++23, and the
  engine is C (C11).
- No QuakeC compiler: the game code is C++ (see [The game code](#the-game-code)).
- **Python 3**, only for the tool scripts.
- Your Quake folder (with `id1`) to run the game.

Everything else is in the repository: the OpenXR loader and headers (`Windows/OpenXR`), SDL2 and the codec
libraries (`Windows/`), GLM (`Quake/vr/external/glm`) and Zancle (`Quake/vr/external/zancle`: the containers, strings
and utilities the VR code is written on, instead of the C++ standard library).

## Where things are

| Path | What |
|---|---|
| `Quake/` | The Ironwail engine (0.8.2). Changes to it are small hooks marked `// QVR`, so `git grep QVR` shows the engine's whole footprint. |
| `Quake/vr/` | The VR module (C++23, on Zancle): OpenXR and mock backends, rendering, input, body, physics, menus, effects. The engine sees only `vr_api.h`. |
| `Quake/vr/vr_cvars.inc` | Every `vr_*` variable, with its default and a comment |
| `Quake/game/` | Quake VR's game code, C++ (Quake, Scourge of Armagon, Dissolution of Eternity, Arcane Dimensions, Copper, FrikBot...; converted from QuakeC on 2026-11-29): [vr-port/QUAKEC_MIGRATION.md](vr-port/QUAKEC_MIGRATION.md) |
| `quakevr/` | The game folder: models, sounds, textures, Quake VR's maps, configs. There is no `progs.dat`: the engine builds the game's progs at each load. |
| `Misc/quakevr/` | Tool scripts (see below) and the source models they work on |
| `Windows/package-quakevr.ps1` | Builds the release package |
| `docs/vr-port/` | Developer notes: the plan, the playtest guide, research, and the notes of each feedback round |

## Building the engine

CMake + Ninja with Visual Studio's own clang-cl (no developer prompt; docs/vr-port/BUILD_SPEED.md, "Building with
CMake on Windows"). In Visual Studio 2026: File > Open > Folder on the repository root, pick the preset **release**
(the everyday development build) or **release-lto** (the same with ThinLTO: timings, profiling) and build. From a
plain PowerShell, `qvr build` (`qvr.ps1`), or:

```
cmake --preset release
cmake --build --preset release
```

The output is `build\win-release\ironwail.exe` (release-lto: `build\win-release-lto\`; every preset has its folder,
`Misc\quakevr\qvr_paths.py` knows them), with `openxr_loader.dll`, `ironwail.pak` and the other DLLs next to it. The
presets have their own folders, so switching between them recompiles nothing. The release package's build is the
preset **release-dist** (release-lto with `QVR_RELEASE` and the game code without its tests; `make_release.ps1`). Release has every flag below except ThinLTO: a one-file edit relinks in about a
second instead of ~10, and its version says "no-LTO" (the release script refuses such an exe). The build date in the
version is the day, without the time: a build with nothing new relinks nothing.

**Release flags** (`CMakeLists.txt` and `Quake/vr/vr.cmake`, the same for the engine's C and the VR module's C++; clang-cl
takes MSVC's flags):

| Flags | Why |
|---|---|
| `/O2 /Ot /Oi /GF` | Full speed optimisation, intrinsics, pooled strings |
| `/Ob3` | More inlining than `/O2`'s `/Ob2` |
| `-flto=thin` + `/lldltocache` (release-lto, release-dist, release-tracy) | ThinLTO: link-time (whole-program) optimisation across all files, in parallel; its cache (`build/win-release-lto/lto.cache`, at most 1 GB) makes the link re-optimise only the objects that changed and those that inline from them. A file saved unchanged relinks in 2-5 s, but a real edit of one file still takes about 30 s (2026-10-25: `vr_held.cpp` 27-31 s, `vr_menu.cpp` 30-45 s), so the agents' quick builds leave it out: the preset release (the kit's `build.sh`; `vr_held.cpp` 3-4 s, `vr_menu.cpp` 21-32 s), everything else the same, tagged "no-LTO" in the version and build info. The release script refuses such a build (`Misc/release/make_release.ps1`: `QVR_BUILD_LTO` in the build header, the exe's build info) |
| `/Gy /Gw` + `/OPT:REF /OPT:ICF` | Every function and global in its own section, so the linker drops the unused ones and merges identical ones |
| `/GS-`, `/sdl-`, no `/guard:cf` | No stack cookies or control-flow checks: a game, not a security boundary |
| `/fp:precise` | Kept everywhere. The engine's physics, NaN checks and demos rely on it, and `/fp:fast` in the VR module alone measured no gain |
| no `/arch` (SSE2, the x64 baseline) | Runs on any x64 CPU. `/arch:AVX2` measured no gain |
| `/Z7` + `/DEBUG` | A `.pdb` for crash dumps (the debug information is in the objects, gathered by the linker). It does not change the code |

The frame is not CPU-bound (about 0.35 ms of CPU a frame on the development PC), so these flags make little
difference to the frame rate. SDL2, the codecs, curl and the OpenXR
loader are prebuilt DLLs, used as they are.

Debugging in Visual Studio works as with MSVC (breakpoints, stepping, watches, `ironwail.natvis`), but there is no
**Edit and Continue**: clang-cl can't. Precompiled headers (`quakedef.h`, the C files) work and save about a sixth of a
clean build.

**Zancle** (`Quake/vr/external/zancle`, its README) is built as its own static library (CMake's
`qvr_zancle`, the Makefiles' `ZANCLE_CXXFLAGS`). In Release it is optimised with its asserts off (`NDEBUG`), as the
engine. In Debug the switch **`QVR_ZANCLE_DEBUG`** chooses:

| | Zancle's library in Debug |
|---|---|
| `QVR_ZANCLE_DEBUG` on (the default while the migration to Zancle settles) | Built as the engine's Debug: unoptimised, `_DEBUG`, Zancle's asserts on. A failed `ZA_ASSERT`, in Zancle's sources or the VR code, calls `vr_zancle.cpp`'s handler: a Quake error (a test run's crash report) |
| `QVR_ZANCLE_DEBUG` off | Optimised, its asserts off (`NDEBUG`), as in Release: a faster Debug build; the asserts still run in the VR code's own files (the headers follow the engine's settings) |

Set it with `cmake -DQVR_ZANCLE_DEBUG=OFF` (default ON), or `make DEBUG=1 QVR_ZANCLE_DEBUG=0`.

**CMake** is the only build on Windows and Linux: the top-level `CMakeLists.txt` includes `Quake/vr/vr.cmake`, which adds
the VR module, the game code and OpenXR (on Windows x64 the vendored loader; on Linux the system's, through pkg-config).
On Windows use the presets (Visual Studio's clang-cl through `Windows/cmake/clangcl-toolchain.cmake`); MSVC's `cl` stops
with a message. On Linux use clang (`CMakePresets.json`: `linux-release`, `linux-debug`); gcc stops with a message too.

**Linux** is the CMake build with OpenXR (GLX or EGL binding): [vr-port/LINUX.md](vr-port/LINUX.md). **Other
platforms:** the Makefile builds (macOS, MinGW) compile the VR module with the mock backend only.

## The game code

There is no QuakeC step, no FTEQCC and no `progs.dat` (since the source switch, 2026-11-29): the game code is C++ in
`Quake/game/`, compiled with the engine (one translation unit a file), and the engine builds the server's progs from the
game's C++ tables at each load. A mod's own `progs.dat` is refused. How QuakeC concepts map, and how to add a global,
field, function, entity class, builtin or cvar: [vr-port/QUAKEC_MIGRATION.md](vr-port/QUAKEC_MIGRATION.md). The build's
source checks (`Tools/qvr_checks`: test numbers, statics, `game_frames`, the FGD...) run with the build (the kit's
`build.sh`, or `build\qvr_checks\qvr_checks.exe all`).

## Building the release package

A whole release (this package, the installer, the checks, `latest.json`, the tag and the GitHub release) is
`Misc\release\make_release.ps1`: [vr-port/RELEASING.md](vr-port/RELEASING.md). `-Dist <folder>`, `-NoZip` and `-Version <text>`
below are what it uses.

```
powershell -ExecutionPolicy Bypass -File Windows\package-quakevr.ps1 [-Build] [-WithTests]
```

- `-Build` builds the preset `release-dist` first (`release-lto` with `-WithTests`). Without it, the script uses the last build.
- The game code is in the exe; the package is the release flavour (`QVR_NO_TESTS`, no test functions) unless
  `-WithTests`.
- The result is `dist\QuakeVR\` and `dist\QuakeVR.zip`. They contain the engine's `.exe`, `.dll` and `.pak` files
  and its `ironwail.pdb` (crash reports name functions only with it), the `quakevr` folder, `QuakeVR.bat`
  (`ironwail.exe -game quakevr %*`), a short `README-QuakeVR.txt`, and `manifest.json` (every file's size and
  SHA-256, `write-package-manifest.ps1`, which the installer checks). `-DryRun` only lists the files.
- The game folder is an allowlist: the files git tracks under `quakevr\` (less the development data the script
  lists) and the build outputs. Nothing untracked ships: saves, configs, screenshots, notes, custom maps, and the
  **`relit`** maps (id Software's maps, never to be redistributed) stay out however they got into the folder.
- It adds the relighting scripts (`relight_maps.py`, `vis_maps.py`, `quakepak.py`, `quakeimage.py`,
  `relight_probe.py`) in `quakevr\tools\`, so players can relight their own maps without the repository
  ([RELIGHTING.md](RELIGHTING.md)); from there, the script's default output is the installed `quakevr\relit`. With
  ericw-tools found (`QVR_ERICW_TOOLS`, else the author's copy), it also ships `light.exe` and its DLLs in
  `quakevr\tools\ericw-tools\` for the in-game relighting (a warning otherwise).
- **The installer** (`Installer/`, C# and WPF on .NET 9) installs such a package: see
  [Installer/README.md](../Installer/README.md) and [vr-port/INSTALLER.md](vr-port/INSTALLER.md).
- Releases are published on [GitHub Releases](https://github.com/vittorioromeo/quakevr/releases): `QuakeVR-Setup.exe`,
  `QuakeVR.zip` and `latest.json` (the installer's and the game's update feed).

## Running from the repository

Link the repository's game folder into your Quake folder, so that edits and rebuilt progs are picked up directly:

```
mklink /J "C:\...\Quake\quakevr" "C:\path\to\repo\quakevr"
ironwail.exe -basedir "C:\...\Quake" -game quakevr
```

`-condebug` writes the console to `qconsole.log`. Keep the command line short: Ironwail loses `+command` arguments
beyond 256 characters. Use an `autoexec.cfg` for long test setups.

## Testing without a headset

Test what you changed, not everything ([vr-port/TESTING.md](vr-port/TESTING.md), "The rules").

`vr_backend mock; vr_enabled 1` runs everything with a pretend headset, driven from the console:

- `vr_mock_hand <main|off|head> <x> <y> <z> [<pitch> <yaw> <roll>]` and `vr_mock_look <pitch> <yaw>` pose it;
- `vr_mock_button <main|off> <trigger|grip|primary|secondary|stickclick|menu> <0|1>` and
  `vr_mock_stick <main|off> <x> <y>` press the controls;
- `vr_mock_swing <period>` swings the main hand, for throwing tests;
- `vr_mock_play <file>` plays a scripted motion (see the comment in `Quake/vr/vr_backend_mock.cpp`).

[vr-port/TESTING.md](vr-port/TESTING.md) has more; profiling is in [vr-port/BENCHMARKS.md](vr-port/BENCHMARKS.md).

## Tool scripts (`Misc/quakevr/`)

Most are Python 3 (some test helpers are `.sh` or `.ps1`). Run them from the repository root. Each script's header
comment documents it fully. Many more one-off test and measurement scripts live there; the table lists the ones
in regular use.

| Script | What it does |
|---|---|
| `relight_maps.py` | Relights the player's own id1, hipnotic and rogue maps with ericw-tools `light` (2.0.0-alpha11) into `quakevr/relit/`, with lights for glowing textures and light fixtures (`relight_textures.cfg`) and deluxemaps; optionally water-vises them. Shipped in the package's `quakevr\tools\`. See [RELIGHTING.md](RELIGHTING.md). |
| `vis_maps.py` | Adds water-vis data (from the VisPatch `.vis` files) to relit or original maps, or checks which maps have it |
| `relight_quakevr_maps.py` | Relights Quake VR's own maps (tutorial, firing range) in place; they are committed |
| `make_spawn_buttons.py` | Builds the brush models (panel, button) of the firing range's second row of monster buttons, which its entity file places (ericw-tools `qbsp` and `light`); they are committed |
| `transcribe_notes.py` | Transcribes voice notes with faster-whisper into `quakevr/notes/NOTES.md` |
| `make_vrbody.py`, `make_gadget.py`, `make_holster.py`, `make_flashlight.py`, `make_swords.py` | Generate the body, wrist gadget, holsters, flashlight, knights' swords models (with `mdlgen.py`) |
| `improve_weapons*.py`, `make_bloody_hands.py` | Rework the weapon and hand models (grips, trigger guards, details, sights, damage skins) from the sources in `src_models/` |
| `make_detail.py`, `make_grades.py`, `make_sounds.py` | Generate the detail textures, the colour grades and the synthesised sounds |
| `quakepak.py` | Reads Quake's `.pak` files (used by the others) |
| `qvr_checks statics`, `qvr_checks qc_precedence` | The code checks: no function-local statics in `Quake/vr` ([CODE_STYLE.md](vr-port/CODE_STYLE.md)), no QuakeC expression read differently from C |
| `qvr_checks canonical`, `canonical_allowlist.txt` | No new copy of a canonical helper (a local `vec`/`wrap180`, an `rnd` wrapper, a direct `->haptic(`, `PR_PushQCVM` outside `progs::ServerVm`, the first player taken outside a loop in game code, ...): today's sites are allowlisted ([ARCHITECTURE.md](vr-port/ARCHITECTURE.md), "Checks the build runs") |
| `cba_report.ps1` | `powershell Misc/quakevr/cba_report.ps1 [-NoPch] [-Open]`: a timed full rebuild with `-ftime-trace`, then ClangBuildAnalyzer; writes `build/cba/<time>/report.md` (wall time, compile CPU-s, top files, headers, templates, functions, delta against the previous run). Needs ClangBuildAnalyzer (`$env:QVR_CBA`) ([BUILD_SPEED.md](vr-port/BUILD_SPEED.md)) |
| `bench/qvrbench.py` | The benchmark scenarios, summaries and comparisons ([BENCHMARKS.md](vr-port/BENCHMARKS.md)) |
| `menu_coverage.py` | Checks the VR menu tree from `menu_vr dump`: every setting reached, nothing lost in a reorganisation |
| `make_vrcalibration_map.py` | Writes (and with `--compile` builds) the VR Calibration room's map (id's textures: `Misc/trenchbroom/make_id_wad.py` first) |
| `make_vrtesthall_map.py` | Writes (and with `--compile` builds) the VR test hall (the old calibration room: setting buttons, pool, climbing; the tests' open floor and water) |

## Contributing

Changes to Ironwail's own files should stay small hooks marked `// QVR`, with the logic in `Quake/vr/`, so that
upstream Ironwail updates keep merging cleanly. Gameplay rule changes are opt-in variables, so the engine still
plays vanilla Quake with `vr_enabled 0`. When something new is used or learned from, add it to
[vr-port/CREDITS.md](vr-port/CREDITS.md). The principles are in [vr-port/PLAN.md](vr-port/archive/PLAN.md).
