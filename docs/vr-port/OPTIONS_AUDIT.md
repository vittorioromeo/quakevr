# Options audit (optaudit, 2026-11-30): every row of the merged Options

An audit only: nothing here is changed yet. A fixes worker acts on it once he approves. His notes (2026-11-30, the merged
Options menu, items 1 to 13) asked what several rows do in each mode, why Back and slider dragging misbehave, the Mods
screen's removal, and a row-by-row review: keep or remove, the right mode tag, a merge with the other mode's row, a
missing tooltip.

Evidence: each cvar's readers in the code (who reads it and whether that code runs without a headset: `flatplay::active()`,
`vrActive()`, `VR_FlatPlay` in QuakeC), and the mode tags printed by a flat run (`-flatscreenmode`, `menu_vr dump` and
`menu_vr modes`). Rows: `Misc/quakevr/menu_paths.txt` under "Options" (387 rows on 23 pages, 21 of them above Menu
Detail 0); tooltips from `vr_menu_rows.inc` and the `.help()` calls in `vr_menu_settings.inc`.

## Summary

| | Rows |
|---|---|
| Remove | 2: Mods (his item 12), Gun Distortion (it does nothing in either mode) |
| Move to Advanced Options | 7: Mouse Look, Look Strafe, Look Spring, Pixels, Show Speed, Model Warping, AA Mode |
| Retag (wrong mode today) | 27. 21 are VR-only rows tagged both: Weapon Grip, Grip Grace After Loading, Two-Handed, Shoot Yourself, Screen Tap, Quiet After Blows, Item Pickup Mode, Wrist Gadget Arm, Reset Position, FOV Reduction and the 11 Ghost Hands rows. 5 work in both modes but are dimmed on the flat screen by their page's VR tag: Speed Button, Jump Out of Water, Fade on Scripted Teleports, Soften Flickering Lights, Death View. 1 is tagged VR but flat TAA reads it too: TAA Sharpening |
| Merge with the other mode's row | 20 rows: Always Run with Default Speed; Angle Limits replaced by flat play's Look Up/Down Limit; HUD with Visor HUD; three crosshair rows into one; Brightness/Contrast with Headset Gamma/Contrast; Render Scale, Upscaling and Sharpening replacing Desktop Render Scale; TAA, Bloom and Tone Mapping with their flat rows; Reloading Mode with flat Reloading; Bullet Time Activation with the flat key; Vibration Strength with gamepad rumble |
| To check in a run | 1: Swimming (Immersive swimming may also move flat players) |
| Tooltip missing | 41: 37 of Ironwail's rows (`classic()` gives none) plus Ghost Opacity, Death Menu After, Doom's Panel Width and Place the Panel in Front. A one-line tooltip for each is in the table |

Pages one mode uses, whose page tag is right: the calibration pages (Height and Hand, Body and Equipment, Holster
Calibration, Seated Play, Body Calibration, Seated Holsters): VR. Keyboard, Mouse and Controller: flat. Gameplay,
Gameplay Presets, Saves, Player Appearance (except the Ghost Hands rows), Voice Chat, Blood Feedback, Ranger Head: both.
The Doom page is tagged both but needs the wrist gadget or the floating panel: VR (its link row on HUD, Haptics and Sound
too).

Missing from Options altogether: flatscreen play's own main settings (Visor HUD, Visor Crosshair, Desktop Status Bar,
Reloading, Look Up/Down Limit, Flat TAA, Flat Bloom) are only in Advanced Options (Movement > Locomotion > Desktop Screen
Play, Graphics > Post-processing). Most of the merges below bring them into Options as the flat half of a row the headset
already has.

## His questions

### 3. Always Run: Vanilla and QuakeSpasm

Ironwail's row (menu.c `M_Options_Adjust`, OPT_ALWAYSRUN) sets three cvars:

- **QuakeSpasm**: `cl_alwaysrun 1`, forward/back speed 200. Every move runs (forward, back, strafe, swim up and down,
  and keyboard turning: `cl_input.c` applies the run multiplier to all of them while `cl_alwaysrun` is set), and holding
  the run key walks.
- **Vanilla**: `cl_alwaysrun 0`, forward/back speed 400: the old Quake trick. Only forward and back are fast; strafing
  stays at walking speed (350); the run key does nothing (twice 400 is past the 320 cap) and you can never walk.
- **Off**: `cl_alwaysrun 0`, speeds 200: walk; hold the run key to run.

`cl_alwaysrun` is also the headset's Default Speed (Locomotion and Controls, `vr_input.cpp`: the stick walks or runs
by it). So the two rows set the same cvar. Proposal: one Run/Walk row in both modes and no Vanilla choice (QuakeSpasm's
behaviour is the useful one).

### 4. Angle Limits

It sets how far you can look up and down: Classic is `cl_minpitch -70`, `cl_maxpitch 80` (70 up, 80 down, Quake's), Full
is plus or minus 90. Flatscreen play then clamps the pitch again to `vr_flat_pitch_up` / `vr_flat_pitch_down` (85 and 85;
`vr_flatplay.cpp` pitchClamp, after every look input in `cl_main.c`). So in flat play Full gives plus or minus 85 and
Classic 70 up / 80 down. In the headset it does nothing: the head's pitch is the headset's (only the keyboard look keys
pass through `cl_maxpitch`). Proposal: replace it with flat play's Look Up Limit and Look Down Limit rows (Advanced only
today) as the one place for the limit; flat-only.

### 5. Weapons and Bullet Time on the flat screen

All nine rows are tagged both today (no tag; the page inherits both). What each does without a headset:

| Row | On the flat screen | Proposed tag |
|---|---|---|
| Weapon Grip | Nothing. Flat hands always report the grip held (`vr_client.cpp` gripping), so Hold and Sticky never let go by themselves; flat play lets go with its own keys (G, swaps). | VR |
| Grip Grace After Loading | Nothing, for the same reason (it only counts while the grip is released). | VR |
| Two-Handed | Off stops flat play's two-handed holds too (`vr_twohand.cpp` apply returns at once). Basic and Virtual Stock: flat play's grip comes from its own stances. | VR, with flat play always on its own rules (a code change: decision for him) |
| Reloading Mode | Nothing: flat play reloads by `vr_flat_reload` (`vr_util.qc` VRIsWeaponReloadingEnabled). | VR; merge with flat's Reloading (On/Off) as the row's flat half |
| Shoot Yourself | Nothing: switched off for flat players in code (`vr_selfshot.qc`, `vr_selfshot.cpp`). | VR |
| Activation | Nothing: the gadget tap or a stick press. Flat starts bullet time with its key (`vr_flat_key_bullettime`, Z). | VR; show the flat key as its flat half |
| Meter Refill | Yes: a game rule. | both (as now) |
| Screen Tap | Nothing: the gadget's screen tap (`vr_bullettime.cpp`). | VR |
| Quiet After Blows | Nothing: it mutes the gadget tap after a melee blow. | VR |

### 6. Item Collection on the flat screen

Mostly not. Flat play always takes a box you grab with E at once (Auto-Collect at least, whatever is saved: `vr_carry.qc`
VR_Carry_AutoCollect) and always takes items you walk over (`items.qc`: the walk-over skip is for headset players only).
The only flat effect: Vanilla (`vr_carry 0`) also stops E from picking up boxes, though walking over them still takes them.
Backpacks Too does apply to flat play: with it, a backpack grabbed with E is taken at once. Proposal: Item Pickup Mode
VR-only, Backpacks Too both.

### 7. Body and Flashlight on the flat screen

| Row | On the flat screen | Proposed tag |
|---|---|---|
| Body Type | Yes: flat play draws the body (arms, torso, legs; `vr_view_body.cpp` rides it on the flat view). | both |
| Wrist Gadget Arm | Nothing: the gadget is never drawn without a headset (`gadget::active` needs `vrActive`). | VR |
| Leaning Detection | Already VR (by its cvar). | VR |
| Reset Position | Nothing (`vr_recenter`: puts the body back under the headset). | VR |
| Flashlight | Yes: Off removes it; any other value is worn on the head in flat play, F switches it (`vr_flashlight.cpp` headMode). | both |
| Flashlight Side | Yes: which temple the head lamp is worn at. | both |

### 8. Ghost Hands

The ghost shows where your real controller is when the drawn hand is held back (by a wall, a two-handed grip, a
weapon's weight). Flat play has no real hand to show: its hands are posed by the game, so a ghost there could only
show a posing difference. Mark all 11 rows VR-only (and, in code, draw no ghost while flat play is on; `setupGhostHands`
does not check for it today). The rest of Player Appearance (gloves, skin, nails, plates, pauldrons, voice, the
ranger's head) shows in flat play: both.

### 9. HUD, Haptics and Sound

**Vibration Strength and the gamepad.** No: only the OpenXR backend reads `vr_haptics_strength`
(`vr_backend_openxr_actions.cpp` haptic). A gamepad's rumble is Ironwail's own (`in_sdl.c`): it plays the game's sound
volume as rumble, scaled by `joy_rumble` (Controller screen, 0.3), and the game's haptic events (shots, holsters,
impacts) never reach the pad. Proposal: route the haptic events to the pad on the flat screen too, scaled by one
Vibration Strength row for both modes, and replace Ironwail's sound-driven `joy_rumble` (or keep it as a choice on the
Controller screen).

**HUD rows that conflict with flat play's visor HUD and crosshair** (flat play's defaults: `vr_flat_visor 1`,
`vr_flat_xhair 1`):

| Row | With the visor on | Proposal |
|---|---|---|
| HUD (vr_hud_mode) | Headset only (the wrist gadget, or the status bar on a hand). Tagged both today. | VR. Its flat half: Visor HUD / Status Bar (`vr_flat_visor`, `vr_flat_hud`) |
| Crosshair (vr_crosshair) | The dot or laser is drawn in flat play too (`crosshair::queueFlat`), on top of the visor crosshair. | One Crosshair row: in VR Off/Dot/Laser; on the flat screen Visor/Classic/Off (`vr_flat_xhair`, `crosshair`), with the 3D dot/laser as extra choices |
| Desktop Crosshair (crosshair) | Not drawn (`gl_screen.c`: the visor crosshair replaces it) unless the visor crosshair is off. | Merged into Crosshair |
| HUD Layout (hudstyle), HUD Alpha, HUD Detail (viewsize) | The status bar is not drawn (`sbar.c` VR_VisorOn); only the scoreboard's backing uses HUD Alpha. | Dim them while the visor is on (shown when Visor HUD is Status Bar) |
| Center Text BG | Centre prints go to the visor's own popup panel (`vr_flat_visor_centerprint`). | Dim while that panel is on |
| Show Speed / Time / FPS | Still drawn, over the screen, where the visor's panels may sit. Not checked for overlap. | Keep (Show Speed: Advanced) |

### 10. Display and Graphics

**Gun Distortion** (`cl_gun_fovscale`) moves Quake's classic gun model (`cl.viewent`) so it doesn't stretch at fields of
view over 90 (`r_alias.c`). Quake VR never draws that model while it has hands, in a headset or in flat play
(`VR_HideViewModel`: the hands' state is valid in both). It does nothing: remove it.

**Render scale, upscaling and sharpening on the flat screen.** Today the flat window's 3D view has only Ironwail's
`r_scale` (Desktop Render Scale): a whole-number divisor (1/2, 1/3, 1/4 of the window, `vid.maxscale`), scaled back up
in the post-process pass (`gl_rmain.c` R_WarpScaleView). That gives a pixelated look; it is not a quality/speed
setting. Quake VR's own rows only drive the headset's eyes: Render Scale sizes the eye images (`vr_dynres.cpp`,
`vr_stereo.cpp`), and Upscaling and Sharpening run FSR 1 or NIS in `vr_upscale.cpp` on each eye, within the lens circle.

The pieces needed for the window are already there. The post-process pass knows a view drawn into part of a bigger
target (`VR_PostProcessView`, dynamic resolution's drawn and allocated sizes). Flat TAA already renders the window's
view in its own scene target at `r_scale`'s size (`vr_temporal.cpp` VR_FlatRenderView). And `upscale::resample` takes a
source, a size and a target. Plan:

1. A flat value for Render Scale (`vr_flat_render_scale`, 0.5 to 1.5; a desk GPU's budget differs from the headset's),
   shown by the one Render Scale row on the flat screen. The window's scene target is drawn at that fraction of the
   window (in place of `r_refdef.scale`'s whole-number divisor), allocated once at the largest scale.
2. Upscaling (Bilinear / FSR / NIS) and Sharpening resample it into the window with the existing `upscale::resample`,
   its lens circle set to cover the whole window (no lens on a monitor), before the 2D and the visor (as flat TAA's
   resolve already sits). Above 1.0 it is supersampling, brought down by the same pass.
3. Dynamic Resolution can drive the flat scale from the window's GPU time against the frame rate limit, later.
4. Then retire Desktop Render Scale: `r_scale` stays a console cvar for the chunky look (or becomes an Upscaling
   choice, "Nearest (pixelated)"). Render Scale, Upscaling and Sharpening become both-mode rows.

Related merges on this page: Temporal Antialiasing (`vr_taa`) and Flat: TAA (`vr_flat_taa`); Bloom (`vr_bloom`) and
Flat: Bloom (`vr_flat_bloom`); Tone Mapping (`vr_tonemap`) and `vr_flat_tonemap` (console only); Brightness/Contrast
(`gamma`, `contrast`) and Headset Gamma/Contrast. Each is one row whose value is the active mode's. TAA Sharpening is
already shared: flat TAA reads `vr_taa_sharpen` too, so it is both, not VR. FOV Reduction is the headset's only (it
narrows the eye images) and is tagged both today.

## 2. Back from Key Setup and Controller Bindings

Ironwail's screens return by `M_Menu_Options_f` (menu.c: the Key Setup's Escape, and the shared Back of the Display,
Controller and other option screens). Since menumerge that calls `VR_Menu_Open` -> `openFromAnywhere(PageMain)`
(vr_menu.cpp), which always opens the Options root, not the page the screen was opened from (Keyboard, Mouse and
Controller). Because `m_state` is then Ironwail's screen and not the VR menu, `navEnterFrom` also resets the nav stack
and puts that screen at its bottom, so a second Back from Options probably reopens Key Setup instead of going to the
main menu (from reading the code; not run).

Controller Bindings (OPT_CTRLBIND) calls `VR_BindSetup_Open`. Without a controller (no gamepad on the flat screen) it
opens Key Setup instead (`vr_bindsetup.cpp`), which is the same Back as above. With one, the screen keeps
`scr().from = m_vr` and its Back calls `menuui::openMenu(m_vr)`. `openMenu` has no case for `m_vr`, so its default
opens the main menu (`vr_menuui.cpp`).

The nav stack has a way back already, used by Ironwail's Levels screen (`VR_NavJump` / `VR_NavBack`). A fix would push
the page before leaving for one of Ironwail's screens and make their Back (and the bind setup's) return through it.

## 11. Dragging sliders with the mouse

VR rows (`Item::Slider`) drag: K_MOUSE1 on the bar sets `sliderGrab`, and `VR_Menu_Mousemove` follows it
(`vr_menu.cpp`). Ironwail's rows (`Item::Classic`: Mouse Speed, Brightness, Contrast, Field Of View, Menu and HUD Scale,
HUD Alpha, Menu Background Alpha, Console Alpha, Screen Flashes...) take K_MOUSE1 as `change(item, 1)`, which is
`M_Options_Adjust(id, +1)`: one step forward per click, with no bar position and no drag. The bars come from menu.c's
drawing, and `Item::Classic` has no min, max or step for the row to set a value from the mouse's x. A fix needs each
classic slider's range (menu.c's `M_Options_DrawItem` knows it for drawing) exposed to the VR row, or the classic
sliders replaced by plain `slider()` rows on their cvars (`sensitivity`, `gamma`, `contrast`, `fov`,
`scr_conscale`/`scr_menuscale`..., `scr_sbaralpha`, `scr_menubgalpha`, `scr_conalpha`, `gl_cshiftpercent`).

## 12. Removing the Mods screen

- Its rows: Options' `classic("OPT_MODS")` (vr_menu_settings.inc pageMain) and the main menu's MAIN_MODS row
  (vr/iw/menu_main.c, shown only with `vr_menu_main_mods`), with that cvar, its Advanced row ("Mods on the Main Menu",
  vr_menu_rows.inc / vr_menu_pages.inc) and `VR_MenuMainShowsMods` (vr_menu.cpp, vr_api.h).
- The screen: menu.c's mods list (`modsmenu`, `M_Menu_Mods_f`, `M_Menu_ModInfo_f`, `m_mods`/`m_modinfo` in menu.h and
  their draw/key/mouse cases, the `menu_mods` command), OPT_MODS in OPTIONS_LIST and its cases; vr_menuui.cpp's
  `openMenu` m_mods case and the m_modinfo Back mapping. The `game` command and the mod list it reads (common.c) stay:
  the campaigns (hipnotic, rogue, AD...) are played through them.
- After: regenerate `Misc/quakevr/menu_paths.txt` (its "Options > Mods" line), run `vr_menu_path_check` on the
  calibration map (no `{menu:...}` names Mods today) and update MENUS.md's tree ("More: Mods ..., Console ...").

## 1. The sidebar's Options button icon

Not part of this audit's scope (a cog icon for the corner's Options button, `vr_menuui.cpp`): for the fixes worker.

## 13. Every row

Columns: **Now** the mode tag the game gives the row today (flat run, `menu_vr modes`); **Do** the proposal (blank:
keep as is); **Mode** the right tag where it differs; **Both / merge** the other mode's counterpart; **Tooltip** "ok" or
the proposed one-liner; **Why** in short. Rows above Menu Detail 0 are marked. Link rows to sub-pages (Seated Play, Blood
Feedback, Ranger Head, Doom, Voice Chat, the pages of Options) are not listed. Each sub-page has its own table.

Counts: remove 2, move to Advanced 7, retag 27, merge 20, to check 1, tooltips missing 41
| Mods | - | both | remove |  |  | ok | His item 12: no mod support after the QuakeC removal (see Mods). |
| Console | - | both |  |  |  | ok |  |
| Reset All to Defaults | - | both |  |  |  | ok |  |
| Reset Controls and Every Setting | - | both |  |  |  | ok | Ironwail's full reset; asks first. |

### Options - Height and Hand Calibration

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Height | vr_height_calibration | vr |  |  |  | ok |  |
| Set Height Now | - | vr |  |  |  | ok |  |
| World Scale | vr_world_scale | vr |  |  |  | ok |  |
| Floor Offset | vr_floor_offset | vr |  |  |  | ok |  |
| Show Controller | vr_show_controller | vr |  |  |  | ok |  |
| Hand Forward | vr_menu_hands_x | vr |  |  |  | ok |  |
| Hand Inward | vr_menu_hands_y | vr |  |  |  | ok |  |
| Hand Up | vr_menu_hands_z | vr |  |  |  | ok |  |
| Hand Pitch | vr_menu_hands_pitch | vr |  |  |  | ok |  |
| Hand Yaw | vr_menu_hands_yaw | vr |  |  |  | ok |  |
| Hand Roll | vr_menu_hands_roll | vr |  |  |  | ok |  |
| Reset Hand Offsets | - | vr |  |  |  | ok |  |
| Reset This Page | - | vr |  |  |  | ok |  |

### Options - Body and Equipment

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Height | vr_height_calibration | vr |  |  |  | ok |  |
| Legs Fit Your Height | vr_body_leg_fit | vr |  |  |  | ok |  |
| Gear Fits Your Body | vr_body_gear_fit | vr |  |  |  | ok |  |
| Shoulders Back | vr_body_tweak_shoulders_back | vr |  |  |  | ok |  |
| Shoulders Out | vr_body_tweak_shoulders_out | vr |  |  |  | ok |  |
| Shoulders Up | vr_body_tweak_shoulders_up | vr |  |  |  | ok |  |
| Torso Back | vr_body_torso_back | vr |  |  |  | ok |  |
| Belt Height | vr_body_belt_up | vr |  |  |  | ok |  |
| Flashlight Forward | vr_flashlight_forward | vr |  |  |  | ok |  |
| Flashlight Out | vr_flashlight_out | vr |  |  |  | ok |  |
| Flashlight Up | vr_flashlight_up | vr |  |  |  | ok |  |
| Ammo Pouch Forward | vr_ammo_pouch_x | vr |  |  |  | ok |  |
| Ammo Pouch Right | vr_ammo_pouch_y | vr |  |  |  | ok |  |
| Ammo Pouch Up | vr_ammo_pouch_z | vr |  |  |  | ok |  |
| Ammo Pouch Size | vr_ammo_pouch_scale | vr |  |  |  | ok |  |
| Ammo Counter | vr_ammo_pouch_counter | vr |  |  |  | ok |  |
| Shells Shown in the Pouch | vr_ammo_pouch_shells_max | vr |  |  |  | ok |  |
| Magazines Shown in the Pouch | vr_ammo_pouch_mags_max | vr |  |  |  | ok |  |
| Reset Body and Equipment | - | vr |  |  |  | ok |  |
| Reset This Page | - | vr |  |  |  | ok |  |

### Holster Calibration

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Holster Setup (drag and drop) | - | vr |  |  |  | ok |  |
| Hip Holsters Forward | vr_menu_holster_hip_x | vr |  |  |  | ok |  |
| Hip Holsters Inward | vr_menu_holster_hip_y | vr |  |  |  | ok |  |
| Hip Holsters Up | vr_menu_holster_hip_z | vr |  |  |  | ok |  |
| Chest Holsters Forward | vr_menu_holster_chest_x | vr |  |  |  | ok |  |
| Chest Holsters Inward | vr_menu_holster_chest_y | vr |  |  |  | ok |  |
| Chest Holsters Up | vr_menu_holster_chest_z | vr |  |  |  | ok |  |
| Back Holsters Forward | vr_menu_holster_back_x | vr |  |  |  | ok |  |
| Back Holsters Inward | vr_menu_holster_back_y | vr |  |  |  | ok |  |
| Back Holsters Up | vr_menu_holster_back_z | vr |  |  |  | ok |  |
| Ammo Pouch Forward | vr_menu_holster_pouch_x | vr |  |  |  | ok |  |
| Ammo Pouch Right | vr_menu_holster_pouch_y | vr |  |  |  | ok |  |
| Ammo Pouch Up | vr_menu_holster_pouch_z | vr |  |  |  | ok |  |
| Reset Holsters | - | vr |  |  |  | ok |  |
| Shoulder Holster Weapons | vr_holster_weapons_draw_shoulder | vr |  |  |  | ok |  |
| Reset This Page | - | vr |  |  |  | ok |  |

### Options - Locomotion and Controls

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Move Towards | vr_menu_move_towards | vr |  |  |  | ok |  |
| Default Speed | cl_alwaysrun | vr | merge | both | Same cvar as Keyboard's Always Run (cl_alwaysrun): one row, both modes | ok | cl_alwaysrun is read by cl_input.c for keys too. |
| Speed Button | vr_sprint_toggle | vr | retag | both |  | ok | vr_sprint_toggle also makes the flat +speed key a toggle (VR_SpeedButton, cl_input.c). |
| Double-Tap for Other Speed | vr_move_doubletap | vr |  |  |  | ok |  |
| Stick Deadzone | vr_deadzone | vr |  |  |  | ok |  |
| Stick Response Curve | vr_move_curve | vr |  |  |  | ok |  |
| Walk Into Run | vr_move_autorun | vr |  |  |  | ok |  |
| Swap Stick Functions | vr_stick_swap | vr |  |  |  | ok |  |
| Swap Face Buttons | vr_button_swap | vr |  |  |  | ok |  |
| Swimming | vr_swim | vr | check | both? |  | ok | Immersive swimming is server physics (vr_physics_water.cpp strokingMove); flat has its own swim pose. Verify in flat. |
| Jump Out of Water | vr_water_jump | vr | retag | both |  | ok | Game logic (vr_pmove.cpp, client.qc): flat players too. |
| Menu Button | vr_menu_button | vr |  |  |  | ok |  |
| Controller Bindings | - | vr |  |  |  | ok |  |
| Reset This Page | - | vr |  |  |  | ok |  |

### Options - Keyboard, Mouse and Controller

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Key Setup | - | flat |  |  |  | ok |  |
| Always Run | - | flat | merge | both | With Default Speed; drop Vanilla | ok | Vanilla only differs for keys (Q3); one Run/Walk row serves both modes. |
| Mouse Speed | - | flat |  |  |  | ok |  |
| Invert Mouse | - | flat |  |  |  | ok |  |
| Mouse Look | - | flat | move-adv |  |  | ok | Off makes the mouse walk you: no use in flatscreen play. |
| Look Strafe | - | flat | move-adv |  |  | ok | Only with Mouse Look off and the +mlook key held: niche. |
| Look Spring | - | flat | move-adv |  |  | ok | Only with Mouse Look off and the +mlook key held: niche. |
| Angle Limits | - | flat | merge |  | Replace with flat play's Look Up/Down Limit (vr_flat_pitch_up/down) | ok | Flat play clamps to +-85 on top of it (Q4); the headset ignores both. |
| Controller | - | flat |  |  |  | ok |  |
| Controller Bindings | - | flat |  |  | Same screen as Locomotion's Controller Bindings | ok | Back goes to Options root (Q2). |

### Options - Comfort, Teleport and Turning

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Vignette | vr_comfort_vignette | vr |  |  |  | ok |  |
| Vignette Strength | vr_comfort_vignette_strength | vr |  |  |  | ok |  |
| Fade on Scripted Teleports | vr_comfort_teleport_fade | vr | retag | both |  | ok | Not headset-only: the fade, the light styles and the death view (vr_flatplay.cpp) work on the flat screen too. |
| Soften Flickering Lights | vr_lightstyle_comfort | vr | retag | both |  | ok | Not headset-only: the fade, the light styles and the death view (vr_flatplay.cpp) work on the flat screen too. |
| Death View | vr_death_view | vr | retag | both |  | ok | Not headset-only: the fade, the light styles and the death view (vr_flatplay.cpp) work on the flat screen too. |
| Teleport | vr_teleport_enabled | vr |  |  |  | ok |  |
| Teleport Range | vr_teleport_range | vr |  |  |  | ok |  |
| Turning Mode | vr_menu_turning | vr |  |  |  | ok |  |
| Turn Speed | vr_turn_speed | vr |  |  |  | ok |  |
| Reset This Page | - | vr |  |  |  | ok |  |

### Options - Weapons and Bullet Time

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Weapon Grip | vr_weapon_grip_mode | both | retag | vr |  | ok | Flat hands always report the grip held (vr_client.cpp gripping): Hold and Sticky behave the same there. |
| Grip Grace After Loading | vr_weapon_load_grace | both | retag | vr |  | ok | Flat hands always report the grip held (vr_client.cpp gripping): Hold and Sticky behave the same there. |
| Two-Handed | vr_2h_mode | both | retag | vr | Flat should ignore Off (decision) | ok | Today Off also stops flat play's two-handed holds (vr_twohand.cpp apply); Virtual Stock is a headset idea. |
| Reloading Mode | vr_reload_mode | both | merge | vr | Flat counterpart: Reloading (vr_flat_reload, Advanced only) | ok | Flat ignores it (vr_util.qc VRIsWeaponReloadingEnabled uses vr_flat_reload). |
| Shoot Yourself | vr_selfshot | both | retag | vr |  | ok | Off for flat players in code (vr_selfshot.qc, vr_selfshot.cpp). |
| Activation | vr_menu_bullettime | both | merge | vr | Flat counterpart: the bullet time key (vr_flat_key_bullettime, Z) | ok | Gadget tap or stick press: no flat meaning. |
| Meter Refill | vr_bullettime_meter_mode | both |  |  |  | ok | Game rule. |
| Screen Tap | vr_bullettime_tap_gesture | both | retag | vr |  | ok | The wrist gadget's screen tap (vr_bullettime.cpp): headset only. |
| Quiet After Blows | vr_bullettime_tap_blow_quiet | both | retag | vr |  | ok | The wrist gadget's screen tap (vr_bullettime.cpp): headset only. |
| Reset This Page | - | both |  |  |  | ok |  |

### Options - Gameplay

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Replace All Humanoids | vr_agrunt_repl | both |  |  |  | ok |  |
| Enemy Weapon Drops | vr_enemy_drops | both |  |  |  | ok |  |
| Dead Enemies' Weapons | vr_enemy_held_drops | both |  |  |  | ok |  |
| Enemy Shoves | vr_enemy_shove | both |  |  |  | ok |  |
| Melee Arc | vr_enemy_melee_arc | both |  |  |  | ok |  |
| Knockdowns | vr_knockdown | both |  |  |  | ok |  |
| Holding Enemies | vr_foegrab | both |  |  |  | ok |  |
| Embedded Blades | vr_embed | both |  |  |  | ok |  |
| Blade Hold Strength | vr_embed_hold_strength | both |  |  |  | ok |  |
| Parry | vr_parry | both |  |  |  | ok |  |
| Bash | vr_bash | both |  |  |  | ok |  |
| Parry Stamina | vr_parry_stamina | both |  |  |  | ok |  |
| Slower When Tired | vr_stamina_speed | both |  |  |  | ok |  |
| Melee Bloodlust | vr_melee_bloodlust | both |  |  |  | ok |  |
| Bullet Time | vr_bullettime_enabled | both |  |  |  | ok |  |
| Gore | vr_gore | both |  |  |  | ok |  |
| New Each Time | vr_fresh_map_seeds | both |  |  |  | ok |  |
| Arena In Any Map | vr_arena | both |  |  |  | ok |  |
| Reset This Page | - | both |  |  |  | ok |  |

### Gameplay Presets

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Classic | - | both |  |  |  | ok |  |
| Light | - | both |  |  |  | ok |  |
| Unleashed (as shipped) | - | both |  |  |  | ok |  |
| My Settings | - | both |  |  |  | ok |  |
| Save as My Settings | - | both |  |  |  | ok |  |

### Options - Item Collection

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Item Pickup Mode | vr_menu_pickup_mode | both | retag | vr |  | ok | Flat forces Auto-Collect for E and always takes by touch (vr_carry.qc, items.qc); only Vanilla's no-E changes flat. |
| Backpacks Too | vr_carry_autocollect | both |  |  |  | ok | Mode 2 also auto-collects a backpack taken with E on the flat screen. |
| Reset This Page | - | both |  |  |  | ok |  |

### Options - Body and Flashlight

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Body Type | vr_body_mode | both |  |  |  | ok | The body is drawn in flat play too (vr_view_body.cpp). |
| Wrist Gadget Arm | vr_gadget_arm | both | retag | vr |  | ok | The gadget is never drawn on the flat screen (gadget::active needs a headset). |
| Leaning Detection | vr_lean_detect | vr |  |  |  | ok |  |
| Reset Position | - | both | retag | vr |  | ok | vr_recenter: puts the body under the headset. |
| Flashlight | vr_flashlight | both |  |  |  | ok | Flat wears it on the head (headMode); Off removes it, Side picks the temple. |
| Flashlight Side | vr_flashlight_side | both |  |  |  | ok | Flat wears it on the head (headMode); Off removes it, Side picks the temple. |
| Reset This Page | - | both |  |  |  | ok |  |

### Options - Player Appearance

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Body Shape | vr_body_build | both |  |  |  | ok |  |
| Skin Tone | vr_skin_tone | both |  |  |  | ok |  |
| Bracers | vr_body_bracers | both |  |  |  | ok |  |
| Hand Shape | vr_hand_shape | both |  |  |  | ok |  |
| Voice | vr_voice | both |  |  |  | ok |  |
| Voice Pitch | vr_voice_pitch | both |  |  |  | ok |  |
| Voice Formants | vr_voice_formant | both |  |  |  | ok |  |
| Hear Voice | - | both |  |  |  | ok |  |
| Gloves | vr_gloves | both |  |  |  | ok |  |
| Glove Hue | vr_glove_hue | both |  |  |  | ok |  |
| Glove Saturation | vr_glove_saturation | both |  |  |  | ok |  |
| Glove Lightness | vr_glove_lightness | both |  |  |  | ok |  |
| Glove Thickness | vr_glove_thickness | both |  |  |  | ok |  |
| Worn Leather | vr_glove_paint | both |  |  |  | ok |  |
| Quake-Style Leather | vr_glove_retro | both |  |  |  | ok |  |
| Leather Relief | vr_glove_relief | both |  |  |  | ok |  |
| Painted Nails | vr_nails | both |  |  |  | ok |  |
| Nail Hue | vr_nail_hue | both |  |  |  | ok |  |
| Nail Saturation | vr_nail_saturation | both |  |  |  | ok |  |
| Nail Lightness | vr_nail_lightness | both |  |  |  | ok |  |
| Nail Gloss | vr_nail_gloss | both |  |  |  | ok |  |
| Randomize | - | both |  |  |  | ok |  |
| Armour Plates | vr_player_plates | both |  |  |  | ok |  |
| Plates Appear Over | vr_player_plates_morph_time | both |  |  |  | ok |  |
| Pauldrons | vr_body_pauldrons | both |  |  |  | ok |  |
| Pauldron Style | vr_body_pauldron_style | both |  |  |  | ok |  |
| Pauldron Size | vr_body_pauldron_size | both |  |  |  | ok |  |
| Ghost Hands | vr_ghost_hands | both | retag | vr |  | ok | Shows where the real controller is when the drawn hand is held back: no real hand on the flat screen. |
| Ghost Which Hands | vr_ghost_hands_which | both | retag | vr |  | ok | Shows where the real controller is when the drawn hand is held back: no real hand on the flat screen. |
| Ghost Opacity | vr_ghost_hands_alpha | both | retag | vr |  | MISSING: How solid the ghost hand looks (0.05: nearly invisible; 1: solid). | Shows where the real controller is when the drawn hand is held back: no real hand on the flat screen. |
| Ghost Lightness | vr_ghost_hands_lightness | both | retag | vr |  | ok | Shows where the real controller is when the drawn hand is held back: no real hand on the flat screen. |
| Ghost Tint | vr_ghost_hands_tint | both | retag | vr |  | ok | Shows where the real controller is when the drawn hand is held back: no real hand on the flat screen. |
| Ghost Hidden Within | vr_ghost_hands_fade_from | both | retag | vr |  | ok | Shows where the real controller is when the drawn hand is held back: no real hand on the flat screen. |
| Ghost Fade-In Range | vr_ghost_hands_fade_range | both | retag | vr |  | ok | Shows where the real controller is when the drawn hand is held back: no real hand on the flat screen. |
| No Ghost from Recoil | vr_ghost_hands_ignore_recoil | both | retag | vr |  | ok | Shows where the real controller is when the drawn hand is held back: no real hand on the flat screen. |
| No Ghost Holding Bodies | vr_ghost_hands_ignore_bodies | both | retag | vr |  | ok | Shows where the real controller is when the drawn hand is held back: no real hand on the flat screen. |
| No Ghost Climbing | vr_ghost_hands_ignore_climb | both | retag | vr |  | ok | Shows where the real controller is when the drawn hand is held back: no real hand on the flat screen. |
| No Ghost on Stuck Blades | vr_ghost_hands_ignore_embed | both | retag | vr |  | ok | Shows where the real controller is when the drawn hand is held back: no real hand on the flat screen. |
| Reset This Page | - | both |  |  |  | ok |  |

### Options - HUD, Haptics and Sound

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| HUD | vr_hud_mode | both | merge | vr | Flat counterpart: Visor HUD (vr_flat_visor) / Desktop Status Bar | ok | Wrist gadget or a hand's status bar: headset only (vr_gadget.cpp). |
| Crosshair | vr_crosshair | both | merge |  | With Desktop Crosshair and Visor Crosshair (vr_flat_xhair) | ok | The dot/laser is also drawn in flat play (crosshair::queueFlat); three crosshair rows today. |
| Player Markers | vr_coop_markers | both |  |  |  | ok |  |
| Players Behind Walls | vr_coop_markers_hidden | both |  |  |  | ok |  |
| Player Effects Hue | vr_player_hue | both |  |  |  | ok |  |
| Menu and HUD Scale | - | flat |  |  |  | MISSING: How big the menus, the console, the status bar and the crosshair are drawn on the screen. |  |
| Pixels | - | flat | move-adv |  |  | MISSING: Square pixels, or 5:6 tall ones as Quake's 320x200 screens had (menus and HUD only). | Niche Ironwail extras. |
| Menu Mouse | - | flat |  |  |  | MISSING: Whether the mouse moves a pointer in the menus, and whether it clicks as it moves over items. |  |
| HUD Layout | - | flat |  |  | Dim while the visor HUD is on | MISSING: The status bar's layout when the visor HUD is off: Classic, Modern or Quake Champions style. | The visor replaces the status bar (sbar.c VR_VisorOn): no effect with it on (default). |
| HUD Alpha | - | flat |  |  | Dim while the visor HUD is on | MISSING: How see-through the status bar's backing is (visor HUD off; the scoreboard always). | The visor replaces the status bar (sbar.c VR_VisorOn): no effect with it on (default). |
| HUD Detail | - | flat |  |  | Dim while the visor HUD is on | MISSING: How much of the status bar shows (visor HUD off): all of it, the bottom line only, or none. | The visor replaces the status bar (sbar.c VR_VisorOn): no effect with it on (default). |
| Desktop Crosshair | - | flat | merge |  | Into one Crosshair row | MISSING: Quake's crosshair character on the screen (when the visor crosshair is off). | Not drawn while the visor crosshair is on (gl_screen.c VR_FlatXhairOn). |
| Show Speed | - | flat | move-adv |  |  | MISSING: Your speed, under the crosshair. | Niche Ironwail extras. |
| Show Time | - | flat |  |  |  | MISSING: The level's clock in a corner. |  |
| Show FPS | - | flat |  |  |  | MISSING: Frames per second in a corner. |  |
| Menu Background | - | flat |  |  |  | MISSING: What is behind a menu: the game dimmed, blurred, or nothing. |  |
| Menu Background Alpha | - | flat |  |  |  | MISSING: How strongly the game behind a menu is dimmed. |  |
| Center Text BG | - | flat |  |  | Dim while the visor's centre print panel is on | MISSING: A box behind messages in the middle of the screen (the visor shows them in its own panel). | The visor shows centre prints in its own panel. |
| Console Alpha | - | flat |  |  |  | MISSING: How see-through the console is. |  |
| Darken Console | - | flat |  |  |  | MISSING: How dark the console's background picture is. |  |
| Live Preview | - | flat |  |  |  | ok |  |
| Quit Prompt | - | both |  |  |  | MISSING: Ask before quitting. |  |
| Language | - | both |  |  |  | MISSING: The language of the 2021 re-release's text (its levels' messages); Auto follows Steam's. |  |
| Vibration Strength | vr_haptics_strength | vr | merge | both | Also scale gamepad rumble; fold joy_rumble in | ok | Only the OpenXR haptics read it; the pad's rumble is Ironwail's sound-driven joy_rumble (Q9). |
| Volume | volume | both |  |  |  | ok |  |
| Music Volume | bgmvolume | both |  |  |  | ok |  |
| Spatial Sound | vr_snd_spatial | both |  |  |  | ok |  |
| External Music | - | both |  |  |  | MISSING: Play the game's music from music files (mp3, ogg...) instead of the CD tracks. |  |
| Water Muffling | - | both |  |  |  | MISSING: Sounds muffled while your head is under water. |  |
| Reset This Page | - | both |  |  |  | ok |  |

### Saves and Autosaves

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Load an Autosave | - | both |  |  |  | ok |  |
| Autosave | sv_autosave | both |  |  |  | ok |  |
| Every | sv_autosave_interval | both |  |  |  | ok |  |
| As Each Level Starts | vr_autosave_level_start | both |  |  |  | ok |  |
| Autosaves Kept | vr_autosave_slots | both |  |  |  | ok |  |
| List Every Game's | vr_autosave_list_all | both |  |  |  | ok |  |
| Wait Until Safe | vr_autosave_safe | both |  |  |  | ok |  |
| Not While Hunted | vr_autosave_safe_alerted | both |  |  |  | ok |  |
| Monsters in Sight Within | vr_autosave_safe_radius | both |  |  |  | ok |  |
| Health at Least | vr_autosave_safe_health | both |  |  |  | ok |  |
| Longest Wait for Monsters | vr_autosave_safe_maxdelay | both |  |  |  | ok |  |
| Death Menu | vr_death_menu | both |  |  |  | ok |  |
| Death Menu After | vr_death_menu_delay | both |  |  |  | MISSING: Seconds after you die before the death menu comes up. |  |
| Respawn | sv_autoload | both |  |  |  | ok |  |
| Reset This Page | - | both |  |  |  | ok |  |

### Options - Display and Graphics

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Headset Gamma | vr_gamma | vr | merge |  | With Brightness/Contrast | ok |  |
| Headset Contrast | vr_contrast | vr | merge |  | With Brightness/Contrast | ok |  |
| Brightness | - | flat | merge |  | With Headset Gamma/Contrast: one row each, the active mode's value | MISSING: The desktop screen's brightness (the headset's: Headset Gamma). |  |
| Contrast | - | flat | merge |  | With Headset Gamma/Contrast: one row each, the active mode's value | MISSING: The desktop screen's contrast (the headset's: Headset Contrast). |  |
| Resolution and Display Mode | - | flat |  |  |  | ok |  |
| Field Of View | - | flat |  |  |  | MISSING: How wide the desktop screen's view is, in degrees across. |  |
| Gun Distortion | - | flat | remove |  |  | MISSING: (remove) | Scales the classic viewmodel, never drawn in VR or flat play (VR_HideViewModel) (Q10). |
| View Bob | - | flat |  |  |  | MISSING: The view bobs as you walk and rolls as you strafe. |  |
| Recoil | - | flat |  |  |  | MISSING: Firing kicks the view up: off, at once (Quake's) or smoothed. |  |
| Desktop Render Scale | - | flat | merge |  | Replace with Render Scale for both modes (plan, Q10) | MISSING: The desktop screen's 3D view drawn at 1/2, 1/3 or 1/4 of the window: a pixelated look. | Integer 1/2-1/4 pixelation only. |
| Ambient Light | vr_ambient_light | both |  |  |  | ok |  |
| Light Contrast | vr_light_contrast | both |  |  |  | ok |  |
| Render Scale | vr_render_scale | vr | merge | vr->both | Drive the flat window too (Q10) | ok |  |
| Dynamic Resolution | vr_dynres | vr |  |  | Could serve flat later (Q10) | ok |  |
| Dynamic GPU Budget (detail 1) | vr_dynres_target | both |  |  |  | ok |  |
| Dynamic Lowest Scale | vr_dynres_min | vr |  |  | Could serve flat later (Q10) | ok |  |
| Dynamic Lowest in Fights (detail 1) | vr_dynres_min_fight | both |  |  |  | ok |  |
| Dynamic Highest Scale (detail 1) | vr_dynres_max | both |  |  |  | ok |  |
| Upscaling | vr_upscale | vr | merge | vr->both | Drive the flat window too (Q10) | ok |  |
| Sharpening | vr_upscale_sharpness | vr | merge | vr->both | Drive the flat window too (Q10) | ok |  |
| Foveated Rendering | vr_foveated | vr |  |  |  | ok |  |
| Eye-Tracked Foveation (detail 1) | vr_foveated_gaze | both |  |  |  | ok |  |
| Quest Foveation | vr_xr_foveation | vr |  |  |  | ok |  |
| Quest Foveation: Dynamic (detail 1) | vr_xr_foveation_dynamic | both |  |  |  | ok |  |
| Quest Foveation: Shift (detail 1) | vr_xr_foveation_offset | both |  |  |  | ok |  |
| SpaceWarp | vr_xr_spacewarp | vr |  |  |  | ok |  |
| SpaceWarp: GPU Share (detail 1) | vr_spacewarp_budget | both |  |  |  | ok |  |
| FOV Reduction | vr_fov_reduce | both | retag | vr |  | ok | Narrows the headset's eye images (vr_main.cpp, openxr frame). |
| Retro Textures | vr_retro | both |  |  |  | ok |  |
| Retro Lighting | vr_retrolight | both |  |  |  | ok |  |
| Antialiasing | vid_fsaa | both |  |  |  | ok |  |
| Temporal Antialiasing (TAA) | vr_taa | vr | merge |  | With Flat: TAA (vr_flat_taa, Advanced only) | ok |  |
| TAA Sharpening | vr_taa_sharpen | vr | retag | both |  | ok | Flat TAA uses vr_taa_sharpen too (vr_temporal.cpp). |
| Anisotropic Filtering | gl_texture_anisotropy | both |  |  |  | ok |  |
| Bloom | vr_bloom | vr | merge |  | With Flat: Bloom (vr_flat_bloom, Advanced only) | ok |  |
| Tone Mapping | vr_tonemap | vr | merge |  | With vr_flat_tonemap (console only) | ok |  |
| Bump Mapping | vr_normalmaps | both |  |  |  | ok |  |
| Generated Companion Maps | vr_pbr | both |  |  |  | ok |  |
| Generated Relief Strength | vr_pbr_strength | both |  |  |  | ok |  |
| Parallax Mapping | vr_parallax | both |  |  |  | ok |  |
| 8-bit Mode | - | both |  |  |  | MISSING: Draws the world in Quake's 256 colours, like the software renderer. |  |
| Model Warping | - | both | move-adv |  |  | MISSING: 8-bit Mode only: models' vertices snapped and wobbling like the software renderer's. | Niche: only with 8-bit Mode / MSAA nuance. |
| Models | - | both |  |  |  | MISSING: The 2021 re-release's smoother models, where the game has them. |  |
| Animations | - | both |  |  |  | MISSING: Monsters' and items' animations smoothed between frames (off: Quake's choppy frames). |  |
| Textures | - | both |  |  |  | MISSING: Smooth (filtered) or chunky (nearest) textures. |  |
| AA Mode | - | both | move-adv |  |  | MISSING: How Antialiasing smooths edges: plain multisampling, or also the edges of see-through textures. | Niche: only with 8-bit Mode / MSAA nuance. |
| Transparency | - | both |  |  |  | MISSING: How see-through surfaces are sorted and blended: faster, or exact. |  |
| Particles | - | both |  |  |  | MISSING: Particles drawn round (smooth) or square (classic). |  |
| Underwater FX | - | both |  |  |  | MISSING: The view warps under water. |  |
| Dynamic Lights | - | both |  |  |  | MISSING: Light from rockets, explosions and muzzle flashes on the walls. |  |
| Screen Flashes | - | both |  |  |  | MISSING: How strongly pickups, damage and powerups tint the screen (0: never). |  |
| Reset This Page | - | both |  |  |  | ok |  |

### Graphics Presets

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Off (Quake) | - | both |  |  |  | ok |  |
| Low | - | both |  |  |  | ok |  |
| Medium | - | both |  |  |  | ok |  |
| High (as shipped) | - | both |  |  |  | ok |  |
| Ultra | - | both |  |  |  | ok |  |
| Standalone | - | both |  |  |  | ok |  |
| My Settings | - | both |  |  |  | ok |  |
| Save as My Settings | - | both |  |  |  | ok |  |

### Seated Play

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Position | vr_bodycal_seated | vr |  |  |  | ok |  |
| Seated Height | vr_seated_height | vr |  |  |  | ok |  |
| Set Seated Height Now | - | vr |  |  |  | ok |  |
| Stand Up in the Game | vr_seated_stand | vr |  |  |  | ok |  |
| Reach the Floor | vr_seated_reach | vr |  |  |  | ok |  |
| Reach: Starts At | vr_seated_reach_start | vr |  |  |  | ok |  |
| Reach: Floor At | vr_seated_reach_floor | vr |  |  |  | ok |  |
| Crouch Depth | vr_seated_crouch_depth | vr |  |  |  | ok |  |
| Crouch Toggle | - | vr |  |  |  | ok |  |
| Crouch Button | vr_seated_crouch_button | vr |  |  |  | ok |  |
| Print Seated Status | - | vr |  |  |  | ok |  |
| Reset This Page | - | vr |  |  |  | ok |  |

### Body Calibration

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Position | vr_bodycal_seated | vr |  |  |  | ok |  |
| Use Body Tracking | vr_bodycal_track | vr |  |  |  | ok |  |
| Body Tracking Weight | vr_bodycal_track_weight | vr |  |  |  | ok |  |
| Start Calibration | - | vr |  |  |  | ok |  |
| Reset This Page | - | vr |  |  |  | ok |  |

### Seated Holsters

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Hips Forward | vr_hip_holster_seated_x | vr |  |  |  | ok |  |
| Hips Out | vr_hip_holster_seated_y | vr |  |  |  | ok |  |
| Hips Up | vr_hip_holster_seated_z | vr |  |  |  | ok |  |
| Hips Pitch | vr_hip_holster_seated_pitch | vr |  |  |  | ok |  |
| Hips Yaw | vr_hip_holster_seated_yaw | vr |  |  |  | ok |  |
| Hips Roll | vr_hip_holster_seated_roll | vr |  |  |  | ok |  |
| Chest Forward | vr_upper_holster_seated_x | vr |  |  |  | ok |  |
| Chest Out | vr_upper_holster_seated_y | vr |  |  |  | ok |  |
| Chest Up | vr_upper_holster_seated_z | vr |  |  |  | ok |  |
| Chest Pitch | vr_upper_holster_seated_pitch | vr |  |  |  | ok |  |
| Chest Yaw | vr_upper_holster_seated_yaw | vr |  |  |  | ok |  |
| Chest Roll | vr_upper_holster_seated_roll | vr |  |  |  | ok |  |
| Back Forward | vr_shoulder_holster_seated_x | vr |  |  |  | ok |  |
| Back Out | vr_shoulder_holster_seated_y | vr |  |  |  | ok |  |
| Back Up | vr_shoulder_holster_seated_z | vr |  |  |  | ok |  |
| Back Pitch | vr_shoulder_holster_seated_pitch | vr |  |  |  | ok |  |
| Back Yaw | vr_shoulder_holster_seated_yaw | vr |  |  |  | ok |  |
| Back Roll | vr_shoulder_holster_seated_roll | vr |  |  |  | ok |  |
| Pouch Forward | vr_ammo_pouch_seated_x | vr |  |  |  | ok |  |
| Pouch Right | vr_ammo_pouch_seated_y | vr |  |  |  | ok |  |
| Pouch Up | vr_ammo_pouch_seated_z | vr |  |  |  | ok |  |
| Pouch Pitch | vr_ammo_pouch_seated_pitch | vr |  |  |  | ok |  |
| Pouch Yaw | vr_ammo_pouch_seated_yaw | vr |  |  |  | ok |  |
| Pouch Roll | vr_ammo_pouch_seated_roll | vr |  |  |  | ok |  |
| Grenades Forward | vr_grenade_pouch_seated_x | vr |  |  |  | ok |  |
| Grenades Right | vr_grenade_pouch_seated_y | vr |  |  |  | ok |  |
| Grenades Up | vr_grenade_pouch_seated_z | vr |  |  |  | ok |  |
| Reset This Page | - | vr |  |  |  | ok |  |

### Blood Feedback

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Hit Blood Vignette | vr_blood_hit | both |  |  |  | ok |  |
| Hit Duration | vr_blood_hit_duration | both |  |  |  | ok |  |
| Hit Intensity | vr_blood_hit_intensity | both |  |  |  | ok |  |
| Hit Coverage | vr_blood_hit_size | both |  |  |  | ok |  |
| Directional Bias | vr_blood_hit_bias | both |  |  |  | ok |  |
| Low Health Blood Vignette | vr_blood_health | both |  |  |  | ok |  |
| Health Threshold | vr_blood_health_threshold | both |  |  |  | ok |  |
| Health Intensity | vr_blood_health_intensity | both |  |  |  | ok |  |
| Health Coverage | vr_blood_health_size | both |  |  |  | ok |  |
| Pulse Duration | vr_blood_health_duration | both |  |  |  | ok |  |
| Pulse Rate | vr_blood_health_rate | both |  |  |  | ok |  |
| Low-health Rate Scale | vr_blood_health_rate_scale | both |  |  |  | ok |  |
| Health Scaling Curve | vr_blood_health_curve | both |  |  |  | ok |  |
| Reset This Page | - | both |  |  |  | ok |  |

### Ranger Head

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Use the Ranger's Head | vr_body_ranger_head | both |  |  |  | ok |  |
| Detailed Head | vr_body_ranger_head_model | both |  |  |  | ok |  |
| Size | vr_body_head_size | both |  |  |  | ok |  |
| Neck Sink | vr_body_head_sink | both |  |  |  | ok |  |
| Forward | vr_body_head_forward | both |  |  |  | ok |  |
| Right | vr_body_head_side | both |  |  |  | ok |  |
| Up | vr_body_head_up | both |  |  |  | ok |  |
| Pitch | vr_body_head_pitch | both |  |  |  | ok |  |
| Yaw | vr_body_head_yaw | both |  |  |  | ok |  |
| Roll | vr_body_head_roll | both |  |  |  | ok |  |
| Preview Distance | vr_menu_body_clone_distance | both |  |  |  | ok |  |
| Preview Side | vr_menu_body_clone_side | both |  |  |  | ok |  |
| Reset Head Placement | - | both |  |  |  | ok |  |
| Reset This Page | - | both |  |  |  | ok |  |

### Doom

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Open or Close Doom | - | both |  |  |  | ok |  |
| Open the WAD Folder | - | both |  |  |  | ok |  |
| Search Again | - | both |  |  |  | ok |  |
| Controls | vr_doom_controls | both |  |  |  | ok |  |
| Touch Controls Shown | vr_doom_overlay | both |  |  |  | ok |  |
| Hard Press Fires | vr_doom_hard_fire | both |  |  |  | ok |  |
| Always Run | vr_doom_always_run | both |  |  |  | ok |  |
| Look to Focus (detail 1) | vr_doom_focus_look | both |  |  |  | ok |  |
| Out of View to Unfocus (detail 1) | vr_doom_focus_grace | both |  |  |  | ok |  |
| Light Button Presses (detail 1) | vr_doom_light_presses | both |  |  |  | ok |  |
| Light Press Gap (detail 1) | vr_doom_light_gap | both |  |  |  | ok |  |
| Pause When Not Focused | vr_doom_pause_unfocused | both |  |  |  | ok |  |
| 4:3 Picture | vr_doom_aspect | both |  |  |  | ok |  |
| CRT Look | vr_doom_crt | both |  |  |  | ok |  |
| Volume (detail 1) | vr_doom_volume | both |  |  |  | ok |  |
| Big Floating Panel | vr_doom_panel | both |  |  |  | ok |  |
| Panel Width (detail 1) | vr_doom_panel_size | both |  |  |  | MISSING: How wide Doom's floating panel is, in metres. |  |
| Place the Panel in Front | - | both |  |  |  | MISSING: Moves Doom's floating panel to where you are looking. |  |
| Touch Distance (detail 1) | vr_touch_press | both |  |  |  | ok |  |
| Release Distance (detail 1) | vr_touch_release | both |  |  |  | ok |  |
| Hard Press Depth (detail 1) | vr_touch_hard | both |  |  |  | ok |  |
| Touch Haptics (detail 1) | vr_touch_haptic | both |  |  |  | ok |  |
| Reset This Page | - | both |  |  |  | ok |  |

### Voice Chat

| Row | Cvar | Now | Do | Mode | Both / merge | Tooltip | Why |
|---|---|---|---|---|---|---|---|
| Voice Chat | vr_voicechat | both |  |  |  | ok |  |
| Talk With | vr_voicechat_mode | both |  |  |  | ok |  |
| Activation Threshold | vr_voicechat_vad | both |  |  |  | ok |  |
| Push-to-Talk | - | flat |  |  |  | ok |  |
| Noise Suppression | vr_voicechat_denoise | both |  |  |  | ok |  |
| Microphone Gain | vr_voicechat_mic_gain | both |  |  |  | ok |  |
| Microphones | - | both |  |  |  | ok |  |
| Volume | vr_voicechat_volume | both |  |  |  | ok |  |
| Fade With Distance | vr_voicechat_attenuation | both |  |  |  | ok |  |
| Radio | vr_voicechat_radio | both |  |  |  | ok |  |
| Talking Indicator | vr_voicechat_indicator | both |  |  |  | ok |  |
| Players (Console) (detail 2) | - | both |  |  |  | ok |  |
| Report (detail 2) | - | both |  |  |  | ok |  |
| Self-Test (detail 2) | - | both |  |  |  | ok |  |
| Voice Budget (Hosting) (detail 2) | vr_net_voice_bytes | both |  |  |  | ok |  |
| Reset This Page | - | both |  |  |  | ok |  |
