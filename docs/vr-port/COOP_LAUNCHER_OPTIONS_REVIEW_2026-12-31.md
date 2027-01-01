# Co-op death, grenade launcher balance and the Options audit

## 1. Co-op death

The host's **Co-op Settings > Co-op Death** applies to campaign and Survival Arena in split screen and online. See [Multiplayer](MULTIPLAYER.md#coop) for the controls. Both presets use Immediate Respawn. Changing the mode makes the preset Custom.

| Mode | On fatal damage | On wave clear | When everyone falls |
| --- | --- | --- | --- |
| Incapacitation | Fall face up and retain gear. A teammate can revive you with 15 HP. | Revive everyone still down at 15 HP with their gear. | Restart after 10 seconds. |
| Spectate | Use free flight in VR, chase or free flight on flat screen. Return on map change. | Return for the next wave with full health and fists. | Restart after 10 seconds. |
| Immediate Respawn | Respawn automatically after the death animation. | No wait for the next wave. | Play continues. |

[Damage handling](../../Quake/game/combat.cpp) intercepts lethal hits before loot drops and gibs. [The server](../../Quake/game/vr_arena_coop.cpp) checks for another participant and uses the existing player model's face-up fall. A nearby player crouches facing the torso within 64 units and 35 degrees for two uninterrupted seconds. The check uses head direction and a clear line of sight. Progress is per rescuer and does not stack. Turning away, standing or moving out of reach resets the hold. There is no bleed-out timer.

The host can load an existing campaign save during the countdown. There is no automatic save selection. Arena retains its score screen and does not support saving. The server checks clearance before standing a player up, tries nearby co-op placement and falls back to a spawn point if blocked. A body beyond a one-way drop may still be unreachable. Headset comfort, unusual maps and physical controller handling still need playtesting.

The host can enable **Downed Ragdolls** under Incapacitation. The server attaches a temporary body to the player. It takes the killing impulse and stays intact. The rescue point and orange **+ REVIVE** marker follow its resting position. Recovery, wave clear and disconnect remove the temporary body. The face-up animation is the default and serves as a fallback if ragdoll simulation is unavailable.

Regression checks include `vr_arena_test 44`, `45` and `47` (two flat seats on vrtesthall and vrarena for 47), plus `coop_revive`, `coop_revive_vr`, `coop_rules` and `arena` in [mp_test.py](../../Misc/quakevr/mp/mp_test.py).

## 2. Grenade launcher

The player's standard launcher now holds **six rounds** and fires at **690 units/s**, up from four and 600. The rocket launcher holds four. Reloading Off still draws directly from reserve. [Launch velocity](../../Quake/game/weapons.cpp) preserves hand movement, spread and the untracked lob. Damage, gravity, fuse, rate of fire, bounces and hand throws are unchanged.

At 300 units, ignoring spread, inherited motion, collisions and discrete simulation steps, a horizontal shot at gravity 800 takes 0.500 s and drops 100 units at 600. At 690 it takes 0.435 s and drops about 76 units. That is roughly **24% less drop** at that distance.

The [armed enemy](../../Quake/game/vr_armedgrunt.cpp) retains its 600-unit arc, predictor and four-round reload. Picking up an already loaded weapon preserves its rounds. The Arcane Dimensions soldier's launcher also stays at 600 even in a player's hands. Regression checks cover projectile inheritance, capacities, the shared fuse and the distinct launcher speeds. The feel of bank shots and real headset reloads still needs playtesting.

## 3. VR and flat-screen settings

The audit found two different ways to choose a desktop crosshair, three Advanced controls for the same reload rule, and standing pouch offsets exposed through different controls in Options. The changes preserve existing configuration names and separate preferences for different devices.

| Setting | What changed | What stays separate |
| --- | --- | --- |
| Crosshair | Advanced Settings > HUD and Menus > Crosshair shows controls for the active display mode. On desktop this includes Visor, Classic, Off, Visor styling and holster menu fade. Visor styling dims when unused. Reset and Changed Settings account for both underlying flat values. | The headset dot, laser, size and colour stay independent. |
| Haptics | Event Vibration and Vibration Strength work in both modes. Turning off event vibration dims its strength. | Gamepad Audio Rumble responds to sound and has its own slider. |
| Sliding | Locomotion shows one Slide row for the active input. Shared physics and stamina tunables are under Locomotion. | VR stick thresholds, headset and body controls, and desktop field-of-view effects keep their own scope. |
| Reloading | Options and Advanced Settings > Weapons > Reloading edit the same host rule. Immersion and Desktop Weapons link to it. Flat On restores the last enabled mode. | Per-weapon overrides and tutorial controls remain available. Load-point previews and magazine removal thresholds apply across weapons. |
| HUD | The flat HUD selector consistently offers Visor and Status Bar. The modern layout switch requires the modern center-ammo bar. | HUD and crosshair choices work independently. |
| Graphics | Brightness (Gamma), Contrast, Bloom, Tone Mapping and TAA display the active renderer's values. | VR and desktop settings keep their own values and ranges. TAA sharpening and bloom kernel controls are shared. |
| Ammo pouch | Holster Calibration offers drag and drop. Advanced Settings > Weapons > Holster Offsets contains the three numeric offsets. | Seated offsets remain independent. |
| Death and saves | The menu identifies single-player death and interval saves. Co-op Death covers campaign and Arena. | A revive always gives 15 HP regardless of the host's campaign respawn health. |

## Finding settings after the menu audit

Options groups first-time setup, controls, comfort, accessibility, performance and common gameplay choices. Select the collapsed Advanced Settings heading near the bottom of a page to see its shortcuts. Each page remembers whether you left it open. For example, Co-op Settings links directly to Co-op Resources. These links raise Menu Detail to Advanced if needed. Back returns to the link you followed. The menu keeps each setting's saved value and looks up old Favorites and recent edits on the new pages.

| Topic | Options | Advanced Settings |
| --- | --- | --- |
| Movement | Locomotion and Controls for VR handedness, Double-Tap Run / Walk and sliding. Keyboard, Mouse and Controller for desktop speed and sliding. Comfort, Teleport and Turning for the VR comfort preset and Ghost Hands. | Movement > Locomotion for stick response and thresholds. Movement > Desktop Camera for look limits, speed effects and third-person tuning. |
| Weapons | Weapons and Bullet Time for aiming, the weapon wheel, reloading and bullet time. | Weapons > Desktop Weapons for zoom, holsters and reload animations. Weapons > Desktop Handling for grabbing and shoving. |
| Calibration | Height and Hand Calibration, Body and Equipment, and Holster Calibration cover fit, reach and placement. | Body for shoulder and torso offsets. Flashlight for mounting. Weapons > Holster Offsets for standing and seated positions and rotations. |
| Appearance | Player Appearance for the character, voice, gear, glove colour and leather, nail colour and gloss. | Body > Appearance Details for voice pitch and motion. |
| Graphics | Display and Graphics for resolution, frame rate, FOV, comfort, scaling and common effects. Graphics Presets for overall quality. | Graphics > Display and Scaling for HDR calibration and resolution limits. Graphics > Ambient Effects for individual effects. Graphics > Surfaces for material settings. |
| HUD and audio | HUD, Haptics and Sound for tips, crosshair, player markers, vibration and volume. Voice Chat for microphone selection and testing. | HUD and Menus for HUD Details, Visor HUD Look, Crosshair and Blood Feedback. Sound > Audio and Voice Settings for desk player output, gain and distance. |
| Co-op and saves | Co-op Settings for death, friendly fire, inventory, keys and basic pickups. Saves and Autosaves for frequency and safe saving. | Co-op Resources for timers, power-ups and respawn supplies. Autosave Rules for safety thresholds and death menu delay. |

The [menu path inventory](../../Misc/quakevr/menu_paths.txt) is generated in flat mode. The in-game index uses the current mode. [Menu tests](../../Quake/vr/vr_menu_opts_test.inc) exercise the selectors, dependent rows, reset targets, mode isolation, Advanced navigation and saved shortcuts.
