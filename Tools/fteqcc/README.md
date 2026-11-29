# fteqcc64.exe (Windows, x64)

The QuakeC compiler the Windows builds use by default (`Windows/VisualStudio/ironwail.vcxproj`'s `QvrQcCompiler`
and `QC/build.sh` on Windows). It is FTEQCC with a few speed patches: on Quake VR's QC (~270k lines) a compile takes
~2 s instead of ~8 s, and the `-Fwasm` listing the precedence check reads ~3 s instead of ~25 s. It also has the
`fte32` flag our QC needs (below).

- **Source:** https://github.com/vittorioromeo/fteqw, branch `qcc-perf-parseerror-null`, commit `6cfe93f4`
  (five speed commits on top of upstream `fte-team/fteqw` `f937b9d88`, then one fix; see each commit's message),
  then the `fte32` flag (`6cfe93f4`, the same change as `fte32.patch` here).
- **The fix (`c1c874d`):** stock FTEQCC crashes (no message after the real error, exit 0xC0000005 / 0xC0000409) when
  a compile error is followed by any `#include`, or on a "X is not a member of Y" error: `QCC_PR_ParseError(0, NULL)`,
  the silent abort, passed its NULL format to `vsnprintf`. It now ends with the error and "compilation errors".
  `test_fteqcc.py` here compiles those tiny cases (the kit's build.sh runs it whenever the compiler changes).
- **The `fte32` flag (`fte32.patch`, 2026-11-02):** `-Ffte32`, or `#pragma flag enable fte32` (QC/defs.qc has it, so
  every build path gets it), always writes FTE's extended progs with 32-bit statements and defs (version 7, secondary
  version `PROG_SECONDARYVERSION32`, uncompressed) instead of id's 16-bit version 6. Stock FTEQCC writes that format
  only when the 16-bit one overflows (more than 65,530 globals, or a jump past +-32767), from the same compiled code:
  the flag takes that path every build, so the engine's 32-bit loader is the one always exercised. Nothing else
  changes: the target stays `standard` (no extension opcodes), the `-Fwasm` listing is identical and the compile log
  differs in two lines (no "Globals exceeds 32k" notice, "fte format" in the last line). Stock FTEQCC warns that the pragma's flag is unknown and writes version 6;
  `qvr_checks progs_format` (QC/build.sh, the Visual Studio build, the flatpak) then fails the build. The
  flatpak's fteqcc module (`Misc/linux/flatpak/fteqcc.json`, which the Linux CMake build reads too) applies the patch
  to upstream `f937b9d88` (it applies there too).
- **Output** without the flag is byte-identical to stock FTEQCC `f937b9d88` (git-6729): `progs.dat`, the `-Fwasm`
  listing and the compile log, checked on our QC. The binary is stamped with the upstream revision
  (`git-6729-f937b9d88`, 2026-06-04) on purpose: FTEQCC writes its version string into `progs.dat`, so a different
  stamp would change the output.
- **The C++ backend, `-cppout <dir>` (2026-11-28, `qcc_cpp.c` + `cpp.patch`):** after writing progs.dat, also writes
  the same compiled QuakeC as C++ into `<dir>` (one `.cpp` per QuakeC file, `qc_funcs.h`, `qc_table.cpp` with the
  progs hash; docs/vr-port/QC_TO_CPP.md). The Visual Studio build runs it with `/p:QvrQcCpp=1` (or `QVR_QC_CPP=1`).
  progs.dat is byte-identical with and without the flag, and to the binary before it.
  Since qcconv1 (2026-11-29, QC_TO_CPP.md section 8) the C++ is the readable form: C++ locals named after the
  QuakeC's (no locals stack), temps folded into expressions, `G->`/`E(e)->` typed globals and fields, glm::vec3,
  calls as expressions and typed signatures (`float VR_AG_Walk (float yaw, float d)`, thunks `qct::` for the table),
  counts once a call and a loop iteration; the build's `qc_passes.py flow` structures the control flow. To rebuild
  the exe: `build_fteqcc.sh <qclib> <out>` with `<qclib>` = fteqw `qcc-perf-parseerror-null` (c1c874d) + `fte32.patch`
  (C:/OHWorkspace/tools/fteqw-main/engine/qclib, patched in a copy); progs.dat stays byte-identical.
- **Built with** `build_fteqcc.sh <qclib dir> <out exe>` (VS 2026 clang-cl; the patched source plus `cpp.patch` and
  `qcc_cpp.c`). Before the C++ backend, VS 2022 clang-cl from `engine/qclib`:
  `clang-cl /O2 /w /DNDEBUG /D_CRT_SECURE_NO_WARNINGS /DNO_ZLIB /DSVNREVISION=git-6729-f937b9d88 /DSVNDATE=2026-06-04
  qcctui.c comprout.c hash.c qcc_cmdlib.c qcc_pr_comp.c qcc_pr_lex.c qccmain.c qcd_main.c decomp.c packager.c
  /Fe:fteqcc64.exe /link /OPT:REF /OPT:ICF`
- SHA-256: `c82f27a4a01c66bd5e437bc138af09455070ab16f1cb31cc99c2ab9527fe5cea` (qcconv2: typed values returned in C++,
  no statement numbers or profile credit in calls, builtins straight and `qbi::` C++ builtins; before it:
  `24b7b9ed75c73c045fa55e28da224436e562c36cfcad3046affe7a1d372820c6`, qcconv1 step 1.8; before it: `18af0b806180088fcd760c15ce9a3964b0842bba81ccc4fe35ce287ed4d69584`; qcconv1 step 1.7; before it: `9d7fdd438246f87f3b697273553016262330a28e71277fa543d9480d376a2837`; qcconv1 step 1.6; before it: `c918adb936f3a815cb311bbf89c76bf14f067ad5ab2ebb7ded049bc653a33f1d`; qcconv1 step 1.5; before it: `d67d6ff9215848e32eb3d3e252d75f9596844b45b059cf37ac4398808abdeed2`; qcconv1 step 1.4; before it: `5bff6844b218a4c62232beb459eeffa5f90161f45e70fe2662c0ae87642e47e7`; qcconv1 step 1.3; before it: `e8f3feaae49d2cdb3cead05e466b99d6169b007c75fc2f4498e85ea1b17af5dc`; qcconv1 step 1.2; before it: `9126183f0fe7e3eab368f277f5770fd9c07d8a5eab8e046cbe2b837f03e9748c`; qc2cpp4, 2026-11-28: statements no
  path reaches left out of the C++, so it builds warning-free with MSVC /W4 too; builtin names in the call comments;
  the first `-cppout`: `1a5e29d1b7e33ee6c9186351060d532bebf2a3a4294c57f0d6d43507325b4665`; before it:
  `b1d7613c7f0459945e78425c70309873fa8947a400f36fbae2f3647b1f3df875`; before `fte32.patch`:
  `923ac7474c35fa8552ad3ac4ddab98662e76f9acdb0567ce916feaf9acaa5a48`)

FTEQCC is GPL-2.0-or-later (the fteqw repository's license); its source is at the link above.
To use another compiler: `/p:QvrQcCompiler=<path>` for the Visual Studio build, `FTEQCC=<path>` for `QC/build.sh`; it
needs the `fte32` flag (build it with `fte32.patch`).
