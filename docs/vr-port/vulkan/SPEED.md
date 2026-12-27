# Vulkan timing and checks, 27 December 2026

All times below are milliseconds. These runs used the local Quest 3 and the RTX 4090. A desktop run with `-vkmobile` checks mobile code and shader variants. It cannot establish performance or driver compatibility on another headset.

## Repeating the early alias cull

The original measurement used one launch of each build. Repeating b5d4ea6049, 6541bbc31d, 6541bbc31d, b5d4ea6049 on Quest reproduced the regression. In the last detailed CPU profile of each scene, the hub took 5.26, 5.75, 5.46, 5.26, the fight took 5.70, 5.91, 5.96, 5.65 and ad_magna took 13.30, 12.26, 12.70, 13.88. The alias draw count rose from 92 to 104 in the hub and 71 to 87 in the fight.

The early path had changed which models reached the ordinary bounds test. a39be7de3a keeps that test for skipped bounds and preserves watched poses. The extra draws disappeared. A motion test in the hall and ad_magna checks the picture, visible counts and interpolation as the viewer turns. It caught the old error even where every pixel matched. The paired checks passed on 34 motion pictures and 82 occlusion pictures.

For the corrected comparison, each number below averages two launches' busy-CPU medians over the longer samples. Both apps had test commands enabled and ThinLTO off. The order was fix, base, base, fix. CPU level 4 and GPU level 3 were requested for each launch.

| Scene | Before the early cull | Corrected | Change |
| --- | ---: | ---: | ---: |
| Hub | 5.50 | 5.30 | −0.20 |
| Fight | 5.75 | 5.68 | −0.07 |
| ad_magna | 13.80 | 12.06 | −1.74 |

In a second comparison with the fight first, the hub measured 5.33 and 5.38 and the fight 5.72 and 5.68. Treat the two smaller scenes as unchanged. The large map retains its gain. A separate on, off, off, on comparison of threaded command recording yielded 5.31 vs 5.59 in the hub, 5.76 vs 5.97 in the fight and 12.30 vs 12.62 in ad_magna, all in favor of recording on the worker.

Local runs are `vkspeed27`, `vksfix27`, `vksflat27` and `s27qthread`. Use `Misc/quakevr/vulkan/occlusion_motion.py` for the motion check and `quest_ab.py run --pin` for requesting the same performance levels on both runs. The latter saves both old settings, samples the kernel GPU frequency just after each timed block, then restores the settings even when a test fails.

## Windows mirror pacing

A new build at 6e07f93bc4 already ran idle_e1m1 at 1.13 ms with IMMEDIATE. The older 2.78 ms result was intermittent. A five-image MAILBOX trace showed 2.56 ms in `vkQueuePresentKHR` and about 1.74 ms waiting for presentation to finish. Acquiring took about 0.001 ms. A second queue alone did not prevent that wait from reaching the game thread.

c66de33f51 allows the optional mirror to fall behind so the headset can keep rendering. It retains ordered submission and completion at capture, resize and shutdown. Tests with an artificial 4 ms delay before presentation went from 4.97 to 1.17 ms per frame. A forced FIFO fallback with an acquisition fence averaged 1.25 ms instead of 2.78. Normal unstalled IMMEDIATE took 1.13 and 1.15 in one pair. This fixes a stall, with no demonstrated speedup when the driver was already returning immediately.

The window checks exercised forced FIFO, resizing, losing and replacing the surface, and repeated map loads, with recording both threaded and synchronous. The game and stored timings use no artificial delay. 8a9b037fae also reduces host query calls to one per used timestamp pool, including when a frame spans pools.


## Comparing renderers

These are separate medians for CPU busy time, GPU time and frame interval, in ms. CPU and GPU execution overlap. Quest intervals also include pacing by OpenXR. A shorter GPU time at an unchanged frame interval gives more headroom at the selected refresh rate.

| Device and scene | CPU GL → VK | GPU GL → VK | Frame GL → VK |
| --- | ---: | ---: | ---: |
| PCVR, quiet e1m1 | 1.35 → 0.98 | 1.28 → 0.94 | 1.41 → 1.13 |
| PCVR, 48 combatants | 3.41 → 3.43 | 3.30 → 2.98 | 3.49 → 3.49 |
| PCVR, dense particles | 3.52 → 2.95 | 3.48 → 2.74 | 3.59 → 3.04 |
| PCVR, combined stress | 9.90 → 8.06 | 5.36 → 4.49 | 9.99 → 8.11 |
| Quest 3, hub | 5.66 → 3.82 | 12.66 → 7.34 | 13.82 → 13.87 |
| Quest 3, frozen fight | 5.81 → 4.20 | 11.82 → 6.03 | 13.84 → 13.86 |
| Quest 3, frozen ad_magna | 16.52 → 9.70 | 23.73 → 5.07 | 24.62 → 13.90 |

Desktop runs used the RTX 4090, mock headset, 2048 pixels per eye, ThinLTO and vsync off. The earlier OpenGL numbers are from `pcocc1` (three runs per scene) and `pc_core3` (one combined run). The Vulkan comparison, `spd27core`, used three runs per scene after fixing the mirror and before the particle change. P99 frame times for OpenGL and Vulkan were respectively 1.57 and 1.29 in the quiet scene, 5.61 and 5.67 in combat, 4.13 and 3.62 with dense particles, 11.50 and 9.92 in combined stress. A real PC headset has additional runtime and display costs.

Quest 3 run `s27abcore` used ThinLTO, 72 Hz and fixed scales (0.80 hub, 0.55 fight and ad_magna). Two launches each in GL, VK, VK, GL order. Both requested CPU 4 and GPU 3, yet the GPU ran at 640 MHz in OpenGL ES and 492 MHz in Vulkan at every kernel sample. These are observed times under those conditions. The gains include different workloads and driver behavior. Resident memory in the benchmark rose from 1872 to 2398 MB in the hub, 1901 to 2399 in the fight and 2565 to 2913 in ad_magna. The fixed scenes keep the simulation paused.

In `s27level4light` both renderers ran live e1m1 at a measured 545 MHz GPU clock, 0.75 scale and 90 Hz with no skipped intervals. CPU p50 was 4.53 → 3.14 ms and GPU p50 4.81 → 2.93, or 31% less CPU time and 39% less GPU time. GPU p99 was 5.62 → 3.13 ms. This separate check used the same request for CPU and GPU level 4. The headset still chose different clocks in other scenes. In the fixed hub, fight and ad_magna (`s27level4ab`), OpenGL ran at 640 MHz and Vulkan at 545 MHz.

## Live Quest 3 rates

The same posed view with the game clock running, ordinary AI, SpaceWarp off, automatic clock levels and dynamic resolution. One launch per renderer and refresh rate. Frame rates include slow frames across all measured blocks. CPU, GPU and scale are medians. Higher scale increases resolution, so these rows describe a preset's performance and image quality together. OpenGL ES is on the left, Vulkan on the right.

| Requested | Map entrance | CPU ms | GPU ms | App fps | Scale |
| ---: | --- | ---: | ---: | ---: | ---: |
| 90 Hz | e1m1 | 5.47 → 3.95 | 6.28 → 3.48 | 90.0 → 90.0 | 0.75 → 0.75 |
| 90 Hz | ad_sepulcher | 9.57 → 7.28 | 8.92 → 6.06 | 88.5 → 90.0 | 0.50 → 0.75 |
| 90 Hz | ad_magna | 19.26 → 10.66 | 21.93 → 8.36 | 43.1 → 85.0 | 0.50 → 0.75 |
| 120 Hz | e1m1 | 4.78 → 3.51 | 6.44 → 3.57 | 120.0 → 120.0 | 0.75 → 0.75 |
| 120 Hz | ad_sepulcher | 9.97 → 6.72 | 8.85 → 5.71 | 92.7 → 117.3 | 0.50 → 0.75 |
| 120 Hz | ad_magna | 20.95 → 10.47 | 23.28 → 6.12 | 40.3 → 94.5 | 0.50 → 0.60 |

Local labels are `s27normal90`, `s27normal120`, `s27glNormal90` and `s27glNormal120`. They used three blocks of 576 simulation waits per scene. `quest_ab.py run --live --hz 90 --scenes eone,entrance,sepulcher` runs this kind of comparison with longer blocks. It reports measured display frequency, app fps, skips in predicted display intervals and median render scale. The standard frozen tests still use their original scripts.

In separate Vulkan runs `s27play90` and `s27play120`, the hub delivered 90.0 and 119.8 fps. The six-grunt fight delivered 89.3 and 118.3 fps at scales 0.75 and 0.60. OpenXR skipped 20 and 67 predicted display intervals in the two fights. Compositor statistics and predicted skips are different measures. The headset was stationary. This checks throughput and leaves moving-head play and sustained thermals to verify.

With the whole of ad_magna awake (`magna`, distinct from `entrance`), rates fell to 40.7 and 41.3 fps. The 90 Hz test averaged 12.0 ms in the server alone, 10.3 ms of it in physics and game logic. Lowering the render scale to 0.50 could not make that fit in 11.11 ms. For normal play 90 Hz is a reasonable target on Quest 3. At 120 Hz the 8.33 ms deadline confines reliable results to lighter scenes. Neither setting guarantees the rate on all maps.

A second, longer Vulkan run used the new live benchmark (`s27native90` and `s27native120`). Each scene has three blocks of 720 frames at 90 Hz and 960 at 120 Hz. The scales listed are the median scale for both eyes. The count of skipped intervals measures gaps in predicted display times and can exceed the number of late frames.

| Requested | Map entrance | CPU p50 / p99 | GPU p50 / p99 | Scale | App fps | Skips |
| ---: | --- | ---: | ---: | ---: | ---: | ---: |
| 90 Hz | e1m1 | 3.17 / 4.24 | 3.46 / 3.73 | 0.75 | 90.00 | 0 |
| 90 Hz | ad_sepulcher | 7.35 / 10.18 | 6.11 / 7.71 | 0.75 | 89.85 | 6 |
| 90 Hz | ad_magna | 10.58 / 14.67 | 7.86 / 8.79 | 0.75 | 84.90 | 111 |
| 120 Hz | e1m1 | 3.54 / 4.66 | 3.52 / 4.40 | 0.75 | 119.97 | 0 |
| 120 Hz | ad_sepulcher | 6.71 / 10.28 | 5.65 / 6.70 | 0.75 | 117.29 | 134 |
| 120 Hz | ad_magna | 10.70 / 13.95 | 6.60 / 7.40 | 0.55 | 92.50 | 766 |

## Particle work shared with the GPU

The particle vertex shader now selects the atlas cell, derives the soft intersection fade and computes the pull towards the viewer. A batch has a 528-byte shared header. Instance records shrink from 96 bytes to 64, so an upload becomes smaller above 16 particles. The CPU writes the record and lighting in a single worker job. Ordered traces still run on the main thread.

Detailed profiling in `p27l` used three alternating 900-frame runs per build on the RTX 4090, ThinLTO. In dense particles the frame median went from 3.152 to 3.072, CPU from 3.062 to 2.962 and GPU from 2.726 to 2.719. Combat went from 3.726 to 3.730, combined from 8.503 to 8.516. Treat both as ties. Profiling adds overhead, so compare only within this experiment.

The shading counts were identical on the GL reference, PC, multiview and emulated mobile in the full, half, reverse and split cases. Both desktop and mobile paths passed the 35 stereo checks, the 64-cell page, 240 particle simulation steps including split worker jobs, and all 40 reference pictures across the two paths. The combined graphics and shader checks now wait for the pipelines the test actually uses. The old global wait could exhaust its timeout on unrelated background shader work.

In the paired Quest 3 tests (`s27partQ`, non-LTO) fight CPU went from 5.32 to 5.15 ms and GPU from 5.96 to 6.02 ms. The two ad_magna pairs disagreed on the size and direction of the CPU change. No Quest speedup is assumed from this test.

## Shadow cost

The 0.13 vs 0.26 ms combat comparison includes grass work in the Vulkan shadow scope. Shadow-model draws themselves were around 0.08 ms on both renderers in this scene. A GPU experiment for the grass bend map cut shadow CPU time from 0.28 to 0.21 ms but did not improve frame time. It changed 157 texels over a 600-frame check. A CPU variant that skipped untouched rows also lacked a repeatable frame-time gain. Neither experiment is in the game.

### Reuse across lights

The caster list, pose classifications and bounds now survive reuse across the lights in one pass. Each light still checks its own faces. Axis-aligned cube faces use the two extreme corners of each box. The spot path keeps its original eight corners. A visible helmet and a hidden helmet use distinct poses, including when a light falls inside the player's head.

Here are three alternating 900-frame ThinLTO runs per build with detailed profiling enabled (`c27Lp64fL` and `c27LcastersL`). Times are in ms. The rows compare the Vulkan particle build with the same build plus caster reuse.

| Scene | Shadow CPU | CPU busy | Frame | Frame p99 |
| --- | ---: | ---: | ---: | ---: |
| 48 combatants | 0.268 → 0.263 | 3.686 → 3.739 | 3.765 → 3.817 | — |
| Dense particles | 0.714 → 0.652 | 2.974 → 2.947 | 3.080 → 3.074 | — |
| Combined stress | 2.123 → 1.823 | 8.391 → 8.086 | 8.465 → 8.162 | 10.383 → 9.998 |

The combined workload improved consistently across the two build configurations. The shorter scenes were closer than the run-to-run variation in frame time. Tests covered lights close to and far from the head in either order, moving and static lights and 60 reference images. `shadows_check.py` compares every depth bit in both atlases, using layered rendering and single-face rendering. The portal test holds the gust phase fixed. A six-frame sequence showed the GL reference sampling the same moving blade one frame later. At the same phase all 108 checks passed.

### Grouping shadow draws on the GPU

The desktop layered path puts consecutive compatible depth draws into an indexed indirect list. It sends a caster's immutable instance once and reuses its row across lights. A face list chooses the correct model and light face, and stores the mesh offsets for each draw. Direct fallback draws preserve their position in that list. Skinned, swinging and multi-surface models use the original path. The range visible to an earlier draw ends before any later additions. The pack's interface identifier covers the new face layout so that it cannot be reloaded with older shaders.

With three dynamic lights the initial check put 259 instance references into 44 rows, reduced 136 eligible draws to 77 submissions and kept 29 ordinary batches. The reservation for that pass fell from 512 rows in the first trial to 100. The dynamic and static depths agreed bit for bit when toggling the cache and when toggling layered rendering.

Three alternating runs per build on the RTX 4090, ThinLTO, detailed profiling on (`g27L`), gave 1.872 → 1.626 ms of shadow CPU time in combined stress. The GPU timestamp for shadow maps was 0.14 ms either way. Dense particles went from 0.670 to 0.625 ms shadow CPU and combat from 0.271 to 0.276. The combat frame median in this run went from 4.04 to 4.18 ms. The frame ranges varied substantially even in repeated runs of the same executable.

Four alternating 900-frame ThinLTO runs per build with detailed profiling off (`g27raw`) used the same two executables. Each entry is the median across the four runs. Both dense particles and the combined workload benefit. The small combat difference is within run variance.

| Scene | Shadow CPU | GPU 3D | CPU busy | Frame | Frame p99 |
| --- | ---: | ---: | ---: | ---: | ---: |
| 48 combatants | 0.259 → 0.255 | 3.079 → 3.085 | 3.657 → 3.686 | 3.755 → 3.777 | 6.570 → 6.898 |
| Dense particles | 0.650 → 0.605 | 2.729 → 2.727 | 2.920 → 2.833 | 3.049 → 2.971 | 7.345 → 7.202 |
| Combined stress | 1.833 → 1.571 | 4.615 → 4.612 | 8.174 → 7.804 | 8.246 → 7.869 | 10.180 → 9.876 |

The `lights` case in `shadows_check.py` checks both ways to draw the shadow maps, then turns the cache off and on for a second comparison. It requires evidence that multiple draws and multiple references to the same caster were actually combined.

## Quest 3 pipeline memory

The Quest pack used to preload combinations that the engine cannot submit. The depth shaders always omit motion. An alias variant without model AO also omits its AO input. Single-color world and water shaders on the tiler omit motion. Removing redundant combinations leaves the desktop list intact. The game still creates any valid pipeline on demand.

We compared two builds without ThinLTO in both launch orders and reversed the scene order in the second test. These are averages of four launches per build (`s27memdeepA` and `s27memdeepB`, 72 Hz, 492 MHz). Proportional set size (PSS) includes the maps retained from earlier scenes. Compare builds within a row. The first list revision reduced the count at 1× from 1,393 to 1,141.

| Scene | PSS, MiB | CPU p50 | GPU p50 | GPU p99 | Runtime GPU |
| --- | ---: | ---: | ---: | ---: | ---: |
| Hub | 2,609 → 2,551 | 4.83 → 4.90 | 7.39 → 7.40 | 8.37 → 8.40 | 7.95 → 7.95 |
| Frozen fight | 2,678 → 2,558 | 5.54 → 5.57 | 6.87 → 6.87 | 7.51 → 7.27 | 6.71 → 6.70 |
| ad_magna | 2,726 → 2,648 | 11.69 → 11.57 | 5.19 → 5.33 | 5.63 → 5.84 | 5.33 → 5.49 |

The large map's GPU time rose by about 0.15 ms in both timers. Both apps averaged 1.75 skipped intervals per launch there. The second test also revealed an alias pipeline that both lists had missed when the large map loaded first.

We added the remaining preset variants seen in that order. In the first attempt at repeating just the large map, a cold start triggered the automatic graphics preset rollback. One launch ran at 0.90 scale instead of 0.55, so that comparison is excluded. The test now suppresses rollback for a frozen scene and flags changes in scale across the measured frames. It also recovers the runtime's CPU and GPU frequencies separately for the app process from existing logs.

In the fresh base, new, new, base test (`s27magpaired`), each executable ran once at 2,361 MHz CPU and once at 2,208 MHz. The GPU stayed at 492 MHz and scale at 0.55. The pipeline count was 1,393 → 1,142. PSS fell from 2,897 to 2,851 MiB. GPU p50 was 5.22 → 5.20, p99 6.17 → 6.10 and runtime GPU 5.34 → 5.33. CPU p50 was 12.14 → 11.82, and frame p50 13.93 → 13.93. The additional warm entry and controlled repeat resolve the timing concern for this workload. The retained change is a memory saving.

## Image checks

The reference and both Vulkan paths produced identical first mip levels for a 1,708 × 756 text board. A linear blit from 427 × 189 to 213 × 94 skipped parts of thin glyphs. The board's glow sampled these levels, affecting the color history across the hub. Storage-capable text canvases now integrate coverage on odd reductions in a compute shader. The common even reductions still use linear blits. The worst difference at levels 2 to 8 was 76 channel steps out of 255 before and one after. The test includes a one-pixel stroke on a 5 × 4 board.

The tiled mobile path also rejected the preset screens' own motion. It recorded the depth of a second draw with an offset for D32. The D24 projection clamps the near plane at one unit. Matching the slope to that projection and dropping the constant D24 offset restored the motion. One motion sample and one unrelated depth sample out of 65,536 still differ in the desktop mobile emulation. The desktop VR, desktop mobile and flat-screen temporal checks pass with their original tolerances. The mobile check is a comparison of submitted images. Only a hardware session can verify what a player sees with runtime-generated frames.

A follow-up trial deferred draining the recording thread when the driver had already accepted the older signal needed by a frame slot. In three unprofiled runs per build, the dense particle frame median fell 3.27 → 3.16, but its p99 rose 6.75 → 7.02 and combat p99 rose 6.67 → 6.84. We removed this trial. The tested game retains the explicit drain when a wait is needed.

## Using less memory and avoiding repeat work

The Windows startup list has 9 immediate and 1,048 deferred pipeline entries in the measured run. Copying a line used to scan the entire rest of the file for its length. Limiting the copy to the line removed about 686 MB of repeated reads. It reduced the measured time in that function from 44 to 3.1 ms. The two sets of pipeline entries stayed the same.

For sequential stereo views, the second eye reuses the first eye's motion image and resolved depth. The temporal and SpaceWarp passes consume those inputs within one eye. History images and the final color stay separate. A 1680 × 1760 RGBA32F motion image is 45.1 MiB. Since temporal rendering disables eye MSAA, this estimate counts no extra saving for resolved depth. Both the stereo and flat temporal comparisons passed. The reference binary now sees the same map directories as the Vulkan build. The older GL tree's test hall had different geometry and entity numbering.

On Android a loading picture can allocate a swapchain and a full-size window texture before OpenXR takes over. The renderer releases them while the headset owns presentation and retains the surface. The self-test suspends twice and then presents again. In four alternating launches on Quest 3 (`s27hide`), Android reported the following means in MiB after the timed blocks. Graphics memory contributes to process PSS, so the two savings must not be added.

| Scene | Graphics before → after | Process PSS before → after |
| --- | ---: | ---: |
| Hub | 1,209.1 → 1,157.8 | 2,423.9 → 2,357.5 |
| ad_magna | 1,356.8 → 1,277.8 | 2,861.9 → 2,791.2 |

## Culling on large maps

Each group of 64 moving brush models now has one X and one Y index. A downward shadow trace visits the candidates common to both bands, in the same order as before, using the same inclusive box and hull tests. A test build also ran the exhaustive scan for each trace on ad_magna and ad_tfuma. The logged checkpoints cover 180,002 matching traces, including hit fractions, planes and endpoints. The two scans considered 22,218,374 box tests. The index passed 176,417 candidates on to the box test.

Widening the software occlusion buffer from 256 to 384 columns costs up to 144 KiB per eye plus tile metadata. The tests compared 82 still and 34 moving views with the cull disabled, including carved holes and reappearance. With detailed profiling on, three alternating Windows runs per build (`wideD`, 900 frames each) gave these frame medians in ms.

| Scene | 256 columns | 384 columns |
| --- | ---: | ---: |
| ad_tears | 2.837 | 2.728 |
| ad_sepulcher | 2.837 | 2.804 |
| 48 combatants | 4.451 | 4.455 |
| Combined | 9.986 | 9.992 |

In the combined Quest 3 test at 90 Hz and 0.75× (`s27wide90`), the first ad_magna baseline included time at a lower CPU frequency. Restricting the comparison to launches at 2361/492 MHz, CPU/GPU medians for the baseline were 11.35/7.67 ms and for the two new runs 10.80/7.40 and 10.77/7.31. App rates were 81.88, 84.90 and 85.96 fps. These are frozen views, with the non-LTO build. The baseline has too few matched runs to infer a reliable change in missed intervals.

## Optional NIS scaling on Quest

The shader list had restricted NIS to desktop even though the headset could request it. The mobile program now uses 32 × 12 blocks to fit in 16 KiB of workgroup memory. Signed tile origins preserve the filter border. Surplus invocations stop after the last group barrier. The desktop still uses 32 × 24. A desktop test that dispatched each kernel at the same resolution found six pixels with a one-step color difference in a 960 × 540 capture. Both passed the sharpness, HUD and scale tests.

On Quest 3 the first working version with variable-index loops was extremely slow. In the short e1m1 check at 0.6×, expanding the fixed filter taps reduced median GPU span from 295.87 ms at 640 MHz to 12.69 ms at 492 MHz. App fps went from 3.37 to 71.40 at a 72 Hz target (`s27nisq3` and `s27nisq2`). The reference here is the looped Vulkan kernel. No default setting changed. Captures at 0.4×, 0.5×, 0.6×, 0.75×, 0.9×, 0.99× and native had both eyes present. Outside the NIS range the renderer retains its existing fallback.
