# Round 29: from the evening of 2026-12-22, towards 1.2

A per-feature reference: current behaviour only. Round 28 (2026-12-10 to 12-22) is history: `archive/ROUND28.md`; earlier
rounds beside it. Grep them; never read one whole.

Open work and bugs: BACKLOG.md. A picture or sound named `review/...` is in the kit: `qvr-kit/review/`.

## Adding a section

One short section per feature, appended at the end (never rewrite others' sections; the file merges as `union`): a heading
"## <name>: <what it does> (branch agent/<name>, <date>)", then what it does, settings and defaults, tests with their
numbers, open issues. Fold a follow-up into its feature's section instead of adding a new one. Start ROUND30.md when this
file passes about 2,000 lines: the old one goes to `archive/`, its links with it, both indexes (docs/README.md,
archive/README.md) and `.gitattributes`.

## filesalone: every changed file is compiled alone (branch agent/filesalone, 2026-12-22)

The PC builds the game in groups of files, Android most of it one by one, so a missing include or `using` line showed on
Android first (three times on 12-22).

- `python Misc/quakevr/includes/syntax_check.py --changed [--base REF]` compiles, syntax only, each changed game, VR and engine
  file and every file that includes a changed header; `--no-includers` only the changed ones (seconds); `--all` all 1,930 (80 to
  110 s). Exit 1 when one fails.
- The kit's build.sh runs `--changed --no-includers` after a good build (`QVR_ALONE=0` skips it), ship_any.sh the full one.
- Fifteen files failed at first, three of them would have stopped an Android build (`vr_axestick.cpp` in play code). Mended.
- `compile_db.py` writes the `arguments` lists again that seven include tools read. Not seen by it: code under `__ANDROID__` or
  GLES, and the link.

## unsteady: tests that cried wolf (branch agent/unsteady, 2026-12-22)

- **decal_stack_test**: its lighter pixels were the map's idling grunt, that one's shadow and the wrist gadget's screen, never a
  mark. Nothing moves in its pictures now; the live marks and the baked layer are checked apart, with over 64 marks in a cell.
- **agrunt 71**: counted only the old backpack model; the enforcer has its own since 12-02. Balance untouched.
- **agrunt 50 to 59**, "hand only, the forearm": 40 dice against a limit near their mean, 1 to 7 of ten failed in every full run.
  Now 100, and the chance itself is checked against what the damage gives. It found that the grunt's drawn arm rests in one of
  two places (see twoarms).
- Off the flaky list after 18 to 61 passes in a row: arena_11, agrunt 65, 66, 67.
- **mp_test**: every scenario's run has a folder of its own. Suites started in the same second shared one, and one game's quit
  closed another's.

## tidyleft: texts and comments name what is there (branch agent/tidyleft, 2026-12-22)

About 350 places: menu help, console lines and scenario texts give today's page paths and keys; comments and docs no longer name
retired settings, functions and QuakeC files. No code changed. Left for the next time those maps are built: the words baked into
vrtutorial, vrcrush and vrarena.

## twoarms: a grunt's grip after a reset (branch agent/twoarms, 2026-12-22)

- Resetting all settings near an armed grunt (`resetall`, the menu's too) put the Grip Editor's six sliders at 0, and the editor
  took that for an edit: the grunt held its gun 3 units off, and the zero grip was saved. A reset is now told from an edit in
  one place for the three studios (`cvars::slidersReset`). This was BACKLOG's "drawn arm rests in one of two places".
- A config that saved the zero grip is mended once, when it is loaded (configVersion 233, `aggrip::dropZeroed`).
- agrunt 50 to 59 check the forearm's chance more narrowly, so the wrong place fails them.
- Tests: vr_agrunt_grip_sliders_test 6/0 (new), vr_adunshare_test 20/0, vr_agrunt_grip_handframe_test 37/0: all three are in the
  baseline suite now. agrunt 74 is off the flaky list.

## lateshots: launchers no longer dig up the test's floor (branch agent/lateshots, 2026-12-22)

The late first shots in agrunt 1, 12 and 248 were craters: the launchers tested first dug a pit round you, and the guns after
them had no line of fire. These tests run with `vr_geomod_explosions 0` now. In the game nothing changed: beside such a pit the
grunts find a line and hit you within about 5 seconds, at all four seeds tried.

## leftovers: broken and dead leftovers (branch agent/leftovers, 2026-12-22)

- `vr_run_armed_check` works again: its game functions had been taken out because only a name built at run time used them. A new
  build check, `game_names`, finds such names: every game function and field looked up by name has to exist.
- Gone: the three QuakeC importers (`ad_import.py`, `copper_import.py`, `qc_import.py`; in the history at bbc88b192), 16-bit
  programs, compatibility mode's server half and `vr_compat_muzzle`. A mod's own progs.dat is refused as before.
- Eight scripts that still read QC/ read the C++ now. ragdoll_ragtest's "grab" asks for the death animation (43/0).
- agrunt 67's running foe comes again, up to three times, if it was on you before your hand closed.

## memory: big maps hold less (branches agent/memcpu, memgpu, packedsave and soundmem, 2026-12-22)

ad_tears, the largest map, came near the point where Android closes the game. Same pictures, same collisions, same light; no
new settings.

| what | before | now |
|---|---|---|
| the light grid for models (4 x 4 x 4 blocks; empty ones share one) | 160 MB | 97 MB |
| the monsters' hull trees (packed) | 167 to 185 MB | 139 MB |
| hulls kept for the map just left | 241 MB | 187 MB |
| the save buffer (made at a map's first save, given back at its end) | up to 115 MB for good | 0 until a save, then 4.2 MB (PC) |
| the loaded sounds (PC, Quest preset) | 148 MB | 28 MB |
| the program pack (only its index in memory) | the whole file, 18 to 67 MB | under 1 MB |
| Box3D's copy of the map's triangles | 34 MB | 0 |
| the dynamic lightmap's zeros (freed once uploaded) | 45 MB | 0 |
| decoded pictures nobody asks for twice | 186 MB | 99 MB |
| the order-independent pair (only with `r_oit`) | 78 MB (computed) | 0 |
| the window's render targets while the headset shows the game (Android) | 139 MB (computed) | 16 x 16 pixels |

On the headset (Quest 3, the same scenes, MB):

| step | before | now |
|---|---|---|
| ad_tears, calm | 3853 | 3612 |
| ad_tears, 680 monsters awake | 3869 | 3655 |
| the same, after a save | 3991 | 3715 |
| ad_e1m1 after it | 3095 | 2699 |
| back in ad_tears | 3964 | 3596 |
| the hub, fresh | 2362 | 2090 |

One run each, the whole process (`dumpsys meminfo`, swapped pages counted). The graphics driver had backed little of the targets
that are gone: graphics memory fell by 58 to 117 MB in the maps and by nothing in a settled hub.

- A save's snapshot keeps only the blocks of its edicts that are in use; the .sav is the same byte for byte. `pr_savedata_check`
  compares a snapshot with the live game.
- Sounds are kept as their files have them: no copy at the mix's rate. The recorded mixes are the same sample for sample. Price: 14.5 ms
  more processor time a second of sound with 32 moving voices on the PC, not measured on the Quest yet.
- The headset's figures above are from before these two.
- The window's targets come back at the first frame that shows a window (headset off, `vr_android_window 1`).
- Known cost: a settings change that uploads every skin again (`gl_fullbrights`, some presets) takes 0.35 to 0.4 s more on the
  PC: their decoded pictures are read again.
- `vr_memstats` lists the 12 largest sets, what is in no set, and on Android the process's own figures. `diskcache::readPieces`
  reads a framed file in pieces, its hash taken as it goes.
- Tests: vr_program_cache_test 27/0, vr_model_light_grid_test 25/0, stereo_targets 12/0, stereo_single_es 16/0, dlmapviews 8/0;
  the hull trees' and the light grid's hashes are the old build's.

## kicksound: a kick on a wall sounds of the wall (branch agent/kicksound, 2026-12-23)

- A kick on a wall, door or button is the wall jump's impact on its material alone (`physsound::wallKick`), sent 8 units off the
  face. Before, a body's slap cut off a whoosh and a fist, with a bullet's hit from the dust over them.
- The dust's bullet hit is silent beside a foot's impact (`impacts::soundedAt`, within 64 units and 0.12 s). No whoosh when the
  foot meets something. With Physics Sounds at 0 it is a fist's hit.
- Kicks, wall jumps and stomps go by the texture's destruction mark first: a door marked as wood sounds of wood.
- Tests: kick_sound_test.py 24/0 (the old build 5/6), vr_flat_kick_hit_test 32/0, mp bodysync 31/0. Scene `kick_walls`.

## smallreplies: demos, own volumes, the dying grab, the near rocks (branch agent/smallreplies, 2026-12-23)

- **Demos** run only the short list of console commands a joined server may. The rest is left out, each named once a playback,
  and what a demo changed is put back at its end. vr_servertext_test 35/0.
- **Six fight sounds** (headshot, counter, bash and parry, burning nails, being disarmed, the arena's countdown) are heard at each player's own
  setting: the server sends them at the default loudness, marked by an attenuation 1/64 off, and `vr_ownvolume.cpp` applies the
  setting. No format change. Split screen goes by seat 1's settings; an older host's or demo's sounds are played as sent. A guest
  older than this hears them at the default loudness. The flare stays the host's. vr_ownvolume_test 11/0, vr_seat_test 101/0.
- **A dying monster's grab** counts its 1.2 s from when his legs give way: with a neighbour behind him 13 -> 18 of 32 deaths.
  Debug > Tests > Ragdoll Behaviours > Grab Another After Reeling. Scene `raggrab_dying`.
- **Force Grab Practice**: the near table is 7 m from its panel, was 9. Scene `tutorial_forcegrab`.

## texscreens: computer screens marked in Texture Tweaks (branch agent/texscreens, 2026-12-23)

- Texture Tweaks > Destruction > Paint Lamps and Screens has a fourth tool, Screens: rectangles with a corner cut, several to a
  texture, for any picture of the name or this one only. First Guess finds the glass by itself (about 6 in 10, measured on the
  Python prototype); Looks Right confirms a guess. Also `vr_texstudio screens <texture>`.
- `quakevr/data/screens.txt` is the one source; a line may say `guess`. A screen wins over a lamp under it. Reset Destruction takes the
  screens away too. Online, each machine goes by its own file.
- Tests: `vr_texstudio test screens` 92/0, then `vr_shootlights_test screens_shot` 7/0. Scene `screens_texstudio`.

## ogrearmed: the ogre as an armed humanoid (branches agent/ogrearmed and ogrearmed2, 2026-12-23)

- Row 6 of the armed table. Off for maps (`vr_agogre 0`; Gameplay > Enemies > Armed Ogres): regular ogres stay id's, tick for
  tick. The Toolgun (Spawn > Monsters > Armed Humanoid, Kind Ogre) and the studios offer it anyway.
- The saw or the drill in one hand (`qvr::onesaw`: stances and three strokes as keyframes for the IK arms, the legs stepping
  in), any weapon in the other. With no weapon picked it brings its own chainsaw and launcher. How it is made: ARMED_MONSTERS.md,
  "The ogre".
- vr_rigstudio tunes it like the other kinds: Saw Thrust, Saw Swing and Saw Smash have poses and keys of their own.
- For every kind: a long gun hanging in one hand keeps its muzzle off the floor (`onesaw::hanging`).
- A placed one survives a save and load, not a level change (no placed monster does).
- Tests: `vr_agrunt_test_kind 6` runs the armed tests on it (1 17/0, 47 110/0, 203 81/0); 20, 31, 36, 39, 65, 92 and 238 place things for a
  grunt's size and fail on it. mp toolsync 31/0. Scenes `ogre_armed`, `_axe`, `_calm`, `_drill`, `_fists`, `_toolgun`, `_studio`.

## fightstalls: no more seconds of waiting in a fight (branch agent/fightstalls, 2026-12-23)

- Monsters' paths: a navmesh job late for its frame is waited for only in a repeatable game (seeded or fixed frames,
  `srvrandom::repeatable`). A normal game goes on with the mesh it has and takes the new one when it is done.
- A brush model that turns solid in play (ad_tears' `falsegod_rage` wall) gets its collision tree on the thread pool; until then
  boxes are swept through its own brushes. A guest's map gets its tree the same way.
- PC with one pool thread, longest server part of a frame in ad_tears: 6056 and 9393 ms in play, now 61; 1841 to 3108 in the
  fight, now 486. Not measured on the headset yet: `vr_nav_info` ("deadlines waited for" 0) and `vr_hull_stats` (runtime_builds 0).
- Tests: `vr_hull_preloadtest`'s "first met in play" lines pass; geomodnav 6/0, geomodents 7/0, lowceil 16/0.

## clscenes1: playtest checklist (branch agent/clscenes1, 2026-12-23)

The 155 checks use 121 scenes, including six checks for armed ogres. See archive/CHECKLIST_DROPPED_1222.md for removals.
The scene runner advances after 216 consecutive frames of a stopped game clock so a menu cannot stall a batch.
Checklist validation passed 886 checks, the menu 47, Pose Studio pages 30 and motion 11. Dwell was absent on the test PC.

## quest2black: shader limits and black screens (branch agent/quest2black, 2026-12-23)

On chips with four storage blocks per shader stage, buffer textures carry the extra arrays. On Quest the first
uncovered image can confirm a picture even in a dark room. Repeated black frames count only in a scene expected
to be lit. The renderer then tries plain images without foveation and finally rebuilds the full shaders.
It remembers the result in crash/eye_way.txt for that chip, driver and app version. See vr_eyecheck and the GL
pass names in the log. glchip_test.sh passed 12 checks on PC with simulated limits. The reported Quest 2 failure
still needs the player's log and headset verification.

## December 23 replies and reviews

- The Quest 2 beta 14 logs show a focused session, 42 loading panel frames and a completed hub load. The ten
  traced frames are all panel quads. The Adreno 650 reports 12 vertex and 12 fragment storage blocks. No shader
  link error is logged. The next build logs the first eye projection accepted by OpenXR alongside the eye checks.
- Options > Graphics Presets offers Standalone (Quest 3 at 72 Hz), Quest 3 at 90 Hz and Quest 2 at 72 Hz on PC
  and headsets. My Settings restores the previous values. A wall jump emits its impact eight units off the wall.
- Explosion carving starts classification after the hulls load. It overlaps navigation setup and joins before play.
  The loading time includes any remaining wait. The existing first-use path handles settings changed in play.
- Permanent monster placement and spawn markers are covered in TOOLGUN.md. The permanent test includes a grunt.
- Tear Limbs Off defaults to off (vr_foegrab_rip 0). The three limbrip scenes enable it for testing. A held limb
  uses the hand surface fit. Beyond arm reach the wrist stays attached and the hand can fall short of the target.
- Fallen arena players fly in VR. Flat players follow a teammate, attack cycles teammates and jump toggles flight.
  The online camera test waits for the client to process the jump press before releasing it.
- A fallen gunner gets extra stock contact with hips, belly and legs after 1.75 continuous seconds with the barrel
  inside the torso or legs. Short crossings still block shots. Unconditional contact disturbed ordinary aiming.
  Across 200 seed 1 falls this reduced held fire while on target from 5.4% to 4.7%. Seed 3 remains
  above the 5% limit at 7.2% over 120 falls. The gun still cannot fire through its owner.
- Flat players dragging a prop keep the palm against it while the wrist turns. The grip test now reaches both props.
- Armed monsters check how many hands a weapon needs without string lookups. The walking crowd uses the monster
  index. Path searches skip redundant reads. Stationary entities reuse BSP contents and leaf lists, while carved
  terrain and liquid changes are queried live. The server uses a faster edict lookup and a table of tuning names.
  Weather sound updates run after the screen update when the mixer has joined.
- A downed crossbow knight aiming above shoulder height eases the steep downward reach that used to put the
  hand on the floor. This applies to the vrdcrossbow rig in limp mode, with no change while held. In the seeded
  vrtesthall moving case (vr_agrunt_test 264), vertical travel fell from 16.9 to 8.1 units over the last two seconds.
  Median tracking error fell from 9.4 to 6.9 degrees. All nine cases passed with the original limits.
- Brush hulls clip each pair of planes' intersection line before trying third planes. The server indexes muzzle
  flashes and rigid props and checks visibility before reading distant entity fields. The saved six-map comparison
  matched all 1,102 hull hashes. On ad_tears, a fresh recording from local next 0be19520d0 and the updated build
  matched byte for byte (seed 7, skill 2, all monsters awake, 150 frames in the same mock lane). The earlier
  recordings differed. Their cause is unconfirmed. Quest frame times have not been measured on this build.


### December 24 split-screen and test follow-up

- Local multiplayer scenes reserve one slot per local player and scripted bot, with four slots minimum.
  Four players can load a three-bot scene together. The arena start now clears the raised pad. The foundry,
  laydown and easy axe setups leave the next spawn free. Dual-wield fire uses DM3 to avoid the hall's map buttons.
- When both views see the same monster, wounds use the first view's pose for projection. Each view retains its
  own mask and falls back to its own pose when the first view lacks the current model.
- The guest-panel tests select Quake before testing campaign choices. The fake OpenXR runtime paces the audio
  fade check so the mixer gets at least 100 ms of real time. Both keep the existing assertions.

## ogresaw: the armed ogre's saw strokes hurt as id's ogre's, and its pack fit (branch agent/ogresaw, 2026-12-24)

A clean stroke of the armed ogre's chainsaw or drill does what one whole attack of id's ogre does. Before, the thrust's
tip passed 17-19 units beside a still player (its aim was taken from the hand before the body's turn), and the swing and
smash met him for one or two of the saw's 0.1 s ticks. Damage per attack, 16 distances and angles (44 to 70 units):

| | id's swing / smash | thrust | swing | smash | drill |
|---|---|---|---|---|---|
| before | 41.3 / 35.4 | 8.0 | 14.0 | 12.6 | 6.0 |
| now | 42.9 / 35.6 | 38.0 | 38.0 | 36.4 (25.3 at worst) | 38.0 |
| parried | 8.8 / 10.9 | 2.4 | 4.8 | 3.2 | 2.4 |

- **Setting**: `vr_agrunt_saw_dmg_ogre` (76, a whole clean stroke, before `vr_agrunt_damage_scale` 0.5; Tunables, "Ogre's
  Saw Stroke Damage"). A stroke has a set number of cuts (`onesaw::bites`: thrust and drill 4, swing 2, smash 3), each an
  even share and 0.1 s apart, so stepping out partway pays only for the cuts taken.
- **Contact** (`oneSawBites`, vr_armedgrunt_pose.cpp): the bar's way since the last frame is swept, so a quick stroke
  meets him at any frame rate. The strokes aim from the turned body (`onesaw::turned`), level out at the chest, and step
  in through the blow (`onesaw::stepIn`) up to 46 units. The player's own saw and the other kinds' are unchanged.
- **Other kinds** (measured only): a grunt's saw stroke 25.2 at 44 units, 13.2 at 52, 0 from 60; an enforcer's 3.6 at 44,
  0 from 52.
- **Pack fit**: `vr_worn_backpack_ogre_*` and `vr_adgun_tank_worn_ogre_*` (Combat > Worn Backpacks > Ogres), as the
  enforcer's. It wore the grunt's fit before: the pack stood off its back and the tank hung at its hip. Its tank is
  placed from its back, beside the pack, not from the pack's back as the enforcer's.
- **Tests**: `vr_agrunt_test 294` (each stroke against id's, parried, dodged, left; 8/0, 5 failed before; the armed
  strokes pass at 72 and 20 fps), `vr_rag1108_test 6` (5/0; 4 failed with the settings unread).
  Scene `ogre_packs`. `vr_debug_chainsaw 3` prints the bar's way each frame in test 294.
- **Known**: `vr_agrunt_test 35` with kind 6 fails its "Ogre's Chainsaw" case, as before this change: the test does not
  find where to hold your weapon against a one-handed saw. 294 checks that parry by `vr_parry_test_force`.
## loadoutrules: rules for the armed humanoids' weapons, and an editor (branch agent/loadoutrules, 2026-12-24)

- With Armed Ogres on (`vr_agogre`, still 0 by default) a few of a map's ogres hold a drill in place of the chainsaw, or a
  nailgun, super nailgun, shotgun, double-barrelled shotgun or (from an episode's fifth map) rocket launcher in place of the
  grenade launcher. Chances on Easy, then what Nightmare adds: drill 8 +4, rocket launcher 4 +2, super nailgun 7 +5,
  nailgun 7 +3, double-barrelled shotgun 6 +3, shotgun 3 +2; all but the drill and the shotgun only once a player is
  eligible for that gun. Chainsaw and grenade launcher stay with 69 / 64 / 60 / 56% of them (Easy to Nightmare, map 7,
  every weapon) and 88 / 87 / 84 / 83% for a player with the first weapons.
- The rules are `quakevr/data/loadouts.txt`, for every armed kind; its language, the pick and the seed: ARMED_MONSTERS.md,
  "Loadout rules". The other kinds ship without rules: their weapons are as before.
- The Loadout Rules window (`vr_loadoutstudio`, flat screen) edits them.
- `vr_agrunt_repl_seed` other than 0 now deals the same weapons in every game. Before, the run's own seed was still mixed
  in unless New Each Time was off. The help of both rows says what they do now.
- Tests: `vr_agrunt_test 295` 14/0, `loadout_seed_test.py` 6/0, `vr_loadoutstudio test` 16/0.
- Open: the window is flat-screen only, like the Weather Studio. In a headset, edit the file and `vr_loadouts_reload`.
## ogrereach: armed humanoids attack when they can get no nearer, and stand their ground by kind (branch agent/ogrereach, 2026-12-24)

**The stuck run.** An attack with a saw began within 44 units of you, middle to middle (fists 52, other blades their
standoff). A run's step is whole or not taken, so a run ends up to a step short of the boxes' meeting, and boxes that
meet at a corner stand 1.4 times further apart than side to side: the author's ogre ran in place at 50.4 units.

- `VR_AG_CloseIn` (from `ai_run`) walks just what is left when a whole step no longer fits; `VR_AG_CheckAttack` starts
  the attack within the old distance (`VR_AG_MeleeFrom`) or when the bodies have met (`VR_AG_BodiesMet`, from the two boxes).
- A two-handed saw or drill (not an ogre's, held in one hand) leans over to an enemy it has met, no more than
  `vr_enemy_melee_ag_reach`: a short-armed enforcer or death knight holds it 45 to 55 degrees across, and it passed beside
  you at a corner. Their pose keys are unchanged.

**Stand your ground.** `vr_agrunt_stand_<kind>`: ogre 2, death knight 1.5, knight and death guard 1.25, grunt, enforcer and
crossbow knight 1 (`VR_AM_Stand`). Rows: Tunables > Combat > Armed Grunts > AI Behaviour.

- With a gun, the least, best and most distances of `VR_AG_Ranges` are divided by it. The least stays 16 units past the
  distance it goes for you at (never above what it is at 1), so it backs off first and does not swap to and fro. A
  launcher keeps `VR_AG_MinRange` + 10.
- It goes for you from a little further (`VR_AM_Rush`: 1 + `vr_agrunt_stand_rush` 0.25 per 1 above 1): the axe drawn for
  its gun at 84 times this, the gun again at 150 times this, the step in to a shove (not with a launcher).
- 1 gives the distances from before. The death knight's `vr_am_range` 0.85 became 1; the enforcer's stays.

**Tests** (vrtesthall, `vr_ogrereach_test.cpp`; AD's kinds need `vr_campaign_native ad`, else a knight stands in for them).
`vr_agrunt_test 290` meleemeet: 7 kinds x saw, drill, sword, fists x straight on, two corner placements and the save's: it
attacks, is not idle over 2 s, half its strokes hit; 45 of 112 failed before. `291` standground: with a shotgun a grunt keeps 255
units, a death knight 181, an ogre 173, and each backs off from you inside its least; a grenade launcher's holder stays out
of its blast; the axe is drawn at 84 (grunt) to 105 (ogre).


## ogretough: armed ogres are hard to disarm, stagger, topple and sweep (branch agent/ogretough, 2026-12-24)

Only the armed ogre (`armed::ogre`): it has a monster group of its own, `armedogre` ("Armed Ogres"). Stock ogres and the
grunts keep every number (their new keys are 1, which is the old code path).

Why it gave way so easily: any blow of 10 damage at the gun hand, any strike over 4.5 m/s or a second parried blow in a row took
its weapon. A shove or kick with any chance at all always began a staggering ragdoll, and many of those fell over by their
own lean whatever the roll said. From behind or unaware it fell for certain. Sweeps were off (`sweep 0`).

- `disarm` (1.6; menu "Disarm Resistance"): scales every way of losing the weapon: strikes, body blows, parries, tugs, throws, shots,
  falls. Over 1 a fast strike also rolls, once a swing; one that fails knocks the weapon aside.
- `surprise` (0.45; "Surprise Shove"): the chance that a shove from behind or on an unaware one floors it; else it is rolled as
  one from the front.
- `shovestagger` (0.4; "Shove Stagger"): the chance that a blow which does not topple it staggers it, more when it is hurt; else it is only
  pushed. Such a stagger keeps its feet (as a parry's does), so the rolled chance is its whole chance to go down.
- `sweep` (0.6) is now a chance, 0 to 1, for the held weapon's sweep and the flat key's. Also `resist` 3.5, `push` 0.7,
  `stagger` 0.5, `poise` 1.6, `kdscale` 0.75.
- `vr_agrunt_disarm_kick_tough` (0.1, Tunables): a kick on such a one's weapon, next to a punch as fast. A kick at its body meets a
  hammer's haft on the way: a jumping kick took the hammer in 70% of tries without it, 2% with it.

`vr_agrunt_test 285` (vrtesthall, 40 tries a row, one seed; "before" is the armed ogre with the stock ogre group's settings).
Disarmed / staggered / down, %:

| blow | grunt | ogre before | ogre now | now, with a saw | now, with a hammer |
|---|---|---|---|---|---|
| punch 3.5 m/s at its arm | 0 / 2 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 |
| punch 5.5 m/s at its arm | 100 / 0 / 0 | 97 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 |
| punch 9 m/s at its arm | 100 / 0 / 0 | 95 / 0 / 0 | 70 / 0 / 0 | 47 / 0 / 0 | 17 / 0 / 0 |
| 4 punches on its raised gun | 100 / 0 / 0 | 100 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 |
| tug (300-1100 N, 0.5 s) | 85 / 0 / 0 | 90 / 0 / 0 | 62 / 0 / 0 | 57 / 0 / 0 | 47 / 0 / 0 |
| tug, unaware, from behind | 100 / 0 / 0 | 100 / 0 / 0 | 57 / 0 / 0 | 60 / 0 / 0 | 62 / 0 / 0 |
| kick | 100 / 0 / 100 | 0 / 70 / 30 | 0 / 22 / 7 | 0 / 30 / 12 | 0 / 25 / 7 |
| jumping kick | 100 / 0 / 100 | 0 / 40 / 60 | 0 / 20 / 5 | 0 / 30 / 12 | 2 / 32 / 12 |
| kick, at 25% health | 100 / 0 / 100 | 0 / 55 / 42 | 0 / 40 / 30 |  |  |
| kick, already staggering | 15 / 0 / 100 | 0 / 32 / 67 | 0 / 80 / 20 |  |  |
| shove, front | 0 / 22 / 77 | 0 / 90 / 10 | 0 / 37 / 15 |  |  |
| shove, from behind | 0 / 0 / 100 | 0 / 0 / 100 | 0 / 15 / 40 |  |  |
| leg sweep key | 0 / 0 / 100 | 0 / 0 / 45 | 0 / 0 / 5 |  |  |
| staff leg sweep, fast enough | 0 / 0 / 100 | 0 / 0 / 0 | 0 / 0 / 42 |  |  |

The test turns craters off: a stray ogre grenade holed the floor and every later ogre fell there (rows went from 10% to
100% down between runs). It needs level floor before the player, so vrtesthall only.

Fixed on the way: `VR_Knockdown_Restagger`'s debug print (`vr_knockdown_debug 1`) named the monster by the wrong string number.

**The hammer (branch agent/hammerpunch, 2026-12-25).** Test 285 had a 9 m/s punch take the hammer about twice as often as the saw
(49% and 18%, six runs). Most of that was the test. A fist that stops on a blade makes the game take that hand's next 0.3 s
of punches for the same one, and the tries came a frame apart: 7 in 10 of the saw's counted for nothing, 4 in 10 of the
hammer's. Now a punch that met a blade is followed by a new ogre, and the fist's blow ends with its try. 960 punches each:
gun 72%, saw 60%, hammer 75%.

The 15 points left are real. The haft runs through the hand, the saw lies beside it: a fist aimed at the hand touches the
hammer in 6 tries of 10 and the saw in 2 to 3; it stops on the saw's blade in 7%, on the hammer's haft in 1%.
`vr_agrunt_disarm_haft_tough` (0.8, Tunables, "Punches Disarm Hammer Ogres") scales a strike's chance on a long-handled weapon held
in both hands (hammer, mace, axe), only on those whose Disarm Resistance is over 1 (the armed ogres). Saw 62%, hammer 57%.
The saw's, the guns' and the grunts' rules are unchanged; the saw's row above and in the older runs is too low.

Test 285 tries what is compared between saw and hammer 160 times (hard punch, tugs, jumping kick): at 40 the tugs differed by
up to 30 points by chance, at 320 each they are 55% and 54%. `scratch1` to `scratch4`: some columns, one blow, a seed, a line a punch.
Six runs: the hammer's check 6 of 6 (before 2 of 6), hard punch saw 58 to 66%, hammer 52 to 63%. "From behind it goes down much more
often than from the front" failed in 2 of the 6 (12% and 17%, 12% and 25%; 15 points asked, 40 tries): a shove, not touched here.

The add-ons' special ogres and the Survival Arena's are armed ogres, so in the same group.

Open: the numbers are measured on the mock with scripted blows, not with real hands.
With you 15 units to and fro across that distance, then across the one it takes the gun again at (150 to 188), each kind swaps
once at each.

**Range test (48) with the ogre** (`vr_agrunt_test_kind 6`; branch agent/ogreburst, 2026-12-24). Its cases after the rocket
launcher began wrong, at any `vr_agrunt_stand_ogre`: a crater's or its rubble's brush filled the player's start, the engine's
unstick put him back where the case before had left him (8 to 430 units from the ogre, not 236), and a rocket still flying could
knock the next gun out of the ogre's hands (the likely cause: not traced), so it ran past him to fetch it. The test now turns `vr_geomod` off, clears the shots
and fails a case whose start is not free. The ogre keeps 182 to 188 units with the burst rifle. A player walking into an ogre (its least
distance is 100, a grunt's 128) does reach it; his axe staggers it, and it can't shove staggered. That case asks for a shove only when the
ogre stood by him unstaggered for over 1 s.
## loadoutrules: rules for the armed humanoids' weapons, and an editor (branch agent/loadoutrules, 2026-12-24)

- With Armed Ogres on (`vr_agogre`, still 0 by default) a few of a map's ogres hold a drill in place of the chainsaw, or a
  nailgun, super nailgun, shotgun, double-barrelled shotgun or (from an episode's fifth map) rocket launcher in place of the
  grenade launcher. Chances on Easy, then what Nightmare adds: drill 8 +4, rocket launcher 4 +2, super nailgun 7 +5,
  nailgun 7 +3, double-barrelled shotgun 6 +3, shotgun 3 +2; all but the drill and the shotgun only once a player is
  eligible for that gun. Chainsaw and grenade launcher stay with 69 / 64 / 60 / 56% of them (Easy to Nightmare, map 7,
  every weapon) and 88 / 87 / 84 / 83% for a player with the first weapons.
- The rules are `quakevr/data/loadouts.txt`, for every armed kind; its language, the pick and the seed: ARMED_MONSTERS.md,
  "Loadout rules". The other kinds ship without rules: their weapons are as before.
- The Loadout Rules window (`vr_loadoutstudio`, flat screen) edits them.
- `vr_agrunt_repl_seed` other than 0 now deals the same weapons in every game. Before, the run's own seed was still mixed
  in unless New Each Time was off. The help of both rows says what they do now.
- Tests: `vr_agrunt_test 295` 14/0, `loadout_seed_test.py` 6/0, `vr_loadoutstudio test` 15/0.
- Open: the window is flat-screen only, like the Weather Studio. In a headset, edit the file and `vr_loadouts_reload`.

## ogrespecial: the add-ons' special ogres armed, and the Survival Arena's (branch agent/ogrespecial, 2026-12-24)

- With Armed Ogres on (`vr_agogre`, still 0 by default) the add-ons' special ogres are armed ogres with their own weapon:
  AD's hammer ogre the held hammer, the mace ogre the held mace, the cleaver ogre an axe, the flak ogre (AD, Quoth) a super
  nailgun; MG1's and Dwell's marksman a chainsaw and a grenade launcher, MG3's rocket ogre a chainsaw and a rocket launcher,
  Rogue's multi-grenade ogre its launcher that throws several. Health, kill message, targets, flags, count and drops are the
  add-on's. The table and what each holds: ARMED_MONSTERS.md, "The add-ons' ogres".
- Not replaced: AD's fishing ogres, Freddie and Edie.
- The Survival Arena's ogres are armed ones whatever `vr_agogre` says: a weapon of their wave and a chainsaw or a drill.
  Costs, odds and how many come: ARENA_DIRECTOR.md, "The ogres' weapons".
- Tests: `vr_agrunt_test 297` 28/0 in AD's campaign and 10/0 in id's; `ogrevariants_maps.sh`: nine maps (AD, Quoth, Rogue,
  Hipnotic, MG1, MG3) load with the setting off and on, same monster counts, no error; `vr_arena_test 46` 9/0: over 4 seeds
  16 ogres of the director's waves with 6 loadouts, 32 of the classic waves with 13; `vr_arena_director_test` 333/0.
- Open: AD's hammer, mace and cleaver ogres no longer throw grenades. All wear id's ogre's look: AD's meshes and MG3's skin
  don't fit the armed model. An ogre felled in the arena drops its saw or drill, from wave 8 on; the arena's own chainsaws
  start at wave 16.

## tutwalls: the tutorial says more on its walls, less in floating tips (branch agent/tutwalls, 2026-12-24)

- Lesson 7 has two boards on the wall either side of the way out, the lesson board's size and height: GET PHYSICAL (grab an
  arm or a leg, throw, neck snap, shove) and PARRY (a weapon across the blow, crossed forearms with empty hands, the
  counter). On a flat screen they give its keys: shove, kick and stomp; the parry key with one melee weapon in hand.
- Lesson 8's HOLSTERS board also says how to chain a gun to its holster, and hangs lower (112 up, was 150): from the bench it
  was over the view. Its flat-screen text is as before (the chain needs a headset).
- The floating tips `t2_parry`, `t2_limbs` and `t2_magholster` are gone from the map. The parry one was also wrong for empty
  hands: a fist held across does not parry, crossed forearms do (`vr_parry_unarmed`). The other tips are untouched.
- Scenes `tutorial_limbs` and `tutorial_holsters` start in front of the boards.
- Test: `tutorial_steps_test.sh`; its check of a tip cut short that comes back is now `t2_rifle`'s, on a flat screen too.
## grassfar: far grass, and the far shotgun that flickered (branch agent/grassfar, 2026-12-24)

Grass (his note vrstart_2026-12-24_20-17-28):

- Before: every blade to `vr_grass_distance` 900 units, all shrinking together over the last 180. Now it is drawn to 2400
  (High; Low 1200, Medium 1600, Ultra 3600; the slider goes to 3600). The bare dark ground in the middle of his picture is
  the gully's bank, rock: no grass grows on it at any distance. The bare far shore was the limit.
- Past `vr_grass_thin_start` (450 units) the grass thins out blade by blade. Each blade has a rank, spread evenly over its
  tuft and kept in the low part of its seed (`thinning::seedWithRank`); at a distance only the ranks under
  (start / distance) ^ `vr_grass_thin_power` (1.5) stand. A blade shrinks into the ground at its own distance, always the
  same one, so no patch and no tuft goes at once. The ones left are up to `vr_grass_thin_wide` (2.5) times wider and cover
  the ground as the near ones do (their contact discs grow too). Over the last 40% of the reach their colour goes to the
  ground's own; over the last fifth they end one by one.
- A chunk's buffer holds its blades in rank order, so a far chunk sends its first ones only (`standing`). Light, wind,
  burns, cuts, portal views and splitscreen are the near grass's: the same blades, the same shader (`GRASS_THIN_GLSL`).
- Sent at his spot: 45,400 blades an eye (44,000 before, 91,800 if all were drawn to 2400); at the lookout 64,000 (56,000
  before, 199,500 all).
- Cost (PC, 2064-pixel eyes, High, medians of 4 interleaved windows of 200 frames): GPU an eye 0.092 ms at his spot (0.085
  before) and 0.180 at the lookout (0.122); drawing's CPU, both eyes, 0.08 ms (0.05). The whole frame's GPU: 2.81 ms (2.79)
  and 3.35 (3.23). Thinned but ended at 900, as on the Quest: 0.075 and 0.122. Not measured on a headset.
- The Quest's presets keep grass off; turned on there by hand it ends at 900 (Quest 2: 700), thinned.
- Tests: `vr_grass_far_test` (on the map you are on; it needs no picture) 5/0, two seats 10/0; with the old reach and no
  thinning 4/1 (nothing at 1000 units and past). On a walk of 600 units the far grass changes by at most 1.07% a step of 8
  units (2.43% before) and no blade by more than 0.08 of its size (0.15 before).
- Open: the bend map is 2048 units across, so grass flattened under a thing about 1000 units away stands up again. Cuts and
  burns show at any distance. `vr_grass_stream_test`'s "no hitch" line fails when other games run beside it (12 to 15 ms;
  alone 1.8 ms, limit 6).

The gun (his note vrtesthall_2026-12-24_20-25-14):

- Not the dual wielding, the off hand, transparency or the map: both guns are drawn once, whole and steady. The shotgun's
  two guide rods (the auto pump's) were painted nearly white. Eight metres off they are thinner than a pixel, so they broke
  into bright dots as bright as the floor behind, which came and went with every small move, and looked like holes. The nail
  pistol has no such line.
- The rods are painted in grey steel now, in the gun's source `.blend` skin, so every shotgun has them: enemies' and yours.
  White dots on the gun over 16 small head turns at 4 / 8 / 12 m: 130 / 10.5 / 3.7 before, 125 / 5.2 / 1.2 after (the nail
  pistol: 69 / 5.3 / 2).
- `check_mdl_art.py` has a `sparkle` line for long thin near-white faces: the old shotgun 13.9 square units, now none; the
  only other weapon with them is the toolgun, which no monster holds. Scenario: `agrunt_dual_far`.
## throughgate: the teleport's aim through teleporters, no black behind the hub's portal, a stuck picture copy (branch agent/throughgate, 2026-12-24)

**The aim.** A VR teleport aimed into a seamless teleporter goes on out of its exit, turned with it, up to four in a row
(`teleport::maxPassages`); `vr_teleport_range` counts the whole way. The line and the ghost are drawn on both sides, the
ghost where he will stand, facing as he will.

- `vr_teleport_aim.cpp` is the one aim: the client's (with its own map's traces and gates) and the server's. Through a
  teleporter the client sends only where the aim ends, and a bit (`moveTeleportThroughBit`); the server follows it from
  where it has him, takes him through each opening (its triggers touched: the start map's skill gates set the skill) and
  puts him on the spot it found. A false end is refused or lands where that aim really goes.
- An opening is passed where his whole box fits; a line up to 20 units under its bottom counts as aimed into it (a sill).
  A gate too small for him, a shut one and a one-way one's back stop the aim, as they stop a walker.
- A teleporter that is not seamless (`vr_portals_walk 0`, no faces found): the ghost stands at its exit.
- `QVR_NET_VERSION` is unchanged. A server says at the join that it follows such aims (`//vr_aimthrough 1`, a comment to an
  older client); at one that doesn't, the client aims as before. So a mix of old and new works as two old ones do
  (`mp_test.py --server-exe`, both ways). A remote guest's client doesn't know the teleporters that are not seamless: it
  aims past them as before.
- Tests: `teleport_aim_test.py` 73/0 (18 cases; before, no aim went through and he landed behind the blasted frame), `mp_teleport_through` 10/0,
  `vr_teleport_snap_test` (vrteleporters 5/0, start 7/0, vrbrushholes 32/0), `vr_teleport_both_test` 14/0.

**The hub's portal.** The black was ours: a frame begun behind the cover, with nothing drawn for it, ended with no layer,
which a runtime shows as black, for as long as the load then blocked. Now such a frame ends with the eyes' last images
(`gatetransition::holdFrame`), and the load gives the headset one ten times a second from its first moment (before: after
a second). The same code runs on the Quest and for every other covered way out of a level.

- `vr_mock_submits 1`, then `0`: the mock headset writes down each frame it was given. `hub_portal_frames_test.py`: before,
  305 frames without the eyes on the way into the start map, one of them up for 501 ms; now none.
- The held images stand where they were in the room: a head turned far during the load sees past their edge. What a real
  runtime does between two of them only a headset shows.

**Make Every Campaign's Picture.** The second copy of the game that takes the pictures can hang as it starts. With no sign
of life for 10 s and no CPU time used (or 120 s of silence) it is stopped, the last six lines of its two start-up logs go to the console, the
whole logs to `<log>.stuck`, and it is started again once; then the menu says it gave up. What it hung on is not known (not reproduced in
23 starts). Tests: `gate_pictures_hang_test.py` 13/0, `gate_pictures_test.py` 29/0.
## ogrepress: no distance at which an armed humanoid leaves you alone; only its hand and weapon disarm it (branch agent/ogrepress, 2026-12-24)

**The sweet spot.** A launcher's holder nearer to you than its own blast (190 units a rocket, 210 a grenade) only backed off: it
never came to `VR_AG_CheckAttack`, so it did not draw its blade either. Held at 80 to 200 units it did nothing at all, every
kind alike. Now:

- `VR_AG_FireMin`: it fires nearer when its own splash costs it at most `vr_agrunt_splash_share` (0.06) of the health it has
  left, times its stand your ground: a fresh ogre from 144 units, the others hardly nearer than before; hurt, it wants more room.
  Never under 100. `VR_AG_BlastSafe` allows as much.
- A gun and a blade: the blade is drawn from that distance on (`VR_AGR_BladeFrom`), also while it backs off (`VR_AG_Run`).
- Patience (`VR_AG_Patience`): ready to attack, but you too near for its gun, or it still backing off, or its shot held back
  because it would burst too near it, for `vr_agrunt_patience` (1.5 s): it goes for you for `vr_agrunt_patience_rush` (3 s),
  again while it lasts: its blade at any distance, or a step in to a shove or a blow with the gun. Twice as long where it
  stands as near as it wants to be but has no shot. A gun-and-blade holder that lost its blade shoves again.
- The gap that was left, a rocket launcher's holder at 180 to 220 units idle for 7 s, was three faults: the wait began anew
  whenever backing off took it past the gun's nearest distance; a shot held back still cost the pause after a shot
  (`attack_finished`), and the wait counts from there; and in the rush it went on backing off (`VR_AG_Ranges` is 0 now while
  it rushes).
- `VR_AG_TurnBack`: out to reach you up close, an ogre could walk away from you to the next wall: the engine's chase
  (`SV_NewChaseDir`) never turns right round, so not with you straight behind it along an axis; and as you slid along a wall it
  went to and fro. More than 70 degrees off the way to you, that way free, it turns to you.

`vr_agrunt_test 299` pressure: you hold a distance (you follow it back, give way as it comes, 320 units/s), 40 to 300 units in
steps of 20, 10 s each, 7 kinds x 9 loadouts. `scratch1` / `scratch2`: one kind / loadout (its number + 1); `scratch3 1`: you
stand still, and it must attack within 5 s; `scratch3 50`: your speed, slower than it: it must attack, not only come;
`vr_agrunt_debug 1` traces it. It loads `vrmelee-recording`, an empty room 1,280 units wide (`scratch4 1`: the map that runs).
Doing nothing = neither attacking (nor 2 s after) nor coming at you. The limits: no distance failed, none idle over 3 s, for
every kind and weapon, none left out. Share of time at 80 to 200 units / longest, any distance / shots + strokes per 10 s at
80 to 200 / distances failed:

| who, weapon | hall, before | hall, now | empty room, now | ... you slower |
|---|---|---|---|---|
| ogre, grenade launcher | 51% / 8.0 s / 1.5 + 0.0 / 3 of 13 | 10% / 1.7 s / 2.6 + 0.0 / 0 of 14 | 7% / 1.2 s / 1.9 + 0.0 / 0 of 14 | 8% / 1.5 s / 3.7 + 0.6 / 0 of 14 |
| ogre, rocket launcher | 58% / 8.0 s / 1.4 + 0.0 / 5 of 14 | 7% / 0.8 s / 1.9 + 0.0 / 0 of 14 | 9% / 0.9 s / 1.4 + 0.0 / 0 of 14 | 9% / 1.0 s / 3.1 + 0.7 / 0 of 14 |
| ogre, shotgun | 2% / 0.5 s / 4.6 + 0.0 / 0 of 14 | 1% / 0.2 s / 4.7 + 0.0 / 0 of 14 | 0% / 0.2 s / 4.7 + 0.0 / 0 of 14 | 1% / 0.4 s / 5.4 + 0.1 / 0 of 14 |
| ogre, nailgun | 1% / 0.3 s / 6.4 + 0.0 / 0 of 14 | 1% / 0.5 s / 5.9 + 0.0 / 0 of 14 | 2% / 1.0 s / 6.6 + 0.0 / 0 of 14 | 1% / 0.2 s / 6.6 + 0.6 / 0 of 14 |
| ogre, grenade launcher and blade | 32% / 6.2 s / 0.6 + 0.6 / 1 of 14 | 17% / 3.5 s / 0.0 + 0.8 / 1 of 12 | 2% / 0.5 s / 0.0 + 0.0 / 0 of 14 | 1% / 0.5 s / 0.0 + 4.0 / 0 of 14 |
| ogre, nailgun and blade | 21% / 6.2 s / 1.4 + 1.4 / 1 of 14 | 12% / 1.1 s / 1.6 + 2.4 / 0 of 12 | 2% / 0.8 s / 1.0 + 0.7 / 0 of 14 | 1% / 0.3 s / 1.0 + 3.3 / 0 of 14 |
| ogre, saw | 41% / 6.0 s / 0.0 + 0.1 / 1 of 14 | 9% / 3.0 s / 0.0 + 1.6 / 0 of 14 | 1% / 0.2 s / 0.0 + 0.3 / 0 of 14 | 1% / 0.7 s / 0.0 + 3.9 / 0 of 14 |
| ogre, fists | 32% / 6.0 s / 0.0 + 1.6 / 1 of 14 | 13% / 2.2 s / 0.0 + 2.0 / 0 of 14 | 1% / 0.2 s / 0.0 + 0.6 / 0 of 14 | 0% / 0.0 s / 0.0 + 8.6 / 0 of 14 |
| ogre, rocket launcher and blade | 28% / 6.2 s / 0.7 + 0.6 / 1 of 14 | 19% / 1.5 s / 0.0 + 0.4 / 0 of 12 | 0% / 0.3 s / 0.0 + 0.6 / 0 of 14 | 2% / 0.5 s / 0.0 + 3.6 / 0 of 14 |
| the others, grenade launcher | 43% / 8.0 s / 2.0 + 0.2 / 17 of 76 | 9% / 3.2 s / 1.1 + 0.2 / 2 of 83 | 8% / 1.1 s / 0.3 + 0.1 / 0 of 84 | 6% / 0.9 s / 4.4 + 0.3 / 0 of 84 |
| the others, rocket launcher | 50% / 8.0 s / 1.8 + 0.1 / 24 of 81 | 10% / 3.0 s / 1.1 + 0.4 / 5 of 84 | 8% / 1.2 s / 0.7 + 0.1 / 0 of 84 | 6% / 1.1 s / 3.7 + 0.8 / 0 of 84 |
| the others, shotgun | 2% / 1.0 s / 5.2 + 0.2 / 0 of 84 | 1% / 0.7 s / 5.2 + 0.2 / 0 of 84 | 3% / 1.0 s / 5.1 + 0.2 / 0 of 84 | 2% / 0.7 s / 5.3 + 0.2 / 0 of 84 |
| the others, nailgun | 2% / 4.7 s / 6.4 + 0.3 / 1 of 76 | 1% / 0.6 s / 5.8 + 0.2 / 0 of 82 | 1% / 0.8 s / 5.6 + 0.1 / 0 of 84 | 1% / 0.9 s / 6.3 + 0.4 / 0 of 84 |
| the others, grenade launcher and blade | 42% / 8.0 s / 2.2 + 0.1 / 28 of 76 | 17% / 3.0 s / 0.3 + 2.0 / 0 of 78 | 1% / 0.9 s / 0.3 + 1.6 / 0 of 84 | 2% / 1.8 s / 0.3 + 5.5 / 0 of 84 |
| the others, nailgun and blade | 8% / 2.5 s / 5.3 + 0.4 / 0 of 74 | 3% / 1.5 s / 4.5 + 0.7 / 0 of 82 | 1% / 0.8 s / 4.8 + 0.5 / 0 of 84 | 1% / 0.8 s / 5.0 + 1.3 / 0 of 84 |
| the others, saw | 25% / 6.2 s / 0.0 + 1.8 / 5 of 84 | 15% / 4.5 s / 0.0 + 1.3 / 1 of 83 | 1% / 1.1 s / 0.0 + 1.0 / 0 of 84 | 3% / 0.5 s / 0.0 + 3.8 / 0 of 84 |
| the others, fists | 27% / 6.2 s / 0.0 + 2.4 / 6 of 84 | 16% / 2.5 s / 0.0 + 1.1 / 0 of 83 | 1% / 0.5 s / 0.0 + 1.0 / 0 of 84 | 0% / 0.0 s / 0.0 + 8.7 / 0 of 84 |

Totals of 798 distances: the hall before 94 failed, 90 idle over 3 s, longest 8.0 s; the hall now 9, 3, 4.5 s; the empty room
now 0, 0, 1.2 s; you slower than it 0, 0, 1.8 s, an attack at every one; standing still 0, 0, 1.8 s, an attack within 5 s at
every one. The old rules in the empty room (grunt and ogre only): 31 of 238 failed, 8.0 s.

The hall (vrtesthall) is not the test's map any more: of its 9 the 4 looked at are its floor's, not a distance's. The pool: the
ogre with grenade launcher and saw at 180 and the death knight with the saw at 60 stood in it or at its edge below or above
you. The low wall north of the middle: the grunt's and the enforcer's launchers at 180 to 220, you behind it, no way through.

Coming at you counts as doing something: at 337 of the 798 it only did that for over 6 s, launchers under about 200 units and
blades and fists mostly. You run at 320 units/s, faster than any of them, so none can reach you; the slower run shows that they
strike as soon as they can.

**Only the hand and the weapon.** A punch, a blow, a shot, a grab on the forearm disarmed or tugged as on the hand: the disarm
hull's forearm part counted, up to the elbow. Now the hand's part alone, to the wrist and `vr_agrunt_wrist` (3 cm) past it; what
is nearer the forearm than the hand or weapon is on the forearm (a grab there is a limb's). `vr_agrunt_test 298` handonly (`-Draw`):
how far past the wrist each still counts, cm, the most of punch, blow, shot and grab, before: grunt 8, enforcer 22,
knight 23, death knight 21, death guard 39, crossbow knight 24, ogre 46; now at most 3 (a grab 4). Kicks met the weapon only
already. Test 94's fist on the forearm now expects no disarm; test 16 aims at the hand. A fist that touches the weapon itself takes it,
however near the forearm (test 67 had a few such grabs refused: six runs each: 95.2% of the grabs taken before, 94.5% with those refused, 97.3% now).

**Parries.** An armed ogre lost its weapon to one parry in 3.6, half the time within two. For a tough one (Disarm Resistance
over 1) the first parried blow has `vr_agrunt_parry_wear` (0.25) of the usual chance, each further one as much more, until it
loses the weapon; a parry the wrong way wears it by its share only. `vr_agrunt_test 300` parrygrip (60 tries):

well timed 3.4 parries on average before (52% lost within two), 4.4 to 4.9 now (15 to 22%); on time 4.9 before, 5.2 now; the wrong way 24 before, 28 now. Grunts lose theirs after 2.0 to 2.4 as before.

Test 285 failed on next in six runs of six, as here (the same lead-ins). Its kicks and the sweep key have 120 tries now, not
40, "a staff's sweep never took it down before" allows 5% (1% on average), and the last ogre's grenades are cleared before the
next one comes (one took its weapon in 0.3 s: "every try stood armed"). Six runs since: 2 clean, "nothing takes a hammer more
easily than a saw" in 4, the kick's half in 1. The hammer's: mended on agent/hammerpunch (the ogretough section).
## limbsys: cut-off limbs keep their joints (branch agent/limbsys, 2026-12-24)

An arm or a leg off a body bends at the elbow or the knee, whichever way it came off: pulled, cut by a blade, or thrown by a
gibbing. A head is still one piece, now the monster's own instead of id's `h_*.mdl`. Tear Limbs Off works on dead bodies too.

**Design**
- The piece stays the prop it was (QC's `vr_limb`), so the code that carries, throws, burns, skewers and saves it is the same.
- Its Box3D body is one part of it, the root. The other parts are bodies of `vr_box3d_limb.cpp`, hung from the root by the
  ragdoll's joints with the ragdoll's limits.
- `.frame` is the root's bone. A hand that takes the piece makes the part under it the root (`box3d::limbGrip`): it is held by
  either end and the rest hangs.
- The rig is some bones of the monster's (`ragdoll::limbRigFor`, `vr_limb_rig.cpp`), its vertices blended as the monster's.
- It is published like a ragdoll and drawn from the entity's own place, so in the hand and on a blade as well.
- `.vr_limb_bend1..3` hold the bends for saves.
- A piece at rest sleeps: nothing is solved or published for it.
- `vr_limbs_jointed_max` (24; Gore page, Limbs That Bend): past it the oldest pieces lying about become one stiff body, bent as
  they lie. The oldest, because the newest are the ones being looked at.
- A limb of one bone and a head are one rigid piece. So is a head's model where the monster's own can't be made (`h_*.mdl`).

**The drawn triangles of a held piece** (for the hand poses): `grasp::shapeOf(entity)` and `grasp::shapeToWorld(entity)` on the
client give the mesh as it hangs, from `ragdoll::pieceMesh`; `held::drawnTriangles(edict)` on the server.

**Settings**: `vr_limbs_jointed_max` above; tunable `vr_limbs_joint_friction` (0.12 N m per kg of the part past the joint).
`vr_limb_list` prints each piece's bends, limits and joint gaps (`quiet`: the count; `fling <units/s>`: throws them all up).

**Tests**: `limbrip_test.py`: `corpse*` (a dead body torn, and one dragged, lifted or thrown that is not), `bend`, `bendcorpse`,
`bendzombie` (the elbow bends in the hand, stops at its limit, comes to rest), `bendsave`.
`bendtwo` (a hand on each part: the elbow turns 18 degrees between them). limbrip_test 48/0.
The same failures as on plain next: vr_embed_test 21 (40/1), 34 (12/3), 26 (28/2), flatgrablimb (9/1), limbhands `seat2`,
gib_2h_throw_test (most throws not held in both hands), mp_limbrip (7/2: B's grip on the arm misses, so nothing after it is tested).
Not the same: limbhands `leg` and `enforcer`, tore and torn, fail here and pass on next (below).

**Cost** (server physics step, vrfiringrange, LTO build on the PC, two rounds. "Stiff" is this build with `vr_limbs_jointed_max 0`, not the build before; jointed with the cap at 128):

| pieces | | bodies | awake at rest | step ms at rest | awake flung | step ms flung (p95) |
|---|---|---|---|---|---|---|
| 0 | | 149 | 29 | 0.024 | 29 | 0.023 (0.03) |
| 12 | jointed | 247 | 29 | 0.025 | 96 | 0.165 (0.26) |
| 12 | stiff | 223 | 33 | 0.041 | 74 | 0.155 (0.23) |
| 32 | jointed | 386 | 47 | 0.068 | 189 | 0.344 (0.51) |
| 32 | stiff | 319 | 40 | 0.061 | 153 | 0.312 (0.52) |
| 60 | jointed | 480 | 117 | 0.199 | 287 | 0.591 (0.74) |
| 60 | stiff | 370 | 92 | 0.250 | 196 | 0.553 (0.95) |

Medians. The bodies the limbs came off lie in the same heap and are in the figures. About 10 s after the cuts all 12 pieces slept, 2 of
32 were awake, and 14 of 56 in the heap of 15 bodies. Drawing with 60 (models, cpu / gpu ms a frame): 0.42 / 0.21 jointed, 0.42 /
0.20 stiff. Nothing here needs a cap on the PC. The 24 is a guess for the Quest, where nothing was measured.

**Open**
- The hand's fit on a torn leg and on an enforcer's arm: the palm stands 4.5 to 6.8 cm off, or up to 5 cm in it. For the hand poses task.
- Nothing was removed: the `h_*.mdl` heads are still the fallback.
- Small chunks are still their own models.
- Not checked: a co-op guest tearing or holding one, force grab, burning, armour plates, the Quest, and no picture of a limb on a blade
  (vr_embed_test 26 moves the axe on the server only, out of the drawn view).
## zancleup2: Zancle upgraded to upstream master bf6715c40, its full review's fixes (branch agent/zancleup2, 2026-12-24)

The vendored Zancle went from `b794edb2` to `bf6715c4` (the merge of vittorioromeo/zancle#64) with `zancle_vendor.py --update`.
The files are upstream's, unchanged, and the old copy held no edits of ours. No change in play is expected.

- Adapted here: `vr_mem.hpp`'s `heldBytes` (ankerl's table lost its last template parameter). `Fmt/FmtAppendMixinFwd.hpp` is
  now in `String/`.

| Area | Change | Why it is safe here |
| --- | --- | --- |
| Hash maps and sets | An insert of a key already there leaves its argument alone and doesn't grow | Only sets call `insert`, none reads the argument afterwards; same order and results in a program built against both versions |
| `Vector`, `SmallVector`, `InPlaceVector` | Shared range insert, `memset` and `memcmp` for integers, inline storage not zeroed | Nothing hashes or copies a `SmallVector`'s raw bytes; no constant expression uses one |
| `Pair` | Moved as bytes when both members can be | None of our pairs points into itself |
| `Thread`, `ParallelFor`, `AtomicWait` | Asserts that name the mistake, tidied waits | We use join, detach, move and the id; `vr_jobs_spin` is clamped to 0..10000 |
| `sqrt` | One instruction, no `errno` branch | Same bits as `__builtin_sqrtf` in about 44 million inputs |
| `Time` | `milliseconds` takes 64 bits without narrowing | Two of our callers pass 64 bits |
| `Config.hpp` | The linker refuses objects built with other lifetime-tracking settings | We never set it; links on Windows and with the NDK |

- Builds: Release and Debug without a warning, both release flavours one file at a time (1,225 compiles each), the Quest's
  library compiled and linked (NDK 27.2), `qvr_checks`, `glm_check.sh --all-headers` 104/0.
- Tests, Release: `vr_jobs_test` 21/0 at `vr_jobs_spin` 0, 50 and 10000; `vr_chain_slam_test` and `vr_rope_slam_test` 5/0 for each of
  seeds 1 to 10.
- Tests, Debug with Zancle's asserts on: jobs, chain, rope, nine arena tests and five of `vr_agrunt_test`, no assert;
  `vr_crash_test zassert` reports `ZA_ASSERT(joinable())` with its stack.
- Full suite: 355 of 356 as this afternoon's `next` or better. `vr_agrunt_test 209` timed out at 300 s, as in four full runs
  before the upgrade: it plays 120 to 160 s alone. With the suite's settings and 600 s it passes 6 of 6 on both versions.
  `mp_test.py ropes` 10/0.
- Frame times (ThinLTO, exclusive, eight runs of each version, new and old in turns): `combat_48` CPU 5.66 before, 5.72 ms after,
  frame p99 7.69 and 7.81; `ragdolls_32_active` 5.33 and 5.31, p99 8.60 and 8.65. Within the noise: runs of one version
  differ by more.
- Not checked: a headset, a Linux build.
- Found on the way, older than this: `Misc/quakevr/check_shadow_casters.py` no longer compiles (its fixture lacks names
  `vr_lighting.cpp` uses now), and `convex_fixture/build.cmd` links a file that is gone.

## gripmodel: what a hand takes is laid on its palm by what is drawn of it (branch agent/gripmodel, 2026-12-24)

Round 1 (his note vrtesthall_2026-12-24_20-23-16: an enforcer's limb held with a gap beside the fist); round 2 is below.

- Causes: (1) a thing taken was only ever moved out of the hand, never to it, so where its collision box met the fist
  short of its drawn side it hung there; (2) the hand's own palm fit (5 cm, 20 degrees) then took the palm off a thing that
  did touch; (3) a finger that was in a solid thing when open was closed from the fist and could end inside it.
- Now, once as it is taken (`gripfit::seat`, vr_gripfit.cpp, from `settle`, vr_grip.cpp): the drawn triangles facing the palm
  are a 56 x 56 field of heights; the hand is tried across it every 1.5 cm (3 cm round a handle, 4.5 cm else), as it lies and
  turned to lie flat; the best has the most palm on it and the most fingers able to close, for the least move and turn. It is
  eased in as before (`vr_carry_grab_ease`), so nothing jumps. The hand's own palm fit leaves a laid thing alone
  (`gripfit::palmLaid`); the thumb may lie back beside the palm. `seat` takes any list of drawn triangles.
- Settings (tunables): `vr_grip_seat_reach` 6 cm ("Fingers Out: Bring to the Palm"; 0: as it was before), `vr_grip_seat_turn`
  30 degrees ("Fingers Out: Turn to the Palm"; 0: never turned).
- Cost: once a grab, 0.37 ms (median of 3,391; 95% under 0.92, the longest 6.3) on the PC with three games running; not measured on the Quest. Nothing each frame but one check of
  the palm when the thing has moved in the hand.
- Measured by `python Misc/quakevr/carry/grip_scan_test.py <agent>` (`vr_gripscan` puts a random point of a thing at a hand;
  `vr_grip_contacts` measures the drawn hand against the drawn triangles; both in the Debug menu): 80 things, 50 grabs each,
  both hands, each measured twice. cm; before (`vr_grip_seat_reach 0`, the same seeds) -> after; shares averaged over the
  things of a row:

| | hand worst | palm worst | palm > 1 cm | fingers > 1 cm | deepest | > 1.5 cm in |
|---|---|---|---|---|---|---|
| limbs (12) | 14.6 -> 0.0 | 17.2 -> 1.1 | 49 -> 0% | 28 -> 2% | 14.3 -> 3.4 | 12 -> 5% |
| heads (12) | 13.6 -> 0.2 | 16.4 -> 1.2 | 47 -> 2% | 21 -> 1% | 6.6 -> 4.3 | 16 -> 4% |
| gibs (7) | 0.0 -> 0.1 | 5.8 -> 1.5 | 26 -> 2% | 5 -> 6% | 5.8 -> 2.3 | 6 -> 2% |
| rocks (9) | 0.0 -> -0.2 | 5.0 -> 1.0 | 30 -> 0% | 3 -> 0% | 3.7 -> 1.7 | 8 -> 1% |
| planks (4) | -0.2 -> -0.2 | 4.9 -> 1.1 | 50 -> 2% | 4 -> 0% | 3.1 -> 1.8 | 18 -> 2% |
| dynamite (2) | 0.0 -> -0.0 | 5.1 -> 1.1 | 33 -> 2% | 4 -> 1% | 2.3 -> 2.3 | 9 -> 5% |
| crates (1) | -0.1 -> 0.1 | 6.1 -> 1.2 | 38 -> 11% | 7 -> 0% | 8.3 -> 20.0 | 40 -> 7% |
| torches (1) | -0.3 -> -0.3 | 3.2 -> 1.0 | 42 -> 0% | 5 -> 1% | 3.3 -> 1.3 | 10 -> 0% |
| magazines (9) | 0.9 -> -0.1 | 4.1 -> 1.0 | 10 -> 0% | 5 -> 4% | 3.0 -> 1.8 | 3 -> 1% |
| armour (12) | 14.0 -> -0.1 | 15.4 -> 1.1 | 50 -> 2% | 22 -> 1% | 5.4 -> 1.8 | 7 -> 2% |
| boxes (5) | -0.1 -> -0.2 | 5.6 -> 1.2 | 37 -> 2% | 4 -> 1% | 3.4 -> 1.8 | 7 -> 2% |
| weapons (6) | -0.7 -> -0.7 | -0.0 -> -0.0 | 0 -> 0% | 0 -> 0% | 1.9 -> 1.9 | 67 -> 67% |

- The test fails a thing when any hold of it floats (no part of the hand within 0.5 cm), over 10% of its holds have the palm
  over 1.5 cm off, over 15% have fewer than two fingers on it, or over 25% a finger over 1.5 cm in it. Before: 12 of the 62
  judged passed by the same limits (they were set while the change was made). After: 62 of 62. Limbs and weapons are measured, not judged: the limbs until round 2; a weapon is
  wielded as it is taken, in its authored grip (every grab the same, the same before and after).
- Found on the way: the palm check threw a hold out for one palm point reading as inside a hollow thing, and the armour
  floated 1.2 cm in one grab of 46, which it had not before. It now goes by how many points do.
- Open after round 1: a big crate close to the body is pushed off the hand (19 cm in grab 33 of the scan; 22 to 30 cm for the
  same grab without the change, nearer the body). Whether that is seen in play was not looked at.

Round 2 (2026-12-25), the second hand and the jointed limbs:

- **The second hand** started from one point of the drawn surface and was then pushed out of the collision hull (not "from the
  collision box", as round 1 said here). It is laid by `gripfit::seat` as the first is, and it goes to the thing: the drawn
  wrist takes the turn (`Hold::wrist`), the thing does not move as a hand joins or lets go.
- **No jump**: what is taken moves there over 0.12 to 0.3 s, at most 2 cm a frame at 72 Hz (`carryEaseTime`, vr_held.cpp).
  Checked by `Misc/quakevr/carry/grip_motion_test.py`.
- **A jointed limb** is laid by its held part (`Prop::own`: the first of its drawn vertices; `heldVertices`), with the rest of it in
  the way. Three things put the hand in it or beside it: (1) a limb is an open mesh where it was torn off, and the seat took
  the opening for air (a column with a way out and no way in): `closeRims`, vr_held_server.cpp; (2) a torn piece starts with the
  hand well inside: `outOfPalm`, vr_grip.cpp, moves it out by counting the shells it is in; (3) a shin with its foot is L-shaped,
  and its box's middle, where `tornPlace` put the palm, is in the air: taken by its surface instead.
- `limbhands_test.py` reads "tore" 0.35 s after the tear, not 0.1 to 0.14: the piece is still on its way into the hand
  before that. Its limits are as they were.
- A ball at each holding hand, for the hanging parts to rest on, was tried: the readings were the same to the last digit. Not kept.
- **OPEN**: `limbhands_test.py` 60 passed, 7 failed (66/1 before the limbs were jointed, 62/5 on limbsys alone; the seventh
  is seat 2's off hand on a held body, 4.5 cm off). (a) A torn enforcer's arm: well held as it is torn (1.7 cm in), 6.4 cm in 0.4 s later
  with the hand still. Its forearm swinging into the fingers is a guess, not proved. (b) A torn grunt's arm: two fingertips on it of the three asked.
  (c) A zombie's head: held, four fingertips on it, the fingers closed 0.83 of the 1.0 asked. (d) In the scan (10 grabs each):
  a dog's limb floats 4.2 cm in one, a wizard's and an enforcer's have fingers in them in 21 to 28%. So the limbs are still
  measured there, not judged.
- **OPEN, a regression of this change** (seen on the merged build): (f) `grip_motion_test.py`, an enforcer's limb: 9.7 cm in one
  frame as it is taken (2 allowed); an ogre's 1.4 to 1.9.
Round 3 (branch agent/griplimb, 2026-12-25), the limbs of (a) to (d) and (f), and the author's own case:
- **His note** (vrtesthall_2026-12-24_20-23-16, limb10 of a vrenforcer: the right arm from the shoulder, 3 parts). Its csv: the
  off hand tore it off at 22.8 s, the main hand took it over at 26.3 to 26.6, the off hand took it back at 28.1 while the main still
  held it (let go at 28.4), and had it so to the end; rigid in each hand (0 degrees). Put in the hand at those places on c95eec5115
  (`vr_gripscan <limb> <hand> 1 <place, x, z axis>`): the palm over 6 cm off, the nearest fingertip 3.3, the picture his; off
  since the tear (palm 5, fingers over 6). (The replay's `*_yaw` is relative to its header's `yaw0`.)
  Why: the arm is over 40 cm wide, so `freeGrip` was no, and it was stood off by its collision box, not by what is drawn.
  Now, the same hold and motion: thumb and fingertips within 0.3 cm, the palm 0.8.
- What was changed for limbs: a wide one is laid as others are (`laidFreely`); the palm rests on the held part only, and what of
  the other parts would be in the hand counts against a place (`gripfit::seat`); one that lies ill is rolled in the fist, the least
  that is better; its hanging parts go with the part that is taken (`carryParts`) and meet the hand's hulls (`syncGripHand`); the
  fingers close again as it bends (`shapeFrame`).
- **(f) and the scans of limbs before this were largely the test's fault**: `vr_gripscan` made a limb with the player's bones'
  turns (an elbow at 176 degrees, 65 its limit), which wrenched itself straight in the hand; and the motion test followed the
  origin, which goes over to the part taken. Both mended: `grip_motion_test.py` 3/0, the ogre's 7.7 cm at the join gone with it.
- Scan with the mended test, 86286c3fe6 -> now. Every limb number of the lineup's five kinds (61, 6 grabs, both hands): worst gap of
  the nearest skin 5.0 -> 0.4 cm, holds with fingers over 1.5 cm in 9% -> 4%, deepest 4.9 -> 2.9. 30 grabs, the same seeds, over
  1.5 cm in: grunt 18% -> 4%, knight 8% -> 7%, enforcer 18% -> 10%, wizard 20% -> 6%, dog 9% -> 7% (deepest 2.4 -> 3.1), zombie 10%, 10%.
- `limbhands_test.py`: the closure is waived only with all four fingertips and the thumb or the palm within 1 cm, or with the skin of
  all five fingers and of the palm that near (`vr_grip_contacts`). A zombie's torn head failed by the first alone: "palm 2.3, thumb 4.5"
  were the hollow palm's middle and the thumb's tip; the skin is 0.15 cm off at most, the palm's and the thumb's too. The twelve
  `h_*.mdl` heads (12 grabs each): the palm's skin 1.2 cm off at worst, the same.
- **A death knight's torn head hung by its edge** (the palm's skin 4.7 cm off, the thumb's 4.2): a head comes off in one part, so it was
  not known for a limb (`Prop::own` 0), and wider than 40 cm it was a load like a crate, never laid. It is laid now (0.0).
- **OPEN**: `seat2`'s off hand (a limb still on a living one, a flat player): 4.5 cm off, as before. The palm alone is up to 4.2 cm off in a few holds, the
  fingers on it (worst: enforcer #17, death knight #11 and #10, grunt #17). His pass from hand to hand was not replayed as a whole
  (the limb lies elsewhere in the first hand now, so his other hand reaches past it): each of his holds was, by its place.
- **The first of two hands lets go of a limb**: gripprops's rule (below: what one hand keeps stays where it is) left jointed limbs out, as the
  entity goes over to the other hand's part then; that part was put at the controller at once (enforcer: 8.3 cm in a frame, the wrist
  6.7). Now the rule takes that part's own pose and grip (`carry2h::keep`), and its other parts are carried
  with it as it comes onto the hand, not put there (`carryParts`). `grip_motion_test.py`, the lineup's five kinds at seeds 1427, 2903 and
  611, 8 grabs each: 0.0 cm in a frame at either let-go, the wrist 0.6 at most. The hand then moved 40 cm at 1 cm a frame (enforcer,
  zombie, grunt, 6 grabs each): the limb 1.5 cm in a frame at most, and the wrist back on its controller at the end
  (two of the grunt's, 18 and 19 cm off at the let-go, still 2 off).
- **As the second hand joined a limb, its wrist jumped** 2.5 to 10.7 cm in the first frame (5 of those 15): the empty hand's push out
  of what the other holds (`vr_hand_collide_props_keep_out`) had come one frame before. `grasp::DistanceQuery::sample` told inside from
  outside by the nearest triangle's side, wrong off the edge of a limb's open end: a hand 11.8 cm outside was 11.8 cm in, and pushed
  4.5. Off an edge, a place is in it now only if the way on from there goes out through a side facing out. The first frame is 0.0
  to 1.5 cm now. The trace shows the empty hand's push one frame late.
- **OPEN**: at seed 611 one of the grunt's joins still goes 2.2 cm in a frame (2.0 allowed), ten frames into its ease (probably
  the arm it eases to, still swinging; not looked at). The enforcer's and the knight's takes at seed 2903 are 2.1: some 30 cm in the 0.3 s an ease has at most.

- **Fixed: a torn arm in the main hand hit nothing** (was (e); `limbjobs_test.py strike`, `strikestiff`). The seat only showed it: the arm
  lies elsewhere in the hand, so it now met the grunt one frame before the fist did and burst on him (6.4 m/s, 1.29 of its burst speed),
  as a held head always had. Its weight had the hand 28 cm behind the controller, and with the arm gone the hand was put at the
  controller at once: 39 cm in one frame. The melee takes over 30 cm in a frame for a jump and starts the swing anew
  (`VR_Melee_Track`), so the fist was in the grunt with 0.11 and 0.22 m of run, too little for a blow. Now a hand that loses what
  it carried (burst, let go, thrown) comes back by its spring, as heavy as before but 5 kg at most (`looseHand`, vr_weight.cpp): in the
  same frame it goes 12 cm, the swing keeps its 0.54 m of run and the fist hits at 9.2 m/s for 14. (21 without the seat: there the fist
  came first, with the arm's weight still in it.) A held head's blow, which had landed late at 4.8 m/s for 12, lands at 9.6 for 25.
  `strike strikeoff strikestiff strikehead` at seeds 1 to 4: 48/0.
Round 3 (2026-12-25, branch agent/gripprops), the ordinary things:

- **One of two hands lets go**: the thing was put at the keeping hand's controller at once, so it jumped by as much as that hand had been
  drawn off its controller (up to 6.4 units; 3.1 on next). Now it stays where it is (0.00 for all six held in both hands), and the drawn
  hand with it; both come onto the controller only as the hand moves, over twice the length they are off (10 cm at least): `slacken`,
  `slackFrame`, vr_grip.cpp. The hand is never further off than the two-handed hold drew it: without that limit (`keep`, vr_carry2h.cpp)
  a crate held off by the body had the hand 19 cm inside it. Flat-screen and remote players, and jointed limbs, are as before. The
  player's head is the furthest off: 23 cm at the let-go, 2.5 left after 52 cm of the hand's travel.
- `twohand_regrip_test.sh` 6/1: pick 0 (a small gib) is not taken by the second hand at any of five places tried, on next neither.
- **Throws, next against here**: rock 224, 375, 137 u/s, brick 224, 305, 137, a crate in one hand 46, in both 103.6: the same, directions too.
  28 gib throws at seeds 1 to 4: 22 bursts on next, 25 here (4 to 8 a run on next alone, so 7 against 5 is chance). The launch differs
  only where one tree had the gib in both hands and the other in one.
- **Blows**: brick 8.4 m/s for 26 (next 7.8 for 24), its swing down, the torch and the plank (the fist hits) the same.
- **After a heavy throw** (an ogre's head, 14 kg; the hand 15 cm behind): the hand is 9.5 cm behind after 0.05 s, 0.2 cm after 0.1 s (next: 0 at
  once). A punch begun 0.1, 0.2 or 0.3 s later hits as hard as with nothing thrown (28, 29, 25), a brick is taken as without a throw. A first
  version of that test missed every grab here: the head, lower in the hand by the seat, had pushed the brick away before the throw.
- **A large thing pulled to the body** was let go ("stopped at the body") and taken again. The body stops it, and `VR_Carry_Follow` let go of
  what was over 32 units from its place in the hand, measured at its middle. With the hand in its middle (next) that place is never far; with the
  hand on its side the body holds a crate of 48 units over 32 off with the hand still on it. Now it is let go when the hand itself is over 32 units
  from its box (`carry2h::pulledOff`; for a small thing the same as before). The large crate, one hand and two, at 40, 30, 20 and 10 cm before
  the head's axis, standing and crouched, in the middle and to the side: held every time, no let-go and retake; also the small crate, a barrel, a gib torso.
  In both hands the body counts as a wall does (the hands may pass it 30 cm more before one is pulled off, `Watch::byBody`): held by its two
  sides it stays in both all the way in; the small one too, which on next goes over to one hand at 10 cm. Pulled further in than
  the thing can come, the drawn hands stay on it and leave the controllers, in one hand and in both.
- **The hand drawn inside the crate** (31 cm at 40 cm before the head, the other hand 17 off it): three causes. The drawn hands went at most
  `vr_carry_two_hands_drift` (8 cm) off their controllers, so when the body held the crate away from the place both hands gave it, the hand on
  the side it was pushed to went in and the other out; now a hand that holds is drawn on its grip, and `detached` alone decides when it lets go.
  The main hand, which had the crate alone first with the body already holding it off, was recorded at its controller, 50 cm deep in it
  (`heldOffByBody`: now where it is drawn; `easeReach` takes that back as the hand moves with the crate off the body). And alone, the drawn hand
  did not follow what the body moved (`drawnHand` leaves out `bodyShift` no more). Fist to surface at 40, 30, 20 and 10 cm, main and off hand, now
  the same at all four: large crate -3.7 / -0.4 cm, small -3.8 / -0.9, which is the grip as it was taken (next: 13 in to 13 out / 13 to 28 out).
- Not solved: the large crate is a metre across. Held by its far side with the body in the way, the main hand is drawn past the arm's reach (the arm
  stretches to 1.5, `vr_body_arm_stretch`) and stands some 10 cm or more off the end of the arm. On next the arm goes into the crate instead.
- Seen by that: crouched, the hand holding the large crate rose by itself, 10 units in a second. The hand is pushed out of the floor by the points of what it
  holds (`weaponShape`), and those were taken where the body had put the crate, which doesn't follow the hand. Now where the hand has it (`held::bodyShift`).

## limbsys, the rest of the list (branch agent/limbsys, 2026-12-25)

- **On a blade**: the blade went through a limb's origin, not its flesh (5.54 units off). It goes through the middle of the part it
  struck now, the rest hangs from it. `limbblade_test.py` 32/0; with the `vr_skewer.cpp` of before 27/5. As first committed
  (214ece10a9) that test read each look as the one before it (a frame's mock commands run last first): its 30/0 then was worth nothing.
- **A hanging foot went round without end** (41 units of way in 30 frames, the joint up to 0.31 open): its ball joints are damped
  (`vr_limbs_ball_damping`, `vr_limbs_hinge_damping`, `vr_limbs_hang_damping`). It takes some seconds to come to rest: 2 to 4 units of way
  in 30 frames in the first two seconds, 0 to 0.2 after four to six.
- **OPEN, a regression: the fist that holds a torn limb no longer strikes.** `limbjobs_test.py strike` (a zombie's arm in the hand,
  swung through a grunt): next hits him for 23 with the knuckles, seeds 1 to 4; this branch hits nothing, seeds 1 to 4, and no melee
  swish is heard. The same with `vr_limbs_jointed_max 0`, so it is not the joints. The hand and the limb do make the swing. Not
  found: why. (The limb itself strikes nothing on either build.) To look at first: `limbTriangles` in vr_held_server.cpp, `hold.lead`.
- The gun of a torn-off gun arm comes away as on next (`limbjobs_test.py gun`). Fire: `VR_Burn_Can` refuses every gib, on both.
- **Cost against next's exe** (LTO, vrfiringrange, three interleaved runs of each, medians; the cap of jointed limbs as shipped, 24):

| pieces | step ms at rest, next / this | bodies awake | step ms flung, next / this | bodies awake |
|---|---|---|---|---|
| 12 | 0.025 / 0.024 | 29 / 29 | 0.099 / 0.150 | 58 / 90 |
| 32 | 0.047 / 0.100 | 36 / 81 | 0.197 / 0.347 | 117 / 171 |
| 60 | 0.191 / 0.238 | 101 / 122 | 0.407 / 0.574 | 182 / 222 |

  So it does cost more than before: flung 41 to 76% more, at rest nothing at 12 pieces and twice at 32. In heaps of 8 and 15 grunts
  (three seeds each, before the joints' damping) 59 pieces were awake after 10 s, next 66, this branch before `calmLimb` 86.
- `flatgrablimb`: not a difference. Three runs each: one 5/5 and two 10/0 on both, the same lines.
- `limbhands` for the gripmodel worker (62/5, next 66/1; `seat2` fails on next too): leg tore; leg torn (the palm 4.5 cm off, 2.6 in);
  enforcer tore (5.0 cm in); enforcer torn (6.8 cm off).
- `decap_test.sh` had no verdict code; it has now (`decap_verdict.py`): 56/4 here, 57/3 on next. `corpse` 5 fails on both; the other
  lines (12, 15, 18) are pops by chance and change from run to run. `vr_smallgibs_test`: it is a cvar, called wrong; 27: 12/0, 28: 21/0 on both.
- Co-op: `mp_test.py limbrip` 15/10. The guest's grip on a grunt's arm works now; on the zombie his fist closes on the pelvis, which
  never tears, so that a guest holding a jointed limb is still NOT seen working.
- Not checked: force grab of a limb, armour plates on a torn limb, drawing cost against next's exe, the Quest.

## limbstrike: the hand that holds a torn limb strikes again (branch agent/limbsys, 2026-12-25)

The regression left open in "limbsys, the rest of the list".

- **Cause**: from the end of CL_RelinkEntities to the next server message a cut-off limb's client entity has its skinned copy's
  model (`#limb3#rag`), whose bounds are 64 units every way. `held::drawnBox` gave that box and `vr_weight.cpp` asked the server
  for the mass by that name, got none and estimated one from the box. The hand was too heavy for its own spring: 40 cm behind the
  controller, 0.02 m/s through the whole swing. So no swish and no blow. A stiff limb has the skinned copy too, hence the same
  with `vr_limbs_jointed_max 0`. `limbTriangles` and `hold.lead` had no part in it.
- **Fix**: `ragdoll::ownModel` in `held::drawnBox` and `vr_weight.cpp`. The same mistake by reading, each corrected, without a test of
  its own: the held piece's samples against other models (`vr_modelcollide.cpp`), its Held Object Offsets for the grip
  (`vr_view_hands.cpp`), its name in that menu page.
- **Checked**: `limbjobs_test.py strike strikeoff strikestiff strikehead` (main hand, off hand, `vr_limbs_jointed_max 0`, a head),
  seeds 1 to 4: 48/0; the damage and the masses (4.41 kg an arm, 4.90 a head) are next's exe's. The grunt is frozen for the swing: he
  walked out of a later one's way. The old case failed before the fix on seed 7, and on seeds 1 to 4 by the limbsys worker's runs.
- **Against next's exe, one run each, the same on both**: a limb on the floor force grabbed into the hand (`floor`; needs
  `vr_grab_gibs 2`, by default gibs are not force grabbed); the arm of a grunt in full armour torn off (`plates`): its two plates
  come off, 1003 of the pieces' mask left.
- **`limbrip_test.py bendtwo` had passed by that fault**: the second hand's glide ends by putting it back where the motion has it, and
  only the too heavy hand had not come back when the elbow was read. With the fix it read 1 degree of turn (wanted: over 15). The hand
  is moved by the motion's own keys now and stays there: 20 degrees, to the elbow's limit, the joint 0.40 units open.
- On the merged commit: limbjobs 17/0, limbblade 32/0, limbrip 47/1, the 1 `bendtwo`, which passes alone since its motion was corrected.

## agpose: armed humanoids' heads, feet, backs and the hammer ogre's rest (branch agent/agpose, 2026-12-25)

Four points of the flat-screen testers. Every number is of the body as drawn (`drawnpose::seen`), by the new tests 306 to 308
(`Quake/game/vr_agbodypose_test.cpp`, map vrmelee-recording; `scratch1` one kind, `scratch2` one loadout).

- **Heads** (306): the head was the frames' and the torso's twist's, nothing turned it to you: 30 to 60 degrees off your eyes on a grunt
  (82 at worst), tilted up to 29; the other kinds 4 to 29 off. Now the server works out where its head looks (`agLookAt`: from its eyes
  to its enemy's, while it aims, strikes or has seen it in the last 5 s) and
  `headLook` turns neck and head there, level, on top of the twist, the lean and the kicks, eased over a tenth of a second.
  `vr_agrunt_head_look_most` (75 degrees from the chest; 0: as before). Not while it takes a weapon up nor behind its shield.
  The look ends the pose's message (`QVR_SVC_ARMPOSE`; "coopsync" below), for every view, the host's too.
  The arms, the weapon and the aim are not touched. After: 2 to 7 degrees off on average, 13.8 in the worst single frame, tilted 2.9
  at most. The test allows 10 on average over a case and 15 in one frame (a few cases pass 10 for a frame).
- **Tanks and packs** (307): the tank was put by the server's frame and carried by the entity's yaw alone, a pack by the chest bone as
  drawn the frame before: 3 to 7 units behind the back, walking, turning and staggering. Both are now fixed once in the chest bone's
  rest space (`adtank::wornPlace`, `agarmor::packRest`) and laid on that bone as drawn this frame (`relinkWorn`). The hoses start from
  there. A joined co-op player gets the places with the things' updates ("coopsync" below).
- **The ogre's two-handed rest**: its idle was the hammer upright before its face, a fist on each side of it. Pose key 603000: the haft on its
  right shoulder, the head behind it, both hands low before the belly. Tried and dropped: head on the floor and haft low across to the
  left (the off hand doesn't reach the haft).
- **Feet** (308, needs `-Draw`: a monster's place between the server's steps moves on only as it is drawn): the firing stance is a still
  frame on a body that walks. `vr_agfeet.cpp`: a foot its pose has on the floor stays where it stands in the world and steps to its
  place, one foot at a time, once the body is `vr_agrunt_feet_step` (4) units or 20 degrees on, faster the faster the body goes; a foot
  its pose lifts goes as the pose has it. Legs only, within `vr_agrunt_feet_far` (1200) units of your eyes. `vr_agfeet_info`: its cost.
  The first version still slid 22 units/s on average. By cause (the test tells them apart, `feetstate:`): the joints' limits left the foot
  off its place for half to nearly all of its time on the floor; steps moved on before they were up; and the knee changed sides in some
  frames (8 units in one frame). Now:
  - the leg's solve is corrected on the sole, up to five tries from the pose, the best kept (`feetOnRig`); its joints go as far past their
    limits as the stance's own frame does and 12 degrees more (`legsOnRig`'s `slack`; the limits are a falling body's);
  - the knee's side comes from its hinge, no longer from the toes (`kneeFor`);
  - a step goes up, then on, then down; it takes 0.13 to 0.28 s (it was 0.11 to 0.24: 8 to 9 steps a second at 50 units/s, now 5 to 6);
  - a leg at its end steps at once; a planted foot comes down to the floor (a firing frame holds one 2 units up).
  Test 308 judges each stance by itself, 6 units/s at most, 25 running; `scratch3 1` traces every frame. Its measure changed too: a foot
  over 2.5 units above the lowest its kind stands at is in the air (it counted one 6 to 11 up as on the floor after a spawn).
  Measured, each kind alone, one to four runs (units/s; before: firing 3 to 12, aiming 7 to 31, turning 15 to 25): firing 0.3 to 3.4,
  aiming 0.2 to 2.5, turning 0.2 to 2.8. One miss: AD's crossbow knight aiming, 9.5 in one run of four (its joints), so 308 can fail on it.
  **Running and walking are not touched** (the author, 2026-12-25): see "agfeet4" below. **The steps are long and calm since** "agfeet4, calmer steps" (below); the step times and distances above are the older ones. For a while (agent/agfeet2, shipped in
  6e9be98c4b) the feet were planted and strode in a run too.
- **A falling body starts in its legs' own pose**: its parts and joints were made from the bones as drawn, with the planted legs up to 12
  degrees past the joints' limits, and the limits threw it as it began to fall. A tugged grunt's free hand moved 4.5 units (test 21, seed
  1, limit 3) and a dead grunt's shotgun ended 2 units in the floor (281, seed 2). `rig2::drawnBone` gives the legs as posed when asked
  (`posedLegs`), and the ragdoll asks.Test 284's
  barrel in its own body is back at 1.2 to 1.6% of the time lying (three seeds; 1.1 to 4.5% before, limit 5).
- **Test 298 and the feet**: with the first version a staggering crossbow knight's grab counted 5 cm past its wrist (-11 without the
  feet): its falling body started from legs whose knee had changed sides. With the new solve it is -11 again, whatever the feet's step.
## flatsound: loops in the menu, the ogre's drill in a body, a pour's stream (branch agent/flatsound, 2026-12-25)

- **Loops in the menu**: a looping sound went on while single player's menu, console or pause stopped the world. Now the mixer
  holds it (SOUND_MIX.md, "Loops held while the world stands"). The server says each frame whether the world ran (`sv.stands`).
  The player's drill motor and the AD weapons' motors had a pause of their own, which stopped them: removed.
  `vr_snd_loops heardcheck <label> [most] [least] [name]` counts the loops with a volume at the ear.
  `menuloops_test.sh`: saw idling and running, drill, an armed ogre's drill, a level change with the menu open, coop.
- **The ogre's drill in a body**: it played `flesh.wav` alone, a muffled chew (median 120 Hz) made to lie over the player's own motor;
  a monster has no such motor (idle 999 Hz, running 3751). It plays `flesh_motor.wav` now (2200 Hz): the running motor at 0.86 of its
  speed, the chew under it. Made by `make_drill_recorded.py --flesh-motor`. The player's own hit and the old set are as they were.
- **A pour's stream**: two causes. A pour within 8 cells (64 units) of an earlier one was added to that one and fell from there; and any
  new pour that joined a puddle showed the falls of all of the puddle's pours. Now a fall knows its pour and shows only while that one is
  poured; pours are one only within 2 cells. Past 16 pours the nearest two of a liquid are added together, so a long sweep stays cheap.
  `pourfalls_test.sh`: water, slime, lava; after a load; after a blast under the puddle; a sweep of 40.
- Not so: the tool pours no blood. In a headset a running saw stops on a level change, menu or not: it did before, too.
## flatmenu: Search opens without a hitch; the skill's name (branch agent/flatmenu, 2026-12-25)

**Search.** Opening it built its whole index (13,594 rows) in that frame, and each letter typed compared every word with every text.

- **Read ahead** (`menu::searchFrame`, `searchStep`): while a menu is open, about 1.5 ms a frame (`searchStepSeconds`), about 35
  frames the first time. Search opened sooner than that says "Reading the settings..." and fills in. It is read again each time Search opens and
  when the cvars, the game folder, the QC tests or the headset's session change; meanwhile the old index is searched. A page that
  gives what it gave before (`searchPageSignature`) keeps its entries. `buildSearchIndex` still does it all at once (console
  commands and checks).
- **No index of two states**: a read is given up when the menu closes and starts over when the level, the weapons in the hands or
  the game folders change (a campaign's switch keeps `com_gamedir`, so their list is in `SearchKey`); Search opened during a read
  has it gone over once more. Before this, the hub loaded during a read left a mixed index until Search was next opened. Beside
  a desk seat the read goes on for the other seat's menu too.
- **Rows alone**: the index makes pages through `makePageRows`, not `items()`, so the menu's own pages, cursors and modes are not
  touched. A link's mode (`contentMode`) looks at the linked page's rows until one is for both modes, instead of building and
  stamping everything under it.
- **Matching** (`searchTables`): a word typed is compared once with each different word of the index and each place; the entries
  look their words up. The page filters and Search share one `SearchQuery` and one score (`searchScoreOf`).
- **At the game's start**: one look for the relight tool on the PATH, about 4 ms in the first frame. The AD models' files are looked up a few at a
  time (`adFilesReady`).
- **Checks**: `menu_vr searchcost` (each part's longest and total time), `menu_vr searchdump <file> [fresh]` (the index and what 84
  queries find under each of the 4 filters, as text; `fresh`: built at once first, to compare with the one read over frames).

| Longest in one frame, flat, e1m1 | Before | After |
|---|---|---|
| First opening | 44-56 ms | 4 ms (index, a frame with the Tunables page) |
| A letter typed | 24-31 ms | 2.4 ms; 4.6 ms in the next frame when a tuning constant is among the first results shown |
| Opened again | 6-9 ms, and up to 31 ms for the text left in the box | 3.7 ms |

Release build without LTO, on a machine with other work running, typical runs. In 3 runs of about 10 one frame took 8 to 34 ms
(in one of them the first look at the pages that read folders: Review Takes, Doom, Display and Graphics).

**The skill's name** (`Host_SkillName`): Easy, Normal, Hard, Nightmare on the TAB menu's level bar, the scoreboard, the window's
title and a dedicated server's status line; any other value keeps its number. The scoreboard shows the server's skill
(`VR_GameSkill`), and the number where the kills and secrets leave no room for the name.
## agbrain: armed humanoids give a chase up, the unarmed ogre's two guns, AD's pellets on a held weapon (branch agent/agbrain, 2026-12-25)

- **The chase** (`launcher_close`): a charge out of patience always lasted `vr_agrunt_patience_rush` (3 s), and nothing in it looked at the
  distance; a new one often followed before a shot. It now ends (`VR_AG_GiveUpFrom`) once you are in sight, out of its gun's own blast
  and `vr_agrunt_patience_giveup` (32 units) further off than the nearest it has come in that charge; with a blade in the other hand,
  where it draws the gun again (`VR_AGR_GunFrom`, one formula for both now). For 2 s its shot waits for no chance. The first version
  counted from where the charge *began*: one that began 300 units off, its shot blocked, was then not given up at 230.
- `vr_agrunt_test 304` (grunt, knight, ogre; launchers, a gun and a blade): you hold 118 units until it charges, run back to 320; the time from
  the gun's safe distance to its first shot; then ten seconds to and fro over that distance. A nailgun fires from 118 units, so after 2 s
  the test sets its patience to its end. An ogre with a saw and a gun charges with the saw drawn, not out of patience: not changed here.

| s to the first shot (6 rounds each) | grunt, before | grunt, now | knight, before | knight, now | ogre, before | ogre, now |
|---|---|---|---|---|---|---|
| rocket launcher | none in 6 s | 0.39 | none in 6 s | 0.39 | 2.64 | 0.42 |
| grenade launcher | none in 6 s | 0.44 | none in 6 s | 0.40 | 2.80 | 0.42 |
| rocket launcher and blade | none in 6 s | 0.39 | none in 6 s | 0.39 | 0.92 | 0 of 6 charged |
| nailgun and blade | 2.91 | 2.36, 2 of 6 none in 6 s | 2.87 | 0.78 | 1.21 | none in 6 s |

  "Before" is the same exe with `vr_agrunt_patience_giveup 1000` (never given up); next's own exe was measured only with the test's
  first version, which read a counter that starts anew with each burst. To and fro at the edge: at most 1 change of mind in 10 s.
- **The gun-and-blade rows** (they swung from run to run at first; the table is that first state) had two causes. The test: the rows' rockets
  carved the room, and the test's player, backing off, caught on what they left, 37 units from the ogre, which rightly sawed at
  him for 6 s. `vr_geomod` is 0 while it runs: no round without a shot since. The game: a guard raised for you up close
  (`VR_AGG_HoldFire`) held the ogre's fire up to 1.5 s after you had gone, its gun in hand and ready. Giving up the charge drops it now.
  With a blade the time counts from where it changes to the gun (`VR_AGR_GunFrom`), nearer it rightly fights with the blade; the
  1.2 s allowed did not change. Ogre with a nailgun and a saw at seeds 1 to 4, craters off: 1.18 / 1.25 / 1.07 / 1.02 s before, 0.66 / 0.42 /
  0.56 / 0.60 s now (0.1 s or so of that is the later start). Test 304 passes at seeds 1 to 4.
- **The unarmed ogre** (`ogre_armed_fists`): the rocket launcher takes both hands (`hands "2"` in weapons.txt), so `VR_AG_PairsFor` refused it beside
  the shotgun: it threw the empty shotgun away first. The scene has a shotgun and a grenade launcher now; both seen in its hands at
  once. In a fight it fetches a second weapon only within `vr_agrunt_second_combat_range` (64 units): not changed.
- **Shots through the hammer and the mace** (`ogre_special`): not the hulls, and every weapon, the chainsaw as well. In AD's campaign the
  shotguns fire flying pellets (`ad_Touch_Bullet`), which nothing asked about held weapons. `VR_AD_PelletOnWeapon` asks where the pellet
  strikes, over its whole way, with id's hitscan code (`VR_AGS_Shot`): it is too fast to be met frame by frame. A nail once counted near a weapon
  was no longer stopped by it a frame later (`VR_AGS_Projectiles`): it is.
- `vr_agrunt_test 305` (`vr_campaign_native ad`), 16 tries a cell; stopped / tries that disarmed, in %, head and haft; the cleaver ogre holds the axe:

| weapon | id's shotgun, now | nails, before | nails, now | AD's shotgun, before | AD's shotgun, now | AD's super shotgun, before | AD's super shotgun, now |
|---|---|---|---|---|---|---|---|
| hammer, head | 88 / 19 | 64 / 44 | 98 / 38 | 0 / 0 | 98 / 62 | 0 / 0 | 89 / 69 |
| hammer, haft | 100 / 56 | 41 / 25 | 98 / 38 | 0 / 0 | 65 / 56 | 0 / 0 | 98 / 69 |
| mace, head | 100 / 50 | 75 / 50 | 100 / 50 | 0 / 0 | 98 / 62 | 0 / 0 | 87 / 81 |
| mace, haft | 100 / 62 | 77 / 50 | 100 / 12 | 0 / 0 | 97 / 50 | 0 / 0 | 88 / 44 |
| axe, head | 65 / 62 | 28 / 69 | 35 / 31 | 0 / 0 | 52 / 44 | 0 / 0 | 44 / 62 |
| axe, haft | 53 / 44 | 30 / 31 | 46 / 38 | 0 / 0 | 53 / 38 | 0 / 0 | 63 / 31 |

  The nails' "before" was shared out over 4 nails a try though up to 14 a try were fired: compare its order, not its size. The axe's
  thin blade lets about half of any gun's shots by, id's too, so the check is against id's shotgun at the same spot (it was a
  flat 50 % at first, which the axe failed with nails and one of AD's cells).
- **Both hands**: a flying shot has always been tested against the second hand's weapon too (its prop's think changes the hands over for the
  scan; an earlier version of this section said otherwise). Test 305 has a row for it: a shotgun in the right hand, the saw in the left:
  86 to 100% of the pellets, nails and lava nails that are aimed at the saw stop on it.
- **The player's other shots** that flew past a held weapon, by reading; `HeldProjKind` (vr_armedgrunt_shot.cpp) knows them now. Your own held
  weapon asks `VR_AGS_ProjKind`, which is unchanged. Stopped like nails, with their own damage: lava nails, AD's plasma gun, the crossbow's bolt and the
  plasma of AD's foes' guns, the enforcer's rifle, the laser cannon. Counted near a weapon as id's rocket is (a try at a disarm, it flies
  on): multi grenades and rockets, proximity grenades, Rogue's plasma. Tested, on the hammer: lava nails 0% stopped before, 94 to 100%
  now; AD's plasma gun 0%, 100%; the laser cannon on the saw in the second hand 96 to 100%. The others are by reading only.
- AD's plasma ball is as wide as a rocket and may meet the ogre's body before a thin blade held close to it (22% stopped at the saw's tip), so
  test 305 asks of it only that some are stopped, and nothing of it at the axe's thin blade (0 to 6%: the ball bursts on the ogre). `scratch2` runs one weapon.
- Still flying past: the flamethrower's stream, the flare, thrown hand grenades, and launched grenades with `vr_grenade_catch 2`. The widowmaker
  fires id's pellets. Quoth has no guns of its own for the player here (vr_quoth.cpp: map entities).
- Not checked: the headset; AD's foes' pellets on a weapon in your own hands.
## flatgrab: H holds a thing as the force grab does (branch agent/flatgrab, 2026-12-25)

His note: small gibs, brain chunks and torn limbs taken with H (Grab / Pull) sat awkwardly in the hand; bricks and rocks too, and
nothing could be struck with them.

- **Why**: H put the thing in the hand at once, the hand in its guard; a force grab's catch finds the palm turned out to it. The same
  brick was held 90 degrees and 2 to 4 cm apart, an enforcer's limb up to 137 degrees. And anything H held made its hand "busy", so
  the fire button, V and the leg sweep did nothing. H on a torch lying on the floor took nothing.
- **Now** (`VR_FlatGrab_TakeFlight`): what goes in one hand flies there by the force grab's own launch and catch, and the hand turns
  its palm to it meanwhile (`flatfgrab::startTurn`, the same turn as E's). It takes about 0.4 s, with the force grab's sound and
  tendril. H again, or letting go of it in the hold mode, stops the flight. Loose weapons and things stuck in something are still
  taken at once.
- **Heavy things** are dragged with both hands as before (`vr_flat_grab_drag_mass`, 15 kg), but gibs, heads and limbs never: they
  go in the hand whatever they weigh.
- **Blows**: only a two-handed hold (a crate, a body) keeps the hands busy (`flatgrenade::busy`, `pullHolds`).
- **The palm's aim** (`noteTarget`), both keys: it turns to where the thing lay and stays there. It followed the thing in, and
  a hand's breadth away that direction was arbitrary: the same rock from the same place was held differently each time.
- **The catch, flat**: in the last 0.08 s of the flight (`flatCatchLast`), not as soon as the thing is within
  `vr_forcegrab_catch_radius`: from near by it was caught before the palm had turned. In a headset nothing changed.
- `3` (the hands swapped) takes H's mark along, so H still lets go of the thing.

| | Force grab | H before | H now |
|---|---|---|---|
| Brick, rock, gib, brain chunk, head, limb | one hand, palm to it | one hand, 40 to 140 degrees off | as the force grab |
| Torch on the floor | one hand | not taken | as the force grab |
| Dynamite | one hand (the button strikes no blow) | the same | the same |
| Crate (40 kg) | not compared | both hands, dragged | the same |
| Fire button, V | strikes with it | nothing | as the force grab |
| Right button | the empty off hand punches | not compared | as the force grab |
| Shove key | both hands shove | refused | as the force grab |
| B held | throws it | throws it | throws it |

`flatsamehold_test.py <agent>`: 12 things, two ways of lying each, taken by both keys: the hold within 1 cm and 3 degrees, a blow
that hurts a grunt, a throw. 2 of 24 before, 24 of 24 now. `vr_hold_place` prints the held thing's place in the hand and the hand's in the
view; `vr_gripscan <thing> floor <seed>` lays a thing in front of you and `vr_gripscan look` turns to it.

### The second pass: big things leave the view free, and are held one way

- **The two limbs held differently**: a torn limb is jointed. The catch took the part that hung nearest the fist, bent as it was, and
  `gripfit` then chose among several grips; a little difference in how it hung gave another one. On the flat screen the hand never
  chose where to take it, so now a limb is held by its thinnest part a hand is no longer than, straightened
  (`box3d::limbGripStraight`), and it, a head or a gib from `vr_flat_bulk_least` (30 cm, corner to corner) up is laid in the hand by
  its shape alone (`shapedPlace` in vr_grip.cpp): long axis along the fist, most of it on the thumb's side, thin side to the palm.
- **The place in the view** (`vr_flatbulk.cpp`, posed by `bulkPose` beside the torch's `uprightPose`): a thing that in the guard would
  cover the middle, or 8 % of the screen, is carried low, out to the hand's side and further off, its long axis forward and outward.
  Worked out once a hold from its outline and the field of view: of the places and turns within the arm's reach, the nearest to
  the wanted one (`vr_flat_bulk_fwd`, `_out`, `_down`, `_pitch`, `_yaw`) that leaves the middle free, covers at most
  `vr_flat_bulk_share` (20 %) and keeps what is in the hand in sight. Small things stay in the guard. A blow or a throw leaves
  from there and comes back to it.
- **A blow burst the head in one's own hand**, both keys, before this branch too: the blow takes the thing past the resting other
  hand, and the two hands' speed against each other counted as that hand striking it (`VR_Gib_HeldFrameHand`). On the flat
  screen the other hand must now be the faster one.
- **The force grab's key** took nothing when a big limb lay at one's feet (a shambler's: its middle is out of the 15 degree cone). It
  then takes what H would.
- **In a headset nothing changed**: each part asks for the flat screen's player.

| Share of the screen (its middle), fov 90 and 110, both keys | Before | Now |
|---|---|---|
| Monsters' heads | 7 to 100 % (0 to 100 %) | 3 to 11 % (0 to 0 %) |
| Gibs (without the brain's chunks) | 3 to 92 % (0 to 100 %) | 4 to 11 % (0 to 0 %) |
| Limbs | 2 to 100 % (0 to 100 %) | 2 to 15 % (0 to 0 %) |

`flatholdview_test.py <agent> [--shots folder]`: 12 heads, 7 gibs, 12 limbs with both keys; at most 25 % of the screen, at most
0.5 % of the middle third both ways, at least 1 %, still in the hand after a blow, and H within 1 cm and 3 degrees of the force grab. It reads
`vr_gripscan view <fov>`. 3 of 31 before, 31 of 31 now.

**Open**: loose weapons after H were not compared. Working the place out takes 0.1 to 0.6 ms, once a hold, but 7 ms for a
shambler's limb (a debug print in a normal build, not a timing run).
## flatshove: a staggering enemy's body stays in your way (branch agent/flatshove, 2026-12-25)

- **Was**: a shoved enemy is a ragdoll not solid to a player (`SV_ClipToLinks`: only a corpse's box, and
  `vr_corpse_collide_player` is 0), so forward held went through it.
- **Now**: your body (a round column, as wide as your box) meets its hips, chest, head and legs as they stand, one capsule a bone
  (`vr_ragbody`; the server's moves: `VR_RagBodiesClip`, `vr_box3d_ragbody.cpp`). Its arms do not count. It only ever stops a move
  going deeper, level: never a floor, never a push on you, so one inside it is not thrown or held. The step up over a ledge does not
  clear its legs.
- **Down**: the reach fades with the height of its hips and chest over its feet, a share of the standing one: whole from
  `vr_ragbody_up` 0.36, none at `vr_ragbody_down` 0.26 (measured: lowest stagger 0.32, highest lying 0.24).
- **Walking on** adds level speed to its whole body, up to `vr_ragbody_push` 80 units/s, and moves a leg swung into you back out.
  Its pin could not do that: at its force's cap as it staggers, it trails by up to 1.3 m. Steps taken for your push are not its
  balance's.
- **Not met**: one your hands hold or drag, one just thrown, while you slide, one climbing or swimming (as before).
- **Co-op**: a ragdoll's record says whether its receiver meets it (flags bit 6, no extra bytes); his prediction clips against the
  newest pose (`netrag::clientBodyTrace`).
- **Test**: `vr_ragbody_test [rounds] [still] [wall] [pair]` (Debug > Tests), scenario `shove_run`, co-op `mp_test.py ragbody`.
- **Numbers** (`vr_ragbody_test 8`: a grunt, an ogre, a knight, a zombie 8 times each, forward held): in a body still up 776 of 2661
  frames before (16.5 units at most; out behind it 14 times of 32, 7 ogres and 7 zombies), 0 of 2305 now, never behind. VR (mock) 0 of
  1700, two in a row 0 of 2507, crouched 0 of 1366. Cost: 0.4 us a ragdoll a step, 0.05 to 0.2 us a move.
- **How often a shove takes them down**: forward let go of, 20 of 32 with and without it. Forward held, 18 and 21 of 32 before, 23 to 25
  now, the ogres most of it (1 and 2 of 8, then 4 to 7); with `vr_ragbody_push` 0 it is 22 and 23, so it is meeting you, not the push.
  Small samples, and they vary from run to run.
- **Against a wall** neither can give: an ogre's thigh was up to 6 units in you; nothing pushes you out (the test allows 7 there).
- **Co-op, 100 ms round trip**: his screen has him 4.0 units from the server's place (median; 8.6 at the 90th of 100), against 16.3 and
  21.2 without the client's part. Pressed against one he is corrected by a few units at a time, one of 25 seen; before, going through,
  there was nothing to correct.
- **Not checked**: stairs, corners, two players on one enemy, the headset.
- `vr_flat_restagger_test` fails its known line (NEXT_FAILS.md), as on next.

**Never stuck, never launched (the soak: `vr_ragbody_soak`, 20 tries a case; `door` on e1m1, `step`/`lean` in the mock headset).**

- Found: shut in by a body in a doorway for 1.6 s, on the stairs, between two of them, under one getting up. Now, with no level way
  left to him by the bodies and the level (8 ways, 4 units), those at him let him through until he is out of them (`letOut`,
  `bodyLets`; his client is told by the same flag). So does one falling that has stopped him 0.25 s, and one getting up.
- Found: hops of 8-19 units in a frame. Quake's unstick (0.1 s of way at once, for seams in the level) took him round the body: not
  run when a body stopped the walk (`bodyMet`, `VR_RagBodyMet`).
- Found, older than this: `SV_WalkMove`'s step trace was read unset by the wall friction after an all solid move (a crate wedged into
  him): velocities over 11000 u/s. It starts empty now. Quake's unstick still hops him out of such a crate.
- After: every way out in time, no throw. Worst seen: shut in for 4 frames (56 ms), once in some 60 tries with his back in a corner.
  One back on its feet before a cornered player boxes him in as any monster does (with the bodies not met too): counted apart.
- Mock headset, the head 45 cm into one at the wall, or 40 cm over it and 25 down: the view never moves faster than the head, nor
  while the head is still. The box stops at the body and the head stops 8 units past it, as at a wall; stepping in off its middle he
  slides round it, up to 4 units to the side.
- Co-op at 100 ms, a second player crossing the same enemy, over 2 minutes: 37 corrections over 10 units (2 over 20, at most 29),
  drawn eased over 0.1 s. Two causes: the enemy carried on at its shoved pace while it had braked (its pace now fades), and its first
  record alone stopping him (now it needs two). After: at most 14.5 in 12 runs with one player.
### The third pass: small things floated by the fist

`gib_brain3` hung clear above the closed fist with both keys, and in a headset after a force grab. A caught thing comes in with its
origin on the hand's origin, and `gripfit::seat` looks for a place within 4.5 cm across the palm: a big thing reaches over the
palm from there, a small one does not, was laid nowhere and stayed. Not only that chunk: `gib_brain2`, meat scraps and teeth
floated 3 to 9 cm off too, depending on how they lay, and in a headset a grunt's arm hung from two fingertips, 6 cm off the palm. Now, when
the seat finds hardly anything (`poor`), a thing under 15 cm or a torn limb is brought to the palm by its surface
(`surfacePlace`, what a hand taking it directly does) and seated again; the better of the two stays (`serverTake`). **This one is
the headset's too.** Things that lie well, and big things in a headset, stay as they were.

On the flat screen a chunk on the palm vanished in the closed fist, though, by every measure well held. There what is under 10 cm (a
gib, not a round) is held up at the thumb's side of the fist, by finger and thumb (`vr_flat_pinch_up`, 4.5 cm; at 6 it is out of the
fingers again). The tests do not see that: look at the pictures (`flatholdview_test.py --shots`).

`carry/grip_caught_test.py <agent>`: the 31 things and 10 small gibs (`vr_gripscan smallgib:meat|brain|tooth`), by the force grab's
key, by H, and in the mock headset by the grip and a flick: at least two of thumb, fingers and palm within 1 cm of the drawn
triangles. 40 of 41.

**Open**: a shambler's limb force-grabbed in a headset: the thumb on it, the fingers 8 cm off (thicker than a fist closes round, by the look of it)
(flat, held by its thinnest part, it is in the hand). In a headset big heads (an ogre's, a scrag's) have the fingers 3 to 5 cm in
them, as before. Loose weapons after H were not compared. Working the place out takes 0.1 to 0.6 ms, once a hold, but 6 ms for a
shambler's limb (a debug print in a normal build, not a timing run): no loop over its triangles, but some 1,500 places tried
with part of it behind the eye.

## perfopt_a: loading and creating things in play, made ahead (branch agent/perfopt_a, 2026-12-25)

From `qvr-kit/perf_1225/table.md`, set A. Nothing here changes what is seen, heard or saved; no settings.

- **A cut body's next limb** (`limbmodel::cutFrame`, `takePart`): a monster with its hand off loses the rest of the arm as a model
  of its own (`#limb6m192`). It was read and built inside `T_Damage`. Its file is built on the pool once the first cut is seen, and
  only precached at its cut, so model order and saved indexes stay. At most 48 bodies' files are kept, the oldest go first.
- **No skin files looked for by a limb's name** (`VR_ExternalSkin`): three folder searches of 0.9 ms a limb. The map load's listings
  answer them, but any new folder made in play (a cache's) drops those until the next map. A skin file named for a limb
  (`ogre.mdl#limb3_0.png`) would no longer be found; none is shipped.
- **A limb's first piece** (`limbmodel::pieceOf`): keeps the list of its vertices from the model's making; it built the limb again.
- **The main menu** (`bigfont::prepare`) and **the menu's pages** (`menu::prepareSearch`): in `VR_NewMap`'s prewarm, 14 and 33 ms more
  on the first map only.
- **A big held thing's place** (`flatbulk::solve`): a lower bound of each place's cost first, only those that could win measured in
  full, later lots on the pool. The same place, bit for bit.

Numbers: ThinLTO, author's settings, 3440x1441, each run alone, base and new alternating; medians, the range in brackets.

| scene | what | before | after |
|---|---|---|---|
| search_first, flat, 3 runs | worst frame | 26.6 ms (25.7-31.5) | 11.4 (10.9-15.1) |
| search_first, mock headset, 3 runs | worst frame | 24.2 (24.0-25.5) | 7.2 (6.7-7.6) |
| gore, 3 runs | worst frame | 67.5 (67.4-67.9) | 42.2 and 46.7; 67.1 in the one run without the kept piece list |
| gore, 3 runs | frames over 33 ms | 5, 5, 8 | 2, 2, 3 |
| gore, 3 runs | p50 / p99 | 4.66 / 10.84 | 4.61 / 10.89: no change |
| gore, Release, one run each | cut limb's load in the hit | 10.3, 11.2, 11.3 | 0.6, 0.7, 1.3 |
| gore, Release, one run, both ways timed | a limb's first piece, 63 of them | 0.7-3.3 each, 102 in all | 0.001 each |

A big held thing's place (LTO, alone; old and new timed 9 times each at the same 19 holds of real things, medians): a shambler's
limb 5.10 and 5.98 ms -> 0.55 and 0.63 (at most 0.68); three others 0.30-0.43 -> 0.14-0.17; the easy ones 0.05-0.09 -> 0.08-0.09,
up to 0.05 ms more, once a hold. Every answer the same, as in 1,311 random holds offline.

Not explained: `limb_held` had one frame of 41 ms in one of three runs before, and one of 65 ms in one of three after. `limbs_flung`'s
worst frames (17.1, 18.6, 45.7 before; 15.1, 15.2, 17.1 after) meet at their ends: no gain claimed.

**Left**: A2 (what `T_Damage` itself does, 2-3 ms a kill) not begun: it needs zones first. A3's budget for props' bodies not done: a
prop without a body for a tick changes the physics. The cut limb's normal map is still made in the hit when the disk cache has
none (an ogre's: 21.6 ms once, with the skin files' searches still in it). `progs/vrenfpack.mdl` loads in play, 5.6 ms.
## perfopt_b: the guns' lines cost less in a fight (branch agent/perfopt_b, 2026-12-25)

Flat play makes the hand pose three times a drawn frame, and each time traces each gun's line (flatsight's `lineStop`) against the
drawn body of every monster near it. Three things were done again and again; the answers are the same:

- An armed humanoid's whole mesh was skinned as soon as a line's Quake box met him. Now a box from his bones alone is asked first
  (`rig2::liveBox`, placed by `drawnpose::armedBox`): each bone's place of the rest vertices it holds, so every drawn vertex is in it.
- The other bodies' drawn shapes and sure boxes were made anew every drawn frame. They now live as long as the server's time
  and what they are made from stay the same (`ShapeKey`: `cvar_changes`, `animsmooth::serverMakings`), so for a whole tick.
- Within one pose nothing moves, so the box each monster's first test finds turns away the pose's other lines
  (`hitmodel::standStill`, held by `worldtrace::StandStill` in `flatsight::apply`).

**Proof.** `vr_hitmodel_lines [n [quiet]]`: `n` lines through every monster as the guns trace them, each traced three ways in the same
instant (as built, standing still, and with no box asked and nothing kept: `vr_hitmodel_boxcheck 2`), the differences counted, and all answers
hashed. Its counts and `vr_hitmodel_boxcheck 1` (every vertex of a skipped body looked for outside its box): 0 of 41,733 lines differed
(fight48 20,847, armed16 6,561, gore 14,325), and none of the vertices of 293,325 skipped bodies in fight48 was outside.
Two builds' hashes can only be compared on a scene that repeats itself: `gore` does not (three outcomes in six runs of the old build), and
fight48 came out differently once while a build loaded the machine.

**Cost** (Release, flat, `fight48`, 360 frames a second at most, 3 runs each): the CPU's median frame
4.46, 4.34, 4.36 -> 4.02, 4.04, 4.02 ms, the whole frame's 4.84, 4.72, 4.74 -> 4.42, 4.45, 4.42 ms.

**Tried and taken out again** (no gain in the whole frame): an authored rig found by its model's pointer instead of its name (B3), and
the wet ground's lights worked out only in reach, their lines by the time gone by (B5: the "lights" phase fell from 0.22 to 0.11 ms,
the frame's CPU time and cycles did not move at all).

**Tests**: `flatpose_test.sh` reads the same on the old and the new build, every aim number too (18/4 on both: the four fail
without this change as well), `flatads_test.sh` sections d and e likewise (1/2 on both). With B3 and B5 still in: animsmooth 9/0,
agarmor 1 and 5 38/0 and 24/0, agrunt 80-82 and 298-300 all passed, mp_debugviz 9/0, agarms_seat 4/0, flatads whole 11/2 (those two).
On the final build: agrunt again, agarms_seat 4/0, ao_seat 43/0, toolgun_fire passed, mp_lagcomp 17/0 (16/1 once beside other games). `build_boundary_test.py` fails on three names
that are not this branch's (`gripfit::palmLaid`, `held::traceEntity`, `limbmodel::pieceOf`).
## perfopt_c: hitches found in the flat performance table's set C (branch agent/perfopt_c, 2026-12-25)

The table: `qvr-kit/perf_1225/table.md` (rows C1 to C9, each with its outcome). Rules: nothing to be seen or heard changes; a gain
is kept only when it is beyond the runs' spread.

- **Where a frame's time went, in every build** (`vr_framewatch.cpp`): the steps of `_Host_Frame` and the groups of
  `VR_HostFrameEnd`'s polls are timed. `vr_frame_steps [reset]` prints each step's average, longest and calls over 1 ms. A
  frame over 0.25 s in play (not in a load) prints `frame watch: a frame took N ms ...` with its steps and the main thread's
  cycles (few cycles: it stood waiting). New steps: `framewatch::step("name")` after the work it names.
- **The 16.8 s freeze** (seen once, `destruction`, about 05:40 on 12-25): not explained, not come back. Windows was making a
  restore point in those minutes (its shadow copy from 05:39:48, the point at 05:40:37); that is a coincidence in time, no proof.
  What could wait there and no longer can: the Blender link's and armour.txt's file dates (asked twice and once a second on the
  main thread, now on the pool: `files::StampAsk`, vr_filestamp.hpp), and the frame pacer's timer, which has a limit. Still without
  a limit: Reflex's sleep (a driver call). If it comes again the log names the step.
- **The instant replay's ring** (voice notes on, their default): one array of 30 s of rows was put straight again, every row
  moved, each time the frame rate rose. Now in blocks of 16 (`TimeRing`).
- **The haze's scene copy** (`vr_haze.cpp`): one per size and format, three kept. The view and a teleporter's view took the one copy
  from each other and made it anew, on hip2m5 every sixth frame.
- **Shaders made in play**: the see-through brush models' decal program is made in every load on the PC (it was only when a
  brush model spawned see-through; one that turns so in play froze a frame); DLSS' depth copy as DLSS starts.

Measured (Release with ThinLTO, 3440x1441, DLAA, before and after in turn, alone on the PC but where said): hip2m5 (3 pairs) 99th
percentile 6.05 to 5.36 ms, the GPU's 5.75 to 3.43; destruction (4 pairs) longest GPU frame 13.3 to 5.4-5.8 in three pairs, its
worst frame unchanged (14 to 15 ms, the first blast's); the recorders with an uneven frame rate (one run each, the PC shared): 89
frames over 1 ms in 32 s to none. One destruction run after the changes had a frame of 89.9 ms, cause not found.

Tried and taken back: the decals' buffers through the frame's own mapped memory (no gain). **Open**: C9, the wait at the start of the
headset's drawing (1.4 ms a frame in fight48, found: `GL_BeginRendering`, probably `glWaitSync` after the monitor's present); C4 and C5
not begun; C2's hand-overs are all needed.

## testclean: the list of known failing tests cleaned up (branch agent/testclean2, 2026-12-25)

`qvr-kit/NEXT_FAILS.md` is sorted now: the game's faults, chance, setup. A row went only after a pass on 6e9be98c4b (one run for a
steady one, four seeds or runs for one by chance). Each row says whether it was run that day.

Tests whose fault was the test itself:

- **In a lane** (`QVR_LANE`) 24 scripts read the tree's own game folder instead of the lane's; `settings_page_test.py` never runs in
  one, since run.ps1 puts a lane's config back before every game.
- **taa_attach, resets** started a Linux build only; they run through the kit's run.sh where there is none.
- **gles_render**: "drew" is the share of lit pixels, not the mean: e1m1's start is dark, and properly drawn. The 13 calls on the
  bound path (limit 10) are the game's and still fail.
- **sndloops**: no rain (its bed is a loop as well). **swingdrawn**: twice the time for a slow swing. **flatads** d: the model FOV
  is a player's setting, not a tunable. **vr_grass_slide_test**: always run on for its slide (a walk's 200 u/s is under 220).
- **agrunt_305**: a cell without a disarm gets up to 48 tries, not 16, before it counts as "never".
- Eight scripts with `tee /dev/stderr` lost their lines under a runner that reads both streams.
- The game's, small: the Weapon Studio had no group for the ammo screen's bezel (`wpnbez_`); it is under Ammo Screen.
## perfopt2_a: bodies lying in each other cost less (branch agent/perfopt2_a, 2026-12-25)

Two bodies whose ragdolls are made in each other pass through each other until they are clear (`ragdollsInside`). Every tick each such
pair asked Box3D for all the parts of its first body again, from the first part on. Where many die on one spot the pairs add up: about
60 of them after 45 kills. Now a body's parts are asked once for all its pairs, first the parts found in the other last time
(`RagdollPair::part`), and only until every pair is found (`pruneRagdollsInside`, `partIn`). The same pairs end on the same tick.

**Proof.** Old and new side by side on the same tick, 2,952 ticks of the kills scene: 123,177 pairs asked, 0 answers differed;
3,570 ms the old way, 759 ms the new. And `vr_bench_statetrace` (the server state's hash after every tick) of 50 kills at a
fixed frame and seed 7: all 3,750 ticks the same on the old and the new build, two runs each.

**Cost** (ThinLTO, flat, alone on the machine, 3 runs each, interleaved; 25 monsters killed one after another on one spot, medians and
range): the frame's p99 11.39 (11.34-11.56) -> 7.91 (7.88-7.97) ms, p95 8.85 -> 7.03, the worst 14.94 (14.87-15.20) -> 11.56
(11.40-11.84), the server's average share of a frame 0.69 -> 0.40. The median frame has no tick in it: 3.64 (3.63-3.64) -> 3.66 (3.65-3.66).
Kills spread over a level make few pairs and gain little.

**What a kill costs** (Release, a call tree without Tracy, other games running: for the shares only). Tracy's own cost made most of
the 2 to 5 ms a call that `T_Damage` showed: 30 calls for bodies gibbed in one frame take 7.7 ms without it. The test commands'
own work is 1 to 2 ms over a whole run; the 10 and 22 ms in `StartFrame` are the 32 cuts and 16 shot heads they ask for in one frame, which
play does not. At a cut the largest part is the ragdoll made there (`ragdollcutlimb`, 0.24 ms each).

**Open.** `fileexists` asks the disk for about 0.14 ms a missing file: a monster made in play costs 1 to 2 ms (`VR_Has4`), a lying
Arcane Dimensions melee weapon 0.2 ms (`VR_ADMelee_Model`). Answering `PF_fileexists` from the map load's listings
(`VR_FileCacheDerived`, as the limb models' late loads do) should take most of that; not tried.
## perfopt2_b: the armed enemies' bones laid on the job pool (branch agent/perfopt2_b, 2026-12-25)

Rows B2 and B3 of `qvr-kit/perf_1225/table.md`, second round. Nothing to be seen changes; no pose is made less often.

- **An armed humanoid's drawn pose in three steps** (`vr_rig2_armed.hpp`, was `rig2::liveArmed`): `armedBegin` (main thread, in
  the entities' order: its rig, its kneel, its feet's record claimed with `agfeet::claim`), `armedPose` (any thread: its bones,
  feet, kneel, arms and limits, from its own data alone), `armedDraw` (main thread, in order: the weapons carried by its
  hands, the counts, `drawLive`). `agarms::batchRun(others, then)` calls `then` right after each arms' solve on the thread
  that made it, and for `others` more whose arms are their last solve's (the far ones). Without jobs, or with the relink's
  recorder on, all three run in place as before.
- **What a step on the pool may touch**: its own `SkinWork` and its own feet's record. `agfeet::plant` and `drawnAt` find the
  record, they no longer make one: a caller claims it first, on the main thread.
- **The anchor on its hand** (`animsmooth::drawnPoints`, `once`): only the rows of the bones its vertex reads are made. The .mdl
  itself is not drawn, so the whole model's rows were made for one point.
- **`vr_agarms_pool_check [frames]`**: each pose the pool laid made again alone, from the same state in the same instant, and
  compared byte for byte, its feet's record too (Debug > Profiling and Memory). 0 of 69,235 differ (fight48 flat and in the
  headset's view, armed16, gore). It proves the pool against the main thread, not the new code against the old: next line.
- `vr_alias_rows_hash` takes in the batches' bones and swing rows. Two runs of one build often do not hash alike in fight48 (its
  fight goes one of several ways), so only equal hashes say something: two runs of the new build had an old run's hashes, bit
  for bit, in four windows of 2 s in a row (233,341 rows).

Measured (fight48, Release with ThinLTO, 3440x1441, three pairs in turn, alone on the PC): CPU median 4.42 3.84 3.83 to 4.11 3.62
3.59 ms, 99th percentile 8.42 7.68 7.65 to 8.25 7.52 7.46. armed16: the frame unchanged (3.37 to 3.38), its "client read" 0.09 less;
why the rest of its frame takes that back is not known. Not timed in the headset or on the Quest.

Tried and taken back (B2): one address test that ends the look-ups among the view's own entities (`view::gunPartSource`, `handOf`,
`attachmentGun`, `drawnAttachment`, `gunPartHand`) for every other model. Same answers (2.3 million models, 0 differ), but no gain
shown: one pair on a quiet PC 3.77 to 3.83, the others disturbed by a Quest build. Commit b98cbb6bea has it. What is left of B2 is
some twenty small steps, the largest (the smoothing's rows) 0.1 ms in fight48.

Not taken up: `vr_alias_jobs` (light, grid and transform run ahead) stays 0. It was measured slower on the Quest and level on
the PC (archive/ROUND26.md, aliaspool2). The first round's table said these already run on the pool; they do not.
## perfopt2_c: the flat table's set C, second round (branch agent/perfopt2_c, 2026-12-25)

No change to the game: profiling zones only. The numbers are in `qvr-kit/perf_1225/table.md`, rows C2, C4, C9 and B4, "round 2".

- **C9, the headset's 1.43 ms a frame at the start of its drawing**: it does not come back on the same scene (fight48), not even with
  the first round's own build, so the suspected `glWaitSync` could not be confirmed and stays. `GL_AcquireFrameResources` and
  `GL_BeginRendering` have a Tracy zone a step now. A guess only: the monitor was asleep that morning.
- **C2, single frames of 2.6 to 12 ms "at the GL to D3D hand-over"**: in r2m7 most are not the hand-over's. `-gldebug` makes GL's
  calls synchronous, and then the same frames stop in whatever the main thread is doing, "send entities" (no GL at all) too. What
  runs beside them is the navmesh's tile batches (`runObstacleBatch`, three monster sizes at once, 6 to 20 pool threads for 5 to
  20 ms). Seen beside each other at the same frames in run after run; why the batches stop the main thread is not known, and a run
  without any batch was not got (`vr_nav_props 0` leaves some).
- **Tried for C2 and taken out**: the pool's workers below normal priority on Windows as on the Quest; tried with settings only: 8
  workers, freed memory kept for a second or for good (`vr_heap_purge_delay`). None better than the spread from run to run, which is
  wide (8 stalls in one run with 8 workers, none in the next). **To try next**: `vr_nav.cpp` running one size's batch at a time on
  few threads; its landing frame is fixed (`vr_nav_job_frames`), so the batches must still be done by then.
- **C4, the opaque world's shading** (0.84 ms GPU in e1m1's walk): parallax 0.08 of it, carved decals nothing to be measured (one run
  each). Nothing found that keeps the picture; bump maps and dynamic lights were not measured.
- Reading a capture: a list of stalls cut at a number of rows hides the later frames of a noisy run. It did here once.

## agfeet4: armed humanoids' feet are planted only while they stand to fire (branch agent/agfeet4, 2026-12-25)

The author had only asked about the firing stance that slides ("The regular run/walk animations were fine"). agfeet2 and agfeet3 had
also changed the run (planted feet, strides, no crossing, a lower foot), and the legs looked as if they lagged behind the body. All
of that is out again.

- **When**: by the frames the body is drawn between (`agfeet::standing`, the table `agfeet::gaits`: each kind's run and walk frames),
  not by its speed. A walk's or a run's frame: no solve at all, the legs are the frame's own, sideways and turning back
  included. A stance's (firing, aiming, a reload, a swing): the feet are planted and step, as before.
- **From one to the other**: into a run the legs go back to the frame's with the frames' own blend. Out of a run the feet are planted
  where that blend leaves them, so nothing jumps. Easing the solve in over 0.1 s was tried: the feet slid 5 to 15 units/s meanwhile.
- In a stance a step keeps 4.5 units to its own side of the other foot. A run's last frame can put the feet down crossed (the knight's,
  2 to 4 units): one then steps out at once.
- Between two bursts the game shows a run's frame for a moment while the body goes on; the legs are that frame's there too.

Test 308 (`-Draw`): in a run's or a walk's frames (the walk's put on it by the test: an armed one fights in its run's alone) the leg bones as drawn must equal the frames' (`rig2::legsOff`), 0 may differ; in a stance a foot on
the floor slides 6 units/s at most and the feet are crossed for 5% of the time at most, not counting the 0.25 s after a run's frame. Acts alone
(`scratch4 n`): 6 only runs, 8 runs, fires near you and runs on, 9 fires and is moved towards you and then to its left. Repeatable with
`sv_random_seed` set before the map. `vr_agcam_fixed 1`: the camera's yaw is the world's.

Measured, all seven kinds, one run each (seed 7), the animation alone (`vr_agrunt_feet_step 0`) against this:

| units/s a foot on the floor slides | animation alone | now |
|---|---|---|
| firing | 35 to 63 | 0.1 to 2.1 |
| moved sideways at 60 in its aim | 50 to 78 | 0.5 to 1.4 |
| aiming, turning, reloading | | 0 to 2.2 |

The knights are still in the air for half a run: they go 90 to 160 units/s on frames made for a slower walk, and more steps would
be a patter (4 to 6 a second now).
Cost (`vr_agfeet_info`, Release with ThinLTO, three pairs in turn, medians, us a body): fight48 0.43 to 0.47, armed16 0.64 to 0.50,
single runs 0.42 to 0.78: level within the noise, though it steps 1.6 times as often. The leg's solve after it (`feetOnRig`) isn't in
that count and was not timed. `vr_agarms_pool_check`: 0 poses differ (fight48 flat, armed16 in the headset's view).
Pictures (before over after): `review/agfeet3/sideways.png`, `running.png`.
## gripgap: the hands left off or in what a headset holds (branch agent/gripgap, 2026-12-25)

The three grips "flatgrab" and "gripmodel" left open. Skin to drawn triangles in cm, thumb to little finger, then the palm (negative: in it).

- **A shambler's limb, force-grabbed**: 0.9 8.8 8.3 8.2 8.7, 2.1 -> 0.6 0.8 0.3 0.3 0.3, 0.1: an open hand laid on it. **An ogre's
  head**: 1.3 -4.7 -5.0 -4.8 -4.4, 0.9 -> 0.4 -0.4 -0.4 -0.4 -0.2, -0.2. **A scrag's**: fingers -4.2 to -3.0 -> -0.4 to -0.2. Three causes, in `grip::serverTake`:
  - What is caught arrives with its origin at the hand, any way round, often with its surface out of the seat's reach. Only limbs and
    small things were then brought to the palm by their surface; now everything a headset catches is, if it lies badly.
  - It is then tried rolled round the fist (seven ways), as a limb was, each way brought to the palm too; the best way is turned to lie flat.
    A roll costs a third of what it costs a thing taken by hand: it flew in any way round.
  - Of a jointed limb the seat could lie on *another* part, where that one lay over the held part, with a good mark (5.8 of 7); the
    joint then opened and the hand stood 3 to 12 cm off. A caught thing is laid on its held part only (`gripfit::seat`'s `ownOnly`).
- **The large crate**: the body holds the crate (1.26 m) before the chest, and a hand on its far side stays where it holds it; that
  is up to 48 cm further from the shoulder than the arm is long, already stretched to 1.5. Neither the arm's length nor the hold is wrong, and
  the hold cannot be let go for it ("gripprops"). So the *drawn* hand goes along the crate, round an edge if need be, to the nearest
  place its arm reaches, turned flat on the side and rested on the boards as drawn (`vr_handslide.hpp`, `slideOnHeld`):
  the arm's gap 45.6 to 47.6 cm -> 0.0, the skin -0.4 to -0.2. Only things over 40 cm, only in a headset, never while the controller itself is
  past the arm's reach. Drawing only: the hold, the throw and the server's points are as they were.

**Tests**: `carry/grip_caught_test.py` 40/1 -> 41/0 (new: `--seeds n`, more ways of lying; `--ways vr --only limb: --seeds 4` 48/0); the flat
screen's two ways the same to 0.3 cm but for scraps that differ from run to run. New `carry/grip_reach_test.py` 9/0: the arm's gap, the skin and the step a
frame (2.3 cm at most) of both crates at five distances. `carry/grip_scan_test.py` (30 grabs, seed 1427) 13/0, every head and the crate grab
for grab the same. `vr_grip_contacts` prints each arm's gap too.

**Cost**: a catch's seats, once as it is caught (PC, Release, 41 things): median 0.28 -> 0.71 ms, the most 1.2 -> 2.4 ms; not measured on a Quest.

**Left**: when the other hand is pulled off a large crate, the hand that keeps it is drawn 4 to 8 cm off it until it moves (its slack,
"gripmodel"'s design; the same before). The slid hand's thumb is not fitted by itself.
## questperf2: the Quest library compiled with a profile (branch agent/questperf2, 2026-12-25)

The Quest's release library is compiled with `Android/quakevr.profdata`, a count of what ran on a Quest 3 in the hub, e1m1 and three of
AD's largest fights (clang's `-fprofile-use`). Nothing else in the build changes: no CPU target, the stack protector on, floating point as
it was. How it works, how to make the file again (`Android/make_profile.py`, about 10 minutes with the headset), what a missing or old one
does (a warning): ANDROID_RELEASE.md, "The profile". `QVR_ANDROID_PROFILE=off` builds without. The PC's builds are not touched.

Main thread, ms a frame, without -> with, Quest 3, 72 Hz, not worn, the player's preset; medians of 3 launches each in the maps of the
profile, of 2 each (the final sources) in three maps it never saw; "fight": every monster awake.

| | calm | fight |
|---|---|---|
| ad_magna | 13.6 -> 11.1 | 21.8 -> 15.8 |
| ad_sepulcher | 11.3 -> 9.6 | 20.0 -> 15.3 |
| ad_tears | 12.2 -> 9.9 | 68.5 -> 56.7 |
| e1m1 | 7.8 -> 7.2 | 8.3 -> 7.7 |
| the hub (start, bridge) | 8.3 -> 7.8, 8.8 -> 7.9 | |
| hip2m5 (not in the profile) | 9.5 -> 8.2 | 11.2 -> 9.0 |
| e2m6 (not in the profile) | 8.5 -> 7.9 | 9.8 -> 8.5 |
| ad_swampy (not in the profile) | 14.2 -> 11.1 | 48.2 -> 33.7 |

The same results: `vr_snd_test golden`'s five mixes are bit-identical between the two builds on the headset, `vr_simd_test` 62976/0 in both. (No
such check exists for a whole fight there: it runs in real time. `vr_nav_hash` differs between two launches of one build.) `vr_snd_test` fails 2 of
42 on the Quest in both builds (the ITD's side, the full band's brightness ahead): open.

Tried and left out: `-mtune=cortex-a78c` alone (-5% to +3%, no direction); the listed movers' boxes kept side by side for `findradiusmoving` (PC,
ad_tears: 5.4 -> 1.2 ms a tick; nothing beyond the spread on the Quest); Detour's search ended once out of nodes (the same paths, no faster).

**What holds AD's largest fights on the Quest** (the table: `qvr-kit/perf_1225/quest.md`): the main thread. In ad_tears a server tick costs 12-15 ms for
13.9 ms of game, so each frame runs the most ticks allowed (3) and the game runs slow. Of the monsters' path searches there (2.4 ms a tick) most
are whole searches that run to Detour's limit of 4,096 nodes without reaching the foe (PC: 465 of 630).

## coopsync: a joined player sees the armed enemies' heads, tanks and packs as the host does (branch agent/coopsync, 2026-12-25)

**The network version is 78** (77 in betas 13, 14 and 15; they can't join a 78 game, nor 78 theirs; both sides say so): a joined player's enemies looked where their frames had them, and the tanks and packs
on their backs trailed behind (agpose sent neither). Neither can be worked out from what 77 sends: a humanoid's enemy isn't sent, nor how
long ago it saw him, nor whose back a pack is on; and a tank's place comes from the host's own settings.

- **The heads**: the weapon's number `w` in `QVR_SVC_ARMPOSE` written as `~w` (negative) says that two bytes end the message: whole degrees to
  its left and up. The server holds each until it is more than 0.75 of a degree off (`aglookSend`), so a target that stands still costs
  nothing; the views ease it as before. The host's own view reads it from the message too: `vr_aglook.hpp`, its way round the message, is gone.
- **The tanks and packs**: their place on the wearer's chest bone goes with the thing's own update (`U_QVR_HOSE`: a wearer `w` written as
  `~w`, then 11 bytes; gun -1 for a pack). It doesn't change while the thing is worn, so the snapshots carry it once. `adtank::wornRest`
  is the one place that says it, for the host's view and the wire. The client lays them on its own drawn bone (`relinkWorn`), as the host does.
- **Demos**: neither mark was ever written before 78, so older demos read as they did (no looks, the tanks by the old way).

Measured by `mp_test.py armsync` (new, in the suite): seven armed enemies of all six kinds, three with flamethrowers, fight two players in
vrtesthall for 8 s while B walks from side to side; both games log what they draw (`vr_mp_armlog`, Debug > Network: Log Armed Enemies as
Drawn) and B's is compared with the host's at the same moment of game time.

| B against the host (the seven enemies' lowest to highest) | before, 12 runs | after, 13 runs |
|---|---|---|
| a head, on average | 11.5 to 40 degrees | 0.0 to 2.2 |
| a head, 95th percentile | 21.5 to 108 degrees | 0.1 to 11.3 |
| a tank on its back, 95th percentile (3 and 4 runs) | 1.7 to 2.9 units | 0.01 |
| a pack on its back, 95th percentile (3 and 4 runs) | 2.7 to 7.7 units | 0.01 |

The test's limits for the heads are 4 and 16 degrees: the build before fails all 14 checks of the heads and the worn things by a wide margin.
No moment is left out, but the two pictures' distance in time is taken out, a second at a time, from the bodies' yaw (`armsync_shifts`): a
frame of about 0.1 s sets the two clocks up to 0.1 s apart, and they take seconds to come together. (Why so long wasn't looked for.)

**Those long frames aren't this change's.** The build before against this one, six pairs in turn, alone on the machine, each frame logged
in both games (`vr_frame_log`): none over 50 ms in 27,045 host and 28,150 client frames; the host's 99th percentile 5.0 to 12.1 ms before, 4.3 to 10.3
after (its longest step `SV_Physics` itself, in both), the client's 2.5 to 3.2 and 2.6 to 3.1. Beside other games both builds have them, up to 128 and 142 ms:
nearly all in `screen` (the wait for the GPU and the display).

Bandwidth (`mp_armed`, two runs each, six armed grunts): B's link down in the fight 17.7 and 25.4 KB/s before, 17.2 and 17.4 after; a pose's
entry 16.9 and 17.8 bytes before, 16.2 and 15.1 after: the fight decides, no cost shows. Idle 5.9 and 7.2 before, 6.2 and 6.1 after. `mp_loss` is over its
budget on the link **up** (the player's own body), which this doesn't touch.

`vr_physics_spawn <class> <distance> <left> <weapon>`: an armed humanoid with that weapon. The two format changes that waited in
BACKLOG.md for this version follow.

### A key press is never lost online (the author, 2026-12-22)

A key's impulse and a kick went up with their move, which is sent three times: with three packets in a row lost they were gone. Now a move's
presses (its impulse with a tracked foot's strike, and a tap of fire, jump or the off hand's fire) are a small record of their own in
`QVR_CLC_MOVES` (`netmove::Press`, the count byte's top bit), in every packet until the server acknowledged one that carried it. Each has a
number on its connection, so the server runs it once: with its move, or if that never came with the first move after it (`runMove`).
Without a press nothing is added; a key takes 6 bytes or so a packet for a round trip.

- **A level change** keeps both sides' numbers: a press lost as the level changes is done on the next one, one already done isn't done again.
  The server no longer drops a remote player's waiting impulses while he joins the next level.
- **A reconnect** starts from 1 (`clientConnected`, `serverReset`): presses of the connection that ended are forgotten.
- At most 32 wait for their acknowledgement; past that his impulses wait in his own queue.
- **Two taps** of the same button lost in the same gap are one when it ends (the buttons are a state, not impulses).

`mp_test.py presses` (new, in the suite; `mp_proxy.py` drops the packet with the press and the next ones): gaps of 3, 5 and 10, two presses in one
gap, the kick key, a tap of jump, the level change and the reconnect both ways. With 20 packets lost around each of 8 presses: 0 done before,
8 after. `netcmds` now wants all 40 of its impulses at 10% loss.

### The body's sway goes up once (the author, 2026-12-22)

A walking headset player's packet was mostly his gear: as the body sways, each holstered gun, each sheath, each holster's point and the pouches
got a new place in every move (some 85 of 117 bytes, the delta's masks included). A copy didn't use most of it: it hangs the guns and sheaths on
its own body, from the owner's calibration (`solveBotGear`). So those places aren't sent any more. The six holsters' points still go (the server
takes a holster's place from them), side by side in the delta, as do the pouches and the wrist's gadget.

- **A flat-screen player's hip sheaths** are still sent: they ride his thighs, which the calibration can't tell (`VrDrawnGear::placed`).
- **A copy without a body** (his body mode 0, or a hand not drawn) hangs them at the holsters' points as sent.
- What the server sends the other players keeps its layout, so old demos read as before.
- `vr_mp_holsters_on_body` and its Debug row are gone: with 0 there would be no places to draw them at.

| | before | after |
|---|---|---|
| B's upload at 10% loss, walking forth and back 8 s (`mp_loss`), B/s | 10,008 to 10,440 (3 runs) | 6,696 to 7,992 (7 runs) |
| Worn weapon at A against B's own (`cosmetics`), units | 0.23 | 0.23 |
| ... with B's body mode 0 | 0.23 | 0.20 |
| Headset player's guns and sheaths, standing (`holstersync`), m of the body | 0.041 and 0.002 | 0.041 and 0.002 |
| ... walking (`holstersway`, two clients' samples a moment apart), m | 0.063 to 0.084 | 0.044 to 0.103 |
| Flat-screen player walking, his hip pieces' median, m (chest 0.002) | 0.045 to 0.069 | 0.048 to 0.077 |

The walking rows are the owner's own hip gear swinging on his drawn hips (known: `holstersway`'s text); the copy's pieces stay within 5 mm on
its hips on both builds. `holstersway` allows 10 cm and went 3 mm over it once in three runs.

`mp_loss` took B's rate from one second (74 packets), a part of it at a wall: 9.6 to 12.2 KB/s from run to run on one build. It now takes 8 s of
walking forth and back. The 13 to 16 KB/s noted on 2026-12-22 did not come back on today's build before the change.
## nearboxes: the search for things moving near a weapon reads fewer edicts (branch agent/nearboxes, 2026-12-25)

An armed enemy's weapon asks several times a second whether something flies near it (`findradiusmoving`, `movernear`). Each search read
every listed possible mover, about 540 edicts in ad_tears, pages apart in memory. Now each one's box, as last linked, is kept beside the
list (`MoverBox`, vr_findradius.cpp) and an edict whose box is outside the sphere's is not read. A dirty edict's box is everything; the
first search of a server frame reads them all. questperf2 left this out: it gave nothing beyond the spread on the Quest.

**Cost** (PC, ThinLTO, flat, 360 frames a second at most, alone on the machine, interleaved pairs, medians and [least-most], ms; ad_tears
with all 675 monsters awake, 16 s; 3 pairs each):

| | frame CPU median | p95 | p99 | a server tick |
|---|---|---|---|---|
| ad_tears, old | 3.73 [3.72-3.81] | 14.34 [14.17-14.47] | 18.22 [17.97-18.92] | 8.94 [8.88-9.02] |
| ad_tears, new | 3.82 [3.72-3.88] | 13.64 [13.47-13.69] | 17.06 [16.91-17.08] | 8.38 [8.22-8.43] |
| fight48, old | 3.85 [3.56-3.86] | 7.44 [6.76-7.45] | 8.73 [7.70-8.78] | 2.33 [2.15-2.36] |
| fight48, new | 3.85 [3.84-3.86] | 7.40 [7.38-7.44] | 8.65 [8.65-8.74] | 2.32 [2.32-2.34] |
| e1m1, walked, old | 2.92 [2.91-2.94] | 4.11 [4.11-4.13] | 4.57 [4.55-4.60] | 0.73 [0.70-0.76] |
| e1m1, walked, new | 2.92 [2.92-2.93] | 4.10 [4.09-4.11] | 4.55 [4.54-4.59] | 0.71 [0.70-0.71] |

(fight48's first old run is the odd one. Two more pairs there were disturbed by something else on the machine, p99 14 to 39 ms on
both sides, and are left out; their ticks: 2.50 and 2.39 old, 2.46 and 2.40 new.)

The gain is in the frames that hold a tick (one in five at 360 a second); the median frame has none. The search itself, over those 16 s:
1.10 and 1.29 -> 0.50 ms a tick.

**Not the 5.4 -> 1.2 ms a tick questperf2 wrote.** That was the search's own counter in the 2 s after every monster is woken, when it is
asked most (550 to 690 times a tick, 413 over the 16 s), in the quick build, beside other workers' games and builds. The same script alone on
the machine: 2.97 in the quick build, 2.26 and 2.36 with ThinLTO, 0.61 and 0.88 with the boxes. The rest was the shared machine: 10 us a
search against 4, as nearly all of a search's time is cache misses.

**The same answers.** `vr_bench_statetrace` (the server state's hash after every tick), old against new: ad_tears all awake, 1,152 ticks, two
runs each, all the same; armed16, 1,440 ticks, the same but for the first old run, which began otherwise (its state differs at tick 0 from
the second old run too). fight48 cannot be compared to its end: two runs of the old build part at tick 913, or 1,099 with
`vr_jobs_parallel 0` (one severed piece's box); old and new are the same up to there or later. `vr_findradius_movercheck 1`, each search
against the walk on the same tick: 0 differences in fight48, armed16 (whole fights) and ad_tears (100 ticks, twice).
Leg bones in a run's and a walk's frames: 0 of 6718 frames differ. Pictures of a running grunt and knight: 0 pixels differ (333 pictures).
Within 0.1 s of a change between a run and a stance a foot goes at most 8 to 42 units in a frame against its body, by kind, as the
animation alone does (the knight 31.5 to its 29.8; 99th percentile 4.7 to 8.0 against 4.7 to 6.9). `vr_agarms_pool_check`: 0 poses
differ (fight48 flat, armed16 in the headset's view). Not timed: less work than before.

Clips (original, 6e9be98c4b, this): `review/agfeet3/clips`.

### agfeet4, calmer steps (2026-12-25)

The author on the steps above: "the only issue is that the steps are too frequent, I would prefer less frequent steps, otherwise it
looks like tip-toeing", and of the ogre "steps are too small and too frequent". Of three versions in clips they picked the middle one,
CALMER, in all four, with "the leg spread a tiny tiny bit less wide, but very little".

What a firing body does (`vr_agfeet_info`: by kind, s in its stance, units/s, steps/s, units and s a step): in a fight left to itself it
goes about 32 units/s, half to three quarters of the time at 25 to 35, and mostly **sideways**, about 90 degrees off its facing. A run's
frame breaks the stance every 0.7 to 2 s, so most stances have two or three steps.

`agfeet::plant` now:
- a step takes `vr_agrunt_feet_step` (0.4 s now, a grunt's; the ogre's 0.45, by its leg) and less only for a body faster than its legs reach
  (0.2 at least) or to uncross the feet;
- a foot lands ahead of its **hip** along the body's way and stands until its body is well past it, its heel up behind by 3.5 units at most, a leg
  at 98% of its length at most;
- the foot whose time comes first steps, early enough that the other can follow;
- a body going sideways opens with its leading foot and the other closes up to it: they never pass each other. (The trailing one went
  first at the start, had no room and stepped again at once: a third of all steps.);
- a landing keeps 4.5 units to its own side of the other foot, both as it lands and as its body has turned on over it;
- on the spot it steps at 38 degrees (it was 20) and lands turned on by up to 26;
- `wideFrom`, `wideCut`: of a landing's distance to the other foot, what is over 26 units (a grunt's) is 27% shorter: the author's tweak.

| fight left to itself | steps/s before | now | units a step | s a step |
|---|---|---|---|---|
| grunt | 5.9 | 3.1 | 13.6, now 24 | 0.22, now 0.37 |
| ogre | 5.5 | 3.3 | 15.1, now 28 | 0.23, now 0.43 |

Pushed along at 58 to 70 units/s the grunt went from 8.4 to 4.7, the ogre from 8.4 to 4.0. A third of the old rate, which was the aim, is out of reach at these
speeds: sideways a foot can only close up to the other, about 20 units of ground for a pair of steps. A longer step (0.52 s, CALMEST) gave
3.0 and 2.6 in a fight.

Feet apart in a stance (units, all four of the acts; CALMER as in the clips, and now): the grunt's widest 41.1 and 37.1, 95th percentile
35.7 and 33.2; the ogre's 45.8 and 42.2, 39.5 and 37.5. The medians hardly change (17.0 and 16.7; 22.9 and 23.0).

308's acts alone, by `scratch4`: 10 a fight left to itself, you going from side to side; 11 you run round it at 50 degrees/s. In all of 308 a kind may
take 5 steps/s at most while it fires (the old steps: 5.2 to 7.2).
