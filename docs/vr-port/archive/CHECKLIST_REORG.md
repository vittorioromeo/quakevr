# Checklist tidy: the ship's lines and the stranded ones (cltidy11, 2026-12-09)

His ask (2026-12-09): "Can you tidy up checklist.txt and ensure that it is properly organized? Every item should be
concise, simple to understand, properly tagged, not redundant, under the appropriate category, and properly tagged."
142 item lines, 14 unsorted: 4 under "[New: not yet sorted]" from the last ship, and 10 stranded between the
"# Session: Flat-screen" marker and section 1 (VR and Quest lines sitting in the Flat-screen session, where the menu
never files them under the right session). Down to 139: the two infectdog ship lines merged into one (a new scene),
the two dead-hand gun-grip lines merged into one, and the Quest gib-fight line dropped as a duplicate of the gore
line. His ticks and voice notes read from his checkout (read only). Every touched line's fate:
scratch/cltidy11_table.txt (the other 128 item lines kept in place, untouched); validator 395 passed, 0 failed.

**Summary to pass on:** the list is sorted again and every line is where it belongs. The 4 ship lines and the 10
stranded lines are in their proper sections and sessions: the flat-screen co-op wall-button line under "Seeing the
other player in co-op" (section 7); the menu Developer-notes line under a new "Developer notes" sub-heading (section
2); the infected-dog line under section 5's "Deaths", merged from the two ship lines onto a new scene; the two
dead-hand gun-grip lines merged into one under section 10's "Guns on the floor", beside the knockdown-gun and the
5 cm-grip lines; the PC single-pass stereo line under a new "Stereo" sub-heading (section 8); and the four Quest lines
(the fight48 spawn hitch, the first hub load, the 90 Hz preset, the E1M1 texture load) into section 15. The "[New: not
yet sorted]" heading is kept, empty, for the next ship. The Quest gib-fight duplicate is dropped.

## Sections (before; after)

[New] 4 -> 0 (kept, empty). The 10 stranded lines were VR and Quest lines in the Flat-screen session; they move to the
VR session's sections 8, 10 and 15. Sections that gained lines: 2 (+1, new "Developer notes"), 5 (+1, "Deaths"), 7
(+1), 8 (+1, new "Stereo"), 10 (+3, "Guns on the floor" filled from empty), 15 (+4). No sub-heading was removed.

## Merged, new scene, dropped

- Merged: the two infectdog ship lines (toolgun infection; shove then a direct rocket) into one "Flat-screen or VR:"
  line under section 5 "Deaths", now pointing at the new scene instead of the old "vr_agrunt_test 283" console
  placeholder. The two dead-hand gun-grip lines (the gun in the dead hand; the gun lying on the body) into one "VR:"
  line under section 10 "Guns on the floor".
- New scene: agrunt_infectdog (vrtesthall: god, notarget, the toolgun, two "Armed Grunt: Shotgun" spawns) for the
  merged infectdog line. Parser-validated (checklist_tests_check.py, 0 failed); not run in game — no baseline tests
  this pass, so it deserves a vr_scenario validate/runall or an in-game press of its Test button on your side.
- Dropped: 1 — the Quest "big fights with lots of blood no longer hitch (permanent decals)" line, a subset of the
  existing gore line ("gib a group ... the burst of gore, blood and sounds no longer hitches", same quest_gibfight
  scene).
- Retired: 0 (no ticked lines this pass; the ticks file is in his checkout, read only).

# Checklist tidy before a flat-screen and a VR session (cltidy10, 2026-12-06)

His ask (2026-12-06): "Please tidy up checklist, I will do both a flatscreen and VR test session". 186 item lines (24
unsorted, sitting under "# Session: Flat-screen" before section 1: keycaps, the revolver spin's tuning, clothes colours,
the Next Run panel, elites, crouching with a gun, a reload into a map change, the chain's even links, your shadow on a
crate) down to 185: the Flat-screen session 78, the VR session 107. His ticks and voice notes read from his checkout (read
only). Every original line's fate: scratch/cltidy10_table.txt in the dagger tree (158 kept in place, 12 moved word for
word, 14 reworded, 2 merged into 1).

**Summary to pass on:** Flat-screen session (78 lines): new are the menus' gamepad keyboard, the one-row colour picker and
the keycaps and mouse icons (tutorial Lessons 1 and 6, the bindings reminder), the hub's Next Run panel, the clothes in
each player's colour and team colours (two new deathmatch scenes with still bots), the elites' quicker reload and their
spawn on Nightmare, the sights and the hipfire gun through a crouch, a reload into the tutorial's exit portal, flies not
coming to a removed grunt, AD's knights in the Armour Studio. VR session (107 lines): your shadow on a crate, the revolver
spin's finger pose, early stop, sideways-flick lockout and the pistols' spin all under one sub-heading, the chain's even
links and the hub's tower rope (a new scene). Your 3 open fails (the ropes demo's chain) and 39 voice-noted lines are word
for word as they were.

## Sections (before; after)

Before: [New] 0 (+24 unsorted before section 1); 1. 10; 2. 6; 3. 2; 4. 0; 5. 8; 6. 0; 7. 35; 8. 4; 9. 15; 10. 4; 11. 6;
12. 2; 13. 35; 14. 11; 15. 24.
After: [New] 0; 1. 10; 2. 14 (new "Main menu: filters, colour rows and the bindings reminder", "The tutorial's keycaps and
mouse icons", "The hub's Next Run panel"; the Colour row line out of Ambient); 3. 3 (new "Reloading into a map change");
4. 2 (new "Crouching with a gun: sights and hipfire"); 5. 10 (new "Elites"); 6. 1; 7. 38 (new "Clothes and team colours";
the MP spin under "Seeing the other player in co-op"); 8. 5 (new "Shadows"); 9. 16 (the ropes demo's pump-swing line under
"Ropes and chains"); 10. 8 (every spin line under "The heavy revolver's spin"); 11. 6; 12. 2; 13. 35; 14. 11; 15. 24.
Empty sub-headings left out: "The flamethrower's zoom", "Free hands: menu panels, grabs, throws and swimming", "Swimming",
"Ropes", and section 8's "The spectator camera", "Grass", "Ambient".

## Merged, reworded, new scenes, retired

- Merged: keycaps' "small raised keycap" line and keycaps2's "quiet dark frame with no glow" line into one (the glow
  superseded). The ropes demo's even-links line (chainbunch3) lost its vrstart clause to ropebunch's tower-rope line, which
  got its own scene. Nothing dropped otherwise: clothhue2's and the elites-default lines were already retired as ticked;
  clothhue's multiplayer line is reworded for the hue shift and the Colours page's Clothes in Your Colour row.
- Reworded "load the scene, do X: expect Y" (14): the gamepad keyboard, Lesson 6's mouse icon, the punch tip's icon, the
  removed grunt's flies, the reload into the portal, the crouched sights, the crouched hipfire, the Armour Studio's AD
  knights, the MP spin, the clothes and team colours, the crate shadow (now "VR:"), the chain's links, the tower rope.
- New scenes, each `vr_scenario runall` OK under -flatscreenmode and in the VR mock: tutorial_lesson6 (Lesson 6's board
  and crate), flat_reload_exit (the tutorial's exit portal ahead), flat_crouch_guns (shotgun in hand, SSG, nailgun, RL
  beside), amb_flies_remove (toolgun and a grunt on e1m1), armourstudio_adknights (Kind Death Guard), mp_dm_clothes
  (three still bots), mp_tdm_clothes (teamplay 1, two still bots), vrstart_tower_rope. tutorial_lesson1's hint updated
  for keycaps (it described the old quoted keys).
- Retired: 0 (cl_retire_ticks --dry: 0 retired, 29 kept for a voice note).

# Checklist tidy: the day's lines, a test scene for every line (cltidy7, 2026-12-05 night)

His ask (2026-12-05): "tidy up the checklist and ensure every item has a straightforward test scenario that I can easily
use to provide feedback". 198 item lines (47 unsorted: the day's rounds, sitting under "# Session: Flat-screen" before
section 1) down to 194: the Flat-screen session 86, the VR session 108. His ticks and voice notes read from his checkout
(read only). Every original line's fate: scratch/cltidy7_table.txt in the questi tree (143 kept in their section, 42
moved, 9 reworded, 4 merged into 3).

**Summary to pass on:** the day's new lines are in place: grass and a new Ambient sub-heading (moss, light shafts, dust,
embers, steam, drips, cobwebs, flies) in the Flat-screen session's section 2, their hand-only lines under Grass and
Ambient in the VR session's section 8; the flat hand's button presses with your offsets' note (Auto Centre aims the palm
now: set Hand Out/Up/Forward near 0); the flamethrower's zoom, the VR Start lake floor, the fall's stab and the revolver
spin each with a scene that loads straight into them. The old Tunables grass-shadows line is folded into the Options >
Grass Shadows one (Off on the Quest now). Your 4 open fails and 20 voice-noted lines are word for word as they were.

## Sections (before; after)

Before: [New] 0 (+47 unsorted before section 1); 1. 10; 2. 0; 3. 1; 4. 1; 5. 8; 6. 1; 7. 35; 8. 6; 9. 13; 10. 1;
11. 3; 12. 2; 13. 35; 14. 11; 15. 24.
After: [New] 0; 1. 10; 2. 17 ("Grass", new "Ambient: moss, light shafts, dust, embers, steam, drips, cobwebs and
flies"); 3. 12 (new "The flamethrower's zoom", "Free hands: wall buttons", "Free hands: menu panels, grabs, throws and
swimming"); 4. 2 (new "Swimming"); 5. 8; 6. 1; 7. 35; 8. 11 (renamed "VR: Start-up, calibration, menus and graphics";
new "The spectator camera", "Grass", "Ambient"); 9. 16 (the body-tracking lying line moved from "Ropes and chains" to
"Lying down"); 10. 4 (new "The heavy revolver's spin"); 11. 6 (new "Blades on the move: rocket jumps, ropes and walking
into grunts"); 12. 2; 13. 35; 14. 11; 15. 24. Empty sub-headings left out ("Tutorial boards", "The quick grenade",
"Survival Arena: waves...", "The knight's aiming elbow", "Hot barrels", "Armed humanoids").

## Merged (4 into 3), reworded (9), new scenes (6), retired (0)

- Merged: "VR: Turn on Grass Shadows (Flashlight) in Tunables ..." into the Options > Grass Shadows (Off / Flashlight /
  All Lights) line (its judging asks kept); "VR: crouch and sweep a hand through the grass tufts: a soft rustle ..." and
  the hand-through-grass line -> one sweep line; "Hold a sword point down and drop from a high ledge (300+ units) ..."
  and "Hold a sword point down and drop from a ledge onto a grunt that survives the stab ... say whether it comes out"
  into fallstick's newer line ("it slides out and he stays down"), now with its own scene.
- Reworded to "load the scene, do X, look at Y: expect Z (tweak W)": the grass flicker line (was "VR:" with both tags:
  now "Flat-screen or VR:"), the grass shadows line, the flamethrower zoom, the e1m1 button press (with the offsets'
  note), the VR Start lake floor, the hand in grass, the fall's stab, the arena run, the crossbow knight's Grip Editor.
- New scenes (each checked: `vr_scenario runall` OK in the VR mock and under -flatscreenmode; the Rig Studio one is flat
  only, as the Rig Studio is): flatzoom (the AD flamethrower in hand: was missing), e1m1_fresh (the collision cache's
  first visit, was the toolgun's scene), vrstart_lake_floor (was Quake's start map), fall_stab (the test hall platform's
  lip, a sword, an elite grunt below), rigstudio_xbow (the flat Rig Studio on the crossbow knight, was the death guard's
  line-up), ad_xbow_grip_editor (two frozen crossbow knights, was the grunts' Grip Editor scene). The port-reachable
  line's scene is now hub_start (it starts from Multiplayer > Host Game).
- `cl_retire_ticks.py --dry`: 0 retired, 20 kept (voice note). checklist_fails: the same 4 open fails (3 lying on the
  back, the chain thrown onto the ledge).
- Lines with no scene of their own (the scene only gives a start): Setup's lines (8 in section 1, 4 Quest installs in
  15: Setup runs outside the game; hub_start), the Copper line (Copper's maps come from the Map Library, not in the test
  game), the Steam Frame buttons (hardware), the second-machine and mp_local.ps1 lines (a scene starts a local game: the
  host's half), the Dwell deathmatch (its scene is Quake's dm3: Dwell is not in the test game).

# Checklist sort: the evening's lines (cltidy6, 2026-12-04 evening)

His ask: "Tidy up and reorganize the checklist please." 176 item lines (24 unsorted in [New], several of them "VR:"
lines that sat under "# Session: Flat-screen") down to 170: the Flat-screen session 72, the VR session 98. His ticks
and voice notes read from his checkout (read only). Every original line's fate: scratch/cltidy6_table.txt in the
cltidy6 tree (144 kept in their section, 21 moved, 3 reworded, 4 merged into 2, 3 dropped, 1 retired).

**Summary to pass on:** the evening's new lines are in place: grass (Menus and settings, flat), the controller icons on
the tutorial and calibration boards, the calibration room's two panels, lying on your back (the two failed lines stay,
each followed by its newer wording), the rope demo (a new scene puts you at the monkey bars), guns side by side and the
super shotgun's bayonet ring, the grenade at a wall and the loose bayonet's V rows (flat), the AD knights' arms and
heads, the skin retry. Both multiplayer sections are split by scene. The old Direct3D 12 Present fail is retired on his
word; the two lying-down fails stay. Start with the Flat-screen session's sections 2, 3 and 6, then the VR session's 8-10.

## Sections (before; after)

Before: [New] 24; 1. 10; 2. 0; 3. 2; 4. 1; 5. 15; 6. 1; 7. 38; 8. 2; 9. 7; 10. 2; 11. 3; 12. 2; 13. 33; 14. 12; 15. 24.
After: [New] 0; 1. 10; 2. 4 ("Grass", "Tutorial boards"); 3. 3 ("The quick grenade", "Loose bayonets"); 4. 1; 5. 16;
6. 3 (new "The knight's aiming elbow (arm radius)"); 7. 35 (by scene: hosting and campaigns, a second machine joining /
its toolgun, mp_local.ps1, seeing the other player, deathmatch bots x2, co-op bots, splitscreen); 8. 6 ("The calibration
room", "Controller icons on the boards", "The headset"); 9. 13; 10. 3 ("Guns on the floor", "Hot barrels"); 11. 3;
12. 3; 13. 35 (seeing the other player split into gear / guns and powerups, bots into scoreboard and holsters / melee
and disarming, the desk seat's two lines from section 7); 14. 11; 15. 24. Empty sub-headings left out (the header's rule).

## Retired (1), dropped (3), merged (4 into 2), reworded (3)

- Retired on his word (2026-12-04, "Please retire the old splitscreen fail, it works now"): "Flat-screen: Debug >
  Splitscreen: Fail the Direct3D 12 Present ..." (an open fail). `cl_retire_ticks.py --dry`: 0 retired, 16 kept (voice
  note).
- Dropped: the 17:06 skin-retry line ("(the skin retry is off by default)": skinretry2 made it on by default; its 18:20
  line stays); "VR: In the calibration room the front wall is clear of text ..." (the front board with the title and the
  right-hand Calibrations panel replaced both; voice-noted, the notes asked for exactly that); "VR: Put a bayonet on the
  super shotgun ... the bayonet stays on the open barrels" (voice-noted: "the bayonet is correctly positioned ... but
  the ring ... isn't"; the newer ring line stays).
- Merged: the loose bayonet's Thrust rows (new) + the Blade Thrust rows line (filed under "The toolgun") -> one line
  (bayonet_throw); "on vrropes, cut a rope and pick up the loose piece ... no lag" (voice-noted, scene
  vr_rope_touch_test missing) + "Cut the CUT ME rope ... the fingers and thumb keep the same closed grip" -> one line
  (ropecut).
- Reworded: monkeybars3's untagged line (now "VR:", a scene); the desk seat's two "Flat-screen or VR:" lines (the desk
  seat needs a headset host: now "VR:" lines in 13, "The desk seat").
- Kept word for word: the 16 voice-noted lines (their notes, under the cursor, are mostly about other things) and the
  two open lying-down fails. The calibration line "the board on your right still says where each calibration is in the
  menus" is voice-noted and kept as is, though calibpanels made that board a menu panel (its next line tests it).

## Scenes and checks

- New: guns_side_by_side (was {test:sysweap2}, missing), flat_grenade_wall (was {test:grenwall}, missing),
  vrropesdemo_bars (the monkey bars, `start 0 2040 -104 90` on the last platform).
- rigstudio_problems / rigstudio_posekeys (and rigstudio_armradius) under -flatscreenmode no longer end "a new game
  started meanwhile": `vr_rigstudio <kind>` in a running scene already on the studio's room keeps the scene's fresh map
  instead of loading it again (vr_rigstudio.cpp open_f).
- checklist_tests_check 493/0, checklist_fold_check 45/0, checklist_fails 2 open (the lying-down lines; was 3 with the
  retired D3D12 one), `vr_scenario validate` 405 files 0 errors, 170 tags 0 missing; runall OK: flat (-flatscreenmode)
  bayonet_throw grass_e1m1 tutorial_lesson1 rigstudio_armradius flat_grenade_wall rigstudio_problems rigstudio_posekeys
  7/0; VR guns_side_by_side vrropesdemo_bars vrcalibration vrcalibration_panels tutorial_lesson1 vr_prone_roll
  vrropesdemo ropecut prop_guns humrepl_variants barrel_quench mp_coop_flatseat 12/0. No menu row renamed: the
  vr_menu_path_check boards are untouched.

# Checklist sort: the lines since cltidy4 (cltidy5, 2026-12-04)

His ask (going to bed): "Please work autonomously overnight, tidy up and prepare the checklist + test scenarios once
everything is done." 278 item lines (66 unsorted, left by the ships since cltidy4 in [New]) down to 266: the Flat-screen
session 144, the VR session 122. His ticks and voice notes were read from his checkout (read only).

**Summary to pass on:** everything new since cltidy4 is in its place: kicks, the splitscreen fixes, pausing behind the
menu, the DLSS / Reflex / V-Sync / frame-limit rows, the procedural deaths, wall jumps off crates and monsters, the
lookout's ladder and its rope doorway, the calibration room, flat loose bayonets, prop guns, chains, rope physics, hot
blades and the narrower stagger steps. [New] is an empty heading again (later ships' lines land there). Every line has a
Test scene (1 new: blades); both check scripts pass. Start with the Flat-screen session's sections 2-5 (the menus,
pausing, loose bayonets, wall jumps, the lookout, ropes, kicks, staggers, deaths: almost all new), then the VR session's
sections 8-11 (calibration room, arm-swing, ropes and chains, prop guns, hot blades).

## Sections (before; after)

Before: [New] 66; Flat 1. Installer and start-up 10; 2. Menus and settings 2; 3. Weapons, items and the toolgun 5;
4. Movement, swimming and ropes 4; 5. Enemies, props, gore and mods 23; 6. Rig Studio and the other studios 20;
7. Multiplayer and splitscreen 39; VR 8. Start-up, calibration and menus 6; 9. Body, locomotion and climbing 11;
10. Weapons and reloading 9; 11. Melee, bayonets and embedded blades 9; 12. Enemies, props and gore 6; 13. Multiplayer
and splitscreen 33; 14. Pose Studio and Rig Studio 11; 15. Quest standalone 24.

After: [New] 0; 1. 10; 2. 8 (new "Display and graphics", "Pausing"; "The hub's Next Run panel" is now "World panels and
the hub's Next Run panel"); 3. 10 (new "Loose bayonets": the force-grab line moved there from "The toolgun"); 4. 13 (new
"Ladders and the lookout"); 5. 34; 6. 23; 7. 46; 8. 9; 9. 15; 10. 14; 11. 11 (new "Hot blades"); 12. 5; 13. 33; 14. 11;
15. 24.

## Retired (0)

`cl_retire_ticks.py --dry`: 0 retired, 39 kept (voice note): every ticked-Pass line has a voice note recorded while it
was under the cursor, so none retires (his rule: a note keeps the line). Most of those notes are about something else
(the cursor rests on a line while he talks about what he just tried); the ships since then answered many of them, and
their new lines are sorted here. 2 of the 39 were dropped as superseded (below), so 37 voice-noted Pass lines and the 6
ticked-FAIL lines (all voice-noted too) stay word for word. All notes, verbatim, at the end of this section.

## Merged (12 into 6)

- Wall jumps: "wall jump off the single low crate and the stack" + "on load the crates stand on the floor" -> one line;
  "wall jump off the ogre" + "the wall jump sounds like a short dull thump" -> one line (walljump_ents).
- Flat loose bayonet V: "press V at a grunt right beside you" + blades3's untagged "vrtesthall: ... press V: the bayonet
  stays in" -> one line (bayonet_throw; it had no {test:}).
- Flat lunges: "V at a grunt half a body width out of reach" + "the left button at a grunt a little out of reach" -> one
  line (both tunables named).
- Loose rope piece: "kick and push the loose piece" + "grip the loose piece: the fingers close round it" -> one line.
- VR frame rate (vrfps: the rows are flat-only now): "in VR no V-Sync or Frame Rate Limit rows" + "Frame Rate Limit 30 in
  flat, then play in VR" (both "Flat-screen or VR:" lines that need the headset) -> one "VR:" line.

## Dropped (6)

- The MG3 rope line in [New]: a word-for-word duplicate of the one in section 4.
- The old lookout line ("a short beam under the deck ... you mantle onto the deck through the railing's gap"): lookout2
  replaced the mantle with the doorway beam; its two lines (VR and flat) are in.
- "VR: on vrropes, reach up slowly for a hanging rope ... (Climbing > Rope Hand Push Speed, 120)" (ticked Pass, voice
  noted): ropephys retired that setting; the new "reach slowly ... it moves only when your hand model touches it" line
  replaces it.
- "EXPERIMENTAL, on by default (Climbing > Blades Cut Ropes) ..." (ticked Pass, voice noted): the switch is gone (his
  note: blades always cut ropes); the new "Blades always cut ropes" line replaces it.
- "VR: find a button that only one gun opens (a weapon-keyed button ...)" (voice noted, not ticked): no map has one (his
  note: "There is a note about a weapon keyed button. I have no idea what that means.").
- "Flat-screen: in the bayonet_throw scene take a loose bayonet off the floor with H ...": he confirmed (2026-12-04) the
  flat H grip looks right. The force-grab (mouse 4) line stays.

## Reworded

- Rig Studio, Natural Arms on by default: "Display > Natural Arms on: ... (if so, Natural Arms can become the default)"
  now tests it as the default (turn it off to compare); the Problems scan line scans on, then off.
- The blades ship's two hot-blade lines: unknown tags heat/bayonet/glow -> vr,weapons, and a real scene: the new
  blades.txt (vrtesthall, a wall torch, two loose bayonets, the dagger, an ogre, the shotgun in hand). They sit in VR
  section 11, "Hot blades".

## Kept as asked

- pouchspeed (he confirmed pouch + speed fixed; none ticked): one line each stays, the pouch ("put a magazine back in
  the split pouch") and the speed ("lower Crouched Speed, stand upright: full running speed").
- Flat bayonet V embed and the point-blank swing (fixed after his test by blades and bayonet6): the merged V line, the
  merged lunge line and the dummy-at-touching-range line, under "Loose bayonets"; the old FAIL line stays word for word.

## Checks

checklist_tests_check.py: 765 passed, 0 failed (it had 22 failures: the [New] lines' VR prefixes in the flat session,
the unknown tags, the untagged blades3 line and the missing blades scene). checklist_fold_check.py: its "first item's
text not on the page" check compared the first 20 characters, "Flat-screen or VR: w", which every either-mode line
starts with; it now compares the text past the prefix (one line).

## His voice notes on the kept and dropped lines (verbatim)

- **Flat-screen or VR: with Natural Arms now on by default, walk along the armed humanoids' li...** (not ticked; kept word for word)
  - vrstart_2026-12-03_23-28-07: "The ladder that is on the VR start hub map, the one at the lookout. If I try to climb in flat screen, the hands don't always attach to the rungs, but sometimes they attach to the wooden pieces that make up the lookout tower behind them."
  - vrstart_2026-12-03_23-28-52: "It would be nice if there was a small, let's say, wooden protusion or some sort of like wooden little piece on top of the lookout that popped out a little bit from the side so that they can attach a rope to it with a tool gun and make it also an option for the player to climb the lookout tower using a rope. I think that would be cool."
  - vrstart_2026-12-03_23-29-18: "I've noticed that when I open the checklist page on the menu, the shortcut sidebar to the left becomes icon only, so the titles of the buttons disappear, but there is more than enough space to keep the buttons in."
  - vrstart_2026-12-03_23-29-37: "I was saying, but there is more than enough space to keep the buttons in their entirety, so I don't understand why it becomes icons only."
  - vrstart_2026-12-03_23-29-59: "I've also noticed that when pausing, certain actions continue in the background. For example, if the player was swimming, the hands will continue swimming in the background of the menu, and I will hear swimming sounds, even though everything else is paused."
  - vrstart_2026-12-03_23-30-18: "Same for other animations. For example, if I swing a melee weapon and I pause while the swing is active by opening the menu, the swing will continue in the background until, you know, even if the menu is open. So I would like pausing to be sort of like consistent. Any sort of action the player takes an animation that is playing on the player IK should be driven in the same way. And pause should basically pause all of those and they should resume when the pause is removed."
- **Flat-screen or VR: with Graphics > Scaling > Upscaling set to DLSS, type in the menu's Sea...** (ticked Pass; kept word for word)
  - vrstart_2026-12-03_23-33-45: "So I noticed that NVIDIA Reflex is only usable when frame generation is off. By that I mean it's on by default if frame generation is on and I can only toggle it if it's off. However, if I turn the frame generation off in the menu before I am able to interact with the menu entry for Reflex, I need to close and reopen the menu again otherwise it will still be grayed out. I would like it to be updated immediately basically."
  - vrstart_2026-12-03_23-34-28: "I would also like the DLSS mode entry to be grayed out unless DLSS is selected as the upscaling mode just to make the menu a bit more readable to people."
  - vrstart_2026-12-03_23-35-08: "It would also be nice to have in the graphics options an ability to set frame rate maximum and also to enable and disable V-Sync. At the moment there is nothing like that for the V-Sync option if you have multiple choices instead of just on and off. I remember maybe there is like G-Sync or you can kind of select the strength of V-Sync. I don't remember the specific but I remember that modern games have more options for these sort of things. That would also be great."
- **Flat-screen or VR: in vrstart, on the platform before the teleporter turn left: the Next R...** (ticked Pass; kept word for word)
  - vrstart_2026-12-03_23-36-12: "For the world UI menus, at the moment, any interaction sound is the same as the one in the menus, which doesn't really fit the style because in the world, they look more like, you know, computer panels. So I would prefer some sort of a computer click or beep sound when you are pressing the menus widgets in the world, but keep the normal menu sounds the same just for the world UI panels."
- **Flat-screen: aim at a key, a powerup or an AD artifact out of walking reach (on a ledge) a...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-03_23-38-38: "The subsequent item also about carrying a box of shells and pressing a holster key also doesn't make any sense to me. Like if you are carrying a box of shells by grabbing it or force grabbing it, if you have enough room in your backpack for the shells, they will be grabbed automatically, which is the intended behavior also if you step over them. Like you would only interact with this as a prop or as an item if your backpack is full and at that point you can use it as a melee weapon or to throw it. But otherwise the behavior that is happening right now is correct, so I don't understand this item either."
- **Flat-screen or VR: take a loose bayonet in the free hand (flat-screen: H) and stab a grunt...** (ticked FAIL; kept word for word)
  - vrtesthall_2026-12-03_23-40-45: "So as you can see from the screenshot, sometimes the bayonet is held in a way that is floating, instead of being held properly after a force grab. I think again, this is the issue that the model would be touching the hand if it was extended or something similar, but then when the hand is in the grip pose, the models don't actually touch each other, so that should be fixed. And also, I've tried using it as a melee weapon in flat screen, but it seems that melee hits don't register if the player is standing exactly next to an enemy and using the bayonet. It seems that the melee hits just go through and don't really register as melee hits, so that should be fixed as well."
- **Flat-screen or VR: run and jump at a tall stack of crates, a live monster or another playe...** (ticked FAIL; kept word for word)
  - vrtesthall_2026-12-03_23-42-32: "When I loaded into the wall jump test for the crates and the enemies, like the checklist item that says you can wall jump up of crates or enemies, some of the crates were floating before settling down, so check if there's any issue with the physics at the level load time, because some crates were floating in the air before actually dropping down and stacking properly."
  - vrtesthall_2026-12-03_23-43-15: "I also don't seem to be able to wall jump off of crates at all. I've tried with different timings and different, you know, angles, but it never works. At least in flat screen it doesn't. I haven't tried VR. I can wall jump off of enemies, but I would like that to actually cause a reaction in the enemy. So they should be, you know, slightly pushed back or slightly staggered. Probably shouldn't be enough to cause a topple most of the time, but it probably should have the same effect as a one-handed shove if you wall jump off of an enemy. Also the default wall jump sound that happens when you jump off of an enemy or off the walls in a VR test hall map is, sounds like a heavy step, maybe like a heavy step of a shambler or an ogre, like it doesn't really fit. Just get a generic, you know, concrete impact sound that is short and, you know, like normal dull impact against a wall because this sound is a bit weird for the wall jump."
- **Flat-screen or VR: cut the CUT ME rope with the axe or the sword, tilting the blade as you...** (ticked Pass; kept word for word)
  - vrropes_2026-12-03_23-45-36: "So there's a bug that when I'm climbing a rope and I have an axe in the other hand, if I attack with the axe there is no swinging sound. I don't know why that's happening so try to figure it out and fix it."
  - vrropes_2026-12-03_23-46-01: "I've also noticed a regression in the rope hand poses in flat screen. The position seems correct, but the hand is open, so it's not really closed as a fist anymore, which looks kind of weird."
  - vrropes_2026-12-03_23-46-15: "And I also seem to be completely unable to cut a rope while I'm climbing it. Even if I precisely try to cut the rope itself, it seems that I have to not be climbing the rope to be able to cut it. I would like to also be able to cut it while I'm climbing it."
- **Flat-screen: swing the axe at the CUT ME rope from a step or two away (aim at it, the over...** (not ticked; kept word for word)
  - vrfiringrange_2026-12-03_23-55-38: "Like shoving, frontal kicks on enemies should not cause bleeding wounds and blood fountains. Like they should not cause any sort of bleeding at all. Stomping, however, should still cause bleeding, especially, you know, on a knockdown enemy. And other things that should not cause bleeding should also be the jump kick and the leg sweep. Those should be considered like blunt hits that don't cause bleeding."
- **Flat-screen: armed grunts with a nailgun, super nailgun, grenade or rocket launcher or thu...** (ticked Pass; kept word for word)
  - vrragtriggers_2026-12-03_23-50-28: "If I drop an empty weapon to an enemy and the enemy picks it up, if they have ammunition, they should reload it first before being able to fire it. At the moment, it feels like the gun just magically gets reloaded and then when I kill the enemy again, the gun is empty again. So I think what's happening is there might be a different ammo count for the enemy itself and it's not using the magazine count of the gun. I would like that to be consistent. So basically, if I drop a pistol with five rounds in the magazine and an enemy picks it up, they should be able to fire only five rounds before having to reload it, like it should be consistent for all weapons. If I dropped an empty gun, the enemy should pick it up and reload it immediately if they have the ammunition. If they don't have the ammunition, they should pick it up, realize that the gun is empty and discard it immediately and avoid picking it up again. So just make it like a system where the enemy understands what to do when the gun is picked up and that the ammunition count should be consistent when the gun is passed between the player, the enemy or even between players. You know, it should always be the same magazine count and it should be consistent everywhere. You know, it should always be the same magazine count and it should be consistent everywhere."
- **Flat-screen or VR: toolgun Armed Humanoid page: Alt Ammo On (beside Elite) on a nailgun or...** (ticked Pass; kept word for word)
  - vrragtriggers_2026-12-03_23-52-14: "Can you make it so that when the player does the flying kick move, the jump kick move, the leg gets extended and stays extended until the player lands or is about to land? So basically I should be able to, you know, begin my kick at the beginning of my jump and my leg should be extended for the duration that I'm in the air. Maybe, you know, it should get retracted as I'm touching the ground and if I hit an enemy during any moment where the leg is extended, that should count as a jump kick and at that point it should retract automatically. But the point is I want to be able to sort of like stay in the air with my leg extended and it should retract only when I'm about to hit the ground or if I hit something while it was extended. So it should work a little bit differently compared to a front kick basically. Thank you. Thank you."
- **Flat-screen or VR: shove or kick a grunt off a high ledge: it tumbles a little as it goes...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-03_23-58-35: "It seems as sliding into an enemy when they're near a ledge still triggers the old toppling animation where they just fall without flailing and without much rotation. It should use the same basically code path as the updated shove and kick interactions."
- **Flat-screen or VR: knock an armed grunt or enforcer onto its back, then walk slowly sidewa...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-03_23-58-53: "The same for the shoulder charge in VR."
- **Flat-screen or VR: kill a grunt with a rocket or grenade, and one standing on a ledge so h...** (ticked Pass; kept word for word)
  - vrragtriggers_2026-12-04_00-04-54: "The procedural deaths are a nice start. They need a little bit more work. Specifically, they killed by a shotgun or killed by a nail animations on grunts, for example. It seems that there is some sort of hidden force making them float a little bit while they are dying. Like their legs don't seem like they are supporting their body, but it seems like they are kind of like floating a bit and toppling while their legs are floating off the floor. So that definitely needs to be fixed. I like the random shots as they are dying. I like the flailing. Those are all good, but this needs a little bit of work."
  - vrragtriggers_2026-12-04_00-06-24: "I think what I would like to see for those animations where the enemy is killed like by a shotgun blast or super shotgun blast or a nail is pretty much the same as what happens today with the shove and the stagger. So like a few steps taken in the direction opposite to the hit. So they're trying basically to keep balance because that works really well. And then some random shots while they're flaying their arms with a chance, maybe not always, but I think most of the times they should shoot a few times while flailing and then basically collapse on the ground and die and have a few twitches while they're on the ground. I think the most important thing is replacing the sort of like floating behavior with what we have today with the steps for the balance that are used for the shoving and kicking impacts because those work quite well. And I think they would suit well to this sort of deaths."
  - vrragtriggers_2026-12-04_00-07-23: "The burn to death animation, procedural animation should also have a lot more flailing of the arms and legs. Like you can imagine that this person is on fire and they're just trying to flare the limbs as much as possible to react to the burning basically. So right now it feels a bit too static."
- **Flat-screen or VR: after a body (not a headshot) settles it often twitches a few times, we...** (ticked Pass; kept word for word)
  - vrragtriggers_2026-12-04_00-09-15: "After the head of an enemy has been decapitated or popped and its ragdoll collapses to the floor, you should always twitch a little bit. At the moment it doesn't seem like it does or maybe it's just too subtle but I would also love, I would always like to see some twitching after decapitation or head popping when the ragdoll hits the ground."
- **Flat-screen or VR: burn a grunt to death (flamethrower or a pyro's flame) and poison one (...** (ticked Pass; kept word for word)
  - vrragtriggers_2026-12-04_00-09-44: "I found a major issue when you have your shotgun out and then you press F7 to switch to the toolgun and then you press F7 again to switch back to the shotgun or you switch it by, you know, selecting from the holsters. The ammunition on the shotgun says zero, so it basically went away. If you reload it, then it still says zero even though the animation completes and you cannot shoot it. So there is some issue with the internal ammo counter after switching to the toolgun. Please look deeply into it, see if there's anything deeper that is causing problems. And obviously fix it and try to see if there is any, you know, worse consequence that is causing this."
  - vrtesthall_2026-12-04_00-11-15: "So the burning animation and the poison animation also have that sort of like floating issue I mentioned before where the ragdoll sort of like floats as they are toppling. I think those should also be combined with the stepping that I mentioned before. So the ragdoll should always use the sort of like shove, backpedaling or sidestepping animation depending on, you know, the direction the flames were coming from. And then as they use their legs to step in that way, the, you know, the arms should flail wildly because they're getting burned. So that, that should, that's, I think that's going to look much better."
- **Flat-screen: four splitscreen players start in four different hues (player 1's, then a qua...** (not ticked; kept word for word)
  - vrtesthall_2026-12-04_00-16-40: "So there is a test checklist entry for four people split screen. Is there a way to simulate it if I don't have all four controllers?"
- **Flat-screen: in a two-player splitscreen game, let one player get hurt: only that player's...** (ticked Pass; kept word for word)
  - dm1_2026-12-04_00-17-10: "It sometimes feels like I need to start a split screen game twice in a row to set the mode correctly. For example, I was starting a deathmatch in DM1 and the first time I tried, then the players always telefragged on spawn. It seems like there only was a single spawn point. Maybe the deathmatch mode wasn't set correctly. Then when I tried again with the same exact settings, it works. So check if there's anything like a lingering state that is causing problems there."
- **Run VR Calibration: its first step is the floor (no skip): hold a trigger, touch the floor...** (ticked Pass; kept word for word)
  - vrcalibration_2026-12-04_00-29-20: "So the Nuviaq calibration is very nice. I like the floor calibration. Just a few things to improve the experience. First of all, the room has a lot of text in front in the UI world text screens that makes it hard to read the calibration tutorial that appears in the front. I don't think there's any need for those. Just either move the text to a panel which is not in the front of the player, so that the background is, you know, doesn't have any text and it doesn't confuse the player reading what's in front of them. Or just make it shorter. There's quite a lot of information there which I think it's not useful. For example, the blood edge sizes. It's just random information there. The other thing that could be improved is there could be stickman animation of the floor calibration. I also was confused a little bit. You have to hold the trigger before getting to the floor. So that should be explicitly mentioned, like hold the trigger and then, you know, before going down, hold the trigger and then while holding the trigger, touch the floor. I think that would be easier to understand because it was confusing that you have to hold it before you reach the floor."
  - vrcalibration_2026-12-04_00-30-40: "It would also be nice if you could experiment with changing the stickman for an actual, you know, player model IK so that it looks a bit nicer rather than just the stickman and it would be cool if this player model was holding controllers in their hands. I think it would make it so much more immersive and easy to understand. So that would be a very nice addition if you could do that."
- **Take the headset off during a single player game for a few seconds, then put it back on: t...** (ticked Pass; kept word for word)
  - vrcalibration_2026-12-04_00-34-34: "I've recorded the pose data from the debug menu. I've tried my best to place myself in all the poses you mentioned."
- **VR: open the console (the menu's Console button or ~): it shows in the menus' colours with...** (ticked Pass; kept word for word)
  - start_2026-12-03_00-39-02: "In the menu, the setup bindings page for the VR controllers, it is not centered and exceeds the boundaries of the center region where the menu screen contents are supposed to be. So please center it, maybe tweak the layout so everything fits in there properly. I'm not sure about the other binding pages for the, you know, normal controllers or mouse and keyboard, but please check that does also fit the boundaries of the center region where all the menu content is supposed to be."
  - start_2026-12-03_00-39-54: "I'm not sure why there is an option for a reload button in the VR controllers. In VR, we reload either by you doing the immersive way with the magazines and shelves and so on, or by doing the simple way where you bring it to a holster. But I don't think we have ever supported a reload button. Please let me know if that's wrong. But in general, I don't think it's worth having that button for VR. Might as well just remove it completely and free up a binding and make it a bit more intuitive."
- **VR: Options > Locomotion, turn on Arm-Swing Sprint: the stick moves you at a middle speed...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-03_00-50-25: "The Armswing Sprint feels better now. I tweaked some values. Could you make this an option that is shown also in the tutorial panels during the places where the player can change their locomotion preferences and also add a general leniency multiplier to this feature that allows the player to tweak how lenient it is and basically should be just a single value that sort of makes it all around more lenient or less lenient and that should be part of the basics. settings. So not an advanced setting. And then the player can actually, you know, tweak it through that thing if they want to. And if they want to do a little bit of more refined tweaks, they can use the advanced settings."
- **VR: with Arm-Swing Sprint on and a gun in each hand, swing your arms in turn at your sides...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-03_00-54-25: "I found a bug with the arm swing sprint. It basically stops when it detects that the trigger is pressed. That shouldn't be the case or at least make it an option which is off by default. First of all, when the trigger is pressed, it doesn't always mean that the player is firing something. They could also just be grabbing something. When you grab a prop or a melee weapon, it's normal to also press the trigger and also players might actually want to fire or swing a melee weapon while they run. So first of all, make this not detect grips, only actual gunfire. So only when the trigger would actually fire a gun and then add an option to completely ignore it anyway if people want to fire it and that option should be on by default, but it should be a customizable advanced setting so you can actually restore the behavior of stopping the run if the player fires something."
- **VR: with Arm-Swing Sprint on, wave or pump one hand alone, or bob both hands together as i...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-03_00-56-21: "I've also noticed that when I was testing the Armswing Sprint, that when I was crouching in real life, the movement speed was the same as standing up. It should be slower. I don't know if this is something specific to the Armswing Sprint, or it also happens with the other modes, but in general, when the player is crouched in real life, then the movement should be a little bit slower. It should still be possible to do the Armswing Sprint, but the base speed and the max speed should be lower because the player is crouched. And I think it should be that case. That should be the case even if in other modes, not just Armswing Sprint. So check if this is something specific to Armswing Sprint. And if it is or isn't, anyway, just make crouch move slower by default and add an option to tweak the speed multiplayer when the player is actually crouched in real life."
- **VR: in the tutorial's settings room (and vrstart's pavilion) the Moving panel has Arm-Swin...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-04_00-35-52: "When I'm performing the arm swing sprint motions with my hands and arms, it triggers the swoosh sound like the slap sound. I think that should not happen. I don't want to hear that sound while I'm swinging my arms. Only if I'm actually doing a punch or a slap or a melee attack."
  - vrtutorial_2026-12-04_00-40-48: "Yeah, I think for some reason, after leaving some test sessions for the armswing, the base speed was lower to the base speed that I should have in the armswing mode when it's enabled, but also in the normal mode, and so it never got reset to my desired running speed for some reason, so that might be the problem, please, please look into it."
- **VR: crouch for real and walk with the stick, in every speed mode (walk, run, Arm-Swing Spr...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-04_00-39-08: "There is something wrong with the speed calculations or the player base speed as I was testing stuff around and I was decreasing the crouch speed multiplier and so on and I was getting into the test sessions where I was testing the arms wing it feels like the base speed got slower and slower for some reason and even if I was doing the arms wing the speed didn't seem as fast as before so can you check if there's anything accidentally affecting the player base speed maybe some setting that is lingering between test sessions or some multiplier that's getting applied to the base speed when it shouldn't maybe the crouch one is being applied to the standing speed as well or something like that I'm not sure what's wrong I wasn't really able to to understand the reason why this happened"
- **VR: lie down flat on your back (face up), then raise your head and shoulders to look down...** (ticked FAIL; kept word for word)
  - vrtesthall_2026-12-03_00-59-17: "So the laying down detection is not really working properly. I think there are a few things that are contributing to this. First of all, sometimes it feels like the floor offset is not precise. So my feet and my hands are not precisely touching the real life floor. So what I would like you to add is an option to calibrate the floor interactively in the height and floor calibration menu. I should be able to press a button and then I should have to basically have one or my, or both of my controllers either stand on the floor and..."
  - vrtesthall_2026-12-03_00-59-53: "So actually let's do it this way. The way it should work is I put one of my controllers on the floor and I hold the other one in my hand and then I press the button on one of the controllers and the system is going to calculate the floor offset by basically detecting how low the other controller is and that would be the baseline of the floor. I remember that's how a few VR headset setup systems do it and I think it's quite effective. So that would be nice and it would be like basically either part of the VR calibration or just another button that's in the height and calibration settings that will help people just get the perfect calibration. What we could actually do is you know how at the end of the VR calibration steps there is a prompt that asks you whether you want to calibrate your holsters. We could also do the same with the floor so that the player actually does that as well or maybe if that would affect the VR calibration we could do that."
  - vrtesthall_2026-12-03_01-00-53: "Maybe, I was saying, maybe if that actually could affect the VR calibration quality, at the beginning of the VR calibration process, we could ask the player to do it, to put one of the controllers on the floor and calibrate the floor height then, then begin the VR calibration and then at the end ask for the holsters. Let me know what you think, but I think having an interactive floor offset calibration to accurately get the position of the floor in real life and match it with the position of the floor in the game would be great for calibration purposes."
  - vrtesthall_2026-12-03_01-01-21: "The other issue is that when I'm laying down in real life, it doesn't seem like the VR system understands when I'm actually laying down."
  - vrtesthall_2026-12-03_01-01-31: "Or when I'm crouching, it feels like there is a disconnect there. So one of the things we could do is have some sort of debug recording system where if I turn it on and then I lay down different poses that you asked me to, I could press a button when I'm in the right position and collect some data. And then you will be able to understand what the data looks like when I'm lying down. And based on that, you could improve your detection mechanism. So what I was thinking is some sort of process where I get into a debug menu, I press a button and I get teleported to a blank map. And then the system just asks me to lay down and press a button when I am belly down, belly up, maybe a little bit on the side, maybe belly up with my torso slightly bent. So I collect a few poses, a bunch of data, and that could be basically a laying down calibration process. I don't really want to expose that to the user yet. So we could use it just as a debugging tool so you can improve your algorithm and hopefully there's going to be enough to make it accurate in all cases and for all body types. Does that make sense?"
- **VR: in the ropes hall climb a rope, a chain and a pole hand over hand: no grunt on any pul...** (ticked Pass; kept word for word)
  - vrropes_2026-12-03_01-05-25: "I've noticed that large props like crates and barrels interact with physical ropes and chains and the player's hands also and body also interact with it a little bit but when you're holding a weapon or a melee weapon like a sword or a spear it doesn't really interact."
  - vrropes_2026-12-03_01-05-43: "It, I was saying, it doesn't really interact with the physics of the rope at all. It would be nice if you could push the rope around using a spear, a sword, and in general, you know, make it feel like you are touching it and pushing it around with those weapons. Basically, your hand, any small prop, big prop weapon body should be able to push the rope around like any other physics prop."
  - vrropes_2026-12-03_01-06-13: "I would also like an experimental option on by default that allows the player to cut ropes with bladed weapons. So if you hit a rope strong enough with an axe, sword, or anything that has a sharp blade, definitely not a blunt object, then the rope would be cut at that position where it was hit. And, you know, if the part that stays attached to the ceiling would still be climbable, the part that now is sort of like loose would be just basically a physical rope that you can grab and move around and carry with you, but it wouldn't be useful just, you know, for immersion purposes, it would be there and interactable. I think that would be a nice..."
  - vrropes_2026-12-03_01-07-01: "I think that would be a nice little immersive addition and make ropes feel a bit more real and just add a little bit of sound effect and particles when the rope is cut just to give it a little bit extra oomph and make that option on by default but remind me to test it, I might want to disable it if it's not good but I think it would be a nice little option to have."
  - vrropes_2026-12-03_01-07-29: "Also pay care and attention to cutting horizontal ropes. When you cut a horizontal rope, you might get into a point where it becomes a vertical rope that you can climb if it falls down because of gravity, which would be interesting. But it could also get into weird angles which are very close to the floor or not really climbable. So that should basically be supported. The system should understand when a rope is in a certain position that makes it climbable or not. Obviously to be climbable, it always needs to be attached to something at at least one of the ends. If it's detached completely, it's just like a cosmetic physical prop. But if it's attached to at least one end, then it might be climbable depending on its angle and everything. So keep that in mind. That should be possible too."
  - vrropes_2026-12-03_01-08-19: "Another cool thing that should be possible is that if the player is hanging onto a rope with one hand and cuts the rope using the other hand, maybe by holding an axe or a sword, then the player should keep holding onto the rope that was cut if it's the part that falls down, but it should fall with it. So basically allowing the player to cut the rope at a certain point and swing with it. If the player is holding the remaining part of the rope, then the player is going to stay attached and that's going to be fine. One use case I can think of this that would be really interesting is if there is a long horizontal rope and the player cuts it like in the middle."
  - vrropes_2026-12-03_01-09-01: "I was saying if there is a long"
  - vrropes_2026-12-03_01-09-05: "I was saying, if there is a long horizontal rope, the player is hanging from it, and he catches the rope behind him with an axe, then the rope would actually fall down like a Tarzan's wing, and the player should be able to stay attached to the part of the rope that is falling down, gain momentum, and perhaps use the cut to cross a gap or something like that. You can add some test scenarios in the VR Ropes map to try out. I think it would be really, really cool. I think it would be really cool."
  - vrtesthall_2026-12-03_01-02-45: "And that same process could ask me also to crouch, so and basically squat as low as I can or squat a bit higher, so basically could get calibration regarding all the various phases, like how much I can crouch and when to draw the line between crouching and laying down, and if it works out really well, we could actually make it part of the VR calibration process, so let's keep that in mind."
- **VR: on vrropes, reach up slowly for a hanging rope and grip it: the open hand no longer pu...** (ticked Pass; dropped (see above))
  - vrropes_2026-12-04_00-42-16: "So the change that you made makes it so that hands never push ropes at all. I still want hands to physically make ropes react just when they're very close and, you know, not overly so, but right now they don't react at all, which is even worse. I still want hands to physically make ropes move and chains move, just that it should be like almost when the model touches, so no more than that, and I should still be able to grab the rope even if the hand is disturbing it a little bit, but right now it's worse than before because the hand just goes through without any physics."
  - vrropes_2026-12-04_00-45-24: "Okay, sorry, I just noticed that there was a setting to decide how fast a hand must move to push a rope. I lowered it. The problem is that I think it's not about the rope getting pushed, it's that the hitbox of the rope is bigger than it should be, so it is hard to grab it because of that. The rope hitbox should more closely match its thickness and its model for any kind of interaction, the hand, the weapons, the player body. At the moment it feels like the player body can touch the rope from very far away, the hand feels like it's touching the rope way before than it should, so there shouldn't be a minimum velocity for the hand or anything else to interact with the rope, but the rope hitbox should be smaller and more accurate, basically should almost entirely match its visual size and thickness. At the moment it's way too big and inconsistent."
  - vrropes_2026-12-04_00-46-57: "Especially pieces of ropes that have no hanging points anymore, so completely cut pieces of rope without any point pinned to a wall or to a ceiling, so basically free pieces of rope. Their hitbox seems huge, the player can push them like from almost half a meter away by walking towards them, which is way too much, and also it's really hard to grab them with the hands and manipulate them. The other thing that I noticed is that if the player pushes them, they sometimes appear to sort of like shrink, and the braiding sort of like moves with the rope changing shape, which is kind of weird. The braiding should be consistent, and the leg should be consistent. So these are like very small things, but if you could fix them and make them much more consistent and nice, that would be great. Other issue of notice with the ropes, especially the ones that have been cut off and that are like freestanding on the ground, the pose for grabbing them doesn't seem to put the rope in the middle of the hand. You sort of like grab it, and it floats away from the hand. It should sort of use the same pose as when you're climbing it, basically. The part of the rope that you grabbed should sit straight in the middle of the hand, and the hand should be grabbing it. At the moment, it's floating a little bit away from the hand. You should use the same pose."
- **EXPERIMENTAL, on by default (Climbing > Blades Cut Ropes): swing the axe or sword hard thr...** (ticked Pass; dropped (see above))
  - vrropes_2026-12-04_00-49-04: "So weapon to rope collisions like the spear seems quite accurate. It seems like the player's body and the hands are using a different path that looks worse and is less accurate. So maybe make everything consistent as inaccurate as possible, as I mentioned before. But it seems like the weapons right now are quite good."
- **VR: holding the spear with both hands, grab a rope with the hand on the pole: that hand gr...** (ticked Pass; kept word for word)
  - vrropes_2026-12-04_00-50-14: "So the Blades Cut Rope features definitely should not be experimental. It's something that we want to support always. It's really, really cool and enables a lot of new cool interactive things that are unprecedented in VR gaming. So let's make it a non-experimental feature. Let's make it always on by default and remove any code path where it doesn't exist. It should be a on by default feature that cannot really be turned off. Let's avoid complexity and having more branches and switches for no reason."
- **Immersive reloading, a nailgun in hand: it has no ammo button, and the ammo pouch is split...** (ticked Pass; kept word for word)
  - vrtesthall_2026-11-30_17-41-09: "The ammo switch button on the nail pistol for the simple reloading mode needs to be a little bit up. At the moment it sort of almost interferes with the trigger. So I think the horizontal position is good but vertically needs to go a little bit up so it stands clear of the trigger and the trigger guard."
- **VR: with immersive reloading and the nailgun or nail pistol, carrying only plain nails: th...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-02_17-38-07: "A few more inconsistencies with embedded weapons. If I have a revolver with a bayonet on it, and I embed it into an enemy, I can press the eject button to open the cylinder, and I can press it multiple times to eject the spent shells and all the other shells, so that's working just fine, but I can reload it. If I try to put shells into the embedded revolver's open cylinder, even if there are empty spots, it just doesn't work, so that should be fixed."
  - vrtesthall_2026-12-02_17-38-46: "Another inconsistency is if I embed the revolver into an enemy with the bayonet and then I press the eject button and the cylinder opens, if I release my grip from the revolver, the cylinder will automatically and suddenly reset to this closed position so it doesn't retain its state. So again, I think what I would like you to do is to systematically think how to fix and prevent all these issues. In general, the state of the weapon should be defined in a single place and it should be shared regardless of where or whether I'm using the weapon in my hand or holding it from any arbitrary part of it or if it's a prop or if it's embedded so that there is no possibility of the state being inconsistent between all these states. I think that is the right to fix, so please look into it and make sure that weapons always carry their state consistently and allow all physical interactions like reloading, ejecting, embedding and so on regardless of the state they are in and in a consistent manner."
- **VR: holster a lava nailgun, a plasma thunderbolt or an AD Widowmaker: its ammo screen show...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-04_00-57-11: "It seems like that when my ammo pouch is split between the two types of ammo, for example, I'm holding a nail gun and I have both lava nails and nails in my backpack, and my pouch has the lava nails on the left and normal nails on the right, it seems that if I detach a magazine, like a normal nail magazine from the gun and try to put it back into the ammo pouch, it gets rejected. I've tried this with also the cell magazine and the thunderbolt, it also seems to get rejected, I don't know what's the actual reason, but I hear like the rejection sound and the magazine, I cannot put the magazine back into the pouch for some reason, I don't know if it's related to the new split ammo pouch work or something else."
  - vrtesthall_2026-12-04_00-58-08: "But then after trying again and dropping the gun and picking back up it started working so there might be some inconsistency in the code paths or something like that just please review everything and make sure that you figure it out because it's a bit frustrating and I don't understand if it was my fault or if there's something wrong in the system."
- **Heavy revolver: the pouch gives a taped pair of blue slugs that loads two chambers at once...** (ticked Pass; kept word for word)
  - vrtesthall_2026-11-30_17-43-51: "Yes, I confirmed that the heavy revolver has the same issue when embedded as a super shotgun. If I press the eject button and I open the cylinder while it's embedded, first of all, visually the cylinder will not open, so it will stay closed even though I hear the sound. And then if I press it again, then the cylinder will open, but then there will be a ghost revolver spawned in my hand, and if I detach the grip from the actual gun, then I will be holding this ghost revolver instead, which is very weird."
- **VR: Swing the heavy revolver's cylinder out (eject), then holster it: it stays swung out i...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-03_01-10-30: "One more feature request. If I eject revolver shells that are not spent towards the ammo pouch and they physically collide with the ammo pouch, they should be, you know, put back in the pouch instead of falling through it and on the ground. So that's a way that the player could recycle some rounds just by."
  - vrtesthall_2026-12-03_01-10-48: "Them from the revolver into the pouch if they wanted to."
- **VR: with a super shotgun lying on the floor, strike its barrels hard from above: it breaks...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-04_01-01-59: "When a super shotgun is in its open state as a prop, then the attachment point for the bayonet is not correctly placed. It doesn't follow the broke apart barrels. It stays in the same position as it would be if the shotgun was closed, the super shotgun."
  - vrtesthall_2026-12-04_01-03-19: "When the revolver is in prop form with an open cylinder, the cylinder doesn't contribute to its collision mesh, so it goes through walls, it should contribute, and also I don't seem to be able to close the cylinder or spin it while it's in prop form by using my hand, or to eject the shells by pressing the back of the cylinder while it's in prop form."
- **Pick up a weapon lying on the floor by hand: the hand gives a short buzz as it takes it. {...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-04_01-04-12: "I do seem to be able to reload it, though, when the revolver is in proper form with the cylinder open, so that works. It's just that the other interactions don't seem to be working for some reason. As always, try to solve these things systematically, not, you know, just a hard-coded path for the revolver cylinder, but try to figure out why those interactions only work when the revolver is held in the player's hand, and make them work generically in every situation."
- **VR: hold a bayonet shotgun by its pump only, stab a dummy so it sticks: the hand stays on...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-03_01-12-04: "Yeah, so stabbing with a bayonet while holding from any arbitrary weapon position doesn't seem to work well yet. So first of all, if I hold the shotgun by the pump while a bayonet is attached, and then I try to stab the target dummy or an enemy with it, it just doesn't seem to register the bayonet, it just seems to basically register as a normal melee attack. If I hold the shotgun in a slightly different position, like close,"
  - vrtesthall_2026-12-03_01-12-28: "Sorry, like closer to the handle, but like from the top of the shotgun, I can sort of get it to stick in the way that I want. So I don't understand why it only works with some grips and not some other grips. At the same time, if I do that and then..."
  - vrtesthall_2026-12-03_01-12-45: "Sorry, my audios keep cutting out, I'm sorry about that. And at the same time, I was saying if I do hold the shotgun from a place that is not the handle, and I manage to stick it into the enemy, and then while it's stuck into the enemy, the hand position is correct, but once I unstick it, then, and I basically completely unembed the bayonet, then the hand, again, gets transported automatically onto the handle rather than staying where it was before, which is something that also needs to be fixed."
  - vrtesthall_2026-12-03_01-14-05: "Okay, so I think I have a hint regarding what might be going wrong with the bayonet sticking issue I just mentioned. I think if you hold the weapon from any arbitrary point, which is not a hotspot, like the actual pump, then it sort of works. But if you're holding it precisely from a hotspot, which is supposed to be for 200 weapon handling, it doesn't seem to stick. I'm not 100% sure this is the case, but maybe check if there is any difference in the way that the system detects these sort of interactions. Maybe when you're holding the weapon through a hotspot only, so, you know, the case where you first were holding the weapon 200, like a normal weapon, and then you release the main grip, but keep holding it from the offhand, maybe that is counted as a different sort of like code path compared to when the weapon is being held as an arbitrary prop from any part of its model. So that might be the case. Just make this work consistently, and not just for the bayonet, but in general, if I'm holding the weapon from a 200 hotspot after releasing the main handle, then issue hacked, like any other point where the prop is being held to, so like a normal, basically, prop holding state. That's it. That's it."
- **Take a bayonet off a shotgun and hold the loose bayonet in your hand; stab a grunt with it...** (ticked FAIL; kept word for word)
  - vrtesthall_2026-12-04_01-06-49: "I wasn't able to get a loose bayonet embedded into an enemy. I tried throwing it on the training dummy. It just bounces off and deals some damage, and I tried also putting it in the training dummy with a melee attack, but it's detected as a punch, so there is something wrong with the bayonet embedding when it's on its own. When it's attached to a gun, it seems to work fine. It's only when it's on its own that it doesn't seem to embed properly."
- **VR: a loose bayonet held in a torch's fire glows and its stab sets a monster alight; fit i...** (ticked FAIL; kept word for word)
  - vrtesthall_2026-12-04_01-08-42: "I am able to heat up a bayonet when it's attached to a weapon so that works however it doesn't really look like it's glowing when it's attached to the weapon it just looks the same so that also needs to be fixed. Functionally it works fine though it still embeds and lights enemy up on fire but visually it doesn't actually glow or look red."
  - vrtesthall_2026-12-04_01-09-45: "A dagger attached as a bayonet stays bloody, so the bug was fixed, so its texture is consistent in all its forms. However, I can heat up a dagger when it's loose as a weapon onto a fire to make it a heated blade, but it doesn't seem possible to heat it up while it's attached as a bayonet. So, again, that should be consistent too. Any sort of bladed weapon, like bayonets, dagger, swords, I should be able to heat them up, whether they are in prop form, like laying on a table and I put the fire next to them, or I put them on a fire and leave them there, or I hold them in my hand and I put them on a torch, or I hold a torch in my hand and a weapon in the other. So all of these things should work consistently, including when these weapons are used as bayonets."
- **VR: bloody the dagger on an ogre, then put it on the shotgun as a bayonet: the bayonet is...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-04_01-07-44: "I also don't seem to be able to put the bayonet into a flame to make it heated up. My hand always gets burned first and the bayonet doesn't seem to react to the fire at all. Maybe it's the collision box of the bayonet, maybe it's something else, but it doesn't seem to work. Like bayonets as loose props don't seem to behave consistently as metal bladed melee weapons."
- **VR: take a bayonet off the shotgun (or pick a loose one) and throw it point first at the w...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-04_01-10-49: "Loose bayonets seem to stick to walls. It's just enemies that it doesn't seem like they stick to."
- **VR: Hold a sword by its blade near the point and thrust it point first into a grunt: it st...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-03_01-17-21: "So sticking a sword or a bladed weapon from an arbitrary point works perfectly. You could check if we already have the same issue I did in checking game that I mentioned before, whether using a hotspot or an arbitrary point could cause issues with the sticking behavior, but I didn't test that. One thing I noticed that I don't like is that when you try to unstick the sword that is embedded into an enemy, no matter where you try to grab the sword, the hand always automatically jumps to the handle. So you're not able, for example, to unstick a sword from, let's say, the middle of it or by holding the blade. If you try to grab the blade, then immediately as you press the grab button, your hand will teleport into the main handle. So it would be nice to be able to basically grab the embedded weapons anywhere on their body and unstick them from that position and keep holding them from that spot. Obviously, if you grab near the handle with a certain leniency, it should snap."
  - vrtesthall_2026-12-03_01-18-24: "I was saying, if you grab near the handle with a certain leniency, it should snap to the handle, because usually that's what the player wants to do, but if the player is obviously far away,"
  - vrtesthall_2026-12-03_01-18-32: "But if the player is obviously far away from the handle and they're grabbing, for example, part of the blade or almost the tip of the sword, or if it's like a gun with a bayonet and they're not grabbing near the handle but they're grabbing a completely different part of the gun, then obviously we should allow the player to unstick and embed the sword or the weapon from that outer position without jumping automatically to the handle. And when the sword is fully unembedded by following the same rules as, you know, would have followed by pulling it from the handle, then the player's hand should be holding that weapon or sword or whatever from the exact point where they were held."
  - vrtesthall_2026-12-03_01-19-11: "From the exact point where they were holding it while they were unembedding it, even if it was not the handle."
- **VR: stab a sword or bayonet gun into a grunt and let go, then grab it on the blade or barr...** (ticked FAIL; kept word for word)
  - vrtesthall_2026-12-04_01-11-30: "So if I grab a sword by a different part that is not the handle, while it's embedded into an enemy, and then I pull it out, I can correctly pull it out, but when I do pull it out, my hand is grabbing it from very far away, so maybe like 30 centimeters away from the blade itself, and it's basically floating in the air, and I can move it as if I'm grabbing it. So there is something wrong with the position of the hand onto the blade after it has been removed from the embedded state, when it was being held not from its main handle. Please fix that."
  - vrtesthall_2026-12-04_01-12-38: "Same with the axe and the other weapons. There is a discrepancy in the grip when I un-embed them, not by the main handle, and it looks wrong. It can be floating away from the hand a little bit, so that needs to be fixed."
- **VR: Stab a nailgun with a bayonet into a grunt, keep holding its grip and press eject: the...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-03_01-20-29: "So embedding a nailgun and pressing eject correctly ejects the magazine when the nailgun is embedded and I can still reload it with another magazine. One thing I noticed that doesn't seem to work is grabbing the magazine itself and pulling it out while it's embedded, which is something that would probably be fixed by the previous voice messages where I was explaining that it always snaps the handle, so it doesn't kind of allow you to grab other parts of the gun. Another thing that doesn't work, which I was surprised about, is that if I grab another magazine or a prop and I try to knock out the magazine from the nailgun by hitting it with the other magazine, it just doesn't react to that collision. I think this should work, like, if the weapon is embedded into an enemy, it should still work as if it was in your hand, so there is no reason why the magazine collision, sort of like reload, works only when the gun is in your hand but doesn't work when the gun is embedded. That should be a consistent code path shared regardless of how the gun is used, like even if the gun is on the table and lying on the table, I should be able, and there is a magazine inside it, I should be able to, you know, grab another magazine or something like a prop and clearly hit the magazine to make it fly out and I should be able to reload it while it's on the table and so on. You know, all these interactions should work regardless of whether the weapon is in your hand, it's in a prop state, it's embedded and so on, so make sure that all these code paths are consistent and they work regardless of the state of the weapon and that the state of the weapon is always retained and propagated regardless of its state and whether it's on a holster or a table and so on. Just make sure this weapon system is nice and bulletproof and flexible because it brings many possibilities to the various VR interactions that we have, so it's really cool to, if this could work consistently."
- **VR: hold a dagger, a sword and a bayonet shotgun over a stone floor and let go from a stil...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-03_01-24-15: "So I can confirm that a dagger, sword, and bayonet attached to a weapon all stick to the floor consistently when thrown or dropped in the right direction with enough force. The thing that doesn't work, which I would like you to fix, is the bayonet itself. It should be possible to use it as basically a sort of like a makeshift throwing knife, a melee weapon. So the bayonet itself should also stick to the floor, to the walls if it's thrown. When the bayonet is thrown, it should fly point first, just like a dagger, and it should also be able to embed it into enemies and unembed it from them. So it should act like a very basic makeshift dagger that deals lower damage and it's, you know, not very nice to use. Another thing I noticed is that the bayonet makes kind of like flashy sounds when it hits walls and things, so it should make a metallic sound instead."
  - vrtesthall_2026-12-03_01-25-56: "Another thing I noticed, which is minor, but does demonstrate a lack of consistency in the value systems that we have, is if you grab a dagger and you use it to attack some enemies so that it gets bloody, and the dagger texture becomes bloody because of the blood that lands onto it, if you put it on the ground as a prop or in one of your holsters, the blood will correctly be displayed in the same way that it was before, so it is retained, but if you attach it as a bayonet, it will basically be clean, so the dagger goes back to this previous state when there is no blood, so I think that also demonstrates that maybe we are handling this path not consistently in the code, I would like the dagger to be the exact same dagger that we had before with the same bloody patterns, the same properties, and so on. At the moment, what probably just matters is the bloody textures, but imagine in the future, for example, we add special daggers with special properties or durability or something like that, then all of those things should also be carried on to the bayonet state as well, so I just want all of these things to work consistently, the state should be..."
  - vrtesthall_2026-12-03_01-27-11: "Independently of where the thing is and how it's used, and in this case, you know, the actual practical thing."
  - vrtesthall_2026-12-03_01-27-19: "In this case I was saying the actual practical fix is to just make the bloody texture retained when the dagger is used as a bayonet, but design and fix it in such a way that if we ever add more things that could be retained as a property of a weapon, they would also be retained when they are attached as a bayonet, if that makes sense."
- **VR: throw a crate or the brick at a grunt: it hurts and staggers him; thrown at his face i...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-04_01-15-35: "When the grunts and other armed humanoids are staggered and pushed back and they're trying to keep balance by using their legs and backpedaling or sidestepping, their legs still get way too far apart, way too wide. It can look like they're doing the splits. So they definitely need to stay a lot more closed when they are backstepping or sidestepping and they shouldn't get very, very wide. Otherwise it just looks very weird and very unnatural at the moment they are way too wide."
- **VR: find a button that only one gun opens (a weapon-keyed button; no scene puts you at one...** (not ticked; dropped (see above))
  - start_2026-12-04_01-18-09: "There is a note about a weapon keyed button. I have no idea what that means."
- **Watch armed grunts with two weapons: they still pair guns with guns and blades with blades...** (ticked Pass; kept word for word)
  - vrtesthall_2026-12-04_01-19-06: "The grunt firing animations, specifically the grunt not all-arm humanoids, they seem to have his head turned a little bit to the side when he's firing, which kind of looks weird, because it doesn't look like he's looking at the target whilst firing, it seems like he's looking to the side during firing a gun. I think it's a quake with the firing animation, specifically, so if you can resolve that and make the grunt face, you know, its target rather than look to the side, that would be great."

# Checklist sort: the lines since cltidy3 (cltidy4, 2026-12-04)

His ask: "Please tidy up the checklist, I will do a few test runs". 275 item lines (54 unsorted, left by the ships since
cltidy3 between the [New] heading and section 1) down to 268: the Flat-screen session 135, the VR session 133. His
ticks and voice notes were read from his checkout (read only).

**Summary to pass on:** everything new since the last sort is in its place: stagger and shoves, sent-flying falls,
deaths and last shots, the Death Studio, Rig Studio's Natural Arms / Problems / grips, the new AD gun models, voice
notes, alt ammo. The [New] section is empty. Every line has a Test scene (4 new: ragflail_rise, ragflail_ledge,
rigstudio_posekeys, stagger_trio); both check scripts pass. Nothing ticked was retired (no tick matches a current line,
exactly or by meaning); the 12 voice-noted and 2 failed lines are word for word.

## Sections (before; after)

Before: [New] 54 (under no section); Flat 1. Installer and start-up 10; 2. Menus and settings 4; 3. Weapons, items and
the toolgun 4; 4. Movement, swimming and ropes 3; 5. Enemies, props, gore and mods 19; 6. Rig Studio and the other studios
7; 7. Multiplayer and splitscreen 43; VR 8. Start-up, calibration and menus 8; 9. Body, locomotion and climbing 13;
10. Weapons and reloading 17; 11. Melee, bayonets and embedded blades 11; 12. Enemies, props and gore 14; 13. Multiplayer
and splitscreen 33; 14. Pose Studio and Rig Studio 11; 15. Quest standalone 24.

After: [New] 0; 1. 10; 2. 7 (new "Voice notes"); 3. 10 (new "New gun models", "The toolgun"); 4. 5 (Ropes); 5. 40 (new
"Shoves and staggers", "Knockdowns, falls and hanging from ledges", "Deaths"; Gear looks, Armed humanoids); 6. 20 (new
"The Death Studio", "Rig Studio: Natural Arms, Problems and grips"); 7. 43; 8. 8; 9. 14 (the VR spear-on-rope line);
10. 20 (new "New gun models"); 11. 11; 12. 12 (new "Shoving grunts"; Armed humanoids +3); 13. 33; 14. 11; 15. 24.

Moved from the VR session to the flat one (either-mode lines, sitting under the VR Survival Arena heading): the three
deathgun lines (holding the gun dying, last shots, dropped at once) and the two ledge-hanger lines (ledgebreak).

## Retired (0)

`cl_retire_ticks.py --dry`: 0 retired, 12 kept (voice note). A fuzzy match of every line against every tick (difflib,
0.6) found one candidate only, the splitscreen hurt line against an older tick about screen-edge blood (a different
check): not a match. His voice notes for the 12 kept lines are listed verbatim at the end of this section.

## Merged (9 into 4) and dropped (2)

- Off hand back on the gun after a one-hand shove: offhandreach's enforcer line (Off Hand Regrip), regriptight's
  "off hand goes back onto the front of its laser rifle" and enfrig's grunt/enforcer/crossbow line -> one line, new
  scene stagger_trio (the three side by side).
- Downed aim: "step sideways round it: its gun arm comes round smoothly" + "walk slowly round ... its gun follows you
  steadily" -> one line (agrunt_ragfire).
- Flat spear on a rope: flatrope's two lines (one also naming the rocket launcher) -> one line (flat_rope_spear).
- VR rocket launcher: the grips/back-blast line + the magazine-box line -> one line (rocket_soldier_launcher).
- Dropped as superseded by rigauto1b's lines: rigauto1's "Natural Arms on and off ... say whether it looks more natural"
  and "Scan All ... about 464 -> 412" (now "Natural Arms on: ... as good as with it off" and "about 451 -> 345").

## Reworded (untested lines) and scenes

- Self-contained: the enforcer and crossbow knight backpedal lines (they said "the same backpedal" as a VR line).
- The toolgun weapons page line got its prefix ("Flat-screen or VR:") and scene flat_toolgun (was hub_start: no toolgun).
- The hose line: "VR:", the flamethrower in hand (scene flame_thrower, was enftank where only enforcers hold it).
- Death Studio's armed lines: the stray {scene:deathstudio_armed} tag made their {test:deathstudio_armed}, tags fixed.
- Seed from Hotspot -> rigstudio_posekeys (was agrunt_strikes, melee only); grip_handframe -> humscheme_lineup (guns).
- New scenes: ragflail_rise, ragflail_ledge (the two missing ones checklist_tests_check reported), rigstudio_posekeys
  (missing), stagger_trio. `vr_scenario validate`: 387 files, 0 with errors, 268 tags, 0 missing; runall: the new and
  newly used scenes OK (flat ones under -flatscreenmode); rigstudio_posekeys OK in VR mode, and under -flatscreenmode
  ends "a new game started meanwhile" like the existing rigstudio_problems does there (the Rig Studio restarts the map:
  a runall artifact, not the scene).

## The kept lines' voice notes (verbatim; the 12 voice-noted lines and the 2 failed ones, under the cursor when recorded)

- **VR: open the console (the menu's Console button or ~): it shows in the menus' colours with...**
  - start_2026-12-03_00-39-02: "In the menu, the setup bindings page for the VR controllers, it is not centered and exceeds the boundaries of the center region where the menu screen contents are supposed to be. So please center it, maybe tweak the layout so everything fits in there properly. I'm not sure about the other binding pages for the, you know, normal controllers or mouse and keyboard, but please check that does also fit the boundaries of the center region where all the menu content is supposed to be."
  - start_2026-12-03_00-39-54: "I'm not sure why there is an option for a reload button in the VR controllers. In VR, we reload either by you doing the immersive way with the magazines and shelves and so on, or by doing the simple way where you bring it to a holster. But I don't think we have ever supported a reload button. Please let me know if that's wrong. But in general, I don't think it's worth having that button for VR. Might as well just remove it completely and free up a binding and make it a bit more intuitive."
- **VR: Options > Locomotion, turn on Arm-Swing Sprint: the stick moves you at a middle speed ...**
  - vrtesthall_2026-12-02_17-31-02: "I cannot get any good pump registered with the arm spring sprint values at the moment. I don't know what to tweak, but basically in VR right now, if I try to..."
  - vrtesthall_2026-12-02_17-31-15: "I was saying in VR right now if I try to do a running motion either with my hands down my sides or in front of me it doesn't seem to register it as a valid one so it needs I guess a little bit more leniency and it needs to"
  - vrtesthall_2026-12-02_17-31-29: "And he needs also to consider various positions of my hands, whether they are close to my chest, close to my legs. As long as I'm swinging them in an alternate fashion, then he should register it as a valid pump. At the moment, I'm not able to register anything, so it's way too strict."
  - vrtesthall_2026-12-02_17-33-11: "Can you also add a bindings reminder panel in the VR menu with the controller bindings so that people remind what they have? Similar to the flat screen one, only for the VR controllers. You should also have a setup binding button like the one in flat screen that actually brings the player to the right menu to rebind the controls."
  - vrtesthall_2026-12-02_17-33-33: "Could you also make the kick available in VR as well? I don't know what the default binding should be. Maybe pressing the right thumbstick would be a good one. So consider that as a default binding. It should behave pretty much the same as it does in flat screen. If I'm looking almost straight up, it should be a front kick. If I'm jumping, it should be a jump kick. If I'm looking mostly down, then it should be a stomp."
  - vrtesthall_2026-12-03_00-50-25: "The Armswing Sprint feels better now. I tweaked some values. Could you make this an option that is shown also in the tutorial panels during the places where the player can change their locomotion preferences and also add a general leniency multiplier to this feature that allows the player to tweak how lenient it is and basically should be just a single value that sort of makes it all around more lenient or less lenient and that should be part of the basics. settings. So not an advanced setting. And then the player can actually, you know, tweak it through that thing if they want to. And if they want to do a little bit of more refined tweaks, they can use the advanced settings."
- **VR: with Arm-Swing Sprint on and a gun in each hand, swing your arms in turn at your sides...**
  - vrtesthall_2026-12-03_00-54-25: "I found a bug with the arm swing sprint. It basically stops when it detects that the trigger is pressed. That shouldn't be the case or at least make it an option which is off by default. First of all, when the trigger is pressed, it doesn't always mean that the player is firing something. They could also just be grabbing something. When you grab a prop or a melee weapon, it's normal to also press the trigger and also players might actually want to fire or swing a melee weapon while they run. So first of all, make this not detect grips, only actual gunfire. So only when the trigger would actually fire a gun and then add an option to completely ignore it anyway if people want to fire it and that option should be on by default, but it should be a customizable advanced setting so you can actually restore the behavior of stopping the run if the player fires something."
- **VR: with Arm-Swing Sprint on, wave or pump one hand alone, or bob both hands together as i...**
  - vrtesthall_2026-12-03_00-56-21: "I've also noticed that when I was testing the Armswing Sprint, that when I was crouching in real life, the movement speed was the same as standing up. It should be slower. I don't know if this is something specific to the Armswing Sprint, or it also happens with the other modes, but in general, when the player is crouched in real life, then the movement should be a little bit slower. It should still be possible to do the Armswing Sprint, but the base speed and the max speed should be lower because the player is crouched. And I think it should be that case. That should be the case even if in other modes, not just Armswing Sprint. So check if this is something specific to Armswing Sprint. And if it is or isn't, anyway, just make crouch move slower by default and add an option to tweak the speed multiplayer when the player is actually crouched in real life."
- **VR: lie down flat on your back (face up), then raise your head and shoulders to look down ...**
  - vrtesthall_2026-12-03_00-59-17: "So the laying down detection is not really working properly. I think there are a few things that are contributing to this. First of all, sometimes it feels like the floor offset is not precise. So my feet and my hands are not precisely touching the real life floor. So what I would like you to add is an option to calibrate the floor interactively in the height and floor calibration menu. I should be able to press a button and then I should have to basically have one or my, or both of my controllers either stand on the floor and..."
  - vrtesthall_2026-12-03_00-59-53: "So actually let's do it this way. The way it should work is I put one of my controllers on the floor and I hold the other one in my hand and then I press the button on one of the controllers and the system is going to calculate the floor offset by basically detecting how low the other controller is and that would be the baseline of the floor. I remember that's how a few VR headset setup systems do it and I think it's quite effective. So that would be nice and it would be like basically either part of the VR calibration or just another button that's in the height and calibration settings that will help people just get the perfect calibration. What we could actually do is you know how at the end of the VR calibration steps there is a prompt that asks you whether you want to calibrate your holsters. We could also do the same with the floor so that the player actually does that as well or maybe if that would affect the VR calibration we could do that."
  - vrtesthall_2026-12-03_01-00-53: "Maybe, I was saying, maybe if that actually could affect the VR calibration quality, at the beginning of the VR calibration process, we could ask the player to do it, to put one of the controllers on the floor and calibrate the floor height then, then begin the VR calibration and then at the end ask for the holsters. Let me know what you think, but I think having an interactive floor offset calibration to accurately get the position of the floor in real life and match it with the position of the floor in the game would be great for calibration purposes."
  - vrtesthall_2026-12-03_01-01-21: "The other issue is that when I'm laying down in real life, it doesn't seem like the VR system understands when I'm actually laying down."
  - vrtesthall_2026-12-03_01-01-31: "Or when I'm crouching, it feels like there is a disconnect there. So one of the things we could do is have some sort of debug recording system where if I turn it on and then I lay down different poses that you asked me to, I could press a button when I'm in the right position and collect some data. And then you will be able to understand what the data looks like when I'm lying down. And based on that, you could improve your detection mechanism. So what I was thinking is some sort of process where I get into a debug menu, I press a button and I get teleported to a blank map. And then the system just asks me to lay down and press a button when I am belly down, belly up, maybe a little bit on the side, maybe belly up with my torso slightly bent. So I collect a few poses, a bunch of data, and that could be basically a laying down calibration process. I don't really want to expose that to the user yet. So we could use it just as a debugging tool so you can improve your algorithm and hopefully there's going to be enough to make it accurate in all cases and for all body types. Does that make sense?"
- **VR: in the ropes hall climb a rope, a chain and a pole hand over hand: no grunt on any pul...**
  - vrropes_2026-12-03_01-05-25: "I've noticed that large props like crates and barrels interact with physical ropes and chains and the player's hands also and body also interact with it a little bit but when you're holding a weapon or a melee weapon like a sword or a spear it doesn't really interact."
  - vrropes_2026-12-03_01-05-43: "It, I was saying, it doesn't really interact with the physics of the rope at all. It would be nice if you could push the rope around using a spear, a sword, and in general, you know, make it feel like you are touching it and pushing it around with those weapons. Basically, your hand, any small prop, big prop weapon body should be able to push the rope around like any other physics prop."
  - vrropes_2026-12-03_01-06-13: "I would also like an experimental option on by default that allows the player to cut ropes with bladed weapons. So if you hit a rope strong enough with an axe, sword, or anything that has a sharp blade, definitely not a blunt object, then the rope would be cut at that position where it was hit. And, you know, if the part that stays attached to the ceiling would still be climbable, the part that now is sort of like loose would be just basically a physical rope that you can grab and move around and carry with you, but it wouldn't be useful just, you know, for immersion purposes, it would be there and interactable. I think that would be a nice..."
  - vrropes_2026-12-03_01-07-01: "I think that would be a nice little immersive addition and make ropes feel a bit more real and just add a little bit of sound effect and particles when the rope is cut just to give it a little bit extra oomph and make that option on by default but remind me to test it, I might want to disable it if it's not good but I think it would be a nice little option to have."
  - vrropes_2026-12-03_01-07-29: "Also pay care and attention to cutting horizontal ropes. When you cut a horizontal rope, you might get into a point where it becomes a vertical rope that you can climb if it falls down because of gravity, which would be interesting. But it could also get into weird angles which are very close to the floor or not really climbable. So that should basically be supported. The system should understand when a rope is in a certain position that makes it climbable or not. Obviously to be climbable, it always needs to be attached to something at at least one of the ends. If it's detached completely, it's just like a cosmetic physical prop. But if it's attached to at least one end, then it might be climbable depending on its angle and everything. So keep that in mind. That should be possible too."
  - vrropes_2026-12-03_01-08-19: "Another cool thing that should be possible is that if the player is hanging onto a rope with one hand and cuts the rope using the other hand, maybe by holding an axe or a sword, then the player should keep holding onto the rope that was cut if it's the part that falls down, but it should fall with it. So basically allowing the player to cut the rope at a certain point and swing with it. If the player is holding the remaining part of the rope, then the player is going to stay attached and that's going to be fine. One use case I can think of this that would be really interesting is if there is a long horizontal rope and the player cuts it like in the middle."
  - vrropes_2026-12-03_01-09-01: "I was saying if there is a long"
  - vrropes_2026-12-03_01-09-05: "I was saying, if there is a long horizontal rope, the player is hanging from it, and he catches the rope behind him with an axe, then the rope would actually fall down like a Tarzan's wing, and the player should be able to stay attached to the part of the rope that is falling down, gain momentum, and perhaps use the cut to cross a gap or something like that. You can add some test scenarios in the VR Ropes map to try out. I think it would be really, really cool. I think it would be really cool."
  - vrtesthall_2026-12-03_01-02-45: "And that same process could ask me also to crouch, so and basically squat as low as I can or squat a bit higher, so basically could get calibration regarding all the various phases, like how much I can crouch and when to draw the line between crouching and laying down, and if it works out really well, we could actually make it part of the VR calibration process, so let's keep that in mind."
- **Immersive reloading, a nailgun in hand: it has no ammo button, and the ammo pouch is split...**
  - vrtesthall_2026-11-30_17-41-09: "The ammo switch button on the nail pistol for the simple reloading mode needs to be a little bit up. At the moment it sort of almost interferes with the trigger. So I think the horizontal position is good but vertically needs to go a little bit up so it stands clear of the trigger and the trigger guard."
- **VR: with immersive reloading and the nailgun or nail pistol, carrying only plain nails: th...**
  - vrtesthall_2026-12-02_17-38-07: "A few more inconsistencies with embedded weapons. If I have a revolver with a bayonet on it, and I embed it into an enemy, I can press the eject button to open the cylinder, and I can press it multiple times to eject the spent shells and all the other shells, so that's working just fine, but I can reload it. If I try to put shells into the embedded revolver's open cylinder, even if there are empty spots, it just doesn't work, so that should be fixed."
  - vrtesthall_2026-12-02_17-38-46: "Another inconsistency is if I embed the revolver into an enemy with the bayonet and then I press the eject button and the cylinder opens, if I release my grip from the revolver, the cylinder will automatically and suddenly reset to this closed position so it doesn't retain its state. So again, I think what I would like you to do is to systematically think how to fix and prevent all these issues. In general, the state of the weapon should be defined in a single place and it should be shared regardless of where or whether I'm using the weapon in my hand or holding it from any arbitrary part of it or if it's a prop or if it's embedded so that there is no possibility of the state being inconsistent between all these states. I think that is the right to fix, so please look into it and make sure that weapons always carry their state consistently and allow all physical interactions like reloading, ejecting, embedding and so on regardless of the state they are in and in a consistent manner."
- **Heavy revolver: the pouch gives a taped pair of blue slugs that loads two chambers at once...**
  - vrtesthall_2026-11-30_17-43-51: "Yes, I confirmed that the heavy revolver has the same issue when embedded as a super shotgun. If I press the eject button and I open the cylinder while it's embedded, first of all, visually the cylinder will not open, so it will stay closed even though I hear the sound. And then if I press it again, then the cylinder will open, but then there will be a ghost revolver spawned in my hand, and if I detach the grip from the actual gun, then I will be holding this ghost revolver instead, which is very weird."
- **VR: Swing the heavy revolver's cylinder out (eject), then holster it: it stays swung out i...**
  - vrtesthall_2026-12-03_01-10-30: "One more feature request. If I eject revolver shells that are not spent towards the ammo pouch and they physically collide with the ammo pouch, they should be, you know, put back in the pouch instead of falling through it and on the ground. So that's a way that the player could recycle some rounds just by."
  - vrtesthall_2026-12-03_01-10-48: "Them from the revolver into the pouch if they wanted to."
- **VR: hold a bayonet shotgun by its pump only, stab a dummy so it sticks: the hand stays on ...**
  - vrtesthall_2026-12-03_01-12-04: "Yeah, so stabbing with a bayonet while holding from any arbitrary weapon position doesn't seem to work well yet. So first of all, if I hold the shotgun by the pump while a bayonet is attached, and then I try to stab the target dummy or an enemy with it, it just doesn't seem to register the bayonet, it just seems to basically register as a normal melee attack. If I hold the shotgun in a slightly different position, like close,"
  - vrtesthall_2026-12-03_01-12-28: "Sorry, like closer to the handle, but like from the top of the shotgun, I can sort of get it to stick in the way that I want. So I don't understand why it only works with some grips and not some other grips. At the same time, if I do that and then..."
  - vrtesthall_2026-12-03_01-12-45: "Sorry, my audios keep cutting out, I'm sorry about that. And at the same time, I was saying if I do hold the shotgun from a place that is not the handle, and I manage to stick it into the enemy, and then while it's stuck into the enemy, the hand position is correct, but once I unstick it, then, and I basically completely unembed the bayonet, then the hand, again, gets transported automatically onto the handle rather than staying where it was before, which is something that also needs to be fixed."
  - vrtesthall_2026-12-03_01-14-05: "Okay, so I think I have a hint regarding what might be going wrong with the bayonet sticking issue I just mentioned. I think if you hold the weapon from any arbitrary point, which is not a hotspot, like the actual pump, then it sort of works. But if you're holding it precisely from a hotspot, which is supposed to be for 200 weapon handling, it doesn't seem to stick. I'm not 100% sure this is the case, but maybe check if there is any difference in the way that the system detects these sort of interactions. Maybe when you're holding the weapon through a hotspot only, so, you know, the case where you first were holding the weapon 200, like a normal weapon, and then you release the main grip, but keep holding it from the offhand, maybe that is counted as a different sort of like code path compared to when the weapon is being held as an arbitrary prop from any part of its model. So that might be the case. Just make this work consistently, and not just for the bayonet, but in general, if I'm holding the weapon from a 200 hotspot after releasing the main handle, then issue hacked, like any other point where the prop is being held to, so like a normal, basically, prop holding state. That's it. That's it."
- **VR: Hold a sword by its blade near the point and thrust it point first into a grunt: it st...**
  - vrtesthall_2026-12-03_01-17-21: "So sticking a sword or a bladed weapon from an arbitrary point works perfectly. You could check if we already have the same issue I did in checking game that I mentioned before, whether using a hotspot or an arbitrary point could cause issues with the sticking behavior, but I didn't test that. One thing I noticed that I don't like is that when you try to unstick the sword that is embedded into an enemy, no matter where you try to grab the sword, the hand always automatically jumps to the handle. So you're not able, for example, to unstick a sword from, let's say, the middle of it or by holding the blade. If you try to grab the blade, then immediately as you press the grab button, your hand will teleport into the main handle. So it would be nice to be able to basically grab the embedded weapons anywhere on their body and unstick them from that position and keep holding them from that spot. Obviously, if you grab near the handle with a certain leniency, it should snap."
  - vrtesthall_2026-12-03_01-18-24: "I was saying, if you grab near the handle with a certain leniency, it should snap to the handle, because usually that's what the player wants to do, but if the player is obviously far away,"
  - vrtesthall_2026-12-03_01-18-32: "But if the player is obviously far away from the handle and they're grabbing, for example, part of the blade or almost the tip of the sword, or if it's like a gun with a bayonet and they're not grabbing near the handle but they're grabbing a completely different part of the gun, then obviously we should allow the player to unstick and embed the sword or the weapon from that outer position without jumping automatically to the handle. And when the sword is fully unembedded by following the same rules as, you know, would have followed by pulling it from the handle, then the player's hand should be holding that weapon or sword or whatever from the exact point where they were held."
  - vrtesthall_2026-12-03_01-19-11: "From the exact point where they were holding it while they were unembedding it, even if it was not the handle."
- **VR: Stab a nailgun with a bayonet into a grunt, keep holding its grip and press eject: the...**
  - vrtesthall_2026-12-03_01-20-29: "So embedding a nailgun and pressing eject correctly ejects the magazine when the nailgun is embedded and I can still reload it with another magazine. One thing I noticed that doesn't seem to work is grabbing the magazine itself and pulling it out while it's embedded, which is something that would probably be fixed by the previous voice messages where I was explaining that it always snaps the handle, so it doesn't kind of allow you to grab other parts of the gun. Another thing that doesn't work, which I was surprised about, is that if I grab another magazine or a prop and I try to knock out the magazine from the nailgun by hitting it with the other magazine, it just doesn't react to that collision. I think this should work, like, if the weapon is embedded into an enemy, it should still work as if it was in your hand, so there is no reason why the magazine collision, sort of like reload, works only when the gun is in your hand but doesn't work when the gun is embedded. That should be a consistent code path shared regardless of how the gun is used, like even if the gun is on the table and lying on the table, I should be able, and there is a magazine inside it, I should be able to, you know, grab another magazine or something like a prop and clearly hit the magazine to make it fly out and I should be able to reload it while it's on the table and so on. You know, all these interactions should work regardless of whether the weapon is in your hand, it's in a prop state, it's embedded and so on, so make sure that all these code paths are consistent and they work regardless of the state of the weapon and that the state of the weapon is always retained and propagated regardless of its state and whether it's on a holster or a table and so on. Just make sure this weapon system is nice and bulletproof and flexible because it brings many possibilities to the various VR interactions that we have, so it's really cool to, if this could work consistently."
- **VR: hold a dagger, a sword and a bayonet shotgun over a stone floor and let go from a stil...**
  - vrtesthall_2026-12-03_01-24-15: "So I can confirm that a dagger, sword, and bayonet attached to a weapon all stick to the floor consistently when thrown or dropped in the right direction with enough force. The thing that doesn't work, which I would like you to fix, is the bayonet itself. It should be possible to use it as basically a sort of like a makeshift throwing knife, a melee weapon. So the bayonet itself should also stick to the floor, to the walls if it's thrown. When the bayonet is thrown, it should fly point first, just like a dagger, and it should also be able to embed it into enemies and unembed it from them. So it should act like a very basic makeshift dagger that deals lower damage and it's, you know, not very nice to use. Another thing I noticed is that the bayonet makes kind of like flashy sounds when it hits walls and things, so it should make a metallic sound instead."
  - vrtesthall_2026-12-03_01-25-56: "Another thing I noticed, which is minor, but does demonstrate a lack of consistency in the value systems that we have, is if you grab a dagger and you use it to attack some enemies so that it gets bloody, and the dagger texture becomes bloody because of the blood that lands onto it, if you put it on the ground as a prop or in one of your holsters, the blood will correctly be displayed in the same way that it was before, so it is retained, but if you attach it as a bayonet, it will basically be clean, so the dagger goes back to this previous state when there is no blood, so I think that also demonstrates that maybe we are handling this path not consistently in the code, I would like the dagger to be the exact same dagger that we had before with the same bloody patterns, the same properties, and so on. At the moment, what probably just matters is the bloody textures, but imagine in the future, for example, we add special daggers with special properties or durability or something like that, then all of those things should also be carried on to the bayonet state as well, so I just want all of these things to work consistently, the state should be..."
  - vrtesthall_2026-12-03_01-27-11: "Independently of where the thing is and how it's used, and in this case, you know, the actual practical thing."
  - vrtesthall_2026-12-03_01-27-19: "In this case I was saying the actual practical fix is to just make the bloody texture retained when the dagger is used as a bayonet, but design and fix it in such a way that if we ever add more things that could be retained as a property of a weapon, they would also be retained when they are attached as a bayonet, if that makes sense."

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
