// Quake/vk/vk_selftest.h -- `-vkselftest <name>`: a test of the core that needs neither a window nor the game's files. Run by the
// game before it opens its window (gl_vidsdl.c), and on a headset by a program of its own (Misc/quakevr/vulkan/selftest).
#pragma once
#include <stdbool.h>
#ifdef __cplusplus
extern "C" {
#endif
bool VK_SelfTestAsked (void);
bool vk_pipelines_reload (const char *path); // vk_core.h's: for vk_shaders (gl_vidsdl.c)
int	 VK_SelfTest (void); // makes the device, runs it, closes the device; prints VKSELFTEST <name>: PASS or FAIL. 0: passed
#ifdef __cplusplus
}
#endif
