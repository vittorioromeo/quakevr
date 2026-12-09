# CVAR & Tunable Audit — 2026-12-08 (revised 2026-12-09)

**Tree:** docroll @ `agent/ghostdog3` (`0c049b592d`) · static analysis only, nothing removed, nothing tested
**Updates:** `CVAR_AUDIT.md` (2026-10-06, entries through 2026-11-11) — its candidates A–F are re-checked in §4
**Data & method:** Appendix B (`scratch/` scripts, `scratch/audit_out/` CSVs)

## Status — revised 2026-12-09: executed, merged into `next`

Commits on `agent/cleanup4`, pushed to `next` (pull in the quakevr-iw checkout):
`3df1264585` (cleanup3, the codebase audit's waves), `1fcdd5d596` (cleanup4 — this report's
Tier 1 + Families A, B, C, E, F), `670b638e22` (follow-ups: tooling stragglers,
`canonical --tighten`, the §4.3 inventory patch), `2267735704` + `8f81078a0a` (the report
revisions and `CLEANUP_FOLLOWUP_2026-12.md`), and the §2/§7 round of 2026-12-09 (the two
Family A keeps settled and retired, stereo's bit +4 out and +8 marked, the trivial leftovers —
the follow-up doc's resolved §2/§7). The body below is the audit as it stood on 2026-12-08;
this section is what happened to it.

**Executed:**

- **§2 Tier 1 — all five artifacts removed:** `vr_grass_mask_show` (cvar), `cvarh_vr_climb`
  (handle: member + registration dropped, gview regenerated), the three `vr_agrunt_dazzle_hand_*`
  tunables (definitions + rows; dev count 3489 → 3486).
- **§3.1 Family A — retired** (all but the two the table itself flags): `vr_xr_late_acquire`,
  `vr_alias_player_first`, `vr_alias_prepass_own`, `vr_alias_batch_posed`, `vr_place_keep`,
  `vr_shadow_once`, `vr_flat_upscale_direct`, `vr_eye_direct`, `vr_xr_eye_array`, `vr_gl_one_pass`
  — legacy sides compiled out, defaults kept. **Kept then:** `vr_world_prepass`,
  `vr_alias_frame_cache` — both settled 2026-12-09 (the pre-pass on, instances made every frame)
  and retired in the §2/§7 round; the follow-up doc's §2.
- **§3.2 Family B — the comparison modes retired:** the mode-2 compare paths and the stats commands
  (`vr_alias_eye_cache_stats`, `vr_alias_frame_cache_stats`, `vr_alias_cull_stats`,
  `vr_shadow_caster_stats`, `vr_gl_world_lit_stats`, `vr_tex_mips_info`) are gone; the 0/1 knobs stay.
- **§3.3 Family C — the three retire candidates retired** (`vr_gl_world_lit_skip`,
  `vr_gl_world_dlmap_batch`, `vr_gl_world_dlmap_reuse`); the table's keeps untouched
  (`vr_gl_world_dlmap_coalesce` — the kept-for-A/B example, `vr_gl_world_dlmap`,
  `vr_gl_quake_dlights`, `vr_rig_lights_world`).
- **§3.5 Family E — only `vr_xr_eye_array_depth_fov` retired** (per instruction). Kept:
  `vr_stereo_single_passes`, `vr_xr_foveation_bits_log`, the four `vr_debug_head_*`,
  `vr_gl_sample_shading`. (2026-12-09: `vr_stereo_single_passes`' bit +4 retired with its A/B
  concluded, +8 kept marked for the open left-eye silhouettes; `vr_xr_foveation_bits_log` kept
  marked — the follow-up doc's §2.)
- **§3.6 Family F — all ten retired:** `vr_mirror_skip_hidden`, `vr_particle_freeze`,
  `vr_knockdown_wall_stop`, `vr_bot_lie_arms`, `vr_body_elbow_spread`, `vr_move_legacy`,
  `vr_controller_legacy_pose`, `vr_pmove_own` (verified dead first: no `.value` reads remained),
  `vr_load_jobs`, `vr_tex_upload` (the `vr_tex_upload_check` command stays). Menu rows, debug rows,
  six `menu_paths.txt` lines, the personal-settings archive-list reference and ~19 comment
  stragglers swept; `q_glapi.h` regenerated (the PBO-only constants dropped, 457 → 455).
- **§3.7 — the convention line added** to `PERF_DECISIONS.md`: a round that settles an A/B knob
  either retires it in the same pass, or marks it "kept for A/B, reason: ...".
- **§4.3 — `cvar_inventory.py` patched** (option 1): the handle join now runs over
  `Quake/game/**/*.cpp` — `qbi::cvar_hget(G->cvarh_x)` lines; declaration, registration and
  make-table lines are mechanism and are skipped; the `.qc/.qh` scan stays for a revived QC.
  "read via handle (game C++)": **1119 cvars** (was always 0); `--dead` now lists none.
- **Tooling stragglers swept** (`670b638e22`): `vrtrailer_swing.py` (it sys.exits on a HAND_KEY
  missing from `vr_cvars.inc` — the retirement had broken it), `motion_synth.py`, `armsweep.py`,
  `stereo_single_es_test.sh`, `throw_slowmo/{flick_plays,stroke_sweep_plays,toss_catch_test}`,
  the Half-Res Particles help text; `canonical --tighten` run (79 stale allowlist lines lowered or
  dropped; allowlist-only, zero code changes).

**Behavior changes to know about:**

- `vr_move_legacy`'s replay shim is gone: takes recorded before 2026-10-25 play with the new
  response curve.
- `vr_controller_legacy_pose` left take recording and `placingSetting`; old takes' values drop via
  `retiredCvars`, and the throw_slowmo play generators no longer emit the line.
- `stereo_single_es_test.sh` no longer freezes particles for its shots (the knob went with the
  family); the test itself is untouched.
- The §2/§7 round (2026-12-09): configs that set `vr_alias_frame_cache 1` or `vr_world_prepass 0`
  drop via `retiredCvars` (instances made every frame, the world pre-pass on — the sides the
  measurements settled on); `VR_PlayerColourKey` and its dedicated test block went with the frame
  cache.

**Deferred — the remaining unaddressed points:**

- **§3.4 Family D — the eight "(before)" knobs stay** (`vr_agrunt_think_lod`, `vr_think_spread`,
  `vr_agposesend`, `vr_agarms_jobs`, `vr_agarms_jobs_order`, `vr_agarms_elbow_rate`,
  `vr_agrunt_upper`, `vr_agarms_fast`; the two experiments `vr_agarms_warm`/`vr_agarms_retarget`
  stay per instruction). They span 36 files across engine **and** game code, carry `cvarh_*`
  handles (game_globals.h / game_defs.cpp / vr_cvars_gen.cpp / gview), and
  `vr_armedgrunt_lod_test.cpp` reads one — retiring blind, with the gates not compiling, risks a
  broken build for zero verified gain. The audit's own recommendation was to wait for the rig
  (adrigs2) to settle. **Recommended: a focused follow-up pass with builds between steps.**
- **The bot tuning trio** (`vr_bot_aim_error`, `vr_bot_reaction`, `vr_bot_swing_windup`):
  test-driven game-side knobs (`vr_bots_test.cpp` sets them) — conflicts with "do not remove the
  tests".
- **`vr_bot_navmesh`**: default-0 shipped opt-in; ROUND25:7631 "I still need to try".
- **`vr_normalmap_cache` mode 2**: entangled with the shared disk cache (the same/differed counters
  serve hull/mdl too, a second compare path, a skinrelief consumer) — the 0/1 knob stays.
- **The pmtrace B11b trio** (`Misc/quakevr/mp/pmtrace_all.sh`, `pmtrace_sp.sh`, `pmtrace_cmp.py`):
  the test's whole premise is the `vr_pmove_own` 0-vs-1 A/B, now retired — the scripts still name
  it and were not removed ("do not remove the tests"). Your call: retire the trio, or keep it as
  the record of the old A/B.
- **`vrtrailer_swing*.mock` header comments** still list `vr_controller_legacy_pose` — fixture
  comments, harmless, left.

The remaining list on its own, for isolated reading: **`CLEANUP_FOLLOWUP_2026-12.md`**.

Voice chat and the tests: kept, per instruction. The gates (`qvr_checks all`, `iw_diff --check
--strict`) are source-level — they do not compile the engine; the build verification is your step
(`release-check` preset on `next`).

## TL;DR

The settings surface itself is clean. Of 4,120 cvars and 3,489 tunables, exactly **five artifacts are dead**
(§2): one cvar, one handle, three tunables. Removing them is zero-risk and takes one pass.

The complexity you are feeling is **not** in dead settings — it is in the ~40 one-sided "0: as before" A/B
switches left compiled from settled optimisation rounds (§3). Each of those keeps an entire legacy path alive
in the renderer, the solver and the QC-side game code. That is where the branch reduction is, and every item
there needs your per-family yes. §3.7 suggests a convention so this does not accumulate again.

| Tier | What | Count | Risk | Reward |
|---|---|---|---|---|
| 1 | Dead artifacts (remove now) | 5 | none | small, but pure |
| 2 | One-sided A/B switches (retire per family, your call) | ~40 knobs | low–medium | **the branch reduction** |
| 3 | Status refresh, observations, tooling | — | none | prevents future false alarms |

---

## 1. Scope and method

Three settings surfaces, plus two ways a setting can be alive without its name appearing anywhere:

1. **Cvars** — `QVR_CVAR(name, default, flags)` in `Quake/vr/vr_cvars.inc`: 4,120 (3,062 archived).
   Externs generated into `Quake/vr/cvars/*.hpp` (`Misc/quakevr/includes/gen_cvar_areas.py`); registered in
   `Quake/vr/vr_cvars.cpp`.
2. **Tunables** — `QVR_TUNABLE(name, default)` in `Quake/vr/vr_tunables.inc`: 3,489 constants, every one with
   a row in `vr_tunables_rows.inc` (the build checks alignment); headers generated into `Quake/vr/tunables/*.hpp`
   (`gen_tunable_areas.py`; constexpr in release, `Tunable&` in dev). Live-tunable via `tune <name> <value>`.
3. **Generated handles** — 2,340 rows of `cvarHandleMakes[]` in `Quake/game/vr_cvars_gen.cpp` making
   `cvarh_*` fields (2,312 of them `cvarh_vr_*`, declared in `game_globals.h`, registered in `game_defs.cpp`);
   game code reads them with `qbi::cvar_hget(G->cvarh_X)`. A tunable or cvar can be alive *only* this way —
   its name string lives in mech files (`game_defs.cpp`, `vr_cvars_gen.cpp`) that a naive scan excludes.

Alive-by-invisibility, both by design:

- **Data-table stand-ins** (`vr_mhull_*`, `vr_reload_*`, `vr_kdtrig_resist_*`, `vr_smallgibs_mult_*`,
  `vr_ragdoll_*`, …): values kept in unregistered `cvar_t`s (`vr_slottable.hpp`), "Not in the cvar list"
  (CODE_STYLE, "Weapons/Props/Monsters/groups as data"). Not dead — invisible to name scans.
- **Runtime-assembled names**: the 33 adgun tunables are read via `VR_ADGun_Value(wid, what)` =
  `cvar(sprintf("vr_adgun_%s_%s", ...))` (`vr_ad_guns_defs.cpp:171-177`). No full name ever appears in code.

Liveness test applied to every candidate (comment-stripped sources, whole tree):

1. engine C++ reads/writes of `.value` / `Cvar_FindVar` / `VR_CvarStandIn`;
2. game-side name strings (`game_defs.cpp` registration, `vr_cvars_gen.cpp` make table);
3. **handle join**: `cvarh_<name>` made *and* read in `Quake/game/**/*.cpp` → the setting is alive;
4. menu `.value` reads (`vr_menuui.cpp`, `vr_menu.cpp`, …);
5. runtime-assembly prefixes and data-table keys;
6. cfg / tools / docs (a `tune X` line in a test script is a real use).

**The one big correction this audit needed:** a naive scan flags **937** tunables dead. Joining handle reads
back (check 3) resurrects **876** of them — e.g. `vr_parry_angle` (read at `combat.cpp:5307`),
`vr_smallgibs_blades` (`vr_smallgibs.cpp:8703`). Final: 3,428 of 3,489 tunables alive, 61 to review,
of those 61: 33 adgun (assembly), 25 menu-side (`.value`), **3 truly dead** (§2).

---

## 2. Tier 1 — remove now (zero risk)

Five artifacts, no reads anywhere, no behavioural change. One pass, one commit.

### 2.1 `vr_grass_mask_show` (cvar)

- `Quake/vr/vr_cvars.inc:3143` — "Debug > Grass: the aimed texture's grout mask shown in the world";
  extern in generated `Quake/vr/cvars/vr_cvars_grass.hpp`.
- The grout-mask feature is now **command-driven**: `Cmd_AddCommand("vr_grass_grout_mask", groutMask_f)`
  (`vr_grass.cpp:2909`, `6276`). The cvar is the only zero-use cvar in the whole list with no menu binding
  (54 cvars have zero code reads: 53 are menu-bound by design, this one appears only in a doc).
- No handle exists (`cvarh_vr_grass_mask_show` nowhere in the tree).
- **Steps:** delete the `QVR_CVAR` line; regenerate `Quake/vr/cvars/` (`gen_cvar_areas.py`);
  add `"vr_grass_mask_show"` to `retiredCvars[]` (`vr_cvars.cpp:1393`) so old configs drop the line silently.

### 2.2 `cvarh_vr_climb` (handle)

- Declared `game_globals.h:1610` (`// 2067`), registered `game_defs.cpp:1979` (`ev_float | QSAVE`).
- **Never made** (absent from `cvarHandleMakes[]`), **never read** in any game file. The underlying cvar
  `vr_climb` is gone from `vr_cvars.inc` (no `QVR_CVAR(vr_climb` match; removed in the climbing rework —
  `vr_climb.cpp` itself is alive, controlled by the `climb_*` cvars: `climb_blast_letgo` is read at
  `combat.cpp:4874`, `climb_ladders` in the engine). A leftover of the master switch's removal.
- **Steps:** delete the member line from `game_globals.h` (tool-maintained table); delete the registration
  line from `game_defs.cpp`; regenerate `gview/` (`Misc/quakevr/game_gview.py`); rebuild.
- **Saves are safe:** `DEF_SAVEGLOBAL` fields are "written to saves, **read back by name**"
  (`game_defs.cpp:2`) — the name just stops being written and old saves skip it on load. No `retiredCvars`
  entry needed (a handle is not a cvar; `vr_climb` itself was never a config line anyone still sets).

### 2.3–2.5 `vr_agrunt_dazzle_hand_fwd` / `_left` / `_up` (3 tunables)

- `vr_tunables.inc:3470-3472` ("... where the shielding hand goes in the grunt's body (fitted to each kind's)")
  + their three rows in `vr_tunables_rows.inc`.
- No engine reads, no menu `.value` reads, no cfg/tools references, and **no handles**: the dazzle handle
  block in `game_defs.cpp:1495-1509` has no `hand_*` entries (between `fade` and `near`). The base
  `vr_agrunt_dazzle` is alive via its handle; the trio's placement logic evidently does not consume them.
- **Steps:** delete the three lines from `vr_tunables.inc` and the three matching rows from
  `vr_tunables_rows.inc` (the build checks alignment); regenerate `Quake/vr/tunables/`
  (`gen_tunable_areas.py`; the dev-build count goes 3489 → 3486).

---

## 3. Tier 2 — the branch reduction: one-sided A/B switches (your call, per family)

Every item below is a cvar whose default is the *new* side and whose comment says the other side is "as
before", "the old way", "for comparison" or "(the A/B)". The legacy branch is still compiled and still runs
whenever the knob is 0. ~40 knobs across six families. None is dead — they are *settled*: the round they
came from is over, the measurement is in the comment, and the escape hatch is what makes the code look the
way it does. Retiring a knob = delete the cvar + its menu row + the legacy branch (+ `retiredCvars` entry);
the reward is measured in removed conditionals and removed legacy paths, not removed settings rows.

### 3.1 Family A — render order / pre-pass A/Bs (r_alias.c, r_world.c, gl_rmain.c, vr_stereo)

| Knob | Line | Default | Legacy side that dies |
|---|---|---|---|
| `vr_xr_late_acquire` | `vr_cvars.inc:835` | 1 | acquire before the scene, "the old order, for comparison" (ARCHIVE — confirm it is not a player option) |
| `vr_alias_player_first` | :865 | 1 | your models after the world's, "as before (the A/B)" |
| `vr_alias_prepass_own` | :872 | 1 | own models shaded as drawn, "(the A/B)" |
| `vr_alias_batch_posed` | :943 | 1 | a batch each, "as before" |
| `vr_place_keep` | :849 | 1 | planned at every load, "as before" |
| `vr_shadow_once` | :900 | 1 | shadow maps per view, "(a check) ... as before" |
| `vr_flat_upscale_direct` | :894 | 1 | copied by the warp pass first, "(a check) ... as before" |
| `vr_eye_direct` | :914 | 1 | eyes through the post-process, "the A/B of what drawing straight in saves" |
| `vr_xr_eye_array` | :919 | 1 | an image an eye, "(questopt6d)" |
| `vr_gl_one_pass` | :952 | 1 | mode 2, "the arrays' calls never merged (an A/B switch: twice the draws)" |
| `vr_world_prepass` | :946 | 1 | "the Quest 3 gib fight measured no gain, questperf" — **measurement contested; your call which side even wins** |
| `vr_alias_frame_cache` | :844 | **0** | default 0 with 1 = the cache: confirm which preset enables it before retiring anything here |

Recommendation: retire the settled ones (all but the last two) in one pass. These are the clearest
"round is over" knobs in the file.

### 3.2 Family B — comparison modes (mode 2) and their stats scaffolding

Knobs stay; the *compare* mode and the stats printers die:

| Knob | Line | Compare side |
|---|---|---|
| `vr_alias_eye_cache` | :839 | mode 2 → `vr_alias_eye_cache_stats` |
| `vr_alias_frame_cache` | :844 | mode 2 → `vr_alias_frame_cache_stats` |
| `vr_shadow_setup_share` | :855 | mode 2 → `vr_alias_eye_cache_stats` |
| `vr_alias_cull_posed` | :860 | mode 2 → `vr_alias_cull_stats` |
| `vr_shadow_caster_cache` | :889 | mode 2 "(a check)" → `vr_shadow_caster_stats` |
| `vr_gl_world_lit_reuse` | :2599 | mode 2 → `vr_gl_world_lit_stats` |
| `vr_tex_mips_jobs` | :1630 | 0 = reference / 2 = compared → `vr_tex_mips_info` |

These were the "same pixels" verification tools for rounds that are now settled (questperf2, C4w, C5c,
dlcoalesce...). Removing them keeps the 0/1 knob and kills the comparison loops + stats commands.
Cost: if a *future* round needs the check, it gets rebuilt. Your call.

### 3.3 Family C — Quest lighting knobs (`vr_gl_world_*`)

| Knob | Line | Default | Disposition |
|---|---|---|---|
| `vr_gl_world_lit_skip` | :2594 | 1 | retire candidate: "0 every texture's lit command, as C4v (the A/B)" |
| `vr_gl_world_dlmap_batch` | :2613 | 1 | retire candidate: "0 one upload per surface, as C5b (the A/B)" |
| `vr_gl_world_dlmap_reuse` | :2621 | 1 | retire candidate: "0 built every frame, as before" |
| `vr_gl_world_dlmap_coalesce` | :2620 | 0 | **kept on purpose** — "Kept for an A/B on a release build" (your 2026-12 decision; leave it) |
| `vr_gl_world_dlmap` | :2604 | 0 | live: the Quest preset sets 1 (keep) |
| `vr_gl_quake_dlights` | :2609 | 0 | live option (keep) |
| `vr_rig_lights_world` | :2590 | 1 | live: "his look call" (keep) |

### 3.4 Family D — armed-humanoid "(before)" knobs (`vr_agarms_*` / `vr_agrunt_*`, :3645-3659)

The newest block, from the armed-rig rounds (ROUND25/26). Each "0 ... (before)" side is an entire legacy
solve path — **the biggest branch win in the codebase**, and the freshest escape hatches:

| Knob | Line | Default | Note |
|---|---|---|---|
| `vr_agrunt_think_lod` | :3652 | 1 | "0: every frame, as before (the A/B)" — deliberately a cvar ("the Quest's release build fixes tunables") |
| `vr_think_spread` | :3653 | 12 | "0: every due think in its frame, as before" |
| `vr_agposesend` | :3655 | 1 | "0 by QuakeC's ~50 Write calls (before)" |
| `vr_agarms_jobs` | :3656 | 1 | "0 each solved in place on the main thread (before)" |
| `vr_agarms_jobs_order` | :3657 | 1 | "0 in the order queued (before)" |
| `vr_agarms_elbow_rate` | :3658 | 720 | "0 anywhere at once (before)" |
| `vr_agrunt_upper` | :3659 | 1 | "0 the frames' (before)" |
| `vr_agarms_fast` | :3650 | 1 | "0 the steps (before)" |
| `vr_agarms_warm` | :3649 | 0 | "off until chosen" — an experiment not yet adopted |
| `vr_agarms_retarget` | :3651 | 0 | "off until its off hand is right: adrigs2" — pending |

Recommendation: **wait** — this work is still landing (adrigs2). One retirement pass for the family once
the rig settles. The two "off until" experiments should be decided (adopt or drop) on their own merits first.

### 3.5 Family E — XR/stereo debug bits and the failed experiment

| Knob | Line | Note |
|---|---|---|
| `vr_stereo_single_passes` | :910 | bits +4 ("questopt6e's A/B") and +8 ("a debug A/B") could go; the base bits stay |
| `vr_xr_eye_array_depth_fov` | :926 | "An experiment: the Quest 3's driver refuses every foveated depth texture" — **failed on the target hardware**; remove, or keep only if another headset might support it? |
| `vr_xr_foveation_bits_log` | :930 | fovcheck debug logging — test tier; keep or drop |
| `vr_debug_head_pose/_pitch/_height/_hands_front` | :881-884 | test tier by design (GPU tests on an unworn headset) — keep |
| `vr_gl_sample_shading` | :954 | qlrz probe — keep |

### 3.6 Family F — older stragglers (CVAR_AUDIT.md B-list and the "as before" grep)

| Knob | Where | Note |
|---|---|---|
| `vr_load_jobs` | :1621 | "0 as before, for comparing" |
| `vr_tex_upload` | :1635 | "0 glTexImage2D, as before" |
| `vr_move_legacy` | :1141 | legacy movement |
| `vr_controller_legacy_pose` | :1156 | legacy pose |
| `vr_pmove_own` | :388 | |
| `vr_bot_*` | :382-385 | the "0: old side" switches ROUND23 noted as still-options |
| `vr_mirror_skip_hidden` | :521 | "0 always drawn (audit_pc's A/B)" — the 1 side is a real feature (minimised window); retire the 0 side |
| `vr_bot_lie_arms` | :3788 | "0: a standing bot's, the old pose (for comparison)" |
| `vr_knockdown_wall_stop` | :3925 | "0 the old way, for A/B" |
| `vr_body_elbow_spread` | B-list | still present, 1 engine read |
| `vr_particle_freeze` | B-list | "freeze for same-state render comparisons" — debug |
| `vr_normalmap_cache` | B-list | compare mode |

### 3.7 The systemic fix (recommendation)

The accumulation has a mechanism: every optimisation round adds an A/B knob, and nothing retires it when
the round settles. `vr_gl_world_dlmap_coalesce` shows the exception that proves the rule — it carries an
explicit "kept for an A/B" decision. Suggested convention (one line in `PERF_DECISIONS.md` or
`CODE_STYLE.md`): **a round that settles either retires its knob in the same pass, or marks it
"kept for A/B, reason: ...".** Then the next audit finds at most a handful, not forty.

---

## 4. Tier 3 — status refresh, observations, tooling (no removals)

### 4.1 `CVAR_AUDIT.md` (2026-10-06) candidates, re-checked

| Candidate | Status now |
|---|---|
| A — per-class overrides (~160) | **Absorbed**: monsters/props/groups/reloads are data tables with stand-ins (`vr_monsterdata.inc`, `vr_weaponvalues.inc`, `quakevr/data/*.txt`); the old per-class cvars are gone or stand-ins by design |
| B — A/B switches (~25) | 12 of 15 gone (removed or demoted to tunables: `vr_2h_sticky`, `vr_ragdoll_grab`, `vr_grapple_rope_depth`); stragglers → §3.6 |
| C — hidden tuning → constants (86) | **Absorbed** by the ROUND23 tiers: 1,094 cvars demoted to tunables |
| D — duplicated concepts | `*_available` pairs removed; status cvars (hipnotic/rogue/dopa/mg1/mg3/ad/dwell/quoth) **alive and legitimate** (CVAR_ROM published, QC reads in `buttons.cpp:416-446`); `vr_activestartpaknameidx` alive (15 engine reads) |
| E — test/debug knobs (125) | Test tier by design (ROUND23); several surface again in §3.2/§3.5 where they carry comparison modes |
| F — migration cut-off | `defaultChanges` frozen at configVersion 218, sparse config; the "edit the default only" rule holds |

### 4.2 Observations (verified, no action)

- **8 made-but-unregistered handles** (`cvarh_vr_adgun_tank_worn_enforcer_{back,pitch,roll,side,up,yaw}`,
  `cvarh_vr_pouch_grab_button`, `cvarh_vr_worn_backpack_enforcer_scale`): intentional — `game_globals.h:36124-36125`
  marks them "C++ only, no definition" (post-source-switch additions; `name 0` + text in the make table).
  Both sampled are read (`vr_handgrabutil.cpp:207` via `clientpref`, `vr_wornpack.cpp:137`). Not a bug.
- **~105 made handles whose names are neither QVR_CVAR nor tunable**: standard Quake cvars (`deathmatch`,
  `developer`, `skill`, `sv_*`, `saved1-4`, `scratch1-4`, `temp1`, `teamplay`, `timelimit`, `v_i*_level`...).
  Expected. The only orphan handle in this set is `cvarh_vr_climb` (§2.2).
- **`cruft_report`** (referenced by `retiredCvars`, `vr_cvars.cpp:1409`, for the 2026-11-08 removals H2/H3/H7):
  not found in any worker tree or in qvr-kit. Those removals are complete; nothing here contradicts them.
- **Config needs no migration for anything in this report**: removed cvars' old config lines drop silently
  via `retiredCvars` (`VR_RetiredCvar`); tunables are not in the config; handles are not settings.

### 4.3 Tooling: `cvar_inventory.py` has a QC blind spot

Since the 2026-11-29 source switch there are no `.qc` files, and the tool's QC scan (handle mapping is
QC-only) reports "read by QC: 0" for everything. Its `--dead` filter would therefore over-report for
handle-only-read settings — the 876 handle-only tunables (§1) are exactly that class. Two options, your call:

1. Patch `Misc/quakevr/cvar_inventory.py`: scan `Quake/game/**/*.cpp` for `cvarh_<name>` tokens and join
   them back to names (the logic is in `scratch/tunable_fix.py`, ~40 lines); or
2. Adopt the scratch scripts of this audit as the periodic tool.

Either way, re-running the audit after each big round is minutes of work and catches §2-class leftovers
(`cvarh_vr_climb` survived a cvar removal that way) automatically.

---

## 5. Limits of this audit

- Static analysis only; no baseline tests run (per instruction), no runtime observation.
- A setting used *only* by live `tune` commands in a session (never written to a cfg or tool script) would
  not be seen; the trio in §2.3-2.5 was checked against every cfg, tool and doc reference and has none.
- Data-table stand-ins were checked by name pattern, not by walking the table graph.
- Menu bindings were verified by name occurrence, not the runtime menu graph.

---

## Appendix A — numbers

| Surface | Total | Alive | Dead | Notes |
|---|---|---|---|---|
| Cvars (`QVR_CVAR`) | 4,120 (3,062 archived) | 4,119 | **1** (`vr_grass_mask_show`) | 54 have zero code reads: 53 menu-bound by design, 1 dead |
| Tunables (`QVR_TUNABLE`) | 3,489 | 3,486 | **3** (`vr_agrunt_dazzle_hand_fwd/_left/_up`) | 2,480 engine reads + 72 game name strings + 876 handle-only; 61 reviewed: 33 adgun (assembly), 25 menu-side |
| Handles (`cvarHandleMakes`) | 2,340 | 2,339 | **1** (`cvarh_vr_climb`) | 8 made-but-unregistered by design; ~105 standard-cvar names expected |
| Naive-scan false positives | 937 "dead tunables" | — | — | resolved by the handle join (§1) |

## Appendix B — data and reproduction

Scripts (untracked, `docroll/scratch/`): `cvar_tunable_audit.py` (first pass: parses all three surfaces,
categorises files, token-counts), `tunable_fix.py` (handle join + six-check screening → the 61),
`dead_groups.py` (family grouping), `zero_read_check.py` (the 54-cvar breakdown).

Outputs (`docroll/scratch/audit_out/`): `cvars.csv` (4,120 rows: per-surface read/write/menu/cfg/tool counts,
last commit, first read), `tunables.csv`, `handles.csv`, `dead_tunables.txt` (the raw 937),
`review_tunables.txt` (the 61, verdicts by hand per family), `hard_dead_tunables.txt` (0 after screening),
`dead_handles.txt`, `mismatches.txt`, `low_use.txt`, `cvar_handle_saves.txt`, `zero_read_cvars.txt`.

Re-run: `python scratch/cvar_tunable_audit.py`, then `python scratch/tunable_fix.py`, then
`python scratch/zero_read_check.py` (each from the docroll tree root).