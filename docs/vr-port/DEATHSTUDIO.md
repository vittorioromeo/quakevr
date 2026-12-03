# The Death Studio (`vr_deathstudio`)

A flat-screen ImGui window to watch and tweak the humanoids' active-ragdoll deaths (`vr_ragactive.cpp`: the muscle
fade, the pelvis pin, the headshot collapse, the stumble, the wound hold, the crawl, the cockroach's flail, the catch,
the wall slump, the ledge hang, the grab, the dismemberment, the liquids).

Code: `Quake/vr/vr_deathstudio.cpp`. The multipliers: `vr_ragactive.cpp` `deathGains` (read in one place).

## Opening

Start flat (`-flatscreenmode`), then `vr_deathstudio` in the console, **Debug > Tools > Death Studio** (next to the
Reload Studio) or **Debug > Ragdoll Tool > Death Studio**. It loads the test hall (`vrtesthall`): leave your game
first. It won't open with another ImGui tool (the Rig, Weapon, Armour or Reload Studio) or the ragdoll tool on.

## The window

- **Death**: the humanoid (the toolgun's monsters whose ragdoll is driven: the grunt, enforcer, knight, death knight,
  ogre, zombie, AD's when installed; then the armed humanoids, "Armed Grunt", "Armed Enforcer", the knights and AD's
  kinds, as the toolgun's Armed Humanoid page lists them, with a **Weapon** (the codes that kind holds; a shotgun
  first where it holds one) and **Last shots** (by `vr_agrunt_deathgun_shots_chance`, always, never: the studio's
  own, applied to the deaths at the blow and the poison's ticks), the place (open floor, wall behind, ledge behind, water behind, in deep water,
  high in the air), the cause (nail, shotgun point-blank, super shotgun, rocket, grenade, melee, headshot, limb cut,
  fall from height, burn, poison, drown), Motion (standing, or running at you: the stumble), and where the blow
  strikes: the dial (where it comes from, his front up), Height, Across, or a left click on the standing subject in the
  view (from the camera's side). **Gibs** off (the default) holds a hard blow's damage under a gib's and keeps its throw
  as the real blow's (`vr_kill_push` scaled), so a rocket's death is a ragdoll's.
- **Play**: Play (a fresh subject, then the blow, a new seed), Replay (the same seed: the same death again, with the
  settings as they are now), Seed and Random; Speed (0.1 to 1: `host_timescale`), Pause and Step (one server frame).
- **View**: the overlay, the drive's targets and the bones over the body, Log (`vr_debug_ragdoll`: each death's line);
  the camera orbits the subject: right drag orbits, middle drag pans, the wheel zooms.
- **Tweaks**: Intensity (every dying muscle), Duration (the death's timeline), Force (the blow's throw, the pin's and
  the crawl's pull), each channel's intensity (legs, torso, arms, head), then each behaviour's own settings (on/off,
  chance, strength, time: the existing `vr_ragdoll_active_*` cvars and tunables; a tunable is fixed in a release build,
  its row hidden). **Reset to Defaults**; **Save as Defaults for Review** writes the changed ones to
  `quakevr/proposed_defaults/deathstudio_<time>.cfg` (`name "value" // default "old", its row`) for the coordinator:
  nothing becomes a shipped default without his say.

An armed subject's gun (deathgun, `vr_agrunt_deathgun*`): an ordinary death keeps it in his hand a while, perhaps
firing its last shots; a sudden one (rocket, grenade, headshot or beheading, gibs, its gun arm cut) drops it at once.
The overlay says which: "gun kept dying 1.8 s, last shots 2 of 3" or "gun dropped at once".

The overlay (bottom left): the subject, the cause, the time since the blow; each behaviour lit once it ran (and when);
the four channels' strengths over the death's time (legs red, torso yellow, arms green, head cyan), the pin (grey) and
the driven joints' mean strength (magenta).

## The multipliers

| Cvar | Default | What |
|---|---|---|
| `vr_ragdoll_active_death_intensity` | 1 | times every dying muscle's strength (0..3) |
| `vr_ragdoll_active_death_duration` | 1 | times the timeline: the channels' fades, the pin's, the crawl and the cockroach's flail, the ledge hang, the writhe, the paddle and flail (0.2..5) |
| `vr_ragdoll_active_death_force` | 1 | times the blow's throw (the parts' motion as the death's drive begins), the pin's pull, the crawl's pull (0..4) |
| `vr_ragdoll_active_death_legs` / `_torso` / `_arms` / `_head` | 1 | times that channel's dying strength |

At 1 each the death is as it was (the same floats: a multiply by 1).

## Commands and the test

`vr_deathstudio [open|close|toggle|test|play [cause]|replay|shot <cause> <seconds> [speed]|place <n>|expand [0|1]|set <from|height|dist|camyaw|pitch|bones|weapon|lastshots|armed|cut> <v>|save|reset]`
(`set armed <k>`: the armed kind k's row, 0 the grunt; `set weapon <code>`; `set lastshots 0|1|2`; `set cut <n>`: the
Limb cut's cut, 0..7, 7 the head).
`shot` plays the cause, pauses that long after the blow and takes a screenshot (`deathstudio_shot: taken`).

    run.sh <tree> -ExtraArgs "-flatscreenmode" -Script "vr_deathstudio test" -QuitOn "deathstudio: [0-9]+ passed"

The test opens the window in the hall, plays every cause on the grunt (each must die into a driven ragdoll, its
behaviours listed), checks the multipliers at 1 (the legs at full at the start) and Intensity 0.5 (halved), the pause
(the server's time held), a step (one frame), slow motion (the time scale), Save for Review and Reset; then the
armed grunt with a shotgun and Last shots Always: a nail's death keeps the gun and fires a last shot, a rocket's
drops it at once.
