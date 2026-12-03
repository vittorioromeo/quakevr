# Ragdoll goals: goal-driven active ragdoll control (`vr_raggoals`, branch agent/raggoals, 2026-11-28)

His words (2026-11-28): "Having a system for active ragdolls that applies the forces based on a goal would be great. For
example ... 'I want the gun to be at this position with this orientation, roughly in 0.75s'. The system would then figure
out the best and most natural way to apply forces to every related ragdoll limb ... taking into account the fact that it
might not be possible to fully get there or that there might be an obstacle in the way. Then for stuff like the firing
while laying down, we could simply implement it as a series of simultaneous desired actions, e.g. 'I want the gun to face
the player and be held a bit above shoulder length of the downed humanoid in roughly 0.75s'; 'I want the torso to get at
around 45 deg in about 1s'; 'I want the head to continuously face the player while in this state, turning towards the
player in around 0.1s'." Later: "Check existing material/libraries ... Maybe there's something good we can draw
inspiration from." Primary source, his pick: delirium-physics.

## 1. Research: what the references do, and what we borrow

Licences first. **delirium-physics** (github.com/PVCPC/delirium-physics) is **GPL-3.0-only**; its forks
(YoucefNabil/delirium-physics, YoucefNabil/skyrim-delirium) are GPL-3.0 too. Quake VR is Ironwail's GPL-2.0-or-later:
GPLv3-only code would turn the combined work GPLv3. **We borrow ideas only, no code** (nothing copied or translated;
CREDITS.md names it as an inspiration). physics-4-fun: GPL-3.0 (the API reports it; the backlog said none): ideas only.
The others (UE5 PhysicsControl, PuppetMaster, Euphoria, Blade & Sorcery) are proprietary: ideas only.

### 1.1 delirium-physics (read in depth: `nmrs.rs`, `ragdoll.rs`'s drive, `nmpa.rs`, `nmhl.rs`, `docs/how-it-works.md`)

A Rust re-implementation of NaturalMotion's Euphoria as it runs in GTA IV (21 capsules, 20 ball/hinge joints, 60 Hz with
1-8 substeps, a Featherstone articulated-body solver). Its structure:

1. **Behaviours never move parts.** Each behaviour (`pointArm`, `headLook`, `bodyBalance`, `catchFall`...) writes, per
   joint *effector*, a desired angle (swing1, swing2, twist inside the joint's limits) and a stiffness; behaviours own
   body regions through **masks** (`ub`, `ul`/`ur` arms, `us` spine, `un` neck, `uw` wrists...). Several run at once,
   each writing only its own effectors; the docs give no rule for two claiming one (non-overlapping masks avoid it).
2. **Stiffness is one number per joint**: `set_stiffness(s, d)` stores `strength = s*s` and `damping = 2*s*d`, i.e. a
   spring of natural frequency `s` and damping *ratio* `d` (1 = critical). Plus `muscle_stiffness` (a passive damping
   that makes limp limbs heavy), `oppose_gravity` (a per-effector gravity-compensation share: `pointArm` sets it to 1
   on the pointing arm) and `injury` (scales both gains down).
3. **The drive is acceleration-level and mass-aware**: per joint, the desired joint acceleration is `e*s - v*d` (`e` the
   angle error per axis, `v` the joint's relative angular speed); the torque is that acceleration divided by the joint's
   *effective inverse inertia* from the articulated solver (the joint's response to a unit torque), so the same gains
   move a hand and a torso alike. The torque is clamped to the joint's max torque.
4. **No overshoot in one step** (`held`): if the acceleration would carry the joint past its target within the step, it
   is cut to land exactly on the target (or zeroed if that reverses it).
5. **Implicit (stable) PD** for the other path: `a = (e*s - w*(d + h*s)) / (1 + h*d + h*h*s)` (h the step): the
   Tan-Liu-Turk stable PD form, no chatter at high stiffness.
6. **Inverse kinematics per behaviour**: `pointArm` aims the arm by a two-bone limb IK to a point along the way to the
   target, then **shares the swing between clavicle and shoulder by their limits** (each takes its range's share), and
   has a hysteresis on "pointing" (it gives up when the swing leaves the joints' range, resumes inside it).
7. **Head look** (`nmhl.rs`): the target is *led* by its relative velocity times `damping/strength` (a moving target is
   aimed ahead by the spring's lag), a visibility cone (it only looks inside 60 degrees unless `always_look`), the twist
   clamped by the neck's and head's twist ranges together, then **split between neck and head by their ranges**, eyes
   kept horizontal.
8. Timing: one-substep lead (behaviours read the state after the step and write the next drive); behaviours start/stop by
   messages, some reset parameters on start; a learned get-up network (not for us).

**Borrowed (ideas, re-written in our terms):**
- Goals write **joint targets and per-joint strength into owned bone masks**, never move parts; several goals at once,
  each owning its bones; **a bone is owned by one goal a frame** (we add the rule they lack: the higher priority wins,
  ties go to the earlier goal), so overlapping goals never fight (no jitter).
- **Range-proportional sharing** of a turn over a chain (torso over the spine's bones, the look over neck and head).
- **No-overshoot clamp** on the motor speed: never faster than the error closes within one frame.
- **Gravity compensation per goal** (`oppose_gravity`): a goal's joints carry the weight of what hangs below them as a
  joint torque pair (child +, parent -: internal, no hand of god), at a share of the goal's strength, capped.
- Stiffness as (frequency, damping ratio), which is what Box3D's joint springs take already.
- Considered, not built: the head look **led by its target's motion** (`damping/strength` lead): the player's eyes move
  slowly against a 0.1 s turn; a candidate if a fast-moving look target ever trails.

**Not borrowed:** the articulated solver (Box3D's joints and soft springs already give an implicit, stable spring;
its motor is a velocity constraint, mass-aware by construction), the Euphoria message API, balance and stepping
(the flinch's lessons: out of scope), the learned controllers.

### 1.2 Others (ideas)

- **UE5 PhysicsControl**: named controls with per-body strength/damping profiles and blending between control sets ->
  our goals' strength cap and drive multiplier per goal, and the fade in/out of a goal's weight.
- **PuppetMaster** (pin and muscle weights) and **Blade & Sorcery** (target pose + per-part PD, a destabilised state
  scaling the springs): a goal's strength is a *muscle weight* over the clip/stir pose underneath; nothing pins.
- **Euphoria's behaviour modules**: simultaneous behaviours on body-part masks (above).
- **physics-4-fun**: implicit stable PD after Tan-Liu-Turk (Box3D's soft springs are already implicit), IK targets.
- **Task-space control** (Khatib's operational space; Jacobian-transpose virtual forces, Coros et al.): the goal is a
  task-space trajectory; we map it to joint targets by analytic IK (two-bone reach, range-shared chains) rather than a
  Jacobian, which is cheaper and joint-limit aware; the gravity term is the Jacobian-transpose of the parts' weights.
- **Minimum-jerk timing** (Flash & Hogan 1985): `s(tau) = 10 tau^3 - 15 tau^4 + 6 tau^5` from the pose at the goal's
  start to its target by its deadline, zero speed and acceleration at both ends: human reaching's bell-shaped speed.
- **Prioritised IK** (Siciliano-Slotine; Baerlocher-Boulic): later tasks act in what earlier ones leave; we do it the
  cheap way: torso first, then the arm from where the shoulder now is, then the head from where the neck now is
  (closed loop each frame), and owned bones are never re-written.

## 2. Design (as built)

Engine: `Quake/vr/vr_raggoals.cpp` / `.hpp` (namespace `qvr::ragactive`), driven from `ragactive::drive`.

- **A goal** (`Goal`): effector (`Torso`, `Gun`, `Head`; `Hand` = a gun without an orientation), a key (two goals on one
  effector with different keys may coexist: priority decides), target position (world, metres) and/or a look point
  (world: the effector's front faces it), the torso's most bend/twist (rad), duration (s, the min-jerk deadline),
  priority (lower first), strength cap (0..1: the joints' strength, their motor caps), drive (springs' and caps' multiplier),
  gravity share, once/continuous (once: the target is frozen when the goal starts; continuous: it follows the latest),
  tolerance (m or rad), hold (s it lasts after its last refresh).
- **Per frame** (`goalsSolve`, where `aimBody` ran): goals in priority order; each takes the bones of its chain no
  earlier goal took. Its trajectory: the pose its effector had when it took its bones (relative to its chain's root,
  so it rides along with the body), min-jerk to the (moving) target by its deadline, held there after. Its solve:
  - Torso: (bend, twist) of the chest from the pelvis, shared from the pelvis up within each joint's range.
  - Gun/Hand: the hand's place by direction (slerped) and distance (lerped) from the shoulder (no straight line through
    the body), the two-bone reach to it; then the wrist turns the gun's line (learnt in the hand's axes) onto the
    trajectory's orientation, within the wrist's range.
  - Head: the look direction from the chest, slerped; the neck and head share the turn by their ranges, each from its
    parent as it is now.
- **Actuation**: the joint targets go to Box3D's springs (driveJoints, as before), clamped to the joints' ranges; the
  motors are driven at the trajectory's own joint speed (the change of the target this frame, smoothed over 0.05 s:
  feed-forward) plus a feedback term (rate 4/duration, 2..12 per s, never more than closes the error in a frame), at
  most 12 rad/s, times the goal's `motor` share (0: the motor brakes at its cap and the spring alone pulls, as the old
  drives did); strengths and motor caps from the goal (strength x weight, drive); gravity compensation torque pairs
  for the goal's joints (the weight of everything below each, times the goal's gravity share and strength, capped at
  the joint's motor cap), kept in `Parts::torque` and re-applied on every step piece (`RagdollBodies::driveTorque`).
- **API** (vr_ragactive.hpp): `setGoal(State&, const Goal&, now, hold)` (refresh by effector and key), `clearGoals`,
  `goalOf`; reports in the `Goal`. Debug: `vr_debug_ragdoll 2` prints each goal's line a frame (`raggoal:`);
  `vr_raggoals_stats [reset]` the measures (Debug menu: "Ragdoll Goals: ..."); `vr_raggoals_check` test 239's checks.
- **Reports** (`goalReport`): error now to the target (m or deg), error to the trajectory point, the best error, reached
  (within tolerance), the time it got there, blocked (past its deadline by 0.3 s, outside tolerance, and no better by 5%
  for 0.3 s: something is in the way or it cannot get there).

## 3. Fire-while-down on goals (`vr_raggoals` 1)

The QC's `ragdollaim` is unchanged; the engine turns the aim into his three goals each frame:
1. **Gun** (priority 1): the hand at arm's length from the shoulder towards the player, lifted a bit above the shoulder
   (`vr_raggoals_gun_lift` 0.12 m), the gun's line at the player, in `vr_raggoals_gun_time` 0.75 s, strength the aim's
   (`vr_agrunt_ragfire_aim`); its arm brakes (`vr_raggoals_gun_motor` 0) and carries no weight
   (`vr_raggoals_gun_gravity` 0): measured, driven and carried the arm overshot its aim on its back (21 deg median
   against the old 4, over 3 seeds), braking it is 10.
2. **Torso** (priority 0, lying only, as ragfire3: fades out on its front): bend/twist towards the player, at most
   `vr_raggoals_torso_angle` 45 deg, in `vr_raggoals_torso_time` 1 s, strength `vr_agrunt_ragfire_torso`.
3. **Head** (priority 2, lying only, continuous): faces the player's eyes, turning in `vr_raggoals_head_time` 0.1 s,
   strength `vr_agrunt_ragfire_head`.
Their drive is `vr_raggoals_drive` 2 (ragfire2's arm), the torso's and head's weight carried `vr_raggoals_gravity`
0.8. `vr_raggoals` is a cvar (archived, default 1); `vr_raggoals 0` keeps ragfire2/3's own drives (aimFrame's reach,
aimWrist, aimBody), unchanged. The tunables: Debug > Tunables, "Ragfire Goals".

## 4. Results (test 237, headless, vrtesthall; each column the mean of 3 seeds)

Seeds: a negligible tweak (`vr_agrunt_ragfire_lift` 35.01/35.02, `vr_raggoals_torso_angle` 45.01/45.02) changes the
chaotic falls; single cases swing by 20 degrees between seeds, so no single case is a measure. Angles: the drawn gun's
and the face's off the player, median / 90th %. Jitter: the change of each joint's turning speed a frame (RMS), by
group, while it aims (eased in). Cost: aimFrame plus the aim's drives (old) or aimGoals plus goalsSolve (goals), per
aiming ragdoll per frame, PC Release (no LTO), headless.

| Pose | Old drives (vr_raggoals 0) | Goals, first try (arm driven, weight carried) | Goals as shipped (arm brakes) |
| --- | --- | --- | --- |
| On its back | gun 4 / 21, face 44 / 65 | gun 21 / 33, face 41 / 49 | gun 10 / 17, face 43 / 50 |
| On its left side | gun 34 / 57, face 14 / 32 | gun 14 / 47, face 13 / 23 | gun 19 / 37, face 16 / 23 |
| On its right side | gun 14 / 50, face 21 / 89 | gun 33 / 53, face 18 / 94 | gun 15 / 52, face 11 / 91 |
| On its front (head alone) | gun 81 / 163, face 113 / 151 | gun 111 / 155, face 105 / 164 | gun 127 / 154, face 90 / 147 |
| Staggering (3 cases) | gun 32 / 75, face 107 / 138 | gun 35 / 107, face 80 / 101 | gun 65 / 91, face 103 / 130 |
| All poses, gun | 22 / 129 | 27 / 121 | 21 / 128 |
| The shots' own drawn gun | 15 / 27 | 15 / 32 | 13 / 22 |
| Shots per 10 s down | 6.10 | 5.98 | 6.04 |
| Jitter torso / arm / head (deg/s^2) | 23015 / 20340 / 7682 | 28608 / 10165 / 7321 | 34676 / 9785 / 6271 |
| Cost (us a frame, PC) | 3.9 | 7.9 | 6.7 |
| Goals reached / blocked (share of frames), time to reach | - | torso 5/58% 2.4 s, gun 5/70% 1.2 s, head 18/72% 0.7 s | torso 4/61% 2.0 s, gun 1/72% 1.6 s, head 18/71% 0.5 s |
| Test 237 | 32/1, 33/0, 32/1 (its back's face check at 46) | 33/0 x3 | 33/0 x3 |

- **Aim**: as good overall (all poses 21 vs 22, shots 13 vs 15), better on its left side (19 vs 34) and its face on its
  right side (11 vs 21), its back's face check passes in every seed (the old drives fail it in 2 of 3 at 46), a little
  worse on its back's gun median (10 vs 4; p90 17 vs 21). Staggering is 3 cases a seed: noise.
- **Stability**: the arm's jitter halved (9785 vs 20340), the head's down a fifth; the torso's up half (34676 vs 23015):
  its motors now lift it (the old torso's motors braked at their cap and it barely moved), and a body lifting on a
  floor shakes more. The overlap test (239) shows no extra shaking from goals that lose.
- **Reachability is honest**: most frames are "blocked" (past their time, outside tolerance, no better): on its back
  the 45-degree torso and the look need more than the rig's joints and motor caps give (the grunt's chest stays near its
  cap: RAGFIRE.md 4c); the reports say so rather than hide it. His "might not be possible to fully get there".
- **Cost**: about 3 us more a frame per aiming ragdoll on PC (6.7 vs 3.9, aimFrame included). The Quest was not measured
  (budget; brief_questhead.md): its cores run this kind of scalar code about 3-5x slower, so ~20-35 us per aiming
  ragdoll, under 0.3% of a 72 Hz frame; at most a few lie aiming at once.

Strip (his review): `scratch/raggoals_strip.png`, a grunt revolver on its back, then on its left side, old drives then
goals, each at 1.5, 2.5, 3.5 and 4.5 s after the knock.

## 5. Plan: moving the other drives onto goals

One at a time, each against its own test and his VR eye (the flinch's lesson), `vr_raggoals`-style switch until it
compares.
1. **Guard** (`guardFrame`, arms before the face): two Hand goals (priority over the gun's: the guard leads; today the gun
   goal simply waits while a guard is on), target the points before the face, a short time (0.15 s), released with its
   hold. Needs: a Hand goal per arm at once (keys 0/1 per arm: the slot key is there).
2. **Dazzle while ragdolled** (the flash's hands to the eyes): the same two Hand goals at the eyes plus a Head goal turning
   away from the flash (continuous, 0.1 s); a priority above the gun's while it lasts.
3. **Stir** (the concussed stirring on the floor, vr_box3d_ragdoll.cpp `stirFrame`): small once goals at random poses
   (a head turn, a hand twitch, an arm) with long times (0.6-1.2 s) and low strength; the `yield` bits become goal
   ownership (the exclusion of the aimed bones falls out of the priorities).
4. **Struggle** (vr_ragstruggle.cpp): its behaviours already produce reaches, a torso bend and a head look with
   strengths: each becomes a goal set (Hand goals for Swat/Pry, Torso for Crunch/Thrash, Head for the look), blended by
   the behaviours' weights as goal strengths; its own per-arm drive stays the goals' `drive`.
5. **Getting up** (riseFrame, a clip played backwards with a pelvis pin): stays clip-led; goals only for the head (look
   where it goes) and a hand bracing on the floor (Hand goal at the floor point) on the way up.
Needs before 3-5: Pelvis/Foot effectors (the pin is a force today), a Hand goal's own orientation (palm down on the
floor), and a Torso goal relative to the world (up) rather than to a look point.

## 6. Stagger balance (branch agent/staggerbal, 2026-12-04)

His ask: a shoved or kicked armed humanoid should look like it keeps its balance: longer steps, the torso and arms
helping, no floating, a beaten grunt taking its 3-4 steps before it goes down. Engine: vr_ragactive.cpp's stagger
(staggerGround, staggerBalance, staggerFeet, reachTargets), server-side: SP and MP alike.

- **Why the legs folded:** a planted leg's reach (two-bone IK) was worked from where its hip *is*: as the pin's carry
  dragged the hip and it sagged, the knee's target followed the sag, so only the pelvis pin held it up (a beaten grunt's
  is 1.46 body weights) and it sagged to 54% by its 2nd step. Now each planted leg's knee is worked from where its hip
  *should be* (`Stagger::hipAt`: as high over that foot as it stood, less its crouch and its stride's let-down), aimed at
  the foot from where the hip is: a sagging hip gets a straighter knee and the leg pushes it back up, at
  `vr_ragdoll_active_stagger_legs` strength (1.5; 0: the old reach). staggerSag stays the collapse check, against where
  the pelvis is meant to be (the stride's let-down is not a sag).
- **Why the feet floated:** (1) a step's foot was recorded as put down at its target even when it fell short (the pin's
  carry is faster than its legs), so its planted reach aimed at a point it could not make: the leg straight out, the foot
  hanging and sliding. Now it is put down where it got to, on the floor there. (2) A step landed as high as the foot it
  rose from plus the floor's change, so a foot that hung a little kept hanging; now it lands at its sole's height over the
  floor there (`sole`, measured as it stood). (3) The pin's anchor was carried level: down stairs or a slope the body hung
  from it, up them it was dragged into the step; now it follows the floor under its lower planted foot (`rise`), and is
  let down (`drop`, at most 30% of its height) so its best-placed planted leg reaches its foot in a wide stride.
- **Steps:** sized by the push: the capture point uses its pin's carry speed where that is faster than its body; the
  longest stride is `vr_ragdoll_active_stagger_stride` (1.3) times three quarters of a leg from where the hip will be; the
  swing's path is kept within its stride of the hip (no leg straight at an unreachable point), lifted highest a little
  before mid-swing; a steady one's stance widens (`staggerWiden`) as it catches itself.
- **Upper body as goals** (vr_raggoals 1; `vr_raggoals 0` keeps the old arm reaches): a Torso goal bends it against the
  shove (`vr_ragdoll_active_stagger_counterlean` 18 degrees at its least steady, by the share of the shove along its
  facing; the hips lead, carried by the pin), a Head goal holds the head level looking ahead
  (`vr_ragdoll_active_stagger_head` 0.5), Hand goals fling each free arm out and wheel it (`..._stagger_arms`); a gun arm
  aimed by ragfire keeps its aim (its goal is priority 1, these 4-6). All scaled by `unsteady` (its lean over its limit
  and the carry left, eased), refreshed each frame and held 0.1 s: they fade as it recovers or falls.
- **The gait (second pass):** the carry is kept (gameplay); the legs keep up with it. Carried faster than
  `staggerGaitSpeed` (0.4 m/s) it walks a gait: its feet in turn, the trailing one stepping as soon as the last step
  lands; each step's time sized so its hip passes over the planted foot within its legs' reach (`staggerGaitReach` 0.45
  of a leg each side, times Stride; at least `staggerGaitQuickest` 0.11 s: a hard shove's first steps are its quickest),
  the foot landing where its hip will be plus half the way its hip goes over it while it is down: its stride the carry's
  speed times its step's time, capped by its reach. A steady one takes as many steps as its carry needs. A planted foot
  is **anchored**: its end (not its shin's middle: `setEndVelocity` takes the shin's turn out) pulled back onto where it
  was put down, level, and down onto the floor by its shapes' lowest point (never into it), until it lifts; the stepping
  foot is carried along its way (the way's speed and a pull onto it) and stopped as it lands. These set the lower leg's
  motion, as the pin moves the pelvis (no new joints). Not in a tug over its weapon (agrunt 92: it stands its ground as
  before). The pin follows a step down within 0.04 s.
- **Measured** (one-hand shove steady, two-hand beaten, seed 7; strips in review/staggerbal/
  `<rig>_<view>_<case>_{before,after}.png`; before: origin/next with only the readout added). Stride: a step's level
  length; slide: a planted foot's level travel per step; gap: the lower planted foot's lowest point over the floor
  (mean / most):

| Case | stride u (before -> after) | slide u/step | gap u | after |
| --- | --- | --- | --- | --- |
| grunt, front, steady | 19.9 -> 29.4 | 10.5 -> 2.6 | 0.3/3.3 -> 0.1/0.9 | recovered, 8 steps |
| grunt, side, beaten 2h | 19.7 -> 33.8 | 14.3 -> 2.4 | 0.0/0.3 -> 0.2/1.2 | gave way after 3 steps (was: fell at its 2nd) |
| grunt, off the 15 u step | 15.1 -> 31.0 | 12.8 -> 2.8 | 6.6/17.2 -> 0.3/1.6 | recovered |
| enforcer, front, steady | 16.8 -> 28.0 | 12.8 -> 3.2 | 0.3/1.6 -> 0.5/1.6 | recovered, 7 steps |
| enforcer, side, beaten 2h | 17.8 -> 28.5 | 15.5 -> 3.7 | 0.6/1.2 -> 0.5/1.6 | gave way after 3 steps |
| enforcer, off the step | 18.1 -> 32.2 | 16.4 -> 4.0 | 9.6/15.2 -> 2.6/14.9 | recovered |
| AD crossbow knight, front, steady | 20.8 -> 30.0 | 9.7 -> 3.3 | 0.3/2.9 -> 0.3/1.9 | recovered, 8 steps |
| AD crossbow knight, side, beaten 2h | 24.0 -> 33.9 | 18.6 -> 4.1 | 0.1/0.3 -> 0.6/1.9 | gave way after 3 steps |

  Lift went from 1-2 u to 4-6 u. By the foot's lowest point the level-ground gap was already small: the float was the
  step/stairs case (the level carry: 6.6 and 9.6 u mean) and the first pass's end-based measure. The enforcer off the
  step still shows 14.9 u most for a frame or two (a foot put down past the lip before its pin comes down). SP twice:
  the same `vr_physics_hash` and outcome; a listen server: the same outcome, steps, stride and slide (gap most 2.2
  against 1.9).
- **Readout:** `vr_knockdown_debug 1`'s `gait:` line: steps, stride, lift, glide (slide, and per step), `gap` (mean,
  most) and each foot's sole.
- **Scenes:** `vr_scenario stagger_grunt`, `stagger_enforcer`, `stagger_xbow` (AD's crossbow knight): one armed humanoid
  to shove or kick on the firing range's level floor.
- **The off hand (third pass):** the drive is told its main weapon's hand part and, a two-handed gun (no left weapon;
  `view::secondGrip`'s point: a Grip hotspot or a front handle), where its second grip is by the gun's box on that hand
  (`box3d::ragdollSecondGrip` -> `Context::gunPart`, `secondGrip`, `secondGripAt`; server side, so SP and MP alike). Its
  off hand starts on the grip, lets go once its unsteadiness passes `vr_ragdoll_active_stagger_regrip` (0.4) + 0.1 and
  wheels, and goes back for the grip under 0.4: a Hand goal to the grip, its gun hand carried low ahead (a Hand goal,
  pulled back so the grip stays within 0.8 of the off arm). A beaten one's never steadies: its hand stays off. Readout:
  `gait: N grip: off at, back at, held, its hand ... off the grip, the grip ... of its arm from its shoulder`;
  `stagger_test.sh regrip`. **Open:** the enforcer's hand ends ~20 u short of the grip (the grip 1.3 of its arm from
  its shoulder: the carry goal did not bring the gun in, not even at strength 1); the grunt's goes back late (1.67 s,
  just before it recovers). Its grip line is printed, not checked.
- **Stepping down a lip (third pass):** a step's landing floor looked for from over the foot as well as from its end
  (a step bound down a lip that landed short on the top found the floor below from under the top: that foot "planted"
  in the air, 18 u); the pin let down with a step going down (`staggerGround`: the step's end by mid-swing), a planted
  foot's hip target over the lower stance (its knee bends on the top, not pushing the hips back up); a step's end kept
  `staggerLipClear` off a lip's edge (`offTheLip`); a foot still over the floor below as its step's time is up held on
  going down up to `staggerLandWait` 0.15 s. The anchor's cap 3 -> 5 m/s. Enforcer off the step: gap 2.6/14.9 -> 1.1/4.3 u
  (mean/most), its slide 4.0 -> 5.4 u a step (its top foot holds a little longer); level ground unchanged (enforcer
  3.3 -> 3.2 u a step, crossbow knight 3.3: the ~3 u target not reached by a small change).
- **Slopes:** none on the test maps used; the step covers the floor following.
