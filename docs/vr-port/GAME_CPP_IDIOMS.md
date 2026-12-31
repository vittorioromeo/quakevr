# Game C++: from the mechanical translation to idiomatic code

His goal (2026-11-28/29, again 2026-11-30): the game code, correct as C++ since the source switch, becomes idiomatic
C++: Zancle not `std::`, GLM, `switch`/jump tables, no dynamic allocation. This is the target style, the layer it is
written on (`Quake/game/game_ent.h`), a migration path that keeps saves, the function table and the engine interface
working at every step, the effort, what a script can do, and the proof of concept (`hip_clock.cpp`, qcidiom3).
QUAKEC_MIGRATION.md is how the game code works today; QC_TO_CPP.md is the history.

## 1. Where it stands (census of Quake/game, 2026-11-30, the tables excluded)

711 files, 1.20 M lines, all still the shape FTEQCC's `-cppout` wrote (one QuakeC statement, its comment above it):

| Construct | Count | What it is |
|---|---|---|
| `QCPP_ENTERF` / `QCPP_LEAVE` / `QRET` | 24,823 / 40,734 / 10,241 | the VM frame entered and left by hand on every return path |
| `QSETF/QSETI/QSETV3(e, fld::x, <stmt>, v)` | 41,329 | a field store: world check, edict-index hooks, a dead statement number |
| `E(G->self)->x` / any `E(e)->x` | 38,128 / 69,974 | a field read through the `self` global, re-read every time |
| `G->x` | 218,102 | a global (including the merged immediates: `G->TRUE_` read as START_OFF, `G->cVR_OffHand` as 0 or `""`) |
| `QBUILTIN*` / `qbi::` | 31,159 / 14,956 | a builtin through OFS_PARM marshalling / as a C++ value function |
| `qbi::cvar_hget` | 4,358 | a cvar read by handle (since agent/gamesettings the cvar itself: `qvr::vr_x.value`) |
| `QSTR(ofs, "text")` | 36,979 | a string immediate: the string_t in a global slot |
| `QCPP_CALL` + `OFS_PARM*/OFS_RETURN` | 13,625 + 53,403 | an untyped call: arguments through the VM's parameter slots |
| `QI(...)` / `QF(...)` | 40,999 | float bits as int (truth tests, flags) and back |
| `QCPP_STATE` | 12,452 | a frame function's `[frame, next]` |
| `goto` | 936 | the generator's jumps (`else if` chains, loops) |
| `qct::` thunks | 24,822 | the table's entries (parameters from OFS_PARM, OP_DONE's copy) |

(`scratch/qcidiom3_census.py` counted these; rerun it to track progress.)

## 2. What must not change (every step keeps these)

1. **Saves.** Fields and globals are saved and loaded by name, function references by function name, entities by
   number. A field's or global's offset, type and name stay; `qfields`/`qglobals` keep their layout (a typed member must
   be 4 bytes, standard layout, same alignment). No game state in C++ statics.
2. **The function table.** A function's number is its game_table.cpp index (append only); think/touch/use fields hold
   numbers; spawn functions are found by name. Rewriting a function's body never changes its table line.
3. **The engine interface.** The engine reads `entvars_t` (the first fields) and calls game functions through the
   table's `qct::` thunks with OFS_PARM*/OFS_RETURN and `pr_global_struct->self/other/time`. Builtins (`PF_*`) take
   OFS_PARM*. All of that stays until a step says otherwise.
4. **Bit-identical behaviour.** The same float steps in the same order (`-ffp-contract=off`), the same random-number
   draws, the same statement counts (`thinkcost`, `instr_total`) unless a step changes them on purpose, the same hooks
   (the world-store error, the edict index's watch).
5. **The tools that read the game code** keep working: `game_frames.py` (frame table), `fgdgen.py` (entity keys and
   spawnflags from each function's QuakeC comments), `qvr_checks test_numbers` (dispatch branches from the
   `// if(x == N)` comments), `game_unity.py` (unity groups), `tests_for.py`.

## 3. The target style

The proof of concept, `clock_setpos`, before (the translation) and after (on game_ent.h):

```cpp
void clock_setpos ()                                   // before
{
	QCPP_ENTERF(6492, 6);
	float pos, ang, seconds;
	int t0;
	seconds = G->time + E(G->self)->cnt;
	...
	if (QI(QCPP_SNE(E(G->self)->event, I(616))))
	{
		if (E(G->self)->ltime > ang)
		{
			t0 = E(G->self)->target;
			QSETI(G->self, fld::target, 366356, E(G->self)->event);
			qc::SUB_UseTargets();
			QSETI(G->self, fld::target, 366359, t0);
		}
	}
	QSETF(G->self, fld::angles_x, 366363, ang * E(G->self)->movedir.x);
	...
	QCPP_LEAVE(); return;
}

void clockSetPos (Ent self)                            // after
{
	const FnFrame frame (fnum::clock_setpos, 6);
	const float seconds = game::glob ().time + self->cnt;
	float pos = seconds / self->count;
	pos = pos - qbi::floor (pos);
	const float ang = 360.0f * pos;
	if (!self.str (&qfields::event).empty () && self->ltime > ang)
	{
		const int target = self->target;
		self.set (&qfields::target, self->event);
		qc::SUB_UseTargets ();
		self.set (&qfields::target, target);
	}
	self.set (&qfields::angles, ang * self->movedir);
	qc::RotateTargetsFinal ();
	self.set (&qfields::ltime, ang);
}
```

Rules of the style: `self` (and any entity) is a typed value, passed as a parameter where the callers allow; reads
are `e->field`, stores `e.set (&qfields::field, v)` (never `E(e)->x = v`); locals declared where they are first set,
`const` when they are not changed; one frame object instead of a `QCPP_LEAVE` on every return; no statement numbers;
named constants (`constexpr`) instead of the merged immediates; `switch` on whole numbers; glm vectors whole when the
QuakeC stored the three components one after another with nothing between.

## 4. The layer: game_ent.h

Header-only, no state; each operation is the access, check and hook of the game_rt.h macro it replaces, so a file
rewritten on it compiles to the same memory traffic (the PoC's code is smaller: 752 instructions against 1,184,
because `self` stays in a register instead of being re-read through `G->self` after every store).

- `game::glob ()`: the globals as `qglobals &` (`glob ().time`).
- `game::Ent`: an entity (its byte offset, 0 = world). `e->field` reads `qfields`; `e.set (&qfields::f, v)` for float,
  `glm::vec3` and int fields (and `Str`/`Ent`/`Fn` into an int field) does QSETF/QSETV3/QSETI's world check and edict
  index hooks; the field offset comes from the member pointer, folded to a constant. `e.str/ent/fn (&qfields::f)` read
  an int field typed. `isWorld ()`, `explicit operator bool` (QuakeC's `if (e)`), `==`.
- `game::self ()`, `game::other ()`: the globals as entities.
- `game::Str`: a VM string. `Str::imm (ofs)` a converted immediate, `Str::engine ("text")` a static one, `c_str ()`,
  `empty ()` (QCPP_SNOT), `==` by contents.
- `game::Fn`: a function reference (its number); `game::call (fn)` (QCALLD).
- `game::FnFrame frame (num, n)`: the VM frame for the scope (QCPP_ENTERF/QCPP_LEAVE); `frame.loop (n)` is QCPP_LOOP.
  It restores the depth it found rather than decrementing it.
- `game::truthy (f)`: QuakeC's truth of a float by its bits (`-0` is true, as the VM's IF tests it).
- `game::bi::<name> (...)`: every builtin as a typed call (game_bi.h, generated from Misc/quakevr/game_bi.txt: step 5;
  a file names them `bi::find (G->world, fld::targetname, s)` through its `namespace bi = game::bi;`).
- `game::doneReturn ()`: a void thunk's OP_DONE copy.

## 5. The migration path

Each step is behaviour-identical (proof: the scripted state hashes, the targeted tests, saveload) and can stop after any
file: old and new files link together, because the table, the decls headers and the globals do not change.

| Step | What | Automation | Effort | Risk |
|---|---|---|---|---|
| 1 | The layer (game_ent.h), the unity script's `fnum` and header, fgdgen reading `self->f` / `self.set (&qfields::f` | done (qcidiom3) | done | - |
| 2 | Frames and stores: `QCPP_ENTERF`+`QCPP_LEAVE`/`QRET` -> `FnFrame` + plain `return`; `QSETx(e, fld::f, s, v)` -> `Ent(e).set (&qfields::f, v)`; `E(G->self)->f` -> `self->f` with `const Ent self = game::self ();` when the function never assigns `G->self` and every callee restores it | a script (game_idiom.py) per file; the self-hoist only where the call graph proves `self` restored (SUB_UseTargets-style save/restore, no early return between) | script 2-3 days; ~1 day per 100 files to run, build, hash-check | low: purely mechanical, the hashes catch a slip |
| 3 | Typed fields and globals: the `int` members that are strings, entities and functions become `Str`/`Ent`/`Fn` (game_fields.h/game_globals.h generated from the tables' `ev_string/ev_entity/ev_function`) | generator; transitional implicit conversions to/from `int` so the 1.2 M lines still compile, then made explicit file by file | 1 day generator, 3-5 days to make the conversions explicit | medium: a few places bit-cast them (`QF(E(e)->target)` as a builtin argument) |
| 4 | Flags and constants: the merged immediates (`G->TRUE_` as START_OFF, `G->QVR_HS_RIGHT_SHOULDER_HOLSTER_` as 4) become named `constexpr` (the QuakeC comment above names the constant); float flag fields get a typed view (`FlagSet<FL>`: int bit ops on read, float storage kept for saves and entvars) | script from the comments (most); flag views by hand per field | 2 days script, 2-3 days flag views | low; a float field holding >2^24 bits is checked |
| 5 | Builtins: `QBUILTIN(qb::x, ...)` -> `bi::x (...)` typed wrappers generated from one signature table; then, hot builtins first (find, traceline, setorigin, sound, makevectors returning its vectors), the engine's PF_* split into a value core the wrapper calls, no OFS marshalling | generator for wrappers; the PF split by hand | 1 day + ~0.3 day per builtin split (~150; the 20 hottest first) | low for wrappers; medium for splits (tempstrings, OFS_RETURN readers) |
| 6 | Typed calls: `QCPP_CALL` with OFS_PARM stores -> direct `qc::f (args)` where the callee is typed; untyped callees get typed signatures; thunks stay for the engine and dynamic calls | script (the generator already knows the signatures in the decls) | 2-3 days | low |
| 7 | `self` as a parameter, bottom-up: a function whose callees all take `self` takes it too; the qc:: entry reads the global; `oself = self; self = e; ...; self = oself;` becomes a scoped swap (`SelfScope s (e);`) | call-graph script proposes, a human reviews | 1-2 weeks over the whole tree | medium: a callee that changes self |
| 8 | Strings: `QSTR` -> `QS ("text")` where they are used; prints through formatted C++ (Con_Printf/dprint helpers) instead of `sprintf`/`ftos` tempstrings | **done for the constants and the provable prints (qcidiom13)**: game_strs.py, game_prints.py | - | low: the hashes see string ids (the tempstring note below) |
| 9 | Control flow: the 936 `goto`s and the `qcpp_case` chains to structured code and `switch`; `QCPP_STATE` -> `self.state (frame, fn)` | **mostly done (qcidiom14)**: game_flow.py; left: 258 gotos, the OFS_RETURN temporaries | - | low with hashes |
| 10 | **Done (qcprofile, 2026-12-01)** for the counts: no statement counts (`FnFrame (num)`, `QCPP_ENTERF(fn)`, no `QCPP_COUNT`, `instr_total`, `profile`, `vr_qcprofile`, `profile_qc`, `vr_qcexec_time`); a loop counts its iterations for the runaway check (`QCPP_LOOP()`, `frame.loop ()`: the same limit, never sooner); `thinkcost` became `thinkcount` (thinks run: the LOD census reports thinks a grunt a frame); profiling is Tracy zones (`QVR_TRACY_SCOPE` in the costly game functions, a named zone at each engine entry) and vr_profile. Left: the `qct::` thunks shrink when the engine calls typed functions | by hand | - | none: nothing decided by the counts, the state hashes unchanged |

Step 2's state (qcidiom4, 2026-11-30): `Misc/quakevr/game_idiom.py <files>` does it (its docstring: the forms, the
evaluation-order rule for stores, the self analysis over the whole tree); done on ai, fight, combat, the armed grunts'
files and orig_mon_soldier, each batch proven by `Misc/quakevr/game_idiom_hash.sh` (4 seeded scenes) identical. The
self hoist reaches 79 of 692 functions there: T_Damage can reach real clobbers (VR_Embed_Free, wpnthrow_handtouch_impl),
so most thinks keep `E(G->self)->f` until step 7 makes self a parameter. game_frames.py reads the rewritten files
(the tools list below).

Step 2 done over the whole tree (qcidiom5, 2026-11-30): every game file but hip_clock (by hand) and the tables, in 10
batches, each proven by the hashes (5 scenes since: bench_crowd_ad for AD's monsters): 24,176 functions on `FnFrame`,
~38,000 stores on `Ent::set`, ~4,570 functions with self hoisted. 524 keep `QCPP_ENTERF`: the `ArraySet*` accessors (no
identifier name), functions with a `QCPP_LEAVE` / `QRET` the script can't place, and functions that already name a
`frame` (a parameter or local: the FnFrame would clash). A function naming `self` keeps `E(G->self)`. The script is
idempotent over converted files and leaves a file with nothing to rewrite untouched: after a merge, take the other side of
a conflicted file and rerun the script on it.

Step 3's state (qcidiom6, 2026-11-30): `Misc/quakevr/game_types.py` types game_fields.h's and game_globals.h's members
from the tables (game_table.cpp's fields, game_defs.cpp's `QG(member)` globals): 508 fields and 23,872 globals are
`game::Str` / `game::Ent` / `game::Fn` (`Quake/game/game_types.h`: each the VM's int, size, alignment, standard layout
and trivial copy static_asserted; the tables, saves and entvars_t untouched); `qvr_checks game_types` fails a member
added as an int. The transition: the conversions to and from int are implicit, an Ent / Fn / Str compares with an int by
its number (as the int did); `Str == Str` compares contents (no file compared two string_t ints with `==`: the
translation uses QCPP_SEQ; checked with it deleted). game_rt.h's macros (E, QSETx, QCPP_FLD/ADDRESS/STOREP,
QCPP_SEQ/SNE/SNOT/ENOT, QCALLD, QCPP_STATE) and a call's parameters take the typed values (`qcpp_i`, `qcpp_parm`
overloads). Making a file explicit: `Misc/quakevr/game_types_explicit.py <files>` compiles it alone with
`QVR_GAME_TYPES_STRICT` (the conversions `explicit`, no compare with int) and clang's source ranges, and gives each
error its named form: `e.ofs ()` / `s.id ()` / `f.num ()` where an int is wanted (an untyped qc:: parameter, an int
local, arithmetic), `x.bits ()` for a float bit cast (`QF (self->enemy)` -> `self->enemy.bits ()`), `Ent (v)` /
`Str (v)` / `Fn (v)` for an int stored typed; `Misc/quakevr/game_types_strict.py [--list]` lists the files that still
lean on the implicit forms (the list below). Most `.ofs ()` are arguments to qc:: functions whose parameters are still
`int` (the tables don't type parameters): step 6's typed signatures remove them.

Done in 7 batches (each proven by the 5 hashes identical): 679 files in qcidiom6 (~29,500 conversions named), the last
32 (the tests: hip_clock_test, vr_ad_*, vr_armedgrunt_*, vr_attach, vr_botnav, vr_deadleap, vr_deathdrop, vr_embed*,
vr_gibprops, vr_knockdown, vr_meleerules, vr_mg3_*, vr_poleembed, vr_portal_ai, weaponident) in qcidiom7: 1,850
conversions, all by the script but 7 by hand (hip_clock_test's `g.self = clock` through game_ent.h's globals reference,
ragrate's chained `G->vr_agt_grunt = g_ = Ent (...)`); the script now also places a compare inside a macro's arguments
(`float (w != G->world)` in a QBUILTIN: clang's range is the expansion's, the operand is read from the operator).
**Strict is the default since qcidiom7**: game_types.h's constructors from int are `explicit`, there is no conversion
operator to int and no compare with an int (the transitional `QVR_GAME_TYPES_STRICT` switch is gone), so the compiler
keeps every game file on the named forms; `qvr_checks game_types` (game_types.py) fails if game_types.h loses
that. A new or merged file that still leans on the old forms fails the build: run `game_types_explicit.py <file>` on it
(`game_types_strict.py` still lists the files that don't compile, syntax only, faster than a build).

Step 4's state (qcidiom7, 2026-11-30): `Misc/quakevr/game_consts.py <files>` names the merged immediates from the
QuakeC comments: a statement reading one float global that has an initfloats value and that nothing in Quake/ stores,
increments or takes the address of, under a comment naming exactly one constant (all caps, not a global, no bare number
beside it), reads `qk::<NAME>` (`G->TRUE_` -> `qk::VR_AGP_PUNCH`); `Quake/game/game_consts.h` is generated (every qk::
name the tree uses, `inline constexpr float` with the global's initial value; a name two values claim or a macro such as
TRUE is left alone). `--dry --pairs` lists each name with the global it replaces. The QuakeC sources are gone and
globaldefs has no constant names, so the pairing rests on the comment; the value is the global's, so a wrong pairing can
only mislabel. Done: the armed grunts' 10 game files (172 reads, 97 constants; hashes identical). Left: the rest of the
tree (batches by directory, hashes per batch), the comments with a number or two constants (by hand or a smarter
pairing), and the flag views (`FlagSet<FL>`).

Step 5's state (qcidiom8, 2026-12-01): **done for the calls**. `Misc/quakevr/game_bi.txt` is the one signature table
(358 builtins: `<ret> <name> = <fnum> (<type> <param>, ...) [core]`, types Ent / Str / Fn / float / vec3 / int, `?` an
optional parameter, `...` variadic), bootstrapped from the PF_* bodies' OFS_PARM/OFS_RETURN accesses, pr_builtindefs'
signature comments and every call's argument types; `Misc/quakevr/game_bi.py --gen` writes `Quake/game/game_bi.h`
(`game::bi::<name>`, an overload per argument count; `qvr_checks game_bi` fails a stale header). Each wrapper is the
builtin's QBUILTIN path (the same function number, the same bits in the same parameter slots, the value read from
OFS_RETURN, which keeps it): a type in the table only labels a slot, so a wrong label can't change behaviour.
`game_bi.py <files>` converted the tree's 31,127 `QBUILTIN*` calls (all of them; QBUILTIN is left only in game_rt.h,
for new hand-written code and the probe) driven by the compiler: each file compiled alone with `QVR_BI_PROBE`, under
which QBUILTIN names its argument types in a warning, so every argument gets its parameter's type by a bit-preserving
named form (`Ent (i)`, `x.bits ()` dropped where x has the type, `Str (QI (f))`, `QSTRS (o, "text")` for a string
immediate, `QF (i)`, `e.bits ()`), and the return as the macro read it (`bi::spawn ().ofs ()` for QBUILTINI,
`.bits ()` for QBUILTINF of an Ent/Str). A bare call's value is still read after it from OFS_RETURN (`F(OFS_RETURN)`):
step 6 turns those into the call's value. Proof: 3 batches (Quake/game top level, the mod folders and the hand-written
tests, the cores), the 5 state hashes identical to the base each time; saveload 15/0.

**The cores:** 13 builtins call the engine's value function with no OFS_PARM stores and no dispatch: makevectors
(returns `bi::Vectors {forward, right, up}` as well as setting the globals), setorigin, setsize, vectoyaw,
vectoangles, spawn, remove, traceline, checkclient, find, findradius (a `RadiusList` since, no builtin:
ARCHITECTURE_GUARDS.md, 3.1), pointcontents, nextent (pr_cmds.c's `PFC_*`,
declared in Quake/pr_bicore.h; `game_bicore.h` the typed side; the PF_* reads OFS_PARM into its core). A core copies its
vector arguments first (a game reference may be the entity's own field: `setsize (self, self->mins, self->maxs)`). The
wrapper still writes the value to OFS_RETURN for the bare call's readers. (`sound` is not in the table: no game file calls it as a builtin.) qcidiom9 split 5 more, the movement builtins:
walkmove, droptofloor (VR_DropToFloor's value read back from OFS_RETURN), checkbottom, ChangeYaw (no parameters: only
the dispatch saved), movetogoal (its value is OFS_RETURN after it: the builtin writes 0 off the ground and leaves it
otherwise, so the core returns what is there and the wrapper writes it back unchanged); `PFC_movetogoal` is in sv_move.c.
Not split yet: tracebox, setmodel, ftos/vtos (tempstrings), cvar_set, the VR builtins (vr_builtins.cpp: their bodies read
OFS_PARM in helpers).

Step 6's state (qcidiom9, 2026-12-01): **done for the provable calls**. `Misc/quakevr/game_calls.py <files|dirs>` (its
docstring has the rules) rewrites three statement forms where it proves them unchanged, and leaves the rest:
1. `QCPP_CALL(s, n, qct::f)` with its OFS_PARM stores just before it -> `qc::f (args)` in the callee's C++ parameter
   types (the thunk's reads name them; a store of the other kind bit cast with `QF`/`QI`), the next statement's single
   OFS_RETURN read replaced by the call when the call still runs first there. Dropped: the stores, `xstatement`/`argc`
   and the thunk's OFS_RETURN write, so every other OFS_RETURN read in the function must still find its writer walking
   back (a converted call in a skipped block, or a label or a loop's head before a writer: the call is left);
2. `bi::x (args);` followed by a read of its value from OFS_RETURN -> the read becomes the call (the wrapper still
   writes OFS_RETURN: nothing else changes);
3. OFS_RETURN as a temporary, `F(OFS_RETURN) = <e>;` read by the next statement only -> the read becomes `<e>`
   (parenthesized unless primary), with 1.'s walk-back check.
The evaluation order is the rule throughout: at most one argument with an effect (a call other than the pure casts and
math) and then the others read no state; a reader statement's other operands are locals and literals, or state reads
only beside a builtin that changes none (`BI_STATELESS`) or a pure temporary; a call around the read runs after all its
arguments. A function in the translation's frame mode with OFS aliases (`constexpr int l_return = 1;`, `F(4)`) is
skipped. Proof: 3 batches (Quake/game top level; the mod folders; the temporaries over the whole tree), the 5 state
hashes identical to the base each time, saveload 30/0. Done: 10,722 calls (`QCPP_CALL` 11,286 -> 564), 1,359 bi::
return readers, 2,494 temporaries (`F(OFS_RETURN)` reads 20,249 -> 15,656, `I(OFS_RETURN)` 2,866 -> 2,103, 3,364 of
what is left the thunks' own). Left, by the counts: 117 calls whose arguments the order rule refuses and 97 whose stores
aren't adjacent (by hand, a local per argument), the calls under an `if` without braces and in frame-mode functions,
9,077 temporaries read later than the next statement (QuakeC's `&&`/`||` translation: written in one branch, read after
it; step 9's structured control flow is where they go), the 734 `(qc::ArrayGet_x (i), F(OFS_RETURN))` accessors (they
return through OFS_RETURN: typed returns for them are a generator change), 1,523 `QCPP_BUILTIN` statement calls (step
5's form for them: the same script shape with game_bi.txt's parameter types), and the untyped parameters: the qc::
functions' `int` parameters that are entities, strings or functions are still `int` (their arguments `.ofs ()` /
`.id ()` / `.num ()`); typing them is a compiler-driven pass like game_types_explicit.py (a decl changed, each file
compiled alone, each error named), not started.

qcidiom10 (2026-12-01), two batches, each proven by the 5 hashes identical to the base, saveload 30/0 and 15/0:
1. **The typed parameters.** `Misc/quakevr/game_params.py` (its docstring) reads the QuakeC signatures from git
   (`ed5a18af4^`, the last tree with QC/: 24,815 functions, old and C-style, default values allowed) and types each
   qc:: `int` parameter QuakeC declared entity / string / function: **4,533 of 4,657** (Ent 3,932, Str 530, Fn 71) in
   the decls (they include `game_types_fwd.h`), the definitions and ~39,000 call arguments (`x.ofs ()` -> `x`, an int
   `Ent (i)`, the thunks `Ent (I(OFS_PARM0))`); `--tidy` drops the copies that made (`Ent (p)` of a typed name,
   `Ent (G->self)`, `Str (QI(e->model.bits ()))` -> `e->model`: ~18,000); `--fix` names what the compiler then refuses
   (`p.ofs ()` where an int is wanted, `== G->hit_targ.ofs ()` -> `== G->hit_targ`); 9 calls of hand-written int
   helpers by hand (`identRow (p.ofs ())`). Left `int`: 104 parameters of functions written in C++ since (no QuakeC:
   vr.h 24, weapons.h 17, dwell.h 7...; scratch list by `game_params.py --plan`'s "no qc"), 18 that are really ints
   (field references, ints), and the returns (an entity-returning function still returns int: the next pass, the
   same tool shape over the definitions' `return` statements). game_calls.py reads the typed thunks (24,692 now).
2. **The builtin statement calls.** game_calls.py `--builtins` (rule 4): `QCPP_BUILTIN (s, n, fnum)` with its
   adjacent stores -> `bi::name (args)` in game_bi.txt's types (the same slots, argc and function; xstatement no
   longer set, as for rule 1), then rule 2 for the readers: 987 calls and 64 readers; `Str (QSTR(o, "t"))` became
   `QSTRS(o, "t")` tree-wide (11,243). Left: 535 `QCPP_BUILTIN` (248 whose stores aren't adjacent or whose argument
   kind the store contradicts, 10 the order rule refuses, the rest in frame-mode functions).
Still left for step 6: the refused calls (117 + 97 + 10, by hand with a local per argument), the 9,077 late
temporaries (step 9), the ArrayGet accessors, the typed returns, and the cores (tracebox, setmodel, ftos/vtos,
cvar_set, the VR builtins).

qcidiom11 (2026-12-01), three batches, each proven by the 5 hashes identical to the base and saveload 30/0:
1. **The typed returns.** `Misc/quakevr/game_returns.py` (its docstring; game_params.py's shape) reads the QuakeC
   return types from the same git tree and types each qc:: `int` return QuakeC declared entity / string: **610 of 617**
   (Ent 350, Str 260; 7 have no QuakeC) in the decls and the definitions, 2,017 `return e;` (`Ent (e)`, or the typed
   value an `e.ofs ()` was read from: `return G->world;`), 648 `Ent (qc::f (...))` copies dropped; then
   `game_params.py --fix` named each int use of a call (3,292 `qc::f ().ofs ()` / `.id ()`), 4 by hand. A `return`
   on a comment line or in a string is skipped (the first run rewrote the kept QuakeC comments: fixed).
2. **The cores**, 7 more (game_bi.txt `core`, pr_bicore.h, game_bicore.h): setmodel, cvar_set, ftos, vtos (the
   tempstring's string_t) in pr_cmds.c; the VR builtins in profile order (vr_tracy.cpp's measured list: cvar_hget was
   already straight, `qbi::cvar_hget`) isragdoll, makeforward, and tracebox, in vr_builtins.cpp at file scope (C
   linkage). Each core copies its vectors first, as the parameter slots were copies.
3. **Step 7 begun: the scoped swaps.** `game_ent.h`'s `SelfScope` (self is e until the scope ends, then what it was)
   and `Misc/quakevr/game_self.py --swaps`: `o = G->self.ofs (); G->self = e; ... G->self = Ent (o);` ->
   `const SelfScope selfScope (e);` (`selfScope{Ent (x)}` for an int: the vexing parse), in its own `{ }` block when
   statements follow the restore; only where the writes stay where they were (rules in the docstring). **334 swaps in
   150 files** (armed grunts and ai.cpp first: 3 there; the rest of the tree in the same batch). Refused, by reason:
   294 a save not followed by its swap (an `other` swap between, a save of self kept for later), 82 a swap value with a
   call (`bi::spawn ()`), 51 a `return`/`break`/`continue` between (QuakeC left self swapped there), 41 the saved name
   used elsewhere, 37 no restore in the block, 4 at another depth.
   `game_self.py --plan Quake/game` is the call graph's proposal for `self` as a parameter (step 7 proper): 16,344 of
   24,831 functions are pure in self (no write, no dynamic call, callees the same), **4,406 of them read it**
   (scratch/game_self_plan.txt, by callers: ad_ai_face 596, ad_ai_charge 564, ai_charge 340...; 113 in the armed grunts
   and ai.cpp). Not applied yet: the next pass takes those bottom-up, `Ent self` as the first parameter, callers passing
   their `self` where no swap precedes the call, the qct:: thunk reading the global.
Still left for step 6: the refused calls, the late temporaries (step 9), the ArrayGet accessors; the 104 hand-written
functions' int parameters and their 7 int returns (no QuakeC: by hand). Cores not split: the rest of the VR builtins
(modelbounds, drawnbounds, forcegrabpoint...: by call count next).

qcidiom12 (2026-12-01), batches each proven by the 5 hashes identical to the base and saveload 30/0:

| Batch | What | Count |
|---|---|---|
| 1 | step 7: `self` a parameter, the armed grunts and ai.cpp (`game_self.py --apply`) | 63 functions, 390 calls |
| 2 | step 7 over the tree (+ `game_self_unqual.py`: 4 hand-written unqualified calls; 3 by hand) | 4,421 functions, 18,250 calls |
| 3 | step 7 round 2: the callers that only passed self on | 3,441 functions, 4,693 calls |
| 4 | `--tidy` (a later round's `game::self ()` in a self-taking function reads the parameter); the copper hell knight's 13 stale `F(OFS_RETURN)` reads (`cu_hknight_shot (self, x, qc::cu_crandom ())`: a behaviour fix, off the hash scenes) | 363 reads |
| 5 | step 9: the OFS_RETURN temporaries to a local (`game_rettemp.py`): **reverted** (hashes identical, but the agrunt batch lost the blade contacts: 77, 19, 29, 82, 91-98, 200-203) | (423 functions) |

Step 7: 7,862 functions take `Ent self`; the thunks pass `game::self ()` (the entry reads the global), a caller passes
its own `self` where it is the global's. Refused: overloads, a function taken by address (the table's `&qc::f`), one
naming another `self`, none for argument effects. fgdgen reads `(Ent self)` as a spawn function's `()`. Left: a third
round (fewer each time), the functions that write self (SelfScope users, SUB_UseTargets...: by hand), the hoisted
`const Ent self = game::self ();` in impure functions.
Step 9 (OFS_RETURN), reverted: the tool stays for the next pass, which must first find what the agrunt cases read (a
callee reached through a builtin, a touch the engine runs inside `bi::` before the wrapper writes the slot, is not in
its call graph; bisected: agrunt 77 12/0 before it, 6 fails after). A first run without the callee check changed every hash (callees read the slot their caller left:
a QuakeC `&&` temporary written only on one branch); with it, 423 functions. Refused: 698 two views (F and I of the
slot), 515 an implicit writer (a `bi::` wrapper...) reaches a read, 466 a loop with one, 377 a callee reads the caller's
slot, 300 a read before any write, 186 an implicit writer on the read line. A scan for reads after a direct typed call
(the stale form) finds none left. Not done: step 8 (QSTR -> named Str, formatted prints), step 9's gotos / qcpp_case
chains / QCPP_STATE.

qcidiom13 (2026-12-01), step 8, batches each proven by the 5 hashes identical to the base and saveload 30/0:

| Batch | What | Count |
|---|---|---|
| 1 | named string immediates, Quake/game's top level (`game_strs.py --top`) | 25,439 in 464 files |
| 2 | the same in ad, copper, dwell, frikbot; the print cores (pr_cmds.c) | 9,003 in 201 files |
| 3 | typed prints (`game_prints.py`, run twice: the second after the OFS_RETURN rule was dropped) | 162 dprint + 68 bprint calls from 879 statements (215 ftos/vtos) in 65 files |

1. **Named string immediates.** `Misc/quakevr/game_strs.py <files|dirs>` (its docstring): each file's
   `namespace qstr` (in its anonymous namespace, beside g / fld / qb / fnum; game_unity.py renames it per group member)
   holds one `constexpr game::StrImm name {ofs}; // "text"` per distinct immediate it reads, named from the text
   (`qstr::monster_army`, `qstr::progs_soldier_mdl`, `qstr::empty`, `qstr::nl`; a clash in the file `_2`). game_types.h's
   `StrImm` is the global slot, read when used (exactly what QSTR read: a global that merged an immediate keeps its
   value); it converts to `Str`, `.id ()` where the translation wanted the int, and `QCPP_SEQ/SNE/SNOT` take it
   (`qcpp_i (StrImm)`). `QSTRS(o, "t")` -> `qstr::t`, `QSTR(o, "t")` -> `qstr::t.id ()`, `Str (QSTR(...))` ->
   `qstr::t`, `QF(QSTR(...))` -> `qstr::t.bits ()`. No QSTR is left in a game file (game_rt.h's macros stay for new
   hand-written code). game_frames.py reads `qstr::` (a frame function's models). Per file, not one shared table: a
   header of ~16,000 names would be parsed by every unity group (BUILD_SPEED.md), and a text shared by two mods has two
   slots.
2. **Typed prints.** `game::dprint (pieces...)` / `game::bprint (pieces...)` (game_bicore.h) print each piece as its
   own one-argument builtin call did (pr_cmds.c: PF_VarString's work on texts, `PR_VarStrings`; `PFC_dprint` /
   `PFC_bprint`): a `Str` / `StrImm` as it is, a float as ftos's text, a vector as vtos's, without the dispatch and the
   OFS_PARM stores. `Misc/quakevr/game_prints.py` (its docstring) rewrites a run of `bi::dprint (...)` / `bi::bprint
   (...)` statements (comment lines between moved above) into one call where the pieces are plain reads and the
   function reads no parameter slot: `game::dprint (qstr::shove, E(m)->classname, qstr::landed_from, xDrop, qstr::nl);`.
   **The tempstring stays inside the helper:** a number piece still calls ftos's core and leaves its string in
   OFS_RETURN. Formatting into a local buffer changed beasts_bare's hash: the tempstring ring's first use of each of its
   1,024 buffers takes an engine string slot (PR_SetEngineString), so skipping one renumbers every later engine string
   (the entities' string fields: the same texts, other ids). `PFC_ftostext` / `PFC_vtostext` give the text alone (new
   code that never made the tempstring); the helper can drop it once the hashes compare string texts, not ids.
   Refused: 135 runs in functions that read a parameter slot (frame mode or an `F(OFS_PARM0)` read), 61 with a piece
   that is a call (59 a `bi::sprintf` piece: already formatted, left), and every single-piece string print
   (`bi::dprint (qstr::x)` stays: no tempstring to save).
   Proof of the text: a developer-1 console capture of e1m1, hip1m1 and crowd_ad before and after batch 3, the same
   lines but the timing ones (`scratch/qcidiom13_condiff.py` in the posebake tree; crowd_ad prints two converted lines).
Left for step 8: `bi::cvar_set (name, bi::ftos (x))` (447: a typed `cvar_set (Str, float)` the same way), the
`bi::sprintf` prints (one call already), sprint/centerprint (statement calls in qc:: wrappers), the refused runs.

qcidiom14 (2026-12-01), step 9's control flow, `Misc/quakevr/game_flow.py` (its docstring has the rules), batches each
proven by the 5 hashes identical to the base, saveload 30/0, and a statement check (every file's plain statements in
the same order before and after: `scratch/qcidiom14_stmtcheck.py` in the posebake tree):

| Batch | What | Count |
|---|---|---|
| 1 | `--gotos`: jumps to structured code, per function to a fixed point | 678 of 936 gotos (`goto` 936 -> 258) in 165 files: 484 to a `return` (212 plain, 272 under an `if`), 48 `do { } while`, 6 switch dispatches (131 gotos), 3 `else` |
| 2 | `--switch`: `if (x == 1.0f) ... else if (x == 2.0f) ...` chains of 3+ tests -> `switch (qcpp_case (x))` | 27 chains (193 tests; 19 the tail of a chain after other tests: `else { switch ... }`) in 19 files |
| 3 | `--state`: `QCPP_STATE(f, G->next);` -> `Ent::state` (game_ent.h: the same entvars stores, `time + 0.1` in double, the think hook) | all 12,452: 4,094 `self.state (...)` (the first statement of a function whose `self` is the global's), 8,358 `game::self ().state (...)` (frame functions are taken by address, so step 7 gave them no `self`) |

The rules that keep it exact: a goto replaced by a `return` copies the `return` its label reached (nothing ran between,
so the value is the same); a region moved into a new block has no declaration at its level (a `SelfScope`'s restore
would move) and no label reached from outside; a loop's `frame.loop ()` stays at its head (a switch dispatch's, one
count a call for the backward jump, is dropped: the runaway check is never sooner); a chain's value is a plain read
(the tests have no effects, so one read picks the same arm), its literals distinct whole numbers, no arm with a `break`
(a loop's); a chain whose last `else` is QuakeC's `else if (<another test>)` is left (qvr_checks test_numbers reads the
dispatch from that comment). game_frames.py, fgdgen.py and game_idiom.py read `self.state (` / `game::self ().state (`.
Left: 258 gotos (`game_flow.py --gotos --dry --left Quake/game` lists them: labels at another depth, mostly QuakeC
`&&`/`||` and `else if` chains jumping out of nested blocks, cu_impulse's nested dispatch (67), while loops whose exit
is a jump out of a deeper block); else-if chains of 1-2 equality tests or mixed with ranges (dispatchers in the tests:
left as they read); the OFS_RETURN temporaries (step 4 of the brief, not started: game_rettemp.py stays unrun until the
agrunt blade path's reader is found).

Order: 2 (biggest readability win, all mechanical) then 3 and 4 (types), 5 and 6 (calls), 7-9 (structure), 10 last.
Hot paths first inside each step: the armed grunts' think/pose code, the player, ai.cpp, fight.cpp, combat.cpp
(pcperf's hip1m1 fight and ad_sepulcher show them). Steps 2-6 are mostly automatic: about 4-6 weeks of worker time
for the tree; 7-10 another 4-6 weeks, by reach.

gamearrays (2026-12-28): **the array functions are gone.** FTEQCC turned every `a[i]` with a variable index into a call of
its own `ArrayGet*a` / `ArraySet*a`, a binary search over the elements that the translation kept as 453 functions of up
to 800 lines. Each was proven to be exactly "element int (i), an error outside [0, n)" by evaluating its branches for
every whole, fractional, outside and NaN index; the 1,100+ callers now index the array themselves:
`game::at (G->ad_mapvar, i)` to read, `game::ref (G->ad_mapvar, i) = v` to store, and for a table of mixed types or a
frame-mode function's local array the slot, `F (g::VR_WEAPONS_ + game::arrayIndex (i, 767))` (`* 3` for vectors).
`arrayIndex` stops the game with QuakeC's own message, "bounds check failed". Where something reads OFS_RETURN later, the
read still stores it there. The table rows stay, empty (a function's number is its row). 121,000 lines fewer. The four
of `ad_asmonent` were wrong (FTEQCC laid their parameters over the array's first two elements) and are right now.
Proof: `vr_bench_statetrace` in the 5 scenes, the same at every tick. (Not `vr_bench_statehash`: it takes strings by
their number, which differs when a build's string constants do. And not a new tree's first run of a map: it differs from
the later ones with any build.)

gameframes (2026-12-28): **the 12,452 frame functions are rows.** Each was a function, a thunk and two declarations
around `self.state (frame, G->next)` and, for most, one or two calls. Now each file has one table (`game::Frame`,
game_ent.h): number, model frame, next function, action (a lambda in the row, 8,293; `<name>_act` above the table where it
has branches, locals or remarks, 964; nothing, 3,195). `game::playFrame` does what every one of them did: the VM frame,
`state`, the action. The caller of a table row (vr_qccpp.cpp `runFunction`) plays it by its number, so numbers, names,
saves and `G->army_run1` as a think are as before. vr_mdldequant.cpp reads the frames from the tables
(`QCCpp_FrameOf`) instead of a generated copy. About 222,000 lines fewer. Proof: every frame, next function and action's
statements compared with the old functions', the 625 model loops the same, vr_bench_statetrace the same in 5 scenes.

gameconsts (2026-12-28): **constants have their own names (step 4 done).** FTEQCC kept one global for all constants of a
value, so the code read SOLID_TRIGGER, TRUE and `1` as `G->TRUE_`. All 38,514 such reads (floats and vectors) are now
`qk::<QuakeC name>` (game_consts.h, 3,900 constants), an engine name (`WID_AXE`, `TE_GUNSHOT`) or the plain number, taken
from the QuakeC line above the statement, else from the field (`vrbits0`, `flags`, `solid`), else the number. A name is
used only with the global's own value; proven by comparing the code before and after with every constant replaced by its
value. New code writes `qk::X`, adding it to game_consts.h by hand (game_consts.py, which did one-name lines only, is gone).

gameslim (2026-12-28): **no thunks.** Each function of the table had a hand-sized wrapper (`qct::f`: read the parameters
from the VM's slots, call `qc::f`, store the value) and its declaration. game_entry.h's `game::entry<qc::f>` /
`entrySelf<qc::f>` make them from the function's type; 11,781 wrappers whose text was exactly that are gone (17 that did
something else stay in `namespace qct`). 81,800 lines fewer.

gameslim (2026-12-28): **no globals that only repeat a number.** Each function had a global holding its own number (a
member, a definition and a value: `G->ogre_run1`), each field one holding its offset. The code says `Fn (fnum::ogre_run1)`
and `fld::`; 23,214 + 2,632 such globals and 223 constants nothing read are gone, padding in their place, so every other
global keeps its offset. The three function *variables* (`vr_ad_kd_think`, `vr_am_spawn`, `vr_am_spell`) stay.

gameslim (2026-12-28): **conditions and values where they are used.** FTEQCC computed every `&&`, `||` and `? :` through
a temporary and an if/else ladder, and passed most values through a temporary or the shared return slot
(`F (OFS_RETURN)`). They are expressions now: `if (a && !b)`, `x = c ? 1.0f : 0.0f`, `self.set (&qfields::f, qc::g (self))`.
A value moved only where nothing between could change it (a builtin or a game function may write any field or global, so
no read crosses one; the random numbers are drawn in the same order). 77,000 lines fewer. **The return slot still counts
in an untyped function** (nine parameters or more: `void f ()` with a bare `&qc::f` table row, called with QCALL*):
CreateThrownWeapon, VR_Clash_Lines and VR_AG_StrikeBroad return through it. Proof: an interpreter ran the old and new
form of each changed function over the same random outcomes and compared their calls, stores and results;
vr_bench_statetrace the same.

gameslim (2026-12-28): **loops, locals, openings, comments.** A loop says its condition: `while (frame.turn () && i < n)`
(`turn` is `loop`, the runaway check, as a condition; a loop only a return leaves stays `for (;;)` with `frame.loop ()`).
A local is declared where it is first set. A function opens with `QCPP_FN (name);` (the VM locals and its frame). The
QuakeC line above each statement is gone where it only repeated the C++; what stood behind it as a remark stays, and so does
a line naming a constant the C++ has only as a number (put the name in when you touch it: `qk::X`, `WID_X`). The
`// file.qc:N` line above each function stays (fgdgen, tests_for). About 215,000 lines fewer.

gametables (2026-12-28): **no hand-kept copies of the tables.** A text stands where it is used, `QS ("text")`: it takes its place
in the progs' string table at its first use after a load, and equal texts share one (the `namespace qstr` blocks, their
slots in the globals and their `initstrings` rows are gone; so is game_strs.py). A file's `fnum::`, `fld::` and `g::` numbers
come with its view of the globals, which the build makes from game_table.cpp, game_fields.h and game_globals.h
(Misc/quakevr/game_gview.py): name one and it is there, and it can't be wrong. The
engine's definitions of the globals and fields come from the two headers' members the same way (a member's remark says what its
type doesn't: `// 617, no definition`), so do the field offsets that `int` globals hold; game_defs.cpp keeps the initial
values, consecutive ones in one row, functions by name (`FN (name)`), and constants that no code names are padding.
The frame functions' rows of game_table.cpp are `QCPP_FRAMES (file, first, n)` lines, expanded from the files' tables (12,101 rows
since the unreachable ones went, 2026-12-31; a removed one leaves a `QCPP_UNUSED` slot).
game_types.py only checks now (the types are the source, not the tables).

gamesettings (2026-12-28): **the globals hold only what changes.** The game reads a setting itself, `qvr::vr_x.value`
(CODE_STYLE.md, "Cvars and tuning constants"): the 2,344 `cvarh_*` handles are gone. A text used in several places is a
constant of game_texts.h, `QS (qk::ad_SOUND_EMPTY)`; no text and no entity are `Str {}` and `Ent {}`. A member that no
code names is padding, except the dozen that translated code still reads by the slot's number (`QCPP_MULVF (l_x, l_y,
9364)`, or a `namespace g` constant of the file): **before a member goes, look for its number too**, not just its name.

### Tools to update as files are rewritten

(Since gamefmt the game files are clang-formatted: the tools that still run (game_frames, game_gview, game_types,
game_unity, tests_for, fgdgen, qvr_checks) read them whatever the spacing (Misc/quakevr/game_src.py). The one-shot
rewriters of the steps above (game_idiom, game_calls, game_consts, game_flow, game_params, game_prints, game_rettemp,
game_returns, game_self, game_strs, game_types_explicit) still expect the translation's spacing: one rerun on
formatted files needs its regexes loosened the same way first.)

- `game_frames.py` finds a function by `QCPP_ENTERF(<num>,` and its `QCPP_STATE` lines: it must also read
  `FnFrame frame (fnum::<name>, n)` with the file's `namespace fnum` and the new state form (needed before the first
  monster is rewritten; hip_clock has no frames).
- `fgdgen.py` reads keys, spawnflags, models and thinks from the C++ (`cpp_view`; not from the QuakeC comments since
  gameslim): `self->f`, `(int)self->spawnflags & (int)qk::NAME`, `bi::setmodel (self, qstr::x)`, `Fn (fnum::x)`. A spawn function keeps its body in `qc::<name>` (fgdgen does not follow helper calls) and its
  `// <file>.qc:<line>` origin line; spawnflag names stay in the QUAKED comment (the body's `& NAME` scan needs the
  QuakeC form or a `spawnflags` read fgdgen learns).
- `qvr_checks test_numbers` reads a dispatcher's C++ conditions (`request == 12.0f`, `>=`, a `switch`).
- `game_unity.py`: game_ent.h is a game header, `fnum` is renamed per member like g/fld/qb; other file-local names in a
  rewritten file must be its own (prefix them: `clockSetPos`), since an anonymous namespace is shared in a group.

## 6. Pitfalls found on the way (all kept bit-identical in the PoC)

- `0.0f - x` is not `-x`: for `x == 0` the subtraction gives +0 and the negation -0, and the state hash sees the bit.
- QuakeC's `if (!self.count)` tested the float's bits (FTEQCC's IF on an int): `-0` is true; `game::truthy` keeps it.
- Hoisting `self` is only correct while every callee leaves `G->self` as it found it (SUB_UseTargets restores it; a
  `use` function that removes or swaps self would not be caught by the compiler).
- The merged immediates: a constant reads as whatever global shared its value (`I(616)` is `""` and 0, named
  `cVR_OffHand`). Step 4 names them from the QuakeC comments; never trust the global's name.
- Statement numbers in `QSETx` only fed the world-store error's message; they can go (`0`).
- A cleanup scope (`FnFrame`) costs nothing in our build (exceptions are off: no unwind funclets); with exceptions on it
  adds cold cleanup code.

## 7. The proof of concept (qcidiom3)

`Quake/game/hip_clock.cpp` (Hipnotic's func_clock: 4 functions, 182 -> 140 lines) rewritten on game_ent.h:

- **Behaviour:** `vr_systems_test 18` (hip_clock_test.cpp, Debug > Systems Tests > Hipnotic Clock Hand Logic) spawns a
  clock and a lamp its event toggles, checks the spawn's fields, runs 200 thinks as SV_RunThink does, checks each angle
  and each pass of 12: 8/0 with both files, the angles hash `fd4c901f`, the hash of every field of both entities
  `85d620ab` and `vr_bench_statehash` after it `44436d7dd69e4e83` identical (seeded e1m1, fixed frames). Saveload flat
  15/0. The FGD is unchanged (fgdgen reads the rewritten functions).
- **Compile time:** the file alone, clang-cl with the game's flags, 8 alternating runs on a busy machine: minimum
  0.48 s mechanical, 0.41 s rewritten (noise-level; both are dominated by game_globals.h's 36k lines).
- **Runtime:** not a hot path (a think a second per hand, Hipnotic maps only); code 752 instructions against 1,184
  (-36%: `self` in a register, one frame exit). No pcperf run.
