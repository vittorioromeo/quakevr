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

## The ogre's charge

`vr_foeai_charge.cpp`, test 325 (`ogrecharge`), scene `foe_charge`. An armed ogre with a blade, a club or its saw in either hand, you in
sight between 170 and 500 units away on the same floor. A gun in front: it takes the blade first (`VR_AG_Swap`). Not again for 7 seconds or
so, less on the harder skills; one ogre at a time at the same player. The ogres without `.vr_ag` (id's own) don't.

1. **Wind-up** (0.45 s, times the skill's): it stands, leans back, its weapon over its head, and roars. It turns with you till 0.12 s before
   it goes: a step begun in time is a step out of its line.
2. **It goes** at 470 units a second where you were heading, bent forward, turning 10 degrees a second at most and not at all from 110 units
   on. Its run's frames go by the units it runs.
3. **It meets you** (38 units off its line at most): one hit, 1.2 times its weapon's own (`vr_agrunt_saw_dmg_ogre` or
   `VR_AG_WeaponBlowDmg`), dealt by its body; the blow on the move (`VR_FA_BlowBegin`) is only for the look (`.vr_ag_act_hit` 2). You slide 150
   units back and to the side you are on, lifted a little (`VR_EnemyShove_Push`: not with Enemy Shoves off).
4. **Parried** (`VR_Parry`, as any blow): it stops and reels for 1.2 s whatever its poise; you are pushed a quarter as far.
5. **Missed**: 110 units on, then 1.1 s with its weapon down, turning slowly. **A wall**: it runs into it and reels. A ledge: it stops.

Monsters in its way are shoved aside unhurt, props fly (`Clears`: one box traced every 0.1 s while it runs). Cost otherwise: nothing but
its dice, seven times a second; a charge that may begin costs five traces at most.

## Looking at it

`vr_foeai_show` (Tunables > Combat > Foe Tactics - Stance > Show a Stance) holds every armed humanoid in one stance. Scenes:
`foe_stances`, `foe_stances_ad`, `foe_crouch`, `foe_charge`.

The older tests run with `vr_foeai 0` (`Misc/quakevr/test_baseline.cfg`): they are about what armed humanoids do without
the tactics. A tactic's own test or scene sets it to 1.
