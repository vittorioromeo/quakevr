# Bringing another QuakeC mod in, and QuakeC -> C++ idioms (2026-11-29; paths final since the source switch)

Audience: future you and future agents who want to merge another popular QuakeC mod or expansion into this codebase
(his words, 2026-11-29: "collect notes regarding the migration in a document ... how to do that quickly and how to
translate QuakeC idioms to the new C++-based idioms"). Written while the one-time conversion of our own QuakeC runs
(qtune/qcconv workers). Since the source switch (qcswitch, 2026-11-29) the game code is C++ source in `Quake/game/`
and QuakeC is gone from the tree; names still in `<angle brackets>` or marked TODO are the idiomatic API of the
cleanup passes to come (section 6 lists what is settled). The facts about the generator, the proof and the pitfalls
are from QC_TO_CPP.md and ROUND26 "qc2cpp".."qc2cpp4", "qcprep", "qcconv" and are current.

Read first: QC_TO_CPP.md (the generator, the compare, the runbook), CODE_STYLE.md ("Scratch buffers and caches"),
ZANCLE.md (the std -> Zancle table). Rule files: `scratch/brief_rules.md`.

## 1. How our conversion was done, and how to bring in another mod quickly

### 1.1 What we did (and why it was cheap)

1. **A generator, not a hand port.** FTEQCC's compile already holds every statement with its symbols. `-cppout <dir>`
   (`Tools/fteqcc/qcc_cpp.c`, hooked by `cpp.patch`) writes each QuakeC file's functions as C++: one statement of
   bytecode = one C++ statement (macros in `Quake/game/game_rt.h`, then `Quake/vr/qccpp/qccpp_rt.h`), on the VM's own memory (`qcvm->globals`, the
   edicts), so builtins, saves, the engine's field lookups and the other (still interpreted) code see nothing different.
2. **Proven equal before anything was edited.** `Misc/quakevr/qc_cpp_compare.py <agent>`: seeded scenes run with the
   interpreter and with the C++ (`vr_qc_cpp 0|1`), every QuakeC field of every edict hashed at checkpoints
   (`vr_bench_statehash`) and the `profile` statement total compared. Then the whole test suite in both modes
   (`QVR_QC_CPP_RUN=0|1`), verdict case by case. Only after that did a readable pass touch the text.
3. **Readable passes, each re-proven** (QC_TO_CPP.md section 6, `Misc/quakevr/qc_convert/qc_passes.py`): gotos ->
   `if`/`else`/`for`/`break`/`continue` (`flow`); temps and locals to C++ locals; parameters to C++ parameters; typed
   fields/globals/`vec3`; counting dropped (`nocount`); `bool`/`int` where provable. After each: regenerate, compare, suite.
4. **The switch** (qcswitch): the generated C++ committed as source, one `.cpp` per former QuakeC file
   (`Quake/game/<path>.cpp` for `QC/<path>.qc`; a file FTEQCC wrote as several units joined), the runtime
   `Quake/game/game_rt.h`, the declarations `game_funcs.h`, `game_globals.h` (`G->name`), `game_fields.h`
   (`E(e)->name`), the function table `game_table.cpp`, the built-in progs image `game_image.cpp` (progs.dat's tables:
   saves, MP and name lookups keep working; since vmimage the C++ tables game_defs.cpp/game_table.cpp instead), `test_numbers.txt`. `QC/`, `progs.src`, `progs.dat`, FTEQCC
   (`Tools/fteqcc`) and the conversion tools (`Misc/quakevr/qc_convert/`, `qc_cpp_compare.py`) left the tree: the
   history has them (the last QuakeC tree is the parent of the qcswitch commits; `git show <it>:QC/...`).

### 1.2 Bringing in another mod WITH source (the quick route)

Our own mods (AD, Copper, Dwell, Quoth, Hipnotic/Rogue/Honey) were first merged as **QuakeC into our progs** (progs.src:
`ad/`, `copper/`, `dw/` folders, prefix remaps `ad_`/`cu_`/`dw_` in vr_rules.cpp, importers `ad_import.py`,
`copper_import.py`, `qc_import.py`), then converted with everything else. After the switch a new mod can take either
route; take **route A unless the mod is large or changing upstream**.

**Route A: compile it as QuakeC, generate C++ with our generator, commit the C++ (fast, proven).** The generator is in
the history since the switch: check out the last QuakeC tree (the parent of the qcswitch commits) in a scratch
worktree for `Tools/fteqcc/fteqcc64.exe -cppout`, `qc_passes.py` and `qc_switch.py`, and generate there.
1. Get the source (the mod's `progs.src` and `.qc`). Check its licence/credits (CREDITS.md); never commit id assets.
   Our FTEQCC builds it as is for most classic mods (they are vanilla QuakeC, some use the Quoth/Hipnotic extensions).
2. Put it in its own folder (`QC/<mod>/` in that scratch tree; its C++ goes to `Quake/game/<mod>/`), its files
   listed in its own `progs.src` fragment. Compile it **alone first** with `fteqcc64.exe -cppout <dir>` to a scratch
   folder: it must give 0 errors, and the generated C++ builds standalone. Fix compile errors in QuakeC (cheap).
3. **Namespace it.** Every global, field, function and constant gets the mod prefix (`<mod>_`), as `ad_`/`cu_`/`dw_` did
   (our rule: spawn functions are remapped by prefix, see vr_rules.cpp). Do the rename in QuakeC with a script before
   generating: name clashes are the main cost (1.4). Entity fields are the worst: they share one namespace with the
   engine's and ours (`QVR_FIELD` bindings, saves resolve by name); a mod's `.float ammo_nails` may already be ours.
4. **Wire the entry points** (1.3), **prove** (1.5), then run the readable passes the rest of the code already went
   through, and only then hand-edit.

**Route B: hand-port to idiomatic C++ from the start.** Only for a small mod (a weapon, a monster set) or when the
upstream is dead. Use the idiom table (section 2). You lose the proof, so first write the C++ test (step 1.5) against the
QuakeC original while it still runs in the interpreter.

### 1.3 Entry points to wire (what the engine and the rest of our game call)

| Entry point | Where it is found today | What to do for a new mod |
|---|---|---|
| Spawn functions (`monster_x`, `weapon_x`, `item_x`, `info_*` by classname) | `ED_LoadFromFile` finds the function by name; prefix remap in vr_rules.cpp | register `<mod>_` names in the function table (the generator emits it); add the remap prefix; entities in maps need FGD entries (`Misc/trenchbroom/fgdgen.py` reads the spawn functions) |
| `think`, `touch`, `use`, `blocked`, `th_*` | field holds a function index; saves store it by name | nothing to wire; keep the function names stable (a rename breaks old saves, 4.1) |
| Impulses and `ClientCommand`-style entry | `PlayerPreThink`/`PlayerPostThink`, `impulse` handlers in `QC/` (weapon switch, `W_ChangeWeapon`) | merge the mod's impulse numbers into our scheme (one impulse table; ours are in the weapon/cheat code and `QC/test_numbers.txt` for tests); never let the mod own `impulse 1-8` blindly: our VR weapon selection |
| Worldspawn setup | `worldspawn`, `StartFrame`, `main` | call the mod's init from our `worldspawn` chain, once, behind a map/mod check |
| Client hooks | `ClientConnect`, `PutClientInServer`, `PlayerPreThink`, `PlayerPostThink`, `ClientDisconnect`, `SetNewParms`, `SetChangeParms` | add calls at the end of ours; the mod's player code must not assume it owns `self.weapon`, view model, or `.v_angle` |
| Builtins | numbered in the progs, renumbered **by name** at load; our extensions in `vr_builtins*.inc` | map the mod's `#NN` builtins to ours by name; Quoth/FTE extension builtins we lack: add as a C++ function (2.9) |
| Fields the engine reads | `QVR_FIELD(name)` in `Quake/vr/vr_fields.inc` | only if the engine must see a mod field (rarely: use QuakeC-side state) |
| Cvars | `QVR_CVAR` rows, Debug menu pages | a mod's `cvar()` reads become `<cvar accessor>`; add a rule/menu row; new debug tools go in the Debug menu |

### 1.4 Resolving name clashes with our game code

- **Order of preference:** rename the mod's symbol (prefix) > share ours when the meaning is identical and ours is the
  canonical helper (see `Tools/qvr_checks` `canonical`: the QC helper rules; do not copy `crandom`, `anglemod`,
  `T_Damage`-style helpers: call ours) > never edit ours to fit a mod.
- Fields: unify only fields that mean the same thing in vanilla (`health`, `ammo_shells`, `items`, `weapon`,
  `currentammo`): they ARE vanilla's. A mod's extra `.float` is prefixed.
- Items/weapon bits (`.items` flags): bits are scarce (IT_* 0-31, plus hipnotic/rogue overlaps at 4096/8192/...).
  Allocate them the way the existing embedded mods did (look at how `ad/`, `copper/`, `dwell/` and vr_quoth.qc do it); do not
  reuse a bit another mod uses in the same map set.
- Functions with the same name in id's QuakeC (`W_FireAxe`, `ai_run`, `T_Damage`): those are the replaced-by-us code; the
  mod's versions are renamed and only called from the mod.
- `precache_*` strings, model/sound paths: keep the mod's paths under `progs/<mod>/` or the original path with the
  original asset; our `shipped cache` (make_shipped_cache.py) lists what is distributed.

### 1.5 Proving it

1. **Compile equality:** the QuakeC build has 0 warnings; the generator's C++ builds with `/W3 /WX` (and MSVC `/W4` was
   0 for all 821 files).
2. **Compare mode:** before the mod's C++ replaces anything, run the mod's own maps with `vr_qc_cpp 0` and `1`
   (`qc_cpp_compare.py <agent> <scene>`: scenes are defined in the script: add one per mod map; use `--control` first to
   see how much the scene varies against itself).
3. **Test it in-game:** a `*_test.qc`/C++ test per major piece (spawn census: every spawn function the mod has appears in
   a map and spawns; each weapon fires; each monster's `th_*` runs), numbered in `QC/test_numbers.txt` (the build fails on
   duplicates), with a final verdict line and `-QuitOn` (TESTING.md). Add the scene to the checklist as `{test:<scene>}`.
4. **Suite**: only the groups that exercise shared code; the mod's code is isolated if namespaced.
5. For route B: write the C++ test first against the interpreter's QuakeC (a `vr_bench_statehash` over N frames with the
   same seed), then port until the hash is equal. If the hash cannot be equal (random order changed), compare
   behaviour counts (kills, damage totals) over several seeds instead and say so.

### 1.6 Without the source (decompiled progs)

Treat it as a last resort: no names, no comments, locals as `local_N`.
1. Decompile with a progs decompiler for its progs.dat (FTEQCC has a decompile mode; **no downloads or installs without his approval**; Dwell was done by
   reverse engineering only, his rule). Check the licence first: we need the author's permission, or the mod must be free to modify.
2. Better than decompiling to text: **feed progs.dat to our own pipeline**: an engine with the interpreter runs any
   progs (since vmremove, 2026-11-29, this engine refuses a foreign progs.dat: build origin/next from before vmremove
   for the original's runs), and the FTEQCC decompile/`-d` output
   is only for reading. For merging, recover the QuakeC (decompile), fix names by the function/field/global tables in the
   progs (they keep names; locals are lost), recompile with our FTEQCC, **diff the recompiled progs' behaviour** (statehash
   compare against the original progs run in the interpreter), then continue as 1.2 route A.
3. Edit nothing semantic until the compare is equal; name locals as you learn them.

## 2. The idiom table: QuakeC -> C++

Today's generated C++ (before the readable passes) is a macro-per-statement text over the VM's memory; the table gives
the **target idiom** and what the generated code looks like now so you can read it. `<...>` TODO = the cleanup passes'
API, still open (`Quake/game/game_rt.h`, `game_funcs.h` are today's).

| QuakeC | Generated C++ today | Idiomatic C++ target | Notes |
|---|---|---|---|
| `entity` (`self`, `other`, `world`) | `int` byte offset from `qcvm->edicts` (`PROG_TO_EDICT`), `g::self`, `g::other`, `world` is 0 | `edict_t*` (or an `Ent` handle: `<Ent>` TODO) | `!ent` is "is world" in QuakeC: `ent == world` or `isWorld(ent)`; a free-and-reused edict is the same pointer: keep `.freetime` checks |
| `self`, `other`, `time`, `world`, `msg_entity`, `parm1..16` (globals) | `g::self`, `g::time` (`F(ofs)`) | `g.self`, `g.time` (named struct members or functions: `<G>` TODO) | **Self-swapping is global state:** a function that sets `self = x` and calls something that reads `self` becomes a parameter (2.8) |
| entity field `self.health` | `qg`-relative `fld::health` offset + `OP_LOAD_F` | `ent->v.health` through the generated edict struct (offsets from the field table) | extra QuakeC fields (`.float x`) live after the engine's `entvars_t`: keep the offsets from the field table so saves by name keep working |
| `.float`/`.entity`/`.string`/`.vector`/`.func` types | float / int offset / `string_t` / 3 floats / function index | `float`, `edict_t*`/offset, `string_t`, `glm::vec3`, `QcFn` TODO | keep field **types** equal; saves write by type |
| `vector` | three consecutive globals/fields; `V(ofs)` | `glm::vec3` by const ref/value | `v * v` is dot in QuakeC (`OP_MUL_V`): `glm::dot`, evaluated `(a0*b0 + a1*b1) + a2*b2` when proving equality (no FMA); `v * f` is the scalar scale; `vlen`, `normalize`, `vectoangles`, `makevectors` (sets globals `v_forward/v_right/v_up`) -> functions returning vectors, but keep writing the three globals while other code reads them |
| `'0 0 1'` vector literal | three float literals | `glm::vec3(0, 0, 1)` or a `constexpr` | constants in QuakeC are folded as floats; do not use doubles |
| `float` used as bool | float, `if`/`ifnot` test the 32 bits (`-0.0` is true; string true when offset != 0) | `bool`, only where provable | `if (x)` of a float is true for NaN and -0.0 in QuakeC; keep `x != 0.0f` semantics only if the compare stays 0, and say so |
| `float` as int/flags (`.items`, `.spawnflags`, `.flags`) | float, `OP_BITAND`/`OP_BITOR` convert with `(int)` | `int`/`unsigned` with `&`,`\|`; bitflags as `enum class` flags `<Flags>` TODO | `(int)` conversion out of range is x64's 0x80000000: do not "fix" it in the proof phase; a flag read from the engine's float must be cast once |
| `string`, `string_t` | offset into progs strings / engine strings / tempstrings | `string_t` + `PR_GetString`; a `const char*` only inside one call | strings compare by **contents** (`==`, `!=`, `!s` is null or empty); `OP_NE_S` stores strcmp's value, not 0/1. **Tempstrings** (`ftos`, `vtos`, `strcat`) rotate: copy before the next call that makes one. No `std::string` in game code |
| `string` concatenation, `ftos`, `sprint` | builtins | `snprintf`/Zancle string into a fixed buffer, then `sprint(ent, buf)`; or `za::String` kept in scratch | never allocate per call (rule 3.1) |
| `think = fn; nextthink = time + 0.1;` | field stores (a function index) | `ent->v.think = &Fn; ent->v.nextthink = g.time + 0.1f;` (a function pointer or table index: `<ThinkFn>` TODO) | **float time:** `time + 0.1` is computed in float (`OP_STATE`: **double** for `time + 0.1`: keep it). `nextthink` of 0 = never; `time` is the server's per-frame time, the same for a whole frame |
| `$frame a b c` + `void() fn = [$a, next] { ... }` (state macro) | `OP_STATE`: sets `.frame`, `nextthink = time + 0.1` (double), `.think = next` | a table of `{frame, next}` plus the body; or `ent->v.frame = a; think(ent, next)`; a generator for `$frame` runs | the state machine is data: keep as a `constexpr` table of frames/functions so animations can be reused |
| `find(start, field, value)` loops, `nextent`, `findradius` | builtins in `while (e) { ... e = find(e, classname, "x"); }` | `for (edict_t* e = find(world, ...); e; e = find(e, ...))` -> a range-for over a lazily evaluated iterator (`<EntRange>` TODO) | `find` of a **string field** compares strings by contents (the engine's hash index `vr_edict_index` is behind it: `OP_ADDRESS` watches and `OP_STOREP` hooks are `VR_EdictIndex_Address/Stored`; a direct C++ store to a watched field needs the same hook: use the field setter) |
| `if (self.classname == "a") ... else if (== "b")` chains | string compares in sequence | `switch` on an enum/hash (`classKind(self)`), or a table keyed by `string_t` | strings must be compared by contents, not by pointer; precompute `string_t`s at precache time |
| `if (self.weapon == IT_X) ... else if ...` chains | float compares | `switch (int(self.weapon))` or a jump table (`constexpr` array indexed by weapon) | float compares of whole numbers are exact; the `switch` only works after the cast to int |
| builtins (`#NN`: `traceline`, `setorigin`, `sound`, `random`, `findradius`...) | `QCPP_BUILTIN(s, n, fnum)`: through `qcvm->builtins[]` with the `OFS_PARMn` copied in | **direct C++ calls** (`traceline(a, b, nomonsters, ent)` returning a struct) | step 6.2 of the cleanup: no `OFS_PARM` marshalling; `G_FLOAT` reads gone. Builtin returns that QuakeC reads from globals (`trace_fraction`, `trace_endpos`, `trace_ent`...) become a returned struct, but while mixed code reads the globals, write them too |
| `precache_model/sound` | builtin; only valid in the spawn/`worldspawn` phase | same call inside the C++ spawn function | precache ordering decides model/sound indices: **savegame/MP indices must stay stable** (precache order change = stale index in a demo/save) |
| `localcmd`, `stuffcmd`, `cvar`, `cvar_set` | builtins | `Cbuf_AddText`/`Cmd_*`, `Cvar_VariableValue` through the engine directly; hot values as cached pointers (`cvar_t*` at init: file-scope named variable, no function-static) | `localcmd` runs at the end of the frame, `stuffcmd` is per client; **never** let a mod `stuffcmd` a cvar of ours |
| function value `.th_melee = fn`, `.touch`, `.use`, `.blocked`, `.th_pain` | index in the field | function pointers (`void (*)(edict_t* self)`), registered in the function table by name for saves/spawn | `self` as parameter instead of global (2.8); in C++ the functions are **called** by the engine from `SV_RunThink`, `SV_Impact`, `SV_Physics_*` through the table |
| `self = other; ...; self = oldself;` | globals stored and restored | pass the entity as a parameter; if a callee still reads the global `self` (not yet converted), use a scoped swap (`<SelfScope>` TODO: RAII sets `g.self`, restores on scope exit, incl. early returns) | most subtle bug source: a forgotten restore breaks the following statement's `self`; always restore on **all** return paths |
| `touch`/`use`/`blocked` callbacks | engine sets `self` (the entity touched) and `other` (the toucher) | `void touch(edict_t* self, edict_t* other)` | the engine passes through globals when calling the C++ via the table: a generated thunk copies `self`/`other` in |
| `spawnflags` | float bits | `int flags = (int)ent->v.spawnflags; if (flags & SF_X)` | `(int)` of float, never `&` on float; named constants as `constexpr`; **deathmatch-only** bits (e.g. `SPAWNFLAG_NOT_DEATHMATCH`) are filtered by the engine before the spawn function runs |
| `random()` | builtin `#`: a deterministic RNG seeded in the engine (`vr_bench_statehash` needs the same sequence) | the engine's own RNG (`<Random>` TODO), **not** `std::rand`; same call count/order per frame while proving | adding or removing a random() call shifts every later roll: tests that fix a seed break. The armed-replacement roll saves and restores RNG state so it does not shift the sequence (agbayonet) |
| `crandom()` | QuakeC `2*(random()-0.5)` | same expression, or a helper `crandom()` | calls `random()` once |
| `world` (entity 0) | the first edict; `ent.classname == "worldspawn"` | `edict_t* world = edicts + 0` | `setorigin(world, ...)` and field writes to world are errors while the server is active ("assignment to world entity": `QCCpp_WorldError`): keep the check in a debug guard |
| `bitflags` (`.items`, `.flags`, `.effects`) | `.flags = .flags \| FL_X` through `OP_BITOR` | `ent->v.flags = int(ent->v.flags) \| FL_X` helpers (`addFlag(ent, FL_X)`) | `FL_*`/`IT_*` constants as `constexpr int`; EF_* the same |
| `save`d state: globals with `DEF_SAVEGLOBAL`, `.field` values | saved **by name** (`ED_WriteGlobals`, `ED_Write`, `ED_ParseEpair`) | keep the field/global names, and the field types, in the table; a rename needs an alias | save header's `progs %04x` becomes the build hash. Anything in a C++ **static** is NOT saved: game state belongs in edict fields or the named, saved globals |
| `//`-commented debug tests (`*_test.qc`) | `VR_TestImpulse` dispatches by impulse number; `Quake/game/test_numbers.txt` | a `QVR_QC_TEST(num, fn)` registry row (`test_registry.py`), `vr_tests [filter]` | tests keep their impulses, cvars and verdict lines |
| `float` loops over `nextent`/`for (e = nextent(world); e; e = nextent(e))` | `OP_CALL` of the builtin | range-for or `for (int i = 1; i <= maxclients; ++i)` through `edicts[i]` | keep the edict **order**: a `find` returns in edict order, and several tests depend on the first match |
| `random() < 0.5` / `random() * n` -> `rint`/`floor` | float builtin math | `za::` math (`Math/Floor.hpp` etc.), keep float | `floor`/`ceil`/`rint` equal; `int(f)` is a truncation, `(int)floor(f)` differs for negatives |
| `ftos(x)` / `vtos(v)` | tempstrings | `snprintf("%g", x)` is **not** the same as `ftos`: call the engine's `PF_ftos` formatting (check its exact format) when the text is shown or compared | |

Not in the table because the engine owns it: networking, `WriteByte`/`MSG_*` (call the same builtin), `setmodel`/
`setsize`, `walkmove`/`movetogoal`/`droptofloor`, `makestatic`, `changelevel`, `lightstyle`, `centerprint`.

### 2.x Idiom notes the table cannot hold

- **Think dispatch and the call stack.** In QuakeC each think is a call from the engine with `self` set. In C++ the same:
  `SV_RunThink` sets `g.self`/`g.other`/`g.time` and calls the function through the table. Do not recurse a think into
  another think of the same entity in one statement (QuakeC could not either).
- **Statement counting / runaway.** QuakeC has a runaway-loop guard (16M statements); the C++ has `QCPP_COUNT` until
  `nocount`. After the switch the guard is a call depth + iteration guard: put one in every `while(true)` you hand-write.
- **Locals.** QuakeC locals are **static** unless the function is recursive (FTEQCC `-Olo` shares slots); a function that
  reads a local before writing it on some path keeps its value from the last call ("private locals"). The generator keeps
  those functions on global slots. In hand-written C++ a local is fresh every call: this is a **change** in behaviour for
  such functions: find them (the generator keeps them on global slots; `qc_passes.py --check` counts what it cannot rewrite) and decide per function.
- **Frame macros.** `$frame` lists and `[$frame, next]` state functions: translate them with a script (the generator
  already resolves them to `OP_STATE` + a function); in C++ write them as a `constexpr` animation table consumed by one
  helper, not as 100 functions.
- **`.nextthink` precision.** `time + 0.1` is computed in double and stored as float by `OP_STATE`; copying
  `time + 0.1f` produces a different bit pattern in about 1 of 3 frames. Keep the double expression.

## 3. Rules for the converted code

1. **No dynamic allocation in game code.** No `new`/`malloc`/`std::vector`/`std::string` in per-frame paths, in
   spawn functions, or in anything an entity think calls. State is edict fields, named file-scope variables, or the
   file's `mem::Scratch`/`mem::Cache` (CODE_STYLE.md: "Scratch buffers and caches"). **No function-local `static`
   (or `thread_local`) except `static constexpr`:** a mod that kept state in a QuakeC global (`float myglobal;`) becomes
   a named file-scope variable, marked as game state (and saved if QuakeC saved it: `DEF_SAVEGLOBAL`).
2. **Zancle over std.** `za::Vector`, `za::String`, `za::StringView`, `za::min/max/abs`, `za::sort` (stable sort
   needs `za::stableSort`/`insertionSort`), not `std::`; include only the headers used (ZANCLE.md: the table; `qvr_checks
   std_uses` enforces). Watch float/double overloads when converting `std::` math: Zancle takes exactly `float`/`double`.
3. **GLM vectors.** `glm::vec3`, `glm::dot`, `glm::cross`, `glm::length`; do not mix `float[3]` and `vec3` in one API;
   a QuakeC `vector` passed to a builtin is three floats, so keep them contiguous (a `glm::vec3` is exactly that).
4. **Data locality.** Entity state is already contiguous in `edict_t`; tables for frames, weapon data, monster
   stats are `constexpr` arrays (not per-entity strings); keep hot per-frame loops over arrays of `{data}`, not over
   `find()` by classname each frame (cache the list, the engine hash index exists for the rest).
5. **Keep float semantics while proving equality.** All arithmetic in float (never silently double: `0.1` vs `0.1f` is
   different bits), in the QuakeC's operation order (the generated files build with `-ffp-contract=off`; keep it for
   game code until the proof is done), no `-ffast-math`, no `fmaf` contraction, same `(int)` conversions, same order of
   `random()` calls, same iteration order of `find`. Optimisations (reordered sums, `bool`, `int`) come **after** the
   state hashes are equal and are re-proven one at a time.
6. **Names stay.** The QuakeC identifier is the saved name: fields, globals and function names do not change in the
   conversion; renames get an alias in the table (old saves load).
7. **Tests and the Debug menu.** Any debug tool you add goes into the Debug menu pages; every test has a final verdict
   line and a number in `test_numbers.txt`.
8. **No `<cstdlib>`-style hidden allocations:** `qsort`, `std::sort`, `std::function`, exceptions: none in game code.

## 4. Pitfalls found during our conversion (ROUND26)

1. **Tempstrings and zone strings are the builtins' business.** The C++ must not hold a `const char*` from `PR_GetString`
   across a call that makes another tempstring (the ring is small): copy to a buffer. (QC_TO_CPP.md section 2.)
2. **Hash gating hides stale generated code.** The generated C++ binds to the progs by a hash of statements + function
   names; a QuakeC edit without regenerating prints why and keeps the interpreter: **a "green" test with `vr_qc_cpp 1`
   can be running the interpreter**: always check `vr_qc_cpp_info` (qc2cpp, qc2cpp3).
3. **Build metadata batching.** Adding the generated files to `ClCompile` once per metadata batch compiled each file 9
   times (~15 min): add once, extend in place, from the generator's own list (`qc_sources.txt`), with stable names, so an
   edit recompiles its own files (qc2cpp).
4. **Builtins are renumbered by name at load** and the engine's own fields come after the progs' (`PR_MergeEngineFieldDefs`):
   builtin numbers and the engine's field offsets stay out of any hash that must survive a rebuild (qc2cpp).
5. **A progs-wide flake is not always the code under test.** `flash_grab` (timing), `reload`'s count, `agrunt_206`,
   `ragdoll_guard`, `combat_48`/`bots_dm4` varied in the interpreter too: always run the interpreter against itself
   (`--control`) before blaming a step; 317 of 321 cases equal on first pass, the 4 flaky ones equal on reruns (qc2cpp4).
   Low-impact runs (his game running) change CPU counts: `bots_dm4`/`combat_48` differed there and passed at full priority.
6. **A real-time value in game state breaks the compare.** `stl_light` differed after a load because the client's light
   reading was sampled 0.1 s after the previous one, so the first reading after a load set the phase of all later ones
   (a signon one frame later): sample on the tenth-second grid of `cl.time`. Also `vr_posetime` and the hands' motion
   history `mh_*` come from the clock: left out of the hash (`--control` shows they differ between interpreter runs).
7. **`vr_qcexec_stats` counted nothing under C++.** Tools that look inside the interpreter (opcode stats, `traceon`,
   `vr_qcexec_bench/_run`) do not see C++: they force the interpreter or say so. After the switch they go.
8. **`vr_qc_cpp_info` crashed at the first binding check:** no VM was current for `PR_GetString` before any QuakeC ran;
   the code now makes the server's VM current (`progs::ServerVm`). Any new engine -> game entry must make its VM current first.
9. **MSVC `/W4` C4702 (unreachable code)** only from QuakeC's implicit `return` after an explicit one: the generator now
   writes only statements some path reaches (443 counts, 289+7 returns, 147 gotos removed, nothing added). Hand-ported
   code should not write code after `return` either.
10. **Locals and parameters are slots, not C++ variables:** parameters sit in `OFS_PARM0..7` (3 slots each), copied into
    the callee's locals at entry; a callee's locals are **saved on a locals stack** and restored at exit (recursion, and
    `-Olo` overlap). Converting to C++ locals breaks "private locals" functions silently (2.x). `argc` is set per call.
11. **`OP_STATE` computes `time + 0.1` in double**; `OP_MUL_V` is `(a0*b0 + a1*b1) + a2*b2`; `OP_AND`/`OP_OR` are float
    truth with no short circuit (the operands are already computed); `OP_NE_S` returns strcmp's value, not 0/1;
    `OP_BITAND`/`OP_BITOR` convert with `(int)` (x64 gives 0x80000000 out of range): the generator never folds them at
    compile time. A hand port that "cleans these up" changes behaviour (QC_TO_CPP.md section 2).
12. **`OP_ADDRESS` on world** while the server runs is the "assignment to world entity" error; do not remove the check
    when converting field stores.
13. **The edict index hooks.** `findradius` and string `find` use a field-watched index: stores through `OP_STOREP` call
    `VR_EdictIndex_Stored`; a direct C++ store to a watched field must call the same hook (fold it into field setters in the
    cleanup, never drop it).
14. **`rand`/`random()` order** is part of the state. New random calls shift every later roll; a bayonet roll was made
    seeded and state-saved so the sequence stayed unchanged (agbayonet). Do the same for anything added during the
    conversion.
15. **Saves:** names resolve fields, globals and function values; a C++ static is not saved; the save header's progs CRC
    needs a build hash; old saves must load after the switch: test it with a beta save (QC_TO_CPP.md section 6, step 5).
16. **Android builds the same files** into `libquakevr.so` (CMake `QVR_QC_CPP`): the generated C++ gave no speedup on the
    Quest against the fused VM (x0.98 a statement) and the library is large (358 MB unstripped, APK 41 MB). The
    readable passes are the only way to gain there; do not expect it from the mechanical C++.
17. **`QC` dependants besides the compiler:** `fgdgen.py` (spawn functions and comments), data scripts that read QC
    constants (agammo_table.py, monsters_data.py, groups_data.py, cvar_inventory.py, dwell_data.py), qvr_checks
    (`qc_compiles`, `progs_format`, `cvars_qc`, `test_numbers`, `canonical`): when a mod's code leaves QuakeC, re-point each
    (qc_switch.py's edit list names them).
18. **`qc_cpp_compare.py` takes the worktree's name** (run.sh's argument), not its path: with a path every run printed
    nothing and the first scene failed (qc2cpp4).
19. **Never assume a mod's classnames are unique to it:** several mods spawn `item_*`/`weapon_*` with the same names but
    different models; the prefix remap (`ad_`/`cu_`/`dw_`) is applied by map pack (`vr_rules.cpp`): a mod without its own
    prefix will override ours when it loads.
20. **A foreign progs still loads.** `-game <mod>`, the `game` command, or a quakevr folder with no progs.dat loads the
    interpreter's progs, VR gameplay off (`checkGameCode` warns when `handpos` is missing). Merging a mod is therefore
    always **into our game module**, not beside it.

## 5. A checklist for the next mod

- [ ] Licence/credits recorded (CREDITS.md); no id assets committed.
- [ ] Source compiles alone, 0 warnings, in its own folder, every symbol prefixed.
- [ ] Generated C++ builds with our flags (`/W3 /WX`, `-ffp-contract=off`) and MSVC `/W4` is clean.
- [ ] Entry points wired (1.3): spawn names, impulses, hooks, builtins, cvars, FGD entries; Debug menu rows added.
- [ ] Spawn census and per-feature tests with verdict lines; test numbers claimed.
- [ ] Compare scene added; `--control` run first; both modes equal.
- [ ] Saves: a save made with the mod loads; old saves without the mod load.
- [ ] Assets: precache paths, shipped-cache list, no hash/size collisions with ours.
- [ ] Idioms rewritten with the table (section 2), then the rules of section 3 checked.
- [ ] The mod's ROUND26 section: what was merged, what was cut, names and numbers claimed.

## 6. What is settled, and what the cleanup passes still name

- *Settled by qcswitch (the source switch, QC_TO_CPP.md section 10):* the paths. `Quake/game/<path>.cpp` per former
  `QC/<path>.qc` (one file per QuakeC file: the units FTEQCC split at each `#include` are joined; the anonymous
  namespace's `g::`/`fld::`/`qb::` offsets merged), `Quake/game/game_rt.h` (the runtime: was qccpp_rt.h),
  `game_funcs.h`/`game_globals.h`/`game_fields.h` (were qc_funcs.h/qc_globals.h/qc_fields.h), `game_table.cpp` (the
  function and field tables; a test function's entry `QVR_TEST_FN`), `game_image.cpp` (the built-in progs image:
  progs.dat's tables at the switch, CRC 3d29; a release's test functions' names blanked at its load),
  `Quake/game/test_numbers.txt` (its dispatch lines name the `.cpp` files; qvr_checks reads the C++). Entity docs:
  each spawn function keeps its `/*QUAKED ...*/` comment above it (fgdgen.py reads it), the spawnflag constants
  fgdgen resolves are `Misc/trenchbroom/spawnflag_consts.txt`. The release flavour is `QVR_NO_TESTS` (game_rt.h:
  `QVR_TESTS` unless it), test files wrapped whole in `#ifdef QVR_TESTS`.
- *Settled by vmimage (QC_TO_CPP.md section 12):* game_image.cpp is gone. The engine builds the server's progs at each
  load from the C++ tables: game_table.cpp (functions: name, C++, a builtin's number; fields), game_defs.cpp (the
  globals' definitions and initial values, the string immediates' texts) and game_frames.cpp (the dequant's frame
  table, generated from the code by `Misc/quakevr/game_frames.py`). A new global, field or function the engine or a
  save names is a member and a table line (CODE_STYLE.md, "Game code: globals, fields and functions"). A mod brought
  in later adds its functions, globals and fields at the ends of those tables (its own offsets after ours).

- *Settled by qcconv1's step 1 (generated, QC_TO_CPP.md section 8):* globals are `G->name` (qc_globals.h's
  `qglobals` over `qcvm->globals`), fields `E(e)->name` (qc_fields.h's `qfields` over `edict_t.v`), vectors
  `glm::vec3`, field stores `QSETF/QSETI/QSETV3(e, fld::f, s, v)` (the world check and the edict index's hooks), an
  entity is still the `int` byte offset, a string `int` (`QSTR(ofs, "text")` for constants), typed functions
  `float qc::f (float a, glm::vec3 b)` called `QC(s, qc::f, a, b)`, the table's thunks `qct::f` (OFS_PARM* in), builtins
  `QBUILTIN*(s, qb::name, args)` (OFS_PARM* still), function values `QCALLD*`. The rest of this list stays open.
- *Settled by qcconv2 (QC_TO_CPP.md section 8, "qcconv2"):* a typed function is called as itself and returns its
  value (`t0 = d * qc::VR_AG_Speed();`, `return QRET(t0);`); no statement numbers in calls (`QBUILTIN(qb::name,
  args)`, `QCALLD(fv, args)`); hot builtins are C++ functions in `namespace qbi` (`qbi::cvar_hget(h)`, `qbi::vlen(v)`,
  `qbi::max_(a, b)`, sin/cos/sqrt/floor/ceil/fabs/rint/normalize/min/random): a new builtin worth calling straight
  gets a `qbi::` function (its PF_* exactly) and a row in qcc_cpp.c's `cg_bis`; `a && b` is C++'s again, whole-number
  chains are `switch (qcpp_case(x))`. Off MSVC the game code builds with `-fno-strict-aliasing` (fields are read and
  written as floats and ints).
- the entity type (`edict_t*` vs a handle), `Ent`, and the globals struct (`g.self`, `g.time`) and its scoped self swap;
- the function-pointer type for think/touch/use and the table's registration macro; the thunk for engine -> game calls;
- `QcFn`, `<Flags>`, `<EntRange>`, `<ThinkFn>`, `<SelfScope>`, `<G>`, `<Ent>` placeholders in section 2;
- where the `$frame` animation tables live and the helper that runs them;
- the builtins' direct C++ signatures and the trace result struct (section 2, the builtins row);
- the hot-reload module's rules (what state must live in the engine's memory: no function statics, no pointers kept
  across a reload);
- paths: `Quake/game/` layout, `game_rt.h`, `qc_funcs.h`, `qc_image.cpp`, `test_numbers.txt`'s final location;
- the final `qc_convert.py` stage names if they change.
