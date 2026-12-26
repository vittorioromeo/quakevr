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
    bool         oit, wants_distances, wants_opaque, wants_late_distances /* soft sprites wrote depth */; // filled by the gathers: which of the optional passes exist. A direct view's wants_* stay false
    float        viewproj[2][16], origin[2][3];                // one or two eyes, as QVK_VB_EYES has them
    float        frustum[4][4];                                // normal (inwards), distance: all culling, CPU and GPU; it holds both eyes. The PVS is both eyes', a back-face test asks both origins
    float        middle[3], axes[3][3];                        // the point between the eyes (of one: its origin); forward, right, up of the first eye. For sorting and for what is built to face the viewer
} r_view_t;

// An effect has up to three functions. NAME_Gather: CPU work, before the view's first pass: what is in sight, uploads, dispatches into QVK_BEFORE, what it
// wants (wants_*), its images and buffers into v->set; true: call the others. NAME_Between: copies and passes of its own, no scene pass open.
// NAME_Draw: draws into the open pass c. An effect never opens the scene's pass and leaves nothing behind but its own images.
// NAME_Between splits the pass right before NAME_Draw; when it reads only the distances it runs before V4 instead.
#define R_HOOKS_FRAME(H)   /* once a round, into BEFORE, all its views set up */ H(R_Uploads) H(VR_DecalBakes) H(VR_WoundBakes) H(VR_ShadowMaps) H(VR_EnvCubes) H(VR_RuntimeBrushes)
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
void VR_PostDraw (qvk_cmd *c, const r_view_t *v);              // V8: tone curve, grade, bloom, palette, dither, gamma in one draw
void VR_UiDraw (qvk_cmd *c, const r_view_t *v);                // over it: HUD, menus, text canvases
// r_openpass.c. Who opens a pass opens it here: gfx::, the 2D batch and other helpers draw into the pass begun last. They nest when their streams differ.
qvk_cmd *R_BeginPass (qvk_stream s, const qvk_pass *chain, int count, const r_view_t *v);
void     R_EndPass (qvk_cmd *c);
qvk_cmd *R_OpenPass (const r_view_t **v);                      // NULL: none is open
void     R_AbortPasses (void);                                 // Host_Error and Host_EndGame, which jump over the R_EndPass: all that are open end
#ifdef __cplusplus
}
#endif
