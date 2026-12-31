// Quake/r_passes.h -- what one view is, and the hooks that r_passes.c calls. Nobody else opens a scene pass.
#pragma once
#include "vk/qvk.h"
typedef enum { R_VIEW_FLAT, R_VIEW_EYE, R_VIEW_PORTAL, R_VIEW_SPECTATOR, R_VIEW_STILL /* a gate's picture, an env cube's face */ } r_viewkind_t;
#ifdef __cplusplus
// The player's cameras and the spectator can own a frame decision.
// Views rendered for another view (gates, stills) have their own projection.
constexpr bool R_IsRootView(r_viewkind_t kind)
{
    switch (kind)
    {
        case R_VIEW_FLAT:
        case R_VIEW_EYE:
        case R_VIEW_SPECTATOR: return true;
        case R_VIEW_PORTAL:
        case R_VIEW_STILL: return false;
    }
    return false;
}
static_assert(R_IsRootView(R_VIEW_FLAT) && R_IsRootView(R_VIEW_EYE) && R_IsRootView(R_VIEW_SPECTATOR));
static_assert(!R_IsRootView(R_VIEW_PORTAL) && !R_IsRootView(R_VIEW_STILL));
#endif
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
    float        eye_blend[4];                                  // captured before setting up the next eye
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
#define R_HOOKS_OPAQUE(H)  /* V1 */ H(VR_HiddenArea) H(VR_PortalMask) H(R_AliasNear) H(R_WorldPrepass) H(R_World) H(R_Alias) H(R_Sprites) H(R_Particles) H(VR_SceneOpaque)
#define R_HOOKS_SKY(H)     /* V1, then; on the direct path after R_HOOKS_LIQUID (section 3) */ H(R_Sky)
#define R_HOOKS_LIQUID(H)  /* V1, after the distances when foam reads them */ H(R_WaterOpaque)
#define R_HOOKS_OIT(H)     /* V4; without OIT the same, blended, at V5's start */ H(R_WaterTranslucent) H(R_AliasTranslucent) H(R_ParticlesTranslucent)
#define R_HOOKS_EFFECTS(H) /* V5, today's order. VR_SceneEffects: webs, soft sprites, texts, flashlight beam, rain; VR_SceneTranslucent: shaft glows, tracers, loot beams, hub ray, wisps, arcs, particles */ \
    H(VR_Haze) H(VR_BulletTrails) H(VR_SceneEffects) H(VR_SunVolume) H(VR_SceneTranslucent) H(VR_ArenaXray) H(R_ViewModel) H(R_DebugLines)
#define R_HOOKS_FINISH(H)  /* V6w, over the finished scene */ H(VR_Wash)
#define R_HOOKS_POST(H)    /* between passes, in this order */ H(VR_TemporalResolve) H(VR_Dlss) H(VR_Bloom)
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
enum { R_TARGET_MOTION = 1 /* TAA, DLSS */, R_TARGET_HALF_MOTION = 4, R_TARGET_TILE = 2 /* direct, with v->finish: the scene is a tile image of ours, step 3 alone writes the output */ };
void R_ViewTargets (r_view_t *v, r_targets_t *t, int width, int height, qvk_format color, uint32_t flags); // fills scene to motion, by eyes, samples, direct and output, which are set. width, height: the images' size, of which v->area is drawn
void R_FreeTargets (r_targets_t *t);                            // by their owner when the view goes, and when its feature does: Vulkan backs all of it
void R_TrimTargets (void);                                     // host.c, once a frame: frees the side targets, the window's and the cameras' of gl_rmain.c that no view used for 300 frames
void R_ReserveWorldViews (int count);
void R_DrawRound (r_view_t *views, int count);                 // one round's views and those through their gates: R_HOOKS_FRAME, then R_SetupView and R_DrawView for each
void R_SetupView (r_view_t *v);                                // gl_rmain.c: what is still kept in globals of the view that is drawn next (r_origin, r_viewleaf, r_framedata ...)
void R_ViewUploads (r_view_t *v, bool gathered);               // gl_rmain.c: its blocks and lights into v->set: the ranges before the gathers, the contents after them
void R_DrawPost (r_view_t *v, qvk_stream s, const qvk_rect *area /* of the output; NULL: all */); // V8: v->composite into v->output, layers from v->layer on. In QVK_EYES flipped, with the UI
void R_EyesBlock (r_view_t *v, qvk_image target);              // QVK_VB_EYES of v->set, for passes into an image of that size
void R_EyesBlockFlipped (r_view_t *v, qvk_image target, const qvk_rect *part); // flipped subimage: coordinates relative to the shown area
qvk_range R_QuadIndices (void);                                // 16-bit indices 0,1,2,0,2,3 for at least 1024 quads
qvk_image R_WindowTarget (void);                               // gl_rmain.c: where the window's 3D view ends and all 2D goes: "composite colors" when R_PostProcess is still to come, else the window's image. One layer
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
