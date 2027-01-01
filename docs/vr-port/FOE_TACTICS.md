# Foe tactics

What armed humanoids, fiends and shamblers do beside walking up to you and attacking. Each tactic is a setting under
Combat > Foe Tactics (`vr_foeai_*`); `vr_foeai` is how often they use them (0: none of them, they fight as they used to).
Their numbers are tunables, Tunables > Combat > Foe Tactics.

## The parts

| Part | Where |
| --- | --- |
| The hooks, the stance asked for, the glide, the crouch in the open | `Quake/game/vr_foeai.cpp`, `decls/vr_foeai.h` |
| Off a grenade or a rocket | `vr_foeai_evade.cpp` |
| Cover, and the reload behind it | `vr_foeai_cover.cpp` |
| Blades: the lunge, the weave, the strike in passing, the jump slash | `vr_foeai_melee.cpp` |
| The ogre's charge | `vr_foeai_charge.cpp` |
| The stance's turns, shared by server and client | `Quake/vr/vr_agstance.hpp` |
| The stance's legs | `vr_aglegs.cpp` (`poseStance`), laid on the drawn rig by `legsOnRig` (`vr_rig2_game.cpp`) |

## The stance

A tactic never poses a bone. It asks for a stance and the engine does the rest:

| Field | What |
| --- | --- |
| `vr_fa_crouch` 0..1 | down on one knee, its weapon still on you |
| `vr_fa_lunge` 0..1 | a long split stride, the left foot ahead |
| `vr_fa_tuck` 0..1 | its legs drawn up: a leap, a roll |
| `vr_fa_lean` -1..1 | out to its right (-) or left (+), from the hips and the waist |
| `vr_fa_pitch` degrees | bent forward, or back (-): a charge, a wind-up |
| `vr_fa_roll_at`, `_for`, `_yaw` | a roll begun then, so long, that way (world yaw) |

The server follows each at its own rate (`agStanceSend`, `vr_builtins_agpose.inc`; where each is now: `vr_fa_crouch_n` and
so on), sends it at the end of the arm pose message and moves the held weapons as far as the chest goes, so a shot leaves
the drawn muzzle. The client bends the legs (feet on the traced floor), sways the body and turns the chest. Shots test the
drawn body in single player, so a crouched humanoid is a smaller target by itself. Its eyes come down too (`view_ofs`).

A stance costs nothing while it isn't used: no byte in the message, no work on the client.

## Moving

A monster thinks ten times a second. `VR_FA_Glide (g, way, speed, seconds)` moves it every server frame instead, by
`walkmove`: it stays on the floor, stops at walls and never leaves a ledge. `VR_FA_GlideFrame` says how the frame went.

One manoeuvre at a time (`.vr_fa_act`, `foeai::Act`): `VR_FA_Begin` and `VR_FA_End`. Its file's `..Frame` runs every server
frame, its `..Step` at each step of the run before anything else the armed humanoid would do. `VR_FA_Level` tells whether the
floor goes on to a place with nothing between. While a stance or a manoeuvre is on, no frame of the humanoid is skipped
(`VR_FA_Busy`), and a shot or a reload takes no step of its own (`VR_FA_Planted`).

## The crouch in the open

A gun of shells, nails or cells in its hands, you in sight between 190 and 1100 units away: every 2.5 seconds or so it may
go down on one knee (`vr_foeai_crouch_chance`), for `vr_foeai_crouch_for` seconds and up to twice that, 30 percent more
accurate. It gets up when you are within 130 units, when it hasn't seen you for 1.2 seconds, when it loses patience. Never an
ogre.

## Off a grenade or a rocket

The grenade and the rocket do the looking. A rocket tells the armed humanoids near its way once, as it is fired
(`VR_FA_RocketFlies`); a live grenade nobody holds tells those in reach ten times a second (`VR_FA_GrenadeLive`): one that
flies, those it will pass within 90 units; one that rolls, those its blast would reach. A humanoid that has found an enemy and sees
the thing in front of it, or hears a grenade within 150 units, may notice (`vr_foeai_evade_chance`, one luck for each
pair of them). It acts after its reaction time, shorter for a rocket and by skill. One from up close, or from behind, still
gets it.

What it does, by where the thing is by then (`Act`):

| What comes | What it does |
| --- | --- |
| a grenade | a roll of 170 units away from it; no room for one: a lunge of 95 |
| a grenade on the floor it can run clear of with 0.4 s to spare | runs out of its reach, then waits there, facing you, for the blast |
| a rocket that comes within 64 units of it, 0.2 s off or more | a roll across its way |
| a rocket nearer, or a near miss | a lunge to the side it is on already |
| an ogre, a grenade not its own side's that would take 0.3 of its health | a heavy step of 110 units, half the time, then 8 s none |

The way is the best of seven, by how far it ends from every live grenade about; it needs a level floor, no lava, no slime.
Nothing in reach will do: it stays. Its shot or its reload is broken off, as by pain. It never dodges while knocked down, in a tug of war,
after or taking a weapon, in pain or in the middle of a stroke. Ogres ignore rockets.

Cost: nothing while nothing flies. A grenade: one search ten times a second. To notice: one trace. To dodge: 18 traces at
worst, once a dodge.

Test 320 (`vr_foeai_evade_test.cpp`). Scenes: `foe_evade`, `foe_evade_ogres`.

## Looking at it

`vr_foeai_show` (Tunables > Combat > Foe Tactics - Stance > Show a Stance) holds every armed humanoid in one stance. Scenes:
`foe_stances`, `foe_stances_ad`, `foe_crouch`.

The older tests run with `vr_foeai 0` (`Misc/quakevr/test_baseline.cfg`): they are about what armed humanoids do without
the tactics. A tactic's own test or scene sets it to 1.
