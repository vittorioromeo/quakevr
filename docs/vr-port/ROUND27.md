# Round 27: from 2026-12-07, towards 1.2

A per-feature reference: current behaviour only. Round 26 (2026-11-24 to 12-07, about 30,000 lines) is history:
`archive/ROUND26.md`; earlier: `archive/ROUND25.md` to `archive/ROUND22.md`. Grep them; never read one whole.

Open work and bugs: BACKLOG.md.

## Adding a section

One short section per feature, appended at the end (never rewrite others' sections; the file merges as `union`):
a heading "## <what it does> (branch agent/<name>, <date>)", then what it does, settings and defaults, files, tests with their
numbers, open issues. Fold a follow-up into its feature's section instead of adding a new one. Start ROUND28.md when
this file passes about 2,000 lines.

## The server tick made cheaper: vr_svtickprof, the wall torch fire test, the rigid bodies' buried test (branch agent/svtickopt, 2026-12-07)

- `vr_svtickprof start | print [rows] [caller rows] | stop | reset` (vr_svtickprof.cpp; Debug > Profiling and Memory):
  Host_ServerFrame's time by part (engine phases, SV_Move, links, every game entry function and builtin by name), own
  and inclusive, with callers; works on the Quest. `SvProfNamedScope("name")` times any other piece.
- VR_WallTorch_FireAt reads the fire spots straight and skips those over 50 units away (`sv_perf_off 65536`: the walk).
- keepInWorld (vr_rigid.cpp) keeps a rigid body's buried() answer with all its inputs (`shapeKeyOf`, origin, angles,
  frame, world) and asks again only when one changes (`sv_perf_off 131072`: always; `vr_prop_query_verify 1` checks).
- Same results (state hashes equal off/on in ad_sepulcher, fight48, gore crowd, hip1m1). Quest 3 ad_sepulcher tick 4.04 ->
  3.45 ms, frames held at 72 Hz (fixes off: 4 of 9 windows at half rate); PC 1.25 -> 0.98 ms. Details, proposals S2-S6:
  archive/ROUND26.md "svtickopt", "svtickopt2"; qvr-kit review/perf_1207/svtickopt.md.

## Fewer GPU timer queries and less second-eye set-up a frame (branch agent/eyerepeat, 2026-12-07)

qeyeprof's proposals E6 and E7 (qvr-kit review/perf_1207/qeyeprof.md).
- **E6, what the "~200 state reads" were:** `vr_gl_get_report` (new; Debug > Profiling "GL State Reads Report": the first
  call starts counting, each next prints per frame by call site, `stop` ends it; glquake.h's `VR_GLGET_SITE` on glGet*,
  glIsEnabled, queries, flushes, fence waits) finds **no glGetIntegerv a frame** in the PC's desktop or `-glescompat`
  profile nor on the Quest: the "sync" kind's ~180-200 calls were the always-on profiler phases' GPU timestamps
  (vr_profile.cpp beginPhase/endPhase: 49 pairs a frame) and their read-backs. Now only the eyes' phases (dynamic
  resolution's input, the wrist FPS counter's GPU) are timed in every frame; the other phases in 1 frame in 8
  (`phaseGpuEvery`), and in every frame while the perf recorder (`vr_perf_record`) or vr_bench records. Their averages
  (the log's and vr_memstats' per-phase GPU columns) divide by the frames they were timed in (`PhaseSums::gpuFramesAll`).
  `r_perf_off 268435456`: every phase every frame, as before. Calls a frame 182 -> 32 (Quest and PC).
- **E7:** the second eye already took the first's transform, light point and instance data (vr_alias_eye_cache). Now
  also the finished light (`R_AliasFinishShared`: where the shader adds the dynamic lights per pixel, `vr_dlight_models
  1`, the default; not your body's flat form; not view entities, whose finish writes the bare hands' light) and the view
  entities' instance data (`VR_AliasEyeShareable`): every one but your two jointed hands (with bare forearms they take
  your body's light as last drawn, which differs between the eyes). `r_perf_off 134217728`: as before.
  `vr_alias_eye_cache_stats` now also prints what the second eye still makes and the check's finished lights that differ.
- **Same output:** `vr_alias_eye_cache 2` (each kept part made again and compared): 0 differ, instance data and
  finished light, in the hub (bracers and bare forearms), a 6-monster firing-range fight, e1m1 and ad_sepulcher (-game ad).
  A cross-run rows hash or pixel A/B is not possible (the scenes are not deterministic run to run: two runs with
  `r_perf_off 268435456` hashed differently). stereo_single_es_test 16/0 (two-pass eyes as single-pass).
- **Quest 3** (release APK, his config, posed, `vr_profile_detail 2` + `vr_profile_glcalls 1`, 3 launches with the scenes
  rotated, each variant twice a scene in a rotated order n s e e s n; per launch differences off minus on):
  E6 off: GL "sync" time +0.10 / +0.12 / +0.13 ms a frame (hub / fight48 / AD, every launch), CPU busy hub +0.17..+0.25
  (3 of 3), AD +0.32/+0.41/-0.23, fight48 noisy. E7 off: eye R CPU hub +0.07..+0.09, AD +0.08..+0.12, fight48
  +0.15..+0.46 ms (every launch); CPU busy within noise. Both kept **on** (r_perf_off 0). Logcats and parses:
  F:/QVR-Work/eyerepeat/ (run_run_r*.logcat; scratch/qer/parse.py, mkcfg.py in the tree).
- Files: glquake.h, vr_glsafe.cpp (the site count), vr_profile.cpp/.hpp, vr_main.cpp (sampled phases), r_alias.c,
  vr/iw/r_alias_caches.c, vr_render.cpp, vr_view.cpp/.hpp, vr_api_render.h, vr_lighting.cpp (E7), gl_rmain.c (the bits),
  vr_menu_debug.inc.
- Open: with `vr_dlight_models 0` (the Low preset) the second eye still finishes every light (its own dynamic light list;
  comparing the eyes' lists would let it share those too).
## bl1207: ad_sepulcher's test scene; agrunt_264's crossbow knight bisected (branch agent/bl1207, 2026-12-07)

- `quakevr/scenarios/ad_sepulcher.txt`: the svtickopt checklist line's `{test:ad_sepulcher}` had no file
  (scenario_check's SCNERR). The scene starts at the map's own start (-2560 2464 -8, facing south: the torch-lit crypt
  svtickopt measured, large and small flames ahead), god, notarget. scenario_check PASS (467 files, 0 missing tags).
- agrunt_264 (ragspring) 8/1 -> 7/2 in the baseline: alone (`sv_random_seed 1;map vrtesthall;wait30;vr_agrunt_test
  264`, deterministic, 3 runs alike) 7/2 on 920260fd76, cf82cf06e3, c8abea198a (gaitfix), 5/4 from b22f72c871
  (merge of agent/avatarikfix, 11e1569ee6: the Gemini coordinator's) on. The crossbow knight's step and moving cases
  fail on hand bob (7.9 u > 5; 17.3 u > 10), not on aim. vr_avatar_legs.cpp alone put back as on c8abea198a restores
  7/2; with `vr_body_walk 0` both builds give the same 8/1. So the player's drawn walking legs (re-tuned cadence and
  stance) change the test, most likely through `playerstepsilent` (vr_playersteps.cpp oldStepSilent: player.cpp's old
  step plays only when the legs don't, and calls random() when it does): another server random stream for the knight.
  The test is sensitive to the player's legs; not a ragspring regression. Their code not changed (brief).
## Gore crowd state hash made deterministic: late limb models land on a fixed server time (branch agent/gorehash, 2026-12-07)

- Cause: a monster kind first spawned after the map's load gets its limb models built on the job pool (vr_limbmodel.cpp
  startKind); they landed "when done" and were precached one a frame in that order. The gore crowd posts three kinds in
  one frame (vrenforcer, vrgrunt, vrknight, 12 limbs each, all done 2 frames later): under load one finished a frame
  sooner, the precache order flipped and the limbs' `modelindex` differed (the state, not what is seen). Proof: the old
  landing with the enforcer's job held back 150 ms gave 343a1996c628ae6c (statetrace_diff: tick 420, the blasts, only
  `modelindex`, 20 limb edicts) against 277ed3bb6ecedd75; the new landing with the same delay 277ed3bb6ecedd75.
- Fix (spawnFrame): each late kind lands `landDelay` = 0.25 s of server time after its job was posted, in posting order,
  waited for if not done (never sooner), so the precache frames and order are the same however fast the pool is.
  `developer 1` says each landing ("land after 19 frames (built after 2; waited 0.0 ms)").
- Tests: gore crowd 15 of 15 runs 277ed3bb6ecedd75 (= origin/next's usual hash; 12 of 12 before the fix too: sequential
  runs never flipped; the flake needed 3-4 games at once). fight48 5d8a6d61f016d16b, ad_sepulcher b88a16d4a583b3b4,
  hip1m1 698010773f7d0a06: equal old/new. limb_wear 18/0, teleporter_edges pass, precache_test all "0 wrong",
  limbs_test ran (no verdict line of its own; no errors), gibprops vrfiringrange alive 1-4: all 1s.

## Fewer draw calls for the same pixels: vr_draw_merge, vr_gl_passes by draw site (branch agent/drawcalls, 2026-12-07)

Brief E5 (kit review/perf_1207/qeyeprof.md): the Quest driver costs ~6-7 us a draw call. Counted, then two merges.

- **Instrument** (Debug > Profiling, `vr_gl_passes 1`, one frame): besides the alias batches and framebuffer binds it now
  lists every draw by innermost scope, program (name to its macros) and site (file:line; `VR_GLDrawNote`, glquake.h draw
  macros, only while tracing) with its runs and the frame's program switches; each alias batch says why it ended (`break
  model|skin|mirror|posed|prepass|form|near|full|portal|end`, r_alias.c ALIASBREAK_*). gl_shaders: `GL_ProgramName`.
- **Quest counts** (his cfg, posed, qeyeprof's scenes; F:/QVR-Work/drawcalls/run_count1.logcat): e1m1 137 draws a frame,
  hub 133-184, AD 220, fight48 316-324. e1m1: world 46 (17 texture-array sets an eye, merged already), your own body and
  gear 53 (39 batches of one instance + 14 depth pre-passes: hands, holsters, pauldrons, body; the 4 leg holsters break
  on `mirror`), wrist gadget screen 28 (2D pass, every texture change a draw), text3d 6. fight48: text3d 122 (the
  range's screens: each screen part a draw for its own motion vectors, each screen image a draw). Ambient motes/shafts
  (50+ draws an eye on PC) are off on the Quest.
- **`vr_draw_merge`** (cvar, default **3**, Debug > Profiling "Merged Draws"; 0 the old paths): bit 1, the 3D screens'
  parts (vr_text3d.cpp drawByScreen) as one draw when no own motion would be written (`gfx::ownMotionWritten`,
  `temporal::ownMotionReady`: TAA/SpaceWarp off; State::once keeps its parts); bit 2, the 2D quads grouped by texture
  where they do not overlap (Quake/vr/iw/gl_draw_group.c: a texture change closes a segment; the flush joins a segment
  to an earlier draw of its texture only past segments it does not touch; boxes touching count as overlapping).
- **Quest A/B** (x3 launches, a,b,a,b per scene, 432-frame blocks; release APK da6af983): draws a frame -12 e1m1, -17
  AD, -22 hub, -55 fight48 (324 to 270); fight48 3D CPU -0.08/-0.29/-0.17 ms, eye R -0.03 to -0.10 every launch; the 2D
  pass -0.01 to -0.05 in 11 of 12 pairs; hub, e1m1, AD busy/3D within their noise. On by default for that.
- **Same pixels**: PC -glescompat, the Quest preset, posed: vrfiringrange and vrstart mirror shots hash-equal 0 vs 1
  vs 3; flat e1m1 HUD+menu+console 2D (127 to 59 draws) equal outside the pixels two runs at 0 differ in too (lights,
  a counter). One-frame caveat: a texture rewritten in the middle of a 2D batch (the styled font rebuilt) is seen by
  that frame's earlier quads of it too.
- **Proposals (look changes, not done)**: the screens' images (fight48 ~24 an eye, own textures and params) into one
  atlas or array; the world's texture-array sets merged across sizes (padding changes wrap filtering); a model's skins
  in an array (the hub's crates and barrels break on `skin`); mirrored and unmirrored instances in one batch (culling
  off + gl_FrontFacing discard: costs LRZ); the 2D gadget pics in an atlas (16 draws left on PC, 10 textures).
- Tests: run_baseline targeted 10/10 pass (twice, off and on); mp_cosmetics 31/1 (`B seated` 2.50, the same with
  vr_draw_merge 0: not this branch's). Headset restored (APK 4c7d22cd, data, 461 saves md5-equal, lock released).

## aditemthink: the pickups' idle think skipped, exactly (branch agent/aditemthink, 2026-12-07)

svtickopt S5. forcegrabbable_item_think (items.cpp) ran every tick for every force-grabbable pickup (ad_sepulcher: 315,
of them 295 AD boxes made rigid bodies). Audit of what it does and calls (forcegrabbable_item_reposition,
VR_Carry_FloatGraceFrame, forcegrabbable_think_impl, VR_EnemyGun_DepletedSkipped, VR_Run_RefusesEnt, propthink in
vr_propthink.cpp):

| branch | does | triggered by | skipped while idle? |
|---|---|---|---|
| carry_player set | next think only | a hand carrying it | not gated (already trivial) |
| reposition (vr_forcegrabbable_return > 0: deathmatch 4 s, single player 0) | displaced > 1 unit across or before .nextthink2: return timer started; timer due or SOLID_NOT: back to .oldorigin + sound | displacement, a timer | only when off, or not displaced and past .nextthink2 (exact) |
| pickup: float stops | a floating one put back by the return: MOVETYPE_NONE, velocity/spin 0, angles = mangle, vr_rigid 0 | the return moving it this think | never fires without the return acting (above) |
| pickup: vr_rigid = 1 | knocked loose (movetype not NONE, not rigid) | VR_Carry_Loose, other code | vr_rigid 0 thinks |
| pickup: the float's spin | yaw = anglemod(100*time) + VR_Carry_FloatGraceFrame (clears a hand's grace past reach) | every tick (visible from anywhere) | **risky if skipped**: vr_rigid 0 always thinks |
| pickup: weapon sparkle | particle2 each 0.25 s | timer .vr_pickup_sparkle | due: thinks |
| propthink: far angle | fmod of an angle past 65536 | bad angles | thinks |
| propthink: in water | ammocounter 1,2,1,2..., bob (velocity z 45), FL_INWATER, solid, spin 0, VR_FindRadius_MayMove | waterlevel >= 1 and liquid | any waterlevel >= 1: thinks |
| propthink: out of water > 0.15 s | FL_INWATER, ammocounter, waterlevel cleared | .lastwatertime | already clear bit for bit: idle; else thinks (one tick) |
| propthink: just out of water | ammocounter counts down | .lastwatertime | ammocounter > 0: thinks |
| propthink: dust | **random() from the server's stream every think**, a puff 1 in 5 | vr_weapondrop_particles (1) and FL_ONGROUND/FL_INWATER | **risky if skipped** (the AI's random numbers shift): such ones always think |
| propthink: settling | throwstabilize push / angle into range | a throw (throwhit, not rigid) | unless settled (stabilize's own early return): thinks |

Verdict: skipping by hand distance (the proposal) would have been risky (the float spin and the dust's random() run
for items nowhere near a hand). Done instead: an exact idle test, each branch's condition checked false
(`forcegrabbable_item_idle` in items.cpp, `qvr::propthink::idle` in vr_propthink.cpp), and then only `.nextthink` set
as the full think ends. Nothing else is written; the hands don't matter. In ad_sepulcher 93% of the thinks are idle
(the AD rigid boxes at rest: no FL_ONGROUND, no float); in ad_crucial 2% and id's e1m4 under 1% (floating pickups spin,
lying weapons draw the dust's random()), so the gain is AD boxes' only.

- Settings: `sv_perf_off 262144`: always the full think (A/B). `vr_itemthink_verify 1`: the idle ones are made in full
  anyway and their fields' hash, the server stream's draw count (new `qvr::srvrandom::serverDraws`) and the datagram
  sizes compared; a difference prints `vr_itemthink_verify: STOP ...` and stops the skipping. `vr_itemthink_stats`.
  Debug > Profiling rows beside the tick profiler.
- Proof: verify silent: ad_sepulcher 117,705 idle thinks verified (600 frames); a build with verify forced on and
  Host_Error on a difference ran flatitems 14/0, flatfg2h 11/0, fgbusy 19/0 (+handslot 20/0), tutorial_start 8/0,
  pickup_mag 3/0, flatthrow 50/4 and ad_world (ad_crucial bags: walk over, grab, carry, holster, restore): no
  Host_Error. State hash after 432 ticks, sv_random_seed 7, on = off: ad_sepulcher 65daff03f84b4713, ad_crucial
  df8eef962e2de96f.
- PC tick (ad_sepulcher, one run, off/on interleaved x4, 144 ticks each, vr_svtickprof, no-LTO): the think's
  inclusive 0.0544 -> 0.0254 ms/tick (medians; propthink calls 240 -> 35 a tick); own total 1.259 -> 1.221 ms/tick.
- Not done: no water scene (the toolgun's AD vial didn't spawn in e1m4); every waterlevel >= 1 thinks in full, the
  out-of-water clearing is checked bit for bit. flatthrow's 4 rock failures, ad_world's `menu paths: 0 found` and
  agrunt_71 (FLAKY) are not this change's: the forced-verify build makes the full think every time.
## The grunts' pose builtins recorded; their cache measured and not built (branch agent/agposecache, 2026-12-07)

- **The regression net (step 1):** `vr_agposerec.hpp`: while on, every answer of `agpose` (vr_builtins_agpose.inc
  PF_agpose) and `disarmhull` (vr_disarmhull.cpp PF_disarmhull) is folded with its question into one FNV-1a digest and
  counted by where the pose came from (dead, knockdown, pickup, tugged, a blow, aim, run, idle; fists / melee / gun).
  Off: one load and a branch a call. `vr_agrunt_test 282` (vr_agposecache_test.cpp, vrtesthall) takes a shotgun, axe,
  rocket launcher and nailgun grunt each through idle, hunting you, pain, a tug, disarmed (fists, then the pickup),
  knocked down and killed, asks disarmhull itself each frame along a line from you (weapon path 0, hand 1, boxes
  30-32), checks the sources each class reaches and prints `agposerec 282: ... digest`: 2559 poses, 13283 volume
  answers, digest 42e8978597493f67 on two runs (one beside another game): two builds with one digest answered alike,
  frame for frame. 10/0. Not reached: knocked down and dead (agpose is not asked then: their ragdoll), tugged (a tug
  needs the hand's real grip: the field set alone is ended by the tug's own frame).
- **The cache (S4), measured first and not built:** named profiler scopes inside the two builtins (fight48, PC):
  disarmhull's 0.054 ms/tick is the hand's hull made once a frame for each grunt hand asked (Box3D quickhull 12.5 us x
  2.46 a tick, the drawn arm's points 6.2 us); the weapon's path and box queries are small. A bit-exact key (the hull's
  points against the last made for the same grunt and side) hit **0 of 600** makes: the drawn arm moves every frame.
  agpose's 0.134 ms incl (24 calls) is spread: the class branch 0.026, the tail (bob, reach, body, eases) 0.031, its
  own 0.026, the keys 0.018, the model vertices 0.013, the hold query 0.009, the send 0.005; its answer depends on the
  time (eases, bob, the blows' timers) and on the QuakeC it calls (parry, shield, meet, saw: state of their own), so an
  exact whole-answer key cannot hold across ticks either. No cache was added (no sv_perf_off bit, no verify cvar):
  one with no hits would be pure risk. Ideas left (not caches): the hand hull's points without copying the whole drawn
  body (drawnpose::armedMeshView), a cheaper hull for the hand's box test. fight48 state hash with the recorder built
  in (off): f20c84058df6b5b5, the same as without it.

## The armoured player's helmet fitted to his head (branch agent/helmfit, 2026-12-07)

His words (2026-12-07): "The helmet model for armoured players looks more like a circlet than an helmet, it would be nice
if it closely matched the player's head shape". Review page: kit `review/helmfit/index.html`.

- **Why a circlet:** helmetOf (the octagon rings) fits round the head's triangles in the body mesh. The player's drawn
  head is the ranger's head, a mesh of its own after the body's (vr_rangerhead: the placeholder head's triangles are dropped
  from the body mesh, only its vertices stay). So the player's helmet was fitted round the neck's stub: head top measured
  0.23 above the head joint, the brow row (2.93) above the crown row (0.38), a band 2-3 units high. armour.txt's player
  helmet tweak (offset 0.98 0 0.85, rotate 9.7, scale 1.005, standoff -0.15, scale_z 0.5) then sat that band on his brow.
- **Now** (vr_agarmor.cpp `helmetFitted`, the player's bodies only; grunts', enforcers' and knights' helmets still come
  from helmetOf, untouched): the head's points come from the body mesh's triangles weighing at least half on the head plus
  the head's own mesh (new `Body::headP` / `headTris`, filled by buildSkeletalBody from the model's further surfaces). Rays
  from a point inside the head (half way down it, half way front to back), 32 columns round it, 9 rows from the crown's
  pole down to the brow's height then 6 more over the ears to the jaw line (0.84 of the head's height down) at the sides and
  to the nape (0.76) at the back; the face's columns (50 degrees each side of the front) stop at the brow (0.37), so the
  face is open from the brow to the chin and the guards' front edges run down in front of the ears. Each ray reaches as far
  as the head's points within 1.3 grid steps of it (so nothing between two rays pokes through the facet), smoothed outwards
  only (4 passes), then vr_agarmor_helmet_gap (0.15) off and vr_agarmor_helmet_thick (0.45) thick; smooth normals. Rigid
  on the head bone like the head mesh, so no pose moves one through the other; still never drawn from the eyes. 1752
  triangles (the old one 232). vr_agarmor_info's "helmet fit" line now reports the head's height, the rows' heights and
  the closest gap (0.13 on the ranger head); the outside is 8.7 deep, 7.4 wide, 7.0 high round a 7.5 x 5.9 x 7.0 head.
- **Texture:** the same atlas (make_agarmor.py's HELM_U / HELM_V unchanged, nothing regenerated): the crown's first 3 rows
  use the cap disc, the walls use v 0.08 down to the brow's lit lip (0.38) then the dark ledge band (0.46) and the guards
  down to the jaw (1); u runs from the front's middle, with the guards' front edge on HELM_U[1] (its lit line), round to the
  back's middle; the lining on the lower edge and the guards' front edges.
- **Moving the head** (Appearance > Ranger Head, vr_body_head_*) builds the player's shells again (`Shell::headPlaced`,
  `headPlacing()` in shellFor), so the helmet follows the head as placed.
- **armour.txt:** the player's helmet tweak was removed (it was tuned to squash the old band; with it the new helmet came
  out half height). His other player tweaks are kept.
- Tests: vr_pp_test 1 63/0 (the helmet not drawn from the eyes, drawn with the head) and the rest of the targeted list
  (see the report); vr_agarmor_test 5 fails 23/1 on next too (a corpse's thigh/shin joints: not this). The pictures:
  `Misc/quakevr/agarmor_dump_view.py` draws `vr_agarmor_dump progs/vrbody.mdl`, which now prints the head's own mesh too
  ("agd hb" / "agd ht").
- Open: no VR mirror picture (the Armour Studio's menu panel covers the body clone in the headless run); flat third person
  and the dump's views instead.
- **helmfit2 (2026-12-07): the test proof, a thinner helmet.** His answers: the armour.txt player-helmet tweak stays
  removed; the player's helmet thinner. New tuning constant `vr_agarmor_player_helmet_thick` (0.25; Debug > Tunables
  "Your Helmet Thickness"), read only by helmetFitted (the player's); the armed humanoids keep `vr_agarmor_helmet_thick`
  0.45 (their shells' hashes unchanged, `vr_agarmor_check all` alike on next). It moves only the outside: the inside stays
  `vr_agarmor_helmet_gap` off the head. It is in the player's rebuild key (headPlacing), so `tune` remakes the helmet live.
- **vr_agarmor_check progs/vrbody.mdl** failed "the shells made" on next as on the branch: the check asked rig2::rigFor
  (the authored rigs) where the player's body has its own (playerRig); now rigOfShell. A new verdict for the player's body
  only: "the helmet round the drawn head: none of its points within 0.05 of the inside" (`Shell::helmClear`, helmetFitted's
  closest gap, 0.13). 7/0 (next 0/1). The rig sweeps have 0 poses on the player's rig (they move authored rigs' bones).
- **vr_agarmor_test 2 and 3** are picture setups (armoured grunts lined up), no verdict: run with a screenshot, branch vs
  next differ (131 and 7430 pixels) exactly as next vs next (7326: the grunts' idle frames); their shells' hashes are equal.
- Tests, branch vs next (aa85893295): vr_pp_test 1 63/0 both, 2 5/0 both, 3 5/0 both; vr_agarmor_check all 24/0 both;
  vr_armour_test 23/0 both; agarmor_5 23/1 both; agrunt 95, 206-208, 280 pass both; plates_model_test 9/0 (branch);
  vr_wornpack_test (e1m1, developer 1) 3, 4, 5, 6, 13, 23 pass both, 11 24/1, 21 22/3, 33 11/1 both, 1 25/0 vs 23/2
  (flaky); 2, 12, 22 are eyeshots (no verdict). The next failures are on BACKLOG section 1.
- Review page refreshed (kit `review/helmfit`, same angles): the dump's drawing shows a few grey specks on the thinner
  shell's back: the viewer's painter's sort (no depth buffer); the game's pictures show none.
## flatholsterleg: flat-screen hip holsters ride the thighs as posed (branch agent/flatholsterleg, 2026-12-07)

His words: crouching in flat-screen play "the hip holsters float away from the legs/thighs and do not follow the rotation
of those limbs" (wanted in VR, for reach; not in flat). Before: a hip holster was carried by the pelvis (the Follower),
moved by vr_holster_leg_follow (0.4) times the bob sliders of the thigh's swing about the still pose, plus the VR crouched
shift (vr_hip_holster_crouch_x/y 6/3) and turn (roll 40): crouched (the trunk tipped 40-50 deg, the thighs folded about 120
deg) the guns hung straight down beside the shins.
- **Now** (flat-screen play with the full body's legs; `vr_flat_holster_on_thigh`, Tunables > Flatscreen > Looks "Hip
  Holsters On Thighs", default 1, 0 = as before): the hip holster is carried rigidly about the hip joint by the thigh's turn
  from the standing thigh (`ThighMotion::fromStanding`: the posed thigh against the bind pose's thigh under the pelvis; the
  crouch's fold and the walk's/run's swing together; lying and climbing give way as `turn` does), its plate turned with it,
  so the gun keeps the standing body's offset from the thigh's surface (no clipping into the leg: rigid). By the same share
  the hips' crouched shift/turn and the bob sliders give way (Carrier::crouched, vr_view.cpp hipCrouched,
  drawnHolsterRide: the hips ride the drawn body's whole ride, as the thighs do). Hotspots and drawing use the one
  placement. The ammo pouch and chest holsters are unchanged (their bob sliders still apply).
- Standing, the flat stance's thigh is ~27 deg forward of the bind thigh (knees soft), so the standing hip gun now leans
  with it (~2.4 units off the old place). Crouched still / crouch walk / run: the guns lie along the outer thigh.
- **VR unchanged:** `body::flatHolsterOnThigh()` is 0 with a headset and the new branch is skipped (placement to the bit).
  A VR mock frame looking down at the hip holsters, standing and crouched (scratch/flatholsterleg_vr.sh): origin/next vs
  this branch differ by 344 px at most 2 levels, two runs of the same build by 380 px at most 3 (the frame's own noise).
- **Proof:** scratch/flatholsterleg_pair.png (legs camera from the side and the front; before = on_thigh 0, after = 1;
  standing, crouched, crouch walk x3, run x2), made by scratch/flatholsterleg_shots.sh + flatholsterleg_pair.py.
- **Tests:** flatholsterbob_test 22/6 (the slider walks now with on_thigh 0; +4 checks: on the thigh at bob 0 0 the hips
  ride the stride, the pouch still); the 6 failures (pouch/chest cam ranges) are origin/next's too (18/6 there).
  holstersetup 12/1, pouchbody 12/1, flattpbody 32/1: the same failures on origin/next. flatholster_test 76/0,
  gearanchor 2/0 (engine 9/0), tunables_test 39/0 20/0 3/0 15/0, prone_test 32/0, run_baseline targeted (dead_gear 9/0,
  reload 116/0, selfchecks 8/0, agrunt 226-229/235/276 pass).
- **Open:** with on_thigh 1 the Holster Bob sliders no longer touch the hips (only the pouch); 0.5 is a halfway look.
- Files: Quake/vr/vr_avatar.hpp/.cpp (ThighMotion::fromStanding), vr_body.cpp/.hpp (onTheThigh, flatHolsterOnThigh,
  Carrier::crouched, drawnHolsterRide), vr_view.cpp, vr_tunables.inc/_rows.inc, Misc/quakevr/flatholsterbob_test.sh.

## soundpass2: his redos of the first sound pass: flashlight button, clamp attach, magazine insert, deeper steps (branch agent/soundpass2, 2026-12-07)

His choices on qvr-kit review/soundpass (the "new" ones untouched). Before/after with the variants, levels and Export:
qvr-kit review/soundpass2/index.html (made by scratch/sp2_review.py in the worktree).
- **flashlight_on/off:** a recorded push-button, cut by make_foley_sounds.py (no longer make_flashlight.py; its genguard entries
  dropped, `click()` stays for gadget/revspin/worldui): Kenney *Interface Sounds* `switch_002` (CC0, the pack already in the
  kit beside make_disarm_sounds.py's sting), press and release 0.108 s apart, the on a semitone up, the off a semitone down,
  at the old files' A-weighted levels (-20.0 / -18.3). The page has `switch_001` (brighter, ~4.4 kHz) as "alt".
- **flashlight_attach:** flashlight_detach.wav backwards, from where its tail is 50 dB down to its latch's onset (ending on
  the latch), the long fade first; at the old attach's level (-21.5 dB A). 0.28 s. Made from the shipped detach file
  (`attach_from_detach()`), so a rerun of the detach's cut remakes it.
- **reload_mag_in:** the Freesound 171209 cut with the old synthesised insert's body under it (`synth_mag_in()`, the old
  make_sounds.py function restored there, byte-identical to the old file): its slide left out, from its catch on, low-passed
  at 1.8 kHz (two poles), lined up on the recording's catch and as loud as its peak (BLEND_BODY 1.0). Loudest 100 ms
  A-weighted: recording -18.6, new -14.2, old synth -10.0 dB; its peak still at 0.056 s (make_nailpistol_sounds.py's rack
  timing). The recording's cut is kept at Misc/quakevr/foley/reload_mag_in_recorded.wav (the shipped file's bytes; the
  CUTS row now writes there), so the blend reruns without the Freesound source. Page: "lighter" (BLEND_BODY 0.6, -15.9).
- **squish_s1..4, step_bare1..5, step_metal1..5:** 2.5 semitones down in all (1.5 more; `make_sounds.DEEPER_SEMITONES`,
  `deeper()` the factor for `lowered()`). Page: -1 (2 in all) and -2 (3 in all).
- **Proof:** make_sounds, make_footstep_sounds, make_flashlight (+ gadget, revspin, worldui) rerun on the clean tree first
  (no change: reproducible), then after: exactly the 18 chosen wavs changed, every other output byte-identical.
  make_foley_sounds.py got `--only` (the other cuts' decoded sources are not on this machine: shell tinks, reload_empty/full,
  detach not rerun; their rows untouched). sounds_ours_check 313 wavs, 0 problems; in game (-Sound, volume 0, e1m1, `play`
  each): 0 load errors, a bogus name reported. SOUNDS_OURS.md and CREDITS.md rows updated.
- **Open:** picked by measurement, not by ear: his picks on the page (alt button, lighter magazine, -1/-2) are each a one-line
  change (CUTS take, BLEND_BODY, DEEPER_SEMITONES).
## fishogre: AD's fishing ogre sits on its ledge again, not in the air in front of it (branch agent/fishogre, 2026-12-07)

- **The report:** the fishing ogre in AD floated in the air off its rock, by the water (ad_swampy has three; ad_akalakha
  one; ad_sepulcher two trigger-spawned, plus ghosts).
- **The cause: ours, not AD's, and not the hitbox changes.** AD places it half in the map on purpose:
  `ad_ogre_fishsetup` moves the (MOVETYPE_STEP, SOLID_SLIDEBOX) body 36 units forward and 24 down from where it dropped,
  so the sitting model's seat lands on the edge of its ledge; its box is then in the rock and it never moves (Quake's
  physics leaves a still, on-ground step monster where it is). Unstick Monsters (`vr_unstick_monsters 1`, 2026-10-09,
  cb8a342885) saw a live walking body inside the map, still for a second, and moved it to the nearest free spot: ad_swampy's
  first ogre from 272 36 480 to 272 51.7 494.6 (out over the water, in the air: the report), its third from -1128 -765 472
  to -1128 -743 184 (pushed off its dock, fallen to the bottom). With `vr_unstick_monsters 0` they sat where AD's code puts
  them (edict dumps: origin = pos1 + forward 36, down 24), so the rest of the path (AD's droptofloor and walkmove(0,0)
  lift, the hulls) matches AD's.
- **The fix:** `qvr::ad::sitsInTheMap` (vr_ad.cpp: the model is `progs/mon_ogrefish.mdl`, i.e. still in its sitting
  pose) and VR_UnstickMonster skips such a body (// AD support). Once woken, AD gives it mon_ogre.mdl and puts it back at
  its drop spot, and unstick watches it again like any monster.
- **Proof:** ad_swampy, fullbright eyeshots of ogre 1 (side, front) and ogre 3 (side, front), before | after:
  `scratch/fishogre_before_after.png` (not committed). After: origins 272 36 480 and -1128 -765 472, equal to unstick off.
- **Tests:** `vr_stuck_sink` on e1m1: a sunk grunt still freed (monsters freed 1); ad_monsters_test.sh 236 (the fishing
  ogre: spawn, limbs, corpse lines as usual; the script has no verdict line); run_baseline targeted (judo 16/0).
- Files: Quake/vr/vr_ad.hpp/.cpp, Quake/vr/vr_unstick.cpp.
- (Seen: ad_swampy's unstick moved monsters 20 times in 5 s, mostly spiders, 16 searches failing: not looked into.)

## unstickchurn: AD's ceiling spiders stay on their ceiling; Unstick Monsters backs off (branch agent/unstickchurn, 2026-12-07)

- **The report** (fishogre's aside): on ad_swampy, `vr_unstick_monsters` moved monsters 20 times in 5 s, mostly spiders,
  and 16 searches failed.
- **Measured** (developer 1 prints, `vr_stuck_info`, 5 s = 360 fixed frames after `map; wait15`): every spider event
  was a **ceiling spider** (spawnflag 4: AD's `ad_monsters` traces up from it, puts its origin on the ceiling, its box
  -24..0 hanging under it, FL_FLY, until it wakes). Quake moves a monster with the hull for its width, 56 tall whatever
  its height (hull 1), so its hull is 32 units into the ceiling: unstick saw it "inside" and moved it 32 down (hanging in
  the air under its ceiling until it woke: 18 spiders on ad_swampy, 4 swamplings on ad_sepulcher). On a sloped ceiling
  (z 937.3, 1069) no spot within 48 was free: those 4 spiders failed every 1 s for good (16 in 5 s). The other two:
  a fish 0.5 into the floor (moved 0.5) and a fish 16 units into a breakable wall (`break_pond2_7`; moved 16: a real
  misplacement, still freed). A failed search costs ~0.6 ms (two passes over 1118 spots), a found one 0.2-0.3 ms.
- **The fix** (Quake/vr/vr_unstick.cpp VR_UnstickMonster):
  - `qvr::ad::onItsCeiling` (vr_ad.cpp, // AD support): a spider, swampling or voreling with spawnflag 4 and FL_FLY
    (AD's ceiling start; its wakeup clears both and drops it) is never moved.
  - A body **not woken yet** (no enemy) whose own box (1 unit in from each face: 28 point traces along its edges and
    diagonals, once per spot) is free, only Quake's hull in the map, is where the map put it: left (counted "left where
    placed"). Awake and still stuck, it is freed as before.
  - A failed search waits twice as long each time at that spot (1 s + 1, 2, 4 ... up to 30 s; reset when it moves or
    gets out), instead of every second.
  - `vr_stuck_info` (Debug > Tests "Stuck Info") also prints the bodies left, the searches run and their total ms;
    each freed line names the edict it was in.
- **Counts, moves / failed searches in 5 s, before -> after:** ad_swampy 20/16 -> 1/0 (the fish in the breakable);
  ad_sepulcher 4/0 -> 0/0; AD's hub (start) 0/0 -> 0/0; e1m1 0/0 -> 0/0. No eyeshot: my camera spots didn't frame
  the spider (the numbers: 32 units down from the ceiling).
- **Tests:** `vr_stuck_sink` on e1m1: the sunk grunt freed after 1.0 s (24 up); sunk 200 deep: 3 failed searches in
  10 s (before: 10); ad_swampy's ogre #1188 (left asleep, hull only) sunk 24: freed. ad_monsters_test.sh 204 236
  (spiders, fishing ogre: lines as usual; no verdict line). run_baseline targeted: judo 16/0; mp_wristscore 11/0. Same after merging next.
- Files: Quake/vr/vr_unstick.cpp, Quake/vr/vr_ad.hpp/.cpp.

## Gemini review of ec905ba..3de9c6e: verified, fixes (branch agent/gemrev5, 2026-12-07)

| item | verdict | fix |
| --- | --- | --- |
| 1.1 stale terrain drop / gait bob, vr_body_mode 0 | CONFIRMED (drawBody poses nothing: vr_view_body.cpp:299,744) | terrainDropZ 0, gaitBob false under mode 1; solveLeg's hidden legs clear groundValid |
| 2.1 head hidden from studio/tool cameras (flat) | CONFIRMED (localFp, vr_avatar.cpp VR_AliasBonePosesSerial) | avatar::noteToolCamera from the ragtool, Rig/Weapon/Reload/Death Studio views; localFp off that frame |
| 2.2 rope / legFit drop mismatch | CONFIRMED (updateGait terrainShare lacked ropeHang; clamp unfitted) | gait.terrainShare times (1 - ropeHang), gait.legWorld (b.legM2w) for terrainDropZ's clamp |
| 2.3 flatHolsterOnThigh vs onTheThigh | PARTLY (anchors 0, legsMoveOff; gearOnHead not seen there) | gated on vr_body_anchors and !legsMoveOff |
| 2.4 viewmodel z smooth threshold per frame | CONFIRMED (vr_flatplay.cpp drawnOffset; default off) | 108 u/s * dt (1.5 u at 72 fps, same there) |
| 2.5 svtickprof overflow pops the parent | CONFIRMED | State::overflow: the overflowed push's pop pops nothing |
| 2.6 svtickprof fn slots alias named | CONFIRMED | PushFn: fnum outside functionSlots is lost |
| 2.7 gun contacts capped at 4 | CONFIRMED (gunLevelSeparation, refitGun) | 16, as restsOn |
| 3.1 decal ring buffers on context reset | PARTLY: tableBuffer and the other gfx buffers share it; no context-recreate path known | none |
| 3.2 svtickprof print double-counts | CONFIRMED (stopClock then the same interval again) | stopClock dropped from print |
| 3.3 BuriedMemo kept over ModelReload | CONFIRMED (only ServerWorld cleared it) | memos moved to a mem::Cache (MapChange, GameDirChange, ModelReload) |
| 3.4 terrainDrop step at -0.5 u | PARTLY: the target steps 0.06 leg, terrainDrop eases it (10-24/s) | none (a ramp changes small drops' look) |
| 3.5 first remote pellet dense bubbles | CONFIRMED, cosmetic (needs the shooter's weapon or lookahead) | none |
| 3.6 shippedTell pointer past end | CONFIRMED (vr_diskcache.cpp) | length check first |
| 3.7 testbatch.py skips a fast new log's start | CONFIRMED | qconsole.log emptied before launch (as the game's O_TRUNC), read from 0 |

- Sections 4-5 (perf/cleanup) not done.
- Tests: svtickprof smoke (200 ticks, 0 lost); agrunt 280 4/0, 281 1/0, 258 2/2; flatholsterbob 22/6; flat_feet 15/1;
  flatplay 30/1; gunshape 24/0; testbatch selftest 5/0. The failing ones fail the same on origin/next's code (same tree,
  change stashed): agrunt_258 2/2, flatholsterbob 22/6, flat_feet 15/1, flatplay 30/1.

## nextfails: the four tests failing on origin/next, bisected; no code changed (branch agent/nextfails, 2026-12-07, NOT DONE)

Each test built and run on first-parent commits of next (worktree scratch/nextfails_bisect*.sh, results in
scratch/nextfails_bisect*.txt). None is a plain regression with an obvious fix; each needs his call or a deeper worker.
- **flat_feet 15/1** (walking: seat 1's own lower foot -0.78..5.77 units, 0.5 allowed): passes up to the Pi's avatarikfix
  (11e1569ee6, 16/0), fails from **terrainik 9caf94c0c4** (per-foot ground traces, sole-to-normal tilt, pelvis drop
  solver) on a flat floor. Likely a real regression (a planted foot ~0.3 units too deep) in vr_avatar_legs.cpp; not
  fixed: the terrain IK is the Pi's live work, and where the depth comes from (the pelvis drop's extra `0.06 * leg` once
  past 0.5, the sole tilt, or a trace's ground Z) needs instrumenting.
- **flatplay 30/1** (hands locked to the view with sway/bob/lag 0: 0.84 units strafing, 0.81 turning; 0.05 allowed) and
  **flatholsterbob 22/6** (pouch and right chest holster off the eye at sliders 0 0): both pass to ef66a37314 (12-01,
  31/0, 24/0) and fail from **tpbody 31abb111a9** (trunk gait motion, the swinging free arm, armNatural). Not stale limits:
  - flatplay's lock walk is on the ground (setpos turns noclip on, the script's `noclip` turns it off, as always): with
    `vr_flat_gait_trunk 0` the drift is 0.77 strafing / 0.18 turning, so the trunk motion is most of the turn's and
    something else (the arm's reach on the swaying shoulder?) the strafe's.
  - flatholsterbob at HEAD has a second, later cause: **flatbob be4f4a66ec** (12-06, the body posed off the eye without
    Quake's view bob, by design) makes the belt bob 5.3-5.5 units against the eye; with `vr_flat_body_quake_bob 1` it is
    0.9 up and 2.95 across (the trunk sway, the hips' stride). "0 0: still on the drawn belt AND still on the screen"
    can no longer both hold: **his decision** whether at slider 0 the pouch and chest holsters ride the camera (still on
    the screen, off the belt by the bob) or stay on the unbobbed belt (the check then measured off the body's own eye).
- **agrunt 258 2/2** (gunbody: shotgun falling 1.70 > 1.5; rocket launcher falling 2.08, lying 1.83 > 1.0): fails on every
  next commit sampled since the test exists (12-02 2/2, 12-03 3/1, 12-04..12-07 2/2): the known fail of archive/ROUND26.md.
  It passed only on corpsegun's own branch (7c4e6a28d7, 4/0); corpsegun5-9's gun-mass changes not bisected.
- Tests run: the four on 15 commits; no fix, so no tests_for list.

## grassslide: a slide crushes a body-wide trail in the grass that stays down (branch agent/grassslide, 2026-12-07)

His words (2026-12-07): "Can you also make player slides crush grass?"
- **Before**: a slide already crushed what a run does (the two feet's circles: ~31 u across), springing back over
  vr_grass_recover (1.2 s) behind you, so by the slide's end most of its trail was standing again (7 of 18 lane points
  still crushed at the end of a 330 u slide on e1m3; 1 of 18 bent past 0.25 a second later).
- **Now** (vr_grass.cpp splatSlide, from updateFrameUbo's local-player block): while you slide on the ground
  (flatmove::sliding: flatscreen play's crouch slide; slide::headsetSliding: a headset's vr_slide) your body lies on the
  grass along the slide's way (its velocity; still: the view's yaw): a row of crush circles vr_grass_slide_width across
  (28 u) from 0.4 of vr_grass_slide_length (48 u) behind your feet to 0.6 ahead (legs first), pushed along the way, crush
  vr_grass_slide_crush (1), springing back over vr_grass_slide_recover (3 s) once you are past. It replaces the crouched
  body's circle while sliding (the feet's splats stay). Same bend map, no new system. Width 0: as before.
  Tunables (Debug > Tunables, Grass): Crush: Slide Width / Length / Strength / Recover.
- **vr_grass_slide_test [noslide|old]** (vr_grassslide_test.{hpp,cpp}; Debug > Grass > Grass: Slide Test): flatscreen
  play on a grassy map: from vr_grass_goto's sample, the longest grassy lane clear for the player on a 64 u grid out to
  512 u, 16 ways (e1m3: 448 u at yaw 180); run, crouch at 96 u; the bend map read 0.08 s behind you on the path's line
  and 11 u either side every frame; the lane before (none crushed) and as the slide ends (most crushed), and a second
  later (printed). `old`: vr_grass_slide_width 0 for the run (his value put back). Screenshot looking back down the trail.
- Numbers (e1m3, slid 97..426 u, 76 frames): crushed lane points before 0; at the slide's end 7/18 old -> 15/18 now; a
  second later bent past 0.25: 1/18 old -> 9/18 now. Path behind you: 1.00 on the line and both sides, old and now.
  Image: scratch/gs_before_after.png (top old, bottom now; right: Show the Bend Map, a second after the slide).
- Also: vr_playercolour.cpp includes <stdlib.h> for its test's atof (a new file moved the unity batches; it had leaned on
  a neighbour's include).
- Tests: vr_grass_slide_test 5/0 (old 4/1, noslide 1/0), vr_grass_marks_test 15/0, vr_grass_style_test 4/0,
  vr_grass_stream_test 7/0. vr_grass_test 78/6, the same 6 on origin/next c03858be2f (e1m3 twice: the blade at the feet
  bends 0.00 rad, the blade under your feet lies crushed 0.0 deg, the blast's ring bends 0.00): not from this work, not
  chased. Not run: toolgun_panel_test.sh, teleporter_edges_test.sh (tests_for's low-score names; nothing they use changed).
  Headset slide not run (the mock has no stick-pull slide test here); its path is the same splat, gated on headsetSliding.
- Open: remote players' slides crush nothing more than their feet (the client sees no slide flag for them). The trail's
  hold is one recover time for the whole band; a slide's start springs back first.
## beltgear: flat pouch and chest holsters ride the drawn belt and chest; agrunt 258 explained, not fixed (branch agent/beltgear, 2026-12-07)

His decision (2026-12-07): in flat-screen play the pouch and the chest holsters "stay attached to the belt and follow the
belt's motions". With Holster Bob 0 0 their gap to the drawn pelvis and chest bones (in those bones' own axes) now stays
as it is standing, to under 0.001 units, walking, crouch-walking and with vr_flat_bob_fwd 0. Before this it moved 0.3,
and 1.5 crouched. The sliders still add the legs' sway on top (1 1: the pouch moves 0.1-0.3 on the belt). VR is unchanged.
- `avatar::Follower` (vr_avatar.cpp): once your flat body has been posed from this same state (same head under
  flatplay::bodyRide, body yaw and head angles; stored on `Posed`), it carries the gear on the posed pelvis and chest
  frames. pose() eases the gait, lean and pitch for the next frame after posing, so solving the torso again came out one
  frame ahead of the drawn belt. Before this frame's pose it still solves (which is what the pose will draw).
- Crouched (flat only): `Follower::walkTurn` is the walk's trunk rotation (the torso solved with and without the gait and
  lean, via solveTorso's new `walkMotion`). `Carrier::crouched` turns the crouch shift by it, because the shift is given
  in the body's facing and the trunk swung under it.
- Flat's pouch nudge (vr_flat_ammo_pouch_x/y/z) goes onto the standing belt and is carried with it, instead of being
  added after in the body's facing (the hip turn had moved it 0.15 units).
- `vr_flat_holster_bob_report` prints `pouchbelt` / `chestbody` (each gap to its bone). Misc/quakevr/flatholsterbob_test.sh:
  the screen-range checks are replaced by gap-to-bone checks (0 0, 0 0 nofwd, a new crouched walk; 1 1's sway on top),
  26/0 (was 22/6).
- Noticed, not changed: `avatar::skeletonUnder` moves the limbs but not `pelvis`/`pelvisFrame`/`chestFrame`/`headFrame`,
  so callers that read those after a carry get the frame where it was posed.

agrunt 258 (Gun Collides With Owner, 2/2 on next): not the gun level. Its grunts are alive and shoved down;
vr_knockdown_gun_level 1 only affects dead ones (same 2/2), level 2 gives 3/1, level 2 plus vr_knockdown_gun_heavy 0
gives 3/1 (the rocket launcher falls 2.2-2.65 deep, limit 1.5). It is not a later regression either. Seed 1, built here:
gunbody3 c92c3737cf (the test's own last change) 3/1; corpsegun's parent e26741c3d2 2/2; corpsegun 7c4e6a28d7 4/0 (seeds 1, 2);
its first merge of next 9982457ea3 2/2. A bisect from 7c4e6a28d7 to next sampled only next-side commits and found all of
them 2/2. So the only pass came from corpsegun's first form (every ragdoll's gun heavy and welded) on its old base, and
next's changes up to 9982457ea3 undid it. Left for a gunbody worker: find which next commit between e26741c3d2 and
9982457ea3^2 does this, by cherry-picking 7c4e6a28d7 onto them. Test and defaults are unchanged. Scripts:
scratch/beltgear_258.sh, beltgear_bisect*.sh.
- Tests (merged next 2941e5cbcd): flatholsterbob 26/0; gearanchor 2/0; prone_test 32/0; mp avatarcal, body, botgear, deathbody pass; dead_gear 9/0; selfchecks 8/0; agrunt 280 4/0 and 281 1/0 on seeds 1-3; 258 2/2, 1/3, 2/2 on seeds 1-3 (as on next). holstersetup 12/1 (dragged 6 down), pouchbody 12/1 (body 0 rings) and bodytrack_solve 0/240 fail identically on origin/next built here: not this change.

## mpslide: other players' slides crush the grass too (branch agent/mpslide, 2026-12-07)

His OK (2026-12-07): remote players' slides crush grass as yours does (grassslide's open item).
- **No protocol change**: the server already sends each player's slide (mpavatar::avatarGearSliding, the avatar's gear
  byte, 2026-11-20's mpslide for the slide pose; slide::onServer: a flat-screen crouch slide or a headset's vr_slide)
  and his on-ground bit (avatarOnGround in the moves byte), both in QVR_SVC_AVATAR (old demos: no avatar, no change).
- **Client** (vr_grass.cpp updateFrameUbo, after the visible entities): every other player (1..maxclients, not this
  seat's) whose avatar slides on the ground, his entity in this update, runs splatSlide at his entity's feet (origin
  -24) along his speed between his last two updates (still: his yaw): the same band, tunables (vr_grass_slide_width /
  length / crush / recover) and recover as yours. Width 0 turns it off for everyone, as before.
- **vr_grass_trail_watch [player] [old]** (vr_grassslide_test.cpp; Debug > Grass > Grass: Watch a Player's Slide): on
  any client, the nearest (or named) other player's next slide: his path a point every 16 u while his avatar slides on
  the ground; as it ends the points crushed 0.5+ (more than half) and a second later bent 0.25+ (a quarter); prints
  both rows of crush in tenths. `old`: vr_grass_slide_width 0 meanwhile (his feet alone), his value put back.
  vr_grass_slide_test's first line now also prints the lane's start (feet).
- **mp_test.py mp_slide_grass**: e1m3, A (VR mock) at vr_grass_slide_test's lane start (619 -1206, feet z -151, west),
  flat B 48 u on; B runs west and slides; A watches it old, then now (slide stamina off on the server and B: the first
  slide's left the second 0.5 s). Numbers (three runs): as the slide ended 6-7 of
  18-19 points crushed old -> 11-13 now; a second later bent 2 old (the last points, where his feet stopped) -> 6-7 now.
  A's crush rows (now): 33344444555667789999 at the end, 11111111122222223389 a second later; old 001111222233445688999
  and 000000000000000001499.
- Why "more than half", not vr_grass_slide_test's three quarters: A sees the slide ~0.15 s longer (1.2 s against 1.05,
  the interpolation and the bit's message), and the trail's first points spring back first (0.3 crush 1.2 s on, though
  a 3 s recover; the same shape on his own slide: 15 of 18 there). Not changed here.
- Tests: mp_slide_grass 9/0, mp_slide 9/0, vr_grass_slide_test 5/0 (needs cl_alwaysrun 1: with the shipped 0 his run
  stays under vr_flat_slide_min and no slide starts, 1/4; the test does not set it). Not run: tests_for's mp picks for
  mp_test.py (it scores every case in the edited file) and mp_melee/mp_flatswim/mp_prefs/selfchecks (low-score name
  matches for vr_grassslide_test.cpp; nothing they use changed).
- Open: a headset B (mp_slide_vr's vr_slide) not run on grass (same bit, same splat). His slide crush is drawn at his
  entity's place, not his body copy's placed spot (B7's lerp: the same place within a frame or two).

## mpgame: an infected AD monster turns as it dies; the front kick follows the look up; the Lance on a coop bot (branch agent/mpgame, 2026-12-07)

- **Infection (his item 7):** AD's death (`ad_Killed`) never turned its infected monsters (only Quake VR's `Killed` did), so an
  infected AD crossbow knight (AD's own, `vr_agrunt_repl_crossbow 0`; the armed-knight replacement always turned) died whole and
  a later blow on its corpse turned it there (`VR_Corpse_Damage` -> `Killed`): a dog with the corpse's death (ragdoll,
  `vr_corpse 2`, `deadflag`) and AD's identity (damage routed to AD as the knight). Now `VR_AD_InfectedTurn` (vr_ad_monsters.cpp,
  called from `ad_Killed`) drops its weapons, forgets AD's identity (`ad_classtype`, `ad_th_die/pain`, `vr_ad_mon`) and turns it
  as it dies; `Killed` turns only a living monster (`vr_corpse 0`, `deadflag 0`), never a corpse. Other rises checked: the MG3
  hell knight's corpse rise is a living entity (not a ragdoll), the arena's infected spawns go through `Killed`.
- **Front kick height (item 8):** looking up the kick's foot line now follows the camera (`vr_flat_kick_tilt_up_share` 1, new;
  `vr_flat_kick_tilt_up` 8 -> 60) up to `vr_flat_kick_aim_max` (new, 50 units over his feet: a grunt's head); looking down as
  before (share 0.4, cap 20). Server side (`torsoAim` from `v_viewangle`), so flat and VR, every client, the same. **Client 2's
  high kick:** a client of another server had no aim (no server VM) and drew the kick at `vr_flat_kick_height` (0.8 of the leg
  over the hip, well above the torso); it now draws it by the same rule from its own box and camera (`ownAim`; with a target in
  front the server aims at the target's torso, the client at its own: a few units apart).
- **Lance on a bot (item 6): not reproduced.** Flat, coop 1, teamplay 0: the Lance's thrust hurts a bot held in front (100 -> 42),
  through `VR_PoleMelee` -> `T_Damage_VRMelee` as every melee weapon. Two paths push without damage and fit his note: teamplay
  1 with the same `steam` (`T_DamageDeal` pushes before `TeamHealthDam` refuses), or the PvP parry (coop and deathmatch: a
  bot's held weapon is a guard, `VR_Parry`), which a straight thrust at the torso meets most. Not changed: needs his teamplay
  setting or a VR repro.
- Tests: `vr_systems_test 99` lancebot (`-listen 4`, `coop 1`, `impulse 100`, `vr_ad_test 207`, flat) 1/0; `100` infectdog
  (plain kill, knocked down then killed, melee kill) base 27/0, `-game ad` 27/0 (before the fix, AD's own knight: 10/17);
  `101` kickaim 5/0 (base and AD). flat_kick_test 17/0; flat_kick_tilt_test 11/1 ("with the tilt the kick looking down hits
  the downed grunt": its looking-down path is unchanged by this branch, same numbers; not chased).
## mpsync: player state synchronized by pattern: voice, force grab, own slide, wisps (branch agent/mpsync, 2026-12-07, part done)

His items (2026-12-07, mp_local1.ps1), audited by root cause; fixed by pattern, one mechanism each. QVR_NET_VERSION 58.

| # | Site | Pattern | Visible effect | Fixed? |
|---|------|---------|----------------|--------|
| 11 | vr_voice.cpp VR_SndVoice (S_LoadSound) | A local cvar applied to every player's effect (vr_voice transformed `player/*.wav` themselves) | your voice change heard on everyone's pains; never the others' | yes: replicated calibration + per-entity sound |
| 1 | vr_fgfx.cpp queue (STAT_QVR_FG*) | Client-only state never sent (own stats only) | others' force grab drew nothing | yes: avatar record |
| 9 | vr_flatmove.cpp sliding/slidePose | Remote client guesses server state from its own input (host reads sv directly) | client 2 saw his crouch-walk as a slide | yes: server stat |
| 4 | vr_muzzlewisps.cpp (hands + loose only) | Effect run for the local player's guns only | others' guns never smoked | yes: from their shots |
| - | vr_slide.cpp ownSlide (host) | Host branch hard-coded client 1 (`server.slide[1]`) | a splitscreen seat 2+ headset slide read seat 1's | yes: `state(cl.viewentity)` |
| 10 | vr_view_hands.cpp limbHold, vr_modelcollide.cpp (ragdoll/prop drag holds) | Client drawing reads the listen server's physics (`sv.active`, box3d::ragdollHold) | client 2's hands never snap to the corpse; his copy on client 1 is what client 2 drew (open) | no (plan below) |
| - | vr_view.cpp press-back (box3d::pressOffset) | same (`sv.active`) | the hands' press-back on props host-only | no |
| 2 | vr_wounds.cpp apply | Seeds are already shared (splitfix3: FNV of the message); the initial state is not: the world point is painted on each client's own pose of the entity (lerp, frame; a player's copy vs his own body) | positions differ per client | no: needs the hit in the entity's frame at the server's pose |
| 3 | vr_hotblade.cpp otherBarrelOf -> mpavatar::weaponOwner (drawn-entity pointer lookup) | Owner lookup by this frame's drawn entity (hypothesis: the kick's redraw is not the copy's recorded entity, so no owner -> cold) | heat flicks to cold during his firing animation | no (not reproduced here) |
| 5 | nail pistol ammo screen in ADS (client 2) | not found in the time (no `sv.active` read on the ADS path; vr_view.cpp's only one is the press-back) | blank on the remote client | no |

- **Voice (11)**: Quake's voice names are his recordings always; the feminine copy is `vr/fem/<name>` (VR_SndDerived
  loads Quake's file under it, chained for vr/derived/*; VR_SndVoice transforms only those). S_StartSound calls
  VR_SndVoiceOf: a voice sound on player entity N plays his copy by mpavatar::voiceOf(N): yours (and single player's,
  the menu's) your vr_voice, another's his calibration's new 85th field "voice" (QVR_SVC_AVATARCAL, "vr_avatarcal 6").
  None received: his recordings. His pitch/formant settings are not sent (the copy uses yours).
- **Force grab (1)**: server::forceGrabState (vr_server.cpp, one helper for the stats and the avatar); the avatar's gear
  byte bit 64 (avatarGearForceGrab) then two longs at the record's end. fgfx::queueOthers draws each other player's
  beam (aimed, not for flat players) or tendril (locked, pulled) from his copy's drawn hand to the target in his player
  colour (playercolour::slotColour; his own vr_forcegrab_hue override is not sent). His target's outline is not drawn.
- **Own slide (9)**: STAT_QVR_MOVESTATE (bit 0 sliding, bit 1 airborne: slide::onServer); a remote flat client's
  slidePose/sliding read it (a demo keeps the old guess: flatmove::guessedSlide). Headset clients already used the
  prediction's slide (predict::ownSlide).
- **Wisps (4)**: muzzlewisps::otherFrame / otherSmoking: 4 pooled sources keyed by player and hand (a new shot takes a
  free one or the least smoke); gunfx othersFrame each frame drives them at the copy's drawn muzzle while his shots
  (QVR_SVC_FIRED -> otherHeats, wispDue) charge them. Gated by vr_gunfx_enemies like the others' heat.
- **vr_mp_sync_report** (vr_mpavatar.cpp): "mp_sync: seen_by E ent N voice V fg OFF MAIN slide S guess G wisps W" per
  player as this client has him, then "mp_sync: done" (Debug > Reports: Network: Player State Sync).
- **mp_test.py mp_sync** (A VR mock, flat B, dedicated): 12/0 -- voices on both clients; B hears A's jump grunt as
  `vr/fem/player/plyrjmp8.wav`, A hears B's as Quake's; A's force grab (main: locked, ent*4+2) equal in B's copy;
  B's crouch-walk: the old guess said slide in 8 of 12 reports (red), the stat 0 on B and in A's copy; B's shotgun
  smokes on B (bit 2) and in A's copy (bit 2).
- Suite (this branch): mp_version 12/0, mp_avatar 18/0, mp_avatarcal 10/0, mp_wpnsync_flat 22/0, mp_forcegrab 10/0,
  mp_cosmetics 32/0, mp_slide 9/0, mp_slide_vr 8/0, mp_predictslide 18/0, mp_voice 27/0, mp_mpsync 12/0;
  mp_holstersync 15/1 (0.085 m > 7 cm) fails the same on origin/next (built and run there). The rest of mp_* not run.
- Plan for 10 (the next pattern fix): send each player's own ragdoll/prop-drag hold (box3d::RagdollHold: num, part,
  point and turn in the part's frame) to him (stats or a snapshot record, as STAT_QVR_FOEGRAB*); limbHold reads it on a
  remote client against vr_netragdoll's drawn parts. His copy on the others follows (they draw his hands as he drew
  them). The press-back the same way.
## gunbody258: a knocked-down enemy's gun stays out of its own body again; agrunt 258 bisected (branch agent/gunbody258, 2026-12-07)

- **Bisect** (seed 1, built per commit): not a next commit. 9982457ea3 is not corpsegun's merge (it is a later branch's,
  with corpsegun already in next); corpsegun's first merge of next debaf61932 passes 4/0, as does 45092b7b4d.
  **corpsegun5 f4caa66352** fails (3/1, rocket launcher 3.72 falling); next's merge of corpsegun 2254b332df 2/2 (as now).
  Mechanism: corpsegun's fix was a heavy gun with a welded wrist on every knocked ragdoll. corpsegun5 made a living
  ragdoll's gun weightless off the level (its aims and tugs), and its "pressed into the level: own body yields" turns
  off the torso's contacts on the gun just as the body lands on it. corpsegun6 (vr_knockdown_gun_level, default 0)
  then gave living ragdolls next's weightless shape and free wrist again. Weightless, the hand's tiny mass at the end of
  the gun's lever gives way to the falling torso. And the drawn hand turning off its part remakes the shape almost every
  step (463 refits in 3 cases), so its contacts never keep their push. Check: level 2 + gun_heavy 0 with the yield off
  gives corpsegun's own numbers again (4/0, 0.19/0.02/0.53).
- **Fix** (vr_box3d_gunbody.cpp easeSelfMass, gunSelfPushed; createRagdollGuns): a living ragdoll's gun off the level
  gets its wrist welded from the start (followDrive, swept like the level's), and it weighs vr_knockdown_gun_self_weight (new
  tunable, 2) times vr_knockdown_gun_weight from its making. The weight stays while a contact with its own parts carries
  impulse, plus 0.1 s, then eases out over 0.04 s. Aims and tugs: self-contacts are refused there, so the gun is
  weightless as before (still welded). gunPressed is now only for level guns. 0: as before.
- Tried and dropped: weight only (shotgun 1.6 falling); weld only (2/2); weight 1x (rocket lying 1.25); welded at the
  first push, or unwelded when the weight eases out (rocket launcher 2-3; 264 4 fails).
- Tests: agrunt 258 4/0 on seeds 1, 2, 3 (worst: rocket launcher 0.85 falling / 0.57 lying, limits 1.5 / 1.0; shotgun
  0.26); 280 4/0, 281 1/0, 271 19/0, 21/92/248 pass; tunables_test 15/0. 238 fails 7/1 with the tunable at 0 too
  (elite3 recover: not this change).
- **Open: agrunt 264 (ragspring) 8/1**: "grunt rifle step" fails (jitter 4.1 deg, limit 2; overshoot 11.7) where next
  passes it. Next itself fails the "grunt rifle moving" and "enforcer rifle moving" cases (7/2, run with the tunable at
  0), and this change passes them. The welded wrist under an aim from the floor is the likely cause. Unwelding while
  weightless failed 258 and four 264 cases. Next: unweld only during an aim (contacts.cpp gunYields).
- **Follow-up (aim unweld, not kept):** unwelding during gunYields kept 258 at 4/0 on seeds 1-3, but 264 stayed 8/1
  (rifle step: jitter 4.7). Also unwelding and making the gun weightless for the aim's whole clip gave 6/3. 264 is
  chaotic case by case even on next (tunable 0): 7/2 on seeds 1, 2 and 3, but the failing cases change by seed
  ("grunt rifle step" fails there on seed 2). The committed version is 8/1, 6/3, 6/3 on seeds 1-3: one case
  more than next over the three seeds, and a different case each time. The diff is in scratch/gb258_aimunweld.diff.

## infectdog: an infected armed humanoid's turn reviewed; its gun falls as it turns; no infected corpse (branch agent/infectdog, 2026-12-07)

His report: an armed humanoid infected with a dog, killed, sometimes rises a dog drawn as a ragdoll that chases and bites,
can't be touched or hurt. The path read end to end: T_DamageDeal / T_Kill -> Killed (or AD's ad_Killed ->
VR_AD_InfectedTurn) -> MG3_Infected_Turn on the same entity (MG3_Infected_DropWeapon, gibs, VR_Infect_Become runs
monster_dog's spawn under vr_agr_hold, room check, th_run). The engine draws an entity as a ragdoll only while it is not
solid and dead (deadMonster) or knocked down (knockedDown), so the dog he saw was a turned body left in a death or corpse
state: mpgame's case (a corpse struck again turned by Killed, the caller keeping it a corpse).
- **Not reproduced** on current next: `vr_agrunt_test 283` (new, vr_infectdog_test.cpp): a grunt and an enforcer, armed
  (shotgun), infected with a dog by the toolgun's row, killed 13 ways x 3 rounds (the first right after the map's load):
  shot, last shots forced, pellets, knocked down then shot, melee, beheaded, explosion, gibbed, staggered, shot getting up,
  your own shotgun blast (FireBulletsImpl), your round at the head and (agent/ghostdog2) knocked down then a direct rocket -- his report's own kill; deathgun on, as played. Each dog watched every
  frame for 2.5 s: 78/78 rose alive, solid, taking damage, never a ragdoll, never down or dead; hurt by 5, killed by 200.
- **agent/ghostdog2 (his exact repro): still no ghost, and one test fix.** The report's kill -- knocked to the ground
  (an active ragdoll), a direct rocket gibs it -- is the test's kind 12; all 6 instances rose a right dog. The added kind
  shifted the test's random stream and exposed a latent failure (case 67, pellets) that was not the ghost: the dead
  grunt's dropped shotgun squeezed off its desperate last shots ("no friend hold -- it hits other monsters too") and
  killed the risen dog while it lay weak (17 hp) from the blast's remainder -- a real corpse (think dog_die2), not a
  ragdoll chasing. Last shots are now forced only in kind 1 (whose 25-hp dog absorbs them); elsewhere the watch measures
  the dog, not the deathgun.
- **Fixed, found by the test: the gun vanished** (40 of 72 turns): the turn's MG3_Infected_DropWeapon -> VR_AG_Dying
  began deathgun's hold (an ordinary death keeps its gun on the dying hand), but the body rose a dog; the weapon's think
  saw a living holder, said "not holding" and removed the gun with nothing dropped. VR_AG_DeathGunFrame now lets go at once
  when the holder is alive again (Release: the thrown weapon of every drop).
- **Hardened: no infected corpse.** Killed (and ad_Killed's own death) clears `.vr_mg3_infected` as a monster dies its
  own death (not turned), so a later blow on its body can never turn it, whatever its corpse fields say (mpgame's guard
  relied on `vr_corpse`/`deadflag`, which a Quake monster's corpse need not have).
- Found, not changed: the ragdoll room cull (VR_Knockdown_MakeRoom) T_Kills a knocked-down living monster and removes its
  body: an infected one turns, then its dog is removed with it at once.
- Tests: `vr_agrunt_test 283` 313/0 (13 kinds; alone and batched; before the deathgun fix 248/41), mpgame's `vr_systems_test
  100` 27/0 (base and `-game ad`), deathgun's `vr_agrunt_test 271` 19/0, 280 4/0, 281 1/0.
  Open: if he sees it again, `developer 1` and the console's "infect:" / "deathgun:" lines around the kill.

## A menu row's record icon: a voice note tagged with its screen and entry (branch agent/menunotes, 2026-12-08)

- At the developer menu detail (`vr_menu_level 2`; Menu Detail at the bottom of every page) each menu row, section header
  and button grows a small record dot just right of its label (`noteIconSpot`, `paintNoteIcon`, `noteIconAt` in
  `vr_menu.cpp`), the group rows (Lead, Sub) included. At the standard level there is no icon and a click is the row's own
  action.
- A click (or the VR trigger, `K_ABUTTON`) on the icon records a voice note instead
  (`qvr::voicenotes::startMenuNote`): the note's `.txt` is tagged with `menu:` (the page's title), `menu section:` (the
  header above the row, when it sits under one), `menu item:` (the row's label), `menu cvar:` (the row's cvar, when it has
  one) and `menu kind:` (`row`, `section` or `page`). While it records the menu is inert (`VR_Menu_Key` returns on every
  key) and a status line under the list names the target ("Recording note: <page> > <entry>"). Enter, a click or the
  trigger stops it (`stopMenuNote`); a note saves on its own at 3:00. Voice Notes off (`vr_notes 0`) records nothing.
- Esc-to-cancel was dropped: the menu's own Escape would fight it.
- Test: `vr_menu_note_test` (Debug > Check Menu Note; `vr_menu_note_test.inc`) 6/0: it opens the menu at the developer
  level, finds a row's icon, checks it hit-tests at developer and is inert at standard, clicks it, holds until the note has
  gathered a second (an adaptive hold, whatever the frame rate), presses Enter, and checks the note's `.txt` carries the
  screen and entry and its `.wav` is a note of real length. `vr_note_test` 9/0 after (the menu-note path shares the
  recorder).

## promote1212 (posebake): his Carve Look and unarmed melee tunables shipped

tune_promote.py on a copy of scratch/notes1212/tunables.cfg (minus vr_body_shoulderjoin_size and vr_body_gait_reach, not
asked for): 29 vr_geomod_look_* values (the brief said 30; his file has 29 - the rest stay at 1) and
vr_unarmed_tell_mul_windup 2.35, follow 1.15, recover 1.15 (strike stays 1). Slider ranges hold every value (relief max 4,
stone's is 4.0; scale min 0.25; unarmed 0.25..4). vr_agrunt_tell_mul_* in next equal ac64e9271a (0.4/0.9/0.75/0.75/0.9),
unchanged. Headers regenerated by the tool.

Test fix: meleetell_test.sh (the knight) assumed the armed multipliers default to 1; since ac64e9271a it failed 3 checks.
Both modes now set all five explicitly. unarmedtell_test (wind-up x2.35, the blow's timing) 79/0, meleetell 4/0,
geomodrender 31/0, tunables_test 15/0, melee_phase 7/7, relcheck passed. The knight check "chamber shows the direction"
failed once on a rerun (2 directions seen) and passed 7/0 the next: flaky by swing sample.

## unfocusedfps (posebake): the game window's frame rate when it isn't focused, a setting

A streamer asked for it; his go 2026-12-12. `vr_window_unfocused_rate` (archived, 0): "Window Frame Rate When Not
Focused", on Options > Display and Graphics (Desktop Screen, under Frame Rate Limit; Standard detail, both modes) and
on Recording beside Window Frame Rate.

- **0, Reduced** (default): as before. VR: 4 presents a second (`mirrorUnfocusedHz`, vr_main.cpp VR_SkipSwap; the
  constant replaces the tunable `vr_mirror_unfocused_hz`). Flat: `SDL_Delay(16)` a frame (main_sdl.c).
- **1, Same as When Focused**: VR: the focused rule (`vr_mirror_hz`). Flat: no sleep for a lost focus, only
  host_maxfps. Kept in both: the sleep while paused and while minimized (flat), the blocked sound on a flat screen, the
  menus' "not focused" warning.
- No middle choice (30 fps): on a flat screen Reduced already runs at up to about 60 fps, so 30 would be slower than it,
  and it would need a second frame limit there.
- The risk the help text names: a driver's cap on background windows (NVIDIA's Background Application Max Frame Rate)
  makes the present wait, which holds the headset's frames: then back to Reduced.
- The warning "Game window not focused" is drawn with the menus (VR_MenuDrawStatus, M_Draw): never in plain play, but a
  stream of the window shows it while a menu is open (in VR on the menu panel the mirror sees). Left as it is.
- Test: `Misc/quakevr/unfocused_rate_test.sh` (real time, vr_debug_clock). VR with vr_mirror_hz 30: focused 28.5
  presents a second, Reduced 4.0, Same 28.6, the headset's frames 3.4-3.6 ms in all. Flat at host_maxfps 250: 4.0 ms a
  frame, 19.9, 4.0. The setting written to a config and read back.
