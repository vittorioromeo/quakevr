# Quake VR documentation

Every document in `docs/`, with one line on what it is for. The [README](../README.md) is the place to start: what
Quake VR is, the short installation and the default controls. New documents go in this index.

**Kinds of document.** *Guides* describe the game as it is now and are kept current. *Topic notes* explain one
system: how it works and why. *Research and plans* were written before or while something was built: their
"Status" line says how much of it exists. *Reports* are dated snapshots (measurements, reviews, feedback batches):
true on their date, not updated afterwards. The *round log* ([archive/ROUND27.md](vr-port/archive/ROUND27.md); the older rounds are in the [archive](vr-port/archive/README.md)) records the current feedback round as it
happens; the durable parts belong in a guide or topic note.

## For players and the game's systems from the outside

| Document | What it is |
|---|---|
| [INSTALL.md](INSTALL.md) | Installation in detail: the installer or the zip, OpenXR runtimes, the mission packs and official campaigns, custom maps and mods, HD textures, relit maps, performance, troubleshooting |
| [RELIGHTING.md](RELIGHTING.md) | Relit maps and see-through water: the relight script, and relighting in the game (one map or many, ericw-tools downloaded by the game) |
| [FEATURES.md](FEATURES.md) | Every feature and how to use it |
| [SETTINGS.md](SETTINGS.md) | The menu pages, console variables and config files |
| [RELEASE_NOTES_1.2.md](vr-port/RELEASE_NOTES_1.2.md) | The current beta release notes (what is new, what to try) |
| [PATCH_NOTES_1.2.md](vr-port/PATCH_NOTES_1.2.md) | The 1.2 patch notes (draft): everything since 1.1.0 |
| [MULTIPLAYER.md](vr-port/MULTIPLAYER.md) | Multiplayer for players: hosting, joining, coop and deathmatch, bots, voice chat, known issues |
| [SEATED.md](vr-port/SEATED.md) | Seated play: Position: Seated, the first row of VR Calibration and Body |
| [FLATPLAY.md](vr-port/FLATPLAY.md) | Flatscreen play (`-flatscreenmode`): the whole game on the desktop screen with no headset |
| [SPLITSCREEN.md](vr-port/SPLITSCREEN.md) | Local splitscreen in flatscreen mode: survey, inventory, options, plan |
| [LAUNCH_FLAGS.md](vr-port/LAUNCH_FLAGS.md) | The command-line flags Quake VR adds to Ironwail's |
| [TEXTURES.md](vr-port/TEXTURES.md) | The HQ texture pack (PNG): contents, credits, licence |
| [archive/MODS.md](vr-port/archive/MODS.md) | Other mods in VR: what the compatibility mode does and doesn't do |
| [MUTATORS.md](vr-port/MUTATORS.md) | Run setup and mutators: what a run is, the options, the presets |
| [GAMEPLAY_PRESET.md](vr-port/GAMEPLAY_PRESET.md) | The gameplay preset: Classic, Light, Unleashed (and Classic Quake) |
| [DISCORD.md](vr-port/DISCORD.md) | Discord Rich Presence: what the profile shows |
| [VOICENOTES.md](vr-port/VOICENOTES.md) | Voice notes: what each recorded note keeps |
| [ARMED_MONSTERS.md](vr-port/ARMED_MONSTERS.md) | Monsters that hold and fire your weapons: how they look, aim and shoot |
| [ARENA_DIRECTOR.md](vr-port/ARENA_DIRECTOR.md) | Survival Arena: the budget director |
| [ARCANE_DIMENSIONS.md](vr-port/ARCANE_DIMENSIONS.md) | Arcane Dimensions (AD): analysis, plan and port status |
| [DWELL.md](vr-port/DWELL.md) | Dwell and Copper: analysis and plan for native support |
| [QUOTH.md](vr-port/QUOTH.md) | Quoth: its maps under Arcane Dimensions' rules |
| [EXPANSIONS.md](vr-port/EXPANSIONS.md) | The official expansions (Dimension of the Past, Dimension of the Machine, Dawn of the Machine): audit and port status |

## For developers

| Document | What it is |
|---|---|
| [BUILDING.md](BUILDING.md) | Building the engine, the QuakeC and the release package; the tool scripts in `Misc/quakevr/` |
| [README.md](../Installer/README.md) | The Windows installer (C#, WPF): layout, build, `qvr-setup`, tests, package manifests |
| [ARCHITECTURE.md](vr-port/ARCHITECTURE.md) | The map for anyone adding code: subsystems and their files, the QC <-> C++ bridge, a frame's flow, the canonical helpers, where new code goes, the build's checks, tests and benches |
| [SOURCE_MAP.md](vr-port/SOURCE_MAP.md) | Which file holds what (the biggest Quake/vr files were split by pure moves) |
| [CODE_STYLE.md](vr-port/CODE_STYLE.md) | Conventions of the VR module: state, Zancle instead of the standard library, scratch buffers and caches |
| [ZANCLE.md](vr-port/ZANCLE.md) | Zancle instead of std:: (the mapping) |
| [ZANCLE_REPORT.md](vr-port/ZANCLE_REPORT.md) | Zancle issues and proposals found in the migration, for Zancle's author |
| [PLAYTEST.md](vr-port/PLAYTEST.md) | The playtest guide: build and install, controls, voice notes, what to try now, troubleshooting |
| [TESTING.md](vr-port/TESTING.md) | The testing guide: the mock headset, writing a test, test numbers, checklist scenarios, batched suites (the per-feature recipes are in the archive) |
| [BENCHMARKS.md](vr-port/BENCHMARKS.md) | The benchmark scenario suite (running it, what a run records, the scenarios) and the in-game profiling tools |
| [TRACY.md](vr-port/TRACY.md) | Profiling with Tracy |
| [BUILD_SPEED.md](vr-port/BUILD_SPEED.md) | What a build costs on the development PC and what has been done about it |
| [CACHES.md](vr-port/CACHES.md) | The derived-data cache kept on disk |
| [MOTIONS.md](vr-port/MOTIONS.md) | The motion recorder: melee takes, playing them back, the melee evaluation |
| [IRONWAIL_DIFF.md](vr-port/IRONWAIL_DIFF.md) | What the port changes in Ironwail's own files, and how to merge a new Ironwail |
| [MAPPING.md](vr-port/MAPPING.md) | Making maps for Quake VR in TrenchBroom: the game configuration and the entities |
| [MODELS_IN_BLENDER.md](vr-port/MODELS_IN_BLENDER.md) | Editing the body, weapons, gadget, flashlight and other models in Blender |
| [BLENDER_WORKFLOW.md](vr-port/BLENDER_WORKFLOW.md) | Models in Blender: the workflow and the add-on |
| [HANDS_IN_BLENDER.md](vr-port/HANDS_IN_BLENDER.md) | Editing the jointed hand model in Blender |
| [GLOVES.md](vr-port/GLOVES.md) | Editing the gloves |
| [MODEL_METADATA.md](vr-port/MODEL_METADATA.md) | The per-model metadata cache (`vr_modelmetadata.*`) |
| [MDL_DEQUANT.md](vr-port/MDL_DEQUANT.md) | .mdl vertex dequantisation |
| [PBR_PIPELINE.md](vr-port/PBR_PIPELINE.md) | Bump and parallax map generation |
| [archive/PBR_STOCK_AUDIT.md](vr-port/archive/PBR_STOCK_AUDIT.md) | Stock and mission-pack relief preservation (2026-10-13; the data is in archive/data) |
| [OFFICIAL_QC_SOURCE.md](vr-port/OFFICIAL_QC_SOURCE.md) | Where the official expansions' QuakeC comes from |
| [QC_TO_CPP.md](vr-port/QC_TO_CPP.md) | QuakeC to C++ (qc2cpp): the plan and its progress |
| [QUAKEC_MIGRATION.md](vr-port/QUAKEC_MIGRATION.md) | The guide: bringing another QuakeC mod in, and QuakeC -> C++ idioms |
| [archive/QC_VM.md](vr-port/archive/QC_VM.md) | The QuakeC VM's loop (`vr_qcexec`): history, removed by vmremove |
| [TRAILER.md](vr-port/TRAILER.md) | Tools for trailer footage: highlight markers, a rough cut, slow motion's sound |
| [RELEASING.md](vr-port/RELEASING.md) | Making and publishing a release: `Misc/release/make_release.ps1`, step by step, and the `latest.json` upload |
| [ANDROID_RELEASE.md](vr-port/ANDROID_RELEASE.md) | The Quest's release APK and its signing key |
| [INSTALLER.md](vr-port/INSTALLER.md) | Installer design, research and the author's decisions; section 13 is the app's phase 1 |
| [LINUX.md](vr-port/LINUX.md) | Linux (native build) |
| [CREDITS.md](vr-port/CREDITS.md) | Everything the port uses or learned from, with licences. Add to it as you go |
| [BACKLOG.md](vr-port/BACKLOG.md) | Agreed work not yet started |
| [archive/AUDIT_CODE.md](vr-port/archive/AUDIT_CODE.md) | The code audit (2026-11): A/B flags, cvars to promote, debug-only cvars, code paths not taken; what is left to decide |
| [archive/AUDIT_FILES.md](vr-port/archive/AUDIT_FILES.md) | The files audit (2026-11-30): what is left open (branches, the embree dll, duplicates) |
| [archive/CVAR_AUDIT.md](vr-port/archive/CVAR_AUDIT.md) | Every setting checked for being read, ranked for removal (2026-10-06; run `Misc/quakevr/cvar_inventory.py` again) |

## Topic notes (how a system works)

| Document | What it is |
|---|---|
| [archive/GRAPHICS.md](vr-port/archive/GRAPHICS.md) | Why Quake looks flat in VR, and the graphics plan that followed |
| [LIGHTING.md](vr-port/LIGHTING.md) | Real-time shadows and dynamic lights |
| [STEREO.md](vr-port/STEREO.md) | Single-pass stereo (`vr_stereo_single`) |
| [TEMPORAL.md](vr-port/TEMPORAL.md) | Temporal anti-aliasing and upscaling (TAA, DLSS, FSR): scope and design |
| [PARTICLES.md](vr-port/PARTICLES.md) | Particle rendering: review and measurements |
| [PERM_DECALS.md](vr-port/PERM_DECALS.md) | Permanent decals: blood, scorches and chips baked into the map's faces |
| [EXPLOSION_AND_FIRE_EFFECTS.md](vr-port/EXPLOSION_AND_FIRE_EFFECTS.md) | Explosion debris and fire particles |
| [BLOOD_FEEDBACK.md](vr-port/BLOOD_FEEDBACK.md) | Blood feedback: the two archived effects |
| [HULLS.md](vr-port/HULLS.md) | The smaller player hitbox on unmodified maps |
| [IK.md](vr-port/IK.md) | The full-body avatar and its IK |
| [RIGSTUDIO.md](vr-port/RIGSTUDIO.md) | The Rig Studio: the in-game editor for the rigged humanoids' skeletons, weights, poses and animations |
| [ARMOUR_STUDIO.md](vr-port/ARMOUR_STUDIO.md) | Armour Studio: the armour plates tweaked by hand |
| [ANIMATIONS.md](vr-port/ANIMATIONS.md) | Recorded animations for the flat-screen hands |
| [THROWING.md](vr-port/THROWING.md) | Throwing: the algorithm, the release, the research behind it |
| [BLADES.md](vr-port/BLADES.md) | Blades: one drawn shape for every system |
| [POLEWEAPONS.md](vr-port/POLEWEAPONS.md) | Pole weapons: lances, spears, staffs |
| [ATTACHMENTS.md](vr-port/ATTACHMENTS.md) | Weapon attachments: models drawn on a weapon |
| [RELOAD.md](vr-port/RELOAD.md) | Immersive manual reloading: the front pouch, shells, magazines, launchers' rounds |
| [ROPES.md](vr-port/ROPES.md) | Climbable ropes and chains |
| [KNOCKDOWNS.md](vr-port/KNOCKDOWNS.md) | Shove knockdowns: live ragdolls that get up |
| [STRUGGLE.md](vr-port/STRUGGLE.md) | Struggling in the hands: a held, knocked-down humanoid fights back |
| [RAGDOLL_GOALS.md](vr-port/RAGDOLL_GOALS.md) | Goal-driven active ragdoll control (`vr_raggoals`) |
| [RAGFIRE.md](vr-port/RAGFIRE.md) | Armed ragdolls that keep firing |
| [RAGTOOL.md](vr-port/RAGTOOL.md) | The ragdoll tool (`-ragtool`): a flat-screen workbench for the active ragdolls |
| [TOOLGUN.md](vr-port/TOOLGUN.md) | The toolgun: the debug and sandbox tool |
| [BRUSH_TOOL.md](vr-port/BRUSH_TOOL.md) | The toolgun's Brush tool: design and stage 1 |
| [PORTAL_AI.md](vr-port/PORTAL_AI.md) | Enemies seeing and shooting through seamless teleporters |
| [POSITIONAL_DAMAGE_DEBUG.md](vr-port/POSITIONAL_DAMAGE_DEBUG.md) | The animated hit-zone debug view |
| [STEALTH.md](vr-port/STEALTH.md) | Stealth AI (idle, alert, hostile): the rules, cvars, cost and tests |
| [NAVMESH.md](vr-port/NAVMESH.md) | Navmesh pathfinding for walking monsters (Recast/Detour) |
| [DYNAMIC_SPAWNS.md](vr-port/DYNAMIC_SPAWNS.md) | Dynamic map spawns: ideas by map style |
| [MG3.md](vr-port/MG3.md) | Dawn of the Machine (MG3) played natively: inventory, gameplay mapping, the author's decisions |
| [DOOM.md](vr-port/DOOM.md) | Doom on the wrist gadget, and the gadget's touchscreen |
| [MULTI_MENU.md](vr-port/MULTI_MENU.md) | Several VR menus open at once (research) |
| [MP_PLAN.md](vr-port/MP_PLAN.md) | Multiplayer: verified state, architecture, phase plan, test harness (the design that MP_DESIGN described is in the archive) |
| [SOUNDS_OURS.md](vr-port/SOUNDS_OURS.md) | Sounds made or found by us |

## Research, plans and measurement reports

| Document | What it is |
|---|---|
| [archive/PLAN.md](vr-port/archive/PLAN.md) | The port from Quake VR (QuakeSpasm-Spiked) to Ironwail: its principles and decisions |
| [VULKAN_MIGRATION.md](vr-port/VULKAN_MIGRATION.md) | Vulkan migration (living document; no decision, no code) |
| [QUEST_OPTIMISATIONS.md](vr-port/QUEST_OPTIMISATIONS.md) | Standalone Quest: the plan (Part 1) and the ledger of renderer optimisations (Part 2) |
| [PERF_DECISIONS.md](vr-port/PERF_DECISIONS.md) | Performance decisions from the 2026-10-08 profiling run: trade-offs for the author |
| [archive/PICKUP_THINKS.md](vr-port/archive/PICKUP_THINKS.md) | Making idle pickups cheaper (research) |
| [PORTING.md](vr-port/PORTING.md) | Porting the VR module to another engine (vkQuake) |
| [SERVER_THREAD.md](vr-port/SERVER_THREAD.md) | The server tick on a worker thread: design and audit (shelved) |
| [archive/AD_CASTER_CPU_OPTIMIZATION.md](vr-port/archive/AD_CASTER_CPU_OPTIMIZATION.md) | Shadow caster CPU collection (2026-10-14 measurements) |
| [archive/QC_LIQUID_WOUND_CPU_OPTIMIZATION.md](vr-port/archive/QC_LIQUID_WOUND_CPU_OPTIMIZATION.md) | Liquid and wound frame scans: CPU optimization (2026-10-14 measurements) |
| [archive/GUN_HULL_REUSE.md](vr-port/archive/GUN_HULL_REUSE.md) | Gun hull local reuse (2026-10-14 measurements) |
| [archive/VOXEL_OPTIMIZATION.md](vr-port/archive/VOXEL_OPTIMIZATION.md) | Exact cold gun voxelization optimization (2026-10-14 measurements) |
| [archive/MULTI_SCENARIO_PROFILE.md](vr-port/archive/MULTI_SCENARIO_PROFILE.md) | Stacked profiling across gameplay scenarios (2026-10-14 measurements) |
| [archive/AUDIO_REVIEW.md](vr-port/archive/AUDIO_REVIEW.md) | The VR interactions' sound feedback (2026-10-07 review) |

## Round log

[vr-port/ROUND27.md](vr-port/archive/ROUND27.md): round 27, the current round, a running log of every change, newest at the end.
Search it for a cvar's or a feature's name to find why it is the way it is. Rounds 21 to 25 and the finished or
superseded documents are in the archive.

## Archive (`vr-port/archive/`: finished, kept for reference, not updated)

[vr-port/archive/README.md](vr-port/archive/README.md) indexes it: the round logs ROUND21 to ROUND25 (and ROUND21's
older sections), the 1.1 release documents and notes, the 1.1.1 patch notes, the dated reviews and reports, the
finished plans, MP_DESIGN, QC_JIT, the per-feature testing recipes, and `data/` (PBR audit JSONs, Tracy overhead CSVs).

## Removed documents (in git history)

Removed on 2026-10-09 (archive/TECHDEBT_2026-10-09.md, item 9): `PROFILING_2026-10.md`, `HITZONES_AND_PORTAL_REVIEW_2026-10-04.md`
and `inventory/`. Removed on 2026-10-06: the round logs `ROUND6.md` to `ROUND20.md`, the October performance reports,
`TELEPORTER_TORCH_REVIEW`, `TORCH_TWOHAND_CRASH`, `NOTES_FEEDBACK_*`, `MENU_INVENTORY.md`,
`CHECKLIST_ARCHIVE_20261005.txt` and `Misc/quakevr/pvs/`. Removed on 2026-11-30 (cleanup2): 184 one-off test scripts
that only documents named (the doc mentions now give just the test's name); `QUEST_PLAN.md` was merged into
QUEST_OPTIMISATIONS.md. To read a removed file: `git log --diff-filter=D --oneline -- <path>` gives the commit that
removed it, and `git show <commit>^:<path>` prints it.

## Elsewhere in the repository

- [Misc/quakevr/particles/README.md](../Misc/quakevr/particles/README.md): the explosion particle texture's source and how it was made.
- [quakevr/textures_quetoo/README.md](../quakevr/textures_quetoo/README.md): the Quetoo material maps and their authors.
- `Quake/vr/external/*/README.md`: each vendored library's version and licence (Box3D, Steam Audio, Zancle, Tracy v0.14.1 BSD-3).
- [LICENSE.txt](../LICENSE.txt): the GNU GPL v2. QuakeSpasm's own readmes were removed on 2026-10-10 (in git history; credits in
  [CREDITS.md](vr-port/CREDITS.md)).
