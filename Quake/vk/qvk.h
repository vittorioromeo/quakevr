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
    QVK_IN_VERTEX = 16 /* vertex shaders sample it too: only then do its barriers hold them back */, QVK_TILE_READ = 32 /* a later step reads it in the tile (tile_reads) */, QVK_RATE = 64 /* a pass's `rate`: R8UI shading rate or RG8 density */,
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
bool       qvk_buffer_used_this_frame (qvk_buffer b);                                      // a pool already bound by a draw or dispatch must not be rewritten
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
    qvk_image   rate;                                          // foveation: density map or shading rate image (rate_image)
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
typedef enum { QVK_Q_TIME /* ns; then its begin on qvk_pass_times' clock */, QVK_Q_ANY, QVK_Q_SAMPLES, QVK_Q_STATS /* vertices, clipped primitives, fragments */ } qvk_query_kind;
qvk_query qvk_query_begin (qvk_cmd *c, qvk_query_kind k, const char *name);                  // begun and ended in one pass, or both outside
void      qvk_query_end (qvk_cmd *c, qvk_query q);
bool      qvk_query_done (qvk_query q, uint64_t out[4]);                                     // never waits
uint64_t  qvk_submission_idle (void); // measured queue gaps in ns in that same frame, excluding display acquisition
uint64_t  qvk_pass_times (void (*line) (void *ctx, const char *name, qvk_stream s, uint64_t from, uint64_t to), void *ctx); // every pass's two timestamps, in ns, of the newest frame that is done; its number
void      qvk_label_begin (qvk_cmd *c, const char *name);
void      qvk_label_end (qvk_cmd *c);
bool      qvk_label_disjoint_vertices (qvk_cmd *c, qvk_range r); // validation only. End with qvk_label_end if true. Indexed draws must write distinct vertices in r.
// ---- 11 device, window, settings
typedef void (*qvk_log_message) (unsigned type, unsigned id, unsigned severity, const char *name, const char *text);
typedef struct {
    void *window;                                              // SDL_Window *, NULL for tests
    bool vr, validate, mobile;                                 // -vkmobile: this PC as a Vulkan 1.1 device with Quest limits
    bool plain, fresh;                                         // safe mode: no optional extension that draws or presents, one queue; the pipelines' file not read
    qvk_log_message diagnostic;                                // optional diagnostic log, validation callbacks are serialised
} qvk_init_desc;
bool qvk_init (const qvk_init_desc *d);                                                      // false: said why, in a message box
void qvk_shutdown (void);
typedef struct { bool tiler /* -vkmobile too */, subsampled, dynamic_blend, viewport_index /* no Quest, nor -vkmobile */, foveation, multiview, hdr, second_queue; // KHR_fragment_shading_rate. Bits of the sample counts supported at each square rate.
    bool rg11_blit; // supports linear blits within packed R11G11B10F (mips, half-resolution effects)
    bool alpha_to_one; // covered samples of opaque cutouts can write alpha 1
    bool rate_image; // foveation is by a shading rate image of ours, not by a density map (a PC; -vkrates: a Quest 3 too)
    bool rate_storage; // PC gaze tracking can write the shading rate attachment directly from compute
    bool layered_rate; int rate_width, rate_height; uint32_t rate2, rate4;
    int max_samples, max_image; uint64_t memory; char name[64], driver[64]; } qvk_caps;
const qvk_caps *qvk_device (void);
bool qvk_quest_shaders (void); // the pack's platform (QVR_QUEST in GLSL). -vkmobile still runs the PC pack

// Output conversion at presentation. The usual window image stays SDR for captures.
// When the display format changes, refresh the request on the next display poll.
typedef enum { QVK_SDR, QVK_SCRGB, QVK_HDR10 } qvk_output;
typedef struct { qvk_image image; float paper, top, gamma, whiten, knee, white, peak, full; } qvk_hdr;
typedef struct { uint32_t ticket; int width, height; qvk_output output; } qvk_screen;
qvk_output qvk_window_available (void);
qvk_output qvk_window_output (void);
void       qvk_window_hdr (const qvk_hdr *source); // null clears the separate source
uint32_t   qvk_window_shown (void);
void       qvk_window_finish (void); // wait for outstanding presents at capture boundaries
uint32_t   qvk_window_chains (void);
void       qvk_window_lose (void); // simulate loss of the desktop surface
void       qvk_window_watch (bool enable);
qvk_screen qvk_window_take (void); // the watched present in RGBA32F. Call qvk_read_free when done.
typedef struct { int width, height, vsync; bool floating; qvk_output output; } qvk_window_mode;
void      qvk_window_set (const qvk_window_mode *m);
void      qvk_window_suspend (void); // outside passes, retire the hidden window and its swapchain until the next present
qvk_image qvk_window_image (void);                                                           // ours, GL's rows; kept: screenshots and the loading panel read it
bool      qvk_present (void);                                                                // true if queued for display, false if skipped
void      qvk_constants (uint32_t settings);                                                 // the "lite" word: specialisation constant 1 of every program
void      qvk_pipelines_warm_half_motion (const char *list, const char *group);
void      qvk_pipelines_warm (const char *list, const char *group, int samples);             // 0: all, else this MSAA level (compute at 1)
int       qvk_pipelines_left (void);
void      qvk_pipelines_stop (void);                                                               // the game is closing: none is begun any more
void      qvk_memory_report (void (*line) (void *ctx, const char *name, qvk_image image /* 0: a buffer */, uint64_t bytes /* 0: in the tile only, or a runtime's */, uint32_t frame), void *ctx);
#ifdef __cplusplus
}
#endif
