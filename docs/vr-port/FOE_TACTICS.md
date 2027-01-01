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
| The shambler through a wall | `vr_foeai_breach.cpp` |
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

## The shambler through a wall

`vr_foeai_breach`, test 324, scenes `foe_breach` (a simple room) and `foe_breach_e3m4`. A shambler that hunts you and has had no way to
you on foot for 3 seconds (`vr_foeai_breach_wait`; a shut door or a raised lift stops it too) looks for a wall to break.

- **The search**, nine tries, one a step of its run: its own box (64 wide) along the straight way to you; from where its way ends
  towards you; from you outwards, eight ways. A wall counts when it is 1 to 64 units thick, the floors on both sides differ by a
  step at most, its body fits behind it, it can walk to it (900 units at most) and from behind it to you. Thin and near wins.
- **Never**: what is protected against your own rockets (`vr_geomod_protect`), sky, the map's shell, doors, lifts and other working
  brushes, within 64 units of a secret or an exit; with destruction or the weapons' damage to walls off; a fourth wall for one
  shambler, a seventh on one level; 8 seconds of rest after each.
- **The blows**: it walks there, roars for 0.9 s, then its own smash, 2 blows and one more for each 32 units of thickness. Each
  cuts a wider and deeper hole (`blastcarve::wound` with its own facets); the last one fits its body, flush with the floor. A
  blow that doesn't open the wall shakes dust off your side of it. Rubble hurts (6) right behind a wall that opens.
- **You reach each other first**: on its way, or while it roars, it lets go of the wall for its own attacks. A wall it has begun,
  it finishes.
- **It gives up** when no wall will do (again after 20 seconds, or when you are 192 units elsewhere), when it gets no nearer to
  the wall for 2 seconds (that place is not tried again), or when the wall holds.

The map's compiler fills hull 2 wherever no big monster could come from, such as a closed room. A shambler that wants in therefore
moves by a hull of its size made of the map's brushes (`.vr_fb_hull`, `monsterWidth` in `vr_hull.cpp`; made on the pool, the
search waits for it). The navmesh learns of the hole as of any other.

`vr_agrunt_debug 1` prints each phase, 2 each wall it tried and why not. `vr_foeai_hunt 1` sets every idle monster on you, for
scenes with a wall between. `vr_agcam_ent <number>` films any monster, out of your sight too.

## Looking at it

`vr_foeai_show` (Tunables > Combat > Foe Tactics - Stance > Show a Stance) holds every armed humanoid in one stance. Scenes:
`foe_stances`, `foe_stances_ad`, `foe_crouch`.

The older tests run with `vr_foeai 0` (`Misc/quakevr/test_baseline.cfg`): they are about what armed humanoids do without
the tactics. A tactic's own test or scene sets it to 1.
