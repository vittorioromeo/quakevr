# Code audit: A/B flags, cvars to promote, debug-only cvars, code paths not taken (2026-11-30)

Audit only (branch agent/auditcode): nothing here is removed yet; each item waits for the author's yes. Asked for in his
words of 2026-11-30 ("settings that were added as A/B testing flags ... get rid of the old versions", "CVARs that need to
be promoted, and CVARs that look like they're debug only, so we can keep them only on my side", "Code paths that are
not taken anymore"). QuakeC is frozen for the C++ conversion: QC items are tagged **after the conversion**.

How it was found (all re-runnable; scripts under `scratch/auditcode/`, not committed):
`Misc/quakevr/cvar_inventory.py --csv` (3,897 cvars: default, reads, menus, cfgs, tests, last commit), keyword scans of
the comments in `vr_cvars.inc` and `vr_tunables.inc` ("as before", "the old", "A/B", "same results", "compare"), every
candidate's read sites and setters (tests, scenes, shipped cfgs, presets, QC) and its first commit (`git log -S`), his
config read only (`quakevr-iw/quakevr/ironwail.cfg`, `tunables.cfg`, the `*_my_settings.cfg` files) against the
defaults, a token cross-reference for functions with no callers (C++ and QC), and `#if 0` blocks.

## Summary

| Category | Found | Proposed for removal / change | Est. lines removable |
|---|---|---|---|
| 1. A/B flags whose new path won | 52 switches in 9 groups | 34 remove the old path now, 9 after the conversion, 9 keep (escape hatches: move to tunables) | ~1,300 C++ (+ QC fallbacks after the conversion) |
| 2. Cvars to promote (his config vs defaults) | 62 differ; 37 not obviously personal | 3 promote (dagger mount), 3 ask, 3 already auto-promoted keys; the rest personal or bookkeeping | 0 (value changes) |
| 3. Debug-only cvars | 655 by name/comment (98 `vr_debug_*`, 73 `vr_test_*`, 104 studio, 380 other probes/tests/mocks); ~40 of them are player settings | a `QVR_DEVCVAR` table: live in dev builds, constants in a release (as the tunables are) | 0 in source; release exe loses their code and ~600 console/config names |
| 4. Code paths not taken | `#if 0`: 0 in our code (20 upstream); 20 C++ functions with no caller; 72 QC functions with no caller; 5 default-off experiments nobody turns on | remove the uncalled functions and the lost experiments; QC after the conversion | ~100 C++ functions + ~400 experiment lines; ~2,000 QC |

Totals: about 1,800 C++ lines removable now or soon, about 2,000 more QC lines after the conversion.

## Top 15 removals (by lines and risk)

| # | What | Est. lines | Risk | When |
|---|---|---|---|---|
| 1 | Uncalled QC from the imported mods (AD `ad_PlayerPostThink` 282, `ad_PlayerPreThink` 208, Copper `cu_CheckPowerups` 148, `cu_WaterMove` 142, rogue `TeamFlagStatusReport` 142, ...: 72 functions) | ~2,000 QC | low | after the conversion |
| 2 | `vr_agpose_native` 0/2: the compare mode (`agpCompare`, the compare state, `vr_agpose_compare`) | ~320 | medium (keep `VR_AGP_PoseQC` for the studios' cases) | after the conversion |
| 3 | `vr_qc_native_think` 0/2: QuakeC re-run and field compare, `vr_agthink_compare` | ~200 | medium | after the conversion |
| 4 | 17 decided flat-screen switches (tunables `vr_flat_swing`, `vr_flat_parry`, `vr_flat_bash`, `vr_flat_hand_collide`, ...: "0: as before") | ~150 | low | now |
| 5 | Menu Look switches (`vr_menu_hl_fit`, `vr_menu_fold`, `vr_menu_big_hl`, `vr_menu_icons`, `vr_runsetup_groups`, `vr_menu_vr_style`, ...): off paths, or make them tunables | ~120 | low | now |
| 6 | `vr_qc_builtin_fast` 0/2: the slow branches and the bones / paths checks | ~120 | low | now (C++ only) |
| 7 | `vr_qcexec` 2 and 3 (switch loop, the pre-fastcall goto loop) and the `vr_qcexec_fuse` switch; keep 0 (Ironwail's loop) and 1 (goto + fuse) | ~100 | low (clang everywhere) | now |
| 8 | `vr_gl_world_dlmap_keep` (default 0, the questopt experiment never shipped on) with its check mode and stats | ~90 | low | now |
| 9 | Lost Quest experiments, default 0: `vr_gl_opaque_noblend` (qlrz), `vr_gl_alias_lazy_blend` (questperf2), `vr_xr_direct` (C4p/C5) | ~80 | low (Quest perf: one headset A/B to confirm) | now |
| 10 | 20 C++ functions with no caller (`swingStrikeMiddle`, `applyStandalone`, `bodyFitsGate`, `setProvider`, `closeExtraInstances`, ...) | ~100 | very low | now |
| 11 | `vr_nav_share` 0 (every chaser's own search) and its `vr_nav_unreach_backoff_max` to a tunable | ~30 | low | now |
| 12 | `vr_runpick_bn` and `vr_mg3_bn_start` (an old config's Bloody Nightmare toggle; a console aid since runsetup3) | ~30 | low | now |
| 13 | `vr_move_legacy` (the stick before 2026-10-25, for old takes' replays) | ~25 | low | once the takes are re-recorded (BACKLOG 7) |
| 14 | `vr_box3d_avx2` (default 0; AVX2 measured no faster, ROUND22) and `vr_attach_turn` (attach2's comparison) | ~25 | very low | now |
| 15 | `vr_pmove_own` / `vr_pmove_bots` 0 (the walk outside vr_pmove) | ~40 C++ + QC | high (the single-player walk; pmtrace tests set 0) | after MP settles and the conversion |

## 1. A/B flags whose new path is the default

Evidence per item: declaration, default, reads (C++ sites; QC by `cvarh_` handle), setters to the old value in tests or
scenes, first commit. "Old path" is what the non-default value runs.

### 1a. QuakeC moved into the engine (the compare modes): after the conversion

These ran the QC version and the engine port side by side to prove "the same results". Once the generated C++ is the
only QuakeC, the QC path and the compare tooling go; the engine port stays.

| Cvar | Default | Reads | Tests set old | First commit | Action | Risk |
|---|---|---|---|---|---|---|
| `vr_agpose_native` (vr_cvars.inc:3339) | 1 | vr_builtins_agpose.inc:1774, 2422, 2662; Debug rows | none | 20e8cb34f9 2026-11-23 qcpu2 | drop 0 and 2 (`agpCompare` 2415-2615, `vr_agpose_compare`); keep `VR_AGP_PoseQC` only for the cases the engine hands back (Pose Studio, Grip Editor, toolgun ghost) | medium |
| `vr_qc_native_think` (:3341) | 1 | vr_builtins_agthink.inc:386, 429; compare 205-420 | none | ecdaff3fc8 2026-11-28 qcnative | drop 0 and 2, `vr_agthink_compare` | medium |
| `vr_qc_builtin_fast` (:3344) | 1 | vr_animsmooth.cpp:1568, vr_builtins_agpose.inc:256, 1860, vr_nav.cpp:4532 | none | 8439ceb77b 2026-11-28 qcbuiltins | drop 0 and 2 (`pointBonesCheck`, `pathCheck`): C++ only, can go now | low |
| `vr_qc_scan_share` (tunable :1855) | 1 | vr_builtins_agthink.inc:24, 179 | none | c9601500df 2026-11-28 | drop 0 | low |
| `vr_agrunt_think_lod` (:3340) | 1 | QC (aglod) | aglod_test.py, aglod_test.sh set 0 (the comparison) | 7be6dd2800 2026-11-28 | keep while aglod_test compares; after the conversion make it a tunable | low |
| `vr_qcexec` 2/3, `vr_qcexec_fuse` (vr_qcexec.c:7, 282; archived) | 1, 1 | vr_qcexec.c:370-400 | qcexec bench only | QC_VM.md | keep 0 (Ironwail's loop) and 1 (goto with fusion); drop the switch loop (2: for compilers without computed goto: the engine builds with clang-cl and Android's clang; two `v143` configurations in Windows/ must be checked first) and 3 (the fastcall A/B); fuse always on in mode 1 | low |
| `vr_qc_cpp`, `vr_qc_builtin_progs` (vr_qccpp.cpp:33, 35) | build default | the VM entry | many | qcconv | keep until the switch, then they are the switch itself (mods still need the VM) | - |

### 1b. Engine work moved off the main thread or skipped when unchanged ("the same results")

Kept as escape hatches and A/B tools for perf work: **don't remove**; move the `CVAR_NONE` ones to `vr_tunables.inc` so a
release folds them to constants (the off path then compiles away there, the dev build keeps the switch):
`vr_particle_threads`, `vr_load_jobs`, `vr_texture_prefetch`, `vr_campaign_keep_models`, `vr_think_spread`,
`vr_gl_world_dlmap_reach`, `vr_hull_async` (mp_test.py sets 0), `vr_net_snapposes` (mp_test.py sets 0),
`vr_net_cullbroadcast`, `vr_net_ragdolls` (mp_test.py sets 0). Already tunables (fine as they are):
`vr_ragdoll_sleep_skip`, `vr_hitmodel_skin_keep`, `vr_hitmodel_points_subset`.

### 1c. Decided flat-screen behaviour ("0: as before"), all tunables, all 1 by default

The flat-screen rounds of 2026-11-08 to 11-26 each added an off switch for the old behaviour. None is set to the old value
by a scene, his tunables.cfg or a preset; three tests set it (see "Tests" column) to check the difference.

| Tunable (vr_tunables.inc) | Reads | Tests set old | First commit |
|---|---|---|---|
| `vr_flat_carry_drawn` :2062 | vr_view.cpp:6420 | - | fe1186d36c 11-10 |
| `vr_flat_swap_things` :2076 | vr_flatholster.cpp:496, 2000, vr_flatswap.cpp:462, QC | - | c2260779c6 11-12 |
| `vr_flat_grab_lay` :2158 | vr_view_hands.cpp:4010 | flatgrabhands (test removed) | bf2fd4c868 11-29 |
| `vr_flat_shove_both` :2204 | vr_flatplay.cpp:2687 | - | b8849345a2 11-08 |
| `vr_flat_hand_collide` :2243 | vr_flatplay.cpp:4754, vr_flatsight.cpp:1404-1501 | - | d763271c5d 11-08 |
| `vr_flat_swing_path_stop` :2245 | vr_flatsight.cpp:1419 | flatswing_test.sh | b949f6b587 11-11 |
| `vr_flat_swing` :2285 | vr_flatplay.cpp:2306 | - | 0b0e43b3a1 11-10 |
| `vr_flat_melee_aim_hit` :2308 | vr_flatplay.cpp:1071 | flatmelee_test.sh | e2222ecfa9 11-10 |
| `vr_flat_melee_grip` :2313 | vr_twohand.cpp:520, vr_view_weapon.cpp:1540 | - | 187a583c0a 11-10 |
| `vr_flat_melee_letgo` :2315 | vr_flatsight.cpp:2219 | - | 2d1d155a2a 11-10 |
| `vr_flat_parry` :2343 | vr_flatplay.cpp:1237, 6042 | - | 187a583c0a 11-10 |
| `vr_flat_bash` :2386 | vr_flatplay.cpp:2729, 6048, QC | - | 97f9e18925 11-23 |
| `vr_flat_pole_off_snap` :2418 | vr_view_hands.cpp:4970, 5088 | - | 9f5751a627 11-26 |
| `vr_flat_slide_arms` :2617 | vr_flatplay.cpp:5087 | - | 8836bc2272 11-10 |
| `vr_flat_rope_slide_lock` :2241 | vr_climb.cpp:6064 | - | c10acab39a 11-24 |
| `vr_flat_shove_pass_bodies` :2270 | vr_flatplay.cpp:2614 | - | e2222ecfa9 11-10 |
| `vr_shells_face_deflect` :671 | vr_shells.cpp:407 | flateject_test.sh | 1d92c6206d 11-10 |

Action: remove the switch and the old branch; the four tests lose their "old" leg (they compare it with the new one).
Risk low. Also decided, same pattern, VR side: `vr_embed_move_at_wound` (:2809, vr_box3d_ragparts.cpp:1047),
`vr_embed_move_handle` (:2810, QC: after the conversion), `vr_ragknock` (:1546, vr_box3d_step.cpp:1596),
`vr_nav_trail` (:2900, QC; stealth_tests.sh and teleporters_test.sh set 0: keep until those legs are dropped).

### 1d. Menu Look (2026-11-13, ff03cad985) and other menu presentation switches

Player-settable rows that only change the menus' look; the old look is not something a player needs. Read by the menu
code only (cvar_inventory's "read by neither" list: 66 cvars, all menu-presentation). Action: drop the on/off switches
(`vr_menu_hl_fit`, `vr_menu_fold`, `vr_menu_big_hl`, `vr_menu_icons`, `vr_runsetup_groups`, `vr_menu_group_tags`,
`vr_menu_vr_style`, `vr_menu_flat_shortcuts`, `vr_menu_recolor`) and move the look numbers (`vr_menu_section_gap`,
`*_scale`, `*_alpha`, `vr_menu_icon_*`, `vr_menu_group_*`, `vr_menu_flash_*`, `vr_menu_recolor_*`) to tunables. Their
rows leave the menus: run `vr_menu_path_check` and update `make_vrcalibration_map.py` if any is on a board. Risk low.

### 1e. Single switches

| Cvar | Default | Reads | Old path | Action | Risk |
|---|---|---|---|---|---|
| `vr_attach_turn` (:223) | 1 | vr_builtins_melee.inc:1044 | attachments not turned with the gun ("attach2's comparison"; cfc5efb9cd 11-26) | remove | very low |
| `vr_nav_share` (:3178) | 1 | vr_nav.cpp:4594 | each chaser's own full search (62aeb631b8 11-28) | remove 0; backoff max to a tunable | low |
| `vr_box3d_avx2` (:324) | 0 | vr_box3d.cpp:406, diag | AVX2 kernels: "measured no faster" (ROUND22) | remove the switch (SSE2 kept) | very low |
| `vr_move_legacy` (:1031) | 0 | vr_input.cpp:582, 2709, 2983, vr_motion_play.cpp:556 | the stick before 10-25, for takes recorded before | remove once the melee takes are re-recorded (BACKLOG 7) | low |
| `vr_runpick_bn` (:4572) | 0 | vr_runsetup.cpp:180, 750, 1324 | an old config's Bloody Nightmare toggle (out of the menus since runsetup3) | remove with `vr_mg3_bn_start` (console aid, vr_runsetup.cpp:753, QC) | low |
| `vr_agrunt_shotdisarm_block` (:3132) | 1 | vr_builtins_agthink.inc:24, 140; menu row | pellets on into the body; 4 QC tests switch it | keep: a gameplay rule with a menu row | - |
| `vr_handsource_gate` (:4833) | 1 | vr_handsource.cpp:93 | made-up hand motion triggers gestures; flatinput_test.sh and a QC test switch it | keep (tests), or make it a tunable | - |
| `vr_pmove_own`, `vr_pmove_bots` (:375, :374) | 1 | vr_predict.cpp:183, 189 | the walk outside vr_pmove (QC/engine); pmtrace_*.sh set 0 | keep until MP settles and the conversion; then remove | high |

Player options whose "0" is the old look, kept unless he says otherwise: `vr_decal_melee`, `vr_weapon_screen_style`,
`vr_gunsfx`, `vr_melee_swish`, `vr_body_elbow_spread`, `vr_snd_limiter`, `vr_portals_recursion`, `vr_death_view`,
`vr_parallax_refine`, `vr_shadow_atlas_grow`, `vr_body_ranger_head`, `vr_flat_tonemap` and `vr_model_light_grid`
(hidden weak-GPU escapes, 2026-11-11). Not A/B (real features): `vr_controller_legacy_pose`, `vr_xr_runtime_fallback`.

## 2. Cvars to promote (his config against the defaults)

62 of his values differ from the defaults (ironwail.cfg 51, tunables.cfg 0: already promoted, the `*_my_settings.cfg`
preset snapshots 11). None of the ironwail.cfg ones are covered by the auto-promote (tune_promote.py covers tunables.cfg
only), except the pose keys, grips and IK stretch (pose_promote.py) and reloads.txt.

| Cvar | His | Default | Menu row | Proposed |
|---|---|---|---|---|
| `vr_attach_dagger_x` / `_y` / `_z` | -1 / 0.48 / -0.7 | -2.79 / 0.339 / -1.47 | none (attach tuning) | **promote** (his mount tweak of the dagger bayonet, daggerattach 2026-11-27; "his tweaks become defaults") |
| `vr_gore_dents` | 0 | 1 | Advanced > Gore > Flesh Dents | **ask**: he turned dents off; a default change, or his taste? |
| `vr_flat_taa` | 1 | 0 | Advanced > Graphics > Post-processing > Flat: TAA | **ask**: flat TAA on by default? (a graphics default, not tuning) |
| `vr_climb` | 0 | 1 | Advanced > Movement > Climbing | **ask** (likely his comfort: keep) |
| `vr_agrunt_poses`, `vr_agrunt_grips`, `vr_agrunt_ik_stretch` | his keys | - | Rig Studio | already auto-promoted each ship |
| `vr_rope_spawn_length` / `_mass` / `_thickness` | 528 / 58 / 6 | 256 / 0 / 1.5 | toolgun Rope Settings | personal (toolgun): not promoted |
| `vr_autosave_list_all`, `vr_window_view`, `vr_notes`, `vr_motion_button`, `vr_takes_keys`, `vr_mp_room` | | | | personal or dev workflow |
| `vr_bodycal_*`, `vr_height_calibration`, `vr_toolgun_*`, `vr_rigstudio_*`, `vr_spectator_*`, `vr_menu_*`, `vr_maps_skill`, `vr_xr_runtime` | | | | personal (calibration, toolgun, studio, view) |
| `vr_cfg_version`, `vr_props_version`, `vr_wofs_version`, `vr_bindings_version`, `vr_flat_pad_defaults_version`, `vr_mp_clientkey`, `vr_tutorial_started` | | | | bookkeeping, never defaults |

The `standalone_my_settings.cfg` / `graphics_my_settings.cfg` rows (shadows, lights, `vr_tonemap 1`) are a preset's
"My Settings" snapshot, not live values: not candidates.

## 3. Debug-only cvars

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
- **C++ functions with no caller** (declaration and definition only; token cross-reference, comments stripped): 20,
  ~100 lines: `classicLine` (vr_gameplaypresets.cpp:581), `Task::tryRun` (vr_jobs.cpp:242), `clientCount`
  (vr_netragdoll.cpp:608), `closeExtraInstances` (vr_menu_instances.inc:169), `swingStrikeMiddle` (vr_flatplay.cpp:6333),
  `idCheck` / `idConflicts` / `idConflictsSeen` (vr_imgui.cpp:438-449), `defaultShoulderOffset` / `Rise` / `Swing`
  (vr_bodycal.cpp:3344-3354), `hasTag` (vr_checklist.cpp:726), `ropeHandOffset` (vr_climb.cpp:5797), `applyStandalone` /
  `standaloneLevel` (vr_gfxpresets.cpp:657, 669), `serverRecording` (vr_netsnap.cpp:1385), `bodyFitsGate`
  (vr_portals_gates.cpp:195), `clearGoals` (vr_raggoals.cpp:521), `revolverTurned` (vr_view.cpp:4579), `setProvider`
  (vr_weaponwheel.cpp:1704). Action: remove with their declarations. Risk very low (the build says if one was used). The
  scan sees only free functions defined at file or namespace level: a linker pass finds the rest (below).
- **QC functions with no caller** (after the conversion): 72, ~2,000 lines, mostly entry points of the imported mods that
  the amalgamation replaced: AD `ad_PlayerPostThink` (282), `ad_PlayerPreThink` (208), `ad_SetChangeParms`,
  `ad_ClientConnect` / `Disconnect` / `Kill`, `ad_BaronCheckAttack`, `ad_GugCheckAttack`; Copper `cu_CheckPowerups`
  (148), `cu_WaterMove` (142), `cu_PlayerDeathThink`, `cu_PlayerJump`, `cu_IntermissionThink`, `cu_CheckWaterJump`,
  `cu_FrustumCheck`; rogue teamplay `TeamFlagStatusReport` (142), `TossBackpack`, `GetTeamColor`; id's `T_BeamDamage`,
  `ChooseTurn`, `LaunchMissile`; honey `ghost_think_OLD`; ours `MG_InitLightStyles` (48), `VR_Mat_Plates`,
  `VR_FlatDual_StillNeeds`. Lowercase spawn functions were skipped (maps call them by classname). Full list:
  `scratch/auditcode/qcuncalled.txt`. Removing them shrinks the generated C++ too.
- **Default-off experiments nobody turns on** (not in his config, tests, scenes or presets): `vr_gl_world_dlmap_keep`
  (questopt, fa888fc891 11-28: "off: no surface kept in hip1m1"), `vr_gl_opaque_noblend` (qlrz 1a69f78134 11-23: "LRZ
  ends again, cause open"), `vr_gl_alias_lazy_blend` (questperf2 00afbda192 11-28), `vr_xr_direct` (C4p/C5 e63d5306ae
  11-16), `vr_box3d_avx2`. Action: remove the experiment's path (or park it as a tunable if a Quest A/B is still planned:
  BACKLOG). Risk low.
- **Old config migrations**: `vr_cvars.cpp` keeps every `vr_cfg_version` step since the first release (a 1.0 config still
  upgrades). Keep: a player can come from any version.

## Tooling

The scans above are heuristics. A precise dead-code pass for the C++ is the linker's: a no-LTO build linked with
`/OPT:REF /VERBOSE` (lld-link) prints every function it discards; with `-ffunction-sections` that is every unreferenced
one, members and statics included. `-Wunused-function -Wunused-member-function -Wunused-template` in the quick build
catches the file-local ones as warnings. Both would be a separate job (the build tooling research his words also ask for).
`cvar_inventory.py` could grow `--ab` and `--debug` reports from this audit's keyword scans.
