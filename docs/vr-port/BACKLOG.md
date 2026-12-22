# Backlog: agreed work for the next rounds

Work the author approved or asked about, not yet done, one or two lines each, with the doc that holds the detail.
Remove an item when it ships (git history keeps it); keep new ones as short. Last cleanup 2026-11-28 (archive/ROUND26.md "blclean2").
Staying here by his decision (2026-11-05): pickup thinks, heart gib and berserk pack, TAA/DLSS.
Checked, by design (2026-11-19, tester "Joyeuse"'s two hand-off reports, closed): the old hand "keeps aiming"
after a hand-to-hand swap is the designed two-handed hand-off (vr_2h_handoff 1: the gun hangs from its foregrip until
the free hand grips the handle), kept as is by his decision, no hints; a toss to the other hand isn't reproduced (the
mock toss keeps the hand's speed; a slow toss may hit the open palm after the 0.2 s vr_box3d_throw_grace).

## 1. Open bugs and failing tests

- **GL errors a Debug build prints** (12-20; the same callers on next before agent/staticlibs, 55f8efce38; not looked into): GL_INVALID_VALUE "<levels>, <width> and <height> must be 1 or greater", then "Invalid texture format", in pairs, from `Mod_LoadMD5Skins` (iw/gl_model_skins.c:77, a detailed body's `_glow` picture); "Invalid texture format" from the loading bar's `upload` (vr_shaderload.cpp:179, `toWindow`). That one comes and goes (in 5 of 6 runs); instead of it, or beside it, "Size and/or offset out of range" once in 3 runs of staticlibs, in none of 3 of next: not judged.

- Check thumb and single-finger clipping on angled pickups in PCVR. Replay grip_contacts_test.py seeds 1427 and 7419, especially rock 51 and brick 55 (1427). Inspect the cold contact retry cost. See ROUND28, Picking up props by their edges.

- **Projectile checks (punch)**. Investigate agrunt 93 near misses and intermittent forearm odds against current hulls. Reproduced on 6d0a7a68be. Check agshot output directly because the outer runner reports 0/0.

Open on 2026-11-28 (notes in archive/ROUND26.md; the named archive/ROUND25.md sections for older ones):
- **Lance pull-out flake**: `flatlance_test` section 5 lost the Lance once in 10 flat runs (2026-11-26: the hand empty after a shaft hit on a touching ogre, cause unknown). Lean aim is not wired for Copper, rogue eel/lavaman or AD's own checkattack. ROUND26 "lancepull"; archive/ROUND25.md "lance4", "flatembed".
- **VR embed test 24 (now 8/4, "embedfeel: timed out: case 3 state 1", 12-10) and test 33 case 46 still fail** (archive/ROUND25.md "embedregress"): 24's mock axe swing is aimed by the old pitch 0 (the axe ships 15.5); 33 case 46: a dead grunt held by the handle doesn't come to the hand (the ragdoll handle-hold motor).
- **Embedded blades**: real heavy monsters, saves, level change and multiplayer unproven (tests 14-20 written); the handle hold's off-hand pose isn't probed and a stab's gap now moves the body to the hand (keep as slack if that reads wrong; archive/ROUND25.md "embedgrip"); `vr_embed_test` 7 had 2 more failures in one run with the hold on.
- **Spears**: a thrown spear sticks in a grunt ~1 in 3 (skids at ~44 deg); armed grunts' spear pose is the sword pose; no spear .blend. archive/ROUND25.md "spear", "spearblunt".
- **Lance against a wall**: it tilts up and the off hand sits ~10 u off the pole, then lets go. archive/ROUND25.md "lanceoffhand".
- **Rope slide**: one elbow snap ~10 frames in (elbow IK). archive/ROUND25.md "flatfb1124b".
- **Dog wedged against a wall**: it can stay standing wedged with the wiggle off. archive/ROUND25.md "wallglue".
- **Flat: no low or sideways swing, so no flat leg sweeps** (his call 2026-11-24: not now).
- **Splitscreen**: agent/split (splitrender, SPLITSCREEN.md section 32) pushed, not merged; waits for his try; check `vr_dm_test 3`'s failure against next if it still shows.
- **Quest**: cold start compiles 100 GL programs, 29-35 s; LRZ in the opaque entity pass is dead after your leg holsters' batches; `vr_debug_alias_lrz 62` plus `vr_gl_alias_lazy_blend 1` together keep it: next, bisect that combination (ROUND26 "questperf2"); CPU-bound big fights (alias setup ~4 ms); Quest 3S untested by us; the Intel HD 630 link fix unconfirmed on hardware (archive/ROUND25.md "intelhd", beta4).
  hip1m1 (questopt, 2026-11-28, his perf recording): CPU-bound at 24 ms a frame in its fights (GPU 11.4): QuakeC 7.5 ms
  (profiled on the headset and cut since: questopt2, qcnative, aglod, qcbuiltins, qcvm), the flashlight's lightmap light
  4-5 ms (now ~1.6), models 2 ms, sound spikes 2.5 ms (not reached). Left: the props' think (2.7 ms: a native port of
  `VR_AG_PropThink`'s scans and parry frame), `agpose`, `limbpiece` for wearers in view, `navsteer`'s Detour queries
  (ROUND26 "questopt2" Open). The unworn headset's pauses are the Quest runtime's, not the game's (a proximity-sensor
  device setting: his call).
- **Spear/Lance numbers differ between trees** (quest vs mp, same commit): the relit junction was fixed 2026-11-26; no recheck of quest's spear/flatthrust numbers is recorded since: needs one.
- **scenario_check** fails in trees without Quoth kellbase / Dwell data (test bases, not code).
- **mp_dm_axe** loses its weapon once in a full batch (active DM bot), passes alone: flaky (ROUND26 "blfix1206", "cltags1206").
- **ad_sepulcher is not repeatable with the same seed** (qcidiom4, 2026-11-30): `vr_bench_seed 7` + fixed frames, the
  same exe, yet `vr_bench_statehash` differs run to run: 4312/4335/4333/4316 edicts at the same frame, even reseeded
  after the load. Something there spawns by wall clock, an unseeded random or iteration order (not chased). The idiom
  hash proof uses bench_crowd_ad for AD's monsters instead (repeatable, qcidiom5); pcperf's sepulcher A/B is noisier.
- **`vr_systems_test 18` (hip clock) prints its verdict through dprint** (qcidiom6, 2026-11-30): with `developer 0` (the
  runs' default) `hipclock_test: 8 passed, 0 failed` never shows, so a `-QuitOn` on it waits out the timeout (only the
  summary line `hipclock_test: 200 thinks, ...` prints). Same on origin/next 511abe23b and agent/qcidiom6 (8/0, hash
  f1e0e419, fields 18bcf0b6 on both with `developer 1`). Run it with `developer 1`, or make the systems tests set
  VR_Test's print flag (VR_Test_Print: bprint only with `vr_test_flags & 1`).
- **Real failures, alone, steady** (ROUND26 "flakysweep", "alwaysfail", "alwaysfail2", "godfallout"): flat tests failing with or without god (godfallout): `flat_ammo_key` 2 ("the toolgun in hand: N sent nothing", "the shotgun: N sent, nothing changed"), `flatslide` 4 (lean: "a shot across the leant head hits him"; keys: 3 swaps, R reloads, mouse 4 force-grabs), `flatthrow` 1 ("the client sent the cancel for the main hand's left button"), `flatvisuals` 2 ("dot: 1 red pixels added"; "dead, Immersive": the camera 2.3 from the head's eyes, run to run), `flatwall` a 1 ("the others: the ironsight waits", since 11-26); `attach_test` vr_embed_test 79 and 84 (VR) 3 and 2 failures on origin/next b0756f0fd, with or without god: "picked up by the hand: the same record", the stuck super shotgun "broken open by its B", "the off hand's round goes in"; agrunt 65 1/5 ("grab anywhere: an axe at its chest", parry raised 0.12, disarmed 1); agrunt 91 3/5 ("raggrab: 8/9 won").
- **Flaky, stay on `test_flaky.txt`** (5 unseeded runs, 11-27): agrunt 66 4/5, 67 4/5 and 209 4/5 (grab table 90%), 71 3/5, arena 11 4/5 (alone 25/0), ragdoll_ragtest 4/5 ("catch: NOT begun"), ragdoll_guard 4/5, `vr_systems_test 15` 2/5 (the blast's body never knocks the torch off), `vr_dm_test 19` (bot navmesh chase, 2 of 4 fail), mp_debugviz_listen's bot case (rare), flateject `ssg` and `vr` (run to run). `flatmelee_test.sh`'s last check ("the grunt is never pulled back ... ends 30 further", 12-01, flatkick): the shoved grunt's path differs run to run on one build (ends 134.6, 89.0; a coordinator's run 85.3 -> 80.6, FAIL); passed on origin/next 089266a82 once (136.2). The non-kick shove's code is unchanged by flatkick.
- **flat_kick_tilt_test** passes 12/0 on 958782e41f but is marginal: the tilted kick's `hits` is 1 (kick 1, aim z 13.9) with the downed grunt 24 units off; a run-to-run flake, not a test bug (teststab 2026-12-10).
- **mp_bodysync 28/2** (teststab 12-10, `mp_test.py suite --only mp_bodysync`): "stomp" 6.5 and "walljump" 10.5 units apart frame by frame at worst (limit `BODYSYNC_TOL` 6; amplitudes match, 26.4 vs 27.9 and 33.0 vs 31.3; B 110-144 ms behind): B's copy of a fast leg move differs from A's own; real divergence or a too-tight bound, undecided.
- **ragdoll_stagger**: the grunt's beaten backpedal falls at 0.43 s after 2 steps instead of 3 (F, not G; level ground, every trial); in a batched run the 8th steady grunt fell and the lip case got 5/8, while lip alone gets 8/8: something between a batch's runs (archive/ROUND25.md "realfix_stagger").
- **ragdoll_climb**: pull at seed 8 is 4 of 6 (the ogre "lost its hold" at 1.25 s; the hell knight "slid back off the lip" in the batched run; its chest stays under the lip ~2 s). archive/ROUND25.md "Ragdoll climb leftovers".
- **`vrtutorial_playtest.py`** (teststab 12-10): room 8's bench shotgun is fine (the `weapons` gate passes alone, `--from weapons`). The run's real first failure is the `fight` gate, on seed 0 and 1: the room 7 grunt (`func_vr_spawner`, `weapon=0`) now drops a Shotgun (3-6 shells, edict #8) not the burst rifle the test and the tip ("Take its rifle") expect; the 3 wall targets are not hit (no "pressed by"), the room 7 door stays shut, and every gate after it fails (34 of 52 pass). Not fixed (game: the tutorial's grunt weapon is rolled; a shot from 55 units off with the shotgun did not hit either: does a shotgun taken by hand fire in the mock?).
- **Tooling:** Tracy GPU zones lost after toggling GPU detail mid-run; some hidden-mock eye/window captures come back black; 15 test commands still registered in `vr_main.cpp`; `vr_physsound.cpp` keeps its own copy of the box test `R_SurfaceHoldsPoint` replaced for the light.
- **vrtrailer: the test's swing, not the game** (archive/ROUND25.md "testenv"): fails since 11-10; still open: a swing path whose blade crosses the neck sideways (8 of 9: killed, "a stab (0.82)" at 0.63 along the blade).
- **r2m1 (Rogue)**: a counted monster that is no monster edict is inherited from stock Quake (total_monsters 93, 92 FL_MONSTER edicts, 95 monster_* edicts); `vr_run_enemies_check` failing r2m1 needs an exemption, not a spawn-code fix.
- **Brush selftest** (teststab 12-10, `vr_brush_selftest` in vrtesthall): 260 checks, 6 failed: samples 7 and 8 fail with an empty reason, 15-18 "its text written again differs" (the sloped shapes' text rewritten: the check compares text for `axial` ones only). Not looked into.
- **Armour tests, 12-10 on 958782e41f**: `vr_agarmor_test 5` 23/1 (the same: plates 7 and 9 resolve to joint -1, so the test or the plate data names a joint the rig lacks); `vr_wornpack_test` 11 now 25/0, 21 23/2 ("its box round its model as turned: 17.8 x 19.9 x 20.2", "shots across it meet the pack's box only: 12 on it, 16 past it, 1 wrong"), 33 timed out at 420 s with no verdict line. Earlier note (ROUND27 "helmfit", 2026-12-07): `vr_agarmor_test 5` 23/1 ("corpse's right thigh and shin (joints 16+) worn as their own pieces 0 of 2: plate 7: joint -1"); `vr_wornpack_test` 11 24/1 ("gibbed: its pack comes off"), 21 22/3 (the death knight's pack box: "its box round its model as turned", "shots across it meet the pack's box only", "a shot of 35 on it takes G's pack off"), 33 11/1 ("thrown: it went N units the way of the throw", N -2.5 / 8.3 run to run); 1 passed 25/0 on the branch, 23/2 on next ("killed: ... the control enforcer's loot", "gibbed"): flaky. (`vr_agarmor_check progs/vrbody.mdl` failing "the shells made" on next was the check asking for the authored rig: fixed on agent/helmfit.)
- **Known failing, flakehunt's leftovers** (archive/ROUND25.md "flakehunt"): hotblade `holster` (the holstered axe found lying: the test's holster move); `blade_parts`/`superaxe` (the hammer's length 5.9 -> 7.0 and glowing verts 295 -> 172 of 795 with no model change: wants his look before the numbers move); nav_lift_down (the knight boards, loses "on the lift", gives the ride up; also with vr_hull_holes 0: ROUND25 "noisefix").

## 2. 1.2 release prep (only on his word; the 1.1 list was archive/RELEASE_TODO.md)

- Review the installer's settings page (`Misc/installer/settings_page.txt`): rows, order, labels, help; whether "VR or
  flat screen" belongs there (2026-11-06).
- A VR RenderDoc capture to confirm the perf work on real hardware.
- The lower-end presets (`vr_graphics_preset`) checked on real hardware (round 20).
- `vr_flat_chest_down`: default 0.3, his 0 (plates hidden at 0.3 on the flat screen); decide at release prep.

## 3. Flat-screen (FLATPLAY.md)

- **Procedural reloads: what is left** (2026-11-05; shipped for the shotgun, the super shotgun, the magazine guns and nailguns, the launchers and the heavy revolver: ROUND26 "flatprocreload", "prlfix", "prlmove", "reloadsys", "reloadmags", "reloadmuzzle"): any gun still without a reload motion in the Reload Studio (check its list); the drawn rocket meets the port a hand's width past the rocket launcher's muzzle (reloadmuzzle "Open").
- **Recorded motions for flat melee and reloads** (2026-11-05): phase 1 recorder shipped (archive/ROUND24.md, "Animation
  recorder, phase 1"); phase 2 after he records.
- **Left-handed mode** (2026-11-05): the mouse buttons' routing by hand (`flatplay::routeFire`) mirrored.
- **Flat-screen two-handed melee pose adjustment** (2026-11-15): he ticked the checklist item for now; the 2H melee pose in
  flat play needs adjusting later; low priority.
- **The window's graphics** (round 20): float scene, tone mapping, grades and bloom on the window; check each feature
  with VR off.
- **Flat-screen trailer: "taking the headset off"** (2026-11-19, his idea; once flat play is fully polished). It opens
  in VR; the player brings both hands to their face as if lifting the headset off; the view changes to an in-game room
  with a desk, a chair and a computer; Ranger walks to the desk, sits, and starts playing the flat-screen version.
  Easiest route (three in-engine shots, joined in Resolve; reuses vrtrailer's generated-map + scene-QC pattern,
  MAPPING.md "vrtrailer", and TRAILER.md's takes):
  1. **VR shot**: recorded live in the headset as a take; he lifts his hands to his face, the hands fill the view, cut
     on black. Optional in-engine help: a "hands at the face" fade to black (both hands within ~15 cm of the head
     for 0.3 s) so the cut lands on its own.
  2. **Desk room**: a small generated map (`vrdesk_gen.py`, from vrstart/vrtrailer parts: room, desk, chair, monitor,
     a lamp). The monitor's face is a fullbright pure-green texture, replaced in Resolve by the flat gameplay footage
     (planar tracker for a moving camera): no render-to-texture work in the engine.
  3. **Ranger** as a scripted actor (the remote-player/bot body we already draw for MP bots; the scene QC walks it along
     path_corners), filmed by a scripted camera (svc_setview to a camera entity with a dolly, as vrtrailer's scene).
     Sitting: Quake's player.mdl has no sit; easiest is framing from behind with the chair back hiding the legs and the
     body lowered, or one baked sit pose with the pose tools if a side view is wanted.
  4. **Into the game**: the camera pushes into the monitor and cross-fades to a full-screen flat take (recorded with
     the takes tool), so the last shot is real flat play.
  New work, small: the desk map generator, the scene QC (actor walk + camera), optionally the hands-to-face fade and a
  sit pose. Everything else exists.

## 4. Monsters' movement: the navmesh (NAVMESH.md)

- **Teleporters** (NAVMESH.md 16): walkers path through teleporters (one-way far links, shut ones closed, paired gates
  walked through when the box fits; NAVMESH.md 17: lining up in front of a wall teleporter, ranged monsters walking
  through a gate between shots, the plan drawn through, the `vr_nav_teletest` metric; NAVMESH.md 18: the stealth
  trail goes through a teleporter he went into, `vr_stealth_chase_tele`). Left: a scene on a map whose teleporter is
  gated by a button; AD's own `trigger_teleport` states (STARTOFF, estate) beyond the targetname rule; a scene where
  the trail is what carries the hunter through (`nav_tele`'s dog sees him go in: it passes with the trail off too);
  the debug view didn't show in a headless screenshot (not even the mesh).
- **Lifts** (NAVMESH.md 10, 16): on by default; the reach scene (`nav_lift`) and the waiting-at-the-top case
  (`nav_lift_down`: the lift is called up). Left: a scene for a train (every id train with stops is triggered first:
  e2m6's elevator, e3m4's).
- **Brushes beyond the world** (ROUND26 vsnav): the navmesh now cuts any brush reaching past the world's box (old
  vrstart's mesh lost the whole island to one). The cause is fixed at the source (ROUND26 clipstray: `recoverClips`
  boxes a sliver piece that lost its faces, and cuts a clip brush to its bounds where its moved faces reach past them;
  `vr_hull_strays` says 0 and 0 on 21 maps), so the navmesh's cut is now only a safety net. Left: `vr_nav_toptest`'s
  input check takes a cut brush's box top as its top (none on shipped maps).
- **Flyers and swimmers**: a 3D grid of open space for scrags and fish (NAVMESH.md 7).
- **Flanking and cover**: goal slots round the player, extra cost on polygons other monsters' paths use, cover use
  (NAVMESH.md 7, 11).
- **The tower dog fall**: `vr_arena_test 41`'s last capped trial (1 of 60): a dog leaves the south-west tower's top
  within 1.3 s and dies of the 256-unit fall; how it goes over the edge is not found (NAVMESH.md 15).

## 5. Survival Arena (ARENA_DIRECTOR.md)

- **Arena geometry that changes between waves** (his request, round 24): the layout altered between waves, the navmesh
  following it (movers are already flagged blocked: NAVMESH.md 5).

## 6. Armed humanoids (the key feature; ARMED_MONSTERS.md)

- **AD's humanoids armed, then their worn packs** (2026-11-02; same section): the death guard and crossbow knight are armed (ROUND26 "adknights"); left: AD's other humanoids, and his look at the knights' packs and holds in VR.
- **Crouching and crawling** (2026-11-05): a design study. A shot leg cripples, both legs crawl while still fighting
  (unarmed: retreat); generic for every humanoid, IK and aim right in any stance; leaning at corners and ledges.
- **Ogre as an armed humanoid** (his words 2026-12-19): "Ogre as an armed humanoid, can hold either chainsaw or drill
  in one hand, and any arbitrary weapon in the off hand."
- **Gremlins armed** (2026-11-02): Armagon's gremlin already steals and fires the player's gun; check its rig first.
- **Player disarm: make it consistent, then on for PvE** (his notes vrragtriggers 2026-11-16 00:33, vrtesthall 00:48):
  off by default for 1.1 (`vr_player_disarm` 0; the feature and its sounds stay). Very inconsistent: hard to predict
  whether a shot or blow knocks your gun out; some enemy melee never disarms; enemies punching (fists) never disarm you.
  Needs tuning and fixes (QC/vr_playerdisarm.qc: which blows count, the rolls, feedback before the drop). Once polished,
  on by default in PvE. Multiplayer: two settings, PvE and PvP; PvP on by default (the MP branch does it), PvE off
  until this is done. 2026-11-22 (disarmfix, ROUND25): PvE now by jolts (no dice, a warning before the drop, fists and
  heavy blows count); left: his try in VR, then his OK to turn `vr_player_disarm` on.
- **A downed grunt's gun against the level and its own body** (his ask 2026-12-07: a living knocked-down grunt's gun
  collides with the level and its own body, except the holding hand and forearm; "I sometimes see an active ragdoll's
  gun penetrating the nearby ground/Wall"). Parked behind `vr_knockdown_gun_level 2` (default 0, as before; 1 a
  corpse's gun only). With it on the gun still sinks ~3.25 units held, 6 at worst (vr_agrunt_test 281), and the arm's
  swing and aim (ragspring), the tugs on its gun, an elite's get-up and a parry were tuned for a massless gun that never
  met the level: its weight (`vr_knockdown_gun_weight`, needed to hold it out) breaks them. Corpses too: that weight
  on a dead hand's gun made test 280's corpse grips fail. Needs the arm drive retuned against a gun with weight on the
  floor; his call on the feel. ROUND26 "corpsegun" through "corpsegun6".

### Enemy behaviour ideas (his words 2026-11-29, agbayonet; fb1127n/words_1129a.md items 2 and 5)

- **Enemy blades embedding in the player: player active ragdolls** (low priority, exploration; his item 2): an armed
  humanoid's bayonet thrust is a normal parryable blow and never sticks in you (ROUND26 "agbayonet"). Sticking it in
  needs a player body that takes a blade: an active ragdoll of the avatar (vr_avatar.cpp's body, Box3D ragdolls,
  vr_raggoals.cpp's goals to keep it up), the axestick attach (vr_axestick.cpp attachBlade) on it, and a way out (the
  other hand pulls it out: the attach pull-off). Explore first: cost and comfort.
- **Lunges** (his item 5): a run-up thrust from further off (a bayonet's, a spear's, a sword's); reuses VR_AGP_Frame's
  step in, the thrust poses (VR_AGP_ThrustPose, the pole thrust), the melee arc's reach (VR_MeleeBlow).
- **Charges**: shoulder down, running at you, knocking you back if it lands (a side-step dodges it); reuses the enemy
  shove's push (vr_enemyshove.qc), the lunge line of the directional parry (VR_DRP_Lunge), the navmesh path.
- **Thrown melee weapons parried or deflected mid-air**: an axe, a dagger, the spear thrown at you, knocked away by your
  weapon swung across its flight; reuses the thrown-weapon props (CreateThrownWeapon), the axestick embeds,
  VR_Parry_LineBlocks against a swept line, the armed humanoids' rearm.
- **Grenades thrown as you throw them**: an arc from its hand with a cook time; reuses the player's grenade props and
  fuse, the throw physics (vr_throw_*), a Pose Studio throw key, VR_AG_FriendHold for friends in the arc.
- **Rolling or dodging explosives**: a roll or dive from a grenade or rocket landing near; reuses VR_AG_MinRange's
  backing off and the dodge step (VR_AG_Walk), the ragdoll get-up for a dive, aglegs' kneel.
- **Throwing your grenades back**: one landing near it taken up and thrown back while its fuse allows; reuses the
  weapon take-up (VR_AG_TakeBegin: reach, grab, lift) on the grenade prop, then the throw above.
- **Leading moving targets with projectiles**: rockets, grenades, nails and plasma aimed where you will be (your velocity
  over the flight time), less on easy; reuses VR_AGAI_Accuracy's skill scale, the AG aim (VR_AG_Expose), the
  projectile speeds in the weapons' data.
- Ours: **flanking in pairs** (one pins you, the other circles: the navmesh, VR_AG_FriendHold, the aware meters);
  **suppressing fire on your cover** when you duck (VR_Lean_Clear, vr_agrunt_aim_exposed); **your dropped gun picked
  up and used** (the rearm, weighted to yours: VR_AG_PickWeapon); **feints** (a wind-up broken off to bait your parry:
  VR_AGP_Times' phases, VR_DRP_Timing); **bayonet charges in a line** (bayonet grunts closing together: the thrust and
  VR_AG_ShoveCloseIn's step in); **a torch in your eyes** (the dazzle, vr_armedgrunt_dazzle.qc, turned onto your
  view; the flashlight mount idea in ATTACHMENTS.md); **kicking a grenade away** (the shove's push on a prop,
  VR_EnemyShove_Push); **calling for help** (a hurt one's shout waking others in earshot: the stealth AI's noise);
  **blind fire round a corner** (the lean aim, VR_Lean_*, used by them: the gun out, poor accuracy).

## 7. Combat and feel

- **Crossed-sword parry** (2026-10-18): two blades crossed in front of the body count as a parry. After the AD melee work.
- **Re-record the melee eval takes** (2026-11-28, his decision): the 2026-10-12 takes (177, with the eval baseline)
  had drifted too far from today's melee and were parked (F:/QVR-Parked/2026-11-28/melee_takes; the kit's
  eval_baseline.csv and canary.txt emptied; eval.sh not used until then). He records a new, smaller set in the VR
  recorder (vrmelee-recording; quakevr/motions/expect.cfg keeps the expected verdict per name): per weapon class
  (axe/crowbar, sword, dagger, spear/pole, hammer/mace, fists, a bayonet stab, a two-handed blow) one each of a slash,
  a stab, an overhead, a weak wiggle that must not hit, and a parry; plus the neck snap, lift/judo and leg cases if
  still wanted. Then: a fresh baseline (eval.sh --full), a canary list, and the rule in the kit's brief_rules lifted.
- **From Quake Combat+ v5.7** (2026-10-16; ideas only, nothing of theirs reusable): hit-confirm audio layering;
  wounded monsters bleeding a trail, big ones split and crawling.
- **Flies on corpses and gibs** (2026-10-02): flies and their particles on every body after a few seconds; Armagon's
  head flies are off (`vr_head_flies` 0).
- **Zombie arms torn off by a hard yank** (2026-12-12, his: "sounds fun"): a zombie held by an arm (limb grabs,
  vr_foegrab_ragdoll) and yanked hard loses the arm (the dismember's cut at its shoulder joint, the arm left in the
  hand as a limb to throw); it fights on one-armed. Needs: a yank measure on the held arm (the hand's speed or the
  hold's load over a threshold, as the leg's yank), the cut on a living active ragdoll, its one-armed animation.
- **Swimming strokes heard more** (2026-12-20, a player's: "no 'woosh' for stroking"): strokes do play today, VR
  (vr_physics_water.cpp, past its power gate, loud as the stroke was fast) and flat (vr_flatswim.cpp): under water
  vr/swim_soft / swim_hard, at the surface the recorded strokes. Suggestion: a lower power gate and a floor on the
  volume for slow strokes, and a short whoosh at the surface too, so every stroke is heard (ROUND28 "gunsound").
- **Rope tension** (2026-12-20, the same player: "the rope could have a satisfying tensing"): a climbable rope plays
  only its grip (vr_physsound.cpp ropeGrab) and a chain its clinks. Suggestion: a fibre creak when the rope takes the
  player's weight (a grab after a fall, a swing's low point), louder with the load, made from our own creak/strain
  recordings (no new downloads).
- **Active ragdoll research** (2026-10-22): archive/FLINCH_RETROSPECTIVE.md, "Open items moved from BACKLOG.md".

## 8. Weapons, content and art

- **The dagger's flight, next patch** (his note vrtesthall 2026-11-16 00:38): fine for 1.1; the tunables shipped
  (ROUND25 "The dagger's own point-first settling"); left: tune the values, refine its point-first settling, "the dagger is much like an arrow" (Debug > Tunables > Dagger Settling: its own strength, time, angle,
  tumble and spin damping, times the swords'; vr_box3d_step.cpp pointAlign).
- **One model per gun, not one per ammo type** (2026-11-16, his words): "rather than having different models for the
  ammo types, we should be able to adjust one single model: add attachments, change parts or textures; maintaining two
  separate sets of models with different rules is annoying and causes issues." (Today `v_lava`, `v_lava2`,
  `v_light_plasma` and `v_multi2` each repeat their base's housing, cuts and weapons.txt slot: archive/ROUND25.md, "vr1116c".)
- **AD enemies' weapons for the player, the Deflector's gun, and AD soldiers' gun models** (2026-10-15/23):
  ARCANE_DIMENSIONS.md, "Open items moved from BACKLOG.md".
- **Bloody shotguns' own look** (MG3 decision 4): bloody skins for `v_shot`/`v_shot2` while `MG3_BloodyBits()` is set,
  or MG3's models laid out as the Super Axe's (`QC/vr_mg3_weapons.qc`).
- **AD inventory** (2026-10-12): the custom keys' names on the gadget's AD page and the jump boots' power level.
- **Reliefs:** generate the expansions' missing ones as AD's; the AD relief authoring pilot (10-20 textures) unstarted.
- **Art:** stretched UVs on the grappling hook's claws and a few faces of the rocket launcher, plasma gun, lava super
  nailgun and multi rocket launcher (archive/ROUND21.md; ask whether they still show); body skins' wrist texel density (needs
  his repaint at a higher resolution).

- **The other shipped maps without id's pictures** (yardmaps s3, 2026-12-13; ROUND28 "yardmaps s3", MAPPING.md "id's
  textures by name"): the loader and the tool are in and the yard ships so. vrstart, vrtutorial, vrcalibration,
  vrteleporters, vrtrailer and vrarena each use textures a shareware install lacks (pak1's; vrstart and vrtrailer four
  of Dissolution of Eternity's: cliff2_1, grass1_1, rock5_1, wood1_3). Per map: move its generator's texture list to
  pak0's names (`bsp_strip_textures.py --dry` lists the ones to replace), recompile, compare pictures, strip. Once all
  are stripped, no map of ours carries id's pixels and a texture missing from a player's Quake is a check for him.
  Also to decide then: whether the loader should prefer id1's maps over a mod's with the same texture name.

## 9. Refactors (1.1 is out: now due)

- **Seat and network migration** (SPLITSCREEN.md, 2026-12-15). The old twohand_regrip_test fails 6/7 identically on batch23 and after splitting grip storage (movement over a unit on five picks, pick 0 never taken). The torch over boxes moves 2.51 cm on both builds, and the dead ogre pickup is intermittent. Compare the old kick fixtures (jump chamber, tilt hit and lane 1 stomp setup fail on batch23 too). The flat body-view test sees the trunk crouched walking at 70 degrees down (71/144 frames on both batch 23 and 45). The flat sweep had 18 failures beyond 19 known ones, all 18 matched batch 23 exactly. Track intermittent settled ragdoll traffic (1.5–3 KB in 2 s in three runs, then passed all 11 unchanged) and the occasional two-holder shove slipping before wind-up. The water stress test intermittently reaches meshcheck before the wave mesh after keeping 31 workers busy (also before46), and some single carves exceed 0.5 ms. Geomod on e1m1 found no bedrock wall, missing outside and lighting checks, and the geomodrender style target was corrected on Dec 16 after confirming both builds hit an untextured obstruction. The agrunt 78 test on vrtesthall needs fixture work (15/48 with no grip override, 31/48 with grip mode 1 and debug on, identical logs before and after the overlay split). The embedded blood fixture failed 9/16 on both the earlier before46 build and the split build. The stacked decal pixel comparison also failed both (325 and 663 pixels lighter respectively, varying control masks). The mixed-module migration is complete. Remaining test investigations include the timing-sensitive mp_predictclimb pull (6.75–10.02 units, also below 8 before the split), wpnstate off-grip, flatthrow quick rock drop, mapflameburn detach health, and the 23 drill fixture failures reproduced on the preceding builds. Investigate intermittent mp_loss upload budget failures with very short traces on fast headless runs. Both the pre-split and split movement builds have exceeded the limit. Also investigate mp_armed combat and rate caps. Reliable traffic dominated the excess in a rate-limited run and both checks failed on the pre-split build too. Check the VR walk through door rubble (variable clearance after 4.31 seconds) and review the old Quoth pose pin against the intended grip before updating it. Investigate the existing flatplay hand lock error (0.839 units strafing) and flatswim old-eye control (6.8 units ahead).

1. Formatting: clang-format (Zancle configs) on first-party code, `// clang-format off/on` round hand-aligned tables,
   then clang-tidy fixes; one commit in `.git-blame-ignore-revs`. Never Ironwail's code. Hold until agent/split is merged (a mass reformat conflicts with it).
2. One player walk (mpreview B4): `vr_pmove.cpp` copies sv_user.c / sv_phys.c's walk, air, swim, gravity and flyMove
   line for line; a flat-screen player on the server's own machine still walks the sv_phys.c copy (so do bots with
   `vr_pmove_bots 0` and remote clients with `vr_net_permove 0`). Route
   them through `pmove::playerMove` with an EdictBody and drop the QVR-modified SV_WalkMove/SV_AirMove paths (or at
   least a qvr_checks rule tying each copy to its original), proven by traces compared frame by frame (`vr_pmove_trace`; the
   B11b scripts that compared them are gone).
Each verified by an unchanged physics hash, the melee tests and `vr_menu_path_check`.

## 10. Big features (each needs its own decision)

- **Climb fractured surfaces** (2026-12-16). Allow handholds on exposed interior faces created by destruction, even in a steep crater without a ledge. Preserve normal restrictions on intact walls. Include flatscreen escape, multiplayer and invalidation when a held face is carved away.
- **Play as the monsters** (2026-12-20, a player's idea): an "enemy mode" where the player is the
  monster, e.g. throwing spiky balls as a vore ("itd be awesome to throw spiky balls as a shalrath (vore)"). Open: single
  player, or against human players in multiplayer; which monsters first; in VR, how non-human bodies map to two hands.

- **Carved world, stages B and C** (2026-12-10; DEFORMATION.md "Path 3"; stage A built, branch agent/geomodA):
  B: merge the PVS round a carve (drop the HM3 all-visible stopgap), open the navmesh through a crater (remove
  the promoted world brushes from the mesh), send the discard boxes to remote clients, read the carved world in
  client prediction/playerBoxFits/lowceil; C: explosions carve (`T_RadiusDamage`), debris from the removed
  volume, lighting of the pieces matched to the lightmap.
- **Dynamic spawns: pick ideas** (2026-11-09): go through DYNAMIC_SPAWNS.md with him (its idea list and "Systems ideas
  from the 2026-11-09 audit"); the prerequisites are built.
- **Multiplayer: what is left** (co-op, joins, voice chat, NAT punch shipped: ROUND25/26, MULTIPLAYER.md): our VR systems synchronised, from
  Quakespasm-VR (GPL): archive/MP_DESIGN.md, "Open items moved from BACKLOG.md"; the relay and the review lows are in sections 1 and 11.
- **Discord Rich Presence** (2026-11-18, his request): built 2026-11-20 (DISCORD.md; branch agent/discord): the RPC over
  Discord's local IPC pipe, no SDK; Menu Settings > Discord Status (`vr_discord`, off by default). Left: he creates the
  Discord application and gives its id (`vr_discord_appid`, then the shipped default) and, if wanted, a logo asset
  (`vr_discord_image`); decide whether it ships on; try it on Linux; the "join" button with multiplayer room codes
  (the `JOIN-HOOK` places in vr_discord.cpp).
- **Ranger helmet and biosuit visor view** (2026-11-18, his words): "having the Quake Marine Helmet also viewable as an
  option? You can put a little bit of lag to simulate being inside a helmet when moving the head and maybe use it to
  get some geometry culling going on for an extra bit of performance. The question also extends to the biosuit, since
  it has a visor it would be cool to see the liquids dripping from it when leaving a body of liquid or simulating
  thin film interference when light hits the biosuit visor." Ideas: an optional helmet interior at the view's edges
  (comfort first: the lag only on the helmet shell, never on the view), its edges usable as a cheaper view mask for
  culling/foveation (Quest); the biosuit's visor overlay with drips after leaving a liquid and a thin-film tint where
  lights hit it.
- **Seated play** (2026-10-18): holster and pouch zones laid out for a seated body, picked from the seated calibration.
- **Easier modelling** (2026-11-05): weapons have source .blends with export on save (MODELS_IN_BLENDER.md); left: the
  format audit and the other models.
- **glTF (.glb) for the hand and body models** (after 1.1; 2026-11-03): a cgltf loader filling the MD5 loader's
  structure, MD5 as fallback (ask before downloading cgltf). Weapons and other .mdl models stay.
- **Pillar and pipe climbing** (2026-10-14): a hand braced each side, hand over hand. Research.
- **Ziplines** (2026-12-04, his request: "ziplines"): slide down a slanted rope/cable while hanging from it, by one or
  two hands, or by a held weapon or tool over the line in VR and flat. Builds on the rope system (ROPES.md: rope/chain
  physics, climbing, cutting) and hanging/ledge grabs. Open: map entity (point-to-point cable) vs reusing slack ropes;
  speed, braking and letting go; enemies/ragdolls riding it; sound. Needs its own decision.
- **Rendering:** TAA tuning for the headset, then DLSS/DLAA and FSR 3.1 (TEMPORAL.md, section 12's questions);
  `.rtlights` support; distance-field AO only if capsule/box AO leaves gaps; a foveation check and a GL-call audit before
  any Vulkan decision (VULKAN_MIGRATION.md); QuakeRay (github.com/f1ames0ff/QuakeRay) unreviewed.
- **Platforms:** Linux (WSL build in progress), Steam Frame (with kblood), bHaptics (2026-10-11); the standalone Quest build shipped (ANDROID*.md; its open points in section 1).
- **Emscripten/WebGL port** (2026-11-15): the game in a browser (flat first; WebXR later?). Builds on the Quest work's
  GLES 3 profile (`-glescompat`, agent/quest) and the no-child-process mode; open: threads (SharedArrayBuffer), the
  file system for paks, audio, download size.
- **AI companion** (2026-11-15): a coop partner that plays campaigns/levels with the player, using the navmesh
  pathfinding and answering the player's commands (follow, stay, attack that, fetch, go there), like the Skyrim dog
  demo. Builds on multiplayer's coop (agent/mp), FrikBot, the navmesh and the stealth/hunt AI.
- **HDR display output for flat play** (2026-11-15): the scene is already float (RGBA16F with `vr_tonemap`) and
  tone-mapped to SDR (vr_tonemap.hpp, vr_flatlook.cpp); missing is an HDR10/scRGB window. Windows + OpenGL has no
  standard HDR swapchain: present through a DXGI flip-model swapchain via WGL_NV_DX_interop2, or the Vulkan path
  (VK_EXT_swapchain_colorspace). Needs: a peak-brightness/paper-white setting, HUD and menus at paper white, SDR
  fallback, an HDR monitor to test. Gain is mostly highlights (fire, lava, muzzle flashes, bloom, sky); VR stays SDR. M.
- **Renderer ideas from Hexenwail** (2026-11-15 research; github.com/hexenwail/hexenwail, a Hexen II engine on
  Ironwail's renderer approach; clone in kit `scratch/hexenwail_cmp/hw`):
  - Bicubic lightmap filtering (`r_lightmap_bicubic` in their world shader, plus their lightmap gutter fix #113):
    smoother lightmap shadows up close in VR; a few texture fetches per world pixel. S-M.
  - Pre-compressed DDS/KTX replacement textures (their img_dds.c: BC1-7, KTX 1.1), uploaded as is: less VRAM and
    faster loads with HD packs. Desktop only (Quest needs ASTC/ETC2). M.
  - Hi-Z occlusion culling (`gl_hiz_cull`, gl_worldcull.c: previous frame's depth pyramid in the cull compute
    shader; 44-58% of surfaces culled on demo1): only if a capture shows world draws as the cost; one-frame holes on
    head turns/doors and per-eye pyramids make it risky in VR. L.
  - Their web/PWA build (web/, docs/WEBGL_RENDERER.md, docs/PWA.md): reference for the Emscripten/WebGL item.
  - Small: MAX_ENT_LEAFS 32 -> 64 (entity popping on big maps); V_RenderView returning when not connected (their
    headless map-change crash, f67ccf0); CI that compiles every shader with glslang.

## 11. Performance and parked

- **Open from 2026-11-28 (blcheck):**
  - **Mixed ammo loads in launchers** (his words 2026-11-28, fb1127n item 18; researched by ammomags, archive/ROUND26.md "ammomags"):
    blocked for now (his decision): with immersive reloading a launcher's tube takes the other kind only once empty
    (vr_reload.qc `VR_Reload_GunTakesAid`). What mixed rockets/grenades in one tube would need (about 1-2 days, not small):
    - **Bookkeeping:** today a gun has one clip count (`.wi_clip` on its weapon record) and one kind (its
      `QVR_WPNFLAG_USE_SECONDARY_AMMO`). Mixed needs each round's kind in tube order: a bitmask on the record (the
      launchers hold 4-5: `.wi_clipkinds`, bit i the i-th round from the muzzle), pushed at `VR_Reload_LoadInto`, popped
      per shot. Saves come free (records are entities: a new field is saved), old saves read 0 (all basic).
    - **Firing order:** loaded at the muzzle, the last in is the first out (LIFO). `W_AttackImpl_Fire` would pick
      `W_FireRocket`/`W_FireMultiRocket` (`W_FireGrenade`/`W_FireMultiGrenade`) by the top bit instead of the flag, the
      flag then following the next round (its model and `currentammo` with it: the HUD's tile, the ammo screen's kind).
    - **Every path that refunds or moves rounds by kind:** `VRTryUnloadWeapon`, the holster/level-end refunds, the
      launcher's eject, flat play's unload and procedural reload (`vr_flatreload.qc`), the gun lying as a prop
      (`VR_Reload_IntoProp`), `VR_FlatReload_CycleIn`: each would refund per kind from the mask, not the clip as one kind.
    - **HUD and look:** the ammo screen and the wrist gadget show one count; mixed wants "2 + 1" or the next round's kind;
      the gun's model flips per shot (v_rock2/v_multi2: see "One model per gun", section 8, which would make that a part
      swap). MP: the gun look's flags carry the next kind; a mask byte in `VrGunLook` only if remotes draw the rounds.
    - **Flat play's N:** would choose what the next procedural reload pushes; the tube need not be emptied.
    - **Tests:** load 2 rockets + 1 multi, fire 3 (multi first), unload/eject/holster refunds per kind, save/load mid-tube.
  - **`vr_menu_pad_test` hangs on agent/split** (seen by the splitscreen work): fix before agent/split merges, if not fixed by then.
  - **Scenes `agrunt_dual_guns` and `armour_beasts` are unused by the checklist now** (still named by a test or doc): keep, rename or retire them; check the checklist and the tests that name them first.

- **Armoured beasts' draw cost** (archive/ROUND26.md "pcperf", 2026-11-28): 16 armoured beasts cost +0.77 ms CPU and +0.34 ms
  GPU over 11-27 after the relink fix: each armour piece is its own alias entity (1960 alias draws a frame in
  `armour_beasts16`, +546 since the split plates, tail segments and shins), with shadows; broken plates' debris flying
  (`box3d before step` 0.17 ms). Next: batch a beast's pieces into one draw (one entity, the pieces as bones, as the
  leather already is), and a cheaper touch for armour debris if it needs none. The rigid fit's Jacobi (0.6 us a piece)
  could warm-start from last frame's turn.
- **bench.sh flat scenarios skip flat play** (pcperf): they set `vr_enabled 0` without `-flatscreenmode`, so the holster
  menu, flat body and flat hands' systems never run; the kit's bench.sh could pass `-ExtraArgs -flatscreenmode` for
  `flat` scenarios (`Misc/quakevr/bench/ab_trees.py` does), then old flat baselines need re-recording.
- **Timing runs while other workers build** (pcperf): `run.sh --exclusive` waits for other games, not compiles; on
  2026-11-28 builds made `core` read 15-25% slower with 100-500 ms hitches. Kit idea: exclusive also waits for an idle
  CPU (ab_trees.py's wait), or builds wait for exclusive runs.
- **Single-pass stereo as ONE render pass on the Quest (S2)** (his decision 2026-12-07, "1. Add to backlog"; review
  perf_1207/singlepass.md sections 5 and 8): port the per-eye passes (sky, water, particles, world text, translucency,
  the view entities, the in-tile grade) into the multiview pass, so a frame is one render pass on the tiler: no second
  pass loading and storing the two-layer colour and depth, and the depth transient. Why: S1 failed, the Quest's runtime
  does not foveate depth (its depth swapchain accepted the profile and read foveation bits 0), and single-pass costs
  more GPU than two-pass today (hub: two-pass 8.67 ms against single 11.9 ms). Expected -1..-2 ms GPU on the Quest
  (the load/store passes gone), more CPU off; large (STEREO.md stages 4-5); look risk: every pass checked pixel-equal
  (stereo_single_es_test), the view entities' near plane per eye. Branch origin/agent/sfovdepth holds the runtime
  depth swapchain (`vr_xr_eye_depth_swapchain`) as a reference.

- **Frame drops close to active-ragdoll enemies** (tester "Joyeuse", Discord, 2026-11-18, a lower-end PC): melee range
  against active ragdolls drops the frame rate and makes melee hard. Profile a melee fight with 2-4 active ragdolls
  up close on a mid/low GPU+CPU setting (Box3D contacts with the hands/blade, ragdoll solver iterations, gore/dents,
  hit-box traces); consider a cheaper close-range mode or a quality setting. Measured 2026-11-20 (archive/ROUND25.md,
  "ragperf"): not the drive, hit-model traces or hand contacts; Box3D contacts (~110 a driven ragdoll) and the armed
  grunts' strike sweeps (QC) grow with bodies close. Continued ("ragperf2"): hands kept in the bodies have 2-3 touching
  contacts; the contacts are a ragdoll's own parts' pairs that never touch (not filterable without changing the
  physics); the strike sweeps got an exact broad test (QC a frame 6 close: 67.5 k -> 59.6 k). Measured ("box3dup"):
  those self pairs cost the collide phase only, ~0.04 ms a frame with 2 driven ragdolls and ~0.1-0.13 ms with 6 (of a
  0.37-0.46 ms step; `vr_ragdoll_self_pairs 0` A/B). An exact skip (a Box3D change: a self pair's narrow phase skipped
  while its last distance less a motion bound stays over the speculative distance) would save at most that. Left: the
  GPU side close up, and a test on a lower-end PC to see whether the drop remains.
- **Linux Flatpak needed Steam folder access** (same tester): it worked once she granted access to
  ~/.local/share/Steam (she had first installed the Windows build there to try Proton). The manifest has
  `--filesystem=home:ro`, which should cover it: find why it didn't (a Flatpak'd Steam's path, a symlinked library,
  host vs sandbox paths) and make the launcher say exactly which override to run when it finds no Quake.
  (2026-11-27, linuxtar: the launcher now prints the `flatpak override` for each Steam library from
  libraryfolders.vdf the sandbox can't see, and the unsandboxed tarball avoids the question; the cause is not found.)

- **Performance, only when a capture makes one the top cost:** decals (PERF_DECISIONS.md 15), parallax option B and
  depth write, hit-box traces, shadows in crowded light, teleporter views, model loading in parallel, kept level copies:
  PERF_DECISIONS.md, "Open items moved from BACKLOG.md". Pickup thinks: PICKUP_THINKS.md (low priority).
- **Stealth AI limits:** STEALTH.md, "Open items moved from BACKLOG.md".
- **Dawn of the Machine's co-op and dm1** (MG3.md, decision 6): later.
- **A relay for the joins hole punching can't make** (his decision 2026-11-21: low priority, not now): a TURN-like
  fallback through the room service (or a second process beside it), used only when a room-code join's direct link
  fails (a symmetric NAT on either side and no forwarded port): both games send to the relay, which forwards a pair's
  datagrams by an allocation it hands out. Costs: a hop of latency (the server's distance from both players, ~20-80 ms
  more in Europe from the one VPS), all the pair's game traffic through the VPS (~25 KB/s down a player; 16 players
  ~400 KB/s), its own abuse limits (bytes and rooms relayed at once, an allocation per cookie-checked pair). How others
  do it: Steam Datagram Relay (Valve's relay network always between peers, the addresses hidden; free only on Steam),
  Epic Online Services' P2P (NAT punch first, Epic's relays when it fails), WebRTC's ICE (direct and server-reflexive
  candidates first, a TURN server's relayed candidate last). The port check (2026-11-21, MULTIPLAYER.md) tells a host
  first whether he needs one. Design note: Misc/rendezvous/README.md, "When the punch fails".
- **Old QuakeC notes** (archive/TECHDEBT_2026-10-09.md 10): Rogue's teamplay variants don't work in VR (item handling
  commented out). (`readytime`, one for every client, is each player's `.vr_readytime` since 2026-11-19.)

- Weapon attachments (attach1, 2026-11-26): the system and the bayonet are in; the next kinds (scopes, under-barrel grenade launcher / flamethrower, nailgun igniter, LG lenses and more) and the open points: docs/vr-port/ATTACHMENTS.md, "The system" and "Ideas"; archive/ROUND26.md "attach1".

## 12. Review of next through 7a8bd41912

See [the numbered review](REVIEW_NEXT_1212.md) for reproduction steps and recommendations. Start with the large-save join stall, local seat isolation and remote movement settings (1–5). Gameplay checks are 6–8, profiling candidates 9–12 and test gaps 13–15.

## 13. Review of next through ed5882971d

Remaining validation from [the seven follow-ups](REVIEW_NEXT_1213.md) includes remote drill visibility across two local seats, six simultaneous hands, continuous-carving frame times, a steep/drop spawn map and a hidden-bit replay.

## 14. Destruction yard follow-up

1. In repeated geomoddoors_test.sh runs the layout of scattered fragments varied. The last combined run passed 46/48. A mock VR grip missed a small loose chip and a flat walk did not push a fragment. A previous run also stopped short walking through the pile in VR. The H surface attachment, two full rocket impacts and multiplayer checks passed. Record the actual contact point, nearby pieces, player stance and motion on each step before changing grip or give-way behavior. Keep the existing grip, walk and push assertions. On Dec 16 mp_geomoddoors, A took adjacent fragment 320 while the check tracked 318. Both reruns passed. A trial excluding crowded faces still missed a grip by 0.53 cm, so target selection stays unchanged. The reach log now includes nearby surfaces, speed and player height. The fixture now also checks the destination and resets oldorigin on teleport. SV_CheckStuck had put a player back across the map, leaving the mock grip 301 units away. Two subsequent multiplayer runs passed 27/27. One local run passed 47/48, missing a two-hand grip on fragment 411. Keep the variable doorway walk and grip cases open.
2. The saved river cavity has complete water coverage. A separate light check measured a 22.6 seam near (-419, -282) against a limit of 16 on both builds. Inspect the flood light samples independently of visibility.

- Test 248, grounded aim. Investigate run-to-run variation across the 125-case sequence. AD crossbow missed timing on both sides of raghand. Launcher accuracy also missed intermittently in the sequence. Each passed its isolated five cases (vr_agrunt_test_from 50, 70 or 105 and scratch1 5). Check carry-over between cases before changing aim or thresholds.

- Flatwall section b. Aimed shotgun at a wall peaked at 0.1125 degrees off the crosshair in 170 readings, above the 0.1-degree limit. Identical on fcd7b270eb and clnote14. Check the tilted pose and measurement precision.

## 15. Quest PCVR enemy follow-up (14 December)

- Record hand anchors, grip slip and balance during the slight-motion hold in raggrab_test.py still. At seed 7 the knight slipped before its shove on both builds. With held fire disabled the grunt and enforcer shove correctly. With shots enabled the enforcer can fall after firing now that it no longer intercepts its own projectile. Compare the same motion with and without hit reactions before adjusting balance.
- Alongside test 248 above, repeat vr_agrunt_test 264 with the moving crossbow knight. The nine-case batch missed this target on both 637f5cd043 and pcgrab14. Check variability before changing the test or behavior.

## 16. Vegetation checks after flatlite14

- Compare server fire contact with visible grass density, web spacing and previously cut growth on a mixed-settings server. The server samples nearby placement independently of the host camera. It has no history of client-only cuts.
- The e1m3 grass cut test fails on 83f3ff73a8 and flatlite14 alike. Investigate the 16/16 shot-path cells, zero screen samples and step 16 timeout together before changing the assertions.


- **Avatar test discrepancies** (2026-12-15). mp_bodysync stomp peak difference 6.4–7.4 units vs 6 allowed, 6.4 reproduced on an exact 2d847e38f1 rebuild. One wall jump 6.9. The seat 2 crouched-aim test with impulse 154 passes the two naturalness checks but misses both upright comparisons. Identical log on batch23. Investigate timing and stance independently.

- **Seat sync rope** (2026-12-15). The second seat follows the climb but its largest frame step differs by 0.72 units. Identical logs before and after the sync test split. Inspect the first sample and the remote pose interpolation.

- **Armed mantle pose checks** (2026-12-15). Single and dual armed lip 64 hand contacts pass but the separate joint angle assertions fail identically on the pre-ragdoll split binary and current build. Check the elbow and wrist poses before changing limits. Under concurrent test load the first jump can time out. Isolated slide suite passed 33/33.

- The listen bot disarm overlay still has an intermittent offset in mp_debugviz_listen. Keep the existing limits.

- Regression fixtures (2026-12-15). Investigate drill_test.sh rack offsets and press setup. 23 failures match 1d7745b45b, including 73 missed VR presses, 71 on save and 57 on flat. The armjitter_run tip limits also fail on ddc1aa9832 (4/7). Keep existing thresholds pending investigation.


## Architecture review follow-up, 15 December 2026

See [the findings and evidence](ARCHITECTURE_REVIEW.md).

- [Architecture review 3](ARCHITECTURE_REVIEW_3.md). Keep both directions of the object boundary at zero. Reduce dual-use headers and legacy state as modules change. Test local and remote behavior separately. The scanner cannot prove replication or catch every macro and field addition. Remote views still approximate exact Box3D prop mass and lack precise creature HP for cosmetic drips. Remote ladders use tubes without the brush cut silhouette. Setup boards use initial map positions. Revisit these if visible in play.
- Add a deterministic held-worker teardown test alongside world_switch_test.sh.
- Multiple local seats joining a remote server need explicit identity and transport support. Today seat_join requires a local host. Review secondary wound wash/reopening replay and accurate remote head submersion separately.
- Investigate reliable geometry traffic alongside snapshot budgeting. In mp_armed at rate 12000, total traffic measured 24341 B/s including 11942 reliable. Disabling geometry for comparison gave 12345 B/s including 134 reliable and passed 19/19. Preserve collision ordering and late joins.
- Retain the existing limits for mp_loss (12384 vs 12288 B/s) and mp_bodysync. After aligning avatar histories, one of four dedicated repeats still had a 5.3 unit initial stance offset and 6.3 vs 6.0 units on the kick. Stomps and wall jumps passed all four. Investigate initial placement across interpolated teleports.

- Classic helmet mask, 16 December 2026. With vr_body_ranger_head 1 and vr_body_ranger_head_model 0 on vrtesthall, vr_body_skin_mask_check fails the metal tint check before and after the model split. Inspect the classic skin mask before changing the test. The default detailed head passes.
- Grunt mesh asset validation, 15 December 2026. On e1m1 after 30 frames, vr_rig2_check reports 22 passes and 13 failures for progs/vrgrunt.mdl. Same six single joints, six pairs and random poses on the pre-migration Windows release-check-tests binary and the shared pose code. Inspect the offending vertices with the detailed sweep before changing model weights. The live motion test passed for both soldiers over 60 frames.
- Flatscreen kick regressions to investigate on vrtesthall with god and notarget enabled. The jump easing check measures 5.05 units against 4.0, and the disarm fixture times out waiting for the moving pose on kick 6 or 7. Both reproduced on fcc959a4ad (5.05 and kick 6, stage 2, motion 4.126 per frame). Keep thresholds unchanged.

- **Kick fixture stability (2026-12-16)**. At 72 fixed Hz in vrtesthall with god and notarget, release-check-tests on both sides of the kick marker split gives jump 19/2 (hip-relative pose during recovery) and tilt 6/7 (first downed grunt never ready). Disarm varies with spawn and pose on both builds, including a moving-gun timeout. Dev jump shows a 5.05-unit difference on landing with different retraction phases. Compare like phases and stabilize placement before judging any gameplay change. Keep the existing tolerances. The dedicated bodysync check also saw 6.9 units kick and 6.3 stomp vs 6 allowed, similar to the earlier avatar discrepancies.


- Small carve pixel regression on the vrstart bridge (2026-12-16). Final sphere, 101 of 120183 pixels outside the hole changed with the previous Windows executable and twice with the split diagnostics. The largest cluster is beside the right-hand plank gap. Disabling grass or water effects did not eliminate it. All geometric checks passed. Inspect the surface and depth buffers there before changing the test.

- Finite water, left by floodsync (2026-12-18): geomodwater_test's lipcheck has no open point under its lip (a breach whose tunnel dips is needed to test "filled under the lip"); the 0.5 ms main thread check fails on big pools (`apply`); online, a Toolgun brush holds a flood on the host only (a remote client has no standalone runtime brushes).
