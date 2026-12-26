# Vulkan migration: what is decided

The author's word, 2026-12-25. Workers follow these; a design may not reopen them.

1. **The whole renderer goes from OpenGL to Vulkan**, on Windows, Linux and the standalone Quest, with the same features and
   better performance.
2. **OpenGL goes away completely** once Vulkan matches it. No fallback renderer, no switch between the two in what ships. Both may
   live side by side on the branch only as long as the port needs GL to compare with.
3. **Vulkan 1.3 is the minimum** on every platform, with one exception: the Quest Pro and the Quest 2 (4). Cards whose driver has no 1.3 are dropped. What the drivers can do:
   [CAPS.md](CAPS.md).
4. **The standalone game supports the Quest 3, the 3S, the Quest Pro and the Quest 2** (the author, 2026-12-25, late evening: "yes, support the Quest 2 as well". It replaces
   the answer of 22:41 on the questions page, given while the driver was unknown; any brief or text that says the Quest 2 is dropped is out of date.)
   The Quest Pro and the Quest 2 have the same chip and, by all reports, the same driver: Vulkan 1.1.295, not 1.3, with what the design uses as extensions (CAPS.md, "Adreno 650").
   So on the Quest the minimum is Vulkan 1.1 **with the extensions named there**, asked for one by one, never by the version number; nothing may need `VK_KHR_dynamic_rendering`,
   `VK_KHR_maintenance4` or a viewport index from the vertex shader; every shader pack is compiled for Vulkan 1.1 (SPIR-V 1.3), PC's too, so the PC runs what the headsets run. One Quest build for all of them; each Quest, the 3 as well, is asked for a 1.1 device
   with the extensions by name. PC and Linux keep Vulkan 1.3 as their minimum.
   The author seems to have a Quest Pro (to be asked for `cmd gpu vkjson` and tests); no Quest 2 is known here: until a real one has run it, notes and texts call it untested.
5. **Two console settings go with OpenGL**: `gl_compress_textures` (off by default, the driver did it) is dropped; `vid_vsync` 2, 3 and 4 mean
   on, as 1 does. The menu's V-Sync box works as before.
6. **Validation layers may be downloaded** for Linux and Android, and are there: package `vulkan-validation-layers` 1.4.363 in WSL's archlinux, the
   loader's version (from Arch's archive; a newer one wants a whole system update, which nobody asked for); Khronos' Android build 1.4.370 in
   `F:/QuakeVRDev/vulkan-validation-android/1.4.370.0`. Neither ships with the game.

Standing rules that bind this work too: nothing is downloaded or installed without the author's word; `next` is merged into
`agent/vulkan` regularly; a performance change stays only if it measures faster. `land.sh` pushes `next`. Since 2026-12-26 `agent/vulkan` is on
GitHub too, so that the work can't be lost (the author's word that day); the repository is public.

## Chosen by the coordinator, open to the author's word

7. **The port is native** ([DESIGN.md](DESIGN.md)): every file is written once into its last form; no layer that looks like GL. Chosen on 2026-12-25 from three designs: two
   of three judges (speed, correctness) preferred it. The third (delivery) preferred a layer first, because a whole game then runs on Vulkan sooner. What answers that: `next` stays the game to play,
   and every ported file is compared by picture with a GL reference that draws only the ported files.
