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
qboolean		r_alias_opaque_pass; // QVR: R_DrawEntitiesOnList's opaque pass is drawing (vr_debug_alias_first; questperf2) // seat-shared: a debug probe's pass flag
static int		aliasneeds; // QVR: the per-model features the batch's instances turn on (VR_AliasPlainNeeds: glprogs.alias_plain)
// QVR: a shadow map's casters drawn once into all the light's faces they reach (R_DrawAliasModelsDepthLayered): the
// faces of the entity being added (bit f: face f, its viewport f), NULL one face at a time (R_DrawAliasModelsDepth)
static const unsigned char	*aliasfaces;

#ifndef GL_DEPTH_CLAMP
#define GL_DEPTH_CLAMP 0x864F
#endif

//johnfitz -- struct for passing lerp information to drawing functions
typedef struct {
	short pose1;
	short pose2;
	float blend;
	vec3_t origin;
	vec3_t angles;
} lerpdata_t;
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
		float	flatfov[3]; // QVR: the shader's FlatFovScale, FlatFovNear, FlatFovFar (VR_FlatModelFovNumbers)
		int		basevertex; // QVR (questopt5-12): the shader's BatchBaseVertex (the draws' base vertex: gl_mesh.c's pools)
		unsigned	posebase, fracbase; // QVR (questopt5-12): BatchPoseBase, BatchFracBase (the whole pool bound)
		int		_basepad;
	} global;
	aliasinstance_t inst[MAX_ALIAS_INSTANCES];
} ibuf;

// QVR: a render step: a Tracy zone (vr_tracy_render_detail) and, under vr_profile_detail 3, a profile scope (questopt5-7)
#define R_ALIAS_STEP(name, call) do { if (vr_profile_render) { VR_ProfileBegin (name); VR_TRACY_DETAIL (vr_tracy_render_zones, name, call); VR_ProfileEnd (); } else VR_TRACY_DETAIL (vr_tracy_render_zones, name, call); } while (0)
// QVR (questopt5-8, vr_profile_detail 4): R_FlushAliasInstances' next step timed apart (set-up, uploads and binds, draws)
#define R_FLUSH_STEP(name) do { if (vr_profile_render == 2) { VR_ProfileEnd (); VR_ProfileBegin (name); } } while (0)
// QVR (questopt5-9, vr_profile_detail 4): a part of a step (the cull's, the light point's) timed apart
#define R_ALIAS_SUB(name, call) do { if (vr_profile_render == 2) { VR_ProfileBegin (name); call; VR_ProfileEnd (); } else { call; } } while (0)
#include "vr/iw/r_alias_caches.c" // QVR: the alias models' depth, eye and frame caches, frame lerp finish and pose history (moved out as it was)
/*
=================
R_SetupAliasFrame -- johnfitz -- rewritten to support lerping
=================
*/
void R_SetupAliasFrame (entity_t *e, aliashdr_t *paliashdr, lerpdata_t *lerpdata)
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
}

/*
=================
R_SetupEntityTransform -- johnfitz -- set up transform part of lerpdata
=================
*/
void R_SetupEntityTransform (entity_t *e, lerpdata_t *lerpdata)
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
		if (VR_DebugDrawnOn ()) // QVR: the drawn moves' log: what started this lerp
			VR_DebugDrawnRestart (e, !VectorCompare (e->origin, e->currentorigin));
		vec3_t startorigin, startangles; // QVR: from where it is drawn (R_MoveLerpStart)
		R_MoveLerpStart (e, startorigin, startangles);
		e->movelerpstart = cl.time;
		if (e->lerpflags & LERP_MOVEFRAME) // QVR: moved every server frame (in the air): over the time to the next message
			e->movelerpfinish = cl.time + CLAMP (0.001, cl.mtime[0] - cl.mtime[1], 0.1);
		else
			e->movelerpfinish = (e->lerpflags & LERP_FINISH) ? e->lerpfinish : 0.f; // QVR: this move's (R_MoveLerpBlend)
		VectorCopy (startorigin, e->previousorigin);
		VectorCopy (e->origin,  e->currentorigin);
		VectorCopy (startangles, e->previousangles);
		VectorCopy (e->angles,  e->currentangles);
	}

	//set up values
	if (r_lerpmove.value && e != &cl.viewent && e->lerpflags & LERP_MOVESTEP)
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
	if (chase_active.value && e == &cl_entities[cl.viewentity])
		lerpdata->angles[PITCH] *= 0.3f;

	if (VR_DebugDrawnOn ()) // QVR: a stepping monster's drawn place jumping between frames, logged
		VR_DebugDrawnMove (e, lerpdata->origin);
	if (VR_DebugLiftOn ()) // QVR: riders sinking into a moving lift, measured (vr_debug_lift)
		VR_DebugLiftDrawn (e, lerpdata->origin);
}

/*
=================
R_SetupAliasLighting -- johnfitz -- broken out from R_DrawAliasModel and rewritten
=================
*/
// QVR: R_SetupAliasLighting in two: the light at its origin (the same for both eyes: R_AliasEyeSlot), then the rest
static void R_AliasLightPoint (entity_t *e)
{
	// if the initial trace is completely black, try again from above
	// this helps with models whose origin is slightly below ground level
	// (e.g. some of the candles in the DOTM start map)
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

	//add dlights
	vec3_t		flatdyn = {0.f, 0.f, 0.f}; // QVR (C5f)

	for (i=0; i<r_framedata.numlights && aliaslightflat; i++) // QVR (C5f): your body's form under vr_gl_alias_body 2: each light as its per-pixel form gives a point at its origin facing it (VR_DlightFlatLit), after the light's curve and scale
		if (r_lightbuffer.lights[i].shadow[3] == 0.f)
			VectorMA (flatdyn, VR_DlightFlatLit (&r_lightbuffer.lights[i], e->origin, gl_overbright_models.value != 0.f), r_lightbuffer.lights[i].color, flatdyn);

	for (i=0; i<r_framedata.numlights && !VR_ModelDlightsPerPixel (); i++) // QVR: or the shader does, per pixel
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
}

/*
=================
R_FlushAliasInstances
=================
*/
// QVR (questopt5-12): the alias mesh pools' draws (gl_mesh.c, r_alias_pool): the batch's base vertex (0: drawn by the
// attributes at its offsets, as before), and the attributes last set at a pool's start (its buffer, IQM's or the others'
// format, gl_attribserial after), kept while nothing else sets any. r_perf_off 1048576: every batch by its offsets (A/B).
static GLint aliasbasevertex; // seat-shared: the batch being drawn
// QVR (questopt5-13, r_perf_off 4194304: a measure, the pictures wrong): the view (r_framecount) whose first batch bound
// its textures; the later batches of that view bind none (what the binds cost the batches, the most texture arrays
// could take off)
static int aliastexmeasureview = -1; // seat-shared
static struct
{
	GLuint		buffer;
	int			iqm;
	unsigned	serial;
} aliaspoolattribs; // seat-shared: the GL context's attributes

static void R_AliasDrawSurf (const aliashdr_t *hdr, int count)
{
	if (aliasbasevertex)
		GL_DrawElementsInstancedBaseVertexFunc (GL_TRIANGLES, hdr->numindexes, GL_UNSIGNED_SHORT, (void*)hdr->eboofs, count, aliasbasevertex);
	else
		GL_DrawElementsInstancedFunc (GL_TRIANGLES, hdr->numindexes, GL_UNSIGNED_SHORT, (void*)hdr->eboofs, count);
}

// the batch's base vertex (aliasbasevertex; its first vertex's offset: 0 when drawn by its own offsets)
static intptr_t R_AliasMeshBase (const qmodel_t *model, const aliashdr_t *mainhdr, int poseverttype)
{
	const qboolean iqm = poseverttype == PV_IQM;
	const intptr_t first = iqm ? mainhdr->vbovertofs : mainhdr->vbostofs;
	const intptr_t stride = iqm ? (intptr_t) sizeof (iqmvert_t) : (intptr_t) sizeof (meshst_t);
	const intptr_t base = model->meshpool && GL_DrawElementsInstancedBaseVertexFunc && !((int) r_perf_off.value & 1048576) &&
		first % stride == 0 ? first : 0;

	aliasbasevertex = (GLint) (base / stride);
	return base;
}

// the model's vertex attributes: at the pool's start (drawn by base vertex: base its first vertex's offset), set only
// when they are not already, or at its own offsets (base 0)
static void R_AliasMeshAttribs (const qmodel_t *model, const aliashdr_t *mainhdr, int poseverttype, intptr_t base)
{
	const qboolean iqm = poseverttype == PV_IQM;
	const intptr_t first = iqm ? mainhdr->vbovertofs : mainhdr->vbostofs;

	if (base &&aliaspoolattribs.buffer == model->meshvbo && aliaspoolattribs.iqm == iqm && aliaspoolattribs.serial == gl_attribserial)
		return;
	GL_BindBuffer (GL_ARRAY_BUFFER, model->meshvbo);
	if (iqm)
	{
		GL_VertexAttribPointerFunc (0, 3, GL_FLOAT, GL_FALSE, sizeof (iqmvert_t), (void*)(first - base + offsetof (iqmvert_t, xyz)));
		GL_VertexAttribPointerFunc (1, 4, GL_BYTE, GL_TRUE, sizeof (iqmvert_t), (void*)(first - base + offsetof (iqmvert_t, norm)));
		GL_VertexAttribPointerFunc (2, 2, GL_FLOAT, GL_FALSE, sizeof (iqmvert_t), (void*)(first - base + offsetof (iqmvert_t, st)));
		GL_VertexAttribPointerFunc (3, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof (iqmvert_t), (void*)(first - base + offsetof (iqmvert_t, weight)));
		GL_VertexAttribIPointerFunc (4, 4, GL_UNSIGNED_BYTE, sizeof (iqmvert_t), (void*)(first - base + offsetof (iqmvert_t, idx)));
	}
	else // PV_QUAKE1 || PV_MD3
		GL_VertexAttribPointerFunc (0, 2, GL_FLOAT, GL_FALSE, sizeof (meshst_t), (void*)(first - base));
	aliaspoolattribs.buffer = base ? model->meshvbo : 0;
	aliaspoolattribs.iqm = iqm;
	aliaspoolattribs.serial = gl_attribserial;
}

static void R_FlushAliasInstancesNow (qboolean showtris);
void R_FlushAliasInstances (qboolean showtris)
{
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
	qmodel_t* model;
	aliashdr_t* mainhdr, *hdr;
	qboolean	alphatest, translucent, oit;
	qboolean	a2c; // QVR
	qboolean	layered; // QVR: into all their faces at once (aliasfaces)
	qboolean	depthonly, notex; // QVR: a caster without a fragment shader; and so no textures bound for it
	int			drawcount; // QVR: instances drawn (layered: an instance once per face)
	int			i, f; // QVR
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

	if (!ibuf.count)
		return;
	draws0 = vr_profcounts.drawcalls; // QVR: vr_gl_passes' alias batches
	lrzflags = 0; // QVR

	model = ibuf.ent->model;
	mainhdr = (aliashdr_t*)Mod_Extradata (model);

	// QVR: layered shadow casters: a draw per instance and face it reaches (the faces in aliasinstfaces)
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
	anim = (int)(cl.time * 10) & 3;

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

	GL_BeginGroup (model->name);
	if (vr_profile_render == 2) // QVR (questopt5-8, vr_profile_detail 4): the batch's steps (R_FLUSH_STEP)
		VR_ProfileBegin ("flush setup");
	poseverttype = mainhdr->poseverttype;

	alphatest = model->flags & MF_HOLEY ? 1 : 0;
	translucent = !aliasxray && !ENTALPHA_OPAQUE (ibuf.ent->alpha); // QVR: (an outline through walls is its own blend)
	oit = translucent && R_GetEffectiveAlphaMode () == ALPHAMODE_OIT;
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
	{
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
	}
	else
		R_AliasClipOff (); // QVR

	if (poseverttype == PV_IQM)
		state = GLS_CULL_BACK | GLS_ATTRIBS (5);
	else
		state = GLS_CULL_BACK | GLS_ATTRIBS (1);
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
	ibuf_size = sizeof (ibuf.global) + sizeof (ibuf.inst[0]) * ibuf.count;
	GL_Upload (GL_SHADER_STORAGE_BUFFER, &ibuf.global, ibuf_size, &buf, &ofs);
	vr_profcounts.aliasdrawn += drawcount; // QVR: profile (a model drawn into a view: layered, once per face)

	if (numvrbones) // QVR
		GL_Upload (GL_SHADER_STORAGE_BUFFER, vrbones, sizeof (bonepose_t) * numvrbones, &vrbonebuf, &vrboneofs);

	for (hdr = mainhdr, totalverts = 0; hdr; hdr = Mod_NextSurface (hdr))
		totalverts += hdr->numverts_vbo;

	buffers[0] = buf;
	offsets[0] = (GLintptr)ofs;
	sizes[0] = ibuf_size;
	switch (poseverttype)
	{
	case PV_IQM:
		if (numvrbones) // QVR: the entity's own bone matrices instead of the model's poses
		{
			buffers[1] = vrbonebuf; offsets[1] = (GLintptr)vrboneofs; sizes[1] = sizeof (bonepose_t) * numvrbones; // QVR
			break; // QVR
		} // QVR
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
	if (poolbind) // QVR (questopt5-12): the whole pool, each binding by itself (GL_BindBufferRange keeps one that holds it)
	{
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 1, buffers[0], offsets[0], sizes[0]);
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 2, model->meshvbo, 0, poolbind);
		if (poseverttype == PV_QUAKE1)
			GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 11, model->meshvbo, 0, poolbind);
	}
	else
	{
	GL_BindBuffersRange (GL_SHADER_STORAGE_BUFFER, 1, 2, buffers, offsets, sizes);
	if (poseverttype == PV_QUAKE1) // QVR: the dequantised offsets (PoseFrac: vr/vr_mdldequant.cpp)
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 11, model->meshvbo, mainhdr->vbofracofs, sizeof (unsigned) * totalverts * mainhdr->numposes);
	}
	VR_AnimSmoothBind (ibuf.ent, 0); // QVR: r_lerpmodels 3's swings (the model's rig: its rest pose, the instances' bones)
	if (!(dbglrz & 8)) // QVR (questperf2)
	{
	VR_DentBind (); // QVR: the flesh dents (Dents: vr/vr_dents.cpp)
	VR_BarrelMaskBind (); // QVR: hot barrels' masks (BarrelMasks: vr/vr_barrelmask.cpp)
	VR_HumlookBind (); // QVR: the armed humanoids' recolour masks (HumMasks: vr/vr_humlook.cpp)
	}
	if (!notex && !(dbglrz & 8) && !texmeasure) // QVR: (the fragment shader's only)
	{
		GL_BindNative (GL_TEXTURE14, GL_TEXTURE_CUBE_MAP, VR_EnvCubeTexture ()); // QVR: the reflections' cube map (EnvCube)
		GL_BindNative (GL_TEXTURE13, GL_TEXTURE_2D_ARRAY, VR_WoundTexture ()); // QVR: the wound masks (WoundMasks)
		GL_BindNative (GL_TEXTURE15, GL_TEXTURE_2D_ARRAY, VR_WoundFineTexture ()); // QVR: your own finer ones (WoundMasksFine)
		GL_BindNative (GL_TEXTURE10, GL_TEXTURE_2D_ARRAY, VR_WoundBloodTexture ()); // QVR: the blood on them not yours (WoundBloodFine)
	}

	R_AliasMeshAttribs (model, mainhdr, poseverttype, meshbase); // QVR (questopt5-12): a pool's kept, or its own

	R_FLUSH_STEP ("flush draw"); // QVR
	if (!translucent)
		GL_SetState (opaque_state);
	if (aliasxray) // QVR: an outline through walls (R_DrawAliasModels_Xray): added onto the scene's colour (not its alpha),
	{			   // only where something stands in front of it, writing no depth
		GL_SetState (state | GLS_BLEND_ALPHA | GLS_NO_ZWRITE);
		glBlendFunc (GL_ONE, GL_ONE);
		glColorMask (GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);
		glDepthFunc (gl_clipcontrol_able ? GL_LESS : GL_GREATER);
	}
	VR_TemporalMotionWrites (!translucent && !aliasdepth && !aliasxray && !(dbglrz & 32)); // QVR: the opaque ones write their motion vectors (vr/vr_temporal.cpp)
	if (!translucent && !aliasdepth && !aliasxray && !alphatest && !showtris && !gl_multiview_draw && !(dbglrz & 16) && VR_AliasDepthPrepass (ibuf.ent))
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
		if (notex) // QVR: (no fragment shader to read them)
		{
			R_AliasDrawSurf (hdr, drawcount);
			rs_aliaspasses += hdr->numtris * drawcount;
			continue;
		}
		textures[1] = hdr->fbtextures[skinnum][anim];
		if (hdr == mainhdr && ibuf.ent->colormap != vid.colormap && !gl_nocolors.value)
			if (CL_IsPlayerEnt (ibuf.ent)) textures[0] = playertextures[ibuf.ent - cl_entities - 1];
		if (!gl_fullbrights.value) textures[1] = blacktexture;
		if (r_lightmap_cheatsafe) { textures[0] = greytexture; textures[1] = blacktexture; }
		if (!textures[1]) textures[1] = blacktexture;
		if (showtris) { textures[0] = blacktexture; textures[1] = whitetexture; }
		if (aliasxray) { textures[0] = blacktexture; textures[1] = blacktexture; } // QVR: its glow only (the rest black: adds nothing)
		textures[2] = TexMgr_NormalMap (showtris || aliasxray || r_lightmap_cheatsafe ? NULL : hdr->gltextures[skinnum][anim]); // QVR

		textures[3] = showtris || aliasxray || r_lightmap_cheatsafe ? blacktexture : VR_AliasSkinMask (ibuf.ent);
		VR_AliasGlovePaint (ibuf.ent, glovepaint); // QVR: a glove's painted leather (GloveTex, GloveHeightTex)
		if (!texmeasure) // QVR (questopt5-13)
		{
		GL_BindTextures (0, 3, textures); // QVR: normal map
		GL_BindTextures (6, 1, &textures[3]); // QVR: skin mask, separate from retro LUT on unit 3
		GL_BindTextures (7, 3, glovepaint); // (GloveTex, GloveHeightTex, NailTex)
		}
		R_AliasDrawSurf (hdr, drawcount); // QVR: drawcount
		rs_aliaspasses += hdr->numtris * drawcount;
		if (dbglrz & 64) // QVR (questspikes5, vr_debug_armour 64): drawn again, every pixel failing the depth test: its geometry's cost again, unshaded
		{
			glDepthFunc (gl_clipcontrol_able ? GL_GREATER : GL_LESS);
			R_AliasDrawSurf (hdr, drawcount);
			glDepthFunc (gl_clipcontrol_able ? GL_GEQUAL : GL_LEQUAL);
		}
	}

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
	{
		GL_SetState (transparent_state);

		for (hdr = VR_AliasSurfaceFirst (ibuf.ent, mainhdr); hdr; hdr = VR_AliasSurfaceNext (ibuf.ent, mainhdr, hdr)) // QVR: a glove's shell first
		{
			skinnum = ibuf.ent->skinnum;
			if ((skinnum >= hdr->numskins) || (skinnum < 0)) skinnum = 0;
			textures[0] = hdr->gltextures[skinnum][anim];
			if (!textures[0]) continue;

			if (!(textures[0]->flags & TEXPREF_ALPHAPIXELS))
			{
				continue;
			}
			VR_TemporalMotionWrites (0); // QVR: (not blended into the motion target)
			lrzflags |= (transparent_state & GLS_NO_ZWRITE) ? 0 : VR_LRZ_BLENDZ; // QVR (qlrz2): blended, writing depth
			if (notex) // QVR: (no fragment shader to read them)
			{
				R_AliasDrawSurf (hdr, drawcount);
				rs_aliaspasses += hdr->numtris * drawcount;
				continue;
			}

			textures[1] = hdr->fbtextures[skinnum][anim];
			if (hdr == mainhdr && ibuf.ent->colormap != vid.colormap && !gl_nocolors.value)
				if (CL_IsPlayerEnt (ibuf.ent)) textures[0] = playertextures[ibuf.ent - cl_entities - 1];
			if (!gl_fullbrights.value) textures[1] = blacktexture;
			if (r_lightmap_cheatsafe) { textures[0] = greytexture; textures[1] = blacktexture; }
			if (!textures[1]) textures[1] = blacktexture;
			if (showtris) { textures[0] = blacktexture; textures[1] = whitetexture; }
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
		}

	}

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
			depthonly ? 0 : formid, aliasneeds, tris, lrzflags);
	}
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

static qboolean R_Alias_CanAddToBatch (const entity_t *e)
{
	// empty batch
	if (!ibuf.count)
		return true;

	// full batch
	if (ibuf.count == countof (ibuf.inst))
		return false;

	// different models/skins
	if (ibuf.ent->model != e->model || ibuf.ent->skinnum != e->skinnum)
		return false;

	// players have custom colors
	if (!gl_nocolors.value && CL_IsPlayerEnt (ibuf.ent))
		return false;

	if (VR_AliasMirrored (ibuf.ent) != VR_AliasMirrored (e)) // QVR
		return false;
	if ((VR_AliasBonePoses (ibuf.ent, NULL) || VR_AliasBonePoses (e, NULL)) && !R_AliasPosedJoin (e)) // QVR: bone matrices are per entity (a posed batch: R_AliasPosedJoin)
		return false;
	if (!aliasdepth && VR_AliasDepthPrepass (ibuf.ent) != VR_AliasDepthPrepass (e)) // QVR: the batch's depth pre-pass is the first's
		return false;
	if (!aliasdepth && VR_AliasOpaqueForm (ibuf.ent) != VR_AliasOpaqueForm (e)) // QVR: so is its program without discard (a morph needs its discard)
		return false;

	return true;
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

	Temp_FreeToMark (mark);
}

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
static void R_AliasTransform (entity_t *e, aliashdr_t *paliashdr, lerpdata_t *lerpdata, float model_matrix[16], float bounds_matrix[16])
{
	float fovscale = 1.0f;

	R_ALIAS_STEP ("alias frame", R_SetupAliasFrame (e, paliashdr, lerpdata)); // QVR: (vr_tracy_render_detail)
	R_SetupEntityTransform (e, lerpdata);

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
	R_EntityMatrix (model_matrix, lerpdata->origin, lerpdata->angles, e->scale);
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

/*
=================
R_AliasPosedBox -- QVR

The IK-posed skeletal models (VR_AliasBonePoses: your body, its mirror image, the jointed hands, the ragdolls) were
never culled: their bones place them, past the model's bounds (a ragdoll's model says +-64). Their box: each bone's
box round the vertices it moves (in the bind pose, kept by model: R_AliasBoneBoxes) through the bone's matrix, all
together, then through the model's. A vertex is a blend of its bones' places with weights that sum to one, each of
them inside its bone's box so moved: inside their union. The cull (R_AliasCullPosed) is the eyes' (R_CullBox) and the
layered shadow faces' (R_AliasFacesOf); vr_alias_cull_posed 0 culls none, as before.
=================
*/
#define ALIASBONEBOX_CACHE		16
#define ALIASBONEBOX_SAMPLES	16	// vertices a surface for the signature
typedef struct {
	const aliashdr_t	*hdr;	// NULL: free
	int			numbones;
	int			numverts;
	unsigned	sig;		// a sample of the vertices (a ragdoll's model made again where another one was)
	int			frame;		// host_framecount when the signature last matched (checked once a frame)
	float		*box;		// numbones x 6: mins, maxs (mins above maxs: no vertex on it)
	unsigned	gen;		// questopt5-10: aliasboneboxgen when made (a kept posed box's key: R_AliasPosedKept)
} aliasbonebox_t;
static aliasbonebox_t	aliasboneboxes[ALIASBONEBOX_CACHE];
static int				aliasboneboxnext;
static unsigned			aliasboneboxgen;	// seat-shared: bone boxes made, all time (a model's)

/*
questopt5-10: a posed model's box in its own space (before its model matrix: the bones' boxes through their matrices),
kept across frames by the matrices' pose serial (VR_AliasBonePosesSerial: a ragdoll's, its armour's; the same serial,
the same matrices) and the bone boxes' (their model's, as made: gen). A still ragdoll or its armour's box is then a
lookup and one box through its model matrix, not every bone's (an armour piece's 128, its joints' leather's hundreds).
r_perf_off 8192: made anew each time; 32768: kept and also made anew, compared (r_alias_posed_box_info prints them).
*/
#define ALIASPOSEDKEPT	1024	// (a power of two)
typedef struct {
	const aliashdr_t	*hdr;	// NULL: free
	unsigned	gen;
	unsigned	serial;
	int			numbones;
	vec3_t		lo, hi;
} aliasposedkept_t;
static aliasposedkept_t	aliasposedkept[ALIASPOSEDKEPT]; // seat-shared: by what the box is of (any seat's the same)
#define ALIASPOSEDNAMES	12
static struct {
	int kept, made, unkeyed, checked, differ;
	const qmodel_t *model[ALIASPOSEDNAMES];	// by model (the first few): kept, made, of those with no serial
	int nkept[ALIASPOSEDNAMES], nmade[ALIASPOSEDNAMES], nunkeyed[ALIASPOSEDNAMES], bones[ALIASPOSEDNAMES];
} aliasposedstats; // seat-shared: a debug tally, since the last r_alias_posed_box_info

// how: 0 kept, 1 made, 2 made with no serial
static void R_AliasPosedTally (const qmodel_t *m, int numbones, int how)
{
	int i;
	aliasposedstats.kept += how == 0;
	aliasposedstats.made += how != 0;
	aliasposedstats.unkeyed += how == 2;
	for (i = 0; i < ALIASPOSEDNAMES; i++)
		if (!aliasposedstats.model[i] || aliasposedstats.model[i] == m)
		{
			aliasposedstats.model[i] = m;
			aliasposedstats.nkept[i] += how == 0;
			aliasposedstats.nmade[i] += how != 0;
			aliasposedstats.nunkeyed[i] += how == 2;
			aliasposedstats.bones[i] = numbones;
			return;
		}
}

static unsigned R_AliasBoneBoxSig (const aliashdr_t *hdr, int *numverts)
{
	unsigned h = 2166136261u;
	*numverts = 0;
	for (; hdr; hdr = Mod_NextSurface ((aliashdr_t *) hdr))
	{
		const iqmvert_t *verts = (const iqmvert_t *) ((const byte *) hdr + hdr->vertexes);
		int step = hdr->numverts_vbo / ALIASBONEBOX_SAMPLES + 1, v;
		size_t i;
		for (v = 0; v < hdr->numverts_vbo; v += step)
		{
			const byte *p = (const byte *) &verts[v];
			for (i = 0; i < sizeof (iqmvert_t); i++)
				h = (h ^ p[i]) * 16777619u;
		}
		*numverts += hdr->numverts_vbo;
	}
	return h;
}

static const float *R_AliasBoneBoxes (const aliashdr_t *mainhdr, unsigned *gen)
{
	const aliashdr_t *hdr;
	aliasbonebox_t *c;
	float *box;
	int numverts, i, v, k;
	unsigned sig;
	for (i = 0; i < ALIASBONEBOX_CACHE; i++)
	{
		c = &aliasboneboxes[i];
		if (c->hdr == mainhdr && c->numbones == mainhdr->numbones && c->frame == host_framecount)
		{
			*gen = c->gen;
			return c->box;
		}
	}
	sig = R_AliasBoneBoxSig (mainhdr, &numverts);
	for (i = 0; i < ALIASBONEBOX_CACHE; i++)
	{
		c = &aliasboneboxes[i];
		if (c->hdr == mainhdr && c->numbones == mainhdr->numbones && c->numverts == numverts && c->sig == sig)
		{
			c->frame = host_framecount;
			*gen = c->gen;
			return c->box;
		}
	}
	if (mainhdr->numbones <= 0)
		return NULL;
	c = &aliasboneboxes[aliasboneboxnext];
	aliasboneboxnext = (aliasboneboxnext + 1) % ALIASBONEBOX_CACHE;
	c->hdr = NULL;
	box = (float *) realloc (c->box, sizeof (float) * 6 * mainhdr->numbones);
	if (!box)
		return NULL;
	c->box = box;
	for (i = 0; i < mainhdr->numbones; i++)
	{
		box[6 * i + 0] = box[6 * i + 1] = box[6 * i + 2] = 1e30f;
		box[6 * i + 3] = box[6 * i + 4] = box[6 * i + 5] = -1e30f;
	}
	for (hdr = mainhdr; hdr; hdr = Mod_NextSurface ((aliashdr_t *) hdr))
	{
		const iqmvert_t *verts = (const iqmvert_t *) ((const byte *) hdr + hdr->vertexes);
		for (v = 0; v < hdr->numverts_vbo; v++)
			for (k = 0; k < 4; k++)
			{
				float *b;
				if (!verts[v].weight[k])
					continue;
				if (verts[v].idx[k] >= mainhdr->numbones)
					return NULL; // (left free)
				b = box + 6 * verts[v].idx[k];
				for (i = 0; i < 3; i++)
				{
					b[i] = q_min (b[i], verts[v].xyz[i]);
					b[3 + i] = q_max (b[3 + i], verts[v].xyz[i]);
				}
			}
	}
	c->hdr = mainhdr;
	c->numbones = mainhdr->numbones;
	c->numverts = numverts;
	c->sig = sig;
	c->frame = host_framecount;
	c->gen = ++aliasboneboxgen;
	*gen = c->gen;
	return box;
}

// questopt5-10: the bones' boxes (box, numbones of them) through their matrices (3x4, by rows), together: lo..hi (false: none)
static qboolean R_AliasBonesBox (const float *box, const float *bones, int numbones, vec3_t lo, vec3_t hi)
{
	int b, i;
	lo[0] = lo[1] = lo[2] = 1e30f;
	hi[0] = hi[1] = hi[2] = -1e30f;
	for (b = 0; b < numbones; b++)
	{
		const float *bb = box + 6 * b, *m = bones + 12 * b; // (3x4, by rows)
		vec3_t c, ext;
		if (bb[0] > bb[3])
			continue;
		for (i = 0; i < 3; i++)
		{
			c[i] = (bb[i] + bb[3 + i]) * 0.5f;
			ext[i] = (bb[3 + i] - bb[i]) * 0.5f;
		}
		for (i = 0; i < 3; i++)
		{
			const float *r = m + 4 * i;
			float pc = r[0] * c[0] + r[1] * c[1] + r[2] * c[2] + r[3];
			float pe = fabs (r[0]) * ext[0] + fabs (r[1]) * ext[1] + fabs (r[2]) * ext[2];
			lo[i] = q_min (lo[i], pc - pe);
			hi[i] = q_max (hi[i], pc + pe);
		}
	}
	return lo[0] <= hi[0];
}

static aliasposedkept_t *R_AliasPosedKeptSlot (const aliashdr_t *hdr, unsigned serial)
{
	unsigned h = serial * 2654435761u ^ (unsigned) ((uintptr_t) hdr >> 4) * 40503u;
	return &aliasposedkept[(h ^ (h >> 15)) & (ALIASPOSEDKEPT - 1)];
}

/*
=================
R_AliasPosedBoxInfo_f -- QVR (questopt5-10)

r_alias_posed_box_info: the posed boxes since the last time: kept (by pose serial), made, made with no serial, and with
r_perf_off 32768 the kept ones made again and compared (those that differ should be 0).
=================
*/
void R_AliasPosedBoxInfo_f (void)
{
	int i;
	Con_Printf ("posed boxes: %d kept, %d made (%d with no pose serial); %d kept ones checked, %d differ\n",
		aliasposedstats.kept, aliasposedstats.made, aliasposedstats.unkeyed, aliasposedstats.checked, aliasposedstats.differ);
	for (i = 0; i < ALIASPOSEDNAMES && aliasposedstats.model[i]; i++)
		Con_Printf ("  %s (%d bones): %d kept, %d made (%d with no serial)\n", aliasposedstats.model[i]->name,
			aliasposedstats.bones[i], aliasposedstats.nkept[i], aliasposedstats.nmade[i], aliasposedstats.nunkeyed[i]);
	memset (&aliasposedstats, 0, sizeof (aliasposedstats));
}

// the box lo..hi through a 4x4 matrix (columns: m[0..3] the first)
static void R_AliasBoxThrough4 (const float m[16], const vec3_t lo, const vec3_t hi, vec3_t mins, vec3_t maxs)
{
	int i;
	vec3_t c, ext;
	for (i = 0; i < 3; i++)
	{
		c[i] = (lo[i] + hi[i]) * 0.5f;
		ext[i] = (hi[i] - lo[i]) * 0.5f;
	}
	for (i = 0; i < 3; i++)
	{
		float wc = m[i] * c[0] + m[4 + i] * c[1] + m[8 + i] * c[2] + m[12 + i];
		float we = fabs (m[i]) * ext[0] + fabs (m[4 + i]) * ext[1] + fabs (m[8 + i]) * ext[2];
		mins[i] = wc - we;
		maxs[i] = wc + we;
	}
}

// e's world box as posed (model_matrix: its vertices' to the world); false: none (not posed, or not known)
// (cached: the shadow pass's entry for e, set up by an earlier light: its box taken while of the same bone matrices)
// (questopt5-9: eyestate 1 the first eye's, kept in `eye` for the second, or taken from the frame's shadow pass when it
// was of the same bones and transform; 2 the second eye's, taken from the first's when of the same bones; r_perf_off
// 512: made anew in each eye)
static qboolean R_AliasPosedBox (entity_t *e, aliashdr_t *hdr, const float model_matrix[16], vec3_t mins, vec3_t maxs,
	aliasdepthentry_t *cached, qboolean cachehit, aliaseyeentry_t *eye, int eyestate)
{
	const float *bones = NULL, *box;
	vec3_t lo, hi;
	int numbones, i, perf = (int) r_perf_off.value;
	unsigned serial = 0, gen = 0;
	aliasposedkept_t *kept = NULL;
	const aliasdepthentry_t *shadow;
	if (cached)
		cached->boxbones = cachehit ? cached->boxbones : NULL;
	if (hdr->poseverttype != PV_IQM)
		return false;
	if (!(perf & 8192)) // questopt5-10: kept by its pose serial (R_AliasPosedKeptSlot)
	{
		R_ALIAS_SUB ("box serial", numbones = aliasdepth ? VR_AliasShadowBonePosesSerial (e, NULL, &serial) : VR_AliasBonePosesSerial (e, NULL, &serial));
		if (serial && numbones >= hdr->numbones && (box = R_AliasBoneBoxes (hdr, &gen)))
		{
			kept = R_AliasPosedKeptSlot (hdr, serial);
			if (kept->hdr == hdr && kept->gen == gen && kept->serial == serial && kept->numbones == numbones)
			{
				R_AliasPosedTally (e->model, hdr->numbones, 0);
				if (perf & 32768)
				{
					numbones = aliasdepth ? VR_AliasShadowBonePoses (e, &bones) : VR_AliasBonePoses (e, &bones);
					aliasposedstats.checked++;
					if (!bones || !R_AliasBonesBox (box, bones, hdr->numbones, lo, hi) || !VectorCompare (lo, kept->lo) || !VectorCompare (hi, kept->hi))
						aliasposedstats.differ++;
				}
				VectorCopy (kept->lo, lo);
				VectorCopy (kept->hi, hi);
				goto through;
			}
		}
	}
	R_ALIAS_SUB ("box bones", numbones = aliasdepth ? VR_AliasShadowBonePoses (e, &bones) : VR_AliasBonePoses (e, &bones));
	if (cached && cachehit && bones && cached->boxbones == bones)
	{
		VectorCopy (cached->boxmins, mins);
		VectorCopy (cached->boxmaxs, maxs);
		return true;
	}
	if ((int) r_perf_off.value & 512)
		eyestate = 0;
	if (eyestate == 2 && bones && eye->boxbones == bones)
	{
		VectorCopy (eye->boxmins, mins);
		VectorCopy (eye->boxmaxs, maxs);
		return true;
	}
	if (eyestate == 1 && bones && (shadow = R_AliasDepthFind (e)) && shadow->boxbones == bones
		&& !memcmp (shadow->model_matrix, model_matrix, sizeof (shadow->model_matrix)))
	{
		VectorCopy (shadow->boxmins, mins);
		VectorCopy (shadow->boxmaxs, maxs);
		eye->boxbones = bones;
		VectorCopy (mins, eye->boxmins);
		VectorCopy (maxs, eye->boxmaxs);
		return true;
	}
	box = NULL;
	if (bones && numbones >= hdr->numbones)
		R_ALIAS_SUB ("box boxes", box = R_AliasBoneBoxes (hdr, &gen));
	if (!box)
		return false;
	R_ALIAS_SUB ("box loop", i = R_AliasBonesBox (box, bones, hdr->numbones, lo, hi));
	if (!i)
		return false;
	R_AliasPosedTally (e->model, hdr->numbones, serial ? 1 : 2);
	if (kept)
	{
		kept->hdr = hdr;
		kept->gen = gen;
		kept->serial = serial;
		kept->numbones = numbones;
		VectorCopy (lo, kept->lo);
		VectorCopy (hi, kept->hi);
	}
through:
	R_AliasBoxThrough4 (model_matrix, lo, hi, mins, maxs);
	for (i = 0; i < 3; i++) // (the weights' bytes need not sum to exactly one)
	{
		mins[i] -= 1.f;
		maxs[i] += 1.f;
	}
	if (cached)
	{
		cached->boxbones = bones;
		VectorCopy (mins, cached->boxmins);
		VectorCopy (maxs, cached->boxmaxs);
	}
	if (eyestate == 1)
	{
		eye->boxbones = bones;
		VectorCopy (mins, eye->boxmins);
		VectorCopy (maxs, eye->boxmaxs);
	}
	return true;
}

// R_AliasPosedBox under vr_profile_detail 4's "cull box" scope (questopt5-9)
static qboolean R_AliasPosedBoxTimed (entity_t *e, aliashdr_t *hdr, const float model_matrix[16], vec3_t mins, vec3_t maxs,
	aliasdepthentry_t *cached, qboolean cachehit, aliaseyeentry_t *eye, int eyestate)
{
	qboolean ok;
	R_ALIAS_SUB ("cull box", ok = R_AliasPosedBox (e, hdr, model_matrix, mins, maxs, cached, cachehit, eye, eyestate));
	return ok;
}

// which of `faces` (the layered shadow faces, aliasfacebuf.viewproj) the box reaches: outside none of a face's four sides
static unsigned char R_AliasFacesOf (unsigned char faces, const vec3_t mins, const vec3_t maxs)
{
	unsigned char out = 0;
	int f, k;
	for (f = 0; f < 6; f++)
	{
		const float *m = aliasfacebuf.viewproj[f];
		int outside[4] = {0, 0, 0, 0};
		if (!(faces & (1u << f)))
			continue;
		for (k = 0; k < 8; k++)
		{
			float p[3], x, y, w;
			p[0] = (k & 1) ? maxs[0] : mins[0];
			p[1] = (k & 2) ? maxs[1] : mins[1];
			p[2] = (k & 4) ? maxs[2] : mins[2];
			x = m[0] * p[0] + m[4] * p[1] + m[8] * p[2] + m[12];
			y = m[1] * p[0] + m[5] * p[1] + m[9] * p[2] + m[13];
			w = m[3] * p[0] + m[7] * p[1] + m[11] * p[2] + m[15];
			outside[0] += x < -w;
			outside[1] += x > w;
			outside[2] += y < -w;
			outside[3] += y > w;
		}
		if (outside[0] < 8 && outside[1] < 8 && outside[2] < 8 && outside[3] < 8)
			out |= (unsigned char) (1u << f);
	}
	return out;
}

// vr_alias_cull_posed 2: e culled (from the eye's frustum, or from the layered faces `faces`) skinned again as the shader
// does it, its vertices through model_matrix: whether any lies where its box said none does (on the inner side of every
// side of the frustum or of a culled face: the box was wholly outside one of them, so all its vertices should be)
static qboolean R_AliasPosedWrong (entity_t *e, aliashdr_t *mainhdr, const float model_matrix[16], unsigned char faces)
{
	const float *bones = NULL;
	const aliashdr_t *hdr;
	unsigned char inside[7][4];
	int numbones = aliasdepth ? VR_AliasShadowBonePoses (e, &bones) : VR_AliasBonePoses (e, &bones);
	int f, v, k, i;
	if (!bones || numbones < mainhdr->numbones)
		return false;
	memset (inside, 0, sizeof (inside));
	for (hdr = mainhdr; hdr; hdr = Mod_NextSurface ((aliashdr_t *) hdr))
	{
		const iqmvert_t *verts = (const iqmvert_t *) ((const byte *) hdr + hdr->vertexes);
		for (v = 0; v < hdr->numverts_vbo; v++)
		{
			float m[12], pos[3], world[3];
			memset (m, 0, sizeof (m));
			for (k = 0; k < 4; k++)
				if (verts[v].weight[k] && verts[v].idx[k] < numbones)
					for (i = 0; i < 12; i++)
						m[i] += bones[12 * verts[v].idx[k] + i] * (verts[v].weight[k] / 255.f);
			for (i = 0; i < 3; i++)
				pos[i] = m[4 * i] * verts[v].xyz[0] + m[4 * i + 1] * verts[v].xyz[1] + m[4 * i + 2] * verts[v].xyz[2] + m[4 * i + 3];
			for (i = 0; i < 3; i++)
				world[i] = model_matrix[i] * pos[0] + model_matrix[4 + i] * pos[1] + model_matrix[8 + i] * pos[2] + model_matrix[12 + i];
			if (!aliasfaces)
			{
				for (i = 0; i < 4; i++)
					inside[6][i] |= DotProduct (frustum[i].normal, world) >= frustum[i].dist;
				continue;
			}
			for (f = 0; f < 6; f++)
			{
				const float *c = aliasfacebuf.viewproj[f];
				float x, y, w;
				if (!(faces & (1u << f)))
					continue;
				x = c[0] * world[0] + c[4] * world[1] + c[8] * world[2] + c[12];
				y = c[1] * world[0] + c[5] * world[1] + c[9] * world[2] + c[13];
				w = c[3] * world[0] + c[7] * world[1] + c[11] * world[2] + c[15];
				inside[f][0] |= x >= -w;
				inside[f][1] |= x <= w;
				inside[f][2] |= y >= -w;
				inside[f][3] |= y <= w;
			}
		}
	}
	for (f = 0; f < 7; f++)
		if (inside[f][0] && inside[f][1] && inside[f][2] && inside[f][3])
			return true;
	return false;
}

// vr_alias_cull_stats: the alias draws' culls since the last call, by model (R_AliasCullStats)
#define ALIASCULL_MODELS 48
typedef struct {
	const qmodel_t	*model;
	int		drawn[2];		// eyes, shadow faces: tested (a face each, layered)
	int		culled[2];		// ... culled
	int		posed;			// posed draws (eyes and faces)
	int		repeats;		// the same entity again in one eye's view (R_RenderView)
	int		wrong;			// vr_alias_cull_posed 2: culled with a vertex inside (none expected)
	double	tris[2];		// triangles submitted (eyes, shadow faces)
} aliascullstat_t;
static aliascullstat_t	aliascullstats[ALIASCULL_MODELS];
static int				aliascullframe0, aliascullview0;
static struct { const entity_t *ent; int frame; } aliascullseen[256];
// questopt5-7: counted only once vr_alias_cull_stats has been asked for (its first call starts the count): the count's
// model lookup (a walk of up to 48) and triangle sums ran for every model in every view (r_perf_off 4: always counted)
static qboolean			aliascullcounting; // seat-shared: a debug command's switch

static aliascullstat_t *R_AliasCullStat (const qmodel_t *model)
{
	int i;
	for (i = 0; i < ALIASCULL_MODELS; i++)
	{
		if (aliascullstats[i].model == model)
			return &aliascullstats[i];
		if (!aliascullstats[i].model)
		{
			aliascullstats[i].model = model;
			return &aliascullstats[i];
		}
	}
	return NULL;
}

static int R_AliasFaceCount (unsigned faces)
{
	int n = 0;
	for (; faces; faces &= faces - 1u)
		n++;
	return n;
}

static void R_AliasCullCount (const entity_t *e, aliashdr_t *hdr, int depth, int tested, int culled, qboolean posed, qboolean wrong)
{
	aliascullstat_t *s;
	if (!aliascullcounting && !((int) r_perf_off.value & 4))
		return;
	s = R_AliasCullStat (e->model);
	if (!s)
		return;
	for (; hdr && tested > culled; hdr = Mod_NextSurface (hdr))
		s->tris[depth] += (double) hdr->numtris * (tested - culled);
	s->wrong += wrong;
	s->drawn[depth] += tested;
	s->culled[depth] += culled;
	s->posed += posed ? tested : 0;
	if (!depth && tested > culled)
	{
		int slot = (int) (((uintptr_t) e >> 4) & 255);
		if (aliascullseen[slot].ent == e && aliascullseen[slot].frame == r_framecount)
			s->repeats++;
		aliascullseen[slot].ent = e;
		aliascullseen[slot].frame = r_framecount;
	}
}

void R_AliasCullStats (void)
{
	int i, frames = q_max (host_framecount - aliascullframe0, 1), views = r_framecount - aliascullview0;
	int sum[6] = {0, 0, 0, 0, 0, 0};
	double tris[2] = {0, 0};
	if (!aliascullcounting && !((int) r_perf_off.value & 4))
	{
		Con_Printf ("vr_alias_cull_stats: counting from now; ask again for the counts\n");
		aliascullcounting = true;
		memset (aliascullstats, 0, sizeof (aliascullstats));
		aliascullframe0 = host_framecount;
		aliascullview0 = r_framecount;
		return;
	}
	aliascullcounting = true;
	Con_Printf ("vr_alias_cull_stats over %d frames, %d views (vr_alias_cull_posed %d), a frame: eyes drawn/culled, shadow faces drawn/culled, posed, repeats; wrongly culled in all\n",
		frames, views, VR_AliasCullPosedOn (NULL, 0));
	for (i = 0; i < ALIASCULL_MODELS && aliascullstats[i].model; i++)
	{
		const aliascullstat_t *s = &aliascullstats[i];
		Con_Printf ("  %-28s %6.1f %6.1f  %6.1f %6.1f  %5.1f %4.1f\n", s->model->name, s->drawn[0] / (float) frames,
			s->culled[0] / (float) frames, s->drawn[1] / (float) frames, s->culled[1] / (float) frames, s->posed / (float) frames,
			s->repeats / (float) frames);
		sum[0] += s->drawn[0]; sum[1] += s->culled[0]; sum[2] += s->drawn[1]; sum[3] += s->culled[1]; sum[4] += s->repeats; sum[5] += s->wrong; tris[0] += s->tris[0]; tris[1] += s->tris[1];
	}
	Con_Printf ("  %-28s %6.1f %6.1f  %6.1f %6.1f        %4.1f; wrong %d\n", "all", sum[0] / (float) frames, sum[1] / (float) frames,
		sum[2] / (float) frames, sum[3] / (float) frames, sum[4] / (float) frames, sum[5]);
	Con_Printf ("  triangles a frame: eyes %.0f, shadow faces %.0f\n", tris[0] / frames, tris[1] / frames);
	memset (aliascullstats, 0, sizeof (aliascullstats));
	aliascullframe0 = host_framecount;
	aliascullview0 = r_framecount;
}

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
	// setup pose/lerp data -- do it first so we don't miss updates due to culling
	//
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
	vr_profcounts.aliastris += paliashdr->numtris; // QVR: profile (the Tracy plot: rs_aliaspolys is cleared only under r_speeds)
	aliasbodyflat = false; // QVR: (R_AliasLightFinishBody)
	if (mode == ALIAS_DEPTH || mode == ALIAS_XRAY) // QVR: a shadow map's caster: its depth only (none of the light it gets); an outline: its glow only
		lightcolor[0] = lightcolor[1] = lightcolor[2] = 0.f;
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
		else if (eyecheck && eye->lit)
			R_AliasEyeCompare (lightcolor, eye->light, sizeof (vec3_t), AEYE_BAD_LIGHT);
		R_ALIAS_STEP ("alias light finish", R_AliasLightFinishBody (e));
	}

	//
	// draw it
	//

	if (r_fullbright_cheatsafe || mode == ALIAS_SHOWTRIS)
		lightcolor[0] = lightcolor[1] = lightcolor[2] = 0.5f;

	if (mode == ALIAS_SHOWTRIS || mode == ALIAS_XRAY) // QVR: (an outline is added on, whole)
		entalpha = 1.f;

	nearflags = mode == ALIAS_STANDARD ? VR_AliasNearEye (e, model_matrix, paliashdr) : 0; // QVR
	if (!R_Alias_CanAddToBatch (e) || (portal_split && ibuf.count + 2 > countof(ibuf.inst)) || (ibuf.count && aliasnear != nearflags)) // QVR: near the eyes: its own batch
		R_FlushAliasInstances (mode == ALIAS_SHOWTRIS);

	if (!ibuf.count)
	{
		ibuf.ent = e;
		aliasnear = nearflags; // QVR
		aliasneeds = 0; // QVR: (each instance's added at its end)
	}

	aliasinstfaces[ibuf.count] = facemask; // QVR: layered shadow casters: its faces (a posed one's: those its box reaches)
	aliasinstents[ibuf.count] = e; // QVR: (a posed batch's bones: R_AliasPosedJoin)
	aliasinstflat[ibuf.count] = aliasbodyflat; // QVR (C5f)
	if (aliasbodyflat)
		VectorCopy (aliasbodyperpixel, aliasinstperpixel[ibuf.count]);
	instance = &ibuf.inst[ibuf.count++];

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

	MatrixTranspose4x3 (model_matrix, instance->worldmatrix);

	instance->lightcolor[0] = lightcolor[0];
	instance->lightcolor[1] = lightcolor[1];
	instance->lightcolor[2] = lightcolor[2];
	instance->alpha = entalpha;
	instance->pose1 = lerpdata.pose1;
	instance->pose2 = lerpdata.pose2;
	instance->blend = lerpdata.blend;

	if (cached && cachehit)
		totalverts = cached->totalverts;
	else if (eyeuse && eye->lit)
		totalverts = eye->totalverts;
	else
		for (hdr = paliashdr, totalverts = 0; hdr; hdr = Mod_NextSurface (hdr))
			totalverts += hdr->numverts_vbo;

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
			eye->vrok = !VR_IsViewEntity (e);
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
}

/*
=================
R_PaintAliasWounds -- QVR

Wounds painted on models (vr/vr_wounds.cpp): `e` as it is drawn this frame (its pose, its lerp, its place; a posed
skeleton's bones), drawn into the bound framebuffer (its wound mask's layer; the viewport: its region) laid out by its
skin's coordinates, with `numsplats` splats (five vec4 each: gl_shaders.h's wound_paint_fragment_shader). The caller
sets the blending (the most of what is there and what is painted). Its first surface only (the one its mask is for),
and a body's detailed head's mesh (VR_RangerHeadPaints: his texels in the body's head block). Your body as seen from
outside, with its head (VR_AliasWoundBonePoses: the eye views collapse it).
`side` 0 or 1: only that side of a mask kept per side (your body's: its left and middle, its right), -1 all of it.
Its triangles, then their edges as lines: a texel a triangle's edge crosses without covering its middle is painted too
(the skin is read there at the edges of its islands).
=================
*/
qboolean R_PaintAliasWounds (entity_t *e, int numsplats, const float *splats, int side)
{
	aliashdr_t	*hdr, *surf;
	lerpdata_t	lerpdata;
	float		model_matrix[16];
	int			totalverts, numbones;
	const float	*bones;
	GLuint		buf, bonebuf;
	GLbyte		*ofs, *boneofs;
	GLuint		buffers[2];
	GLintptr	offsets[2];
	GLsizeiptr	sizes[2];
	struct
	{
		float	matviewproj[16];
		vec3_t	eyepos;
		float	_pad;
		vec4_t	fog;
		float	dither;
		float	_padding[3];
		int		basevertex; // QVR (questopt5-12): BatchBaseVertex (0: drawn by its pool offsets, as before)
		unsigned	posebase, fracbase; // QVR (questopt5-12): BatchPoseBase, BatchFracBase (the whole pool bound)
		int		_basepad;
		aliasinstance_t inst;
	} data;

	if (!e->model || e->model->type != mod_alias || numsplats <= 0)
		return false;
	hdr = (aliashdr_t *) Mod_Extradata (e->model);
	if (!hdr || hdr->poseverttype > PV_MD3)
		return false;

	R_SetupAliasFrame (e, hdr, &lerpdata);
	R_SetupEntityTransform (e, &lerpdata);
	if (lerpdata.pose1 == lerpdata.pose2)
		lerpdata.blend = 0.f;
	R_EntityMatrix (model_matrix, lerpdata.origin, lerpdata.angles, e->scale);
	VR_AliasPreTransform (e, model_matrix);
	ApplyTranslation (model_matrix, hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]);
	ApplyScale (model_matrix, hdr->scale[0], hdr->scale[1], hdr->scale[2]);
	VR_AliasPostTransform (e, model_matrix);

	for (surf = hdr, totalverts = 0; surf; surf = Mod_NextSurface (surf))
		totalverts += surf->numverts_vbo;

	memset (&data, 0, sizeof (data));
	data.matviewproj[0] = data.matviewproj[5] = data.matviewproj[10] = data.matviewproj[15] = 1.f; // unused: the skin's layout
	MatrixTranspose4x3 (model_matrix, data.inst.worldmatrix);
	data.inst.alpha = 1.f;
	data.inst.pose1 = lerpdata.pose1;
	data.inst.pose2 = lerpdata.pose2;
	data.inst.blend = lerpdata.blend;
	if (hdr->poseverttype == PV_IQM)
	{
		data.inst.pose1 *= hdr->numbones;
		data.inst.pose2 *= hdr->numbones;
	}
	else
	{
		data.inst.pose1 *= totalverts;
		data.inst.pose2 *= totalverts;
	}
	data.inst.padding = VR_AliasZeroBlend (e, hdr, totalverts);
	data.inst.motion[0] = data.inst.motion[1] = -1; // QVR: (no temporal AA slots)
	VR_AliasWoundPaintSide (e, side, data.inst.vr.woundside);
	R_AliasSmoothInstance (e, hdr, &lerpdata, totalverts, &data.inst, 0, 1); // QVR: r_lerpmodels 3, as it is drawn

	GL_UseProgram (glprogs.woundpaint[hdr->poseverttype]);
	GL_SetState (GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS (hdr->poseverttype == PV_IQM ? 5 : 1));
	GL_Upload (GL_SHADER_STORAGE_BUFFER, &data, sizeof (data), &buf, &ofs);

	buffers[0] = buf;
	offsets[0] = (GLintptr) ofs;
	sizes[0] = sizeof (data);
	numbones = hdr->poseverttype == PV_IQM ? VR_AliasWoundBonePoses (e, &bones) : 0; // QVR: your body with its head
	if (numbones)
	{
		GL_Upload (GL_SHADER_STORAGE_BUFFER, bones, sizeof (bonepose_t) * numbones, &bonebuf, &boneofs);
		buffers[1] = bonebuf; offsets[1] = (GLintptr) boneofs; sizes[1] = sizeof (bonepose_t) * numbones;
	}
	else if (hdr->poseverttype == PV_IQM)
	{
		buffers[1] = e->model->meshvbo; offsets[1] = hdr->vboposeofs; sizes[1] = sizeof (bonepose_t) * hdr->numbones * hdr->numposes;
	}
	else if (hdr->poseverttype == PV_MD3)
	{
		buffers[1] = e->model->meshvbo; offsets[1] = hdr->vbovertofs; sizes[1] = sizeof (md3pose_t) * totalverts * hdr->numposes;
	}
	else
	{
		buffers[1] = e->model->meshvbo; offsets[1] = hdr->vbovertofs; sizes[1] = sizeof (meshxyz_t) * totalverts * hdr->numposes;
	}

	GL_BindBuffer (GL_ARRAY_BUFFER, e->model->meshvbo);
	GL_BindBuffer (GL_ELEMENT_ARRAY_BUFFER, e->model->meshindexesvbo);
	GL_BindBuffersRange (GL_SHADER_STORAGE_BUFFER, 1, 2, buffers, offsets, sizes);
	if (hdr->poseverttype == PV_QUAKE1) // QVR: the dequantised offsets (PoseFrac: vr/vr_mdldequant.cpp)
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 11, e->model->meshvbo, hdr->vbofracofs, sizeof (unsigned) * totalverts * hdr->numposes);
	VR_AnimSmoothBind (e, 1); // QVR: r_lerpmodels 3's swings (its rig: the rest pose, the bones)
	VR_DentBind (); // QVR: the flesh dents (Dents: vr/vr_dents.cpp)
	VR_BarrelMaskBind (); // QVR: hot barrels' masks (BarrelMasks: vr/vr_barrelmask.cpp)
	VR_HumlookBind (); // QVR: the armed humanoids' recolour masks (HumMasks: vr/vr_humlook.cpp)
	if (hdr->poseverttype == PV_IQM)
	{
		GL_VertexAttribPointerFunc (0, 3, GL_FLOAT, GL_FALSE, sizeof (iqmvert_t), (void*)(hdr->vbovertofs + offsetof (iqmvert_t, xyz)));
		GL_VertexAttribPointerFunc (1, 4, GL_BYTE, GL_TRUE, sizeof (iqmvert_t), (void*)(hdr->vbovertofs + offsetof (iqmvert_t, norm)));
		GL_VertexAttribPointerFunc (2, 2, GL_FLOAT, GL_FALSE, sizeof (iqmvert_t), (void*)(hdr->vbovertofs + offsetof (iqmvert_t, st)));
		GL_VertexAttribPointerFunc (3, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof (iqmvert_t), (void*)(hdr->vbovertofs + offsetof (iqmvert_t, weight)));
		GL_VertexAttribIPointerFunc (4, 4, GL_UNSIGNED_BYTE, sizeof (iqmvert_t), (void*)(hdr->vbovertofs + offsetof (iqmvert_t, idx)));
	}
	else
	{
		GL_VertexAttribPointerFunc (0, 2, GL_FLOAT, GL_FALSE, sizeof (meshst_t), (void*)hdr->vbostofs);
	}

	GL_Uniform1iFunc (0, numsplats);
	GL_Uniform4fvFunc (1, numsplats * 5, splats);

	for (surf = hdr; surf; surf = Mod_NextSurface (surf)) // QVR: and the body's detailed head's mesh (its texels the body's head block's)
	{
		if (surf != hdr && !VR_RangerHeadPaints (surf))
			continue;
		GL_DrawElementsInstancedFunc (GL_TRIANGLES, surf->numindexes, GL_UNSIGNED_SHORT, (void*)surf->eboofs, 1);
		VR_GLPolygonMode (GL_LINE); // QVR: ES: none (filled)
		GL_DrawElementsInstancedFunc (GL_TRIANGLES, surf->numindexes, GL_UNSIGNED_SHORT, (void*)surf->eboofs, 1);
		VR_GLPolygonMode (GL_FILL);
	}
	return true;
}

/*
=================
R_DrawAliasModels
=================
*/
void R_DrawAliasModels (entity_t **ents, int count)
{
	int i;
	aliasclipkeep = true; // QVR (questopt5-8)
	for (i = 0; i < count; i++)
		if (!VR_AliasDebugHidden (ents[i])) // QVR: (vr_debug_hide_models)
			R_ALIAS_STEP ("alias model", R_DrawAliasModel_Real (ents[i], ALIAS_STANDARD)); // QVR: (vr_tracy_render_detail)
	R_FlushAliasInstances (false);
	aliasclipkeep = false; // QVR
	R_AliasClipOff (); // QVR
	VR_TemporalMotionWrites (0); // QVR: on through the models' batches (switching the draw buffers a batch cost GPU time)
}

/*
=================
R_AliasSortByProgram -- QVR (questopt5-8)

The opaque pass's world models (gl_rmain.c, after the world) put in order of the program their last batch was shaded by
(model->vrdrawprog: the model's own; a model's entities stay together, in their order): each batch's switch of program
was most of its cost on the Quest (its driver checks the changed state at the draw: ~15 us a batch, ~2 us without the
switches). Any order of opaque, depth-tested draws gives the same picture (R_AliasDrawsFirst); the list was in the order
of the models' names' hashes. Returns ents itself when off (r_perf_off 256) or in use (R_AliasSortDone after the draw).
=================
*/
static entity_t	*aliassorted[MAX_VISEDICTS]; // seat-shared: one pass at a time
static int		aliassortbins[256]; // seat-shared
static qboolean	aliassortbusy; // seat-shared
entity_t **R_AliasSortByProgram (entity_t **ents, int count)
{
	int i, sum;
	if (count < 3 || count > MAX_VISEDICTS || aliassortbusy || ((int) r_perf_off.value & 256))
		return ents;
	memset (aliassortbins, 0, sizeof (aliassortbins));
	for (i = 0; i < count; i++)
		aliassortbins[ents[i]->model->vrdrawprog & 255]++;
	for (i = 0, sum = 0; i < 256; i++)
	{
		int n = aliassortbins[i];
		aliassortbins[i] = sum;
		sum += n;
	}
	for (i = 0; i < count; i++)
		aliassorted[aliassortbins[ents[i]->model->vrdrawprog & 255]++] = ents[i];
	aliassortbusy = true;
	return aliassorted;
}

void R_AliasSortDone (entity_t **list)
{
	if (list == aliassorted) // (not a nested call's unsorted list)
		aliassortbusy = false;
}

/*
=================
R_AliasDrawsFirst -- QVR

e is drawn before the world in the opaque pass (gl_rmain.c R_DrawEntitiesOnList, vr_alias_player_first): your own
models (VR_AliasPlayerFirst), opaque and drawn opaque throughout. Any order of opaque, depth-tested draws gives the same
picture; a skin with blended texels (TEXPREF_ALPHAPIXELS: R_FlushAliasInstances' transparent_state) would blend over the
world not drawn yet, so such models (and the holey ones, to be safe) stay after it. Discarded pixels (a morph, the
gates) leave the depth as it was: the world drawn after fills them.
=================
*/
int R_AliasDrawsFirst (entity_t *e) // (0 after the world; 1 before it; 2 before the 1s: questspikes4's armour shells)
{
	aliashdr_t *mainhdr, *hdr;
	int skinnum, anim, level;
	if (!e->model || e->model->type != mod_alias || !(level = VR_AliasPlayerFirst (e)))
		return false;
	if (!ENTALPHA_OPAQUE (e->alpha) || (e->model->flags & MF_HOLEY) || VR_AliasSolidGhost (e))
		return false;
	mainhdr = (aliashdr_t *)Mod_Extradata (e->model);
	for (hdr = VR_AliasSurfaceFirst (e, mainhdr); hdr; hdr = VR_AliasSurfaceNext (e, mainhdr, hdr))
	{
		skinnum = e->skinnum;
		if ((skinnum >= hdr->numskins) || (skinnum < 0)) skinnum = 0;
		for (anim = 0; anim < 4; anim++)
			if (hdr->gltextures[skinnum][anim] && (hdr->gltextures[skinnum][anim]->flags & TEXPREF_ALPHAPIXELS))
				return false;
	}
	return level;
}

/*
=================
R_DrawAliasModelsDepth -- QVR

The shadow maps' casters (vr/vr_lighting.cpp): their depth only, so none of the per-instance lighting (the light
under them, its direction, the ambient cube, glows, rim and reflections) is worked out for each face they are drawn in.
=================
*/
void R_DrawAliasModelsDepth (entity_t **ents, int count)
{
	int i;
	aliasdepth = true;
	for (i = 0; i < count; i++)
		R_ALIAS_STEP ("alias shadow model", R_DrawAliasModel_Real (ents[i], ALIAS_DEPTH)); // QVR: (vr_tracy_render_detail)
	R_FlushAliasInstances (false);
	aliasdepth = false;
}

/*
=================
R_DrawAliasModelsDepthLayered -- QVR

The shadow maps' casters drawn once into all of a light's faces they reach (vr/vr_lighting.cpp, vr_shadow_layered):
faces[i] the faces of ents[i] (bit f: face f, drawn into viewport f through faceviewproj[f], 16 floats each; the
caller has culled them by face), their lerp, transforms and bones set up once instead of once per face. Needs
glprogs.alias_depth_layered (gl_viewport_layer_able) and opaque skins (not MF_HOLEY: those keep their fragment shader).
=================
*/
void R_DrawAliasModelsDepthLayered (entity_t **ents, const unsigned char *faces, int count, const float *faceviewproj)
{
	int i;
	memcpy (aliasfacebuf.viewproj, faceviewproj, sizeof (aliasfacebuf.viewproj));
	aliasdepth = true;
	for (i = 0; i < count; i++)
	{
		aliasfaces = &faces[i];
		R_ALIAS_STEP ("alias shadow model", R_DrawAliasModel_Real (ents[i], ALIAS_DEPTH)); // QVR: (vr_tracy_render_detail)
	}
	R_FlushAliasInstances (false);
	aliasfaces = NULL;
	aliasdepth = false;
}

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
