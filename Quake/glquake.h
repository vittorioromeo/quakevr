/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
Copyright (C) 2010-2014 QuakeSpasm developers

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

#ifndef GLQUAKE_H
#define GLQUAKE_H

// QVR BEGIN: includes (includes rounds) and C linkage for the C++ files
#include "q_defs.h"
#include "cvar.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"

#ifdef __cplusplus
extern "C" {
#endif
// QVR END

void VID_BeginRendering (int *x, int *y, int *width, int *height);
void VID_EndRendering (void);
void Draw_Set2D (void);

extern	int glx, gly, glwidth, glheight;

// r_local.h -- private refresh defs

// QVR: the legacy alias model size and skin limits are private to gl_model.c.
#define BACKFACE_EPSILON	0.01

extern vec3_t *r_pointfile;

void R_TimeRefresh_f (void);
void R_ReadPointFile_f (void);
texture_t *R_TextureAnimation (texture_t *base, int frame);

typedef enum {
	pt_static, pt_grav, pt_slowgrav, pt_fire, pt_explode, pt_explode2, pt_blob, pt_blob2
} ptype_t;

// !!! if this is changed, it must be changed in d_ifacea.h too !!!
typedef struct particle_s
{
// driver-usable fields
	vec3_t		org;
	byte		color;
// drivers never touch the following fields
	byte		type;
	float		spawn;
	float		die;
	vec3_t		vel;
	float		ramp;
} particle_t;


//====================================================

extern	int		r_visframecount;	// ??? what difs?
extern	int		r_framecount;
extern	mplane_t	frustum[4];

extern	qboolean use_simd;

//
// view origin
//
extern	vec3_t	vup;
extern	vec3_t	vpn;
extern	vec3_t	vright;
extern	vec3_t	r_origin;

//
// screen size info
//
extern	refdef_t	r_refdef;
extern	mleaf_t		*r_viewleaf, *r_oldviewleaf;
extern	int		d_lightstylevalue[256];	// 8.8 fraction of base light value

extern	cvar_t	r_norefresh;
extern	cvar_t	r_drawentities;
extern	cvar_t	r_drawworld;
extern	cvar_t	r_drawviewmodel;
extern	cvar_t	r_speeds;
extern	cvar_t	r_pos;
extern	cvar_t	r_waterwarp;
extern	cvar_t	r_fullbright;
extern	cvar_t	r_lightmap;
extern	cvar_t	r_wateralpha;
extern	cvar_t	r_lavaalpha;
extern	cvar_t	r_telealpha;
extern	cvar_t	r_slimealpha;
extern	cvar_t	r_litwater;
extern	cvar_t	r_dynamic;
// QVR BEGIN: r_perf_off has 30 bits, more than its float value holds exactly; release builds compile the A/B switches out
#ifdef QVR_RELEASE
#define r_perf_mask 0
#else
extern int r_perf_mask;
void R_PerfMaskChanged (cvar_t *var);
#endif
// QVR END
extern	cvar_t	r_perf_off; // QVR (questopt5-7: the renderer's speed-ups off by bit, for A/B; gl_rmain.c)
void R_AliasPosedBoxInfo_f (void); // QVR (questopt5-10: r_alias_posed_box_info; r_alias.c)
extern	cvar_t	r_novis;

extern	cvar_t	r_oit;
extern	cvar_t	r_alphasort;

extern	cvar_t	gl_clear;
extern	cvar_t	gl_polyblend;
extern	cvar_t	gl_nocolors;
extern	cvar_t	gl_finish;

extern	cvar_t	gl_playermip;

// QVR: OpenGL's state, functions, programs and buffers were here: the renderer is Vulkan's (vk/qvk.h, r_passes.h)
extern	const char	*gl_vendor;
extern	const char	*gl_renderer;
extern	const char	*gl_version;

//==============================================================================

extern	float		gl_max_anisotropy; // QVR

typedef enum
{
	ALPHAMODE_BASIC,
	ALPHAMODE_SORTED,
	ALPHAMODE_OIT,

	ALPHAMODE_COUNT
} alphamode_t;

alphamode_t R_GetAlphaMode (void);
alphamode_t R_GetEffectiveAlphaMode (void);
void R_OITStats (void); // QVR: vr_oit_stats: since the last time, the views with the OIT pass and those that drew into it
void R_SetAlphaMode (alphamode_t mode);

//johnfitz -- rendering statistics
extern int rs_brushpolys, rs_aliaspolys, rs_skypolys;
extern int rs_dynamiclightmaps, rs_brushpasses, rs_aliaspasses, rs_skypasses;

#include "q_devstats.h" // QVR: also used by the server for packet stats

//johnfitz -- moved here from r_brush.c
extern int lightmap_bytes; // QVR

#define LMBLOCK_WIDTH	256	//FIXME: make dynamic. if we have a decent card there's no real reason not to use 4k or 16k (assuming there's no lightstyles/dynamics that need uploading...)
#define LMBLOCK_HEIGHT	256 //Alternatively, use texture arrays, which would avoid the need to switch textures as often.

typedef struct lightmap_s
{
	int			xofs;
	int			yofs;
} lightmap_t;
extern lightmap_t *lightmaps;
extern int lightmap_count;	//allocated lightmaps

extern qboolean r_fullbright_cheatsafe, r_lightmap_cheatsafe, r_drawworld_cheatsafe; //johnfitz

extern float	map_wateralpha, map_lavaalpha, map_telealpha, map_slimealpha; //ericw
extern float	map_fallbackalpha; //spike -- because we might want r_wateralpha to apply to teleporters while water itself wasn't watervised

// QVR: vertex normals live in gl_model.h for use by model builders on both sides.

//johnfitz -- fog functions called from outside gl_fog.c
void Fog_ParseServerMessage (void);
float *Fog_GetColor (void);
float Fog_GetDensity (void);
void Fog_EnableGFog (void);
void Fog_DisableGFog (void);
void Fog_SetupFrame (void);
void Fog_NewMap (void);
void Fog_Init (void);

extern float r_matview[16];
extern float r_matproj[16];
extern float r_matviewproj[16];

void R_NewGame (void);
void R_FreePlayerTextures (void); // QVR: the players' coloured skins freed (a campaign switch)

#define LIGHT_TILES_X			32
#define LIGHT_TILES_Y			16
#define LIGHT_TILES_Z			32

typedef struct gpulight_s {
	float	pos[3];
	float	radius;
	float	color[3];
	float	minlight;
	// QVR BEGIN: the VR lights' shadow, spot and portal gate fields (vr/vr_lighting.cpp)
	float	shadow[4];	// QVR: xy its faces' origin in the shadow atlas (texels), z face size (0: no shadow), w kind (vr/vr_lighting.cpp)
	float	shadow2[4];	// QVR: map lights: xy faces' origin in the static atlas, z "light", w "wait"; spot lights with a shadow: x the tan of its tile's half angle
	float	spot[4];	// QVR: spot lights: xyz the direction / (cos inner - cos outer), w cos inner / (cos inner - cos outer); zero: a point light
	float gateplane[4], gatelo[4], gatehi[4], gateinverse[3][4], gateshadow[4]; // QVR: a single portal traversal
	// QVR END
} gpulight_t;

#define QVR_MARK_STILL 0x7fffffffu // QVR: the cull's leaf of a still brush model's faces: none, tested in every view (quest90, r_brush.c)
#define QVR_WORLD_LIT_SPHERES 16 // QVR: the lights the world's cull splits the lit surfaces by, at most (C4v; more: no split)

typedef struct gpulightbuffer_s {
	float		lightstyles[MAX_LIGHTSTYLES];
	gpulight_t	lights[MAX_DLIGHTS];
} gpulightbuffer_t;

typedef struct gpuframedata_s {
	float	viewproj[16];
	float	fogdata[4];
	float	skyfogdata[4];
	vec3_t	winddir;
	float	windphase;
	float	screendither;
	float	texturedither;
	float	shadowbias;		// QVR: vr/vr_lighting.cpp
	float	dlightangle;	// QVR
	vec3_t	eyepos;
	float	time;
	float	zlogscale;
	float	zlogbias;
	int		numlights;
	// QVR BEGIN: the VR shading's frame data: light contrast, parallax, liquids, blood (vr/vr_water.cpp)
	int		shadowflags;	// QVR
	float	lighttweak[4];	// QVR: lightmap contrast, its pivot (vr_light_contrast), specular intensity, normal map strength
	float	parallax[4];	// QVR: parallax mapping (vr_parallax): depth in units (0 off), distance it ends at, steps; specular anti-aliasing (vr_specular_aa)
	float	parallax2[4];	// QVR: ... the hit's refining steps (vr_parallax_refine), the cosines its grazing fade starts and ends at (vr_parallax_grazing; 0 0: none), 1: the hits' depth written (vr_parallax_depth_write)
	float	water[4];		// QVR: liquids (vr/vr_water.cpp): waves, fresnel, refraction, glints
	float	water2[4];		// QVR: lava glow, caustics, the eye in a liquid, unused
	float	causticsorigin[4];	// QVR: the liquid volume's origin (xyz)
	float	causticsscale[4];	// QVR: one over its size (xyz); w 1: the scene's distances to refract by
	float	detail[4];			// QVR: detail textures (vr/vr_detail.cpp): strength (0 off), fade start, fade end, fine octave's scale
	float	scenetone[4];		// QVR: the brightest the world and models write (1: Quake's clamp; vr/vr_tonemap.cpp), the force grab glow's colour (vr/vr_fgfx.cpp)
	float	water3[4];		// QVR: shoreline foam (vr/vr_water.cpp: vr_water_foam, 0 off), the ripples' slopes in the shading (vr_water_ripple_normal); zw your own wounds' relief, burns' and blood's (vr/vr_wounds.cpp)
	float	retrolight[6][4];	// QVR: retro lighting (vr/vr_retrolight.cpp, VR_RetroLightFrameData; all 0: off)
	float	ripple[4];			// QVR: splash ripples (vr/vr_water.cpp: vr_water_ripples): how many, their speed, wave number, the share in the geometry
	float	rippleat[32][4];	// QVR: ... each's centre (xy), surface height (z), age in seconds (w)
	float	rippleamp[8][4];	// QVR: ... each's height now, in units
	float	decalclock[4];	// QVR: the decals on the world (vr/vr_decals.cpp: VR_DecalsFrame): now on their clock, vr_decal_life, on
	float	watercube[4];		// QVR: water reflections (vr/vr_envmap.cpp: vr_water_reflections): the water cube's centre (xyz), strength (w, 0 off)
	float	watercube2[4];		// QVR: ... the height of the surface it is for, how far from its centre it fades out, its sharpest mip level read, its last
	float	portalplane[8][4];		// QVR: teleporters (vr/vr_portals.cpp: vr_portals): the side shown in this view, its plane (normal, distance)
	float	portalmin[8][4];		// QVR: ... its box (xyz), how much of the view through it is shown (w, 0 none)
	float	portalmax[8][4];		// QVR: ... its box (xyz)
	float	portaluv[4]; // QVR: scene viewport pixels to portal composite pixels
	float	teleportlook[4]; // QVR: starry surface size and opacity
	float	ambient[4];		// QVR: the baked light's own fill light (vr_ambient_light): x is the share of Quake's full light added to the lightmap before its contrast (vr/vr_lighting.cpp, shaders/world/world.frag)
	float	permdecals[4];	// QVR: the permanent decals' layer (vr/vr_permdecals.cpp: VR_PermDecalsFrame): on, slots a row, one over the atlas's side
	float	parallax3[4];	// QVR: parallax mapping, more: where the surface's polygon sits in the relief (0 its top, 1 its bottom: the world's); [1] the depth write's split, unused
	float	decalcarve[4];	// QVR: the carved decals (vr/vr_decals.cpp: VR_DecalCarveFrame): the depth's multiplier (0 off), the rim's, the most steps, flat past this far
	float	foam[3][4];		// QVR: the shoreline foam's look, each liquid's (vr/vr_water.cpp foamLook: 0 water, 1 lava, 2 slime): opacity (0 off), frequency, strength, unused
	float	foamcolor[3][4];	// QVR: ... its colour (rgb); the w's: the moon's direction (vr_water.cpp moonGlint)
	float	foambreath[3][4];	// QVR: ... its breathing: how much, how fast, how unevenly, unused
	float	bloodinfo[4];	// QVR: blood in the liquids (vr/vr_water.cpp: vr_water_blood): how many clouds; how much the marks' blood follows the relief (VR_BloodReliefFrame); unused
	float	bloodat[16][4];	// QVR: ... each's centre (xy), surface height (z), radius now (w)
	float	bloodamp[4][4];	// QVR: ... each's strength now
	float	sceneviewport[4];	// QVR: the scene's viewport in its targets' pixels (R_SceneViewport; vr/vr_water.cpp VR_WaterView): the refraction's and the scene distances' reads kept in it
	float	lightmapscale[4];	// QVR (brushgrow): the world vertices' lightmap coordinates' scale to the texture now (R_LightmapVScale: y, after a growth in place), unused zw
	float	carvelook[8][4];	// QVR: carvetex (8: QVR_GEOMOD_LOOKS, asserted in R_SetupView), the carved insides' tuned looks (vr/vr_geomod_rock.cpp VR_GeomodLooksFrame): saturation, colour scale, colour offset, uv scale; a call's QVR_CF_LOOK names its row
	float	gatepicture[4][4];	// QVR: the hub gate's picture (vr/vr_gatepicture.cpp): its eye (xyz), how much of it shows (w, 0 none); the gate's box; its edge's glow (rgb, how strong)
	float	wind[6][4];	// QVR: the map's gusts of wind (vr/vr_wind.cpp VR_WindFrame), the grass's, the moss's, the boughs', the dust's
	float	flash[3][4];	// QVR: lightning (vr/vr_lightning.cpp VR_LightningFrame; all 0: none alight)
	float	bolt[31][4];	// QVR: ... its bolt's pieces (QVR_BOLT_SEGMENTS, asserted where the frame's block is written)
	float	bloodsheen[4];	// QVR: wet/glossy blood decal sheen (vr/vr_decals.cpp VR_BloodSheenFrame): min, max, dry seconds, enabled
	// QVR END
} gpuframedata_t;

// QVR BEGIN: normal maps for the VR lighting (gl_texmgr.c, vr/vr_extmaps.cpp)
struct gltexture_s *TexMgr_ShareNormalMap (struct gltexture_s *base, const char *name, int kind); // QVR: an authored file's texture already made for another skin
struct gltexture_s *TexMgr_NormalMap (struct gltexture_s *glt); // its normal map, or a flat one
struct gltexture_s *TexMgr_LoadExtNormalMap (struct gltexture_s *base, const char *name, int width, int height, byte *data,
	int worldwidth); // QVR: an external pack's normal map for base (vr/vr_extmaps.cpp), not made its own; data NULL: only one already made
qboolean TexMgr_IndexedSmooth (void); // Quake's own textures filtered smoothly (only then do they get heights)
void TexMgr_PuddleLevels_f (void); // QVR: vr_weather_grounds
qboolean TexMgr_NormalMapWaterOnly (const struct gltexture_s *nm); // QVR: its heights are only for the wet ground's water (VR_PuddleHeights)
int TexMgr_HeightSlot (const struct gltexture_s *nm); // QVR: CPU relief cache
void TexMgr_ReadHeights (struct gltexture_s *nm);
const float *TexMgr_PuddleLevels (const struct gltexture_s *nm); // QVR: the water's levels on a world normal map (VR_PuddleLevels)
int TexMgr_NormalMapGenerated (const struct gltexture_s *nm); // QVR: a normal map's verified generated components (vr/vr_pbr.cpp: 1 normal, 2 height), resolved when it was made

// QVR END
extern gpulightbuffer_t r_lightbuffer;
extern gpuframedata_t r_framedata;

void R_AnimateLight (void);
struct r_view_s;
void R_RestoreViewEntities (void); // QVR: undo R_AddShadowStatics
void R_AddShadowStatics (const struct r_view_s *views, int count); // QVR: round PVS, before R_MarkSurfaces
void R_MarkSurfaces (const struct r_view_s *v); // QVR: the view: its eyes, its frustum
// QVR BEGIN: the world's cull and lit splits for the VR lights and the ES profile
const byte *R_ViewVis (void); // QVR: the PVS R_MarkSurfaces chose for the view (VR_WorldLightsCheck)
void R_MarkSurfacesLate (void); // QVR: the world split by the lights that reach it, after R_PushDlights (C4v: the split by surface)
int R_RuntimeVertexCmd (int cmd); // QVR (geomodbatch): the command a runtime brush command's vertices name (-1: none; r_brush.c)
void R_WorldLitLeavesBuild (void); // QVR: the world leaves' boxes for the split's lit commands (C4w, r_world.c)
// QVR END
qboolean R_CullBox (vec3_t emins, vec3_t emaxs);
qboolean R_CullBoxPlanes (const mplane_t *planes, vec3_t emins, vec3_t emaxs); // QVR: shadow faces
qboolean R_CullModelForEntity (entity_t *e);
// QVR: R_EntityMatrix moved to mathlib.h
// QVR BEGIN: drawn-move debugging and continuous move lerps (vr_stealth.cpp)
int VR_DebugDrawnOn (void); // QVR: vr_debug_drawn_moves set: some models' drawn moves are logged (vr_stealth.cpp)
void VR_DebugDrawnRestart (const entity_t *e, int moved); // QVR: a new move lerp starts (moved: its origin changed, not only its angles)
void VR_DebugDrawnMove (const entity_t *e, const float *drawn, float yaw); // QVR: where it is drawn this frame, its way
int VR_DebugLiftOn (void); // QVR: vr_debug_lift: riders sinking into a moving lift measured (vr_stealth.cpp)
void VR_DebugLiftDrawn (const entity_t *e, const float *drawn); // QVR: a model drawn this frame, where (a monster on a lift)
float VR_ViewLiftRise (float rise, float frametime); // QVR: V_CalcRefdef: the part of this frame's rise a lift carried (followed at once, not smoothed as a step; vr_view_lift_follow)
float R_MoveLerpBlend (const entity_t *e);
void R_MoveLerpStart (const entity_t *e, vec3_t origin, vec3_t angles); // QVR: where a move begun this frame starts from (where the last one is drawn)
int VR_MoveLerpContinuous (void); // QVR: vr_monster_lerp_continue (vr_stealth.cpp) // QVR: how far along its move from previousorigin to currentorigin a stepping entity is drawn now
float R_FrameLerpFinish (const entity_t *e); // QVR: when its frame lerp (from lerpstart) ends, with LERP_FINISH
void VR_DrawnLerpSample (const entity_t *e, int pose1, int pose2, float blend, const float *origin, const float *angles); // QVR: vr_drawnlerp_watch's frame (vr_hitmodel_diag.cpp)
// QVR END

void R_InitParticles (void);
void R_DrawParticles_ShowTris (void); // QVR: regular particles via the scene hooks in r_passes.h
void CL_RunParticles (void);
void R_ClearParticles (void);

void R_TranslatePlayerSkin (int playernum);
void R_TranslateNewPlayerSkin (int playernum); //johnfitz -- this handles cases when the actual texture changes

qboolean R_BModelPortalSplit (entity_t *ent); // QVR: a brush prop drawn split by a teleporter (kept by R_SortEntities)
void R_DrawBrushModels_SkyLayers (entity_t **ents, int count);
void R_DrawBrushModels_SkyCubemap (entity_t **ents, int count);
void R_DrawBrushModels_SkyStencil (entity_t **ents, int count);
void R_DrawAliasModels (entity_t **ents, int count);
struct r_view_s;
void R_AliasEyesTestInit (void); // QVR: vr_alias_eyes (vr/iw/r_alias_eyestest.c)
void R_AliasEyesTestFrame (const struct r_view_s *of); // QVR: ... after a view was drawn
// QVR BEGIN
void R_AliasShadowClip (const float plane[4]); // QVR: the shadow maps' casters cut by a light's exit plane from now on (NULL: none)
qboolean R_IsViewModelVisible (void);
entity_t **R_AliasSortByProgram (entity_t **ents, int count); // QVR (questopt5-8)
void R_AliasSortDone (entity_t **list); // QVR
int R_AliasDrawsFirst (entity_t *e); // QVR: drawn before the world in the opaque pass (VR_AliasPlayerFirst, vr_alias_near_first; 2 before the 1s)
// QVR END
void R_DrawBrushModels_ShowTris (entity_t **ents, int count);
void R_DrawAliasModels_ShowTris (entity_t **ents, int count);
void R_DrawAliasModels_Xray (entity_t **ents, int count); // QVR: outlined through walls (vr/vr_arenaxray.cpp)
void R_DrawSpriteModels_ShowTris (entity_t **ents, int count);
void R_DrawAliasModels_ShowSkel (entity_t **ents, int count);

entity_t **R_GetVisEntities (modtype_t type, qboolean translucent, int *outcount);

// Debug drawing
void R_SetDebugGeometryZTest (qboolean ztest);
void R_EmitLine (const vec3_t a, const vec3_t b, uint32_t color);
void R_EmitWirePoint (const vec3_t origin, uint32_t color);
void R_EmitWireBox (const vec3_t mins, const vec3_t maxs, uint32_t color);
void R_EmitArrow (const vec3_t from, const vec3_t to, uint32_t color);
void R_FlushDebugGeometry (void);

void R_ClearBoundingBoxes (void);

#define MAX_BMODEL_INSTANCES	1024 // QVR: (a call's: gather_indirect.comp has it too)

#include "vr/vr_brush_draw.h" // QVR: also used when building runtime brush batches.

// QVR BEGIN: uint32_t, not OpenGL's type
typedef struct bmodel_gpu_marksurf_s {
	uint32_t		packedleafsky; // bit 0=sky; bits 1..31=leafindex
	uint32_t		surfindex;
} bmodel_gpu_marksurf_t;

typedef struct bmodel_gpu_surf_s {
	vec4_t		plane;
	uint32_t		framecount;
	uint32_t		texnum;
	uint32_t		numedges;
	uint32_t		firstvert;
	vec3_t		mins;
	uint32_t		padding0;
	vec3_t		maxs;
	uint32_t		padding1;
} bmodel_gpu_surf_t;
// QVR END

void R_BuildLightmaps (void); // QVR: Vulkan lightmap storage

// QVR BEGIN: Vulkan mesh storage
void R_DeleteBModelBuffers (void);
void R_BuildBModelVertexBuffer (void);
void R_BuildBModelMarkBuffers (void);
int R_CulledCommands (void); // QVR: the commands the world's GPU cull fills: the world's and the still brush models' (quest90)
void RMesh_LoadVertexBuffer (qmodel_t *m, aliashdr_t *hdr);
void RMesh_LoadVertexBuffers (void);
void RMesh_DeleteVertexBuffers (void);
void RMesh_DeleteVertexBuffer (qmodel_t *m); // QVR: one model's (Mod_ReloadAliasModel)
void RMesh_PoolInit (void); // QVR (questopt5-12): the alias mesh pools' cvar and command (r_alias_pool, r_alias_pool_info)
// QVR END

int R_LightPoint (vec3_t p, float ofs, lightcache_t *cache);
// QVR BEGIN
int R_LightPointColor (vec3_t p, float ofs, lightcache_t *cache, vec3_t color); // QVR (jobpool): into `color`, thread-safe
int R_LightPointStyles (const qmodel_t *world, vec3_t p, float ofs, lightcache_t *cache, vec3_t color, const int *stylevalues); // QVR (geomodperf2): ... the styles' levels given, of `world`
qboolean R_SurfaceHoldsPoint (const msurface_t *surf, const float *p); // QVR: light sampled only on a face that holds the point (gl_rlight.c)
qboolean R_SurfaceHoldsPointOf (const qmodel_t *world, const msurface_t *surf, const float *p); // QVR: the same of a given world model
// QVR END

#define WORLDSHADER_SOLID		0
#define WORLDSHADER_ALPHATEST	1
#define WORLDSHADER_WATER		2

#define ALIASSHADER_STANDARD	0
#define ALIASSHADER_DITHER		1
#define ALIASSHADER_NOPERSP		2

// QVR: the start's pipelines are still being made (vr/vr_shaderload.cpp): nothing draws, the frames show the loading panel
void VID_LoadingSize (int *w, int *h); // QVR: the loading panel's frames in the window (gl_vidsdl.c)
void VID_LoadingSwap (void); // QVR
void VID_ReadLastFrame (int x, int y, int w, int h, void *rgb); // QVR: pixels of the last frame drawn, presented or not (screenshot)
void VID_ReadPicture (qvk_image picture, int x, int y, int w, int h, void *rgb); // QVR: the same of another image; what lies beyond its edges is black
qboolean VID_FrameBegun (void); // QVR: between VID_BeginRendering and VID_EndRendering: the core's frame isn't anybody else's to end
int VID_LastFrameInFront (void); // QVR: that frame was presented
unsigned VID_LoadingLastFrame (void); // QVR: the last frame drawn (0: none yet), in the window's image (the panel's backdrop)
// QVR END
// QVR BEGIN
// (qtune) the models' forms without the fullbright texture's read (a batch whose skins have none: vr_gl_alias_nofb), without
// the dynamic lights' loop (lights all added flat on the CPU: vr_gl_alias_flat), the lean form's lights by vertex (vr_models_lean 2)
enum { ALIASVAR_NOFB = 1, ALIASVAR_FLAT = 2, ALIASVAR_LEANVLIGHT = 4 };
int R_AliasShaderMode (void); // QVR: r_alias.c: the models' ALIASSHADER_* for the software emulation's settings
void R_BModelCallTextures (texture_t *t, gltexture_t *out[4]); // QVR: a world call's four maps as the bound path binds them (r_world.c)
void R_WorldFragments_f (void); // QVR: vr_world_fragments (r_world.c)
void R_WorldCulled_f (void); // QVR: vr_world_culled (r_world.c)
struct r_view_s;
void R_ViewFromRefdef (struct r_view_s *v); // QVR: gl_rmain.c: the view of r_refdef, without its targets (vr/vr_stereo.cpp's)
qboolean R_HideBegin (const struct r_view_s *views, int count, qboolean early); // QVR: gl_rmain.c: what the world hides from a round's views; early: from the next round's
void R_RenderRound (struct r_view_s *views, int count); // QVR: gl_rmain.c: views drawn as one round (R_DrawRound and what is round it)
void R_StereoViewMatrices (float proj[16], float view[16], float viewproj[16]); // QVR: the current eye's, from r_refdef
// QVR END

// QVR BEGIN: the sizes of the window's targets (gl_rmain.c R_SizeWindowTargets; the images are the cameras', made as they are drawn into);
// an eye's while it is drawn (vr/vr_stereo.cpp useSamples)
typedef struct glframebufs_s {
	int				max_samples; // the device's

	struct {
		int			samples;
	}				scene;

	int				width, height; // the composite's: vid's as they were chosen, not the tile's of a seat that draws
	int				scene_width, scene_height; // the scene's: larger with vr_flat_render_scale above 1 (VR_SceneTargetFactor)
	float			scene_factor;
	qboolean		token; // the window's, a token's size as nothing shows it (VR_WindowTargetsToken)
	int				format; // qvk_format: the scene's and the composite's colours
} glframebufs_t;

extern glframebufs_t framebufs;
void R_SizeWindowTargets (void); // QVR: chosen again: the window's size, a setting of theirs, or its being shown changed
// QVR END

void R_SceneDrawnSize (int *w, int *h); // QVR (flatscale): the part of the scene targets the view is drawn in (r_refdef.vrect / r_refdef.scale)

struct r_view_s;
void R_EyeMatrices (const struct r_view_s *v, int eye, float proj[16], float view[16]); // QVR: gl_rmain.c: an eye's own out of a view (r_passes.h)
void R_ClustersBoth_f (void); // QVR: gl_rlight.c: vr_clusters_both (developer builds)

// QVR BEGIN: Vulkan palette buffers
void RPalette_CreateResources (void);
void RPalette_DeleteResources (void);
void RPalette_UpdateLookupTable (void);
int RPalette_Postprocess (void);
// QVR END

// QVR: alias mesh construction is private to the model loader.

typedef struct skybox_s
{
	char			name[256];
	float			wind_dist;
	float			wind_yaw;
	float			wind_pitch;
	float			wind_period;
	gltexture_t		*textures[6];
	gltexture_t		*cubemap;
	byte			*cubemap_pixels;
	void			**cubemap_offsets;
} skybox_t;

extern skybox_t		*skybox;

void Sky_Init (void);
void Sky_ClearAll (void); // QVR: sky drawing via R_Sky_Draw (r_passes.h)
void Sky_NewMap (void);
void Sky_LoadTexture (qmodel_t *m, texture_t *mt);
void Sky_LoadTextureQ64 (qmodel_t *m, texture_t *mt);
void Sky_LoadSkyBox (const char *name);
void Sky_SetupFrame (void);
qboolean Sky_IsAnimated (void);

qboolean R_NeedsSceneEffects (void); // QVR
qboolean R_NeedsPostprocess (void);
void R_PostProcess (void);

float R_WaterAlphaForTextureType (textype_t type);
// QVR BEGIN: liquid alphas; the profiler's wrappers (vr_profile_report); C linkage
void R_UpdateLiquidAlpha (void); // QVR: the liquids' alphas from the settings, the map's vis and keys (gl_rmisc.c)

#include "vr/vr_profile.h"
#ifdef __cplusplus
}
#endif
// QVR END
#endif	/* GLQUAKE_H */
