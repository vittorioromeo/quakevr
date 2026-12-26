# Vulkan headers

Vulkan-Headers 1.4.370 (Khronos, Apache-2.0 or MIT: `LICENSE.txt`), unchanged: `vulkan_core.h`, `vk_platform.h` and the
`vk_video/` headers that `vulkan_core.h` includes. One set for Windows, Linux and Android; no SDK is needed to build.

Included as `"vulkan/vulkan_core.h"` (`Quake/vr/external` is on the include path), by `Quake/vk/vk_native.h` alone. The
platforms' own headers (`vulkan_win32.h` ...) are left out: SDL makes the window's surface. No library is linked: every
function is loaded by name (`Quake/vk/vk_functions.inc`).

To update: copy the same files from a newer Vulkan-Headers and change the version above.
