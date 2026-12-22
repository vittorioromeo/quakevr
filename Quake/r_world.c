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
#include "q_gl.h"
#include "vr/vr_retro.h"
#include "vr/vr_tracy.h" // QVR: profiling scopes (compiled out of normal builds)
#include "vr/vr_api_fs.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
// QVR END

extern cvar_t gl_fullbrights, r_oldskyleaf, r_showtris; //johnfitz
extern cvar_t gl_zfix; // QuakeSpasm z-fighting fix
extern cvar_t r_oit;

extern gltexture_t *lightmap_texture;
extern gltexture_t *lux_texture; // QVR: r_brush.c

extern GLuint gl_bmodel_vbo;
extern size_t gl_bmodel_vbo_size;
extern GLuint gl_bmodel_ibo;
extern size_t gl_bmodel_ibo_size;
extern GLuint gl_bmodel_indirect_buffer;
extern size_t gl_bmodel_indirect_buffer_size;
extern GLuint gl_bmodel_surf_buffer;
extern GLuint gl_bmodel_marksurf_buffer;
extern GLuint gl_bmodel_marksurf_buffer_size;
// QVR BEGIN: the bound path's world textures in arrays (r_brush.c)
extern GLuint gl_bmodel_vertcmd_buffer; // QVR: the bound path's world textures in arrays (r_brush.c)
extern int *gl_bmodel_cmdcap, gl_bmodel_numcmds; // QVR
extern bmodel_draw_indirect_t *gl_bmodel_cmds; // QVR: r_brush.c (qfov3)
extern int gl_bmodel_cmds_count, gl_bmodel_buildserial;
// QVR END

typedef struct gpumark_frame_s {
	vec4_t		frustum[4];
	vec3_t		vieworg;
	GLuint		oldskyleaf;
	GLuint		framecount;
	GLuint		padding[3];
	// QVR BEGIN: single-pass stereo: the other eye's origin; the ES profile's lit spheres (C4v)
	vec3_t		vieworg2;	// QVR: single-pass stereo: the other eye's (a surface either eye faces is kept); else vieworg
	GLuint		padding2;
	GLuint		litinfo[4];	// QVR: the ES profile's split by surface (C4v; QVR_LITSPLIT): the spheres, the first lit command, the textures split
	vec4_t		litspheres[QVR_WORLD_LIT_SPHERES];
	// QVR END
} gpumark_frame_t;

#include "vr/iw/r_world_litgrid.c" // QVR: the world's lit-surface split by the lights (the lit grid and leaves, C4v) (moved out as it was)
#include "world_hull.h" // QVR: common visibility query

// QVR BEGIN: single-pass stereo: both eyes' PVS; the view's PVS kept for the lights (C4u)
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
// QVR END

/*
===============
R_MarkVisSurfaces
===============
*/
static void R_DispatchMarkSurfaces (const byte* vis, const gpumark_frame_t *frame); // QVR: R_MarkVisSurfaces' dispatch split out (R_MarkSurfacesLate: the ES split's late marking)

static void R_MarkVisSurfaces (byte* vis)
{
	int			i;
	// QVR: was buf, ofs, vissize, nummark: R_DispatchMarkSurfaces' now
	gpumark_frame_t frame;

	memset (&frame, 0, sizeof (frame)); // QVR: (the split's part)
	for (i = 0; i < 4; i++)
	{
		frame.frustum[i][0] = frustum[i].normal[0];
		frame.frustum[i][1] = frustum[i].normal[1];
		frame.frustum[i][2] = frustum[i].normal[2];
		frame.frustum[i][3] = frustum[i].dist;
	}
	frame.vieworg[0] = r_refdef.vieworg[0];
	frame.vieworg[1] = r_refdef.vieworg[1];
	frame.vieworg[2] = r_refdef.vieworg[2];
	// QVR BEGIN: single-pass stereo: the other eye's origin
	VectorCopy (frame.vieworg, frame.vieworg2); // QVR
	if (VR_StereoSinglePhase () == 1)
		VR_StereoSingleEyeOrigin (1, frame.vieworg2);
	frame.padding2 = 0;
	// QVR END
	frame.oldskyleaf = r_oldskyleaf.value != 0.f;
	frame.framecount = r_framecount;

	// QVR BEGIN: the ES profile's split by surface: after R_PushDlights (R_MarkSurfacesLate)
	r_world_litsplit = -1; // QVR
	r_world_litskip = false;
	r_world_litbmodels = false;
	r_litreuse.marksplit = 0;
	if (gl_bmodel_litcmd_first >= 0) // QVR: the ES profile's split by surface: after R_PushDlights (R_MarkSurfacesLate)
	{
		r_markframe = frame;
		r_markpending = true;
		return;
	}
	R_DispatchMarkSurfaces (vis, &frame);
}

/*
===============
R_MarkSurfacesLate -- QVR

C4v: the world's cull under the ES profile, after R_PushDlights (vr_lighting.cpp VR_WorldLightsCheck: the lights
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
	r_markframe.litinfo[0] = (GLuint) q_max (r_world_litsplit, 0);
	r_world_litskip = r_world_litsplit >= 0 && R_WorldLitTextures (r_lightsvis, r_markframe.litspheres, r_world_litsplit); // QVR: C4w
	r_markframe.litinfo[1] = (GLuint) gl_bmodel_litcmd_first;
	r_markframe.litinfo[2] = (GLuint) gl_bmodel_litcmd_count;
	R_WorldMarkSplit (cl.worldmodel); // QVR: else the split by the marks
	VR_ProfileBegin ("mark surfaces"); // QVR: profile
	R_DispatchMarkSurfaces (r_lightsvis, &r_markframe);
	VR_ProfileEnd ();
}

static void R_DispatchMarkSurfaces (const byte* vis, const gpumark_frame_t *frame)
{
	GLuint		buf;
	GLbyte*		ofs;
	size_t		vissize = (cl.worldmodel->numleafs + 7) >> 3;
	size_t		nummark = gl_bmodel_marksurf_buffer_size / sizeof (bmodel_gpu_marksurf_t);
#ifdef QVR_TRACY
	size_t		i;
#endif

	GL_BeginGroup ("Mark surfaces");
	// QVR END

	COMPILE_TIME_ASSERT (vis_alignment_must_be_power_of_2, (VIS_ALIGN & (VIS_ALIGN - 1)) == 0);
	COMPILE_TIME_ASSERT (vis_alignment_must_be_multiple_of_uint, (VIS_ALIGN & 3) == 0);
	vissize = (vissize + VIS_ALIGN_MASK) & ~VIS_ALIGN_MASK; // round up
	vissize += r_litreuse.marksplit; // QVR: the marked faces' bits after it (R_WorldMarkSplit)

	GL_BeginGroup ("cs: clear indirect draws"); // QVR: (vr_gl_markers)
	GL_UseProgram (glprogs.clear_indirect);
	// QVR BEGIN: the ES profile's clear (QVR_LITSPLIT; the PC's with vr_gl_pc_forms 4)
	if (GL_WorldUnlitForms ()) // QVR: the ES profile's clear (QVR_LITSPLIT; the PC's with vr_gl_pc_forms 4): the whole buffer bound, the world's lit commands cleared too (C4v)
	{
		int litcount = r_world_litsplit >= 0 || r_litreuse.marksplit ? gl_bmodel_litcmd_count : 0;
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 1, gl_bmodel_indirect_buffer, 0, gl_bmodel_indirect_buffer_size);
		GL_Uniform1iFunc (0, R_CulledCommands ());
		GL_Uniform1iFunc (1, q_max (gl_bmodel_litcmd_first, 0));
		GL_Uniform1iFunc (2, litcount);
		GL_DispatchComputeFunc ((q_max (R_CulledCommands (), litcount) + 63) / 64, 1, 1);
	}
	else
	{
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 1, gl_bmodel_indirect_buffer, 0, cl.worldmodel->texofs[TEXTYPE_COUNT] * sizeof(bmodel_draw_indirect_t));
		GL_DispatchComputeFunc ((cl.worldmodel->texofs[TEXTYPE_COUNT] + 63) / 64, 1, 1);
	}
	// QVR END
	GL_MemoryBarrierFunc (GL_SHADER_STORAGE_BARRIER_BIT);
	GL_EndGroup (); // QVR

	GL_UseProgram (glprogs.cull_mark);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 2, gl_bmodel_ibo, 0, gl_bmodel_ibo_size);
	GL_Upload (GL_SHADER_STORAGE_BUFFER, vis, vissize, &buf, &ofs);
// QVR BEGIN: profile (the Tracy plot: the leaves this view's PVS holds)
#ifdef QVR_TRACY
	for (i = 0; i < (cl.worldmodel->numleafs + 7) >> 3; i++) // QVR: profile (the Tracy plot: the leaves this view's PVS holds)
		vr_profcounts.worldleaves += __builtin_popcount (vis[i]);
#endif
// QVR END
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 3, buf, (GLintptr)ofs, vissize);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 4, gl_bmodel_marksurf_buffer, 0, gl_bmodel_marksurf_buffer_size);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 5, gl_bmodel_surf_buffer, 0, cl.worldmodel->numsurfaces * sizeof(bmodel_gpu_surf_t));
	// QVR: was &frame, sizeof(frame): a pointer here (R_DispatchMarkSurfaces)
	GL_Upload (GL_UNIFORM_BUFFER, frame, sizeof(*frame), &buf, &ofs);
	GL_BindBufferRange (GL_UNIFORM_BUFFER, 1, buf, (GLintptr)ofs, sizeof(*frame));

	GL_BeginGroup ("cs: cull and mark world surfaces"); // QVR: (vr_gl_markers)
	GL_DispatchComputeFunc ((nummark + 63) / 64, 1, 1);
	GL_MemoryBarrierFunc (GL_COMMAND_BARRIER_BIT | GL_SHADER_STORAGE_BARRIER_BIT | GL_ELEMENT_ARRAY_BARRIER_BIT);
	// QVR BEGIN: vr_gl_probe (Debug > Profiling and Memory)
	GL_EndGroup (); // QVR

	VR_GLProbeBuffer ("world indirect commands", gl_bmodel_indirect_buffer, 0, // QVR: vr_gl_probe (Debug > Profiling and Memory)
		q_min ((size_t)cl.worldmodel->texofs[TEXTYPE_COUNT], (size_t)64) * sizeof(bmodel_draw_indirect_t));
	VR_GLProbeBuffer ("world indices", gl_bmodel_ibo, 0, q_min (gl_bmodel_ibo_size, (size_t)262144));
	VR_GLProbeBuffer ("world vertices", gl_bmodel_vbo, 0, q_min (gl_bmodel_vbo_size, (size_t)4096));
	// QVR END

	GL_EndGroup ();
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
	// QVR BEGIN: the carved world's boxes keep the PVS, opened through them (vr/vr_geomod_vis.cpp): a view in a crater
	// (its leaf the compiled world's solid) sees what the crater's open leaves see; a room the room behind a hole.
	if (r_novis.value)
		return Mod_NoVisPVS (cl.worldmodel);
	if (viewleaf->contents == CONTENTS_SOLID || viewleaf->contents == CONTENTS_SKY)
	{
		const byte *carved = VR_GeomodViewVis (NULL, origin, cl.worldmodel);
		return carved ? (byte *) carved : Mod_NoVisPVS (cl.worldmodel);
	}
	// QVR END
	else if (nearwaterportal)
	// QVR BEGIN: through a teleporter, round the destination, not the camera behind it
	{
		vec3_t pvsorigin;
		VectorCopy (origin, pvsorigin);
		VR_PortalPVSOrigin (pvsorigin); // QVR: through a teleporter, round the destination, not the camera behind it
		return SV_FatPVS (pvsorigin, cl.worldmodel);
	}
	// QVR END
	else
		// QVR BEGIN: single-pass stereo: what either eye's leaf sees
		return (byte *) VR_GeomodViewVis (Mod_LeafPVS (viewleaf, cl.worldmodel), origin, cl.worldmodel); // QVR: opened through the carved world's boxes (vr/vr_geomod_vis.cpp)
}

void R_MarkSurfaces (void)
{
	byte		*vis;

	vis = R_ChooseVis (r_viewleaf, r_origin);
	if (VR_StereoSinglePhase () == 1) // QVR: single-pass stereo: what either eye's leaf sees
	{
		vec3_t		other;
		mleaf_t		*otherleaf;
		VR_StereoSingleEyeOrigin (1, other);
		otherleaf = Mod_PointInLeaf (other, cl.worldmodel);
		if (otherleaf != r_viewleaf)
		{
			size_t i, size = (((cl.worldmodel->numleafs + 7) >> 3) + VIS_ALIGN_MASK) & ~VIS_ALIGN_MASK; // (as the vis buffers)
			byte *othervis;
			if (r_stereovissize < size)
			{
				free (r_stereovis);
				r_stereovis = (byte *) malloc (size);
				r_stereovissize = size;
			}
			memcpy (r_stereovis, vis, size);
			othervis = R_ChooseVis (otherleaf, other);
			for (i = 0; i < size; i++)
				r_stereovis[i] |= othervis[i];
			vis = r_stereovis;
		}
	}
		// QVR END

	r_visframecount++;

	VR_WaterMarkVis (vis); // QVR: the geometric waves' faces seen (vr/vr_water.cpp)
	R_MarkVisSurfaces (vis);
	R_AddStaticModels (vis);
	// QVR BEGIN: kept (the vis buffers are reused): a light lights no pixel of this view unless it reaches a leaf in it. Its
	// readers are the ES profile's (VR_WorldLightsCheck: the unlit world; R_MarkSurfacesLate: the split by surface):
	// not copied every view on the PC.
	if (glprogs.world_unlit[0][0] || gl_bmodel_litcmd_first >= 0)
	{
		size_t size = (((cl.worldmodel->numleafs + 7) >> 3) + VIS_ALIGN_MASK) & ~VIS_ALIGN_MASK; // (as the vis buffers)
		size_t room = size + R_WorldMarkBytes (cl.worldmodel); // (the marked faces' bits after it: R_WorldMarkSplit)
		if (r_lightsvissize < room)
		{
			free (r_lightsvis);
			r_lightsvis = (byte *) malloc (room);
			if (!r_lightsvis)
				Sys_Error ("R_MarkSurfaces: out of memory (the view's PVS, %d bytes)", (int) room);
			r_lightsvissize = room;
		}
		memcpy (r_lightsvis, vis, size);
	}
	// QVR END
}

/*
================
GL_WaterAlphaForEntityTextureType
 
Returns the water alpha to use for the entity and texture type combination.
================
*/
float GL_WaterAlphaForEntityTextureType (entity_t *ent, textype_t type)
{
	float entalpha;
	if (ent == NULL || ent->alpha == ENTALPHA_DEFAULT)
		entalpha = GL_WaterAlphaForTextureType(type);
	else
		entalpha = ENTALPHA_DECODE(ent->alpha);
	// QVR: a teleporter's surface fades (VR_TeleportOpacity)
	if (type == TEXTYPE_TELE)
		entalpha *= VR_TeleportOpacity ();
	return entalpha;
}

typedef struct bmodel_gpu_instance_s {
	float		world[12];	// world matrix (transposed mat4x3)
	float		alpha;
	float		padding[3];
	// QVR BEGIN: an instance's wounds, retro set, portal clip and last frame's matrix (temporal AA)
	float		wound[4];	// QVR: a held prop's blood (vr/vr_wounds.cpp: its box mask)
	float		woundbox[4];	// QVR: its box's centre, 1 / its largest side
	float		retro[4];	// QVR: retro textures (vr/vr_retro.h): its set (VR_RetroInstance)
	float		portalclip[4];
	float		prevworld[12];	// QVR: its matrix one frame ago (temporal AA's motion vectors: vr/vr_temporal.cpp)
	// QVR END
} bmodel_gpu_instance_t;

typedef struct bmodel_bindless_gpu_call_s {
	GLuint		flags;
	GLfloat		alpha;
	GLuint64	texture;
	GLuint64	fullbright;
	// QVR BEGIN: the call's VR maps and numbers (normal, specular, clamp, detail, retro)
	GLuint64	normalmap;	// QVR: vr_normalmaps
	GLuint64	specmap;	// QVR: an external pack's specular map (vr/vr_extmaps.cpp; CF_SPECMAP)
	GLuint64	padding;	// QVR: (uvclamp on 16 bytes, as std430 places it)
	GLfloat		uvclamp[4];	// QVR: texture_t's (parallax mapping)
	GLfloat		detail[4];	// QVR: its detail texture (vr/vr_detail.cpp)
	GLfloat		extmat[4];	// QVR: x/w generated normal/height multipliers; y/z external sheen/hardness
	GLfloat		retro[4];	// QVR: retro textures (VR_RetroCall): the texture's Quake size, its set
	GLfloat		puddle[4];	// QVR: the water's level on it, its place noise (VR_PuddleCall)
	// QVR END
} bmodel_bindless_gpu_call_t;

typedef struct bmodel_bound_gpu_call_s {
	GLuint		flags;
	GLfloat		alpha;
	GLint		baseinstance;
	// QVR BEGIN: its textures' layer in their arrays (vr/vr_worldarrays.cpp); its clamp, detail, retro
	GLint		layer;		// QVR: its textures' layer in their arrays (vr/vr_worldarrays.cpp)
	GLfloat		uvclamp[4];	// QVR: texture_t's (parallax mapping)
	GLfloat		detail[4];	// QVR: its detail texture (vr/vr_detail.cpp)
	GLfloat		extmat[4];	// QVR: x/w generated normal/height multipliers; y/z external sheen/hardness
	GLfloat		retro[4];	// QVR: retro textures (VR_RetroCall)
	GLfloat		puddle[4];	// QVR: the water's level on it, its place noise (VR_PuddleCall)
	// QVR END
} bmodel_bound_gpu_call_t;

typedef struct bmodel_gpu_call_remap_s {
	GLuint		src;
	GLuint		inst;
} bmodel_gpu_call_remap_t;

// QVR: a teleporter's split props drawn twice: their instance counts, the instances doubled
static unsigned char bmodel_portal_counts[MAX_VISEDICTS + 1];
static bmodel_gpu_instance_t		bmodel_instances[2 * MAX_VISEDICTS + 1]; // +1 for worldspawn
static union {
	struct {
		bmodel_bindless_gpu_call_t	params[MAX_BMODEL_DRAWS];
	} bindless;
	struct {
		bmodel_bound_gpu_call_t		params[MAX_BMODEL_DRAWS];
		// QVR BEGIN: and the normal and specular maps; the call's set, command and instances
		gltexture_t					*textures[MAX_BMODEL_DRAWS][4];	// QVR: and the normal and specular maps
		int							set[MAX_BMODEL_DRAWS];	// QVR: its textures' set in arrays (vr/vr_worldarrays.cpp; -1 none)
		int							cmd[MAX_BMODEL_DRAWS];	// QVR: its command (gl_bmodel_indirect_buffer's)
		int							numinst[MAX_BMODEL_DRAWS];	// QVR: its instances
		// QVR END
	} bound;
} bmodel_calls;
static bmodel_gpu_call_remap_t		bmodel_call_remap[MAX_BMODEL_DRAWS];
// QVR BEGIN: qfov3, a flush's draws without the gather (R_BModelCallsOnePass): each call's indirect command,
// in the cull's buffer (one instance) or in the commands made here for its instances (bmodel_onepass_cmds, uploaded)
static bmodel_draw_indirect_t		bmodel_onepass_cmds[MAX_BMODEL_DRAWS];
// seat-shared: the renderer's last flush, a debug count's (one GL context draws every seat)
static int							bmodel_onepass_why; // why the last flush gathered: 1 a call of many instances on a culled command, 2 on one past gl_bmodel_cmds (questnight)
static GLuint						bmodel_call_cmdbuf[MAX_BMODEL_DRAWS];
static size_t						bmodel_call_cmdofs[MAX_BMODEL_DRAWS];
// QVR END
static int							num_bmodel_calls;
static GLuint						bmodel_batch_program;
// QVR BEGIN: the depth write's split; C4v's split by surface; the arrays' merged groups
static int							bmodel_relief_filter; // QVR: R_AddBModelCall keeps 0 every call, 1 only those with parallax relief, 2 only those without (R_DrawSolidSplit)
// QVR: C4v, the split by surface (r_world_litsplit): R_AddBModelPassCalls adds 0 the world's commands and its lit ones,
// 1 the unlit part (the world's commands, the brush entities unless lit), 2 the lit part (the world's lit commands, the
// brush entities if lit); a flush's calls from bmodel_seg_first on (-1: none) drawn with bmodel_seg_program, one gather
static int							bmodel_lit_mode;
static int							bmodel_seg_first = -1;
static GLuint						bmodel_seg_program;
// QVR: the bound path's world textures in arrays (vr/vr_worldarrays.cpp): this batch may use them; each command's call
// in the flush's draws of many (CmdCall in the vertex shader) and the flush it was last taken in (one call a command)
static qboolean						bmodel_arrays_on;
static GLuint						*bmodel_cmd_call;
static unsigned					*bmodel_cmd_stamp;
static int							bmodel_cmd_count;
static unsigned					bmodel_flush_stamp;
typedef struct { GLuint cmd, groupfirst, base, group; } bmodel_merge_item_t;
static bmodel_merge_item_t			bmodel_merge_items[MAX_BMODEL_DRAWS];
static int							bmodel_group_key[MAX_BMODEL_DRAWS], bmodel_group_of[MAX_BMODEL_DRAWS];
static int							bmodel_group_first[MAX_BMODEL_DRAWS], bmodel_group_count[MAX_BMODEL_DRAWS];
static GLuint						bmodel_group_base[MAX_BMODEL_DRAWS];
static qboolean						bmodel_call_merged[MAX_BMODEL_DRAWS];
// QVR END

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
	// QVR BEGIN: the brush models' matrix shared (wounds, permanent decals); a teleporter's split props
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

static void R_InitBModelInstance (bmodel_gpu_instance_t *inst, entity_t *ent)
{
	float mat[16];

	inst->portalclip[0] = inst->portalclip[1] = inst->portalclip[2] = 0.f;
	inst->portalclip[3] = 1.f;
	R_BModelMatrix (ent, mat); // QVR: (shared with R_PaintBrushWounds)
	// QVR END

	MatrixTranspose4x3 (mat, inst->world);
	VR_TemporalBrushPrev (ent, inst->world, inst->prevworld); // QVR

	inst->alpha = ent->alpha == ENTALPHA_DEFAULT ? -1.f : ENTALPHA_DECODE (ent->alpha);
	memset (&inst->padding, 0, sizeof(inst->padding));
	// QVR BEGIN: the shader's glow, parallax, occlusion, retro and wounds
	inst->padding[0] = ent == &cl_entities[0] ? 0.f : VR_EntityGlow (ent); // QVR: the shader's glow
	inst->padding[1] = VR_ParallaxDepth (ent, mat, NULL, 1); // QVR: its parallax depth in units (vr_parallax)
	inst->padding[2] = ent == &cl_entities[0] ? 0.f : VR_BrushAOSelf (ent); // QVR: its own dynamic occlusion group (vr/vr_ao.cpp)
	VR_RetroInstance (ent, inst->retro); // QVR: retro textures (vr/vr_retro.cpp)
	inst->retro[3] = ent == &cl_entities[0] || VR_GeomodCarvedBModel (ent) ? 2.f : VR_IsRuntimeBrushModel (ent->model) ? 1.f : 0.f; // QVR: (a static brush entity carved as the world: 2 too, vr/vr_geomod.hpp "Static brush entities") the world and the boxes made in the game (vr/vr_brushes.cpp): their decals (vr/vr_decals.cpp, QVR_WORLD_FS_DECALS: over 0.5); the world's 2 marks its own faces (QVR_CF_WORLD_STATIC: the carved world's discard, vr/vr_geomod.cpp)
	if (ent == &cl_entities[0]) // QVR: a held prop's blood (vr/vr_wounds.cpp)
	{
		memset (inst->wound, 0, sizeof (inst->wound));
		memset (inst->woundbox, 0, sizeof (inst->woundbox));
	}
	else
		VR_BrushWound (ent, inst->wound, inst->woundbox);
	// QVR END
}

#include "vr/iw/r_world_bmodelwounds.c" // QVR: a held brush prop's wounds (R_BModelCentre, R_PaintBrushWounds) (moved out as it was)

/*
=============
R_ResetBModelCalls
=============
*/
static void R_PrewarmArrayTwins (void); // QVR: the arrays' twins prewarmed (below)
static void R_ResetBModelCalls (GLuint program)
{
	bmodel_batch_program = program;
	num_bmodel_calls = 0;
	// QVR BEGIN: the world's textures in arrays (made here: no call pending)
	bmodel_seg_first = -1; // QVR
	bmodel_arrays_on = false;
	if (!gl_bindless_able) // QVR: the world's textures in arrays (made here: no call pending)
	{
		int arrays = VR_WorldArraysBegin ();
		bmodel_arrays_on = arrays != 0;
		if (arrays == 2) // just made: their programs' twins compiled now, not in play
			R_PrewarmArrayTwins ();
	}
	// QVR END
}

#include "vr/iw/r_world_arrays.c" // QVR: the world's textures in arrays: the merges, pre-merges and arrays' draws (vr/vr_worldarrays.cpp); qfov3's one pass (moved out as it was)

/*
=============
R_FlushBModelCalls
=============
*/
static void R_FlushBModelCalls (void)
{
	GLuint	cmdbuf, buf;
	GLbyte	*ofs;
	size_t	dstcmdofs;
	// QVR BEGIN: the program's array twins (the world's textures in arrays: vr/vr_worldarrays.cpp)
	GLuint	twin = 0; // QVR: the program's array twin (the world's textures in arrays: vr/vr_worldarrays.cpp)
	GLuint	twin2 = 0; // QVR: the second program's (C4v)
	int		seg; // QVR: the second program's first call (num_bmodel_calls: none)
	qboolean depthonly = false, merging = false, onepass;
	// QVR END

	if (!num_bmodel_calls)
		return;
	// QVR BEGIN: the arrays' twin programs (C4v)
	seg = bmodel_seg_first >= 0 && bmodel_seg_first < num_bmodel_calls ? bmodel_seg_first : num_bmodel_calls;
	if (!gl_bindless_able && bmodel_arrays_on && GL_WorldArraysMergeProgram ()) // QVR
	{
		twin = GL_WorldArraysProgram (bmodel_batch_program, &depthonly);
		if (twin && seg < num_bmodel_calls)
		{
			qboolean depthonly2 = false;
			twin2 = GL_WorldArraysProgram (bmodel_seg_program, &depthonly2);
			if (!twin2 || depthonly2 != depthonly) // (no twin: every call bound)
				twin = twin2 = 0;
		}
	}
	// QVR END

	// QVR BEGIN: qfov3, no gather (no compute between the eye's draws)
	onepass = R_BModelCallsOnePass (); // QVR: qfov3, no gather (no compute between the eye's draws)
	VR_WorldArraysFlush (onepass ? 0 : bmodel_onepass_why ? bmodel_onepass_why : 3); // QVR: questnight, the gathers counted (vr_world_texarrays_report)
	if (onepass)
	{
		cmdbuf = 0;
		dstcmdofs = 0;
		if (twin) // (planned; merged by the dispatch before the clear when the plan is the last frame's, else alone)
		{
			R_MergeBModelCallsArrays (depthonly, false);
			R_UsePreMergedBModelCalls ();
		}
	}
	else
	{
	// QVR END
	GL_ReserveDeviceMemory (GL_DRAW_INDIRECT_BUFFER, sizeof (bmodel_draw_indirect_t) * num_bmodel_calls, &cmdbuf, &dstcmdofs);

	GL_BeginGroup ("cs: gather indirect draws"); // QVR: (vr_gl_markers)
	if (twin) // QVR: (its own bindings; the gather's are made after)
		merging = R_MergeBModelCallsArrays (depthonly, true);
	GL_UseProgram (glprogs.gather_indirect);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 5, gl_bmodel_indirect_buffer, 0, gl_bmodel_indirect_buffer_size);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 6, cmdbuf, dstcmdofs, sizeof (bmodel_draw_indirect_t) * num_bmodel_calls);
	GL_Upload (GL_SHADER_STORAGE_BUFFER, bmodel_call_remap, sizeof (bmodel_call_remap[0]) * num_bmodel_calls, &buf, &ofs);
	GL_BindBufferRange  (GL_SHADER_STORAGE_BUFFER, 7, buf, (GLintptr)ofs, sizeof (bmodel_call_remap[0]) * num_bmodel_calls);
	GL_DispatchComputeFunc ((num_bmodel_calls + 63) / 64, 1, 1);
	GL_MemoryBarrierFunc (GL_COMMAND_BARRIER_BIT | (merging ? GL_ELEMENT_ARRAY_BARRIER_BIT : 0)); // QVR: (the merge's indices)
	GL_EndGroup (); // QVR
	}

	GL_UseProgram (bmodel_batch_program);
	VR_RetroBind (QVR_RETRO_LUT_UNIT_WORLD); // QVR: the palette's table for retro textures (vr/vr_retro.cpp)
	GL_BindBuffer (GL_ELEMENT_ARRAY_BUFFER, gl_bmodel_ibo);
	GL_BindBuffer (GL_ARRAY_BUFFER, gl_bmodel_vbo);
	GL_BindBuffer (GL_DRAW_INDIRECT_BUFFER, cmdbuf);
	GL_VertexAttribPointerFunc (0, 3, GL_FLOAT, GL_FALSE, sizeof (glvert_t), (void *) offsetof (glvert_t, pos));
	GL_VertexAttribPointerFunc (1, 4, GL_FLOAT, GL_FALSE, sizeof (glvert_t), (void *) offsetof (glvert_t, st));
	GL_VertexAttribPointerFunc (2, 1, GL_FLOAT, GL_FALSE, sizeof (glvert_t), (void *) offsetof (glvert_t, lmofs));
	GL_VertexAttribIPointerFunc (3, 4, GL_UNSIGNED_BYTE, sizeof (glvert_t), (void *) offsetof (glvert_t, styles));
	GL_VertexAttribPointerFunc (4, 1, GL_FLOAT, GL_FALSE, sizeof (glvert_t), (void *) offsetof (glvert_t, swellpin));
	GL_VertexAttribPointerFunc (5, 3, GL_FLOAT, GL_FALSE, sizeof (glvert_t), (void *) offsetof (glvert_t, centre));
	GL_VertexAttribPointerFunc (6, 4, GL_FLOAT, GL_FALSE, sizeof (glvert_t), (void *) offsetof (glvert_t, grime)); // QVR: the permanent decals' layer (enabled while it is read: R_DrawBrushModels_Real)

	if (gl_bindless_able)
	{
		GL_Upload (GL_SHADER_STORAGE_BUFFER, bmodel_calls.bindless.params, sizeof (bmodel_calls.bindless.params[0]) * num_bmodel_calls, &buf, &ofs);
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 1, buf, (GLintptr)ofs, sizeof (bmodel_calls.bindless.params[0]) * num_bmodel_calls);
		// QVR BEGIN: the second program's (C4v)
		if (seg > 0)
			GL_MultiDrawElementsIndirectFunc (GL_TRIANGLES, GL_UNSIGNED_INT, (const void *)dstcmdofs, seg, sizeof (bmodel_draw_indirect_t));
		if (seg < num_bmodel_calls) // QVR: the second program's (C4v)
		{
			GL_UseProgram (bmodel_seg_program);
			if (seg > 0) // (gl_DrawID starts at 0 again: its calls' own numbers from there)
			{
				GL_Upload (GL_SHADER_STORAGE_BUFFER, &bmodel_calls.bindless.params[seg], sizeof (bmodel_calls.bindless.params[0]) * (num_bmodel_calls - seg), &buf, &ofs);
				GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 1, buf, (GLintptr)ofs, sizeof (bmodel_calls.bindless.params[0]) * (num_bmodel_calls - seg));
			}
			GL_MultiDrawElementsIndirectFunc (GL_TRIANGLES, GL_UNSIGNED_INT, (const void *)(dstcmdofs + seg * sizeof (bmodel_draw_indirect_t)), num_bmodel_calls - seg, sizeof (bmodel_draw_indirect_t));
		}
		// QVR END
	}
	else
	{
		int i, bound = 0;
		qboolean second = false; // QVR: the second program bound (C4v)

		GL_Upload (GL_SHADER_STORAGE_BUFFER, &bmodel_calls.bound.params, sizeof (bmodel_calls.bound.params[0]) * num_bmodel_calls, &buf, &ofs);
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 1, buf, (GLintptr)ofs, sizeof (bmodel_calls.bound.params[0]) * num_bmodel_calls);

		for (i = 0; i < num_bmodel_calls; i++)
		{
			// QVR BEGIN: drawn from the arrays (R_DrawBModelCallsArrays); the second program's
			if (twin && (depthonly || bmodel_calls.bound.set[i] >= 0)) // QVR: drawn from the arrays (R_DrawBModelCallsArrays)
				continue;
			if (i >= seg && !second) // QVR
			{
				GL_UseProgram (bmodel_seg_program);
				second = true;
			}
			bound++;
			// QVR END
			GL_Uniform1iFunc (0, i);
			GL_BindTextures (0, 2, bmodel_calls.bound.textures[i]);
			// QVR BEGIN: the normal and specular maps; vr_gl_probe; one pass's own command (qfov3)
			GL_Bind (GL_TEXTURE3, bmodel_calls.bound.textures[i][2]); // QVR: the normal map
			GL_Bind (GL_TEXTURE11, bmodel_calls.bound.textures[i][3]); // QVR: the specular map (SpecTex)
			VR_GLProbeState ("a world call"); // QVR: vr_gl_probe (Debug > Profiling and Memory)
			if (onepass) // QVR: the call's own command (qfov3)
			{
				GL_BindBuffer (GL_DRAW_INDIRECT_BUFFER, bmodel_call_cmdbuf[i]);
				GL_DrawElementsIndirectFunc (GL_TRIANGLES, GL_UNSIGNED_INT, (const byte *)bmodel_call_cmdofs[i]);
			}
			else
			// QVR END
			GL_DrawElementsIndirectFunc (GL_TRIANGLES, GL_UNSIGNED_INT, (const byte *)(dstcmdofs + i * sizeof (bmodel_draw_indirect_t)));
		}
		if (twin) // QVR
			R_DrawBModelCallsArrays (twin, twin2, depthonly, cmdbuf, dstcmdofs, bound);
	}

	num_bmodel_calls = 0;
	// QVR BEGIN: the second program's calls go on (an overflow's flush) with it alone (C4v)
	if (bmodel_seg_first >= 0) // QVR: the second program's calls go on (an overflow's flush) with it alone (C4v)
	{
		bmodel_batch_program = bmodel_seg_program;
		bmodel_seg_first = -1;
	}
	// QVR END
}

#include "vr/iw/r_world_calltextures.c" // QVR: C4v's segments (R_BModelCallsSegment); a call's maps (R_BModelTextures, R_BModelCallTextures) (moved out as it was)

// QVR BEGIN: piececost -- a texture's call data (its maps, external numbers, detail, whether retro leaves it plain) made
// once per R_DrawBrushModels_Real / R_DrawBrushModels_Water, not at each of its calls: the carved world's groups
// (vr_brushes.cpp) are one model each, so every group's textures were looked up again in every pass of every eye
// (depth pre-pass and shading, each split by relief: 4 a texture an eye). Direct-mapped by the texture's address;
// a generation, never reset (a new map's textures at old addresses are never taken for the old ones).
typedef struct
{
	const texture_t	*t;
	unsigned		gen;
	unsigned		extflags;
	gltexture_t		*tx, *fb, *nm, *spec;
	float			extmat[4];
	float			detail[4];
	float			puddle[4];
	int				retroplain; // VR_RetroTexturePlain: VR_RetroCall's set 0 for every entity
} bmodel_callcache_t;
#define BMODEL_CALLCACHE_SIZE 1024 // (a power of two; a group's model holds at most a few dozen textures)
// seat-shared: a draw's scratch, made again at each draw (one GL context draws every seat)
static bmodel_callcache_t	bmodel_callcache[BMODEL_CALLCACHE_SIZE];
// seat-shared: the draws' count (one GL context draws every seat)
static unsigned				bmodel_callcache_gen = 1;

static const bmodel_callcache_t *R_BModelCallCache (texture_t *t)
{
	bmodel_callcache_t *c = &bmodel_callcache[((uintptr_t)t >> 4) & (BMODEL_CALLCACHE_SIZE - 1)];
	if (c->gen != bmodel_callcache_gen || c->t != t)
	{
		c->t = t;
		c->gen = bmodel_callcache_gen;
		c->extflags = R_BModelTextures (t, &c->tx, &c->fb, &c->nm, &c->spec, c->extmat);
		VR_DetailCall (c->tx ? t : NULL, c->detail);
		VR_PuddleCall (TexMgr_PuddleLevels (c->nm), TexMgr_TweakOf (c->tx), c->puddle);
		c->extflags |= VR_GeomodCallLook (c->tx ? t : NULL, c->extmat); // carvetex: a carved inside's tuned look (QVR_CF_LOOK), its relief
		c->retroplain = VR_RetroTexturePlain (c->tx ? t : NULL);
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
// QVR END


/*
=============
R_AddBModelCall
=============
*/
static void R_AddBModelCall (int index, int first_instance, int num_instances, texture_t *t, qboolean zfix, entity_t *ent) // QVR: ent, the batch's first (retro textures)
{
	static const float noclamp[4] = {0.f, 0.f, 0.f, 0.f}; // QVR
	GLuint		flags;
	float		alpha;
	gltexture_t	*tx, *fb;
	// QVR BEGIN: an empty batch draws nothing (its remap's instance would underflow)
	gltexture_t	*nm, *spec; // QVR
	const float	*extmat; // QVR
	unsigned	extflags; // QVR
	const bmodel_callcache_t *cc; // QVR: piececost (R_BModelCallCache)

	SDL_assert (num_instances > 0);
	if (num_instances <= 0) // QVR: an empty batch draws nothing (its remap's instance would underflow)
		return;
	// QVR END

	if (num_bmodel_calls == MAX_BMODEL_DRAWS)
		R_FlushBModelCalls ();

	// QVR: was the texture's maps (tx, fb) chosen in R_BModelTextures (vr/iw/r_world_calltextures.c)
	if (!gl_zfix.value || map_checks.value)
		zfix = 0;

	// QVR BEGIN: the call's maps (R_BModelTextures); the depth write's split; the liquid's kind
	cc = R_BModelCallCache (t); // QVR: piececost: R_BModelTextures (shared with the arrays' making), once a texture a draw
	tx = cc->tx; fb = cc->fb; nm = cc->nm; spec = cc->spec; extmat = cc->extmat; extflags = cc->extflags;
	if (bmodel_relief_filter && (extmat[3] > 0.f) != (bmodel_relief_filter == 1)) // QVR: the depth write's split (R_DrawSolidSplit): extmat[3] the relief's height (the shader's in_pdepth: 0 none)
		return;
	flags = zfix | ((fb != NULL) << 1) | ((r_fullbright_cheatsafe != false) << 2) | extflags;
	if (t && TEXTYPE_ISLIQUID (t->type)) // QVR: the liquid's kind for its look (gl_shaders.h LiquidKind)
		flags |= (t->type - TEXTYPE_FIRSTLIQUID + 1) << 3;
	// QVR END
	alpha = t ? GL_WaterAlphaForTextureType (t->type) : 1.f;

	if (gl_bindless_able)
	{
		bmodel_bindless_gpu_call_t *call = &bmodel_calls.bindless.params[num_bmodel_calls];
		call->flags = flags;
		call->alpha = alpha;
		call->texture = tx ? tx->bindless_handle : greytexture->bindless_handle;
		call->fullbright = fb ? fb->bindless_handle : blacktexture->bindless_handle;
		// QVR BEGIN: the call's normal and specular maps, clamp, detail and retro (bindless)
		call->normalmap = nm->bindless_handle; // QVR
		call->specmap = (spec ? spec : whitetexture)->bindless_handle; // QVR
		call->padding = 0;
		memcpy (call->uvclamp, t ? t->uvclamp : noclamp, sizeof (call->uvclamp)); // QVR
		memcpy (call->detail, cc->detail, sizeof (call->detail)); // QVR: (VR_DetailCall, cached)
		memcpy (call->extmat, extmat, sizeof (call->extmat)); // QVR
		R_BModelCallRetro (cc, ent, tx ? t : NULL, call->retro); // QVR
		memcpy (call->puddle, cc->puddle, sizeof (call->puddle)); // QVR
		// QVR END
	}
	else
	{
		bmodel_bound_gpu_call_t *call = &bmodel_calls.bound.params[num_bmodel_calls];
		gltexture_t **textures = bmodel_calls.bound.textures[num_bmodel_calls];
		call->flags = flags;
		call->alpha = alpha;
		call->baseinstance = first_instance;
		// QVR: was call->padding = 0 (its place is the layer now)
		textures[0] = tx ? tx : greytexture;
		textures[1] = fb ? fb : blacktexture;
		// QVR BEGIN: the world's textures in arrays (vr/vr_worldarrays.cpp); the call's clamp, detail and retro
		textures[2] = nm; // QVR
		textures[3] = spec ? spec : whitetexture; // QVR
		call->layer = 0; // QVR: the world's textures in arrays (vr/vr_worldarrays.cpp)
		bmodel_calls.bound.set[num_bmodel_calls] = bmodel_arrays_on && tx && t ? VR_WorldArraysLookup (t, textures, &call->layer) : -1;
		bmodel_calls.bound.cmd[num_bmodel_calls] = index;
		bmodel_calls.bound.numinst[num_bmodel_calls] = num_instances;
		memcpy (call->uvclamp, t ? t->uvclamp : noclamp, sizeof (call->uvclamp)); // QVR
		memcpy (call->detail, cc->detail, sizeof (call->detail)); // QVR: (VR_DetailCall, cached)
		memcpy (call->extmat, extmat, sizeof (call->extmat)); // QVR
		R_BModelCallRetro (cc, ent, tx ? t : NULL, call->retro); // QVR
		memcpy (call->puddle, cc->puddle, sizeof (call->puddle)); // QVR
		// QVR END
	}

	// QVR: was SDL_assert (num_instances > 0): an empty batch returns above
	SDL_assert (num_instances <= MAX_BMODEL_INSTANCES);
	bmodel_call_remap[num_bmodel_calls].src = index;
	bmodel_call_remap[num_bmodel_calls].inst = first_instance * MAX_BMODEL_INSTANCES + (num_instances - 1);

	++num_bmodel_calls;
}

#include "vr/iw/r_world_fragments.c" // QVR: vr_world_fragments, a debug tool (Debug > Profiling and Memory) (moved out as it was)

/*
=============
R_ChooseBModelProgram
=============
*/
// QVR: was R_ChooseBModelProgram (oit, alphatest)'s head: its dither, shared (the prewarms, R_ChooseBModelProgramAny)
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
		// QVR BEGIN: the world's programs: the dither, the prewarms (decals' retro, arrays' twins), the pdo and unlit programs
		return r_softemu_lightmap_banding.value > 0.f ? 2 : 0;
	}
}

/*
=============
R_PrewarmDecalPrograms

QVR: the world's programs with the decals' retro textures' code, made in the map's load (vr/vr_decals.cpp prepare) when
the decals have a retro set: made by the first mark's frame instead, they were the first punch's hitch (8 ms on the main
thread; archive/ROUND22.md, "Gore hitches"). Once a session (kept until a video restart). Only the opaque world's (`pdo`: the
parallax's depth written, as R_DrawBrushModels_Real picks it): the translucent brush models' (non-pdo, OIT) are made
when first drawn with marks about, as before (1.6-1.7 s each here, uncached by the driver: too long for every load).
=============
*/
void R_PrewarmDecalPrograms (qboolean pdo)
{
	GL_WorldDecalRetroProgram (0, R_WorldDither (), pdo);
	if (pdo) // its plain twin too: the depth write's split draws the far and flat surfaces with it (R_DrawSolidSplit)
		GL_WorldDecalRetroProgram (0, R_WorldDither (), false);
	GL_WorldUnlitDecalRetroProgram (R_WorldDither ()); // qworld: the unlit world's (the ES forms; 0 elsewhere)
	if (bmodel_arrays_on) // QVR: and their array twins (vr/vr_worldarrays.cpp)
		R_PrewarmArrayTwins ();
}

/*
=============
R_PrewarmArrayTwins -- QVR

The array twins (vr/vr_worldarrays.cpp, GL_WorldArraysProgram) of the world programs this view's settings draw with
(its dither; opaque and OIT, solid and fence, the unlit ones (the ES profile's vr_gl_world_unlit), the parallax depth
write's, the pre-passes, the decals' retro ones made so far), compiled when the arrays are made at the map's load: a twin made in play stalls a frame (a world shader:
over a second on this PC).
=============
*/
static void R_PrewarmArrayTwins (void)
{
	const int dither = R_WorldDither ();
	qboolean depthonly;
	int oit, alphatest;
	// (under ES the OIT ones only while OIT is on: they are made when first asked for, GL_ShadersLazyStart)
	const int oits = GL_ShadersLazyStart (1, 0, 0) || R_GetEffectiveAlphaMode () == ALPHAMODE_OIT ? 2 : 1;
	for (oit = 0; oit < oits; oit++)
	{
		for (alphatest = 0; alphatest < 2; alphatest++)
			GL_WorldArraysProgram (GL_WorldProgram (oit, dither, alphatest), &depthonly);
		if (glprogs.world_decal_retro[oit][dither])
			GL_WorldArraysProgram (glprogs.world_decal_retro[oit][dither], &depthonly);
	}
	for (alphatest = 0; alphatest < 2; alphatest++)
		if (glprogs.world_unlit[dither][alphatest]) // (the split's batch program: R_AddBModelPassCallsSplit)
			GL_WorldArraysProgram (glprogs.world_unlit[dither][alphatest], &depthonly);
	if (glprogs.world_unlit_nomarks[dither]) // QVR: the marks' split's
		GL_WorldArraysProgram (glprogs.world_unlit_nomarks[dither], &depthonly);
	if (glprogs.world_unlit_decal_retro[dither]) // qworld
		GL_WorldArraysProgram (glprogs.world_unlit_decal_retro[dither], &depthonly);
	for (oit = 0; oit < 4; oit++) // (the trees' boughs': those made, R_PrewarmBoughPrograms)
		if (glprogs.world_boughs[oit >> 1][dither][oit & 1])
			GL_WorldArraysProgram (glprogs.world_boughs[oit >> 1][dither][oit & 1], &depthonly);
	GL_WorldArraysProgram (glprogs.world_pdo[dither], &depthonly);
	if (glprogs.world_pdo_decal_retro[dither])
		GL_WorldArraysProgram (glprogs.world_pdo_decal_retro[dither], &depthonly);
	GL_WorldArraysProgram (glprogs.world_depth, &depthonly);
	GL_WorldArraysProgram (glprogs.world_depth_holes, &depthonly); // QVR: the carved world's boxes' pre-pass (vr/vr_geomod_draw.cpp)
	GL_WorldArraysProgram (glprogs.world_depth_pdo, &depthonly);
	GL_WorldArraysMergeProgram ();
}

/*
=============
R_PrewarmBoughPrograms -- QVR

The cut-outs' programs with the trees' boughs touched (vr/vr_treeboughs.cpp prepare), made in the load of a map with
trees: made by the first push instead, a hitch.
=============
*/
void R_PrewarmBoughPrograms (void)
{
	const int dither = R_WorldDither ();
	GL_WorldBoughsProgram (0, dither, 0);
	if (glprogs.world_unlit[dither][1])
		GL_WorldBoughsProgram (0, dither, 1);
	if (bmodel_arrays_on)
		R_PrewarmArrayTwins ();
}

/*
=============
R_PrewarmTranslucentDecalPrograms

QVR: the translucent brush models' program with the decals' retro code (OIT: R_ChooseBModelProgram's), made in the
load's last frame when the map has a translucent brush model (vr/vr_decals.cpp prepareTranslucent): made in play it
froze the game 2.6-3.1 s (AD's maps; the opaque world's are R_PrewarmDecalPrograms'). Sorted blending's is the
opaque world's plain one, made there.
=============
*/
void R_PrewarmTranslucentDecalPrograms (void)
{
	if (R_GetEffectiveAlphaMode () == ALPHAMODE_OIT)
		GL_WorldDecalRetroProgram (1, R_WorldDither (), false);
	if (bmodel_arrays_on) // QVR: and its array twin (arrays made later: R_PrewarmArrayTwins finds it then)
		R_PrewarmArrayTwins ();
}

/*
=============
R_PrewarmSelectedPrograms -- QVR

At a map's load (R_NewMap): the ES profile's variants the current settings draw with (the world's, the liquids', the
models' and their forms, the particles'), which it makes when first asked for (GL_ShadersLazyStart): compiled in the
load, not at the first frames' draws. Nothing on the PC (made at the start).
=============
*/
void R_PrewarmSelectedPrograms (void)
{
	const int dither = R_WorldDither ();
	const int oits = R_GetEffectiveAlphaMode () == ALPHAMODE_OIT ? 2 : 1;
	const int coarse = softemu == SOFTEMU_COARSE;
	const int amode = R_AliasShaderMode ();
	int oit, mode, alphatest, poseverttype, form;
	GL_WorldUnlitNoMarksProgram (dither);
	if (GL_ShadersLazyStart (1, 1, 1))
		return;
	for (oit = 0; oit < oits; oit++)
	{
		for (mode = 0; mode < 3; mode++)
			GL_WorldProgram (oit, dither, mode);
		GL_WorldProgram (oit, q_max (0, (int)softemu - 1), WORLDSHADER_WATER);
		GL_WaterProgram (oit, coarse);
		GL_ParticlesProgram (oit, coarse);
		for (alphatest = 0; alphatest < 2; alphatest++)
			for (poseverttype = 0; poseverttype < 3; poseverttype++)
				GL_AliasProgram (oit, amode, alphatest, poseverttype);
	}
	for (form = 0; form < ALIASFORM_COUNT; form++)
		for (poseverttype = 0; poseverttype < 3; poseverttype++)
		{
			int variant;
			for (variant = 0; variant < 4; variant++) // QVR (qtune): the plain, gore and skin forms' variants made here
				if ((variant & ~GL_AliasFormVariants ()) == 0 && (variant == 0 || (form >= ALIASFORM_PLAIN && form <= ALIASFORM_SKIN) || form == ALIASFORM_LEAN))
					GL_AliasFormProgramV (form, variant, amode, poseverttype);
		}
}

static GLuint r_world_solid_program; // QVR: qworld, the opaque world's last program (R_WorldSolidProgramName: vr_gles_report)

static GLuint R_ChooseBModelProgramAny (qboolean oit, qboolean alphatest, qboolean pdo);
static GLuint R_ChooseBModelProgram (qboolean oit, qboolean alphatest, qboolean pdo)
{
	GLuint program = R_ChooseBModelProgramAny (oit, alphatest, pdo);
	if (!oit && !alphatest)
		r_world_solid_program = program;
	return program;
}

const char *R_WorldSolidProgramName (void) // QVR: qworld, which of the opaque world's programs drew last
{
	const int dither = R_WorldDither ();
	const GLuint p = r_world_solid_program;
	if (!p)
		return "none yet";
	if (p == glprogs.world_unlit_decal_retro[dither])
		return r_litreuse.marksplit ? "world unlit decal retro, the unmarked faces without the marks' code" : "world unlit decal retro";
	if (p == glprogs.world_unlit[dither][0])
		return r_litreuse.marksplit ? "world unlit, the unmarked faces without the marks' code" : "world unlit";
	if (p == glprogs.world_decal_retro[0][dither])
		return "world decal retro (lit)";
	if (p == glprogs.world_pdo_decal_retro[dither])
		return "world pdo decal retro (lit)";
	if (p == glprogs.world_pdo[dither])
		return "world pdo";
	return "world (lit)";
}

static GLuint R_ChooseBModelProgramAny (qboolean oit, qboolean alphatest, qboolean pdo)
{
	const int dither = R_WorldDither ();
	if (!alphatest && r_framedata.decalclock[3] > 0.5f) // QVR: the decals with retro textures (VR_DecalsFrame: their set)
	{
		if (!oit && !pdo && glprogs.world_unlit[dither][0] && VR_WorldUnlitDecalTwin () && VR_WorldUnlit () && GL_WorldUnlitDecalRetroProgram (dither)) // QVR: qworld, still unlit (the ES forms)
			return glprogs.world_unlit_decal_retro[dither];
		return GL_WorldDecalRetroProgram (oit, dither, pdo && !oit);
		// QVR END
	}
	// QVR BEGIN: the opaque world writing its parallax hits' depth (vr_parallax_depth_write)
	if (pdo && !oit && !alphatest) // QVR: the opaque world writing its parallax hits' depth (vr_parallax_depth_write)
		return glprogs.world_pdo[dither];
	if (alphatest && VR_TreeBoughsLive ()) // QVR: a tree's bough pushed, cut or burnt (vr/vr_treeboughs.cpp)
		return GL_WorldBoughsProgram (oit, dither, !oit && glprogs.world_unlit[dither][1] && VR_WorldUnlit ());
	if (!oit && glprogs.world_unlit[dither][alphatest] && VR_WorldUnlit ()) // QVR: no light reaches the world: no lights' loop (C4t, ES only)
		return glprogs.world_unlit[dither][alphatest];
	return GL_WorldProgram (oit, dither, alphatest); // QVR: made when first asked for under ES
	// QVR END
}

typedef enum {
	BP_SOLID,
	BP_ALPHATEST,
	BP_SKYLAYERS,
	BP_SKYCUBEMAP,
	BP_SKYSTENCIL,
	BP_SHOWTRIS,
} brushpass_t;

#include "vr/iw/r_world_solidsplit.c" // QVR: the opaque world's draws split (R_AddBModelPassCallsSplit, R_DrawSolidSplit) (moved out as it was)

/*
=============
R_DrawBrushModels_Real
=============
*/
// QVR: seat-shared: the depth pre-pass's calls being added (vr_debug_group_draw; one GL context draws every seat)
static qboolean r_bmodel_prepass;

static void R_DrawBrushModels_Real (entity_t **ents, int count, brushpass_t pass, qboolean translucent)
{
	int i; // QVR: (j and baseinst: R_AddBModelPassCalls)
	int totalinst;
	unsigned state;
	GLuint program;
	GLuint flatprog = 0; // QVR: the opaque pass's plain program beside the depth-writing one (R_DrawSolidSplit)
	GLuint buf;
	GLbyte *ofs;
	textype_t texbegin, texend;
	qboolean oit;
	qboolean a2c; // QVR

	if (!count)
		return;

	if (count > countof(bmodel_instances))
	{
		Con_DWarning ("bmodel instance overflow: %d > %d\n", count, (int)countof(bmodel_instances));
		count = countof(bmodel_instances);
	}

	++bmodel_callcache_gen; // QVR: piececost: the textures' call data made again for this draw (R_BModelCallCache)
	VR_TracyBegin ("brush program and instance fill", 0); // QVR: (profiling builds)
	oit = translucent && R_GetEffectiveAlphaMode () == ALPHAMODE_OIT;
	if (oit) // QVR: the OIT targets cleared at their first draw
		R_PrepareOITDraw (3);
	switch (pass)
	{
	default:
	case BP_SOLID:
		texbegin = 0;
		texend = TEXTYPE_CUTOUT;
		program = R_ChooseBModelProgram (oit, false, !translucent && r_framedata.parallax2[3] > 0.f); // QVR: pdo
		flatprog = !translucent && r_framedata.parallax3[1] > 0.f ? R_ChooseBModelProgram (oit, false, false) : program; // QVR: the depth write's split (R_DrawSolidSplit)
		break;
	case BP_ALPHATEST:
		texbegin = TEXTYPE_CUTOUT;
		texend = TEXTYPE_CUTOUT + 1;
		program = R_ChooseBModelProgram (oit, true, false); // QVR: was R_ChooseBModelProgram (oit, true): no pdo here
		break;
	case BP_SKYLAYERS:
		texbegin = TEXTYPE_SKY;
		texend = TEXTYPE_SKY + 1;
		program = glprogs.skylayers[softemu == SOFTEMU_COARSE];
		break;
	case BP_SKYCUBEMAP:
		texbegin = TEXTYPE_SKY;
		texend = TEXTYPE_SKY + 1;
		program = glprogs.skycubemap[Sky_IsAnimated ()][softemu == SOFTEMU_COARSE];
		break;
	case BP_SKYSTENCIL:
		texbegin = TEXTYPE_SKY;
		texend = TEXTYPE_SKY + 1;
		program = glprogs.skystencil;
		break;
	case BP_SHOWTRIS:
		texbegin = 0;
		texend = TEXTYPE_COUNT;
		program = GL_WorldProgram (0, 0, 0); // QVR: was glprogs.world[0][0][0]: made when first asked for under ES
		break;
	}

	// fill instance data
	for (i = 0, totalinst = 0; i < count; i++)
	// QVR: a teleporter's split props: their instance counts
	{
		bmodel_portal_counts[i] = 1;
		if (ents[i]->model->texofs[texend] - ents[i]->model->texofs[texbegin] > 0)
		// QVR BEGIN: a teleporter's split props: a second instance through the gate
		{
			bmodel_gpu_instance_t* inst = &bmodel_instances[totalinst++];
			float mat[16], mapped[16], source[4], dest[4];
			R_InitBModelInstance (inst, ents[i]);
			R_BModelMatrix (ents[i], mat);
			if (ents[i] != &cl_entities[0] && ents[i]->model->name[0] != '*' &&
				VR_PortalAlias (ents[i], mat, mat, mapped, source, dest))
			{
				bmodel_gpu_instance_t* copy = &bmodel_instances[totalinst++];
				*copy = *inst;
				MatrixTranspose4x3 (mapped, copy->world);
				memcpy (copy->prevworld, copy->world, sizeof (copy->world)); // QVR: (the gate's other side: no motion of its own)
				memcpy(inst->portalclip, source, sizeof(source));
				memcpy(copy->portalclip, dest, sizeof(dest));
				bmodel_portal_counts[i] = 2;
			}
		}
	}
		// QVR END


	VR_TracyEnd (); // QVR
	if (!totalinst)
		return;

	VR_TracyBegin ("brush state and instances upload", 0); // QVR: (profiling builds; a first use's program link shows here)
	if (pass <= BP_ALPHATEST || pass == BP_SHOWTRIS)
		glEnable (GL_CLIP_DISTANCE1);
	// setup state
	state = GLS_CULL_BACK | GLS_ATTRIBS(pass == BP_SOLID && VR_PermDecalsOn () ? 7 : pass == BP_ALPHATEST && VR_TreeSwayOn () ? 6 : 4); // QVR: 7: the permanent decals' layer (attribute 6; vr/vr_permdecals.cpp); 6: the boughs' roots (attributes 4, 5; vr/vr_treesway.cpp)
	if (!translucent)
		state |= GLS_BLEND_OPAQUE;
	else
		state |= GLS_BLEND_ALPHA_OIT | GLS_NO_ZWRITE;
	
	R_ResetBModelCalls (program);
	GL_SetState (state);
	// QVR BEGIN: fences' edges by alpha to coverage (vr_alpha_coverage, MSAA)
	a2c = pass == BP_ALPHATEST && !translucent && VR_AlphaToCoverage (); // QVR: fences' edges by alpha to coverage (vr_alpha_coverage, MSAA)
	if (a2c)
	{
		glEnable (GL_SAMPLE_ALPHA_TO_COVERAGE);
		glEnable (GL_SAMPLE_ALPHA_TO_ONE);
	}
	// QVR END
	if (pass <= BP_ALPHATEST)
	{ // QVR: and the deluxemaps
		GL_Bind (GL_TEXTURE2, r_fullbright_cheatsafe ? greytexture : lightmap_texture);
		// QVR BEGIN: the deluxemaps, the dynamic light map, the wounds and the decals bound
		GL_Bind (GL_TEXTURE9, lux_texture); // QVR: the light's directions (deluxemaps: LuxTex; read only with ShadowFlags 128)
		if (VR_DlightmapTexture ()) // QVR: the dynamic lights in a texture (vr_gl_world_dlmap: DlightTex, read by glprogs.world_unlit)
			GL_BindNative (GL_TEXTURE15, GL_TEXTURE_2D, VR_DlightmapTexture ());
		else
			GL_Bind (GL_TEXTURE15, blacktexture);
		GL_BindNative (GL_TEXTURE13, GL_TEXTURE_2D_ARRAY, VR_WoundTexture ()); // QVR: a held prop's blood (WoundMasks: BoxWounds)
		if (pass == BP_ALPHATEST && VR_TreeBoughsLive ()) // QVR: (vr/vr_treeboughs.cpp: buffer 4, unit 20)
			VR_TreeBoughsBind ();
		VR_BindDecals (); // QVR: the decals on the world (vr/vr_decals.cpp: buffers 3 and 4, the atlas on unit 14)
	}
		// QVR END
	else if (pass == BP_SKYCUBEMAP)
		GL_Bind (GL_TEXTURE2, skybox->cubemap);

	// QVR BEGIN: vr_gl_probe, Tracy; the depth prepass, the split draws, vr_world_fragments, temporal AA's motion writes
	GL_Upload (GL_SHADER_STORAGE_BUFFER, bmodel_instances, sizeof(bmodel_instances[0]) * totalinst, &buf, &ofs);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 2, buf, (GLintptr)ofs, sizeof(bmodel_instances[0]) * totalinst);
	VR_GLProbeUpload ("world instances", buf, (size_t)ofs, bmodel_instances, sizeof(bmodel_instances[0]) * totalinst); // QVR: vr_gl_probe
	VR_TracyEnd (); // QVR
	VR_GeomodBoxesBind (); // QVR: the carved world's boxes (vr/vr_geomod_draw.cpp): their buffer on binding 11, uploaded when they change; the solid world's shader discards the world's own fragments inside them

	// QVR: the opaque world and brush models' depth first (the same draws, depth only), so that their costly shading
	// (parallax, bumps, the lights' shadows) runs once a pixel, for the nearest surface only, not for the ones drawn
	// over later. The vertex shader's gl_Position is invariant: the same depths, which the shading pass then passes.
	// Not on the Quest: there it costs more than it saves (0.15-0.74 ms of the GPU in the hub, ROUND28 "questprepass"), but for
	// the parallax depth write, whose shading is bounded by its depths.
#ifdef __ANDROID__
	const qboolean prepass = r_framedata.parallax2[3] > 0.f;
#else
	const qboolean prepass = true;
#endif
	if (prepass && pass == BP_SOLID && !translucent)
	{
		VR_GPUZoneBegin ("depth prepass"); // QVR: a GL debug group (vr_gl_markers); profiling builds: a GPU zone with vr_tracy_gpu_detail
		const int  holes      = VR_GeomodBoxesCount () + VR_GeomodHolesWarm (cl.worldmodel, r_framecount); // QVR: the carved world's boxes (vr/vr_geomod_draw.cpp): while any are, the pre-pass discards the world's own fragments in them too (world_depth_holes), else their depth keeps the crater occluded; a world's first frame too (grassblast: the program's first draw behind the loading screen, not at the first crater)
		GLuint       depthholes = holes > 0 ? glprogs.world_depth_holes : glprogs.world_depth;
		GLuint       depthprog  = r_framedata.parallax2[3] > 0.f ? glprogs.world_depth_pdo : depthholes; // QVR: with pixel depth offset, as far as the parallax hits can be (vr_parallax_depth_write)
		glColorMask (GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
		R_WorldFragmentsBegin (false); // QVR: (vr_world_fragments)
		r_bmodel_prepass = true; // QVR: (vr_debug_group_draw)
		R_DrawSolidSplit (ents, count, texbegin, texend, depthprog, flatprog != program ? depthholes : depthprog); // QVR: split as the shading is
		r_bmodel_prepass = false;
		R_WorldFragmentsEnd (false); // QVR
		glColorMask (GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
		R_ResetBModelCalls (program);
		VR_GPUZoneEnd ();
	}

	// QVR: the shading (profiling builds: a GPU zone with vr_tracy_gpu_detail): the opaque pass's holds the parallax,
	// the carved decals' march, the bumps, the PBR and the lights' shadows, all in the one world shader
	VR_GPUZoneBegin (pass == BP_SOLID ? (translucent ? "shading: translucent" : "shading: opaque (parallax, carved decals)") :
		pass == BP_ALPHATEST ? "shading: fences" : pass == BP_SHOWTRIS ? "shading: showtris" : "shading: sky");
	if (pass == BP_SOLID && !translucent)
		R_WorldFragmentsBegin (true); // QVR: (vr_world_fragments)
	if (pass == BP_SOLID && !translucent) // QVR: the depth write's split (R_DrawSolidSplit)
	{
		VR_TemporalMotionWrites (1); // QVR: moving brush models' motion vectors (vr/vr_temporal.cpp)
		R_DrawSolidSplit (ents, count, texbegin, texend, program, flatprog);
	}
	else
	{
		R_AddBModelPassCallsSplit (ents, count, texbegin, texend, pass, program); // QVR: (C4v)
		VR_TemporalMotionWrites (pass <= BP_ALPHATEST && !translucent); // QVR: moving brush models' motion vectors (vr/vr_temporal.cpp)
		R_FlushBModelCalls ();
	}
	VR_TemporalMotionWrites (0); // QVR
	if (pass == BP_SOLID && !translucent)
		R_WorldFragmentsEnd (true); // QVR
	VR_GPUZoneEnd (); // QVR
	glDisable (GL_CLIP_DISTANCE1);
	if (a2c) // QVR
	{
		glDisable (GL_SAMPLE_ALPHA_TO_COVERAGE);
		glDisable (GL_SAMPLE_ALPHA_TO_ONE);
	}
}

/*
=============
R_AddBModelPassCalls

The draw calls of a pass over the entities (instances filled in bmodel_instances in this order).
=============
*/

static void R_AddBModelPassCalls (entity_t **ents, int count, textype_t texbegin, textype_t texend, brushpass_t pass)
{
	int i, j, baseinst;
	const int offbuttons = pass != BP_SHOWTRIS && VR_OffButtons (); // (hubmode: a button that can't be used, its embers out: vr/vr_hubmark.cpp)
	// QVR END

	// generate drawcalls
	for (i = 0, baseinst = 0; i < count; /**/)
	{
		int numinst;
		entity_t *e = ents[i++];
		qmodel_t *model = e->model;
		qboolean isworld = (e == &cl_entities[0]);
		qboolean isstatic = PTR_IN_RANGE (e, cl_static_entities, cl_static_entities + MAX_STATIC_ENTITIES);
		qboolean zfix = !isworld && !isstatic;
		int frame = isworld ? 0 : e->frame;
		int numtex = model->texofs[texend] - model->texofs[texbegin];

		if (!numtex)
			continue;
		for (numinst = bmodel_portal_counts[i-1]; i < count && ents[i]->model == model && !ents[i]->frame == !frame && numinst + bmodel_portal_counts[i] <= MAX_BMODEL_INSTANCES; i++) // QVR: one frame a batch (a pressed button's alternate textures: docs/vr-port/archive/ROUND21.md)
			numinst += (ents[i]->model->texofs[texend] - ents[i]->model->texofs[texbegin]) > 0 ? bmodel_portal_counts[i] : 0;

		// QVR BEGIN: vr_debug_group_draw. The upload includes this batch even when the pass skips it (ES depth pre-pass).
		if (!isworld && VR_GroupDrawSkip (e, r_bmodel_prepass ? 1 : 2))
		{
			baseinst += numinst;
			continue;
		}
		texture_t *off = offbuttons && !isworld ? VR_OffButtonTexture (e) : NULL; // (hubmode)
		// its part of a split (bmodel_lit_mode): by a mark on it, else by the lights
		const qboolean second = r_litreuse.marksplit ? bmodel_lit_mode && !isworld && R_BModelMarked (model, baseinst, numinst) : r_world_litbmodels;
		// QVR END

		for (j = model->texofs[texbegin]; j < model->texofs[texend]; j++)
		{
			texture_t *t = model->textures[model->usedtextures[j]];
			// QVR BEGIN: split by surface (C4v): its lit command too, or alone
			if (isworld && (r_world_litsplit >= 0 || r_litreuse.marksplit) && j < gl_bmodel_litcmd_count) // QVR: split by surface (C4v): its lit command too, or alone
			{
				if (bmodel_lit_mode != 2)
					R_AddBModelCall (model->firstcmd + j, baseinst, numinst, pass != BP_SHOWTRIS ? R_TextureAnimation (t, frame) : 0, zfix, e);
				if (bmodel_lit_mode != 1 && (!r_world_litskip || r_world_littex[j])) // (C4w: a lit command no sphere can fill: not drawn)
					R_AddBModelCall (gl_bmodel_litcmd_first + j, baseinst, numinst, pass != BP_SHOWTRIS ? R_TextureAnimation (t, frame) : 0, zfix, e);
				continue;
			}
			if (bmodel_lit_mode && (isworld ? bmodel_lit_mode == 2 : (bmodel_lit_mode == 2) != second)) // QVR: not in this part
				continue;
			R_AddBModelCall (model->firstcmd + j, baseinst, numinst, pass != BP_SHOWTRIS ? (off && t->anim_total ? off : R_TextureAnimation (t, frame)) : 0, zfix, e);
			// QVR END
		}

		baseinst += numinst;
	}
} // QVR: R_AddBModelPassCalls

#include "vr/iw/r_world_liquidmesh.c" // QVR: the liquids' wave mesh draws (R_FlushLiquidMeshCalls, R_DrawLiquidMesh: vr/vr_water.cpp) (moved out as it was)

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
		if (numtex && (GL_WaterAlphaForEntityTextureType (ent, (textype_t)i) < 1.f) == translucent)
			return true;
	}
	return false;
}

/*
=============
R_DrawBrushModels_Water
=============
*/
void R_DrawBrushModels_Water (entity_t **ents, int count, qboolean translucent)
{
	int i, j;
	int totalinst, baseinst;
	unsigned state;
	GLuint buf, program;
	GLbyte *ofs;
	qboolean oit;
	GLuint scenedepth; // QVR
	int meshinst = -1; // QVR: the world's instance, its liquids drawn from the geometric waves' mesh (vr/vr_water.cpp)

	if (count > countof(bmodel_instances))
	{
		Con_DWarning ("bmodel instance overflow: %d > %d\n", count, (int)countof(bmodel_instances));
		count = countof(bmodel_instances);
	}

	// fill instance data
	for (i = 0, totalinst = 0; i < count; i++)
		if (R_EntHasWater (ents[i], translucent))
			R_InitBModelInstance (&bmodel_instances[totalinst++], ents[i]);

	if (!totalinst)
		return;

	GL_BeginGroup (translucent ? "Water (translucent)" : "Water (opaque)");

	// QVR BEGIN: how far the opaque scene is, for the refraction not to read what is in front of the water and for the
	// shoreline foam (vr/vr_water.cpp; a small pass of its own: before this draw's state is set)
	scenedepth = VR_WaterSceneDepth (translucent);
	// QVR END

	// setup state
	state = GLS_CULL_BACK | GLS_ATTRIBS(6); // QVR: swell pin and teleporter surface centre
	if (translucent)
		state |= GLS_BLEND_ALPHA_OIT | GLS_NO_ZWRITE;
	else
		state |= GLS_BLEND_OPAQUE;

	oit = translucent && R_GetEffectiveAlphaMode () == ALPHAMODE_OIT;
	if (cl.worldmodel->haslitwater && r_litwater.value)
		program = GL_WorldProgram (oit, q_max(0, (int)softemu - 1), WORLDSHADER_WATER); // QVR: was glprogs.world[...][WORLDSHADER_WATER]: made when first asked for under ES
	else
		program = GL_WaterProgram (oit, softemu == SOFTEMU_COARSE); // QVR: was glprogs.water[...]: made when first asked for under ES

	++bmodel_callcache_gen; // QVR: piececost (R_BModelCallCache)
	R_ResetBModelCalls (program);
	GL_SetState (state);
	GL_Bind (GL_TEXTURE2, r_fullbright_cheatsafe ? greytexture : lightmap_texture);
	// QVR BEGIN: refraction (vr/vr_water.cpp): the opaque scene (with MSAA resolved first); the portals; OIT
	if (translucent) // QVR: refraction (vr/vr_water.cpp): the opaque scene (with MSAA resolved first)
		VR_BindOpaqueScene ();
	else
		GL_BindNative (GL_TEXTURE6, GL_TEXTURE_2D, 0);
	GL_BindNative (GL_TEXTURE8, GL_TEXTURE_2D, scenedepth); // QVR
	GL_BindNative (GL_TEXTURE16, GL_TEXTURE_CUBE_MAP, VR_WaterCubeTexture ()); // QVR: the room reflected (LiquidCube; vr/vr_envmap.cpp)
	GL_BindNative (GL_TEXTURE17, GL_TEXTURE_2D_ARRAY, VR_PortalTexture ()); // QVR: where a teleporter leads (PortalScene; vr/vr_portals.cpp)
	if (VR_GatePictureTexture ())
		GL_BindNative (GL_TEXTURE18, GL_TEXTURE_2D, VR_GatePictureTexture ()); // QVR: where the hub's gate leads (GatePictureTex; vr/vr_gatepicture.cpp)
	if (oit) // QVR: the OIT targets cleared at their first draw, after the passes above
		R_PrepareOITDraw (4);
	// QVR END

	GL_Upload (GL_SHADER_STORAGE_BUFFER, bmodel_instances, sizeof(bmodel_instances[0]) * totalinst, &buf, &ofs);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 2, buf, (GLintptr)ofs, sizeof(bmodel_instances[0]) * count);

	// generate drawcalls
	for (i = 0, baseinst = 0; i < count; /**/)
	{
		int numinst;
		entity_t *e = ents[i++];
		qmodel_t *model = e->model;
		qboolean isworld = (e == &cl_entities[0]);
		int frame = isworld ? 0 : e->frame;

		if (!R_EntHasWater (e, translucent))
			continue;

		// QVR: one instance an entity here (no teleporter copies: bmodel_portal_counts is R_DrawBrushModels_Real's, stale
		// here; reading it made zero-instance calls on warden's lit water), one frame a batch
		for (numinst = 1; i < count && ents[i]->model == model && !ents[i]->frame == !frame && numinst < MAX_BMODEL_INSTANCES; i++)
			numinst += R_EntHasWater (ents[i], translucent);

		// QVR BEGIN: the world's pools drawn from the wave mesh (vr/vr_water.cpp)
		if (isworld && VR_WaterMeshActive ()) // QVR
		{
			meshinst = baseinst; // pools use the wave mesh; teleport surfaces always use their BSP vertices
		}
		// QVR END

		for (j = model->texofs[TEXTYPE_FIRSTLIQUID]; j < model->texofs[TEXTYPE_LASTLIQUID+1]; j++)
		{
			texture_t *t = model->textures[model->usedtextures[j]];
			// QVR BEGIN: the wave mesh's pools and hidden teleporters skipped (vr/vr_water.cpp, vr_portals.cpp)
			if ((isworld && VR_WaterMeshActive () && t->type != TEXTYPE_TELE) ||
				(t->type == TEXTYPE_TELE && VR_PortalHideTeleport ()))
				continue;
			// QVR END
			if ((GL_WaterAlphaForEntityTextureType (e, t->type) < 1.f) != translucent)
				continue;
			R_AddBModelCall (model->firstcmd + j, baseinst, numinst, R_TextureAnimation (t, frame), !isworld, e); // QVR: was ..., !isworld): the entity (its retro set)
		}

		baseinst += numinst;
	}

	VR_TemporalMotionWrites (!translucent); // QVR: opaque liquids flagged in the motion target (vr/vr_temporal.cpp)
	R_FlushBModelCalls ();

	// QVR BEGIN: the wave mesh's draw; temporal AA's motion writes off
	if (meshinst >= 0) // QVR
		R_DrawLiquidMesh (meshinst, translucent, state);
	VR_TemporalMotionWrites (0); // QVR
	// QVR END

	GL_EndGroup ();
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
R_DrawBrushModels
=============
*/
void R_DrawBrushModels (entity_t **ents, int count)
{
	qboolean translucent;
	if (!count)
		return;
	translucent = (ents[0] != &cl_entities[0]) && !ENTALPHA_OPAQUE (ents[0]->alpha);
	if (!translucent || R_GetEffectiveAlphaMode () == ALPHAMODE_OIT)
	{
		R_DrawBrushModels_Real (ents, count, BP_SOLID, translucent);
		R_DrawBrushModels_Real (ents, count, BP_ALPHATEST, translucent);
	}
	else
	{
		int i, j;
		for (i = 0; i < count; /**/)
		{
			uint32_t mask = R_GetBModelAlphaPasses (ents[i]);
			if (!mask)
			{
				i++;
				continue;
			}
			for (j = i + 1; j < count; j++)
			{
				uint32_t nextmask = R_GetBModelAlphaPasses (ents[j]);
				if (!R_CanMergeBModelAlphaPasses (mask, nextmask))
					break;
				mask |= nextmask;
			}
			if (mask & (1 << BP_SOLID))
				R_DrawBrushModels_Real (ents + i, j - i, BP_SOLID, true);
			if (mask & (1 << BP_ALPHATEST))
				R_DrawBrushModels_Real (ents + i, j - i, BP_ALPHATEST, true);
			i = j;
		}
	}
}

/*
=============
R_DrawBrushModels_SkyLayers
=============
*/
void R_DrawBrushModels_SkyLayers (entity_t **ents, int count)
{
	R_DrawBrushModels_Real (ents, count, BP_SKYLAYERS, false);
}

/*
=============
R_DrawBrushModels_SkyCubemap
=============
*/
void R_DrawBrushModels_SkyCubemap (entity_t **ents, int count)
{
	R_DrawBrushModels_Real (ents, count, BP_SKYCUBEMAP, false);
}

/*
=============
R_DrawBrushModels_SkyStencil
=============
*/
void R_DrawBrushModels_SkyStencil (entity_t **ents, int count)
{
	R_DrawBrushModels_Real (ents, count, BP_SKYSTENCIL, false);
}

/*
=============
R_DrawBrushModels_ShowTris
=============
*/
void R_DrawBrushModels_ShowTris (entity_t **ents, int count)
{
	R_DrawBrushModels_Real (ents, count, BP_SHOWTRIS, false);
}
