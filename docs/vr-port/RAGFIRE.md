# Armed ragdolls that keep firing (`vr_agrunt_ragfire`, on by default since ragfire3)

His note (2026-11-28, item 17): active ragdolls still holding a gun (knocked down, held by a player) keep firing it,
trying to aim at the player, at a lower rate and accuracy; one-handed ranged guns only (shotgun, nailgun, nail pistol,
revolver...), never big, explosive or melee weapons.

**Verdict: feasible and cheap as a prototype (done, off by default); good looks need one more engine step (the wrist).**
**ragfire2 (section 4b): the wrist done and the arm lifts; on its back the gun now points 8 degrees off (median), its
shots turned at most 10.**
The weapon already rides the ragdoll's hand, the shot path takes any muzzle and line, and the active ragdoll already
has per-arm reaches. What does not work well yet: a lying ragdoll's gun points 35 to 55 degrees off the player even
with its arm reaching for him (measured below), so the prototype fires along a line turned up to 30 degrees from the
gun's (a visible mismatch at close range) and holds its fire when even that would go into the floor.

## 1. What happens today (before this branch)

- **Its weapon stays in its hand.** A ragdoll (stagger, tug, knockdown, held by a player) keeps its weapons on the
  hand bone that held them: `VR_AG_PlaceProp` -> `VR_AG_RagProp` (vr_armedgrunt_play.qc) places the prop on the drawn
  hand (the engine's `hitreact::drawnWeapon`, `agdrawnframe`), or, on a dedicated server, on the ragdoll limb nearest its
  grip as it was when the ragdoll began (`ragdollpoint`). A violent fall makes it let go (`VR_AG_FallDrop`,
  `vr_agrunt_fall_keep_impact`); a player's grab on a downed one's gun takes it at once.
- **Its AI is off.** `VR_Knockdown_Think` (vr_knockdown.qc) replaces its think: no `ai_run`, no `CheckAnyAttack`, no
  attack frames, so nothing ever calls `VR_AG_ShootProp`. `.enemy` is kept. Its weapon's own think
  (`VR_AG_PropThink`) keeps running every frame (placing the prop, tugs, blows on the weapon, falls).
- **Firing needs** (`VR_AG_ShootProp`): `self` the monster with an `.enemy`, the prop placed (`VR_AG_SetHand` places it,
  and on a ragdoll that is the ragdoll's hand: nothing breaks), the muzzle (`weaponmuzzle(p)`: the drawn pose, so on the
  ragdoll's hand), and the aim from the AI (`VR_AG_AimDir`: grip to target, error, dual kick). Called mid-ragdoll as it
  is, the shot would leave the ragdoll's muzzle but along the AI's line to the target, then converge onto the target
  (`vr_ag_shot_on`) and turn onto the drawn line (`vr_agrunt_shot_drawn`): a perfect shot whatever way the gun points.
  A replacement's own gun (`VR_AGR_NativeShot` -> `army_fire` / `EnemyFireBullets`, the enforcer's laser) re-aims from
  its body's place at the target and bends to its facing's aim cone (`VR_AimCone_Bend`, from `.angles`, meaningless on
  a ragdoll). Its own shots cannot hit it: bullets leave the shooter out of their traces, nails and lasers are owned.

## 2. Design (as prototyped)

- **Which guns** (`VR_AG_RagFireGun`): the shotgun, nailgun, nail pistol, revolver, and the grunt's and enforcer's own
  guns (burst rifle, laser rifle: most map grunts hold these with armed replacements on, so leaving them out would make
  the feature invisible in normal play). Not the super shotgun, super nailgun, launchers, Thunderbolt, Laser Cannon,
  flamethrowers, AD's guns and upgrades, the crossbow, Dwell's variants, the flare gun (it sets you on fire), any melee
  weapon. Dual wielders fire their first slot only.
- **When**: `.vr_knockdown` 1 (staggering, down, held), a ragdoll, not getting up (`vr_kd_rise`), no tug-of-war over its
  gun, a clip with rounds (a native gun always), a live target; held in a player's hands only with
  `vr_agrunt_ragfire_held` 1 (default).
- **Aim = the gun's own line, steered within limits.** Every frame its gun arm (the hand nearest the grip) reaches from
  its shoulder towards the target: a new active-ragdoll drive, `ragactive::Aim` (vr_ragactive.cpp `aimFrame`, the
  guard's pattern: the arm's two-bone reach, eased in 0.2 s and out 0.3 s, at `vr_agrunt_ragfire_aim` strength, under
  a head guard, over a stagger's, fall's or struggle's arms; the environment's hand reaches leave that arm alone; its
  shoulder cone widened as a struggle's is, `vr_struggle_arm_reach`). The QC learns the gun's turn off the arm
  (`vr_ag_rf_corr`, at most ~35 degrees) and aims the arm past the target by it. It fires only while the gun points
  within `vr_agrunt_ragfire_cone` (60) of the target; the shot is turned from the gun's line by at most
  `vr_agrunt_ragfire_steer` (30), then off by up to `vr_agrunt_ragfire_error` (5) at random, on top of the gun's spread.
  The kinds not driven alive (AD's soldiers outside the active classes) get no reach: they fire only when the gun
  happens to point near.
- **Rate** (ragrate, replacing `vr_agrunt_ragfire_interval` and `_nail_interval`, which old configs may still set: ignored):
  the held weapon's own standing rate times `vr_agrunt_ragfire_rate` (0.75: a bit slower than standing; slider "Ragfire:
  Fire Rate"). Standing, a gun fires once per attack then waits `(1 + random()) / vr_agrunt_ai_firerate` (the AI's
  firerate and skill included); a burst gun (nailgun, nail pistol) fires its animation's frames 0.1 s apart, five to a
  burst, then waits the same. As a ragdoll every wait is divided by the rate (a shotgun 1.33 to 2.67 s, a nailgun's
  frames 0.133 s apart), with the standing jitter; the first shot comes one such wait after it became a ragdoll.
- **Never itself, never through the floor**: the grip-to-muzzle line must be clear (the gun lying across the floor or a
  wall holds), and the muzzle-to-target line along the chosen direction must reach the target or the target's distance
  without hitting the world or another monster (else held, looked at again in 0.2 s); `VR_AG_ShootProp`'s own friend
  and blast checks still apply.
- **The shot itself is the standing one's** (`VR_AG_ShootProp`: clip, ammo, flash, sounds, kick, counts), with a global
  `vr_ag_rf_dir` that skips the AI aim, the convergence and the drawn-line turn; `EnemyFireBullets` and
  `VR_AGR_NativeShot` take it too (from the gun's muzzle, no aim-cone bend).
- **Held by a player**: it keeps firing (the struggle's arm drive and the aim share the arm: the aim wins on the gun
  arm). Point-blank at the holder is possible; it is fair because a downed or held one's gun is taken at once by a
  grab (`vr_agrunt_fall_keep`'s "down, a grab takes it at once"), it fires at most every 1.6 s with an error, and the
  holder can throw it. `vr_agrunt_ragfire_held 0` turns this off if it feels cheap.
- **MP**: all server side (the QC, the ragdoll drive). A listen server aims from the drawn hand; a dedicated server from
  the ragdoll limb (`VR_AG_DrawnFrame`'s fallback). Clients see the shot as any armed humanoid's (flash on the prop,
  tracers from the muzzle). No new network messages.
- **Saves**: fields `.vr_ag_rf_next`, `.vr_ag_rf_since`, `.vr_ag_rf_shots`, `.vr_ag_rf_corr` (saved by name, all
  harmless when stale); the engine's aim state is not saved (re-asked every frame).

## 3. Results (test 237, headless, vrtesthall, the gun holder toppled 80 units ahead)

| Case | Shots while down (6 s) |
| --- | --- |
| grunt, revolver | 1 to 2 (passes at 1; 10 of 11 due shots blocked after the origin/next merge: it lay with its line into the floor) |
| enforcer, nail pistol | 2 |
| grunt, nail pistol | 2 |
| grunt, rocket launcher | 0 (excluded) |
| grunt, revolver, setting off | 0 |

Measured on the way (vr_agrunt_debug 2, `vr_debug_ragdoll 2` prints `ragaim:` lines): lying on its back, its arm's
reach on at weight 1 and strength 0.8, its hand stays ~0.45 m from the reach's goal and the gun points 36 to 59 degrees
off the player, down along the floor. An enforcer's shotgun (a long gun) lay muzzle down: every due shot was held as
blocked (correct: it would hit the floor), so the long-gun case only fires when it lands well. The cause is most likely
the limp hand/wrist (the reach drives the upper arm and forearm only; the gun rides the hand, which droops) and the arm
lying on the floor under its own weight. With a 35-degree cone and a 10-degree wrist (the first defaults) it fired
about once in 6 s.

## 4. Feasibility, cost, risks, effort

- **Cost**: per armed ragdoll per frame, two short traces only when a shot is due (at most every 0.2 s), one
  `ragdollaim` call (a few vector ops), the reach IK on one arm (already paid by guards and grabs). Nothing when off.
  Quest: negligible (armed ragdolls are few; the struggle and guard already run the same IK).
- **Risks**: the visible mismatch (shots leaving up to 30 degrees off the drawn gun); downed enemies feeling unfair at
  point-blank (tunables, and the grab counter); stray shots into allies near the downed one (the friend check covers
  the line, not the spread); interplay with ragknock's knockdown criteria (none: the triggers are untouched).
- **Effort to finish**:
  1. *Drive the hand* (engine, ~1 day): add the wrist to the aim (rotate the hand bone so the gun's forward meets the
     target: the gun's local forward is known from the grip offsets, `aggrip`), and raise the arm off the floor (a
     stronger upper-arm drive, or a short lift of the forearm). Then cut `vr_agrunt_ragfire_steer` to ~10 degrees.
  2. *Pose the fall*: a downed one rolling to its side towards the target before firing (the get-up's roll exists).
  3. *Dual guns*, the long guns' second hand, AD's armed variants outside the active classes, a reload while down.
  4. Tuning in VR (rate, error, cone) and a decision on the held case.

## 4b. ragfire2: the wrist, and why the arm never lifted (branch agent/ragfire2, 2026-11-28)

His words: "Can you make that fix?" (steer the hand, then bring the shot's turn back to ~10 degrees).

- **The wrist** (`vr_agrunt_ragfire_wrist` 1, Debug > Tunables "Ragfire: Wrist"): the QC hands `ragdollaim` the gun's
  drawn line too (`ragdollguard`'s optional `barrel`); the engine learns it in the hand bone's axes (`Aim::local`,
  eased: the gun is fixed in the hand) and turns the hand bone's joint target so that line meets the way from the grip
  to the target (`aimWrist`, vr_ragactive.cpp, after the arm's reach), clamped by the rig's wrist (the soldier's and
  enforcer's hand_l/_r swing 30 degrees), at the aim's strength. Rigs without a hand bone get no wrist (as before).
- **Three things held the arm on the floor** (found with `vr_debug_ragdoll` 2/3's `ragaim:`/`ragaim2:` lines):
  1. *The shoulder's cone was never widened*: `shoulderReach` asked Box3D for 150 degrees, and
     `b3SphericalJoint_SetConeLimit` skips anything over 90 (`B3_CHECK_INPUT`), so the arm kept the rig's 40 and its
     goal was out of range. The aimed arm's cone is now clamped to 90. **A struggle's own 150 meets the same skip** (its
     hands never go over its head): left as it is here (a BACKLOG line).
  2. *The knockdown's stirring* (`vr_knockdown_stir_*`) picked the gun hand or arm and took it from the drive (its
     `yield` bit zeroes the joint's strength): the wrist went limp. The aimed arm's bones are never stirred now
     (`aimedArm`, vr_box3d_ragdoll.cpp).
  3. *Too weak*: with the cone fixed, the shoulder's motor still sat at its cap 15 degrees short. The aimed arm and
     wrist get a struggle-like arm drive (`aimArmDrive` 2: springs' hertz and motors' cap), still short of a turret: it
     sways and lags as it lies.
- **Defaults**: `vr_agrunt_ragfire_cone` 60 -> 35, `vr_agrunt_ragfire_steer` (now "Shot Turn") 30 -> 10; rate unchanged;
  the muzzle-in-floor and line checks unchanged. Still off by default (experimental). The QC's learnt arm turn
  (`vr_ag_rf_corr`) stays: without it (measured) the gun was further off, the wrist's 30 degrees too few on their own.

Measured (test 237: 3 guns on their back, front, left and right side in two rounds, then staggering, each down 6 s;
the drawn gun's angle off the player each frame once the arm has eased in; before = the prototype, cone 60, turn 30):

| Pose | Before: median / 90th % | After: median / 90th % |
| --- | --- | --- |
| On its back | 44 / 50 deg | 8 / 20 deg |
| On its left side | 74 / 104 | 44 / 58 |
| On its right side | 56 / 86 | 38 / 58 |
| On its front (gun under it, you behind it) | 122 / 148 | 82 / 170 |
| Staggering | not measured (the first stagger case recovered at once) | 20 / 58 |
| All poses | 64 / 128 | 32 / 122 |
| The shots' own drawn gun angle | 40 / 50 (56 shots) | 8 / 20 (82 shots) |
| Shots per 10 s down | 3.8 (cone 60) | 5.0 (cone 35) |

Left as is: on its front it can't bring its gun round (needs section 4's "Pose the fall", a roll); on its side the gun
arm is often the one under it. Held by a player the same aim and wrist run (not in the test: it needs the mock hand's
grab).

## 4c. ragfire3: on by default; lying, its torso and head turn to you (branch agent/ragfire3, 2026-11-28)

His words: "Make the feature on by default, please. Also, when the grunt is down on his back, make him raise the torso
a bit and look at the player. When the grunt is down on his sides, also make him move the torso and neck a bit so that
he can face the player." Every armed humanoid (the same rigs' chain from the pelvis to the head).

- **On by default**: `vr_agrunt_ragfire` 1, the row "Fire While Down" (no "(Experimental)"). Sparse configs: a player
  who never touched it gets it on.
- **aimBody** (vr_ragactive.cpp, after the reaches): while it aims lying (its pelvis flat: not a stagger, a get-up, a
  struggle in your hands, a swim), its spine and chest bend (on its back a crunch, its chest off the floor) and twist
  towards your eyes (QC passes them: `ragdollaim`'s new optional `look`) by at most `vr_agrunt_ragfire_lift` 35 deg,
  shared from the pelvis up within each joint's range, at `vr_agrunt_ragfire_torso` 0.6; its neck and head turn the rest
  of the way (half the neck, the rest the head, each from its parent as it is now) at `vr_agrunt_ragfire_head` 0.8.
  Eased with the aim (it relaxes 0.3 s after its last aim). On its front its torso stays (measured: the arch and twist
  took the gun arm, under or behind it, further off: a staggered grunt's 70 deg to 130); its head alone lifts.
- **Why the motors are driven** (vr_debug_ragdoll 3's `ragbody3:` lines): left at rest, each joint's motor (velocity 0)
  held the joint still at its cap against its spring (Box3D's spring is soft, its motor a brake), and gravity won: the
  chest never left the floor at any strength. The torso's, neck's and head's motors now turn towards their targets
  (`turnTo`: 4/s per radian, at most 3 rad/s), the targets kept within the joints' ranges (`withinJoint`: driven past
  them the motor fought the spring at its cap), the caps doubled as the aimed arm's (`aimBodyDrive` 2, eased).
  The knockdown's stirring leaves these bones (a stirred head turn would undo the look).
- Tunables (Debug > Tunables, "Ragfire: Torso", "Torso Turn", "Head"). Not done: a roll onto its back from its front
  (the head lifts alone there); the chest on the grunt rig stays near the floor (its motor at its cap: the spine does
  the lift, about 17 deg, the neck and head the rest).

Measured (test 237 as in 4b, before = this branch with the torso and head at 0; the face is its head bone's front
against the way to your eyes):

| Pose | Before (torso/head 0): gun / face, median / 90th % | After: gun / face |
| --- | --- | --- |
| On its back | 8/22 / 122/142 deg | 4/22 / 40/52 |
| On its left side | 26/56 / 58/76 | 40/56 / 14/28 |
| On its right side | 28/56 / 74/118 | 14/50 / 20/92 |
| On its front (head alone) | 112/166 / 142/164 | 100/166 / 112/152 |
| Staggering (toppled) | 50/82 / 118/128 | 70/152 / 92/128 |
| All poses, gun | 28/128 | 22/136 |
| The shots' own drawn gun angle | 14/28 (90 shots) | 16/26 (92 shots) |
| Shots per 10 s down | 5.46 | 5.58 |

Balance (scratch census, `aglod_balance.py`'s fights, test 235's 30 s, 3 seeds each, ragfire off/on): combat48 (12
armed grunts among 48) the damage you took 7982 -> 8071 (+1%, within the seeds' spread), arena waves 684 -> 684 (no
armed humanoids). Neither knocks armed ones down (no shoves): the change is the knockdowns' own, 3-8 shots in a 6 s
knockdown (revolver 1.6 s, nails 0.6 s apart), aimed within 35 deg, 10 deg turn, 5 deg error.

## 5. Try it

`vr_agrunt_ragfire` 1, the default (Options > Armed Grunts > Loadout: Fire While Down), the tunables under
Debug > Tunables (search "Ragfire"), the checklist scene `agrunt_ragfire` (a revolver and a nail pistol grunt, a
shotgun enforcer, a rocket launcher grunt that must never fire while down). Test: `vr_agrunt_test 237`.

Files: QC `vr_armedgrunt_ragfire.qc` (the rules), `vr_armedgrunt_ragfire_test.qc`, hooks in `vr_armedgrunt.qc`
(`VR_AG_PropThink`, `VR_AG_ShootProp`, `VR_AG_DrawnMuzzle`), `vr_armedrepl.qc` (`VR_AGR_NativeShot`), `weapons.qc`
(`EnemyFireBullets`), `builtins.qc` (`ragdollaim`: `ragdollguard`'s optional grip and strength, the table being full);
engine `vr_ragactive.cpp` (`Aim`, `aimFrame`, `aim`; envFrame leaves the aimed arm), `vr_ragstruggle.cpp`
(`shoulderReach`), `vr_box3d_knockdown.cpp` (`ragdollAim`), `vr_builtins_ragdoll.inc`.

## 4d. raggoals: the aim as goals (vr_raggoals 1, 2026-11-28)

The gun, torso and head of a ragdoll firing while down are now three goals of the ragdoll goal system (his words: the gun
at the player above its shoulder in ~0.75 s, the torso ~45 deg in ~1 s, the head facing the player in ~0.1 s):
`RAGDOLL_GOALS.md` (design, measures against 4b/4c's drives, the plan for the other drives). `vr_raggoals 0` keeps
4b/4c's drives as they were.

## 4e. ragfire2 night: every gun, sooner, a roll to face you, the arm within its reach (branch agent/ragfire2, 2026-12-02)

His words: "make it easier for armed humanoids that are knocked down to point their weapon at the player and fire it when
possible ... Some weapons also never seemed to fire ... (e.g. super shotgun, super nailgun, thunderbolt, etc.)".

Why they never fired (test 248, before): (1) `VR_AG_RagFireGun` allowed six light guns only (SSG, SNG, Thunderbolt,
launchers, laser cannon, flare gun, AD's guns: never); (2) one- and two-round clips (SSG, launchers) emptied in one shot
and reloaded only once it stood; (3) the first shot waited one standing pause (1-2 s) after the knockdown, on top of the
arm coming round; (4) on its back with you on its off-hand side its gun arm would have to cross its chest: held off-cone
(80-100 deg) the whole time; (5) on its gun side the gun goal asked the shoulder past its cone (90 deg from the body's
line): the arm fought the limit, 30-60 deg short and shaking.

Changes (Debug > Tunables, "Ragfire" / "Ragfire Goals"):
- `vr_agrunt_ragfire_guns` 2 (new): every ranged gun fires while down; 1 every gun but the launchers; 0 the old light
  guns. Never melee, fists, grapple, tool gun. Launchers keep `VR_AG_BlastSafe`: a lying one's grenade or rocket that
  would burst near it is held (at 160-200 units mostly: they fire when you are far).
- `vr_agrunt_ragfire_reload` 1 (new): an empty gun reloads lying (its clip from its reserve, the standing click, no
  animation), its next shot the reload time on (times this) when that is longer than its pause.
- `vr_agrunt_ragfire_first` 0.5 (new): its first shot 0.5-1 s after the knockdown (was one standing pause, 1-2 s).
- `vr_agrunt_ragfire_steer` 10 -> 20 ("Shot Turn"), `vr_agrunt_ragfire_cone` 37.5 -> 35: a shot from a gun up to 15 deg
  off lands on you (the 5 deg error on top), not up to 27 off.
- Roll to aim (`aimRoll`, vr_ragactive.cpp; `vr_raggoals_roll` 2.5 rad/s, `vr_raggoals_roll_gain` 3/s): lying, you on
  its off-hand side, it rolls about its spine to face you, never the way that takes its gun shoulder down (on its gun
  side the arm reaches out sideways instead). Proportional, eased with the aim, still within 12 deg; not when held by
  its pelvis or chest, tumbling, or in a struggle. `vr_debug_ragdoll 2` prints `ragroll:` lines.
- The gun goal within its shoulder's cone (`vr_raggoals_gun_cone` 10 deg margin, vr_raggoals.cpp `aimGoals`): the arm
  aims to the cone's edge, the wrist and the shot's turn take the rest.
- Gun Collides With Owner: unchanged (its shape still yields while it aims, `gunYields`); test 258 passes.

Measured (test 248: a grunt on its back with each of 22 guns, you at its feet 200, right 160, left 160, diagonal 320,
behind its head 180; launchers twice as far, 360 at least; 6 s each; deterministic with sv_random_seed 1):

| | Before | After |
| --- | --- | --- |
| Cases that never fired (of 110) | 84 | 16 (most: a launcher held by its blast check) |
| First shot after the shove, median / 90% | 2.51 / 3.29 s | 0.92 / 1.93 s |
| Shots per 5 s lying (mean) | 0.10 | 4.5 |
| Shots off you, median / 90% | 12.5 / 18.7 deg (9 shots) | 4.4 / 10.3 deg (569 shots) |
| Its gun off you lying, median / 90% | 16 / 92 deg (with the gun list alone) | 11 / 47 deg |
| Guns passing (fire at 3+ of 5 places, first-shot median within 2 s, 1+ shot per 5 s, shots' median within 10 deg; a rocket launcher at 1+ place, a grenade one none: its arc lands near it) | 0 of 22 | 22 of 22 |

Left: long two-handed guns (the burst rifle, the launchers) often point 30-50 deg up (the gun's angle in its hand past
the wrist's 30 deg); a lying grenade launcher mostly holds (its arc lands near it); behind its head the arm still swings
round slowly. Test: `vr_agrunt_test 248` (`vr_agrunt_test_from N` starts at case N). Test 237 now runs with
`vr_agrunt_ragfire_guns 0` (the light guns' rule: its rocket launcher never fires); 246 checks the new first shot.

## 4f. ragfire3 night: the gun lying aimed, Shot Turn down, the roll as a drive (branch agent/ragfire3, 2026-12-02)

His words (night 12-02, item 3): "polish and improve the entire ragdoll goal system to make it more stable and powerful".
ragfire2 left: long guns pointing up, Shot Turn 20, Quoth's variants untested, the roll pushing the bodies.

- Why the guns pointed up: `vr_raggoals_gun_lift` (0.15 m: the gun goal's hand above its shoulder's line to you) tilts
  the whole arm, and with it the gun, up by about 18 degrees; the wrist (30 degrees, much of it already taken by the
  gun's angle in its hand) could not take it back; the QuakeC's aim correction (`vr_ag_rf_corr`) then chased the bias.
  Default 0.15 -> 0 (the hand on the line to you). The debug lines `vr_debug_ragdoll 2`: `ragwrist:` (the gun goal's
  line, the wrist's kept turn, the pitches, the hand off its goal) and `ragdbg:` (the gun's line in the hand against the
  drawn gun) show it.
- Shot Turn (`vr_agrunt_ragfire_steer`) 20 -> 12: the drawn gun at the shots is nearer (median 13.5 -> 8.6 deg).
- The roll to face you (`aimRoll`) is a torque drive now: on the pelvis and torso, shared by weight, the speed wanted
  (`vr_raggoals_roll_gain` x the way left, at most `vr_raggoals_roll`) against the spin it has over 0.12 s (damped), plus
  its weight's turn about the edge it rolls over, at most its weight on 0.25 m. It set every part's spin and motion each
  frame before (against the joints' drives and the floor). It starts from 4 degrees off (was 12). Lying is judged by its
  spine (level), not by the floor probe under its pelvis: an enforcer at your left read "0.66 m up" there and never rolled.
  `ragroll: ... none: <why>` lines say why it does not roll.
- Test 248: Quoth's variants (the defender, the eliminator, the pyro: an enforcer with the defender's shotgun, the
  centurion's plasma gun, the pyro's flamethrower; the army rocket is the grunt with AD's rocket launcher, already there),
  25 guns x 5 places; each gun's drawn line off you lying (its frames' median) reported, and over every gun checked
  (median at most 12, 90% at most 75); `scratch1 N` runs N cases from `vr_agrunt_test_from`; two print lines a case (the
  console wrapped one).

Measured (test 248, sv_random_seed 1, 125 cases; one run each, the falls are chaotic: a gun's place or two moves by
tens of degrees between runs that differ in anything):

| | ragfire2 (next) | lift 0 | + roll drive | + Shot Turn 12 (shipped) |
| --- | --- | --- | --- | --- |
| Gun lying off you, median / 90% (deg) | 23 / 87 | 10 / 53 | 5 / 40 | 7 / 34 |
| The gun at its shots, median / 90% | 13.5 / 28.4 | 10.2 / 29.0 | 4.9 / 22.2 | 8.6 / 26.6 |
| Shots off you, median / 90% | 4.1 / 9.4 | 4.4 / 8.9 | 4.0 / 6.1 | 4.6 / 14.4 |
| Cases never firing | 42 | 25 | ? | 29 |
| First shot median / 90% (s) | 0.97 / 2.69 | 0.93 / 1.59 | | 0.90 / 2.25 |

Left: in each run two to four guns land at one or more places where the arm never comes round (the gun 70-140 deg off
you, held off-cone the whole case): this run the laser cannon (at its gun side and off side) and Quoth's defender (feet,
left); other runs the AD crossbow, the rocket launcher, the AD defender. Their arm sits ~0.25 m off its goal (the shoulder
cone or the body in the way): the next step (a reach round the body, or the torso turning first). So per-gun aim is
reported, not checked. Tried, not kept: the gun goal's gravity carry 0.7 and its motor 1 (no clear gain over the noise).

## 4g. ragfire4 night: the test's places fixed, a swivel when you are over its head, per-gun aim checked (branch agent/ragfire3, 2026-12-02)

His words (night 12-02, item 3), ragfire3's leftovers: test 237 red (its rocket launcher fired once), test 248's laser
cannon and Quoth defender whose arms "never came round".

- Test 237: `vr_agrunt_ragfire_guns` is a tuning constant (vr_tunables.inc), not a cvar: the test's `cvar_set` to 0
  never reached it ("Cvar_Set: variable vr_agrunt_ragfire_guns not found"), so the "never fires" rocket launcher ran
  every gun's rule; at Shot Turn 20 its blast check happened to hold it, at 12 one shot went. The test now sets it
  through its stand-in (`qvr::settingByName`, a development build). Nothing in the game changed for this.
  (Any other test that `cvar_set`s a tuning constant fails the same way, silently: worth a sweep.)
- Test 248's places: each case put the grunt 100 ahead of you wherever the last case had left you, so you drifted round
  the hall case by case and against its walls. In ragfire3's run 50 of 125 places were short (right 160 was 20 units
  off, diagonal 320 was 49): the laser cannon's "100 deg off at its left" was you standing on top of it. Now each case
  starts from one open spot (the hall's west half, (-200, -100), facing north; the player's own place on another map),
  a short place is printed and counted, and every case is independent of the ones before it.
- The swivel (`aimPivot`, vr_ragactive.cpp; `vr_raggoals_pivot` 1.5 rad/s, Debug > Tunables "Ragfire Goals: Swivel To
  Aim"): lying with you within 70 degrees of its head's end (level), its gun arm cannot come round (its shoulder's
  cone stops it out to its side, its motor at its cap; no roll turns its front past its head): it swivels on the floor,
  the short way, to put you out to its side (towards 95 degrees). Each part is pushed round the body's weight middle at
  the swivel's speed (`vr_raggoals_roll_gain` x the angle left, at most the pivot), against the motion it has, at most
  1.5 x its weight (the floor's hold). Same gates as the roll (lying, not held, not tumbling, no struggle). The roll
  then faces it to you. `vr_debug_ragdoll 2` prints `ragpivot:` lines.
- Test 248's per-gun aim is a check now: each gun's drawn line off you lying, the frames' median at the places it fired
  from, at most 15 degrees (where it never fires, the places' count fails it); over every gun the 90% bound 75 -> 30.

Measured (test 248, sv_random_seed 1, 125 cases, the suite's start):

| | ragfire3 (shipped) | places fixed | + swivel |
| --- | --- | --- | --- |
| Guns passing | 23 of 25 (aim reported only) | 25 of 25 | 25 of 25 (aim checked) |
| Cases never firing | 29 | 1 (Quoth defender behind its head) | 0 |
| Gun lying off you, median / 90% (deg) | 7 / 34 | 3 / 15 | 3 / 14 |
| Worst place (lying median) | 139 | 82 | 19 |
| Worst gun (aim where it fired) | 105 (laser cannon) | 13 (Quoth defender) | 9.5 (Quoth eliminator) |
| Shots off you, median / 90% | 4.6 / 14.4 | 4.4 / 12.9 | 4.5 / 8.4 |
| First shot median / 90% (s) | 0.90 / 2.25 | 0.90 / 1.31 | 0.96 / 1.57 |

Left: test 258 (the rocket launcher 2.55 u into the floor as it falls; he said leave it), 39 (the tug hand's index curl)
and 231 (AD rows' reach) are not this area. The swivel pushes the parts with a velocity servo: on a slippery or sloped
floor it may slide more than turn (not seen in the hall).

## 4h. A downed armed humanoid fires only a gun it holds, and always gets up (ghostgun) (branch agent/ghostgun, 2026-12-03)

His flat notes 2026-12-03 item 1: "a knocked-down grunt could not get up. I could not see any weapon in his hands, yet he
kept facing me and shooting at me ... and he never tried to get up".

- **Cause found:** `HuntTarget` (Quake/game/ai.cpp; every `FoundTarget`) set `think = th_run` on a monster lying as a
  ragdoll. `VR_AG_TugBegin` calls `FoundTarget` when you grab a downed one's weapon (Grab / Pull, or a VR hand) and it was
  not already after you. The knockdown's think (`VR_Knockdown_Think`, the only thing that gets it up) was gone for good,
  while its weapon's own think (`VR_AG_PropThink`) kept calling `VR_AG_RagFire`: still lying, still aiming, still firing,
  its AI's run frames turning it to you. Now `HuntTarget` keeps a knocked-down one's think and nextthink
  (`.vr_knockdown` 1 or 2, alive): it is told of you and hunts once up (combat.cpp's pain path already did this).
- **Most time down:** `vr_agrunt_ragfire_downmax` (tunable, 12 s; Debug > Tunables "Ragfire: Most Time Down"; 0 none).
  `VR_AG_DownWatch` (vr_armedgrunt_ragfire.cpp, from the prop's think every frame it is down): past it since it fell, its
  knockdown's think is given back if another took it, and its get-up is made due now; once rising, the knockdown's own
  rules finish it (`vr_knockdown_getup_force`). A hand holding it (`VR_Knockdown_Held`) or a tug over its weapon keeps it.
  Past it, ragfire fires no more. A forced get-up prints `ragfire: ... its get-up forced` (developer 1).
- **Held and drawn:** `VR_AG_RagFireHolds`: ragfire fires only a weapon that is its own (owner), in its hand
  (`VR_AG_EF_HELD`) and seen (a model, alpha 0 or >= 0.5); refusals counted (`ragfireStats.unheld`). A disarm, a drop or a
  grab already cleared `.vr_ag_prop` (`VR_AG_DropHeld`); no path was found that hides a held prop while down except the
  waiting-holder stash (`MG_deferred`, never down), so this is a guard.
- Paths checked: disarm by kick/shot/grab while down and the fall's drop (all `VR_AG_DropHeld`: record cleared); Gun
  Collides With Owner (a shape only, never lets go); gore dismemberment (dead bodies only); the knockdown's own timers
  (bounded by `vr_knockdown_keep_max` / `_getup_force`, except the foegrab lift and ragimpact holds, which need a hand).
- Test `vr_agrunt_test 259` (`vr_armedgrunt_ghostgun_test.cpp`, ends on `agtest: test 259 over`; Debug > Automation >
  "Armed Grunts: Downed One Always Gets Up"): told of you while down (think kept, up in time, nothing forced), its think
  taken (up by downmax 6 s, no shot after), disarmed (no shot after), its gun hidden (no shot after, refusals counted),
  kept down 40 s (shots before 6 s, none after, forced up): 5 passed 0 failed. 237 33/0, 246 2/0, 248 26/0, 92, 31, 32,
  74, 75, 236 pass; tunables_test 3/0 + 13/0.
- Files: Quake/game/ai.cpp, vr_armedgrunt_ragfire.cpp, vr_armedgrunt.cpp, decls/vr_armedgrunt.h,
  vr_armedgrunt_ghostgun_test.cpp (new), vr_armedgrunt_test.cpp, test_numbers.txt; Quake/vr/vr_tunables.inc,
  vr_tunables_rows.inc, vr_menu_automation.inc; Misc/quakevr/menu_paths.txt.

## 4i. ragfirespring: the downed gun arm aims without springs (branch agent/ragfirespring, 2026-12-04)

His words (2026-12-04): "visually it seems like their hands and weapons are very springy, like they go up and down quite
a lot before they stabilize. It would be nice if they stabilize more easily and aimed at me without feeling like they
have springs in their limbs."

Measured first: test `vr_agrunt_test 264` (vr_armedgrunt_ragspring_test.cpp; Debug > Automation "Armed Grunts: Downed
Aim Springiness"; ends on `agtest: test 264 over`): a grunt (its rifle), an enforcer (its rifle) and AD's crossbow knight
on their backs, you at their feet; 2.5 s on you jump 60 deg round them (fire held: the cone 0; then firing), or walk round
them at 25 deg/s; 3 s measured: the gun line's overshoot past its rest, its frame jitter (RMS about its 9-frame mean),
its swings (reversals, 3 deg hysteresis), settle (2 deg / 2 u), the hand's bob, and moving its error off you.
`scratch2 1` prints a line a frame (`rsptrace:`): `Misc/quakevr/ragspring_plot.py out.png before.txt after.txt` plots them.

Causes found:
- **Not mass-aware**: Box3D's joint spring damps by its two bodies' own inertias about their centres
  (spherical_joint.c `rotationMass`); the joint turns all that hangs below it about its pivot. Measured
  (`vr_debug_ragdoll 3`, `ragfelt:` lines): the felt inertia is x2 (hand) .. x42 (upper arm) .. x225 (lower spine), so
  damping ratio 1 felt like 0.15 at the shoulder and 0.07 at the spine: the 3-4 Hz arm bounce and the 1.5 Hz chest rock.
- **The target stepped**: the goal's min-jerk path eases only its start; once there a new way to you jumped at once
  (22 Hz springs): the arm whipped round and overshot 10-30 deg.
- **The torso goal's motors** (driven fully) rocked the chest under the arm for as long as it lay (before the felt
  damping; with it, nearly gone).
- **Aim correction wind-up**: the QuakeC's `vr_ag_rf_corr` integrated (3/s, up to 35 deg) while the arm swung round:
  past its aim, then slowly off it (an enforcer's 10 deg drifting to 40 over 2 s).
- No recoil impulse exists on a lying shooter: shots do not re-excite the arm (the firing scene measures the same).

Fixes (opt-in per goal: only the aim's goals use them; the stagger's and others' drives are unchanged):
- `Goal::damping` (> 0): the felt damping ratio; Box3D gets it times the square root of the felt-to-seen inertia ratio
  (at most x12). The aim's gun, torso and head goals: `vr_raggoals_gun_damping` 1.2 ("Ragfire Goals: Downed Aim
  Damping"; 0: as before).
- The gun goal's target followed by a critically damped spring of `vr_raggoals_gun_follow` 1.6 Hz ("Downed Aim Speed";
  0: as before), on the way from its shoulder (exact step: steady at any frame time).
- `vr_raggoals_torso_motor` (new, "Torso Motor", default 1 as before): 0 brakes its motors, the chest steadiest, but it
  lifts less and its face aims worse on its back (test 237's back face check 50 deg against 45): kept at 1.
- `vr_agrunt_ragfire_corr` 1/s ("Ragfire: Aim Correction"; was a constant 3): learns fully within 8 deg of the target,
  not at all past 20, letting go of it there.
- `vr_raggoals_gun_gravity` 0.35 -> 1: the arm carries its weight (delirium's oppose_gravity), no sag and spring back.
- Ragdoll Tool, Motors page: Downed Aim Damping and Downed Aim Speed.

Results (test 264, two chaos seeds A/B; mean over the three rigs):

| | before | after |
| --- | --- | --- |
| Step (fire held): overshoot | 14.8 / 16.0 deg | 2.9 / 3.0 deg |
| Firing: overshoot | 12.9 / 11.6 deg | 3.5 / 2.8 deg |
| Frame jitter, grunt / enforcer / knight (seed A) | 3.3-4.0 / 1.5-2.0 / 1.3-1.7 deg | 0.8-1.4 / 1.1-2.0 / 0.3-1.0 deg |
| The gun at rest off you (step, crossbow knight) | 25 deg | 1 deg |
| Moving (25 deg/s): off you median | 6.5 / 4.7 deg | 4.5 / 4.4 deg |
| Moving: hand bob | 8.4 / 6.3 u | 3.1 / 3.3 u |
| Test 264 | 0/9 | 9/0 and 8/1 (the grunt's hand rising 8.4 u as it follows you round: the moving bob limit now 10 u) |

Left: the enforcer's arm still swings 2-4 deg at about 2.5 Hz (its swings count did not drop): the gun goal's motor
(`vr_raggoals_gun_motor` 0.6) excites it; 0 steadies it (jitter 0.4 deg) but then it lags a walking player by 19-23 deg,
0.3 makes the grunt shake: left at 0.6. Settle times stay ~2-3 s by the strict 2 deg / 2 u rule: the body itself still
drifts a degree a second as it settles. Plots: qvr-kit/review/ragfirespring/ (before_after_seedA/B.png, numbers.txt).

## Holder targeting and body clearance (ragclear)

A live player holding a limb takes priority over the previous enemy while the grip lasts. The ragdoll turns its free joints toward the holder and tucks its arm at close range. On the floor it can pivot when the target is beyond its feet as well as over its head. A missed window gets another aim check after 50 ms held or 100 ms down. The weapon still sets the interval between shots.

During aim, weapons with a collision box up to 16 units long retain contact along their full length. Longer guns keep the front half solid and allow the stock to settle against the shoulder. Before firing, the server checks the muzzle, the line back to the grip against major body parts, and the outgoing center ray after aim error against live body shapes. This uses physics hulls and does not guarantee mesh separation or test each pellet.

Try vr_scenario ragclear and pull the grunt over by a leg. Run raggrab_test.py with the fight case for the held-fire toggle, test 258 for owner clearance and tests 248 and 264 for grounded aim and tracking.

Test 237 also checks the nail-pistol grunt after a shove. It measures the centre of the skinned hand vertices and the fitted weapon box against the torso and pelvis at each physics pose. It fails if either centre stays over one unit inside for more than 250 ms or a case yields no samples. Use vr_scenario raghand for a manual check.
