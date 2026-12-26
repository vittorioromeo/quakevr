/*
Copyright (C) 2020-2026 Vittorio Romeo and Quake VR contributors

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
*/

// vr_api_render.h -- the renderer's hooks into the Quake VR module (see vr_api.h). These follow
// Ironwail's OpenGL renderer (its framebuffers, post-process pass, projection matrix, alias
// instancing and 2D canvas): another engine places equivalent calls in its own renderer, and
// the module's renderer-bound code (vr_stereo, vr_gfx_gl, vr_render, vr_panel's canvas) is
// what changes with it (docs/vr-port/PORTING.md). They are only called from the main thread.

#ifndef QVR_VR_API_RENDER_H
#define QVR_VR_API_RENDER_H

// The engine headers it uses (C and C++ alike: each has its own extern "C"; includes-3)
#include "q_defs.h"
#include "q_filefwd.h" // QVR (includes-8): FILE without <stdio.h>
#include "render.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "bspfile.h"
#include "modelgen.h"
#include "vk/qvk.h" // qvk_tex, qvk_image
struct r_view_s;    // (r_passes.h)

#include "vr_retro.h"    // QVR_RETRO_LUT_UNIT_* (VR_RetroBind)
#include "vr_gllimits.h" // VR_GLLimitsDecide, VR_GLLimitDefines, VR_GLFeatureOn (ssbo16)

// johnfitz's struct for passing lerp information to drawing functions (was r_alias.c's; aliaspool2: vr_aliasprep.cpp
// keeps the ones run ahead)
typedef struct
{
    short  pose1;
    short  pose2;
    float  blend;
    vec3_t origin;
    vec3_t angles;
} lerpdata_t;

#ifdef __cplusplus
extern "C"
{
#endif

    struct entity_s;
    struct qmodel_s;

    // Stereo rendering (gl_screen.c, gl_rmain.c).
    int VR_PortalDrawing(void);      // the offscreen pass requires a composite target in every camera mode
    int VR_PortalHideTeleport(void); // in a view through a teleporter, its teleport faces left out (vr_portals_recursion 0)
    void VR_RenderPortalForView(void); // V_RenderView: this camera and its entities are ready
    int  VR_RenderView(void);          // SCR_UpdateScreen: nonzero if it rendered the eyes
    void VR_WindowViewBegin(
        void); // SCR_UpdateScreen: around the flat screen's V_RenderView (the models' set-up shared with the shadow pass)
    void VR_WindowViewEnd(void);
    int  VR_RenderingEye(void); // forces the post-process path while rendering an eye
    int  VR_DebugGLState(
        void); // GL_BindNative, SCR_UpdateScreen: nonzero to check the bind cache and clip rectangle against GL (vr_debug_glstate)
    qvk_image VR_PostProcessTarget(void); // GL_PostProcess: the image it writes (0: the window's, or the eyes' resample target)
    void VR_OverrideProjection(float matrix[16]); // R_SetFrustum: the eye's asymmetric projection
    void VR_GLProbeUpload(const char* what,
                          unsigned    buffer,
                          size_t      offset,
                          const void* data,
                          size_t      size); // vr_gl_probe: the upload read back, compared
    void VR_GLProbeBuffer(const char* what, unsigned buffer, size_t offset, size_t size); // vr_gl_probe: a GPU-written buffer read back
    void VR_GLProbeState(const char* where); // vr_gl_probe: the GL state at a draw, its program validated
    void VR_GLProbeSceneEnd(
        unsigned vbo,
        unsigned ibo,
        int      stride,
        int indices); // R_RenderScene, its last draws: vr_gl_probe 3's red where nothing drew, 4/5's world in green
    void VR_DebugAliasBatchesBegin(void); // R_DrawEntitiesOnList's opaque pass: its alias batches numbered from 0 (questperf2)
    int VR_DebugAliasBatchDrawn(int* probe);           // R_FlushAliasInstances: this opaque batch is drawn
                                                       // (vr_debug_alias_first/_count); *probe: the LRZ probe after it
    int VR_DebugAliasLrz(void);                        // R_FlushAliasInstances: vr_debug_alias_lrz's bits (questperf2)
    int VR_DebugArmourBatch(const struct entity_s* e); // ... vr_debug_armour on this batch: -1 not drawn, else
                                                       // vr_debug_alias_lrz bits added (questspikes5)
    int VR_GLSampleShading(void); // GL_SampleShading: GL_SAMPLE_SHADING may be on (vr_gl_sample_shading)
    // shootlights2: the brush models drawn this frame (their entities): where each is, for the broken lamps on a door,
    // a lift or a rising pillar to move with it (vr_shootlights_client.cpp).
    void VR_ShootlightsBrushEntities(struct entity_s** ents, int count);
    void VR_LrzProbe(int point); // R_RenderScene: vr_debug_lrz_probe's quads at this point of an eye's scene (Debug > Profiling)
    void VR_DrawHiddenArea(void); // R_RenderScene, after R_Clear: the lenses' hidden area at the near plane (vr_visibility_mask)
    // Single-pass stereo (vr_stereo_single.cpp, docs/vr-port/STEREO.md).
    int  VR_StereoSinglePhase(void);       // 1 the multiview pass (both eyes), 2 an eye's own view after it, 0 neither
    void VR_DebugViewTrace(int multiview); // R_RenderView, R_RenderStereoSingle: vr_debug_views (vr_viewtrace.cpp)
    struct mplane_s;
    void VR_StereoSingleFrustum(struct mplane_s* frustum); // R_SetFrustum, the multiview pass: frustum[4] made to hold both eyes'
    void VR_StereoSingleEyeOrigin(int eye, float out[3]);                     // the multiview pass: an eye's position
    void VR_StereoSingleEyeMatrices(int eye, float proj[16], float view[16]); // ... an eye's projection and view matrices
    qvk_tex VR_StereoSingleClusterTexture(void); // R_PushDlights, the multiview pass: the right eye's light clusters (image unit 1)
    qvk_tex VR_StereoSingleEyeClusters(
        qvk_tex usual); // ... an eye's own view after it: its clusters made there (the right's own image, else `usual`)
    void VR_StereoSingleBeginScene(void); // R_RenderStereoSingle: the arrays cleared, the hidden areas, the views'
                                          // block; the multiview targets left bound
    void VR_StereoSingleEndScene(void);
    void VR_StereoSingleEyeTargets(
        void); // R_SetupGL, an eye's own view after the pass: framebufs with its layer's views as its scene target
    int VR_StereoSingleSceneBegun(
        void); // R_RenderScene, an eye's own view after the pass: its layer begun there (nonzero: no clear)
    int VR_StereoSingleTakesAlias(const struct entity_s* e); // drawn in the multiview pass, not per eye
    int VR_StereoSingleTakesBrush(void); // the opaque world and brush models: drawn in the multiview pass
    int VR_StereoSingleViewReady(void); // V_RenderView: this eye's V_SetupView already done (before the pass): not again
    void VR_DrawSceneOpaque(void);      // R_RenderScene, after the opaque entities
    void VR_GrassImpulse(const vec3_t pos,
                         float        radius,
                         float        strength); // cl_tent.c: radial blast/impact shockwave on grass (vr_grass.cpp)
    void VR_GrassBurn(const vec3_t pos, float scale); // cl_tent.c: an explosion burns the grass under it (vr_grassburn.cpp)
    void VR_AmbWebsHit(const vec3_t pos, float radius, qboolean burn); // cl_tent.c: an explosion burns the cobwebs near
                                                                       // it, a shot's impact tears one (vr_amb_webs.cpp)
    void VR_AmbWebsShot(const vec3_t from, const vec3_t to); // cl_tent.c: a beam's line tears the cobwebs it crosses
    void VR_MossBurn(const vec3_t pos,
                     float        scale); // cl_tent.c: an explosion burns the hanging moss near it (vr_amb_moss.cpp)
    void VR_TreeBoughsBurn(const vec3_t pos,
                           float        scale); // cl_tent.c: ... and sets the trees' boughs alight (vr_treeboughs.cpp)
    void VR_WaterView(int contents, int* waterwarp); // R_SetupView, after r_waterwarp: the liquids' look this view (the
                                                     // eye in `contents`); may turn the warp off
    void VR_DetailView(void); // R_SetupView: the detail textures' settings this view (frame data), their array on unit 12 (vr_detail.cpp)
    struct texture_s;
    void VR_DetailCall(const struct texture_s* t,
                       float out[4]); // R_AddBModelCall: a texture's detail (s and t scales, strength, layer; zero: none)
    struct gltexture_s;
    void VR_WorldArraysNewMap(
        void); // GL_BuildBModelMarkBuffers: the world's textures in arrays (vr_worldarrays.cpp), made at the next batch
    void VR_WorldArraysClear(void);                            // GL_DeleteBModelBuffers
    void VR_WorldArraysTexture(const struct gltexture_s* glt); // textweaks: its texels changed in place: copied again
    int  VR_WorldArraysBegin(
        void); // R_ResetBModelCalls: made (again) when wanted; nonzero: in use (the bound path, vr_world_texarrays)
    int  VR_WorldArraysLookup(const struct texture_s*   t,
                              struct gltexture_s* const maps[4],
                              int*                      layer); // R_AddBModelCall: its set (-1: none) and layer
    void VR_WorldArraysBind(int set); // R_FlushBModelCalls: a set's four arrays on units 0, 1, 3, 11
    void VR_WorldArraysCount(int manydraws, int callsinmany, int alone, int bound); // ... its draws (vr_world_texarrays_report)
    void  VR_WorldArraysFlush(int gathered); // ... a flush, and whether it ran the gather's compute (the same report)
    float VR_LightstyleLevel(int   style,
                             int   step,
                             int   next,
                             float frac,
                             float level); // R_AnimateLight: a style's level ('a' 0 .. 'z' 25) this frame, softened in
                                           // VR (vr_lightstyle.cpp, vr_lightstyle_comfort)
    void VR_LightstyleFrame(void);         // R_AnimateLight, after every style: vr_lightstyle_rate's probe
    void VR_RetroUpload(void); // R_UploadFrameData: retro textures' settings (vr_retro.cpp), uniform block 3
    void VR_RetroBind(int unit); // a world or model draw, program in use: the palette's table on that unit (vr_retro.h's QVR_RETRO_LUT_UNIT_*)
    void VR_RetroCall(struct entity_s*        e,
                      const struct texture_s* t,
                      float out[4]); // R_AddBModelCall: a texture's Quake size and the set for it on entity e (0: the instance's)
    int VR_RetroTexturePlain(const struct texture_s* t); // R_BModelCallCache: nonzero when VR_RetroCall gives t no set on any entity
    void VR_DecalsFrame(float clock[4]);   // R_SetupView: the decals on the world (vr_decals.cpp): their buffers made
                                           // again if they came or went; the shader's clock (DecalClock)
    void VR_DecalCarveFrame(float out[4]); // R_SetupView: the carved decals' settings (DecalCarve: depth and rim
                                           // multipliers, steps, fade distance; x 0: off)
    float VR_BloodReliefFrame(void); // R_SetupView: how much blood follows the textures' relief (BloodInfo.y, 0 off)
    void  VR_BloodSheenFrame(float out[4]); // R_SetupView: wet/glossy blood decal sheen (BloodSheen: min, max, dry, on)
    void  VR_BindDecals(void);     // R_DrawBrushModels_Real: their buffers (3, 4) and atlas (unit 14) for the world's
                                   // shader; the permanent decals' table (10) and atlas (unit 18)
    void VR_GeomodBoxesBind(void); // R_DrawBrushModels_Real: the carved world's boxes (vr/vr_geomod_draw.cpp): their
                                   // buffer on binding 11 (uploaded when they change), the solid world's shader
                                   // discarding the world's own fragments inside them
    int VR_GeomodBoxesCount(void); // ... how many there are (r_world.c: the pre-pass's program, while any are)
    // ... 1 in the first frame a world is drawn while the destructible world is on (`world`: cl.worldmodel, `frame`:
    // r_framecount): the pre-pass draws with the holes' program there, behind the loading screen, not first at the
    // first crater (a program's first draw: ~12 ms of the PC's driver; grassblast)
    int VR_GeomodHolesWarm(const void* world, int frame);
    // R_InitBModelInstance: a static brush entity whose faces give way inside the boxes as the world's own do
    // (geomodents: its brushes promoted there; retro.w 2, QVR_CF_WORLD_STATIC); 0 while there are none.
    int VR_GeomodCarvedBModel(const struct entity_s* e);
    // R_ChooseVis: the view's PVS (null: its leaf is solid) opened through the carved world's boxes
    // (vr_geomod_vis.cpp); null: the all-visible one.
    const unsigned char* VR_GeomodViewVis(const unsigned char* vis, const float* org, const struct qmodel_s* world);
    void                 VR_PermDecalsLayout(
        void); // GL_BuildBModelVertexBuffer: the world's faces laid out for the permanent decals' layer (vr_permdecals.cpp)
    void VR_PermDecalsVertex(const struct qmodel_s* m,
                             int                    surface,
                             const float*           pos,
                             float out[4]); // ... a vertex's coordinates in it (glvert_t.grime; zero: none)
    void VR_WorldMarkedSurfaces(unsigned* bits, int words); // R_WorldMarkSplit: the map's faces with a mark on them
                                                            // this frame (live or baked), a bit each, into bits
    int VR_WorldModelMarked(const qmodel_t* m); // R_BModelMarked: nonzero: a baked mark on a face of the map's brush model m
    int VR_PermDecalsOn(void); // R_DrawBrushModels_Real: the layer read (attribute 6 enabled in the solid pass)
    void VR_PermDecalsFrame(float out[4]); // R_SetupView: the layer's settings (PermDecals), after VR_DecalsFrame baked what settled
    struct entity_s;
    void VR_BModelMatrix(struct entity_s* ent, float mat[16]); // r_world.c: a brush entity's matrix as drawn (R_BModelMatrix)
    void  VR_RetroInstance(struct entity_s* e, float out[4]); // R_InitBModelInstance: an entity's set (x; 0 none)
    void  VR_RetroSprite(const struct entity_s*       e,
                         const struct mspriteframe_s* frame,
                         int                          showtris,
                         float out[4]); // R_FlushSpriteInstances: the batch's set, its texture's Quake size; bound
    float VR_RetroParticles(void);      // R_DrawParticles_Real: the Particles set for Quake's particles (0 none); bound
    void  VR_RetroAlias(const struct entity_s* e,
                        const void*            aliashdr,
                        int                    standard,
                        float                  out[4],
                        float part[4]); // VR_AliasInstance: its set, its skin's Quake size; your body's parts by bone
    void  VR_WaterFog(float fog[4], float skyfog[4]); // Fog_SetupFrame: an eye's fog in a liquid (vr_water.cpp)
    void VR_PostProcessView(void); // GL_PostProcess, program in use: the view's drawn size and its targets' map (PostView, SceneMap)
    typedef struct // a draw of the post pass: postprocess.glsl's Water fields, and where it draws (GL's rows)
    {
        float params[4], proj[4], tile[4], fwd[3], left[3], up[3];
        int   scissor[4];
    } vr_postwater_t;
    int VR_PostWater(vr_postwater_t* out); // VR_PostDraw, of the window: its underwater wobble and blur; how many
                                           // draws, at most MAX_SPLITSEATS + 1 (splitscreen: a seat's tile each)
    void VR_WaterSeatDrawn(int seat); // SCR_DrawSeatPass after a seat's view: its warp kept for its tile's post-process
    void VR_WaterUiMaskFrame(int seats); // SCR_UpdateScreen before the views (seats: the views drawn): whether this
                                         // frame's 2D layers keep their coverage in alpha
    void VR_WaterUiTestFrame(void);      // VR_FrameDrawn: vr_water_ui_test
    void VR_WaterUiMaskBegin(
        int clear); // after GL_Set2D: flat under water, the 2D layer's coverage kept in alpha (clear: the viewport's first)
    void VR_WaterUiMaskEnd(void); // SCR_UpdateScreen after the 2D layer
    int  VR_WaterUiMaskOn(void);  // VR_CanvasBlend: the 2D layer is drawing its coverage
    int VR_WaterPostProcess(void); // GL_NeedsPostprocess: a flat screen's view under water needs the post-process (its wobble)
    int VR_MapLiquidAlpha(
        void); // R_UpdateLiquidAlpha: nonzero if a map's own liquid alphas (worldspawn) win over the settings (vr_map_liquid_alpha)
    qvk_tex VR_WaterSceneDepth(
        int translucent); // liquids drawn: how far the opaque scene is, to refract by and for the foam (0: none)
    void VR_WaterMarkVis(
        const unsigned char* vis); // R_MarkSurfaces: the geometric waves' mesh faces seen this view (vis: the PVS, null all)
    int VR_WaterMeshActive(void); // R_DrawBrushModels_Water: nonzero to draw the world's liquids from that mesh
    int VR_WaterMeshRanges(
        int              texnum,
        const unsigned** ranges,
        const float**    zOffsets); // ... its (first index, count) pairs and per-range Z offsets for a world texture
    void VR_WaterMeshBind(void); // ... binds its buffers, attributes 0-4 (4: the swells' pin, the foam's distance to the shore)
    void VR_DrawHeatHaze(void);         // R_RenderScene, after the translucent pass: heat haze (vr_haze.cpp)
    void VR_DrawSceneTranslucent(void); // R_RenderScene, after the translucent pass (particles, blended 3D text)
    void VR_DrawArenaXray(
        void); // R_RenderScene, after that: a Survival Arena wave's last foes outlined through walls (vr_arenaxray.cpp)
    float VR_ArenaXrayGlow(
        const struct entity_s* e); // R_DrawAliasModel_Real (its outline pass): the glow it is drawn with (vr_arenaxray.cpp)
    int VR_SoftSprites(void); // R_DrawSpriteModels: nonzero to leave the sprites to VR_DrawSceneTranslucent, soft (R_DrawSpriteModelsSoft)
    float VR_SoftSpriteFade(float radius); // ... how close in front of the scene a sprite of that radius fades out

    // The 2D layer (gl_screen.c, gl_vidsdl.c): drawn to a canvas shown in the headset.
    void VR_Begin2D(void); // SCR_UpdateScreen, before GL_Set2D
    void VR_End2D(void (*windowHud)(
        void)); // SCR_UpdateScreen, after Draw_Flush: windowHud draws the HUD on the window, under the canvas
    void VR_FlatSeatPanels(
        void); // flatscreen play: the current seat's toolgun panel and holster menu over the window (VR_End2D; a seat's tile pass)
    int VR_SbarInCanvas(void); // SCR_DrawSbar: 1 to draw the HUD as usual, 0 to leave it to VR_End2D's windowHud, 2
                               // both (the canvas's a classic status bar, for a hand)
    int VR_CanvasBlend(void);  // GL_SetStateEx, alpha blending: nonzero if it set the blend
    int VR_CanvasPixels(int* width,
                        int* height); // GL_Set2D, Draw_SetClipRect: nonzero while the 2D pass draws into the headset's
                                      // canvas, its size in pixels (vr_menu_resolution: not the window's)
    int VR_ConsoleZone(
        float* x,
        float* y,
        float* w,
        float* h); // Draw_GetCanvasTransform CANVAS_CONSOLE, VID_RecalcConsoleSize, Con_HeightFraction: nonzero in the
                   // headset, the menus' central zone (320 x vr_menu_height, rows spaced out) in canvas units
    int   VR_MenuPreview(void);
    float VR_MenuPreviewShift(float scale);
    int   VR_MenuSideFocus(void);
    int VR_MenuCanvas(float* scalex,
                      float* scaley); // Draw_GetCanvasTransform, CANVAS_MENU: nonzero to use these scales (the VR menu
                                      // style: y scaled more to space the rows out, characters and pictures keeping their size)

    // Entities (gl_rmain.c, r_alias.c, r_world.c).
    int VR_HideViewModel(void);                    // R_IsViewModelVisible: VR draws its own weapons
    int VR_IsViewEntity(const struct entity_s* e); // gets the view model's minimum light
    // The view entities' parts (gl_rmain.c R_DrawAliasModelsZoned: a GPU zone each in profiling builds): the hands (the
    // gloves are their own and the body's shading, not models of their own), the body (its pauldrons), what the hands hold
    // (the guns and their parts, buttons, muzzle flashes), the holsters and what is in them, what is worn (the gadget, the
    // flashlight, the pouches), the weapons lying about's parts, the body's mirror image, the rest (the grunts' flashes).
    enum
    {
        VR_DRAW_HANDS,
        VR_DRAW_BODY,
        VR_DRAW_HELD,
        VR_DRAW_HOLSTERED,
        VR_DRAW_WORN,
        VR_DRAW_LYING,
        VR_DRAW_MIRROR,
        VR_DRAW_OTHER,
        VR_DRAW_GROUPS
    };
    int VR_ViewEntityGroup(const struct entity_s* e);   // -1: not a view entity
    int VR_AliasEyeShareable(const struct entity_s* e); // eyerepeat: its instance data the same in both eyes (r_alias.c)
    int VR_AliasMirrored(const struct entity_s* e);     // mirrored instances batch and cull separately
    int VR_AliasTwoSided(const struct entity_s* e); // drawn from both sides: the armour's joint leather (vr_agarmor_bridge.cpp;
                                                    // its sheet laps where the plates' rows cross)
    int VR_AliasNearEye(
        const struct entity_s* e,
        const float            matrix[16],
        const void*            aliashdr,
        const float (*eyes)[3],
        int numeyes); // R_DrawAliasModel: a held item at the eyes: 1 depth clamp, 2 both sides (vr_nearclip_held)
    void VR_AliasPreTransform(const struct entity_s* e, float matrix[16]);  // after R_EntityMatrix
    void VR_AliasPostTransform(const struct entity_s* e, float matrix[16]); // after the model scale
    void VR_BrushTransform(const struct entity_s* e, float matrix[16]); // brush entities: the networked scale and offset
    int VR_BrushOffsetBounds(const struct entity_s* e,
                             float                  mins[3],
                             float maxs[3]); // a brush drawn off its origin (model_offset): R_GetEntityBounds' (0: none)
    float VR_EntityScale(
        const struct entity_s* e); // ENTSCALE_DECODE(e->scale) times a prop's Size (Held Object Offsets): its bounds as drawn
    int VR_AliasZeroBlend(const struct entity_s* e, const void* aliashdr, int totalverts); // instance padding
    // Temporal anti-aliasing (vr_temporal.cpp, docs/vr-port/TEMPORAL.md)
    void VR_TemporalProjection(float proj[16], const float view[16]); // R_SetFrustum: the eye's jitter and motion block
    void VR_TemporalAliasMotion(const struct entity_s* e, int totalverts, int standard, int out[4]); // its vertex slots
    void VR_TemporalBrushPrev(const struct entity_s* e, const float world[12], float prev[12]); // its previous matrix
    void VR_TemporalMotionWrites(int on); // the following draws write the motion target (the eye's scene bound)
    void VR_TemporalReactive(int on);     // the following draws mark their pixels reactive (stencil bit 4)
    void VR_TemporalResolve(qvk_tex color, qvk_tex depth); // R_RenderView: after the scene
    // SCR_UpdateScreen: seat `seat`'s V_RenderView in the window, with flat-screen play's TAA (vr_flat_taa) around it
    // and its reflections' cubes brought up to date first (drawn in this frame if it is its `turn`: one tile's a frame)
    void VR_FlatRenderView(int seat, int turn);
    int VR_FlatTaaActive(void); // GL_NeedsSceneEffects: 1 while the window's view is drawn under it (the scene in its own target)
    void VR_DebugAliasPose(const struct entity_s* e,
                           const void*            aliashdr,
                           int                    pose1,
                           int                    pose2,
                           float                  blend,
                           const float            matrix[16]); // vr_debug_pose_check (vr_posecheck.cpp)
    // The alias instance's Quake VR data, after Ironwail's (r_alias.c's aliasinstance_t; the shaders' InstanceData).
    typedef struct vraliasinstance_s
    {
        float lightdir[4]; // the direction it is shaded from (vr_modellight.cpp)
        float glow[4]; // the force grab glow (vr_fgfx.cpp), the shading on a par with the world and bumps, the sights' glow, the parallax depth
        float ambient[6][4]; // the light around it, +X -X +Y -Y +Z -Z (vr_ambient.cpp); a morph in .w (vr_render.cpp)
        float surface[4];    // rim light, reflections' strength and blur (vr_envmap.cpp)
        float ao[4]; // dynamic ambient occlusion: its own group, its per-vertex occlusion's strength (vr_ao.cpp); z the normal map's strength
        float wound[4];     // its wound mask (vr_wounds.cpp): layer + 1 (0 none), its size in texels, the time
        float woundside[4]; // its right side's bones (your body's mask is one a side; bits 0..23, 24..47 as whole
                            // numbers), the side painted + 1 (0 all), the blood's opacity
        float retro[4]; // retro textures (vr_retro.cpp): its set (0 none), its skin's Quake size (0: the texture's own)
        float portalclip[4]; // plane keeping this room
        float retropart[4]; // your body's parts by bone (vr_retro.cpp bodyParts): xy the low bits, zw the high bits of each bone's part
        int smooth[4]; // r_lerpmodels 3 (vr_animsmooth.cpp): the first and fourth poses (times the vertex count), 1 +
                       // its bones' first row in the swing buffer (0 none), 1 on (2 + its hit reaction's kicked bones' first row: vr_hitreact.cpp)
        float smoothw[4]; // ... the four poses' weights
        float skintint[4]; // bare forearms' ends tinted to the hand's skin (vr_view.cpp skinTint): rgb times the skin, w how much
        float skintintrange[4]; // ... where in the skin: below u x, from v y (none) to z (all), below v w
        float skintone[4];      // skin-only tone: rgb multiplier, w enabled
        float hotblade[4]; // an incandescent blade's glow on its blade only: a plane in the pose's space, xyz . pose +
                           // w from 0 at its root to 1 (vr_hotblade.cpp; zero: all of it)
        float glove[4]; // gloves (vr_view.cpp gloveLook): the leather's rgb, w the skin mask's channel (1 fingerless G, 2 full B; 0 none)
        float glovecuff[4]; // ... a bare forearm's cuff in the body's skin: below u x, from v y, its hem to v z, below v w (zero: none)
        float dent[4]; // flesh dents (vr_dents.cpp): its rows' first in the dent buffer, their count (0 none), xy of its pose's origin in units
        float dentscale[4];  // ... its pose to units: xyz the scale, w z of the origin
        float gloveshell[4]; // a glove's shell (vr_handrig.cpp gloveShells, vr_glove_thickness): its thickness in the
                             // model's units (0: none drawn); [1] its painted leather's relief's strength (vr_glove_relief;
                             // 0 none); [2] the wet coat's strength (VR_AliasWetCoat; 0 dry), [3] 1: all of it wet (else where its wound mask is)
        float stump[4]; // a ragdoll's stumps (vr_ragdoll.cpp stumpLook; the shaders' StumpFlesh): its cut bones (bits
                        // 0..23, as a whole number; 0 none), how far round their joints the cut's flesh reaches (units)
        float nails[4]; // painted nails (vr_view.cpp nailLook; the shaders' Nails): the polish's rgb, w 1 + its gloss (0 none)
        float barrel[4]; // a hot gun barrel's glow (vr_hotblade.cpp barrelInstance; the shaders' Barrel): 1 + its
                         // mask's place in BarrelMasks (1 + first word; 1 alone: no mask; 0: not a barrel), its ramp
                         // along the rest pose's x (x * [1] + [2]), [3] 1: the mask shown flat (painted)
        float recolor[4][4]; // an armed humanoid's recolour by its weapon (vr_humlook.cpp instanceRows; the shaders' Recolor):
                             // the clothes' and the pack's colours, their lightness and tint, the mask ([3][0] 0: none)
        float elite[4]; // the elite marker (vr_humlook.cpp eliteGlow, vr_elite_glow; the shaders' Elite, in ModelRimReflect):
                        // its glow's rgb times its strength, w its rim power in halves (whole part) and half its fill (fraction; zero: none)
    } vraliasinstance_t;
    int VR_AliasPlainNeeds(const vraliasinstance_t* vr); // r_alias.c: the per-model features an instance turns on
                                                         // (vr_gl_alias_plain_mask's bits; vr_render.cpp)
    int VR_AliasPlainUse(int needs); // r_alias.c: a batch needing `needs` drawn by glprogs.alias_plain (vr_gl_alias_plain)
    int VR_AliasGoreUse(int needs); // r_alias.c: ... else by glprogs.alias_gore (vr_gl_alias_gore: needing only what it keeps)
    int VR_AliasSkinUse(int needs); // r_alias.c: ... else by glprogs.alias_skin (vr_gl_alias_skin: the same, skin tone kept too)
    int VR_AliasLeanWanted(
        void); // gl_shaders.c: the lean form asked for (vr_models_lean with the plain forms on: GL_AliasFormAvailable)
    int VR_AliasLeanUse(const entity_t* e,
                        int needs); // r_alias.c: an opaque batch drawn by glprogs.alias_lean (vr_models_lean; questspikes3)
    int VR_AliasLeanVertexLight(void); // r_alias.c: ALIASVAR_LEANVLIGHT: its light at the vertices (vr_models_lean 2, a probe), else 0
    int VR_AliasBodyFlat(const entity_t* e); // r_alias.c: your body's (or gore's) dynamic lights added flat on the CPU
                                             // (vr_gl_alias_body 2: its usual form, BatchDlightsFlat)
    void VR_AliasDent(const struct entity_s* e,
                      const void*            aliashdr,
                      float                  dent[4],
                      float                  scale[4]); // instance: its flesh dents (vr_dents.cpp)
    // What the alias shaders read beside the instances (0: none yet), given to each of their draws by r_alias.c
    qvk_range VR_BarrelMaskWords(void); // storage 15: the hot barrels' triangle masks (vr_barrelmask.cpp)
    qvk_range VR_HumlookWords(void);    // storage 4: the armed humanoids' recolour masks (vr_humlook.cpp)
    qvk_range VR_DentRows(void); // storage 12: the flesh dents' rows, the changed ones written first (vr_dents.cpp)
    qvk_range VR_AoBlock(const struct r_view_s* v); // QVK_VB_OWN of the scene: the moving occluders (vr_ao.cpp)
    struct gltexture_s* VR_AliasSkinMask(const struct entity_s* e);
    void                VR_PrecacheSkinMasks(void);
    void VR_PrewarmSkinMasks(void); // the load's prewarm: the masks' and glove layers' textures, before any view entity
    // R_FlushAliasInstances' surfaces in their order: a jointed hand's glove shell first (vr_handrig.cpp gloveShells:
    // the one vr_gloves wears, if any; over the hand, it hides its pixels before they are shaded), then the hand; the
    // other models' as they are.
    void* VR_AliasSurfaceFirst(const struct entity_s* e, void* mainhdr); // (aliashdr_t)
    void* VR_AliasSurfaceNext(const struct entity_s* e, void* mainhdr, void* hdr);
    // The gloves' painted leather for a hand (vr_glove_paint; vr_render.cpp): its detail and wear, its relief (grey:
    // none); [2] its painted nails' mask (vr_nails; black: none). Units 7, 8, 9.
    void VR_AliasGlovePaint(const struct entity_s* e, struct gltexture_s* out[3]);
    // TexMgr_LoadImage32, as it loads or reloads texture `name` (RGBA, width x height): a glove's relief
    // (progs/hand_rig_0N_00_glove_height) made its normal map in `data`, in place; any other texture untouched. A reload
    // (vr_alpha_coverage's, vid_restart's) reads the height file again, so it is made there, not only at the first load.
    void VR_GloveReliefNormals(const char* name, unsigned char* data, int width, int height);
    // r_lerpmodels 3 (vr_animsmooth.cpp): whether `e`, drawn between poses pose1 and pose2 at `blend` (R_SetupAliasFrame's),
    // goes along a spline through four poses: smooth[0], [1] the first and fourth (pose numbers), [2] 1 + where its bones'
    // swings are in the batch's buffer (0: none), weights the four poses'. `zeroblend`: its instance's padding (a steadied
    // gun: not smoothed; nor your weapons). `batchindex` 0 starts a batch (`channel`: 0 the instanced batches, 1 the wound paint).
    int VR_AnimSmooth(const struct entity_s* e,
                      const void*            aliashdr,
                      int                    pose1,
                      int                    pose2,
                      float                  blend,
                      int                    zeroblend,
                      int                    batchindex,
                      int                    channel,
                      int                    smooth[4],
                      float                  weights[4]);
    // The swing rows kept for the second eye (r_alias.c's R_AliasEyeSlot), channel 0's: the rows so far in the batch being
    // filled; [first, first + count) of them kept (where in the kept ones; -1 not kept: vr_anim_smooth_trace on); kept ones
    // added to the batch (starting it when `newbatch`: where they landed); kept ones equal to the batch's from `first`.
    int  VR_AnimSmoothRows(int channel);
    void VR_AnimSmoothKeepClear(void);
    int  VR_AnimSmoothKeep(int channel, int first, int count);
    int  VR_AnimSmoothReplay(int channel, int kept, int count, int newbatch);
    // aliaspool (vr_aliasprep.cpp, vr_alias_jobs): R_DrawAliasModels' list run ahead on the job pool (Begin), the model
    // being set up now (Select: its index, -1 none), done (End); a batch's instance rows into vr_alias_rows_hash
    void VR_AliasPrepBegin(entity_t** ents, int count);
    void VR_AliasPrepSelect(int index);
    void VR_AliasPrepEnd(void);
    // aliaspool2: the model being set up now's transform run ahead (r_alias.c R_AliasTransform): 0 none, 1 taken (its
    // state after, its lerp before the pose hooks, its matrix), 2 the same but to compare (vr_alias_jobs 2:
    // VR_AliasTransformChecked) with the one worked out on the main thread
    int VR_AliasTransformTake(const entity_t* e, const entity_t** after, const lerpdata_t** lerpdata, const float** matrix);
    void VR_AliasTransformChecked(int same);
    // (r_alias.c) the run-ahead's transform step, on a job thread (st: a copy of id's state; false: not for this one);
    // whether it may run this list (main thread)
    qboolean R_AliasTransformAhead(entity_t* st, const entity_t* id, lerpdata_t* lerpdata, float entity_matrix[16]);
    qboolean R_AliasTransformAheadOn(void);
    // (`posed`: a posed batch's entities, their bones hashed too; the batch's swing rows always)
    void VR_AliasRowsHash(const void*            rows,
                          int                    stride,
                          int                    hole,
                          int                    holesize,
                          int                    count,
                          int                    extra,
                          const entity_t* const* posed,
                          qboolean               depth);
    int  VR_AnimSmoothPinned(
        const struct entity_s* e,
        const void*            aliashdr,
        short*                 pose1,
        short*                 pose2,
        float* blend); // R_SetupAliasFrame: the entity vr_anim_smooth_pin holds between two frames: its lerp
    void VR_AnimSmoothBuffers(const struct entity_s* e,
                              int                    channel,
                              qvk_range*             rest,
                              qvk_range* swings); // storage 8, 9: its model's rest pose and the batch's swings
    void VR_AliasInstance(
        const struct entity_s* e,
        const float            matrix[16],
        const void*            aliashdr,
        int                    kind,
        vraliasinstance_t* out); // R_DrawAliasModel_Real: kind 1 standard, 0 showtris/showskel, 2 depth only (all zero)
    void VR_MdlDequantCompute(const char* model,
                              const void* aliashdr,
                              unsigned*   out); // GL_MakeAliasModelDisplayLists: per pose and vertex, its dequantised
                                                // offset from the stored bytes (vr_mdldequant.cpp)
    void VR_AliasFlameRefs(const void* aliashdr, unsigned short* refs); // GLMesh_LoadVertexBuffer: per VBO vertex, 0 or
                                                                        // 1 + the gun vertex a muzzle flash's vertex rides on
    void VR_AliasMorph(const struct entity_s* e,
                       const void*            aliashdr,
                       float ambient[24]); // instance: a weapon's morph into its other model (Ambient[2..5].w)
    void VR_AliasPoseOverride(
        const struct entity_s* e,
        const void*            aliashdr,
        short*                 pose1,
        short*                 pose2,
        float* blend); // end of R_SetupAliasFrame: a view entity drawn as two frames blended (vr_adcrossbow.cpp)
    void VR_NailSlidePose(
        const struct entity_s* e,
        const void*            aliashdr,
        short*                 pose1,
        short*                 pose2,
        float* blend); // after it: a nail pistol's slide, its frames 0 and 1 blended by how far it is drawn back (vr_nailslide.cpp)
    void VR_AliasLightModifier(const struct entity_s* e, float lightcolor[3]); // end of R_SetupAliasLighting
    void VR_AliasLightOrigin(const struct entity_s* e, float origin[3]); // R_SetupAliasLighting: where the light is sampled
    int VR_ModelLightGrid(const struct entity_s* e,
                          float lightcolor[3]); // R_SetupAliasLighting: the light from the map's probes; 0: from the floor
    void    VR_AliasLightDir(const struct entity_s* e,
                             float dir[4]); // instance: the direction the model is shaded from (w 0: the fixed one)
    void    VR_AliasAmbient(const struct entity_s* e,
                            const float            matrix[16],
                            const void*            aliashdr,
                            int                    enabled,
                            float                  cube[24]); // instance: the light around it, 6 faces (vr_ambient.cpp)
    void    VR_AliasSurface(const struct entity_s* e,
                            float out[4]); // instance: rim light, reflections' strength and blur (vr_envmap.cpp)
    qvk_tex VR_EnvCubeTexture(void);       // the reflections' cube map (0: none yet; vr_envmap.cpp)
    qvk_tex VR_WaterCubeTexture(void);     // the water's reflections' cube map (0: none this frame; vr_envmap.cpp)
    void    VR_PortalView(void);
    struct mleaf_s* VR_PortalViewLeaf(
        struct mleaf_s* leaf); // ... the leaf it is seen from: the destination's (R_SetupView)
                               // // teleporters (vr_portals.cpp): the view through the gate moved there (R_RenderView)
    void VR_PortalPVSOrigin(float origin[3]); // ... where its PVS is taken round, near a liquid's or a gate's face (R_MarkSurfaces)
    void VR_PortalClip(float proj[16], const float view[16]); // ... its oblique near plane (R_SetFrustum)
    void VR_DrawPortalMask(void); // ... its depth outside the gate on screen (R_RenderScene)
    void VR_PortalFrameData(float plane[8][4], float mins[8][4], float maxs[8][4]); // ... the side shown in this view (VR_WaterView)
    float   VR_TeleportOpacity(void);    // starry surface opacity in the current view
    qvk_tex VR_PortalTexture(void);      // ... the view through it for this eye's teleport faces (0: none)
    qvk_tex VR_GatePictureTexture(void); // the hub gate's picture of where it leads (0: none; vr_gatepicture.cpp)
    void    VR_GatePictureBefore(void);  // SCR_UpdateScreen: before the frame's views (the entities without the hands)
    void    VR_GatePictureAfter(void);   // ... and after them: the picture taken, read, shown
    // Stepping into the hub's portal (vr_gatetransition.cpp).
    int VR_GateTransitionFrame(void); // SCR_UpdateScreen: nonzero: the frame is not drawn (the load runs under the cover)
    int  VR_GateTransitionBlending(void);      // V_UpdateBlend: the blend changes each frame
    void VR_GateTransitionBlend(float* blend); // V_CalcBlend: the violet over the view's blend (rgba)
    int  VR_GateTransitionDraws(void);         // ... whether it draws over this view
    void VR_GateTransitionDraw(void); // R_RenderView, before VR_FlatLookApply: the picture or the black over the window's view
    float VR_GateTransitionOverlay(void); // SCR_UpdateScreen: how much of the intermission's 2D shows (1: all of it)
    void VR_PortalAddPVS(byte* pvs,
                         const float org[3]); // ... what is round the gates' destinations, sent (SV_WriteEntitiesToClient)
    float VR_EntityGlow(
        const struct entity_s* e); // the force grab glow round an entity (0..1; its other codes: vr_fgfx.cpp, -2..-3 Quad Damage's blue)
    void  VR_EntityGlowColor(float rgb[3]); // and its colour (the player's hue; SceneTone.yzw in the frame data)
    float VR_EntityFullbrightBoost(const struct entity_s* e); // how much brighter its dim fullbright texels shine (0
                                                              // none): the held weapons' sights (vr_weapon_glow)
    void VR_AliasLightCurve(float lightcolor[3]); // R_SetupAliasLighting, before the minimum light: the lightmap contrast
    int  VR_ModelDlightsPerPixel(void); // R_SetupAliasLighting: nonzero to skip adding dynamic lights (the shader does)
    void VR_RenderShadowMaps(void);     // R_SetupView, before R_PushDlights (once per frame)
    struct gpulight_s;
    void VR_DlightShadow(int                index,
                         struct gpulight_s* out); // R_PushDlights, per light sent: its shadow (and a spot light's cone)
    float VR_SpotCone(const struct gpulight_s* l,
                      const float point[3]); // how much of a light its cone lets reach a point (1: a point light)
    float VR_DlightFlatLit(const struct gpulight_s* l,
                           const float              point[3],
                           int overbright); // r_alias.c (C5f): a light's share at a point as the models' per-pixel loop
                                            // gives it, facing it (its falloff, cone)
    void VR_PushPortalLights(void);
    void VR_AliasShadowClip(void);  // the alias depth program has just been bound
    void VR_PushMapLights(void);    // R_PushDlights, after the dynamic lights
    void VR_WorldLightsCheck(void); // R_PushDlights, after every light: whether one reaches the world's surfaces (C4t)
    int  VR_WorldUnlitDecalTwin(void); // qworld: retro decals keep the unlit form (vr_gl_world_unlit not 0)
    int VR_WorldUnlit(void); // R_ChooseBModelProgram: nonzero: none reaches them, the world's program without the lights' loop (vr_gl_world_unlit)
    int VR_WorldLitSpheres(float spheres[][4],
                           int*  bmodels); // R_MarkVisSurfaces: -1 no split by surface; else the lights
                                           // the cull sends the lit surfaces by (vr_gl_world_unlit 2, C4v)
    int VR_AliasBonePoses(const struct entity_s* e,
                          const float** matrices); // bone count of an IK-posed skeletal entity (0: none), its 3x4 skinning matrices
    int VR_AliasShadowBonePoses(
        const struct entity_s* e,
        const float** matrices); // as VR_AliasBonePoses, for the shadow maps: your body with its head (vr_shadow_head)
    // questopt5-10: as those, with the matrices' pose serial in *serial (matrices may be NULL): the same while they
    // are, never the same for others (a ragdoll's, its armour's: vr_ragdoll.cpp, vr_agarmor.cpp); 0: none (they may
    // change unseen)
    int          VR_AliasBonePosesSerial(const struct entity_s* e, const float** matrices, unsigned int* serial);
    unsigned int VR_NewPoseSerial(void);       // a new pose serial (never 0, never given before; vr_avatar.cpp)
    void         VR_ModelLightDirInfo_f(void); // vr_model_light_dir_info (vr_modellight.cpp; questopt5-10)
    int          VR_AliasShadowBonePosesSerial(const struct entity_s* e, const float** matrices, unsigned int* serial);
    void         VR_FlatModelFovNumbers(
        float out[3],
        int shadowpass); // r_alias.c: flatscreen play's model FOV: scale (0 none), near, far (vr_flatplay.cpp modelFov)
    int VR_FlatModelFovEntity(const struct entity_s* e); // r_alias.c: e is the player's own and drawn at the model FOV
    int VR_FlatModelFovUncull(
        const struct entity_s* e); // r_alias.c: e is, and the scale draws it inwards: its true place outside the view says nothing
    int VR_AliasCullPosedOn(const struct entity_s* e,
                            int depth); // r_alias.c: cull e (IK-posed) by its bones' box: 0 no, 1 yes
                                        // (vr_alias_cull_posed; never your body in the eyes while the bare hands take its light)
    int VR_AliasSolidGhost(
        const struct entity_s* e); // r_alias.c: e is a Ghost Hands hand: its depth drawn first, then only its nearest surface blended
    int VR_DrawMerge(void); // gl_draw.c, vr_text3d.cpp: vr_draw_merge's bits (drawcalls: 1 the 3D screens' parts, 2 the 2D quads)
    int VR_AliasDepthPrepass(const struct entity_s* e); // r_alias.c: e drawn into the eye's depth before it is shaded
                                                        // (your body and its mirror image, the world's models)
    int VR_WorldLitReuse(
        void); // r_world.c: R_WorldLitTextures' answer reused while its inputs are the same (vr_gl_world_lit_reuse, questperf)
    int VR_GLOnePass(void); // r_world.c: OpenGL ES's brush models drawn without the gather's compute (qfov3)
    int VR_AliasDebugHidden(
        const struct entity_s* e); // r_alias.c: e is left out of the eyes' views (vr_debug_hide_models, Debug > Profiling)
    int VR_AliasOpaqueForm(const struct entity_s* e);  // r_alias.c: e's opaque draw may use glprogs.alias_opaque
                                                       // (vr_gl_alias_opaque on, e not morphing)
    int VR_AliasPlayerFirst(const struct entity_s* e); // gl_rmain.c: e (opaque) is your own (hands, body, held,
                                                       // holstered, worn), drawn before the world
    void VR_AliasWound(const struct entity_s* e,
                       float                  out[4],
                       float side[4]); // instance: its wound mask (vr_wounds.cpp): layer + 1 (0 none; negative: -(layer
                                       // + 1) in the fine masks), size in texels, time; side: vraliasinstance_t's woundside
    void VR_AliasWetCoat(const struct entity_s* e,
                         float out[2]); // instance: its wet coat (vr_wounds.cpp wetCoat, vr_wounds_wet_coat): strength
                                        // (0 dry), 1 all of it (else where its mask is wet)
    void VR_AliasWoundPaintSide(const struct entity_s* e,
                                int                    side,
                                float out[4]); // R_PaintAliasWounds: its woundside, painting side `side` alone (-1: all of it)
    void VR_BrushWound(const struct entity_s* e,
                       float                  wound[4],
                       float box[4]); // R_InitBModelInstance: a held prop's blood (vr_wounds.cpp): its box mask's layer
                                      // + 1 (0 none), size in texels, opacity; its box's centre, 1 / its largest side
    qvk_tex VR_WoundTexture(void);    // the wound masks' texture array (0: none; vr_wounds.cpp)
    qvk_tex VR_WoundFineTexture(void);     // your own body's and hands' finer masks (vr_wounds_own_res; 0: none)
    qvk_tex VR_WoundBloodTexture(void);    // ... the blood on them that isn't yours (one channel; 0: none)
    qvk_tex VR_DlightmapTexture(void);     // vr_gl_world_dlmap: the frame's dynamic lights in a texture laid out as the
                                           // lightmap (DlightTex, unit 15; 0: not this frame)
    void  VR_WoundFrameData(float out[2]); // the fine masks' relief: burns', blood's (Water3.zw in the frame data)
    void  VR_RetroLightFrameData(float out[24]); // retro lighting (vr_retrolight.cpp): the frame data's RetroLight[6]
    float VR_RetroLightSkinScale(const struct qmodel_s* model,
                                 const void*            aliashdr,
                                 int skinnum); // ... a Quake texel's share of the skin's texture (the alias Retro.w)

    // The DarkPlaces look (vr_lighting.cpp; docs/vr-port/LIGHTING.md, round 10).
    float VR_PostProcessBloom(
        void); // GL_PostProcess: an eye's glow bound to texture unit 2, and how much of it to add (0: none; added by one bilinear tap)
    void VR_PostProcessGamma(float* gamma,
                             float* contrast); // GL_PostProcess: while rendering an eye, the headset's (vr_gamma, vr_contrast)
    int VR_TextureSmoothing(void); // TexMgr_ApplySettings: 1 replacement textures smooth, 2 all (vr_texture_smooth)
    int VR_NormalMaps(void);       // Mod_LoadTextures, skins: nonzero to make normal maps (vr_normalmaps)
    int VR_AlphaMipCoverage(
        void); // TexMgr_LoadImage32: nonzero to keep alpha-tested textures' coverage in their mips (vr_alpha_coverage)
    int VR_AlphaToCoverage(
        void); // alpha-tested draws (r_world.c, r_alias.c): nonzero for alpha to coverage (vr_alpha_coverage, with MSAA)
    float VR_ParallaxDepth(const struct entity_s* e,
                           const float            matrix[16],
                           const float            modelscale[3],
                           int heights); // instance: its parallax depth in units (0 off); matrix the drawn one,
                                         // modelscale an alias model's (NULL: a brush model); heights: its skin's
                                         // normal map's (TexMgr_NormalMapParallax: 0 none, 1 made, 2 authored)
    int VR_ModelLightParity(void);       // R_SetupAliasLighting: models as bright as the floor under them
    float VR_ModelBumps(const struct entity_s* e, int authored); // instance: how much the skin's bumps shade the model's
                                                                 // own light (0 none; authored: its normal map is a file's)
    float VR_ModelNormalMapScale(
        int authored); // instance: how much its normal map bends the normal (vr_normalmap_strength, or vr_normalmap_authored)
    float VR_ViewModelMinLight(void); // R_SetupAliasLighting: least light on the hands and weapons (Quake's 24)

    // Normal maps and alpha-tested mipmaps, made as textures load (vr_normalmaps.cpp; gl_texmgr.c's TexMgr_LoadImage32).
    // Normal maps for world textures and model skins (gl_texmgr.c; vr_normalmaps): made from the texture's shading
    // (NORMALMAP_SHADING: its luminance as height, or a *_bump height map's), or an authored *_norm map (NORMALMAP_AUTHORED).
    // The world's (NORMALMAP_HEIGHTS or'ed in) carry the height parallax mapping walks in alpha (vr_parallax).
    // NORMALMAP_FILE: from an authored file (*_norm, or a *_bump's heights): a real shape, drawn at its own strength on
    // models (vr_normalmap_authored). NORMALMAP_SKIN: made from a model skin's colours (TexMgr_SkinToNormals: edges,
    // materials and larger forms, not brightness as height). NORMALMAP_TYPE: the first three. NORMALMAP_FLAT (set on
    // loading): an authored map with NORMALMAP_HEIGHTS whose alpha is all 255, no heights (no parallax on it); or
    // a made one whose heights are only the wet ground's (VR_PuddleHeights).
    // NORMALMAP_EXT: an external pack's (vr/vr_extmaps.cpp), its green turned to ours where its heights say it runs the
    // other way (vr_extmaps_green). NORMALMAP_RELIEF: a weapon made from another model's file (vr_skinrelief.cpp): its map
    // made from its skin as it uploads, in our baked maps' style and at their scale, drawn as an authored one (with FILE).
    enum
    {
        NORMALMAP_NONE,
        NORMALMAP_SHADING,
        NORMALMAP_AUTHORED,
        NORMALMAP_HEIGHTS = 4,
        NORMALMAP_FILE    = 8,
        NORMALMAP_SKIN    = 16,
        NORMALMAP_FLAT    = 32,
        NORMALMAP_EXT     = 64,
        NORMALMAP_RELIEF  = 128
    };
#define NORMALMAP_TYPE(kind) ((kind) & 3)
    struct gltexture_s;
    void VR_NormalMapMipSize(int  worldwidth,
                             int* mipwidth,
                             int* mipheight); // a made one's size (NORMALMAP_SHADING): mipmapped down to at most this
    int  VR_MakeNormalMap(
        struct gltexture_s* glt,
        unsigned char*      data,
        int                 kind,
        int worldwidth); // its RGBA texels made from the shading, or an authored one's heights; returns the kind (NORMALMAP_FLAT)
    float VR_AlphaCoverage(const unsigned char* data,
                           int                  count); // an alpha-tested texture's share of texels that pass the test
    void  VR_AlphaCoverageMip(const unsigned char* in,
                              unsigned char*       out,
                              int                  count,
                              float                coverage); // a mip level with that coverage kept (vr_alpha_coverage)
    // A texture's CPU mip levels made by row bands on the job pool (vr_texmips.cpp; vr/iw/gl_texmgr_mipjobs.c).
    int            VR_TexMipsMode(void); // vr_tex_mips_jobs: 0 in place on the main thread, 1 by bands
    unsigned char* VR_TexMipsBuffer(int    which,
                                    size_t bytes); // the chain's buffers (0 odd levels, 1 band rows), at least `bytes`
    void           VR_TexMipsBands(int bands,
                                   void (*band)(void* ctx, int band),
                                   void* ctx); // band(ctx, 0..bands-1) on the pool; returns when all ran
    void TexMgr_UploadCheck_f(void); // vr_tex_upload_check (vr/iw/gl_texmgr_upload.c): the 2D textures read back, hashed
    void                 VR_SetHeightMask(const unsigned char* mask,
                                          int                  width,
                                          int                  height); // a skin's islands for the heights made next (NULL: none)
    const unsigned char* VR_SkinIslands(int* width, int* height); // ... those islands (made now if lazy), or NULL
    // The relief of the weapons made from other models' files (vr_skinrelief.cpp; vr_weapon_relief).
    int VR_SkinReliefWanted(const char* model); // VR_LoadSkinNormalMaps: nonzero if its skins get one (NORMALMAP_RELIEF)
    void           VR_SkinReliefBegin(const void* hdr,
                                      const void* stverts,
                                      const void* triangles,
                                      const void* frames); // ... its units per texel, from its first frame
    void           VR_SkinReliefEnd(void);
    unsigned char* VR_SkinRelief(
        struct gltexture_s* glt,
        unsigned char*      data); // TexMgr_LoadImage32: the map made from the skin's RGBA (hunk; glt's size set)
    // A map load's work on the job threads (vr_normalmaps.cpp "VR_SkinNormalsPost"): a skin's normal map made on a job,
    // uploaded at the join (TexMgr_CommitNormalMap, gl_texmgr.c). Main thread, all of them.
    void VR_LoadJobsJoin(void); // every job's result committed (reloads, dumps)
    void VR_LoadJobsJoinFrame(void); // SCR_UpdateScreen before drawing: a load's all, in play's only those done (geomodquest2)
    int SCR_InPlay(void);            // gl_screen.c: the map up, not loading (cls.signon == SIGNONS)
    int VR_SkinNormalsPost(struct gltexture_s* glt, const unsigned char* data, int kind, int worldwidth); // 1: posted (glt not uploaded)
    void VR_SkinNormalsSetBase(struct gltexture_s* glt, struct gltexture_s* base); // ... its skin, set at the commit
    void VR_SkinNormalsForget(struct gltexture_s* glt); // a texture freed: its posts waited for and dropped
    void VR_SkinNormalsDrop(void);                      // the game's shutdown: every post waited for and dropped
    void TexMgr_CommitNormalMap(struct gltexture_s* glt,
                                struct gltexture_s* base,
                                unsigned char*      data); // gl_texmgr.c: uploaded, base's normal map
    void VR_SetHeightMaskLazy(
        const float* corners,
        int          numtris,
        int          width,
        int          height,
        unsigned char* (*make)(const float* corners, int numtris, int w, int h)); // the same, made from the triangles only if needed
    void VR_LoadNormalMap(
        struct gltexture_s* glt,
        const char*         image,
        const char*         shared,
        unsigned char*      data,
        enum srcformat      format,
        int                 worldwidth,
        int flags); // Mod_LoadTextures, skins: a texture's normal map (authored beside `image` or `shared`, or made from `data`)
    // A built-in world texture's normal map that its maker computed itself (`rgba`: tangent-space normal, height in
    // alpha; kept alive by the maker for reloads): vr_geomod_rock.cpp's wall insides.
    void           VR_LoadMadeReliefMap(struct gltexture_s* glt, unsigned char* rgba, int worldwidth);
    unsigned char* VR_NormalMapSource(unsigned char* data,
                                      enum srcformat fmt,
                                      int            width,
                                      int            height); // Mod_LoadTextures: an RGBA image kept whole for it
    void VR_PBRStrength(const struct gltexture_s* normalmap,
                        float*                    normal,
                        float* height); // selected map's verified generated components only; unknown provenance stays authored
    // R_BModelCallCache: a call's look (carvetex, vr_geomod_rock.cpp): the call's flag bits naming a carved
    // inside's row in the frame data's CarveLook (QVR_CF_LOOK; 0: none), its relief strength on extmat's x and w.
    // Any other texture: 0, extmat as it is. VR_GeomodLooksFrame (R_SetupView): the rows -- x the saturation, y and
    // z the colour's scale and offset (its brightness and contrast), w the texture coordinates' scale.
    // textweaks (vr_textweaks.cpp): a map texture's look, baked as it is uploaded (gl_texmgr.c).
    int VR_TexTweakId(const char* texture); // Mod_LoadTextures: its number (0: none left)
    // maptex (vr_maptex.cpp): texture `name` of the map `model`, `width` x `height`, has no pixels in the file: `out`
    // filled from the player's own Quake maps by name (1), or with a plain check (0).
    int  VR_MapTexFill(const char* model, const char* name, int width, int height, unsigned char* out);
    void VR_TexTweakColours(int            id,
                            unsigned char* rgba,
                            int            texels,
                            unsigned       flags,
                            const char*    name); // TexMgr_LoadImage32: its brightness, contrast, saturation
    void VR_TexTweakReliefBake(int id, unsigned char* rgba, int texels, qboolean heights); // TexMgr_Upload32: a normal map's
    float          VR_TexTweakRelief(int id);  // its relief's strength (1: as made)
    float          VR_TexTweakPuddles(int id); // its puddles, times the map's (1: automatic)
    unsigned char* VR_TexTweakImage(const char*     file,
                                    int*            width,
                                    int*            height,
                                    enum srcformat* fmt); // an image file on the hunk, decoded once while edited
#define QVR_GEOMOD_LOOKS 8 // CarveLook's rows: one a built-in (vr_geomod.hpp builtinTextureMax)
    unsigned VR_GeomodCallLook(const struct texture_s* t, float extmat[4]);
    void     VR_GeomodLooksFrame(float out[QVR_GEOMOD_LOOKS][4]);

    // The map's gusts of wind for the shaders (vr_wind.cpp; the frame data's Wind), each view.
    void VR_WindFrame(float out[6][4]);
    // Lightning (vr_lightning.cpp): the frame data's Flash and Bolt, each view; a model's light with the flash on it.
#ifndef QVR_BOLT_SEGMENTS
    #define QVR_BOLT_SEGMENTS 31 // (vr_glsl_flash.h's)
#endif
    void VR_LightningFrame(float flash[3][4], float bolt[QVR_BOLT_SEGMENTS][4]);
    void VR_LightningModel(const struct entity_s* e, float lightcolor[3]);
    // The boughs of its trees (vr_treesway.cpp): found before the brush models' vertices are made; a vertex's pin and
    // centre (glvert_t), changed on a bough's; whether the map has any (the cut-outs' draws read the two then).
    struct qmodel_s;
    void VR_TreeSwayPrepare(void);
    void VR_TreeSwayVertex(const struct qmodel_s* m, int face, float* pin, float centre[3]);
    int  VR_TreeSwayOn(void);
    // Any bough pushed, cut or burnt (vr_treeboughs.cpp): the cut-outs are drawn with GL_WorldBoughsProgram then, what
    // it reads bound by VR_TreeBoughsBind (r_world.c).
    int  VR_TreeBoughsLive(void);
    void VR_TreeBoughsBind(void);
    int  VR_PBRNormal(struct gltexture_s*  base,
                      const char*          image,
                      const char*          shared,
                      const unsigned char* data,
                      enum srcformat       fmt,
                      int                  worldwidth,
                      int                  flags); // content-addressed world companions; authored components first
    unsigned char* VR_PBRImage(const char* name, int* width, int* height, enum srcformat* fmt); // reloadable component composition
    void VR_PBRForget(struct gltexture_s* base);
    // The water's levels on a height map (data's alpha, n texels): just dry, at its best, flooded, and how much the
    // place noise shifts them; all 0: no heights (vr/vr_puddles.hpp). VR_PuddleCall: a draw call's numbers from them,
    // for this map's Puddles and the texture's own (its tweak's number).
    void VR_PuddleLevels(const byte* data, int n, float out[4]);
    void VR_PuddleCall(const float levels[4], int tweak, float out[4]);
    // TexMgr_Upload32: a world normal map's heights (its RGBA texels, its size) kept in small for the CPU (vr/vr_surfheight.cpp).
    void VR_KeepHeights(const struct gltexture_s* nm, const byte* data);
    int VR_PuddleHeights(void); // the NORMALMAP_ flags of a made map whose heights only the water reads (no parallax); 0 on the Quest
    int VR_PBRGeneratedFlags(
        const char* source); // TexMgr_LoadNormalMap: a new normal map's verified generated components (1 normal, 2 height)
    int  VR_PBREnabled(void); // vr_pbr: content companions, and an embedded world texture's authored _norm/_bump lookup
    void VR_PBRExternal(struct gltexture_s* base, const char* normal, char* path, size_t size);

    // External material maps for the world's textures (vr_extmaps.cpp, vr_extmaps: a pack's <name>_norm, _spec,
    // _luma/_glow and .mat, read from vr_extmaps_dir through "vrext/<file>" paths).
    struct texture_s;
    struct qmodel_s;
    int   VR_ExtMapsIsPath(const char* path); // Image_LoadImage: a "vrext/<file>" path
    FILE* VR_ExtMapsOpen(const char* path);   // ... that file in vr_extmaps_dir (com_filesize set), or NULL
    int   VR_ExtMapsPrepare(const struct qmodel_s* mod,
                            const char*            texname,
                            const unsigned char*   data,
                            enum srcformat         fmt,
                            int                    width,
                            int height); // Mod_LoadTextures, before the upload: 1 if the pack's maps fit this picture
    void VR_ExtMapsAttach(struct texture_s* tx, struct qmodel_s* mod, int glows); // ... after it: its maps loaded onto tx
    void VR_ExtMapsGreen(unsigned char* data,
                         int            width,
                         int            height,
                         const char*    name); // VR_MakeNormalMap: its green as ours (NORMALMAP_EXT)
    // hubmode: a button that can't be used now (its label greyed, worldtext::WorldText::greyed) has its embers out.
    // VR_OffButtons: whether any label is greyed (R_AddBModelPassCalls, once a pass: nearly always 0);
    // VR_OffButtonTexture: what brush entity `e`'s animated (button) textures are drawn with, NULL: their own.
    int               VR_OffButtons(void);
    struct texture_s* VR_OffButtonTexture(const struct entity_s* e);
    void              VR_AnimSurfaces(
        struct qmodel_s* mod); // Mod_LoadTextures, its animations sequenced: each frame's surface (texture_t surface)
    unsigned VR_ExtMapsCall(const struct texture_s* t,
                            struct gltexture_s**    normalmap,
                            struct gltexture_s**    spec,
                            struct gltexture_s**    fullbright,
                            float extmat[4]); // R_AddBModelCall: the maps drawn; CF_SPECMAP if a specular map

    // The scene's targets, for the module's passes over it (vr_gfx_gl.cpp; Ironwail's framebufs).
    qvk_tex VR_OpaqueSceneTexture(void); // the opaque scene's colours translucent liquids can read (0: none)
    void    VR_BindOpaqueScene(void);    // R_DrawBrushModels_Water: ... on unit 6, resolved first with MSAA
    void    VR_SceneTarget(qvk_tex* color,
                           qvk_tex* depth,
                           int*     samples,
                           int      viewport[4]); // the scene's textures (0: the window's), samples and viewport
    void VR_NativeTextureDeleted(qvk_tex texnum); // GL_DeleteNativeTexture: framebuffers kept with it attached deleted
                                                  // (a name GL hands out again is another texture)

    // Model loading (vr_modelload.cpp; gl_model.c). `mod` is the model loading, `hdr` its aliashdr_t.
    void VR_FillSurfaceLux(struct msurface_s* surf,
                           unsigned*          lux_data,
                           int lightmap_width); // GL_BuildLightmaps: a lit face's light directions (deluxemaps)
    unsigned VR_SurfaceLuxel(const struct msurface_s* surf, int i); // ... luxel i's (a carved piece's: vr_brushlight.cpp)
    void VR_ItemTextureClamp(
        struct qmodel_s* mod); // Mod_LoadBrushModel: an item box's faces' texture ranges (maps/b_*: parallax stops at their edges)
    void VR_PrecompilePrograms(
        void); // GL_Init, after GL_CreateShaders: the VR passes' programs (vr_gfx_gl.cpp), none compiled at a first draw
    int VR_PrecompileProgramsBegin(void); // GL_CreateShadersAsync: the same, not waited for: nonzero while the driver's
                                          // threads compile them (VR_PrecompileProgramsPoll)
    int VR_PrecompileProgramsPoll(void); // GL_ShadersPump: nonzero while some still compile; their statuses read once all are done
    void VR_SkinsBegin(void);            // Mod_LoadAllSkins, first
    void VR_ExternalSkin(
        struct qmodel_s*     mod,
        void*                hdr,
        struct gltexture_s** skin,
        struct gltexture_s** fb,
        unsigned             texflags,
        unsigned char*       texels,
        int                  size,
        src_offset_t         offset,
        int                  i,
        int j); // Mod_LoadAllSkins: skin i (frame j of a group, -1 none) replaced by a full-colour one, its normal map queued
    void VR_LoadSkinNormalMaps(
        struct qmodel_s*   mod,
        void*              hdr,
        const stvert_t*    verts,
        const dtriangle_t* tris); // Mod_LoadAliasModel: the queued skins' normal maps, their islands from the triangles
    void VR_MD5SkinNormalMap(
        void*               surf,
        struct gltexture_s* glt,
        const char*         shader,
        int                 skin,
        int                 frame,
        unsigned char*      data,
        enum srcformat      fmt,
        int                 w,
        int                 h);                // Mod_LoadMD5Skins: an MD5 skin's normal map
    void VR_MD5SkinsReset(void);               // Mod_LoadMD5Skins, before and after a surface's skins
    int VR_MD5SharedSkins(const char* shader); // Mod_LoadMD5Skins: the skins one copy for every model using them (the body's)
    // The body's head made of the Quake ranger's (vr_rangerhead.cpp; see vr_rangerhead.hpp). Mod_LoadMD5MeshModel: a mesh
    // read, its influences baked (`bones` its boneinfo_t, `verts` its iqmvert_t): new hunk arrays, 1 if it changed them
    // (`mod` the qmodel_t, kept to place the head again live: vr_body_head_*).
    // Image_LoadImage: an image decoded (`format` its enum srcformat): the body's skins painted where that head is drawn.
    // `mesh` its number in the file (the body's first; the detailed head's own after it, shader "vrrangerhead").
    int VR_RangerHeadMesh(
        void*            mod,
        const char*      model,
        int              mesh,
        const char*      shader,
        const void*      bones,
        int              numbones,
        void**           verts,
        int*             numverts,
        unsigned short** indexes,
        int*             numindexes);
    // loadMd5Replacement: a body's file with the detailed head's mesh added (VR_HeapFree it), or NULL;
    // Mod_LoadMD5Skins: that mesh given his skin (1), else 0.
    char* VR_RangerHeadExtend(const char* name, const char* md5mesh);
    int   VR_RangerHeadSkins(void* surf, const char* shader);
    void  VR_RangerHeadImage(const char* name, unsigned char* data, int width, int height, int format);
    // R_PaintAliasWounds: a body's surface after its first that is the detailed head's mesh (painted into the body's mask too).
    int VR_RangerHeadPaints(const void* surf);
    // R_PaintAliasWounds: as VR_AliasBonePoses, your body with its head (as it is seen from outside: its wounds painted there).
    int VR_AliasWoundBonePoses(const struct entity_s* e, const float** matrices);


    // Dynamic ambient occlusion (vr_ao.cpp; see vr_ao.hpp).
    // GLMesh_LoadVertexBuffer: a Quake model's per-pose, per-vertex visibility (0 fully occluded .. 255 open), numposes
    // x numverts in the model's own vertex order; NULL when there is none (not a single-surface .mdl). Cached by model.
    const unsigned char* VR_AliasVertexAO(struct qmodel_s* model, const void* aliashdr);

    // R_DrawAliasModel_Real: the instance's occlusion settings: [0] its own occluder group (0 none), [1] how much of
    // its baked per-vertex occlusion applies (vr_ao_models), [2] [3] unused.
    void VR_AliasAO(const struct entity_s* e, float out[4]);

    // R_InitBModelInstance: a brush model's own occluder group (0 none), which its box never darkens.
    float VR_BrushAOSelf(const struct entity_s* e);

    // The weapons' sights in the chosen colour (vr_sights.cpp; see vr_sights.hpp).
    // TexMgr_LoadImage8: the palette the 8-bit texture `texname` is uploaded with, `palette` (the one
    // Quake would use) or, for a sighted weapon's skin with a hue other than the sights' own, a copy of
    // it with the sight colours recoloured (valid until the next call).
    unsigned int* VR_SightPalette(const char* texname, unsigned int* palette);
    // TexMgr_LoadImage8, after the conversion with VR_SightPalette's palette: a sighted weapon's front post set apart
    // (vr_sight_front_hue_shift): its sight texels in `data32` given the front sight's colour. `data8` the indices
    // converted, `width` x `height` both images' size (padded), `srcw` x `srch` the skin's own size.
    void VR_SightFront(const char*          texname,
                       const unsigned char* data8,
                       unsigned int*        data32,
                       int                  width,
                       int                  height,
                       unsigned int         srcw,
                       unsigned int         srch);

    // Clean weapon skins (vr_cleanskins.cpp; see vr_cleanskins.hpp). TexMgr_LoadImage8 and TexMgr_LoadImage32: the
    // pixels the texture `name` (width x height, bpp 1 or 4 bytes a pixel) is uploaded with: `data`, or a copy (in the
    // hunk, above the upload's mark) with its blood replaced by its patch (vr_gore_clean_skins).
    unsigned char* VR_CleanSkin(const char* name, unsigned char* data, int width, int height, int bpp);

    // Skin edge fill (vr_skinedge.cpp; see vr_skinedge.hpp). Mod_LoadAliasModel, before its skins upload: the texels of
    // the model's skin (width x height) its triangles' skin coordinates touch only at an edge (no triangle has the texel's
    // middle), each with the texel it copies; `st` numverts (onseam, s, t), `tris` numtris (facesfront, v0, v1, v2), ints
    // in the host's order. TexMgr_LoadImage8 / TexMgr_LoadImage32: the pixels texture `name` uploads with, as VR_CleanSkin
    // (`data`, or a copy in the hunk above the upload's mark with those texels filled: vr_skin_edge_fill).
    void VR_SkinEdgesModel(const char* model, int holey, int width, int height, const int* st, int numverts, const int* tris, int numtris);
    unsigned char* VR_SkinEdgeFill(const char* name, unsigned char* data, int width, int height, int bpp);

    // The eyes' tone curve, grade and dither (vr_tonemap.cpp; see vr_tonemap.h).
    int VR_SceneFoveationIncomplete(unsigned    status,
                                    const char* name); // GL_CreateFBO: 1 when a foveated eye framebuffer
                                                       // is incomplete (made again without foveation), else 0
    int VR_SceneAttachmentFoveation(const char* name); // GL_CreateFBOAttachment: the QCOM foveation bits to set before
                                                       // the storage (the eyes' scene, vr_gl_foveation), or 0
    unsigned VR_SceneColorFormat(
        unsigned format); // GL_CreateFrameBuffers: the scene's colour format (the eyes' float one with vr_tonemap)
    unsigned VR_SceneDepthFormat(unsigned format); // GL_CreateFrameBuffers: the scene's depth/stencil format (the eyes'
                                                   // float one: vr_depth_float; flatscreen play's too)
    float VR_SceneTargetFactor(void); // GL_CreateFrameBuffers: the scene targets' size over vid's (the window's:
                                      // vr_flat_render_scale above 1; vr_stereo.cpp)
    int VR_WindowTargetsToken(void); // GL_CreateFrameBuffers: the window's own targets, with no window shown (VR_NoWindow)
    float VR_FlatViewDivisor(void); // SCR_UpdateScreen: the window's r_refdef.scale, 1 / vr_flat_render_scale (vr_upscale.cpp)
    int VR_FrameGenShownPerReal(
        void); // SCR_DrawFPS: frames shown per drawn one (frame generation's multiplier while it generates, else 1)
    void VR_FrameGenHudless(void); // SCR_UpdateScreen, after the 3D view, before the 2D pass: frame generation's test
    void VR_FrameGenView(void);    // R_RenderView, after the flat look, before the visor HUD and crosshair: frame
                                   // generation's HUD-less copy (vr_dlssfg.cpp)
    int VR_DlssDrawn(void); // R_SceneDrawnSize: 1 when flat DLSS wrote this frame's view back at its full size (vr_dlss.cpp)
    // R_WarpScaleView: flat DLSS's result where DLSS wrote it (0: the scene's colour holds it); ... copied into the
    // scene's colour (vr_dlss.cpp)
    qvk_tex VR_DlssOutput(void);
    void    VR_DlssSettle(void);
    int VR_FlatUpscaling(int srcw,
                         int srch,
                         int w,
                         int h); // R_WarpScaleView: 1 when the window's view is resampled by vr_flat_upscale (Bilinear, FSR, NIS)
    qvk_image VR_FlatUpscaleSource(int allocw, int alloch); // ... the image the warp draws it into at its own size
    void      VR_FlatUpscaleResolve(
        qvk_tex   srctex,
        int       srcw,
        int       srch,
        int       allocw,
        int       alloch,
        qvk_image target,
        int       x,
        int       y,
        int       w,
        int       h); // ... resampled into (x, y, w, h) of target (0: the window's) from srctex (0: the warp's image)
    int VR_FlatBulletTimeLook(
        void); // flatscreen play, bullet time's look on the window: the post-process pass is needed (vr_tonemap.cpp)
    int VR_FlatLook(void); // flatscreen play's look (glow, grade, vignette) on: the post-process's target is needed (vr_flatlook.cpp)
    void VR_FlatHdrFrame(void); // GL_BeginRendering: flat-screen HDR output's choice for the frame, its float target (vr_flathdr.cpp)
    void VR_FlatHdrResolve(void); // GL_EndRendering, after the tools' windows: the float target's SDR picture into the back buffer
    // R_WarpScaleView: the image to draw the window's view into for the look to read, and its texture (0: the window's
    // target as ever)
    qvk_image VR_FlatLookSource(qvk_tex* texture);
    void      VR_FlatLookApply(qvk_tex texture); // R_RenderView, after R_WarpScaleView: flatscreen play's look over the
                                                 // window's view, before the HUD (vr_flatlook.cpp)
    void VR_VisorSeatPanels(
        void); // splitscreen, seats in tiles: the current seat's visor panels' images, in its pass before its view (vr_visor.cpp)
    void VR_DrawVisor(qvk_image target,
                      int       x,
                      int       y,
                      int       w,
                      int h); // R_RenderView, after VR_FlatLookApply: flatscreen play's visor HUD over the window's
                              // view, into `target` (0: the window's) at the view's rectangle (vr_visor.cpp)
    void VR_DrawFlatCrosshair(qvk_image target,
                              int       x,
                              int       y,
                              int       w,
                              int h); // R_RenderView, after VR_DrawVisor: flatscreen play's visor crosshair (vr_flat_xhair)
                                      // over the window's view, outside the visor's lens (vr_flatxhair.cpp)
    float VR_FlatNearPlane(
        void); // flatscreen play's near plane, on the window's targets with float depth (vr_stereo.cpp); 0: the desktop's is kept
    int VR_SceneSamples(int samples); // GL_CreateFrameBuffers: the scene's MSAA samples (the spectator camera's: vr_spectator_aa)
    float VR_SceneTone(void); // R_SetupView: the brightest the world and models write (1: Quake's clamp)
    float VR_SceneDither(
        float dither); // R_SetupView: the scene's screen dither (0 in the eyes with vr_dither: the post-process dithers last)
    const char* VR_InTileFragmentGLSL(
        void); // gl_shaders.c: vr/vr_tonemap.cpp's in-tile pass (the post-process's grade and dither, read in the tile)
    void VR_PostProcessTone(void); // GL_PostProcess, the non-palettized program in use: the tone curve, grade (unit 3) and dither
    int VR_SunVolumeFetchAble(void); // gl_shaders.c: the sun volume's depth-fetch variant can be made (vr_amb_sunvol.cpp)
    int VR_EntityModelStale(const struct entity_s* e); // R_SortEntities: nonzero: its model slot empty, not drawn (questcrash)

    // Split alias models at an active teleporter, using the same animation pose in both rooms.
    int VR_PortalAlias(const struct entity_s* e,
                       const float            boundsMatrix[16],
                       const float            matrix[16],
                       float                  mapped[16],
                       float                  sourceClip[4],
                       float                  destinationClip[4]);
    // R_DrawAliasModel_Real: nonzero: one of the player's own models (hands, guns, body, what the hands hold) left out
    // of the frame (vr_portals_debug_hide_own: a test aid, teleportrender_test.sh's masks).
    int VR_PortalDebugHideOwn(const struct entity_s* e);

// Runtime brushes (vr_brushes.cpp; docs/vr-port/BRUSH_TOOL.md): brushes made in the game, drawn by Ironwail's own brush
// path from a reserve at the end of its brush buffers (r_brush.c: vertices, indices and draw commands, a slot a brush)
// and a rectangle of the lightmap a slot (its faces' lightmaps, laid out and baked by vr_brushlight.cpp). Made at each
// map's load (R_NewMap), as many slots as VR_RuntimeBrushSlots says; a model's surfaces' vbo_firstvert, firstcmd and
// texofs index into its slot.
#define QVR_BRUSH_SLOT_VERTS   96   // a slot's vertices (the faces' corners: 16 faces have at most 84)
#define QVR_BRUSH_SLOT_INDEXES 192  // ... indices (their fans' triangles)
#define QVR_BRUSH_SLOT_CMDS    8    // ... draw commands (one a texture)
#define QVR_BRUSH_SLOT_LMW     64   // ... lightmap rectangle's width (texels)
#define QVR_BRUSH_SLOT_LMH     32   // ... and height
#define QVR_BRUSH_MAX_SLOTS    8192 // the most the reserve grows to (geomodcap: vr_brush_budget_mb under it)
    typedef struct qvr_brush_reserve_s
    {
        int        slots;             // 0: none (no map, or vr_brush_budget_mb too small for one)
        int        firstvert;         // gl_bmodel_vbo's vertex of slot 0
        int        firstindex;        // gl_bmodel_ibo's index of slot 0
        int        firstcmd;          // gl_bmodel_indirect_buffer's command of slot 0
        const int* lmxy;              // lightmap_texture's texel of each slot's rectangle (x, y: 2 a slot)
        int        lmwidth, lmheight; // the vertices' lightmap divisors: the texture's width, its height when the
                                      // world's vertices were made (brushgrow: R_LightmapVScale scales v to it now)
        int firstgroupcmd;            // geomodcap2: the groups' commands (their members' copied: slots x CMDS of room)
        int culledcmds;               // quest90: the commands the GPU's cull fills, the map's first (R_CulledCommands)
    } qvr_brush_reserve_t;
    // geomodcap2: `numcmds` commands written at the groups' command `first` (relative to firstgroupcmd).
    void R_RuntimeGroupCommands(int first, const void* cmds, int numcmds);
    // questbugs (vr_debug_group_draw): whether a group's entity is left out -- stage 0 the frame's list
    // (R_SortEntities), 1 the depth pre-pass, 2 the shading.
    int VR_GroupDrawSkip(const struct entity_s* e, int stage);
    // geomodcap: the reserve starts small at a map's load and grows (doubled) as brushes come, up to the budget's
    // (vr_brush_budget_mb): R_RuntimeBrushRebuild makes the lightmaps and brush buffers again with more slots (the
    // map's own lightmap blocks, and the slots there before, stay where they were: the texture's row of blocks is as
    // wide as the most slots need, set at the map's load).
    int VR_RuntimeBrushSlots(void);    // GL_BuildLightmaps: how many slots to reserve now (vr_brush_slots_start, grown)
    int VR_RuntimeBrushSlotsMax(void); // ... the most the reserve may grow to this map (vr_brush_budget_mb)
    int R_RuntimeBrushRebuild(
        void); // the reserve grown (brushgrow: 1 in place, its slots kept) or made again (0: the brushes re-sent)
    double R_LightmapBytes(void);  // the lightmap's (texture and copy, the lux's too)
    float  R_LightmapVScale(void); // brushgrow: the vertices' lightmap v times this (the frame data's LightmapScale.y)
    void VR_RuntimeBrushesUpload(void); // R_NewMap, after the brush buffers: the brushes there are into their slots again
    void VR_RuntimeBrushGroupsMoved(void); // brushgrow: a growth in place moved the groups' commands: they are written again
    int VR_IsRuntimeBrushModel(const struct qmodel_s* mod); // the load-time brush buffers leave it out (its slot has it)
    const qvr_brush_reserve_t* R_RuntimeBrushReserve(void);
    int R_RuntimeBrushSlotsFor(int wanted); // the slots a map's load makes when VR_RuntimeBrushSlots says so many
    // Slot `slot`'s vertices, indices and draw commands written (counts up to the slot's; the rest of its commands emptied),
    // and its lightmap rectangle's texels (LMW x LMH, rows of LMW; `lux`: the light's directions, may be NULL).
    void R_RuntimeBrushUpload(int             slot,
                              const void*     verts,
                              int             numverts,
                              const unsigned* indexes,
                              int             numindexes,
                              const void*     cmds,
                              int             numcmds);
    void R_RuntimeBrushLightmap(int slot, const unsigned* texels, const unsigned* lux);
    // (carvefast3) ... a part of each written (x, y, w, h in the slot's rectangle; null: all of it; empty: none)
    void R_RuntimeBrushLightmapPart(int slot, const unsigned* texels, const int* lightpart, const unsigned* lux, const int* luxpart);

    // geomodrelight (vr_worldrelight.cpp): world surface `surf`'s (an msurface_t of cl.worldmodel) lightmap rectangle
    // in lightmap_texture (rect: x, y, w, h; w counts its taps: Ironwail's packed styles); with `from` and `to` (`cap`
    // texels each), what the texture has there now and what its samples make (GL_FillSurfaceLightmap), the texture and
    // its copy left as they were. Its texels (w x h), 0: none (an unlit surface, no lightmap).
    int R_WorldSurfaceLightmap(void* surf, unsigned* from, unsigned* to, int cap, int rect[4]);
    // `texels` (rect's w x h) written into the lightmap texture and its copy (lightmap_data) at rect.
    void R_WorldLightmapWrite(const int rect[4], const unsigned* texels);
    // Parts written between the two are gathered, joined and written at the last release: round whatever writes many.
    void R_LightPagesHold(void);
    void R_LightPagesRelease(void);
    // The copy's texels at rect (what the texture shows there); 0: none.
    int R_WorldLightmapRead(const int rect[4], unsigned* texels);
    // perfnight_pc2: the surfaces whose relight is fading in (their rects as above, up to `cap`): their count.
    int VR_WorldRelightFading(int* rects, int cap);

#ifdef __cplusplus
}
#endif

#endif // QVR_VR_API_RENDER_H
