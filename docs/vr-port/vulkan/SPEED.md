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

## Quest figures of 27 December with a cold launch

Both apps of a comparison used one file for their finished pipelines. The file is refused when the shaders differ, so an app that followed the other one often had to compile again, and the compiling ran on into the first scene. In the 26 comparisons of two builds this hit 27 of the 53 launches of the old build and 11 of the 53 of the new one, which makes a change look better than it is: by up to 1 ms of CPU time in ad_magna as the first scene. A cold launch also holds more memory: about 60 MiB in the median of 60 pairs, but single pairs differ from 117 less to 360 more.

No decision in this document changes when only the warm launches are read. These sizes do. Each side has one or two launches, so take them as rough.

| Label | Figure | As printed | Warm launches only |
| --- | --- | ---: | ---: |
| `s27partQ` | ad_magna, CPU p50, ms | no clear change | 12.08 → 11.62 |
| `s27memdeepA`, `s27memdeepB` | hub, PSS, MiB | −58 | −73 and −99 |
| `s27memdeepA`, `s27memdeepB` | frozen fight, PSS, MiB | −120 | −87 and −86 |
| `s27memdeepA`, `s27memdeepB` | ad_magna, PSS, MiB | −78 | −81 and −45 |
| `s27magpaired` | ad_magna, PSS, MiB | −46 | −110 |
| `s27magpaired` | ad_magna, CPU p50, ms | 12.14 → 11.82 | 11.56 → 11.14 |
| `s27hide` | hub, graphics memory, MiB | −51 | −36 |
| `s27hide` | ad_magna, graphics memory, MiB | −79 | −88 |

`quest_ab.py` now gives each APK a file of its own and makes a launch again that started cold. Its report names the cold launches of older labels.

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

In the combined Quest 3 test at 90 Hz and 0.75× (`s27wide90`), the first ad_magna baseline started cold and ran at a lower CPU frequency. Restricting the comparison to launches at 2361/492 MHz, CPU/GPU medians for the baseline were 11.35/7.67 ms and for the two new runs 10.80/7.40 and 10.77/7.31. App rates were 81.88, 84.90 and 85.96 fps. These are frozen views, with the non-LTO build. The baseline has too few matched runs to infer a reliable change in missed intervals.

## Optional NIS scaling on Quest

The shader list had restricted NIS to desktop even though the headset could request it. The mobile program now uses 32 × 12 blocks to fit in 16 KiB of workgroup memory. Signed tile origins preserve the filter border. Surplus invocations stop after the last group barrier. The desktop still uses 32 × 24. A desktop test that dispatched each kernel at the same resolution found six pixels with a one-step color difference in a 960 × 540 capture. Both passed the sharpness, HUD and scale tests.

On Quest 3 the first working version with variable-index loops was extremely slow. In the short e1m1 check at 0.6×, expanding the fixed filter taps reduced median GPU span from 295.87 ms at 640 MHz to 12.69 ms at 492 MHz. App fps went from 3.37 to 71.40 at a 72 Hz target (`s27nisq3` and `s27nisq2`). The reference here is the looped Vulkan kernel. No default setting changed. Captures at 0.4×, 0.5×, 0.6×, 0.75×, 0.9×, 0.99× and native had both eyes present. Outside the NIS range the renderer retains its existing fallback.

## Reusing data across eyes and frames

The cluster grid for each eye has its own output. A single compute dispatch builds both when both sets of lighting inputs are ready. The sequential path keeps its original ordering when the views reuse the same storage. Three 900-frame launches per build on the 4090, with single-pass stereo and pass timings on, gave the following medians in ms (`s27_clustersPC`).

| Scene | GPU light clustering, before → after | GPU 3D, before → after |
| --- | ---: | ---: |
| 48 combatants | 0.0079 → 0.0009 | 2.776 → 2.762 |
| Combined stress | 0.0105 → 0.0021 | 4.441 → 4.426 |

For soft lines and points the GPU now expands one 64-byte record into a quad. The CPU used to build six 40-byte vertices for each eye. A frame and mutation check lets the second eye use an unchanged upload from the first. In the particularly heavy 48-combatant hit-zone, grab and disarm debug view, three runs per build gave 41.80 → 25.33 ms per frame for expansion on the GPU. Two more per build gave 25.12 → 22.32 ms for sharing uploads (`s27_lineBusy`, `s27_lineReuse`). These are debug-overlay numbers. Ordinary gameplay has far fewer lines. Desktop, overlay and emulated mobile comparisons passed 114 pictures in total.

Characters can share the same starting bone transforms. The cache matches the immutable rig, all pose keys and exact interpolation inputs before entity-specific animation. Recomputing every hit in verification builds gave identical bone data for 21,499 hits on Quest and 6,471 on PC. The two-seat test passed 4 checks, the AD rigs passed 65, and all 32 comparison pictures passed. With the verification removed, the separate Quest profiler run showed armed relink time falling from 0.83 to 0.72 ms in ad_magna and 0.58 to 0.53 ms in the fight. At 90 Hz, 0.75×, reversing the build order gave whole-frame CPU busy medians of 11.18 → 11.12 and 6.62 → 6.54 ms, respectively, averaged over two launches per build (`s27scopePose`, `s27armBack`). The earlier run included a lower CPU frequency on the baseline.

## Attachments, pipelines and tests

The temporal resolve reads the stencil bits directly. Only DLSS still needs a separate reactive mask. For single-sample refraction with order-independent transparency, the shader can read the finished opaque scene while the pass writes accumulation and revealage. MSAA keeps its resolve. A 1680 × 1760 test with both features active eliminated 12,042,240 bytes of opaque color storage and 3,096,576 bytes of mask storage. That frees 14.4 MiB inside the allocator. The total size of its driver allocations stayed the same. The 4090's median GPU time changed by less than 0.01 ms in each of the three scenarios (`s27_passB`).

Both temporal tests compared motion, history and reactive pixels against the reference. The headset test also compared SpaceWarp output. All 79 water, AA and multiview pictures passed, as did 84 pass combinations each on desktop and emulated mobile. The later warm-list comparison had six differences, all from one animated lava scene. Two independent recaptures passed against the earlier image, one with identical left-eye pixels and the other within one color step.

The shader review covered the shared prelude and all shader directories. Static SPIR-V counts helped find candidates. Timing on the target hardware decided which changes to retain. The review also caught concurrent writes in the recording self-test. A single invocation now writes each output word.

* [Godot's pipeline compilation monitors](https://docs.godotengine.org/en/stable/tutorials/performance/pipeline_compilations.html) separate loading work from first-use compilation during play. Tracking the latter here identified 14 common missing desktop combinations, accounting for 38 first-use events across the captures. The repeated firing-range run had no misses. A later headset run identified three additional direct-view combinations, including a blended overlay and IQM gore. All three are in the warm list now.
* [Khronos on descriptor management](https://docs.vulkan.org/samples/latest/samples/performance/descriptor_management/README.html) discusses sharing buffers and reducing descriptor work. A trial grouping 64 model records per page removed most descriptor pushes but cost about 0.07 ms of CPU time in the combat and combined runs. It was discarded.
* [Khronos on pipeline barriers](https://docs.vulkan.org/samples/latest/samples/performance/pipeline_barriers/README.html) explains how dependencies affect overlap. Submitting world culling earlier helped the first Quest fight comparison. Reversing the run order erased the gain and increased missed frames, so that submission stays batched.
* [Meta on fixed foveation](https://developers.meta.com/vr/essentials/fixed-foveated-rendering/) recommends measuring on the target headset. On Quest 3, in one frozen fight at 1× and 120 Hz, switching off foveation raised GPU span from about 10.4 ms to 19.6 ms. These short diagnostic blocks in `s27diagt1` identify shading pressure. They do not predict the average rate during a level.

## Foveation and headset rates

The Quest 3 120 Hz preset is opt-in. It requests 120 Hz and starts at full scale, with dynamic resolution. On hardware with a fragment shading rate attachment, Performance uses a 30° full-rate radius, compared with 35° on High. Both use a second boundary at 50°. Other presets keep their previous boundaries. The runtime foveation fallback uses High. A failed refresh-rate request is retried at a limited rate.

The 35°, 32°, 30°, 28°, 25° sweep in both directions gave GPU spans of 11.05 → 9.55 ms in the paused fight and 8.45 → 7.98 in the hub going from 35° to 30° (s27zones1). The cost is a coarser ring in the periphery. At 1680 × 1760, 0.53% and 0.51% of the hub's eye pixels changed by more than 16/255 in at least one channel. Repeating High changed 0.024% and 0.004%. In the fight these were 1.32% and 1.20% against repeat differences of 0.81% and 0.67% (s27zone120). Judge the ring in a headset, especially in peripheral text and fencing.

* [Khronos' dynamic shading rate sample](https://docs.vulkan.org/samples/latest/samples/extensions/fragment_shading_rate_dynamic/README.html) uses compute to generate the rates. For a changing gaze on desktop we write directly into the rate attachment when the device supports the full image usage. The other path reuses tile calculations across columns and rows on the CPU. An exhaustive comparison over 5,100 cases matched 102,902,009 tiles. The GPU version matched 80 captured maps, including gaze at the edges and partial tiles. In four alternating pairs with gaze moving every frame at 2048, the desktop main-thread median was 1.05 → 1.01 ms in a quiet scene and essentially unchanged in combat (s27_fsrFinal).
* [Qualcomm's per-view rendering techniques](https://www.qualcomm.com/developer/blog/2023/10/reducing-rendering-work-and-memory-operations-stereoscopic-scenes-new-multiview-extensions) suit different eye rectangles. On this headset the common projection would add roughly 408 pixels across a 1680-wide image. Our [Quest probe](PROBES.md) found increasing costs for separate viewports as the triangle count rose. The current projection and viewports stay.
* [vkQuake's releases](https://github.com/Novum/vkQuake/releases) describe reducing draws by grouping geometry. In the Quest comparison alternating grouped and individual world draws, the grouped path gave about 8.86 ms of GPU time against 9.71 in AD Magna and 8.43 against 8.60 in the hub. The fight was mixed (s27arr1).

### What the Quest 3 sustained

The budget is 8.33 ms at 120 Hz and 11.11 ms at 90 Hz. CPU and GPU timelines overlap. Either can limit throughput. The app rate and skipped OpenXR periods show delivery more directly than the median render time.

The first sweep of **all 30 campaign entrances** used the 90 Hz graphics preset forced to 120 Hz at fixed 1×, with AI running. Each map averaged 119.59–119.98 fps. There were 68 skipped XR periods across all maps and at most 15 on one map (s27c01 to s27c06, ThinLTO). These are stationary views.

At 0.75×, 90 Hz, the same build gave these results with AI running (s27workAD). The two rows for Magna use the same level.

| AD workload | App fps | GPU p50 ms | CPU busy p50 ms |
| --- | ---: | ---: | ---: |
| Sepulcher entrance | 89.72 | 6.14 | 7.50 |
| Tears entrance | 89.79 | 4.45 | 7.63 |
| Magna entrance | 85.94 | 7.63 | 10.43 |
| Magna with every monster awake | 38.63 | 15.70 | 24.40 |

Physics alone averaged 10.98 ms in the last case. Reducing the number of shaded pixels cannot recover this CPU time.

### Quest 3 120 Hz preset and motion

The opt-in preset uses a different foveation radius. Each row here comes from one live 120 Hz run at fixed scale and one with dynamic resolution (s27p120Lfix and s27p120Ldyn). Both used the same ThinLTO package, controller poses, ordinary monster AI and the explicit quest_preset_quest3_120.cfg file. SpaceWarp was off.

| Scene | Fixed 1× fps | Dynamic fps | Scale seen in dynamic run | Fixed CPU / GPU p50 ms |
| --- | ---: | ---: | ---: | ---: |
| E1M1 entrance | 119.97 | 119.97 | 1.00 | 3.57 / 5.01 |
| E3M6 entrance | 119.77 | 119.89 | 1.00 | 4.99 / 6.30 |
| Hub | 109.50 | 119.47 | 0.80 | 4.58 / 8.07 |
| Staged fight | 97.38 | 117.56 | 0.55–0.65 | 6.80 / 9.18 |

The route tests use the desktop flight coordinates with enemies active, god mode and noclip. A human player's timing, turns and interactions will differ. The app rate covers all the recorded periods, including stutters. Each route uses three blocks, about 40 seconds on the 120 Hz display and about 30 at 90 Hz.

| Camera route | Requested Hz | Fixed scale | App fps | Skipped periods | CPU / GPU p50 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| E1M1 | 120 | 1.00 | 119.78 | 8 | 4.79 / 5.42 |
| E3M6 | 120 | 1.00 | 117.72 | 73 | 5.14 / 5.63 |
| E4M8 | 120 | 1.00 | 119.33 | 25 | 4.93 / 5.58 |
| AD Tears | 90 | 0.75 | 75.98 | 328 | 12.35 / 5.42 |
| AD Sepulcher | 90 | 0.75 | 88.43 | 36 | 8.46 / 5.26 |

These fixed-scale runs were s27route0 and s27routeAD. The second AD run on the next build (s27routeADfinal) gave 77.28 and 88.27 fps. In Tears the CPU exceeded its 11.11 ms budget in 1,551 of 2,462 samples in the first run. Lowering the render scale alone leaves most of that CPU load in place.

Dynamic resolution in a new build encountered a 691 ms frame on the first E1M1 run (111.67 fps). The shader pack had changed, invalidating the saved pipeline cache. Sequencing the maps in reverse with the cache warm gave 119.15 in E4M8, 116.47 in E3M6 and 119.77 in E1M1 (s27route1 and s27route2). Startup and cached performance both matter. The 120 Hz preset is useful for the campaign. It cannot guarantee 120 Hz in every room or fight.

## Desktop comparison after integration

On the RTX 4090, pc_ab run s27pcbody alternated the OpenGL reference and the optimized Vulkan build at e9d553ea4c. Each entry is the median of three launches per renderer, 900 frames per launch. The first five scenes use mock stereo at 2048 per eye. The last two have a 90 fps cap. Lower is better. The GPU column measures the 3D work.

| Scene | Frame p50 ms, GL → Vulkan | Frame p99 ms | CPU p50 ms | GPU p50 ms |
| --- | ---: | ---: | ---: | ---: |
| E1M1, quiet | 1.84 → 1.05 | 2.31 → 2.62 | 0.98 → 0.98 | 1.29 → 0.92 |
| 48 combatants | 5.33 → 4.10 | 6.64 → 6.37 | 5.25 → 4.03 | 3.30 → 2.94 |
| Dense particles | 4.40 → 3.08 | 6.15 → 6.57 | 2.90 → 2.99 | 3.48 → 2.68 |
| Combined stress | 9.96 → 9.13 | 11.46 → 11.27 | 9.88 → 9.06 | 5.43 → 4.62 |
| E1M1, fight | 3.15 → 2.57 | 4.10 → 3.81 | 3.07 → 2.50 | 1.71 → 1.21 |
| Flat, quiet | 11.11 → 11.11 | 11.18 → 11.28 | 1.10 → 1.15 | 0.41 → 0.25 |
| Flat, fight | 11.11 → 11.11 | 11.21 → 11.19 | 2.06 → 2.31 | 0.61 → 0.36 |

The two mock stereo p99 regressions recurred in all three pairs. In both scenes, the separate CPU and GPU p99 times improved. In flat play the cap dominates the frame time and there is a small increase in median CPU time. A real PC headset has its own frame scheduling and compositor.

## Direct views and model data

A direct eye view skipped the end of postprocessing, including the trim of unused targets. The once-per-frame cleanup now runs regardless of how the image reached the headset. On the mobile path at a mock eye size of 1024, switching from 0.75× with TAA and upscaling back to direct 1× released 27 MiB of temporal histories, 32 MiB of model positions and a 4 MiB upscaled image. All 63 MiB were still live before the fix after 400 waits. Driver blocks fell by 32 MiB. Turning TAA back on recreated the histories. Desktop, emulated mobile and flat temporal comparisons passed.

Unreferenced MD3 vertices must not shift later surfaces. A test read back indices 0, 1, 2, 4, 5, 6 in a two-triangle model with six packed vertices. Advancing by the packed count gives 0 through 5. In multiview the first view now writes the shared model positions. When separate eye passes are used, each still records the models it sees, including objects visible to just one eye.

## Image and platform checks on the integrated tree

The earlier H3 captures were made before changes to the test hall and the portal on next. Direct comparison with those captures failed 112 desktop and 117 mobile pictures. Running the saved 0ef0d31cea client with the current game files isolated the effect of those content changes.

* 291 of 295 desktop pictures matched. The reference emitted extra loading frames, so its six loading pictures were recaptured separately.
* 297 of 301 emulated mobile pictures matched.
* In both comparisons the four remaining differences were the front and side views of the hub portal in each eye. The images showed the new portal rim and lighting. Repeating the portal and loading tests against f430d6cab4, which already includes that change, passed 10 of 10 pictures on each path. This accounts for all 602 captures using two reference versions.

The eight core self-test groups passed on Windows, the mobile profile and Linux lavapipe. On Linux the window test also passed loss and recreation of the surface, and three screenshots matched the corner checks. The Windows validation run captured 61 images in 12 scenes. All 12 reported zero errors under the existing message filter. One temporal scene counted 4,630 heuristic depth/stencil and model-position overlaps separately. Android ThinLTO passed all 37 package checks. The Android package was built for local headset measurement.

## Desktop with the HD texture pack

These are the checkout builds with the same local game files, 727 HD assets and the same saved graphics configuration. The tests used an isolated copy with configuration writes disabled. The E1M1 console listed 281 external texture paths. Retro shading, retro lighting, normal maps and parallax were enabled. The flat tests used 1920 x 1080 with vsync off and NVIDIA Reflex On + Boost. The stereo test used a mock headset at 2048 per eye.

| E1M1 idle | Frame p50 ms, OpenGL to Vulkan | GPU 3D p50 ms, OpenGL to Vulkan | Frame p99 ms, OpenGL to Vulkan |
| --- | ---: | ---: | ---: |
| Flatscreen, uncapped | 2.027 to 2.906 | 1.794 to 0.614 | 3.344 to 3.440 |
| Flatscreen, 360 fps cap | 2.752 to 2.953 | 1.587 to 0.613 | 4.267 to 4.994 |
| PCVR, mock stereo | 2.314 to 1.114 | 1.174 to 0.871 | 3.514 to 2.773 |

These individual runs compare the earlier local OpenGL executable to 323978ac74 on next. Repeating the uncapped Vulkan test gave 2.878 and 2.906 ms per frame. Turning both retro settings off and on in separate 300-frame tests changed GPU time from 0.543 to 0.613 ms. The GPU had headroom in the flat tests. Timing the wait before input showed 1.665 ms waiting for the previous present to finish on the worker, 0.017 ms in the Reflex sleep call and 0.004 ms on its semaphore in one uncapped run. This led to the separate frame pacing tests below.

## Visibility history on Quest 3

Two models that hashed to the same entry restarted each other's 16-frame grace period. At the AD Magna viewpoint a diagnostic build counted 33.3 collisions per frame. Four entries per bucket, with the oldest use replaced first, let the renderer reject another 23.7 model instances and 2,654 triangles per frame at that spot. The renderer still keeps 4,096 entries. On 64-bit targets the last use fits in existing padding.

These are two launches per version, run base, change, change, base on Quest 3 with a 90 Hz display and 0.75 scale. The fixed views used a 492 MHz GPU. The routes kept AI and clock scaling active. CPU and GPU times are medians within each launch. Visibility on and off matched in the 82 fixed-camera and 24 moving-camera comparisons, including holes cut in walls.

| Scene | Metric | Before | Four entries per bucket |
| --- | --- | ---: | ---: |
| AD Magna, fixed | GPU ms | 7.437, 7.238 | 6.926, 6.925 |
| AD Magna entrance, fixed | GPU ms | 8.03, 8.24 | 7.57, 7.71 |
| Hub, fixed | GPU ms | 8.65, 8.59 | 8.58, 8.65 |
| AD Tears route | CPU ms | 12.13, 12.16 | 11.85, 11.67 |
| AD Tears route | App fps | 76.94, 79.07 | 80.18, 80.14 |
| AD Sepulcher route | App fps | 88.09, 88.35 | 88.06, 88.43 |

The gain is clearest in AD Magna. The hub and Sepulcher frame rates were effectively unchanged. The route runs here include developer logging so that the original test remains reproducible.

## First-use pipeline waits on Quest 3

Each launch below started with an empty read-only game pipeline cache. The driver may still have its own cache. The device ran the moving E1M1 test at 120 Hz and 1.0 resolution scale. The renderer now prefers pipelines needed by the first playable view and includes the combinations for switching to a composite scene. The remaining warm list compiles in the background.

| Warm order | App fps, two launches | Skipped XR intervals | Frames above 42 ms |
| --- | ---: | ---: | ---: |
| Earlier | 114.22, 112.18 | 251, 339 | 8, 9 |
| Revised | 118.09, 118.26 | 79, 70 | 1, 1 |

A separate AD Tears diagnostic found 2.51 seconds of waits longer than 3 ms, including one 927 ms water pipeline. With the missing combinations added, the route reported no missing keys. Frames above 42 ms fell from 15 to 3 and the longest frame fell from 1,401 to 159 ms. The two diagnostic launches had different tracing, so this is evidence about stalls and coverage. It does not measure a steady-state speedup.

Generating the warm table is now an incremental build step. Decoding the generated data reproduced all 2,639 previous entries and the 34 added entries. The stored table fell from 558,490 to 289,181 bytes.

## Fixed resolution with the reviewed renderer

The live tests use a Quest 3, ThinLTO, the matching refresh-rate preset, unpaused simulation and normal game logging. A camera route moves through the level. An entrance test keeps the camera in one location. Each row is a single launch sample. The runtime can change CPU and GPU levels. The application frame rate includes the slow frames. CPU and GPU figures overlap, so adding them does not give frame time.

| Test | Target Hz | Scale | App fps | CPU p50 / p99 ms | GPU p50 / p99 ms | Skipped XR intervals |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| E1M1 route | 120 | 1.00 | 119.76 | 4.86 / 7.44 | 5.45 / 6.75 | 8 |
| E3M6 route | 120 | 1.00 | 118.66 | 5.16 / 8.17 | 5.80 / 7.64 | 44 |
| E4M8 route | 120 | 1.00 | 118.87 | 5.07 / 8.21 | 5.55 / 7.74 | 39 |
| AD Tears route | 90 | 0.75 | 86.58 | 9.97 / 14.76 | 4.92 / 9.46 | 76 |
| AD Sepulcher route | 90 | 0.75 | 88.89 | 7.90 / 13.76 | 4.72 / 9.55 | 28 |
| AD Tears entrance | 90 | 0.75 | 85.39 | 9.15 / 16.31 | 6.95 / 8.17 | 126 |
| AD Sepulcher entrance | 90 | 0.75 | 89.86 | 7.44 / 10.26 | 5.90 / 7.15 | 5 |
| AD Magna entrance | 90 | 0.75 | 86.46 | 10.17 / 14.43 | 8.01 / 8.87 | 99 |

Skipped XR intervals count gaps between predicted display times. They cannot tell us how many frames the compositor repeated. Campaign scenes approach 120 Hz. Some CPU frame times in the heavier maps exceed the 11.11 ms budget at 90 Hz even with GPU time to spare. Lowering resolution alone cannot guarantee those deadlines.

An earlier interleaved comparison, before the final diagnostics changes, gave these application rates at 120 Hz and 1.0 scale. The order was base, revised, revised, base. The base already had the new warm list.

| Route | Base fps | Revised fps |
| --- | ---: | ---: |
| E1M1 | 118.76, 118.72 | 118.08, 119.86 |
| E3M6 | 116.31, 116.24 | 117.00, 118.16 |
| E4M8 | 119.44, 119.09 | 119.36, 119.74 |

The clearest change here was E3M6. The smaller differences are within the spread of these short runs. Use quest_ab.py with --live and --scale for this test. For a comparison to older developer-logging runs also use --developer. On some maps printing a warning for every model can distort the CPU timing significantly.

## Frame pacing with HD textures and Reflex Boost

These Windows runs used the RTX 4090, personal graphics settings including retro lighting, the HD pack, three swapchain images, vsync off and Reflex Boost. The base is 323978ac74. Host pacing now applies the frame rate cap with Reflex enabled. The driver receives a zero minimum interval, with Reflex sleep and markers still active. The frame rate limit therefore has one owner. The low-latency path submits and presents on the render queue.

Each cell in the timing columns is a mean of two per-launch values, in ms. The order was base, revised, revised, base. The first pair of rows isolated the pacing work with 1,200 frames per launch. The second sample included the other renderer changes and had significant background activity, with 2,100 frames per launch. Compare within each row. The load varied far more than would be acceptable for comparing rows from different samples.

| Sample | E1M1 scene | Cap | Base p50 | Revised p50 | Base p99 | Revised p99 | Base mean | Revised mean |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Pacing | Idle | 360 | 2.863 | 2.777 | 4.782 | 2.909 | 2.911 | 2.795 |
| Pacing | Fight | 360 | 4.474 | 4.270 | 5.738 | 5.359 | 4.457 | 4.249 |
| Combined | Idle | 360 | 4.586 | 4.259 | 10.185 | 11.309 | 4.739 | 4.450 |
| Combined | Idle | Off | 3.735 | 3.291 | 11.698 | 12.910 | 4.342 | 4.003 |
| Combined | Fight | 360 | 5.638 | 5.163 | 16.575 | 13.772 | 6.695 | 6.107 |

At 360 fps the budget is 2.778 ms. The pacing change reached that median in the quieter idle test. Driver-reported simulation to GPU end went from 5.685 to 5.355 ms there, and from 8.850 to 8.325 ms in the fight. Other runs under load gave mixed latency results and occasionally worse medians. In the combined test the idle p99 worsened both with and without the cap. These runs establish neither a universal latency improvement nor a sustained 360 fps under load. For frame generation, wait for the requested multiplier to appear in the runtime statistics before starting the timed window.

## Repeat on the integrated Quest 3 build

Each route ran once after the benchmark marker fix, with the headset clock, fixed render scale, the selected refresh rate and ThinLTO. This sample predates seven extra line warmups and the rate-image coverage guard. The original headset app was restored and checked after each visit. All five routes produced complete markers.

| Route | Display Hz | Scale | App fps | CPU p50 / p99 ms | GPU p50 / p99 ms | Skipped XR intervals |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| E1M1 | 120 | 1.00 | 119.80 | 4.72 / 7.26 | 5.52 / 6.84 | 6 |
| E3M6 | 120 | 1.00 | 117.62 | 5.37 / 8.44 | 5.87 / 7.81 | 91 |
| E4M8 | 120 | 1.00 | 119.31 | 4.95 / 8.38 | 5.81 / 7.71 | 19 |
| AD Tears | 90 | 0.75 | 86.05 | 10.00 / 15.35 | 4.97 / 9.41 | 87 |
| AD Sepulcher | 90 | 0.75 | 88.47 | 7.99 / 14.66 | 4.86 / 9.64 | 41 |

An XR interval is counted when the next predicted display time advances by more than one refresh. These counts cannot establish how many frames the compositor repeated. CPU and GPU work can overlap. E3M6 and E4M8 have CPU tails above the 8.33 ms budget. Both AD routes have CPU tails well over 11.11 ms while the GPU p99 remains below it.

## Local model depth on Quest 3

The local body, hands and held weapons used to draw their depth before shading. The desktop still does this.
On the Quest 3, keeping either the hands' or the body's depth pass made later draws slower. In the same
late HIP3M3 frame, the GPU took 9.0 ms with both, 9.1 with the hands alone, 9.0 with the body alone
and 6.3–6.7 ms with neither. Shading once with depth writes retains the opaque surface. The world and
translucent ghost hands have separate depth rules.

Use `vr_alias_prepass_body -1` for Auto, `0` for direct shading or `1` to force the pre-pass. Auto selects direct
shading on the mobile renderer. `stereo_single_es_test.sh` compares the images in both eyes with the local
pre-pass on and off, including the view with four soldiers and a dismemberment.

The table reports GPU time in ms on an Adreno 740 using the Android release build, mock tracking,
1680 × 1760 per eye, the 120 Hz Standalone preset and scale 1. Dynamic resolution and spacewarp were off.
Each setting ran twice in reverse order, 1,977 recorded frames per scene per run. These are unpaced
engine timings with a fixed simulation step. They exclude the OpenXR compositor and display.

| Scene | Pre-pass median | Direct median | Pre-pass p99 | Direct p99 |
| --- | ---: | ---: | ---: | ---: |
| HIP3M3 active monsters | 7.11 | 5.34 | 16.03 | 7.70 |
| E1M1 six soldiers | 6.75 | 5.39 | 8.43 | 7.21 |
| E3M6 route | 3.84 | 3.85 | 5.68 | 5.65 |
| R2M7 active monsters | 4.96 | 4.80 | 6.75 | 6.35 |

The largest difference came late in the HIP3M3 encounter. For a repeat, the E1M1 fight and E3M6
route are in `Misc/quakevr/vulkan/quest_ab.py`. For the expansions, load the native campaign at skill 2,
enable god mode and issue `vr_test_monsters 4`, `wait30` and `vr_test_monsters 2`. Include at least the next
20 seconds of game time. Inspect CPU time separately from the GPU. The CPU still exceeded 8.33 ms
at the 99th percentile in these encounters.
