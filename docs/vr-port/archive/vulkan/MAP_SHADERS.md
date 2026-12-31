# Shaders: from the game's GLSL to SPIR-V

Mapped 2026-12-25 on `agent/vulkan`. Paths are under `Quake/`; `iw/` is `vr/iw/`. Targets: [CAPS.md](../../vulkan/CAPS.md); decisions: [DECISIONS.md](../../vulkan/DECISIONS.md).

**Result.** Every shader text the driver got in 11 dumped configurations (2462 texts, 1325 programs) goes to SPIR-V by one script,
`Misc/quakevr/vulkan/glsl_to_vk.py`: 1100 distinct stages, **1100 compile, 1100 pass `spirv-val`** (Vulkan 1.1 and 1.3), no hand edit.
Unchanged, 245 of 2462 compile. **No Vulkan driver has run any of it**: "valid" is not "same picture" (section 5 lists what only a picture shows).

How each claim is known: **[run]** measured here; **[read]** from the source; **[spec]** from knowledge of the APIs, not run.

## 1. The program system [read]

| Step | Where | What |
|---|---|---|
| Sources | gl_shaders.h (4823 lines), vr/vr_glsl*.h (8 files, 5130 lines), vr_carvedtext_glsl.h, vr_flatfov_glsl.h, vr_viewuv_glsl.h; more in modules' .cpp | C string macros, joined by the preprocessor |
| Name to defines | `GL_CreateProgramFromSources` gl_shaders.c:284 | `"world\|OIT 0; MODE 1"` becomes `#define` lines (1024 bytes at most; 2 stages at most) |
| Header | iw/gl_shaders_strings.c:5 | `#version 430`, BINDLESS, REVERSED_Z, QVR_SHADER_AB, QVR_MP, limits (:21, vr_gllimits.cpp:281), multiview lines (:23-26) |
| Last text edit | `VR_GLShaderSource` vr/vr_glsafe.cpp:1340 | the ES text: `#version 320 es` (:1282), precisions (:994), struct copies expanded (:1198), centroid dropped (:1260), vr_gles_define |
| Compile, link | `GL_CreateShader` gl_shaders.c:138, `GL_CreateProgramFromShaders` :210, compute :436 | |
| VR modules' path | `gfx::glProgram` vr/vr_gfx_gl.cpp:1761 (compile :1002), `linkProgram` vr/vr_glutil.cpp:733 | no define list; same `VR_GLShaderSource` |
| Bind | `GL_UseProgram` gl_shaders.c:454 | swaps in the multiview twin while `gl_multiview_draw` |

`VR_GLShaderSource` is called from 8 places: gl_shaders.c:168, vr_dlss.cpp:310, vr_gfx_gl.cpp:1010, vr_glutil.cpp:136 and :353,
vr_spacewarp.cpp:174, vr_temporal.cpp:549, vr_upscale.cpp:253. Dear ImGui compiles its own pair past it (thirdparty/imgui/imgui_impl_opengl3.cpp:887, 895).

### 1.1 Queue, twins, cache

| Part | Where | Facts |
|---|---|---|
| Program lists | gl_shaders.c:46, iw/gl_shaders_cache.c:24, :51, iw/gl_shaders_queue.c:67 | `gl_programs[256]`, `gl_progsources[160]`, `gl_deferred[256]`, `gl_queue[192]` |
| Async set | iw/gl_shaders_async.c:14, :33, :137 | on by default for the ES text; at most 64 compiling (:161); `-shadersasync 0/1` |
| Loading screen | vr/vr_shaderload.cpp:48, :439 | 8 ms budget a frame |
| Binary cache | vr/vr_program_cache.cpp:55-59, :482 | pack version 3, 24 sessions, 128 MB; its header comment: Adreno takes ~51 s for ~120 programs |
| Multiview twins | iw/gl_shaders_multiview.c:136, :184, :219, :315 | a second program from the same source with `GL_OVR_multiview2`, `QVR_VIEW`; passes ported: gl_shaders.c:381-385 |
| Reload | iw/gl_shaders_reload.c:14, :40 | `vr_shader_reload`: the whole set again |
| Settings change | `GL_WorldLiteCheck` iw/gl_shaders_async.c:344 | the **whole set** deleted and made again when the lite word changes |

### 1.2 What is built when

| Moment | Programs | Where |
|---|---|---|
| Start | `GL_CreateShadersAll` gl_shaders.c:510-625: 119 (PC), 93 (ES), 111 (ES with multiview), 155 (`vr_gl_pc_forms 1`), 180 (`vr_gl_pc_forms 15`) [run] | gl_vidsdl.c:1678-1684 |
| Start, VR modules | the list of `submitPrograms` vr_gfx_gl.cpp:3220, `precompilePrograms` :3277, polled :3307 | triangles 12+2, particles, bloom, shadow depth, ... |
| Map load | ES variants for the map: `R_PrewarmSelectedPrograms` r_world.c:998, from gl_rmisc.c:662 (decals :900, arrays :920, boughs :961, translucent decals :981) | |
| First use | getters in iw/gl_shaders_programs.c: decal retro :14, boughs :35, unlit decal retro :55, unlit no marks :72, world :97, alias :106 and :133, water :184, particles :192. ES makes only oit = dither = mode = 0 at the start (:92) | |
| First use, VR modules | vr_envmap.cpp:613, vr_flathdr.cpp:203, :207, vr_lighting.cpp:183, 188, 230, 237, vr_tonemap.cpp:242, 491, 530, vr_water.cpp:776, vr_dlss.cpp:314, vr_spacewarp.cpp:202, vr_temporal.cpp:576, vr_upscale.cpp:280, vr_glutil.cpp:344 | |
| First use of a twin | `GL_MultiviewProgram` iw/gl_shaders_multiview.c:184 | |

**Two existing bugs [run]:**
- `vr_stereo_single 1; r_oit 1; vr_gl_pc_forms 15` ends the game with `gl_programs overflow` (the 256 of gl_shaders.c:46).
- **The Quest's shaders run at medium precision although `vr_gl_mediump` is 0.** Its bit 29 is also set by `vr_gl_alias_nofb`, default 1 (vr_glsafe.cpp:804, :821), and `QVR_MP` asks only for the
  bit (iw/gl_shaders_strings.c:18). No config of the runs sets either, yet `QVR_MP mediump` is in 227 of 296, 527 of 594 and 617 of 686 stages of the three ES sets, and in no PC set (their mask drops the bit).
  Measurements that compared `vr_gl_mediump` 0 and 1 on the Quest with nofb at 1 compared the same shaders. **Mended on `next` on 2026-12-25**: medium precision has bit 6 of its own (`VR_GL_LITE_MEDIUMP_BIT`) and is on
  by default, because it measured faster (../QUEST_OPTIMISATIONS_LOG.md, "Medium precision"). The Vulkan pack requests medium precision on Quest at build time. The old runtime switch is gone and Vulkan uses bit 6 for `NO_RETRO`.

### 1.3 The variants' axes

| Axis | Values | Families |
|---|---|---|
| OIT, DITHER, MODE | 2, 3, 3 | world 18 = 2x3x3, water, particles, sky, alias (OIT, MODE) |
| ALPHATEST, POSEVERTTYPE | 2, 3 | alias 36 = 2x3x2x3 (OIT, MODE, ALPHATEST, POSEVERTTYPE) |
| PDO, NO_DECAL_RETRO, MSAA, WARP, PALETTIZE, ANIM, LAYERED | 2 each | world pdo, oit resolve, view warp, postprocess, sky, layered shadows |
| **Lite word** (settings) | bits below | world, alias, every form of the Quest |
| Multiview | 2 | all ported passes |
| BINDLESS, REVERSED_Z | fixed at start | gl_vidsdl.c:1355; Vulkan: always both |

The lite word, `worldLiteBits` vr/vr_glsafe.cpp:787-905 (on the PC only what `vr_gl_pc_forms`, default 0, lets through: :919-941):

| Bits | Meaning | From |
|---|---|---|
| 1, 2, 4, 8, 16, 32, 128 | no parallax, carving, normal maps, ambient occlusion, caustics, retro light, detail | cvars :794-853 (64 was retro textures, never set: Adreno miscompiled it, :844-848; now medium precision) |
| 1<<8, 9-18 | models' lite form; plain form's 10 feature bits (default mask 255) | :806, :810-814 |
| 1<<19..25 | shadow and light parts, filter in 22-23 | `vr_gl_lights_lite`, default 0 (:869) |
| 1<<26, 27 | plain lights' loop, without the rig's lights | :855-867 |
| 1<<28 | models lit at their vertices | :897 |
| **1<<6** | GLES reference only, `vr_gl_mediump` after the fix on 2026-12-25 | Vulkan uses `NO_RETRO` here |
| 1<<29 | form without the fullbright read (:821) | `vr_gl_alias_nofb`, default 1 |
| 1<<30 | form without the dynamic lights' loop | :825 |

With the defaults (`vr_gl_lights_lite 0`) the world's part alone can take 96 x 3 = 288 values, for each of its 18 programs and their twins. It cannot be enumerated offline.

## 2. The dump [run]

The build's own objects linked again with a copy of vr_glsafe.cpp whose `VR_GLShaderSource` also writes each final text; mock headset, hidden, `map e1m1`, program cache off. The source tree is unchanged
(`git status`: only new files under `Misc/quakevr/vulkan/` and `docs/vr-port/vulkan/`).

| Set | How | Linked | Plain / twins | Unique stages | GLSL MB | Drawn with, plain / twins |
|---|---|---|---|---|---|---|
| pc_vr | PC form, VR, two passes | 296 | 183 / 113 | 511 | 25.2 | 43 / 0 |
| pc_nobindless | `-nobindless` | 296 | 183 / 113 | 511 | 25.2 | 43 / 0 |
| pc_flat | `-flatscreenmode` | 185 | 185 / 0 | 298 | 13.3 | 52 / 0 |
| pc_single | `vr_stereo_single 1` | 248 | 183 / 65 | 420 | 24.0 | 38 / 6 |
| pc_features | + OIT, all PC forms (ended by the overflow) | 439 | 264 / 76 | 606 | 40.4 | 6 / 0 |
| pc_hub | start, e1m3, vrstart | 184 | 184 / 0 | 298 | 13.5 | 55 / 0 |
| pc_misc | space warp test, probes, temporal | 187 | 187 / 0 | 302 | 13.3 | 52 / 0 |
| pc_lean | `vr_gl_pc_forms 1`, lean models | 339 | 219 / 0 | 368 | 19.2 | 44 / 0 |
| es_vr | `-glescompat -glesclipcontrol` | 176 | 176 / 0 | 296 | 13.8 | 45 / 0 |
| es_quest3 | + `-glesdebug keep:views`, Quest 3 preset, single pass | 455 | 214 / 112 | 594 | 33.7 | 34 / 8 |
| es_quest2 | + `-gllimits 24 4 4 24`, Quest 2 preset | 584 | 219 / 153 | 686 | 41.9 | 57 / 11 |

The no-bindless form differs from the PC form only in `BINDLESS`. `vr_multiview_check`: 113 of 113 (PC), 112 of 112 (Quest 3), 90 of 90 (Quest 2).

**In no dump:** the in-tile grade (vr_tonemap.cpp:242, needs framebuffer fetch), DLSS's depth copy (vr_dlss.cpp:314), the depth readback (vr_glutil.cpp:344),
`alias min`, the sun volume with SUNVOL_FETCH, the multiview twins of the PC's gore, skin and lean forms and of `world unlit decal retro`, ImGui's pair. The depth copy and
the readback were converted from their source (both valid). The in-tile grade itself was **not**: only a small stand-in with the same `inout` output.

## 3. The unchanged text through glslang [run]

`glslang -V --target-env vulkan1.3 -C` on 2462 stages (1207 PC, 1255 ES). No error falls outside these classes and what follows from them.

| Class | Errors | Stages PC / ES | Example | Converted to |
|---|---|---|---|---|
| Loose uniforms outside a block (all have `layout(location=N)`) | 3140 | 541 / 657 | gui | one block a program: push constants, or a uniform buffer when too big |
| `gl_VertexID` | 3123 | 418 / 475 | viewblend | `gl_VertexIndex` (both count the base vertex) |
| `gl_InstanceID` | 927 | 452 / 475 | world | base + ID: `gl_InstanceIndex`; alone: `gl_InstanceIndex - gl_BaseInstance` |
| `gl_DepthRange` | 764 | 364 / 400 | vr_glsl_surface.h:159, :162 | a vec2 in the loose block |
| Varying or output without a location | 438 | 40 / 37 | VR modules only, 36 declarations | locations by name over the program |
| `gl_DrawIDARB`, `gl_BaseInstanceARB` | 122 each | 122 / 0 | world | `gl_DrawID`, `gl_BaseInstance` |
| `GL_ARB_bindless_texture` | 110 | 110 / 0 | gl_shaders.h:1085-1089, 1603, 1712 | a table: `QvrTextures[int(h.x)]` |

What compiles but means something else, or needs a feature:

| Construct | Occurrences (stages) | Verdict |
|---|---|---|
| Bindings | all have one | GL has 4 number spaces, Vulkan one a set: UBO N to set 0 N, SSBO to set 0 16+N, sampler to set 1 N, image to set 1 64+N |
| `GL_OVR_multiview2` | 1024 stages | not an error of glslang; still changed to `GL_EXT_multiview`, `gl_ViewIndex`; the view count is the pass's view mask |
| `gl_FragCoord` | 6803 (1075) | no change if images keep GL's row order (5.1) |
| `dFdy`, `fwidth` | 5736 (917) | the same |
| `gl_ClipDistance` | 1673 (839 vertex, twins included) | **5.2** |
| `noperspective` | 1722 | native; ES's stand-in goes |
| `gl_PrimitiveID` in a fragment shader | alias, alias lean, alias opaque (vr_glsl_alias.h:1847) | needs `geometryShader`: Quest 3 and the RTX 4090 have it |
| `gl_ViewportIndex` | 14 (layered shadows, PC only) | needs `shaderOutputViewportIndex`; no `gl_Layer` anywhere |
| `gl_SampleID` | 16 (oit resolve, MSAA) | `sampleRateShading` |
| Image formats rg32ui, r8ui, r8 (PC form) | 217 modules | `shaderStorageImageExtendedFormats`: both have it; the ES widening (vr_glsafe.cpp:1383) can go |
| `samplerBuffer` | ES text only, units 32-41 (vr_gltexels.cpp:46-61) | the Quest 2's storage block limit; not needed with descriptor indexing |
| Implicit conversions | none left: all 1100 compile without one edited | the "cannot convert" errors of the raw text follow from undeclared built-ins |
| `std140` / `std430` | all blocks say one | valid as they are; `layout(shared)`: none |
| `subroutine`, `gl_FrontFacing`, `gl_PointCoord`, `interpolateAt*`, uniform initialisers, legacy built-ins | 0 | |
| `inout` output (framebuffer fetch) | 0 in the dumps; the in-tile grade | a subpass input, a real render pass on the Quest (CAPS.md: no `dynamic_rendering_local_read`) |

## 4. The converter: `Misc/quakevr/vulkan/glsl_to_vk.py` [run]

It works on a whole **program** after `glslang -E`, since the loose block and the varyings' locations must agree between stages. Its own docstring lists the 11 rules.

| Run | Compiled | `spirv-val` |
|---|---|---|
| Vulkan 1.1, 128 bytes of push constants | 1100 of 1100 | 1100 |
| Vulkan 1.3, 256 bytes | 1100 of 1100 | 1100 |
| Vulkan 1.3, texture table through `nonuniformEXT` | 1100 of 1100 | 1100 |

Its checks can fail: with a wrong uniform type, an input nobody writes, a sampler without a binding, an initialiser, broken text and a cut module each was reported. On 322 stages the
number of texture reads is the same before and after, and all 51 texts with `mediump` keep it as RelaxedPrecision.

Set layout used (4 sets; the Quest 3 has 7): 0 buffers, 1 textures and images, 2 the texture table, 3 loose uniforms that do not fit.

### 4.1 Left for hands

| What | Where | Why the script cannot |
|---|---|---|
| Handles to table indices | C: the call parameters' `txhandle`, `fbhandle`, `nmhandle`, `sphandle` (gl_shaders.h:520-523) | the shader reads `.x` as an index; the C side must write one and own the table |
| Uniform calls | every `glUniform*` | becomes a write at the reflection's offset; the reflection in report.json gives location to offset |
| `gl_DepthRange` | `GL_DepthRangef` gl_rmain.c:610-633 | the C side must pass (near, difference) in 764 of 1325 programs |
| Clip planes | glEnable at r_world.c:1196, r_alias.c:783, iw/r_world_solidsplit.c:100, vr_lighting.cpp:1127, vr_tonemap.cpp:506 | the enabled planes become specialization constant 0 of the pipeline |
| In-tile grade | iw/gl_shaders_reload.c:59, vr_tonemap.cpp:242 | render pass with an input attachment |
| Generated sources | the VR modules' own .cpp strings, ImGui | ImGui has a Vulkan backend of its own upstream; only the GL one is in the tree |
| Descriptor layouts | | from **live** resources (6.2), not declared ones |

## 5. Right by the validator, wrong on the screen

### 5.1 Row order, winding, depth [spec]

If every offscreen image keeps GL's row order (positive viewport height; row 0 is NDC y = -1 in both APIs), `gl_FragCoord`, `dFdy` and texture coordinates keep their numbers in all 57
families that use them. Two things change: the front face turns over (`glFrontFace(GL_CW)`, gl_vidsdl.c:1551, becomes counter-clockwise), and the last copy to the window or the headset flips.
Depth needs nothing: `glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE)` (gl_vidsdl.c:1542) is already Vulkan's range. A negative viewport height instead would touch every one of those shaders.

### 5.2 Clip planes: found by reading, not by any tool

GL applies `gl_ClipDistance[N]` only while plane N is enabled (the Quest's GL ES driver doesn't: it cuts by every one written, [PROBES.md](../../vulkan/PROBES.md), 6). **Vulkan applies every one the shader writes.** All 8 world families always write plane 2, meant only for the solid
split (iw/r_world_solidsplit.c:100-108). Converted word for word, the world would lose its walls: 6 families write `gl_Position.w - (Parallax3.y - 1.0)` (all nearer than the parallax's reach
cut, when vr_lighting.cpp:3473 sets one), and `world pdo` and `world depth pdo` write `Parallax3.y + 1.0 - gl_Position.w` (with no reach set, all farther than 1 unit cut).
The first version of the script had this fault and passed validation. Now all 259 writes in 132 vertex stages go through a specialization constant
(`QvrClipPlanes`, id 0; 0 = no plane), folded when the pipeline is made.

### 5.3 The rest

| Hazard | Where | Note |
|---|---|---|
| Vertex attribute signedness | `ivec4 in_styles`, `in_indices`, fed GL_UNSIGNED_BYTE (r_world.c:644, iw/r_alias_meshpool.c:57, vr_envmap.cpp:769, vr_water.cpp:4686) | must match in Vulkan; the script makes them unsigned (107 stages) |
| `flat` varyings: GL takes the last vertex, Vulkan the first | 36 names; MAP_GL_API.md section 10 looked at which differ inside a triangle | `VK_EXT_provoking_vertex` is on both devices |
| Varyings: a location for each float | 102 of the Quest's 315 fragment stages reach past component 108, up to 120; `maxFragmentInputComponents` is 112 there, 4 of them for built-ins | share locations by `component =`; none has more than 52 (PROBES.md, 5.4) |
| Texture table index | flat, one per draw, 7 forms | plain indexing is enough for an index that is the same in a draw, in multi-draws too (measured: PROBES.md, 6) |
| Storage writes in a vertex shader | `MotionCurBuffer`, 21 stages | `vertexPipelineStoresAndAtomics`: both have it |
| Adreno work-arounds in the ES text | struct copies vr_glsafe.cpp:1198, centroid :1260, RetroBegin :844-848 | the Vulkan compiler is another one: check each again, neither keep nor drop blindly |
| Equal-depth pre-pass | `invariant gl_Position` gl_shaders.h:705, 1951 | kept in the SPIR-V; pre-pass and main pass must also take the same specialization values |

## 6. Uniforms and resources [run]

### 6.1 Loose uniforms, by program

| Bytes | PC (662) | ES (663) |
|---|---|---|
| none | 68 | 37 |
| 1 to 64 | 480 | 516 |
| 65 to 128 | 39 | 37 |
| over 128 | 75 | 73 |

At 128 bytes (Vulkan 1.3's guaranteed minimum [spec]) 1072 programs use push constants and 148 a buffer; at 256 (both measured devices) 1117 and 103. The main scene is tiny: alias 24, world 12, water,
sky and depth 4, gui 16. `gl_DepthRange`'s 8 bytes are included.

Over 256 bytes (std140): wound paint box 1364, wound paint 1300, vr envmap 1120, vr particles 944-952 (retro forms 672), vr tube 660, vr triangles 588 (retro 584), rain 448, light shafts 320.
129 to 256: vr mirror 248, postprocess 236, dust motes 224, visor layer 212, space warp 184, temporal resolve 176, heat haze 168, bent mesh 136, bullet time trails 136.

### 6.2 Resources a program really reads

After `-O`; the declared numbers are higher (PC 19 samplers, ES 23), as macros declare what a variant never uses.

| Most in one program | PC | ES |
|---|---|---|
| Samplers | 15 (world) | 20 (alias, 5 of them texel buffers in the vertex stage) |
| Storage images | 3 (temporal resolve) | 3 |
| Uniform buffers | 6 (world boughs) | 4 |
| Storage buffers | 11 (alias); a stage: 8 vertex, 5 fragment, 5 compute | 11 |

388 distinct live sets over 1325 programs; 110 programs read the texture table; 959 read storage buffers in the vertex stage. Distinct declarations: 12 uniform blocks, 42 storage blocks,
15 images, 112 samplers. **Unit 18** is declared as `sampler2D GatePictureTex` (vr_glsl_surface.h:544) and `sampler2DArray PermDecalAtlas` (vr_glsl_world.h:514) in 116 stages, but no stage reads both: a layout made from
declarations would clash, one made from live resources does not.

### 6.3 Uniform buffers by number

| N | Block | Read by | Bound at |
|---|---|---|---|
| 0 | FrameDataUBO | 35 families | gl_rmain.c:1119 |
| 1 | FrameCullUBO; InputUBO | cull/mark; light cluster | r_world.c:242; gl_rlight.c:250, 262 |
| 2 | AOBlock; CarvedTextUBO; GrassUBO; MossUBO | alias, world; carved text; grass; moss | vr_ao.cpp:2441; vr_carvedtext.cpp:481; vr_grass.cpp:7758, 8085; vr_amb_moss.cpp:2850 |
| 3 | RetroUBO | 19 families | vr_retro.cpp:468, 1394 |
| 4 | BoughBlock | world boughs | vr_treeboughs.cpp:1621 |
| 5 | QvrStereoUBO | the multiview twins | vr_stereo_single.cpp:814 |
| 6 | WetBlock | world, water, grass, moss | vr_weather.cpp:805 |
| 7 | TemporalBlock | alias, world, motion | vr_temporal.cpp:712, 1189 |

### 6.4 Storage buffers by number (graphics; compute in brackets)

| N | Block and owner | Bound at |
|---|---|---|
| 0 | LightBuffer; PaletteBuffer; Particles, Rings, Data of the VR passes | gl_rmain.c:1106; :462, gl_texmgr.c:2628, 2680; vr_gfx_gl.cpp:2446, 2768, 2861, vr_ropeshadow.cpp:423 (saves and restores the lights :472) |
| 1 | CallBuffer (world, sky, water); InstanceBuffer (alias) [indirect commands] | r_world.c:652, 662, 674, iw/r_world_liquidmesh.c:33, 42; r_alias.c:910, 918 [r_world.c:213, 221] |
| 2 | InstanceBuffer (world); PoseBuffer, BlendShapeBuffer (alias) [index buffer] | r_world.c:1234, 1449; r_alias.c:911, 918; iw/r_alias_wounds.c:115 [r_world.c:229] |
| 3 | DecalBuffer [visibility] | vr_decals.cpp:4101 [r_world.c:237] |
| 4 | DecalGridBuffer (world); HumMaskBuffer (alias) [mark surfaces] | vr_decals.cpp:4102; vr_humlook.cpp:2238 [r_world.c:238] |
| 5, 6 | VertCmdBuffer, CmdCallBuffer (ES arrays) [surfaces, gather, merge] | iw/r_world_arrays.c:309, 311 [r_world.c:239, 627, 628; iw/r_world_arrays.c:40, 41] |
| 7 | FaceBuffer (alias layered); DrawBuffer (layered shadows) [remap, merge items] | r_alias.c:777; vr_lighting.cpp:985 [r_world.c:630; iw/r_world_arrays.c:43] |
| 8, 9 | SmoothRest, SmoothSwing (alias) [merge indices] | vr_animsmooth.cpp:947, 948 [iw/r_world_arrays.c:44, 45] |
| 10 | PermDecalTableBuffer | vr_permdecals.cpp:1526 |
| 11 | PoseFracBuffer (alias); WorldHoleBuffer (world, shadows) | r_alias.c:913, 921; vr_geomod_draw.cpp:152 |
| 12 | DecalReachBuffer (world); DentBuffer (alias) | vr_decals.cpp:4103; vr_dents.cpp:920 |
| 13, 14 | MotionCur, MotionPrev (alias); 13 also ParticleWaste | vr_temporal.cpp:964, 965; vr_gfx_gl.cpp:2374 |
| 15 | BarrelMaskBuffer (alias) [StatsBuffer] | vr_barrelmask.cpp:882 [vr_temporal.cpp:1466] |

Every number but 10 and 14 means different things in different programs: one shared layout needs the owners split (frame, world, alias, pass), or a layout per program from the reflection.
Samplers and images by unit, with all owners: `scratch/shaderdump/live.txt`.

## 7. Cost [run]

`glslc` (shaderc, glslang inside), RTX 4090 PC with 32 threads, one process per share of the files. Other work ran beside it: read these as upper bounds.

| Stages | 1 process | 4 | 8 | 16 |
|---|---|---|---|---|
| PC, single pass (282), no optimiser | 3.43 s | 1.62 | 1.33 | 1.28 |
| the same, `-O` | 32.46 s | 8.43 | 5.52 | 4.26 |
| Quest 3 (370), no optimiser | 3.19 s | 1.30 | 1.07 | 1.10 |
| the same, `-O` | 20.90 s | 9.66 | 6.18 | 4.45 |
| all (1100), no optimiser | 15.92 s | 5.08 | 3.72 | 2.62 |
| all, `-O` | not run | 48.44 | 28.13 | 17.57 |

About 12 ms a stage without the optimiser, ~115 with; the largest (a `world decal retro` fragment, 0.28 MB of SPIR-V) 98 ms and 507 ms. This is only GLSL to SPIR-V: the driver's own pipeline compile comes after it and
is in [PROBES.md](../../vulkan/PROBES.md), 5.1: the Quest's 326 programs 24 s on its 4 threads, 0.08 s from a cache file. For scale, the GL driver took 7.6 to 14.4 s for the 119-program start set without its cache.

| SPIR-V | Stages | Plain MB | `-O` MB | `-O`, deflated MB |
|---|---|---|---|---|
| Everything dumped | 1100 | 102.9 | 82.1 | 26.8 |
| PC, single pass | 282 | 24.6 | 21.9 | 7.1 |
| PC, flat | 222 | 13.5 | 11.9 | 3.9 |
| Quest 3 | 370 | 22.5 | 15.9 | 5.2 |
| Only what drew in the dumps | 244 | 12.4 | 10.0 | 3.3 |

Debug names removed but not optimised, all 1100 are 91.3 MB (28.9 deflated).

### 7.1 An offline build

| Way | What ships | Needs | Trouble |
|---|---|---|---|
| All variants | not possible | | the lite word (1.3) |
| Presets offline, the rest at run time | ~5-7 MB a platform, plus a compiler | glslang or shaderc linked into the PC and the Quest build (the NDK carries shaderc's source; its glslc compiled all 1100), a disk cache by text hash | a setting change compiles on the device |
| **Lite word as specialization constants** | one SPIR-V a program, ~5-7 MB, no compiler on the device | `#if` over the lite defines turned into `if` over constants, in vr_glsl_world.h, vr_glsl_alias.h, gl_shaders.h; declarations stay | Adreno drops dead code from specialization as well as from missing text (**measured**: world x1.021, models x1.000, PROBES.md, 5.2); the comment at vr_glsafe.cpp:776 says it pays for mere presence: true of uniform branches (x3.18) |
| Developer | GLSL compiled at run time behind `vr_shader_reload` | the same compiler, developer builds only | |

162 macros are tested in `#if` lines; about 70 are `QVR_PROBE_*`, never set in play.

## 8. What Vulkan lets go of

| Goes | Why |
|---|---|
| The ES text and all its rewriting (vr_glsafe.cpp:983-1340) | one Vulkan GLSL for all; `mediump` (QVR_MP) for the Quest as a choice of its own, not a shared bit |
| The no-bindless form | descriptor indexing on the Quest 3 (CAPS.md). The texture arrays and their merge (iw/r_world_arrays.c) stay until the replayed frames show something faster (PROBES.md, 4.7) |
| Texel buffer forms (vr_gltexels.cpp) | storage blocks are not scarce |
| Multiview twins linked apart | still a module each: `gl_ViewIndex` needs the MultiView capability, and a pipeline is tied to its view mask |
| Program binary cache (vr_program_cache.cpp) | `VkPipelineCache`, `VK_KHR_pipeline_binary` |

## 9. Not read, not known

- gl_shaders.h and the vr_glsl files were searched and seen through the dumps, not read line by line; ImGui's shaders were not converted.
- No picture was compared. (Every module became a pipeline on the RTX 4090, the Quest 3 and lavapipe since: PROBES.md, 5.1.)
- Quest 2: nothing measured, its set here is the PC driver told to have the Quest 2's limits. AMD, Intel, Mesa: not measured.
- Hitches from pipelines made in play.
- `alias min`, the in-tile grade's real text and the twins named in section 2 were never dumped.
- The rate at which the lite word changes in real play (each change remakes the set today) was not measured.

Scripts and raw results (not for the repository): `scratch/shaderdump/`. Rerun: `corpus.py`, then `glsl_to_vk.py --programs corpus.json --stages corpus --out <folder> --sdk <Vulkan SDK> --target vulkan1.3 --push-limit 256 --spirv-val`.
