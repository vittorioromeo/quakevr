# Vulkan renderer P2 regression checks

The numbers refer to the [renderer audit](RENDERER_AUDIT_2026-12-29.md). Run the tests on a developer build so the scene probes are available. The integration entry point is [view_modes_test.py](../../../Misc/quakevr/vulkan/view_modes_test.py). It exercises a mixed mock headset and desktop session, three unequal flat tiles, and a scene with sequential eyes and a third-person spectator. Use both the desktop default and `--mobile`. Use `--dlss` on an RTX machine with the DLSS module.

| Finding | What to check |
| --- | --- |
| 1.6 | The DLSS run inspects allocated targets. DLAA starts without TAA history. Forced fallback allocates it on the first frame. Resuming DLSS lets idle trimming release it. |
| 1.7 | Mixed seats, split tiles and the spectator scene check for missing water, weather, decal, grass, motion and presentation pipelines. The Vulkan draws test exercises a long queue with both priorities. Use the timing probe below to distinguish missing pipelines from waits. |
| 1.8 | The DLSS check requires the NGX completion, Vulkan device and total quit markers. A watchdog exit with a successful rendering verdict fails this check. |
| 2.3 | `vr_allpasses` checks the blood shader's viewport constants against offset window, local and scaled rectangles. |
| 2.4 | The same test reads distinct red and green eye blends in reverse order through the post-process selector. |
| 2.5 | `vr_shadow_contracts` writes matching dynamic-light slots, keys and lifetimes in two seats, reads them in reverse order and checks slot reuse. |
| 2.6 | Compile-time checks exercise both opaque encodings, translucent alpha and the no-shadow flag on the predicate shared by normal and portal alias collectors. |
| 2.7 | Compile-time placement checks cover point-light blocks at multiple atlas and face sizes, a row wrap, and exhaustion. |
| 2.8 | A face visible only to a second camera must survive the union test. The integration scene requires the spectator pass alongside both eyes. |
| 2.9 | The Vulkan window test checks effective frame counts under capped swapchains. The hardware frame-generation test checks actual presents and the generated HUD and scene pixels. |
| 2.10 | The shader pack test inspects compiled SPIR-V for gradients before decal clipping and explicit mip selection for decal and visor sampling. |
| 3.1 | Compare the three active views' culled and lit index offsets across frames. The world buffers test also checks the actual ranges after growth and a map change. |
| 3.2 | Check the mask, near alias, world depth, world color, remaining alias sequence in the direct and chained tables. |
| 3.3 | Require rising shadow cache hits with stable uploaded bytes for a stationary light. Compare exact and conservative caster atlases by texel. |
| 3.4 | The Vulkan draws test reads back merged indices and indirect draws, including zero counts, kept indices and a group spanning multiple 64-item tiles. |
| 3.5 | `vr_allpasses` checks a lone translucent alias behind a frustum plane, an existing OIT producer, conservative portal handling and empty, lit, empty grid selection for one and two eyes. |
| 3.6 | The integration test reads back RGBA16F motion for SpaceWarp alone and RGBA32F with TAA. The SpaceWarp motion test covers the camera, wrist, screen and moving models. |

## Running the tests

From the repository root, use the local kit worktree name in place of `TREE`. The two Bash scripts use the kit launcher.

```text
python Misc/quakevr/vulkan/view_modes_test.py TREE
python Misc/quakevr/vulkan/view_modes_test.py TREE --mobile
python Misc/quakevr/vulkan/view_modes_test.py TREE --dlss
python Misc/quakevr/vulkan/selftest.py draws --on windows,mobile
python Misc/quakevr/vulkan/selftest.py window --on windows,mobile
python Misc/quakevr/vulkan/pack_check.py forms
bash Misc/quakevr/spacewarp_test.sh TREE
bash Misc/quakevr/dlssfg_test.sh TREE
```

## Mipmap precision

Run `python Misc/quakevr/vulkan/selftest.py copies --on windows,mobile --seed 12`.
The 45 × 27 sRGB array reduces to 22 × 13. At mip 1, layer 2, texel 119, the four
red input codes are 255, 8, 27 and 10. The full-precision interpolation gives
0.008719 in linear light. The CPU stored code 23 and the RTX 4090 stored 14,
a difference of 0.0353 in encoded space and 0.00418 in linear space.

The [Vulkan blit rules](https://docs.vulkan.org/spec/latest/chapters/copies.html#copies-blit)
allow implementation-dependent rounding. The reference filters in linear light.
Compare filtered RGB in that same space, accounting for the rounding intervals
of both stored bytes. Keep alpha linear. Unfiltered copies and untouched mip
layers must still match exactly. Seeds 2 and 7 exercise higher intensities where
the rounding intervals matter. Seeds 1 through 32 passed on both PC profiles
with synchronization validation enabled, 895,740 checks in total.

## Timing and shutdown

Use `vr_vk_pipeline_times` immediately before a seat joins and after its first frames. The counters and milliseconds are cumulative for the device. Subtract the first reading from the second. Use `-vkpipelinewaits` to print the key and elapsed time of each queued wait. Check a run without validation for timing, and a separate run with validation for correctness. Compare the same cache state and device profile. The mobile compatibility profile still uses the host GPU and driver.

On the test machine the managed sandbox blocked a local named-pipe wait inside NVIDIA telemetry during NGX shutdown. The same offline session completed normal NGX and Vulkan teardown on Windows outside the sandbox. The engine retains the existing shutdown watchdog. A blocked runtime can still trigger it. Check the three markers above even when the process returns success.

### Timing the first draw and seat join

The mixed test now samples `vr_vk_pipeline_times` on both sides of the join. It checks that no new
pipeline had to be compiled because it was missing from the list. It prints the additional wait for
entries already in the queue. Driver and machine load affect the latter.

On the RTX 4090, the Vulkan 1.1 mobile profile could still leave both desktop world variants
(`RGBA16F/D24S8/x4/v1`, with and without texture arrays) behind optional work. Two replays each
spent about 2.99 s waiting for them at join. Letting the drawing thread take queued work immediately
cut that to about 2.15 s when it recurred. A worker already compiling the requested pipeline remains
its sole owner.

The warm list now prioritizes those variants after the first eye draws, along with missing shadow
and postprocessing priorities. In eight mixed replays without an application pipeline cache on that
PC, waiting before the join totaled at most 0.060 ms per run. The join added at most 0.382 ms.
Two corresponding desktop runs recorded no waits. Driver caches may still be warm. These numbers
cover one PC with the mock headset and do not predict cold Quest driver times.

Turning on the campaign terrace in `vrstart` also exposed thirteen missing desktop pipelines across
the 1× native and DLAA paths at 3440×1440. Both replays logged zero misses with those entries added.

### First decals during multiplayer join

With two PC mock clients entering `dm4` on a dedicated local server, the first visible bullet
decals could block the client while it waited for `world_decal_retro`. The client could not
acknowledge earlier messages while it was drawing. In one capture the server queued the shotgun
update 126 ms after the join and the client received it at 1,722 ms.

To repeat, run `mp_botgrab` with `-vkpipelinewaits` on both clients. Split each log at the
`mp_event` join. The figures below are individual waits on the RTX 4090, with the application
pipeline cache loaded. They include work that the main thread took from the background queue.

| Warm order | Joins | Longest wait during load | Longest wait after joining | Missing entries |
| --- | ---: | ---: | ---: | ---: |
| Original | 6 | 1,008 ms | 1,788 ms | 3 |
| World and decals first, missing liquid variant added | 12 | 464 ms | 39.33 ms | 0 |
| Also prioritize particles, wounds, environment maps and lines | 12 | 430 ms | 1.33 ms | 0 |

All six runs of the last configuration passed both disarm checks for the human and the bot.
Startup time still varies with compiler and driver load.
