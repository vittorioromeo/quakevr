# Archive: finished or superseded, kept for reference, not updated

Code comments cite these as `archive/<name>.md`. Test scripts that only these documents named were removed
(`git log --diff-filter=D -- <path>` finds one). Search them; the round logs are too long to read. Searches skip this
folder; name it to search it.

## Round logs

| File | Round |
|---|---|
| [ROUND21.md](ROUND21.md), [ROUND21_2026-09.md](ROUND21_2026-09.md), [ROUND21_2026-10-01_03.md](ROUND21_2026-10-01_03.md) | Up to the 1.0.0 release (2026-09 to 2026-10-03): melee from recordings, fitted hands, the flashlight; the two dated files are its early sections |
| [ROUND22.md](ROUND22.md) | After 1.0.0 (October 2026): the native Linux build, the source splits, Quest start, armed monsters begin |
| [ROUND23.md](ROUND23.md) | Late October to early November 2026 |
| [ROUND24.md](ROUND24.md) | November 2026 |
| [ROUND25.md](ROUND25.md) | November 2026, to the 1.1 release and the 1.2 betas |
| [ROUND26.md](ROUND26.md) | Late November to early December 2026 |
| [ROUND27.md](ROUND27.md) | From 2026-12-07, towards 1.2 |
| [ROUND28.md](ROUND28.md) | 2026-12-10 to 12-22, towards 1.2: the largest (carved worlds, split screen, flat play, the drill, gore) |
| [ROUND29.md](ROUND29.md) | 2026-12-22 to 12-25, towards 1.2: armed ogres, jointed limbs, grips, less memory, speed |

The live round is [../ROUND30.md](../ROUND30.md).

## Topic logs

The dated history, measurements and first designs behind a live document of the same name in `../`:

[ARCANE_DIMENSIONS](ARCANE_DIMENSIONS_LOG.md), [BENCHMARKS](BENCHMARKS_LOG.md), [BRUSH_TOOL](BRUSH_TOOL_LOG.md), [BUILD_SPEED](BUILD_SPEED_LOG.md),
[DEFORMATION](DEFORMATION_LOG.md), [DWELL](DWELL_LOG.md), [HULLS](HULLS_LOG.md),
[IRONWAIL_DIFF](IRONWAIL_DIFF_LOG.md), [IRONWAIL_ISOLATION](IRONWAIL_ISOLATION_LOG.md),
[MDL_DEQUANT](MDL_DEQUANT_LOG.md), [MG3](MG3_LOG.md), [MODEL_METADATA](MODEL_METADATA_LOG.md),
[MP_PLAN](MP_PLAN_LOG.md), [MULTI_MENU](MULTI_MENU_LOG.md), [NAVMESH](NAVMESH_LOG.md), [QC_TO_CPP](QC_TO_CPP_LOG.md),
[QUEST_OPTIMISATIONS](QUEST_OPTIMISATIONS_LOG.md), [RAGFIRE](RAGFIRE_LOG.md), [SPLITSCREEN](SPLITSCREEN_LOG.md),
[STEREO](STEREO_LOG.md), [TEMPORAL](TEMPORAL_LOG.md), [THROWING](THROWING_LOG.md), [TRACY](TRACY_LOG.md),
[vulkan/DESIGN](vulkan/DESIGN_LOG.md).

[BACKLOG_CLOSED_1222.md](BACKLOG_CLOSED_1222.md), [BACKLOG_CLOSED_1225.md](BACKLOG_CLOSED_1225.md): the backlog items closed on those
days, and what closed each.
[TESTING_RECIPES.md](TESTING_RECIPES.md): "how to retest feature X", feature by feature.

## The Vulkan port

The papers of the port from OpenGL to Vulkan (December 2026), in `vulkan/`; what is so now is in [../vulkan/](../vulkan/):

- [VULKAN_MIGRATION.md](VULKAN_MIGRATION.md): the research before it.
- [HANDOFF_BASELINE.md](vulkan/HANDOFF_BASELINE.md), [HANDOFF_INTEGRATION.md](vulkan/HANDOFF_INTEGRATION.md),
  [HANDOFF.md](vulkan/HANDOFF.md), [CONTINUATION.md](vulkan/CONTINUATION.md): the port's state and what was left at each handoff.
- [PROGRESS.md](vulkan/PROGRESS.md), [PIECES.md](vulkan/PIECES.md): each piece as it landed; `vulkan/mail/`: the pieces' notes to each other.
- Where OpenGL sat: [the engine's renderer](vulkan/MAP_ENGINE_RENDERER.md), [a frame](vulkan/MAP_FRAME.md),
  [the calls](vulkan/MAP_GL_API.md), [the shaders](vulkan/MAP_SHADERS.md), [the VR passes](vulkan/MAP_VR_PASSES.md),
  [the platforms](vulkan/MAP_PLATFORM.md), [OpenXR, DLSS and Direct3D](vulkan/MAP_INTEROP.md), [the tests](vulkan/MAP_TESTS.md),
  [what the maps missed](vulkan/MAP_GAPS.md).

## Releases 1.1, 1.1.1 and the road to 1.2

[RELEASE_1_1.md](RELEASE_1_1.md), [RELEASE_1_1_READINESS.md](RELEASE_1_1_READINESS.md), [RELEASE_TODO.md](RELEASE_TODO.md),
[PATCH_NOTES_1.1.md](PATCH_NOTES_1.1.md), [RELEASE_NOTES_1.1.md](RELEASE_NOTES_1.1.md),
[PATCH_NOTES_1.1.1.md](PATCH_NOTES_1.1.1.md) (superseded by [../PATCH_NOTES_1.2.md](../PATCH_NOTES_1.2.md)),
[DEVLOG_1_2.md](DEVLOG_1_2.md) and [DEVLOG_1_2_POST.md](DEVLOG_1_2_POST.md) (drafts), [SHORTS_IDEAS.md](SHORTS_IDEAS.md).

## Reviews and audits

- **Code reviews of next:** [2026-11-18](REVIEW_NEXT_2026-11-18.md), [its multiplayer part](REVIEW_MP_2026-11-18.md),
  [2026-12-12](REVIEW_NEXT_1212.md), [2026-12-13](REVIEW_NEXT_1213.md), [2026-12-20](REVIEW_NEXT_1220.md),
  [2026-12-22](REVIEW_NEXT_1222.md), [through a915577ef7](REVIEW_NEXT_A915.md).
- **Architecture:** [first](ARCHITECTURE_REVIEW.md), [second](ARCHITECTURE_REVIEW_2.md) and
  [third (the dedicated host)](ARCHITECTURE_REVIEW_3.md) review, December 2026; [TECHDEBT_2026-10-09.md](TECHDEBT_2026-10-09.md).
- **Code, settings and files:** [CODEBASE_AUDIT_2026-12.md](CODEBASE_AUDIT_2026-12.md),
  [CVAR_TUNABLE_AUDIT_2026-12.md](CVAR_TUNABLE_AUDIT_2026-12.md) (what is left of both:
  [CLEANUP_FOLLOWUP_2026-12.md](CLEANUP_FOLLOWUP_2026-12.md)), [AUDIT_CODE.md](AUDIT_CODE.md),
  [AUDIT_FILES.md](AUDIT_FILES.md), [CVAR_AUDIT.md](CVAR_AUDIT.md), [REPO_CLEANUP.md](REPO_CLEANUP.md),
  [DOCS_REVIEW.md](DOCS_REVIEW.md).
- **The game:** [MELEE_AUDIT_1211.md](MELEE_AUDIT_1211.md), [AUDIO_REVIEW.md](AUDIO_REVIEW.md),
  [MENU_REVIEW.md](MENU_REVIEW.md), [PBR_STOCK_AUDIT.md](PBR_STOCK_AUDIT.md) (its data in `data/`),
  [FLINCH_RETROSPECTIVE.md](FLINCH_RETROSPECTIVE.md) (a removed system), [PARTICLES.md](PARTICLES.md),
  [ACTIVE_RAGDOLL_FIXES.md](ACTIVE_RAGDOLL_FIXES.md), [SLIMEVR_REVIEW.md](SLIMEVR_REVIEW.md) (full-body trackers),
  [ENEMY_AI_REVIEW_2026-12-29.md](ENEMY_AI_REVIEW_2026-12-29.md) and
  [what followed it](ENEMY_AI_FOLLOWUP_2026-12-29.md), [EXPANSIONS.md](EXPANSIONS.md) (the official expansions).
- **Zancle:** [ZANCLE_REPORT.md](ZANCLE_REPORT.md) (issues and proposals for its author),
  [ZANCLE_CONCURRENCY_REVIEW_2026-10-04.md](ZANCLE_CONCURRENCY_REVIEW_2026-10-04.md),
  [GLM_TO_ZANCLE.md](GLM_TO_ZANCLE.md) (whether its vectors can replace GLM).

## Performance measurements

[PERF_1_1.md](PERF_1_1.md), [PERF_1102.md](PERF_1102.md), [OVERNIGHT_REPORT_2026-12-09.md](OVERNIGHT_REPORT_2026-12-09.md),
[CARVE_PERF_REVIEW.md](CARVE_PERF_REVIEW.md), [MULTI_SCENARIO_PROFILE.md](MULTI_SCENARIO_PROFILE.md),
[AD_CASTER_CPU_OPTIMIZATION.md](AD_CASTER_CPU_OPTIMIZATION.md),
[QC_LIQUID_WOUND_CPU_OPTIMIZATION.md](QC_LIQUID_WOUND_CPU_OPTIMIZATION.md), [GUN_HULL_REUSE.md](GUN_HULL_REUSE.md),
[VOXEL_OPTIMIZATION.md](VOXEL_OPTIMIZATION.md), [PICKUP_THINKS.md](PICKUP_THINKS.md); `build_reports/` (what each build
measurement found); `data/` (the Tracy overhead CSVs).

## Plans, designs and research, built or superseded

- [PLAN.md](PLAN.md): the port from Quake VR (QuakeSpasm-Spiked) to Ironwail, its principles and decisions.
- [GRAPHICS.md](GRAPHICS.md): why Quake looks flat in VR, and the graphics plan that followed (now ../LIGHTING.md and others).
- [STEALTH_PLAN.md](STEALTH_PLAN.md), [RELOAD_PLAN.md](RELOAD_PLAN.md), [MG3_PLAN.md](MG3_PLAN.md): what was built is in
  STEALTH.md, RELOAD.md and MG3.md.
- [MP_DESIGN.md](MP_DESIGN.md): superseded by [../MP_PLAN.md](../MP_PLAN.md) where they differ.
- [SERVER_THREAD.md](SERVER_THREAD.md): the server tick on a worker thread: design and audit; built, then taken out.
- [DEFORMATION-RESEARCH.md](DEFORMATION-RESEARCH.md): destructible worlds in Doom and Quake III.
- [MENU_HIERARCHY_PROPOSAL.md](MENU_HIERARCHY_PROPOSAL.md): the settings' hierarchy (now ../MENUS.md).
- [QC_VM.md](QC_VM.md), [QC_JIT.md](QC_JIT.md), [MODS.md](MODS.md): the QuakeC interpreter, the JIT idea and the
  compatibility mode for other mods, all gone with the C++ game code ([../QC_TO_CPP.md](../QC_TO_CPP.md)).
- The playtest checklist's tidies: [CHECKLIST_REORG.md](CHECKLIST_REORG.md), and what each dropped:
  [12-12](CHECKLIST_DROPPED_1212.md), [12-14](CHECKLIST_DROPPED_1214.md), [12-20](CHECKLIST_DROPPED_1220.md),
  [12-22](CHECKLIST_DROPPED_1222.md), [12-25](CHECKLIST_DROPPED_1225.md).
