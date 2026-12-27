/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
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

//r_alias.c -- alias model rendering

// QVR BEGIN: includes (includes rounds: quakedef.h split)
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "protocol.h"
#include "console.h"
#include "cmd.h"
#include "vid.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "vr/vr_profile.h"
#include "glquake.h"
#include "host.h"
#include "vk/qvk.h"
#include "qvk_programs.h"
#include "r_passes.h"
#include "vr/vr_retro.h"
#include "vr/vr_tracy.h" // QVR: profiling scopes (compiled out of normal builds)
#include "vr/vr_api_fs.h"
#include "vr/vr_api_proto.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
#include "vr/vr_alias_caster.h" // QVR: sorted layered shadow casters
// QVR END

extern cvar_t gl_overbright_models, gl_fullbrights, r_lerpmodels, r_lerpmove; //johnfitz
extern cvar_t scr_fov, cl_gun_fovscale, cl_gun_x, cl_gun_y, cl_gun_z;
extern cvar_t r_showtris; // QVR: was r_oit
void R_GetEntityBounds (const entity_t *e, vec3_t mins, vec3_t maxs); // QVR: (gl_rmain.c)

//up to 16 color translated skins
gltexture_t *playertextures[MAX_SCOREBOARD]; //johnfitz -- changed to an array of pointers

// QVR: the shared normal table lives in alias_settings.c.

typedef enum { ALIAS_STANDARD, ALIAS_SHOWTRIS, ALIAS_SHOWSKEL, ALIAS_DEPTH, ALIAS_XRAY, } aliasmode_t; // QVR: ALIAS_DEPTH, the shadow maps' casters (depth only: no lighting); ALIAS_XRAY, an outline through walls (R_DrawAliasModels_Xray)

extern vec3_t	lightcolor; //johnfitz -- replaces "float shadelight" for lit support

static float	entalpha; //johnfitz
// QVR BEGIN: the depth and outline passes' state (aliasdepth, aliasxray)
static qboolean	aliasdepth; // QVR: drawing the shadow maps' casters (R_DrawAliasModelsDepth)
static qboolean	aliasxray; // QVR: drawing models' outlines through walls (R_DrawAliasModels_Xray)
static int		aliasnear; // QVR: the batch's VR_AliasNearEye flags (1 depth clamp, 2 both sides)
// QVR (drawcalls): why the batch was drawn (vr_gl_passes' alias rows): 0 the list's end, else ALIASBREAK_* (the next
// model's difference); R_Alias_CanAddToBatch's result
enum { ALIASBREAK_NONE, ALIASBREAK_FULL, ALIASBREAK_MODEL, ALIASBREAK_SKIN, ALIASBREAK_COLORS, ALIASBREAK_MIRROR,
	ALIASBREAK_POSED, ALIASBREAK_PREPASS, ALIASBREAK_FORM, ALIASBREAK_NEAR, ALIASBREAK_PORTAL };
static int aliasbatchbreak; // seat-shared: the batch being drawn's ALIASBREAK_* (one pass at a time)
qboolean		r_alias_opaque_pass; // QVR: R_DrawEntitiesOnList's opaque pass is drawing (vr_debug_alias_first; questperf2) // seat-shared: a debug probe's pass flag
static int		aliasneeds; // QVR: the per-model features the batch's instances turn on (VR_AliasPlainNeeds: glprogs.alias_plain)
// QVR: a shadow map's casters drawn once into all the light's faces they reach (R_DrawAliasModelsDepthLayered): the
// faces of the entity being added (bit f: face f, its viewport f), NULL one face at a time (R_DrawAliasModelsDepth)
static const alias_caster_t *aliasfaces; // QVR: current layered caster
// QVR END

//johnfitz -- struct for passing lerp information to drawing functions
// QVR: lerpdata_t moved to vr/vr_api_render.h (aliaspool2: vr_aliasprep.cpp keeps a copy of a model's run ahead)
//johnfitz

#define MAX_ALIAS_INSTANCES 256

typedef struct aliasinstance_s {
	float		worldmatrix[12];
	vec3_t		lightcolor;
	float		alpha;
	int32_t		pose1;
	int32_t		pose2;
	float		blend;
	int32_t		padding;
	vraliasinstance_t	vr; // QVR: Quake VR's (vr_api_render.h: VR_AliasInstance)
	uint32_t	textures[8]; // QVR: what it samples (qvk_tex, in instances.glsl's order: R_AliasTextures), set at the draw
	int32_t		motion[4]; // QVR: temporal AA's vertex slots (VR_TemporalAliasMotion; the shader's Motion)
} aliasinstance_t;
// QVR: the shader's InstanceData
_Static_assert (sizeof (aliasinstance_t) == sizeof (qvk_data_alias_InstanceBuffer) && offsetof (aliasinstance_t, vr) == offsetof (qvk_data_alias_InstanceBuffer, LightDir)
	&& offsetof (aliasinstance_t, textures) == offsetof (qvk_data_alias_InstanceBuffer, Textures), "alias/instances.glsl");

typedef struct { // the head of the shader's InstanceBuffer (alias/instances.glsl)
	float	dlightsflat; // QVR (C5h): the shader's BatchDlightsFlat: 1 the batch's dynamic lights added flat on the CPU (your body, vr_gl_alias_body 2)
	float	_flatpad[3];
	vec4_t	fog;
	float	dither;
	// QVR BEGIN: the shader's flat FOV numbers; the mesh pools' base vertex and bases (questopt5-12)
	float	flatfov[3]; // QVR: the shader's FlatFovScale, FlatFovNear, FlatFovFar (VR_FlatModelFovNumbers)
	int		basevertex; // QVR (questopt5-12): the shader's BatchBaseVertex (the draws' base vertex: gl_mesh.c's pools)
	unsigned	posebase, fracbase; // QVR (questopt5-12): BatchPoseBase, BatchFracBase (the whole pool bound)
	int		_basepad;
	// QVR END
} aliasglobal_t;

struct ibuf_s {
	qboolean	posed; // QVR: first model's pose classification for batch joins
	int			count;
	entity_t	*ent;

	aliasglobal_t global; // QVR: shared with wound painting (vr/iw/r_alias_wounds.c)
	aliasinstance_t inst[MAX_ALIAS_INSTANCES];
} ibuf;

// QVR BEGIN: a render step: a Tracy zone (vr_tracy_render_detail) and, under vr_profile_detail 3, a profile scope (questopt5-7)
#define R_ALIAS_STEP(name, call) do { if (vr_profile_render) { VR_ProfileBegin (name); VR_TRACY_DETAIL (vr_tracy_render_zones, name, call); VR_ProfileEnd (); } else VR_TRACY_DETAIL (vr_tracy_render_zones, name, call); } while (0)
// QVR (questopt5-8, vr_profile_detail 4): R_FlushAliasInstances' next step timed apart (set-up, uploads and binds, draws)
#define R_FLUSH_STEP(name) do { if (vr_profile_render == 2) { VR_ProfileEnd (); VR_ProfileBegin (name); } } while (0)
// QVR (questopt5-9, vr_profile_detail 4): a part of a step (the cull's, the light point's) timed apart
#define R_ALIAS_SUB(name, call) do { if (vr_profile_render == 2) { VR_ProfileBegin (name); call; VR_ProfileEnd (); } else { call; } } while (0)
#include "vr/iw/r_alias_caches.c" // QVR: the alias models' depth, eye and frame caches, frame lerp finish and pose history (moved out as it was)
// QVR END
/*
=================
R_SetupAliasFrame -- johnfitz -- rewritten to support lerping
=================
*/
// QVR BEGIN (aliaspool2): R_SetupAliasFrame in two: Quake's part (reads and writes only e: run ahead on a copy of it,
// R_AliasTransformAhead) and the VR pose overrides (R_SetupAliasFrameHooks: they read e by its address)
static void R_SetupAliasFrameHooks (entity_t *e, aliashdr_t *paliashdr, lerpdata_t *lerpdata);
static void R_SetupAliasFrameCore (entity_t *e, aliashdr_t *paliashdr, lerpdata_t *lerpdata);
void R_SetupAliasFrame (entity_t *e, aliashdr_t *paliashdr, lerpdata_t *lerpdata)
{
	R_SetupAliasFrameCore (e, paliashdr, lerpdata);
	R_SetupAliasFrameHooks (e, paliashdr, lerpdata);
}
// QVR END

static void R_SetupAliasFrameCore (entity_t *e, aliashdr_t *paliashdr, lerpdata_t *lerpdata)
{
	int posenum, numposes;
	int frame = e->frame;

	if ((frame >= paliashdr->numframes) || (frame < 0))
	{
		Con_DPrintf ("R_AliasSetupFrame: no such frame %d for '%s'\n", frame, e->model->name);
		frame = 0;
	}

	posenum = paliashdr->frames[frame].firstpose;
	numposes = paliashdr->frames[frame].numposes;

	if (numposes > 1)
	{
		e->lerptime = paliashdr->frames[frame].interval;
		posenum += (int)(cl.time / e->lerptime) % numposes;
	}
	else
		e->lerptime = 0.1;

	if (e->lerpflags & LERP_RESETANIM) //kill any lerp in progress
	{
		e->lerpstart = 0;
		e->animlerpfinish = 0; // QVR
		e->previouspose = posenum;
		e->currentpose = posenum;
		e->animfrom = e->animpose0 = posenum; // QVR: r_lerpmodels 3's history
		e->animspan0 = 0.f;
		e->lerpflags -= LERP_RESETANIM;
	}
	else if (e->currentpose != posenum) // pose changed, start new lerp
	{
		if (e->lerpflags & LERP_RESETANIM2) //defer lerping one more time
		{
			e->lerpstart = 0;
			e->animlerpfinish = 0; // QVR
			e->previouspose = posenum;
			e->currentpose = posenum;
			e->animfrom = e->animpose0 = posenum; // QVR
			e->animspan0 = 0.f;
			e->lerpflags -= LERP_RESETANIM2;
		}
		else
		{
			R_AnimHistoryPush (e); // QVR: r_lerpmodels 3: the lerp ending here becomes the spline's first span
			e->lerpstart = cl.time;
			e->animlerpfinish = (e->lerpflags & LERP_FINISH) ? e->lerpfinish : 0.f; // QVR: R_FrameLerpFinish
			e->previouspose = e->currentpose;
			e->currentpose = posenum;
		}
	}

	//set up values
	if (r_lerpmodels.value && !(e->model->flags & MOD_NOLERP && r_lerpmodels.value != 2))
	{
		float s = (cls.demoplayback && cls.demospeed < 0.f) ? -1.f : 1.f;
		if (e->lerpflags & LERP_FINISH && numposes == 1)
			lerpdata->blend = CLAMP (0.0f, (float)(cl.time - e->lerpstart) / (R_FrameLerpFinish (e) - e->lerpstart), 1.0f); // QVR
		else
			lerpdata->blend = CLAMP (0.0f, (float)(cl.time - e->lerpstart) / e->lerptime * s, 1.0f);
		if (lerpdata->blend == 1.0f)
			e->previouspose = e->currentpose;
		lerpdata->pose1 = e->previouspose;
		lerpdata->pose2 = e->currentpose;
	}
	else //don't lerp
	{
		lerpdata->blend = 1;
		lerpdata->pose1 = posenum;
		lerpdata->pose2 = posenum;
	}
}

// QVR BEGIN: the VR pose overrides; VR_AliasLerpNow; the moves' lerp (R_MoveLerpBlend, R_MoveLerpStart)
static void R_SetupAliasFrameHooks (entity_t *e, aliashdr_t *paliashdr, lerpdata_t *lerpdata)
{
	VR_AnimSmoothPinned (e, paliashdr, &lerpdata->pose1, &lerpdata->pose2, &lerpdata->blend); // QVR: vr_anim_smooth_pin
	VR_AliasPoseOverride (e, paliashdr, &lerpdata->pose1, &lerpdata->pose2, &lerpdata->blend); // QVR: the AD crossbow's string (vr_adcrossbow.cpp)
	VR_NailSlidePose (e, paliashdr, &lerpdata->pose1, &lerpdata->pose2, &lerpdata->blend); // QVR: the nail pistol's slide (vr_nailslide.cpp)
}

/*
=================
VR_AliasLerpNow -- QVR: an entity's frame lerp advanced as drawing it would (R_SetupAliasFrame), for one drawn with
another model this frame (a grunt on the authored rig's skinned copy, vr/vr_rig2_game.cpp): its poses and blend
=================
*/
void VR_AliasLerpNow (entity_t *e, int *pose1, int *pose2, float *blend)
{
	lerpdata_t lerpdata;
	aliashdr_t *hdr = (aliashdr_t *) Mod_Extradata (e->model);
	R_SetupAliasFrame (e, hdr, &lerpdata);
	*pose1 = lerpdata.pose1;
	*pose2 = lerpdata.pose2;
	*blend = lerpdata.blend;
}

/*
=================
R_MoveLerpBlend -- QVR: how far along its last move (previousorigin .. currentorigin) a stepping entity is drawn now: over
the time to its next think as the message that moved it said (movelerpfinish), not as the latest message says. (The
latest's lerpfinish is its next frame's: once a stepping monster stood still through frames sent with a lerpfinish, as a
knocked-down monster getting up does after its move to where it stands, each new frame stretched the finished move and
it was drawn back along it and slid forward again: the get-up's jitter.)
=================
*/
float R_MoveLerpBlend (const entity_t *e)
{
	float s = (cls.demoplayback && cls.demospeed < 0.f) ? -1.f : 1.f;
	if (e->movelerpfinish > e->movelerpstart)
		return CLAMP (0.0f, (float)(cl.time - e->movelerpstart) / (e->movelerpfinish - e->movelerpstart), 1.0f);
	return CLAMP (0.0f, (float)(cl.time - e->movelerpstart) / 0.1f * s, 1.0f);
}

/*
=================
R_MoveLerpStart -- QVR: where a stepping entity's new move (begun this frame) starts from: where its last move is drawn
now (vr_monster_lerp_continue 1), not that move's end. A move begun before the last one was drawn to its end (a monster
moved again a frame or two after a step: a dog's 64-unit steps, then a nudge or a turn) snapped it to that end: the
dogs seemed to teleport as they turned. With the last move drawn to its end (or the switch off): its end, as Quake's.
=================
*/
void R_MoveLerpStart (const entity_t *e, vec3_t origin, vec3_t angles)
{
	float blend = 1.f;
	int i;
	if (e->movelerpstart > 0 && VR_MoveLerpContinuous ())
		blend = R_MoveLerpBlend (e);
	for (i = 0; i < 3; i++)
	{
		float d = e->currentangles[i] - e->previousangles[i];
		if (d > 180) d -= 360;
		if (d < -180) d += 360;
		origin[i] = e->previousorigin[i] + (e->currentorigin[i] - e->previousorigin[i]) * blend;
		angles[i] = e->previousangles[i] + d * blend;
		// (within half a turn of 0: begun where the last one was drawn, a body turning on and on one way wound up past
		// 360, then 720, and the next lerp, folded once, spun it nearly all the way round in a think)
		angles[i] -= 360.f * floor ((angles[i] + 180.f) / 360.f);
	}
	// QVR END
}

/*
=================
R_SetupEntityTransform -- johnfitz -- set up transform part of lerpdata
=================
*/
// QVR BEGIN (aliaspool2): e's state, id the entity it is of (the same but on a job thread: a copy's; its address compared)
static void R_SetupEntityTransformOn (entity_t *e, const entity_t *id, lerpdata_t *lerpdata);
void R_SetupEntityTransform (entity_t *e, lerpdata_t *lerpdata)
{
	R_SetupEntityTransformOn (e, e, lerpdata);
}
// QVR END

static void R_SetupEntityTransformOn (entity_t *e, const entity_t *id, lerpdata_t *lerpdata)
{
	float blend;
	vec3_t d;
	int i;

	// if LERP_RESETMOVE, kill any lerps in progress
	if (e->lerpflags & LERP_RESETMOVE)
	{
		e->movelerpstart = 0;
		e->movelerpfinish = 0; // QVR
		VectorCopy (e->origin, e->previousorigin);
		VectorCopy (e->origin, e->currentorigin);
		VectorCopy (e->angles, e->previousangles);
		VectorCopy (e->angles, e->currentangles);
		e->lerpflags -= LERP_RESETMOVE;
	}
	else if (!VectorCompare (e->origin, e->currentorigin) || !VectorCompare (e->angles, e->currentangles)) // origin/angles changed, start new lerp
	{
		// QVR BEGIN: the drawn moves' log; from where it is drawn (R_MoveLerpStart)
		if (VR_DebugDrawnOn ()) // QVR: the drawn moves' log: what started this lerp
			VR_DebugDrawnRestart (e, !VectorCompare (e->origin, e->currentorigin));
		vec3_t startorigin, startangles; // QVR: from where it is drawn (R_MoveLerpStart)
		R_MoveLerpStart (e, startorigin, startangles);
		// QVR END
		e->movelerpstart = cl.time;
		// QVR BEGIN: moved every server frame (in the air): over the time to the next message
		if (e->lerpflags & LERP_MOVEFRAME) // QVR: moved every server frame (in the air): over the time to the next message
			e->movelerpfinish = cl.time + CLAMP (0.001, cl.mtime[0] - cl.mtime[1], 0.1);
		else
			e->movelerpfinish = (e->lerpflags & LERP_FINISH) ? e->lerpfinish : 0.f; // QVR: this move's (R_MoveLerpBlend)
		VectorCopy (startorigin, e->previousorigin);
		// QVR END
		VectorCopy (e->origin,  e->currentorigin);
		VectorCopy (startangles, e->previousangles); // QVR: was e->currentangles: from where it is drawn (R_MoveLerpStart)
		VectorCopy (e->angles,  e->currentangles);
	}

	//set up values
	if (r_lerpmove.value && id != &cl.viewent && e->lerpflags & LERP_MOVESTEP) // QVR: id (aliaspool2)
	{
		blend = R_MoveLerpBlend (e); // QVR

		//translation
		VectorSubtract (e->currentorigin, e->previousorigin, d);
		lerpdata->origin[0] = e->previousorigin[0] + d[0] * blend;
		lerpdata->origin[1] = e->previousorigin[1] + d[1] * blend;
		lerpdata->origin[2] = e->previousorigin[2] + d[2] * blend;

		//rotation
		VectorSubtract (e->currentangles, e->previousangles, d);
		for (i = 0; i < 3; i++)
		{
			if (d[i] > 180)  d[i] -= 360;
			if (d[i] < -180) d[i] += 360;
		}
		lerpdata->angles[0] = e->previousangles[0] + d[0] * blend;
		lerpdata->angles[1] = e->previousangles[1] + d[1] * blend;
		lerpdata->angles[2] = e->previousangles[2] + d[2] * blend;
	}
	else //don't lerp
	{
		VectorCopy (e->origin, lerpdata->origin);
		VectorCopy (e->angles, lerpdata->angles);
	}

	// chasecam
	if (chase_active.value && id == &cl_entities[cl.viewentity]) // QVR: id (aliaspool2)
		lerpdata->angles[PITCH] *= 0.3f;

	// QVR BEGIN: a stepping monster's drawn place jumping between frames, logged; riders on lifts
	if (VR_DebugDrawnOn ()) // QVR: a stepping monster's drawn place jumping between frames, logged
		VR_DebugDrawnMove (e, lerpdata->origin, lerpdata->angles[YAW]);
	if (VR_DebugLiftOn ()) // QVR: riders sinking into a moving lift, measured (vr_debug_lift)
		VR_DebugLiftDrawn (e, lerpdata->origin);
	// QVR END
}

/*
=================
R_SetupAliasLighting -- johnfitz -- broken out from R_DrawAliasModel and rewritten
=================
*/
// QVR: R_SetupAliasLighting in two: the light at its origin (the same for both eyes: R_AliasEyeSlot), then the rest
static void R_AliasLightPoint (entity_t *e)
{
	// QVR: was dist, add, i: R_AliasLightFinish's now (R_SetupAliasLighting in two)
	// if the initial trace is completely black, try again from above
	// this helps with models whose origin is slightly below ground level
	// (e.g. some of the candles in the DOTM start map)
	// QVR BEGIN: the baked light from every side (vr_model_light_grid), not the floor's
	vec3_t		lightorg;
	int			grid;
	R_ALIAS_SUB ("light grid", grid = VR_ModelLightGrid (e, lightcolor)); // QVR: the baked light from every side (vr_model_light_grid), not the floor's
	if (grid)
		return;
	VR_AliasLightOrigin (e, lightorg); // QVR: the origin, or a climbing hand's as if not moved for looks
	if (!R_LightPoint (lightorg, 0.f, &e->lightcache))
		R_LightPoint (lightorg, e->model->maxs[2] * 0.5f, &e->lightcache);
}

static void R_AliasLightFinish (entity_t *e)
{
	vec3_t		dist;
	float		add;
	int			i;
	qboolean	parity = VR_ModelLightParity (); // QVR: on a par with the world: the shader shades 0.6 .. 1.4 by the normal
	// QVR END

	//add dlights
	// QVR BEGIN: C5f: your body's form's lights added flat; or the shader's per pixel
	vec3_t		flatdyn = {0.f, 0.f, 0.f}; // QVR (C5f)

	for (i=0; i<r_framedata.numlights && aliaslightflat; i++) // QVR (C5f): your body's form under vr_gl_alias_body 2: each light as its per-pixel form gives a point at its origin facing it (VR_DlightFlatLit), after the light's curve and scale
		if (r_lightbuffer.lights[i].shadow[3] == 0.f)
			VectorMA (flatdyn, VR_DlightFlatLit (&r_lightbuffer.lights[i], e->origin, gl_overbright_models.value != 0.f), r_lightbuffer.lights[i].color, flatdyn);

	for (i=0; i<r_framedata.numlights && !VR_ModelDlightsPerPixel (); i++) // QVR: or the shader does, per pixel
	// QVR END
	{
		gpulight_t *l = &r_lightbuffer.lights[i];
		if (l->shadow[3] != 0.f) // QVR: a map light's shadow entry, not a light
			continue;
		VectorSubtract (e->origin, l->pos, dist);
		add = DotProduct (dist, dist);
		if (l->radius * l->radius > add)
			VectorMA (lightcolor, (l->radius - sqrtf (add)) * VR_SpotCone (l, e->origin), l->color, lightcolor); // QVR: a spot light's cone
	}

	VR_AliasLightCurve (lightcolor); // QVR: the world's lightmap contrast

	// minimum light value on gun (24)
	if (e == &cl.viewent || VR_IsViewEntity (e)) // QVR
	{
		add = 3.0f * VR_ViewModelMinLight () - (lightcolor[0] + lightcolor[1] + lightcolor[2]); // QVR: vr_viewmodel_minlight
		if (add > 0.0f)
		{
			add *= 1.0f / 3.0f;
			lightcolor[0] += add;
			lightcolor[1] += add;
			lightcolor[2] += add;
		}
	}

	// minimum light value on players (8)
	if (e > cl_entities && e <= cl_entities + cl.maxclients)
	{
		add = 24.0f - (lightcolor[0] + lightcolor[1] + lightcolor[2]);
		if (add > 0.0f)
		{
			add *= 1.0f / 3.0f;
			lightcolor[0] += add;
			lightcolor[1] += add;
			lightcolor[2] += add;
		}
	}

	// clamp lighting so it doesn't overbright as much (96)
	if (gl_overbright_models.value && !parity) // QVR: on a par with the world, as bright as it
	{
		add = lightcolor[0] + lightcolor[1] + lightcolor[2];
		if (add > 288.0f)
			VectorScale(lightcolor, 288.0f / add, lightcolor);
	}
	//hack up the brightness when fullbrights but no overbrights (256)
	else if (e->model->flags & MOD_FBRIGHTHACK && gl_fullbrights.value)
	{
		lightcolor[0] = 256.0f;
		lightcolor[1] = 256.0f;
		lightcolor[2] = 256.0f;
	}

	if (parity) // QVR: 128 is full light, as on the world (the shader doubles overbright models)
		VectorScale (lightcolor, gl_overbright_models.value ? 1.0f / 256.0f : 1.0f / 128.0f, lightcolor);
	else
	VectorScale (lightcolor, 1.0f / 200.0f, lightcolor);
	// QVR BEGIN: the light's VR modifiers (C5f); R_AliasLightFinishBody; R_AliasShaderMode
	VR_LightningModel (e, lightcolor); // QVR: lightning where it stands under the open sky (vr/vr_lightning.cpp)
	VR_AliasLightModifier (e, lightcolor); // QVR
	VectorMA (lightcolor, gl_overbright_models.value ? 0.5f : 1.f, flatdyn, lightcolor); // QVR (C5f): (the vertex shader doubles overbright models' light)
}

#include "vr/iw/r_alias_forms.c" // QVR: whose pass a list draws into, the models' forms and settings, the shadow clip
/*
=================
R_AliasLightFinishBody -- QVR (C5f, QUEST_OPTIMISATIONS.md 6zq)

R_AliasLightFinish, but for your body drawn by its form without per-pixel dynamic lights (vr_gl_alias_body 2,
VR_AliasBodyFlat; the ES profile): its dynamic lights added flat, as Quake lit its models (one colour for the model,
worked out once a frame), and the light without them kept (aliasbodyperpixel) for a batch another form draws. The
per-pixel finish runs last, so what it hands on (the bare hands take your body's light) is the per-pixel forms' light.
=================
*/
static void R_AliasLightFinishBody (entity_t *e)
{
	vec3_t base, flat;
	aliasbodyflat = VR_ModelDlightsPerPixel () && R_AliasFormsOn () && VR_AliasBodyFlat (e);
	if (!aliasbodyflat)
	{
		R_AliasLightFinish (e);
		return;
	}
	VectorCopy (lightcolor, base);
	aliaslightflat = true;
	R_AliasLightFinish (e);
	aliaslightflat = false;
	VectorCopy (lightcolor, flat);
	VectorCopy (base, lightcolor);
	R_AliasLightFinish (e);
	VectorCopy (lightcolor, aliasbodyperpixel);
	VectorCopy (flat, lightcolor);
}

/*
=================
R_AliasFinishShared -- QVR (eyerepeat)

Whether e's finished light (R_AliasLightFinishBody) is the same in both eyes, so that the second takes the first's
(vr_alias_eye_cache): the dynamic lights added per pixel by the shader (the eye's own list of them not read), not your
body's flat form, not a view entity (the bare hands take your body's light as last drawn: VR_AliasLightModifier).
r_perf_off 134217728: finished again in each eye, as before.
=================
*/
static qboolean R_AliasFinishShared (entity_t *e)
{
	return !aliasbodyflat && VR_ModelDlightsPerPixel () && !VR_IsViewEntity (e) && !(r_perf_mask & 134217728);
}

void R_SetupAliasLighting (entity_t	*e)
{
	R_AliasLightPoint (e);
	R_AliasLightFinish (e);
}

/*
=================
R_AliasShaderMode -- QVR

The models' shader mode (ALIASSHADER_*) the software emulation's settings choose: R_FlushAliasInstances' and the map
load's prewarm of the ES profile's programs (R_PrewarmSelectedPrograms).
=================
*/
int R_AliasShaderMode (void)
{
	extern cvar_t r_softemu_mdl_warp;
	switch (softemu)
	{
	case SOFTEMU_BANDED:
		return r_softemu_mdl_warp.value != 0.f ? ALIASSHADER_NOPERSP : ALIASSHADER_STANDARD;
	case SOFTEMU_COARSE:
		return r_softemu_mdl_warp.value > 0.f ? ALIASSHADER_NOPERSP : ALIASSHADER_DITHER;
	default:
		return r_softemu_mdl_warp.value > 0.f ? ALIASSHADER_NOPERSP : ALIASSHADER_STANDARD;
	}
	// QVR END
}

// QVR BEGIN: the draws moved out; the flush timed
/*
=================
R_FlushAliasInstances
=================
*/
static int R_AliasSkinAnim (void) { return (int)(cl.time * 10) & 3; } // QVR: an animated skin's picture now
#include "vr/iw/r_alias_meshpool.c" // QVR: questopt5-12: the alias mesh pools' draws (R_AliasMesh, R_AliasPoses, R_AliasDrawSurf)

static void R_FlushAliasInstancesNow (qboolean showtris);
// QVR END
void R_FlushAliasInstances (qboolean showtris)
{
	// QVR BEGIN: the flush timed (vr_profile_detail 3), Tracy
	if (!ibuf.count) // QVR: skip empty batches before profiling
		return;
	VR_AliasRowsHash (ibuf.inst, (int) sizeof (ibuf.inst[0]), (int) offsetof (aliasinstance_t, textures), (int) sizeof (ibuf.inst[0].textures), ibuf.count, aliasnear | aliasneeds << 4, ibuf.posed ? aliasinstents : NULL, aliasdepth);
	if (vr_profile_render) // QVR: (vr_profile_detail 3)
	{
		VR_ProfileBegin ("alias flush");
		R_FlushAliasInstancesNow (showtris);
		VR_ProfileEnd ();
	}
	else
		R_FlushAliasInstancesNow (showtris);
}
static void R_FlushAliasInstancesNow (qboolean showtris)
{
	VR_TRACY_SCOPE ("alias flush"); // QVR: the batch's upload and draw (profiling builds)
	// QVR END
	qmodel_t		*model;
	aliashdr_t		*mainhdr, *hdr;
	const r_view_t	*v;
	aliasdraw_t		a;
	qvk_state		depth; // QVR: its depth alone
	qvk_state		shaded;
	uint32_t		settings;
	qboolean		alphatest, translucent, oit;
	// QVR BEGIN: layered shadow casters; depth-only casters; the instances drawn
	qboolean		layered; // QVR: into all their faces at once (aliasfaces)
	qboolean		depthonly; // QVR: a caster without a fragment shader; and so no textures for it
	int				drawcount; // QVR: instances drawn (layered: an instance once per face)
	int				i, f; // QVR
	// QVR END
	int				poseverttype;
	int				anim, mode;
	// QVR BEGIN: the IK bones; the traces
	const float		*vrbones;	// QVR: bone matrices of an IK-posed body
	int				numvrbones;	// QVR
	qboolean		dlightsflat;	// QVR (C5h): the batch's dynamic lights added flat on the CPU (BatchDlightsFlat)
	int				formid;		// QVR: the program's form for vr_gl_passes (1 full, 2 opaque, 3 plain, 4 gore, 5 skin, 7 lean; ALIASVAR_* << 3)
	int				draws0;		// QVR: the draw count before the batch (vr_gl_passes)
	int				lrzflags;	// QVR: VR_LRZ_* states drawn with (vr_gl_passes; qlrz2)
	int				dbglrz, probeafter; // QVR: vr_debug_alias_lrz's bits; the LRZ probe after this batch (questperf2)
	// QVR END

	// QVR BEGIN: the pass that is open
	a.c = R_OpenPass (&v);
	if (!a.c) // QVR: nowhere to draw
	{
		ibuf.count = 0;
		return;
	}
	// QVR END
	draws0 = vr_profcounts.drawcalls; // QVR: vr_gl_passes' alias batches
	lrzflags = 0; // QVR

	model = ibuf.ent->model; // QVR: its label at the draws
	mainhdr = (aliashdr_t*)Mod_Extradata (model);

	// QVR BEGIN: layered shadow casters: a draw per instance and face it reaches (the faces in aliasinstfaces)
	layered = aliasdepth && aliasfaces;
	drawcount = ibuf.count;
	if (layered)
	{
		drawcount = 0;
		for (i = 0; i < ibuf.count; i++)
			for (f = 0; f < 6; f++)
				if (aliasinstfaces[i] & (1 << f))
					aliasfacebuf.draws[drawcount++] = (uint32_t)i | ((uint32_t)f << 16);
		if (!drawcount)
		{
			ibuf.count = 0;
			return;
		}
	}
	// QVR END
	anim = R_AliasSkinAnim ();

	// QVR BEGIN: questperf2's bisect of the opaque pass's batches (vr_debug_alias_first/_count/_probe_at, vr_debug_alias_lrz)
	dbglrz = 0;
	probeafter = 0;
	if (r_alias_opaque_pass && !aliasdepth && !aliasxray && !showtris && ENTALPHA_OPAQUE (ibuf.ent->alpha))
	{
		if (!VR_DebugAliasBatchDrawn (&probeafter))
		{
			ibuf.count = 0;
			if (probeafter)
				VR_LrzProbe (8);
			return;
		}
		dbglrz = VR_DebugAliasLrz ();
		i = VR_DebugArmourBatch (ibuf.ent); // QVR (questspikes5): the armour's cost by kind (vr_debug_armour)
		if (i < 0)
		{
			ibuf.count = 0;
			return;
		}
		dbglrz |= i;
	}
	// QVR END

	if (vr_profile_render == 2) // QVR (questopt5-8, vr_profile_detail 4): the batch's steps (R_FLUSH_STEP)
		VR_ProfileBegin ("flush setup");
	poseverttype = mainhdr->poseverttype;

	alphatest = model->flags & MF_HOLEY ? 1 : 0;
	translucent = !aliasxray && !ENTALPHA_OPAQUE (ibuf.ent->alpha); // QVR: (an outline through walls is its own blend)
	oit = translucent && aliasoitpass;
	// QVR BEGIN: the shader's mode; the depth-only and opaque forms
	mode = R_AliasShaderMode ();
	depthonly = aliasdepth && !alphatest && !translucent; // QVR: a shadow map's opaque casters: no fragment shader (holey skins keep theirs)
	// QVR (C5h, QUEST_OPTIMISATIONS.md 6zs): your body under vr_gl_alias_body 2 (qtune: and the gore, vr_gl_alias_flat): its dynamic
	// lights added flat on the CPU, drawn by the form it would take anyway with the shader's loop over them skipped for the
	// batch (BatchDlightsFlat), compiled out in the plain, gore and skin forms' flat variant (ALIASVAR_FLAT). Its own
	// program (C5f) cost the Quest 3 ~3.3 ms more than that form running the same code. A batch mixing it with others: the
	// light without them, the loop adding them.
	dlightsflat = ibuf.count > 0;
	for (i = 0; i < ibuf.count; i++)
		dlightsflat = dlightsflat && aliasinstflat[i];
	if (!dlightsflat)
		for (i = 0; i < ibuf.count; i++)
			if (aliasinstflat[i])
				VectorCopy (aliasinstperpixel[i], ibuf.inst[i].lightcolor);

	memset (&shaded, 0, sizeof (shaded));
	shaded.program = QVK_ALIAS_AT (oit, mode, alphatest, poseverttype);
	shaded.planes = 2; // QVR: each instance keeps its half of the teleporter
	settings = R_AliasSettings ();
	formid = 1;
	if (!translucent && !alphatest && !aliasdepth && !aliasxray && !showtris && VR_AliasOpaqueForm (ibuf.ent)
		&& !(r_perf_mask & 128)) // QVR (questopt5-8, r_perf_off 128: the forms off, every batch the full program: the programs' switches' CPU cost)
	// QVR END
	{
		// QVR BEGIN: no discard: hidden pixels rejected before shading on a tiler (vr_gl_alias_opaque); the forms' variants
		// qtune: the forms' variant: no fullbright read when none of the batch's skins has fullbrights (each pixel read
		// the 1x1 black texture: -1.05 ms of the Quest 3's posed head, C5h), no lights' loop when they are all added flat
		int variant = dlightsflat ? ALIASVAR_FLAT : 0;
		qboolean fb = false;
		if ((aliaslite & VR_SHADER_LITE_NOFB_BIT) && gl_fullbrights.value && !r_lightmap_cheatsafe)
			for (i = 0; i < ibuf.count && !fb; i++)
				if (!i || aliasinstents[i]->skinnum != aliasinstents[i - 1]->skinnum)
					for (hdr = VR_AliasSurfaceFirst (ibuf.ent, mainhdr); hdr && !fb; hdr = VR_AliasSurfaceNext (ibuf.ent, mainhdr, hdr))
					{
						int skinnum = aliasinstents[i]->skinnum;
						if ((skinnum >= hdr->numskins) || (skinnum < 0)) skinnum = 0;
						fb = hdr->fbtextures[skinnum][anim] != NULL;
					}
		variant |= fb ? 0 : ALIASVAR_NOFB;
		shaded.program = R_AliasForm (ibuf.ent, mode, poseverttype, variant, &settings, &formid);
		if ((dbglrz & 128) && R_AliasFormsOn ()) // QVR (questspikes6, vr_debug_armour 128): its pixels the skin times the vertex light
			shaded.program = QVK_ALIAS_MIN_AT (mode, poseverttype);
	}
	// QVR: the opaque ones write their motion vectors (vr/vr_temporal.cpp); without them their code is compiled out
	if (!translucent && !aliasdepth && !aliasxray && !(dbglrz & (4 | 32)) && v && v->motion.id && v->set.block[QVK_VB_TEMPORAL].size)
		shaded.flags |= QVK_MOTION;
	else
		settings |= QVK_SET_NO_MOTION;
	if (!aliasdepth && !aliasxray && !showtris && !translucent) // QVR (questopt5-8): its next frame's place (R_AliasSortByProgram)
		model->vrdrawprog = ((uint32_t) shaded.program * 31 + settings) * 2654435761u >> 24;

	if (VR_AliasMirrored (ibuf.ent)) // QVR: mirroring flips the winding
		shaded.cull = QVK_CULL_FRONT;
	if (VR_AliasTwoSided (ibuf.ent)) // QVR: the joints' leather, a sheet: its lap where the plates' rows cross seen from behind
		shaded.cull = QVK_CULL_NONE;
	if (aliasnear & 2) // QVR: an eye inside a held item: its inside blocks the view (vr_nearclip_held 2)
		shaded.cull = QVK_CULL_NONE;
	if (aliasnear & 1) // QVR: a held item nearer than the near plane is drawn at it, not cut (vr_nearclip_held)
		shaded.flags |= QVK_DEPTH_CLAMP;
	if (vr_glpass_trace) // QVR (qlrz2)
		lrzflags |= ((aliasnear & 1) ? VR_LRZ_CLAMP : 0) | (shaded.cull == QVK_CULL_NONE ? VR_LRZ_TWOSIDED : 0)
			| (!depthonly && (formid == 1 || alphatest) ? VR_LRZ_DISCARD : 0);

	depth = shaded;
	depth.program = QVK_ALIAS_DEPTH_AT (poseverttype);
	depth.z = QVK_Z_WRITE;
	depth.flags = (shaded.flags & QVK_DEPTH_CLAMP) | QVK_NO_COLOR;

	shaded.z = QVK_Z_WRITE;
	if (translucent)
	{
		shaded.blend = oit ? QVK_BLEND_OIT : QVK_BLEND_ALPHA;
		shaded.z = QVK_Z_TEST;
		shaded.stencil = oit ? QVK_ST_MARK_OIT : QVK_ST_OFF; // QVR: where the resolve draws
	}
	if (aliasxray) // QVR: an outline through walls (R_DrawAliasModels_Xray): added onto the scene's colour (not its alpha),
	{			   // only where something stands in front of it, writing no depth
		shaded.blend = QVK_BLEND_ADD;
		shaded.z = QVK_Z_BEHIND;
		shaded.flags |= QVK_ONLY_RGB;
	}
	if (showtris)
	{
		shaded.flags |= QVK_WIRE;
		shaded.offset = -3;
	}
	if (aliasdepth) // QVR: a shadow map's caster
	{
		if (aliasshadowclipped)
			shaded.planes |= 1, depth.planes |= 1;
		shaded.flags |= QVK_NO_COLOR;
		if (layered)
			depth.program = QVK_ALIAS_DEPTH_LAYERED_AT (poseverttype);
		if (depthonly)
			shaded = depth, settings = QVK_SET_NO_MOTION;
	}
	if (alphatest && !translucent && !aliasxray && !aliasdepth && v && v->samples > 1 && VR_AlphaToCoverage ()) // QVR: holey skins' edges by alpha to coverage (vr_alpha_coverage, MSAA)
		shaded.flags |= QVK_COVERAGE;
	if (dbglrz & 4) // QVR (questperf2): shaded by the depth-only program
		shaded.program = depth.program;
	if (dbglrz & 2) // QVR (questperf2)
		shaded.planes = depth.planes = 0;
	// QVR END

	memset (&a.d, 0, sizeof (a.d));
	for (i = 0; i < ALIASBIND_COUNT; i++)
		a.binds[i] = (qvk_bind) {.slot = aliasslots[i]};
	a.d.state = &a.state;
	a.d.block = a.clip;
	a.d.blocksize = sizeof (a.clip);
	a.d.storage = a.binds;
	a.d.numstorage = ALIASBIND_COUNT - !layered; // (ALIASBIND_FACES, the last: the layered program's alone)
	a.d.zrange = aliaszrange;
	a.d.instances = (uint32_t) drawcount;
	memset (a.clip, 0, sizeof (a.clip));
	a.clip[3] = 1.f;
	if (aliasdepth && aliasshadowclipped) // QVR: clipped virtual-light shadow
		memcpy (a.clip, aliasshadowclip, sizeof (a.clip));

	memset (&ibuf.global, 0, sizeof (ibuf.global));
	VR_FlatModelFovNumbers (ibuf.global.flatfov, aliasdepth); // QVR: flatscreen play's model FOV (never a shadow map's)
	if (!showtris) // (their view has no fog: R_ShowTris)
		memcpy (ibuf.global.fog, r_framedata.fogdata, sizeof (ibuf.global.fog));
	ibuf.global.fog[3] = gl_overbright_models.value ? -fabs (ibuf.global.fog[3]) : fabs (ibuf.global.fog[3]);
	if (aliasxray) // QVR: an outline through walls fades into black fog, not into the fog's colour (it is added on)
		ibuf.global.fog[0] = ibuf.global.fog[1] = ibuf.global.fog[2] = 0.f;
	ibuf.global.dither = r_framedata.screendither;
	// QVR BEGIN: C5h: flat lights; the mesh pools' base vertex and bound pool; the IK bones
	ibuf.global.dlightsflat = dlightsflat ? 1.f : 0.f; // QVR (C5h)
	R_AliasMesh (model, mainhdr, poseverttype, &a); // QVR (questopt5-12): drawn by base vertex in its pool
	depth.vertex = shaded.vertex = a.state.vertex;
	ibuf.global.basevertex = a.d.base;

	R_FLUSH_STEP ("flush upload bind"); // QVR
	numvrbones = poseverttype == PV_IQM ? (aliasdepth ? VR_AliasShadowBonePoses (ibuf.ent, &vrbones) : VR_AliasBonePoses (ibuf.ent, &vrbones)) : 0; // QVR: the shadow maps' with your head
	if (numvrbones && ibuf.count > 1) // QVR: posed models batched (R_AliasPosedJoin): each instance's bones after the last's
	{
		if (aliasbatchbonescap < numvrbones * ibuf.count)
		{
			aliasbatchbonescap = numvrbones * ibuf.count;
			aliasbatchbones = (bonepose_t *) realloc (aliasbatchbones, sizeof (bonepose_t) * aliasbatchbonescap);
			if (!aliasbatchbones)
				Sys_Error ("R_FlushAliasInstances: out of memory for %d bones", aliasbatchbonescap);
		}
		for (i = 0; i < ibuf.count; i++)
		{
			const float *bones = NULL;
			const int n = i == 0 ? numvrbones : aliasdepth ? VR_AliasShadowBonePoses (aliasinstents[i], &bones) : VR_AliasBonePoses (aliasinstents[i], &bones);
			if (i == 0)
				bones = vrbones; // (the first's: asked once, above)
			if (n != numvrbones || !bones)
				bones = (const float *) aliasbatchbones; // (R_AliasPosedJoin checked the counts: never; the first's copy, not a pointer a later call may have reused)
			memcpy (aliasbatchbones + i * numvrbones, bones, sizeof (bonepose_t) * numvrbones);
			ibuf.inst[i].pose1 += i * numvrbones;
			ibuf.inst[i].pose2 += i * numvrbones;
		}
		vrbones = (const float *) aliasbatchbones;
		numvrbones *= ibuf.count;
	}
	if (numvrbones) // QVR: the entity's own bone matrices instead of the model's poses
		a.binds[ALIASBIND_POSES].r = qvk_upload (vrbones, (uint32_t) (sizeof (bonepose_t) * numvrbones));
	else if (poseverttype == PV_IQM)
		a.binds[ALIASBIND_POSES].r = (qvk_range) {model->meshvbo, (uint32_t) mainhdr->vboposeofs, (uint32_t) (sizeof (bonepose_t) * mainhdr->numbones * mainhdr->numposes)};
	else
		R_AliasPoses (mainhdr, poseverttype, &a, &ibuf.global.posebase, &ibuf.global.fracbase);
	VR_AnimSmoothBuffers (ibuf.ent, 0, &a.binds[ALIASBIND_REST].r, &a.binds[ALIASBIND_SWINGS].r); // QVR: r_lerpmodels 3's swings (the model's rig: its rest pose, the instances' bones)
	a.binds[ALIASBIND_DENTS].r = VR_DentRows (); // QVR: the flesh dents (Dents: vr/vr_dents.cpp)
	a.binds[ALIASBIND_BARRELS].r = VR_BarrelMaskWords (); // QVR: hot barrels' masks (BarrelMasks: vr/vr_barrelmask.cpp)
	a.binds[ALIASBIND_HUM].r = VR_HumlookWords (); // QVR: the armed humanoids' recolour masks (HumMasks: vr/vr_humlook.cpp)
	if (shaded.flags & QVK_MOTION)
		VR_TemporalPositions (ibuf.inst[0].motion, (int) sizeof (ibuf.inst[0]), ibuf.count, &a.binds[ALIASBIND_MOTIONCUR].r, &a.binds[ALIASBIND_MOTIONPREV].r); // QVR: where the vertices are and were (vr/vr_temporal.cpp)
	if (layered)
	{
		a.state = shaded;
		if (depthonly && !dbglrz && R_AliasGroupShadow (&a, mainhdr, anim))
		{
			vr_profcounts.aliasdrawn += drawcount;
			rs_aliaspasses += mainhdr->numtris * drawcount;
			if (vr_profile_render == 2)
				VR_ProfileEnd ();
			ibuf.count = 0;
			return;
		}
		if (aliasfacebuf.group)
			aliasfacebuf.fallback++;
		R_AliasSubmitShadows (); // earlier casters must precede this ordinary draw
		a.binds[ALIASBIND_FACES].r = qvk_upload (&aliasfacebuf, (uint32_t) (sizeof (aliasfacebuf.viewproj) + sizeof (aliasfacebuf.draws[0]) * drawcount));
	}
	vr_profcounts.aliasdrawn += drawcount; // QVR: profile (a model drawn into a view: layered, once per face)

	R_FLUSH_STEP ("flush draw"); // QVR
	qvk_label_begin (a.c, model->name);
	if (!translucent && !aliasdepth && !aliasxray && !alphatest && !showtris && !(dbglrz & 16) && VR_AliasDepthPrepass (ibuf.ent))
	{ // QVR: your body's depth first (the world's models too): its opaque skins with no fragment shader, the same instances and
	  // the same invariant gl_Position, so that the shading below runs once a pixel (it passes the depth equal, no writes)
		lrzflags |= VR_LRZ_PREPASS; // QVR (qlrz2)
		qvk_constants (QVK_SET_NO_MOTION); // (the depth programs have one form)
		a.state = depth;
		R_AliasDrawSurfs (&a, mainhdr, ALIASSKINS_SOLID, !Mod_NextSurface (mainhdr), showtris, anim); // (one surface: the same copy of the instances)
		shaded.z = QVK_Z_TEST;
	}
	if (translucent && !aliasdepth && !showtris && VR_AliasSolidGhost (ibuf.ent))
	{ // QVR: a Ghost Hands hand as one solid translucent object: its nearest surface's depth first (colour off, back faces
	  // culled), then the blend below passes the depth test on that surface only, so the fingers behind the palm and the
	  // far side stay hidden
		qvk_constants (QVK_SET_NO_MOTION); // (the depth programs have one form)
		a.state = depth;
		R_AliasDrawSurfs (&a, mainhdr, ALIASSKINS_ALL, !Mod_NextSurface (mainhdr), showtris, anim);
	}
	// QVR END
	// QVR BEGIN: the shading
	qvk_constants (settings);
	a.state = shaded;
	R_AliasDrawSurfs (&a, mainhdr, translucent ? ALIASSKINS_ALL : ALIASSKINS_SOLID, !depthonly, showtris, anim);
	if (dbglrz & 64) // QVR (questspikes5, vr_debug_armour 64): drawn again, every pixel failing the depth test: its geometry's cost again, unshaded
	{
		if (shaded.flags & QVK_MOTION)
		{
			a.state.flags &= ~QVK_MOTION;
			qvk_constants (settings | QVK_SET_NO_MOTION); // the vertex stage still runs when every fragment fails depth
		}
		a.state.z = QVK_Z_NEARER;
		R_AliasDrawSurfs (&a, mainhdr, translucent ? ALIASSKINS_ALL : ALIASSKINS_SOLID, !depthonly, showtris, anim);
	}
	if (!translucent && !aliasxray) // QVR: (an outline through walls: the opaque skins' only)
	{
		a.state = shaded;
		a.state.z = QVK_Z_WRITE;
		if (!aliasdepth)
			a.state.blend = QVK_BLEND_ALPHA;
		a.state.flags &= ~(QVK_MOTION | QVK_COVERAGE); // QVR: (not blended into the motion target)
		if (shaded.flags & QVK_MOTION)
			qvk_constants (settings | QVK_SET_NO_MOTION);
		if (R_AliasDrawSurfs (&a, mainhdr, ALIASSKINS_BLENDED, !depthonly, showtris, anim))
			lrzflags |= VR_LRZ_BLENDZ; // QVR (qlrz2): blended, writing depth
	}
	qvk_label_end (a.c);
	for (hdr = VR_AliasSurfaceFirst (ibuf.ent, mainhdr); hdr; hdr = VR_AliasSurfaceNext (ibuf.ent, mainhdr, hdr))
		rs_aliaspasses += hdr->numtris * drawcount;

	// QVR BEGIN: the batch's trace
	if (vr_profile_render == 2) // QVR (the draws' step's end)
		VR_ProfileEnd ();
	if (vr_glpass_trace) // QVR
	{
		int tris = 0;
		for (hdr = mainhdr; hdr; hdr = Mod_NextSurface (hdr))
			tris += hdr->numindexes / 3;
		VR_AliasBatch (model->name, ibuf.count, draws0, aliasdepth, ibuf.ent >= cl_entities && ibuf.ent < cl_entities + cl_max_edicts ? (int)(ibuf.ent - cl_entities) : -1, ibuf.ent->skinnum,
			depthonly ? 0 : formid, aliasneeds, tris, lrzflags, aliasbatchbreak);
	}
	// QVR END
	ibuf.count = 0;
	if (probeafter) // QVR (questperf2)
		VR_LrzProbe (8);
}

/*
=================
R_Alias_CanAddToBatch
=================
*/
// QVR BEGIN: a posed batch joined (R_AliasPosedJoin)
/*
=================
R_AliasPosedJoin -- QVR

Whether posed e joins the batch of posed ibuf.ent (the world's, as an armed grunt on the authored
rig, its armour, a ragdoll): the same model and skin (checked by the caller), both posed with as many bones, the same
surfaces and skin mask; its bones go after the others' in the batch's bone buffer (R_FlushAliasInstances). Your own
models (the hands, the body, its armour plates) keep a batch each, as before.
=================
*/
static qboolean R_AliasPosedJoin (const entity_t *e)
{
	aliashdr_t *hdr;
	int n;
	if (aliasxray || VR_IsViewEntity (ibuf.ent) || VR_IsViewEntity (e))
		return false;
	n = aliasdepth ? VR_AliasShadowBonePoses (e, NULL) : VR_AliasBonePoses (e, NULL);
	if (!n || n != (aliasdepth ? VR_AliasShadowBonePoses (ibuf.ent, NULL) : VR_AliasBonePoses (ibuf.ent, NULL)))
		return false;
	hdr = (aliashdr_t *) Mod_Extradata (e->model);
	if (VR_AliasSurfaceFirst (e, hdr) != VR_AliasSurfaceFirst (ibuf.ent, hdr))
		return false;
	if (aliasdepth && !(e->model->flags & MF_HOLEY)) // depth-only opaque casters do not sample skin masks
		return true;
	return VR_AliasSkinMask (e) == VR_AliasSkinMask (ibuf.ent);
}
// QVR END

/*
=================
R_AliasSkinsJoin -- QVR

Whether e, of the batch's model with another skin, can be drawn with it: each instance names its own textures, so only what a
surface's skin decides for the whole draw must be the same: whether it is drawn, and whether blended (R_AliasDrawSurfs).
r_perf_off 1048576: a batch a skin
=================
*/
static qboolean R_AliasSkinsJoin (const entity_t *e)
{
	aliashdr_t *mainhdr = (aliashdr_t *) Mod_Extradata (e->model), *hdr;
	const int anim = R_AliasSkinAnim ();

	if (r_perf_mask & 1048576)
		return false;
	for (hdr = mainhdr; hdr; hdr = Mod_NextSurface (hdr))
	{
		const gltexture_t *a = R_AliasSkinTexture (ibuf.ent, hdr, anim), *b = R_AliasSkinTexture (e, hdr, anim);
		if (!a != !b || (a && (a->flags ^ b->flags) & TEXPREF_ALPHAPIXELS))
			return false;
	}
	return true;
}

static int R_Alias_CanAddToBatch (const entity_t *e, qboolean posed) // QVR: 0 it can, else why not (ALIASBREAK_*; was a qboolean)
{
	// empty batch
	if (!ibuf.count)
		return ALIASBREAK_NONE; // QVR (drawcalls: why, ALIASBREAK_*)

	// full batch
	if (ibuf.count == countof (ibuf.inst))
		return ALIASBREAK_FULL; // QVR (drawcalls)

	// different models/skins
	// QVR BEGIN (drawcalls: model and skin apart; depth-only opaque casters bind no skin textures or player colors)
	if (ibuf.ent->model != e->model)
		return ALIASBREAK_MODEL;
	if (!(aliasdepth && !(e->model->flags & MF_HOLEY)) && ibuf.ent->skinnum != e->skinnum && !R_AliasSkinsJoin (e))
		return ALIASBREAK_SKIN;
	// QVR END

	// players have custom colors
	if (!aliasdepth && !gl_nocolors.value && CL_IsPlayerEnt (ibuf.ent) && (r_perf_mask & 1048576)) // QVR: depth-only casters ignore player colors; an instance names its own textures
		return ALIASBREAK_COLORS; // QVR (drawcalls)

	// QVR BEGIN: bone matrices are per entity (a posed batch: R_AliasPosedJoin)
	if (VR_AliasMirrored (ibuf.ent) != VR_AliasMirrored (e)) // QVR
		return ALIASBREAK_MIRROR;
	if ((ibuf.posed || posed) && !R_AliasPosedJoin (e)) // QVR: bone matrices are per entity (a posed batch: R_AliasPosedJoin)
		return ALIASBREAK_POSED;
	if (!aliasdepth && VR_AliasDepthPrepass (ibuf.ent) != VR_AliasDepthPrepass (e)) // QVR: the batch's depth pre-pass is the first's
		return ALIASBREAK_PREPASS;
	if (!aliasdepth && VR_AliasOpaqueForm (ibuf.ent) != VR_AliasOpaqueForm (e)) // QVR: so is its program without discard (a morph needs its discard)
		return ALIASBREAK_FORM;
	// QVR END

	return ALIASBREAK_NONE; // QVR (drawcalls)
}

static void R_ExtractPosePosition (const bonepose_t *pose, vec3_t out)
{
	out[0] = pose->mat[3];
	out[1] = pose->mat[7];
	out[2] = pose->mat[11];
}

static void R_GetBonePosition (const bonepose_t *root, const bonepose_t *bindpose, const bonepose_t *animpose, vec3_t out)
{
	vec3_t base, anim;
	R_ExtractPosePosition (bindpose, base);
	Matrix3x4_RM_Transform3 (animpose->mat, base, anim);
	Matrix3x4_RM_Transform3 (root->mat, anim, out);
}

static void R_GetLerpedBonePosition (const bonepose_t *root, const bonepose_t *bindpose, const bonepose_t *frame1, const bonepose_t *frame2, float t, vec3_t out)
{
	vec3_t pos1, pos2;
	R_GetBonePosition (root, bindpose, frame1, pos1);
	R_GetBonePosition (root, bindpose, frame2, pos2);
	VectorLerp (pos1, pos2, t, out); 
}

static void R_DrawSkeleton (const aliashdr_t *paliashdr, const float model_matrix[16], const lerpdata_t *lerpdata)
{
	bonepose_t root;
	const bonepose_t *bindpose;
	const bonepose_t *animdata;
	const bonepose_t *frame1, *frame2;
	const boneinfo_t *boneinfo;
	vec3_t *positions;
	int i, mark;

	if (paliashdr->poseverttype != PV_IQM)
		return;

	mark = Temp_Mark (); // QVR: the temporary stack (zone.h)
	positions = (vec3_t *) Temp_Alloc (sizeof (*positions) * paliashdr->numbones);

	bindpose = (const bonepose_t *) ((const byte *) paliashdr + paliashdr->bindpose);
	boneinfo = (const boneinfo_t *) ((const byte *) paliashdr + paliashdr->boneinfo);
	animdata = (const bonepose_t *) ((const byte *) paliashdr + paliashdr->boneposedata);
	frame1 = animdata + paliashdr->numbones * lerpdata->pose1;
	frame2 = animdata + paliashdr->numbones * lerpdata->pose2;

	root.mat[0] = model_matrix[0]; root.mat[1] = model_matrix[4]; root.mat[2] = model_matrix[8]; root.mat[3] = model_matrix[12];
	root.mat[4] = model_matrix[1]; root.mat[5] = model_matrix[5]; root.mat[6] = model_matrix[9]; root.mat[7] = model_matrix[13];
	root.mat[8] = model_matrix[2]; root.mat[9] = model_matrix[6]; root.mat[10] = model_matrix[10]; root.mat[11] = model_matrix[14];

	for (i = 0; i < paliashdr->numbones; i++)
		R_GetLerpedBonePosition (&root, bindpose + i, frame1 + i, frame2 + i, lerpdata->blend, positions[i]);

	for (i = 0; i < paliashdr->numbones; i++)
	{
		int parent = boneinfo[i].parent;
		if (parent < 0)
			continue;
		// skip lines starting from root (can get too busy for models with multiple parts, e.g. ogre)
		if (boneinfo[parent].parent < 0)
			continue;
		R_EmitLine (positions[parent], positions[i], 0xFFFF00FFu);
	}

	Temp_FreeToMark (mark); // QVR: was Hunk_FreeToLowMark (the temp allocator)
}

// QVR BEGIN: r_lerpmodels 3's instance (R_AliasSmoothInstance); the transform split out of R_DrawAliasModel_Real (R_AliasTransform, R_AliasDepthFind, R_AliasTransformShared)
/*
=================
R_AliasSmoothInstance -- QVR

r_lerpmodels 3 (vr/vr_animsmooth.cpp): the instance drawn along a spline through four poses (its InstanceData's Smooth
and SmoothW), its rig's limbs swung round their joints; off (zeros) at a pose itself, whatever the setting: there it is
drawn as r_lerpmodels 1 draws it. `batchindex`: its place in its batch (0 starts one), `channel` 0 the batches, 1 the
wound paint (VR_AnimSmoothBind).
=================
*/
static void R_AliasSmoothInstance (const entity_t *e, const aliashdr_t *hdr, const lerpdata_t *lerpdata, int totalverts, aliasinstance_t *inst, int batchindex, int channel)
{
	// QVR: write directly into the batch row. A successful sample defines all eight values.
	if (VR_AnimSmooth (e, hdr, lerpdata->pose1, lerpdata->pose2, lerpdata->blend, inst->padding, batchindex, channel, inst->vr.smooth, inst->vr.smoothw))
	{
		inst->vr.smooth[0] *= totalverts;
		inst->vr.smooth[1] *= totalverts;
		return;
	}
	memset (inst->vr.smooth, 0, sizeof (inst->vr.smooth));
	memset (inst->vr.smoothw, 0, sizeof (inst->vr.smoothw));
}

/*
=================
R_DrawAliasModel_Real
=================
*/
/*
=================
R_AliasTransform -- QVR: (from R_DrawAliasModel_Real) the lerp and the model's matrices: model_matrix with its
vertices' scale, bounds_matrix without
=================
*/
/*
=================
R_AliasTransformAhead -- QVR (aliaspool2, vr_alias_jobs; on a job thread)

R_AliasTransform's part that reads and writes only the entity (R_SetupAliasFrameCore, R_SetupEntityTransformOn, the
entity's matrix), run on `st`, a copy of id's state; false: not for this one (the view model, a frame it would warn of,
its model not loaded). R_AliasTransformAheadOn (main thread): none while the drawn moves or the lift are logged.
=================
*/
qboolean R_AliasTransformAheadOn (void)
{
	return !VR_DebugDrawnOn () && !VR_DebugLiftOn ();
}

// Only skip the normal cull for a model R_AliasPassedOver actually tested. A list can also contain
// unposed IQM models and the player's gear, which still need their own frustum and bounds.
static qboolean R_AliasEarlyBounds (const entity_t *e, const aliashdr_t *hdr)
{
	return hdr->poseverttype != PV_IQM && !VR_IsViewEntity (e) && !VR_FlatModelFovEntity (e);
}

qboolean R_AliasTransformAhead (entity_t *st, const entity_t *id, lerpdata_t *lerpdata, float entity_matrix[16])
{
	aliashdr_t *hdr;
	if (id == &cl.viewent || !st->model || st->model->type != mod_alias)
		return false;
	hdr = (aliashdr_t *) Cache_Peek (&st->model->cache);
	if (!hdr || st->frame < 0 || st->frame >= hdr->numframes)
		return false;
	R_SetupAliasFrameCore (st, hdr, lerpdata);
	R_SetupEntityTransformOn (st, id, lerpdata);
	R_EntityMatrix (entity_matrix, lerpdata->origin, lerpdata->angles, st->scale);
	return true;
}

// vr_alias_jobs 2: the transform run ahead (after: the entity's state, ld: its lerp before the hooks, m: its matrix)
// against the one just worked out here (e, lerpdata after the hooks, model_matrix before the VR transforms)
static void R_AliasTransformCheck (entity_t *e, aliashdr_t *hdr, const lerpdata_t *lerpdata, const float model_matrix[16],
	const entity_t *after, const lerpdata_t *ld, const float m[16])
{
	lerpdata_t hooked = *ld;
	R_SetupAliasFrameHooks (e, hdr, &hooked);
	if (hooked.pose1 == hooked.pose2)
		hooked.blend = 0.f;
	VR_AliasTransformChecked (!memcmp (e, after, sizeof (*e)) && hooked.pose1 == lerpdata->pose1 && hooked.pose2 == lerpdata->pose2
		&& !memcmp (&hooked.blend, &lerpdata->blend, sizeof (float)) && !memcmp (hooked.origin, lerpdata->origin, sizeof (vec3_t))
		&& !memcmp (hooked.angles, lerpdata->angles, sizeof (vec3_t)) && !memcmp (m, model_matrix, sizeof (float[16])));
}

static void R_AliasTransform (entity_t *e, aliashdr_t *paliashdr, lerpdata_t *lerpdata, float model_matrix[16], float bounds_matrix[16])
{
	float fovscale = 1.0f;
	const entity_t *after = NULL; // QVR (aliaspool2): run ahead (VR_AliasTransformTake: 1 taken, 2 to compare)
	const lerpdata_t *aheadld = NULL;
	const float *aheadm = NULL;
	int ahead = VR_AliasTransformTake (e, &after, &aheadld, &aheadm);

	if (ahead == 1) // QVR: e's state as the run-ahead left it, then the hooks
	{
		*e = *after;
		*lerpdata = *aheadld;
		R_SetupAliasFrameHooks (e, paliashdr, lerpdata);
	}
	else
	{
		R_ALIAS_STEP ("alias frame", R_SetupAliasFrame (e, paliashdr, lerpdata)); // QVR: (vr_tracy_render_detail)
		R_SetupEntityTransform (e, lerpdata);
	}

	if (lerpdata->pose1 == lerpdata->pose2)
		lerpdata->blend = 0.f;
	VR_DrawnLerpSample (e, lerpdata->pose1, lerpdata->pose2, lerpdata->blend, lerpdata->origin, lerpdata->angles); // QVR: vr_drawnlerp_watch

	//
	// viewmodel adjustments (position, fov distortion correction)
	//
	if (e == &cl.viewent)
	{
		if (r_refdef.basefov > 90.f && cl_gun_fovscale.value)
		{
			fovscale = tan (r_refdef.basefov * (0.5f * M_PI / 180.f));
			fovscale = 1.f + (fovscale - 1.f) * cl_gun_fovscale.value;
		}

		VectorMA (lerpdata->origin, cl_gun_x.value * paliashdr->scale[0] * fovscale,	vright,	lerpdata->origin);
		VectorMA (lerpdata->origin, cl_gun_y.value * paliashdr->scale[1] * fovscale,	vup,	lerpdata->origin);
		VectorMA (lerpdata->origin, cl_gun_z.value * paliashdr->scale[2],			vpn,	lerpdata->origin);
	}

	//
	// transform it
	//
	if (ahead == 1) // QVR (aliaspool2; never the view model)
		memcpy (model_matrix, aheadm, sizeof (float[16]));
	else
		R_EntityMatrix (model_matrix, lerpdata->origin, lerpdata->angles, e->scale);
	if (ahead == 2)
		R_AliasTransformCheck (e, paliashdr, lerpdata, model_matrix, after, aheadld, aheadm);
	VR_AliasPreTransform (e, model_matrix); // QVR
	memcpy (bounds_matrix, model_matrix, sizeof (float[16]));
	ApplyTranslation (model_matrix, paliashdr->scale_origin[0], paliashdr->scale_origin[1] * fovscale, paliashdr->scale_origin[2] * fovscale);
	ApplyScale (model_matrix, paliashdr->scale[0], paliashdr->scale[1] * fovscale, paliashdr->scale[2] * fovscale);
	VR_AliasPostTransform (e, model_matrix); // QVR
}

/*
=================
R_AliasTransformShared -- QVR

R_AliasTransform in the first eye's scene (vr_shadow_setup_share): the lerp and matrices this frame's shadow pass set up
for the same entity (its model and frame unchanged) instead of working them out again. Never cl.viewent (as the casters'
cache), nor while the drawn moves are logged (their order kept).
=================
*/
static const aliasdepthentry_t *R_AliasDepthFind (const entity_t *e)
{
	uint64_t h;
	int i;
	if (!aliasdepthlast || aliaseyemode != 1 || e == &cl.viewent || VR_DebugDrawnOn ())
		return NULL;
	h = ((uint64_t) (uintptr_t) e >> 4) * 0x9E3779B97F4A7C15ull;
	h >>= 64 - 12;
	for (i = 0; i < ALIASDEPTH_CACHE_PROBES; i++)
	{
		const aliasdepthentry_t *s = &aliasdepthcache[(h + i) & (ALIASDEPTH_CACHE_SIZE - 1)];
		if (s->gen != aliasdepthlast) // (as R_AliasDepthSlot: the first free slot ends the search)
			return NULL;
		if (s->ent == e)
			return s->model == e->model && s->frame == e->frame ? s : NULL;
	}
	return NULL;
}

static void R_AliasTransformShared (entity_t *e, aliashdr_t *paliashdr, lerpdata_t *lerpdata, float model_matrix[16], float bounds_matrix[16])
{
	const aliasdepthentry_t *s = R_AliasDepthFind (e);
	if (s)
	{
		*lerpdata = s->lerpdata;
		memcpy (model_matrix, s->model_matrix, sizeof (s->model_matrix));
		memcpy (bounds_matrix, s->bounds_matrix, sizeof (s->bounds_matrix));
		return;
	}
	R_AliasTransform (e, paliashdr, lerpdata, model_matrix, bounds_matrix);
}

#include "vr/iw/r_alias_posedbox.c" // QVR: questopt5-10: the IK-posed models' boxes and cull (R_AliasPosedBox) (moved out as it was)
// QVR END

static void R_DrawAliasModel_Real (entity_t *e, aliasmode_t mode)
{
	aliashdr_t	*paliashdr, *hdr;
	lerpdata_t	lerpdata;
	float		model_matrix[16], bounds_matrix[16], mapped_matrix[16];
	float		source_clip[4], destination_clip[4];
	int		portal_split;
	aliasinstance_t	*instance;
	int			totalverts;
	int			nearflags; // QVR
	aliasdepthentry_t	*cached; // QVR: set up already in this pass over the shadow maps' lights (R_AliasDepthSlot)
	qboolean	cachehit;
	aliaseyeentry_t	*eye; // QVR: its set-up in the first eye's scene (R_AliasEyeSlot)
	qboolean	eyefound, eyekeep, eyeuse;
	int			smoothbefore;
	qboolean	posed; // QVR: IK-posed (VR_AliasBonePoses)
	unsigned char	facemask; // QVR: layered: the faces it is drawn into

	//
	// setup pose/lerp data -- do it first so we don't miss updates due to culling // QVR: the cull and the transform below and in R_AliasTransform (the diff's alignment)
	//
	// QVR BEGIN: the VR set-up: the depth and eye caches, the posed boxes, the shared transform, Tracy
	if (VR_PortalDebugHideOwn (e)) // (vr_portals_debug_hide_own: a test aid; their shadows too)
		return;
	paliashdr = (aliashdr_t *)Mod_Extradata (e->model);

	eye = mode == ALIAS_STANDARD && !aliasfaces ? R_AliasEyeSlot (e, &eyefound) : NULL;
	eyekeep = eye && !eyefound && aliaseyemode == 1;
	eyeuse = eye && eyefound && aliaseyemode == 2;
	if (eyeuse)
	{
		cached = NULL;
		cachehit = false;
		lerpdata = eye->lerpdata;
		memcpy (model_matrix, eye->model_matrix, sizeof (model_matrix));
		memcpy (bounds_matrix, eye->bounds_matrix, sizeof (bounds_matrix));
		goto transformed;
	}

	cached = mode == ALIAS_DEPTH ? R_AliasDepthSlot (e, &cachehit) : NULL;
	if (cached && cachehit)
	{
		// QVR: a ready depth row replays directly. Only posed culling needs its matrix.
		if (!cached->instok)
		{
			lerpdata = cached->lerpdata;
			memcpy (bounds_matrix, cached->bounds_matrix, sizeof (bounds_matrix));
			memcpy (model_matrix, cached->model_matrix, sizeof (model_matrix));
		}
		portal_split = 0;
		aliasdepthhits++;
		goto cull;
	}

	R_ALIAS_STEP ("alias transform", mode == ALIAS_STANDARD ? R_AliasTransformShared (e, paliashdr, &lerpdata, model_matrix, bounds_matrix) : R_AliasTransform (e, paliashdr, &lerpdata, model_matrix, bounds_matrix)); // QVR: (vr_tracy_render_detail; the first eye: the shadow pass's)
	if (eyekeep) // QVR: kept for the second eye
	{
		eye->ent = e;
		eye->model = e->model;
		eye->frame = e->frame;
		eye->skinnum = e->skinnum;
		eye->lit = 0;
		eye->boxbones = NULL; // (its box: at the cull)
		eye->lerpdata = lerpdata;
		memcpy (eye->model_matrix, model_matrix, sizeof (model_matrix));
		memcpy (eye->bounds_matrix, bounds_matrix, sizeof (bounds_matrix));
		eye->gen = aliaseyegen;
	}
transformed:
	portal_split = mode != ALIAS_DEPTH && VR_PortalAlias (e, bounds_matrix, model_matrix, mapped_matrix, source_clip, destination_clip);
	if (mode == ALIAS_DEPTH)
		aliasdepthmisses++;
cull:
	if (vr_profile_render) // QVR: (vr_profile_detail 3: the cull; ends at the lighting below)
		VR_ProfileBegin ("alias cull");
	R_ALIAS_SUB ("cull poses", posed = aliasfaces ? aliasfaces->posed : VR_AliasBonePoses (e, NULL) != 0); // QVR
	facemask = aliasfaces ? aliasfaces->bits : 0;
	if (cached && !cachehit)
		cached->boxbones = NULL; // (a new entry: no box yet)
	if (mode == ALIAS_STANDARD || mode == ALIAS_DEPTH) // QVR: the posed by their bones' box (R_AliasPosedBox)
	{
		int culled = 0; // QVR: only an empty face mask rejects the whole caster
		const qboolean looked = mode == ALIAS_STANDARD && !posed && VR_AliasLooked () && R_AliasEarlyBounds (e, paliashdr); // QVR: R_AliasPassedOver
		qboolean boxed = false; // (pmins, pmaxs hold it)
		vec3_t pmins, pmaxs;
		if (portal_split)
			;
		else if (!posed)
			R_ALIAS_SUB ("cull test", culled = !aliasfaces && !looked && !VR_FlatModelFovUncull (e) && R_CullModelForEntity (e)); // (layered: the caller culled it by face)
		else if (VR_AliasCullPosedOn (e, mode == ALIAS_DEPTH) && R_AliasPosedBoxTimed (e, paliashdr, cached && cachehit ? cached->model_matrix : model_matrix, pmins, pmaxs, cached, cachehit, eye, eyekeep ? 1 : eyeuse ? 2 : 0))
		{
			if (aliasfaces)
			{
				facemask = R_AliasFacesOf (facemask, pmins, pmaxs);
			}
			else
				culled = !VR_FlatModelFovUncull (e) && R_CullBox (pmins, pmaxs);
			boxed = true;
		}
		if (!culled && mode == ALIAS_STANDARD && !portal_split && !looked && !VR_IsViewEntity (e) && !VR_FlatModelFovUncull (e))
		{
			if (!boxed && !posed)
				R_GetEntityBounds (e, pmins, pmaxs);
			culled = (boxed || !posed) && VR_Occluded (aliasview, e, pmins, pmaxs, paliashdr->numtris); // (behind the world's walls)
		}
		if (culled || (aliasfaces && !facemask))
		{
			if (vr_profile_render)
				VR_ProfileEnd ();
			return;
		}
	}
	else if (!portal_split && !posed && !aliasfaces && !VR_FlatModelFovUncull (e) && R_CullModelForEntity(e))
	{
		if (vr_profile_render)
			VR_ProfileEnd ();
		return;
	}
	if (vr_profile_render)
		VR_ProfileEnd ();
	// QVR END

	//
	// set up for alpha blending
	//
	if (r_lightmap_cheatsafe) //no alpha in drawflat or lightmap mode
		entalpha = 1;
	else
		entalpha = ENTALPHA_DECODE(e->alpha);

	if (entalpha == 0)
		return;

	if (mode == ALIAS_SHOWSKEL && !VR_AliasBonePoses (e, NULL)) // QVR: see vr_body_debug instead
	{
		R_DrawSkeleton (paliashdr, model_matrix, &lerpdata);
		return;
	}

	//
	// set up lighting
	//
	rs_aliaspolys += paliashdr->numtris;
	// QVR BEGIN: profile (the Tracy plot: rs_aliaspolys is cleared only under r_speeds)
	vr_profcounts.aliastris += paliashdr->numtris; // QVR: profile (the Tracy plot: rs_aliaspolys is cleared only under r_speeds)
	aliasbodyflat = false; // QVR: (R_AliasLightFinishBody)
	if (mode == ALIAS_DEPTH || mode == ALIAS_XRAY) // QVR: a shadow map's caster: its depth only (none of the light it gets); an outline: its glow only
		lightcolor[0] = lightcolor[1] = lightcolor[2] = 0.f;
	else if (eyeuse && eye->lit && eye->finok && R_AliasFinishShared (e)) // QVR (eyerepeat): finished as the first eye did
	{
		VectorCopy (eye->finished, lightcolor);
	}
	else if (eyeuse && eye->lit) // QVR: the light at its origin as the first eye found it, the rest this eye's
	{
		VectorCopy (eye->light, lightcolor);
		R_ALIAS_STEP ("alias light finish", R_AliasLightFinishBody (e)); // QVR: (vr_tracy_render_detail)
	}
	else
	{
		R_ALIAS_STEP ("alias light point", R_AliasLightPoint (e));
		if (eyekeep)
			VectorCopy (lightcolor, eye->light);
		R_ALIAS_STEP ("alias light finish", R_AliasLightFinishBody (e));
		if (eyekeep) // (eyerepeat: kept for the second eye where it is the same there)
		{
			eye->finok = R_AliasFinishShared (e);
			VectorCopy (lightcolor, eye->finished);
		}
	}
	// QVR END

	//
	// draw it
	//

	if (r_fullbright_cheatsafe || mode == ALIAS_SHOWTRIS)
		lightcolor[0] = lightcolor[1] = lightcolor[2] = 0.5f;

	if (mode == ALIAS_SHOWTRIS || mode == ALIAS_XRAY) // QVR: (an outline is added on, whole)
		entalpha = 1.f;

	nearflags = mode == ALIAS_STANDARD ? VR_AliasNearEye (e, model_matrix, paliashdr, aliasview ? aliasview->origin : (const float (*)[3]) &r_refdef.vieworg, aliasview ? aliasview->eyes : 1) : 0; // QVR
	// QVR BEGIN (drawcalls): why (vr_gl_passes); near the eyes: its own batch
	aliasbatchbreak = R_Alias_CanAddToBatch (e, posed);
	if (!aliasbatchbreak && portal_split && ibuf.count + 2 > countof(ibuf.inst))
		aliasbatchbreak = ALIASBREAK_PORTAL;
	if (!aliasbatchbreak && ibuf.count && aliasnear != nearflags)
		aliasbatchbreak = ALIASBREAK_NEAR;
	if (aliasbatchbreak)
		R_FlushAliasInstances (mode == ALIAS_SHOWTRIS);
	aliasbatchbreak = ALIASBREAK_NONE; // (any other flush: the list's end)
	// QVR END

	if (!ibuf.count)
	// QVR BEGIN: a new batch's near flags and needs
	{
		ibuf.ent = e;
		ibuf.posed = posed; // QVR: stable until the batch flushes
		aliasnear = nearflags; // QVR
		aliasneeds = 0; // QVR: (each instance's added at its end)
	}
	// QVR END

	// QVR BEGIN: layered shadow casters: its faces (a posed one's: those its box reaches)
	aliasinstfaces[ibuf.count] = facemask; // QVR: layered shadow casters: its faces (a posed one's: those its box reaches)
	if (aliasfaces)
		aliasfacebuf.slots[ibuf.count] = cached;
	aliasinstents[ibuf.count] = e; // QVR: (a posed batch's bones: R_AliasPosedJoin)
	aliasinstflat[ibuf.count] = aliasbodyflat; // QVR (C5f)
	if (aliasbodyflat)
		VectorCopy (aliasbodyperpixel, aliasinstperpixel[ibuf.count]);
	// QVR END
	instance = &ibuf.inst[ibuf.count++];

	// QVR BEGIN: the pass's first set-up of it (vr_shadow_setup_share), its swing rows added to this batch
	if (cached && cachehit && cached->instok) // QVR: the pass's first set-up of it (vr_shadow_setup_share), its swing rows added to this batch
	{
		int at, shift;
		*instance = cached->inst;
		at = VR_AnimSmoothReplay (0, cached->smoothfirst, cached->smoothrows, ibuf.count == 1);
		shift = at - cached->smoothat;
		if (instance->vr.smooth[2] > 0)
			instance->vr.smooth[2] += shift;
		else if (instance->vr.smooth[2] < 0)
			instance->vr.smooth[2] -= shift;
		if (instance->vr.smooth[3] >= 2)
			instance->vr.smooth[3] += shift;
		return; // (a caster: no gates, no pose check)
	}
	// QVR END

	MatrixTranspose4x3 (model_matrix, instance->worldmatrix);

	instance->lightcolor[0] = lightcolor[0];
	instance->lightcolor[1] = lightcolor[1];
	instance->lightcolor[2] = lightcolor[2];
	instance->alpha = entalpha;
	instance->pose1 = lerpdata.pose1;
	instance->pose2 = lerpdata.pose2;
	instance->blend = lerpdata.blend;

	// QVR BEGIN: the total vertices from the caches (the shadow pass's, the first eye's)
	if (cached && cachehit)
		totalverts = cached->totalverts;
	else if (eyeuse && eye->lit)
		totalverts = eye->totalverts;
	else
		for (hdr = paliashdr, totalverts = 0; hdr; hdr = Mod_NextSurface (hdr))
			totalverts += hdr->numverts_vbo;
	// QVR END

	if (paliashdr->poseverttype == PV_QUAKE1 || paliashdr->poseverttype == PV_MD3)
	{
		instance->pose1 *= totalverts;
		instance->pose2 *= totalverts;
	}
	else if (paliashdr->poseverttype == PV_IQM)
	{
		instance->pose1 *= paliashdr->numbones;
		instance->pose2 *= paliashdr->numbones;
	}

	// QVR BEGIN: the rest of the first eye's set-up, its swing rows added to this batch
	if (eyeuse && eye->lit && eye->vrok) // QVR: the rest of the first eye's set-up, its swing rows added to this batch
	{
		int at, shift;
		instance->padding = eye->zeroblend;
		instance->vr = eye->vr;
		at = VR_AnimSmoothReplay (0, eye->smoothfirst, eye->smoothrows, ibuf.count == 1);
		shift = at - eye->smoothat;
		if (instance->vr.smooth[2] > 0)
			instance->vr.smooth[2] += shift;
		else if (instance->vr.smooth[2] < 0)
			instance->vr.smooth[2] -= shift;
		if (instance->vr.smooth[3] >= 2)
			instance->vr.smooth[3] += shift;
		goto instanced;
	}
	if (cached && cachehit) // QVR
		instance->padding = cached->zeroblend;
	else
		R_ALIAS_STEP ("alias zero blend", instance->padding = VR_AliasZeroBlend (e, paliashdr, totalverts)); // QVR: (vr_tracy_render_detail)
	if (cached && !cachehit) // QVR: kept for the pass's other lights
	{
		cached->ent = e;
		cached->model = e->model;
		cached->frame = e->frame;
		cached->lerpdata = lerpdata;
		cached->totalverts = totalverts;
		cached->zeroblend = instance->padding;
		memcpy (cached->model_matrix, model_matrix, sizeof (model_matrix));
		memcpy (cached->bounds_matrix, bounds_matrix, sizeof (bounds_matrix));
		cached->instok = 0; // (below, once its instance is made)
		cached->gpurow = 0;
		if (!posed)
			cached->boxbones = NULL; // (a posed one's: kept at the cull)
		cached->gen = aliasdepthgen;
	}
	R_ALIAS_STEP ("alias vr instance", VR_AliasInstance (e, model_matrix, paliashdr, mode == ALIAS_DEPTH ? 2 : mode == ALIAS_STANDARD, &instance->vr)); // QVR
	if (mode == ALIAS_XRAY) // QVR: an outline through walls: its own glow (vr/vr_arenaxray.cpp)
		instance->vr.glow[0] = VR_ArenaXrayGlow (e);
	smoothbefore = ibuf.count == 1 ? 0 : VR_AnimSmoothRows (0); // (a batch's first instance starts its rows)
	R_ALIAS_STEP ("alias smooth", R_AliasSmoothInstance (e, paliashdr, &lerpdata, totalverts, instance, ibuf.count - 1, 0)); // QVR: r_lerpmodels 3
	if (cached && !cachehit && aliasdepthkeep) // QVR: its swing rows kept for the pass's other lights (vr_shadow_setup_share)
	{
		cached->smoothrows = VR_AnimSmoothRows (0) - smoothbefore;
		cached->smoothfirst = VR_AnimSmoothKeep (0, smoothbefore, cached->smoothrows);
		cached->smoothat = smoothbefore;
		if (cached->smoothfirst >= 0)
		{
			VR_TemporalAliasMotion (e, totalverts, 0, instance->motion); // (a caster's: none; done here for the copy)
			cached->inst = *instance;
			cached->instok = 1;
		}
	}
	if (eyekeep) // QVR: kept for the second eye
	{
		int rows = VR_AnimSmoothRows (0) - smoothbefore;
		eye->smoothfirst = VR_AnimSmoothKeep (0, smoothbefore, rows);
		eye->smoothrows = rows;
		eye->smoothat = smoothbefore;
		eye->totalverts = totalverts;
		eye->zeroblend = instance->padding;
		eye->vr = instance->vr;
		eye->lit = eye->smoothfirst >= 0;
		eye->vrok = VR_AliasEyeShareable (e); // (eyerepeat: was every model but the view entities)
	}
instanced:
	R_ALIAS_STEP ("alias motion", VR_TemporalAliasMotion (e, totalverts, mode == ALIAS_STANDARD, instance->motion)); // QVR: its previous frame's positions
	instance->motion[2] = mode == ALIAS_STANDARD && VR_FlatModelFovEntity (e); // QVR: flatscreen play's model FOV
	aliasneeds |= VR_AliasPlainNeeds (&instance->vr); // QVR: the plain form only if none of the batch needs what it leaves out (a portal's copy: the same)
	if (mode == ALIAS_STANDARD)
		VR_DebugAliasPose (e, paliashdr, lerpdata.pose1, lerpdata.pose2, lerpdata.blend, model_matrix); // QVR: vr_debug_pose_check
	if (portal_split)
	{
		aliasinstance_t* copy;
		aliasinstents[ibuf.count] = e; // QVR
		aliasinstflat[ibuf.count] = aliasinstflat[ibuf.count - 1]; // QVR (C5f)
		VectorCopy (aliasinstperpixel[ibuf.count - 1], aliasinstperpixel[ibuf.count]);
		copy = &ibuf.inst[ibuf.count++];
		*copy = *instance; // exact current pose, bone buffer, skin and wounds
		copy->motion[0] = copy->motion[1] = -1; // QVR: (the gate's other side: no slots of its own)
		memcpy (instance->vr.portalclip, source_clip, sizeof(source_clip));
		memcpy (copy->vr.portalclip, destination_clip, sizeof(destination_clip));
		MatrixTranspose4x3 (mapped_matrix, copy->worldmatrix);
	}
	// QVR END
}

#include "vr/iw/r_alias_wounds.c" // QVR: wounds painted on models (R_PaintAliasWounds: vr/vr_wounds.cpp) (moved out as it was)

/*
=================
R_DrawAliasModels
=================
*/
void R_DrawAliasModels (entity_t **ents, int count)
{
	int i;
	R_AliasPassBegin (); // QVR
	// QVR BEGIN (aliaspool): parts of their set-up run ahead on the job pool (vr_alias_jobs), the model being set up named
	VR_AliasPrepBegin (ents, aliaseyemode >= 2 ? 0 : count); // (none in the second eye: its models take the first's, vr_alias_eye_cache)
	for (i = 0; i < count; i++)
		if (!VR_AliasDebugHidden (ents[i])) // (vr_debug_hide_models)
		{
			VR_AliasPrepSelect (i);
			R_ALIAS_STEP ("alias model", R_DrawAliasModel_Real (ents[i], ALIAS_STANDARD)); // (vr_tracy_render_detail)
		}
	VR_AliasPrepSelect (-1);
	R_FlushAliasInstances (false);
	VR_AliasPrepEnd ();
	// QVR END
	R_AliasPassEnd (); // QVR
}

#include "vr/iw/r_alias_sortdepth.c" // QVR: the opaque pass's order (R_AliasSortByProgram, R_AliasDrawsFirst); the shadow maps' casters (R_DrawAliasModelsDepth, R_DrawAliasModelsDepthLayered) (moved out as it was)

/*
=================
R_DrawAliasModels_ShowTris
=================
*/
void R_DrawAliasModels_ShowTris (entity_t **ents, int count)
{
	int i;
	R_AliasPassBegin (); // QVR
	aliaszrange = R_AliasTrianglesRange (count ? ents[0] : NULL); // QVR
	for (i = 0; i < count; i++)
		R_DrawAliasModel_Real (ents[i], ALIAS_SHOWTRIS);
	R_FlushAliasInstances (true);
	aliaszrange = QVK_RANGE_FULL;
	R_AliasPassEnd (); // QVR
}

// QVR BEGIN: the models drawn again as a glowing outline where something stands in front of them
/*
=================
R_DrawAliasModels_Xray -- QVR: the models drawn again as a glowing outline where something stands in front of them
(their rim glow only, VR_ArenaXrayGlow, added onto the scene; vr/vr_arenaxray.cpp: a Survival Arena wave's last foes)
=================
*/
void R_DrawAliasModels_Xray (entity_t **ents, int count)
{
	int i;
	if (!count)
		return;
	R_AliasPassBegin ();
	aliasxray = true;
	for (i = 0; i < count; i++)
		R_DrawAliasModel_Real (ents[i], ALIAS_XRAY);
	R_FlushAliasInstances (false);
	aliasxray = false;
	R_AliasPassEnd ();
}
// QVR END

/*
=================
R_DrawAliasModels_ShowSkel
=================
*/
void R_DrawAliasModels_ShowSkel (entity_t **ents, int count)
{
	int i;
	for (i = 0; i < count; i++)
		R_DrawAliasModel_Real (ents[i], ALIAS_SHOWSKEL);
}

#include "vr/iw/r_alias_hooks.c" // QVR: what r_passes.c calls (R_Alias_Gather, R_Alias_Draw, R_AliasTranslucent_Draw, R_ViewModel_Draw)
#include "vr/iw/r_alias_eyestest.c" // QVR: vr_alias_eyes: the models of two eyes in one pass against each eye alone
