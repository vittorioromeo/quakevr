# Vulkan verification after the handoff

The development branch is `agent/vulkan`. The reference for the comparisons below is
`agent/vkref` with its file mask (the mask, its lists and the tools that used it left the tree on 2026-12-31). A controlled comparison
excludes named effects that are still missing. A pass there covers the tested subset only.
Use the current [handoff](HANDOFF.md) for outstanding work and [the earlier handoff](HANDOFF_BASELINE.md) for the baseline.

## 2026-12-26

- The initial temporal run showed motion across stationary models. Restoring the per-instance
  previous positions fixed those vectors. The resampling path now executes its upscale shader.
  The controlled temporal run passed. A complete run still depends on the missing effects.
- On the PC, `eyes.py` now tests Quest 3 visibility masks in both stereo modes on both
  device profiles. Matched stereo views agreed exactly and enabling the mask changed over
  15,000 pixels. The two profiles passed `selftest.py draws --warm` under validation.
  A first-use draw promotes a pending pipeline and waits for it. A missed warm entry still
  needs adding to the list to avoid that stall in a later run.
- Three consecutive controlled sky and classic particle comparisons passed all 18 pictures
  each. The broader comparison still shows differences in the water and ambient effects.
  A write to an already bound mesh pool previously caused an intermittent checker failure.
- The Quest 3's Adreno 740 passed the Vulkan core tests for objects, draws, copies, queries,
  the checker and recording with validation. The updated recorder and replay self-test also
  passed there, including a run with foveation. A stored replay matched all 26 images and
  the shader-written buffer bit for bit. These tests run from the Android shell.
- Android arm64 linked the engine and SDL with OpenGL and OpenGL ES disabled. Both the
  standard and validation development packages passed 27 checks. This covers the manifest,
  native imports and layer packaging. It does not cover an installed application's surface
  loss, tracking, loading panel, compositor delivery or sustained frame time.
- FakeXR uses real Vulkan images. On Windows the full `xr_runtime_test.sh` suite passed
  140 checks. Manual validation covered creation via enable2, late startup, ten restarts,
  switching between separate and array swapchains, BGRA fallback and the mobile profile.
  The previous Khronos diagnostics layer lacked Vulkan types. The replacement uses the
  source archive and checksum in `quakevr/xr_layers/NOTICE.txt`, with Vulkan enabled.
- The standard foveation, upscale and stereo comparison passed 16 images under validation.
  Extra multiview comparisons passed all four at 2x and 4x MSAA. At one sample the normal
  pair exceeded tolerance (0.215% and 0.212% with slack), and the debug pair passed. The
  gaze check passed 10 tests. The debug overlay shows the requested rates. The device clamps
  the final rate according to the [Vulkan rasterization rules](https://docs.vulkan.org/spec/latest/chapters/primsrast.html#primsrast-fragment-shading-rate).

No whole-game performance gain follows from these checks. Use matched scenes and presets
in `pc_ab.py` and `quest_ab.py`, check the output pictures, and compare the same headset GPU clocks.

### Standalone application and desktop presentation

- The Quest 3 accepted the locally signed Vulkan application as an in-place update after a
  backup of the existing OpenGL package. Both local APKs passed 37 package checks each.
  The validation build rendered 2,493 frames in multiview across the hub, a scripted fight
  and ad_magna. The runtime created two-layer eye images with foveation and input attachment
  usage. The validation layer reported zero errors and warned about unused shader interfaces.
  The test also captured both eyes and the compositor. Repeating the tile test with and without
  foveation covered separate views, multiview and three grading paths. It also switched
  to MSAA and back. The headset's tracked pose drifts slightly between captures.
- A preliminary timing run reached 72 Hz in the three sections. The earlier OpenGL run
  averaged about 57, 72 and 50 Hz respectively. The GPU clocks and rendered effects differ.
  These numbers must not be used for a release comparison. In a separate shell test, replay
  on the same Adreno went from 14.53 / 9.64 / 13.57 ms per frame to 6.91 / 3.99 / 6.82 ms
  over 96 repeats without foveation when the mobile shader forms and no-motion specialization
  took effect. Those captures use a 1024-square mock target, not the physical eye resolution.
- G3 uses Vulkan swapchains for scRGB and HDR10. The SDR image remains available for capture.
  The desktop passed all five HDR runs including a pixel comparison of the scRGB surface and
  the switch back to SDR, and the controlled flat_hdr golden. The machine supports scRGB,
  so HDR10 requires separate display coverage. The RTX 4090 returned 64 timing reports in
  each enabled Reflex test. Normal mode, boost and the forced unsupported cases passed.
  The old D3D12 component awaits removal with the frame generation port.

### Scene integration

- Shadows use native depth atlas passes. The integrated depth check passed 108 checks
  after adding the 4x mobile forms. The mobile profile is a desktop simulation.
- The six reflection faces matched exactly on the PC and mobile profiles. The water tests
  and direct-view tests run together. Direct views use mesh foam along a shoreline when
  private depth is unavailable to the shader.
- Ambient light shafts passed 35 checks on e1m5. Load the map before running the check.
  Captures in the mobile profile covered an in-place finish and direct sun volume.
- Grass and decals needed additional pipelines after integration. The grass checker passed
  22 checks, including burns, touched blades, the shadow selection and stereo. Streaming
  wall time is sensitive to the shader-access instrument in synchronization validation.
  Check it separately in a quiet release build.
- The decal atlas before filtering was identical. After filtering the largest observed
  difference in the dense test was 15 steps out of 1023 on rare texels. The dedicated
  --exact option exposes this difference. The motion test covers 12 cuts, moving doors,
  the blast sequence and both table update strategies.
- The combined PC and mobile core draw tests with the warm list passed 4,521 and 4,505
  checks respectively. The validation layer still warns about unused shader outputs.
- The rain grid, two light layers and detail textures matched byte for byte in the integrated
  e1m1 test. Keep both rain vertex programs. The mobile multiview driver dropped one path
  when their positions were selected at runtime.
- For unattended eye comparisons use vr_debug_head_pose 2. Mode 1 keeps the tracking
  origin and yaw. Neither changes the poses reported to the compositor.
- Removed four obsolete OpenGL binding numbers from the shader constants. The migration
  helper retains explicit reference-only entries so it can still reconstruct the 184
  original files from next. Both the current consistency check and extraction were run.

## World and visor panels, wounds

- The hub signs are now readable in the mock headset and the multiview capture still uses
  a single world pass. The direct-view test passed all 14 cases with these panels.
- On PC the simulated mobile profile now excludes the wet-ground reflection loop just as
  the Android build does. A full hub frame replayed on the Quest 3 passed all 88 checks
  at 1x anisotropy. At 8x and 16x four checks still fail on fine wood detail. Keep the
  same thresholds and compare the two renderers on the same GPU as well.
- The visor panel tests passed both profiles. Some text edges differ from the original
  on the reference GPU, especially in the mip chain with odd-sized levels.
- The 100 ms wound test allowance could expire on an instrumented frame. That put the
  eleven hits on two animation poses and made the results depend on the speed of the PC.
  Request unlimited work for those test frames on both renderers. No game defaults changed.
  The combined test passed 98 checks, including the wire outlines and the raw atlas data.

## Native NVIDIA path

- The optional module and the engine agree on version 5. The SDK and its
  binaries stay outside the source tree. No vendor library was added to the
  distributed files. The engine is the sole owner of the Vulkan device.
- DLSS consumes native image views. A successful evaluation replaces the
  current seat's composite before sharpening. Each generated frame uses a
  fullscreen triangle to restore changed HUD pixels. The two presentations
  share a worker with one outstanding batch, drained before acquire or teardown.
- On the RTX 4090 all nine frame generation cases passed, including HDR, the
  motion and overlay checks and recovery from slow frames. The 120 fps test
  returned 118.9 rendered and 237.8 presented fps. This checks pacing at a cap.
  Performance comparisons use separate matched runs on a quiet machine.
- The standalone DLSS checks passed in forced-unavailable, DLAA, Quality and
  Ultra Performance modes. The menu search never initialized the module.
  Vulkan validation reported no errors in the surface-loss and resize tests.
- See mail/G4.md for the NGX transfer dependency on the development runtime.
  Use the process-wide shutdown entry point for this single-device context.
  The per-device entry point caused a driver crash during exit in local tests.

## Quest 3 after all F pieces

The signed headset build at bfc5fab619 passed both sets of 37 package checks.
The hub, combat and ad_magna script reported 367, 915 and 1,211 single-pass
frames, no fallback and zero validation errors. The layer reports unused shader
outputs. The main hub can start facing the lake or the walkway. Check the
coordinates in the eye log before making a comparison. The first run of this
build exposed four additional pipeline forms on the headset.

The flat hit marker check now uses the same server and particle seeds on both
renderers. Random recoil previously shifted unrelated pixels under the ring.
Both renderers found 407 marker pixels on the right with the fixed seeds.

## Models, timing, and dynamic resolution

- Validate the models with `python Misc/quakevr/vulkan/models_check.py --lane 41`.
  The joined build passed all 32 checks. Its 1,216 mesh parts (15,551,710 bytes) matched
  the OpenGL reference (`--pool`, gone with it). The 3D preparation test compares the worker output with the main thread.
  The alias scope no longer charges nested timers or counts each draw twice.
- Build both local Android benchmarks with game tests. The ordinary distribution build
  omits the commands that populate the two combat scenes. Apply the same isolated
  test fix 999de92449 to the OpenGL benchmark. It waits for the real model before
  starting its AI. Without a monster command, ad_magna reached the same server state
  at 7.728 s (3,957 edicts, 3,947 in use). Never distribute a benchmark package.
- The mock controller now reduces the eye dimensions under load and restores full size
  after unloading. All 14 motion target attachments and the four harness checks passed.
  The subtests for flat scaling, scene captures, temporal particles and the underwater
  discharge were also re-enabled.
- The Windows profiler assigns 98.6% of active GPU time in the flat scene and 99.3%
  in the mock scene. The sums exclude time waiting for the swapchain and queue idle.
  Use `gpu_idle_ms` and `gpu_wait_ms` to see waits separately. The mobile profile
  avoids extra timestamps outside render passes to keep rendering in tiles.
  The memory check matched 1,532 and 1,533 resources on desktop, 1,621 and 1,620
  on the mobile profile. Both profiles passed planted loss and version errors.

## Quest 3: pipelines by sample count (2026-12-26)

The integrated APK (224181416b), two launches of each side. Total PSS in MiB, first and second launch:

| Scene | only the chosen sample count's (default) | `-vkfullwarm` |
| --- | --- | --- |
| vrstart | 2195 / 2239 | 2473 / 2445 |
| e1m1 combat | 2239 / 2103 | 2363 / 2325 |
| ad_magna | 2728 / 2681 | 2892 / 2899 |

The GPU's p50 is the same within the launches' spread (about 11.7, 11.5 and 11.8 ms), so is the start (the map shown
after 6.9 and 7.2 s), and no launch missed a pipeline. **Kept as the default.** MSAA changed while playing costs once:
1 to 2 about 35 ms of late pipelines, then to 4 about 50 ms; back to 1 and to 4 again nothing. A map loaded 7 s after
that had four late ones. The process still takes more than OpenGL's did (1920, 1759 and 2389 MiB there).

## The full suite on 224181416b (2026-12-26)

364 cases against `next`'s results of the same morning. Two that failed there pass (reload_eject, reload_front). What
failed here and not there:

- settings_page: its list was stale; made again with H3.
- xr_runtime: the test wanted d3d11.dll unloaded with the runtime, but NVIDIA's Vulkan driver loads it for itself before
  any runtime. The test compares with the state before the runtime now.
- oneusecues ran out of time on the busy PC; alone it passes 27/0. agrunt_284 (10/0) and agrunt_285 (18/0, 320 s: slow on a busy PC, it timed out in earlier runs of OpenGL too) pass alone.
- agrunt_248 varies between 20 and 26 of 26 in OpenGL's runs too.

## Without OpenGL (H3, 651b2d56bc, 2026-12-26)

- **Suite:** 355 cases. Five failed for their lane's setup (missing links, another test's pictures) and pass repeated.
- **Pictures** before and after the removal, 301 on each profile: equal but for the menu's search page (OpenGL's settings
  are gone from it), flat_boot's fade (differs between two runs of one build) and the hub gate. The gate's still
  depends on the game folder's cache: in fresh folders both builds agree within 2 of 255.
- **Linux** (WSL, lavapipe): builds without a GL library, eight flat scenes agree with the RTX 4090's pictures within
  `lavapipe.py against`'s limits, the graphics page to the bit. One pipeline missed there: vr_triangles[MODE=0] on
  RGBA8/D24S8 without samples. The window check wasn't repeated.
- **A trap:** the kit's `relit` store was found empty at 19:50 (every tree links to it); e1m1 is then lit by its original
  light and pictures differ by 8 to 29 %. It was filled again from the author's checkout. `git worktree remove` on a tree whose
  `quakevr/relit` junction is still there may do that: use the kit's `remove_agent.ps1`.

**Quest 3 against OpenGL** (d4e2d78ce3; three launches each, `quest_ab.py`, label h3, medians, ms):

| Scene | GPU p50 | GPU p99 | CPU p50 | frame p50 | GPU clock | memory |
| --- | --- | --- | --- | --- | --- | --- |
| hub, 0.80 | 12.68 to 11.67 | 13.03 to 12.07 | 7.06 to 5.25 | 13.83, 13.88 | 640 to 545 MHz | +427 MB |
| e1m1 fight, 0.55 | 11.80 to 10.97 | 12.10 to 11.26 | 7.29 to 5.47 | 13.82, 13.87 | 640 to 545 MHz | +505 MB |
| ad_magna, 0.55 | 23.68 to 11.72 | 24.71 to 11.95 | 16.55 to 11.74 | 24.60 to 13.80 | 640 MHz | +305 MB |

Memory is the open point: 12 to 28 % more than OpenGL.

### An older frame's rows along the lens's lower edge (fixed, f35ab0d872)

The pictures of that run showed a thin orange line in Vulkan's fight and ad_magna: the hub's boards. An eye drawn into a part of
its image (`vr_eye_subimage`) with a density map loses its last rows when its height is 1 to 16 rows past a multiple of 320, the
tiles' height there: 961 to 975, 1288 and 1612 did, 979 and all others tried didn't, nor 968 without foveation. Nothing is
drawn or cleared in them. What didn't help: a shorter part for the compositor (the rows are the image's, not its sampling), a
larger render area (the driver goes by what is drawn). The height is now a multiple of 32 on a tiler, 0 to 31 rows less.
`quest_rows.py` draws each height over two different older pictures and looks for rows that differ between the two: 130 pairs over 28
heights, none; the same check finds every bad height of the builds before. GPU times unchanged (11.7, 11.1, 12.1 ms).
Not covered: a full-size image of a height just past a multiple of 320 (`vr_xr_eye_scale`, other headsets; the Quest 3's 1760 is fine).

## Speed (H2, 2026-12-26)

**PC against OpenGL**, the core set, one repeat, the quiet RTX 4090 PC, `pc_ab.py`, before the recording thread. OpenGL to Vulkan, ms:

| Scene | CPU p50 | GPU p50 | frame p99 |
| --- | --- | --- | --- |
| idle_e1m1 | 1.02 to 1.30 | 1.26 to 0.91 | 3.02 to 2.96 |
| idle_range | 1.41 to 1.84 | 1.73 to 1.48 | 5.53 to 2.98 |
| teleporter_start | 1.78 to 2.34 | 1.99 to 1.49 | 5.62 to 3.71 |
| teleporter_loop_r2 | 2.41 to 2.69 | 3.77 to 2.15 | 5.80 to 3.75 |
| combat_48 | 5.21 to 4.67 | 3.24 to 3.12 | 6.61 to 7.37 |
| props_500 | 4.72 to 4.57 | 2.40 to 2.17 | 6.77 to 7.64 |
| ragdolls_32 | 5.19 to 4.79 | 2.91 to 2.66 | 8.32 to 8.94 |
| particles_dense (quiet repeat) | 3.01 to 3.55 | 3.40 to 2.76 | not taken |
| decals_1024 | 1.51 to 2.07 | 1.86 to 1.60 | 5.63 to 3.58 |
| gore_slash_32 | 5.14 to 5.49 | 2.87 to 2.46 | 7.49 to 8.86 |
| lights_32 | 1.93 to 2.74 | 2.42 to 1.96 | 5.76 to 4.52 |
| load_e1m1 | 2.52 to 1.38 | 1.26 to 0.91 | 80.8 to 32.4 (CPU p99) |
| combined | 9.90 to 9.10 | 5.36 to 4.57 | 11.50 to 11.64 |

The GPU is faster everywhere. The CPU was slower in the light scenes (recording) and the frame's p99 in four busy ones: open, and to
be measured again with the thread and more repeats. One repeat only: differences under about 5 % say nothing.

**The recording thread** (`vk_thread.c`; CPU p50, off to on): idle_e1m1 1.46 to 1.23, lights_32 2.31 to 2.01, particles_dense
3.55 to 3.49, combat_48 4.53 to 3.85 (p99 7.19 to 6.12, its GPU 3.15 to 3.35: repeat). 90 golden pictures equal with and without it but
for the wrist gadget in the left eye of `water`: it has two states from run to run, in OpenGL's recordings too (`e8aref`).

**The world's cull on the Quest** (0.55 ms of the hub): a leaf's visible set holds 98 % of vrstart's 97,343 marks. Leaving out
groups of 64 on the CPU would keep 65 to 84 % there: about 0.1 ms, not done.

### The world's `discard` (Quest)

On Adreno a draw whose program has a `discard` anywhere, taken or not, doesn't fill the low-resolution depth (LRZ), so nothing behind it is
rejected early. Every solid world program had one: the carved world's (`holes_discard.glsl`). It is now compiled in only while
the map has a hole (`WORLD_CARVED`, bit 30 of the settings; `r_world.c` R_PlanWorld sets it; also on a map's first frame, and the warm
step makes each world pipeline's carved twin, so the first crater doesn't wait for its pipelines). With it went from the
program without marks (`QVR_NOMARKS`) the held props' blood and glow: `R_BModelMarked` sends those to the full program.

Don't put a `discard`, or a write of `gl_FragDepth`, into a program that draws opaque things on the Quest: give it a setting.

### Measuring on the Quest

- `VrApi`'s MHz in the log is not the clock a trace ran at. `/sys/class/kgsl/kgsl-3d0/gpuclk` is. The headset moves it between 285
  and 690 MHz, so two launches' milliseconds can't be compared unless it is pinned: `setprop debug.oculus.gpuLevel 3` (492 MHz)
  before, an empty value after. An earlier note here gave gains over OpenGL in cycles from `VrApi`'s clock: they were wrong and are gone.
- At a pinned clock the render stage repeats within 0.03 ms, the binning stage within 0.25.
- `r_perf_off` and the tunables are compiled out of a release build: a variant that sets one there compares a build with itself.
  Look for "Unknown command" in `app.log`.
- On the Quest preset the moving lights are in the lightmap (`vr_gl_world_dlmap 1`): the world is drawn unlit in a fight too.


## The Quest's frame, by its parts (2026-12-26, the night)

Quest 3, its GPU pinned at 492 MHz, the preset `quest_preset_quest3_72.cfg`, a frozen scene, `ovrgpuprofiler` traces (`scratch/strial.py`,
`qvar.py`). The eye pass, ms:

| Scene | Before | Now |
| --- | --- | --- |
| vrstart (hub) | 10.2 | 7.2 to 7.5 |
| e1m1, a frozen fight | 10.7 | 5.9 |
| ad_magna | 10.4 to 10.5 | 5.6 |

What did it, in the order it was made:

- The world's `discard` compiled in only while something is carved (`WORLD_CARVED`, above).
- **`NO_RETRO`** (bit 6 of the settings): the retro textures' code is gone from the world's program while `vr_retro` and `vr_retrolight` are off.
  Dead code in the world's fragment shader isn't free on Adreno.
- **The live marks' grid** has the finest cells that fit its table (8 to 32 units): what a marked pixel costs is the walk over its cell's
  list. 1.2 ms of the fight.
- **Foveation by a rate image of our own** (`VK_KHR_fragment_shading_rate`) instead of the runtime's density map.
- **The models' indices reordered** at load for the vertex cache (fewer vertices transformed for the same triangles).
- **The world hides models** (`vr_occlusion.cpp`): each eye's nearest large faces are drawn by the CPU into a depth buffer of 256 columns, a
  job per eye, and a model or a door whose box is behind it is not drawn. Its rules:
  - The faces are the world's own, the compiler's splits put together again. A carved box is cut out of them.
  - A model must have been hidden for 16 frames. The view entities, posed models without a box and what a gate may split are always drawn.
  - It rests where it isn't worth its cost: under 48 models and 12,000 triangles, or when it hid too little (asked again after 90 rounds).
  - `r_perf_off` 4194304 turns it off in a developer's build. **`Misc/quakevr/vulkan/occlusion_check.py`** compares pictures with
    and without it at places in ad_magna, ad_tfuma, e1m3 and the hub, and through carved holes. It fails when the holes aren't cut out.

### Tried, and not faster

- Index-only levels of detail for the models.
- The world's vertex positions in a buffer of their own (12 bytes a vertex, not 68): the hub's binning without models is 0.75 ms with it and without.
- The models' vertex shader cut to nothing: 0.1 ms of 1.6 ms of binning. What binning costs is the number of triangles.
- Marks and lights split into draws of their own. Groups of marks culled by the CPU. Barriers that let binning overlap the frame before.

### Where the rest is

- The hub's eye pass of 7.2 ms: its models 2.2 ms (1.2 of it binning), the world's shading about 1.4. None of the world shader's features is more than
  0.2 ms by itself (marks, permanent marks, looks, specular, fullbrights, fog and light cap, each compiled out in turn).
- ad_magna is bound by the CPU.

### The main thread in ad_magna

`6541bbc31d`: hidden models are left out before their light, grid and transform are worked out, and the depth buffers begin before the hands are
posed. One launch of each build, clocks pinned: "screen" 10.00 to 8.84 ms in ad_magna, but 4.11 to 4.30 in the hub and 3.78 to 4.32 in the fight. The
losses aren't confirmed or explained yet: HANDOFF.md, 3.1.

### The PC against OpenGL again (2026-12-27, `b5d4ea6049`, 3 repeats)

OpenGL to Vulkan, ms:

| Scene | CPU p50 | GPU p50 | Frame p50 | Frame p99 |
| --- | --- | --- | --- | --- |
| idle_e1m1 | 1.35 to 0.98 | 1.28 to 0.92 | 1.41 to 2.78 | 1.57 to 2.94 |
| particles_dense | 3.52 to 3.02 | 3.48 to 3.10 | 3.59 to 3.18 | 4.12 to 4.92 |
| combat_48 | 3.41 to 3.57 | 3.30 to 3.35 | 3.49 to 3.69 | 5.61 to 5.78 |

idle_e1m1's frame waits in "swap" for the 360 Hz display with vsync off (HANDOFF.md, 3.2). combat_48's loss is in "shadow maps", 0.13 to 0.26 ms.
