# vr_dump: the names, and the bytes both sides write

`vr_dump` writes an image's or a buffer's raw bytes, so that a piece of the port can be compared with OpenGL where a picture says too little (DESIGN.md, "The reference"). The reference tree (`agent/vkref`, `Quake/vr/vr_ref_dump.cpp`) has it for GL;
piece B3 writes the same command for Vulkan (`qvk_read`, `qvk_read_buffer`). A name is the GL label there and the `name` of the `qvk_image` or `qvk_buffer` here: **whoever makes one keeps the name of this list**, letter for letter.

## The command

```
vr_dump image  <name> <level> <file>     one level
vr_dump buffer <name> 0 <file>           the whole buffer
vr_dump list <file>                      everything there is: kind, name, shape, w x h x d, levels, samples, format or bytes, a hash (FNV-1a, 64 bits) of each level
vr_dump_test [<folder>]                  images and a buffer planted with known bytes, dumped, compared, their hashes in the list too: the last line is "vr_dump_test: 13 passed, 0 failed"
```

- `_` in the name also stands for a blank: `vr_dump image shadow_atlas 0 f.bin`, or `"shadow atlas"`.
- Several with one name: `<name>#0`, `#1` ..., in the order of the list (the order they were made in, as a rule). Without a number the first is taken, and the console says so. On Vulkan `<name>#new` is the image of them that was used last: the last frame's of three that take turns (`light clusters`).
- `<name>:stencil`: a depth and stencil image's stencil. Without it, its depth.
- A failure is a line `vr_dump: FAIL ...`; success a line with the size, the format and the hash.

## The bytes

| What | Rule |
|---|---|
| Rows | GL's: the first row is the picture's bottom (DESIGN.md section 6). No gaps between rows |
| Layers, slices, faces | one after the other in one file; cube faces +X -X +Y -Y +Z -Z |
| `R8 RG8 RGBA8 R16 RGBA16 R16F RG16F RGBA16F R32F RG32F RGBA32F`, the whole numbers (`R8UI R16UI R32UI RG8UI RG16UI RG32UI RGBA8UI RGBA16UI RGBA16I RGBA32UI`) | as they are stored |
| `RGB8`, `SRGB8` | as RGBA8, alpha 255 (Vulkan has no RGB8). sRGB formats: the stored bytes, not decoded |
| `RGB16F` | as RGBA16F, alpha 1 |
| `R11G11B10F`, `RGB10_A2` | 4 bytes, packed as in `VK_FORMAT_B10G11R11_UFLOAT_PACK32` and `VK_FORMAT_A2B10G10R10_UNORM_PACK32` (red in the low bits: GL's `_REV` types are the same) |
| Depth (`D16 D24 D32F D24S8 D32FS8`) | 4 bytes a texel, a float 0..1. GL's D24S8 against the port's D32S8: equal to 1/2^24 only |
| Stencil | 1 byte a texel |
| `BC1`-`BC7` | the blocks as they are |
| More than one sample, renderbuffers | refused: dump what they are resolved into |

A buffer whose content an atomic counter orders (the world's culled indices and draws) differs in order from frame to frame on GL already: compare counts, not bytes. What the GPU writes in play is a frame's content: freeze the scene (`pause`, `vr_fixed_frames 1`) and dump at the same frame of the script.

## Images

Sizes: a window of 960x540, or the mock headset's eyes of 1024x1024; `w x h` is the picture's size (the eye's, or the window's, times the render scale). `made in` is the GL side's file.
Formats and sizes are those of `vr_dump list` in 16 golden scenes on the PC (two of them with the Quest's preset, eyes of 922x922). Rows marked † were in none of these lists: their format is read from the code.

| Name | What it is | Format | Size | Made in |
|---|---|---|---|---|
| `scene colors` | the scene as it is drawn; in VR the eyes' own (the same name twice: the window's framebuffers exist too) | eyes: R11G11B10F. Window: RGB10_A2; RGBA16F in flat play | w x h, `vid_fsaa` samples | gl_rmain.c, vr_stereo.cpp |
| `scene depth/stencil` | its depth and stencil | eyes and flat play: D32FS8. Window of a VR game, and the Quest's preset: D24S8 | the same | the same |
| `resolved scene colors` | the scene's samples resolved, for whatever reads it | as `scene colors` | w x h | gl_rmain.c |
| `composite colors`, `composite depth/stencil` | what the scene is resolved into: post effects, HUD and menu draw here. Without MSAA the scene itself is drawn here | as `scene colors`, `scene depth/stencil` | w x h | gl_rmain.c, vr_stereo.cpp |
| `oit accum`, `oit revealage` | order-independent transparency: the sum of colours, what is left of the background | RGBA16F; R8 | as the scene | gl_rmain.c, vr_stereo.cpp |
| `stereo layered scene target` | the portals' views: an array, a layer a view (1, 2 or 4 of them) | R11G11B10F | w x h x views | vr_stereo.cpp |
| `single-pass stereo colors`, `single-pass stereo depth/stencil` | both eyes' scene in one array (`vr_stereo_single 1`). The views GL makes of its layers have no name: they are the same memory | as `scene` | w x h x 2 | vr_stereo_single.cpp |
| `eyes' depth/stencil (two layers)` † | the depth of the Quest's direct path | D24S8 | w x h x 2 | vr_stereo.cpp |
| `stereo resample target` | an eye on its way to another size | RGBA8 | the eye's times the scale | vr_stereo.cpp |
| `xr swapchain image (mock)`, `xr swapchain <what>` | the runtime's images | RGBA8, sRGB on a runtime | the eye's, the panel's | vr_backend_*.cpp |
| `vr scene distances` | the scene's distances, for soft particles and liquids | R32F | half of w x h | vr_water.cpp |
| `vr haze scene copy`, `vr haze scene copy (half)` | what the heat haze bends | as the scene | w x h, half | vr_haze.cpp |
| `vr particles (half size)` | near smoke, drawn smaller | RGBA16F | half | vr_gfx_gl.cpp |
| `vr particles (reverse order)` † | particles drawn from the front to the back | RGBA16F | w x h | vr_gfx_gl.cpp |
| `gore wash stencil` † | which pixels a stream of water has washed | S8, or a D24S8 | w x h | vr_wounds.cpp |
| `vr bloom down`, `vr bloom up` | the bloom's chain: several of each name. An image a step, no mip levels | R11G11B10F | a quarter, an eighth, a sixteenth | vr_bloom.cpp |
| `vr bloom mean` | the frame's mean brightness | R11G11B10F | 1x1 | vr_bloom.cpp |
| `vr flat look copy` | the flat screen's post effects read it | as `composite` | w x h | vr_flatlook.cpp |
| `vr flat hdr target` †, `vr flat hdr match` † (tests: `vr flat hdr test in`, `test out`) | the window's picture on an HDR screen | RGBA16F | the window's | vr_flathdr.cpp |
| `vr upscaled window`, `vr upscaled eye`, `vr window view to upscale` † | FSR 1's and NIS's output and input | RGBA16F, RGBA8 | full size | vr_upscale.cpp |
| `vr nis scaler coefficients`, `vr nis usm coefficients` | NIS's tables | RGBA32F | 2 x 64 | vr_upscale.cpp |
| `taa history` | an eye's two histories: `#0`, `#1`, then the other eye's | RGBA16F | w x h | vr_temporal.cpp |
| `taa history depth` | with each its depth | R32F | w x h | vr_temporal.cpp |
| `taa motion` | motion vectors and depth (RGBA16F when only SpaceWarp needs them) | RGBA32F | w x h | vr_temporal.cpp |
| `taa reactive mask`, `taa debug view` | where history counts less; the debug picture | R8; RGBA16F | w x h | vr_temporal.cpp |
| `vr shading rates L` †, `R` †, `(two layers)` † | foveation on the PC: a rate a tile | R8UI | w/16 x h/16 | vr_foveated.cpp |
| `light clusters`, `light clusters (right eye)` | which lights reach a cell of the view: written by a compute shader. The reference's first one holds the last view drawn, the right eye's is there with `vr_stereo_single 1`; on Vulkan each view of a frame has its own, `light clusters, view 2` the second one's, and one of two eyes the right eye's cells behind the left's (64 deep) | RG32UI | 32x16x32 | gl_rlight.c, vr_stereo_single.cpp |
| `shadow atlas`, `shadow static atlas` | the lights' shadow maps; those that don't change. `shadow atlas placeholder`: 1x1, when there are none | D32F | 8192 x 5120, 6144 x 4096: as many tiles as there are lights | vr_lighting.cpp |
| `lightmap`, `luxmap` | the world's light and its directions, pages side by side | RGBA8 | 3840 x 768 in e1m1 | r_brush.c |
| `dynamic lightmap` † | the dynamic lights on the world's faces, added up on the CPU and uploaded (the Quest's form, or `vr_gl_pc_forms 4`) | RGB10_A2 | the lightmap's | vr_dlightmap.cpp |
| `palette lut` | the nearest palette colour of every colour (retro) | R8UI | 128x128x128 | gl_texmgr.c |
| `vr grade <name>` | a colour grade | RGBA8 | 32 x 32 x 32 | vr_tonemap.cpp |
| `decal atlas` | decals drawn into slots | RGBA8, 12 levels | 2048 x 1280 | vr_decals.cpp |
| `vr permanent decals` | bullet holes and scorches baked for good: a layer a page | RGB10_A2, 4 levels | 4096 x 4096 x pages | vr_permdecals.cpp |
| `particle atlas` | the particles' pictures | RGBA8, 10 levels | 528 x 528 | vr_particles.cpp |
| `wound slots`, `wound fine slots`, `wound blood slots` | what is painted on monsters: a layer a monster | RGBA8, RGBA8, R8 | 256 x 256 x 128, 1024 x 1024 x 4 | vr_wounds.cpp |
| `detail textures` † | close-up detail: an array | RGBA8, all levels | 512 x 512 x kinds | vr_detail.cpp |
| `world array <n> map <k>` † | the world's textures gathered into arrays (the Quest) | as the textures | a layer a texture | vr_worldarrays.cpp |
| `vr envmap`, `envmap cube` †, `envmap probe cube` † | the world as a cube, small, for reflections. `envmap face view`: GL's views of its faces, not in the port | R11G11B10F, 7 levels | 64 x 64 x 6 | vr_envmap.cpp |
| `vr water cube` | the liquids' reflections, `#0` and `#1` in turns | RGBA16F, 8 levels | 128 x 128 x 6 | vr_envmap.cpp |
| `envmap depth`, `envmap probe depth` | the faces' depth | D32F | the cube's | vr_envmap.cpp |
| `vr liquid volume` | where liquids are in the map | R8 | a voxel every 16 units: 133x162x31 in e1m1 | vr_water.cpp |
| `vr sun volume (light shafts)`, `vr sun dust` | where the sun reaches; the dust's noise | R8 | 152x256x158 in e1m1; 128x128x128 | vr_amb_sunvol.cpp |
| `vr sun volume half` | the light shafts, drawn at half size | RGBA16F | half | vr_amb_sunvol.cpp |
| `ambient webs atlas` | cobwebs | RGBA8, 11 levels | 1024 x 592 | vr_amb_webs.cpp |
| `vr rain map`, `vr rain light` | where rain falls, how high; its light | RGBA16I; RGBA8 | the map's | vr_rainmap.cpp |
| `grass bend map`, `grass burn map`, `trees' burn map` | what has bent and burnt them | RGBA32UI, RGBA8, RGBA8 | 512 x 512, 1024 x 1024, 512 x 512 | vr_grassbend.cpp, vr_grassburn.cpp, vr_treeboughs.cpp |
| `gate picture` | what a gate shows of its map | RGBA16F, all levels | 2048 a side at most | vr_gatepicture.cpp |
| `vr visor atlas` | the visor's panels, each a tile | RGBA8 | 8192 x 1280 | vr_visor.cpp |
| `vr visor glass a`, `b` | the picture behind the glass, blurred in turns | RGB10_A2 | half | vr_visor.cpp |
| `vr visor tint mask` †, `vr headset centre popup` † | the visor's tint; the popup's picture | RGBA8 | small | vr_visor.cpp |
| canvases: `visor panel`, `ammo screen <n>`, `gadget screen`, `gadget fps`, `gadget hologram`, `holster menu`, `bindings panel`, `level bar`, `panel board`, `panel canvas`, `world menu panel`, `world text board`, `vr keyboard`, `toolgun panel`, `wave editor`, `spectator preview`, `arena cards`, `doom screen` | 2D drawn once, shown in the world: `RenderTarget`s of `gfx::`, several of a name possible | RGBA8, all levels | the panel's | vr_gfx_gl.cpp and the panel's own file |
| `loading backdrop`, `loading picture` | the start's pictures | RGBA8 | the pictures' | vr_shaderload.cpp |
| `menu icon`, `menu emblem`, `toolgun icon`, `body preview`, `shootlights lamp`, `shootlights screen`, `weather studio map` | small pictures that the game draws or reads | RGBA8 | small | vr_menu_icons.inc, vr_toolgun_icons.cpp, vr_shootlights_client.cpp, vr_weatherstudio.cpp |
| `vr_gfx_selftest` | the self-test's page (below) | RGBA8 | 1024 x 1024 | vr_gfx_selftest.cpp |

**The texture manager's.** Every `gltexture_t` has its own name as its label, cut to 63 letters: `progs/soldier.mdl:frame0`, `maps/e1m1.bsp:tech04_1`, `gfx.wad:conchars`, `<texture>_vrnorm` (normal maps), `_luma`, `_spec`, `_fullbright`,
`vr_fontstyle_<name>`, `vr_bigfont`, `vr_carved_letters`, `vr_gadget_<pic>`, `scrap`, `notexture nulltexture whitetexture greytexture blacktexture flatnormaltexture`, `qvrgeomod:<material>`, `qvrladder:<material>_<n>`. RGB8 where there is no alpha, else RGBA8; the
manager's own mip levels, equal byte for byte in the port (DESIGN.md section 7). `vr_dump list` names them all for a map; the ones with one name for several (an animated texture in two maps) differ by `#n`.

## Buffers

| Name | What it is | Size in e1m1 | Made in |
|---|---|---|---|
| `brushverts` | the world's and the brush models' vertices, 68 bytes each | 8.8 MB | r_brush.c |
| `bmodel indices`, `bmodel indirect cmds` | the drawn triangles and draws: **written by the cull's compute shader**, counts only | 1.0 MB, 495 KB | r_brush.c |
| `bmodel surfs`, `bmodel marksurfs`, `bmodel vertex commands` | the cull's input | 353 KB, 53 KB | r_brush.c |
| `alias mesh pool <n>` | the models' vertices, poses and indices: 64 MB each | 64 MB | iw/gl_mesh_pools.c |
| `<model> indices`, `<model> vertices` | a model with buffers of its own | | gl_mesh.c |
| `src palette buffer`, `remapped palette buffer` | the palette, and as it is shown now | 1 KB | gl_texmgr.c |
| `dynamic host buffer <n>`, `dynamic device buffer <n>` | GL's frame rings. **Not in the port** (`qvk_upload`, `qvk_gpu_space`) | 8 MB, 1 MB | gl_rmisc.c |
| `vr liquid mesh verts`, `vr liquid mesh indices` | the liquids' fine mesh, 40 bytes a vertex | 537 KB, 266 KB | vr_water.cpp |
| `vr envmap colours`, `vr envmap indices`, `vr envmap averages` | the reflections' world: a colour a vertex, its indices, each texture's mean colour | 1.0 MB, 175 KB | vr_envmap.cpp |
| `vr humlook masks`, `vr barrel masks` | which part of a model is skin, metal, a fuel barrel's face | 512 KB | vr_humlook.cpp, vr_barrelmask.cpp |
| `vr flesh dents`, `vr anim smooth rest` | the wounds' dents; the smoothed animation's rest | 362 KB | vr_dents.cpp, vr_animsmooth.cpp |
| `vr_grass chunk`, `vr_moss chunk` | a chunk's blades, 72 bytes each: many of a name | small | vr_grass.cpp, vr_amb_moss.cpp |
| `vr ambient light shafts`, `vr haze lava`, `vr haze box` | their vertices | small | vr_amb_shafts.cpp, vr_haze.cpp |
| `vr storage`, `vr static triangles`, `vr particle waste` | `gfx::StorageBuffer`s and `gfx::StaticTriangles`, whoever owns them: many of a name | | vr_gfx_gl.cpp |
| `taa model positions`, `taa stats`, `taa zero ubo` | TAA: the last frame's vertices, counters, an empty block | 32 MB, small | vr_temporal.cpp |
| `gate picture read` † | a gate's picture on its way to the disk | 33 MB | vr_gatepicture.cpp |

## Labels that GL lacked

Given in the reference tree, marked `(vr_dump)` there; the port gives the same: the lightmap that grew in play (`lightmap`, `luxmap`, gl_texmgr.c), `vr shading rates (two layers)`, `loading backdrop`, `loading picture`, `weather studio map`, `world array <n> map <k>`,
`taa stats`. Still without one, `(none)` in the list: the views of the single-pass arrays' layers (not in the port), and Dear ImGui's own font (512 x 128, RGBA8) and two buffers, made by its GL backend, which the port's replaces.

## The self-test's page

`vr_gfx_selftest` (both trees, `Quake/vr/vr_gfx_selftest.cpp`; the list of its 64 cells is at its head) draws everything `gfx::` can draw through `gfx::` alone. To compare the port with the reference:

```
map e1m1;wait60;vr_gfx_selftest;vr_dump image vr_gfx_selftest 0 <file>
python Misc/quakevr/vulkan/golden.py page <a.bin> <b.bin> [<picture.png>]      # the cells that differ; exit 1 when one does
```

Nothing on it depends on the time, the map or the player. Not on it: retro particle textures, the view model's field of view, half-size and reverse particles (golden scenes `particles`, `explosion`, `world_qrp` show them).
