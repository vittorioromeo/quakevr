# Armed ragdolls that keep firing (`vr_agrunt_ragfire`)

How an armed humanoid that is knocked down or held keeps firing its gun (on by default), for whoever changes it. The
author's note (2026-11-28): active ragdolls still holding a gun keep firing it, trying to aim at the player, at a lower
rate and accuracy. The measurements and the versions before this one are in
[archive/RAGFIRE_LOG.md](archive/RAGFIRE_LOG.md). The section numbers 4e and 4i are cited from code comments.

## 1. The rules

- **Its weapon stays in its hand** as a ragdoll; its AI is off, and its weapon's own think fires it.
- **Which guns** (`vr_agrunt_ragfire_guns` 2): every ranged gun; 1 every gun but the launchers; 0 light guns only. Never
  melee weapons. A launcher holds its shot when it would burst near its owner. A dual wielder fires its first slot only.
- **When**: staggering, down or held (`vr_agrunt_ragfire_held` 1), not getting up, no tug over its gun, rounds in its
  clip (it reloads lying, `vr_agrunt_ragfire_reload` 1), a live target.
- **Aim**: its gun arm reaches from the shoulder towards you, the wrist turns the gun's line onto you
  (`vr_agrunt_ragfire_wrist` 1), its torso lifts and its head faces you. Its three goals are in
  [RAGDOLL_GOALS.md](RAGDOLL_GOALS.md) section 3. It fires only while the gun points within `vr_agrunt_ragfire_cone` (35
  degrees) of you; the shot is turned from the gun's line by at most `vr_agrunt_ragfire_steer` (12), then off by up to
  `vr_agrunt_ragfire_error` (5) at random.
- **Rate**: the held weapon's own standing rate times `vr_agrunt_ragfire_rate` (1). Every wait is divided by it, with
  the standing jitter. The first shot comes `vr_agrunt_ragfire_first` (0.5) s to twice that after the knockdown.
- **Never itself, never through the floor**: the line from grip to muzzle and the line of the shot must be clear, else
  it holds and looks again.
- **Multiplayer**: all on the server; no messages of its own. **Saves**: its fields are saved by name; the engine's aim
  state is asked for again every frame.

## Results

The tests' figures are in the log. One is still a rule: a long gun lying muzzle down is held back, as its line of fire
is blocked by the floor.

## Things learned

- `b3SphericalJoint_SetConeLimit` ignores anything over 90 degrees: a wider shoulder cone must be clamped to 90, or the
  arm keeps the rig's 40.
- The knockdown's stirring must leave the aimed arm's bones alone, or the wrist goes limp.
- A joint's motor left at speed 0 is a brake that beats its spring: the torso never left the floor until its motors were
  driven towards their targets.
- On its front the torso stays down and only the head lifts: the arch took the gun arm further off.

## 5. Try it

`vr_agrunt_ragfire` 1, the default (Combat > Armed Humanoids' AI Behaviour: Fire While Down), the tunables under
Debug > Tunables (search "Ragfire"), the checklist scene `agrunt_ragfire` (a revolver and a nail pistol grunt, a
shotgun enforcer, a rocket launcher grunt). Test: `vr_agrunt_test 237`.

Files: `Quake/game/vr_armedgrunt_ragfire.cpp` (the rules), `vr_armedgrunt_ragfire_test.cpp`, hooks in
`vr_armedgrunt.cpp` (`VR_AG_PropThink`, `VR_AG_ShootProp`, `VR_AG_DrawnMuzzle`), `vr_armedrepl.cpp`
(`VR_AGR_NativeShot`), `weapons.cpp` (`EnemyFireBullets`), the `ragdollaim` builtin; engine `vr_ragactive.cpp` (`Aim`,
`aimFrame`, `aim`; envFrame leaves the aimed arm), `vr_ragstruggle.cpp` (`shoulderReach`), `vr_box3d_knockdown.cpp`
(`ragdollAim`), `vr_builtins_ragdoll.inc`.

## 4e. Every gun, sooner, a roll to face you

The author (2026-12-02): "make it easier for armed humanoids that are knocked down to point their weapon at the player
and fire it when possible". Lying with you on its off-hand side it rolls about its spine to face you
(`vr_raggoals_roll`), never the way that takes its gun shoulder down; the gun goal stays within its shoulder's cone
(`vr_raggoals_gun_cone`). Test 248: 25 guns from 5 places each. A gun passes when it fires at 3 or more places, its
first shot's median is within 2 s, it fires once or more in 5 s, and its shots' median is within 10 degrees.

## 4f. The gun's lift and the roll

The gun goal once held the hand above the shoulder's line to you: that tilted long guns up by about 18 degrees, so
`vr_raggoals_gun_lift` is 0. The roll is a torque drive, at most the body's weight on 0.25 m; it used to set every
part's spin and fought the joints. Lying is judged by the spine, not by a floor probe.

## 4g. The swivel

With you within 70 degrees of its head's end its gun arm cannot come round: it swivels on the floor to put you out to
its side (`vr_raggoals_pivot`). Then all 25 guns of test 248 pass, the gun lying 3 degrees off you (median; 14 at the
90th percentile). `vr_agrunt_ragfire_guns` is a tunable, not a cvar: a test sets it through `qvr::settingByName`.

## 4h. It fires only a gun it holds, and always gets up

The author (2026-12-03): "a knocked-down grunt could not get up. I could not see any weapon in his hands, yet he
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
  kept down 40 s (shots before 6 s, none after, forced up).

## 4i. The arm aims without springs

The author (2026-12-04): "visually it seems like their hands and weapons are very springy". Box3D's joint spring damps
by its two bodies' own inertia, but the joint turns all that hangs below it (twice the inertia at the hand, 42 times at
the upper arm), so a damping ratio of 1 felt like 0.15 at the shoulder. What fixed it:

- `vr_raggoals_gun_damping` (1.2): the damping ratio as felt, corrected for that inertia; only the aim's goals use it.
- `vr_raggoals_gun_follow` (Hz): the gun goal's target follows you through a critically damped spring.
- `vr_agrunt_ragfire_corr` (1 a second): the learned aim correction no longer winds up while the arm swings round.
- `vr_raggoals_gun_gravity` 1: the arm carries its own weight.

Overshoot after you jump 60 degrees round it went from about 15 degrees to 3. Test 264 measures it;
`Misc/quakevr/ragspring_plot.py` plots its lines (`scratch2 1`). Left: the enforcer's arm still swings 2-4 degrees at
about 2.5 Hz, excited by the gun goal's motor (`vr_raggoals_gun_motor`): lower steadies it but it lags a walking player.

## Holder targeting and body clearance

A live player holding a limb takes priority over the previous enemy while the grip lasts. The ragdoll turns its free joints toward the holder and tucks its arm at close range. On the floor it can pivot when the target is beyond its feet as well as over its head. A missed window gets another aim check after 50 ms held or 100 ms down. The weapon still sets the interval between shots.

During aim, weapons with a collision box up to 16 units long retain contact along their full length. Longer guns keep the front half solid and allow the stock to settle against the shoulder. Before firing, the server checks the muzzle, the line back to the grip against major body parts, and the outgoing center ray after aim error against live body shapes. This uses physics hulls and does not guarantee mesh separation or test each pellet.

Try vr_scenario ragclear and pull the grunt over by a leg. Run raggrab_test.py with the fight case for the held-fire toggle, test 258 for owner clearance and tests 248 and 264 for grounded aim and tracking.

Test 237 also checks the nail-pistol grunt after a shove. It measures the centre of the skinned hand vertices and the fitted weapon box against the torso and pelvis at each physics pose. It fails if either centre stays over one unit inside for more than 250 ms or a case yields no samples. Use vr_scenario raghand for a manual check.

## 4j. Two shots from a pistol (groundshots, 2026-12-26)

The author: "grunts only have time to fire one single pistol shot, I think at least two would be nicer". Small changes, each measured alone on a
revolver grunt (`vr_agrunt_test 312`, 3 seeds, 144 falls; falls with two shots or more, hits a fall):

| added in turn | two shots | hits |
| --- | --- | --- |
| before | 56% | 0.69 |
| 1 unit of overlap (GUN_CLEARANCE.md) | 53% | 0.68 |
| turning 14% faster: `vr_raggoals_gun_plan_follow` 2.5, `_gun_time` 0.5, `_roll` and `_pivot` 2.85 | 62% | 0.77 |
| pistols fire 15% faster lying, the first shot as much sooner: `vr_agrunt_ragfire_pistol` 1.15 | 71% | 0.83 |
| ... and their owners stay down 12% longer: `vr_agrunt_ragfire_time` 1.12 (2.6 to 2.9 s) | 83% | 1.04 |

The nail pistol: 56% to 88%, 0.95 to 1.39 hits. The last two are for the revolver and the nail pistol alone. Other guns, before and now: the
shotgun 0.69 and 0.67, the nailgun 4.12 and 4.39, the super shotgun 0.70 and 0.82.
