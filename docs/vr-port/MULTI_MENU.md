# Several VR menus open at once

How the menu's several panels work, for whoever changes the menu (current). The author's note (2026-10-15): "Several VR
menus open at once, each with its own state, e.g. two side by side for different tasks in parallel." And: "if the same
page is open on both menus, will it automatically sync the values? It should." Scope (the author's clarification): only
settings (cvars, config values) must always agree between panels; per-page view state (cursor, scroll, expanded or
collapsed, drafts, which rows a page shows) need not.

## How it works

- **Moving a panel**: a grip with the laser on its frame (a band just outside it, lit under the laser) takes it at once;
  on its face (`vr_menu_grab` 2, the default) once the hand moves `vr_menu_grab_deadzone` (4 cm) with the grip held, not
  after a stick push or with the trigger held (the sliders' fine modifier). Let go, it stays in the play space until the
  menus close. `vr_menu_panel [reset]`, `vr_mock_laser frame`, `Misc/quakevr/menu_grab_test.py <agent>`.
- **An instance a panel**: `MenuInstance` in vr_menu.cpp (page, Back stack, cursors, scroll, drags, drop-down, help box,
  armed resets), read through `ui()`; `menu::instanceCount` (3), `currentInstance()`, `selectInstance()`, which swaps
  `m_state` and the mouse too. vr_panel.cpp's `MenuPanel` holds each one's placement and canvas.
- **Several panels**: the corner's New Panel (headset only) opens another beside the first on the current page. Close
  Panel or Back out of a panel's first page closes it; Back to game hides all, shown again as left when the menu opens
  (archive/ROUND22.md, "Menu panels kept"). The first panel is the 2D layer's canvas, the others draw into their own
  after the 2D pass (VR_End2D, GPU scope "menu panels"). The laser tests every panel; the nearest it is on is focused
  (keys, sticks, Back). Quake's own menus open on the first (`tidyInstances`).
- **One panel at a time**, refused elsewhere: Weapon Offsets and parts (Align Sights), Body Calibration, Checklist,
  Retro All Categories, Review Takes/Take, and the keyboard pages (Search, Console, Map Library: one text input at a
  time).
- **Both hands at once**: each hand's laser moves the mouse of the panel it is on; there is one mouse button, so a
  second hand's click lets go of the first's. Each panel's place is remembered for the session from the first panel
  (`vr_menu_panel_remember`). The flat screen and the runtime's own panel show the focused panel's menu only.
- **Not done**: positions saved across sessions (`vr_menu_positions` keeps the first panel's page places only), the
  runtime's quad layer showing more than the first panel, two sliders dragged at once.

The analysis before the work and its staged plan are in [archive/MULTI_MENU_LOG.md](archive/MULTI_MENU_LOG.md).
