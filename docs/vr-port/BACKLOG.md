# Backlog: open bugs and agreed work

An item: at most three short lines (what is wrong or wanted, where to start, the size), the most useful first. Delete it when
it ships. Section numbers are cited from code and documents: never renumber. Closed: [2026-12-22](archive/BACKLOG_CLOSED_1222.md),
[2026-12-25](archive/BACKLOG_CLOSED_1225.md). ROUND26 to ROUND29 are in `archive/`.

Kept for later by the author's decision (2026-11-05): pickup thinks, the heart gib and berserk pack, TAA/DLSS in the headset.
By design (2026-11-19): after a hand-to-hand swap the old hand "keeps aiming" until the free hand grips the handle.

## 1. Open bugs and failing tests
Tests that fail on next: the kit's `NEXT_FAILS.md`. Flaky tests the runners know: `Misc/quakevr/test_flaky.txt`. Do not
change a test's limits before the cause is known.

### In the game
- **The off hand on a large crate, its wrist twisted over 40 degrees**: fingers 3 to 7 cm off it, in both hands and after the
  main one lets go (`carry2h::drawnTurn`'s limit). `carry/grip_reach_test.py` with x -0.08: 2.2 cm. The rest: ROUND30 "handhold".
- **Quest 2: black screen with sound** (beta 14, a player's logs: no shader link error, 12 storage blocks a stage). Next: a
  run on a headset with a current build; read the first projection and the eye checks in its log (ROUND29 "quest2black").
- **Embedded blades**: a dead grunt held by the handle doesn't come to the hand from some spots
  (33, case 46). An axe swung at a lying corpse can land no blow (28, case 6: its body pushes the corpse ahead).
  Unproven: real heavy monsters, the handle hold's off-hand pose.
- **Hands on angled props (PCVR)**: single fingers ended up to 4.5 cm inside a rock. ROUND29 "gripmodel" measured 1.7 cm at
  most, by another test. To close it: `carry/grip_contacts_test.py`, seeds 1427 and 7419 (rock 51, brick 55 of 1427).
- **Projectile hits**: near misses, and now and then wrong forearm odds against today's hulls (punch, agrunt 93).
- **The Lance, flat**: stood upright through ten thrusts at an ogre 33 units off (`flatlance_test`, 1 run of 4);
  left the hand after a shaft hit (1 run of 10).
- **Leaning**: Copper, Rogue's eel and lavaman, and AD's own checkattack don't aim at a leaning player. Start:
  `VR_Lean_Clear` as fight.cpp calls it (ROUND26 "leanaim").
- **Long guns lying down**: the grunt's rifle, launchers, AD's plasma gun and defender, Quoth's defender aim from 3 or 4 of 5 places (were 5,
  through their own bodies): `vr_agrunt_test` 248, 264, 284. Next: hold them by both hands, or the stock over the shoulder
  (GUN_CLEARANCE.md). Medium.
- **A staggering grunt's off hand** ends over 6 units from its gun's grip in 2 of 12 (ROUND28 "gunfriction").
- **Ragdoll climb** at seed 8: the pull works 4 times of 6 (archive/ROUND25.md "Ragdoll climb leftovers").
- **Finite water**: a spill under a lip is unproven (`lipcheck` needs a breach whose tunnel dips). Online, a Toolgun brush
  holds a flood back on the host only (ROUND28 "floodsync").
- **A light seam in a saved river cavity**, near (-419, -282): 22.6, 16 allowed. Measure again: floodsync mended one like it.
- **A grass fire online**: the server doesn't know what grass only a client has cut. Compare with the visible grass.
- **The bridge in vrstart**: a small carve changed 101 pixels outside its hole, by the right-hand plank gap (12-16). The hub
  was rebuilt since: see whether it still does.
- **A dog wedged against a wall** can stay standing with `vr_knockdown_wiggle` 0 (not the default; not seen again on 12-06).
- **Buttons named basebutn*** count as stone, not metal (vr_surface_material.cpp). Adding them changes sparks and rubble too.
- **A climbing hand's grab** goes by the texture's name, not its destruction mark: a door marked as wood may sound of metal.
- **A mod given with -game after quakevr** leaves the search path after a `map` command: its progs.dat isn't refused and the
  built-in game plays. Is that meant?
- **ad_magna's first frames** load door models (`vr_doorbit`): about 300 ms each with one pool thread.
- **The same seed gives another game** in ad_sepulcher (11-30), though three comparisons on 12-07 were equal. To close it:
  the same scene several times, some beside other games (`vr_bench_statehash`).
- **A game's first map load** poses two of 32 grunts up to 0.5 units differently at the chest while they flinch or are hit.
- **The grunt's mesh**: `vr_rig2_check` on progs/vrgrunt.mdl (e1m1) 22/13. See those vertices before changing weights.
- **The classic helmet's skin mask**: `vr_body_skin_mask_check` fails the metal tint (`vr_body_ranger_head 1`,
  `vr_body_ranger_head_model 0`, vrtesthall).
- **`R_TranslateNewPlayerSkin`** (gl_rmisc.c) reads past the end of a pack's full-colour player skin.
- **The builtins `clientpref` and `waterclimb`** have no code (developer 1 says so): dead rows in game_table.cpp?
- **Linux Flatpak needed Steam folder access** (a tester) despite `--filesystem=home:ro`: why isn't known. The launcher
  prints the `flatpak override` to run.
- **Dwell's Haste, Berserk and Wetsuit outlast a death in co-op**: the respawn leaves `dw_haste_finished` and its two sisters
  as they are. See what Dwell does first. Small (archive/REVIEW_NEXT_1222.md, item 22).
- **Not checked whether they are done** (the same review): effects past 512 drawn twice (32), things walked by name each frame
  (61), a carved piece's first light as a lamp breaks (71), what is left of about 25 small faults (80).

### Quest
- **Vulkan on a real headset, no check recorded**: the hand clock, `vr_eyecheck`, maps that need much memory, the loading
  panel, suspend and resume, the sign of SpaceWarp's motion, a faint dotted line at ad_magna's edge
  (archive/vulkan/HANDOFF.md 4, point 11).
- **Performance's foveation**: look at text and fences outside the sharp 30 degrees (vulkan/SPEED.md "Foveation and headset rates").
- **Thunder**: the ground and the walls flash too (archive/ROUND28.md "thunder").
- **A burning player** costs up to 7 ms every half second.
- **Big fights**, every monster awake (Quest 3, 12-25, main thread a frame): ad_magna 15.8 ms, ad_sepulcher 15.3, ad_tears
  56.7. The next evening's build (with "reachyou" of ROUND30, which cut its path searches), over the first 20 s after waking them, builds in turn,
  2 launches each: ad_tears 74.9 and 73.3 -> 64.1 and 61.2 (13.3 -> 15.7 frames a second); calm, no difference. Not to be compared with the 56.7:
  another stretch of the fight. The ticks still hold it.
- **Memory in ad_tears**, what is left to take (ROUND29 "memory"):
  - Hulls kept of the map just left, 187 MB: `vr_hull_keep 0` frees them; going back costs 1 s on the PC (Quest: not timed).
  - World textures held twice, 91 MB: each could be a view of its array's layer (vr_worldarrays.cpp copies them). Medium.
  - The marks' page table, 23 MB: page runs made at a face's first mark would take under 1 MB. A shader and baking
    change. Their atlas: 85 MB, 21 of 16,384 slots used.
  - The edicts, 79 MB calm and 138 with all awake: 18 KB each, free slots too.
- **The sounds' mix** is untimed on the Quest since the samples are filtered as they are mixed: `vr_snd_bench`.
- **A save's snapshot on the thread pool**: later saves in ad_tears 9 -> 4 ms on the PC. The patch is in the kit
  (scratch/review1222/ps_pool.patch); it needs one line in seat_state_allowlist.txt.
- **A torch's light on one pillar of the start map** looked weaker when the map was loaded with the eyes not drawn.
- **Untested by us**: the Quest 3S; on the PC, Vulkan on AMD's and Intel's chips (vulkan/CAPS.md).

### Tests that fail or flip
- **`vulkan/portal_check.py`** and the desktop's teleporter pictures: not checked whether they pass (archive/vulkan/HANDOFF.md 4,
  point 10).
- **Enemy AI fixes that no test covers**: findings 7, 13, 15, 17, 19, 21, 23, and cases of 3 (the host's camera and seat
  orders), 8 (a sound just before sight returns) and 22 (sneak damage, the Lance through a wall). Not run in a headset, on the
  Quest or over a real network (archive/ENEMY_AI_REVIEW_2026-12-29.md, archive/ENEMY_AI_FOLLOWUP_2026-12-29.md).
- **To write**: armed humanoids firing round a fresh crater for over 5 s; a teardown with a held worker beside
  `world_switch_test.sh`; a steep or drop spawn map; a drill bit hidden and shown again.
- **`vr_wornpack_test` 21**: the death knight's pack box, and a shot through it. 33 once gave no verdict in 420 s.
- **`vr_wornpack_test` 3, 13, 33, "thrown"** (vrtesthall, 3 of 9 runs; none of 15 on e1m1): the body flies -15 to 4 units, 8.7 asked. Carried, it
  trails the hand by 13 to 33 units either way and the hold is at its cap (1.2 times its weight) before the swing, so 17.5 units of
  swing add nothing. Bringing the hand over the pack first helped the hall (8 of 9) but not e1m1 (8 of 9): not kept. Next: film
  seed 1 of 13 and 2 of 3 from the side (`vr_mock_camera 2.2 1.3 -0.9 0 90`), and see what holds the body as it is pulled.
- **`flatwall` "tilted"**: a shotgun at a wall peaks 0.1125 degrees off (0.1 allowed). Run it again: ff4c1ce694 changed the
  wall search. From run to run: `flateject` `ssg` and `vr`, `flatmelee_test.sh`'s last check.
- **Kicks** (vrtesthall): `flat_kick_tilt_test` seldom gets its downed grunt; `flat_kick_jump_test` lands at 5.05 units (4
  allowed, different phases compared); the disarm fixture times out on the moving pose.
- **agrunt**: 91 fails in some full runs only; 248's AD crossbow has little room (first shot at 1.55 to 1.96 s, 2.0 allowed);
  12 at seed 3: the test player's open palm stops the grenade.
- **Other flips**: `ragdoll_guard`; `mp_dm_axe` (its weapon lost once); `vr_systems_test 15` (the torch isn't knocked off);
  `vr_dm_test 19` (the bots' chase); the two-holder shove; `wpnstate`'s off-grip pickups.
- **`armjitter_run`**: the tip limits, 4/0 on 12-13 and 4/7 on 12-15 (ROUND28); not run since.
- **`hotblade holster`**: the holstered axe is found lying. **`blade_parts`/`superaxe`**: the hammer 5.9 -> 7.0 long, its
  glowing vertices 295 -> 172, with no model change: the author looks before the numbers move.
- **`geomoddoors_test.sh`**: at some seeds the mock's hand misses a light piece (ROUND28 "seedfails").
- **Studio tests that assume a grunt's reach or a gun**: `stretch` (vr_agarms_stretch_base), `posekeys` with fists or the
  saw, the knight's `strikekeys`, vr_agrunt_test 34 on a knight.
- **Small**: armed mantle poses' elbow and wrist angle checks fail; `vr_nav_toptest` takes a cut brush's box top as its top
  (none on shipped maps); `vr_run_enemies_check` needs an exemption on r2m1 (id's map counts a monster that is none).

### Multiplayer and splitscreen
- **Reliable geometry traffic** isn't in the snapshots' budget: at rate 12000, 24,341 B/s, 11,942 of it reliable; 12,345
  without the geometry. Keep the collision's order and late joins right.
- **Seat 2's crouched sights** (`vr_flatcrouchads_test seat` after `seat_join`): failed on 12-15; no script runs it.
- **What a guest sees wrong**: blood streams fall through monsters (`worldtrace::move` meets none on a guest), ragdolls' limbs
  don't bend the grass (`forEachNearbyBody` reads the host's physics). A hand drawn off a dragged prop: not checked whether it
  is done. Medium (archive/REVIEW_NEXT_1222.md, items 33 to 35).
- **Particles take the light of the first view drawn**: in split screen, or with a teleporter in sight, smoke can miss a blast's
  light, as `R_PushDlights` leaves out what that view can't see. Medium (the same review, item 29).
- **Leaving a game**: `kick # N` without a message prints an empty one (host_cmd.c); a player dropped while the connection is busy
  learns it only at the timeout (`SV_DropClient`). Small (archive/MP_PLAN_LOG.md, "mpready results").
- **Two headsets online**, no check recorded: voice, melee, parries, the other player's body and hands (the same log, "Ready for
  next?").
- **Several local seats joining a remote server** need their own identity and transport; `seat_join` needs a local host.
- **Not run yet**: a remote player's drill seen by two local seats; six hands on one body at once.
- **Known approximations, only if seen in play**: a remote prop's exact mass, a remote creature's health (its drips), the cut
  outline of remote ladders, set-up boards that were moved, wounds washed and opened again, a remote head's submersion.

### Tools
- **Lamp cards**: 66 and 118 unlikely ones wait for the author (question lamp-cards-2); then
  `Misc/quakevr/apply_lamp_verdicts.py <file>`. A guessed screen on an animated texture is guessed frame by frame.
- **The light tool** gives 273 of vrtutorial's 14,208 faces other light at each build: compare with two old builds.
- **Toolgun, the armed ogre**: Pick keeps only its right hand's weapon.
- **Tracy's GPU zones** are lost after switching the GPU detail mid-run. Some hidden mock eye or window captures come back
  black. About 45 test commands are still registered in `vr_main.cpp`.

## 2. 1.2 release prep (only on the author's word)
- Review the installer's settings page (`Misc/installer/settings_page.txt`): rows, order, labels, help; whether "VR or flat
  screen" belongs there (2026-11-06).
- The lower-end presets (`vr_graphics_preset`) checked on real hardware.
- A VR RenderDoc capture to confirm the performance work on real hardware (captures only, no replay in qrenderdoc: a blue
  screen on 2026-12-11).

## 3. Flat-screen (FLATPLAY.md)
- **Procedural reloads**: any gun still without a reload motion (the Reload Studio's list). The drawn rocket meets the port a
  hand's width past the rocket launcher's muzzle (ROUND26 "reloadmuzzle").
- **Left-handed mode** (2026-11-05): the mouse buttons' routing by hand (`flatplay::routeFire`) mirrored.
- **Recorded motions for flat melee and reloads** (2026-11-05): phase 2, after the author records (archive/ROUND24.md,
  "Animation recorder, phase 1").
- **The two-handed melee pose** needs adjusting in flat play (2026-11-15; low priority).
- **Trailer: "taking the headset off"** (2026-11-19, the author's idea), once flat play is fully polished. The three shots:
  MAPPING.md, "Not built: taking the headset off".

## 4. Monsters' movement: the navmesh (NAVMESH.md)
- **Flanking and cover** (7, 11): goal slots round the player, extra cost on polygons other monsters' paths use, cover.
- **Flyers and swimmers** (7): a 3D grid of open space for scrags and fish.
- **Lifts** (10, 16): a scene for a train (e2m6's elevator, e3m4's: each is triggered first). The knight in `nav_lift` steps
  onto the lift and off again at the top before it rides.
- **Teleporters** (16 to 18), scenes for: a teleporter a button opens; AD's `trigger_teleport` states (STARTOFF, estate); a
  hunter led through by the trail alone (`nav_tele`'s dog sees you go in). The debug view didn't show in a headless picture.
- **The arena's towers** (27): `vr_arena_test 41`, what still doesn't arrive in 40 s and why: the end of NAVMESH.md 27.
- **A broken wall may stay a wall for paths**: the mesh takes breakables as they stand at the map's load (`gatherSolids`). Read in
  the code, not tried: a test scene first. Medium (archive/REVIEW_NEXT_1222.md, item 68).

## 5. Survival Arena (ARENA_DIRECTOR.md)
- **Arena geometry that changes between waves** (the author's request, round 24), the navmesh following it.

## 6. Armed humanoids (the key feature; ARMED_MONSTERS.md)
- **AD's humanoids armed, then their worn packs** (2026-11-02): the death guard, the crossbow knight and AD's ogres are
  armed. Left: the others, and the author's look at the knights' packs and holds in VR. ARMED_MONSTERS.md, "Open items".
- **Crouching and crawling** (2026-11-05), a design study: a shot leg cripples; with both legs shot they crawl, still
  fighting (unarmed: retreat). For every humanoid, IK and aim right in any stance; leaning at corners and ledges.
- **A downed grunt's gun against the level and its own body** (2026-12-07: "I sometimes see an active ragdoll's gun
  penetrating the nearby ground/Wall"). `vr_knockdown_gun_level` 1 fails test 280's corpse grips, 2 the arm's aim, tugs and
  get-up: retune the arm drive for a gun with weight. The feel is the author's call (ROUND26 "corpsegun9").
- **Active ragdolls in a headset**: whether get-ups look right and a blade stays clear of the legs. Online, two limits were missed
  beside other tests and met alone: profile the load (archive/ACTIVE_RAGDOLL_FIXES.md).
- **Gremlins armed** (2026-11-02): Armagon's gremlin already steals and fires the player's gun. Check its rig first.
- **Enemy behaviour ideas** (the author's, 2026-11-29): grenades with an arc and thrown back, dives, leading shots, lunges,
  charges, and more: ARMED_MONSTERS.md, "Enemy behaviour ideas".

## 7. Combat and feel
- **Shamblers and vores** should resist normal grips. Explore letting players grab them only with Quad Damage or
  Berserk. Check the rigs and grip eligibility in `vr_foegrab.cpp`, including what happens when the power-up ends. Medium.
- **Crossed-sword parry** (2026-10-18): two blades crossed in front of the body count as a parry.
- **Re-record the melee eval takes** (2026-11-28, the author's decision; eval.sh isn't used until then). For each weapon
  class (axe/crowbar, sword, dagger, spear/pole, hammer/mace, fists, bayonet stab, two-handed blow): slash, stab, overhead, a
  weak wiggle that must not hit, parry. Then `eval.sh --full` and a canary list. Verdicts: quakevr/motions/expect.cfg.
- **From Quake Combat+ v5.7** (2026-10-16; ideas only): hit-confirm audio layering; big monsters split and crawling.
- **Active ragdoll research** (2026-10-22): archive/FLINCH_RETROSPECTIVE.md, "Open items moved from BACKLOG.md".

## 8. Weapons, content and art
- **Weapon attachments** (2026-11-26; ATTACHMENTS.md): scopes, under-barrel launcher or flamethrower, nailgun igniter,
  Lightning Gun lenses.
- **Our maps without id's pictures** (MAPPING.md "id's textures by name"; `maps/bsp_strip_textures.py --dry` lists them).
  Left: vrstart, vrtutorial, vrcalibration, vrteleporters, vrtrailer, vrarena, vrropesdemo. Each generator moves to pak0's
  names, then recompile, compare pictures, strip. To decide: prefer id1's maps over a mod's for a texture of the same name?
- **AD enemies' weapons for the player, the Deflector's gun, AD soldiers' gun models** (2026-10-15/23): ARCANE_DIMENSIONS.md.
- **AD's weapon upgrades as the weapon's own**, not the player's (ARCANE_DIMENSIONS.md 16.14).
- **AD inventory** (2026-10-12): the custom keys' names on the gadget's AD page, and the jump boots' power level.
- **AD's cinematic cameras in VR**: they move the player to the camera and back. Wanted: a fade with the head free, or a panel in
  the world. 2 to 3 days. AD's item keys (`no_item_offset`, `item_tossvel`) on our items (archive/ARCANE_DIMENSIONS_LOG.md 15.6).
- **The expansions in a headset**, no check recorded: the Super Axe's contacts and burst, axe buttons by hand, the new monsters' hit
  zones and gore, rune grips, the credits menu. One crash in a quick sweep of Dopa's maps has no known cause (archive/EXPANSIONS.md).
- **The dagger's flight** (2026-11-16): fine as it is; left: its point-first settling, "the dagger is much like an arrow"
  (Tunables).
- **Bloody shotguns' own look** (MG3 decision 4): skins for `v_shot`/`v_shot2` while `MG3_BloodyBits()` is set.
- **Art**: stretched UVs on the grappling hook's claws, rocket launcher, plasma gun, lava super nailgun and multi rocket
  launcher (archive/ROUND21.md; ask whether they still show); the body skins' wrists need the author's repaint.
- **Reliefs**: the expansions' missing ones, made as AD's; the AD relief authoring pilot (10 to 20 textures) is not started.

## 9. Refactors
Each is verified by an unchanged physics hash, the melee tests and `vr_menu_path_check`.

- **One player walk** (mpreview B4, large): `vr_pmove.cpp` copies sv_user.c's and sv_phys.c's walk line for line; a flat
  player on the server's own machine still walks the old one. Route all through `pmove::playerMove` with an EdictBody and
  drop the changed SV_WalkMove/SV_AirMove. Proof: `vr_pmove_trace` compared frame by frame (the old scripts for it are gone).
- **The object boundary** (archive/ARCHITECTURE_REVIEW_3.md): keep both directions at zero; fewer dual-use headers and less
  legacy state as modules change. The scanner can't prove replication, nor catch every macro or field added.
- **`Weapondrawnpose`** answers about 60 questions by number: named functions, a few whenever its file is open. Large. About ten
  rules written twice, for VR and flat: not checked whether they are merged (archive/REVIEW_NEXT_1222.md, items 81 and 82).
- **Switches that wait for the author**: `vr_bot_navmesh` (off, to be tried), `vr_agarms_warm` and `vr_agarms_retarget` (off: adopt or
  drop), `vr_bot_aim_error`, `vr_bot_reaction`, `vr_bot_swing_windup` (keep or retire), `vr_pmove_bots` (its scripts are gone) (archive/CLEANUP_FOLLOWUP_2026-12.md).

## 10. Big features (each needs its own decision)
- **Climb fractured surfaces** (2026-12-16): handholds on the inner faces a blast exposes, also flat and online; the hold
  lost when its face is carved away. Today only lips and flat tops hold (ROUND28 "geomodledge"), and the flat pits of several
  blasts in one spot can't be walked out of ("slopegrip").
- **Play as the monsters** (2026-12-20, a player's idea): "itd be awesome to throw spiky balls as a shalrath (vore)". Open:
  single player or against people; which monsters first; how a non-human body maps to two hands.
- **Ziplines** (2026-12-04, the author's request; ROPES.md): slide down a slanted rope by one or two hands, or a held weapon
  over the line, in VR and flat. Open: a map entity or slack ropes; speed, braking, letting go; enemies and ragdolls; sound.
- **Dynamic spawns: pick ideas** (2026-11-09): go through DYNAMIC_SPAWNS.md with the author. The prerequisites are built.
- **AI companion** (2026-11-15): a co-op partner that plays the campaign with you and takes commands (follow, stay, attack
  that, fetch, go there), like the Skyrim dog demo. Builds on co-op, FrikBot, the navmesh and the stealth AI.
- **Ranger's helmet and the biosuit's visor** (2026-11-18, the author): "having the Quake Marine Helmet also viewable as an
  option? You can put a little bit of lag to simulate being inside a helmet when moving the head and maybe use it to get some
  geometry culling going on for an extra bit of performance ... the biosuit, since it has a visor it would be cool to see the
  liquids dripping from it when leaving a body of liquid or simulating thin film interference when light hits the biosuit
  visor." The lag on the helmet's shell only, never on the view.
- **Pillar and pipe climbing** (2026-10-14): a hand braced each side, hand over hand. Research.
- **Rendering**: TAA tuned for the headset, then DLSS/DLAA and FSR 3.1 there (TEMPORAL.md 8 and 12); `.rtlights`;
  distance-field AO only if capsule and box AO leave gaps; QuakeRay unreviewed (github.com/f1ames0ff/QuakeRay).
- **Renderer ideas from Hexenwail** (2026-11-15; github.com/hexenwail/hexenwail): bicubic lightmap filtering
  (`r_lightmap_bicubic`, their gutter fix #113; small); DDS/KTX textures (img_dds.c; desktop, medium); CI that compiles every
  shader with glslang (small); Hi-Z occlusion culling (gl_worldcull.c; large, risky in VR).
- **Platforms**: Linux in VR confirmed on a real headset, the Steam Frame (LINUX.md); bHaptics (2026-10-11).
- **Emscripten/WebGL port** (2026-11-15): the game in a browser, flat first, from the Quest's GLES 3 profile. Open: threads
  (SharedArrayBuffer), the file system for paks, audio, download size. Reference: Hexenwail's web/ and docs.
- **Easier modelling** (2026-11-05; MODELS_IN_BLENDER.md): the format audit; models without a .blend (the spear).
- **glTF (.glb) for the hand and body models** (2026-11-03): with cgltf. Ask before downloading it.
- **Discord Rich Presence** (DISCORD.md): a logo if wanted, a try on Linux, a "join" button with room codes (`JOIN-HOOK`).
- **Multiplayer**: ideas left from Quakespasm-VR (GPL): archive/MP_DESIGN.md, "Open items moved from BACKLOG.md".

## 11. Performance and parked
- **The renderer's next steps**, in order: vulkan/RENDERER_REVIEW_2026-12-31.md, "What I would do first" (row 1's script and
  rows 2 to 4 and 13 are done; row 1's new traces are open). Mock stereo's slowest frames are longer than OpenGL's were in quiet e1m1 and in dense particles (vulkan/SPEED.md,
  "Desktop comparison after integration").
- **Renderer ideas left**: late latching, D16 shadow atlases; HDR on Vulkan still wants a look on an HDR screen
  (archive/vulkan/HANDOFF.md, section 4).
- **Hitches left** (12-25): r2m7 when the navmesh's tiles come in batches (vr_nav.cpp); 65 ms as a held limb is torn, 67 ms in heavy gore;
  `fileexists` reads the disk for each monster made in play (1 to 2 ms, an estimate): answer it from the load's listings.
- **Timings that need the PC alone**: archive/REVIEW_NEXT_1222.md, items 45, 46, 51, 53, 54, 59, 62, 63, and the gun effects in split-screen.
- **Frame drops close to active ragdolls** (a tester on a lower-end PC, 2026-11-18): cheaper since (ROUND29 "perfopt2_a").
  Left: the GPU close up, and a try on a lower-end PC.
- **Armoured beasts' draw cost** (ROUND26 "pcperf"): 16 beasts cost 0.77 ms CPU and 0.34 ms GPU. Next: a beast's pieces in
  one draw, as bones; a cheaper touch for armour debris; the rigid fit's Jacobi warm-started.
- **Mixed ammo loads in launchers** (the author, 2026-11-28; blocked for now by their decision), 1 to 2 days. The plan:
  RELOAD.md, "Not built: mixed loads in a launcher's tube".
- **Frame times under continuous carving** since its scratch buffers are reused: not measured (archive/REVIEW_NEXT_1213.md).
- **bench.sh's flat scenarios skip flat play** (`vr_enabled 0` without `-flatscreenmode`). Pass it, as
  `Misc/quakevr/bench/ab_trees.py` does; the old flat baselines then need recording again.
- **Only when a capture makes one the top cost**: decals, parallax option B and depth write, hit-box traces, shadows in
  crowded light, teleporter views, parallel model loading, kept level copies: PERF_DECISIONS.md, "Open items moved from
  BACKLOG.md". Pickup thinks: archive/PICKUP_THINKS.md (low priority).
- **A relay for the joins hole punching can't make** (the author, 2026-11-21: low priority, not now):
  Misc/rendezvous/README.md, "When the punch fails".
- **Multiplayer's older open points**, state not checked (archive/MP_PLAN_LOG.md): floods of name and colour changes, fuzzing of the
  sign-on, the voice ring against the real mixer, a lost move run as the previous one, a room code between two real networks.
- **Stealth AI: limits**: STEALTH.md, "Open items moved from BACKLOG.md".
- **Co-op in Dopa, MG1, MG3 and AD** (`soloOnly`, vr_campaign_registry.cpp; MG3.md, decision 6), and MG3's dm1: later. It then needs a
  session of two players: late joins, revival spots, Horde (archive/EXPANSIONS.md).
- **Rogue's teamplay variants** don't work in VR: the item handling is commented out (archive/TECHDEBT_2026-10-09.md 10).

## 17. Other
- **The magazines' anchors in three model tools**: `anchors.py`, `polish_weapons.py` and the Blender add-on's `mdl.py` look for
  `magMounts` in vr_view.cpp, but the table is in vr_magmount.cpp, so they find none and don't say so. Small.
- **A badge for the "Best Unique Twist" prize** the mod won, on ModDB and the other mod pages:
  https://www.moddb.com/groups/2026-mod-of-the-year-awards/features/editors-choice-mod-of-the-year-2026
- **Leg trackers in Body Calibration**: capture neutral stance, floor height, hip width, thigh and shin lengths beside the
  Quest's upper body; show which joints are inferred; check left and right; save per-user profiles; usable without trackers.
  SlimeVR legs with a one-second Align Legs are in (PCVR, SLIMEVR.md). Not measured: latency in a headset, VR and flat seats
  together, a guest under packet loss, the cost. A stomp missed under load has no known cause (archive/SLIMEVR_REVIEW.md).
