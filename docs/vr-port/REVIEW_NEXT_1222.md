# Review of `next`, 2026-12-22

**What became of it:** merged into `next` on 22 December 2026 (edafbdb82f, from `agent/review1222w7`), together with what was
decided about the numbered items below. This file is the review as it was written; the items' present state is in archive/ROUND28.md
and, for the guards against such mistakes, in ARCHITECTURE_GUARDS.md.

- The review was made without running a game. Before the merge the full suite, the split-screen scripts, the multiplayer
  suite and about 60 scripts near the fixes were run and compared with `next`. They found one fault of its fixes (an impulse
  given while a level loads was lost), fixed since. No headset, no Quest and no cost was measured.
- **Not everything was read.** The code is too large; the last section says what was only scanned.
- Items are numbered 1 to 94. **Size**: S = small, M = medium, L = large. "Likely" and "suspicion" mark what is not certain;
  everything else was confirmed in the code. Details and line numbers are in `qvr-kit/scratch/review1222/report_*.md`.

**Start with items 1 to 8.** Only you can decide those marked **Decide**.

## What is already fixed on the branch

115 separate commits: bug fixes, speed-ups and removals. `git log --no-merges next..agent/review1222` lists them;
each message says what was wrong and why the fix is safe.

Most noticeable in play:

- **Split screen**: player 2's weapon wheel never appeared; muzzle flashes, casings, rubble, floods, blood streams, lightning
  arcs and torch flames were missing from the views of players 2 to 4; one player's actions reset or wiped the other's.
- **Online**: a guest's toolgun numbers were garbled, magnetic holsters did not work for guests, an enemy stayed held after its
  holder left, monsters' muzzle flashes mostly vanished once another player had fired.
- **VR**: a controller that lost tracking threw its hand to the floor; a button held as the headset came off stayed held; the
  grapple's front button could stay dead after a map change; a seated Body Calibration put back an old height.
- **Combat**: explosions, plasma and lightning in water skipped victims standing behind an explosive box; thrown props passed
  through limbs outside a monster's box; a bayonet held by its point hit nothing.
- **Security**: damaged or hostile server messages and map packages could write outside their place or run commands.
- **Dead code**: about 60 unused functions, 110 variables nobody read, a slider that did nothing (Crates: Stiffness) and the
  leftovers of the old QuakeC interpreter.
- **Speed**: whole-map walks removed from ropes, thrown blades, enemy grabs and skewered gibs; less repeated work for armed
  monsters, torso, grass and shot-out lamps.

**Look at these when you merge**

- Split screen now draws more in every view, so it costs more there. Not timed.
- The navmesh cache's key changed: **remake the shipped cache before the release** (`Misc/release/make_shipped_cache.py`).
- `82910f3a6f` put new fields into `mixHands` (vr_audio.cpp), which the seat check already allows. That entry was reviewed
  for the hands only; please look at it once.
- MG3's Super Axe check (`26b738b491`) never ran before, in the original either.

## A. Most important

1. **A server you join can run any console command in your game.** `cl_parse.c:1155`. Old Quake behaviour, but it matters more
   with public servers and room codes: it can change settings and binds and write files. **Decide.** Recommend: for remote
   servers, only a short list of allowed commands. The list is ready, with four cases for you, in `report_platform2.md`. M
2. **A guest with toolgun rights can crash the host.** The spawn message may set any field of the new thing, function fields
   included. `vr_box3d_api.cpp:281`. Recommend: accept only what the spawn catalogue offers. S/M
3. **A crash or full disk while saving destroys the old save too.** `host_cmd.c:975` empties the file before writing it.
   Recommend: write a temporary file, check it, then swap it in. S/M
4. **Quick actions online can be lost.** Two one-shot commands that arrive together keep only the last (`sv_user.c:574`): a
   fast grenade tap, or a kick and a shove. Recommend: a short queue, one per server frame. It changes timing, so test it. M
5. **A quick pull of the off hand's trigger can be lost online.** `vr_server.cpp:2761` overwrites it where the main hand's
   is kept. Recommend: keep it the same way. S
6. **A new loose model first touched just after a carve may crash.** It grows lists that a background carve job is reading.
   `vr_hull.cpp:4324`. Rare; likely. Recommend: wait for the carve jobs there, or prepare all such models at load. S
7. **On the Quest, effects made of one particle never appear**: teleport flash, bullet smoke puff, blood cloud. The 0.6
   multiplier rounds 1 down to 0. `vr_particles_internal.hpp:163`. Recommend: round by chance, always keep one-off flashes;
   then look and time it. S
8. **The arena is built around one player.** In co-op, foes appear in plain view of player 2, all hunt player 1, and drops
   follow player 1's health. **Decide**: support co-op or refuse it (S). Recommend: support it. `report_campaign2.md` has the design
   and four choices: what happens to the fallen, more foes per player, who picks perks, or none of it. M

## B. Decisions about how the game should behave

9. **Water and weapon reflections do nothing on a flat screen**, though both are on and in the menu. `vr_stereo.cpp:2188`.
   **Decide.** Recommend: hide the two rows and skip the load work without a headset (S); drawing them costs GPU time (M).
10. **Force grab on a flat screen ignores the leniency aid** and the normal distance and cone. `vr_wpnforcegrab.cpp:654`.
    **Decide.** Recommend: let the aid count; it looks like an oversight. S
11. **Flat kick and shove strengths are fixed in the code and FLATPLAY.md is wrong about them.** The kick's 1.75 knockdown
    really is 2. **Decide.** Recommend: make them tunables and correct the document. S
12. **A flat shove interrupts humanoids but not dogs, fiends or zombies**, unlike in VR. `vr_melee_bash.cpp:2154`. **Decide.**
    Recommend: light monsters should flinch too. S
13. **About ten flat rules are not documented** (no headbutt, double damage for the two-fisted blow, no self-shots, and more).
    Recommend: add them to FLATPLAY.md. S
14. **A leg sweep over more than 8 monsters hits the ninth again every frame.** `vr_flatlegsweep_server.cpp:51`. Recommend:
    stop at 8. S
15. **Rogue's mummies are zombies for limbs but not for heads.** `vr_decap.cpp:983`. **Decide.** Recommend: treat them as
    zombies everywhere, after checking that function's other callers. S
16. **Bubbles of a drowning player vanish after half a second, and map bubbles never split.** `misc.cpp:1405`. There since the
    first import. **Decide.** Recommend: fix it; it changes the look a little. S
17. **Some smoothing depends on the frame rate**: Doppler, tree boughs, drips, scattering flies. **Decide**, as it changes the
    feel away from 72 Hz. Recommend: fix, matched at 72 Hz. S
18. **Quad Damage's arcs disappear with the body turned off.** `vr_view.cpp:4388`. **Decide.** Recommend: draw them on the
    hands alone. S
19. **Tutorial and map tips are player 1's only**, on purpose. **Decide.** Recommend: leave it. M to change
20. **Four imported-mod blasts can still skip victims beside an explosive box** (AD twice, Copper twice), maybe as in the
    originals. **Decide.** Recommend: compare with the mods' sources first. S
21. **MG3's Shub has four small faults**: shots stopped by a door stay for good, some zombie spots are never used, spheres turn
    one way only, a cleaner never ends. The middle two are probably MG3's own. **Decide.** Recommend: fix the first and last. S
22. **Dwell's power-ups survive a death in co-op.** Recommend: check what Dwell does, then clear them. S

## C. Split screen

23. **Players 2 to 4 have no gun smoke, sparks, barrel heat or wisps of their own.** `vr_weaponfx.cpp`. Recommend: state per
    player; the three traps are described in `report_w2_split.md`. M
24. **Bloody footprints and handprints fail with two players.** `vr_bloodprints.cpp:125`. A patch is ready but the seat check
    refuses it until callers pass the player in. Recommend: finish it. S
25. **Only player 1's hands and weapons drip blood and water.** `vr_drips.cpp:487`. Recommend: state per player. M
26. **Blood gets on, and washes off, player 1's hands and gear only.** `vr_wounds.cpp`. Recommend: with item 25. M
27. **Wet footsteps, splashes and gib squelches sound for player 1 only.** Recommend: call them for each player. S
28. **Blood pools near player 2 ignore moving bodies.** `vr_bloodflow.cpp:735`. Recommend: measure from the nearest player. S
29. **Particles are lit by the first view drawn.** In split screen, and in single player with a teleporter in sight, smoke may
    miss an explosion's light. `vr_particles.cpp`. Recommend: use all lights, make foam for each player; look and time it. M
30. **Something only player 2 sees burning sets nothing alight.** `vr_hotsources.cpp:176`. Recommend: gather for all. S
31. **A monster only player 2 can see fires without smoke and sparks.** (Its flash is fixed.) Recommend: with item 23. S
32. **Past 512 effects in a frame, later views may repeat them.** `vr_seat.cpp:1105`. Possible, not shown to happen. Recommend:
    count it in a debug print. S

## D. Online

33. **A guest's hand on a ragdoll's limb or a dragged prop, or a gib on their blade, is drawn off the thing.** Recommend: send
    the hold's place, as for whole bodies. M
34. **A guest's grass is not moved by bodies.** `vr_box3d.cpp:1238`. Recommend: use the guest's own entities. M
35. **For guests, blood streams fall through monsters and drips ignore a monster's health.** Recommend: trace against the
    guest's entities; send a rough health share. M
36. **On AD maps, a late joiner keeps the wrong sky and fog.** `vr_ad_bridge.cpp:1024`. Recommend: remember "sent" per
    player. S
37. **Magnetic holsters off on the host, on for the guest: their click does nothing.** Recommend: send the host's setting. S
38. **The flat level bar shows a guest their own skill, not the game's.** `vr_flatholster.cpp:1292`. Recommend: send it. S
39. **Two players kicking at once share one drawn kick.** `vr_flatkick.cpp:120`. Recommend: one per player. S
40. **Another player's pouches and gadget may move in steps** while the hands are smooth. Likely. Recommend: look with two
    clients, then ease them. S
41. **Typing `kill` does not let go of what the hands hold.** Recommend: release first, then test with a held box. S
42. **A guest's hand goes through a live monster, and a monster's stretched tug arm is not drawn for them.** Recommend: accept
    unless it bothers you. M
43. **Lowering `vr_net_sendhz` below 72 would drop muzzle flashes.** Recommend: fix before ever lowering it. S/M
44. **Checkpoints on ordinary maps speak to player 1 only.** `vr_tutorial.cpp:1507`. Recommend: tell whoever touched it. S

## E. Speed and hitches

Nothing here was timed. Recommend one Tracy session on the Quest first, then fix in the order it shows.

45. **About 15 effects each walk the whole entity list every frame.** The largest repeated cost found. Recommend: one shared
    list a frame. M
46. **Your torso is solved many times a frame.** `gearPositions` exists now; about ten callers should use it. M
47. **First hits and sounds in a fight load on the main thread**: flesh tables, glass, flashlight, gadget taps and more. Table
    in `report_w2_perf.md`. Recommend: prepare them at map load, at some load time and memory. S-M
48. **The feminine voice is made at its first pain or jump.** `vr_voice.cpp:1199`. Recommend: make it at load. S-M
49. **The gun flashlight's clip spot is searched the first time the torch comes near a gun.** Recommend: make it at load. S
50. **A sword through moss may cost up to 512 tests a strand.** `vr_amb_moss.cpp:1017`. Likely. Recommend: one trace. S
51. **The permanent mark atlas grows, copying itself, during play.** `vr_permdecals.cpp:934`. Recommend: time it; full size
    at load if it shows. S
52. **Every ladder search walks all entities, on every map.** `vr_climb.cpp:1156`. Recommend: use the entity index. S
53. **Flat mantle and ladder searches run every frame while jump is held.** Recommend: time it on a ladder map, then wait
    after a miss. S/M
54. **At a wall, the flat gun's search compares angles as if they were directions**, so it is reused or repeated wrongly.
    `vr_flatsight.cpp:1906`. Recommend: compare as line 1915 does; it will search more often, so time it. S
55. **The toolgun's spawn page asks the disk about every tile, several times a frame.** Recommend: remember the answers. S
56. **Sounds are found by walking the whole list.** A tested hash is ready (`fx_sfx_name_hash.patch`) but needs three new
    entries in the seat check's allow list, which I may not add. **Decide.** Recommend: yes. S
57. **A blood counter used only by tests sets two settings for every drop.** Recommend: count in plain numbers. S
58. **The clean-up after each tick writes to every entity** to clear a flash bit. `sv_main.c:1109`. Recommend: write only when
    it is set. S
59. **Each online player costs several whole entity walks a tick.** Recommend: one shared list a tick. M
60. **Doors are all examined again every half second.** `vr_geomoddoors.cpp:521`. Recommend: keep the answer per door. S
61. **Reload, stealth and armed-monster code walks things by name each frame.** Recommend: measure; one shared list. M
62. **Each blood stream copies a whole humanoid's mesh for three points.** `vr_bloodstream.cpp`. Recommend: pose only those. S-M
63. **A weapon's grip points are read from settings again and again.** Recommend: keep them until settings change. S/M
64. **Smaller costs**: the console page wraps all its text each frame, memory statistics wait for the sound mixer, Continue
    reads refused saves again, sun volumes redo work at load. Recommend: fix when nearby. S each

## F. Bugs of lower importance

65. **In a folder with accented letters, parts of the game cannot open their files** (Windows). Making folders is fixed; about
    90 opens remain. Recommend: one UTF-8 manifest in the game's exe, then try such a folder. S
66. **More than 64 armed humanoids at once may lose their arm pose.** Likely. Recommend: test 80 in view, then one shared
    limit. S
67. **A gun-and-axe monster interrupted while picking up a gun drops the wrong weapon.** `vr_armedgrunt.cpp:2287`. Recommend:
    remember which one it was reaching for. S
68. **Broken walls may stay walls for monsters' paths.** Likely. Recommend: one test scene, then open the mesh. M
69. **A save loaded in the middle of an arena on ordinary maps changes the rest of the run.** Recommend: refuse saves there. S
70. **A damaged map or model file can read out of bounds.** Matters because the game downloads maps. Recommend: one pass of
    checks in `gl_model.c`. M
71. **A carved piece may get wrong first light if a lamp breaks at that moment.** Recommend: give the job its own copy. S
72. **Finished water rises are kept for the whole map.** `vr_geomod_water.cpp:3482`. Recommend: drop them when done. S/M
73. **More than 512 wound events in a frame lose "clear this body" too.** Recommend: never drop a clear. S
74. **After loading a save, a scorched spot may take no new marks at first.** `vr_decals.cpp:2010`. Recommend: clear them. S
75. **OBS takes: a second session forgets OBS's frame rate and size**, so the timeline is wrong. `vr_takes.cpp:345`.
    Recommend: ask again. S
76. **Downloads over 2 GiB are cancelled as stalled.** `vr_mapinstall.cpp:94`. Recommend: count in KiB. S
77. **Deleting a package folder that is a link empties what it points to.** `vr_files.cpp:219`. Recommend: remove the link
    only. S
78. **OpenXR**: a recentre by the headset is not noticed, and eye positions are used without asking if they are valid.
    Suspicion for the first. Recommend: test on a headset. S/M
79. **Grass takes the first 16 lights, not the nearest.** `vr_grass.cpp:3185`. Recommend: the nearest. S
80. **Small faults with no urgent effect**: about 25, listed in the reports (retro edits lost on quit, burnt moss returning,
    loose magazines losing rounds, fall-stab memory, relight's save check, and so on). Recommend: fix when nearby. S each

## G. Clean-up

81. **VR and flat play write about ten rules twice.** Table with the side to keep in `report_hands2.md`. Recommend: merge one
    at a time with a look at each; some differ on purpose. M
82. **One game function answers about 60 numbered questions** (`Weapondrawnpose`). The game is C++ now. Recommend: named
    functions, a few whenever the file is touched. L
83. **The add-on list is still downloaded at each start though nothing can install from it.** `filelist.c:937`. **Decide.**
    Recommend: remove it. S/M
84. **The enemy grab's old search stays only for a debug comparison.** `vr_foegrab.cpp`. **Decide.** Recommend: remove. S
85. **The start-up config guard covers four names, its message says all.** `vr_mapinstall.cpp:605`. Recommend: refuse every
    `.cfg` a package puts at the top level. S
86. **Four armed-monster switches keep whole old code paths alive** (`vr_agposesend`, `vr_agarms_jobs`, `vr_agrunt_upper`,
    `vr_agrunt_think_lod`). **Decide.** Recommend: remove in two steps with the full suite; the studios still use
    `vr_agrunt_upper`, so keep that one for them. L
87. **Three speed-up switches still carry a comparison mode** (`vr_qc_scan_share`, `vr_hitmodel_points_subset`,
    `vr_normalmap_cache`). **Decide.** Recommend: remove mode 2 of each. S
88. **Two unfinished experiments are off by default** (`vr_agarms_warm`, `vr_agarms_retarget`). **Decide.** Recommend: keep
    them while you work on the armed rigs, else remove. S
89. **`review/` puts 484 old pictures and sounds, 219 MB, in every clone.** **Decide.** Recommend: move it to the kit. The
    history stays as large. S
90. **Nine files nothing mentions** (a scratch file, old logos, old test inputs), listed in `report_w2_dead.md`, item 7.
    **Decide.** Recommend: remove. S
91. **The Parry Drop Chance slider does nothing while parry stamina is on**, its default. Recommend: grey it out then. S
92. **More dead code in files other sessions were editing**: about 20 functions and 80 values nobody reads. Recommend: remove
    once those sessions are done. S/M
93. **Dead code of the imported mods and of Ironwail.** Recommend: leave it; it costs almost nothing, old saves may name some
    of it, and cutting Ironwail's makes later merges harder. -
    **Done for the mods' game code, 2026-12-31** (the author's decision): 337 functions and 351 frame rows of `Quake/game`
    that nothing reached are gone, each one's number kept free (`QCPP_UNUSED`). Still there: 73 that the original games'
    progs have too (a custom map's key can name one: ROUND30.md, deadgame), Copper's own versions of 40
    monsters, items and weapons (a typed `cu_` name spawns them), chaos mode's 7 functions (planned), Ironwail's code.
94. **A few documents describe things that are gone** (pmtrace scripts, `vr_pmove_own`, retired settings). Recommend: correct
    them. S

## How it was done, and what was not covered

- Eight areas, each reviewed twice by its own agent, then four passes over the whole: split screen, speed, dead code, and a
  fresh reader for the fixes. I read the fixes before merging them, with two exceptions: most of the split-screen
  ones, which their author and the fresh reader read in full, and the 39 unused functions, which the linker proved unused.
- The fresh reader checked the 88 commits of the first pass and the 17 split-screen ones: none wrong, two incomplete. Both
  have been fixed since, but for item 31.
- **Read closely**: carving, hull, ragdolls, ropes, network code, armed monsters, reload, melee, most of the render path.
- **Only scanned**: most imported mods (AD, Copper, Dwell, Quoth, MG1), the studios, half of the menu pages, the tests, the
  music decoders, much of the unchanged Quake code. Bugs there can remain.
- **Not looked at**: GPU cost, the Quest's own Java layer, anything that needs eyes or a headset.
- Split screen: 50 features compared in VR, flat, online and split screen; a chosen sample, not all of them.

## Test first when tests are allowed

1. The full suite, then the multiplayer and split-screen tests.
2. Split screen with two players: weapon wheel, muzzle flashes, torches, casings, blood; then its frame time.
3. VR on a headset: switch a controller off in play, take the headset off with the trigger held, seated calibration and Undo.
4. Explosive boxes beside monsters: rocket, plasma, lightning in water.
5. A save made before this branch, and `vr_menu_path_check maps/vrcalibration.map`.
6. Navmesh: doors, lifts, trains, water maps; then the shipped cache.
