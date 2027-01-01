# Map: the VR module's own passes (`Quake/vr`, without `external` and `iw`)

Taken 2026-12-25 from branch `agent/vulkan` by reading the code and by scripts in `scratch/` (`vrpass_census.py`, `vrpass_skeleton.py`,
`vrpass_build.py`). Line numbers are that tree's. Paths without a folder are in `Quake/vr/`; `gl_*.c`, `r_*.c` are in `Quake/`.
"Trace" is `scratch/frame_trace_hub.log` (`vr_gl_passes`, the hub in the mock headset, two views, MSAA on) and
`scratch/frame_trace_es.log` (the GLES path on the PC, e1m1), both made by another mapper's `frame_trace.sh`. Section 9 says what was not read.

**Size of the area.** 147 files call GL: 989 raw `gl*` names, 1133 `GL_*Func` pointers, 654 engine wrappers (`GL_SetState`, `GL_BindNative`,
`GL_Upload`...), 1115 `gfx::` uses. 49 of the 147 have `gfx::` uses only. In every table the counts column is `raw/Func/wrapper/gfx`.
"Raw" counts names by pattern, so `gfx::glProgram(` and names like `glProbe(` are in it.

## 1. The seam: `vr_gfx.hpp` + `vr_glutil.hpp`

`vr_gfx.hpp` is engine-free (its header says a port implements that file again: vr_gfx.hpp:6-9); `Texture` is an `unsigned` GL name (28).
`vr_glutil.hpp` includes `q_gl.h` (6) and hands out GL names, `GLenum` formats and bound state: it is **not** API-free, and 25 files hold its targets.

### 1a. `vr_gfx.hpp`: every type and function

| Function or type | Line; body in vr_gfx_gl.cpp | Callers | How often |
|---|---|---|---|
| `Vertex` (pos, uv, float4 colour, soft: 40 bytes) | 30 | 216 uses, 33 files | CPU-built each frame, or static |
| `Shade` Color 0, SoftEdge 1, Texture 2, TextureCutout 3, Screen 4, Hologram 5 | 38 | 69 uses, 28 files | |
| `Blend` Opaque, Alpha, Premultiplied, Modulate, Additive | 57 | 85 uses, 28 files | |
| `State` (shade, blend, depthTest, depthWrite, params, screen, trueColor, frame, glass, taper, inkAlpha, lodBias, sceneDistances, retro, once, flatModelFov, prevFromNow) | 66 | 20 named uses in 13 files; the rest build it inline | |
| `draw(Span<Vertex>, mvp, State, tex)` | 111; 1930 | 72 calls (both forms) in 29 files; text3d alone 20 | trace: 34 a frame in the hub, 12 on the ES path (vr_gfx_gl.cpp:1908) |
| `ownMotionWritten(State)` | 115; 1920 | text3d 279 | per screen batch |
| `StaticTriangles`, `upload`, `draw(StaticTriangles)` | 119-127; 1944, 1972 | stereo 1241/1257 (hidden area), 1813-1829 (LRZ probe) | upload on change, draw per eye |
| `StorageBuffer`, `upload`, `update`, `bindStorage` | 131-141; 1981, 2007, 2018 | decals 2584-2817, 4101-4103; permdecals 1230-1281, 1526; geomod_draw 137/152 | on change; bound per view |
| `bindTexture(unit, tex)` | 143; 2026 | decals 4104 | per view |
| `ParticleInstance` (96 B), `ParticleBatch`, `particleSupportBounds`, `uploadParticles`, `drawParticles`, `drawParticlesHalf`, `ParticlePass`, `ParticleSplit`, `readParticleWaste`, `halfTargetsMade`, `underTargetsMade`, `releaseSceneTargets` | 151-231; 2031-2700 | only particles (1024, 2078, 2225, 2919, 2923) and stereo (1889, 1941-1978) | one upload a frame, 1-2 draws a view |
| `TubeRing` (96 B), `TubeBatch`, `uploadTube`, `TubeBraid`, `drawTube`, `prepareTube` | 239-286; 2712, 2787 | 15 uploads and 15 draws in 10 files (adtank, cellcord, chainsaw, climbrope_view, dynamite_fx, flail, flashlight, ladders_client, lighter_pose, magholster); prepareTube main 2528 | upload once a frame, draw per view |
| `BentVertex` 32 B, `CurveSample` 48 B, `BentBatch`, `uploadBent`, `BentDraw`, `drawBent` | 297-330; 2818 | rope 888/894/905 only | while the grapple is out |
| `sceneViewProjection`, `sceneCamera` | 333, 336; 2880 | 42 uses in 24 files; 21 in 13 | per draw; no GL: the engine's view globals |
| `fontTexture`, `fontGlyph`, `picTexture` | 341-345; 2887, 2895 | text3d, takes | per text batch |
| `begin2D(target, w, h)` / `end2D` | 355; 2926, 2948 | 16 pairs in 12 files | when a screen's picture changed (trace: the gadget's, each frame, 16 draws + mipmaps) |
| `onGameDirChanged` | 360; 1756 | gamedir 404 | on a game change |
| `Picture`, `ensurePicture`, `updatePicture` | 364-374; 3141, 3162 | doom, humstudio, menu_icons, toolgun_icons (6 + 6 calls) | Doom's screen while it runs; else once |
| `draw2D::color/fill/pic/text/picture`, `beginSignature`... | 377-392; 2980-3060 | gadget*, text3d, touch, doom, arenacards, toolgun_panel (52 calls) | inside begin2D |
| `beginCanvas` / `endCanvas`, `applyCanvasBlend` | 397-403; 3067, 3098, 3110 | panel 990/1039, 1045/1128, 970 | each frame with a UI layer |
| `copy(target, image)`: a blit into a swapchain image | 406; 3124 | panel 520 | each frame with a UI layer |
| `createTexture`, `destroyTexture` | 411-416; 3175, 3213 | mock 2500/2099, decals 945, particles 1025, shootlights_client 469/570/128 | at a map load |
| `glProgram(vs, fs, name)` | 420; 1761 | 33 calls in 17 files: bloom 189-192, bttrails 585/837, dynres 529/554, envmap 613, flathdr 203/207, flatlook 167, foveated 519/560, gatepicture 1053, gatetransition 529, haze 836/932, lighting 183/188/230/237, permdecals 1433/2245, ropeshadow 223, stereo 963/1855, tonemap 242/491/530, visor 1380/1403, water 776 | at start-up, else at first use |
| `precompilePrograms` + the modules' own | 425-469; 3277 | `VR_PrecompilePrograms` 3287; Begin/Poll 3295/3307 | once, at start-up |

`extern "C"` part of vr_gfx_gl.cpp, called by the engine and by other passes:

| Function | Line | What it hands out |
|---|---|---|
| `VR_OpaqueSceneTexture` | 3337 | the opaque scene's colour, only under OIT: `resolved_scene` with MSAA, else the scene's or composite's colour |
| `VR_BindOpaqueScene` | 3358 | on unit 6 (r_world.c:1436); with MSAA it resolves by a blit in the middle of the translucent pass, once a view |
| **`VR_SceneTarget`** | 3381 | framebuffer, colour, depth, samples, viewport of the scene being drawn. Users: water 890/4408, haze 816, bttrails 543, foveated 423, amb_sunvol 751, particles (gfx_gl 2151/2408/2470/3367). Gives 0 for the window's own framebuffer and colour 0 for an eye drawn straight into its swapchain image |
| `VR_NativeTextureDeleted` | 3413 | drops framebuffers that hold a deleted texture (GL reuses names) |

### 1b. `vr_glutil.hpp`

| Function | Line; body in vr_glutil.cpp | Callers | What it becomes |
|---|---|---|---|
| `fullscreenTriangleVs` | 16 | 15 uses in 14 files | one shared vertex module; the y direction decided here once |
| `linkProgram`, `compiled` | 27, 31; 733, 646 | dlss 312-314, gfx_gl 1012/1769, spacewarp 176-202, temporal 551-576, upscale 255-280 | shader modules + pipeline objects |
| `beginDeferredChecks`, `endDeferredChecks`, `deferredComplete`, `ownDeferred`, `reportFailures` | 40-51; 651, 692, 666, 658, 681 | ownDeferred 31 calls in 14 files; reportFailures main 2551 | pipeline builds on job threads. The failure contract (owner's program 0, its flag set, pass skipped or fallback taken) stays |
| `boundFramebufferComplete` | 54; 781 | haze 292 | goes |
| `textureName`, `framebufferName`, `topUpNames`, `labelLater`, `writeLabels`, `forgetLabel` | 58-66; 790-929 | gatepicture 764/766, main 2552, vram 65, gfx_gl 3415 | go: they work round a driver that waits in `glGen*`/`glObjectLabel` |
| `drawNoColour` | 69; 215 | gfx_gl 2221, glsafe 1864, glutil 1041 | no colour attachment |
| `readBuffer(target, ofs, size, out)` | 73; 221 | gfx_gl 2077, glsafe 1861, permdecals 1933, temporal 1024, tonemap 693/858, water 1485 | copy + fence wait; takes "the buffer bound to target": must take a buffer |
| `clearTexture` | 77; 258 | temporal 679, glsafe 1862 | `vkCmdClearColorImage`, outside a render pass |
| `readTexImage`, `readTexImageSame` | 87, 92; 563, 606 | humlook 925, envmap 1166, lighting 2499 | image copy + fence wait; the ES form (framebuffer read, R32UI depth copy, 304-418) goes |
| `RenderTargetFormat` {`GLenum internalFormat`, mipmaps, depth, shadowCompare, clampToEdge, maxLevel0, fboName} | 95-104 | 35 uses in 23 files | image + sampler description; `shadowCompare` is a GEQUAL compare sampler |
| `RenderTarget` {tex, fbo, width, height, levels}, `ensure`, `destroy` | 108-121; 989, 931 | 65 uses in 25 files | **the object every effect owns.** `ensure` leaves its framebuffer bound and unit 0 empty (117), and callers draw on that |
| `targetsMade`, `targetsMadeByName`, `renderTargetTest` | 125-127 | main 1357/1427/1709, stereo 1943-2001, glsafe 2003 | stay (tests read them) |
| C: `VR_GLGetTexImage` 1103, `VR_GLReadTexImageSame` 1108 | | gl_texmgr.c 599/606; iw/gl_texmgr_imagehash.c 47/81, _reloadalpha.c 49, _upload.c 210, _variants.c 190; dlightmap 1465/1509, envmap 366/1127, lighting 2327, pbr 427/467, textweaks_test 81, worldui 1238 | the texture manager itself reads textures back: keep a blocking read |

### 1c. Is it the right seam?

| Part | Verdict |
|---|---|
| `draw`, tubes, bent mesh, particles, canvas, 2D, pictures, `createTexture`, `copy` | **Yes.** 49 files compile unchanged if `Texture` stays a 32-bit handle (0 none) and `State` keeps its meaning |
| `RenderTarget`, `RenderTargetFormat` | Yes, with a new inside: callers name `GL_RGBA8`, `GL_RGBA16F`, `GL_R11F_G11F_B10F`, `GL_DEPTH_COMPONENT32F` and bind `.tex` and `.fbo` themselves |
| `glProgram` and the `GL_*Func` calls after it | **No seam.** The 17 `glProgram` files, the 5 `linkProgram` files and the users of `glprogs.*` set uniforms by location, bind textures by unit, set blend by hand and draw. They need a new layer: pass (targets, load, store), program with a declared state key, bind list, push block |
| Missing in both headers | samplers (3 private GL sampler objects: water 691, bloom 313, stereo 999), compute dispatch, barriers, copies, blits, resolves, queries, async readback, render pass scope, viewport and scissor, storage images, ring uploads (`GL_Upload` is the engine's) |

## 2. `vr_gfx_gl.cpp` in depth

| Part | Lines | Facts for the port |
|---|---|---|
| Program table | 999, 1416, 1631 | `programs[6 shades][blended][retro]` by `#define MODE/BLENDED/RETRO`; made at first use or at start-up |
| Other programs | 1254, 1546, 1673, 2827 | `particleProgram[2][11]`, "vr tube", own motion, "vr bent mesh", and the composites of half-size and reverse-order particles (1326-1381) |
| Uniform locations | 79-247, 1019-1042, 1564-1608 | 0 to 99. The portal clip alone is count + eye + 24 vec4 (135-139: 64-89), the particles' `Support` 16 vec4 (1031: 40-55), the screen look 16-22. **Both blocks exceed or fill 256 bytes of push constants** (CAPS.md): they belong in a uniform buffer; `MVP` + the per-draw rest fits |
| Location clashes | 160/209, 210/1025 | 9 is `RetroSet` in one program and `Rust` in another, 10 `Flat` and `Pass`: locations mean something per program only |
| Blend | 1789-1914 | `GL_SetState(GLS_BLEND_ALPHA)`, then a raw `glBlendFunc`, put back after (1914, 2460, 2692). Premultiplied ONE/1-SRC_A; Modulate DST_COLOR/1-SRC_A; Additive SRC_A/ONE; "under" 1-DST_A/ONE (2261); canvas separate SRC_A, 1-SRC_A, ONE, 1-SRC_A (3120) |
| `State::once` | 1861-1904 | stencil 0x80: four bands of the soft edge in turn, then the same vertices with the colour mask off to clear the bit |
| Own motion | 1673-1700 | the same vertices again into colour attachment 1 alone, `glPolygonOffset(toward, toward * 4)` |
| Storage binding 0 | 2441-2458, 2763-2777, 2856-2870 | particles, tubes and the bent mesh **borrow SSBO 0** (the scene's lights) and put it back with `GL_GetShaderStorageRange` (gl_rmisc.c:845) |
| Reverse-order particles (`vr_particle_saturate`) | 2147-2310 | single-sampled scenes. RGBA16F target + the scene's own depth/stencil. For each batch (1..64): draw with stencil NOTEQUAL the mark, then through a second framebuffer (depth/stencil only) read the colour and REPLACE stencil bits 0x7c where it is opaque: **two target switches a batch**; then composite over the scene |
| Half-size particles | 2466-2515, 2590-2700 | RGBA16F half target cut by the scene distances, then a composite that samples the scene's **depth texture** (unit 2) while drawing into a colour-only framebuffer with the scene's colour |
| Waste counter | 151-156, 2068, 2374 | SSBO 13, atomics in the fragment shader with early tests (debug only) |
| Temporal block | 1648 | UBO 7: every scene program takes the jitter |
| Static buffers | 1944-2015 | orphaned with `glBufferData`; `update` writes in place while frames in flight may read (2007): GL hides the hazard, Vulkan does not |
| 2D targets | 2926-3120 | swaps the engine's `glcanvas`, calls its `Draw_*`, `GL_GenerateMipmap` at the end (2964, 3105); anisotropy and LOD bias set on the texture (3079-3085; none on ES) |
| Multiview | | **no gfx program has a multiview twin** (../STEREO_LOG.md 180-229): with single-pass stereo they are drawn once a layer |

## 3. The order inside one view, and where the scene's render pass breaks

`R_RenderScene` (gl_rmain.c:2081-2177). Bold: the VR module's.

| # | Step | Target | Break of the scene pass |
|---|---|---|---|
| 1 | clear, **`VR_LrzProbe`**, **`VR_DrawHiddenArea`** 2097, **`VR_DrawPortalMask`** 2098 | scene | |
| 2 | opaque world and models | scene (+ motion attachment 1 with TAA/SpaceWarp: temporal 732, toggled 1264/1288/1295) | compute "gather indirect draws" between draws: 4 a view in the trace |
| 3 | opaque particles; **`VR_DrawSceneOpaque`** 2117 = text3d 2535-2791: gadget, lighter, flashlight, chainsaw, adtank, magholster, cellcord, flail, dynamite, rope, climbrope, ladders, grass, moss, permanent check, decals, carvedtext, shootlights, shadows, then text panels, screens, glyphs | scene | |
| 4 | sky (stencil bit 1), opaque liquids | scene | **distances** (water 781-876): scene depth sampled into R32F at half size |
| 5 | `R_BeginTranslucency`: OIT accumulation, stencil bit 2, liquids, alpha entities, `R_EndTranslucency` | OIT framebuffer with the scene's depth/stencil | distances again; **opaque scene resolve** with MSAA (blit) for refraction |
| 6 | **`VR_TemporalReactive(1)`** stencil bit 4; **`VR_DrawHeatHaze`** 2147 | scene | **copy of the scene colour** (haze 323-342) |
| 7 | **`VR_DrawSceneTranslucent`** 2152 = particles 2939-2971: cobwebs + flies, soft sprites' distances 2876-2886, text3d translucent, flashlight beam, rain, light shafts, motes, sun volume, tracers, loot beams, hub ray, muzzle wisps, lines, particles | scene | **distances** a third time; **sun volume** at half size (sunvol 747-812); particles at half size or in reverse order |
| 8 | **`VR_DrawArenaXray`**, view model, debug | scene | |
| 9 | resolve/warp, **bloom** (6 passes in the trace), **gate transition**, **test load**, post-process with **grade/water/visor** inputs, **upscale** or **TAA/DLSS**, **foveation debug**, UI layers, **mirror** (stereo 2414-2518, 963-1045) | own targets, then the eye | |

Trace, hub, per eye (log lines 415-435): scene 76, OIT 77, distances 81, 76, 77, refraction resolve 78, 76, 77, 76, haze copy 6, 76, sun volume 63, 76, then
the MSAA resolve 75: 12 target changes and 5 compute breaks inside one view's scene. Four of those binds (rows 13, 15, 16, 19) have no draw, blit or compute
after them: a renderer that begins a pass at its first draw loses them for free. The needed splits are 5: distances, refraction resolve, haze copy, sun volume,
OIT. Whole frame: 84 binds and breakers, 1531 draws in 956 calls, 173 program switches; ES path: 38, 152 and 152, 68.

Before the views, once a frame: shadow atlas (lighting, trace: 1 target, 216 draws), wounds and permanent decals painted, water volume, dynamic lightmap, grass bend and burn.

**Feedback loops.** By reading, no pass samples an image it is drawing to. What comes close, and needs a layout decision:

| Case | Where |
|---|---|
| Scene depth sampled, colour target of the same scene bound without depth | half-particle composite gfx_gl 2466-2515; distances water 781-876 |
| Scene depth/stencil attached, scene colour sampled (OIT liquids' refraction) | gfx_gl 3337-3379, r_world.c:1436 |
| Stencil of the scene written from a colour image drawn just before | gfx_gl 2210-2260 |
| Blit inside one framebuffer | upscale 455-464 (`edgeDrawnPart`) |
| Atlas grown by a blit from the old one | permdecals 1159-1161 |
| One layer of an array drawn while others are sampled by later draws | wounds 839-841, stereo 1390-1400 (portal views) |
| The pixel's own colour read in the shader (`fbfetch`) | tonemap 242-263, Quest only |
| The pixel's own depth read in the tile | `glprogs.amb_sunvol_fetch`, sunvol 715-720, ES eyes drawn straight into the swapchain |

## 4. Who binds what

GL's binding numbers are shared by everyone and mean different things per program. The Quest has 7 descriptor sets (CAPS.md).

| Kind | Numbers in use |
|---|---|
| Uniform blocks | 0 frame data (vr_glsl.h:246); 1 light clusters (gl_rlight.c:250) and world culling (r_world.c:242); **2 AO occluders** (vr_glsl_lighting.h:331; ao 2441) **and grass 7758, grass shadow 8085, moss 2850, carved text 481**; 3 retro (retro 468/1394); 4 tree boughs (treeboughs 1621); 5 the two eyes' views (stereo_single 814); 6 wet look (weather 805); 7 temporal (temporal 712/1189) |
| Storage blocks | 0 lights, instances, palette; borrowed by particles, tubes, bent mesh, rope shadows; 1 draw params; 2 instances / pose data / tone-map statistics; 3 world decals; 4 decal grid (world) or humanoid masks (alias); 5 vertex commands; 6 command calls; 7 layered shadow draws (lighting 985) or alias faces (r_alias.c:777); 8, 9 animsmooth; 10 permanent decals; 11 pose fractions (alias) or crater boxes (world); 12 dents (alias) or decal reach (world); 13 temporal current or particle waste; 14 temporal previous; 15 barrel masks (alias) or temporal statistics |
| Texture units | 0-3 the material (cached by `GL_BindNative`: only these 4, gl_texmgr.c:2349); 2 glow, 3 grade LUT, 7 visor tint in the post-process; 4, 5 shadow atlases (vr_glsl_lighting.h:61-62); 6 opaque scene, or composite colour, haze copy, skin mask, rain light, sun dust (3D); 7 wet volume (3D), or the glove's paint, reverse-order particles; 8 scene distances, or the glove's heights; 9 sun volume (3D), or the light's directions (r_world.c:1218), or nails (r_alias.c 1044/1116 binds 7-9 for a model batch); 10, 13, 14, 15 alias extras (vr_glsl_alias.h:959, 1043-1045); 12 detail array; 13 (vr_glsl_world.h:65); 14 decal atlas; 16 env cube or water cube, 17 portal array (vr_glsl_surface.h:432-436); 18 permanent decals; 19 wet map; 20 tree boughs; 32+ the 10 storage blocks turned into buffer textures on GLES (gltexels 46-64) |
| Image units | 0 clusters; 0-3 temporal and DLSS; 7 NIS upscale |

**Units 6, 7 and 9 hold a 2D and a 3D texture at the same time**: GL keeps one binding a target in each unit, so the wet volume (3D, bound once a view) survives a glove (2D) on unit 7. A flat "unit -> texture" table in the port would break the caustics after the first gloved hand.

Stencil bits of the scene (one 8-bit stencil, every bit used):

| Bits | Who | Where |
|---|---|---|
| 0x01 | sky | gl_sky.c 807-821 |
| 0x02 | OIT coverage (write in the pass, EQUAL in the resolve) | gl_rmain.c 2028-2068 |
| 0x04 | temporal reactive mask, read as a stencil texture by the TAA mask compute (temporal 310, 1446) and DLSS (528) | temporal 1309-1319 |
| 0x7c | reverse-order particles: 31 generations, shift 2. **Overlaps 0x04**: the marks set or clear the reactive bit; the comment at gfx_gl 1318 lists only bits 1, 2 and 0x80 | gfx_gl 1318-1320, 2246-2290 |
| 0x80 | `State::once`, left clear | gfx_gl 1861-1904 |

`VR_TemporalReactive(1)` leaves the stencil test on for everything drawn until `(0)`; the first `State::once` draw (1904) or reverse-order batch (2300) in between
**switches the test off for the rest of the view**, so what follows is not marked. In Vulkan the stencil state is per pipeline or set per draw: say for each draw whether it marks.
The wounds' wash stencil is an image of its own (wounds 2525).

## 5. One row per file, by work package

Columns: counts = `raw/Func/wrapper/gfx`, which is also **how the file reaches GL**: raw and Func are direct GL, wrapper the engine's (`GL_SetState`, `GL_BindNative`, `GL_Upload`...), gfx the seam. "Quest" says whether it runs there with the
standalone preset (vr_gfxpresets.cpp 61-162) and what differs. All GL calls are on the main thread unless said. Size: S mechanical, M one design choice of its own, L several or a new structure.

### Package 1: the seam

| File | Counts | Does | Targets, formats | Objects | State | Special | Quest | Size, why |
|---|---|---|---|---|---|---|---|---|
| vr_glutil.cpp (+.hpp) | 62/76/12/3 | see 1b | any (`RenderTargetFormat`) | names reserve 64 each (790-929), ES readback FBO, sampler, R32UI program (304-418) | leaves its FBO bound, unit 0 empty | GL_COMPLETION_STATUS 0x91B1; blocking readbacks | yes; ES branches | L: every effect stands on it |
| vr_gfx.hpp | 1/0/0/0 | see 1a | - | - | - | - | yes | S: only the comment about GL and `glProgram` change |
| vr_gfx_gl.cpp | 92/126/91/28 | see 2: triangles, particles, tubes, bent mesh, canvases, pictures | RGBA16F half and reverse-order targets (2 colour sizes, 6 FBO pairs), the scene | 6x2x2 + 2x11 + 7 programs; SSBO 0 and 13, UBO 7 | see 2, stencil 0x7c and 0x80 | atomics, polygon offset, stencil marking, MSAA resolve mid-pass, mipmaps | yes; no parallax, LOD bias | L: 24 + 22 pipelines, two render-pass-switching algorithms |
| vr_gltexels.cpp | 2/0/2/0 | makes 10 storage blocks buffer textures on GLES (units 32+; 5-13, 46-64) | - | buffer textures over ring ranges; `VR_GLTexelsBind` from gl_rmisc.c:830 | - | works round Quest 2's 4 storage blocks a stage | only there | S: goes; Vulkan's limits differ (check Quest 2) |
| vr_engine_render.hpp | 0/0/1/0 | declarations of the engine's texture manager and `GL_GetShaderStorageRange` (102) | - | - | - | - | yes | S |

### Package 2: eyes, runtimes, foveation, SpaceWarp

| File | Counts | Does | Targets, formats | Objects | State | Special | Quest | Size, why |
|---|---|---|---|---|---|---|---|---|
| vr_stereo.cpp | 39/92/26/36 | `VR_RenderView` 2183-2630: the per-eye loop, scene targets, portal views, mirror, spectator, hidden area, LRZ probe, eye fills | swapchain images attached straight as colour (303-430, 2D or one layer 244); DEPTH24_STENCIL8 2-layer array 354; engine `framebufs` remade 564-640; portal views RGBA 2D array unit 17 (1301); spectator target with mips 1531 | "vr mirror" program 963-1045, sampler 999, StaticTriangles | swaps the global `framebufs` | QCOM foveation texture params 0x8BFB-0x8BFE (267, 412-414, 616-620), `GL_InvalidateFramebuffer` 748-756 and 2474, multiview FBO, blit composite to array layer 1390-1400 | yes: eyes drawn straight into the swapchain (`directEye`); gates 720, 2136 | L: owns the frame |
| vr_stereo_single.cpp | 15/23/17/0 | both eyes in one pass or one submission | 2-layer (MSAA) arrays, `glTextureView` a layer 233-283, OIT and composite FBOs an eye, 2 RG32UI 3D cluster textures 757-781 | UBO 5 at 814 | swaps `framebufs.*` per eye 837-849; draw buffers 260 | GL_OVR_multiview2; multiview twins checked | yes | M: image views and `viewMask` are native |
| vr_backend_openxr.cpp | 7/0/0/0 | runtime, session, extensions | - | GL strings and limits 975-1061 | sRGB write control off 1072 | graphics binding of the session | yes | M: `XR_KHR_vulkan_enable2` makes the instance and the device: **the renderer's device is created by OpenXR** |
| vr_backend_openxr_frame.cpp | 11/1/0/0 | swapchains, frame loop, layers | swapchain formats 1273-1384, SpaceWarp's motion and depth 1050 | labels 984 | - | 914 drops the GL context once, only for the test cvar `vr_xr_test_drop_context` (910-918; it tests `contextReady`). Corrected by the critic: this cell said "before a wait on another thread"; no thread takes the context | yes | M: formats become VkFormat, layouts and queue ownership are explicit |
| vr_backend_openxr_internal.hpp | 4/0/0/0 | types | - | - | - | - | yes | S |
| vr_backend_mock.cpp | 1/5/1/5 | the headset in tests | eye images `createTexture` 2500 | temporary FBO | - | `glReadPixels` of eye pictures 1873 | yes | S: must exist first, tests run on it |
| vr_xr_linuxgl.cpp | 12/0/0/0 | GLX/EGL binding on Linux | - | - | - | - | no | S: goes |
| vr_platform.h, vr_platform_gl.cpp | 2/0/0/0; 4/0/0/0 | WGL current context | - | - | - | the main thread asks for its context and puts it back (corrected by the critic: no other thread takes it) | - | S: goes |
| vr_foveated.cpp | 19/20/10/5 | NVIDIA shading-rate image | R8UI 2D 215, 2D array 453 | debug program 310 | `shadeBoundAsScene` around particles, haze, cover | **replaces the function pointer `GL_BindFramebufferFunc`** 412-415, 466-469, 488-490 to switch the rate per framebuffer | no (PC); Quest uses the texture params in vr_stereo | M: `VK_KHR_fragment_shading_rate` attachment on PC, `VK_EXT_fragment_density_map` on Quest: a property of each pass |
| vr_spacewarp.cpp | 18/25/9/3 | motion vectors and depth for the runtime | RGBA16F + DEPTH24_STENCIL8 | one program writing `gl_FragDepth` 190 | `glDepthFunc(GL_ALWAYS)` 472, put back 487; stencil toggled 468/490 | reads the scene's depth, invalidate 448 | only there | M |

### Package 3: temporal, upscaling, vendor libraries, HDR

| File | Counts | Does | Targets, formats | Objects | State | Special | Quest | Size, why |
|---|---|---|---|---|---|---|---|---|
| vr_temporal.cpp | 18/43/37/6 | motion vectors, TAA | motion texture as colour attachment 1 (732); history RGBA16F, depth R32F, display RGBA16F, mask R8 (rgba8 on ES) | UBO 7; SSBO 13/14 last and this frame's vertex positions, **written by vertex shaders** (964-965), 15 statistics; 2 compute programs, 1 full-screen | draw buffers toggled 1264/1288/1295 by `VR_TemporalMotionWrites` (r_alias.c 954/1090/1823, r_world.c 1274-1497); stencil bit 4 | dispatches 1448, 1482, barriers 957/1450/1483; stencil view of the depth texture by a texture parameter 1446-1449 | code yes, preset 0 | L: attachment count changes inside the scene pass |
| vr_upscale.cpp | 22/39/18/5 | spatial upscale: FSR (fragment), NIS (compute), compose | RGBA8/RGBA16F, RGBA32F coefficients 411 | 3 programs; image unit 7 | scissor | dispatch 703, barrier 704; blit inside one FBO 455-464; remakes the engine's framebuffers 744 | preset 0 | M |
| vr_dynres.cpp | 4/4/3/5 | dynamic resolution; its GL is the test load only | the eye | 2 programs 529/554 | - | timer queries feed it (profile_client) | yes, on | S |
| vr_dlss.cpp | 14/37/6/2 | DLSS over the D3D bridge | interop textures | compute copy 529-557 | - | stencil view 528, blits, readbacks; init on a thread 251 | no (Windows) | L: NGX has a Vulkan path; the bridge falls away |
| vr_dlssfg.cpp | 9/15/3/0 | DLSS frame generation of the window | window blits, readback 372 | timestamps | - | D3D swapchain | no (Windows) | L: another presentation path |
| vr_d3dbridge.cpp | 19/13/3/0 | D3D11/12 textures shared with GL, flat window presented through D3D | shared textures 1638-1647 | semaphores or keyed mutexes | - | `GL_EXT_memory_object_win32`; y-flipped blit 1787-1790; `glFlush` 1755, `glFinish` 2222; present thread 1341-1403, made at 1841: D3D12 and DXGI only, no GL (corrected by the critic: 2047/2068 are the failure tests' helpers, not fence threads) | no (`_WIN32 && !__ANDROID__`, 13) | L, or gone: `VK_KHR_external_memory_win32` if D3D presentation stays |
| vr_flathdr.cpp | 16/27/8/13 | HDR window | RGBA16F in the window's place | 2 programs 203/207, timestamps | scissor | through the bridge | no (Windows) | M: an HDR10/scRGB Vulkan swapchain |

### Package 4: full-screen post effects

| File | Counts | Does | Targets, formats | Objects | State | Special | Quest | Size, why |
|---|---|---|---|---|---|---|---|---|
| vr_bloom.cpp | 6/15/11/8 | bright pass, down and up pyramid | R11F_G11F_B10F, 6 passes in the trace | 4 programs 189-192, sampler 313-317 on unit 0 | opaque (305) | leaves the glow on unit 2 for the post-process (452) | preset 0 (squares seen) | S |
| vr_tonemap.cpp, .hpp | 72/52/13/7; 4/0/0/0 | grade LUT; in-tile grade; most of its raw GL is the `glProbe` diagnostics | RGBA8 3D 117-120 | 3 programs 242/491/530; SSBO 2 statistics | - | **framebuffer fetch 242-263** on the Quest; units 3 and 7 left bound; occlusion queries, mass `glGet` | yes: `drawInTile` | M: input attachment of a real render pass on Quest, or grade in the scene shaders; the probe goes |
| vr_flatlook.cpp | 3/10/7/4 | flat window's look filter | copy target, blit 232 | 1 program 167 | scissor a tile | remakes the engine's framebuffers 157 | no | S |
| vr_haze.cpp | 15/27/18/5 | heat haze over lava, explosions, muzzles | scene copy at half and full size, **format read back from the scene** 249-250, 282 | 2 programs 836/932; own VBO, instanced boxes, quads; units 6, 8 | **opaque**: the shifted copy replaces the pixels (751, 774, 797); depth-tested or not, cull front inside a box; scissor 869 | blit mid-scene 323-352, `R_SetupGL` binds the scene again 353; reads the scene distances | preset 0; none where the eye is drawn straight into the swapchain | M: copy inside the scene, one a view |
| vr_bttrails.cpp | 6/9/6/4 | bullet-time trails that bend the picture | haze's copy + distances 543 | 2 programs 585/837, 3 float4 attributes; units 6, 8 | alpha, depth-tested, scissor 605-629 | a second copy and distances through `haze::copyScene` 599, `opaqueSceneDistances` 596 | only where the scene's colour is a texture (544) | S |

### Package 5: lights, shadows, environment

| File | Counts | Does | Targets, formats | Objects | State | Special | Quest | Size, why |
|---|---|---|---|---|---|---|---|---|
| vr_lighting.cpp | 24/36/32/11 | shadow atlases of the map's and the moving lights, once a frame | 2 DEPTH_COMPONENT32F atlases (dynamic, static); placeholder 1x1 3479-3484 | 4 programs 183-237; SSBO 7 layered draws; multi-draw indirect 1001/1006 | opaque depth only, cull none (984, 1200), no polygon offset; clip distance 0 for lights through gates 1127/1261; `GL_SetState(glstate & ~GLS_NO_ZWRITE)` before clears | **6 indexed viewports at once 922** with `gl_ViewportIndex` from the vertex shader, else a viewport a face 1182-1258; scissored clears of stale tiles 2829-2836; draws the engine's models, grass and ropes into its tiles; ends with FBO 0 (2995) | map-light and moving-light shadows 0 in the preset, atlas 2048 | L |
| vr_shadows.cpp | 0/0/0/6 | blob shadows | scene | gfx | Modulate | - | yes | S |
| vr_ropeshadow.cpp | 2/6/6/1 | ropes and cords into the atlas | lighting's atlas | 1 program 223, SSBO 0 borrowed 423-472 | - | occlusion queries (test) | default 0 | S: with lighting |
| vr_envmap.cpp | 25/52/42/2 | reflection cubes: the room, the water | cubes R11F_G11F_B10F 652 and RGBA16F 821 with mips, faces by `glTextureView` 666-668, DEPTH_COMPONENT32F 678/835 | 1 program 613; the world's VBO | viewport a face | texture averages read by PBO 357-414 and 1127 (blocking); mip generation | water reflections and rim 0 | M: face a frame, mips by blits, seamless cubes |
| vr_dlightmap.cpp | 7/1/3/0 | moving lights baked into a lightmap | RGB10_A2 atlas 252-266 | sub-rect uploads | - | jobs sum the texels; readbacks in tests 1465/1509 | only there (186, 1275) | S: with full lights on Vulkan it may go |
| vr_ao.cpp | 0/0/2/0 | occluders of moving things, once a view | - | UBO 2 at 2440-2441 | - | bakes on jobs; **block lost to grass, moss, carved text** (section 6) | yes | S |
| vr_retro.cpp | 0/0/4/0 | retro looks' settings | - | UBO 3, palette 3D LUT 1610 | - | `VR_RetroBind` r_alias.c:999, r_world.c:637 | preset 0 | S |

### Package 6: water, weather, gates, texture arrays

| File | Counts | Does | Targets, formats | Objects | State | Special | Quest | Size, why |
|---|---|---|---|---|---|---|---|---|
| vr_water.cpp | 37/41/32/4 | wet volume, scene distances, wave mesh, underwater post-process, UI mask | R32F half-size distances, 4 cached (744); R8 3D volume unit 7 (411-416) | sampler left on unit 6 (691-696); 2 distance programs 706-776; mesh VBO/IBO pair 2377-2394, 40-byte vertices, 5 attributes 4678-4688 | `glColorMask` alpha only and clear 4478-4485; scissor per seat 4624 | sub-box uploads 513-598; blocking read of `gl_bmodel_vbo` 1484; up to 3 distance passes a view; size of the scene depth queried 827 | yes: waves; distances only where the scene has a depth texture | L: middle of the scene pass, and the engine's post-process uses it |
| vr_rain.cpp | 2/24/2/0 | drops and splashes | scene | `glprogs.rain`, instanced, no attributes; units 6, 19 | premultiplied, restored 394 | timestamps | yes | S |
| vr_rainmap.cpp | 13/2/4/0 | where rain falls, rain light | integer 16-bit cells and reach unit 19 (1474-1493); RGBA8 light 1513 | - | - | built on `jobs::async` | yes | S |
| vr_weather.cpp | 0/0/2/0 | wet look | - | UBO 6 at 804 | - | - | yes | S |
| vr_weatherstudio.cpp | 8/0/2/0 | studio window's map | RGBA8 for ImGui, raw delete 711 | - | - | ImGui texture id | no | S |
| vr_detail.cpp | 8/3/3/0 | detail textures | single-channel 2D array + mips 370-385, unit 12 | - | - | - | yes | S |
| vr_worldarrays.cpp | 23/1/6/0 | the world's textures in arrays | 2D arrays by `glCopyImageSubData` 412; sizes and filters queried 163-240 | - | - | RGB8 formats must become RGBA (CAPS.md) | only there (135) | S: not needed once bindless works on the Quest |
| vr_gatepicture.cpp | 10/12/18/8 | the hub gate's still of a map | RGBA16F with mips 767 | 1 program 1053 | - | **async readback PBO + fence 596-674**; row by row uploads 834-846; name reserve | no (935) | M: the pattern for every async read |
| vr_gatetransition.cpp | 6/14/6/3 | covers the eye while walking through a gate | each eye | 1 program 529 | premultiplied, blend restored 635 | rate off around it | yes | S |
| vr_portals_view.cpp | 3/2/0/6 | what is behind a gate; its mask | scene, depth written 939-944 | gfx | - | a shot read back (test) | yes | S |
| vr_fallencam.cpp | 0/0/1/0 | co-op onlooker's text | canvas | - | - | - | yes | S |

### Package 7: plants and ambient effects

| File | Counts | Does | Targets, formats | Objects | State | Special | Quest | Size, why |
|---|---|---|---|---|---|---|---|---|
| vr_grass.cpp | 0/22/24/0 | grass, contact discs, grass shadows | scene; lighting's atlas 8081-8137 | chunk VBOs (spare names 2135), 5 instanced attributes, strips from `gl_VertexID`; `glprogs.grass`, contact, shadow; UBO 2 (7758, 8085); units 0 bend, 1 burn, 4 atlas | opaque; discs MULTIPLY 7651-7658 | 200 + 200 + 50 draws a frame in the hub; queries (probe) | preset 0 | M: many small draws: merge to multi-draw indirect |
| vr_grassbend.cpp | 7/1/5/0 | grass pushed by feet and hands | RGBA32UI, sub-rect uploads 242-279 | - | - | CPU on jobs; every frame while bending | with grass | S |
| vr_grassburn.cpp | 10/1/7/0 | burnt grass | RGBA8 tiles 241-271 | - | - | test read 1310 | with grass | S |
| vr_treeboughs.cpp | 11/1/10/0 | swaying boughs' texture | RGBA8 atlas 940-983, unit 20 | UBO 4 at 1620 | - | test read 1566; bound in r_world.c:1225 | yes | S |
| vr_amb_moss.cpp | 0/18/9/0 | hanging moss | scene | chunk VBOs, strips 2871/2887; UBO 2 at 2850; `glprogs.moss` | opaque, no cull | queries (debug) | low 1 | S |
| vr_amb_motes.cpp | 2/16/2/0 | dust | scene | `glprogs.amb_motes`, no attributes; 118 draws in the trace (464, 523) | premultiplied, restored 528 | - | 0 | S |
| vr_amb_shafts.cpp | 4/16/7/0 | light shafts | scene | 4 attributes, VBO 1319, distances unit 8 (1228) | premultiplied, restored 1410 | queries (probe) | 0 | S |
| vr_amb_sunvol.cpp | 25/14/13/2 | marched sun light | RGBA16F half target 747-799, then the scene | R8 3D volume unit 9, R8 128^3 noise unit 6; 4 programs | premultiplied, restored 813/820 | breaks the scene pass; `_fetch` variant reads depth in the tile 715-720; bake up to 184 ms at a load | 0 | M |
| vr_amb_webs.cpp | 9/7/9/0 | cobwebs, flies | scene | RGBA8 atlas + mips 1112-1117, 4 attributes; `glprogs.ambwebs` | alpha | - | yes | S |

### Package 8: marks on walls and models

| File | Counts | Does | Targets, formats | Objects | State | Special | Quest | Size, why |
|---|---|---|---|---|---|---|---|---|
| vr_decals.cpp | 0/0/0/22 | moving decals: grid read by the world shader; triangles on models | scene | atlas 945 (built on jobs), storage 3, 4, 12 | gfx blends | a part of the storage changed in place 2697 | yes, fewer | S: all through gfx |
| vr_permdecals.cpp | 24/27/15/12 | permanent decals baked into surface slots | RGB10_A2 2D array with mips 1134, one layer attached a bake | 2 programs 1433/2245; table 10; unit 18 | OPAQUE, MULTIPLY, DST_COLOR/SRC_COLOR, **MIN** 1473-1492; scissor a slot | atlas grown by blit 1159-1161; `glGet` of FBO and viewport 1347; mips per slot | yes, fewer | L: before the views, mips and layouts per layer |
| vr_permanent_client.cpp | 0/0/1/0 | its label | canvas | - | - | - | yes | S |
| vr_wounds.cpp | 38/30/16/0 | wounds painted into skins, by drawing the model in skin space | 2D arrays RGBA8 pool 568, RGBA8 fine 579, R8 blood 591; D24S8 wash stencil 2525 | the engine's alias and brush painters (iw/r_alias_wounds.c), `glprogs.viewblend` reused 669-713 | **MAX** 827; ONE,ONE + **REVERSE_SUBTRACT** 669-713; stencil EQUAL 0 + INCR 2561-2599; `end()` puts it back 643-655 | blocking readbacks 4079, 5084; paints spread over frames because each layer costs a tile load and store 839-841 | yes, gore flow and relief 0 | L: the most unusual blending, across engine code |
| vr_wounds_diag.cpp | 13/8/0/0 | tests and pictures of wounds | - | - | - | readbacks | dev | S |
| vr_blood.cpp | 0/3/0/0 | blood's uniforms | - | 3 uniform calls | - | - | yes | S |
| vr_dents.cpp | 0/2/4/0 | flesh dents | - | storage 12, rows by `BufferSubData` 607/899 | - | written while frames may read | yes | S |
| vr_geomod_draw.cpp | 0/0/0/3 | crater boxes | - | storage 11 through gfx 137/152 | - | - | yes | S |
| vr_humlook.cpp | 2/1/4/1 | humanoids' mask picture | - | storage 4 (746-772, 2238) | - | read in a test 922-925 | yes | S |
| vr_humstudio.cpp | 0/0/1/4 | texture studio | canvas | gfx `Picture` 1373 | - | - | no | S |
| vr_barrelmask.cpp | 0/1/3/0 | hot barrels' mask | - | storage 15 (857-882) | - | - | yes | S |
| vr_animsmooth.cpp | 0/0/5/0 | smoothed vertex animation | - | storage 8, 9 (933-949) | - | per alias batch, r_alias.c:923 | yes | S |
| vr_pbr.cpp | 1/0/2/0 | normal maps' settings and audits | - | - | - | readbacks in commands 427/467 | dev | S |
| vr_textweaks_test.cpp | 0/0/1/0 | test | - | - | - | readback 81 | dev | S |
| vr_highlights.cpp, vr_arenaxray.cpp | 0/0/1/0; 0/0/2/0 | trailer markers on the canvas; foes through walls by the engine's model drawing | canvas; scene | GL group 115 | depth test on with the function LESS (only behind something), no depth write, ONE,ONE, alpha masked: r_alias.c:947-953 (corrected by the critic: this said "depth test off") | - | yes | S |

### Package 9: panels, screens, visor, menus

| File | Counts | Does | Targets, formats | Objects | State | Special | Quest | Size, why |
|---|---|---|---|---|---|---|---|---|
| vr_visor.cpp | 45/40/16/41 | flat play's helmet, its glass panels, blur, headset popup | RGBA8 atlas and tint, half-size scene A/B | layer and blur programs 1380/1403; unit 7 | **`glColorMask` a channel** 1105-1134; premultiplied 1778, restored 1814/1921 | scissored clears a slot 1047-1054; blits scene to half 1458 and back 1600; slot read 1609 | popup only | L: per-channel masks and scene copies outside the scene |
| vr_visor_mounts.inc | 0/0/0/12 | the helmet's mounts | - | gfx | - | - | - | S |
| vr_panel.cpp, .hpp | 0/1/1/30; 0/0/0/1 | the engine's 2D pass onto a panel in the world or an OpenXR quad layer | RGBA8 canvases with mips 877 | gfx | `applyCanvasBlend` 970 | copy into the runtime's image 520 | yes | M |
| vr_text3d.cpp | 0/0/0/152 | all texts, panels, screens and holograms; runs `VR_DrawSceneOpaque` 2535-2791 | screens through begin2D 1467/2327 | gfx only | gfx | own motion of held screens | yes | S for GL, central for order |
| vr_menuui.cpp | 0/0/2/27 | menu on a panel | canvas | gfx, `GL_SetCanvas` 4744/5503 | - | - | yes | S |
| vr_menu_icons.inc | 0/0/0/9 | icon rows | - | `Picture` | - | - | yes | S |
| vr_worldui.cpp | 0/0/2/17 | menus and boards in the world | face targets, 6 old ones cached | gfx, begin2D 1139 | - | test read 1237 | yes | S |
| vr_gadget.cpp, .hpp, _fps.inc, _holo.inc, _holster.inc, _panel.inc, _visor.inc | 4/4/0/40; 0/0/0/1; 0/0/0/21; 0/0/0/13; 0/0/0/30; 2/2/0/4; 0/0/0/7 | the wrist gadget's screens and hologram | RGBA8 with mips 1692 | gfx, begin2D | gfx | reads for tests 1981-1984, 2260-2263, panel 199-202 | yes, drawn each frame in the trace | S |
| vr_carvedtext.cpp | 3/5/8/0 | text cut into walls | scene | 5 attributes, UBO 2 at 481, `glprogs.carvedtext` | DST_COLOR/1-SRC_A 523, restored 533 | 40 draws in the hub | yes | S |
| vr_vkeyboard.cpp, vr_toolgun_panel.cpp, vr_toolgun_icons.cpp, .hpp, vr_waveeditor.cpp, vr_oneusescreen.cpp | 0/0/0/15; 0/0/0/21; 0/0/0/7; 0/0/0/2; 0/1/1/8; 0/0/0/5 | boards and screens in the world | RenderTargets (keyboard 1207, toolgun 2209, wave editor 1666) | gfx | gfx | - | yes | S |
| vr_imgui.cpp | 27/3/1/0 | developer windows | the window | the external ImGui GL3 backend, "#version 300 es"/"330" 188 | saves and restores by `glGet` 418-468 | sRGB toggle | dev | S: ImGui's own Vulkan backend (the wrapper and texture ids change) |
| vr_texstudio_window.cpp | 2/0/0/0 | ImGui window | - | - | callbacks `glDisable/glEnable(GL_BLEND)` 851/864: the only place blending is turned off | - | no | S |
| vr_flatxhair.cpp | 1/1/2/15 | flat play's crosshair | a given framebuffer 739 | gfx | viewport 740 | - | no | S |
| vr_seatview.cpp, vr_seatmenu.cpp | 3/0/1/0; 0/0/1/0 | split screen's lines and menus | canvas | - | - | 1-pixel read (test) 157 | no | S |
| vr_weaponwheel.cpp, vr_touch.cpp, vr_bindsetup.cpp | 0/0/0/2; 0/0/0/3; 0/0/1/0 | wheel, touch dot, binding screen | canvas or gfx | - | - | - | yes | S |

### Package 10: users of `gfx::`, diagnostics, start-up

| File | Counts | Does | Targets, formats | Objects | State | Special | Quest | Size, why |
|---|---|---|---|---|---|---|---|---|
| vr_particles.cpp, _internal.hpp | 0/0/4/66; 0/0/0/1 | all particles; runs `VR_DrawSceneTranslucent` 2939-2971 | through gfx | atlas 1025 | gfx | chooses half size or reverse order 2728-2923; asks for the distances 2876-2886; jobs write the records | yes, half size | S for GL, central for order |
| vr_shaderload.cpp | 26/16/4/0 | the loading panel in the window and headset while programs compile | own texture + FBO, blits; window read back 210-257 | `GL_ShadersPump` | saves state | draws and swaps in the middle of a load | yes | M: presents while no pipeline exists |
| vr_glsafe.cpp | 8/8/0/4 | GLES: GLSL text rewritten 1344-1361, `glPolygonMode`, indirect draws emulated 968-969, reports, tests | - | - | - | counts syncs | only there | S: goes, with its tests |
| vr_gllimits.cpp | 1/0/0/0 | limits printed and checked 310 | - | - | - | - | yes | S: VkPhysicalDeviceLimits |
| vr_main.cpp | 10/6/0/7 | name reserves 962-966, 1141-1143; memory from NVX and ATI queries 1082-1096; swap interval 3958; pre-frame uploads 4003 | - | - | - | - | yes | S: names go, `VK_EXT_memory_budget` (not on Quest) |
| vr_eyecheck.cpp | 15/9/0/0 | is an eye black? | eye images read in rows 225-252, painted black 264 | FBO | scissor | asks GL 275 | dev | S |
| vr_profile.cpp, vr_profile_client.cpp | 14/0/0/0; 1/14/0/0 | GPU timing by timestamps, debug groups | - | query table 421-437 | - | `GL_PushDebugGroup` | yes | M: query pools per frame, reset; both live scopes and CPU names |
| vr_vram.cpp | 2/0/0/1 | memory report by labels | - | - | - | asks GL for texture sizes | dev | S: the allocator knows |
| vr_shotframe_test.cpp, vr_renderdoc.cpp, vr_startlog.cpp, .hpp | 11/2/0/0; 1/0/0/0; 1/0/0/0; 1/0/0/0 | tests, capture trigger (needs the device pointer 192), log steps | window | - | scissored clear | - | dev | S |

The files with `gfx::` calls or engine canvas calls alone (all S: they compile unchanged if section 1a keeps its meaning), with the calls each makes:

| File | Lines | Counts | Draws | `gfx::` names used |
|---|---|---|---|---|
| vr_adtank.cpp | 1889 | 0/0/0/14 | fuel hoses and tanks | TubeRing 7, TubeBatch 3, uploadTube 2, drawTube 2 |
| vr_arenacards.cpp | 654 | 0/0/0/12 | perk cards | Vertex 2, RenderTarget, Picture, draw2D::picture, RenderTargetFormat, begin2D, end2D, draw, sceneViewProjection, Shade, Blend |
| vr_cellcord.cpp | 437 | 0/0/0/10 | cell cords | TubeRing 4, TubeBatch 2, uploadTube 2, drawTube 2 |
| vr_chainsaw.cpp | 1315 | 0/0/0/10 | starter cord | TubeRing 4, TubeBatch 2, uploadTube 2, drawTube 2 |
| vr_climbrope_view.cpp | 1930 | 0/0/0/32 | climbing ropes and poles | TubeRing 21, TubeBraid 4, TubeBatch 3, uploadTube 2, drawTube 2 |
| vr_coil.cpp | 846 | 0/0/0/6 | cord rings (CPU) | TubeRing 6 |
| vr_coil.hpp | 198 | 0/0/0/2 | types | TubeRing 2 |
| vr_coopmarkers.cpp | 642 | 0/0/1/0 | markers on the canvas (`GL_PushCanvasColor` 343, `GL_SetCanvas` 370) | - |
| vr_doom.cpp | 2042 | 0/0/0/17 | Doom's screen | RenderTarget 2, Vertex 2, Picture, Texture, ensurePicture, updatePicture, RenderTargetFormat, begin2D, draw2D::fill, draw2D::picture, end2D, draw, sceneViewProjection, Shade, Blend |
| vr_doom.hpp | 63 | 0/0/0/2 | types | Texture, RenderTarget |
| vr_dynamite_fx.cpp | 534 | 0/0/0/8 | fuse | TubeRing 3, TubeBatch 2, uploadTube, TubeBraid, drawTube |
| vr_flail.cpp | 276 | 0/0/0/5 | chain | TubeBatch 2, TubeRing, uploadTube, drawTube |
| vr_flashlight.cpp | 3980 | 0/0/0/29 | beam, cord | Vertex 13, TubeBatch 2, State 2, Shade 2, Blend 2, draw 2, sceneViewProjection 2, TubeRing, uploadTube, drawTube, sceneCamera |
| vr_flathit.cpp | 396 | 0/0/1/0 | hit feedback on the canvas (`GL_SetCanvas` 374) | - |
| vr_flatholster.cpp | 2792 | 0/0/0/27 | holster wheel (window) | Blend 12, Vertex 6, draw 4, Shade 4, Picture |
| vr_flatplay.cpp | 8188 | 0/0/0/3 | view maths only | sceneCamera 2, sceneViewProjection |
| vr_gamedir.cpp | 470 | 0/0/0/1 | game change | onGameDirChanged |
| vr_hubmark.cpp | 415 | 0/0/0/11 | ray on the hub's pillar | Vertex 5, sceneCamera, draw, sceneViewProjection, State, Shade, Blend |
| vr_ladders_client.cpp | 288 | 0/0/0/5 | ladder ropes | TubeRing 2, TubeBatch, uploadTube, drawTube |
| vr_lighter_pose.cpp | 297 | 0/0/0/5 | lighter's chain | TubeBatch 2, TubeRing, uploadTube, drawTube |
| vr_lines.cpp | 251 | 0/0/0/16 | lasers, lines, points | Vertex 4, draw 3, Shade 3, Blend 3, sceneViewProjection 2, sceneCamera |
| vr_lootbeams.cpp | 640 | 0/0/0/18 | loot beams | Vertex 7, draw 2, sceneViewProjection 2, State 2, Shade 2, Blend 2, sceneCamera |
| vr_lootbeams.hpp | 56 | 0/0/0/1 | types | Vertex |
| vr_magholster.cpp | 1281 | 0/0/0/11 | magnetic holsters' chains | TubeBatch 5, TubeRing 2, uploadTube 2, drawTube 2 |
| vr_muzzlewisps.cpp | 783 | 0/0/0/3 | smoke wisps | Vertex 3 |
| vr_ribbons.cpp | 152 | 0/0/0/12 | ribbons (`State::once`) | Vertex 5, Blend 2, sceneCamera, draw, sceneViewProjection, State, Shade |
| vr_ribbons.hpp | 50 | 0/0/0/2 | types | Vertex 2 |
| vr_rope.cpp | 1136 | 0/0/0/12 | grapple rope (bent mesh) | BentVertex 3, CurveSample 3, Texture 2, BentBatch, uploadBent, BentDraw, drawBent |
| vr_shootlights_client.cpp | 1271 | 0/0/0/17 | broken lamps' textures | Texture 4, Vertex 2, createTexture 2, State 2, Shade 2, Blend 2, destroyTexture, draw, sceneViewProjection |
| vr_takes.cpp | 1985 | 0/0/0/30 | camera paths | Vertex 17, draw 3, Shade 3, Blend 3, fontGlyph, sceneViewProjection, fontTexture, draw2D |
| vr_weaponfx.cpp | 2397 | 0/0/0/8 | tracers | Vertex 2, sceneCamera, State, Shade, Blend, draw, sceneViewProjection |

## 6. State that later code silently relies on

Vulkan has none of this: each row must become an explicit binding, pipeline key or argument.

| Left behind | By | Relied on by |
|---|---|---|
| Blend function SRC_ALPHA/ONE_MINUS_SRC_ALPHA under `GLS_BLEND_ALPHA`: `GL_SetState` compares flags, not GL, so every raw `glBlendFunc` must be undone by hand | gfx_gl 1914/2460/2692, gatetransition 635, amb_motes 528, amb_shafts 1410, amb_sunvol 813/820, rain 394, carvedtext 533, visor 1814/1921, permdecals 1482 | the next `GLS_BLEND_ALPHA` or `GLS_BLEND_MULTIPLY` draw anywhere |
| Blend equation FUNC_ADD, function ONE/ZERO | wounds 643-655, 704-711, 827, 2585-2594; permdecals 1490 | every draw after |
| `GL_BLEND` always enabled; opaque is ONE/ZERO (gl_vidsdl.c 1396, 1554) | the engine; texstudio_window 851/864 toggles it | every opaque draw |
| Stencil test on, bit 4 | temporal 1309-1319 | haze and all of `VR_DrawSceneTranslucent`; ended early by gfx_gl 1904 and 2300 (section 4) |
| **Sampler object on unit 6** (linear, S and T clamped), never unbound; `GL_ClearBindings` resets units 0-3 only (gl_texmgr.c 2489-2506) | water 696 | its comment (682) says unit 6 reads the opaque scene "and nothing else", but it overrides the filter and wrap of everything there: haze copy, post-process, and the skin mask (gl_shaders.h 2172), read with `textureGrad` but without its mipmaps. It also makes the sun dust noise clamp in x and y although it asks for GL_REPEAT (sunvol 295-297, sampled past 1 in gl_shaders.h 3670-3675): **by reading, a bug of today, not seen in a run** |
| Uniform block 2 | AO binds it once a view (lighting 3485 -> ao 2441); grass 7758, moss 2850 and carved text 481 overwrite it inside `VR_DrawSceneOpaque`; nobody binds it again | alpha brush models, later alias models and the view model (vr_glsl_alias.h 1803, vr_glsl_world.h 925) then read `AOBlock` out of another effect's data: **by reading, a bug of today**; with separate Vulkan bindings the picture changes (rightly) |
| Storage 0 (lights, instances) | borrowed and put back: gfx_gl 2441-2458, 2763-2777, 2856-2870, ropeshadow 423-472 | the engine's next draw |
| Texture units 4, 5 (shadow atlases), 7 (wet volume), 12, 14, 17, 18, 19, 20 and blocks 1, 3, 5, 6, 7 bound once a view | lighting `VR_PushMapLights` 3398-3486, water 4411, detail 720, stereo 1301, permdecals 1525, weather 805, treeboughs 1620 | all world and model draws of the view |
| Units 6, 7, 9: one 2D and one 3D binding each | r_alias.c 1044/1116, gfx_gl 1321, r_world.c 1218 (2D); water 4411, sunvol 703/738 (3D) | world and liquid programs read the 3D one after models bound the 2D one. Corrected by the critic: not three units but 13 have more than one sampler type over all programs (0-7, 9, 11, 14, 15, 18: `scratch/gaps_zones.py`), e.g. 14 decal atlas 2D / cube, 15 dynamic lightmap 2D / wound masks 2D array, 18 2D array / 2D |
| Units 2, 3, 6, 7 | bloom 452, tonemap, water 4600/4615, visor | the engine's `GL_PostProcess` (gl_rmain.c 434-476) |
| Uniform values kept in a program | wounds set `glprogs.viewblend`'s uniforms 2 and 4 to 0 (669-713); temporal's zero block 712 | the engine's view blend |
| Bound framebuffer | `RenderTarget::ensure` leaves its own; lighting 2995 and wounds 643 leave 0; haze and distances call `R_SetupGL` to bind the scene again (haze 353, water 4288) | whoever draws next |
| Draw buffer list of the scene framebuffer | temporal 1264, 1288, 1295 | all scene draws: 1 or 2 colour outputs |
| `GL_BindFramebufferFunc` replaced | foveated 412-490 | every bind switches the shading rate |
| Global `framebufs` swapped per eye | stereo 564-640, stereo_single 837-849 | the engine and `VR_SceneTarget` |
| Depth write on before `glClear` | lighting 2129, 2524, 2834, 2878: `GL_SetState(glstate & ~GLS_NO_ZWRITE)` | GL clears obey the depth mask |
| Scissor off | most passes (bttrails 629, haze 886, lighting 2881, upscale 661, water 4484, visor 1499) | blits and clears obey the scissor |
| All 16 viewports | layered shadows set 6 by index (922); the next `glViewport` sets all (1077) | the scene |
| Sizes and formats asked of GL | water 827, haze 235-257, worldarrays 163-240, humlook 922, vram, eyecheck 275 | keep them beside the image in the port |
| Texture parameters changed for one read | temporal 1446-1449, dlss 528-531 (stencil view of a depth texture) | two image views in Vulkan |
| Clip space | lower left origin and 0..1 reversed Z (gl_vidsdl.c 1540-1544); every scissor, viewport, blit and `gl_FragCoord` use here counts y from below (visor 1572 says so) | a negative-height viewport hides it for drawing; scissors, blits, copies and `gl_FragCoord` need one rule (note by the critic: MAP_GL_API.md section 4 has the two ways; the proposed rule is MAP_GAPS.md 1.3) |

## 7. Threads, readbacks, uploads

| Matter | Where | In Vulkan |
|---|---|---|
| GL on other threads | **none**. Corrected by the critic: openxr_frame 914 is a test cvar's one-shot; dlss 251 is a job that only calls NGX's init with the D3D12 device; d3dbridge 2047/2068 are failure tests. The one other thread that submits to a GPU is the bridge's present thread (d3dbridge 1341-1403, D3D12/DXGI) | a present thread of ours, and NGX's Vulkan init, need a queue of their own or a lock shared with the OpenXR calls that use the queue |
| CPU work on jobs, GL after on the main thread | water, rainmap, grassbend, decals, particles, dlightmap, ao, treeboughs | can record copies from the jobs |
| Blocking readbacks used in play | wounds 4079/5084 (blood mask), water 1484 (`gl_bmodel_vbo` at a map load), envmap 357-414 (texture averages), the texture manager's `VR_GLGetTexImage` | keep a CPU copy of the vertex data and texture averages; else copy + fence a frame later |
| Async readback | gatepicture 596-674 (PBO + `glFenceSync`) | the model for the rest |
| Readbacks in tests and tools | humlook, permdecals, temporal, tonemap, gadget, visor, worldui, eyecheck, mock, seatview, stereo, shaderload | one blocking helper |
| Uploads during a frame | sub-rects: grassbend 242-279, grassburn 241-271, treeboughs 940-983, water 513-598, dlightmap; storage in place: dents 607/899, decals 2697, humlook 746 | outside a render pass, a staging ring per frame in flight, a copy per frame of what changes in place |
| Ring | `GL_Upload` (gl_rmisc.c 1177), `gl_frameres_serial` checked at gfx_gl 2045 | the same ring with dynamic offsets or device addresses |

## 8. Work packages

Each file is in one package. "GL sites" = raw + Func + wrapper; `gfx::` uses need no edit if the seam holds.

| # | Package | Files | Lines | raw | Func | wrapper | GL sites | gfx |
|---|---|---|---|---|---|---|---|---|
| 1 | Seam | 5 | 5418 | 157 | 202 | 106 | **465** | 31 |
| 2 | Eyes, runtimes, foveation, SpaceWarp | 11 | 11904 | 132 | 166 | 63 | **361** | 49 |
| 3 | Temporal, upscaling, vendor libraries, HDR | 7 | 8683 | 102 | 178 | 78 | **358** | 31 |
| 4 | Full-screen post effects | 6 | 3761 | 106 | 113 | 55 | **274** | 28 |
| 5 | Lights, shadows, environment | 7 | 12297 | 58 | 95 | 89 | **242** | 20 |
| 6 | Water, weather, gates, arrays | 11 | 13563 | 110 | 99 | 76 | **285** | 21 |
| 7 | Plants and ambient effects | 9 | 23065 | 68 | 96 | 86 | **250** | 2 |
| 8 | Marks on walls and models | 16 | 23186 | 78 | 72 | 55 | **205** | 42 |
| 9 | Panels, screens, visor, menus | 30 | 47551 | 87 | 57 | 36 | **180** | 483 |
| 10 | gfx users, diagnostics, start-up | 45 | 53469 | 91 | 55 | 10 | **156** | 408 |
| | all | 147 | 202897 | 989 | 1133 | 654 | **2776** | 1115 |

| Package | Needs | Gives |
|---|---|---|
| 1 | the engine's device, ring, texture manager, state cache and shader path (other maps) | the seam, `RenderTarget`, a pass/program/bind layer for 2-9 |
| 2 | 1; the engine's `framebufs`, `R_SetupGL`, `GL_PostProcess` | scene targets, `VR_SceneTarget`, the eye loop, foveation as a pass property. The mock backend first: tests run on it |
| 3 | 2 (scene targets, attachment 1); 1 | TAA; the Windows libraries can come last and be off until then |
| 4 | 2; 1; haze and bttrails need 6 (distances) | glow, grade, haze copy |
| 5 | 1; the engine's alias renderer (depth into the atlas) | atlases for 7 and every lit program; UBO 2, 3 |
| 6 | 1, 2 | **the scene distances** used by 4, 7, 10; wet volume; portal arrays with 2 |
| 7 | 1; 5 (atlas, for grass shadows); 6 (distances: shafts, sun volume) | - |
| 8 | 1; the engine's alias and brush painters for the wounds | storage 3, 4, 8-12, 15 and unit 18 for the world and alias programs: agree the layout with whoever ports those shaders |
| 9 | 1; 2 for swapchain copies; ImGui's Vulkan backend | - |
| 10 | 1 (nearly all of it is `gfx::`); 6 for soft particles | timing scopes: do vr_profile_client early, every other package measures with it |

Order that keeps a running game: 1 -> 2 (mock, two passes, no foveation) -> 10 and 9 -> 5 and 6 -> 8, 7, 4 -> 3. Packages 4 to 10 can run side by side once 1 and 2 land.

## 9. Not read, not known

* Read in full: the two headers, CAPS.md. Read in long parts: vr_gfx_gl, glutil, water, lighting, wounds, temporal, haze, bttrails, sunvol, grass, text3d, particles. The other files by their GL call
  lines with context (`sk_a.txt` to `sk_d.txt`), the `gfx::`-only ones by those lines alone. Not read: `vr_glsl*.h` beyond layout lines and the quoted functions, ../../QUEST_OPTIMISATIONS.md beyond lines 50-155.
* No run of mine: the trace is another mapper's, on the PC, GLES path included. Nothing here was measured on a Quest.
* The two "bugs of today" (section 6: unit 6's sampler, block 2) come from reading; no picture shows them.
* The Quest 2's limits (4 storage blocks a stage in GLES, the reason for vr_gltexels) are not known for Vulkan.
* Whether the reactive mask is meant to end at the first `State::once` draw.
* `iw/` (r_alias_wounds.c, r_world_arrays.c, r_world_liquidmesh.c, the texture manager's readbacks) belongs to the engine maps; these packages call into it.
