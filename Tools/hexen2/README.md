# Hexen II's gamecode as C++ (FTEQCC -cppout)

The first step of Hexen II in Quake VR (the campaign plan in the tracking issue linked from the pull request): the
C++ backend that turned Quake VR's QuakeC into `Quake/game` (`Tools/fteqcc` until `ed5a18af4`, "qcswitch"), extended to
Hexen II's progs, and the merge that puts both of Hexen II's campaigns into `next`'s game code: Hexen II as `h2_` and
the Portals of Praevus as `h2p_`. Like the Quake translation, this is a one-time tool: what it writes is the starting
point that a later pull request commits under `Quake/game`. Once that lands, this folder can leave the tree the way
`Tools/fteqcc` did. This pull request adds files under `Tools/hexen2/` only.

## What it does

`fteqcc -Th2 -Ffte32 -cppout <dir>` on Hexen II's `progs.src` writes the progs as C++, one `.cpp` per HexenC file plus
`qc_funcs.h`, `qc_globals.h`, `qc_fields.h` and `qc_table.cpp`, exactly as the Quake translation did. The globals and
fields are Hexen II's own layout. Every statement becomes what uHexen2's interpreter (`engine/h2shared/pr_exec.c`)
does for it.

| Source (Hexenwail `b23e238c6`)       | HexenC         | Functions | Generated C++ | Merged into `next`, compiled |
|--------------------------------------|----------------|-----------|---------------|------------------------------|
| `gamecode/hc/h2` (Hexen II)          | 106 files, 63,410 lines | 1,583 | 96 files, 103,183 lines | `Quake/game/h2`, 95 / 95 |
| `gamecode/hc/portals` (Portals of Praevus) | 114 files, 75,538 lines | 1,992 | 111 files, 135,502 lines | `Quake/game/h2p`, 110 / 110 |

No statement is left without a C++ form, and every function gets C++ locals (none keeps the VM's global slots).
The compile log's last line counts the Hexen II statements by opcode:
`qcc_cpp: Hexen II: 2658 statements of its opcodes (66-104) and 19 STATE, by opcode: 68:15 71:22 ...`.
The last column is `check_next.sh` on `next` at `ccf273128`: both campaigns merged, then every merged file and the
three tables compiled with `clang++ -std=c++23 -fsyntax-only -Wall -Werror` and the flags of Quake VR's server files.

## The changes

- **`qcc_cpp.c`**: `Tools/fteqcc/qcc_cpp.c` as `ed5a18af4^` had it, plus Hexen II.
  - Opcodes 66-97: the compound stores (`+=`, `-=`, `*=`, `/=`, `(+)`, `(-)`, on globals and through pointers),
    `FETCH_GBL` (indexed reads of global arrays), `CSTATE` / `CWSTATE` (`[++ a .. b]` frame cycles), `THINKTIME`
    and the `RAND` family. These are 2,658 statements in Hexen II's progs and 3,843 in the Portals'.
  - `SWITCH_F` / `CASE` / `CASERANGE` (98, 103, 104): Portals' 58 `switch` statements, with 231 cases and 5
    ranges. They are jumps, so they also go into the control-flow analysis (before it, the case tables and every
    statement only they reach looked dead). A single successor helper (`cg_next`) now serves the five places that each
    computed successors by hand.
  - Calls: Hexen II passes a call's first two arguments in the statement's `b` and `c` (FTEQCC's `OP_CALLnH`), and
    the VM copies them to `OFS_PARM1` and then `OFS_PARM0` just before the call. The backend now writes those copies
    on the call's line, in that order, and the dataflow counts them as reads. Before this, every call lost those two
    arguments, and frame mode deleted their computation as dead stores (1,934 of them in Hexen II's progs).
    Each copy is a typed store by name, as the parameter's type says: `QSETV(OFS_PARM1, ...)` for a vector,
    `F(OFS_PARM0) = ...` for a float, `I(OFS_PARM0) = ...` for the rest, with the operand read by its name (`G->x`, a
    local, a literal). The VM copies three slots each time; only a vector parameter reads all three, and the compile
    log counts the arguments that would put a scalar into one:
    `qcc_cpp: Hexen II calls: 9266 arguments from b and c, 0 of them a scalar into a vector parameter, 0 to a callee
    of unknown parameters`. `translate_h2.sh` fails unless the middle number is 0.
  - `STATE` (60) with Hexen II's frame time (`HX_FRAME_TIME`, 0.05) and its field offsets (`think` is field 48 and
    `nextthink` 50 in Hexen II, 44 and 46 in Quake), as `QCPP_H2_STATE`. The Quake form stays for Quake targets.
  - Frame mode: an effect no operand names (a pointer store's field, a cycle state's fields and `cycle_wrapped`,
    `RAND`'s `OFS_RETURN`) is a barrier that no fold or parameter store crosses. A function with a read-modify-write
    store on one of its own locals, or a `FETCH_GBL` of a local array, keeps the VM's global slots. In Hexen II's and
    the Portals' progs, no function needs that.
- **`rt/h2_rt.h`**: the runtime of those statements, one macro per opcode, on top of `next`'s `game_rt.h`. The merge
  copies it to `Quake/game/h2/h2_rt.h`. No macro names a member of `qglobals`: `self` and `time` come from the
  engine's `pr_global_struct`, the frame fields from `entvars_t`, and `cycle_wrapped` is the cycle states' first
  argument. A state that sets `nextthink` tells the edict index (`VR_EdictIndex_Thinks`), as `QCPP_STATE` does.
  (The backend still writes the old runtime's includes, `qccpp_rt.h` and `qccpp_h2.h`; the merge replaces them.)
- **`h2_progs.py`**: reads `progs.dat` (FTE's 32-bit version 7) and checks it against the translation's
  `qc_globals.h`, `qc_fields.h` and `qc_table.cpp`: every member a def at its offset with its name and type, every
  function and field row in order. The merge takes names, offsets, types, initial values and function numbers from
  the progs, so the two must agree. `translate_h2.sh` runs it.
- **`h2_merge.py`**: merges one campaign's translation into a Quake VR tree on `next`. Its docstring has the rules;
  in short:
  - Names: an engine name Quake VR has with the same type is Quake VR's (`self`, `time`, `origin`, `think`); another
    engine name is `h2_<name>`, shared by both campaigns (`h2_cycle_wrapped`, `h2_drawflags`, `h2_message`: a float
    in Hexen II); entry points and everything else take the campaign's prefix. A field that is a map key of the
    campaign's retail maps (`h2_keys.txt`) and that Quake VR has with the same name and type, in a slot no other
    field shares, keeps its name, so the map fills one field (`style`, `wad`, `wait`, `speed`, `lip`...). The report
    lists every other map key with why it stays apart (`map key message (277 entities) stays apart: the code reads
    h2_message; type differs: ...`): the input of the engine's key routing (below).
  - Shared engine names: the `h2_<name>` members a campaign makes for engine names are listed on
    `// h2_merge.py: shared engine names:` lines in `game_globals.h` and `game_fields.h`. The Portals reuse an
    `h2_<name>` member only when such a line names it; Hexen II's own `h2_<name>` (its campaign prefix is the same
    `h2_`) fails the merge.
  - Offsets: the campaign's globals are one block appended to `qglobals` (Hexen II at 88035, the Portals at 97600),
    its fields are appended to `qfields`, its functions to the function table (from 25226 and 26908), its builtins
    are rows bound by name (`h2_<name>`).
  - Every numeric argument of every macro is classified (a global offset moved, a function number mapped, a
    statement number kept). Anything unknown fails the merge: a raw offset that nobody moved reads the wrong memory
    without a sound.
  - Types: a store to a typed global gets the type's constructor (`game::Ent (...)`), a typed read gets its int
    (`.ofs ()`, `.id ()`, `.num ()`) unless the macro takes the typed value as it is.
  - Writes `Quake/game/<c>/<c>_<file>.cpp`, `Quake/game/decls/<c>.h`, the rows of `game_globals.h`,
    `game_fields.h`, `game_table.cpp` (and a `static_assert` on the table's length), `game_defs.cpp` (definitions
    and initial values), `game_funcs.h` and `Quake/vr/modules.txt`. `--report` writes what it did.
  - Initial values: every global with a definition row gets its progs value, including the named constants the
    code folded and never reads (`h2_SCALE_ORIGIN_MASKIN` 96, `h2_VORP_RADIUS` 150, `h2_ENT_GLYPH` 57): the engine
    finds them by name.
- **`h2_mapkeys.py`**: reads the retail paks' maps (each BSP's entity lump) and writes every key their entities set,
  per campaign, with the number of entities that set it.
- **`h2_keys.txt`**: its output, committed: rows `<campaign> <key> <entities>`, h2 from Hexen II's `pak0.pak` and
  `pak1.pak`, h2p from the Portals' `pak3.pak` (the command is in its header). Only key names and counts; the paks
  are retail data and stay out of the tree. To regenerate:
  `python3 -I Tools/hexen2/h2_mapkeys.py --campaign h2 <data1>/pak0.pak <data1>/pak1.pak --campaign h2p
  <portals>/pak3.pak > Tools/hexen2/h2_keys.txt`.
- **`check_next.sh`**: the end-to-end check (below).
- **`h2.patch`** (FTEQCC, on top of `cpp.patch`):
  - `-Ffte32` now applies to `-Th2` too. The backend reads the 32-bit statements, and our fork excluded Hexen II
    from them.
  - A fix for FTEQCC's Hexen II code for `x (-) y` on a global or local. FTEQCC used `BITCLRSTORE_F` and took its
    `c` (the mask) as the value of the expression. The assignment then stored that over `x`, so `serverflags (-)
    SFL_CROSS_TRIGGER_1` ended with `serverflags = 256`: trigger_crosslevel's 8 statements in Hexen II. The value is
    now `x` itself.
  - The pointer form (`e.f (-) y`) was right. Quake targets (`standard`, Quake VR's own) never take this path.
    FTE's targets do, and get the same fix there, which is also right: FTE's VM writes only `b` as well.
- **`cpp.patch`**: unchanged from `Tools/fteqcc`.

Quake VR's own QuakeC (`ed5a18af4^:QC`) gives byte-identical output through this FTEQCC and through the one
`Tools/fteqcc` built: `progs.dat` and all 828 `-cppout` files.

## Use

In this order:

```sh
Tools/hexen2/build_fteqcc.sh <fteqw>/engine/qclib build/fteqcc-h2      # vittorioromeo/fteqw 6cfe93f4
Tools/hexen2/translate_h2.sh build/fteqcc-h2 <hexenwail> build/h2 h2   # and: ... build/portals portals
Tools/hexen2/tests/run.sh <hexenwail>                                   # the opcode test (below)
FTEQCC=build/fteqcc-h2 QVR_REV=next Tools/hexen2/check_next.sh . <hexenwail> build/next
```

1. **`translate_h2.sh`** fails on any statement without a C++ form, on a call argument narrower than its parameter,
   on any call written without the VM's argument copies (`tests/check_calls.py`: 6,303 calls in Hexen II, 8,064 in
   the Portals), and when the progs and the translation disagree (`h2_progs.py`).
2. **`tests/run.sh`**: the opcode test.
3. **`check_next.sh <quakevr> <hexenwail> <work>`** translates both campaigns again, extracts what the compile reads
   of `<quakevr>` at `QVR_REV` (`git archive`, so the checkout is not touched) and then:
   - merges `h2`, then `h2p`; checks that every file of Quake VR's the merge changed only gained lines
     (append-only); merges again into a second extraction, which must come out byte for byte the same;
   - a negative test, three times: `h2p` on a tree where `h2` merged and one `h2_<name>` (a global the code names,
     an engine global it does not, a field) is taken off the shared engine names must fail on that name;
   - runs `Misc/quakevr/game_gview.py`, `game_gview.py --check` and `game_types.py --check`;
   - checks that every merged file has its `modules.txt` row;
   - compiles with `clang++ -std=c++23 -fsyntax-only -Wall -Werror` and the defines and include paths of Quake VR's
     server files: five of Quake VR's own game files first (if they fail, the flags are wrong, not the merge), then
     `game_table.cpp`, `game_defs.cpp` and `game_gview_check.cpp`, then every merged file;
   - compiles a canary, a merged file naming a global that does not exist, which must fail.

   It ends with:

   ```
   check_next: ok: 205 files, 0 failed (and the 5 control files, the 3 tables)
   ```

   It needs `clang++`, `python3`, `git`, `tar` and SDL2's headers (`sdl2-config`, or `SDL2_INCLUDE=<dir>`).

## Before the merge is committed

`check_next.sh` passing is where this pull request stops. Committing the merged tree under `Quake/game` needs, beyond
it:

- [ ] the `modules.txt` rows (written by the merge, checked by `check_next.sh`) reviewed for the right module kind;
- [ ] `#include "decls/h2.h"` and `"decls/h2p.h"` in `game_funcs.h` (written by the merge);
- [ ] `Misc/quakevr/game_gview.py` rerun on the committed tree, and its views committed;
- [ ] `Misc/quakevr/game_types.py --check` passing on the committed tree;
- [ ] a Windows build (MSVC, `/W3 /WX`) with 0 warnings: `check_next.sh` compiles with clang only;
- [ ] the Hexen II builtins bound to engine functions (their rows have no function yet: a call returns 0);
- [ ] spawning by classname: Hexen II's spawn functions take the campaign's prefix, so the map's classnames need a
      campaign-aware lookup;
- [ ] map keys routed per campaign (engine): "Risks and behaviour differences" below;
- [ ] the `flags` and `effects` bits that mean other things to Quake VR's engine gated by campaign (engine);
- [ ] `th_missile` for the navmesh (engine);
- [ ] the locals that start from their VM slot checked as a behaviour difference.

## Risks and behaviour differences

Engine-milestone items: nothing in this pull request changes them, and `check_next.sh` cannot see them.

- **Map keys need routing per campaign.** The engine fills a key by its plain name (`ED_FindField`, `pr_edict.c`),
  and `ED_FindRulesetKeyField` prefers Quake VR's field when the types match. The merge shares a field only when
  Quake VR has it with the same name and type (`style`, `wad`, `wait`...); every other key the maps set lands
  elsewhere or nowhere:
  - Hexen II's `message` is a float (a string index) and Quake VR's a string, so the key fills Quake VR's string
    `message` and the code reads `h2_message`: 277 entities in Hexen II's maps, 157 in the Portals'.
  - No single key prefix serves the Portals: their engine fields are the shared `h2_*` (`h2_soundtype`,
    `h2_abslight`...), their own fields `h2p_*` (`h2p_thingtype`, `h2p_puzzle_id`...).
  - Some keys name one of a union's names (`next_path_1` is read as `h2_splash_time`, `path_id` as
    `h2_ring_regen_time`).

  So the engine needs a key to field table per campaign. Its input is the merge report's `map key ... stays apart`
  lines (39 keys for h2, 31 for h2p, each with its reason).
- **Engine fields whose bits mean other things to Quake VR's engine.** These fields are shared, so Quake VR's engine
  reads Hexen II's bits as its own:
  - `flags`: Hexen II's `FL_MOVECHAIN_ANGLE` (32768) is Quake VR's `FL_FORCEGRABBABLE` (`Quake/vr/vr_physics.hpp`).
    Hexen II sets it on the Eidolon and the horsemen's riders, which Quake VR's physics then treats as grabbable
    props. Hexen II's `FL_PUSH` (4) is Quake VR's `FL_CONVEYOR`.
  - `effects`: Hexen II's `EF_DARKLIGHT` (16), `EF_DARKFIELD` (32) and `EF_LIGHT` (64) are Quake VR's
    `EF_QEX_QUADLIGHT`, `EF_QEX_PENTALIGHT` and `EF_QEX_CANDLELIGHT`; Hexen II's `EF_NODRAW` is 128.

  These need handling gated by campaign on the engine side.
- **`th_missile`.** Quake VR's navmesh reads it to tell ranged monsters from melee ones. Hexen II's is
  `h2_th_missile`, so its monsters look melee-only to the navmesh.
- **Locals that start from their VM slot** (an `F(<offset>)` read in a function's prologue). The C++ locals never
  write back to the slot, so a local the HexenC reads before it writes it sees the slot's initial value, where the
  VM saw the previous call's leftover. This predates this pull request and is shared with Quake VR's own
  translation: a behaviour difference to check.
- **Duplicate builtin rows.** Each builtin's row, `{"h2_<name>", nullptr, 0}`, is there once per campaign, and a
  lookup by name finds the h2 row. Harmless while both rows bind the same builtin.

## Tests

`tests/run.sh <hexenwail>` is a differential test of every Hexen II opcode against the interpreter it must match.

1. `extract_ref.py` cuts the opcodes' cases out of `<hexenwail>/engine/h2shared/pr_exec.c` verbatim. It fails if
   any case is missing.
2. `ref_vm.c` compiles them as the reference, with Hexenwail's `common/pr_comp.h`, and static-asserts the opcode
   numbers the backend switches on.
3. `test_h2ops.cpp` runs both the reference and the statement `qcc_cpp.c` writes on 20,000 random states per opcode,
   with the C library's RNG seeded alike.
4. It requires the same memory bit for bit, the same run-time errors (array bounds, assignment to the world), the
   edict-index watch once for each pointer store, and one `VR_EdictIndex_Thinks` on the right edict for each state
   that sets `nextthink`.

```
ok: 33 opcodes, 660000 states agree bit for bit (74141 of them the same run-time error), 180000 watched stores
thinks: 76275 edict-index thinks for 76275 states run of STATE, CSTATE, CWSTATE and THINKTIME
```

The test can fail. A frame time of 0.1, a `<=` for a `<` in `CWSTATE`, a `>=` for a `>` in `FETCH_GBL`'s bound, or a
`1.0f` for `1.0` in `RAND2` (one ulp) each make it fail on the first states.

It also found two places where reading an operand once was wrong. The VM writes a vector store one component at a
time, so `v *= v_x`, or a destination that overlaps its source, reads the components already written. Those forms now
go by offset in the VM's order, when both operands are globals.

What the test does not cover: the call convention (checked by `tests/check_calls.py` on the output instead), frame
mode's folds, the switch's control flow and the merge. Those are compiled and read, not run. Running the merged code
needs the builtins bound (above).
