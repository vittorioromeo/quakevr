# Map: tests, golden images, speed, validation

How the Vulkan renderer is proven the same as the GL one and faster. Tree `C:/OHWorkspace/qvr-agents/vulkan`, commit `3bc1854e2a`
(2026-12-25). KIT = `C:/OHWorkspace/qvr-kit`, M = `Misc/quakevr`. Paths without a root are in the tree; V = `Quake/vr`.
Section 9 says what was not read. Readback sites in play: MAP_VR_PASSES.md section 7, MAP_GL_API.md section 11; not repeated here.

## 1. In short

| Thing | State |
|---|---|
| Golden images | **Made and working**: `M/vulkan/golden.py` + `golden_scenes.py`, 64 scenes, 253 pictures, about 105 s with 3 games. GL set: `KIT/bases/vulkan_golden/gl/`, its repeat `gl_b/`, the ES profile's `gles/` |
| GL against itself | 97 pictures bit-identical, 138 steady (at most 0.017% of the pixels over 8/255), 18 unstable, for known causes (section 3.1) |
| Tolerance | Calibrated on a second implementation we have: desktop GL against the ES profile, 136 pictures of 33 like-for-like scenes: at most 0.38% over 8/255, 0.13% with one pixel of slack, PSNR at least 44.6. Limits set: 0.2% with slack, PSNR 38 |
| Speed | `bench.sh` + `ab_trees.py` do it but know no renderer: they need a variant option (section 5). No GL baseline taken now (other work on the PC) |
| Validation layer | Works by environment variables alone, checked with `vulkaninfoSDK` (section 6) |
| lavapipe | Installed in WSL (`vulkan-swrast` 26.2.5), with the validation layer 1.4.363 (section 6.4) |

## 2. The test machinery and what it assumes of GL

### 2.1 Runners

| Script | What | For Vulkan |
|---|---|---|
| `KIT/run.sh` | One game, mock headset, hidden window. **Drawn or undrawn** l.21-38: callers under `/Misc/` or named `*_test.sh` are drawn; typed and scratch callers get `-NoDraw` unless `-Draw`, `-Out` or matching arguments. Lanes l.45-61 (a private game folder each, `QVR_LANE=k`). `--exclusive`, `--lto` use `build/win-release-lto` l.79-94 | `-ExtraArgs "-vulkan"` and the caller's environment reach the game (run.ps1 l.263-329) |
| `KIT/run.ps1` | Command line l.263-264 (`-window -width 960 -height 540 ... -nosound`); `waitN` l.227-232; preamble l.233-248 | **Cuts everything before `execing autoexec.cfg` out of what it prints** (l.412-416): device creation and start-up validation messages are only in `<base>.laneN/qconsole.log`. A Vulkan verdict must read that file (golden.py does) |
| `KIT/slots.sh` | 16 games at most on the PC, 4 while the author's game runs; exclusive claim up to 420 s | as is |
| `KIT/check.py` | The gate of a landing: at most 8 tests of 90 s, smoke run of e1m1, about 6 min | one Vulkan smoke run more while both renderers live |
| `KIT/scratch/refactor/run_baseline.py` (+ .sh) | Everything: suite (50 rows, `Misc/release/run_test_suite.py:43-93`), agrunt (batched), console, scripts, eval, bench. `--jobs` up to 8, one full suite at a time | **Its result cache does not know the renderer**: `input_hash` l.596-622 hashes the exe, `progs.dat`, `run.ps1`, `QC quakevr Misc maps`; a renderer chosen by argument, cvar or variable is not in it, so a Vulkan run would take GL's PASS rows and the reverse. Put the renderer into the hash first |
| `KIT/nightly.sh`, `final_fast.sh` | Night: final_fast in tree beta12, quest_build, quest_visit, syntax_check, report. final_fast about 25 min | a second pass with the other renderer, or only the drawn cases |
| `M/testbatch/` | Many cases in one game | as is |

**Drawn or undrawn.** Console and agrunt cases run undrawn (`vr_mock_fast 2`: `VR_SkipScreen`; run_baseline.py l.832), suite and
scripts cases drawn (l.534) but for the parts marked undrawn l.363-396. Undrawn still creates the context, all textures, buffers and
programs, and still runs CPU culling: a Vulkan build must pass the undrawn cases with a device but no submissions of the view, which is
the cheapest first milestone (device, uploads, no pass).

### 2.2 The mock headset (`V/vr_backend_mock.cpp`)

| Piece | Where | For Vulkan |
|---|---|---|
| Eye "swapchain" images | l.2477-2500: two GL textures by `gfx::createTexture`, `vr_mock_eye_size` square (default 1024, vr_cvars.inc:990) | two `VkImage`, optionally one with 2 layers (the multiview path); layouts as OpenXR hands them over (COLOR_ATTACHMENT_OPTIMAL), so that the real back end meets no new state |
| Brightness probe | l.1867-1883: FBO + `glReadPixels` on a grid | copy to a host buffer |
| Pace, submit counter | l.2118; `vr_mock_submits` l.2566 | as is |
| No window, thinned swaps, unpaced | `VR_NoWindow`, `VR_SkipSwap`, `VR_Unpaced`: vr_main.cpp:3510, 3682, 3691, 3726; gl_vidsdl.c:102, 684, 1772, 1791 | the hidden SDL window needs `SDL_WINDOW_VULKAN`, a surface and a swapchain; a hidden or minimised window may report extent 0x0 or block in acquire. Tests should render to our own window image and need no surface at all |

### 2.3 Pictures out of the game

| Command | Where | What it reads | For Vulkan |
|---|---|---|---|
| `vr_eyeshot 1`, `2`, `3` | vr_tonemap.cpp:266-326 (cvar 3157); 3: vr_stereo.cpp:2463-2467 | the finished eye, RGBA8, bottom row first; 2 also the float scene `.pfm` l.300-311; 3 with the UI | record a copy after the eye's last pass, wait on that frame's fence, write. **Same file names, same row order, same "Wrote eyeshots/..." line**: every script finds pictures by that line |
| `screenshot` | gl_screen.c:836, 1969-2093 -> `VID_ReadLastFrame` iw/gl_vidsdl_loading.c:59-76 | `glReadBuffer(GL_FRONT)`: the frame **already shown** | a presented swapchain image may not be read: keep our own window image and copy it (HUD, menus, ImGui, HDR's SDR view included) |
| `imagehash` | iw/gl_texmgr_imagehash.c:12-60 | FNV-1a of every texture's level 0 as RGBA8 | copy to a buffer; BC textures must be decoded the way `glGetTexImage` did or hashed as blocks on both sides. The best test of the upload path: 1 line to compare |
| `imagedump` | gl_texmgr.c:558-605 | every texture to a file | same |
| `vr_envmap_dump` | vr_envmap.cpp:1152 | the reflections' cube | same |

### 2.4 Tests inside the engine that touch GL (commands; the file holds the readback or the GL state)

| Subject | Commands (file:line of the registration) |
|---|---|
| GL itself, **to retire or rewrite** | `vr_gles_report`, `vr_gles_readback_test`, `vr_rendertarget_test`, `vr_glsafe_judge_test`, `vr_gl_sync_report`, `vr_gl_get_report` (vr_glsafe.cpp:2001-2006); `vr_multiview_check` (vr_stereo_single.cpp:558: every program's multiview twin builds; becomes "every SPIR-V variant passes spirv-val and makes a pipeline"); `vr_tracy_test_gl_reset` (vr_tracy.cpp:465) |
| Raw GL inside a test | vr_shotframe_test.cpp (13 GL lines: clear + scissor stamps in framebuffer 0, read inside and between frames); vr_eyecheck.cpp (24 GL lines; l.244 read rows, l.621-622 commands: the black-eyes ladder of the Quest 2, `vr_eyecheck_test live <n>` paints eyes black); vr_wounds_diag.cpp (21 GL lines, l.86, 147, 151, 674, 916; commands l.1367-1377) |
| Interop, goes with the D3D bridge | `vr_d3dbridge_check`, `vr_d3dbridge_fencetest` (vr_d3dbridge.cpp:2405, 2454), `vr_dlss_probe`, `vr_dlss_test` (vr_dlss.cpp:843, 848), `vr_dlssfg_bench`, `_shot`, `_test` (vr_dlssfg.cpp:1139-1152), `vr_flathdr_test` (vr_flathdr.cpp:983) |
| Pixels read and judged in the engine | `vr_seat_render_test` (vr_seatrender.cpp:1676; pixels by iw/gl_screen_seattiles.c:252-273), `vr_seat_view_test` (vr_seatview.cpp:621), `vr_shadow_layered_check`, `vr_light_probe` (vr_lighting.cpp:3996-3997), `vr_spacewarp_check` (vr_spacewarp.cpp:656; reads colour **and depth**), `vr_portals_shot` (vr_portals_view.cpp:1617; colour and depth), `vr_temporal_attachcheck` (vr_temporal.cpp:1056), `vr_textweaks_test` (vr_textweaks_test.cpp:621), `vr_grass_carve_check`, `_burn_verify`, `_bend_verify` (vr_grass.cpp:6995-7034), `vr_gl_world_dlmap_probe`, `_verify` (vr_dlightmap.cpp:1541-1542), `vr_worldui_dump`, 8 `vr_worldui*_test`, `vr_runpanel_test`, `vr_calroom_test` (vr_worldui.cpp:6476-6489), `vr_gadget_screen_dump` (vr_gadget.cpp:1711), `vr_wounds_dump` (vr_wounds_diag.cpp:1376) |
| Only trigger pictures | 108 C++ files under Quake queue `screenshot` or `vr_eyeshot` (276 places): no GL in them |

All need one helper: `readImage(image, layer, rect) -> bytes`, blocking (submit what is recorded, wait, map), allowed **in the middle of a
frame**. In Vulkan that means ending the current render pass and command buffer; say so in the helper's contract.

### 2.5 Scripts (by `scratch/golden_tools_scan.py`: 1117 scripts under Misc read by pattern, not by eye)

| Class | Count | Which |
|---|---|---|
| Know GL or ES by name | 19 real (31 by pattern; the other 12 say "OpenGL" of a normal map's green channel, a header guard, a texture filter) | `boundary_symbols.py`, `module_policy_test.py` (opengl32 as an allowed import), `gles_audit.py`, `gles_render_check.py`, `gles_render_test.sh`, `glchip_test.sh`, `stereo_single_es_test.sh`, `questcrash_preset_test.sh`, `geomodbatch_test.sh`, `marksplit_test.sh`, `marksplit_check.py`, `brushgrow_test.sh`, `gate_pictures_test.py`, `darkflash_test.sh`, `dlmapviews_test.sh`, `dlmapviews_check.py`, `includes/gen_q_glapi.py`, `xr_runtime_test.sh` (GL_RGBA8, GL_SRGB8_ALPHA8 as swapchain formats), `selfchecks_test.sh` |
| Take pictures and judge them, or are tests that take some | 100 | `*_test.sh`, `*_check.py`; they compare GL with GL, so they hold for Vulkan if the renderer is the same for both sides. Tolerances were set on GL |
| Pictures for eyes or helpers | 11 | `*_shots.sh`, ... |
| Compare texture hashes | 1 (`gles_render_test.sh`) | |
| Drive a GL-bound command without naming GL | at least 11 | `dlss_test.sh`, `dlssfg_test.sh`, `dlssrows_test.sh`, `d3dfail_test.sh`, `flathdr_test.sh`, `spacewarp_test.sh`, `shotframe_test.sh`, `taa_attach_test.sh`, `stereo_targets_test.sh`, `xr_session_test.sh`, `bench/qvrprof.sh` |

Prior art for "renderer against renderer": `gles_render_test.sh` + `gles_render_check.py` (limits: less than 2% of the pixels moved by more than 60 of
765, mean under 3 a channel, equal texture hashes, pictures not black); golden.py is stricter and covers all features.
In Tools: `qvr_checks` family `canonical`, check `gl-program-no-twin` (`M/canonical_allowlist.txt`; CODE_STYLE.md:322-327). New rule wanted: no `gl*` call
and no `VK_` name outside the back end's files.

### 2.6 Linux

| Script | What | For Vulkan |
|---|---|---|
| `KIT/linux/wsl_build.sh`, `linux_wsl.sh <name> [frames]` | Build in WSL `archlinux`, run under Monado; `QVR_WSL_MODE=mock`: e1m1 screenshot, about 2 min | build links no Vulkan (loader by SDL or volk) |
| `KIT/linux/wsl_run.sh <name> <label> "<cmds>" [args]` | Xvfb, `LIBGL_ALWAYS_SOFTWARE=1 GALLIUM_DRIVER=llvmpipe`, 7-8 fps; `QVR_RUN_ENV` for more variables | lavapipe: `VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json`; Xvfb surface by `VK_KHR_xcb_surface` or no surface |
| `Misc/linux/linuxcheck.sh` | build only | as is |

LINUX.md:281: Proton refuses the Win32 GL binding; Vulkan removes that. SteamVR on Linux has no EGL binding; same. Monado's compositor
already runs on lavapipe there, so **XR_KHR_vulkan_enable2 can be tested without a headset in WSL**: a new test nothing else gives.

### 2.7 Quest

| Script | What | For Vulkan |
|---|---|---|
| `KIT/quest_build.sh [ref]` | tree perf4, PC build + `Android/release_apk.sh build`; exit 4: perf4 dirty | manifest: `android.hardware.vulkan.version`; the validation layer's arm64 .so in a debug APK's `lib/arm64-v8a` (`F:/QuakeVRDev/vulkan-validation-android/1.4.370.0/android-binaries-1.4.370.0/arm64-v8a/libVkLayer_khronos_validation.so`, 27 MB; not tried on the headset yet) |
| `KIT/quest_visit.sh` | about 10 min: lock, `adb install -r`, data sync, `quest_smoke.py` | smoke with `-vulkan` too |
| `KIT/quest_lock.sh` | one user of the headset | as is |
| `Android/README.md` | arguments by `am start --es args`; `adb logcat -s QuakeVR SDL VrApi` (FPS, GPU level); unworn it sleeps after about 15 s | `adb shell setprop debug.vulkan.layers VK_LAYER_KHRONOS_validation` or `VK_EXT_layer_settings` |
| PC stand-ins | `QVR_GLES_COMPAT=1` (`-glescompat`), `stereo_single_es_test.sh`, `questcrash_preset_test.sh` | see section 8, "no stand-in for the mobile path" |

## 3. The golden set

`python Misc/quakevr/vulkan/golden.py list | record | stability | compare | sheet` (its docstring). Pictures: `KIT/bases/vulkan_golden/<label>/<scene>__<shot>[_L|_R].png`,
`meta.json` (commit, exe hash, arguments, renderer line per scene), `logs/<scene>.log`.

```
golden.py record --label vk --extra-args "-vulkan" --expect "VK_DEVICE:"    # --expect: a line the log must have, or the scene is a problem
golden.py compare gl vk                    # exit 1 on a difference; <root>/diff_gl_vk/<picture>.png = gl | vk | difference x8; report.txt
golden.py record --label vk --single                                        # both eyes in one pass, held against the same reference
golden.py record --tree vkref --label ref_d4 --flat --files Quake/vk/ported.txt r_part.c   # the reference with only these files drawing
golden.py sources ref_a [--flat]           # which files draw in each scene
golden.py record --label vk_low --pre "vr_standalone_preset 0" ...           # any set under a preset, against gl_low made the same way
```

**Every scene fixed:** `vr_fixed_frames 1` (run.ps1), `sv_random_seed 1`, `vr_particle_seed 1`, `vr_dither 0`, `vr_dynres 0`, `vr_foveated 0`,
`con_notifytime 0`, `vr_tips 0`, `vr_gate_picture off`, eyes 1024 square, window 960x540; a scene about one of these turns it on itself. Games at once: up to 4
(lanes 41-44). A scene takes 3.5 to 10 s, most of it start-up.

| Group | Scenes (pictures) | Exercises |
|---|---|---|
| World | world_e1m1 (6), world_e4m7 (2), world_qrp (8), world_depthwrite (2), world_debug (8), world_e1m2 (2) | lightmaps, styles, indirect draws, normal maps, parallax, retro textures, `gl_FragDepth`, lines (r_showtris), alpha-tested |
| Sky, weather, fog | sky_scroll (2), sky_hub (4), lightning (2), fog (4) | both skies, vista, rain, wet ground, bolts, fog |
| Liquids | water (6), water_under (4), water_splash (4), water_plain (2), lava (6) | refraction copy, reflections, foam, caustics, OIT on and off, ripples, haze |
| Models | alias_lineup (6), alias_items (2), hands_body (6), armed (2) | skinning, instancing, baked and screen AO, attachments, brush models, UI pass |
| Sprites, fire, particles | particles (6), particles_classic (4), explosion (6), torches (2), firefields (2), beam (4), ropes (2) | blend modes, soft particles, sprites, haze, held gun's reflections and ammo screen |
| Marks, gore | decals (6), gore (6), wounds (4) | carving (stencil or depth), wound masks, blood |
| Light | lights (4), flashlight (4), maplights (6), notrelit (2), ambient (8) | shadow atlases, layered cube rendering, clusters, spot light, relit maps, shafts, webs, moss |
| Grass, trees | grass (4), hub_trees (6) | compute or streamed blades, impostors |
| Portals | portal (4), portal_loop (4), hub_gate (2) | views to texture, recursion, shimmer, five views read back |
| Post | post_tone (10, 4 with float scenes), post_dither (2), taa (4), upscale (8), msaa (8), bullettime (4), softemu (6), foveated (4), hidden_area (2), stereo_single (4) | R11G11B10F, RGBA16F, RGB10A2 scenes, bloom, grade, FSR 1, NIS, resolve, sample shading, alpha to coverage, palette look, shading rate, multiview |
| VR windows | mirror (2), menu_vr (6), console_vr (2), panels3d (2) | mirror, spectator camera, 3D panels, keyboard |
| Flat | flat_e1m1 (4), flat_boot (2), flat_menus (4), flat_menuclip (2), flat_console (1), flat_water (2), flat_beam (2), flat_aa (3), flat_hdr (1), flat_imgui (2), flat_split (2), flat_retro (2) | visor, HUDs, gamma, 2D menus, console, r_waterwarp 1 and 2, laser, flat TAA, scaling, forced HDR, ImGui, four seats, r_scale |

**Not covered** (needs its own check): DLSS and frame generation, spacewarp (needs an XR runtime), real HDR output, video capture, loading screens,
map changes in mid-air, window resize, seats in VR + flat together (`vr_seatmixed_test`), the AD, Hipnotic and Rogue maps.

### 3.1 How repeatable GL is (two runs, picture by picture; `stability.json`)

97 of 253 pictures bit-identical, 138 steady (at most 0.05% of the pixels over 8/255; worst 0.017%, worst PSNR 58), 18 unstable:

| Unstable | Over 8/255 (with a pixel of slack), PSNR | Cause |
|---|---|---|
| gore cut, falling, lying | 0.2%, 4.9%, 6.9% (0.1, 3.5, 5.7), 47, 30, 25 | the ragdolls lie otherwise from run to run |
| firefields | 8.1% (5.7), 31 | flames on burning monsters and a thrown crate |
| wounds, burning | 0.2%, 0.9% (0.2, 0.7), 44, 34 | falling blood drops |
| beam bolt | 0.4% (0.25), 45 | the light round a shocked body flickers |
| hub_gate | 0.3% (0.3), 45 | the still is read back, packed and loaded on jobs: how far it has faded in depends on the clock |
| console_vr (some runs), flat_boot fading | 6.0%, 0.07% (3.2, 0.04), 24, 47 | start-up times printed in the console (flat_console clears it and lists some cvars) |

Everything else repeats: TAA, water, rain, grass, trees, torches, FSR, NIS, MSAA, portals, single-pass stereo, split screen, menus.
**A trap found:** the hub's gate shows a still from the disk cache (vr_gatepicture.cpp:880) if any earlier run in that folder made it: 0.6% of a picture. It is off in
every scene now (`vr_gate_picture off`), taken anew in hub_gate. The same trap waits for a Vulkan pipeline or picture cache shared with GL's runs.
`compare` allows an unstable picture 1.5 times its own noise, so gore and fire are only roughly judged: look at them.

### 3.2 GL against another implementation: the ES profile

`gles/`: `QVR_GLES_COMPAT=1 QVR_GLES_CLIP_CONTROL=1 QVR_SHADERS_ASYNC=1`, same GPU. 196 of 253 pass, 57 fail (`KIT/bases/vulkan_golden/diff_gl_gles/`: side by sides and report.txt).
What fails is not noise; most is a feature that the profile cuts (by the look of the difference pictures, not traced in the code): wet ground and ground reflections (world_e1m2, sky_hub, lightning), grass's and
trees' light (grass, hub_trees), shading-rate rings (foveated), sample shading (msaa samples), MSAA with single-pass stereo (stereo_single), menu texture filtering
(menu_vr 6.6%), NIS, thick lines (world_debug tris: white picture), palette rounding (softemu 1.2%); not looked into: world_e4m7 0.9%, fog on the sky 1.0%. upscale bilinear writes another picture size (614).
**So the ES profile is not a stand-in for a Vulkan Quest build's parity; compare Vulkan mobile with GL desktop under the Quest preset, and list what differs by design.**
Like-for-like scenes: at most 0.38% over 8/255 (world_qrp without normal maps, water_plain), 0.13% with slack, float scene 0.03% of pixels off by 5%.
A Vulkan renderer with the same shaders and the same formats should do as well or better; more than that is a bug until explained.

### 3.3 Where Vulkan will differ first, and which scene shows it

| Difference | Scenes |
|---|---|
| Y flip in a pass that samples `gl_FragCoord` or blits | water (refraction), explosion (haze), post_*, flat_retro, portal |
| Clip z 0..1, reversed Z, depth bias units (`glPolygonOffset` r and units mean other sizes on D32F) | lights, maplights, flashlight, decals |
| Provoking vertex (last in GL, first in Vulkan) | world_debug fullbright, any `flat` varying: alias_items |
| sRGB views, blend in linear | menu_vr, flat_menus |
| Descriptor or push-constant state left over from another draw | the scene after it in the pass: alias_items, armed |
| Missing barrier | grass, water, taa (flicker: record twice and use `stability`) |

## 4. Gates for the porting work

1. `golden.py record --label vk_N --only <the group>` after each piece, `compare gl vk_N`: every ported feature's scenes pass before the next piece.
2. Whole set at every landing: under 2 min, 0 failures, 0 validation messages; GL set re-recorded on any commit that changes the picture on purpose
   (label `gl`, old one copied to `gl_<commit>`; nothing is deleted).
3. The suite with both renderers, cache split first (2.1).
4. When GL goes: the `gl` set stays as the reference; the GL tests of 2.4 row 1 go with it.

## 5. Speed

### 5.1 What there is

| Piece | Facts |
|---|---|
| `KIT/bench.sh` | l.6-46 options; LTO exe if present l.59-62; timeout `150+(FRAMES+3000)/HZ` s; results `KIT/benchresults/<label>/<scenario>/r<k>.json`, `summary.md`; **passes no `-ExtraArgs`** (l.90) |
| `M/bench/qvrbench.py` | scenarios: group `core` 13 (idle_e1m1, idle_range, teleporter_start, teleporter_loop_r2, combat_48, props_500_active, ragdolls_32_active, particles_dense, decals_1024_stream, gore_slash_32, lights_32, load_e1m1, combined), `all`, `gpu` (120 Hz, 2688x2784 an eye), flat groups, loading |
| `M/bench/ab_trees.py` | `--label --scenarios --trees old,new --reps --frames --hz --eye --quiet`: interleaves trees per scenario and repeat, waits for a quiet CPU, `run.sh --exclusive -RealTime`, then `bench.sh compare` (threshold 5% and 0.05 ms) |
| JSON (`V/vr_bench.cpp`) | `frame.{frame_ms, host_ms, cpu_busy_ms, gpu_eyes_ms, gpu_3d_ms, draw_calls, heap_allocs, main_mcycles, pose_to_submit_ms, hitches}` each n, avg, p50, p95, p99, max; `cpu_phase_ms`, `gpu_phase_ms` per pass; `gl_renderer` l.501 |
| GPU times | timer queries: `GL_QueryCounterFunc` (vr_profile_client.cpp:425-437), first 6 frames dropped. Nine other files use queries of their own: vr_tracy.cpp:293-297, iw/gl_rmain_zoned.c:56, 72, vr_lighting.cpp:2409-2417, 2772, 3004, vr_rain.cpp:278, 398, vr_flathdr.cpp:153, 161, vr_dlssfg.cpp:602, vr_d3dbridge.cpp:2222-2224, vr_amb_moss.cpp:1453, vr_grass.cpp:7588 |
| Other tools | `vr_gl_sync_count` (vr_cvars.inc:2849) counts the calls that make the CPU wait; `qvrprof.sh` (Nsight, VTune) |

### 5.2 What Vulkan must keep, so that the numbers compare

* `vkCmdWriteTimestamp2` at the same named passes (`gpu_phase_ms` keys unchanged), one query service with the pools of the frames in flight, times
  × `timestampPeriod`, masked by `timestampValidBits`. Inside a multiview pass each timestamp takes 2 queries (one per view); on tile-based GPUs a timestamp inside a render pass
  measures nothing useful: time whole passes there.
* `gl_renderer` → keep the key, add `api`, `driver`, `variant`.
* `draw_calls`, `heap_allocs` the same meaning; add `pipelines_made` (0 expected in play), `submits`, `barriers`, `descriptor_writes`.
* CPU time of the driver moves into our threads: compare `cpu_busy_ms` (main thread) and also the process's CPU time a frame, or a job system hides cost.

### 5.3 The runs

| Run | Command (needs the variant option) | When |
|---|---|---|
| GL baseline | `KIT/build.sh vulkan --lto` once; `ab_trees.py --label vk_base --scenarios core --variants gl` ×3, then group `gpu` | **at night, alone** (exclusive claim); core ×3 about 20 min, all ×3 about 1.5 h. Not taken now: other work on the PC would spoil it |
| A/B | `ab_trees.py --label vk_N --scenarios core,gpu --variants gl,vk --reps 3`: GL, VK, GL, VK per scenario in one tree and one exe | each milestone, at night |
| Flat | flat groups with `-flatscreenmode`; compare `cpu_busy_ms` and `gpu_3d_ms`, not `frame_ms` | same |
| Quest | `quest_preset_quest2_72.cfg`, `quest3_72`, `quest3_90` (M/bench), on the headset by quest_visit; VrApi's App and GPU ms | first Vulkan APK |

**`ab_trees.py` needs `--variants name=args`** (for example `gl=,vk=-vulkan`) and `bench.sh` a passed-on `-ExtraArgs`: about 20 lines. The JSON's `api` field must match the variant, or the run is void.

Numbers to judge: `cpu_busy_ms` p50, p95, p99; `gpu_3d_ms` p50, p95, p99; `hitches`; `pose_to_submit_ms`. The bar: no scenario slower in p50 or p99 by more than 5% and 0.05 ms; the CPU-bound ones
(combat_48, props_500_active, lights_32, teleporter_loop_r2, combined) faster. Mock limits: no compositor, and GPU timestamps are wall time, so other GPU work counts.

## 6. Validation and other checks

### 6.1 The layer, without installing (checked: `vulkaninfoSDK` lists it active)

```
VK_ADD_LAYER_PATH=F:\QVR-Work\gpulight\VulkanSDK\Bin
VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation
VK_LOADER_LAYERS_DISABLE=~implicit~          # this PC has OBS, Steam, EOS, Nsight, Overwolf and RTSS layers: they change what is tested
VK_LAYER_VALIDATE_SYNC=1                     # synchronization validation
VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC=1 # races between shaders: without it they go unreported
VK_LAYER_GPUAV_ENABLE=1                      # GPU-assisted: descriptor indexing, bindless bounds (slow: nightly)
VK_LAYER_VALIDATE_BEST_PRACTICES=1           # weekly, read by eye
VK_LAYER_REPORT_FLAGS=error,warn
```

Pass them to a golden run: `--env VK_ADD_LAYER_PATH=... VK_INSTANCE_LAYERS=...` (run.ps1 hands the environment on). Layer 1.4.370, driver 621.47 (Vulkan 1.4.357), RTX 4090.
All of it was shown deliberate faults and reported them, left out barriers too; but nothing that a shader reaches through the table or by address is followed (PROBES.md, 2).
Also there: `spirv-val`, `spirv-opt`, `glslangValidator`, `dxc`, `VkLayer_gfxreconstruct`, `_crash_diagnostic`, `_api_dump`. RenderDoc captures only, no replay (blue screens).

### 6.2 Plumbing the verdict

Proposed (`-vulkan`, `-vkdebug`, `VK_DEVICE:` are names made up here; keep them or change golden.py's example): the game makes a `VkDebugUtilsMessengerEXT` when asked (`-vkdebug`) and prints `vk validation: <severity> <VUID> <text>` once per VUID and a last line `vk validation: N errors`
at exit; golden.py already fails a scene on `VUID-` or `SYNC-HAZARD` in the whole console log. Loader messages about missing JSONs (RenderDoc, RTSS) go to stderr and must not count.
A known-good list with a reason per VUID, like `M/canonical_allowlist.txt`.

### 6.3 The checks

| Check | How | When |
|---|---|---|
| Core validation clean | golden set with the layer | every landing |
| Sync validation clean | the same with `VK_LAYER_VALIDATE_SYNC=1` | every landing |
| GPU-AV | the same | nightly |
| Every shader variant valid | `spirv-val` (the design's target environment) in the build | build |
| No pipeline made in play | counter > 0 after the first drawn frame of a scene: fail, except the first run of a new exe | golden run |
| Pipeline cache | golden run twice, the second from the cache: same pictures, start-up time | nightly |
| Resize, minimise, vsync modes, HDR switch | a new script on the hidden window: `vid_*` commands, then a picture | landing |
| Device lost | `VK_ERROR_DEVICE_LOST` leads to a message and an exit, like the GL ladder in vr_eyecheck.cpp | once |
| Memory | `vr_memstats`' live GL objects → live Vulkan objects; the layer's leak report at `vkDestroyDevice` | nightly |
| Threads | the layer's `thread_safety`, on by default (SDK Config/vk_layer_settings.sh:723) | with core |
| Second driver | lavapipe in WSL; the Quest's Adreno | nightly; each visit |

### 6.4 lavapipe on WSL

`archlinux` has vulkan-swrast 26.2.5, vulkan-icd-loader and headers 1.4.363, glslang, spirv-tools; `vulkan-validation-layers` 1.4.363 (since 2026-12-25; `VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation` or named at `vkCreateInstance`, no path needed; a buffer of size 0 is reported on
lavapipe, a right one isn't [run]). **Missing**: `vulkan-tools`, `shaderc`. The mirrors no longer hold packages of this system's age: `pacman -S` fails with 404; an older package comes from archive.archlinux.org by `pacman -U`,
with the author's word. No `pacman -Syu`: it would change Mesa, and with it lavapipe's pictures.
lavapipe is a second conformant implementation: it catches what NVIDIA forgives (undefined layouts, descriptor misuse), at 5 to 8 fps: `--only` a dozen scenes, eyes 512.

## 7. Order

1. Vulkan device, uploads, `imagehash` equal to GL: undrawn suite cases pass.
2. `vr_eyeshot` and `screenshot` from Vulkan images, mock eyes as `VkImage`: golden.py runs.
3. Scenes group by group (section 3 table) in the order the passes are ported.
4. Variants in `ab_trees.py`, first A/B at night.
5. Quest: the same set on the PC under `vr_standalone_preset 0` and `2` (the Quest 2's and Quest Pro's level), then the headset.

## 8. Hard problems

| # | Problem | Where | Answer proposed |
|---|---|---|---|
| 1 | `screenshot` reads the front buffer | iw/gl_vidsdl_loading.c:59-76 | own window image, blitted to the swapchain; screenshots copy it |
| 2 | Tests read pixels in mid-frame, about 30 sites | section 2.4 | one blocking `readImage`, one deferred form for play (vr_gatepicture.cpp:596-674 is the pattern) |
| 3 | The suite's cache mixes renderers | KIT/scratch/refactor/run_baseline.py:596-622 | the renderer and its variables in the hash |
| 4 | `-vulkan` ignored = GL drawn = all green | golden.py, bench JSON | `--expect "VK_DEVICE:"`; print that line at start |
| 5 | Validation messages before autoexec are cut from run.sh's output | KIT/run.ps1:412-416 | read `qconsole.log`; a final count line |
| 6 | No PC stand-in for the Quest's Vulkan path | section 3.2 | `-vkmobile`: limits and features masked to an Adreno profile (`VkLayer_khronos_profiles` in the SDK), subpass and transient paths on |
| 7 | Timer queries in ten files | section 5.1 | one query service, same pass names |
| 8 | GL-only tests (ES report, multiview twins, D3D bridge) | section 2.4 | list who retires when; do not port |
| 9 | Hidden window and the swapchain | gl_vidsdl.c:102, 684, 1772-1796 | tests need no surface: offscreen window image; present only when shown |
| 10 | Gore and burning crowds cannot be proven to better than 7 to 8% | gore scenes | fix the physics' order (a single worker?) or judge by hand; the drawing is covered by wounds and decals |

## 9. Not read, not proven

* Not read: `vr_wounds_diag.cpp`, `vr_flathdr.cpp`, `vr_worldui.cpp`'s tests beyond their registration; `vr_eyecheck.cpp` after l.110; most of the 100 judging scripts (sorted by pattern only); `obs_test.py`, `mp/`.
* Not run: anything on the Quest, on lavapipe or with the game on Vulkan (there is none yet); any timing.
* Not proven: why ragdolls differ between runs; the ES profile's menu blur (6.6%): cause not traced.
* `r_fastsky` is registered (gl_sky.c:61, 677) and never read: nothing to port.
