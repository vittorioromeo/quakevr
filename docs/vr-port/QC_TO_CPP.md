# QuakeC to C++ (qc2cpp, 2026-11-28)

> **History, with a current-state table in section 13.** The conversion is done (2026-11-29/30). Working in the game
> code, porting a mod, adding a global/field/function/builtin/cvar: [QUAKEC_MIGRATION.md](QUAKEC_MIGRATION.md).

His plan (2026-11-28): our QuakeC only runs in our engine and our engine only runs our QuakeC, so translate all the
QuakeC to C++ once, bake it into the engine and carry on in C++. This job builds the tools and proves them: **QuakeC
stays the source** until the splitscreen work is merged into next; then the switch (section 5).

What exists now:

- **The generator:** FTEQCC's C++ backend, `-cppout <dir>` (`Tools/fteqcc/qcc_cpp.c`, hooked by `cpp.patch`; the
  repo's `fteqcc64.exe` is rebuilt with it by `build_fteqcc.sh`, its progs.dat byte-identical with and without the
  flag). It writes the progs it just compiled: one `.cpp` per QuakeC file, `qc_funcs.h`, `qc_table.cpp`.
- **The build option:** `/p:QvrQcCpp=1` (or `QVR_QC_CPP=1` in the environment, e.g. `QVR_QC_CPP=1 bash build.sh
  <tree>`): the Visual Studio build generates into `build/qccpp` (a build output, never committed) and compiles it in
  (`QVR_QC_CPP`). Without it, nothing changes (vr_qccpp.cpp is a stub that never runs C++).
- **The switch:** `vr_qc_cpp 0` (default) the interpreter, `1` the C++ for every server QuakeC call;
  `vr_qc_cpp_info` says whether the built-in C++ matches the loaded progs (Debug > Profiling).
- **The check:** `Misc/quakevr/qc_cpp_compare.py <agent>`: seeded scenarios run with 0 and with 1, their
  `vr_bench_statehash` and `profile` totals compared.

## 1. Does anything load a progs other than ours? (the check, part a)

The engine loads one server progs, `progs.dat`, the first the search path finds (`sv_main.c` PR_LoadProgs), and never
checks it is ours (only the format and header CRC; `vr_progs.cpp` checkGameCode warns when the field `handpos` is
missing and plays on with VR gameplay off).

- **AD, Copper, Dwell, Quoth, the mission packs: compiled into our progs** (progs.src: 140 `ad/`, 61 `copper/`, 6
  `dwell/` units, the `hip_*`, `rogue_*`, `honey_*` files, vr_quoth.qc), spawn functions remapped by prefix (`ad_`,
  `cu_`, `dw_`; vr_rules.cpp). Their folders are blocked from supplying a progs.dat or csprogs.dat (VR_SkipSearchPath,
  skipInFolder in vr_ad/vr_dwell/vr_quoth); map packages with a progs are refused at install and MP download.
- **Another progs can still win:** `-game <mod>` (it goes above quakevr), the `game` command, or a quakevr folder with
  no progs.dat (then rogue/hipnotic/id1's vanilla one). Today that "works" with VR gameplay off.
- **CSQC:** Ironwail's simple CSQC still tries csprogs.dat then progs.dat at every signon (CL_LoadCSProgs, host.c),
  kept only if `CSQC_DrawHud` exists: our QC has none, so for us nothing loads; a mod's csprogs.dat above quakevr would.
  No menu QC loader exists.
- **Demos, MP clients:** clients never run server progs (the server is authoritative); demos run only the CSQC try.

**Verdict: nothing we ship or support loads another progs.** With only a baked-in progs, these stop working or need a
replacement: (1) running another mod's progs (`-game`, `game`, the vanilla fallback: drop it, or keep the interpreter
for foreign progs); (2) a mod's CSQC HUD (Ironwail feature; drop or keep the client VM); (3) saves resolve fields,
globals and function values by name: a name table is needed (the generator emits the function and field tables);
the save header's progs CRC needs a replacement (a build hash); (4) spawn by classname and map function keys, the
`ad_`/`cu_`/`dw_` remap, `callspawn`/`functionname`: a name -> function registry (the table); (5) bytecode tools:
`vr_qcexec_bench`/`vr_qcexec_run`, `traceon`, `profile`, `vr_qcprofile`, `vr_blowline_dump`, the `VR_TestImpulse`
check; (6) ~132 `findFunction` call sites, 395 `QVR_FIELD` bindings (vr_fields.inc) and ~40 global bindings become
direct C++ references.

## 2. Semantics the C++ must keep (the check, part b)

The generated C++ keeps every one of these by construction: it runs on the VM's own memory (`qcvm->globals`, the
edicts) and each statement is the interpreter's handler (`Quake/vr/qccpp/qccpp_rt.h`). The list is what the later
readable rewrite (section 5) must keep by hand.

- **Floats:** all arithmetic in float, each statement's operations in the VM's order; `OP_MUL_V` is
  `(a0*b0 + a1*b1) + a2*b2`; no FMA contraction (the generated files build with `-ffp-contract=off`; x64's baseline
  has no FMA anyway; Android sets it globally). `OP_STATE`'s `time + 0.1` is computed in double, as the VM does.
- **Bits, not values:** `if`/`ifnot` test the 32 bits (`-0.0` is true; a string is true when its offset is not 0);
  stores and loads copy bits. `OP_BITAND`/`OP_BITOR` convert with C's `(int)` (out of range: x64's 0x80000000; the
  generator never folds them at compile time). `OP_NE_S` stores strcmp's value, not 0/1. `OP_AND`/`OP_OR` are float
  truth (no short circuit on the operands, they are already computed).
- **Vectors:** three floats in consecutive globals or fields, element by element (an operand may be the result).
- **Entities:** byte offsets from `qcvm->edicts` (`PROG_TO_EDICT`); world is 0; `!ent` is "is world"; fields are int
  offsets into `edict_t.v`. `OP_ADDRESS` on world while the server is active is the "assignment to world entity" error.
- **Strings:** `string_t` offsets (progs strings, engine strings, tempstrings: PR_GetString resolves them); compare by
  contents (`==`, `!=`, `!s`: null or empty). Tempstrings and zone strings are the builtins' business (unchanged).
- **Calls:** parameters in `OFS_PARM0..7` (3 slots each), copied into the callee's locals at entry; return value in
  `OFS_RETURN` (`OP_DONE` copies globals 0-2 over 1-3, in order); locals saved on the locals stack at entry and put
  back at exit (recursion, and other functions overlapping the same slots: `-Olo`); locals are not zeroed (a "private
  locals" function keeps its values from the last call); `argc` set per call; builtins through `qcvm->builtins[]`
  with the extension check, Tracy zone and profiler timing; a NULL function value is the "NULL function" error.
- **Function values:** `think`/`touch`/`use`/`th_*` fields and function globals hold progs function indexes; saves
  store them by name (`ED_ParseEpair` looks the name up); spawn functions by classname (`ED_LoadFromFile`).
- **Globals the engine sets:** `self`, `other`, `time`, `world`, parm1-16... (globalvars_t at fixed
  offsets), plus ~40 found by name (vr_progs.cpp). Saved globals: DEF_SAVEGLOBAL defs, by name.
- **Limits and errors:** the runaway limit (0x1000000 statements per outermost or nested run), stack depth
  (MAX_STACK_DEPTH), locals stack size; PR_RunError prints `xstatement` and the stack (`xstatement` set at calls,
  returns and erroring statements, as the VM).
- **QVR hooks:** the edict index's field watch at `OP_ADDRESS` and watched stores at `OP_STOREP`
  (VR_EdictIndex_Address/Stored: findradius results depend on them), per-function `profile` counts (the `profile`
  command, `instr_total` and SV_RunThink's think costs).
- **Tests:** the QC tests run in QuakeC through impulses (`VR_TestImpulse`, ~100 `*_test.qc`); the engine only checks
  the function exists. In C++ they run as any other QuakeC.
- **Not kept in C++ mode:** `traceon` (statement tracing; use `vr_qc_cpp 0`), `vr_qcexec_bench`/`vr_qcexec_run`
  (they force the interpreter).

## 3. The generator (Tools/fteqcc/qcc_cpp.c)

- **From the compiler, not the bytecode:** it runs at the end of the compile (QCC_WriteData), over FTEQCC's own
  statements with their symbols, after every optimisation (exactly the statements progs.dat gets). Names come from the
  symbols: globals as `g::time`, locals as `l_dist` (constants in the function), fields as `fld::health`, calls as
  direct `qc::monster_use()` calls, builtins by number with their name in a comment; temps stay numbered. Each line of
  QuakeC is a comment above its C++ (the source files are read again for that).
- **Control flow** is labels and gotos (each jump target `s<statement>:`), counted per basic block for the runaway
  limit and `profile` (blocks end at jumps, calls and returns, so the counts are the VM's exactly). Only statements
  some path from the entry reaches are written (qc2cpp4: QuakeC's implicit `return` after an explicit one was MSVC
  /W4's one warning, C4702), and labels only for jumps from those.
- **Gating:** `qc_table.cpp` carries an FNV-1a hash of the statements and every function's first statement, and the
  function and field tables (names, offsets). At each progs load (`VR_QCCpp_ProgsLoaded`) the engine checks them on
  the first call; a mismatch (a QuakeC edit without regenerating, a `-game` mod's progs) prints why and keeps the
  interpreter.
- **Immediates** are inlined as float literals only when the literal has exactly the same bits; strings, vectors and
  everything else are read from the globals as the VM does (with the string or vector in a comment).
- **Size:** our progs (822,904 statements, 24,655 functions) gives 811 files, 58 MB, in ~7 s with the QC compile.

## 4. Proof and speed

- **Build:** `QVR_QC_CPP=1 bash <kit>/build.sh <tree>`. The generator writes `qc_sources.txt` (the files of this
  compile; the build compiles those, never a stale `.cpp` in the folder) and rewrites only changed files, with
  stable names (`qc_<qcfile>.cpp`), so a QuakeC edit recompiles its own files and `qc_table.cpp`. A whole first
  build adds ~2-3 min (817 files, 58 MB, compiled once each).
- **Compare** (`qc_cpp_compare.py <agent>`, 2026-11-28): e1m1, combat_48, hip1m1 (69 monsters woken, skill 2),
  arena_wave6, bots_dm4 (3 bots), saveload: every QuakeC field's hash over every edict at 3-4 checkpoints 300 frames
  apart, and the `profile` total (up to 122 M statements), equal between `vr_qc_cpp 0` and `1`. Left out: fields fed
  from the real clock (`vr_posetime`, the hands' motion history `mh_*`), which differ between two interpreter runs
  too (`--control`). saveload (qc2cpp3): 2 runs of 3 had differed in `stl_light` alone after the load (the client's
  own light reading, `clientlight`). Traced per reading after the load (cl.time, server time, render frame, value):
  26 runs (13 per mode, 8 of them as low-impact runs: below-normal priority, 2 CPUs, small mock eyes) gave the same
  readings frame for frame, and none differed again; the one frame-timing dependency in that chain was the reading's
  phase: every 0.1 s after the previous reading, so the first reading after a load (on whichever frame the signon
  ends) set the phase of all the later ones. Readings are now on cl.time's tenth-second grid (the light styles' own
  steps; stealth.lightAt), so a signon a frame later changes at most that first reading. `stl_light` stays in the
  hash; saveload passed 4 of 4 since, the interpreter against itself 2 of 2.
- **Profilers under `vr_qc_cpp 1`:** `vr_qcexec_time`, `vr_qcprofile` / `profile_qc` (per-function time: the C++ calls
  the interpreter's entry, exit and builtin hooks) and `profile` (statement counts per function, block-counted) measure
  the C++ itself. `vr_qcexec_stats` counts opcodes, pairs and triples, which the C++ doesn't have: while it counts, the
  server's QuakeC runs in the interpreter's counting loop (the same statements: the compare), and "start" says so.
- **Whole suites in C++:** `QVR_QC_CPP_RUN=1` in the environment starts the game with `vr_qc_cpp 1` (every test
  launcher passes its environment on), e.g. `QVR_QC_CPP_RUN=1 python <kit>/scratch/refactor/run_baseline.py ...`.
- **Whole suite** (qc2cpp4, 2026-11-29; run_baseline, 2 lanes, all 321 verdict cases: suite 47, agrunt 228,
  console+scripts 46): 317 the same with `vr_qc_cpp 0` and `1` on the first pass; the 4 others (flash_grab, reload's
  failure count, agrunt_206, ragdoll_guard), each rerun 3 more times in both modes, vary run to run within a mode (the
  interpreter's included): flaky, not the C++ (ROUND26 "qc2cpp4" has the counts).
- **Speed** (PC, Release without LTO, low-impact runs beside his game, so rough): `vr_qcexec_time` (QuakeC's time a
  frame, builtins included) interleaved 0/1 in one run: hip1m1's fight 2.00 -> 1.76 ms a frame (x1.13), combat_48
  2.13 -> 1.86 ms (x1.15), against the interpreter before origin/next's combined instructions. Builtins (traces,
  findradius, the VR code) are much of that time and are the same code either way (not measured apart). The readable
  pass (section 5: locals in registers, no per-block counting) is where the larger gain is.
- **Speed against next's fused VM** (qc2cpp3, 2026-11-28; `vr_qcexec_fuse 1`, the default; 6 rounds ABBA of 240
  frames in one run, medians): PC, ThinLTO, `run.sh --exclusive`: hip1m1's fight 0.694 -> 0.590 ms a frame (x1.18;
  7.65 -> 6.53 ns a statement with builtins), combat_48 0.963 -> 0.847 ms (x1.14). **Quest 3** (release APK with
  QvrQcCpp=1, the test progs, unworn, `-unattended`; hip1m1's fight, 69 woken; 3 launches x 6 ABBA rounds of 432
  frames, `vr_qcexec_time` and perf marks): no gain: each round's pair x0.99 a frame (median x1.02), x0.98 a
  statement (18 pairs); CPU busy, period and late frames the same within the blocks' noise. The Quest build:
  `QVR_QC_CPP=1 Android/release_apk.sh build` after a PC build with QVR_QC_CPP=1 (CMake option QVR_QC_CPP in
  Quake/vr/vr.cmake: the files in build/qccpp; libquakevr.so 358 MB unstripped, the APK 41 MB). So the mechanical
  C++ is worth ~15% of QuakeC's time on the PC and nothing on the Quest against the fused VM; the readable pass is the
  step that could change that.

## 5. The switch (after splitscreen merges)

His decision (2026-11-28): convert anyway, for maintainability, although the Quest gains nothing against the fused VM
(section 4). The plan (qc2cpp4) is section 6; the outline below is the earlier sketch it details.

1. **Freeze:** announce a QC freeze; merge every QC branch; regenerate with `-cppout`; run qc_cpp_compare and the
   full suites with `vr_qc_cpp 1` against the VM baseline.
2. **Readable pass (generator, still mechanical, re-provable):** recover `if`/`else`/`while` from the gotos (the
   jumps are structured: FTEQCC emits them from QuakeC's own statements), turn the temps into C++ locals and the
   locals that are written before read into C++ locals (the private-locals functions keep globals), parameters into
   C++ parameters (`OFS_PARM*` only at builtin and VM boundaries), real `bool` for comparisons feeding an `if`,
   `int` where QuakeC uses whole-number floats only as flags/counters (only where the compare harness stays 0),
   vectors as a `vec3` by const ref, fields as `ent->v.health`-style accessors through a generated edict struct.
   Each step: regenerate, qc_cpp_compare at 0 differences, then the next.
3. **Commit the generated C++** as the new source (`Quake/game/`, one file per old .qc), delete QC/ from the build
   (keep it in history), progs.dat no longer shipped: the engine loads its own built-in "progs" (the function, field
   and global tables from the generator, the globals' initial values as data) so saves, MP and the engine's name
   lookups keep working unchanged.
4. **Saves:** keep the name-based format (fields, globals and function values by name: the tables keep the names);
   the header's progs CRC becomes the game module's build hash; old saves load as they do today.
5. **Tests:** the QC tests (`*_test.qc`, impulses, QuakeC verdict lines) become C++ functions in the same game
   module, still started by the same impulses and console commands and printing the same verdicts, so the scripts
   and `QC/test_numbers.txt` carry over; later, a C++ test registry.
6. **Fast iteration:** the game code as a module with hot reload: a DLL on PC (`vr_game_reload`: the game state lives
   in the engine's memory, the globals and edicts, so a reload swaps code only), a `.so` on Android (dlopen; or a
   static link for release). The interpreter can stay for a release or two for `-game` mods (section 1), then go.
7. **Cleanup passes after:** hand ports of hot paths (agpose-style), dead code from the mods we embed, the builtins
   called as plain C++ functions, the edict index hooks folded into field setters.

## 6. The conversion plan (qc2cpp4, 2026-11-28): the one-time switch, step by step

Starts when agent/split (splitscreen) is in next. Times: machine time measured in qc2cpp4 (PC, Release without LTO,
2 test lanes) and worker time estimated; one worker does it on one branch, each step a commit that builds and passes.

**State going in (qc2cpp4):** the whole run_baseline suite gives the same verdicts and counts with `vr_qc_cpp 1` and
`0` (section 4, "Whole suite"); the generated C++ (our progs: 24,778 functions, 820 files) builds warning-free with
the engine's clang-cl Release flags (/W3 /WX, as every build since qc2cpp) and with MSVC's own compiler at /W4
(cl.exe 14.52, `/O2 /W4`, every file: 0 warnings; the engine headers' nameless unions, C4201, aside), and the
generator leaves out statements no path reaches (they were MSVC /W4's only warning, C4702).

| Step | What | Machine | Worker |
|---|---|---|---|
| 0 | Freeze and re-prove | ~2 h | 0.5 day |
| 1 | Readable pass in the generator (6 sub-steps) | ~1 h each | 4-6 days |
| 2 | The built-in progs image | minutes | 1-2 days |
| 3 | The source switch: QC leaves the tree | ~30 min | 1 day |
| 4 | QC-only tools and tests | ~1 h | 2-3 days |
| 5 | Packaging, Android, Linux | ~1 h | 0.5-1 day |
| 6 | Cleanup passes (open-ended, each its own job) | - | days each |

**0. Freeze and re-prove** (0.5 day). Announce the QC freeze; every QC branch merged or parked (agent/split first).
`QVR_QC_CPP=1 bash build.sh <tree>` (generation ~7 s with the QC compile; a first build of the 821 files ~3 min);
`qc_cpp_compare.py <agent>` (6 scenes, ~15 min) and the whole run_baseline suite in both modes (`QVR_QC_CPP_RUN`,
2 lanes; ~60 min a mode in C++, ~72 with the interpreter, in chunks under 40 min: suite / agrunt 1-99 / agrunt
100+ / console+scripts). 0 differences, or fix the
generator first. Tag the last QuakeC commit `qc-final` (the history keeps QC/).

**1. Readable pass, still generated and re-provable** (4-6 worker days). The generator keeps writing the C++, from the
same compile, so every sub-step is checked by regenerating and running qc_cpp_compare (0 differences) and the
suite's QuakeC-heavy groups. In this order (each relies on the one before):
1. Structured control flow: `if`/`else`/`while`/`do`/`break`/`continue` from the gotos (FTEQCC emits the jumps from
   QuakeC's own statements, so they are structured; a jump that fits no pattern stays a goto). Keep `QCPP_COUNT`
   per block for now (profile and runaway counts stay exact). ~1-1.5 days.
2. Temps to C++ locals: each of a function's temps becomes a typed local (the generator knows each temp's type and
   its uses; a temp whose value must survive a call into code that shares its slot keeps the slot, checked by the
   compare). ~0.5 day.
3. Locals and parameters to C++: parameters as C++ parameters (`OFS_PARM*` only at builtins and at calls from the
   engine through the function table, which gets a generated thunk per function), locals as C++ locals, except the
   functions whose locals keep values between calls (read before written on some path: they keep their global
   slots, named). Recursion then needs no locals stack; `-Olo`'s shared slots go away. ~1-1.5 days.
4. Typed access: fields through a generated edict struct (`ent->v.health`-style, the offsets the field table already
   has), globals as named references (`g::time`), vectors as `vec3` (element order and `OP_MUL_V`'s
   `(a0*b0 + a1*b1) + a2*b2` kept), strings as `string_t` with the helpers. ~1 day.
5. Counting: `QCPP_COUNT` per block goes; `profile` counts per call and time (vr_qcprofile) stay; the runaway limit
   becomes a call-depth and loop-iteration guard. qc_cpp_compare then drops the `profile` total and keeps the state
   hashes. ~0.5 day.
6. Types where provable: `bool` for comparisons that only feed a branch, `int` for whole-number flags and counters
   only where the compare stays 0. Optional; can trail into step 6. ~1 day.

**2. The built-in progs image** (1-2 days). The engine stops reading progs.dat: the generator also writes the image
progs.dat holds (the globals' initial values, the string table, the function, field and global definition tables,
the CRC-equivalent build hash) as C++ data, and `PR_LoadProgs` builds `qcvm` from it (the same structures, so
`ED_ParseEpair`, spawn by classname, `findFunction`, `QVR_FIELD`, saves and MP name lookups work unchanged). Function
table entries call the C++ (today's `qc_table.cpp` binding, without the hash check: there is nothing to mismatch).
The interpreter stays only for a foreign progs (below). Proof: qc_cpp_compare's scenes and saveload.

**3. The source switch** (1 day, ~30 min machine). Commit the generated C++ as source in `Quake/game/` (one file per
old .qc, the same folders: `ad/`, `copper/`, `dwell/`, the hip/rogue/honey files; `qc_funcs.h`, the tables), with
the QuakeC line comments kept above each statement as the history's pointer. What leaves the tree: `QC/` (724 .qc
files, `progs.src`, `QC/build.sh`/`build.bat`), `quakevr/progs.dat`, the vcxproj's `QvrCompileQC` and
`QvrQcCppGenerate` targets and `QvrQcCpp` option, `Misc/cmake/QuakeC.cmake`, the flatpak's fteqcc module,
`vr_qccpp.cpp`'s stub/switch (`vr_qc_cpp`, `vr_qc_cpp_info`, `QVR_QC_CPP_RUN`) and `Quake/vr/qccpp/` (its macros
inlined by step 1 or kept as `Quake/game/game_rt.h`). `Tools/fteqcc/` stays (a foreign mod's progs, the
`qc-final` checkout) but is no longer part of any build. From here a game-code edit is a C++ edit; the generator is
retired (kept in history).

**Saves and progs.dat compatibility.** Saves are by name already (fields, globals and function values: `ED_WriteGlobals`,
`ED_Write`, `ED_ParseEpair`), and the built-in image keeps every name, so saves made before the switch load after it,
and saves made after it load in older builds while the names exist. The save header's `// qvr_save ... progs %04x`
(informational: vr_progs.cpp reads it for the save menu) carries the image's build hash instead of the progs CRC.
progs.dat is no longer shipped (package-quakevr.ps1's allowlist, make_shipped_cache.py); a stale `quakevr/progs.dat`
in a player's folder is ignored (the built-in image is the server progs for the quakevr game). Renaming a QuakeC
field, global or function in C++ later breaks old saves exactly as it would have in QuakeC: renames that matter get
an alias in the name tables.

**Mods.** AD, Copper, Dwell, Quoth and the mission packs are compiled into our progs today, so they convert with it
(their spawn remaps, `ad_`/`cu_`/`dw_`, stay in the tables). Their folders already refuse a progs.dat/csprogs.dat; map
packages with a progs stay refused. A different progs (`-game <mod>`, the `game` command, a folder with its own
progs.dat above quakevr) keeps the interpreter for a release or two, VR gameplay off as today (checkGameCode's
warning), then the interpreter goes (decision for him then). CSQC: unchanged (the client VM stays for a mod's
csprogs.dat; ours has none).

**4. QC-only tools and tests** (2-3 days). By kind:
- *The QC tests* (191 `*_test.qc`): converted with the rest (they are QuakeC); they stay started by the same impulses
  and console commands and print the same verdicts, so the ~100 test scripts under `Misc/quakevr` and the suites run
  unchanged. `QC/test_numbers.txt` moves to `Quake/game/test_numbers.txt` (qvr_checks test_numbers, TESTING.md).
- *Source checks* (Tools/qvr_checks): `qc_compiles`, `progs_format` and the QC precedence check retire (no QuakeC);
  `cvars_qc`, `test_numbers`, `canonical` (the QC helper rules) re-pointed at `Quake/game/` (the generated names keep
  QuakeC's identifiers, so their patterns mostly carry over).
- *Generators that read QuakeC:* `Misc/trenchbroom/fgdgen.py` (spawn functions and their comments) reads the C++
  files or the function table; data scripts that read QC constants or tables (agammo_table.py, monsters_data.py,
  groups_data.py, cvar_inventory.py, the check_*_entities.py, dwell_data.py) get their regexes re-pointed; each is
  checked by running it once.
- *Importers that write QuakeC* (ad_import.py, copper_import.py, qc_import.py): their imports are done; retired
  (2026-12-22, kept in history: [QUAKEC_MIGRATION.md](QUAKEC_MIGRATION.md) 10.1). ad_monsters_gen.py keeps the engine's
  lists only.
- *Engine bytecode tools:* `vr_qcexec_bench`/`_run`/`_stats`/`_fuse`, `traceon`, `vr_blowline_dump` and the
  interpreter's fused instructions leave with the interpreter (or stay for foreign progs until it goes); `profile`,
  `vr_qcprofile`/`profile_qc` and `vr_qcexec_time` keep working on the C++ (they already measure it).

**5. Packaging, Android, Linux** (0.5-1 day). Android builds the game files into libquakevr.so (today's CMake
`QVR_QC_CPP` path becomes the default; no staged progs.dat); the Linux CMake and the flatpak lose the QuakeC step;
the release scripts drop progs.dat. Proof: a Quest release APK boots e1m1 and a save from beta6 loads; the release
smoke tests.

**6. Cleanup passes, after the switch, one job each, in this order** (each kept exact by the suite and
`vr_bench_statehash` scenes while it can be): (1) dead code: functions no table, map or call reaches (the spawn census
and the function table list them), mostly from the embedded mods; (2) builtins called as plain C++ functions (no
`OFS_PARM` marshalling, `G_FLOAT` reads gone); (3) the ~138 `findFunction` call sites, 398 `QVR_FIELD` bindings and
~40 global bindings become direct C++ references; (4) the edict index hooks folded into field setters; (5) hand ports
of hot paths where profiles say so (agpose-style); (6) a C++ test registry beside the impulses; (7) the game code as a
hot-reloadable module (a DLL on PC: the state lives in the engine's globals and edicts, so a reload swaps code only).

## 7. Tonight's runbook (qcprep, 2026-11-29)

Everything below runs from a frozen tree on one branch; each line is one call (`<a>` the kit worktree's name; the
driver is `Misc/quakevr/qc_convert/qc_convert.py`, its stages print `qc_convert <stage>: PASS|FAIL (why)`). Builds and
suite chunks go in the background (`nohup timeout 1500 ...`, poll); everything else stays under 13 min a call.
Rollback for every step: the step's commit is the unit; `git revert` it (or reset the branch to the step before:
the generated output is a build output until step 3, so steps 0-2 never touch the committed game code).

**Tools ready (agent/qcprep):**
- `qc_convert.py <a> gen [--passes flow]`: FTEQCC `-cppout` with the vcxproj's own flags into build/qccpp (raw copy
  in build/qccpp_raw), then the readable passes, then `test_registry.py` (fails if a test lacks its C++). ~10 s.
- `qc_convert.py <a> build`: `QVR_QC_CPP=1` kit build (Release): the QuakeC compile, the image (qc_image.cpp), and
  the generated files (a whole recompile after a pass: ~4-6 min with other workers running).
- `qc_convert.py <a> compare [scene...] [--no-profile]`, or `qc_cpp_compare.py <a> [scenes] [--builtin]
  [--no-profile] [--control]` direct (6 scenes ~15 min: split in two calls of 3).
- `qc_convert.py <a> smoke`: 41 run_baseline cases (agrunt 1-32, arena 1-6, arena_perks 1-3) in both modes,
  compared case by case (~4 min a mode at 2 lanes).
- `qc_convert.py <a> suite suite|agrunt1|agrunt2|consc --mode 0|1`: one chunk (27-34, 8-10, 11-12, 13-17 min), the
  results in scratch/qc_convert/results/<chunk>_<mode>/results.tsv; `qc_convert.py <a> verdict` compares every chunk
  in both modes and writes scratch/qc_convert/verdict.txt.
- `qc_convert.py <a> fast --passes <list>`: gen + build + compare (e1m1, hip1m1, arena_wave6) + smoke: the check after
  each readable sub-step (~25-30 min).
- `qc_passes.py <dir> --passes flow|nocount [--check]`: the readable passes over generated C++ (section 6 step 1).
- `qc_image.py`, `vr_qc_builtin_progs`: the built-in progs image (step 2). `test_registry.py`: step 4's registry.
- `qc_switch.py <tree> [--apply]`: step 3's file moves and edit list (prints the plan without --apply).

**Step 0, freeze and re-prove (~2 h machine).** After his last QuakeC push: merge next, then
`qc_convert.py <a> gen` (no passes) -> `build` -> `compare e1m1 hip1m1 saveload`, `compare combat_48 arena_wave6
bots_dm4` -> `suite suite --mode 1`, `--mode 0`, then agrunt1, agrunt2, consc each in both modes -> `verdict`.
Pass: compare 6/0; verdict 0 differences, or only the known flaky cases (section 4: flash_grab, reload's count,
agrunt_206, ragdoll_guard; bots_dm4/combat_48 rerun with `--control` first: below), each rerun 3 times per mode.
Then `git tag qc-final`.

**Step 1, readable pass (machine ~30 min a sub-step with `fast`).** Ready and proven on today's output:
- 1.1 `flow`: 24,794 functions structured (for/if/else/else if, break/continue); 933 jumps fit no pattern and stay
  gotos (0.6% of the ~150,000); every QCPP_COUNT kept, so the `profile` totals stay exact. 3 s over 821 files; the
  engine built warning-free with it; compare e1m1, hip1m1, saveload equal including the profile totals (3/0).
  Run: `qc_convert.py <a> fast --passes flow`.
- 1.5 `nocount`: drops QCPP_COUNT (no runaway limit, `profile` and thinkcost() read 0: vr_armedgrunt_lod_test reads
  thinkcost, so it fails by design); compare with `--no-profile`. Written, not yet built: run it after 1.2-1.4 or
  decide the runaway guard first.
- Not written: 1.2 temps to C++ locals, 1.3 locals/parameters as C++ (thunks in the function table), 1.4 typed
  fields/globals/vec3, 1.6 bool/int. They need the macros in qccpp_rt.h to take values instead of global offsets
  (QCPP_VADD(c,a,b) indexes qg[]), so they belong in the generator (qcc_cpp.c: it knows each temp's type and
  lifetime) rather than in a text pass; qc_passes.py's tree (nodes, labels, refs) is where a text pass would go.
Pass for each: `fast` PASS (compare 3/0, smoke 0 differ); at the end the whole compare 6/0.

**Step 2, the built-in image (minutes).** Ready behind a flag: the QvrQcCpp build writes qc_image.cpp (progs.dat's
16.5 MB as words, `QvrQcCppImage`, python), `vr_qc_builtin_progs 1` (or `QVR_QC_BUILTIN_PROGS=1`; Debug > Profiling)
makes PR_LoadProgs take the server's progs.dat for the quakevr game from it (not CSQC, not a -game folder); the bytes
and CRC are progs.dat's, so saves, MP and name lookups are unchanged; `vr_qc_cpp_info` says which. Proof:
`qc_cpp_compare.py <a> e1m1 saveload bots_dm4 --builtin` (the C++ side loads the image). At the switch: default 1 and
the file path only for a foreign progs; later the image can drop the statements (only the interpreter needs them).

**Step 3, the source switch (~30 min).** `qc_switch.py <tree>` (plan), then `--apply` (copies build/qccpp to
Quake/game/<qc path>.cpp, qccpp_rt.h -> Quake/game/game_rt.h, test_numbers.txt -> Quake/game; QC/, QuakeC.cmake,
fteqcc.json and progs.dat moved to F:/QVR-Parked/qc-final/<tree>, the removals staged with git add -A: nothing
deleted), then the 23 listed edits by hand (vcxproj targets and items, CMake, vr.cmake, Android, flatpak, tarball,
release scripts, qvr_checks, fgdgen, tests_for, vr_qccpp.cpp). Pass: build, compare's state hashes against the
step-2 build (vr_bench_statehash scenes; the `profile` totals if nocount was not applied), smoke.

**Step 4, tests and tools (~1 h machine).** `test_registry.py <tree>`: 766 numbered tests over 62 dispatchers, the
192 *_test.qc files each mapped to its generated .cpp, 47 impulse tests, 0 missing: the tests convert with the rest and
keep their impulses, cvars and verdict lines (proof: the smoke set, 41 of them, equal in both modes). The registry
(qc_tests.inc, QVR_QC_TEST/QVR_QC_IMPULSE_TEST rows) is generated, not yet wired into an engine command: tonight, a
`vr_tests [filter]` list in vr_qccpp.cpp (Debug > Tests) from it. qvr_checks re-pointing: qc_switch.py's edit list.

**Step 5, packaging (~1 h).** The edit list's Android/flatpak/tarball/release lines; proof a Quest APK boots e1m1 and
a beta save loads; the release smoke tests.

**The bots_dm4/combat_48 flake.** Not found tonight: both passed `--control` 2/2 here (the interpreter against
itself, full-priority runs); the qc2cpp4 failures were in low-impact runs. Rerun a failing scene with `--control`
before blaming a step; if the interpreter differs from itself, it is the scene.

## 8. Progress (qcconv1, 2026-11-29: steps 0 and 1)

**Step 0, freeze and re-prove.** QuakeC is frozen from `qc-final` (a local tag on agent/qcconv1's base, 698a62d22:
no QC/ change since; tags are not pushed). Results: compare 6/0 (e1m1, hip1m1, saveload, combat_48, arena_wave6, bots_dm4, the profile totals equal); the whole
run_baseline suite in both modes (327 cases: suite 47, agrunt 96 + 138, console+scripts 46; 2 lanes; mode 1 ~62
min, mode 0 ~68): 325 the same, 2 differing once, both in the interpreter's run (reload_front 33/1 against 34/0,
agrunt_65 5/1 against 6/0) and both flaky by the 3-run rule: agrunt_65 failed once in each mode in 3 reruns a
mode (r1 mode 0, r2 mode 1), reload_front ("reload's failure count", section 4's list) passed 3/3 in both after
its one interpreter failure. Verdict: equal.

**Step 1, the readable pass, in the generator** (Tools/fteqcc/qcc_cpp.c; Tools/fteqcc/README.md has how to build
fteqcc64.exe, its hash per sub-step). Each sub-step: regenerate, build, `qc_convert.py qtune fast --passes flow`
(compare e1m1, hip1m1, arena_wave6, and the smoke set, 38 cases, in both modes), commit. The generated C++ is a build
output (build/qccpp) until step 3. What each sub-step writes, and what keeps it exact:

| Sub-step | What the C++ gets | Kept exact by | fast |
|---|---|---|---|
| 1.1 | structured control flow: the build runs `qc_passes.py flow` (for/if/else/break/continue; 936 jumps stay gotos); conditions without double negations | statement for statement (a text pass over the gotos) | PASS 10.3 min |
| 1.2 | each frame slot (parameters, named locals, locked and global-area temps) a C++ local named after its def (`yaw`, temps `t0`, vectors `glm::vec3 v0`); parameters copied from OFS_PARM* in the declarations; no locals stack (QCCpp_EnterFrame/LeaveFrame) | a slot read before written on a path starts from the VM's slot (2,904 locals: mostly FTEQCC's `a && b` temps); a function whose local array FTEQCC's ArrayGet/ArraySet reach by slot keeps the global slots (16) | PASS 10.8 min (profile totals equal) |
| 1.3 | temps folded into the expressions that read them (202k): `a = (yaw - E(G->self)->angles.y) * 0.0174532924f;` | pure writes, one read in the same block, nothing between writes what they read, dead after; same operations in the same order, no FMA | PASS 10.0 min (profile totals equal) |
| 1.4 | `G->name` (qc_globals.h: a struct over the globals), `E(e)->name` (qc_fields.h: over an edict's fields), vectors `glm::vec3`, ADDRESS+STOREP as `QSETF/QSETI/QSETV3(e, fld::f, s, v)`, OFS_RETURN/OFS_PARM* by name | members at their QuakeC offsets (layout checked); QSET* run the world check and the edict index's watch and store hooks as the VM; a scalar return writes one slot, a vector or an operand without a def the VM's three (FTEQCC's ArrayGet* of a vector array is declared float and returns a vector: found by the compare) | PASS 10.2 min (profile totals equal) |
| 1.5 | `bool`: an IF on a comparison tests it as it is (`if (f < 0.0f)`), a temp whose writes are all comparisons and reads all truths is a `bool`; `int`: none (no whole-number-only float proven) | a comparison's 0 or 1 has the same truth as its bits | PASS 10.1 min (profile totals equal) |
| 1.6 | `QCPP_COUNT` once at a function's entry and once a loop iteration (the straight-line block there), not per block | those statements surely run: the runaway limit is never reached sooner than in the VM (a first try counting a whole function per call hit it in arena_5: ArrayGet* searches are hundreds of statements, a call runs a few); `profile`/thinkcost()/instr_total read these lower counts (e1m1's 18 armed grunts: 89 instr/grunt/frame against the VM's 587; vr_agrunt_test 226 passes) | PASS 10.1 min (`--no-profile` from here) |
| 1.7 | calls as expressions: `f = QBUILTINF(s, qb::cos, a);`, `QCALL`/`QCALLD` (untyped and function values) with their arguments; immediates as `QSTR(ofs, "text")` and `glm::vec3(0.0f, 0.0f, 1.0f)`; copies in their source's kind; dead temp stores dropped | the arguments written to OFS_PARM* in order at the call (no argument reads a parameter, nothing between the VM's stores and the call changes what they read; a nested call only beside plain locals); the return value only into the statement right after, beside locals and constants; a return never takes a call | PASS 10.1 min |
| 1.8 | typed signatures: `float VR_AG_Walk (float yaw, float d)`, called `QC(s, qc::VR_AG_Walk, yaw, d)` (`QCN`: fewer arguments, the rest from their slots); `qct::f` thunks for the function table | arguments exactly the parameters' types (static_assert); credit, xstatement, argc as QCPP_CALL; the value also left in OFS_RETURN; QuakeC-to-QuakeC calls no longer write OFS_PARM* | PASS 10.0 min |

**After step 1** (merged with origin/next, 7526cc96a): compare 6/0 (state hashes; `--no-profile`: the counts are step 1.6's); the whole run_baseline
suite in both modes, 327 cases, 0 differ (suite 47, agrunt 96 + 138, console+scripts 46; mode 1 55.4 min, mode 0 53.0
min at 2 lanes). Verdict: equal.

How the C++ reads after step 1 (VR_AG_StepDir, which the armed grunts' walk calls each move; before it was 75 lines
of `QCPP_COUNT`, `F(l_x)` slots, temps and gotos):

```cpp
float VR_AG_StepDir (float yaw)
{
	QCPP_ENTERF(19888);
	float t1 = F(86964); // (read before written on a path: the VM's slot)
	float a, f, s, t0;
	QCPP_COUNT(2, 649881);
	// if(cvar_hget(cvarh_vr_agrunt_speed_back) == 1 && cvar_hget(cvarh_vr_agrunt_speed_strafe) == 1)
	t0 = QCALLDF(649882, I(1305), G->cvarh_vr_agrunt_speed_back) == 1.0f;
	if (QI(t0))
	{
		t1 = QCALLDF(649886, I(1305), G->cvarh_vr_agrunt_speed_strafe) == 1.0f;
	}
	if (t0 && t1)
	{
		// return 1; // (exactly: its steps as before)
		F(OFS_RETURN) = 1.0f; QCPP_LEAVE(649890); return F(OFS_RETURN);
	}
	// float a = (yaw - self.angles_y) * 0.017453292;
	a = (yaw - E(G->self)->angles.y) * 0.0174532924f;
	// float f = cos(a);
	f = QBUILTINF(649895, qb::cos, a);
	...
```

**The runtime** (Quake/vr/qccpp/qccpp_rt.h): `QCPP_ENTERF`/`QCPP_LEAVE` (QCCpp_EnterFrame/LeaveFrame in
vr_qcexec.c: the VM's entry and exit without the locals stack), `QI`/`QF` (bit casts), `QV`/`QSETV`/`qdot`/`qveq`
(vectors as glm::vec3), `G->` (qc_globals.h's struct over the globals), `E(e)->` (qc_fields.h's struct over an
edict's fields), `QSETF/QSETI/QSETV3` (a field store with its ADDRESS: world check, the edict index's watch and store
hooks), `QSTR` (a string immediate with its text), `QC`/`QCN` (a typed call: credit, xstatement, argc, then the
call), `QCALL*`/`QBUILTIN*`/`QCALLD*` (an untyped, builtin or function-value call with its arguments as values).

**What changed in behaviour (all within the VM's semantics):** the locals stack is gone in C++ mode (a frame is the
C++ function's own; recursion is the C++ stack); `profile`, thinkcost() and instr_total count a call's statements and
each loop iteration's (not each statement run), and the runaway limit is checked on those counts (loops; recursion
by MAX_STACK_DEPTH); a float return leaves OFS_RETURN+1/+2 alone (the VM copies the next two slots there: nothing reads
them); typed QuakeC-to-QuakeC calls no longer write OFS_PARM* (only builtins and function values read those: a builtin
reading a parameter it was not passed would see another value than the VM's; none does in the proof). The 2 functions
whose slots fit no frame (VR_Melee_Show, one in vr_agarmor.qc) keep the global slots and the locals stack.

Open for the next steps: temps reused for unrelated values share one C++ local (web splitting would type them apart);
`&&`/`||` chains are still FTEQCC's logic-op form; untyped builtin calls write OFS_PARM* (step 6's plain C++
builtins); the statement numbers in calls (`QC(649922, ...)`) are only for PR_RunError's trace.

**qcconv2 (2026-11-29): idiomatic and fast, still proven equal.** Generator (qcc_cpp.c), runtime (qccpp_rt.h,
vr_qccpp.cpp, vr_qcexec.c) and three new text passes (qc_passes.py `andor`, `switch`, and `retfold` inside `andor`;
the QvrQcCpp build runs `flow,andor,switch`). Each sub-step `qc_convert.py qtune fast --passes flow,andor,switch
--no-profile`: compare e1m1, hip1m1, arena_wave6 3/0 and the smoke set in both modes.

| Sub-step | What the C++ gets | Kept exact by |
|---|---|---|
| 2.1 calls and returns | typed functions return their value in C++ (`return QRET(t0);`: the value, then the exit) and are called as themselves (`t0 = d * qc::VR_AG_Speed();`); no OFS_RETURN self-copies; no statement numbers, argc or profile credit in calls | the table's thunks (`qct::`) store the value to OFS_RETURN for the engine and function values (a void function's OP_DONE copy too); a typed call whose value a later statement of its block reads from OFS_RETURN stores it there (6,016 sites); a void function with a `return x;` (FTEQCC's ArrayGet* are declared void) keeps the VM's OFS_RETURN copies, and its callers read them (found by the compare: zeroing them broke every precache) |
| 2.2 entries, exits, counts | `QCPP_ENTERF(fn, n)` / `QCPP_LEAVE()` inline (the VM's stack frame: depth, xfunction), n the entry's count; loops `QCPP_LOOP(n)` (the runaway check) | instr_total and thinkcost() keep the per-call counts (one add); the `profile` credit, vr_qcprofile's times and Tracy's zones go through the interpreter's hooks only while a profiler runs (`qcpp_slow`, latched per outermost call by `QCCpp_SlowPath`) |
| 2.3 builtins | every builtin through `qcpp_builtins[fn]` (its engine function, bound at the progs check; `= #0` builtins like cvar_hget are builtins now, not function-value calls: 4,357 of those); 13 hot ones as C++ functions on values, `qbi::cvar_hget(h)`, `qbi::vlen(v)`, `qbi::max_(0.0f, x)`, sin/cos/sqrt/floor/ceil/fabs/rint/normalize/min/random (14,000+ sites) | each `qbi::` is its PF_* exactly (the same double steps); the slow path keeps PR_CheckBuiltinExtension's developer warning (an extension builtin is bound straight; the "check before calling" warning shows only under a profiler); `qbi::` calls write no OFS_PARM* (as typed calls since 1.8) |
| 3.1 `andor` | FTEQCC's `t = a; if (t) { u = b; } (t && u)` back to `if (a && b)` (2,225) | only when t's bit test is its float test (a comparison, a `!`, a bool) and t's and u's values are dead after (a later write on every path, in text order, nothing jumping; `dead_after`) |
| 3.2 `switch` | chains comparing one load with three or more whole-number constants (`self.sounds`, `self.impulse`, `self.weapon`...) become `switch (qcpp_case(x))` (170 chains, 923 cases) | `qcpp_case` is x as an int only when x is exactly that whole number (a fraction, NaN, out of range: the default arm); no `break` in an arm; x a pure load |
| 3.3 `retfold` | `F(OFS_RETURN) = qbi::sin(a); t0 = F(OFS_RETURN);` -> `t0 = qbi::sin(a);` (1,711) | a side-effect-free builtin, read once by the next line, nothing reading OFS_RETURN after it before the next call |

How VR_AG_StepDir reads now (qcconv1's form above):

```cpp
float VR_AG_StepDir (float yaw)
{
	QCPP_ENTERF(19888, 2);
	float a, f, s, t0;
	// if(cvar_hget(cvarh_vr_agrunt_speed_back) == 1 && cvar_hget(cvarh_vr_agrunt_speed_strafe) == 1)
	if (qbi::cvar_hget(G->cvarh_vr_agrunt_speed_back) == 1.0f && qbi::cvar_hget(G->cvarh_vr_agrunt_speed_strafe) == 1.0f)
	{
		// return 1; // (exactly: its steps as before)
		return QRET(1.0f);
	}
	// float a = (yaw - self.angles_y) * 0.017453292;
	a = (yaw - E(G->self)->angles.y) * 0.0174532924f;
	// float f = cos(a);
	f = qbi::cos(a);
	// float s = sin(a) * max(0, cvar_hget(cvarh_vr_agrunt_speed_strafe));
	t0 = qbi::sin(a);
	s = t0 * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_agrunt_speed_strafe));
	...
	return QRET(qbi::sqrt((f * f) + (s * s)));
}
```

**Speed (qcconv2, against next's fused VM, `vr_qcexec_fuse 1`):**

PC: ThinLTO, `run.sh --exclusive`, `vr_qcexec_time` (QuakeC's time a frame, builtins included), 6 rounds ABBA of 4
blocks of 240 frames in one run (both modes compute the same fight), scratch/qc2_bench.py:

| Scene | Interpreter ms/frame (median) | C++ ms/frame (median) | Speed-up (medians) | Per round (median, min-max) | qc2cpp3 (mechanical C++) |
|---|---|---|---|---|---|
| hip1m1 fight (skill 2, 69 woken) | 0.760 | 0.533 | x1.43 | x1.42 (1.15-1.48) | x1.18 |
| combat_48 (vrfiringrange) | 0.853 | 0.657 | x1.30 | x1.30 (1.22-1.41) | x1.14 |
| bench_armed_mix32 | - | - | not steady | - | - |

(bench_armed_mix32: its fight is over within the first block, 0.75-0.89 ms then ~0.008 ms a frame in both modes, so
no interleaved medians; its first blocks gave 0.83 vs 0.37 and 0.75 vs 0.32 ms, not comparable.)

Quest 3 (release APK built with QvrQcCpp=1, this branch's test progs, unworn, `-unattended`, no prox_close;
questframe's hip1m1 fight, 69 woken, re-woken each block; 2 launches x 16 blocks of 432 frames, `vr_qc_cpp` 0/1
ABBA; perf CSV, scratch/qq/q2_ab.py medians of the blocks):

| Launch | Mode | ev_qc mean / p99 ms | CPU busy med / p90 / p99 ms | period p90 ms | late % |
|---|---|---|---|---|---|
| 1 | interpreter | 4.51 / 10.47 | 10.16 / 11.75 / 18.46 | 16.58 | 1.46 |
| 1 | C++ | 3.84 / 7.83 | 9.51 / 10.99 / 16.05 | 16.45 | 1.25 |
| 2 | interpreter | 3.84 / 5.39 | 9.62 / 10.83 / 12.85 | 16.14 | 0.12 |
| 2 | C++ | 3.29 / 5.72 | 9.03 / 10.08 / 12.99 | 15.84 | 0.35 |

So QuakeC's own time on the Quest is ~15% lower (x1.17 in both launches) and the frame's CPU busy median ~0.6 ms
lower; late frames are within the blocks' noise (a few frames). qc2cpp3's mechanical C++ was x0.99 there: the
gain is this step's (values in C++, no per-call bookkeeping, builtins straight). Found on the headset: Android's clang
assumes strict aliasing, and the generated code stores a field as bits and reads it as a float; the melee history
index was read stale after its increment (ArrayGet*mh_hfar out of bounds within a second of `vr_qc_cpp 1`):
the generated files now build with `-fno-strict-aliasing` off MSVC (vr.cmake; clang-cl does not assume it).

**What changed in behaviour (within the VM's semantics):** OFS_RETURN after a typed C++ call holds the callee's value
only where a reader needs it; OFS_PARM* are not written for `qbi::` builtins; xstatement is no longer set per call
(PR_RunError's trace names the functions, its statement numbers are stale); `profile` counts C++ functions only while a
profiler runs (vr_qcprofile 1, vr_profile_detail 2, a Tracy build). None of these is game state (the compare hashes every
field of every edict).

**Also fixed:** the QvrQcCpp items passed `/Fa` and clang-cl wrote an assembly listing for each generated file (12 GB in
Build-ironwail/x64/Release, every build): the items now have no listing (vcxproj). qc_passes.py leaves qc_image.cpp alone
(qcconv3's note: its timestamp decides the image's rebuild).

**Not done (open):** general web splitting of reused temps (the andor pass checks liveness itself; a temp reused for
another value keeps one C++ local); `int` for whole-number flags (none proven; floats compare as the VM's); more
builtins as C++ functions (traceline, findradius, makevectors: they write several globals, a cleanup job each);
frame-macro state functions are already compact (QCPP_STATE).
## 9. The C++ default and the VM's removal (qcconv3, 2026-11-29: steps 2 and 5; the plan for the interpreter)

**Step 2 done: the built-in image is the default.** The C++ build (`QvrQcCpp` now 1 by default in the vcxproj; the
interpreter build is `/p:QvrQcCpp=0` or `QVR_QC_CPP=0`) loads the server's progs for Quake VR's game from the engine
(`vr_qc_builtin_progs` and `vr_qc_cpp` both default 1 there): no progs.dat is read. The image is used unless a mod's
own progs.dat sits above the quakevr folder in the search path (`-game quakevr -game <mod>`, a map package allowed one):
that one still loads from the file and runs in the interpreter, VR gameplay off, as before. A progs.dat below quakevr
(id1's or a mission pack's pak, found once quakevr has none) is ignored. The client's CSQC probe of progs.dat
(host.c) is refused for Quake VR's game (ours has no CSQC: it read the whole file).

**Stripped image** (`qc_image.py`): 16,589,846 -> 3,619,078 bytes (the exe's .rdata). The statements (13.4 MB) are
left out except statement 0, every function's first, and the statements with an operand that is a frame function's
global or holds a ".mdl" string: what vr_mdldequant.cpp's progs loops read (29,373 of 840,046 kept, renumbered, each
function's first_statement moved with it). Proof: `vr_mdl_dequant_check` gives the same 810 loops and the same numbers
for every model from the image as from progs.dat. Kept whole: strings (1.3 MB), functions (0.9), global defs (0.5),
field defs, globals (0.35): saves (by name), MP, spawn by classname, `findFunction`/`QVR_FIELD` and the engine's name
lookups read them unchanged. `--full` writes progs.dat whole (the interpreter can run it).
- `qcvm->nobytecode` (the stripped image loaded): QCExec_Run runs only the C++ (vr_qc_cpp 0, `vr_qcexec_bench`,
  `vr_qcexec_stats` included; a function without C++ is a PR_RunError naming it), PR_RunError prints no statement (the
  C++'s xstatement numbers are progs.dat's), the C++ match check compares the tables, not the statements' hash.
- vr_qc_cpp 0 at a map load takes progs.dat from the file (the interpreter needs its statements): `QVR_QC_CPP_RUN=0`
  suites and qc_cpp_compare's interpreter side keep working in a development tree, where the build still writes
  progs.dat. Set during a map, the C++ keeps running until the next load.
- The CRC is progs.dat's (`qcpp_image_crc`): the save header's `progs %04x`, the server's welcome line and the save
  menu's build note are unchanged. The QC flavour is in the exe (`qvr-qc-flavour:tests|release`, vr_qc_cpp_info).
- The game folder is found by `quakevr/data/weapons.txt` as well as progs.dat or pak0.pak (COM_HasVRGameData:
  COM_AddExeBaseDir, COM_AddVRGameArg, VR_GameDirectoryRoot), so an install without progs.dat is still Quake VR's.

**Step 5 (packaging) done for Windows and Android; Linux at step 3.**
- Windows: the release build's flavour follows `/p:QvrReleaseVersion` (make_release.ps1) or `/p:QvrQcNoTests=1`
  (`-DQVR_NO_TESTS` to both FTEQCC runs; `build/qc_flavour.txt` makes a switch compile progs.dat and the C++ again).
  package-quakevr.ps1 ships no progs.dat and refuses an exe whose built-in flavour is not the one asked for;
  `-Interpreter` packages the interpreter build as before. make_shipped_cache.py copies progs.dat only if present.
- Android: `QVR_QC_CPP` on by default (build_native.sh, vr.cmake on Android), qc_image.cpp linked; check_apk.sh checks
  the game code is built in, and for a release its flavour is `release` (build the PC engine with
  `/p:QvrQcNoTests=1` first: the APK takes build/qccpp from it).
- Linux/flatpak: stays the interpreter build with progs.dat (vr.cmake's default OFF off Android). The flatpak's FTEQCC
  is the upstream pin with fte32.patch, without `-cppout`; step 3 commits the generated C++ as source, which removes
  the generation step everywhere, so Linux switches then with no FTEQCC at all (QuakeC.cmake, the fteqcc module, the
  tarball's progs.dat go with it: qc_switch.py's edit list).

**The VM's removal (his decision: no progs.dat loading at all).** What the engine calls into the VM today, and what
each becomes with only the C++ game code. "The VM" is two things: the progs data (qcvm_t's globals, edicts, strings,
field and global defs, function table: the C++ works on them, saves and MP read them) and the interpreter (statements
and the loops that run them). The data stays (from the built-in image, later from generated tables); the interpreter
goes.

| Engine side | Uses today | With only the C++ |
|---|---|---|
| `PR_ExecuteProgram(fnum)` | 134 calls in 64 files (think/touch/blocked, spawn, client hooks, vr_*.cpp calling QC by function number) | stays as the one entry: profile/perf wrappers, then `qcpp_progs.functions[fnum].fn()` (VR_QCCpp_Run's body); no `vr_qc_cpp` test, no fallback. Later (cleanup 3) direct C++ calls |
| `PR_ExecuteProgramRun`, `PR_EnterFunction`/`PR_LeaveFunction`, the original loop (pr_exec.c ~350 lines) | the interpreter | removed; `QCCpp_EnterFrame`/`LeaveFrame` keep the depth, xfunction, the trace stack for PR_StackTrace |
| vr_qcexec.c + vr_qcexec_loop.inc (1,166 lines: goto/switch loops, fused pairs, `vr_qcexec*`, `vr_qcexec_bench/_run/_stats/_fuse`, qcstats) | the fast interpreter and its tools | removed; QCExec_Builtin (the builtin call: argc, PF_*) moves to vr_qccpp.cpp; `vr_qcexec_time` and `vr_qcprofile` stay (they time the C++) |
| `qcvm->statements`, `qx_fused`, `functionsizes`, `traceon`/`traceoff`, PR_PrintStatement | interpreter, error trace, profile sizes | removed; PR_RunError prints the function stack only (already so with the image) |
| `PR_LoadProgs` (file, 16-bit widening, version/CRC checks, byte swaps) | server progs.dat, CSQC | builds qcvm from the built-in tables only: no COM_LoadHunkFile, no 16-bit path, no foreign progs; the image's statements section dropped (`numstatements` 0) once vr_mdldequant has its own table |
| CSQC (`cl.qcvm`: host.c's csprogs.dat/progs.dat probe, CSQC_DrawHud/DrawScores in sbar.c, gl_screen.c, cl_main.c: 28 lines) | mods' CSQC (ours has none) | removed with the client VM; `PR_SwitchQCVM` (136 uses) collapses to the server VM (later a no-op macro, then gone) |
| Foreign progs (`-game <mod>` with its own progs.dat, map packages with one: vr_maps_allow_progs) | interpreter, VR gameplay off | refused with a console line ("Quake VR runs only its own game code"); vr_maps_allow_progs and its menu row retire; Dwell/AD/Copper are built in already |
| `ED_*` (Alloc/Free/Parse*/Write*/FindField*/FindFunction/FindGlobal/FieldAtOfs/GlobalAtOfs), `PR_GetString`/`PR_SetEngineString`/`PR_AllocString` (~650 uses) | the data layer | unchanged (they read qcvm's tables, which the image fills); cleanup 3 replaces the name lookups with generated references |
| builtins table (`pr_builtins`, PR_InitBuiltins, PR_PatchRereleaseBuiltins, PR_EnableExtensions; 124 PF_* in pr_cmds.c, vr_builtins*.cpp/inc) | QC's calls into the engine | stay, called through `QBUILTIN*` (OFS_PARM marshalling) until cleanup 2 makes them plain C++ calls; the extension probe (checkextension) answers from the same list |
| vr_mdldequant.cpp (stateOf, buildQcLoops: scans the statements) | the image's kept statements | the generator writes the table it needs (each function's frame/next and the model/frame-function globals it names), then the image keeps no statements |
| vr_qccpp.cpp (`vr_qc_cpp`, `vr_qc_builtin_progs`, `QVR_QC_CPP_RUN`, `QVR_QC_BUILTIN_PROGS`, boundProgsCheck's hash) | the switch | removed: the C++ is the game (qc_switch.py's edit for it); `vr_qc_cpp_info` becomes a build line (image CRC, flavour) |
| progs.dat as a marker (common_basedirs.c, vr_gamedir.cpp, vr_progs.cpp's checkGameCode) | finding the install, the game-code check | data/weapons.txt (done here); checkGameCode says "built into the engine" (done) and loses its file branch |
| `qcvm->crc` | save header, welcome line, dequant cache key | the image's CRC (done), later the game module's build hash |
| Tools: qc_cpp_compare.py, qc_convert.py compare/smoke/suite mode 0, Misc/quakevr profile_qc's interpreter side, traceon tests | the proof | retired after the last comparison (the scenes stay as vr_bench_statehash baselines) |

**The patch, in order** (each a commit that builds and passes the smoke set; the interpreter build is gone after the
first, so take the last both-modes suite before it):
1. Step 3 (qc_switch.py `--apply` + its 23 edits): Quake/game is the source, QC/ and the generator leave the build,
   vr_qccpp.cpp's switch goes, Linux/flatpak switch (no FTEQCC). The image is generated from the committed tables.
2. Interpreter out: pr_exec.c's loop, vr_qcexec.c/_loop.inc, `vr_qcexec*` cvars and commands (their menu rows:
   Debug > Profiling; vr_menu_path_check), traceon; PR_ExecuteProgram dispatches to the table; QCExec_Builtin to
   vr_qccpp.cpp. ~1,600 lines removed.
3. Loading out: PR_LoadProgs builds qcvm from the image only; the file, 16-bit and foreign-progs paths go; a mod's own
   progs.dat is refused with a console line; vr_maps_allow_progs retires; host_cmd.c's mod list stops treating
   progs.dat as a mod marker for quakevr.
4. CSQC out: cl.qcvm, host.c's probe, the CSQC_* hooks in sbar.c/gl_screen.c/cl_main.c; PR_SwitchQCVM's client side.
5. vr_mdldequant's table from the generator; the image's statements section empty; qcvm->statements and nobytecode go.
Proof for each: the build, the smoke set, saveload, `vr_bench_statehash` scenes against step 3's hashes; at the end the
whole run_baseline suite once.

## 10. Progress: step 3, the source switch (qcswitch, 2026-11-29)

**Done: the game code is C++ source; QuakeC, FTEQCC and the generator are out of the tree.** The C++ was generated one
last time from QC (FTEQCC `-cppout`, `qc_passes.py flow,andor,switch`, the image by `qc_image.py`) and committed as
written, by `Misc/quakevr/qc_convert/qc_switch.py --apply` (in the history with the other conversion tools): first
from origin/next 058e419e7 (the suites below), then again from bbc88b192, whose weaponfix had changed QuakeC once more
(WeaponInst_Owned's AD-upgrade guard, vr_ad_test 226), the hand guards re-applied. The last QuakeC is origin/next
bbc88b192's `QC/` (`git show bbc88b192:QC/<file>`).

What moved where:

| Before | After |
|---|---|
| `QC/<path>.qc` (727 files, 425k lines with progs.src and the build scripts) | `Quake/game/<path>.cpp` (708 files: one per QuakeC file in progs.src; FTEQCC's units of one file, split at each `#include`, joined; their `g::`/`fld::`/`qb::` offsets merged) |
| build/qccpp's `qc_funcs.h`, `qc_globals.h`, `qc_fields.h` | `Quake/game/game_funcs.h`, `game_globals.h`, `game_fields.h` |
| build/qccpp's `qc_table.cpp`, `qc_image.cpp` (generated each build) | `Quake/game/game_table.cpp` (test functions through `QVR_TEST_FN`), `game_image.cpp` (committed: 6.7 MB of words, progs.dat's tables, CRC dd90 at bbc88b192, 3d29 at 058e419e7; the flavour string from `QVR_NO_TESTS`) |
| `Quake/vr/qccpp/qccpp_rt.h` | `Quake/game/game_rt.h` |
| `QC/test_numbers.txt` | `Quake/game/test_numbers.txt` (dispatch lines name the `.cpp`; qvr_checks reads the C++) |
| QUAKED comments in the QuakeC | above each spawn function's C++ (519); spawnflag constants in `Misc/trenchbroom/spawnflag_consts.txt` |

What left: `QC/` (with `progs.src`, `QC/build.sh`/`build.bat`), `Tools/fteqcc/` (fteqcc64.exe, `qcc_cpp.c`,
`cpp.patch`, `fte32.patch`, `build_fteqcc.sh`, `test_fteqcc.py`), `Misc/cmake/QuakeC.cmake`, the flatpak's
`fteqcc.json` module, `Misc/quakevr/qc_convert/` (qc_convert, qc_passes, qc_image, qc_unity, qc_switch,
test_registry), `Misc/quakevr/qc_cpp_compare.py`; the vcxproj's QuakeC targets (QvrCompileQC, QvrQcCppGenerate,
QvrQcCppUnity*, QvrQcCppImage, QvrQcCppSources, the QC tracking logs) and options (QvrQcCpp, QvrQcCompiler,
QvrSkipQcCompile, QvrQcCppKeepTimes, QvrQcCppUnity); vr_qccpp.cpp's switch (`vr_qc_cpp`, `vr_qc_builtin_progs`,
`QVR_QC_CPP_RUN`, `QVR_QC_BUILTIN_PROGS`, the `QVR_QC_CPP` define: the C++ and the image are always built in; the
Debug > Profiling rows became "Game Code Info"); qvr_checks' `release_qc`, `qc_precedence`, `progs_format`,
`cvars_qc`, `builtins`; the kit build.sh's QC compile (skipped for a tree without `QC/progs.src`).

**FTEQCC, for the record** (was Tools/fteqcc/README.md): FTEQCC upstream `fte-team/fteqw` f937b9d88 (git-6729) with
five speed commits and a crash fix (github.com/vittorioromeo/fteqw `qcc-perf-parseerror-null`, c1c874d), the `fte32`
flag (32-bit progs: `fte32.patch`) and the C++ backend (`qcc_cpp.c` + `cpp.patch`); built by `build_fteqcc.sh`
(VS 2026 clang-cl); its last binary's SHA-256 c82f27a4...5cea. GPL-2.0-or-later. All of it is in the history.

**Every platform builds the C++** (`Quake/game/**/*.cpp`, C++23, no PCH, `-ffp-contract=off`, off MSVC
`-fno-strict-aliasing`): the vcxproj (a wildcard item, the "Game" filter), CMake (`vr.cmake`: GLOB_RECURSE, every
platform; `-DQVR_NO_TESTS=ON` the release flavour), Android (`build_native.sh`: always built in, the release build
`-DQVR_NO_TESTS=ON`; check_apk checks the flavour), the flatpak (`-DQVR_NO_TESTS=ON`, no fteqcc module, no progs.dat
in the game files or the tarball), the Windows package (package-quakevr.ps1: no FTEQCC, no `-Interpreter`;
make_release.ps1: no FTEQCC checks). The interpreter build is gone from the build options (the interpreter itself
went next: section 11).

**The release flavour without FTEQCC.** QuakeC's releases left the tests out (`-DQVR_NO_TESTS`), which gave a smaller
progs with other offsets: one C++ source cannot be both images. The committed C++ is the tests flavour's (a superset:
2,566 of its 24,810 functions are test-only); a release build defines `QVR_NO_TESTS`, which leaves out the 200 test
files (each wrapped whole in `#ifdef QVR_TESTS`, as the QuakeC was), the 9 test-only functions of game files and the
calls into tests from game code (10 places, wrapped by hand from the QuakeC's own `#ifdef QVR_TESTS` blocks; vr_ad_bridge_test keeps AD_HasMelee/AD_HasMissile/AD_IsBoss for the release, vr_deadleap_test and vr_footstep_test have the QuakeC's `#else` stubs; the constants and locals only test code uses are guarded with it), and
their table entries (`QVR_TEST_FN`: no thunk). It loads the same image, with the test functions' names blanked at
the load (vr_qccpp.cpp `blankTestFunctions`): the engine's name lookups and spawn by classname miss them as the
release progs (which had none) did. The image's CRC is now the same in both flavours.

**Proof.** The whole run_baseline suite (suite, agrunt, console, scripts; 3 lanes) before the switch (origin/next
058e419e7's C++ build: 325 cases; the 45-minute cap cut the first run, the rest ran as a second) and after it (the
committed C++ from the same QuakeC, no FTEQCC: 325 cases, 35.9 min): 313 the same, 12 differing, all flaky by the
3-run rule: 6 failing before and passing after (explosion_debris, reload, reload_gunshape, reload_ssgtorch, agrunt_71,
agrunt_209's timeout), 6 failing after: agrunt_20, 82, 91, 202 and mapgun_transfer passed 3/3 on reruns
(mapgun_transfer's failure was the kit's run.sh caught mid-edit: "unexpected EOF"), reload_worldparts 2/3 (its screens
count; it passed before). The same failures in both: settings_page, melee_phase, agrunt_65/74/79/92/231/232, arena_5,
ragdoll_stagger/ragdoll_guard (their scripts are not in the tree).
After the regeneration at bbc88b192 and the merge of origin/next: the build 0 warnings; e1m1 "Game code: built into
the engine ... running"; old saves load (attach_test.sav of 2026-11-28 and qc2cpp_cmp.sav of 11-29, interpreter
builds: by name, the CRC changed 3d29 -> dd90 with the new globals and only informs the save menu); saveload_test 30/0,
changelevel_signon 10/0, reload 116/0 (buildspeed2's unity-build failure does not reproduce), vr_ad_test 231 dwowned
18/0, dwell_weapons_test 15/0 with 226 dwcoexist 20/0; qvr_checks test_numbers 774 registered, 751 branches, 0
problems; fgdgen: the same quakevr.fgd; vr_menu_path_check vrcalibration 0 missing.
**Platforms**: PC Release (tests flavour) built and run; PC release flavour (`/p:QvrQcNoTests=1`) built (0 errors, 0 warnings; the tests' calls, functions, constants and table entries guarded), boots e1m1 with the release flavour;
Android (build_native.sh, development build, NDK 27 clang, vr.cmake's game code) built, libquakevr.so carries the game
code; Linux/flatpak and the CMake build on Linux not built here (no Linux machine: the vr.cmake path is Android's).

## 11. The interpreter's removal (vmremove, 2026-11-29: section 9's patch steps 2 and 3)

**Done: no QuakeC interpreter, no progs file read.** His decision (2026-11-28/29): "remove QuakeC, FTEQCC and the VM
entirely, with no progs.dat loading".

- `PR_ExecuteProgram(fnum)` keeps its wrappers (the broadcast split, vr_qcprofile's latch, the profiler's "quakec"
  scope, `vr_qcexec_time`, the edict index's top-level hook) and runs the function's C++ through the table
  (`VR_QCCpp_Run`), or the builtin for a builtin's number; a function without C++ (a release's test function) is a
  PR_RunError naming it. pr_exec.c keeps the VM frames the C++ uses (PR_EnterFunction/LeaveFunction as the slow path
  of `QCCpp_EnterFn`/`LeaveFn`, the fast QCExec_Enter/Leave, QCCpp_EnterFrame/LeaveFrame, the builtin call with its
  extension check and profiler timing), PR_RunError (the function stack only), `profile`, `profile_qc`.
- Removed: the original loop, `vr/vr_qcexec.c` and `vr/vr_qcexec_loop.inc` (goto/switch loops, the fused pairs, the
  stats), `vr_qcexec`, `vr_qcexec_fuse`, `vr_qcexec_bench`, `vr_qcexec_run`, `vr_qcexec_stats`, their menu rows (Debug >
  Profiling and Memory, Automation), PR_PrintStatement and the opcode names, `qcvm->qx_fused`, `qcvm->nobytecode`,
  `qcpp_image_stripped`. `vr_qcexec_time` stays (Debug > Automation > QuakeC Time a Frame: the game code's time a frame).
- `PR_LoadProgs` reads only the built-in image (`VR_QCCpp_BuiltinProgs`): no COM_LoadHunkFile, no foreign gamecode CRC
  table (a wrong header CRC is now a Host_Error: the image's progdefs.h out of date). CSQC is never loaded (cl.qcvm's
  probe in host.c finds nothing; its hooks stay as dead code: section 9's step 4).
- **A mod's own progs.dat is refused** (`modProgs`, vr_qccpp.cpp): a progs.dat in a folder or pak above quakevr in the
  search path (each path looked at itself, skipping what VR_SkipSearchPath hides: AD's, Dwell's, Quoth's own) stops the
  server's spawn with the reason in the console and `Host_Error: <mod>'s progs.dat is not supported: Quake VR has no
  QuakeC interpreter`. The console text names what it plays (Quake, the mission packs, the Campaigns menu's campaigns,
  maps without a progs.dat). A stale `quakevr/progs.dat` of an older install is ignored (the image runs). Note: a
  command-line `-game <mod>` is dropped by the campaign remount at the first map (the search path then is the
  campaigns + quakevr): the refusal shows for `game <mod>` (console, the Mods menu). Test: a folder with a dummy
  progs.dat, `game vmremovemod; map e1m1`.
- `vr_maps_allow_progs` stays as the Map Library's listing switch (off by default; its help now says such packages
  cannot run).
- qvr_checks: `findFteqcc`, `writeWorkProgsSrc`, `qcFlags`, `progsFormat` removed; `--fteqcc PATH` is still accepted
  and ignored (the kit's build.sh passes it).

**Not done (section 9's steps 4-5 and the brief's step 2): the image's tables from the C++.** The C++ still depends on
the image's exact layout: every string immediate is `QSTR(<global offset>, "...")`, a global whose initial value is an
offset into the image's string table; globals, locals and temps sit at the image's offsets (game_globals.h is that
layout); dfunction_t's parm_start/locals/numparms/parm_size drive QCCpp_EnterFn's saved locals; vr_mdldequant reads the
image's kept OP_STATE statements. Generating the tables means emitting, from the C++ sources, the global defs (name,
type, offset, initial value), the string table the QSTRs point into, the field defs, the function defs and the frame
table vr_mdldequant needs, and checking saves still load by name. Until then the workarounds stay: ragrate's cvar
handle slot 1695 (`vr_agrunt_ragfire_rate`, its name by PR_SetEngineString) and the kept `cvarh_retired_1696` (later
globals keep their offsets); the generator should give them real names and drop the retired slot.

## 12. The progs built from the C++ tables (vmimage, 2026-11-30: section 9's steps 4-5, section 11's "not done")

**Done: no fixed image.** game_image.cpp (6.7 MB of progs.dat words) is gone. The engine builds the server's progs at
each load from the game's C++ tables (vr_qccpp.cpp `buildProgs`, called by `VR_QCCpp_BuiltinProgs`), in progs.dat's
FTE 32-bit layout, so PR_LoadProgs, saves, MP and the engine's name lookups are unchanged:

| Table | File | What |
|---|---|---|
| functions | game_table.cpp `qcpp_functions` | by number: name, C++ (`&qc::fn`), `first` (1 the C++, a builtin's -number, 0 a builtin bound by name), the VM frame (parm_start, locals, numparms, parm_size) only for the 15 functions entered by `QCCpp_EnterFn` |
| fields | game_table.cpp `qcpp_fields` | name, offset in qfields, type; entityfields = `sizeof (qfields)` |
| global definitions | game_defs.cpp `globaldefs` | 42,806 (name, `QG(member)` or a number for a vector's `_x` or an array's `[i]`, type, `QSAVE`); numglobals = `sizeof (qglobals)` |
| (since gametables, 2026-12-28: the field and global definitions are made by the build from game_fields.h and game_globals.h, Misc/quakevr/game_gview.py) | | |
| initial values | game_defs.cpp `initfloats`/`initints`/`initstrings` | 2,249 floats, 28,332 ints (function numbers, field offsets, raw bits), 19,707 strings (their full text: QSTR's text is shortened) |
| frame table | game_frames.cpp (generated) | 12,452 frame functions' frame and next function; the models and frame functions each function names |

- **The string table is rebuilt** at each load: "" at 0, "" at 1 (a string value that is empty, never 0 as in a
  progs), then every name and string value in table order; the globals' string values point into it. The image's
  6,503 dead immediates (values only the removed statements read) are not carried. A string's type was taken from its
  definition, QSTR, or, for a constant or an array element without one (`VR_WEAPONS_[32][13]`, `ITEM_NAME_*_`), from
  the full progs.dat's statements (the one-time split's typing pass: a value no OP_*_S read and none read as a function,
  field or entity; tail-shared strings, which point into another string's middle, included).
- **game_frames.cpp** is written by `Misc/quakevr/game_frames.py` from the C++: a function's first statement
  `QCPP_STATE (frame, G->next)`, its `QSTR` and `G->`/`g::` ".mdl" strings (not a definition's), its `G->x` and
  `qc::x` frame functions. The build's source checks run it with `--check` (qvr_checks `game_frames`): a frame function
  added without rerunning it fails the build. vr_mdldequant reads it (`stateOf`: binary search; buildQcLoops: the
  uses by function) instead of the image's kept OP_STATE statements. Proof: the 12,452 states equal the statements'
  exactly; e1m1's `vr_mdl_dequant_check` gives the same runs and loops for every default model, 812 progs loops (810
  from the image: the statements' scan skipped tail-shared model strings, e.g. progs/lavaman.mdl, progs/v_hammer.mdl,
  progs/w_spike2.mdl; two test functions' models in VM-frame code are not seen).
- **Function registration.** `game_gview.py` expands ordinary functions and tests from 519 declaration
  ranges in `game_table.cpp` into `game_framerows.inc`. The same expansion gives the views their function numbers.
  `QCPP_TESTS` still uses `QVR_TEST_FN` for each entry, so the release keeps each slot with a null function.
  Builtins, special wrappers and functions with custom VM frames keep their explicit rows. The build checks
  the first 25,229 slots against the original names and calling conventions. Append new functions after them.
- **The CRC** (the save header's `progs %04x`, the welcome line) is the built progs' (CRC_Block, the same at every
  build of one exe); it only informs the save menu. `vr_qc_cpp_info` prints the counts, the flavour, CRC and bytes.
- **Slot 1695** is `cvarh_vr_agrunt_ragfire_rate` by its definition; 1696's definition is gone (qglobals' `_1696`, a
  free slot). Old saves name the old globals (`cvarh_vr_agrunt_ragfire_interval`...): "is not a global", ignored.
- **CSQC's dead hooks removed** (section 9's step 4): host.c's CL_LoadCSProgs and `cl_nocsqc`, the CSQC_Shutdown calls
  (host.c, cl_main.c), sbar.c's CSQC_DrawHud/DrawScores, gl_screen.c's test. `cl.qcvm` itself stays (PR_ClearProgs).
- Adding a global, field or function is a member and a table line: CODE_STYLE.md, "Game code: globals, fields and
  functions". Proof: a scratch build with a new global (initial value 42.5, saved) and field: a save keeps the
  value, an edited save's values for both load by name and are saved again.
- Not done (the cleanup passes): the game code still reads some globals by number (`QSTR(o, ...)`, `F(o)`, `g::`),
  so qglobals' existing offsets are fixed; PR_LoadProgs keeps its 16-bit path (unused).

## 13. Where it stands (qcguide2, 2026-11-30)

**Read [QUAKEC_MIGRATION.md](QUAKEC_MIGRATION.md) for how to work in the game code now.** Sections 1-9 above are the
plan and the proofs of the one-time conversion, written while FTEQCC still compiled the QuakeC: the generator
(`-cppout`), `vr_qc_cpp`, `qc_cpp_compare.py`, `QC/`, game_image.cpp and the other names they mention are gone
(sections 10-12 say when). Status of the goal (his words 2026-11-28/29: QuakeC, FTEQCC and the VM removed entirely;
idiomatic C++; thread pool; benchmarks; a migration guide):

| Step | State | Where |
|---|---|---|
| source switch: C++ in `Quake/game`, QuakeC and FTEQCC out of the tree | done | section 10, ROUND26 qcswitch |
| interpreter and CSQC removed, a mod's progs.dat refused | done | section 11, ROUND26 vmremove |
| progs built from C++ tables (game_table / game_defs / game_frames), no image | done | section 12, ROUND26 vmimage |
| QC-vs-C++ compare modes and QuakeC-era switches removed; pose kinds named | done | ROUND26 qcidiom1 |
| function declarations split per group (`decls/`), game_rt.h lean | done | ROUND26 includes-4 |
| idiomatic C++ (typed entities, plain function pointers, no slot marshalling, `qbi::cvar_hget` handles typed) | **open**: the files are still the mechanical translation (`G->self`, `E(e)->x`, `QSETF`, `QBUILTIN`); the passes are file by file | QUAKEC_MIGRATION.md section 8, ROUND26 qcidiom1 "Next idiomatic targets" |
| thread pool | done for the C++ side (`vr_jobs.hpp`, audited, the AO gather on it); the game's server step stays serial by design | ROUND26 threadpool1/2 |
| benchmarks | BENCHMARKS.md; the converted code gave no gain on the Quest until it is rewritten idiomatically | ROUND26 qcconv notes |
| migration guide | done | QUAKEC_MIGRATION.md |
