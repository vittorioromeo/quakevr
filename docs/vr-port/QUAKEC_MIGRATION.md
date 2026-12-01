# From QuakeC to the game's C++: a guide for modders and contributors (qcguide2, 2026-11-30)

Audience: you know QuakeC (or a QuakeC mod) and want to change Quake VR's game code, add to it, or bring another mod's
gameplay in. His goal (2026-11-28/29): QuakeC, FTEQCC and the VM removed entirely; idiomatic C++; a thread pool;
benchmarks; this guide. The first three are done or under way; this page is the state of them in `next`.

**Where we are, in one paragraph.** The game code is C++ source in `Quake/game/` (one `.cpp` per former `.qc`; 700+
files). There is no QuakeC, no FTEQCC, no interpreter and no progs.dat: the engine builds the server's "progs" at every
load from C++ tables. The C++ is still the **mechanical translation** of the QuakeC (each former QuakeC statement is a
C++ statement with its old line kept as a comment, on the VM's own memory: `G->self`, `E(e)->health`, `QSETF`, `QBUILTIN`).
It runs, it is saved and tested, and it is what you read and edit today; the idiomatic rewrite (typed entities, plain
function pointers, no slot marshalling) is done file by file (section 8), so a file may be either style. Everything in
this guide names things that exist in `next`; section 8 lists what does not exist yet.

Related: QC_TO_CPP.md (the conversion's history and proofs; sections 10-12 are the current machinery), CODE_STYLE.md
("Game code: globals, fields and functions", "Scratch buffers and caches", "Adding a job"), ZANCLE.md (std -> Zancle),
TESTING.md, ARCHITECTURE.md ("The job system", "Channels between the engine and the game").

## 1. What QuakeC concepts became

| QuakeC | In `Quake/game/*.cpp` today | Notes |
|---|---|---|
| a `.qc` file | `Quake/game/<same path>.cpp`; its functions in `namespace qc`; `#include "game_rt.h"`, its `decls/<group>.h`, `gview/<path>.h` (its view of the globals), `game_fields.h` | one translation unit per file; no `progs.src`, no include order |
| `entity` (`self`, `other`, `world`) | an `int` (the edict's byte offset: `PROG_TO_EDICT`); `G->self`, `G->other`; world is 0 | `!ent` is "is world". A free-and-reused edict keeps its slot: keep `.freetime` checks |
| a global (`float x;`) | a member of `qglobals` (game_globals.h), read `G->x` through the file's view (`gview/<path>.h`: the globals it names, `python Misc/quakevr/game_gview.py` after naming a new one); its definition in game_defs.cpp | saved by name only with `QSAVE` (section 3) |
| a field (`.float hp;`) | a member of `qfields` (game_fields.h), read `E(e)->hp`, written `QSETF(e, fld::hp, stmt, v)` / `QSETI` / `QSETV3` | the stores tell the world check and the edict index; never write `E(e)->x = ...` for a field the index watches (see 6) |
| `vector` | `glm::vec3` (a field's `.x/.y/.z` are three floats) | `v * v` was a dot product: `glm::dot`, summed `(a0*b0 + a1*b1) + a2*b2` |
| `string` | an `int` string offset; `QSTR(ofs, "text")`, or `PR_SetEngineString("text")` for a new static one; `PR_GetString` to read | strings compare by contents; tempstrings (`ftos`, `vtos`, `strcat`) rotate: copy before the next one is made |
| function values (`.think = fn`) | `G->fn` (the function's number from the table); `QSETI(self, fld::think, stmt, G->clock_think)` | a function the engine or a save calls by name must be in game_table.cpp (3.3) |
| `void() fn = { ... }` | `void fn ()` in `namespace qc`, declared in its `decls/<group>.h`; a thunk `qct::fn` (reads parameters from `OFS_PARM*`) is what the table points at | call C++-to-C++ as `qc::fn(args)`; the engine calls through the table |
| `self`/`other` swapping | still the globals; save and restore on **every** return path | the commonest bug source when hand-writing |
| `think`, `touch`, `use`, `blocked`, `th_*` | fields holding function numbers; the engine (`SV_RunThink`, `SV_Impact`, ...) sets `G->self`/`other`/`time` and calls through the table | unchanged semantics: `nextthink` 0 = never |
| `$frame` + `void() f = [$a, next] { ... }` | `self.state (frame, G->next);` as the function's first statement (`game::self ().state (...)` without a `self`; the old `QCPP_STATE(frame, G->next)` is the same) | after adding or changing one run `python Misc/quakevr/game_frames.py` (it writes game_frames.cpp, the model-dequantiser's frame table; `qvr_checks game_frames` fails the build if stale). The state sets `nextthink` as `time + 0.1` **in double**: keep it |
| builtins (`#NN`) | `bi::name (args)`: typed wrappers (`game::bi`, Quake/game/game_bi.h, generated from the signature table `Misc/quakevr/game_bi.txt`), returning `Ent`/`Str`/`Fn`/`float`/`glm::vec3`; the pure math ones are plain C++ in `namespace qbi` (`qbi::vlen`, `qbi::floor`, `qbi::random`, `qbi::cvar_hget`, ...) | the old form `QBUILTIN(qb::name, args)` (a file-local `qb::` constant) still compiles; `Misc/quakevr/game_bi.py <file>` converts it (section 10) |
| `precache_model/sound` | the same builtin, in the spawn phase | precache order sets model/sound indices that saves and demos hold: do not reorder |
| spawn functions (`void() monster_x`) | `void monster_x ()` in `namespace qc`, in the table by name; the engine calls the one named by the map's `classname` | keep the `/*QUAKED ...*/` comment above it: `Misc/trenchbroom/fgdgen.py` builds the FGD from it (spawnflag names: `Misc/trenchbroom/spawnflag_consts.txt`; `fgdgen.py --check` is part of the build's checks) |
| `cvar("x")`, `cvar_set` | by handle: `qbi::cvar_hget(G->cvarh_vr_x)` (the C++ cvar is a `QVR_CVAR` row in `Quake/vr/vr_cvars.inc`) | see 3.5 |
| `find`, `findradius`, `nextent` | the builtins; `find` by classname goes through the edict index (section 6) | results come in edict order: tests depend on the first match |
| `random()` | `qbi::random()` (the engine's RNG) | the **order and count of calls is state**; a new call shifts every later roll and breaks seeded tests |
| `*_test.qc` debug tests | `*_test.cpp`, whole file inside `#ifdef QVR_TESTS`; table entry `QVR_TEST_FN("name", qct::name)` | numbers in `Quake/game/test_numbers.txt` (the build checks dispatch against it) |
| `localcmd`/`stuffcmd` | the builtins | never let a mod `stuffcmd` a cvar of ours |
| mod code (Arcane Dimensions, Copper, Dwell, Rogue, Hipnotic, FrikBot) | `Quake/game/ad/`, `copper/`, `dwell/`, `frikbot/`, and `rogue_*.cpp`, `hip_*.cpp` | names prefixed per mod (`ad_`, `cu_`, `dw_`), made active by a ruleset row (`Quake/vr/vr_rules.cpp`) |

## 2. The rules every game file follows

1. **No allocation** in think, touch, spawn, or anything they call: no `new`, `malloc`, `std::vector`, `std::string`,
   `std::function`, exceptions. State lives in edict fields, saved globals, a named file-scope variable, or the file's
   `mem::Scratch` / `mem::Cache` (CODE_STYLE.md, "Scratch buffers and caches").
2. **No function-local `static` or `thread_local`** (except `static constexpr`): `qvr_checks statics` fails the build for `Quake/vr`; in `Quake/game` it is a review rule.
   A QuakeC global becomes a saved global (3.1) when saves must keep it, otherwise a named file-scope variable. Anything
   in a C++ static is **not saved**: game state that must survive a save/load belongs in an edict field or a `QSAVE` global.
3. **Zancle over `std::`** (`za::Vector`, `za::String`, `za::StringView`, `za::min/max/abs/clamp`, `ZA_STRCMP`...), and
   include only the headers you use; ZANCLE.md has the table and `qvr_checks std_uses` enforces it. Zancle's math takes
   exactly `float` or `double`: watch overloads.
4. **Float semantics are behaviour.** All arithmetic in `float` (`0.1` vs `0.1f` are different bits), in QuakeC's operation
   order; the game builds with `-ffp-contract=off`; no fast-math. `(int)` of a float out of range is x64's 0x80000000;
   `OP_AND`/`OP_OR` had no short circuit; `!s` of a string is "null or empty". Do not "clean these up" in a file whose
   tests pin the numbers; change them on purpose, with the test.
5. **Locals were slots.** QuakeC locals were static unless recursive; a function that reads a local before writing it on
   some path kept the last call's value. The converted functions keep that on the VM's slots; a rewrite to plain C++
   locals changes it. Find such functions (a local read before a write) before rewriting.
6. **Names are the saved names.** Fields, globals and function names do not change; a rename needs a table alias or old
   saves lose the value ("is not a global", ignored).
7. **No code after `return`** (MSVC `/W4` C4702 in the build), and a guard on every hand-written `while (true)`: the
   interpreter's runaway-loop guard is gone.
8. **Debug and test aids** go into the Debug menu pages; every test prints a verdict line `<name>: N passed, M failed`
   and claims its number in `Quake/game/test_numbers.txt`.

## 3. Adding things

The engine looks names up in tables: a map's key, a save, a spawn. Each new name is a member plus a table line
(CODE_STYLE.md has the exact text; what follows is the short form). The build fails on a definition past the end of
`qglobals`/`qfields` (a `Sys_Error` at load names it).

### 3.1 A global
A member at the **end** of `qglobals` (game_globals.h: earlier offsets are fixed because the converted code reads some by
number), its row in game_defs.cpp `globaldefs` (`{"name", QG(name), ev_float | QSAVE}`; `QSAVE` = saves keep it, by
name), an initial value in `initfloats` / `initints` / `initstrings` if it has one. A global only C++ reads needs
neither (use a file-scope variable). Then `python Misc/quakevr/game_gview.py`: the files that name it get it in their
view (`gview/<path>.h`; qvr_checks' game_gview fails while a view is stale).

### 3.2 A field
A member at the end of `qfields` (game_fields.h) and a row at the end of game_table.cpp `qcpp_fields`
(`{"name", offsetof (qfields, name) / 4, ev_float}`). Map keys of that name then parse into it and saves keep it.
Keep the **type** (float / entity / string / vector / function): saves write by type.

### 3.3 A function (spawn function, think, touch)
Define `void name ()` in `namespace qc` in your file; declare it (`void name ();`) in the file's `decls/<group>.h` both
in the `qc` list and as the thunk's `qct::name` (copy an existing pair in the same header, e.g. `clock_think` in
`decls/hip.h`); add `{"name", &qct::name}` at the end of `qcpp_functions` in game_table.cpp (its number is its index:
append, never insert); and a `globaldefs` row `{"name", QG(name), ev_function}` plus a `G->name` member so `QSETI(self,
fld::think, ..., G->name)` can store it. A function only C++ calls needs only the declaration. Test functions use
`QVR_TEST_FN` in the table (a release blanks the name).

### 3.4 An entity class
A spawn function (3.3) named by the class, set `classname`, `solid`, `movetype`, model, size, `think`/`touch`/`use` in
it, a `/*QUAKED name (r g b) (mins) (maxs) spawnflags ...*/` comment for the FGD, precache in the same function, and for
a monster the usual `walkmonster_start` path (copy the nearest `orig_mon_*.cpp`). Run `python Misc/trenchbroom/fgdgen.py
--check`. A mod's class gets the mod's prefix; do not assume classnames are unique across mods (the prefix remap is applied
by map pack).

### 3.5 A builtin, and a cvar
- **Engine builtin the game calls:** the builtin is a `vrBuiltins[]` row (Quake/vr/vr_builtins.cpp, bodies in
  `vr_builtins_<group>.inc`), bound by name when the progs are built, plus its game_table.cpp row (its number). The game
  calls it through a line in `Misc/quakevr/game_bi.txt` (`float name = <its game_table index> (Ent e, vec3 v)`) and
  `python Misc/quakevr/game_bi.py --gen`: then `bi::name (e, v)`. A builtin hot enough to matter gets a value core (the
  table's `core`: a `PFC_name` in the engine that its PF_* and the wrapper both call; GAME_CPP_IDIOMS.md step 5), or a
  `qbi::` function when it is pure math.
- **A cvar:** a `QVR_CVAR(name, "default", flags)` row in `Quake/vr/vr_cvars.inc`. For the game to read it by handle: a
  `cvarh_<name>` member in `qglobals`, its definition in `globaldefs`, and a row in `cvarHandleMakes`, the table
  `VR_CVars_InitGenerated` loops over (vr_cvars_gen.cpp: the name's string global, a statement, the handle; follow `cvarh_vr_rv_test`, which appears in all three). Settings the
  player can change get their menu row and a calibration-board line (CODE_STYLE.md, "Settings and the config").

### 3.6 A new file
Create `Quake/game/<name>.cpp` with the standard head (`game_rt.h`, its group's `decls/*.h`, the decls of what it calls,
then `game_globals.h`, `game_fields.h`; `python Misc/quakevr/game_gview.py` then swaps game_globals.h for the file's
view `gview/<path>.h`), nothing else for the build (the `qvr-items` rule in
`Windows/VisualStudio/quakevr.props` picks up `Quake/game/**/*.cpp`), and a `decls/<group>.h` if it starts a new group
(`Misc/quakevr/game_unity.py` accepts any `decls/*.h`). A test file is wrapped whole in `#ifdef QVR_TESTS`.

## 4. Saves, and what is refused

- **Saves are by name.** Fields, globals and function values are written and read by name and type
  (`ED_WriteGlobals`, `ED_Write`, `ED_ParseEpair`); a save made by an older or newer build loads while the names exist
  (a missing one is ignored with a console note). The header's `// qvr_save ... progs %04x` carries the build's hash
  (from the built tables, informational); a save without the `// qvr_save` line (every Quake VR save since 2026-10-06
  has it) is refused, and so is one of a newer format than the build reads. Model and sound indices come from the save's
  own list.
- **Rules that keep saves loading:** append to the tables; never renumber or retype; no state in C++ statics (not
  saved); keep precache order. `Misc/quakevr/saveload_test.sh <tree>` and `mp_test.py` load/save scenes check it.
- **A mod's own `progs.dat` is refused**, not interpreted: there is no interpreter any more (vmremove), and every
  system in the game (hands, poses, melee, saves, the model dequantiser) reads the C++ tables. `game <mod>` (or the
  Mods menu) of a mod with its own progs.dat stops at the map's spawn with `Host_Error: <mod>'s progs.dat is not
  supported: Quake VR has no QuakeC interpreter`; campaigns we ported (AD, Dwell, Quoth: `VR_SkipSearchPath` hides their
  progs) are unaffected, and a stale `quakevr/progs.dat` is ignored. CSQC's `csprogs.dat` is never loaded. A mod's gameplay comes
  in as C++ source in our module (section 5), never beside it.
- **FTE-only things are gone:** FTEQCC, `QC/`, `progs.src`, `-cppout`, the QC compare mode (`vr_qc_cpp`), and the
  QuakeC-only source checks (`builtins`, `cvars_qc`, `release_qc`, `qc_precedence`, `progs_format`).

## 5. Porting a small mod by hand: a worked example

There is no generator any more (it was FTEQCC's backend; QC_TO_CPP.md section 3 is its history), so a mod's source is
ported by hand, one file at a time. Take `Quake/game/hip_clock.cpp` (Hipnotic's `func_clock`, 4 functions, 182 lines) as
the shape. Its QuakeC was:

```
void() clock_setpos = {            // seconds -> a hand's angle; fires .event when the hand passes 12
    local float pos, ang, seconds;
    seconds = time + self.cnt;
    pos = seconds / self.count;  pos = pos - floor(pos);  ang = 360 * pos;
    if (self.event != NULLSTR) if (self.ltime > ang) { temp = self.target; self.target = self.event; SUB_UseTargets(); self.target = temp; }
    self.angles_x = ang * self.movedir_x; ...  RotateTargetsFinal();  self.ltime = ang;
};
void() clock_think = { clock_setpos(); self.nextthink = time + 1; };
```

and the conversion wrote it as (the QuakeC line kept above each statement; since qcidiom3 the file itself is rewritten
on game_ent.h, the style new ports should use: GAME_CPP_IDIOMS.md section 3 shows both):

```cpp
namespace qc {
void clock_setpos ()
{
	float pos, ang, seconds;
	// seconds = time + self.cnt;
	seconds = G->time + E(G->self)->cnt;
	// pos = pos - floor(pos);
	pos = pos - qbi::floor(pos);
	...
	// self.angles_x = ang * self.movedir_x;
	QSETF(G->self, fld::angles_x, 366363, ang * E(G->self)->movedir.x);
	// RotateTargetsFinal();
	qc::RotateTargetsFinal();
}
void clock_think () { qc::clock_setpos(); QSETF(G->self, fld::nextthink, 366379, G->time + 1.0f); }
}
```

The steps to port a small QuakeC mod the same way (what the conversion did, by hand):

1. **Rename** every name the mod defines with a prefix (`xx_`), except the map keys (fields a mapper sets) that we already
   have with the same type. Entity and field names are map-visible and saved: choose them once.
2. **Fields and globals first:** one member each at the end of `qfields` / `qglobals` with the table rows (3.1, 3.2), so
   the file compiles against them. A QuakeC global used as state becomes a saved global or a file-scope variable (rule 2).
3. **Translate function by function:** `self.f` -> `E(G->self)->f` for a read; a store -> `QSETF/QSETI/QSETV3(e, fld::f,
   0, value)` (the middle argument was a statement number and is ignored when you write 0; copy a neighbour); a builtin ->
   `bi::x (...)` or the `qbi::` version; a call -> `qc::fn(args)`; `time` -> `G->time`; vector literals `'0 0 1'`
   -> `glm::vec3(0, 0, 1)`; float literals get `f`. If you can, write the idiomatic form right away (parameters instead of
   `G->self` for new helpers; `switch` on whole numbers; `constexpr` tables) but keep the observable arithmetic.
4. **Register** each spawn/think/touch function (3.3) and run `game_frames.py` if there are `$frame` states.
5. **Entities for the mapper:** the `/*QUAKED*/` comments, spawnflag constants, `fgdgen.py --check`.
6. **Wire it in:** a ruleset row (`Quake/vr/vr_rules.cpp`) that makes the mod's classes active for a map pack; precache
   paths in the shipped-cache list; the mod's credit in README.md's credits section (no id assets committed).
7. **Prove it** (section 7): a spawn census and a verdict-line test per feature with a claimed test number; a save made
   with the mod loads, and one without it too.

## 6. Performance notes

- **The job system** (`Quake/vr/vr_jobs.hpp`, ARCHITECTURE.md "The job system", CODE_STYLE.md "Adding a job"): Zancle's
  thread pool made in `VR_Init`. `qvr::jobs::parallelFor(count, chunk, body)` runs `body(begin, end)` over chunks
  (the caller takes chunks too; nested calls are safe), `async(f)` returns a `Future`. A body writes only its own items
  and results are reduced in a fixed order, so results never depend on the worker count (`vr_jobs_parallel 0` is the
  serial reference; `vr_jobs_sites` the per-site counters; `vr_jobs_test` the self-test). Measure first (VTune split of
  the main thread) before moving anything. **Game code does not call the pool:** the server's thinks mutate shared edicts
  in order, so the server step stays serial (threadpool2's analysis); parallel work is on the C++ side next to it
  (poses, AO, ragdolls, particles, loads).
- **The edict index** (`Quake/vr/vr_edictindex.hpp`): `find(world, classname, "x")` and the engine's walks over
  monsters, clients, items and a few flag fields are served by an index of the edicts by classname and flag bits
  (`nextClassname`, `nextFlagged`, `nextNonzero`), not a walk of every edict. It watches the writes: a store to
  `classname`/`flags`/the index's fields through `QSETI/QSETF` calls `fieldStored`; a store written another way must call
  `qvr::edictindex::fieldStored(ed, field)` too. Stats: `vr_edictindex_stats`. Do not cache an edict number across a
  frame without the `freetime` check.
- **No allocation, no hidden cost:** a per-frame `find()` by classname in a loop is the usual cost; keep a list or use the
  index. `qbi::cvar_hget` is a handle lookup (4,000+ call sites): hoist it out of loops.
- **Builds:** each game file is its own translation unit; the decls headers (`decls/<group>.h`) keep a file's includes
  small. The Quest build runs the same C++ (the converted code gave no speedup there until it is rewritten idiomatically).

## 7. Testing

- Build: `bash <kit>/build.sh <tree>` runs the source checks (`qvr_checks`: `statics`, `test_numbers`, `canonical`,
  `std_uses`, `fgd`, `game_frames`) and the engine; 0 warnings.
- Targeted tests: `python Misc/quakevr/tests_for.py` lists the tests for your changed files. The armed-grunt cases are
  `vr_agrunt_test N` (numbers in test_numbers.txt; run with `run.sh ... -QuitOn "<name>: [0-9]+ passed"`), the group
  runner is `run_baseline.py <tree> --groups suite,agrunt,console,scripts --targeted`.
- Saves: `Misc/quakevr/saveload_test.sh <tree> [flat|vr|both]` (a Test scene through a save and a load, verdict
  `saveload_test: <p> passed, <f> failed`).
- Multiplayer: `python Misc/quakevr/mp/mp_test.py suite [--only <scenario>]` (the default profile skips the soaks).
- Every test ends on its own verdict line; a timeout is a failure. Fast mode (`vr_fixed_frames 1`) is the default: the
  game logic is the same as real time. Details: TESTING.md.

## 8. What is done and what is not (state in `next`, 2026-11-30)

- **Done:** the source switch (qcswitch), the interpreter and CSQC removed with a mod's progs refused (vmremove), the
  progs built from game_table.cpp / game_defs.cpp / game_frames.cpp (vmimage), the QC-vs-C++ compare modes and other
  QuakeC-era switches removed and the pose kinds named (qcidiom1), the function declarations split per group into
  `decls/` (includes-4), the job system documented with its audit (threadpool1) and the AO gather on the pool
  (threadpool2). The idiomatic layer, `Quake/game/game_ent.h` (`game::Ent` typed entities with `e->f` reads and
  `e.set (&qfields::f, v)` stores, `Str`, `Fn`, `FnFrame`), with one file rewritten on it, `hip_clock.cpp` (qcidiom3);
  the plan for the rest is GAME_CPP_IDIOMS.md.
- **Not done** (so do not look for these names): a `G.self` struct and a scoped self swap, function pointers instead
  of function numbers for think/touch, a returned trace struct, `EntRange`, flag enums, a `QcFn` type, a registration
  macro; typed `qfields` members (GAME_CPP_IDIOMS.md step 3). The generated-style macros (`QCPP_ENTERF`, `QSETF` with a statement number,
  `OFS_PARM` copies, `QCPP_CALL`) remain in the files that have not been rewritten. The idiom passes' queued targets
  are in ROUND26 "qcidiom1" (typed cvar refs for `qbi::cvar_hget`, kind fields for `th_die`/classname chains, bit ops for
  float flags, scans by a per-class list, the 72 uncalled imported-mod functions).
- **Idioms to use in new or rewritten code:** game_ent.h (GAME_CPP_IDIOMS.md section 3); parameters rather than the
  `self` global; `switch` on a whole-number cast
  or a `constexpr` table over `if` chains of float compares; Zancle containers in fixed buffers; `glm::vec3` by const
  reference; named constants (`constexpr int`) for flags; no `std::`, no allocation, no function statics.
  **Avoid:** `E(...)->x = v` raw stores, adding a `random()` call to existing flow, a rename without an alias, a
  hand-written `while (true)` without a guard, and holding a `PR_GetString` pointer across a call that can make a
  tempstring.

## 9. Pitfalls that survived the conversion (from ROUND26)

1. **Tempstrings rotate.** Copy a string before the next builtin that makes one.
2. **Builtin numbers are renumbered by name at load, and engine fields come after the progs' fields**
   (`PR_MergeEngineFieldDefs`): keep both out of anything that must survive a rebuild.
3. **A real-time value in game state breaks tests** that compare runs (`stl_light` after a load; `vr_posetime`, the
   hands' motion history).
4. **Any new engine -> game entry must make the server's VM current first** (`progs::ServerVm vm;`).
5. **`OP_ADDRESS` on world** while the server runs is the "assignment to world entity" error: keep the check in field
   stores.
6. **Random-number order is state**; a roll added for a feature should save and restore the RNG state (the armed
   replacement roll does: agbayonet).
7. **Float flake is not always your code:** several agrunt/ragdoll cases are on the flaky list (BACKLOG.md section 1);
   run a case 3 times before blaming a change.
8. **Do not trust a classname to be unique to a mod:** items and weapons with the same names exist in several; the mod
   prefix remap is applied by map pack.
9. **Merging a mod is always into our module:** there is no progs to load beside it.

## 10. Bringing in new QuakeC code after the migration (qcidiom8, 2026-12-01)

His ask (2026-12-01): "Ensure that the QuakeC migration document also covers how future QuakeC code can be integrated
after those steps are completed." This section is written for GAME_CPP_IDIOMS.md steps 2-6 done (step 6, the direct
calls, done by qcidiom9 for what game_calls.py proves; the entity/string/function parameters typed by qcidiom10, the
builtin statement calls on `bi::`; see GAME_CPP_IDIOMS.md "Step 6's state"): nothing in the tree compiles QuakeC, so a mod's or a new map's QuakeC, or more of a game's QuakeC to
port, becomes C++ **once**, and from then on the C++ is the source. Pick the route by size: a few functions by hand
in the target style (10.2); a whole mod through the historical converter and then the idiom passes (10.1, 10.3).

### 10.1 A whole mod: the converter, from history

The tools that made `Quake/game/` are in git at **bbc88b192** (the last QuakeC; QC_TO_CPP.md section 10): `QC/`,
`Tools/fteqcc/` (FTEQCC with the `-cppout` backend `qcc_cpp.c`; `build_fteqcc.sh`), `Misc/quakevr/qc_import.py` with
`ad_import.py` / `copper_import.py` (the importer: every name the mod defines prefixed, its builtin declarations and
system section dropped, map-key fields shared) and `Misc/quakevr/qc_convert/` (`qc_convert.py gen`, `qc_passes.py
flow,andor,switch`). In a scratch worktree of that commit (never merged): write the mod's `Mod` (copy
copper_import.py: prefix, map keys, kept names), import, build FTEQCC, generate, run the passes. Out comes the
mechanical form (`QCPP_ENTERF`, `QSETF (e, fld::x, ...)`, `QBUILTIN (qb::x, ...)`, `QCPP_CALL` with OFS_PARM) against
**that** tree's tables. Bring it across:

1. **Names into the current tables, appended:** each new field, global and function the generated table lists becomes
   a member at the end of `qfields` / `qglobals` and a row at the end of `qcpp_fields` / `globaldefs` /
   `qcpp_functions` (3.1-3.3; append only, never renumber; prefixed names). Then `python Misc/quakevr/game_types.py`
   (the new members typed Str / Ent / Fn from their rows) and `python Misc/quakevr/game_gview.py` (each file's view).
2. **The file-local numbers:** the generated `namespace fnum` constants become the functions' current game_table.cpp
   indices (`qvr_checks game_fnum` names a wrong one); `qb::` constants the builtins' current numbers (game_bi.txt
   lists them); `fld::` and `g::` constants stop mattering once 10.3's passes have turned them into members by name
   (check none is left that is an offset; a field argument such as find's keeps its `fld::` constant: make it the
   member's current offset, `offsetof (qfields, x) / 4`).
3. **The passes**, 10.3, then the checks.

This route has not been run end to end since the switch (2026-11-29): expect to fix the old tree's scripts first.

### 10.2 A few functions: by hand, in the target style

Write what the passes would have produced; the QuakeC line stays as a comment above its statement (fgdgen reads the
QUAKED comment, `game_frames.py` the `$frame` states). A QuakeC think:

```
void() xx_follow_think = {                   // xx_follow.qc
    local entity t;
    t = find (world, targetname, self.target);
    if (t) setorigin (self, t.origin + self.view_ofs);
    self.nextthink = time + 0.1;
};
```

becomes, in `Quake/game/xx_follow.cpp` (the head of 3.6; its anonymous namespace holds `namespace fnum { constexpr
int xx_follow_think = <its game_table.cpp index>; }`, `namespace fld { constexpr int targetname = <offsetof (qfields,
targetname) / 4>; }`, `using game::FnFrame; using game::Ent;` and `namespace bi = game::bi;`):

```cpp
namespace qc
{
// xx_follow.qc:1
void xx_follow_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::xx_follow_think);
	const Ent self = game::self ();
	// t = find (world, targetname, self.target);
	const Ent t = bi::find (G->world, fld::targetname, self->target);
	// if (t) setorigin (self, t.origin + self.view_ofs);
	if (t)
		bi::setorigin (self, t->origin + self->view_ofs);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.1f);
}
} // namespace qc
```

The rules: builtins through `bi::` (a builtin missing from `Misc/quakevr/game_bi.txt`: add its line, `game_bi.py
--gen`); fields read `e->f` and stored `e.set (&qfields::f, v)`; entities `Ent`, strings `Str` (`Str::engine ("text")`
for a new constant), function references `Fn`; named constants from `game_consts.h` (`qk::NAME`) or your own
`constexpr`; calls to other game functions as `qc::f (args)` with typed parameters (step 6; the callee's declaration in
its `decls/<group>.h`); a string the progs' table already has through the file's `namespace qstr` (`qstr::name`,
game_strs.py's form); a debug or broadcast print as one `game::dprint (pieces...)` / `game::bprint (pieces...)` call
(strings, floats and vectors as they are: no `bi::ftos`; game_bicore.h); `self` swaps restored on every path (or a parameter instead of the global); float arithmetic in
float with `f` literals in QuakeC's order (rule 2.4); `self` hoisted only when nothing you call changes `G->self`.
Register what the engine or a save calls by name (3.3: the table line, the thunk, the `G->fn` global for a
think/touch). Then 10.4.

### 10.3 The passes, in order (converted code)

Each pass is idempotent, rewrites only what it proves, and leaves a file with nothing to do untouched:

1. `python Misc/quakevr/game_idiom.py <files>`: step 2, `QCPP_ENTERF` -> `FnFrame`, `QSETx (e, fld::f, ...)` ->
   `Ent (e).set (&qfields::f, ...)` (by name), `self` hoisted where the call graph proves it restored.
2. `python Misc/quakevr/game_types_explicit.py <files>`: step 3, the int <-> Str/Ent/Fn conversions named (types are
   strict: a converted file does not build until this has run).
3. `python Misc/quakevr/game_consts.py <files>`: step 4, the merged immediates named from the QuakeC comments
   (`qk::NAME`; regenerates `game_consts.h`).
4. `python Misc/quakevr/game_bi.py <files>`: step 5, `QBUILTIN (qb::x, ...)` -> `bi::x (...)` with typed arguments,
   compiler-driven (needs a built tree: it compiles each file alone with game_types_strict.py's command). A call it
   can't type is left and listed (usually a builtin missing from game_bi.txt or a return read the table calls void).
5. `python Misc/quakevr/game_calls.py <files>`: step 6, `QCPP_CALL` with its OFS_PARM stores -> `qc::f (args)` in the
   callee's parameter types (the thunk's reads), its value where the next statement read it from OFS_RETURN; a bare
   `bi::x (...)` whose value the next statement read -> the read becomes the call; `F(OFS_RETURN) = e;` read once by
   the next statement -> `e` in its place. Only what it proves unchanged (evaluation order, no other OFS_RETURN read
   left without its writer); the printed counts are what is left (`call_arg_order`, `call_stores_not_adjacent`,
   `ret_temp_kept`...): leave those in the mechanical form or rewrite them by hand with a local per argument. Needs no
   build (text only); after it, the build and, for code that already ran, the hashes. `--builtins` adds rule 4: a
   builtin's statement call (`QCPP_BUILTIN (s, n, fnum)` with its stores) -> `bi::name (args)` in game_bi.txt's
   parameter types; run it once more without the flag for the readers of their values.
   The new code's own functions: declare their entity / string / function parameters `game::Ent` / `Str` / `Fn` in
   `decls/<group>.h` (never `int`: the callers then pass `x`, not `x.ofs ()`). For converted code whose declarations
   say `int`, `python Misc/quakevr/game_params.py --apply` types them from the QuakeC signatures (it reads the QuakeC
   from git `ed5a18af4^`; for a mod converted from its own QuakeC, point `QC_REV` / `qc_sources` at it), then `--tidy`
   and `--fix scratch/game_params_touched.txt` (compile-driven, like game_types_explicit.py); `--unqualified <files>`
   for hand-written calls without `qc::`, `--unqualified --defs` for a definition whose parameter is unnamed.
   The returns the same way (qcidiom11): declare an entity / string / function return `Ent` / `Str` / `Fn`; for
   converted code still returning `int`, `python Misc/quakevr/game_returns.py --apply [--files a.cpp,...]` types them
   from the QuakeC (the declaration, the definition, each `return e;` as `Ent (e)` or the typed value `e.ofs ()` was
   read from, `Ent (qc::f (...))` copies dropped), then `game_params.py --fix scratch/game_returns_touched.txt` names
   each int use of a call (`qc::f ().ofs ()`).
6. Step 7, `self` (qcidiom11): `python Misc/quakevr/game_self.py --swaps <files>` turns a QuakeC swap
   (`oself = self; self = e; ...; self = oself;`) into `const SelfScope selfScope (e);` (game_ent.h; its own `{ }`
   block when statements follow the restore) where that is the same writes at the same points (no `return`, `break`,
   `continue` or `goto` out of the region, `e` a plain read); a swap it refuses (the printed reasons) stays as it is
   or is rewritten by hand. In new code write the scope directly: a `return` inside it then restores self too, which
   QuakeC didn't (usually the fix the QuakeC needed). `game_self.py --plan Quake/game` lists the functions that could
   take `self` as a parameter (they read it, never write it, make no dynamic call, and their callees are the same),
   with their caller counts: a new function reading self that is on that list's terms takes `Ent self` as its first
   parameter instead of `game::self ()`; its qc:: entry (the thunk the engine calls) reads the global.
   For converted code (qcidiom12): `python Misc/quakevr/game_self.py --apply <files|dirs>` gives the plan's functions
   `Ent self` (callers pass their own `self` where it is the global's, else `game::self ()`); run it again until it
   converts few (each round reaches the callers that only passed self on), then `game_self_unqual.py` (hand-written
   unqualified calls), `game_self.py --tidy Quake/game`, `game_gview.py`.
   Step 9's OFS_RETURN temporaries (qcidiom12; its run was reverted: the agrunt blade cases failed, GAME_CPP_IDIOMS.md
   "qcidiom12"; don't run it until that is understood): `python Misc/quakevr/game_rettemp.py <files|dirs>` gives a function a
   local (`retF` / `retI` / `retV`) for the return slot it used as a temporary, where every read's reaching writes are
   explicit and no callee reads the slot its caller left; new code never uses OFS_RETURN (a `qc::f` call returns its
   value; a typed function never writes the slot, so a read after one is stale: the copper hell knight's spread read
   one until qcidiom12).
7. Step 8, strings (qcidiom13): `python Misc/quakevr/game_strs.py <files|dirs>` names each `QSTR` / `QSTRS` string
   immediate in the file's `namespace qstr` (`qstr::monster_army`; idempotent: after a merge rerun it on the file), then
   `python Misc/quakevr/game_prints.py <files|dirs>` turns runs of `bi::dprint` / `bi::bprint` statements into one
   `game::dprint (pieces...)` / `game::bprint (...)` (numbers without `bi::ftos`), where the pieces are plain reads and
   the function reads no parameter slot (it prints what it refused). Text only; the build, then the hashes (and, for
   prints, a developer-1 console diff).
8. Step 9, control flow (qcidiom14): `python Misc/quakevr/game_flow.py --gotos --switch --state <files|dirs>`:
   `--gotos` turns the translation's jumps it can prove into structured code (a goto that falls through dropped,
   `if (C) goto L; S; L:` -> `if (!C) { S }`, the then-block's escape -> `else`, a jump to a `return` / the end ->
   that `return`, `L: frame.loop (); S; if (C) goto L;` -> `do { ... } while (C);`, the switch dispatch -> `switch
   (qcpp_case (x))`); `--switch` turns an `if (x == 1.0f) ... else if (x == 2.0f) ...` chain of 3+ tests of one plain
   value into `switch (qcpp_case (x))`; `--state` turns `QCPP_STATE(f, G->next);` into `self.state (f, G->next);`
   (game_ent.h's `Ent::state`) or `game::self ().state (...)`. Text only (`--dry` counts, `--left` lists the gotos left);
   the build, then the hashes. New code: no `goto` (structured statements), a `switch (qcpp_case (x))` on a float that
   holds whole numbers (a plain `switch` on an int), and a frame function's first statement `self.state (frame,
   G->next);` (game_frames.py reads it; QCPP_STATE still works).
9. `python Misc/quakevr/game_gview.py`, `python Misc/quakevr/game_frames.py`, `python Misc/trenchbroom/fgdgen.py
   --check`; the build regenerates the project lists.

After the remaining step (9: the late OFS_RETURN temporaries and the last `goto`s by hand, then
10, the C++ names) the same holds, with fewer passes: new QuakeC is written straight in 10.2's form (the passes above
are only for a whole converted mod, run in this order, each one's leftovers listed); the target style is whatever the
tree's newest converted files look like, and GAME_CPP_IDIOMS.md's step table says which pass produces which form.

Code that already ran (a port of existing game code rather than new code) is proven per pass by
`bash Misc/quakevr/game_idiom_hash.sh <tree> <label>` against a run before the pass (the 5 seeded scenes' state hashes
identical).

### 10.4 The checks before it ships

- The build: 0 warnings and the source checks (`game_types`, `game_gview`, `game_frames`, `game_fnum`, `game_bi`,
  `test_numbers`, `fgd`, `statics`, `std_uses`).
- A spawn census of the mod's map and a verdict-line test per feature (section 7; a test number in
  `Quake/game/test_numbers.txt`); `tests_for.py` for the existing tests the change reaches.
- Saves: `Misc/quakevr/saveload_test.sh <tree>`, a save made before the change loads (missing names ignored) and one
  made with it reloads; the function table only appended to.
- Section 9's pitfalls: tempstrings rotate (copy a `bi::ftos (...)` result before the next one), random-number order
  is state, a new engine -> game entry makes the server's VM current first.
