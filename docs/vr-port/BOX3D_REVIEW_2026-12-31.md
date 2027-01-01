# Box3D physics: what to simplify, what to speed up

31 December 2026, `next` at 0b07866a3c. The files named here are unchanged at 7b74fd3ee5.

**How it was done.** 53 agents worked on this: some read the code and wrote findings, others tried to refute each one. Of
282 findings one fell and 118 needed a correction. They read nearly all of the 140,000 lines of physics, ragdoll, hand and weapon code
that ship, and part of the tests. I built the most promising changes into one exe in a separate worktree, old way and new way side by side,
compared the server's state tick by tick and timed both. Times are from the i9-13900K with the ThinLTO build at 90 Hz. By your own figures
the Quest 3 is 3 to 6 times slower; nothing here ran on one.

Words used below: **measured** means I timed both ways in one exe. **Same state** means the server's state trace was equal on every tick of
the test. **Estimate** means worked out from counts or samples, not timed. **By reading** means nobody has seen it in a run.

[The list of all findings](../../scratch/box3d_review/all-findings.md) has the evidence, the check and the corrected change for each one. It is
in `scratch/`, so not in git.

## In short

1. **Most dead monsters never come to rest.** After an ordinary kill the body goes on being driven for as long as it exists, at 40-50 µs a
   tick each. With eight dead on e1m1, letting go of their feet takes 56% off all server physics. Four more small fixes cover the other ways
   it happens (1.1).
2. **A hand near a gun on the floor costs 3 to 4 ms a tick.** The test for whether the fist touches it tries every triangle. With the box
   tree you already keep it takes 2 to 3 µs and gives the same answers (1.2).
3. **Guns that enemies drop are cut into convex pieces during play again, since 25 October**: 5 to 50 ms each, the first time (1.3).
4. **A monster killed on the run by a rocket or a close super shotgun flies towards you.** One wrong line (1.4).
5. **The smaller changes together take another 5-19% off server physics** (table below), and the server's state stays the same except in 1.5
   and 1.7.
6. **About 5,300 lines can go without a decision from you**, and about 5,100 more if you say yes to all of section 5.

Nothing I found calls for a redesign. Most of what can go is an older way that stayed in the code after a better one came.

| 1.5 to 1.8 and the contacts row of section 3, all on | All server physics, µs a tick | Of it Box3D | Pairs faster |
|---|---|---|---|
| idle, e1m1 | 191 to 182 (-5%) | 48 to 42 (-13%) | 15 of 16 |
| 100 props at rest | 192 to 174 (-9%) | 74 to 63 (-16%) | 16 of 16 |
| 16 soldiers struggling | 964 to 852 (-12%) | 648 to 536 (-17%) | 12 of 16 |
| 8 armed soldiers staggering | 1,498 to 1,346 (-10%) | 1,157 to 1,009 (-13%) | 9 of 12 |
| ad_sepulcher, everybody asleep | 715 to 580 (-19%) | 220 to 183 (-17%) | 15 of 16 |
| ad_sepulcher, everybody awake | 3,078 to 2,804 (-9%) | 990 to 853 (-14%) | 15 of 16 |

These are means of the medians of short windows, old and new in turn within one run. The PC was in ordinary use and this review's readers
ran beside it, so the times are up to twice what a quiet machine shows. Go by the percentages.

## 1. Do these first

| | What | Gain, measured | Changes results | Size |
|---|---|---|---|---|
| 1.1 | Let the dead come to rest | 40-50 µs a tick for each body lying there | what a body does after its fall | five small fixes |
| 1.2 | Ask the box tree whether a fist touches a gun | 2.7-3.9 ms a call to 1.5-3.3 µs | no | medium |
| 1.3 | One set of convex pieces for each gun model | 5-50 ms at a gun's first drop | the pieces' scale | small |
| 1.4 | Delete one line in the death's start | bug | yes, as meant | one line |
| 1.5 | No physics for AD's boxes that wait hidden | 58 µs a tick in ad_sepulcher (15%) | hidden boxes only | two lines |
| 1.6 | Shortcuts in the gun planner | 24% of a plan | no | small |
| 1.7 | Refuse a staggering body's own pairs earlier | 84 µs a tick with 8 (8%) | yes | small |
| 1.8 | Ask props and edicts less in the entity sync | 17-30% of the sync | no | small |
| 1.9 | A simpler hull for the scattered rocks | 17 µs a tick on the firing range | how a rock lies | two lines |

### 1.1 The dead never come to rest

A body that lies still should fall asleep, and then it costs next to nothing. After an ordinary kill most don't: their death goes on driving
them, and nothing ends it.

- e1m1 at default settings, the eight nearest monsters shot: 15 s later all seven soldiers among them were still driven.
- Eighteen kinds of blow on a grunt, an enforcer, a knight and an ogre: 33 of 72 never let go.
- A limb or the head cut off by the killing blow, or up to 2 s after it, on the same four: 74 of 116.
- `active_test.sh` has been showing it: "driven 8.88 s" is simply where its trace ends. All five plain deaths and 14 of 15 wounded ones get
  there.

Each such body costs 40-50 µs a tick on this PC for as long as it exists. For the Quest I estimate 0.2-0.4 ms.

**Five causes, five small fixes.**

1. **The feet.** A dying stagger plants them (`staggerFeet`, [vr_ragactive.cpp:2331](../../Quake/vr/vr_ragactive.cpp#L2331)). When the body gives way (`staggerDies`, [vr_ragactive_death.cpp:1065](../../Quake/vr/vr_ragactive_death.cpp#L1065)) nothing lets them go: the easing in
   `procFrame` ([vr_ragactive_death.cpp:973](../../Quake/vr/vr_ragactive_death.cpp#L973)) runs only for the old stumble. Run it for a dying stagger as well, once the fall is over:
   `d.staggered && d.gaveAt >= 0.0 && s.mode == Mode::Dying && !d.crawl && t > d.length`.
2. **A limb cut off by the killing blow, or while the body staggers.** The cut copies the stagger's constant strengths ([vr_ragactive_cut.cpp:636](../../Quake/vr/vr_ragactive_cut.cpp#L636)), and the
   writhe writes them back every tick. If the stagger is a dying one, call `staggerDies` in `cutReaction` ([vr_ragactive_cut.cpp:574](../../Quake/vr/vr_ragactive_cut.cpp#L574)) before the copy, and set
   `d.giveSupport` to 0 in `startBalance` ([vr_ragactive_cut.cpp:114](../../Quake/vr/vr_ragactive_cut.cpp#L114)).
3. **The head cut off in the same moments** ([vr_ragactive_cut.cpp:598](../../Quake/vr/vr_ragactive_cut.cpp#L598)). Call `staggerDies` there as well, then set `d.giveSupport` and `s.support` to 0.
   Otherwise what held the body up while its legs gave stays on.
4. **A hand just put out to the floor.** When a cut takes over, `envStandDown` ([vr_ragactive.cpp:5478](../../Quake/vr/vr_ragactive.cpp#L5478)) forgets which arms were reaching, but leaves their reach on.
   Set the weight of those arms to 0 first.
5. **The worn pack.** A dead soldier's backpack ([vr_wornpack.cpp:234](../../Quake/game/vr_wornpack.cpp#L234)) is a box of its ragdoll, and also a fixture of its own that turns at 100
   degrees a second for good ([vr_box3d_props.cpp:986](../../Quake/vr/vr_box3d_props.cpp#L986)). You can't see it, but it knocks the dropped gun about and wakes the body. Round 23 stopped only the
   drawn spin. `kindOf` should return `Kind::None` for a pack that a body wears (`.vr_wp_state` 1 or 2).

**Measured**, all server physics a tick, from 11 s after the last death on, the same bodies before and after:

| | Before | After |
|---|---|---|
| e1m1 at default settings, eight shot: fix 1 alone | 523 µs | 232 µs (-56%) |
| the same, with everything I built | 517 µs | 201 µs (-61%) |
| firing range, 8 dead, everything | 384 µs | 125 µs (-67%) |
| firing range, 16 dead, everything | 819 µs | 148 µs (-82%) |
| firing range, 16 dead, fix 5 alone once the feet are free | 272 µs | 186 µs (-31%) |

With 1 to 4 in, none of the 72 blows and none of the 116 cuts leaves a body driven.

**Looks.** The fall itself is the same as now: I compared pictures of five monsters from 0.5 to 9 s. Only what comes after it changes. A death
knight that lay for good with its knees drawn up now stretches out after 3 s.

Fix 2 also gives back something you lost on 4 December, when the dying stagger came (2c92755889): a monster that loses a leg to the killing
blow keeps its balance on the other for 1.2 s. As shipped its hips sink by 17, 20 and 7 units in that time (grunt, knight, ogre); with the
fix by 10, 5 and 3, about what you noted when you built it. For cut bodies I looked only at numbers, so they want a clip each.

ROUND26 describes the legs giving way *during* the collapse. That is a different look from this, and wants clips of its own.

**Mind.** Section 4 deletes the old stumble. Its easing has to stay, because fix 1 lives in it. One more row in the ragdoll tests would have
caught all this: 12 s after a kill or a cut, nobody driven.

### 1.2 The grab test tries every triangle of a gun against every ball of the fist

`grabTouch` ([vr_held_server.cpp:1595](../../Quake/vr/vr_held_server.cpp#L1595)) asks "does this fist touch this thing?" every tick for each hand whose box meets a lying or flying weapon or a prop, gripping
or not. It calls `fistContact` ([vr_held_server.cpp:1469](../../Quake/vr/vr_held_server.cpp#L1469)), which measures 93 balls against every near triangle, then sums a winding number over all triangles for each
ball behind the surface. Only a yes or no is needed.

| Hand near | Now, a call | With the box tree |
|---|---|---|
| a lying shotgun, not touching | 2.7-2.9 ms (worst 16) | 1.5 µs |
| the same, touching | 3.7-3.9 ms (worst 18) | 3.1-3.3 µs |
| a lying crowbar | 0.35-0.38 ms | 1.4 µs |

That is a quarter to a third of a 90 Hz frame on the PC while a hand is near a gun on the floor.

**Change.** Bring each ball into the mesh's space and ask the box tree that `drawnMesh` already keeps (`meshNearest`, [vr_held_server.cpp:531](../../Quake/vr/vr_held_server.cpp#L531)). A ball within reach
of the surface settles it: yes. Only balls whose middle is inside the mesh's box can be sunk in; for those, do the winding sum only when the
nearest point says the ball is behind the surface. Keep `fistContact` for the debug drawing.

**Proof.** 0 different answers for 22,800 random fists on all the gun models of two maps (37 and 39), nearly half of them touching, and in
307 calls in play. Over those fists the mean call falls from about 1 ms to 10-14 µs, and calls over a millisecond from 9,765 to 11.

**Mind.** The winding's sign can be kept in `DrawnMesh`, but must be made again when the mesh is remade in place. A negative
`vr_carry_grab_bias` has to go the old way.

The same slip, smaller: `fistSurfaceGap` ([vr_view_hands.cpp:3239](../../Quake/vr/vr_view_hands.cpp#L3239)) builds its query (two matrix inversions) again for each of the 93 balls. One query before the
loop takes a call from 5 to 1.4 µs, about 2.5 calls a tick while one hand holds a gun and the other is free.

### 1.3 Dropped guns are cut into convex pieces in the middle of a fight

A gun an enemy drops needs convex pieces. They were meant to be ready: `prepareHeldGuns` ([vr_box3d_ragdoll.cpp:622](../../Quake/vr/vr_box3d_ragdoll.cpp#L622)) cuts each gun a map can give at its load, and
Setup's preparation run drops every gun once so that the files exist. Two commits of 25 October broke both:

- dd8b8ad79b reorders the triangles that the pieces' key hashes, so a dropped gun misses the file the load has just made. In memory it has a
  key of its own as well.
- 965c3a8ef4 moved the function that drops the guns (`VR_PickupTest_EnemyGuns`, [vr_pickup_test.cpp:320](../../Quake/game/vr_pickup_test.cpp#L320)) into the tests, which a release leaves out. In a release, Setup's step
  for the guns ([vr_prepare.cpp:57](../../Quake/vr/vr_prepare.cpp#L57)) sets a setting that nothing reads. *This half is by reading; I ran no release.*

**Measured**, first drop of each gun with no file yet: chainsaw 50 ms, drill 40 ms, burst rifle 15-24 ms, the grenade soldier's launcher
22 ms, knight's sword 16 ms, axe 9 ms, dagger 7 ms, nail pistol 5 ms. With the file there it is still a read of 1.1-1.4 ms (your figures).
Twelve kills in ad_sepulcher: 158 ms of cutting, over half of all the entity sync in that minute.

**Change.** Give a dropped gun the pieces of the held one: one entry a model, cut from the same triangles, with its points scaled where the
drawn box differs. That also fixes a second fault: a held gun's pieces keep the scale they were first cut at. Then add the guns that
`VR_GunPrep_Collect` ([vr_gunprep.cpp:174](../../Quake/game/vr_gunprep.cpp#L174)) doesn't list (nail pistol, dagger, the grenade soldier's launcher). In my prototype only those three were still cut in
play.

### 1.4 Bug: a monster killed on the run by a blast flies towards you

One line where a death starts ([vr_ragactive_death.cpp:851](../../Quake/vr/vr_ragactive_death.cpp#L851)): `steps = length(walked) > 1e-3 ? max(steps, 1) : steps`. A heavy blow gives 0 steps on
purpose; this line makes it 1, the time is then 0.15 s while the distance is still the whole walk, and the stagger sets every part's speed
to it. The kill's push is lost.

| Killed running at you (200 units/s): where the body is after 2 s, in units (+ is towards you) | As shipped | Line deleted |
|---|---|---|
| rocket | +61 | -155 |
| super shotgun, point-blank | +65 | -97 |
| shotgun (stumbles on, as designed) | +52 | +53 |

Standing monsters are not affected. The line came with 5ce3643de3 and went wrong with 2c92755889 (4 December). Delete it, on its own, before
other work in that function. Two rows in the ragdoll tests would have caught it: super shotgun and rocket, with `Force::walk`.

### 1.5 Arcane Dimensions' hidden boxes are live pickups

Ammo and health boxes that start hidden (`STARTOFF`) get a think and a toss every tick while they wait: 296 in ad_sepulcher, 241 in ad_tears.
One guard in `MakeItemGrabbable` ([items.cpp:1804](../../Quake/game/items.cpp#L1804)), as `VR_PickupObj_Place` has it: return when the item has no model yet.

**Measured**, ad_sepulcher asleep: server physics 399 to 341 µs a tick (-58 ± 11, 15%). By reading, it also closes a hole: an invisible
health box can heal a flatscreen player after a teleport.

### 1.6 The gun planner poses turns it can't take

*Done, 1 January 2027: ROUND30.md, "physspeed".*

`clearArm` ([vr_ragclear.cpp:598](../../Quake/vr/vr_ragclear.cpp#L598)) is 18-25% of the physics tick when armed soldiers lie and aim. Five exact shortcuts, same state over 1,448 ticks:

1. A body turn whose own cost already loses is not posed.
2. A kept pose that can't be beaten is not searched against (about 28 poses).
3. The swing and the penalty are tested right after the shoulder's limit.
4. A shot's ball skips obstacles whose sphere it clears.
5. The way round is skipped when the straight way already beats the kept one.

**Measured**: 26.7 to 20.3 µs a plan with 8 soldiers, 31.7 to 24.4 with 16 (-24%, about 0.1 ms a tick).

### 1.7 A staggering body's own parts are tested against each other and always refused

About 100 pairs a body reach `selfTouches` ([vr_box3d_contacts.cpp:205](../../Quake/vr/vr_box3d_contacts.cpp#L205)) each step and are turned down there. Refuse them where the pair is made.

**Measured** with 8 armed soldiers staggering: Box3D 1,079 to 995 µs (-84 ± 30, 8%). This one changes results. I timed a filter group on the
parts. A checker proposes one test at the top of `selfMeets` and `selfTouches` instead, which is simpler and doesn't throw the contacts away.
`vr_ragdoll_self_pairs` can go with it.

### 1.8 The entity sync asks props the same questions again

*Done, 1 January 2027, all five: ROUND30.md, "physspeed".*

Five small changes, same state over 1,288 ticks for the first four and 1,472 for the last:

- `stale` ([vr_box3d_props.cpp:462](../../Quake/vr/vr_box3d_props.cpp#L462)) asks by name whether a prop is a gun: three times a tick for guns, gibs and packs, once for Quake's own ammo boxes.
- `kindOf` ([vr_box3d_props.cpp:272](../../Quake/vr/vr_box3d_props.cpp#L272)) asks the ragdoll and corpse questions of every edict; two fields it has read already answer them.
- The prefetch block and `sv_perf_off` 32768 step the edict walk twice.
- `syncPortalCopies` ([vr_box3d_contacts.cpp:667](../../Quake/vr/vr_box3d_contacts.cpp#L667)) tests every ragdoll part against every gate, asleep or not, and does it even on maps without gates.
- Seven walks a tick over all bodies visit doors and monsters to skip them. Keep the slot bits by kind.

**Measured**: the first four take 17% off the sync in idle e1m1 (3 µs) and 30% with 100 props at rest (8 µs). The last takes 16 ± 3 µs (7%)
off ad_sepulcher asleep, 3 to 5 µs elsewhere.

### 1.9 Rocks that tremble for good

The rocks scattered on every single-player map don't always settle once something has touched them. I hopped every loose prop on four maps:
30 s later 16 of 265 rocks still trembled at 1 to 8 rad/s. Their hulls grow until they fit within 0.2 units (`fittedHull`, [vr_box3d_mesh.cpp:984](../../Quake/vr/vr_box3d_mesh.cpp#L984)) and get 24 to 36
corners. A contact takes its points from one facet, and on facets that small three points don't hold a rock still.

**Measured**: with 12 corners and no growth, 0 of 265 tremble. Set it for `progs/vr_rock*` in both places that choose the budget
([vr_box3d_props.cpp:1365](../../Quake/vr/vr_box3d_props.cpp#L1365) and `propHull`). On the firing range they keep the table's nine props awake from the map's start (about 17 µs a tick). I
didn't measure how far a corner of the drawn rock then stands out of its hull; `hullShortfall` will say.

## 2. Bugs found on the way

Besides 1.1, 1.3 and 1.4. *Run* means I reproduced it. The others are from reading the code, by two agents unless marked *once*.

**Fixed since** (ROUND30.md): the closed doors ("physfive"), the armour models and the Linux builds (other sessions), and on 1 January 2027 every
other bug of both tables, each with a test that failed before ("physbugs, 1" to "4"), but one: the Rig Studio's override tracks, which need a look
at the old keys first. 1.5's bug and 1.9 went with them.

### In play

| Bug | Where | Fix |
|---|---|---|
| **Fast ragdolls go through closed doors, gratings and pieces of blown walls** (*run*). Box3D sweeps ordinary bodies only against static ones, and here every brush entity is a moving one. Parts of a thrown body came out behind a 4-unit slab from 600 units/s, an 8-unit one from 750 and a door from 1,200. In play the fastest part goes 670 after a grenade, 840 after a rocket and 900 in a deadly fall, and 27 of id's maps have doors or walls at most 8 units thick | [vr_box3d_props.cpp:1017](../../Quake/vr/vr_box3d_props.cpp#L1017), [vr_box3d_step.cpp:595](../../Quake/vr/vr_box3d_step.cpp#L595) | Keep a brush entity's body static while it rests, as `syncPoles` ([vr_box3d_props.cpp:1421](../../Quake/vr/vr_box3d_props.cpp#L1421)) does for the climbing poles. With that nothing got through; lifts, crushers and craters worked as before, and the time stayed the same |
| **No item pickup buzzes your hand, and three of the skewer's buzzes are silent too.** The haptics go to `self`, which in those calls is the item or the gib | [items.cpp:44](../../Quake/game/items.cpp#L44), [weapons.cpp:68](../../Quake/game/weapons.cpp#L68), [vr_skewer.cpp:662](../../Quake/game/vr_skewer.cpp#L662) | Open a `SelfScope` on the player around `bi::haptic` |
| **A monster knocked down while your grappling hook is in it never gets up by itself** (soldier, enforcer, knight, dog, scrag): the hook's stagger replaces the think that would raise it | [vr_grapple.cpp:1776](../../Quake/game/vr_grapple.cpp#L1776) | Return while `.vr_knockdown` is set |
| **Standing on a crate with a hand on a ledge drains stamina as if you hung**, and at zero the hand lets go: the ground test skips props | [vr_climb.cpp:2312](../../Quake/vr/vr_climb.cpp#L2312) | Sweep with `tracePlayer` |
| **A crate's board fades away as soon as you let go of it**, if its crate broke over a minute ago | [vr_crates.cpp:1126](../../Quake/game/vr_crates.cpp#L1126) | At the head of its think, restart `vr_crate_born` while it is carried |
| **A gib pulled off a wall with a blade slides off the blade 4 to 12 s later**: its clock on the wall goes on | [vr_carry.cpp:4390](../../Quake/game/vr_carry.cpp#L4390), [vr_skewer.cpp:1238](../../Quake/game/vr_skewer.cpp#L1238) | As it goes onto the blade, clear `.vr_gib_stuck` and `.vr_gib_flingtill` and call `VR_Gore_Handover` |
| **Two bodies made in each other keep passing through each other** while one's held gun or stuck blade is in the other: those shapes count as body parts | [vr_box3d_ragdoll.cpp:307](../../Quake/vr/vr_box3d_ragdoll.cpp#L307) | Skip shapes without `catCorpse` in both category and mask |
| **Killed while knocked down, an authored body's upper arm collides with its own collar bone**, which its creation leaves off on purpose | [vr_box3d_ragdoll.cpp:3578](../../Quake/vr/vr_box3d_ragdoll.cpp#L3578) | Add the `!bone.framed` test that the creation has |
| **A hand climbing on a wooden crate always sounds of stone**, and a wooden door's edge of metal (your BACKLOG has the door) | [vr_physsound.cpp:391](../../Quake/vr/vr_physsound.cpp#L391) | Use `faceKind`; for a crate `materialOf` its model, as kicks do |
| **Cut limbs never get the skin edge fill**: their textures are called `ogre.mdl#limb3:frame0`, and the search wants `.mdl:frame`. The work for them is done and thrown away | [vr_skinedge.cpp:257](../../Quake/vr/vr_skinedge.cpp#L257) | Take everything before `:frame` |
| **A limb cut at both ends gets one cap** pulled to its middle | [vr_limbmodel.cpp:374](../../Quake/vr/vr_limbmodel.cpp#L374) | One cap for each open end |
| **A cut limb lying in water may never fall asleep** (*run*: 9 of them still awake after 30 s in e1m3's pools, 1 with the fix): only its root part is asked whether it touches anything | [vr_box3d_step.cpp:671](../../Quake/vr/vr_box3d_step.cpp#L671) | Ask all its parts |
| **A box held in both hands goes with the wrong hand** when one is pulled off it: the raw model box is asked, not the drawn one | [vr_carry2h.cpp:170](../../Quake/vr/vr_carry2h.cpp#L170) | Goes with the one drawn-box function (section 4) |
| **A fuel tank wearer's body is drawn one frame late**: the tank's place makes the frame's pose before the step publishes the new one | [vr_ragdoll.cpp:418](../../Quake/vr/vr_ragdoll.cpp#L418) | Step `drawnFrame` back when a new pose comes in the same frame |
| **Pushing yourself up out of water onto a func_wall, a crater's edge or a floating crate** takes 8 units of push in place of 3: that path doesn't know the water's level | [vr_pmove.hpp:274](../../Quake/vr/vr_pmove.hpp#L274) | Set `waterLevel` in `ClimbBody`'s constructor |
| **A hooked quad, pentagram or ring hangs in mid-air when you let go** | [vr_grapple.cpp:1364](../../Quake/game/vr_grapple.cpp#L1364) | `MOVETYPE_TOSS` when the hook lets go |
| **The drawn grapple rope goes on swinging while the game is paused**, and moves once more for each further seat | [vr_rope.cpp:492](../../Quake/vr/vr_rope.cpp#L492) | Return when no time has passed, as the hoses do |
| **A blade keeps its old shape after its weapon's settings change** | [vr_axestick.cpp:281](../../Quake/vr/vr_axestick.cpp#L281) | Clear the cache when `settingsGeneration()` or `cvar_changes` moved |
| **Hands pass through a dead shambler's outstretched claw**: its bounds are a fixed 64 units | [vr_ragdoll.cpp:1865](../../Quake/vr/vr_ragdoll.cpp#L1865) | Take the larger of 64 and the model's own |
| **With two players near, a falling body lets both through**, and too soon | [vr_box3d_ragbody.cpp:49](../../Quake/vr/vr_box3d_ragbody.cpp#L49) | Count each player's press apart |

### In releases, tools and tests

| Bug | Where | Fix |
|---|---|---|
| **The Linux builds are development builds.** Nothing sets `QVR_RELEASE` there, so the first renderer error ends the game, and the automatic safe mode after a crash is lost | [build.sh:19](../../Misc/linux/flatpak/build.sh#L19) | Set it there and in `linuxcheck.sh`; let `qvr_buildinfo.cmake` fall back to the stamp when `git log` gives nothing |
| **In a release the Ragdoll Tool's respawn, Clean Slate and the Death Studio leave living monsters standing.** They send `vr_knockdown_test 20`, which only a build with the tests has | [vr_box3d_diag_player.cpp:519](../../Quake/vr/vr_box3d_diag_player.cpp#L519) | For mode 20 call `VR_KdTrig_TestClear`, which a release has. That mends all of them |
| **Armour models are built in the middle of a fight.** The map load's step for them returns at once: it asks the debug setting `vr_agarmor`, which ships at 0 | [vr_agarmor.cpp:860](../../Quake/vr/vr_agarmor.cpp#L860) | Don't ask it. About 1-2 ms for each armoured kind on the PC (estimate) |
| **The Rig Studio's override tracks are never drawn in ordinary play**: nothing loads their files until a sequence plays | [vr_rigseq.cpp:169](../../Quake/vr/vr_rigseq.cpp#L169) | Load them at the map's start, then look at `vrgrunt`'s old `override shoot` keys again before they show |
| The Ragdoll Tool's "Two-Hand Throw (Judo)" does nothing: no such action | [vr_ragtool_catalog.cpp:151](../../Quake/vr/vr_ragtool_catalog.cpp#L151) | Delete the row |
| The profiler's "box3d write" also times `trigger_hurt` and every game callback | [vr_box3d_step.cpp:2395](../../Quake/vr/vr_box3d_step.cpp#L2395) | Move the label into the write block |
| The test-verdict check takes all `vr_box3d_*` files for one module, so `vr_ragdrive_test` passes without a verdict line (*once*) | [test_verdicts.cpp:87](../../Tools/qvr_checks/test_verdicts.cpp#L87) | Judge that family by file |
| `vr_crush_test 1` fails on `next` (*run*), and the crushers are not at fault. In its lift case the soldier now staggers off the lift before it rises: with `vr_ragdoll_active_proc_stagger 0` and `proc_steps 0` that case passes every time. Its double-door case depends on where the soldier falls | - | Set both at the test's start |

## 3. More speed

*The first three rows and the four about a map's load are done, 1 January 2027: ROUND30.md, "physspeed".*

Smaller than section 1. *Sampled* figures are a profiler's share of a busy tick, not a timed before and after. Few of these would show in the
frame time of an ordinary PC scene. They matter on the Quest and in spikes.

| What | Where | Gain (PC) | Changes results |
|---|---|---|---|
| Every monster step searches the area lists for hurting fields, which almost no map has. Ask the edict index. 40 lines go | [vr_hull.cpp:7490](../../Quake/vr/vr_hull.cpp#L7490) | 82 to 20 µs a tick in ad_sepulcher awake, 133 to 34 in ad_swampy (sampled) | no (same state) |
| The contacts of every body are read each tick for crushes and scrapes. A body that hardly moves can skip both | [vr_box3d_crush.cpp:278](../../Quake/vr/vr_box3d_crush.cpp#L278), [vr_box3d_step.cpp:1126](../../Quake/vr/vr_box3d_step.cpp#L1126) | 9-12 µs a tick for each ragdoll still awake (measured). Before 1.1 that was all the dead; after it, those just killed, staggering or down | no (same state) |
| Two overlap queries a body, for what pushes it and what it leans on, can be one | [vr_box3d_contacts.cpp:1051](../../Quake/vr/vr_box3d_contacts.cpp#L1051) | 9-20 µs a tick in an AD crowd (sampled) | no (same state) |
| Ragdoll measures made only for tests and debug lines run in play: two or three floor rays a tick for each dying body, one for each planted foot of a staggering one | [vr_ragactive_death.cpp:681](../../Quake/vr/vr_ragactive_death.cpp#L681), [vr_ragactive_death.cpp:582](../../Quake/vr/vr_ragactive_death.cpp#L582), [vr_ragactive.cpp:2504](../../Quake/vr/vr_ragactive.cpp#L2504) | 4 µs a dying body a tick (sampled) | no |
| Keep bone hulls by rig. Today one rig's are kept, so a death of another kind makes them all again | [vr_box3d_ragdoll.cpp:824](../../Quake/vr/vr_box3d_ragdoll.cpp#L824) | about 0.12 ms a death (sampled in ad_sepulcher) | no |
| `VR_Knockdown_MakeRoom` walks every edict two or three times when eight bodies lie; the list of ragdolls has the answer. 70 lines go as well | [vr_knockdown.cpp:162](../../Quake/game/vr_knockdown.cpp#L162) | about 0.12 ms a death there (sampled), an estimated 1 ms on the Quest | no |
| Hand against model: bodies near a hand are skinned each frame only to learn their box. Ask a sure box first | [vr_modelcollide.cpp:301](../../Quake/vr/vr_modelcollide.cpp#L301) | most of 33 µs a frame with a hand among 8 bodies (sampled) | no |
| The drawn grapple rope traces each line against every brush entity, and twice | [vr_rope.cpp:580](../../Quake/vr/vr_rope.cpp#L580) | 0.4-1 ms a frame on the Quest in big AD maps while a hook is out. Measure it there first | no |
| Hulls of new props: a tick waits for hulls it has just put off to the next one, and their drawn meshes are made outside the budget | [vr_box3d_props.cpp:1519](../../Quake/vr/vr_box3d_props.cpp#L1519) | spikes only: up to 3 ms once in your own log | no |
| Pre-solve is asked for every contact point on the level, and can only refuse one by a gate or a blown door; loose props ask only to be told yes | [vr_box3d_contacts.cpp:541](../../Quake/vr/vr_box3d_contacts.cpp#L541), [vr_box3d_props.cpp:119](../../Quake/vr/vr_box3d_props.cpp#L119) | 3-25 µs in a busy tick | no |
| A blade stuck in a body: the whole mesh is posed to read three vertices | [vr_hitmodel.cpp:2254](../../Quake/vr/vr_hitmodel.cpp#L2254) | 11-13 µs a tick (25-35 on the Quest) | no |
| Leg sweeps: work out the speed before everything else | [vr_legsweep.cpp:552](../../Quake/vr/vr_legsweep.cpp#L552) | 1-2 µs a tick with something in the hands, 20-40 while it is among legs | no |
| Map load: the rig files are looked for twice for every model there is. Ask only for the kinds that have a skeleton | [vr_rig2.cpp:438](../../Quake/vr/vr_rig2.cpp#L438) | 10-16 ms of a session's first load | no |
| Map load: the crates' and the rocks' planners trace for a corner first and roll the dice after; three quarters of the traces are thrown away | [vr_crates.cpp:968](../../Quake/vr/vr_crates.cpp#L968), [vr_debris.cpp:1174](../../Quake/vr/vr_debris.cpp#L1174) | 3-4 ms of a map's first load | no |
| Map load: each cut limb model uploads its own copy of the monster's textures | [vr_limbmodel.cpp:91](../../Quake/vr/vr_limbmodel.cpp#L91) | 90 ms and about 85 MB on the firing range | no |
| Map load: the whole level's mesh is built only to be cut into chunks. 65 lines go | [vr_box3d_mesh.cpp:374](../../Quake/vr/vr_box3d_mesh.cpp#L374) | 45-200 ms of the pool at a first load, 7 MB or more kept | hash |

## 4. Simpler code, no decision needed

About 5,300 lines, no change in play. The counts are from reading the code.

| What | Lines | Where |
|---|---|---|
| Segment against box, segment against segment and point against triangle, written 16, 8 and 4 times: use `vr_geom_closest.hpp`. The first, exact step | 335 | [vr_burning.cpp:259](../../Quake/game/vr_burning.cpp#L259) |
| The skewered gibs' own linked list: the edict index can keep it. One loop in place of twelve (it also saves 0.1 ms a frame with a two-handed blade in an AD map) | 320 | [vr_carry.cpp:51](../../Quake/game/vr_carry.cpp#L51) |
| About 1,000 spelled-out choices between the two hands' fields, by a script, into typed readers | 320 | - |
| Skinned model copies: one maker for the header, bones and bounds that six files build by hand | 280 | [vr_beastarmour_model.cpp:33](../../Quake/vr/vr_beastarmour_model.cpp#L33) |
| `vr_raggoals 0`, the aim drives before the planner | 270 | [vr_ragactive.cpp:4672](../../Quake/vr/vr_ragactive.cpp#L4672) |
| A bench of two retired methods, a question about a retired hull, two idle settings | 260 | [vr_held_server.cpp:1348](../../Quake/vr/vr_held_server.cpp#L1348) |
| The grapple's QuakeC leftovers: the safe part only (a rewrite of its return slots was taken back once) | 250 | [vr_grapple.cpp:1776](../../Quake/game/vr_grapple.cpp#L1776) |
| Five ladders of `if` in `vr_smallgibs.cpp` as two tables | 240 | [vr_smallgibs.cpp:811](../../Quake/game/vr_smallgibs.cpp#L811) |
| The item think gate, once 1.5 is in. With it e1m1 is 12 ± 4 µs slower, ad_swampy 18 ± 22 slower, ad_magna 49 ± 30 faster. Time ad_magna on the Quest once before you delete it | 230 | [vr_propthink.cpp:325](../../Quake/vr/vr_propthink.cpp#L325) |
| `sv_perf_off` and the old walks it keeps alive (25 tests in 19 files) | 140 | [world.c:101](../../Quake/world.c#L101) |
| The gib burst cap and its four settings (your round 26 measured no gain; it also hides a damping fault) | 130 | [vr_box3d_step.cpp:443](../../Quake/vr/vr_box3d_step.cpp#L443) |
| Guards for game code that can't exist any more: `isVrProgs`, `active()`, `wanted()`, `toss()` | 125 | [vr_progs.cpp:516](../../Quake/vr/vr_progs.cpp#L516) |
| `vr_ragstruggle.cpp`'s own copies of the active ragdolls' helpers | 120 | [vr_ragstruggle.cpp:137](../../Quake/vr/vr_ragstruggle.cpp#L137) |
| The rigid fit: written three times, its solver twice | 120 | [vr_ragdoll_rigs.cpp:721](../../Quake/vr/vr_ragdoll_rigs.cpp#L721) |
| Two builtins nobody calls, with the engine function behind them | 120 | [vr_builtins_held.inc:118](../../Quake/vr/vr_builtins_held.inc#L118) |
| The finished pre-step counters | 117 | [vr_box3d_internal.hpp:1148](../../Quake/vr/vr_box3d_internal.hpp#L1148) |
| A ragdoll's mass, middle and speed: one helper for about 23 loops | 115 | [vr_box3d_knockdown.cpp:755](../../Quake/vr/vr_box3d_knockdown.cpp#L755) |
| One drawn-box function for six copies (one of them is wrong: see section 2) | 115 | [vr_held_model.cpp:74](../../Quake/vr/vr_held_model.cpp#L74) |
| Leftovers in the enemy grab, the worn pack and the limb code | 110 | [vr_wornpack.cpp:355](../../Quake/game/vr_wornpack.cpp#L355) |
| `vr_ragdoll_active_proc_stagger 0`, the old stumble. Keep its easing for 1.1 | 100 | [vr_ragactive_death.cpp:160](../../Quake/vr/vr_ragactive_death.cpp#L160) |
| 25 smaller ones of 35 to 92 lines each, at the end of the list of all findings | 1,492 | - |

## 5. Your call

These remove something you may still want, or change how the game plays. With every yes: about 5,100 lines.

| Question | Lines | My advice |
|---|---|---|
| **Do you still want ragdoll sliders for each monster?** Of nine columns only the mass is set for anyone; the other eight are -1 for all 14 kinds. 112 settings | 850 | Keep the mass, delete the rest (the author: yes; done, ROUND30.md "physclean, 1") |
| **May five test commands go that no script runs any more?** A sixth, `vr_ragbody_soak`, waits for its night run in QUEUE.md. Then it can go too, 770 more lines | 860 | Yes |
| **May October's tools for comparing the derived with the authored rig go?** Five `vr_rig2_*` commands; one has a debug menu row | 620 | Yes |
| **May the mode in which a downed monster's gun has weight and meets the level go?** `vr_knockdown_gun_level` ships at 0, so it never runs, but BACKLOG.md:153 still wants the arm retuned for it | 600 | Yes, if you have given up on that entry |
| **The game's QuakeC-style calls into the ragdoll, limb and physics code**: 19 number codes in `tugRagdoll` alone. A large job | 570 | In slices, tug first; no speed in it |
| **May `poses_from` go**, two rigs sharing one set of studio poses? No rig has used it since you separated the only pair on 3 December | 500 | Yes (the author: yes; done, ROUND30.md "physclean, 2") |
| **Four diagnostics of closed investigations** (wall glue, gun check, look modes, draw info) | 420 | The first two yes; the last two only if the fullbright difference in ROUND22 is settled |
| **The migration of held-prop settings from older configs.** Three of its steps still serve players who come from 1.1.0. The same rule would free about 2,000 more lines of migration | 255 | Your rule of 25 December allows it. If those three steps stay, only 35 lines go |
| **May 'Physical Rope' and 'Slack Rope Hangs' leave the menu**, with the older straight rope behind them? | 135 | Yes |
| **Settled switches for players and shots against solid props, and for stuck blades** (13) | 120 | Yes, keep the shipped side |
| **The old struggle of a downed monster, `vr_knockdown_wiggle`**: does the new one do without it? | 110 | Compare clips at 0 and 1.5. Without it a dog against a wall stayed propped up for 2.7 s |
| **The Ragdoll Tool's joint group sliders** (12 gains, all 1) | 60 | Only if you don't turn them |
| **When does the planner turn a body?** It counts the gun as stuck whenever its line is over 0.5 rad off, also while the arm is still on its way, so most aims turn the body within 0.1 s | - | Look at it in play. Turning later would look calmer and cost less |
| **Sub-steps, 2 instead of 4**: 20-32% off the step in your own figures | - | A feel question; only for the Quest preset, if at all |

## 6. Looked at, not worth doing

- **Brush entities static at rest, for speed**: no gain. Do it for the bug in section 2.
- **Smaller shortcuts in the joint drive** (`bendFor`, `clampSwing`, `feltDamping`), one loop in place of four in `watchCorpses`, keeping the
  planner's floor ray: all within the noise when timed. `bendFor` in closed form still saves 30 lines.
- **Three spring blocks written three times** (the finding that fell): they share about six lines, with three different limits.
- **Gib sizes in eight steps**: 85 hulls in place of 535 in a big gibbing, but the worst tick only went from 0.80 to 0.72 ms here. Worth
  trying on the Quest, where its finder expected the spike.
- **Ragdolls made in each other, asked about every tick**: estimated at 0.17 ms, not seen when timed. Take it for its few lines only.
- **`sweepReach`'s 7 to 11 questions a hand**: estimated 10-20 µs a tick, sampled at 3.3.
- **`holdClear`'s eight questions for a held crate**: the feared spike didn't come with a crate pushed into a wall (3.8 µs a tick). One
  question does the same with less code, so it is a tidy-up.
- **Busy hands**: I timed nine more scenes (a crate in one and in both hands, a corpse's foot, a soldier's gun, a two-handed gun, a hand near
  a corpse). None costs over 0.35 ms a tick. The grab test is the only hot spot of its kind.
- Things you have already tried or decided (AVX2, threads below 300 bodies, an edict index for `find`, a debris world on the client and
  others) were left out on purpose.

## 7. In what order

1. **1.1**, its five fixes together, with one more check in the ragdoll tests. Then time again whatever you once measured over dead bodies
   lying about: those figures had this in them.
2. **1.4 alone**, with its two test rows and a clip of each, so that you can judge the feel by itself.
3. **1.2**, checked by the comparison in `vr_fistcontact_test` (my worktree has it).
4. **1.3**, then drop every gun once on e1m1, e1m2 and e2m2 and read the log for cuts in play.
5. **1.5, 1.6, 1.8, 1.9.** 1.6 and 1.8 must leave the server's state as it was.
6. **Section 2**, one commit each, the doors first.
7. **Section 4 from the top.** Take out the switches first (`sv_perf_off`, `vr_raggoals 0`, `vr_ragdoll_active_proc_stagger 0`): much of
   the rest is what they keep alive. My prototypes use spare `sv_perf_off` bits, so land them without those.
8. **1.7 and the last-digit changes of section 3** last: they change the state, so take the new hash once for all of them.

To prove a change in the game code, compare with `vr_bench_statetrace`, not `vr_bench_statehash`. The hash also moves with string numbers and
with fields you delete.

## 8. What this review did not check

- **Nothing ran on a Quest.** Its figures are yours, or multiplied from the PC's.
- **No release build and no Linux build was run.** What is said about them comes from reading the code.
- Of the project's own tests, `active_test.sh`, `dismember_test.sh`, `vr_fistcontact_test` and `vr_crush_test` ran on the prototypes. The
  melee, grab, limb and stagger tests, `vr_menu_path_check` and `vr_physics_mtbench` did not.
- 1.3's rewrite wasn't built; I only proved that sharing the held gun's pieces ends the cuts.
- The estimates in section 3 and the line counts in section 4 are from reading. Nobody built those changes.
- Doors static at rest: tried with throws, lifts, crushers and craters, not with trains.
- Read: 99.5% of the 140,000 lines that ship, 60% of the climbing ropes, 23% of the tests and diagnostics. The findings about the
  climbing ropes are in the list of all findings only.

## 9. What I left on the machine

- `F:/QVR-Work/physreview`: a worktree on branch `agent/physreview` with my prototypes, uncommitted, behind a console command. With its
  builds and traces it takes 8 GB. Nothing is on `next`. In your checkout I added only this file and `scratch/box3d_review`.
- `C:/OHWorkspace/qvr-kit/bases/physreview` (3.7 GB) and the junction `C:/OHWorkspace/qvr-agents/physreview`.
- My traces filled drive C: for about two minutes at 03:57. They are on F: now.
- Not from me, but in the way: the source checks fail on `next` as it is (seat state: `vr_box3d_knockdown.cpp`, `vr_oneusescreen.cpp:563`,
  `vr_rubble.cpp`; Ironwail markers: `gl_vidsdl.c:134` and `:1253`, `in_sdl.c:2180` and `:2187`; formatting: 9 files).
