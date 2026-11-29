# Files audit: what is still open (first audit 2026-11-30, agent/auditfiles; cleaned up by cleanup2)

His words (2026-11-30): look for "assets and branches and folders that are not used anymore", "scripts and outdated
documentation"; then: keep `art/`, remove the 228 old one-off test scripts that only docs mention (and the mentions),
do the docs cleanup, "keep AUDIT_CODE.md and AUDIT_FILES.md updated so I can clearly see what's left". This file lists
only what is left. Method of the first pass: each tracked file's name looked up in every other tracked text file, the
`.bsp`s and the kit. Parking means `F:\QVR-Parked`, never deleting.

**Done (cleanup2, 2026-11-30; details in ROUND26.md):** 184 one-off test scripts named only in docs removed (of
the 229 candidates, each re-checked; section 1 lists the ones kept), their mentions
reduced to the test's name; the docs cleanup (ROUND21-25 and 21 finished or superseded documents in `archive/` with an
index, QUEST_PLAN merged into QUEST_OPTIMISATIONS, `docs/README.md` regenerated as a full index, all 29 broken links
fixed, every link to a moved file updated); `art/` stays in the repo (his call: kept).

## Open

### 1. Scripts kept on purpose (his call whether any should go too)

The 228 list was re-checked against every script, test runner, scenario, checklist and kit file. Left in place because they
are tools or generators, not one-off tests, or something names them by import: `cvar_inventory.py`, `qvrprof.sh`,
`gpu_settings.py`, `ab_trees.py`, `physbench.sh`, `qc_switch.py` (QC_TO_CPP step 3), `pmtrace_all.sh`, `pbr_stock_sweep.ps1`,
`quoth_scenes.sh`, the `heavy_*_gen.py`, `make_*_sounds.py`, `make_sng_clean.py`, `make_vrclimb_map.py`, `make_vrslopes_map.py`,
`bsp_splice.py`, `bsp_set_entities.py`, `mdl_motion.py`, `fcpxml_check.py`, `checklist_fold_check.py`, `drop_pickup_overrides.py`,
`sight_picture.py`, `throw_calibration.py`, `toolgun_catalogue.py`, `adhum_mdl.py`, `boxluma.py`, `render_burstrifle.py`,
`check_shadow_casters.py`, `make_portal_views.py`, `relight_ambient_stats.py`; modules imported by name (`armsweep`, `sights`,
`beats`, `fcpxml`); `make_vrropes_map.py` and `vrarena_gen.py` (generators of tracked maps); `dwell_scan.py` (the Dwell
analysis, named by the kit's DWELL_P0.md); `menu_coverage.py` and `qc_convert.py`; the splitscreen self-test drivers
`seat_local_test.sh`, `seat_play_test.sh`, `seat_render_test.sh`, `split_join_test.sh` (splitscreen is in progress).
Source comments that name a removed script (about 20 in Quake/vr and QC, e.g. `body_lie_test.sh` in vr_avatar_lie.cpp) were
left alone: the engine verdict lines they cite still exist.

### 2. Assets

- **Unreferenced: `quakevr/sound/vr/bladeflesh.wav`** (96 KB, named only in SOUNDS_OURS.md). Park.
- **Duplicates, 23 MB**: `Misc/quakevr/src_models/blend/<model>/*.png` repeat `quakevr/progs/*.png`; `v_*` norm maps repeat across
  weapons (~2.3 MB); `Installer/.../logo_square.png` = `Misc/linux/flatpak/icon-512.png`, `app.ico` = `Windows/QuakeVR.ico`.
  Keep (the Blender sources need their own copy) or have the exporter write only into `quakevr/progs`.
- **`Tools/ericw-tools/embree4.dll` (37 MB) + `light.exe`** are tracked; used by the relight scripts. Keep, or fetch on demand.
- `quakevr/textures/pbr` (116 MB) and `textures_quetoo` (46 MB) are loaded by hash/directory: a manifest-versus-png check
  (`pbr_stock_audit.py` territory) was not done. `Quake/vr/external/glm` (428 files): which `ext`/`gtx` headers are used was not
  checked (~3 MB). Not checked: whether each `.bsp` is current against its `.map`.
- Outside the repo (his root, not touched): `quake-textures-png` 1.2 GB, `quake-backup-20261004`, six `ericw-tools-*` copies
  (~320 MB), `quakespasm-spiked-clean`, `pak12.pak`, loose `vrstart.*`, `vrfiringrange.*`, `e1m7.*`, `wofs.cfg`, `devlog-poster` 188 MB.

### 3. Branches

Another job (his follow-up item 1: delete old/obsolete branches locally and on the remote, keep v004-v006 as history,
investigate `pr75`) owns this; the first audit's findings, for reference: 159 of 184 remote and 426 of 433 local branches are
merged into next; unmerged and worth a decision: `agent/xinstaller` (installer Linux phase 2), `linuxtest` (Steam Frame /
Linux ARM64), `archive/old-solver-stacking`, `develop`, `develop2`, `quakevr-old` and the 2020 prototypes (tag, then delete),
local `agent/qcconv2` (live), `pr75` (55 commits that exist nowhere else; push or tag it first).

### 4. Kit and trees

- Kit `slots.log` is 7.6 MB and grows: rotate or park it. `nap.fifo` and `canary.txt` are 0 B (`canary.txt` is named by the dormant eval.sh).
- Ten worktrees (`dagger`, `integ`, `menuvis`, `mp`, `posebake`, `qfov`, `qtune`, `quest`, `questi`, `round25`), all on live branches.
  Ignored output inside each tree (`build-android` 673 MB, `Installer` bin/obj ~347 MB, `evaltakes` 166 MB, `quakevr/eyeshots` 66 MB,
  `scratch` 47 MB, `quakevr/crash` 28 MB, saves and screenshots ~80 MB; ~1.4 GB per tree): park per tree when it goes idle.

### 5. Docs, small leftovers

- Overlapping pairs not merged: BENCHMARKS.md (101 KB) vs PERF_DECISIONS.md (different jobs: scenario suite vs decisions; left).
- The kit's `shared/*.md` notes and briefs name moved or removed files (kit paths are listed in the cleanup2 report; not edited here).
