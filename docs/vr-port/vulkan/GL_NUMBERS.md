# OpenGL's numbers, to hold Vulkan's against

The bar (DESIGN.md section 10): no scenario slower at p50 or p99 by more than 5% and 0.05 ms. Milliseconds, medians of the launches.
Two numbers compare only if they come from the same scene of the same tool: QUEST_OPTIMISATIONS.md's (hub 11.0, gib fight 14.2,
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

## The author's Quest Pro

Not taken: it wasn't on the cable. With it (its serial from `adb devices`) and the author's yes, before GL goes; the first line is ad_tears' memory:

    python Misc/quakevr/vulkan/quest_ab.py run --label vk_questpro_tears --serial <serial> --model "Quest Pro" --scenes tears --launches 1 --apk gl=<A> \
        --preset Misc/quakevr/bench/quest_preset_quest2_72.cfg
    python Misc/quakevr/vulkan/quest_ab.py run --label vk_questpro_gl --serial <serial> --model "Quest Pro" --apk gl=<A> --apk twin=<A> \
        --preset Misc/quakevr/bench/quest_preset_quest2_72.cfg

## PC

Not taken: other work ran on this PC all day. For a night when nothing else runs (each run waits for a quiet CPU and claims the PC):

    bash C:/OHWorkspace/qvr-kit/build.sh vkref --lto
    python Misc/quakevr/vulkan/pc_ab.py run --label vk_pc_gl --tree gl=vkref --tree twin=vkref
    python Misc/quakevr/vulkan/pc_ab.py report --label vk_pc_gl
