# Temporal antialiasing and upscaling: TAA, DLSS, Frame Generation, Reflex

How Quake VR's temporal antialiasing and its NVIDIA features work, why they are built and shipped the way they are, and
what is still open. A current guide for anyone who changes `vr_temporal.cpp`, `vr_dlss.cpp`, `vr_dlssfg.cpp`,
`vr_reflex.cpp`, `vr_d3dbridge.cpp` or `Quake/vr/dlss/`.

The original research and design (September 2026) and the build logs of each stage, with every source link, are in
[archive/TEMPORAL_LOG.md](archive/TEMPORAL_LOG.md). Section numbers here are the old ones, because code comments cite
them; a missing number is only in the log.

| Feature | Where | State |
|---|---|---|
| TAA (`vr_taa`, `vr_flat_taa`) | The eyes and the flat window | Shipped, off by default; MSAA is the default antialiasing |
| DLSS and DLAA (`vr_flat_upscale 4`, `vr_flat_dlss_mode`) | Flat-screen play, Windows, RTX cards | Shipped |
| DLSS Frame Generation (`vr_flat_dlss_fg`) | Flat-screen play, RTX 40 series and newer | Shipped, off by default |
| NVIDIA Reflex (`vr_flat_reflex`) | Flat-screen play, NVIDIA cards | Shipped, off by default |
| FSR 1, NVIDIA Image Scaling (`vr_upscale`, `vr_flat_upscale`) | The eyes and the flat window | Shipped; spatial, not covered here (`vr_upscale.cpp`) |
| DLSS or another temporal upscaler in the headset | | Not built (section 8) |
| FSR 3.1 | | Not built |
| DLSS 5 | | Not ours: players use third-party tools (section 9c) |

All the menu rows are on Options > Display and Graphics.

## 3. Licensing

This is not legal advice. The rule is that nothing of NVIDIA's is in the repository or in anything we distribute.

### 3.1 The terms

The NVIDIA RTX SDKs License (14 March 2024) forbids using the SDK "in any manner that would cause it to become subject
to an open source software license" (§4.e). GPL-2 requires the whole of a combined work to be distributable under the
GPL. The two cannot meet in one binary, and an exception could only come from every copyright holder of the engine.

### 3.3 What is safe and what is not

- **Safe:** private use (the GPL's conditions attach to distribution); MIT code such as FSR 2 and 3.1; NVAPI's
  declarations, which are MIT, with the driver's own `nvapi64.dll` (Reflex).
- **How DLSS ships:** an optional module of our own MIT code that the engine loads at run time and runs without, while
  the player gets NVIDIA's DLLs from NVIDIA. Quake: Ray Traced and Blender set the precedent. The weak point is the
  FSF's view that a host and its plug-in are one program.
- **Never:** bundle `nvngx_dlss*.dll`, link NVIDIA's NGX library into the engine or the module, commit NVIDIA's headers,
  or use the leaked DLSS 5 DLL.

### 3.3b No NVIDIA code in qvr_dlss.dll

NVIDIA's NGX library is only a loader and forwarder for the NGX core in the driver, so the module does that itself:
`Quake/vr/dlss/qvr_dlss_module.cpp` finds the core's folder in the registry, loads `_nvngx.dll` and calls its exports,
and `qvr_ngx_abi.h` declares the interface (our MIT text, written for interoperability). No NVIDIA header, library or
object is needed to build it.

- `Misc/quakevr/dlss_module_check.py` runs after every link and fails on an NVIDIA import or the NGX library's strings;
  `package-quakevr.ps1` refuses such a build too.
- NVIDIA's loader checks the core's signature. A plain `WinVerifyTrust` can't, because the file is catalog-signed, so
  the module requires the registered folder to be inside Windows' folder, which only administrators can write to.
- Risk: a future driver could change an export's signature. `dlss_test.sh` would show it.

## 5. Motion vectors (`vr_temporal.cpp`)

A vector is the screen position one frame ago minus the position now, in 0..1 over the view, from unjittered matrices.

- **The camera's motion** is worked out in the resolve from the depth and the view's matrices one frame ago. It covers
  everything that does not move by itself, the sky included (at its brush's depth).
- **What moves by itself** writes a second colour output while it is shaded, into the motion target (RGBA32F: xy the
  motion, z the fragment's depth, w the view's stamp). The stamp saves a clear; the depth rejects a texel that something
  opaque covered later. Writes stay on through all the opaque model batches: switching them per batch cost 2.3 ms a
  frame in combat_48.
  - **Alias models:** the vertex shader stores each vertex's final world position in a buffer slot, so the previous
    position is exactly what was drawn, whatever the vertex path (interpolation, dents, recoil, bones). A first frame or
    a model change has no previous slot and takes the camera's motion. Hands and weapons are ordinary models here.
  - **Brush models** carry their previous matrix, and write only when it changed.
- **The reactive mask** marks what the vectors do not explain, so the filter trusts the current frame there: stencil bit
  2 (translucency), bit 4 (particles, beams, blood streams, heat haze), and a flag in liquids' motion texels.
- The motion target follows the eye targets when they are made anew, keyed by their generation as well as their GL
  names: a driver may hand the same names back (`taa_attach_test.sh`).
- Quest's Application SpaceWarp uses the same vectors ([QUEST_OPTIMISATIONS.md](QUEST_OPTIMISATIONS.md)).

## 6. Jitter

Halton (2, 3), 8 phases, applied to the scene's projection only while a temporal resolve runs. **Both eyes get the same
offset:** different ones would shimmer differently in each eye, which reads as binocular rivalry. The layers submitted
to the runtime keep the unjittered pose and field of view. DLSS uses `8 x (display / render)²` phases.

## 7. The TAA resolve

One compute pass per view after the scene, before the water warp, the view blend, bloom and the tone curve; the HUD and
menus are never in it. It takes the nearest-depth vector of the 3x3, fetches the history with Catmull-Rom, rejects it
off screen or where something nearer was there before, clips it to the 3x3's variance in YCoCg and blends. A second
pass sharpens (`vr_taa_sharpen`, 0.3). The blend, clip and reactive weights are tunables (`vr_taa_*`).

- TAA replaces MSAA while it is on. Single-pass stereo (`vr_stereo_single`) keeps MSAA instead: TAA is off there.
- Cost (RTX 4090, 2048² eyes, 2026-10-16): +0.5 to +0.6 ms a frame, against +0.8 to +1.2 ms for 4x MSAA. Edge error
  against a 32-sample reference: 30.9 without antialiasing, 13.5 with 4x MSAA, 14.4 with TAA.

### 7.4 History resets

The history starts again after a gap in the frames, a jump of more than 40 units (teleport, respawn), or a turn of more
than 25 degrees (snap turn). That frame is aliased for an instant, which was preferred to a ghost of the old view.

### 7.6 Debugging

`vr_temporal_debug` (Advanced Settings > Debug > Views > Show Motion Vectors): 1 the vectors, 2 the mask and rejected
history, 3 the previous frame moved by the vectors, which should look almost like the real one. `vr_temporal_error`
(Print Reprojection Error) prints its mean error. Check each eye on its own. Tests: `taa_attach_test.sh`,
`taaparticles_test.sh`.

## 8. A temporal upscaler in the headset (not built)

Upscalers must run before post-processing, on the linear scene, and output at the display size. The eyes' framebuffers
would need two sizes: the scene, depth and motion at the render size; the output, bloom and post-processing at the
display size. The flat window already works this way (9a.7). DLSS needs one feature, with its own history, per eye.

Expect quality, not speed. DLSS's cost follows the output size: scaled from NVIDIA's own table, its transformer models
would take 3 to 4.7 ms a frame for two 3292x3524 eyes on an RTX 4090, out of 8.33 ms at 120 Hz.

## 9a. DLSS and Reflex in flat-screen play

The author asked for both on 2026-12-01, for flat-screen play only. In VR the OpenXR runtime owns the pacing, so
Reflex does not apply.

### 9a.2 Why a Direct3D bridge

Neither feature exists for OpenGL. NGX takes Direct3D 11 or 12, Vulkan or CUDA, and Reflex takes the device that
presents the window. So `vr_d3dbridge.cpp` puts a Direct3D 12 device beside OpenGL on the same card (section 9b.2).
Direct3D needs only the Windows SDK; Vulkan would need its own SDK for the same work.

### 9a.3 Packaging

- `qvr_dlss.dll` (ours) ships beside the exe with `licenses/nvidia-dlss.txt`; `package-quakevr.ps1 -NoDlssModule` leaves
  it out.
- `nvngx_dlss.dll` and `nvngx_dlssg.dll` never ship. Setup's optional, unticked "NVIDIA DLSS" component downloads them
  from NVIDIA's GitHub at a fixed version and checks size, SHA-256 and signature
  ([Installer/README.md](../../Installer/README.md)).
- Development builds copy them from the DLSS SDK, when it is on the machine ([BUILD_SPEED.md](BUILD_SPEED.md)).

### 9a.6 Reflex as built (`vr_reflex.cpp`)

**NVIDIA Reflex**: Off, On, On + Boost. NVAPI is called straight from the driver's `nvapi64.dll`.

- The first frame it is wanted, the bridge starts and presents the window through a Direct3D swapchain. GL still draws
  into the window's own back buffer, so screenshots and captures read what they always did.
- Once started, the bridge presents until the session ends. Off then only turns the sleep mode off, because a window
  that had a flip swapchain is not handed back to GL.
- Reflex's own limiter replaces our frame wait while it runs, except with Frame Generation (9b.5). The sleep is at the
  top of `_Host_Frame`, before input is read.
- When it can't run, the row is dimmed with the reason and the window presents through GL.
- `vr_reflex_stats` prints the latency (also in the menu: Debug > Profiling and Memory). NVAPI sees only the Direct3D
  device's work, so its "GPU" time is not the game's. Test: `reflex_test.sh`.

### 9a.7 DLSS as built (`vr_dlss.cpp`)

**Upscaling: DLSS** with **DLSS Mode**: DLAA, Quality (default), Balanced, Performance, Ultra Performance
(1, 0.667, 0.58, 0.5 and 0.333 a side, in Render Scale's place). Where DLSS can't run, the mode's row says why and
Upscaling acts as FSR.

- It runs where TAA's resolve would, on TAA's inputs: the scene colour, motion and mask are copied into shared textures
  at the render size, and the depth into an R32F one. The output goes back into the scene's colour at the view's full
  size, so the warp, bloom and tone curve treat it as native.
- The engine links nothing of NVIDIA's. It loads `qvr_dlss.dll` through the C table in `qvr_dlss_abi.h` and checks its
  version; a module of another version counts as not installed.
- The jitter's sign was measured: as is gives 48.3 dB against a supersampled reference, negated 47.6
  (`vr_flat_dlss_jitter_sign`).
- Quality against the same reference (960x540, e1m1, still): native 47.5 dB, TAA 48.0, DLAA 48.3, DLSS Quality 46.2, FSR
  at the same scale 45.4.
- Not done: a choice of NVIDIA's model preset, and a texture mip bias for the lower render size.
- `vr_dlss_stats`, `vr_dlss_probe`. Test: `dlss_test.sh`. `vr_nvidia_force_unavailable 1` to `8` forces each reason for
  being unavailable, on any machine.

### 9a.8 DLSS, TAA and Antialiasing together

They do not stack: DLSS replaces TAA, and either replaces MSAA. The rows that then do nothing are dimmed with the
reason, and keep their values. The upscaler's Sharpening does work with DLSS (on its output). MSAA is dropped only when
DLSS can really run; when it falls back to FSR, MSAA stays.

### 9a.9 Splitscreen

Each seat's tile is its own view, with its own history and its own DLSS feature (up to 4). The motion and mask targets
are shared at the window's size. Frame Generation is off in splitscreen: it has one view's motion and camera. Test:
`split_upscale_test.sh`.

## 9b. DLSS Frame Generation (`vr_dlssfg.cpp`)

**Frame Generation**: Off, 2x, 3x, 4x. It needs Upscaling: DLSS (any mode), an RTX 40-series card or newer, and
`nvngx_dlssg.dll`; it turns Reflex on. 3x and 4x run as 2x on a card without multi-frame support, and are untested: no
RTX 50 card was at hand.

### 9b.2 The Direct3D 12 bridge (`vr_d3dbridge.cpp`)

- A device on GL's card, a work queue, a second queue for presents, and a flip-model swapchain. DLSS alone uses only the
  device: the window keeps GL's own present.
- Textures are Direct3D resources imported into GL (`GL_EXT_memory_object_win32`), ordered by one shared fence
  (`GL_EXT_semaphore_win32`); neither side waits on the CPU.
- **The shared handles must stay open while GL uses the memory.** NVIDIA's GL imports them later, on its driver thread;
  closing them at once crashed the process.

### 9b.4 A frame

1. After the 3D view and before the HUD, the window is copied into a HUD-less texture (`VR_FrameGenHudless`).
2. At the present, GL makes one copy of the finished frame and signals; NGX makes the generated frame; Direct3D draws
   both into the swapchain, with **the real frame's HUD over the generated one** (NGX's interpolation smeared the status
   bar). The shaders are `dlss/qvr_present.hlsl`, committed compiled: after a change run
   `Misc/quakevr/make_present_shaders.py`.
3. A present thread shows the generated frame on arrival and the real one half an interval later.

It pauses while a menu, the console or a loading screen shows. A HUD change can appear half a frame early.

### 9b.5 Frame rates

- **The FPS limit is the real frames' limit:** 2x shows twice it. Reflex sets no limit while frames are generated. The
  driver counts the generated presents too, and its limit gave uneven, much lower rates.
- The FPS counter counts the frames on the screen.
- Where the game already reaches the display's refresh rate, 2x only halves the drawn frames. It pays off when the drawn
  frames are under half the refresh rate.
- **The present thread must never hold the game back.** Its first image goes out on arrival. A beat that waited for its
  turn once fed its own delay back into the interval, down to 10 real frames a second.

### 9b.6 Pacing

- The beat's interval is the median of the last five frames, and a wait ends as soon as the next frame's images are
  ready. A running mean kept the game slow for about 25 frames after each slow stretch.
- `Present` must never find the swapchain's queue full: it then blocks inside the driver, and GL's calls with it, for
  whole refreshes. The swapchain is waitable and `waitSlot` waits for room first (2 images queued with Frame Generation,
  3 without).
- **Open:** when the GPU is the limit, both images of a frame reach the swapchain together, so the generated one is
  covered at once. Starting the beat when the GPU has made the frame spaces them evenly but cost 6% of the real frames.
- **Measuring:** `vr_dlssfg_bench <frames> [slow ms]` prints real and presented FPS, waits, gaps and the GPU time of
  each Direct3D list; a Tracy build shows the two queues as lanes. Compare GPU times with Frame Generation off: with it
  on, NGX's own time may or may not fall inside the measured span. Reflex's latency is right only without it.
- `vr_dlssfg_stats`, `vr_dlssfg_shot` (the images as PNG files). Test: `dlssfg_test.sh` (nine cases; its header lists
  them). Judder can only be judged on a real display.

## 9c. DLSS 5

Decided on 2026-12-01: no in-game options. The author tried RenoDX with ReShade (its DX12 install) and wrote that "it
works perfectly, no need for in-game options". A row that switched OptiScaler's version was built and removed the same
day. No injector's code goes into our module: the interface is reverse-engineered, the runtime DLL has no legitimate
source apart from another game, and the community code is GPL-3. If NVIDIA publishes its Streamline plugin for it, that
is the route to look at. The research is in the log, section 9c.

## 12. Decisions and open questions

Questions 1 to 10 of the design, with what was decided or assumed:

1. **Distribution:** public, as in 9a.3. 2. **The module's licence:** MIT.
3. **FSR 3.1:** open. It would serve AMD and Intel cards; TAA with FSR 1 may be enough.
4. **Default antialiasing:** MSAA; TAA stays an option (assumed, not asked).
5. **DLAA at 120 Hz or DLSS at 90 in the headset:** open, only matters if section 8 is built.
6. **Snap turn and teleport:** reset the history (assumed).
7. **Previous-frame state for liquid ripples:** none; liquids lean on the reactive mask (assumed).
8. **Jitter:** the same in both eyes.
9. **Flat DLSS packaging:** answered by the author on 2026-12-01: "Fetched by the installer, optionally".
10. **Fetching the SDKs:** settled. The build needs neither the DLSS SDK nor NVAPI's; the SDK's DLLs are only for
    running DLSS from a development build.

Still to do for TAA: tuning in the headset (ghosting on fast melee swings, the blend, the clip and the sharpening).
