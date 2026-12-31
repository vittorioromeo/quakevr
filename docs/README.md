# Quake VR documentation

Every document in `docs/`, with one line on what it is for. The [README](../README.md) is the place to start: what
Quake VR is, the short installation and the default controls. New documents go in this index.

**Kinds of document.** *Guides* describe the game as it is now and are kept current. *Topic notes* explain one
system: how it works and why. *Research and plans* say in their opening lines how much of them exists. Finished or
superseded documents, dated reports and each topic's history (`<NAME>_LOG.md`) are in the
[archive](vr-port/archive/README.md). The *round log* ([ROUND30.md](vr-port/ROUND30.md)) records the current feedback
round as it happens; the durable parts belong in a guide or topic note.

## For players and the game's systems from the outside

| Document | What it is |
|---|---|
| [INSTALL.md](INSTALL.md) | Installation in detail: the installer or the zip, OpenXR runtimes, the mission packs and official campaigns, custom maps, HD textures, relit maps, performance, troubleshooting |
| [RELIGHTING.md](RELIGHTING.md) | Relit maps and see-through water: the relight script, and relighting in the game (one map or many, ericw-tools downloaded by the game) |
| [FEATURES.md](FEATURES.md) | Every feature and how to use it |
| [SETTINGS.md](SETTINGS.md) | The menu pages, console variables and config files |
| [RELEASE_NOTES_1.2.md](vr-port/RELEASE_NOTES_1.2.md) | The current beta release notes (what is new, what to try) |
| [PATCH_NOTES_1.2.md](vr-port/PATCH_NOTES_1.2.md) | The 1.2 patch notes (draft): everything since 1.1.0 |
| [MULTIPLAYER.md](vr-port/MULTIPLAYER.md) | Multiplayer for players: hosting, joining, coop and deathmatch, bots, voice chat, known issues |
| [DEDICATED.md](vr-port/DEDICATED.md) | The dedicated server |
| [SEATED.md](vr-port/SEATED.md) | Seated play: Position: Seated, the first row of VR Calibration and Body |
| [FLATPLAY.md](vr-port/FLATPLAY.md) | Flatscreen play (`-flatscreenmode`): the whole game on the desktop screen with no headset |
| [SPLITSCREEN.md](vr-port/SPLITSCREEN.md) | Local splitscreen: its design, what each seat keeps for itself, VR and flat seats together |
| [SLIMEVR.md](vr-port/SLIMEVR.md) | Your own legs from SlimeVR trackers (PCVR, experimental): setting up, kicks, tuning |
| [PCVR_SHOWCASE_1.2.md](vr-port/PCVR_SHOWCASE_1.2.md) | The Spillway: the recording tour of 1.2's features, stop by stop, with [a form to review them](vr-port/Spillway-1.2.0.html) |
| [LAUNCH_FLAGS.md](vr-port/LAUNCH_FLAGS.md) | The command-line flags Quake VR adds to Ironwail's |
| [TEXTURES.md](vr-port/TEXTURES.md) | The HQ texture pack (PNG): contents, credits, licence |
| [MUTATORS.md](vr-port/MUTATORS.md) | Run setup and mutators: what a run is, the options, the presets |
| [GAMEPLAY_PRESET.md](vr-port/GAMEPLAY_PRESET.md) | The gameplay presets: Classic, Light, Unleashed |
| [DISCORD.md](vr-port/DISCORD.md) | Discord Rich Presence: what the profile shows |
| [VOICENOTES.md](vr-port/VOICENOTES.md) | Voice notes: what each recorded note keeps |
| [ARMED_MONSTERS.md](vr-port/ARMED_MONSTERS.md) | Monsters that hold and fire your weapons: how they look, aim and shoot |
| [ARENA_DIRECTOR.md](vr-port/ARENA_DIRECTOR.md) | Survival Arena: the budget director |
| [ARCANE_DIMENSIONS.md](vr-port/ARCANE_DIMENSIONS.md) | Arcane Dimensions (AD): analysis and port status |
| [DWELL.md](vr-port/DWELL.md) | Dwell and Copper: how they are supported natively |
| [QUOTH.md](vr-port/QUOTH.md) | Quoth: its maps under Arcane Dimensions' rules |

## For developers

| Document | What it is |
|---|---|
| [BUILDING.md](BUILDING.md) | Building the engine, its game code and the release package; the tool scripts in `Misc/quakevr/` |
| [README.md](../Installer/README.md) | The Windows installer (C#, WPF): layout, build, `qvr-setup`, tests, package manifests |
| [ARCHITECTURE.md](vr-port/ARCHITECTURE.md) | The map for anyone adding code: subsystems and their files, the QC <-> C++ bridge, a frame's flow, the canonical helpers, where new code goes, the build's checks, tests and benches |
| [ARCHITECTURE_GUARDS.md](vr-port/ARCHITECTURE_GUARDS.md) | What kinds of mistakes the December 2026 review found, and the guards that would stop them |
| [SOURCE_MAP.md](vr-port/SOURCE_MAP.md) | Which file holds what (the biggest Quake/vr files were split by pure moves) |
| [CODE_STYLE.md](vr-port/CODE_STYLE.md) | Conventions of the VR module: state, Zancle instead of the standard library, scratch buffers and caches, settings, no compatibility with older builds |
| [GAME_CPP_IDIOMS.md](vr-port/GAME_CPP_IDIOMS.md) | The game code's C++ style, for turning converted QuakeC into idiomatic C++ |
| [WEAPON_IDENTITY.md](vr-port/WEAPON_IDENTITY.md) | The rule that no weapon turns into another, and what to do when adding one |
| [WEAPON_STATE.md](vr-port/WEAPON_STATE.md) | Where a weapon's state is kept (one record) and the rules for touching it |
| [MENUS.md](vr-port/MENUS.md) | The menus' structure and rules, for adding a page or a row |
| [SOUND_MIX.md](vr-port/SOUND_MIX.md) | The Sound Mixer: adding a sound or a category |
| [ZANCLE.md](vr-port/ZANCLE.md) | Zancle instead of std:: (the mapping) |
| [PLAYTEST.md](vr-port/PLAYTEST.md) | The playtest guide: build and install, controls, voice notes, what to try now, troubleshooting |
| [TESTING.md](vr-port/TESTING.md) | How to test a change quickly: the rules, running one test or a change's tests, writing a test, the mock headset, checklist scenes (the long form and the recipes by feature are in the archive) |
| [MP_REGRESSIONS.md](vr-port/MP_REGRESSIONS.md) | What multiplayer must keep to (the network version, what is sent and how), and the checks that hold it |
| [SAVE_STATE_AUDIT.md](vr-port/SAVE_STATE_AUDIT.md) | Saving and loading: what owns each value, and what to do when adding gameplay state |
| [BENCHMARKS.md](vr-port/BENCHMARKS.md) | The benchmark scenario suite (running it, what a run records, the scenarios) and the in-game profiling tools |
| [TRACY.md](vr-port/TRACY.md) | Profiling with Tracy |
| [BUILD_SPEED.md](vr-port/BUILD_SPEED.md) | How the Windows build works, what keeps it fast, how to measure and debug it |
| [CACHES.md](vr-port/CACHES.md) | The derived-data cache kept on disk |
| [MOTIONS.md](vr-port/MOTIONS.md) | The motion recorder: melee takes, playing them back, the melee evaluation |
| [IRONWAIL_DIFF.md](vr-port/IRONWAIL_DIFF.md) | What the port changes in Ironwail's own files |
| [IRONWAIL_ISOLATION.md](vr-port/IRONWAIL_ISOLATION.md) | How Quake VR's code is kept out of Ironwail's files |
| [MAPPING.md](vr-port/MAPPING.md) | Making maps for Quake VR in TrenchBroom: the game configuration and the entities |
| [MODELS_IN_BLENDER.md](vr-port/MODELS_IN_BLENDER.md) | Editing the body, weapons, gadget, flashlight and other models in Blender |
| [BLENDER_WORKFLOW.md](vr-port/BLENDER_WORKFLOW.md) | Models in Blender: the workflow and the add-on |
| [HANDS_IN_BLENDER.md](vr-port/HANDS_IN_BLENDER.md) | Editing the jointed hand model in Blender |
| [GLOVES.md](vr-port/GLOVES.md) | Editing the gloves |
| [MODEL_METADATA.md](vr-port/MODEL_METADATA.md) | The per-model metadata cache (`vr_modelmetadata.*`) |
| [MDL_DEQUANT.md](vr-port/MDL_DEQUANT.md) | .mdl vertex dequantisation |
| [PBR_PIPELINE.md](vr-port/PBR_PIPELINE.md) | Bump and parallax map generation |
| [OFFICIAL_QC_SOURCE.md](vr-port/OFFICIAL_QC_SOURCE.md) | Where the official expansions' QuakeC comes from |
| [QC_TO_CPP.md](vr-port/QC_TO_CPP.md) | How the QuakeC was converted to C++ (history; section 13 is the current state) |
| [QUAKEC_MIGRATION.md](vr-port/QUAKEC_MIGRATION.md) | The guide: bringing another QuakeC mod in, and QuakeC -> C++ idioms |
| [TRAILER.md](vr-port/TRAILER.md) | Tools for trailer footage: highlight markers, a rough cut, slow motion's sound |
| [RELEASING.md](vr-port/RELEASING.md) | Making and publishing a release: `Misc/release/make_release.ps1`, step by step, and the `latest.json` upload |
| [ANDROID_RELEASE.md](vr-port/ANDROID_RELEASE.md) | The Quest's release APK and its signing key |
| [INSTALLER.md](vr-port/INSTALLER.md) | Installer design, research and the author's decisions; section 13 is the app's phase 1 |
| [LINUX.md](vr-port/LINUX.md) | Linux (native build) |
| [CREDITS.md](vr-port/CREDITS.md) | Everything the port uses or learned from, with licences. Add to it as you go |
| [BACKLOG.md](vr-port/BACKLOG.md) | Agreed work not yet started, and open bugs |

## Topic notes (how a system works)

| Document | What it is |
|---|---|
| [LIGHTING.md](vr-port/LIGHTING.md) | Real-time shadows and dynamic lights |
| [STEREO.md](vr-port/STEREO.md) | Both eyes in the same scene passes (`vr_multiview`), and drawing straight into the headset's image |
| [TEMPORAL.md](vr-port/TEMPORAL.md) | Temporal anti-aliasing and upscaling (TAA, DLSS, FSR): how it works |
| [PERM_DECALS.md](vr-port/PERM_DECALS.md) | Permanent decals: blood, scorches and chips baked into the map's faces |
| [DEFORMATION.md](vr-port/DEFORMATION.md) | The destructible world: how the map's walls are carved |
| [LIQUID_PROPAGATION.md](vr-port/LIQUID_PROPAGATION.md) | How water, slime and lava move through a carved world |
| [EXPLOSION_AND_FIRE_EFFECTS.md](vr-port/EXPLOSION_AND_FIRE_EFFECTS.md) | Explosion debris and fire particles |
| [BLOOD_FEEDBACK.md](vr-port/BLOOD_FEEDBACK.md) | The red vignettes when you are hit or low on health: settings, how they are made and tested |
| [HULLS.md](vr-port/HULLS.md) | The smaller player hitbox on unmodified maps |
| [IK.md](vr-port/IK.md) | The full-body avatar and its IK |
| [RIGSTUDIO.md](vr-port/RIGSTUDIO.md) | The Rig Studio: the in-game editor for the rigged humanoids' skeletons, weights, poses and animations |
| [POSE_PARITY.md](vr-port/POSE_PARITY.md) | The VR Pose Studio against the flat Rig Studio, feature by feature (the build checks the table) |
| [DEATHSTUDIO.md](vr-port/DEATHSTUDIO.md) | The Death Studio: watching and tweaking the active-ragdoll deaths |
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
| [GUN_CLEARANCE.md](vr-port/GUN_CLEARANCE.md) | Keeping a downed gunner's gun out of its own body |
| [RAGTOOL.md](vr-port/RAGTOOL.md) | The ragdoll tool (`-ragtool`): a flat-screen workbench for the active ragdolls |
| [TOOLGUN.md](vr-port/TOOLGUN.md) | The toolgun: the debug and sandbox tool |
| [BRUSH_TOOL.md](vr-port/BRUSH_TOOL.md) | The toolgun's Brush tool: how it works and why |
| [PORTAL_AI.md](vr-port/PORTAL_AI.md) | Enemies seeing and shooting through seamless teleporters |
| [POSITIONAL_DAMAGE_DEBUG.md](vr-port/POSITIONAL_DAMAGE_DEBUG.md) | The animated hit-zone debug view |
| [STEALTH.md](vr-port/STEALTH.md) | Stealth AI (idle, alert, hostile): the rules, cvars, cost and tests |
| [NAVMESH.md](vr-port/NAVMESH.md) | Navmesh pathfinding for walking monsters (Recast/Detour) |
| [DYNAMIC_SPAWNS.md](vr-port/DYNAMIC_SPAWNS.md) | Dynamic map spawns: ideas by map style |
| [MG3.md](vr-port/MG3.md) | Dawn of the Machine (MG3) played natively: inventory, gameplay mapping, the author's decisions |
| [DOOM.md](vr-port/DOOM.md) | Doom on the wrist gadget, and the gadget's touchscreen |
| [MULTI_MENU.md](vr-port/MULTI_MENU.md) | Several VR menus open at once |
| [MP_PLAN.md](vr-port/MP_PLAN.md) | Multiplayer: the test harness, the decisions, what other players see of each player's body, weapons and ragdolls |
| [SOUNDS_OURS.md](vr-port/SOUNDS_OURS.md) | Sounds made or found by us |

## The Vulkan renderer

| Document | What it is |
|---|---|
| [DESIGN.md](vr-port/vulkan/DESIGN.md) | How the renderer is built: its layers, a frame and its passes, shaders and pipelines, memory, the window and OpenXR |
| [DECISIONS.md](vr-port/vulkan/DECISIONS.md) | What the author decided about it (Vulkan alone, the versions it needs) |
| [CAPS.md](vr-port/vulkan/CAPS.md) | What the drivers of the Quest 3, the Quest Pro and a PC can do |
| [PROBES.md](vr-port/vulkan/PROBES.md) | What small programs measured of those drivers: what the design may rely on and must not do |
| [PROBES_QUESTPRO.md](vr-port/vulkan/PROBES_QUESTPRO.md) | The same on the Quest Pro |
| [SPEED.md](vr-port/vulkan/SPEED.md) | Its timings and picture checks on the Quest 3 and the PC, and what was tried |
| [GL_NUMBERS.md](vr-port/vulkan/GL_NUMBERS.md) | OpenGL's timings, to compare with |
| [DUMP_NAMES.md](vr-port/vulkan/DUMP_NAMES.md) | `vr_dump`: the names of the images and buffers, and the bytes it writes |
| [RENDERER_REVIEW_2026-12-31.md](vr-port/vulkan/RENDERER_REVIEW_2026-12-31.md) | Where it can be faster and simpler, and what to do first |
| [RENDERER_AUDIT_2026-12-29.md](vr-port/vulkan/RENDERER_AUDIT_2026-12-29.md) | The audit before that: defects, and where frame time can be won |
| [RENDERER_P2_CHECKS.md](vr-port/vulkan/RENDERER_P2_CHECKS.md) | How to check that the audit's fixes hold |
| [REVIEW.md](vr-port/vulkan/REVIEW.md) | The first review's findings, and what was decided of each |

## Research, plans and measurement reports

| Document | What it is |
|---|---|
| [SLIMMING_PLAN_2026-12-31.md](vr-port/SLIMMING_PLAN_2026-12-31.md) | How to make the project smaller: where its lines are, and the work in waves |
| [AUDIO_REVIEW_2026-12-31.md](vr-port/AUDIO_REVIEW_2026-12-31.md) | Review of the mixer, spatial sound, effects, music and voice: what to mend first |
| [BOX3D_REVIEW_2026-12-31.md](vr-port/BOX3D_REVIEW_2026-12-31.md) | Review of the physics: what to simplify, what to speed up |
| [QUEST_OPTIMISATIONS.md](vr-port/QUEST_OPTIMISATIONS.md) | Standalone Quest: what its build needs installed (Part 1) and the ledger of renderer optimisations, measured on OpenGL ES (Part 2) |
| [PERF_DECISIONS.md](vr-port/PERF_DECISIONS.md) | Performance trade-offs decided from the 2026-10-08 profiling run |
| [PHYSICAL_INTERACTIONS.md](vr-port/PHYSICAL_INTERACTIONS.md) | Discoverable physical interactions: design candidates, none built |
| [OPTIONS_AUDIT.md](vr-port/OPTIONS_AUDIT.md) | What is left of the options audit of 2026-11-30 |
| [PORTING.md](vr-port/PORTING.md) | Porting the VR module to another engine, vkQuake (a 2026-09 record) |

## Round log and archive

[ROUND30.md](vr-port/ROUND30.md) is the current round: every change, newest at the end. To find why something is the way
it is, search it and the finished rounds for the cvar's or the feature's name (most of 1.2 is in
[ROUND28.md](vr-port/archive/ROUND28.md) and [ROUND29.md](vr-port/archive/ROUND29.md)). They are too long to read through.

[vr-port/archive/](vr-port/archive/README.md) keeps what is finished and no longer updated: rounds 21 to 29, the topics'
logs, the Vulkan port's papers, reviews, reports, built plans, old release documents. Searches skip this folder; name it
to search it. Documents removed altogether are in git's history:
`git log --diff-filter=D --oneline -- <path>` gives the commit that removed a file, `git show <commit>^:<path>` prints it.

## Elsewhere in the repository

- [Misc/quakevr/particles/README.md](../Misc/quakevr/particles/README.md): the explosion particle texture's source and how it was made.
- [quakevr/textures_quetoo/README.md](../quakevr/textures_quetoo/README.md): the Quetoo material maps and their authors.
- `Quake/vr/external/*/README.md`: each vendored library's version and licence (Box3D, Steam Audio, Zancle, Tracy v0.14.1 BSD-3).
- [LICENSE.txt](../LICENSE.txt): the GNU GPL v2. QuakeSpasm's own readmes were removed on 2026-10-10 (in git history; credits in
  [CREDITS.md](vr-port/CREDITS.md)).
