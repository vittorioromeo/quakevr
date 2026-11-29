# Files audit: assets, branches, folders, scripts, docs (2026-11-30, agent/auditfiles)

His words (2026-11-30): look for "assets and branches and folders that are not used anymore", "scripts and outdated
documentation". **Audit only: nothing was deleted, moved or changed**, apart from this file. Every action below is a
proposal for him to approve; when approved, files are parked (`F:\QVR-Parked`), not deleted. Earlier passes:
[REPO_CLEANUP.md](REPO_CLEANUP.md) (2026-10-06, its removals done 2026-10-07) and [DOCS_REVIEW.md](DOCS_REVIEW.md);
this one only lists what is new since. Base: `origin/next` at 5941b2b0e. Method: scripts in the worktree's `scratch/`
(`af_*.py`): each tracked file's name looked up in every other tracked text file, `.bsp`, the kit, with the
generated names (controller pictures, skyboxes) checked by hand.

## Summary

| Category | Looked at | Unused / removable | Size | Proposed | Risk |
|---|---|---|---|---|---|
| Tracked assets under quakevr/ (models, skins, sounds, maps, gfx, textures) | 4,430 files, 292 MB | 1 sound (`sound/vr/bladeflesh.wav`, docs only) | 0.1 MB | park | none |
| Duplicate content (same bytes, 20 KB+) | 162 extra copies | mostly `Misc/quakevr/src_models/blend/*` copies of `quakevr/progs/*.png` | 23 MB | keep (Blender sources) or point the exporter at one copy | low |
| `art/` (banners, logos, webp) | 17 files | no reference anywhere in the repo | 21.6 MB | park to the assets release, drop from git | low (history keeps it) |
| `Tools/ericw-tools/embree4.dll` + `light.exe` | 2 files | used by the relight scripts; the 37 MB dll is tracked | 37 MB | keep, or fetch on demand (installer/assets release) | medium |
| Remote branches (origin) | 184 | 159 merged into next; 22 unmerged | | see Branches | low |
| Local branches | 433 | 426 merged; 5 unmerged; 3 patch-merged | | see Branches | low |
| Scripts, Misc/ and Tools/ | 898 scripts | 9 with no reference at all (really 1-2); 228 docs-only (standalone `*_test.sh/py`) | 1.2 MB | review, park the dead ones | low |
| Kit scripts (`qvr-kit`) | 28 files | 0 unreferenced; `slots.log` is 7.6 MB | 7.6 MB | rotate slots.log | none |
| Worktrees (`qvr-agents`) | 10 | all 10 on live agent branches today | | none now | |
| Ignored build/test output inside a tree | per tree | `build-android` 673 MB, `Installer` bin/obj ~347 MB, `evaltakes` 166 MB, `quakevr/eyeshots` 66 MB, `scratch` 47 MB, `quakevr/crash` 28 MB, saves/screens ~80 MB | ~1.4 GB per tree | park per tree when idle | none |
| Docs (`docs/vr-port`) | 129 md + 2 json + 2 csv, 18 MB | ROUND21-26 logs 7.2 MB; 12 finished/superseded docs; 29 broken links in 2 files; index misses 80 docs | ~8 MB archivable | archive folder + index | low |

**Biggest wins**, in order: (1) the six ROUND logs, 7.2 MB of text, into `docs/vr-port/archive/` with a one-page
index; (2) regenerate `docs/README.md` (80 of 129 docs are not in it); (3) the 5 stale/old branch groups on origin (about
60 branches that predate 2021 or are merged agent branches: tidy ref list, no size); (4) `art/` 21.6 MB and the embree dll
37 MB out of git; (5) per-tree ignored output, about 1.4 GB per worktree.

## 1. Assets

The project was cleaned on 2026-10-07, and it shows: of 1,050 tracked game assets checked (models and skins, sounds,
maps, gfx, textures_quetoo/pbr by directory), **nothing is orphaned** except the items below.

- **Unreferenced: `quakevr/sound/vr/bladeflesh.wav`** (96 KB). Named only in SOUNDS_OURS.md. Park. Risk none.
- False positives checked and kept: `gfx/vr/controllers/*` (names built as `<device>_l/_r/_s` in `vr_bindsetup.cpp`),
  `gfx/env/qvrday*` and `vs2night*` (skyboxes named by `make_day_sky.py`, `make_vs2_sky.py` and the maps).
- No orphaned skins: every `*.mdl_N[_norm].png` has its `.mdl`. Every `progs/*.mdl/.spr/.md5*`, every `.bsp` and every
  `sound/*.wav` is named by C++, QuakeC, a data file, a scenario or a map.
- `quakevr/textures/pbr` (1,990 hash-named pngs, 116 MB) and `textures_quetoo` (46 MB) are loaded by hash/directory
  (`pbr-manifest.json`, `vr_extmaps`); name lookups cannot prove their use. Keep. A hash-vs-manifest check
  (`pbr_stock_audit_test.py` territory) would tell whether manifest entries lost their png; not done here.
- Generated assets whose generator is gone, or the reverse: every map has a `.map` and the generators
  (`Misc/quakevr/maps/*_gen.py`, `make_*_map.py`) still exist. `make_vrragtriggers_map.py` has no caller but its
  output (`vrragtriggers.map`) is tracked: keep. Not checked: whether each `.bsp` is current against its `.map`.
- **Duplicates, 23 MB**: `Misc/quakevr/src_models/blend/<model>/*.png` repeat `quakevr/progs/*.png` (crate, barrel,
  plank, crowbar, flashlight); `v_*` norm maps repeat across weapons (`v_lava`/`v_nail`, `v_multi2`/`v_rock2`, etc.,
  ~2.3 MB); `vrbody_*_skinmask.tga` repeats ~0.2 MB; `Installer/.../logo_square.png` = `Misc/linux/flatpak/icon-512.png`
  and `app.ico` = `Windows/QuakeVR.ico`. Proposal: keep (the Blender sources need their own copy), or have the
  exporter write only into `quakevr/progs` and drop the source-side skin pngs. Risk low-medium (workflow change).
- **`art/` (21.6 MB, 17 files)**: banners, logos, webp; no file in the repo, README or the installer names it.
  Includes `vertical_logo_pixelated_0 - Copy.png`. Proposal: park outside git (assets release) after he confirms it is
  only marketing source. Risk low; history keeps it, the repo shrinks only after a history rewrite, which is not proposed.
- `Misc/pak/` (22 files, 0.6 MB: conback, maps): used by the pak build (`Misc/pak`); keep.
- Outside the repo (his root, not touched): `quake-textures-png` 1.2 GB (the HQ pack source), `quake-backup-20261004`
  70 MB, `ericw-tools-*` copies (6 folders/zips, ~320 MB, the repo carries its own `Tools/ericw-tools`),
  `quakespasm-spiked-clean`, `pak12.pak`, loose `vrstart.bsp/lit/lux`, `vrfiringrange.*`, `e1m7.*`, `wofs.cfg`,
  `devlog-poster` 188 MB. Listed so he can decide; I did not look inside.

## 2. Branches

Counts (origin/next as the base; `git cherry` for squashed copies): origin 184 refs (159 merged), local 433 (426 merged).

**Remote, merged into next, safe to delete (147 `origin/agent/*`, all dated 2026-11-12 to 2026-11-29)** plus the
non-agent merged ones: `claude/cranky-tharp-15db2a`, `claude/wonderful-tu-7241f7`, `flatpak-steamvr-logs`,
`linux-one-step-build`, `shader-quick-wins`, `tmp_nextcheck`, `tmpnext`, `vr-cleanup`, `vr-ironwail-menus`.
**Keep:** `next` (the line), `master` and `vr-ironwail` (merged, but named in the release/README docs; his call).
Proposal: delete the 147 + 9 after he agrees; the commits stay reachable through next. Risk none for content, low for
anyone with a worktree on one of them (the 10 live worktrees' branches are listed below: keep those).

**Remote, unmerged (22):**

| Branch | Date | Unique commits | What | Proposal |
|---|---|---|---|---|
| `agent/xinstaller` | 2026-11-19 | 2 | installer Linux phase 2 (CLI in WSL, Avalonia window behind a build switch); phase 1 `2241809217` | KEEP: real unfinished work, not in next |
| `linuxtest` | 2026-10-16 | 8 | Steam Frame / Linux ARM64 port: SIMD types, OpenXR GLX, Valve controller profile, LINUX_ARM64.md | KEEP (unmerged work; check against next's `LINUX.md` first) |
| `archive/old-solver-stacking` | 2026-09-27 | 2 | the paused own-solver stacking, archived on purpose | KEEP (its name says it is the archive) |
| `develop`, `develop2`, `quakevr-old` | 2022-24 | 68 / 57 / 49 | the pre-Ironwail Quakespasm-Spiked-based line | KEEP or tag `archive/pre-ironwail-*` and delete the branch |
| `develop_input_api`, `develop_otherinputs`, `develop_v003_2`, `develop_v003_3`, `develop_v0_0_3` | 2020-03 | 11-35 | 2020 prototypes | tag, then delete |
| `v004`, `v005`, `v005-local`, `v005_clean`, `v005_rebased`, `v006`, `v006_qss_merge`, `v006_huge_qss_merge`, `v006_server_protocol_wip_merge`, `qss_merge`, `arcanedimensiontest` | 2020-21 | 23-180 | release lines and failed merges of the old engine; `v005*` are 4 copies of one tip | tag the tips (`v006` and the beta release `v006_server_protocol_wip_merge`), delete the rest |
| `ironwail/master`, `ironwail/issue-102` | upstream remote | 6 / 3 | Ironwail's own refs, not ours | keep (remote-tracking of upstream) |

Tagging first keeps every commit named; 92 tags exist (the `v1.2.0-beta*` ones are the latest).

**Local, unmerged (5) and patch-merged (3):**
- `agent/qcconv2` (5 ahead, 4 unique; tree `qtune`, LIVE): qc2cpp compare/suite chunks, QC_TO_CPP.md section 8. Keep.
- `agent/questnext` (1): ROUND26 note only. `agent/promote1127b` (1): ROUND26 note only ("nothing new to promote").
  Park the notes into ROUND26.md if not there, then delete.
- `agent/beta6dry` (patch-merged, "Version 1.2.0-beta6"), `scratch_um_a`, `scratch_um_b` (same commit, "gitattributes:
  union-merge"; patch-equivalent already in next): delete.
- `pr75` (55 unique, 2026-10-16, "Frame launchers: force sysmem and draw world decals as meshes"; also not on origin):
  the only branch holding commits that exist nowhere else. Keep until he says; push it or tag it first.
- `develop` (local copy of origin/develop): as origin.
**Local, merged (426, of which 423 `agent/*`, plus `master`, `next`, `vr-cleanup`):** delete all but the 10 live
worktree branches, `next` and `master`. Risk none (merged), except a branch with no worktree that someone still plans
to resume (none seen).

## 3. Folders, scripts, worktrees, kit

- **Repo folders**: every top-level folder is in use (Android, Installer, Misc, QC, Quake, Tools, Windows, art, docs,
  quakevr). `Windows/` carries SDL2/OpenXR/curl/codecs/zlib: in use by the MSBuild project. `QC/`: all 727 `.qc/.qh`
  files are named by `progs.src` or another QC file (checked by name; nothing dead found, including the old
  `orig_mon_oldone.qc` kept for the official-QC diff). `Quake/vr/external/glm` (428 files) is large; I did not
  check which of its `ext`/`gtx` headers are used (a trim would be an hour's job, ~3 MB).
- **Scripts in Misc/ and Tools/ (898)**: 661 are named by code, other scripts, the kit or the build. **9 have no
  textual reference**: seven are Python modules imported by name (`mdlio`, `raster`, `zflib`, `body_blender`,
  `md5body`, `rig2png`, `hl_log`), which a file-name search cannot see: keep. **Really unused: `Misc/quakevr/move_towards_test.py`**
  (3 KB, nothing names it). Park.
- **228 scripts are named only in docs** (1.1 MB): standalone `*_test.sh/py/ps1` one-offs written for a feature
  round (`flat*_test.sh`, `toolgun_*_test.sh`, `ragdoll/*`, `foegrab/*`, `climb/*`, `config1xx_test.sh`...). Most have been
  replaced by in-game scenarios and `quakevr/scenarios` (248 files); they are not run by the suite or by `tests_for.py`.
  Proposal: for each, either wire it into a registry or park it; a one-by-one decision, so propose parking the whole
  set into `Misc/quakevr/old_tests/` (moved, not deleted) except the ones he still uses by hand. Risk low: they run
  only by hand and some call removed cvars (not verified per script).
- **Kit (`C:\OHWorkspace\qvr-kit`, 28 top files)**: each script is named by another kit file or the README except
  `nap.fifo` (0 B) and `canary.txt` (0 B, named by eval.sh and README: eval is dormant since the takes were parked,
  see BACKLOG section 7). `slots.log` is 7.6 MB and grows: rotate/park it. `ship.sh` (268 B) is a stub that only
  `ship_next.sh` and the README name: keep. No kit script is unreferenced.
- **Worktrees (10)** `dagger`, `integ`, `menuvis`, `mp`, `posebake`, `qfov`, `qtune`, `quest`, `questi`, `round25`: every
  one is on a live agent branch with a commit today (2026-11-29). **Nothing to retire now**; four have uncommitted edits
  (posebake 4, mp 2, qfov 2, qtune 2). Kit `bases/` has one entry per worktree (same 10 names); retire both together
  when a tree is retired (`remove_agent.ps1`, outside this audit). I could not total their disk size in time (a recursive
  `du` over them did not finish in 10 minutes: they hold ~1.4 GB of ignored output each, see the summary).
- **Ignored output inside a tree** (this tree, not tracked): `build-android` 673 MB, `Installer` bin/obj ~347 MB,
  `evaltakes` 166 MB, `quakevr/eyeshots` 66 MB, `scratch` 47 MB, `quakevr/crash` 28 MB, ~30 `.sav` files and
  screenshots ~80 MB, `out/`. Harmless; park per tree when the tree goes idle.

## 4. Docs

129 `docs/vr-port/*.md` (18 MB, 99 touched in November). Findings:

- **The index is stale**: `docs/README.md` names 49 of the 129; **80 docs are not in it**, among them current ones
  (PATCH_NOTES_1.2, SPLITSCREEN, RIGSTUDIO, TOOLGUN, MP_PLAN, QUEST_PLAN, QC_TO_CPP, ZANCLE...). Proposal: regenerate it
  (title + one line, grouped: Release, Systems, Research, Round logs, Archive). Risk none.
- **Broken links (29 in 2 files)**: `ZANCLE_CONCURRENCY_REVIEW_2026-10-04.md` (26 links to `C:/OHWorkspace/SFML/...` and
  `quakevr-iw/build-cmake/zancle-review/...`: the files are outside the repo, so the review's evidence is gone for
  anyone else); `Quake/vr/external/doomgeneric/README.md` (4 screenshots, upstream's). Proposal: archive the review,
  keep its text; leave doomgeneric's.
- **Round logs (7.2 MB)**: ROUND21 1.0 MB, ROUND22 2.3 MB, ROUND23 0.85, ROUND24 0.94, ROUND25 1.2, ROUND26 0.9 (live).
  Proposal: `docs/vr-port/archive/` already exists (7 files); move ROUND21-24 there now, ROUND25 once 1.2 ships, and add
  `archive/README.md`, a one-line-per-round index (dates, themes, branch names). References in other docs to
  "ROUND22.md, section X" need their path updated (a grep and replace); risk low.
- **Finished or superseded, proposed for `archive/`** (each states in its first lines it is a dated report or
  superseded): `RELEASE_1_1.md`, `RELEASE_1_1_READINESS.md`, `RELEASE_TODO.md` (1.1 is out), `PATCH_NOTES_1.1.md` and
  `RELEASE_NOTES_1.1.md` (frozen, keep reachable from the 1.1 tag instead), `PERF_1102.md`, `PERF_1_1.md`, `REVIEW_MP_2026-11-18.md`,
  `REVIEW_NEXT_2026-11-18.md`, `TECHDEBT_2026-10-09.md`, `REPO_CLEANUP.md`, `DOCS_REVIEW.md`, `MP_DESIGN.md` ("superseded where
  they differ by MP_PLAN"), `FLINCH_RETROSPECTIVE.md` (removed system, record only), `ZANCLE_CONCURRENCY_REVIEW_2026-10-04.md`,
  `CHECKLIST_REORG.md`, `DEVLOG_1_2.md` (draft), `SHORTS_IDEAS.md`. Keep in place: PLAN.md, VULKAN_MIGRATION.md (living).
- **Possible duplicates to merge, not done**: PATCH_NOTES_1.1.1 (55 KB, "grows with every change that ships in 1.1.1")
  vs PATCH_NOTES_1.2: confirm 1.1.1 was folded into 1.2 (his note: next release is 1.2, not 1.1.1), then archive one;
  QUEST_PLAN (213 KB) vs QUEST_OPTIMISATIONS; QC_TO_CPP vs QUAKEC_MIGRATION vs QC_JIT (three overlapping docs on one
  migration, written within days); BENCHMARKS (101 KB) vs PERF_DECISIONS.
- Data files in `docs/vr-port`: `pbr_stock_audit.json` 3.6 MB and `pbr_stock_runtime.json` 0.7 MB (outputs of
  `pbr_stock_audit_test.py`), `TRACY_*_OVERHEAD.csv`: move beside PBR_STOCK_AUDIT.md in `archive/data/`.

## Proposed actions in order (all need his yes; parking, not deleting)

1. Docs: regenerate the index, create `archive/README.md`, move the 5 finished round logs and the 17 finished docs. No code risk.
2. Branches: tag the 2020-24 tips, delete the 147 merged `origin/agent/*` + 9 other merged refs; delete the local merged branches
   not on a live worktree; keep `pr75`, `xinstaller`, `linuxtest`, `qcconv2` (decide on the first three).
3. Assets: park `bladeflesh.wav`, `move_towards_test.py`; move `art/` out of git.
4. Scripts: park the 228 docs-only one-offs by group after he skims the list (`scratch/af_scripts_out.txt` in this tree).
5. Rotate kit `slots.log`; park old per-tree output when trees go idle.

## Not covered (other jobs, or not checked)

Dead C++/QC code paths, A/B flags, cvars to promote or hide: separate audits (auditcode and others). Not checked: `.bsp`
freshness against `.map`, the manifest-versus-pbr-png match, glm header use, per-script validity of the 228 one-offs,
disk size of the 10 worktrees and kit bases (the `du` did not finish).
