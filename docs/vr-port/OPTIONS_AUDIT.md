# Options audit (optaudit, 2026-11-30): what is left

The audit's proposals were applied by optfix (docs/vr-port/archive/ROUND26.md, "optfix"): the Mods screen and Gun Distortion
removed, 7 rows moved to Advanced Settings, 27 retags, the merged rows (one row, the active mode's setting: `byMode` in
vr_menu.cpp), 41 tooltips, Back from Ironwail's screens (his item 2), Ironwail's bars dragged with the mouse (item 11),
the game's haptic events on a gamepad. flatscale (archive/ROUND26.md, "flatscale") did the flat render scale: one
Render Scale / Upscaling / Sharpening row set for both modes (vr_flat_render_scale, vr_flat_upscale with FSR, NIS,
Bilinear and the new Nearest (pixelated), vr_flat_upscale_sharpness), and removed Ironwail's r_scale (Desktop
Render Scale; an old config's value migrated). Dynamic Resolution for the flat window is not done (an idea, not
asked). The full audit table is in git history (this file before optfix). menurows (archive/ROUND26.md, "menurows"; his flat
menu pass of 2026-11-30) moved more niche rows to Advanced Settings (Quake Renderer but Dynamic Lights, Arena In Any
Map, Ranger Head, Voice Chat's Testing, Menu Background, Quit Prompt), hid the Quest standalone rows on a PC
(`standaloneOnly()`, MENUS.md "Mode tags") and renamed Advanced Options to Advanced Settings.

## Left to do

1. **Crosshair's extra flat choices**: the flat Crosshair row offers Visor / Classic / Off (`vr_menu_flat_crosshair`);
   the headset's 3D dot or laser (`vr_crosshair`, `crosshair::queueFlat`) is still drawn in flat play by the headset's
   value. Either a flat copy of it (Dot, Laser as more choices) or no 3D crosshair in flat play: for him.
2. **joy_rumble** kept on Ironwail's Controller screen (the sound-driven rumble); the haptic events now play over it.
   Replacing it outright is for him.
3. **The sidebar's Options button icon** (his item 1, a cog for the corner's button, vr_menuui.cpp): not done.
4. `Misc/quakevr/menu_paths.txt` is dumped before the headset starts: a merged row is listed by its flat cvar
   (`vr_flat_visor` for HUD, `gamma` for Gamma, `vr_flat_render_scale` for Render Scale...). The calibration boards name none of them (0 missing).
