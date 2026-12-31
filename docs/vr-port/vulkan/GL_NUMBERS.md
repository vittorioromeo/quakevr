# OpenGL's numbers, to hold Vulkan's against

The bar (../archive/vulkan/DESIGN_LOG.md section 10): no scenario slower at p50 or p99 by more than 5% and 0.05 ms. Milliseconds, medians of the launches.
Two numbers compare only if they come from the same scene of the same tool: ../archive/QUEST_OPTIMISATIONS_LOG.md's (hub 11.0, gib fight 14.2,
ad_magna 15.8) are of live scenes in an older `next` (just after beta 7; "gib fight (6 grunts more"), and not these.

## Quest 3, 2026-12-25

`quest_ab.py run --label vk_quest_ref --apk gl=<A> --apk twin=<A>`: one APK twice, in turns, 3 launches each; so the last column is the
noise of the method. A second visit (`vk_quest_ref_fight`) for the fight. A: `vkref` 381713f87a (`next` 4c79cfebf6 + our commit; built before its
last two corrections, to the pipeline recorder and the self-test, which don't run here), release with the game's tests,
md5 a5fc0e8449b435729580b2aee3e8ea21. Preset Quest 3 at 72 Hz, the scale held, the scene frozen.
Headset at 35-36 C, battery 97-100%, on the charger.

| scene (scale) | figure | GL | the same APK again | biggest difference of a pair |
|---|---|---|---|---|
| hub (0.80) | GPU p50 | 14.16 | 14.16 | 0.04 |
| | GPU p99 | 15.28 | 15.25 | 0.09 |
| | CPU p50 | 7.79 | 7.91 | 0.17 |
| | CPU p99 | 9.37 | 9.23 | 0.23 |
| | frame p50 | 14.92 | 14.93 | 0.05 |
| | the runtime's GPU | 13.28 | 13.28 | 0.05 |
| | draws | 237 | 237 | 0 |
| gib fight (0.55) | GPU p50 | 12.86 | 12.87 | 0.55 |
| | GPU p99 | 13.11 | 13.17 | 0.46 |
| | CPU p50 | 7.67 | 7.77 | 0.17 |
| | CPU p99 | 9.03 | 8.93 | 0.11 |
| | frame p50 | 13.89 | 13.88 | 0.04 |
| | the runtime's GPU | 12.04 | 12.11 | 0.51 |
| | draws | 226 | 226 | 0 |
| ad_magna (0.55) | GPU p50 | 23.13 | 23.12 | 0.07 |
| | GPU p99 | 24.07 | 24.04 | 0.08 |
| | CPU p50 | 15.94 | 15.90 | 0.12 |
| | CPU p99 | 17.25 | 17.34 | 0.28 |
| | frame p50 | 23.96 | 23.93 | 0.07 |
| | the runtime's GPU | 21.68 | 21.64 | 0.11 |
| | draws | 519 | 519 | 0 |

- The GPU ran at 640 MHz in the hub and in ad_magna. In the fight its clock went between 456 and 640, and once its level rose from 2 to 3
  for a part of a launch: that launch is the 0.55 (the other two pairs: 0.15 and 0.01). `report --notes` shows the clocks of each launch.
- **Take GL again beside Vulkan** (`--apk gl=... --apk vk=...`), in the same visit: the same APK gave the hub 13.8 and 12.8 ms in two
  visits a day later, its twin beside it 0.1 off. The head is held, but the hands and the body stand a little otherwise from visit to visit.
- A launch in which the headset's own menu had the focus draws nothing (0.6 ms): quest_ab.py makes it again.
- ad_tears' memory (quest_ab.py --scenes tears, one launch, 2026-12-26): 3198 MB of the process, 1121 MB of it GL's. In vka2_fin_tears.
- Raw data: `qvr-kit/benchresults/vk_quest_ref`, `vk_quest_ref_fight` (a CSV of every frame, the logs, a picture of each scene).
  `vk_quest_gl`, `vk_quest_gl2` and the fight inside `vk_quest_ref` are worthless: the grunts stood behind the view.

## The author's Quest Pro, 2026-12-26

**No times: today's OpenGL game draws nothing on it.** It starts, takes its preset and holds 72 Hz, but both eyes are black. As soon as something of a level is drawn the driver reports trouble of the GPU (`Adreno-GSL: log_gpu_snapshot`) in the first frames, frames take up to seconds, and the GL context is lost
(`EGL_CONTEXT_LOST`), mostly within 2.5 s, in single launches after 22 and 65 s, in one not within 117 s (1 to 3 frames a second). Whether the GPU hangs or faults isn't known; frames of seconds speak for a draw that hardly ends.

A: the Quest 3's APK (md5 a5fc0e8449b435729580b2aee3e8ea21). Adreno 650, GL driver 0819.0 (274d25476a), Android 14, runtime 210, on USB, battery 84 to 72 %, 19-22 C.

| scene (scale) | figure | GL |
|---|---|---|
| hub (0.80), gib fight (0.55), ad_magna (0.55) | all | **none**: black eyes |
| ad_tears (0.55), loaded, **nothing of the level drawn** | memory of the process | 2981 and 2964 MB (two launches) |
| | GL's part of it | 1001 MB, both times |

- Not to be compared with the Quest 3's 3198 MB, which is drawn, at another preset and eye size.
- **Tried, all lost:** the hub, id's start map, e1m1; ad_magna and ad_tears, first drawn on a context that still lived. The world alone or the entities alone are enough; with both off the context lives (12 of 12 launches). No setting of a release build avoids it: foveation, the in-tile pass, dynamic lights, particles, texture arrays,
  lightmap or fullbright alone, `r_oit`, `vid_fsaa 4`, `vr_stereo_single`, `-glesdebug noclipcontrol`; nor `-glsafe`, which hides the message of the loss and shows the same lines of the driver. Which pass or shader it is, isn't known. The world's Vulkan shaders do draw there (PROBES_QUESTPRO.md, 5).
- A Quest 2 player's open report, "black screen with sound", is of the same chip. That it is the same fault is likely, not shown.
- `vr_eyecheck` doesn't help here: its simpler ways are tried on the same context, mostly a lost one (black too on one that still lived), and its question whether OpenGL answers gets a yes after the loss.
- **It runs as a Quest 2**: the runtime says "Oculus Quest2", eyes of 1440x1584, 72, 80 and 90 Hz, and the game takes `vr_standalone_preset 2` by itself. The game's manifest lacks `questpro` in `supportedDevices`. The probe's app names it there
  and was told "Meta Quest Pro", with the same 1440x1584: so that list is the likely reason, and the size won't change with it.
- **For the bar:** there is no OpenGL time to hold Vulkan against on this chip. It is judged there by its own target, 72 Hz.
- **Carefully:** a GL launch that drew a level probably hung the whole headset, until somebody restarts it by hand (PROBES_QUESTPRO.md, 8). Don't repeat them without need.

The memory again (`<nodraw>`: quest_preset_quest2_72.cfg with `r_drawworld 0` and `r_drawentities 0`):

    export ANDROID_SERIAL=<serial> QUEST_LOCK_FILE=<a lock file of its own>
    python Misc/quakevr/vulkan/quest_ab.py run --label <new> --serial <serial> --model "Quest Pro" --scenes tears --launches 1 --apk gl=<A> --preset <nodraw>

quest_ab.py refuses a launch whose GPU timer stops before its end (a lost context). The game's own "BLACK" is a note only: it says that of an empty view too.
Raw data: `qvr-kit/benchresults/vk_questpro_tears_nodraw`, `vk_questpro_check_nodraw` (the memory), `vk_questpro_tears`, `vk_questpro_gl` (refused); single launches with their logs in `F:/QVR-Work/questpro/gl/` and `glcheck/`.

## PC

Not taken: other work ran on this PC all day. For a night when nothing else runs (each run waits for a quiet CPU and claims the PC):

    bash C:/OHWorkspace/qvr-kit/build.sh vkref --lto
    python Misc/quakevr/vulkan/pc_ab.py run --label vk_pc_gl --tree gl=vkref --tree twin=vkref
    python Misc/quakevr/vulkan/pc_ab.py report --label vk_pc_gl
