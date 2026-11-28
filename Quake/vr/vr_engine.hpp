// vr_engine.hpp -- lets the C++ VR module use the (C) engine headers.
//
// Always include this instead of quakedef.h from VR sources. glm is included first because
// the engine defines function-like macros (DotProduct, VectorCopy, ...) that must not leak
// into glm's templates. Every engine symbol the module uses that no engine header declares is
// declared here, so that this file lists what a port to another engine must provide besides the
// headers (docs/vr-port/PORTING.md).

#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

// Only the SDL parts the engine headers use (quakedef.h): a file that calls SDL includes "SDL.h" itself.
#ifndef QVR_ENGINE_SDL_CORE
#define QVR_ENGINE_SDL_CORE
#endif

extern "C" {
#include "quakedef.h"
#include "Zancle/Base/SizeT.hpp"

// Engine symbols that no engine header declares.
extern cvar_t r_particles; // r_part.c: particle effects enabled
extern cvar_t sv_gravity;							// sv_phys.c
extern cvar_t sv_maxvelocity;						// sv_phys.c
extern cvar_t sv_friction, sv_stopspeed, sv_nostep;	// sv_phys.c (vr_predict.cpp: the walk's rules)
extern cvar_t sv_edgefriction, sv_accelerate, sv_maxspeed; // sv_user.c
extern cvar_t gl_overbright_models; // gl_rmain.c (vr_humlook.cpp: the light a model is drawn in, the shader doubling it)
extern kbutton_t in_forward, in_back, in_moveright, in_moveleft, in_up, in_down; // cl_input.c: the move buttons, so a tool reads the same +forward a hand presses (vr_weaponstudio.cpp's flown camera)
extern kbutton_t in_jump, in_left, in_right, in_lookdown; // cl_input.c: the jump and the keyboard turn and look (vr_flycam.cpp: the fly camera's up, its test's turn)
int ED_FindFieldOffset (const char *name);			// pr_edict.c
dfunction_t *VR_ED_FindFunction (const char *fn_name);	// pr_edict.c (vr_ad.cpp)
trace_t SV_ClipMoveToEntity (edict_t *ent, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end); // world.c
int S_KnownSfxCount (void);							// snd_dma.c (vr_limits)
int S_KnownSfxMax (void);							// snd_dma.c
void S_SfxMemory (int *loaded, int *heldBytes, int *fullBytes);	// snd_dma.c (vr_snd_bench)
void S_FlushSfxNamed (qboolean (*match) (const char *name));	// snd_dma.c: the matching sounds' samples freed, loaded again as they next play (vr_voice)
int Mod_KnownCount (void);							// gl_model.c
qmodel_t *Mod_KnownModel (int i);					// gl_model.c: the i-th known model, NULL past them (vr_modelwatch.cpp)
int Mod_KnownMax (void);							// gl_model.c
qboolean Mod_CheckFullbrights (byte *pixels, int count);	// gl_model.c (vr_modelload.cpp)
int TexMgr_Count (void);							// gl_texmgr.c
int TexMgr_Max (void);								// gl_texmgr.c
unsigned int TexMgr_FreeCount (void);				// gl_texmgr.c: textures freed so far (a cached gltexture_t* is stale once it moves)
void TexMgr_ReloadImagesNamed (const char *prefix);	// gl_texmgr.c: the textures whose names start with `prefix` uploaded again (vr_sights.cpp)
int Draw_CachedPicsMax (void);						// gl_draw.c
extern int menu_numcachepics;						// gl_draw.c
int Cmd_AliasCount (void);							// cmd.c
int Cmd_CommandCount (void);						// cmd.c
extern int num_temp_entities;						// cl_tent.c
extern qboolean scr_drawloading;					// gl_screen.c
extern qboolean scr_drawdialog;						// gl_screen.c
extern cvar_t crosshair;							// gl_screen.c
void BGM_Pause (void);								// bgmusic.c (bgmusic.h: the runtime's menu pausing the game)
void BGM_Resume (void);								// bgmusic.c
qboolean BGM_TrackAvailable (int track);			// bgmusic.c: whether that track would play (vr_progs.cpp)
extern cvar_t r_lerpmodels;							// r_alias.c
extern cvar_t r_lerpmove;							// gl_rmain.c
extern cvar_t gl_farclip;							// gl_rmain.c
extern cvar_t vid_fsaa;								// gl_vidsdl.c
extern cvar_t r_oit;								// gl_rmain.c
extern GLuint gl_bmodel_vbo;						// r_brush.c
extern za::SizeT gl_bmodel_vbo_size;					// r_brush.c: its size in bytes (glvert_t each)
extern int gl_bmodel_litcmd_first;					// r_brush.c: the world's lit commands (C4v; -1 none)
extern gltexture_t* lightmap_texture;				// r_brush.c: the map's lightmaps
extern vec3_t lightcolor;							// gl_rlight.c: R_LightPoint's light (vr_coil.cpp)
void R_SetupAliasLighting (entity_t *e);			// r_alias.c: a model's light into lightcolor (vr_humlook.cpp's glowtest, undrawn)
extern gltexture_t* lux_texture;					// r_brush.c: the map's light directions (deluxemaps), or NULL
extern gltexture_t* char_texture;					// gl_draw.c
extern char com_gamenames[];						// common.c
byte *Image_LoadImage (const char *name, int *width, int *height, enum srcformat *fmt); // image.c (image.h hides it from C++)
void M_DrawSlider (int x, int y, float range, const char *desc);	// menu.c
void M_DrawArrowCursor (int cx, int cy);			// menu.c
qboolean SV_RunThink (edict_t *ent);				// sv_phys.c
int SV_FlyMove (edict_t *ent, float time, trace_t *steptrace);
void SV_CheckStuck (edict_t *ent);
qboolean SV_CheckWater (edict_t *ent);
void SV_WalkMove (edict_t *ent);
void SV_CheckVelocity (edict_t *ent);
void SV_CheckWaterTransition (edict_t *ent);
void SV_Impact (edict_t *e1, edict_t *e2);
entity_t *CL_NewTempEntity (void);				// cl_tent.c: a visedict for this frame (after CL_UpdateTEnts)
int Con_NotifyLine (int age, const char **text, int *length, double *seconds, int *server); // console.c: a notify line (the wrist gadget's log)
int Cvar_Count (void);								// cvar.c
void Sbar_SortFrags (void);							// sbar.c: the scoreboard's order (the wrist gadget's scoreboard page)
extern int fragsort[];								// sbar.c: its slots, by frags (Sbar_SortFrags)
extern int scoreboardlines;							// sbar.c: how many
int Sbar_ColorForMap (int m);						// sbar.c: a shirt or trousers colour's palette index
void Key_Console (int key);							// keys.c: a key in the console's line (the VR Console page)
void Char_Console (int key);						// keys.c: a letter typed into it
extern char *con_text;								// console.c: the console's text (the VR Console page)
extern int con_current, con_linewidth;				// console.c
extern char key_tabpartial[MAXCMDLINE];				// console.c: Tab completion's partial word
za::SizeT Draw_PicBytes (void);						// gl_draw.c: the bytes a pic made by Draw_ReplacePic takes
void Draw_ReplacePic (qpic_t *pic, const char *name, int width, int height, byte *data); // gl_draw.c: a lasting pic of 8-bit data
void Draw_ReplacePicRGBA (qpic_t *pic, const char *name, int width, int height, int texwidth, int texheight,
	const unsigned *data, qboolean smooth); // gl_draw.c: the same of RGBA texels (texwidth x texheight drawn width x height)
int Mod_ReloadAliasModels (qboolean (*match) (const char *name, void *ctx), void *ctx); // gl_model.c (vr_model_reload)
void TexMgr_ReloadAlphaTested (void);				// gl_texmgr.c: as vr_alpha_coverage changes
int TexMgr_FileTextureHashes (void (*fn) (void *ctx, const char *name, unsigned hash), void *ctx); // gl_texmgr.c: the file-read textures, their texels hashed (vr_classic_roundtrip_test)
gltexture_t *TexMgr_LoadNormalMap (gltexture_t *base, const char *name, int width, int height, enum srcformat format,
	byte *data, const char *source_file, src_offset_t source_offset, int kind, int worldwidth); // gl_texmgr.c: a texture's normal map (VR_LoadNormalMap)
qboolean TexMgr_NormalMapAuthored (gltexture_t *glt); // gl_texmgr.c: whether its normal map is an authored file's (NORMALMAP_FILE)
int TexMgr_NormalMapParallax (gltexture_t *glt);	// gl_texmgr.c: its normal map's heights: 0 none, 1 made ones, 2 an authored file's alpha
void R_RestoreTranslucentTarget (void);			// gl_rmain.c: the translucent pass's framebuffer and viewport again
void R_SetupGL (void);								// gl_rmain.c: the scene's framebuffer and viewport again (after a pass of vr_water.cpp's or vr_haze.cpp's)
void R_SceneViewport (int viewport[4]);					// gl_rmain.c: the viewport R_SetupGL sets (x, y, width, height), without a glGet
void R_GetEntityBounds (const entity_t *e, vec3_t mins, vec3_t maxs); // gl_rmain.c: its box as R_CullModelForEntity tests it
void R_DrawAliasModelsDepth (entity_t **ents, int count); // r_alias.c: depth only (the shadow maps' casters)
// r_alias.c: the same, each drawn once into all its faces (faces[i]'s bits; faceviewproj: 6 matrices; vr_shadow_layered)
void R_DrawAliasModelsDepthLayered (entity_t **ents, const unsigned char *faces, int count, const float *faceviewproj);
void R_AliasDepthCacheBegin (qboolean on); // r_alias.c: a pass over the shadow maps' lights: each caster set up once in it
void R_AliasDepthCacheEnd (void);
void R_AliasDepthCacheStats (int *hits, int *misses); // r_alias.c: the set-ups reused and made since the last call
// r_alias.c (vr_shadow_setup_share): 1 the casters' whole instances shared by the pass's lights, their depth draws without
// textures, the first eye's transforms taken from the pass; 2 the same, the first eye's worked out again and compared;
// 0 neither. Stats: the first eyes' transforms taken, checked and found different since the last call.
void R_AliasDepthShare (int mode);
void R_AliasDepthShareStats (int *taken, int *checked, int *bad);
// r_alias.c (vr_alias_eye_cache): the eyes' scenes: 1 the first (each model's set-up kept), 2 the second (reused), 3 the
// second (made again and compared), 0 neither (between the eyes); End: the frame's eyes done (what was kept forgotten);
// the second eyes' counts since the last call (hit, transform only, miss, checked, then the check's mismatches: lerp,
// matrix, light, counts, instance data, smooth rows)
void R_AliasEyeCacheBegin (int mode);
void R_AliasEyeCacheEnd (void);
void R_AliasEyeCacheStats (int *out, int count);
void R_AliasFrameCacheStats (int *out, int count); // vr_alias_frame_cache_stats (questperf2)
void R_AliasCullStats (void); // r_alias.c: vr_alias_cull_stats (the alias draws' culls since the last call, by model)
void R_Clear (void); // gl_rmain.c: the bound scene's depth, stencil (and colour with gl_clear) cleared (vr_stereo_single.cpp)
qboolean R_PaintAliasWounds (entity_t *e, int numsplats, const float *splats, int side); // r_alias.c: into its wound mask (vr_wounds.cpp); side -1 all, 0 or 1 that side's
qboolean R_PaintBrushWounds (entity_t *e, int numsplats, const float *splats); // r_world.c: a held brush model's box into its box mask (vr_wounds.cpp)
void R_BModelCentre (entity_t *e, float out[3]); // r_world.c: where the middle of a brush model's box is drawn
qboolean R_SoftSpritesPending (void);				// r_sprite.c: sprites left for R_DrawSpriteModelsSoft (VR_SoftSprites)
void R_DrawSpriteModelsSoft (GLuint distances);		// r_sprite.c: them, soft, after the translucent pass (vr_particles.cpp)
qboolean GL_GetShaderStorageRange (GLuint index, GLuint *buffer, GLintptr *offset, GLsizeiptr *size); // gl_rmisc.c
int NUM_FOR_EDICT_CHECKED (const edict_t *e);		// pr_edict.c: -1 instead of a Host_Error
void V_SetupView (void);							// view.c: V_RenderView without the drawing
void SV_AreaEdicts (const float *mins, const float *maxs, edict_t **list, int *listcount, int listspace); // world.c: the linked edicts whose boxes touch mins..maxs
void SV_AreaEdictsUnordered (const float *mins, const float *maxs, edict_t **list, int *listcount, int listspace); // world.c: the same, in no order
void SV_AreaRadiusCandidates (const float *mins, const float *maxs, edict_t **list, int *listcount, int listspace); // world.c: the same by the boxes as linked (findradius)
int SV_HullPointContents (hull_t *hull, int num, vec3_t p); // world.c: the ledge map (vr_ledges.cpp)
void Z_Usage (za::SizeT *used, za::SizeT *peak, za::SizeT *count);	// zone.c: the zone's bytes in use (headers included), most ever, blocks in use (vr_limits)
void Hunk_Usage (int *used, int *peak, int *blocks); // zone.c: the hunk's bytes (headers included), most ever, blocks (vr_limits)
void Cache_Usage (za::SizeT *used, za::SizeT *peak, int *entries); // zone.c: the cache's bytes, most ever, entries (vr_limits)
}

