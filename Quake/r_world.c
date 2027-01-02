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
// r_world.c: world model rendering

// QVR BEGIN: includes (includes rounds: quakedef.h split)
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include <stdlib.h>
#include <string.h>
#include <math.h> /* (r_world_litgrid.c: floorf, ceilf; was mathlib.h's until includes13) */
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "vr/vr_profile.h"
#include "glquake.h"
#include "host.h"
#include "vr/vr_alloccount.h"
#include "SDL_assert.h"
#include "vr/vr_retro.h"
#include "vr/vr_tracy.h" // QVR: profiling scopes (compiled out of normal builds)
#include "vr/vr_api_fs.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
#include "r_passes.h"
#include "qvk_programs.h"
// QVR END

extern cvar_t gl_fullbrights, r_oldskyleaf, r_showtris; //johnfitz
extern cvar_t gl_zfix; // QuakeSpasm z-fighting fix

// QVR: r_brush.c's globals are declared in vr/vr_brush_draw.h

// QVR BEGIN: Vulkan: a view's plan. Ironwail's functions that are gone drew here with GL; those that stay do as they did
// ---- How a view's world and brush models are drawn (docs/vr-port/vulkan/DESIGN.md, section 4).
// R_SetupView marks (R_MarkSurfaces: the PVS, R_MarkSurfacesLate: the lights and marks that split the world). R_World_Gather plans
// every draw of the view at once: its instances, its calls (a texture of a model) and its batches (a program's calls, one
// multi-draw each), and dispatches the cull and the gather of the commands before the view's passes. The hooks then draw the
// plan's batches and choose nothing any more but what the passes decide: the OIT targets, the motion target.

typedef struct gpumark_frame_s { // the cull's FrameCullUBO
	float		frustum[4][4];
	vec3_t		vieworg;
	uint32_t	oldskyleaf;
	uint32_t	framecount;		// a number no other view of this map's surfaces has (bmodel_gpu_surf_t.framecount)
	uint32_t	indexbase;		// QVR: where the view's part of the index buffer begins
	uint32_t	padding[2];
	// QVR: single-pass stereo: the other eye's origin; the split by surface's lit spheres (C4v)
	vec3_t		vieworg2;	// QVR: a pass of both eyes: the other eye's (a surface either eye faces is kept); else vieworg
	uint32_t	padding2;
	uint32_t	litinfo[4];	// QVR: the split by surface (C4v; QVR_LITSPLIT): the spheres, the first lit command, the textures split
	float		litspheres[QVR_WORLD_LIT_SPHERES][4];
} gpumark_frame_t;
QVK_SAME_AS_FrameCullUBO (gpumark_frame_t)

#include "vr/iw/r_world_litgrid.c" // QVR: the world's lit-surface split by the lights (the lit grid and leaves, C4v) (moved out as it was)
#include "world_hull.h" // QVR: common visibility query

// QVR: single-pass stereo: both eyes' PVS; the view's PVS kept for the lights (C4u)
static byte *r_stereovis; // QVR: single-pass stereo: both eyes' PVS (R_MarkSurfaces)
static size_t r_stereovissize;
static byte *r_lightsvis; // QVR: the view's PVS kept for R_PushDlights' reach test (VR_WorldLightsCheck, C4u)
static size_t r_lightsvissize;
#include "vr/iw/r_world_marksplit.c" // QVR: the unlit world split by its marks (R_WorldMarkSplit)

/*
================
R_ViewVis -- QVR

The PVS R_MarkSurfaces chose for the view being drawn (both eyes' under single-pass stereo), a bit per leaf; NULL
before the first view.
================
*/
const byte *R_ViewVis (void)
{
	return r_lightsvis;
}

/*
===============
R_VisBytes -- QVR

A PVS's size as the vis buffers have it.
===============
*/
static size_t R_VisBytes (void)
{
	COMPILE_TIME_ASSERT (vis_alignment_must_be_power_of_2, (VIS_ALIGN & (VIS_ALIGN - 1)) == 0);
	COMPILE_TIME_ASSERT (vis_alignment_must_be_multiple_of_uint, (VIS_ALIGN & 3) == 0);
	return (((cl.worldmodel->numleafs + 7) >> 3) + VIS_ALIGN_MASK) & ~VIS_ALIGN_MASK;
}

/*
===============
R_MarkSurfacesLate -- QVR

C4v: the world split by surface (R_WorldSplitForms), after R_PushDlights (vr_lighting.cpp VR_WorldLightsCheck: the lights
reaching the world): the surfaces a light's sphere touches to their texture's lit command (vr_gl_world_unlit 2).
===============
*/
void R_MarkSurfacesLate (void)
{
	int			bmodels = 0;

	if (!r_markpending)
		return;
	r_markpending = false;
	r_world_litsplit = VR_WorldLitSpheres (r_markframe.litspheres, &bmodels);
	r_world_litbmodels = bmodels != 0;
	r_markframe.litinfo[0] = (uint32_t) q_max (r_world_litsplit, 0);
	r_world_litskip = r_world_litsplit >= 0 && R_WorldLitTextures (r_lightsvis, r_markframe.litspheres, r_world_litsplit); // QVR: C4w
	r_markframe.litinfo[1] = (uint32_t) R_CulledCommands (); // (in the view's own commands)
	r_markframe.litinfo[2] = (uint32_t) gl_bmodel_litcmd_count;
	R_WorldMarkSplit (cl.worldmodel); // QVR: else the split by the marks
}

/*
===============
R_CullWorld -- QVR

The view's own commands (viewcmds: the culled ones, then the lit ones), and the cull that fills them and the view's part of
the index buffer: the world's faces (and the still brush models', where they go through it) that are in the PVS, face an eye
and touch the frustum.
===============
*/
static uint32_t r_cullserial; // seat-shared: every view's number, of all seats

static void R_CullWorld (r_view_t *v, qvk_cmd *c, qvk_range viewcmds, const qvr_index_region_t *region)
{
	const bool		split = R_WorldSplitForms ();
	const size_t	vissize = R_VisBytes () + r_litreuse.marksplit; // (the marked faces' bits after the PVS: R_WorldMarkSplit)
	const qvk_range	vis = qvk_upload (r_lightsvis, (uint32_t) vissize);
	const uint32_t	marks = gl_bmodel_marksurf_buffer_size / sizeof (bmodel_gpu_marksurf_t);
	const qvk_block_clear_indirect clear = {
		.Culled = (uint32_t) R_CulledCommands (),
		.LitFirst = (uint32_t) q_max (gl_bmodel_litcmd_first, 0),
		.LitCmds = (uint32_t) gl_bmodel_litcmd_count,
		.CulledMove = region->culled,
		.LitMove = region->lit,
	};
	const qvk_bind	clearbufs[] = {{1, qvk_all (gl_bmodel_indirect_buffer)}, {2, viewcmds}};
	const qvk_bind	cullbufs[] = {
		{1, viewcmds},
		{2, {gl_bmodel_ibo, region->first * (uint32_t) sizeof (uint32_t), region->size * (uint32_t) sizeof (uint32_t)}},
		{3, vis},
		{4, qvk_all (gl_bmodel_marksurf_buffer)},
		{5, qvk_all (gl_bmodel_surf_buffer)},
	};

#ifdef QVR_TRACY
	size_t i;
	for (i = 0; i < (cl.worldmodel->numleafs + 7) >> 3; i++) // QVR: profile (the Tracy plot: the leaves this view's PVS holds)
		vr_profcounts.worldleaves += __builtin_popcount (r_lightsvis[i]);
#endif

	if (!++r_cullserial) // (0 is what the surfaces are made with)
		++r_cullserial;
	r_markframe.framecount = r_cullserial;
	r_markframe.indexbase = region->first;
	v->set.block[QVK_VB_CULL] = qvk_upload (&r_markframe, sizeof (r_markframe));
	qvk_set_view (c, &v->set);

	qvk_dispatch (c, &(qvk_dispatch_desc) {.program = QVK_CLEAR_INDIRECT, .block = &clear, .blocksize = sizeof (clear), .storage = clearbufs, .numstorage = countof (clearbufs),
										   .x = (q_max (clear.Culled, clear.LitCmds) + 63) / 64, .y = 1, .z = 1});
	qvk_dispatch (c, &(qvk_dispatch_desc) {.program = QVK_CULL_MARK_AT (split ? 1 : 0), .storage = cullbufs, .numstorage = countof (cullbufs), .x = (marks + 63) / 64, .y = 1, .z = 1});
}

/*
===============
R_MarkSurfaces
===============
*/
static byte *R_ChooseVis (mleaf_t *viewleaf, const vec3_t origin) // QVR: (split out: single-pass stereo's other eye)
{
	int			i;
	qboolean	nearwaterportal;

	// check this leaf for water portals
	// TODO: loop through all water surfs and use distance to leaf cullbox
	nearwaterportal = false;
	// QVR: was r_viewleaf: the leaf given (R_ChooseVis: either eye's)
	for (i=0; i < viewleaf->nummarksurfaces; i++)
		if (cl.worldmodel->surfaces[viewleaf->firstmarksurface[i]].flags & SURF_DRAWTURB)
			nearwaterportal = true;

	// choose vis data
	// QVR: was r_viewleaf, vis = ...: the leaf given, the PVS returned (R_ChooseVis)
	// QVR: the carved world's boxes keep the PVS, opened through them (vr/vr_geomod_vis.cpp): a view in a crater
	// (its leaf the compiled world's solid) sees what the crater's open leaves see; a room the room behind a hole.
	if (r_novis.value)
		return Mod_NoVisPVS (cl.worldmodel);
	if (viewleaf->contents == CONTENTS_SOLID || viewleaf->contents == CONTENTS_SKY)
	{
		const byte *carved = VR_GeomodViewVis (NULL, origin, cl.worldmodel);
		return carved ? (byte *) carved : Mod_NoVisPVS (cl.worldmodel);
	}
	else if (nearwaterportal)
	// QVR: through a teleporter, round the destination, not the camera behind it
	{
		vec3_t pvsorigin;
		VectorCopy (origin, pvsorigin);
		VR_PortalPVSOrigin (pvsorigin); // QVR: through a teleporter, round the destination, not the camera behind it
		return SV_FatPVS (pvsorigin, cl.worldmodel);
	}
	else
		// QVR: single-pass stereo: what either eye's leaf sees
		return (byte *) VR_GeomodViewVis (Mod_LeafPVS (viewleaf, cl.worldmodel), origin, cl.worldmodel); // QVR: opened through the carved world's boxes (vr/vr_geomod_vis.cpp)
}

// QVR: scratch for a union of leaves, used before any other PVS lookup.
static void R_StereoVis (size_t size)
{
	if (r_stereovissize < size)
	{
		r_stereovis = (byte *) VR_HeapRealloc (r_stereovis, size);
		if (!r_stereovis)
			Sys_Error ("R_StereoVis: out of memory (%d bytes)", (int) size);
		r_stereovissize = size;
	}
}

// QVR: the shadow maps are made before any view calls R_MarkSurfaces. Add the static models once for
// the union of the cameras' leaves. Through a gate the camera can be behind a wall: let the lights cull.
void R_AddShadowStatics (const r_view_t *views, int count)
{
	const size_t size = R_VisBytes ();
	mleaf_t *last = NULL;
	int i, eye;
	if (views[0].kind == R_VIEW_PORTAL)
	{
		R_AddStaticModels (Mod_NoVisPVS (cl.worldmodel));
		return;
	}
	R_StereoVis (size);
	memset (r_stereovis, 0, size);
	for (i = 0; i < count; ++i)
		for (eye = 0; eye < views[i].eyes; ++eye)
		{
			const float *origin = views[i].origin[eye];
			mleaf_t *leaf = Mod_PointInLeaf ((float *) origin, cl.worldmodel);
			if (leaf != last)
			{
				const byte *vis = R_ChooseVis (leaf, origin);
				size_t k;
				for (k = 0; k < size; k++)
					r_stereovis[k] |= vis[k];
				last = leaf;
			}
		}
	R_AddStaticModels (r_stereovis);
}

void R_MarkSurfaces (const r_view_t *v) // QVR: the view: its eyes, its frustum
{
	const size_t	size = R_VisBytes ();
	const size_t	room = size + R_WorldMarkBytes (cl.worldmodel); // (the marked faces' bits after it: R_WorldMarkSplit)
	byte			*vis;

	vis = R_ChooseVis (r_viewleaf, r_origin);
	// QVR: a pass of both eyes: what either eye's leaf sees
	if (v->eyes == 2)
	{
		mleaf_t	*otherleaf = Mod_PointInLeaf ((float *) v->origin[1], cl.worldmodel);
		if (otherleaf != r_viewleaf)
		{
			size_t i;
			byte *othervis;
			R_StereoVis (size);
			memcpy (r_stereovis, vis, size);
			othervis = R_ChooseVis (otherleaf, v->origin[1]);
			for (i = 0; i < size; i++)
				r_stereovis[i] |= othervis[i];
			vis = r_stereovis;
		}
	}

	r_visframecount++;

	VR_WaterMarkVis (vis); // QVR: the geometric waves' faces seen (vr/vr_water.cpp)

	// QVR: the cull's frame, dispatched by R_World_Gather once the lights are known (R_MarkSurfacesLate)
	memset (&r_markframe, 0, sizeof (r_markframe));
	memcpy (r_markframe.frustum, v->frustum, sizeof (r_markframe.frustum));
	VectorCopy (v->origin[0], r_markframe.vieworg);
	VectorCopy (v->origin[v->eyes == 2 ? 1 : 0], r_markframe.vieworg2);
	r_markframe.oldskyleaf = r_oldskyleaf.value != 0.f;
	r_world_litsplit = -1;
	r_world_litskip = false;
	r_world_litbmodels = false;
	r_litreuse.marksplit = 0;
	r_litreuse.carved = false;
	r_markpending = gl_bmodel_litcmd_first >= 0;

	R_AddStaticModels (vis);

	// QVR: kept (the vis buffers are reused): for the cull, and for the lights (one that reaches no leaf in it lights
	// no pixel of this view: VR_WorldLightsCheck)
	if (r_lightsvissize < room)
	{
		r_lightsvis = (byte *) VR_HeapRealloc (r_lightsvis, room);
		if (!r_lightsvis)
			Sys_Error ("R_MarkSurfaces: out of memory (the view's PVS, %d bytes)", (int) room);
		r_lightsvissize = room;
	}
	memcpy (r_lightsvis, vis, size);
}

/*
================
R_WaterAlphaForEntityTextureType
 
Returns the water alpha to use for the entity and texture type combination.
================
*/
float R_WaterAlphaForEntityTextureType (entity_t *ent, textype_t type)
{
	float entalpha;
	if (ent == NULL || ent->alpha == ENTALPHA_DEFAULT)
		entalpha = R_WaterAlphaForTextureType(type);
	else
		entalpha = ENTALPHA_DECODE(ent->alpha);
	// LiquidGatePicture makes both faces opaque as soon as the picture starts fading in.
	// Write depth then, so the hub's translucent lights and particles stay on their side.
	if (type == TEXTYPE_TELE)
	{
		if (r_framedata.gatepicture[0][3] > 0.f && ent && VR_GatePictureModel (ent->model))
			return 1.f;
		entalpha *= VR_TeleportOpacity ();
	}
	return entalpha;
}

typedef struct bmodel_gpu_instance_s { // InstanceBuffer (shaders/world/instances.glsl)
	float		mat[12];	// world matrix (transposed mat4x3)
	float		alpha;
	// QVR: an instance's glow, parallax, occlusion, wounds, retro set, portal clip and last frame's matrix (temporal AA)
	float		glow;
	float		parallax;	// QVR: its parallax depth in units (vr_parallax)
	float		aoself;		// QVR: its own dynamic occlusion group (vr/vr_ao.cpp)
	float		wound[4];	// QVR: a held prop's blood (vr/vr_wounds.cpp: its box mask)
	float		woundbox[4];	// QVR: its box's centre, 1 / its largest side
	float		retro[4];	// QVR: retro textures (vr/vr_retro.h): its set (VR_RetroInstance)
	float		portalclip[4];
	float		prevmat[12];	// QVR: its matrix one frame ago (temporal AA's motion vectors: vr/vr_temporal.cpp)
} bmodel_gpu_instance_t;
QVK_SAME_AS_world_InstanceBuffer (bmodel_gpu_instance_t)

typedef struct bmodel_gpu_call_s { // CallBuffer (shaders/world/calls.glsl)
	uint32_t	flags;
	float		wateralpha;
	qvk_tex		tex, fullbright;
	// QVR: the call's VR maps and numbers (normal, specular, clamp, detail, retro)
	qvk_tex		normalmap;	// QVR: vr_normalmaps
	qvk_tex		specularmap;	// QVR: an external pack's specular map (vr/vr_extmaps.cpp; CF_SPECMAP)
	uint32_t	layer;		// QVR: its textures' layer in their arrays (vr/vr_worldarrays.cpp)
	uint32_t	baseinstance;	// (a program of the arrays' alone: many calls are one draw there)
	float		uvclamp[4];	// QVR: texture_t's (parallax mapping)
	float		detail[4];	// QVR: its detail texture (vr/vr_detail.cpp)
	float		extmat[4];	// QVR: x/w generated normal/height multipliers; y/z external sheen/hardness
	float		retro[4];	// QVR: retro textures (VR_RetroCall): the texture's Quake size, its set
	float		puddle[4];	// QVR: the water's level on it, its place noise (VR_PuddleCall)
} bmodel_gpu_call_t;
QVK_SAME_AS_world_CallBuffer (bmodel_gpu_call_t)

typedef struct bmodel_gpu_call_remap_s {
	uint32_t	src_call;		// its command: the map's, or + BMODEL_VIEWCMD the view's own (R_ViewCommand)
	uint32_t	instance_data;	// its first instance * MAX_BMODEL_INSTANCES + their number - 1
} bmodel_gpu_call_remap_t;
QVK_SAME_AS_gather_indirect_DrawRemapBuffer (bmodel_gpu_call_remap_t)
#define BMODEL_VIEWCMD 0x80000000u

// QVR: the view's plan
typedef enum { // which hook draws a batch
	BL_OPAQUE,			// R_WorldPrepass, R_World
	BL_WATER,			// R_WaterOpaque
	BL_TRANSLUCENT,		// R_WaterTranslucent: the liquids, then the translucent brush models
	BL_SKY,				// R_DrawBrushModels_Sky*
	BL_SHOWTRIS,		// R_DrawBrushModels_ShowTris
} bmodel_list_t;

typedef struct bmodel_batch_s {
	qvk_state	state;
	uint16_t	oit;			// BL_TRANSLUCENT: its program in the OIT targets
	uint16_t	depth;			// BL_OPAQUE: its program in the depth pre-pass, 0: not in it
	uint8_t		list;
	bool		uncarved;		// this batch cannot reach any carved box
	bool		solid;			// BL_OPAQUE: not a fence (vr_world_fragments counts these)
	bool		noshade;		// only in the pre-pass (R_PlanOpaque)
	int			meshcmds;		// indirect commands sharing one wave mesh material, or 0 for ordinary draws
	int			first, count;	// its calls
	int			firstcmd;		// mesh: the first of meshcmds
	// drawn from the textures' arrays (iw/r_world_arrays.c):
	bool		arrays;
	int			firstmerge, nummerges, mergeditems;	// its merged draws, the calls in them
	int			firstrun, numruns;	// the rest of its calls
	qvk_range	cmdcall;		// a command's call
} bmodel_batch_t;

typedef struct { int cmd, instances; bool arrays; } bmodel_place_t; // what a call draws: its command, whether its textures are arrays
typedef struct { int first, count; bool arrays; } bmodel_run_t; // calls in a row that are drawn a command each

static struct { // seat-shared: the view's that is drawn now, made again by each R_World_Gather
	entity_t				**ents;		// the brush entities in sight, the opaque ones first
	int						numopaque, numents;
	entity_t				*shown[MAX_VISEDICTS + 1]; // ... that the world doesn't hide (R_BrushModelsShown): what `ents` is
	int						numinstances;
	bmodel_gpu_call_t		*calls;
	bmodel_gpu_call_remap_t	*remaps;	// a call's command
	bmodel_place_t			*places;	// a call's, for the arrays' merges
	int						numcalls, maxcalls, maxremaps, maxplaces;
	bmodel_run_t			*runs;
	int						numruns, maxruns;
	bool					inarrays;	// the opaque world is drawn from its textures' arrays (vr/vr_worldarrays.cpp)
	bmodel_batch_t			*batches;
	int						numbatches, maxbatches;
	bmodel_draw_indirect_t	*meshcmds;	// the wave mesh's commands
	int						nummeshcmds, maxmeshcmds;
	bool					foam, refract;	// what the current liquid pass reads
	// what R_AddBModelPassCalls leaves out:
	int						relief;		// 0 nothing, 1 what has no parallax relief, 2 what has it (R_PlanSolid)
	int						part;		// 0 all, 1 unlit or unmarked, 2 lit or marked, 3 marked with hole tests
	enum { GROUPS_ALL, GROUPS_SKIP, GROUPS_ONLY } groups; // carved pieces in the depth and lighting passes
	bool					prepass;	// the opaque solids' depth first
	bool					split;		// drawn split by the relief
	// on the GPU:
	qvk_range				instancebuf, callbuf, cmdbuf, meshcmdbuf, viewcmds;
	uint32_t				settings;	// QVR: active specialization constants for this view
	uint32_t				indexbytes;	// the index buffer up to the end of this view's part
} bplan;
static struct { // seat-shared: the views that were culled in this frame
	uint64_t	frame;
	int			views;
} bcull;

// QVR: a teleporter's split props drawn twice: each entity's instances
static unsigned char			bmodel_portal_counts[MAX_VISEDICTS + 1];
static int						bmodel_first_instance[MAX_VISEDICTS + 1];
static bmodel_gpu_instance_t	bmodel_instances[2 * MAX_VISEDICTS + 1]; // +1 for worldspawn

static void *R_PlanRoom (void *list, int *have, int need, size_t size)
{
	if (need <= *have)
		return list;
	*have = q_max (need, q_max (*have * 2, 256));
	list = VR_HeapRealloc (list, *have * size);
	if (!list)
		Sys_Error ("R_PlanRoom: out of memory (%d of %d bytes)", *have, (int) size);
	return list;
}

/*
=============
R_InitBModelInstance
=============
*/
static void R_BModelMatrix (entity_t *ent, float mat[16]) // QVR: (R_PaintBrushWounds too)
{
	vec3_t angles;
	// QVR: was float mat[16]: R_BModelMatrix's parameter (R_InitBModelInstance below)

	angles[0] = -ent->angles[0];
	angles[1] =  ent->angles[1];
	angles[2] =  ent->angles[2];
	R_EntityMatrix (mat, ent->origin, angles, ent == &cl_entities[0] ? ENTSCALE_DEFAULT : ent->scale);
	// QVR: the brush models' matrix shared (wounds, permanent decals); a teleporter's split props
	if (ent != &cl_entities[0]) // QVR
		VR_BrushTransform (ent, mat); // QVR
}

void VR_BModelMatrix (entity_t *ent, float mat[16]) // QVR: (vr/vr_permdecals.cpp: a mark on a door into its own space)
{
	R_BModelMatrix (ent, mat);
}

// QVR: a brush prop (not a map's door or lift) drawn split by a teleporter (vr/vr_portals.cpp): R_SortEntities keeps it
// though its own place is out of view, for its half drawn through the gate may be in view (a box sticking out of the
// gate seen from the destination's side, its middle still at the entrance: its frustum cull dropped both halves).
qboolean R_BModelPortalSplit (entity_t *ent)
{
	float mat[16], mapped[16], source[4], dest[4];
	if (ent == &cl_entities[0] || !ent->model || ent->model->name[0] == '*')
		return false;
	R_BModelMatrix (ent, mat);
	return VR_PortalAlias (ent, mat, mat, mapped, source, dest) != 0;
}

static void R_InitBModelInstance (bmodel_gpu_instance_t *inst, entity_t *ent, const float mat[16]) // QVR: mat: R_BModelMatrix's
{
	inst->portalclip[0] = inst->portalclip[1] = inst->portalclip[2] = 0.f;
	inst->portalclip[3] = 1.f;

	MatrixTranspose4x3 (mat, inst->mat);
	VR_TemporalBrushPrev (ent, inst->mat, inst->prevmat); // QVR

	inst->alpha = ent->alpha == ENTALPHA_DEFAULT ? -1.f : ENTALPHA_DECODE (ent->alpha);
	// QVR: the shader's glow, parallax, occlusion, retro and wounds
	inst->glow = ent == &cl_entities[0] ? 0.f : VR_EntityGlow (ent); // QVR: the shader's glow
	inst->parallax = VR_ParallaxDepth (ent, mat, NULL, 1); // QVR: its parallax depth in units (vr_parallax)
	inst->aoself = ent == &cl_entities[0] ? 0.f : VR_BrushAOSelf (ent); // QVR: its own dynamic occlusion group (vr/vr_ao.cpp)
	VR_RetroInstance (ent, inst->retro); // QVR: retro textures (vr/vr_retro.cpp)
	inst->retro[3] = ent == &cl_entities[0] || VR_GeomodCarvedBModel (ent) ? 2.f : VR_IsRuntimeBrushModel (ent->model) ? 1.f : 0.f; // QVR: (a static brush entity carved as the world: 2 too, vr/vr_geomod.hpp "Static brush entities") the world and the boxes made in the game (vr/vr_brushes.cpp): their decals (vr/vr_decals.cpp, QVR_WORLD_FS_DECALS: over 0.5); the world's 2 marks its own faces (QVR_CF_WORLD_STATIC: the carved world's discard, vr/vr_geomod.cpp)
	if (ent == &cl_entities[0]) // QVR: a held prop's blood (vr/vr_wounds.cpp)
	{
		memset (inst->wound, 0, sizeof (inst->wound));
		memset (inst->woundbox, 0, sizeof (inst->woundbox));
	}
	else
		VR_BrushWound (ent, inst->wound, inst->woundbox);
}

/*
=============
R_PlanInstances -- QVR

An instance for each brush entity in sight, one for all its passes; two for a teleporter's split prop, the second
through the gate. They lie in the entities' order, so that those of a batch follow each other.
=============
*/
static void R_PlanInstances (void)
{
	int i, total = 0;
	for (i = 0; i < bplan.numents; i++)
	{
		entity_t				*ent = bplan.ents[i];
		bmodel_gpu_instance_t	*inst = &bmodel_instances[total];
		float					mat[16], mapped[16], source[4], dest[4];

		bmodel_first_instance[i] = total;
		bmodel_portal_counts[i] = 0;
		if (!ent->model->texofs[TEXTYPE_COUNT])
			continue;
		if (total + 2 > (int) countof (bmodel_instances))
		{
			Con_DWarning ("bmodel instance overflow: %d entities\n", bplan.numents);
			continue;
		}
		R_BModelMatrix (ent, mat);
		R_InitBModelInstance (inst, ent, mat);
		bmodel_portal_counts[i] = 1;
		if (ent != &cl_entities[0] && ent->model->name[0] != '*' && VR_PortalAlias (ent, mat, mat, mapped, source, dest))
		{
			bmodel_gpu_instance_t *copy = inst + 1;
			*copy = *inst;
			MatrixTranspose4x3 (mapped, copy->mat);
			memcpy (copy->prevmat, copy->mat, sizeof (copy->mat)); // QVR: (the gate's other side: no motion of its own)
			memcpy (inst->portalclip, source, sizeof (source));
			memcpy (copy->portalclip, dest, sizeof (dest));
			bmodel_portal_counts[i] = 2;
		}
		total += bmodel_portal_counts[i];
	}
	bplan.numinstances = total;
}

#include "vr/iw/r_world_bmodelwounds.c" // QVR: a held brush prop's wounds (R_BModelCentre, R_PaintBrushWounds) (moved out as it was)

#include "vr/iw/r_world_calltextures.c" // QVR: a call's maps (R_BModelTextures, R_BModelCallTextures) (moved out as it was)

// QVR: piececost -- a texture's call data (its maps, external numbers, detail, whether retro leaves it plain) made
// once a view, not at each of its calls: the carved world's groups (vr_brushes.cpp) are one model each, so every group's
// textures were looked up again in every pass of every eye (depth pre-pass and shading, each split by relief: 4 a texture
// an eye). Direct-mapped by the texture's address; a generation, never reset (a new map's textures at old addresses are
// never taken for the old ones).
typedef struct
{
	const texture_t	*t;
	unsigned		gen;
	unsigned		flags;		// the maps', the fullbright's
	bool			plain;		// no texture (the lightmap alone)
	qvk_tex			tex, fullbright, normalmap, specularmap;
	float			extmat[4];
	float			detail[4];
	float			puddle[4];
	int				retroplain; // VR_RetroTexturePlain: VR_RetroCall's set 0 for every entity
	bool			inarrays;	// its maps are layers `layer` of `arrays`
	int				layer;
	qvk_tex			arrays[4];
} bmodel_callcache_t;
#define BMODEL_CALLCACHE_SIZE 1024 // (a power of two; a group's model holds at most a few dozen textures)
// seat-shared: a view's scratch, made again at each view (one renderer draws every seat)
static bmodel_callcache_t	bmodel_callcache[BMODEL_CALLCACHE_SIZE];
static unsigned				bmodel_callcache_gen = 1; // seat-shared: the views' count

static const bmodel_callcache_t *R_BModelCallCache (texture_t *t)
{
	bmodel_callcache_t *c = &bmodel_callcache[((uintptr_t)t >> 4) & (BMODEL_CALLCACHE_SIZE - 1)];
	if (c->gen != bmodel_callcache_gen || c->t != t)
	{
		gltexture_t *tx, *fb, *nm, *spec;
		c->t = t;
		c->gen = bmodel_callcache_gen;
		c->flags = R_BModelTextures (t, &tx, &fb, &nm, &spec, c->extmat);
		c->flags |= (fb != NULL) << 1;
		VR_DetailCall (tx ? t : NULL, c->detail);
		VR_PuddleCall (TexMgr_PuddleLevels (nm), TexMgr_TweakOf (tx), c->puddle);
		c->flags |= VR_GeomodCallLook (tx ? t : NULL, c->extmat); // carvetex: a carved inside's tuned look (QVR_CF_LOOK), its relief
		c->retroplain = VR_RetroTexturePlain (tx ? t : NULL);
		c->plain = !tx;
		c->tex = TexMgr_Use (tx ? tx : greytexture);
		c->fullbright = TexMgr_Use (fb ? fb : blacktexture);
		c->normalmap = TexMgr_Use (nm);
		c->specularmap = TexMgr_Use (spec ? spec : whitetexture);
		c->inarrays = false;
		if (bplan.inarrays && t)
		{
			gltexture_t *const maps[4] = {tx ? tx : greytexture, fb ? fb : blacktexture, nm, spec ? spec : whitetexture};
			c->inarrays = VR_WorldArraysLookup (t, maps, &c->layer, c->arrays) != 0;
		}
	}
	return c;
}

// The call's retro numbers (VR_RetroCall's): a texture retro leaves plain needs only its size.
static void R_BModelCallRetro (const bmodel_callcache_t *c, entity_t *ent, texture_t *t, float out[4])
{
	if (!c->retroplain)
	{
		VR_RetroCall (ent, t, out);
		return;
	}
	out[0] = t ? (float)t->width : 0.f;
	out[1] = t ? (float)t->height : 0.f;
	out[2] = out[3] = 0.f;
}

/*
=============
R_ViewCommand -- QVR

Where the gather finds the map's command `cmd` this view: the culled and the lit ones are the view's own (R_CullWorld).
=============
*/
static uint32_t R_ViewCommand (int cmd)
{
	const int culled = R_CulledCommands ();
	if (cmd < culled)
		return (uint32_t) cmd | BMODEL_VIEWCMD;
	if (gl_bmodel_litcmd_first >= 0 && cmd >= gl_bmodel_litcmd_first && cmd < gl_bmodel_litcmd_first + gl_bmodel_litcmd_count)
		return (uint32_t) (culled + cmd - gl_bmodel_litcmd_first) | BMODEL_VIEWCMD;
	return (uint32_t) cmd;
}

/*
=============
R_AddBModelCall
=============
*/
static void R_AddBModelCall (int index, int first_instance, int num_instances, texture_t *t, qboolean zfix, entity_t *ent) // QVR: ent, the batch's first (retro textures)
{
	bmodel_gpu_call_t			*call;
	const bmodel_callcache_t	*cc = R_BModelCallCache (t); // QVR: piececost: a texture's maps once a view
	const bool					arrays = cc->inarrays && bplan.batches[bplan.numbatches - 1].list == BL_OPAQUE;

	SDL_assert (num_instances > 0 && num_instances <= MAX_BMODEL_INSTANCES);

	if (!gl_zfix.value || map_checks.value)
		zfix = 0;
	if (bplan.relief && (cc->extmat[3] > 0.f) != (bplan.relief == 1)) // QVR: the depth write's split (R_PlanSolid): extmat[3] the relief's height (the shader's in_pdepth: 0 none)
		return;

	bplan.calls = (bmodel_gpu_call_t *) R_PlanRoom (bplan.calls, &bplan.maxcalls, bplan.numcalls + 1, sizeof (bplan.calls[0]));
	bplan.remaps = (bmodel_gpu_call_remap_t *) R_PlanRoom (bplan.remaps, &bplan.maxremaps, bplan.numcalls + 1, sizeof (bplan.remaps[0]));

	bplan.places = (bmodel_place_t *) R_PlanRoom (bplan.places, &bplan.maxplaces, bplan.numcalls + 1, sizeof (bplan.places[0]));

	call = &bplan.calls[bplan.numcalls];
	memset (call, 0, sizeof (*call));
	call->flags = (zfix != 0) | ((r_fullbright_cheatsafe != false) << 2) | cc->flags;
	if (t && TEXTYPE_ISLIQUID (t->type)) // QVR: the liquid's kind for its look (LiquidKind)
	{
		call->flags |= (t->type - TEXTYPE_FIRSTLIQUID + 1) << 3;
		if (t->type != TEXTYPE_TELE)
		{
			const int look = t->type == TEXTYPE_LAVA ? 1 : t->type == TEXTYPE_SLIME ? 2 : 0;
			bplan.foam |= r_framedata.foam[look][0] > 0.f;
			bplan.refract |= t->type != TEXTYPE_LAVA;
		}
	}
	call->wateralpha = t ? R_WaterAlphaForTextureType (t->type) : 1.f;
	call->tex = arrays ? cc->arrays[0] : cc->tex;
	call->fullbright = arrays ? cc->arrays[1] : cc->fullbright;
	// QVR: the call's normal and specular maps, clamp, detail and retro
	call->normalmap = arrays ? cc->arrays[2] : cc->normalmap;
	call->specularmap = arrays ? cc->arrays[3] : cc->specularmap;
	call->layer = arrays ? (uint32_t) cc->layer : 0;
	call->baseinstance = (uint32_t) first_instance;
	if (t)
		memcpy (call->uvclamp, t->uvclamp, sizeof (call->uvclamp));
	memcpy (call->detail, cc->detail, sizeof (call->detail)); // (VR_DetailCall, cached)
	memcpy (call->extmat, cc->extmat, sizeof (call->extmat));
	R_BModelCallRetro (cc, ent, cc->plain ? NULL : t, call->retro);
	memcpy (call->puddle, cc->puddle, sizeof (call->puddle));

	bplan.remaps[bplan.numcalls].src_call = R_ViewCommand (index);
	bplan.remaps[bplan.numcalls].instance_data = (uint32_t) first_instance * MAX_BMODEL_INSTANCES + (uint32_t) (num_instances - 1);
	bplan.places[bplan.numcalls] = (bmodel_place_t) {index, num_instances, arrays};
	bplan.numcalls++;
}

const char *R_WorldSolidProgramName (void);
#include "vr/iw/r_world_fragments.c" // QVR: vr_world_fragments, a debug tool (Debug > Profiling and Memory) (moved out as it was)

/*
=============
R_ChooseBModelProgram
=============
*/
// QVR: was R_ChooseBModelProgram (oit, alphatest)'s head: its dither, shared
static int R_WorldDither (void)
{
	extern cvar_t r_softemu_lightmap_banding;

	switch (softemu)
	{
	case SOFTEMU_BANDED:
		return r_softemu_lightmap_banding.value != 0.f ? 2 : 1; // QVR: was glprogs.world[oit][2 or 1][alphatest]: the dither alone

	case SOFTEMU_COARSE:
		return r_softemu_lightmap_banding.value > 0.f ? 2 : 1; // QVR: was glprogs.world[oit][2 or 1][alphatest]: the dither alone

	default:
		return r_softemu_lightmap_banding.value > 0.f ? 2 : 0;
	}
}


static uint16_t r_world_solid_program; // QVR: qworld, the opaque world's last program (R_WorldSolidProgramName)

static uint16_t R_ChooseBModelProgram (bool oit, bool alphatest, bool pdo)
{
	const int	dither = R_WorldDither ();
	const bool	unlit = !oit && bplan.groups != GROUPS_ONLY && R_WorldSplitForms () && VR_WorldUnlit ();
	if (!alphatest && r_framedata.decalclock[3] > 0.5f) // QVR: the decals with retro textures (VR_DecalsFrame: their set)
	{
		if (!pdo && unlit && VR_WorldUnlitDecalTwin ()) // QVR: qworld, still unlit
			return QVK_WORLD_UNLIT_DECAL_RETRO_AT (dither, 0);
		return pdo && !oit ? QVK_WORLD_PDO_DECAL_RETRO_AT (dither, 0) : QVK_WORLD_DECAL_RETRO_AT (oit, dither, 0);
	}
	if (pdo && !oit && !alphatest) // QVR: the opaque world writing its parallax hits' depth (vr_parallax_depth_write)
		return QVK_WORLD_PDO_AT (dither, 0);
	if (alphatest && VR_TreeBoughsLive ()) // QVR: a tree's bough pushed, cut or burnt (vr/vr_treeboughs.cpp)
		return QVK_WORLD_BOUGHS_AT (oit, dither, unlit, 0);
	if (unlit)
		return QVK_WORLD_UNLIT_AT (dither, alphatest, 0);
	return QVK_WORLD_AT (oit, dither, alphatest, 0);
}

const char *R_WorldSolidProgramName (void) // QVR: qworld, which of the opaque world's programs drew last
{
	const int dither = R_WorldDither ();
	const uint16_t p = r_world_solid_program;
	if (!p)
		return "none yet";
	if (p == QVK_WORLD_UNLIT_DECAL_RETRO_AT (dither, 0))
		return r_litreuse.marksplit ? "world unlit decal retro, the unmarked faces without the marks' code" : "world unlit decal retro";
	if (p == QVK_WORLD_UNLIT_AT (dither, QVK_WORLD_UNLIT_MODE_SOLID, 0))
		return r_litreuse.marksplit ? "world unlit, the unmarked faces without the marks' code" : "world unlit";
	if (p == QVK_WORLD_DECAL_RETRO_AT (0, dither, 0))
		return "world decal retro (lit)";
	if (p == QVK_WORLD_PDO_DECAL_RETRO_AT (dither, 0))
		return "world pdo decal retro (lit)";
	if (p == QVK_WORLD_PDO_AT (dither, 0))
		return "world pdo";
	return "world (lit)";
}

typedef enum {
	BP_SOLID,
	BP_ALPHATEST,
	BP_SKY,
	BP_SHOWTRIS,
} brushpass_t;

// QVR: the batches
/*
=============
R_BModelState, R_BeginBatch, R_EndBatch -- QVR

A batch: the calls added between the two, drawn at once with one state. One without a call is none.
=============
*/
static qvk_state R_BModelState (uint16_t program, qvk_vertex vertex, bool translucent)
{
	return (qvk_state) {
		.program = program,
		.vertex = vertex,
		.blend = translucent ? QVK_BLEND_ALPHA : QVK_BLEND_NONE,
		.cull = QVK_CULL_BACK,
		.z = translucent ? QVK_Z_TEST : QVK_Z_WRITE,
	};
}

static bmodel_batch_t *R_BeginBatch (bmodel_list_t list, qvk_state state)
{
	bmodel_batch_t *b;
	bplan.batches = (bmodel_batch_t *) R_PlanRoom (bplan.batches, &bplan.maxbatches, bplan.numbatches + 1, sizeof (bplan.batches[0]));
	b = &bplan.batches[bplan.numbatches++];
	memset (b, 0, sizeof (*b));
	b->state = state;
	b->list = (uint8_t) list;
	b->first = bplan.numcalls;
	return b;
}

static bmodel_batch_t *R_EndBatch (bmodel_batch_t *b)
{
	b->count = bplan.numcalls - b->first;
	if (b->count > 0)
		return b;
	bplan.numbatches--;
	return NULL;
}

#include "vr/iw/r_world_solidsplit.c" // QVR: the opaque world's draws split (R_PlanParts, R_PlanSolid) (moved out as it was)

/*
=============
R_AddBModelPassCalls

The calls of a pass over the entities from..to of the plan, in their order.
=============
*/
static void R_AddBModelPassCalls (int from, int to, textype_t texbegin, textype_t texend, brushpass_t pass)
{
	entity_t **ents = bplan.ents;
	int i, j;
	const int offbuttons = pass != BP_SHOWTRIS && VR_OffButtons (); // QVR: (hubmode: a button that can't be used, its embers out: vr/vr_hubmark.cpp)

	for (i = from; i < to; /**/)
	{
		const int first = i;
		entity_t *e = ents[i++];
		qmodel_t *model = e->model;
		qboolean isworld = (e == &cl_entities[0]);
		qboolean isstatic = PTR_IN_RANGE (e, cl_static_entities, cl_static_entities + MAX_STATIC_ENTITIES);
		qboolean isdecal = isstatic && pass == BP_ALPHATEST; // QVR: Ironwail (Andrei Drexler, its issue 584): only a static entity's alpha-tested surfaces (decals) go without the push
		qboolean zfix = !isworld && !isdecal; // QVR: was !isworld && !isstatic (Ironwail, issue 584)
		int frame = isworld ? 0 : e->frame;
		int numtex = model->texofs[texend] - model->texofs[texbegin];
		int numinst = bmodel_portal_counts[first];
		const int baseinst = bmodel_first_instance[first];

		if (!numtex || !numinst)
			continue;
		for (; i < to && ents[i]->model == model && !ents[i]->frame == !frame && bmodel_portal_counts[i] && numinst + bmodel_portal_counts[i] <= MAX_BMODEL_INSTANCES; i++) // QVR: one frame a batch (a pressed button's alternate textures: docs/vr-port/archive/ROUND21.md)
			numinst += bmodel_portal_counts[i];

		if (bplan.groups != GROUPS_ALL && (bplan.groups == GROUPS_ONLY) != !!VR_IsBrushGroup (e)) // QVR
			continue;
		texture_t *off = offbuttons && !isworld ? VR_OffButtonTexture (e) : NULL; // (hubmode)
		// its part of a split (bplan.part): by a mark on it, else by the lights
		if (bplan.part && !isworld)
		{
			const int part = r_litreuse.marksplit ? R_BModelMarkPart (model, baseinst, numinst) : 1 + r_world_litbmodels;
			if (bplan.part != part)
				continue;
		}

		for (j = model->texofs[texbegin]; j < model->texofs[texend]; j++)
		{
			texture_t *t = model->textures[model->usedtextures[j]];
			// QVR: split by surface (C4v): its lit command too, or alone
			if (isworld && (r_world_litsplit >= 0 || r_litreuse.marksplit) && j < gl_bmodel_litcmd_count)
			{
				const int need = r_world_litskip ? r_world_littex[j] : 1;
				if (bplan.part <= 1)
					R_AddBModelCall (model->firstcmd + j, baseinst, numinst, pass != BP_SHOWTRIS ? R_TextureAnimation (t, frame) : 0, zfix, e);
				if (need && (!bplan.part || bplan.part == 1 + need)) // (C4w: a lit command no sphere can fill: not drawn)
					R_AddBModelCall (gl_bmodel_litcmd_first + j, baseinst, numinst, pass != BP_SHOWTRIS ? R_TextureAnimation (t, frame) : 0, zfix, e);
				continue;
			}
			if (isworld && bplan.part > 1) // QVR: not in this part
				continue;
			R_AddBModelCall (model->firstcmd + j, baseinst, numinst, pass != BP_SHOWTRIS ? (off && t->anim_total ? off : R_TextureAnimation (t, frame)) : 0, zfix, e);
		}
	}
} // QVR: R_AddBModelPassCalls

/*
=============
R_EntHasWater
=============
*/
static qboolean R_EntHasWater (entity_t *ent, qboolean translucent)
{
	int i;
	for (i = TEXTYPE_FIRSTLIQUID; i < TEXTYPE_LASTLIQUID+1; i++)
	{
		int numtex = ent->model->texofs[i+1] - ent->model->texofs[i];
		if (i == TEXTYPE_TELE && VR_PortalHideTeleport ()) // QVR: only the entrance overlays stars (views within views: theirs too)
			continue;
		if (numtex && (R_WaterAlphaForEntityTextureType (ent, (textype_t)i) < 1.f) == translucent)
			return true;
	}
	return false;
}

/*
=============
R_PlanWater

The liquids of the entities up to `count`, the opaque ones or the translucent.
=============
*/
#include "vr/iw/r_world_liquidmesh.c" // QVR: the liquids' wave mesh (R_PlanLiquidMesh: vr/vr_water.cpp) (moved out as it was)

static void R_PlanWater (r_view_t *v, int count, qboolean translucent)
{
	entity_t **ents = bplan.ents;
	const bool litwater = cl.worldmodel->haslitwater && r_litwater.value;
	const int dither = litwater ? q_max (0, (int)softemu - 1) : softemu == SOFTEMU_COARSE;
	const uint16_t program = litwater ? QVK_WORLD_AT (0, dither, QVK_WORLD_MODE_WATER, 0) : QVK_WATER_AT (0, dither);
	const uint16_t oit = litwater ? QVK_WORLD_AT (1, dither, QVK_WORLD_MODE_WATER, 0) : QVK_WATER_AT (1, dither);
	const qvk_state state = R_BModelState (program, QVK_V_WORLD_WIND, translucent); // QVR: swell pin and teleporter surface centre
	const bmodel_list_t list = translucent ? BL_TRANSLUCENT : BL_WATER;
	bmodel_batch_t *b = R_BeginBatch (list, state);
	qboolean meshinst = false; // QVR: the world's liquids drawn from the geometric waves' mesh (vr/vr_water.cpp)
	int i, j;

	bplan.foam = bplan.refract = false;
	b->oit = translucent ? oit : 0;

	for (i = 0; i < count; /**/)
	{
		const int first = i;
		entity_t *e = ents[i++];
		qmodel_t *model = e->model;
		qboolean isworld = (e == &cl_entities[0]);
		int frame = isworld ? 0 : e->frame;
		int numinst = 1;

		if (!bmodel_portal_counts[first] || !R_EntHasWater (e, translucent))
			continue;

		// QVR: one instance an entity here (no teleporter copies: a copy behind one ends the batch), one frame a batch
		if (bmodel_portal_counts[first] == 1)
			for (; i < count && ents[i]->model == model && !ents[i]->frame == !frame && bmodel_portal_counts[i] == 1 && R_EntHasWater (ents[i], translucent) && numinst < MAX_BMODEL_INSTANCES; i++)
				numinst++;

		if (isworld && VR_WaterMeshActive ()) // QVR: pools use the wave mesh; teleport surfaces always use their BSP vertices
			meshinst = true;

		for (j = model->texofs[TEXTYPE_FIRSTLIQUID]; j < model->texofs[TEXTYPE_LASTLIQUID+1]; j++)
		{
			texture_t *t = model->textures[model->usedtextures[j]];
			// QVR: the wave mesh's pools and hidden teleporters skipped (vr/vr_water.cpp, vr_portals.cpp)
			if ((isworld && VR_WaterMeshActive () && t->type != TEXTYPE_TELE) ||
				(t->type == TEXTYPE_TELE && VR_PortalHideTeleport ()))
				continue;
			if ((R_WaterAlphaForEntityTextureType (e, t->type) < 1.f) != translucent)
				continue;
			R_AddBModelCall (model->firstcmd + j, bmodel_first_instance[first], numinst, R_TextureAnimation (t, frame), !isworld, e); // QVR: was ..., !isworld): the entity (its retro set)
		}
	}
	R_EndBatch (b);

	if (meshinst) // QVR
		R_PlanLiquidMesh (list, state, translucent ? oit : 0, translucent);

	// The two draws read different distances. A visible pool needs the copy only if it refracts.
	if (!v->direct && v->kind != R_VIEW_PORTAL)
	{
		if (translucent)
		{
			v->wants_opaque = bplan.refract && r_framedata.water[2] > 0.f && R_GetEffectiveAlphaMode () == ALPHAMODE_OIT;
			v->wants_distances |= bplan.foam || v->wants_opaque;
		}
		else
			v->wants_foam = bplan.foam;
	}
}

/*
=============
R_GetBModelAlphaPasses
=============
*/
static uint32_t R_GetBModelAlphaPasses (const entity_t *ent)
{
	const qmodel_t *mod = ent->model;
	uint32_t mask = 0;

	if (mod->texofs[TEXTYPE_CUTOUT] != mod->texofs[TEXTYPE_DEFAULT])
		mask |= (1 << BP_SOLID);
	if (mod->texofs[TEXTYPE_SKY] != mod->texofs[TEXTYPE_CUTOUT])
		mask |= (1 << BP_ALPHATEST);

	return mask;
}

/*
=============
R_CanMergeBModelAlphaPasses
=============
*/
static qboolean R_CanMergeBModelAlphaPasses (uint32_t mask_a, uint32_t mask_b)
{
	COMPILE_TIME_ASSERT (check_bit_0, BP_SOLID == 0);
	COMPILE_TIME_ASSERT (check_bit_1, BP_ALPHATEST == 1);

	enum
	{
		#define ALLOW_MERGE(a, b) (1 << ((a)|((b)<<2)))

		MERGE_LUT =
			ALLOW_MERGE (0, 0) |
			ALLOW_MERGE (0, 1) |
			ALLOW_MERGE (0, 2) |
			ALLOW_MERGE (0, 3) |

			ALLOW_MERGE (1, 0) |
			ALLOW_MERGE (1, 1) |
			ALLOW_MERGE (1, 2) |
			ALLOW_MERGE (1, 3) |

			ALLOW_MERGE (2, 0) |
			ALLOW_MERGE (2, 2) |

			ALLOW_MERGE (3, 0) |
			ALLOW_MERGE (3, 2)
		,

		#undef ALLOW_MERGE
	};

	return (MERGE_LUT & (1 << (mask_a | (mask_b << 2)))) != 0;
}

/*
=============
R_PlanTranslucent

The translucent brush models, from..to: into the OIT targets every solid texture, then every fence; without OIT the entities
in their order, as many at once as that allows.
=============
*/
static void R_PlanTranslucent (int from, int to, bool sorted)
{
	entity_t **ents = bplan.ents;
	int i, j;

	if (from == to)
		return;
	if (!sorted)
	{
		R_PlanTranslucentPass (from, to, BP_SOLID);
		R_PlanTranslucentPass (from, to, BP_ALPHATEST);
		return;
	}
	for (i = from; i < to; /**/)
	{
		uint32_t mask = R_GetBModelAlphaPasses (ents[i]);
		if (!mask)
		{
			i++;
			continue;
		}
		for (j = i + 1; j < to; j++)
		{
			uint32_t nextmask = R_GetBModelAlphaPasses (ents[j]);
			if (!R_CanMergeBModelAlphaPasses (mask, nextmask))
				break;
			mask |= nextmask;
		}
		if (mask & (1 << BP_SOLID))
			R_PlanTranslucentPass (i, j, BP_SOLID);
		if (mask & (1 << BP_ALPHATEST))
			R_PlanTranslucentPass (i, j, BP_ALPHATEST);
		i = j;
	}
}

/*
=============
R_PlanOpaque -- QVR

A headset's depth pre-pass (only the parallax's own depths ask for one there) leaves the carved world's groups out: their
shading writes the same depth, and in a destroyed map the pre-pass of all their pieces cost a Quest 3 most of its frame.
The two then have different calls: a plan of its own for the pre-pass.
=============
*/
static void R_PlanOpaque (int count)
{
	const bool tiler = qvk_device ()->tiler;
	bool groups = false;
	int i;

	bplan.prepass = !tiler || r_framedata.parallax2[3] > 0.f;
	for (i = 0; tiler && bplan.prepass && !groups && i < count; i++)
		groups = VR_IsBrushGroup (bplan.ents[i]);
	if (groups)
	{
		bplan.groups = GROUPS_SKIP;
		R_PlanSolid (count);
		bplan.groups = GROUPS_ALL;
		for (i = 0; i < bplan.numbatches; i++)
			bplan.batches[i].noshade = true;
		bplan.prepass = false;
		R_PlanSolid (count);
		bplan.prepass = true;
	}
	else
		R_PlanSolid (count);
	R_PlanFences (count);
}

/*
=============
R_PlanSimple -- QVR

Batches whose hook or caller knows their program (the sky's) or that need no other (r_showtris).
=============
*/
static void R_PlanSimple (int count, bmodel_list_t list, qvk_state state, textype_t texbegin, textype_t texend, brushpass_t pass)
{
	bmodel_batch_t *b = R_BeginBatch (list, state);
	R_AddBModelPassCalls (0, count, texbegin, texend, pass);
	R_EndBatch (b);
}

#include "vr/iw/r_world_arrays.c" // QVR: the textures' arrays: the calls merged, their draws (vr/vr_worldarrays.cpp)

/*
=============
R_DispatchPlan -- QVR

The plan onto the GPU, before the view's passes: its instances, calls and commands, the view's cull, and the gather that
gives each call the command it draws.
=============
*/
void R_ReserveWorldViews (int count)
{
	if (bcull.frame != qvk_frame_number ())
	{
		bcull.frame = qvk_frame_number ();
		bcull.views = 0;
	}
	R_WorldIndexRegions (bcull.views + count);
}

static void R_DispatchPlan (r_view_t *v)
{
	qvk_cmd *c = qvk_stream_cmd (QVK_BEFORE);
	qvr_index_region_t region;

	region = R_WorldIndexRegion (bcull.views++);
	bplan.indexbytes = (region.first + region.size) * (uint32_t) sizeof (uint32_t);

	bplan.instancebuf = qvk_upload (bmodel_instances, (uint32_t) (bplan.numinstances * sizeof (bmodel_instances[0])));
	bplan.callbuf = qvk_upload (bplan.calls, (uint32_t) (bplan.numcalls * sizeof (bplan.calls[0])));
	if (bplan.nummeshcmds)
		bplan.meshcmdbuf = qvk_upload (bplan.meshcmds, (uint32_t) (bplan.nummeshcmds * sizeof (bplan.meshcmds[0])));
	bplan.cmdbuf = qvk_gpu_space ((uint32_t) (bplan.numcalls * sizeof (bmodel_draw_indirect_t)));
	bplan.viewcmds = qvk_gpu_space ((uint32_t) (q_max (R_CulledCommands () + gl_bmodel_litcmd_count, 1) * sizeof (bmodel_draw_indirect_t)));

	VR_ProfileWorkBegin (c, "world culling");
	qvk_label_begin (c, "world cull");
	R_CullWorld (v, c, bplan.viewcmds, &region);
	{
		const qvk_bind bufs[] = {
			{4, bplan.viewcmds},
			{5, qvk_all (gl_bmodel_indirect_buffer)},
			{6, bplan.cmdbuf},
			{7, qvk_upload (bplan.remaps, (uint32_t) (bplan.numcalls * sizeof (bplan.remaps[0])))},
		};
		qvk_dispatch (c, &(qvk_dispatch_desc) {.program = QVK_GATHER_INDIRECT, .storage = bufs, .numstorage = countof (bufs), .x = (uint32_t) (bplan.numcalls + 63) / 64, .y = 1, .z = 1});
	}
	R_DispatchMerges (c);
	qvk_label_end (c);
	VR_ProfileWorkEnd (c);
	R_WorldCulledView (); // QVR: (vr_world_culled)
}

void R_GetEntityBounds (const entity_t *e, vec3_t mins, vec3_t maxs); // QVR: (gl_rmain.c)
// QVR: the brush models in sight, without those wholly behind the world's walls (vr/vr_occlusion.cpp).
static int R_BrushModelsShown (const r_view_t *v, qboolean translucent, entity_t **shown)
{
	int			i, count, n = 0;
	entity_t	**ents = R_GetVisEntities (mod_brush, translucent, &count);
	for (i = 0; i < count; i++)
	{
		vec3_t mins, maxs;
		if ((i || translucent || !r_drawworld.value) && !R_BModelPortalSplit (ents[i])) // (the first is the world itself)
		{
			R_GetEntityBounds (ents[i], mins, maxs);
			if (VR_Occluded (v, ents[i], mins, maxs, ents[i]->model->nummodelsurfaces * 2))
				continue;
		}
		shown[n++] = ents[i];
	}
	return n;
}

/*
=============
R_PlanWorld -- QVR
=============
*/
static bool R_PlanWorld (r_view_t *v)
{
	const qboolean	oit = R_GetEffectiveAlphaMode () == ALPHAMODE_OIT;
	int				translucent;

	v->set.image[QVK_VI_LIGHTMAP] = TexMgr_Use (r_fullbright_cheatsafe ? greytexture : lightmap_texture);
	v->set.image[QVK_VI_LIGHTDIRS] = lux_texture ? TexMgr_Use (lux_texture) : 0; // QVR: the light's directions (deluxemaps: LuxTex; read only with ShadowFlags 128)

	R_WorldFragmentsRead ();

	bplan.inarrays = VR_WorldArraysBegin () != 0;
	// QVR: same bits as the models for the shared lights. Each program masks
	// the word down to what its SPIR-V actually uses.
	bplan.settings = (uint32_t) VR_ShaderSettings () & ~QVK_SET_WORLD_CARVED;
	if (VR_GeomodBoxesCount () + VR_GeomodHolesWarm (cl.worldmodel, r_framecount) > 0) // (a map's first frame too: its pipelines before the first crater)
		bplan.settings |= QVK_SET_WORLD_CARVED;
	if (!v->motion.id && qvk_device ()->tiler)
		bplan.settings |= QVK_SET_NO_MOTION;
	++bmodel_callcache_gen;
	bplan.numcalls = bplan.numbatches = bplan.nummeshcmds = bplan.numinstances = 0;
	bplan.split = false;
	VR_ProfileBegin ("brush shown");
	bplan.numopaque = R_BrushModelsShown (v, false, bplan.shown);
	translucent = R_BrushModelsShown (v, true, bplan.shown + bplan.numopaque);
	VR_ProfileEnd ();
	bplan.ents = bplan.shown;
	bplan.numents = bplan.numopaque + translucent;
	if (!bplan.numents || !gl_bmodel_vbo.id)
		return false;

	VR_ProfileBegin ("brush plan");
	R_PlanInstances ();
	R_PlanOpaque (bplan.numopaque);
	R_PlanWater (v, bplan.numopaque, false); // only opaque entities can have opaque water
	R_PlanWater (v, bplan.numents, true); // all entities can have translucent water
	R_PlanTranslucent (bplan.numopaque, bplan.numents, !oit || v->direct);
	v->oit |= oit && bplan.numbatches && bplan.batches[bplan.numbatches - 1].list == BL_TRANSLUCENT;
	R_PlanSimple (bplan.numopaque, BL_SKY, R_BModelState (0, QVK_V_WORLD, false), TEXTYPE_SKY, (textype_t) (TEXTYPE_SKY + 1), BP_SKY);
	if (r_showtris.value > 0.f)
	{
		qvk_state state = R_BModelState (QVK_WORLD_AT (0, 0, QVK_WORLD_MODE_SOLID, 0), QVK_V_WORLD, false);
		state.flags = QVK_WIRE;
		state.offset = -3; // OFFSET_SHOWTRIS
		state.planes = 1 << 1;
		R_PlanSimple (bplan.numents, BL_SHOWTRIS, state, (textype_t) 0, TEXTYPE_COUNT, BP_SHOWTRIS);
	}
	VR_ProfileEnd ();

	if (!bplan.numcalls)
		return false;
	VR_ProfileBegin ("brush merges");
	R_PlanMerges ();
	VR_ProfileEnd ();
	VR_ProfileBegin ("world dispatch");
	R_DispatchPlan (v);
	VR_ProfileEnd ();
	return true;
}

// Include preparation and the depth pre-pass in the CPU cost, as when the brush models were prepared where they drew.
// R_World_Draw has its own scope in the pass walker. These three scopes never overlap.
bool R_World_Gather (r_view_t *v)
{
	bool draw;
	VR_ProfileBegin ("world+brush");
	draw = R_PlanWorld (v);
	VR_ProfileEnd ();
	return draw;
}

/*
=============
R_DrawBModelBatch -- QVR

A batch's calls in one multi-draw. `state`: the batch's own, or what the pass makes of it; `block`: the program's, FirstCall
its first word.
=============
*/
static void R_DrawBModelBatch (qvk_cmd *c, const bmodel_batch_t *b, const qvk_state *state, qvk_block_sky_cubemap block, uint32_t blocksize, qvk_zrange zrange)
{
	const uint32_t stride = sizeof (bmodel_draw_indirect_t);
	const qvk_bind bufs[] = {{1, bplan.callbuf}, {2, bplan.instancebuf}};
	qvk_draw_desc d = {
		.state = state,
		.block = &block,
		.blocksize = blocksize,
		.storage = bufs,
		.numstorage = countof (bufs),
		.vertices = {qvk_all (gl_bmodel_vbo)},
		.indices = {gl_bmodel_ibo, 0, bplan.indexbytes},
		.indexbytes = 4,
		.zrange = zrange,
		.numindirect = (uint32_t) (b->meshcmds ? b->meshcmds : b->count),
	};
	const qvk_range cmds = b->meshcmds ? bplan.meshcmdbuf : bplan.cmdbuf;
	COMPILE_TIME_ASSERT (first_call_first, offsetof (qvk_block_sky_cubemap, FirstCall) == 0 && offsetof (qvk_block_world, FirstCall) == 0);
	block.FirstCall = b->meshcmds ? ~b->first : b->first; // WATER_DRAW_ID: one material for the whole mesh batch
	d.indirect = (qvk_range) {cmds.buf, cmds.ofs + (uint32_t) (b->meshcmds ? b->firstcmd : b->first) * stride, d.numindirect * stride};
	if (b->meshcmds)
		VR_WaterMeshBuffers (&d.vertices[0], &d.indices);
	if (b->arrays)
	{
		R_DrawBatchArrays (c, b, &d, &block);
		return;
	}
	qvk_draw (c, &d);
}

static void R_DrawBModelList (qvk_cmd *c, const r_view_t *v, bmodel_list_t list, bool solid)
{
	int i;
	for (i = 0; i < bplan.numbatches; i++)
	{
		const bmodel_batch_t *b = &bplan.batches[i];
		qvk_state state = b->state;
		if (b->list != list || b->solid != solid || b->noshade)
			continue;
		// The pre-pass has its depth: a program that can discard and writes depth is tested late, and shades hidden pixels again
		// (up to a quarter more in Arcane Dimensions). Not so for the parallax's own depths, which are deeper than the pre-pass's.
		if (b->depth && b->depth != QVK_WORLD_DEPTH_PDO_AT (0))
			state.z = QVK_Z_TEST;
		if (list == BL_TRANSLUCENT && v->accum.id) // (the OIT targets are there: their pass is open)
		{
			state.program = b->oit;
			state.blend = QVK_BLEND_OIT;
			state.stencil = QVK_ST_MARK_OIT;
		}
		else if (list != BL_TRANSLUCENT && v->motion.id) // QVR: moving brush models' and the liquids' motion vectors (vr/vr_temporal.cpp)
			state.flags |= QVK_MOTION;
		qvk_constants (b->uncarved ? bplan.settings & ~QVK_SET_WORLD_CARVED : bplan.settings);
		R_DrawBModelBatch (c, b, &state, (qvk_block_sky_cubemap) {0}, sizeof (qvk_block_world), QVK_RANGE_FULL);
	}
	qvk_constants (0);
}

/*
=============
R_WorldPrepass_Draw, R_World_Draw, R_WaterOpaque_Draw, R_WaterTranslucent_Draw -- QVR
=============
*/
void R_WorldPrepass_Draw (qvk_cmd *c, const r_view_t *v)
{
	int i;
	(void) v;
	if (!bplan.numcalls || !bplan.prepass)
		return;
	VR_ProfileBegin ("world+brush");
	qvk_label_begin (c, "depth prepass");
	qvk_constants (bplan.settings);
	R_WorldFragmentsBegin (c, false); // QVR: (vr_world_fragments)
	for (i = 0; i < bplan.numbatches; i++)
	{
		const bmodel_batch_t *b = &bplan.batches[i];
		qvk_state state = b->state;
		if (b->list != BL_OPAQUE || !b->depth)
			continue;
		state.program = b->depth;
		state.flags = QVK_NO_COLOR;
		R_DrawBModelBatch (c, b, &state, (qvk_block_sky_cubemap) {0}, sizeof (qvk_block_world), QVK_RANGE_FULL);
	}
	qvk_constants (0);
	R_WorldFragmentsEnd (c, false);
	qvk_label_end (c);
	VR_ProfileEnd ();
}

void R_World_Draw (qvk_cmd *c, const r_view_t *v)
{
	qvk_label_begin (c, "world");
	R_WorldFragmentsBegin (c, true); // QVR: (vr_world_fragments)
	R_DrawBModelList (c, v, BL_OPAQUE, true);
	R_WorldFragmentsEnd (c, true);
	R_DrawBModelList (c, v, BL_OPAQUE, false); // the fences
	qvk_label_end (c);
}

void R_WaterOpaque_Draw (qvk_cmd *c, const r_view_t *v)
{
	R_DrawBModelList (c, v, BL_WATER, false);
}

void R_WaterTranslucent_Draw (qvk_cmd *c, const r_view_t *v)
{
	R_DrawBModelList (c, v, BL_TRANSLUCENT, false);
}

// Only open the sky hook if the view has sky faces. In particular, avoid drawing six stencil-tested sides indoors.
bool R_Sky_Gather (r_view_t *v)
{
	int i;
	(void) v;
	for (i = bplan.numbatches - 1; i >= 0; --i)
	{
		if (bplan.batches[i].list == BL_SKY)
			return true;
		if (bplan.batches[i].list != BL_SHOWTRIS)
			break;
	}
	return false;
}

/*
=============
R_DrawPlanned -- QVR

The sky's batches and r_showtris', drawn by whoever has the pass open. The entities are the ones that were planned.
=============
*/
static void R_DrawPlanned (bmodel_list_t list, uint16_t program, qvk_block_sky_cubemap block, uint32_t blocksize, qvk_zrange zrange)
{
	const r_view_t *v;
	qvk_cmd *c = R_OpenPass (&v);
	int i;
	if (!bplan.numcalls)
		return;
	for (i = 0; i < bplan.numbatches; i++)
	{
		const bmodel_batch_t *b = &bplan.batches[i];
		qvk_state state = b->state;
		if (b->list != list)
			continue;
		if (program)
			state.program = program;
		if (program == QVK_SKY_STENCIL)
		{
			state.stencil = QVK_ST_MARK_SKY;
			state.flags |= QVK_NO_COLOR;
		}
		R_DrawBModelBatch (c, b, &state, block, blocksize, zrange);
	}
}

/*
=============
R_DrawBrushModels_SkyLayers
=============
*/
void R_DrawBrushModels_SkyLayers (entity_t **ents, int count)
{
	(void) ents, (void) count;
	R_DrawPlanned (BL_SKY, QVK_SKY_LAYERS_AT (softemu == SOFTEMU_COARSE), (qvk_block_sky_cubemap) {0}, sizeof (qvk_block_sky_layers), QVK_RANGE_FULL);
}

/*
=============
R_DrawBrushModels_SkyCubemap
=============
*/
void R_DrawBrushModels_SkyCubemap (entity_t **ents, int count)
{
	(void) ents, (void) count;
	R_DrawPlanned (BL_SKY, QVK_SKY_CUBEMAP_AT (Sky_IsAnimated (), softemu == SOFTEMU_COARSE), (qvk_block_sky_cubemap) {.Skybox_ = TexMgr_Use (skybox->cubemap)}, sizeof (qvk_block_sky_cubemap), QVK_RANGE_FULL);
}

/*
=============
R_DrawBrushModels_SkyStencil
=============
*/
void R_DrawBrushModels_SkyStencil (entity_t **ents, int count)
{
	(void) ents, (void) count;
	R_DrawPlanned (BL_SKY, QVK_SKY_STENCIL, (qvk_block_sky_cubemap) {0}, sizeof (qvk_block_sky_stencil), QVK_RANGE_FULL);
}

/*
=============
R_DrawBrushModels_ShowTris
=============
*/
void R_DrawBrushModels_ShowTris (entity_t **ents, int count)
{
	(void) ents, (void) count;
	R_DrawPlanned (BL_SHOWTRIS, 0, (qvk_block_sky_cubemap) {0}, sizeof (qvk_block_world), r_showtris.value == 1.f ? QVK_RANGE_NEAR : QVK_RANGE_FULL);
}
// QVR END
