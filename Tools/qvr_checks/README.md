# qvr_checks: the build's source checks

One C++23 tool (Zancle, as the engine: `docs/vr-port/ZANCLE.md`; its few sources compiled in) for the checks the kit's
`build.sh` and the release script run. For developers; current. Each file's header comment says what it checks. (It took
the place of Python scripts named `check_<what>.py`; the checks of QuakeC itself went with the QuakeC, 2026-11-29:
docs/vr-port/QC_TO_CPP.md section 10.)

Build: `python Misc/quakevr/qvr_paths.py checks --build` (its own CMake project, `CMakeLists.txt` here: clang-cl,
Ninja, Release): `build/qvr_checks/qvr_checks.exe`, only what changed rebuilt; the kit's build.sh and
Misc/release/make_release.ps1 build it the same way.

`qvr_checks` without arguments prints every check with its help; `qvr_checks [--tree DIR] all [--times]` runs them all.

`--fteqcc PATH` and `all --qchash H` are still accepted (the kit's build.sh passes them) and do nothing: there is no QuakeC compiler or VM any more (vmremove).

Not Windows: the tool uses Win32 for processes and file mapping.

Adding a check: a function `int checkX(const Ctx&, const Args&, Out&)` in its own file (common.hpp declares it),
a row in main.cpp's `checks` and `allEntries`, the file in CMakeLists.txt.
