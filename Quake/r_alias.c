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
#include "vid.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "vr/vr_profile.h"
#include "glquake.h"
#include "host.h"
#include "q_gl.h"
#include "vr/vr_retro.h"
#include "vr/vr_tracy.h" // QVR: profiling scopes (compiled out of normal builds)
#include "vr/vr_api_fs.h"
#include "vr/vr_api_proto.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
// QVR END

extern cvar_t gl_overbright_models, gl_fullbrights, r_lerpmodels, r_lerpmove; //johnfitz
extern cvar_t scr_fov, cl_gun_fovscale, cl_gun_x, cl_gun_y, cl_gun_z;
extern cvar_t r_oit;

//up to 16 color translated skins
gltexture_t *playertextures[MAX_SCOREBOARD]; //johnfitz -- changed to an array of pointers

const float	r_avertexnormals[NUMVERTEXNORMALS][3] = {
#include "anorms.h"
};

typedef enum { ALIAS_STANDARD, ALIAS_SHOWTRIS, ALIAS_SHOWSKEL, ALIAS_DEPTH, ALIAS_XRAY, } aliasmode_t; // QVR: ALIAS_DEPTH, the shadow maps' casters (depth only: no lighting); ALIAS_XRAY, an outline through walls (R_DrawAliasModels_Xray)

extern vec3_t	lightcolor; //johnfitz -- replaces "float shadelight" for lit support

static float	entalpha; //johnfitz
// QVR BEGIN: the depth, outline and clip passes' state (aliasdepth, aliasxray, aliasclipon)
static qboolean	aliasdepth; // QVR: drawing the shadow maps' casters (R_DrawAliasModelsDepth)
static qboolean	aliasxray; // QVR: drawing models' outlines through walls (R_DrawAliasModels_Xray)
// QVR (questopt5-8): GL_CLIP_DISTANCE1 (the teleporter's half, the shadow clip) on; left on between R_DrawAliasModels'
// batches (aliasclipkeep: nothing else is drawn between them), off after its last (r_perf_off 64: off after each batch).
static qboolean	aliasclipon; // seat-shared: the GL context's state
static qboolean	aliasclipkeep; // seat-shared: within R_DrawAliasModels
static void R_AliasClipOff (void)
{
	if (aliasclipon)
		glDisable (GL_CLIP_DISTANCE1);
	aliasclipon = false;
}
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
static const unsigned char	*aliasfaces;

#ifndef GL_DEPTH_CLAMP
#define GL_DEPTH_CLAMP 0x864F
#endif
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
	int32_t		motion[4]; // QVR: temporal AA's vertex slots (VR_TemporalAliasMotion; the shader's Motion)
} aliasinstance_t;

struct ibuf_s {
	int			count;
	entity_t	*ent;

	struct {
		float	matviewproj[16];
		vec3_t	eyepos;
		float	dlightsflat; // QVR (C5h): the shader's BatchDlightsFlat: 1 the batch's dynamic lights added flat on the CPU (your body, vr_gl_alias_body 2)
		vec4_t	fog;
		float	dither;
		// QVR BEGIN: the shader's flat FOV numbers; the mesh pools' base vertex and bases (questopt5-12)
		float	flatfov[3]; // QVR: the shader's FlatFovScale, FlatFovNear, FlatFovFar (VR_FlatModelFovNumbers)
		int		basevertex; // QVR (questopt5-12): the shader's BatchBaseVertex (the draws' base vertex: gl_mesh.c's pools)
		unsigned	posebase, fracbase; // QVR (questopt5-12): BatchPoseBase, BatchFracBase (the whole pool bound)
		int		_basepad;
		// QVR END
	} global;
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
		VR_DebugDrawnMove (e, lerpdata->origin);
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
	VR_AliasLightModifier (e, lightcolor); // QVR
	VectorMA (lightcolor, gl_overbright_models.value ? 0.5f : 1.f, flatdyn, lightcolor); // QVR (C5f): (the vertex shader doubles overbright models' light)
}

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
	aliasbodyflat = VR_ModelDlightsPerPixel () && GL_AliasFormAvailable (ALIASFORM_BODY) && VR_AliasBodyFlat (e);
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
	return !aliasbodyflat && VR_ModelDlightsPerPixel () && !VR_IsViewEntity (e) && !((int) r_perf_off.value & 134217728);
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

/*
=================
R_FlushAliasInstances
=================
*/
#include "vr/iw/r_alias_meshpool.c" // QVR: questopt5-12: the alias mesh pools' draws (base vertex, attributes; R_AliasDrawSurf, R_AliasMeshBase, R_AliasMeshAttribs) (moved out as it was)

static void R_FlushAliasInstancesNow (qboolean showtris);
void R_FlushAliasInstances (qboolean showtris)
{
	// QVR BEGIN: the flush timed (vr_profile_detail 3), Tracy
	if (ibuf.count) // QVR (aliaspool): the batch's rows into vr_alias_rows_hash (once called)
		VR_AliasRowsHash (ibuf.inst, (int) (ibuf.count * sizeof (ibuf.inst[0])), ibuf.count, aliasnear | aliasneeds << 4);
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
	qmodel_t* model;
	aliashdr_t* mainhdr, *hdr;
	qboolean	alphatest, translucent, oit;
	// QVR BEGIN: layered shadow casters; depth-only casters; the instances drawn
	qboolean	a2c; // QVR
	qboolean	layered; // QVR: into all their faces at once (aliasfaces)
	qboolean	depthonly, notex; // QVR: a caster without a fragment shader; and so no textures bound for it
	int			drawcount; // QVR: instances drawn (layered: an instance once per face)
	int			i, f; // QVR
	// QVR END
	int			totalverts;
	int			poseverttype;
	int			skinnum, anim, mode;
	unsigned	state, opaque_state, transparent_state;
	GLuint		buf;
	GLbyte* ofs;
	size_t		ibuf_size;
	GLuint		buffers[2];
	GLintptr	offsets[2];
	GLsizeiptr	sizes[2];
	// QVR BEGIN: the normal map; the gloves' paint; the IK bones; the mesh pools
	gltexture_t* textures[4];	// QVR: and the normal map
	gltexture_t* glovepaint[3];	// QVR: a glove's painted leather (vr_glove_paint), painted nails' mask (vr_nails)
	const float	*vrbones;	// QVR: bone matrices of an IK-posed body
	int			numvrbones;	// QVR
	GLuint		vrbonebuf;	// QVR
	GLbyte		*vrboneofs;	// QVR
	GLuint		shadeprog;	// QVR: the shading program (glprogs.alias, or its opaque form without discard)
	qboolean	dlightsflat;	// QVR (C5h): the batch's dynamic lights added flat on the CPU (BatchDlightsFlat)
	int			formid;		// QVR: the program's form for vr_gl_passes (1 full, 2 opaque, 3 plain, 4 gore, 5 skin, 6 body, 7 lean; ALIASVAR_* << 3)
	int			draws0;		// QVR: the draw count before the batch (vr_gl_passes)
	int			lrzflags;	// QVR: VR_LRZ_* states drawn with (vr_gl_passes; qlrz2)
	int			dbglrz, probeafter; // QVR: vr_debug_alias_lrz's bits; the LRZ probe after this batch (questperf2)
	intptr_t	meshbase;	// QVR (questopt5-12): its first vertex's offset in its pool when drawn by base vertex (0: not)
	GLsizeiptr	poolbind;	// QVR (questopt5-12): its poses read through its whole pool bound, the pool's size (0: its own range)
	qboolean	texmeasure;	// QVR (questopt5-13, r_perf_off 4194304): no texture bound (aliastexmeasureview)
	// QVR END

	if (!ibuf.count)
		return;
	draws0 = vr_profcounts.drawcalls; // QVR: vr_gl_passes' alias batches
	lrzflags = 0; // QVR

	model = ibuf.ent->model;
	mainhdr = (aliashdr_t*)Mod_Extradata (model);

	// QVR BEGIN: layered shadow casters: a draw per instance and face it reaches (the faces in aliasinstfaces)
	layered = aliasdepth && aliasfaces && glprogs.alias_depth_layered[mainhdr->poseverttype];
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
	anim = (int)(cl.time * 10) & 3;

	// QVR BEGIN: questperf2's bisect of the opaque pass's batches (vr_debug_alias_first/_count/_probe_at, vr_debug_alias_lrz)
	dbglrz = 0; // QVR: questperf2's bisect of the opaque pass's batches (vr_debug_alias_first/_count/_probe_at, vr_debug_alias_lrz)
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

	GL_BeginGroup (model->name);
	if (vr_profile_render == 2) // QVR (questopt5-8, vr_profile_detail 4): the batch's steps (R_FLUSH_STEP)
		VR_ProfileBegin ("flush setup");
	poseverttype = mainhdr->poseverttype;

	alphatest = model->flags & MF_HOLEY ? 1 : 0;
	translucent = !aliasxray && !ENTALPHA_OPAQUE (ibuf.ent->alpha); // QVR: (an outline through walls is its own blend)
	oit = translucent && R_GetEffectiveAlphaMode () == ALPHAMODE_OIT;
	// QVR BEGIN: the OIT targets cleared at their first draw; the shader's mode; the depth-only and opaque forms
	if (oit) // QVR: the OIT targets cleared at their first draw
		R_PrepareOITDraw (1);
	mode = R_AliasShaderMode ();
	depthonly = aliasdepth && !alphatest && !translucent; // QVR: a shadow map's opaque casters: no fragment shader (holey skins keep theirs)
	shadeprog = GL_AliasProgram (oit, mode, alphatest, poseverttype); // QVR: made when first asked for under ES (GL_ShadersLazyStart)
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
	formid = 1;
	if (!translucent && !alphatest && !aliasdepth && !aliasxray && !showtris && GL_AliasFormAvailable (ALIASFORM_OPAQUE) && VR_AliasOpaqueForm (ibuf.ent)
		&& !((int) r_perf_off.value & 128)) // QVR (questopt5-8, r_perf_off 128: the forms off, every batch the full program: the programs' switches' CPU cost)
	// QVR END
	{
		// QVR BEGIN: no discard: hidden pixels rejected before shading on a tiler (vr_gl_alias_opaque); the forms' variants
		// qtune: the forms' variant: no fullbright read when none of the batch's skins has fullbrights (each pixel read
		// the 1x1 black texture: -1.05 ms of the Quest 3's posed head, C5h), no lights' loop when they are all added flat
		int variant = dlightsflat ? ALIASVAR_FLAT : 0;
		if (gl_fullbrights.value && !r_lightmap_cheatsafe)
		{
			qboolean fb = false;
			for (hdr = VR_AliasSurfaceFirst (ibuf.ent, mainhdr); hdr && !fb; hdr = VR_AliasSurfaceNext (ibuf.ent, mainhdr, hdr))
			{
				skinnum = ibuf.ent->skinnum;
				if ((skinnum >= hdr->numskins) || (skinnum < 0)) skinnum = 0;
				fb = hdr->fbtextures[skinnum][anim] != NULL;
			}
			variant |= fb ? 0 : ALIASVAR_NOFB;
		}
		else
			variant |= ALIASVAR_NOFB;
		formid = 2;
		if (VR_GLESForm (VR_GLES_FORM_GLSL)) // (the PC's plain forms, vr_gl_pc_forms 1, only where one fits: no bare opaque form)
			shadeprog = GL_AliasFormProgram (ALIASFORM_OPAQUE, mode, poseverttype); // QVR: no discard: hidden pixels rejected before shading on a tiler (vr_gl_alias_opaque)
		else
			formid = 1;
		if (GL_AliasFormAvailable (ALIASFORM_LEAN) && VR_AliasLeanUse (ibuf.ent, aliasneeds))
		{
			variant &= GL_AliasFormVariants (); // QVR (questspikes3): the world's models' lean form (vr_models_lean)
			shadeprog = GL_AliasFormProgramV (ALIASFORM_LEAN, variant | VR_AliasLeanVertexLight (), mode, poseverttype);
			formid = 7 | (variant << 3);
		}
		else if (GL_AliasFormAvailable (ALIASFORM_PLAIN) && VR_AliasPlainUse (aliasneeds))
			formid = 3; // QVR: ... nor the features none of its instances has (vr_gl_alias_plain)
		else if (GL_AliasFormAvailable (ALIASFORM_GORE) && VR_AliasGoreUse (aliasneeds))
			formid = 4; // QVR: ... or all but the wounds and dents (vr_gl_alias_gore)
		else if (GL_AliasFormAvailable (ALIASFORM_SKIN) && VR_AliasSkinUse (aliasneeds))
			formid = 5; // QVR: ... or all but those and the skin tone (vr_gl_alias_skin)
		if (formid >= 3 && formid <= 5)
		{
			variant &= GL_AliasFormVariants ();
			shadeprog = GL_AliasFormProgramV (formid == 3 ? ALIASFORM_PLAIN : formid == 4 ? ALIASFORM_GORE : ALIASFORM_SKIN, variant, mode, poseverttype);
			formid |= variant << 3;
			if (VR_AliasBodyLight (ibuf.ent) && !VR_AliasBodyFlat (ibuf.ent))
			{
				shadeprog = GL_AliasFormProgram (ALIASFORM_BODY, mode, poseverttype); // QVR: your body in those forms lit at its vertices (vr_gl_alias_body 1)
				formid = 6;
			}
		}
	}
	if ((dbglrz & 128) && formid >= 2 && GL_AliasMinProgram (mode, poseverttype)) // QVR (questspikes6, vr_debug_armour 128): its pixels the skin times the vertex light
		shadeprog = GL_AliasMinProgram (mode, poseverttype);
	if (dbglrz & 4) // QVR (questperf2): shaded by the depth-only program
		shadeprog = glprogs.alias_depth[poseverttype];
	if (depthonly)
		GL_UseProgram (layered ? glprogs.alias_depth_layered[poseverttype] : glprogs.alias_depth[poseverttype]);
	else
		GL_UseProgram (shadeprog);
	if (!aliasdepth && !aliasxray && !showtris && !translucent) // QVR (questopt5-8): its next frame's place (R_AliasSortByProgram)
		model->vrdrawprog = shadeprog;
	notex = depthonly && aliasdepthshare; // QVR: none of the fragment shader's textures bound (vr_shadow_setup_share)
	texmeasure = ((int) r_perf_off.value & 4194304) && aliastexmeasureview == r_framecount; // QVR (questopt5-13: a measure)
	if (!notex)
		aliastexmeasureview = r_framecount;
	if (layered) // QVR: the faces' view-projections and the draws (holey skins are drawn a face at a time: vr_lighting.cpp)
	{
		GLuint		facebuf;
		GLbyte		*faceofs;
		GLsizeiptr	facesize = (GLsizeiptr)(sizeof (aliasfacebuf.viewproj) + sizeof (aliasfacebuf.draws[0]) * drawcount);
		GL_Upload (GL_SHADER_STORAGE_BUFFER, &aliasfacebuf, facesize, &facebuf, &faceofs);
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 7, facebuf, (GLintptr)faceofs, facesize);
	}

	if (!(dbglrz & 2)) // QVR (questperf2)
	{
	if (!aliasclipon) // QVR (questopt5-8: kept on through R_DrawAliasModels' batches)
		glEnable (GL_CLIP_DISTANCE1); // QVR: each instance keeps its half of the teleporter
	aliasclipon = true;
	VR_AliasShadowClip (); // QVR: clipped virtual-light shadow, or a disabled plane
		// QVR END
	}
	else
		R_AliasClipOff (); // QVR

	if (poseverttype == PV_IQM)
		state = GLS_CULL_BACK | GLS_ATTRIBS (5);
	else
		state = GLS_CULL_BACK | GLS_ATTRIBS (1);
	// QVR BEGIN: mirroring flips the winding; two-sided leather; qlrz2's trace
	if (VR_AliasMirrored (ibuf.ent)) // QVR: mirroring flips the winding
		state = (state & ~GLS_MASK_CULL) | GLS_CULL_FRONT;
	if (VR_AliasTwoSided (ibuf.ent)) // QVR: the joints' leather, a sheet: its lap where the plates' rows cross seen from behind
		state = (state & ~GLS_MASK_CULL) | GLS_CULL_NONE;
	if (aliasnear & 2) // QVR: an eye inside a held item: its inside blocks the view (vr_nearclip_held 2)
		state = (state & ~GLS_MASK_CULL) | GLS_CULL_NONE;
	if (aliasnear & 1) // QVR: a held item nearer than the near plane is drawn at it, not cut (vr_nearclip_held)
		glEnable (GL_DEPTH_CLAMP);
	if (vr_glpass_trace) // QVR (qlrz2)
		lrzflags |= ((aliasnear & 1) ? VR_LRZ_CLAMP : 0) | ((state & GLS_MASK_CULL) == GLS_CULL_NONE ? VR_LRZ_TWOSIDED : 0)
			| (!depthonly && (formid == 1 || alphatest) ? VR_LRZ_DISCARD : 0);
	// QVR END

	opaque_state = (state | GLS_BLEND_OPAQUE) & ~(GLS_BLEND_ALPHA_OIT | GLS_NO_ZWRITE);
	transparent_state = (state | GLS_BLEND_ALPHA) & ~(GLS_BLEND_OPAQUE | GLS_CULL_BACK);

	if (translucent)
	{
		GL_SetState ((state | GLS_BLEND_ALPHA_OIT | GLS_NO_ZWRITE) & ~GLS_CULL_BACK);
	}

	memcpy (ibuf.global.matviewproj, r_matviewproj, sizeof (r_matviewproj));
	memcpy (ibuf.global.eyepos, r_refdef.vieworg, sizeof (r_refdef.vieworg));
	VR_FlatModelFovNumbers (ibuf.global.flatfov, aliasdepth); // QVR: flatscreen play's model FOV (never a shadow map's)
	memcpy (ibuf.global.fog, r_framedata.fogdata, 3 * sizeof (float));
	ibuf.global.fog[3] =
		gl_overbright_models.value ?
		-fabs (r_framedata.fogdata[3]) :
		fabs (r_framedata.fogdata[3])
		;
	if (aliasxray) // QVR: an outline through walls fades into black fog, not into the fog's colour (it is added on)
		ibuf.global.fog[0] = ibuf.global.fog[1] = ibuf.global.fog[2] = 0.f;
	ibuf.global.dither = r_framedata.screendither;
	// QVR BEGIN: C5h: flat lights; the mesh pools' base vertex and bound pool; the IK bones
	ibuf.global.dlightsflat = dlightsflat ? 1.f : 0.f; // QVR (C5h)
	meshbase = R_AliasMeshBase (model, mainhdr, poseverttype); // QVR (questopt5-12): drawn by base vertex in its pool
	ibuf.global.basevertex = aliasbasevertex;
	// QVR (questopt5-12): the poses read through the whole pool bound (the same binding for every batch in it), from
	// their first element (r_perf_off 2097152: its own range bound, as before)
	poolbind = poseverttype != PV_IQM && !((int) r_perf_off.value & 2097152) ? GLMesh_PoolBindSize (model) : 0;
	ibuf.global.posebase = poolbind ? (unsigned) (mainhdr->vbovertofs / (intptr_t) sizeof (meshxyz_t)) : 0;
	ibuf.global.fracbase = poolbind && poseverttype == PV_QUAKE1 ? (unsigned) (mainhdr->vbofracofs / (intptr_t) sizeof (unsigned)) : 0;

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
	// QVR END
	ibuf_size = sizeof (ibuf.global) + sizeof (ibuf.inst[0]) * ibuf.count;
	GL_Upload (GL_SHADER_STORAGE_BUFFER, &ibuf.global, ibuf_size, &buf, &ofs);
	// QVR BEGIN: profile (a model drawn into a view: layered, once per face)
	vr_profcounts.aliasdrawn += drawcount; // QVR: profile (a model drawn into a view: layered, once per face)

	if (numvrbones) // QVR
		GL_Upload (GL_SHADER_STORAGE_BUFFER, vrbones, sizeof (bonepose_t) * numvrbones, &vrbonebuf, &vrboneofs);
	// QVR END

	for (hdr = mainhdr, totalverts = 0; hdr; hdr = Mod_NextSurface (hdr))
		totalverts += hdr->numverts_vbo;

	buffers[0] = buf;
	offsets[0] = (GLintptr)ofs;
	sizes[0] = ibuf_size;
	switch (poseverttype)
	{
	case PV_IQM:
		// QVR BEGIN: the entity's own bone matrices instead of the model's poses
		if (numvrbones) // QVR: the entity's own bone matrices instead of the model's poses
		{
			buffers[1] = vrbonebuf; offsets[1] = (GLintptr)vrboneofs; sizes[1] = sizeof (bonepose_t) * numvrbones; // QVR
			break; // QVR
		} // QVR
		// QVR END
		buffers[1] = model->meshvbo; offsets[1] = mainhdr->vboposeofs; sizes[1] = sizeof (bonepose_t) * mainhdr->numbones * mainhdr->numposes;
		break;
	case PV_MD3:
		buffers[1] = model->meshvbo; offsets[1] = mainhdr->vbovertofs; sizes[1] = sizeof (md3pose_t) * totalverts * mainhdr->numposes;
		break;
	case PV_QUAKE1:
		buffers[1] = model->meshvbo; offsets[1] = mainhdr->vbovertofs; sizes[1] = sizeof (meshxyz_t) * totalverts * mainhdr->numposes;
		break;
	default:
		if (vr_profile_render == 2) // QVR
			VR_ProfileEnd ();
		return;
	}

	GL_BindBuffer (GL_ARRAY_BUFFER, model->meshvbo);
	GL_BindBuffer (GL_ELEMENT_ARRAY_BUFFER, model->meshindexesvbo);
	// QVR BEGIN: the whole pool, each binding by itself (GL_BindBufferRange keeps one that holds it)
	if (poolbind) // QVR (questopt5-12): the whole pool, each binding by itself (GL_BindBufferRange keeps one that holds it)
	{
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 1, buffers[0], offsets[0], sizes[0]);
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 2, model->meshvbo, 0, poolbind);
		if (poseverttype == PV_QUAKE1)
			GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 11, model->meshvbo, 0, poolbind);
	}
	else
	{
	// QVR END
	GL_BindBuffersRange (GL_SHADER_STORAGE_BUFFER, 1, 2, buffers, offsets, sizes);
	// QVR BEGIN: the dequantised offsets (PoseFrac: vr/vr_mdldequant.cpp); r_lerpmodels 3's swings
	if (poseverttype == PV_QUAKE1) // QVR: the dequantised offsets (PoseFrac: vr/vr_mdldequant.cpp)
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 11, model->meshvbo, mainhdr->vbofracofs, sizeof (unsigned) * totalverts * mainhdr->numposes);
	}
	VR_AnimSmoothBind (ibuf.ent, 0); // QVR: r_lerpmodels 3's swings (the model's rig: its rest pose, the instances' bones)
	if (!(dbglrz & 8)) // QVR (questperf2)
	// QVR END
	{
	VR_DentBind (); // QVR: the flesh dents (Dents: vr/vr_dents.cpp)
	VR_BarrelMaskBind (); // QVR: hot barrels' masks (BarrelMasks: vr/vr_barrelmask.cpp)
	VR_HumlookBind (); // QVR: the armed humanoids' recolour masks (HumMasks: vr/vr_humlook.cpp)
	}
	if (!notex && !(dbglrz & 8) && !texmeasure) // QVR: (the fragment shader's only)
	{
		// QVR BEGIN: the reflections' cube map (EnvCube) and the wound masks
		GL_BindNative (GL_TEXTURE14, GL_TEXTURE_CUBE_MAP, VR_EnvCubeTexture ()); // QVR: the reflections' cube map (EnvCube)
		GL_BindNative (GL_TEXTURE13, GL_TEXTURE_2D_ARRAY, VR_WoundTexture ()); // QVR: the wound masks (WoundMasks)
		GL_BindNative (GL_TEXTURE15, GL_TEXTURE_2D_ARRAY, VR_WoundFineTexture ()); // QVR: your own finer ones (WoundMasksFine)
		GL_BindNative (GL_TEXTURE10, GL_TEXTURE_2D_ARRAY, VR_WoundBloodTexture ()); // QVR: the blood on them not yours (WoundBloodFine)
		// QVR END
	}

	R_AliasMeshAttribs (model, mainhdr, poseverttype, meshbase); // QVR (questopt5-12): a pool's kept, or its own

	R_FLUSH_STEP ("flush draw"); // QVR
	if (!translucent)
		GL_SetState (opaque_state);
	// QVR BEGIN: an outline through walls (R_DrawAliasModels_Xray); alpha to coverage
	if (aliasxray) // QVR: an outline through walls (R_DrawAliasModels_Xray): added onto the scene's colour (not its alpha),
	{			   // only where something stands in front of it, writing no depth
		GL_SetState (state | GLS_BLEND_ALPHA | GLS_NO_ZWRITE);
		glBlendFunc (GL_ONE, GL_ONE);
		glColorMask (GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);
		glDepthFunc (gl_clipcontrol_able ? GL_LESS : GL_GREATER);
	}
	VR_TemporalMotionWrites (!translucent && !aliasdepth && !aliasxray && !(dbglrz & 32)); // QVR: the opaque ones write their motion vectors (vr/vr_temporal.cpp)
	if (!translucent && !aliasdepth && !aliasxray && !alphatest && !showtris && !(dbglrz & 16) && VR_AliasDepthPrepass (ibuf.ent)) // QVR (mvalias: the multiview pass's too, its depth program's twin)
	{ // QVR: your body's depth first (the world's models too): its opaque skins with no fragment shader, the same instances and
	  // the same invariant gl_Position, so that the shading below runs once a pixel (it passes the depth equal, no writes)
		VR_GPUZoneBegin ("body depth prepass");
		lrzflags |= VR_LRZ_PREPASS; // QVR (qlrz2)
		GL_UseProgram (glprogs.alias_depth[poseverttype]);
		VR_AliasShadowClip (); // (its own program's plane, the same as the shading's)
		glColorMask (GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
		for (hdr = VR_AliasSurfaceFirst (ibuf.ent, mainhdr); hdr; hdr = VR_AliasSurfaceNext (ibuf.ent, mainhdr, hdr)) // QVR: a glove's shell first
		{
			skinnum = ibuf.ent->skinnum;
			if ((skinnum >= hdr->numskins) || (skinnum < 0)) skinnum = 0;
			if (!hdr->gltextures[skinnum][anim] || (hdr->gltextures[skinnum][anim]->flags & TEXPREF_ALPHAPIXELS))
				continue;
			R_AliasDrawSurf (hdr, drawcount);
		}
		glColorMask (GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
		GL_UseProgram (shadeprog);
		GL_SetState (opaque_state | GLS_NO_ZWRITE);
		VR_GPUZoneEnd ();
	}
	if (translucent && !aliasdepth && !showtris && VR_AliasSolidGhost (ibuf.ent))
	{ // QVR: a Ghost Hands hand as one solid translucent object: its nearest surface's depth first (colour off, back faces
	  // culled), then the blend below passes the depth test on that surface only, so the fingers behind the palm and the
	  // far side stay hidden
		VR_GPUZoneBegin ("ghost depth prepass");
		GL_UseProgram (glprogs.alias_depth[poseverttype]);
		VR_AliasShadowClip ();
		GL_SetState (opaque_state);
		glColorMask (GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
		for (hdr = VR_AliasSurfaceFirst (ibuf.ent, mainhdr); hdr; hdr = VR_AliasSurfaceNext (ibuf.ent, mainhdr, hdr))
		{
			skinnum = ibuf.ent->skinnum;
			if ((skinnum >= hdr->numskins) || (skinnum < 0)) skinnum = 0;
			if (!hdr->gltextures[skinnum][anim])
				continue;
			R_AliasDrawSurf (hdr, drawcount);
		}
		glColorMask (GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
		GL_UseProgram (GL_AliasProgram (oit, mode, alphatest, poseverttype));
		GL_SetState ((state | GLS_BLEND_ALPHA_OIT | GLS_NO_ZWRITE) & ~GLS_CULL_BACK);
		VR_GPUZoneEnd ();
	}
	if (!notex && !(dbglrz & 8) && !texmeasure)
		VR_RetroBind (QVR_RETRO_LUT_UNIT_ALIAS); // QVR: the palette's table for retro textures (vr/vr_retro.cpp)
	a2c = alphatest && !translucent && !aliasxray && VR_AlphaToCoverage (); // QVR: holey skins' edges by alpha to coverage (vr_alpha_coverage, MSAA)
	if (a2c)
	{
		glEnable (GL_SAMPLE_ALPHA_TO_COVERAGE);
		glEnable (GL_SAMPLE_ALPHA_TO_ONE);
	}
	// QVR END

	for (hdr = VR_AliasSurfaceFirst (ibuf.ent, mainhdr); hdr; hdr = VR_AliasSurfaceNext (ibuf.ent, mainhdr, hdr)) // QVR: a glove's shell first
	{
		skinnum = ibuf.ent->skinnum;
		if ((skinnum >= hdr->numskins) || (skinnum < 0)) skinnum = 0;
		textures[0] = hdr->gltextures[skinnum][anim];
		if (!textures[0]) continue;

		if (!translucent && (textures[0]->flags & TEXPREF_ALPHAPIXELS))
		{
			continue;
		}
		// QVR BEGIN: no textures for a depth-only caster (no fragment shader to read them)
		if (notex) // QVR: (no fragment shader to read them)
		{
			R_AliasDrawSurf (hdr, drawcount);
			rs_aliaspasses += hdr->numtris * drawcount;
			continue;
		}
		// QVR END
		textures[1] = hdr->fbtextures[skinnum][anim];
		if (hdr == mainhdr && ibuf.ent->colormap != vid.colormap && !gl_nocolors.value)
			if (CL_IsPlayerEnt (ibuf.ent)) textures[0] = playertextures[ibuf.ent - cl_entities - 1];
		if (!gl_fullbrights.value) textures[1] = blacktexture;
		if (r_lightmap_cheatsafe) { textures[0] = greytexture; textures[1] = blacktexture; }
		if (!textures[1]) textures[1] = blacktexture;
		if (showtris) { textures[0] = blacktexture; textures[1] = whitetexture; }
		if (aliasxray) { textures[0] = blacktexture; textures[1] = blacktexture; } // QVR: its glow only (the rest black: adds nothing)
		textures[2] = TexMgr_NormalMap (showtris || aliasxray || r_lightmap_cheatsafe ? NULL : hdr->gltextures[skinnum][anim]); // QVR

		// QVR BEGIN: a glove's painted leather (GloveTex, GloveHeightTex)
		textures[3] = showtris || aliasxray || r_lightmap_cheatsafe ? blacktexture : VR_AliasSkinMask (ibuf.ent);
		VR_AliasGlovePaint (ibuf.ent, glovepaint); // QVR: a glove's painted leather (GloveTex, GloveHeightTex)
		if (!texmeasure) // QVR (questopt5-13)
		{
		GL_BindTextures (0, 3, textures); // QVR: normal map
		GL_BindTextures (6, 1, &textures[3]); // QVR: skin mask, separate from retro LUT on unit 3
		GL_BindTextures (7, 3, glovepaint); // (GloveTex, GloveHeightTex, NailTex)
		}
		if (vr_sightprobe) // QVR (sightmixed): the test's probe of the sights' images each view binds
			VR_SightProbeBound (textures[0], textures[1]);
		R_AliasDrawSurf (hdr, drawcount); // QVR: drawcount
		rs_aliaspasses += hdr->numtris * drawcount;
		if (dbglrz & 64) // QVR (questspikes5, vr_debug_armour 64): drawn again, every pixel failing the depth test: its geometry's cost again, unshaded
		{
			glDepthFunc (gl_clipcontrol_able ? GL_GREATER : GL_LESS);
			R_AliasDrawSurf (hdr, drawcount);
			glDepthFunc (gl_clipcontrol_able ? GL_GEQUAL : GL_LEQUAL);
		}
		// QVR END
	}

	// QVR BEGIN: the scene's own state back (what GLS_BLEND_ALPHA and the depth test expect)
	if (aliasxray) // QVR: the scene's own state back (what GLS_BLEND_ALPHA and the depth test expect)
	{
		glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glColorMask (GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
		glDepthFunc (gl_clipcontrol_able ? GL_GEQUAL : GL_LEQUAL);
	}

	if (a2c) // QVR
	{
		glDisable (GL_SAMPLE_ALPHA_TO_COVERAGE);
		glDisable (GL_SAMPLE_ALPHA_TO_ONE);
	}

	if (!translucent && !aliasxray) // QVR: (an outline through walls: the opaque skins' only)
	// QVR END
	{
		GL_SetState (transparent_state);

		for (hdr = VR_AliasSurfaceFirst (ibuf.ent, mainhdr); hdr; hdr = VR_AliasSurfaceNext (ibuf.ent, mainhdr, hdr)) // QVR: a glove's shell first
		{
			skinnum = ibuf.ent->skinnum;
			if ((skinnum >= hdr->numskins) || (skinnum < 0)) skinnum = 0;
			textures[0] = hdr->gltextures[skinnum][anim];
			if (!textures[0]) continue;

			if (!(textures[0]->flags & TEXPREF_ALPHAPIXELS))
			// QVR BEGIN: temporal AA's motion writes (not blended into the motion target)
			{
				continue;
			}
			VR_TemporalMotionWrites (0); // QVR: (not blended into the motion target)
			lrzflags |= (transparent_state & GLS_NO_ZWRITE) ? 0 : VR_LRZ_BLENDZ; // QVR (qlrz2): blended, writing depth
			if (notex) // QVR: (no fragment shader to read them)
			{
				R_AliasDrawSurf (hdr, drawcount);
				rs_aliaspasses += hdr->numtris * drawcount;
			// QVR END
				continue;
			}

			textures[1] = hdr->fbtextures[skinnum][anim];
			if (hdr == mainhdr && ibuf.ent->colormap != vid.colormap && !gl_nocolors.value)
				if (CL_IsPlayerEnt (ibuf.ent)) textures[0] = playertextures[ibuf.ent - cl_entities - 1];
			if (!gl_fullbrights.value) textures[1] = blacktexture;
			if (r_lightmap_cheatsafe) { textures[0] = greytexture; textures[1] = blacktexture; }
			if (!textures[1]) textures[1] = blacktexture;
			if (showtris) { textures[0] = blacktexture; textures[1] = whitetexture; }
			// QVR BEGIN: a glove's painted leather (GloveTex, GloveHeightTex)
			textures[2] = TexMgr_NormalMap (showtris || r_lightmap_cheatsafe ? NULL : hdr->gltextures[skinnum][anim]); // QVR

			textures[3] = showtris || r_lightmap_cheatsafe ? blacktexture : VR_AliasSkinMask (ibuf.ent);
			VR_AliasGlovePaint (ibuf.ent, glovepaint); // QVR: a glove's painted leather (GloveTex, GloveHeightTex)
			if (!texmeasure) // QVR (questopt5-13)
			{
			GL_BindTextures (0, 3, textures); // QVR: normal map
			GL_BindTextures (6, 1, &textures[3]); // QVR: skin mask, separate from retro LUT on unit 3
			GL_BindTextures (7, 3, glovepaint); // (GloveTex, GloveHeightTex, NailTex)
			}
			R_AliasDrawSurf (hdr, drawcount); // QVR: drawcount
			rs_aliaspasses += hdr->numtris * drawcount;
			// QVR END
		}

	}

	// QVR BEGIN: questopt5-8: the clip kept on; the batch's state reset
	if (aliasnear & 1) // QVR
		glDisable (GL_DEPTH_CLAMP);

	if (!aliasclipkeep || ((int) r_perf_off.value & 64)) // QVR (questopt5-8)
		R_AliasClipOff ();
	if (vr_profile_render == 2) // QVR (the draws' step's end)
		VR_ProfileEnd ();
	if (vr_glpass_trace) // QVR
	{
		int tris = 0;
		for (hdr = mainhdr; hdr; hdr = Mod_NextSurface (hdr))
			tris += hdr->numindexes / 3;
		VR_GLAliasBatch (model->name, ibuf.count, draws0, aliasdepth, ibuf.ent >= cl_entities && ibuf.ent < cl_entities + cl_max_edicts ? (int)(ibuf.ent - cl_entities) : -1, ibuf.ent->skinnum,
			depthonly ? 0 : formid, aliasneeds, tris, lrzflags, aliasbatchbreak);
	}
	// QVR END
	ibuf.count = 0;
	GL_EndGroup ();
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

Whether posed e joins the batch of posed ibuf.ent (vr_alias_batch_posed: the world's, as an armed grunt on the authored
rig, its armour, a ragdoll): the same model and skin (checked by the caller), both posed with as many bones, the same
surfaces and skin mask; its bones go after the others' in the batch's bone buffer (R_FlushAliasInstances). Your own
models (the hands, the body, its armour plates) keep a batch each, as before.
=================
*/
static qboolean R_AliasPosedJoin (const entity_t *e)
{
	aliashdr_t *hdr;
	int n;
	if (!VR_AliasBatchPosed () || aliasxray || VR_IsViewEntity (ibuf.ent) || VR_IsViewEntity (e))
		return false;
	n = aliasdepth ? VR_AliasShadowBonePoses (e, NULL) : VR_AliasBonePoses (e, NULL);
	if (!n || n != (aliasdepth ? VR_AliasShadowBonePoses (ibuf.ent, NULL) : VR_AliasBonePoses (ibuf.ent, NULL)))
		return false;
	hdr = (aliashdr_t *) Mod_Extradata (e->model);
	if (VR_AliasSurfaceFirst (e, hdr) != VR_AliasSurfaceFirst (ibuf.ent, hdr))
		return false;
	return VR_AliasSkinMask (e) == VR_AliasSkinMask (ibuf.ent);
}
// QVR END

static int R_Alias_CanAddToBatch (const entity_t *e) // QVR: 0 it can, else why not (ALIASBREAK_*; was a qboolean)
{
	// empty batch
	if (!ibuf.count)
		return ALIASBREAK_NONE; // QVR (drawcalls: why, ALIASBREAK_*)

	// full batch
	if (ibuf.count == countof (ibuf.inst))
		return ALIASBREAK_FULL; // QVR (drawcalls)

	// different models/skins
	// QVR BEGIN (drawcalls: model and skin apart; was one test)
	if (ibuf.ent->model != e->model)
		return ALIASBREAK_MODEL;
	if (ibuf.ent->skinnum != e->skinnum)
		return ALIASBREAK_SKIN;
	// QVR END

	// players have custom colors
	if (!gl_nocolors.value && CL_IsPlayerEnt (ibuf.ent))
		return ALIASBREAK_COLORS; // QVR (drawcalls)

	// QVR BEGIN: bone matrices are per entity (a posed batch: R_AliasPosedJoin)
	if (VR_AliasMirrored (ibuf.ent) != VR_AliasMirrored (e)) // QVR
		return ALIASBREAK_MIRROR;
	if ((VR_AliasBonePoses (ibuf.ent, NULL) || VR_AliasBonePoses (e, NULL)) && !R_AliasPosedJoin (e)) // QVR: bone matrices are per entity (a posed batch: R_AliasPosedJoin)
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
	int		smooth[4];
	float	weights[4];
	memset (inst->vr.smooth, 0, sizeof (inst->vr.smooth));
	memset (inst->vr.smoothw, 0, sizeof (inst->vr.smoothw));
	if (!VR_AnimSmooth (e, hdr, lerpdata->pose1, lerpdata->pose2, lerpdata->blend, inst->padding, batchindex, channel, smooth, weights))
		return;
	inst->vr.smooth[0] = smooth[0] * totalverts;
	inst->vr.smooth[1] = smooth[1] * totalverts;
	inst->vr.smooth[2] = smooth[2];
	inst->vr.smooth[3] = smooth[3]; // (1 on; 2 + the first row of its hit reaction's kicked bones: vr/vr_hitreact.cpp)
	memcpy (inst->vr.smoothw, weights, sizeof (weights));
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
for the same entity (its model and frame unchanged) instead of working them out again; 2 works them out and compares
(vr_alias_eye_cache_stats prints how many were taken, checked and differed). Never cl.viewent (as the casters' cache),
nor while the drawn moves are logged (their order kept).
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
	if (s && aliasdepthshare == 1)
	{
		*lerpdata = s->lerpdata;
		memcpy (model_matrix, s->model_matrix, sizeof (s->model_matrix));
		memcpy (bounds_matrix, s->bounds_matrix, sizeof (s->bounds_matrix));
		aliasdepthsharestats[ADS_TAKEN]++;
		return;
	}
	R_AliasTransform (e, paliashdr, lerpdata, model_matrix, bounds_matrix);
	if (s)
	{
		aliasdepthsharestats[ADS_CHECKED]++;
		if ((memcmp (lerpdata, &s->lerpdata, sizeof (*lerpdata)) || memcmp (model_matrix, s->model_matrix, sizeof (s->model_matrix)) ||
			memcmp (bounds_matrix, s->bounds_matrix, sizeof (s->bounds_matrix))) && aliasdepthsharestats[ADS_BAD]++ < 8)
			Con_Printf ("vr_shadow_setup_share check: %s's set-up differs from the shadow pass's\n", e->model->name);
	}
}

#include "vr/iw/r_alias_posedbox.c" // QVR: questopt5-10: the IK-posed models' boxes and cull (R_AliasPosedBox), the cull's counts (R_AliasCullStats) (moved out as it was)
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
	qboolean	eyefound, eyekeep, eyeuse, eyecheck;
	int			smoothbefore;
	qboolean	posed; // QVR: IK-posed (VR_AliasBonePoses)
	unsigned char	facemask; // QVR: layered: the faces it is drawn into

	//
	// setup pose/lerp data -- do it first so we don't miss updates due to culling // QVR: the cull and the transform below and in R_AliasTransform (the diff's alignment)
	//
	// QVR BEGIN: the VR set-up: the depth and eye caches, the posed boxes, the shared transform, Tracy
	paliashdr = (aliashdr_t *)Mod_Extradata (e->model);

	eye = mode == ALIAS_STANDARD && !aliasfaces ? R_AliasEyeSlot (e, &eyefound) : NULL;
	eyekeep = eye && !eyefound && aliaseyemode == 1;
	eyeuse = eye && eyefound && aliaseyemode == 2;
	eyecheck = eye && eyefound && aliaseyemode == 3;
	if (eyeuse)
	{
		cached = NULL;
		cachehit = false;
		lerpdata = eye->lerpdata;
		memcpy (model_matrix, eye->model_matrix, sizeof (model_matrix));
		memcpy (bounds_matrix, eye->bounds_matrix, sizeof (bounds_matrix));
		aliaseyestats[eye->lit ? AEYE_HIT : AEYE_TRANSFORM_ONLY]++;
		goto transformed;
	}

	cached = mode == ALIAS_DEPTH ? R_AliasDepthSlot (e, &cachehit) : NULL;
	if (cached && cachehit)
	{
		lerpdata = cached->lerpdata;
		memcpy (model_matrix, cached->model_matrix, sizeof (model_matrix));
		memcpy (bounds_matrix, cached->bounds_matrix, sizeof (bounds_matrix));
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
	else if (eyecheck)
	{
		aliaseyestats[AEYE_CHECKED]++;
		R_AliasEyeCompare (&lerpdata, &eye->lerpdata, sizeof (lerpdata), AEYE_BAD_LERP);
		R_AliasEyeCompare (model_matrix, eye->model_matrix, sizeof (model_matrix), AEYE_BAD_MATRIX);
		R_AliasEyeCompare (bounds_matrix, eye->bounds_matrix, sizeof (bounds_matrix), AEYE_BAD_MATRIX);
	}
transformed:
	portal_split = mode != ALIAS_DEPTH && VR_PortalAlias (e, bounds_matrix, model_matrix, mapped_matrix, source_clip, destination_clip);
	if (mode == ALIAS_DEPTH)
		aliasdepthmisses++;
cull:
	if (vr_profile_render) // QVR: (vr_profile_detail 3: the cull; ends at the lighting below)
		VR_ProfileBegin ("alias cull");
	R_ALIAS_SUB ("cull poses", posed = VR_AliasBonePoses (e, NULL) != 0); // QVR
	facemask = aliasfaces ? *aliasfaces : 0;
	if (cached && !cachehit)
		cached->boxbones = NULL; // (a new entry: no box yet)
	if (mode == ALIAS_STANDARD || mode == ALIAS_DEPTH) // QVR: the posed by their bones' box (R_AliasPosedBox)
	{
		int tested = aliasfaces ? R_AliasFaceCount (facemask) : 1, culled = 0, cullmode = 0;
		qboolean wrong = false;
		vec3_t pmins, pmaxs;
		if (portal_split)
			;
		else if (!posed)
			R_ALIAS_SUB ("cull test", culled = !aliasfaces && !VR_FlatModelFovUncull (e) && R_CullModelForEntity (e)); // (layered: the caller culled it by face)
		else if ((cullmode = VR_AliasCullPosedOn (e, mode == ALIAS_DEPTH)) && R_AliasPosedBoxTimed (e, paliashdr, model_matrix, pmins, pmaxs, cached, cachehit, eye, eyekeep ? 1 : eyeuse ? 2 : 0))
		{
			unsigned char before = facemask;
			if (aliasfaces)
			{
				facemask = R_AliasFacesOf (facemask, pmins, pmaxs);
				culled = tested - R_AliasFaceCount (facemask);
			}
			else
				culled = !VR_FlatModelFovUncull (e) && R_CullBox (pmins, pmaxs);
			if (cullmode == 2 && culled)
				wrong = R_AliasPosedWrong (e, paliashdr, model_matrix, (unsigned char) (before & ~facemask));
		}
		R_ALIAS_SUB ("cull count", R_AliasCullCount (e, paliashdr, mode == ALIAS_DEPTH, tested, culled, posed, wrong));
		if (culled == tested)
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
		aliaseyestats[AEYE_FINISH_KEPT]++;
	}
	else if (eyeuse && eye->lit) // QVR: the light at its origin as the first eye found it, the rest this eye's
	{
		VectorCopy (eye->light, lightcolor);
		R_ALIAS_STEP ("alias light finish", R_AliasLightFinishBody (e)); // QVR: (vr_tracy_render_detail)
		aliaseyestats[AEYE_FINISH_REDO]++;
	}
	else
	{
		R_ALIAS_STEP ("alias light point", R_AliasLightPoint (e));
		if (eyekeep)
			VectorCopy (lightcolor, eye->light);
		else if (eyecheck && eye->lit)
			R_AliasEyeCompare (lightcolor, eye->light, sizeof (vec3_t), AEYE_BAD_LIGHT);
		R_ALIAS_STEP ("alias light finish", R_AliasLightFinishBody (e));
		if (eyekeep) // (eyerepeat: kept for the second eye where it is the same there)
		{
			eye->finok = R_AliasFinishShared (e);
			VectorCopy (lightcolor, eye->finished);
		}
		else if (eyecheck && eye->lit && eye->finok && R_AliasFinishShared (e))
			R_AliasEyeCompare (lightcolor, eye->finished, sizeof (vec3_t), AEYE_BAD_FINISH);
	}
	// QVR END

	//
	// draw it
	//

	if (r_fullbright_cheatsafe || mode == ALIAS_SHOWTRIS)
		lightcolor[0] = lightcolor[1] = lightcolor[2] = 0.5f;

	if (mode == ALIAS_SHOWTRIS || mode == ALIAS_XRAY) // QVR: (an outline is added on, whole)
		entalpha = 1.f;

	nearflags = mode == ALIAS_STANDARD ? VR_AliasNearEye (e, model_matrix, paliashdr) : 0; // QVR
	// QVR BEGIN (drawcalls): why (vr_gl_passes); near the eyes: its own batch
	aliasbatchbreak = R_Alias_CanAddToBatch (e);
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
		aliasnear = nearflags; // QVR
		aliasneeds = 0; // QVR: (each instance's added at its end)
	}
	// QVR END

	// QVR BEGIN: layered shadow casters: its faces (a posed one's: those its box reaches)
	aliasinstfaces[ibuf.count] = facemask; // QVR: layered shadow casters: its faces (a posed one's: those its box reaches)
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
		if (!posed)
			cached->boxbones = NULL; // (a posed one's: kept at the cull)
		cached->gen = aliasdepthgen;
	}
	if (aliaseyemode == 2 && mode == ALIAS_STANDARD) // QVR (eyerepeat): the second eye's instance data made again: why (vr_alias_eye_cache_stats)
		aliaseyestats[eye && eye->lit ? AEYE_INST_VIEW : AEYE_INST_LATE]++;
	if (mode != ALIAS_STANDARD || !R_AliasFrameInstance (e, model_matrix, paliashdr, &instance->vr)) // QVR: kept from the frame before (vr_alias_frame_cache)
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
	if (eyekeep || (eyecheck && eye->lit && eye->vrok)) // QVR: kept for the second eye, or compared with what was
	{
		int rows = VR_AnimSmoothRows (0) - smoothbefore;
		if (eyekeep)
		{
			eye->smoothfirst = VR_AnimSmoothKeep (0, smoothbefore, rows);
			eye->smoothrows = rows;
			eye->smoothat = smoothbefore;
			eye->totalverts = totalverts;
			eye->zeroblend = instance->padding;
			eye->vr = instance->vr;
			eye->lit = eye->smoothfirst >= 0;
			eye->vrok = VR_AliasEyeShareable (e); // (eyerepeat: was every model but the view entities)
		}
		else
		{
			vraliasinstance_t fresh = instance->vr, kept = eye->vr;
			fresh.smooth[2] = fresh.smooth[2] > 0 ? fresh.smooth[2] - smoothbefore : fresh.smooth[2] < 0 ? fresh.smooth[2] + smoothbefore : 0;
			fresh.smooth[3] = fresh.smooth[3] >= 2 ? fresh.smooth[3] - smoothbefore : fresh.smooth[3];
			kept.smooth[2] = kept.smooth[2] > 0 ? kept.smooth[2] - eye->smoothat : kept.smooth[2] < 0 ? kept.smooth[2] + eye->smoothat : 0;
			kept.smooth[3] = kept.smooth[3] >= 2 ? kept.smooth[3] - eye->smoothat : kept.smooth[3];
			if (memcmp (&fresh, &kept, sizeof (fresh)))
			{
				const float *f = (const float *) &fresh, *k = (const float *) &kept;
				int n;
				for (n = 0; n < (int) (sizeof (fresh) / sizeof (float)) && !memcmp (f + n, k + n, sizeof (float)); n++)
					;
				if (aliaseyestats[AEYE_BAD_VR]++ < 8) // (the instance data's floats: vr_api_render.h vraliasinstance_t)
					Con_Printf ("vr_alias_eye_cache check: %s's instance data differs from float %d (%g, first eye %g)\n",
						e->model->name, n, f[n], k[n]);
			}
			if (totalverts != eye->totalverts || instance->padding != eye->zeroblend)
				aliaseyestats[AEYE_BAD_COUNTS]++;
			if (rows != eye->smoothrows || !VR_AnimSmoothRowsEqual (0, smoothbefore, eye->smoothfirst, rows))
				aliaseyestats[AEYE_BAD_SMOOTH]++;
		}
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
	aliasclipkeep = true; // QVR (questopt5-8)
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
	aliasclipkeep = false; // QVR
	R_AliasClipOff (); // QVR
	VR_TemporalMotionWrites (0); // QVR: on through the models' batches (switching the draw buffers a batch cost GPU time)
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
	for (i = 0; i < count; i++)
		R_DrawAliasModel_Real (ents[i], ALIAS_SHOWTRIS);
	R_FlushAliasInstances (true);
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
	R_FlushAliasInstances (false); // (a batch left from before is drawn as it was)
	aliasxray = true;
	for (i = 0; i < count; i++)
		R_DrawAliasModel_Real (ents[i], ALIAS_XRAY);
	R_FlushAliasInstances (false);
	aliasxray = false;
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
