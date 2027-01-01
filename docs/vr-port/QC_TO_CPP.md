# QuakeC to C++ (qc2cpp, 2026-11-28)

How this was built, with dates and measurements, is in [archive/QC_TO_CPP_LOG.md](archive/QC_TO_CPP_LOG.md).
A section or phase that is named here and is not on this page is there.

> **History, with a current-state table in section 13.** The conversion is done (2026-11-29/30). Working in the game
> code, porting a mod, adding a global/field/function/builtin/cvar: [QUAKEC_MIGRATION.md](QUAKEC_MIGRATION.md).
> Sections 8 and 10 to 12 are records of their dates: a tool, file, cvar or check that they name may be gone.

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
| frame loops | `vr_mdl_frames.inc` (generated by the build) | the models' animation loops: model, first frame, number of frames |

- **The string table is rebuilt** at each load: "" at 0, "" at 1 (a string value that is empty, never 0 as in a
  progs), then every name and string value in table order; the globals' string values point into it. The image's
  6,503 dead immediates (values only the removed statements read) are not carried. A string's type was taken from its
  definition, QSTR, or, for a constant or an array element without one (`VR_WEAPONS_[32][13]`, `ITEM_NAME_*_`), from
  the full progs.dat's statements (the one-time split's typing pass: a value no OP_*_S read and none read as a function,
  field or entity; tail-shared strings, which point into another string's middle, included).
- **`vr_mdl_frames.inc`** is written by the build with `Misc/quakevr/game_frames.py` from the C++: what the rows of the
  files' frame tables (`game_ent.h`'s `Frame`) lead round, for the ".mdl" that the functions naming them name too.
  qvr_checks' `game_frames` holds the rows against game_table.cpp. vr_mdldequant reads the loops instead of the image's
  kept OP_STATE statements. Proof, at the switch: the 12,452 states equalled the statements'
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

**Read [QUAKEC_MIGRATION.md](QUAKEC_MIGRATION.md) for how to work in the game code now.** Sections 1-7 and 9 (in the log) and 8 are the
plan and the proofs of the one-time conversion, written while FTEQCC still compiled the QuakeC: the generator
(`-cppout`), `vr_qc_cpp`, `qc_cpp_compare.py`, `QC/`, game_image.cpp and the other names they mention are gone
(sections 10-12 say when). Status of the goal (his words 2026-11-28/29: QuakeC, FTEQCC and the VM removed entirely;
idiomatic C++; thread pool; benchmarks; a migration guide):

| Step | State | Where |
|---|---|---|
| source switch: C++ in `Quake/game`, QuakeC and FTEQCC out of the tree | done | section 10, ROUND26 qcswitch |
| interpreter and CSQC removed, a mod's progs.dat refused | done | section 11, ROUND26 vmremove |
| progs built from C++ tables (game_table / game_defs), no image | done | section 12, ROUND26 vmimage |
| QC-vs-C++ compare modes and QuakeC-era switches removed; pose kinds named | done | ROUND26 qcidiom1 |
| function declarations split per group (`decls/`), game_rt.h lean | done | ROUND26 includes-4 |
| idiomatic C++ (typed entities, plain function pointers, no slot marshalling) | **open**: cvars are typed (`qvr::<name>.value`), much is still the mechanical translation (`G->self`, `E (e)->x`, `QSETF`); the passes are file by file | QUAKEC_MIGRATION.md section 8, ROUND26 qcidiom1 "Next idiomatic targets" |
| thread pool | done for the C++ side (`vr_jobs.hpp`, audited, the AO gather on it); the game's server step stays serial by design | ROUND26 threadpool1/2 |
| benchmarks | BENCHMARKS.md; the converted code gave no gain on the Quest until it is rewritten idiomatically | ROUND26 qcconv notes |
| migration guide | done | QUAKEC_MIGRATION.md |
