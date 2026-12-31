# Vulkan renderer review: where it can be faster and simpler

31 December 2026 · Quake VR UNLEASHED · branch `next` · source baseline `0b07866a3c`

[What I would do first](#what-i-would-do-first) · [Quest GPU](#1--quest-gpu-time) · [Quest CPU](#2--quest-cpu-time) · [Quest memory](#3--quest-memory-and-start) · [PC](#4--pc-frame-time) · [Hitches](#5--hitches-and-loading) · [Simpler shaders](#6--simplification-the-shader-pack) · [Simpler engine](#7--simplification-the-engine) · [Bugs](#8--bugs-found-on-the-way) · [Measuring](#9--measuring) · [Your call](#your-call) · [Turned down](#turned-down) · [Method](#how-this-was-done-and-what-it-doesnt-cover)

**The renderer is sound.** The failures of the audit of 29 December are mended, and I found no crash and no broken picture that a player would meet every day. No single change will make it much faster either. On the PC it draws ordinary play in 1–3 ms, and what is left are tenths. The headset has more to gain, mostly in places where nobody looked: some 300 MB of memory, single frames that stop, and tiles that hold no picture.

**About 13,000 lines can go**, nearly all of them tools and switches whose question has been answered.

**Nothing here was run or timed for this review.** I read the code, counted, and used the project's own logs. Each finding says where its figure comes from ([method](#how-this-was-done-and-what-it-doesnt-cover)).

## What I would do first

| | What | What it gives | Effort |
| ---: | --- | --- | --- |
| 1 | **Mend the headset's A/B script** ([9.1](#91-the-headsets-ab-script-mixes-cold-and-warm-starts)), then take new traces | Comparisons that can be trusted. Half of the old build's launches start cold, which adds up to 1 ms to a reported gain | small |
| 2 | **The headset's pipelines and memory blocks** ([3.1](#31-half-of-the-pipelines-made-at-the-start-can-never-be-used-at-the-headsets-settings), [3.2](#32-memory-blocks-of-64-mb-leave-holes-that-a-headset-cant-afford)) | About 300–380 MiB, and a shorter first start | small |
| 3 | **Single frames that stop** ([5.1](#51-every-map-stops-once-two-seconds-in-to-see-whether-the-eyes-are-black), [5.3](#53-the-armours-warm-up-at-the-start-never-runs), [5.2](#52-pipelines-that-a-player-can-reach-but-the-list-doesnt-have)) | 7–20 ms once in every map, 17–21 ms in `ad_tears`, a freeze of about 0.2 s after each update | small |
| 4 | **Four bugs** ([8.1](#81-a-teleporters-camera-decides-how-the-eyes-particles-are-drawn), [8.2](#82-a-model-that-stands-still-keeps-its-old-light-after-a-wall-is-blown-open), [8.3](#83-an-armoured-enemy-casts-three-to-five-blob-shadows-on-one-spot), [8.4](#84-the-visor-keeps-its-old-letters-after-the-font-is-changed)) | A steadier picture near teleporters, right light after a blast, right shadows, right letters | small |
| 5 | **Tiles without a picture** ([1.1](#11-below-full-scale-the-headset-draws-empty-tiles-and-loads-tiles-nobody-asked-for)), after one trace | About 0.4 of 5.6–6.2 ms whenever the scale has dropped to 0.55 | small |
| 6 | **One new shader pack** with everything that changes it: [1.2](#12-the-worlds-shader-works-out-a-shine-that-the-presets-have-switched-off), [1.3](#13-baked-marks-are-read-twice-for-every-pixel), [1.4](#14-the-index-merge-of-29-december-copies-with-8-lanes-where-it-had-64), [1.7](#17-two-forms-of-the-models-shader-carry-code-that-can-never-run-in-them), [1.9](#19-three-clean-ups-of-the-particles-shader-in-one-edit), [4.5](#45-the-suns-shafts-read-the-same-cells-over-and-over-and-dust-that-is-too-faint-to-show), the deletions of section 6 | 0.2–0.5 ms on the headset and about 30 MB of files, for one slow first start instead of several | medium |
| 7 | **The headset's main thread** ([2.1](#21-the-main-thread-waits-for-the-headsets-runtime-at-the-end-of-the-eyes), [2.3](#23-every-model-is-asked-for-bones-though-most-cant-have-any), [2.5](#25-armoured-enemies-behind-walls-are-posed-before-anyone-asks-whether-they-can-be-seen), [2.4](#24-the-light-under-every-torch-is-looked-up-and-thrown-away)) | 0.45–0.8 of 10.6 ms in `ad_magna` | medium |
| 8 | **Time both eyes in one pass on the PC** ([4.1](#41-draw-both-eyes-in-one-pass)) | 0.3–0.7 ms of CPU and 0.15–0.2 ms of GPU in fights, if the old logs hold | medium |
| 9 | **The hub's hidden triangles on the headset** ([1.10](#110-three-quarters-of-the-worlds-triangles-that-the-headset-sends-show-nothing)), after a short trial | 0.25–0.6 of 7.4–8.6 ms there, if the counts hold | medium |
| 10 | **The smaller PC items** ([4.6](#46-draw-the-models-between-the-worlds-depth-and-its-shading), [4.4](#44-views-through-teleporters-are-drawn-even-when-a-wall-hides-the-teleporter), [4.2](#42-the-grass-wakes-31-threads-for-a-job-that-needs-a-few), [4.7](#47-one-teleporter-anywhere-in-the-map-opens-the-translucency-pass-in-every-view)) | Hundredths of a millisecond in ordinary play, up to 0.4 in the frames they hit, 151 MB of targets | small each |
| 11 | **Loads and craters** ([5.5](#55-the-suns-light-volume-is-baked-again-for-a-map-that-was-just-there), [5.4](#54-craters-outgrow-their-buffer-and-one-frame-pays-for-it)) | 54–140 ms after every death, one stop of 7–12 ms in a map full of holes | medium |
| 12 | **A fresh compiler profile** ([2.2](#22-the-compilers-profile-is-one-day-older-than-the-vulkan-renderer)), when the changes above are in | 0.05–0.3 ms of the main thread for no code | ten minutes with a headset |
| 13 | **Deletions outside the pack** ([7.1](#71-delete-the-tools-that-moved-the-renderer-from-opengl), [7.3](#73-delete-the-models-set-up-on-the-job-threads), [7.4](#74-delete-the-answered-questions-in-r_perf_off), [7.6](#76-functions-fields-and-hooks-that-nothing-uses), [7.9](#79-one-page-table-for-the-baked-marks-instead-of-three)) | About 11,600 lines, and 69 MB in `ad_tears` | medium, any time |

One more is small but needs your eye in the headset: [1.11](#111-where-the-cpu-sets-the-pace-the-picture-is-blurrier-than-it-has-to-be) makes `ad_magna` sharper at 90 and 120 Hz and pays for it with up to 6 ms of latency.

Line numbers are those of the baseline. I compared every cited line with the working copy on the morning of 31 December, with the commits since then and the uncommitted carving work in it, and none had moved.

## 1 · Quest: GPU time

The sizes below come from headset traces that the project recorded on 26 and 27 December and never wrote down ([the table](#the-headset-trials-of-26-and-27-december)). They are for a Quest 3 with its GPU pinned at 492 MHz. At 690 MHz take about 0.7 of each. "Instructions" are static counts of the shader with its settings frozen in.

### 1.1 Below full scale the headset draws empty tiles and loads tiles nobody asked for

**about 0.4 of 5.6–6.2 ms at scale 0.55**, less higher up, nothing at 1.0 (from the traces' clocks) · small · medium risk · up to 3 % fewer pixels across

[vr_stereo.cpp:2174](../../../Quake/vr/vr_stereo.cpp#L2174) · [vk_pass.c:387](../../../Quake/vk/vk_pass.c#L387) · [vk_pass.c:863](../../../Quake/vk/vk_pass.c#L863) · [vk_pass.c:1194](../../../Quake/vk/vk_pass.c#L1194) · [r_passes.c:652](../../../Quake/r_passes.c#L652)

The headset's GPU draws an eye in tiles of 576 × 320. Two things stand out in the traces below full scale:

- **Tiles are filled from memory before they are drawn**, though the pass asks for a clear. The stage is in all 189 traces at scale 0.55 and in none of the 163 at 0.8: 0.18 ms. The likely reason is the width. At 0.55 the picture is 924 pixels wide, which is no multiple of 16 or 32, so the GPU has to preserve what lies beside the edge. The game rounds the *height* for a fault of the same kind (`f35ab0d872`), but not the width.
- **All 18 tiles are drawn, also where only 6 hold a picture**: 0.24 ms at 0.55, about 0.06 at 0.75–0.9. The framebuffer always covers the whole eye image. The runtime's density map used to skip the empty tiles; on 26 December the Quest 3 changed to the game's own shading-rate image, and with that they came back.

**Fix.** First the width: one line beside the height's that takes off `drawnWidth % 32` on a headset. Take 32 and not 16, because at scale 0.7 a step of 16 leaves a strip of 16 pixels in a third column of tiles. Then the framebuffer: for the eyes' pass alone, without a density map, make it as large as the area's far edge. Leave the size from which the rate texels are worked out ([vk_pass.c:620](../../../Quake/vk/vk_pass.c#L620)) as it is. Don't do it for every pass with a smaller area, since teleporter views and mark bakes change theirs all the time and would make a new framebuffer each time.

**Both reasons are inferred.** Scale and width always changed together in the traces. Three looks settle it before any code is written: one trace at 0.75 or 0.9; `vr_render_scale 0.552381` (928 wide) against `0.55` (924) with `vr_dynres 0`; and `tileSize` from `vkGetFramebufferTilePropertiesQCOM` for a full and a smaller framebuffer.

### 1.2 The world's shader works out a shine that the presets have switched off

**0.12–0.18 ms of 5.4 in the hub** · small change · low risk · same picture

[world.frag:687](../../../Quake/shaders/world/world.frag#L687) · [world.frag:690](../../../Quake/shaders/world/world.frag#L690) · [world.frag:972](../../../Quake/shaders/world/world.frag#L972) · [world.frag:631](../../../Quake/shaders/world/world.frag#L631)

Every headset preset keeps the moving lights in the lightmap and normal maps off. `luxdir` is then always zero and the lights' loop isn't compiled, so the roughness, the normal's spread and the specular map's read end in a product with zero. Adreno's compiler doesn't notice. With the two blocks compiled out by hand, the traces are 0.09–0.15 and 0.08–0.09 ms shorter; overlap taken into account that makes 0.12–0.18.

**Fix.** Put both blocks behind `#if` on the settings bits that exist (`QVR_NOLIGHTS` and `NO_NORMALMAPS`). Test the bits, not the platform, because the PC's wet look needs the values. No new bit and no new pipelines. Faces with marks go from 956 to 893 instructions, the others from 306 to 248.

Three riders for the same edit:

- The look of carved insides can leave the form for unmarked faces ([world.frag:484–488](../../../Quake/shaders/world/world.frag#L484-L488) together with [world.vert:209–210](../../../Quake/shaders/world/world.vert#L209-L210)): 306 → 226 with the change above, and 0.15–0.29 ms for both. Blood on held boxes and the grab's glow must stay where they are.
- `if (false)` around the lights' loop should be `#if` ([world.frag:797–798](../../../Quake/shaders/world/world.frag#L797-L798)). The frozen code is the same, but each pack loses 1.56 MB of SPIR-V.
- The moving lights' lightmap is read by every pixel even when no light is lit ([world.frag:795](../../../Quake/shaders/world/world.frag#L795)). A flag in the free `LightmapScale.z`, set at [gl_rmain.c:1143](../../../Quake/gl_rmain.c#L1143), avoids that without a settings bit. It helps only in frames without any moving light, and torches count as lights.

### 1.3 Baked marks are read twice for every pixel

**up to 0.3 of 5.85 ms** in a fight with marks all over the view, nearly nothing elsewhere · small · low risk · same picture

[permdecals.glsl:35](../../../Quake/shaders/world/permdecals.glsl#L35) · [permdecals.glsl:64](../../../Quake/shaders/world/permdecals.glsl#L64) · [permdecals.glsl:19](../../../Quake/shaders/world/permdecals.glsl#L19) · [vr_permdecals.cpp:2215](../../../Quake/vr/vr_permdecals.cpp#L2215)

Quake's own textures are drawn nearest by default. Each pixel then reads the marks' layer at its own place, throws that away and reads again at the texel's middle. Each read also divides twice by a number that is always a power of two. The whole layer cost 0.575 ms in the recorded fight, and about half of it can go.

**Fix.** Look up the page first, decide on the snap, then read once. With `NO_RETRO` the loop disappears. Send the slots a row as a shift. 956 → 881 instructions by itself; 818 together with [1.2](#12-the-worlds-shader-works-out-a-shine-that-the-presets-have-switched-off).

### 1.4 The index merge of 29 December copies with 8 lanes where it had 64

**not timed since the change** · small · low risk · same picture

[arrays_merge.comp:55](../../../Quake/shaders/world/arrays_merge.comp#L55) · [r_world_arrays.c:232](../../../Quake/vr/iw/r_world_arrays.c#L232) · [r_world_arrays.c:126](../../../Quake/vr/iw/r_world_arrays.c#L126) · [vk_selftest_draws.c:2607](../../../Quake/vk/vk_selftest_draws.c#L2607)

`45e982b86c` did the prefix sum once per tile, as the last audit asked, but it also gave each material a single workgroup and each texture in a tile only 8, 16 or 64 lanes. I rebuilt both forms on the CPU from the maps' files and counted the steps of the longest-running lane:

| Longest wave, steps (median · 90 % · worst view) | Before 29 December | Now | With parts of 4,096 indices |
| --- | ---: | ---: | ---: |
| hub, the start room | 184 · 327 · 395 | 1,765 · 6,715 · 7,556 | 67 · 67 · 68 |
| ad_magna | 28 · 88 · 198 | 408 · 1,267 · 2,720 | 68 · 72 · 77 |

What that means in milliseconds nobody knows, because no compute trace was taken after the change. If a step took 100 ns, it would be 0.2–0.3 ms in the hub's median view.

**Fix.** Give a material `ceil(capacity / 4096)` workgroups and a small table of (material, part). The first part writes the draw command. `capacity` is known on the CPU. Only widening the lanes isn't enough: in the hub that stays 2.4–6.4 times slower than the old form. The self-test makes its own items and has to follow.

### 1.5 The wrist gadget's screen is drawn again every frame

**about 0.2 ms of GPU, some 0.05 ms of CPU** in quiet play · small · low risk · same picture

[vr_gadget.cpp:1692–1697](../../../Quake/vr/vr_gadget.cpp#L1692-L1697) · [vr_gadget.cpp:1118](../../../Quake/vr/vr_gadget.cpp#L1118) · [vr_gadget_visor.inc:711](../../../Quake/vr/vr_gadget_visor.inc#L711) · [vr_gadget.cpp:880](../../../Quake/vr/vr_gadget.cpp#L880)

`renderScreen` clears and draws the whole panel at twice its size and makes eight mip levels, whether anything changed or not. The visor's panels already do better: they lay out dry, hash what they would draw, and skip the drawing when the hash is the same.

**Fix.** Do the same here, with four conditions. Put the font's generation into the hash ([8.4](#84-the-visor-keeps-its-old-letters-after-the-font-is-changed) is the same fault in the visor, so mend that first). Round the stealth gem's two readings to 10–16 steps, or it changes about 67 times a second after a shot. Never lay out the takes' page dry ([vr_takes.cpp:1750](../../../Quake/vr/vr_takes.cpp#L1750)), because its buttons act while they are drawn. Forget the hash when the game folder changes.

### 1.6 The empty 2D canvas is cleared, given mips and blended over both eyes

**about 0.1 ms on the Quest, 0.03 ms on an RTX 4090** · small · low risk · same picture

[vr_gfx_gl.cpp:1551](../../../Quake/vr/vr_gfx_gl.cpp#L1551) · [vr_panel.cpp:187](../../../Quake/vr/vr_panel.cpp#L187) · [vr_panel.cpp:968](../../../Quake/vr/vr_panel.cpp#L968) · [vr_stereo.cpp:1599](../../../Quake/vr/vr_stereo.cpp#L1599)

In most headset frames nothing is drawn into the canvas. Compare the draw counter at its end with the one at its beginning. If they agree and the eyes were drawn, skip the mips and mark the target empty, so that [vr_panel.cpp:187](../../../Quake/vr/vr_panel.cpp#L187) returns. Keep the clear, the smoothing of the HUD's angles ([vr_panel.cpp:406](../../../Quake/vr/vr_panel.cpp#L406)) and the case without eyes ([vr_panel.cpp:1130](../../../Quake/vr/vr_panel.cpp#L1130)).

Land it together with one more line: [vr_stereo.cpp:1599](../../../Quake/vr/vr_stereo.cpp#L1599) sizes the canvas by the scaled picture, so nearly every step of dynamic resolution makes a new image. Pass the full height instead. By itself that would make each empty canvas larger, hence the order.

### 1.7 Two forms of the models' shader carry code that can never run in them

**not measured, 0–0.3 ms in a fight with wounded monsters close by** · small · low risk · same picture

[functions.glsl:344](../../../Quake/shaders/alias/functions.glsl#L344) · [functions.glsl:378](../../../Quake/shaders/alias/functions.glsl#L378) · [vr_render.cpp:469](../../../Quake/vr/vr_render.cpp#L469) · [alias.frag:270–293](../../../Quake/shaders/alias/alias.frag#L270-L293)

- **The wounds' form reads the player's own fine wound mask.** Only players' bodies have one, and those can use the skin form. Guard both places with `NO_SKIN` and set need 1 when the mask's layer is negative. 1,692 → 1,120 instructions, 10 → 3 texture reads. This alone is worth landing.
- **The recolour and the talking mouth are in every form.** They'd need a settings bit (28 comes free with [6.2](#62-delete-the-light-trials-settings-and-the-form-switches-with-them)) and up to 121 more pipelines. The gain is probably below 0.1 ms, so time it first: one frozen hub frame and one frozen fight with three packs (today's, the first cut, both cuts).

### 1.8 Liquids and sky: one trial pack decides

**not measured; 0–0.6 ms when a liquid fills a fifth of the view** · small to try, medium to land · low risk · same picture

[programs.txt:166](../../../Quake/shaders/programs.txt#L166) · [liquid.glsl:73](../../../Quake/shaders/world/liquid.glsl#L73) · [liquid_swell.glsl:89](../../../Quake/shaders/world/liquid_swell.glsl#L89) · [flash.glsl:6](../../../Quake/shaders/sky/flash.glsl#L6)

The presets switch refraction, waves, foam, ripples and reflections off, but the liquids' programs still carry them behind tests:

| | Instructions | Texture reads | Vertex stage |
| --- | ---: | ---: | ---: |
| water | 1,471 → 566 | 10 → 1 | 203 → 27 |
| a lit liquid | 1,733 → 822 | 15 → 6 | 244 → 68 |
| sky layers, without the lightning | 222 → 118 | 2 → 2 | |

Counting can't tell what this saves. In the project's own probe (`shaderforms`) an untaken block cost anything from nothing to as much as the rest of the shader. So build one pack with these cuts and swap it in during one launch, as the trials of 26 December did.

If the liquids pay, they need one settings bit. Bit 8 is free, but C sets it for the models in the same word, so clear it at [r_world.c:1242](../../../Quake/r_world.c#L1242), and move the two faults that [pack_check.py:238–239](../../../Misc/quakevr/vulkan/pack_check.py#L238-L239) plants on it.

Fog can ride along in the same trial as one more variant. Compiled out it saved 0.11–0.13 ms, but a test for `Fog.w > 0` ([framedata.glsl:63](../../../Quake/shaders/common/framedata.glsl#L63)) keeps the varying and the registers, so expect half of that at best, in maps without fog. Drop it if it gives less than 0.05 ms.

### 1.9 Three clean-ups of the particles' shader in one edit

**not measured** (all particles together: 0–1.2 ms in fights) · small · low risk · same picture

[shade.frag:742](../../../Quake/shaders/gfx/shade.frag#L742) · [shade.frag:795](../../../Quake/shaders/gfx/shade.frag#L795) · [shade.frag:843](../../../Quake/shaders/gfx/shade.frag#L843) · [programs.txt:287](../../../Quake/shaders/programs.txt#L287) · [vr_gfx_gl.cpp:793](../../../Quake/vr/vr_gfx_gl.cpp#L793) · [vr_cvars.inc:2757](../../../Quake/vr/vr_cvars.inc#L2757)

- **A bare form for the headset**, without the teleporters' clip loop, the explicit gradients and the soft fade, which the presets never use. It takes the place of the unused value `reference`, so the numbers in the warm list stay. 6 varyings instead of 11.
- **The clip loop and the fade leave the programs that aren't particles.** Boards, panels and lines pay for them too. Without them each of their draws sends 328 bytes instead of 720, in about 154 headset pipelines.
- **`vr_particle_trim` goes**, with its menu row, 130–150 lines and 280 of the 1,088 bytes that a draw of particles sends. It is off, and it was only ever a trial.

Together 22 program variants become 14.

### 1.10 Three quarters of the world's triangles that the headset sends show nothing

**0.25–0.6 of 7.4–8.6 ms in the hub** if all three steps hold (worked out from counts), nothing in id's maps · medium · medium risk · same picture

[cull_mark.comp:92](../../../Quake/shaders/world/cull_mark.comp#L92) · [cull_mark.comp:133](../../../Quake/shaders/world/cull_mark.comp#L133) · [r_world_marksplit.c:32](../../../Quake/vr/iw/r_world_marksplit.c#L32) · [r_brush.c:1249](../../../Quake/r_brush.c#L1249) · [vr_occlusion.cpp:52](../../../Quake/vr/vr_occlusion.cpp#L52) · [vr_occlusion.cpp:609–610](../../../Quake/vr/vr_occlusion.cpp#L609-L610)

The cull on the GPU sends every face of a visible leaf that looks towards an eye and lies in its view. I drew the maps from their files at the headset's size, for both eyes, and counted what becomes of those triangles. A second count, written separately, agrees.

| Average of 2 to 8 views | Triangles sent | Leave a pixel | Hidden by walls, as far as a small depth picture made on the CPU can tell | The same, made from the eyes' own depth |
| --- | ---: | ---: | ---: | ---: |
| hub, the world | 45,077 | 25 % | 19 % | 55 % |
| hub, the pines | 26,386 | 43 % | 18 % | 40 % |
| ad_tears | 23,964 | 24 % | 35 % | 68 % |
| ad_magna | 9,081 | 18 % | 48 % | 77 % |
| ad_sepulcher | 4,720 | 29 % | 38 % | 66 % |
| e1m1 | 293 | 63 % | 19 % | 29 % |

Every one of them is still sorted into tiles. That takes about 0.6 ms for the hub's world alone. Three steps, each worth landing by itself:

1. **Test a face once, not once for every leaf it stands in.** Settle the visibility on the CPU, after the hub's broken marks are gone ([8.5](#85-the-hubs-map-lists-one-tiny-face-16640-times)). Half of the dependent reads go: 0.05–0.15 ms in the hub.
2. **Drop a face whose box holds no pixel centre of either eye:** 18.7 % of the hub's triangles, 0.07–0.2 ms there, next to nothing elsewhere (4.5 % in `ad_magna`, 0.6 % in `e1m1`). Only in the Quest's form of the shader, because on the PC the pines sway after the cull ([world.vert:148](../../../Quake/shaders/world/world.vert#L148)), and not for liquids, skies or boughs that move.
3. **Drop a face that walls hide:** another 0.23–0.3 ms at the hub's start and 0.12–0.17 at its bridge. The branch `agent/quest90b` did this on 20 December and gained 0.7–1.2 ms with OpenGL. It stayed out because 1.2 % of the views lost a face, and only with the runtime's foveation on ([ROUND28.md:17655–17667](../../../docs/vr-port/archive/ROUND28.md#L17655-L17667)). The Quest 3 hasn't used that since 26 December.

**Try step 3 before building it.** Freeze the hub's start, work out the hidden faces once and empty them (`numedges` 2 at [r_brush.c:1249](../../../Quake/r_brush.c#L1249)), so that the cull sends nothing for them. If that saves less than 0.15 ms, stop there.

If it pays, draw a second depth picture beside the one that hides models, in which a pixel counts only when a single wall covers all of it. The existing one can't be handed to the cull: it looks at the middles of its pixels only, and would have dropped one to seven visible faces in five of nine views. Nor can it be made strict itself, because then it would hide 42 % of `ad_magna`'s models instead of 77. Send the new one behind the PVS that the cull reads anyway, with 16 bits a pixel. It costs the job threads 1.2–1.4 ms an eye by the figures of 26 December, so draw it only where many of the world's triangles are in sight, and not in `ad_magna`, which waits for its CPU. The picture of the last column hides far more, but needs a depth pass of some 22,000 triangles first, and whether anything is left of its gain is open.

At 90 Hz the hub already holds its frame rate. At 120 Hz it drops to scale 0.80 for that ([SPEED.md:249](../../../docs/vr-port/vulkan/SPEED.md#L249)), so there the gain would come back as a sharper picture.

### 1.11 Where the CPU sets the pace, the picture is blurrier than it has to be

**no time saved: up to twice the pixels at the same frame rate, for up to 6 ms more latency** (from the project's recordings) · small · medium risk · `ad_magna` at 90 and 120 Hz

[vr_dynres.cpp:188–195](../../../Quake/vr/vr_dynres.cpp#L188-L195) · [vr_dynres.cpp:434](../../../Quake/vr/vr_dynres.cpp#L434) · [vr_profile.cpp:632–640](../../../Quake/vr/vr_profile.cpp#L632-L640) · [vr_frame_history.hpp:25](../../../Quake/vr/vr_frame_history.hpp#L25)

Dynamic resolution lowers the scale until the eyes fit 85 % of the display's period. Where the CPU needs longer than that, the lower scale buys no frame. With every monster awake at 90 Hz, `ad_magna` ran at scale 0.50 and 40 frames a second; a launch fixed at 0.75 ran at the same 40.

**Fix.** On the headset only, measure against the larger of the display's period and the lower quartile of the CPU's time over the last half second, capped at two periods. The CPU's time already leaves out every wait for the GPU, so the two can't push each other up.

**It isn't free, and it doesn't reach far.** The longer GPU time comes back as latency: the runtime's own prediction went from 57 to 63 ms with every monster awake at 90 Hz, and from 36 to 40 or 41 at the entrance at 120 Hz. When the CPU gets faster again, the scale is too high for a few frames until it drops. And of the recorded frames that would change, 98 % are `ad_magna`'s. At 72 Hz, which a new player gets, nothing would.

### 1.12 Smaller ones

- **Monsters near you before the world** (`vr_alias_near_first`, [vr_cvars.inc:866](../../../Quake/vr/vr_cvars.inc#L866)) was only ever timed with OpenGL, where the GPU's early rejection was dead. Time 160 against 0 in the frozen fight: 0–0.1 ms by count, and nothing to write. Its comment says that Standalone sets it, but no preset ever has.
- **Half precision for the tone curve, the fog and the recolouring** ([scene_tone.glsl:5](../../../Quake/shaders/common/scene_tone.glsl#L5), [alias.frag:412](../../../Quake/shaders/alias/alias.frag#L412), [alias.frag:66–105](../../../Quake/shaders/alias/alias.frag#L66-L105)). Of the plain models' 531 scalar operations 22 run in 16 bits today, with these three places it would be 200, and 322 could. In OpenGL the marks that exist today gave 0.2 ms in a fight, once 0.57, and nothing in the hub ([QUEST_OPTIMISATIONS.md:2466–2488](../../../docs/vr-port/QUEST_OPTIMISATIONS.md#L2466-L2488)). Mark everything that can be marked in one trial pack and time that once. If it shows nothing, the question is closed.
- **Sprites run the full retro code**, because their draw gets no settings word ([r_sprite.c:175](../../../Quake/r_sprite.c#L175)): 651 → 163 instructions, 15 → 3 reads. Shows only with a sprite close to the eyes. Change the 17 warm lines with it.
- **Moss carries its fire** while nothing burns ([moss.frag:35](../../../Quake/shaders/ambient/moss.frag#L35)): a few hundredths of a millisecond, up to 15 more pipelines.
- **One tube shader for all patterns** ([shade.frag:810](../../../Quake/shaders/gfx/shade.frag#L810)): a wooden ladder held close pays for the metal pole's code. Worth it only if a measurement shows it.
- **An open menu below scale 1 leaves the direct tile path** ([vr_stereo.cpp:2228](../../../Quake/vr/vr_stereo.cpp#L2228)): about 1.3 ms by the OpenGL numbers, and 38 MB of targets made in the frame that opens the menu. Measure it with Vulkan first. Near scale 1 the menu could stay in the direct pass and be a little softer, which is your call.

## 2 · Quest: CPU time

On a Quest 3 the main thread sets the frame rate only on big maps. In live play at 90 Hz `e1m1` takes 3.2 ms of it, `ad_sepulcher` 7.4 and `ad_magna` 10.6, with 14.7 at the 99th percentile. That is 84.9 frames a second and 111 skipped intervals ([SPEED.md:73–80](../../../docs/vr-port/vulkan/SPEED.md#L73-L80)). So what counts here is what a change saves in `ad_magna`. In the hub and in an ordinary fight it only saves heat.

The sizes come from the project's zone tables of 27 December, most of them from test builds without ThinLTO and without the compiler's profile. Take a quarter off for the shipped app in id's maps, a fifth in `ad_magna`. Later commits changed what the tables show, blob shadows most of all. **Take a new table before working on any single zone**, one frozen and one with `--live`, and correct [HANDOFF.md:96](../../../docs/vr-port/vulkan/HANDOFF.md#L96), which still lists the old numbers as work to do.

### 2.1 The main thread waits for the headset's runtime at the end of the eyes

**0.25–0.4 ms of the main thread in `ad_magna`**, worked out from the zones · medium change · medium risk · Quest only

[vr_stereo.cpp:1635](../../../Quake/vr/vr_stereo.cpp#L1635) · [vr_stereo.cpp:2276](../../../Quake/vr/vr_stereo.cpp#L2276) · [vk_device.c:1467](../../../Quake/vk/vk_device.c#L1467) · [vk_thread.c:89](../../../Quake/vk/vk_thread.c#L89) · [vr_backend_openxr_frame.cpp:592](../../../Quake/vr/vr_backend_openxr_frame.cpp#L592)

When the eyes are recorded, the main thread calls `xrReleaseSwapchainImage` and `xrEndFrame`. Both need the Vulkan queue, so the first one waits until the recording thread has worked off everything it was given: 0.17–0.27 ms in the 19 saved launches I found with the thread on. Then the main thread sits in the runtime itself. Together that is 0.38–0.46 ms in `ad_magna`. What it does next, the 2D panel, the swap, particles, sound, depends on neither call.

**Fix.** Let the recording thread make both calls and collect the result at the start of the next frame. The window's present already works this way ([vk_thread.c:806](../../../Quake/vk/vk_thread.c#L806)). Do it on the headset only: on a PC the mirror's present would queue up behind the runtime's `xrEndFrame`, and nobody has measured that call with Vulkan there.

- One `collect()`, called first in `beginFrame`, `acquireImage`, `endFrame` and `stop()`. The start of the next frame alone isn't enough: a frame without eyes takes the panel's image in the same frame ([vr_panel.cpp:517](../../../Quake/vr/vr_panel.cpp#L517)), and a restart calls `stop()` before `beginFrame` ([vr_backend_openxr.cpp:384](../../../Quake/vr/vr_backend_openxr.cpp#L384)).
- The layer structures are locals of `endFrame` and must be copied.
- Everything that uses the result or the time of the call moves to the collection: the lost session, the stall watch, the frame trace.
- `-vknothread` keeps today's path.

Afterwards, each by itself: publish every 16 KB instead of 4 on a headset ([vk_thread.c:28](../../../Quake/vk/vk_thread.c#L28)), an estimated 0.03–0.06 ms of wake-ups; then write descriptor sets on the recording thread ([vk_descriptor.c:397](../../../Quake/vk/vk_descriptor.c#L397)), another 0.03–0.08 ms if a frame turns out to make 60 new sets or more. If the main change fails on a headset, a longer spin at the wait is what remains, and it is worth only about 0.05 ms, because most of the wait is the driver's own work.

### 2.2 The compiler's profile is one day older than the Vulkan renderer

**perhaps 0.05–0.3 ms of the main thread; about ten minutes with a headset** · no code · no risk · same behaviour

[android.cmake:44–54](../../../Android/android.cmake#L44-L54) · [make_profile.py:23](../../../Android/make_profile.py#L23) · [ANDROID_RELEASE.md:52](../../../docs/vr-port/ANDROID_RELEASE.md#L52) · [ROUND29.md:1431](../../../docs/vr-port/archive/ROUND29.md#L1431)

The Quest's release is compiled with a count of what ran on a headset, `Android/quakevr.profdata`. When it was made on 25 December it took 6–10 % off the main thread in id's maps and 15–28 % in AD's. OpenGL left the game the day after. **Not one of the Vulkan core's 700-odd functions is in it**, and in the build log of beta 16 the compiler drops the counts of 504 changed functions, among them `R_DrawAliasModel_Real`, `R_SetupView` and the arm solve. Those are compiled as if there were no profile. Most of the rest still holds (nine tenths of the renderer's counts), so don't expect the first gain again.

**Do** what [ANDROID_RELEASE.md](../../../docs/vr-port/ANDROID_RELEASE.md) describes, once the per-frame changes of this report are in and before the next release. Then compare a release with the old file and one with the new.

### 2.3 Every model is asked for bones, though most can't have any

**0.1–0.2 ms in `ad_magna`, 0.05–0.1 in a fight, on the test build** · a few lines · low risk · same picture

[r_alias.c:1367](../../../Quake/r_alias.c#L1367) · [r_alias.c:850](../../../Quake/r_alias.c#L850) · [r_alias_posedbox.c:253](../../../Quake/vr/iw/r_alias_posedbox.c#L253) · [vr_ao.cpp:2076](../../../Quake/vr/vr_ao.cpp#L2076) · [vr_avatar.cpp:4653](../../../Quake/vr/vr_avatar.cpp#L4653)

For every model in sight the renderer walks a chain of a dozen providers (bodies, hands, plates, ragdolls and so on) to ask whether one of them poses its bones. It asks twice for each, and 90 % of the answers are no. A mesh that isn't of the skinned kind could never use a yes: the drawing binds bones only for those. So test `paliashdr->poseverttype == PV_IQM` first, which is already at hand. The second question serves ambient occlusion, which the headset's presets leave off: return early while both strengths are 0.

The PC gains about 0.02 ms on top from [vr_lighting.cpp:1299](../../../Quake/vr/vr_lighting.cpp#L1299), which asks once more for every pair of map light and caster. Do it in the same change.

### 2.4 The light under every torch is looked up and thrown away

**0.1–0.15 ms in the hub** (estimated from the PC's 0.04–0.055) · small · low risk · same picture

[r_alias.c:411](../../../Quake/r_alias.c#L411) · [r_alias.c:479](../../../Quake/r_alias.c#L479) · [vr_walltorch.cpp:429](../../../Quake/vr/vr_walltorch.cpp#L429) · [gl_rlight.c:565](../../../Quake/gl_rlight.c#L565)

Flames are drawn at full brightness. The renderer still walks the map for the light of the floor below each one, and then overwrites the result with 256. Wall torches are new entities in every frame, so nothing is kept from the last frame and the walk is made every time: 36 nodes and 6 surfaces for each of the hub's. Ask the condition first, in one helper that both places call.

### 2.5 Armoured enemies behind walls are posed before anyone asks whether they can be seen

**0.1–0.2 ms in `ad_magna`**, only on maps with many armoured enemies · medium change · medium risk · same picture

[r_alias.c:1161](../../../Quake/r_alias.c#L1161) · [r_alias_hooks.c:87](../../../Quake/vr/iw/r_alias_hooks.c#L87) · [r_alias.c:1381](../../../Quake/r_alias.c#L1381) · [vr_agarmor.cpp:1103](../../../Quake/vr/vr_agarmor.cpp#L1103) · [vr_rig2.cpp:1062](../../../Quake/vr/vr_rig2.cpp#L1062)

The early test against the walls passes every skinned model on, because its box comes from its bones. So bodies, plates and leather are posed and moved first and asked for afterwards; 20 of 32 were hidden in the recorded scene. The drawn copies already carry a safe box of 64 units each way. Test the wearer once by that box, let its plates and leather take the answer through `agarmor::sourceOf`, and keep the exact box for what is left. Ragdolls, struck bodies and views through teleporters must keep today's path.

### 2.6 Every sword on the map is measured for a reversed grip

**about 0.1 ms in `ad_magna`** by counting, nothing in the hub or the fight · small · low risk · same behaviour

[vr_view_hands.cpp:3318](../../../Quake/vr/vr_view_hands.cpp#L3318) · [vr_view_hands.cpp:3252](../../../Quake/vr/vr_view_hands.cpp#L3252) · [vr_grasp.cpp:1989](../../../Quake/vr/vr_grasp.cpp#L1989) · [vr_reverse_geometry.cpp:278](../../../Quake/vr/vr_reverse_geometry.cpp#L278)

The zone `view ground spots` looks for a weapon to pick up near an empty hand and costs 0.16–0.17 ms in `ad_magna`. Two things in it are done for nothing:

- For every visible sword and dagger it works out where a hand holding it the other way round would be, and only then asks whether the weapon is within 64 units. Most of them are in the hands of monsters across the hall. The turn never changes the length of that shift, so keep the length and test the distance first.
- A closed fist is 93 spheres. Each one asks for its distance to the weapon separately, and each time the same matrix is inverted twice. Make one `DistanceQuery` for all of them, as [vr_view_hands.cpp:424](../../../Quake/vr/vr_view_hands.cpp#L424) does. The same line helps the 11 points at [vr_view_hands.cpp:1439](../../../Quake/vr/vr_view_hands.cpp#L1439).

### 2.7 Smaller ones

- **Blob shadows** ask for the light's direction before they test the picture's border ([vr_shadows.cpp:248](../../../Quake/vr/vr_shadows.cpp#L248), [vr_shadows.cpp:263](../../../Quake/vr/vr_shadows.cpp#L263)): 0.05–0.15 ms of a zone of 0.4 in `ad_magna`. Turn the two round, with a box that is safe for any direction. Leave the rule at [vr_modellight.cpp:349](../../../Quake/vr/vr_modellight.cpp#L349) alone except for the easing, or every model that comes into view is traced again. If 0.2 ms are still left afterwards, test the shadow's own box against the walls.
- **Look-ups that only the player's own things can answer** run for every model ([vr_view.cpp:6346](../../../Quake/vr/vr_view.cpp#L6346), [vr_view.cpp:6442](../../../Quake/vr/vr_view.cpp#L6442), [vr_wounds.cpp:4893](../../../Quake/vr/vr_wounds.cpp#L4893)). One test of the address at the top of each, as two of their neighbours already have: 0.03–0.1 ms in `ad_magna`.
- **Moss** asks about every visible model: 0.03–0.08 ms in `ad_magna` ([vr_growthbodies.cpp:98](../../../Quake/vr/vr_growthbodies.cpp#L98), [vr_hotmodels.cpp:40](../../../Quake/vr/vr_hotmodels.cpp#L40)). Keep the hot kind with the model's metadata instead of comparing names. Skip bodies that are farther from the eye than the draw distance plus their radius and a strand's length, because the shader drops those strands anyway ([moss.vert:35](../../../Quake/shaders/ambient/moss.vert#L35)).
- **A new light direction** takes a square root for each of the map's lights, 988 on average, to find the three in reach ([vr_modellight.cpp:172](../../../Quake/vr/vr_modellight.cpp#L172)). Compare squared distances first: 0.01–0.05 ms in AD's fights.
- **Both hands' guns** trace 25 lines each against the walls in every frame ([vr_handpose.cpp:292](../../../Quake/vr/vr_handpose.cpp#L292)). That is probably 0.01–0.04 ms. Put a zone round it first and leave it under 0.04.
- **Carved signs** are laid out and uploaded again for every view ([vr_carvedtext.cpp:452](../../../Quake/vr/vr_carvedtext.cpp#L452)): up to 0.1 ms, but only in the hub, which has 8 ms to spare. Leave it.

## 3 · Quest: memory and start

The Vulkan build takes 305–505 MB more than the OpenGL build took in the same scenes, by the project's own logs. Most of that is native heap, and most of the native heap is pipelines at about 0.25 MB each. The first two findings here are therefore worth more together than all the rest of the headset's memory work: they would close most of the gap, perhaps all of it.

None of this was measured on a headset. The pipelines are counted with a model of the loader that gives exactly the numbers the game logs (1,154 on a Quest 3, 1,230 on the PC). The blocks are simulated with the shipped allocator's rules, which reproduces a logged memory list to the byte.

### 3.1 Half of the pipelines made at the start can never be used at the headset's settings

**about 160–235 MiB, and a shorter first start** · small · low risk · same picture

[vr_shaderload.cpp:470–486](../../../Quake/vr/vr_shaderload.cpp#L470-L486) · [vr_shaderload.cpp:498](../../../Quake/vr/vr_shaderload.cpp#L498) · [vk_pipeline.c:1141](../../../Quake/vk/vk_pipeline.c#L1141) · [vk_pipeline.c:1284](../../../Quake/vk/vk_pipeline.c#L1284) · [vr_stereo.cpp:1543](../../../Quake/vr/vr_stereo.cpp#L1543) · [vr_glsafe.cpp:481](../../../Quake/vr/vr_glsafe.cpp#L481)

A Quest 3 makes 1,290 pipelines in the background, a Quest 2 or Pro 1,217. Of those, 653 need something that no headset preset gives:

| Lines of the warm list for | Pipelines |
| --- | ---: |
| retro looks and other settings that all four presets switch off | 208 |
| the sun volume and the light shafts, which a headset never draws | 282 |
| eye passes without foveation | 235 |
| all of them, each counted once | 653 |

That leaves 637 on a Quest 3 and 564 on the others. A first start after an update also has 63 of its 198 whole compiles fewer, and 57 % less SPIR-V to chew through.

**Fix.** Move those lines to a fifth group, `mobile`, in [pipelines.txt](../../../Quake/shaders/pipelines.txt). Four small places read it: the loader for `-vkmobile`, for `-vkfullwarm` and when it is asked for; one `if` behind [vr_stereo.cpp:1543](../../../Quake/vr/vr_stereo.cpp#L1543), where the frame knows what it lacks; the half-motion reader; and the group's name with a rule in `pipelines.py`, so that such a line can't get back into `quest`. The black-eyes ladder needs 36 of them, so its third step has to ask for the group too.

Take care with two things. Seven `wounds:` lines (2353–2369) look like plain eye passes but are used. And five foveated forms are missing today and should be added: those of lines 1338, 1339, 1417, 1467 and 1489.

**Something else to look at while you're there:** the first session after an update holds about 55 MiB more than later ones, long after the compiling is over (median of 60 pairs of the project's own launches). The game holds the same things in both, so it is probably the driver's cache object. Making that object anew from the file's data, once the last save is written, would show it ([vk_pipeline.c:547](../../../Quake/vk/vk_pipeline.c#L547)).

### 3.2 Memory blocks of 64 MB leave holes that a headset can't afford

**about 145 MiB in play, 96 after a trim** (simulated) · one constant · low risk · same picture

[vk_memory.c:9](../../../Quake/vk/vk_memory.c#L9) · [vk_memory.c:185](../../../Quake/vk/vk_memory.c#L185) · [vk_memory.c:289](../../../Quake/vk/vk_memory.c#L289) · [vk_buffer.c:10](../../../Quake/vk/vk_buffer.c#L10)

Every kind of memory grows in blocks of 64 MB. A headset log shows 794 MB in use inside 960 MB of blocks. With 16 MB blocks the hub's list needs 804 MiB instead of 948. The driver allows 4,096 allocations and the game would make 35 to 60. Keep 64 MB on the PC, where this gives 16 MiB.

The per-frame ring has the same trouble on a smaller scale: chunks of 2 MB instead of 8 save another 32 MiB, once a count of a frame's uploads has shown that they suffice.

### 3.3 Smaller pieces, in this order

| What | Saves | Where |
| --- | ---: | --- |
| **The baked marks' texture** is 4096 × 4096 from every map's load. The most slots any of 48 headset logs used is 2,450 of 16,384. Cap it at 2048 on the headset, in the code, because a preset's value wouldn't reach saved settings. It can still grow by a layer. A full deathmatch would make it grow, and what one growth costs there is in no log. If the GPU bakes the marks in tiles, the smaller texture also saves about 1 ms in each frame that bakes; a trace of a live fight would show it. | 64 MiB | [vr_permdecals.cpp:370](../../../Quake/vr/vr_permdecals.cpp#L370) |
| **The 2D panel's images** stay at 4128 × 2208 after a short load. Draw the canvas at half size while there are no eyes (it still has 1.4 times the display's pixels), and give the images back about a second after the world is up. | 52 MiB, twice that for the whole device | [vr_backend_openxr_panel.cpp:69](../../../Quake/vr/vr_backend_openxr_panel.cpp#L69) [vr_panel.cpp:488](../../../Quake/vr/vr_panel.cpp#L488) |
| **The models' mesh pool** takes 64 MB at once and fills 18–32 on ordinary maps. Start with 32, then add 16 at a time. | 32 MiB | [gl_mesh_pools.c:17](../../../Quake/vr/iw/gl_mesh_pools.c#L17) |
| **The wound masks** are square arrays of which a 256-wide strip is used. | 15 MiB | [vr_wounds.cpp:578](../../../Quake/vr/vr_wounds.cpp#L578) [vr_wounds.cpp:616](../../../Quake/vr/vr_wounds.cpp#L616) |
| **Targets that no trim knows**: after the first menu the resample target stays for good. [7.8](#78-free-what-nobody-used-once-instead-of-eight-times) gives them all one rule. | 13–19 MB | [gl_rmain.c:209](../../../Quake/gl_rmain.c#L209) [vr_stereo.cpp:1246](../../../Quake/vr/vr_stereo.cpp#L1246) |
| **The hands' skin masks and gloves** are loaded at every map, though the default hands use none of them. Return early when the three settings are 0 **and** nobody else plays along, because other players' hands may need them. Saves 14 ms of a Quest's first load too, and 5 of later ones. | 9 MiB | [vr_render.cpp:1582](../../../Quake/vr/vr_render.cpp#L1582) [vr_view.cpp:5797](../../../Quake/vr/vr_view.cpp#L5797) |

The first two leave the process as they are. The wound masks need [3.2](#32-memory-blocks-of-64-mb-leave-holes-that-a-headset-cant-afford), or the hole just stays inside a 64 MB block. In sum, simulated on the hub's list: 948 → 660 MiB with the blocks, the ring, the marks, the pool and the masks.

Two larger ones take real work:

- **The world's textures are kept twice**, as images of their own and as layers of the texture arrays ([vr_worldarrays.cpp:327](../../../Quake/vr/vr_worldarrays.cpp#L327)): 9 MB in `e1m1` and up to 91 MB in `ad_tears`, where a headset is closest to being closed by the system.
- **Every text board in a map keeps a picture of its own**, near or not ([vr_text3d.cpp:1391](../../../Quake/vr/vr_text3d.cpp#L1391), [vr_text3d.cpp:1833](../../../Quake/vr/vr_text3d.cpp#L1833)): 199 MB in `vrtutorial`, 106 in `vrteleporters`, 97 in `vrspillway`, computed from the maps and never read off a device. All are drawn in one frame, which was a stop of about 30 ms in the hub of its time ([ROUND24.md:7368](../../../docs/vr-port/archive/ROUND24.md#L7368)). Pictures for the boards within 1,000 units only would take 46 MiB in the median and 75 at most. Read the real figure with `vr_vk_memory list` first.

## 4 · PC: frame time

Sizes are for an RTX 4090 at 2048 × 2048 an eye with 4× MSAA, unless a line says otherwise. A slower card or a headset's real resolution makes the GPU parts several times larger. The project's benchmarks run with 4× MSAA and the headset's default foveation, so with `vid_fsaa 0` expect somewhat different shares.

### 4.1 Draw both eyes in one pass

**0.3–0.7 ms of CPU and 0.15–0.2 ms of GPU in fights** (from uncontrolled logs) · medium · medium risk · no intended change of the picture

[vr_cvars.inc:884](../../../Quake/vr/vr_cvars.inc#L884) · [vr_stereo.cpp:1420–1421](../../../Quake/vr/vr_stereo.cpp#L1420-L1421) · [vr_stereo.cpp:1244](../../../Quake/vr/vr_stereo.cpp#L1244) · [vr_stereo.cpp:262](../../../Quake/vr/vr_stereo.cpp#L262) · [r_passes.c:867](../../../Quake/r_passes.c#L867) · [eyes.py:54](../../../Misc/quakevr/vulkan/eyes.py#L54)

`vr_multiview 1` works on the PC and passed the picture tests, but it was never timed in a controlled run with the Vulkan renderer. The logs of 27 December hold enough by accident to say that it's worth one:

| Average ms, two passes → one | CPU | GPU |
| --- | ---: | ---: |
| 48 combatants, the same build | 4.54–4.60 → 4.08–4.31 | 3.07–3.09 → 2.89–2.95 |
| combined stress, neighbouring builds | 9.37–9.53 → 8.71–8.83 | 4.51–4.53 → 4.29–4.31 |
| `e1m1`, nothing happening | even | 0.92 → 0.99–1.01 |

This is the largest open item on the PC. In this order:

1. Drop the condition that sends a frame with FSR or NIS back to two passes. With the shipped settings (dynamic resolution and FSR on) it takes exactly the heaviest frames off the fast path, and each crossing of scale 1 makes all eye targets again. The passes behind it already write both layers. `eyes.py` expects two views there today.
2. Record the missing pipelines: 13 rows at 4× and 5 at one sample. One of them cost 36.5 ms in the logs.
3. Time it with `vr_dynres 0`, then with the shipped settings across scale 1.
4. If fights gain as the logs say, make it the default where the memory allows it. A second layer of everything costs 306–357 MB at this size and about 550–640 MB at 2688 × 2784, but only 15–18 bytes a pixel without MSAA.

Both paths have to stay: temporal AA, DLSS, SpaceWarp and eyes in different liquids need two passes.

### 4.2 The grass wakes 31 threads for a job that needs a few

**0.04–0.08 ms of the main thread in Arcane Dimensions' fights** (estimate for a PC with 32 threads) · small · low risk · same picture

[vr_grassbend.cpp:934](../../../Quake/vr/vr_grassbend.cpp#L934) · [vr_grassbend.cpp:123](../../../Quake/vr/vr_grassbend.cpp#L123) · [ParallelFor.cpp:398](../../../Quake/vr/external/zancle/src/Zancle/Concurrency/ParallelFor.cpp#L398) · [vr_grass.cpp:3258](../../../Quake/vr/vr_grass.cpp#L3258)

Where feet and bodies press the grass, the bends are drawn into a map, split over up to 128 bands on the job threads. Every split posts a helper for every band, up to all 31 at once. In six of the project's call trees of 30 December, waking them took 0.07–0.16 of the 0.10–0.16 ms that the whole step costs the main thread. Its own share of the drawing was under 0.01.

**Fix.** Deal the sorted bands to as many jobs as the work pays for: about one helper for every 4,096 texels, at most 7, each taking the next band from a counter. Then look for the size below which one thread wins. The texels stay the same, because each band still runs whole on one thread. `vr_grass_bend_verify` must pass.

### 4.3 Shadow casters go through the whole model path again for every light

**0.15–0.35 ms of 8 in the combined stress scene**, 0.03 or less on real maps · small first step · low risk · same picture

[r_alias.c:1507](../../../Quake/r_alias.c#L1507) · [r_alias_meshpool.c:256](../../../Quake/vr/iw/r_alias_meshpool.c#L256) · [r_alias.c:873](../../../Quake/r_alias.c#L873) · [r_alias_sortdepth.c:120](../../../Quake/vr/iw/r_alias_sortdepth.c#L120) · [vr_aliasprep.cpp:300](../../../Quake/vr/vr_aliasprep.cpp#L300)

With nine lights over a pile of props, each light sends every caster through `R_DrawAliasModel_Real`, although its shape was already worked out for the first one. A repeat costs 0.12–0.15 µs, there are 3,300–4,300 of them, and each copies 672 bytes that the grouped shadow draw then ignores.

**Fix.** The part that is certain takes about 15 lines: skip the copy when the caster has a row already, fill it in only when the group refuses the batch, and submit the group once at the light's end instead of before each ordinary draw. A path of its own for repeated casters is only worth writing if `vr_profile_detail 4` on `combined` still shows 0.15 ms or more after that.

### 4.4 Views through teleporters are drawn even when a wall hides the teleporter

**about 0.4 ms of CPU and 0.2 ms of GPU in the frames it hits** · small · low risk · same picture

[vr_portals_view.cpp:310](../../../Quake/vr/vr_portals_view.cpp#L310) · [vr_portals_view.cpp:453](../../../Quake/vr/vr_portals_view.cpp#L453) · [vr_occlusion.cpp:961](../../../Quake/vr/vr_occlusion.cpp#L961) · [gl_rmain.c:1910](../../../Quake/gl_rmain.c#L1910)

`rejected()` tests the plane, the PVS, the distance and the picture's border, but never whether something stands in between. From random standing places in the 35 id maps with teleporters, 39–44 % of the gate views asked for were wholly behind walls (two separate counts), and the depth buffers that hide models would have found nearly all of them. Such frames are 3 % of all, 11 % in `start`.

**Fix.** Ask `VR_Occluded` for the gate's box, for the eyes' own views, right after the box test. About 15 lines. In VR the buffers are begun early enough; in flat play the question may have to wait for them, so time that as well. A hidden gate also stops taking one of the four places, and rounds without gate views get back the culling of shadow faces that is off with one (0.03–0.06 ms, [vr_lighting.cpp:2756](../../../Quake/vr/vr_lighting.cpp#L2756)).

### 4.5 The sun's shafts read the same cells over and over, and dust that is too faint to show

**about 0.2 of 0.34 ms under an open sky**, 0.06 on average in id's maps (counted reads times a fitted price) · a few lines · low risk · differences of about one step of 255

[sunvol.frag:114](../../../Quake/shaders/ambient/sunvol.frag#L114) · [sunvol.frag:134](../../../Quake/shaders/ambient/sunvol.frag#L134) · [vr_amb_sunvol.cpp:762](../../../Quake/vr/vr_amb_sunvol.cpp#L762) · [vr_amb_sunvol.cpp:518](../../../Quake/vr/vr_amb_sunvol.cpp#L518)

Every half-size pixel crosses the lit box in 32 steps, whether that is 1,500 units or 90, so a short stretch is read again and again inside one cell of the light. And wherever there is any light at all, each step also reads the drifting dust twice. In the haze of an open sky the light is so weak that the dust can't move the picture by a whole step.

**Fix.** Two changes that can land apart:

- **Never step finer than 12 units.** By itself at most half a step of 255 on any pixel. Keep the 12 a constant: if it follows the size of the light's cells, the dust's finer grain is missed and errors grow to 2.7 steps.
- **Read the dust only where the light is strong enough for it to show**, and use the dust's mean elsewhere, so that no edge appears. The limit can travel in the free `March.w`. It has to follow the strength of the shafts.

Counted over real views, the two together leave this much to read:

| | Reads a pixel today | Fewer with both | Largest difference, steps of 255 |
| --- | ---: | ---: | ---: |
| id's 33 maps with a sky | 25 | 65 % | 0.6 |
| Firing range | 89 | 70 % | 1.1 |
| Hub | 95 | 74 % | 0.6 |
| Five large maps of Arcane Dimensions | 33–53 | 52–65 % | 0.7 |

What goes is a faint grain in the haze under an open sky.

**Then, if you want more:** 69 % of the views in id's sky maps see no sunlight at all, and still pay for the march, the half-size distances and a full-screen blend ([vr_amb_sunvol.cpp:739](../../../Quake/vr/vr_amb_sunvol.cpp#L739), [vr_amb_sunvol.cpp:811](../../../Quake/vr/vr_amb_sunvol.cpp#L811)). A list of the leaves that hold light, tested against the view's visible set, would skip all of it in 58 % of the views: about 0.09 ms each once the first change is in. That is about 100 lines with a check mode, because a missed leaf would make a shaft vanish. These are the card's cheapest frames, though.

**In passing:** that blend lacks the `QVK_NOT_PER_SAMPLE` flag which the particles' blend has ([vr_amb_sunvol.cpp:810](../../../Quake/vr/vr_amb_sunvol.cpp#L810), [vr_gfx_gl.cpp:712](../../../Quake/vr/vr_gfx_gl.cpp#L712)), so with `vid_fsaamode` above 0 it is worked out for every sample.

### 4.6 Draw the models between the world's depth and its shading

**0.05 ms of 3.0 with 48 fighters, 0.15 when they are close, 0.2 of 4.5 in the combined stress scene, 0.01–0.04 in ordinary play** (counted pixels times old prices) · small · low risk · same picture

[r_passes.h:35](../../../Quake/r_passes.h#L35) · [r_world.c:1119](../../../Quake/r_world.c#L1119) · [r_world.c:1342](../../../Quake/r_world.c#L1342) · [r_alias_sortdepth.c:56](../../../Quake/vr/iw/r_alias_sortdepth.c#L56) · [r_alias_hooks.c:57](../../../Quake/vr/iw/r_alias_hooks.c#L57)

The PC draws the world's depth first, then shades the world, then draws the models over it. So every wall behind a monster is shaded for nothing: 17 % of the world's pixels with 48 fighters, 45 % when they stand close.

**Fix.** Put `R_WorldPrepass` before `R_AliasNear` in the list of hooks, and let `R_AliasDrawsFirst` accept every solid model when the view has that pre-pass. A headset has none, so nothing changes there. On the PC `vr_alias_near_first`, its menu row and the armour shells' order then have no use left. Three test lines name the order ([allpasses.py:46](../../../Misc/quakevr/vulkan/allpasses.py#L46), [allpasses.py:185](../../../Misc/quakevr/vulkan/allpasses.py#L185), [view_modes_test.py:87](../../../Misc/quakevr/vulkan/view_modes_test.py#L87)).

**Try it without code first:** `vr_alias_near_first` 0 against 4096 in `combat_48`, `combined` and `arena_wave6`. Read the GPU's "world+brush" and "3D", not the fragment counters, which don't show early rejection on NVIDIA.

### 4.7 One teleporter anywhere in the map opens the translucency pass in every view

**0.033–0.036 ms of 0.92, and 151 MB of targets** · small · low risk · same picture

[r_world.c:973–978](../../../Quake/r_world.c#L973-L978) · [r_world.c:1263](../../../Quake/r_world.c#L1263) · [r_world.c:354](../../../Quake/r_world.c#L354) · [r_passes.c:786](../../../Quake/r_passes.c#L786) · [r_alias_hooks.c:45](../../../Quake/vr/iw/r_alias_hooks.c#L45)

The teleporters' faces are slightly translucent, and their draw call is planned for the whole map. So 36 of id's 38 maps pay for the pass, its resolve and its targets in every frame, although 76 % of the places have no such face in their PVS. Test the planned faces against the visible set that the cull gets anyway.

After that, the same maps can get the models' early sight test back, which any gate switches off today: pass a model over unless its box touches an open gate's box or its exit's. A few hundredths of a millisecond in id's maps, about 0.1 at most in the largest ones, medium risk.

### 4.8 Smaller ones

- **Models hide each other, but each batch is shaded before the next one's depth is known** ([r_alias.c:882](../../../Quake/r_alias.c#L882), [r_alias.c:902](../../../Quake/r_alias.c#L902)): 0.04–0.10 ms with 48 fighters, 0.16–0.36 when they are close, next to nothing in play. Drawing all depths first is some work for models with several surfaces. A throwaway version of ten lines tells whether `arena_wave6` gains 0.05 ms; below that, leave it.
- **Each light sorts its casters again and tests them against 24 planes** ([vr_lighting.cpp:1151](../../../Quake/vr/vr_lighting.cpp#L1151), [vr_lighting.cpp:1180](../../../Quake/vr/vr_lighting.cpp#L1180)). Sort the shared list once, and compare six distances instead, which gave the same answer for 9.6 million boxes: 0.1–0.15 ms in the combined scene, 0.01–0.02 in play if the map's own lights get the shared list too ([vr_lighting.cpp:2848](../../../Quake/vr/vr_lighting.cpp#L2848)).
- **The player's shoulders and plates are worked out again for every light** ([vr_view_body.cpp:892](../../../Quake/vr/vr_view_body.cpp#L892), [vr_view_body.cpp:723](../../../Quake/vr/vr_view_body.cpp#L723)): 0.03 ms in the hub. The posed box already returns early for a pose with a serial number ([r_alias_posedbox.c:266](../../../Quake/vr/iw/r_alias_posedbox.c#L266)); the armour has one, the body doesn't.
- **Grass and moss ask Box3D where every body of the map is before they look at the distance** ([vr_box3d.cpp:1274](../../../Quake/vr/vr_box3d.cpp#L1274)): 0.03 ms in AD's fights, 0.15 in a crowd of 520. Test the kept place first ([vr_box3d_internal.hpp:258](../../../Quake/vr/vr_box3d_internal.hpp#L258)).
- **Fences near a light** are laid out and uploaded every frame, and each texture gets a draw for every cube face in sight, whether its box reaches there or not ([vr_lighting.cpp:3114](../../../Quake/vr/vr_lighting.cpp#L3114), [vr_lighting.cpp:1224](../../../Quake/vr/vr_lighting.cpp#L1224); new since 30 December). With both mended, `ad_sepulcher`'s worst place needs 105 draws instead of 162: 0.03–0.07 ms by count. Id's maps and the hub have none.
- **The angle to a light is tested after its shadow was looked up** ([world.frag:887–892](../../../Quake/shaders/world/world.frag#L887-L892), [functions.glsl:87–90](../../../Quake/shaders/alias/functions.glsl#L87-L90)). Swap them. It shows only in scenes with many lights; do it with [6.3](#63-one-body-for-the-worlds-light-loop-instead-of-three).
- **Two-view pipelines are made at every start** though single-pass stereo is off: 367 of 1,239 ([vr_shaderload.cpp:502](../../../Quake/vr/vr_shaderload.cpp#L502)). Queue them when it is switched on. Pointless if [4.1](#41-draw-both-eyes-in-one-pass) becomes the default.
- **The flat game keeps a copy of the view that nothing reads** in quiet stretches ([gl_rmain.c:1770](../../../Quake/gl_rmain.c#L1770)): 17–66 MB. Give the look's shader the tint as a uniform, and only warps, tiles and upscaling need the copy.
- **Frame generation keeps two sets of images** where only a test reads the second ([vr_dlssfg.cpp:58](../../../Quake/vr/vr_dlssfg.cpp#L58)): 66–133 MB at 4K.
- **A map light's shadow of moving things** is filtered even on faces without a caster, because brush casters switch the shader's own face test off ([vr_lighting.cpp:952](../../../Quake/vr/vr_lighting.cpp#L952)): a few hundredths at most.
- **The reflection cubes draw the whole map.** Nothing to win in id's maps (0.001–0.004 ms). Measure in the hub, `ad_sepulcher` and `ad_tears` before touching [vr_envmap.cpp:467](../../../Quake/vr/vr_envmap.cpp#L467).

## 5 · Hitches and loading

### 5.1 Every map stops once, two seconds in, to see whether the eyes are black

**7–20 ms in one frame of every map, on every Quest** (read from 615 such frames in the project's own recordings) · small · low risk · same picture

[vr_eyecheck.cpp:224](../../../Quake/vr/vr_eyecheck.cpp#L224) · [vr_eyecheck.cpp:462](../../../Quake/vr/vr_eyecheck.cpp#L462) · [vr_stereo.cpp:1631](../../../Quake/vr/vr_stereo.cpp#L1631) · [vk_frame.c:687](../../../Quake/vk/vk_frame.c#L687) · [vk_copy.c:459](../../../Quake/vk/vk_copy.c#L459)

To catch headsets that show nothing, the game reads both finished eyes back two seconds after a map is up. It reads both images whole, with a call that waits for the GPU and is meant for tests, and then looks at 24 rows. That frame is 10.8 ms longer than its neighbours in the median, and 86 % of them miss their picture, just when the player starts to look round. At 120 Hz and full scale it misses two or more.

**Fix.** Copy a few strips before the eyes are submitted and read them some frames later with `qvk_read_later`, as [MAP_INTEROP.md:296](../../../docs/vr-port/vulkan/MAP_INTEROP.md#L296) planned. The answer only changes later frames anyway. A straight swap at today's place would come too late, after the image has gone back to the runtime. The ladder's own test needs its answer at once and keeps the waiting read.

### 5.2 Pipelines that a player can reach but the list doesn't have

**one freeze each after every update**; a cold compile has a median of 184–221 ms on a Quest 3 · small · low risk

[pipelines.txt:2001–2003](../../../Quake/shaders/pipelines.txt#L2001-L2003) · [r_world.c:767](../../../Quake/r_world.c#L767) · [vr_gfx_gl.cpp:1236](../../../Quake/vr/vr_gfx_gl.cpp#L1236) · [r_world.c:1485](../../../Quake/r_world.c#L1485) · [gl_model_skins.c:66](../../../Quake/vr/iw/gl_model_skins.c#L66) · [vk_pipeline.c:895](../../../Quake/vk/vk_pipeline.c#L895)

- **Tree boughs that move or burn** have three lines, none of them for a headset. The hub has such trees, so the first pine touched there stops the picture. This is the one to fix first.
- **The grapple's rope**, the two sky forms for a skybox without a cube map, and skins with a glow texture.
- **On the PC**, about 54 more that the project's own test runs of 29 and 30 December reported as missed. Sprites and the rope are in the default headset picture, twelve belong to views through teleporters, the rest to flat play. These are cheap, because 51 of them only want a known program for another pass: 0.03–0.74 ms in the median, 7 at worst.

Record the lines with `-vkrecordpipelines` rather than typing them.

### 5.3 The armour's warm-up at the start never runs

**17–21 ms at the first armoured monster of a kind in `ad_tears`, 1–2.6 ms elsewhere** · small · low risk · same picture

[vr_agarmor.cpp:860–864](../../../Quake/vr/vr_agarmor.cpp#L860-L864) · [vr_cvars.inc:4094](../../../Quake/vr/vr_cvars.inc#L4094) · [vr_main.cpp:2299](../../../Quake/vr/vr_main.cpp#L2299) · [vr_agarmor.cpp:381](../../../Quake/game/vr_agarmor.cpp#L381) · [vr_armedgrunt.cpp:6266–6270](../../../Quake/game/vr_armedgrunt.cpp#L6266-L6270)

`caaad2e4d9` added a step "armour shells" to the warm-up at a map's load, so that the first knight in sight doesn't stop the picture. But `prepare()` returns at once unless `vr_agarmor` is on, and that cvar is a debug switch that puts armour on **every** monster. It is 0 for everybody. **Remove the test**; `rig2::prepare`, the step before it, has none either.

The death guard alone costs 16–18 ms, ten times the others, for a second reason. Its plates should be made at the load, but the call asks for them by the monster's model, and a monster that waits for its trigger has none yet. So it asks for an empty name and nothing is made. Pass `MG_monster_model` while `MG_deferred` is set. That moves about 53 ms into the load of a map with such monsters, and takes 2.7 ms off each half of the first plate that breaks.

### 5.4 Craters outgrow their buffer, and one frame pays for it

**In that frame: about 7–9 ms on the PC with coloured light, half without; on the Quest 8–12 ms, perhaps twice that** · small · low risk · same picture

[vr_envmap.cpp:502](../../../Quake/vr/vr_envmap.cpp#L502) · [r_brush_runtime.c:216–242](../../../Quake/vr/iw/r_brush_runtime.c#L216-L242) · [gl_texmgr.c:1748](../../../Quake/gl_texmgr.c#L1748) · [vr_dlightmap.cpp:323](../../../Quake/vr/vr_dlightmap.cpp#L323)

A map starts with room for 1,024 broken pieces and doubles it when three quarters are taken. In `e1m1` that happened after some 40 to 55 explosions, then again at twice that. Since `3bcb196ffe` (31 December) a rocket's crater makes only the pieces that stay, so it comes later now, but the frame itself is the same. Three things in such a frame are done for nothing:

- **The reflections build their copy of the world again** (PC, 2.0 ms in the median of 22 logged cases, 6.0 at worst). `ensureWorld` compares the vertex buffer's id and size. Both are new after a growth, although the world's part of the buffer hasn't moved. So a read waits for the GPU, and the finished cubes are thrown away: guns and water lose their reflections for some frames. Compare only `cl.worldmodel` and `worldGeneration()`.
- **The new light-map slots are painted grey on the CPU and uploaded.** Nothing reads a slot before its own light is written into it. Keep the slots' places, drop the fill, and clear the new rows with `qvk_image_clear`, which runs before the copies. [textures_check.py:184](../../../Misc/quakevr/vulkan/textures_check.py#L184) and [world_buffers.py:197](../../../Misc/quakevr/vulkan/world_buffers.py#L197) compare bytes with the old renderer's grey and must accept zero there.
- **On the headset the moving lights' light map is allocated and zeroed whole**: 26 MB on `vrstart`, of which only the map's own 9 to 12 MB are ever written. Size it by the map's own rows (`lightmap_count` at [r_brush.c:555](../../../Quake/r_brush.c#L555)) and a growth leaves it alone.

Nobody has timed a growth in a release with Vulkan. `vr_brush_grow` with `developer 1` would settle it. In long matches with bots it didn't stand out from other hitches, so this is for players who like to blow holes.

### 5.5 The sun's light volume is baked again for a map that was just there

**54–140 ms of the 0.24–0.39 s after a death, a quick load or a restart** (developer builds, PC) · medium · medium risk · same picture

[vr_amb_shafts.cpp:952](../../../Quake/vr/vr_amb_shafts.cpp#L952) · [vr_amb_sunvol.cpp:415](../../../Quake/vr/vr_amb_sunvol.cpp#L415) · [vr_amb_sunvol.cpp:637](../../../Quake/vr/vr_amb_sunvol.cpp#L637) · [vr_amb_sunvol.cpp:646](../../../Quake/vr/vr_amb_sunvol.cpp#L646) · [vr_hull.cpp:798](../../../Quake/vr/vr_hull.cpp#L798)

It is the largest single step of such a load. The volume depends on the map, the sun's direction and seven tunables, and on nothing that a player changes.

**Fix.** Keep it while its key stays the same. `keyOf` in [vr_hull.cpp:798](../../../Quake/vr/vr_hull.cpp#L798) already works out a key over the map's nodes, contents and entities at every load; add the sun and the tunables. Take two other things out of the load as well: a hash that only an info command prints, and the dust, which is the same for every map (together 8–11 ms at every load). `vr_amb_shafts_test` and `vr_amb_shafts_rebuild` need a forced bake, or they would compare the volume with itself.

For a map loaded the first time, spread the rows of the light stage over the job threads, as [ROUND26.md:27912](../../../docs/vr-port/archive/ROUND26.md#L27912) already proposes. That gives the same bytes and might take 40–50 of its 60–70 ms.

### 5.6 Smaller ones

- **The liquids' mesh reads the whole brush buffer back from the GPU** at a load, 6.7 MB of empty slots included, and keeps it ([vr_water.cpp:1243](../../../Quake/vr/vr_water.cpp#L1243)). Size it by the reserve's `firstvert`: one line.
- **All text boards of a map are drawn in its first frame**, about 30 ms in the hub when it was last logged ([vr_text3d.cpp:1391](../../../Quake/vr/vr_text3d.cpp#L1391)). Draw them in `VR_SignonPrewarm`, where the loading screen still stands.
- **The hands' skin masks** cost a Quest 14 ms at the first map and 5 at each later one, though the default hands use none ([3.3](#33-smaller-pieces-in-this-order)).
- **Two armed monsters of Arcane Dimensions are built twice at every load of one of its maps**, about 50 ms on a Quest: once for the loader and once for the limbs ([vr_monstermods.cpp:1073](../../../Quake/vr/vr_monstermods.cpp#L1073), [vr_derived_models.cpp:348](../../../Quake/vr/vr_derived_models.cpp#L348)). Keep the two finished files, 0.3 MB each, until the game folder changes.

## 6 · Simplification: the shader pack

None of these makes a frame faster by itself. Each one changes the pack, and a pack with a new hash makes every player's first start slow once. So they belong in **one landing**, together with the shader edits of [1.2](#12-the-worlds-shader-works-out-a-shine-that-the-presets-have-switched-off), [1.3](#13-baked-marks-are-read-twice-for-every-pixel), [1.7](#17-two-forms-of-the-models-shader-carry-code-that-can-never-run-in-them) and [1.9](#19-three-clean-ups-of-the-particles-shader-in-one-edit).

| What goes | Lines | Pack, PC and Quest | Also |
| --- | ---: | ---: | --- |
| The world's `DITHER` axis ([6.1](#61-make-the-software-look-two-settings-bits-instead-of-an-axis)) | few | 14.1 and 12.5 MB | 68 modules fewer in each |
| `alias_min` and `alias_lean` ([6.4](#64-delete-alias_min-and-alias_lean)) | 110 | 2.5 and 2.5 MB | two saved settings |
| The light trial's settings and ten form switches ([6.2](#62-delete-the-light-trials-settings-and-the-form-switches-with-them)) | 225–230 | | 8 of the 32 settings bits |
| `pack.py --settings baked` ([6.5](#65-delete-packpy---settings-baked)) | 62–65 | | one external tool, a sixth of `pack_check` |
| Two of the three light loops ([6.3](#63-one-body-for-the-worlds-light-loop-instead-of-three)) | 50 | 18 KB | |
| Programs that nothing draws ([6.6](#66-delete-the-programs-that-nothing-draws)) | 15 | 0.13 MB | six files |
| Helpers written more than once: `hash12` three times, the full-screen triangle again in four files, the grade's dither and the warp again in the mirror | some 30 | | [hash12.glsl](../../../Quake/shaders/common/hash12.glsl), [fullscreen.vert](../../../Quake/shaders/common/fullscreen.vert), [mirror.frag:71–85](../../../Quake/shaders/post/mirror.frag#L71-L85) |

Put the faster hash of the pipelines' file into the same landing. [vk_pipeline.c:496](../../../Quake/vk/vk_pipeline.c#L496) reads the file one byte at a time at every start, about 15 ms on the PC and 10–20 on a Quest. `vk_hash` ([vk_pass.c:83](../../../Quake/vk/vk_pass.c#L83)) already works by words; only the last 0 to 3 bytes need the old loop, and [vk_selftest_draws.c:2344](../../../Quake/vk/vk_selftest_draws.c#L2344) checks them. The new hash refuses old files, which costs nothing extra in this landing.

### 6.1 Make the software look two settings bits instead of an axis

[programs.txt:97](../../../Quake/shaders/programs.txt#L97) · [programs.txt:36](../../../Quake/shaders/programs.txt#L36) · [world.frag:461](../../../Quake/shaders/world/world.frag#L461) · [r_world.c:735](../../../Quake/r_world.c#L735) · [r_world.c:1242](../../../Quake/r_world.c#L1242) · [r_world.c:1352](../../../Quake/r_world.c#L1352)

`DITHER` has three values and multiplies nearly every program of the world by three, for a look that is off by default. As settings bits it would cost nothing when off, like every other look.

Bits 8 and 25 are free, since no shader reads either. Two traps: `vr_gl_alias_lite` puts 256 into the headset's shared word, so clear bit 8 where the world's word is made. And the water has its own rule ([r_world.c:937](../../../Quake/r_world.c#L937)), so each batch needs its own word. Twelve lines of the warm list use the axis at 1 or 2, and `pack_check_all.py` expects the values. Medium risk: a bit lost on the way draws the software look plain.

### 6.2 Delete the light trial's settings, and the form switches with them

[vr_glsafe.cpp:553](../../../Quake/vr/vr_glsafe.cpp#L553) · [vr_tunables.inc:3820](../../../Quake/vr/vr_tunables.inc#L3820) · [vr_tunables.inc:3831](../../../Quake/vr/vr_tunables.inc#L3831) · [programs.txt:31](../../../Quake/shaders/programs.txt#L31) · [alias.vert:104](../../../Quake/shaders/alias/alias.vert#L104) · [light.glsl:178](../../../Quake/shaders/alias/light.glsl#L178) · [shadows.glsl:30](../../../Quake/shaders/lighting/shadows.glsl#L30)

`vr_gl_lights_lite` and `vr_gl_alias_vlight` were trials for OpenGL ES. Both are constants in a release, no line of the warm list has their bits, and with the headset's presets the bits take nothing out of the shader any more: 1,071 instructions with and without. Bit 26 (`PLAIN_LIGHTS`) does that work now and stays.

Do this before [6.3](#63-one-body-for-the-worlds-light-loop-instead-of-three), which edits the same lines. `pack_check.py` tests two-bit settings with `SHADOW_FILTER`, the only one there is, so give its own small folder a program with such a setting.

In the same commit, ten of the eleven switches at [vr_tunables.inc:3817–3830](../../../Quake/vr/vr_tunables.inc#L3817-L3830) can go, about 100 lines more: their question was answered on the headset, and they are constants too. Keep `vr_gl_alias_opaque`, because [stereo_single_es_test.sh:81](../../../Misc/quakevr/stereo_single_es_test.sh#L81) turns it off to prove that both programs draw the same. Keep the black-eyes ladder's half of the condition at [vr_glsafe.cpp:481](../../../Quake/vr/vr_glsafe.cpp#L481). Then the word can come from one table instead of raw numbers beside the generated names. Print the word for every preset before and after: one differing bit misses its lines in the warm list.

### 6.3 One body for the world's light loop instead of three

[world.frag:826](../../../Quake/shaders/world/world.frag#L826) · [world.frag:879](../../../Quake/shaders/world/world.frag#L879) · [world.frag:896](../../../Quake/shaders/world/world.frag#L896) · [functions.glsl:40](../../../Quake/shaders/alias/functions.glsl#L40)

The plain body, DarkPlaces' falloff and Quake's falloff are three copies of the same 30 lines. Keep one body with the falloff inside, and test the angle before the shadow is looked up, which two of the copies do too late. Each falloff must keep its own way of getting the distance, or the last bits change. The plain loop was split off for the headset on purpose; the instruction counts say the joined one folds to the same code, but time the fight once with the Quest pack.

### 6.4 Delete `alias_min` and `alias_lean`

[programs.txt:213–226](../../../Quake/shaders/programs.txt#L213-L226) · [r_alias.c:755](../../../Quake/r_alias.c#L755) · [r_alias_forms.c:59](../../../Quake/vr/iw/r_alias_forms.c#L59) · [vr_render.cpp:572](../../../Quake/vr/vr_render.cpp#L572) · [vr_cvars.inc:2552](../../../Quake/vr/vr_cvars.inc#L2552) · [ROUND26.md:8270](../../../docs/vr-port/archive/ROUND26.md#L8270)

`alias_min` is a trial behind a debug slider. "Lean Monster Shading" is a saved setting with a menu row, but its form costs more than the plain one that the headset uses anyway (1,025 instructions against 627). What it once gained came from lighting monsters flat, not from the program: 1.7–2.2 ms with grunts filling the view, on OpenGL ES.

Put both cvars into [vr_cvars.cpp:1514](../../../Quake/vr/vr_cvars.cpp#L1514). Keep eight names in [vr_profile_client.cpp:87](../../../Quake/vr/vr_profile_client.cpp#L87), which is indexed by the form's number. A "monsters lit flat" switch is a question for you ([below](#your-call)).

### 6.5 Delete `pack.py --settings baked`

[programs.txt:44](../../../Quake/shaders/programs.txt#L44) · [pack.py:865](../../../Misc/quakevr/vulkan/pack.py#L865) · [pack.py:996](../../../Misc/quakevr/vulkan/pack.py#L996) · [vk_pack.c:241](../../../Quake/vk/vk_pack.c#L241) · [pack_check.py:459](../../../Misc/quakevr/vulkan/pack_check.py#L459)

Only `pack_check.py` ever builds it. It can't become a faster start in this form either, because it copies every program for every settings word. Leave [prelude.glsl:20–24](../../../Quake/shaders/prelude.glsl#L20-L24) alone, although it looks like part of it: `shader_same.py` needs those lines for as long as it exists.

### 6.6 Delete the programs that nothing draws

[programs.txt:323](../../../Quake/shaders/programs.txt#L323) · [programs.txt:388](../../../Quake/shaders/programs.txt#L388) · [programs.txt:401](../../../Quake/shaders/programs.txt#L401) · [vr_amb_sunvol.cpp:73](../../../Quake/vr/vr_amb_sunvol.cpp#L73)

`sun_volume`, `probe_world`, `probe_draw` and `dlss_depth` have no user, and neither has the particles' form `reference` ([1.9](#19-three-clean-ups-of-the-particles-shader-in-one-edit) gives its place to the headset's bare form). `frame_generation_present` lacks `only pc` ([programs.txt:384](../../../Quake/shaders/programs.txt#L384)). `PARTICLE_WASTED` looks unused too but must stay: a Debug menu row reaches it, and a missing program is a fatal error.

If `reference` is deleted rather than replaced, 30 lines of [pipelines.txt](../../../Quake/shaders/pipelines.txt) must be renumbered, or they silently warm the wrong form. `pipelines.py --check` doesn't notice.

### 6.7 The warm list by kind of pass: not now

[vk_pass.c:245](../../../Quake/vk/vk_pass.c#L245) · [vk_pipeline.c:893](../../../Quake/vk/vk_pipeline.c#L893) · [pipelines.py:293](../../../Misc/quakevr/vulkan/pipelines.py#L293)

The list has 2,847 rows for 416 draws, because each row spells out a whole pass. It is tempting to list draws by kind of pass and to queue them when a pass is first begun. That would come in the very frame that needs the pipelines. In the recorded `ad_tears` case it gives the same 1.4 s stop, and a PC, which has none today, would get a stop at every change of settings.

What prevents the same holes is one more rule in `pipelines.py --check`: in the passes that the default presets begin, a draw that is listed with a shading-rate image must be listed without one too, and the other way round. Do that with [3.1](#31-half-of-the-pipelines-made-at-the-start-can-never-be-used-at-the-headsets-settings) and [5.2](#52-pipelines-that-a-player-can-reach-but-the-list-doesnt-have).

## 7 · Simplification: the engine

Counted, not guessed, in the pinned commit. None of these makes a frame faster in a release.

| What goes | Lines | When |
| --- | ---: | --- |
| The tools of the OpenGL migration ([7.1](#71-delete-the-tools-that-moved-the-renderer-from-opengl)) | 9,800 | any time |
| The Makefile builds, which can't build any more ([7.2](#72-delete-the-makefiles-or-build-those-platforms-with-cmake)) | 848 | your call |
| Models set up ahead on the job threads ([7.3](#73-delete-the-models-set-up-on-the-job-threads)) | 550 | any time |
| 19 answered questions in `r_perf_off`, three probes ([7.4](#74-delete-the-answered-questions-in-r_perf_off)) | 540 | after [7.3](#73-delete-the-models-set-up-on-the-job-threads) |
| Two source checks that look at nothing ([7.5](#75-two-source-checks-of-every-build-look-at-nothing)) | 390 | with [7.1](#71-delete-the-tools-that-moved-the-renderer-from-opengl) |
| Functions, fields and hooks without a user ([7.6](#76-functions-fields-and-hooks-that-nothing-uses)) | 290–300 | any time |
| The brush reserve's second way to grow ([7.7](#77-delete-the-brush-reserves-second-way-to-grow)) | 125 | after the carving work now under way, before [5.4](#54-craters-outgrow-their-buffer-and-one-frame-pays-for-it) |
| Eight copies of "free what nobody used" ([7.8](#78-free-what-nobody-used-once-instead-of-eight-times)) | 110–120 | with the missing trims of [3.3](#33-smaller-pieces-in-this-order) |
| Two of the three page tables of the baked marks ([7.9](#79-one-page-table-for-the-baked-marks-instead-of-three)) | 100 | with its memory |
| One way to draw a small canvas ([7.10](#710-one-way-to-draw-a-small-canvas)) | 70–95 | with [1.5](#15-the-wrist-gadgets-screen-is-drawn-again-every-frame) |
| Small joins ([7.11](#711-small-joins)) | 140 | when somebody is in the file |

### 7.1 Delete the tools that moved the renderer from OpenGL

**about 9,800 lines in 76 files, and some 330 more in tools that stay** · medium effort · low risk

[HANDOFF.md:114](../../../docs/vr-port/vulkan/HANDOFF.md#L114) · [DESIGN.md:992](../../../docs/vr-port/vulkan/DESIGN.md#L992) · [pack_check.py:564](../../../Misc/quakevr/vulkan/pack_check.py#L564) · [pack_check_all.py:17](../../../Misc/quakevr/vulkan/pack_check_all.py#L17) · [shaderforms_pack.py:41](../../../Misc/quakevr/vulkan/probe/shaderforms_pack.py#L41) · [small_checks.cpp:157](../../../Tools/qvr_checks/small_checks.cpp#L157)

They compare today's shaders and pictures with an OpenGL renderer that is gone: `merge_next.py`, `shader_same.py`, `shader_move.py`, `glsl_to_vk.py`, `shader_port.py` and ten more, `port_patches/`, `moved.txt`, `ported.txt`, `ledger.py` and `gl_inventory.py`. The project plans this itself. A plain deletion would break living things, though:

- `pack_check.py` imports `pack_check_all.py` outside any condition, so all its modes die with it, also `forms`, which is in use. Take out [pack_check.py:564–568](../../../Misc/quakevr/vulkan/pack_check.py#L564-L568) and the choices `list` and `all`.
- `probe/shaderforms_pack.py` imports `glsl_to_vk`. `probe/pipelines_pack.py` starts from its output by default.
- The kit's check `no_opengl` runs `ledger.py` and passes silently when the script is missing. Delete the check as well: no file includes an OpenGL header any more, so a GL call neither compiles nor links.
- Seventeen shell tests, `qvrtest.py` and [run_test_suite.py:255](../../../Misc/release/run_test_suite.py#L255) still read an empty list of things "not drawn until the port".
- [constants.glsl:1](../../../Quake/shaders/common/constants.glsl#L1) promises a check that nothing runs. Put its numbers beside the `COMPILE_TIME_ASSERT`s at [gl_rmain.c:1145](../../../Quake/gl_rmain.c#L1145).

Keep `lane_links.py`, `null_scenes.py`, `golden.py`, `golden_scenes.py` and `quest_rows.py`. Four documents still tell the reader to use what goes; [HANDOFF_BASELINE.md:212](../../../docs/vr-port/vulkan/HANDOFF_BASELINE.md#L212) is the longest.

### 7.2 Delete the Makefiles, or build those platforms with CMake

[Makefile.w64:181](../../../Quake/Makefile.w64#L181) · [vr.mk:1](../../../Quake/vr/vr.mk#L1) · [README.md:333](../../../README.md#L333) · [BUILDING.md:97](../../../docs/BUILDING.md#L97)

`Quake/Makefile`, `Makefile.w64`, `vr.mk` and four `build_cross` scripts name an object whose source went on 26 December, link OpenGL, and know no file of `Quake/vk`. They can't build, yet `vr.mk` was still being kept up on 30 December. The README promises macOS and MinGW through them. If you want either platform, it has to go through CMake, which already has a MinGW branch.

### 7.3 Delete the models' set-up on the job threads

**about 550 lines, a cvar, a menu row, and one of three ways through `R_AliasTransform`** · medium effort · low risk

[vr_cvars.inc:2780](../../../Quake/vr/vr_cvars.inc#L2780) · [vr_aliasprep.cpp:189](../../../Quake/vr/vr_aliasprep.cpp#L189) · [r_alias.c:1164](../../../Quake/r_alias.c#L1164) · [vr_modellight.cpp:265](../../../Quake/vr/vr_modellight.cpp#L265) · [vr_ambient.cpp:2222](../../../Quake/vr/vr_ambient.cpp#L2222) · [models_check.py:32](../../../Misc/quakevr/vulkan/models_check.py#L32) · [ROUND26.md:30173](../../../docs/vr-port/archive/ROUND26.md#L30173)

`vr_alias_jobs` is 0 and set by no preset. It was measured on a Quest 3 twice and lost each time: 1.15 → 1.39 ms in the hub, 1.75 → 2.16 in `ad_sepulcher`, 3.50 → 3.79 with 48 fighters. Since then the recording thread has taken one of the three cores it would need, and hidden models leave the list before it starts. `R_AliasTransformAheadOn`, `R_SetupAliasFrameCore` and `vr_alias_rows_hash` have other users and stay.

### 7.4 Delete the answered questions in `r_perf_off`

**about 540 lines** · medium effort · low risk

[gl_rmain.c:118](../../../Quake/gl_rmain.c#L118) · [vr_dlightmap.cpp:314](../../../Quake/vr/vr_dlightmap.cpp#L314) · [vr_stereo.cpp:1849](../../../Quake/vr/vr_stereo.cpp#L1849) · [vr_render.cpp:343](../../../Quake/vr/vr_render.cpp#L343) · [vr_agarmor.cpp:483](../../../Quake/vr/vr_agarmor.cpp#L483) · [vr_brush_view.cpp:147](../../../Quake/vr/vr_brush_view.cpp#L147)

Twenty-five bits still switch an old way back on, and a release compiles them all out. Tests set six of them. The other 19 are old ways whose round is long settled, and no document that a developer reads today mentions them. `vr_debug_lrz_probe`, `vr_debug_armour`, `vr_debug_group_draw` and the batch bisect can go with them. Keep `vr_debug_alias_lrz` until the PC's fixed cost of the models has been measured with it, some 0.7 ms that nobody has taken apart.

One bit is worth a last look before it goes: it shows the bug of [8.2](#82-a-model-that-stands-still-keeps-its-old-light-after-a-wall-is-blown-open).

### 7.5 Two source checks of every build look at nothing

[small_checks.cpp:499–883](../../../Tools/qvr_checks/small_checks.cpp#L499-L883) · [main.cpp:97](../../../Tools/qvr_checks/main.cpp#L97) · [common.hpp:131](../../../Tools/qvr_checks/common.hpp#L131)

`glsl_main` and `glsl_bindings` search C strings for shader text. The shaders moved to `Quake/shaders` in December, which both skip on purpose, because `pack.py` checks them. Run on today's tree they report "0 shader stages in 0 files" and "0 bindings in 2586 files", and pass.

### 7.6 Functions, fields and hooks that nothing uses

**290–300 lines** · medium effort · low risk

- [gl_fog.c:357–368](../../../Quake/gl_fog.c#L357-L368) `Fog_EnableGFog`, [gl_mesh.c:322–346](../../../Quake/gl_mesh.c#L322-L346) `RMesh_LoadVertexBuffers`, [gl_texmgr.c:769–788](../../../Quake/gl_texmgr.c#L769-L788) `TexMgr_FreeTextures`, [gl_texmgr.c:2197–2210](../../../Quake/gl_texmgr.c#L2197-L2210) `RPalette_DeleteResources`, [gl_texmgr.c:223](../../../Quake/gl_texmgr.c#L223) `texmgr_filter_serial`
- [gl_rmain.c:1160–1171](../../../Quake/gl_rmain.c#L1160-L1171) `R_Uploads_Frame` and [r_brush_runtime.c:31](../../../Quake/vr/iw/r_brush_runtime.c#L31) `VR_RuntimeBrushes_Frame`, two empty hooks, with their places in the list ([r_passes.h:32](../../../Quake/r_passes.h#L32))
- [r_brush.c:762](../../../Quake/r_brush.c#L762) `gl_bmodel_buildserial`, [vr_backend.hpp:249](../../../Quake/vr/vr_backend.hpp#L249) `eyeImagesSerial`, [vr_glutil.hpp:32](../../../Quake/vr/vr_glutil.hpp#L32) `RenderTarget::fbo`
- [vr_stereo_single.cpp:122–140](../../../Quake/vr/vr_stereo_single.cpp#L122-L140) both functions; [vr_stereo.cpp:1783](../../../Quake/vr/vr_stereo.cpp#L1783) `isWindowView`, `viewSize`, `eyeTargetsGeneration`, `eyeMatrices`
- [menu.c:473](../../../Quake/menu.c#L473) `M_DrawTransPicTranslate` with [gl_draw.c:1094](../../../Quake/gl_draw.c#L1094); [gl_screen_seattiles.c:153](../../../Quake/vr/iw/gl_screen_seattiles.c#L153) `SCR_SceneTargetSize`; [vr_envmap.cpp:851](../../../Quake/vr/vr_envmap.cpp#L851) `envmap::shutdown`
- [vk_thread.c:103](../../../Quake/vk/vk_thread.c#L103) `vk_thread_waited` with two clock reads a wait, once [2.1](#21-the-main-thread-waits-for-the-headsets-runtime-at-the-end-of-the-eyes) has been measured
- [clusters.comp:78–82](../../../Quake/shaders/lighting/clusters.comp#L78-L82), a branch that can't be reached

`R_SurfaceHoldsPointOf`, `Camera::generation` and `scr_passwindow` look alike and are used. [CODE_STYLE.md:292](../../../docs/vr-port/CODE_STYLE.md#L292) and [ARCHITECTURE.md:176](../../../docs/vr-port/ARCHITECTURE.md#L176) still tell authors to call `viewSize()`.

### 7.7 Delete the brush reserve's second way to grow

**about 125 lines, a global mode flag, and one job less for `R_BuildLightmaps`** · small · low risk

[r_brush_runtime.c:335–353](../../../Quake/vr/iw/r_brush_runtime.c#L335-L353) · [r_brush_runtime.c:245](../../../Quake/vr/iw/r_brush_runtime.c#L245) · [vr_brush_slots.cpp:354](../../../Quake/vr/vr_brush_slots.cpp#L354) · [vr_brush_slots.cpp:386](../../../Quake/vr/vr_brush_slots.cpp#L386) · [r_brush.c:91](../../../Quake/r_brush.c#L91)

When the slots for broken pieces run out, the buffers grow in place. Behind that stands the older way, which builds the whole map's vertices and light maps again. No release can reach it. Take care with what remains: a growth that is refused today falls back to the rebuild, and without it `finishUpload` would ask again in every frame and wait for the light bake each time. So test everything before anything changes, remember a refusal for the rest of the map, and give the slots a floor of 64 at the load.

### 7.8 Free what nobody used, once instead of eight times

**110–120 lines** · medium effort · low risk in the form below

[vk_image.c:992](../../../Quake/vk/vk_image.c#L992) · [vr_stereo.cpp:278](../../../Quake/vr/vr_stereo.cpp#L278) · [gl_rmain.c:209](../../../Quake/gl_rmain.c#L209) · [vr_temporal.cpp:345](../../../Quake/vr/vr_temporal.cpp#L345) · [allpasses.py:267](../../../Misc/quakevr/vulkan/allpasses.py#L267)

Eight owners each keep a stamp, a loop and a constant to free images that no frame has asked for in a while. Four times one was forgotten and mended later, and [3.3](#33-smaller-pieces-in-this-order) has more. Keep the stamp in the image's own slot: `qvk_image_ensure` writes it, and one call frees the image of a given handle if nobody asked for it in 300 frames. Each owner then keeps a one-line list of handles.

Don't let the core remember the *address* of the handle, though that looks simpler. The right eye borrows four of the left eye's handles by value ([vr_stereo.cpp:278–288](../../../Quake/vr/vr_stereo.cpp#L278-L288)), and that is the PC headset's normal path.

And make the leak visible: let `allpasses.py` fail when an image over 1 MB hasn't been used for 400 frames.

### 7.9 One page table for the baked marks instead of three

**about 100 lines, and 69 MB in `ad_tears`, 24 in `ad_sepulcher`, 19 in `ad_magna`** (from the map files) · small · low risk · same picture

[vr_permdecals.cpp:237](../../../Quake/vr/vr_permdecals.cpp#L237) · [vr_permdecals.cpp:1131](../../../Quake/vr/vr_permdecals.cpp#L1131) · [vr_permdecals.cpp:1200](../../../Quake/vr/vr_permdecals.cpp#L1200) · [vr_permdecals.cpp:2131](../../../Quake/vr/vr_permdecals.cpp#L2131) · [vr_gfx_gl.cpp:398](../../../Quake/vr/vr_gfx_gl.cpp#L398) · [vr_decals.cpp:2900](../../../Quake/vr/vr_decals.cpp#L2900)

The table is kept three times so that a write never waits for the GPU. With this renderer it wouldn't wait anyway: a write goes through staging and a copy, and the live marks' buffers ask for the same barrier in the same frame. After a map's load the whole table is also sent three times instead of once. Delete the ring, its cvar and its menu row. `decals_check.py` and `permdecal_test.sh` test the ring and must follow.

In the same change, give the remaining buffer its exact size and free it when the map changes: `put()` makes it half as large again and never gives it back. That is another 11.5 MB in `ad_tears`, and today every map played after `ad_tears` still carries its 104 MB.

### 7.10 One way to draw a small canvas

**70–95 lines** · medium effort · low risk

[vr_gfx_gl.cpp:1404](../../../Quake/vr/vr_gfx_gl.cpp#L1404) · [vr_gadget_visor.inc:711](../../../Quake/vr/vr_gadget_visor.inc#L711) · [vr_stereo.cpp:1684](../../../Quake/vr/vr_stereo.cpp#L1684) · [vr_bloom.cpp:316](../../../Quake/vr/vr_bloom.cpp#L316) · [r_passes.h:42](../../../Quake/r_passes.h#L42)

Seventeen callers of `begin2D` repeat "make the image, warn, begin, draw, end". One helper can hold that, with two options: the target's format (the text boards store their mips), and the hash that skips an unchanged drawing ([1.5](#15-the-wrist-gadgets-screen-is-drawn-again-every-frame)). The hash must stay optional for the takes' page.

Bloom is made in two places in two orders. Make it right after both calls of `finishScene` ([vr_stereo.cpp:1112](../../../Quake/vr/vr_stereo.cpp#L1112), [vr_stereo.cpp:1570](../../../Quake/vr/vr_stereo.cpp#L1570)). Then the hook, `VR_Bloom_Between` and `bloomAfterFinish` go.

### 7.11 Small joins

About 140 lines together. In order of worth:

- **The recording thread's list of calls** is kept by hand beside [vk_functions.inc](../../../Quake/vk/vk_functions.inc) ([vk_thread.c:833](../../../Quake/vk/vk_thread.c#L833)). They agree today, but a new recording call without its line would reach a command buffer beside the thread. Mark the calls in the `.inc` and walk that, so that a missing writer doesn't compile.
- **"Built once a frame, uploaded once, drawn in both eyes"** is written out nine times for cords, chains and ropes ([vr_flashlight.cpp:3206](../../../Quake/vr/vr_flashlight.cpp#L3206), [vr_chainsaw.cpp:1270](../../../Quake/vr/vr_chainsaw.cpp#L1270), [vr_flail.cpp:252](../../../Quake/vr/vr_flail.cpp#L252), [vr_climbrope_view.cpp:1843](../../../Quake/vr/vr_climbrope_view.cpp#L1843) and five more).
- **"Write into a kept buffer unless this frame has already read it"**: three places fit one `qvk_buffer_put` ([vr_gfx_gl.cpp:393](../../../Quake/vr/vr_gfx_gl.cpp#L393), [vr_amb_moss.cpp:601](../../../Quake/vr/vr_amb_moss.cpp#L601), [vr_lighting.cpp:1627](../../../Quake/vr/vr_lighting.cpp#L1627)). The variants with rows or copies don't.
- **Three present draws** of one shape ([vk_window.c:433](../../../Quake/vk/vk_window.c#L433)), **the stills' save and restore** of nine fields that `WindowState` already holds ([vr_stereo.cpp:1696](../../../Quake/vr/vr_stereo.cpp#L1696)), and `R_HOOKS_POST`, a list of hooks that nothing walks: a hook added there compiles and never runs ([r_passes.h:42](../../../Quake/r_passes.h#L42)).

## 8 · Bugs found on the way

Found by reading. None was reproduced in the game.

### 8.1 A teleporter's camera decides how the eyes' particles are drawn

[vr_particles.cpp:3122](../../../Quake/vr/vr_particles.cpp#L3122) · [vr_particles.cpp:2929](../../../Quake/vr/vr_particles.cpp#L2929) · [vr_particles.cpp:2987](../../../Quake/vr/vr_particles.cpp#L2987) · [r_passes.c:889](../../../Quake/r_passes.c#L889)

PC. Whether particles are drawn at half size, and in which order, is settled once a frame by the first view that asks. When a see-through teleporter is in sight, that is the teleporter's camera, not the eyes. In the wrong case a small burst costs 0.1–0.2 ms more, and one right in front of the eyes was measured at 5.0 instead of 1.4 ms (2784 pixels an eye, retro particles). Split-screen players share the answer in the same way.

**Fix.** Teleporter views and still pictures should neither read nor fill the two caches. Put the seat into both keys.

### 8.2 A model that stands still keeps its old light after a wall is blown open

[vr_modellight.cpp:353](../../../Quake/vr/vr_modellight.cpp#L353) · [vr_modellight.cpp:231](../../../Quake/vr/vr_modellight.cpp#L231) · [vr_shadows.cpp:110](../../../Quake/vr/vr_shadows.cpp#L110)

The direction a model is lit from is traced once and kept while the model stands where it was sampled, on the reasoning that the world never changes under it. Since walls can be carved, it does. An item, a torch or a corpse behind a wall that hides a lamp keeps its shading, and the shift of its blob shadow, when the wall is gone. `48a7a29fb3` mended the same thing for the shadows' floor lines on 30 December and left this cache out.

**Fix.** Use the key that [vr_shadows.cpp:110](../../../Quake/vr/vr_shadows.cpp#L110) uses, and trace again when it changes. The direction eases over already, so nothing pops.

### 8.3 An armoured enemy casts three to five blob shadows on one spot

[vr_shadows.cpp:231](../../../Quake/vr/vr_shadows.cpp#L231) · [vr_shadows.cpp:245](../../../Quake/vr/vr_shadows.cpp#L245) · [vr_agarmor.cpp:1011](../../../Quake/vr/vr_agarmor.cpp#L1011) · [vr_agarmor.cpp:1047](../../../Quake/vr/vr_agarmor.cpp#L1047) · [vr_rig2.cpp:1062](../../../Quake/vr/vr_rig2.cpp#L1062)

Headset and the Low preset. The list of models holds the body, one to three sets of plates and the leather as entities of their own at the same place, and each gets a disc. All of them carry a safe box of 128 units instead of the body's own size, so every disc has the largest radius, 40 units. Three discs of strength 0.6 make 94 % black.

**Fix.** Skip an entity that has an `agarmor::sourceOf`, and take the size from the original model. That changes the picture, so compare before and after.

### 8.4 The visor keeps its old letters after the font is changed

[vr_gfx_gl.cpp:1509](../../../Quake/vr/vr_gfx_gl.cpp#L1509) · [vr_fontstyle.cpp:979](../../../Quake/vr/vr_fontstyle.cpp#L979) · [gl_texmgr.c:677](../../../Quake/gl_texmgr.c#L677) · [gl_texmgr.c:743](../../../Quake/gl_texmgr.c#L743)

Flat play. The visor redraws a panel only when the hash of its contents changes, and the hash takes the font texture's address. A rebuilt font gets the freed texture's address back, so the hash stays the same. Hash `fontstyle::generation` as well.

### 8.5 The hub's map lists one tiny face 16,640 times

[r_brush.c:1225](../../../Quake/r_brush.c#L1225) · [cull_mark.comp:133](../../../Quake/shaders/world/cull_mark.comp#L133) · [vrstart_gen.py:2286](../../../Misc/quakevr/maps/vrstart_gen.py#L2286)

`vrstart.bsp` names face 0, a strip of wood 39 × 3 units large, in 5,216 leaves, often several times in one: 16,640 of its 97,343 entries, of which 102 are true. The compiler does it. A small test room built with the same qbsp 0.18.1 lists face 0 once without hint planes and 61 times with six of them. Arcane Dimensions' maps have the same leftovers in under 1 % of their entries. On the Quest the cull spends 13.5 % of its lanes on that face in the hub: 0.06 ms at most.

**Fix.** When the marks are built, after each leaf's sort, skip an entry equal to the one before it, and an entry of face 0 whose box misses the leaf's box. That mends all these maps at once. Don't do it for every face: qbsp lists the pieces of a split face with the whole face's leaves, so the rule would drop thousands of true entries elsewhere.

### 8.6 Smaller ones

- **Undefined texture derivatives in the world's shader** on the PC, in two places. At the rim of a decal crater `carve_on` differs from pixel to pixel and decides between `texture()` and `textureGrad()` ([world.frag:422–433](../../../Quake/shaders/world/world.frag#L422-L433), [world.frag:443–477](../../../Quake/shaders/world/world.frag#L443-L477)); it takes `vr_retro 0`. And the baked light's bump takes its derivatives inside such a test ([world.frag:322](../../../Quake/shaders/world/world.frag#L322), called at [world.frag:648](../../../Quake/shaders/world/world.frag#L648)). Nobody has seen either go wrong. Set `useGrad` as soon as the crater's block is entered, and take the light map's derivatives beside [world.frag:369](../../../Quake/shaders/world/world.frag#L369).
- **A power of a number just below zero** in the glow of power-ups and of the force grab ([alias.frag:389](../../../Quake/shaders/alias/alias.frag#L389), [alias.frag:395](../../../Quake/shaders/alias/alias.frag#L395)): `1 - abs(dot())` of two unit vectors is slightly negative on 11–16 % of surfaces seen head-on, and `pow` of that is undefined. At worst it is a dark speck. Wrap both in `max(…, 0.0)`.
- **Retro lighting on a headset overflows on maps with a large light map** ([world.frag:377](../../../Quake/shaders/world/world.frag#L377), [world.frag:592](../../../Quake/shaders/world/world.frag#L592)): the map's width times 16 is marked for 16 bits, and that of `ad_tears` is 4,352 texels wide. The presets leave the look off, and nobody has tried it there. Take the size through an `ivec2` first.
- **A stray mouse icon.** The visor lays its centre print out dry before drawing it, but one call isn't guarded and draws for real into the window ([vr_gadget_visor.inc:610](../../../Quake/vr/vr_gadget_visor.inc#L610)). Only a message with a mouse-button token shows it, and no shipped map has one.
- **A read past the end of `conchars`.** [gl_draw.c:513–516](../../../Quake/gl_draw.c#L513-L516) accepts a lump of 128 × 128 bytes and then hashes 128 × 218: 11,520 bytes too many for a mod with a classic character set. Upstream's slip.
- **An undefined mip level** in the water's reflection cube: [envmap.frag:49](../../../Quake/shaders/lighting/envmap.frag#L49) reads with implicit derivatives after a `discard`. The last audit mended the same fault elsewhere. It needs a cut-out face with glowing texels.
- **Two settings do nothing.** `r_fastsky` and `r_skyalpha` are registered ([gl_sky.c:62–63](../../../Quake/gl_sky.c#L62-L63)) and read by no code.
- **SpaceWarp's debug read is always refused**, because the runtime's images are made without the transfer usage ([vr_backend_openxr_frame.cpp:1127](../../../Quake/vr/vr_backend_openxr_frame.cpp#L1127)).
- **Comments call words of the frame block free that are in use** ([framedata.glsl:22](../../../Quake/shaders/common/framedata.glsl#L22), [framedata.glsl:27](../../../Quake/shaders/common/framedata.glsl#L27), [framedata.glsl:40](../../../Quake/shaders/common/framedata.glsl#L40), [glquake.h:247](../../../Quake/glquake.h#L247), [glquake.h:269](../../../Quake/glquake.h#L269)). Whoever takes one breaks the waves, the wounds, the wet ground or the foam. Really free are `LightmapScale.zw`, `BloodInfo.zw`, `Parallax3.zw`, `FoamBreath[0..2].w` and `TeleportLook.w`.

## 9 · Measuring

### 9.1 The headset's A/B script mixes cold and warm starts

[quest_ab.py:224–233](../../../Misc/quakevr/vulkan/quest_ab.py#L224-L233) · [quest_ab.py:282](../../../Misc/quakevr/vulkan/quest_ab.py#L282) · [vk_pipeline.c:494](../../../Quake/vk/vk_pipeline.c#L494) · [vk_pipeline.c:524](../../../Quake/vk/vk_pipeline.c#L524) · [SPEED.md:90](../../../docs/vr-port/vulkan/SPEED.md#L90) · [SPEED.md:180](../../../docs/vr-port/vulkan/SPEED.md#L180) · [SPEED.md:211](../../../docs/vr-port/vulkan/SPEED.md#L211)

Both apps of a comparison keep their finished pipelines in one file, named after the device. The file is refused when the shader pack differs. So with two different packs each switch of app starts cold, and compiling runs on into the first scene, sometimes the second. In the 106 launches I could check, 38 were cold: 27 of 53 for the old build, but only 11 of 53 for the new one. That flatters the change:

| `ad_magna`, CPU median, new less old, ms | As reported | Warm launches only |
| --- | ---: | ---: |
| `s27wide` | −1.25 | −0.17 |
| `s27views` | −1.00 | −0.28 |
| `s27armQ` | −0.97 | −0.18 |
| `s27wide90` | −1.60 | −0.57 |
| `s27occBoth` | −0.75 | −0.17 |
| `s27partQ` | −0.23 | −0.46 |

The same logs show it in other ways too. In `s27armQ`, `s27wide90` and `s27occBoth` the cold launch ran that scene at a lower CPU clock (2,208 or 2,284 MHz, not 2,361) and missed 26 to 138 pictures, where the warm ones missed 0 to 3. A cold launch also holds 55–71 MiB more memory.

The right column rests on one or two launches a build, so it shows the size of the error and not the true gain. **No decision in `SPEED.md` has to change.** I went through every headset label it names, and with warm launches alone each one still points the same way. Only printed sizes are off: `s27partQ`, `s27memdeep`, `s27magpaired`, `s27hide` and the early submission.

**Fix.** Start with `-vkcache <a file for each APK>`, so that each app compiles once a label, or with `-vkwarm quest`, which makes the start wait. Write into `numbers.json` whether the file was taken. **Do this before timing anything else in this report**, and put a paragraph into `SPEED.md` on which figures had a cold base.

### 9.2 A trace's sum overstates the frame

[CONTINUATION.md:277](../../../docs/vr-port/vulkan/CONTINUATION.md#L277)

In 74 archived traces that can be lined up with the runtime's own App time, the traced frame is 0.56 ms longer in the median, and the excess grows with the number of stages. The gaps between stages are therefore mostly the tracer's cost and not the game's. Use `ovrgpuprofiler` for the number of tiles, the kinds of stages and their clocks. Take milliseconds from the App time or from `quest_ab.py`. A change that removes stages, such as [1.1](#11-below-full-scale-the-headset-draws-empty-tiles-and-loads-tiles-nobody-asked-for), would otherwise look better than it is.

### Also needed before the next round

- **A new set of traces and a new zone table.** The newest are from 27 December. Since then the player's own models are drawn before the world again (`45e982b86c`) and the body's depth pass is gone on headsets (`feb989e4ce`), so the shares of the models in a fight are upper bounds today. Trace a *live* fight as well: nobody has seen what baking the marks costs on a headset. And use the presets' foveation. The old traces ran at level 4, the presets have 3, which shades about 7 % fewer fragments.
- **Notes that lead astray.** [QUEST_OPTIMISATIONS.md:1984](../../../docs/vr-port/QUEST_OPTIMISATIONS.md#L1984), [QUEST_OPTIMISATIONS.md:2062](../../../docs/vr-port/QUEST_OPTIMISATIONS.md#L2062) and [QUEST_OPTIMISATIONS.md:2354](../../../docs/vr-port/QUEST_OPTIMISATIONS.md#L2354) say that the body's depth pass pays on the headset; [SPEED.md:397](../../../docs/vr-port/vulkan/SPEED.md#L397) measured the opposite. The hub's list at [CONTINUATION.md:312](../../../docs/vr-port/vulkan/CONTINUATION.md#L312) leaves out about 3 ms: the world's geometry, the finish, clears, stores, and 0.6 ms of compute work outside the passes. The comment at [vr_cvars.inc:865](../../../Quake/vr/vr_cvars.inc#L865) says that Standalone sets "Near Models First", and no preset does.
- **Three wrong labels in the profile's tables.** `near models` is in no table, so since `45e982b86c` the `alias` row looks 0.05–0.08 ms faster than it is ([vr_profile.cpp:203](../../../Quake/vr/vr_profile.cpp#L203), [vr_profile_systems.cpp:103](../../../Quake/vr/vr_profile_systems.cpp#L103), [profile_check.py:43](../../../Misc/quakevr/vulkan/profile_check.py#L43)). The grass's own work is booked under `shadow maps` when a light has shadows and under `scene` when none has: 0.11 ms in `ad_grendel`, up to 0.32 in the bench scenes ([vr_grass.cpp:7682](../../../Quake/vr/vr_grass.cpp#L7682)). Ropes and carved letters count as `ui/hud/menu`, 0.14 of its 0.24 ms in the hub ([vr_profile_systems.cpp:116](../../../Quake/vr/vr_profile_systems.cpp#L116)).
- **Two misleading GPU zones on the PC.** `effects` shows about 0.1 ms even where no effect is drawn, because the 4× MSAA picture is resolved at the end of that pass ([r_passes.c:368](../../../Quake/r_passes.c#L368)). The sun's full-screen blend has no zone at all ([r_passes.c:458](../../../Quake/r_passes.c#L458)).
- **Developer builds time uploads wrongly**, because the validity checker keeps a bit for every texel ([vk_check.c:271](../../../Quake/vk/vk_check.c#L271)). Use `-vknocheck` or a release.
- **The cable speeds the headset up, and pinning the clock doesn't stop that.** All 215 launches with a noted charger were on AC power. On a cable a Quest 3 may raise its clocks without changing the level it reports ([Meta's page](https://developers.meta.com/horizon/documentation/native/android/os-cpu-gpu-levels/)). Level 4 means 1,920 MHz on the CPU and 545 on the GPU, but in the logs it was 2,208 in 80 % of the seconds and 640 in 32 %. In the 122 launches pinned to 492 MHz, 31 % of the kernel's samples showed another clock. So the absolute figures are somewhat too good for a player without a cable, and pinned pairs may differ by up to 30 % in GPU speed. **Fix:** `adb shell setprop debug.crcs.disable_charging_boost 1` switches the boost off with the cable in. Set it beside the two levels in `clocks()` ([quest_ab.py:261](../../../Misc/quakevr/vulkan/quest_ab.py#L261)), put it back afterwards, and print the kernel's clock at the head of each report.
- **`CPU MHz` in the runtime's log is one core's clock**, and busy time doesn't follow it. [quest_ab.py:721](../../../Misc/quakevr/vulkan/quest_ab.py#L721) warns by it, and [SPEED.md:180](../../../docs/vr-port/vulkan/SPEED.md#L180) picks launches by it.
- **Two shader packs can be compared in one launch**, but the script has no option for it. Started with `-vkpack`, the game takes another pack while it runs (`vk_shaders <file>`, [gl_vidsdl.c:840](../../../Quake/gl_vidsdl.c#L840)). An option that pushes two packs and changes between them would serve every shader finding here, without the noise between launches. Wait a few seconds after each change, because the changed pipelines compile again.
- **`developer 1` costs 1.3–2 ms of CPU** where about 30 lines a frame complain about a missing frame of `ammo_shells0.mdl`. Don't compare such a run with one without.
- **Split screen** was last timed with OpenGL.

### The headset trials of 26 and 27 December

The project swapped shader packs inside running launches and traced the GPU, 72 scenes in one night, and wrote almost none of it down. The logs now lie in `F:/QVR-Work/cleanup-20261231/vulkan-onquest.zip`. These are the trials that say what the world's shader spends its time on. Quest 3, 492 MHz, the "Quest 3 (72 Hz)" preset, render stage of the eye pass, both eyes, in ms. Several figures are several launches. Two bases of one launch differ by 0.00–0.04, in `ad_magna` by 0.10, so read nothing into less than that.

| Taken out | Hub | A fight, frozen | `ad_magna` |
| --- | ---: | ---: | ---: |
| *nothing: the whole stage* | 5.42 | 5.85 | 3.88 |
| all models (a later launch: 5.41, 4.83, 3.79) | −0.84 | −1.39 | −2.15 |
| everything but texture × lightmap | −0.81 | −3.13 | −0.50 |
| the walk over live marks | −0.02 | −2.37 | −0.08 |
| the baked marks' layer | −0.02 · 0.00 | −0.58 | −0.08 |
| the brightness curve | −0.35 · −0.18 | −0.14 · −0.03 | |
| fog and the cap on the light | −0.29 · −0.34 | −0.28 | |
| fog alone | −0.13 | −0.11 | |
| the lightmap | −0.14 · −0.18 | −0.07 | −0.16 |
| the moving lights' lightmap | −0.18 | −0.08 | |
| the texture's glowing texels | −0.22 · −0.12 · −0.15 | −0.10 · 0.00 | |
| the specular block | −0.09 · −0.13 · −0.15 | +0.03 · +0.02 | |
| the normal's spread | −0.08 · −0.09 | −0.01 | −0.02 |
| the look of carved insides | −0.03 · −0.09 · −0.14 | −0.02 · +0.03 | |
| the shine of blood | −0.03 | −0.03 | −0.02 |
| the walk over carved pieces | 0.00 | −0.02 | −0.07 |

The largest number in it isn't an open cost. The fight was frozen while its blood was still live; blood bakes after a quarter of a second or once it has finished growing ([vr_decals.cpp:2970–2976](../../../Quake/vr/vr_decals.cpp#L2970-L2976)). [PERM_DECALS.md:73](../../../docs/vr-port/PERM_DECALS.md#L73) and a comment at [vr_decals.cpp:2907](../../../Quake/vr/vr_decals.cpp#L2907) still say eight seconds.

The table belongs in [SPEED.md](../../../docs/vr-port/vulkan/SPEED.md), so that the next person doesn't have to dig for it.

## Your call

These change what the player sees or what the project promises, so I only describe them. Flat-lit monsters and the compositor's sharpening are the cheapest to look at.

| Question | What it would give | What it costs |
| --- | --- | --- |
| **"Monsters lit flat" as a setting?** One light a monster instead of one a pixel. | 1.7–2.2 ms with grunts filling the view (OpenGL ES, the old headset build) | Muzzle flashes and torches no longer shape a monster. It needs no shader of its own: `goreFlat` ([vr_render.cpp:553](../../../Quake/vr/vr_render.cpp#L553)) already does it for wounded ones. |
| **Antialiasing on the headset, now that the finish happens in the tile?** 2× and 4× were ruled out by OpenGL numbers, "about 100 ms". Nobody has timed them in the Vulkan tile path, because more than one sample leaves that path ([r_passes.c:648](../../../Quake/r_passes.c#L648), [vr_stereo.cpp:1339](../../../Quake/vr/vr_stereo.cpp#L1339)). | Clean edges. By the project's own probes 2× costs about 15 % more GPU time inside the tile, 4× about 40 % ([PROBES.md:20](../../../docs/vr-port/vulkan/PROBES.md#L20)). | The largest experiment in this table: resolve into a tile-only image, let the finish read that, and add the warm lines. |
| **Sharpening by the headset's compositor?** `XR_FB_composition_layer_settings` is offered and unused ([QUEST_OPTIMISATIONS.md:770](../../../docs/vr-port/QUEST_OPTIMISATIONS.md#L770)). | A crisper picture at scale 0.55–0.75, where a headset spends its hard moments | About 15 lines, and GPU time that nobody has measured |
| **Smaller pictures for the text boards?** Four texels a font pixel instead of more. | 199 → 56 MiB in `vrtutorial` | Slightly softer letters close up |
| **The menu in the direct tile path near scale 1?** | About 1.3 ms and 38 MB while a menu is open ([1.12](#112-smaller-ones)) | A slightly softer menu |
| **R11G11B10F for the flat game's scene,** as the eyes have it? | 41 MB at 1080p, 166 MB at 4K; time next to nothing | Coarser steps in bright smooth areas, blue most of all |
| **Ultra's particles at full size, as its table says?** The row ([vr_preset_tables.cpp:87](../../../Quake/vr/vr_preset_tables.cpp#L87)) switches off a half size that retro particles, on by default, don't ask for ([vr_particles.cpp:3116](../../../Quake/vr/vr_particles.cpp#L3116)). So Ultra draws thick smoke at half size, like High. | The promise kept, with `vr_particle_retro_halfres 0` beside it. Or one row less, and with it the full-size path in reverse order, which no shipped setting reaches: about 200 lines, five settings, ten warm pipelines. | Kept: thick smoke costs several times as much. Deleted: whoever switches half size and MSAA off by hand pays 3.2 instead of 1.4 ms in the thickest smoke. |
| **macOS and MinGW**: drop the promise or build them with CMake? ([7.2](#72-delete-the-makefiles-or-build-those-platforms-with-cmake)) | 848 lines less, or two platforms that really build | |

## What is left of the audit of 29 December

I went through [that audit](RENDERER_AUDIT_2026-12-29.md) item by item in today's code. Its failures (1.1 to 1.8) and correctness findings (2.1 to 2.11) are mended, some confirmed by tests and some only by reading. This is the rest:

| Item | State now | Here |
| --- | --- | --- |
| 1.4 twelve images a frame in three-player split screen | mended; the look's own copy is still asked for when nothing reads it | [4.8](#48-smaller-ones) |
| 1.7 pipelines compiled at first use | they no longer wait behind the queue; about 60 are still missing from the list | [5.2](#52-pipelines-that-a-player-can-reach-but-the-list-doesnt-have) |
| 1.8 DLSS stalls at shutdown | the stall came from the test's sandbox, not from the game | |
| 2.9 frame generation discards its output | mended; a second set of images is left for a test | [4.8](#48-smaller-ones) |
| 3.3 shadow geometry copied by the CPU | done for the lights' world casters; posed, swinging and multi-surface models and brush models still go through the CPU | [4.3](#43-shadow-casters-go-through-the-whole-model-path-again-for-every-light) |
| 3.4 prefix work in the mobile array merger | done, but the copy now runs on 8 lanes instead of 64 | [1.4](#14-the-index-merge-of-29-december-copies-with-8-lanes-where-it-had-64) |
| 3.5 culling before the translucency pass | done for models and light clusters; the world's teleporter faces still open the pass | [4.7](#47-one-teleporter-anywhere-in-the-map-opens-the-translucency-pass-in-every-view) |
| 3.7 experiments | two of them are findings here | [4.1](#41-draw-both-eyes-in-one-pass), [2.1](#21-the-main-thread-waits-for-the-headsets-runtime-at-the-end-of-the-eyes) |
| 4 deletion candidates | none of the eight has gone | [7.6](#76-functions-fields-and-hooks-that-nothing-uses), [6.6](#66-delete-the-programs-that-nothing-draws) |
| 4 one external image contract, one frame output plan | partly there | |
| 4 separate results from availability, match lifetime to representation | open; no cost found, tidiness only | |

## Turned down

These came up, some of them more than once, and don't hold. They are listed so that nobody has to look into them again.

- **More threads.** The models' set-up on the job threads was measured slower on the Quest and even on the PC. Moving more of the shadow casters' lists there has the same shape.
- **Compute.** Skinning once into a buffer: the vertex shader cut down to nothing gave 0.1 of 1.6 ms. The light clusters cost 0.002 ms on the PC.
- **Vulkan plumbing.** Merged or narrower barriers: all gaps between passes together are at most 0.07 ms on the PC. Sending only the changed push constants: 18 ns a draw. Real descriptor sets on the PC: slower than pushing. Pushed ones on the Quest: slower than written. Pipeline binaries work and gain nothing. The Quest's driver has neither pipeline libraries nor extended dynamic state 3.
- **The warm list by kind of pass** ([6.7](#67-the-warm-list-by-kind-of-pass-not-now)), and a core that remembers which handle asked for an image: the right eye borrows the left eye's handles.
- **The world's positions in a buffer of their own.** The headset's counters invite it: while the GPU sorts triangles into tiles it waits for vertex data 73–86 % of the time, and a world vertex is 68 bytes. The project built it and got 0.75 ms with it and without ([CONTINUATION.md:306](../../../docs/vr-port/vulkan/CONTINUATION.md#L306)). What that stage costs is the number of triangles.
- **Smaller formats.** 16-bit shadow atlases: depth is stored as 1/distance, so one step would be 15 units at 1,000. Depth without stencil: five things need the stencil. R16F distances: a few microseconds.
- **Conservative depth for parallax.** The project timed it: NVIDIA's driver shades every pixel of such a shader whatever it declares ([parallax_depth_out.glsl:7](../../../Quake/shaders/common/parallax_depth_out.glsl#L7)).
- **Texture arrays.** Every texture into an array layer by default saves binds the renderer no longer makes.
- **Particles.** Weighted translucency, depth sorting and quarter size were all decided in [PARTICLES.md](../../../docs/vr-port/PARTICLES.md).
- **Haze.** A half-size copy, a copy for each volume and an offset buffer were each tried or change what is drawn after it.
- **Unseen armed monsters posed less often.** In single player their shots leave along the drawn weapon, so the line of fire would lag by up to five frames.
- **A mask of the tiles with grass** for the bend map. Its texels aren't what costs, waking the threads is ([4.2](#42-the-grass-wakes-31-threads-for-a-job-that-needs-a-few)).
- **Things already cached.** Menu panels, text boards, ammo screens, the hologram and the visor are only drawn again when they change. The wrist gadget is the exception ([1.5](#15-the-wrist-gadgets-screen-is-drawn-again-every-frame)).
- **PC shader forms.** `vr_gl_pc_forms` gained nothing at the default look. The driver keeps the same number of registers for every cut but whole features.
- **Pack without its test programs.** `--ship` for the PC would save little, and the programs are kept on purpose.
- **Keeping the driver's cache when the pack changes.** Between two releases only 1 % of the shaders' code stays the same, so a player gains nothing.
- **Predicting GPU time from the scale instead of its square** ([vr_dynres.cpp:371](../../../Quake/vr/vr_dynres.cpp#L371)). The square is wrong on a headset, where nearly half of the time doesn't depend on the pixels. But replaying the controller over the recordings with the better law gives 0.7 % more pixels for 45 % more changes of scale. Only the comment at [vr_dynres.hpp:15](../../../Quake/vr/vr_dynres.hpp#L15) needs mending.
- **Skipping hidden smoke in the half-size particles**, as the full-size path does: 0.2–0.28 ms, but only with more than ten views of thick smoke over each other. The stress scenes make that, play reaches 1 to 7.5.
- **A coarser rate for the sun's shafts at the edge of the view**: 0.03 ms once [4.5](#45-the-suns-shafts-read-the-same-cells-over-and-over-and-dust-that-is-too-faint-to-show) is in, and nothing with 4× MSAA.
- **Steps of dynamic resolution that follow the headset's tiles.** They would tie the scale to a grid that the driver picks by size and content, and may change with an update. Rounding the width ([1.1](#11-below-full-scale-the-headset-draws-empty-tiles-and-loads-tiles-nobody-asked-for)) gets most of it.
- **A texture of 1024 for the baked marks on a headset.** It needs three layers for what 2048 holds in one, and each layer is baked by itself.

## How this was done, and what it doesn't cover

**Reading.** Eighteen reviewers, all of them instances of Claude, each took a part of the renderer, read it in a copy of `0b07866a3c` and listed what they found. Others then tried to refute every finding against the code, the history and the project's own logs. Of the 133 claims they went through, 44 held as they were written. The other 89 held only after a correction, mostly to the size of the gain or to the way of mending it, and what stands here is the corrected form. None fell completely; what the reviewers had dropped themselves is, in part, under [Turned down](#turned-down). Three findings came up only during those checks, and nobody but me went over them: [2.2](#22-the-compilers-profile-is-one-day-older-than-the-vulkan-renderer), [7.2](#72-delete-the-makefiles-or-build-those-platforms-with-cmake) and [7.5](#75-two-source-checks-of-every-build-look-at-nothing). I also read the cited code of the findings in the table at the top myself.

**The full records** are in `scratch/vulkan_review`, which isn't in git. `all-checks.md` has every claim with its check, what a change would break and how to measure it, indexed by the numbers used here. `remarks.md` has the smaller remarks and all the ideas that were dropped, with the reasons.

| Part | Read whole | In part | Not read |
| --- | --- | --- | --- |
| `Quake/vk` (40 files, 22,800 lines) | 30 files, 15,300 lines | 2 | 8, all self-tests |
| `Quake/r_*`, `gl_*`, `image.c` (29 files, 27,700 lines) | 18 files, 17,000 lines | 5 | 6, headers and picture files, 1,600 lines |
| `Quake/shaders` (238 files, 16,200 lines) | 179 files, 13,000 lines | | 59: vendor code (FidelityFX, NIS), test programs, includes of a dozen lines |
| `Quake/vr` and `Quake/vr/iw`, the files that draw | 137 files, 80,800 lines | 95 | 98 files that touch the renderer were read only where they draw |

**Counting.** I built both shader packs and the driver's own statistics for single programs, compiled cut-down variants of the shaders, replayed the pipeline loader, the memory allocator and the index merge outside the game, walked the maps' files, and read the project's archives of logs and traces.

**Not done.** No game was started, no test suite was run, nothing was timed on a GPU or a headset, and no source file was changed. Every figure in milliseconds is therefore one of three things: a number from the project's own logs, one worked out from counts, or an estimate, and the text says which. Treat the order of the list as more reliable than the figures in it.

**Blind spots**

- **AMD, Intel, and cards with one queue.** Every PC figure is from one RTX 4090.
- **The Quest 2 and Pro.** Nothing here was checked on a Quest 2; the Pro stands in for it, and only in the project's probes. Both still use the runtime's density map, so what is said of the Quest 3's tiles doesn't carry over.
- **Split screen with two to four players** was read but has never been timed with Vulkan.
- **Frames after 27 December on a headset.** No trace or zone table is newer.
- **A headset without its cable.** Every launch in the logs was on AC power, where the clocks run higher.
