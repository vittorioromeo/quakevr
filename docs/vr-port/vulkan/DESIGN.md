# Quake VR on Vulkan: the design

How this was built, with dates and measurements, is in [../archive/vulkan/DESIGN_LOG.md](../archive/vulkan/DESIGN_LOG.md).
A section or phase that is named here and is not on this page is there.

What is decided for the author is in [DECISIONS.md](DECISIONS.md); what the drivers can do in [CAPS.md](CAPS.md), what they cost in [PROBES.md](PROBES.md), on the Quest Pro in [PROBES_QUESTPRO.md](PROBES_QUESTPRO.md); where OpenGL sat in the MAP files of [../archive/vulkan/](../archive/vulkan/). This
document is what every piece is built from. Marks: **[m]** measured, **[r]** read in the source or in a device's own list, **[b]** believed, not tried.

## 1. The decisions

| # | Decision | Why |
|---|---|---|
| 1 | **The unit is a whole draw.** `qvk_draw(c, &desc)` names program, state, buffers, uniforms, textures. There is no bound state, no current program, no "leave it as it was" | Half of today's traps are state left behind (section 9). A file is ported once, into its last form: no GL look-alike layer to build and tear out |
| 2 | **One file opens the scene's passes**: `r_passes.c`. An effect gives it functions for *gather* (CPU, uploads, dispatches), *between* (copies and passes of its own) and *draw* (into the open pass) | On the Quest a pass broken once costs x1.39, 1.0 ms of a 2.6 ms scene [m]; today 42 files bind framebuffers |
| 3 | **Four streams a frame** (before, views, eyes, window), recorded in any order, run in that one. A dispatch or upload that is asked for while the scene's pass is open lands before it | Most mid-pass dispatches and uploads need no thought from whoever calls them |
| 4 | **Barriers come from home states**: outside a pass an image is always readable by shaders. No caller writes a barrier or lists what it reads | 279 framebuffer binds rely on GL's implicit order; a list by hand would be wrong somewhere |
| 5 | **Render pass objects everywhere**, chains of steps where a later step reads the tile | The Quest 3 has no local read for dynamic rendering, the Quest Pro no dynamic rendering at all [r]; one path is tested on all |
| 6 | **The Quest's eyes are one foveated pass**, straight into the runtime's image of two layers, tone curve in the scene's shaders, depth in the tile only | GL's fastest shape, now for both eyes at once. Steps in the tile are cheap (x1.05 to x1.14 [m]); a broken pass costs x1.39, a loaded depth x1.31 [m] |
| 7 | **Both eyes in one pass of two views on the Quest, two passes on the PC**; `vr_stereo_single` picks on both, with the same shaders | Quest: an eye a pass costs x1.02 to x1.41 up to 150,000 triangles an eye, and is faster only far above that, with the density map and a single step (at 345,600 x0.95, with cheap shaders x0.77; with three steps still x1.06) [m, a made-up scene: PROBES.md, 4.1]; in the runtime's own images with its map x1.03 to x1.47 at 38,400 (7.4). The replayed hub, gib fight and ad_magna decide before G2 (section 12, Q4); both forms work everywhere, always. PC: under 20 us either way, and TAA and DLSS work an eye at a time |
| 8 | **Three descriptor sets**: 0 the view, 1 one table of all textures, 2 the draw's own, **pushed on the PC, a set of ours on every Quest and with `-vkmobile`**; push constants up to 128 bytes | Fits every device, the Quest Pro's 4 sets and 128 bytes too. Three buffers of the layout of 27 cost a draw 0.04 us pushed and 0.13 as a set on the PC, 1.25 and 0.70 on the Quest 3, 4.2 and 0.36 (layout of 3) on the Quest Pro [m] |
| 9 | **Shaders are GLSL files, compiled at build time** into one pack a platform. Settings are specialisation constants; what changes the interface is a variant | No compiler, no GLSL and no driver parser on the player's machine |
| 10 | **Pipelines are made at start from a recorded list**, on the job threads, with a cache file. A draw waits only for its own pipeline. The worker queue prioritises it if still pending. Missing entries are logged for the warm list | A hitch must be a bug that a test finds |
| 11 | **GL's rows everywhere.** Row 0 is the picture's bottom, as now; only a pass into an image that a runtime or the window shows is flipped, by the core | No uv, scissor, matrix, dither or readback changes sign |
| 12 | Depth stays reversed, 0..1: D32F_S8 on the PC, D24_S8 on the Quest (D32F cost 0.4-1.2 ms under GL; under Vulkan x1.01, x1.10 where a pass is broken, and smaller tiles [m]) | Already Vulkan's range |
| 13 | Own allocator, 3 frames in flight, one timeline semaphore; destroying is always deferred | No dependency to download; the shape of today's ring and garbage lists |
| 14 | The main thread records everything. Jobs make pipelines and mip levels. One lock round every use of a queue | Recording is cheap: a draw with push constants and three descriptors of its own is about 0.11 us on the PC, 0.87 on the Quest 3, 0.5 on the Quest Pro, a draw that finds its set ready 0.27 and 0.22 [m] |
| 15 | **While the port runs**, GL calls of unported files go to a null GL that draws nothing. The GL picture to compare with comes from `next` in its own worktree, drawing only what is ported | Every piece is checked by its own picture on the day it is done; no exe holds both renderers |
| 16 | **The port changes no picture.** A bug of today that Vulkan would show or hide is fixed on `next` first, or copied and noted in section 12 | Else no comparison means anything |

Files of the renderer after the port: `vulkan_core.h` only in `Quake/vk/`, the OpenXR backend, NGX, Reflex and Tracy. Everything else includes `vk/qvk.h`.

## 2. Layers, files, interface

| Layer | Files | Knows |
|---|---|---|
| Game and effects | `r_*.c`, `gl_*.c` (renamed at the end), `vr/*.cpp` | `qvk.h`, `r_passes.h`, `gfx::`, `Draw_*`, `TexMgr_*` |
| Frame | `r_passes.c` (order, passes), `gl_rmain.c` (views, frame data), `vr/vr_stereo.cpp` (eyes) | the same |
| Core | `Quake/vk/`: `vk_device.c` `vk_memory.c` `vk_image.c` `vk_buffer.c` `vk_frame.c` `vk_pass.c` `vk_pipeline.c` `vk_descriptor.c` `vk_draw.c` `vk_copy.c` `vk_query.c` `vk_pack.c` `vk_window.c` `vk_check.c` `vk_record.c` `vk_dump.c` `vk_pacer.c` `vk_thread.c` | Vulkan |
| Vendors, runtimes | `vk_reflex.c` `vk_ngx.cpp`, `vr/vr_backend_openxr*.cpp` | `vk_native.h` |
| Shaders | `Quake/shaders/<module>/*.{vert,frag,comp,glsl}`, `prelude.glsl`, `programs.txt` | the prelude |

The headers below are the contract. They compile as C11 and as C++20, and the prelude's forms pass glslang and spirv-val [m]. Only the keeper (piece M1) changes them; who misses
something asks for it and goes on with the nearest thing there is. They are the design's form: where they differ from `Quake/vk/qvk.h`, `Quake/r_passes.h`, `Quake/vr/vr_gfx.hpp`, `Quake/vr/vr_api_render.h` and
`Quake/shaders/prelude.glsl`, those files are right.

```c
// Quake/vk/qvk.h -- the renderer's whole interface. C11, used as it is from C++20. Names no Vulkan type (raw handles: vk_native.h).
// A pass names its targets, a draw carries everything it needs. Nothing stays from one draw to the next but the pass's viewports, its view and its default stencil.
// Main thread only. Every error prints pass, program and object names and stops a developer build.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
// ---- 1 handles. 20 bits of index, 12 of generation; 0 is none. A stale one is an error with its name, never another's object.
typedef struct { uint32_t id; } qvk_image;
typedef struct { uint32_t id; } qvk_buffer;
typedef struct { uint32_t id; } qvk_query;
typedef uint32_t qvk_tex;                                      // what a shader samples: place in the texture table | sampler << 20. Goes into a block or a view
typedef struct { qvk_buffer buf; uint32_t ofs, size; } qvk_range;
typedef struct { int x, y, w, h; } qvk_rect;                   // GL's rows: y counts up from the image's first row
typedef struct qvk_cmd qvk_cmd;                                // an open pass, or a stream outside passes
// ---- 2 images
typedef enum { QVK_FMT_NONE, QVK_RGBA8, QVK_RGBA8_SRGB, QVK_BGRA8, QVK_RGB10A2, QVK_RGBA16F, QVK_RGBA32F, QVK_RG11B10F, QVK_R8, QVK_RG8, QVK_R8UI, QVK_R32UI, QVK_R16F,
    QVK_R32F, QVK_RG16F, QVK_RG32UI, QVK_RGBA16I, QVK_RGBA32UI, QVK_D16, QVK_D32F, QVK_D32F_S8, QVK_D24_S8, QVK_FMT_COUNT } qvk_format;
typedef enum { QVK_2D, QVK_2D_ARRAY, QVK_CUBE, QVK_3D } qvk_kind;
enum { QVK_DRAWN = 1, QVK_STORED = 2 /* imageStore */, QVK_TILE = 4 /* lives in the tile only, no memory on a tiler */, QVK_COPIED = 8 /* source or target of copies */,
    QVK_IN_VERTEX = 16 /* vertex shaders sample it too: only then do its barriers hold them back */, QVK_TILE_READ = 32 /* a later step reads it in the tile (tile_reads) */, QVK_RATE = 64 /* a pass's `rate`: R8UI on the PC, RG8 on the Quest */,
    QVK_IN_TURNS = 128 /* its owner has three, a frame each in turns: a dispatch that writes it waits for no pixels of the frames before (a tiler would stand still) */ };
typedef uint16_t qvk_sampler;                                  // a sum of these; clamped to the edge without REPEAT or BORDER0. One sampler of each sum in use (64 places)
enum { QVK_NEAREST = 0, QVK_LINEAR = 1, QVK_MIP_NEAREST = 2, QVK_MIP_LINEAR = 4 /* neither: level 0 alone */, QVK_REPEAT = 8, QVK_BORDER0 = 16, QVK_SHADOW = 32 /* compares, GREATER_OR_EQUAL */,
    QVK_ANISO8 = 64, QVK_ANISO16 = 128, QVK_BY_MODE = 256 /* gl_texturemode's filters; without QVK_MIP_*: its magnification alone */, QVK_TUNED = 512 /* the settings' anisotropy, LOD bias */,
    QVK_CANVAS_BIAS = 1024, QVK_MAG_NEAREST = 2048 /* pixel art with filtered mipmaps when seen from afar */ };
typedef struct {
    const char *name;                                          // the label, in memory reports and errors
    qvk_format format; qvk_kind kind; int width, height, depth, layers, levels, samples; uint32_t use; // 0 in a count: 1; levels -1: all of them
} qvk_image_desc;
typedef enum { QVK_ASPECT_ALL, QVK_ASPECT_DEPTH, QVK_ASPECT_STENCIL } qvk_aspect;
typedef struct { int level, levels, layer, layers; qvk_format as; qvk_aspect aspect; } qvk_view_of;             // 0 in a count: all of them; as NONE: its own
qvk_image             qvk_image_create (const qvk_image_desc *d);
bool                  qvk_image_ensure (qvk_image *i, const qvk_image_desc *d);  // made again only when d differs; true when it was (its content is then undefined)
void                  qvk_image_destroy (qvk_image *i);                          // freed when the frames that use it are done; *i becomes 0
const qvk_image_desc *qvk_image_info (qvk_image i);                              // instead of glGetTexLevelParameteriv; never NULL (none: a 1x1 desc). Good till the next create, which may be given it
void                  qvk_image_write (qvk_image i, int level, int layer, qvk_rect r, const void *rows, int rowbytes); // 3D: layer is z. Before all of this frame's passes
void                  qvk_image_clear (qvk_image i, const float rgba[4]);        // the whole of it, before all of this frame's passes. Neither goes into a runtime's image
qvk_tex               qvk_sample (qvk_image i, qvk_sampler s);                   // of image 0: the 2D dummy
qvk_tex               qvk_sample_part (qvk_image i, qvk_sampler s, const qvk_view_of *v); // a level, a layer, a cube's face, the stencil; kept by the core
qvk_tex               qvk_black (qvk_kind k);                                    // (0,0,0,1), what GL gives for an empty unit: for indices in records of your own. In a block or a view
                                                                                 // 0 is enough: the core puts in the dummy of the field's kind and number type (float, int, uint)
void                  qvk_sampler_settings (int filtermode, float anisotropy, float worldbias, float canvasbias); // what BY_MODE, TUNED, CANVAS_BIAS mean, from the next frame on
// ---- 3 buffers
qvk_buffer qvk_buffer_create (const char *name, uint32_t size, const void *data);          // vertices, indices, storage, commands: one kind for all
void       qvk_buffer_write (qvk_buffer b, uint32_t ofs, const void *data, uint32_t size); // copied before this frame's passes
void       qvk_buffer_grow (qvk_buffer *b, uint32_t size);                                 // a new one with the old content; the old one freed later
void       qvk_buffer_destroy (qvk_buffer *b);
qvk_range  qvk_all (qvk_buffer b);
qvk_range  qvk_upload (const void *data, uint32_t size);                                   // this frame's memory, gone at the next qvk_frame_end. data NULL: fill it by qvk_ptr
void      *qvk_ptr (qvk_range r);                                                          // write only, till the frame's submit
qvk_range  qvk_gpu_space (uint32_t size);                                                  // this frame's memory that a dispatch fills
// ---- 4 the frame. One is always open, from qvk_init to qvk_shutdown: creating, writing, uploading, clearing, dispatching and opening passes work at any time, in a load too.
//      Streams are recorded in any order and run in this one; each may have one open pass. A pass or dispatch asked of BEFORE while VIEWS has its pass open runs before it.
typedef enum { QVK_BEFORE /* cull, clusters, bakes, shadow atlases, cubes, mips */, QVK_VIEWS /* scenes */, QVK_EYES /* all that draws into the headset's images */,
    QVK_WINDOW /* mirror, canvases for the next frame, the window */, QVK_STREAMS } qvk_stream;
qvk_cmd *qvk_stream_cmd (qvk_stream s);                        // for dispatches, copies, mips: s has no open pass
void     qvk_submit (qvk_stream upto);                         // all that was recorded up to that stream; the later ones must be empty. Then a new round of streams (a seat, an XR release)
bool     qvk_frame_end (void);                                 // submits the rest and opens the next frame (waits for the one three before). Outside passes. false: device lost
uint64_t qvk_frame_number (void);                              // of the frame being recorded: what gl_frameres_serial was
void     qvk_wait_idle (void);                                 // shutting down and tests only
// ---- 5 passes
typedef enum { QVK_LOAD, QVK_CLEAR, QVK_DISCARD /* every pixel will be written */ } qvk_load;
typedef enum { QVK_STORE, QVK_DROP } qvk_store;
typedef struct { qvk_image image; int level, layer; qvk_load load; qvk_store store; float clear[4]; qvk_image resolve; int resolvelayer; } qvk_target; // depth: clear[0]; resolves are sample 0
typedef struct {
    const char *name;                                          // label, timer (gpu_phase_ms), errors
    qvk_target  color[4], depth;
    bool        depth_readonly;                                // tested, not written, may be sampled meanwhile. The stencil is still written
    bool        stencil_drop;                                  // the stencil isn't kept though the depth is
    uint8_t     tile_reads;                                    // bits 0-3: that colour, bit 7: the depth, as the steps before left it, read in the tile. What this step draws itself
                                                               // is not in it: a colour it also draws into is read by its first draw alone, a depth it reads is depth_readonly
    uint8_t     views;                                         // 0 or 1: one; 2: both eyes at once, layers 0 and 1 of every target
    bool        flipped;                                       // drawn into an image whose first row is the top: a runtime's or the window's
    qvk_rect    area;                                          // all 0: the whole target. The first viewport and scissor
    qvk_image   rate;                                          // foveation: density map on the Quest, shading rate on the PC
                                                               // (made with QVK_RATE). The CPU reads a density map as the pass begins: what was written to it must
                                                               // have been done by the GPU then, so it is filled some frames before
    float       sample_shading;                                // vid_fsaamode: 0 one shading a pixel, else the least share of the samples (0.25, 0.5, 1)
} qvk_pass;
qvk_cmd *qvk_pass_begin (qvk_stream s, const qvk_pass *chain, int count); // count > 1: one render pass whose steps are joined in the tile
                                                                         // NULL: refused, and said. Sections 6 to 8 do nothing with a NULL (but qvk_dispatch, which has
                                                                         // no business in a pass): what is drawn into it goes nowhere
void     qvk_pass_next (qvk_cmd *c);
void     qvk_pass_end (qvk_cmd *c);
void     qvk_passes_abort (void);                                        // an error jumped out of them (R_AbortPasses): every open pass ended at whatever step it stands, with the queries and labels left open. No error
void     qvk_viewports (qvk_cmd *c, const qvk_rect *r, int count);        // one; up to 16 (gl_ViewportIndex) where qvk_caps.viewport_index; till the pass ends or the next call
void     qvk_clear_rect (qvk_cmd *c, int target /* 0-3, 4: depth and stencil */, qvk_rect r, const float value[4]); // whole channels, whole bits
void     qvk_stencil_default (qvk_cmd *c, uint8_t stencil);               // what QVK_ST_OFF means for the draws that follow (r_passes.c: QVK_ST_MARK_REACTIVE); till the pass ends or the next call
// ---- 6 the view: what every draw of a view may read (descriptor set 0). Call again when a block changes: only offsets are bound then
enum { QVK_VB_FRAME, QVK_VB_CULL, QVK_VB_OWN /* AO, grass, moss, carved text */, QVK_VB_RETRO, QVK_VB_BOUGHS, QVK_VB_EYES, QVK_VB_WET, QVK_VB_TEMPORAL, QVK_VIEW_BLOCKS };
enum { QVK_VS_LIGHTS, QVK_VS_SHADOWFACES, QVK_VS_DECALS, QVK_VS_DECALGRID, QVK_VS_DECALREACH, QVK_VS_PERMDECALS, QVK_VS_HOLES, QVK_VIEW_STORAGES };
enum { QVK_VI_SHADOWS, QVK_VI_SHADOWS_STATIC, QVK_VI_CLUSTERS, QVK_VI_LIGHTMAP, QVK_VI_LIGHTDIRS, QVK_VI_DLIGHTMAP, QVK_VI_OPAQUE_SCENE, QVK_VI_DISTANCES, QVK_VI_LIQUID_VOLUME,
    QVK_VI_SUN_VOLUME, QVK_VI_SUN_DUST, QVK_VI_DETAIL, QVK_VI_DECAL_ATLAS, QVK_VI_PERMDECAL_ATLAS, QVK_VI_WOUNDS, QVK_VI_WOUNDS_FINE, QVK_VI_WOUNDS_BLOOD, QVK_VI_ENV_CUBE,
    QVK_VI_LIQUID_CUBE, QVK_VI_PORTALS, QVK_VI_GATE_PICTURE, QVK_VI_RAIN_MAP, QVK_VI_BOUGH_MAP, QVK_VIEW_IMAGES };
typedef struct { qvk_range block[QVK_VIEW_BLOCKS], storage[QVK_VIEW_STORAGES]; qvk_tex image[QVK_VIEW_IMAGES]; } qvk_view; // 0: empty block, empty buffer, black
void qvk_set_view (qvk_cmd *c, const qvk_view *v);             // once a pass step at least, before its draws
// ---- 7 a draw's state: a constant beside the draw. Two states where today a flag is switched
typedef enum { QVK_BLEND_NONE, QVK_BLEND_ALPHA, QVK_BLEND_CANVAS, QVK_BLEND_PREMUL, QVK_BLEND_ADD, QVK_BLEND_ALPHA_ADD, QVK_BLEND_MUL, QVK_BLEND_MOD, QVK_BLEND_MOD2X, QVK_BLEND_UNDER,
    QVK_BLEND_REVSUB, QVK_BLEND_MIN, QVK_BLEND_MAX, QVK_BLEND_OIT /* target 0 adds, target 1 (ZERO, 1 - SRC_COLOR) */ } qvk_blend;     // of colour 0; others don't blend (OIT: 0 and 1)
typedef enum { QVK_CULL_BACK, QVK_CULL_FRONT, QVK_CULL_NONE } qvk_cull;
typedef enum { QVK_Z_OFF /* no test, no write */, QVK_Z_TEST, QVK_Z_WRITE /* test and write */, QVK_Z_ALWAYS_WRITE, QVK_Z_BEHIND /* only where something is nearer */,
    QVK_Z_NEARER /* strictly */, QVK_Z_EQUAL } qvk_ztest;      // reversed: nearer is greater, TEST and WRITE are GREATER_OR_EQUAL
typedef enum { QVK_ST_OFF, QVK_ST_MARK_SKY /* bit 1 */, QVK_ST_ON_SKY, QVK_ST_MARK_OIT /* bit 2 */, QVK_ST_ON_OIT, QVK_ST_MARK_REACTIVE /* bit 4 */, QVK_ST_ONCE /* 0x80 */,
    QVK_ST_ONCE_CLEAR, QVK_ST_UNDER_SKIP /* 0x7c: not where it equals stencilref */, QVK_ST_UNDER_MARK, QVK_ST_UNDER_CLEAR, QVK_ST_WASH /* equal 0, increment */ } qvk_stencil;
typedef enum { QVK_TRIANGLES, QVK_TRIANGLE_STRIP, QVK_LINES } qvk_topology;
typedef enum {
#pragma push_macro("V") // (game_rt.h's)
#undef V
#define V(name, stride0, stride1, attributes) QVK_V_##name,
#include "qvk_vertex.inc"
#undef V
#pragma pop_macro("V")
    QVK_V_COUNT } qvk_vertex;
enum { QVK_WIRE = 1, QVK_DEPTH_CLAMP = 2, QVK_COVERAGE = 4 /* alpha to coverage, alpha to one */, QVK_NOT_PER_SAMPLE = 8 /* a shading a pixel whatever the pass says: particles */,
    QVK_MOTION = 16 /* writes the motion target too */, QVK_NO_COLOR = 32, QVK_ONLY_R = 64, QVK_ONLY_G = 128, QVK_ONLY_B = 256, QVK_ONLY_A = 512, QVK_ONLY_RGB = 64 | 128 | 256,
    QVK_FULL_RATE = 1024 /* a shading a pixel in a foveated pass too; nothing with a density map */ };
typedef struct {
    uint16_t program;                                          // qvk_program_id, generated (qvk_programs.h)
    uint8_t  vertex, blend, cull, z, stencil, topology;
    uint16_t flags;
    uint8_t  planes;                                           // the clip planes that apply: bit 0 a light's exit, 1 a teleporter's half, 2 the relief's split
    int8_t   offset;                                           // the engine's OFFSET_*: -1 decal, -2 fog, -3 showtris, 1 brush model
} qvk_state;
// ---- 8 draws and dispatches
typedef struct { uint8_t slot; qvk_range r; } qvk_bind;        // a storage buffer of the draw's own (set 2), at the number the shader gives
typedef struct { uint8_t slot; qvk_image image; int level; } qvk_bind_image; // a storage image
typedef enum { QVK_RANGE_FULL, QVK_RANGE_VIEWMODEL /* 0.7..1 */, QVK_RANGE_NEAR /* 1..1 */ } qvk_zrange;
typedef struct {
    const qvk_state *state;
    const void      *block; uint32_t blocksize;                // the program's whole block (qvk_block_<program>): loose uniforms and textures
    const qvk_bind  *storage; uint32_t numstorage;             // every storage buffer of the program, an empty one as {slot, {0}}: one that isn't named is an error of the checker
    qvk_range        vertices[2], indices;                     // indices.size 0: not indexed
    uint8_t          indexbytes;                               // 2 or 4
    uint8_t          stencilref;                               // QVK_ST_UNDER_*
    qvk_zrange       zrange;
    qvk_rect         scissor;                                  // w 0: the pass's area
    float            offset, slope;                            // a polygon offset of the draw's own, added to the state's
    uint32_t         count, first, instances, firstinstance;   // instances 0: 1
    int32_t          base;                                     // added to every index
    qvk_range        indirect; uint32_t numindirect;           // a multi-draw: count, first, instances and base come from there
} qvk_draw_desc;
void qvk_draw (qvk_cmd *c, const qvk_draw_desc *d);
typedef struct {
    uint16_t program; const void *block; uint32_t blocksize;
    const qvk_bind *storage; uint32_t numstorage; const qvk_bind_image *images; uint32_t numimages; // read or written: from the shader's readonly, writeonly
                                                               // (every storage buffer is named here too)
    uint32_t x, y, z; qvk_range indirect; bool apart;          // apart: touches nothing that the dispatch before wrote (no barrier between them)
                                                               // x, y, z: groups; a 0 among them: nothing happens, as in GL
} qvk_dispatch_desc;
void qvk_dispatch (qvk_cmd *c, const qvk_dispatch_desc *d);    // outside passes
// ---- 9 copies, outside passes
void qvk_copy (qvk_cmd *c, qvk_image to, int tolevel, int tolayer, int x, int y, qvk_image from, int fromlevel, int fromlayer, qvk_rect part); // same format. From several samples: a resolve
void qvk_scale (qvk_cmd *c, qvk_image to, int tolevel, int tolayer, qvk_rect tr, qvk_image from, int fromlevel, int fromlayer, qvk_rect fr, bool linear); // formats may differ. Linear
                                                                                                                   // reads up to a texel past fr. No copy, scale or mips on a runtime's image
void qvk_mips (qvk_cmd *c, qvk_image i, int layer /* -1: all */);
// ---- 10 reading back, queries
bool     qvk_read (qvk_image i, int level, int layer, qvk_rect r, qvk_format as, void *out); // submits, waits, may interrupt an open pass. GL's rows, of a runtime's image too (made QVK_COPIED). Tests and tools
bool     qvk_read_buffer (qvk_range r, void *out);                                           // the same
uint32_t qvk_read_later (qvk_cmd *c, qvk_image i, int level, int layer, qvk_rect r, qvk_format as); // a ticket, for play
const void *qvk_read_map (uint32_t ticket);                                                  // NULL: not yet. The rows themselves, not a copy; a job may read them until
void     qvk_read_free (uint32_t ticket);                                                    // which must come once for every ticket
typedef enum { QVK_Q_TIME /* ns */, QVK_Q_ANY, QVK_Q_SAMPLES, QVK_Q_STATS /* vertices, clipped primitives, fragments */ } qvk_query_kind;
qvk_query qvk_query_begin (qvk_cmd *c, qvk_query_kind k, const char *name);                  // begun and ended in one pass, or both outside
void      qvk_query_end (qvk_cmd *c, qvk_query q);
bool      qvk_query_done (qvk_query q, uint64_t out[4]);                                     // never waits
uint64_t  qvk_pass_times (void (*line) (void *ctx, const char *name, qvk_stream s, uint64_t from, uint64_t to), void *ctx); // every pass's two timestamps, in ns, of the newest frame that is done; its number
void      qvk_label_begin (qvk_cmd *c, const char *name);
void      qvk_label_end (qvk_cmd *c);
// ---- 11 device, window, settings
typedef struct { void *window /* SDL_Window *, NULL: tests */; bool vr, validate, mobile /* -vkmobile: this PC as the weakest Quest: a Vulkan 1.1 device, its limits, its path */; } qvk_init_desc;
bool qvk_init (const qvk_init_desc *d);                                                      // false: said why, in a message box
void qvk_shutdown (void);
typedef struct { bool tiler /* -vkmobile too */, subsampled, dynamic_blend, viewport_index /* no Quest, nor -vkmobile */, foveation, multiview, hdr, second_queue; int max_samples, max_image; uint64_t memory; char name[64], driver[64]; } qvk_caps;
const qvk_caps *qvk_device (void);
typedef struct { int width, height, vsync; bool hdr; } qvk_window_mode;
void      qvk_window_set (const qvk_window_mode *m);
qvk_image qvk_window_image (void);                                                           // ours, GL's rows; kept: screenshots and the loading panel read it
void      qvk_present (void);                                                                // the last draw into the swapchain, flipped; never waits in VR
void      qvk_constants (uint32_t settings);                                                 // the "lite" word: specialisation constant 1 of every program
void      qvk_pipelines_warm (const char *list, const char *group);                          // on the job threads
int       qvk_pipelines_left (void);
void      qvk_memory_report (void (*line) (void *ctx, const char *name, uint64_t bytes, uint32_t frame), void *ctx);
#ifdef __cplusplus
}
#endif
```

```c
// attributes: location:type@offset. f1-f4 floats, n4 / s4 four bytes 0..1 / -1..1, b4 four bytes and h4 four ushorts as uint, u1 one uint;
// z: (0,0,0,1) for all vertices (a disabled array); "|": the second buffer; "*": it goes on once an instance.
V(NONE,         0,  0, "")                                                    // the full-screen triangle, particles, rain, tubes
V(WORLD,        68, 0, "0:f3@0 1:f4@12 2:f1@28 3:b4@32 4:z 5:z 6:z")          // glvert_t, GLS_ATTRIBS(4)
V(WORLD_WIND,   68, 0, "0:f3@0 1:f4@12 2:f1@28 3:b4@32 4:f1@36 5:f3@40 6:z")  // (6)
V(WORLD_DECALS, 68, 0, "0:f3@0 1:f4@12 2:f1@28 3:b4@32 4:f1@36 5:f3@40 6:f4@52") // (7)
V(ENVMAP,       68, 8, "0:f3@0 1:f4@12 2:f1@28 3:b4@32 | 4:n4@0 5:n4@4")
V(LIQUID,       40, 0, "0:f3@0 1:f4@12 2:f1@28 3:b4@32 4:f1@36")              // MeshVert
V(SHADOW,       68, 0, "0:f3@0")
V(SHADOW_FACES, 68, 4, "1:f3@0 | 0:u1@0 *")
V(IQM,          32, 0, "0:f3@0 1:s4@12 2:f2@16 3:n4@24 4:b4@28")              // iqmvert_t
V(MDL,          8,  0, "0:f2@0")                                              // positions from storage
V(GUI,          20, 0, "0:f2@0 1:f2@8 2:n4@16")
V(POS_UV,       20, 0, "0:f3@0 1:f2@12")                                      // sky box, sprites
V(POS_COLOR,    16, 0, "0:f3@0 1:n4@12")                                      // debug lines
V(POINTS,       0, 16, "| 0:f3@0 1:n4@12 *")                                  // Quake's particles
V(GFX,          40, 0, "0:f3@0 1:f2@12 2:f4@20 3:f1@36")                      // gfx::Vertex
V(WEB,          28, 0, "0:f3@0 1:f2@12 2:n4@20 3:f1@24")
V(CARVED,       56, 0, "0:f3@0 1:f2@12 2:f3@20 3:f3@32 4:f3@44")
V(VEC4,         16, 0, "0:f4@0")                                              // haze
V(VEC4_2,       32, 0, "0:f4@0 1:f4@16")                                      // decal bakes
V(VEC4_3,       48, 0, "0:f4@0 1:f4@16 2:f4@32")                              // bullet trails
V(VEC4_4,       64, 0, "0:f4@0 1:f4@16 2:f4@32 3:f4@48")                      // shafts
V(BLADES,       0, 72, "| 0:f4@0 1:f4@16 2:f4@32 3:f4@48 4:h4@64 *")          // grass, moss: uvec4 in the shader
```

```c
// Quake/vk/vk_native.h -- raw handles. Included by vr_backend_openxr*.cpp, vk_ngx.cpp, vk_reflex.c, vr_tracy.cpp and vk/*.c alone.
#pragma once
#include "qvk.h"
#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES                                       // every function is one of vk_functions.inc's pointers
#endif
#include "vulkan/vulkan_core.h"                                // vr/external/vulkan: one set of headers for all platforms
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { VkInstance instance; VkPhysicalDevice gpu; VkDevice device; VkQueue queue, queue2; uint32_t family; PFN_vkGetInstanceProcAddr getproc; } qvk_native;
const qvk_native *qvk_native_device (void);
typedef struct {                                               // set before qvk_init by whoever must have a say in the device (OpenXR, NGX, Reflex): several, all heard
    VkResult (*make_instance) (void *ctx, const VkInstanceCreateInfo *ci, VkInstance *out);          // NULL: ours
    VkPhysicalDevice (*pick) (void *ctx, VkInstance instance);                                       // NULL: discrete first
    VkResult (*make_device) (void *ctx, VkPhysicalDevice gpu, const VkDeviceCreateInfo *ci, VkDevice *out); // NULL: ours
    int (*extensions) (void *ctx, bool device, const char **names, int max);                         // wanted, not required
    void *ctx;
} qvk_device_hooks;
void            qvk_device_hooks_add (const qvk_device_hooks *h);
qvk_image       qvk_image_wrap (VkImage image, const qvk_image_desc *d, VkFormat create, VkImageLayout outside); // a runtime's image: handed over and given back in `outside`.
                                                               // d->use as its swapchain was made: without QVK_TILE_READ a chain that reads it is refused. Drawn into by flipped passes alone
void            qvk_image_unwrap (qvk_image *i);               // its views die when the frames that use it are done; the runtime's swapchain after that
VkImageView     qvk_native_view (qvk_image i, const qvk_view_of *v);
VkCommandBuffer qvk_native_begin (qvk_cmd *c, const qvk_image *reads, int numreads, const qvk_image *writes, int numwrites); // reads sampled, writes GENERAL; outside passes
void            qvk_native_end (qvk_cmd *c);                   // whatever it bound is forgotten
void            qvk_queue_lock (void);                         // round every call of a runtime or a vendor that may use the queue, and round our submits
void            qvk_queue_unlock (void);
#ifdef __cplusplus
}
#endif
```

```c
// Quake/vk/vk_local.h -- what the core's own files share. Nobody outside Quake/vk includes it.
#pragma once
#include "vk_native.h"
#define VK_FRAMES 3
#define VK_FN(name) extern PFN_##name name;                    // vk_functions.inc: the ~160 functions that we use, loaded for the device (1.1: section 8)
#include "vk_functions.inc"
#undef VK_FN
typedef enum { VKM_GPU, VKM_UPLOAD /* mapped, device local where there is such */, VKM_READBACK /* cached */, VKM_TILE /* lazily allocated */ } vk_memkind;
typedef struct { VkDeviceMemory memory; VkDeviceSize ofs, size; void *mapped; uint32_t block; } vk_memory;
typedef struct {
    qvk_image_desc desc; char name[48]; uint32_t generation; bool ours, lost /* its content was dropped: sampling it is an error */;
    VkImage image; VkFormat format; vk_memory mem; qvk_tex whole; // its place in the table, sampler 0
    VkImageLayout home;                                        // outside passes: READ_ONLY_OPTIMAL; GENERAL with QVK_STORED; a wrapped one's `outside`
    VkPipelineStageFlags2 readers;                             // who waits for its writers: fragment and compute, vertex too with QVK_IN_VERTEX
    uint64_t usedframe, madeframe;
} vk_image_slot;
typedef struct { char name[48]; uint32_t generation, size; VkBuffer buffer; vk_memory mem; uint64_t usedframe; } vk_buffer_slot;
struct qvk_cmd {
    VkCommandBuffer cb; qvk_stream stream; qvk_pass chain[4]; int step, steps; bool open;
    VkRenderPass renderpass; uint32_t signature;               // the part of a pipeline's key that the pass gives
    VkPipelineStageFlags2 wrotestages; VkAccessFlags2 wrote;   // not yet waited for: by dispatches, copies, and by draws whose shaders store (taken up at the pass's end)
    const qvk_view *view; uint32_t viewsets[QVK_VIEW_BLOCKS];  // offsets last bound
    struct { VkPipeline pipeline; uint32_t dynamic[8]; uint64_t set2; float push[32]; } sent; // what the command buffer already has
};
extern qvk_native vk;                                          // vk_device.c, with vk_caps, the limits and `bool vk_validating`
extern qvk_caps vk_caps;
extern VkPhysicalDeviceLimits vk_limits;
bool             vk_alloc (const VkMemoryRequirements *need, vk_memkind kind, bool linear, const char *name, vk_memory *out); // vk_memory.c
void             vk_free (vk_memory *m);                       // at once: deferred ones go through vk_defer
vk_image_slot   *vk_image (qvk_image i);                       // vk_image.c; NULL and an error for a stale handle
VkImageView      vk_image_view (qvk_image i, const qvk_view_of *v, bool attachment);
extern VkDescriptorSetLayout vk_table_layout; extern VkDescriptorSet vk_table;                                               // set 1
VkBuffer         vk_buffer (qvk_range r, VkDeviceSize *ofs);   // vk_buffer.c; an empty range: the empty buffer
VkCommandBuffer  vk_uploads (void);                            // vk_frame.c: the hidden stream before BEFORE
qvk_range        vk_staging (uint32_t size);
void             vk_defer (void (*fn) (uint64_t a, uint64_t b), uint64_t a, uint64_t b); // when this frame's value is reached
void             vk_image_to (qvk_cmd *c, qvk_image i, VkImageLayout layout, VkPipelineStageFlags2 stage, VkAccessFlags2 access); // for copies
void             vk_image_home (qvk_cmd *c, qvk_image i, VkPipelineStageFlags2 stage, VkAccessFlags2 wrote);
void             vk_settle (qvk_cmd *c);                       // one memory barrier for `wrote`: before a pass, a dispatch, a copy, at a stream's end
uint64_t         vk_done (void);                               // the timeline's value now
typedef struct { const char *name; const uint32_t *code[2]; uint32_t size[2]; uint8_t stages; uint16_t blocksize, storage, written, images, fields; uint32_t firstfield; } vk_program;
const vk_program *vk_programs (int *count);                    // vk_pack.c. fields: the block's textures (offset, kind, number type, stage), for the dummies and the checker
VkPipeline       vk_pipeline (const qvk_cmd *c, const qvk_state *s);    // vk_pipeline.c; 0: not there yet, the draw is left out and logged
VkPipeline       vk_compute (uint16_t program);
VkPipelineLayout vk_layout (void);                             // vk_descriptor.c: one for all programs
void             vk_check_draw (qvk_cmd *c, const qvk_draw_desc *d);    // vk_check.c, developer builds
void             vk_check_dispatch (qvk_cmd *c, const qvk_dispatch_desc *d);
void             vk_check_pass (qvk_cmd *c, bool begin);       // also fills what was dropped with pink
void             vk_error (const char *fmt, ...);              // names the open pass and the last program
void             vk_query_reset (int frame);                   // vk_query.c, when a frame opens; and a pass's two timestamps:
void             vk_pass_time (qvk_cmd *c, bool begin);
VkResult         vk_queue_submit (const VkSubmitInfo2 *s);     // vk_device.c: under the lock; device lost: the report, then the end
```

```c
// Quake/r_passes.h -- what one view is, and the hooks that r_passes.c calls. Nobody else opens a scene pass.
#pragma once
#include "vk/qvk.h"
typedef enum { R_VIEW_FLAT, R_VIEW_EYE, R_VIEW_PORTAL, R_VIEW_SPECTATOR, R_VIEW_STILL /* a gate's picture, an env cube's face */ } r_viewkind_t;
typedef struct r_view_s {
    r_viewkind_t kind; int eye, seat, depth;                   // depth: of a portal's view, 1 to 4
    int          eyes;                                         // 2: both at once in this pass, two layers of every target; else 1
    int          layer;                                        // of `output`, where this view begins: the eye when an eye a pass draws into an image of both; else 0
    int          width, height, samples;                       // the drawn part (dynamic resolution), the same for both eyes, not the image's size
    qvk_rect     area;                                         // where in the targets: a seat's tile, the drawn corner
    qvk_stream   stream;                                       // QVK_EYES when the scene goes straight into the headset's image, else QVK_VIEWS
    // All below are 2D arrays of `eyes` layers, read at layer QVR_VIEW: the same shader for one eye and for two. (`output`, and `scene` when direct: `eyes` layers from `layer` on.)
    qvk_image    scene, zbuffer;                               // what is drawn into: maybe multisampled, maybe tile only
    qvk_image    composite, depth1x, motion;                   // one sample: scene and zbuffer themselves without MSAA
    qvk_image    accum, reveal, opaque, distances, halfsun, halfparticles, bloom; // side targets; 0 when this view doesn't make them
    qvk_image    output; bool direct;                          // direct: the scene goes straight to the output: `scene` is its own image, or a tile image of ours with the same layers that the finish reads in a later step (QVK_TILE | QVK_TILE_READ). Tone curve and dither in the scene's shaders in the first form, in the finish in the second
    qvk_image    rate, clusters;                               // clusters: this view's own light grid (3D RG32UI, 64 deep for two eyes: z + QVR_VIEW * LIGHT_TILES_Z)
    qvk_view     set;                                          // descriptor set 0, filled by the gathers, final when the first pass opens
    bool         oit /* V4: something translucent is in sight and R_GetEffectiveAlphaMode says OIT; else R_HOOKS_OIT draws blended, in V5 */, wants_distances, wants_opaque, wants_late_distances /* soft sprites wrote depth */; // filled by the gathers: which of the optional passes exist. A direct view's stay false
    bool         wants_foam /* opaque liquids read the distances: V1a. wants_distances is for whoever reads them later */, wants_halfparticles /* V3's second pass; then the sun volume and VR_SceneTranslucent draw in a pass of V5's that reads its depth */, wants_solid_ghost /* R_AliasTranslucent draws depth: V4's is writable */;
    bool         finish;                                       // direct alone, by whoever sets the view up: the chain ends in step 3 (VR_Finish_Draw)
    float        viewproj[2][16], origin[2][3];                // one or two eyes, as QVK_VB_EYES has them
    float        frustum[4][4];                                // normal (inwards), distance: all culling, CPU and GPU; it holds both eyes. The PVS is both eyes', a back-face test asks both origins
    float        middle[3], axes[3][3];                        // the point between the eyes (of one: its origin); forward, right, up of the first eye. For sorting and for what is built to face the viewer
} r_view_t;

// An effect has up to three functions. NAME_Gather: CPU work, before the view's first pass: what is in sight, uploads, dispatches into QVK_BEFORE, what it
// wants (wants_*), its images and buffers into v->set; true: call the others. NAME_Between: copies and passes of its own, no scene pass open.
// NAME_Draw: draws into the open pass c. An effect never opens the scene's pass and leaves nothing behind but its own images.
// NAME_Between splits the pass right before NAME_Draw; when it reads only the distances it runs before V4 instead.
#define R_HOOKS_FRAME(H)   /* once a round, into BEFORE, all its views set up */ H(VR_DecalBakes) H(VR_WoundBakes) H(VR_ShadowMaps) H(VR_EnvCubes)
#define R_HOOKS_GATHER(H)  /* in this order */ H(R_World) H(R_Alias) H(R_Sprites) H(R_Particles) H(R_Sky) H(VR_Portals) H(VR_Water) H(VR_Decals) H(VR_SceneText) H(VR_Grass) \
    H(VR_Moss) H(VR_Webs) H(VR_Particles) H(VR_Shafts) H(VR_SunVolume) H(VR_Haze) H(VR_Weather) H(VR_BulletTrails) H(VR_Wash) H(R_Clusters)
#define R_HOOKS_OPAQUE(H)  /* V1 */ H(VR_HiddenArea) H(VR_PortalMask) H(R_WorldPrepass) H(R_World) H(R_Alias) H(R_Sprites) H(R_Particles) H(VR_SceneOpaque)
#define R_HOOKS_SKY(H)     /* V1, then; on the direct path after R_HOOKS_LIQUID (section 3) */ H(R_Sky)
#define R_HOOKS_LIQUID(H)  /* V1, after the distances when foam reads them */ H(R_WaterOpaque)
#define R_HOOKS_OIT(H)     /* V4; without OIT the same, blended, at V5's start */ H(R_WaterTranslucent) H(R_AliasTranslucent) H(R_ParticlesTranslucent)
#define R_HOOKS_EFFECTS(H) /* V5, today's order. VR_SceneEffects: webs, soft sprites, texts, flashlight beam, rain; VR_SceneTranslucent: shaft glows, tracers, loot beams, hub ray, wisps, arcs, particles */ \
    H(VR_Haze) H(VR_BulletTrails) H(VR_SceneEffects) H(VR_SunVolume) H(VR_SceneTranslucent) H(VR_ArenaXray) H(R_ViewModel) H(R_DebugLines)
#define R_HOOKS_FINISH(H)  /* V6w, over the finished scene */ H(VR_Wash)
#define R_HOOKS_POST(H)    /* between passes, in this order */ H(VR_TemporalResolve) H(VR_Dlss) H(VR_Upscale) H(VR_Bloom)
#ifdef __cplusplus
extern "C" {
#endif
#define H(name) void name##_Frame (const r_view_t *views, int count);
R_HOOKS_FRAME (H)
#undef H
#define H(name) bool name##_Gather (r_view_t *v);
R_HOOKS_GATHER (H)
#undef H
#define H(name) void name##_Draw (qvk_cmd *c, const r_view_t *v);
R_HOOKS_OPAQUE (H) R_HOOKS_SKY (H) R_HOOKS_LIQUID (H) R_HOOKS_OIT (H) R_HOOKS_EFFECTS (H) R_HOOKS_FINISH (H)
#undef H
#define H(name) void name##_Between (r_view_t *v);
R_HOOKS_POST (H) H (VR_WaterDistances) H (VR_WaterOpaqueCopy) H (VR_SunVolume) H (VR_ParticlesHalf) H (VR_Haze) H (VR_BulletTrails)
#undef H
int  VR_PortalViews (const r_view_t *of, r_view_t *out, int max); // the views through the gates that `of` sees (of two eyes: for each eye one, of eyes 1): r_passes.c sets up a round's views, deepest first, before any hook
bool R_ViewFrustum (r_view_t *v);                              // fills frustum, middle, axes from its eyes. false: no frustum holds both, draw an eye a pass
void R_DrawView (r_view_t *v);                                 // the whole chain of one view, targets chosen; its output is v->composite, or v->output if direct
void VR_Finish_Draw (qvk_cmd *c, const r_view_t *v);           // the direct path's step 3: grade, bullet time's look and vignette in one draw that reads the pixel's colour in the tile, the first of its step
void VR_PostDraw (qvk_cmd *c, const r_view_t *v);              // V8: tone curve, grade, bloom, palette, dither, gamma in one draw
void VR_UiDraw (qvk_cmd *c, const r_view_t *v);                // over it: HUD, menus, text canvases
// What draws views (the window, the eyes, gates, cameras) owns their targets and gives them to r_passes.c; all side targets are r_passes.c's own.
typedef struct { qvk_image scene, zbuffer, resolved, depth1x, motion; } r_targets_t;     // zeroed: none yet
enum { R_TARGET_MOTION = 1 /* TAA, DLSS */, R_TARGET_TILE = 2 /* direct, with v->finish: the scene is a tile image of ours, step 3 alone writes the output */ };
void R_ViewTargets (r_view_t *v, r_targets_t *t, int width, int height, qvk_format color, uint32_t flags); // fills scene to motion, by eyes, samples, direct and output, which are set. width, height: the images' size, of which v->area is drawn
void R_FreeTargets (r_targets_t *t);                            // by their owner when the view goes, and when its feature does: Vulkan backs all of it
void R_TrimTargets (void);                                     // host.c, once a frame: frees the side targets, the window's and the cameras' of gl_rmain.c that no view used for 300 frames
void R_DrawRound (r_view_t *views, int count);                 // one round's views and those through their gates: R_HOOKS_FRAME, then R_SetupView and R_DrawView for each
void R_SetupView (r_view_t *v);                                // gl_rmain.c: what is still kept in globals of the view that is drawn next (r_origin, r_viewleaf, r_framedata ...)
void R_ViewUploads (r_view_t *v, bool gathered);               // gl_rmain.c: its blocks and lights into v->set: the ranges before the gathers, the contents after them
void R_DrawPost (r_view_t *v, qvk_stream s, const qvk_rect *area /* of the output; NULL: all */); // V8: v->composite into v->output, layers from v->layer on. In QVK_EYES flipped, with the UI
void R_EyesBlock (r_view_t *v, qvk_image target);              // QVK_VB_EYES of v->set, for passes into an image of that size
qvk_image R_WindowTarget (void);                               // gl_rmain.c: where the window's 3D view ends and all 2D goes: "composite colors" when GL_PostProcess is still to come, else the window's image. One layer
qvk_rect R_WindowRect (void);                                  // the view of r_refdef in it (a seat's tile)
void R_PassesInit (void);                                      // r_passlist, -vkallpasses
qvk_format R_DepthFormat (void);                               // D32F_S8, on a tiler D24_S8
extern float r_clearvalue[4];                                  // the scene's clear colour (r_clearcolor)
// r_openpass.c. Who opens a pass opens it here: gfx::, the 2D batch and other helpers draw into the pass begun last. They nest when their streams differ.
qvk_cmd *R_BeginPass (qvk_stream s, const qvk_pass *chain, int count, const r_view_t *v);
void     R_EndPass (qvk_cmd *c);
qvk_cmd *R_OpenPass (const r_view_t **v);                      // NULL: none is open
void     R_PassSeen (qvk_stream s, const qvk_pass *chain, int count); // r_passes.c: R_BeginPass tells it every pass, for r_passlist
void     R_AbortPasses (void);                                 // Host_Error and Host_EndGame, which jump over the R_EndPass: all that are open end
#ifdef __cplusplus
}
#endif
```

```cpp
// What changes in the seams that other files already use. All else in vr_gfx.hpp, draw.h, gl_texmgr.h keeps its name, arguments and meaning.
// gl_texmgr.h: gltexture_t.texnum is a qvk_tex (its sampler from the TEXPREF_* flags), beside it `qvk_image image`. A draw takes it by `TexMgr_Use(glt)`: NULL gives the null texture, as GL_Bind did.
// draw.h: Draw_*, Draw_SetCanvas, Draw_SetCanvasColor: the same. The batch goes into R_OpenPass()'s pass; Draw_Flush() before that pass ends.
namespace qvr::gfx
{
using Texture = qvk_tex;
struct RenderTargetFormat { qvk_format format{QVK_RGBA8}; qvk_sampler sampler{QVK_LINEAR}; bool mipmaps{false}, stored{false}; };
struct RenderTarget                                            // vr_glutil.hpp: no framebuffer any more
{
    qvk_image image{};
    Texture   tex{0};                                          // the image with its sampler
    int       width{0}, height{0}, levels{1};
    [[nodiscard]] bool ensure(int w, int h, const RenderTargetFormat& format, const char* name); // true: usable, a new one black. false: refused, the last one stays
    void destroy();
};
// A pass into it (R_BeginPass); R_EndPass ends it. `clear` nullptr: every pixel will be drawn.
[[nodiscard]] qvk_cmd* beginTarget(const RenderTarget& target, qvk_stream stream, const char* name, const float* clear = nullptr);
// The full-screen triangle with `state`'s program: what linkProgram, glUseProgram, glUniform and glDrawArrays(3) were.
template <typename Block> void fullscreen(qvk_cmd* c, const qvk_state& state, const Block& block, qvk_rect scissor = {})
{
    const qvk_draw_desc d = {.state = &state, .block = &block, .blocksize = sizeof(Block), .scissor = scissor, .count = 3};
    qvk_draw(c, &d);
}
struct StorageBuffer { qvk_buffer buffer{}; ... };                 // upload as before; update takes the whole contents and which part changed; bindStorage goes:
[[nodiscard]] qvk_range range(const StorageBuffer& buffer);        // into qvk_view.storage or a qvk_bind, asked for in each frame that reads it
// begin2D and beginCanvas take a stream: QVK_WINDOW, for the next frame's eyes; QVK_BEFORE where this frame shows it. Inside an open pass always BEFORE
// Particles at half size: prepareParticlesHalf in a pass of its own before the scene's (VR_ParticlesHalf_Between); drawParticlesHalf shows them in it
struct ParticleBatch { qvk_range range{}; za::SizeT count{0}; bool trim{false}; unsigned serial{0}; }; // TubeBatch, BentBatch the same
// struct State gains  uint16_t mask{0};                           // QVK_ONLY_*, QVK_NO_COLOR: the visor's masks. Stencil: `once`, `under` as now, else the pass's default
//              and    bool clipSpace{false};                      // `mvp` isn't the view's (it ends in clip space): the same in both eyes
// sceneViewProjection() is the first eye's, sceneCamera() gives the view's middle and axes. In a pass of two views gfx:: makes the other eye's matrix itself: viewproj[1] * inverse(viewproj[0]) * mvp, in doubles
}
// GL names that shared headers carry as plain `unsigned` (piece A5 changes both ends at once, before wave 3). A texture is a qvk_tex, nothing else changes: vr_text3d.hpp, vr_visor.hpp,
// vr_flatholster.hpp, vr_gadget.hpp, vr_grassbend.hpp, vr_grassburn.hpp, vr_amb_sunvol.hpp, vr_water.hpp, vr_portals.hpp endView, vr_spacewarp.hpp EyeInputs, vr_stereo.hpp StillView,
// spectatorPreview, vr_lighting.hpp shadowAtlasTexture, vr_permdecals.hpp flush, and in vr_api_render.h every VR_*Texture and *Clusters, VR_WaterSceneDepth. A framebuffer goes, and what it stood for comes:
//   vr_backend.hpp      qvk_image acquireEyeImage(int eye) (an image of both eyes: the same for both), acquirePanelImage(int width, int height); SpaceWarpImages { qvk_image motion{}, depth{}; int width{0}, height{0}; }
//   vr_stereo.hpp       void eyeSceneFormats(qvk_format& color, qvk_format& depth); eyeFramebufs() goes: r_view_t
//   vr_temporal.hpp     void beginFrame(const stereo::ViewSize& size, int samples);      vr_upscale.hpp   void resample(r_view_t& v);
//   vr_haze.hpp         qvk_tex copyScene(r_view_t& v, qvk_rect box, float copySize[2]); vr_portals.hpp   void takeShot(const r_view_t& v);
//   vr_flathdr.hpp      qvk_image windowTarget(), postTarget(), source(); void drawTarget(qvk_cmd* c, int w, int h, float gain = 1.f), drawSdr(qvk_cmd* c);
//   vr_dlss.hpp         Inputs { r_view_t* target; ... } for its six names;              vr_gatetransition.hpp   drawEye is VR_Wash_Draw
//   vr_dynres.hpp       void testLoad(qvk_cmd* c, const r_view_t& v);                    vr_imgui.hpp     void setPanel(qvk_image target, int width, int height, float texels); // width 0: the window
//   vr_stereo.hpp       eyeshot (vr_eyeshot) is vr_stereo.cpp's own, nextEyeshot() is here: they were vr_tonemap.hpp's
//   vr_api_render.h     qvk_image VR_PostProcessTarget(void); void VR_StereoSingleBeginScene(void); void VR_SceneTarget(qvk_tex* color, qvk_tex* depth, int* samples, int viewport[4]);
//                       void VR_TemporalResolve(qvk_tex color, qvk_tex depth); qvk_tex VR_DlssOutput(void); void VR_DrawVisor(qvk_image target, int x, int y, int w, int h), VR_DrawFlatCrosshair (the same);
//                       qvk_image VR_FlatLookSource(qvk_tex* texture) (the texture says whether there is one), VR_FlatUpscaleSource(int allocw, int alloch);
//                       void VR_FlatUpscaleResolve(qvk_tex srctex, int srcw, int srch, int allocw, int alloch, qvk_image target, int x, int y, int w, int h);
```

```glsl
// Quake/shaders/prelude.glsl: the pack tool puts it before every text. QVR_VS, QVR_FS or QVR_CS is defined, and QVR_BIG_BLOCK when the block is over 128 bytes.
#version 460
#extension GL_EXT_nonuniform_qualifier : require
#extension GL_EXT_scalar_block_layout : require
#ifndef QVR_CS
#extension GL_EXT_multiview : require
#endif
#ifdef QVR_VS
#extension GL_ARB_shader_viewport_layer_array : require // gl_ViewportIndex: only in programs that are `only pc`
#endif
layout(constant_id = 0) const uint QVR_PLANES = 0u;     // the clip planes that apply (qvk_state.planes)
layout(constant_id = 1) const uint QVR_SETTINGS = 0u;   // the lite word (qvk_constants): `if ((QVR_SETTINGS & QVR_NO_PARALLAX) == 0u)`
layout(constant_id = 2) const uint QVR_FLIPPED = 0u;    // qvk_pass.flipped
layout(set = 0, binding = 5, std140) uniform QvrEyes { mat4 QvrViewProj[2]; vec4 QvrEyePos[2]; vec4 QvrTarget; /* width, height, 1/width, 1/height */ };
layout(set = 1, binding = 0) uniform texture2D QvrT2D[];        // the table: one binding, seen as every kind of view
layout(set = 1, binding = 0) uniform texture2DArray QvrTArray[];
layout(set = 1, binding = 0) uniform textureCube QvrTCube[];
layout(set = 1, binding = 0) uniform texture3D QvrT3D[];
layout(set = 1, binding = 0) uniform texture2DMS QvrTMS[];
layout(set = 1, binding = 0) uniform texture2DMSArray QvrTMSArray[];
layout(set = 1, binding = 0) uniform utexture2D QvrTU2D[];
layout(set = 1, binding = 0) uniform itexture2D QvrTI2D[];
layout(set = 1, binding = 0) uniform utexture3D QvrTU3D[];
layout(set = 1, binding = 1) uniform sampler QvrSmp[64];
layout(set = 1, binding = 1) uniform samplerShadow QvrSmpShadow[64];
#define QVR_2D(i) sampler2D(QvrT2D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_ARRAY(i) sampler2DArray(QvrTArray[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_CUBE(i) samplerCube(QvrTCube[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_3D(i) sampler3D(QvrT3D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_MS(i) sampler2DMS(QvrTMS[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_MS_ARRAY(i) sampler2DMSArray(QvrTMSArray[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_U2D(i) usampler2D(QvrTU2D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_I2D(i) isampler2D(QvrTI2D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_U3D(i) usampler3D(QvrTU3D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_2D_SHADOW(i) sampler2DShadow(QvrT2D[(i) & 0xFFFFFu], QvrSmpShadow[(i) >> 20]) // its sampler has QVK_SHADOW
#define QVR_2D_MIXED(i) sampler2D(QvrT2D[nonuniformEXT((i) & 0xFFFFFu)], QvrSmp[nonuniformEXT((i) >> 20)]) // the index differs inside one draw
#define QVR_TEX uint                                    // a texture in a block: `QVR_TEX Scene_;` then `#define Scene QVR_2D(Scene_)`
#ifdef QVR_BIG_BLOCK
#define QVR_BLOCK layout(set = 2, binding = 31, std430) uniform QvrBlock
#else
#define QVR_BLOCK layout(push_constant, std430) uniform QvrBlock
#endif
#define QVR_VIEW_BLOCK(N) layout(set = 0, binding = N, std140) uniform        // today's block numbers 0-7
#define QVR_VIEW_BUFFER(N) layout(set = 0, binding = 8 + N, std430) readonly buffer   // QVK_VS_*
#define QVR_VIEW_IMAGE(N) layout(set = 0, binding = 16 + N) uniform                   // QVK_VI_*
#define QVR_BUFFER(N) layout(set = 2, binding = N, std430)                    // today's storage numbers 0-15
#define QVR_STORE(N, FORMAT) layout(set = 2, binding = 16 + N, FORMAT) uniform // storage images
#ifdef QVR_VS
#define QVR_CLIP(N, DISTANCE) gl_ClipDistance[N] = (QVR_PLANES & (1u << N)) != 0u ? (DISTANCE) : 1.0
#define QVR_INSTANCE (gl_InstanceIndex - gl_BaseInstance)  // what gl_InstanceID was; base + ID is gl_InstanceIndex alone
#endif
#ifdef QVR_FS
#define QVR_FRAGCOORD (QVR_FLIPPED != 0u ? vec4(gl_FragCoord.x, QvrTarget.y - gl_FragCoord.y, gl_FragCoord.zw) : gl_FragCoord)
#define QVR_DFDY(x) (QVR_FLIPPED != 0u ? -dFdy(x) : dFdy(x))
#if QVR_TILE_READS                                      // in a chain's later step: the pixel's own colour and depth. The program has `define QVR_TILE_READS` in programs.txt
layout(input_attachment_index = 0, set = 2, binding = 24) uniform subpassInput QvrTileColor;
layout(input_attachment_index = 1, set = 2, binding = 25) uniform subpassInput QvrTileDepth;
#endif
#endif
#ifndef QVR_CS
#define QVR_VIEW gl_ViewIndex                           // 0 in a pass of one view; also the layer of the view's own images: QVR_ARRAY(Scene_), vec3(uv, QVR_VIEW)
#endif
```

**Hooks and their owners** (section 11). A hook's body is today's function cut in up to three: `VR_DrawHeatHaze` becomes `VR_Haze_Gather`, `_Between`, `_Draw`.
C1 `R_DebugLines` `VR_PostDraw`; D1 `R_World` `R_WorldPrepass` `R_Water*`; D2 `R_Clusters`; D3 `R_Alias*` `R_ViewModel`; D4 `R_Sprites` `R_Particles*` `R_Sky`; E1 `VR_SceneText` `VR_SceneOpaque` `VR_SceneEffects` `VR_SceneTranslucent` `VR_Particles*`;
E2 `VR_HiddenArea` `VR_UiDraw`; E4 `VR_Temporal*` `VR_Upscale`; E5 `VR_Haze` `VR_BulletTrails` `VR_Bloom`, and the grade's and bloom's fields of `VR_PostDraw`; E6 `VR_ShadowMaps`; E7 `VR_EnvCubes`; E8 `VR_Water*`; E9 `VR_Weather`; E10 `VR_Portal*` `VR_Wash`; F1 `VR_Grass`;
F2 `VR_Moss` `VR_Webs` `VR_Shafts` `VR_SunVolume`; F3 `VR_Decal*` `VR_ArenaXray`; F4 `VR_WoundBakes`; G4 `VR_Dlss`.

Rules that the types don't say:

- A `qvk_state` is a constant beside its draw. Where today a cvar flips one flag, there are two constants. An unset field is the first name of its enum: triangles, back faces culled, no depth, no blend; no stencil but the pass's default.
- `block` is the program's **whole** block, filled anew for each draw. Nothing is remembered: a field left out is 0, not what the last draw had.
- Anything written with `qvk_image_write` or `qvk_buffer_write` is seen by **all** of the frame's passes, those already recorded too. Data that differs between two draws of a frame
  goes through `qvk_upload`. The checker reports a write to what a recorded draw reads.
- **One place of an atlas may be filled while a recorded draw reads others.** A draw names an image, not the texels it takes, so the checker goes by what the image held: a level, layer or rectangle that nobody had
  written yet, or only cleared, is a new place, and a late write there is fine. A late write over a place that held something, or over a whole level, is an error. A place used again is written before the draws, or after
  a `qvk_submit`. A pass counts as such a write, its part is its `area`: **a bake into one slot names the slot there**, a viewport or scissor isn't looked at.
- **What a gather's dispatch writes for a view belongs to that view**: all of BEFORE runs before all of VIEWS and EYES, so an image or buffer that each view overwrites would show every view the last one's. The light grid
  is `v->clusters`, the cull's and the gather's output `qvk_gpu_space` or a region of the view's own. The checker reports a dispatch that overwrites what a recorded draw reads.
- A texture that isn't there is 0 and reads as (0,0,0,1), as GL's empty unit does, whatever the kind of its field; only an index in a record of your own needs `qvk_black(kind)`.
- `gfx::draw`, the 2D batch and `VR_` helpers draw into `R_OpenPass()`. Outside a pass they are an error, not a silent no-op.
- `SCR_UpdateScreen` doesn't nest: called from inside a frame (a console print while no map runs) it returns, and `Con_Printf` asks for no redraw while a pass is open.
- What the pack knows of a program beyond `vk_program` (each texture field's kind, number type, stages and place in set 3; the view's parts, settings and planes that it reads; vertex inputs) is in `vk/vk_pack.h`.
- What a hook wants for later passes it says in its gather (`wants_*`): a pass that nobody wants doesn't exist.
- **A view may hold two eyes, and a hook is called once for it.** Nobody asks `r_origin`, `vright`, `r_refdef` or a current eye: the CPU has the view's `frustum`, `middle` and `axes`, a shader `QvrViewProj[QVR_VIEW]` and
  `QvrEyePos[QVR_VIEW]`. What faces the viewer is built once, facing `middle` (the one difference from an eye a pass that is allowed), or, where that shows near the eyes, turned in the vertex shader.

## 3. The frame and its passes

**PC, headset.** One line a round of streams; `|` is a submit.

```
uploads; BEFORE: decal and wound bakes, cube faces, shadow atlases, then per view: cull and mark, clusters; VIEWS: teleporter views (deepest first), left eye, right eye |
acquire and wait for the runtime's images; EYES: post and UI, left, right | release both, xrEndFrame
BEFORE, VIEWS: spectator camera when due; WINDOW: mirror, next frame's 2D canvas, gadget and panel canvases with mips, window post pass, ImGui | present (never waits)
```

**One view** (`R_DrawView`), PC names; "z" is depth with stencil. Consecutive draws with the same targets and nothing between them are one pass: a view that wants no distances, no OIT and no haze is V1 alone.

| Pass | Targets (load, store) | Samples | Draws | Exists when |
|---|---|---|---|---|
| V1 opaque | scene clear/store, z clear/store, motion with TAA | atlases, clusters, cubes, portals, last frame's canvases | hidden area, portal mask, world prepass, world, models, sprites, particles, the scene hooks' opaque part, sky, opaque liquids | always |
| V1a | V1 up to the sky, then V2, then V1 again (load) for the liquids | | | foam: opaque liquids read distances |
| V2 distances | R32F half size, all written | z (sample 0) | 1 | someone wants them; again after V1 when V1a was made and a later pass reads them; again after `VR_SceneEffects` when soft sprites wrote depth (`wants_late_distances`) |
| V2b opaque copy | resolve of the scene | | | a refracting liquid in view |
| V3 half size | RGBA16F half, clear/store; one each | distances | sun volume; particles that cover much | wanted; after the last V2. The particles' blending in reads the depth: a step of V5 with `depth_readonly`, the view model after it; else their edges are filtered |
| V4 OIT | accum RGBA16F clear 0, reveal R8 clear 1, z load, depth read only, stencil written (bit 2) | distances, opaque copy | translucent liquids, models, particles | `r_oit` and something translucent was gathered |
| V5 effects | scene load, z load/store | accum and reveal (per sample), distances | OIT's resolve where the stencil says 2; without OIT the same draws blended; then `R_HOOKS_EFFECTS` in order. From the haze to the x-ray `qvk_stencil_default` is the reactive mark (TAA, DLSS) | any of them; its end resolves scene to composite when multisampled |
| V5h scene copy | 1:1 or half-size copy of a box | scene (resolved part) | | haze in view; bullet time's trails, which bend the haze too and take a copy after it: each splits V5 before its draws |
| V6 temporal | dispatches: mask, resolve; DLSS; upscaling passes | composite, z, stencil aspect, motion, histories | | their cvars |
| V6w wash | composite load/store | the gate's picture | `R_HOOKS_FINISH`: the cover over a level's change, under bloom and tone curve | while one runs |
| V7 bloom | 6 passes, R11F | composite | 1 each | `vr_bloom` |
| V8 post and UI | output, all written: flipped into a runtime's image, unflipped into our window image | composite, bloom, grade, palette, canvases | tone curve and grade 1, UI 1-2 | not on the direct path |

Notes on the table. The solid ghost hand (`vr_ghost_hands`, off by default) writes depth among the translucent draws: with it (`wants_solid_ghost`, by `R_Alias_Gather`) V4's depth is writable. No copy is needed: what V4 draws reads V2's distances and the opaque copy, never the depth itself.
`sample_shading` is set in V1, V4 and V5 of a multisampled view (`vid_fsaamode`, 0 by default), `rate` in the same three; the half-size particles' blending in keeps the rate, as today [r].
More than 4096 draws or 1024 instances of brush models make further dispatches in BEFORE, planned from the gathered list, never in the pass. `r_showtris` and its kin are drawn at V5's end.
Split screen: each seat is one round (its shadow atlas, cubes, views, post) into its tile, then `qvk_submit(QVK_WINDOW)`: nothing of a seat may stay behind in a later stream; the shared targets are reused by the next seat.
Flat play: V1 to V7 with the window's targets, then flat look, crosshair, visor (its half-size blurs), 2D, window post, ImGui.

**Quest, direct path** (the shipped preset): one pass of both eyes, a chain of one to three steps. Acquire first; uploads; BEFORE: clusters, culls, atlases; EYES: the pass; submit; release; `xrEndFrame`; WINDOW: next frame's canvases.

| Step | Targets | Draws | Exists when |
|---|---|---|---|
| 1 scene | the runtime's image (UNORM, density map, flipped) clear/store; z D24_S8 in the tile, dropped | V1's list and V5's (up to the sun volume when that is drawn), blended instead of OIT, shaded with tone curve and dither | always |
| 2 volume and rest | the same; z read only, the stencil still written; **reads the depth** in the tile | the sun volume first (it marches to the depth of its pixel), then V5's list from `VR_SceneTranslucent` on. Nothing there may write depth: only the view model would, which the headset doesn't draw [r] | the sun volume is drawn |
| 3 finish | the same image alone; **reads its colour** in the tile | grade, bullet time's look and vignette in one full-screen draw, the first of the step | one of them is on |

The wash and the UI are the last draws of whichever step is the last. All in one hardware pass. In the runtime's image step 2 costs x1.12, step 3 x1.11, both x1.22 without foveation; x0.97, x0.95 and x1.04 at level medium; x1.13, x1.12 and x1.22 at high [m: PROBES.md, 7.3].
Step 3 needs the runtime's image as an input attachment (today's swapchains are made for colour alone [r]): by `XR_KHR_swapchain_usage_input_attachment_bit`, which Horizon doesn't offer, or by `XR_META_vulkan_swapchain_create_info`'s `additionalUsageFlags`, which it does; unused it costs nothing [m].
**The other form**, only while step 3 is on: steps 1 and 2 draw into a colour image of ours that lives in the tile (`QVK_TILE | QVK_TILE_READ`), and step 3 reads that and writes the runtime's: no memory, 4 bytes a pixel more in the tile. It is for a runtime with neither extension, and G2 tries it at strong foveation:
the whole chain takes x1.14 of the first form's time at level medium, but x0.96 at high, where the first form is no faster than at medium [m].
The direct path holds under today's conditions (../archive/vulkan/MAP_FRAME.md 7.1): not under water, no exposure, bloom, OIT, resampling, SpaceWarp. On it r_passes.c clears every `wants_*` after the gathers: no foam, refraction, haze or half-size
particles, as today. Else the view goes V1 to V8, still with both eyes in it (every pass has two views, V8 writes both layers), and its scene passes keep the density map, which GL could not do. Each break and each loaded depth
costs there what decision 6 says, so V1a and V5's splits are made only when something asks for them. `-vkmobile` runs this path on a PC, flip, steps and both forms of step 3 included, so golden scenes cover it.

**When a view holds both eyes**: `vr_stereo_single` is on; no TAA, DLSS, upscaling pass or SpaceWarp in this frame; `R_ViewFrustum` finds a frustum; and, until E10 is in, no gate is in sight. Else an eye a pass, and
`vr_stereo_single_info` says why. Gates with both eyes: one that either eye takes is taken for both, so the frame block's list of gates is one; the second eye's pictures lie behind the first's in `QVK_VI_PORTALS`.

**What keeps the Quest's pass fast** [m: PROBES.md, 4.2 and 4.4 to 4.6]. Early depth rejection (LRZ) ends for the rest of the pass, at up to x1.72, with the first draw that breaks one of the first two rules
(of the stencil: the first later draw that doesn't write the bits).

- Before the last opaque draw nothing blends with depth write, and nothing writes depth with ALWAYS or a turned compare. `blendEnable` with ONE and ZERO is harmless, and so is blending without depth write.
- Before the last opaque draw nothing writes the stencil, or all draws write the same bits, of any value. The hidden area and the portal mask do without. A sky of six pictures marks the stencil (gl_sky.c:807): on the direct path the sky, of any kind, is the
  last opaque thing, after the liquids. The picture stays: the mark tests and writes depth as every surface does and sets bit 1 only where the test passes, the box draws where bit 1 is, and nobody else sets that bit. The blended draws after such a sky still go without LRZ (G2 times it).
- Draws that discard or write `gl_FragDepth` (the world's parallax depth write) lose it for themselves alone: a few cost little, all of them x1.72 and x1.60. They come after the solid ones of their own hook; the world's fences stay before the models, as today.
- **All opaque draws are in step 1**: split over two steps they cost x1.25 to x1.33 even in one hardware pass. A later step has an input attachment, or the driver silently makes a second hardware pass of it (x1.30 to x1.50, and a depth that both use goes to memory).
- After a step's change in a pass of two views everything bound is undefined (the layer's rule): the core binds again, always.
- Step 2 writes the stencil (`once`: the muzzle wisps) while it reads the depth. The specification allows it: it has a rule for each aspect (VUID-vkCmdDraw-None-10796 depth, -10797 stencil), and the depth isn't written. The layer reported it as READ_AFTER_WRITE in the probe [m]; in the core's own passes it never did (PC, `-vkmobile`, lavapipe, Quest 3: 24 such chains of 6 draws each [m]), why isn't known. Section 8 still counts it apart.
- An eye a pass (`vr_stereo_single 0`) with a step that reads the depth: on the Quest 3 the second eye loses LRZ, for a reason unknown (on the Quest Pro it keeps it [m]). A 64x64 pass with one draw and a depth image between the two gives it back (3770 to 3378 us).
- The world has no prepass there but for the parallax depth write, as today (r_world.c:1240: it cost the hub 0.15-0.74 ms; x1.15 in the probe). Near surfaces first gave x0.93 in the probe: H2 tries it.

The checker names the draw that ends LRZ (section 8). `-vkdebug` on a Quest also asks for the tiles (`VK_QCOM_tile_properties`: one hardware pass) and for the memory behind tile images (0 bytes).

**Between streams** the core puts one barrier at each stream's end: what was drawn or stored there is visible to all later ones. **Canvases** are drawn after the eyes and read by the next frame's eyes: plain images, no special case.
Without eyes (menus before a map, console, loading) the canvas goes to the runtime's own panel in the same frame: it is drawn in BEFORE, then copied in EYES, before anything is recorded in WINDOW, since the panel's release submits.
**Loads** that show the loading panel in the middle end the frame (`qvk_frame_end`), draw the panel in one of its own, end that and go on: whoever holds a `qvk_range` over such a call has lost it, and the checker says so. The panel is drawn over our kept window image. Between `VID_BeginRendering` and `VID_EndRendering` (`VID_FrameBegun`), or with a pass open, it draws nothing: a load's first drawn frame still counts its stages.

## 4. Descriptors, uniforms, buffers

| Set | Holds | Changes | Vulkan |
|---|---|---|---|
| 0 view | 8 uniform blocks (dynamic offsets), 7 storage buffers, 23 images of the view | a set is written when storage, images or the ring's chunks that the blocks lie in differ from any set of this frame: a few a view [b]; a block's change within its chunk is an offset | uniform buffer dynamic, storage buffer, combined image sampler |
| 1 table | every sampled image view (65,536 places), 64 samplers | written at creation, freed places reused after 3 frames | sampled image and sampler, update after bind, partially bound |
| 2 the draw's own | storage buffers 0-15, storage images 16-23, tile inputs 24-25, the block over 128 bytes at 31 | on the PC pushed, only what differs from the last draw; on every Quest and with `-vkmobile` a set from the frame's pools with all that the program uses, found again within the frame by its contents as set 0 is, and none when nothing differs. The block's offset is given at the bind where the device has a ninth dynamic uniform buffer (the Quest 3: 32), so draws that differ in their block share a set [m: 1.7 us a draw instead of 2.1; as a 1.1 device on the PC 0.09 instead of 0.18] | push descriptor set; there a plain one of the same bindings |
| push | the block up to 128 bytes | each draw, when it differs | all stages |

- **One pipeline layout** for all programs: binding set 0 and 1 once a pass step is enough.
- A block is std430 without 16-bit types; `pack.py` writes its C twin (`qvk_block_<program>`) with offsets asserted. Arrays of over 128 bytes (wound splats, particles 944, env map 1120 bytes) go through the ring by the same call.
- **Storage numbers 0-15 stay as today's**, but lights, shadow faces, decals and their grids, permanent decals, holes and reach are the view's (`QVR_VIEW_BUFFER`): nobody borrows slot 0 and puts it back.
- Block 2 (AO, grass, moss, carved text) is `QVK_VB_OWN`: each of the four calls `qvk_set_view` with a copy of the view whose block 2 is its own, then again with the view's. The descriptor range must fit the upload at its dynamic offset. Padding a small block to the size of AO can overlap writable storage later in the same frame buffer.
- **A draw or dispatch names every storage buffer of its program**, an empty one as `{slot, {0}}`: one that is missing is an error of the checker (developer builds), since a forgotten buffer is the port's likeliest mistake; the core gives it zeros all the same.
- Empty storage is a real 256-byte buffer of zeros, empty images are real 1x1 images of each kind and number type (float, int, uint: a float view read as `utexture2D` is undefined); `pack.py` lists each field's. No null descriptors: they read 0 in alpha too, where GL's empty unit gives 1 [m].
- The alias shader takes texture indices from the instance and surface records, not from the block. So models of one mesh and different skins **can** become one draw (a batch cost ~13 us of CPU on the Quest [m]); today a shaded batch ends where the skin changes (r_alias.c:1196). D3 does it once its pictures match, and measures it alone; on the Quest an index out of a record cost x1.02 to x1.91 in the probe, so there G0's frames decide. Indices that differ
  inside a draw use `QVR_2D_MIXED`. World and alias shaders never pass a table index through a function that also gets uniform ones [the reason: AMD crashed on such a shader in GL, not pinned down, r].
- **Whether the table is slow on the Adreno depends on the shader** (Q3): from x0.89 to x1.91 of plain sets, worst with an index from the vertex shader and no arithmetic beside it, or read from a buffer in the fragment shader beside some (x1.52), and no way of indexing it wins everywhere. One indirect call over the layers of texture arrays, close to today's arrays and merges, was the only form never slower than sets (x0.80 to x0.98) [m]. So the ported world and models are timed in the replayed frames before the Quest's form is fixed: index pushed a draw, multi-draw with the table, multi-draw with array layers, or this: on every Quest a draw's sampled images get a set of their own, 3, the last one: `pack.py --textures own` compiles `QVR_2D` and its kin as plain samplers there, binding 0 on in the block's order. No caller changes. They don't fit into set 2 (27 of the Quest Pro's 32 pushed places are taken, programs have up to 9 textures), and a layout may have one pushed set alone: set 3 is allocated and written. The tile inputs stay in set 2. The pack says which form it has (`vk_pack_own_textures`), and the core makes its layouts from that on every platform, so a PC can run such a pack.
- **One number of the view is one block** or buffer with one name and one layout in all texts; block 2 (`QVK_VB_OWN`) alone is each effect's own. `pack.py` refuses anything else, so today's five layouts of FrameDataUBO and two of FrameCullUBO become one each,
  and the light clusters' InputUBO, today at number 1 as well, becomes that program's `QVR_BLOCK` (B5).
- Per-frame data is written into the ring by `qvk_upload`, the cull's commands into `qvk_gpu_space`.
- **The world's indices are one kept buffer**: the static ones and the runtime brushes' first, then a region a view that its cull fills, `first` counted from the buffer's start. A multi-draw has one index buffer, and today's buckets mix culled world faces with
  brush models' static ones (r_world.c:655): so they stay one multi-draw. The regions are used again by the next frame (its cull waits for the last frame's vertex work, not its pixels); the light grids, read by pixels, are three sets (images of `QVK_IN_TURNS`: the core has a dispatch wait for whoever still reads the image that it writes, but not for these).
- Kept buffers written in place today (runtime brushes, masks, dents, palettes) use `qvk_buffer_write` when changed before drawing, else a ring slice. Many small writes are joined first (the lightmap pages' `R_LightPagesHold`): the frame's first upload costs the CPU about 15 us, each further one about 1 us with its 8 KB [r].

## 5. Shaders and pipelines

**Texts.** Each GLSL text of the old C side (254 strings in 42 files) became a file in `Quake/shaders/`, by scripts that are gone from the tree, in two steps that were proven apart. `#include` is expanded by the tool.
1 **Moved** (piece B4): the text as it was, macros and string joints expanded into files. Proof: for all 1021 distinct stages (of 11 runs, and one form of each program that no run makes) the SPIR-V of the file equalled the SPIR-V of the string the game handed to the driver, names stripped;
every word of each text was compared in every `#if` as well, which is all there was for 3 stages that glslang refuses (ImGui's two, `gl_LastFragDepthARM`). The file is the text: no C file of ours holds one.
2 **Rewritten** (piece B5): version and extensions out; loose uniforms at fixed locations into one `QVR_BLOCK`; samplers into `QVR_TEX` fields or view images, those of the view's own images (scene, distances, accumulation) into arrays read at layer `QVR_VIEW`;
bindless handles into indices; varyings given locations; `gl_VertexID`, `gl_InstanceID`, `gl_FragCoord`, `dFdy`, clip distances into the prelude's forms; ES branches out. This changes the SPIR-V, so its proof is another one: (a) a map from every uniform, block, buffer, sampler, input and output of the
old stage to exactly one place of the new one, types and array sizes equal, nothing left over on either side; (b) the bodies equal once each access to one of them is replaced by its old name; (c) where they can't be (layers, `QVR_FRAGCOORD`, instance numbers) both forms run on lavapipe with the same made-up inputs and give the same
values. One text falls to (c); it runs a program of every other text too. Each eye is held against the old text's same eye, and on the Quest a texture read in medium precision must stay one. Planted faults (two fields swapped, a wrong binding, a sign, the first eye's matrix, portals or clusters for both) are found by both pieces' checks.

`programs.txt` lists every program; every combination of its axes is one, and the tool gives ids and C blocks (`qvk_programs.h`):

```
program bloom_down   vs=common/fullscreen.vert  fs=bloom/down.frag
program world        vs=world/world.vert        fs=world/world.frag
    axis  MODE solid alphatest water             # QVK_WORLD_AT(mode, marks)
    axis  MARKS 0 1
    only  quest DIRECT 0 1                       # the tone curve in the scene's shader
```

```c
enum { QVK_BLOOM_DOWN = 12, QVK_WORLD = 40 };
#define QVK_WORLD_AT(mode, marks) (QVK_WORLD + (mode) * 2 + (marks))
typedef struct { float Texel[2]; qvk_tex Source_; float Threshold; } qvk_block_bloom_down; // _Static_assert (offsetof (...) == ...) for each field
```

- **Variant or constant.** A variant (another text) where interface, extension or a big piece of code differs (discard, marks, relief). A constant (`QVR_SETTINGS`) for the 1 x 288 "lite" words of the 18 world programs. On the Adreno
  code that merely stands in a shader cost up to 3 ms in GL [m]. A specialised constant removes it as fully as `#if` does (x0.94 to x1.02 [m]) and takes 1.2 to 4 times as long to compile, once. **The settings never become branches on uniforms**: all together they cost the world x3.2 and the models x8.4 with none taken, one alone x1.00 (caustics, carving) to x2.4 (skin detail) [m]. On the Quest Pro x9.3 and x22, bump alone x4.6, occlusion x3.3 [m: PROBES_QUESTPRO.md, 5]. Only what changes at run time and was measured near x1 may be one.
- **Precision.** The Quest's shaders are medium precision, on purpose: measured on the headset on 2026-12-25 with both sides checked, 0.2-0.6 ms a frame faster in a gib fight, equal elsewhere, the same picture [m] (../archive/QUEST_OPTIMISATIONS_LOG.md,
  "Medium precision"). The Quest pack requests `RelaxedPrecision` through `QVR_MP mediump` at build time. The PC pack keeps full precision. Settings bit 6 is `NO_RETRO`. Vulkan's driver takes the hint: x0.90 to x0.98 on the Quest 3, x1.02 to x1.07 on the PC; on the Quest Pro it gains nothing and costs nothing (x1.002 to x1.008) [m].
- `invariant gl_Position` stays, and prepass and main pass get the same constants: GEQUAL on equal depth needs equal positions. Without it the 4090 loses pixels; the Quest and lavapipe don't show it [m].
- **Varyings share locations** in the Quest's pack: floats are put together with `component =`, and the tool refuses a location above 26 (`maxFragmentInputComponents` is 112 on the Quest 3 and on the Quest Pro [r], 4 of them for built-ins); what goes above 14 (64, the least that Vulkan allows) matters on no headset we have read. The driver takes one without a word [m]: only the tool and the layer on the headset tell. None is above 26 now, 20 programs are above 14 (the tool names them), the most is 17 [m].
- Flat varyings take the last vertex as in GL (`VK_EXT_provoking_vertex`, on both devices [r]; required).
- `gl_PrimitiveID` in fragment shaders needs the `geometryShader` feature: both devices have it [r]; required.
- No spirv-opt: 2.6 s of build instead of 17.6, no faster shaders, only 11 to 14 % off the Quest's compile time [m], and its pass `ssa-rewrite` makes a module that crashes NVIDIA's compiler [m] (`pack.py --settings baked` alone runs its dead-code passes: glslang keeps the branches of a constant word). A stage is ~90 KB as glslang writes it, the dump's 1431 variants ~100 MB [m]; the game's list is 361 programs, 34 MB, on the PC (302 and 24 MB with `--ship`) and 352, 32 MB, on the Quest [m]. **Both packs are compiled for Vulkan 1.1** (SPIR-V 1.3, which 1.3 devices take as well; one target, so the PC runs what the headsets run): all 1036 stages of the Quest are valid so, no text changed [m], and a developer's PC pack serves `-vkmobile` too. The tool refuses, in whatever the Quest's pack gets, a capability that section 8's table doesn't ask for; programs that write `gl_ViewportIndex` are `only pc`: the Quest's pack has their names and no code, and a PC's pack under `-vkmobile` has code that the core refuses there and leaves out of the warm list.

**Pipelines.** Key: program, settings word, clip planes | blend, colour mask, polygon mode, samples, alpha to coverage, sample shading (the pass's share, or none), depth clamp, vertex layout | the pass's formats, samples, views, step, density map or the shading rate's texel size, flipped.
One viewport; 16 only in programs that write `gl_ViewportIndex`. Dynamic: cull, front face, topology within its class, depth test, write, compare, stencil, bias, viewport, scissor, on the PC the shading rate (`QVK_FULL_RATE`); blend and mask too where the device can (PC: `qvk_caps.dynamic_blend`), which saves 9.1 s of 302 blend-only variants [m].

- `pipelines.txt`: lines `group program settings planes state pass`, recorded by the golden runs (`-vkrecordpipelines` adds what is missing), first made from the GL golden runs' states. Groups: `start`, `play`, `quest`, `debug`. `selftest.py draws --warm` makes all of it under the layer, without the game.
- At start the job threads make the `start` and `play` groups; the loading picture waits for `start` only. Cold on the 4090: 201 pipelines 43.5 s on one thread, 101 on 16 threads 3.5 s; from the cache 5-209 ms [m]. Quest: 326 programs 24-27 s on 4 threads, 20 s on 6; the 42 that a game drew with 4 s on one; from our cache file 0.1 s; Quest Pro: 60 s on 4 threads, 48 s on 6, 0.2 s from the file [m; GL's programs, their settings cut by `#if`: constants take longer]. There a state variant of a known program costs under 1 ms with a `VkPipelineCache` object and a whole compile without: always pass it. Its file is written by the threads as pipelines get done, after 32 new ones or 2 s and once more at the end, so a first start that is ended early keeps what it made. The Quest's driver keeps nothing itself; NVIDIA's does, so cold times need new bytes.
- The cache file is checked (vendor, device, driver, UUID, our pack's hash), written to a second name and renamed; test children read it and never write it.
- A pipeline asked for in play and not there: made next by one of the threads, before all others that wait, also when the warm list has it already; the draw left out meanwhile, one log line `PIPELINE MISSED ...`. A dispatch waits for its pipeline instead, and says the same: what is made only once (the palette's table) would never be made. Shader reload in developer builds: the pack tool runs again (it compiles what changed), `vk_pack_load` takes the new pack if no block changed, and the pipelines of what
  `vk_pack_changed` names are dropped.

## 6. Coordinates

| Thing | Rule |
|---|---|
| Depth | near 1, far 0, cleared to 0, GREATER_OR_EQUAL. Projection matrices as they are |
| Rows | an image's first row is the picture's bottom, in targets, textures, uploads, reads. The viewport has a positive height; `gl_FragCoord`, uv, `qvk_rect`, seat tiles, dynamic resolution's lower left part keep their numbers |
| Winding | GL's clockwise front is Vulkan's `COUNTER_CLOCKWISE` with a positive viewport (the two define the sign of a triangle's area oppositely), `CLOCKWISE` in a flipped pass |
| Flipped pass | the core uses a negative viewport height, mirrors viewports, scissors and clear rects, swaps the front face and sets `QVR_FLIPPED`; shaders use `QVR_FRAGCOORD` and `QVR_DFDY`, never the built-ins (the tool refuses them) |
| Which are flipped | every pass into a runtime's image: V8, the Quest's direct eye, the panel image of menus and loading (F5, C2). And `qvk_present`. Such an image is only ever drawn into: `qvk_image_write`, `qvk_copy`, `qvk_scale` and `qvk_mips` would leave GL's rows in it, upside down for the runtime, so the core refuses them. `qvk_window_image` is ours and not flipped |
| The runtime's rect | from the upper left: the drawn corner is put at (0, 0) of the image, so `imageRect` is (0, 0, w, h) whatever the scale |
| Cube faces | same faces and same rows as GL; drawing into one is not flipped (piece E7 compares each face) |
| Motion vectors | in GL's rows, as today, for TAA and NGX. SpaceWarp's images go to the runtime: motion's y sign and depth 0..1 are written for its Vulkan path, tested on the device |
| Clip planes | a plane that a draw doesn't name in `planes` writes distance 1 |

`XR_FB_composition_layer_image_layout`'s vertical flip bit isn't used: a negative viewport costs nothing, keeps LRZ, and the runtime's foveation lies right in a flipped image, since its map goes by the image's rows [m].

## 7. Memory, uploads, deletion, reads, queries, frames, threads

| Subject | Rule |
|---|---|
| Blocks | 64 MB (a tiler's 16), best fit; images and buffers in separate blocks; over 16 MB an allocation of its own; none over 1 GB. Kinds: GPU, upload (device local where there is such memory), readback (cached; staging too), tile (lazily allocated) |
| Targets | made at first use, freed when no view used them for 300 frames (`R_TrimTargets`; at once they would come and go with every flash of damage), sized to dynamic resolution's ceiling. **GL backed little of what was never drawn; Vulkan commits it all**, and ad_tears stands at 3.6-3.7 GB on the Quest where Android has closed the game at 3.85-3.99 [m]. Depth, multisampled colour and OIT targets that never leave a pass are tile memory. `qvk_memory_report` names every image |
| First contents | undefined. Developer builds fill new images with a loud colour, buffers with 0xCD: what shows it is a bug of ours, GL gave zeros |
| Upload ring | a chain of 8 MB chunks (a tiler's 2) a frame, mapped. Full: another chunk; nothing already handed out moves. Alignment is 256 for all |
| Image writes | staged in memory of their own, the CPU's cached kind (a map's 456 MB of textures are copied into it in 22 ms, into device local memory in 55: PC [m]), copied in the uploads stream; flushed by itself beyond 64 MB, so a map's load doesn't hold all textures twice. RGB8 is expanded, alpha 255 |
| Small writes | `qvk_image_write` and `qvk_buffer_write` copy into staging and note where it goes; the copy commands come when another call needs the stream, up to 32 rectangles or 64 ranges in one command, one barrier before them all and one behind. So many calls with a small rectangle each cost no more than one with a list, and qvk.h has no such call. A write that overlaps one of the same round ends it: the later one wins [m: a frame's only write 0.36 us instead of 2.9, a buffer's of 256 bytes 0.07 instead of 0.12, PC; 1.8 instead of 18 and 1.6 instead of 2.5, Quest 3] |
| Mip levels | the texture manager's own levels are made on the CPU by jobs, as now, so textures stay equal byte for byte; canvases and cubes use `qvk_mips` (linear blits) |
| Deleting | every destroy is deferred until the timeline passes the frame; in a load, with no frame ending and nothing recorded in the streams, until it passes the uploads flushed after it, so the old map's memory goes while the new one's comes. `GLMesh_*`, `TexMgr_Free*`, `RenderTarget::destroy` keep their callers |
| Reading | `qvk_read` submits what is recorded, waits, copies, converts, frees its buffer at once, and opens the pass again with load; ~30 test and debug places. The Quest's copies turn every 16-bit float that is no number into 7e00 [m]: a comparison allows for that. `qvk_read_later` for gate pictures and whatever runs in play: `qvk_read_map` lends the cached memory itself (a gate's picture is 33.5 MB), a job packs it, `qvk_read_free` gives it back |
| Queries | pools a frame, results two frames late, never waited for. A pass has a timestamp at its begin and end and nowhere else: on a tiler others mean nothing. Written at `BOTTOM_OF_PIPE`, never `ALL_COMMANDS`: behind a dispatch the Quest writes that one while the work still runs [m]. In a pass of two views each takes two queries, the first counts (lavapipe takes two behind such a pass as well: the pool keeps a spare place behind every timestamp); a statistics query's second place never comes on the Quest, so nobody waits for one [m]. Dynamic resolution reads the eyes' passes |
| Frames | 3 in flight. The timeline's value counts submits; `qvk_frame_end` opens the next frame and waits for the one three back. `glFinish`'s users read the value instead (mesh pools settle when it has passed) |
| Threads | recording, creation and destruction on the main thread. Jobs: pipelines, mips. The recorder writes its file on the main thread: the game stands still meanwhile. The present thread of frame generation and NGX's start-up job take `qvk_queue_lock`; so does every OpenXR call that may submit. Where family 0 has a second queue the window's presents use it |
| Device lost | any submit may say it: `VK_EXT_device_fault`'s report, the last 24 breadcrumbs, the open pass's name into the crash report, then the end. A caught crash inside a runtime counts as one |
| In the ring's place | `GL_Upload` -> `qvk_upload`, `GL_ReserveDeviceMemory` -> `qvk_gpu_space`, `gl_frameres_serial` -> `qvk_frame_number` |

Within a pass the core sends a pipeline, a push, an offset, a vertex buffer only when it differs. Between dispatches it puts one memory barrier, unless the caller says `apart`.

**What the small calls cost** `core_speed.py` says: each kind alone (`-vkselftest speed`), the calling thread's time and the whole process's, against what `core_speed.txt` keeps; a fifth more of a kind's calls fails, or half as much again of the whole. Whoever changes the core runs it, and with a good reason for more, `--keep`. The checker costs 30 to 45 ns of a PC draw, so a figure is compared with the reference under `-vknocheck`, which is as fast as a release build [m]. Timings want the fast cores (`-Affinity 65535`): Windows puts a hidden flat window's process on the slow ones, where code that calls no graphics takes 1.6 to 2 times as long [m].

## 8. Window, OpenXR, tests, ImGui, vendors

**Device.** The loader comes from SDL (`SDL_Vulkan_GetVkGetInstanceProcAddr`), no import library. Required, checked in one table with one clear message: Vulkan 1.3 on PC and Linux; on **every** Quest, and with `-vkmobile`, a device asked for as 1.1 with extensions by name (next paragraph). Both with synchronization2, timeline semaphore, host query reset, descriptor indexing (sampled images
update after bind, places written while frames that don't use them run, partially bound, dynamic and non-uniform index, runtimeDescriptorArray for the prelude's unsized tables), shaderStorageImageExtendedFormats, multiDrawIndirect, drawIndirectFirstInstance, shaderDrawParameters, multiview, independentBlend, depthClamp, fillModeNonSolid,
sampleRateShading, samplerAnisotropy, shaderClipDistance, geometryShader, fragment and vertex stores, scalarBlockLayout and uniformBufferStandardLayout; `VK_KHR_push_descriptor`, `VK_EXT_provoking_vertex`; 128 bytes of push constants,
in one stage 23 storage buffers, 8 storage images, 23 sampled images outside the table, 27 pushed descriptors, 8 dynamic uniform buffers, 3 sets (4 with a pack of own textures), and 108 components of a fragment shader's inputs (up to location 26, section 5). Both measured devices have all of it [r; the whole layout and 32 pushed descriptors m, on lavapipe too], the Quest Pro too [r from its driver; `hello`, `rules` and `mixed` pass there, m], with no more than 4 sets, 32 pushed and 128 bytes; AMD, Intel and Mesa are unmeasured. Optional: `viewport_index` (multiViewport and `VK_EXT_shader_viewport_index_layer`, asked for by name on 1.3 too; never on a Quest), the rest of `qvk_caps`, sample counts and pipeline statistics (both devices have them [r]). Choice of GPU: the runtime's, else discrete first, else `-gpu <n>`.

**A 1.1 device.** `VK_KHR_`: synchronization2, timeline_semaphore, create_renderpass2, depth_stencil_resolve, copy_commands2, uniform_buffer_standard_layout, push_descriptor; `VK_EXT_`: descriptor_indexing, scalar_block_layout, host_query_reset, extended_dynamic_state, extended_dynamic_state2, provoking_vertex. Instance and device (the runtime's too) are asked for as 1.1, whatever the driver could do: so a Quest 3 runs the Quest Pro's path every day. The code keeps the core names: there the loader takes a function's name + `KHR`, else + `EXT`, else the plain one (27 functions are newer than 1.1); on 1.3 the plain one. A required one that is missing is the clear message. Features and properties are asked for by each extension's own struct on both versions: `VkPhysicalDeviceVulkan11/12/13Features` don't exist for 1.1, and validation doesn't say so [m]. Whatever isn't in the table counts as missing: no maintenance4, no dynamic rendering, no `LOAD_OP_NONE`, no 64-bit format features. `STORE_OP_NONE` is needed wherever a pass only reads its depth, sampled or in the tile (any other store counts as a write [m]). A chain has one store for all its steps: the direct path's step 1 writes the depth, so there `DONT_CARE` is right [m]. NONE is core in 1.3; on the 1.1 device it is one row of the table, given by `VK_QCOM_render_pass_store_ops`, `VK_EXT_` or `VK_KHR_load_store_op_none` (the same value), one of them required. Optional rows there: the density map 1 and 2, its offset, `VK_QCOM_tile_properties`, `VK_EXT_device_fault`. A Quest doesn't ask for the shading rate: it may not be on beside the density map [r]. Nor does anyone switch on `multiviewPerViewViewports`: one viewport then no longer serves both eyes, and geometry costs up to x1.37 [m]. Only features that the table names are asked for, never all that there are.

**MSAA cutouts.** `alphaToOne` is optional. With it, alpha-to-coverage can smooth the edges of opaque cutouts while writing fully opaque samples. Without it, `VR_AlphaToCoverage` selects the ordinary alpha test for both the shader and the pipeline. MSAA and coverage-preserving mipmaps remain available. Use `-vknoalphatoone` to exercise this path on a device with the feature.

**Start order.** `VR_BeforeVideoInit` makes the OpenXR instance and system when VR may start, and gives the hooks: the runtime then makes instance and device (`XR_KHR_vulkan_enable2`). Without a headset at the start the device is
ours, with every extension that PC runtimes are known to ask for, and a later session uses `XR_KHR_vulkan_enable` on it. If the runtime names another GPU or a missing extension, the menu says: restart the game with the headset on.

**Who calls the core.** `gl_vidsdl.c` (A1's calls, C2's file): `qvk_init` once the window is there, `qvk_window_set` when its size or vsync changes, `qvk_frame_end` at the end of `VID_EndRendering`, `qvk_shutdown` before the window goes. `_Host_Frame` ends the frame itself after a screen update that drew nothing (undrawn tests, a load), so uploads and deferred deletions never pile up.
**An error inside a pass.** `Host_Error` and `Host_EndGame` jump over every `R_EndPass`. `Host_UnwindGame` (host.c) calls `R_AbortPasses` first, before anything prints; that calls `qvk_passes_abort`, which walks each open pass through its remaining steps and ends its queries and labels. `vr_openpass_test error`, then `vr_openpass_test`, checks it on whatever core there is.

**Eye images.** Today's values go into them as they are. **On Horizon `R8G8B8A8_UNORM`, not mutable**: it shows that as sRGB and keeps the image compressed; a mutable sRGB one, whose formats it can't be told, costs x1.12 to x1.16 [m: PROBES.md, 7.1]. That is this runtime's habit, others take UNORM for linear: on the PC `R8G8B8A8_SRGB` or `B8G8R8A8_SRGB`, mutable, drawn through a UNORM view, with plain RGBA8 as the second try. Asked for as colour attachments, and as input attachments where the runtime has an extension for it (section 3, step 3). Handed over and back in `COLOR_ATTACHMENT_OPTIMAL`. Release only after the submit that draws them.
**One swapchain of two layers** on the Quest and with `-vkmobile`, whatever `vr_stereo_single` says, and on the PC while it is on; else two swapchains. `acquireEyeImage` then gives the same image for both eyes, acquired by the first ask, released once both are drawn; the projection's views
name layers 0 and 1; an eye a pass draws into its own layer. Mock eyes are images of ours in the same two forms. For `vr_eyeshot` they are transfer sources as well where the runtime offers it (always: on the Quest asking for it costs nothing [m]), read after the submit and before the release.
Old swapchains live until the timeline passes. The PC acquires late (after the views' submit), the Quest first.

**Foveation.** Quest: `XR_FB_foveation_vulkan` gives a density map an image, of two layers for an image of both eyes, each with that eye's centre [m]. No foveation is a pass without a map: a map of ones costs x1.06. The images stay plain: subsampled ones gain 1 % in images of ours and 4 % in the runtime's at level high, and what the compositor pays for them isn't known; `XR_META_vulkan_swapchain_create_info` can ask for them. The driver takes one value for a whole bin, in steps: 1 and 0.75 are 1x1, 0.5 2x1, 0.39 2x2, 0.25 4x2, 0.125 and less 4x4; a map moved by its offset costs 0.37 ms [m]. Mock eyes on the Quest get a map of our own, with the runtime's rings when times are taken. PC: `VK_KHR_fragment_shading_rate` attachment where the device has it (texel size and 4x4 asked of it), any vendor; `QVK_FULL_RATE` keeps the pipeline's 1x1 against it. One field, `qvk_pass.rate`.

**Window.** Our own RGBA8 (HDR: RGBA16F) image, always there; `qvk_present` draws it flipped into the swapchain. `vid_vsync` 0 IMMEDIATE, else MAILBOX, 1 and more FIFO, negative FIFO_RELAXED; FIFO where there is no other. While a headset is up (asked at each present: a session comes and goes) vsync counts as 0, the acquire's timeout is 0, and at most `vr_mirror_hz` frames are shown.
A mode's change makes a new, black image at once; `glwidth` and `glheight` follow with the next frame: `VID_ReadPicture` cuts what lies beyond the edges. Until the frame's post pass the window's image holds the frame before: who reads in the middle of a frame reads `R_WindowTarget ()`.
Out of date, suboptimal, minimised, surface lost (Android takes the window away and gives it back): the frame goes on, the present is skipped, the swapchain made again. HDR is a colour space of the swapchain, on any vendor.

**Tests without a window.** `-novkwindow`: no surface, no swapchain, `qvk_window_image` stays, all tests and golden runs use it. `-vkdebug`: validation with synchronization checks, from `VK_ADD_LAYER_PATH` on Windows, the system's own layer on Linux, a layer packed into the development APK on the Quest (DECISIONS.md, 6) and named in the instance's create info: then it sees the OpenXR runtime's calls and images too. (Loaded by hand, as probe_base.cpp's `HeadsetLayer` does for programs without an app, it doesn't know the runtime's images, and the program crashes on them [m].) The log ends with `vk validation: N errors`,
and 0 is part of every check. The layer sees races between shaders only with `VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC=1`, never through the table or by address, and between two frames only until the program asks for the timeline's value [m]. So with `-vkdebug` the core asks for it only where it must wait, and one golden run a merge uses a PC pack made with `--textures own` (`-vkpack <file>`, developer builds): the layer can follow its blocks' textures, not the world's and models' indices out of records (M1). One message is counted apart and is no error: READ_AFTER_WRITE on the depth image of a step that writes the stencil while it reads the depth (section 3), matched by its id, pass and image. `-vkmobile`: the 1.1 device above on a PC, seen through the same table: rows, features and formats that no Quest or not every Quest has are hidden (rows of the table, not names: a PC gives NONE by EXT or KHR), limits cut to 4 sets, 32 pushed descriptors, 128 bytes; no viewport index, no dynamic blend, no DLSS or Reflex; the Quest's direct path. With `-vkdebug` it is part of every landing of the core. The first log line is `VK_DEVICE: ...`. fakexr gets a Vulkan twin. lavapipe in WSL runs every golden scene from the skeleton on.

**The checker** (`vk_check.c`, developer builds, always on; validation is for tests): samples an attachment of its own pass; samples what was dropped or never written; a write, or a later pass, copy or dispatch into an earlier stream, to the part of an image that a recorded draw reads (section 2); a dispatch or copy with that stream's pass open; a draw outside a pass
or without a view; a block of the wrong size; a storage buffer missing; an image of the wrong kind or number type in a block; a range of an ended frame; a submit that leaves a later stream behind; a write, copy or unflipped pass into a runtime's image; in a step that reads its own colour, a second draw that reads it; a ticket never freed; a density map written since the last submit; on the direct path, the draw that ends LRZ before the last opaque one (section 3's first two rules; draws that discard are no fault) and a second pass of the scene. Dropped images are filled with pink.

**The recorder** (`vk_record.c`): one frame's calls with their buffers and images into a file, and what the frame left: its pictures and what its shaders wrote into buffers. The replayer (`replay.py`) runs it over and over without the game, on the PC, lavapipe and in adb's shell on a headset, so the Quest's choices are compared on the real frames of the hub, a gib fight and ad_magna long before its port is done. What a pass is made of (density map, stores) and the form of texture index the replayer changes itself; what changes the calls (one pass or an eye a pass) is recorded once for each form.

**ImGui**: its draw lists through `qvk_draw` (layout GUI, one program, scissors): ~200 lines, no backend of theirs. **Tracy**: a Vulkan context from our own timestamps. **RenderDoc**: `F:/RenderDoc/renderdoc.json` by a run's `VK_ADD_IMPLICIT_LAYER_PATH` [b]; captures only, no replay in qrenderdoc.
**Reflex**: `VK_NV_low_latency2`, today's marker places. **DLSS**: the driver's `NVSDK_NGX_VULKAN_*` exports through our own ABI file; its extensions are asked for at device creation when the DLL is there; inputs are the engine's own images (`qvk_native_view`), wrapped in
`qvk_native_begin/end`. **Frame generation**: the same way, our present thread and pacing kept, on the second queue. All D3D12 code goes; the DXGI question for the screen's peak brightness stays.

## 12. Risks and open questions

| Risk | Earliest test | If it goes wrong |
|---|---|---|
| Q1 Chains of steps under a density map, D24_S8 in the tile | **Answered**: they work as one hardware pass; both steps x1.14 in images of ours, x1.04 to x1.22 in the runtime's, by the level of foveation (section 3) | |
| Q2 Specialised constants against `#if` on the Adreno | **Answered**: as good | |
| Q3 The texture table against bound samplers on the Adreno | Probed: x0.89 to x1.91, by the shader; array layers in one indirect call x0.80 to x0.98. On the Quest Pro no form is a trap: x0.76 to x1.02. The ported world and models in the replayed frames (G0) | array layers, or `--textures own`, set 3 (section 4) |
| Q4 One pass of two views with a density map against two passes | Probed: one pass is faster up to 150,000 triangles an eye; at 345,600 two are if the pass has one step (x0.95, with cheap shaders x0.77), one still is with three (x1.06). In the runtime's images at 38,400 one pass is never slower, with the map x1.03 to x1.47 faster. **Quest Pro**: one pass never loses in images of ours, up to 345,600; in the runtime's, one step, an eye a pass takes x0.92 to x0.97 at medium and x1.04 to x1.07 at high, three steps weren't measured: open. The replayed hub, gib fight and ad_magna (G0) | `vr_stereo_single 0` with the small depth pass between the eyes; a level that picks by the map |
| Q5 The flipped eye: the foveation's centre, with the runtime's images and one density map for both layers | **Answered**: no loss of speed or LRZ, the centre is right, each eye has its own; on the Quest Pro too, but its tiles put the left eye's fine part 0.09 of the width beside straight ahead | |
| Q6 RelaxedPrecision on the Quest | **Answered**: x0.90 to x0.98 on the Quest 3, nothing either way on the Quest Pro; the PC's pack stays without | |
| Q7 What switches LRZ off | **Answered**: section 3's list, the same on the Quest Pro (x1.77 to x1.80) | |
| Q8 Pipeline creation on the Quest | **Answered** for GL's texts (settings by `#if`): 24-27 s for 326 on 4 threads, 0.1 s from the cache file; Quest Pro 60 s and 0.2 s. With constants: B5's pack | |
| Q9 Pushed input attachments; reading and drawing one image; depth resolve by sample 0 with stencil; the push descriptor limit | **Answered** on the Quest 3: all work, the limit is 32 of which 27 are used | |
| Q10 Does Horizon OS offer `XR_KHR_swapchain_usage_input_attachment_bit`, does the image keep its compression with it, and does its density map serve a pass of both layers | **Answered** on the Quest 3 and the Quest Pro: not that one, but Meta's extension gives the usage; yes; yes | where both are missing: steps 1 and 2 into our tile image (section 3) |
| The core is late: ten agents wait | B1's and B2's self-tests, daily | B3 waits, not B2 |
| The move of the shader texts is not exact, or the rewriting changes a value | B4's identity check; B5's three proofs, before any owner starts; the owners' golden groups after | a text whose proof fails stays with the converter till its owner takes it |
| Memory on the Quest passes Android's limit | `qvk_memory_report` in G0, `dumpsys meminfo` in G2 | targets by use, smaller atlases |
| SteamVR, Virtual Desktop, Oculus with Vulkan | G1, one run each | the enable-1 path; the report says which layer |
| NGX's Vulkan start (`Init_ProjectID`'s arguments are in no header) | G4, first day | DLSS waits; TAA and FSR are there |
| Two days of `next` in ported files | M1's daily count | a rule on `next`, with the author's word |
| The Quest Pro's driver: others tell of a crash with density maps, white speckles from sample shading with MSAA, a wrong texture with a big shader. **None was seen in small cases of ours**, but the model shader's 18 forms in one submission never finish there, and a hung GPU takes the whole headset down till a restart [m: CAPS.md, PROBES_QUESTPRO.md, 8] | the ported game there (G0, G2); an eye with the density map before G2 | what is missing gets a row in section 8's table; until the ported game has run there: a switch without the density map, sample shading off on Quests |
| The probes' numbers are from a made-up scene, on a headset that nobody wears (the 1.1 device's times are the 1.3 one's within 0.5 %) | the replayed frames (G0), then quest_ab.py (G2) | the design's switches: passes, textures, steps |
| **Pushed descriptors are dear on the Adreno 650** (CPU, a draw): about 1.0 us a texture, 1.4 a storage buffer; 3 textures 3.0 to 3.3, where a set written on the spot costs 0.5 and a ready one 0.07 [m: PROBES_QUESTPRO.md, 6] | done on the Quest 3: in the layout of 27 a push is the dearer way there too (three buffers 1.25 us, one that changed 1.02, a set 0.70) | taken: set 2 is a set of ours on every Quest (decision 8) |
| **Big shaders are dear on the Adreno 650**: the world with all features takes x8.8 of the one without (Quest 3 x3.2) [m] | the ported world and models with level 2's settings (G0) | level 2 leaves more features out, by constants |
| After parity: a shading rate image instead of the density map on the Quest, x0.59 against x0.80 in the probe [m] | an eye with both looks for the author; never both in one device; the Quest 3 alone: the Quest Pro has no shading rate image [r] | the density map stays |
| AMD, Intel, Mesa | lavapipe from C1; players' reports of `VK_DEVICE:` and the missing-feature line | |

**Behaviour of today that the port meets.** Fixed on `next` under GL first, or copied as it is, never changed in passing: the sampler left on unit 6; block 2 overwritten by grass, moss and carved text for later AO readers; the reactive mark that ends at the first `once` or reverse-order draw (vr_gfx_gl.cpp:1904, 2300; copied: that draw is followed by `qvk_stencil_default(c, QVK_ST_OFF)`);
(medium precision picked by a shared bit was the fourth: mended on `next` on 2026-12-25). Work-arounds for the Adreno's GL compiler (split struct copies, no `centroid`, the retro block's odd guard) are tried again on the device by G2: neither kept nor dropped by faith.

**Questions for the author** (what is answered stands in DECISIONS.md). 3 Machines without the SDK (CI, Flatpak): glslang's source in the tree, or the finished pack beside the release? 4 May fixes for the three behaviours above, and
moves that make the port smaller (dispatches before the scene, effects split into gather and draw), land on `next` under GL now?

## 13. Rejected

| Idea | Why not |
|---|---|
| A layer that looks like GL (`glUniform`, bound units, a state cache) under unchanged callers | quick first picture, then every file ported again; passes stay broken where GL broke them; ~4000 lines thrown away |
| Porting under GL on `next` first, behind a neutral interface | weeks on a renderer that goes; `next` is played daily. Small moves are question 4 |
| Both renderers in one exe behind a switch | a file is native or it isn't; two forms of 60 files to keep equal |
| Dynamic rendering | no tile reads on the Quest 3; two pass systems instead of one |
| Shader objects, pipeline libraries | not on the Quest 3 |
| Descriptor buffers, buffer addresses everywhere | faster on paper; a GPU crash instead of a message; no measured need |
| A render graph that sorts passes by itself | the order is known and fixed; one function that says it is easier to read |
| Callers listing what a pass reads | the home state makes it needless |
| volk, VMA, ImGui's Vulkan backend | ~140 function pointers, ~500 lines, ~200 lines of our own; nothing to download, no second set of rules |
| Recording on several threads | 1000 draws are ~0.15 ms on the PC [m] |
| Compiling GLSL in the game | a compiler to ship, seconds at start, errors at the player's |
| spirv-opt on the pack | its `ssa-rewrite` crashes NVIDIA's compiler; the Quest's first start would gain 11 to 14 %, its pictures nothing [m] |
| D3D-style rows (first row on top) | every uv, scissor, tile and readback changes sign for nothing |
| Async compute, a transfer queue | little compute beside the eyes; nothing to overlap yet |
| 2x MSAA in the tile, ray queries, meshlets | new features, not parity |
| Keeping the D3D12 bridge for DLSS and HDR | Vulkan has both |
| Fill the hole with GL until a piece is ready (sharing images between GL and Vulkan) | neither ES nor every driver can; two frames' orders in one |
