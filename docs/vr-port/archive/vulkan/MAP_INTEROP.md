# Map: interop, vendor features, tools (GL today, Vulkan's form)

Written 2026-12-25 on branch agent/vulkan. Paths are relative to `Quake/vr/` unless they start with a folder of the tree.
Marks: **[S]** read in the source, **[H]** read in a header or export table on this PC, **[M]** a measurement (doc named),
**[I]** from knowledge of the Vulkan/OpenXR specifications, not checked on a device here.

## 0. The short of it

| Today | In Vulkan |
|---|---|
| DLSS, frame generation, Reflex and HDR output all go through one NVIDIA + Windows-only GL/D3D12 bridge (`vr_d3dbridge.cpp` 2476 lines + `.hpp` 160) | The bridge goes: NGX takes the engine's `VkCommandBuffer`, HDR is a swapchain format, Reflex is `VK_NV_low_latency2`. HDR stops being NVIDIA only; DLSS becomes possible on Linux |
| CPU "dlss" scope 0.390 ms a frame, of it 0.09-0.12 ms NGX itself [M ROUND28 dlsscpu] | NGX's recording and a few barriers remain |
| `xrEndFrame` on Virtual Desktop's GL path waits for the GPU: p50 0.59 ms, a whole GPU frame when late [M ROUND22 xroverlap] | The wait is the runtime's GL/D3D step. What Virtual Desktop does with Vulkan is **not measured** |
| Every GL sync call or `glGet` drains NVIDIA's threaded driver (0.17-0.21 ms a frame for DLSS alone; `GL_TIMESTAMP` get 0.5-1.4 ms after the eyes) [M] | No hidden driver thread: that cost is where the engine records |
| Profiler, Tracy, crash report, ImGui, Doom | Each already has a narrow seam (section 7-11): small jobs |

## 1. What is on this PC (nothing needs a download)

| Thing | Where | Facts |
|---|---|---|
| Vulkan SDK | `F:/QVR-Work/gpulight/VulkanSDK` (no `VULKAN_SDK` variable, not on `PATH`, no layer registered) | Header version **370** (`vulkan_core.h:68`); `glslangValidator`, `glslc`, `spirv-val/-opt/-cross/-reflect`, slang, `VkLayer_khronos_validation`, `_crash_diagnostic`, `_gfxreconstruct`, `vulkaninfoSDK`; `Lib/vulkan-1.lib`, shaderc, SPIRV-Cross libs. No VMA header, no volk in `Include` |
| Vulkan headers, older | `C:/OHWorkspace/qvr-kit/downloads/split/vkquake/Windows/misc/include/vulkan` | version 341 |
| Vulkan headers, Android | `F:/QuakeVRDev/android-sdk/ndk/27.2.12479018` sysroot | version **275**: use one newer copy for every platform |
| Headers in the tree | none (only `Windows/SDL2/include/SDL_vulkan.h`) | must be added: Vulkan-Headers are Apache-2.0 or MIT [I] |
| DLSS SDK 310.9.16 | `C:/OHWorkspace/tools/DLSS` (outside the tree, proprietary: **read, never commit**, TEMPORAL.md:24-55) | Vulkan headers present: `nvsdk_ngx_vk.h`, `nvsdk_ngx_defs_vk.h`, `nvsdk_ngx_helpers_vk.h`, `nvsdk_ngx_helpers_dlssg_vk.h`, `..._dlssd_vk.h`. Linux: `lib/Linux_x86_64/rel/libnvidia-ngx-dlss.so.310.9.16`, `-dlssg`, `-dlssd`. Guides as PDF in `doc/` |
| Streamline | absent, not needed (we call NGX directly) | |
| NVAPI | `external/nvapi/nvapi_reflex.h` (127 lines, MIT, D3D functions only) | Vulkan Reflex needs no NVAPI (section 4) |
| TracyVulkan.hpp | **in the tree**: `external/tracy/tracy/TracyVulkan.hpp` (v0.14.1, 778 lines) | section 8: better not used |
| ImGui's Vulkan backend | **not in the tree** (`Quake/thirdparty/imgui` is 1.92.8: core, opengl3, sdl2). The exact version is in the local clone: `git -C C:/OHWorkspace/imgui show v1.92.8:backends/imgui_impl_vulkan.cpp` (110,509 bytes) and `.h` (17,484) | MIT |
| Nsight Aftermath SDK 2026.3 | `F:/nsight/SDKs/NsightAftermathSDK` | proprietary: a dev-only option |
| Nsight Graphics SDK 0.9.2 | `F:/nsight/SDKs/NsightGraphicsSDK` | `NGFX_GraphicsCapture_Vulkan.h`, `NGFX_GPUTrace_Vulkan.h` |
| RenderDoc | `F:/RenderDoc` | captures only, no qrenderdoc replay (blue screen, owner's rule). Its Vulkan layer is not registered (section 10) |

Instance layers the loader lists here (`vulkaninfo --summary`): EOS overlay, 4 Nsight, `VK_LAYER_NV_optimus`, `VK_LAYER_NV_present`,
**`VK_LAYER_OBS_HOOK`** (API 1.3.216), Steam fossilize and overlay. No validation layer: the SDK's must be pointed at
(`VK_ADD_LAYER_PATH` [I]).

Extensions that matter here (from `scratch/caps/*.json` and `vulkaninfo --summary`; script `scratch/interop_probe.py`):

| Extension | RTX 4090 (621.47) | Quest 3 | For |
|---|---|---|---|
| VK_NV_low_latency2, VK_KHR_present_id (+2), VK_KHR_present_wait (+2), VK_EXT_present_timing | yes | no | Reflex, pacing |
| VK_NVX_binary_import, VK_NVX_image_view_handle, VK_KHR_push_descriptor, VK_KHR_buffer_device_address | yes | only the last two | NGX |
| VK_NV_optical_flow | yes | listed too | not named in `nvngx_dlssg.dll` |
| VK_KHR_fragment_shading_rate | yes | yes | foveation |
| VK_NV_shading_rate_image | yes | no | today's GL way, not needed |
| VK_EXT_fragment_density_map (+2), VK_QCOM_fragment_density_map_offset | **no** | yes | Quest foveation |
| VK_EXT_swapchain_colorspace (instance) | yes | yes | HDR |
| VK_EXT_hdr_metadata | yes | no | HDR |
| VK_EXT_full_screen_exclusive, VK_EXT/KHR_swapchain_maintenance1 | yes | EXT maintenance1 only | present |
| VK_EXT/KHR_calibrated_timestamps, VK_EXT_memory_budget | yes | **no** | Tracy, VRAM |
| VK_EXT_device_fault | yes | yes | crash report |
| VK_NV_device_diagnostic_checkpoints / _config | yes | no | crash report |
| VK_EXT_debug_utils (instance) | yes | yes | labels, messages |

Queues: 4090 family 0 = 16 graphics+compute queues, family 1 = 2 transfer, family 2 = 8 compute, timestamps 64 bits. Quest 3 family
0 = 4 queues, 48 bits.

## 2. The GL/D3D12 bridge (`vr_d3dbridge.cpp`): what it does, where each part goes

Why it exists (TEMPORAL.md:120-124): NGX and Reflex have no OpenGL form. Users: `vr_dlss.cpp` (18 lines with calls), `vr_dlssfg.cpp`
(57), `vr_flathdr.cpp` (21), `vr_reflex.cpp` (21), `vr_splithotplug_test.cpp` (7).

| Part [S] | Lines | Vulkan |
|---|---|---|
| GL interop loader: 10 required functions of EXT_memory_object(_win32), EXT_semaphore(_win32) | 53-102, `hasInterop` 325-340 | gone |
| D3D12 device on GL's LUID | 969-1077 | gone (one device) |
| Two DIRECT queues, work and present (one queue made presents bunch behind GL's semaphore wait) | 181-255, comment 191-195 | keep the idea: queue 0 render, queue 1 present (family 0 has 16 on NVIDIA; **one only on some GPUs**: a fallback needed) |
| Shared textures (`makeShared`), kept handles, idle before free | 1580-1660, 1662 | gone: NGX reads the scene's own images |
| `lockForGL`, `lockForGLAfter`, `unlockForD3D` (fence value + GL semaphore) | 1689-1761 | image barriers in one command buffer; a timeline semaphore for the present queue |
| Swapchain: 3 buffers, FLIP_DISCARD, frame-latency waitable, tearing | 1085 | `VkSwapchainKHR`; tearing = `VK_PRESENT_MODE_IMMEDIATE_KHR`; waitable = present id + present wait |
| `present` with the upside-down blit | 1763-1822, 1787-1790 | the last pass draws into the swapchain image |
| Present thread, spacing, `waitUntil` (high-resolution timer), `waitSlot` (never a full queue) | 1310, 1341-1403, 808-825 | **stays**: the app still paces generated frames (section 3.2) |
| Painter: 4 PSOs from `dlss/qvr_present.hlsl` (39 lines: `realPS`, `generatedPS` = the real pixel where `Backbuffer != Hudless`, gain) | 684-753 | two small fragment shaders; the row flip (`Height-1-y`) goes if rows are top-down |
| Colour space G10 linear or G22 | 882 | the swapchain's `VkColorSpaceKHR` |
| `letGo` + `VID_ReplaceWindow`: a window that had a flip swapchain never shows GL again; release held the main thread ~5.2 s once | 1941-2003 | gone, with `d3dfail_test.sh` and most of `vr_split_hotplug_test` |
| D3D12 timestamps, Tracy lanes, clock offset | 414-475, 1555-1556, 2205-2228 | the common Vulkan query code |
| Commands `vr_d3dbridge_check`, `_fail`, `_fencetest`, `_resize`; cvar `vr_nvidia_force_unavailable` 1..8 | 2403-2473, 1449-1473 | replace with "extension treated as absent" switches |

Also gone: `Misc/quakevr/make_present_shaders.py`, `qvr_present_shaders.h`, the d3d12/dxgi link (DXGI may stay for the HDR
display query, section 5).

## 3. NVIDIA DLSS

### 3.1 Super Resolution (`vr_dlss.cpp` 891, `dlss/qvr_dlss_module.cpp` 557)

Flat screen only (`vr_flat_upscale` 4; at most 4 views). Today: a compute pass copies depth to R32F (`depthCopyCs` 69-92), five shared
textures a view (colour RGBA16F, depth R32F, motion RG16F, mask R8, out RGBA16F; 335), NGX on the D3D12 list, the output read back
by GL.

| Need | Vulkan form | Source |
|---|---|---|
| Entry points: the module binds 7 `NVSDK_NGX_D3D12_*` exports of the driver's `_nvngx.dll` (`qvr_dlss_module.cpp:124-130`) | The same file here exports **21 `NVSDK_NGX_VULKAN_*`**: `Init`, `Init_Ext`, `Init_Ext2`, `Init_ProjectID`, `Init_ProjectID_Ext`, `Shutdown`, `Shutdown1`, `AllocateParameters`, `GetCapabilityParameters`, `GetDeviceCapabilityParameters`, `GetParameters`, `DestroyParameters`, `GetScratchBufferSize`, `CreateFeature`, `CreateFeature1`, `ReleaseFeature`, `EvaluateFeature`, `GetFeatureRequirements`, `GetFeatureInstanceExtensionRequirements`, `GetFeatureDeviceExtensionRequirements`, `RequiredExtensions` | [H] export table |
| Our declarations (`dlss/qvr_ngx_abi.h:95-103`) are D3D12 only | Add `VkCommandBuffer`, `VkDevice` forms: create/evaluate/release/shutdown as in `nvsdk_ngx_vk.h:288, 539-540, 560, 753` | [H] |
| `Init_ProjectID`'s core signature | **Not in the SDK's header**: `nvsdk_ngx_vk.h:116-121` says SDK, core and snippet signatures differ under one name. D3D12's core form is (projectId, engineType, engineVersion, path, device, apiVersion, info), `qvr_ngx_abi.h:95`; the Vulkan one presumably has instance, physical device, device in the device's place, `_Ext` with the two proc-address functions | unknown 1 |
| Resources | `Set(name, void*)` with `NVSDK_NGX_Resource_VK` {union {view, image, subresource range, format, width, height}, type 0 = image view, bool ReadWrite}, `nvsdk_ngx_defs_vk.h:26-100`. The struct has **no layout field** | [H] |
| Image state | Inputs: usage SAMPLED, in a sampled-image state; output: usage STORAGE, storage state; NGX puts them back (DLSS guide 3.4). So `SHADER_READ_ONLY_OPTIMAL` and `GENERAL` [I] | [H] |
| Command buffer | NGX changes its state: every bound pipeline, set and dynamic state is lost after an evaluate (guide 5.2.5, 5.4). Must be outside a rendering scope [I] | [H] |
| Release | Only when no command buffer that used the feature is in flight (guide 5.5); today "idle, then free" (343-352, else 0x887A0005) | [H] |
| Device creation | Instance and device extensions must be enabled **before** NGX starts. Strings in the three DLLs: `VK_NVX_binary_import`, `VK_NVX_image_view_handle`, `VK_KHR_push_descriptor`, `VK_KHR_buffer_device_address` or `VK_EXT_buffer_device_address`, `VK_KHR_get_physical_device_properties2`, `VK_EXT_debug_utils` (labels) | [H] |
| Thread safety | None: one thread at a time in NGX (header l.16) | [H] |
| Module ABI | `qvr_dlss_abi.h` is version 4: `init(void* device, ...)` has one pointer, resources are `ID3D12Resource*`. Vulkan: instance, physical device, device, two proc-address functions, command buffer, image descriptions: version 5 | [S] |
| Build check | `Misc/quakevr/dlss_module_check.py` (no NVIDIA import or string in the module) still holds | [S] |
| Linux | Same API; the core is the driver's `libnvidia-ngx.so.1` [I], the feature files `libnvidia-ngx-dlss.so.*`. `vr.cmake:555-566` builds the module on Windows only | [H] files |

Gains: the depth copy can go (pass the depth image's depth-aspect view), five shared images a view become the output alone, and the
start still takes ~2 s on a job (233-257): NGX init now shares the engine's device, so it must not run beside another NGX call.

What NGX keeps from the frame: jitter phases (440), reset, motion scale, `kFlagDepthInverted` (reversed Z), rows. Rows are GL's bottom-up
today and the vertical signs of jitter and motion are set for that; top-down rendering flips both (`dlss_test.sh`, `dlssrows_test.sh` judge it).

### 3.2 Frame generation (`vr_dlssfg.cpp` 1224)

| Question | Answer |
|---|---|
| API | Feature 11, `CreateFeature` + `EvaluateFeature`, parameters `DLSSG.*` exactly as today (`qvr_dlss_module.cpp:395-523`; list in `nvsdk_ngx_helpers_dlssg_vk.h:62-189`), resources as `NVSDK_NGX_Resource_VK*` |
| Vulkan version | 1.1 or newer (FG guide, project requirements) |
| Extensions | `nvngx_dlssg.dll` exports 13 Vulkan functions but **neither extension query**; its strings: `VK_NVX_binary_import`, `VK_NVX_image_view_handle`, `VK_KHR/EXT_buffer_device_address`, `VK_EXT_debug_utils`. **No `VK_NV_optical_flow`** in it. What the core answers for feature 11 is unknown 2 |
| `DLSSG.BackbufferFormat` | a `VkFormat`, not DXGI's (guide): 28 becomes 37 (`R8G8B8A8_UNORM`), 24 becomes 64 (`A2B10G10R10_UNORM_PACK32`), 10 becomes 97 (`R16G16B16A16_SFLOAT`). `qvr_dlss_module.cpp:414` |
| Queue | any non-copy queue (guide). Evaluate on the render queue after post-process |
| Who owns the swapchain | **The game.** NGX neither presents nor paces (guide ch. 7: "responsibility of your application"). Our present thread (1341-1403) stays |
| Swapchain | generated images + real + one on screen: `minImageCount` 3 for 2x, 5 for 4x (today kMaxImages 4, kQueuedPairs 2); `IMMEDIATE` for tearing, `FIFO` for vsync; a mode change without a new swapchain needs swapchain_maintenance1 (yes on the 4090) |
| Threads | `vkQueuePresentKHR` needs the queue **and** the swapchain externally synchronised, `vkAcquireNextImageKHR` the swapchain [I]: the present thread must own acquire and present, on its own `VkQueue` |
| HDR | the guide says scRGB is **not** a valid input: colours must be encoded to 0..1, HDR10 (PQ) recommended. Today scRGB is scaled so that the brightest value is 1 (`inputGain` l.79; past ~2 the motion estimate smeared, l.74-78) and scaled back in the painter. Keep the scale, or make HDR10 the frame-generation path |
| Matrices | `camera()` 550-581 negates clip y and maps z to 0..1 for D3D. If the Vulkan renderer's own clip space is 0..1 the z step goes; y depends on how the viewport is flipped |
| HUD-less copy | `VR_FrameGenView` 1184-1224 calls `GL_PostProcess()` early, in the middle of `R_RenderView` (`gl_rmain.c:2398`), and restores the FBOs by `glGet`. Vulkan: an explicit graph step (post-process into an owned image, copy, go on drawing on top) |
| Off when | splitscreen (l.234), menu, console, loading (276), VR |

### 3.3 DLSS in the headset
Not built (TEMPORAL.md:106-113: an estimated 3-4.7 ms for two 3292x3524 eyes on a 4090). Vulkan removes the bridge as an obstacle, not the cost.

## 4. NVIDIA Reflex (`vr_reflex.cpp` 514, `external/nvapi/nvapi_reflex.h`)

| Today (NVAPI on the D3D12 device) | `VK_NV_low_latency2` (spec version 3 in the SDK header, l.24480-24600) |
|---|---|
| `SetSleepMode` (`applySleepMode` 161): on, boost, minimum interval µs | `vkSetLatencySleepModeNV` {lowLatencyMode, lowLatencyBoost, minimumIntervalUs}: the same fields |
| `Sleep` (blocks), called at the frame's top (`host.c:1153`) | `vkLatencySleepNV` **signals a timeline semaphore**; the CPU waits for it with `vkWaitSemaphores` |
| `SetLatencyMarker` (193): 0..5 and 6 = input sample (`host.c:1165, 1355, 1356`) | `vkSetLatencyMarkerNV`, `VkLatencyMarkerNV` 0..6 are **the same numbers** (+ 8..11 out of band); each carries a `presentID` |
| `GetLatency` (213) | `vkGetLatencyTimingsNV`: the same times in µs |
| works on a device | works on a **swapchain** made with `VkSwapchainLatencyCreateInfoNV`; submits and presents carry the id (`VkLatencySubmissionPresentIdNV`, `VkPresentIdKHR`) |
| `VR_ReflexPresent` replaces the swap (`gl_vidsdl.c:1794`, `gl_vidsdl_loading.c:24`) | one present path for everyone |
| generated frames counted by the driver's limiter, so our own cap (TEMPORAL.md:206-214) | the present queue named out of band (`vkQueueNotifyOutOfBandNV`); whether the limiter then counts right: to test |

Reach: NVIDIA only, as now. `VK_AMD_anti_lag` would be AMD's; not on this PC. `VR_ReflexPaces` (`cl_host.c:527`) is unchanged.

## 5. HDR output (`vr_flathdr.cpp` 1050)

| Today | Vulkan |
|---|---|
| The frame in a float window target RGBA16F, shown as scRGB by the bridge's swapchain (NVIDIA + Windows, `bridgeAble` 300, `unavailableReason` 903) | A swapchain of `R16G16B16A16_SFLOAT` + `VK_COLOR_SPACE_EXTENDED_SRGB_LINEAR_EXT` (1000104002), or `A2B10G10R10` + `VK_COLOR_SPACE_HDR10_ST2084_EXT` (1000104008), when `vkGetPhysicalDeviceSurfaceFormatsKHR` lists it. Any vendor, Linux where the compositor offers it |
| "Is HDR on, how bright": DXGI `IDXGIOutput6::GetDesc1` 216-281 | **No Vulkan query.** Keep the DXGI call on Windows; Linux: fallback peak 1000 nits (l.52) or the slider |
| HDR toggled, window moved | a new swapchain; formats asked again on `VK_ERROR_OUT_OF_DATE_KHR` or the 1 s display poll |
| SDR picture also written into GL's back buffer (`VR_FlatHdrResolve`, for screenshots, OBS) | screenshots read our own image (section 9); OBS sees the HDR swapchain |
| Commands `vr_flathdr_info`, `vr_flathdr_test`; `flathdr_test.sh` compares D3D's image with GL's | compare the swapchain pass's output with the SDR target |

Not known: which formats this PC's surface offers (the saved `vulkaninfo` JSON has no surface part): unknown 5.

## 6. Upscaling, foveation, space warp

### 6.1 FSR 1 and NIS (`vr_upscale.cpp` 930)
Plain passes, no vendor API. EASU fragment, compose + RCAS fragment (uniform locations 0-5, textures 0, 1); NIS compute 32x24 blocks,
group 128, 18 float + 2 int uniforms (locations 0-19), image binding 7 (rgba8 or rgba16f), two 64-entry RGBA32F coefficient textures.
20 uniforms = 80 bytes: push constants. `#define sampler2D(texture, sampler) texture` (l.231) undoes the headers' separate samplers, which
Vulkan GLSL has: remove it. `edgeDrawnPart` (449) blits an image **onto itself**: needs `GENERAL` layout or a copy through another image.
NIS is off on ES (l.333); the Quest has the storage formats in Vulkan (CAPS.md).

### 6.2 Foveated shading, PC (`vr_foveated.cpp` 683)

| Today: GL_NV_shading_rate_image | VK_KHR_fragment_shading_rate |
|---|---|
| R8UI, a texel per 16x16 pixels, values index a palette of 3 (1x1, 2x2, 4x4; l.45-62, 79) | an `R8_UINT` attachment, texel size 16x16 on the 4090 (min = max). **No palette**: the value is the rate, `log2(w)*4 + log2(h)`: 0, 5, 10 [I] |
| CPU fills it (`computeRates` 126), upload l.231 when the centre moves | the same bytes, other values |
| Bound by hooking `GL_BindFramebufferFunc` (298), switched on per scene FBO (390, 427), `glGet` 0.2-0.4 ms CPU an eye (l.419) | part of the rendering scope (`VkRenderingFragmentShadingRateAttachmentInfoKHR`); the hook and its cost go |
| `glEnable(SHADING_RATE_IMAGE)` any time | **every pipeline** drawn in such a scope needs `VK_PIPELINE_CREATE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR` [I]: one more bit in the pipeline key, or always set where the device has the feature |
| NVIDIA only (`supported()` 352) | also AMD RX 6000 and later, Intel Arc, Quest [I] |
| Layered single pass: one image a layer | `layeredShadingRateAttachments` true on the 4090; ask |

`maxFragmentShadingRateCoverageSamples` is 16 on the 4090: with MSAA 4x a 4x4 rate (64 samples) is not available and falls to at most 2x2;
ask `vkGetPhysicalDeviceFragmentShadingRatesKHR`. Pattern hints, gaze centre (99, 600) and presets (173-182) are plain CPU code: kept.

### 6.3 Foveation, Quest (`vr_backend_openxr_quest.cpp:191-204, 312-324`, `vr_foveated.cpp:495`)

| Today, GLES | Vulkan |
|---|---|
| `XrSwapchainCreateInfoFoveationFB.flags` = `SCALED_BIN` (l.202) | `XR_SWAPCHAIN_CREATE_FOVEATION_FRAGMENT_DENSITY_MAP_BIT_FB` [I] |
| the driver applies it to the texture (`GL_QCOM_texture_foveated`) | the runtime hands out a density map per image: chain `XrSwapchainImageFoveationVulkanFB` (`openxr_platform.h:679`: image, width, height) into `xrEnumerateSwapchainImages`, make views, attach it to **our** rendering scope (`VK_EXT_fragment_density_map`) |
| no pipeline change | pipelines need the density-map flag [I]; the eye image may be subsampled: only a subsampled sampler may read it |
| changing the level on images in use crashed in `xrEndFrame` (new swapchains made instead: `vr_backend_openxr_frame.cpp:163-167`) | the map's contents are the runtime's; whether a level change is safe: test again |

The 4090 has no density map and the Quest has both: PC and Quest need **two** foveation paths, or the Quest also uses the shading-rate
attachment (x0.59 where the map gives x0.80: PROBES.md, 4.3; its look isn't judged, and one device can't have both on).

### 6.4 Space warp (`vr_spacewarp.cpp` 659)
A fragment pass writes motion (RGBA16F: NDC now minus then, z the GL NDC depth) and depth (`gl_FragDepth = 1 - near/z`) into the runtime's
images. GL-only assumptions to redo: NDC z -1..1 (1-2n/z, l.47-100), y up, `glGet`-free depth func put back by `gl_clipcontrol_able` (487),
stencil read by texture mode (474: in Vulkan a separate stencil-aspect view), FBO cache of 12 (115, 220), a `glReadPixels` check (344). Runtime images
arrive in `COLOR_ATTACHMENT_OPTIMAL` / `DEPTH_STENCIL_ATTACHMENT_OPTIMAL` and must go back so [I]. The sign of y and the depth range Meta expects for
Vulkan are not in any header here: unknown 6; `vr_spacewarp_check` and `spacewarp_test.sh` are the judges.

## 7. Dear ImGui (`vr_imgui.cpp` 507)

GL touches it in few places: `ImGui_ImplSDL2_InitForOpenGL` (182), `ImGui_ImplOpenGL3_Init` (188), the draw with saved and restored state (404-469),
called last in `GL_EndRendering` (`gl_vidsdl.c:1778`).

| Matter | Fact |
|---|---|
| Windows | 24 `ImGui::Begin` in 9 tools (12 files): Armour, Death (+ overlay), Loadout, Reload, Rig (15 windows), Texture Tweaks, Wave Editor, Weapon, Weather Studio. None touches GL except below |
| Raw GL | `vr_texstudio_window.cpp:851, 864` turn blending off and on in a draw callback; `:857` and `vr_weatherstudio.cpp:326` give a GL texture name as `ImTextureID`; `vr_weatherstudio.cpp:313-321, 711` make the texture by hand |
| In Vulkan | `ImTextureID` = a `VkDescriptorSet` from `ImGui_ImplVulkan_AddTexture(view, layout)`, freed only after the frames in flight. Blend off = our own pipeline with the backend's layout, bound in the callback (blend is baked, `imgui_impl_vulkan.cpp:1017`); sampler callbacks exist (540-541) |
| Stock backend 1.92.8 | dynamic rendering supported (`UseDynamicRendering`), functions through `ImGui_ImplVulkan_LoadFunctions` (no loader link). Traps: texture updates end in **`vkQueueWaitIdle`** (l.914), needs the queue lock; one `VkDeviceMemory` each allocation; one target format a pipeline, but we draw to the window (8 bit), the HDR float target (431) and the Wave Editor's panel (`vr_waveeditor.cpp:1672`) |
| Alternative | our own renderer over the engine's Vulkan layer: vertex/index ring, one pipeline key per target, ImTextureID = the engine's texture handle. Removes every trap above |

## 8. Profilers

### 8.1 The in-game profiler
`vr_profile.cpp` (1565) has no GL call of its own: it goes through `struct View` (`vr_profile_view.hpp:9-29`), filled in
`vr_profile_client.cpp:417-451`.

| View entry | GL | Vulkan |
|---|---|---|
| `push`, `pop`, `depth` | debug groups, `GL_DEBUG_GROUP_STACK_DEPTH` | `vkCmdBegin/EndDebugUtilsLabelEXT`; **no depth query**: count ourselves, per command buffer |
| `generate(n, ids)` | `glGenQueries` | indices in a `VkQueryPool` |
| `stamp(id)` | `glQueryCounter` | `vkCmdWriteTimestamp2` into the **current command buffer**: the seam needs one |
| `ready`, `result` | `GL_QUERY_RESULT_AVAILABLE`, 64-bit ns | `vkGetQueryPoolResults` with availability, no wait, a frame's range in one call |

Rules that bite:
- Units. Results are taken as **nanoseconds** (`gpuScopeMs` 425): multiply by `timestampPeriod` (**52.08 on the Quest**, 1 on the PC [I]) and mask to `timestampValidBits` (48 on the Quest).
- A timestamp written **inside a multiview rendering scope uses as many consecutive queries as there are views** [I]. The single-pass stereo path: write outside the scope, or reserve two.
- Tilers: on the Quest a begin before the pass and an end inside gave ~8,900 ms spans (dropped, 421-424). In Vulkan write at scope borders only.
- A query must be reset before each use: `vkResetQueryPool` (host query reset: yes on both, CAPS.md).
- `dynres::gpuFrame` (`vr_profile_client.cpp:409`) feeds dynamic resolution from these times, every frame's eyes: not optional.
- Cost today: ~190 GL calls on a phase frame (1 in 8), about 1 µs a call on the Quest; every scope's queries 0.12 ms of the eyes on the PC (1529-1531).

`vr_profile_glcalls` (time inside GL calls by 11 kinds, through macros in `glquake.h` and `vr_profile.h`) has no meaning over a recorder; its
successor counts recorded commands (draws, barriers, pipeline and set binds). `vr_gl_passes` maps to rendering scopes.
Names: 82 files, 360 lines use markers, scopes or labels; none has to change.

### 8.2 Tracy (`vr_tracy.cpp` 1117; builds `release-tracy`, `release-tracyfull` only)
Uses Tracy's C API with its own ring of 4096 GL queries (79, 261-314), not `TracyOpenGL.hpp`. Keep that and change the type:

| | Now | Vulkan |
|---|---|---|
| context | `GpuContextType::OpenGl`, period 1, one clock read at connect (drifts) | `GpuContextType::Vulkan` (`TracyQueue.hpp:524`), period = `timestampPeriod` |
| clock | `glGetInteger64v(GL_TIMESTAMP)` | PC: `vkGetCalibratedTimestampsKHR`, flag `GpuContextCalibration` = 1 (537) and `___tracy_emit_gpu_calibration` {gpuTime, cpuDelta, context} (`TracyC.h:209, 263`). Quest: no such extension: `___tracy_emit_gpu_time_sync` (264) from a submitted stamp now and then |
| D3D12 lanes (770, 784) | the bridge's two queues | lanes for the present queue and any async queue |

`TracyVulkan.hpp`: its first constructor submits and waits for the queue 2-3 times, the host-calibrated one asserts without calibrated timestamps (**so not
on the Quest**), it owns a 64K pool, and it sees only what its macros wrap. Our scopes already call the C API: not needed.

### 8.3 Memory and GPU statistics

| File | GL today | Vulkan |
|---|---|---|
| `vr_vram.cpp` 796 | tries every GL name until 4096 misses, asks sizes by GL 4.5 queries, sorts by label words into 18 kinds (325-346); none on the Quest (l.770) | the engine's own registry of images and buffers with name, size, format; `VK_EXT_memory_budget` for the total (**PC only**). Works on the Quest for the first time |
| `vr_gpustats.cpp` 714 | none: NVML (device **index 0**, l.88), Windows' PDH counters by engine type names (238-249) | unchanged; choose the NVML device by `deviceUUID`. PDH's names for Vulkan's queues: check |
| `vr_gfxpresets.cpp:772-861` | integrated or not, Quest 2 or 3, from `GL_RENDERER` words | `deviceType`, `vendorID`, `deviceName`. Keep two rules by name: Strix Halo is integrated but treated as a desktop card; "Adreno (TM) 6" = the Quest 2 level. `vr_igpu_test`'s names need Vulkan's spellings |
| `vr_bench.cpp:501` | writes `gl_renderer` in the JSON | the same key kept, or the bench scripts change |

## 9. Picture capture, OBS, video, voice notes

| Feature | Today | Vulkan |
|---|---|---|
| `screenshot`, `vr_screenshot_frames`, voice notes' picture, `vr_framedump` (JPG sequence, `vr_highlights.cpp:651`) | all through `VID_ReadLastFrame` (`iw/gl_vidsdl_loading.c:59`): `glReadPixels` of the **front** buffer if presented, else the back one | a presented swapchain image cannot be read. Compose into an **owned window image** that outlives the present; read it through a staging buffer. The `vid_lastpresented` / front / back logic (`gl_vidsdl.c:102, 1780, 1797`) goes, and the Quest can take the loading backdrop too (`VID_LoadingLastFrame` 38-46 refuses there) |
| Rows | bottom first, RGB packed; the writers flip | top first, RGBA: the readers' `upsidedown` flags change |
| PNG on the pool | already off the main thread (`vr_voicenotes.cpp:233-242`; before that 114-122 ms, ROUND21_2026-09) | unchanged |
| Asynchronous readbacks in play | `vr_gatepicture.cpp:596-673`, `vr_envmap.cpp:373-413`: pack buffer and map | copy to a host-visible buffer, read when the frame's fence is done |
| About 30 other files with `glReadPixels` or `glGetTexImage` | tests and one-off captures | one helper `readImage(image, rect)` that submits and waits |
| OBS | hooks the GL swap of the desktop window; the VR mirror layer (OpenXR-Layer-OBSMirror) reads D3D only and got nothing from GL | OBS's Vulkan layer is installed here (1.3.216; the loader warns that it is older than 1.4). The mirror layer with Vulkan: unknown 8 |
| Quest | nothing in the app | nothing |

## 10. Debuggers, validation, driver messages

| Item | Today | Vulkan |
|---|---|---|
| RenderDoc | `vr_renderdoc.cpp` 404: in-app API, never loads the DLL; explicit `StartFrameCapture` on GL's context (186-211) because the trigger took the driver's own layered D3D12 swapchain | device pointer = `*(void**)instance` (the dispatch table) [I]. RenderDoc works as the layer `VK_LAYER_RENDERDOC_Capture`: enabled by `ENABLE_VULKAN_RENDERDOC_CAPTURE=1` (`F:/RenderDoc/renderdoc.json`). The registry here points at a missing `C:\Program Files\RenderDoc\renderdoc.json`, so a capture needs `VK_ADD_IMPLICIT_LAYER_PATH` for that run [I] or the owner's OK to register. It hides extensions it does not know [I]: the device must start without the NVIDIA ones |
| "A frame debugger is here" | `Sys_GraphicsDebuggerPresent`: two DLL names (`sys_sdl_win.c:1032`), always no on Linux (`sys_sdl_unix.c:921`) | `vkGetPhysicalDeviceToolProperties` (core 1.3) on every platform |
| Labels | `GL_BeginGroup` (`gl_vidsdl.c:1099`), `GL_ObjectLabelFunc` on 63 lines of 33 files | `vkCmdBeginDebugUtilsLabelEXT`, `vkSetDebugUtilsObjectNameEXT`; only while the extension is on |
| `-gldebug`, `-diagnostics` | `GL_DebugCallback` (`gl_vidsdl.c:1142-1216`): synchronous, so the caller's stack is named once each (64 stacks); `gl_debug.log` with counts per id (`vr_diagnostics.cpp:365`) | the validation layer + `VkDebugUtilsMessengerEXT`: called on the thread of the faulty call, so stacks work. The layer is not on players' PCs: ship it beside the OpenXR one (`quakevr/xr_layers/`, same idea) or `-diagnostics` gets driver messages only. Its DLL is 20.6 MB |
| `glGetError` by start-up step and pass | `VR_GLErrorsSay`, `vr_eyecheck.cpp` | validation in tests; `VkResult` checks in play |

## 11. Start-up safety and crash reports (`vr_glsafe.cpp`, `vr_eyecheck.cpp`, `vr_crash*.cpp`)

The report's graphics part is a table of 3 functions (`crash::Graphics{describe, markCrash, recent}`, attached at `vr_glsafe.cpp:606`); the driver
line is built at `gl_vidsdl.c:1591`. Written after an RX 7900 XTX crashed inside AMD's driver.

| Part | Vulkan |
|---|---|
| Breadcrumbs `VR_GLStep` (24 kept; `gl_startup.log`, written before each call) | keep; the steps become instance, device, swapchain, allocator, pipelines. Add the **enabled layers**: overlays are the usual crash inside a Vulkan driver call, and 10 are installed here |
| Automatic safe mode (`judgeLastStart`, 300-337; a start that died before its first map) | keep |
| What safe mode turns off (341-363): buffer storage, bindless, multi-bind, clip control, layered shadow casters, debug output, MSAA, 8192 atlas, vertex-only programs | a new list: descriptor indexing path, indirect count, dynamic-state extensions, async queues, pipeline cache or binaries, MSAA, atlas size, foveation, all NVIDIA extensions |
| Vendor rules `amdDefaults` = bindless off (371), `intelDefaults` = no vertex-only programs (378) | **start empty**: both are GL-driver faults |
| `-glescompat`, `-glesdebug`, `vr_gles_report`, `esDone` / `esPending` tables (385-505, 1852-1930) | the ES profile goes; what stays useful is "act as the Quest": 7 sets, no memory budget, no extended dynamic state 3 |
| Program-cache packs set aside after a crash (680-688) | the same for `VkPipelineCache` data |
| Programs first made in play counted (`notePlayCompile` 520) | the same for pipelines: more important, as blend, formats and samples now make pipelines |
| "OpenGL answers no more" (`vr_eyecheck.cpp:275-312`: a `glGet` a second, `glGetGraphicsResetStatus`) | `VK_ERROR_DEVICE_LOST` from submit, wait, acquire or present, at once. Then `VK_EXT_device_fault` (**both** devices) for the address and reason, NVIDIA checkpoints on the PC |
| The black-eyes ladder of the Quest 2 (3 ways, `eye_way.txt`; 24 rows a look by `glReadPixels`) | keep the ladder; the read becomes a copied strip read a frame later |
| `gl_vendor`, `gl_renderer`, `gl_version` strings | `vendorID`, `deviceName`, `driverInfo` (`VkPhysicalDeviceDriverProperties`) |

## 12. The desktop window's present (shared by all of the above)

- Order today (`gl_vidsdl.c:1770-1803`): post-process, frame resources released, ImGui, HDR resolve, `VR_FrameDrawn`, swap or bridge, `VR_MirrorPresented`, RenderDoc.
- In VR the window must never hold the headset: interval 0 (`vr_main.cpp:3770`), at most once a monitor refresh (`VR_SkipSwap` 3691-3764), and a detector for NVIDIA's
  background frame cap, which held `SwapBuffers` and with it `xrEndFrame` for 88-90 ms (`vr_mirrorcap.cpp`; ROUND22:8695-8722 [M]).
- Vulkan: acquire with timeout 0 and skip the mirror when no image is free; `MAILBOX` or `IMMEDIATE`; submit and present on a second queue so that a held present cannot delay
  the queue given to OpenXR. The driver's cap acts on Vulkan too [I]: keep the detector until measured.
- `XrGraphicsBindingVulkanKHR` (`openxr_platform.h:225`) names **one queue** (family, index). The runtime may use it inside `xrBeginFrame`, `xrEndFrame`, acquire and release: no other
  thread may submit to it meanwhile [I].
- vsync cvar: 0 = IMMEDIATE (tearing) or MAILBOX, 1 = FIFO, -1 (adaptive) = FIFO_RELAXED; 2..4 (`gl_vidsdl.c:785-808`, `vr_main.cpp:3957` allow ±4) has no present mode: pace by present wait or drop.
- No swapchain while the window is 0x0 (minimised), a new one on resize or `OUT_OF_DATE`; GL had neither case.

## 13. Doom (`vr_doom.cpp`, `qvr_doom.dll`)
No graphics API in the DLL: `qvr_doom_frame` returns 320x200 RGBA rows, top first (`doom/qvr_doom_api.h` version 1). The picture enters by `gfx::ensurePicture` and `gfx::updatePicture`
(1840-1843, only on a new Doom frame), is drawn into a `gfx::RenderTarget` of 3x (1847-1857) and shown by `gfx::draw` (1865-1878), also on the gadget (`vr_gadget.cpp:1683, 1828`).
Whoever ports `vr_gfx_gl.cpp` ports Doom. One point: `updatePicture` is a whole-image upload in the middle of a frame: ring staging and a copy **before** the rendering scope that samples it.
Windows only by its CMake target (570-582), not by graphics.

## 14. Measured costs that Vulkan changes

| Cost today | Value | Source | After |
|---|---|---|---|
| CPU "dlss" scope | 0.390 ms (inputs 0.205 with unlock 0.203 inside, d3d 0.171, output 0.015) | ROUND28 dlsscpu | NGX 0.09-0.12 ms + barriers |
| GPU "dlss" | 0.61-0.62 ms | same | the network the same; less the copies |
| `xrEndFrame`, Virtual Desktop GL | waits for the GPU: p50 0.59 ms | ROUND22:11620-11663 | unknown 7 |
| same, a 120 Hz run, 4090, 3292x3524 an eye | `xrEndFrame` 4.98 ms (pacing in it), our CPU 0.84, eyes GPU 2.1-2.3; 2631 of 3015 hitches in the submit | ROUND21_2026-09:14083-14088 | to compare against |
| a held window present | 88-90 ms in `xrEndFrame` | ROUND22:8695-8722 | separate queue |
| `GL_TIMESTAMP` read after the eyes | 0.5-1.4 ms (0.011 at the frame's start) | ROUND22 | no drain |
| Foveation's `glGet` | 0.2-0.4 ms CPU an eye | `vr_foveated.cpp:419` | 0 |
| `Present` with a full queue | 2.8, 5.6 or 8.3 ms, other threads' calls held | `vr_d3dbridge.cpp:805-807` | present wait instead of guessing |

## 15. Order of work that the dependencies ask for

1. Device and swapchain: extension probe with "treated as absent" switches, two queues, owned window image, present path (12), labels, messages, breadcrumbs (10, 11).
2. Timestamps behind `View` (8.1): dynamic resolution and every benchmark need them.
3. `readImage` and `VID_ReadLastFrame` (9): every picture test needs them.
4. ImGui, RenderDoc, Tracy, VRAM registry.
5. Foveation PC, FSR, NIS; HDR swapchain.
6. DLSS module ABI 5, SR; then Reflex; then frame generation with the present thread.
7. Quest foveation and space warp, on the device.

The bridge can be deleted in step 1: nothing after it uses D3D12. HDR output is then off until step 5, DLSS, Reflex and frame generation until step 6.

## 16. Unknown, and how to find out

1. The core's `NVSDK_NGX_VULKAN_Init_ProjectID` (and `_Ext`) argument list. Read the call in the SDK's static library, or try it in a small program; a wrong guess crashes.
2. Extensions the core names for feature 11, and whether frame generation starts without `VK_NV_optical_flow`.
3. Whether enabling `VK_EXT_buffer_device_address` is ever asked for: it may not be on together with the core 1.2 feature [I].
4. Whether an NVX extension on the device costs anything when DLSS is off.
5. The surface formats and colour spaces with Windows HDR on (needs a window: not run here).
6. Meta's sign of y and depth range for space warp in Vulkan.
7. `xrEndFrame` in Virtual Desktop, SteamVR and Meta Link with a Vulkan session.
8. OpenXR-Layer-OBSMirror with a Vulkan session.
9. Quest 2, 3S, AMD, Intel, Steam Frame: no capability dump.

## 17. Not read

`vr_profile_panel.cpp`, `vr_profile_server.cpp`, `vr_profile_systems.cpp` (1245 lines), the GL wrapper macros of `glquake.h` and `vr_profile.h` in full, `vr_gadget.cpp`, the ~30 readback sites (seen by search), the test
scripts' bodies, `vr_flatlook.cpp`, the OpenXR backend beyond foveation, the NGX programming guides beyond their Vulkan, state, presentation and HDR parts. `vr_glsafe.cpp`: 1-130, 300-780 and 1640-1960 only. No game run, no test
run, no Vulkan call made. `scratch/interop_dlss_guide.txt` and `interop_dlssfg_guide.txt` are text copies of NVIDIA's guides: do not commit them.
