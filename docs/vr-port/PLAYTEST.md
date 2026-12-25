# Playtesting in the headset

A current guide for the author and playtesters: building and installing, the controls, voice notes, what to try now and
what to do when something goes wrong. The testing tools (the mock headset, scripted motions, the test scripts and
fixtures) are in [TESTING.md](TESTING.md); what the port does is in [FEATURES.md](../FEATURES.md).

## Build and install

The quickest way: `Windows\package-quakevr.ps1 -Build` builds everything into `dist\QuakeVR` (and `dist\QuakeVR.zip`);
copy its contents into your Quake folder and run `QuakeVR.bat`. By hand:

1. Build the engine, which has the game code in it: `cmake --preset release`, then `cmake --build --preset release`, or
   `qvr build` ([BUILDING.md](../BUILDING.md#building-the-engine)). `qvr run` starts what it built.
2. Put the repository's `quakevr` folder in your Quake directory, next to `id1` (a directory junction works:
   `mklink /J <Quake>\quakevr C:\OHWorkspace\quakevr-iw\quakevr`). `hipnotic` and `rogue` are picked up
   automatically if they are installed.
3. Start the OpenXR runtime you want to use (Virtual Desktop, SteamVR or Meta's).
4. Run:

   ```
   ironwail.exe -basedir <Quake> -game quakevr
   ```

`quakevr/quakevr.cfg` turns VR on (`vr_enabled 1`). The console reports `VR: started openxr backend` or the reason
it could not start; `vr_status` prints the tracking state and `vr_restart` restarts the session (after putting the
headset on, or switching runtimes). `vr_enabled 0` is flat-screen play.

## Controls

Controller buttons are Quake keys (issue #12), so everything can be rebound from the console or Ironwail's
bindings menu (press the controller button when asked for a key), aliases included. They reuse the gamepad key
names **by controller**: the main hand (the right controller) is the gamepad's right half, the off hand (the left) its
left half. `vr_stick_swap 1` swaps only what the sticks do (the right one moves).

| Control | Main hand key | Off hand key | Default binding (main / off) |
|---|---|---|---|
| Trigger | `RTRIGGER` | `LTRIGGER` | `+attack` / `+offhandattack` |
| Grip | `RSHOULDER` | `LSHOULDER` | `+grabmain` / `+graboff` |
| A / X (primary) | `ABUTTON` | `XBUTTON` | `+jump` / unbound (no reload button in VR); held in the air with the grappling hook in: its unreel (the key still pressed) |
| B / Y (secondary) | `BBUTTON` | `YBUTTON` | `impulse 10` / `impulse 12` (ejects that hand's magazine; the next weapon only with *Weapon Cycle Mode* on); held with the grappling hook out: its reel, whatever it is bound to |
| Stick click | `RTHUMB` | `LTHUMB` | `vr_kick` / `+speed` |
| Stick | turn; up/down are `DPAD_UP`/`DPAD_DOWN` (`+moveup`/`+movedown`: swim) | move | |
| Menu button | Escape (not rebindable) | | |

Controllers without some of these: Index has no menu button, so its left B opens the menu. Vive wands use the
trackpads as sticks and their clicks as A/X, and the right menu button as B. WMR uses the trackpad clicks as A/X
and the right menu button as B. In menus both sticks navigate, A selects and B goes back. Both sticks clicked
together open and close the menu on any controller (Options > Locomotion and Controls > *Menu Button*,
`vr_menu_button`).

The defaults live in `quakevr/vr_bindings.cfg`. They are applied once (`vr_bindings_version`) on top of whatever
config was saved before, including one inherited from `id1`; Debug > Logging > *Restore Controller Bindings* applies
them again.

Useful settings:

| Cvar | Default | |
|---|---|---|
| `vr_snap_turn` | 0 | degrees per snap; 0 = smooth turning at `vr_turn_speed` |
| `vr_gunangle`, `vr_offhandpitch` | 70, 40.25 | weapon pitch relative to the controller (70: `vr_defaults.cfg`'s shipped value): Advanced Settings > Weapons > Hand/Gun Calibration (both hands at once: Options > Height and Hand Calibration > Hand Pitch) |
| `vr_world_scale` | 1.2 | |
| `vr_height_calibration`, `vr_floor_offset` | 1.646, -22 | |
| `vr_mirror` | 1 | desktop window: 0 off, 1 on (`vr_window_view`: 0 left eye, 1 left smoothed, 2 spectator, 3 both eyes, 4 right eye, 5 right smoothed) |
| `vr_deadzone` | 10 | stick deadzone, percent |
| `vr_weapon_grip_mode` | 0 | 1 = weapons stay in the hand without holding the grip (issue #31) |

## Throwing

How throws are measured, how strong they come out and how they fly: `docs/vr-port/THROWING.md` (its
section 3.4 lists the settings). `vr_debug_throw 1` prints every throw's estimate; `2` also prints how long
after the peak the release came. `developer 1` prints the spawned velocity, gravity, spin and age.

## GitHub issues

| Issue | State in this port |
|---|---|
| #31 weapons should stick to hands | `vr_weapon_grip_mode 1`: grip, let go and the weapon stays; grip again and open the hand to throw it (or holster it) |
| #53 stuck on steps | not reproduced in a quick test (walking off and back up the steps behind the start.bsp spawn, flat and mock VR): please try the E1M1 spot from the issue |
| #37 force-grabbed BSP items become solid | the game code never makes items solid, and the new engine never blocks on `SOLID_NOT_BUT_TOUCHABLE`: please confirm in the headset |
| #34 weapon knockback too strong | the rendered hand follows the weapon's firing animation: please check how it feels |
| #67 / #40 hands shaking (frame cap, after a break) | OpenVR pose-timing problems; OpenXR predicts poses for the displayed frame: please confirm |
| #64, #70, #19, #49, #52 | old engine/renderer (SteamVR keyboard, lighting, animated textures, mission-pack launch, black screen): gone with Ironwail |
| #12 missing bindings | done: the controller buttons are Quake keys (see Controls) |
| #20, #14 status bar on the hands | done: on the off hand by default (Advanced Settings > Body and Display > Status Bar for the main hand) |

## Voice notes while playing

Turn them on first: Advanced Settings > Debug > Voice Notes (Menu Detail: Developer; `vr_notes 1`, off by default).
Raise your off hand to your mouth, like a radio, and hold **Y** to talk; let go to save. "REC" and the
note's length show low in your view, and the hand buzzes as a note starts and ends. Away from your mouth
(more than about 30 cm) Y does what it always did; a note shorter than 0.8 s is taken for an accidental press
and dropped. Each note is saved in `quakevr/notes/` with a screenshot and where you were (map,
position, view, health, what each hand held). The microphone is the system's default (`vr_note_device` names another by
part of its name, `vr_note_devices` lists them). `+vr_note` records from a bound key too, and on a flat screen hold
**M**.

Each note also keeps what the workers need to find what you meant and do it again ([VOICENOTES.md](VOICENOTES.md)):
the checklist item you last had the menu's cursor on, what each hand held (weapon, clip, a prop, an enemy and where you
held it, a ragdoll's limb), the monsters within 5 m, the settings you changed this session (old -> new), and an
**instant replay**: the last 30 seconds before the note (your head and hands, the buttons, the monsters around), which
`vr_motion_play` plays back in the mock headset, with the console's lines and the frame times (hitches) of those
seconds. `vr_note_replay 0` turns the replay off, `vr_note_replay_seconds` sets its length.

To turn the notes into text (Whisper, on your PC; the model is already downloaded):

    python Misc/quakevr/transcribe_notes.py

It transcribes the new notes and writes `quakevr/notes/NOTES.md`, every note with its transcript,
context and screenshot.

## What to try now

- **The checklist:** Advanced Settings > Debug > Checklist (also the menus' corner button) lists what to test in
  the headset or on the flat screen, from `quakevr/checklist.txt`. **Test** under a line sets its scene up; then press
  **Pass** or **Fail**. Only things to judge in the game are there: other questions are on the kit's questions page.
- **What changed lately:** [ROUND30.md](ROUND30.md), newest at the end. Before 2026-12-26: [ROUND29.md](archive/ROUND29.md), [ROUND28.md](archive/ROUND28.md).
- **What the port does:** [FEATURES.md](../FEATURES.md).
- **Old saves and settings may not survive a new development build.** Start a new game when a save won't load.

Rounds 21 to 27 are in [archive/](archive/). The logs before them (`ROUND6.md` to `ROUND20.md`) were removed on
2026-10-06; to read one,
`git log --diff-filter=D -- docs/vr-port/ROUND20.md` gives the commit that removed it and `git show <commit>^:docs/vr-port/ROUND20.md`
prints it.

## If something goes wrong

**The quickest report:** the Start menu's **Quake VR UNLEASHED (diagnostics)** shortcut (or `-diagnostics`) puts
everything in `quakevr\diagnostics\<date>_<time>`, which opens when you quit:
- the console;
- the GL driver's messages;
- the OpenXR loader's and runtime's messages;
- the crash report;
- SteamVR's and Virtual Desktop's logs.

Send that folder zipped.

Add `-condebug` to the command line (or `QuakeVR.bat -condebug`): the console goes to `qconsole.log` in the Quake folder, which
is the most useful thing to send along with a description. In particular:

- **Nothing in the headset:** look for the `VR:` lines. They say which OpenXR call failed, with its result code.
  `vr_restart` retries after the headset is on or the runtime is running.
- **The picture is wrong** (double vision, wrong scale, swimming): `vr_status` output while it happens, and a
  screenshot of the desktop mirror (`vr_window_view 3` shows both eyes).
- **Hands or weapons are in the wrong place or at the wrong angle:** `vr_status` and `vr_dumpview` while holding the
  pose. Hand Pitch (Options > Height and Hand Calibration) is the first thing to adjust.
- **Fingers wrong on something held** (through it, or stuck open): `vr_debug_grasp 1` prints each grasp solve;
  `vr_grasp_dump main hand.obj` writes the drawn hand and the held model as an .obj to send. Weapons > Fingers and
  Collisions > Fit Fingers to What You Hold off shows the controller's curls alone.
- **Controls act like a gamepad's** (the left trigger jumps, a grip changes weapons): another config's bindings. The
  console names a skipped `autoexec.cfg` or `config.cfg` from outside `quakevr` (another source port's in `id1`;
  `vr_foreign_configs 1` runs them) and the start's repair (`no grab on the left controller's keys`); Debug >
  Logging > *Restore Controller Bindings* sets them by hand. Your own overrides go in `quakevr\autoexec.cfg`.
- **A crash:** the log up to the crash, and what you were doing.
- **Slower than it should be:** Advanced Settings > Debug > Profiling and Memory: the Profiler
  Panel, a CSV Capture and the Memory Log (what each shows: [BENCHMARKS.md](BENCHMARKS.md), "Profiling in the
  game"). Note the time when it felt slower and send the capture.

`vr_status` shows tracking, hand angles, hotspots and grab and two-handed state; `vr_dumpview` shows the drawn
hands, weapons and finger curls.
