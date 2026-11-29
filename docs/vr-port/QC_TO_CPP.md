# QuakeC to C++ (qc2cpp, 2026-11-28)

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
- **Globals the engine sets:** `self`, `other`, `time`, `world`, `msg_entity`, parm1-16... (globalvars_t at fixed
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
- *Importers that write QuakeC* (ad_import.py, copper_import.py, qc_import.py, ad_monsters_gen.py): their imports
  are done; retired (kept in history) unless a mod update needs one, then it writes C++.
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
