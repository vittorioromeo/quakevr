# Vulkan migration: what is decided

The author's word, 2026-12-25. Workers follow these; a design may not reopen them.

1. **The whole renderer goes from OpenGL to Vulkan**, on Windows, Linux and the standalone Quest, with the same features and
   better performance.
2. **OpenGL goes away completely** once Vulkan matches it. No fallback renderer, no switch between the two in what ships. Both may
   live side by side on the branch only as long as the port needs GL to compare with.
3. **Vulkan 1.3 is the minimum** on every platform. Cards whose driver has no 1.3 are dropped. What the drivers can do:
   [CAPS.md](CAPS.md).
4. **The standalone Quest 2 is dropped with the Vulkan version.** The standalone game is for the Quest 3 and 3S; the Quest 2's last version is the last OpenGL one.
   It stays a headset of the PC version (Link, Virtual Desktop): its controllers, height and pictures in the menus are kept. The Quest Pro has the Quest 2's chip and was never
   in the app's list of devices: it goes the same way. What has to change: DESIGN.md, piece G6.
5. **Two console settings go with OpenGL**: `gl_compress_textures` (off by default, the driver did it) is dropped; `vid_vsync` 2, 3 and 4 mean
   on, as 1 does. The menu's V-Sync box works as before.
6. **Validation layers may be downloaded** for Linux and Android, and are there: package `vulkan-validation-layers` 1.4.363 in WSL's archlinux, the
   loader's version (from Arch's archive; a newer one wants a whole system update, which nobody asked for); Khronos' Android build 1.4.370 in
   `F:/QuakeVRDev/vulkan-validation-android/1.4.370.0`. Neither ships with the game.

Standing rules that bind this work too: nothing is downloaded or installed without the author's word; `next` is merged into
`agent/vulkan` regularly; a performance change stays only if it measures faster. `land.sh` pushes `next`; `agent/vulkan` and its pieces
stay on this PC.

## Chosen by the coordinator, open to the author's word

7. **The port is native** ([DESIGN.md](DESIGN.md)): every file is written once into its last form; no layer that looks like GL. Chosen on 2026-12-25 from three designs: two
   of three judges (speed, correctness) preferred it. The third (delivery) preferred a layer first, because a whole game then runs on Vulkan sooner. What answers that: `next` stays the game to play,
   and every ported file is compared by picture with a GL reference that draws only the ported files.
