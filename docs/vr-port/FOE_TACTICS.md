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

## Cover

`vr_foeai_cover.cpp`, test 321, scenes `foe_cover`, `foe_cover_pillar`, `foe_cover_reload`. Only a gun of shells, nails or cells,
never an ogre.

**The search.** Every 2 seconds or so with you in sight, 180 to 1200 units away (`vr_foeai_cover_chance`), a stage or two at
each step of its run: the nearest solid props in turn (not an explosive one), then what your sight
meets on its way to places beside it and behind it, 40 units apart: a pillar, a corner, a low wall. There the shadow's edge,
then the spot close behind. A spot will do when there is a way of at most 2.5 seconds
to it on the navmesh, room to stand, no line from your eyes to its crouched chest, and one from its gun to you: leaning out
round the edge, or standing up over the top. The nearest wins, a little by luck. At most 7 traces a step (a friend in your
line adds one or two); three stages a step while its gun is empty, at most 17.

**Behind it.** Down on one knee, leaning away from the edge, for `vr_foeai_cover_wait` seconds up to twice that; out, one shot or
two (a nailgun: bursts), down. Round a tall one it may go to the other edge next (`vr_foeai_cover_round`). It leaves when you see
it while it is down for 0.4 seconds (you went round it, the crate broke or was pushed), within `vr_foeai_cover_close` units of you,
for a grenade beside it, when it was out twice without a line to you, and after `vr_foeai_cover_for` seconds or so. Two never share
a spot; of those fighting you only `vr_foeai_cover_share` are in cover at a time (more by skill), never all.

**Reloading.** Its gun empty, it looks for cover at once, stepping back, for at most 0.7 seconds; goes there, loads on one knee,
fights on from there. None near: loaded where it stands, on one knee with you more than 320 units away.

`vr_agrunt_debug 1` says what it does, 3 why each spot would not do. Its eyes go out with its lean (`FollowEyes`).

## Looking at it

`vr_foeai_show` (Tunables > Combat > Foe Tactics - Stance > Show a Stance) holds every armed humanoid in one stance. Scenes:
`foe_stances`, `foe_stances_ad`, `foe_crouch`.

The older tests run with `vr_foeai 0` (`Misc/quakevr/test_baseline.cfg`): they are about what armed humanoids do without
the tactics. A tactic's own test or scene sets it to 1.
