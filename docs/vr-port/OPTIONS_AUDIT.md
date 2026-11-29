# Options audit (optaudit, 2026-11-30): what is left

The audit's proposals were applied by optfix (docs/vr-port/ROUND26.md, "optfix"): the Mods screen and Gun Distortion
removed, 7 rows moved to Advanced Options, 27 retags, the merged rows (one row, the active mode's setting: `byMode` in
vr_menu.cpp), 41 tooltips, Back from Ironwail's screens (his item 2), Ironwail's bars dragged with the mouse (item 11),
the game's haptic events on a gamepad. The full audit table is in git history (this file before optfix).

## Left to do

1. **Flat render scale, upscaling and sharpening** (his decision 2026-11-30; not started). Plan, unchanged from the audit:
   `vr_flat_render_scale` (0.5 to 1.5) sizes the flat window's scene target (allocated once at the largest scale; flat
   TAA's VR_FlatRenderView already draws into its own target), and `upscale::resample` (vr_upscale.cpp, its lens circle
   covering the whole window) brings it to the window before the 2D and the visor, with flat Upscaling (Bilinear / FSR /
   NIS / **Nearest (pixelated)**) and Sharpening cvars. Then the Render Scale, Upscaling and Sharpening rows become
   `byMode` rows (their flat halves those cvars). Dynamic Resolution for the flat window can follow.
2. **Remove `r_scale` entirely** once 1 works (his answer 2026-11-30): the cvar, its code path (gl_rmain.c
   R_WarpScaleView, `vid.maxscale`, `r_refdef.scale`), the Desktop Render Scale row (OPT_RENDERSCALE) and the docs. An
   old config's `r_scale N` maps to `vr_flat_render_scale 1/N` with the Nearest upscaling (a retired-cvar capture in
   vr_cvars.cpp's migration, as retiredGunModelPitch does). Until then Desktop Render Scale stays on Display and Graphics.
3. **Crosshair's extra flat choices**: the flat Crosshair row offers Visor / Classic / Off (`vr_menu_flat_crosshair`);
   the headset's 3D dot or laser (`vr_crosshair`, `crosshair::queueFlat`) is still drawn in flat play by the headset's
   value. Either a flat copy of it (Dot, Laser as more choices) or no 3D crosshair in flat play: for him.
4. **joy_rumble** kept on Ironwail's Controller screen (the sound-driven rumble); the haptic events now play over it.
   Replacing it outright is for him.
5. **The sidebar's Options button icon** (his item 1, a cog for the corner's button, vr_menuui.cpp): not done.
6. `Misc/quakevr/menu_paths.txt` is dumped before the headset starts: a merged row is listed by its flat cvar
   (`vr_flat_visor` for HUD, `gamma` for Gamma...). The calibration boards name none of them (0 missing).
