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
- **Look target led by its motion** for the head (`damping/strength` lead: a turning target is not trailed).
- Stiffness as (frequency, damping ratio), which is what Box3D's joint springs take already.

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
  motors are driven at the trajectory's own joint speed (the change of the target this frame, feed-forward) plus a
  feedback term (rate 4/duration, 2..12 per s) clamped so they never overshoot in a frame; strengths and motor caps from
  the goal (strength x weight, drive); gravity compensation torque pairs for the goal's joints (the weight of everything
  below each, times the gravity share and strength, capped at the joint's motor cap), re-applied on every step piece.
- **Reports** (`goalReport`): error now to the target (m or deg), error to the trajectory point, the best error, reached
  (within tolerance), the time it got there, blocked (past its deadline by 0.3 s, outside tolerance, and no better by 5%
  for 0.3 s: something is in the way or it cannot get there).

## 3. Fire-while-down on goals (`vr_raggoals` 1)

The QC's `ragdollaim` is unchanged; the engine turns the aim into his three goals each frame:
1. **Gun** (priority 1): the hand at arm's length from the shoulder towards the player, lifted a bit above the shoulder
   (`vr_raggoals_gun_lift`), the gun's line at the player, in `vr_raggoals_gun_time` 0.75 s, strength
   `vr_agrunt_ragfire_aim`.
2. **Torso** (priority 0, lying only, as ragfire3: fades out on its front): bend/twist towards the player, at most
   `vr_raggoals_torso_angle` 45 deg, in `vr_raggoals_torso_time` 1 s, strength `vr_agrunt_ragfire_torso`.
3. **Head** (priority 2, lying only, continuous): faces the player's eyes, turning in `vr_raggoals_head_time` 0.1 s,
   strength `vr_agrunt_ragfire_head`.
`vr_raggoals 0` keeps ragfire2/3's own drives (aimFrame's reach, aimWrist, aimBody).

## 4. Results

(Filled in below as measured.)
