# Map: the frame (render passes, waits, budgets)

Tree: `agent/vulkan` at 3bc1854e2a, 2026-12-25. Paths are relative to the repo's root; `vr/` = `Quake/vr/`, `iw/` = `Quake/vr/iw/`.

How each claim is known:

| Mark | Meaning |
|---|---|
| (code) or a bare file:line | read in the source |
| **[T]** | seen in a `vr_gl_passes 1` trace of this build (section 14) |
| **[D]** | a figure copied from a doc of ours, its file:line given |
| **[P]** | my proposal, not measured |
| **[V]** | from my knowledge of the Vulkan or OpenXR specification, not checked against a header here: verify before relying on it |

`vr_flatdraw`, named in the brief, does not exist in `Quake/` (no file, no symbol). The flat path is `VR_FlatRenderView`
(vr/vr_temporal.cpp:1513), vr/vr_flatlook.cpp, vr/vr_flathdr.cpp and vr/vr_visor.cpp.

## 1. The frame's shell

`SCR_UpdateScreen` (gl_screen.c:2318-2533), main thread, one GL context for the headset and the window (gl_vidsdl.c:701).

| # | Step | Where | Notes |
|---|---|---|---|
| 1 | Early outs | gl_screen.c:2337-2367 | gate transition's frame, loading panel owns the window (2344), shaders pending (2346-2350, 2363-2367), `VR_SkipScreen` -> `VR_HeadlessView` (2352) |
| 2 | `GL_BeginRendering` | gl_vidsdl.c:1704-1747 | resize recreates the window targets; `GL_AcquireFrameResources` (1736: **the CPU waits for the GPU here**); palette LUT compute if changed (1738); binds the window's composite FBO or 0 |
| 3 | The 3D views | gl_screen.c:2395-2417 | split screen: `SCR_DrawSeats` (2397); VR: `VR_RenderView` (2398); flat: `VR_FlatRenderView` (2400-2402) |
| 4 | The 2D layer | gl_screen.c:2423-2514 | VR: into the canvas texture (`VR_Begin2D` / `VR_End2D`), **after the eyes were submitted: the headset shows the last frame's canvas** |
| 5 | `GL_EndRendering` | gl_vidsdl.c:1770-1803 | window post-process into FB 0 (1773), `GL_ReleaseFrameResources` (1774: the frame's fence), ImGui (1778), HDR's SDR resolve (1779), screenshots (1782), swap (1794 bridge or 1796 SDL) |

In VR `xrEndFrame` is called inside step 3 (vr/vr_stereo.cpp:2602), long before the frame's fence (step 5).

### 1.1 Common to every view: `R_SetupView` (gl_rmain.c:1130-1261), before the scene is bound

| Order | Work | Kind | Where | Writes -> read by | Barrier today |
|---|---|---|---|---|---|
| 1 | Permanent decals' bakes | graphics, 1 pass a touched (level, layer) | gl_rmain.c:1222 -> vr/vr_permdecals.cpp:1398-1499 | RGB10_A2 array atlas -> world fragment shader | none (GL orders it) |
| 2 | Reset the world's indirect commands | compute, (cmds+63)/64 | r_world.c:217, 222 | command buffer -> step 3 | r_world.c:225 `SHADER_STORAGE` |
| 3 | Cull and mark the world | compute, (nummark+63)/64 | r_world.c:245 | commands' counts, the index buffer -> indirect draws, gather | r_world.c:246 `COMMAND`, `SHADER_STORAGE`, `ELEMENT_ARRAY` |
| 4 | Shadow atlas (once a frame, first view) | graphics | gl_rmain.c:1234 -> vr/vr_lighting.cpp:2556 | D32F atlases -> world, alias, particles | none |
| 5 | Light clusters 32x16x32 | compute 4x2x32 | gl_rlight.c:252 (right eye's 264) | RG32UI 3D image (RGBA32UI under ES) -> fragment shaders by imageLoad | gl_rlight.c:275 `SHADER_IMAGE_ACCESS` |
| 3' | ES order: the cull after the clusters | compute | gl_rmain.c:1241, r_world.c:170 | as 3 (it needs the lights that reach the world) | as 3 |

Step 3 runs for **each view** (eye, seat, portal, spectator): one shared set of commands and indices, so a view's cull may
only overwrite them when the previous view's draws are done. GL hides that; Vulkan needs a buffer range per view, or a
barrier vertex/indirect -> compute between the eyes.

### 1.2 Common to every view: `R_RenderScene` (gl_rmain.c:2081-2177), the order of draws

| # | What | Target | Reads what this frame wrote | Skipped when |
|---|---|---|---|---|
| 0 | `R_PreMergeBModelCalls` (2084): compute merges for texture arrays | none | the cull's commands and indices (iw/r_world_arrays.c:47, barrier 245) | bindless on (PC); ES only |
| 1 | `R_Clear` (2093; 1059-1081): depth 0.0 (reversed Z), stencil 0, colour if `gl_clear` (default 1); split screen: scissored to the seat's tile | scene | | single-pass's second phase (2089) |
| 2 | Hidden area (2097), portal mask (2098) | scene depth | | no mask from the runtime; not a portal view |
| 3 | Opaque entities and world: depth pre-pass, world, brush models, alias models, ropes, grass (2110) | scene | cluster image, shadow atlases, decals atlas, wound masks, env cubes, portal arrays (unit 17) | |
| | inside 3, **PC: `R_FlushBModelCalls` dispatches the "gather" compute between draws** | **breaks the pass** | r_world.c:626-632, barrier `COMMAND` | ES with `vr_gl_one_pass 1` (r_world.c:606) |
| 4 | Opaque particles (2114), world text (2117), sky (2120, stencil bit 1: gl_sky.c:808-815), opaque liquids (2125) | scene | foam: the scene's depth (`makeDistances`) | |
| 5 | Translucent block (2129-2141) | OIT targets or the scene | scene depth (distances), scene colour (refraction) | |
| 6 | Heat haze (2147) | scene | **a copy of the scene's colour** (blit) and distances | `vr_heat_haze 0`, no hot spot in view |
| 7 | Decal passes, blob shadows, VR particles, beams, shafts, motes, sun volume (`VR_DrawSceneTranslucent`, 2152) | scene, side targets | scene depth | each its cvar |
| 8 | Arena x-ray (2153), view model (2158: flat only, with its own depth range), debug geometry (2162-2168) | scene, depth written (corrected by the critic: by the view model; the x-ray writes none, r_alias.c:949) | | VR hides the view model (gl_rmain.c:1411) |

### 1.3 Which targets a view uses (`R_SetupGL`, gl_rmain.c:1015-1036)

| Condition | Scene drawn into | OIT FBO |
|---|---|---|
| `GL_NeedsSceneEffects()` (gl_rmain.c:987): MSAA, under water warp, `r_refdef.scale` != 1, blood overlay, flat TAA | `framebufs.scene` (its own colour and depth-stencil, `samples`) | `oit.fbo_scene` |
| else | `framebufs.composite` directly (1 sample) | `oit.fbo_composite` |

`R_WarpScaleView` (gl_rmain.c:2191-2338) then takes `scene` to `composite`: blit resolve (2236, 2241), and a draw when it
warps, tints or scales (2311-2325).

## 2. The attachments

One set per eye role (`GL_CreateFrameBuffers`, gl_rmain.c:269-358; `ensureSceneTargets`, vr/vr_stereo.cpp:544-643).
All are allocated at the largest size (dynamic resolution's ceiling); only the lower left part is drawn (section 9).

| Attachment | Format | Samples, layers | Size | Made when |
|---|---|---|---|---|
| Eye composite colour, scene colour | `sceneFormat()` vr/vr_tonemap.cpp:153-160: **R11F_G11F_B10F** (`vr_tonemap` >= 2, default 2), RGBA16F (1), RGB10_A2 (0) | composite 1; scene `vid_fsaa` | eye | always |
| Eye depth-stencil | vr/vr_stereo.cpp:476-479: **D32F_S8** with clip control and `vr_depth_float 1` (default); else D24_S8 (Standalone preset) | as its colour | eye | always |
| Window composite, scene | RGB10_A2; RGBA16F with `vr_flat_tonemap` in flat play (vr/vr_flatlook.cpp:290-294); depth as above | same | window | a 16x16 token when no window is shown (gl_rmain.c:279-281) |
| OIT accumulation, revealage | **RGBA16F, R8**, sharing the scene's (or composite's) depth-stencil (gl_rmain.c:323-353) | scene's | same | `r_oit 1` (default 1; Standalone 0) |
| `resolved_scene` colour | scene format | 1 | same | MSAA |
| Single-pass colour, depth | same formats, **2 layers**, multisampled arrays if MSAA (vr/vr_stereo_single.cpp:265-285, 289-353), a view per layer | `vid_fsaa` | eye | `vr_stereo_single 1` |
| Quest direct depth, form 2 | D24_S8 **renderbuffer**, one per eye at the image's size (vr/vr_stereo.cpp:309-438); layered image: a 2-layer D24_S8 texture (350-357) | 1 | swapchain image | direct path |
| Eye swapchain images | GL_SRGB8_ALPHA8, else RGBA8 (vr/vr_backend_openxr_frame.cpp:1269-1287); **already gamma-encoded values written with no sRGB conversion** (1245-1246) | 1; 2 layers only on Android with single-pass (394-399) | recommended x `vr_xr_eye_scale` (1312-1320) | session |
| Resample target; FSR's `eyeUp` | RGBA8 (vr/vr_stereo.cpp:454-466; vr/vr_upscale.cpp:562-726) | 1 | eye; image | `vr_render_scale` < 1 or dynres, not sub-image |
| Bloom chain x3 (eyes, spectator, flat) | R11F_G11F_B10F at 1/4, 1/8, 1/16, 1x1, 1/8, 1/4 (vr/vr_bloom.cpp:35-41) | 1 | | `vr_bloom` > 0 (0.08; Standalone 0) |
| Scene distances x4 | R32F half size (vr/vr_water.cpp:737-876) | 1 | (w+1)/2 | first reader |
| Haze's scene copy | scene format (vr/vr_haze.cpp:309-355) | 1 | the hot spots' box | haze in view |
| Half-size particles | RGBA16F half (vr/vr_gfx_gl.cpp:2466-2698) | 1 | half | over 1.5 views of particle cover |
| Reverse-order particles | RGBA16F full + the scene's depth-stencil (vr/vr_gfx_gl.cpp:2147-2310) | 1 (never with MSAA) | eye | `vr_particle_saturate 1` (default) and enough cover |
| Sun volume | RGBA16F half (vr/vr_amb_sunvol.cpp:713-823) | 1 | half | shafts on and distances available |
| TAA: motion; mask; display; history x2 a view; depth history x2 | RGBA32F as `COLOR_ATTACHMENT1` (RGBA16F for SpaceWarp alone); R8; RGBA16F; RGBA16F; R32F (vr/vr_temporal.cpp:716-750) | 1 | view | `vr_taa`, `vr_flat_taa`, SpaceWarp (all default 0) |
| SpaceWarp swapchains | motion RGBA16F, depth D24_S8 / D24 / D32F (vr/vr_backend_openxr_frame.cpp:1000-1055) | 1 | runtime's | `vr_xr_spacewarp 1` |
| Shadow atlas, static atlas | D32F, compare sampler GEQUAL (vr/vr_lighting.cpp:249-269) | 1 | up to 8192 wide, 352 MB full; grows (`vr_shadow_atlas_grow 1`); 2048 on Standalone | any shadowed light |
| Portal scene sets, portal arrays | scene format; 1 colour array per depth 1..4, eyes and window apart (vr/vr_stereo.cpp:133-140, 1281-1320) | 1, `vr_portals_maxviews` layers (4) | per depth smaller (`vr_portals_recursion_scale 2`) | a gate in view |
| Env cubes | weapon: R11F_G11F_B10F + D32F, 1 cube; water: RGBA16F 128, 8 levels, 2 cubes (vr/vr_envmap.cpp:330-1130) | 1 | | reflections on, clip control |
| 2D canvas, gadget, centre print, panels | RGBA8 with mip levels (vr/vr_gfx_gl.cpp:3067-3098) | 1 | up to 4096 (vr/vr_panel.cpp:488-505) | each |
| Runtime's panel images (quad layer) | as the eyes' choice, `COLOR_ATTACHMENT \| TRANSFER_DST` (vr/vr_backend_openxr_panel.cpp:71-75) | 1 | the canvas's | menus with no world, loading |
| Visor (flat): scene A, B; panels; tint | RGB10_A2 half x2; RGBA8; RGBA8 window size (vr/vr_visor.cpp:1285-1293, 1447-1481, 1761) | 1 | | visor HUD on |

**Stencil bits of the scene:** 1 sky (gl_sky.c:808), 2 OIT coverage (gl_rmain.c:2029), 4 TAA reactive (vr/vr_temporal.cpp:1310),
0x7c reverse-order particles' 31 generations (vr/vr_gfx_gl.cpp:2246-2286), a "once" bit (vr/vr_gfx_gl.cpp:1877). Bits overlap
in time, so the stencil must be stored between scopes whenever a later scope of the view tests it: OIT -> resolve (2),
the reactive mask (4, sampled by compute).

## 3. Path A: PC VR, two passes (the default)

`VR_RenderView` (vr/vr_stereo.cpp:2080-2633). Trace `vr2`: e1m1, MSAA on, 74 binds and breakers, 568 draws (296 calls),
99 program switches **[T]**.

Before the eyes:

| Step | Where |
|---|---|
| `endFrame(true)` when the frame is held | 2100 |
| `dynres::beginFrame`; sizes; targets; portal warm-up; resample target | 2117-2169 |
| `spacewarp::beginFrame`, `temporal::beginFrame` | 2174-2176 |
| **Env cube faces, once for both eyes**: 1 weapon-cube face, up to 2 water-cube faces, each clear + scene subset, then `glGenerateMipmap` | 2193-2198 -> vr/vr_envmap.cpp |
| Single-pass set-up | 2230, 2321-2347 |

Each eye (loop 2351-2589). "Scope" = a stretch of draws into one set of attachments that GL never interrupts:

| # | Pass | Attachments (load -> store as GL has it today) | Reads from earlier passes | Draws **[T]** | Skipped when |
|---|---|---|---|---|---|
| A0 | Teleporter views (view.c:984 -> `VR_RenderPortalForView` 2057 -> 1354-1408): a whole `R_RenderView` each, recursive, then a **blit** into an array layer (1390-1400) | own scene set, no MSAA; clear all, all stored | | code only | no gate in view; `vr_portals 0` |
| A1 | Cull compute, 2 dispatches | | | | |
| A2 | Shadow atlas, first eye only | static D32F: LOAD, scissored clears; frame's D32F: whole clear; stored | | 72 | no shadowed light |
| A3 | Clusters compute | | | | |
| A4 | Scene, opaque, **cut into 4 scopes by 3 gathers** | scene colour + depth-stencil, MSAA: clear, then load/store 3 times | atlases, clusters, commands | 15 + 1 + 67 + 1 | |
| A5 | OIT bound, nothing drawn; left again at once for A6 | | | 0 | `r_oit 0` |
| A6 | Water distances (vr/vr_water.cpp:872) | R32F half: every pixel written, no clear | **scene depth** (sample 0 under MSAA) | 1 | no reader |
| A7 | Refraction resolve: blit MSAA -> `resolved_scene` (vr/vr_gfx_gl.cpp:3369) | | scene colour | blit | no refracting liquid; no MSAA |
| A8 | OIT, after a 4th gather | accum RGBA16F, reveal R8: **cleared lazily at the first translucent draw** (gl_rmain.c:1988-2002); depth-stencil loaded, stencil written | `resolved_scene`, distances | 1 | nothing translucent: no clear, no resolve |
| A9 | OIT resolve and what follows it, in the scene | scene: load, store | accum, reveal (multisampled fetch), stencil == 2 | 6 | |
| A10 | Haze: blit of the scene's box (vr/vr_haze.cpp:329, 342), then the scene again | | scene colour, distances | hub only **[T]** | none in view |
| A11 | Half-size or reverse-order particles: extra targets, 1 to 2N+1 scopes, then the scene | RGBA16F cleared; depth-stencil shared | scene depth; colour target sampled while stencil is written | code only | little cover |
| A12 | Sun volume at half size, then the scene | RGBA16F half: clear, store | distances | 1, then 2 | no shafts |
| A13 | MSAA resolve: blit scene -> composite (gl_rmain.c:2236, 2241); invalidate depth only under ES | | scene | blit | no MSAA |
| A13' | TAA instead: compute mask (vr/vr_temporal.cpp:1448), compute resolve (1482), 1 draw back into the scene | motion attachment: cleared, stored | colour, depth, **stencil as a texture**, motion, histories | 1 | `vr_taa 0` |
| A14 | Bloom, 6 single-draw passes | R11F: fully written, no clear | composite colour | 6 | `vr_bloom 0` |
| A15 | **Late acquire**: `xrAcquireSwapchainImage` + `xrWaitSwapchainImage` (2457) | | | | |
| A16 | `GL_PostProcess` (gl_rmain.c:434-484) + `drawUi` (last frame's HUD, menu and text canvases) | swapchain image: invalidated under ES only, no clear on PC, stored | composite, bloom, palette, grade LUT 3D, canvases | 2 | |
| A17 | With a render scale < 1: A16 into the resample target, EASU into `eyeUp`, compose/RCAS + UI into the image | RGBA8 x2, swapchain | | 1 + 1 + 2 | `vr_render_scale 1`, dynres at its ceiling |
| A18 | UI again over the composite, for the mirror (2551) | composite: load, store | | 0 | eye not mirrored |
| A19 | `xrReleaseSwapchainImage` (2569) | | | | |
| A20 | Window mirror (2588 -> 1059-1131) | window composite | composite, bloom, LUT | 1 | window hidden; `vr_mirror 0`; the other eye |

After both eyes: `xrEndFrame` (2602) -> the spectator camera (2609-2618; a whole third view at `vr_spectator_scale`, paced by
`vr_spectator_rate` 60 Hz, never before the headset has its frame) -> the 2D canvas for the next frame (menu open: 25
draws **[T]**) + mipmaps -> gadget screen (16 draws) + mipmaps -> window post-process into FB 0 -> swap.

Foveation on PC: `GL_NV_shading_rate_image` enabled only while the scene or OIT FBO is bound (vr/vr_foveated.cpp:298-305),
R8UI image per eye, 16x16 pixel tiles, rates 1x1, 2x2, 4x4 (79-81), uploaded again when the gaze moves a tile (229-232).
Off when `r_refdef.scale` != 1 and under ES.

## 4. Path B: PC VR, single pass (multiview, `vr_stereo_single 1`, default 0)

Trace `vr1`: 75 binds and breakers, **420 draws (284 calls)**, 87 switches **[T]**.

| # | Pass | Attachments | Notes |
|---|---|---|---|
| B1 | Both views captured (vr/vr_stereo.cpp:2333-2347), one frustum holding both (vr/vr_stereo_single.cpp:359-439); cull, atlas, **2 cluster dispatches** | | |
| B2 | Multiview scene: 2-layer colour + depth, MSAA arrays, both layers cleared | `glFramebufferTextureMultiviewOVR` | only the world and brush models (bit 1) and alias models (bit 2), not the view entities (`vr_stereo_single_passes 3`, 867-877); still cut by gathers |
| B3 | Each eye then goes on in its own layer through a texture view: **75 draws + every A5..A20 pass**, clear and cull compute again | layer: load colour and depth | what is not ported: sky, liquids, particles, world text, translucency, decals, view entities |

Refused with a teleporter's view in sight (629-637), MSAA with a direct 2-layer image (638), TAA, twins still compiling. Cost on
the RTX 4090: GPU 0.1-0.3 ms worse than two-pass: the depth written layered loses the coarse early-Z for the passes after it
(STEREO.md:160-172 **[D]**).

## 5. Path C: the flat screen

`VR_FlatRenderView` (vr/vr_temporal.cpp:1513-1543) -> `V_RenderView` (view.c:974-1003) -> `R_RenderView` (gl_rmain.c:2346-2436).
Trace `flat`: 42 binds and breakers, 314 draws (178 calls), 53 switches; `flattaa` (0.75 scale + TAA): 44, 318 draws **[T]**.

| # | Pass | Target | Reads | Where |
|---|---|---|---|---|
| C1-C12 | as A0-A12 with the window's targets | window scene, OIT, half-size | same | |
| C13 | MSAA resolve by blit into a copy (or TAA compute + 1 draw) | flat colour copy | scene | gl_rmain.c:2236, vr/vr_flatlook.cpp:219-274 |
| C13' | Flat upscaling: warp draw, 2 edge self-blits, EASU, RCAS (or DLSS by compute) | RGBA16F window size | | gl_rmain.c:2275-2338, vr/vr_upscale.cpp:449-466 |
| C14 | Flat bloom, 6 passes | R11F | C13 | vr/vr_flatlook.cpp |
| C15 | Flat look (tone curve, grade) + crosshair | window composite | C13, C14 | 2 draws |
| C16 | Visor: **6 blits** window -> half (vr/vr_visor.cpp:1447-1458), 6 + 6 blur draws between two halves, visor and 2D over the composite (9 draws) | RGB10_A2 half x2, composite | composite | vr/vr_visor.cpp:1475-1600 |
| C17 | Window post-process (gamma, palette, dither) | FB 0, or HDR/bridge target | composite | gl_vidsdl.c:1773 |
| C18 | ImGui, HDR resolve, swap or D3D12 bridge | FB 0; shared D3D12 texture | | gl_vidsdl.c:1778-1796 |

Under water the 2D layer's coverage is kept in the window target's **alpha**: `VR_WaterUiMaskBegin` clears alpha alone with a
colour mask and a scissor, mid-frame (vr/vr_water.cpp:4468-4487).

HDR: `vr_flat_hdr 1` by default, used when the display is HDR (vr/vr_flathdr.cpp: RGBA16F window target, scRGB
R16G16B16A16_FLOAT present through the bridge). D3D12 bridge (vr/vr_d3dbridge.cpp): Reflex, HDR, DLSS and frame generation all
present through a DXGI flip swapchain with shared textures and a shared fence.

## 6. Path D: split screen (up to `MAX_SPLITSEATS` 4)

`SCR_DrawSeats` (iw/gl_screen_drawsbar.c:161), a seat at a time (73-132). Tiles: iw/gl_screen_seattiles.c:51-138. Trace
`split` (2 seats): 85 binds and breakers, 726 draws (446 calls), 126 switches **[T]**.

| Per seat | Shared by all | Notes |
|---|---|---|
| **the whole flat chain C1-C16**, its own shadow atlas pass (100 and 99 draws), cull, clusters, visor, 2D | the window's scene, OIT and side targets, used one seat after another; one window post-process at the end with a scissored draw per tile (gl_rmain.c:434-484) | one seat's env cube face a frame, seats in turn |

Consequences: the seat's clear is scissored (`R_Clear`, gl_rmain.c:1069-1078); targets are reused within a frame (a barrier
write -> read -> write between seats); y runs bottom-up in the tile arithmetic (gl_screen_seattiles.c:171).

## 7. Path E: the Quest

Preset rows: vr/vr_gfxpresets.cpp:60-162 (Quest 3 72 Hz / 90 Hz / Quest 2): `vr_render_scale` 0.9/0.75/0.65, `vr_dynres_min`
0.65/0.5/0.5, fight floor 0.55/0/0, `vr_xr_foveation` 3/3/1; MSAA, TAA, OIT, bloom, shadows, haze, water reflections, upscaling
0; D24; half-size particles 1.

### 7.1 E-direct: straight into the foveated swapchain image (the shipped path)

Chosen at vr/vr_stereo.cpp:2256-2273. **Falls back to the post-process path when any of these holds:** plain images,
single-pass without the 2-layer image or with a scene effect, SpaceWarp, split targets, resampling, drawn larger than the image,
an exposure or no in-tile grade (`!postInScene()`), `vr_bloom` != 0, OIT, under water.

| # | Pass (one eye; the trace of a real headset shows **one render pass an eye**, no loads, no depth store **[D]** ROUND25.md:11431) | Where |
|---|---|---|
| E0 | Compute, before any draw: clusters, clear commands, cull, 2 array merges | gl_rmain.c:1237-1241, iw/r_world_arrays.c:212 |
| E1 | `acquire` **before** the scene (2360) | vr/vr_stereo.cpp |
| E2 | FBO of that swapchain image: colour = the image, depth = the eye's D24_S8 renderbuffer; clear colour, depth, stencil; hidden area; pre-pass; world; models; sky; liquids; translucent draws alpha-blended (no OIT); particles; the view entities. Shaders tone-map and dither themselves (`VR_SceneTone` vr/vr_tonemap.cpp:923, `VR_SceneDither` 938) | vr/vr_stereo.cpp:2386-2410 |
| E3 | Sun volume reading the depth **in the tile** (`gl_LastFragDepthARM`, gl_shaders.h:3616-3647) | vr/vr_amb_sunvol.cpp:713-823 |
| E4 | `drawInTile`: grade, dither, bullet-time look, vignette by `GL_EXT_shader_framebuffer_fetch` (vr/vr_tonemap.cpp:227-264) | vr/vr_stereo.cpp:2414; skipped when only the dither was left (`vr_dither_in_scene 1`) |
| E5 | Gate transition's wash (2416); depth and stencil invalidated (2419, 741-757) | |
| E6 | UI (HUD, menu canvases) through `uiFbo`: the same image, colour alone, still the same pass on the tiler | 2536 |
| E7 | Unbind, `xrReleaseSwapchainImage` (2578-2584) | |

After both eyes: `xrEndFrame`; next frame's 2D canvas and gadget screen (each + mipmaps). No mirror, window targets are
16x16 tokens.

Not available on this path: anything that samples the scene's depth or colour: water distances (vr/vr_water.cpp:783), foam,
refraction, haze, depth-aware half-size particles.

### 7.2 E-post: through the post-process (under water, exposure, bloom or OIT on)

Trace `es` on the PC (`-glescompat -glesclipcontrol`, preset 1): 38 binds and breakers, 152 draws, 68 switches **[T]**.

| # | Pass, one eye | Attachments | Cost on a tiler |
|---|---|---|---|
| E'1 | compute x5 (as E0) | | outside the pass: free |
| E'2 | Scene, 61 draws | composite R11F + D24_S8: clear, **store both** | store colour + depth |
| E'3 | Shaft distances (1 draw) | R32F half | reads depth: resolve to memory |
| E'4 | Scene again, 0 draws | | nothing (the driver may skip it) |
| E'5 | Sun volume (1) | RGBA16F half | |
| E'6 | Scene again (2) | **load both, store colour** | a load + store |
| E'7 | Post-process + UI (2) | swapchain image | reads the whole scene from memory: 1.0 ms **[D]** QUEST_OPTIMISATIONS.md ledger 2233-2323 |

### 7.3 E-single: multiview into a 2-layer swapchain (off)

`vr_stereo_single 1` + `vr_xr_eye_array 1`: one array image acquired once, a multiview FBO (both layers), then each eye's layer
(vr/vr_stereo.cpp:2317-2332). GL cannot foveate it (the 2-layer depth texture has no foveation: QUEST_OPTIMISATIONS.md:3392-3398
**[D]**) and each eye's leftovers load the layer back. Result in section 12.4.

### 7.4 What ends a render pass mid-eye, by name

| Breaker | Where | On the Quest today | Cost known **[D]** |
|---|---|---|---|
| The gather compute between draws | r_world.c:631 | gone in ES (`vr_gl_one_pass 1`); still on PC, 4 an eye | ~0.25 ms each split (QUEST_OPTIMISATIONS.md:979-1027) |
| Array merges | iw/r_world_arrays.c:47 | dispatched before the clear, **planned from the last frame's calls** | |
| Bmodel overflow flush (more than 4096 calls: glquake.h:597) | r_world.c:795 | falls to the gather | |
| Water, shaft, foam distances | vr/vr_water.cpp:781-876 | not on direct; 1 on E-post | |
| Sun volume at half size | vr/vr_amb_sunvol.cpp:799 | in-tile on direct; 1 on E-post | |
| Refraction resolve | vr/vr_gfx_gl.cpp:3369 | needs OIT: off | |
| OIT | gl_rmain.c:2021, 2056 | off | 0.6-1.0 ms |
| Haze copy | vr/vr_haze.cpp:329, 342 | off | |
| Half-size and reverse-order particles | vr/vr_gfx_gl.cpp:2147, 2590 | **on in the preset (`vr_particle_halfres 1`)**: 2 more passes in dense smoke | |
| Bullet-time trails' scene copy | vr/vr_bttrails.cpp:596 | in bullet time | |
| MSAA resolve through memory | gl_rmain.c:2236 | MSAA off | ~100 ms a frame at 2x |
| TAA mask, resolve, apply | vr/vr_temporal.cpp:1448-1497 | off | |
| SpaceWarp's motion and depth pass | vr/vr_spacewarp.cpp:426-518 | off by default | |
| Buffer updates, 3D texture updates, mipmaps between draws (first use of a gun's image, wound bakes, permanent decals) | vr/vr_permdecals.cpp:1398, vr/vr_wounds.cpp:2512 | before the scene, but wound bakes at a model's draw can fall inside (not checked call by call) | |
| `eyecheck`'s read-back | vr/vr_eyecheck.cpp:227-252 | once a second until the answer is known | |

## 8. The rest of the frame's graphics

| Pass | Where | Attachments, load/store | Facts a port needs |
|---|---|---|---|
| Shadow atlas | vr/vr_lighting.cpp:2556-2985 | static: LOAD, **scissored `glClear` per light** (2829-2836), STORE; frame: CLEAR 0.0 (2876-2880), STORE | a viewport per light face, or **one layered draw with `gl_ViewportIndex` from the vertex shader** (`vr_shadow_layered 1`, 212-239, 881). Once a seat a frame; drawn again unculled if a portal view follows a culled pass (2558-2572). The atlas can be reallocated mid-session |
| Env cubes | vr/vr_envmap.cpp:663-720, 795-989 | per face CLEAR, STORE; mips by blit chain | the water cube swaps front and back when a round is done |
| Permanent decals | vr/vr_permdecals.cpp:1398-1499 | per (level, layer) LOAD, STORE, scissored to the slots' box | multiply quads, then blood with a MIN blend equation; the atlas grown by a blit per layer and level (1151-1161) |
| Wound masks | vr/vr_wounds.cpp:2512-2600 | per layer | RGBA8 and R8 array layers, D24_S8 for the wash; reverse-subtract blend; lines |
| Teleporter views | vr/vr_stereo.cpp:1354-1408 | own scene set, then a blit to the array layer | deeper levels first; each needs its own cull, clusters, frame UBO |
| Spectator camera | vr/vr_stereo.cpp:1451-1636 | a third scene set + a 384-wide preview with mipmaps | after `xrEndFrame`. **Not seen in a trace** (`vr_window_view 4` drew an eye): from the code |
| Desktop mirror | vr/vr_stereo.cpp:952-1131 | window composite | between the eyes for the left eye, after the right eye otherwise |
| 2D canvas and other panels | vr/vr_panel.cpp:973-1185, vr/vr_gfx_gl.cpp:3067-3138 | each CLEAR, STORE, mip chain | drawn after the eyes, **read by the next frame's eyes**: a cross-frame dependency |
| Runtime quad layer | vr/vr_panel.cpp:510-527, vr/vr_backend_openxr_frame.cpp:530-550 | blit canvas -> panel swapchain image | only when no eyes are drawn (menu with no map, console, loading); premultiplied alpha; at most 2 layers in all (462) |
| Loading panel | vr/vr_shaderload.cpp:175-800, iw/gl_vidsdl_loading.c | `glTexSubImage2D` into the panel image; window: blits | section 11 |
| Screenshots | gl_screen.c:1969-2093 -> iw/gl_vidsdl_loading.c:59-76 | `glReadPixels` of **GL_FRONT** (the frame shown) | synchronous |
| Eye shots | vr/vr_tonemap.cpp:266-326 | `glReadPixels` of the image, and the float scene | synchronous; forms 1, 2, 3 = final, before the resample, with UI |
| Gate picture | vr/vr_gatepicture.cpp:520-632 | RGBA16F square; PBO + fence read-back | the one asynchronous read-back |
| ImGui tools | vr/vr_imgui.cpp:404-468 | FB 0 after the post-process | |

## 9. Dynamic resolution

| Fact | Where |
|---|---|
| Targets stay at the ceiling (`vr_render_scale`); a frame draws the lower left part, in buckets of 0.05 | vr/vr_dynres.cpp:43; `useView` vr/vr_stereo.cpp:763-776 |
| Fed by GPU timestamps 2-5 frames late, never waited for: 6 slots | vr/vr_profile.cpp:207, 316-319 |
| Goes down at once when the lesser of two frames is over budget, 30 frames' settling; up with hysteresis 0.85 after 0.5-1 s; budget 0.85 x the display period | vr/vr_dynres.cpp:50-52, 250-478 |
| Every sampler of a target scales its UVs by drawn/allocated and must not read past the drawn edge | vr/vr_upscale.cpp:449-466 copies the last column and row within the same image for that |
| `vr_eye_subimage` (on under ES): the swapchain image's lower left part is submitted by `imageRect` instead of resampling | vr/vr_stereo.cpp:2131-2147, 2380-2383 |
| **The rect's origin**: GL's lower left. Vulkan's images start at the top left: the drawn corner, `imageRect` and every `glx/gly` sum flip (note by the critic: only under way B of MAP_GL_API.md section 4; way A keeps the sums, see MAP_GAPS.md 1.3) | gl_rmain.c:1015-1036, iw/gl_screen_seattiles.c:171 |

Vulkan: `renderArea` = the drawn part; the attachments keep their size. On the Quest the 864 x 448 bins of the foveated image make
the part's placement matter: the corner was 1.0-2.8 ms faster than the middle (QUEST_OPTIMISATIONS.md:2450 **[D]**).

## 10. Frames in flight, waits, synchronisation

| Item | Today | Where |
|---|---|---|
| Frames in flight | **3** (`FRAMES_IN_FLIGHT`), one fence a frame | gl_rmisc.c:945 |
| Per-frame upload ring | 8 MB host, persistent + coherent; 1 MB device ("reserve"); both grow x1.5 **mid-frame** by reallocating all 3 slots, the old buffers go to the frame's garbage list | gl_rmisc.c:968-1016, 1177-1225 |
| Wait 1 | `glWaitSync` on the previous frame, then `glClientWaitSync` up to 1 s on this slot's fence, `glFinish` on a timeout | gl_rmisc.c:1114-1127 |
| Wait 2 | `xrWaitFrame` (vr/vr_backend_openxr_frame.cpp:200) | the pace |
| Wait 3 | `xrWaitSwapchainImage`, infinite timeout; PC: after the scene is submitted ("late"), so it overlaps the GPU's work | frame.cpp:1128-1158, vr/vr_stereo.cpp:2286, 2457 |
| Wait 4 | `xrEndFrame`: ~1 ms of CPU on Virtual Desktop's GL path (an estimate, VULKAN_MIGRATION.md:171 **[D]**) | frame.cpp:433-608 |
| Wait 5 | swap: SDL, or the bridge's DXGI present | gl_vidsdl.c:1794-1796 |
| `glFinish` | r_speeds/`gl_finish` only (gl_rmain.c:2361, 2369); `timerefresh` (gl_rmisc.c:697); resource deletion (gl_rmisc.c:1064); mesh pool growth (iw/gl_mesh_pools.c:122); bridge tear-down (vr/vr_d3dbridge.cpp:2222). Corrected by the critic: three more, all measuring aids (vr/vr_lighting.cpp:2116 and 2133 only with `vr_shadow_stats`, 2407 in `layeredCheck`); 10 calls in all, and gl_rmisc.c:1127 is the time-out of wait 1 | |
| Synchronous read-backs in play | none by default: 1.00 sync a frame, the ring's fence (QUEST_OPTIMISATIONS.md:1689-1693 **[D]**; `vr_gl_sync_count`) | |
| At map load | reflection averages (vr/vr_envmap.cpp:385), prewarm's timers | |

`glMemoryBarrier`, complete (12 sites): gl_rlight.c:275; gl_texmgr.c:2637, 2685; r_world.c:225, 246, 632;
iw/r_world_arrays.c:245; vr/vr_temporal.cpp:957, 1450, 1483; vr/vr_upscale.cpp:704; vr/vr_dlss.cpp:551 (vr/vr_gfx_gl.cpp:2075 and
vr/vr_tonemap.cpp:856 for read-backs). **Every other dependency in this file (attachment -> texture) is implicit in GL and must become an image
barrier**: tables 3, 5 and 7's "Reads" columns are that list.

`glInvalidateFramebuffer`, complete (4 calls): vr/vr_stereo.cpp:752, 755 (depth-stencil), 2474 (eye image); vr/vr_spacewarp.cpp:448.
All ES only (`vr_gl_invalidate -1`).

`glBlitFramebuffer`: gl_rmain.c:2236, 2241; vr/vr_stereo.cpp:973, 1400; vr/vr_haze.cpp:329, 342; vr/vr_gfx_gl.cpp:3135, 3369;
vr/vr_upscale.cpp:460, 464, 536; vr/vr_visor.cpp:1458, 1600; vr/vr_flatlook.cpp:232; vr/vr_flathdr.cpp:970; vr/vr_d3dbridge.cpp:1789;
vr/vr_dlss.cpp:394, 639; vr/vr_dlssfg.cpp:365; vr/vr_permdecals.cpp:1161; vr/vr_shaderload.cpp:331, 353.

Compute dispatches, complete: gl_rlight.c:252, 264; gl_texmgr.c:2634, 2684; r_world.c:217, 222, 245, 631; iw/r_world_arrays.c:47;
vr/vr_temporal.cpp:1448, 1482; vr/vr_upscale.cpp:703; vr/vr_dlss.cpp:530, 550.

### OpenXR's order, which the submit points must follow

| Rule | Source |
|---|---|
| Every command that writes a swapchain image is submitted before `xrReleaseSwapchainImage` | **[V]** |
| The runtime may use our `VkQueue` inside `xrBeginFrame`, `xrAcquire/ReleaseSwapchainImage`, `xrEndFrame`: no submit from another thread then | **[V]** |
| The image is handed over and back in `COLOR_ATTACHMENT_OPTIMAL` | **[V]** |
| Framebuffers of a swapchain's images must be gone before the swapchain is destroyed; the backend keeps retired swapchains N frames (frame.cpp:640). Used in the wrong order, Meta's GL runtime crashed in `xrEndFrame` (vr/vr_stereo.cpp:2235-2249, 2309-2316) | code |
| Swapchains are remade mid-session for foveation level, eye scale, layer count (frame.cpp:156-177) | code |

## 11. The loading panel and its thread rules

| Rule | Where |
|---|---|
| All GL is on the main thread; worker threads only make data (`VR_LoadJobsJoinFrame` uploads their results on the main thread before the frame draws) | vr/vr_normalmaps.cpp:1286-1297, vr/vr_shaderload.cpp:686, 884, 898 |
| The panel is drawn from **inside** nested load calls (`VR_LoadPump`, `VR_LoadCount`), first after 1.0 s, then at most every 0.1 s | vr/vr_shaderload.cpp:581-582 |
| While it owns the window `SCR_UpdateScreen` returns at once | gl_screen.c:2344 |
| It opens and submits its own OpenXR frame: the quad layer over no eyes, or over the eyes' last images released again (`gatetransition::holdOrFill`); a frame already open is ended first | vr/vr_shaderload.cpp:183-201, frame.cpp:114-120 |
| The window's backdrop is `glReadPixels` of the last frame from GL_FRONT | vr/vr_shaderload.cpp:229-268 |
| Shaders pending: frames "Compiling shaders N/M", 8 ms of program submits a frame | vr/vr_shaderload.cpp:48, 439 |

A Vulkan frame object must therefore be safe to **end early and open again** from the middle of a load, and the last presented
image must be kept (no front buffer to read).

## 12. The numbers to beat

### 12.1 PC VR, RTX 4090

Mock headset (no compositor, no transport), Release or ThinLTO, `bench.sh` exclusive and paced, 900 frames x 3, both eyes,
timestamps read later (BENCHMARKS.md:23-107). GPU = `gpu_3d_ms`, all views.

| Scenario, eyes, build | CPU p50 / p95 / p99 | GPU p50 / p95 / p99 | Source **[D]** |
|---|---|---|---|
| combat_48, 2048, two-pass | 2.60-2.67 / 4.42-4.45 / 4.87-5.19 | 4.15-4.38 / 5.46-5.85 / 6.37-6.74 | STEREO.md:153 |
| combat_48, 2048, single-pass | 2.51-2.55 / 4.27-4.31 / 4.86-4.91 | 4.45-4.46 / 5.95-6.20 / 7.13-7.27 | STEREO.md:155 |
| play_e1m1_fight, two-pass | 1.51 / 1.96-1.98 / 2.76-2.82 | 3.41-3.42 / 4.48-4.81 / 4.90-5.27 | STEREO.md:156 |
| the same scenes' passes, 2026-12-07 | | single-pass 3.90 against two-pass 3.79 | STEREO.md:246-252 |

At Virtual Desktop's Ultra (2688x2784), 120 Hz (budget 8.33 ms), 2026-10-25, with the spectator camera at 1.5
(archive/BENCHMARKS_LOG.md:403-543 **[D]**):

| Scenario | GPU p50 | p99 | CPU avg |
|---|---|---|---|
| idle_e1m1 | 2.21 | 3.03 | 0.66 |
| fight_ad_tears | 2.79 | 4.32 | 2.37 |
| lights_32 | 3.11 | 3.95 | 1.22 |
| armed_16 | 3.73 | 6.48 | 2.40 |
| particles_dense | 4.25 | 6.10 | 2.88 |
| crowd_ad_40 | 4.85 | 8.18 | 3.17 |
| combined | 7.73 | 11.90 | 9.00 |

Where it goes, `combined`: world 2.66, alias 2.27, particles 1.39, spectator 1.26, haze 0.53, shadows 0.31, translucent 0.18, bloom
0.13, post-process 0.10. The world is 54-62% of a normal frame (VULKAN_MIGRATION.md:29). **The passes that Vulkan can merge or
drop cost little on this card** (bloom + post + water + translucent ~0.5 ms): the PC gain must come from the CPU side
and from world shading, not from pass structure.

### 12.2 PC flat, RTX 4090, 3440x1440, 90 Hz, 2026-12-03 (archive/BENCHMARKS_LOG.md:695-735 **[D]**), CPU busy / GPU ms

| Scenario | 1 seat | 2 seats |
|---|---|---|
| play_e1m1_fight | 2.31 / 1.84 | 3.18 / 2.06 |
| play_e1m1_lights | 2.80 / 2.16 | |
| play_ad_tfuma_fight | 6.68 / 2.12 | 9.98 / 3.22 |
| gore_blast_crowd_32 | 4.55 / 2.33 | |
| armed_16 | 4.14 / 2.78 | 5.97 / 3.15 |

### 12.3 Quest 3, 72 Hz (13.89 ms), shipped preset, on the device

Method: measurement APK, unworn, fixed seeds, 216- or 432-frame blocks, `vr_profile 1`; whole-frame GPU timestamps. **GPU scopes
inside one render pass mean nothing there: a cost is found by leaving the thing out** (QUEST_OPTIMISATIONS.md:3159-3165).

| Scene (2026-12-01, dynres free) **[D]** 3167-3176 | CPU busy / period | GPU at scale | Late |
|---|---|---|---|
| hip1m1, 69 awake | 8.0 / 13.9 | 5.3 at 1.00 | 0% |
| vrtutorial | 6.3 / 13.9 | 5.75 at 1.00 | 0.5% |
| vrstart hub | 7.6 / 13.9 | 11.0 at 0.80 | 0% |
| e1m1 gib fight | 12.1 / 15.4 | 14.2 at 0.55 | 3.5% |
| ad_magna, all awake | 12.1 / 17.9 | 15.8 at 0.55 | 3.5% |
| ad_sepulcher, all awake | 28.5 / 29.3 | 17.2 at 0.55 | 96% |
| ad_tears, start | 20.9-22.2 / 21.2-22.6 | 11.9 | 81% |

2026-12-22 (3425-3460): the marks split took vrstart's bridge 13.73 -> 11.54, e1m1 10.68 -> 8.22, ad_tears 13.84 -> 11.30 ms of GPU
at a fixed scale. `xr submit` 0.47-0.52 ms of CPU a frame.

### 12.4 What the Quest's passes are worth **[D]**

| Change | GPU ms | Source (QUEST_OPTIMISATIONS.md) |
|---|---|---|
| Post-process pass removed (straight into the image) | -1.0 | ledger 2233-2323 |
| Direct + one pass an eye + foveation High against post-process + gathers, gib fight at 0.65 | 16.3-17.3 -> 12.9-14.1 | 2447-2448 |
| One pass alone, no foveation | 0 to -1.4 | 2447 |
| MSAA 2x resolved through memory | +100 | ledger |
| OIT | +0.65 to 1.0 | ledger |
| 64-bit instead of 32-bit float scene | +1.4 | 979-1027 |
| D32F instead of D24 | +0.4 to 1.2 | preset's note |
| World geometry (vertices walked per bin and per eye): ad_magna's world 11.4 of 19.2 ms, a constant fragment shader saves 0.2 | | 3231-3248 |
| Single-pass into the 2-layer image, unfoveated, leftovers per layer: hub +2.0, ad_magna +0.3, ad_tears +0.2 GPU; CPU -1.0 to -1.3 | | 3400-3418 |
| A bin costs ~0.25-0.3 ms however few its fragments | | ROUND25.md:11539 |
| LRZ kills nothing: `GL_BLEND` is always enabled, a depth write with blending on ends LRZ for the pass; the opaque pass's models end it again | measured under Vulkan: a pass without it x1.72; `blendEnable` with ONE and ZERO keeps it, a stencil write that later draws don't repeat ends it ([PROBES.md](PROBES.md), 4.4) | ROUND25.md:11616-11658 |

## 13. Proposal: the Vulkan scopes **[P]**

Rules for all: dynamic rendering (core 1.3 on both targets, CAPS.md) except where the tile must be read; sync2 barriers named per
row; one timeline semaphore; opaque pipelines with `blendEnable = FALSE` (LRZ); depth `D32_SFLOAT_S8` on PC, `D24_S8` on the Quest.
Load: C clear, L load, D don't care. Store: S store, D don't care, R resolve.

### 13.1 Before any scope: all compute and texture-space work of the frame, one block

| Order | Work | Barrier after |
|---|---|---|
| 1 | Uploads (host-visible ring; no staging on the Quest) | host/transfer -> vertex, index, uniform, compute |
| 2 | Decal, wound and env-cube bakes (moved out of the views; each layer's scope with `renderArea` = the slots' box) | colour write -> fragment sampled |
| 3 | For each view: clear commands, cull, clusters, **the gather or merges for every bmodel call of the view** | compute write -> indirect read, index read, fragment storage read |
| 4 | Shadow atlases | depth write -> fragment sampled |
| 5 | Teleporter views, deepest first, **drawn straight into the array layer** (no blit) | colour write -> fragment sampled |

The gather must know all calls before the scene begins. Its shader (gl_shaders.h:4280-4325) only copies the cull's index count
and sets the instance range the CPU already knows, so the clean form is: the CPU writes complete commands but `indexCount`,
and the cull writes each count to the places that need it, or the calls are recorded first and the scope opened after.

### 13.2 PC VR (two-pass = the same list once an eye; single-pass = once, `viewMask 0b11`, 2-layer attachments)

| Scope | Colour | Depth-stencil | Extra | Barrier before | Replaces |
|---|---|---|---|---|---|
| V1 opaque: hidden area, pre-pass, world, models, sky, opaque liquids, opaque particles | scene MSAA: C -> S, **resolve into `resolved_scene`** when a refraction or haze reader is in view | C -> S, **resolve SAMPLE_ZERO into a 1x depth** when a depth reader is in view (added by the critic: on the Quest 3 `independentResolve` and `independentResolveNone` are 0, so stencil must be resolved too, with the same mode: SAMPLE_ZERO or MIN) | shading-rate attachment | 13.1's | A4 (4 scopes), A7's blit |
| V2 distances (half) | R32F: D -> S | none | reads 1x depth | depth attachment -> sampled | A6 |
| V3 sun volume, half-size particles | RGBA16F half: C -> S | none | reads distances | R32F -> sampled | A11, A12 |
| V4 OIT | accum C -> S (or MSAA), reveal C -> S | L -> S (depth read only, stencil written; corrected by the critic: with `vr_ghost_hands` on, default 0, a ghost hand writes depth here, r_alias.c:976-997: MAP_GAPS.md 2.3) | shading rate | `resolved_scene` -> sampled | A5, A8. Opened **only if a translucent call was recorded**: that replaces the lazy clear |
| V5 OIT resolve, haze, VR particles, beams, composites of V3 | scene: L -> **D with R into composite** | L -> D (S under TAA) | reads accum, reveal | colour -> sampled | A9, A10, A12, A13's blit |
| V6 TAA (compute mask + resolve) | none | | stencil by a stencil-aspect view | colour, depth, motion -> compute | A13' |
| V7 bloom x6, or 2 compute dispatches | R11F: D -> S | none | | | A14 |
| submit 1; then acquire + wait | | | | | A15 |
| V8 post-process + UI | swapchain image: **D -> S** | none | | composite, bloom, canvases -> sampled | A16. Upscaling adds one scope before it (EASU or NIS compute) |
| submit 2; release; `xrEndFrame` | | | | | A19 |
| V9 window: mirror or spectator, 2D canvases, window post, ImGui, present | | | | | submit 3 |

Haze: its copy reads the scene after the OIT resolve; either split V5 there, or let haze sample `resolved_scene` from V1 (it would miss
translucents behind it: a look change to be asked about).

Per eye, today's 16 drawing scopes + 2 blits (vr2, bloom included) become 5 + bloom's 6 (or 2 dispatches) + 1.

### 13.3 The flat screen and split screen

As 13.2 without V8's swapchain wait. Flat look, bloom's composite, tone curve, gamma, palette and dither can be one draw into the
composite. The visor's 6 blits + 2 blurs: one downsample (compute or 1 scope) + 2 blur scopes. Split screen: each seat's
block of compute and its shadow lights batched first (13.1 for all seats), then a V1..V5 run per seat with `renderArea` =
its tile, targets sized for the largest tile.

### 13.4 The Quest

Target: **one render pass for both eyes.** A `VkRenderPass` object, not dynamic rendering, when the tile is read: the Quest 3 has no
`VK_KHR_dynamic_rendering_local_read` and no `rasterization_order_attachment_access` (CAPS.md:30-35).

| Subpass | Attachments (all with `viewMask 0b11`) | Content |
|---|---|---|
| Q0 opaque | T0 scene colour, **transient, lazily allocated**: C; T1 depth-stencil D24_S8, transient: C; fragment density map from the runtime | hidden area, pre-pass, world, models, view entities, sky, opaque liquids, opaque particles, world text |
| Q1 translucent | T0 blended; T1 **read-only depth + input attachment** (corrected by the critic: the stencil is still **written** here, by `State::once` bit 0x80, vr/vr_gfx_gl.cpp:1876-1904, and by the OIT and reactive bits when they are on: the layout is `DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL`, not `DEPTH_STENCIL_READ_ONLY_OPTIMAL`; and a solid ghost hand **writes depth inside the translucent block**, r_alias.c:976-997, when `vr_ghost_hands` is on (default 0): then Q1 cannot be depth read-only, MAP_GAPS.md 2.3) | liquids, decals, particles, sun volume and soft edges reading the depth in the tile |
| Q2 finish | T0 as input attachment; colour out = the swapchain's 2-layer image: load D, store S | tone curve, exposure, grade, dither, vignette, bloom-free look, then the UI canvases and menu |
| end | T0, T1: store D | |

| What it gives over GLES | Because |
|---|---|
| Foveation with multiview | the density map covers the pass, so the depth layer problem (7.3) goes |
| An HDR scene on the direct path (exposure and tone curve per pixel once, right blending) | T0 is never the 8-bit swapchain image; it costs tile memory only, but **more bytes a pixel make smaller bins**: 32-bit T0 + D24_S8 + the image's 32 bits |
| MSAA 4x | T0, T1 multisampled and transient, resolved at the subpass's end into a transient 1x colour: never through memory |
| The world's vertices once an eye pair | multiview; the biggest GPU lever known (12.4) |
| Fewer reasons to leave the direct path | exposure and under-water tint fit in Q2; **the under-water wobble does not** (it samples neighbours), nor do bloom, refraction, haze |

| Pass today | Can it merge into the one pass? |
|---|---|
| Post-process, grade, dither, vignette, gate wash | yes, Q2 |
| UI and menus over the eyes | yes, Q2, still at the scene's foveation: check text at High (today the same) |
| Sun volume | yes, Q1 |
| Shaft and foam distances | yes, Q1, for the pixel's own depth; not for neighbour reads |
| OIT | accum and reveal as two more transients + a resolve subpass: possible, measure against 0.65-1.0 ms today |
| Half-size particles, haze, refraction, bloom, TAA | no: other sizes or neighbour reads. Keep off, or a second pass |
| Clusters, cull, merges, canvases, decal and wound bakes | no: before the pass |
| Shadow atlas | no: its own pass before |

Fallback for effects that need the scene (under water, bloom): the same Q0-Q1 with T0 stored (S), then a post-process pass as today.

Submission: 13.1 + the pass in one submit after `xrWaitSwapchainImage`; the next frame's canvases in a second submit after `xrEndFrame`.

### 13.5 Load/store ops that need care

| Case | Rule |
|---|---|
| The drawn part smaller than the image (dynres) | `renderArea` = the part; `loadOp D` leaves the rest undefined: nothing may sample it, `imageRect` must match exactly |
| Static shadow atlas | L + `vkCmdClearAttachments` with the tile's rect |
| Alpha-only clear of the 2D mask (vr/vr_water.cpp:4468) | `vkCmdClearAttachments` ignores the colour write mask **[V]**: draw a quad with an alpha-only mask |
| Edge self-blit (vr/vr_upscale.cpp:449-466) | regions must not overlap, layout GENERAL **[V]**; better: clamp the UVs in the shader |
| Reverse-order particles: colour sampled while the stencil is written | alternate scopes with barriers, or drop it for a compute form; not on MSAA |
| Cleared targets still read by the other eye's post on a tiler | cost ~10 ms in GL (vr/vr_stereo.cpp:727-730); with transients the case disappears |

## 14. The traces

`scratch/frame_trace.sh <case>` through the kit's `run.sh` with the mock headset (hidden, muted), `vr_gl_passes 1`; logs
`scratch/frame_trace_<case>.log` (not committed). Counts are framebuffer binds + breakers in one frame.

| Case | Binds and breakers | Draws (calls) | Program switches | Set-up |
|---|---|---|---|---|
| vr2 | 74 | 568 (296) | 99 | e1m1 start, two-pass, MSAA |
| vr1 | 75 | 420 (284) | 87 | `vr_stereo_single 1` |
| taa | 66 | | | `vr_taa 1` (no MSAA) |
| up | 78 | | | `vr_render_scale 0.7`, FSR |
| spect | 73 | 560 | | `vr_window_view 4` (an eye mirror, no spectator view) |
| flat | 42 | 314 (178) | 53 | `-flatscreenmode` |
| flattaa | 44 | 318 (182) | 57 | TAA, 0.75 scale, FSR |
| split | 85 | 726 (446) | 126 | 2 seats |
| portal | 74 | 1018 (702) | 276 | start map; **no gate view appeared** |
| es | 38 | 152 (152) | 68 | the Quest preset on the PC, `-glescompat` |
| hub | 84 | 1531 (956) | 173 | vrstart: haze copy, 216 shadow draws, 2 `glBufferSubData` between the atlas and the clusters |
| menu | 77 | | | VR settings open |

## 15. Not read, not verified

- Not traced: a teleporter view, the spectator camera, reverse-order and half-size particles, SpaceWarp, DLSS, HDR, the loading
  panel, `vr_eye_subimage` on the PC. Those rows come from the code.
- The Quest's direct path was read, not run here (it needs `VR_Android()`); its render pass count is the docs' headset trace.
- Read in part only: vr/vr_visor.cpp, vr/vr_gatepicture.cpp, vr/vr_gatetransition.cpp, vr/vr_dlss*.cpp, vr/vr_d3dbridge.cpp, vr/vr_wounds.cpp,
  vr/vr_bttrails.cpp, vr/vr_imgui.cpp (the lines cited and their surroundings).
- `fragmentDensityMapNonSubsampledImages` and the density map's texel size on the Quest 3: `scratch/caps/quest3_vkjson.json` does not
  hold them. If the feature is absent, every attachment of the pass must be created subsampled, and a stored one can only be
  sampled through a subsampled sampler **[V]**: this decides how the fallback path (13.4) reads a stored T0.
- Whether the runtime offers `XR_FB_foveation_vulkan` and a 2-layer density map: not queried.
- `layeredShadingRateAttachments` on the PC (a rate image per eye under multiview): corrected by the critic, settled: **yes** on the RTX 4090, texel size 16x16 (min and max), the same as today's NV image.
- No timing was taken for this map. All milliseconds are the docs', of the dates given.
