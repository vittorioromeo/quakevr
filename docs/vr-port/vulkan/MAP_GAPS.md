# Map: the gaps (what the other eight maps leave open, contradict or don't say)

Tree: `agent/vulkan`, 2026-12-25. Paths are relative to `Quake/` (`vr/` = `Quake/vr/`, `iw/` = `Quake/vr/iw/`), a bare `vr_*` name is in `vr/`. By reading the code, the two capability
dumps (`scratch/caps/quest3_vkjson.json`, the PC's `vulkaninfoSDK --json`) and three scripts of mine: `scratch/gaps_cover.py` (inventory against the maps), `scratch/gaps_caps.py` (features,
limits), `scratch/gaps_zones.py` (GPU zones, sampler units, storage names). **No game run, no build, no Vulkan call.** [S] = from the specifications as remembered, to be checked.

Wrong statements were corrected in the maps themselves, marked "Corrected by the critic". Section 2 lists them.

## 1. Open, ranked

Ranked by when it bites. 1.x: before the first shader or pass is ported. 2.x: before the Quest runs. 3.x: before the port replaces GL.

### 1.1 Texture units that hold nothing

| | |
|---|---|
| Where | texture 0 bound on purpose, or by getters that return 0: r_world.c:1223, 1438 (unit 6), 1439-1441; r_alias.c:934-937; `VR_EnvCubeTexture` vr_envmap.cpp:1340-1343, `VR_WaterCubeTexture` 1346; `VR_PortalTexture` vr_portals_view.cpp:975-979; wounds vr_wounds.cpp:5245-5258; `VR_WaterSceneDepth` vr_water.cpp:4440. Unit 18 in liquids is bound only when a gate picture exists (r_world.c:1442) |
| Today | GL samples an unbound unit as (0,0,0,1) and the shaders rely on it or guard it by a uniform: not told apart here |
| Vulkan | a descriptor that a shader uses statically must be valid and of the shader's view type, whatever the uniform says. `nullDescriptor` (robustness2, listed on the Quest 3) reads 0 in all channels, not alpha 1; its feature bit is in neither dump |
| Proposal | a small set of real 1x1 images made at start, (0,0,0,1), one a view type: 2D, 2D array, cube, 3D, unsigned integer 2D, depth-compare 2D. The getters return the dummy, never 0 |
| Closes it | validation layer on the golden scenes; it reports each one |

### 1.2 One unit, several sampler types

13 units are declared with more than one sampler type over all programs: 0-7, 9, 11, 14, 15, 18. GL keeps one texture **a target** in each unit, so a 3D volume bound once a view survives a 2D bind on the same number.

| Unit | In the world | In models, liquids, effects |
|---|---|---|
| 7 | wet volume, 3D | glove paint, reverse-order particles, 2D |
| 9 | light directions 2D, sun volume 3D | nails 2D |
| 14 | decal atlas 2D (vr_decals.cpp:4104, vr_glsl_world.h:158) | `EnvCube` cube (vr_glsl_alias.h:959, r_alias.c:934) |
| 15 | dynamic lightmap 2D (gl_shaders.h:966, r_world.c:1220-1222) | fine wound masks 2D array (vr_glsl_alias.h:1044, r_alias.c:936) |
| 18 | permanent decals 2D array (vr_glsl_world.h:514) | gate picture 2D in liquids (vr_glsl_surface.h:544, r_world.c:1442-1443) |

Vulkan: one descriptor a binding. Proposal: no unit numbers in the new shaders. Material textures by index in the global table; view-wide ones (shadow atlases, volumes, cubes, decal atlases, portal array) as named bindings of a view set.
The storage slots have the same trouble (4, 7, 11, 12, 15 mean different things in world and models: MAP_VR_PASSES.md section 4).

### 1.3 The y direction: the maps propose two different rules

| Map | Says |
|---|---|
| MAP_GL_API.md section 4 (complete, checked), MAP_SHADERS.md:172 | A: positive viewport, GL's rows kept, one flip at the end; the Quest's direct eye is an exception |
| MAP_ENGINE_RENDERER.md 3.2 and 16.14, MAP_PLATFORM.md 1.2, 3.4 and 7.4, MAP_FRAME.md section 9 | B: negative viewport, everything mirrored |

What decides it: **the shipped Quest picture has no last pass.** The scene is drawn straight into the foveated swapchain image (vr_stereo.cpp:2250-2273; preset row vr_gfxpresets.cpp:80: foveation 3, bloom, OIT, TAA, MSAA 0). A resolve or
an input attachment (MAP_FRAME.md 13.4, Q2) keeps the pixel's position, so it cannot flip either. All scene shaders that read `gl_FragCoord` (80 lines in 23 files in all, the light clusters among them) run on that path.

| Way out | Cost | Open |
|---|---|---|
| **Proposed.** A everywhere; the eye pass that ends in a swapchain image uses the negative viewport, with the pass's flag choosing front face (dynamic) and a `QvrFragCoord()` in every scene shader | the helper in all scene shaders from the first one on | the PC's golden pictures never run the flipped form: add a test switch that draws the mock eye that way |
| `XR_FB_composition_layer_image_layout`, vertical flip bit (`Windows/OpenXR/include/openxr/openxr.h:2801-2808`) | none in shaders | does the Quest's runtime offer it, and is its foveation centre then mirrored? (With an asymmetric field of view it is not the image's middle) |
| `XrFovf` with up and down swapped | none in shaders | whether each runtime takes it [S]; the same foveation question |

Winding, from both specifications' area formulas, not run: GL's `CW` (gl_vidsdl.c:1551) is `COUNTER_CLOCKWISE` with a positive viewport, `CLOCKWISE` with a negative one. **Settled by drawing it on three drivers: so it is** ([PROBES.md](PROBES.md), 6).

### 1.4 "Multiview by default" has no form for half of the scene

| What stops it today | Where |
|---|---|
| TAA and DLSS motion are off with single-pass stereo | `wanted()` vr_temporal.cpp:797-800, 832 |
| SpaceWarp, or any scene effect, takes single-pass off the direct path | vr_stereo.cpp:2261-2263 |
| Only the world, brush and alias models are in the multiview pass; sky, liquids, particles, world text, translucency, decals and view entities are drawn once a layer | MAP_FRAME.md section 4, B2 and B3 |
| The engine's programs have multiview forms that build (99 of 99, `docs/vr-port/STEREO.md:197`); the `gfx::` ones have none | MAP_VR_PASSES.md:99, STEREO.md:201 |
| The spectator, portal views, seats and the flat window are one view | so each program needs a one-view form too |

Vulkan: `viewMask` is fixed for a pass and in each pipeline; a pass of both eyes needs **all** its pipelines in that form. Proposal: every scene shader takes its matrices as `View[ViewIndex]` from the first port on, the one-view pass uses `viewMask` 0b1,
so there is one shader form; light clusters, motion and distances become 2-layer. Measured under GL it lost GPU time: 0.1-0.3 ms on the PC, 0.2-2.0 ms on the Quest without foveation, for 1.0-1.3 ms of CPU won there (MAP_FRAME.md sections 4, 12.4). It must
be measured again with the density map before anything is built on it. **Measured in a synthetic scene: on the Quest one pass wins, x1.21 to x1.32 with the map, up to ~170,000 triangles an eye** (PROBES.md, 4.1); the hub is still to be measured.

### 1.5 Quest 2 against the 1.3 minimum

**Settled on 2026-12-25: its driver has Vulkan 1.1 with the extensions we need; the Quest 2 and the Quest Pro are supported** (DECISIONS.md, 4; CAPS.md, "Adreno 650"). As it was found:

The game ships a Quest 2 preset and picks it by Adreno 650 at the first start (vr_gfxpresets.cpp:62, 166, 856-857). DECISIONS.md 3 makes 1.3 the minimum and drops what has no 1.3; whether the Quest 2's driver has it is **unknown**. If not, the port drops a
device that works today. Closes it: `adb shell cmd gpu vkjson` on a Quest 2 before the design relies on either answer. The author's decision if the answer is no.

### 1.6 Limits taken from two devices

7 descriptor sets and 256-byte push constants hold on the Quest 3 and the RTX 4090. Vulkan 1.3 itself promises 4 sets and 128 bytes [S]. AMD, Intel and Mesa's drivers on real hardware are unmeasured (CAPS.md:3-4), lavapipe runs the probes (PROBES.md). Proposal: at most 4 sets and 128 bytes in the design, or a start-up check with a
clear message; one list of required features and limits, printed when a device is refused. Lavapipe in WSL can be asked now by a small own probe; AMD and Intel need a player's `vulkaninfo`.

### 2.1 The Quest's memory: nobody adds it up

| Known | Source |
|---|---|
| The whole process on the Quest 3 now: ad_tears 3612 MB, 3715 after a save; the hub 2090 (one run each) | `docs/vr-port/ROUND29.md:91-103` |
| At 3853 to 3991 MB ad_tears "came near the point where Android closes the game": today's figures are only 241 to 276 MB lower; the point itself was not measured | ROUND29.md:74, 95-97 |
| GL's driver had backed little of the targets nobody used: freeing 217 MB of them (computed) gave 58 to 117 MB | ROUND29.md:88-89, 102-103 |
| One heap of 8.13 GB (7.57 GiB) shared with the CPU; largest allocation 1 GB; no `VK_EXT_memory_budget`; a lazily allocated type exists | dump |

Vulkan commits memory when it is allocated, so what GL never backed becomes real. On top: RGB8 becomes RGBA8, 3 frames of ring, pools of 64 MB blocks (iw/gl_mesh_pools.c:16-20), pipelines. Proposal: a table of every image with size and moment of birth; targets made at first use and freed when their feature
goes off; depth, MSAA and OIT transient and lazily allocated; `dumpsys meminfo` GL against Vulkan on ad_tears as a landing check; an own counter by label (`vr_vram.cpp` can no longer walk GL names).

### 2.2 The Quest's depth resolve

`independentResolve` and `independentResolveNone` are 0 on the Quest 3; stencil resolves are SAMPLE_ZERO or MIN, depth has these and AVERAGE, MAX (mask 15). Depth and stencil must resolve together with one mode. MAP_FRAME.md V1's plan works there only as SAMPLE_ZERO for both or MIN for both; the PC has no such limit.

### 2.3 "Depth read only" in the translucent pass isn't

| Writes there | Where |
|---|---|
| **Depth**, by a solid ghost hand (`vr_ghost_hands`, default 0; solid when on) | r_alias.c:976-997, vr_view.cpp:6529-6532; vr_cvars.inc:1676, vr_tunables.inc:98 |
| Stencil 0x80, `State::once` | vr_gfx_gl.cpp:1876-1904 |
| Stencil 0x02 OIT, 0x04 reactive, 0x7c reverse-order particles | gl_rmain.c:2028-2059; vr_temporal.cpp:1310-1318; vr_gfx_gl.cpp:2249-2299 |

So: the layout is depth read only with a stencil attachment. The ghost's depth can't simply move before the translucent draws: water behind the hand, seen through it today, would be cut out. Proposal: with ghost hands on, the pass keeps its depth writable and
its depth readers take a copy or a second pass; off, as by default, nothing is paid.
Not checked: whether a density map may be combined with input attachments and subpasses on this driver, and `fragmentDensityMapNonSubsampledImages` (not in the dump). Both decide MAP_FRAME.md 13.4: the first device test of the port.

### 2.4 Custom maps

| Limit | Where | Under Vulkan |
|---|---|---|
| 4096 draws a flush, 1024 instances; above it the gather's compute comes back in the scene pass, on the Quest too | glquake.h:597-598, r_world.c:794, 621-633 (skipped at 606 when it fits one pass) | no dispatch inside a pass: plan all flushes before it. The test maps stay under it, so no picture test shows it: add a map with more |
| Lightmap atlas over the largest texture: `Host_Error` | r_brush.c:588-595 | both devices take at least 16384, as GL; the same message |
| Whole-buffer storage binds | r_world.c:229, 239, 627 | 128 MB range on the Quest 3 |
| 16384 textures, 256 programs | gl_texmgr.c:101; `gl_programs[256]` gl_shaders.c:46 | the table's size; the pipeline list has no such cap |

### 2.5 The Android window's surface

With `vr_android_window 1` (default 0, vr_cvars.inc:731; vr_main.cpp:3681-3685), or before VR is up, the flat window's surface goes away and comes back (pause, headset off). GL's surface loss was SDL's matter; with Vulkan `VK_ERROR_SURFACE_LOST_KHR` and a new `VkSurfaceKHR` are ours. MAP_PLATFORM.md section 4 covers only VR without a window.

### 3.1 Objects made and freed in play

Beside the texture manager's deletes (MAP_ENGINE_RENDERER.md 16.9), most of them in files **no map names**:

| What | Where |
|---|---|
| A model's mesh buffers deleted and loaded again | vr_agarmor.cpp:827-829, vr_agarmor_bridge.cpp:196-198, vr_kickcancel.cpp:567, vr_ragdoll.cpp:227-228 and 1895-1897, vr_rig2.cpp:192-193 and 1051-1053, vr_shoulderjoin.cpp:642-644, vr_ao.cpp:1948 |
| The window's targets made again when a seat joins or leaves | vr_seatplay.cpp:670-671; also vr_flatplay.cpp:4831-4832, vr_flatlook.cpp:157-158 |

GL keeps a deleted object while the GPU reads it. Vulkan: deletion by timeline value, uploads before the frame's passes; put both inside `GLMesh_*` and `GL_CreateFrameBuffers`, so these callers stay as they are.

### 3.2 First contents

An image or buffer made without data is undefined in Vulkan; GL drivers mostly give zeros. Nobody has listed what is read before it is written. Seen: the TAA guards its history with a flag (vr_temporal.cpp:1352, 1478). Not looked at: the other 30 or so files that make or fill textures. Proposal: clear every
image at creation in development builds to a loud colour, compare the golden pictures, fix what shows, then drop the clear.

### 3.3 Bugs of today: match them or fix them?

Pictures are compared with GL, so each must be fixed under GL first, or excused in the comparison.

| Bug, by reading (none seen in a picture) | Where |
|---|---|
| Mended on `next` 2026-12-25: Quest shaders ran at medium precision because `vr_gl_alias_nofb` set the bit that `QVR_MP` tests. Medium measured faster and is the default now, with its own bit | vr_glsafe.cpp; QUEST_OPTIMISATIONS.md "Medium precision" |
| Uniform block 2 (the AO's occluders) overwritten by grass, moss and carved text, never bound again in the view | vr_ao.cpp:2441, vr_grass.cpp:7758, vr_text3d.cpp:2563-2579 |
| A linear, clamped sampler left on unit 6 | vr_water.cpp:682-696 |
| The reactive stencil mark ends at the first `State::once` or reverse-order draw | vr_gfx_gl.cpp:1904, 2300 |
| Instance range bound for `count`, uploaded for `totalinst` | r_world.c:1449 |

"Same picture" on the Quest means the medium one; full precision costs 0.2-0.6 ms in a gib fight there [measured in GL].

### 3.4 Threads that will touch the device

No thread but the main one calls GL (section 2, row 5). With Vulkan two others use a queue: the present thread of frame generation (vr_d3dbridge.cpp:1341-1403, today D3D12) and NGX's init job (vr_dlss.cpp:251). OpenXR calls use the bound queue too. Proposal: present and NGX on a second queue of family 0, and on
devices with one queue one lock around every submit, present and queue-using XR call.

### 3.5 Tools

RenderDoc's registry entry points at a file that isn't there (`C:/Program Files/RenderDoc/renderdoc.json`); the real one is `F:/RenderDoc/renderdoc.json`. GL captures worked without a layer; Vulkan ones need it. A per-run environment variable for the loader's implicit layer path [S] avoids a system-wide change.

## 2. Contradictions, settled by reading

| # | Question | Answer | Corrected in |
|---|---|---|---|
| 1 | Storage slots | highest is 15; 16, 17 do not exist. Models: 4 masks, 8-9 swings, 12 dents, 15 barrel masks | MAP_ENGINE_RENDERER 4.1 |
| 2 | Tree boughs | **uniform** block 4 (vr_glsl.h:390, vr_treeboughs.cpp:1621) and texture unit 20 | same |
| 3 | Decal atlas's unit | 14; 18 is the permanent decals' | MAP_GL_API 5.4 |
| 4 | Vertex input dynamic on the Quest 3 | yes (CAPS.md:24) | MAP_ENGINE_RENDERER 3.2, 18 |
| 5 | GL on other threads | none: vr_backend_openxr_frame.cpp:914 is a test cvar's one-shot, vr_dlss.cpp:251 calls NGX with the D3D12 device, vr_d3dbridge.cpp:2047/2068 are failure tests | MAP_VR_PASSES packages 2, 3, section 7 |
| 6 | Quest eye images | one an eye; two-layer only with `vr_stereo_single` (default 0, vr_cvars.inc:893; vr_backend_openxr_frame.cpp:394-399) | MAP_PLATFORM 0.7 |
| 7 | ImGui's Vulkan back end | not in the tree; local clone, tag v1.92.8; no download | MAP_GL_API 12, MAP_PLATFORM 1.6 |
| 8 | alphaToOne, geometryShader, occlusionQueryPrecise | yes on both devices | MAP_GL_API 3.3, 14; MAP_ENGINE_RENDERER 3.2 |
| 9 | Layered shading rate attachments, PC | yes, texel 16x16 | MAP_FRAME 15 |
| 10 | `glFinish` | 10 calls; the three in vr_lighting.cpp (2116, 2133, 2407) are measuring aids | MAP_FRAME 10 |
| 11 | Arena x-ray | depth test on with LESS, no depth write (r_alias.c:947-953) | MAP_VR_PASSES package 8, MAP_FRAME 1.2 |
| 12 | Implicit layers on this PC | 12 registry entries, 8 files exist; with the driver's 2 that makes the loader's 10 | MAP_PLATFORM 2.2 |

## 3. Spot checks

About 35 file:line claims read beside their source. Wrong: rows 1, 2, 3, 5 (three cells), 6, 11 above. Right, among others:

| Claim | Read at |
|---|---|
| Clip control, GEQUAL, CW | gl_vidsdl.c:1537-1560 |
| Fence before ImGui and the HDR resolve | gl_vidsdl.c:1774, 1778, 1779 |
| 3 frames, 8 MB and 1 MB rings, growth x1.5 in mid-frame | gl_rmisc.c:945, 968-969, 1177-1205 |
| Gather dispatch between draws | r_world.c:606, 621-633 |
| Depth ranges and offset signs under reversed Z | gl_rmain.c:582-636 |
| Clip distances switched per draw | iw/r_world_solidsplit.c:100-108 |
| Texture cache by name, 4 units | gl_texmgr.c:2349, 2421-2446 |
| Masked stencil clear | vr_gfx_gl.cpp:2249-2251 |
| AMD without bindless, Intel's empty fragment shader | vr_glsafe.cpp:366-378 |
| Front buffer read for screenshots | iw/gl_vidsdl_loading.c:17-27, 59-76 |
| 14 dispatch sites | MAP_FRAME.md:336-337, complete |

## 4. Coverage

`Misc/quakevr/vulkan/gl_inventory.py`: 262 files name GL, 114 make calls. 21 of them are in no map. All are wrappers (canvas, colours, mesh loads) but one, so none hides a pass:

| Files | What matters |
|---|---|
| iw/gl_shaders_deferred.c | the only raw call: `glGetIntegerv(GL_NUM_PROGRAM_BINARY_FORMATS)` :33; goes |
| vr_agarmor.cpp, vr_agarmor_bridge.cpp, vr_kickcancel.cpp, vr_ragdoll.cpp, vr_rig2.cpp, vr_shoulderjoin.cpp, vr_seatplay.cpp | 3.1 |
| iw/console_shapes.c, gl_draw_texrect.c, gl_screen_nethud.c, gl_screen_relight.c, menu_confirm.c, menu_main.c, r_world_marksplit.c; vr_api_runtime.h, vr_menu.cpp, vr_menu_search.inc, vr_menubrand.cpp, vr_menupaint.hpp, vr_updatepanel.cpp | 2D canvas only |

38 more files use `Draw_*`, `TexMgr_*` or the canvas without a map's word (most: vr_render.cpp 19, vr_extmaps.cpp 10, iw/menu_autosaves.c 10): safe as long as those function names keep their meaning.

| Feature no map ties to a pass by name | Where | Belongs to |
|---|---|---|
| Gadget's frame-rate screen, panel board | vr_gadget_fps.inc:193, vr_gadget_panel.inc:165 | canvases before the eyes |
| Flies | vr_amb_flies.cpp:1062 | `VR_DrawSceneTranslucent`, with the cobwebs |
| Ghost hands' depth | r_alias.c:980 | 2.3 |
| Show tris, bounding boxes, skeletons, point file | gl_rmain.c:1929, 1749, 1823, 1847 | end of the scene pass; line polygons need `fillModeNonSolid` (both devices) |

The code has 127 GPU zones and debug groups; the other names without a map lie in files whose passes are mapped.

Named by the maps already, so no gap: device loss, pipeline cache shared with child processes, AMD without D24_S8, hybrid laptops, minimised or out-of-date swapchains, clip distances always on, feedback loops, subsampled density maps, `fakexr`'s GL binding. No blit copies depth, so a missing depth blit does not matter.

## 5. Device numbers the maps lacked

| | Quest 3 | RTX 4090 |
|---|---|---|
| Sampled images a stage and a set, update after bind | 16,777,216 | 1,048,576 |
| Samplers | 65,536 | not printed |
| Dynamic storage / uniform buffers a set | 16 / 32 | not printed |
| Colour attachments; samples | 8; 1, 2, 4 | CAPS.md |
| Subgroup size | 64 (64 to 128) | not printed |
| Largest allocation | 1 GB | not printed |
| `bufferImageGranularity`, `nonCoherentAtomSize` | not printed | 1024, 64 |
| Extensions of use | pipeline_robustness, robustness2, device_fault, shader_stencil_export, multisampled_render_to_single_sampled, QCOM_render_pass_shader_resolve | |
| Off | multiviewGeometryShader, shaderFloat64, shaderResourceMinLod, shaderStorageImageMultisample | |

## 6. Not read, not verified

- Nothing was run: winding, unbound units, today's bugs and memory under Vulkan are from reading.
- The bodies of about 60 `jobs::async` tasks: that they do CPU work only is the maps' word (MAP_FRAME.md section 11, MAP_VR_PASSES.md section 7).
- `scratch/design/*.md`; vr_glsl*.h beyond layout and quoted lines; ROUND files beyond the lines cited.
- Which unbound units a shader really samples (1.1), and which images are read before written (3.2).
- The Quest runtime's OpenXR extension list. (`nullDescriptor`, density maps on plain images and with input attachments: all work, PROBES.md, 4.3 and 6.)
- Quest 2, Quest 3S, Steam Frame, AMD, Intel, Mesa on real hardware.
