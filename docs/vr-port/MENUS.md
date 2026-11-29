# Menus: one Options, mode tags (menumerge, 2026-11-29)

His words (2026-11-30, items 3 and 4): *"The "VR Settings" and "Options" menus should be merged together into a single
"Options" menu. Please perform some research to see what settings are commonly found in each and how they can be
logically combined."* and *"VR-specific and flatscreen-specific settings/widgets should be systematically tagged
accordingly. In each specific mode, settings/widgets not available for that mode should be greyed out."*

## What games put in Options

- **PC games** (id Tech, Unreal, Source ports, Ironwail itself) group by what you change: *Display/Video* (resolution,
  window mode, refresh rate, vsync, FPS limit, brightness), *Graphics* (presets, antialiasing, texture filtering, effects,
  render scale), *Audio* (master, music, effects, voice chat), *Controls* (key bindings, mouse speed and invert, gamepad
  sticks, deadzones, vibration, gyro, bindings), *Interface/HUD* (HUD layout and scale, crosshair, FPS counter, menu
  look, language), *Gameplay* (difficulty, field of view, view bob, recoil, autosave), sometimes *Accessibility*.
- **VR games** (Half-Life: Alyx, Boneworks/Bonelab, Quest titles, other VR ports of id games) add: *Calibration* (height,
  floor, world scale, hand offsets, seated play), *Comfort* (vignette, snap/smooth turning, teleport, the fade), *VR
  controls* (dominant hand, stick and button layout, grip mode), *Body* (how much of the body, holsters, appearance), and
  a headset part of *Graphics* (render resolution, upscaling, foveation, the headset's brightness). Comfort and
  calibration come first: a new player sets them before anything else.
- The common ground is the topic, not the device: a game shows one *Graphics*, one *Audio*, one *Controls*; the
  device-specific rows sit in the topic's page, greyed or hidden when they do nothing (Alyx greys desktop rows in the
  headset). So the merge keeps the VR Settings' topic pages (already ordered as a new player meets them) and puts each
  of Ironwail's options on the page of its topic, never a page of "flat things".

## The merged tree

Options is the VR menu's root page (vr_menu_settings.inc `pageMain`, page 0, titled "Options"): the main menu's
Options, the corner's Options button, `menu_options`, and every Back from one of Ironwail's options screens open it.
The main menu's VR Settings row is gone (its enum kept: never shown). Advanced Options stays the second root (the main
menu's row, the corner's button): every setting, by topic, for tuning.

```
Options
  Calibration                       (VR only)
    Height and Hand Calibration      Body and Equipment      Holster Calibration
  Controls and Comfort
    Locomotion and Controls (VR only)
    Keyboard, Mouse and Controller (flat only, new)   Ironwail's: Key Setup ..., Always Run, Mouse Speed, Invert Mouse,
                                                      Mouse Look, Look Strafe, Look Spring, Angle Limits, Controller ...,
                                                      Controller Bindings ...
    Comfort, Teleport and Turning (VR only; its Blood Feedback both)
  Playing
    Weapons and Bullet Time, Gameplay, Gameplay Presets, Item Collection, Body and Flashlight, Player Appearance
    HUD, Haptics and Sound           + "Desktop Screen HUD and Menus": Ironwail's Interface page (Menu and HUD Scale,
                                       Pixels, Menu Mouse, HUD Layout, HUD Alpha, HUD Detail, Desktop Crosshair, Show
                                       Speed/Time/FPS, Menu Background (+ Alpha), Center Text BG, Console Alpha, Darken
                                       Console, Live Preview; Quit Prompt and Language both)
                                     + Sound: Ironwail's External Music, Water Muffling (its volumes were already rows)
    Saves and Autosaves
  Sight
    Display and Graphics             parts: Headset Display (VR only), Desktop Screen (Ironwail's Brightness, Contrast,
                                     Resolution and Display Mode ..., Field Of View, Gun Distortion, View Bob, Recoil,
                                     Desktop Render Scale: flat only), Lighting, Scaling, Graphics, Quake Renderer
                                     (Ironwail's Graphics page: 8-bit Mode, Model Warping, Models, Animations, Textures, AA
                                     Mode, Transparency, Particles, Underwater FX, Dynamic Lights, Screen Flashes: both)
    Graphics Presets
  More
    Mods ...                         Console ...
  Reset
    Reset All to Defaults (Quake VR's settings)     Reset Controls and Every Setting (Ironwail's Reset All, asked first)
```

Why there: each of Ironwail's rows went to the topic it changes (the view's rows to the display, the mouse's to the
controls, the HUD's to the HUD page, its two sound switches to Sound). Duplicates dropped: Ironwail's Sound and Music
Volume (the Sound part's), Antialiasing and Anisotropic (the Graphics part's), VR Settings (now the page itself), Create
Bug Report (Advanced Options > Headset's). Ironwail's screens with their own logic stay screens, opened from their row
(`...`): Display (resolution list, Test and Apply), Key Setup, Controller (device, gyro, calibration), Controller
Bindings, Mods; their Back returns to Options. Ironwail's own Options list (m_options) is never shown any more.

### Ironwail's options as rows (`Item::Classic`)

`classic("OPT_GAMMA", label)` (vr_menu.cpp) is a row for one of menu.c's OPTIONS_LIST items, named by its enum. menu.c
draws it itself: `M_Options_Value` runs `M_Options_DrawItem` with its drawing caught (text, a bar or a switch), so the
row shows exactly what Ironwail's row showed; left/right is `M_Options_Adjust` (its `M_AdjustSliders` with the item
forced); enter on an item with a screen is `M_Options_Enter`. It is greyed (locked) where Ironwail's list greys it
(`M_Options_Enabled`: a seat 2-4's machine rows, no gamepad, a texture filter override), so the splitscreen per-seat
menus keep their read-only machine rows. Search, menu paths and the boards see them as any row (kind `OPT` in
`menu_vr dump`).

## Mode tags

Every row of every VR page has a mode: VR only, flat only, or both (`Item::Mode`). The mode is, in order:

1. the row's own tag: `.vrOnly()`, `.flatOnly()`, `.bothModes()` (Ironwail's rows are tagged one by one);
2. its cvar's, by name (vr_menu.cpp `vrOnlyCvars`, `flatOnlyCvars`): the headset's (render scale, foveation, gamma,
   haptics, height, world scale, hand offsets, turning, teleport, vignette, `vr_xr_*`...) and flatscreen play's
   (`vr_flat_*`), wherever a row shows them;
3. a link's page's (a link to a VR-only page is VR only);
4. its page's: `pageModeTags` (vr_menu_table.inc) lists the pages one mode alone uses (the calibration pages, comfort,
   the controllers, Headset, Hand/Gun Calibration, Recording: VR; Visor HUD Look, Third-Person Camera, Keyboard, Mouse
   and Controller: flat); every other page takes its home's mode up the tree, the roots both.

Flatscreen play (FLATPLAY.md) has held weapons, holsters, melee and the body: those pages are both modes, only the
headset's own are VR only. `stampMode` writes the mode on each row as its page is built, so none is left untagged
(`static_assert`s check the page tags; `menu_vr modes` counts the rows). In the headset the flat-only rows are dimmed;
on the flat screen (no headset session) the VR-only rows are; their help starts "VR only: no effect on the flat
screen." / "Flat-screen only: no effect in the headset."; they can still be changed (a headset's settings set up from
the desktop). Hiding instead of greying is the search panel's job (his item 5, a later worker).

Counts (Menu Detail: Developer, every page): 10,224 rows, 329 VR only, 232 flat only, 9,663 both, 0 untagged.

Check: `bash Misc/quakevr/menu_mode_check.sh <agent>` (in the headset and with `-flatscreenmode`; "menu_mode_check: N
passed, M failed"); `menu_vr modes [page]` lists the one-mode rows (MMODE lines).

## Files

menu.c (`M_Options_Value`, `M_Options_Adjust`, `M_Options_Enter`, `M_Options_Enabled`, `M_Options_IdOf`;
`M_Menu_Options_f` opens the VR Options), vr/iw/menu_main.c (Options row, no VR Settings row), vr_menu.cpp (`classic`,
`stampMode`, `rowMode`, drawing and changing `Item::Classic`), vr_menu_settings.inc (the pages), vr_menu_table.inc (titles
"Options - ...", `pageModeTags`), vr_menuui.cpp (the corner's Options button).
