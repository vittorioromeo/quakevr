# Melee audit 2026-12-11: enemy swings, blades stuck in bodies, the ammo pouch when swimming

Measure only: nothing in the game changed. This audit follows a player's feedback from Discord, relayed on 2026-12-11.
1. Enemy melee swings come from still to an instant slash, and there is no natural stance to read where the attack will
   come from.
2. A slashed weapon lodges in the enemy and is yanked out of the hand.
5. The ammo pouch is out of reach while swimming.

All runs: headless VR mock, fixed 1/72 s frames, branch `agent/meleeaudit`.

Tools added (debug only):
- `vr_meleeaudit_log 1`, in `Quake/vr/vr_meleeaudit.cpp`: one `MA|` line per armed humanoid per frame. It gives the act,
  when the act began, the swing kind, whether the blow has landed, the drawn hand and blade tip, the blade's gap to the
  player, and the player's eye.
- `vr_meleeaudit_shots <s>`: an eye-view screenshot every that many seconds (`screenshots/meleeaudit_<n>_0000.jpg`).
- Scenes `meleeaudit_<kind>`: one melee humanoid walks up to you (god) and fights.
- Scenes `meleeaudit_slash_<weapon>_<target>`: a passive knight or grunt 40 u ahead, a weapon in the main hand.
- `Misc/quakevr/meleeaudit/swings.py`: turns the logs into the table and the contact sheets below.
- `Misc/quakevr/meleeaudit/slash_sweep.py`: generates the mock slashes (`gen`) and grades the console logs (`report`).

## 1. Enemy melee: timing, speed, and the stance before a swing

### What drives it

Knights and death knights are not swung by their MDL frames any more:
- `vr_agknight 1` and `vr_agdknight 1` (the defaults) turn every knight and death knight into an armed humanoid
  (`Quake/game/vr_armedrepl.cpp`, `VR_AKN_Replace`).
- So every melee kind measured here swings the same way: procedural keyframes on the hand, solved by arm IK. There is
  no physics in the swing (no box3d bodies or motors).
  - The legacy 10 Hz frame path (`knight_atk1`, `hknight_melee`) only runs with those cvars at 0.

The chain from decision to blow:
- `VR_AG_CheckAttack` (`Quake/game/vr_armedgrunt.cpp:7812`) decides to attack, then `th_melee` = `VR_AG_Melee` (:8204)
  calls `VR_AGP_Attack` (`vr_armedgrunt_pose.cpp:7274`).
- `VR_AGP_Begin(VR_AGP_SWING)` (:6917) sets `vr_ag_act_at = time` and picks the swing direction **at random, at that
  moment**: 0 overhead, 1 diagonal right to left, 2 flat right to left, 3 rising left to right.
- `VR_AGP_Melee` (:1551-1937) is evaluated every frame from `s = time - vr_ag_act_at`:
  - wind-up: from the ready pose to key `w` over `tw`
  - strike: a quadratic Bezier `w -> c -> e` over `ts`, eased by `VR_Smooth`
  - hold, then recover over `tr`
- The keys are hard-coded per direction in `VR_AGP_SwingKeys` (:1438-1482).
- Phase times are in `VR_AGP_Times` (:603-640):

  | Weapon | tw (s) | ts (s) | tr (s) |
  |---|---|---|---|
  | Light | 0.28 | 0.15 | 0.30 |
  | Heavy | 0.36 | 0.18 | 0.36 |
  | Punch | 0.08-0.14 | 0.10-0.13 | — |

  All of them are divided by `VR_AGP_Speed`. `vr_agrunt_melee_speed` is 1 by default.
- The blow is dealt once, when strike progress reaches 0.55 (:1817 `VR_AGP_Strike`, then `VR_AG_BlowLands` for reach
  and arc). It is a trace of the weapon's own melee function, not contact with the blade.
- The engine mirrors the pose math for drawing in `Quake/vr/vr_builtins_agpose.inc` (`agMelee` :939, `agTimes` :612)
  and `vr_agpose.cpp`.

### Numbers

Each kind's scene ran for 23 s, with 17-29 acts per kind.
- **Decision** is the act's start, `vr_ag_act_at`: the frame `VR_AGP_Begin` runs.
- **Peak** is the blade tip's highest frame-to-frame world speed.
- **Blow** is when `vr_ag_act_hit` turns on.
- **Leaves guard** is when the tip has moved 4 u (15 cm) from where it was at the decision.
- The table's last column is how far the tip travelled in the 250 ms before the decision. Near 0 means it stood still.

| kind | acts | decision->peak ms (median, spread) | decision->blow (contact) ms (median, spread) | peak tip speed m/s (median, max) | tip leaves guard (ms) | telegraph present? |
|---|---|---|---|---|---|---|
| knight (sword) | 26 | 387 (86) | 384 (11) | 59 (89) | 81 | no: same upright guard for every direction; 81 ms of visible start |
| death knight (sword) | 29 | 388 (278) | 380 (11) | 76 (84) | 71 | no; swings chain every 0.89 s, so it barely rests in guard (tip moved 35 u in the 250 ms before) |
| armed grunt, sword | 25 | 382 (72) | 382 (11) | 57 (82) | 80 | no |
| armed grunt, axe (heavy) | 25 | 485 (42) | 474 (11) | 36 (41) | 96 | no |
| armed grunt, Hunter Ogre's hammer (heavy) | 25 | 475 (50) | 475 (11) | 69 (86) | 73 | no |
| armed grunt, chainsaw (saw) | 17 | 395 (0) | (saw hold: continuous) | 30 (31) | 117 | partial: it is lowered and held out before |
| armed grunt, fists (punch) | from code | about 0.08-0.14 s wind-up, then 0.10-0.13 s strike | | | | no (not logged: no held weapon) |

- **Cadence:** knights swing once every 0.97 s on average (0.8 to 2.7 s); death knights every 0.89 s; sword grunts 1.00 s;
  axe 0.98 s; hammer 0.96 s; chainsaw 1.5 s. A light swing takes 0.73 s from start to end, so **a knight rests in its
  guard for only about 0.25 s between swings, and a death knight for about 0.15 s**.
- **Variance:** the decision-to-blow time barely varies (spread 11 ms), so it is effectively a fixed rhythm. The peak
  time varies (up to 278 ms) only because the four directions peak at different points of the Bezier.
- **Peak tip speed: 36-89 m/s.** A human sword cut peaks at roughly 10-20 m/s at the tip.
  - In the strike phase the blade turns about 160 degrees, from pointing back and up to pointing forward and down,
    within 0.15 s.
  - With `VR_Smooth`, the middle frames carry 1.5 times the average speed, so the tip covers 20-30 u (0.8-1.1 m)
    per frame at 72 Hz.
  - This is the "from still to an instant slash": the visible wind-up starts about 75 ms after the decision, and the
    blade crosses the whole arc in about 2-3 displayed frames around 300-430 ms.

### The stance before a swing (follow-up question)

`swings.py` lists the blade tip in the humanoid's own frame (forward, left, up, in units) at -500, -250 and 0 ms before
each swing, grouped by the direction that followed:

| kind | tip at 0 ms (fwd, left, up) | blade elevation | blade to player's eye | differs by direction? |
|---|---|---|---|---|
| knight | 26, -6, 38 | 70 deg (upright) | 57 deg | no: overhead, diagonal, flat and rising all start from 26/-6/38 within 1 u |
| death knight | 27, -18, 39 | 70 deg | 64 deg | no |
| armed grunt, sword | 21, -13, 40 | 65 deg | 65 deg | no |
| armed grunt, axe | 17, -8, 24 | 66 deg | 62 deg | no |
| armed grunt, hammer | 21, 22, 43 | 54 deg | 72 deg | no |
| armed grunt, chainsaw | 24, 6, 31 | 51 deg | 36 deg | (one kind of attack) |

- **The guard is one fixed pose**, `VR_AGP_READY` = (10, -7, 4) from the anchor with the blade's forward
  `VR_AGP_READY_FW` = (0.3, 0.1, 0.95), defined in `game_defs.cpp:44474`. That is a blade held straight up in front
  of the face and chest, edge forward.
- The direction is chosen at random at the start of the act, after the stance. So **nothing before the swing (blade,
  hand, torso, shoulders or feet) can say where it will come from**: the stance is identical for every direction.
  - At -250 ms the tip is usually still in the previous swing's recovery, because swings chain about every 1 s.
- The blade is not pointed at the player (55-70 degrees off the line to the eye), and it is not tucked. It is a
  vertical "candle" held in front of the face, and from the player's eye it covers the humanoid's head.
  - From there every direction starts with the same fast whip back to its own wind-up key within 0.28 s, and then the
    strike.
- The torso twist, shoulder lead and lean are added only during the act (`VR_AGP_Body`, the strike demo's torso
  twist). The feet do not move: the legs keep their stand or run frames (`VR_AGP_Frame` :7393).
- Contact sheets (eye view, cropped to the humanoid):
  - `scratch/meleeaudit_sheet.png`: 2 swings per kind, frames at -500, -250, 0, then every 50 ms to +600.
  - `scratch/meleeaudit_guard.png`: each direction per kind at -500, -250, 0, +150 and +300 ms.
  - The red tint is the player being hit.

### Fix options (cheapest first)

1. **Slow and widen the existing keys** (tunable-only, about 1 h): `vr_agrunt_melee_speed` already scales all phases.
   - Make the swing's tw/ts/tr tunables (or a per-class speed): wind-up 0.45-0.6 s, strike 0.22-0.28 s.
   - Add a 0.1-0.15 s hold at the wind-up key before the strike (`vr_agp_th`-like).
   - Cap the strike's blade turn rate, so the tip peaks at about 20-25 m/s instead of 60-90.
   - Cost: the blow time shifts with it (u1 0.55), and the swing cadence and damage per second drop unless the attack
     interval is retuned.
   - Recommended as the first step: it alone gives a readable 0.4 s wind-up.
2. **Choose the direction earlier and show it in the stance** (half a day, same keyframe system, so no new animation
   tech).
   - Pick `vr_ag_act_kind` when the humanoid comes into reach (or 0.3-0.5 s before `VR_AGP_Begin`).
   - Drive a per-direction "chamber" guard:
     - blade drawn back over the right shoulder for the diagonal and flat swings, over the head for the overhead, low
       left for the rising one
     - the torso twisted toward the chamber side by 15-25 degrees (`VR_AGP_Body`'s twist already exists for the
       strike)
     - the lead foot planted: a stance offset on the anchor, since the legs are frame-driven
   - The ready pose stays as the neutral when out of reach.
   - Driven the same way the swing is: the ready, wind-up and strike keys blended by time (`VR_Lerp`/`VR_AGP_Nlerp`,
     `VR_Smooth`). No physics targets are needed.
   - Recommended together with 1.
3. **A natural guard per kind and a combat stance** (1-2 days).
   - Replace the upright candle with a classic guard per weapon: sword point forward at the chest (a middle guard), axe
     and hammer cocked at the shoulder, fists up.
   - Add a sideways stance: feet apart, lead shoulder to the player, blended on top of the leg frames with the
     existing knee and hip IK.
   - Add a short lunge step into each strike.
   - Physics targets (a box3d arm chasing keyed targets) could give the overshoot and weight the player expects, but
     they make the blow time nondeterministic and are much more work. Keep the keyframes.

## 2. The player's blade lodging in a body and leaving the hand

### Repro

One slash, about a 1 in 5 chance per stuck blade at 5 m/s:

```
developer 1; vr_debug_axestick 1; vr_scenario meleeaudit_slash_sword_knight; wait90
vr_mock_play <dir>/sword_knight_g1_r90_s5_l35.txt
```

- Get the play files with `python Misc/quakevr/meleeaudit/slash_sweep.py gen <dir>`. That also writes `run_<set>.txt`, the
  whole sweep's console script for each set.
- The log then reads:
  - `embedhold: blow of hand 1 at monster_knight, kind 1, 6.0 m/s, along 0.53, point 0.72: may stay in`
  - `axestick: ... STUCK by the hand ... 10.3 units deep`
  - `staggers monster_knight ... 1.86 s`
  - `embedhold: hand 1 off Knight's Sword: out of the arm's reach (4.2 cm, from 0.0)`
  - The sword stays in the knight, and the hand is empty.

### Sweep

The main hand slashes right to left on a 0.5 m arc about the shoulder, through a passive knight or grunt 40 u ahead
(32 u for the axe and chainsaw). The parameters:
- hand speed 1.5 / 3 / 5 / 8 m/s
- blade lead -30 / 0 / 20 / 35 / 50 degrees (how far the tip leads the arc's radius)
- hand roll 0 / 90
- grip held or not (sword)

It covers 400 cases: sword, axe and chainsaw against a knight and a grunt.
- Sword, 160 cases:
  - About 78 blows registered.
  - **45 were read as stabs (kind 1), all with `along` >= 0.47.**
  - 14 of those stabs stuck.
  - **3 ended disarmed**, all at 5 m/s, all through "out of the arm's reach". 7 came back to the hand (off its axis,
    slid out, too far), and 4 were still held at the end.
  - No blow read as a slash (kind 0) ever stuck: a pointed blade only sticks as a stab.
  - By the parameters: roll 0 never stuck. With roll 90, 3 m/s gave 7 stuck and 0 disarmed, 5 m/s gave 4 stuck and 3
    disarmed, 8 m/s gave 3 stuck and 0 disarmed.
- Axe, 80 cases: 36 blows passed the gates ("may stay in"), but the edge was nearly always found 1.8 cm or more short
  of the model at the step (`vr_embed_touch`). 1 stuck, 0 disarmed.
- Chainsaw, 80 cases: no `embed` key in `weapons.txt`, so it never lodges.
  - It does have its own way out of the hand: **the weight drop**, `vr_weight.cpp:764-840`. A weapon of 15 kg held in
    one hand is wrenched out when the controller turns faster than 1267 deg/s for about 0.07 s:
    `vr_weight_drop_speed` 1900 x (10/15)^`vr_weight_drop_curve`.
  - In the sweep it fired only on a mock pose snap (1296 deg/s), but a fast real wrist flick reaches 1000-2000 deg/s.
    So for the chainsaw and the laser cannon, "yanked out of the hand" is most likely this. The log line is
    `weight drop: ... wrenched out`.
- Per-case table: `slash_sweep.py report <logs>`. Rows are speed, columns are lead, and each cell reads D disarmed,
  B came back, S still held, h hit only, - no blow.

### The code path, and why a slash lodges

1. **The slash is read as a stab.**
   - `Quake/game/vr_melee.cpp:6030-6062` and :6141-6180: `along` is the share of the tip's velocity along the blade
     (`mh_vfar . axis / |mh_vfar|`).
   - An edge hit with `along >= VR_MELEE_STAB_ALONG` (0.4) on the outer half (`f >= 0.5`) of a sword, dagger or pole
     becomes `VR_MKIND_STAB`.
   - Along 0.4 is a tip moving only 24 degrees off square to the blade. Any slash whose arm pushes out through the
     cut, or whose wrist leads the tip, crosses it.
2. **The stab gates are wide open.** `VR_Embed_Blow` (`Quake/game/vr_embedhold.cpp:4154`) and `VR_Embed_StabWhy` (:4078)
   need:
   - kind STAB
   - speed >= `vr_embed_stab_speed` 2.5 m/s
   - an angle <= `vr_embed_stab_angle` **90**, which is no limit
   - a tip share <= `vr_embed_stab_tip` **100%**, which is no limit
   - Commit `29577aa8ed` (2026-11-03) loosened these from 3.5 m/s, 35 degrees and 40%.
3. **The weapon leaves the hand when it sticks.** `VR_Embed_Try` (:4386), then `embedstick`, then
   `axestick::stickHeld` (`Quake/vr/vr_axestick.cpp:2300`).
   - On success `VRSetHandEmpty` runs (`vr_embedhold.cpp:4625`).
   - The hand only "holds" the stuck blade as `VR_HOLD_EMBED` (`VR_Embed_TakeHand` :966).
4. **The hand lets go before it can pull the blade back.**
   - The slash's follow-through carries the real hand on past the body, and the struck body staggers away
     (`vr_embed_stagger_sword` 2.5 s; 1.86 s here).
   - `HoldThink`'s arm check (`vr_embedhold.cpp:3009-3047`) drops the hand once the drawn arm is
     `vr_embed_arm_letgo` = **1 cm** past its `vr_embed_arm_stretch` 1.3. The gap is measured client-side
     (`vr_avatar.cpp:1948`, field `vr_embed_armgap`).
   - That is `VR_Embed_DropHand`: the hand is empty and the weapon stays in the body.
   - The "comes free" paths that would give it back are further out:
     - `vr_embed_hold_break` 45 cm off the axis
     - `vr_embed_hold_reach` 90.5 cm
     - a tug
   - The 1 cm arm-gap trips first whenever the follow-through is fast. In the sweep, all 3 disarms came from it, at 1.7,
     4.2 and 6.2 cm past.
   - Other ways to drop the hand:
     - a grip release with `vr_weapon_grip_mode` 0 while the grip was held at the hit (`TakeHand` :1033-1045, state
       RELEASE)
     - the axe's tug-too-gentle (:3926-3953)
     - the corpse slip (:3802)

### Fix options (cheapest first)

1. **Give the blade back instead of leaving it** (about 1 h, tunables only plus one branch).
   - When the arm-reach check trips within, say, 0.5 s of the stick and the hand is moving away fast (a
     follow-through), call `VR_Embed_Free`: the blade slides out and returns to the hand.
   - Reserve `VR_Embed_DropHand` for a deliberate open hand (grip released).
   - Or simply raise `vr_embed_arm_letgo` to 8-10 cm, so the 45 cm break or the reach frees it first.
   - Recommended first: it directly removes the disarm and keeps every stick.
2. **Stop slashes reading as stabs** (about 1 h). Any of these:
   - Raise `VR_MELEE_STAB_ALONG` to about 0.7 (about 45 degrees) for a sticking decision only.
   - Restore `vr_embed_stab_angle` (35-45) and `vr_embed_stab_tip` (40%).
   - Require the hand, not only the tip, to move along the blade.
   - Then a cut never lodges a sword, and a real thrust still does. Combine with 1.
   - Check the embed tests (`vr_embed_test 7`, `vr_embed_edge_test`), which were written for the looser gates.
3. **A "lodge" that keeps the hand** (half a day).
   - Do not empty the hand on a stick. Keep the weapon a held weapon pinned by a spring to the wound (the embedprop
     spring exists), and let the follow-through drag it out with resistance and a sound.
   - Only an opened hand leaves it behind.
   - For the chainsaw and laser cannon: make the weight drop need two consecutive windows, or exempt it while the
     weapon's melee blow is landing.

## 3. The ammo pouch when swimming

### How the pouch is anchored now

- **Position:** `body::ammoPouchPosition` (`Quake/vr/vr_body.cpp:853-891`).
  - With `vr_body_anchors 1` (the default), the pouch is placed on the **standing** body (`avatar::standing`): legacy
    point, `fitToBody`, then the belly ring.
  - It is then **carried by the drawn avatar's pelvis bone**: `Carrier(avatar::Part::Pelvis)`, whose
    `Follower::operator()` is at `vr_avatar.cpp:2980`. That is the pelvis's current frame times the inverse of the
    standing pelvis frame.
  - Leg follow (`vr_ammo_pouch_leg_follow` 0.15) and the crouch shift are added on top.
- **Swim tilt:** with `vr_body_swim_tilt 1`, 45 degrees, the trunk tips forward about the top of the neck whenever
  `waterlevel >= 3` and you are off the ground (`swimPitchTarget`, `vr_avatar_pitch.cpp:78`; applied in `solveTorso`,
  `vr_avatar.cpp:900-912`).
  - The pelvis carries the pouch through that tilt. Currents only matter through it: a current that lifts you off the
    bottom starts the tilt, and there is no current term in the anchor. There are no currents in vrtesthall, so they
    were not measured.
- **Grab:** `zones::pick` (`vr_holsterzones.cpp:553-644`) takes only the bare hand's tracked point, inside a box of half
  2.9-3.0 x 3.6 x 3.8 u (about +-11 x +-14 x +-14.5 cm). The size comes from `vr_ammo_pouch_thresh` 5 x
  `vr_holster_zone_scale` 0.95 x the zone's depth, width and height; it is x1.5 when carrying an item.
- **Headset mode:** `vr_gear_anchor 1` ("Equipment Anchor: Headset") keeps the pouch at its standing offset from the
  HMD (yaw past a 45-degree deadzone, at least 0.1 m off the floor). It has no swim tilt, crouch shift or leg follow
  (`vr_body.cpp:525-581`). That is the Pavlov behaviour the player asks for, and it already exists as an option. The
  default is Body.

### Measured

Run with `vr_body_crouch_report` and `vr_holster_zones_report` (VR mock, eye at 1.70 m), in scenes `vr_crouch_pouch`
and `flat_swim`. The pouch is given relative to the eye in the body's facing, in units of 3.81 cm. The floor column
uses the real-world floor.

| state | body pitch | pouch fwd / up from eye (u) | pouch above real floor | main hand's pouch-zone ratio (<= 1 grabs) |
|---|---|---|---|---|
| standing | 0 | +3.1 / -24.7 | 0.76 m | 3.0 (hand at rest in front) |
| crouching, head at 1.0 m | 0 | -11.6 / -12.0 | 0.54 m | 6.3 |
| underwater, on the bottom | 5 (easing) | +1.4 / -24.4 | 0.77 m | 3.2 |
| **swimming level, off the bottom** | **45** | **-15.6 / -22.1** | **0.86 m, and 0.59 m behind the eye** | **5.8** |
| diving (look 50 down; it reached the bottom) | 0 (on ground) | +1.7 / -22.2 | 0.86 m | 2.9 |
| surfacing (waterlevel 2) | 0 | +5.8 / -25.8 | 0.72 m | 2.6 |
| at the surface | 0 | +3.4 / -24.1 | 0.78 m | 2.9 |

- While swimming, the pouch is **18.7 u (0.71 m) further back** than standing, and 0.10 m higher.
  - The player's real body stays upright while the drawn body pitches 45 degrees. So the pouch rides the drawn belt
    back behind the real hips, "between my legs", well out of the +-11 cm box.
  - A real hand that drops to the hip finds nothing.
- Every other state (on the bottom, at the surface, surfacing) puts it back on the real belt within 3 u. That is why it
  feels inconsistent: the tilt comes and goes with `onground` and `waterlevel`.

### Fix options (cheapest first)

1. **Gear ignores the swim tilt** (about 1 h). Carry the pouch and the holsters by the un-pitched torso while the tilt's
   source is swimming:
   - in `ammoPouchPosition` / `Carrier`, use the pelvis frame without `swimPitch`
   - or blend the carrier toward the standing pose by `avatar`'s swim share
   - The drawn body still swims, and the gear stays where the real hips are. Recommended.
2. **Point players at Equipment Anchor: Headset** (no code): it is the Pavlov behaviour.
   - Or make it automatic while `waterlevel >= 3` and not on the ground: a per-state anchor, with "Body" on land and
     "Headset" in water.
   - Cheap, but the drawn pouch then floats off the drawn swimming body unless it is hidden under water.
3. **Grow the grab zone while swimming** (`vr_holster_zone_*` x 1.5-2 under water). This only hides the problem: the
   pouch is still 0.7 m off. Not recommended alone.
