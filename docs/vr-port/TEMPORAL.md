# Temporal antialiasing and upscaling: TAA, DLSS, Frame Generation, Reflex

How Quake VR's temporal antialiasing and its NVIDIA features work, why they are built and shipped the way they are, and
what is still open. A current guide for anyone who changes `vr_temporal.cpp`, `vr_dlss.cpp`, `vr_dlssfg.cpp`,
`vr_reflex.cpp`, `Quake/vk/vk_ngx.cpp`, `vk_reflex.c`, `vk_pacer.c` or `Quake/vr/dlss/`.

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

### 9a.2 On Vulkan

NGX and Reflex both work on the game's own Vulkan device: the module gets the views of an evaluation (`vk/vk_ngx.hpp`),
Reflex is `VK_NV_low_latency2` (`vk/vk_reflex.h`). Until the Vulkan renderer a Direct3D 12 device beside OpenGL carried
both and presented the window (`vr_d3dbridge.cpp`; the log has it).

### 9a.3 Packaging

- `qvr_dlss.dll` (ours) ships beside the exe with `licenses/nvidia-dlss.txt`; `package-quakevr.ps1 -NoDlssModule` leaves
  it out.
- `nvngx_dlss.dll` and `nvngx_dlssg.dll` never ship. Setup's optional, unticked "NVIDIA DLSS" component downloads them
  from NVIDIA's GitHub at a fixed version and checks size, SHA-256 and signature
  ([Installer/README.md](../../Installer/README.md)).
- Development builds copy them from the DLSS SDK, when it is on the machine ([BUILD_SPEED.md](BUILD_SPEED.md)).

### 9a.6 Reflex as built (`vr_reflex.cpp`)

**NVIDIA Reflex**: Off, On, On + Boost, by the driver's `VK_NV_low_latency2`.

- A frame's number follows one simulation through all its submissions and its present.
- The host timer applies `host_maxfps` to simulation frames in every mode. At the top of `_Host_Frame`, before
  reading input, Reflex can still wait for the GPU. Its driver frame limit stays at zero.
- Presents on a Reflex swapchain share the render queue, including generated images. This keeps the wait before
  input from depending on progress on a second queue. A headset mirror can use the second queue.
- When it can't run, the row is dimmed with the reason.
- `vr_reflex_stats` prints the latency (also in the menu: Debug > Profiling and Memory). Test: `reflex_test.sh`.

### 9a.7 DLSS as built (`vr_dlss.cpp`)

**Upscaling: DLSS** with **DLSS Mode**: DLAA, Quality (default), Balanced, Performance, Ultra Performance
(1, 0.667, 0.58, 0.5 and 0.333 a side, in Render Scale's place). Where DLSS can't run, the mode's row says why and
Upscaling acts as FSR.

- It runs where TAA's resolve would, on TAA's inputs: the scene's colour, depth, motion and mask at the render
  size, read where they are. The output goes back into the scene's colour at the view's full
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

### 9b.2 The swapchain

The window's own Vulkan swapchain shows the generated images too (`vk/vk_pair.h`: up to three before each real one). The
render thread acquires the images and submits their draws; one worker thread (`vk/vk_pacer.c`) paces the presents while
the game simulates the next frame. It has one job at most, waited for before the next acquire or a change of swapchain.

### 9b.4 A frame

1. After the 3D view and before the visor, crosshair and 2D HUD, `VR_FrameGenView` copies the scene.
2. NGX interpolates only that scene. Passing the finished frame alongside the scene lets interpolation move
   faint copies of the crosshair to either side during a turn. Those copies fall outside the current HUD.
   The presenter (`qvk_pair_draw`) restores the current HUD once, wherever the finished frame differs from
   the scene. The real frame still uses the finished image.
3. The present thread shows a generated frame at once and the others evenly after it, the real one last.
   On Windows it waits for each deadline on a high-resolution timer, with a short spin at the end. The
   frame limiter and presenter each own their timer and wake-up statistics, so they can sleep concurrently.
   Platforms without that timer keep the SDL delay and spin.

It pauses while a menu, the console or a loading screen shows. A HUD change can appear half a frame early.

### 9b.5 Frame rates

- **The FPS limit applies to real frames.** A 90 fps limit with 2x can show 180 fps. The driver counts
  generated presents too, which gave uneven and much lower rates when its limiter was active.
- The FPS counter counts the frames on the screen.
- Where the game already reaches the display's refresh rate, 2x only halves the drawn frames. It pays off when the drawn
  frames are under half the refresh rate.
- **The present thread must never hold the game back.** Its first image goes out on arrival. A beat that waited for its
  turn once fed its own delay back into the interval, down to 10 real frames a second.

### 9b.6 Pacing

- The worker waits for the GPU to finish drawing the first generated image and presents it immediately.
  It times the intervals between these completions. With five samples it averages the middle three,
  dropping the longest and shortest to damp the effect of a stall followed by a quick frame.
- The other images are spaced over that interval. If the next pair arrives unusually soon after the
  previous real presentation, the next delay is capped at twice that gap. The worker starts a fresh
  timing window here so the next batch does not inherit the slow cadence again. Changing the
  swapchain or the multiplier also resets the history.
- `vr_dlssfg_bench <frames> [slow ms]` prints real and presented FPS, waits, gaps and the GPU's time.
  The median, p95, p99 and worst gap measure the interval between consecutive presentation attempts on the
  pacing thread. They include both real and generated frames. With Reflex active, the simulation-to-present
  distribution measures each real frame from the end of the Reflex wait until its presentation call returns.
  This includes time spent waiting for older images. The compositor and display determine when the frame
  becomes visible. When Frame Generation is requested with DLSS, the warmup starts at the first generated frame. The test
  reports a failure if none arrives within 30 seconds. Compare GPU times with Frame Generation off. With it
  on, NGX's own time may or may not fall inside the measured span. Reflex's latency is right only without it.
- `vr_dlssfg_stats`, `vr_dlssfg_shot` (the images as PNG files). The previous image in
  `dlssfg_prev.png` shows the scene before HUD composition. The warp check compares the raw interpolated
  image with the two inputs to NGX, including every pixel behind the HUD. A separate comparison checks
  the presented HUD. The ten cases in `dlssfg_test.sh` include
  paired HDR turns with the reticle on and off. Judder still needs to be judged on a real display.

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
