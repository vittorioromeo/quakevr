# Flatscreen play (`-flatscreenmode`)

Quake VR's gameplay played on the desktop screen, with no headset. Everything here is behind the command-line flag
`-flatscreenmode` and only while there is no headset session (`VR_IsActive() == 0`) â€” and the flag implies no session
(see below). Start the game without the flag and none of it happens.

Engine side: `Quake/vr/vr_flatplay.cpp`. Game-code side: `Quake/game/vr_util.cpp` (`VR_FlatPlay`), `Quake/game/weapons.cpp`,
`Quake/game/vr_wpnforcegrab.cpp`.

## Turning it on

    ironwail.exe -flatscreenmode

**`-flatscreenmode` implies no VR backend.** The mode runs only while no headset session is up, so the flag is what asks
for no backend at all: no OpenXR session, no mock one either â€” what `vr_backend none; vr_restart` used to be typed for.
The game says once, in the console, that the flag implied it (`startBackend`, `Quake/vr/vr_main.cpp`). Start the game
without the flag to play in a headset.

`vr_flatplay_status` (console, or Debug > Reports > Flatscreen Play Status) says whether the flag was given, whether a
headset session is up, and whether the mode is on.

## What the mode does

**The hands are tracked by the game, not by a headset.** The client marks the player's hands as tracked
(`QVR_BUTTON_HANDSTRACKED`, `Quake/vr/vr_client.cpp`), which is what lets the game run its VR gameplay for a flatscreen
player at all: held weapons, the force grab, melee, the holsters, body touches.

**The arms are posed by the game** (`flatplay::poseHands`, called from `Quake/vr/vr_hands.cpp` in place of the old
straight-out-in-front pose). The pose is built from the view angles, the weapon in each hand and the player's own motion:

- a held weapon sits out in front of the chest, on its own side, the elbow bent; an empty hand hangs at its side whatever the look (fingers down, level with the body: `hangPitch`, until it punches, reaches or goes to a grip); the free hand
  rests near the other hand's gun;
- the hands are turned so the weapon in them shoots along the crosshair, whatever that weapon's Shot Pitch and Yaw
  (`aimRotAtCrosshair` inverts `weapons::shotAngles`), and a gun points from its muzzle at what the crosshair is on
  (see The aim, below); the drawn gun and its muzzle follow the hand, so the shot and the viewmodel agree;
- the whole pose is measured from the shoulders (`hands::bodyAnchor`), so it follows the body
  whatever the height calibration; `vr_flat_reach` scales how far the hands sit from them;
- the drawn hands are held to what the arm can hold them at (`vr_flat_arm_hold`, in `drawnOffset`): the flat anchor does
  not tip with the head (`hands::bodyAnchor`) while the body the arms hang from does (`avatar::solveTorso`), so a look
  straight up, a knock or a punch can ask a hand for more than the arm has, and past that the drawn hand hangs off the
  wrist the arm ends at. Each drawn hand is kept within `armSpan()` â€” the model's bones with `vr_body_arm_length` and
  `vr_body_arm_stretch`, plus the shoulder's own `vr_body_shoulder_reach` â€” of the shoulder the body poses that arm on,
  and the hands follow the view's up and down only as far as `vr_flat_pose_pitch`. A punch is a *thrust along the aim* (`punchSwing`: chambered back along the arm's own line, thrown to what
  the arm can hold the hand at, drawn back again â€” and not eased, because the game's melee rules ask the striking hand
  for vr_melee_speed, and thrown no further than the arm can hold it (0.13 s chambered, 0.12 s out, 0.22 s back: a punch peaks near 7 m/s against the 3.2 m/s the game asks a striking hand for), not the straight shove off the shoulder it used to be: that one asked the off hand's arm for 14 units more than it
  had, and its hand ended 401 mm off its wrist.

**The hands are locked to the view.** The game's pose is rigid in the view's frame (only a change of pose â€” a weapon
taken, a punch, E's reach â€” is eased, in that frame). The hands are made at the frame's start, before the mouse turns the
view and before the client moves the player, so in this mode they are made again twice (`hands::relatch`, the frame's
velocities kept): for the move (`buildMove`: the shots go where the crosshair is now) and for the drawn view
(`VR_SetupViewEntities`: the origin just moved to). The drawn hands are then carried onto the camera as drawn (Quake's
view bob, strafe roll, kick and step easing). With the three looks below at 0 the drawn weapon does not move in the view
at all (0.014 units strafing and turning; it was 23.7 units strafing and 7.5 degrees at 540 degrees a second turning).

**The looks** are the drawn hands' only (`flatplay::drawnOffset`, added like the fatigue shake; the muzzle is put back on
the steady hand), so the shots and the aim stay on the crosshair whatever they are set to (the drawn gun also eases onto
the aim's turn, 18/s, where the game's hand has it at once: the crosshair crossing a near edge moves its point by metres):

- **Move Sway** (`vr_flat_sway`, 1): each change of the player's velocity kicks the hands the other way and a spring
  settles them, a little overshoot: they lag as he starts and stops (~1.3 units), dip on a jump and on a landing. At a
  steady run they are where they rest;
- **Walk Bob** (`vr_flat_bob`, 1): a figure of eight on the ground, its size and rate with the speed (0.7 units across,
  0.6 down, a little roll at a run), and breathing at rest;
- **Turn Lag** (`vr_flat_turnlag`, 5; -10..10) and **Turn Lag Recovery** (`vr_flat_turnlag_speed`, 1): "weapon inertia": the hands
  keep their direction as the view turns and a critically damped spring brings them back (18/s times the recovery).
  ~2 degrees behind at 180 degrees a second, at most **Turn Lag Cap** (`vr_flat_turnlag_cap`, 10) times the amount (softly),
  back within a quarter second. A view set in one frame (a teleporter, a respawn) leaves no lag. Negative (down to -3), the
  same shown the other way: the hands lead the turn, swinging into it ahead of the view (his words: "Goldeneye-like 'turn
  with the camera'"); `flatlagbob_test` turning right: the main hand's yaw off the view -5.7..-2.3 locked,
  -7.9..-4.5 at 1, -6.2..-2.8 capped at 0.5, -3.6..-0.1 at -1;
- **Walk Bob Forward** (`vr_flat_bob_fwd`, 0: off) and **Ironsight Bob Forward** (`vr_flat_ads_bob_fwd`, 0.15 of it sighted):
  separate from Walk Bob, the body, arms and gun bob forward and back together on a walk (`fwdBob`, through `bodyRide` and
  `drawnOffset`), in step with it (forward at each step's dip: -cos of twice the bob's phase), along the view's own forward,
  pitch included: 0.6 units each way at a run per 1. Measured at 2, running (flatlagbob_test, camera frame): the main
  hand's forward range 0.20 -> 2.41 units, its shoulder's 0.01 -> 2.35; looking 40 down 0.20 -> 2.26 and 0.05 -> 2.35.

These are tuning constants (`tune <name> <value>`; **Debug > Tunables > Flatscreen > Looks**, saved in `tunables.cfg`). Debug
> Reports > Flatscreen Play has Status, Print (`vr_flatplay_debug`: prints each E and V press, each hand's punch and where
the hands are; 2: each frame the drawn weapon in the camera's frame, `flatview:` (its place, and its yaw, pitch and roll as a turn in that
frame, so the camera's strafing roll reads none), each move's shot against the view,
`flatmove:`, each gun's aim, `flataim:`, and each drawn hand against the arm the body poses for it, `flatarm:` -- how far its
wrist is off the body's wrist, how far the hand is past what the arm can hold it at, its speed and its wrist's bend), and
Punch (`vr_flat_punch`). Test: `bash Misc/quakevr/flatplay_test.sh <agent>`.

**The keys.** Read from the keyboard state, not from bindings â€” nothing is rebound and no config changes (a flat key's bind
just does not run while the mode runs: `VR_FlatKeyOwned`); each `vr_flat_key_*` holds up to two keys ("c CTRL"); they only work
while the game has the keys (`key_dest == key_game`). A punch is not a key: it reads the hand's own fire button
(`client::attacking`, what LMB and RMB drive in VR), so `+attack`, `+offhandattack` and `vr_flat_punch` reach it from the
console.

| Key | |
|---|---|
| mouse LMB | with **one weapon held, in either hand, and the other hand empty**, fires it; otherwise (a weapon in each hand, none, or anything in the hand beside the weapon: a prop, a rock, a brick, a torch, a body part, a carried monster) acts with the right hand, whatever it holds (as in VR, and as when dual wielding: a gun fires, a prop strikes; his notes 2026-11-11). With a weapon a swing strikes with in the hand it drives â€” an empty hand (the fist), the axe, the maul, the sword, the crowbar, the super axe â€” it is also the punch `V` makes With **both hands empty** (no weapon, nothing held) it is a jab, each hand in turn, the right first; held, one after another (`vr_flat_jab_repeat` 0.4 s apart, never before the last draws back; `vr_flat_jab_alternate` 0: the right hand's punch; since 2026-11-27, see "Fists: jabs and the crossed-arms guard"). |
| mouse RMB | with **one weapon held, in either hand, and the other hand empty**, the ironsight: held while the button is held (`vr_flat_aim_mode 0`, the default) or a click on and the next off (`1`; Movement > Locomotion, Desktop Screen Play > Right Click Ironsight), and it fires nothing; otherwise (a weapon in each hand, none, or the left hand holding anything beside the one weapon) acts with the left hand, whatever it holds (as in VR; the same punch with a swinging weapon, a prop in the fist or the fist; `vr_flatitems_test 10`). With **one melee weapon** held it is the parry's guard instead (since 2026-11-10; see "Parry guard"). With **both hands empty** it is the crossed-arms guard instead (`vr_flat_fist_guard`, since 2026-11-27; see "Fists: jabs and the crossed-arms guard"). |
| `Q`, `E` | lean left and right while held (`vr_flat_lean_toggle 1`: a press leans, the next stands straight): see Leaning below. The keys are `vr_flat_key_lean_left` and `vr_flat_key_lean_right` (default `q`, `e`; `""` none); `+flatleanleft` / `+flatleanright` hold them from the console. E was the force grab (now mouse 4) and Quake's `+moveup` (dropped from the default binds: jump swims up) |
| `3` | swaps what the two hands hold (`impulse 48` â†’ `VR_FlatSwapHands`, `Quake/game/vr_wpnholster.cpp`): each weapon with its magazine and its next shot's time; one weapon goes to the empty hand. A hand carrying a box or a prop keeps it and nothing swaps (`B` lets it go). The key is `vr_flat_key_swap` (a bind name, default `3`; `""` none). 3 was the third weapon's slot key (`impulse 3`): in the mode the weapons are reached with `1`, `2` and the mouse wheel, which cycle through every weapon collected, the third included |
| `Z` | starts and stops bullet time (`vr_bullettime.cpp keyPress`): the headset's own rules â€” `vr_bullettime_enabled`, a single-player game, the meter's `vr_bullettime_min`, the cooldown, the bounce guard `vr_bullettime_trigger_cooldown` â€” and its meter is the status bar's bar (below). The key is `vr_flat_key_bullettime` (default `z`). Z was bound to nothing before |
| `R` | reloads (Reloading, below): `vr_flat_key_reload` (default `r`; `""` none) |
| Mouse 4 | force-grabs what the view is pointed at (`impulse 46` → `VR_Forcegrab_FlatGrab`; the search, the flight and the catch are the game's own force grab, with the headset's sparks, glow outline, tendril, trail and sound). With both hands empty the dominant hand grabs (`vr_handedness`; the right by default), else the empty one; with both hands holding weapons there is no hand to collect with and it does nothing. The key is `vr_flat_key_grab` (default `mouse4`, the side button the shove leaves; `""` none) |
| `F7` | the toolgun in the right hand; again, gives back what that hand held (`impulse 49` → `VR_FlatToolgun_Toggle`; `vr_flat_key_toolgun`). With it held the left button is its trigger, mouse 3 opens its panel and `N` held is its X/A: see The toolgun below |
| `F8` | the fly camera (below) |
| Mouse 3 (the wheel's button) | the front kick (`vr_flat_key_kick`, `vr_flat_kick`) |
| `Tab` | held: the holster menu, let go over a button to use it (or a press opens it and the next closes it: `vr_flat_holster_menu_mode` 1; Holsters, below; `vr_flat_holsters`) |
| `1` | holsters on (the default; his words 2026-11-22): cycles the **left** hand through the holstered weapons in holster order (the menu's: L/R shoulder, L/R hip, L/R chest), each press the next one drawn and the one it held back into the holster it came from (else a free one: a trade when all are full), after the last the empty hand (`vr_flat_key_cycle_left`, `impulse 86` → QC `VR_FlatHolster_Cycle`). A weapon too big for a holster, or none free, and nothing moves (a short message). With `vr_flat_holsters 0`: cycles the left hand through the weapons collected, as before |
| `2` | the same for the **right** hand (`vr_flat_key_cycle_right`, `impulse 87`) |
| `1` / `2` held | the weapon wheel (`vr_flat_wheel` 1, the default, holsters on; his words 2026-11-23): held `vr_flat_wheel_hold` (0.15 s), the headset's weapon wheel opens for that hand where the hand is on the screen (`vr_flat_wheel_size` 0.5 of its height), time slowed (`vr_weaponwheel_timescale`, 0.5), the crosshair faded. The mouse is its cursor (the view stays; `vr_flat_holster_menu_cursor_speed`); let go of the key on a slot: that hand takes the holster's weapon (what it held back to its own holster), EMPTY HAND puts it away, DROP drops what it holds (6 / 7's), UNLOAD empties its gun's clip into the reserve (the holster menu's UNLOAD), BACK POUCH sends that hand for a grenade as `G` does (its gun holstered first; split GRENADE / CLUSTER when multi-rockets are carried too; `flatgrenade` mode of the test); greyed slots do nothing; let go off the wheel (or Esc): nothing. With the wheel on a tap cycles when the key is let go; `vr_flat_wheel 0`: 1 / 2 cycle on the press, as before. One wheel with the headset's (`vr_weaponwheel.cpp`: its provider, image and QC `VR_Wheel_Pick`); flat adds only the keys, the mouse cursor and the placement. Settings: Flat-screen settings, after the holster menu's rows. Test: `Misc/quakevr/weaponwheel_test.sh <agent> flat` |
| `4`, `5` | holsters on: the left / right hand's weapon into a free holster: the one it was cycled out of, else its side's hip, chest, shoulder, then the other side's (`vr_flat_key_holster_left` / `_right`, `impulse 88` / `89` → `VR_FlatHolster_Put`, the headset's `VRHolsterHandWeapon`); none free: nothing, "No free holster for the ..." |
| `6`, `7` | holsters on: the left / right hand drops what it holds (`vr_flat_key_drop_left` / `_right`: the holster menu's DROPs, `impulse 78` / `79`) |
| `V` | a punch with the right hand: a real motion of the hand (wound up, thrown, drawn back), so the game's own melee rules decide whether it lands. `vr_flat_punch [main\|off]` drives either hand's punch from the console. A weapon that no swing strikes with never punches from its fire button â€” the chainsaw's trigger runs its chain, a gun's fires (the mode's own weapon set: `punchesWith`, `vr_flatplay.cpp`); `V` is the hand's punch whatever it holds, as it was (`vr_flat_punch main v` from the console). With a weapon in the hand the punch is the **overhead swing** (`overheadSwing`; 2026-11-10): the hand winds up over the head with the weapon turned up 90 degrees, waits a moment, and comes down round the shoulder to the crosshair, the wrist turning all the way until the weapon points down; the fist keeps its straight throw. Its poses are tunables: the top `vr_flat_swing_raise_{fwd,up,out,pitch,yaw,roll}`, the end `vr_flat_swing_end_{fwd,down,out,pitch,yaw,roll}` and a melee weapon's follow-through `_end_{pitch,yaw,roll}_melee`; a melee weapon is always held turned by `vr_flat_melee_hold_yaw` / `_hold_roll`. The punch and the swing go for what the crosshair's ray hits, as the guns aim, no further than the arm reaches along it, so the blow ends on the ray. A button's blow is deliberate to the melee rules (.handsynth 4/8, QC `VR_HandMotionAction`): no run-up, wrist or wiggle is asked of it, so any windup lands. The windup itself strikes nothing (`vr_flat_swing_wind_strikes 0`: the hand's motion is the game's until the top; it knocked a near knight out of the strike's way), and a swing that meets a wall stops where its own path from the frame before met it, so a short strike still lands its wall blow (test `Misc/quakevr/flatswing_test.sh`). One hand at a time (`vr_flat_punch_both 0`): the other hand punches only once the first draws back. A punch tips the view down into it and rolls it toward its side, and turns and leans the chest (`vr_flat_punch_cam_*`, `_torso_*`); the swing tips the view and chest back with the windup and forward with the strike (`vr_flat_swing_cam_*`, `_torso_*`). The view's tilt is the drawn view's only (`VR_FlatViewLean`): the aim and the shots stay. A press while that hand's punch runs is no new punch. An empty hand on the held weapon's grip lets go of it for its punch and takes it again after. Every number: Debug > Tunables > Flatscreen > Shove And Melee; `vr_flat_melee_probe` prints each blow's; test `Misc/quakevr/flatmelee_test.sh` With one weapon held, in **either** hand, and the other hand empty (no prop in its fist), V is that weapon's quick melee by its own hand (since 2026-11-27; before, a weapon in the off hand alone left V to the empty right hand's overhand); both hands empty, the two-fisted blow; a weapon in each, the right hand's. |
| Mouse 5 | a shove: an open hand pushed out in front of you, the headset's one-hand shove (`vr_flat_key_shove`, `vr_flat_shove_*`; QC `VR_FlatShove`). Since 2026-11-10 it winds up first (drawn back, the palm turning to the target, fingers up: `vr_flat_shove_wind_*`, `_palm*`), then pushes fast (`vr_flat_shove_push_time`; it lands at the push's end), holds (`_hold_time`) and comes back (`_recover_time`; each part its own seconds since round 2, 2026-11-10, replacing `vr_flat_shove_time` and its shares); the shoving hand's place follows the pose critically damped, 95% of the way in `vr_flat_shove_smooth` (0.08 s; his note 2026-11-10, "add some fast smoothing": the push moved it 30 units in a frame at 60 fps, 13 at 144, now 19 and 8.5; the times and the landing unchanged, the hand trails by about 0.03 s; `smoothShove`; test `flatshovesmooth_test`) at a point `vr_flat_shove_aim_up` over what the crosshair hits, with a quiet, lighter copy of the fist's swish (`vr_flat_shove_swish`, `_swish_pitch`). Both hands push when both are free, when each holds a weapon (kept held, palms out, as the armed humanoids shove: `vr_flat_shove_both_armed`), and always with `vr_flat_shove_both_always 1`. A free hand on a two-handed weapon's grip lets go of it to push (`flatplay::shoving`, as for a punch; it used to stay on the grip, so the shove never showed). On their way back the hands' physics bodies pass through ragdolls and corpses (.handsynth 16/32), so what they shoved is not dragged back. The view's own motion of the hands never swings, flicks or pries anything (archive/ROUND24.md, "Hand motion source"). |
| C, Left Ctrl (`vr_flat_key_crouch`) | crouches while one is held, stands up as it is let go; `+flatcrouch` and `-flatcrouch` hold and release the same from the console (see Crouching below). Right Ctrl is the same key to the engine (`K_CTRL`: `Quake/in_sdl.c`). While the mode runs it is the crouch key **only** â€” the plain game's `+attack` does not run, so holding Ctrl crouches and fires nothing; `vr_flat_crouch_fire 1` lets the binds run too, and Ctrl fires as it crouches (see The crouch keys and their binds below) |
| `F` | switches the flashlight: the engine's own `vr_flashlight_toggle`; put out, it stays out (a level change and a saved game included) |
| `9` | dims and lights the gear: the wrist gadget's side button in VR (`vr_gear_lights_toggle`, `vr_gearlights.cpp`: the visor's panels and the guns' ammo screens dimmed to `vr_gear_lights_screen_dim`, their light with them; kept in the config). The key is `vr_flat_key_gearlights` (default `9`, bound to nothing by `default.cfg`; `""` none). Since 2026-11-22 (Hotkeys, below) |
| `H` | grabs or pulls with the empty hands (`vr_flat_key_pull`; `vr_flat_grab_hold` 1: while held): what goes in one hand flies there and is held as by the force grab (ROUND29 "flatgrab"), big things are dragged with both |
| `B`, tapped | lets go of what a hand holds (`vr_flat_key_throw`; `6` / `7` the left / right hand's alone), the off hand first and the main hand after (his words 2026-11-10: "drops the object held in the non-dominant hand first"; the main hand first until then) (`VR_Forcegrab_FlatDrop`, `Quake/game/vr_wpnforcegrab.cpp`): a weapon out of the hand the way the game drops one -- never handed to the other hand on its grip (his words 2026-11-10: the grip hand caught a dropped Enforcer's rifle as a prop) -- a box or a prop carried in it let go at his feet (physics again, free to take again); carried in both hands, one press frees both. |
| `L` | take and open the belt lighter in a free hand, or stow it (see The belt lighter, below) |
| `G` | the quick grenade (The quick grenade, below): `vr_flat_key_grenade` (default `g`; `""` none) |
| `B` | the throw and drop key (The throw key, below): held winds up, let go throws what a hand holds along the crosshair: `vr_flat_key_throw` (default `b`; `""` none); a quick tap drops what a hand holds |

`1` and `2` go through the existing weapon cycling (`CycleWeaponCommand`, the controller's B and Y); `getWeaponCycleMode`
In this mode the cycle (1, 2 and the mouse wheel) also stops at the empty hand (the fist), both directions; VR cycling is unchanged.
returns ALLOWED while the mode is on, whatever `vr_weapon_cycle_mode` says. The other number keys keep Quake's own
weapon select.

**The hands are closed.** There is no grip to hold on the desktop, so a flatscreen hand reports its grip as pressed:
`gripping()` in `Quake/vr/vr_client.cpp` answers for the `QVR_VRBITS0_*HAND_GRABBING` bits and for `client::grabbing`
while the mode runs. The game's hold checks ask for that bit (`VRWeaponLetGo` in `Quake/game/weapons.cpp`, the carried thing's
upkeep in `Quake/game/vr_carry.cpp`), and with an open hand everything a flatscreen player is given leaves the hand on the frame
it arrives in. With it, what the mode puts in a hand stays there: `E` takes, `1` and `2` move weapons between the hands,
and a hand lets go of nothing by itself (`G` is the key for letting go).

**Reloading** (his words 2026-11-08; Movement > Locomotion, Desktop Screen Play > Reloading, Auto Reload).
`vr_reload_mode` is the one reloading setting of both modes (onereload; `vr_flat_reload` is gone): in every mode but 0 a
gun has its clip here, and a gun's own mode (`vr_reload_mode_<gun>`) counts as on or off: Off, it fires from the reserve
and no readout shows a clip. The menus' row is Off / On on the flat screen; On is the last mode used
(`vr_reload_mode_last`). The clip (`VRIsWeaponReloadingEnabledForInst`, `Quake/game/vr_util.cpp`), refilled as VR's Hip Holsters mode refills it (`VRTryReloadWeapon` /
`VRReloadWeapon`: the same clip and reserve sums, sounds and haptics). It starts only from `R` (`vr_flat_key_reload`,
`impulse 55`: every hand whose gun's clip has room and whose ammo has rounds, both when dual wielding) or from an empty
clip (`vr_flat_autoreload 1`; off by default since 2026-11-09). Never from a holster a hand passes (the flat gun at rest sits in the right upper holster's
zone; the reload's own trip goes through it to the hip), a flick or a button: `VRTryReloadWeapon` returns at once for a
flat-screen player unless `Quake/game/vr_flatreload.cpp` set `vr_flatreload_go`. The immersive pieces (the pouch, magazines, the
super shotgun broken open, hand-loaded guns: `VR_Reload_ManualInHand`, `VR_Reload_MagIn`) are never a flat-screen
player's, and his clients' `STAT_QVR_RELOADMODE` is 2 (`vr_server.cpp`): no pouch or magazine drawn, and the guns' ammo
screens read clip/size over the reserve, as in VR.

The trip (`Quake/game/vr_flatreload.cpp`, `Quake/vr/vr_flatreload.cpp`): the gun's hand goes to the nearer hip holster
(`body::holsterPosition`, chosen as the trip starts) over `vr_flat_reload_down` (0.3 s), turning muzzle-down to
`vr_flat_reload_angle` (90), and the rounds go in as it gets there; it stays `vr_flat_reload_hold` (0.2 s) and comes back
over `vr_flat_reload_up` (0.3 s) (Tunables > Flatscreen > Reload). The server holds `.vr_flatrl` (`STAT_QVR_FLATRELOAD`)
up for the whole trip and the client draws it from that bit with the same times. The hand fires nothing for the trip
(`weapons.qc`, and `flatplay::routeFire`); the ironsight waits, and a two-handed gun's free hand leaves its hotspot and
hangs relaxed until the gun is back (`vr_flatsight.cpp`, `vr_twohand.cpp`). Another weapon in the hand cancels it
(before the hip nothing moved). The weapon cycle (`1`, `2`) puts a gun's clip back into the reserve and takes the next gun
loaded from it, as a pickup comes (`VR_FlatReload_CycleOut` / `CycleIn`): the hand's magazine record is carried from one
gun to the next (`VRCycleEntWeaponInst`), so its rounds were lost or loaded into the wrong gun. `vr_reload_mode 0`: no
clips, every shot from the reserve, as before.

**The procedural reload** (flatprocreload, his words 2026-11-28; Desktop Screen Play > Procedural Reload,
`vr_flat_proc_reload 1`, a rule: the host's value holds). The shotgun held in one hand, the other empty: R (or the empty
clip with Auto Reload) doesn't start the trip to the hip. The server raises the gun hand's bit (`STAT_QVR_FLATRELOAD` 16 /
32; 64 while the option is on: the ammo pouch is shown, `vr_body.cpp ammoPouchEnabled`, nudged by `vr_flat_ammo_pouch_*`)
and `vr_flatprocreload.cpp` drives the free hand: to the pouch, impulse 99 there (its hotspot the pouch's) takes a taped
pair by VR's own `VR_Reload_Take`; to the port's mouth and in, where VR's own carry test (`VR_Reload_HeldFrame`, the port's
reach) loads it; again until full. The gun's hand tilts the gun to present its port. Since reloadsys (2026-11-28) all of
this is the gun's keyframes (`vr_reloadsys.hpp`, `quakevr/data/reloads.txt`, the Reload Studio `vr_reloadstudio`; the
shotgun and the super shotgun: broken open by impulse 107, closed by 108), the hand at the port solved backwards from the
item's place there; archive/ROUND26.md "reloadsys". The magazine guns too (reloadmags: the nailguns, the thunderbolt, the nail
pistol): the magazine let out by impulse 109 (its rounds back in the reserve), a fresh one from the pouch carried up its
well's line to where a seated one sits (`hands::State::magSeat`) and seated by VR's own well test; archive/ROUND26.md "reloadmags".
A shot, a shove
or bash, the weapon changing, the free hand taking something else cancel it; a round in the hand goes back in the reserve
(`VR_FlatReload_ProcPutBack`). Failsafes: the client cancels (impulse 106) when a round at the port isn't seated within
`vr_flat_prl_failsafe` or the pouch gives nothing; the server when nothing is taken or loaded for `vr_flat_prl_giveup`.
Every other gun: the timed trip. Timings, eases, angles: the keyframes (the Reload Studio).
**The dual reload** (dualreload, his words 2026-11-28 and his decision that day: reloading needs a free hand, dual wielding
holsters by itself; Desktop Screen Play > Dual Reload, `vr_flat_dual_reload 1`, a rule; `Quake/game/vr_flatdualreload.cpp`). A gun
in each hand (the holsters on), R or an empty clip: the off hand puts its gun in a free holster (its own side's hip first,
`VR_FlatHolster_FreeFor`), the free off hand reloads the main gun by the procedural reload, then both hands at once go to
their own hips (the main gun put away, the off gun drawn), the free main hand reloads the off gun, and the main hand draws
its gun back: each gun ends in the hand it started in; a full gun is skipped (one put, one reload, one draw). The main gun
first: its keys as tuned (not mirrored), and it is ready first. The trips are `vr_flatreload.cpp`'s hip trips
(`STAT_QVR_FLATRELOAD` 128 / 256, the holster * 512 / * 4096; `vr_flat_dual_reload_down` / `_up`, `_pause` after each
reload for its end keys; all / `vr_reload_speed`). No free holster: refused (a word, the pouch's empty knock), nothing
moves. A shot or a dry click, the reload cancelled (a punch, a melee, its failsafe), a gun moved (a hand swap, the holster
menu, a pick-up): the holstered gun is drawn back into its hand if that hand is free, else it stays holstered. A level's
end draws it back at once; death drops the plan. Test: `Misc/quakevr/dualreload_test.sh` (`matrix`, `cuts`); the strip:
`dualreload_strip`.
On the move (prlmove): the round is aimed at the port in the game's frame and the move sends that same port
(`flatprocreload::portNow`); the server's carry keeps the round in the hand through the body and the gun
(`VR_FlatReload_ProcHolds`), so running, jumping and sliding don't matter. The drawn free hand rides the drawn gun from the
carry to the insert; its fingers grip the pair as a headset's do (`gripShare`). A key's hand offset at the port nudges
the hand and its pair there. Test: `Misc/quakevr/flatprocreload_test.sh` (`base`, `matrix`).

**The guns' own parts** (his words 2026-11-10; `Quake/game/vr_flatreload.cpp`, VR's immersive functions reused: the same sounds,
casings and physical magazines, with their caps on rounds lying about). Desktop Screen Play's toggles, Tunables >
Flatscreen > Reload's times:
- `vr_flat_ssg_break` (1): the super shotgun fired empty breaks open `vr_flat_ssg_break_delay` (0.15 s) after the shot
  (`VR_Reload_SsgBreak`: its spent shells thrown out; the clients draw it open, `ssgBreaks()`), only dry-clicks open
  (`VR_Reload_SsgIsOpen`), and the reload snaps it shut `vr_flat_reload_close_delay` (0.1 s) after its rounds go in at
  the hip (`VR_Reload_SsgClose`). The hip's reload no longer throws out shells of its own (`VRReloadWeapon`).
- Open, the held gun eases into a pose of its own (his words 2026-11-10; `Quake/vr/vr_flatreload.cpp` `OpenPose`, from
  the server's weapon flag): `vr_flat_ssg_open_pitch` (-10: muzzle up), `_yaw` (12: inward), `_roll` (-15), `_fwd` (0),
  `_up` (3), `_out` (-1) over `vr_flat_ssg_open_in_time` (0.2 s), back over `_out_time` (0.2 s) once shut; the left hand's
  yaw, roll and outward move mirrored. The revolver's cylinder out has the same set, `vr_flat_rv_open_*`, all 0 by
  default (its swung-out cylinder reads well as held). A drawn pose that the server sees as the hand's (as the reload
  trip's): the gun can't fire open, so no shot follows it, and its crosshair is held on the centre and dimmed as a
  reloading gun's (`flatreload::openShare`). `vr_flatreload_report` prints each hand's turn and move.
- `vr_flat_mag_eject` (1): a magazine gun (`VR_Reload_UsesMag`) fired empty drops its magazine
  `vr_flat_mag_eject_delay` (0.1 s) after its last round (`VR_Reload_EjectOut`, VR's eject button's: a round lying about,
  pushed out at `vr_flat_mag_eject_speed`, 40 u/s; the nail pistol's slides out of its grip first), and the reload seats
  a new one at the hip (QVR_WPNFLAG_NOMAG cleared, the magazine-in sound). R on a clip not yet empty keeps its magazine.
- The magazines are always drawn in flat-screen play (`magazinesShown()` in `Quake/vr/vr_view.cpp`: the held guns',
  the holsters', the guns lying about; full with `vr_reload_mode 0`). Its box is sent as in VR (where an ejected one
  starts), but a flat hand never takes hold of it (`magazineHand`).
- `vr_flat_revolver_eject` (1): the revolver fired empty swings its cylinder out by itself
  `vr_flat_revolver_open_delay` (0.15 s) after its last shot (`VR_Revolver_Open`), its six spent shells thrown out once
  it is fully out (the drawn swing, 0.14 s) and `vr_flat_revolver_eject_delay` (0.1 s) after (`VR_Revolver_Eject`;
  `VR_FlatReload_RvEjectFrame`, at the hip at once if the hand gets there first), and stays out until the reload (its HandFrame no longer swings it home), a dry click a pull
  (`VR_Revolver_Attack`, flat play only; in a headset a pull out does nothing, as before). A reload with live shells left
  swings it out as the trip starts, only the spent ones out (`vr_rv_keep_live`). Either way it swings home
  `vr_flat_reload_close_delay` after the rounds go in (`VR_Revolver_Close`); brought back loaded (a weapon cycle, a
  pickup) it is home again quietly (`VR_Revolver_Home`).
Anything still due when the hand gets to the hip (an empty gun reloaded at once) is thrown out there first. A trip
cancelled leaves the super shotgun open (a gun brought back loaded is closed and has its magazine again); the revolver's
cylinder swings home by itself. There is one flat reload mode (the hip trip); these apply to it.

The status bars (every `hudstyle`, `vr_flat_hud` on and off; `VR_FlatHudClip`, `Quake/sbar.c`): a gun with a clip shows
the clip in the big numbers and the reserve in small type beside them (the left hand's to their right, the right hand's
and the classic bar's to their left). Debug > Reports > Flatscreen Play: `vr_flatreload_report`, `vr_flat_reload_debug`,
`vr_flat_reload_pose` (the main hand held at the hip with no reload). Test: `Misc/quakevr/flatreload_test.sh`.

**A box grabbed with `E` is taken at once.** `VR_Carry_AutoCollect` (`Quake/game/vr_carry.cpp`) follows `vr_carry_autocollect`, the
menu's Item Pickup Mode; for a player in the mode it counts as at least 1 â€” mode 1's collectable set, ammo and health
(backpacks are mode 2's) â€” whatever he has saved, since there is no hand-to-hand step on the screen to confirm a pickup. The
cvar itself is never written, so a headset player on the same save keeps what he set.

**Holsters** (`vr_flat_holsters`, on by default; his words 2026-11-10: "for fairness with the VR gameplay ... only carry
6 weapons of their choice in their holsters, plus 2 weapons in their hands maximum"). What he carries is the headset's:
the six holsters (`holsterweapon0..5`, `Quake/game/vr_wpnholster.cpp`) and the two hands, nothing else. The weapon keys that
picked a weapon from what was collected do nothing: `1`, `2`, `4`..`9` (their binds skipped: `VR_FlatKeyOwned`) and, in
the game code, impulses 1..8, the cycle's 10, 12, 15, 16 and Quake's 225, 226 (`VR_FlatHolster_Impulses`,
`Quake/game/vr_flatholster.cpp`); `3` swaps the hands as before. A weapon walked over goes into a free hand; with both hands full it
stays where it lies (`weapon_touch`'s headset rule: a hand must be free). Off: the weapon keys and the wheel cycle as
before.

**The holster menu** (`Quake/vr/vr_flatholster.cpp`): held open by its key (`vr_flat_key_holster_menu`, default
`TAB LTHUMB`; MMB until flatmenu4, which gave the middle button to the quick punch, `vr_flat_key_punch` "v RTHUMB" now; `+flatholsters` / `-flatholsters` from the console; not while the toolgun is in the right hand, whose panel the
same button opens). While it is open time runs at `vr_flat_holster_menu_timescale` (0.3: bullet time's slow-motion path,
`timescale::wanted`, eased by `vr_timescale_ramp`), the view is blurred by the visor glass's own blur
(`vr_flat_holster_menu_blur`, 6 px at 1080p; `visor::menuBlur`), the crosshair fades (`vr_flat_holster_menu_xhair_fade`),
the mouse moves the menu's cursor and not the view (`VR_FlatToolgunMouse`; `vr_flat_holster_menu_cursor_speed`) and the
left button clicks on it instead of firing (`flatplay::routeFire` routes nothing). How the button works is
`vr_flat_holster_menu_mode` (his words 2026-11-10; Advanced Settings > Movement > Locomotion, "Holster Menu Wheel Button"): 0
(Release to Pick, the default) open while held, and letting go clicks the button under the cursor ("so that I can quickly
hover what I want and release the mouse wheel"); letting go over no button, or after a left click in that hold, only
closes it (the old hold + left click still works, one or more clicks, with no second click on release); 1 (Toggle) a
press opens it, the left button clicks as often as wanted, the next press closes it. Esc closes it in either mode (in
mode 0 until the button is pressed again). **Drag and drop** (his words 2026-11-13): the left button held on a weapon
(a hand's or a holster's) picks it up, its thumbnail follows the cursor, the slots it may go to lit and the rest greyed;
let go on one: hand to holster or back (that holster's L or R impulse), hand to hand (SWAP's), holster to holster (impulse
24 + the pair: QC `VR_FlatHolster_SwapHolsters`, a trade or a move into an empty one); on nothing or its own slot it is
cancelled. The rules are the buttons' (a carrying hand, a weapon too big for a holster: STAT_QVR_FLATUNLOADFULL bits 2
and 3, QC `WeaponIdToHolsterable`). The menu is the wrist gadget's screen as the visor's panels are
(`gadget::renderHolsterMenu`, `vr_gadget_holster.inc`: its palette, font, frames, CRT look `vr_flat_holster_menu_crt`, the
mount's glow): the holsters on a rough figure on the left (shoulders high, the chest's in the middle, the hips low, his
left on the left), each with its weapon's thumbnail (`toolgun::icons`, the model from its side), its name and [L] [DROP]
[R]; the hands on the right, each with DROP, SWAP between them and DROP BOTH under them in the middle. Its size `vr_flat_holster_menu_size` (0.62 of the
window's height), its fade `vr_flat_holster_menu_fade_time` (0.12 s). A click sends an impulse (`Quake/game/vr_flatholster.cpp`):
60 + 3i + 0/1/2 for holster i's L, DROP, R (`VR_FlatHolster_Swap`: the holster and that hand trade what they hold, each
weapon with its record, through `VRDrawHolsterWeapon` and `VRPutWeaponInHolster`; a weapon too big for a holster is
refused as in a headset; a hand carrying a prop keeps it; `VR_FlatHolster_Drop`: the weapon laid
`vr_flat_holster_drop_ahead` units ahead, with its record), 78 and 79 the left and right hand's DROP
(`VR_Forcegrab_FlatDropHand`), 81 DROP BOTH (each hand's `VR_Forcegrab_FlatDropHand`, the off hand's first, as `B` tapped; dim
when both hands are empty), 48 SWAP (`VR_FlatSwapHands`, 3's), 82 and 83 the left and right hand's UNLOAD
(`VR_FlatHolster_Unload`: the clip's live rounds back into the reserve, as many as fit under its cap; dim with the clip
empty, and greyed with that ammo full up so that no round would fit: `.vr_flatrl_full`, `STAT_QVR_FLATUNLOADFULL`, his
words 2026-11-11). A button that would do nothing is dim and its click does nothing. Saves and level changes keep the holsters as in a headset (they are the same fields). Debug > Reports >
Flatscreen Play: `vr_flat_holster_menu_dump`, hold and let go, `vr_flatholster_test` (`Misc/quakevr/flatholster_test.sh`).

**Pickups: walked over, or taken with `E`.** A flat-screen player has no torso to let armour go over and no holster to reach
for, so what those gestures take goes on by touch (`VR_PickupObj_Handtouch`, `Quake/game/items.cpp`: the headset's "walking over it
does not take it" asks `VR_FlatPlay` as well as `VRHandsTracked`, because the client marks his posed hands tracked). Walked
over, armour, keys, the biosuit and the wetsuit, runes, powerups and weapons are taken, under their own rules (`armor_touch`:
only better than what he wears). `E` on any of them is taken at once too, as a box is (`VR_Carry_AutoCollect`). What cannot
be taken (armour no better than his, a box when full) stays in the hand; `G` lets it go, and a shot from the other hand is
not affected. Ammo and health boxes and backpacks are walked over too (his words 2026-11-05: "walk over all"): a box rests
by its drawn shape with its small box below the floor's plane, under his feet, so the engine touches a flat-screen player's
pickup box up to 18 units under them (`flatPickupUnderFeet`, `Quake/vr/vr_physics.cpp`). The box's own rules decide: full
shells or full health, it stays; megahealth over 100; a monster's backpack (the armed grunts' too). Test: `bash Misc/quakevr/flatitems_test.sh <agent>` (`vr_flatitems_test 1..5`, Debug > Tests > Flat Items);
`vr_flatitems_test 4` is the plates before and after from the front (`vr_flat_orbit 180 70`).

**The console's `give` keeps the ammo id.** `Host_Give_f` (`Quake/host_cmd.c`) ends by writing the new ammo *count* into
`.currentammo` for the classic status bar, by `.weapon` taken as an `IT_` bit. In the VR progs `.currentammo` is the main
hand's ammo *id* (`AID_*`) and `.weapon` a weapon id (the shotgun, 4, is `IT_NAILGUN`), so `give n 40` with the shotgun in
hand left "ammo id 40", and the next shot that updates the counters asked for it:
`VR_AmmoUtil_GetAmmoCountByAmmoId`'s assertion. A shot updates the counters when the gun has no magazine: every shot in
flat-screen play (in a headset the magazine takes the shot; an ammo pickup after a give would still update them). The switch is skipped for the VR progs (the field `ammocounter`).

**Teleporters.** Walking through a seamless teleporter (`crossPlayer`, `Quake/vr/vr_portals_gates.cpp`) the server sends an
angle: its pitch level, its yaw from a move a tick old. A headset's view is its own and only the play space turns by it; a
flat-screen player's view *is* that angle, so his look was reset at every gate. Now his client goes on from the view it has,
turned by the gate alone (`VR_FlatPortalAngle`, called from `svc_setangle` in `Quake/cl_parse.c`), and for a client on
another machine the server sends a flat-screen player's own pitch. The turn is not his, so neither the turn's lag nor the
sway's velocity kick takes it. The arm's hold (`vr_flat_arm_hold`) uses the pose's shoulder in the frame the body jumped: the
shoulder as last drawn was still in the room he left, and it held the gun there for that frame (708 units off, a blink). A
plain teleporter (`vr_portals_walk 0`, a map's non-seamless one), a level's start and a respawn have no crossing and are set
as sent. Test: `bash Misc/quakevr/flatgate_test.sh <agent>` (`vr_flatgate_test 1..3`, Debug > Tests > Flat Gate).

**Crouching (Left Ctrl).** `pollKeysFlat` (`Quake/vr/vr_flatplay.cpp`) reads Left Ctrl with `E`, `F` and `G` and eases one
number from 0 to 1 over `vr_flat_crouch_time`; `+flatcrouch` and `-flatcrouch` hold and release it from the console. That
number stands for `vr_flat_crouch_drop` units: `VR_FlatViewDrop` takes them off `r_refdef.vieworg` (`Quake/view.c`), and
`placeFlat` (`Quake/vr/vr_hands.cpp`) puts the head it poses, and `headHeight` with it, down the same, so the drawn body
follows the view. The pose's head goes over the move wire as any other head does, and the game's own crouching does the
rest: `hull::updateCrouch` (`Quake/vr/vr_hull.cpp`) chooses a crouched box for the eyes' new height (36 at the default 18,
out of `vr_crouch_height` and `vr_crouch_step`), the CROUCHED bit (23 of `vrBits0`) arrives as it does for a headset player
who crouches, and `crouchSpeedMax` slows him by the headset's rule and tunables (`vr_crouch_speed`,
`vr_crouch_speed_scale`: running, 240 of 320 crouched, as a headset player's full stick). Only how crouched he is comes from
the key, not his eyes: a flat-screen player's eyes stand at Quake's viewheight, under the tallest crouched box's top, so
read as the headset's are they slowed him standing too (260 of 320, crouched 240: "crouch speed seems the same as standing
speed"). `updateCrouch` keeps per client whether he is flat-screen and his key's word (`crouchFlat`, `crouchFlatHeld`), and
the slowing's share eases to all or none of it over the headset's 0.25 s. `Misc/quakevr/flatmove_test.sh`, crouch. What the server asks is the move's own word, per client
(`protocol::moveFlatCrouchBit`, bit 14 of `vrBits0`, set while the key is held: `flatplay::crouchHeld`), never the host's keys, and it
needs no protocol step: nothing else ever set that bit of the wire, a client that does not set it reads as not crouching by
it, and a demo records the server's messages, not moves. Nothing is added to the move wire, and nothing new
collides: a crouch is not a jump. `.vr_stand` â€” how upright the game thinks he is, read by `Quake/game/vr_kdtrig.cpp` â€” is worked out
from the same numbers in `Quake/vr/vr_server.cpp`: 1 while he stands, less as he comes down (a headset player's value is
computed as it was). Outside the mode nothing moves: `crouchDrop()` answers 0 and `VR_FlatViewDrop` returns at once.

**Standing up under a low ceiling.** Letting go of the crouch is the headset's standing up: the server tries the standing
box where he is, else the tallest crouched box that fits, else keeps his (`updateCrouch`), and the view rises only as far as
that box: `pollKeysFlat` keeps the eased crouch no lower than leaves his eyes `flatEyeHeadroom` (8) under the box's top
(`hull::localEyeCap`, the local server's box for its own player, as the lean's `playerBoxFits` asks it). In the 40-high
tunnel he stays down (the 36 box, eyes at 28); in a 48-high gap he comes up to the 44 box, eyes at 36; walked out, the box
stands and the view rises. Before, the eased crouch came back up whatever the box, and the view went into the ceiling
(his note: "flatscreen crouch allows the player to uncrouch even when there is geometry above"). The key, not the eased
crouch, is the move's bit now: with the view held down by a kept box, an eased bit would have held the box down for ever.
While his box is kept crouched he is slowed as crouched. `Misc/quakevr/flatmove_test.sh`, rise.

**The crouch's ease.** The whole crouch -- the drawn view, his head and box, the body, the arms and the weapon -- reads one
share, `keyState.ratio`: an even progress over `vr_flat_crouch_time` (0.25 s) each way, through smoothstep
(`vr_flat_crouch_smooth` 1: starts and ends gently, at most 1.5 times the even speed; 0 even). The headroom cap above holds
only a box the world keeps him in after he lets go: while the key is held the box is the lowest one over his own lowered
eyes, so its cap (its top less 8) always stood under them, and capping by it pulled the view down a box at a time (7 units
in a frame, twice: the crouch "instant" in his note). `hull::localEyeCap` answers -1 while the server reads the key held
(`crouchFlatHeld`). The held weapon's pose has crouched values blended in by the same share, as Gun Out Crouched does:
**Gun Down Crouched** (`vr_flat_gun_down_crouch`, 0) and **Gun Forward Crouched** (`vr_flat_gun_ahead_crouch`, 16.5).
`vr_flat_crouch_trace N` (Debug > Tests > Flat Crouch Trace) prints the drawn eye's and the main hand's height for N frames
and the biggest step each took against what the ease allows; `flatcrouch_test`. It also traces the drawn main gun in the
view (`flatcrouchdrawn:`), and on its sights throughout judges it (`flatcrouchsight:`, at most 0.15 units and 1 degree a
frame; `flatadscrouch_test.sh`). Flatscreen, a gun on its sights and its hand are not pushed by the body's own collision
(adscrouch: the crouched torso blocked the sighted hand and jolted the gun across the view). Off the sights (hipfire,
and the zoom-only guns aimed) the gun follows the eye's crouch ease: through the crouch key's ease the shoulders and
the torso the hands are posed against are the standing and the fully crouched body's, each off its own eye, blended by
the share (the body's own crouch folds its trunk forward once the pelvis reaches the squat floor, near the crouch's
end, which carried the gun 3 units forward and up in five frames), and the rest pose's crouched offsets move with the
share at once, not eased again (hipcrouch). The trace judges such a run as `hipfire` (at most 0.25 units a frame, and
0.1 in total while the share stands still).

**The keys the mode reads, and an old config's binds.** The mode reads its keys itself (above), so a bind on the
same key ran as well: an old config's `bind e +moveup` swam up as E leant, `bind 3 "impulse 3"` picked the third
weapon as 3 swapped the hands. While the mode runs, `Key_Event` (`Quake/keys.c`) skips the bind of a key the mode
reads (`VR_FlatKeyOwned`, `vr_flatmove.cpp`: the leans, swap, grab, prone, bullet time, drop, quick grenade, F and V), so an old
config works as it is and nothing in it needs changing; outside the mode, and in a headset, the binds run as ever.
(Its switch, `vr_flat_keys_own`, retired 2026-11-11: the flat keys are not yet bindable from the menu, BACKLOG.md.)
`bind e +moveup` is gone from the default binds (`Quake/default_cfg.h`, `quakevr/default.cfg`): jump swims up.

**Sliding.** Crouching (Left Ctrl) while running faster than `vr_flat_slide_min` (220 u/s; a walk is 200, the run
320) along the floor starts a slide, Apex Legends' way: the speed boosted by `vr_flat_slide_boost` (60), then no walk
and no ground friction but the slide's own, `vr_flat_slide_friction` (260 u/s a second: from the run about a second
and 230 units); down a slope it gains `vr_flat_slide_slope` (900) times the slope's sine (over the friction from about
17 degrees: faster), up to `vr_flat_slide_max` (560); up a slope it loses the same and stops. Under `vr_flat_slide_end`
(130) it ends in the crouch it is; letting go of the crouch ends it standing; a jump in it keeps the speed (Quake's
air move), and a ledge it runs off goes on sliding when he lands. The move keys turn it `vr_flat_slide_steer` (40)
degrees a second. After one, `vr_flat_slide_cooldown` (0.5 s) before the next. The server runs it
(`VR_SlideMove`, from `SV_AirMove`, `Quake/sv_user.c`; the shared slide, `Quake/vr/vr_slide.cpp`, a headset's too with
`vr_slide`: archive/ROUND25.md "Sliding in VR"), from the move's crouch bit (`hull::flatCrouchHeld`); his
box is the crouched one the key gives. On the ground means Quake's flag or the floor within 4 units and not going up:
fast over the floor the flag is off every other move. The client reads the local server's slide: his eyes go
`vr_flat_slide_drop` (6) further down than the crouch (`flatplay::crouchDrop`), and the body's pitch
(`vr_avatar_pitch.cpp`) leans the trunk back `vr_flat_slide_body_angle` (45) about a neck `vr_flat_slide_neck_back` (10)
behind the eye, straight like lying down's, the chest's share of the look off, the legs out in front along the floor
(`vr_avatar_legs.cpp`, `BodyPitch::sliding`), eased over `vr_flat_slide_body_time` (0.2 s): looking down he sees his
legs past his chest. The legs reach `vr_flat_slide_leg_reach` (0.993) of their length to the floor (nearly straight);
the two-handed stance's torso turn goes in `vr_flat_slide_turn_time` (0.12 s); with `vr_flat_slide_legs` (1) the hips
and legs point the slide's way and the chest turns back to the view, at most `vr_flat_slide_legs_twist` (70) degrees,
except sliding away from the view: past `vr_flat_slide_back_start` (90) degrees off it the legs come back towards the
view, all of the way by `vr_flat_slide_back_full` (120), so a slide straight or diagonally back keeps the legs out in
front (on the back, as a forward slide) instead of swinging the hips from one side to the other;
`vr_flat_slide_bob` (0) of the walk's bob stays (the view's, the hands', the body's ride). The arms and the guns tilt
with that leant-back chest (`flatplay::poseHands`' `SlideRig`): posed as he crouches, then moved as one rigid body about
the middle of the shoulders. They take the shoulders' tilt across the view (`vr_flat_slide_arms_turn`, 1: with the view
turned off the slide's way the trunk's lean back is a tilt sideways, one shoulder down), and only a share of the chest's
lean back (`vr_flat_slide_arms_lean`, 0.1) and of the shoulders' move (`vr_flat_slide_arms_move`, 0.4): more of either
brings the guns up to the face. With a weapon in each hand both then move together, as far as keeps the higher one on
its own side of the view (`slidePairMove`, `vr_flat_slide_two_up`, `_two_in`, `_two_near`), their tilt the shoulders'. Anything else (one gun, a melee weapon, a torch,
empty hands) stays near its place in a slide straight ahead (`slideOneGun`,
`vr_flat_slide_one_up`, `_down`, `_in`, `_out`, `_near`: units in the view) and rolls with the shoulders: the whole tilt
took a two-handed gun before the middle of the view one way and off the screen the other, and a fist onto the crosshair.
A hanging hand hangs down from its shoulder, not along the tilted chest. The guns aim at the crosshair's point again
from there and roll `vr_flat_slide_gun_tilt` of the shoulders' tilt. `vr_flatslidehands_test` (in `flatslide_test.sh`)
checks two guns' tilt against the shoulders', each gun's and an empty hand's place on the screen, a free hand on its
grip and the shot; how far each gun is from the run's place on the chest is listed, not judged (the chest leans away
under a view that stays: both can't hold). Its sound
(`vr_slidesound.cpp`, `Misc/quakevr/make_slide_sounds.py`): a scuff as it starts, a scrape following the speed that
fades as it slows and stops when it ends, `vr_flat_slide_sound` (0.6) loud. The pose is a little untidy on purpose:
both feet roll `vr_flat_slide_foot_roll` (20) degrees to the right about the slide's way, and one leg
(`vr_flat_slide_knee_leg`: 0 the left) has its foot drawn in `vr_flat_slide_knee_bend` (0.25) of its length, the knee
bent up.

A slide costs stamina from the parry stamina's pool (the visor's STAM): `vr_flat_slide_stamina` (15) in
`vr_flat_slide_stamina_parts` (3) equal parts, the first as it starts, the rest `vr_flat_slide_stamina_step` (0.2 s)
apart (`paySlideStamina`, through QC's `VR_Stamina_Effort`); a slide cut short by a bump or a jump pays only the parts
already due. With less than one part left a crouch at speed is a plain crouch (no weaker slide: the tired run is
slower already). Only while the pool is used (`VR_Stamina_On`). Sliding into a monster at `vr_flat_slide_charge_speed`
(250 u/s) or faster is a shoulder charge without its pose (`vr_flat_slide_charge` 1; QC `VR_KdTrig_SlideCharge`, the
engine telling it the slide by `.vr_sliding`): the same hit (`VR_KdTrig_ChargeHit`: his bounce, its knock by weight and
the Shoulder Charges' chance, its cry), the strike its speed over that least, `vr_flat_slide_charge_stamina` (0) on top
of the slide's. A prop slid into (`VR_PlayerBumps`, `shoveBumped`) is pushed on at `vr_flat_slide_prop_push` (1) of his
speed shared by his and its masses, turned `vr_flat_slide_prop_side` (20) degrees to the side its middle is off his
line. Lying down, the jump key stands him up (`vr_flat_prone_jump_stands` 1; `flatplay::jumpBit`, hooked in `CL_SendMove` by `VR_MoveJump`): the prone key's get-up (a low ceiling keeps him lying, as the key does) and no jump, the press swallowed until the key is let go (a held jump never jumps on after it; a fresh press does). The prone key does nothing mid-slide (`toggleProne`), and the server never lays a sliding body down
(`hull::updateCrouch`, `flatmove::slideOnServer`). All of it is in Debug > Tunables > Flatscreen > Slide; `vr_flat_slide 0` (Desktop Screen Play > Slide) turns it off. Tests: `bash
Misc/quakevr/flatslide_test.sh <agent>` (`vr_flatslide_selftest`, `vr_flatslide_test`, `vr_flatslide_hit_test 0|1`), `body_lie_test` (`vr_body_lie_test`: the slid and lying body).

**Leaning.** Q and E (Prey's, Rainbow Six Siege's) lean the view, the weapon and the body sideways round a corner:
the eye moves `vr_flat_lean_dist` (16) units out and, swinging round a point `vr_flat_lean_pivot` (30) under it, a
little down (4.6 at the defaults), the view rolls `vr_flat_lean_angle` (15) degrees, over `vr_flat_lean_time`
(0.18 s) each way. It is the pose's head that moves (`vr_hands.cpp` placeFlat, from `flatmove::leanShift`), with the
body's lean toward it (`hands::State::lean`: the trunk tilts from the hips as a headset player's does), and the drawn
view by the same (`VR_FlatViewLean`, `Quake/view.c`): the hands, the crosshair's ray, the ironsight and the wall's
tilt (`vr_flatsight.cpp`) all stand on that head, so the gun leans out with the eye and a wall's tilt is measured
from the leant pose (shooting round a corner the unleant gun would be raised at). The arms and the guns lean as one
rigid body with the eye (`flatplay::poseHands`' `leanRig`; his words 2026-11-09): posed as he stands upright, then moved
by the rigid move that takes the upright eye to the leant one, turned about the level forward by the upper body's tilt
-- at `vr_flat_lean_arms_pivot` 0 (default) the view's own roll, so the guns keep their place on the screen while the
room tilts; a pivot that many units under the eye instead turns them by the eye's sideways move's angle there (30, the
eye's own swing: 32 degrees, the guns 17 degrees round on the screen) -- `vr_flat_lean_arms` (1) of it (0: carried with
the eye, unturned). Each gun then aims again from where its hand is (the crosshair's point) and rolls
`vr_flat_lean_gun_roll` (1) of the view's roll, so it tilts with the screen and the ironsight's sights stay on the
crosshair (`vr_flat_sight_check` within 0.001 units leant either way and crouched); the drawn hands add no roll of their
own (drawnOffset). `vr_flatleanpose_test` checks it (below). Three lines sideways from
the eye, under it and from where the weapon is ahead stop the lean `vr_flat_lean_margin` (6) short of a wall: the eye
never goes in, at once, and comes back out at the lean's speed. Only the way the lean goes is measured, so leaning away
from a wall or along it goes all the way; the weapon's line starts only as far ahead as is open (facing a wall he
stood against it started inside it and the lean got nothing: the view rolled, the eye stayed). `vr_flatleanpose_test
[main:off ...]` (`flatslide_test.sh`, vrtesthall; default a shotgun alone, two shotguns, two nail pistols, two grunt's
guns): upright, full left and full right, each gun's pose and drawn hand within 1 unit of the upright one moved
rigidly as above, firing, its shot within 0.05 degrees of the crosshair's point; then 17 units off the nearer side wall,
leant into it and away, no gun stopped that fires upright there. Standing, crouched and
lying down; crouched it is smaller, `vr_flat_lean_crouch_dist` (12) and `vr_flat_lean_crouch_angle` (14 degrees, by how
far down the crouch is; upright exactly the standing ones), and every crouched body's trunk tilts sideways at most
`vr_body_crouch_lean_most` (30 degrees in a full crouch, the hips taking the rest: `solveTorso`; crouchlean,
`vr_flatcrouchlean_test`); lying down it is smaller, `vr_flat_lean_prone_dist` (3) and `vr_flat_lean_prone_angle` (8 degrees, by
how far down he is), and the lying trunk rolls in place with the view (`flatmove::proneLeanRoll`, applied by
`bodyLeanRollTurn` in `vr_avatar_pitch.cpp`, after the lying pose's own turn). Not sliding, swimming or dead (it
straightens). Walking leant is `vr_flat_lean_speed` (0.6) of the speed (`VR_FlatMoveScale`,
`Quake/cl_input.c`). The server meets shots and missiles with the leant upper body: two boxes, the head and the
chest half way to the hips, out of his box (`VR_LeanHitBoxes`; `SV_ClipToLeanBoxes`, `Quake/world.c`, after the
entities: a shot's, a missile's or a point's trace, never a body's move), so a grunt can shoot the head round the
corner; his box against the world is unchanged, and his own shots pass them. `vr_flat_lean_hit 0`: his box only.
`vr_flat_lean 0` (Desktop Screen Play > Lean) turns it off, `vr_flat_lean_toggle 1` makes the keys toggles; the rest
is in Debug > Tunables > Flatscreen > Lean. Test: `bash Misc/quakevr/flatslide_test.sh <agent>` (`vr_flatlean_test`).

**The mouse while rolled.** Leant, the mouse moves the view along the tilted screen: straight up on the mouse is
straight up on the screen, across is across it (`vr_flat_lean_mouse` 1, Desktop Screen Play > Mouse Follows Lean; 0 is
Quake's yaw and pitch as if level, which leant slid the view at the lean's slant). `VR_FlatLookTurn`
(`vr_flatmove.cpp`, called from `IN_MouseMove`, the stick's look and the gyro in `Quake/in_sdl.c`; not the flick stick,
which sets the yaw outright) takes the move Quake gives level -- across, the yaw times the pitch's cosine, up and down
the pitch -- turns it by the roll last drawn (`VR_FlatViewLean` keeps V_CalcRefdef's angles: the lean's roll,
`cl_rollangle`'s strafe roll and a hit's kick all count, the screen is as tilted by each and the turn only changes the
mouse's way, never adds motion) and back into yaw and pitch. Near straight up or down the yaw a tilted screen's up asks
for grows as 1 / cos(pitch); past about 75 degrees it is held at 4 times. Not rolled (roll exactly 0), dead, the chase
or fly camera: Quake's own code path, to the bit. Test: `vr_flatleanmouse_test` (in `flatslide_test.sh`): leant right and
left at pitch 0, 40 and -30 a pure up, down or across move moves the middle of the screen along the rolled axis (within
0.5 degrees; 0.0 up and down, 0.2-0.3 across from the yaw's own swing); upright and switched off, the other angle
untouched to the bit (off, 15 degrees off the screen's up, the old slant).

**Lying down's gun.** The held weapon's pose lying down has its own numbers, taking over by how far down he is:
`vr_flat_gun_ahead_prone` / `_down_prone` / `_out_prone` at a level look, each going to its `_prone_down` /
`_prone_up` looking straight down or up along Gun Out's smooth curve (defaults: the standing ones, so nothing moved).
The crouch pressed lying down gets him up into the crouch, the one easing out as the other eases in, the gun from the
prone pose to the crouch one (it used to stay lying down with the crouch's gun pose). Lying down and looking down, the
floor is a wall to the gun (`vr_flat_prone_floor` 1): the wall's tilt lays it flush on it (`vr_flat_prone_floor_margin`
1 off it; all of the tilt, sighted too), the room takes it back out, and the tilt's blocks hold: no shot
(`flatsight::wallBlocksFire`) and the ironsight waits (`vr_flat_wall_block_ads`) until he looks up off the floor.
Standing the gun's end in the floor stays hidden there, as before. Test: `vr_flatprone_test` (the same script).
Dual wielding lying down, no stance lifts the guns as it lifts one gun onto the eye, and at Gun Down Prone they hung a
hand's width over the floor: their grips met it at a level look, the floor's tilt turned them up 65 to 85 degrees (a
tilt round the hand cannot lift what is under it) and stopped both triggers. Each hand has its own nudge on top of the
prone pose, by how far down he is (Debug > Tunables > Flatscreen > Held Weapon, "Dual Prone ..."):
`vr_flat_dual_prone_main_fwd` / `_out` / `_up` (units: forward, out at its side, up) and `_pitch` / `_yaw` / `_roll`
(degrees: the muzzle up, the muzzle out, the top canted out; the drawn gun only, the shots keep the crosshair), the same
`vr_flat_dual_prone_off_*` for the off hand. Defaults: up 8 and back 2, the rest 0. Test: `vr_flatpronedual_test
[main:off ...]` (weapon ids; none: the common pairs) lies down where he stands and sweeps the look from 60 up to 75 down
for each pair, printing per look and hand whether it fires, its depth in the floor or a wall and its deepest point off
the hand; it passes when every gun fires from 45 up to 15 down (one gun lying down stops from 30 down). In
`flatslide_test.sh`, on the flat and on vrslopes' 10-degree slope.

**Swimming.** A flat-screen player swims as in Quake: the move keys at Quake's water speed (0.7 of the run) where he looks,
looking up and forward rises and down sinks, jump held rises (`PlayerJump`, QC `client.qc`), and swimming against a low edge
with room over it lifts him out (Quake's jump out of the water, `WaterJumpTry`). The headset's swimming is the hands': its
stick slowed to `vr_swim_stick_speed` (0.25), the strokes, the glide, and a way out by gripping the edge (`vr_water_jump`
0). `swimmer()` (`Quake/vr/vr_physics_water.cpp`) answers no swimmer for a flat-screen player (`.vr_flatscreen`), so
`VR_WaterStickScale` leaves his keys whole (wading too) and `VR_AfterWaterMove` adds no strokes and no glide, and
`CheckWaterJump` (QC `client.qc`) takes Quake's water jump for him whatever `vr_water_jump` says (he has no hands to climb
out with). Before, looking 60 degrees up he rose 23 units in half a second (78 now), and a pool's edge never let him out.
`Misc/quakevr/flatmove_test.sh` (swim: e1m4's deep water; ledge: the start map's pool), measured by `vr_flatmove_test`
(Debug > Tests > Flat Move: Speed, Flat Ledges; 8 and 9 find deep water and water-jump ledges near him).

**Swimming strokes** (`Quake/vr/vr_flatswim.cpp`; his words 2026-11-23). While he swims (the water at his waist off the
bottom, or over his head; `vr_flat_swim` 1) the hands stroke by the way he moves: forward the breaststroke (out wide and back,
palms back, in under the chin and forward), back pushing the water ahead (palms forward), sideways sweeping it away from
where he goes, up (jump) pressing it down, down pulling it up, and still treading water. The way is his velocity in the
view's frame (its forward along the look, its up the world's: a dive is the breaststroke, jump the press down); his speed
against `vr_flat_swim_full_speed` (200) sets the stroke's rate (`vr_flat_swim_tread_rate` 0.5 .. `vr_flat_swim_rate` 0.9 a
second) and size (`vr_flat_swim_size`, `vr_flat_swim_tread_size`), and the mix changes over `vr_flat_swim_turn_time`. The
strokes sit `vr_flat_swim_fwd` / `vr_flat_swim_up` of the arm's reach ahead and up, and tip with `vr_flat_swim_pitch` of the
look's pitch, so they are seen. A free hand takes the stroke (over `vr_flat_swim_enter_time`); a hand holding a weapon or a
prop only follows its motion by `vr_flat_swim_gun_share` (0.3), its aim kept (the ironsight's pose aims it after). Any
two-handed grip or stance lets go so the free hand can swim (`vr_flat_swim_one_hand`: twohand's `flatLetsGo`, flatsight's
`gripWanted` and stance, flatplay's two-handed melee stance) and comes back on leaving the water. A shot (the trigger held,
then `vr_flat_swim_fire_hold`), a punch, a swing, the shove, the parry, the reload, the force grab, the quick grenade, the
swap and the ironsight take the hand over: its stroke eases out over `vr_flat_swim_takeover_time` and back over
`vr_flat_swim_return_time`. Debug > Tunables > Flatscreen > Swimming; Debug > Reports: Flatscreen Swim Report / Probe.
The headset's swimming reads tracked strokes and makes none, so no pose is shared with it; the strokes are flatplay's pose
framework (`poseHands`, the shoulders, the arm's reach, the hands' angles and their blend). `Misc/quakevr/flatswim_test.sh`
(vrtesthall's pool: each direction's path and palm, the nail gun's grip in and out of the water, the shot's take-over);
`flatswim_shots.sh` for screenshots. A free swimming hand is drawn open, fingers together and the palm a little cupped
(`vr_flat_swim_cup` 0.15: the curl of every finger and the thumb, its share of the stroke; `vr_view.cpp`'s finger curls,
`flatswim::openShare`). Each stroke sounds as its power starts (the cycle at 0.04; `vr_flat_swim_sound` 0.5, louder with
speed, a slow stroke or treading at 0.6 of it): under water the headset's soft or brisk whoosh (`vr/swim_soft*`,
`swim_hard*`), at the surface its own (`vr/swim_top*`), a brisk stroke's recording (`vr/stroke*`) over it, heard in the head (client-side, `audio::playLocal`). Through the power the hands shed bubbles under water
(`particles::swimBubbles`: small additive drops rising, carried mostly with the swimmer; 16 a second a hand at full speed
times `vr_flat_swim_bubbles` 1 and the hand's stroke share; a gun hand by its gun share). The report's "water:" line counts both.

**Ladders** (**Ladders**, `vr_flat_ladder`, 1; his request 2026-11-16). A ladder made of individual ledges (the tutorial's
rungs, any stack of graspable ledges) climbs as a headset's hands climb it, on the same code (`vr_climb.cpp` `flatLadder`,
`flatLadderFrame`, `flatLadderMount`): walking forward into one (in the air, back too) finds the ledges facing him in a
column from 8 units inside his box's front to `vr_flat_ladder_reach` (16) ahead of it (`findRungs`: the grip's `findHold`
and its checks), and a ladder is two of them one over the other (at most 40 apart in height, 10 along the look) in an arm's
reach: a plain wall, a single ledge or a stair's steps (each one further on) are none. The hands take the two highest
(`holdLedge`, each at its side of the rung as the flat mantle's hands), and the body hangs from them as a headset's does
(`Phase::Hanging`: stamina, a moving brush model carrying it, the QC's climbing bits, the drawn hands and the climbing
feet; a hand holding a weapon keeps it and is not drawn on its rung). Only the move differs: forward climbs at
`vr_flat_ladder_speed` (100 u/s), back or forward looking down past `vr_flat_ladder_look_down` (35 deg) climbs down; the
lower hand goes over the other once under the shoulders (down: the higher under the other's), each a grip's slap. The
feet go no higher than the top hold, and at the top the headset's mantle takes him over (`findMantle`, `startMantle`, at
`vr_climb_mantle_height` over the top, the flat mantle's hands on the lip). Down at the ground he stands; at the bottom of
rungs over a drop he lets go. Jump (a new press) pushes off at `vr_flat_ladder_push` (120 u/s out, half that up). Backing
off a ladder's top (on it, facing away from the drop, back held at its lip) lowers him onto it: the mantle's way backwards
(over the lip, then down, 0.3 s, no grunt) to hang where the rung under the top is in reach. Tunables: Debug > Tunables
(Ladder Climb Speed, Look Down, Push Off, Reach). A mod's ladder (a `trigger_ladder` volume) gives its drawn rungs (a
non-solid model's bars over it, `drawnRung`, the same rungs a headset's hands take), else its own 16 apart; drawn bars may
stand farther apart than the window over the feet (kellbase1's 24 and 32), so once the window sees one, drawn rungs up to
40 under it count too (`findRungs`' `drawnBelow`: getting on, going down, lowered off the top), the lower hand then under
Lowest Ledge. A drawn bar is held on its near side (2 units in from its face, as a ledge behind its lip; a headset's hands
too), the body is eased out of the drawn bars (its box's front 1 unit off their face, 160 u/s, as far as there is room:
kellbase1's catwalk ladder has a clip in front of it, its pillar ladder a func_train's path) and to the middle of the
ladder's width (64 u/s); getting on stops the run's sideways speed (`ladderKeep`, hubladder). Test: `Misc/quakevr/flatladder_test.sh` (`vr_flatladder_test`, Debug >
Tests > Flat Ladder; scene `flat_ladder`).

**The crouch keys and their binds (flatkeys2, 2026-11-25).** The crouch is a flat key like the others:
`vr_flat_key_crouch` "c CTRL" (C and Left Ctrl, his words: "Crouch/slide should be bound to both C and left ctrl").
Like every flat key's, their binds do not run while flat play runs (`VR_FlatKeyOwned`, `Quake/keys.c`), so Left Ctrl
(`bind CTRL +attack`, `Quake/default_cfg.h`) crouches and fires nothing and C (`bind c +movedown`) does not swim down
by its bind; the binds themselves are never touched (the mode used to rebind Ctrl to `+flatcrouch` and hand it back
before each config write: gone). `vr_flat_crouch_fire 1` lets the crouch keys' binds run too (Ctrl fires as it
crouches). In water the crouch keys swim down (`vr_flat_crouch_swim`, default 1; `CL_BaseMove`), as C's `+movedown`
did. `+flatcrouch` / `-flatcrouch` still hold the crouch from the console.

**The flashlight is worn on the head, and `F` switches it.** `vr_flashlight`'s "Always on Head" behaviour (`vr_flashlight 2`)
is what the mode stands in for: `enabled()` and `headMode()` in `Quake/vr/vr_flashlight.cpp` answer as they do for it. There
is no belt to reach for on the screen: the torch is worn at the temple and lit at a fresh start (`reset`). `F` sends the
engine's own `vr_flashlight_toggle`, and in the mode the state the engine saves each frame is left as it is when a game is
restored (`restoreState`): a torch put out with `F` stays out, over a level change. A headset game is as it was â€” its
restored state still forces the head-worn torch lit.

**The visor HUD (the default).** With `vr_flat_visor 1` (Movement > Locomotion, Desktop Screen Play > Visor HUD) the
HUD is a helmet's visor instead of the status bar: the wrist gadget's screens in seven small panels, each in a mount
running off the screen's edges (health and armour top left; bullet time, stamina and every ammo carried top right; each
hand's ammo at its own bottom corner; the console's notify lines at the top's middle; keys (silver, gold), the sigils
(a 2 x 2 grid) and AD's custom keys on the left edge; powerups, AD's artifacts and debuffs on the right, a row each with
its seconds in big digits beside the icon; the side panels fill their faces from the screen's edges, sized by
vr_flat_visor_side_scale; archive/ROUND24.md, "Visor side panels"), bowed by the visor's lens (vr_flat_visor_warp), a faint rim on the glass, a lag and bob of a fraction of a
degree, a glitch and a shake at a hit, fog under water, a red pulse at low health, a power-on sweep at a spawn, frosted
glass behind the mounts (vr_flat_visor_glass_*) and its colours kept in bullet time; its settings on their own page,
Desktop Screen Play > Visor HUD Look
(`Quake/vr/vr_visor.cpp`, `vr_gadget_visor.inc`; archive/ROUND24.md, "Flat-screen visor HUD"). `vr_flat_visor 0` puts the status
bar below back (the TAB scores show with either). Test: `bash Misc/quakevr/visor_test.sh <agent>`.

**The status bar (hudstyle 1).** With the modern status bar's centred ammo (`hudstyle 1`) and `vr_flat_hud 1` (the
default; Movement > Locomotion, Desktop Screen Play > Desktop Status Bar) the mode draws its own layout
(`Sbar_DrawFlatHud`, `Quake/sbar.c`; the numbers from `Quake/vr/vr_flathud.cpp`): the portrait and the health in the
middle, over the ammo bar (the armour to their left); bullet time's meter over them (cyan ready, dim blue filling, yellow
running, grey cooling down; drawn while `vr_bullettime_enabled`); and each hand's ammo at its own bottom corner, the left
hand's at the left edge and the right hand's at the right, with its ammo's picture. A hand's counter is QC's own for
that hand (`updateAmmoCounter`: the reserve of its gun's ammo, or the clip of a gun whose clip is its only ammo: the
grunt's shotgun, the enforcer's rifle, AD's guns, the flare gun, the chainsaw's fuel); an empty hand and a weapon with no
ammo (an axe, a sword, the grapple) show none. `vr_flathud_report` prints both counters, the pools, the bar and the
canvas. **The wrong count:** the plain status bar's ammo number (`STAT_AMMO`) read the VR progs' main-hand ammo *type*
(1 with shells, 2 with nails) -- `SV_WriteClientdataToMessage` wrote `.currentammo`, which the VR progs keep as `AID_*` --
and now reads the main hand's counter (`VR_AmmoStat`, `Quake/vr/vr_server.cpp`), whatever the HUD style. Test:
`bash Misc/quakevr/flathud_test.sh <agent>` (counts for the shotgun, the revolver, the grunt's shotgun and dual wielding;
the layout's pieces found in screenshots by `flathud_check.py`).

**Water and weapons reflect the room, as in a headset** (`vr_water_reflections`, `vr_weapon_reflections`; Quake/vr/vr_envmap.cpp).
`VR_FlatRenderView` brings the same cube maps up to date before the view: the water's round the water nearest the camera, the
weapons' round the hands. In splitscreen every player has their own; the players' cubes are drawn in turn, one player a frame, so
no frame draws more of them than one player's does, and with four tiles a tile's reflections catch up with a move in 12 (water) to
24 frames (weapons), not in 3 to 6.

**The body presses the buttons it walks into.** `Quake/vr/vr_physics.cpp` lets a flatscreen player's body do the hand
touch it does for an untracked player, whatever `vr_body_interactions` says.

**Co-op: the mode is each player's own.** A client in the mode says so in its move (bit 15 of the VR block's
`vrBits0`, `protocol::moveFlatplayBit`); the server takes it out of the QC's bits and sets that player's
`.vr_flatscreen` (`Quake/vr/vr_server.cpp`). Every game-side gate asks for the player it is about (`VR_FlatPlay(player)`
in `Quake/game/vr_util.cpp`: reloading at the hips, `E`'s grab, `1` and `2`, the grip-less catch; the body's hand touch in
`vr_physics.cpp`). So a flatscreen host leaves the headset's reloading mode for the VR players who join it, and a flatscreen client on a
VR host gets `E`, `1` and `2` and the hip-holster reload. The punches need no gate of their own: they are a motion of the hand, and
`VR_Melee_Deal` / `VR_Melee_Strike` (`Quake/game/weapons.cpp`) deal the damage of whatever that hand holds, as they do for a hand
in VR. The engine's `vr_flatplay` cvar is the local client's mode only (its
hands, its flashlight, its keys).

## Seen from outside: the head at the eye, the cheek on the stock

His words (2026-11-21): "The ADS pose for some weapons looks silly". The flat pose is made for the eye: the gun is solved to
the eye while the drawn body hangs apart (the crouch's shoulder drop, the chest's share, the collapsed neck), and another
player's copy put its head at the head the flat player sends, which the neck's turn leaves up to 5.5 units off his view's
eye. Seen from outside -- another flat-screen player's copy (`vr_mpavatar.cpp`), and the local body while the third-person
camera stands away from the eyes or the orbit aid is on (`localSeenFromOutside`) -- `avatar::solveTorso` now:

- puts the drawn eyes at the eye at every look: the head turns with the look about the eye. The copy's eye is the head he
  sends carried as his own view carries it (`flatplay::seenEyeShift`: the neck's turn and the chest's share of the look,
  with this game's `vr_flat_eye_*` and `vr_flat_chest_*`; not the melee's lean, which it doesn't know). The local body's is
  the eye the crosshair's ray and the sights are solved from (`flatplay::crosshairRay`: seen from outside that is the head
  itself, the neck's turn not added -- adding it stood the drawn eyes 4.7 behind and under the eye at 40 up, the orbit
  view's "head 5.7 under the eye"); its own crouch and look offsets (`crouchNeck`, `headLean`: the eye view's) are left out;
- on the sights (`seenAds`: the gun's sight line within 14 degrees of the look, the eye within 3 units of the line, the
  rear sight up to 22 ahead; eased out by 25 degrees, 7 units, 30 ahead, so the ironsight's travel takes it there and
  back), keeps the head at the eye (which the ironsight stood behind the rear sight; not snapped onto the line, which a
  gun held up to 3 off the eye's line took the drawn eyes away from his), looking along the sights, tilted onto the stock
  by **Seen: Cheek Tilt** (`vr_flat_seen_cheek_roll`, 14 degrees) with its middle **Seen: Head Off The Sights**
  (`vr_flat_seen_cheek_side`, 1.2 units) away from the gun, and pitches the chest by **Seen: Chest With The Look**
  (`vr_flat_seen_chest`, 0.4) of the look;
- on the sights, holds the gun from below (**Seen: Elbows Under The Gun**, `vr_flat_seen_elbows`, 1: its share): each
  arm's elbow is solved off the sight line's down, the gun hand's out at its side (0.8 of it) and a little back, the other
  under the fore-end (0.25 out), in place of the arm's own pole (the chest's: looking down the tuck's back turned up past
  the head, the spread's wings stood level with the face) and with the wrist's ease kept off it, so no forearm crosses the
  face and no elbow rises past the head at any look, standing, crouched or sliding. The hands stay where he holds them
  (the support hand on the hotspot, as the stance's look puts it).

**Seen: Cheek On The Stock** (`vr_flat_seen_ads`, 1) at 0 turns all of it off: the body drawn as his eye view poses it,
as before (the before shots). Debug > Tunables. A headset player's body is never posed so; the first-person view, the
sights and the hands are untouched.

Not shared with the armed humanoids' arms (`vr_agarms.cpp`): theirs is a sampled solve over the monster model's own rig
(its rest joints, cone limits, body proxies, level of detail), the avatar's a two-bone solve with poles on the player
body's skeleton; what carries over is the rule (the elbows down, out and a little back: `elbowPref`), not the code.

Reports: `vr_mp_avatars`' `mp_body` lines carry `headeye=` (the drawn head's eyes) and `elbow0=` / `elbow1=`, a flat
client's `mp_adspose_own:` (the eye, the rear sight, the travel, the weapon, `stime=` the server's time of his last
message) and `mp_adspose_head:` (the drawn head's top and lowest point against the eye); `mp_body`'s `posedat=` is the
server's time of the avatar the copy was posed from (the interpolation's, behind the last message). `mp_test.py adspose`
measures every weapon with a sight line standing, crouched and sliding (a slow slide from the spot north: the rules it
sets), each looking level, 40 up and 40 down, with a screenshot from the other player's side and from in front, aimed at
the head. Each pose is taken once B is still and the copy is posed from an avatar he sent after that (`posedat` past his
`stime`): a copy merely unchanged over a few reports could still show the pose before, the interpolation's delay longer
than the reports. Sliding, the copy runs that delay behind along the way (8.5 units at the test's slow slide): its
eyes' height is judged. `MP_ADSPOSE_SEEN=0` takes the before shots, `MP_ADSPOSE_SLIDE=0` leaves the slides out.

## The ironsight, and the free hand's grip

`vr_flatsight.cpp` works on the pose `poseHands` just made, and only while the mode runs. With one hand holding and the
other empty, the empty hand is carried onto the held weapon's two-hand grip (`pinToGrip`) and `twohand::apply` runs over the
pose, so the hold is the game's own â€” its helping flag, its `helpKind`, its transition, the weight and recoil that follow
them â€” and not a look, and only for a grip the pose can bring a hand to. In the flat view the hotspot stands 12.5 and 12.8
units *ahead* of the hand holding the weapon for the rocket launcher and the proximity gun, whose grips `vr_twohand` then
takes (`helpKind 1`, the transition in full); it stands 5 units off that hand, 3 to 5 units to its *rear*, for the shotgun,
the super shotgun and the nail gun, where a second hand has nowhere to go and carrying one there would only fold the two
hands onto each other. A weapon whose model has no such hotspot, a grip a second hand cannot reach, and dual wielding keep
the pose above exactly as it is, and `vr_flatplay_status` prints the measure the choice rests on: "hotspot: 5.0 units from
the held hand (fwd -3.2, right 0.4, up -3.8 of it)". That is the hotspot *nearest the hanging hand* (`chooseGrip`, as for a tracked
hand), which on those guns is the rear Cup: each of them also has a Grip hotspot well ahead of the hand (shotgun fwd 11.6, super
shotgun 10.1, nail gun 9.2, super nail gun 6.6).

## The stance

A long gun (a sight line, its muzzle 9.5 units or more from the hand: `longGunMuzzle`) with a two-handed hotspot held with the other
hand free takes a stance (`stanceAndLook`, `vr_flat_stance` 1; Debug > Tunables > Flatscreen > Free Hands):

- **The torso turns**, the free hand's shoulder forward (`vr_flat_stance_turn`, 25 degrees of `s.bodyYaw`, eased over about 0.4 s).
  The view doesn't turn. With the main hand holding, that is a turn to his right: the gun then lies across his chest.
- **The gun's hand comes up towards the shoulder pocket** (`vr_flat_stance_back` 10, `_in` 2, `_up` 4, taken off Gun Forward, Gun Out
  and Gun Down; a level look's, a look up or down takes off `vr_flat_stance_fade` of it, 0.9, from 10 to 55 degrees). That is all that moves the gun, and it is the pose's: the shots are solved from wherever the muzzle stands, as ever.
  Not on a real grip: with that gun pulled in, the free hand's punch missed a knight 24 away (`flatplay_test.sh`; why is not known).
- **The free hand is drawn on the weapon's own hotspot**: place, turn, fingers and offsets all come from Weapon Offsets through the
  same code that draws a helping hand in a headset (`steadyOther`, `heldBy`: `2h_fxd_*`, `hsN_pitch/yaw/roll`, `hsN_v*`, the style,
  overlap and curls), so editing the hotspot moves the flat hand. Nothing in this mode decides a place or a turn for it. Which
  hotspot: `view::twoHandSpot`, a free hand having no place of its own to choose by: the grip furthest along the gun (a Cup with
  Two-Handed Aim counts as a grip), else a cup.
- **It is a look, no grip.** The game's hand stays in the hanging pose: `twohand::helping`, `transition`, the aim, weight, recoil and
  punches don't know of it, and `chooseGrip` still chooses from the hanging hand. What draws a hand reads `twohand::drawnTransition`
  and `drawnHelping` (`flatsight::lookShare` on top of the real ones). A gun whose nearest grip the arm can take for real (the
  grenade launcher, proximity gun, rocket launcher, lightning gun, laser cannon, Enforcer's rifle) keeps its real grip as before,
  with the stance on top.
- **An arm that can't reach eases back to hanging** with no gun moved (`lookFar`: past 0.92 of `armReach` from the shoulder the body
  poses, `avatar::skeleton`; hand back on under 0.89). A punch or E takes the hand off as fast as a grip's (`gripEase`). With the gun
  gone it eases off its last place (`lookLast`).
- **Looking up, its elbow goes under the gun** (`flatsight::elbowPole`, read by `avatar::solveArm`): the arm's own pole (down by the
  chest, tucked back) bent the elbow up in front of the eye with the gun on the sight line and the chest pitched back (crouched and
  sighted at -85 the eye was 0.63 from the arm). The pole turns to the view's down, out at the arm's side by `vr_flat_up_elbow_out`
  (0.5) per down, by `vr_flat_up_elbow` (1) of it, smoothly from 15 degrees up to 60; the wrist's ease swings it back by only the
  rest. The hand stays on the gun and the gun where it was; the eye is 3.8 or more from either arm at any look (`eye_arm`).

Why the earlier barrel rest looked wrong (`vr_flat_rest`, retired with its numbers; old lines are dropped by `VR_RetiredCvar`): it made
up its own point on the barrel (a share of the way to the muzzle) and its own turn (palm to the gun's up), and never read the
hotspot's data, so its hand angle could not have been VR's; and it pulled the gun in 7 to 9.6 units so the arm could reach.

Arm used, off shoulder to hotspot, as a share of `armReach` (21.9; 0.92 is the most it keeps), read from `vr_flatplay_status` by
`flatstance_test`: on the shotgun, 1.31 with the torso turned and the gun's hand at Gun Forward, Out and Down, and
0.83 in the stance (super shotgun 0.77, nail gun 0.76, super nail gun 0.70, grunt gun 0.69). In the ironsight at the default eye
relief 14 those guns are out of reach (shotgun 1.27, super shotgun 1.15, nail gun 1.30, super nail gun 1.21, grunt gun 1.32), so the
hand hangs while sighted; the solve is exact as ever, and the relief is not given up for a look. A weapon whose data has no grip or
cup hotspot at all has no stance, and its hand hangs: the toolgun and the glowing hammer's model.

`vr_flatplay_status` prints four `stance` lines: its state, the arm's share, the hotspot in the held hand's frame, and the drawn hand
there with how far off the hotspot it stands.

The right mouse button with one weapon held and the other hand empty (held, or a click with `vr_flat_aim_mode 1`; the wheel's button no longer does:
his words 2026-11-05, "no need for dedicated ADS button"), or `vr_flat_aim` from the console, turns the ironsight on: the held weapon is brought
onto its sight line (see The ironsight's solve, below), and the field of view narrows by `vr_flat_aim_fov`: `gl_screen.c` asks
`VR_FlatAdsFov` where it chooses `r_refdef.basefov`, and the mouse look's own measure comes from the same `basefov` (`in_sdl.c`'s
`IN_FovScale`), so the look and the crosshair keep their feel. It refuses while dual wielding, while the other hand holds anything (a
prop, an item, a blade it holds stuck in a body: `flatplay::holdsThing`, from the console too), and on a weapon with no sight
line (the melee weapons; the fallback is no ironsight at all, the hipfire pose stays and the view does not narrow).
`vr_flatplay_status` prints both hands and the ironsight, and `vr_flatplay_debug 2` adds a `flatsight:` line each frame
with where the muzzle stands off the crosshair before and after the move, the eye relief and how far a wall has it back.

The narrowing is no step at the press. `vr_flat_aim_time` (0.25, 0.05..1.00 seconds, 0: at once) is how long the
ironsight's whole travel takes â€” onto the crosshair, and back off it â€” and the field of view is narrowed by
`vr_flat_aim_fov`'s degrees times how far that travel has gone, so it closes over those seconds and opens back off them
in step with the weapon: both the hand's move and the view go by the same fraction (`st.adsT`, `fovNarrowNow`), and the
depth the view settles at is the one it always settled at. Measured on the `flatsight:` lines, which print the field of
view being drawn every frame: at the default 0.25 it steps from 106.3 down to 94.4 degrees (fov_x) over 18 frames,
0.236 s, and back up over the same 18; at 0.05 it is done in 4 frames (0.042 s); at 0 it is one frame; at 1.00 it was
still closing 60 frames after the press with 9.84 of the 11.87 degrees taken, and 5 in the console is read as 1.00.
`flatkeys_test` section 7.

A flatscreen hand is always gripping (`gripping`, in `vr_client.cpp`), so the frame the pose brings the empty hand onto a
grip is stood in for the grip button's press by `twohand::armFlatGrip` â€” the one thing this adds to `vr_twohand`,
next to `setFreeCandidate`, which is the same shape: a public setter for one internal flag. It arms on the frame the pose
brings the empty hand onto a grip, and on each frame it still holds the hand on one nothing has taken: a flatscreen hand
is not lifted off a grip it was placed on; it stops the frame `vr_twohand` takes the hold, or the frame the weapon changes.
Its own distances, its angle test, the foregrip's stickiness and the weapon's Two-Handed setting decide the hold, unchanged.

## Where the weapon sits, and where his eye is on the screen

The pose's numbers are tuning constants (`tune <name> <value>`; **Debug > Tunables > Flatscreen**: Held Weapon, Free Hands,
Ironsight, Eye, Crouch, Looks; a value tuned stays, in `tunables.cfg`, and `Misc/quakevr/tune_promote.py` makes it the
default), read in the view's own frame and clamped at the read (`poseNum`: -30..30, `nearNum`: 8..60 units, `camOffMax`: 20).
`vr_flatplay_status` prints the pose and the eye's place, and `vr_flatplay_debug 2` prints them every frame (`flatsight:`,
`flatcam:`, `flatmove:`).

**The hands stand on the body** (**Hands Stand On The Body**, `vr_flat_body_pose`, 1; Debug > Tunables > Flatscreen > Body Pose; 0: the view-fixed pose before it, off the old anchor; archive/ROUND24.md, "Flat pose, phase 2"). A hand's place is worked out from the joint its arm hangs from (`avatar::restShoulders`: the chest's bones, the crouch, the stance's turn; before the hand itself lifts the collarbone), in `handOnBody`, in this order:

1. **The arm turns about the shoulder** by a share of the look (**Arm Share, Down**, `vr_flat_arm_down`, 0.7; **Arm Share, Up**, `vr_flat_arm_up`, 0.85), the hand's level place swung in the body's forward and up. So a look up holds the hand over the shoulder and a look down in front of the chest. `vr_flat_arm_out_down` (3) and `_up` (2.5) carry it out at its side at the ends of the look. Crouched, a held weapon goes 2 further out (`vr_flat_crouch_gun_out`) and the stance's pull is 0.6 less (`vr_flat_stance_fade_crouch`).
2. **Its limits**, each eased in, so that no look shows a corner (`softAbove`): the stance's hotspot within the free arm (`vr_flat_keep_grip`, 0.87 of its reach from its rest shoulder: across the view first, then back along it); **Clear Of The Chest** (`vr_flat_clear_chest`, 4 ahead of the shoulder, gone when the hand is 6 over it); **Clear Of The Eye** (`vr_flat_clear_eye`, 3.5); **On The Screen** (`vr_flat_screen_angle`, 55 degrees off the view's middle; `_stance` 75, the long gun's hand by his cheek); **Within The Arm** (`vr_flat_keep_arm`, 0.92); last, **Stock Clear Of The Torso** (`vr_flat_clear_stock`, 1: the held weapon's rear kept that far out of the torso's capsules, the gun forward along the view; a wall's push back stops there too, and the gun hand's elbow goes out at its side while a wall pushes the gun back, `vr_flat_wall_elbow`, 1).
3. **The view-fixed tweaks on top** (`vr_flat_gun_view_fwd`, `_right`, `_up`, 0, held weapons only), and the eye's nudges (`vr_flat_cam_*`), which carry the hands as ever. The neck's turn doesn't: it moves the eye off a body that stays.

The body takes part. **The chest takes a share of the look** (**Chest Share**, `vr_flat_chest_down` 0 (his, 2026-11-06), `vr_flat_chest_up` 0.2; half of that in the spine: `flatplay::chestPitch`, `solveTorso`), and **the crouch lowers the shoulders** under the eye (`vr_flat_crouch_shoulder_down`, `_fwd`: `flatplay::crouchNeck`, as deep as the body crouches). The eye stays where it stood: the neck, collapsed and never drawn, spans what's left.

The ironsight's solve is unchanged and still from the eye: only the shoulder it keeps the arm in reach of (`reliefFor`) is the body's now. A wall or the floor pushes the rear sight no nearer the eye than `vr_flat_ads_wall_keep` (8; it was 3, and a crouched gun at the floor filled the screen). The chest carries the head with it (`vr_flat_eye_lean`, 12, Flatscreen > Eye): the eye goes with the neck.

Which grip the free hand takes is chosen from where it would hang off the gun at a level look, without the stance (`levelHang`), so no look changes it; and the stance's free hand goes off its hotspot over a share of its arm (0.78 to 0.98 of its reach from the rest shoulder), not at one.

**The shot near a surface.** What the crosshair is on nearer than 12 past the muzzle isn't pointed at (the aim's limit, below). The gun points along the ray, and the shot is handed the point of the ray level with the muzzle (`shotMuzzle`, `keepMuzzle`), so it lands on the crosshair's point at a wall, on the floor and with the muzzle past the surface. Nothing drawn moves.

**Through a teleporter.** The crosshair's ray, and every line the aim traces (`lineStop`: the gun blocked or not, the visor crosshair's shot line), go on through the see-through teleporters they cross as the shots do (`worldtrace::shotLine`, the same crossing as QC's `MOVE_PORTALS` tracelines: `crossGates`, vr_portals.cpp). The point they give is where the line stops as seen from here: past the gate's face, on the line, where the view through the gate shows what it hit. A gun pointed at that point crosses the gate and comes out onto the thing itself, so a hip shot lands on what the crosshair is on beyond a gate as a sighted one does. (Before, the ray stopped at the gate's face and the guns pointed there; the gate turned the hip shot's way off the crosshair's: 11 units off at 340 past the exit from 160 back, 35 from 24 back, 223 at your own back through vrteleporters' loop.) No gate crossed: the same trace as ever. `flat_gate_aim_test`.

**The held weapon** -- **Gun Forward** (`vr_flat_gun_ahead`, 16.5), **Gun Down** (`vr_flat_gun_down`, 0), **Gun Out** (`vr_flat_gun_out`, 1): where the hand stands off its shoulder at a level look: the real shoulder's, which stands 12 lower than the old anchor these were once measured from (14, 12, 4; the level pose is where it was, within half a unit). Forward is along the look; *down* is written as a positive number of units *below*, and *out* as a positive number of units *away from the body's centre line* -- the main hand's right, the off hand's left, which is the side `twohand` measures its grips to. Each is scaled by `vr_flat_reach`, as the pose always was. Gun Out goes with the look (`gunOutAt`, his tuning): from its level value to **Gun Out Looking Down** (`vr_flat_gun_out_down`, -4) straight down and **Gun Out Looking Up** (`vr_flat_gun_out_up`, -4) straight up, along a smooth curve (no corner at level or at the ends); crouched, the level value is **Gun Out Crouched** (`vr_flat_gun_out_crouch`, -2), by how deep (Crouch Gun Out still adds to it). The sweep's `gun_out` column and check hold those four. **Flatscreen Gun With The Crosshair** (`vr_flat_gun_near`, 24, 8..60) is how far the drawn view may stand from his head and still carry the gun with it; below that the gun is left on his body while the view comes down, which is what a small `vr_flat_crouch_drop` with a small keep distance looks like.

**The empty hand** (`vr_flat_empty_fwd` 7.5, `vr_flat_empty_down` 1, `vr_flat_empty_out` 4) hangs at its side, and **the
free hand's rest** beside him while the other hand has a gun (`vr_flat_support_fwd` 8.5, `vr_flat_support_down` 3, `vr_flat_support_out` 3)
is where it waits before a grip takes it. Neither is a look bolted on: the empty hand still travels onto the held weapon's
two-hand hotspot (`pinToGrip`, `helpKind 1`) and `twohand::apply` still runs over the pose, so the two-handed grip, its
`helpKind` and its transition are the game's own whatever these are set to.

**The aim.** A gun (a weapon with a sight line, in either hand, ironsight or not) points from its muzzle at what the ray
through the middle of the screen hits, recomputed every pose (`aimAtPoint`, `vr_flatsight.cpp`): the line is traced as a shot's
is (the world, monsters' models, gibs and heads, him left out), far along the ray (4096) if nothing is there. QC fires along
the shot's angles on the line through the muzzle (`VR_ShotBackPoint`, from behind it), so the shot goes through the crosshair's
point wherever the muzzle stands: any range, any pose, any offset, the eye nudged. The hand's turn moves the muzzle the aim is
measured from, so the pose settles the two (8 passes) and hands the shot the muzzle of the hand's final turn (the view's
placed muzzle, kept in the hand's own frame: `notePlaced`, `keepMuzzle`; `hands::handMuzzle` only carries the move).
`vr_flat_aim_point 0` puts the old aim back, along the view. Three limits: a point nearer than 12 units past the muzzle (a wall
in his face, the gun inside a monster's box) is not pointed at, so no gun turns back on itself: the shot goes along the ray from
where the muzzle stands; a shot from inside a knight at 24 units is a shot from wherever the muzzle stands in him, and may
pass him; and a client not hosting has no world to trace (`vr_trace_client.hpp`), so its guns point far along the ray and a co-op client
keeps the muzzle's offset at near targets. Hand and Weapon Together (`whole_*`) corrects a controller's hold and does not apply
here (it moved and turned the hand after the shot was solved: 1.2 degrees off, on the shotgun).

**The ironsight's solve.** Each gun has a sight line (`sightalign::sightLine`: a rear and a front point on its model, found on
the painted sights or read from `vr_sightalign_table.inc`, the same ones Align Sights to My Aim and `vr_sight_check` read). The hand
is solved from it, with no number per weapon: `noteDrawn` takes the two points as the hand holds them, off the weapon as drawn,
and `sighted` turns that line by the least turn onto the crosshair's ray and slides it along until the rear sight stands
**Ironsight Eye Relief** (`vr_flat_ads_relief`) from the eye. So both sights lie on the ray at any field of view, any eye nudge and
any eye relief. `flatplay::drawnOffset` does it last, from the camera the frame is drawn with (`drawnSight`, its bob, kick and roll
in it): the looks are spent out over the travel, and the arm's hold does not apply to it, because the relief already keeps the
hand in the arm's reach (`reliefFor`: nearer than asked on a look straight up, further than asked where a gun's sights stand far
ahead of its hand). The game's hand stands at the same place, its muzzle on the drawn gun's, turned to shoot at what the crosshair
is on: the bore lies under the sights, so that turn differs from the drawn one a little, as much as the two lines differ at the
crosshair's point; the shot goes through the point whatever the sights do (`flatpose_test.sh` section f).

**Moving the picture.** **Ironsight Picture Right** and **Up** (`vr_flat_ads_screen_x`, `vr_flat_ads_screen_y`, percent of the
screen's height, 0 0: the centre) move the whole sight picture on the screen. Sights lined up through the eye can only stand on a
ray through the eye, so it is that ray that moves: the crosshair goes with it (`VR_FlatCrosshairShift`, `SCR_DrawCrosshair`), and so does
what the shots aim at (`crosshairRay`, through `flatsight::rayDir`). The look stays the view's. The sights stay lined up, on the ray
through the crosshair, and the shots through what it is on; the rows only change where on the screen all three stand.

A weapon with no sight line has no ironsight. The per-weapon `flat_ads_*` keys and the globals `vr_flat_ads_fwd`, `_up`, `_out` are
gone (their config lines are dropped quietly, `removedKeyLine`; a `tunables.cfg` line says it is left out). **Flatscreen Ironsight
With The Crosshair** (`vr_flat_ads_near`, 24) is the keep distance the sight uses, mixed out of `vr_flat_gun_near` by how far the
sight's travel has gone. `vr_flat_sight_check` (Debug > Reports) measures the weapon as drawn against the view it is drawn with;
`flatsight_test` reads it for every gun.

**A gun's own placing, and zoom** (2026-11-15, archive/ROUND25.md "flat1115b"). On top of the solve, each gun may be moved off its lined-up
place: weapons.txt `fsight_fwd`, `fsight_right`, `fsight_up` (units in the view's frame, forward adding eye relief) and
`fsight_pitch` (degrees, the muzzle up about the rear sight): **Weapon Offsets > Muzzle and Sights, Flat-Screen Aim** for the held gun, live,
or `vr_wofs_fsight_up_NN` on the console; `weapons_data.py promote` makes them defaults. All 0 by default (the sights exactly on
the ray); the shots still go to the crosshair's point. `fsight_mode` 1 makes the right button **zoom** instead: the same
narrowing of the view (`st.adsT`, `fovNarrowNow`, the look's speed), but the gun stays in its pose, the crosshair stays and the
pose's sighted easings don't come (`flatsight::poseShare`: keepNear, the body's bob, the stance's turn and lean, the recoil's
share, the picture's move). Zoom by default on the guns with no sights to look down: the nailgun and super nailgun, the
grenade, rocket and proximity launchers, the laser cannon, the grapple (and the alternates inheriting them). **Right Click
Aim** (`vr_flat_aim_zoom`, -1 per weapon; 0 every gun's ironsight; 1 every gun zooms) in Locomotion > Desktop Screen Play.
`Misc/quakevr/flatzoom_test.sh`.

**Against the walls** (**Gun Against Walls**, `vr_flat_gun_collide`, on). A held weapon goes back along the way into the body until
it is out of the level (`pushBack`; `handpose::gunBack`, the headset's stop's points, traces and margin): towards its shoulder in
hipfire, along the ray in the ironsight, so the sights stay on it. It stops with the arm folded (the hand `vr_flat_wall_arm_keep`,
9 units, from its shoulder), the stock at the chest, or the rear sight `vr_flat_ads_wall_keep` from the eye. A wall met pushes it
back at once, nearly; cleared, it comes out over a moment. It is the game's pose that moves, so the gun aims from where it is
pushed to and the shots leave from there. A blow is left alone: a hand throwing a punch is not stopped. Models stop the drawn gun
as in a headset (`vr_model_collide`, drawn only: the view runs it in this mode too).

**The muzzle up** (Debug > Tunables > Flatscreen, "Wall: ..."). What the push back can't clear, the drawn gun tilts muzzle up out
of (`tiltNeedFor`, `handpose::gunDepth`): the least tilt about the view's right that leaves its points out of the level where the
push back leaves it, tried in 10 degree steps then halved three times, at most `vr_flat_wall_tilt` (85) and never past 5 short of
straight up; or, `vr_flat_wall_tilt_fixed` 1, always all of `vr_flat_wall_tilt` once the wall is met. The tilted pose can also
turn the gun across the body, `vr_flat_wall_tilt_yaw` (0, -60..60: muzzle inwards), and cant it, `vr_flat_wall_tilt_roll`
(0, -90..90: its top inwards), both mirrored for the left hand (the off hand); the least pitch is searched with them on. The
pose eases in when the wall is met, and out when it clears, over `vr_flat_wall_tilt_time` (0.2 s, smoothstep; 0 at once); in
it, the pitch follows the least that clears at 4 over that time (so 0.075 s at 0.3), and easing out it keeps the pitch it had.
**No fire with the gun raised** (always; its switch `vr_flat_wall_block_fire` retired 2026-11-11): a gun turned more than
5 degrees out of a wall does not fire, the click does nothing (no shot, no ammo) until it comes back down (`flatplay::routeFire`,
`flatsight::wallBlocksFire`); melee weapons always swing. It turns round the hand
(`vr_flat_wall_tilt_pivot` 0; 1 is the shoulder, which swings the gun up into the face). Walls only: a floor or a ceiling (a
surface whose normal's up is over 0.7) is not counted. Sighted, only `vr_flat_wall_tilt_sighted` (0) of it, fading out looking
down 30 to 50 (tilted, the sights leave the ray and the gun comes back into the chest); the tilted gun then also comes
`vr_flat_wall_tilt_drop` (12) units down off the eye by 45 degrees of tilt: tilted on the sight line its underside filled the
screen. Drawn only (`flatplay::drawnOffset`): the game's hand keeps the crosshair's turn, so the shots still go through the
crosshair, and the view puts the two-handed hotspot it placed on the tilted gun back on the untilted one
(`flatplay::drawnWallTurn`), so a two-handed hold stays. `Misc/quakevr/flatwall_test.sh` checks every weapon at a wall.
**Wall: Raise Into View** (`vr_flat_wall_raise`, 0.4): in the hipfire wall state, a weapon whose muzzle would sit lower than
this share of the screen's height above its bottom edge comes up (the view's up, at most 12 units, never into a ceiling) until
it is there, and the way back is found again from there: pulled back at a wall, a pistol sat under the status bar. Long guns
already reach higher and don't move. Less looking down past 20 degrees, none by 50. 0: off.

**Wall: Slide Along** (`vr_flat_wall_slide`, 1), **Slide Up To** (`vr_flat_wall_slide_from`, 15 deg), **Back And Up From**
(`vr_flat_wall_slide_to`, 40 deg), **Slide Ease** (`vr_flat_wall_slide_time`, 0.12 s): a hipfire weapon meeting a wall at a
slant lies flat along it: the drawn gun turns level out of the wall (the least that clears it, up to parallel; drawn only,
the shots still go through the crosshair, and it fires) and goes out along the wall's normal (at most 10 units) instead of
back towards the shoulder. The share is a smooth curve of the angle between the gun and the wall (all of it up to Slide Up
To, none from Back And Up From) and eases over Slide Ease; the wall state (the arm's fold, the room, the raise, the free
hand letting go) only comes with the rest of the share, so met head-on it goes back and tilts up as before. A melee weapon
only goes out, never turns. 0: off (as before).

**Wall: No Ironsight Tilted** (`vr_flat_wall_block_ads`, 1): while the gun stands tilted up at a wall (more than 5 degrees)
the ironsight waits; the key's ask is kept and it comes on once the gun is down. **Hide Torch Model**
(`vr_flat_flashlight_hide`, 1): the torch worn at the eyes is not drawn, nor its lit lens (the disc `drawLens` adds over the
lens follows the model: `view::drawn`); its beam and light are.

**His eye on the screen** -- **View Forward** (`vr_flat_cam_fwd`, 0), **View Up** (`vr_flat_cam_up`, 0), **View Sideways**
(`vr_flat_cam_side`, 0), -20..20 units: where the flatscreen camera stands in the view's own frame of reference --
`+vr_flat_cam_fwd` along the look, `+vr_flat_cam_up` higher, `+vr_flat_cam_side` to **the view's own right**. The nudges go where
the mode already moves the view (`VR_FlatViewDrop`, at the end of `V_CalcRefdef` after Quake's bob, roll, kick and punchangle,
added on top of the crouch drop), and they move the camera, and the hands with it: his collision box and his server origin
stay where they are (origin 88.0 standing, 88.0 with Left Ctrl held; the drawn eye 28.0 above it with `vr_flat_cam_up 6`), while
the pose's hands carry the nudge, so the muzzle the shots go from is the one he sees, and it stands where the crosshair's ray
is read (`flatplay::crosshairRay`: the pose's head, its crouch in it, plus the nudge, along the aim; not `r_refdef`, a frame
behind the mouse at the move's pose). A nudged eye used to leave the shot parallel to a crosshair standing beside it: 36 units of
damage to a knight without the nudges, none with. Now the shot goes through the point: `flatpose_test.sh` section f.

**The neck** (**Eye Turns About The Neck**, `vr_flat_eye_pivot`, 1; **Eye Forward Of The Neck**, `vr_flat_eye_fwd`, 1; **Eye Above The
Neck**, `vr_flat_eye_up`, 4; 0..8 units; Debug > Tunables > Flatscreen > Eye). The look's pitch turns the eye about a point in his
neck: eye = neck + the pitch's turn of (forward, up), and the neck is put where a level look's eye comes out where it always
stood. So nothing changes at a level look, whatever the yaw: no height, no move, no mouse. A look straight down (85) carries the eye
3.1 forward and 4.6 down, a look straight up 4.9 back and 2.6 down; roll doesn't move it (a strafe's tilt). It goes into the same
`camShiftWorld` as the nudges, so the view (`VR_FlatViewDrop`), the crosshair's ray, the drawn hands, the pose's hands (they carry it,
so the gun stays where it is on the screen and the muzzle where the ray is read) and `vr_flat_gun_near`'s measure (the eye's own moves
are put back first) all read one eye. The body doesn't move: `solveTorso` stands the neck under a level look's eye. His box is 16 from
its middle to its side: the eye's most is 5.5 at the defaults, and 15.3 at the 8 and 8 `eyeOffMax` allows. With the trunk pitched
forward (swimming's tilt, lying down: `avatar::ownPitchAngle`) a look up's neck turn and chest lean fade, gone at
`vr_flat_eye_pitched_body` (30) degrees of it (his note 2026-11-23: looking up under water the eye stood among his own
shoulders and saw them from below). **Crouched, the trunk goes with the eye** (crouchview, his note 2026-12-12:
crouched and looking straight up the torso covered the whole view, on and off with the walk's bob): the crouch folds
the trunk 67 degrees forward over the hips, and the eye a look 85 up carries 8.4 units back and 3.2 down stood 1.4
units inside its upper back. `flatplay::lookUpCarry` gives `solveTorso` the eye's own move for a look up, by the
trunk's tip (all of it from the same 30 degrees), and the posed trunk is moved whole by it, last: the eye is over the
shoulders as at a level look (3.1 units off the skin still, 2.0 at the walk's bob's lowest), the view where it was.
`crouchNeck` is the level look's again (forward fades with a look down only; avatarikfix's 2.5 back and 2 down for a
look up are out: they were 3.9 and 1.2 short). The hipfire gun hangs off the shoulders, so crouched and looking
steeply up it sits with them (1.9 further back and 1.2 lower than before at 85 up), and through a crouch's ease it
moves 0.15 units a frame against the view at 10 up (0.13 before), 0.29 at 30, 0.69 at 85 (0.18, 0.31 before). And
your own body is never drawn from inside (`VR_AliasNearEye`: both sides are a held item's, not the body's), whatever
pose lets the eye into it. `vr_flat_bodyview_test` (`Misc/quakevr/flat_bodyview_test.sh`): the drawn view's rays
against the posed trunk every drawn frame, looking up 30 to 90 degrees, crouched, standing and through the crouch's
ease, still, walking and strafing: no trunk triangle in the view, the eye at least 0.25 units off its skin.
`vr_flat_eye_pivot 0` is the eye
turning about itself, measured the same to the last digit (`flatsweep_test.sh`, archive/ROUND24.md). The numbers were chosen on the sweep's
rows: see archive/ROUND24.md, "Flat pose, phase 1".

**The pose sweep.** `vr_flat_sweep <label> [open|wall|low|quick] [step]` (Debug > Reports, Flatscreen Pose Sweep; `vr_flatsweep.cpp`) takes
the look from -85 to 85, standing and crouching, for one weapon of each stance (axe, revolver, shotgun), hipfire and ironsight,
waiting at each step until the pose has stopped moving, and writes a row a step to `screenshots/flatsweep_<label>.csv`: the screen seen
through a grid of rays against the drawn body skinned on the CPU (`avatar::posedMesh`: its inside, its collapsed neck and head, the arms
apart), the eye's distance from the mesh, from his box's sides and whether the level is in the way; the gun, hands and forearms
in simple torso and head shapes; each arm's share, the wrist's distance from the hand, the off hand's distance from its hotspot; the
shot's line against the crosshair's point, the sights against the ray; a picture at each end of the look and level.
`Misc/quakevr/flatsweep_test.sh <agent>` runs it in the open, against a wall and under a low ceiling; `flatsweep_check.py` judges the
rows and the largest jump between neighbouring pitches, with each failure of today listed in `flatsweep_known.txt` by the phase that
fixes it and how bad it may be, and prints `flatsweep: N passed, K known failing, M failed`. `flatsweep_sheet.ps1` makes the contact sheet.

`Misc/quakevr/flatpose_test.sh` is the measurement suite: the defaults, a gun pose, the sight's places at a knight on the
crosshair, the eye's nudges, the nudges held with the crouch keys, and section f: the server's own shot (`vr_debug_shots`' line)
against the crosshair's point (`flataim:`), for a moved sight, a nudged eye and hipfire, at a knight 64 and 300 away and the
far wall of `vrtesthall` (at most 0.09 units off the line, and every pellet count above 0 at the knights), and the control:
the moved sight with `vr_flat_aim_point 0` passes 26.4 units off the point and misses him. Section f shoots from the reserve
(`vr_reload_mode 0`: the shotgun's clip of 8 would run dry before its last two shots) with the look 2 degrees down, so the
crosshair crosses the knight at 300 at his chest rather than grazing his animated head. The settled sight's muzzle is gated
against what the sight asks (`asked`: the bore under the sights, 1.02 units for the shotgun since its irons' tops became the
aim line), not a fixed 1 unit.

**The off hand's axe in the suite's order.** `flatplay_test`'s off-hand axe case read 0 damage when it stood third in a run, and
was put down to two corpses at one spot. Measured on its own run on `origin/next` and on this: 0 in every order, alone included,
with the blow landing (`melee swish: blow, hand 0, 1.74`) in all of them. The difference is the read before the blow: with
`vr_test_hurt 1` three frames before it, 0 (75 -> 73, then 73 -> 72); with no read before it, the same blow lands
(`melee event: slash, hand 0 ... monster_knight`, 40.5 dealt). That read's own 1 unit of damage makes him react, and the blow
passes where he stood (that it is his flinch is read from that, not measured frame by frame). So the case has its own run, its
knight left alone until the blow, and one read after it against the 75 he starts with.

`vr_flat_pitch_up` (85) and `vr_flat_pitch_down` (85; saved settings, Movement > Locomotion > Desktop Screen Play): the flatscreen view's own window on the
pitch, in degrees from straight ahead, and both written as a plain positive number of degrees (0..90 â€” 0: he cannot look
that way at all, 90: as far as the plain game let him). Quake's pitch counts *down* as positive, so the view he is held
to is between `-vr_flat_pitch_up` and `+vr_flat_pitch_down`: at the defaults that is -85 to +85, and the last five degrees
at each end are the ones taken off. The clamp is the mode's own (`flatplay::pitchClamp`, `vr_flatplay.cpp`, through
`VR_FlatPitchClamp` at the point where the flatscreen view's angles are finished for the frame, `CL_AccumulateCmd` in
`Quake/cl_main.c`), so the keyboard's look keys, the mouse wheel, the mouse and a stick all come to the same edge, and it
comes after the engine's own clamp to `cl_maxpitch` / `cl_minpitch` â€” the window can only narrow what those already
allowed, never widen it. It asks for the mode first: outside flatscreen play it hands the angle back untouched, so the
plain game and a headset session are bounded by `cl_maxpitch` / `cl_minpitch` exactly as they were â€” measured on a plain
run, no `-flatscreenmode` and no backend either (`vr_backend none`), which pitches to -90 and +90 with these cvars at
their 85 defaults. `vr_flatplay_status` prints the window it is holding, in the same positive reading. Measured with
`r_pos` (which prints the view's angles every drawn frame, `Quake/gl_rmain.c`): holding `+lookdown` and then `+lookup`
the view stops at -85 and +85; with the cvars set to 0 and 20 on the console the same holds stop at 0 and +20; with both
at 90 they stop at -90 and +90. `flatkeys_test` section 6.

## The near plane

The plain desktop's near plane is up to 4 units (12 cm; `R_ViewMatrices`, `gl_rmain.c`), and the mode holds the VR body's hands
and weapons right at the camera: it cut them open and showed what stands behind through them. In the mode the scene is drawn as
a headset's eye is: at `vr_nearclip` (0.1), on the eyes' float depth with reversed Z, with `vr_nearclip_held` for what is nearer
still (`VR_FlatNearPlane`, `vr_stereo.cpp`; `VR_AliasNearEye`, `vr_render.cpp`). It is the one projection for everything,
the world too, so a model's shadows, outlines and overlays line up, and a gun against a wall reads the true depth as it always did
(no view model's depth range: it is hidden where it enters a wall, as in a headset). The world's plane moving loses it no precision:
a relative 2^-24 at any near plane and distance against the 24-bit depth's z/(4 * 2^24) at 4 units. The window's own framebuffer has
no float depth, so the mode always draws through the post-process's target (`GL_NeedsPostprocess`), one full-screen pass. No clip
control or `vr_depth_float 0` (read when those targets are next made: a new window size or `vid_fsaa`): the desktop's plane stays and only `vr_nearclip_held` applies.
`vr_flatplay_status` prints which. `flatpose_test.sh` section g.

## Tuning

Tuning constants (Debug > Tunables > Flatscreen, `tune`, `tunables.cfg`): `vr_flat_reach` (1), `vr_flat_pose_pitch` (65),
`vr_flat_arm_hold` (1), `vr_flat_gun_*`, `vr_flat_empty_*`, `vr_flat_support_*`; `vr_flat_ads_*`, `vr_flat_aim_fov` (12),
`vr_flat_aim_time` (0.25), `vr_flat_aim_point` (1); `vr_flat_cam_*`; `vr_flat_crouch_time` (0.25), `vr_flat_crouch_drop` (18);
`vr_flat_sway`, `vr_flat_bob`, `vr_flat_turnlag`, `vr_flat_turnlag_speed` (1). A release build has them as constants. Saved
settings (Movement > Locomotion > Desktop Screen Play): `vr_flat_crouch_fire` (0), `vr_flat_pitch_up`, `vr_flat_pitch_down` (85).
`vr_flat_arm_hold` is how far a drawn hand may sit from its arm's shoulder, times what that arm can hold it at (`armSpan`: the
model's bones with `vr_body_arm_length` and `vr_body_arm_stretch`, the shoulder's own `vr_body_shoulder_reach`; 0: no limit).
`vr_flat_pose_pitch` is how far the hands follow the view up and down, in degrees (90: all the way, as before).
What is left of the pose's own
numbers (how far a punch throws the fist, how long it takes, how the arm's hold is measured) are named constants at the top
of `vr_flatplay.cpp`, and the sight's (`vr_flatsight.cpp`).

## The fly camera

**F8** (`vr_flat_key_flycam`), `vr_flat_flycam_toggle`, or `vr_flat_flycam 1` takes the view out of his eyes: the mouse
looks, W A S D fly (the move binds: +forward, +back, +moveleft, +moveright), Space up (+jump, +moveup), Ctrl down
(+movedown), Shift faster, through walls. He stands exactly as he was: his angles never change (`CL_AccumulateCmd` gives
the look to the camera and puts his angles back), his move is zero (`VR_AdjustMove`), no button or impulse is sent
(`CL_SendMove`), the mode's own keys (lean, melee, drop, swap, grab, shove, crouch, ironsight) are not read or stepped
(`flatplay::frame`), the server gets the hands, their buttons and his crouch of the last move before it took off
(`vr_client.cpp` poseMove, the weapon posing mode's hold), and the drawn hands are posed from his own eye, not the
camera's (`flycam::eyeOrg`). His body is seen from outside with its head, as any view away from his eyes sees it
(`vr_avatar.cpp`). No crosshair while it flies.

`vr_flat_flycam_pause` 1 (the default) holds the game (no physics, no player think: `VR_RuntimeMenuPause`, no PAUSE
plaque) -- only a game this client's own server runs for one player; multiplayer and demos always run on. 0 runs the world
on, and he still stands still. `vr_flat_flycam_speed` (320 units/s), `vr_flat_flycam_accel` (1600 units/s each second; 0
at once), `vr_flat_flycam_fast` (Shift: x3). Off again, the view is back in his eye exactly. A headset ignores it (the
toggle says so). Rows: Movement > Locomotion > Desktop Screen Play; Debug > Reports: Flatscreen Fly Camera (and its
test). Test: `vr_flat_flycam_test` (`flatflycam_test`).

## The toolgun

**F7** (`vr_flat_key_toolgun`) puts the toolgun in the right hand (what it held is kept), F7 again gives that back
(`impulse 49`, QC `VR_FlatToolgun_Toggle`). With it in hand:

- **Left button**: its trigger (the chosen tool on what the crosshair points at: spawn, remove, the physgun's hold, ...).
- **Mouse 3** (`vr_flat_key_toolgun_menu`): opens and closes its panel (the headset's B/Y). In flat the panel is drawn over
  the window (`vr_flat_toolgun_panel_size` 0.75 of its height, its middle at `vr_flat_toolgun_panel_x` / `_y`, 0.5 0.5)
  with a cursor the desktop mouse moves (`vr_flat_toolgun_cursor_speed` 1: as the desktop's pointer); the view does not
  turn while it is open (`IN_MouseMotion` → `VR_FlatToolgunMouse`). The left button clicks where the cursor is
  (`toolgun::panel::flatClick`, the headset's laser click), a drag moves a slider. **Esc** closes it too (no menu).
- **B held** (`vr_flat_key_toolgun_adjust`): the headset's X/A on the gun's hand. The physgun's angles snap
  (`vr_toolgun_snap`), and the mouse is the tool's instead of the view's: up and down push what the physgun holds out and
  pull it in (`vr_flat_toolgun_push_scale`, 0.5 units a count; the brush tool's push, the scale tool's size by 1% a unit),
  left and right turn it (`vr_flat_toolgun_turn_scale`, 0.4 degrees a count, about `vr_toolgun_turn_axis`). The spawn tool's
  ghost keeps turning with the aim (B held: it turns as the hand does, as in the headset).

Test: `flattoolgun_test` (F7, the panel opened with mouse 3, an armed humanoid and the Grunt Burst Rifle
chosen with the cursor and spawned; Esc; B and the mouse moving and turning the physgun's grunt). Test aid:
`vr_flat_mouse_move <dx> <dy> | to <widget>` (the mouse's counts handed on as `IN_MouseMotion` does).

## The empty hands

A hand holding nothing rests in `vr_flat_empty_hand_pose` (Debug > Tunables > Flatscreen > Free Hands): **2** (the
default) fists up in a guard while both hands are empty, and the arm relaxed down the body while the other hand holds a
weapon; **0** always relaxed; **1** always the guard; **-1** the old place (Empty Hand Forward/Down/Out, fingers down). The
poses are shares of the arm's reach off its shoulder, level with the body: `vr_flat_relaxed_fwd` / `_down` / `_out` /
`_pitch` / `_roll` (0.06, 0.94, 0.16, 80, 0) and `vr_flat_guard_*` (0.5, -0.08, -0.12, -30, 0; the guard's fingers close
into fists). One eases into the other as the other hand takes or drops a weapon; a weapon taken into a resting hand comes
up out of the pose over `vr_flat_empty_take_time` (0.1 s; 0 at once, as before). A punch (`V`) or a shove starts from the
pose: the hand leaves the rest for it and comes back after. Debug > Reports: Flatscreen Fly Camera: Look at Me
(`vr_flat_flycam_place`) puts the fly camera in front of you to look at the pose.

As the view tilts away from level, the empty fists gradually pivot around the shoulders. Looking down brings them
in front of the belt with the elbows by the ribs. Looking up raises them overhead. With or without a weapon, the neck
leans forward on a downward look to keep the face clear of the collar. The camera and weapon aim stay on the view line.

## The speed FOV

`vr_flat_speed_fov 1` (Locomotion > Desktop Screen Play; `vr_flatspeedfov.cpp`): faster than a run along the floor the
view widens. The multiplier is 1 up to `vr_flat_speed_fov_from` (350, a little over the run), rises on a smoothstep to
`vr_flat_speed_fov_max` (1.2) at `vr_flat_speed_fov_top` (420) and stays
there above it; `vr_flat_slide_fov_bonus` (0.15) adds to it while sliding. It eases towards the speed's value with time
constant `vr_flat_speed_fov_ease` (0.3 s) widening and `vr_flat_speed_fov_ease_out` (0.3 s) narrowing (his values, 2026-11-23), so landing,
stopping or hitting a wall never pops it. The speed is the client's (`cl.velocity`), so a slide and a bunny hop chain
both get it, hosting or joined.

It multiplies the field of view after the ironsight's narrowing (`flatsight::fov`, `VR_FlatAdsFov`): the ironsight wins,
the widening scaled by one minus its travel (none while sighted). The visor crosshair projects with the frame's own
view-projection and `vr_flat_model_fov` scales against `r_refdef.basefov`, so both follow it; the look's speed does not
(`in_sdl.c IN_FovScale` reads `VR_FlatLookFov`, the field of view without the widening: a degree of mouse stays a degree
of turn). In a headset nothing changes. `vr_flat_speed_fov_status` prints the speed and the multiplier;
`vr_flat_speed_fov_test` (Debug > Tests; `flatspeedfov_test`) measures walk, run, slide and a bunny hop
chain.

## The model FOV

`vr_flat_model_fov` (0: off) draws the player's own models at their own field of view. It is looks only: see `flatplay::modelFov` in `vr_flatplay.hpp` and archive/ROUND24.md for what follows it and what does not.

## The map's tips

The floating green screens of `func_vr_tip` (vr_tips.cpp) are drawn over the window's view under the visor
(`VR_DrawVisor`'s `drawTips`; until tuttips, 2026-12-20, only over a headset's eyes). In splitscreen only the first
seat has tips, in its own view. Unlike a headset's, a flat screen's tip stands still in the view (`text3d::TipPlace`): at
the top in the middle, under the visor's corners and over the crosshair (`vr_tips_flat_bottom`), where the centre print's
popup comes; its letters a share of the window's height (`vr_tips_flat_size`), whatever the FOV, smaller to fit
(`vr_tips_flat_width`). It is out of the way, its time standing still, while a centre print is up or a menu panel is
pointed at, and the next one waits `vr_tips_flat_gap` s. None over a demo played back (a headset's neither), in a gate's
picture or in a view through a teleporter; a screenshot has what is on the screen. A tip needs words for a flat screen after `{flat}`. Test:
`Misc/quakevr/tutorial_steps_test.sh <agent> flat`, which looks for one in the picture and checks every tip's words.

## Hit feedback

`vr_flathit.cpp`; every number under Debug > Tunables > Flatscreen > Hit Feedback.

- **The hands' knock** (the headset's, `vr_painknock.cpp`) is kept at `vr_flat_ads_hitreact` (0.2) of itself sighted, eased
  with the ironsight's travel as the recoil's share is.
- **The punch.** Each hit turns the view along the blow: from ahead it tips up, from behind or above down, from the right it
  turns left (`vr_flat_hitpunch_pitch` / `_yaw`, negative the other way). `vr_flat_hitpunch` degrees for a 20-point hit (a
  quarter to twice that with the damage), at most `vr_flat_hitpunch_max` added up; it arrives over `vr_flat_hitpunch_attack`
  and eases back over `vr_flat_hitpunch_time`; sighted `vr_flat_hitpunch_ads` of it. It goes into the aim itself
  (`cl.viewangles`, each frame's change of it): while punched, the crosshair, the sights and the shots move together (a shot
  always goes where the crosshair is); settled, the aim is back exactly where the mouse put it, his own moves during it kept.
  Quake's own view kick (`v_kickpitch`, `v_kickroll`) is untouched: a look only, as before.
- **The marks.** A red arc round the crosshair toward where each hit came from (`vr_flat_hitdir` its opacity, `_time` its
  fade, `_radius`, `_width`, `_arc` its place and size, shares of the screen's height); it turns as he turns and moves. A hit
  with no way to it (a fall, lava, his own blast) has none.
- **Low health.** The headset's beating blood at the screen's edges (`vr_blood.cpp`), with its own size and opacity on a
  flat screen: `vr_flat_blood_health_size` (0.5), `vr_flat_blood_health_opacity` (0.35).

Debug > Flatscreen Play: "Flatscreen Test Hit From The Right" (a made-up hit through the damage message) and "Flatscreen Hit
Probe" (`vr_flat_hit_probe`). Tests: `bash Misc/quakevr/flathit_test.sh <agent>` (`vr_flat_hit_test` runs a test's commands
at the next hit).

## The visor crosshair

`vr_flatxhair.cpp`; Desktop Screen Play > Visor Crosshair and the rows under it. His words (2026-11-09): a flatscreen-only
crosshair "that follows the visor's style and colour scheme, and displays the target location in screen space".

- **Where.** Each hand holding a gun (not the fist, not a weapon whose crosshair is forbidden: melee) has its shot traced as
  the server will trace it: the muzzle, the shot's angles and the hand this frame's move sent (`buildMove`, noted by
  `flatxhair::noteMove`), from behind the muzzle as QC's `VR_ShotBackPoint` (a wall between the hand and there: the hand),
  2048 past the muzzle, stopping on the world, monsters' models, gibs and heads (`MOVE_HITMODEL`). Where it stops is
  projected with the window view's camera (`r_matviewproj`) of the frame that move was made in: the hit's place against
  the view. A move goes with the server's tick (72 a second), not every frame drawn; projected with each frame's own camera
  the move's hit lagged the view on the frames between ticks, and turning fast it swung off the centre and back every frame
  (at 144 fps and 360 degrees a second: 22 px RMS, 32 at most; archive/ROUND24.md, "Visor crosshair: jitter, reload, walls"). The
  gun turns with the view, so the hit against the view is where its next move's shot goes.
- **Against a wall** (`vr_flat_wall_shot`, 1; Desktop Screen Play > Shots Follow Gun At Walls). A gun the wall turns out of it
  (`vr_flat_wall_tilt`, its yaw and roll, `vr_flat_wall_slide`'s level turn) shoots from its muzzle as drawn the way the
  drawn barrel points: the move's shot angles get the drawn turn (`flatsight::wallShotAngles`), and its muzzle is the steady
  one turned the same way round the drawn hand's pivot (`keepMuzzle`), in place of the start eased onto the crosshair's ray.
  By the turn's angle: none level, all of it from 4 degrees, so it eases in and out with the turn (no snap leaving the wall).
  The crosshair, tracing the move's line, shows that hit. 0: the shots go through the crosshair as before. A
  gun tilted up more than 5 degrees still doesn't fire; one laid along a wall does.
- **Reloading.** A gun away on its reload trip (`flatreload::busy`) has its crosshair held on the centre (its muzzle points
  at the floor by the hip) and dimmed to `vr_flat_xhair_reload_alpha` (0.35) of its opacity, as a gun the wall stops is
  (0.35); both eased in and out over about 0.06 s.
- **A shot's kick** (his words 2026-11-10). Each gun's drawn recoil (`weaponfx::recoilOffset`: its own Weapon Offsets >
  Effects rise and kick, back to rest over its Recoil Time; a stream gun's shake too) pushes its crosshair's lines out
  from the point, their length kept: `vr_flat_xhair_kick` (2) pixels at 1080 rows per degree of muzzle rise plus cm of
  kick back, at most `vr_flat_xhair_kick_max` (24), followed over `vr_flat_xhair_kick_smooth` (0.04 s). The cross's gap
  widens, the circle's radius and the brackets' box grow, the chevron drops; the dot alone has no lines to move. Two guns
  on one crosshair spread it as the more kicked of the two. `vr_flat_xhair_probe` prints each hand's `kick` and `spread`.
- **Centred.** Within `vr_flat_xhair_snap` (8 pixels at 1080 rows) of the crosshair's centre (the screen's middle, or where
  the ironsight's picture moved it) it is drawn exactly on the centre, and stays there until it is half as far again
  (no flicker at the edge). Since the guns point at what the crosshair is on (`vr_flat_aim_point`), that is nearly always.
- **Off the centre.** Past it, at the projected place, followed over `vr_flat_xhair_smooth` (0.03 s): no jitter, still on
  the hit within a few frames. With the guns shooting straight ahead (`tune vr_flat_aim_point 0`, Debug > Reports >
  Flatscreen Guns Shoot Straight Ahead) it moves to each gun's own hit near a wall.
- **Two guns.** One crosshair while both places are within the snap of each other (or both on the centre); two when they part,
  each with a short upright mark on its own hand's side. A gun the wall stops from firing (`flatsight::wallBlocksFire`) has
  its crosshair dimmed.
- **Look.** In the visor's colours (`gadget::visorColors`: the frame's green at full brightness, its dark face as the outline,
  the frame's glow), antialiased by its own edge coverage (a one-pixel ramp across every edge). Drawn over the view right
  after the visor (`VR_DrawFlatCrosshair`, `R_RenderView`) and outside its lens, zoom and sway, so it stays on the true point;
  the menu and the console draw over it. The same with the visor off (`vr_flat_visor 0`).
- **Styles.** `vr_flat_xhair_style`: 0 dot, 1 cross, 2 cross and dot (the default), 3 circle, 4 circle and dot, 5 T, 6 chevron,
  7 corner brackets with a dot. `vr_flat_xhair_size` (10), `_thickness` (2), `_gap` (4): pixels at 1080 rows;
  `_opacity` (0.9), `_outline` (1 pixel; 0 none), `_glow` (0.5; 0 none).
- **Hidden** with the menu up, in an intermission or cutscene, dead, at viewsize 130, while the fly camera flies, and faded
  with the ironsight as the old one was (`flatsight::crosshairFade`). `vr_flat_xhair 0` brings the classic crosshair back
  (`crosshair`, whose own default 0 hides it); while it is on the classic one is not drawn, whatever `crosshair` is. A
  headset's crosshair (`vr_crosshair`) is untouched.

Debug > Reports: "Flatscreen Crosshair Probe" (`vr_flat_xhair_probe`: each gun's hit, its place, snapped or not, where it is
drawn; and where the pellets fired since the last probe landed, from the server's own tracer lines, in pixels from the drawn
crosshair and from the centre, from the drawn barrel's own line and from the crosshair drawn as they landed; the drawn
barrel's way against the shot's, the wall's share, the dimming). "Flatscreen Crosshair Turn Test" (`vr_flat_xhair_turntest
[deg/s] [frames] [frames each way] [1: a line a frame]`: the mock mouse turns the view back and forth; each crosshair's move
from frame to frame, RMS and most, and its hit's distance off the centre, pixels at 1080 rows). Test: `bash
Misc/quakevr/flatxhair_test.sh <agent>` (one e1m1 run; `flatxhair_test: N passed, M failed`).

## Force grab

The grab key (`vr_flat_key_grab`) no longer pulls at once (his note 2026-11-10; `vr_flatfgrab.cpp`). The hand that will take it
(the main one if it is free, else the off one, the game's own choice) first turns its open palm to what it pulls
(`vr_flat_fg_turn_time`, 0.12 s); a hand on a held gun's two-handed grip lets go of it first and comes out beside the gun
(`vr_flat_fg_detach_time`, 0.15 s more; a melee weapon held in both hands too, below). Then the client asks for the grab with that hand (`impulse 50` the off hand, `51` the
main; `46` still lets the game choose), and the beam and tendril start from the palm (`fgfx::palmOrigin`: the jointed hand's
palm's middle, moved `vr_forcegrab_fx_along` towards the fingers and `vr_forcegrab_fx_out` out of the palm, in the headset too;
flat play draws them from the hands as drawn). The pose holds, the palm on the flying object, until it
is caught or missed, then eases back (`vr_flat_fg_release_time`). A hand pulling something takes no second grab (QC
`VR_Forcegrab_FlatFree`): a second press goes to the other hand, or does nothing. The pose: Debug > Tunables > Flatscreen > Force
Grab (`vr_flat_fg_*`; `vr_flat_fg_pose 0` the old instant grab).

A pulled object's tumble settles back to how it lay over the flight's last `vr_forcegrab_settle` seconds (0.2), and it is caught
at that turn, so its grip places it as a hand closing on it there would (headset too). A prop held in one hand sits in the
fist in the empty hand's guard (`vr_flat_carry_pose 2`; 1 held up in front, Debug > Tunables > Flatscreen > Held Props,
`vr_flat_carry_*`) and V or its own mouse button strikes with it (LMB the right hand's, RMB the left's, beside a gun in the
other hand too, as when dual wielding: his notes 2026-11-11; no ironsight on RMB then): the overhead swing
(`vr_flat_prop_melee 1`) or the fist's punch (0); V takes the prop's hand (`vr_flat_prop_v`). A head, a gib or a limb that would
stand in the view is carried low and out to its side (`vr_flat_bulk_*`, ROUND29 "flatgrab"). A torch held in one hand is turned flame up (`vr_flat_torch_upright`). A free
hand holding anything never takes the other hand's gun's grip: that gun is held one-handed. The prop is drawn in the hand as drawn
(`held::followDrawnHands`): the view's sway, bob and turn's lag carry it with the hand, where before it
was drawn at the game's hand and bobbed, lagged or led as the mouse turned. `vr_flat_fg_report` (Debug > Reports) prints each
hand's step; `vr_flat_fg_press` presses the key. Test: `vr_flatitems_test 6` (palm first, no double grab); scene
`flat_force_grab`.
## The belt lighter

Press **L** with an empty hand. The left hand is preferred. A hand supporting a weapon can let go to take
the lighter. Press **L** again to return it to the belt. **3** swaps hands, including with a weapon or prop.
In the holster menu or weapon wheel, **DROP** and **EMPTY HAND** return the tethered lighter to the belt.
Selecting another item for that hand stows the lighter first.

With a stick or bundle in the opposite hand, tap that hand’s attack button to bring the flame to the fuse.
The main hand uses the left mouse button and the off hand uses the right. Once lit, hold attack to wind up
and release to throw. Holding through ignition works too. Lighting uses the same server contact check as VR.
A failed attempt leaves the prop in hand. The ordinary **B** drop and throw controls still work.

## The quick grenade

His words (2026-11-10): G is a quick grenade key; not dual wielding, a free hand takes the back pouch's grenade -- an
empty hand first, the dominant one first, else the off hand on a weapon's grip -- going back to a relaxed place for it
and coming back into view with it unarmed; the hand's fire button arms it, then held winds up an overhead throw, and let
go throws it.

- **The game** (`Quake/game/vr_flatgrenade.cpp`): G sends `impulse 57` (`vr_flat_key_grenade`, `Quake/vr/vr_flatgrenade.cpp`);
  `VR_FlatGrenade_Choose` picks the hand, the trip to the pouch takes `vr_flat_grenade_fetch_time`, then the headset's
  own pouch grenade is taken (`VR_HandGrenade_Take`: a rocket leaves the reserve; the proximity launcher's round if the
  other hand holds it), carried in the hand. The fire button arms it with the headset's arming (`VR_HandGrenade_Arm`: the
  pin, `vr_grenade_fuse`, the cues); `vr_flat_grenade_arm_mode` 1 (default): the next press, held, winds up; 0: the
  arming press itself winds up. Let go, it leaves from the wound-up hand towards what the crosshair points at
  (`VR_FlatThrow_From`, the throw key's too), `vr_flat_grenade_throw_up` above that line, at `vr_flat_grenade_speed_min` .. `_max` by the wind-up's share of `vr_flat_grenade_wind_full`, with his own
  motion; the carry's own throw (`VR_Carry_Throw`) and release (`VR_Grenade_Released`). G again with it unarmed puts it
  back (the rocket back). No rockets: "No rockets for a grenade." `VR_HandGrenade_Trigger` doesn't arm for a flat-screen
  player (the quick grenade's frame does, whatever `vr_handgrenade_arm` says).
- **A grenade taken another way** (his words 2026-11-11: force-grabbing a grenade, live or not, should leave it as G
  does): a hand that comes to hold any grenade (`.vr_grenade`: E's force grab, impulses 50 and 51; a grab of one lying
  by; a catch in flight) while no quick grenade is under way takes the quick grenade's state (`VR_FlatGrenade_Adopt`,
  each frame the phase is 0): a live one (an ogre's, a hand grenade armed) armed, the fire button held winding up and
  its release throwing; a dud (a hand grenade with its pin in) held, the fire button arming it first and G putting it
  in the pouch. A live grenade that isn't a hand grenade has its fire button the quick grenade's too
  (`VR_HandGrenade_Trigger` via `VR_FlatGrenade_Owns`: not the carry's take). Test: `vr_flatitems_test 11`.
- **The buttons**: while a grenade is held, LMB is the main hand's and RMB the off hand's, whatever the other hand holds
  (`flatplay::routeFire`; no ironsight on RMB then). The grenade's hand doesn't punch.
- **As drawn** (`STAT_QVR_FLATGREN`: the phase + 8 for the main hand): shares of the way to four places off the hand's
  shoulder in shares of the arm's reach (Debug > Tunables > Flatscreen > Quick Grenade): the pouch (`vr_flat_grenade_fetch_*`,
  at his side and behind, out of view), held (`_hold_*`, along the look), overhead (`_wind_*`), the follow-through
  (`_follow_*`); `_up_time`, `_wind_time`, `_follow_time`, `_back_time` their eases. The off hand leaves a weapon's grip
  while busy (`vr_flatsight.cpp` `gripWanted`, `vr_twohand.cpp` `canGrab`; the stance is one-handed meanwhile) and eases
  from the follow-through straight back onto it.
- **Against the walls** (grenwall, his words 2026-12-04): a hand in any of these places (and the guiding hand) goes back
  towards its shoulder until it and what it holds as drawn (the grenade, a gun on the throw key) are `vr_flat_wall_margin`
  off the walls seen from the eyes (`handpose::gunBack`, a held gun's stop), at once; the game's pose too, so a throw
  leaves from there (`releaseShift` likewise). Gun Against Walls off (`vr_flat_gun_collide 0`): none.
  `vr_flat_grenade_debug 2` prints each push (`flatgrenwall:`).
- Toggle: `vr_flat_grenade` (Locomotion > Desktop Screen Play: Quick Grenade (G), Quick Grenade Fire Button).
  `vr_flat_grenade_debug 1` prints the drawn places (`flatgren:`), developer 1 the game's steps (`flat grenade:`);
  `vr_flatgrenade_report`. Test: `Misc/quakevr/flathands_test.sh` (gren2h, grenempty, grendual, grenwall).

## The throw key

His ask (2026-11-23): a flat-screen throw, reusing and improving the grenade's throw motion.

- **The key**: B (`vr_flat_key_throw`, Key Setup's flat keys: the "!" clash mark, Reset Flat Keys; the client sends
  `impulse 39` as it goes down and `40` as it comes up, 40 again every 8 frames while the server still winds up with it up).
  The hand: a carried thing (a rock, a prop, a crate, a gib, a head) before a weapon, the off hand before the main (the drop's
  order); the quick grenade's hand winds up its own throw (B's release throws it as the fire button's does; unarmed, a dud).
- **The throw is the headset's** (QC `vr_flatgrenade.qc`, "The throw key"): the hand's throw estimate (`handthrowvel`,
  `handavel`, `handthrowpos`, `handrot`; put back after) is set to the throw's and the hand lets go as a headset's does
  (`DropWeaponInHand`, `VR_Carry_Release`): weight, gain, assist, spin by mass, damage, sticking, gib bursts are theirs.
  From the wound-up hand where it is drawn (his words 2026-11-23: things seemed to come from the middle of the eyes;
  `VR_FlatThrow_From`: the hand, or where the line to it from the eyes meets a wall) towards what the crosshair points at
  (a trace up to 2048 units; at the hand or behind it, along the aim), `vr_flat_throw_up` above that line, the hand at `vr_flat_throw_speed_min` (a tap) .. `_max` m/s over
  `vr_flat_throw_charge_time`, spun end over end `vr_flat_throw_spin` rad/s, the hand turned `vr_flat_throw_release_pitch`.
- **Held in both hands** (a long gun with the other hand on its grip or its stance's hotspot, a crate; his call
  2026-11-23): thrown one-handed. The other hand lets go as the wind-up begins (`flatgrenade::letsGo`: a throw of either
  hand, B's or the quick grenade's, in flatsight's stance and grip lists and twohand's `flatLetsGo`) and doesn't follow
  the throwing hand; it takes a gun's grip again after, as after the other let-go moves. A crate's off hand lets go at
  the press (`VR_Carry_EndTwoHands`, no second hand while it winds up); the headset's two-handed window isn't counted.
- **As drawn** (`vr_flatgrenade.cpp`, STAT_QVR_FLATGREN's bits 16/32 the phase, 64 the main hand, 128 both): the throw's
  motion is shared with the quick grenade (Debug > Tunables > Flatscreen > Throw, replacing the grenade's wind/follow/back
  tunables): wound up above and beside the shoulder along the look, in view at the screen's upper corner (his words
  2026-11-23: it went too far back; `vr_flat_throw_wind_fwd/_out/_up/_pitch/_yaw/_roll`), a little further back as it
  charges (`_charge_back`), the follow-through along the look (`_follow_*`), back over `_back_time`.
- **The guiding hand** (his words 2026-11-23): while one hand winds up (a prop, a gun, a grenade), the other, if it holds
  nothing (`flatsight::handEmpty`, and not busy), goes forward off its shoulder (`vr_flat_throw_guide_fwd/_out/_up`), its
  fingers raised `_pitch` and turned in `_yaw` with the palm away from him (`_roll` about the fingers), its fingers open
  by `_open` (`vr_view.cpp`'s finger curls, `flatgrenade::guideShare`); it eases back over `_back_time` as the throw
  follows through. A hand that holds something stays as it is. `vr_flat_throw_guide 0` turns it off.
- **No shooting the thrown gun** (his words 2026-11-23): while B winds a weapon up, its hand neither fires
  (`flatplay::routeFire`, and the game: `VR_FlatThrow_WindsUpWeapon` in weapons.qc) nor takes the ironsight
  (`flatsight::adsApplies`; `flatgrenade::throwsWith`).
- `vr_flat_grenade_debug 1` prints the client's steps (`flatthrow:`), developer 1 the game's (`flat throw: ...`, and where
  it landed); `vr_flat_grenade_debug 2` the thrown thing's path a frame. Test: `Misc/quakevr/flatthrow_test.sh`.

## The hand swap

His words (2026-11-10): the swap key (3) gets a short animation: the hands come together, swap, and go back; a weapon
held in both hands: the off hand detaches, comes to the main hand, the swap, then the hands to their places.

`Quake/vr/vr_flatswap.cpp`: the press starts the trip (no impulse yet); over `vr_flat_swap_in` the hands go to their
meeting point (each half of `vr_flat_swap_gap` off their middle, at the higher hand's height and reach,
`vr_flat_swap_down` lower); `impulse 48` (`VR_FlatSwapHands`, unchanged) is sent as they meet; once the hands' weapons
have changed, each hand turned as the other was (the weapon keeps its turn as it changes hands), they ease back over
`vr_flat_swap_out` to their own poses.

A weapon held in both hands goes in three steps (his follow-up, 2026-11-10: "The off-hand should be released first and
go to the regular 'empty hand in front' pose, then the weapon should be passed to that empty hand, and then the new
off-hand should be attached"; `apply2h`): the release (`vr_flat_swap_2h_release_time`, 0.2 s), the free hand off the grip
to the empty hand's guard (`vr_flat_guard_*`), the gun held still as it was; the pass (`_pass_time`, 0.25 s), the gun
brought across to `vr_flat_swap_gap` off that hand, the swap sent there; the attach (`_attach_time`, 0.25 s), the hand
that took the gun to its hold and the one that let it go onto the gun's two-hand grip. The grip is blocked
(`flatswap::gripBlocked`, in flatsight's `gripWanted` and twohand's `canGrab`) until the swap has happened, free from
the attach on. The places are kept in the view's frame off the eye (`Frame`: its pitch held to `vr_flat_pose_pitch` as
the hands' own poses hold it; the eye the neck pivot carries, `flatplay::eyeNudge`), so a turn, up and down as well as
around, carries the hands and the weapon, and the swap plays the same against the view looking up, level or down (his
note 2026-11-11: the off hand had gone to a level look's place). The free hand's guard is placed as at a level look
(`flatplay::levelShoulderOf`: the shoulders with the chest's share of the pitch taken out) and carried into the view's
frame, taken at the press. The swap tunables are offsets in that frame. No fire meanwhile. Not drawn (the swap at
once) with `vr_flat_swap_anim 0`, both hands empty, one thing held in both hands, a reload or the quick grenade under way.

Which holds are two-handed (his question 2026-11-11: "Was the rocket launcher handled as a special case?"): until then
only a weapon whose two-hand grip the free hand held in `vr_twohand` (`twohand::helping`): a grip ahead of the trigger
hand, which flatsight carries the free hand onto (the rocket and grenade launchers). The shotguns', the nailguns' and
the melee weapons' grips stand on or behind the trigger hand, so their free hand sits in the support pose beside the gun
(`vr_flat_support_*`) without vr_twohand's hold, and the swap took the hands' meeting way. Now (`vr_flat_swap_2h_all 1`)
every weapon held alone with the other hand empty takes the release, pass and attach.

The long guns as the rocket launcher (his words 2026-11-12: "The rocket launcher is the only one where it looks good"):
the rocket launcher's free hand holds a real grip, which the swap blocks until the weapon has changed hands
(`flatswap::gripBlocked`), so it lets go at the grip's pace (flatsight's `gripEase`, about 0.11 s) as the release takes it
to the empty hand's guard, and the new free hand takes the grip at the same pace during the attach. The other long guns'
free hand (the shotguns, the nailguns, the thunderbolt, AD's guns) is drawn on the gun's hotspot by flatsight's look,
which is drawn only: it stayed on the gun through the release (the hand never seen to let go), snapped off as the
weapon changed hands, and came to the new free hand at the slow look pace (about 0.4 s) after the attach was over. With
`vr_flat_swap_look 1` the look lets go and comes back at `gripEase` while the swap runs (`lookSwap` in vr_flatsight.cpp),
so every long gun releases, passes and attaches as the rocket launcher does. 0: as before.

Carried things (his words 2026-11-11: "The swap hands key should also seamlessly work when a prop is being held, or any
combination of props/weapons"; `vr_flat_swap_things 1`): `VR_FlatSwapHands` moves what each hand carries (a prop, a gib,
a torch, a carried hand grenade, a ragdoll's limb) to the other hand with the weapons: a carried thing refitted to its
new hand's grip (`VR_Carry_FitToHand`, shared with the take), a limb let go of and taken again by the other hand (none in
reach: kept). Drawn the meeting way; the hand that took a prop keeps its own turn (a weapon's hand takes the other's), and
flatplay puts a hand whose content changed straight into its new pose while the swap eases it there (`flatswap::meeting`;
eased twice, the prop's guard went down through the relaxed rest, out of sight). Not swapped: one thing in both hands,
a hand busy otherwise (a foe held, a reload's round, the flashlight, a tug). The engine's `vr_flat_swap_seen` (test
aid): 0 at once, 1 met, 2 two-handed. Test: `Misc/quakevr/flatswap_test.sh` (`vr_flatswap_test 1`, 2; strips 11-15).
`vr_flat_swap_debug 1` (with `flatswap: in view P F: <hand> x y z turn p y r` as the hands meet), `vr_flatswap_report`.
Tests: `Misc/quakevr/flathands_test.sh` (swap1, swap2h, swapdual, swapoff); `Misc/quakevr/flatswappitch_test.sh` (the
free hand at the same place and turn in the view at pitch -60, 0, +60, +-85: the rocket launcher, sighted, the
chainsaw; the shotgun's meeting).

## Attachments

J (`vr_flat_key_attach`) puts the bayonet or dagger one hand holds on the gun in the other, or takes the gun's attachment
off into the empty other hand (QC vr_attach.qc VR_Attach_Key, impulse 52; ATTACHMENTS.md). The hand moves for it
(flatattachanim, his words 2026-11-27; `vr_flatattach.cpp`, drawn the way the reload's trip is, `vr_flatreload.cpp`): the
client foresees what the key will do (the same order: the main hand's gun first), and the free hand goes to the gun turned
its way (`vr_flat_attach_reach_time`, 0.25 s; putting one on it comes at it from ahead of the muzzle), the impulse goes as it
arrives, then the blade slides along the barrel (`vr_flat_attach_slide`, 8 units, over `vr_flat_attach_slide_time`, 0.2 s):
put on, it is drawn sliding back into its mount, the empty hand pushing it; taken off, the hand slides it off in its grip.
The hand comes back over `vr_flat_attach_return_time` (0.25 s). Tunables > Flatscreen > Attachments; Reach Time 0 is the old
instant key. A shot from either hand, the gun leaving its hand (switched, dropped, swapped), or the attachment let go on the
way cancels it (the hand back, no impulse); nothing foreseen sends the impulse at once. The hand's place is the game's, so
the server sees it at the gun; the impulse's timing is the only change on the server's side (a dagger taken off by the key is
"fresh" now as one pulled off, so the hand at the mount doesn't snap it back on). Debug > Reports > Flatscreen Play:
Flatscreen Attach Report (`vr_flatattach_report`), Flatscreen Attach Print (`vr_flat_attach_debug`). Tests: `vr_embed_test
86` / `87` (attach_test.sh).

## Parry guard

His notes 2026-11-10: "When holding a single melee weapon, make holding the right mouse button result in a parrying pose
that holds the weapon almost horizontally in front of the player." The right mouse button held with one melee weapon (the
axe, Mjolnir, a sword, the crowbar, the super axe, the chainsaw, AD's blades; either hand) raises it
into a guard over `vr_flat_parry_in_time` (0.15 s) and lets it back to the hold over `_out_time` (0.2 s) when let go
(`flatplay::parryPose`, over the hold in `poseHands`; a swing goes from it, and while the hand swings the guard eases out).
The hand stands `vr_flat_parry_fwd` (14) ahead of the eye, `_up` (-3) above it and `_out` (6) out at its own side; the
weapon's own line (its hand to its tip, as the view placed it: `flatsight::muzzleInHand`) is laid level across the view
towards the other side, its tip `_yaw` (10) degrees forward of straight across and `_pitch` (5) up, the weapon rolled
`_roll` (0) about that line: whatever way the weapon stands in the hand (a sword's blade and an axe's haft stand up it, the
super axe's leans forward), the hand is first rolled a quarter turn inwards and then turned the least way that lays the
line there. Only the key parries (flatparry, his words 2026-12-18: "only an intentional parry (default: right-click) should
count as a parry"): with it up no weapon held, swung or resting parries a blow or cuts it, whatever its pose (QC
`VR_PoseParries`: each player's own rule, a headset's and a bot's pose parries as ever; archive/ROUND28.md "flatparry"). Not while dual wielding (the button fires the off hand there). Since his notes of 2026-11-10 (item 5: "In flat screen only, parrying should always parry any melee
attack coming from the front of the player (not sides or back), regardless of the direction"), the guard held up (half way
in and still asked for: the move's `.handsynth` 64 / 128, `handsource::guarding`) parries every melee blow whose attacker
stands within `vr_flat_parry_cone` (120: the whole cone, centred on the view's yaw) of where he looks, whatever its way
(QC `VR_Parry_FlatGuard`, before the directional parry in `VR_Parry`): no directional parry, no meeting of the weapons;
a blow with a line stops as a directional parry would stop it (its damage through, the armed one's swing stopped), with
the guard's sparks; stamina, the counter's window and the stagger as ever. From the sides and behind, the guard held up
parries by the headset's rules, its pose read (`not in front` in the developer log). The counter's glow and embers on the weapon after a parry (`vr_counter_glow`,
vr_meleehud.cpp) now show on the flat screen too: they were queued only by the headset's frame; a headset shows none while
guarding, so neither does the flat screen. Debug > Tunables > Flatscreen > Parry Guard;
`vr_flatplay_status` prints a "parry guard:" line per hand holding a melee weapon, `vr_flatplay_debug 1` the time the
guard was reached. Test: `Misc/quakevr/flatparry_test.sh <agent>` (the guard per weapon by QC's probe, `impulse 249`; a
sword grunt's and a knight's first blow); `flatnoparry_test.sh <agent>` (the key up: no weapon, carry or swing parries;
the key held, then let go); `mp_flatparry` (a flat player and a headset's on one server); scene `flat_parry`.

The two-handed grip (the same notes: "The two-handed melee holding spot seems to default to the 'sword' hotspot, not the
'grip' one"): the free hand on a melee weapon swung by a handle always takes its grip, the
hotspot lowest on the handle (least far along the line from the holding hand to the tip: the axe's, Mjolnir's and the
super axe's hs1 just above the holding hand, not hs2 up by the head; a sword's and the crowbar's hs1 below it), never the
one the hanging hand happens to be nearest (`chooseGrip`, `vr_view_weapon.cpp`), and `vr_twohand`'s sword grips never take
the blade (the half-sword grip, hs2) on the flat screen but in the guard (Blade grip in the guard, below). A headset's hand
chooses as before. `vr_flatplay_status` prints
"melee grip: hs1 (type 1), the free hand on that grip". Scene `flat_melee_grip`.

A melee weapon held in both hands lets go as a gun does (his note 2026-11-10: "the off hand doesn't seem to detach
first"): the axe's, Mjolnir's and the super axe's grip up the handle is one no pose
carries the free hand to, taken only at a swing's end; held, the pose is now pinned on it (`flatsight` `keptGrip`), and E's
grab, the shove, G, 3 and a punch take it off the grip over the gun's own ease (`gripEase`, then `vr_flat_fg_detach_time` for
E). 0: the old way (the hand hanging while held, off at once). Test: `Misc/quakevr/flatfg2h_test.sh <agent> [letgo]`
(`vr_flatitems_test 9`; the drawn off hand's most a frame, `vr_flat_fg_report`'s "drawn off hand" line); scene `flat_fg_melee2h`.

**Bash from the guard** (his notes 2026-11-23, item 15: "pressing fire while holding the parry button with a melee weapon
performs a bash"; `vr_flat_bash` 1): the weapon hand's fire button pressed in the guard (asked for) bashes instead of
swinging out of it (`flatplay::startBash`, from `pollKeys`). It runs on the shove's clock (one or the other at a time, the
shove's `shoveFrame` and smoothing), with its own parts: drawn back `vr_flat_bash_wind_back` (8 units) over `_wind_time`
(0.15 s; his values, 2026-11-23), pushed straight out `_reach` (12 units, within the arm's reach) over `_push_time` (0.07), held `_hold_time` (0.06)
and back to the guard over `_recover_time` (0.2), all `_anim_speed` (1) times faster; next one after `_cooldown` (0.5 s, at
least the whole bash). The guard stays up through it (`parryAsked`), and the push is drawn over the guard (`bashPose`).
At the hold's end (the smoothed hand all the way out) the engine sends `impulse 58` (off hand) / `59` (main), and QC
`VR_FlatBash` (`vr_melee_bash.qc`) bashes as the headset's bash: the weapon's line as the guard holds it
(`VR_Melee_Line`: a flatscreen hand's motion keeps no lines) swept forward by `VR_Bash_Find` (`VR_BASH_REACH`), landed by
`VR_Bash_Land` (damage, knockback, stagger, stamina, a counter's window, its sound: the headset's numbers), with the
headset's batting window (`VR_Bash_DeflectStart`, the push straight ahead at `vr_bash_speed`). Held in two hands (the blade
grip below, or the two-handed stance) it is the headset's two-handed bash. Its whoosh is the shove's (`vr_flat_shove_swish`).

**Blade grip in the guard** (the same notes, item 16: "the off hand smoothly but quickly grab the blade near its tip at the
sword-grip hotspot; it lets go when the parry ends"; `vr_flat_parry_blade` 1): in the guard with a weapon held as a sword
(Two-Handed: Sword with a Blade hotspot, `twohand::swordBlade`: the knight's sword, the crowbar; any weapon whose offsets give it one) and the other
hand empty and not busy (a punch, the shove, E, G, the swap), the free hand goes to the blade hotspot's point (its share of
the way from the hand to the tip, on the weapon's line as the guard holds it: `flatplay::bladePin`, from `flatsight::apply`
before `vr_twohand`) over `vr_flat_parry_blade_in_time` (0.12 s, eased) and back over `_out_time` (0.15). `vr_twohand`'s
`applySword` takes the half-sword grip there (the headset's: the drawn hand slid onto the blade, the game's two-handed hold
and its bits) only while the guard asks for it, switching off the stance's grip if held there, and lets go as it ends
("the flat guard ended"). The drawn hand is turned onto the blade over the grip's blend on the flat screen
(`steadyOther`; at once it turned 73 degrees in a frame, now 7 in and 12 out). Palm down over the blade
(`vr_flat_parry_blade_palm` 1; his note 2026-11-23: it was palm up under it): `twohand::bladeGripHand` rolls the hand about
the blade (its grip staying along it) to the palm down, flat screen only (a headset's keeps the tracked hand's roll); the
blend's quaternions kept on last frame's side (`steadyOther`'s `bladeBlend`) so the near half turn never flips (11 in, 20 out).
Its fingers point away from him over the blade (his second note 2026-11-23: they pointed back): else the hand is turned
end for end about its palm's normal, decided while the guard asks for the grip and kept as it lets go (8 in, 15 out;
fingers out 0.64 in the report's blade grip line). Weapons without a Blade hotspot (axes,
Mjolnir, the chainsaw) leave the free hand where it was. Debug > Tunables > Flatscreen > Guard Bash and Blade Grip;
`vr_flatplay_status` prints "guard bash:" and two "blade grip:" lines (the free hand off the hotspot, posed and drawn);
`vr_flatplay_debug 1` the bash's start and the blade's take. Test: `flatbash_test`; scene `flat_parry`.
## Two-handed melee stance

His notes 2026-11-12: a melee weapon that can be held in two hands, held in one with the other hand free, took the
two-handed grip only now and then (after a swing or a few: the axe's grip stands up its handle, beside the hand, where
neither the pose's line test nor vr_twohand's dot finds it), and looked odd when it did. Since then (`vr_flat_melee_2h`,
default 1) a melee weapon swung by a handle (`flatplay::swungMelee`: the axe, Mjolnir, the swords, the crowbar, the super
axe, AD's blades; not the chainsaw, whose front handle `vr_flat_melee_two_hand` takes) is always held in both hands while
the other hand holds nothing (no weapon, prop, item or carried thing):

- **The stance** (`vr_flatplay.cpp` `twoHandPose`): over the one-handed hold, the weapon's hand moved `vr_flat_melee_2h_fwd`
  / `_up` / `_out` (units, in the frame the hands are placed in; out mirrored for the off hand) and turned `_pitch` /
  `_yaw` / `_roll` (degrees, `turnedHand`'s), by its share, eased in and out over `vr_flat_melee_2h_time` (0.25 s, linear
  then smoothstep, as the guard's). The swing, the guard and the wall code all go from it.
- **The free hand** is put on the weapon's two-handed grip (the lowest on the handle) by `vr_flatsight.cpp`'s
  `pinToGrip`, the same carry a gun's fore-end gets (`carryToGrip` true while the stance's share is above 0, whatever the
  grip's line), and taken by `vr_twohand.cpp` on arrival: both `applyHotspots` and `applySword` accept any line between the
  hands while the stance holds (`flatplay::melee2HShare`), as a cup does. One global set of numbers: the axe, the swords,
  the crowbar, Mjolnir and the super axe all looked right with it, so there are no per-weapon rows.
- **Let-go**: E's force grab, the shove, the quick grenade, a punch and the swap take the free hand off the grip and give it
  back after by the existing sequencing (`gripWanted`, `flatLetsGo`); the weapon stays in the stance meanwhile. A prop,
  item or weapon that ends up in the free hand ends the stance (eased out).
- **Two-handed guard** (`vr_flat_melee_2h_parry_*`): offsets and turns over the parry's guard, by the guard's share times the
  stance's (one-handed guards are unchanged).

`vr_flat_melee_2h_report` prints the drawn hands' largest move and turn a frame since the last report, the main hand's
place off the head and the stance's share; `vr_flatplay_status` prints a "two-handed stance" line. Tests:
`flatmelee2h_test` (16 checks), `flatfg2h_test.sh`, `flatparry_test.sh`. Scene: `flat_melee2h`.
Rows: Debug > Tunables > Flatscreen > Two-Handed Melee Stance.

## The third-person camera

His request (2026-11-15): "an optional over-the-shoulder third-person camera for the flat-screen version, OFF by default".
`Quake/vr/vr_flattp.cpp`; **Third-Person Camera** (`vr_flat_tp`, 0) on Locomotion > Desktop Screen Play, its page
**Third-Person Camera** under it; `vr_flat_tp_toggle` (bind it to a key) switches it while playing.

**How third-person games do it (the research behind the choices).**

- *Collision.* The camera is swept from a pivot (the head or a shoulder) to the spot it wants, with a sphere or box rather
  than a line (Unreal's spring arm: `ProbeSize`, `ProbeChannel`; Unity Cinemachine's Third Person Follow and Deoccluder), and
  pulled in to the first hit less the probe. The sweep usually goes in two legs, pivot to shoulder, then back, so a wall
  behind leaves the camera over the shoulder rather than inside the head. The probe radius has to cover the near plane's
  corners (half-width = near * tan(fov/2), so a probe a little larger than the near plane distance, times about 1.5 at
  wide fields of view), or a camera that stops "just short" of a wall still cuts into it.
- *Smoothing.* Asymmetric: in at once or very fast (a camera that eases in shows the inside of the wall for those frames),
  out slowly (an ease-out time constant of a few tenths of a second), so walking past a pillar does not pump the camera.
  Some games also lag the pivot (spring arm `CameraLag`), which costs aim precision; shooters keep it small or none.
- *The player model near the camera.* Faded or dithered (screen-door transparency) when the camera comes within some
  distance of it (Gears of War, The Last of Us, Fortnite), otherwise the back of the head fills the screen.
- *Occluders.* Two answers. Pulling the camera in (above) is the robust one and is what shooters do for walls. Making the
  occluder transparent, or cutting a hole around the player (a stencil or a screen-space dither around the character's
  silhouette), is used for isometric and top-down cameras and for thin props and foliage, where pulling in would jump; it
  needs per-surface material control and an occlusion test per object, and is easiest for separate meshes, not BSP walls.
- *Shoulder swap.* Manual (a key) everywhere, automatic in some (the near side blocked by a wall and the other side clear:
  the camera moves over the other shoulder, with hysteresis so it does not flick back and forth at a corner).
- *Aim.* The crosshair is the camera's; the shot is the weapon's. Every modern shooter traces the camera's ray into the
  world (starting at the player's depth, so nothing between the camera and the player is targeted), then fires from the
  muzzle at that point (parallax correction). When the muzzle's line to the point is blocked (a corner the camera sees past),
  the shot hits the obstruction and the reticle shows it: a blocked marker or the reticle moved to where the shot really
  lands (The Division, Gears, Uncharted).
- *Dead zones, look-ahead.* Third-person action games have a framing dead zone and lead the camera in the direction of
  motion; shooters keep the character locked in frame so the crosshair stays steady. Not done here for the same reason.
- *Inside the player near walls.* The two-leg sweep, the shoulder swap and the fade between them keep it out of the head;
  with nothing left (backed into a corner), the camera ends in the eyes, a first-person view.

**What it does.** The camera stands off his eye (the pivot: the flat view's own eye with its crouch, lean and nudges, the
walk bob left out) in the look's frame: out to the shoulder by **Shoulder Offset** (`vr_flat_tp_right`, 16) and up by
**Height Above Eyes** (`vr_flat_tp_up`, 6), then back by **Distance Behind** (`vr_flat_tp_back`, 56); it orbits his head as
he looks up and down and looks the way he looks. **Shoulder** (`vr_flat_tp_side`: 0 right, 1 left). **Field Of View**
(`vr_flat_tp_fov`, x1.1) while it is out (`flatsight::fov`, before the speed FOV's widening).

**Walls.** Each leg is swept with a fat ray: five lines, the middle one and four **Wall Margin** (`vr_flat_tp_probe`, 8)
off it, against the world and the brush models the client has (`worldtrace::world`: works hosting or joined), each run
a margin past the leg's end; the camera stops a margin short of the first hit. A wall at the shoulder's side stops it short
of the shoulder; one behind, over the shoulder. In at once, out over **Ease Back Out** (`vr_flat_tp_ease_out`, 0.35 s).
A camera that would still stand in a wall or the sky's volume (a sliver between the lines) is halved back towards the eye.
Flush against a wall or on a ladder (his note 2026-12-07: turning, the camera jumped in to the wall and eased back out
with nothing behind him): a wall at the shoulder draws in the shoulder's offset only (`reach`, in at once, out eased
like the distance), the back's leg still going back from there; a side line starts drawn in to the room across from the
eye (the narrow hull's eye stands 8 off a wall, the margin's 8: a line started on the wall's face met it at once) and a
surface it only grazes (under 30 degrees) is no stop: the camera is eased off walls beside its line instead
(`worldtrace::keepOff`: pushed out to a margin off them, if still seen from the eye). Test: `vr_flat_tp_wall_test`
(Debug > Tests; vrtesthall: flush against the platform, on its rungs, backed into a corner, a full circle each:
`flattpwall: N passed, M failed`).
**Swap Shoulder At Walls** (`vr_flat_tp_auto_swap`, 1): the near shoulder's arm clear for less than half its length and
the other's a quarter clearer, it moves over the other shoulder, back when its own is 0.9 clear again, over **Shoulder
Swap Time** (`vr_flat_tp_ease_side`, 0.2 s). Nearer the eye than **Fade Body Nearer Than** (`vr_flat_tp_fade`, 28) the
body, the hands and the weapons fade, to **Faded Body Opacity** (`vr_flat_tp_fade_min`, 0.25) at 8 units (the view
entities' alpha, as the ring of shadows does: `VR_SetupViewEntities`). Transparent walls were not done: Ironwail draws the
world's BSP in batched passes with no per-surface fade, and a cut-out around the player would need a stencil pass through
the world, the water and the sky; pulling in is what shooters do for walls anyway.

**The body** is the one the game already draws (the skinned avatar, `setupBody`): a view more than a head's length from
the eyes draws it with its head (`VR_AliasBonePoses`), and with the camera out the view is not his own eyes
(`flatplay::viewIsHisOwn` says no while `flattp::away`), so the hands and the gun stay on the body as he poses them, as the
orbit aid shows. Other players see their own view; nothing is sent.

**The aim.** The crosshair's point is what the camera's ray hits, from the eye's depth along it on
(`flatsight::crosshairPoint`, `flattp::rayStart`); the guns point at it from their muzzles as they always do
(`aimAtPoint`), so the shot lands on the crosshair at any range. A muzzle that can't reach that point (a corner the camera
sees past) shoots into what is in its way, and the visor crosshair, which traces the shot itself, moves off the centre onto
it: that is the blocked-muzzle indicator. The ironsight's solve stays on his own eye, so the gun comes up to his face as in
first person.

**Aiming down the sights** (**Aiming Down The Sights**, `vr_flat_tp_aim`): 0 (the default) the camera goes into his eyes
over the ironsight's travel (`adsShare`, `vr_flat_aim_time`) and comes back out after, the field of view as in first person
there; 1 it stays over the shoulder, its distance behind drawn in to **Sighted Distance** (`vr_flat_tp_aim_scale`, x0.5;
the shoulder's offset kept so the head stays off the crosshair), with the sight's zoom, and the crosshair stays (no sight
picture is seen from behind).

**Camera Angle** (`vr_flat_tp_pitch` / `_yaw` / `_roll`, degrees, 0 by default; his request 2026-12-01): the drawn view
turned off the look, e.g. a bird's eye view with Height Above Eyes (now up to 256) and Distance Behind (up to 400)
raised. Only the drawn view turns: the aim, the crosshair's ray and the shots stay the look's, and the crosshair (the
visor one and Quake's) is drawn where the look's line is on the turned view (`flattp::aimShift`, added to
`VR_FlatCrosshairShift`; a line through the camera lands on one point of the screen at any depth). The turn goes over
the sights' travel in both sight modes, so aiming down the sights is on the look again.

**Dying** (`vr_flat_tp_death`, 1; his request 2026-12-01): dead (not gibbed), the camera stays out and follows the
ragdoll: its pivot eases (0.1 s) onto the body's head's eyes (`deathview::bodyEyes`), `vr_flat_tp_death_lift` (16) above
them (under the ceiling), the arm as ever from the look (the mouse turns it round the body); Quake's dead roll is left
out; the first-person death view is cleared (`VR_FlatDeathView`), the body's head is drawn and the hands and gear are not.
No body (vr_death_view 0, a remote client): it follows Quake's dead eye. 0: the death view as with the camera off.

Off (the default), outside flatscreen play, dead with `vr_flat_tp_death` 0, in an intermission, with the fly camera or
the orbit aid, nothing of it runs: the view leaves V_CalcRefdef's hook exactly as it came, the field of view is the same and no entity's alpha is
touched. `vr_flat_tp_status` (Debug > Tests: Flat Third-Person Camera Status) prints the settings, the share of the arm,
the shoulder and how much of each leg is clear. Test: `vr_flat_tp_test` (Debug > Tests; `flattp_test [shots]`): off as before, at the offsets in the open, pulled in backed into a wall, a 6 s walk turning and strafing
round e1m1's start never with the camera in a wall or one between it and the eye, the shot on the crosshair's point
(within 2 units plus 1% of the range, 6 px), both sight modes; turned (20 15 10) the view turned by that, the aim's
point unchanged and the shot on the moved crosshair, sighted first person on the look; dead (impulse 195) out on the
ragdoll's head, no death view, no dead roll. F10 is bound to `vr_flat_tp_toggle` by default (was `quit`).

## Hotkeys: what the headset does that a key does (and doesn't)

The audit of BACKLOG 3's "Hotkeys for the remaining VR interactions" (2026-11-22, agent/flathotkeys). Keys are the
defaults; every flat key is rebound in Key Setup (Options > Keyboard, Mouse and Controller), "Quake VR (flat screen)". Free keys today (bound by neither
`default.cfg` nor a flat key): P, U, Y, `[`, `]`, `;`, `'` (Home and PgUp are the
animation recorder's with `vr_takes_keys 1`). K/L are `+grableft`/`+grabright` and O/I the reloads (the desktop
binds for the headset's grips and reloads; a flat grab could reuse K/L).

| VR interaction | In the headset | Flat screen | Proposal |
|---|---|---|---|
| Parry | a melee weapon held into the blow | RMB with one melee weapon (Parry guard) | dual melee, a gun's block: none (his call: RMB is the left hand's blow there) |
| Ammo switch | the gun's weapon button (impulse 42/43) | B (main hand); 7 and 8 (`default.cfg`: impulse 42/43, off and main hand) | done |
| Throw | let go of the grip while swinging: a weapon, a prop, a dagger, a body | B throws what a hand holds (The throw key); G the quick grenade; B tapped drops at the feet | done (2026-11-23): B, the headset's own throw fed the hand's estimate |
| Shove | an open hand pushed out | mouse 5 | done |
| Punch, overhead swing | the hand's own motion | V, the fire buttons | done |
| Climb | either empty hand on a ledge or rung: hang, hand over hand, shimmy | automatic: the mantle (`vr_flat_mantle`), ladders (`vr_flat_ladder`), ropes (`vr_flat_rope`) | hanging, shimmy: VR only (two tracked hands; the mantle takes the ledges in reach) |
| Grapple | trigger fires; B/Y held reels, A/X unreels; the gun's buttons detach or bring the hook back | LMB fires, letting go brings it back (Rogue's pull, as for a bot); B detaches | rope swing, reel, unreel: VR only now (**his call**: e.g. with the grapple in hand RMB held reels, the grapple having no ironsight) |
| Holding enemies, taking an armed grunt's gun | an empty hand's grip closing on it (`vr_foegrab_ragdoll` and weapon tugs) | none: a flat hand is always closed, so no grip ever starts | **his call**: a grab key reaching the empty hand out and closing it on what it meets (a foe, a gun, a ledge); K/L (`+grableft`/`+grabright`) could be that key |
| Force grab | point and grip | mouse 4 | done |
| Drop | open the hand | B tapped; 6 / 7 the left / right hand | done |
| Swap hands, holsters, weapon wheel | reach and grip | 3; Tab (holster menu); 1, 2 and the wheel | done |
| Reload | magazines, pump, break-open, revolver flicks | R (the flat trip); the immersive parts VR only (`vr_reload_mode`) | done |
| Two-handed grip, two-handed melee | the free hand on the grip | automatic | done |
| Carry in both hands, slam | two grips | LMB strikes with what the hand holds | both hands: VR only |
| Bullet time | the gadget tap or the stick press | Z | done |
| Flashlight | its own control (`vr_flashlight_toggle`) | F | done |
| Gear lights | the gadget's side button | **9 (new: `vr_flat_key_gearlights`)** | done |
| Gadget pages, Doom on the wrist | the gadget's buttons | none | VR only: the wrist's screen (the flat visor shows the HUD) |
| Lean, crouch, lie down | the body | Q/E, Ctrl, X | done |
| Swimming strokes | the arms | the move keys and jump | VR only |
| Voice chat, toolgun | a button; the toolgun's panel | Caps Lock; F7, mouse 3, N | done |
| Teleport, turning, recentre, height | the headset's own | the mouse turns | VR only |

## A gamepad

His words 2026-11-28: "The default flatscreen controller bindings are pretty bad, there's no way to access the weapon
wheels or perform other common actions. Come up with a decent default binding selection." (ROUND26 "padflat").
- **How**: each flat key (`vr_flat_key_*`) holds its keyboard keys and, third, a gamepad button ("c CTRL BBUTTON"): in flat
  play it wins over the button's bind (`VR_FlatKeyOwned`), which stays the headset's (the controllers send the same keys).
  Fire, jump and the alt layer are binds (vr_bindings.cfg). Back held is the alt layer (Ironwail's `+altmodifier`: the
  buttons send their `_ALT` keys; a flat key on an `_ALT` key counts as bound, and a button let go after Back still lets
  go of its `_ALT` key). Back is its own key now (`BACK`; Ironwail sent Tab).
- **Rebinding**: Key Setup's flat rows edit the keyboard's two keys and keep the button; the Controller Bindings
  screen with a pad shown lists the flat actions with the binds and edits the buttons (Reset: every flat key's button
  its default's, the keyboard's keys kept). New configs and flat keys left at their defaults have the layout (a sparse
  config); once (`vr_flat_pad_defaults_version` 1, `vr_checkbindings`) a flat key of the player's own without a button
  gets its default's if no other action has it, and Back / RTHUMB_ALT their binds if unbound. Nothing bound is replaced.

| Button | Action | Held Back + button |
|---|---|---|
| Left stick / right stick | move / look (the right stick: the holster menu's cursor and the wheel's slot while open) | |
| RT | fire (main hand; clicks in the holster menu) | |
| LT | off hand: fire, ironsight, parry guard, the fists' guard | |
| A | jump | lie down (`vr_flat_key_prone`) |
| B | crouch / slide, held | grab ("use": `vr_flat_key_pull`) |
| X | reload | next ammo type |
| Y | shove | swap hands |
| LB / RB | that hand: a tap cycles its weapon, held its weapon wheel (the right stick points at a slot, let go takes it) | attach / detach (LB), bullet time (RB) |
| L3 (left stick click) | holster menu, held (right stick moves its cursor, let go picks, RT clicks) | |
| R3 (right stick click) | melee: punch | scoreboard |
| D-pad up / down / left / right | flashlight / quick grenade / throw (tap drops, hold throws) / force grab | |
| Back | the alt layer, held | |
| Start | the menu (fixed) | |

- **Menus** (his words: "a cursor in the menu that can be controlled with the thumbstick. Leave discrete navigation for
  the directional keypad"): the left stick moves a cursor over the flat screen's menus (vr_menuui.cpp: `VR_MenuPadStick`;
  speed 0.9 window heights a second at full tilt, the tilt squared past a 0.2 dead zone, held at full tilt up to 2.5x over
  0.6 s), A clicks while it shows (the left mouse button, press and release), the d-pad steps the rows as before and hides
  it, as the mouse moving or a key does. Tunables > Flatscreen > Gamepad (`vr_pad_cursor*`, `vr_pad_holster_cursor_speed`,
  `vr_pad_wheel_deadzone`); `vr_pad_cursor 0`: the stick steps the rows as before. Not in a headset (the laser).
- **Tests**: `Misc/quakevr/flatpad_test.sh` (`vr_flat_pad_test`, `vr_bindsetup_test`, `vr_menu_pad_test`; the screen's
  screenshot `scratch/flatpad/bindings.png`). Debug > Tools > Controller Bindings has them and `vr_menu_pad_report`.

## Fists: jabs and the crossed-arms guard

His words 2026-11-27: "When both hands are empty, LMB should alternate between left and right jabs, RMB should parry (use
the crossed arms pose, provide cvars/tunables to tweak it)." Both hands empty (no weapon in either, nothing held: a prop,
an item, a carried body, a stuck blade; vr_flatplay.cpp `fistsOnly`):
- **The left button** throws a jab (the fire button's straight punch), each hand in turn, the right first (`pollJab`); held,
  the next follows `vr_flat_jab_repeat` (0.4 s) after the last one began, and never before it draws back (one hand at a
  time). A press while the guard below still eases out is thrown once it is down. `vr_flat_jab_alternate` 0: the left
  button the right hand's punch, the right button the left's, as before. Each jab's fist goes along the crosshair's ray,
  whichever hand throws it (since 2026-11-28, flatpunch): to `jabThrough` (8 units) past what the ray hits, never nearer
  than the old throw's reach past the hand, at most as far as the arm reaches along the ray (`meleeAimPoint`'s `jabFrom`;
  measured from where the hand really rests). The other fist punches keep `vr_flat_punch_aim`.
- **The right button** held crosses the forearms before the face (`fistGuardPose`, eased in over
  `vr_flat_fist_guard_in_time` 0.1 s, out over `_out_time` 0.12 s): each fist `vr_flat_fist_guard_fwd` (13) ahead of the
  eye, `_up` (0) above it, `_cross` (3) past the middle onto the other side, the right one `_stagger` (1.5) further ahead,
  level with the view's yaw, turned up `_pitch` (45), in `_yaw` (45), rolled `_roll` (0). A jab drops it and it comes back
  up after. Up (half way and still held), the move carries both hands' guard bits (`.handsynth` 64 and 128, with no weapon
  in either: QC `VR_FlatFistGuard`), and a melee blow from within `vr_flat_fist_guard_cone` (120 degrees, centred on the
  view) is parried by the crossed arms whatever its way (QC `VR_Parry_FlatFists`, then the headset's crossed-arms parry:
  its sound, the knock on both fists, the counter window): its damage cut by `vr_flat_fist_guard_reduction` (0.45, the
  headset's `vr_parry_unarmed_reduction`; less damage, less of its knockback), the parry's push on you times
  `vr_flat_fist_guard_push` (1). From the sides and behind, the headset's rules. `vr_flat_fist_guard` 0: the right button
  the left hand's punch. The pose is also the headset's crossed arms (`VR_Parry_ArmsCrossed`: wrists 5 apart, crossed).
- Tunables > Flatscreen > Fists: Jabs and Guard. `vr_flatplay_status` prints `fists:` (jabs, the guard's share) and
  `fist guard:` (the main fist off the off fist). `Misc/quakevr/flatfists_test.sh` also checks the arm and neck poses at steep angles.

## Game rules that differ from the headset's

What the game decides otherwise for a flat player (QC `VR_FlatPlay`), beside what the sections of each move say:

- **No headbutt** (client.cpp).
- **No shooting yourself:** `vr_selfshot` counts only with tracked hands in a headset (vr_selfshot.cpp).
- **Force grab** (vr_wpnforcegrab.cpp): it aims by the view, `vr_forcegrab_flat_distance` (200) units far and
  `vr_forcegrab_flat_cone` (15) degrees round the middle, both times the player's leniency (`vr_forcegrab_leniency`), where a
  hand has `vr_forcegrab_distance` and `_cone`. The search is the headset's (`VR_Forcegrab_FindTarget`; `fgReach` has the
  numbers). vrtutorial's Force Grab Practice panel shows the leniency and `vr_flat_grab_preview`.
- **The two-fisted blow** (`V` with both hands empty) does `vr_flat_overhand_2h_damage` (2) times one fist's damage: one hit
  for both fists (weapons.cpp).
- **A shove breaks a humanoid's attack** for 0.28 s, 0.14 s when it was broken less than 1.2 s before. The other monsters up
  to an ogre's or a fiend's weight (`VR_FoeGrab_Size` under 2: zombies, dogs, scrags, spawns too) get what a headset's shove
  gives them, by the flat shove's strength: their pain, and at least 0.5 s before their next attack (a headset's
  two-handed one: 1 s). A shambler, a vore and the bosses go on. What a shove does to a monster is one function for both,
  `VR_Shove_React` (vr_melee_bash.cpp), told its strength, its way and where it comes from.
- **A weapon stuck in something** (vr_embedhold.cpp): a pull too slow, or an axe tugged too gently, never makes the hand let
  go: it stays on for another press. The hand always holds it by its handle, never where it happened to grip it.
- **The chainsaw** starts by itself while it is held and has fuel, with no cord to pull (`vr_flat_saw_autostart`;
  vr_chainsaw.cpp).
- **Arcane Dimensions' ladders** are climbed hand over hand with both `vr_climb_ladders` and `vr_flat_ladder` on (the
  default); with either off they are AD's own (vr_ad_player.cpp).
- **The ammo switch** works with the other hand full too (`vr_ammo_switch_empty_hand` is not asked), and turns the weapon
  over in the hand, where it can be held both ways, when it has no other ammo (weapons.cpp).
- **Pouches** are taken from with the grip only: `vr_pouch_grab_button` is not asked (vr_handgrabutil.cpp).
- **A button blow with an edge** goes by the faster of the hand and the blade, not the hand alone. A button blow is a
  pull-back, and does nothing, when the hand goes back towards the player by the way they face, not by the blade's own axis
  (vr_melee.cpp).

## The front kick

The kick key (`vr_flat_key_kick`, the middle mouse button; flatkick 2026-12-01) kicks with the right leg (`vr_flat_kick_leg`):
two chained motions (flatkick2): the knee comes up almost to the chest (the chamber: the trunk leans back a little, the
hands pull back a little, the view moves a little), then the leg extends fully (handed over before the chamber ends, a
combo): the foot snaps out over the torso height of what is in front (`flatkick::torsoAim`, shared with the game's blow;
the drawn foot `vr_flat_kick_aim_up` over it, near the middle of the view), the thigh and shin stretching up to
`vr_flat_kick_stretch` to reach; the trunk leans back further, the hands pull down, the view snaps and jolts on the
impact; then the leg holds, comes back and down. The game's kick (impulse 19, `VR_FlatKick`) is the two-handed
shove's blow with the kick's own numbers (Kick and shove strength, below). Every time, curve and offset: Tunables >
Flatscreen > Front Kick. The quick punch keeps V. `vr_flat_kick_test`, `vr_flat_kick_report`
(vr_flatkick.cpp; archive/ROUND26.md, "Flat-screen front kick on MMB").

### Kick and shove strength

Both start from the shove's base numbers, the headset's: the stamina (`vr_shove_stamina_cost`, `_cost_2h` with both hands),
the push (`vr_shove_push_onehand`, `_twohand`, times `vr_flat_shove_push`), the damage (times `vr_flat_shove_damage`) and the
knockdown chance (`vr_knockdown_onehand`, `_twohand`). The kick is always a two-handed one. Since 2026-12-16 (435c0dc186: quick
shoves, heavy kicks) a flat player's blow is also multiplied by numbers of its own (`flatkick::flatScale`; Tunables > Front
Kick: Flat Screen and Shove: Flat Screen), as a headset's kick shares the kick's others:

| Times the base | Shove | Front kick |
|---|---|---|
| Stamina | 0.5 (`vr_flat_shove_scale_stamina`) | 1.5 (`vr_flat_kick_stamina`) |
| Push | 1.1 (`vr_flat_shove_scale_push`) | 1.5 (`vr_flat_kick_push`) |
| Damage | 0.5 (`vr_flat_shove_scale_damage`) | 2.5 (`vr_flat_kick_damage` 2, times `vr_flat_kick_scale_damage` 1.25) |
| Knockdown chance | 0.5 (`vr_flat_shove_scale_knockdown`) | 2 (`vr_flat_kick_knockdown` 1.75, times `vr_flat_kick_scale_knockdown` 1.1428572) |

A jumping kick's stamina, push and damage are 1.2 times those (`vr_flat_kick_jump_*`).

### Kick tuning

Debug > Reports > Show Front Kick Spot (`vr_flat_kick_debug 1`; kickspot) draws where the kick key pressed now would land,
as the game's blow decides it (`flatkick::spot`, vr_flatkick_spot.cpp, mirroring vr_melee_bash.cpp VR_FlatShove's kick and
VR_Bash_FindNow): a ball the foot's size (green a body, yellow a wall or a prop, red nothing: the foot's full extension;
looking down past the stomp's pitch, the stomp's spot, cyan on a body), the sweep's hull (white), the drawn foot's path
(blue) and the torso aim's height on its target (a white cross). Each kick prints `flatkick spot: ...` (what, how far
ahead, how high over his feet, the sweep's extent). What decides the point:

- **Height:** `torsoAim`: the nearest damageable thing within `vr_flat_kick_aim_cone` (25) degrees of the level look and
  `vr_flat_kick_aim_range` units (to its box; 0, the default: the sweep's own reach, `flatkick::sweepFar`, plus
  `vr_flat_kick_aim_margin` 4, about 53 units: kickaim2); the sweep goes at `vr_flat_kick_aim_torso` (0.6, mid torso:
  kickaim2) of its box up from its bottom (nothing there: `vr_flat_kick_aim_own` 0.55 of his own box's), held between
  10 and 50 units over his feet. The camera tilts it
  (`vr_flat_kick_tilt_share` 0.4 of the pitch, at most `_tilt_down` 20 / `_tilt_up` 8 degrees: the foot's line from the
  hip turned, down to 2 units over his feet). The drawn foot goes `vr_flat_kick_aim_up` (6) units over that height.
- **Reach and width:** the sweep is a segment across his front at that height, its middle 0.3 m ahead of his head
  (fixed, VR_FLATSHOVE_OUT) and `vr_flat_kick_sweep_side` (4) units toward the kicking leg (under the drawn foot,
  3.7 units to that side at full extension: kickaim2), 0.3 m across plus 2 units each way along, swept forward by 0.75 m times
  `vr_flat_kick_sweep_reach` (1.3) in 4 steps; a body counts when a step crosses its box grown by 6 times
  `vr_flat_kick_sweep_width` (1.15) units (a monster's model: within that plus the melee tolerance,
  `vr_hit_tolerance_melee` 2). At world scale 1.2: about 0.5 to 49 units ahead of his origin, 23 wide.
- **No body met:** the foot's path from the hip (4 under his origin) 40 units out at the aim's height plus aim_up meets a
  wall, a brush or a prop's mesh `vr_flat_kick_foot_radius` (4) short (a melee hit there); `vr_flat_kick_foot_out` (1)
  moves the drawn foot sideways only.
- **Stomp:** past `vr_flat_kick_stomp_pitch` (60) down on the ground: `_stomp_ahead` (14) units ahead, a lying body within
  `_stomp_radius` (20). Its animation (stomp2): raise (`_stomp_raise_time` 0.18 s, `_raise_ease` 2, the thigh
  `_stomp_knee` 70 deg up, the shin `_stomp_fold` 160 off it, `_raise_fwd` 0), hold at the top (`_stomp_hold_time`
  0.12), the stomp down (`_stomp_time` 0.08, eased in by `_stomp_accel` 2.5; the game's stomp lands on its contact frame),
  settle (`_stomp_settle` 0.12, the foot driven `_stomp_overshoot` 1.5 u past the target and back), recover
  (`_stomp_recover_time` 0.2). The drawn foot's target: Ahead plus `_stomp_foot_fwd`, `_stomp_foot_side` out, Foot Height
  over the surface; its turn off flat (the standing foot's pose on the ground's normal): `_stomp_top_pitch/yaw/roll`
  (25/0/0) at the top eased to `_stomp_land_pitch/yaw/roll` (0/0/0) at the contact (toes down +, toes out +, the outer
  edge up +). With `vr_flat_kick_debug` the stomp draws its foot target (cyan cross and the ground's normal) and the
  foot's axes (red toes, green left, cyan the sole's normal), and prints `flatkick stomp foot: ...` at each contact
  (the target off him, the ankle off it, the sole's tilt, pitch, roll and yaw as drawn).

kickspot's three mismatches (the aim locking on up to 96 units while the sweep reaches 49; 0.55 at a grunt's belt; the
sweep centred on his middle while the drawn foot comes from the kicking hip) are fixed by kickaim2's defaults above.
Debug > Reports > Front Kick Aim Heights (`vr_flat_kick_aim_heights`) prints, for each monster near him, where the aim
lands up its model (0.6: a grunt 62%, an enforcer 54%, an ogre 65%, a dog 74%; 0.65 went over a dog with the sweep
moved to the side).
`vr_flat_kick_spot_test` checks the spot against the game's kicks.

## The leg sweep

Crouched, the kick key (`vr_flat_key_kick`) sweeps instead of kicking (sweepkick 2026-12-01; `vr_flat_legsweep_enable`):
the sweeping leg (`vr_flat_legsweep_leg`, the right) shoots out low in front to the arc's start on its own side
(`_arc_start` 30 degrees), sweeps level across to the other side (`_arc_end` 60) a few units over the floor (`_height`),
holds and comes back under the body; the leg stretches up to `_stretch` to reach. The other foot slides back and out (it
takes the weight), the trunk leans forward and turns with the foot, both hands drop and counter-swing away from the foot,
the view dips, drops, turns a little with the foot and rolls through the middle of the sweep. As the foot reaches the
arc (impulse 113, `flatlegsweep::gameStart`) the game pays the stamina (the front kick's times `_stamina`, 1.5) and
sweeps the same arc on the server's clock (`flatlegsweep::serverFrame`, `_hit_radius` from his middle, `_hit_width`
round the leg): each monster whose lower legs it meets is met once. Its tier: what the ragdoll triggers take (the
humanoids, ogres among them) up to `_big_mass` kg (120: grunts, zombies, knights, enforcers) is swept down at
`_chance` (1); heavier up to `_max_mass` (400: mummies, death knights, ogres) at `_chance` times `_big_chance` (0.35),
toppled at `_big_strength`; nothing heavier, nothing without humanoid legs (shamblers, fiends, dogs). Swept down is the
headset leg sweep's knockdown (`foegrab::sweepDown`: its feet along the sweep, its top over the other way; the topple
and the feet's slide its numbers times `_topple`, `_feet`); a monster group's Knockdown Chance and a short stamina
lower the chance (the server's seeded stream). Every one met takes `_damage` (2). Every time, curve, place and number:
Tunables > Flatscreen > Leg Sweep. `vr_flat_legsweep_test [shots]`, `vr_flat_legsweep_report`, `vr_flat_legsweep_now`
(vr_flatlegsweep.cpp; archive/ROUND26.md, "sweepkick").
