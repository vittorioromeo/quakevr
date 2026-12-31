# Quake VR UNLEASHED: Vulkan migration handoff

**Historical snapshot from 00:50 on 27 December.** This predates the integration of the outstanding changes on next and the overnight optimization work.
See [SPEED.md](../../vulkan/SPEED.md) for measurements and test details. The branch state, remaining work and instructions below describe the earlier session.

Written 2026-12-27, 00:50. **Start in `C:/OHWorkspace/qvr-agents/vulkan` on `agent/vulkan`.** The user asked for all work to stop and for this
handoff, to save usage. Nothing is running: no game, build, headset job or worker. The headset's lock is free and its clock pin is cleared.

Older snapshots: [HANDOFF_INTEGRATION.md](HANDOFF_INTEGRATION.md) (2026-12-26, all effects integrated: architecture, per-effect evidence, traps in
comparisons, how to run things) and [HANDOFF_BASELINE.md](HANDOFF_BASELINE.md) (before that). Where they differ, this file is right.

## 1. The task, in the user's words

- 2026-12-25: "Please migrate the entire codebase to use Vulkan instead of OpenGL, maintaining feature parity and aiming for better performance,
  supporting Windows, Linux, and Quest standalone."
- 2026-12-26, about 21:35: "Once you're done with the measurements, please relentlessly optimize the rendering pipeline taking as much advantage as
  possible of Vulkan. Check existing game engines and projects (e.g. vkQuake) to see if there's anything that they do that we could apply. Review
  every usage of Vulkan and every CPU<->GPU boundary, figure out how to best parallelize work and how to fully leverage Vulkan's power. I will be
  away for ~3-4hrs so you have full access to my PC and Quest." That is the work that was interrupted.

Decided by the user: OpenGL goes away completely, no fallback; Vulkan 1.3 is the minimum on PC and Linux; Quest 3, 3S, Pro and 2 are supported
(Quest 2 is called untested until a real one has run it); `gl_compress_textures` and `vid_vsync` 2 to 4 are dropped. Differences too small for a human to see are
fine; missing objects, one-eye problems, temporal artifacts and large shifts are to be investigated.

## 2. Where things stand

- **Every effect is ported and OpenGL has left the game.** Windows flat and VR (mock and FakeXR), Linux (lavapipe) and the Quest 3 run on Vulkan.
- **Local tip: the commit that adds this file, on top of `6541bbc31d`.** GitHub's `agent/vulkan` is still `c74ecbc0c0`, more than 90 commits behind: **the
  work since then exists only on this PC.** `next` is untouched by us and had 83 commits that `agent/vulkan` lacks.
- The user has a PC test copy of an older state (`651b2d56bc`, tree `vkh3`, lane 90) and hasn't reported back on it yet.

What the speed work gave so far. Quest 3 at a pinned 492 MHz, the eye pass on the GPU, ms:

| Scene | Evening's start | Now |
| --- | --- | --- |
| Hub (vrstart) | 10.2 | 7.2 to 7.5 |
| e1m1, a frozen fight | 10.7 | 5.9 |
| ad_magna | 10.4 to 10.5 | 5.6 |

PC, RTX 4090, OpenGL (`vkref`) to Vulkan (`b5d4ea6049`), medians of 3 repeats, ms:

| Scene | CPU p50 | GPU p50 | Frame p50 | Frame p99 |
| --- | --- | --- | --- | --- |
| idle_e1m1 | 1.35 to 0.98 | 1.28 to 0.92 | 1.41 to **2.78** | 1.57 to **2.94** |
| particles_dense | 3.52 to 3.02 | 3.48 to 3.10 | 3.59 to 3.18 | 4.12 to **4.92** |
| combat_48 | 3.41 to 3.57 | 3.30 to 3.35 | 3.49 to **3.69** | 5.61 to 5.78 |

Bold: over the bar (slower by both 5 % and 0.05 ms). [CONTINUATION.md](CONTINUATION.md), "Speed" and "The Quest's frame, by its parts", has the details,
what was tried without gain, and how to measure on the Quest.

## 3. Unfinished: begin here

### 3.1 The last commit, `6541bbc31d`, needs its timing repeated

It has two changes, for ad_magna's main thread:

- `VR_AliasShown` (`vr_aliasprep.cpp`) with `R_AliasPassedOver` (`iw/r_alias_hooks.c`): lists of 16 models or more are tested for sight **before** light,
  grid and transform are worked out. A hidden model only gets its animation carried on.
- `hideEarly` (`vr_stereo.cpp`), `R_HideBegin` (`gl_rmain.c`), the `early` argument of `VR_OcclusionBegin` (`vr_occlusion.cpp`): the eyes' CPU depth buffers
  begin before the hands and body are posed. The round takes them if its matrices are equal.

One launch of each build, both without ThinLTO, clocks pinned (`scratch/pab1_*.prof.txt`), main thread ms:

| Scope | ad_magna | Hub | Fight |
| --- | --- | --- | --- |
| CPU busy | 13.67 to 12.58 | 5.33 to 5.52 | 5.53 to 6.02 |
| screen | 10.00 to 8.84 | 4.11 to 4.30 | 3.78 to 4.32 |
| world+brush | 1.09 to 0.33 | 0.21 to 0.20 | 0.13 to 0.13 |
| alias | 4.30 to 3.88 | 1.34 to 1.51 | 1.15 to 1.50 |

ad_magna gains about 1.1 ms. **The hub and the fight look slower, and that is neither confirmed nor explained**: the planned base, new, new, base order was
cut after two launches. Repeat it first:
`python -B scratch/prof_ab.py <label> base=F:/QVR-Work/vktrees/base_b5d4.apk new=F:/QVR-Work/vktrees/shown_trial.apk --order base,new,new,base` (about 2
minutes a launch). If the loss is real, find which half causes it. Untested guesses: the sight test costs more than it saves where little is hidden, or
the early jobs compete with the main thread for the game's 3 cores. The project's rule is that a speed change stays only if it measures faster.

Its checks passed: `occlusion_check.py` 82 of 82, validation 0 errors, 8 self-tests, geomodrender 34 of 34, desktop and mobile pictures as before, `iw_diff` clean.
Not checked: models popping while the camera moves. Also, hidden models don't call `VR_DrawnLerpSample` now (the hit watch used it; see `r_alias.c`).

### 3.2 PC: the window waits for the display with vsync off

idle_e1m1's extra 1.4 ms is all in the scope "swap" (0.03 to 1.78 ms). 2.78 ms is one refresh at 360 Hz, so an uncapped flat game seems held to the
display's rate. It could also matter for a headset with a slow monitor beside it: the acquire has a zero timeout then, but `FinishPresents` waits for the
previous present. **Which call waits isn't known.** A trial (`scratch/presenttrial.py`, `.sh`, `.patch`; taken out of the tree) tried MAILBOX and 5 images: p50 stayed at
2.78, but none of its prints reached the log, so whether the settings arrived in the game is unproven. Code: `Quake/vk/vk_window.c` (`Record`, `Show`,
`FinishPresents`, `ChooseHow`), `vk_pacer.c`, `vk_thread.c` (`vk_thread_present`, `vk_thread_presented`).

### 3.3 PC: combat_48's CPU

The loss of about 0.16 ms is nearly all in "shadow maps": 0.13 to 0.26 ms. Start at `Quake/vr/vr_lighting.cpp` `VR_ShadowMaps_Frame` (2435). Ideas from the code review,
unmeasured: turned brush props add their indices again for each light (466-554, `drawLayered` 843); model casters could be gathered once a frame
(604); an empty atlas pass (about 2747). particles_dense's frame p99 (4.12 to 4.92) is open too.

## 4. The rest, roughly in order of worth

1. ad_magna's main thread: about 13 µs a visible model, "client read" 1.7 ms (relink 1.4, armed arms 0.8), view entities 1.7, blob shadows 0.6. With no wait left for
   the depth buffers, 384 columns can be tried again instead of 256 (it gave an eye pass of 4.9 to 5.2 ms).
2. The hub's eye pass: models about 2.2 ms (1.2 of it binning, which costs by the number of triangles), the world's shading about 1.4.
3. Core ideas from the review: submit QVK_BEFORE right after the frame hooks; a second mutex for queue2; timestamps only when needed; merged barriers;
   `vk_settle` and EndUploads target ALL_COMMANDS; the Quest's descriptor sets are rebuilt every frame; the whole push block is sent when one word differs; no dedicated
   allocations. CPU: alias instances uploaded again per differing surface (`r_alias_meshpool.c`:130), bones per batch, light and view (`r_alias.c`:825),
   `R_PlanInstances` per view (`r_world.c`:539), `vr_multiview 1` on the PC.
4. From other engines: a symmetric projection shared by both eyes (an estimate of 5 to 15 % of the Quest's GPU), merged world draws, late latching, D16 shadow atlases.
5. Foveation zones: `scratch/zone_shots.sh` (written, never run) and `ratecmp2.py` compare 30/50, 25/89 and 35/50. 30/50 is faster than 35/50; the pictures haven't been compared.
6. Not run since the recording thread and present changes: `core_speed.py`, the full `pack_check.py`, the Linux self-tests (`scratch/thr_self4.sh linux`), and the recording thread
   on the Quest against `-vknothread`.
7. A fair OpenGL against Vulkan comparison on the Quest at a pinned clock (`quest_ab.py`). The earlier one ran at changing clocks.
8. The Quest's memory: 12 to 28 % above OpenGL.
9. `NO_RETRO`'s rest: `quest_walls.py` is named in `vr_glsafe.cpp` but doesn't exist; `vr_gl_mediump` is still in the tunables, `menu_paths.txt`, DESIGN.md:707 and MAP_SHADERS.md:51-76, though
   settings bit 6 is NO_RETRO now.
10. H1's rest: `temporal_check.py`, `eyes.py`, `portal_check.py`, desktop gate pictures, `decals_check.py`, HDR and Reflex, the Linux window check (it misses a `vr_triangles` pipeline), 28 warm-list
    lines that name no program on the Quest.
11. On a real headset: hand clock, `vr_eyecheck`, high-memory maps, loading panel, suspend and resume, the sign of SpaceWarp's motion, a faint dotted 1-pixel line at ad_magna's edge.
12. Merge `next`, then tidy (comments naming old shader files, file renames in a commit of their own). The migration's tools left the tree on 2026-12-31.
    The user plays an evening flat and in VR before it lands on `next`.

Tried and dropped, don't repeat without a new reason: levels of detail for models; a position-only vertex stream for the world (`scratch/posstream_dropped.patch`); marks and
lights split into draws of their own; marks culled in groups by the CPU; barriers for overlapping binning; hardware occlusion queries, CPU rays and a GPU pre-pass at low resolution; skipping the light
clusters' dispatch with 0 lights; a cheaper colour finish.

## 5. Builds, apps and trees on this PC

| What | State |
| --- | --- |
| PC builds in `vulkan` (plain and ThinLTO) | **Stale**: they contain the window trial's prints. Build both again first: `scratch/thr_build.sh`, then with `--lto` |
| Quest 3, installed | `F:/QVR-Work/vktrees/shown_trial.apk`: the code of `6541bbc31d`, a test build without ThinLTO |
| `F:/QVR-Work/vktrees/base_b5d4.apk` | The code of `b5d4ea6049`, built the same way: the baseline for 3.1 |
| `scratch/apk_fast.sh` | Builds a trial app of the working tree in about 80 s into `F:/QVR-Work/vktrees/apkfast/apk/` |
| `F:/QVR-Work/vktrees/vkapk`, `vkglapk` | Packaging trees: Vulkan (`62e233bf5d`, old) and the OpenGL benchmark app |
| `C:/OHWorkspace/qvr-agents/vkref` | The last OpenGL game (`47708e5f27`), for a look by hand: no script uses it any more |
| `C:/OHWorkspace/qvr-agents/vkh3` | Serves the user's PC test copy (lane 90) |

`scratch/` is untracked and local. It holds the tools named here, all logs and `scratch/onquest/` (every headset run). Disk at the pause: C 58 GiB free, F 53 GiB. The kit wants 60 GB free
on C, so look before large builds.

Tools: `final_checks.sh <label>` (validation, self-tests, geomodrender, 1.5 min); `gold_since.sh <label>` (pictures against H3's, 3 min;
`hub_gate_front` always differs from `h3_after` and must be compared with `h3_after_b`; `gore__cut` is noisy by itself); `Misc/quakevr/vulkan/occlusion_check.py --tree vulkan --jobs 3`
(1 min); `strial.py` and `qvar.py` (Quest GPU traces of shader or console variants); `qprof.py`, `prof_ab.py` (Quest CPU, clocks pinned); `quest_state.py` (reads the
headset's state); `pc_core2.sh <label> <scenes> <repeats>` and `phases.py <label> <scene>` (PC timing and its CPU scopes).

## 6. Traps found since the last handoff

- **Pin the Quest's clocks for any comparison.** Unpinned launches can't be compared, for the CPU either. `qclean7.py --pin` and `--trace` do it and clear it at the end. After an aborted run set
  `debug.oculus.gpuLevel` and `cpuLevel` to empty and release the kit's headset lock.
- Variants given to `strial.py` and `qvar.py` are cumulative: a console command stays in force until a later variant undoes it.
- `r_perf_off` and the tunables are compiled out of release builds.
- On Adreno, a `discard` anywhere in a program stops early rejection behind it, and dead code in the world's fragment shader costs time. Settings bits compile code out; only bit 8 is
  free, and `pack_check.py faults` uses it.
- The build's seat-state check refuses new file-scope state and new uses of `cl` and similar in `Quake/vr` and in upstream C. Put scratch data into `mem::Scratch` aggregates. Reflection visits their members automatically.
- `pc_ab.py` takes the ThinLTO build where one exists. A plain rebuild alone isn't what gets timed.
- Don't rebuild `vulkan` or `vkref` during a PC timing run.

## 7. Limits the user or their documents set

- Only on the user's explicit word: releases, public posts, downloads, force-pushes, moving `master`. Landing on `next` and pushing haven't been authorized for the current work; the one push
  they asked for was at the 2026-12-26 handoff. The repository is public: `python -B scratch/design/push_check.py <ref>` looks a ref over first, and "[skip ci]" goes in the tip's message.
- The unattended use of the PC and the Quest 3 was given for 3 to 4 hours from 21:35 on 2026-12-26.
- Quest 3: one job at a time under the kit's `scratch/quest_lock.sh`, updates in place of the Quake VR test app only, its data kept, no uninstall. Its serial is in the kit's `QUEUE.md` and never goes into the
  repository. Test apps (`QVR_ANDROID_TESTS=1`) are never distributed. The Quest Pro is unplugged.
- At most 6 games at once over all sessions (blue screens in December, memory test open). RenderDoc for captures only, no replay. Test games silent, hidden, `-game quakevr`.
- Never write to the Steam folder, never distribute id's files, never commit signing material, device identifiers or personal data.
- Other sessions' trees are theirs. In `C:/OHWorkspace/quakevr-iw` three local files are the user's: `quakevr/humlook_masks.txt`, `quakevr/permanent/quakevr/vrtesthall.ent`, `quakevr/rigs/vrogre.rig2anim.txt`.
- No setting for something that is simply better. Questions for the user go on the kit's questions page, with pictures or clips.
- The Workflow tool only on the user's explicit request; workers, if any, with model opus. The user is watching usage.
- `agent/qpronext` must not land on `next` unproven, and `agent/vkc5` must not be merged.
