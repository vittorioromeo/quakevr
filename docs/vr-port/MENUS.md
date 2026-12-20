# Menus: one Options, mode tags (menumerge, 2026-11-29)

His words (2026-11-30, items 3 and 4): *"The "VR Settings" and "Options" menus should be merged together into a single
"Options" menu. Please perform some research to see what settings are commonly found in each and how they can be
logically combined."* and *"VR-specific and flatscreen-specific settings/widgets should be systematically tagged
accordingly. In each specific mode, settings/widgets not available for that mode should be greyed out."*

## Death options

In single player, Options > Saves and Autosaves > Death Menu has three modes. On Request (2, default) leaves the view on the fallen player until Fire. Automatic (1) also opens the menu after Death Menu After. Disabled (0) uses the normal game respawn. Back dismisses the menu until the next request. Ironman and multiplayer keep their own rules.

The menu shows the game obituary, elapsed level time, kills, secrets, deaths and difficulty. Deaths count the current visit to a map, including same-map retries, in memory. A held selection must be released and the first 350 ms cannot activate a row. The load browser opened from the main menu stays independent.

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
The main menu's VR Settings row is gone (its enum kept: never shown). Advanced Settings stays the second root (the main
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
                                       Speed/Time/FPS, Center Text BG, Console Alpha, Darken Console, Live Preview;
                                       Language both; Menu Background and Quit Prompt: Advanced Settings > HUD and
                                       Menus > Menu, menurows)
                                     + Sound: Ironwail's External Music, Water Muffling (its volumes were already rows)
    Saves and Autosaves
  Sight
    Display and Graphics             parts: Headset Display (VR only), Desktop Screen (Ironwail's Brightness, Contrast,
                                     Resolution and Display Mode ..., Field Of View, View Bob, Recoil: flat only),
                                     Lighting (with Ironwail's Dynamic Lights), Scaling, Graphics (its Grass one row,
                                     Off/Low/Medium/High: vr_menu_grass over vr_grass and vr_grass_quality; Density,
                                     Distance, Height, Wind and Interactive Grass under Advanced Settings > Graphics >
                                     Grass: grassmenu). The rest of Ironwail's Graphics page (8-bit Mode, Models,
                                     Textures, Transparency, Particles, Underwater FX, Screen Flashes) is Advanced
                                     Settings > Graphics > Models and Effects' Quake Renderer section, with Model
                                     Warping and AA Mode; Animations is that page's Model Animation, r_lerpmodels:
                                     menurows.
    Graphics Presets
  More
    Console ...
  Reset
    Reset All to Defaults (Quake VR's settings)     Reset Controls and Every Setting (Ironwail's Reset All, asked first)
```

Why there: each of Ironwail's rows went to the topic it changes (the view's rows to the display, the mouse's to the
controls, the HUD's to the HUD page, its two sound switches to Sound). Duplicates dropped: Ironwail's Sound and Music
Volume (the Sound part's), Antialiasing and Anisotropic (the Graphics part's), VR Settings (now the page itself), Create
Bug Report (Advanced Settings > Headset's). Ironwail's screens with their own logic stay screens, opened from their row
(`...`): Display (resolution list, Test and Apply), Key Setup, Controller (device, gyro, calibration), Controller
Bindings; their Back returns to Options. Ironwail's own Options list (m_options) is never shown any more.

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
3. a link's page's (a link to a VR-only page is VR only); a link to a page of both takes what is in it
   (`contentMode`, menuvis3): VR only when every row of that page is (its own links counted by theirs, so recursively;
   the footer's Reset This Page and Menu Detail left out), flat only likewise (Options > Item Collection: VR only);
4. its page's: `pageModeTags` (vr_menu_table.inc) lists the pages one mode alone uses (the calibration pages, comfort,
   the controllers, Headset, Hand/Gun Calibration, Recording: VR; Visor HUD Look, Third-Person Camera, Keyboard, Mouse
   and Controller: flat); every other page takes its home's mode up the tree, the roots both.

Flatscreen play (FLATPLAY.md) has held weapons, holsters, melee and the body: those pages are both modes, only the
headset's own are VR only. `stampMode` writes the mode on each row as its page is built, so none is left untagged
(`static_assert`s check the page tags; `menu_vr modes` counts the rows). In the headset the flat-only rows are dimmed;
on the flat screen (no headset session) the VR-only rows are; their help starts "VR only: no effect on the flat
screen." / "Flat-screen only: no effect in the headset."; they can still be changed (a headset's settings set up from
the desktop). The filter panel's Grey/Hide (`vr_menu_other_mode`) hides them instead, by default since menuvis3 (his
item 3, 2026-11-30); a page all of the other mode opened anyway (a menu path, a board's button) shows its rows greyed
rather than nothing, and a page opened with its cursor on a hidden row moves it to the first row shown.
`menu_mode_check.sh` opens every page under Hide in each mode and fails on any row of the other mode shown.

**Quest standalone rows** (menurows, his words 2026-11-30, item 2: *"Quest standalone specific settings should be tagged
accordingly and hidden from PCVR and flatscreen modes."*): `.standaloneOnly()` tags a row VR only and Quest only: on a
PC (PCVR or the flat screen) it is left out of its page and of Search (`shownAt`), on the Quest it shows as any row.
Tagged: Display and Graphics > Scaling's Quest Foveation, Quest Foveation: Dynamic, Quest Foveation: Shift, SpaceWarp,
SpaceWarp: GPU Share, and Debug's two Android commands (Export Eye Images, Open the Game's Files to adb). The CPU and
GPU levels and the refresh rate (`vr_xr_cpu_level`, `vr_xr_gpu_level`, `vr_xr_refresh_rate`) have no rows; the
Graphics Presets' Standalone button stays on every machine (a preset any PC can pick); Debug's renderer switches
named "... (Quest)" stay too (Debug's tools, not settings: untagged).

## Row moves (menurows, his flat menu pass 2026-11-30)

Quake Renderer's rows but Dynamic Lights to Advanced Settings > Graphics > Models and Effects; Arena In Any Map only on
Advanced Settings > Combat > Survival Arena; Ranger Head under Advanced Settings > Body; Voice Chat's Testing section
to Advanced Settings > Sound ("Voice Chat Testing"); Menu Background and Quit Prompt to Advanced Settings > HUD and Menus
> Menu (Menu Background Alpha is its Menu Background Opacity row, the same cvar); Player Appearance's Randomize in a
section of its own ("Random Look") after Nails; Hand Shape's choices Masculine and Feminine; "Advanced Options" renamed
"Advanced Settings" (the page, the main menu's row, the corner's button; Search's recent entries saved under the old
name are read as the new). Ironwail's screens: Key Setup lists the flat keys ("Quake VR (flat screen)") first, then
"Quake bindings"; the level list's heading reads "Play Custom Map"; Single Player never shows the re-release's Levels
row (the main menu's Play Custom Map is the same list).

Counts (Menu Detail: Developer, every page): 10,224 rows, 329 VR only, 232 flat only, 9,663 both, 0 untagged.

Check: `bash Misc/quakevr/menu_mode_check.sh <agent>` (in the headset and with `-flatscreenmode`; "menu_mode_check: N
passed, M failed"); `menu_vr modes [page]` lists the one-mode rows (MMODE lines).

## Files

menu.c (`M_Options_Value`, `M_Options_Adjust`, `M_Options_Enter`, `M_Options_Enabled`, `M_Options_IdOf`;
`M_Menu_Options_f` opens the VR Options), vr/iw/menu_main.c (Options row, no VR Settings row), vr_menu.cpp (`classic`,
`stampMode`, `rowMode`, drawing and changing `Item::Classic`), vr_menu_settings.inc (the pages), vr_menu_table.inc (titles
"Options - ...", `pageModeTags`), vr_menuui.cpp (the corner's Options button).

## Content column, breadcrumbs, no plaques (menulayout3, his flat menu pass 2026-11-30)

- **Content column** (item 20): with the VR menu style (headset, and the flat screen's VR-style panel) every page sits
  in a fixed column round x 160, `vr_menu_column_width` (640 menu pixels: the Play Custom Map list's ballpark) wide,
  top to bottom, a very subtle fill and border (`vr_menu_column_fill`, `_border`). `menu::contentLeft`,
  `contentLeftBelow`, `contentRightBelow` report its edges (vr_menu_instances.inc), so the sidebar, bindings box,
  banner, version box, zoom buttons and status box keep beside it; Ironwail's lists (levels, mods, key bindings) lay
  out within it (`VR_MenuBounds`); the filter panel starts right of it (`vr_menu_column_gap`).
- **Status box** (item 26): in groups (mode; resolution and target; frames; memory), an empty line from `statusLines`
  a gap with a faint rule, short lines, any longer than the room beside the column wrapped at a space.
- **Version box** (item 21): its lines centred (title, version, author), Support on Ko-fi a bigger button
  (`vr_menu_kofi_scale`) apart from them, pulsing with a soft glow (`vr_menu_kofi_glow`, `vr_menu_kofi_pulse`); the
  build in two rows under it.
- **No vanilla title plaques** (item 22): MAIN, SINGLE, MULTIPLAYER, OPTIONS, LOAD, SAVE... are no longer drawn in any
  mode; the main menu's rows (`MAIN_TITLE_SPACE`), the VR pages' titles and rows (`pageTitleY`, `pageListOfs`) and
  Ironwail's Options list (`OPTIONS_LISTOFS`) take their room. Quake's fixed menus (Single Player...) keep their rows.
- **Breadcrumbs** (item 18): along the column's top, chips with chevrons from "Main Menu" to the page shown (lit); each
  pressed opens its page (a VR page as from its place in the tree, `openInTree`; another menu with `menuui::openMenu`);
  where they do not fit, the root, "..." and the last ones (`menu::breadcrumbs`, vr_menuui.cpp `crumbLayout`). VR pages'
  titles and Ironwail's lists start under them. Tests: `vr_mock_mouse crumb<N>` / `vr_mock_laser crumb<N>`.
- Smaller ones: the bindings box at most `vr_menu_bindpanel_max_width` 228 x `_max_height` 320 (item 14), its Setup Bindings
  white, larger, on a warm button (item 31); the console bar's grip static in its middle (item 19, console.c
  `Con_DrawBar`); Continue's save in a card within the column (item 29, `VR_MenuDrawContinueCard`); the level list's
  highlight short of its scrollbar (item 30, `VR_MenuDrawHighlightTo`).

Check: `bash Misc/quakevr/menu_layout_test.sh <agent>` (the column, the status box's groups, the trail and a press on its
first crumb, nothing overlapping).
