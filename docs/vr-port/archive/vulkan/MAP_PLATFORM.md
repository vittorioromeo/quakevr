# Map: platform, window, OpenXR, build (OpenGL today, Vulkan's demands)

Tree: `C:/OHWorkspace/qvr-agents/vulkan`, branch `agent/vulkan`, 2026-12-25. Paths are relative to it; `vr/` means `Quake/vr/`.
Read from the sources, nothing built or run for this map except two read-only probes (`scratch/map_platform_probe.py`: DLL exports and
versions; `scratch/map_platform_wsl.sh`: WSL packages). Marks: no mark = read in the tree or measured; **[S]** = from the Vulkan/OpenXR
specifications as remembered, not tried here; **[?]** = open. What was not read is in section 8. Device features: [CAPS.md](../../vulkan/CAPS.md).

## 0. The shape in ten lines

1. One OS window, one GL context, every GL call on the main thread. No shared context, no loader thread, no second window: `SDL_CreateWindow`
   only at `gl_vidsdl.c:442,639,642`, `SDL_GL_CreateContext` only at `:701,711`.
2. The graphics device is made in `VID_Init` (`host.c:1602`); **VR starts later**, in the first frame (`vr/vr_main.cpp:3295-3326`) or while shaders load
   (`:1993-2013`), may stop and start many times in one process, on different OpenXR runtimes (`vr/vr_backend_openxr.cpp:169-231`).
3. No code rebuilds all GPU objects: `VID_Restart` keeps the window and the context (`gl_vidsdl.c:904-949`), `VID_ReplaceWindow` keeps the context (`:422-488`).
4. The backend boundary is raw GL names (`unsigned`), images' origin lower left (`vr/vr_backend.hpp:226-313`).
5. Colours are gamma-encoded everywhere; the sRGB eye images take them unconverted (sRGB write encoding off).
6. Windows + NVIDIA has a D3D12/DXGI present beside GL (HDR, Reflex, DLSS, DLSS-G): GL interop, 83.7 KB of it in `vr/vr_d3dbridge.cpp`.
7. Quest: ES 3.2, foveation by scaled bins, no window image in VR. Corrected by the critic: **one image an eye**, each drawn in its own pass; the two-layer image
   (multiview) exists only with `vr_stereo_single 1`, whose default is 0 (`vr/vr_cvars.inc:893`; no preset sets it) (`vr/vr_backend_openxr_frame.cpp:394-399`).
8. The dedicated build has no renderer; the same exe with `-dedicated` skips `VID_Init` but still links the GL library.
9. Headless tests are a hidden window with a real GL context, not a windowless one.
10. Everything Vulkan needs from the OpenXR headers, SDL2 and the NDK is in place already; volk, VMA, a glslang for the engine and Android validation layers are not.

## 1. Window and context

### 1.1 Creation, order, modes (`Quake/gl_vidsdl.c`, 2287 lines)

| What | Where | Vulkan |
|---|---|---|
| Host order: filesystem, cvars, server, `VR_ServerInit`/`VR_ClientInit` (cvars, commands), menu, **`VID_Init`**, input, texture manager, draw, renderer, sound | `host.c:1524-1635` | The XR instance could be made any time after `VR_ClientInit` (`:1573`) |
| `VID_Init` order: cvars read early from the config, `VR_BeforeVideoInit` (Linux), diagnostics, `VID_SetMode`, `VID_ApplyVSync`, icon, `GL_Init`, `GL_SetupState` | 1993-2202 | Loader + instance, window, surface, device, swapchain, pipelines |
| Attributes: depth 24 (fallback 16) stencil 8; core 4.3; ES 3.2 on Android; debug flag in `!NDEBUG` or diagnostics | 605-641 | None: the window has no depth. `SDL_WINDOW_VULKAN` in place of `SDL_WINDOW_OPENGL` (615-618); the two exclude each other |
| Window flags HIDDEN, RESIZABLE, BORDERLESS; min 320x240; `-windowpos` | 615-618, 113-125 | Same. Resize: `VK_ERROR_OUT_OF_DATE_KHR` / `SUBOPTIMAL`, extent 0x0 when minimised (no swapchain can be made: skip) [S] |
| Fullscreen: SDL exclusive (`vid_fullscreen`) or desktop (`vid_desktopfullscreen`), `vid_borderless` | 198-211 | SDL's window modes as they are. `VK_EXT_full_screen_exclusive` only if exclusive flip is wanted |
| Failure: second try with default attributes, only to word the `Sys_Error` | 710-733 | Loader missing, no device, version below, missing feature: four messages |
| Version gate: PC 4.3, ES 3.2 | 83-87, 1599-1618 | 1.3 on both (CAPS.md). README.md:62 and docs/INSTALL.md:28 say "OpenGL 4.3" |
| Drawable size | `SDL_GL_GetDrawableSize` in `vr/iw/gl_vidsdl_loading.c:14`, elsewhere `SDL_GetWindowSize` (737) | The surface's extent |
| `vid_restart`, mode change, `vid_test` | 904-956 | Swapchain and render targets again; device kept |
| `vid_vsync` | 785-808: swap interval clamped to -4..4, negative = adaptive; 0 in VR (`vr/vr_main.cpp:3770-3779`) | See 1.3 |
| `vid_fsaa`, `vid_fsaamode` (sample shading) | 829-851, 1521 | Samples and `minSampleShading` are pipeline state: every scene pipeline again |
| `gamma` (min 0.1), `contrast` | 298-317: shader only, no hardware ramp | Nothing to do |
| `vid_width/height/refreshrate/saveresize` | 198-211 | Same |
| Icon through the HWND | `pl_win.c:53` | Same |
| Discrete GPU on laptops: `NvOptimusEnablement`, `AmdPowerXpressRequestHighPerformance` exports | `sys_sdl_win.c:83-84` | **No effect on Vulkan's device list [S]**: choose the device ourselves (discrete first), except where the XR runtime names it |
| DPI awareness | `sys_sdl_win.c:822-827` | Same |

Defaults: vid_fullscreen 0, 800x600, 60 Hz, vid_vsync 0, vid_fsaa 0, vid_fsaamode 0, vid_desktopfullscreen 0, vid_borderless 0.

### 1.2 `GL_Init` (1567-1697), step by step

| Step | Lines | Vulkan |
|---|---|---|
| Function tables (core, buffer storage, multi-bind, bindless, clip control) | 153-193, 1229-1267 | Device-level `vkGetDeviceProcAddr` tables. `SDL_Vulkan_GetVkGetInstanceProcAddr` gives the root: no `vulkan-1.lib`, no volk needed |
| Vendor/renderer/version strings; crash report's GPU line; `gl_info` | 89-95, 1022-1070 | `VkPhysicalDeviceDriverProperties` |
| `GL_CheckExtensions`: 8 capability globals (`gl_anisotropy_able`, `gl_buffer_storage_able`, `gl_multi_bind_able`, `gl_bindless_able`, `gl_clipcontrol_able`, `gl_viewport_layer_able` 0..3, `gl_parallel_compile_able`, `gl_stencilbits`) | 137-151, 1274-1380 | All but anisotropy and viewport layer become constants |
| Limits, `VR_GLLimitsDecide` | 1567-1697, `vr/vr_gllimits.cpp` | Device limits; section 2.3 |
| `GL_InstallFramebufferShadow`: wraps BindFramebuffer, DispatchCompute, BlitFramebuffer, BufferSubData, TexSubImage3D, GenerateMipmap to count passes | `vr/iw/gl_vidsdl_fbshadow.c` | Counted where passes are recorded |
| SSBO/UBO alignment (`-tracecompat`: 256) | 1567-1697 | Device limits |
| Programs, asynchronously or at once; `VR_PrecompilePrograms` | 1678-1684 | Pipelines on job threads + `VkPipelineCache` |
| `GL_SetupState`: clip control LOWER_LEFT + ZERO_TO_ONE, clear depth 0, GEQUAL; front face CW; seamless cubes | 1537-1560 | Depth range already Vulkan's. Lower-left origin: negative viewport height (core since 1.1 [S]) keeps the winding (way B; see the critic's note at 7.4) |

### 1.3 Frame end and present

`GL_EndRendering` (1770-1803): post-process (skipped on Android in VR: `framebufs.token`), `GL_ReleaseFrameResources`, `VR_ImGuiRender`,
`VR_FlatHdrResolve`, `VR_FrameDrawn`, `VR_GLFrame`, then `VR_SkipSwap` or `VR_ReflexPresent` (D3D12 bridge) or `SDL_GL_SwapWindow`, then
`VR_MirrorPresented`, `VR_RenderDocPresented`.

| Today | Where | Vulkan |
|---|---|---|
| Interval 0 | 785-808 | `IMMEDIATE` (tears, as now) or `MAILBOX` |
| Interval 1 | | `FIFO` (always there [S]) |
| Interval -1..-4 | | `FIFO_RELAXED` where offered |
| Interval 2..4 | | **No present mode does this.** Own pacing, or `VK_KHR_present_id` + `present_wait`, or drop to 1 |
| Interval changed at run time, VR on/off | `vr/vr_main.cpp:3948-3965`, `vr_backend_openxr.cpp:323,408` | New swapchain (or `VK_EXT_swapchain_maintenance1` mode switch) |
| The mirror never blocks VR: `vr_mirror_hz`, one present per monitor refresh at most, unfocused and driver caps detected by timing | `vr/vr_main.cpp:3633-3764`, `vr/vr_mirrorcap.cpp:517` | `vkAcquireNextImageKHR` with timeout 0; `NOT_READY` = no mirror this frame. Never `FIFO` in VR |
| 3 frames in flight by `GLsync` (`FRAMES_IN_FLIGHT 3`), each with a host buffer (8 MB, grows), a device buffer (1 MB) and a garbage list | `gl_rmisc.c:945-969, 1106-1156` | The same shape: a timeline semaphore's value per frame, deferred destruction from the garbage list |

### 1.4 Reads of the window's image

| Reader | Where | Vulkan |
|---|---|---|
| Last frame behind the loading picture: `GL_FRONT`/`GL_BACK` | `vr/iw/gl_vidsdl_loading.c:38` | **A presented image can't be read [S]**: keep an own copy of the composed frame (or compose into an own image and copy to the swapchain) |
| Screenshots: `glReadPixels` RGB, bottom row first | same, 59-76 | Copy to a host-visible buffer; row order and RGBA to be turned |
| `vr_shaderload.cpp` backdrop | 205-268 | As the first |

### 1.5 The loading screen (`vr/vr_shaderload.cpp`, 916 lines): main thread, no thread, no second context

| Part | Where | Vulkan |
|---|---|---|
| Panel 768x192 RGBA drawn on the CPU, bottom row first | 46-52 | Upload |
| To the headset: acquire panel image, `glTexSubImage2D`, release, `endFrame` (quad alone) | 183-201 | Submit before release |
| To the window: blit over the dimmed last frame, GL state saved and restored, **called in the middle of load stages** | 292-392 | A self-contained command buffer + submit + present while the frame's own is not open, or the load's uploads flushed first |
| Load bar `pump()`: after 1 s, then every 0.1 s | 682-783 | Same |
| Shader wait: whole frames of panel alone, no game time passes | 439-475, `host.c:1126-1177` | Pipeline creation on threads gives the same `GL_ShadersPending` answer |

### 1.6 ImGui and the tool windows

No OS windows: the Texture Studio, Weather Studio and Rig Studio are ImGui windows inside the game's window (`vr/vr_imgui.cpp`, 507 lines; no multi-viewport).
ImGui v1.92.8 with the SDL2 and OpenGL3 backends (`vr/vr.cmake:348-362` globs `Quake/thirdparty/imgui/*.cpp`).

| Need | Where |
|---|---|
| `imgui_impl_vulkan.cpp/.h` of the same version added to the folder (**not in the tree**; corrected by the critic: no download needed, the local clone `C:/OHWorkspace/imgui` has it at tag v1.92.8, `backends/imgui_impl_vulkan.cpp`, 110,509 bytes) ; `imgui_impl_opengl3*` out | `vr/vr.cmake:351` |
| `ImGui_ImplSDL2_InitForOpenGL` / `ImGui_ImplOpenGL3_Init` | `vr/vr_imgui.cpp:182,188`; window replaced: 294 |
| State save/restore around `RenderDrawData` disappears | 404-469 |
| Textures shown by GL name need descriptor sets | `vr/vr_texstudio_window.cpp:857`, `vr/vr_weatherstudio.cpp:326` |
| The SDL2 backend already includes `SDL_vulkan.h` | `thirdparty/imgui/imgui_impl_sdl2.cpp:139,886` |

### 1.7 HDR, Reflex, DLSS: the D3D12 bridge (Windows, NVIDIA only)

| File (size) | Does | GL interop | Vulkan's way |
|---|---|---|---|
| `vr/vr_d3dbridge.cpp` (83.7 KB), `.hpp` (160 lines) | D3D12 device + DXGI flip swapchain on the game's HWND; work and present queues; present thread for generated frames; `letGo` gives the window back (new window, `gl_vidsdl.c:422`) | `GL_EXT_memory_object_win32`, `GL_EXT_semaphore_win32` (`.cpp:53-75`), LUID match, vendor 0x10DE (1463) | Not needed for HDR and Reflex. For DLSS either NGX on Vulkan or the bridge kept through `VK_KHR_external_memory_win32` / `external_semaphore_win32` |
| `vr/vr_flathdr.cpp` (36.2 KB) | scRGB output, tone curve, display's peak by `IDXGIOutput6::GetDesc1` (216-281); needs the bridge, so NVIDIA only (305-320) | shared images | `VK_EXT_swapchain_colorspace` (`EXTENDED_SRGB_LINEAR` RGBA16F, or `HDR10_ST2084` A2B10G10R10) + `VK_EXT_hdr_metadata`, on any vendor; the DXGI display query can stay |
| `vr/vr_reflex.cpp` (513 lines) | NvAPI: sleep mode, sleep, markers, latency report on the D3D12 device; flat play only (148-152) | present through D3D12 | `VK_NV_low_latency2` (needs `VK_KHR_present_id`, timeline semaphores [S]); the markers' call sites stay (`host.c:1153,1165`) |
| `vr/vr_dlss.cpp` (32.2 KB), `vr/dlss/*` | `qvr_dlss.dll`, own hand-written NGX ABI, **D3D12 entry points only** (`qvr_dlss_module.cpp:124-130`), init on a job (~2 s) | 5 shared textures a view | NGX has the same set for Vulkan (`Init_with_ProjectID`, `GetFeature{Instance,Device}ExtensionRequirements`, `CreateFeature1`, `EvaluateFeature`, ...: the SDK's headers in `C:/OHWorkspace/tools/DLSS/include/nvsdk_ngx_vk.h`); its extension lists must be asked **before** the instance and the device are made |
| `vr/vr_dlssfg.cpp` (47.2 KB) | Frame generation: hudless + final images, present thread's pacing | shared textures | A Vulkan helper header exists (`nvsdk_ngx_helpers_dlssg_vk.h`); own present pacing on a second queue; largest unknown of the four |
| Tests | `Misc/quakevr/{d3dfail,flathdr,reflex,dlssfg,split_hotplug,dlss}_test.sh`; `vr_d3dbridge_check`, `vr_d3dbridge_fail`, `vr_split_hotplug_test` | | |

D3D/DXGI lines by grep: d3dbridge 239, dlssfg 61, flathdr 43, DLSS module 35, reflex 24, dlss 22, splithotplug test 12. Linux has none of the four.

### 1.8 Other GL users of the platform layer

| Where | Use | Vulkan |
|---|---|---|
| `vr/vr_renderdoc.cpp:186-211` | Explicit capture on the GL context from present to present; the note on NVIDIA's "layered on DXGI" present | `RENDERDOC_DEVICEPOINTER_FROM_VKINSTANCE`; captures between our submits, not presents |
| `vr/vr_tracy.cpp:261-314` | 1 GL timestamp lane by raw C API (`GpuContextType::OpenGl`), ids 8-bit; D3D12 lanes `VR_TracyGpuLane/Zone` | `vkCmdWriteTimestamp2` pool per frame; `timestampPeriod`; no `VK_EXT_calibrated_timestamps` on the Quest 3 (CAPS.md) |
| `vr/vr_vram.cpp` | Walks **every GL name 1..** with 4.5 DSA queries and labels to list memory | No enumeration exists: the allocator must keep its own list with names; `VK_EXT_memory_budget` (not on the Quest 3) |
| `vr/vr_gpustats.cpp` | NVML, PDH: no GL | Same |
| `vr/vr_diagnostics.cpp:8,333-399` | `gl_debug.log`: a debug context, synchronous messages, one line per id | `VK_EXT_debug_utils` + validation layer when present; message id = VUID string, not a number (123) |
| `gl_vidsdl.c:1099-1216` | Debug groups, labels, callback | `VK_EXT_debug_utils` |
| `vr/vr_platform_gl.cpp:9-25`, `vr/vr_platform.h:140` | `wglGetCurrentContext` / make current | Goes |
| `vr/vr_eyecheck.cpp:221-312` | Quest: reads 24 rows of each eye image until not black; context lost seen by a `glGet` that answers nothing, 3 s, then `Sys_Error` and the next "way" remembered in `crash/eye_way.txt` | `VK_ERROR_DEVICE_LOST` from any submit says it at once; `VK_EXT_device_fault` for the reason. The reader stays (transfer usage on the eye images needed) |

## 2. Fallbacks, safe mode, vendor work-arounds

### 2.1 Safe mode (`vr/vr_glsafe.cpp`, 2008 lines)

| Mechanism | Where | Under Vulkan |
|---|---|---|
| Breadcrumbs `VR_GLStep`: last 24 in the crash report, each start's in `<gamedir>/crash/gl_startup.log` (unbuffered; `_copy` for `-evalcopy`) | 546-577, 606, 620 | Keep (rename the texts). GPU-side crumbs: `VK_EXT_device_fault`, `VK_AMD_buffer_marker`, `VK_NV_device_diagnostic_checkpoints` |
| Safe mode on by `-glsafe`, `vr_glsafe 1`, or the last start's log (crash; shaders over 10 s; death under 20 s); off by `-noglsafe`; never in test runs | 278-337, 626-631, 157-160 | Keep the judge; the list of features changes |
| Features turned off: buffer storage, bindless, multi-bind, clip control, viewport layer, debug output, MSAA, 8192 to 4096 shadow atlas, vertex-only programs | 339-364 | Left: update-after-bind arrays, async compute/transfer queue, MSAA, shadow atlas size, pipeline cache, VRS, descriptor buffer if used |
| A crash after program binaries sets the cache packs aside | 680-688 | `VkPipelineCache` blob: check the header (vendor, device, `pipelineCacheUUID`) and drop it after a crash |
| Counters: `vr_gl_sync_report`, `vr_gl_get_report`, `vr_gl_play_compiles` | 1498, 1583, 533 | `vkWaitFences` / `vkGetQueryPoolResults(WAIT)`; pipelines made after the first map = hitches |

### 2.2 Every work-around for a driver or vendor

| Work-around | Where | Reason given | Needed under Vulkan? |
|---|---|---|---|
| AMD/ATI: bindless off | `vr_glsafe.cpp:366-371, 703-726` | RX 7900 XTX, Adrenalin 26.8.1: crash on a driver thread in `GL_CreateShaders`. Plain Ironwail's bindless runs there, so the world shader on that path is suspected (sampler handles passed through functions, in loops); not pinned down | **[?]** Another driver and compiler, but nobody here has the GPU: keep the world shader's samplers out of function arguments and loops, and keep a switch to the bound path |
| AMD/ATI: layered shadow viewports | `gl_vidsdl.c:1374` says "off on AMD/ATI" | **The comment is stale**: `amdDefaults` is bindless alone, "the layered shadow casters compiled there: kept" (`vr_glsafe.cpp:370-371`) | No; `shaderOutputLayer` / `shaderOutputViewportIndex` are feature bits of 1.2 |
| Intel: vertex-only programs get an empty fragment shader | `vr_glsafe.cpp:373-378` | HD 630 (27.20.100.9664, 31.0.101.2114): "world depth" link out of resources | No: a pipeline without a fragment stage is ordinary |
| Intel: `gl_clear 1` | `gl_vidsdl.c:1655-1658` | Upstream's | No: load op decides |
| NVIDIA's threaded GL: no `glGet`/`glIsEnabled` in a frame (it waits) | `vr_stereo.cpp:2212-2213`, `vr_spacewarp.cpp:456` and the counters | 0.2-0.3 ms of CPU an eye | No |
| NVIDIA: slow `GL_UNPACK_ROW_LENGTH` uploads of packed and integer formats, so rows are repacked first | `vr/vr_dlightmap.cpp:273`, `vr/vr_grassbend.cpp:266` | 0.2-0.3 ms a call | No: `bufferRowLength` of the copy is free |
| Intel players wait ~100 s for the shader set: program cache on for all, keyed by vendor, renderer, version | `vr/vr_program_cache.cpp:32-43, 518-520` | Intel's GL compiler | The cache yes (as `VkPipelineCache`); the wait should shrink with SPIR-V **[?]** |
| GPU memory by `GL_NVX_gpu_memory_info` / `GL_ATI_meminfo` | `vr/vr_main.cpp:1074, 1660, 2330` | Vendor extensions | `VK_EXT_memory_budget`; the Quest 3 has none |
| NVIDIA driver thread reads the unloaded `d3d11.dll`: DLLs pinned | `vr/vr_xr_runtime.cpp:1426-1431, 1967` | VDXR + GL/D3D interop | **[?]** the fault was GL's thread; pinning costs nothing: keep |
| NVIDIA "Background Application Max Frame Rate" detected by swap time | `vr/vr_mirrorcap.cpp:517` | A driver cap on the unfocused mirror | Probably: the cap applies to Vulkan too. Acquire with timeout 0 makes it harmless |
| Intel's 16 storage blocks a stage as the target; `-gllimits`; optional blocks dropped (`QVR_NO_SSBO_BARRELMASK`, `_HUMMASK`) | `vr/vr_gllimits.cpp:60-71, 150-164` | Small limits | See 2.3 |
| Quest 2: 4 storage blocks a stage: read-only arrays become buffer textures (`QVR_FEW_STORAGE_BLOCKS`) | `vr_gllimits.cpp:8-9, 191-238`, `vr/vr_gltexels.cpp` | Adreno 650's ES driver | **[?]** the 650's Vulkan limits are unmeasured |
| Adreno: persistent buffers kept even in safe mode (`glBufferSubData` into a used buffer copies it whole) | `gl_vidsdl.c:1344`, `vr_glsafe.cpp:1431-1440` | 34% of the main thread, 19 of 72 fps | No: mapped memory is the only way |
| Adreno: struct copies in shaders split; `centroid` removed (it breaks the other inputs' interpolation, driver 0837.0.9) | `-glesdebug structcopy, centroid`; ../QUEST_OPTIMISATIONS_LOG.md 6n | Compiler bugs of the ES driver | **[?]** the same compiler back end may be under Vulkan: test `centroid` first on the device |
| Adreno: retro textures compiled out made 0837 read the smallest mip | `vr_glsafe.cpp:844-848` | ES compiler | **[?]** test |
| Quest: sRGB write encoding off (`GL_FRAMEBUFFER_SRGB_EXT`) | `vr_backend_openxr.cpp:1044-1076` | Colours encoded twice | Yes in another form: 3.4 |
| Quest: runtime crash in `xrEndFrame` (SIGSEGV 0x30 in `libGLESv2_adreno`) when foveated images are acquired late or invalidated | `vr/vr_stereo.cpp:2235-2249` | GL driver + runtime | The library is gone; keep the early order until measured |
| Quest: final eye image reads back as zeros | ../QUEST_OPTIMISATIONS_LOG.md 6m | ES driver | **[?]** |
| ES format substitutes RG32UI to RGBA32UI, R8UI to R32UI, R8 to RGBA8 | `vr_glsafe.cpp:1383-1400` | ES image formats | No (CAPS.md: all storable on the Quest 3) |
| ES: no clip control, no polygon mode, depth clamp by extension | `vr_glsafe.cpp:1402, 1758` | ES | Features `depthClamp`, `fillModeNonSolid`; Quest 2 [?] |
| Linux: SteamVR takes GLX only: SDL forced to X11, not EGL | `vr/vr_xr_runtime.cpp:2006-2037` | SteamVR's GL path | No: goes, and with it the X11 socket's reason |
| Linux: SteamVR's client crashes in the first frames as it starts an in-process Vulkan renderer for the panel's quad layer; cause not known (the sandbox, or SteamVR 2.19.3's GL quad path). Proton refuses the GL binding (1000023000) | `docs/vr-port/LINUX.md` 266-281, 13 | SteamVR, wineopenxr | **[?]** no work-around in the code; a Vulkan session takes another path in SteamVR and is accepted by Proton: to be tried by a player with the headset |
| OBS's OpenXR mirror layer skipped: D3D only | `vr_xr_runtime.cpp:1124-1134, 1320-1330` | Crashed in `xrEnumerateSwapchainImages` | **Yes**: its reason says "D3D 11/12 only", so Vulkan is as bad; the texts say OpenGL |
| SteamVR's GL path crops new image sizes: eye images keep their size all session | `vr/vr_backend.hpp:131-136` | SteamVR | **[?]** keep |
| Preset by renderer string: integrated GPUs lighter; Adreno 6xx preset 2 | `vr/vr_gfxpresets.cpp:806-900` | | Yes, by `deviceName` and `deviceType` (no "/PCIe/SSE2" in the names) |
| Eye check remembers per driver string | `vr_eyecheck.cpp:438-449` | | Yes, new string (old memories expire by themselves) |

Overlays that hook: `vr_xr_runtime.cpp:1360` looks for proxies (`opengl32.dll`, `dxgi.dll`, ...). Under Vulkan they come as implicit layers from the registry: this PC has 12
(RenderDoc, RTSS, EOS, 4 of Nsight, 2 of Overwolf, OBS, Steam overlay, Steam Fossilize). The bug report should list them (`vkEnumerateInstanceLayerProperties`).
Corrected by the critic: 12 registry entries, but only **8** of their JSON files exist (EOS, 4 of Nsight, OBS, 2 of Steam); RenderDoc's, RTSS's and both of Overwolf's are missing. With the
driver's own `VK_LAYER_NV_optimus` and `VK_LAYER_NV_present` that makes the 10 of MAP_INTEROP.md:34-35. RenderDoc's real file is `F:/RenderDoc/renderdoc.json`, not registered: no Vulkan capture works until a run points at it.

### 2.3 Flags about graphics

| Flag / environment | Where read | Under Vulkan |
|---|---|---|
| `-glsafe`, `-noglsafe` | `vr_glsafe.cpp:626` | Keep the names (players know them, INSTALL.md:602) |
| `-gldebug`, `-glmarkers` | `gl_vidsdl.c:1274-1380` | Validation layer + debug utils; markers |
| `-nobufferstorage -nomultibind -nobindless -noclipcontrol -noviewportlayer` | same | Go, except the last |
| `-noparallelshaders`, `-shadersasync 0/1` (`QVR_SHADERS_ASYNC`) | `gl_vidsdl.c:1664-1677` | One: pipeline threads on/off |
| `-tracecompat` | `gl_vidsdl.c` | Goes |
| `-gllimits <bindings> <blocks> [<fs> [<cs>]]` | `vr_gllimits.cpp:150-164` | Replaced by build-time SPIR-V reflection against a table of limits (`vr_gl_limits_audit`, 358-462, is the run-time form) |
| `-glfakevendor <v>` | `vr_glsafe.cpp:706` | Keep for the preset choice |
| `-glescompat`, `-glesclipcontrol`, `-glesnoext`, `-glesdebug`, and `QVR_GLES_*` | `vr_glsafe.cpp:732-747, 443-491` | One "Quest profile" switch: same API, so only limits, formats, tiler paths and shader variants differ |
| `-hidemirror`, `-windowpos`, `-window` ... | `vr_main.cpp:3535`, `gl_vidsdl.c:113-125, 2116-2169` | Same |

`docs/vr-port/LAUNCH_FLAGS.md` lists 10 of these (lines 29-30, 50-57); its rule: every flag gets a row.

## 3. OpenXR

### 3.1 Files that know GL

| File | GL knowledge |
|---|---|
| `vr/vr_backend.hpp` (396 lines) | Raw names: `start()` 172, `setEyeImageRect` 226 (lower left), `acquireEyeImage` 235, `eyeImagesSerial` 238, `eyeImagesFoveated` 247, `eyeImageLayers` 254, SpaceWarp images 264-289, `acquirePanelImage` 304. **No `GraphicsImage` type here**: that is kblood's PR #75 (../VULKAN_MIGRATION.md:51) |
| `vr/vr_backend_openxr_internal.hpp` (772) | Platform macros 49-82; `SwapchainImageGl` 94-100; `QuestExtensions` 107-167; GL error drain 175; context put back after a caught crash 562-595; `Swapchain` 307-313; retired swapchains, 8 slots, 4 frames 353-366; `glDC/glRC` or `xrgl::Binding` 447-453; `contextReady` 677-696 |
| `vr/vr_backend_openxr.cpp` (1539) | Extension choice 572-839; requirements 957-987; `contextReady` 992-1134; `createSession` 1161-1307 |
| `vr/vr_backend_openxr_frame.cpp` (1403) | Formats 1000-1055, 1093-1126, 1216-1398; image struct arrays; `imageRect` 484-491 |
| `vr/vr_backend_openxr_panel.cpp` (91) | Panel usage COLOR_ATTACHMENT + TRANSFER_DST 71-75 |
| `vr/vr_backend_openxr_quest.cpp` (387) | Foveation flags and profile |
| `vr/vr_xr_linuxgl.cpp/.hpp` (262) | GLX/EGL lookup only: **the file goes** |
| `vr/vr_backend_mock.cpp` (107 KB) | Eye images are two `gfx::createTexture` textures (2477-2500); brightness by FBO + `glReadPixels` (1861-1883). Needs only the graphics layer |
| `vr/vr_spacewarp.cpp`, `vr/vr_foveated.cpp` | 3.5, 3.6 |
| `Misc/quakevr/fakexr/fakexr.cpp` | The fake runtime offers `XR_KHR_opengl_enable` only (222) and makes real GL swapchain textures (668-770): needs a Vulkan twin or `xr_runtime_test.sh` tests nothing |

### 3.2 Extensions asked for

| Extension | Where | Vulkan |
|---|---|---|
| `XR_KHR_opengl_enable` | `vr_backend_openxr.cpp:586` | `XR_KHR_vulkan_enable2` (header `openxr_platform.h:463`, spec 4), fallback `XR_KHR_vulkan_enable` (221-250) |
| `XR_KHR_opengl_es_enable`, `XR_KHR_android_create_instance` | 580 | The first as above, the second stays |
| `XR_MNDX_egl_enable` | 641 | Goes |
| `XR_KHR_visibility_mask` | 648 | Stays (a triangle list in view space) |
| `XR_EXT_user_presence` 654, `XR_EXT_eye_gaze_interaction` 661, body tracking 672, `XR_EXT_debug_utils` 677, controllers 624-628 | | Stay |
| `XR_FB_display_refresh_rate`, `XR_EXT_performance_settings`, `XR_KHR_android_thread_settings` | `vr_backend_openxr_quest.cpp:61-103` | Stay |
| `XR_FB_foveation`, `XR_FB_foveation_configuration`, `XR_FB_swapchain_update_state` | same | Stay, **plus `XR_FB_foveation_vulkan`** (675-685: chains the density map to each image) |
| `XR_FB_space_warp` | same | Stays |
| not asked | | `XR_KHR_vulkan_swapchain_format_list` (86), `XR_META_vulkan_swapchain_create_info` (760: extra create flags, e.g. subsampled) |
| Layer `XR_APILAYER_LUNARG_core_validation` (shipped in `quakevr/xr_layers/`, diagnostics only) | 700, `vr_diagnostics.cpp:197-242` | Stays |

No composition depth layer today (1340, frame 433-608), so none is owed; under Vulkan `XR_KHR_composition_layer_depth` would be a gain, not parity.
OpenXR version asked: 1.0 (719). Headers 1.1.63, PC loader 1.1.63, Quest loader 1.1.53, Flatpak loader 1.1.65, WSL 1.1.60: all pass Vulkan functions
through `xrGetInstanceProcAddr`, the loader has nothing of its own for it.

### 3.3 Session order, and what Vulkan demands of it

Today `startRuntime` (`vr_backend_openxr.cpp:233-326`): instance, system, session (with the GL context that has existed since `VID_Init`), spaces, actions, swapchains.

Vulkan with `enable2` [S]: `xrCreateInstance`, `xrGetSystem` (**fails without a headset**), `xrGetVulkanGraphicsRequirements2KHR`, `xrCreateVulkanInstanceKHR`,
`xrGetVulkanGraphicsDevice2KHR`, `xrCreateVulkanDeviceKHR`, `xrCreateSession`. The `VkInstance` and `VkDevice` come out of the XR runtime. So:

| Case in the code | Today | Consequence |
|---|---|---|
| VR on at start, headset ready | GL first, XR in the first frame | XR instance + system must come before the device: between `host.c:1573` and `:1602` |
| VR switched on in the menu, headset plugged in later, SteamVR started later (`vr_main.cpp:3295-3326`) | Session on the existing context | The device exists already: made without the runtime. Either it carried enough extensions, or device and all resources again |
| Runtime attempts in one process (169-231), choice changed in the menu, `vr_restart` | New XR instance, same context | Same |
| Runtime's GPU is not ours (hybrid laptop) | GL has one GPU per context, not checked | The runtime's `VkPhysicalDevice` rules |
| Headset lost: `sessionEnded` 602-634 | Flat play goes on | Device must outlive the XR instance: check with the runtime (destroying the XrInstance must not invalidate an `xrCreateVulkanDeviceKHR` device) **[?]** |
| Early start for the loading panel (1993-2013: always on Android, on PC only if the command line names the backend) | Session before the shaders | Natural on Android: XR first, then the device |

`XR_KHR_vulkan_enable` (v1) instead gives lists of instance and device extensions and a `VkPhysicalDevice` and lets the app create both: it can be answered for a device made
earlier if that device had a superset. Known asks of PC runtimes [S]: `VK_KHR_external_memory(_win32)`, `_external_semaphore(_win32)`, `_external_fence(_win32)`,
`_dedicated_allocation`, `_get_memory_requirements2`, `_win32_keyed_mutex`, `_timeline_semaphore`; on Linux the `_fd` forms.

Queue rules [S]: the runtime uses the bound queue inside `xrBeginFrame`, `xrEndFrame`, `xrAcquireSwapchainImage`, `xrReleaseSwapchainImage`, session and swapchain calls: no other
thread may submit or present on it then. One lock around the queue, or the mirror's present and the uploads on another queue (Quest 3: 4 queues in family 0).

Guard: `guardedCall` (`internal.hpp:191-205`) catches a runtime's crash and puts the GL context back (562-595). Under Vulkan a crash inside a call that submitted leaves the queue unknown:
after a caught crash treat the device as lost.

### 3.4 Swapchains, formats, layers

| Swapchain | Made at | Today | Vulkan |
|---|---|---|---|
| Eyes | `frame.cpp:1309-1398` | usage COLOR_ATTACHMENT; `GL_SRGB8_ALPHA8`, else `GL_RGBA8`, else the first (1216-1307); array of 2 when Android and `vr_stereo_single` (394-399); sample count 1; scale 0.5..1 | `VK_FORMAT_R8G8B8A8_SRGB` (or B8G8R8A8: runtimes differ) with `MUTABLE_FORMAT` + format list {SRGB, UNORM}, **rendered through a UNORM view**, so gamma-encoded values go in as they are. Add TRANSFER_SRC for the eye check and eyeshots |
| Panel (quad) | `panel.cpp:55-86` | COLOR_ATTACHMENT + TRANSFER_DST | Same; premultiplied alpha as now (530-550) |
| SpaceWarp motion, depth | `frame.cpp:1000-1055` | RGBA16F; first of D24S8 0x88F0, D24 0x81A6, D32F 0x8CAC | `R16G16B16A16_SFLOAT`; `D24_UNORM_S8_UINT` or `D32_SFLOAT` |

| Rule | Today | Vulkan [S] |
|---|---|---|
| Acquire: infinite wait (1128-1158) | Texture name | Image is in COLOR_ATTACHMENT_OPTIMAL after the wait; previous contents undefined |
| Release right after drawing (415-425) | Allowed: GL orders it | **All work on the image submitted first**, layout back to COLOR_ATTACHMENT_OPTIMAL. The whole frame in one submit means: release and `xrEndFrame` after it |
| `imageRect` from the lower left (484-491, `vr_eye_subimage`, `vr_eye_rect_place` in `vr_stereo.cpp:2287-2297`) | GL's origin | Upper left. If rendering uses a negative viewport height into the eye image, the rect's y must be `imageHeight - y - height`. Added by the critic: that holds when the viewport maps the whole image; a viewport placed at the top corner for the drawn part makes the rect (0,0) again. Under way A the picture is upside down in the image instead (MAP_GAPS.md 1.3) |
| VDXR offers RGBA16F first, then SRGB8_ALPHA8, RGBA8, depth formats (a log of the author's) | sRGB taken wherever it is in the list (1276-1287); after a failed or crashed creation once more in RGBA8, paler (1357-1386) | Same logic, `VkFormat` numbers, B8G8R8A8 pairs too; the retry must not be lost |
| Level or size change: new swapchains mid-game (156-177), old ones destroyed 4 frames later (610-651) | By frame count | By fence: images and their views and framebuffers may be in flight |
| Hidden area mesh (803-855) | View space, y up | Same mesh; only the projection's flip |

### 3.5 Foveation

| | PC: `vr/vr_foveated.cpp` (682 lines) | Quest: `vr/vr_backend_openxr_quest.cpp:191-382` |
|---|---|---|
| Today | `GL_NV_shading_rate_image` (352-388), NVIDIA only: R8UI image an eye, 16x16 texels, palette 1x1 / 2x2 / 4x4 (79-81), presets {45,60} {35,50} {25,40} degrees (176), gaze-centred option; on for scene framebuffers alone by replacing `GL_BindFramebufferFunc` (298-305, 390-425); two-layer form copies the images each frame (427-473) | Swapchains made with `SCALED_BIN` (`XR_FB_foveation`), profile applied by `xrUpdateSwapchainFB`; level 0..4, dynamic, vertical offset; a level change makes new swapchains |
| Limit today | One vendor | **Only what is drawn straight into the eye image is foveated**, so the eye takes the direct path only with no bloom, no OIT, not under water, no SpaceWarp, no resampling (`vr_stereo.cpp:2250-2271`) |
| Vulkan | `VK_KHR_fragment_shading_rate` attachment per pass, all vendors with tier 2; other value encoding (`log2(w) << 2 \| log2(h)`); 4x4 and texel size to be queried; no watcher needed. Quest 3 has it too | Flag `XR_SWAPCHAIN_CREATE_FOVEATION_FRAGMENT_DENSITY_MAP_BIT_FB` (`openxr.h:4536`), `XrSwapchainImageFoveationVulkanFB` chained at `xrEnumerateSwapchainImages`; the map (RG8 [S]) is an attachment of **any** pass of the eye, so the direct path's conditions fall away |
| Vulkan's price | Pipelines need the dynamic or static rate state | `VK_EXT_fragment_density_map`: passes with a map; their targets subsampled (`VK_IMAGE_CREATE_SUBSAMPLED_BIT_EXT`) or `fragmentDensityMapNonSubsampledImages`; a subsampled target can't be read with `texelFetch` and wants a subsampled immutable sampler [S]: the post-process, OIT and bloom reads must follow. Pipelines need the matching create flag with dynamic rendering |

`vr_stereo.cpp` is the shared-foveation consumer; the level seen by the frame is the images' own (`eyeImagesFoveated`), keep that rule.

### 3.6 SpaceWarp (`vr/vr_spacewarp.cpp`, read 1-420)

A pass per eye writes motion (RGBA16F, NDC now minus then, w = mark) and depth in **OpenGL's NDC convention** (near 0.05 m, infinite far: 47-106); layer info with
minDepth 0, maxDepth 1 (`frame.cpp:496-517`). Under Vulkan: the sign of motion y (clip y points down unless flipped) and the depth range (0..1, not -1..1) must be
written as the runtime's Vulkan path reads them **[?]**: check against Meta's Vulkan sample. No Vulkan code in the Meta SDK here (`F:/QuakeVRDev/Meta-OpenXR-SDK`: 0 matches for
`XR_KHR_vulkan_enable`, `fragment_density`, `FoveationVulkanFB` in .c/.cpp/.h/.md).

## 4. Android

| What | Where | Vulkan |
|---|---|---|
| Links `GLESv3 EGL android log`, `-Wl,--no-undefined` | `Android/android.cmake:87,89` | Drop the first two; `libvulkan.so` by SDL's `dlopen` |
| minSdk 29, targetSdk 32, NDK 27.2.12479018, arm64-v8a, `c++_static`, CMake 3.22.1 | `Android/build_native.sh:49`, `package_apk.sh:148`, `app/build.gradle` | Enough: the device says 1.3.295 (CAPS.md). `libvulkan.so` stubs exist for API 24..35 |
| Manifest `glEsVersion 0x00030002` required | `AndroidManifest.xml:12` | `android.hardware.vulkan.version` 0x403000 + `.level` |
| `check_apk.sh:43` demands `uses-gl-es: '0x30002'` | | Changed with it |
| Activity extends `SDLActivity` | `QuakeVRActivity.java` | With `SDL_WINDOW_VULKAN` SDL makes no EGL context and no context backup at pause; in VR no surface is needed (`VR_NoWindow`, `vr_main.cpp:3682-3689`) |
| SDL2 2.30.9 from source | `F:/QuakeVRDev/SDL2-2.30.9/include/SDL_config_android.h:185` | `SDL_VIDEO_VULKAN 1` already |
| Headers | NDK sysroot `vulkan_core.h`: version **1.3.275**. Has: density map 1+2, QCOM offset, multisampled render to single sampled, shader object, low_latency2 | Newer than needed for the Quest 3, but older than the PC's 1.4.370: **vendor one header set** for all three platforms |
| PGO profile `quakevr.profdata` (5.2 MB) | `android.cmake:31-56` | Stale after the renderer changes: train again |
| Validation layer in the APK | none found on the PC | `libVkLayer_khronos_validation.so` arm64 would have to be downloaded |

## 5. Windows and Linux builds, packaging

### 5.1 Where GL is linked or loaded

| Platform | Where | Vulkan |
|---|---|---|
| Windows | `find_package(OpenGL REQUIRED)` `CMakeLists.txt:82`, linked `:188-192` (opengl32's functions as dllimport, `q_gl.h:25`) | Goes. `vulkan-1.dll` at run time through SDL: a missing driver is then our message, not Windows' |
| Linux | same + `OpenGL::GLX`, X11, `vr/vr.cmake:79-95` | Goes; `find_package(X11)` only served the GLX binding |
| Dear ImGui | loads GL itself (`imgui_impl_opengl3_loader.h`) | Goes |
| GL names | `q_glapi.h` (~500 names generated from SDL's 15k lines, so 256 files do not pay ~20 ms each: `q_gl.h:22-25`) | Same discipline: `vulkan_core.h` is 1.3 MB; include it in the backend's few files only, never through `glquake.h` |
| Modules | `vr/modules.txt`, `vr/engine_modules.txt`: every source listed or configure fails (`vr.cmake:272-284`) | New files need rows and a side (CLIENT) |

### 5.2 What a Vulkan build must add

| Item | State on this PC | Note |
|---|---|---|
| Vulkan headers | **SDK at `F:/QVR-Work/gpulight/VulkanSDK`, header 1.4.370** (kept for this task: `C:/OHWorkspace/qvr-kit/QUEUE.md:8-10`); NDK 1.3.275; WSL 1.4.363 | Vendor `vulkan_core.h`, `vk_platform.h`, `vulkan_win32.h` (Apache-2.0/MIT) under `vr/external/` |
| Loader | SDL2 2.30.9 exports all six `SDL_Vulkan_*` functions; `SDL_config_windows.h:323` | No import library. Linux: `libvulkan.so.1` by `dlopen` too, or `make_tarball.sh` fails (its system list `:31-32` has no libvulkan) |
| Function loader (volk), allocator (VMA) | **Neither in the SDK folder nor elsewhere here** | Write both small, or ask for a download |
| GLSL to SPIR-V at build time | SDK `glslang.exe`, `glslangValidator.exe` (5.1 MB), `spirv-opt`, `spirv-val`, `spirv-reflect`; NDK `glslc.exe` (glslang 11.11 of 2022, SPIR-V 1.0 by default); WSL `glslang` 1.4.363 | A build on another machine or CI has none: vendored glslang source, or committed SPIR-V with a check |
| GLSL to SPIR-V at run time | SDK's static `glslang.lib` 26.4 MB (MSVC, release CRT); sources only in the NDK (11.11) | Only if variants can't all be made at build time |
| Validation layer | SDK `Bin/VkLayer_khronos_validation.dll` + json; WSL: **not installed** | `VK_LAYER_PATH` in the test runs; nothing registered system-wide |
| ImGui's Vulkan backend | not in the tree | 1.6 |

### 5.3 Cost

| | Today | With Vulkan (estimate unless said) |
|---|---|---|
| Clean build, 32 threads | 35-50 s, 12 s from a warm cache (`docs/vr-port/BUILD_SPEED.md:15-16`) | glslang from source is ~60-100 C++ files: a cached static library like `qvr_box3d`/`qvr_recast` (`vr.cmake:364-405`), about as long as they take together. Build-time SPIR-V: a step per shader variant, run in parallel, cached by text |
| `ironwail.exe` | 78.6 MB, pdb 160.9 MB (measured) | SPIR-V of all variants embedded may be tens of MB before compression: ship it in the `.pak`, or `spirv-opt -Os` + strip |
| Run-time glslang | | Order of 3-8 MB (glslang.dll 8.5 MB, glslangValidator.exe 5.1 MB, NDK glslc.exe 6.1 MB, measured) |
| Quest APK | 11.6 MB without Steam Audio (../QUEST_OPTIMISATIONS_LOG.md 723, an old build) | As above |

### 5.4 Packages

| Package | Files | Change |
|---|---|---|
| Windows | `Windows/package-quakevr.ps1:90`: SDL2, openxr_loader, phonon, qvr_dlss, qvr_doom; `:154` refuses an NGX-linked module | None, unless `vulkan-1.dll` were shipped (don't: it's the driver's). README text on DLSS |
| Installer | No mention of OpenGL in `Installer/` | None |
| Flatpak | `Misc/linux/flatpak/io.github.vittorioromeo.QuakeVR.yml`: runtime 25.08, `--socket=x11` "always" for SteamVR's GLX (21-24), `--device=all`; module openxr-loader 1.1.65 | The runtime has the Vulkan loader and Mesa drivers [S]; x11 can become `fallback-x11`. No glslang in the SDK assumed: vendored |
| Tarball | `Misc/linux/tarball/make_tarball.sh:31-32` allows libGLX, libOpenGL, libGL, libEGL, libX11 | Remove them |
| CI | `.github/workflows/flatpak.yml` (every push, 120 min limit); `architecture.yml` not read | Shader compile must work in that container |

### 5.5 WSL (measured)

vulkan-swrast (lavapipe) 26.2.5, vulkan-headers and loader 1.4.363, glslang, spirv-tools, mesa 26.2.5, openxr 1.1.60, sdl2-compat 2.32.74 over sdl3 3.4.18, clang 23.1.3. Not installed:
vulkan-validation-layers, vulkan-tools, shaderc. Only `lvp_icd.json`, no `/dev/dri`; `/dev/dxg` exists. **Monado is there** (`/var/tmp/qvr-monado/install/bin/monado-service`, made by the kit's
`monado_build.sh`), against what the task says; the kit runs it with lavapipe at 7-8 fps (`C:/OHWorkspace/qvr-kit/linux/README.md`). So a Vulkan OpenXR session on Linux can be tested here, headless.
The kit's runs force `LIBGL_ALWAYS_SOFTWARE=1 GALLIUM_DRIVER=llvmpipe SDL_VIDEODRIVER=x11` under Xvfb (`wsl_run.sh:25-31`).

## 6. Dedicated server and headless runs

| Run | What it makes | Where | Under Vulkan |
|---|---|---|---|
| `qvr-dedicated` (preset `dedicated`) | No renderer in the link; `isDedicated` always | `CMakeLists.txt:72-83, 155-160, 186`; `main_sdl.c:162-163` | Unchanged: no Vulkan include may reach SERVER or SHARED modules |
| `ironwail -dedicated` | No window, no context: `Host_HasClient()` false skips `VID_Init` | `host.c:250-278, 1590-1636, 1679` | Gains: today it still loads `opengl32.dll` (import), later nothing |
| Kit test runs | Hidden 960x540 window + GL context, mock headset, `QVR_TEST_HIDDEN`, `QVR_TEST_BACKGROUND`, `QVR_NO_ERROR_DIALOG`, `SDL_AUDIODRIVER=dummy`; up to 16 at once; a run without a picture isn't drawn | `gl_vidsdl.c:684-687`, `C:/OHWorkspace/qvr-kit/run.ps1:263-329` | Make `VID_Init` able to go without a surface: an offscreen image as the window's. No hidden window, no X server on Linux, no overlay layers. Screenshots read that image |
| `-hidemirror` (Steam Frame) | Hidden window, "its GL context without a desktop window" | `gl_vidsdl.c:684` | No surface at all |
| `-prepare` (installer) | Hidden window + context; ends with the hub's pictures if asked | `gl_vidsdl.c:684`, `vr/vr_prepare.cpp:502, 573-606` | An offscreen device is enough |
| Children: hub pictures, motion review | A second whole game, hidden, beside the played one | `vr/vr_gatepictures.cpp:197,235`, `vr/vr_motion_review.cpp:826` | A second `VkDevice` on the same GPU; its pipeline cache file must not be written over by both |
| MP harness | Several games and servers | `Misc/quakevr/mp_*` | Same |

16 devices at once: memory per device and per-process pipeline creation decide; today's GL starts are the reference (not measured here).

Tests that name GL (23 files, 88 matches under `Misc/quakevr`), the ones to re-think rather than rename: `glchip_test.sh` (Quest 2 limits by `-gllimits 24 4 4 24`, eye check), `gles_render_test.sh`,
`stereo_single_es_test.sh`, `questcrash_preset_test.sh`, `dlmapviews_test.sh`, `marksplit_test.sh`, `cache_recover_test.py` (cache set aside), `xr_runtime_test.sh` + `fakexr`, and the D3D ones of 1.7.

## 7. Hard problems, with a proposal

| # | Problem | Proposal |
|---|---|---|
| 1 | The device must come from the XR runtime, but is made before VR and VR can start later or change runtime (3.3) | XR instance + system before `VID_Init` whenever VR may start; else a device with a superset of the known interop extensions, bound by `XR_KHR_vulkan_enable` v1; if neither fits, say "restart to play in VR" (or one-shot process restart with `-vrmode`). Decide early: a full device rebuild has no code today |
| 2 | Release and `xrEndFrame` only after the submit; the queue is shared with the runtime | One submit per frame before the releases; mirror after `xrEndFrame`; one queue lock |
| 3 | Gamma-encoded colours into sRGB images | UNORM view of a mutable sRGB image; format list; test on every runtime; fall back to the UNORM format |
| 4 | Lower-left origin everywhere | Negative viewport height everywhere, images stored as GL stored them or not: one decision for eyes, window, shadow maps, screenshots, `imageRect`, HDR flip, loading panel rows. Note by the critic: a negative viewport cannot keep images "as GL stored them": it mirrors every target's rows. That is way B of MAP_GL_API.md section 4, which recommends way A (positive viewport, same rows as GL, one flip at the end); the exception and the proposed single rule: MAP_GAPS.md 1.3 |
| 5 | Quest foveation by density map | Map on the pass of both eyes, plain images: subsampled ones gain 1 % (PROBES.md, 4.3) |
| 6 | HDR/Reflex/DLSS/DLSS-G live on a GL interop | HDR and Reflex by Vulkan extensions; DLSS by NGX's Vulkan entry points; DLSS-G last |
| 7 | Vsync intervals 2-4, adaptive, and the mirror | FIFO / FIFO_RELAXED / IMMEDIATE + own pacing; acquire with timeout 0 in VR |
| 8 | Panels presented in the middle of loads; reading the presented image | Own composed image; a small "submit now" path |
| 9 | SpaceWarp conventions | Test images (`vr_spacewarp.cpp:290`) and Meta's sample |
| 10 | Tests need no window | Surface-less `VID_Init` from the first day; lavapipe in WSL as the second driver |
| 11 | Device lost and safe mode | One place that sees `VK_ERROR_DEVICE_LOST`: log, `eye_way`, `Sys_Error` |
| 12 | Shader tools on three platforms and CI | Vendored glslang or committed SPIR-V; one vendored header set |

## 8. Not read, not tried

Not read: `vr/vr_d3dbridge.cpp` past line 520, `vr/vr_dlss.cpp` past 330, `vr/vr_dlssfg.cpp` (grep only), `vr/vr_flathdr.cpp` past 330, `vr/dlss/qvr_dlss_module.cpp` past 200, `vr/vr_spacewarp.cpp` past 420,
`vr/vr_backend_mock.cpp`, `vr/vr_xr_runtime.cpp` and `vr/vr_mirrorcap.cpp` (grep only), `vr/vr_glsafe.cpp` 959-1275 (ES text rewriting: the shader map's), `vr/vr_xr_stall.cpp`, `vr/vr_program_cache.cpp`, `.github/workflows/architecture.yml`,
`docs/vr-port/STEREO.md` and `QUEST_OPTIMISATIONS.md` but for the parts cited, `Windows/cmake-modules`. Not tried: any Vulkan call, any runtime with Vulkan, the Quest, a build. One file of the author's checkout was
searched, read only: `quakevr/qvr_openxr.txt` (VDXR's swapchain formats in 3.4).

Open: which runtimes accept a device not made by them; whether a device outlives its XrInstance on each runtime; Quest 2's Vulkan limits and driver; SpaceWarp's conventions; which of the Adreno shader bugs survive under Vulkan;
whether AMD's and Intel's drivers offer 4x4 shading rate attachments; whether Steam Frame wants anything of its own; the cost of 16 devices at once.
