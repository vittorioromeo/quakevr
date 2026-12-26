# Vulkan port: what is done

One line a landed piece, newest last, written by `Misc/quakevr/vulkan/vk_land.sh`. The pieces: [DESIGN.md](DESIGN.md), section 11.

| When | Piece | Commit | What |
|---|---|---|---|
| 12-25 23:43 | A4 | cad01ba995 | Shader pack tool: programs.txt and texts to checked SPIR-V 1.3 packs, C blocks and vk_pack.c's reader for PC and Quest |
| 12-26 00:57 | B4 | 7507a664b7 | Step 1: all 118 shader texts are files, proven equal to the strings; emptying the strings (step 2) waits for A1 |
| 12-26 01:28 | A2 | 1ae868c945 | Reference tree with file mask and dumps, gfx self-test page, golden.py --flat/--single/--count, quest_ab.py and pc_ab.py, 625 pipelines, Quest 3's GL numbers |
| 12-26 03:08 | A3 | 69a578a402 | Probes run on a 1.1 device and in the Quest 3's own OpenXR images; both forms of the finish timed at every foveation level |
| 12-26 03:56 | A1 | 72b47df2dd | The contract's headers, stub core, null GL and ledger are in; the game builds and runs on three platforms without OpenGL and draws nothing yet |
| 12-26 04:18 | B1 | 59b63275da | The real Vulkan device, memory, images, buffers, uploads, reads, streams and frame are in; -vkselftest objects passes on Windows, -vkmobile, lavapipe and Quest 3 |
| 12-26 04:29 | QPRO | 1e659c0970 | The Quest Pro measured: caps, probes beside the Quest 3's, no OpenGL numbers there; pushed descriptors and big shaders are dear on it |
| 12-26 05:21 | B4 | 7a993fa703 | Step 2: the shader strings in C are empty, their texts live in Quake/shaders alone; --check refuses a text that comes back; the null GL runs |
| 12-26 06:00 | A5 | cb5ac58fac | Shared headers name qvk images, textures and views instead of OpenGL's numbers; eyeshot lives in vr_stereo.cpp; ledger.py --headers guards it |
| 12-26 06:52 | B5 | 99b97717f0 | All 196 shader texts use the prelude's forms, proven equal to GL's for both eyes; both packs make every pipeline without a validation error |
| 12-26 07:22 | B2 | 2b01b6d7f7 | The core draws: passes and their steps, descriptors, pipelines with their warm list and file, draws and dispatches, compared with the CPU's pictures on four devices |
| 12-26 07:54 | M1 | 9f10eb242e | merge_next.py merges next daily, sorts, builds and names what is left; next 7de6d55636 is in, the reference stands there |
| 12-26 08:04 | B3 | f6e56a8062 | The checker, copies, later reads, queries, labels, vr_dump, and the recorder with its replayer stand, tested with real draws under the validation layer |
| 12-26 08:37 | C4 | 8aea657db6 | gfx:: draws on Vulkan in passes of one eye or both: triangles, tubes, particles, render targets, canvases; without eyes the runtime's panel shows this frame's canvas |
| 12-26 08:52 | C1 | a8f64e8011 | The renderer's passes stand: views, order, targets that go when idle, the window's post pass with its wobble under water, vr_allpasses and allpasses.py to check them |
| 12-26 09:10 | C3 | 63801d9a67 | The engine's textures are Vulkan images, equal to OpenGL's in every level and loaded no slower; the software look's palette too |
| 12-26 10:23 | C2 | 11461edb05 | The window shows our image through a swapchain; screenshots, loading panel, resize, minimise, vsync and a lost surface work without a validation error on the PC |
| 12-26 10:43 | C5 | f256bf5ab6 | The 2D draws on Vulkan: console, menus, text, canvases, status bar, equal to OpenGL's within the limits; canvas_check.py and flat_menuclip catch planted faults |
| 12-26 10:58 | D0 | 563927f729 | The world's buffers and lightmap pages are Vulkan's, byte for byte the reference's; brushes grow in place; the CPU cost of small writes is still B6's |

**Joined, not landed (2026-12-26 13:03, 9a096ba9ec):** D1, D2, D3, E1, E2, E4, E5, E10, B6, C6, F7 and G5 were stopped in the middle of their work and merged as they were. None has been reviewed to its end and mended; they get their line above when
`vk_land.sh` lands them. What each still needs: [HANDOFF.md](HANDOFF.md).

## Continuation from c74ecbc0c0

This table tracks local commits and the verification still open for each. See [the continuation notes](CONTINUATION.md) for test coverage.

| Area | Commit | Result |
|---|---|---|
| E4 | b5d264382c | Restored model history and the eye resampling path. Retest the full effects stack when present. |
| D3 | 9ab92098c1, c70524559c | Fixed flood synchronisation and writes to mesh pools already submitted for drawing. |
| B2, E2 | 965b0a57c4 | Prioritise a pending first-use pipeline without dropping geometry. Check masked and unmasked eyes. |
| D4 | ad846b7e50 | Sky, particles, hard and soft sprites. Rerun effects-dependent scenes after water, decals and ambience. |
| G0 | 589ed5bf98 | Android builds with SDL Vulkan, checks required Vulkan version and optional validation library. |
| G1 | f5e1aca128 | Vulkan OpenXR binding and new FakeXR images, Windows diagnostics layer rebuilt. Test physical runtimes separately. |
| B3 | 15605af38c | Keep specialisation constants per recorded call. Replay also reads version 2 recordings. |
| E3 | 56aafc3543 | Per-eye shading rates and gaze, runtime density maps and dynamic resolution load. Extra no-MSAA comparison remains. |
| G0, B3 | d093d3dee3, 70021f2e23 | Local signed APK checks, replay resource ordering and Quest image capture. |
| G2 | 1d2d803655 | Standalone shader specialisation, direct grading and multiview migration. PC tile test and Quest 3 app checked. |
| G3 | 7ec0db37d5 | Native HDR, Reflex and Boost. The scRGB tests pass. Exercise HDR10 on a compatible display. |
| E6 | 13f2b14490 | Shadow maps, static and dynamic lights and ropes. 108 checks on the combined build. |
| E8 | 8460d8f8c0 | Water, refraction, caustics, foam and flood drawing. Preserve direct eyes with mesh foam. |
| E7 | a42cc2ab24 | Reflections and retro materials. All six captured faces match on PC and mobile profiles. |
| F2 | af6bfb8991 | Ambient effects, sun volume, shafts and foliage. 35 shaft tests and direct multiview checked. |
| F1 | 67a57d02cb | Grass, bends, fire, shadow casters and boughs. Combined grass_check passed 22 checks. |
| F3 | 699b22e7d2 | Moving and baked decals, outlines and cut walls. Warm both mobile decal array variants. |
| E9 | e9686cfee5 | Rain, wetness and detail arrays match on both profiles. |
| F6 | 00a82665d4 | Carved signs, gadget and world panels. PC stereo and all 14 tile checks pass. |
| E9, F6 | 8615907e0c | Align the desktop mobile simulation with the wet-ground shader on Adreno. |
| F5 | 3cbbbb6649 | Visor, crosshairs, guest seats and overlays. Both profiles passed 35 eye checks. |
| F4 | bfc5fab619 | Wound and blood masks. All 98 checks pass including the mobile profile under synchronization validation. |
| G4 | 1ce177fd36 | Native DLSS, HUD and frame generation. All 9 scenarios, 17 surface tests, 152 upscaling and 60 hot-plug checks passed. |
| E1 | e3bc3c127a | Particle uploads, stereo culling and half-resolution blends. Both profiles passed 38 reference pictures. |
| D1 | 3faa55700f | World, lit and brush draws. All 42 world view checks passed. |
| C6 | 5bb67f30ee | Time the queue gaps and compute work. All profiler, memory, lost-device and version checks passed on both profiles. |
| D3 | ce3dee341b | Models, instance batching and the AD monster test. All 32 validation checks passed, including 1,216 matched mesh parts. |
| E5 | d0fe8a9223 | Fix the palette path and test switches. Default anisotropic sampling still needs image comparisons. |
| E2, E3, G2 | c575de7587, cf5f809c05 | Warm 74 stereo and foveated pipelines. Test both resolution transitions and VR restart. |
| G5 | 37be1a6512, bd6effa807 | Fall back to a blit-capable scene and reflection format on lavapipe. Seven scenes in two sets, repeat images and both window checks passed. |
| H1, E2 | 1f0363b0dc, b7f1cd6457 | Compare real Vulkan stereo modes and mobile paths, share viewer-facing geometry and batch ladder materials. Stereo 20, mobile 29, geomodbatch 6 checks passed. |
| H2 | b183302a0e, 21734537c2, 6b75962b8a, edeefefbd3 | Repeatability diagnostics, fixed Quest pose and spawn direction. New clock requires device comparison. See HANDOFF_INTEGRATION.md for measured builds. |
| G2 trial | a92a3be0f3 | Prewarm the mobile sample counts used. Kept: 170-240 MiB less on average on the Quest 3 at the same GPU time and start (CONTINUATION.md, "Quest 3: pipelines by sample count"). |
| F7, C5 | 13f32c1efd, 3a3e41fa15 | ImGui editing and HDR tests, canvas and console timing controls. CPU timing remains open. |
| D2 | 75b0733091 | Exercise real stereo light grids and reject stale profiler output. Fresh quiet timing is pending. |
| G6 | 511f7981c0 | Preset, installer and recovery checks for Quest variants. Pro and 2 have only simulated coverage here. |
| E10 | 0f920511f1 | Fix nested portal samples and gate picture sun volumes. Remove final drawing exclusions. Full offline generation still pending. |
| H3 | 651b2d56bc, 5ef5117797 | OpenGL left the game: loader, null table, stub, program cache, ES forms and their settings. Pictures before and after equal; full suite, Linux scenes and the Quest 3 comparison in CONTINUATION.md, "Without OpenGL". |
| G2 | f35ab0d872 | Quest: an eye's height in steps of 32; at 961 to 976 rows the driver left an older frame's rows along the lens's lower edge. |
| H2 | 62e233bf5d, 7d461401d2 | Commands recorded and presents made on a thread of their own; the runtime's waits outside the queue's lock. |
| H2 | e673bec7d7, e2d8497e12, 66d952d929, 18eb675286, 0f5a28fca1, b5d4ea6049 | The Quest 3's eye pass: 10.2 to 7.2-7.5 ms (hub), 10.7 to 5.9 (fight), 10.4 to 5.6 (ad_magna) at 492 MHz. CONTINUATION.md, "The Quest's frame, by its parts". |
| H2 trial | 6541bbc31d | Hidden models left out before their set-up, depth buffers begun early: ad_magna's main thread 1.1 ms less. The hub and the fight must be timed again (HANDOFF.md, 3.1). |
