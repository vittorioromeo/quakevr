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
// r_brush.c: brush model rendering. renamed from r_surf.c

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
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "vr/vr_profile.h"
#include "glquake.h"
#include "r_passes.h"
#include "host.h"
#include "vr/vr_alloccount.h"
#include "SDL_assert.h"
#include "SDL_stdinc.h"
#include "vr/vr_api_render.h"
#include "vr/vr_api_fs.h"
// QVR END

extern cvar_t gl_fullbrights; //johnfitz

int		lightmap_bytes = 4; // QVR: QVK_RGBA8's

typedef struct {
	qboolean		reverse;
	int				x, width, height;
	int				*allocated;
} chart_t;

#define MAX_SANITY_LIGHTMAPS (1u<<20)
lightmap_t		*lightmaps;
int				lightmap_count;
int				last_lightmap_allocated;
chart_t			lightmap_chart;

// QVR BEGIN: Keep the owning BSP for the atlas fill. External brush models have
// their own light data. Two indices take the space of the old pointer on x64.
typedef struct { int model, face; } lit_surface_t;
static lit_surface_t *lit_surfs;
// QVR END

int				*lit_surf_order[2];
int				num_lightmap_samples;
unsigned		*lightmap_data;
gltexture_t		*lightmap_texture;
int				lightmap_width;
int				lightmap_height;
// QVR BEGIN: the deluxemaps; the runtime brushes' lightmap slots (vr/vr_brushes.cpp)
gltexture_t		*lux_texture;	// QVR: the light's directions (deluxemaps), laid out as lightmap_texture; NULL without
static unsigned	*lux_data;		// QVR
static uint64_t	lightmap_grownframe = ~0ull; // seat-shared: QVR (brushgrow): the frame that made the one map's pages taller (R_LightPageWrite)
#define LIGHTPART_WASTE 2048 // QVR: texels written once more that one write less is worth (R_LightPart)
static struct {
	struct {
		qvk_rect	r[64];
		int			count;
	} page[2];		// the lightmap's and the lux's to write
	int	held;		// R_LightPagesHold
	int	grown;		// written in frames of a growth, for vr_lightmap_check
} lightparts; // seat-shared: QVR: the one map's
static qvr_brush_reserve_t	brush_reserve;	// QVR: the runtime brushes' slots (vr/vr_brushes.cpp), made at each map's load
static short	*brush_reserve_lmblock;	// QVR: ... each slot's lightmap rectangle: its block, x and y in it (3 a slot)
static int		*brush_reserve_lmxy;	// QVR: ... and its texel in lightmap_texture (2 a slot: brush_reserve.lmxy)
static int		brush_reserve_xblocks;	// QVR (geomodcap): the lightmap's blocks a row (set at a map's load: the most slots') // seat-shared: the one lightmap's
static int		brush_reserve_room;		// QVR (geomodcap): ... the most slots its height allows (0: not set yet) // seat-shared: the one lightmap's
static qboolean	brush_reserve_growing;	// QVR (geomodcap): R_BuildLightmaps from R_RuntimeBrushRebuild (the row kept) // seat-shared: the one lightmap's
// QVR (brushgrow): the height the vertices' lightmap coordinates are divided by: the texture's when the vertices were
// made (a load, a rebuild); a growth in place makes the texture taller and leaves the vertices, the shaders scaling
// their v by this over lightmap_height (R_LightmapVScale: the frame data's LightmapScale)
int				lightmap_vheight; // seat-shared: the one lightmap's
static int		*gl_bmodel_litcmd_cap;	// QVR (brushgrow): each lit command's indices at most (C4v), for a growth in place
// QVR (brushgrow): the lightmap's blocks at most (the map's and the most slots': set at its load); the rows lightmap_data
// and lux_data have room for (calloc'd at once for the most slots' height: untouched pages, so a growth in place neither
// copies nor clears them)
static int		brush_reserve_maxblocks; // seat-shared: the one lightmap's
static int		lightmap_caprows; // seat-shared: the one lightmap's
// QVR END


/*
===============
R_TextureAnimation

Returns the proper texture for a given time and base texture
===============
*/
texture_t *R_TextureAnimation (texture_t *base, int frame)
{
	int		relative;
	int		count;

	if (frame)
		if (base->alternate_anims)
			base = base->alternate_anims;

	if (!base->anim_total)
		return base;

	// QVR BEGIN: mp_fuzz: a damaged svc_time draws frame 0
	{
		// QVR: a damaged server message's time (svc_time: negative, huge or NaN; mp_fuzz) made `relative` negative, no
		// frame of the cycle matched it and the game ended in Sys_Error ("infinite cycle"): such a time draws frame 0
		double tenths = cl.time * 10.0;
		if (!(tenths >= 0.0 && tenths < 2147483647.0))
			tenths = 0.0;
		relative = (int)tenths % base->anim_total;
	}
	// QVR END

	count = 0;
	while (base->anim_min > relative || base->anim_max <= relative)
	{
		base = base->anim_next;
		if (!base)
			Sys_Error ("R_TextureAnimation: broken cycle");
		if (++count > 100)
			Sys_Error ("R_TextureAnimation: infinite cycle");
	}

	return base;
}

/*
=============================================================

	LIGHTMAPS

=============================================================
*/

/*
==================
Chart_Init
==================
*/
static void Chart_Init (chart_t *chart, int width, int height)
{
	if (chart->width != width)
	{
		chart->allocated = (int *)VR_HeapRealloc (chart->allocated, sizeof (chart->allocated[0]) * width); // QVR: the engine's counted heap (vr/vr_alloccount.h)
		if (!chart->allocated)
			Sys_Error ("Chart_Init: could not allocate %" SDL_PRIu64 " bytes", (uint64_t) (sizeof (chart->allocated[0]) * width));
	}
	memset (chart->allocated, 0, sizeof (chart->allocated[0]) * width);
	chart->width = width;
	chart->height = height;
	chart->x = 0;
	chart->reverse = false;
}

/*
==================
Chart_Add
==================
*/
static qboolean Chart_Add (chart_t *chart, int w, int h, short *outx, short *outy)
{
	int i, x, y;
	if (chart->width < w || chart->height < h)
		Sys_Error ("Chart_Add: block too large %dx%d, max is %dx%d", w, h, chart->width, chart->height);

	// advance horizontally, reversing direction at the edges
	if (chart->reverse)
	{
		if (chart->x < w)
		{
			chart->x = 0;
			chart->reverse = false;
			goto forward;
		}
	reverse:
		x = chart->x - w;
		chart->x = x;
	}
	else
	{
		if (chart->x + w > chart->width)
		{
			chart->x = chart->width;
			chart->reverse = true;
			goto reverse;
		}
	forward:
		x = chart->x;
		chart->x += w;
	}

	// find lowest unoccupied vertical position
	y = 0;
	for (i = 0; i < w; i++)
		y = q_max (y, chart->allocated[x + i]);
	if (y + h > chart->height)
		return false;

	// update vertical position for each column
	for (i = 0; i < w; i++)
		chart->allocated[x + i] = y + h;

	*outx = x;
	*outy = y;

	return true;
}

/*
========================
AllocBlock -- returns a texture number and the position inside it
========================
*/
static int AllocBlock (int w, int h, short *x, short *y)
{
	int		texnum;

	// ericw -- rather than searching starting at lightmap 0 every time,
	// start at the last lightmap we allocated a surface in.
	// This makes AllocBlock much faster on large levels (can shave off 3+ seconds
	// of load time on a level with 180 lightmaps), at a cost of not quite packing
	// lightmaps as tightly vs. not doing this (uses ~5% more lightmaps)
	for (texnum=last_lightmap_allocated ; texnum<MAX_SANITY_LIGHTMAPS ; texnum++)
	{
		if (texnum == lightmap_count)
		{
			lightmap_count++;
			lightmaps = (lightmap_t *) VR_HeapRealloc(lightmaps, sizeof(*lightmaps)*lightmap_count); // QVR: the engine's counted heap
			memset(&lightmaps[texnum], 0, sizeof(lightmaps[texnum]));
			// as we're only tracking one texture, we don't need multiple copies any more.
			Chart_Init (&lightmap_chart, LMBLOCK_WIDTH, LMBLOCK_HEIGHT);
			// reserve 1 texel for unlit water surfaces in maps with lit water
			if (lightmap_count == 1)
			{
				lightmap_chart.x = 1;
				lightmap_chart.allocated[0] = 1;
			}
		}

		if (!Chart_Add (&lightmap_chart, w, h, x, y))
			continue;

		last_lightmap_allocated = texnum;
		return texnum;
	}

	Sys_Error ("AllocBlock: full");
	return 0; //johnfitz -- shut up compiler
}

/*
========================
R_NumLightmapTaps -- QVR: Vulkan lightmap storage
========================
*/
static int R_NumLightmapTaps (const msurface_t *surf) // QVR: Vulkan lightmap storage
{
	if (surf->styles[1] == 255)
		return 1;
	if (surf->styles[2] == 255)
		return 2;
	return 3;
}

/*
========================
R_FillSurfaceLightmap -- QVR: Vulkan lightmap storage
========================
*/
static void R_FillSurfaceLightmap (msurface_t *surf, const byte *src) // QVR: Vulkan lightmap storage
{
	lightmap_t	*lm;
	int			smax, tmax;
	int			xofs, yofs;
	int			map;
	unsigned	*dst; // QVR: src is the caller's, checked against its BSP
	int			s, t, facesize;

	if (!cl.worldmodel->lightdata || !src || surf->styles[0] == 255) // QVR: src, as above
		return;

	lm = &lightmaps[surf->lightmaptexturenum];
	smax = (surf->extents[0]>>4)+1;
	tmax = (surf->extents[1]>>4)+1;
	xofs = lm->xofs + surf->light_s;
	yofs = lm->yofs + surf->light_t;
	facesize = smax * tmax * 3;

	dst = lightmap_data + yofs * lightmap_width + xofs; // QVR: src, as above

	if (surf->styles[1] == 255) // single lightstyle
	{
		for (t = 0; t < tmax; t++, dst += lightmap_width)
			for (s = 0; s < smax; s++, src += 3)
				dst[s] = src[0] | (src[1] << 8) | (src[2] << 16) | 0xff000000u;
	}
	else if (surf->styles[2] == 255) // 2 lightstyles
	{
		for (t = 0; t < tmax; t++, dst += lightmap_width)
		{
			for (s = 0; s < smax; s++, src += 3)
			{
				dst[s       ] = src[0           ] | (src[1           ] << 8) | (src[2           ] << 16) | 0xff000000u;
				dst[s + smax] = src[0 + facesize] | (src[1 + facesize] << 8) | (src[2 + facesize] << 16) | 0xff000000u;
			}
		}
	}
	else // 3 or 4 lightstyles
	{
		for (t = 0; t < tmax; t++, dst += lightmap_width)
		{
			for (s = 0; s < smax; s++, src += 3)
			{
				const byte *mapsrc = src;
				unsigned r = 0, g = 0, b = 0;
				for (map = 0; map < 4 && surf->styles[map] != 255; map++, mapsrc += facesize)
				{
					r |= mapsrc[0] << (map << 3);
					g |= mapsrc[1] << (map << 3);
					b |= mapsrc[2] << (map << 3);
				}
				dst[s           ] = r;
				dst[s + smax    ] = g;
				dst[s + smax * 2] = b;
			}
		}
	}
}

/*
==================
R_FreeLightmapData -- QVR: Vulkan lightmap storage
==================
*/
static void R_FreeLightmapData (void) // QVR: Vulkan lightmap storage
{
	if (lightmap_data)
	{
		VR_HeapFree (lightmap_data); // QVR: the engine's counted heap
		lightmap_data = NULL;
	}
	if (lightmaps)
	{
		VR_HeapFree (lightmaps); // QVR: the engine's counted heap
		lightmaps = NULL;
	}

	VEC_CLEAR (lit_surfs);

	VR_HeapFree (lux_data); // QVR
	lux_data = NULL;
	lux_texture = NULL;
	lightmap_texture = NULL; // freed by the texture manager
	last_lightmap_allocated = 0;
	lightmap_count = 0;
	lightmap_width = 0;
	lightmap_height = 0;
	lightmap_caprows = 0; // QVR (brushgrow)
	num_lightmap_samples = 0;
}

// QVR BEGIN: a lit face and the BSP it belongs to (lit_surface_t)
static qmodel_t *R_LitModel (int index)
{
	return cl.model_precache[lit_surfs[index].model];
}

static msurface_t *R_LitSurface (int index)
{
	return &R_LitModel (index)->surfaces[lit_surfs[index].face];
}
// QVR END

/*
==================
R_PackLitSurfaces -- QVR: Vulkan lightmap storage
==================
*/
static void R_PackLitSurfaces (void) // QVR: Vulkan lightmap storage
{
	int			i, j, k, pass, bins[256];
	int			maxblack[2] = {0, 0};
	short		blackofs[2];
	int			blacklm;
	msurface_t *surf;
	// QVR BEGIN (questrender): the faces the light tool left without a lightmap (no light reached them: a dark room's) get
	// blocks of their own, black, not one shared block, in a lit map: the dynamic lights summed into the lightmap
	// (vr_gl_world_dlmap, the Standalone preset) light each face at its own texels; sharing, those faces stayed black
	// under the flashlight (vrtutorial's dark course: 83% of its faces)
	qboolean	own_black = cl.worldmodel->lightdata != NULL;
	// QVR END

	// generate surface list
	for (j=1 ; j<MAX_MODELS ; j++)
	{
		qmodel_t *m = cl.model_precache[j];
		if (!m)
			break;
		if (m->name[0] == '*')
			continue;
		for (i=0, surf=m->surfaces ; i<m->numsurfaces ; i++, surf++)
		{
			int w, h;
			if (surf->flags & SURF_DRAWTILED)
				continue;

			w = (surf->extents[0]>>4)+1;
			h = (surf->extents[1]>>4)+1;
			if (!surf->samples && !own_black) // QVR: questrender: the unlit faces' own black blocks in a lit map (own_black)
			{
				maxblack[0] = q_max (maxblack[0], w);
				maxblack[1] = q_max (maxblack[1], h);
			}
			w *= R_NumLightmapTaps (surf); // QVR: Vulkan lightmap storage
			w = q_min (w, 255);

			// use light_s temporarily as a sort key
			surf->light_s = Interleave (w, h) ^ 0xffffu;
			const lit_surface_t ref = {j, i}; // QVR: its BSP kept (lit_surface_t)
			VEC_PUSH (lit_surfs, ref);
		}
	}

	blacklm = AllocBlock (maxblack[0]+1, maxblack[1]+1, &blackofs[0], &blackofs[1]);

	if (VEC_SIZE (lit_surfs) == 0)
		return;

	lit_surf_order[0] = (int *) VR_HeapRealloc (lit_surf_order[0], sizeof (lit_surf_order[0][0]) * VEC_SIZE (lit_surfs)); // QVR: the engine's counted heap
	lit_surf_order[1] = (int *) VR_HeapRealloc (lit_surf_order[1], sizeof (lit_surf_order[1][0]) * VEC_SIZE (lit_surfs)); // QVR: the engine's counted heap

	if (!lit_surf_order[0] || !lit_surf_order[1])
		Sys_Error ("R_PackLitSurfaces: out of memory (%" SDL_PRIu64 " surfs)", (uint64_t) VEC_SIZE (lit_surfs)); // QVR: Vulkan lightmap storage

	for (i = 0, j = VEC_SIZE (lit_surfs); i < j; i++)
		lit_surf_order[0][i] = i;

	// generate surface order (radix sort: 2 passes x 8-bits)
	for (pass = 0; pass < 2; pass++)
	{
		memset (bins, 0, sizeof (bins));

		// count keys
		for (i = 0, j = VEC_SIZE (lit_surfs); i < j; i++)
		{
			int idx = lit_surf_order[pass][i];
			surf = R_LitSurface (idx); // QVR: lit_surface_t
			k = surf->light_s & 255;
			++bins[k];
		}

		// generate offsets (prefix sum)
		for (i = 0, j = 0; i < countof(bins); i++)
		{
			int tmp = bins[i];
			bins[i] = j;
			j += tmp;
		}

		// reorder
		for (i = 0, j = VEC_SIZE (lit_surfs); i < j; i++)
		{
			int idx = lit_surf_order[pass][i];
			surf = R_LitSurface (idx); // QVR: lit_surface_t
			k = surf->light_s & 255;
			surf->light_s >>= 8;
			lit_surf_order[pass ^ 1][bins[k]++] = idx;
		}
	}

	// pack surfaces in sort order
	for (i = 0, j = VEC_SIZE (lit_surfs); i < j; i++)
	{
		int smax, tmax;

		surf = R_LitSurface (lit_surf_order[0][i]); // QVR: lit_surface_t
		smax = (surf->extents[0]>>4)+1;
		tmax = (surf->extents[1]>>4)+1;
		smax *= R_NumLightmapTaps (surf); // QVR: Vulkan lightmap storage
		num_lightmap_samples += smax * tmax;

		if (surf->samples || own_black) // QVR: questrender: the unlit faces' own black blocks in a lit map (own_black)
		{
			surf->lightmaptexturenum = AllocBlock (smax, tmax, &surf->light_s, &surf->light_t);
		}
		else
		{
			surf->lightmaptexturenum = blacklm;
			surf->light_s = blackofs[0];
			surf->light_t = blackofs[1];
		}
	}
}

/*
==================
R_BuildLightmaps -- called at level load time -- QVR: Vulkan lightmap storage

Builds the lightmap texture
with all the surfaces from all brush models
==================
*/
void R_BuildLightmaps (void) // QVR: Vulkan lightmap storage
{
	int			i, j, xblocks, yblocks, lmsize;
	lightmap_t	*lm;
	// QVR BEGIN (perfnight_pc): a growth keeps the texels it had (the same row of blocks: the old rows are the new ones'
	// first, the map's blocks and the slots there before where they were) instead of filling every lit surface again
	// (35-67 ms of each growth on vrstart). Its slots' rectangles are written again after (writeSlots).
	unsigned	*kept_data = NULL, *kept_lux = NULL;
	int			kept_w = 0, kept_h = 0;
	// QVR END

	r_framecount = 1; // no dlightcache

	// QVR BEGIN (perfnight_pc): the growth's texels taken before they are freed
	if (brush_reserve_growing && lightmap_data)
	{
		kept_data = lightmap_data;
		kept_lux = lux_data;
		kept_w = lightmap_width;
		kept_h = lightmap_height;
		lightmap_data = NULL;
		lux_data = NULL;
	}
	// QVR END

	//Spike -- wipe out all the lightmap data (johnfitz -- the gltexture objects were already freed by Mod_ClearAll)
	R_FreeLightmapData ();

	// allocate lightmap blocks
	R_PackLitSurfaces ();
	// QVR BEGIN (geomodcap): at a map's load, the texture's row of blocks as wide as the map's blocks and the most slots'
	// need (kept as the reserve grows: the blocks there before stay where they were), and the most slots its height
	// then allows
	if (!brush_reserve_growing)
	{
		const int perblock = (LMBLOCK_WIDTH / QVR_BRUSH_SLOT_LMW) * (LMBLOCK_HEIGHT / QVR_BRUSH_SLOT_LMH);
		int most;
		brush_reserve_room = 0;
		most = R_RuntimeBrushSlotsFor (VR_RuntimeBrushSlotsMax ());
		brush_reserve_xblocks = (int) ceil (sqrt (lightmap_count + 1 + (most + perblock - 1) / perblock));
		brush_reserve_xblocks = q_max (1, q_min (brush_reserve_xblocks, gl_max_texture_size / LMBLOCK_WIDTH));
		brush_reserve_room = q_max (0, (brush_reserve_xblocks * (gl_max_texture_size / LMBLOCK_HEIGHT) - lightmap_count - 1) * perblock);
		brush_reserve_maxblocks = lightmap_count + 1 + (most + perblock - 1) / perblock; // QVR (brushgrow)
	}
	// QVR END
	// QVR BEGIN: the runtime brushes' lightmap rectangles (vr/vr_brushes.cpp), one a slot, after the map's own
	memset (&brush_reserve, 0, sizeof (brush_reserve));
	VR_HeapFree (brush_reserve_lmblock);
	VR_HeapFree (brush_reserve_lmxy);
	brush_reserve_lmblock = NULL;
	brush_reserve_lmxy = NULL;
	brush_reserve.slots = R_RuntimeBrushSlotsFor (VR_RuntimeBrushSlots ());
	if (brush_reserve.slots > 0)
	{
		brush_reserve_lmblock = (short *) VR_HeapCalloc (brush_reserve.slots * 3, sizeof (short));
		brush_reserve_lmxy = (int *) VR_HeapCalloc (brush_reserve.slots * 2, sizeof (int));
		if (!brush_reserve_lmblock || !brush_reserve_lmxy)
			Sys_Error ("R_BuildLightmaps: out of memory for %d runtime brush slots", brush_reserve.slots);
		for (i = 0; i < brush_reserve.slots; i++)
			brush_reserve_lmblock[i * 3] = (short) AllocBlock (QVR_BRUSH_SLOT_LMW, QVR_BRUSH_SLOT_LMH,
				&brush_reserve_lmblock[i * 3 + 1], &brush_reserve_lmblock[i * 3 + 2]);
	}
	// QVR END

	// determine combined texture size and allocate memory for it
	xblocks = (int) ceil (sqrt (lightmap_count));
	xblocks = q_max (xblocks, brush_reserve_xblocks); // QVR (geomodcap): the row set at the map's load
	yblocks = (lightmap_count + xblocks - 1) / xblocks;
	lightmap_width = xblocks * LMBLOCK_WIDTH;
	lightmap_height = yblocks * LMBLOCK_HEIGHT;
	lightmap_vheight = lightmap_height; // QVR (brushgrow): the vertices made after this, at this height
	lmsize = lightmap_width * lightmap_height;
	if (q_max(lightmap_width, lightmap_height) > gl_max_texture_size)
	{
		// dimensions get zero-ed out in R_FreeLightmapData, save them for the error message // QVR: Vulkan lightmap storage
		int w = lightmap_width;
		int h = lightmap_height;
		R_FreeLightmapData (); // QVR: Vulkan lightmap storage
		Host_Error ("Lightmap texture overflow: needed %dx%d, max is %dx%d\n", w, h, gl_max_texture_size, gl_max_texture_size);
	}

	Con_DPrintf (
		"Lightmap size:   %d x %d (%d/%d blocks)\n"
		"Lightmap memory: %.1lf MB (%.1lf%% efficiency)\n",
		lightmap_width, lightmap_height, lightmap_count, xblocks * yblocks,
		(lightmap_bytes * lmsize) / (float)0x100000, 100.0 * num_lightmap_samples / lmsize
	);

	// QVR BEGIN (brushgrow): room for the most slots' rows (lightmap_caprows: pages untouched until a growth writes there)
	lightmap_caprows = q_max (lightmap_height, q_min ((gl_max_texture_size / LMBLOCK_HEIGHT) * LMBLOCK_HEIGHT,
		(brush_reserve_maxblocks + xblocks - 1) / xblocks * LMBLOCK_HEIGHT));
	lightmap_data = (unsigned *) VR_HeapCalloc ((size_t) lightmap_width * lightmap_caprows, sizeof (*lightmap_data)); // QVR: the engine's counted heap
	// QVR END
	if (!lightmap_data)
		Sys_Error ("R_BuildLightmaps: out of memory on %" SDL_PRIu64 " bytes", (uint64_t)(lmsize * sizeof (*lightmap_data))); // QVR: Vulkan lightmap storage

	// compute offsets for each lightmap block
	for (i=0; i<lightmap_count; i++)
	{
		lm = &lightmaps[i];
		lm->xofs = (i % xblocks) * LMBLOCK_WIDTH;
		lm->yofs = (i / xblocks) * LMBLOCK_HEIGHT;
	}

	// fill reserved texel
	lightmap_data[0] = 0xff808080u;

	// unlit map? fill with 50% grey
	if (!cl.worldmodel->lightdata)
		for (i = 1; i < lmsize; i++)
			lightmap_data[i] = 0xff808080u;

	// fill lightmap samples
	// QVR (perfnight_pc): a growth's kept rows copied (developer 2: filled as before, then compared, below)
	if (kept_data && (kept_w != lightmap_width || kept_h > lightmap_height))
	{
		VR_HeapFree (kept_data); // (not a prefix: filled as at a load)
		VR_HeapFree (kept_lux);
		kept_data = kept_lux = NULL;
	}
	if (kept_data && developer.value < 2)
		memcpy (lightmap_data, kept_data, (size_t) kept_w * kept_h * sizeof (*lightmap_data));
	else
		for (i = 0, j = VEC_SIZE (lit_surfs); i < j; i++)
		{
			const qmodel_t *owner = R_LitModel (i);
			msurface_t *surf = R_LitSurface (i);
			const byte *cached = surf->samples;
			const byte *lux = surf->luxsamples;
			const byte *src = Mod_BindSurfaceLighting (owner, surf);
			if (src != cached || lux != surf->luxsamples)
				Con_Warning ("%s face %d: light sample address changed (offset %d, RGB %p -> %p, lux %p -> %p)\n",
					owner->name, lit_surfs[i].face, surf->lightofs, (void *)cached, (void *)src, (void *)lux, (void *)surf->luxsamples);
			R_FillSurfaceLightmap (surf, src);
		}

	// QVR BEGIN: the runtime brushes' rectangles, grey until a brush's light is written there
	if (brush_reserve.slots > 0)
	{
		int s, x, y;
		brush_reserve.lmwidth = lightmap_width;
		brush_reserve.lmheight = lightmap_vheight; // QVR (brushgrow): the vertices' divisor
		brush_reserve.lmxy = brush_reserve_lmxy;
		for (s = 0; s < brush_reserve.slots; s++)
		{
			const lightmap_t *slm = &lightmaps[brush_reserve_lmblock[s * 3]];
			brush_reserve_lmxy[s * 2] = slm->xofs + brush_reserve_lmblock[s * 3 + 1];
			brush_reserve_lmxy[s * 2 + 1] = slm->yofs + brush_reserve_lmblock[s * 3 + 2];
			for (y = 0; y < QVR_BRUSH_SLOT_LMH; y++)
				for (x = 0; x < QVR_BRUSH_SLOT_LMW; x++)
					lightmap_data[(brush_reserve_lmxy[s * 2 + 1] + y) * lightmap_width + brush_reserve_lmxy[s * 2] + x] = 0xff808080u;
		}
	}
	if (kept_data && developer.value >= 2) // QVR (perfnight_pc): the copy's proof: the kept rows against the fill's
	{
		// perfnight_pc2: and the differing texels outside the surfaces whose relight is fading in (vr_worldrelight.cpp:
		// the kept rows have the fade's step, the shown one; a fill has its end, which the fade then writes) counted apart
		int s, x, y, differ = 0, unexplained = 0, fading, f;
		int *rects;
		for (s = 0; s < brush_reserve.slots; s++)
			if (brush_reserve_lmxy[s * 2 + 1] + QVR_BRUSH_SLOT_LMH <= kept_h)
				for (y = 0; y < QVR_BRUSH_SLOT_LMH; y++)
					for (x = 0; x < QVR_BRUSH_SLOT_LMW; x++)
						kept_data[(brush_reserve_lmxy[s * 2 + 1] + y) * kept_w + brush_reserve_lmxy[s * 2] + x] = 0xff808080u;
		for (i = 0; i < kept_w * kept_h; i++)
			differ += kept_data[i] != lightmap_data[i];
		fading = VR_WorldRelightFading (NULL, 0);
		rects = (int *) VR_HeapCalloc (q_max (fading, 1) * 4, sizeof (int));
		if (rects)
		{
			VR_WorldRelightFading (rects, fading);
			for (f = 0; f < fading; f++) // (a fading rectangle's texels made equal: what is left is unexplained)
				for (y = rects[f * 4 + 1]; y < rects[f * 4 + 1] + rects[f * 4 + 3] && y < kept_h; y++)
					for (x = rects[f * 4]; x < rects[f * 4] + rects[f * 4 + 2] && x < kept_w; x++)
						kept_data[y * kept_w + x] = lightmap_data[y * lightmap_width + x];
			for (i = 0; i < kept_w * kept_h; i++)
				unexplained += kept_data[i] != lightmap_data[i];
			VR_HeapFree (rects);
		}
		Con_Printf ("brushes: growth's kept lightmap rows: %d of %d texels differ from a fill; %d outside the %d fading "
			"relit surfaces\n", differ, kept_w * kept_h, unexplained, fading);
	}

	// QVR: the light's directions (deluxemaps: the world's .lux), in a texture laid out as the lightmap's
	if (cl.worldmodel->luxdata)
	{
		lux_data = (unsigned *) VR_HeapCalloc ((size_t) lightmap_width * lightmap_caprows, sizeof (*lux_data)); // QVR (brushgrow): as lightmap_data
		if (!lux_data)
			Sys_Error ("R_BuildLightmaps: out of memory on %" SDL_PRIu64 " bytes", (uint64_t)(lmsize * sizeof (*lux_data)));
		if (kept_lux && developer.value < 2) // QVR (perfnight_pc): a growth's kept rows (as the lightmap's)
			memcpy (lux_data, kept_lux, (size_t) kept_w * kept_h * sizeof (*lux_data));
		else
			for (i = 0, j = VEC_SIZE (lit_surfs); i < j; i++)
				VR_FillSurfaceLux (R_LitSurface (i), lux_data, lightmap_width);
		if (brush_reserve.slots > 0) // QVR: the runtime brushes' rectangles: the light straight on, until theirs is written
		{
			int s, x, y;
			for (s = 0; s < brush_reserve.slots; s++)
				for (y = 0; y < QVR_BRUSH_SLOT_LMH; y++)
					for (x = 0; x < QVR_BRUSH_SLOT_LMW; x++)
						lux_data[(brush_reserve_lmxy[s * 2 + 1] + y) * lightmap_width + brush_reserve_lmxy[s * 2] + x] = 0xffff8080u;
		}
		lux_texture = TexMgr_LoadImage (cl.worldmodel, "luxmap", lightmap_width, lightmap_height,
			SRC_LIGHTMAP, (byte *)lux_data, "", (src_offset_t)lux_data,
			TEXPREF_ALPHA | TEXPREF_LINEAR | TEXPREF_NOPICMIP);
	}
	VR_HeapFree (kept_data); // QVR (perfnight_pc)
	VR_HeapFree (kept_lux);
	// QVR END

	lightmap_texture =
		TexMgr_LoadImage (cl.worldmodel, "lightmap", lightmap_width, lightmap_height,
			SRC_LIGHTMAP, (byte *)lightmap_data, "", (src_offset_t)lightmap_data,
			TEXPREF_ALPHA | TEXPREF_LINEAR | TEXPREF_NOPICMIP
		);

	//johnfitz -- warn about exceeding old limits
	//GLQuake limit was 64 textures of 128x128. Estimate how many 128x128 textures we would need
	//given that we are using lightmap_count of LMBLOCK_WIDTH x LMBLOCK_HEIGHT
	i = lightmap_count * ((LMBLOCK_WIDTH / 128) * (LMBLOCK_HEIGHT / 128));
	if (i > 64)
		Con_DWarning("%i lightmaps exceeds standard limit of 64.\n",i);
	//johnfitz
}

/*
=============================================================

	VBO support

=============================================================
*/

// QVR BEGIN
// The brush models' buffers (vr/vr_brush_draw.h). Three frames are in flight and one buffer of each kind serves them all: a write
// (qvk_buffer_write) is a copy at the head of the frame that asks for it, which the core orders behind the frames before it, so
// those have read the old bytes. Only a write to what this very frame has recorded draws from would be wrong, and the brushes'
// slots never are that (R_RuntimeBrushUpload); the core's checker says so if one is.
qvk_buffer gl_bmodel_vbo;
size_t gl_bmodel_vbo_size = 0;

qvk_buffer gl_bmodel_ibo;
size_t gl_bmodel_ibo_size = 0;
qvk_buffer gl_bmodel_indirect_buffer;
size_t gl_bmodel_indirect_buffer_size = 0;
qvk_buffer gl_bmodel_surf_buffer;
qvk_buffer gl_bmodel_marksurf_buffer;
uint32_t gl_bmodel_marksurf_buffer_size = 0;
// the bound path's world textures in arrays (vr/vr_worldarrays.cpp, r_world.c): each vertex's command (its
// model's texture: firstcmd + its index), and each command's indices at most (-1: a runtime brush's slot or group
// command, its count the copy's in gl_bmodel_cmds: geomodbatch)
qvk_buffer gl_bmodel_vertcmd_buffer;
int *gl_bmodel_cmdcap = NULL;
int gl_bmodel_numcmds = 0;
// QVR: the bound path's copy of the indirect commands as made (qfov3: the brush models' never change; the world's and
// the lit ones are the cull's, and only their firstIndex holds here), gl_bmodel_cmds_count of them: r_world.c's draws
// without the gather take a multi-instance call's command from it
bmodel_draw_indirect_t *gl_bmodel_cmds = NULL;
int gl_bmodel_cmds_count = 0;
int gl_bmodel_buildserial = 0; // QVR: counts the commands' builds and deletes (r_world.c's kept merge plans: another map's)
// QVR: the world's lit commands (C4v, under the ES profile only; vr_gl_world_unlit 2): a second command for each of the
// world's solid and fence textures, after every other command, whose indices (a copy of the world's ranges after
// every other index) the GPU's cull fills with the surfaces a dynamic light touches; the first command (-1: none)
int gl_bmodel_litcmd_first = -1;
int gl_bmodel_litcmd_count = 0;
// The views' index regions, behind the static indices (R_WorldIndexRegions): how many the buffer has room for, and what one
// holds: the indices of the commands before the first other brush model's, then the lit commands'
static int		bmodel_regions;			// seat-shared: the one map's buffer, every seat's views counted
static uint32_t	bmodel_culledindexes;	// seat-shared: the map's
static uint32_t	bmodel_litindexes;		// seat-shared: the map's
static bool		bmodel_splitforms;		// seat-shared: what the map's buffers were made for (R_WorldSplitForms)

bool R_WorldInArrays (void)
{
	return qvk_device ()->tiler;
}

bool R_WorldSplitForms (void)
{
	return bmodel_splitforms;
}

/*
==================
R_WorldIndexRegions, R_WorldIndexRegion

The index buffer with a region for each of a frame's culled views behind its static part. The regions' own content is worth
nothing: a buffer made again (more views, more brushes) loses it, so whoever counts the views does it before his first cull.
==================
*/
// A region is bound to the cull alone, as storage: it begins on 256 bytes, the most a device asks for.
static uint32_t R_RegionAligned (uint32_t indexes)
{
	return (indexes + 63u) & ~63u;
}

static uint32_t R_RegionIndexes (void)
{
	return R_RegionAligned (bmodel_culledindexes + bmodel_litindexes);
}

static uint32_t R_RegionsStart (void)
{
	return R_RegionAligned ((uint32_t) (gl_bmodel_ibo_size / sizeof (uint32_t)));
}

static uint32_t R_RegionsBytes (int views) // the whole buffer's, with that many
{
	return (R_RegionsStart () + (uint32_t) views * R_RegionIndexes ()) * (uint32_t) sizeof (uint32_t);
}

void R_WorldIndexRegions (int views)
{
	if (views <= bmodel_regions || !gl_bmodel_ibo.id)
		return;
	// Later rounds (desk, spectator, additional seats) may extend this frame.
	const int grow = q_max (views, bmodel_regions + (bmodel_regions + 1) / 2);
	const uint64_t room = UINT32_MAX / sizeof (uint32_t) - R_RegionsStart ();
	if ((uint64_t) views * R_RegionIndexes () > room)
		Sys_Error ("World index regions exceed the buffer limit");
	bmodel_regions = (uint64_t) grow * R_RegionIndexes () <= room ? grow : views;
	qvk_buffer_grow (&gl_bmodel_ibo, R_RegionsBytes (bmodel_regions));
}

qvr_index_region_t R_WorldIndexRegion (int view)
{
	const uint32_t	start = R_RegionsStart () + (uint32_t) view * R_RegionIndexes ();
	const uint32_t	litfirst = (uint32_t) (brush_reserve.firstindex + brush_reserve.slots * QVR_BRUSH_SLOT_INDEXES);

	if (view < 0 || view >= bmodel_regions)
		Sys_Error ("R_WorldIndexRegion: view %d of %d (R_WorldIndexRegions)", view, bmodel_regions);
	return (qvr_index_region_t) {start, start + bmodel_culledindexes - litfirst, start, R_RegionIndexes ()};
}
// QVR END

/*
==================
R_DeleteBModelBuffers -- QVR: Vulkan brush buffers
==================
*/
void R_DeleteBModelBuffers (void) // QVR: Vulkan brush buffers
{
	// QVR BEGIN
	qvk_buffer_destroy (&gl_bmodel_vbo);
	qvk_buffer_destroy (&gl_bmodel_ibo);
	qvk_buffer_destroy (&gl_bmodel_indirect_buffer);
	qvk_buffer_destroy (&gl_bmodel_surf_buffer);
	qvk_buffer_destroy (&gl_bmodel_marksurf_buffer);
	// (the bound path's arrays and the lit commands cleared)
	qvk_buffer_destroy (&gl_bmodel_vertcmd_buffer); // QVR
	VR_WorldArraysClear ();
	VR_HeapFree (gl_bmodel_cmdcap);
	gl_bmodel_cmdcap = NULL;
	gl_bmodel_numcmds = 0;
	VR_HeapFree (gl_bmodel_cmds); // QVR (qfov3)
	gl_bmodel_cmds = NULL;
	gl_bmodel_cmds_count = 0;
	gl_bmodel_buildserial++;
	gl_bmodel_litcmd_first = -1; // QVR
	gl_bmodel_litcmd_count = 0;
	gl_bmodel_vbo_size = 0;
	gl_bmodel_ibo_size = 0;
	gl_bmodel_indirect_buffer_size = 0;
	gl_bmodel_marksurf_buffer_size = 0;
	bmodel_regions = 0;
	// QVR END
}

/*
==================
R_BuildBModelVertexBuffer -- QVR: Vulkan brush buffers

Rebuilds gl_bmodel_vbo with all surfaces from world + all brush models
==================
*/
void R_BuildBModelVertexBuffer (void) // QVR: Vulkan brush buffers
{
	unsigned int	numverts, varray_bytes, varray_index;
	int			i, j, k;
	qmodel_t	*m;
	glvert_t	*varray;
	float		lmscalex = 1.f / 16.f / lightmap_width;
	float		lmscaley = 1.f / 16.f / lightmap_vheight; // QVR (brushgrow): was lightmap_height

// count all verts in all models
	numverts = 0;
	for (j=1 ; j<MAX_MODELS ; j++)
	{
		m = cl.model_precache[j];
		if (!m || m->name[0] == '*' || m->type != mod_brush)
			continue;

		for (i=0 ; i<m->numsurfaces ; i++)
		{
			numverts += m->surfaces[i].numedges;
		}
	}
	brush_reserve.firstvert = numverts; // QVR: the runtime brushes' slots after the map's (zero until written)
	numverts += brush_reserve.slots * QVR_BRUSH_SLOT_VERTS;

// build vertex array
	varray_bytes = sizeof (glvert_t) * numverts;
	varray = (glvert_t *) VR_HeapMalloc (varray_bytes); // QVR: the engine's counted heap
	if (!varray)
		Sys_Error ("R_BuildBModelVertexBuffer: out of memory on %u bytes", varray_bytes);
	memset (varray + brush_reserve.firstvert, 0, sizeof (glvert_t) * (numverts - brush_reserve.firstvert)); // QVR
	varray_index = 0;
	VR_PermDecalsLayout (); // QVR: the world's faces laid out for the permanent decals (vr/vr_permdecals.cpp)
	VR_TreeSwayPrepare (); // QVR: the trees' boughs (vr/vr_treesway.cpp)
	
	for (j=1 ; j<MAX_MODELS ; j++)
	{
		m = cl.model_precache[j];
		if (!m || m->name[0] == '*' || m->type != mod_brush)
			continue;

		for (i = 0; i < m->numsurfaces; i++)
		{
			msurface_t	*fa = &m->surfaces[i];
			texture_t	*texture = m->textures[fa->texinfo->texnum];
			glvert_t	*vert = &varray[varray_index];
			float		texscalex, texscaley, useofs, lmofs;
			medge_t		*r_pedge;
			lightmap_t	*lm;

			if (fa->flags & SURF_DRAWTILED)
			{
				// match old Mod_PolyForUnlitSurface
				if (fa->flags & (SURF_DRAWTURB | SURF_DRAWSKY))
					texscalex = 1.f / 128.f; //warp animation repeats every 128
				else
					texscalex = 1.f / 32.f; //to match r_notexture_mip
				texscaley = texscalex;
				useofs = 0.f; //unlit surfaces don't use the texture offset
				lmofs = 0.f;
				lm = NULL;
			}
			else
			{
				if (fa->flags & SURF_DRAWTURB)
				{
					texscaley = texscalex = 1.f / 128.f; //warp animation repeats every 128
					useofs = 0.f;
				}
				else
				{
					texscalex = 1.f / texture->width;
					texscaley = 1.f / texture->height;
					useofs = 1.f;
				}
				lm = &lightmaps[fa->lightmaptexturenum];
				lmofs = ((fa->extents[0]>>4)+1) / (float)lightmap_width;
			}

			fa->vbo_firstvert = varray_index;
			varray_index += fa->numedges;

			for (k = 0; k < fa->numedges; k++, vert++)
			{
				float	*vec;
				float	s, t;
				int		lindex;

				lindex = m->surfedges[fa->firstedge + k];
				if (lindex > 0)
				{
					r_pedge = &m->edges[lindex];
					vec = m->vertexes[r_pedge->v[0]].position;
				}
				else
				{
					r_pedge = &m->edges[-lindex];
					vec = m->vertexes[r_pedge->v[1]].position;
				}

				s = DotProduct (vec, fa->texinfo->vecs[0]) + fa->texinfo->vecs[0][3] * useofs;
				s *= texscalex;

				t = DotProduct (vec, fa->texinfo->vecs[1]) + fa->texinfo->vecs[1][3] * useofs;
				t *= texscaley;

				VectorCopy (vec, vert->pos);
				// QVR BEGIN: the vertex's swell pin, its face's centre and its permanent decals' texel
				vert->swellpin = 0.f;
				VectorAdd (fa->mins, fa->maxs, vert->centre);
				VectorScale (vert->centre, 0.5f, vert->centre);
				VR_TreeSwayVertex (m, i, &vert->swellpin, vert->centre); // QVR: a bough's root and swing
				VR_PermDecalsVertex (m, i, vec, vert->grime); // QVR: its texel in the permanent decals' layer
				// QVR END
				vert->st[0] = s;
				vert->st[1] = t;

				if (!(fa->flags & SURF_DRAWTILED))
				{
					// match old BuildSurfaceDisplayList

					// Q64 RERELEASE texture shift
					if (texture->shift > 0)
					{
						vert->st[0] /= (2 * texture->shift);
						vert->st[1] /= (2 * texture->shift);
					}

					//
					// lightmap texture coordinates
					//
					s = DotProduct (vec, fa->texinfo->vecs[0]) + fa->texinfo->vecs[0][3];
					s -= fa->texturemins[0];
					s += (fa->light_s + lm->xofs) * 16;
					s += 8;
					s *= lmscalex;

					t = DotProduct (vec, fa->texinfo->vecs[1]) + fa->texinfo->vecs[1][3];
					t -= fa->texturemins[1];
					t += (fa->light_t + lm->yofs) * 16;
					t += 8;
					t *= lmscaley;

					vert->st[2] = s;
					vert->st[3] = t;
					vert->lmofs = lmofs;
					vert->styles = fa->styles[0] | (fa->styles[1] << 8) | (fa->styles[2] << 16) | (fa->styles[3] << 24);
				}
				else
				{
					// first lightmap texel is fullbright
					vert->st[2] = 0.5f / lightmap_width;
					vert->st[3] = 0.5f / lightmap_vheight; // QVR (brushgrow): was lightmap_height
					vert->lmofs = 0.f;
					vert->styles = ~0u;
				}
			}
		}
	}

// upload to GPU
	gl_bmodel_vbo_size = varray_bytes;
	gl_bmodel_vbo = qvk_buffer_create ("brushverts", varray_bytes, varray);
	VR_HeapFree (varray); // QVR: the engine's counted heap
}

/*
===============
CompareMarkSurface
===============
*/
static int CompareMarkSurface (const void *pa, const void *pb)
{
	msurface_t *sa = &cl.worldmodel->surfaces[((bmodel_gpu_marksurf_t *)pa)->surfindex];
	msurface_t *sb = &cl.worldmodel->surfaces[((bmodel_gpu_marksurf_t *)pb)->surfindex];
	return sb->numedges - sa->numedges;
}

// QVR BEGIN: quest90
/*
===============
R_FindStillBModels

The map's brush models that never move: a func_illusionary's with no origin, angle or name of its own (a still entity from
its spawn on). The hub's pines are ten of them, 62,000 triangles that were sent whole, the back faces and those out of the
view too. Their faces go through the world's cull instead, one by one (world/cull_mark.comp). The split forms alone
(R_WorldSplitForms; the PC's boughs sway: vr/vr_treesway.hpp), and none where they do. `still`: a byte per submodel, zero before.
===============
*/
static void R_FindStillBModels (const qmodel_t *world, byte *still)
{
	const char	*data = world->entities;

	if (!R_WorldSplitForms () || VR_TreeSwayOn () || !data)
		return;
	while ((data = COM_Parse (data)) != NULL && com_token[0] == '{')
	{
		char		key[64];
		int			model = 0;
		qboolean	illusionary = false, own = false;

		while ((data = COM_Parse (data)) != NULL && com_token[0] != '}')
		{
			q_strlcpy (key, com_token, sizeof (key));
			if (!(data = COM_ParseEx (data, CPE_ALLOWTRUNC)))
				return;
			if (!strcmp (key, "model") && com_token[0] == '*')
				model = atoi (com_token + 1);
			else if (!strcmp (key, "classname"))
				illusionary = !strcmp (com_token, "func_illusionary");
			else if (!strcmp (key, "origin") || !strcmp (key, "angle") || !strcmp (key, "angles") || !strcmp (key, "mangle") || !strcmp (key, "targetname"))
				own = true;
		}
		if (illusionary && !own && model > 0 && model < world->numsubmodels)
			still[model] = true;
		if (!data)
			return;
	}
}

static qboolean R_IsStillBModel (const qmodel_t *world, const byte *still, const qmodel_t *m)
{
	const int model = m->name[0] == '*' ? atoi (m->name + 1) : 0;
	return model > 0 && model < world->numsubmodels && still[model];
}

// The commands the GPU's cull fills, from the first: the world's, then the still brush models'.
int R_CulledCommands (void)
{
	return brush_reserve.culledcmds;
}
// QVR END

/*
===============
R_BuildBModelMarkBuffers -- QVR: Vulkan brush buffers
===============
*/
void R_BuildBModelMarkBuffers (void) // QVR: Vulkan brush buffers
{
	int			i, j, k, sum;
	int			numtex = 0, numtris = 0, maxnumtex = 0, nummark = 0;
	int			*texidx = NULL;
	uint32_t	*idx; // QVR: qvk's
	bmodel_gpu_marksurf_t *mark;
	bmodel_draw_indirect_t *cmds;
	bmodel_gpu_surf_t *surfs;
	uint32_t	*vertcmd = NULL; // QVR: the textures' arrays' (gl_bmodel_vertcmd_buffer)
	int			numverts = (int) (gl_bmodel_vbo_size / sizeof (glvert_t)); // QVR
	// QVR BEGIN: quest90: the still brush models: a byte per submodel, the models found and their faces
	const qmodel_t	*world = cl.worldmodel;
	byte		*still;
	qmodel_t	**stillmodels;
	int			numstill = 0, stillfaces = 0;

	if (!world)
		return;
	bmodel_splitforms = qvk_device ()->tiler || VR_LiteForms (VR_SHADER_PCFORM_UNLIT);

	// the commands the cull fills come first: the world's, then the still brush models'
	still = (byte *) VR_HeapCalloc (q_max (world->numsubmodels, 1), 1);
	stillmodels = (qmodel_t **) VR_HeapCalloc (MAX_MODELS, sizeof (stillmodels[0]));
	if (!still || !stillmodels)
		Sys_Error ("R_BuildBModelMarkBuffers: out of memory (%d submodels)", world->numsubmodels);
	R_FindStillBModels (world, still);
	// count bmodel textures and triangles
	for (k = 0; k < 3; k++)
	{
		for (j = 1 ; j < MAX_MODELS; j++)
		{
			qmodel_t *m = cl.model_precache[j];
			if (!m || m->type != mod_brush || VR_IsRuntimeBrushModel (m)) // QVR: a runtime brush is in its slot
				continue;
			if ((m == world ? 0 : R_IsStillBModel (world, still, m) ? 1 : 2) != k)
				continue;
			m->firstcmd = numtex;
			numtex += m->texofs[TEXTYPE_COUNT];
			maxnumtex = q_max (maxnumtex, m->numtextures);
			for (i = 0; i < m->nummodelsurfaces; i++)
				numtris += q_max (m->surfaces[i + m->firstmodelsurface].numedges, 2) - 2;
			if (k == 1)
			{
				stillmodels[numstill++] = m;
				stillfaces += m->nummodelsurfaces;
			}
		}
		if (k == 1)
			brush_reserve.culledcmds = numtex;
	}
	// QVR END
	// QVR BEGIN: the runtime brushes' slots after the map's commands and indices (vr/vr_brushes.cpp)
	brush_reserve.firstcmd = numtex;
	brush_reserve.firstindex = numtris * 3;
	numtex += brush_reserve.slots * QVR_BRUSH_SLOT_CMDS;
	numtris += brush_reserve.slots * QVR_BRUSH_SLOT_INDEXES / 3;
	brush_reserve.firstgroupcmd = numtex; // QVR (geomodcap2): the groups' commands (their pieces' copied), twice the slots'
	numtex += brush_reserve.slots * QVR_BRUSH_SLOT_CMDS * 2;
	// QVR: the world's lit commands after all (C4v; the ES profile's split by surface, r_world.c VR_WorldLitSpheres), and
	// room for the world's indices once more
	gl_bmodel_litcmd_first = -1;
	gl_bmodel_litcmd_count = 0;
	if (R_WorldSplitForms () && cl.worldmodel->texofs[TEXTYPE_CUTOUT + 1] > 0)
	{
		gl_bmodel_litcmd_first = numtex;
		gl_bmodel_litcmd_count = cl.worldmodel->texofs[TEXTYPE_CUTOUT + 1];
		numtex += gl_bmodel_litcmd_count;
		for (i = 0; i < cl.worldmodel->nummodelsurfaces; i++)
			numtris += q_max (cl.worldmodel->surfaces[i + cl.worldmodel->firstmodelsurface].numedges, 2) - 2;
	}
	R_WorldLitLeavesBuild (); // QVR: which lit commands a view's lights can fill (C4w)
	// QVR END

	// count marksurfaces used by worldmodel leafs
	for (i = 0; i < cl.worldmodel->numleafs; i++)
		nummark += cl.worldmodel->leafs[i + 1].nummarksurfaces;
	nummark += stillfaces; // QVR: quest90

	// allocate cpu-side buffers
	gl_bmodel_ibo_size = numtris * 3 * sizeof(idx[0]);
	gl_bmodel_indirect_buffer_size = numtex * sizeof(cmds[0]);
	gl_bmodel_marksurf_buffer_size = nummark * sizeof(mark[0]);
	cmds = (bmodel_draw_indirect_t *) VR_HeapCalloc (numtex, sizeof(cmds[0])); // QVR: the engine's counted heap
	if (!cmds)
		Sys_Error ("R_BuildBModelMarkBuffers: out of memory (%d cmds)", numtex);
	idx = (uint32_t *) VR_HeapCalloc (numtris * 3, sizeof(idx[0])); // QVR: the engine's counted heap
	if (!idx)
		Sys_Error ("R_BuildBModelMarkBuffers: out of memory (%d indices)", numtris * 3);
	mark = (bmodel_gpu_marksurf_t *) VR_HeapCalloc (nummark, sizeof (mark[0])); // QVR: the engine's counted heap
	if (!mark)
		Sys_Error ("R_BuildBModelMarkBuffers: out of memory (%d marksurfs)", nummark);
	surfs = (bmodel_gpu_surf_t *) VR_HeapCalloc (cl.worldmodel->numsurfaces, sizeof(surfs[0])); // QVR: the engine's counted heap
	if (!surfs)
		Sys_Error ("R_BuildBModelMarkBuffers: out of memory (%d surfs)", cl.worldmodel->numsurfaces);
	texidx = (int *) VR_HeapCalloc (maxnumtex, sizeof(texidx[0])); // QVR: the engine's counted heap
	if (!texidx)
		Sys_Error ("R_BuildBModelMarkBuffers: out of memory (%d tex indices)", maxnumtex); // QVR: Vulkan brush buffers

	// fill marksurface data
	for (i = sum = 0; i < cl.worldmodel->numleafs; i++)
	{
		mleaf_t *leaf = &cl.worldmodel->leafs[i + 1];
		uint32_t packedleafsky = (i << 1) | (leaf->contents == CONTENTS_SKY); // QVR
		for (j = 0; j < leaf->nummarksurfaces; j++)
		{
			mark[sum + j].packedleafsky = packedleafsky;
			mark[sum + j].surfindex = leaf->firstmarksurface[j];
		}
		qsort (mark + sum, j, sizeof (*mark), CompareMarkSurface);
		sum += j;
	}

	for (i = 0; i < cl.worldmodel->texofs[TEXTYPE_COUNT]; i++)
		texidx[cl.worldmodel->usedtextures[i]] = i;

	// fill worldmodel surface data
	for (i = 0; i < cl.worldmodel->numsurfaces; i++)
	{
		msurface_t *src = &cl.worldmodel->surfaces[i];
		bmodel_gpu_surf_t *dst = &surfs[i];
		float flip = (src->flags & SURF_PLANEBACK) ? -1.f : 1.f;

		if (src->texinfo->texnum < 0 || src->texinfo->texnum >= cl.worldmodel->numtextures)
			Sys_Error ("R_BuildBModelMarkBuffers: bad texnum %d (total=%d)", src->texinfo->texnum, cl.worldmodel->numtextures); // QVR: Vulkan brush buffers

		memcpy (dst->mins, src->mins, 3 * sizeof (float));
		memcpy (dst->maxs, src->maxs, 3 * sizeof (float));
		dst->plane[0] = src->plane->normal[0] * flip;
		dst->plane[1] = src->plane->normal[1] * flip;
		dst->plane[2] = src->plane->normal[2] * flip;
		dst->plane[3] = src->plane->dist * flip;
		dst->texnum = texidx[src->texinfo->texnum];
		dst->numedges = src->numedges;
		dst->firstvert = src->vbo_firstvert;
	}
	// QVR BEGIN: quest90: the still brush models' faces, in no leaf (QVR_MARK_STILL: tested in every view), each to its
	// model's own command
	for (j = 0; j < numstill; j++)
	{
		const qmodel_t *m = stillmodels[j];
		memset (texidx, 0, sizeof(texidx[0]) * m->numtextures);
		for (i = 0; i < m->texofs[TEXTYPE_COUNT]; i++)
			texidx[m->usedtextures[i]] = i;
		for (i = 0; i < m->nummodelsurfaces; i++)
		{
			const int f = m->firstmodelsurface + i;
			surfs[f].texnum = m->firstcmd + texidx[m->surfaces[f].texinfo->texnum];
			mark[sum].packedleafsky = QVR_MARK_STILL << 1;
			mark[sum++].surfindex = f;
		}
	}
	VR_HeapFree (still);
	VR_HeapFree (stillmodels);
	// QVR END

	// count triangles for each model texture
	for (j = 1 ; j < MAX_MODELS; j++)
	{
		qmodel_t *m = cl.model_precache[j];
		msurface_t *s;
		if (!m || m->type != mod_brush || VR_IsRuntimeBrushModel (m)) // QVR
			continue;

		memset (texidx, 0, sizeof(texidx[0]) * m->numtextures);
		for (i = 0; i < m->texofs[TEXTYPE_COUNT]; i++)
			texidx[m->usedtextures[i]] = i;

		for (i = 0, s = m->surfaces + m->firstmodelsurface; i < m->nummodelsurfaces; i++, s++)
			cmds[m->firstcmd + texidx[s->texinfo->texnum]].count += (q_max (s->numedges, 2) - 2) * 3;
	}
	// QVR BEGIN: C4v: the lit commands' capacities; the bound path's arrays (vr/vr_worldarrays.cpp)
	for (i = 0; i < gl_bmodel_litcmd_count; i++) // QVR: a lit command's indices at most: its texture's (C4v)
		cmds[gl_bmodel_litcmd_first + i].count = cmds[cl.worldmodel->firstcmd + i].count;
	VR_HeapFree (gl_bmodel_litcmd_cap); // QVR (brushgrow): kept for a growth in place (R_RuntimeBrushGrow)
	gl_bmodel_litcmd_cap = NULL;
	if (gl_bmodel_litcmd_count > 0)
	{
		gl_bmodel_litcmd_cap = (int *) VR_HeapCalloc (gl_bmodel_litcmd_count, sizeof (gl_bmodel_litcmd_cap[0]));
		if (!gl_bmodel_litcmd_cap)
			Sys_Error ("R_BuildBModelMarkBuffers: out of memory (%d lit commands)", gl_bmodel_litcmd_count);
		for (i = 0; i < gl_bmodel_litcmd_count; i++)
			gl_bmodel_litcmd_cap[i] = cmds[gl_bmodel_litcmd_first + i].count;
	}

	if (R_WorldInArrays () && numverts > 0) // QVR: the bound path's arrays (vr/vr_worldarrays.cpp): each command's capacity, each vertex's command
	{
		gl_bmodel_numcmds = numtex;
		gl_bmodel_cmdcap = (int *) VR_HeapCalloc (numtex, sizeof (gl_bmodel_cmdcap[0]));
		vertcmd = (uint32_t *) VR_HeapCalloc (numverts, sizeof (vertcmd[0]));
		if (!gl_bmodel_cmdcap || !vertcmd)
			Sys_Error ("R_BuildBModelMarkBuffers: out of memory (%d vertex commands)", numverts);
		for (i = 0; i < brush_reserve.firstcmd; i++)
			gl_bmodel_cmdcap[i] = cmds[i].count;
		// QVR (geomodbatch): the runtime brushes' slot and group commands: -1, their count the copy's (gl_bmodel_cmds,
		// written with them: R_RuntimeBrushUpload, R_RuntimeGroupCommands), so that carved pieces merge as the world's faces
		for (i = brush_reserve.firstcmd; i < brush_reserve.firstgroupcmd + brush_reserve.slots * QVR_BRUSH_SLOT_CMDS * 2; i++)
			gl_bmodel_cmdcap[i] = -1;
		for (i = 0; i < gl_bmodel_litcmd_count; i++) // QVR: the lit commands (C4v)
			gl_bmodel_cmdcap[gl_bmodel_litcmd_first + i] = cmds[gl_bmodel_litcmd_first + i].count;
	}
	// QVR END

	// compute per-drawcall index buffer offsets
	sum = 0;
	for (i = 0; i < numtex; i++)
	{
		cmds[i].firstIndex = sum;
		sum += cmds[i].count;
		cmds[i].instanceCount = 1;
	}

	// build index buffer
	for (j = 1 ; j < MAX_MODELS; j++)
	{
		qmodel_t *m = cl.model_precache[j];
		msurface_t *s;
		if (!m || m->type != mod_brush || VR_IsRuntimeBrushModel (m)) // QVR
			continue;

		memset (texidx, 0, sizeof(texidx[0]) * m->numtextures);
		for (i = 0; i < m->texofs[TEXTYPE_COUNT]; i++)
			texidx[m->usedtextures[i]] = i;

		for (i = 0, s = m->surfaces + m->firstmodelsurface; i < m->nummodelsurfaces; i++, s++)
		{
			bmodel_draw_indirect_t *draw = &cmds[m->firstcmd + texidx[s->texinfo->texnum]];
			if (vertcmd) // QVR: its vertices' command
				for (k = 0; k < s->numedges && s->vbo_firstvert + k < numverts; k++)
					vertcmd[s->vbo_firstvert + k] = m->firstcmd + texidx[s->texinfo->texnum];
			for (k = 2; k < s->numedges; k++)
			{
				idx[draw->firstIndex++] = s->vbo_firstvert;
				idx[draw->firstIndex++] = s->vbo_firstvert + k - 1;
				idx[draw->firstIndex++] = s->vbo_firstvert + k;
			}
		}
	}

	// restore firstIndex values (they get shifted in the previous loop)
	sum = 0;
	for (i = 0; i < numtex; i++)
	{
		cmds[i].firstIndex = sum;
		sum += cmds[i].count;
	}
	// QVR BEGIN: C4v: the lit commands' indices, past the runtime brushes' slots
	for (i = 0, sum = brush_reserve.firstindex + brush_reserve.slots * QVR_BRUSH_SLOT_INDEXES; i < gl_bmodel_litcmd_count; i++)
	{ // QVR: past the runtime brushes' slots (their commands are empty here), empty until the cull fills them (C4v)
		cmds[gl_bmodel_litcmd_first + i].firstIndex = sum;
		sum += cmds[gl_bmodel_litcmd_first + i].count;
		cmds[gl_bmodel_litcmd_first + i].count = 0;
	}
	SDL_assert (gl_bmodel_litcmd_count == 0 || sum <= numtris * 3);
	// QVR END

	// a view's region: what the cull can write (the lit commands' part ends where the last of them does)
	bmodel_culledindexes = brush_reserve.culledcmds < numtex ? cmds[brush_reserve.culledcmds].firstIndex : (uint32_t) brush_reserve.firstindex;
	bmodel_litindexes = gl_bmodel_litcmd_count > 0 ? (uint32_t) (sum - brush_reserve.firstindex - brush_reserve.slots * QVR_BRUSH_SLOT_INDEXES) : 0;
	bmodel_regions = 0;

	// create gpu buffers
	gl_bmodel_indirect_buffer = qvk_buffer_create ("bmodel indirect cmds", (uint32_t) gl_bmodel_indirect_buffer_size, cmds);
	gl_bmodel_ibo = qvk_buffer_create ("bmodel indices", (uint32_t) gl_bmodel_ibo_size, idx);
	gl_bmodel_surf_buffer = qvk_buffer_create ("bmodel surfs", (uint32_t) (sizeof (surfs[0]) * cl.worldmodel->numsurfaces), surfs);
	gl_bmodel_marksurf_buffer = qvk_buffer_create ("bmodel marksurfs", gl_bmodel_marksurf_buffer_size, mark);

	// QVR BEGIN: the bound path's vertex commands (vr/vr_worldarrays.cpp)
	if (vertcmd) // QVR
	{
		gl_bmodel_vertcmd_buffer = qvk_buffer_create ("bmodel vertex commands", (uint32_t) (sizeof (vertcmd[0]) * numverts), vertcmd);
		VR_HeapFree (vertcmd);
		VR_WorldArraysNewMap ();
	}
	// QVR END

	// free cpu-side arrays
	// QVR BEGIN: the engine's counted heap; qfov3: the bound path keeps its commands
	VR_HeapFree (texidx);
	VR_HeapFree (surfs);
	VR_HeapFree (mark);
	VR_HeapFree (idx);
	gl_bmodel_buildserial++; // QVR (qfov3)
	if (R_WorldInArrays ()) // QVR: kept for the draws without the gather (qfov3)
	{
		VR_HeapFree (gl_bmodel_cmds);
		gl_bmodel_cmds = cmds;
		gl_bmodel_cmds_count = numtex;
	}
	else
		VR_HeapFree (cmds);
	// QVR END
}

#include "vr/iw/r_brush_runtime.c" // QVR: the runtime brushes' slots, upload and lightmaps (vr/vr_brushes.cpp) (moved out as it was)
