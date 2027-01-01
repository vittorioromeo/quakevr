# Testing recipes (archive)

Grep-only reference: how to retest feature X, one `##` section a feature, then the test harness in full (the
`Harness:` sections at the end). The guide is [TESTING.md](../TESTING.md): where the two differ, the guide is right.
Not updated: a recipe may name old numbers or settings. A cvar named here that no longer exists is marked
"(retired cvar: <name>)". Round notes a recipe cites are in this folder.

## Index

- Stuck, unstick and stuck monsters: vr_stuck_info, vr_stuck_test, stuck monsters and stairs
- Climbing: plays, props, jump to a ledge, grab leniency, orientation, sliding, ledge map, lifts, sync
- Swimming: strokes against the palm, air supply, sounds, out of the water by hand
- Swimming tilt: the body's pitch (2026-11-06): the body's pitch in the water
- Stamina and tired arms: shaking arms, heavy hands, stamina for shoves and strikes
- Pain: hits knocking the hands: vr_debug_pain knocks
- Throwing: the release angle, a thrown axe's spin, sticking and throw grace: throw plays, spin, axe sticking, grace
- Fitted hands, the hand rig and hand calibration: grasp bench, controller preview, rig, Blender, calibration
- Anchors: points on the models' surfaces
- Map content seeds: vr_fresh_map_seeds
- Multiview twins: vr_multiview_check
- Smoother animations: r_lerpmodels 3 checks
- Allocations a frame, where: vr_alloc_sites
- The game's thread pool: vr_jobs_*
- Two-handed props: carrying a box with both hands, across a save
- Precise hit detection and held weapons against models: hit tests on models, vr_hitmodel_bench, model collide
- Shots pushing props, the player's hitbox and flung props: shotpush, vr_hull_hittest, flung props
- Blood on you and your gear: vr_wounds_*, a real chainsaw cut
- The ogres' chainsaw: impulses, fit, cord pull, start failures
- Mjolnir in water and prop size: impulse 153 / 215, vr_prop_size
- Dawn of the Machine: weapons, tests 1-14, the campaign route
- The crowbar: impulse 167, hotspots, parry pose
- Enemy guns: grunts' shotguns, enforcers' rifles, burst rifles
- Armed humanoids: drawn motion and posed shove: vr_rig2_motion_test, test 84
- Enemy shoves: grunt, enforcer, vore shoves; bloodless shoves; config 129
- Flatscreen play: hit feedback, two-hand, reload, move, slide, seated, crouch tests
- Grappling hook: mock hook, unreel, persistence, physical rope
- Leaning: vr_debug_lean, lean through stick turns
- Stray button presses at a load: wall buttons at a map load
- Body calibration: vr_bodycal, refit, body tracking
- VR Calibration: the hub's menu, wall buttons, menu path check
- Elbow tucked, arms options and holster limits: armsweep, a holster behind you
- Body collisions: vr_debug_body_collide, bench
- Arm IK: vr_debug_arm, elbow near the face
- Corpse collision and ragdolls: corpses, ragdolls, active ragdolls, hit reactions
- Limb gore: vr_limb_test
- Headshots, training dummies and dummy attacks: debug shots, vr_dummy_*
- Weapon posing mode: vr_pose, posing in a holster
- Rigid bodies, Box3D and the pool: vr_physics_*, multi-thread bench
- Physics props: pickups, phasing and standing on props: physics pickups, vr_physics_inside, vr_physics_player
- Debug views for the physics and the hands: wireframes, grab probes
- Grab reach from the fist: vr_debug_carry 2
- Holsters: tuning the body, guns in holsters, per-weapon holstered pose
- Weapon Offsets' pages: menu_vr 84..91
- Draw and holster blend: vr_debug_draw_blend, the config across a killed session
- Wounds, burns and wetness: vr_wounds_test, own arms close up
- Enemies hurt by liquids: slime, lava, vr_enemy_liquid_damage
- Flashlight: tuning zones, lit but not taken, flash_grab_test
- Wrist gadget: vr_gadget_info, fps
- Melee fixes: motion_synth takes, flashlight, gibs, axe on walls
- Deflection, grenades and ogre aim: impulse 246 / 247, catching, bashes
- Weight, heavy weapons and sticky grips: spring model, wrenched out, heavy handling, explosive boxes
- Wall torches: taking torches, lit again from flames
- Burning: vr_burn_test, crates and nails, pieces, heat haze
- Incandescent blades: hotblade_test, vr_hotblade_test
- Hands and weapons as bodies, pushes by mass: vr_debug_box3d, by-mass pushes
- Held weapons and props against the level: vr_debug_gun_wall, held props meeting
- Rocks and bricks, the firing range's prop area and .ent overrides: vr_debug_debris, vr_brick, external ents
- Held props' grips and Align Sights to My Aim: vr_sight_align, held grip modes
- Hand grenades: the pouch and shooting grenades: pouch take and throw, impulse 210, catch tests
- Hands, teleporters and climbing stamina: hands/gen.py plays, tele fixtures
- Hardcoded limits: vr_limits, stress tests
- The HUD in the headset, shimmer and menu sharpness: hudstyle, shimmer_test, vr_menu_resolution
- Profiler, Bullet Time and the spectator camera: vr_profile_*, spectator fx, paired renders
- Crash reports: vr_crash.cpp, vr_crash_test
- The Loading... crash and sound-off blind spots: loading_switch_test, vr_zone_threadcheck
- Menus: centring, scroll memory, shortcuts, flat menu: menu_vr pos / dump / ids / expect, flat mouse, quicksave, menu_pagereset_test.sh (Reset This Page and Changed Settings on the weapon and prop pages), menu_anchor_test.sh (another panel on the same page keeps its row through a rebuild), menu_changed_test.sh (a * and Changed Settings, Reset All: changed as the config counts it), menu_doom_test.sh (the Doom page's WAD rows after Search Again), menu_quick_test.sh (main menu rows flat/VR, the corner buttons' names, the scrollbar: width, track, hover/drag)
- Weapons through a save and a load: load_models_test.sh
- Playtest checklist: checklist.txt format, ticks, vr_checklist, folding
- Teleporter and melee regression fixtures (2026-10-04): start-room and melee fixtures
- Parry interrupts (2026-10-05): parry stagger and tests
- Immersive reloading (2026-10-07): reload_test.sh, pouch, magazines
- Put-away transition (2026-10-07): the transition
- Shotgun auto pump (2026-10-07): autopump_test.sh
- TAA's motion target through remade eye targets (2026-11-19): taa_attach_test.sh (Linux; vr_temporal_attachcheck)
- OpenXR runtime choice (2026-10-09): xr_runtime_test.sh, fakexr (Linux too), xr_session_test.sh (a session lost by return code, unpaced frames, the panel swapchain failing)
- Arcane Dimensions: soldiers' guns, upgrades per weapon, the gadget's AD page (2026-10-12): vr_ad_test, soldiers' guns, upgrades, the gadget page
- Piled-up decals: the mark limit a spot (2026-10-12): the mark limit a spot
- Judo throws, held throws and lifts with the mock hands (2026-10-13): held throws and lifts with the mock hands
- Closer to enemies: body inset and step in (2026-10-13): body inset, step in, voreshove
- Blade shapes and Edit Blade Shape (2026-10-23): Edit Blade Shape
- Ragdoll rigs: every seed table's model (2026-11-02): ad_rig_sweep
- The batched suites, proven again on next (2026-10-15): times and verdicts of the suites
- Harness: the long form of TESTING.md as it was on 2026-12-25

## Stuck, unstick and stuck monsters

Stuck (ROUND21.md, "Never stuck"): `vr_stuck_info` prints the player's server position (2 decimals), what its box is
in, the movers near it and how often `vr_unstick` freed it; `vr_stuck_test <x> <y> <z>` puts the player there as if it
had walked there (so Quake's return to the last free spot can't free it). `setpos` with angles turns noclip on: follow
it with `noclip`. The kit's `scratch/unstick/` has the checks (`button_ab.txt`, `door.txt`, `net_u0.txt`/`net_u1.txt`).
Stuck monsters and stairs (ROUND21.md, "Stuck on stairs, a fiend stuck on a bridge"): `vr_stuck_sink [edict] [depth]` sinks
the nearest live monster 24 units into the floor (`vr_unstick_monsters` frees it within `vr_unstick_monsters_time`;
`developer 1` prints it, `vr_stuck_info` counts it); `vr_stuck_trace <dx> <dy> <dz> [edict]` prints where the box stops,
the plane met and Quake's hull's answer; `vr_debug_walkmove 1` prints each walk move. Headless walking: `vr_mock_look 0 0;
wait5; setpos <x> <y> <z> 0 <yaw> 0; noclip; wait10; vr_mock_stick off 0 0.3` (the look first: set after setpos, the
heading came out either way). Expansion maps: `-ExtraArgs "-nomapindex -noaddons"` and `vr_campaign_native dopa|mg1`.

## Climbing

Climbing (ROUND21.md, "Climbing with both hands"): the mock's grip button does not press the grab. Script
`+graboff`/`-graboff` and `+grabmain`/`-grabmain` (in a `vr_mock_play` file: `<t> cmd +graboff`). Map `vrclimb` has a rung
wall (`setpos 71 0 24 0 0 0; noclip`, the second toggling setpos's noclip off) and a long ledge over a trench
(`setpos 78 176 24 0 0 0; noclip`). `python Misc/quakevr/climb/climb_plays.py ladder|ledge|mantle|e1m1` writes the
plays (hand over hand to the top, a two-hand hang and a shimmy with a fall, a mantle, and e1m1 from `setpos 250 2350
40`). With `vr_climb 1; vr_climb_debug 2`, `climb_trace qconsole.log` prints the body's move against the hands'
pull every frame and at every hand-off. `vr_climb_probe [yaw]` lists the holds ahead.
Climbing props (ROUND22.md, "Climbing props"): `bash Misc/quakevr/climb/prop_climb_test.sh <agent> [case ...]` (8 cases
on vrclimb's floor with the test crates `vr_test_spawn 120..124`: heavy, stack, side, light, close, knock, hang, off;
PASS/FAIL each). `vr_climb_debug 2` adds a `climbpull` line a frame per hand on a light prop, `vr_debug_box3d 2` the
force as Box3D applies it, `vr_climb_debug 4` why a mantle found no room.
Climbing, a jump to a ledge from against its wall (ROUND21.md, the section of that name): `python
Misc/quakevr/climb/climb_jump.py script <abs dir> [cvars]` (vrclimb's jump wall, 30 press times after a jump) then
`climb_jump.py table qconsole.log` (PASS: every press from 0 to 0.50 s takes the ledge; `vr_climb_air_grab_time 0`: about 5 of 30).

Climbing, hand placement and grab leniency (ROUND21.md, "Climbing: hand placement and grab leniency"):
`vr_fixed_frames 1` makes every frame 1/72 s of game time with a server frame, so a scripted climb logs the same
numbers every run (compare two settings' `climbtrace` lines with `diff`). `vr_climb_try <x> <y> <z> [off|main] [<vx>
<vy> <vz>]` prints what a grip at that world point would take (exact or lenient, the hold, its distance, the holds turned
down and why, the search's time) and takes nothing; `climb_leniency script` writes the
sweep (ledge, rungs, a wall, stairs, the thin wall with a ledge behind it at vrclimb's `setpos -270 -260 24 0 180 0`,
at leniencies 0 to 30 cm) and `climb_leniency table qconsole.log` tabulates it. `climb_reach script|table` is the leniency's acceptance table (ROUND21.md, "Climbing: the leniency is the one reach": the hand 0 to 20 cm from the ledge and rung 56, at 0, 6 and 15 cm; grab or not). Run climb plays each in its own game (mock poses carry over between plays). `climb_plays.py pressL<d>|pressR<d>`
grips d units in front of the ledge or rung 56 and pulls (a real lenient grab; `vr_climb_debug 3` also prints the
search's time, its traces and the drawn hand's ease; `vr_climb_try` ends with the lenient search's trace count, and the
table's last lines give the searches' median and worst times and traces; `vr_climb_debug 4` prints each mantle search's
traces and time, `climbcost` lines, or "no room (searched ... s ago)" while a search that found no room holds), `ledgehang|runghang` hang still for screenshots (`vr_mock_camera` for the
side view, `vr_mock_fingers main 1 1 1` for a gripping hand).
Climbing, hand orientation, staying attached, small ledges (ROUND21.md, the section of that name): `climb_plays.py`
`ledgeodd|rungodd` hang with the controllers turned oddly (the hand should face the hold whatever they do; Hold Rotation
Blend 1 is the old look), `push` (the ledge, `setpos 78 176 24 0 0 0`: both hands drawn in and pushed out three times,
then out past an arm's reach, then the off hand alone), `overtop` (the mantle's motion: at the ledge, at vrclimb's
narrow wall `setpos -218 -280 24 0 0 0`, which it should mantle onto, and at the ledge with no room on top `setpos -138
-280 24 0 0 0`, which it should hang on to), `ladderlean` (the ladder with the head leant in, as a player's is: the old
plays reach about 1 m from the shoulder, past a default arm, so run them with `vr_body_arm_length 2` to compare the
climbing with older logs). These lean the mock head in 0.28 m first (a `head` keyframe). `vr_climb_debug 2` adds a
`climbreach` line a frame (each hold's distance from its shoulder / how far it may be, "passive" for a hand that
doesn't pull, the owed motion, "noroom"), and at a grab its distance and the reach; `vr_climb_debug 3` the server's
estimated shoulders (`climbshoulder`) and the drawn arm's (`climbarm`, with the hold's distance from it). The mock
side camera for these: `vr_mock_camera 1.1 1.5 -0.45 5 90`.
Climbing, sliding along the wall (ROUND21.md, "Climbing: sliding along the wall; throw angle after calibration"):
`climb_plays.py shimmy[e1m1]<close|far>[_<drift cm>[_<wobble cm>]]` hangs from the ledge (vrclimb `setpos 78 176 24 0 0
0`; e1m1 `setpos 250 2350 40 0 0 0` with `nomonsters 1`, as a grunt walks into the hanging body), with the body drawn in
against the face (`close`) or pushed 12 cm off it (`far`), and shimmies 4 strokes each way (e1m1: 2), the hands
drifting in towards the chest and wobbling by that much over each 33 cm stroke; an `echo STROKE` / `STROKEEND` brackets
each push. `shimmy_stats <log>` prints each stroke's move along the ledge against the
pull (it should be 8.67 units, 100%), in/out, and the frames stuck.
Climbing, the ledge map (ROUND21.md, "Ledge map"): `vr_debug_ledges 1` draws the ledges within 512 units (`vr_debug_ledges
<n>`: n units): each lip a glowing line (green on the world, pink on a brush model: a plat, a train, a door), a tick out
every 8 units (yellow where the drop starts more than 2 units out: past a trim, a rung below), and the top's depth in
(grey; a short stub for a top deeper than 40 units). `vr_ledges` prints the map's ledges, samples, memory and build
time (`vr_ledges rebuild` makes them again: the build time without the load's other work); with `developer 1` or
`vr_climb_debug 1` the load prints the same line. `vr_climb_probe [yaw]` lists the ledges ahead (their ends, height
over the feet, way out, where the drop starts, the top's depth). `vr_climb_try` prints the hold as before; its counts
are now of ledges looked at ("points"), and it adds `covered` (no room over the hold, the drop gone, the top not
reached from the hand: another solid over it, a fence before it) and `hidden` (another ledge is taken there instead:
the near side of a thin wall, the rung above); its time is the whole query's. vrclimb's moving ledges (each started by
a trigger where the player stands, facing +x, 18 units from its face): the lift (func_train, `setpos -318 88 24 0 0 0`,
rising at 8 units a second as soon as you're there) and the plat (func_plat, `setpos -218 72 24 0 0 0`, lowered 40 at 24
units a second 3 s after); `climb_plays.py lift` (take the lift's lip as it rises, ride it, pull over its top at 4 s: a
mantle onto it moving), `liftride` (hang on; add `5.000 cmd vr_test_remove 10` to remove the lift, entity 10, under
the hands), `plat` (take the plat's lip, pull up a little, hang on while it is lowered: the body is carried into the
floor; with `vr_climb_mover_crush 1` the plat is blocked instead, hurts you 1 point and goes back up). With
`vr_climb_debug 2` the `climbtrace` lines show the body carried with the hold exactly (`want`/`moved` 0 while the
mover's push moves it).
Climbing, the hands in sync and floating platforms (ROUND21.md, "Climbing: the hands in sync past the reach; floating
platforms"): `climb_plays.py overreach<hands>_<metres>` (the long ledge, `setpos 78 176 24 0 0 0; noclip`: 1 the main
hand, 2 both, 3 both holding and the main alone sweeping; the hands swept along the lip and back each way, `echo REACH
<phase>` at each end); `vr_climb_debug 2`'s `climbreach` lines end with `sync` (each controller's drift from its drawn
hand since it took hold, and the vectors). `vr_climb_slide 0` for the old behaviour. `climb_plays.py
float_<dist>_<below>[_<sink cm>]`: vrclimb's floating platforms (`setpos -236|-56 <400 - dist> <72 - below> 0 90 0`
with no `noclip` after it: the play turns it off as it grabs), the lip `dist` ahead (negative: the body under the
platform), grab, sink (or pull up, negative), push out 0.8 m, push down; `echo FLOAT <phase>`. Keep the box out of the
platform at the start (under the thin slab: `below` at least 65). `vr_climb_overhang_stretch 0` for the old behaviour.

## Swimming

Swimming (ROUND21.md, "Swimming: air supply; strokes against the palm"): `python Misc/quakevr/swim/swim_plays.py`
writes `vr_mock_play` files: `strokes_main.txt` / `strokes_off.txt` (one stroke per case from rest: a palm-first pull,
a backhand, back-first sweeps square and at 45 degrees, an edge-first slice, a palm-first sweep; each announced by an
`echo STROKE`), `cycle_edge.txt` / `cycle_backhand.txt` (6 s of hands in turn, `viewpos` at the start and the end),
`intent.txt` (a pull after a backhand) and `air.txt` (under water at Air Supply 1, 1.5, 2, 3). The pool: `map
vrfiringrange; sv_gravity 0; setpos 612 474 -180 0 0 0; noclip` (370 for the cycles, which swim towards +x), and
`vr_swim_stick_speed 0.001; vr_mock_stick off 0 1` so that SV_WaterMove's idle sink (60 units a second, with no
stick) does not take you out of the pool's bottom: the player falls through it (below -360, anywhere in it).
`vr_swim_debug 1` prints each stroke. Mock hand poses: pitch -20 points the hand down (Gun Angle 70); yaw 90 (main)
or -90 (off) turns the palm back towards the body. For the air, nothing prints a drowning hit: add a temporary
`bprint` after `T_Damage` in `WaterMove` for the run (as for ROUND21.md's table).
Swimming sounds (ROUND21.md, "Swimming strokes sound as water, not as slaps"): `bash
Misc/quakevr/swim/swim_sound_test.sh <agent>` (strokes heard per hand, no slap or whoosh under water, a punch still
counts, the strokes' pitch with their speed; `developer 2` prints each `VR water sound` with its volume and pitch).
Out of the water by hand (ROUND21.md, "Out of the water by hand; ..."): `vr_campaign_native mg3; vr_climb 1; map map1`, `setpos 64
1000 -160 0 90 0; noclip`, `+jump` (stays at the surface) and `vr_mock_stick off 0 1` for 120 frames: `vr_water_jump 1` lifts you
onto the lip (z -104), 0 leaves you in the water at y 1080 (but with `vr_climb 0`: Quake's lift). `developer 1` prints
`waterjump:` lines; a play gripping at hy 1.32, fwd -0.67 and pulling down mantles out.

## Swimming tilt: the body's pitch (2026-11-06)

`vr_body_pitch_test` (console, any map): the body pitch's angle states through its ease and the swimming source at 72
frames a second (dry, waterlevel 2, under, by a ledge, holding on, on the bottom, off, out again, bobbing in and out
every half second), every frame's step within the spring's fastest, the first frame after a change under 0.25 degrees:
`body_pitch_test: 22 passed, 0 failed` (`-QuitOn "body_pitch_test: [0-9]+ passed"`). In the game:
`swimtilt_test`: vrfiringrange's pool with the mock headset, then `-flatscreenmode`, the
body shown from its left (`vr_body_debug 3`): dry 0, 12 frames under easing in, 45 swimming, straightening under the exit
ledge, upright at the surface and on Quake's water jump out (12 checks; the screenshots composed into
`scratch/swimtilt_vr.png` and `swimtilt_flat.png`). Note: `setpos` turns noclip on (no water level updates there): follow
it with `noclip` to turn it off; `cl_upspeed 1; +moveup` keeps him from sinking. `vr_body_pitch <range>` also prints the
nearest ledge out of the water within the range (finding test spots).

## Stamina and tired arms

Stamina and tired arms (ROUND21.md, "Tired arms: shaking and heavy hands"): `vr_stamina_set <0..1>` puts the game's
stamina there, `vr_debug_stamina_hold 1` keeps it; `vr_debug_fatigue 1|2` prints the shake (2: each frame's aim,
muzzle and drawn weapon, `fatigueaim`); `vr_fatigue_shake_always 1` shakes off a hold too.

Stamina for shoves and strikes (ROUND21.md): `setpos 221.2 -656.7 41 0 180 0` (the dummy 0.95 m ahead), the takes
from `motion_synth.py <palm_shove_2h | punch_straight | slash_horizontal_rtl> --distance 0.95 --mock` played with
`vr_mock_play` one after another (an empty main hand: `vr_weapon_grip_mode 1; impulse 150`; a fist: `+grabright;
vr_mock_fingers main 1 1; vr_mock_button main grip 1`); end each take with a slow return to its first pose, or the
jump back reads as a second blow. `developer 1` prints `stamina: 60 of 100 left (a shove, two hands, -20)`, `: short,
paid 4.0` and `stamina: the blow deals x0.75`, `bash hit: <monster>, <damage>, knocked back at <u/s>, staggered <s>`;
the dummy's readout adds `exhausted x0.50`. `vr_gadget_screen_dump <name>` saves the gadget screen. Dummy attacks

## Pain: hits knocking the hands

Hits knocking the hands (ROUND21.md, "Pain feedback: hits knock the hands"): `vr_pain_test <damage> [degrees | none]`
hits you from that far left of ahead (no damage; Debug > Getting Hit); `vr_debug_pain 1` prints each hit (`painhit`) and
each frame's knock (`painknock`, cm along the body); with `vr_debug_fatigue 2` the muzzle stays put while the drawn
weapon moves. A grunt on your left: `map e1m1; god; vr_test_spawn 0; vr_test_spawn_dist 150; impulse 241; wait2;
setpos 480 -352 88 0 0 0`.

## Throwing: the release angle, a thrown axe's spin, sticking and throw grace

Throwing, the release angle (the same section): `python Misc/quakevr/throw_plays.py [--gunangle 70] [--out throws.txt]`
writes a `vr_mock_play` file of four main-hand throws (an overarm throw with a wrist flick, an underarm lob, a straight
push, an overarm throw with a still wrist), each announced by `echo THROW <name> <meant elevation>` and let go with
`-grabmain` at its release; play it with `vr_debug_throw 2; vr_mock_grip_velocity 1` (the grip's velocity, as a Touch
controller in the headset reports it) and read each `throw main:` line's direction (elevation `atan2(z, hypot(x, y))`).
Print the hand settings in the same script (`vr_gunangle; vr_gunyaw; vr_handcal_x; ...`): the throws must not change
with them. `python Misc/quakevr/throw_calibration.py <takes folder>` models the release estimate of the code before the
fix on recorded takes (the old and the new hand settings, each term alone) and prints the elevation and speed changes
per take and per kind.

A thrown axe's spin (ROUND21.md, "A thrown axe's spin: the runtime's angular velocity frame"): `bash
Misc/quakevr/throw_spin_test.sh <agent>` flicks an upright axe facing three ways in the play space, with the runtime's
angular velocity in the world and (`vr_mock_angvel_local 1`, as Virtual Desktop) in the controller's frame, before and
after (`vr_throw_spin_from_pose`); each `thrown spin:` line (developer 1) says how far the spin is off end over end.

Thrown axes sticking (ROUND21.md, "Thrown axes: the blade decides"): `bash Misc/quakevr/axe_stick_rates.sh <agent>
<out dir> ["extra cmds"]` throws 60 synthetic hand throws of each kind (`vr_test_axe` 4 overhand, 5 sidearm, 6 sloppy, 8
upright, 9 knife-style, 10 spear-like, 11 flat, 12 handle first) at vrfiringrange's target wall and prints each kind's
stick rate (about 2.5 minutes a kind); `vr_debug_axestick 1` says what part of the axe went in first.

Throw grace (ROUND21.md, "Throws leave the hand clean"): `throw_grace_test` throws a weapon
and props with `vr_box3d_throw_grace` 0 and 0.2 and lets a gib go on the palm; `vr_debug_box3d 1` prints each throw
and its velocity and spin change by the grace's end.

## Fitted hands, the hand rig and hand calibration

Fitted hands (round 21): `impulse 252` puts a gib or a head (nine kinds in turn) in the empty off hand; `impulse 253`
prints the held weapons' hotspots through the QC query; `vr_show_weapon_hotspots 1` marks them.

Fitted hands, second pass: `vr_grasp_bench [n]` times each hand's grasp solve on what it holds (the first solve, and
again n times: min, median, max in microseconds; the first is a real one, not a remembered one: afresh solves with the
same inputs are remembered since 2026-09-30, and `vr_debug_grasp 1` then prints them at under a microsecond); `vr_debug_grasp_trace 3` writes both hands' joints, solves and drift
every frame to `grasp_trace.txt`; `vr_grasp_spheres` prints the hand's collision spheres; `vr_debug_carry 1` shows the
carry reach test (the thing's box, its nearest surface point, the reach); `vr_weapon_hotspot_here <n> [type]
[main|off]` puts hotspot n where the other hand is. `vr_profile` has scopes for each hand's update (`hand`, `rig hand`,
`grasp solve`, `hand walls`, `hand collide`). `vr_grasp_sweep [runs]` solves each hand's grasp every way (8 kinds at 7
places in the hand, the held weapon at its resting place: the same inputs every run), prints each result to the last bit
(`Misc/quakevr/grasp_compare.py a.txt b.txt` compares two runs: the largest curl difference), checks each against the
same solve on one thread, and times the afresh solve on the thread pool and on one thread.

Fitted hands, third pass: `vr_show_controller 1` draws each controller as tracked (before any offset), and
`vr_show_controller_laser 1` the controller's aim (white), the weapon's shots (red) and its barrel (green);
`vr_aim_check` prints those angles between them, their pitches and the wrist's bend (`aim_check:` lines), and the shot,
barrel and sight line in the frame of the hand the gun was drawn from (rigid: the same at any roll;
`bash Misc/quakevr/rollaim_test.sh <agent>` checks it across rolls and pitches, "rollaim: N passed, M failed");
`vr_hand_check` prints each hand's aim, drawn weapon and drawn hand against the controller's grip pose (Show
Controller's ghost's), `bash Misc/quakevr/handroll_test.sh <agent>` checks them rigid across rolls and pitches with a
nonzero calibration, guns and melee weapons in both hands ("handroll: N passed, M failed");
`vr_dumpview` prints each hand's place, angles, controller and drawn palm to four decimals; `vr_debug_grasp 1` says
where the held thing is in the hand and whether it was solved afresh at rest. The tuning keys are per weapon:
`vr_wofs_whole_*`, `vr_wofs_hand_only_*`, `vr_wofs_overlap`, `vr_wofs_fgr_manual`, `vr_wofs_fgr_curl_*`,
`vr_wofs_fgr_thumb_across`, and per hotspot `vr_wofs_hsN_overlap`, `_vx/vy/vz/vpitch/vyaw/vroll`, `_manual`,
`_curl_*`, `_thumb_across`.
Hands remodelled (ROUND21.md): `python Misc/quakevr/make_hand_rig.py` regenerates the jointed hand (its mesh, rig,
skins and `vr_handrig_data.inc`; rebuild the engine after it); `vr_grasp_spheres` lists the grasp solver's spheres and
`vr_debug_hand_bones 1` draws them with the joints.
Hand editable in Blender (ROUND21.md, HANDS_IN_BLENDER.md): the rig is read from `progs/hand_rig.md5mesh`;
`vr_hand_reload` reads it again (a file it can't use is refused with the reason, the hand kept), `vr_hand_rig_info`
says where the rig came from and whether it is the compiled one bit for bit (it is, with the shipped files).

`vr_wofs_shot_pitch_NN` / `_shot_yaw_NN` turn a

weapon's shots; `vr_show_controller_x/y/z/pitch/yaw/roll` (and `_off_own`, `_off_*`) move the controller
preview; `vr_dumpview` prints each grip and its distance from the tracked pose (10.2 cm with
`vr_controller_legacy_pose 1`).

Hand calibration (ROUND21.md, "Hand calibration"): `vr_handcal_x/_y/_z` (cm along the controller's grip axes) and
`vr_handcal_roll` move and roll the main hand on its controller (`vr_handcal_off_*` the off hand's, or
`vr_handcal_off_mirror 1` the main hand's mirrored); `vr_handcal_match` is Match Controller Preview; `developer 3`
prints the melee's grip, far end and wrist as the server has them (`melee trace:`).

## Anchors

Anchors (ROUND22.md, "Anchors are points on the models' surfaces"): `vr_anchor_where` (Debug > Reports > Weapon Anchors)
prints the held weapons' muzzle, ammo button and screen, magazine and well, in the world and in the gun's own frame;
`vr_anchor_info <model> <anchor>` where an anchor binds, `vr_anchor_nearest <model> x y z` the anchor of the nearest
surface point. `Misc/quakevr/anchors.py` (py 3.13: numpy): `selftest` every anchor on its model renumbered, `check
<model> [old]` a model edit, `point <model> <vertex>` a vertex's anchor. ROUND22.md, "Anchors without vertex indices"
has the probe that dumps every anchor in every pose of its model (base against branch: 0.00000). With
`vr_fixed_frames 1`, `sv_random_seed`, `vr_particle_seed`, a firing scene's `vr_anchor_where` lines are the same every
run (A/B between builds). `vr_motion_header_check` (in `selfchecks_test.sh`): the weapon anchors through a motion
take's header and back, and an old take's vertex index to the default (PASS/FAIL).

## Map content seeds

Map content seeds (ROUND24.md, "Fresh map seeds"): `vr_fresh_map_seeds` (default 1) deals the crates, rocks, armed
replacements and their armour anew at each new start of a map, but never in a test session (`vr_backend mock`) or a
test's seeded load: the tests keep the map name's content whatever their config. `vr_map_seed N` before a `map` fixes
it (`-1`: a fresh one under the mock too); `vr_map_seed_info` prints the one in play; `vr_agrunt_test 73` prints the
map's `loadouts hash`.

## Multiview twins

Multiview twins (STEREO_LOG.md, "Multiview-ready: the check"): `vr_multiview_check` builds every graphics program's
single-pass stereo twin and ends on `vr_multiview_check: N passed, M failed` (a FAIL line for each twin that does not
build and is not on its allow-list). `selfchecks_test.sh` runs it last, its run ending on that verdict; alone:
`run.sh <agent> -Script "map e1m1;wait30;vr_multiview_check;toggleconsole;quit" -Filter "^vr_multiview_check" -QuitOn
"vr_multiview_check: [0-9]+ passed"`. Run it after touching a shader or gl_shaders.c.

## Smoother animations

Smoother animations (r_lerpmodels 3; ROUND22.md, "Smoother animations"): `bash Misc/quakevr/animsmooth_test.sh <agent>`
(`vr_anim_smooth_check`'s keys, a grunt drawn smoothed with limbs swung, `vr_anim_smooth_trace`, the pin off after a
map change). Debug > Reports has the commands (check, info, trace, pin).

## Allocations a frame, where

Allocations a frame, where (ROUND21.md, "Zancle follow-ups"): `vr_alloc_sites [frames] [lines]` traces the main thread's C++
allocations over the next frames (300) and prints the places that made them, the commonest first (a frame's, the
place, its caller); Debug > Profiling and Memory > Allocation Sites. The profiler's "allocations" says how many.

## The game's thread pool

The game's thread pool (`vr_jobs.hpp`, ROUND21.md "The game's thread pool"): `vr_jobs_test` runs its self-test (14
checks, under a second), `vr_jobs_info` prints its workers and counts, `vr_jobs_sites [reset]` each shared-out loop's
calls, splits, items, chunks by the caller and the helpers and the caller's time a call (ROUND21.md "parallelFor
sites"), `vr_jobs_bench [reps]` a small loop split against the caller alone, `vr_jobs_parallel 0` makes every shared-out loop
run on its caller (the same results: to compare), `vr_jobs_threads <n>` / `-jobs <n>` set its workers (Debug >
Profiling and Memory > Threads). With `developer 1` the liquids' volume, the decal atlas and each occlusion bake print a
hash of what they made (the same whatever the threads).

## Two-handed props

Two-handed props: `vr_rigid_place item_health main 0 3 0` with `+grabright; vr_mock_button main grip 1` puts a health
box in the main hand; move the off hand to its other side (`vr_mock_hand off -0.19 1.30 -0.45 0 0 0` with the main
at `0.10 1.30 -0.45`) and press its grip: `carry: both hands` (developer 1). `vr_debug_carry 2` writes the object and
both hands every frame to `carry_trace.txt` (and prints the second hand's reach test); `vr_debug_throw 1` prints
`throw both hands (...)`. `vr_mock_play` keyframes move both hands with their velocities (throws, turns).
Put the off hand out of the way first (`vr_mock_hand off -0.35 1.1 -0.2 0 0 0`): at its default pose it touches the
box before the main hand (no `carry: taken`, and the box drops). Carrying across a save (round 21):
`save c1; wait10; load c1; wait60; screenshot`; the box should still be in the hand(s).

## Precise hit detection and held weapons against models

Precise hit detection (ROUND21.md, "Precise hit detection (models, not boxes)"; always on since 2026-11-02),
`vr_hit_tolerance_guns|grapple|melee|thrown <units>`; `vr_debug_hits 1` draws and prints each hit (`hit model: ...`),
`2` also the moves through a box that missed its model. Tests (single player, at the monster spawned last with `impulse
241`): `impulse 238` prints `hittest` lines, models (rays through the box's
corner columns and its middle, the hook's, melee segments, thrown boxes; 24 rays at the head and at the chest with their
regions; `developer 2` adds each head ray's distance from the head sphere; removes the monster); `impulse 237` / `236` /
`234` fire one nail / rocket / hook-class nail through the next corner column (then the middle; the target takes no
damage), `impulse 235` says what it touched. `vr_hitmodel_bench [rays] [tolerance] [newest]` fires random rays at each
monster's box: the share that meets the model, each test's cost, how far the model reaches out of its box;
`vr_hitmodel_stats [reset]` the tests so far. The archived melee takes: the kit's `eval.sh`.
Held weapons against models (round 21): `vr_debug_model_collide 1` prints each hand's push, `2` draws the rays;
`vr_model_collide_bench [n] [list]` times the test, `vr_model_collide_bench probe` lists the model triangles a ray along

the view goes in and out by.

## Shots pushing props, the player's hitbox and flung props

Shots pushing props (ROUND21.md, "Shots push props"): `shotpush_test <worktree> [sg ssg ng sng lg]` prints how far each weapon moves a health box and an explosive box; `vr_debug_shots 1` with `developer 1` prints each push.

The player's hitbox (HULLS.md; ROUND21.md, "Player hitbox defaults"): `vr_hull_hittest [distance] [spread]` counts grunt-like shots hitting you at Width Shots Hit (`vr_hull_hit_width`); `Misc/quakevr/hullhit/`'s `hit_test.sh <worktree> [frames] ["kind:dist ..."] ["widths"]` (monsters left to attack you on e1m1, the health lost), `ogre_test` and `splash_test` (an ogre's grenades, direct and passing beside you), `walk_test.sh` (random walks with the defaults). `vr_test_remove <n>` removes entity n as QC's `remove()` would (a slot to reuse; ROUND21.md, "Performance fixes

(review, 2026-09-28)"). `impulse 241` puts a monster (`vr_test_spawn`: the firing range dispenser's numbers) or a
box (100 health, 101 shells, 102 an explosive box, 103 a small one, 104 an explosive box that never blows up) `vr_test_spawn_dist` units ahead
(`vr_test_spawn_dead 1`: a corpse; `2`: gibbed, its head left lying: the flies' test, `flies_test <worktree> [runs]`, ROUND21.md, "Flies round a severed head"); `impulse 232` flings the loose prop nearest you at the nearest monster
(`vr_test_fling_speed` m/s; `vr_test_fling_at 1` at you, `vr_test_fling_away 1` away from inside its box: ROUND21.md,
"Flung props: settings, and never you");

Flung props (ROUND21.md, "Hand grenades: unarmed look; flung props hit as thrown ones"): from `setpos 300 -440 45 0 180 0`,
a grunt at `vr_test_spawn 0; vr_test_spawn_dist 200; impulse 241`, `vr_physics_spawn item_health 40 40`, then
`vr_rigid_place item_health 220 -440 50 0 0 0 -600 0 0` flings it at the grunt; `developer 1` prints `prop: flung ...`.

## Blood on you and your gear

Blood on you and your gear (ROUND21.md, "Blood on you, your weapons and props"): `vr_gore_spatter_test blow|saw|shot|gib [distance]`
throws a blow's, a cut's, a close shot's or a gib's blood onto you and what the main hand holds; `vr_gore_spatter_test arm [main|off] [count]` bleeding marks on one forearm alone (the mirroring check, chunky or fine: none on the other arm; `vr_wounds_dump` writes your body's two layers, `_right` the right side's); `vr_gore_spatter_test prop` a blow on the held prop's side facing you (`vr_test_spawn_hold 1` with `+grabmain` held puts `vr_test_spawn`'s box or crate into the main hand: ROUND21.md, "Blood on every prop you hold"); `propblow` the held thing swung away from you (the far side takes it; a box lists its six sides); `holster <0..5>` blood just out from a holster's weapon; `burst [distance] [size]` a gibbing ahead onto what lies near (ROUND21.md, "Blood on holstered weapons, on things lying near"); `vr_gore_hands_info` counts
each hand's, the body's and your gear's blood (texels); `vr_wounds_debug 1` prints spatters, gib strikes and the gear's
moves; `vr_wounds_debug 4` each bloody weapon drawn, once a frame, with its blood or `blood none` (the parts drawn in
its place too: the auto pump's, the open super shotgun's, an ammo switch's outgoing model; ROUND21.md, "A weapon's
blood through its animations"). A real chainsaw cut: firing range, `vr_weapon_grip_mode 1; impulse 164; vr_test_spawn 3; impulse 241; impulse 230;
vr_mock_hand main 0.0 1.1 -0.62 70 0 0; +attack` (a shambler: about six cuts a second); a gibbing next to you:
`vr_test_spawn 0; vr_test_spawn_dist 16; vr_test_spawn_dead 2; impulse 241`; hands held where the eyeshots show their
backs and forearms: `vr_mock_look 50 0; vr_mock_hand off -0.18 1.05 -0.45 20 0 0; vr_mock_hand main 0.18 1.05 -0.45 20 0 0`.

## The ogres' chainsaw

The ogres' chainsaw (ROUND21.md, "The ogres' chainsaw"): `impulse 164` puts a full one in the main hand (with
`vr_weapon_grip_mode 1`), `impulse 229` takes the one lying nearest into an empty hand, `impulse 227` leaves 5% fuel,
`impulse 228` prints fuel, engine, chain and cord. `vr_chainsaw_fit` prints where the off hand's fist must move (metres,
as `vr_mock_hand`) for the cord's handle and each hotspot (two, both on the front handle: Debug > Tests > Chainsaw Fit); with the main hand at `0.2 1.2 -0.35 70 0 0` the handle is
at `vr_mock_hand off 0.115 1.28 -0.556 0 0 0`. `Misc/quakevr/chainsaw_pull.mock` (copy it into `quakevr/motions/`, a
path the game opens: `vr_mock_play quakevr/motions/chainsaw_pull.mock`) grips there and pulls slowly, then fast, then again;
`impulse 230` starts the chainsaws in your hands without the cord, `impulse 220` drops them (running: they run on, smoking and shaking about); `vr_test_spawn 105` (an ogre's head) and
`106` (a gib) with `impulse 241` put one on the floor ahead (cut tests). `vr_chainsaw_start_chance 1` makes a good pull always start it, `vr_debug_chainsaw 1` prints the cord and the cuts (and a zombie's `zombie cut <sum> of <need>`, the empty trigger's
`empty click at <time>`). A zombie (`vr_test_spawn 2`) is cut with the main hand at `0.0 1.1 -0.9 70 0 0` (the bar level
at chest height), and lying down at `0.0 0.5 -1.1 55 0 0`. Don't
set `vr_mock_fingers off` before the grip: its grip value presses the grip where the hand is. `r_fullbright 1` lights e1m1's
dark corridor for screenshots.
The chainsaw's first pulls of a start always fail (`vr_chainsaw_fail_pulls_min`/`_max`, 1-2): set both to 0 for a test

where the first good pull may start it.

## Mjolnir in water and prop size

Mjolnir in water (ROUND21.md, "Prop size; Mjolnir in water; chainsaw pulls;

defaults"): `impulse 153` with `vr_weapon_grip_mode 1`, then `impulse 215` strikes its lightning (15 cells) as a blow
does. Prop size: `vr_prop_size_NN` (the prop's slot; `vr_prop_id_NN <model>` gives a free one to a model), then
`vr_debug_box3d 1; vr_physics_list <classname>` prints `size x`, the body's box, the entity box and the drawn scale.

## Dawn of the Machine

Dawn of the Machine's weapons (ROUND21.md, "Dawn of the Machine (MG3): weapons"; any campaign with the owned MG3
data): `impulse 168` puts the Super Axe in the main hand (188: the off hand), `vr_mg3_wtest` 1 reports (data, hands,
holsters, cells, the burst chain), 2 checks its blows and burst on spawned ogres and a zombie (a few seconds; 19
checks), 3 its pickup (hold the grip: `+grabright; vr_mock_button main grip 1`), 4 MG3 map2's own (`vr_campaign_native
mg3; map map2`), 5 puts one in the main hand and holster 0 for changelevel/save checks, 6 checks every axe button of
an MG3 map (map6/7/8, secret5: shots and blasts leave them shut, each blow kind opens one), 7 stands you before the
nearest closed axe button (then a real punch: `vr_motion_play punch_straight noplace yaw <your yaw>`), 8 says whether
it opened, 9 the laser cannon's bolt damage (15/20 in campaign 5, else 18/25) and bounces off the floor, 10 takes the
nearest `weapon_laser_gun`, 11 sets both bloody bits (any campaign), 12 reports them, 13 takes the map's bloody
shotguns (none: two spawned ahead), 14 sets the Bloody Nightmare new-game flag (then `changelevel`), 15 clears the
bits (`vr_debug_shots 1`: the bloody super shotgun's 28 pellets); developer 1 prints `superaxe:` and `bloody:`
lines (each blow, each burst). Real swings: `motion_synth.py slash_horizontal_rtl --weapon superaxe --distance 0.85`.
`vr_anchor_nearest owned/mg3/progs/v_hammer.mdl x y z` finds its anchors; `Misc/quakevr/fit_superaxe.py` its fit.
Dawn of the Machine's whole campaign (M3-29; EXPANSIONS.md, "Dawn of the Machine route sweep"): `bash
Misc/quakevr/mg3_route_test.sh <agent> [main] [bn] [exits]` (about 9 min for all three; logs `scratch/mg3route_<leg>.log`
and `.check`): the entity checker, the language gate, then the normal game start -> credits with a save, load and real
death in every first visit (main), Bloody Nightmare's two endings (bn) and every exit of the 20 playable BSPs (exits).
`vr_mg3_test 31` is its carry report (Debug > Tests > Dawn of the Machine Tests > Route Carry Report), 32 seeds hands,
holsters and masks, 36 gives the four runes, 100 + 2 m + n walks into the exit to map m (`mg3_route_test.py MAPS`).

## The crowbar

The crowbar (ROUND21.md, "The crowbar"): `impulse 167` puts one in the main hand (187: the off hand; hold the grip:
`+grabright; vr_mock_button main grip 1`, or `vr_weapon_grip_mode 1`), `impulse 217` drops one 48 units ahead, `216`
takes the one lying nearest into an empty hand (the grip held), `218` prints each lying about and whether your hands
hold one. `vr_hotspot_fit` (any weapon in the main hand) prints where the hand and the fist are on its model and where
the off hand must move to take each hotspot, in `vr_mock_hand` metres (with the main hand at `0.15 1.2 -0.45 -20 0 0`
and the off hand at `-0.1 1.0 -0.3`, the grip below the hand is at `vr_mock_hand off 0.142 1.25 -0.36`, the bar
from `0.135 1.17 -0.56` to `0.13 1.113 -0.70`); `vr_debug_2h_grip 1` prints each grip taken ("took the grip below the
hand", "took the blade"), 2 also how far along the bar the other hand holds it. Synthetic swings: `motion_synth.py
slash_horizontal_rtl --weapon crowbar --distance 0.85` (the sword presets, the crowbar in hand; it is shorter: stand
closer), played with `vr_motion_play <take>` in the firing range (`developer 1`: "Dummy: 23.6 damage - melee: Crowbar,
strike (horizontal) with the bar"). Parry (`vr_parry_test_guard 1`: a test about what a parry does, not which pose: a monster's own blow read by the guard, not its line): `god; notarget`, the crowbar held level across (`vr_mock_hand main 0.15 1.35
-0.35 0 90 0`), `impulse 248` (a knight ahead), `impulse 242` (it strikes): "parry: monster_knight with hand 1".
`Misc/quakevr/make_crowbar.py` makes the model (then `bake_normals.py v_crowbar.mdl`).

## Enemy guns

Enemy guns (ROUND21.md, "Enemy weapons: the grunts' shotguns and the enforcers' laser rifles"): `impulse 165` puts a
full grunt's shotgun in the main hand, `166` an enforcer's rifle (`185`, `186`: the off hand; with `vr_weapon_grip_mode 1`,
or the mock's grip held, else it drops at once), `impulse 212` takes the one lying nearest into an empty hand, `213`
prints each in your hands with its ammo and your shell and cell pools, `214` leaves one shot. `vr_test_spawn 0` (a grunt)
or `8` (an enforcer) with `vr_test_spawn_dead 1` and `impulse 241` drops one (`developer 1` prints "the shotgun (86
vertices) hidden in 21 death frames", "the laser rifle (58 vertices) hidden in 25 death frames"); `vr_debug_shots 1`
prints each shot ("grunt's shotgun fired: hand 1, 9 left") and each empty click. Level mock hands for aimed shots:
`vr_mock_hand main 0.25 1.20 -0.40 70 0 0`. The grunts' burst rifles and the rifle's lasers (ROUND21.md, "The grunts' burst rifles; the enforcer rifle's faster lasers"): `vr_debug_shots 1` prints each burst round and each rifle laser (fired: its speed; what it hit, its damage); `vr_hull_hittest <distance> <spread>` gives a spread's share of hits on you; `hullhit/hit_test.sh <worktree> 2160 "0:256" 24` a grunt's damage to you in 30 s (`vr_grunt_burst 0`: the shotgun's). `Misc/quakevr/make_enemyguns.py` makes the models (`check_mdl_holes.py`
checks them).

## Armed humanoids: drawn motion and posed shove

Armed grunts' drawn motion (ROUND23.md, "Armed grunts choppy"): `map vrtesthall; god; vr_agrunt_test 1;
vr_physics_spawn monster_knight 250; wait120; vr_rig2_motion_test 300`, `-QuitOn "vr_rig2_motion_test: [0-9]+ passed"`:
each visible monster's drawn origin never steps over 8 units in a frame (its move lerped): 3 passed, 0 failed.
Armed humanoids' posed shove (ROUND22.md, "Armed humanoids' shove"): `map vrtesthall; developer 1; vr_agrunt_test 84`
(`-QuitOn "test 84 over"`): five cases (shotgun, nail pistol, two nail pistols, axe; an enforcer's laser rifle; `scratch2
1`: super axe, chainsaw, two crowbars, fists, rocket launcher), each walked up to until it shoves: the phases' times,
the push landing at the push phase's end (`vr_ag_shove_s`), eyeshots as it lands and held at the push key front and
side (15 eyeshots, `vrtesthall_000..014`: a case's three in a row); `python Misc/quakevr/eyeshot_sheet.py sheet.png 3 2
512,600,560 <the _L images>` makes their contact sheet.

## Enemy shoves

Enemy shoves (ROUND21.md, "Grunts and enforcers shove you"): `developer 1`, `vr_test_spawn 0` (or `8`),
`vr_test_spawn_dist 40`, `impulse 241` on vrtesthall's open floor: "enemy shove: ... shoves the player ...", "the player
slid 63.7 units"; parry with the crowbar across (`vr_weapon_grip_mode 1; impulse 167; vr_mock_hand main 0.15 1.35 -0.35
0 90 0`); `impulse 219` shoves the nearest monster (staggered: it can't shove); side view `vr_mock_camera -1.8 1.3 -0.7 0
-90`. His real parries against a grunt: `vr_motion_play C:/OHWorkspace/quakevr-iw/quakevr/motions/parry_pose_<...>.csv
target monster_army` after `impulse 241` (vrfiringrange, `vr_test_spawn_dist 45`). Knocked off a hold (ROUND21.md, "Enemy
shoves: parry, enforcers, knocked off a hold"): vrclimb's start, `climb_plays.py ledgehang` (its 6.000 keys made 12.000)
hangs from rung 56 with both hands; `impulse 221` blasts 3 s later (`vr_climb_blast_letgo` 30 / 50: let go / held); a
grunt beside: `vr_mock_look 0 90; impulse 241` (`vr_test_spawn_dist 40`, `vr_enemy_shove 0` until hanging), `vr_mock_look
0 0`, then the play; `vr_physics_player` prints the body's place and velocity.
The vore's shove (ROUND22.md, "The vore never shoves"): `voreshove_test` (a vore spawned
touching you on vrtesthall, god, his shove settings, walking into it ~20 s): at least 4 shoves (8 now; 2 before the fix),
every blow on its two-handed push's full reach, frame 40 (ROUND22.md, "The vore's two-handed shove").
Bloodless shoves, bashes and slaps (ROUND22.md, "Shoves, slaps and bashes draw no blood"): `bloodless_test` (`vr_smallgibs_test 23` on a grunt: gore hits, wound events, blood particles and
small gibs all 0 for shove, bash and slap, their damage dealt; the punch control bleeds).
Config version 129 (his bash, shove and parry values compiled in): `config129_test` (PASS).

## Flatscreen play

Flatscreen hit feedback (FLATPLAY.md, "Hit feedback"): `bash Misc/quakevr/flathit_test.sh <agent>`: a grunt's real hits
from the right, the punch (aim and picture), the marks' side, the ironsight's shares of the knock and punch, low health's
edges (`flathit_check.py`).
`bash Misc/quakevr/flattwohand_test.sh <agent>`: flat two-handed holds with AD mounted (ROUND24.md, "Flat two-handed holds"): the Widowmaker, Plasma Gun and plasma rifle in the stance (learnt sight lines), the crossbow's still grips, the chainsaw started by itself and held by its front handle; `vr_ad_test 184` puts the AD crossbow in the main hand.
Flatscreen play (FLATPLAY.md): `bash Misc/quakevr/flatplay_test.sh <agent>`: the hands locked to the view (sway, bob and
turn lag 0: the drawn weapon within 0.05 units and degrees of its still place strafing and turning), their looks bounded
and settling, the shots on the crosshair (`Misc/quakevr/flatplay_lock.py`), the mode per player (`reload: the player reloads ...`).
`flashglow_test`: the flat-screen torch hidden (`vr_flat_flashlight_hide`), its lit lens is
not drawn either (`vr_flashlight_probe`'s `lens drawn` line), shown again with the option off and in the VR mock.
`bash Misc/quakevr/flatreload_test.sh <agent>`: the flat-screen reload (FLATPLAY.md, "Reloading"): R's sums against a
headset's holster reload, the trip's times and pose, the empty clip with Auto Reload on and off, no fire during the trip,
a two-handed gun's free hand hanging for it, weapon switches and Q mid-trip, and a hand at a holster that reloads nothing
(`flatreload_check.py` reads the runs; `flatreload: N passed, M failed`). Checklist scene `flat_reload`.

`bash Misc/quakevr/flatmove_test.sh <agent>`: the flat-screen crouch's slowing against the headset's, Quake's swimming by look
and jump in e1m4's deep water, and the water jump out of the start map's pool (`vr_flatmove_test`; FLATPLAY.md, "Swimming").
`bash Misc/quakevr/flatslide_test.sh <agent>`: the flat-screen slide (its step's self-test, a run's slide, the jump out of it) and lean (the eye and the roll, the hit box, the slower walk, the wall's clamp, the sights leant, the keys Q / E / 3 / R and the old binds they skip, slides back and diagonally back at 120 fps keeping the legs in front: `vr_body_slideback_test`); FLATPLAY.md, "Sliding" and "Leaning".
`bash Misc/quakevr/flatseated_test.sh <agent>`: flat-screen play stands with Position: Seated set (the same eye height, crouch, lying down, legs and holsters as Standing); SEATED.md.
`flatcrouch_test`: the flat-screen crouch eases both ways, the eye and the held weapon's hand
never stepping more in a frame than the ease allows (`vr_flat_crouch_trace`), the full drop and back, and Gun Down Crouched
moving the crouched hand (FLATPLAY.md, "The crouch's ease").

## Grappling hook

Grappling hook (round 21): `impulse 151` (main hand), `vr_mock_hand main 0.2 1.3 -0.3 70 0 0` aims level (105:
up ahead, 160: straight up), `+attack` fires and holds, `vr_mock_button main secondary 1` / `0` reels; with
`developer 1; vr_grapple_debug 1` (2: the rope's state too) the log has what it bit, its mass and class, and each
reel's distance, rope and closing speed.
Unreel: `vr_mock_button main primary 1` / `0` (A). In a script, add `+jump` / `-jump` with it for A's jump: a mock
button's key binding runs only after the script's remaining commands. The log has `unreel on`, `unreels:` (rope,
distance, paying out u/s, on ground), `unreel off (braked)` and `unreel button on the ground`.
`vr_grapple_unreel_airborne 0` unreels standing. With `vr_grapple_debug 2` each rope drawn prints its chord, length,
sag, samples, links and build time twice a second. The profiler's **grapple rope** system is its cost. For rope
close-ups, bigger eye images: `vr_mock_eye_size 1440; vr_restart` before the map, `vr_eyeshot 1` before each
`screenshot`.
Grapple persistence (ROUND21.md, "Grappling hook: one persistent system"): `impulse 239` prints every hook (its state,
what it is in, where its gun is, the rope) and your hands' places; `impulse 233` takes what the hooks are in (a
pickup's take; a thrown weapon into an empty hand). The off trigger in a script is `+offhandattack` / `-offhandattack`
(a mock button's binding runs after the script). `impulse 171` puts a grapple in the off hand. With
`vr_weapon_grip_mode 0`, `+grabright; vr_mock_button main grip 1` before `impulse 151` keeps the gun, releasing the
grip drops it. `developer 2` prints the other fingertip's distance from a weapon's button (placing buttons; the button
sends its impulse at the front of the command buffer). The physical rope (ROUND21.md, "Grapple: a physical rope"):
`vr_grapple_rope_dump` prints each rope's points, its taut path's corners and how many points are inside the world or a
prop; `vr_grapple_rope_cast x y z x y z [radius]` sweeps its sphere between two points; `vr_grapple_debug 2` prints
each rope's chain and path twice a second, 3 each frame the rope holds you round a corner (`anchor:`); the profiler's
**grapple rope sim** is its cost. `vr_forcegrabbable_box_scale 1` before the map makes the health boxes full size (a
prop to lay the rope over). The kit's `scratch/hook/run_all.sh` runs the 18 scenarios (`fresh`: all again).

## Leaning

Leaning (round 21): `vr_mock_hand head <x> <y> <z> <pitch> <yaw> <roll>` and `vr_mock_play` head keyframes with angles
turn the head too (pitch up, roll as the hands'); `vr_debug_lean 1` writes `lean_trace.txt` (the game directory): the
head, the box, the lean, the pelvis, the feet and the lean's hold and cues, every frame.
Leaning through stick turns (ROUND21.md, the section of that name): `lean_turn_test ["0 2"] [cases]`
prints the body's drift in the room (`vr_body_error`) after a lean, a turn or move, and straightening up; with
`vr_lean_turn 2` about 1 cm at most throughout, 0 after. `vr_debug_body_error 1` logs it twice a second.

## Stray button presses at a load

Stray button presses at a load (ROUND21.md, "A far button pressed at a map load"): `stray_press_test` loads vrstart (the island) and vrtutorial 5 times each, then 20 times a save
made with the off hand held up beside vrstart's Turning button, and presses it once for real: `stray presses 0, real
presses 1, long lines 0`. `vr_debug_wallbuttons 1` (Debug > Views > Wall Buttons) prints each press with the hand's
position and its distance from the button and from the player; `developer 1` a hand's line to its muzzle longer than any
weapon (refused).

## Body calibration

Body calibration (ROUND21.md, "Body calibration"): `vr_bodycal standing` runs it in the mock too. A synthetic person
doing its poses is a take of raw tracking played alongside: `vr_motion_play <take> watch noplace`, then
`vr_bodycal standing` in the same frame (a one-off script made them, not kept); `vr_bodycal_print`
prints the result. `vr_bodycal_refit <file>` fits a saved session (`quakevr/bodycal/`) again; `vr_bodycal_debug`
prints the empty hands' wrists. With body tracking (ROUND22.md, "Body Calibration with body tracking"): a session's
`t` lines are its tracked joints (a scratch script can add synthetic ones to a saved session for a refit); with
`vr_bodytrack_synth_upper_arm`, `_forearm`, `_shoulders`, `_wrist` setting the live synthetic body's lengths,
`vr_bodytrack_stats reset`, held `vr_mock_hand` poses, then `vr_bodytrack_stats` print the arms' `fit stretch`.

## VR Calibration

VR Calibration (ROUND21.md, "VR Calibration"): the main menu opens on Select Campaign; `vr_mock_key uparrow` four times
puts the cursor on VR CALIBRATION (three: VR Tutorial, two: VR Hub, one: VR Settings; `togglemenu; wait30;
vr_mock_stick main 0 1; wait10; vr_mock_stick main 0 0` moves it one up too), `vr_test_modal_answer 1` answers the next confirmation dialog
by itself (0: no), then `vr_mock_button main primary 1` / `0`. The menus' confirmation dialogs (M_Confirm: VR Calibration,
VR Tutorial, VR Hub, New Game, Reset All, Quit in the headset) have two buttons: `vr_mock_laser yes` / `no` points the
laser at one, `vr_mock_button main trigger 1` then `0` takes it (`vr_mock_mouse yes|no click` on a flat screen; `menu_vr
pos` says menu 28 while one is up); `vr_test_confirm` opens a test one (it prints `test confirm: answered OK`). `vr_setup_test_take <take>` plays a synthetic person's
take (as above, a Windows path: `cygpath -m`) from the body step's first frame and stops it after. `vr_setup here` runs
it in any map, `vr_setup_skip` goes on to the next step (Body Calibration stopped). In the room `togglemenu` pauses it
("paused on Body Calibration's page", `menu_vr pos` on page "Body Calibration" row "Position"); one more `togglemenu`
(or Back: `vr_mock_button main secondary 1` / `0`) closes the menu and it starts again (the body's untrusted result's
page the same: one press and it goes on). The doorway to the hub: `setpos 0 -100 24 0 -90 0; noclip` (setpos leaves noclip
on), `vr_mock_stick off 0 1; wait60`; the trigger's `changelevel` runs after the rest of the script, so end it with
`bind ABUTTON mapname; toggleconsole; wait5; toggleconsole; wait5; vr_mock_button main primary 1` (`"mapname" is
"vrstart"`). The test hall's wall buttons (`map vrtesthall`): `setpos <x> <y> 24 0 <yaw> 0` 26 units in front of its
face, then `vr_mock_hand main 0.0 1.4 -0.85` (from `-0.4`) presses it. **A button's command (QC `localcmd`) is appended
after everything left in the script**: to see its effect, end the script with `alias fin "<checks>;quit"; bind ABUTTON
fin; toggleconsole; wait5; toggleconsole; wait5; vr_mock_button main primary 1` (the two toggles put the keys back to
the game: the A button's binding then runs after the buttons' commands). `vr_setup_option list` prints every setting
and its choice. `vr_menu_path_check [maps/vrcalibration.map]` (and `maps/vrtesthall.map`) checks the boards' menu paths
(any missing: `MENU PATH MISSING`).

## Elbow tucked, arms options and holster limits

Elbow tucked by the face (ROUND21.md, the section of that name): `Misc/quakevr/armik/armsweep.py <tag> poses|orient|play ["<cvars>"]` (run from a scratch folder; `QVR_AGENT=<agent>`) poses the arms with the author's calibration and prints the elbows (cm past, behind and below the shoulder, the swing, the strain, `tuck`); `contin.py` and `orientsum.py` summarise the sweeps; `"vr_body_elbow_tuck 0"` is the old IK exactly. `vr_debug_arm 1` lines end with `tuck` and `torso` (the swing out of the torso).
Arms options and holster limits (ROUND21.md, "Arms options after body calibration; holster limits"): `cvarlist
vr_bodycal_` and `cvarlist vr_body_tweak` show the measurements and the tweaks (typing `vr_bodycal_undo` runs Undo;
list it instead). To test a config's migration, copy it over the worktree's `quakevr/ironwail.cfg` before the run (the
kit puts the baseline back after); `developer 1` can't show it (the config runs first), the cvars can. `vr_debug_arm 1`
in fixed `vr_mock_hand` poses compares arms between builds (the elbow's swing is eased over frames: 0.1 degrees between
runs). A holster behind you: `vr_hip_offset_x -12` puts the right hip holster at `vr_mock_hand main 0.20 0.95 0.26`
(-20: z 0.50); draw with `vr_weapon_grip_mode 0; +grabright; vr_mock_button main grip 1`, holster by going back there
with `-grabright; vr_mock_button main grip 0` (grip mode 1 keeps the gun until the grip is pressed again). `vr_dumpview` lists the holstered guns' models.

## Body collisions

Body collisions (ROUND21.md, "Body collisions"): `vr_debug_body_collide 1` prints each contact's change (in, let
go, clear: `body collide: t ... main weapon/other forearm: block -> pass (through 0.54, push 10.5 cm)`) and writes
`body_collide_trace.txt` (the game directory): a line a frame while any is on, each hand's tracked place, its drawn
offset and target (cm) and each contact's state, weight, share through, push and way out; `2` also draws the proxies
(torso and head blue, arms green, gadget yellow, hands white, weapons red, stocks dark red) and each push (yellow).
`vr_body_collide_bench [n] [list]` times the solve as it is now (and lists the capsules).
The round's scenario scripts (`handcoll/`, not kept) ran each case with and without it in the mock's tracking-space
metres (e1m1's start). Poses that meet: the main forearm raised across
(`vr_mock_hand main -0.10 1.45 -0.45 0 80 0`) with the off hand under it at `0.157 1.26 -0.426` going up; the chest
from `vr_mock_hand main 0.06 1.33 -0.14 0 90 90` going back (+z); the gadget (off forearm `0.10 1.45 -0.45 0 -80 0`)
from `vr_mock_hand main -0.15 1.66 -0.50` going down.

## Arm IK

Arm IK (ROUND21.md, "Arm IK with calibrated hands"): `vr_debug_arm 1` prints each drawn arm once (shoulder, elbow,
wrist, the elbow's swing, the wrist's flexion, deviation, twist and strain against the solved forearm and the pole's;
`armT` lines in tracking-space metres from the head, for `vr_mock_hand`); `vr_debug_arm 2` writes it every frame to
`arm_trace.txt`, e.g. while `vr_motion_eval` replays takes. Elbow near the face or the chest (ROUND21.md, "Elbow near
the face and the chest"): `vr_body_elbow_lift 0` gives the old swing for A/B; reach each pose over ~30 frames from a
neutral one (`vr_fixed_frames 1`), as the swing keeps the nearest good elbow. Palm down at the face ("Follow-up: palm down spreads the elbows"): `vr_body_elbow_spread 0` for A/B; `armcost` lines give the swing's cost every 15 degrees from the pole; place the wrist, not the controller (the `armT` W offset from the controller depends on its turn).

## Corpse collision and ragdolls

Corpse collision (ROUND21.md, "Corpse collision"): `vr_corpse_list` prints each corpse's body and what touches it; `vr_corpse_drop [height]` puts the loose prop nearest you over the nearest corpse (it rests on it unless Corpses is Pass Through). In a cfg, put a few `wait`s between `impulse 241` and `vr_test_spawn_dead 0` (the impulse runs on the next frame).
Ragdolls (ROUND21.md, "Ragdolls"; `vr_ragdoll 1`): `vr_ragdoll_list [1]` prints each ragdoll (and each part), `vr_ragdoll_info` the grunt's rig, `vr_ragdoll_blast_test [damage]` throws the nearest one away from you, `vr_debug_ragdoll 1` logs them; `vr_corpse_nogib 1` (2: monsters die whole too) keeps corpses and ragdolls from gibbing (blasts still throw them); `bash Misc/quakevr/ragdoll/ragdoll_test.sh <agent> [flat stairs blast shot gib cap save]` the scenarios (`EYES=1`: eyeshots).
Active ragdolls' dismemberment (ROUND22.md, "Active ragdolls: dismemberment"; `vr_ragdoll_active_dismember 1`): `vr_test_cut <n>` (Debug, World and Physics: Cut the Nearest Monster's Leg / Arm / Both Legs Off) kills the live monster nearest you with a sword's cut at its left arm (1), right arm (2), left leg (3), right leg (4), both legs (5), left forearm (6), left shin (7) or head (8), or with n + 10 cuts the dead one nearest you so; `vr_ragdoll_active_trace n` adds a `ragdis` line (the hand's distance from the stump, his lean on one leg, the beat, the hold, the writhe, how his torso and legs stir); `vr_debug_ragdoll 2` each balancing and holding frame. `Misc/quakevr/ragdoll/dismember_test.sh <agent> [arm forearm leg shin legs head dying off cost]` (`dismember_trace.py` sums each up and fails on NaN, a crash or a restless body; `EYES=1` a contact sheet).
Active ragdolls (ROUND22.md, "Active ragdolls: core and deaths"; `vr_ragdoll_active 1`): `vr_test_kill <n>` kills the live monster nearest you with a shot struck on its body (1), head (2), an arm (3) or a leg (4); `vr_ragdoll_active_list` prints each driven ragdoll and the drive's cost, `vr_ragdoll_active_trace <n>` a `ragtrace` line every n frames, `vr_ragdoll_active_debug 1` draws the joints' targets; `bash Misc/quakevr/ragdoll/active_test.sh <agent> [deaths head wound crawl stumble decap off cost]` the scenes (`EYES=1`: contact sheets in the kit's scratch).

Living hit reactions (ROUND22.md, "Active ragdolls: living hit reactions"; `vr_hit_react`): `vr_test_hit <n>` strikes the live monster nearest you (body 1, head 2, arm 3, leg 4; `vr_test_hit_damage`, never a kill; `vr_test_hit_calm 1`: no pain frames and it does not turn on you; `vr_test_hit_all 1`: every live monster; `vr_test_hit_watch <s>`: `hitwatch:` lines, its frame, place and state each server frame); `vr_hit_react_debug 1` prints the blows and the slowed steps, 2 a `hittrace` line a frame per reacting monster; `vr_hit_react_info` the reactions now and the drawing's cost; `bash Misc/quakevr/ragdoll/hitreact_test.sh <agent> [trace eyes ai slow cost]`.

Active ragdolls and what is round them (ROUND22.md, "Active ragdolls: environment"; `vr_ragdoll_active_env 1`): `bash Misc/quakevr/ragdoll/env_test.sh <agent> [wall along ledge thrown hit crate front open off cost]` kills a grunt and a knight on vrtesthall by a wall, at the platform's lip, by a crate (`env_trace.py`: catches, leans, holds, hangs, why each let go; `EYES=1`: one contact sheet, the kit's `scratch/env_sheet.png`); `vr_ragdoll_env_hit` strikes every holding hand; `vr_debug_ragdoll 1..3` the events, probes, ledge candidates.
`vr_corpse_poses [1]` lists every dead monster and placed corpse (its frame, where that is in its death, a ragdoll or
why not; mid-death ones "NOT LYING"); `placed_corpse_test [poses scenery grab walk
gib]` the maps' placed corpses (ROUND22.md, "Dead ogres standing"; owned MG3 data).

## Limb gore

Limb gore (ROUND21.md, "Limb gore"; `vr_limbs 1`): `vr_limb_test <n>` (Debug > Gore Tests > Limb Gore Tests; `limbtest:` lines, `developer 1` also `limbs:`) on the nearest monster or corpse: 1 hangs every limb model of its model before you, 2 and 3 cut a corpse apart down to the torso (ends first, whole limbs first: the parts left after each), 4-7 a killing slash, punch, shotgun blast or bolt at a forearm, 9 an explosion beside it, 10 gibbed (its own limbs thrown), 11 twice Most Limbs thrown, 12 a light slash at full health (a zombie dies), 13 where each limb maps, 14 and 15 the grab test; `vr_limb_models [model]` lists a model's limb models (triangles, cap, size). `vr_mock_hand_to <main|off> nearest <classname> [units]` puts a hand on the nearest entity of a class (`vr_limb`). `bash Misc/quakevr/limbs/limbs_test.sh <agent> [models corpse live chance cap grab save zombie blast perf eyes]` the scenarios (`KINDS="0 9"`: the live case's monsters, the firing range's Thing numbers).

## Headshots, training dummies and dummy attacks

After the posing test (ROUND21.md): `vr_debug_shots 1` with `developer 1` prints each hitscan shot (start, direction,
what its pellets hit, headshots) and each damage you deal; a monster at the muzzle: `impulse 150 + weapon id` (with
`vr_weapon_grip_mode 1`, `impulse 9` for ammo a frame before), `vr_mock_hand main 0.08 1.05 -1.2 40 0 0`, then
`vr_test_spawn 0; vr_test_spawn_dist 44; impulse 241` puts a grunt's head round the muzzle in vrfiringrange.
Each headshot that plays its sound prints `headshot sound: <target> by <inflictor>` (`vr_debug_shots 1`). Weapon ids: impulse 154 shotgun, 156 nailgun, 162 laser cannon (hipnotic). `vr_test_dialog [seconds] [turn] [eyeshot]`: the New Game confirmation, closing by itself, while the mock head turns: eye images at its first and last frames and the eyes' yaw printed (they must follow the head).
Training dummy enemies (round 21): `vr_dummy_type <n>` (0 grunt .. 18 electric eel: QC/vr_dummy_types.qc; it stands as
the new one within a frame, unless someone stands where it would) and `vr_dummy_test 1` print its class, model, box,
health and the zone a level shot at its head, body and legs strikes; `vr_dummy_test 2`/`3` hit it for 10 or for the
health it has left, `4` prints its health (the refill: `vr_dummy_regen`). With `developer 1`: "dummy: stands as Ogre
(monster_ogre)", "dummy: killed as its enemy, Ogre (...)". `vr_decap_test 1` (a slash at the head of the nearest live monster at
health 1) and `12` (a shotgun headshot) behead and pop it as that monster. Recording melee takes against an enemy
type: choose it (Dummy Enemy, or `vr_dummy_type`) and record as usual; the take's `settings` line holds
`vr_dummy_type` and `vr_dummy_health`, and its `dummy` line says them (with `vr_dummy_gore`, `vr_dummy_gib`,
`vr_dummy_regen`). `vr_motion_play` and `vr_motion_eval` stand the dummy as the take's enemy before placing it (a take
from before: a grunt, of a grunt's health), and as before after; name the takes by enemy (the label or the note: e.g.
`slash ogre`) to keep their expectations apart. Synthetic ones: `motion_synth.py <preset> --dummy-type 4` (and
`--dummy-health`).

Dummy attacks (round 21): `vr_dummy_attacks 1` in vrfiringrange (as the button); with `developer 1` each wind-up, blow
and miss is printed with its time; `vr_dummy_attack_jitter 0` makes the blows regular (the first 1.6 s after it's
turned on, then every `vr_dummy_attack_period`). Note: `setpos` turns noclip on, and in noclip a blow's knockback

(any push) is lost: `setpos ...; noclip` turns it off again.

## Weapon posing mode

Weapon posing mode (ROUND21.md, "Weapon posing mode"): `vr_pose [weapon | 1..4 | new | stop] [main | off]` poses the
weapon in the main hand (or else the off hand's), held in the hand given (`vr_pose_weapon_hand`); `vr_pose_confirm`,
`vr_pose_undo`, `vr_pose_next`, `vr_pose_type` and `vr_pose_turn <yaw> <tilt>` (no arguments: back to the start) are
the buttons' actions. The buttons work in the mock too: the confirming hand's `primary` confirms, `secondary` undoes,
`trigger` goes on to the next thing to pose, `stickclick` changes a hotspot's type (on the weapon: its turn back to the start), `menu` leaves. `vr_pose_check`, after
leaving, holding the weapon (and, for a hotspot, the other hand holding it by the hotspot: `+graboff;
vr_mock_button off grip 1`), prints how far the hand is from the pose confirmed last, relative to the weapon (its rig,
the weapon's muzzle, the drawn palm), and, for the weapon, how far the hand is in the world from where it was drawn
while posing (the same controller pose: this one shows the angle offsets' Euler quirk). Recipe: `map vrfiringrange;
wait60; vr_weapon_grip_mode 1; impulse 155; wait60; vr_mock_look 30 0; vr_mock_hand main 0.0 1.33 -0.38 40 0 0;
vr_mock_fingers main 1 1 1; vr_pose; wait90; vr_mock_button off primary 1; wait3; vr_mock_button off primary 0; wait10;
vr_pose stop; wait120; vr_pose_check`. The floating weapon's grip is at (0, 1.35, -0.4) in the mock's tracking space
(40 cm ahead of the head, 35 cm below it); the super shotgun's foregrip is near (-0.06, 1.31, -0.71).
In a holster (ROUND21.md, "Posing a weapon in a holster"): `vr_pose hip|upper|shoulder`; either hand's `grip` takes
the weapon and carries it, `primary` sets, `secondary` undoes, `trigger` goes on to the next kind, `stickclick` puts it
back in front, `menu` sets it (if moved) and leaves. The floating holster's point is at (0, 1.35, -0.45) in the mock's
tracking space. `vr_pose_check` after holstering it there (with `vr_weapon_grip_mode 0`: `+grabright; vr_mock_button
main grip 1; impulse 154` first, the main hand kept gripping while the off hand carries it, then at the holster
`-grabright; vr_mock_button main grip 0`; the right upper is `vr_mock_hand main 0.12 1.3 -0.15`, the right shoulder
`0.1 1.75 0.12`; the new game's shotgun is already in the right hip) prints each holster of that kind holding it
against the pose set; on the page with Preview in Holster and a Holstered row chosen, both holsters (the left mirrored).

## Rigid bodies, Box3D and the pool

Rigid bodies (round 21, Box3D, the only solver): `vr_physics_stack`, `vr_physics_pyramid`,
`vr_physics_pile` put props (a number, a classname or `props`) in a column, a pyramid or toppling columns;
`vr_physics_loose` makes a hanging armour or a pickup a loose prop; `vr_physics_list` and `vr_physics_hash` print
them (the hash: determinism; `vr_physics_hash ragdolls`: every ragdoll part's transform, velocity and spin, bit for
bit: two builds of a refactor print the same, ROUND23 "Refactor leftovers L1"); `vr_debug_box3d 1|2|3` (1: bodies made, woken, asleep, the world mesh's build, frames
over 1 ms with Box3D's profile; 2: every awake body every frame; 3: frames over 0.2 ms; `developer 1` alone prints the
slow frames). `vr_physics_blast <x> <y> <z> [<damage>]` sets off an explosion there (QC's `T_RadiusDamage` from the
world, 120 by default, and its effect): monsters take it, props are thrown (Box3D). `vr_forcegrabbable_return 0` keeps
moved items from going back to their places during a long test.
Portal copies of sleeping props (REVIEW_NEXT_2026-11-18.md, finding 15): `map vrteleporters; wait60;
vr_physics_portal_sleep_test` (`portalsleep: N passed, M failed`; `vr_box3d_portaltest.cpp`): a crate astride the flush
player gate keeps its copy every step, asleep too, and the copy collides in the room beyond; crates asleep away from the
gates are not looked at (`Slot::restBody`) and have none; one slid into its gate gets its copy; one moved astride a gate
while asleep (`b3Body_SetTransform`, no wake) gets it at the next step. `vr_physics_portals` lists the copies.
A body's shapes (finding 18): `vr_box3d_gun_pieces 64; map vrteleporters; wait120; vr_physics_gun_shapes_test`
(`gunshapes: N passed, M failed`): each gun lying in at most 31 pieces (`maxGunPieces`, its seated magazine's hull one
more: `maxBodyShapes` 32 in all, as the shape lists hold; a blade's skewered gibs stop there too), and the gun with the
most (the chainsaw, 31) put straddling the flush player gate has a copy with every one of them (16 before).
Box3D on the pool (ROUND21.md, "Box3D on the pool"): `vr_physics_mtbench [<bodies> [<steps>]]` steps a world of its own
(boxes in toppling columns) with 1, 2, 3, 4, 6, 8, 16 and all the pool's workers from the same start: each count's step
time and a hash of every body after (must say `the same with every worker count`); `vr_physics_steptime` prints the
game world's step time a frame since its last call (average, worst, awake bodies, workers; its median and percentiles
from the second call on: the first starts keeping each frame's sample, 512 KB a world at most)). In game:
`bash Misc/quakevr/box3dmt/physbench.sh <agent> <count> "<cvars>" [--exclusive]` (vrfiringrange, `count` props toppling
then tossed; `vr_box3d_threads 0` the main thread alone, `vr_box3d_threads_bodies 0` threaded whatever the count).

## Physics props: pickups, phasing and standing on props

Items as physics pickups (ROUND21.md): `vr_physics_spawn <classname> [<distance> [<left>]]` makes a map entity by its
spawn function on the floor ahead of you (`vr_physics_spawn item_key1 25 -1` puts a hanging key at the off hand's
`vr_mock_hand off -0.05 0.85 -0.9 0 0 0` in the firing range); the left hip holster is `vr_mock_hand off -0.20 0.95 0.0 0
0 0`; `developer 1` prints `pickup:` lines (an object at, taken as a weapon, taken at a holster, back at).
Phasing through a toppled box (ROUND21.md): `vr_physics_inside [1 | 0]` counts frames a player spends inside a solid
prop's drawn shape (0 on success); `vr_physics_player onto <n> [<height>]`, `vr_physics_player near <n> <direction>
<distance>`; the sweep `Misc/quakevr/propphase_sweep.py` (`--check` its output).
Standing on props 3 (ROUND21.md): `vr_physics_approach [n | classname]` how close your box stops from a solid prop's
drawn face from 16 directions (your half-width, 8.03 with Width 16, at any turn; `vr_hull_approach` for walls);
`vr_physics_player` on a prop adds `its drawn shape <x> units under your feet, its upright box's top <y>` (0.00 with
`vr_box3d_player_shape 1`). Tilted boxes in vrfiringrange: the small box on the 15-degree bank, `vr_rigid_place
misc_explobox2 500 210 36 0 0 0`; the big box leaning 35 degrees on the small one, `vr_rigid_place misc_explobox2 237 -456
17.5 0 0 0; vr_rigid_place misc_explobox 180 -456 37 60 0 0` (jump onto it from `setpos 100 -440 60 0 0 0`, run 5 frames).
Standing on props 2 (ROUND21.md): `vr_debug_box3d 1` prints `player 1 walks into <n> at <u/s>: shoved with <N s>`
and `<n> in player 1's body: pushed out`; `vr_physics_inlevel [what]` how far props' boxes are inside the level (0 clear);
`vr_debug_carry 2` prints `carry2h: <n> meets the level` as a box held in both hands is stopped. Two hands on the small
explosive box: `setpos -74 -844 42 0 -132 0; noclip`, hands at main `0.10 1.10 -0.45`, off `-0.35 1.1 -0.2`,
`vr_physics_spawn misc_explobox2 100; vr_rigid_place misc_explobox2 main 2 3 0 0 -132 0; +grabright; vr_mock_button main
grip 1`, then the off hand to `-0.96 1.10 -0.53` and `+graboff; vr_mock_button off grip 1`; move hands 2 cm a frame (a
jump of 20 cm in one frame pulls a hand off). The kit's `scratch/propstand2/` has the scripts (`t.sh <test> <out>
<filter> [cvars]` runs `ps2_<test>.cfg`, copied into the worktree's quakevr/, after the author's settings).
Standing on props (ROUND21.md, "Standing on props"): `vr_physics_player` prints the first player's origin, velocity,
ground (grounded or in the air, on what) and the trace under his feet; `vr_physics_player onto <number | classname>`
first puts him on top of that entity's box (noclip off). A column of boxes: `vr_physics_spawn misc_explobox 60` (twice
more at 100 and 140), `vr_physics_stack misc_explobox 3 240 -456 17.5`, `setpos 256 -440 240 0 180 0; noclip`; walk
off with `+back`. With `vr_debug_box3d 1`: `player 1 stands on`, `jumps off ... N s`; 2: each frame carried. A floating
box: `vr_physics_stack misc_explobox 1 -1150 380 -30` (the firing range's pool; no floor under it).
`vr_physics_sink [what]` measures how far props' drawn models are in the floor (and their shapes against the drawn);
with `vr_debug_box3d 1`, `vr_physics_list` prints movetype, solid, rigid and flags. The firing range has no deathmatch
starts (`SelectSpawnPoint` loops for ever there): use dm3 for deathmatch tests.

## Debug views for the physics and the hands

Debug views (Advanced VR Options > Debug > Views, also in the console): `vr_debug_physics_shapes 1` draws every Box3D body as a
wireframe (props awake green, fast white, asleep blue, held yellow; doors and plats purple; monsters orange; players
cyan, your own faint; hanging pickups grey), each prop's centre of mass, an awake prop's contact points (red pressed
in, pink apart), and the hands' grab probes (as `vr_debug_carry`). `vr_debug_hand_bones 1` draws both jointed hands'
bones and joints (thumb red, index orange, middle yellow, ring green, little blue; joints white), the grasp's spheres
against what the hand holds (green touching, yellow near, red sunk in, grey nothing near; a line to the nearest point
of each touching one), the palm's fit (white: its middle before the grasp's move, cyan: after; the cyan stroke is the
way the palm faces) and the grip channel (magenta). With a gun held: `vr_weapon_grip_mode 1; impulse 154` and
`+grabright; vr_mock_button main grip 1`; a box in the off hand: `vr_rigid_place item_health off 0 3 0; +graboff;
vr_mock_button off grip 1`; `vr_mock_camera -0.05 1.45 -1.0 25 180` looks back at both hands.

## Grab reach from the fist

Grab reach from the fist (ROUND21.md): `vr_debug_carry 2` prints each grab test (the fist's gap to the surface, the allowed Grab Distance Bias `vr_carry_grab_bias`; 3: also fists not near); `vr_dumpview` prints the fist's and the open hand's extents from the hand's point. Two-handed detach: `vr_debug_carry 2` prints each hand's distance from its grip (`vr_carry_two_hands_detach`: cm past the drift). Brushing fingers (`vr_hand_collide_fingers`): `vr_debug_grasp 1` prints each brush solve (the fingers: on, out, in). Put a floating box in front of a hand: `sv_gravity 0; vr_rigid_place item_shells main <forward> 0 -2 0 <the hand's yaw> 0` (units; the box is 6 units, centred on its origin).

## Holsters

Tuning the body: `vr_show_hip_holsters 1`, `vr_show_upper_holsters 1`, `vr_show_shoulder_holsters 1` and
`vr_show_virtual_stock 1` mark where the holsters and the virtual stock's shoulders are (green while a hand is
there); move them with the `vr_*_offset_*` cvars.
Holsters with guns in them (mock; ROUND21.md, "Holster orientation"): `vr_weapon_grip_mode 1`, then per holster
`impulse 154; vr_mock_hand main 0.20 0.95 0.0 0 0 0; wait40; vr_mock_button main grip 1; wait10; vr_mock_button main
grip 0` (the right hip; the right shoulder is `0.1 1.75 0.12`). A new game starts with the shotgun and the axe on the
hips. To draw: `+grabright; vr_mock_button main grip 1` at the holster. Turn them with
`vr_{hip,upper,shoulder}_holster_{pitch,yaw,roll}`. `vr_body_debug 2` or `3` shows the hip and chest holsters on the
preview; `vr_mock_camera 0.7 1.9 0.8 20 40` shows the back.
Per-weapon holstered pose (ROUND21.md, "Per-weapon holstered pose"): `vr_wofs_hol_{hip,upper,shoulder}_{x,y,z,pitch,yaw,roll}_NN`
(the rocket launcher is `_07`, `progs/v_rock2.mdl`; the nailgun `_04`). A new game's hips are full (the shotgun and the
axe): empty one first by drawing its gun (`vr_weapon_grip_mode 0`, the hand at the hip, `+grabright; vr_mock_button main
grip 1`) and letting go of it in front. Holster a test gun with the grip held: `+grabright; vr_mock_button main grip 1;
impulse 160` in front, then at the holster `-grabright; vr_mock_button main grip 0`. The main hand doesn't reach the left
chest holster (`-0.12 1.3 -0.15` gives the two-handed grab): holster there with the off hand (`impulse 176`, `+grableft`,
`vr_mock_button off grip`); the right chest holster is `vr_mock_hand main 0.12 1.3 -0.15`. The preview: hold the gun,
`menu_vr 90 "Holstered X"` (Weapon Offsets - Holstered; menu_vr's row may now be a label's start), `vr_weapon_holster 1..3` picks the kind. The mock
draws the menu over the whole view: `scr_menubgalpha 0` and the camera off to a side (`vr_mock_camera 0.6 1.2 -0.4 4 0`
with `vr_body_debug 2`) leave the body preview visible on the left. `vr_dumpview` lists each holstered gun's place.
Runs aren't pixel-identical (particles, the arms' easing, lighting by ones): compare the holstered guns' lines of
`vr_dumpview`.

## Weapon Offsets' pages

Weapon Offsets' pages (ROUND21.md, "Weapon Offsets split; the virtual stock's turn"): `menu_vr 23` is the main page,
its parts `menu_vr 84` (Hand and Grip) .. `91` (Effects); `menu_vr pos` names each. The per-weapon virtual stock turn:
`vr_weapon_grip_mode 1; vr_2h_mode 2; vr_virtual_stock_thresh 1000` (always shouldered), `impulse 165` (the grunts'
gun, `_22`), `vr_mock_hand main 0.15 1.2 -0.45 0 0 0; vr_mock_hand off 0.074 0.982 -0.571` (its foregrip), `+graboff;
vr_mock_button off grip 1`: `vr_dumpview`'s "main hand: two-handed 1.00, virtual stock 1.00", and `vr_wofs_stock_pitch_22
10` turns "main hand at ... angles" up 10 (Quake's pitch 10 lower; yaw and roll +10 as they are).

## Draw and holster blend

Draw and holster blend (ROUND21.md, "Holster draw blend; holster defaults; body calibration kept"):
- **The log:** `vr_debug_draw_blend 1` (Debug > Tests) prints each frame of a hand's blend: what is left (k, distance, turn),
  where the gun is drawn and its real place; a blend's first line (k 1) is its start.
- **Drawing:** draw the shotgun from the right hip with `vr_weapon_grip_mode 0; vr_mock_hand main 0.20 0.95 0.0 70 0
  <roll>; wait30; +grabright; vr_mock_button main grip 1`. A roll near 180 gives a start near 180 degrees.
- **Holstering:** put it back at the same place with `-grabright; vr_mock_button main grip 0`.
- **A pass between hands:** `vr_weapon_grip_mode 1; impulse 9; impulse 154`, the hands apart, `vr_test_weaponinst 7; impulse 120`
  (8 back). `tune vr_weapon_pass_blend <s>` (0: none). Mid-blend the gun is between the hands; moving the hand moves its place.
- **Pictures:** use a slow blend (`vr_weapon_draw_blend 3`) and `vr_mock_camera 0.75 1.35 -0.55 25 140`.
- **The config across a killed session**:
  1. Run `vr_bodycal_refit bodycal/<session>.txt; vr_bodycal_apply` with no `quit`. The run times out and is killed.
  2. While it runs, have a watcher copy `quakevr/ironwail.cfg`: the kit restores the baseline config after the run.
  3. Start a second run from that copy.

## Wounds, burns and wetness

Wounds (ROUND21.md, "Dynamic wounds, burns and wetness"): `vr_wounds_test <entity|self|ahead|all> <kind> [amount]
[right] [up] [extra]` paints a wound as the server's event would (1 shot, 2 nail, 3 melee, 4 blast, 5 burn, 6 zap,
7 lava, 8 slime, 9 liquid; a liquid's `up` is its surface over the feet); `ahead` is the model nearest the view's
line (a grunt from `vr_test_spawn 0; vr_test_spawn_dist 70; impulse 241` in `vrfiringrange`), `all` every model
(the stress test). `vr_wounds_dump` writes each mask to `quakevr/wounds/mask_<layer>_<model>.png` (delete them
after), `vr_wounds_info` lists the pool, `vr_wounds_debug 1` prints each event and where it landed (2: also the
player's capsules). `give h 30` then `give h 100` checks the heal fade. `vr_physics_blast` from the console loses the
wound events (they go out in the next server frame's datagram, cleared first): test explosions with
`vr_wounds_test ahead 4 <damage>`. Screenshots comparable run to run: `host_framerate 0.0111; vr_particle_seed 7;
vr_body_blood 0; vr_body_blood_floor 0` (the wrist gadget's readout still changes).
Your own arms close up (ROUND21.md, "Your own wounds: finer, smooth, with relief"): `vr_mock_eye_size 1440; vr_restart`
before the map, then `vr_mock_hand off 0.10 1.22 -0.34 0 -75 0; vr_mock_hand main -0.08 1.02 -0.30 0 75 0;
vr_mock_hand head 0 1.6 0 -45 0 0` (the forearms crossed before the chest, looked down at), `vr_wounds_test self 4 90 0 12`
(burns), `vr_wounds_test self 1 20 4 14` (a wound), `vr_wounds_test self 9 0 0 52` (wet to mid-forearm), then
`vr_eyeshot 1`. `vr_wounds_own_res 0` shows the old chunky look for comparison.

## Enemies hurt by liquids

Liquids (ROUND21.md, "Enemies hurt by liquids"): `vr_debug_shots 1; developer 1` logs each burn (`liquid: ... health`);
with `vr_enemy_liquid_damage 0` it logs a "not burnt" line each second instead. Run `god; notarget` first, then:
- a grunt in e1m1's slime: `setpos 200 2820 -60; wait5; vr_test_spawn 0; vr_test_spawn_dist 64; impulse 241`;
- a grunt in e1m7's lava: `setpos -50 48 20 0 0 0; vr_test_spawn_dist 200; impulse 241`.

## Flashlight

Flashlight tuning (ROUND21.md, "Flashlight tuning"): `vr_show_flashlight_zones 1` draws the reach zones (the head's
balls, each gun's ball at the torch's place on it; green in reach) and the held torch's middle; `vr_flashlight_head_zone_*` and
`vr_flashlight_gun_zone_*` move them, and `vr_flashlight_low_*` / `_high_*` `fingers`, `curl_*`, `thumb_across`,
`overlap`, `bias_*`, `thumb_x/y/z` set each grip's fingers. `vr_debug_grasp 2` prints the torch grasp's finger stops.
With `developer 1` a take logs the grip chosen ("flashlight: overhead grip (from the belt)"). In the mock (e1m1 start)
the belt torch is reached with `vr_mock_fingers off 0 0; vr_mock_hand off -0.066 1.38 -0.072 -80 0 0; wait40;
vr_mock_button off grip 1`. Lit but not taken (ROUND21.md, "Flashlight: lit but not taken"): `python
Misc/quakevr/flashgrab/flash_grab_test.py <agent>` sweeps the off hand round the lamp at 11 torso turns (and the main
hand catching it on its way home) and fails on any spot lit and not taken; `vr_flashlight_probe [tag]` prints what it
reads (`presslit` / `pressgame`: lit, the game's grip winning, at the hand's last press). Between trials it
puts the torch home with `vr_flashlight_home` (turning the flashlight off and on keeps where it is, as it is saved).

## Wrist gadget

Wrist gadget: `vr_gadget_info` prints its screen's centre and axes (right = along the forearm, up, out). To bend the
wrist in the mock without moving it, turn the controller about the wrist: a one-off script (not kept) made
such `vr_mock_hand` poses (flexion, deviation, twist about the forearm's own axes, from a straight wrist found by
`straight.py`). `vr_gadget_fps 2` with `host_maxfps 45` or a `timerefresh` checks the Detailed counter's LATE and spikes
(the mock doesn't tell a refresh: 90 Hz is assumed, and it paces at about 64 Hz, so every frame is late there).

## Melee fixes

Melee fixes (ROUND21.md, "Melee fixes: flashlight, axe on walls, gibs"): the tests' motions come from
`Misc/quakevr/motion_synth.py` (`--settings-from <ironwail.cfg>` writes them for a config's hand calibration, `--mock`
also writes a `vr_mock_play` script, `--name` the file's name). A weapon into a wall: `chop_horizontal`,
`chop_diagonal`, `chop_overhead` with `--weapon axe|mjolnir|sword|shotgun`, played with `setpos 100 106 48 0 90 0;
wait20; vr_motion_play <take> noplace yaw 90` in the firing range (its north wall 22 units ahead of the player's
origin; `noplace` keeps the player there and `yaw 90` turns the take to face the wall: without it a synthetic take
faces yaw 0). The flashlight (a take can't carry it, and playback's first press would send it home): take it first
(`vr_mock_fingers off 0 0; vr_mock_hand off -0.066 1.05 -0.072 -80 0 0; wait40; vr_mock_button off grip 1; wait20`;
`vr_mock_button off secondary 1`, then 0, flips the grip), then `setpos 221.2 -656.7 41 0 180 0` (the dummy 0.95 m
ahead) and `vr_mock_play <punch_straight_off | palm_shove_2h_torch | palm_shove_torch_only>.mock`; for the gripped-fist
comparison `+graboff; vr_mock_fingers off 1 1; vr_mock_button off grip 1` instead. A gib on the floor: `setpos 316 -556
56 0 180 0`, `vr_mock_hand off -0.05 0.45 -0.45 0 0 0; +graboff; vr_mock_button off grip 1; impulse 245` (a destroyable
gib in the off hand; `impulse 252`'s test gibs don't take damage), `-graboff; vr_mock_button off grip 0; wait120` (it
lies 0.45 m ahead), then the main hand (`+grabright; vr_mock_button main grip 1`, or the axe: `vr_weapon_grip_mode 1;
impulse 9; impulse 152` first) and `vr_mock_play punch_down_gib.mock` or `chop_down_gib.mock` (`--weapon axe`).
`developer 1` prints `melee event: ... a wall` / `a gib`, `gib: struck by a blow`, `flashlight: taken`; `developer 2`
also `melee debug: going down at ... onto a surface facing ...: strikes|passes` (the wall rule for points going down).
Note that `setpos` turns noclip on (QuakeSpasm's), which these tests don't mind.

need `notarget` off. Thrown things onto a floor gib: the gib as in "Melee fixes" but 0.9 m ahead, `vr_mock_look 65 0`,
then the axe (`impulse 152`) or a sword (`impulse 163`) gripped at `vr_mock_hand main 0.1 1.7 -0.55 70 0 0` and a
`vr_mock_play` that moves the hand to `0.05 1.1 -0.75` in 0.12 s and lets go of the grip there (a box: `give s 100`,
`vr_test_spawn 101; impulse 241`, wait 2 s for it to become grabbable, `vr_rigid_place item_shells main` and grip;
a gib: `impulse 245` in the off hand); `developer 1` prints `gib: hit by thrown_weapon for 69.2, 0 left`,
`vr_debug_box3d 1` also `box3d: ... touch, at 0 and 293 u/s (11 and 146 after the step)` for two props meeting.

## Deflection, grenades and ogre aim

Deflection, grenades and ogre aim (ROUND21.md, "Deflection by blows and bashes; catching grenades; ogre aim"):
`impulse 246` fires `vr_test_projectile`'s kind at your face from 300 units (0 a knight's spike, 1 a laser, 2 a
scrag's spit, 3 a vore's ball, 4 an ogre's grenade, 5 a zombie's flesh; lobbed ones on the arc that reaches you) from
`vr_test_projectile_side` degrees to your left of ahead (`impulse 247`: a hell knight's spike at 300 u/s).
`impulse 240` makes the nearest ogre or zombie throw at you now (an ogre from the dispenser: `vr_test_spawn 1;
vr_test_spawn_dist 200; impulse 241`, with `notarget` it waits; `skill 0` so it isn't a multi-grenade ogre, or
`vr_test_projectile 6` for one). `vr_rigid_place ogre_grenade main` puts the grenade in the main hand (grip to catch
it). `developer 1` prints `deflect: <what> by a swing|bash, in <v>, out <v>`, the weapon's point, velocity and face
(swings) or the push (bashes), `deflect: aim assist towards ...`, `lob: <ogre> at player, <across>, <up>: the lower
arc|the higher arc|out of reach, <deg>, <s>; <u/s> <v> (Quake's <v>)`, `grenade: caught in hand <h>, the fuse <s> ->
<s>`, `grenade: let go of at ...`, `grenade: <what> hits <whom>`, `went off in player's hand`, `first bounces at`.
Drive batting and bashes with `vr_mock_play` in real time (`host_maxfps 90`, not `vr_fixed_frames 1`, which runs the
game's clock apart from the play's): one-off generators, not kept: `projectiles/gen.py B|P|W|A` (swings, one-handed bashes,
two-handed parry bashes, the aim assist; round 20's poses, so it sets and prints the old hand settings),
`gren.py fly|place|force|hold|regrab|show`, and `ledge.sh above|below <aim 0|1>` (vrclimb's platform and trench).
Catching versus deflecting, returned grenades, bash direction (ROUND21.md, "Catching versus deflecting; returned
grenades; sword bash direction"): a one-off `projfix/t.py C|W|D` (not kept) printed the console script and wrote the play.
- `C`: an empty main hand (`vr_weapon_grip_mode 1; impulse 150`) meets `impulse 246` grenades (`vr_test_projectile
  4`, aimed 16 units ahead of the face and 10 down; the hand at `0.02 1.33 -0.66`): held out still, reaching, open or
  closing, punching, shoving; the open palm is `160 -90 0` (Gun Angle 70).
- `W`: two- and one-handed bashes against a spike (old hand settings). Round 20's poses draw the blade a few degrees off
  the pose asked for, so compare the logged blade axis with the direction sent.
- `D`: throw back vs the launcher, `CASE=gl` for the launcher (`impulse 9; impulse 158`, the grip held, `+attack`),
  `EXTRA="vr_grenade_return_full 0"` or `EXTRA="impulse 255"` (Quad), with `vr_debug_shots 1` for `damage: ...`.
- `developer 1` prints:
  - `grenade: <what> caught in flight by hand <h> (the palm's reach, <d> units off | the palm's grip, <s> s after it met
    it | touched)`;
  - `grenade: <what> stopped by the open palm of hand <h> at <u/s> (facing it <cos>)`;
  - `drops from the open hand`;
  - `thrown back | batted back by a <how>: goes off as your launcher's`;
  - `deflect: off the blade <axis> (two hands: its middle | where it met), its point <t> along moving <v>: sent <dir>`.

## Weight, heavy weapons and sticky grips

Weight (ROUND21.md, "Weight: spring model, stamina, held object offsets; explosive boxes"): `vr_weight_test [csv]`
runs the spring alone (shotgun, rocket launcher, a 40 kg box; one and two hands; stamina 100/50/25/0; 45/72/90/144 fps)
and prints lag, overshoot, settling, sag, jitter and the snap (`csv`: every frame into `weight_test.csv`).
`vr_debug_weight 1` writes each holding hand's target and drawn pose, a line a frame, to `weight_trace.txt` (2:
printed too); `vr_debug_weight_stamina <0..1>` (retired cvar: vr_debug_weight_stamina) sets the stamina the weight sees (-1: the game's). A swing:
`vr_fixed_frames 1`, `impulse 160` with `vr_weapon_grip_mode 1; impulse 9`, a `vr_mock_play` of the main hand (and the
off hand on the foregrip at `0.09 1.37 -0.83 70 0 0` with `+graboff; vr_mock_button off grip 1` for two hands); one-off
scripts (not kept) read the trace. The canary takes with the old hand settings: the kit's `eval.sh` (with
`vr_gunangle 39.5; vr_gunyaw 4`, every `vr_handcal_*` 0). Explosive boxes in the firing range: `vr_physics_spawn misc_explobox`, then
`vr_rigid_place misc_explobox 240 -456 17.5` with the player at `setpos 300 -440 45 0 180 0; noclip` (clear of the
dummy); a push: the main hand from `0 1.7 -0.3 70 0 0` to `0 1.7 -1.9` in 1 s; shoot with `+attack` (the mock's
trigger button didn't fire here after `setpos`). `vr_physics_list` with `vr_debug_box3d 1` prints each prop's mass
(and whether Held Object Offsets set it) and throw share; `vr_physics_forcegrab <what>` whether the force grab may take
each; `developer 1` prints `explobox: hit at <m/s>` and `explobox: blows up at <where>`. The Held Object Offsets page is
`menu_vr 41`.
Heavy weapons: wrenched out, sticky grips (ROUND21.md, "Heavy weapons: wrenched out, sticky grips, heavy melee"): the
weapon must be gripped in the mock (`+grabright; vr_mock_button main grip 1; impulse 162`: the laser cannon; 164 the
chainsaw), the main hand aimed level (`vr_mock_hand main 0.20 1.20 -0.40 70 0 0`; the cannon's foregrip is then at
`0.294 1.16 -0.847`). `vr_debug_weight_drop 1` (retired cvar: vr_debug_weight_drop) prints each hand's fastest turn against its limit and each weapon
wrenched out; `vr_debug_2h_grip 1` each grip taken and why one let go, 2 also where the grip is from the helping hand
(world units) four times a second. `Misc/quakevr/heavy_drop.mock` (swings, a twist, the stick's turning, a snap),
`heavy_2h_chop.mock` (two-handed chops, the main wrist 55 degrees ahead, then pulled off at rest) and
`heavy_2h_snap.mock` (a two-handed snap: wrenched out, handed off) with `vr_mock_play`, `wait800`.
`heavy_wrist_snap.mock` (the laser cannon in one hand, `vr_weight_drop 0; vr_debug_weight 1`: fast wrist snaps and back, each
`weight: main put back in the hand`, never a whole turn: `weight_trace.txt`'s ang_deg stays under 165); `vr_weight_test`'s
wrist-snap table: its `long` column must be 0.
Heavy handling (ROUND22.md, "Heavy weapons: struggle, droop, recoil, two-handed swings"): `vr_heavy_test` (offline
table per weapon). In game: `map vrfiringrange; setpos 300 -440 45 0 180 0; +grabright; vr_mock_button main grip 1;
vr_ad_test 128` (the hammer; 129 the mace), `vr_mock_hand main 0.20 1.20 -0.40 70 0 0`, two hands `vr_mock_hand_to off
heldspot 0; +grableft; vr_mock_button off grip 1`, a shambler `vr_test_spawn 3; vr_test_spawn_dist 40; impulse 241`,
then `developer 2` and a play from `Misc/quakevr/heavy_swings_gen.py` (`meleearc:` and `heavy two-handed strength`
lines). `vr_debug_weight 2` prints each hand's pitch below the controller (the droop); kicks: `vr_weaponfx_test 1` with
`vr_debug_weight 2` prints `heavy kick`.
Spring only; Weapon Weights and Held Object Weights; weight and damage (ROUND21.md): the pages are `menu_vr 42` (Weapon
Weights) and `menu_vr 43` (Held Object Weights; `menu_vr <page> <row>` scrolls). `vr_weight_table` prints every weapon's
and prop's mass, its damage multipliers (the curve, times its own Melee and Throw Damage x) and its speed factor (heavy
leniency), then the level's other things with their mass as the game has it (Box3D's). `vr_weight_test` takes each
thing's own spring multipliers (`vr_wofs_w_stiff_07 2` changes the rocket launcher's rows, `vr_prop_damping_01 0.5` the
box's). A slow heavy club: `vr_weapon_grip_mode 1; impulse 9; impulse 152` (the axe), `vr_wofs_w_mass_01 20` **after**
the map has loaded (a test base's old `vr_wofs_version` resets the slots at the first lookup), a grunt at
`vr_test_spawn 0; vr_test_spawn_dist 24; impulse 241` from `setpos 300 -440 45 0 180 0; noclip`, and a `vr_mock_play` of
the main hand from `0.35 1.35 -0.30 70 35 0` to `-0.25 1.35 -0.45 70 -35 0` in 0.3 s (eased); `vr_weight_lenient 0`
for the old thresholds. A slow throw of the explosive box: `vr_physics_spawn misc_explobox 150 200; vr_rigid_place
misc_explobox main 0 3 0; +grabright; vr_mock_button main grip 1`, a grunt at `vr_test_spawn_dist 70`, and the hand from
`0.15 1.25 -0.25` to `0.15 1.45 -0.75` in 0.12 s, then `button main grip 0` and `-grabright`; `developer 1;
vr_debug_shots 1; vr_debug_box3d 1` print `box3d: ... misc_explobox hit ... monster_army at <m/s>`, `explobox: thrown
into monster_army at <u/s>: <damage>` and the damage. The round's play and script generators were one-offs, not kept.

## Wall torches

Wall torches by hand from every side and press time: `bash Misc/quakevr/walltorch_grab_test.sh <agent>` (ROUND21.md,
"Wall torches: a grip on the way takes it"; vrfiringrange's torch at -590 -760 75, `vr_mock_hand_to` reaches; prints
taken of 120). Wall torches (ROUND21.md, "Wall torches you can take"): e1m2's torches are edicts 52 (1706 -206 316: pull it by hand
from `setpos 1714 -190 312 0 243 0; noclip` with the main hand at `0.0 0.8 -0.6 70 0 0`, `+grabright; vr_mock_button
main grip 1`, then the hand back 10 cm), 53 (2134 -34 316: force grab it from `setpos 2047 -84 312 0 30 0; noclip` with a
`vr_mock_play` that points the hand at it, `cmd +attack`, flicks it up 0.3 m in 0.1 s, then `cmd +grabright` and the
grip; the mock's trigger button doesn't lock on here, `+attack` does) and 156 (2134 -474 316). `vr_rigid_place 53 main 0
0 0` then the grip puts a lying torch back in the hand. `developer 1` prints `walltorch: ...` (gripped, pulled out,
blow n of 5, dying at t, out at t, taken again, lit again) and `wall torch: its wall's crackle ... silenced` (with
`-Sound`); `vr_debug_shots 1` the blows and `by vr_burn` (its fire: Burning below); `vr_debug_torch_lights 1` (retired cvar: vr_debug_torch_lights) every torch light (radius,
colour, taken, shadowed). A monster to strike: `vr_test_spawn 0; vr_test_spawn_dist 34; impulse 241`; `god; notarget`
and `gl_cshiftpercent 0` keep the screenshots clear of its shots. Two torches in hand: 52 by the main
hand as above, then `vr_rigid_place 53 off 0 0 0; +graboff; vr_mock_button off grip 1` (taken from its wall at the off
hand); let go of with `vr_walltorch_die_time 0.3` it goes out; taken again the same way and held at `0.2 1.3 -0.4 70 0 0`
(the main at `0.2 1.2 -0.4`), `developer 1` prints `walltorch: lit again from a burning torch` (the kit's
`scratch/heldphys/torch.sh`).

The map's flames lighting a torch again: e1m2, torch 53 taken

and let go of (`vr_walltorch_die_time 0.3`) until out, placed back in the off hand (`vr_rigid_place 53 off 0 0 0`) at
`setpos 1400 -128 384 0 0 0` with the hand at `0.0 1.3 -0.4 70 0 0`, then `setpos` 3 units at a time to x 1448: `developer
1` prints `walltorch: lit again from a flame` at x 1436 (the light_flame_small_yellow at 1456 -128 406).

## Burning

Burning (ROUND21.md, "Burning: flames spreading over the body ..."): `developer 1` prints `burning: <class>: flame n at
<where> (on it | off it, scale s)`, `lit (a blow | a touch | a missile) by <who>: burns till <t>, n flames`, `burns for
<damage> (n flames, health h)`, `died burning`, `out (<why>)`. `vr_burn_test 1|2|3` sets the nearest monster or corpse on
fire as a blow, a lava nail or a touch would; `4` prints how it burns; `5` loads lava nails in the main hand's nailgun
(`impulse 9; impulse 156; wait60`, then `vr_burn_test 5` and `+attack`). A corpse: `vr_test_spawn 0;
vr_test_spawn_dead 1; vr_test_spawn_dist 96; impulse 241; wait5; vr_test_spawn_dead 0` (the wait: the impulse runs next
frame). Touch: e1m2's torch 52 in the main hand (as above), `setpos 1740 -175 290 0 30 0; vr_burn_touch 1;
vr_mock_hand_to main 1775 -150 320` puts it in the ogre. The kit's `scratch/burn_torch2.sh`, `burn_lava.sh`.

Crates and nails (part 2): `vr_test_spawn 109` puts a crate with one on it ahead (`107` a small one), `vr_burn_test 1`
lights the nearest (`vr_burn_crate_time`, `vr_burn_crate_spread` short to see it spread and break; `developer 1`:
`lit (a burning crate)`, `burnt through: it breaks`). `vr_burn_test 6` shoots a nail through the nearest lit torch's
flame (`a nail through a flame ...: a lava nail`), `7` prints where that flame is. A torch in the off hand past the
nailgun's muzzle: the kit's `scratch/burn_nailtorch.sh "vr_mock_hand_to off 1768 -162 298"` (e1m2, at the ogre).
The nails' fizz is heard only with sound (`run.sh -Sound`; `snd_show 2` lists `vr/nail_sizzle*.wav` on the torch).
Crates' pieces (burning part 3): `vr_burn_test 8` smashes the nearest crate (plain pieces), `9` burns it through now
(charred pieces), `10` counts the pieces (charred, burning, how many have wood within Pieces Catch Within), `11` fires
a lava nail of yours down at the nearest piece (`lit (a missile)`, no `a piece bursts`; a charred one bursts); test 1
on an explosive box: `an explosive box (metal) can't burn`. The kit's `scratch/crateburn2/t1.sh` .. `t4.sh`, `shot.sh`.
The heat haze with the eye in a burning corpse's flames: `haze_in_flames_test` (haze on/off
eye-image pairs; a share in the tens of percent at poses 1-6 is a patch over the view: ROUND21.md, "Black patches
standing in flames").

## Incandescent blades

Incandescent blades (ROUND22.md, "Incandescent blades"): `hotblade_test [case regex]`
(27 cases and `shots`, ~9 min, each PASS/FAIL; logs in `scratch/hotblade/`). `vr_hotblade_test <n>` (Debug > Tests > Incandescent
Blades; `developer 1` prints `hotblade: ...`): 1 heats the held blades, 2 quenches, 3 reports each hand's weapon (heat,
glow, time left) and the holsters' glow, 4 puts them in their fade, 5 holds them half built up (screenshots), 6 lands a
main-hand blow of base 20 (+ the heat's extra) on the nearest monster or corpse, 7 moves you (use `noclip`) so the main
hand's blade is in the nearest map flame or wall torch, 8 in lava near you, 11 in slime or water, 9 takes the nearest
wall torch into the off hand (`+grableft; vr_mock_button off grip 1` first), 10 brings the off hand's torch's flame round
the blade (in-game only: it queues `vr_mock_hand_to off by ...`, which in a test script runs after the script's end;
the suite passes the printed move itself). Places: e1m2 (a map flame: test 7 from the start, `setpos 1714 -170 312 0 243
0` a wall torch), e1m7 `setpos -50 48 40` (lava), e1m1 `setpos 200 2820 0` (slime). Real swings: `motion_synth.py
chop_overhead --weapon axe` at the firing range's dummy, heated by `vr_hotblade_test 1` repeated through the take (the
take equips its own axe: a new record): 29.6 cold, 44.4 hot, `burning: monster_army lit (a blow)`.
His tweaks (ROUND22.md, "Incandescent blades: his tweaks"): `vr_hotblade_report` prints what the client draws (each
glowing blade: hand, holster or lying; the heated part's length of its grip-to-tip line and its vertices of the model's; its
light; the hand's grip and muzzle against the blade's ends) and the embers and trail particles of the last second and
since. `vr_hotblade_test 12` lists the blades lying about (heat, glow, the glow sent), 13 throws the main hand's weapon at
the nearest monster (1.5x the full-damage speed, from 24 units short of it, rigid as a real throw: use e1m2, whose start
has no weapons lying near the spawned grunt), 14 drops it at the hand. A swing for the trail: the mock hand swept 10 cm
and 5 degrees a frame (the suite's `W`). `hotblade_test shots`: composites in `scratch/hotblade/shots_*.png`
(each blade from the side with `vr_mock_camera 0.8 1.5 -0.7 10 90`, the hand at `0.1 1.4 -0.4 0 0 0`; the chainsaw pitched
60; the dropped axe; the trail).

## Hands and weapons as bodies, pushes by mass

Hands and weapons as bodies (ROUND21.md): `vr_debug_box3d 1` prints each reach body made (`main hand's reach body:
weapon at ... (its box), the palm facing ...`) and each swing's strike (`... strikes 199 ogre_grenade at 235 u/s: 340
u/s after`); `2` each frame's move and each contact. A palm turned up: the main hand `vr_mock_hand main 0.1 1.2 -0.45 0
-153 -90`, the off hand `vr_mock_hand off -0.1 1.2 -0.45 0 -13 90` (Gun Angle 70). A floating grenade to bat:
`vr_test_projectile 4; impulse 246; wait3; sv_gravity 0; vr_rigid_place ogre_grenade 296 -545 84` in the firing range
with the axe (`vr_weapon_grip_mode 1; impulse 9; impulse 152`) at `vr_mock_hand main 0.1 1.3 -0.45 70 0 0`, `vr_deflect
0`, and a `vr_mock_play` moving the hand to `0.6 1.3 -0.45` (the kit's `scratch/heldphys/bat.sh`, `speeds.sh`). The
two-handed grip: `vr_dumpview` prints each hand's `two-handed <0..1>, helping <0|1>, empty <0|1>` (`grip.sh`).
Pushes by mass (ROUND21.md): `vr_debug_box3d 1` also prints each prop a hand's body pushed (`199 ogre_grenade (40.0 kg)
hit by 4.0 kg: 189 u/s gained, x0.09: 17 u/s`; `shoved` for the steps after, capped by `vr_box3d_push_force`), the swing's
strike's share (`(x0.77 by mass)`) and a QC poke's (`that push by 3.0 kg against its 40.0 kg`). The same grenade
made heavy: `vr_prop_mass_04 40` before `vr_test_projectile 4` (the kit's `scratch/heldphys2/flick.sh <kg>`); an
explosive box ahead: `vr_test_spawn 102; vr_test_spawn_dist 34; impulse 241` punched with `poke.txt` (`box.sh`).

## Held weapons and props against the level

Weapons and props against the level (ROUND21.md, "Held weapons and props against the level"): `vr_debug_gun_wall 1` (retired cvar: vr_debug_gun_wall)
prints each frame a hand's weapon is held out (`gunwall: main hand moved 9.94 (up 9.94, across 0.00) units; depth 0.00;
lowest point 0.40 over the surface below`), `2` every frame. The prop table's edge: `map vrfiringrange; setpos -476 -760
41 0 -90 0; vr_weapon_grip_mode 1; impulse 9; wait2; impulse 154` (the shotgun), then `vr_mock_hand main 0.2 <1.10 down
to 0.60> -0.45 70 0 0` (its top is z 49, its front edge y -782; a func_wall of `maps/vr_proptable.bsp`). A held gib there:
from `setpos -476 -770 41 0 -90 0` grip at `vr_mock_hand off -0.1 1.2 -0.45 0 -13 90` (`+graboff; vr_mock_button off grip
1; impulse 252`), then `vr_mock_hand off -0.2 <height> -0.95 70 0 0` (`vr_debug_carry 1`: the prop's lowest corner). The
kit's `scratch/heldenv/` (`tilt.sh`, `mkprop.sh`, `palm.sh`: a gib on the palm, `vr_model_collide_rest 0|1`).
Held props meeting: `vr_debug_carry 1` prints `held: 199 and 198 meet` / `apart` and, each frame they touch, how deep
and how far each is drawn moved (`meet.sh`: a gib put in the main hand by `vr_rigid_place new main 0 0 0` and the
grip, a head in the off hand by `impulse 252`); `vr_debug_carry 2`'s `carry_trace.txt` has each drawn hand off its
controller. A held club never dropped on a monster: `mon.sh` (a gib made a club by `vr_prop_tip_x_34 4`, swung and
stabbed through a shambler 20 times; `impulse 252` at the end prints nothing while the hand still holds it).

## Rocks and bricks, the firing range's prop area and .ent overrides

The firing range's prop area (ROUND21.md, "Bricks in the palm; the grenade pouch's turn; the firing range's prop area"):
every rock and brick on a table, three wall torches and both explosive boxes: `map vrfiringrange; setpos -476 -760 41 0 -90 0`
stands at the table (`vr_debris_list` lists the pieces on it).
Rocks and bricks (ROUND21.md): `vr_debug_debris 1` prints a line per map (pieces, spots, rejections by reason, the
time, the layout's hash, the server's spawn time), `2` each piece (model, skin, place, turn, size, the way out of its
wall); `vr_debris_list [lit]` lists the pieces in the map with the light where each lies. A `vr_debug_debris 2` log gives
each piece's place for `setpos` commands looking at it (the round's view and timing scripts were one-offs, not kept). Hold one: `vr_rigid_place vr_rock
main 0 0 0; +grabright; vr_mock_button main grip 1` (bricks: `vr_brick`, in a map that has them), with the off hand
out of the way; punches and throws: `debris/motions/punch2.mock`, `throw.mock` (`vr_mock_play`, the old hand settings
set as `motions/hc.txt`), a grunt from `vr_test_spawn 0; vr_test_spawn_dist 36; impulse 241` on flat ground
(`setpos 340 1350 -200 0 180 0; noclip` in e1m1). A worldspawn's `_vr_debris` without editing a map: a
`maps/<map>.ent` override (`external_ents`).
A plain `maps/<map>.ent` that names a brush model the map lacks (`*N` past its submodels: one left over from an older
version of the map) is ignored with a warning (`... doesn't match this map (references *36, the map has 28): ignored`);
the `.ent` files we ship are `<map>@<crc>.ent`, which apply only to their `.bsp` (`Misc/quakevr/entfile.py` prints the names).

## Held props' grips and Align Sights to My Aim

Align Sights to My Aim (ROUND21.md): `vr_sight_align [start [main|off] | apply | cancel | undo]` runs the Weapon Offsets page's capture (the mock hand must be lowered, then raised and held 0.4 s, for each capture; `vr_sight_align_captures`), `vr_sight_check [main|off] [size]` prints the sight line against the dominant eye (`vr_dominant_eye`), where the sights and the laser land in that eye's image, and the laser against the line; `vr_sight_lines` lists every weapon's line; `vr_show_sight_line 1` draws them. Higher eye images: `vr_mock_eye_size 2048; vr_restart`, then `vr_eyeshot 1`.
Held props' grips (ROUND21.md, "Held props: grip modes, live offsets, palm grip, torch handle"): `vr_grip_frame` prints
each hand's grip frame (the palm, its normal, the grip channel); `developer 1` prints `grip: taken|placed again ...` (the
mode, the place taken and held, the prop's axes in the hand, the settings generation and frame), `props: <cvar> <value>
(generation, frame)` for each prop setting changed, and `held: <ent> placed again ...` from the client. In e1m2: rock3
is entity 274, rock5 245, the half brick 220, a whole brick 214, the wall torch 53 (taken off its wall first:
`torches/fg.play` from `setpos 2047 -84 312 0 30 0`). One in the palm: `vr_rigid_place 274 main -1.5 1.4 -2 <pitch>
<yaw> <roll>; +grabright; vr_mock_button main grip 1` (no wait in between: it falls). Close cameras on the main hand at
`vr_mock_hand main 0.15 1.2 -0.45 70 0 0`: `vr_mock_camera 0.35 1.15 -0.45 25 90` (outside), `-0.05 1.12 -0.45 25 -90`
(the palm's side), `0.15 1.18 -0.68 30 180` (the front); `r_fullbright 1` lights them.

## Hand grenades: the pouch and shooting grenades

An unarmed hand grenade's trail: `developer 1` prints `grenade <n> (progs/grenade.mdl, skin <s>): smoke trail on|off`.
Hand grenades from the back pouch (ROUND21.md, same title): the round's scripts were one-offs, not kept;
their `gen.py` wrote the `vr_mock_play` files (from `throw_plays.py`'s `throws.txt`: `python Misc/quakevr/throw_plays.py
--gunangle 70 --out throws.txt` first): a hand to the pouch at `vr_mock_hand main|off 0 1.0 0.2 0 0 0` (Gun Angle 70;
`vr_dumpview` prints `grenade pouch at ..., main hand <d> units off (hotspot 11)`), `+grabmain`/`+graboff` there takes
one, `+attack`/`+offhandattack` pulls the pin, the throw lets go with `-grabmain`/`-graboff`. `run1.sh <play> <png>
["<console commands>"] ["<spawn>"]` runs one in vrfiringrange from `setpos 190 -560 41 0 90 0` with 10 rockets and a
grunt 300 units ahead (`vr_test_spawn 0; vr_test_spawn_dist 300; impulse 241`); `runall.sh` runs them all into
`logs/`. `developer 1` prints `grenade: hand grenade taken from the pouch by hand <h>, <n> rockets left`, `the pouch
is empty`, `hand grenade armed (the pin pulled | the lever flies off ...)`, `a hand grenade let go of unarmed: a dud`,
`hand grenade put back in the pouch`, `an unarmed hand grenade back in the pouch at the level's end`, and the grenades'
own lines (`hits`, `goes off`, `went off in player's hand`); `vr_debug_shots 1` the damage. A dud rolls into the grate
at the start's feet (`edict <n>` prints where): reach it at `vr_mock_hand main 0.03 -0.14 0` (the mock's floor is 7
units over the map's there). The pouch from behind: `vr_mock_camera 0.25 1.15 0.95 8 15`; `give r 0` shows it empty.
The grenade's turn from the pouch (`vr_grenade_pouch_hold_*`): `developer 1` prints `grip: from the pouch <n> ...
its x ..., its z ...` at the take and `grip: placed again` as a slider moves. `vr_carry_check` prints the drawn place and axes in the controller's
frame (`drawn in the hand ...`): the same for any turn of the hand reaching in (round 21, "Menu button back to the game;
...the pouch grenade's fixed turn"). Carried pickups at the pouch:
`vr_rigid_place item_health main 0 3 0; +grabright; vr_mock_button main grip 1`, the hand to the pouch as above, then
`vr_mock_button main grip 0; -grabright`: `carry: into the pack` and the pickup's message.

Shooting grenades (ROUND21.md, same title): `impulse 210` shoots the nearest grenade from your eyes
(`vr_test_grenade_shot`: 10 a pellet, 1 a nail, 0 a rocket, 4 a laser); `impulse 211` puts a dud hand grenade on the floor
`vr_test_grenade_dist` ahead (taken from the pouch into the empty off hand and let go of unarmed). `developer 1`
prints `grenade: <class> set off by <who> (<how>) ... (<fuse left or a dud>, <speed>)` and `... goes off at ...`. The
three cases: `vr_test_projectile 4;impulse 246;wait12;impulse 210` (an ogre's in flight); the launcher
(`vr_weapon_grip_mode 1;impulse 9;impulse 158;wait60;vr_mock_hand main 0.10 1.40 -0.32 70 0 0;wait30;+attack;wait3;
-attack;wait110;impulse 210`); `vr_test_grenade_dist 600;impulse 211;wait300;impulse 210` (a dud from 600 units).
Debug menu; quad sound; grenade catch default; no empty-hand deflection (ROUND21.md, same title): the round's scripts
were one-offs, not kept.
- `t.py N|W|Q` prints the console script and writes the play (it uses `projfix/t.py`'s poses and `r20/gen.py`):
  `N` empty hands (punch, two-palm shove, still fist, reach) and the shotgun (thrust, an off-hand shove beside it)
  against `impulse 246` spikes and ogre grenades; `W` projfix's bashes with a sword (old hand settings, set and printed;
  `EXTRA="vr_fixed_frames 1"` makes the numbers repeat to float noise, for A/B against a base build); `Q` Quad
  (`impulse 255`): the sword held with `+attack` and no swing, a sword blow at a grunt, the fist with `+attack`, a
  shotgun shot. `vr_debug_shots 1` (with `developer 1`) prints `quad sound: a shot | a blow landed | a bash or shove
  hurt | the hook bit`.
- `m.sh`: the config test. It writes a config as the previous version saved it (`vr_cfg_version "34"`,
  `vr_grenade_catch "1"`), runs a script, and plays another copy of the game from the shell: on a marker in
  `qconsole.log` it edits `vr_grenade_catch`, `vr_deflect` and `vr_melee_speed` in the file, while the game has set
  `vr_melee_speed 2.9` itself; `writeconfig` then prints `<cvar> "<value>": from another copy of the game (this one left
  it at "<value>")` for the first two and keeps 2.9. The markers carry the run's time (a previous run's log is still
  there while the kit waits for a slot).
- Menu buttons in a script: `menu_vr <page> <label prefix>` selects the row, then `vr_mock_button main primary 1`, a
  few frames, `0`. A button's command goes ahead of the script's waits (`Cbuf_InsertText`), so its output follows
  the click. The Debug pages are 64 and 66-71.

## Hands, teleporters and climbing stamina

Hands, teleporters and climbing stamina (ROUND21.md, "Hands: both work; props through teleporters; climbing stamina"): `vr_debug_hands 1` (2: every frame) prints each hand's state as `hands <time> <hand>:
...` lines, ending with what climbing makes of a grip; `vr_climb_debug 1` says why a grip is refused. The hand-state
matrix is `hands/gen.py` (writes the plays: an action, then both hands on vrclimb's ledge, a health box in each hand,
then in both) and `hands/mrun.sh <suffix> <action...>` (actions `base fgoff fgmain wpnmain wpnoff wpnkeep save climb`;
`summ.py` prints the verdicts). A force grab in the mock: point the hand at the thing, `+offhandattack` (off) or
`+attack` (main), move the hand up 0.3 m in 0.1 s, then the grip (`hands/fg_off.txt`). Teleporters: `tele/tele.sh <tag>
main|off|two|flash [start|e1m1] [edict] [what]` holds a thing (`vr_rigid_place new`: a brick in start) and walks
through start's skill teleporter `*2` (`setpos 544 1376 24 0 0 0`, a 90-degree turn) or e1m1's `*20` (walked into from
`setpos 1312 1030 -408 0 90 0`); `tele/torch.sh` takes e1m2's wall torch 52 through its teleporter `*1`; `walk.sh`
walks with a brick in both hands. Two hands on a brick in start: the main hand at `0.20 1.30 -0.45 70 0 0` with
`vr_rigid_place new main 0 0 0`, the off hand at `0.14 1.30 -0.56 70 0 0`. Climbing stamina: `stamina/st.sh <tag>
<play> [cvars] [waits]` (plays `hang`, `stand`, `regrab`, `gadget`; `vr_climb_debug 1` prints `climbstamina` lines
at every 10 spent, 2 every frame); `vr_gadget_screen_dump <name>` writes the gadget's screen. The 13 climb scripts:
`climb/set.sh <suffix>` (`EXTRA="vr_climb_stamina 0"` adds cvars) and `climb/cmp.sh A B`. `edict <n>` with a number past
the live edicts ends the game (`PR_SwitchQCVM: A qcvm was already active`): use numbers you have seen.

## Hardcoded limits

Hardcoded limits (ROUND21.md, "Hardcoded limits audit"): `vr_limits` (Debug > Reports > Limits) prints each limit's
usage, peak and maximum, highlighted from 80%. Overflows that used to be silent (temp entities, dynamic lights, the
datagram) print `Limit reached: ...` once a session. Stress tests: `vr_limits stress <n>` makes n more cvars
(`qvr_stress_00000`..., not saved), `vr_limits time` prints the milliseconds since the last one (`vr_limits time; exec
big.cfg; vr_limits time`), `vr_limits cvarlen <name>` gives a value's length (a print stops at 4095 characters). There
is no `set` command: a config line sets only an existing cvar. `vr_physics_spawn item_shells <dist> <left>` 320 times
in e1m1 moves 320 props (the datagram peaked at 16.5 KB of 64 KB).

## The HUD in the headset, shimmer and menu sharpness

The HUD in the headset (ROUND21.md, "No flat HUD in the headset; the map's flames light torches; the pouch's turn"):
Shimmer (edge crawl, texture sparkle; ROUND21.md, "Shimmer at the pier and the bridge"): `shimmer_test [--exec cfg] [--region "x y w h"] name="commands" ...` loads the map (vrstart's pier by
default), pauses, takes the left eye at six half-pixel head turns and prints, per config, the share of pixels popping
by more than 16 and 32 levels between turns (the shimmer); e.g. `base="echo base" msaa4="vid_fsaa 4"`. The menu's
sharpness (ROUND21.md, "The menu sharp in the headset"): `vr_mock_eye_size 2048; vr_restart`, `menu_vr`, then
`vr_menu_resolution 0` / `1.5` and `vr_eyeshot 3` each; `developer 1` prints the canvas's size when it is made.
`vr_eyeshot 3` saves both eyes with the UI (the HUD panel, the menu) as the headset shows them (Debug > Tools > Eye
Images); `hudstyle 0..3` each, then `vr_eyeshot 3; wait5; screenshot`: no HUD in the eyes, the style's HUD in the window

(the mirror and the spectator view, `vr_window_view 2`).

## Profiler, Bullet Time and the spectator camera

Profiler (ROUND21.md, "Profiling: where the time goes"): `vr_profile_csv 1` collects (a row a second) without the
panel; `vr_profile_report [s]` prints the table; the hitch log prints `vr_profile: hitch` lines. The panel is UI, so
`vr_eyeshot` misses it: to see it in a screenshot, `vr_window_view 2; vr_spectator_fov 50; vr_spectator_scale 2;
vr_spectator_rate 1; vr_profile_overlay 2` (the spectator camera, narrow, frames the panel in the 960 x 540 window).
Bullet Time's colour treatment also appears in the spectator camera by default. Graphics > Recording >
Bullet Time Effects (`vr_spectator_bullettime_fx`, archived, default 1) hides it there when off; the headset's
look and both mirror modes stay unchanged. This controls the desaturation, tint and darkened edges from
Combat > Bullet Time, and never adds them for the recording's Time Scale alone. The vignette uses the spectator
viewport, so its centre stays correct at different fields of view and resolution scales, including retained frames.
For paired render checks, use `vr_window_view 2; vr_spectator_rate 1; vr_spectator_fov 105;
vr_spectator_scale 0.75; vr_bullettime_duration 60; vr_bullettime; wait60`, then compare screenshots with
`vr_spectator_bullettime_fx 1` and `0`. Capture both headset eyes with `vr_eyeshot 1` at the same fixed frame
in separate runs. For exact image comparison use `vr_fixed_frames 1; vr_dither 0; r_drawentities 0;
r_particles 0; vr_particles 0; r_dynamic 0` before the map, to exclude simulation variation from the fixture.
The two headset images must match while the spectator colour changes. Check the toggle with
`vr_menu_search vr_spectator_bullettime_fx` and the boards with `vr_menu_path_check maps/vrcalibration.map` (and `maps/vrtesthall.map`).

The spectator camera's own settings: `vr_spectator_rate` (1 every frame, 2 or 3 every 2nd or 3rd, more than 3 at most
that many images a second; the window pass shows the last image between: `window view` outside `spectator` in the
profile) and `vr_spectator_aa` (1 the window's MSAA, `vid_fsaa`; 0 none). Its timings need a real window size: the
kit's run.sh opens 960 x 540 (`vid_width` and `vid_restart` don't change it); a one-off wrapper did (`spectator/runwh.sh
-W 1920 -H 1080`, not kept). Timings need
`run.sh --exclusive`; the mock's frame cap (`host_maxfps` 250) sleeps in 15.6 ms steps in an exclusive run (Windows'
timer), which the report shows as "frame cap" (idle), not work.

## Crash reports

Crash reports (vr_crash.cpp; ROUND21.md, "Crash reports"): every crash and fatal error, in a player's run and a test
run alike, writes `quakevr/crash/<date>_<time>.txt` and a minidump `.dmp` beside it: what failed (the exception and its
address, or the error's message), the thread (main or not, its name), the build, the map, the game folder, the stack
with function, file and line (functions ThinLTO inlined shown as their own `[inlined]` lines; `[module+offset]` on
every real frame, to read again offline with the release's kept `.pdb`: `out\release\<version>\symbols`), the command
line and every module loaded. Kinds: an unhandled exception on any thread (an access violation; a stack overflow, from
a vectored handler), abort() (std::terminate), a CRT invalid parameter or pure virtual call, `Sys_Error` (its dialog
names the report; off the main thread it is reported and ended there, without the engine's shutdown), and a failed
Zancle assert. A dedicated thread made at start writes it (the crashed thread may have no stack left or hold a lock;
it waits 60 s at most). A player's run shows a dialog naming the files; a test run (`QVR_NO_ERROR_DIALOG`, which the
kit sets) shows none and also writes `qvr_crash.txt` in the game folder, which run.sh prints as `ENGINE CRASH`; the
report's head goes to stderr and `qconsole.log` too. A `Host_Error` (not fatal) prints its caller's stack under it.
`vr_crash_test [av | thread | stack | error | threaderror | assert | zassert | abort | purecall | hosterror]` causes each
on purpose (Debug > Profiling and Memory > Crashes).

## The Loading... crash and sound-off blind spots

(ROUND22.md, "The Loading... crash, root cause"). `loading_switch_test` (needs the expansions'
and the rerelease's data, so not in run_test_suite.py) puts the notice (`vr_loading_notice 2`) across every campaign
switch, by the menus' commands and by the hub's teleporters, with sound on and rockets' effects live. A crash in a map's own data (a garbage node,
plane or marksurface) is often the hunk, cache or zone touched from a pool thread: `vr_zone_threadcheck 1` first in
the script crashes at the culprit instead (ROUND21.md, "Map load crash: the cache's LRU list from the pool").

## Menus: centring, scroll memory, shortcuts, flat menu

Main menu centring (ROUND22.md, "The main menu centred, the VR banner beside the buttons"): `togglemenu; wait30;
menu_vr pos` prints `main rows x a..b (middle m; the title's 160)` (m near 160 with room) and, in VR, `banner x .. y ..
(left of the buttons, from x <buttons' left>)` ("under" where the margin is too narrow); flat (`vr_enabled 0`) its
`banner x ..` ends left of the rows' a. `main title and rows y a..b (middle m; the canvas's y c..d, middle n)`: in VR m
near n (ROUND22.md, "The VR main menu centred up and down"); flat a is Quake's 4.

Menus (ROUND21.md, "Menu: scroll memory and shortcuts"): `menu_vr pos` prints the layout (ROUND21.md, "The menus' corner column moved left": where the menu's text starts, the corner buttons' right edge and bottom, beside or over the menu; on a VR page the rows' top and count), then the menu shown and, on a VR page, its
selected row (with the header above it), its scroll and the page Back goes to. While a drop-down list is open (ROUND21.md, "Drop-down lists in the VR menus") a second line gives its row, highlighted choice, scroll and box (menu coordinates, for `vr_mock_laser`). `menu_vr rows` (Debug > Tools > Menu Rows) prints the VR page's rows as drawn (MROW: row, top y, label) and MROWS: rows shown, scroll and its most, the section gap (`vr_menu_section_gap`) and whether the mouse finds each row where it is drawn (`rowAt agrees`). `menu_vr pos` also prints where Back goes (`back to <page>, menu <m_state>` for a menu outside the VR pages), the main menu's row spacing and group gap, Single Player's row, the flat banner's place, the corner's version label (ROUND21.md, "Versions and the menus' version label": its text, box, what the menu draws right to under it, or why it was left out), and the selected slider's setting, its value as shown and its step (`(fine)` while the fine modifier is held); `vr_mock_key <key> down|up` holds or lets go of a key (`shift`: fine steps); `vr_mock_key text <letters>` types letters as a keyboard's text input does (the console's line, Search's box); `vr_console_complete_bench <text> [runs]` (retired cvar: vr_console_complete_bench) times the console's completion hint key by key, the old way too, and checks both agree (ROUND21.md, "Typing in the console no longer stalls"). `menu_vr recent [clear]` prints Search's recent list (SRECENT lines, each row's middle in menu coordinates while Search is shown) or clears it (quakevr/search_recent.txt). `menu_vr list`: every page's number
and place in the tree. `menu_vr dump` prints every page reached from VR Settings and its rows (MDPAGE/MDROW lines);
`python Misc/quakevr/menu_coverage.py before.log after.log` compares two dumps (every setting and action still on a
page, the tree, pages over 30 rows; ROUND21.md, "Menus reorganized"). `menu_vr ids` checks the pages' numbers (titles
once, homes reaching VR Settings; lists the builders the link folded into one address), `menu_vr links` presses every
link on every page and opens every Search entry (each must land on its page), `menu_vr expect <title | closed | main |
levels | panels N>` checks the menu shown (`menu_vr expect done`: the verdict); `menu_shortcuts_test` runs every corner button (laser and stick), the main menu's Download Maps and both sweeps (ROUND22.md, "Menu
pages known by number, not by builder"). Page numbers: 13 Grappling Hook, 23 Weapon
Offsets, 41 Held Object Offsets, 42 Weapon Weights, 43 Held Object Weights, 44 and on the pages added then, 65 Recording. `vr_mock_laser back|search|console|settings|advanced|levels|maps|relighting|toolgun|savedefaults|checklist|spectator|recording|obs`
(or `<x> <y>` in menu coordinates; `frame`: on the panel's frame, where a grip moves the panel, ROUND22.md, "Moving the
menu panel": `vr_menu_panel` prints MENUPANEL, `Misc/quakevr/menu_grab_test.py <agent>` checks it; `off`) puts the main hand's laser on a corner button or a spot, whatever the hand's
pose; then `vr_mock_button main trigger 1` / `0` clicks. `vr_mock_laser kofi` (`vr_mock_mouse kofi click` on a flat screen) points at the version box's Ko-fi link (ROUND21.md, "The menus' Ko-fi link and corner boxes"); with `vr_menu_link_dryrun 1` (and in any hidden kit run) a press prints `menu link: opening <url> (<n>)` instead of opening the browser. `vr_mock_laser update` / `vr_mock_mouse update [click]` point at the update notice above it (shown with `vr_update_test_version 9.9.9`, or a newer feed: `vr_update_url <feed>; vr_update_check_now`; `Misc/quakevr/update_notice_test.py` runs the whole check against a local server). The OBS row above the spectator switch (`vr_mock_laser obs`): `Misc/quakevr/obs_test.py` runs it against a mock obs-websocket server (`obs_mock_server.py`; ROUND21.md, "OBS's recording from the menus"). `vr_mock_button off stickclick 1` / `0` gives the corner
buttons the selection, `vr_mock_stick off 0 -1` (then `0 0`) moves down, `vr_mock_button main primary` presses;
`vr_mock_stick main 0 -1` scrolls a page. Back to Game: `vr_mock_button main menu 1; wait90; vr_mock_button main menu
0`, reopened by `togglemenu`. Across a restart: `writeconfig <file>` writes `vr_menu_positions`; exec that line at the
next start (the kit puts `ironwail.cfg` back after each run). Flat screen (`vr_enabled 0`; ROUND21.md, "Corner buttons
on a flat screen"): `vr_mock_mouse <x> <y> | back | search | console | settings | advanced | levels | maps | relighting | checklist | recording [click]`
moves the desktop mouse there (M_Mousemove) and clicks; `vr_mock_key <key>` presses a key (`uparrow`, `enter`,
`rthumb`...) and prints the menu and the corner button selected. The zoom buttons: `vr_mock_mouse zoomin|zoomout click`
(`vr_mock_laser zoomin|zoomout` in the headset); `vr_menu_zoom` prints each layout's zoom (MENUZOOM). The flat screen's
VR layout (`vr_menu_flat_vr_style 1`): `vr_mock_mouse window <x> <y> | by <dx> <dy> | corner tl|tr|bl|br | press |
release | wheel up|down` drives the window's mouse (a corner dragged, the wheel while held);
`Misc/quakevr/menu_flat_panel_test.py <agent>` runs it all, flat and VR (ROUND24.md, "VR menu layout on a flat
screen"). Under a dialog (M_Confirm's, the flat screen's Quit message) `menu_vr pos` also prints `dialog box x a..b,
y c..d (middle mx my), u px per unit` (as drawn, in the window's pixels or the headset canvas's) and, flat, `dialog area:
the flat VR menu panel | the window x y w x h (middle ..), the menu's u px per unit`: centred on it, at its scale
(ROUND24.md, "The flat VR menu's Quit dialog"). `vid_unlock` before `vid_width`/`vid_restart` changes
the kit's window size.
Quicksave and Quickload (ROUND22.md, "Menu quicksave and quickload shortcuts") are below Back to Game in the top-left
shortcuts. `vr_mock_laser quicksave|quickload` points at them; trigger clicks use the same `quick.sav` slot as the key
bindings. `vr_mock_mouse quicksave|quickload click` tests the desktop row. With `vr_mock_key rthumb` selecting Back to
Game, one `downarrow` selects Quicksave, two select Quickload; `enter` presses. Unavailable actions are dimmed and a
press prints why without closing the menu. Set Menu Height and Row Spacing to 1 to check the column stays above
Recording and the spectator switch; normal panels keep their large targets.

## Weapons through a save and a load

Weapons through a save and a load: `bash Misc/quakevr/load_models_test.sh <agent>` (`vr_pickup_test 12`,
`vr_load_models_test.qc`): every holdable weapon (ids, AD melee kinds, AD upgrades) in each hand and each holster, one
save and load per batch (44 batches with AD: "loadmodels: 352 passed, 0 failed"), and no "SV_ModelIndex: ... not
precached" line (ROUND24.md, "Quickload crash: a hand's derived model not precached").

## Playtest checklist

Playtest checklist (ROUND21.md, "In-game checklist"): **to update what the author is asked to test, edit
`quakevr/checklist.txt`** (`[Section]` lines, one item a line, `#` comments; the format is at its top) and commit it: no
rebuild, and a running game reads it again within a second. Ticks live in `quakevr/checklist_ticks.txt` (ignored), keyed
by each item's exact text: rewording an item un-ticks it, moving or removing others does not. `vr_checklist` prints the
list (CLSUM/CLITEM lines), `vr_checklist tick <n>` ticks or unticks item n, `vr_checklist undo` takes the last tick or untick back (CLUNDO: the item, the undos left; the page's Undo Last Tick), `vr_checklist reload` reads the file now;
the page is `menu_vr 72` (Debug > Checklist).
Each item has Pass, Fail and Test buttons under it (ROUND22.md, "Checklist: Pass, Fail and Test"): marks live in the
same ticks file (a passed item's text a line, a failed one's after `[fail] `; an old file's lines read as passes);
`vr_checklist pass|fail|test <n>`, CLITEM's mark is `x` passed, `!` failed, its last field the item's scenario. On the
mock: `menu_vr 72`, eight `vr_mock_key downarrow` select the first item (its section unfolded), `rightarrow`/`leftarrow` pick its button,
`enter` presses it; `developer 1` prints `checklist: item <n>, <button> pressed`.
Sections fold (ROUND23.md, "Checklist: folding sections"): each header shows open/total, the row under it folds or
unfolds it, kept by name in `quakevr/checklist_sections.txt` (ignored); `vr_checklist` prints CLSEC lines,
`vr_checklist collapse|expand <s|all>` and `folds_default`; `python Misc/quakevr/checklist_fold_check.py <agent>` tests it.

## Teleporter and melee regression fixtures (2026-10-04)

`python Misc/quakevr/review/prepare_review_regressions.py build-cmake/review-probe`
creates an isolated copy of QC plus `review_regressions.qc` and the required
shared melee header. Compile its QC directory with the normal shipping flags,
then use its quakevr/progs.dat only in an isolated test game with legally
installed assets. Production progs.src never includes these hooks.

After `map start; wait120; developer 2; god; notarget`, set
`vr_test_walltorch_shot 99; wait10` for the zombie/animated-contact/liquid probe.
Expect zombie final health <=0, body contact x1, animated disagreements 0,
teleporter contents -1, real pool contents -3. No splash/sound at (232,1384,24);
the pool control at (1408,1728,112) emits both. Explicit assertion failures say
`REVIEW FAIL`. `vr_test_walltorch_shot 98` creates a destination flame at
(544,1600,36); 97 creates a solid destination blocker at (544,1540,24).

The existing `teleporter_cross_test` tests physical sill/frame
approaches. Always reset `noclip 0` after setpos and settle on the real floor.
A quick reversal fixture is `setpos 232 1383 24 0 90 0; wait4; noclip 0;
vr_mock_stick off 0 0.5; wait5; vr_mock_stick off 0 0; vr_portals_info;
vr_mock_stick off 0 -0.5; wait20; vr_mock_stick off 0 0; vr_portals_info`.
Expect forward/inverse transfers at the plane with no centre or forward snap.

For flat rendering use `vr_enabled 0`, `setpos 232 1320 24 0 90 0`, then
`vr_portals_shot`. Repeat with `r_scale 2; viewsize 80`, entrance opacity 0/1,
and sizes 1/1.3/2. Test MSAA and the recording window `vr_window_view 2` in VR.
The two sliders are `vr_teleporter_surface_size` and `vr_teleporter_surface_opacity`;
Graphics > Teleporters > Teleporter Stars. Only one entrance star layer is rendered;
no star quads appear inside the destination. Check the final window/eye image,
not only portalshots; repeat with the wave mesh active and inactive. The draft
destination sliders were removed following the author's clarified design.

`vr_light_test 400 30 16` makes a source point light; an optional fourth argument
makes a spotlight (`vr_light_test 180 30 40 18`). Capture gate images before and
after. Put an obstacle before entry and after exit to check paired shadows;
test both eyes/spectator and watch the shadow profiler, since each view may
prepare a portal and its own shadow pass. Transmission has a two-contributor
per-view budget and one traversal. Many-light scenes require hardware acceptance.

Flat banner fixture: `map vrfiringrange; wait120; setpos -480 -672 24 0 180 0;
wait20`, then compare `vr_worldtext_crt 1` and 0. Both must render readable labels.

For simultaneous gates, generate the isolated fixture with:
`python Misc/quakevr/review/make_portal_views.py build-cmake/teleporter-review/quakevr/maps/portalviews.map --wad C:/TrenchBroom/QUAKE101.WAD`.
Use your own legally installed texture WAD path. Compile with qbsp, vis and
light; generated map/BSP assets are not committed. `map portalviews; wait120;
setpos 384 48 24 0 90 0; wait20; vr_teleporter_surface_opacity 0` shows three gates
leading to rooms with one, two and three columns and a flame each. Check the
final flat image, `vr_eyeshot 3` for both eyes and `vr_window_view 2` for the
spectator. `vr_portals_view` reports the number rendered by the last camera.
Change `vr_portals_maxviews` live to 1, 4 and 8: one gate at 1, all three at
4/8, with the correct distinct rooms and destination entities. Graphics >
Teleporters > Visible Teleporters exposes this 1..8 limit (default 4). Views do not
recurse, and additional passes increase rendering/shadow cost.

## Parry interrupts (2026-10-05)

Combat > Parry and Bash: a successful weapon or crossed-arm parry always cancels the monster's remaining melee
hits (its switch `vr_parry_interrupt` retired 2026-10-16). **Parry Stagger** (`vr_parry_stagger`, default 0.35 s,
clamped 0.1�3 s) holds the first pain pose before normal AI resumes. The first hit still uses the existing
damage reduction, push, stamina and counter rules. Failed guards do not
interrupt. Dog/fiend/spawn leap touches stop too. The dragon closes its attack through its own
scheduler, keeps its flight route and normal attack cooldown, and resumes flying after the stagger. Its tail
launch and same-frame follow-ups are cancelled too. The training dummy retains its custom practice timing;
dead/knocked-down monsters and entities without `th_run` retain their own thinks. The spawn
and Guardian skip forced pain callbacks (mitosis/teleport side effects) but their attack thinks still stop.

Parry balance (ROUND22.md, "Parry balance"): `python Misc/quakevr/parrybalance/test.py <worktree> [examples|pose|repeat|chances]` (forced parries with `vr_kdtrig_test_parry`, the outcome table; the crowbar's real guard held vs raised just before; diminishing returns; the poise factor on hits unbalancing). The parryinterrupt test runs with `vr_parry_balance 0` (the fixed Parry Stagger).
`python Misc/quakevr/parryinterrupt/test.py <worktree>` runs real guard tests, lowered-guard follow-up hits,
failed-guard controls, actual knight animations, a 0.8 s stagger, e1m1 smoke and calibration
menu paths, a real dragon tail sequence with route recovery, and knight same-callback damage/global checks.
Optional trailing sections: `forced animations timing smoke dragon callback`. Logs go to the worktree's scratch;
the script overwrites `quakevr/test_parryinterrupt.cfg`. Debug > Tests also exposes **Dragon Parry Sequence** (hold a guard: a melee weapon level across, not upright; **Dragon Parry (Mock Crowbar)** sets the mock hands so: `vr_mock_hand main 0.15 1.25 -0.4 0 90 0` with the grip held; the guns' `GUARD` pose `70 90 0` holds a crowbar upright, no guard), **Dragon Tail Swing (Pose Check)** (the dragon's own slash drawn, then parried, under `vr_debug_pose_check 1`; `parry_pose_test.sh <agent> 2400 dragon`)
and **Same-Frame Parry Hits** (both grant 500 health; the dragon requires Rogue assets), plus **Check the Parry Pose**
(impulse 249) and **A Melee Blow Now** (impulse 242). With `notarget`, the latter is a controlled blow through
the actual parry path. In VR, check a knight/ogre's multi-hit attack, crossed arms, and counter timing. Do not tune or replay archived melee takes for this check.

## Immersive reloading (2026-10-07)

`bash Misc/quakevr/reload/reload_test.sh <agent>` (RELOAD.md; ROUND21.md, "Immersive manual reloading"): the QC
self-test (`vr_reload_test 9; impulse 125`: `reload: PASS|FAIL ...`, `reload: N passed, M failed`), then by the mock
hands: `impulse 154; vr_test_weaponinst 7; impulse 120` (the shotgun into the off hand), `vr_mock_hand_to main
ammopouch` (the ammo pouch's reach point; `vr_dumpview` prints `ammo pouch at ...`), `+grabmain; vr_mock_button main
grip 1` (a shell taken), `vr_mock_hand_to main lport [units below]` (the held shell at the off hand's gun's loading
port: in), a shell let go of away from the pouch (lying about), `vr_mock_hand_to main nearest vr_ammo_shell 12`, grip,
then `... 1` (taken again: the fist must arrive gripping), let go of at the pouch (refunded). `vr_reload_test 0;
impulse 125` prints the counts; `vr_reload_debug 1` (with `developer 1`) each take, load, refund and loss, 2 a held
shell's distance to the port every frame.
Magazines (phase 2): the same script's section 4: `impulse 156; vr_test_weaponinst 7; impulse 120` (the nailgun into
the off hand), `vr_mock_button off secondary 1` (B/Y: its magazine drops), the main hand at the pouch takes a magazine,
`vr_mock_hand_to main lport` seats it (the well), the empty main hand gripping at `lport` holds the magazine: moved in
small steps it stays (`vr_mock_hand_to main by ...`), jumped away with a turn in one frame (`vr_mock_hand main ... 0 0 70`)
it comes out into the hand; a magazine brought up in small steps to a full gun does nothing, jumped there it bumps the
old one out. `vr_reload_debug 2` prints the pull's speed and snap and the bump's speed every frame.
The author's rounds 2 and 3 (section 6; ROUND21.md, "Immersive reloading: rounds 2 and 3"): the bump is two steps (a hit
only knocks the old magazine out: `knocked out by a hit at N m/s`; the new one seats once taken away and back:
`vr_mock_hand_to main lport 8`, then `lport`); `vr_mock_hand_to main lportmid` puts a held magazine's middle at the
well (not seated: it seats by its top); `vr_mock_hand_to main mag 0` with the grip closing there is the two-handed
grip on a magazine gun's magazine (`hand 1 holds the magazine of the gun in hand 0`, `vr_dumpview`: `helping 1`); out by
`vr_mock_hand_to main mag -6 0` (`pulled off at`), `vr_mock_hand_turn main 0 0 80` (a wrist snap in one frame:
`snapped off at`) or 40 small steps apart (`the hands N units further apart`). A grip already closed moved onto a grip
prints `2h grip: ... already closed: no hold (vr_2h_grip_edge)` (retired cvar: vr_2h_grip_edge). The ammo button: `vr_mock_hand_to main wbutton
<front|side|back> [units]` puts the main fingertip off the off gun's button; `developer 1` prints `weapon button N:
pressed` or `not pressed, the fingertip came A deg off its face (cone C)`. Run the mock scripts one at a time per
worktree: two run.sh at once on the same worktree share its base folder and fail.
The author's magazine notes (section 8; ROUND21.md, "Immersive reloading: magazines, both grips, the pull"): the gun in
the main hand with grip mode Hold (`vr_weapon_grip_mode 0`, `+grabright; vr_mock_button main grip 1; impulse 156`).
`vr_mock_hand_to <hand> mag <along> [<out>]` puts the hand on the attached magazine of the other hand's gun (its box,
`hands::State::magBox`: `along` -1 its far end .. 1 its feed end, `out` units off its side; it prints the box's size);
`heldspot 0` is the gun's own two-handed grip. The checks: both grips hold it two-handed (`vr_dumpview` `helping 1`),
only the magazine latches; the four ways (12 small steps stay; `mag -6 0` in a frame `pulled off at`; `vr_mock_hand_turn
off 0 0 80` `snapped off at`; 40 steps apart `the hands N units further apart`); Pull Reach 0 (a unit off its side: no
hold; inside: held); a hit 0.3 units off its far end (`knocked out by a hit at N m/s, D units from it, T from its
top`); a gun handed off to the off hand (the main hand lets go while the off hand holds `heldspot 0`): its magazine
pulled out and seated again. The mock's hand arrives in one frame, far faster than a hand: set
`vr_reload_bump_speed 100` while it comes. `vr_reload_debug 2` prints the hold's pull, snap and apart every frame, 3 each
empty hand's distance off the magazine's box. The report line ends `, main mag M`.
The same magazine pulled out, put back (`lport 10`, then `lport`) and pulled out again, three times, the off hand's grip
never let go: 3 `out of the gun`, 2 `seated`, each seat followed by `hand 0 holds the magazine ... (still gripping it as
it seated)` (ROUND22.md, "Magazine re-pull and Reinsertion Delay"). Reinsertion Delay (`vr_reload_reinsert_time`,
default 0.25 s): a pouch magazine that knocked the old one out, kept at the well (`lport`), is out at ~0.14 s and seated
by ~0.32 s; with 0 it stays out (only the clearance rearms it). `vr_reload_test 28; impulse 125` checks both rules
directly (`reload reinsertion: 21 passed, 0 failed`). With `vr_reload_debug 2` grep `held round`/`reload: off hand
weapon`, not `reload: off hand` (it also matches `off hand on/off the magazine`).
The ammo button (section 9): `vr_mock_hand_to main wbutton <degrees> [units] [azimuth]` (0 its front, 180 behind), 20
approaches in a straight line at a quarter unit a frame from 0-60 degrees (95% must press) and 20 from 120-180 (none).

## Put-away transition (2026-10-07)

`bash Misc/quakevr/collectfx_test.sh <agent>` (ROUND21.md, "Put-away transition"): a shells box (`vr_test_spawn 101`,
`vr_test_spawn_hold 1`) let go of at the right hip holster (`vr_mock_hand_to main holster 3`) and at the ammo pouch, the
silver key (`vr_test_spawn 113`) at the hip holster, with `vr_debug_collect_fx 1` (`collect fx: <model> (entity N, drawn
pose) by hand H into hotspot S`, then `gone in`): each taken once (`You got ...`, the reserve 20 more), drawn going in;
`vr_collect_fx 0` nothing drawn; a save and load and a map change while it goes in. `vr_debug_collect_fx 2` prints each
frame's size and distance left. Pictures: `vr_mock_camera 0.9 1.4 -0.9 25 150` (the player from the front right, the
right hip in view), screenshots every `wait4` after the release (about a fifth of the way each).

## Shotgun auto pump (2026-10-07)

`bash Misc/quakevr/autopump_test.sh <agent>` (ROUND21.md, "Shotgun auto pump"): one shot of the shotgun in the main hand
(`impulse 154`, `+attack`) with `vr_debug_weaponfx 1` (`autopump hand H start|back|home t T (real R ...)`, `shells eject
hand H t T (auto pump back at B)`): at 72 and 120 Hz (`vr_fixed_frames_rate`) the shell leaves in the frame the fore-end
reaches the back and the stroke is home 0.3 s after the shot; in bullet time at 0.25x the same game times take four
times as long in real time; with `vr_autopump 0` (retired cvar: vr_autopump; the auto pump is always on now) no stroke and the shell 0.22 s after the shot; the off hand's shotgun
the same. `vr_debug_weaponfx 2` prints the travel every frame. Pictures: `vr_autopump_hold 0..1` holds the fore-end at
that point of the stroke (0.35-0.45 at the back); `vr_light_test` lights the gun; a side view of the main hand's gun
(`vr_mock_hand main 0.15 1.2 -0.45 70 0 0`): `vr_mock_camera 0.62 1.22 -0.74 3 90`; from behind above the right rod:
`vr_mock_camera 0.3 1.3 -0.55 20 60`.
The super shotgun broken open (phase 2b; section 7): `impulse 155; vr_test_weaponinst 7; impulse 120` (it into the off
hand), `+offhandattack` (both barrels: `vr_reload_test 0; impulse 125` prints `reload: the super shotgun open 0 spent
2`), `+flickreloadleft` (`broken open by a flick: 2 spent and 0 live thrown out`), the trigger again (`a dry click`),
the pouch and `vr_mock_hand_to main lport` (the breech, turned with the barrels: `2 into the gun`), the flick again
(`closed by a flick`). The pry: `vr_mock_hand_to main heldspot 0` and the grip (`ssg: both hands on it`), then the main
hand down 10 units in four frames (`ssg: pried open`, `broken open by the pry`), up again (`ssg: the barrels lifted
shut`); `vr_reload_debug 2` prints the pry's angle every frame and `ssg: hand N open A deg, its breech ...` (the drawn
barrels against the model's turned breech: `turned 0.00 off`). The self-test's section: `reload: PASS ... super shotgun`.
Two super shotguns (ROUND22.md, "Two super shotguns"): then `impulse 155` (a second in the main hand); `+flickreloadleft`
logs only `the super shotgun (hand 0) broken open by a flick` / `closed by a flick`, `+flickreloadright` only `(hand 1)`;
both at once toggle both. A `(hand 1) ... by the pry` after a left flick is the old bug.
The cell cords (ROUND21.md, "Cell cords"): `bash Misc/quakevr/cellcord_test.sh <agent>` (the laser cannon held: the pouch shows cells, its cord plugged into cell 0 with its ends on the weapon's end and the contact; no cells: loose, hanging; cells again: plugging, then plugged; two cannons: cells 0 and 2; the option off: none; Mjolnir and the Super Axe on). `vr_cellcord_info` (Debug, or Weapons > Reloading > Cell Cords > Cord Points) prints each hand's cord: `cellcord main: lasercannon plugged cell=0 gunend=0.00 plug=0.00 below=-13.8`.
The super shotgun's ways to open and close (reload_test.sh section 7, the author's notes): each switch in a matrix (one
off: that way does nothing, the other three still work; `vr_reload_ssg_pry_angle 40`, `_lift_angle 40` there: the mock
hands' reach), Close by B/Y (`vr_reload_ssg_close_button`, off by default: B/Y again leaves it open; on, it shuts it), the hits (`vr_mock_hand_to main held 0.85 30`, then `held 0.85 0`: a hit from above; `held 0.85 -40`
then `-15`: from below), B/Y (`vr_mock_button off secondary 1`), the flick's speeds by a real gesture
(`vr_mock_turn_velocity 1`: the mock hands report the angular velocity of `vr_mock_hand_turn`), the ring
(`Misc/quakevr/reload/ssg_checks.py ring`) and the sights' colour in screenshots (`ssg_checks.py sights`: pixels of the
recoloured hue against the painted orange-red; the shotgun's pump parts held back by `vr_autopump_hold 0.4`). Section 8:
`vr_debug_collect_fx 1` prints a shell's slide into the gun (`collect fx: in gun N t ..., off its port: <model space>,
world <world>`).
Stealth AI (ROUND21.md, "Stealth AI"; docs/vr-port/STEALTH.md): `map e1m1; god; vr_test_spawn 0; vr_test_spawn_dist 150;
impulse 241; wait20; vr_stealth_test 1` runs 14 scenes on the grunt (`stealthtest: <name> PASS|FAIL` lines, about 90 s
of game time); `vr_stealth_test 2` a crate knocked behind it, `32` the flashlight (`vr_flashlight_clip_head right;
vr_flashlight_toggle; vr_mock_look 12 0` first), `22` your speed, light and crouch, `26` the map's light histogram.
`vr_stealth_debug 1|2` logs state changes (2: each meter step, noise made and heard); `vr_stealth_light_force <n>` fixes
the light on you. Debug > Tests > Stealth AI has them. Further scenes with their own grunts (`vr_stealth_test 100`-`108`: a real shot per weapon, explosions by size,
coop, a horde for the profiler's "stealth" scope, save/load mid-investigation, every monster kind, infighting, lava's
edge): `bash Misc/quakevr/stealth_tests.sh <agent> [gun|blast|kinds|infight|saveload|liquid|horde|all]` (39 PASS, ~70
s) and the coop one `bash Misc/quakevr/multiplayer/stealth_mp_test.sh <agent>` (a listen server and a client, ~90 s);
ROUND21.md, "Stealth AI: the gaps closed". A real shot headless: `vr_weapon_grip_mode 1; impulse 9; impulse 154` (150 +
the weapon id: into the main hand), then `+attack; vr_mock_button main trigger 1; wait3; -attack; vr_mock_button main
trigger 0`.

## OpenXR runtime choice (2026-10-09)

`vr_xr_runtime 4` (Auto, the default; ROUND21.md, "OpenXR runtime: Auto") picks the runtime whose app runs and, when it
fails, tries the others (`vr_xr_runtime_fallback`). `vr_xr_runtime_explain` (Debug > Reports > OpenXR Runtime Choice)
prints what it sees (the apps running, the installed runtimes, the system's active one), the order it would try them
in, and the last start's outcome; it loads nothing. Without the real runtimes: `vr_xr_test 1` takes the installed
runtimes (`vr_xr_test_runtimes`, manifests, comma-separated), the active one (`vr_xr_test_active`) and the running
processes (`vr_xr_test_processes`, e.g. `VirtualDesktop.Streamer.exe,vrserver.exe`) from those cvars, never the
registry, and never loads the real system runtime. `vr_xr_test_fail <parts of manifests or labels, or *>` fails those
attempts at once (also with real runtimes: `vr_xr_test_fail virtualdesktop` shows the fallback past VDXR).
`vr_xr_test_layers <manifest.json,...>` (with `vr_xr_test 1`) are the implicit API layers the game reads instead of the
registry's: the known-incompatible skip (`vr_xr_skip_incompatible_layers`, ROUND22.md, "Always-on logs and the bug
report") is tested with fake manifests, or with a real one given there (the loader still reads the registry's).
`bash Misc/quakevr/fakexr/build.sh <worktree>` builds a fake runtime DLL (no headset: `xrGetSystem` fails) into
`scratch/fakexr`, one copy per runtime with a manifest named as the real one's; `FAKEXR_LOG` logs each copy's loads and
unloads, `FAKEXR_FAIL_INSTANCE=fakexr_steam` fails one's `xrCreateInstance`. `bash Misc/quakevr/xr_runtime_test.sh
<agent>` runs it all (39 checks, ~1 min): Auto's order case by case, Virtual Desktop's own runtime setting
(`vr_xr_test_vd_runtime`: VD's number, -1 unknown, 0 Automatic, 1 SteamVR, 2 VDXR, or a StreamerSettings.json to read), the manual choices, the config migration, the
fallback through the real loader (each fake runtime loaded, failing and unloaded in turn in one process) and an
outside `XR_RUNTIME_JSON` winning. Also (49 checks): `FAKEXR_D3D11=fakexr_vd` makes VDXR's fake load and free d3d11.dll as VDXR does,
and the game keeps it loaded (`graphics DLLs: d3d11.dll kept` in the report; not with `vr_xr_keep_graphics_dlls 0`);
each VR start's log `quakevr/qvr_openxr.txt`; SteamVR asked again for the headset (`vr_xr_steamvr_wait`); a
`+vr_xr_runtime` on the command line reported; a relative `library_path` resolved. Part 4: `FAKEXR_HEADSET=fakexr_steam` gives that copy a headset (a session, OpenGL swapchains, frames; `FAKEXR_EYE=WxH`, `FAKEXR_UNFOCUS=a-b` frames the session is VISIBLE, as under SteamVR's dashboard): `qvr_openxr.txt`'s formats, layers, sizes, states and timing lines, `vr_xr_unfocused`'s frames shown again with valid layers, `vr_xr_eye_scale`. Part 5: `vr_xr_unfocused_pause` (a single player game paused while unfocused, its time still, the sounds faded: run with sound; resumed; `0` runs on). Part 6: the status box's eye lines (`vr_status` prints them) for a Quest 3 by its name (`FAKEXR_SYSTEM`) at 150%: the panel, the runtime's share, the warning; Eye Image Size 0.66: none. Part 7 (69 checks in all) tests three things. First, a crash inside the runtime, caught (`vr_xr_guard`): with `FAKEXR_FAULT_SRGB=fakexr_vd`, the fake's sRGB swapchains read a null pointer while enumerating their images, as VDXR 1.1.0's did; the game tries once more in GL_RGBA8 and VR runs. With `FAKEXR_FAULT_IMAGES=fakexr_vd` every swapchain does: that runtime is given up, SteamVR's fake starts, and a later crash report has the `VR:` line. Second, `vr_xr_test_drop_context 1` leaves no GL context current when the swapchain is created: the game makes it current again and logs it. Third, `qvr_openxr.txt` has each request before its call, and `vr_xr_runtime_explain` lists the implicit API layers and the other programs' DLLs. Part 8 (79 checks in all) covers diagnostics mode (`-diagnostics`). Its folder
`quakevr/diagnostics/<date>_<time>` gets five things:
- `console.log`;
- `gl_debug.log`, which starts with a debug message of the game's own;
- `openxr_debug.log`, with the fake runtime's messenger messages (`FAKEXR_DEBUG_UTILS` makes the fake offer
  `XR_EXT_debug_utils`) and the loader's;
- `debug_output.log`;
- `crash/`, with the copied logs listed in `diagnostics.txt`.

It also checks Khronos' core validation layer (`quakevr/xr_layers`, ROUND22.md "OpenXR core validation layer"): the
layer is ON in `openxr_debug.log`, `openxr_validation.log` has "Core Validation Layer is initialized", and the crash
report's module list has `XrApiLayer_core_validation.dll`. A normal run that starts VR and crashes has no such module.

A run without `-diagnostics` makes no folder.

Part 9 (81 checks in all): the vendors' controller profiles (`vr_xr_vendor_profiles`). `FAKEXR_EXTENSIONS` makes every
fake offer more extensions (Pico's, HTC's, HP's, Samsung's), and the fake logs each `xrSuggestInteractionProfileBindings`
(its profile and binding count). Each extension enabled, each profile's bindings suggested with its menu button;
`vr_xr_vendor_profiles 0` asks none; `FAKEXR_REJECT_PATH=left/input/menu/click` turns the Pico's down, and its basic
bindings (no menu button, no finger sensors) are taken.

Part 10: the runtime ending the session (`vr_xr_exit_quits`, round 22 "Exit from the runtime's menu quits the game").
`FAKEXR_END=n:kind` ends it at `xrWaitFrame` n: `exit` (STOPPING, then IDLE > EXITING after `xrEndSession`: the game
quits at once, exit code 0; with `vr_xr_exit_quits 0` it plays flat), `restart` (READY again: VR goes on), `loss`
(LOSS_PENDING) and `instanceloss` (flat, said why). The states are checked in `qvr_openxr.txt`, not the console: the
console wraps lines past about 120 columns (the hidden window is 960 wide), so a long line, or one holding the
worktree's path, can split (part 2c's relative `library_path` check reads `qvr_openxr.txt` for the same reason).

fakexr on Linux (2026-11-19): `build.sh <worktree>` builds `fakexr_<copy>.so` with the C++ compiler (the OpenXR
headers, libGL) and the same manifests; the game binds it with GLX (`SDL_VIDEODRIVER=x11 SDL_VIDEO_X11_FORCE_EGL=0`:
the fake offers no `XR_MNDX_egl_enable`), loaded through `XR_RUNTIME_JSON`. `FAKEXR_D3D11` and the `FAULT_*` crashes
stay Windows' (the game's `vr_xr_guard` is Windows-only). `bash Misc/quakevr/xr_session_test.sh [sections]` (Linux,
the game run directly and hidden; 30 checks, about 4 minutes on an integrated GPU) tests the session's faults:
1. `FAKEXR_LOST=n:call:code` (from `xrWaitFrame` n, `poll`/`wait`/`begin`/`end` returns `session` or `instance` lost,
   no event): flat, said why with the call named, taken at the first answer; menus and a map's eye frames.
2. `FAKEXR_END=60:restart` with `FAKEXR_IDLE_MS=1500` (READY 1.5 s after IDLE): the frames with no session running at
   about 90 a second with `host_maxfps 1000`; the menus' frames each finished at their panel's copy (the
   `vr_xr_log_timing` line's `0 ended by the next frame`).
3. `FAKEXR_FAIL_PANEL_IMAGES=<copies>` (the panel's image fill fails, no crash): its swapchain destroyed at once,
   never acquired, tried once a session (a restart tries again), the eyes unaffected.

Menu gestures (`vr_menu_button`, round 22 "Menu on any controller"), with `vr_debug_buttons 1` (each prints `VR
buttons: <hand>'s <gesture>: opens the menu` / `closes the menu`): `vr_mock_button off stickclick 1;wait2;vr_mock_button
main stickclick 1` (both sticks, the second click taken), `vr_mock_button off secondary 1;wait150` with
`vr_menu_button 2` (Y held), `main secondary` with 3 (B held), a Y press with 4, and `vr_mock_button off menu 1`.

Prop grip/carry regression (ROUND22.md, vrgrabs): prop_grab_test tests
crate ledges in four directions/at four reaches, full-stick carry speeds and torso stops. vr_carry_load_test
prints the rotated/fast sweep regression, sample load curves, current speed, physical/drawn torso overlap and the
same prop's speed fraction in both hands. vr_carry_body_collision toggles solid carried props' torso constraint;
vr_carry_move_mass, vr_carry_move_size and vr_carry_move_min tune the mass/bulk slowdown (minimum 1 disables it).

Melee recording room (ROUND22.md, `meleeroom`): `map vrmelee-recording` has one central dummy, all seven distinct
melee pickups (both swords), and an otherwise clear floor. `melee_room_test` checks
compiled/runtime contents, clear player-width sweeps, recording, automatic replay routing from e1m1, default
evaluation with new/old-map-header takes, unchanged take bytes/events and hand pose error below 0.01 units. It saves
logs in `scratch/meleeroom_check/`; generated cfg/takes stay in that worker. Direct replay's `map <name>` option
supports other fixtures explicitly. The crowbar, empty-melee and melee-phasing checks also use the recording room.
Under the mock headset a plain `vr_motion_play <take>` on another map loads the room first (dropping what a script set
up there); `noplace` or `target <classname|#entity>` keeps the running map (and its spawned targets), and
`map <name>` always loads that map.

## Arcane Dimensions: soldiers' guns, upgrades per weapon, the gadget's AD page (2026-10-12)

With AD's data linked into the agent's base (`qbase/ad`): `vr_ad_test 70` fires each AD soldier's gun from the main hand
at a target ahead and prints `adgun test: ... PASS` (it sets `vr_weapon_grip_mode 1` for itself; aim the mock hand
level: `vr_mock_hand main 0.25 1.20 -0.40 70 0 0`; about 2.4 s a gun); `71` drops each from a soldier's place and checks
its model and clip; `72` prints their settings; `101` (same level hand; `vr_test_spawn_dist` the gap, e.g. 150) flies the
flamethrower's and poison sprayer's flames into the nearest awake monster (none: the nearest waiting one, woken by its
trigger) and prints `adgun fly: ... dealt N: PASS`; `90` (same level hand) fires the grenade soldier's launcher beside our
grenade launcher (same model, box, movement, touch, blast and fuse, speeds of 600 and 690 respectively), the rocket soldier's (our rocket)
and the plasma rifle, and checks each shot 0.3 s on is flying, its own, 90+ units from the muzzle (`adgun shots:`; a
fifth, uncounted line: AD's old grenade model for comparison); `73`..`80` put one in the main hand (WID_ADROCKET's order: with
`vr_weapon_grip_mode 1`); `vr_adgun_models` prints the gun models made from AD's monsters (box, muzzle). Real drops:
`vr_test_spawn_dead 1; vr_test_spawn 211; impulse 241` (227, 223, 212, 217, 220, 232, 235: the grenade and plasma
soldiers, defender, eliminator, centurion, pyro, fumigator), `developer 1` prints `adgun: ... drops its ...`.
The guns are our burst rifle's variants (2026-10-18, ROUND22.md "AD guns as burst rifle variants"): `vr_adgun_variants`
prints each one made (triangles, box, time); held side views `vr_mock_camera -0.42 1.3 -0.62 3 -90` after `vr_ad_test
73`..`80` (main hand at `0.15 1.25 -0.45 70 0 0`); dropped: the toolgun's spawner `vr_test_spawn 312`..`319;
vr_test_spawn_dist <d>; impulse 241`. The flamethrowers' tank and hose: `vr_ad_test 79` or `80`, `vr_mock_camera 0.25
1.55 1.05 12 0` (behind), `vr_adgun_hose_route 1` (over the shoulder), `vr_adgun_hose_info` (its ends, length, rings,
the mirror image's rings with `vr_menu_body_clone 2; menu_vr`, its cost a frame); scripts `scratch/held.sh`,
`tank.sh`, `drop.sh` of worktree goreflesh (agent/adgunvariants).
Zombies' falls (ROUND22.md, "Zombies fall as ragdolls"): `vr_test_spawn 2; impulse 241` (AD: 238 a mummy, 201 the
zombie knight), `vr_knockdown_debug 1; developer 1`, `vr_knockdown_test 23` (a 30 hit: "falls as a ragdoll"), `24` (a
grenade 150 units short of it), `5` its state; `vr_decap_test 7` / `vr_knockdown_test 4` behead / gib it down there;
`scratch/zrag.sh` of worktree fastship (agent/zombierag). The toolgun's Widowmaker: `vr_ad_upgrades 2; vr_ad_test 148`
("comes loaded: PASS (16 of 16)").
Upgrades: `vr_ad_upgrades 2; vr_ad_test 5` (a Widowmaker pickup ahead), take it, `vr_ad_test 6` (each hand's upgrade
code: 1 Shadow Axe, 2 Widowmaker, 4 Plasma Gun; parm64's packing); `7` an older game's player-wide upgrades moved onto
the weapons; `8`/`9` the worldspawn give/take_weapons and no_axestart on the current loadout's parms; `66` AD's sky
(svc_skybox) and sky fog (STAT_QVR_ADSKYFOG; then `vr_ad_skyfog_info` prints the client's: `stat 1.3, sky fog drawn
0.3`). The gadget's AD page: `vr_gadget_page` (or `vr_gadget_page_press`, the
outer button's press), `vr_gadget_test_state 6` for made-up readings, `vr_gadget_screen_dump <name>` to look at it.

Arena director: the budget director is the default (`vr_arena_director 1`, ARENA_DIRECTOR.md section 13). The arena
tests were written for the classic waves, so every `vr_arena_test` but 6 (the soak) and 42 (the gun knights) holds the
run's director off for itself (the begin line says `(classic director)`); 6 and 42 follow the cvar the map started with
(`vr_arena_director 0` before `map` runs them classic). The planner's own checks: `vr_arena_director_test` (C++).
Arena messages on the wrist (ROUND24.md "Survival Arena: its messages on the wrist gadget"): `developer 1;map vrarena;
wait5;god;vr_arena_test 39` with `-QuitOn "arena: test [0-9]+ over"` (`panelboard_read` what 4..8: the hologram's arena block).
Arena weapon schedule (ROUND24.md "Survival Arena: every armed humanoid's weapon"): `developer 1;map vrarena;wait5;god;
vr_arena_test 12` (the table over seeded plans) and `vr_arena_test 40` (each row's drop taken and fired), `-QuitOn
"arena: test [0-9]+ over"`; with AD's paks in the agent's base every AD row is checked too.
Arena banners (panel boards, ROUND24.md "Arena banners: the gadget's layout"): `map vrarena; vr_arena_test 38` with
`-QuitOn "test 38 over"`: each board's text from the server's list, and the pixels of the image drawn from it on the client
(`panelboard_read`) in the tile that moved and only there: countdown, perk choice, fight, foes' bar, time, score, off (image
freed) and on, YOU FELL (red), CLEARED. `vr_panelboard_dump [name]` (Debug, Save to Files, "Arena Banner") prints what the image
holds and writes it to `screenshots/`. In a real frame: the same pose with `vr_arena_banners 0` and `1`, `vr_eyeshot 1` (flat:
`vr_enabled 0`, `screenshot png`), and the two images compared: the difference is the boards, cut where a pillar hides them.
Carried through a level change (2026-10-13): `vr_adgun_drops 0; vr_weapon_grip_mode 1; map ad_dm1; wait60; vr_ad_test 87;
wait10; changelevel start; wait60; vr_ad_test 88` prints `adgun carry: start: ... PASS` (87 arms the main hand and the
left shoulder holster; before the fix the engine quit with "SV_ModelIndex: model ...#gun4 not precached").
`vr_ad_test 89`: a gun model the engine cannot make (another AD release, a replacement pack) loads Quake VR's stand-in
under its name: `adgun standin: progs/soldier.mdl#gun0 index N ...: PASS` (before: Host_Error).
The AD shooters' effects (2026-10-15): `god; notarget; developer 1`, a pyro, fumigator or plasma soldier (232, 235,
223/217/220) and a target monster spawned apart, then `vr_ad_test 92` (repeat it, `wait7` apart, for a stream): the
nearest shooter fires at the monster nearest it (`adfx: ... fires at ...`); `adpoison: X's poison ends (puffs N, ...)`
and `adgun bolt shock: X alive before A ... shock left S` report the poison and the electrocution
(`scratch/adfx_enemy.sh`, `adfx_bolt.sh` in the profilemulti worktree).

The Debug menu's AD pickup rows (2026-10-13): `vr_test_spawn_dist 64; vr_test_spawn N; impulse 241; wait100;
vr_ad_test 86` for N 300..319 (and a monster's number: 0.., 200..) prints `adspawn: N: <classname> (<model>) at D ahead
xA, height H: PASS` for the pickup, gun or monster nearest the spawn point (within reach ahead: PASS, then removed for the
next). Runs: `-Games "-game hipnotic -game rogue -game ad -game quakevr"` for an AD map (ad_dm1: a quiet start; in
ad_crucial and start the player moves or hangs at the start, so its numbers mean nothing).

## Piled-up decals: the mark limit a spot (2026-10-12)

`vr_decal_bucket_max` (32 shipped) caps the marks one 32-unit world cell lists. A pile to test on: in `vrfiringrange`,
`vr_mock_look 35 0; vr_decal_max 768; vr_decal_life 1200; vr_particles 0`, then `vr_decal_stress 64 32 cluster` twelve
times (a few frames apart) and `vr_decal_count`: its line gives "N over L marks (M marks left out whole)" (L the limit
in use). Change the limit and `vr_decal_count` again: the grid is listed again under it (32: 669 left out, 255: 347).
Timing: the bench scenarios `decals_pile` / `decals_pile_255` (`world+brush` in `gpu_phase_ms`); separate runs are
noisy with the GPU's clocks, so compare in one process with windows alternating the limit (ROUND22.md, "Piled-up
blood: a mark limit a spot"). Look for whole marks only, never a cell-shaped hole, at any limit.

## Judo throws, held throws and lifts with the mock hands (2026-10-13)

`python Misc/quakevr/foegrab/judo_test.py <agent> [dir]` (ROUND22.md, "Judo: the throw's direction, held throws and
lifts"): each case one game on vrfiringrange, a grunt 36 units ahead (`vr_test_spawn 0`), both mock hands put in it by a
`vr_mock_play` file it writes to `quakevr/motions/judo_*.mock` (git-ignored; tracking space: x right, y up, -z
forward; the hands' reach is capped about 1.2 m, so the enemy stands close), gripped with `+grabmain`/`+graboff`, then
pulled. `dir`: left, right, towards you, away, with the hands at its shoulders, its box's middle, low, and uneven; PASS:
`foegrab: both hands turn ... to your left` (the way), `throw trace` its head along the throw at 0.2 s, and
`throw trace done: lies <a> ahead, <l> to your left (its head from its feet); its head <a> ahead, <l> to your left of
where it stood` (from the first player's side: printed by every throw trace now): its head on the pulled side by 8+
of where it stood or of its feet, the larger (a throw goes over its head: its legs flop on over or back as they land,
or its feet slide back, each alone varying). `JUDO_ONLY=<regex>` runs only the matching cases (`judo_<height>_<way>`), `JUDO_EXTRA=<cmds>`
adds commands; the logs go to `scratch/judo_test_<case>.txt`. The neck snap has one twist detector, the hand line
(since 2026-10-15; grunt_roll, a tilt, must not snap).
`hold`: thrown left and held on (`vr_foegrab_throw_hold`), the hands then lowered and drawn 0.5 m back: PASS when both
hands hold it (`foegrab: ... held on as a ragdoll by 2 hands`), it lies to the left, and `vr_foegrab_status` (which now
prints the ragdoll held on: its pelvis ahead / to his left / up, each hand's distance to its limb) has its pelvis 4+
units nearer (how far varies with how it landed); and with it off, let go as thrown.
`lift`: a grunt and an enforcer pulled up at 1.6 m/s: PASS when lifted (`foegrab: ... lifted, held on as a ragdoll by 2
hands`), flailing (`flail: ... it flails in the hands`, with `vr_knockdown_debug 1`), held up (its pelvis less than 5
units below the player's origin at 0.5 s; lying, it is 19 below), broken free after 1.9-2.2 s and you shoved 24+ units (`vr_foegrab_status`'s
player origin before and after); thrown down (swung down, let go) without a break free; an ogre, Lift Reach 24, Lift off:
not lifted.
`neck` (ROUND22.md, "The neck snap"; 14 games): both hands at a grunt's head (tracking `0 1.39 -1.16`, each hand
0.12 m aside; an ogre's `0 1.71 -1.16`) twisted 75 degrees in 0.2 s about the vertical both ways and about the forward
axis, an enforcer's, a zombie's; a knocked-down grunt (`vr_knockdown_push 0` so it falls in place, down 12 s, then
`vr_mock_walk_to nearest monster_army 24`, a settle, then the hands put at its ragdoll's head by `vr_mock_hand_to <hand>
ragdoll head 0` and moved by the play's new `rel` keys), a staggering one (`vr_knockdown_test 21`, Chance 0.01,
`vr_ragdoll_active_stagger_travel 0.03` so it stays in reach), a lifted one; PASS when `foegrab: both hands snap ...'s
neck ...: killed`, `necksnap: ... (standing|knocked down|staggering, ...)`, `vr_foegrab_status` at MARK1 has `(snapped)
with 2 hand(s)`, `let go of after` once the grips let go and no ragdoll held at MARK2. Not snapped: the ogre (`no neck
snap, not a humanoid`), the hands at its chest, 75 degrees in 1 s, `vr_foegrab_necksnap 0`. Since "Neck snap: the only
move at the head" (25 games): push-pulls (`pp_*`: the main hand 20 cm forward and the off hand 20 cm back, or the other
way, in 0.3 s, straight and eased; wide 0.36 m apart 15 cm each; uneven 25/10 cm) standing at its head and at its neck
(tracking `0 1.19 -1.16`: its holds 15-16 units over its origin), knocked down at its ragdoll's head both ways and at
its neck (`vr_mock_hand_to <hand> ragdoll neck 0`: its head's joint) snap; the same in 1.2 s does not; both hands at its
head pulled left (`head_pull`) or up (`head_lift`): neither `both hands turn` nor lifted. The lifted case lifts by the
shoulders (`0 1.09 -1.16`: one hold in the head zone) and twists after. The knocked-down cases' ragdoll grab misses with
one hand now and then (`ragdoll: a limb taken by hand 0` only; seen 2 in about 14 runs, not the snap's code): rerun with
`JUDO_ONLY`. `vr_foegrab_debug 2` prints each frame's twist (`... 's head: twist <deg/s> (about its neck: the palms, the
wrists), stroke <deg>, fastest <deg/s>; each palm <m/s> about their middle, together <m/s>`) or which hand is not at
its head (its spot in its frame: forward, left, up from its origin).
Mock plays (`vr_mock_play`) take `<t> rel <main|off> <dx> <dy> <dz>` keys: a hand's keyframes from where it is when the
play reaches its first (after a `vr_mock_hand_to`); before it the hand is left alone.

## Closer to enemies: body inset and step in (2026-10-13)

`closein_test [approach wall stepin stepcap]` (ROUND22.md, "Closer to enemies"):
`vr_body_contact_status` lines after walking into a grunt, an ogre and an enforcer at `vr_body_monster_inset` 4 and 0
(dist 12/20, 20/28, 14/22; set to 0 touching: apart within 60 frames, backs off), the back wall at 0 and 12 (same
origin), a held grunt walked into with `vr_foegrab_step_in` 1 (dist ~5.6, let go: 12 again) and 0 (stops at 12).
Uses the mock hand on the grunt (`vr_mock_hand_to main nearest monster_army 6`, `+grabmain`) with Follow, Pull 0 and
Let Go Beyond 200 so the hold stays while he walks in. `stepcap`: the held grunt walked into
for 50 frames at `vr_foegrab_step_in_depth` 0 (H1 ~10.7 deep, then through: held 0, another grunt nearest) and 8 (stops
at depth 7.97, dist 4.03; slides aside 47 units and backs off 97, still held). `voreshove_test` is marginal with the inset on (3-4 shoves).

## Blade shapes and Edit Blade Shape (2026-10-23)

ROUND22.md, "Blade shape editor". `vr_melee_sweep_test 2` prints the main hand's melee blade ("bladedump:": the near
and far ends and every layout point in the hand's frame, the head box, the radius; it uses only the older melee code, so
the same file built into an older QC gives lines to compare); `vr_melee_sweep_test 3` checks the weapon's own shape
strikes as drawn ("bladeshape:": the curve's outside struck and inside missed, the width past the tip; PASS or FAIL);
`vr_melee_sweep_test 1` uses the weapon's own head and width. Shapes are edited with the `vr_wofs_bl_*_NN` cvars or in
the editor: `vr_bladeedit [main|off]`, then `vr_mock_hand_to off bladehandle <i> [<along> <normal> <flat>]` (0 tip, 1
near end, 2 width, 3..7 curve, 8 and 9 head corners, 10 blade start), `vr_mock_button off grip 1`, move, `grip 0`;
`vr_mock_hand_to <hand> bladebutton <i>` and the trigger (or `vr_bladeedit_press <i>`: 0 Undo, 1 Reset Blade, 2
Straighten, 3 Head Box, 4 Cancel, 5 Done); `vr_bladeedit_report`, `vr_blade_dump [slot]` (the scripts gave each drag 60
frames). Its lines show in `vr_eyeshot 3` (with the UI), not `vr_eyeshot
1`. AD's weapons: `-Games "-game hipnotic -game rogue -game ad -game quakevr"`, `vr_ad_test 116` (the fury's sword).
The axe in the mock's main hand: `vr_weapon_grip_mode 1; vr_mock_button main grip 1` before and after `vr_scenario
blade_editor_axe` (`vr_waitprint 3000 SCNPLACED`): without the grip held the given axe goes to the hip holster.

## Ragdoll rigs: every seed table's model (2026-11-02)

`ad_rig_sweep`: `vr_ragdoll_rig_sweep` before any map (the rig cache off) derives
the rig of every seed table's model the game folders have, Hipnotic's, Rogue's and Arcane Dimensions' too (`N rigged,
M failed, K absent`, each failure's `ragdoll: ... got 0 vertices` line before it); passes on `0 failed, 0 absent`. Needs
AD's paks copied into the agent's base (`bases/<agent>/qbase/ad`, never linked), else SKIP. Run it when a monster's
weapon becomes a loose piece (vr_monstermods.cpp knownSwords) or a seed table changes.

## The batched suites, proven again on next (2026-10-15)

Each suite run alone (`TB_SLOW=1`) and batched, one after the other, the machine shared with other agents' runs
(the alone times are the busier for it). Verdicts: the suite's PASS/FAIL lines, in order.

| suite | verdicts | alone: PASS/FAIL | batched | alone s | batched s |
|---|---|---|---|---|---|
| reload/reload | 112 | 110/2 (2nd: 103/9) | 112/0 (twice) | 1156 | 157 (2nd: 80) |
| reload/front, eject, contact, pouch, pouchgren, worldparts | 129 | all PASS | the same | 1792 | 151 |
| reload/gunshape, magcollide | 33 | all PASS | the same | 660 | 313 |
| ragdoll/stagger, grab, guard | 84 | all PASS | the same | 1801 | 147 |
| ragdoll/ragtest | 32 | 30/2, 2nd 32/0 | 30/2, 2nd 32/0 | 213 | 17 |
| ragdoll/climb | 28 | 19/9, 2nd 22/6 | 20/8 (twice) | 663 | 34 |
| ragdoll/liquid_active | 1 | PASS | PASS | 208 | 10 |
| climb/prop_climb, weapon_catch, voreshove | 18 | all PASS | the same | 206 | 37 |
| collectfx | 9 | all PASS | all PASS (after the load fix below) | 43 | 7 |
| foegrab/judo (dir hold lift neck) | 54 | all PASS | the same | 608 | 14 |
| ragdoll/active, decap, dismember, env, ragdoll; limbs; gib_2h_throw; ad_monsters | measurements | | | 2011 | 759 |
| **all 28** | | | | **9361** | **1646** |

- The verdicts that differ are the same cases flipping between two runs of the same kind: ragtest's `crawl` and `catch`
  (chance; flips batched too), climb's per-monster lines (physics; the suite passes either way), reload_test's under
  load alone (wall-clock frames: the second alone run, beside other runs, failed 9; batched: 112 both times).
- The measurement suites print numbers, no verdicts: the same cases and lines, the numbers within two alone runs'
  spread (gib_2h_throw: 9 and 12 bursts of 28 alone, 12 and 10 batched; ad_monsters: word for word the same).
  liquid_active's `knight water` line ends "FAIL energy 83 J" batched (both times), its paddle 3.8 s long; alone it
  paddled 5.0 s both times (each monster's paddle is chance: 3.8 to 5.3 s in both forms); not one of the suite's verdicts.
- collectfx's "save and load while it goes in" failed batched: `load` right after `save` (2 frames, unpaced) read the
  save half written (`ED_ParseEntity: EOF without closing brace`). `load` now waits for a save still being written
  (`Host_WaitForSaveThread`, host_cmd.c): a quick save then quick load could hit it too.
- ad_monsters needs `ad` in the agent's game folder (`kit/bases/<name>/qbase/ad`, a junction to the Steam AD folder);
  without it every case prints "no AD monster", alone and batched alike.
- Outputs, times and the compare scripts: `scratch/parity/` (`parity.sh`, `parity_cmp.py`, `parity_pair.py`,
  `parity_words.py`) in worktree `fastship`.

## Harness: the mock headset, clocks, sound, hidden runs

`vr_backend mock; vr_enabled 1` runs everything with a pretend headset. `vr_mock_button <main|off> <trigger|grip|primary|secondary|stickclick|menu> <0|1>`,
`vr_mock_stick <main|off> <x> <y>` `vr_mock_hand <main|off|head> <x> <y> <z> [<pitch> <yaw> <roll>]` and `vr_mock_look <pitch> <yaw>` drive it (`vr_mock_hand_to <main|off> <x> <y> <z>` puts a hand at a world point, `vr_mock_hand_to main weapon <fraction> [<cm>]` over the nearest weapon lying about, that far along it: archive/ROUND21.md, "Crowbar follow-ups"; `vr_mock_hand_to main spot <index> [<cm>]` over its hotspot `index`, `vr_mock_hand_to off carried` at the handle of the weapon the other hand carries: archive/ROUND21.md, "Weapons taken by their hotspots"; `vr_mock_hand_to off held <fraction> [<cm>]` in the weapon the other hand holds or carries, that far from its handle to its tip: archive/ROUND21.md, "Weapons held anywhere"; `vr_mock_hand_to off heldspot <i> [palm]` on the other hand's weapon's hotspot `i`, 0-based, `palm` its palm there as a cup is taken: `Misc/quakevr/twohand/cup_aim_test.sh <agent>`, archive/ROUND22.md, "Widowmaker cup grip aims two-handed") (grip state across weapon changes: `Misc/quakevr/twohand/grip_state_test.py <agent>`, archive/ROUND21.md, "Grips reset with the weapon"); `vr_mock_swing <period>`
swings the main hand for throwing tests. `vr_mock_shake <degrees>` shakes the head (quick small turns at 5-13 Hz and
4 mm a degree of position wobble) and `vr_mock_shake_turn <degrees/s>` turns it slowly under that, timed from when the
shake starts (the same poses every run with `vr_fixed_frames 1`); `vr_window_log 1` (retired cvar: vr_window_log) prints the head's and the window
camera's angles each frame (Smoothed Mirror, Spectator Camera: archive/ROUND21.md, "Recording"). The window's `screenshot` is
the window's view; `vr_eyeshot 1` the eyes'. `imagehash [filter]` checksums every loaded texture as the GPU holds it (to `imagehash.txt`, the sum in the console): two runs loaded the same pixels when their sorted files match (eyeshots of identical content still differ by 1 in a few pixels between runs). `vr_particle_seed <n>` (not 0) makes the particles the same in every run (their random numbers restart from it at each map), for comparing images. `sv_random_seed <n>` (not 0; before the `map`) does the same for the server's random numbers (QuakeC's `random()`, the monsters' turns; their own stream since 2026-10-09, never moved by the client's effects): with `vr_fixed_frames 1`, an AI scene plays the same every run (`vr_bench_statehash` equal at the same frame); 0, the default, seeds from the clock at each map load (`sv_random_info` prints the seed). `vr_test_crand <n>` (retired cvar: vr_test_crand) draws n numbers from the C library's `rand()`, as the client's effects do (they must not change the game). `vr_mock_fingers <main|off> <trigger> <grip> [<thumb>]` sets the finger
sensors (0..1); a fifth argument sets the index finger's touch on the trigger.
Fast test runs (archive/ROUND21.md, "Faster tests and startup"): `vr_mock_fast 1` runs the mock headset's frames as fast as
the machine makes them while the game's clock is fixed (`vr_fixed_frames 1`; `vr_motion_play` and `vr_motion_eval`
not in watch mode): no frame cap, no vsync, every frame 1/72 s of game time as before, so the same frames, poses and
numbers in less time (`wait600`: 6.7 s at `host_maxfps 90`, 1.7 s fast). Frames on the real clock (no
`vr_fixed_frames`) keep their pace, and so does a take played in watch mode. The kit's `run.sh` sets it for every run
(`-RealTime` leaves it off: a test that needs the wall clock with fixed frames, or measuring the frame cap). A `wait`
waits for a server frame: on the real clock that is 1/72 s whatever the frame rate, so `wait600` is 8.3 s there;
with `vr_fixed_frames 1` every frame is one at 72 Hz (`vr_fixed_frames_rate`; at 90, four frames in five; below 72 a frame
that runs two ticks counts once). Server ticks (archive/ROUND21.md, "Server tick rate"): `vr_fixed_frames_rate <hz>` with
`vr_fixed_frames_jitter 0.02` (each frame's time off by up to 2%, as a headset's; the wall clock's jitter, which
`vr_display_clock` takes away: `vr_display_clock 0` to test it), then `host_tickstats reset`, `wait...`,
`host_tickstats`: ticks a second, their lengths, each frame's tick count, the server's clock, Box3D's steps;
`host_fixedtick 0` for the old cadence. `vr_motion_play`/`vr_motion_eval ... rate <hz> [jitter <fraction>]` print them
over the take. Sound (off in the kit) plays at the wall clock's pace, ahead of the game.
`vr_walltime [label]` prints the wall clock and the process's CPU time since the last call; `vr_startup_times` the
start-up's stages and the last map load's (with the work summed across them: model loads, image decoding, normal
maps, uploads) and the last session's quit (its stages, printed at the quit too and kept in `cache/quit_times.txt`).
`quakevr/cache/` (the skin normal maps, `prefetch.txt`) is made again when removed: the first start after that is
about 0.4 s slower. A timing that compares builds must run each one twice (the second run's caches are warm).
Unpaced frames also skip most presents (`VR_SkipSwap`: ten a second): a present waits for the display's refresh even
with vsync off, most of such a frame (e1m1: 2.8 -> 1.4 ms). `vr_mock_fast 2` doesn't draw them at all (`VR_SkipScreen`):
each sets up only what the game reads from the drawing (`VR_HeadlessView`: each eye's refdef and the view entities,
the weapons' and hands' poses the melee samples), with no GL, so parallel runs don't wait on the shared GPU; the models'
occlusion isn't baked either (seconds of 5 threads at each start). The kit's `eval.sh` uses it (the melee verdicts and
every column of its table are the same as drawn replays'); `screenshot` in such frames shows an old image. In drawn runs it is the frame
just drawn, presented or not (shotframe: before 2026-12-19 one picture in twenty was 10 to 23 frames old). Hidden test
runs: with `QVR_TEST_HIDDEN` set the game's window is never shown (the kit sets it unless `-Visible`); screenshots are
the same as a shown window's.

Sound is off in test runs (run.sh passes `-nosound` unless `-Sound`): `S_Update` then returns at once, and everything
behind it (spatial audio's per-frame listener update and mix, `VR_SndListener` and `VR_SndPaint`, which place sounds in
the world) never runs. A bug there does not show headless without `-Sound`: the "Loading..." crash of 1.0.0 was one

`quit` in a test run (`QVR_TEST_BACKGROUND`, which the kit sets) quits at once, whatever has the keys: without a map
the console is up, so a script's `toggleconsole` closed it and `quit` opened the quit confirmation and waited there
until the kit's timeout (so did `quit` after `menu_vr ...`). A player's `quit` outside the console still asks. A test run
uses no network: no add-on list download, the map index read from its cache only (`maps_fetch` fetches).

`vr_mock_camera <x> <y> <z> <pitch> <yaw>` draws the mock eyes from elsewhere in the tracking space (a spectator's view of
your body; the hands stay with the head), `vr_mock_camera` alone puts them back.

## Harness: test numbers

The numbered test cvars (`vr_agrunt_test N`, `vr_ad_test N`, `vr_rv_test`, `vr_np_test`, `vr_flare_test`,
`vr_reload_test`, `vr_pickup_test`) have one registry: `Quake/game/test_numbers.txt` (its header has the format). To add a
test, **claim its number there** in the same commit as its dispatch branch: a number no line has (a block such as
`vr_agrunt_test 50-59` belongs to its file). `build/qvr_checks/qvr_checks.exe test_numbers` (run by the kit's build.sh,
which fails on it) checks: no number claimed by two lines or taken by two dispatch branches (the second would be dead
code: 74 and 84 clashed this way), every dispatched number and every Debug menu command's number registered, every
registered number dispatched (`N*`: run by the dispatcher's fall-through). `--list` prints the dispatched numbers. A new
dispatcher (another cvar, or a sub-dispatcher a range is handed to) gets a `dispatch` line. Since 2026-10-29 every QC
`vr_*_test` cvar that takes a test number has one (26 more: `vr_arena_test`, `vr_limb_test`, `vr_agarmor_test`,
`vr_decap_test`, `vr_mg3_test`, ...), as `loose` dispatchers (their set-up branches share numbers with the cases);
`vr_shock_hit_test` (a damage amount), `vr_crouch_test` and `vr_dmgcredit_test` (no numbered branches) are not
numbered tests. Every `vr_agrunt_test` ends
on `agtest: test N over: P passed, F failed` (`-QuitOn "test N over"`).

`.gitattributes` merges the append-only lists (`Quake/game/test_numbers.txt`, `Quake/vr/vr_tunables.inc`,
`Quake/vr/vr_tunables_rows.inc`, `Misc/quakevr/std_uses_allowlist.txt`) and the `ROUND*.md` notes as `union`: two
branches that each add lines merge without a conflict, keeping both. The build still fails on a number or a tunable both
sides claimed. Not union: `quakevr/checklist.txt` (numbered sections), `menu_paths.txt` (generated), sources.

## Harness: checklist scenes, every directive

A scene needing an add-on's map (`map ad_crucial`: Arcane Dimensions, Quoth, Dwell) needs no declaration: the loader switches to the campaign that has the map, so the scene runs alone or after any other.

A checklist line gets a one-press test scene by ending with ` {test:<id>}` (the tag is not shown, not part of the
item's key: adding one keeps its tick). `<id>` names `quakevr/scenarios/<id>.txt`; several lines may share one. Test
loads the map fresh, places everything, closes the menu and floats the hint (the line's text, or the file's `hint`)
ahead for `vr_scenario_hint_time` seconds; Reset Test (the page, or `vr_scenario reset`, bindable) runs it again, End
Test (`vr_scenario stop`) puts its settings back. The file, one directive a line (`#` comments, "quoted" names):

```
title Armed grunts with each melee weapon          # what it is (vr_scenario list)
map vrtesthall                                      # required; loaded fresh every run
start 0 -400 25 -90                                 # optional: your origin and yaw (default: the map's start)
god                                                 # and/or notarget; health 50
give "Crowbar" main                                 # a toolgun Weapons entry into a hand (main|off)
spawn "Armed Grunt: Axe" 240 -80                     # toolgun entry (label or classname): fwd, left, [up], [yaw]; made as a map makes it ("Grunt" armed by vr_agrunt_repl: `cvar vr_agrunt_repl 0` for a plain one)
spawnarmed monster_vr_grunt 2 2 200 40             # an armed humanoid by weapon codes (right, left; vr_toolgun_armed_list; 0 pool, -1 fists, left 0 none), then fwd [left] [up] [yaw] as spawn: duals and any weapon the toolgun has no entry for
cvar vr_debug_melee_blades 1                        # set for the test, put back after (never saved)
cmd impulse 9                                       # console commands, after everything is placed
campaign quoth                                      # optional, before `map`: that campaign made the active one (without it: Quake's if it has the map, else the add-on that does)
hint Swing at them: ...                             # optional; default the checklist line's text
mp dm                                               # a local multiplayer game (coop|dm): see below
bot passive 128 0 "Knight's Sword"                  # a bot (passive|active) at fwd, left facing you, a Weapons entry in its hand [main|off]
```

- **Multiplayer scenes** (`mp coop|dm`, then `bot` lines) run locally with four slots by default.
  Each local player and each scripted bot gets a slot. With four seats and three bots this requires seven.
  The scene uses `vr_scenario slots` without enabling network listening. Keep the extra players' spawn
  points out of the path between the host and a target. Run `Misc/quakevr/seat_scenario_test.sh <tree>`
  for four seats and `seat_dm_limb_test.sh <tree>` for axe damage. Tests that need a separate online
  client still use `Misc/quakevr/mp/mp_local.ps1`. `deathmatch`/`coop`
  are set for the test and put back; the slots before come back with the next single-player scene (or once no game
  runs). A `bot` joins as `impulse 100` does, then is put at its spot facing you: `passive` stands still, presses
  nothing (never attacks or parries: `vr_bot_freeze 1`, `vr_bot_parry_chance 0`), takes hits, and is put back at its
  spot when it respawns (with its weapon); `active` plays as a bot (coop: a teammate that moves and fights monsters;
  dm: hunts you, so add `god`). One mode a scene (`vr_bot_freeze` is the game's). A coop game's bots from before are
  not brought back (FrikBot's `scratch1` cleared). Spots: vrtesthall in coop (`start 0 -288 25 90`), dm3 in
  deathmatch (`start 632 -648 88 0`: 128 ahead is clear). runall prints `SCNMP` (the game) and `SCNBOT` per bot (still
  in; a passive one moved at most 32 units with its weapon still held: otherwise FAIL). Scenes: `mp_dm_passive`,
  `mp_dm_disarm` (a sword bot and a shotgun bot), `mp_dm_melee`, `mp_dm_hostile`, `mp_coop_bot`, `mp_coop_passive`,
  `mp_coop_bodies`... (`vr_scenario list`).

- Spawn names are the toolgun panel's labels exactly (`vr_toolgun_spawnlist`, Quake/vr/vr_toolgun.cpp `spawnables`,
  vr_toolgun_packs.inc, vr_ad_spawns.inc): "Grunt", "Wooden Crate", "Explosive Box", "Armed Grunt: Shotgun",
  "Armed Enforcer: Axe", "AD Death Sergeant", "AD Death Sergeant's Flail"... Offsets are units from your feet in the
  direction you face (`left` positive to your left); each lands on the floor under its point (`up` above it, so a crate
  can stand on another: `spawn "Wooden Crate" 90 30 34`; a point in a wall at your height with an `up` lands on what is
  under its raised point instead, such as a ledge above you); monsters face you unless a yaw (relative) is given.
- Spots: `map <name>` then `vr_scenario where` prints a `start` line for where you stand, the free distance ahead, left,
  behind and right, and the nearest liquid with its surface and extent. vrtesthall: start 0 -288 25 facing 90, 640
  free ahead, 616 left; its pool x 224..528, y -416..-112 (surface -9, 119 deep: monsters placed in it sink; no
  shallow water), `start 150 -264 40 0` at its west edge; `start -400 -400 25 -90` faces a plain stretch of the south
  wall (its middle has the New Game buttons: keep melee away from them). `developer 1` prints each spawn's edict and
  place. An Arcane Dimensions map (`map ad_crucial`: `ad_breakables`, `ad_lighting`) is found only while AD is the
  running campaign (Play > Official Campaigns; headless: `-Games "-game hipnotic -game rogue -game ad -game quakevr"`
  and the scene first, as loading a Quake map switches the campaign back); elsewhere its Test says "start Arcane
  Dimensions first".
- Flat-screen lines: the game's mode is picked at start-up (`-flatscreenmode`), not by the scene, so a flat line's
  scene is an ordinary one; check it headless with `-ExtraArgs "-flatscreenmode"` (`vr_scenario runall quit <id>...`).
- Offline (no game): `python Misc/quakevr/checklist_tests_check.py` -- every tag's file exists and parses (known
  directives, one map that exists, `give` main|off, `spawn` offsets), the untagged lines and the unused scenes listed.
- Check before committing: `vr_scenario validate` (SCNOK/SCNERR per file: the map, entries, settings, commands; and
  every checklist tag's file; SCNSUM) and `vr_scenario runall quit [<id>...]` (each run in turn for 3 s of game time,
  SCNRUN OK/FAIL with the first problem: a spot in a wall, a QC error, a given weapon no longer in its hand; SCNRUN
  SKIP with the toolgun's reason when a give/spawn entry is an add-on's not here (Dwell, AD, an MG3 campaign item:
  nothing placed, not a failure); SCNHANDS per scene: each hand's given weapon then and now; SCNRUNSUM). A one-off eyeshot:
  `vr_scenario <id>;wait120;screenshot`.
- A `give` puts the weapon in the hand as if just grabbed, in either grip mode: with `vr_weapon_grip_mode 0` (hold) it
  stays, the grip unpressed, until that hand's grip is pressed (from then on the grip holds it: let go on release);
  sticky mode lets go after a squeeze and a release as usual (QC `VRWeaponGivenHeld`). The mock's hands never grip:
  runall checks the weapons stay in both modes.
- Armour: `cvar vr_toolgun_armed_armor <1-4>` (green, yellow, red, random; `vr_toolgun_armed_pieces` 0 cuirass and
  helmet, 1 all ten, 2 random) puts the toolgun's Armed Humanoid armour on every armed humanoid the scene places
  (`spawn "Armed Grunt: ..."` and `spawnarmed` alike); unset, each wears its own roll as on a map.
  Armed knights need `cvar vr_agknight 1` (`monster_vr_knight`), armed death knights `cvar vr_agdknight 1`
  (`monster_vr_hknight`; weapon 0 is his own sword). A Debug > Tests setup works as a `cmd` (`cmd vr_agarmor_test 6`).
- **Every line has a scene** (checklist_tests_check fails on an untagged line, in `--lines` too): at least a minimal
  one, the map, where you stand and what is given. Menu, installer and start-up lines use `hub_start` (Quake's start,
  nothing set); a line for an add-on's own maps (Dwell, Quoth) uses its toolgun entries in the test hall or
  `hub_start`. A shared minimal scene has no `hint`, so each line's own text floats as the hint.

**Every new checklist line gets a test when one makes sense.** A line is `<what to do>: <what you should see>
{test:<id>}`; when shipping one, reuse a scene whose setup fits (`vr_scenario list`; the same id on many lines is
normal: the line's own text is the hint) or add `quakevr/scenarios/<id>.txt`, then `vr_scenario validate` (`0 missing`)
and `vr_scenario runall quit <id>` (`SCNRUN|<id>|OK`). Scenes on Arcane Dimensions' maps or entries (`AD ...`) need
AD running, so the headless check skips them (`-Games "-game hipnotic -game rogue -game ad -game quakevr"` when its
data is in the base).

## Harness: the Debug build's assertions

The Debug build (the CMake preset `debug`: `build/win-debug`; Zancle's asserts with it, QVR_ZANCLE_DEBUG) checks what Release takes on
trust. Run it with `SDL_ASSERT=abort` in the environment (the kit's run.ps1 sets it), never without: a failed
`SDL_assert` then exits with code 42 and no message instead of opening a modal dialog. The regression run: the kit's
`bench_maps.ps1` for the custom maps, then the Debug exe on `map warden; wait300; quit`, `map ad_grendel; wait300;
quit` and `map start; wait200; map e1m1; wait30; impulse 9; vr_flashlight 1; wait200; quit`: `exit=0` each. Exit 42
means an assertion: put a `Sys_Error` before the suspect `SDL_assert` (its message lands in `qvr_error.txt`) to see
which. warden's lit water used to fail `num_instances > 0` in R_AddBModelCall (archive/ROUND21.md, "Zero-instance water
calls"). The kit runs it with `bash <kit>/build.sh <name> --debug` (the Debug engine; its log in the
worktree's `scratch/build_debug.log`), then `bash <kit>/run.sh <name> -Debug -Script "..."`: the same run as Release's
(SDL_ASSERT=abort set, as for every run), and an assertion prints as `exit=42 (an SDL assertion failed ...)`. Its
console shows OpenGL's debug messages (`GL api error ...`), so filter on `ENGINE|exit=|TIMEOUT` rather than `rror`.
A clean run has no `GL api error` or `GL api undefined` line (archive/ROUND21.md, "GL errors in Debug builds"): filter on
`GL api (error|undefined)|GL error caller|exit=` to check. Each error or undefined-behaviour message is followed, once
per distinct stack, by `GL error caller: fn (file.c:12) < caller (file.c:34) < ...` (the debug output is synchronous,
so the GL call that failed is on that stack; frames in the driver show as addresses).

## Harness: batched suites, in full

A headless case used to be a game of its own (kit `run.sh`: start-up ~0.8 s, the first map ~2 s, the case's frames at
the wall clock's pace, quit), one after another. `Misc/quakevr/testbatch/` plays a suite's cases as batches instead, as
the kit's `eval.sh` does the melee takes (archive/ROUND22.md, "Faster test suites": the numbers):

- **Many cases in one game.** Each case runs from its own cfg between `echo @@TB_BEGIN <n>` / `vr_test_reset` and
  `disconnect` / `echo @@TB_END <n>`. `vr_test_snapshot` (at the batch's start) and `vr_test_reset` (engine,
  `vr_testbatch.cpp`): the cvars a case set go back to the batch's start (a cvar made since: its default), every engine
  `+command` is let go (`-grabmain`, `-forward`), the mock headset's poses, buttons, sticks, glides, plays, aims, walks,
  turns and camera go back to start-up (`resetMockState`), the client's `rand()` is seeded as at start-up. The case's
  own `map` does the rest (the server, the entities, `sv_random_seed`, the items). Not reset: aliases, the game folder
  (`vr_campaign_native`: every case of a batch should switch the same way), what the menus or saves leave behind.
- **Games in parallel.** The cases are split between up to `TB_JOBS` (8) copies of the game (kit `run.ps1 -Instance
  <k>`, their own game folders; the agent's other game folders, `ad`, linked in), as many as the kit's free run slots
  allow (`slots.sh acquire_many`, with the agent's run lock held: its runs still go one at a time).
- **Unpaced frames.** The batches run `vr_fixed_frames 1; vr_fixed_frames_rate 250`: the real-time test run's frames
  (the baseline's `host_maxfps` 250 over the server's 72 Hz ticks, `host_fixedtick`), as fast as they come. At rate 72
  (a tick a frame) the client's per-frame work (the hands' hits) sees 3.5 times fewer frames, and reload_test.sh lost 5
  of its 110 checks: keep 250 unless a suite is proven at another (`TB_RATE`). `TB_NODRAW=1` (`vr_mock_fast 2`) skips
  drawing the frames (5-10 times faster again): a suite opts in (`export TB_NODRAW=${TB_NODRAW-1}`) once its verdicts
  are proven the same, since a check that reads the drawing (a "first drawn" line, the pixels) needs the frames drawn.
- **Each case's output as run.sh would have printed it alone**: `exit=0` (or the copy's `TIMEOUT` / `ENGINE ERROR` /
  `ENGINE CRASH` lines for the case that ended it), its console lines through its `-Filter` (Select-String's: a regex,
  case-insensitive), the same blank lines and CRLFs. A case past its `-Timeout` is stopped (`TIMEOUT after <n> s`, the
  game killed) and the cases after it in that copy run again in a new one, as do a crashed copy's.
- **Not batched** (run alone by `run.sh`, as before): `-Out`, `-Clean`, `-RealTime`, `-Visible`, `-Full`,
  `--exclusive` (timings), and a script that takes a `screenshot`.

A bash suite keeps its shape: its body in a function, its `bash $KIT/run.sh $AGENT ...` calls as `tb_run_sh ...`:

    source "$(dirname "$0")/../testbatch/testbatch.sh"   # (from Misc/quakevr/<dir>/)
    tb_body() {
        log=$(tb_run_sh -Script "map e1m1;wait60;...;toggleconsole;quit" -Filter "^reload:" 2>&1)
        check ...                                          # as before
    }
    tb_main "$AGENT" tb_body "$@"

`tb_main` runs the body twice: first collecting its runs (`tb_run_sh` prints nothing; that pass's output is thrown
away), then the batches, then the body for real, each `tb_run_sh` printing that run's output. A run whose arguments
differ the second time (a script built from an earlier run's output) runs then, alone (a batch of one). A Python
suite: `testbatch.run_sh(AGENT, [...run.sh arguments...])` in place of its subprocess call, and
`sys.exit(testbatch.two_pass(AGENT, "<name>", main))` (main resets its own fail count: it runs twice); or
`testbatch.Batch` (`case()`, `run()`, `output()`) for a suite that lists its cases first.

- `TB_SLOW=1`: every run by `run.sh`, one after another, at the wall clock's pace: the suite as it was (its reference
  results). A converted suite is proven by both (same PASS/FAIL, numbers within the run-to-run spread).
- `TB_FIXED=0` (real-time frames in the batches), `TB_ISOLATE=1` (a game for each case, still unpaced and in parallel:
  a suite whose cases can't share a game), `TB_JOBS=N`, `TB_RATE`, `TB_NODRAW`, `TB_STATS=1` (games, cases, seconds).
- The cases, outputs and `stats.json`: `<tree>/scratch/testbatch/<suite>/`.

Waits that end on a condition (engine, `vr_testbatch.cpp`), in place of a fixed `waitN` long enough for the slowest
run; each counts frames as `wait` does (a server tick each) and goes on at once when its condition holds:

- `vr_waituntil <cvar> <op> <value> <frames>`: until the cvar compares so (`== != < <= > >=`; numbers as numbers,
  else text, `==`/`!=` only). QC can raise a flag for it with `cvar_set`.
- `vr_waitprint <frames> <text...>`: until the console prints a line holding the text (after the command).
- Running out prints `vr_waituntil: timed out ...` / `vr_waitprint: timed out ...` and the script goes on.

A fixed wait that a check measures across (frames, seconds, distances after it) is the check's own: replace only waits
that end on an event (the ragdoll settled, the line printed), and prove the suite again.

`TB_STATS=1` also prints the replay's time and each run played alone after the batch (a script built from an earlier
run's output, a screenshot run): those are a game each, one after another, the usual reason a batched suite is slow.
The other is the shell between the runs: a batched suite's body runs twice (collect, replay), and every process it
starts (grep, sed, awk, python) costs 0.1-1 s under Git bash on a loaded machine. `tb_run_sh` starts none (its index:
the runs' arguments, in memory; 2026-11-22: was ~8 a run, minutes for a 100-case suite; `TB_COLLECT_STUBS=1`, set by
the reload suites, makes the collect pass's grep/sed/cut/tr/head/tail/wc/paste/sort/python no-ops); in a suite, skip the checks in the collect pass
(`[ "$TB_PASS" = collect ] && continue`), parse with bash's `[[ =~ ]]` / `read`, and check every case with one Python
at the end rather than one a case (mapflameburn_test.sh, throw_spin_test.sh).

### Batching a suite, -QuitOn and -NoDraw (testbatch2, 2026-11-22)

- **-QuitOn is batched.** A case's `-QuitOn <regex>` no longer makes it a game of its own: testbatch.py arms the pattern
  at the case's start (`vr_test_quiton "<regex>"`, engine) and turns the case's closing `waitN` into `vr_waitquiton N wait`,
  which ends at the first console line since then that matches (a script with no closing quit, the agrunt cases' shape,
  waits until its `-Timeout`). The case's header reads `exit=quit-on (the log matched '...')` as run.sh's does. The
  engine matches run.ps1's (.NET, case-insensitive) patterns as far as the tests use them: literals, `. ^ $`, `[..]`
  classes, `\d \s \w` (and capitals), escapes, `* + ?` (lazy `?` ignored), `(?:...)` groups and `|`; anything else
  matches as plain text. Lines end as in the log (echo's with a space: `\s*$`). A pattern with a `"` runs alone.
- **The clock:** a run alone (kit fast mode, since 2026-10-25) plays `vr_fixed_frames 1` at its default rate, 72 (a
  tick a frame); the batches' default `TB_RATE` is still 250 (the old real-time runs'). A suite converted since sets
  `export TB_RATE=${TB_RATE-72}` so its batch plays what `TB_SLOW=1` plays (and 3.5 times fewer frames).
- **Two forms, as the lone run behaves** (testbatch3): a closing `waitN` becomes `vr_waitquiton N wait`, a wait at the
  head of the buffer that the match ends early (what QC queues meanwhile runs after it, as behind the lone run's
  waits); a script with no closing quit then gets `vr_waitquiton <forever>`, which holds: the commands after it are taken
  out of the buffer and put back at the tick after the match, so what QC queues meanwhile (localcmd) runs at once, as
  after a lone run's script (with a plain `wait` loop there it queued behind the rest of the batch: flatitems' cases all
  timed out). `vr_test_reset` also turns flatscreen's ironsight toggle off (`vr_flat_aim`: not a +command).
- **-Low** is ignored in a batch (the copies run below normal priority anyway), so a `-Low` run batches.
- **Converting a bash suite:** `source "$(dirname "$0")/testbatch/testbatch.sh"` after qvrtest.sh; the part from the
  first run to `verdict` into `tb_body() { ... }`; `bash $KIT/run.sh $AGENT` -> `tb_run_sh`; then
  `tb_main "$AGENT" tb_body; exit $fail`. Runs with `-Out`/`-Clean`/a screenshot stay alone by themselves. Prove it:
  `TB_SLOW=1` (the old way) and batched, check by check the same (a flaky check aside), and time both.
- **When it pays:** since the spawn-free run.sh a single run costs 4-9 s held, so a suite of a dozen short runs gains
  little from the batch (two passes over the body: every `$(awk ...)`/`grep` a check runs costs 0.1-1 s, twice). It
  pays for many cases (the agrunt group), long frames (big waits), or undrawn cases. `TB_COLLECT_STUBS=2` also makes
  awk and cat no-ops in the collect pass (the flat suites' checks are awk calls between runs).
- **-NoDraw** (kit run.sh/run.ps1, and per case in a batch): `vr_mock_fast 2`, the unpaced frames not drawn. Safe only
  when no check reads what the drawing makes: screenshots and eyeshots, `r_norefresh 0` runs, "drawn eye"/"drawn ray"
  measurements (flatplay, flatpose, flatslide's sights and pose cases), first-drawn lines, the view's own place when the
  renderer computes it. A suite opts in per run (`-NoDraw` on the QC-measured runs) or as a whole
  (`export TB_NODRAW=${TB_NODRAW-1}`) once its verdicts are the same both ways.

## Harness: the release suite's lanes and profiles, in full

`Misc/release/run_test_suite.py` runs its tests in parallel lanes (`--jobs N`; 0, the default: a lane per 8 CPUs, at
most 4, 2 while the author's game runs; `--jobs 1`: one at a time). Each lane is the kit's `QVR_LANE=k` (its own game
folder `bases/<agent>/qbase.lane<k>`, its own lock, its batch copies `qbase.lane<k>.<n>`); each test's log is its own
and the summary lists the tests in the suite's order, so the results read as before. `qvrtest.lane_keys` decides what
may run beside what:

- `lane0`: a script that reads the agent's own game folder by its fixed path, the worktree's `quakevr/`, or a fixed
  network port: lane 0 only. Build such paths with `qvrtest.game_dir()` / `qbase${QVR_LANE:+.lane$QVR_LANE}` instead.
- `alone`: timing runs (`run.sh --exclusive`, unless the script gates them under `QVR_TEST_TIMINGS=1`) or a script
  that changes a file every game of the worktree reads (`ALONE_SCRIPTS`: mapgun_pickup's `quakevr/maps/e1m3.ent`):
  first, nothing beside it.
- `batch`: a testbatch suite (up to 8 copies of the game itself): at most `--batch-jobs` (2) at once.
- `tele`: the scripts that build or play `maps/vrteleporters.bsp`: one at a time.

The whole suite (the kit's `scratch/refactor/run_baseline.py <agent>`: the release suite, every `vr_agrunt_test`, the
console tests, the extra scripts) plays every case in one pool of lanes (suitespeed, 2026-11-30): a lane per 5 hardware
threads, 2 to 6 (2 while the author's game runs); each suite test's script run directly in its lane (through
`run_test_suite.py --only` they all went to lane 0 and queued on its lock: 2 hours); the lane keys above; the agrunt cases
as one testbatch run; the long tests as parts in parallel lanes (`stealth_tests.sh` takes a comma list of scenes,
`scenario_check.sh <agent> <i>/<n>` one shard of the scenes, `turned_box_test.py` its poses); the longest cases started
first (the kit's `case_times.tsv`: every case's last seconds). `run_test_suite.py` with one lane runs in its caller's.

Timing sections inside a verdict test (numbers only, no check) run with `QVR_TEST_TIMINGS=1` only: an exclusive run
waits for every other game on the machine (reload_gunshape timed out at 1200 s on it in the 1.2.0-beta1 suite).

Profiles (`--profile`): `full` (every test; final releases) and `beta` (`PROFILES["beta"]`: scenario_check,
selfchecks, changelevel_signon, stats_levelchange, settings_page, update_notice, pickup_mag, reload_eject,
throw_spin, mapgun_pickup, grip_state, slopes; about 10 min). `--list` prints a profile's tests and their lane keys.

## Harness: the test baseline config, its history

Every test run starts from `Misc/quakevr/test_baseline.cfg`: the agent's worktree has it as
`quakevr/ironwail.cfg.baseline`, which the kit's run.ps1 copies to `quakevr/ironwail.cfg` after every lane-0 run (so
the next run starts from it; a lane copies it before each run). It holds only `vr_config_defaults`, the version
markers (`vr_cfg_version`, `vr_wofs_version`, `vr_props_version`, `vr_bindings_version`: read as a saved config of this
build, not reset or migrated as an old one) and `vr_tutorial_started 1`, each with a comment. No `vr_wofs_*`,
`vr_prop_*`, calibration or other personal settings: weapons.txt, the props' and the compiled defaults reach every run,
and a test checks what ships. Until 2026-11-22 it was a copy of an old full config (14,472 lines, vr_cfg_version 141:
8,321 vr_wofs_* lines, the author's body calibration and Height 1.5474, cl_alwaysrun 1, HUD scales 3): after its
migration 566 weapon settings still differed from weapons.txt (the Super Axe's pre-11-12 offsets, ROUND25 "axelag").
A test that needs a setting off its default sets it in its own script; a line belongs here only when every run
needs it, with its reason. Since testspeed (2026-11-22) run.ps1 also copies `test_baseline.cfg` over the tree's
`quakevr/ironwail.cfg.baseline` (and `ironwail.cfg`) whenever the two differ in size or time, so long-lived trees run it
too (the old 14k-line one cost 2.7-4 s of config exec per game start) and an edit to it reaches the next run: edit
`test_baseline.cfg`, never the `.baseline` copy.

## Harness: the MP suite's profiles, which tests to run

`python Misc/quakevr/mp/mp_test.py suite` runs its default profile: every scenario but the soaks and diagnostics in
`LONG` (mp_adspose, mp_fuzz, mp_rejoin_keep, mp_voice_lossy: a quarter of the suite's time). `--profile long` runs just
those, `--profile all` everything (releases, nightly); `--only a,b` runs the named scenarios whatever the profile. The
harness's games start with `-nostartmap` (no vrstart hub before their `connect` or `map`: about 6 s a game).

### Which tests to run (2026-11-22)

`python Misc/quakevr/tests_for.py [files...]` (no files: what the branch changed against origin/next, uncommitted
included) prints a fixed rule for tables, headers and generated files, then the tests closest to the other changed
files, at most 15 (`--max N`), each file's best first, with the command that runs each, the file it is for and its last
run's time when the kit knows it. `--all` prints every file's own list (a core file's change: half the suite; the
nightly baseline covers those). What it maps: test scripts, `mp_test.py suite --only` scenarios, engine test commands, and the numbered in-engine
tests (`test_numbers.txt`) by the scripts that run their numbers. It ranks by the commands, cvars and (QC) functions a
file shares with each test, the rarest counting most (`--why` shows them). It's where to start, not proof of coverage:
add what you know it misses, and a smoke run.
