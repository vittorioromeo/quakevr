# Codebase audit & cleanup — 2026-12-08 (revised 2026-12-09)

Branch: `agent/cleanup3` (from `agent/ghostdog3` @ `0c049b592d`).
Companion report: `docs/vr-port/CVAR_TUNABLE_AUDIT_2026-12.md` (the cvar/tunable audit this cleanup executes against).

**Status: UNBUILT.** No compile, no baseline tests were run (per instruction). Every
change passed the project's static gates (`qvr_checks all` → exit 0, see §7). Run the
`release-check` preset before merging.

## Status — revised 2026-12-09: merged into `next`, still UNBUILT

`agent/cleanup3` (`3df1264585`), `1fcdd5d596` (the cvar audit's execution: Tier 1 + Families
A, B, C, E, F) and `670b638e22` (tooling stragglers, `canonical --tighten`, the inventory handle
join) are pushed to `next` — pull in the quakevr-iw checkout. The gates are source-level only
(`qvr_checks all` EXIT=0, `iw_diff --check --strict` 4281/4281); **nothing has been compiled** —
run the `release-check` preset before trusting a build.

Against this report's sections:

- **§2 Wave 1 — merged**, with the two §2a traps excluded as instructed: their live `#else`
  bodies (miniz's crc table, `SV_MoveBounds`) are restored and marked; only the dead wrappers went.
- **§3 Wave 2 — merged**, both VM-slot hazards handled as described (the `vr_melee_bash` write
  promotion; the `vr_kdtrig` `F(OFS_RETURN)` → `1.0f` substitution).
- **§4 — `canonical --tighten` executed** (79 stale allowlist lines lowered or dropped;
  allowlist-only, zero code changes). **Family B's compare-mode scaffolding is retired** in
  `1fcdd5d596` (the §4 table's first row — the cvar audit's §3.2, settled by instruction).
- **Voice chat and tests: kept**, per instruction.
- §4's other rows stand: `vr_qc_scan_share` (waits for the VM work), `vr_nav_trail` (the
  stealth/teleport tests set it to 0), the menu look numbers ("when he wants"), `QVR_DEVCVAR`
  ("not now"), the should-be-static pass (~6,362 candidates — compiler-enforced hygiene at scale,
  not a cleanup-round item), the QC-compat layer (now that the conversion is complete, the
  `vr_qcexec` remnants and `review_regressions.qc` are the biggest remaining lever — your call),
  pr75 / asset parking (F:\QVR-Parked, not deleted).
- **§6 leftovers unchanged** (the four `initstrings` QSTR rows, the unused
  `qstr::flat_swap_a_hand_carries_something`, the `vr_hand.hpp` include, the stale QC-interpreter
  comments in `game_rt.h`/`vr_qccpp.cpp`, miniz's nibble variant).

**New since this report** (`1fcdd5d596` + `670b638e22`): the cvar-audit execution it was written
against — full list, keeps and deferrals in `CVAR_TUNABLE_AUDIT_2026-12.md`'s status section.
Notable here: `vr_move_legacy` (§4's "BACKLOG 7 takes") is retired — takes recorded before
2026-10-25 play with the new response curve; and `vrtrailer_swing.py` was broken by the
retirement (it sys.exits on a missing HAND_KEY) and is fixed.

**§9's decisions waiting on you, updated:** Family D's focused retirement pass (the eight
"(before)" knobs — with builds); should-be-static; the QC-compat layer removal; the menu look
numbers; `QVR_DEVCVAR`; the pmtrace B11b trio (`vr_pmove_own`'s retired A/B — the test's premise
is gone, the scripts kept per "do not remove the tests"); and the `release-check` build of
`next` (two cleanup rounds now sit on it, unbuilt).

The remaining list on its own, for isolated reading: **`CLEANUP_FOLLOWUP_2026-12.md`**.

---

## 1. Before / after

| | before | after | Δ |
|---|---|---|---|
| tracked lines | 7,013,870 | ~7,013,193 | **−677** |
| files changed | — | 101 | |
| diff | — | +2,285 / −2,962 | net −677 |

By area (git numstat):

| area | files | +/− | net | what it is |
|---|---|---|---|---|
| Quake/ top-level (ironwail-origin) | 19 | +30 / −550 | **−520** | wave-1 dead code + QVR markers |
| Quake/game (handwritten) | 8 | +54 / −168 | **−114** | wave-2 gameplay cuts (incl. vr_embedhold −87) |
| Quake/vr (handwritten) | 9 | +26 / −46 | **−20** | wave-2 engine-side cuts |
| mech-regen (gview/tunables) | 64 | +2,175 / −2,194 | −19 | renumbering churn from 4 retired tunables |
| Misc/ | 1 | +0 / −4 | −4 | menu_paths rows |

The +2,175 insertion churn is almost entirely `vr_tunables_flat.hpp` (1,014/1,018):
removing one tunable renumbers every entry after it. Net effect −19.

**Honest headline: the cut is −677 lines (0.02% of the 3.40M code lines), not 2–4x.**
§8 explains why, with the sizes of the levers that could actually move 2–4x.

---

## 2. Wave 1 — dead code (37 deletions, ~550 lines)

Everything below was verified unused before deletion: zero remaining references across
the whole `Quake/` tree (grep audit, all 19 deleted symbols + `mz_crc32` +
`SV_MoveBounds` → 0 dangling hits).

Deleted functions/inlines (no callers anywhere): `MSG_WriteCoord32f`, `MSG_ReadCoord32f`,
`ToggleBit`, `Con_RecalcOffset`, `Draw_CharacterQuad`, `Fog_DrawVFog` (empty stub),
`PerpendicularVector`, `M_List_CheckIntegrity`, `M_MapExists` (+ `menu.h` decl),
`Sbar_IntermissionNumber`, `SV_CheckAllEnts` (+ its commented call), `q_isascii`,
`q_isxdigit`, `q_isalnum`, `q_isgraph`, `q_isprint`, `q_toascii`, the `PF_checkpos`
stub, and 16 `#if 0` blocks (`COM_DefaultExtension` body + decl, `Mod_BoundsFromClipNode`,
mathlib angle-wrap + corners blocks, `DumpChunks` + call, miniz extras ×3,
stb_image_write jpg ×2, cl_demo record branch, common.c dangerous block).

### 2a. Two traps the cutter walked into — caught and fixed

The wave-1 cutter matched `#if 0 … #endif` spans. Two spans contained a **live `#else`
branch** — the cutter deleted working code:

1. **`miniz.c:42-133`** — the `mz_crc32` block is `#if 0 <nibble variant> #elif
   defined(USE_EXTERNAL_MZCRC) <decl> #else <fast-table implementation> #endif`.
   The cutter removed all 92 lines including the live implementation, while 2 call
   sites remain (`miniz.c:1831`, `:1906`) → **would not have compiled**.
   **Fix: fully restored** (92 lines). The only dead part is upstream miniz's own
   20-line nibble variant; it stays, to keep the vendored file pristine.
2. **`world.c` `SV_MoveBounds`** — same shape: `#if 0 <debug: boxmins/maxs = ±9999>
   #else <live box expansion> #endif`. The cutter emptied the function; 2 live callers
   (`world.c:1381`, `:1384`) feed `clip.boxmins/boxmaxs` into `SV_ClipToLinks`
   (`world.c:1207-1209`) → **real behavior change** (portal/area clipping would have
   silently mis-clipped).
   **Fix: live body restored verbatim; only the dead 6-line `#if 0` debug wrapper
   removed**, marked per §5.

A systematic re-audit of all 37 wave-1 spans for `#else`/`#elif` traps found exactly
these two; the other 35 are pure dead blocks (`#if=1 #endif=1 #else=0`).

**Lesson recorded:** any future `#if 0 … #endif` deletion must check for `#else`/`#elif`
inside the span first. (The cutter's span matcher should grow this check.)

---

## 3. Wave 2 — four tunables retired (branches + knobs)

From the CVAR audit's settled list. Each had `cfg=0` (no config file references), no
test setting the retired mode, and every code reader was a branch being removed:

| tunable | what died | files |
|---|---|---|
| `vr_ragknock` (mode knob) | the on/off gate; knockback is now unconditional. `vr_kdtrig.cpp`: `F(OFS_RETURN)` scratch read → `1.0f`; stance ternary collapsed. `vr_box3d_step.cpp`: `!mounted && vr_ragknock` → `!mounted`. The live `vr_ragknock_*` strength family is untouched. | vr_kdtrig, vr_box3d_step |
| `vr_flat_swap_things` | carried-things-always-change-hands; the mode-0 "nothing swaps" path is gone. `swapOk`/drag-test simplified in flatholster; flatswap `nothing`/`carrying` collapsed; `vr_wpnholster.cpp` mode-0 block (3404-3411) deleted. | vr_flatholster, vr_flatswap, vr_wpnholster |
| `vr_flat_bash` | guard-bash toggle; `VR_FlatBash` guard chain lost the clause, `bashAsked` → `parryWant[h] && meleeIn(h)`. | vr_melee_bash, vr_flatplay |
| `vr_embed_move_handle` | `VR_Embed_PropSpring`: `if (QI(t1))` wrapper removed, 79-line dead tail pruned, decls pruned 12→9+2; `VR_Embed_Spring` block unwrapped (ragdolltug 14/17 + hold_byhandle now unconditional). | vr_embedhold |

Mechanical retirement (same 1:1 pattern for all four):

- `vr_tunables.inc`: 4 definitions removed; `vr_tunables_rows.inc`: 3 SLIDER + 1 CYCLE rows; `menu_paths.txt`: 4 rows.
- `game_defs.cpp`: 4 `globaldefs` registrations; `vr_cvars_gen.cpp`: 4 `cvarHandleMakes` rows; `game_globals.h`: 4 members → free slots (`int _2526[1];` etc. — same 4 bytes, offsets preserved).
- Regenerated: 58 `vr_tunables/*.hpp` (renumbered), 6 `gview/*.h`.

Two VM-slot hazards handled deliberately (no-compiler environment):

- `vr_melee_bash.cpp`: removing the flat_bash clause naively would leave `t1` holding a
  stale `F(77526)` value read by `t0 = t0 || t1`. Fixed by promoting the `vr_bash` write
  into the preceding `if (!QI(t0))` block (write-before-read invariant preserved).
- `vr_kdtrig.cpp`: `F(OFS_RETURN)` is used as a scratch register (value can leak into
  later reads) → minimal substitution with `1.0f` + comment, not a rewrite.

---

## 4. What was investigated and NOT cut (report-only — your calls)

| item | size | why it stays for now |
|---|---|---|
| Family B: compare-mode/stats scaffolding | 7 knobs, 59 occurrences, 16 files | CVAR audit §3.2 said "your call". Includes Ironwail originals (`r_alias.c`, `gl_texmgr.c`, `glquake.h`) → cutting adds marker work + render-code risk with no compiler available. |
| `vr_qc_scan_share` | 1 tunable | waits for the VM work; read at `vr_builtins_agthink.inc:24,187`. |
| `vr_nav_trail` | 1 tunable | stealth/teleport tests set it to 0. |
| `vr_move_legacy` | 1 tunable | BACKLOG 7 takes. |
| `vr_pmove_own` / `vr_pmove_bots` | 2 tunables | high risk; pmtrace tests depend on them. |
| menu look numbers | several | "when he wants". |
| `QVR_DEVCVAR` | flag | "not now" (2026-11-30). |
| voice-chat (vendored) | ~213k lines | removal = feature decision. |
| tests | ~343k lines | reduction = your call. |
| pr75, asset parking | — | parked per standing rules (F:\QVR-Parked), not deleted. |

Duplicate helpers: the project's own gate says **24 families, 200 allowed sites, no new
copies** — but **79 allowlist lines are above today's actual counts** (`qvr_checks
canonical --tighten` would reclaim them). Report-only: tightening touches many files for
zero behavior change; your call.

"Should-be-static": ~6,362 external-linkage candidates inventoried
(`scratch/audit_out/dead_code_ext.txt`, `dead_code_triage2.txt`). Making them static is
compiler-enforced hygiene at scale; high volume, low risk, but not a cleanup-round item.

---

## 5. Ironwail isolation markers

`iw_markers` (fatal in `qvr_checks`) requires every diff hunk vs base `1eabd0df2` in
ironwail-origin files to carry a QVR marker within ±1 line. Wave 1 left 33 unmarked
pure-deletion hunks; wave 2 needed none (`vr/`, `game/`, `Misc/` are not
ironwail-origin). Fixed:

- 25 single `// QVR: was <what> (…; cleanup3 2026-12-08)` markers inserted at deletion
  sites (cl_demo, common ×3, common.h ×2, console, gl_draw, gl_fog, gl_model, mathlib ×3,
  menu, miniz.c ×2, miniz.h ×2, sbar ×2, snd_mem ×2, stb_image_write ×2, sv_phys).
- `q_ctype.h`: the deletions had left blank-line runs (2, 3, 4 lines); each run replaced
  by one marker naming the removed inlines (`q_isascii`; `q_isxdigit + q_isalnum`;
  `q_isgraph + q_isprint + q_toascii`).
- `world.c`: 2 markers around the restored `SV_MoveBounds` body (§2a).

Result: `iw_diff --check --strict` → **4,281/4,281 hunks marked (100%), 0 unmarked,
0 unbracketed blocks**.

---

## 6. Leftovers left intentionally (optional follow-ups)

- `game_defs.cpp` `initstrings`: 4 QSTR entries for the retired tunables remain
  (`{52033,"vr_embed_move_handle"}`, `{52188,"vr_flat_bash"}`, `{52264,"vr_flat_swap_things"}`,
  `{52880,"vr_ragknock"}`). Explicit-id table; removing rows risks id churn for zero gain.
- `vr_wpnholster.cpp:138`: `qstr::flat_swap_a_hand_carries_something` now unused (its
  only reader was the deleted mode-0 block). Harmless constant.
- `vr_flatswap.cpp:32`: includes `vr_hand.hpp`; `held::` is no longer referenced in the
  file. Left (the header may serve other declarations; verify before dropping).
- Stale QC-interpreter comments referencing the nonexistent `vr_qcexec.c`:
  `game_rt.h:3,33`, `Quake/vr/vr_qccpp.cpp:308`. The cvar itself is already in
  `retiredCvars[]` (`vr_cvars.cpp:1719`). Comment-only cleanup, anytime.
- miniz.c's dead 20-line nibble-table variant (restored with its block, §2a).

---

## 7. Verification

- `qvr_checks all` → **exit 0** (run unpiped; piped exit codes lie). Gates include:
  game_types, game_frames, game_fnum, test_numbers, client_prefs, tune_set, cvar_areas,
  tunable_areas, game_gview, format (clang), iw_markers, canonical, fgdgen.
- `iw_diff --check --strict` → 0 unmarked (§5).
- Dangling-reference grep audit → 0 hits for every deleted symbol (§2).
- `#else`-trap re-audit of all 37 wave-1 spans → only the 2 found traps (§2a).
- **Not done:** compile, run, playtest. The branch has never been built. Recommend the
  `release-check` preset (and a Quest 3 smoke test of flat-swap/bash/embed-hold, the
  four touched systems) before merging.

---

## 8. The 2–4x reality check

You asked to cut LOC 2–4x. After auditing the entire tree, that is **not reachable by
cleanup** — and I'd rather say so plainly than pretend a −677-line round delivered it.

The 3.40M code lines break down as:

| mass | lines | can cleanup touch it? |
|---|---|---|
| handwritten game code (VR gameplay) | 983k | no — deleting it deletes features |
| handwritten vr/ (engine-side VR) | 962k | no — same |
| core engine (ironwail-origin) | 136k | only dead code (done: −550) |
| generated mech (gview/tunables/defs) | 261k | no — generated by design, guarded by checkers |
| vendored (miniz, stb, voice-chat, …) | ~610k | no — upstream-sync cost outweighs dead-block savings |
| tests | 343k | your call |

This round removed **everything that qualifies**: dead functions, dead inlines, dead
`#if 0` blocks, unused declarations, four finished feature flags with their branches,
and the duplicate-free canonical set was verified. The residue is live code.

The levers that *would* move 2–4x are feature decisions, in rough size order:
voice-chat removal (~213k), tests reduction (up to ~343k), Family B compare/stats
scaffolding (~59 occurrences + marker work), the QC-compat layer now that conversion is
complete (vr_qcexec remnants, review_regressions.qc), and per-system gameplay cuts.
Each is your call, not mine — §4 lists them with sizes.

Branch count: this round removed ~30 conditional branches (4 tunable readers + mode
checks + the embed tail). Family B and the QC-compat layer would remove more.

---

## 9. Moving forward

**Please go over both audits/reports before we proceed:**

1. `docs/vr-port/CVAR_TUNABLE_AUDIT_2026-12.md` — the cvar/tunable audit (§3.2 Family B
   is explicitly "your call"; §3.1 settled knobs are now executed on this branch).
2. `docs/vr-port/CODEBASE_AUDIT_2026-12.md` — this report (what was cut, the two traps,
   what stayed and why, the 2–4x reality check).

Decisions waiting on you: Family B cut or keep; `canonical --tighten` (79 lines);
should-be-static pass; QC-compat layer removal; voice-chat/tests/pr75; and the
`release-check` build of `agent/cleanup3` before merge.