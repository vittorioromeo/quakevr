# Code audit: A/B flags, cvars to promote, debug-only cvars, code paths not taken (2026-11-30)

Audit (branch agent/auditcode); what is left after the first cleanup round. Asked for in his words of 2026-11-30
("settings that were added as A/B testing flags ... get rid of the old versions", "CVARs that need to be promoted, and
CVARs that look like they're debug only, so we can keep them only on my side", "Code paths that are not taken
anymore"). QuakeC is frozen for the C++ conversion: QC items are tagged **after the conversion**.

cleanup1 (2026-11-30, his "All low-risk now") removed what this file listed as low risk and C++ only; those items are
gone from here, and archive/ROUND26.md "cleanup1" lists them with their commits. What is below is still open: the QuakeC VM
area (the VM removal / conversion handles it), the high-risk and take-dependent switches, the items whose switch a QC
file still reads, and the escape hatches.

How it was found (all re-runnable; scripts under `scratch/auditcode/`, not committed):
`Misc/quakevr/cvar_inventory.py --csv` (3,897 cvars: default, reads, menus, cfgs, tests, last commit), keyword scans of
the comments in `vr_cvars.inc` and `vr_tunables.inc` ("as before", "the old", "A/B", "same results", "compare"), every
candidate's read sites and setters (tests, scenes, shipped cfgs, presets, QC) and its first commit (`git log -S`), his
config read only (`quakevr-iw/quakevr/ironwail.cfg`, `tunables.cfg`, the `*_my_settings.cfg` files) against the
defaults, a token cross-reference for functions with no callers (C++ and QC), and `#if 0` blocks.

## Summary

| Category | Left | Proposed | Est. lines removable |
|---|---|---|---|
| 1. A/B flags whose new path won | 20 switches, 10 escape hatches | 9 in the QuakeC VM area (1a), 5 read by QC (1c): after the conversion; 6 single (1e: 1 waits for takes, 2 high risk, 3 keep); the escape hatches and the menu look numbers to tunables | ~700 C++ (+ QC fallbacks after the conversion) |
| 2. Cvars to promote (his config vs defaults) | 0 to promote; 3 decided keep | the auto-promoted keys as before | 0 |
| 3. Debug-only cvars | 655 by name/comment | a `QVR_DEVCVAR` table ("not now", his answer 2026-11-30) | 0 in source; release exe loses their code and ~600 console/config names |
| 4. Code paths not taken | 0 game functions named nowhere (qcidiom2 removed 123) | after the conversion; a linker pass for the C++ members and statics | ~2,000 QC |

## Top removals left (by lines and risk)

| # | What | Est. lines | Risk | When |
|---|---|---|---|---|
| 1 | Uncalled QC from the imported mods (AD `ad_PlayerPostThink` 282, `ad_PlayerPreThink` 208, Copper `cu_CheckPowerups` 148, `cu_WaterMove` 142, rogue `TeamFlagStatusReport` 142, ...: 72 functions) | ~2,000 QC | low | done: qcidiom2 (123 functions, 4,101 lines) |
| 2 | `vr_agpose_native` 0/2: the compare mode (`agpCompare`, the compare state, `vr_agpose_compare`) | ~320 | medium (keep `VR_AGP_PoseQC` for the studios' cases) | done: qcidiom1 |
| 3 | `vr_qc_native_think` 0/2: QuakeC re-run and field compare, `vr_agthink_compare` | ~200 | medium | done: qcidiom1 |
| 4 | Menu look numbers (`vr_menu_section_gap`, `*_scale`, `*_alpha`, `vr_menu_icon_*`, `vr_menu_group_*`, `vr_menu_flash_*`, `vr_menu_recolor_*`) to tunables | ~0 (moves) | low (archived: players' values lost) | when he wants |
| 5 | `vr_qc_builtin_fast` 0/2: the slow branches and the bones / paths checks | ~120 | low | done: qcidiom1 |
| 6 | `vr_qcexec` 2 and 3 (switch loop, the pre-fastcall goto loop) and the `vr_qcexec_fuse` switch; keep 0 (Ironwail's loop) and 1 (goto + fuse) | ~100 | low (clang everywhere) | with the VM work |
| 7 | `vr_move_legacy` (the stick before 2026-10-25, for old takes' replays) | ~25 | low | once the takes are re-recorded (BACKLOG 7) |
| 8 | `vr_pmove_own` / `vr_pmove_bots` 0 (the walk outside vr_pmove) | ~40 C++ + QC | high (the single-player walk; pmtrace tests set 0) | after MP settles and the conversion |
| 9 | `vr_flat_swap_things`, `vr_flat_bash`, `vr_ragknock` 0 (decided, but QC reads them) | ~30 C++ + QC | low | after the conversion |

## 1. A/B flags whose new path is the default

Evidence per item: declaration, default, reads (C++ sites; QC by `cvarh_` handle), setters to the old value in tests or
scenes, first commit. "Old path" is what the non-default value runs.

### 1a. QuakeC moved into the engine (the compare modes): after the conversion

These ran the QC version and the engine port side by side to prove "the same results". Once the generated C++ is the
only QuakeC, the QC path and the compare tooling go; the engine port stays.

| Cvar | Default | Reads | Tests set old | First commit | Action | Risk |
|---|---|---|---|---|---|---|
| `vr_agpose_native` (vr_cvars.inc) | 1 | vr_builtins_agpose.inc:1774, 2422, 2662; Debug rows | none | 20e8cb34f9 2026-11-23 qcpu2 | drop 0 and 2 (`agpCompare` 2415-2615, `vr_agpose_compare`); keep `VR_AGP_PoseQC` only for the cases the engine hands back (Pose Studio, Grip Editor, toolgun ghost) | medium **Done (qcidiom1, 2026-11-30): removed.** |
| `vr_qc_native_think` | 1 | vr_builtins_agthink.inc:386, 429; compare 205-420 | none | ecdaff3fc8 2026-11-28 qcnative | drop 0 and 2, `vr_agthink_compare` | medium **Done (qcidiom1, 2026-11-30): removed.** |
| `vr_qc_builtin_fast` | 1 | vr_animsmooth.cpp:1568, vr_builtins_agpose.inc:256, 1860, vr_nav.cpp | none | 8439ceb77b 2026-11-28 qcbuiltins | drop 0 and 2 (`pointBonesCheck`, `pathCheck`): C++ only, with the VM work | low **Done (qcidiom1, 2026-11-30): removed.** |
| `vr_qc_scan_share` (tunable) | 1 | vr_builtins_agthink.inc:24, 179 | none | c9601500df 2026-11-28 | drop 0 (with the VM work: the agthink builtins) | low |
| `vr_agrunt_think_lod` | 1 | QC (aglod) | aglod_test.py, aglod_test.sh set 0 (the comparison) | 7be6dd2800 2026-11-28 | keep while aglod_test compares; after the conversion make it a tunable | low |
| `vr_qcexec` 2/3, `vr_qcexec_fuse` (vr_qcexec.c:7, 282; archived) | 1, 1 | vr_qcexec.c:370-400 | qcexec bench only | QC_VM.md | keep 0 (Ironwail's loop) and 1 (goto with fusion); drop the switch loop (2: for compilers without computed goto: the engine builds with clang-cl and Android's clang; two `v143` configurations in Windows/ must be checked first) and 3 (the fastcall A/B); fuse always on in mode 1 | low |
| `vr_qc_cpp`, `vr_qc_builtin_progs` (vr_qccpp.cpp:33, 35) | build default | the VM entry | many | qcconv | keep until the switch, then they are the switch itself (mods still need the VM) | - |

### 1b. Engine work moved off the main thread or skipped when unchanged ("the same results")

Kept as escape hatches and A/B tools for perf work: **don't remove**; move the `CVAR_NONE` ones to `vr_tunables.inc` so a
release folds them to constants (the off path then compiles away there, the dev build keeps the switch):
`vr_particle_threads`, `vr_load_jobs`, `vr_texture_prefetch`, `vr_campaign_keep_models`, `vr_think_spread`,
`vr_gl_world_dlmap_reach`, `vr_hull_async` (mp_test.py sets 0), `vr_net_snapposes` (mp_test.py sets 0),
`vr_net_cullbroadcast`, `vr_net_ragdolls` (mp_test.py sets 0). Already tunables (fine as they are):
`vr_ragdoll_sleep_skip`, `vr_hitmodel_skin_keep`, `vr_hitmodel_points_subset`.

### 1c. Decided behaviour ("0: as before") whose switch QuakeC still reads: after the conversion

The other 15 flat-screen switches and `vr_embed_move_at_wound` went in cleanup1. These stay until their QC reader is C++:

| Tunable (vr_tunables.inc) | Reads | First commit |
|---|---|---|
| `vr_flat_swap_things` | vr_flatholster.cpp, vr_flatswap.cpp, QC vr_wpnholster.qc | c2260779c6 11-12 |
| `vr_flat_bash` | vr_flatplay.cpp, QC vr_melee_bash.qc | 97f9e18925 11-23 |
| `vr_ragknock` | vr_box3d_step.cpp, QC vr_kdtrig.qc (and vr_ragknock_test) | |

QC only: `vr_embed_move_handle` (after the conversion), `vr_nav_trail` (QC; stealth_tests.sh and teleporters_test.sh
set 0: keep until those legs are dropped).

### 1d. Menu presentation: the look numbers

The menu Look on/off switches went in cleanup1 (their looks always on). Left: move the look numbers
(`vr_menu_section_gap`, `*_scale`, `*_alpha`, `vr_menu_icon_*`, `vr_menu_group_*`, `vr_menu_flash_*`,
`vr_menu_recolor_*`) to tunables. They are archived player settings today: as tunables a player's own value is lost, so
this waits for his word. Their rows would leave the menus: run `vr_menu_path_check` and update
`make_vrcalibration_map.py` if any is on a board.

### 1e. Single switches

| Cvar | Default | Reads | Old path | Action | Risk |
|---|---|---|---|---|---|
| `vr_move_legacy` | 0 | vr_input.cpp, vr_motion_play.cpp | the stick before 10-25, for takes recorded before | remove once the melee takes are re-recorded (BACKLOG 7) | low |
| `vr_runpick_bn` | 0 | vr_runsetup.cpp: the registry's `bn` pick and the old-config callback | an old config's Bloody Nightmare toggle | keep (cleanup1 looked): it is the Run Setup registry's pick for `bn` (every mutator has one, the code reads it through `m.pick`), and its callback turns an old config's 1 into Nightmare (without it the next Start would begin Bloody Nightmare). `vr_mg3_bn_start` stays too (QC sets it) | - |
| `vr_agrunt_shotdisarm_block` | 1 | vr_builtins_agthink.inc:24, 140; menu row | pellets on into the body; 4 QC tests switch it | keep: a gameplay rule with a menu row | - |
| `vr_handsource_gate` | 1 | vr_handsource.cpp:93 | made-up hand motion triggers gestures; flatinput_test.sh and a QC test switch it | keep (tests), or make it a tunable | - |
| `vr_pmove_own`, `vr_pmove_bots` | 1 | vr_predict.cpp:183, 189 | the walk outside vr_pmove (QC/engine); pmtrace_*.sh set 0 | keep until MP settles and the conversion; then remove | high |

Player options whose "0" is the old look, kept unless he says otherwise: `vr_decal_melee`, `vr_weapon_screen_style`,
`vr_gunsfx`, `vr_melee_swish`, `vr_body_elbow_spread`, `vr_snd_limiter`, `vr_portals_recursion`, `vr_death_view`,
`vr_parallax_refine`, `vr_shadow_atlas_grow`, `vr_body_ranger_head`, `vr_flat_tonemap` and `vr_model_light_grid`
(hidden weak-GPU escapes, 2026-11-11). Not A/B (real features): `vr_controller_legacy_pose`, `vr_xr_runtime_fallback`.

## 2. Cvars to promote (his config against the defaults)

The dagger mount was promoted in cleanup1. His answers (2026-11-30) on the rest: `vr_gore_dents` stays 1, `vr_climb`
stays 1, `vr_flat_taa` stays 0 (he fixes his own config). Nothing else to promote:

| Cvar | His | Default | Note |
|---|---|---|---|
| `vr_agrunt_poses`, `vr_agrunt_grips`, `vr_agrunt_ik_stretch` | his keys | - | already auto-promoted each ship |
| `vr_rope_spawn_length` / `_mass` / `_thickness` | 528 / 58 / 6 | 256 / 0 / 1.5 | personal (toolgun): not promoted |
| `vr_autosave_list_all`, `vr_window_view`, `vr_notes`, `vr_motion_button`, `vr_takes_keys`, `vr_mp_room` | | | personal or dev workflow |
| `vr_bodycal_*`, `vr_height_calibration`, `vr_toolgun_*`, `vr_rigstudio_*`, `vr_spectator_*`, `vr_menu_*`, `vr_maps_skill`, `vr_xr_runtime` | | | personal (calibration, toolgun, studio, view) |
| `vr_cfg_version`, `vr_props_version`, `vr_wofs_version`, `vr_bindings_version`, `vr_flat_pad_defaults_version`, `vr_mp_clientkey`, `vr_tutorial_started` | | | bookkeeping, never defaults |

The `standalone_my_settings.cfg` / `graphics_my_settings.cfg` rows (shadows, lights, `vr_tonemap 1`) are a preset's
"My Settings" snapshot, not live values: not candidates.

## 3. Debug-only cvars

His answer (2026-11-30): "Not now". The proposal stays here for later.

655 cvars match a debug name or comment: `vr_debug_*` 98, `vr_test_*` 73, studios 104 (armourstudio 57, humstudio 20,
rigstudio 12, dazzlestudio 8, posestudio 7), embed probes 29, mock 19, knockdown trials 15, `vr_show_*` 14, XR tests 11,
smallgibs tests 9, MP/net tests 13, profile 7, tracy 6, and ~250 more (`*_probe`, `*_trace`, `*_log`, `*_seed`,
`*_freeze`, `*_check`, `*_replay`, `*_dump`). 50 are archived (they reach players' configs), 325 have a menu row (the
Debug pages). Full list: `scratch/auditcode/debug.txt` (regenerate with debug.py). Not debug, though they match (to be
left out by hand, ~40): `vr_update_check`, `vr_holster_weapons_draw_*`, `vr_gadget_show_level`, `vr_ammo_pouch_show`,
`vr_attach_mount_show`, `vr_mp_avatar_draw`, `vr_hull_edge_probe`, `vr_hull_holes_diag`, `vr_xr_vendor_profiles`,
`vr_recording_clean`, `vr_show_controller*` (a player choice), the profile overlay rows (players use them for perf
reports), the caches' 0/1/2 modes.

**Mechanism** (mirrors the tunables, which already are constants in a release):

- A new table `vr_cvars_dev.inc`: `QVR_DEVCVAR(name, default, flags)`. A development build declares and registers them as
  today. A release (`QVR_RELEASE`) declares each as a `constexpr` struct with `.value`, `.string` and `.integer` from the
  default: code reading `vr_debug_x.value` constant-folds, the debug draws and probes compile away, nothing reaches the
  console, `cvarlist` or a player's config. A write (`Cvar_SetValueQuick(&vr_test_x, ...)`) in a release is a compile
  error, which finds the test-only writers: wrap those in `#ifndef QVR_RELEASE` (most are in `*_test.inc` / `*_diag.cpp`,
  which could leave a release entirely).
- Their menu rows: the Debug pages' rows for them go inside `#ifndef QVR_RELEASE` (the Tunables page already is), or the
  menu table skips a row whose cvar is a dev cvar.
- QC reads them through `VR_CVar_Make` handles: in a release the handle answers the default (the builtin looks the name
  up in the dev table's defaults).
- Archived dev cvars (the studios' panel prefs) stay archived in a dev build; a release never writes them.
- Order of work: the `vr_debug_*`, `vr_test_*` and mock families first (171, pure test aids), the probes and studios after
  (the studios are on the Debug menu; if any ships to players its prefs stay player cvars).
- Risk: a release APK on the Quest can no longer flip a debug draw (build a dev APK for that); the release check
  (`make_release.ps1`) learns to assert no `vr_test_` name is in the exe.

## 4. Code paths not taken

- **`#if 0`**: none in Quake/vr or QC. 20 upstream files (Ironwail, miniz, stb, imgui) have them: left as upstream.
- **C++ functions with no caller**: the 20 the scan found went in cleanup1. The scan sees only free functions defined at
  file or namespace level: a linker pass finds the rest (Tooling, below).
- **Game functions named nowhere: done (qcidiom2, 2026-11-30).** 123 removed (4,101 lines in 43 files, their 246 declarations in decls/*.h; the scan: `scratch/qci2_uncalled.py` of the qcidiom2 worktree, its list `scratch/qci2_uncalled.txt`): a function of the table kept when its name appears anywhere else in Quake/game, as a string in the engine, in quakevr/ or Misc/, when it has no upper-case letter (a spawn function), when a function global starts with its number, or when its name looks like an entity callback (think/touch/use/die/pain/death/spawn: a 1.1 save may hold one). Their table lines are blanked (`{"", nullptr}`), so every other number, QCPP_ENTERF and save stays; a function in a struct array's initial values (VR_INFECT_ROWS's precache functions, called through the array) is kept. The old list follows. (after the conversion): 72, ~2,000 lines, mostly entry points of the imported mods that
  the amalgamation replaced: AD `ad_PlayerPostThink` (282), `ad_PlayerPreThink` (208), `ad_SetChangeParms`,
  `ad_ClientConnect` / `Disconnect` / `Kill`, `ad_BaronCheckAttack`, `ad_GugCheckAttack`; Copper `cu_CheckPowerups`
  (148), `cu_WaterMove` (142), `cu_PlayerDeathThink`, `cu_PlayerJump`, `cu_IntermissionThink`, `cu_CheckWaterJump`,
  `cu_FrustumCheck`; rogue teamplay `TeamFlagStatusReport` (142), `TossBackpack`, `GetTeamColor`; id's `T_BeamDamage`,
  `ChooseTurn`, `LaunchMissile`; honey `ghost_think_OLD`; ours `MG_InitLightStyles` (48), `VR_Mat_Plates`,
  `VR_FlatDual_StillNeeds`. Lowercase spawn functions were skipped (maps call them by classname). Full list:
  `scratch/auditcode/qcuncalled.txt`. Removing them shrinks the generated C++ too.
- **Default-off experiments nobody turns on**: the five found went in cleanup1.
- **Old config migrations**: `vr_cvars.cpp` keeps every `vr_cfg_version` step since the first release (a 1.0 config still
  upgrades). Keep: a player can come from any version.

## Tooling

The scans above are heuristics. A precise dead-code pass for the C++ is the linker's: a no-LTO build linked with
`/OPT:REF /VERBOSE` (lld-link) prints every function it discards; with `-ffunction-sections` that is every unreferenced
one, members and statics included. `-Wunused-function -Wunused-member-function -Wunused-template` in the quick build
catches the file-local ones as warnings. Both would be a separate job (the build tooling research his words also ask for).
`cvar_inventory.py` could grow `--ab` and `--debug` reports from this audit's keyword scans.
