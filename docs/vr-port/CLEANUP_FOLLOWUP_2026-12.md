# Cleanup follow-up — the remaining items — 2026-12-09

The remaining list only, out of the two 2026-12 audits (`archive/CVAR_TUNABLE_AUDIT_2026-12.md`,
`archive/CODEBASE_AUDIT_2026-12.md` — both revised with status sections; the executed work and the
settled keeps are there, not here). Self-contained: each item says what it is, why it stands,
and what it needs.

**State:** cleanup3 `3df1264585`, cleanup4 `1fcdd5d596`, tooling follow-ups `670b638e22`,
report revisions `2267735704`; §2's confirmations and §7's leftovers applied on top (this
revision, 2026-12-09). Gates green at source level (`qvr_checks all` EXIT=0,
`iw_diff --check --strict` 4281/4281). **Nothing has been compiled.**

---

## 0. Build verification — yours, and first

The `release-check` preset on `next`, then a Quest 3 smoke pass. What the two rounds touched:

- cleanup3: flat-swap, guard-bash, embed-hold, ragdoll knockback (CODEBASE §7's recommendation).
- cleanup4: render order / pre-pass paths (alias, world, shadow, eye, one-pass), the texture
  manager (load jobs, upload, mips), particles, movement, controller pose, ragdoll/box3d,
  normalmaps, stereo.
- the §2/§7 round (2026-12-09): the world's depth pre-pass always on (r_world.c), alias
  instances always made per frame (r_alias.c, r_alias_caches.c), single-pass stereo's
  begin-scene clear unconditional (vr_stereo_single.cpp), the colour-key hash and its test
  block gone (vr_playercolour.cpp), one unused qstr constant (vr_wpnholster.cpp), comments
  and fixtures elsewhere.

Behavior changes to watch for: takes recorded before 2026-10-25 play with the new response
curve (`vr_move_legacy`'s replay shim is gone); old takes' `vr_controller_legacy_pose` values
drop via `retiredCvars`; `stereo_single_es_test.sh` no longer freezes particles for its shots
(the knob went with Family F; the test itself is untouched); configs that set
`vr_alias_frame_cache 1` or `vr_world_prepass 0` drop the same way (instances made every
frame, the world pre-pass on — the sides the measurements settled on).

## 1. Family D — the armed-humanoid "(before)" knobs (the main deferred pass)

The eight settled knobs of CVAR audit §3.4, the one block this round did **not** retire.
Current lines in `Quake/vr/vr_cvars.inc`:

| knob | line | default | the legacy side that would die |
|---|---|---|---|
| `vr_agrunt_think_lod` | :3572 | 1 | every frame, "as before (the A/B)" — has its own test harness (below) |
| `vr_think_spread` | :3573 | 12 | every due think in its frame, "as before" |
| `vr_agposesend` | :3575 | 1 | QuakeC's ~50 Write calls "(before)" |
| `vr_agarms_jobs` | :3576 | 1 | each solved in place on the main thread "(before)" |
| `vr_agarms_jobs_order` | :3577 | 1 | in the order queued "(before)" |
| `vr_agarms_elbow_rate` | :3578 | 720 | anywhere at once "(before)" |
| `vr_agrunt_upper` | :3579 | 1 | the frames' chest/shoulder motion "(before)" |
| `vr_agarms_fast` | :3570 | 1 | the steps "(before)" |

**2026-12-21 (settings audit):** `vr_agarms_jobs_order` and `vr_agarms_fast` retired (their default sides kept; every arm
pose bit for bit the same either way over 9,100 and 9,600 solves), `vr_agarms_elbow_rate` a tuning constant (720). The
other five stay.

**Kept with them, per your instruction:** `vr_agarms_warm` (:3569, 0) and `vr_agarms_retarget`
(:3571, 0) — the two experiments, each still pending its adopt-or-drop decision on its own
merits (adrigs2 for retarget).

**Not retirement targets — do not sweep these in the pass:** the family's tuning knobs
(`vr_think_spread_frames` :3574, `vr_agrunt_think_lod_frames`, `vr_agrunt_upper_hips` :3581,
`vr_agrunt_upper_breath` :3582) and the agrunt tunable family are live settings, not "before"
sides.

**Why it stands.** The eight names appear in **40 files** — engine (`vr_agarms.cpp/hpp`,
`vr_agbody.cpp/hpp`, `vr_hitreact.cpp`, `vr_hitreact_skin.cpp`, `vr_hitreact_internal.hpp`,
`vr_physics.cpp`, `vr_server.cpp`, `sv_phys.c`, `progs.h`, `vr_builtins_agpose.inc`,
`vr_builtins_held.inc`, `vr_posestudio.cpp`, `vr_rigstudio.cpp`, `vr_rigstudio_ui.cpp`,
`vr_api_phys.h`, `vr_menu_debug.inc`, `menu_paths.txt`, `vr_cvars.inc` + the generated
`cvars/` headers), game (`game_globals.h`, `game_defs.cpp`, `vr_cvars_gen.cpp`,
`gview/vr_cvars_gen.h`, `vr_armedgrunt_pose.cpp`, `vr_armedgrunt_guard.cpp`,
`vr_armedgrunt_lod_test.cpp` + its `gview/` header, `test_numbers.txt`), and tests
(`Misc/quakevr/aglod_test.sh`, `aglod_test.py`, `aglod_balance.py`).
Three hazards:

1. the `cvarh_*` handles — member, registration, make table and gview all move together
   (the cleanup3 wave-2 pattern, at 8× the size);
2. the VM-slot hazards the earlier rounds hit (`F(OFS_RETURN)` as scratch, write-before-read
   chains in the converted game code);
3. **`vr_agrunt_think_lod` has a dedicated test consumer** (`vr_armedgrunt_lod_test.cpp` +
   the aglod scripts) — retiring it blind collides with "do not remove the tests".

And the gates do not compile: a wrong pass ships a broken build you only find at `release-check`.
The audit's own recommendation was to wait for the rig (adrigs2) to settle.

**Recommended shape:** two stages with a build between — (a) engine: collapse the legacy
branches, delete the cvars, menu rows, `menu_paths.txt` lines, regenerate the `cvars/` headers,
gates; (b) game: drop the handles (member/registration/make/gview), regenerate, gates, build.
The `think_lod` test decides its own fate: keep the knob for the test, or update the test to
the settled side (your call, item 4's rule).

## 2. Your pending confirmations (small) — RESOLVED 2026-12-09, applied

All four settled and applied (the §2/§7 round); the detail is in the commit and the
`retiredCvars[]` entry:

- `vr_world_prepass`: retired with the pre-pass **on** — the Quest 3 gib fight measured no gain
  without it (questperf); the "shaded as drawn" side was the contested measurement.
- `vr_alias_frame_cache`: retired with instances **made every frame** (its default) — questperf2
  measured 10,524 of 15,556 live instances differing frame to frame, so the light and wound
  parts would be made per frame anyway, where the cache's cost is. `VR_PlayerColourKey` — the
  clothhue hash that existed only to invalidate the cache's key — and its dedicated test block
  in `vr_playercolour_test.inc` went with the feature; the rest of the colour tests stand.
- `vr_stereo_single_passes` bits: **+4 retired** (questopt6d's per-layer clears, its A/B
  concluded in questopt6e) — the per-layer clear loop and `stereo::drawHiddenAreaOf`, whose only
  caller the loop was, removed with it; **+8 kept for the A/B**, reason marked in the cvar's
  comment: the pass's frustum culling is a suspect in the unresolved left-eye silhouettes. The
  base bits 1/2 stay.
- `vr_xr_foveation_bits_log`: **kept**, marked in its comment (the Quest 3's runtime foveation
  verifier; foveation stays an active area on this hardware, the depth-fov experiment having
  failed on its driver).

## 3. Waiting on other work or your next move

- `vr_qc_scan_share` (tunable, `vr_tunables.inc:1938`, default 1; it also carries a mode-2
  "both, compared", bprint "scanshare:") — waits for the VM work; read at
  `vr_builtins_agthink.inc`. (2026-12-21: 0 of 16,000 more comparisons differed; mode 2 still kept: its check is a game
  function, and game functions are numbered by their place in `game_table.cpp`, so taking it out renumbers all after it.)
- `vr_bot_navmesh` (`vr_cvars.inc:385`, default 0, ARCHIVE): the default-0 shipped opt-in —
  ROUND25:7631 "I still need to try".
- The menu look numbers (several) — "when he wants".
- `QVR_DEVCVAR` (flag) — "not now" (2026-11-30).
- pr75 and the parked assets — in F:\QVR-Parked per the standing rules, not deleted; their
  fate is yours.

## 4. Test-entangled ("do not remove the tests")

- **The bot tuning trio**: `vr_bot_aim_error` (:382, 1), `vr_bot_reaction` (:383, 1),
  `vr_bot_swing_windup` (:384, 0.3) — `vr_bots_test.cpp` sets them; they are the game-feel
  knobs from your 2026-11-21 voice notes. Keep as-is, or retire the knobs and update the test
  — your call.
- **The pmtrace B11b trio** (`Misc/quakevr/mp/pmtrace_all.sh`, `pmtrace_sp.sh`,
  `pmtrace_cmp.py`): the test's whole premise is the `vr_pmove_own` 0-vs-1 A/B, retired in
  cleanup4 — the scripts still name it and were kept. Retire the trio, or keep it as the record
  of the old A/B. `vr_pmove_bots` (:387, kept — the pmtrace tests depend on it) could follow
  the trio if it goes.
- `vr_nav_trail` (tunable, `vr_tunables.inc:3346`, default 1): the stealth/teleport tests set
  it to 0.

## 5. Entangled with shared machinery

- `vr_normalmap_cache` mode 2 (the compare mode): `VR_NormalCacheChecked` (declared in
  `vr_api_render.h`, defined in `vr_diskcache.cpp`, called twice in `vr_normalmaps.cpp`), the
  `same` field and the memcpy gate, a second compare path, a `vr_skinrelief.cpp` consumer, and
  the disk cache's same/differed counters that the hull/mdl paths share too. Retiring the mode
  touches machinery other systems use for a debug-only reward — the 0/1 knob stays.

## 6. Bigger levers (your call)

- **The QC-compat layer**: now that the source conversion is complete (QC is dead), the
  `vr_qcexec` remnants and `review_regressions.qc` are the biggest remaining lever (CODEBASE
  §8). Removal is feature-adjacent — your call.
- **The should-be-static pass**: ~6,362 external-linkage candidates inventoried
  (`scratch/audit_out/dead_code_ext.txt`, `dead_code_triage2.txt`). Compiler-enforced hygiene
  at scale: high volume, low risk, not a cleanup-round item.

## 7. Trivial leftovers — ADDRESSED 2026-12-09 (same round)

- Stale QC-interpreter comments: **fixed** — `game_rt.h:3` and `game_rt.h:33` /
  `vr_qccpp.cpp:308` pointed at the nonexistent `vr_qcexec.c` / `vr_qcexec_loop.inc`; they name
  the real runtime now (`pr_exec.c` / `pr_exec_run.c`: the home of `QCCpp_EnterFn`/`LeaveFn`/
  `BuiltinFn` and of `VR_QCCpp_Run`'s caller `PR_ExecuteProgramRun`).
- `game_defs.cpp` `initstrings`' 4 rows for the cleanup3-retired tunables: **kept** — verified
  the table is explicit `{id, "string"}` pairs and nothing references those four ids, but it
  feeds the engine's prog build and a gap in it cannot be verified at source level; zero gain,
  real risk.
- `vr_wpnholster.cpp`: the unused `qstr::flat_swap_a_hand_carries_something` constant
  **removed** (its table row in `game_defs.cpp` stays, per the row above).
- `vr_flatswap.cpp`'s `#include "vr_hand.hpp"`: **kept** — verified before dropping, as the item
  said: the file uses `HAND_OFF`/`HAND_MAIN` (that header's enum) in 40+ places. The `held::`
  note conflated it with `vr_held.hpp` (a separate include, still used).
- `vrtrailer_swing{,_fast,_slow}.mock`: the `vr_controller_legacy_pose 1;` settings entries
  **removed** (the cvar went in cleanup4; the engine dropped them anyway).
- miniz.c's nibble-table variant: untouched, as listed (the vendored file stays pristine).

---

Settled, and deliberately not above: voice chat (multiplayer) and the tests kept per your
instruction; the keeps of Families B/C/E that need no confirmation (`vr_gl_world_dlmap_coalesce`
— your kept-for-A/B, `vr_gl_world_dlmap`, `vr_gl_quake_dlights`, `vr_rig_lights_world`,
`vr_debug_head_*`, `vr_gl_sample_shading`); the 8 made-but-unregistered handles (intentional,
CVAR audit §4.2).