# Vulkan migration: what is decided

The author's word, 2026-12-25. Workers follow these; a design may not reopen them.

1. **The whole renderer goes from OpenGL to Vulkan**, on Windows, Linux and the standalone Quest, with the same features and
   better performance.
2. **OpenGL goes away completely** once Vulkan matches it. No fallback renderer, no switch between the two in what ships. Both may
   live side by side on the branch only as long as the port needs GL to compare with.
3. **Vulkan 1.3 is the minimum** on every platform. Cards whose driver has no 1.3 are dropped. What the drivers can do:
   [CAPS.md](CAPS.md). Quest 2 is unmeasured: nothing may be claimed about it.

Standing rules that bind this work too: nothing is downloaded or installed without the author's word; `next` is merged into
`agent/vulkan` regularly; a performance change stays only if it measures faster; no push without asking.
