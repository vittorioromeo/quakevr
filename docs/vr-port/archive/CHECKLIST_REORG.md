# Checklist sort: two sessions (cltidy3, 2026-12-04)

His ask: "tidy up my checklist, ensure every items is easily testable and organized, so that I can do both flatscreen
and VR testing sessions". 239 item lines (94 in [New], a later ship's hose line among them) down to 232: the Flat-screen session 107, the VR session 125.
His ticks and voice notes were read from his checkout (read only).

**Summary to pass on:** the checklist is now two sessions. The menu's new **Session** row (Checklist page, under Expand
All; flat-screen menu too) steps All / Flat-screen / VR. Flat-screen (sections 1-7) holds every "Flat-screen:" and
"Flat-screen or VR:" line: try them at the desk with `-flatscreenmode`. VR (8-15) holds the headset-only lines,
Quest standalone last. Every line has a Test scene (21 new ones), the [New] section is sorted and empty, nothing
was retired (no ticked line), the 14 voice-noted or failed lines are word for word.

## Sections (after; before)

Before: New (93); 1. Installer, start-up and platforms (16); 2. Quest standalone (17); 3. Menus and interface (2);
4. VR body, locomotion and climbing (8); 5. Weapons and reloading (4); 6. Melee, bayonets and embedded blades (4);
7. Armed humanoids, ragdolls and physics (0); 8. Arcane Dimensions (9); 9. Quoth (5); 10. Survival Arena (11);
11. Multiplayer and splitscreen (59); 12. Rig Studio and Pose Studio (10); 13. Toolgun, recording and dev tools (0).

After, `# Session: Flat-screen`: 1. Installer and start-up (10); 2. Menus and settings (4); 3. Weapons, items and the
toolgun (9); 4. Movement, swimming and ropes (5); 5. Enemies, props, gore and mods (29: gear looks, armed humanoids, props, hurt
and gore, AD's knights, Quoth, the Arena's waves and Budget Director); 6. Rig Studio and the other studios (7);
7. Multiplayer and splitscreen (43). `# Session: VR`: 8. Start-up, calibration and menus (8); 9. Body, locomotion and
climbing (13); 10. Weapons and reloading (17); 11. Melee, bayonets and embedded blades (11); 12. Enemies, props and
gore (8); 13. Multiplayer and splitscreen (33); 14. Pose Studio and Rig Studio (11); 15. Quest standalone (24).

Moved to the Flat-screen session with a "Flat-screen:" or "Flat-screen or VR:" prefix (either mode, nothing a headset
alone shows): the desk-only installer lines (shortcuts, Set up the game, AD patch, relight, reliefs, names, collision
cache, Quoth's Setup box), the start-up trace, the barrel kill, enforcer laser burns, AD flames, Copper gore, the Rogue
statue, AD wood, infighting, AD's knights in fights and in the studios, Quoth's levels, the Arena's waves and director,
Multiplayer's menus and port check, mp_local.ps1's windows, Drawn Near Me, Show Disarm Volumes, bot blood, bot skill,
navmesh bots, the lift bot. Kept in VR (hands or feel): props thrown by hand, gun jolts, the Arena's feel and wave
editor, the other player's hands and gear, Pose Studio.

## Retired (0)

No ticked line matches a current one. Kept word for word: the 12 voice-noted lines (VR console; Arm-Swing Sprint x3;
the ropes hall climb; nailgun pouch x2; heavy revolver x2; sword held by the blade; nailgun bayonet eject; dropping
blades) and the 2 failed ones (lying on the back; the bayonet shotgun held by the pump).

## Merged (11) and dropped (1)

- Save Default twice (New) into "press Save Default twice ... Save My Settings as Defaults".
- Next Run panel: no recap lines, rows apart (New) into the panel on its slab.
- "put a bayonet on the shotgun, hold it by the pump ... stab a grunt" (New) into the failed pump line (same flow).
- The lying nailgun's magazine knocked out by a held magazine, and pushed back in (two New lines): one line.
- Loose bayonets thrown: at the wall (clink), into a grunt (hurts), point first (a blade, takes a head), grabbed again
  while stuck: four New lines in one.
- Splitscreen VR + desk: each seat's holster zones (New) into the desk seat's own settings line.
- Remote client physgun: wrist turn, ladder rail (New) into "in a game you joined, take the toolgun".
- Flat swimming: jump at a low ledge or rope from the surface (New) into the vrtesthall pool line.
- Throw a crate or brick at a grunt's face: teeth (New) into "throw a crate or a brick at a grunt: hurts, head hit".
- Dropped: the Arena Budget Director's intro line (it had no check of its own): it is the sub-heading now; its six
  "- ..." lines are whole lines.

Split (3 into 8): AD's death guard and crossbow knight (frozen look; fights and replacements; limbs; ad_azad and
ad_tears load), the enforcer laser / AD flames line, the deathmatch axe bot (two-handed swings; your steadied gun).

## Scenes

New (21): ropes_rocket, ropecut_throw, bayonet_throw, physgun_crate, mp_coop_props, mp_coop_pool, env_damage,
barrel_kill, throw_props, walljump_ents, infight_armed, walkover_guns, flat_stow_ammo, mp_coop_enforcer, holster_ammo,
mp_dm_axe, mp_coop_agrunt, flat_melee_set, ad_knights_fight, split_explobox, rogue_r1m1. Changed: lying_gun_hands
(nails and shells given), embed_stab (a nailgun and a bayonet beside you). Replaced: {test:none}, the
`vr_systems_test 43/52/60` and `vr_agrunt_test 50` tags and 15 missing scene files (sysauditb2, mp_prefs,
mp_predictslide, mp_flatswim, mp_disarm, toolsync_split_test, pool_ladder, vr_flatwater_test, bladeprop, holster_ammo,
sysitems_*, vr_walljump_ent_test, vr_climbable_test).

Still without a scene that puts him there: Copper (Select Campaign; no scene for its maps), the Dimension of the
Machine rope (loads vrropes to compare), the weapon-keyed button (map unknown), the Rogue statue (loads r1m1; the
statue's spot not checked).

# Checklist reorganisation (2026-11-13)

`quakevr/checklist.txt`: 126 lines down to 79 (none ticked, one failed), in 12 sections by mode and subject plus the
empty `[New: not yet sorted]`. His ticks (`checklist_ticks.txt`) and the 14 voice notes of 2026-11-12 (`notes/NOTES.md`)
were read from his checkout; nothing there was written.

## Sections

Flat-screen first (what he tries at the desk; lines for either mode that test as well there: menus, presets, monster
AI and navigation), then VR:

1. Flat-screen: weapons and hands (3)
2. Flat-screen: setup, menus and the Map Library (11)
3. Flat-screen: presets and gore settings (5)
4. Flat-screen: monsters and AI (5)
5. Flat-screen: navigation and teleporters (12)
6. VR: body and gear (1)
7. VR: melee and embedded blades (12)
8. VR: weapons and grips (9)
9. VR: physics, bodies and gore (2)
10. VR: the hub (1)
11. VR: Survival Arena (12)
12. VR: recording and dev tools (6)

66 lines kept their exact text (their marks stay) and moved to a new section; 12 were reworded or split (all were
untested, so no mark was lost). The one failed line ("Stab a grunt deep and hold the sword...") keeps its text and its
Fail mark: his three notes on it (hand far from the handle, Blade Hold Strength) were answered by the later embed_handle
lines, so it is worth a retry; press Pass if it now holds.

## Removed (59)

### Ticked, retired (45)

Every ticked line is retired. Six had voice notes "under the cursor"; each note was about something a later ship did
(the note is named with the line that answers it):

- Skewer a gib on the sword and throw it hard flat at a wall (side on, so the blade's flat meets it): ... (ticked, no voice note)
- Hold the laser cannon with Immersive reloading and fire until no cells are left: its coiled cord sho... (ticked, no voice note)
- Flat-screen: Open the menu, Locomotion > Desktop Screen Play > Flat Keys. Press Enter on Drop, press... (ticked, no voice note)
- Lie down and crawl with your arms: a hand drags you only when its knuckles are on the floor (Arm Cra... (ticked, no voice note)
- Lying Down Below goes up to 48: try 26-30 (on all fours) and see you lie down without lying flat; ge... (ticked, no voice note)
- Crawl into the 40-high tunnel lying down and get up: only to a crouch (with Lowest Crouched Height 4... (ticked, no voice note)
- Lie down, crawl into the 20-high vent ahead and get up for real inside it: you stay lying and can't ... (ticked, no voice note)
- Get hurt with your hands near your face: your blood streams, splashes and drips still show right at ... (ticked, no voice note)
- Skewer a gib or a head on the sword, then snap turn, turn smoothly with the stick and walk: it stays... (ticked, no voice note)
- Pull a stuck blade along its axis: it slides (harder the deeper) and comes out 1:1, hand and blade g... (ticked, no voice note)
- Open your hand: the blade stays in, bleeding; grip it: back on the same axis, no ghost hand; force g... (ticked; notes 11-12 20:00/20:01 (hand pose wrong on a stuck blade's handle): addressed by the embed_handle lines (Grip the handle ... exactly as it holds that sword))
- Kill a grunt with the blade held: you keep it, a slow pull carries the corpse (overhead on a sword, ... (ticked, no voice note)
- Stab hard: the grunt staggers about 2.5 s and pulling drags it, deep and two-handed it's off balance... (ticked, no voice note)
- A wound with a blade in it bleeds: sliding the blade makes flesh sounds and spurts every 3 cm, live ... (ticked, no voice note)
- Kill a grunt messily, stab a gib or its head tip first: it rides the blade (up to 3), the blade heav... (ticked; notes 11-12 20:04 (handle grab lifts 4-5x the hand): addressed by "Hold a sword left in a dead grunt ... by its handle")
- An axe swing that cuts off a head or limb keeps it on the axe at the cut (it adds a little weight); ... (ticked, no voice note)
- Throw a sword into a grunt: it bleeds; kill it and the blade rides the corpse; gib it or cut off tha... (ticked; note 11-12 20:05 (running throw gibs): addressed by "Run at a grunt and throw the knight's sword ... it dies whole")
- Stab a crate hard with the sword, or swing the axe hard into a barrel: the blade stays in. Holding i... (ticked, no voice note)
- Run into a grunt with a held stab: the blade pushes back and you stop in front of it instead of runn... (ticked, no voice note)
- Stab a grunt and keep holding while it goes active ragdoll: the grip holds (Blade Hold Strength x1; ... (ticked, no voice note)
- Cut a limb or head off onto the blade, then punch it or strike it with the other hand's weapon: it b... (ticked, no voice note)
- Swing and chop an axe or sword at a grunt's chest and shoulders: it dies without losing its head; a ... (ticked, no voice note)
- Swing the axe hard into a dead grunt's ragdoll: the axe stays in it (grab it back out) instead of th... (ticked, no voice note)
- Chop and slash with the Super Axe's blade: the blows land as the head (and stay in when hard enough)... (ticked, no voice note)
- Stab the training dummy with the sword and chop the axe into a grunt so they stay in, then pull them... (ticked; note 11-12 20:13 (super axe blade defaults): addressed by "The super axe's blade shape ... are now your tuned defaults")
- In VR, force grab a brick or a gib: the beam starts from your palm, and the thing stops tumbling as ... (ticked, no voice note)
- Neck snap standing and on a lifted body: it goes limp, still held. Leg grabs: pull one down by the s... (ticked; note 11-12 20:15 (grenade fuse on a force grab): addressed by the grenade force-grab fuse line)
- Punch e1m1's shootable secret door by the Quad (and any wall you punch going south or west): the fis... (ticked; notes 11-12 20:24 (pouch and torch with armour) and 20:19 (SSG torch, shells): addressed by the armour and super shotgun lines)
- Flat-screen or VR: kick or drop the crate (not a hand throw) hard into the lit wall torch: it falls ... (ticked, no voice note)
- Flat-screen or VR: shoot a grunt or a corpse from point blank (crouched over it, or with the gun rig... (ticked, no voice note)
- Flat-screen or VR: a grunt hanging from a ledge (vrclimb, shove one off the long ledge) kicks and wi... (ticked, no voice note)
- Flat-screen or VR: play a stretch of e1m1 and e4m7 with Monsters Find Their Way on (the default), th... (ticked, no voice note)
- Flat-screen or VR: stand on the arena's dais and let walkers come at you from the floor: they should... (ticked, no voice note)
- Flat-screen or VR: let the pack of twelve knights and dogs come at you on the arena's dais with noth... (ticked, no voice note)
- Flat-screen or VR: stand on one of the arena's corner towers with Monsters Find Their Way on: walker... (ticked, no voice note)
- Flat-screen or VR: stand on the arena's dais with Monsters Find Their Way on: the knights come round... (ticked, no voice note)
- Flat-screen or VR: a knight on a ledge above you walks off its edge and drops down to reach you inst... (ticked, no voice note)
- Flat-screen or VR, experimental, off by default: with vr_nav_lifts 1 and vr_nav_plat_monsters 1, a k... (ticked, no voice note)
- Shove an enforcer or an ogre backwards off a ledge (Vrtesthall's platform): it should grab the lip w... (ticked, no voice note)
- Flat-screen or VR: shove a grunt standing at the very edge of a step or platform (its feet over the ... (ticked, no voice note)
- Monsters chasing you through a teleporter set in a wall line up in front of its opening, then walk s... (ticked, no voice note)
- Grunts that see you through one of vrteleporters' paired gates walk through the gate after you betwe... (ticked, no voice note)
- With vr_nav_debug 2 (Debug), a monster's path through a teleporter shows: yellow to the trigger's mi... (ticked, no voice note)
- Flat-screen or VR: armed humanoids with a gun and a melee weapon (the Gun and Melee Weapon chance, f... (ticked, no voice note)
- Flat-screen or VR: fire the grenade launcher and let an ogre lob at you: each grenade fizzes and tic... (ticked, no voice note)

### Duplicates and superseded (3)

- "Monsters now ride lifts and plats by default (vr_nav_lifts, vr_nav_plat_monsters on)...": the same as the e1m1 lift
  line (nav_lift), which now says the lift links are on by default (both tunables default 1).
- "Flat-screen or VR: let a grunt see you, then slip out of its sight and keep going: it walks to where it last saw
  you...": superseded by the later, fuller "run round a corner out of a hunting grunt's sight" line (nav_trail).
- "Map library: pick a Quaddicted map (e.g. ne_ruins)...": merged into "in the Map Library, pick a few Quaddicted
  maps..." (one line for the screenshot in the details pane).

### Reworded (the old text removed, 11 lines)

- The armour pouch/torch line: the rows' real names and place (Advanced VR Options > Weapons > Reloading > X With
  Armour, Flashlight > Forward With Armour); the old "Ammo Pouch X With Armour ... (VR Settings)" names no row.
- Gore Preset Minimal: "VR Settings > Gore" is "Advanced VR Options > Gore" (the Gore Preset row's page).
- The drips + arena line split in two (drips: waterdrips; arena waves: arena_run).
- The e1m1 lift line: says the lift links are on by default (merged duplicate).
- "Flat middle-mouse menu" x2 -> "Flat-screen: in the middle-mouse menu ..." (the format's prefix).
- "Show Navmesh draws ... on a flat screen" -> "Flat-screen: Show Navmesh (Debug) ...".
- The armed grunt fetch, crate-by-the-gate and hunting-monster-through-a-teleporter lines: "Flat-screen or VR:" added
  (they sit in the Flat-screen sections).
- The Quaddicted screenshot lines merged (above).

No line named a setting that is gone: every menu row and cvar named in the kept lines exists (checked against
menu_paths.txt and the sources; vr_nav_gate_marker and vr_nav_tele_approach were already out).

## Test buttons

62 of 79 lines have a Test (39 scenes); `vr_scenario validate`: 136 files, 0 with errors, 62 tags, 0 missing; every
tagged scene run headless (`vr_scenario runall quit <the 39>`): 39 OK after the fixes below.

New scenes (8): `nav_startmat` (the test hall's back wall, a fists grunt and an axe grunt), `agrunt_fetch` (a shotgun
grunt, a nailgun lying near it), `gore_presets` (three grunts, shotgun and sword, notarget), `nav_tele_crate` (you in
vrteleporters' room U, an idle grunt beyond the gate with the map's crate between, light forced on so it can glimpse
you), `nav_tele_ogre` (an ogre and a shambler beyond vrteleporters' gates), `armour_gear` (yellow armour, X With Armour
3, Forward With Armour 0.03, put back at End Test), `embed_tele` (the knight's sword, a grunt beyond the room U gate),
`hub_classic` (the hub's pavilion facing the Classic Quake board).

Reused on new lines: dagger (flat middle-mouse menu x2), superaxe_blade (tuned defaults), waterdrips, arena_run (waves,
groups, quick kills), rag_hang (ledge grab), nav_trail (hunting grunt hears a shot).

Fixed (6 scenes failed `runall` with "placed in a wall"):
- nav_trail, stealth_noise: no `start`, so a run after another e1m1 scene placed by the previous yaw: `start 480 -352 88
  90` (e1m1's start).
- nav_tele_metric, nav_tele_oneway: `start -32 2000 -29` was 155 units above the floor (the player dropped, the spawns'
  points were in the wall 169 ahead): start on the floor, spawns within the free space (the teletest/reachtest moves
  them anyway).
- nav_tele_dm5: the knight's spot (220 ahead, 186 free) moved to 100 ahead.
- nav_drop: the knight on the ledge (`up` 160) was always "in a wall" (the point at your height is the ledge's face):
  vr_scenario.cpp now lands a spot whose point is in a wall but has an `up` on what is under its raised point (TESTING.md
  says so).

## Untestable (17 untagged)

- Map Library (9 lines) and VR Settings > Gameplay's wording: menu-only (no scene for menu items).
- Classic Quake row and Gameplay Presets page (2): menu presets.
- Installer: outside the game.
- Decide the Gameplay preset's "?" rows: a decision in a doc, not a play test.
- Arena with AD's data from wave 11, and supplies up to wave 22: late waves (and AD running).
- The budget director's intro line: a heading for the lines under it.

## Scenes no line uses now

prone_floor, prone_tunnel, lowceil_vent, playergore, vr_skewer_snap, embed_throw, systems_torch_knock,
flat_blood_pointblank, grunts_to_throw, agrunt_repl_gundagger (no other reference: candidates to delete); nav_arena,
nav_crowd, nav_tower, nav_props (kept: NAVMESH.md / ROUND24.md and the navmesh checks use them).

## 2026-11-14: the release audit sort (agent/relaudit)

- 94 lines (79 sorted + 15 in [New]) -> 68 items in 10 sections: 1. Flat-screen: weapons and hands, 2. Flat-screen: Run
  Setup, presets and mutators, 3. Flat-screen: menus, campaigns and the Map Library, then VR: 4. body and gear, 5. melee
  and embedded blades, 6. weapons and grips, 7. physics, bodies and gore, 8. the hub, 9. Survival Arena, 10. recording
  and dev tools. The empty "monsters and AI" and "navigation and teleporters" sections dropped.
- No ticked line to retire (checklist_ticks.txt matched none; no voice notes since 11-12); no [fail] line is open.
- Merged: the campaign row + New Game difficulty lines (2 -> 2, re-split by what each shows), the icon picker + Menu
  Look icon settings (2 -> 1), Levels' Run Setup top + Bloody Nightmare as a fifth choice (2 -> 1), the arena's "feels
  good" + "no hitch" (2 -> 1). Every line cut to what to do and what to see (all keys change: none was ticked).
- New scenes: run_pickups (e1m1, Randomized Pickups Balanced), run_setup_newgame (Run Setup as New Game opens it),
  ad_tears_window (ad_tears; AD running). 48 of 68 lines have a Test.

# Checklist sort (2026-11-22)

142 lines down to 130 (including 3 new Dwell Lance lines that arrived during the sort). The 46-line [New] section
is sorted and dropped. New sections: Arcane Dimensions, Ropes and chains, Tutorial and VR interface. The empty ones
(VR movement and comfort, Graphics and performance, Menus and settings) are left out. Two stray header lines from a
failed ship's duplicate were folded into the header (the newer wording kept).

## Retired (12)

- 11 ticked, no voice note against them: armed humanoids' weapon colours (superseded by the enforcer pack line),
  the Crystal Lance as a spear in VR and flat (dwellweap's new Lance lines replace them), rope push / shoot /
  toolgun spawn, toolgun on a rope, Dwell holster kinds, the Rotary Shotgun's ammo screen, kellbase1's pillar ladders
  (the drawn-rung line replaces it), Holster Calibration's ammo pouch rows.
- 1 failed and superseded: "Pistol-whip with the heavy revolver: the cylinder stays shut..." is answered by
  vrnotes1122b's flick-open arm share (the "quick wrist roll... a melee swing never opens it" line).

Known: checklist_tests_check fails on quoth_kellbase_field (from kellbase): the check doesn't know Quoth maps.

# Checklist sort (2026-11-23, agent/promote1123)

194 lines down to 114. The 17-line [New] section is sorted and dropped: the Crystal Lance lines into Dwell, the
two-player pole and rope lines, the pole's collision and the flat rope keys into Ropes and chains, the Quest, Setup
and beta2 lines into Installer, start-up and platforms. His voice notes since 2026-11-22 all predate these lines (the
lines answer them), so no ticked line has a note against it.

## Retired (51 ticked, no voice note)

- [New] (23): the hub's Run Setup start and its four new lecterns, the ten-lectern row, Quoth kellbase1 ladders in
  flat (catwalk and pillars, side approach, middle entry), the Standalone preset's PC pick and point-blank blood, the
  ropes hall's poles (climb, traverse, diagonal rope, toolgun Pole, hand wrap, collision and sparks, wood and metal
  looks, third-person holsters, legs), chain clinks and shots, flat shotgun wall tilt.
- Flat screen (16): Options > Controls' Quake VR keys, mouse 4 binding, Flat Keys link, axe-in-grunt dual wield,
  key 9 dimming, flat corpse height, two-hand swap, number-key holsters (1, 4/5, 6/7, the six new keys, the rocket
  launcher), swimming, two-handed gun under water, the right-button guard and parry.
- Ropes and chains (9): fists through the rope, the climb grunt, regrab steadiness, legs under a short rope, flat
  climbing, pumping, closed fists, wrapped feet, the second player's view.
- Weapons and holsters (3): Haste's faster automatic guns and full-auto semi-automatics, Only Hands holsters.
- Scenes no remaining line or test uses, removed: flat_blood_pointblank, flat_embed_dual, flat_force_grab,
  flat_gear_lights, flat_holster_numkeys, flat_melee2h, flat_swim, flat_wall_settle, haste_guns, hub_start_test,
  quoth_kellbase_ladder. flat_parry is kept (flatparry_test.sh and armourstudio_close_test load it).

## Merged (29 fewer lines: Dwell 16 to 11, Multiplayer and bots 53 to 36, Ropes and chains 8 to 6, Installer 22 to 17)

- Dwell: the Lance's two charge lines, its two pole-slide lines, the Rotary Shotgun's four model lines into two, the
  two dark-metal lines.
- Multiplayer and bots: revolver + shotgun break + magazine seen by the other player; the other player's shotgun
  effects + a bot's pump; gear drawn + pouch shells; three bot holster lines; passive bot respawn + its blood; coop
  client bodies (grunt fall + player tumble; crate/sword + smooth throw); three own-body corpse lines; bot skill +
  bot revolver fire; the melee bot duel + its parry; dagger drop + 20 s drops; the two Show Hit Zones lines; bot
  navmesh + its path drawing; slide lean + slide/mantle sounds.
- Ropes and chains: the two two-player pole lines, the two watched-rope-swing lines.
- Installer: Quest install + install again; beta1 + beta2 (beta2 kept, the stable-notice check moved onto it);
  relight timing + relight scope; reliefs Update + existing-folder run; Dwell + Quoth relief depth.

## Moved

The enforcer backpack colours (from Quoth), unaware monsters and the lift riders (from Multiplayer and bots) into
Armed humanoids, ragdolls and physics. Every line keeps a {test:}; checklist_tests_check 83 passed, 0 failed.

## Checklist tidy, third pass (2026-11-23, cltidy3)

`quakevr/checklist.txt`: 160 lines down to 114 (his `checklist_ticks.txt` and `notes/NOTES.md` read from his checkout; nothing
there was written).
- **Retired (51):** every ticked line; none had a voice note against it (no note's "checklist:" line names one). They were
  the ropes/poles flat-and-VR lines, the weapon-wheel and flat-throw lines, the hub lectern lines, the Quoth ladder
  lines, Standalone blood, the Dwell Rotary Shotgun looks and the tutorial lessons 12-14 lines.
- **Scenes retired with them:** dwell_rotary, embed_throw, flat_weapon_wheel, tutorial_arena_save, tutorial_lessons (no
  other line or test loads them; moved out of the tree). The five scenes already missing (flat_blood_pointblank,
  flat_swim, flat_wall_settle, hub_start_test, quoth_kellbase_ladder) no longer have a line, so the checker is green.
- **[New] sorted (25 lines):** the Lance lines into Dwell (4 merged into 1 and 1), Quest install, music and Standalone
  rendering lines into Installer, start-up and platforms (the Doom WADs line joined them; duplicates of lines already
  there dropped), the weapon wheel lines (and its coop line) into Weapons and holsters and Multiplayer, the ropes
  two-player lines folded into Ropes and chains, the parry palm line into Flat screen. The [New] section is empty.
- Wordy lines cut to what to do and what to see; every line keeps its {test:<id>}. checklist_tests_check: 86 passed, 0 failed.

## Checklist tidy, fourth pass (2026-11-23, cltidy4)

quakevr/checklist.txt: 223 lines down to 157. His ticks file and notes read from his checkout (nothing written there).
- **Retired (42):** every ticked line (all in [New]: hub lecterns, ropes/poles, weapon-wheel and flat-throw lines, Standalone blood, tutorial lesson 10 and 12 lines, flat swim hands); none had a voice note.
- **[New] sorted (47 lines left):** into Installer, Flat screen, Weapons and holsters, Ropes and chains, Dwell, Multiplayer; the Quest lines (Standalone, foveation, music) joined Installer, start-up and platforms. [New] is empty.
- **Merged:** the Quest install and Quest rendering duplicates, the Lance charge, slide and thrust lines, the three parry-palm lines, the wheel DROP/UNLOAD/icon lines, the foveation lines, the ropes two-player lines.
- **Sections reordered:** Installer, Flat screen, Tutorial and VR interface, Weapons and holsters, Ropes and chains, Armed humanoids, Dwell, Quoth, AD, Survival Arena, Multiplayer and bots, Recording and dev tools. No scene retired (unused ones left). checklist_tests_check: 99 passed, 0 failed.

## Checklist tidy, fifth pass (2026-11-24, cltidy5)

quakevr/checklist.txt: 168 lines down to 143 (110 test lines). His ticks file and notes were read from his checkout (nothing written).
- **Retired (19):** every ticked line except the flat Lance pose line ("hold the Crystal Lance with a fresh config", kept: he reported the flat Lance off hand on the pole and thrust IK broken today). 12 of the 19 had a 2026-11-23 voice note (rope thumbs, wheel click, Lance B and empty click, SSG muzzle, ad_crucial, holsters, centre message, revolver, super nailgun, Lance weight and thrust); all were addressed by a later fix and then ticked. Kept unticked: "Show Melee Arcs" (failed), the Lance pole and flipped-grip lines. No line for flat blade embedding exists.
- **Merged:** five Quest foveation lines into one, the two Quest hub lines, the Quest campaigns + install-again lines, the wheel follow + quick-tap lines. Stale text fixed ("1.2.0-beta2" now "the latest pre-release", Foveation "Low by default").
- **[New] sorted (all):** Installer (Quest lines), Flat screen (flat Lance pose), Tutorial and VR interface (tutorial in MP, centre message, Swap Face Buttons), Weapons and holsters (wheel), Dwell (Lance HUD). [New] is empty.
- **Scenes removed (5, nothing else uses them):** ropes_flat, flat_weapon_wheel, revolver_swing, sng_spin, ssg_muzzle. checklist_tests_check: 76 passed, 0 failed.

## Checklist tidy, sixth pass (2026-11-25, cltidy6)

quakevr/checklist.txt: 162 lines down to 132 (all tagged). His ticks file read from his checkout; there were no 2026-11-24/25 voice notes.
- **Retired (13):** every ticked line (rope thumbs and slide, wheel pick sound, flat Lance never a lightning gun, SSG muzzle, ad_crucial lift, bots' holsters, wall shoves, rope slide hands/arms, Lance fresh-config pose, flat wheel 0.15 s). "Show Melee Arcs" (in the fail list) kept.
- **Merged/removed (19):** the three Quest foveation lines (kept by the Installer line), the Quest campaigns / GL-safe / hub-three-times duplicates, the two wheel lines (already in Weapons), the two hub-load-time lines (superseded by the shipped-cache line), Lance stuck + H release, axe embed pair, spear take/throw/stick trio, the two lift-ride lines, the two Melee Arcs lines.
- **[New] sorted (all):** Installer, Flat screen (now 9 lines), Tutorial and VR interface (3), Weapons, Ropes, Armed humanoids, Dwell. The [New] section is gone.
- **Scene removed:** wall_shove (nothing else used it). ssg_muzzle kept (Misc/quakevr/make_ssg_muzzle.py and docs use it). checklist_tests_check: 93 passed, 0 failed.

## Checklist tidy, seventh pass (2026-11-25, cltidy7)

quakevr/checklist.txt: 135 item lines down to 118 (all tagged). No 2026-11-25 voice notes exist (latest are the 11-24 flat-feedback files).
- **Retired (17):** every line whose exact text is in his checklist_ticks.txt (the flat Lance pose/thrust/grip lines, flat axe stick, pole slide, flat zoom, tutorial in MP, wheel default, sights hue, wheel button with blades, spear, Dwell Lance pole/flip/HUD). The centre-message line stays: its text changed ("20% smaller") after his tick.
- **New section "[2. Quest Standalone]" (16 lines):** the lines done on the headset itself (logcat, performance, Standalone preset looks, foveation, dynamic resolution, gib thinning, campaigns, dither and bullet time, app loading, data-version warning). The Installer and Setup's Quest step (pushing files from the PC) stay in section 1. Sections 2-12 are now 3-13; names unchanged.
- **Scenes removed (7, nothing else uses them):** flat_lance, flat_thrust_blades, flat_holster_dagger, flat_embed_axe, flat_zoom_aim, sight_front_hue, dwell_lance_pole.
- **Tunables promoted (tune_promote.py, 6):** vr_flat_pole_off_along 8, vr_flat_pole_off_out 1, vr_flat_pole_off_pitch -40, vr_flat_thrust_off_slide 2, vr_flat_thrust_arm_stretch 1.35, vr_flat_zoom_up 0; `--check` reports nothing. checklist_tests_check 84 passed, 0 failed.

## Checklist tidy, eighth pass (2026-11-26, cltidy8)

quakevr/checklist.txt: 157 item lines down to 147 (all tagged). cl_retire_ticks found 0 ticked lines to retire (none of the lines match his checklist_ticks.txt).
- **[New] sorted (33 lines, section gone):** the lift lines joined the Armed humanoids lift line; the flat lines went into Flat screen, ordered controls, swimming and prone, grab and throw, melee V and grips, spear and Lance; the loading and collision lines joined the Installer cache lines.
- **Merged/dropped (10):** the two second-key lines, the two swim-down lines, the two flipped-grip lines, the spear-hand-on-shaft and N-flip lines (covered by the existing "other hand always closes round the shaft" line), the two guard lines (spear, Lance) into one, tap-B-drop (in the N/B line), the pole elbows line (in the Ropes elbows line), the hub "10% faster" line (superseded by the shipped cache lines), the two crouch-after-load lines into one.
- **Section removed:** the empty "Dwell" (sections renumbered 1-12). No scene removed (every scene a kept line names stays; unused-scene list unchanged). checklist_tests_check: 107 passed, 0 failed.

## Checklist tidy, ninth pass (2026-11-27, cltidy9)

quakevr/checklist.txt: 157 item lines down to 154 (all tagged); 11 ticked lines are retired by the ship's cl_retire_ticks, not here.
- **Sub-headings (new parser form):** a line "## Name" inside a section is a sub-heading; the items under it (to the next one or the next "[N. Section]") are drawn under a header "> Name" on the Checklist page (vr_checklist.cpp `subheading(item)`, vr_menu_checklist.inc). The Python tools treat "#" lines as comments, so they ignore it. The 12 sections hold 40 sub-headings (Installer: Setup and Quest install / Setup options and updates / Start-up and platforms / Loading and collision cache; Quest: Start-up and app / Performance / Standalone look / Foveation; Flat screen: Grab, hold and push / Spear and Crystal Lance / Guard and parry / Crosshair / Throwing and catching; Weapons: Holsters and the flashlight / Spear and Crystal Lance / Bayonet and attachments / Thrown weapons and the hook; Multiplayer: Hosting and joining / Seeing the other player / Bodies and ragdolls / Bots / Debug views; and so on). Lines a ship adds land in [New]; the next pass files them under a sub-heading.
- **[New] sorted (25 lines, section gone):** flashlight, spear shaft and bayonet lines into Weapons, Quest lines into Quest Standalone, Handedness into Tutorial and VR interface, the crate punch into Armed humanoids, the crossbow knights line into Arcane Dimensions, the kellbase enforcers line from Armed humanoids into Quoth.
- **Dropped (3 near-duplicates):** the second Quest foveation High/Off line, the second Quake (off) preset line, the bayonet super shotgun stuck line (covered by the "stab an ogre ... break it open" line). checklist_tests_check 105 passed, 0 failed; checklist_fold_check 32/0.

## Checklist tidy, tenth pass (2026-11-27, cltidy)

quakevr/checklist.txt: 165 item lines down to 142 (all tagged, 12 sections; checklist_tests_check 97 passed, 0 failed, so the old vr_armourstudio_gizmo_test gap is gone).
- **Retired (0):** cl_retire_ticks --dry found no line matching his checklist_ticks.txt; the spear shaft line keeps its voice notes.
- **[New] sorted (27 lines, section gone):** Quest SpaceWarp, foveation and music lines into Installer > Quest performance and options; bayonet, dagger-as-bayonet and shotgun-reverb lines into Weapons; AD knight lines (and the ones that sat under Armed humanoids > Lifts) into a new Arcane Dimensions > Knights; the ogre/scrag/beast armour lines into a new section 7 Armoured beasts (later sections renumbered 8-12); spear-grunt poses and the ogre ripple line into section 6.
- **Merged (22):** three SpaceWarp lines to one, two foveation to one, three bayonet lines into the existing two, dagger + mounts to one, the AD knight look/fight/limbs lines to one, Rig Studio + Pose Studio shared-poses to one, five ogre look lines to one, two scrag tail lines to one, beast leather and drift lines, two Quest installer lines, icon + logo, the two older-zip Setup lines, the two second-player rope lines, the two failed-join lines.
- **Dropped (1):** the Rig Studio handles "still look as before" line (a refactor check, not something new). Empty sub-headings removed from Flat screen and Tutorial.

## Checklist tidy, seventh pass (2026-11-28, cltidy2)

quakevr/checklist.txt: 182 item lines down to 157 (all tagged, 12 sections; checklist_tests_check 121 passed, 0 failed; checklist_fold_check 32/0).
- **Retired (0):** none of the 2681 passed lines in his checklist_ticks.txt (nor the 16 failed ones) matches a current line, so every line stays as it was; the ticks file is read-only here.
- **[New] sorted (45 lines, section gone):** the bindings, reload, bayonet-mount, elite, Quest, flashlight, grenade, fists, visor and Run Setup lines went into their sections and sub-headings.
- **Merged (24 lines absorbed into 14 merged lines), dropped (1):** three grenade lines to one; three bindings-screen lines to one, three menu-reminder lines to one; the reload lines to one per gun family (shotgun and super shotgun, magazine guns, launchers, revolver) and the Tunables / Reload Studio lines to two; two elite pairs; bayonet-mount and stuck-fire lines; two spear-shaft lines; the shotgun bayonet snap-on / offsets and stab / shell lines; the two Scourge lightmap lines; the two collision-cache lines; the two vr_net_test_version lines. Dropped: the malformed "- [ ] The menu's bindings reminder is larger" line (the reminder line covers it).
- **Sub-headings:** the two "Spear and Crystal Lance" are one (the empty Flat screen ones gone), empty ones dropped (Grab, hold and push; Armour Studio; Quest performance became "Quest standalone"), misplaced lines moved (bayonet mounts out of "Thrown weapons and the hook", revolver into "Heavy revolver", armour skins and humanoid lines out of "Lifts"); new: Flat screen "Gamepad, menus and bindings", "Fists and visor", "Procedural reload (R) by gun family", "Procedural reload tuning"; Weapons "Grenades and the weapon wheel", "Heavy revolver", bayonet split by scene (mounts / shotguns); Armed humanoids "Flashlight dazzle", "Elites"; MP "Second device" and "Quest standalone and the PC".
- **Order inside each sub-heading:** "Flat-screen:" lines, then "Flat-screen or VR:", then headset lines, lines sharing a Test scene together.
- **Fix:** the "Blades in props" line had no tag; it is {test:embed_stab} now and that scene spawns a wooden crate.

## Checklist tidy, eighth pass (2026-11-28, cltidy3)

quakevr/checklist.txt: 168 item lines down to 159 (all tagged, 12 sections; checklist_tests_check 115 passed, 0 failed).
- **Retired (0):** none of the 2720 passed ticks in his checklist_ticks.txt matches a current line (cl_retire_ticks: 0). The only current line he ticked is the holster bob one, as a fail; flatfix4 fixed it since, so its line stays (merged with the Bob 0 line, reworded). No scene removed (nothing retired).
- **[New] sorted (37 lines, section gone):** Flat screen got "Looks: holster bob", "Holster menu (TAB)", "Procedural reload (R) by gun family", "Reload Studio and speed", "Dual reload (two guns)" (the empty "Gamepad, menus and bindings" and "Fists and visor" headings left); Weapons "Lava nails and multi-ammo guns"; Armed humanoids "Fire While Down", "Flashlight dazzle", "Elites".
- **Merged (9):** bob 2 to 1; TAB menu 5 to 3 (grenades and row widths; swap, unload and prop; MMB punch); reload 6 to 3 (hand back to the grip; take and carry keys per gun; break open / eject poses); Fire While Down 3 to 2 (the "Experimental" wording and the wrist line became one on-the-back line); Dazzle Studio Hand and Gun Arm dots 2 to 1; the two elite lines to 1.
- **Order inside each sub-heading:** flat lines, then "Flat-screen or VR:", then headset lines, shared scenes together.

## Checklist tidy, ninth pass (2026-11-29, cltidy4)

quakevr/checklist.txt: 180 item lines down to 163 (all tagged; checklist_tests_check 119 passed, 0 failed).
- **Retired (14):** his ticks matched by exact text with cl_retire_ticks (bayonet-grunt parry flow, splitscreen tile/teleporter/body/menu/customize lines, player markers off, rope climbing seen by others, armoured grunts leaving no armour (3), chest holster bob, prop hand-panel drag). No voice notes exist (the notes folder has no "checklist:" lines). The one current line he failed (splitscreen coop wounds) stays. Of 2756 ticks only these 14 match a current line; the rest are lines retired earlier or reworded since (not matched by meaning). No scene removed.
- **[New] sorted (11 lines, section gone):** torch beam into Holsters and the flashlight; bayonet-grunt thrust and dropped-gun lines into Armed humanoids: poses and hits; Reload Studio hand-turn line into Procedural reload; splitscreen layout line under a new "Splitscreen" sub-heading in Multiplayer; the rest into Seeing the other player.
- **Merged (3):** split and online torch beams 2 to 1; the two player-marker lines 2 to 1; the host's pouch/gadget line into "Look at the other player standing still".

## Checklist tidy, tenth pass (2026-11-29, cltidy5)

quakevr/checklist.txt: 186 item lines down to 181 (all tagged; checklist_tests_check 129 passed, 0 failed; checklist_fold_check 32/0).
- **Retired (0):** cl_retire_ticks found no exact match and a fuzzy match by meaning found none either; his one failed tick, the splitscreen coop wounds line, stays (the ticks file carries no note text for it, and no voice note names it).
- **[New] sorted (26 lines, section gone):** torch beam into Holsters and the flashlight; bayonet thrust, thrust loop and AD two-handed grip lines into Armed humanoids: poses and hits; limb-grab and door-crush lines into Ragdolls and props; reload lines into Procedural reload and Reload Studio; the splitscreen lines under a new Splitscreen sub-heading in Multiplayer (the old one had been lost; the stray empty sub-headings a ship had left above [New] are gone, and the two Dazzle Studio lines under Lifts went back to Flashlight dazzle).
- **Merged/dropped (9):** torch beam (3 to the existing split/online line), host pouch, markers (2) into the existing lines, wounds (2 to 1), player 2 menu and Hue (2 to 1), AD two-handed grips (2 to 1), door crush (2 to 1).
- **Quest standalone:** the sub-heading in Installer, start-up and platforms now holds all Quest-only checks, including the two join-from-Quest lines (the "Quest standalone and the PC" heading is gone), plus 4 added from the Quest test list (hip1m1 fight, hub/e1m1 sound, far grunts, bindings and menus).
- **Fix:** Misc/quakevr/checklist_fold_check.py defaults to the tree it sits in (it pointed at a non-existent "checklist" tree).


## Checklist tidy, eleventh pass (2026-11-30, cltags)

quakevr/checklist.txt: 199 item lines down to 169, every one with a scene and tags (checklist_tests_check 124 passed, 0
failed; checklist_fold_check 38/0). 9 sections (the empty Flat screen, Tutorial and VR interface and Armoured beasts
dropped, the rest renumbered: his fold choices for renamed sections go back to their defaults).
- **Retired (21):** his passed ticks matched by exact text (cl_retire_ticks --dry: 21), none with a voice note (his notes
  folder has no "checklist:" lines); by meaning: no other current line is near any tick (best fuzzy ratio 0.44, all
  unrelated). None of his 18 failed ticks matches a current line, so no line is kept as failed. Retired: the AD
  Widowmaker / Plasma Gun / Rotary reloads, the 2026-11-29 dagger quicksave, own feet on the floor (flat), every flat
  procedural / dual reload and Reload Studio line (super nailgun jump, grenade launcher reach, 2H return, Reset Gun,
  broken-open super shotgun, Rotary carry key, hand back to the grip, take and carry keys, break open / eject locks,
  broken-open start, the five dual reload lines, free hand off the hotspot, super nailgun eject ease), the dagger on
  the other guns' mounts.
- **[New] sorted (28 lines; 9 of them retired, 7 merged, section gone):** the Quest gore, chime, particles, close-up
  frame rate, Lean Monster Shading, Near Models First and Monster Armour Flat Lights lines into Installer > Quest
  standalone; the stuck bayonet shotgun's firing into Weapons > Bayonet and dagger on the shotguns; the Rig Studio
  grips and IK stretch defaults into Armed humanoids: poses and hits; the crossbow knight's rig and own pose keys into
  Arcane Dimensions > Knights; the splitscreen crouch feet into Multiplayer > Splitscreen.
- **Merged / superseded (9):** the two crossbow knight rig lines to one; three SpaceWarp lines to one (black squares,
  gadget screen, ammo screen); the two Quest gore-burst hitch lines to one; three Quest close-up grunt frame-rate lines
  to one; the two Lean Monster Shading lines to one; the other player's torch and its beam to one; the "AD Knight,
  shared by both" pose-keys line dropped (the crossbow knight has his own pose keys now; the grips stay shared). "VR: "
  prefixes dropped (VR-only lines take none).
- **Tags (new):** installer 13, quest 23, vr 145, flatscreen 48, enemies 50, weapons 37, mods 23, multiplayer 50,
  splitscreen 9, recording 3. By section: Installer lines installer (plus quest for the Quest install and collision
  cache), Quest standalone quest+vr, Weapons weapons, Armed humanoids enemies, Quoth mods, AD mods+enemies, Arena
  enemies, Multiplayer multiplayer, Splitscreen splitscreen (not multiplayer: one PC's seats), Takes recording; then the
  prefix (flatscreen and/or vr), then by content (guns: weapons; AD/Dwell/Quoth: mods; a host/join line: multiplayer;
  a split-or-online line both multiplayer and splitscreen).


## Checklist tidy, twelfth pass (2026-11-30, cltidy2)

quakevr/checklist.txt: 189 item lines down to 183, every one with a scene and tags (checklist_tests_check 125 passed,
8 failed: the 8 are scene files that were already missing on origin/next: dwcoexist, flatscale, flatvisuals,
menu_ironwail, saveload, vr_keyboard_test, vrkeyboard, vrkeyboard_flat). 11 sections; his fold choices for renamed or
renumbered sections go back to their defaults.
- **Retired:** none (cl_retire_ticks --dry: 0 retired, 0 kept by a voice note).
- **[New] (43 lines) sorted:** Rig Studio lines into Recording and dev tools > Rig Studio (new sub-heading); the
  flashlight dazzle into Armed humanoids; Arms IK and Ragfire into Armed humanoids: poses and hits; the keyboards, the
  Options filter, Back/Escape, merged rows, HUD greying, vibration, flat two-handed and crosshair lines into the new
  section 2 Menus, settings and flat-screen play; Render Scale, Upscaling and the scaling rows into the new section 3
  Graphics and performance (with the Setup reliefs line); the Dwell Lance + AD Plasma Gun line into Weapons > Spear and
  Crystal Lance; the dagger as bayonet into Bayonet and dagger; the hit-zone lines into Multiplayer > Debug views; the
  splitscreen hues into Multiplayer > Splitscreen; the QuakeC to C++ save line into Start-up and platforms.
- **Merged (5), dropped (1):** 21 (flashlight shield "as before") into 13; 23 (dagger sits where mounted) into 115; 48
  (Setup Bindings Back) into 49; 85 (Scourge flashlight, Lightmap Lights toggle) into 86; 50 (hit zones on a bot) into
  243. Dropped: 31 (Options and main menu have no Mods row: the Mods screen is gone). Trims: "the old Dazzle Studio
  entries are gone" (22), "like the old Desktop Render Scale" (45), "Desktop Render Scale is gone from Desktop Screen"
  (47).
- **Moved out of place:** the two Quest-joins-PC multiplayer lines (97, 98) from Quest standalone to Multiplayer >
  Second device; the dazzle, elite and lift coop lines from Armed humanoids to Multiplayer (Seeing the other player,
  Bots); the empty Grenades and the weapon wheel, Fire While Down, Elites and Lifts sub-headings dropped.
- **Per-section item counts (before > after):** New 43 > 0; 1 Installer 36 > 33; Menus (new) 0 > 19; Graphics (new) 0 > 4;
  Weapons 19 > 20; Ropes 3 > 3; Armed humanoids 13 > 13; Quoth 6 > 6; AD 9 > 9; Arena 11 > 11; Multiplayer 43 > 50;
  Recording and dev tools 6 > 15; total 189 > 183.
- **Tags:** list is now installer quest vr flatscreen menus graphics weapons enemies physics body mods ad dwell quoth
  arena multiplayer splitscreen recording tools audio ("multiplayer" kept, not renamed "mp": pending cl_lines files use
  it). vr/flatscreen now follow the prefix exactly (Flat-screen: flatscreen only; Flat-screen or VR: both; VR or none: vr;
  Installer-only lines keep installer); two unprefixed lines (the -window one, Takes Clip That) got "Flat-screen or VR:".
  Added by content (regex, not by hand): ad, quoth, dwell (with mods), graphics, tools, body, menus, audio; by section:
  arena, physics (Ropes, Ragdolls, Bodies). Counts: installer 13, quest 22, vr 150, flatscreen 63, menus 31, graphics 13,
  weapons 39, enemies 48, physics 13, body 2, mods 26, ad 15, dwell 7, quoth 10, arena 11, multiplayer 49,
  splitscreen 3, recording 3, tools 31, audio 3.

- 2026-11-30 cltidy4: [New] emptied (30 stale twins dropped, 39 sorted/merged), each sub-heading ordered Flat-screen, Flat-screen or VR, VR.

- 2026-12-01 cltidy5: [New] emptied (83 lines sorted/merged), 237 item lines down to 200, sub-headings ordered Flat-screen, Flat-screen or VR, VR.

- 2026-12-01 cltidy6: [New] emptied (25 lines sorted/merged: stereo x3 -> 1, split DLSS/FSR -> 1; new Building sub-heading), 273 lines down to 271, sub-headings ordered Flat-screen, Flat-screen or VR, VR. No ticked line to retire. checklist_tests_check fails only on the 15 scenes the new lines name that are not shipped yet (pre-existing).
- 2026-12-02 cltidy7: [New] emptied (9 lines sorted/merged: rope lines 2 -> 1, flat-seat co-op into its line), 19 ticked retired, cmake_sync line replaced, 286 lines down to 265.
- 2026-12-03 cltidy3: regrouped by area into 13 sections / 45 sub-headings (Quest standalone its own section; new VR body, locomotion and climbing; Melee, bayonets and embedded blades; Rig Studio and Pose Studio), [New] emptied (38 lines), 0 ticked to retire (8 kept by voice notes, 1 failed kept), 14 merged, 2 superseded dropped, 208 lines down to 192; vr_systems_test 41/42 tags replaced by scenes (attach_bayonet, new embed_drop).
