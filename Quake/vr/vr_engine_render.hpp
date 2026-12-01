// vr_engine_render.hpp -- engine symbols of the renderer, models and textures (gl_*.c, r_*.c, cl_tent.c, view.c, image.c)
// that no engine header declares (vr_engine.hpp's list, split so that a VR file includes only the part it uses; docs/vr-port/PORTING.md).

#pragma once

#include "q_types.h"
#include "cvar_type.h"
#include "q_defs.h"
#include "cvar.h"
#include "q_gl.h"
#include "gl_texmgr.h"
#include "gl_model.h"
#include "render.h"
#include "Zancle/Base/SizeT.hpp"

extern "C"
{
    extern cvar_t r_particles;          // r_part.c: particle effects enabled
    extern cvar_t gl_overbright_models; // gl_rmain.c (vr_humlook.cpp: the light a model is drawn in, the shader doubling it)
    int       Mod_KnownCount(void);  // gl_model.c
    qmodel_t* Mod_KnownModel(int i); // gl_model.c: the i-th known model, NULL past them (vr_modelwatch.cpp)
    int       Mod_KnownMax(void);    // gl_model.c
    qboolean  Mod_CheckFullbrights(byte* pixels, int count); // gl_model.c (vr_modelload.cpp)
    int       TexMgr_Count(void);                            // gl_texmgr.c
    int       TexMgr_Max(void);                              // gl_texmgr.c
    unsigned int TexMgr_FreeCount(void); // gl_texmgr.c: textures freed so far (a cached gltexture_t* is stale once it moves)
    void TexMgr_ReloadImagesNamed(
        const char* prefix); // gl_texmgr.c: the textures whose names start with `prefix` uploaded again (vr_sights.cpp)
    void     TexMgr_SwapImagesNamed(const char* const* prefixes,
                                    int                numprefixes,
                                    unsigned int key); // gl_texmgr.c: the textures named so given their image for `key`
    void     TexMgr_VariantStats(unsigned int* uploads,
                                 unsigned int* swaps,
                                 int*          kept,
                                 int*          keyed); // gl_texmgr.c (vr_seatopts_test.cpp)
    qboolean TexMgr_VariantRead(gltexture_t* glt,
                                unsigned int texnum,
                                byte*        out,
                                int          size,
                                int*         w,
                                int*         h); // gl_texmgr.c: one of glt's images read back (vr_sights.cpp's probe)
    extern cvar_t       r_lerpmodels;            // r_alias.c
    extern cvar_t       r_lerpmove;              // gl_rmain.c
    extern cvar_t       gl_farclip;              // gl_rmain.c
    extern cvar_t       vid_fsaa;                // gl_vidsdl.c
    extern cvar_t       r_oit;                   // gl_rmain.c
    extern GLuint       gl_bmodel_vbo;           // r_brush.c
    extern za::SizeT    gl_bmodel_vbo_size;      // r_brush.c: its size in bytes (glvert_t each)
    extern int          gl_bmodel_litcmd_first;  // r_brush.c: the world's lit commands (C4v; -1 none)
    extern gltexture_t* lightmap_texture;        // r_brush.c: the map's lightmaps
    extern vec3_t       lightcolor;              // gl_rlight.c: R_LightPoint's light (vr_coil.cpp)
    void R_SetupAliasLighting(entity_t* e); // r_alias.c: a model's light into lightcolor (vr_humlook.cpp's glowtest, undrawn)
    extern gltexture_t* lux_texture;        // r_brush.c: the map's light directions (deluxemaps), or NULL
    byte* Image_LoadImage(const char* name, int* width, int* height, enum srcformat* fmt); // image.c (image.h hides it from C++)
    entity_t* CL_NewTempEntity(void); // cl_tent.c: a visedict for this frame (after CL_UpdateTEnts)
    int Mod_ReloadAliasModels(qboolean (*match)(const char* name, void* ctx), void* ctx); // gl_model.c (vr_model_reload)
    void TexMgr_ReloadAlphaTested(void); // gl_texmgr.c: as vr_alpha_coverage changes
    int TexMgr_FileTextureHashes(void (*fn)(void* ctx, const char* name, unsigned hash),
                                 void* ctx); // gl_texmgr.c: the file-read textures, their texels hashed (vr_classic_roundtrip_test)
    gltexture_t* TexMgr_LoadNormalMap(
        gltexture_t*   base,
        const char*    name,
        int            width,
        int            height,
        enum srcformat format,
        byte*          data,
        const char*    source_file,
        src_offset_t   source_offset,
        int            kind,
        int            worldwidth);                      // gl_texmgr.c: a texture's normal map (VR_LoadNormalMap)
    qboolean TexMgr_NormalMapAuthored(gltexture_t* glt); // gl_texmgr.c: whether its normal map is an authored file's (NORMALMAP_FILE)
    int TexMgr_NormalMapParallax(
        gltexture_t* glt); // gl_texmgr.c: its normal map's heights: 0 none, 1 made ones, 2 an authored file's alpha
    void R_RestoreTranslucentTarget(void); // gl_rmain.c: the translucent pass's framebuffer and viewport again
    void R_SetupGL(void); // gl_rmain.c: the scene's framebuffer and viewport again (after a pass of vr_water.cpp's or vr_haze.cpp's)
    void R_SceneViewport(int viewport[4]); // gl_rmain.c: the viewport R_SetupGL sets (x, y, width, height), without a glGet
    void R_GetEntityBounds(const entity_t* e, vec3_t mins, vec3_t maxs); // gl_rmain.c: its box as R_CullModelForEntity tests it
    void R_DrawAliasModelsDepth(entity_t** ents, int count); // r_alias.c: depth only (the shadow maps' casters)
    // r_alias.c: the same, each drawn once into all its faces (faces[i]'s bits; faceviewproj: 6 matrices; vr_shadow_layered)
    void R_DrawAliasModelsDepthLayered(entity_t** ents, const unsigned char* faces, int count, const float* faceviewproj);
    void R_AliasDepthCacheBegin(qboolean on); // r_alias.c: a pass over the shadow maps' lights: each caster set up once in it
    void R_AliasDepthCacheEnd(void);
    void R_AliasDepthCacheStats(int* hits, int* misses); // r_alias.c: the set-ups reused and made since the last call
    // r_alias.c (vr_shadow_setup_share): 1 the casters' whole instances shared by the pass's lights, their depth draws without
    // textures, the first eye's transforms taken from the pass; 2 the same, the first eye's worked out again and compared;
    // 0 neither. Stats: the first eyes' transforms taken, checked and found different since the last call.
    void R_AliasDepthShare(int mode);
    void R_AliasDepthShareStats(int* taken, int* checked, int* bad);
    // r_alias.c (vr_alias_eye_cache): the eyes' scenes: 1 the first (each model's set-up kept), 2 the second (reused),
    // 3 the second (made again and compared), 0 neither (between the eyes); End: the frame's eyes done (what was kept
    // forgotten); the second eyes' counts since the last call (hit, transform only, miss, checked, then the check's
    // mismatches: lerp, matrix, light, counts, instance data, smooth rows)
    void R_AliasEyeCacheBegin(int mode);
    void R_AliasEyeCacheEnd(void);
    void R_AliasEyeCacheStats(int* out, int count);
    void R_AliasFrameCacheStats(int* out, int count); // vr_alias_frame_cache_stats (questperf2)
    void R_AliasCullStats(void); // r_alias.c: vr_alias_cull_stats (the alias draws' culls since the last call, by model)
    void R_Clear(void); // gl_rmain.c: the bound scene's depth, stencil (and colour with gl_clear) cleared (vr_stereo_single.cpp)
    qboolean R_PaintAliasWounds(entity_t*    e,
                                int          numsplats,
                                const float* splats,
                                int side); // r_alias.c: into its wound mask (vr_wounds.cpp); side -1 all, 0 or 1 that side's
    qboolean R_PaintBrushWounds(entity_t* e,
                                int       numsplats,
                                const float* splats); // r_world.c: a held brush model's box into its box mask (vr_wounds.cpp)
    void     R_BModelCentre(entity_t* e, float out[3]); // r_world.c: where the middle of a brush model's box is drawn
    qboolean R_SoftSpritesPending(void); // r_sprite.c: sprites left for R_DrawSpriteModelsSoft (VR_SoftSprites)
    void R_DrawSpriteModelsSoft(GLuint distances); // r_sprite.c: them, soft, after the translucent pass (vr_particles.cpp)
    qboolean GL_GetShaderStorageRange(GLuint index, GLuint* buffer, GLintptr* offset, GLsizeiptr* size); // gl_rmisc.c
    void     V_SetupView(void); // view.c: V_RenderView without the drawing
}
