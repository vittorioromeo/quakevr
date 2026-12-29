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
// r_light.c

// QVR BEGIN: includes (includes rounds: quakedef.h split)
#include "q_defs.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "bspfile.h"
#include "mathlib.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "r_passes.h"
#include "qvk_programs.h"
#include "vr/vr_profile.h"
#include "vr/vr_api_render.h"
#include "vr/vr_api_fs.h"
#include "cvar_type.h"
// QVR END

extern cvar_t r_flatlightstyles; //johnfitz
extern cvar_t r_lerplightstyles;
extern cvar_t r_dynamic;

gpulightbuffer_t r_lightbuffer;

/*
==================
R_AnimateLight
==================
*/
void R_AnimateLight (void)
{
	int			i,j,k,n;
	double		f,base;

//
// light animations
// 'm' is normal light, 'a' is no light, 'z' is double bright
	f = cl.time * 10.0;
	base = floor(f);
	i = (int)base;
	f -= base;
	if (!r_lerplightstyles.value)
		f = 0.0;

	for (j=0 ; j<MAX_LIGHTSTYLES ; j++)
	{
		if (!cl_lightstyle[j].length)
		{
			d_lightstylevalue[j] = 256;
			r_lightbuffer.lightstyles[j] = 1.f;
			continue;
		}
		//johnfitz -- r_flatlightstyles
		if (r_flatlightstyles.value == 2)
			k = n = cl_lightstyle[j].peak - 'a';
		else if (r_flatlightstyles.value == 1 || !r_dynamic.value)
			k = n = cl_lightstyle[j].average - 'a';
		else
		{
			k = i % cl_lightstyle[j].length;
			n = k + 1;
			if (n == cl_lightstyle[j].length)
				n = 0;
			k = cl_lightstyle[j].map[k] - 'a';
			n = cl_lightstyle[j].map[n] - 'a';
		}
		// QVR BEGIN: the light style's level through VR flicker comfort (vr_lightstyle.cpp)
		{
			const int next = n; // QVR: the next step, before the abrupt-change rule
			float level;
			// only interpolate abrupt changes (e.g. flickering light in e1m1) if r_lerplightstyles >= 2
			if (r_lerplightstyles.value < 2.f && abs(n - k) >= ('m' - 'a') / 2)
				n = k;
			level = (float)(k + (n-k)*f);
			level = VR_LightstyleLevel (j, k, next, (float)(cl.time * 10.0 - base), level); // QVR: VR flicker comfort (vr_lightstyle.cpp)
			d_lightstylevalue[j] = (int)(level*22);
			r_lightbuffer.lightstyles[j] = level * (22.f/256.f);
		}
		// QVR END
		//johnfitz
	}

	if (r_fullbright_cheatsafe)
		r_lightbuffer.lightstyles[0] = 1.f;
	VR_LightstyleFrame (); // QVR: vr_lightstyle_rate's probe
}

/*
=============================================================================

DYNAMIC LIGHTS

=============================================================================
*/

// QVR BEGIN: Vulkan: a light grid for each view. All of a round's dispatches run before its first pass, so what two views
// shared would show both of them the last one's lights. Three sets, a frame each in turns: the GPU may still draw with the
// last frames' (QVK_IN_TURNS), and waiting for its pixels would hold a tiler up. Made when a view needs one, freed when none
// did for some seconds.
#define GRID_FRAMES			3
#define GRID_VIEWS			256 // (four full rounds of r_passes.c, more than a frame of four seats has)
#define GRID_IDLE_FRAMES	300
static struct {
	qvk_image	image;
	uint64_t	used;
} light_grids[GRID_FRAMES][GRID_VIEWS]; // seat-shared: a view's own each, whoever's view it is
static struct {
	uint64_t	number;
	int			views;
	qvk_image	empty; // QVR: immutable zero grid shared by unlit views
} light_grid_frame; // seat-shared: ... how many this frame has given out

/*
=============
LightGrid

The next one of this frame, for so many eyes: the second eye's slices lie behind the first's. By its name a dump finds it.
=============
*/
static qvk_image LightGrid (int eyes)
{
	qvk_image_desc desc = {.format = QVK_RG32UI, .kind = QVK_3D, .width = LIGHT_TILES_X, .height = LIGHT_TILES_Y,
		.depth = LIGHT_TILES_Z * eyes, .use = QVK_STORED | QVK_IN_TURNS};
	const uint64_t frame = qvk_frame_number ();
	int set = (int) (frame % GRID_FRAMES), i;

	if (light_grid_frame.number != frame)
	{
		light_grid_frame.number = frame;
		light_grid_frame.views = 0;
		for (i = 0; i < GRID_VIEWS; i++)
			if (light_grids[set][i].image.id && frame - light_grids[set][i].used > GRID_IDLE_FRAMES)
				qvk_image_destroy (&light_grids[set][i].image);
	}
	i = light_grid_frame.views++;
	if (i >= GRID_VIEWS)
		Sys_Error ("LightGrid: more than %d views in a frame", GRID_VIEWS);
	desc.name = i ? va ("light clusters, view %d", i + 1) : "light clusters";
	light_grids[set][i].used = frame;
	qvk_image_ensure (&light_grids[set][i].image, &desc);
	return light_grids[set][i].image;
}

// QVR END

/*
=============
R_PushDlights

QVR: the lights that this view sees, into r_lightbuffer; which of them reach what of it: R_Clusters_Gather
=============
*/
void R_PushDlights (void)
{
	int				i, j; // QVR: (the grid's buffers are R_LightGridFill's)

	r_framedata.numlights = 0;

	if (r_dynamic.value)
	{
		dlight_t *l;
		for (i = 0, l = cl_dlights; i < MAX_DLIGHTS; i++, l++)
		{
			gpulight_t *out;
			qboolean cull = false;

			if (l->spawn > cl.time)
			{
				l->die = 0.f;
				continue;
			}

			if (l->die < cl.time || !l->radius)
				continue;

			for (j = 0; j < 4; j++)
			{
				mplane_t *p = &frustum[j];
				if (DotProduct (p->normal, l->origin) - p->dist + l->radius < 0.f)
				{
					cull = true;
					break;
				}
			}
			if (cull)
				continue;

			out = &r_lightbuffer.lights[r_framedata.numlights++];
			out->pos[0]   = l->origin[0];
			out->pos[1]   = l->origin[1];
			out->pos[2]   = l->origin[2];
			out->radius   = l->radius;
			out->color[0] = l->color[0];
			out->color[1] = l->color[1];
			out->color[2] = l->color[2];
			out->minlight = l->minlight;
			VR_DlightShadow (i, out); // QVR
		}
	}

	// QVR BEGIN: the VR lights pushed (portals, map lights) and the world's lights check
	VR_PushPortalLights (); // QVR: bounded virtual lights before map shadow entries
	VR_PushMapLights (); // QVR
	VR_WorldLightsCheck (); // QVR: none reaching the world's surfaces: its program without the lights' loop (C4t)
	// QVR END
}

// QVR BEGIN: Vulkan: the light grid is made by a gather of the view's, the last one, so that no other adds a light behind it
/*
=============
R_LightGridFill

A dispatch an eye. The lights and the frame block that the shader reads are written after the gathers (R_ViewUploads);
their places are known by now.
=============
*/
static void R_LightGridFill (const r_view_t *v, qvk_image image)
{
	qvk_cmd *c = qvk_stream_cmd (QVK_BEFORE);
	const qvk_bind_image grid = {0, image, 0};
	qvk_block_cluster_lights block = {0};
	// One dispatch covers both eyes. Its only inputs are host data and its output is this view's own grid.
	// Keep the full dependency for the test image, shared between views and frames.
	const qvk_dispatch_desc d = {.program = QVK_CLUSTER_LIGHTS, .block = &block, .blocksize = sizeof (block), .images = &grid, .numimages = 1,
		.x = LIGHT_TILES_X / 8, .y = LIGHT_TILES_Y / 8, .z = LIGHT_TILES_Z * v->eyes,
		.apart = (qvk_image_info (image)->use & QVK_IN_TURNS) != 0};
	int e, i;

	VR_ProfileWorkBegin (c, "light clustering");
	qvk_label_begin (c, "Light clustering");
	qvk_set_view (c, &v->set);
	for (e = 0; e < v->eyes; e++)
	{
		float proj[16], view[16];
		R_EyeMatrices (v, e, proj, view);
		for (i = 0; i < 16; i++)
			block.TransposedProj[e][i] = proj[((i & 3) << 2) | (i >> 2)];
		memcpy (block.View[e], view, sizeof (view));
	}
	qvk_dispatch (c, &d);
	qvk_label_end (c);
	VR_ProfileWorkEnd (c);
}

#ifndef QVR_RELEASE
// vr_clusters_both 1 (world_buffers.py clusters): dispatch the two separate views again as one into "light clusters, both eyes".
// No draw samples this image. The test also reads the real grid in a separate run with vr_stereo_single 1.
static struct {
	bool		on;
	uint64_t	frame; // of the first eye's view
	r_view_t	both;
	qvk_image	image;
} light_grid_test; // seat-shared: a developer's

void R_ClustersBoth_f (void)
{
	light_grid_test.on = Cmd_Argc () > 1 && atoi (Cmd_Argv (1));
}

static void R_LightGridTest (const r_view_t *v)
{
	const qvk_image_desc desc = {.name = "light clusters, both eyes", .format = QVK_RG32UI, .kind = QVK_3D, .width = LIGHT_TILES_X, .height = LIGHT_TILES_Y,
		.depth = LIGHT_TILES_Z * 2, .use = QVK_STORED};
	r_view_t *both = &light_grid_test.both;

	if (!light_grid_test.on || v->kind != R_VIEW_EYE || v->eyes != 1)
		return;
	if (light_grid_test.frame != qvk_frame_number ())
	{
		light_grid_test.frame = qvk_frame_number ();
		*both = *v;
		both->eyes = 2;
		return;
	}
	memcpy (both->viewproj[1], v->viewproj[0], sizeof (both->viewproj[1]));
	VectorCopy (v->origin[0], both->origin[1]);
	both->set = v->set; // (the lights that the second eye sees; the first one's axes and matrices are not the globals' now)
	qvk_image_ensure (&light_grid_test.image, &desc);
	R_LightGridFill (both, light_grid_test.image);
}
#else
void R_ClustersBoth_f (void) {}
static void R_LightGridTest (const r_view_t *v) { (void) v; }
#endif

/*
=============
R_Clusters_Gather

The view's lights into its own grid
=============
*/
static qvk_image ClusterTarget (int eyes, bool lit)
{
	qvk_image *empty = &light_grid_frame.empty;
	if (!lit)
	{
		const qvk_image_desc desc = {.name = "empty light clusters", .format = QVK_RG32UI, .kind = QVK_3D, .width = 1, .height = 1, .depth = 1};
		if (qvk_image_ensure (empty, &desc))
		{
			const uint32_t zero[2] = {0, 0};
			qvk_image_write (*empty, 0, 0, (qvk_rect) {0, 0, 1, 1}, zero, 0);
		}
	}
	return lit ? LightGrid (eyes) : *empty;
}

#ifndef QVR_RELEASE
bool R_TestClusterSelection (void)
{
	for (int eyes = 1; eyes <= 2; ++eyes)
	{
		const qvk_image off = ClusterTarget (eyes, false), on = ClusterTarget (eyes, true);
		if (!off.id || on.id == off.id || off.id != ClusterTarget (eyes, false).id ||
			qvk_image_info (on)->depth != eyes * LIGHT_TILES_Z || qvk_image_info (off)->format != QVK_RG32UI)
			return false;
	}
	return true;
}
#endif

bool R_Clusters_Gather (r_view_t *v)
{
	bool lit = r_framedata.numlights != 0;
#ifndef QVR_RELEASE
	lit |= light_grid_test.on;
#endif
	v->clusters = ClusterTarget (v->eyes, lit);
	v->set.image[QVK_VI_CLUSTERS] = qvk_sample (v->clusters, QVK_NEAREST);
	v->set.image[QVK_VI_DLIGHTMAP] = VR_DlightmapTexture (); // (vr_gl_world_dlmap: the lights in a texture laid out as the lightmap)
	if (!lit)
		return true;
	VR_ProfileBeginGPU ("lights"); // (with R_PushDlights' in gl_rmain.c: gpu_phase_ms' name)
	R_LightGridFill (v, v->clusters);
	VR_ProfileEnd ();
	R_LightGridTest (v);
	return true;
}
// QVR END

/*
=============================================================================

LIGHT SAMPLING

=============================================================================
*/

vec3_t lightcolor; //johnfitz -- lit support via lordhavoc

static void InterpolateLightmap (vec3_t color, msurface_t *surf, int ds, int dt, const int *stylevalues) // QVR: geomodperf2: the styles' levels given (a bake's own, on the job pool)
{
	byte *lightmap;
	int maps, line3, dsfrac = ds & 15, dtfrac = dt & 15, r00 = 0, g00 = 0, b00 = 0, r01 = 0, g01 = 0, b01 = 0, r10 = 0, g10 = 0, b10 = 0, r11 = 0, g11 = 0, b11 = 0;
	int scale;
	line3 = ((surf->extents[0]>>4)+1)*3;

	lightmap = surf->samples + ((dt>>4) * ((surf->extents[0]>>4)+1) + (ds>>4))*3; // LordHavoc: *3 for color

	for (maps = 0;maps < MAXLIGHTMAPS && surf->styles[maps] != 255;maps++)
	{
		scale = stylevalues[surf->styles[maps]]; // QVR: geomodperf2 (was d_lightstylevalue)
		r00 += lightmap[      0] * scale; g00 += lightmap[      1] * scale; b00 += lightmap[      2] * scale;
		r01 += lightmap[      3] * scale; g01 += lightmap[      4] * scale; b01 += lightmap[      5] * scale;
		r10 += lightmap[line3+0] * scale; g10 += lightmap[line3+1] * scale; b10 += lightmap[line3+2] * scale;
		r11 += lightmap[line3+3] * scale; g11 += lightmap[line3+4] * scale; b11 += lightmap[line3+5] * scale;
		lightmap += ((surf->extents[0]>>4)+1) * ((surf->extents[1]>>4)+1)*3; // LordHavoc: *3 for colored lighting
	}

	color[0] = ((((((((r11-r10) * dsfrac) >> 4) + r10)-((((r01-r00) * dsfrac) >> 4) + r00)) * dtfrac) >> 4) + ((((r01-r00) * dsfrac) >> 4) + r00)) * (1.f/256.f);
	color[1] = ((((((((g11-g10) * dsfrac) >> 4) + g10)-((((g01-g00) * dsfrac) >> 4) + g00)) * dtfrac) >> 4) + ((((g01-g00) * dsfrac) >> 4) + g00)) * (1.f/256.f);
	color[2] = ((((((((b11-b10) * dsfrac) >> 4) + b10)-((((b01-b00) * dsfrac) >> 4) + b00)) * dtfrac) >> 4) + ((((b01-b00) * dsfrac) >> 4) + b00)) * (1.f/256.f);
}

#include "vr/iw/gl_rlight_holdspoint.c" // QVR: R_SurfaceHoldsPoint: a light point on the surface itself, not only in its extents' box (moved out as it was)

/*
=============
RecursiveLightPoint -- johnfitz -- replaced entire function for lit support via lordhavoc
=============
*/
// QVR: `world` given (modellight2: the brush light's bake calls this on the job pool, where cl.worldmodel is
// whichever seat's client the main thread has current: a seat without a game's NULL)
int RecursiveLightPoint (const qmodel_t *world, lightcache_t *cache, mnode_t *node, vec3_t rayorg, vec3_t start, vec3_t end, float *maxdist) // QVR: world
{
	float		front, back, frac;
	vec3_t		mid;

loc0:
	if (node->contents < 0)
		return false;		// didn't hit anything

// calculate mid point
	if (node->plane->type < 3)
	{
		front = start[node->plane->type] - node->plane->dist;
		back = end[node->plane->type] - node->plane->dist;
	}
	else
	{
		front = DotProduct(start, node->plane->normal) - node->plane->dist;
		back = DotProduct(end, node->plane->normal) - node->plane->dist;
	}

	// LordHavoc: optimized recursion
	if ((back < 0) == (front < 0))
//		return RecursiveLightPoint (cache, node->children[front < 0], rayorg, start, end, maxdist);
	{
		node = node->children[front < 0];
		goto loc0;
	}

	frac = front / (front-back);
	mid[0] = start[0] + (end[0] - start[0])*frac;
	mid[1] = start[1] + (end[1] - start[1])*frac;
	mid[2] = start[2] + (end[2] - start[2])*frac;

// go down front side
	if (RecursiveLightPoint (world, cache, node->children[front < 0], rayorg, start, mid, maxdist)) // QVR: world
		return true;	// hit something
	else
	{
		unsigned int i;
		int ds, dt;
		msurface_t *surf;
	// check for impact on this node

		surf = world->surfaces + node->firstsurface; // QVR: world
		for (i = 0;i < node->numsurfaces;i++, surf++)
		{
			float sfront, sback, dist;
			vec3_t raydelta;

			if (surf->flags & SURF_DRAWTILED)
				continue;	// no lightmaps

		// ericw -- added double casts to force 64-bit precision.
		// Without them the zombie at the start of jam3_ericw.bsp was
		// incorrectly being lit up in SSE builds.
			ds = (int) ((double) DoublePrecisionDotProduct (mid, surf->texinfo->vecs[0]) + surf->texinfo->vecs[0][3]);
			dt = (int) ((double) DoublePrecisionDotProduct (mid, surf->texinfo->vecs[1]) + surf->texinfo->vecs[1][3]);

			if (ds < surf->texturemins[0] || dt < surf->texturemins[1])
				continue;

			ds -= surf->texturemins[0];
			dt -= surf->texturemins[1];

			if (ds > surf->extents[0] || dt > surf->extents[1] || !R_SurfaceHoldsPointOf (world, surf, mid)) // QVR: the point on the surface itself (R_SurfaceHoldsPoint)
				continue;

			if (surf->plane->type < 3)
			{
				sfront = rayorg[surf->plane->type] - surf->plane->dist;
				sback = end[surf->plane->type] - surf->plane->dist;
			}
			else
			{
				sfront = DotProduct(rayorg, surf->plane->normal) - surf->plane->dist;
				sback = DotProduct(end, surf->plane->normal) - surf->plane->dist;
			}
			VectorSubtract(end, rayorg, raydelta);
			dist = sfront / (sfront - sback) * VectorLength(raydelta);

			if (!surf->samples)
			{
				// We hit a surface that is flagged as lightmapped, but doesn't have actual lightmap info.
				// Instead of just returning black, we'll keep looking for nearby surfaces that do have valid samples.
				// This fixes occasional pitch-black models in otherwise well-lit areas in DOTM (e.g. mge1m1, mge4m1)
				// caused by overlapping surfaces with mixed lighting data.
				const float nearby = 8.f;
				dist += nearby;
				*maxdist = q_min(*maxdist, dist);
				continue;
			}

			if (dist < *maxdist)
			{
				cache->surfidx = surf - world->surfaces + 1; // QVR: world
				cache->ds = ds;
				cache->dt = dt;
			}
			else
			{
				cache->surfidx = -1;
			}

			return true; // success
		}

	// go down back side
		return RecursiveLightPoint (world, cache, node->children[front >= 0], rayorg, mid, end, maxdist); // QVR: world
	}
}

/*
=============
R_LightPoint -- johnfitz -- replaced entire function for lit support via lordhavoc
=============
*/
// QVR BEGIN: jobpool: R_LightPoint the global lightcolor's wrapper of R_LightPointColor, its light into `color`:
// callable from the job pool's threads (the grass and moss grown there: unlit faces' light); reads only the world and
// the light styles' levels. (The body as it was, lightcolor renamed color.)
int R_LightPoint (vec3_t p, float ofs, lightcache_t *cache)
{
	return R_LightPointColor (p, ofs, cache, lightcolor);
}

int R_LightPointColor (vec3_t p, float ofs, lightcache_t *cache, vec3_t color)
{
	return R_LightPointStyles (cl.worldmodel, p, ofs, cache, color, d_lightstylevalue);
}

// geomodperf2: R_LightPointColor with the light styles' levels given (`stylevalues`, d_lightstylevalue's units): reads
// only the world (the brush light's bake on the job pool, its styles at their averages).
int R_LightPointStyles (const qmodel_t *world, vec3_t p, float ofs, lightcache_t *cache, vec3_t color, const int *stylevalues)
{
	vec3_t		start, end;
	float		maxdist = 8192.f; //johnfitz -- was 2048

	if (!world->lightdata)
	{
		color[0] = color[1] = color[2] = 255;
		return 255;
	}

	start[0] = p[0];
	start[1] = p[1];
	start[2] = p[2] + ofs;
	end[0] = start[0];
	end[1] = start[1];
	end[2] = start[2] - maxdist;

	color[0] = color[1] = color[2] = 0;

	if (cache->surfidx <= 0 // no cache or pitch black
		|| cache->surfidx > world->numsurfaces
		|| fabsf (cache->pos[0] - p[0]) >= 1.f
		|| fabsf (cache->pos[1] - p[1]) >= 1.f
		|| fabsf (cache->pos[2] - p[2]) >= 1.f)
	{
		cache->surfidx = 0;
		VectorCopy (p, cache->pos);
		RecursiveLightPoint (world, cache, world->nodes, start, start, end, &maxdist);
	}

	if (cache->surfidx > 0)
		InterpolateLightmap (color, world->surfaces + cache->surfidx - 1, cache->ds, cache->dt, stylevalues);

	return ((color[0] + color[1] + color[2]) * (1.0f / 3.0f));
}
// QVR END
