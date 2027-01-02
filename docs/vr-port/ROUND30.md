# Round 30: from 2026-12-26, towards 1.2

One section per task, added at the end of this file, at most 15 lines:
`## <name>: <what changed for the player> (agent/<name>, <date>)`, then why, the files, and what was tried and dropped.
No test logs and no worker diaries. A follow-up goes into its task's section. Never rewrite another task's section.

Open work: [BACKLOG.md](BACKLOG.md). Earlier rounds: [archive/](archive/README.md); search them, don't read them through.

## armyaw: ogres and armed ones no longer spin on the spot, a gunner on its back fires its revolver (agent/armyaw, 2026-12-25)
- **Drawn spin** (`r_alias.c` `R_MoveLerpStart`): each lerp began where the last was drawn, never folded back, so a body that
  had turned two laps one way was drawn turning almost a full lap in a think. Kept within half a turn of 0; the same in the
  server's hit model (`vr_hitmodel.cpp`).
- **Turned too far** (`pr_cmds.c` `PF_TurnFrom`, `edict.h`, `sv_move.c`): `ChangeYaw` turns by `yaw_speed` at each call, and
  a blocked chase calls it for each way it tries: 40 to 160 degrees a think, there and back. Now a think turns an ogre or
  an armed humanoid once (`VR_TurnsOnce`), to the last way asked; dogs, fiends and all others as before. Left as it was: the ogre's chainsaw swing (Quake's own random
  turn, up to 45 a think) and the yaw set as a ragdoll gets up (drawn from the ragdoll's pose).
- **Revolver on its back** (`vr_box3d_gunbody.cpp`, `vr_raggoals.cpp`): its barrel lay through its own hips, so each shot was
  refused. While it does, its hand is led up and outboard (`vr_raggoals_gun_clear_up`, `_side`), further the longer it stays
  in them (`_most`; a strong lift at once swung its aim off you, `vr_agrunt_test` 248), then slowly back.
- Measure: `vr_debug_drawn_moves <part of a model's name>` logs turns too ("drawnturn"), drawn and sent. `vr_agcam` films downed ones too.

## reachyou: monsters that stood still on their way to you, and ad_tears' endless path searches (agent/reachyou, 2026-12-25)
- An ogre that dropped onto your head hung there for good: it slides off (`VR_MonsterOffHead`, vr_unstick.cpp).
- A monster at the rim of a crater, with you in it, walks in (`VR_NAV_UnevenStep`, vr_ai_props.cpp). One whose floor was
  blown away falls instead of standing in the air.
- A monster on a stair's step no longer tries to walk through the stair's side (`startPoly`, vr_nav.cpp).
- Dogs take a drop in short steps, and no longer run off a tower's top to their death.
- ad_tears: whether you can be reached is worked out once for a whole crowd, and a path that still fits is kept: searches
  that run out of nodes 1551 -> 423, 1.09 -> 0.39 ms a frame (PC, at the start, all awake). NAVMESH.md 27.
- The baked mesh is unchanged. `vr_nav_sharestats` and the `navstuck|` lines say more.
- `vr_arena_test 36` passes at 3 seeds; `vr_arena_test 41` at 2 of 3: what is left (dogs in a crater beside you, an ogre
  that falls off a tower) is at the end of NAVMESH.md 27.

## bayostab: three failing tests looked into, the game was right (agent/bayostab, 2026-12-25)

Nothing changes for the player: only tests were mended.
- `attach_test.sh`, "the bayonet's stab hurts and sticks" in VR: the grunt stood inside vrtesthall's mantle block
  (x -32..32, y 352..416, 32 high), so the bayonet met the block's face first. The test starts 100 units further back.
- `waterzap_test.sh` case 3, Mjolnir in the mock headset, had three faults: it held the map's first monster instead of the
  knight it spawned; that knight couldn't be hurt (his start's think, which the test holds off, sets `takedamage`); and
  `vr_mock_swing` is a wave round the shoulder that comes too short a way for a blow (`VR_Melee_CameFar`,
  `VR_Melee_WristMoved`). The hand now goes back and is driven forward (`VR_EH_HandTo`). With tracked hands Mjolnir's
  lightning comes from a blow that lands, not from the trigger: by design (`W_Fire_Mjolnir`).
- `mp_attach`'s seldom failure (the online bayonet stab) didn't show in 5 runs; its cause is not known.

Files: `Misc/quakevr/attach_test.sh`, `Quake/game/vr_waterzap_test.cpp`.

## handhold: the hand stays on a crate the other lets go of, and on a gib taken off a blade (agent/handhold, 2026-12-25)
- **Crate**: let go of by one hand, it left the other hand's skin 8 to 13 cm off it. `carry2h::keep` laid it by the controller's
  turn, not by the turn the hand was drawn at. Now by the drawn one (`carry2h::drawnTurn`, one helper with vr_held.cpp).
  Measured (`carry/grip_reach_test.py`, which now judges the hand that keeps it): nearest skin 0.1 cm, but the palm 1.8 cm in and
  fingers up to 1.8 cm off, where 1.5 was asked. Open: a wrist twisted over 40 degrees (BACKLOG.md).
- **Gib on a blade** (`vr_embed_test` 34): the other hand took it from 2 cm further than a loose thing, then snapped 8.3 cm onto
  it. It has to touch it now (`carry2h::reaches`): 4.5 cm, the hold 1.34 units from the hand. `held::surfaceFit` found the hand's
  axes only for a point exactly at a hand; it takes the nearest hand. It still measures the fist by the old hand model's grid
  (5 cm deeper than the drawn fist's spheres along the palm): not changed, as every first pickup goes through it.
  Run 34 without a `setpos` first: its crate half failed five checks from 0 300 25 (why: not looked into).
- **Gibs in both hands**: the game was right, the tests' hands were wrong. A gib lies on the palm by its surface since "gripmodel"
  and is 45 cm wide; the hands were 14 cm apart, inside it. `twohand_regrip_test.sh`, `gib_2h_throw_test.sh`: as far apart as it is.

## wallsound: punches and gun bashes on a wall sound of the wall; no sound lost on a wall's face (agent/wallsound, 2026-12-25)
- **Punch, gun bash on the level**: one short dull hit from the contact (the kick's recordings, 1.12 times higher) and a light knock of
  the wood or metal struck; a gun: a medium one, on stone its own light metal. No slap, axe clink, bullet hit or ricochet.
  `VR_Melee_WallSound` (vr_melee_bash.cpp) from `W_FistMelee` and `W_GunMelee`, `physsound::wallBlow`; it goes out before the dust, whose
  bullet hit it silences as the kick's does. Tunable `vr_melee_wall_volume` 0.9. With `vr_physsound 0`: the old sounds. A carried blade or
  debris, corpses, axes and swords: as before.
- **Sounds on a face**: the network rounds a contact to 1/8 unit, exactly onto the face, and Steam Audio hid it: 1 to 5 dB lost on
  average on the level, 4 to 13 on doors and lifts (which `outOfSolid` didn't know), up to 21 singly. `outOfSolid` (vr_audio.cpp) now keeps
  a place 4 units off the nearest face, on its own side; one up to 3 units deep comes out of that face, no longer through a thin
  wall towards the head. The kick's and the wall jump's own 8 units are gone.
- **Cost**: 0.1 to 0.5 us in the open (as before), 1.5 to 2.4 us on a wall (before: up to 0.6). So a voice keeps its place until it moves, and
  is looked at again ten times a second. Not covered: a rotated door, and the mix thread's stand-in guess, which knows the world alone.
- Tests: `vr_snd_test walls` (new: 6 kinds of senders against 8 units off, thin walls, the time), `kick_sound_test.py --only fist|gun`.

## vrlayers: a VR start that an add-on's OpenXR layer stops is tried again without the layers (agent/vrlayers, 2026-12-25)
- **For the player**: when a runtime was loaded and VR then fails (the instance, `xrGetSystem`, the session, the swapchains, a crash
  caught in one) with implicit API layers on, the game starts the same runtime once more with them off, for that start only. If it works:
  "VR started without the add-on layers ...: one of them stopped it", in the console, `qvr_openxr.txt` and as a message in the game
  (on the wrist gadget by default, like every message). If not, the first try's reason is the one shown.
- **Why**: a beta 15 player's VDXR gave -6 (XR_ERROR_INITIALIZATION_FAILED) at `xrCreateSession`, not as administrator. A layer is
  suspected, not confirmed: their log of a start with this build will show whether it is.
- **Not tried again**: no headset found, no GL context of the game's own, no layer that can be turned off, no runtime there
  (`xrCreateInstance` gives XR_ERROR_RUNTIME_UNAVAILABLE and the runtime hadn't listed its extensions either). Once for each runtime: with Auto, the next runtime starts with its layers on again.
- **Limits**: a layer whose manifest has no `disable_environment` stays on; the log names it. Windows only (the layers are read from
  its registry).
- `vr_xr_api_layers 0` and the known-bad skip did nothing with an `XR_RUNTIME_JSON` set outside the game: they do now.
- `vr_backend_openxr.cpp` (start), `vr_xr_runtime.cpp` (use, layersOn); the test: `xr_runtime_test.sh` part 12.

## flatfix: a second shove throws a staggering enemy farther; rope to rope catches at once (agent/flatfix, 2026-12-25)

- **Shoved again as it staggers**, an enemy goes 1.4 times as far as with one shove (was 1.13) before it falls. The step it was in was sized
  for the first shove's slowing end: its hips ran out over the planted foot and it sagged. `restagger` now sizes that step anew
  (`Stagger::stepAnew`), and the next ones are quicker until the feet have caught up. A single shove is as before. Also in VR.
  `vr_ragactive.cpp/.hpp`; `vr_flat_restagger_test shots` takes pictures of it.
- **Flat screen, rope to rope**: jumping off a swinging rope, you catch the next one you fly into (0.14 s; was 0.79 s and the rope after it).
  The wait of 0.4 s before a new grab holds only for the rope you left. You hang half a unit farther off a rope (`flatRopeGap` 10.5), so that
  no elbow folds past 150 degrees. `vr_climb.cpp`; new scene `flat_rope_row`.
- **Tests that were outdated, the game right**: `flatpose_test.sh` (the eyes and the crouch are at the body's own height since deskcam; the look at
  the near knight went over its head; the visor's moving lines counted as a cut gun; dying knights stood in the next shot's way) and test 9 of
  `flatfg2h_test.sh` (the brick fell before the grab).

## mpbit: the Quest's medium precision is a setting again, and on (agent/mpbit, 2026-12-25)

Nothing changes to the eye or in speed: the Quest had been drawing colours and light at medium precision since 2026-11-23, by
mistake. "Medium Precision Colours" (`vr_gl_mediump`, off by default) and "No Fullbright Read" (`vr_gl_alias_nofb`, on) had
the same bit, so the first did nothing. Each has its own now, and two settings on one bit no longer compile.
Turning it off was the plan; measured on the headset, it is what makes a gib fight 0.2 to 0.6 ms a frame faster, with no
difference at e1m1's start or in the hub and none to see in the pictures. So it stays, now as the default.
Files: `vr_glsafe.cpp`, `vr_api_fs.h`, `iw/gl_shaders_async.c`, `iw/gl_shaders_strings.c`, `vr_tunables.inc`. Numbers:
archive/QUEST_OPTIMISATIONS_LOG.md "Medium precision".

## packpull: an enemy held by its backpack stands its ground (agent/packpull, 2026-12-25)

Hold a standing enemy by its worn backpack and pull gently: it struggles on the spot and stays on its feet. Before, it was lifted off
them within a third of a second. A hard pull (1.5 m/s) still lifts it, after a quarter of a second; the limit of 1500 N is unchanged.
- **Cause**: the pull is how far the pack is from your hand. Grabbed, the enemy ran off and turned round, and its own way counted as
  your pull: 4 units of hand read as 11 to 17 (1741 N the grunt, 2348 the knight, 2624 the enforcer). Now 635 to 884 N.
- **Mend** (`foeStep`, `packGripOn` in `vr_foegrab.cpp`): its own step or turn that would take the pack farther from your hand isn't
  taken, if your hands are stronger than it. An ogre is stronger, and walks on as before. The hold also starts at 0 N: the hand put onto
  the pack's surface began 1.8 units stretched.
- **A lying one** dragged slowly still reads up to 1500 to 4000 N and may be lifted: its weight on the floor, as decided in ROUND23
  ("Lift only"). Not changed.
- `vr_wornpack_test` 3, 13, 33: 12/0 at 3 seeds on e1m1. The throw at their end still flips on vrtesthall: BACKLOG.md. Scene `pack_pull`.

## gunclear: a gunner on the floor keeps its gun out of its own body (agent/gunclear, 2026-12-26)

Lying on its back, side or front, an armed enemy no longer aims through its own thigh, hips or chest: it brings the gun round, and
swivels or rolls its body when its arm alone can't point at you.
- **How** (`vr_ragclear.cpp`, new; `vr_raggoals.cpp`, `vr_ragactive.cpp`): its arm's pose is planned round its body each frame, its body's turn
  too; its gun is solid to its own body meanwhile (`vr_box3d_contacts.cpp`). What others do, and why this: GUN_CLEARANCE.md.
- **Measured** (`vr_agrunt_test 284`, 120 falls, once it aims): over 1 cm in its body 0.3% of the time (was 70%), 3.2 cm at most (11). The
  revolver, nail pistol, both rifles and Thunderbolt stay under 1 cm. The test holds each gun to its own limit: 1 cm, but the
  shotgun 2.0, the super shotgun 3.5, the nailgun 1.6, the launcher 2.8 (the author, 2026-12-26: "Good, put it in"; long guns stay clear and fire less).
- **246** passes at seeds 1 to 4: nailgun first shot 1.1 to 1.5 s (2.3 to 3.5 since armyaw, about 2.0 before it).
  By 248 the revolver, nail pistol and nailgun fire as soon as before armyaw; the shotguns, super nailgun and Thunderbolt 0.2 to 0.4 s later.
- **Worse**: guns over 48 units aim from fewer places than when they went through the body (BACKLOG "Long guns lying down").
- About 0.2 ms a frame for each enemy that lies and aims. Tunables `vr_raggoals_gun_plan*`, `vr_raggoals_gun_solid_weight`; `vr_raggoals_pivot` 2.5.

## zancleup3: Zancle upgraded to upstream master e5abd2cc (agent/zancleup3, 2026-12-26)

No change in play is expected. From `bf6715c4`, with `zancle_vendor.py --update`: three files, no edit of ours needed.
- `ParallelFor`: compiled once, in the library, instead of at each call. We have one call (`vr_jobs.cpp`), so the build gains little.
  A chunk costs 0.5 to 0.9 ns more; ours are few and costly.
- `WindowsHeader.hpp`: changed for MinGW only, nothing for clang-cl.
- Built: Release and Debug, no warning, with the source checks. No test was run (the author's word): `vr_jobs_test` is the one for
  `ParallelFor`. Not built: ThinLTO, the Quest, Linux.

## groundshots: downed gunners aim sooner, pistols fire twice (agent/groundshots, 2026-12-26)
- **Why**: kept wholly out of its own body (gunclear), a downed gunner's gun came round to you later, and its shots went wide. A pistol mostly
  fired once before its owner got up.
- **Overlap allowed**: `vr_agrunt_ragfire_overlap` (1 unit; Debug > Tunables "Ragfire: Own Body Overlap"; 0 as before): its gun may sink that far
  into its own body, never through it (`gunSolid`, vr_box3d_gunbody.cpp; the planner, vr_ragclear.cpp); its shot grazes 3 times as deep.
- **Two pistol shots** in 83% of a revolver grunt's falls (56% before), 88% with a nail pistol: turning 14% faster, pistols firing 15% faster
  while down, their owners down 12% longer (`vr_agrunt_ragfire_pistol`, `_time`). RAGFIRE.md 4j has each one's share.
- **Measured**: `vr_agrunt_test 312`: shots, hits, seconds down and overlap for five guns from 16 places. Hits a fall, before and now: revolver 0.69
  and 1.04, nail pistol 0.95 and 1.39, shotgun 0.69 and 0.67, nailgun 4.12 and 4.39, super shotgun 0.70 and 0.82.
- **Tried**: overlap 1.5 and 2: twice the overlap, no more hits. 3 brings the shotguns' hits back too, but the super shotgun is then in its
  owner's side two thirds of the time.

## launchershove: a gun's holder shoves at once, then gets away and fires; an empty gun clicks (agent/launchershove, 2026-12-26)

- **The shove starts as soon as you are in reach** (0.02 to 0.08 s on average, was 0.5 to 0.6): an armed humanoid no longer
  waits `vr_enemy_shove_delay` (0.5 s; id's own grunts, enforcers and vores do, as before: `vr_agrunt_test 311`), and in reach it turns to
  you twice as fast. By you with no step to take it stands (`VR_AG_Run`).
- **The blow with nothing drawn**: a launcher's holder within 60 units called its melee, whose frames moved its body only, its arms and gun
  still on their aim, and it hurt you. Every kind with a launcher did. A gun's blow is now its shove, drawn (`VR_EnemyShove_Blow`).
- **After a shove that landed** it makes for its gun's distance (`VR_AG_ShoveLanded`, `VR_AG_GetAway`): at 2.2 times its run, turned round if
  far short of it, along the wall out of a corner, backing off as it aims, its gun half raised already. Only you in its reach bring another
  shove; its patience brings the charge if it gets no further for 2.5 s. Tunables `vr_agrunt_away_*`.
- **Followed at a walk for 60 s** (`vr_agrunt_test 309`, launchers, seven kinds), before -> after: shots 0 -> 12 to 19, shoves 25 -> 14 to
  21, charging 36 to 46 s -> 0 to 2.8 s, running on the spot 11 to 14 s -> 0.6 s at most, undrawn blows 39 -> 0.
- **An empty gun clicks** (the player's `gunclick.wav`, from the gun) 0.3 s before it is thrown away: `VR_AG_DryFired`; also one taken empty
  and the gun of a gun and an axe. `vr_agrunt_test 310`.
- `vr_agrunt_test 299` counts a distance its shoves kept you off as kept (it was put down to the room). Files: `vr_armedgrunt.cpp`,
  `vr_enemyshove.cpp`, `vr_armedrepl.cpp`, `vr_launchershove_test.cpp`.

## ammosmear: the chainsaw idles, small smears, a grimy ammo screen (agent/ammosmear, 2026-12-26)

- **An armed ogre's chainsaw idles whenever you are near it.** It was silent after a load, on a map's own ogres you met on your way,
  once you had walked off and come back, and it stayed behind when the ogre came from out of sight. Causes: a loop started out of
  hearing was dropped for good; a silent loop was the first channel any new sound took (`snd_dma.c`); a loop stopped following its
  entity once it was out of sight (`vr_audio.cpp`); a load and a new map never started it again (`VR_Saw_SoundsLive`). All entities'
  loops gain by the first three. Test: `sndloops_test.sh ogre` (new); `vr_snd_loops placecheck` counts loops at their entity.
- **Small pieces leave small smears.** A gib, brain chunk or scrap under 12 units long smears as wide as it is drawn across its way (a brain
  chunk was 5 times too wide); its drops, and the splash where it lands, shrink too. Big gibs, limbs and bodies are as before
  (`vr_bloodflow.cpp` `pieceSmearWidth`, `vr_decals.cpp`). Scene `smear_widths` (`vr_smallgibs_test 30`).
- **The one-use guns' ammo screen is made of blocks**, a font pixel each: the digits with hard edges, the frame matt, in muted browns with
  dirt, rust, scratches and worn edges, the glass a little dusty (`vr_oneusescreen.cpp`). Vertex colours only: no new GL code.

## hallportal: the test hall without buttons, the hub's arch with a glowing edge (agent/hallportal, 2026-12-26)

- **`vrtesthall` has no buttons** (the author: "they mostly get in the way nowadays"): settings, calibration, New Game and VR Hub gone with
  their panels, the stand and the boards that spoke of them; the rest of the hall is as it was, lit again (`make_vrtesthall_map.py`). What they ran:
  `vr_setup_option <key>`, `vr_setup here`, or the menus. `vr_systems_test 17` now runs on `vrstart` (its campaign stones), `flatvronly_test.sh`
  types the command, `mp_maplabels` brings its own setting labels. Scene `flat_vronly_buttons` is gone. A map may still have such buttons.
- **The hub's arch glows** along the edge of its opening, right round the picture: 7 units wide, brightest at the stone, a slow pulse, in the
  grain of the teleporter's texture. Part of the teleport faces' own draw (`GateGlow`, `vr_glsl_surface.h`): no pass or texture of its own, and
  so in every view, the headset's eyes and splitscreen too. With no picture (the Quest, a campaign not entered yet) it lies on the shimmer.
- One colour, `gatepicture::portalViolet`: the edge, the rim of the step and its cover. The lights are the map's (`vrstart_gen.py` VIOLET).
- On the step through, the edge goes in the first quarter of the opening while the rim takes over (`gatetransition::archGlow`): one line.
- `GatePicture` in the frame data has a fourth vector (`glquake.h`, `vr_glsl.h`): the Vulkan port needs it, and `GateGlow`.

## ogrehead: the ogre's whole head looks at you; add-on scenes start again (agent/ogrehead, 2026-12-26)

- **The look**: as the ogre turns its face to you, its jaw, mouth and tusks turn too; before, only the skull's upper half did, for the rest
  followed the chest. Arcane Dimensions' death guard and crossbow knight had the same fault (half the jaw, the helmet's sides): mended.
  Grunt, enforcer, knight and hell knight, drawn at 45 degrees left, right, up and down: whole before, unchanged.
- **How**: the rigs' weights, not the look. The face is the head's whole; the seam round it is fitted (`rig2_necks.py`, `paint` in
  `make_rig2.py`, `ogre_stand.py`). `vr_rig2_check`: ogre 4 passed (was 3), death guard 18 (18), crossbow knight 12 (13: its neck at the limits).
  `vrogre.mdl` is made again with `make_vrgrunt.build`: its stand frames are carried by those weights.
- The hell knight's shoulder, which showed through its plate at 45 degrees: "hknightshoulder" below.
- **The Test button**: `ogre_special` and `ogre_rest` were refused when a game in Arcane Dimensions was already running: the monster was looked up
  as `monster_hogre`, but its function is `ad_monster_hogre`. Any campaign's name counts now (`rules::spawnedByAny`, `vr_scenario.cpp`).
- A test that needs an add-on you don't have says so in plain words. `vr_scenario validate`, with a game running, checks every
  scene's names there too (`SCNLIVE`, in `scenario_check.sh`).

## hknightshoulder: the hell knight's shoulder stays under its plate (agent/hknightshoulder, 2026-12-26)

- **The look**: as a hell knight turned his face to you, the dark shoulder under his armour swung out through the plate; in a strike and a fall too.
  Those vertices followed the head for 15 to 29%. 20 of them give all or most of that share to the chest now; nothing else on him changed.
- **The check that failed with the first try** (that share spread over all their other bones): `vr_rig2_check`'s "joint clavicle_r". With the right
  collarbone raised, forward and twisted to its limits, one edge by the neck (vertices 497, 411) shrank to under 0.30 of its length, the limit.
  With the chest taking the share it is 0.32: passes, no limit changed. 34 passed and 1 failed, as before; the 1 is the random poses
  (37 triangles turned over, now 30).
- **His own poses**, 271 recorded in one run (running, striking, knocked down six times), both rigs on the same ones: fighting, 148 triangles
  turned over, now 120, folds 56, now 29; lying, 75, now 73, folds 21, now 14.
- Files: `rigs/vrhknight.rig2.txt` (by hand: a rebuild would lose its other hand-set values), the same in `rig2_necks.py` and `make_rig2.py`.
- To compare two rigs on the same poses: `vr_rig2_reload` reads a rig from where it was first found, whatever `vr_rigdata_dir` says since;
  a copy of the model under another path takes the other folder's rig.

## stillhand: a grunt held by its pelvis in a still hand no longer falls by itself (agent/stillhand, 2026-12-26)

- **What was seen**: `raggrab_test.py still`, the grunt in a still hand, fell at seeds 7, 8 and 9 (3.4 s, before its shove at 4.0 s).
- **Why**: "The VR test hall without its buttons" (1b82180398) took 21 entities out, so the test's grunt is entity 46, not 67, and is taken
  at another frame of its idle: the hand finds its pelvis, not its spine. No game code had changed for it. Held by the pelvis its torso
  sways to 50 degrees and more, and in 3 takes of 26 (the take at 26 moments, 1/72 s apart) that lean took it over; with the old hall,
  always held by the spine, 0 of 26. The fault is older than the hall's change.
- **Now** (`vr_ragactive.cpp`, `staggerOutcome`): held in its place (not led off it, not beaten) its lean alone doesn't take it over: the
  hand bears it. A pull, a yank, a foot lifted off the floor and a sag still do. The same 3 takes shove at 4.0 to 4.1 s.
- **Open**: the torso's sway itself, held by the pelvis, is as before.

## handgrab: flat screen's H takes things by hand, and living enemies (agent/handgrab, 2026-12-26)

- **By hand** (the author: never "a force-grab"): the hand reaches out, closes on the thing where it lies and brings it to the same hold as before;
  a gun turns in the fingers. No beam, glow, force sound, flight or buzz. The arm leans up to 0.6 m past its length (`vr_flat_grab_reach_lean`).
  The faint green light as a gun is taken is its ammo screen's own (`vr_weapon_screen_light`), not the force grab's.
- **Sides**: the hand on the thing's side takes it; of a body's or a crate's two holds the left hand has the left one. 26 grabs of a rock, a crate
  and a corpse: wrists crossed on the way 27% before, 12% as held; now none. The last ones: a held hand looking for a better place on the
  thing slid past the other one (`vr_view_hands.cpp` reposeOnSurface, headsets untouched).
- **Living enemies**: the spot under the crosshair, up to 1.3 m off. A flat hand's grip is always closed, so H is its press and its release
  (`foegrab::flatReach`, `flatGrip`, `flatLetGo`) and VR's limb grab does the rest. Held, the hand stays where in the view it took hold.
- **His gun**: H aimed at the weapon in his hands takes hold of it (`flatReach`: its drawn hull), VR's tug: step back to tear it loose. Aimed
  just past it, the hand takes the body behind. Tried too: head, neck, leg, backpack, a knight, an ogre, a dog. Not tried: a guest, split-screen.
- "Grab / Pull" is "Grab" everywhere. Test: `handgrab_test.py` (hand, cross, live, still, gun); scenes `flat_grab_hand`, `flat_grab_live`.

## ogreup: a knocked-down ogre gets up without jumping or flipping (agent/ogreup, 2026-12-26)

An ogre that fell on its front or side was thrown up in the air, or went over its own head, as it got up. Now it rolls over on the
floor, then stands up.
- **Cause**, two faults in the roll that comes before the get-up. It turned about the farthest part of the body on that side: for an
  ogre an arm flung out with its weapon, 30 units off, so the turn lifted the whole body. And the get-up's first frame was fitted to
  the body as it lay, before the roll, left and right swapped: up to 90 degrees off, and the body was spun round to reach it.
- **Mend** (`vr_ragactive.cpp` `rollOver`, `rollOverAngle`; `vr_box3d_knockdown.cpp` `rolledOver`): the roll is about the trunk's edge, the
  frame is fitted to where the roll will leave the body, and lying on its side it rolls too. Each fault alone brought bad rises back.
- **Who**: the ogres, the knight and the enforcer (a few of theirs broke the same limits). The grunts' were clean: not changed.
- **Measured**: 36 rises of armed ogres before and after: 6 flips, now none; both feet off the floor up to 1.35 s, 6.3 units over its
  standing height, 57 units/s up; now 0.39 s, 3.8, 41. The 0.39 s is hips lying high, so the test counts from 3/4 of the standing
  height, not 0.6. In it 71 of 72 ogre rises pass, twice, a different one a hair over each time: 4.1 units high (limit 4.0), then
  both feet off for 0.11 s (0.10). Armed ogres end every rise 1.5 to 4 units high, rolled or not: another cause, left. Mean time 2.9 s as before; one that lay on its side and now rolls takes up to 0.8 s longer.
- **Test**: `Misc/quakevr/ragdoll/rise_test.sh` (`ALL=1`: the others' numbers too). Scene `ogre_getup`.
- **Left**: the hell knight's get-up is a jump of its own: its death played backwards, its pelvis at 95 to 103 units/s, no roll in it.

## stillhand2: a held grunt's shot at you is not your yank (agent/stillhand2, 2026-12-26)

- **The grunt** (`raggrab_test.py shovehand`): held, it fires at you; its blast knocks you back, your hand with you, at 1.8 m/s. That read
  as you yanking it: its shove was called off, its time began again, and it often fell. The yank is now the arm's motion against your own
  place, as the firm pull's (`ragdollLimbHeld`). So walking off with one is no yank either. A real yank still is (`shoveyank`).
- **Measured**, the take at 26 moments 1/72 s apart: 8 yanks with the hall's buttons, 6 without: not the hall's doing. Mended: none, 25 shove.
  The other one falls at 4.03 s, 33 degrees over: the knock had dragged it 13 units off its place, and led off its place its lean counts.
- **The ogre** (`ogre`, the 0.7 m pull): not a fault, and it doesn't stay in its stagger. Taken at frame 8 of its idle it is led out over its
  feet, slips out of the hand at 1.7 s leaning 41 degrees (it catches itself under 24, `vr_foegrab_slip_lean`), goes down for 2 s and gets
  up. 7 of 26 moments, all of frame 8; at every other frame seen it catches itself, in the old hall too (which never gave frame 8).
- **The test**: `still`, `ogre` and the grunt's natural hand take it at 3 or 4 moments (`TAKES`). `still`'s seeds 7, 8, 9 were one and the same
  take. The ogre may go over only by that slip, in one take of four at most.
- **Open**: an enforcer in a still hand sinks at the hips, drifts 37 cm out of the hand and goes over, in 3 of 34 moments. As often before
  "stillhand" above. `still` shows it (taken 58 frames on). Forgetting its steps twice as fast (0.3 s) didn't cure it: tried, taken out.

## ogreup2: an ogre propped up on its knees or an arm rolls over cleanly too (agent/ogreup2, 2026-12-26)

Now and then an ogre with the saw and the launcher still went over its head as it got up: 2 bad rises in 64 (saw or drill, 8 seeds).
- **Cause**: it lay propped up, its chest well over its hips, and was rolled about its spine made level: its chest swung round under it,
  its hips and legs went up over its head. In ogreup's own runs too, by luck not there; groundshots' values change nothing here (old
  and new give the same rise: these ogres don't aim).
- **Mend** (`rollOverAxis`, `vr_ragactive.cpp`): the ogres roll about their trunk's line as it lies, followed each frame; the get-up is
  fitted about it too. The same fall now settles on its side, rolls and stands up. Knight and enforcer: as before (`RollOver::Trunk`).
- **Measured**: `rise_test` 18 of 18; with seeds 4 to 8 of saw and drill 111 of 112 rises, one with both feet off 0.11 s (0.10).
- **The test's flip limit** was too loose: this one (0.76 upside down) didn't count, the limit was 0.91. Now 0.35.
  `PRE="tune ..."` runs console commands before each case.

## steamach: Quake's Steam achievements and playtime (agent/steamach, 2026-12-27)

A player's request (issue 94). With Steam's own copy of Quake in use and Steam running, QVR:U counts as playing Quake.
- **Awards** (`game/vr_achieve.h`): all 38 of id's QuakeC, same names, conditions and receivers, on id's own maps only (the campaign's or
  id1's pak0/pak1). id's "campaign" cvar is "not deathmatch" here. Pacifist: any gun's shot counts, no blow or throw does.
- **Steam** (`vr/vr_achievements.cpp`, `steam.c`): decided once, at `vr_startgame`: after the configs, before the VR runtime. `steam_blocked`
  is set from the start and only that check clears it: a run nobody plays, the mock headset, Android, a server or `-nosteamapi` never loads
  Steam's library. Nothing is sent from a test scene or a take's playback. No message box: a console line.
- **SteamAppId**: SteamVR's libraries read it too, so it is put back as it was right after `SteamAPI_Init`. Whether SteamVR also asks Steam
  which app the process is, is not known.
- **Screenshots** stay the game's files: Steam's screenshot interface is no longer taken (it took F12 without answering).
- `vr_achievements` lists the session's (Debug menu); `vr_achievements <folder>` says whether that is Steam's copy.
- **Test**: `achievements_test.sh` (42 conditions, and the refusal). Sending to Steam itself is only tried by a player.

## guestgate: a co-op guest back in the hub no longer crashes (agent/guestgate, 2026-12-27)

A guest whose last frame on the old map showed a teleporter's view crashed on the first frame of the next map.
- **Cause**: the records of the last frame's gate views (`round`, `vr_portals_view.cpp`) name gates by their place in the gates' list. A map
  change empties a guest's list, and the server's new one comes some frames later; the next frame's `R_SetupEye` asks for the shown
  gates (`VR_PortalFrameData`) before its own round is made, so it read the old places in the empty list.
- **Mend**: `forgetViews` (was `forgetRound`) also runs when the client's world goes (a `mem::Reset`, "portal views") and when the server
  sends new gates (`parseScene`, the first page). The other readers of the records (`VR_PortalViewLeaf`, `VR_PortalPVSOrigin`) go by the same.
- **Test**: `mp_test.py guestpanels`.

## runload: dying or loading no longer resets your settings (agent/runload, 2026-12-27)

A player's report (issue 93): "weapon reloading settings resets on death". A death loads the last save, and every load put the run's
Style, Gore, Armed Humanoids and Smarter AI back: all their settings, not only reloading.
- **Now** a save of the run you are playing changes no setting: after a death, by Load, by Continue after the program was restarted. What
  you changed since the save stays too. Another run's save brings its presets back, and what you had changed in that run.
- **How**: each Start draws a number (`vr_run_settings_id`, in the config). A save has it in a new line, `// qvr_settings`, with the preset
  rows that differ from the run's choices. Same number: the settings are left alone. Older saves: as before.
- The Firing Range, the tutorial and a typed `map` keep the number: settings tried there are kept when you load your run.
- Reset All in the middle of a run stays reset after a death. Mutators, seed and skill: as before.
- **Files**: `vr_runsetup.cpp` (`settingsLine`, `readSettingsLine`, `onLoadGame`), `vr_run_choices.cpp` (`chosenValue`), `vr_presets.cpp`
  (`mineValue`), `savedata.h` (more room). Described in MUTATORS.md.
- **Tests**: `Misc/quakevr/runload_test.py`, more checks in `vr_runsetup_test`. Scene `runload`.

## onereload: one reloading setting for the headset and the flat screen (agent/onereload, 2026-12-27)

- **The player**: Reloading is one setting (`vr_reload_mode`); the flat screen's own (`vr_flat_reload`) is gone. The headset shows its modes,
  the flat screen Off / On: any mode but Off reloads there with R, at the hip. On takes the last mode used (`vr_reload_mode_last`, else
  Immersive), so turning it off and on again on the flat screen keeps the headset's mode.
- **A gun's own mode** (Per-Weapon Reload Overrides) counts on the flat screen, as off or on: a gun set to Disabled fires from the reserve
  there, one with a mode of its own has its clip while Reloading is Off (`VRIsWeaponReloadingEnabledForInst`).
- **Readouts**, in VR too: a gun that doesn't reload while others do is sent with a clip size of 0 (`gunReloadOff`, `vr_server.cpp`) and
  drawn loaded: the HUD, the ammo screens and the holsters show it no clip. Before, they showed one it didn't use.
- `reloadModeBest` left out the nail pistol and the revolver: with only one of them set to reload, the clients drew no clips.
- **Old configs** (`configVersion` 235): `vr_flat_reload 0` with the headset's mode at its default becomes Off; a mode the player chose stays.
- **Tests**: `onereload_test.sh` (the config step), `vr_systems_test 58` (`flatown`: a gun's own mode on the flat screen).

## fallbody: a fallen enemy lets you get at its gun (agent/fallbody, 2026-12-27)

The author's VR note: an enemy half lying on the floor still kept them away, so they could not grab its limbs or its gun.
- **Was**: its body faded out of the way by height alone (`vr_ragbody_up`, `_down`). A grunt with a gun settles propped at 0.37 to 0.54 of
  its standing height, leaning 55 to 66 degrees: it stopped you for as long as it lay there.
- **Now**: an enemy whose feet no longer carry it (any state but the stagger) and that leans 55 degrees or more (`vr_ragbody_over`), or has
  sunk to 0.42 of its height (`vr_ragbody_low`), is walked through until it is up again (`bodyDown`, `mostlyDown` in
  `vr_box3d_ragbody.cpp`). No flicker: up again is over 0.75 of its height and under 30 degrees.
- **Kept**: one staggering stops you from the first frame, however low; walking on walks it back; one getting up is walked through.
- **Flat screen and co-op guests**: the same code; a guest is told by the flag there was (`bodyMetFlag`).
- **Test**: `vr_ragbody_near [rounds] [foe]` (Debug > Tests). From going over to standing at its gun hand, 8 rounds a foe, mean (frames shut
  out again): armed grunt 0.85 s, 3 of 8 never (6), now 0.39 s (0); enforcer 0.60, 1 never (19), now 0.35 (0); knight 0.52, now 0.46;
  ogre 1.00 (2), now 0.54 (0); armed ogre 0.85, 1 of 4 never (6), now 0.65 (0); zombie 0.41, now 0.27. Scene `fall_disarm`.

## limbstream: blood pours out of a cut-off limb's own end (agent/limbstream, 2026-12-27)

- **The player**: a limb or head torn, cut or blown off pours a thin stream out of its cut end for 6 s, weaker and weaker, whether it is
  held, waved, thrown or lying. It falls, splashes and marks like the body's, at about half the size. Torn off by bare hands it bursts harder.
- **How**: the body's jet (`vr_stumpjet.cpp`) with a limb as its source. Each client finds the cut end itself, the middle of the model's cap
  as the limb is drawn (`limbEnd`), so it starts on the limb in the hand too. A slow stream's strands stray less (`limbLoose`): with a
  stump's they zigzagged. The server sends only the strength (`EventLimbEnd`, `stumppulse::limbEnd`), so a co-op player sees it.
- **Limits**: 8 limbs at once, a new one ends the oldest (`limbEndsMakeRoom`); about 10 us a frame with 8. None with `vr_gore 0`,
  `vr_gore_streams 0` or `vr_limbs_end_fountain 0`, nor from a statue's or a clean dummy's limb.
- **Tunables**: `vr_limbs_end_stream_time`, `_width`, `_speed`. `vr_limb_streams` (Debug) prints where each starts and which way it goes.
- **Tests**: `Misc/quakevr/foegrab/limbstream_test.py`: on the limb (within 1 unit) and along the way out for an arm, forearm, leg, shin and
  head, held, thrown and lying.

## quithang: a game that hangs at its quit is held up by another one that was killed (agent/quithang, 2026-12-27)

mp_guestpanels' host twice didn't end within 20 s, its log's last line "quit: VR shut down". Nothing changes for the player.
- **What it waits for**: Windows' kernel. When another game that uses the GPU is killed (or crashes) at that moment, our quit stands in
  `vkDestroyDevice` (nvoglv64 -> `NtGdiDdDDIFreeGpuVirtualAddress`) or in `SDL_WaitThread` for pipeline threads that have finished their work
  and can't end (`vk_pipelines_close`). None of our locks or threads is in it. Stacks: minidumps of the stalled game.
- **How often**: no game killed near it: all of 246 quits ended in time. Another killed within 0.25 s of the quit: 8 of 137 stalled for 0.4 to
  5.5 s, and 6 of the killed games took over 6 s to go. The 20 s hang itself didn't come back, so that it is the same wait is a conclusion:
  both times another game had just died (B by its crash, mended in guestgate; a golden.py run, which run.sh's `-QuitOn` kills), and the host
  lived on for some 32 s after its own kill. So a forced exit is no cure.
- **Now**: the log names the renderer's stages one by one ("quit: video: GPU idle, swapchain gone", "pipelines and their threads",
  "images, buffers, memory", "Vulkan device", "window"), and the online tests write a hung game's stacks (`<name>.stacks.txt`, cdb) and how
  long its kill took.
- **Files**: `vk_device.c` (`qvk_shutdown`), `host.c`, `mp_harness.py` (`write_stacks`, `Instance.stop`), `selftest_main.c`.

## livedents: a living armed enemy keeps its dents (agent/livedents, 2026-12-27)

- **The player**: a blow, a cut or a shot dents a living armed ogre, grunt, enforcer or knight, and the dent stays: standing, walking,
  staggering, dead. Before, only a body thrown about as a ragdoll showed dents; back on its feet it was whole again.
- **Why**: a living armed humanoid is drawn with a skinned copy of its model (`#rig2`). The dents knew only the ragdoll's copy (`#rag`), took
  the other for another model, and neither placed a dent on it nor drew the ones it had. Plain monsters (their own `.mdl`) were right.
- **Now** `sourceOf` (`vr_dents.cpp`) asks `render::sourceModel`, which knows both copies; the blood streams' `ownModel`
  (`vr_bloodstream.cpp`) too. The painted blood already stayed (`sameLayout`, `vr_wounds.cpp`). With nobody dented the draw does no more work.
- `vr_gore_dents_info` also counts each body's draws since the last report, with its dents and without.
- **Tests**: `Misc/quakevr/livedents_test.sh` (armed ogre, grunt, knight, a plain ogre). Scene `dents_alive`.

## quithang, part 2: closing the game while its pipelines are still being made (agent/quithang, 2026-12-27)

- **The player**: the window is gone the moment you quit, and the game mostly ends within 2.5 s, also at a first start, with a map loading
  or on a full PC. Before: 3 s more whenever a map was still loading, and up to 48 s on a full PC.
- **Three waits**: (1) the queued-up signon of a local client that had left was tried for 3 s (`Host_ShutdownServer`); (2) each pipeline
  thread's compile, at low priority; (3) Windows' loader lock: an idle-priority thread of NVIDIA's held it and never got to run beside our 16
  compiles, and every thread's end waits for it ("save on quit" 45 s was the save thread's end, the save itself long written).
- **Now**: `VID_QuitBegin` hides the window, no queued pipeline is begun any more and all the game's threads get normal priority. After 2 s
  a compile that still runs isn't waited for: the pipelines' file is written and the process ends there, exit code 0 (`vkDestroyDevice` under
  a compile isn't allowed). From the written config on, all the rest has 5 s (`VR_QuitBound`; the Quest's 2.5 s is the same code now); its
  thread is made at the start, as a new one would wait for that lock too. An error's shutdown has no bound: its dialog comes after.
- **Quit command to the process's end**, shaders new to the driver, median / worst in s: 80 quits before 0.8 to 4.9 / 5.9, after 0.4 to 2.2 /
  2.3. On four busy cores, 40 each: before 1.3 to 42.6 / 48.6, after 0.9 to 2.3 / 16.3 (once: its last thread in Windows' kernel, part 1; next 5.9).
- **Files**: `vk_pipeline.c` (`qvk_pipelines_stop`, `vk_pipelines_finish`), `vk_device.c`, `host.c`, `gl_vidsdl.c`, `vr_startup.cpp`, `vr_platform*`.

## legfeel: tracked legs push with their own shape and trail less (agent/legfeel, 2026-12-27)
- **Shape**: a 9 cm ball ahead of the toes did the pushing. Now each drawn boot, shin and thigh is a body: a hull of 24 corners
  fitted to the body model as it loads (`avatar::drawnLegs`), placed where the leg was drawn (`VrLegs` in the move, protocol 81,
  bounded in `vr_moveguard.cpp`), kinematic on the server (`vr_box3d_legs.cpp`). Within 1 cm of the mesh in every
  build and at every Leg IK Stretch (each part's stretch along its bone is sent apart from its shape); up to 3 cm off in a bent
  knee's fold, where the mesh itself bends.
- Only the boots push while the walk has the legs; what a leg starts inside of is passed through; nothing during a strike.
- **Delay**: a pose comes every 15 ms, is 9 ms old at a frame's end, was smoothed by 35 ms more, and the headset shows the frame
  later still, for which head and hands are predicted and the legs were not. The legs are now turned on to that time by their own
  turning speed (`vr_slimelegs.cpp`, at most `vr_bodytrack_slime_ahead` 0.04 s, calmed as they slow) and Leg Smoothing starts at 0.
  On 34 recorded takes, 30 ms ahead: the ankle 43 mm off unpredicted, 12 mm predicted; it overshoots a kick's end by 9 mm on average.
  The kick detector keeps the raw poses.
- Look: Debug > Physics Shapes (amber). Tests: `vr_slime_shape_test`, `slimelegs_test.py 2 --stretch`.

## legknee: the body's legs bend at the knee (agent/legknee, 2026-12-27)

- **The player**: a bent leg has a knee: thigh and shin stay straight, the kneecap stays full, the back folds. Before, the whole leg curved.
  The same model is the flat-screen body, the other players and (newly made from it) the dead player's doll. Straight legs look as before.
- **Why**: the leg's skin went over from the thigh's bone to the calf's along 39 cm. Now within about 8 cm of the joint, in front a little lower
  than behind (`knee_weights`, `KNEE_*` in `make_vrbody.py`), with more rings there. By ring and angle, so the four builds share their weights.
- **The leg's fit** (`vr_body_leg_fit`) moved the joints apart but stretched only the cloth at the knee; now it stretches thigh and shin
  (`solveLeg`, `vr_avatar_legs.cpp`). The joints' places are as before.
- **Armour**: the knee's leather is pushed out where the bent knee now is, not where its skin lay at rest (`fannedPlace`,
  `vr_agarmor_joint.cpp`; the player's knees only). No trousers through it at 140 degrees.
- **The dolls** (`make_vrdoll.py`) were older than the neck's skirt; same bones and limits.
- **The elbow** has the blend over some 13 cm, a plain half-and-half joint: not changed.
- **Tests**: `Misc/quakevr/vrbody_knee_test.py` (no game). Scene `body_knee`.

## legkicks: tracked legs' strikes are recognised (agent/legkicks, 2026-12-27)

- **The player** (SlimeVR legs): shin sweeps, crouched sweeps and stomps register, one strike each. Stepping or backing off near an enemy no
  longer sweeps. A sweep meets the enemy in front of the foot's arc. A kick lands as high as the foot gets. Power has a scale again.
- **Why they were missed**: a foot was only ready after a rest near its aligned spot, which a fighting stance never is; a sweep had to be
  under 21 cm, real ones pass at 30 to 45; any quick step low and sideways was one. Every real strike was over 4 m/s, so all had full power.
- **Now** (`vr_legstrike.cpp`): any rest near the floor readies the foot; the path tells sweep from kick; near the floor a strike has to be 3 m/s
  faster and the knee opening; a stomp needs a raised knee. Defaults: Sweep Height 0.5 m (0.21), Full Power Speed 8 m/s (4).
- **The hit** (`vr_flatlegsweep_server.cpp`): a tracked sweep only tested the 16 units behind the foot at the moment it struck, often still beside
  the player. It tests the arc now, from 45 degrees behind the foot to 80 ahead, as far out as the foot is.
- **Judge**: `Misc/quakevr/slimelegs_replay.py`, the author's 36 takes in a second (`vr_slime_replay`): 18 right before, 36 now; mirrored, slower,
  faster, 45 and 120 Hz and noise 35 or 36. Calves alone 20 (8 before): they can't see a raised knee. `slimelegs_test.py takes 0|1`: whole game.

## legsamples: tracked legs' strikes no longer depend on the frame rate (agent/legsamples, 2026-12-27)

- **The player** (SlimeVR legs): a kick, sweep or stomp made while the game drops frames registers, as what it was and with its real speed.
- **Why it was missed**: SlimeVR sends a pose each 15 ms, and a frame took only the newest of those that waited. A strike lasts 100 to 200 ms: a
  frame of 100 ms saw one or two poses of it, and after a longer one the detector forgot the foot. A failing test run had 39 poses in one
  frame of 498 ms.
- **Now** (`vr_slimelegs.cpp`, `receive()`, `frame()`, `update()`): every pose that waited goes through the detector, at the time the server
  stamped it with; the detector's clock is the server's too. The first strike of a frame counts. Strikes of over 0.5 s ago, or from a stall of over
  1 s, don't. The socket's buffer holds a few seconds (a full one drops the newest). The drawn legs' turning speed has every pose as well.
- **A foot that stops at once** (`vr_legstrike.cpp`): a strike building up was dropped when the speed halved between two poses; it counts now.
- **Judge**: `slimelegs_replay.py` plays the 36 takes ten times each as a game with few frames reads them. Frames of 11 to 100 ms: 260 of 360
  right before, 360 now; 20 frames a second 357, 360. One pose in three lost: 346, a gap of over 0.1 s in a strike still loses it.
- **Test**: `slimelegs_test.py takes` sends each recorded pose once, at its own time (it repeated the newest with a new stamp); `--slow <ms>`,
  `--rough`. `vr_slime_status` says how many poses a frame found.

## footpress: buttons can be pressed with the feet (agent/footpress, 2026-12-27)

- **The player**: a tracked boot (SlimeVR) that touches a button presses it, on a wall or in the floor, as a hand does. So do a tracked kick,
  sweep or stomp, and the kick key's in VR and on the flat screen. Before, none of them pressed a button.
- **As for hands**: locked, switched off, VR-only and shootable buttons keep their rules; a boot left on a button presses it again
  each time it comes back out. No buzz in the hands. The walk animation's legs press nothing.
- **The touch** (`VR_Buttons_FeetFrame`, `buttons.cpp`): the drawn boot's 24 corners against the button's box (`box3d::bootGap`,
  `vr_box3d_legs.cpp`), so it goes when the boot is seen to reach it. It is part of Foot Contacts.
- **The strike** (`VR_Buttons_FootStrike`, `VR_Buttons_FootSweep`): the foot's path, as far as the first wall or prop. During a tracked strike
  the legs are still sent, marked `VrLegs::striking`: they push nothing (the blow does) but press buttons, without Foot Contacts too.
- A func_button spawned after the map's start is found by hands, props and feet (`vr_buttons_listed`).
- **Test**: `Misc/quakevr/footpress_test.py` (13 games, two at a time). `vr_button_spawn wall|floor|off|shot` puts a button before the player;
  drawn only in a map that has the model itself (vrfiringrange). Scene `leg_button`.

## kickopts: takes of what is no strike, cheaper physical kicks, the kick button rests (agent/kickopts, 2026-12-27)

- **The player** (SlimeVR legs): Physical Kick Stamina (`vr_bodytrack_slime_stamina`, x0.50, the host's in multiplayer): a tracked kick, sweep or
  stomp, hit or miss, costs half of the button's. Disable Kick Button (`vr_bodytrack_slime_no_button`, on): with Physical Kicks on and the legs
  aligned and live, `vr_kick` and the stick flicked up do nothing; they work again when the stream stops. Flat screen and other seats: untouched.
- **Recorder**: a second category, Tracked Feet: No Strike (`foot_no`): Not a Front Kick, Side Kick, Thai / Roundhouse, Shin Sweep, Crouched Sweep,
  Stomp. Nothing may register in such a take. A button of its own on Record Kicks. Files `foot_no_<detail>_...`; `slimelegs_review.py` says what
  one was taken for, `slimelegs_replay.py --cut` keeps it as a take that wants nothing. `foot_pose` and `foot_step` as before.
- **Files**: `trackedStaminaMul` (`vr_flatkick_server.cpp`) in every kick's, sweep's and stomp's cost; `slimelegs::kicking`, asked in
  `flatkick::press`; `vr_motion.cpp`. The low-stamina threshold reads the unscaled costs, as before.
- **Tests**: `slimelegs_test.py 2 --costs` (tracked 3, 3, 4.5, 1.2; button 6, 2.4; refused, then working). Scene `foot_takes`.

## elbowbend: the body's arms bend at the elbow (agent/elbowbend, 2026-12-27)

- **The player**: a bent arm has an elbow: its point stays full on the outside, the crook folds, upper arm and forearm stay straight. Before, it
  was a soft curve that got thin when bent far. Also on the flat-screen body, other players and dead players' dolls. A straight arm is as before.
- **Why**: the skin went over from the upper arm's bone to the forearm's half and half over some 13 cm. Now within 5 cm of the joint, 3.7 cm
  higher at the point than at the joint (`elbow_weights`, `ELBOW_*` in `make_vrbody.py`), with more rings there; shared by the four builds.
- **How full**: the point's depth against the straight arm's, at 90 and 140 degrees: 0.71 and 0.34 before, at least 0.82 and 0.42 now.
- **The hand's roll** starts below the joint as before; none of it above. The elbow bends about both bones' own axis, so its point can't slide.
- **Armour**: the elbow's leather is pushed out where the bent elbow is, as the knee's (`Bridge::corner`, `vr_agarmor_shell.cpp`; players only).
- **Armour's plates**: two neighbours' feet were 0.2 mm apart (`plateFootApart`, gone; enemies' too): a slit onto the skin. The player's forearm
  plates cut through his forearm, up to 13 mm (18 before the new elbow): their corners now go over the skin (`liftOverSkin`), and the arms' plates
  take no turn from the bone past the elbow (`PieceFrame::notOn`).
- **Dolls** made anew: 1610 vertices (1480), the count in `vr_ragdoll_rigs.cpp`.
- **Tests**: `Misc/quakevr/vrbody_elbow_test.py` (no game); `agarmor_skin_test.sh` (skin under the limbs' plates, bent and rolled). Scene `body_elbow`.

## physfive, 1: dead monsters come to rest (agent/physfive, 2026-12-31)

- **The player**: a killed monster's body goes limp once its death is over, and sleeps. Before, many stayed driven for good: they cost time each
  frame and stiffened in the hands.
- **Causes**: feet left planted after a dying stagger; a limb or the head cut off while staggering kept strengths that don't fade; the head cut
  off after a limb kept the balance's or the writhe's; a wall or ledge reaction that stood down left limbs reaching.
- **Also**: on one leg his hips sink less (10, 5, 2 units for grunt, knight, ogre; 17, 20, 3 before), so he keeps his balance longer. A worn
  backpack is no prop of its own. One who lost a leg isn't turned onto his front to crawl: an ogre was thrown his own length by it.
- **To judge**: an ogre who lost a leg may lie propped on an arm until his strength ends some 6 s after the cut, then drop flat (4 of 12).
- **Test**: `ragdoll/rest_test.sh` (suite: `ragdoll_rest_<monster>`): 0 of 164 bodies still driven after 12.5 s; 95 before.

## physfive, 2: a blast throws a monster killed on the run (agent/physfive, 2026-12-31)

- **The player**: killed as it ran at you, a monster hit by a rocket or a point-blank super shotgun is thrown away from the blow, as a standing one
  is. Before, it took one more step and fell about where it was hit, or nearer to you.
- **Measured**, a grunt at 200 units/s, 2 s later: 174 to 188 units back (rocket), 129 to 149 (super shotgun). A plain shotgun blast still lets it
  stumble on.
- **The world's blow** leaves no step either: a knight who falls to his death while running slides on for 48 to 92 units, once 175 (26 to 55
  before). An ogre hardly differs; in lava and water there is little to see.
- **Tests**: `vr_ragdoll_act death_ssg_run`, `death_rocket_run` (Debug > Tests > Ragdoll Behaviours).

## physfive, 3: a closed hand beside a gun on the floor costs next to nothing (agent/physfive, 2026-12-31)

- **The player**: no hitch while a fist is held near a gun, a crate or a box on the floor. What can be grabbed, and from how far, is the same.
- **Why**: to learn whether a fist touches a thing, all 93 balls of the fist were measured against every triangle near it: about 3 ms a call
  beside a shotgun.
- **Now**: `held::fistTouches` asks only "does it touch, within this allowance?" by the drawn mesh's box tree: 6 to 9 us beside the shotgun, 2 to 18
  beside a crowbar, an ammo box or a crate (a busy PC, no benchmark). `fistContact`, which says how far and where, stays for the debug drawing
  and as the test's reference.
- The mesh's winding sign is worked out once, when the mesh is made; the box tree's depth is bounded, so a walk can't lose a part of it.
- **Test**: `fistcontact_test.sh` (`vr_fistcontact_test`): both answers for 60 fists a gun or box, half a minute. With 200 fists, 0 wrong of 34,172;
  each rule broken on purpose was caught. 1,638 calls in play gave the same answer both ways.
- **Known**: `prop_2h_test.sh` doesn't get its off hand onto the prop, before this change too.

## physfive, 4: guns that enemies drop are not cut in the middle of a fight (agent/physfive, 2026-12-31)

- **The player**: the first grunt, knight or ogre to drop its weapon no longer costs a hitch of 5 to 100 ms.
- **Why**: a lying gun's triangles came in another order than the held gun's, so its convex pieces matched neither the session's shapes nor the
  files on disk, and were cut on the main thread as it fell.
- **Now**: one set of pieces a gun model, cut from the gun as a hand holds it, with its box. Lying guns and guns with a changed scale or offset take
  the same pieces, moved into their own box (`gunKey`, `lyingGunKey`, `gunPieces`). A held weapon's collision follows its Scale setting.
- **Prepared ahead**: every weapon model the server precaches, on the pool (`prepareHeldGuns`); no list of monsters' drops any more. Setup's
  preparation run cuts the guns itself (`prepareGuns`): it used `vr_pickup_test 4`, which a release has not.
- **Measured**, 12 kills a map, no files on disk: cuts in play e1m1 4 to 0, e1m2 4 to 0, e2m2 3 to 0. Of 33 weapons 28 keep the same hulls; 5 differ
  by at most 0.14 units, mass the same.
- **Cost**: the first map without files prepares 34 guns; the main thread waited 50 ms for them at that load (5 before).
- **Test**: `gun_drops_test.sh` (`vr_gun_drops_test`): 32 of 37 checks fail on the old code, none now.

## physfive, 5: thrown bodies stop at closed doors (agent/physfive, 2026-12-31)

- **The player**: a body thrown fast at a closed door, a grating or a slab of wall stays on this side. Before, an arm, a leg or more could end up
  behind it, the thinner the door the more often.
- **Why**: Box3D sweeps a fast body against static bodies only, and every brush entity was a kinematic one. Now it is static while it rests,
  kinematic from the tick it moves, static again after 0.25 s (`follow`, `setMoverType`, `vr_box3d_props.cpp`): before Box3D puts to sleep what
  rests on it (0.5 s).
- **Riders**: what touches it wakes in the tick it starts; the change of type is no new touch (`World::stillTouching`: without it a grenade lying
  on a lift bounced as the lift started).
- **Measured**: a dead grunt at 300 to 1200 units/s, slabs 4, 8, 16 thick: parts beyond after 7, 5, 1 of 12 throws before, none now; closed doors
  of e1m1, e1m3, e2m2, e4m1: 16 of 284 before, 0 of 288 now.
- **Still so**: a moving door is not swept. A monster killed right in front of a thin door can become a ragdoll with a part already in it.
- **Test**: `Misc/quakevr/box3d_door_test.sh` (`vr_box3d_door_test`; on another map: at its closed doors without openings).

## physfive, 6: a monster killed by a blast flies limp (agent/physfive, 2026-12-31)

- **The player**: blown up, a monster goes limp in the pose it was hit in and is thrown like that, only its arms and legs flailing. Before, it
  stood up in the air, as if to play its death animation (the author, of the clip of a knight killed on the run). It flies about as far.
- **Why**: a monster stays solid for its first death frames (a knight 2, a fiend 5), and only then became a ragdoll: for some 12 frames of 72 a
  second it flew as the animated model, then its ragdoll began upright, its muscles holding that pose.
- **Now**: its ragdoll is made in the tick the blast kills it (`blastLimp`, `CorpseWatch::hitIn`, `vr_box3d_corpses.cpp`), and never plays the
  death animation. The harder the blast or its throw, the less its muscles hold (`held`, `procBegin`). Thrown well (`Death::limp`), it reaches
  for nothing in the air: no wall, no floor, no wound, no curling up.
- **A limb torn off by the blast** (most direct hits): his death wasn't told of the blast, and he staggered or balanced on one leg in the air.
  Now he flies limp too (`startCutDeath`), and minds his stump once he is down.
- **Arcane Dimensions' monsters** never noted what killed them; an explosion's kill now is (`ad_T_Damage`): your rockets, and its own explosive
  boxes, rockets and grenades. A knight there staggered away from a rocket at 3 m/s; now he is thrown at 14. Their other deaths still don't
  know their blow: not changed.
- **The tests' own rocket deaths** (`vr_ragdoll_act death_rocket`, the debug menu, the Ragdoll Tool) go the same way (`killedByBlast`).
- **The throw**: the kill's push and the blast's no longer add up, the stronger counts (`blastRagdoll`'s `thrown`): 17 m/s, as before, not 25.
- **Only blasts**: 42 other deaths (shots, blows, falls, fire, poison, cuts; a grunt's and a knight's) end where they did, to the last digit.
- **Test**: `ragdoll/blastdeath_test.sh` (suite: `ragdoll_blastdeath`), real rockets, whole bodies, limbs lost, AD's knight and its explosive box: 0 of 10 limp before.

## vkfix: a headset holds less and stops less, four drawing faults (agent/vkfix, 2026-12-31)

- **A headset's start** makes the pipelines that a Standalone preset draws, 675 on a Quest 3 (1,290 before) and 589 on a Quest 2 or Pro (1,217).
  The others (retro look, sun volume, eyes without foveation) are the group `mobile` of `pipelines.txt`, made once a frame needs them.
- **Memory on a tiler**: blocks of 16 MB (64), the frame's own in chunks of 2 (8). The hub under `-vkmobile`: 1,181-1,198 MB of blocks,
  1,349-1,416 before. `vr_vk_memory` also prints the memory in play.
- **No pipeline made in play** for boughs, the grapple's rope, skies whose faces differ in size, glowing skins, menus and the view under water.
  Still made in play: SpaceWarp on a headset, the eyes in different liquids, the retro look without its light.
- **Black-eyes check**: strips copied with the frame, judged a few frames later; it no longer waits for the GPU.
- **Armour shells** are made at the map load again, also for a monster that waits for its trigger (death guard in ad_tears: 8 ms in play before).
- **Light of standing models** follows a blasted wall (`worldtrace::worldKey`, shared with the blob shadows). Test: `modellight_test.sh`.
- **Blob shadows**: one disc for an armoured enemy, as wide as its own model, not its rig's safe box.
- **Beside a see-through teleporter** dense particles choose half size and order by the player's view, not the gate's; shore foam and drops too.
- **The flat visor's letters** change at once with the gadget's font style.
- **`quest_ab.py`**: a file of finished pipelines for each APK; a launch that compiled is made again, not counted. SPEED.md names old figures it changes.
- **Measured on a Quest 3** (`quest_ab.py`, old and new in turns; hub, fight and ad_magna frozen, 3 launches each; a flight through ad_tears, 2 each):
  - The app's whole memory (PSS): 297 to 357 MB less in the frozen scenes, 296 less in ad_tears. The graphics blocks alone (`vr_vk_memory`, one run each):
    hub 887 to 854 MB, e1m1 903 to 802, ad_tears 1,528 to 1,444. Most of the gain is therefore not the blocks'.
  - Frame times: no difference beyond the launches' own spread.
  - The black-eyes check's frame in the hub: 26 to 31 ms of CPU before, 10 to 11 now.
  - ad_tears' longest frame: 61 and 70 ms before (death guard's and knight's armour), 31 and 33 now, with no armour made in play.
  - The hub's armour shells cost its load 50 ms. What ad_tears' own load pays was not logged on the headset.

## deadgame: 14,100 lines of unreachable game code removed (agent/deadgame, 2026-12-31)

- **The player**: nothing changes. The author's decision (questions page, `unreachable-game-code`), archive/REVIEW_NEXT_1222.md item 93.
- **Gone**: 337 functions and 351 frame rows of `Quake/game` that nothing reached (no call, frame, think or touch, map entity, console command,
  engine lookup or save of a release): most of AD's and Copper's own client, player, weapon and impulse code, whose work Quake VR's does; with
  them their declarations, 71 constants and 2 builtin wrappers. Two files went whole: `ad_client_advinfo.cpp`, `cu_w_axe.cpp`.
- **Numbers**: every other function keeps its own (`QCPP_UNUSED (n)` at the 613 gaps in `game_table.cpp`; the digest in `game_gview.py` is new).
- **Kept though nothing here reaches them**: the 73 functions that the original games' own `progs.dat` have too (`knight_bow1`.., `hknight_magica1`..,
  `mummy_paine1`.., `gremlin_nail1`.., `SUB_CalcAngleMoveDone`, `CheckContinueCharge`, ..). A custom map can name any function without parameters
  in a key (`"think" "knight_bow1"`), and not every map is on this machine. A dead-code scan lists them: leave them.
- **Kept, the row `ad_zombiek_jump8`**: `vr_blowline.cpp` finds a blow's line by walking all rows back from the monster's frame, dead ones too:
  without it the zombie knight's leap (jump9, jump10) had another parry line. Before removing a frame row, look at what comes after it. The
  rows before `ad_dog_leap8`, `ad_knight_kneel1` and `cu_demon1_jump11` did go: no blow falls in those frames, only the line that Show Disarm
  Volumes (a debug drawing, off by default) shows there for a moment can differ.
- **Kept on purpose**: `dragon_tail_touch`; `VR_Wrap180`, `VR_Lerp`, `VR_SegmentDistance`; chaos mode's 7 functions (planned); Copper's own versions of
  40 monsters, items and weapons (a typed `cu_` name spawns them).
- **Repeatable traces**: `vr_bench_statetrace` differed from run to run on one exe. With `vr_hull_async 0; vr_nav_async 0; vr_box3d_new_props_ms 100000;
  vr_box3d_threads 0; vr_jobs_parallel 0; vr_wounds_budget 100000; vr_wounds_splash_budget 100000` most runs of a scene give the same trace, tick for
  tick, and so do two builds. Not all: with 40 AD monsters about one run in three goes its own way on one exe too, so compare several runs of
  each. `vr_bench_statehash` can't be compared between builds: it hashes strings by their place in memory.

## physclean, 1: ragdoll sliders for each monster, only the mass stays (agent/physclean, 2026-12-31)

- **The player**: nothing plays differently. Ragdoll Settings' fourteen pages, one a monster, are one, Mass, with a slider for each (developer rows).
- **Gone** (the author: "Yes, keep only the mass"): the start, friction, joint friction, joint stiffness, limits, damping, blast and inherited speed of each
  monster, 112 settings and 120 lines of `monsters.txt`, all -1 (the general value) since they were made. An old config's line is dropped quietly (`VR_RetiredCvar`).
- **Kept**: every general `vr_ragdoll_*` setting, read directly now, and `vr_ragdoll_<class>_mass` (`classMass`, `vr_ragdoll_settings.cpp`; AD's monsters as their nearest).
- **Proof**: 84 deaths with fixed seeds (grunt, knight, ogre, enforcer; shots, falls, fire, cuts, crawls) lie where they did, to the last digit.

## physclean, 2: rigs can no longer share one set of studio poses (agent/physclean, 2026-12-31)

- **The player**: nothing plays, looks or saves differently. Every rig already had its own poses, override tracks and sequences.
- **Gone** (the author: "Remove it"): the `poses_from` line of a rig file and all that served it: the files looked up by another model's
  name, edits passed on to the sharers, the Rig Studio's "poses shared with", `vr_rigdata_share_test`, `make_rig2.py`'s key. No rig had
  the line since AD's crossbow knight got his own files on 3 December. An old rig file with the line still loads: it is skipped.
- **Kept**: `rig2::peek` (the grip base, the monster mods and the reach use it) and `vr_adunshare_test` (the AD knights' keys and grips, another matter).
- **Files**: `vr_rigdata.cpp`, `vr_rig2_files.cpp`, `vr_rigstudio.cpp`, `vr_rigstudio_ui.cpp`, RIGSTUDIO.md.

## physclean, 3a: five physics tests that nothing ran (agent/physclean, 2026-12-31)

- **The player**: nothing changes. The author's decision (the physics review's findings B9-03, B9-11, B9-07).
- **Gone**: `vr_physics_portal_sleep_test`, `vr_physics_gun_shapes_test` (`vr_box3d_portaltest.cpp`), `vr_prop_strike_test`
  (`vr_box3d_striketest.cpp`, with the client view's `strikeHand` hook that only it read), `vr_physics_pyramid`, `vr_physics_forcegrab`.
- **Gone**: six settings of the trigger test `vr_kdtrig_test` that no script, menu or doc set: `_damage`, `_health`, `_yaw`, `_dist`,
  `_face`, `_aware`. It does what it did at their defaults.
- **Kept**: `vr_ragbody_soak` until its night run; the game globals `vr_kdt_test_dist` and `vr_kdt_test_strength`, unused now: without
  them every later global would have another number.

## physclean, 3b: October's tools for comparing the two grunt rigs (agent/physclean, 2026-12-31)

- **The player**: nothing changes. The author's decision (finding C5-06). One row less: Debug > Views > Print the Authored Rig's Drawing.
- **Gone**: `vr_rig2_record` (its hooks in the ragdolls' publishing and the armed ones' drawing, `vr_rig2_check`'s `recorded`),
  `vr_rig2_frames`, `vr_rig2_live_check`, `vr_rig2_parts`, `vr_rig2_draw_info` (its count of drawings), and what only they used:
  `unswapped`, `stretchChain`, `stretchedPlace`, `rig2::skin`'s stretch.
- **Kept**: `vr_rig2_check`, `_info`, `_reload`, `_arms`, `_motion_test`, `_reach`, `vr_rig2anim_check`. The help of Print the Authored Rig's
  Arms named two of the removed commands; it says now what it prints.
- `vr_rig2_check` on e1m1 (the grunt) says the same before and after, line for line: 22 passed, 13 failed.

## physclean, 4: the grappling hook's rope is always the physical one (agent/physclean, 2026-12-31)

- **The player**: two rows less in Movement > Grappling Hook: Physical Rope and Slack Rope Hangs. Both were on by default, and the rope is
  always as it was with them on: round corners, never through a wall, hanging when slack. The author's decision (finding C2-04).
- **Gone**: `vr_grapple_rope_sim`, `vr_grapple_sag` (retired names: an old config's line is ignored) and the code only their 0 reached:
  the straight rope through walls, its drawn curve (`ropePoints`) with its floor traces and six constants, the slack rope drawn straight.
- **Kept**: the straight way back of a hook called back in its flight, and the straight line to a hook still flying: both are today's rope.
- The console's `grapple: rope .. drawn` line (`vr_grapple_debug 2`) has no `sag` any more: only the old curve set it.

## vkclean: what the move to Vulkan left behind (agent/vkclean, 2026-12-31)

- **The player**: nothing changes at the shipped settings. Ultra with retro textures off draws dense particles at half size, as High does. The author's
  decisions (questions page: `vulkan-old-tools`, `vulkan-makefiles`, `vulkan-ultra-particles`), the review's 7.1 to 7.4, 7.6 and 7.9.
- **Tools gone**: everything that compared shaders and pictures with the OpenGL game, with its lists and patches, and `qvr_checks`' `no_opengl`. The checks
  that needed that game hold `-vkmobile` against the PC's path now, or another built tree (`--ref`). constants.glsl's numbers are static asserts in C.
- **Builds gone**: `Makefile`, `Makefile.w64`, `vr.mk`, `build_cross_*.sh`, CMake's MinGW block, the promise of macOS and MinGW. CMake with clang is the build.
- **Switches gone**: `vr_alias_jobs`; 18 bits of `r_perf_off` (the seven that tests set stay, one a line in gl_rmain.c); `vr_debug_lrz_probe`,
  `vr_debug_armour`, `vr_debug_group_draw`, the alias batch bisect. `vr_debug_alias_lrz` stays for a measurement. A headset still keeps the carved
  world's groups out of its depth pre-pass (`R_PlanOpaque`), now without a switch.
- **Baked marks**: one page table of its exact size, freed with the map, instead of a ring of three: 103.7 MB to 23.0 in ad_tears.
- **Particles**: the full-size reverse order and its five `vr_particle_saturate` settings are gone; Ultra's row too. Config version 236 puts a stored
  `vr_particle_halfres 0` back to 1 once, as Ultra's can't be told from one set by hand.

## slimwave0: smaller packages, Linux as a release build, searches without old papers (agent/slimwave0, 2026-12-31)

- **The player**: 77 files (39 MB) that nothing in the game opens are no longer in a package: map sources, recordings, tests' output. The Linux
  packages are release builds now, and have the three taunts only Windows had. Settings carry over from 1.0.1 on: both release texts say so.
- **One list of what stays out**: `Misc/release/not_shipped.txt`, read by the Windows, Linux and shipped-cache packagers.
- **Linux**: `build.sh` sets `QVR_RELEASE` and stops without `.qvr-buildinfo`, which now also holds the commit's date (LINUX.md has the command).
- **A new check, `qvr_checks large_files`**, part of every build: a tracked data file over 2,000 lines, or any text file over 20,000, needs a
  row with its reason in `Misc/quakevr/large_files.txt`; a row whose file has gone or shrunk fails too.
- **Searches** skip the libraries, the map sources and `docs/vr-port/archive/` (three `.ignore` files); name the folder to search it.
- **Documents**: 71 closed papers went to `archive/`, their open points to BACKLOG.md. Seven pages kept their rules and gave their history to
  `archive/<NAME>_LOG.md`; a section that a comment names and the page no longer has is there. 23 guides were corrected against today's code.
- **Tried and dropped**: renaming those section mentions in 195 source files. The page's third line already says where they are.
- The plan and what comes next: SLIMMING_PLAN_2026-12-31.md.

## steady_xr: a headset's frame is ended by the recording thread (agent/steady_xr, 2026-12-31)

- **The player**: a standalone headset has more room before a frame is late; the picture is the same. The review's 2.1. Not measured on a headset yet.
- **Why**: `xrReleaseSwapchainImage` and `xrEndFrame` need the frame's submits, so the main thread waited there until the recording thread had made
  them. On a tiler (the Quest, `-vkmobile`) the recording thread makes both calls now, right after the submit (`qvk_queue_later`, vk_thread.c).
- **The order**: `OpenXrBackend::collectFrame` waits for them and uses their results (a lost session, the stall watch, the timings): first in
  `beginFrame`, `acquireImage`, `haptic` and `stop`. The runtime sees the same calls in the same order, never two at once. Profile zone: "xr end wait".
- **As before**: the PC, `-vknothread`, and a session's traced frames up to its first with the eyes (a crash there names its call).
- **Tests**: `Misc/quakevr/xr_late_end_test.sh` runs the real backend on the fake runtime, which now checks the calls' order (`bad begin`, `bad end`,
  `bad overlap`), counts the frames that another thread ended and can be slow (`FAKEXR_END_MS`).
- `pose_to_submit_ms` of the bench ends when the frame is given to the thread: not to be compared with older numbers of a headset.

## copperkeys: what a Copper map asks of our monsters, items and keys (agent/copperkeys, 2026-12-31)

- **Player**: d1m9's way out opens after its four doors, d1m5's after its last fight, udob6's only once its boss is dead. Dwell's keys can be seen,
  its zombies lie down, its ambushes come in full. Nothing changes in another map.
- **Shub-Niggurath** is Copper's own in a Copper map (`copperOwnedClashes`, vr_rules.cpp): ours ended the game at her first blow and fired no target.
  Chthon stays ours: Copper's `event_lightning` hands him the current (`boss_shocked`), its own pain never killed him (udob6).
- **`target2`..`target4`** of our monsters, items, keys and weapons fire where Copper's `cu_SUB_UseTargets` would, also after a `delay`.
- **Second names**: Copper's `defs.qc` gives eight fields two names (`rand` is `healamount`), and maps use both. The entity parser knows them in a
  Copper map only.
- **Spawners**: `count`, `wait`, `rand`, `netname`, `movedir`, `rmovedir` (`VR_SF_Spawner*`, vr_rules_monsters.cpp). One of several is an entity of its
  own, `vr_spawner`; its next monster waits, made. `killtarget` removes a monster without firing its targets.
- **Items**: `VR_CU_Item*` (vr_copper_bridge.cpp): hidden until triggered, hanging (4; a rune: 16), `wait` and `count`. One that finds no floor is
  dropped again with Copper's box, swept whole (18 of 20 lost ones are back; d1end's two stand in a wall, Copper loses them too).
- **Keys**: `worldtype` 3, 4 and 5 are Dwell's scarab, second episode and crystal, two skins each (`dwellKey`, items.cpp).
- **Tests**: `vr_pickup_test` 33 to 46, `copperkeys_test.sh` (six games side by side, a minute): in the maps themselves, `e1m1` for all the others.

## physbugs, 1: items, blades and boxes in the hands (agent/physbugs, 2027-01-01)

Section 2 of `BOX3D_REVIEW_2026-12-31.md`: every bug below was seen failing in a test on `next`, and the test passes with its fix.

- **Buzzes that never came**: taking a health or ammo box, gripping a gib on a blade, a gib bursting on it and a cut-off head staying on it buzz the
  hand that does it; an item walked over buzzes both. They were sent to the item or the gib, not the player (`weapons.cpp`, `items.cpp`, `vr_skewer.cpp`).
- **Gibs stabbed off a wall** stay on the blade when their time on the wall is over; one stabbed in flight no longer sticks to a wall from the blade.
- **Crate boards** lie about for their full time once let go of, however long they were carried (`vr_crates.cpp`).
- **Arcane Dimensions' hidden health boxes** no longer heal a flat-screen player who walks over them after a load. They become objects once their
  trigger shows them (`items.cpp` MakeItemGrabbable).
- **A box held in both hands** stays with the still hand when the other is yanked away: the box as drawn is asked, not the model's, five times
  bigger (`vr_carry2h.cpp`).
- **A weapon tuned in the running game** sticks and cuts by its new settings at once, attachment offsets too (`vr_axestick.cpp`).
- Test: `physbugs_items_test.sh <tree> [buzz|wallgib|board|hidden|yank|tuned]` (`vr_physbugs_items_test` 1 to 6).

## physbugs, 2: the grappling hook and climbing (agent/physbugs, 2027-01-01)

- **A monster knocked down with the hook in it** gets up again, and the reel brings its lying body (`vr_grapple.cpp`).
- **A hooked quad, pentagram or ring** falls when the hook lets go of it and floats above the floor as it was placed (`vr_grapple.cpp`).
- **The hook's drawn rope** stands still while paused and swings at its own speed in splitscreen: one step for each moment of the game's time
  (`vr_rope.cpp`). A holstered gun's rope comes out of it, not out of another one lying near (`vr_client.cpp`).
- **Standing on a crate with a hand on a ledge** costs no stamina: the ground under the feet may be a prop. Hanging over the crate still tires.
- **A push out of water onto a brush entity's bank** takes the same short push as the world's own (`vr_climb.cpp`).
- **Mantle When (Let Go, Jump)** mantles wherever the automatic mantle does, also flush against a wall: one test for all three, the old copy is gone.
- **A climbing hand** sounds of wood on a wooden crate and on a wooden door's edge: a prop's own material, else the texture's mark before its name
  (`vr_physsound.cpp`). Its line in BACKLOG.md is gone. `vr_climb_debug 1` also prints the entity a hold is on.
- Test: `physbugs_climb_test.sh <tree> [downed pickup rope holster crate bank sound when]`.

## physbugs, 3: bodies and stones (agent/physbugs, 2027-01-01)

- **Bodies meet**: one thrown at another no longer passes through it because of the other's held gun or a stuck blade (`vr_box3d_ragdoll.cpp`).
- **Shoulders**: a monster killed as it lay keeps its arms on its shoulders, as one killed standing does.
- **Falling bodies drawn evenly**: one with something worn showed 30 of 60 frames twice at 144 Hz, none now (`vr_ragdoll.cpp`).
- **A dead shambler's claws**: hands and blades meet them wherever they are drawn, out to 123 units (`vr_modelcollide.cpp`).
- **Two players at a falling enemy**: it gives way after 0.25 s, only to the one walking into it. Both pushing at once still add up (about half the
  time, as before; `vr_box3d_ragbody.cpp`).
- **Sunken limbs** fall asleep whichever part they lie on (`vr_box3d_step.cpp`, `vr_box3d_limb.cpp`).
- **Loose stones come to rest**: a rock's hull has 14 corners, not 24 to 36. 22 of 861 tosses on e2m2, the firing range and ad_sepulcher and 7 of 213
  on e1m3 never slept before, none now. A drawn corner is at most 0.56 units outside the hull (with 12 corners: 0.72; `vr_box3d_mesh.cpp`).
- **Profiler**: "box3d write" is the writes alone, the rest is "box3d callbacks"; older "write" timings don't compare.
- Test: `physbugs_bodies_test.sh <tree>` (`vr_physbugs_bodies_test`), a case for each.

## physbugs, 4: limb models, the knight's frames, tools (agent/physbugs, 2027-01-01)

- **Cut limbs** get the skin edge fill (no dark slivers, `vr_skinedge.cpp`), and one cut at both ends a bloody cap over each cut (`vr_limbmodel.cpp`).
- **The knight's walk, sword blow and two deaths, and Shub's death**, no longer play one frame early: their models name a frame twice, and 54 of
  the knight's 97 rows and 8 of Shub's 66 were one too low. When his sword hurts is unchanged, so his chop is seen 0.1 s earlier against it, as in id's
  game. What follows his numbers moved too: the armed knights' feet and stoop, AD's two armed knights' models and ragdolls.
- **Shub's tables for AD and the third mission pack keep 58 to 65**: those mods' own progs show these. Copper's are the same; its progs weren't at hand.
- **In a release**, Clean Slate, the Ragdoll Tool's respawn and the Death Studio's Play clear living monsters; the studio's Limb Cut, which needs the
  tests, isn't shown there. The Ragdoll Tool no longer lists "Two-Hand Throw (Judo)", which did nothing.
- **Tests**: `monster_frames_check.py` holds every `orig_mon_*.cpp` table against an owned id1's models and progs; `physbugs_tools_test.sh`; the verdict
  check sees each `vr_box3d_*` test; `vr_crush_test` uses limp grunts, and a piece squeezed out of the doors is another try; the directional parry (`vr_agrunt_test 78`) reads the
  knight's chop at 0.65 s, the same two pictures as before.

## monstertotal: the level's monster count without the monsters for co-op only (agent/monstertotal, 2027-01-01)

- **Player**: in single player, Dwell's d1m1 counts 89 monsters to kill (it said 8) and d1m5 120 (it said 0). With Randomized Enemies, monsters
  placed for co-op only no longer turn up in a single-player game (41 in d1m1, 13 in d1m5). Any map with such monsters had this.
- **Why**: a map's monster that removed itself for its co-op flag was taken for a kind Randomized Enemies had swapped in and the map refused, even
  with that off: the count went back to an old one, and its spot was spawned four times more (`ED_LoadFromFile`, pr_edict.c). And some of the
  swapped-in kinds don't ask for the co-op flags, so they stayed.
- **Now**: whether it was swapped is asked before it spawns, and one that isn't in this game is never swapped (`VR_SF_NotInThisGame`,
  vr_spawnflags.cpp, which `VR_SF_SpawnInhibited` and the spawners ask too).
- **Test**: `vr_pickup_test` 44 (`copperkeys_test.sh` spawners), against the maps' own text.

## swapwaits

With Randomized Enemies, a monster that its map keeps hidden until a trigger came at once if it was swapped for one of AD's
kinds: AD's code read the map's spawnflags by AD's bits (Copper waits by 16, the re-release by 4, AD by 64). In Dwell's d1m6
22 of 50 were there from the start, in d1m3 35 of 129, in the re-release's mge1m1 8 of 20, and one that came where another
stood killed it (counted as his kill).

- **The map's flags:** `vr_run_kindflags`, read by `VR_SF_MapFlags`; AD's code gets its own (`VR_SF_ADKindWaits`, asked by
  `ad_monster_start`). Such a one waits as the map's own would have: `waitForTrigger` (Copper's `wait`, `rand`, `netname`,
  pushes, spawners, sparing what stands there) or `MG_MonsterWait`, then starts by `ad_monster_spawn`.
- **Neighbours:** AD's monsters kill what touches them as they start (`ad_nospawndamage`); not in another map's place: d1m1
  has them side by side.
- **Quake VR's own trigger spawns** (spawnflags 16384, 32768, in maps by id's rules) are never swapped: only the spawn
  functions of id's monsters know those flags (Promote Humanoids leaves them too).
- **Test:** `copperkeys_test.sh <agent> waits mgwaits ownwaits` (`vr_pickup_test 45`).
- **mge1m1's 111 monsters and its count of 110, mge2m1's 118 and 113:** the level's count was right, see mgcount.

## mgcount

The re-release's campaigns seemed to have more monsters than their levels count (mge1m1 111 and 110, mge5m2 197 and 159,
map3 183 and 125). **The levels count right; `vr_run_enemies_check` counted too many.** Only the check changed.

- **Bodies a map lays out** (`misc_corpse`) are dead monsters' bodies with a monster's classname and flag, so that they can
  be shot, gibbed and taken. They are no part of the count, and gibbing one is no kill.
- **Crucified zombies** in the re-release's campaigns aren't in the count either, as there; one killed or torn off its
  wall adds one to the monsters and one to the kills. **Ghosts** are never counted.
- **Chthon and a lava man** that wait for a trigger are in the count, and the check missed them (mgend, map2b).
- All 30 campaign maps of mg1 and mg3, at Normal: as many there as counted. In secret1 a soldier the map places in the air falls
  747 units as it starts and dies of the fall, which counts as a kill.
- **Test:** `copperkeys_test.sh <agent> mgbodies mg3bodies` (`vr_pickup_test 46`): every body struck and gibbed, every
  crucified zombie killed, a monster killed and its body gibbed: as many kills as the level counts. `mgwaits` holds the
  re-release's maps to the check too.

## physspeed: the physics review's speed changes with the same results, and loading (agent/physspeed, 2027-01-01)

The review's group A (`BOX3D_REVIEW_2026-12-31.md` 1.6, 1.8 and the contacts row of section 3) and its loading and memory findings. Nine changes,
each in commits of its own. All but the last leave the server's state as it was on every tick of nine scenes (trace against the unchanged build).

Microseconds a tick, before -> all nine (PC, LTO builds run in turn from one folder, 90 ticks a second, each scene 9 times each way, medians). A few
percent of the whole tick is within the noise of these runs; Box3D's own part is steadier.

| Scene | All server physics | Box3D's part |
|---|---|---|
| e1m1, nothing going on | 153 -> 143 (-7%) | 38 -> 31 (-21%) |
| 100 props at rest | 160 -> 156 (-2%; -10% without the last change) | 52 -> 42 (-20%) |
| 8 dead soldiers falling | 771 -> 732 (-5%) | 622 -> 587 (-6%) |
| 8 dead soldiers at rest | 153 -> 138 (-10%) | 51 -> 37 (-27%) |
| 16 soldiers knocked down, falling | 1831 -> 1552 (-15%) | 1504 -> 1242 (-17%) |
| 16 soldiers knocked down, lying | 1427 -> 1315 (-8%) | 1143 -> 1019 (-11%) |
| ad_sepulcher, everybody asleep | 352 -> 313 (-11%, runs far apart) | 122 -> 93 (-24%) |
| ad_sepulcher, everybody awake | 2609 -> 2717 (+4%): no gain to be seen | 902 -> 891 (-1%) |
| ad_swampy, everybody awake | 3347 -> 3305 (-1%): no gain to be seen | 893 -> 831 (-7%) |

Loading: a whole map's load is not measurably shorter (e1m1, vrfiringrange: 6 loads each way, 180 to 380 ms apart among themselves). Its parts are: the
search for rig files 13 to 29 -> 1 ms; the monsters' limbs 235 -> 185 ms on vrfiringrange, 189 -> 146 on ad_sepulcher; the level's mesh, on the
pool, about 250 -> 108 ms on ad_sepulcher.

Memory: the monsters' skins and normal maps 591 -> 444 MB on vrfiringrange, 739 -> 575 on ad_sepulcher, 407 -> 392 on e1m1; the process's graphics
memory 1561 -> 1369 MB and 1809 -> 1681 on the first two, the same on e1m1. The level meshes 66.5 -> 40.7 MB on ad_sepulcher.

- **Gun planner** (`vr_ragclear.cpp`): a pose that can't win any more is dropped before its wrist, gun and shot are worked out.
- **Entity sync** (`vr_box3d_props.cpp`, `vr_entclass.hpp`): whether a prop is a gun is kept with its class name; only monsters that aren't solid are
  asked whether they are a corpse; the slots' bits are kept by kind (`World::slotsActive`, checked by `vr_prop_query_verify 1`); no portal work on a map
  without gates. The prefetch and `sv_perf_off` 32768 are gone.
- **Contacts**: the crush check (`vr_box3d_crush.cpp`) reads only parts a brush that moved this tick touches, or that are being squeezed; scrapes and
  body hits (`vr_box3d_step.cpp`) ask the body's speed first.
- **Hands** (`noteNearHands`, `vr_box3d_hands.cpp`): one query a body instead of two. What a prop is braced against keeps its own smaller box: a
  fast prop is swept against the hand, and the larger one would have let it push past. A carried prop whose player died in this tick is asked for too.
- **Hurting fields** (`vr_hull.cpp`): a monster's step goes through the map's few fields (edict index) instead of everything near it.
- **Rig files** (`vr_rig2.cpp`, `vr_agarmor.cpp`): looked for once, and only for models a ragdoll can be made of.
- **Crates and rocks** (`vr_crates.cpp`, `vr_debris.cpp`): a spot rolls its dice before the traces. The layouts are the same.
- **Cut limbs** (`vr_limbmodel.cpp`): all limb models of a monster draw with one set of textures, `<monster>#limbs`. One end of a limb cut twice now
  shows its own joint's flesh.
- **The level's Box3D mesh is built once** (`vr_box3d_mesh.cpp`, `vr_box3d_carve.cpp`), in chunks only; `vr_box3d_level_chunk` and the one-shape mode are
  gone. **This one is not the same to the last digit**: the same triangles come in another order, so props settle a little differently and a fight goes
  another way. Before anybody wakes, ad_sepulcher has the same entities.

## Foe tactics: the crouch, the blades, the dodges

What monsters do beside walking up to you and attacking: eight new habits, this section's three and the five below. Combat > Foe Tactics
turns each on or off, `vr_foeai` is how often they use them (0: they fight as they used to). How each works: `FOE_TACTICS.md`.

- **The crouch** (`vr_foeai_crouch`): armed humanoids with shells, nails or cells go down on one knee in the open, a smaller target and 30
  percent more accurate. Never ogres. Test 319, scene `foe_crouch`.
- **The blades** (`vr_foeai_lunge`, `_weave`, `_runby`, `_leap`): those with a melee weapon strike on the move. They weave on the way in, lunge
  the last stretch, run past you with a slash, or jump at you with the weapon overhead. Once one has gone off it turns no more: step out of its line.
  Never ogres, no chainsaws. Test 322, scenes `foe_lunge`, `foe_runby`, `foe_leap`, `foe_weave`.
- **The dodges** (`vr_foeai_evade`): they roll off a grenade or run clear of it, and roll or lunge out of a rocket's way. Ogres take one heavy
  step back, only off a blast that would hurt them badly, and not again for 8 seconds. Test 320, scenes `foe_evade`, `foe_evade_ogres`.
- The stance (kneeling, leaning, rolling) is worked out by the engine on the drawn body, so shots meet what you see. Not in use, it costs nothing.

## Fiends climb walls to get to you (foeclimb)

A ledge no longer saves you from fiends (e1m2's last room: its balcony). One with no way to you on foot runs to the wall
under you, leaps on, climbs claw over claw and comes over the edge. You hear it scrape and growl. A shotgun's whole blast,
an explosion or a shove knocks it off: it falls, lies there, gets up and tries again. Stand right at the edge and it hangs
there and strikes at you.

- Combat > Foe Tactics > Fiends Climb Walls (`vr_foeai_climb`); five numbers in Tunables > Combat > Foe Tactics - Climb.
- `Quake/game/vr_foeai_climb.cpp`, one line in `VR_NAV_Step` (`vr_ai_props.cpp`). How it works: FOE_TACTICS.md.
- `vr_agcam_ent` now takes any entity's number, not only an armed humanoid's.
- Test `vr_agrunt_test 323` (e1m2), scenes `foe_climb` and `foe_climb_e1m2`.

## Foe tactics: ogres charge (foecharge)

Armed ogres with a melee weapon (their chainsaw above all) now charge you from 170 to 500 units: a short lean back with the weapon up and a
roar, then straight at you. A hit hurts by its weapon and throws you back and aside; a step aside makes it run past and stand open to you; a
parry or a wall stops it and it reels. Monsters in its way are shoved aside, props fly. Setting: Combat > Foe Tactics > Ogre Charges.

- `vr_foeai_charge.cpp`, its numbers Tunables > Combat > Foe Tactics - Charge; `VR_FA_Level` can look through monsters and props.
- Test 325 `ogrecharge`, scene `foe_charge`, notes in `FOE_TACTICS.md`.

## Foe tactics: cover

Armed humanoids with a gun of shells, nails or cells (never ogres) fight from cover (`vr_foeai_cover`, `vr_foeai_cover_reload`; Combat > Foe Tactics).

- **They go behind something near**: a crate, a pillar, a wall's corner. Down on one knee out of your sight, up over the top or leaning out round the
  edge for a shot or two, down again, then perhaps round the other edge. Part of a group always stays out and keeps at you.
- **You drive them out**: get round it, come close, break or push the crate, drop a grenade beside it (they run off and don't come back while it is
  live). A crate broken in their face can knock the gun from their hands: they get up and go for it.
- **An empty gun is loaded behind cover**, or on one knee where they stand when there is none and you are far enough off.
- Their eyes go out with their lean, so they see you round the edge (`vr_foeai.cpp`, `FollowEyes`).
- `Quake/game/vr_foeai_cover.cpp`, test 321 (`vr_foeai_cover_test.cpp`), scenes `foe_cover`, `foe_cover_pillar`, `foe_cover_reload`; how it searches: FOE_TACTICS.md.

## Foe tactics: a shambler with no way to you breaks a wall

A shambler that hunts you and can't get to you on foot walks to a thin wall between you, roars and smashes it in three or four blows,
each opening more, then comes through. Combat > Foe Tactics, `vr_foeai_breach`; what it never breaks and when it gives up: `FOE_TACTICS.md`.

- `Quake/game/vr_foeai_breach.cpp` (and `_test.cpp`, `vr_agrunt_test 324`), hooks in `orig_mon_shambler.cpp` and `fight.cpp`.
- `vr_hull.cpp`: a monster marked `.vr_fb_hull` moves by a hull made of the map's brushes: the map's own is solid in rooms no big monster
  could reach.
- `vr_nav.cpp`: `followPath` can take shut doors and lifts as walls; `VR_NAV_Follow` (`vr_ai_props.cpp`) is the walking part of `VR_NAV_Step`.
- Debug: `vr_foeai_hunt` sets every idle monster on you; `vr_agcam_ent` takes any monster's number.
- Scenes `foe_breach`, `foe_breach_e3m4`.

## Foe tactics, second round: blades that come round you

- **Three from in front end up round you.** They share the sides of you out and run there on wide curves; none lunges before the others are about there.
- **The lunge is short and quick**: 540 units a second (was 380), driving steps and then the stride, never over 190 units, however you back off.
- **The strike in passing takes either side of you**, forehand or backhand, and shows which only 220 units off; nearer by you, so a small step
  no longer saves you, a real one does.
- **The jump slash** is a little faster; its legs split and kick, its chest winds up and turns into the blow.
- All of them go up and down gentle slopes and over hills; on stairs and steep slopes none begins.
- `vr_foeai_melee.cpp`, the legs in `vr_aglegs.cpp` (`poseStance`) and `vr_agstance.hpp`; test 322 on vrtesthall and vrfoeslopes; scenes `foe_weave`,
  `foe_lunge`, `foe_runby`, `foe_leap`, `foe_slopes`.

## Foe tactics: fiends climb anything steep, and pull themselves over the edge

- **Over the edge is a mantle**: claws on the edge, it hangs, chest up, one hind leg, the other, and it stands. Measured from the ledge as it is there
  (sloping, rounded, broken). In its way, it hangs and strikes, then comes up beside you.
- **It no longer hesitates.** Right under your ledge it lost sight of you and forgot the wall; with your middle past the edge it found no floor to search
  from; under a ledge of about 100 it struck at the air. It starts looking as soon as it has lost the way: on the wall within about 3 s.
- **Rock, steep slopes, steps, overhangs** up to 32 degrees, and balconies with nothing under them (it leaps up to 130).
- **Dust and chips of the wall's own colour** at every claw, more at the leap and the edge (`drillfx::claw`, particle preset 33).
- `vr_foeai_climb.cpp`, numbers Tunables > Combat > Foe Tactics - Climb (five new). Test 323 on e1m2 and the new map `vrfoecliffs`
  (`make_vrfoecliffs_map.py`), scene `foe_climb_cliffs`.

## Foe tactics: cover first, spread out, closer to the corner (agent/foecover2, 2027-01-02)

- **Stuck on one knee**: an armed enemy hurt in its cover went to id's own run and was held there. `ai_run` gives it back at once.
- **Cover first**: it looks the moment it finds you and goes before its first shot; cover behind it, it backs off to it firing.
- **A group** is dealt parts (to cover, at you) and spreads: a spot near a friend's counts as further off.
- **The lean** is a third steeper (16 and 26 degrees, were 12 and 20), no further out than the gun needs, from as far in as it clears.
- **Elites** look for cover while they fire and run there between two bursts; their rate of fire is as it was.
- **Stairs**: it kneels only where both its feet have a floor.
- **On real levels** a good spot a few units off is tried a few units over: 65 percent of the gunmen that fight you for 5 seconds take cover (53 before).
- `vr_foeai_cover.cpp`, `vr_foeai.cpp`, `ai.cpp`, `vr_agstance.hpp`; test 321 has 22 more cases; `vr_agrunt_debug 3` says once a
  second what each is at and how much of it you see. Scenes `foe_cover_back`, `foe_cover_e1m1`, `foe_cover_stairs`.

## Foe tactics, second round: dodges and charges

- **The roll** is a low dive first, hands and shoulder down, then over and up onto the feet; its head stays out of the floor, on slopes too.
- **Elites** notice more grenades and rockets, react sooner, move faster and can dodge again sooner.
- **Ogres charge** after every three or four grenades, over their own craters, through lighter monsters (run aside, unhurt). No shot stops one.
- **Slopes and stairs**: rolls and charges on gentle slopes and hills, not on stairs; the map `vrfoeslopes`.
- `vr_foeai_evade.cpp`, `vr_foeai_charge.cpp`; tests 320 and 325. Scenes `foe_evade_elite`, `foe_charge_elite`, `foe_charge_through`.

## The shambler through a wall, second round

- It no longer hesitates: it strikes a wall within 5 seconds from nearly every place you stand in, corners and walls included. The navmesh took
  you, close to a thin wall, for standing on its other side; and its own box did not fit in your corner, so it looked at no wall at all.
- Walls up to 160 units (64 before), more blows for the thicker. It walks round when that isn't three times as long.
- Where its body cannot go (E1M3's low tunnel) it smashes a hole at its arms' height and gets at you through it.
- Each blow breaks a cracked patch off your side, drops pieces into the room, thuds, crashes and shakes (the view flat, the hands in VR).
- The last hole is uneven, no rectangle any more.
- Found on the way, for every blast: a square of the wall was see-through for one frame as its pieces took over from the map's face (DEFORMATION.md).
- Files: `vr_foeai_breach.cpp`, its test 324 (on `vrdestruct`, `vrfoewalls`, `e3m4`, `e1m3`), `vr_blastcarve`, `vr_aftermath`, `vr_physsound`; the map
  `vrfoewalls` (`Misc/quakevr/climb/make_vrfoewalls_map.py`). More in FOE_TACTICS.md.

## holsterstrap: the holsters' straps lie close (agent/holsterstrap, 2026-12-27)

- **The player**: an empty holster's two straps lie flat on it (before: stiff open loops). With a weapon in a chest holster they are drawn in, so
  none comes out through the arm hanging beside it (before: 1.1 cm out of the upper arm, with every weapon). Other players' holsters too.
- **Nothing moves**: the holsters, the weapons and the zones are where they were. A weapon in a hip holster: the straps as before.
- **How**: `legholster.mdl` has four frames (`make_holster.py --loops`), picked by `sheathFrame` (`vr_view.cpp`): 0 a weapon on the hip, 1 empty,
  2 a gun on the chest (the loops go in at its sides), 3 a melee weapon on the chest (the loops pass in front of its haft; weapons.txt `melee`).
- It was the lower strap that came through, not the upper one. A long gun's own barrel still passes through a hanging arm, as before.
- **Test**: `Misc/quakevr/holsterstrap_test.py` (one undrawn game: weapons 1 to 31, both arm poses, the four builds; `vr_holster_dump`).
  Scene `holster_straps`.

## bfworld: a broken wall no longer makes the rest of the world start over (agent/bfworld, 2027-01-02)

- **The player**: fewer long frames when a wall breaks at 360 frames a second on a flat screen. Nothing looks different.
- **Why**: rain, grass, moss, the openings' visibility and the waits for pool jobs redid far more than the hole changed,
  at each of its steps. They now get the changes' own bounds and a small share of the frame.
- **Numbers**: DEFORMATION.md, "What a hole makes the rest of the world do again".
- **Files**: `vr_worldcells`, `vr_carve_budget.hpp`, `vr_rainmap.cpp`, `vr_grass.cpp`, `vr_geomod_vis.cpp`,
  `vr_brushlight.cpp`, `vr_amb_moss.cpp`, `vr_carvedecor.cpp`, `vr_geomod_index.cpp`, `vr_treeboughs.cpp`.
## Fiends leap down at you (agent/fiendleap, 2027-01-02)

- **The player**: a fiend up on a ledge, a balcony or a rock no longer waits there once you are below: within about a second it comes to the edge,
  crouches and leaps down at you with its own leap, claws first, from up to 320 units. Right under the edge, or out of reach: it hops down and
  comes after you on foot. It lands unhurt, in a crouch. Up and down the same ledge: it follows each time, with a short rest.
- **It stays** where a short stair leads down (it walks), where it would land in lava, slime or a `trigger_hurt`, or with no way on to you, and
  over a ledge higher than it dares. Several fiends leap one after the other, from places of their own.
- **Why**: a monster never steps off a ledge, and a fiend's leap refused a target whose head is under its feet.
- **How**: `vr_foeai_climb_down.cpp` (the place, the arc worked out and traced, the leap). Over railings too. Its claws no longer strike at the air
  from a ledge over you (`CheckDemonMelee`). `vr_foeai_climb_down*`. FOE_TACTICS.md, "Fiends leap down at you".
- **Test** 323's last part (`vr_foeai_climb_down_test.cpp`): e1m2's balcony and `vrfoecliffs`, three bays more. Scene `foe_leap_down`.

## The second review of next (agent/review2, 2027-01-02)

A review of `next` after the foe tactics' second round made 21 claims. Each was checked in the code first.

- **Fixed**: shots at a kneeling, leaning or rolling humanoid on a dedicated server (`stanceOnFrames`); rain, snow and smoke that stood still for
  a second seat's view when a menu held the first (`FramePass::skyStep`); the flat screen's bash with Bash off; a shambler that heard shots while
  it did something else, or looked for a wall with only one of the two kinds of damage to walls on, or chose a piece that can't be carved; the
  mission packs' rockets unseen by those who dodge; a whole group's search for cover in one server frame; a manoeuvre that went on at a dead
  enemy; a strike in passing on the side without room, with the wrong stroke, or after a flinch; an ogre turned from its charge by a friend's
  shot; stepping off a grenade into lava; legs at rest for 0.15 s as a running humanoid got up; the stance on rigs turned by their bones; the
  rolls' measuring pass and the waist's search in every frame; two names nobody used; "Host A Game".
- **Left**: the camera's shake (`punchangle`) never reaches a headset, whose own pose sets each eye's angles. A charge is parried by its body's
  contact, as the saw ogres' blows are. The two debugging aids are in Debug > Tunables already.
- **The review's own edits** (stances left behind, climbing, cover, blades) are in, but for one: a fiend that found no room over an edge let go of
  the wall, and never got up stepped walls or broken edges any more.
- **Tests** 319 (now the head's height too) to 325, each with what changed.
## Broken walls: their edges cost less (agent/bfdecals, 2027-01-02)

- **The player**: fewer slow frames when a wall breaks. The edges look as before. Those of a very large hole, or of many at once, can come a few
  frames after it.
- **How**: the outlines wait in a queue with a fixed share of work a frame; each does less (`RimWays`, `SolidNear`); the bake does four texels at
  once; marks no longer look for their faces again when only the vertex buffer changed.
- **Files**: `vr_decals.cpp`, `vr_simd.hpp`, `vr_ring.hpp`, `vr_aftermath.cpp`. Numbers in DEFORMATION.md, "What a hole's rim costs".
