# qvr_checks: the build's source checks

One C++23 tool (Zancle, as the engine: `docs/vr-port/ZANCLE.md`; its few sources compiled in) for the checks the kit's
`build.sh` and the release script run. For developers; current. It replaced the Python scripts (`check_statics.py`,
`check_test_numbers.py`, `check_builtins.py`, `gen_vr_cvars_qc.py`, `check_canonical.py`, `check_release_qc.py`,
`check_qc_precedence.py`, `check_progs_format.py`) with the same rules, verdicts and messages; each file's header
comment says what it checks. The QuakeC-only checks (`builtins`, `cvars_qc`, `release_qc`, `qc_precedence`,
`progs_format`) retired with the QuakeC at the source switch (2026-11-29, docs/vr-port/QC_TO_CPP.md section 10).

Build: `python Misc/quakevr/qvr_paths.py checks --build` (its own CMake project, `CMakeLists.txt` here: clang-cl,
Ninja, Release): `build/qvr_checks/qvr_checks.exe`, only what changed rebuilt; the kit's build.sh and
Misc/release/make_release.ps1 build it the same way.

```
qvr_checks [--tree DIR] <check> [arguments]      (--tree: the repository, default the current folder)
  statics [files or folders]     no function-local static/thread_local in Quake/vr that is not constexpr
  seat_state [--tighten] no new mutable file-scope state in client-side code (splitscreen: docs/vr-port/SPLITSCREEN.md)
  test_numbers [--list]          the numbered tests' dispatchers (Quake/game's C++) against Quake/game/test_numbers.txt
  test_verdicts [--list]         every *_test console command ends on a verdict line (or Misc/quakevr/test_verdicts_allowlist.txt says why not)
  canonical [--list FAM | --tighten]   no new copies of the canonical helpers (Misc/quakevr/canonical_allowlist.txt)
  client_prefs                   every QVR_PREF setting (vr_cvars.inc) is sent (vr_prefs_wire.hpp prefNames), and back
  setpos_walk                    no test script walks (+forward ...) after a setpos with its noclip still on
  fgd [args]                     Misc/trenchbroom/fgdgen.py (still Python), as a process
  game_frames                    Quake/game/game_frames.cpp current (Misc/quakevr/game_frames.py --check, Python)
  game_fnum                      rewritten game files' fnum constants match their game_table.cpp lines
  game_types                     game_fields.h/game_globals.h's Str/Ent/Fn members as the tables type them (Misc/quakevr/game_types.py --check, Python)
  game_bi                        Quake/game/game_bi.h as game_bi.py --gen writes it from game_bi.txt (--check, Python)
  iw_markers                     every change to an original Ironwail file is marked QVR (iw_diff.py --check --strict, Python)
  format [--all|--fix|files]     the changed first-party files are clang-formatted (Misc/quakevr/clang_checks.py, Python;
                                 docs/vr-port/CODE_STYLE.md "Formatting and clang-tidy")
  tidy [--all|--fix|files]       clang-tidy over the changed first-party files, no finding past clang_tidy_baseline.txt
                                 (clang_checks.py, Python; not in `all`: seconds a file)
  game_gview                     Quake/game/gview/ (each game file's view of qglobals) as game_gview.py writes it (--check, Python)
  game_unity                     the game unity groups average 4+ files at QVR_GAME_UNITY=8 (game_unity.py --check, Python)
  cvar_areas                     Quake/vr/cvars/ matches vr_cvars.inc (Misc/quakevr/includes/gen_cvar_areas.py --check, Python)
  tunable_areas                  Quake/vr/tunables/ matches vr_tunables.inc (Misc/quakevr/includes/gen_tunable_areas.py --check, Python)
  gl_api                         Quake/q_glapi.h matches the GL names used (Misc/quakevr/includes/gen_q_glapi.py --check, Python)
  all [--qchash H] [--times]     every check at once, a thread each; prints each failing check's last lines and a
                                 "... FAILED" line, in a fixed order; exit 1 when one fails (the FGD check only warns)
```

`--fteqcc PATH` and `all --qchash H` are still accepted (the kit's build.sh passes them) and do nothing: there is no QuakeC compiler or VM any more (vmremove).

Not Windows: the tool uses Win32 for processes and file mapping.

Adding a check: a function `int checkX(const Ctx&, const Args&, Out&)` in its own file (common.hpp declares it),
a row in main.cpp's `checks` and `allEntries`, the file in CMakeLists.txt.
