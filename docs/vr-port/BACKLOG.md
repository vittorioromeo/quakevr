# Backlog: agreed work for the next rounds

Work the author approved or asked about and that is still open, for whoever picks the next task: what is open, why, how
to see it, and the document with the detail. Remove an item when it ships; keep new ones as short. The section numbers
are cited from code and other documents: keep them. What was closed on 2026-12-22, and by what:
[archive/BACKLOG_CLOSED_1222.md](archive/BACKLOG_CLOSED_1222.md). ROUND26, 27 and 28 are in `archive/`.
By the author's decision (2026-11-05) these stay here: pickup thinks, heart gib and berserk pack, TAA/DLSS in the
headset. By design, not a bug (2026-11-19): the old hand "keeps aiming" after a hand-to-hand swap (`vr_2h_handoff` 1:
the gun hangs from its foregrip until the free hand grips the handle).

## 1. Open bugs and failing tests

- Quest 2 black screen with sound on beta 14. The supplied logs show 12 storage blocks per shader stage and no
  shader link errors. Check the first projection and eye readbacks on a headset (ROUND29, quest2black).

The kit's `NEXT_FAILS.md` has the newest numbers of the tests that fail on next, `Misc/quakevr/test_flaky.txt` the flaky
ones the runners know. Keep a test's limits until its cause is known.

### In the game

- **Hands on angled props in PCVR**: thumbs and single fingers sink into a pickup (4.5 cm into a rock at worst), and a
  cold contact check takes 1.1 ms at p95 (12 us median; 12-14, on a busy machine): the outliers aren't looked into.
  `grip_contacts_test.py`, seeds 1427 and 7419, above all rock 51 and brick 55 of seed 1427. ROUND28 "Picking up props by
  their edges".
- **Projectile hits (punch, agrunt 93)**: near misses and now and then wrong forearm odds against today's hulls.
- **The Lance (flat)**: it once stood straight up through all ten thrusts at an ogre 33 units off ("many thrusts: 0
  landed", `flatlance_test`, 1 run of 4 on 12-18), and once left the hand after a shaft hit (section 5, 1 of 10 runs).
- **Leaning**: monsters' aim at a leaning player isn't wired for Copper, Rogue's eel and lavaman, or AD's own
  checkattack (ROUND26 "leanaim").
- **Embedded blades**: a dead grunt held by the handle doesn't come to the hand from some spots (`vr_embed_test` 33 case
  46: the handle-hold motor); a held gib sits 2.25 units off the hand and snaps 8.3 cm (34: `carry2h::reaches` and
  `held::surfaceFit` measure the fist differently; its crate part failed too on 12-22); an axe swung at a lying corpse
  can land no blow (28 case 6: the axe's body probably pushes the corpse ahead of its own blow). Unproven: real heavy
  monsters, the handle hold's off-hand pose.
- **A staggering grunt's off hand** still ends over 6 units from its gun's grip now and then (2 of 12; ROUND28
  "gunfriction").
- **A dog wedged against a wall** can stay standing with `vr_knockdown_wiggle` 0 (not the default; not reproduced on
  12-06). ROUND26 "roughedges".
- **Ragdoll climb**: at seed 8 the pull works 4 times of 6 (the ogre "lost its hold"; the hell knight "slid back off the
  lip"). archive/ROUND25.md "Ragdoll climb leftovers".
- **ad_sepulcher isn't repeatable with the same seed** (11-30): `vr_bench_seed 7` and fixed frames give another
  `vr_bench_statehash` from run to run (4312 to 4335 edicts at the same frame). One cause, late limb models, was fixed
  since, and three comparisons on 12-07 were equal (ROUND27 "gorehash", "svtickopt", "aditemthink"). To close it: the
  same scene several times, some beside other games.
- **Finite water**: a spill under a lip is unproven (`lipcheck` needs a breach whose tunnel dips); online, a Toolgun brush
  holds a flood on the host only (clients have no standalone runtime brushes). ROUND28 "floodsync". A light seam of 22.6
  (16 allowed) in the saved river cavity, near (-419, -282): measure it again, floodsync fixed one of that kind.
- **A grass fire's contact** on a mixed-settings server: the server samples nearby placement on its own and doesn't know
  what a client alone has cut. Compare with the visible grass density and the webs' spacing.
- **The bridge in vrstart**: a small sphere carve changed 101 of 120,183 pixels outside its hole, beside the right-hand
  plank gap (12-16; not grass or water). The hub was rebuilt since: check it is still there, then the surface and depth
  buffers.
- **A game's first map load poses two of 32 grunts a little differently** from the later ones: the chest up to 0.5 units apart
  while they flinch or are hit. The first solved arm is the same. Cause not found.
- **The grunt's mesh**: `vr_rig2_check` on e1m1 gives 22 passes and 13 failures for progs/vrgrunt.mdl (six single
  joints, six pairs, random poses). Look at those vertices before changing weights; the live motion test passes.
- **The classic helmet's skin mask**: with `vr_body_ranger_head 1` and `vr_body_ranger_head_model 0` on vrtesthall,
  `vr_body_skin_mask_check` fails the metal tint. The default detailed head passes.
- **Linux Flatpak needed Steam folder access** (a tester): granting ~/.local/share/Steam made it work, though the
  manifest has `--filesystem=home:ro`. The launcher now prints the `flatpak override` to run; why it was needed isn't
  known.

### Quest

- **Memory in ad_tears**: much less since ROUND29 "memory". What is left to take, largest first:
  - The kept hulls of the map just left (187 MB): with `vr_hull_keep 0` they are gone, but going back costs a second of
    processor time on the PC. Time it on the headset first.
  - The world's textures, held twice (91 MB): each single texture as a view of its array's layer (`glTextureView`; the Quest 3
    has it, mipmapped layer views are unproven there). Medium.
  - The marks' page table (up to 88 MB, four copies): a table by face, page runs made at a face's first mark: under 1 MB. A shader
    and baking change. Their atlas (85 MB, 21 of 16384 slots used in ad_tears).
  - The edicts themselves (79 MB calm, 138 with all awake: 18 KB each, free slots too).
- **The sounds' mix on the Quest**: read `vr_snd_bench` there (cpu_read); a faster filter or a small cache if it is dear.
- **A save's snapshot on the thread pool**: later saves in ad_tears 9 -> 4 ms on the PC. The patch is written (kit's
  scratch/review1222, `ps_pool.patch`); it needs one line in seat_state_allowlist.txt.
- **A torch's light on one pillar of the start map** looked weaker when the map was loaded with the eyes not drawn. Not looked
  into.
- **Big fights**, every monster awake (Quest 3, 12-22): ad_magna (342) 39 to 41 fps, ad_sepulcher (513) about 39,
  ad_tears (674) about 15, that one not profiled. In the first two the CPU's frame is 24 to 27 ms: server physics a third
  to a half, the monsters' models an eighth to a quarter, no single function over a few percent (QUEST_OPTIMISATIONS.md,
  "Scenes, marks and names").
- A first start without a program cache compiled 100 GL programs in 29-35 s (11-28).
- Untested by us: Quest 3S. On PC, the Intel HD 630 link fix is unconfirmed on hardware.

### Tests that fail or flip

- **Flat screen**: `flatwall` "tilted": a shotgun aimed at a wall peaks 0.1125 degrees off the crosshair (limit 0.1),
  steady: the tilted pose or the measure's precision (run it again: ff4c1ce694 changed the gun's wall search). From run
  to run: `flatthrow` "move", `flatslide`'s slide pose "end" on e1m1, `flateject` `ssg` and `vr`, and
  `flatmelee_test.sh`'s last check (the shoved grunt's path).
- **Kicks** (vrtesthall, god and notarget): `flat_kick_tilt_test` is marginal or never gets its downed grunt ready;
  `flat_kick_jump_test` measures 5.05 units on landing against 4 (different retraction phases compared); the disarm
  fixture times out on the moving pose. Compare like phases and steady the placement first.
- **Armed mantle poses**: the hand contacts at the 64 lip pass; the joint angle checks (elbow, wrist) fail.
- **agrunt**: 91 in some full runs, never in small ones; 248's AD
  crossbow has little room (its first shot at 1.55 to 1.96 s, 2.0 allowed); 12 at seed 3 (the suite plays seed 1): the test
  player's open palm stops the grenade. **To write**: armed humanoids firing round a fresh crater, with a longer window than
  5 seconds (1, 12 and 248 no longer meet one).
- **A mod given with -game after quakevr** is no longer in the search path after a `map` command: its progs.dat isn't refused and
  the built-in game plays. Is that meant?
- **The builtins `clientpref` and `waterclimb`**: developer 1 says at each load that they are not implemented; their rows in
  game_table.cpp look dead.
- **Other flips**: `ragdoll_guard`, `vr_systems_test 15` (the blast's body doesn't knock the torch off), `vr_dm_test 19`
  (the bots' navmesh chase), the two-holder shove slipping before its wind-up, `wpnstate`'s off-grip pickups.
- **`twohand_regrip_test.sh`** 1/6: pick 0 is never held in both hands; the others move over a unit when one lets go.
- **`vr_wornpack_test`**: 21 (the death knight's pack box, and a shot through it) and 33 (no verdict line in 420 s on
  12-10; "thrown: it went N units the way of the throw" before that).
- **`armjitter_run`**: the tip limits: 4/0 on 12-13, 4/7 on 12-15 (ROUND28). Not run since.
- **`hotblade holster`** (the holstered axe found lying). **`blade_parts`/`superaxe`**: the hammer's length 5.9 -> 7.0
  and its glowing vertices 295 -> 172 with no model change; the author should look before the numbers move.
- **`geomoddoors_test.sh`**: at some seeds the mock's hand misses a light piece or takes a piece with one hand of two
  (ROUND28 "seedfails"). **`geomod_test.sh`** 12/2: e1m1 has no outer wall with bedrock behind it for its checks.
- **r2m1 (Rogue)**: `vr_run_enemies_check` needs an exemption: one counted monster is no monster edict, in id's own map.
- **`vr_nav_toptest`** takes a cut brush's box top as its top (none on shipped maps).
- **A map's first crater waits** for the world's classification job (vr_geomod.cpp `ensureClassified`, `startClassify`): about 2 s in one
  frame of ad_tears' fight with a busy pool. Waits for the user (question first-crater).
- **ad_magna's first frames** load door models (`vr_doorbit`), about 300 ms each with one pool thread.
- **Studio tests that assume a grunt's reach or a gun**: `stretch` (vr_agarms_stretch_base), `posekeys` with fists or the saw, the knight's
  `strikekeys`, vr_agrunt_test 34 on a knight.
- **The armed ogre**: a worn pack fit of its own; the Toolgun's Pick keeps only its right hand's weapon.
- **Fists and gun bashes on a wall** still have the slap and the ricochet the kick had (ROUND29 "kicksound").
- **Sounds sent from right on a wall's face** (the wall jump, perhaps others) lose about 10 dB: `outOfSolid` in vr_audio.cpp
  moves only those inside the wall. The wall jump waits for the user (question walljump-loudness).
- **Buttons named basebutn*** count as stone, not metal (vr_surface_material.cpp); adding them changes sparks and rubble too.
- **A climbing hand's grab** goes by the texture's name, not its destruction mark: a door marked as wood may sound of metal.
- **The light tool** gives 273 of vrtutorial's 14208 faces other light at every build: compare a map against two builds of
  the old one.
- **Lamp cards**: 66 and 118 unlikely ones wait for the user's answers (question lamp-cards-2); apply the export with
  `python Misc/quakevr/apply_lamp_verdicts.py <file>`. A guessed screen on an animated texture is guessed frame by frame.
- **`vr_hull_preloadtest`** fails on every build tried: 36, 56, 24 and 18 hulls missing on e1m1, e2m1, vrstart and ad_tears, none
  of them different.
- **`R_TranslateNewPlayerSkin`** (gl_rmisc.c) reads past the end of a pack's full-colour player skin.
- **To write**: a teardown test with a held worker beside `world_switch_test.sh`; a steep or drop spawn map; a drill bit
  hidden and shown again.

### Multiplayer and splitscreen

- **`mp_bodysync`**: another move each run, 24/6 to 30/0 (stomp, wall jump, kick 5 to 10.5 units apart, 6 allowed; an
  initial stance up to 5.3 off). B's copy of a fast leg move really differs, or the limit is too tight: undecided. Look
  at the first placement across interpolated teleports.
- **`mp_loss`** 15/1, steady: B's link over 12,288 B/s at 10% loss (the body's sway sends each worn piece again).
- **With the next change of the network format** (the author, 2026-12-22; it is 78 since ROUND29 "coopsync", 77 in betas 13 to 15: these two
  can still go into 78 before the next beta):
  the body's sway sent once and each PC works the worn weapons out from it (`mp_loss` passes then); and the last way a key press
  gets lost online closed (three lost packets in a row).
- **Reliable geometry traffic** isn't in the snapshots' budget: at rate 12000, 24,341 B/s with 11,942 of it reliable,
  and 12,345 without the geometry. Keep the collision's order and late joins right.
- **`mp_predictclimb`** ("B's body rose hanging", 6.75 to 10 units, 8 allowed), **`mp_ragsync`** (a settled ragdoll
  still sends 1.5 to 4.5 KB in 2 s now and then), **`mp_dm_axe`** (its weapon lost once in a batch) and
  **`mp_debugviz_listen`** (the bot's disarm overlay offset): on and off.
- **Seats**: seat 2's crouched sights (`vr_flatcrouchads_test seat` after `seat_join`, impulse 154) missed both
  comparisons with upright on 12-15 (4/0 on 11-30); no script runs it.
- **Not run yet**: a remote player's drill seen by two local seats; six hands on one body at once.
- **Several local seats joining a remote server** need their own identity and transport; `seat_join` needs a local host.
- **Known approximations, only if seen in play**: remote views guess a prop's exact mass and a creature's health (its
  drips); remote ladders lack the brush's cut outline; set-up boards stand where the map put them; wounds washed and
  opened again, and a remote head's submersion.

### Tools

- Tracy's GPU zones are lost after switching the GPU detail mid-run; some hidden mock eye or window captures come back
  black; about 45 test commands are still registered in `vr_main.cpp`.

## 2. 1.2 release prep (only on the author's word)

- Review the installer's settings page (`Misc/installer/settings_page.txt`): rows, order, labels, help; whether "VR or
  flat screen" belongs there (2026-11-06).
- A VR RenderDoc capture to confirm the performance work on real hardware (captures only: a replay in qrenderdoc was
  under way when the PC blue-screened on 2026-12-11).
- The lower-end presets (`vr_graphics_preset`) checked on real hardware.

## 3. Flat-screen (FLATPLAY.md)

- **Procedural reloads**: any gun still without a reload motion (the Reload Studio's list); the drawn rocket meets the
  port a hand's width past the rocket launcher's muzzle (ROUND26 "reloadmuzzle").
- **Recorded motions for flat melee and reloads** (2026-11-05): the recorder shipped (archive/ROUND24.md, "Animation
  recorder, phase 1"); phase 2 after the author records.
- **Left-handed mode** (2026-11-05): the mouse buttons' routing by hand (`flatplay::routeFire`) mirrored.
- **The two-handed melee pose** needs adjusting in flat play (2026-11-15; low priority).
- **Trailer: "taking the headset off"** (2026-11-19, the author's idea; once flat play is fully polished). It opens in
  VR; the player lifts both hands to their face as if taking the headset off; cut to an in-game room with a desk and a
  computer; Ranger sits down and starts playing the flat-screen version. Three in-engine shots joined in Resolve:
  1. A VR take: the hands fill the view, cut on black (optional: a fade when both hands are within ~15 cm of the head).
  2. A small generated map (desk, chair, monitor, lamp; MAPPING.md "vrtrailer"). The monitor's face is fullbright green,
     replaced in Resolve by flat gameplay.
  3. Ranger as a scripted actor (the body drawn for bots, along path_corners), filmed by a scripted camera from behind
     so the chair hides the legs (player.mdl has no sit), then a push into the monitor and a cross-fade to a real flat
     take.

## 4. Monsters' movement: the navmesh (NAVMESH.md)

- **Teleporters** (16 to 18): a scene on a map whose teleporter a button opens; AD's own `trigger_teleport` states
  (STARTOFF, estate) beyond the targetname rule; a scene where only the trail carries the hunter through (`nav_tele`'s
  dog sees you go in). The debug view didn't show in a headless screenshot.
- **Lifts** (10, 16): a scene for a train (e2m6's elevator, e3m4's: each is triggered first). The knight in `nav_lift`
  steps onto the lift and off again at the top before it rides.
- **Flyers and swimmers** (7): a 3D grid of open space for scrags and fish.
- **Flanking and cover** (7, 11): goal slots round the player, extra cost on polygons other monsters' paths use, cover.
- **The tower dog** (15): in `vr_arena_test 41` a dog left the south-west tower's top within 1.3 s and died of the
  256-unit fall (1 trial of 60); how is not found.

## 5. Survival Arena (ARENA_DIRECTOR.md)

- **Arena geometry that changes between waves** (the author's request, round 24), the navmesh following it.

## 6. Armed humanoids (the key feature; ARMED_MONSTERS.md)

- **AD's humanoids armed, then their worn packs** (2026-11-02): the death guard and crossbow knight are armed. Left: the
  others, and the author's look at the knights' packs and holds in VR. ARMED_MONSTERS.md, "Open items".
- **Crouching and crawling** (2026-11-05): a design study. A shot leg cripples, both legs crawl while still fighting
  (unarmed: retreat); for every humanoid, IK and aim right in any stance; leaning at corners and ledges.
- **Ogre as an armed humanoid** (2026-12-19, the author): "Ogre as an armed humanoid, can hold either chainsaw or drill
  in one hand, and any arbitrary weapon in the off hand."
- **Gremlins armed** (2026-11-02): Armagon's gremlin already steals and fires the player's gun; check its rig first.
- **Player disarm on by default in PvE** (the author, 2026-11-16: "very inconsistent"). Reworked since: jolts instead of
  dice, a warning before the drop, fists and heavy blows count (archive/ROUND25.md "disarmfix"). Left: their try in VR,
  then their OK to turn `vr_player_disarm` on. PvP (`vr_player_disarm_pvp`) is on.
- **A downed grunt's gun against the level and its own body** (2026-12-07: "I sometimes see an active ragdoll's gun
  penetrating the nearby ground/Wall"). Behind `vr_knockdown_gun_level` (0 the default; 1 a corpse's gun, 2 a living
  one's too). At 2 it still sinks ~3.25 units held (6 at worst, agrunt 281), and its weight (`vr_knockdown_gun_weight`)
  breaks the arm's aim, the tugs, an elite's get-up and a parry, all tuned for a massless gun; at 1 test 280's corpse
  grips fail. Needs the arm drive retuned against a gun with weight. The feel is the author's call. ROUND26
  "corpsegun9".

### Enemy behaviour ideas (the author's, 2026-11-29)

- **Enemy blades that stick in the player** (low priority): needs a player body that takes a blade, an active ragdoll of
  the avatar, and a way to pull it out. Explore cost and comfort first. Today a thrust never sticks in you.
- **Lunges**: a run-up thrust from further off (bayonet, spear, sword). Reuses `VR_AGP_Frame`'s step in, the thrust
  poses.
- **Charges**: shoulder down, running at you, knocking you back if it lands. Reuses the enemy shove's push, the
  directional parry's lunge line, the navmesh.
- **Thrown melee weapons parried mid-air**: reuses the thrown-weapon props, `VR_Parry_LineBlocks` on a swept line.
- **Grenades thrown as you throw them**, with an arc and a cook time; `VR_AG_FriendHold` for friends in the way.
- **Rolling or diving from explosives**: today they back off and dodge (`VR_AG_MinRange`, `VR_AG_Walk`).
- **Throwing your grenades back** while the fuse allows (the weapon take-up, `VR_AG_TakeBegin`, on the grenade).
- **Leading moving targets** with rockets, grenades, nails and plasma, less on easy (`VR_AGAI_Accuracy`).
- Ours: flanking in pairs; suppressing fire on your cover; feints that bait your parry; bayonet charges in a line; a torch
  in your eyes; kicking a grenade away; calling for help; blind fire round a corner.

## 7. Combat and feel

- **Crossed-sword parry** (2026-10-18): two blades crossed in front of the body count as a parry.
- **Re-record the melee eval takes** (2026-11-28, the author's decision): the old 177 had drifted from today's melee and
  are gone (their parked folder no longer exists); eval.sh isn't used until then. The author records a smaller set
  (vrmelee-recording; quakevr/motions/expect.cfg keeps the verdicts): per weapon class (axe/crowbar, sword, dagger,
  spear/pole, hammer/mace, fists, a bayonet stab, a two-handed blow) a slash, a stab, an overhead, a weak wiggle that
  must not hit, and a parry. Then a fresh baseline (eval.sh --full) and a canary list.
- **From Quake Combat+ v5.7** (2026-10-16; ideas only): hit-confirm audio layering; big monsters split and crawling.
- **Zombie arms torn off by a hard yank** (2026-12-12, the author: "sounds fun"): a zombie held by an arm and yanked
  hard loses it at the shoulder; the arm stays in the hand as a limb to throw, and it fights on one-armed.
- **Active ragdoll research** (2026-10-22): archive/FLINCH_RETROSPECTIVE.md, "Open items moved from BACKLOG.md".

## 8. Weapons, content and art

- **The dagger's flight** (2026-11-16): fine as it is; left: tune and refine its point-first settling, "the dagger is
  much like an arrow" (Debug > Tunables > Dagger Settling; vr_box3d_step.cpp).
- **AD enemies' weapons for the player, the Deflector's gun, and AD soldiers' gun models** (2026-10-15/23):
  ARCANE_DIMENSIONS.md, "Open items moved from BACKLOG.md".
- **AD's weapon upgrades as the weapon's own**, not the player's: the player's for now (ARCANE_DIMENSIONS.md 16.14).
- **Bloody shotguns' own look** (MG3 decision 4): bloody skins for `v_shot`/`v_shot2` while `MG3_BloodyBits()` is set,
  or MG3's models laid out as the Super Axe's.
- **The spear** has no source .blend (`make_spear.py` makes it).
- **AD inventory** (2026-10-12): the custom keys' names on the gadget's AD page, and the jump boots' power level.
- **Reliefs**: make the expansions' missing ones as AD's; the AD relief authoring pilot (10-20 textures) is unstarted.
- **Art**: stretched UVs on the grappling hook's claws and a few faces of the rocket launcher, plasma gun, lava super
  nailgun and multi rocket launcher (archive/ROUND21.md; ask whether they still show); the body skins' wrist texel
  density (needs the author's repaint at a higher resolution).
- **Our maps without id's pictures** (MAPPING.md "id's textures by name"): vrdestruct and vrmelee ship so. Left:
  vrstart, vrtutorial, vrcalibration, vrteleporters, vrtrailer, vrarena and vrropesdemo, which use 1 to 11 textures of
  pak1 each and, all but vrcalibration, vrteleporters and vrarena, some of a mission pack's (`bsp_strip_textures.py
  --dry` lists them). A map's generator moves to pak0's names, then: recompile, compare pictures, strip. To decide then:
  whether the loader should prefer id1's maps over a mod's for a texture of the same name.
- **Weapon attachments** (2026-11-26): the system and the bayonet are in. The next kinds (scopes, under-barrel grenade
  launcher or flamethrower, nailgun igniter, Lightning Gun lenses) and the open points: ATTACHMENTS.md.

## 9. Refactors

2. One player walk (mpreview B4): `vr_pmove.cpp` copies sv_user.c / sv_phys.c's walk, air, swim, gravity and flyMove
   line for line; a flat-screen player on the server's own machine still walks the sv_phys.c copy (so do bots with
   `vr_pmove_bots 0` and remote clients with `vr_net_permove 0`). Route
   them through `pmove::playerMove` with an EdictBody and drop the QVR-modified SV_WalkMove/SV_AirMove paths (or at
   least a qvr_checks rule tying each copy to its original), proven by traces compared frame by frame (`vr_pmove_trace`; the
   B11b scripts that compared them are gone).
Each verified by an unchanged physics hash, the melee tests and `vr_menu_path_check`.

3. The object boundary (archive/ARCHITECTURE_REVIEW_3.md): keep both directions at zero; fewer dual-use headers and less
   legacy state as modules change. The scanner can't prove replication, nor catch every macro or field added.

## 10. Big features (each needs its own decision)

- **Climb fractured surfaces** (2026-12-16): handholds on the inner faces a blast exposes, even in a steep crater
  without a ledge; intact walls as today; also on the flat screen and online, and the hold lost when its face is carved
  away. Today only lips and flat tops a carve makes are holds (ROUND28 "geomodledge"), and the flat pits of several
  blasts in one spot can't be walked out of ("slopegrip").
- **Play as the monsters** (2026-12-20, a player's idea): "itd be awesome to throw spiky balls as a shalrath (vore)".
  Open: single player or against people; which monsters first; how non-human bodies map to two hands in VR.
- **Dynamic spawns: pick ideas** (2026-11-09): go through DYNAMIC_SPAWNS.md with the author; the prerequisites are
  built.
- **Multiplayer**: ideas left from Quakespasm-VR (GPL): archive/MP_DESIGN.md, "Open items moved from BACKLOG.md". The
  relay is in section 11.
- **Discord Rich Presence** (DISCORD.md): shipped, on by default. Left: a logo (`vr_discord_image`) if wanted, a try on
  Linux, and a "join" button with room codes (the `JOIN-HOOK` places in vr_discord.cpp).
- **Ranger's helmet and the biosuit's visor** (2026-11-18, the author): "having the Quake Marine Helmet also viewable as
  an option? You can put a little bit of lag to simulate being inside a helmet when moving the head and maybe use it to
  get some geometry culling going on for an extra bit of performance ... the biosuit, since it has a visor it would be
  cool to see the liquids dripping from it when leaving a body of liquid or simulating thin film interference when light
  hits the biosuit visor." Comfort first: the lag on the helmet's shell only, never on the view. (The flat screen has a
  visor HUD.)
- **Easier modelling** (2026-11-05; MODELS_IN_BLENDER.md): the format audit and the models without a source .blend.
- **glTF (.glb) for the hand and body models** (2026-11-03): a cgltf loader filling the MD5 loader's structure, MD5 as
  fallback. Ask before downloading cgltf.
- **Pillar and pipe climbing** (2026-10-14): a hand braced each side, hand over hand. Research.
- **Ziplines** (2026-12-04, the author's request): slide down a slanted rope or cable by one or two hands, or a held
  weapon over the line, in VR and flat (ROPES.md). Open: a map entity or slack ropes; speed, braking, letting go;
  enemies and ragdolls on it; sound.
- **Rendering**: TAA tuned for the headset, then DLSS/DLAA and FSR 3.1 there (TEMPORAL.md 8 and 12; both work on the
  flat screen); `.rtlights`; distance-field AO only if capsule and box AO leave gaps; a GL-call audit before any Vulkan
  decision (VULKAN_MIGRATION.md); QuakeRay (github.com/f1ames0ff/QuakeRay) unreviewed.
- **Platforms**: Linux in VR confirmed on a real headset, the Steam Frame (LINUX.md); bHaptics (2026-10-11).
- **Emscripten/WebGL port** (2026-11-15): the game in a browser, flat first. Builds on the Quest's GLES 3 profile. Open:
  threads (SharedArrayBuffer), the file system for paks, audio, download size. Reference: Hexenwail's web/ and docs.
- **AI companion** (2026-11-15): a co-op partner that plays the campaign with you and takes commands (follow, stay,
  attack that, fetch, go there), like the Skyrim dog demo. Builds on co-op, FrikBot, the navmesh and the stealth AI.
- **Renderer ideas from Hexenwail** (2026-11-15; github.com/hexenwail/hexenwail):
  - Bicubic lightmap filtering (`r_lightmap_bicubic`, with their gutter fix #113): smoother shadows up close. Small.
  - Pre-compressed DDS/KTX replacement textures (img_dds.c): less VRAM, faster loads. Desktop only. Medium.
  - Hi-Z occlusion culling (gl_worldcull.c): only if a capture shows world draws as the cost; risky in VR. Large.
  - Small: CI that compiles every shader with glslang.

## 11. Performance and parked

- **Mixed ammo loads in launchers** (the author, 2026-11-28; blocked for now by their decision): with immersive
  reloading a launcher's tube takes the other kind only once empty (`VR_Reload_GunTakesAid`). About 1-2 days (ROUND26
  "ammomags"):
  - Each round's kind in tube order, as a bitmask on the weapon's record (bit i the i-th round from the muzzle), pushed
    at `VR_Reload_LoadInto`, popped per shot (last in, first out). Saves come free.
  - `W_AttackImpl_Fire` picks by the next round's kind; the flag, the model, the HUD's tile and `currentammo` follow it.
  - Every refund by kind: `VRTryUnloadWeapon`, holsters and the level's end, the eject, flat play's unload and
    procedural reload, the gun as a prop (`VR_Reload_IntoProp`), `VR_FlatReload_CycleIn`.
  - The ammo screen and gadget show "2 + 1" or the next kind; flat play's N chooses what the next reload pushes.
  - Tests: load 2 rockets and 1 multi, fire 3, refunds per kind, a save mid-tube.
- **Armoured beasts' draw cost** (ROUND26 "pcperf"): 16 beasts cost +0.77 ms CPU and +0.34 ms GPU, each armour piece its
  own alias entity (1960 draws a frame). Next: a beast's pieces in one draw (the pieces as bones, as the leather already
  is); a cheaper touch for armour debris; the rigid fit's Jacobi warm-started.
- **Single-pass stereo as ONE render pass on the Quest (S2)** (the author's decision, 2026-12-07; STEREO.md stages 4-5):
  sky, water, particles, world text, translucency, view entities and the in-tile grade in the multiview pass, so the
  tiler neither loads nor stores the two-layer targets twice. Why: the Quest doesn't foveate depth (S1 failed), and
  single-pass costs more GPU than two-pass (hub: 11.9 ms against 8.67). Expected 1 to 2 ms of GPU less. Risk: the look;
  every pass pixel-equal (`stereo_single_es_test`), the view entities' near plane per eye.
- **Frame drops close to active ragdolls** (a tester on a lower-end PC, 2026-11-18). Not the drive, hit traces or hand
  contacts; the strike sweeps got cheaper (archive/ROUND25.md "ragperf", "ragperf2", "box3dup"; a ragdoll's own pairs
  cost 0.04 to 0.13 ms). Left: the GPU close up, and a try on a lower-end PC.
- **Frame times under continuous carving** weren't measured when its scratch buffers were reused
  (archive/REVIEW_NEXT_1213.md, 5).
- **bench.sh's flat scenarios skip flat play**: they set `vr_enabled 0` without `-flatscreenmode`. Pass it, as
  `Misc/quakevr/bench/ab_trees.py` does; old flat baselines then need recording again.
- **Only when a capture makes one the top cost**: decals, parallax option B and depth write, hit-box traces, shadows in
  crowded light, teleporter views, parallel model loading, kept level copies: PERF_DECISIONS.md, "Open items moved from
  BACKLOG.md". Pickup thinks: archive/PICKUP_THINKS.md (low priority).
- **Stealth AI: limits**: STEALTH.md, "Open items moved from BACKLOG.md".
- **Dawn of the Machine's co-op and dm1** (MG3.md, decision 6): later.
- **A relay for the joins hole punching can't make** (the author, 2026-11-21: low priority, not now): a TURN-like
  fallback through the room service, only when a room-code join's direct link fails (a symmetric NAT and no forwarded
  port). Cost: 20 to 80 ms more, the pair's traffic through the VPS (~25 KB/s a player down), and its own abuse limits.
  Design: Misc/rendezvous/README.md, "When the punch fails".
- **Rogue's teamplay variants** don't work in VR: the item handling is commented out (archive/TECHDEBT_2026-10-09.md
  10).
- **Scenes `agrunt_dual_guns` and `armour_beasts`** are in no checklist line: keep, rename or retire them
  (ARMED_MONSTERS.md and test_numbers.txt name them).

## 12. Review of next through 7a8bd41912

Every point has a verdict: [the review](archive/REVIEW_NEXT_1212.md). Nothing is open.

## 13. Review of next through ed5882971d

What is left of [its follow-ups](archive/REVIEW_NEXT_1213.md) is in section 1 (tests to write, seats) and section 11.

## 14. Destruction yard follow-up

Moved to section 1: agrunt 248 and 264, `flatwall`, `geomoddoors`.

## 15. Quest PCVR enemy follow-up (14 December)

Moved to section 1: agrunt 264.

## 16. Vegetation checks after flatlite14

Moved to section 1: a grass fire's contact.

## 17. Other

- [ ] Integrate external leg trackers into Body Calibration. Capture neutral stance, floor height, hip width and thigh/shin lengths alongside Quest upper-body measurements. Show which joints are inferred, validate left/right assignment and save per-user profiles. Keep calibration usable without trackers.

Improve ModDB and other mod branding/marketing by creating a badge for the "Best Unique Twist" prize won by the mod here: https://www.moddb.com/groups/2026-mod-of-the-year-awards/features/editors-choice-mod-of-the-year-2026
