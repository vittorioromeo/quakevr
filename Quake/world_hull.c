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
// world_hull.c -- BSP queries on a supplied hull or model. No server, seat or VM access.
#include "q_stdinc.h"
#include <string.h>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cvar.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "world_hull.h"
#include "vr/vr_alloccount.h"
#include "vr/vr_api_core.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_content.h"
int SV_HullPointContents (hull_t *hull, int num, vec3_t p);

/*
===============================================================================

HULL BOXES

===============================================================================
*/


// Main-thread scratch. Consume a box immediately, before the next box query.
typedef struct {
    hull_t hull;
    mclipnode_t nodes[6];
    mplane_t planes[6];
} box_scratch_t;
static box_scratch_t box_scratch;

/*
===================
SV_InitBoxHull

Set up the planes and clipnodes so that the six floats of a bounding box
can just be stored out and get a proper hull_t structure.
===================
*/
void SV_InitBoxHull (void)
{
	int		i;
	int		side;

	box_scratch.hull.clipnodes = box_scratch.nodes;
	box_scratch.hull.planes = box_scratch.planes;
	box_scratch.hull.firstclipnode = 0;
	box_scratch.hull.lastclipnode = 5;

	for (i=0 ; i<6 ; i++)
	{
		box_scratch.nodes[i].planenum = i;

		side = i&1;

		box_scratch.nodes[i].children[side] = CONTENTS_EMPTY;
		if (i != 5)
			box_scratch.nodes[i].children[side^1] = i + 1;
		else
			box_scratch.nodes[i].children[side^1] = CONTENTS_SOLID;

		box_scratch.planes[i].type = i>>1;
		box_scratch.planes[i].normal[i>>1] = 1;
	}

}


/*
===================
SV_HullForBox

To keep everything totally uniform, bounding boxes are turned into small
BSP trees instead of being compared directly.
===================
*/
hull_t	*SV_HullForBox (vec3_t mins, vec3_t maxs)
{
	box_scratch.planes[0].dist = maxs[0];
	box_scratch.planes[1].dist = mins[0];
	box_scratch.planes[2].dist = maxs[1];
	box_scratch.planes[3].dist = mins[1];
	box_scratch.planes[4].dist = maxs[2];
	box_scratch.planes[5].dist = mins[2];

	return &box_scratch.hull;
}



/*
===============================================================================

POINT TESTING IN HULLS

===============================================================================
*/

/*
==================
SV_HullPointContents

==================
*/
int SV_HullPointContents (hull_t *hull, int num, vec3_t p)
{
	float		d;
	mclipnode_t	*node; //johnfitz -- was dclipnode_t
	mplane_t	*plane;

	while (num >= 0)
	{
		if (num < hull->firstclipnode || num > hull->lastclipnode)
			Sys_Error ("SV_HullPointContents: bad node number");

		node = hull->clipnodes + num;
		plane = hull->planes + node->planenum;

		if (plane->type < 3)
			d = p[plane->type] - plane->dist;
		else
			d = DoublePrecisionDotProduct (plane->normal, p) - plane->dist;
		if (d < 0)
			num = node->children[1];
		else
			num = node->children[0];
	}

	return num;
}


/*
===============================================================================

LINE TESTING IN HULLS

===============================================================================
*/

#include "vr/iw/world_ftehull.c" // QVR: FTE's hull trace (SV_FteHullCheck: after vkQuake's Q1BSP_RecursiveHullTrace) (moved out as it was)

// QVR BEGIN: FTE's trace or Quake's (SV_HullWalk below)
/*
==================
SV_RecursiveHullCheck

QVR: FTE's trace (above) for a whole move with sv_fte_hulltrace 1, else Quake's
==================
*/
qboolean SV_RecursiveHullCheck (hull_t *hull, int num, float p1f, float p2f, vec3_t p1, vec3_t p2, trace_t *trace)
{
	if (sv_fte_hulltrace.value && p1f == 0.f && p2f == 1.f)
		return SV_FteHullCheck (hull, num, p1, p2, trace);
	if (!SV_QuakeHullCheck (hull, num, p1f, p2f, p1, p2, trace))
	{
		// QVR: classic Quake's DIST_EPSILON backup can snag on a phantom internal split plane at fraction 0
		// on sloped/narrow VR hull seams (e.g. vrstart ramp). Re-verify zero-fraction grazing hits with FTE's
		// exact hull trace (only fires on the rare fraction==0 grazing case: zero hot-path overhead).
		if (p1f == 0.f && p2f == 1.f && trace->fraction == 0.f && !trace->startsolid && !trace->allsolid)
		{
			memset (trace, 0, sizeof (*trace));
			trace->fraction = 1.f;
			trace->allsolid = true;
			VectorCopy (p2, trace->endpos);
			return SV_FteHullCheck (hull, num, p1, p2, trace);
		}
		return false;
	}
	return true;
}

/*
==================
SV_HullWalk (was SV_RecursiveHullCheck)

The near child always contains p1. When entering the far child of a split,
its first leaf answers the old SV_HullPointContents test at the midpoint.
Propagate a solid entry back to the split that owns the impact plane. A
solid start at the very beginning of the move still sets startsolid.

==================
*/
typedef enum { HULL_HIT, HULL_CLEAR, HULL_ENTER_SOLID } hull_walk_t;

static hull_walk_t SV_HullWalk (hull_t *hull, int num, float p1f, float p2f, vec3_t p1, vec3_t p2, trace_t *trace, bool entering)
{
	mclipnode_t	*node; //johnfitz -- was dclipnode_t
	mplane_t	*plane;
	float		t1, t2;
	float		frac;
	int			i;
	vec3_t		mid;
	int			side;
	float		midf;

	// Descend in place until the segment crosses a plane.
	while (num >= 0)
	{
		if (num < hull->firstclipnode || num > hull->lastclipnode)
			Sys_Error ("SV_RecursiveHullCheck: bad node number");
		node = hull->clipnodes + num;
		plane = hull->planes + node->planenum;
		if (plane->type < 3)
		{
			t1 = p1[plane->type] - plane->dist;
			t2 = p2[plane->type] - plane->dist;
		}
		else
		{
			t1 = DoublePrecisionDotProduct (plane->normal, p1) - plane->dist;
			t2 = DoublePrecisionDotProduct (plane->normal, p2) - plane->dist;
		}
		if (t1 >= 0 && t2 >= 0)
			num = node->children[0];
		else if (t1 < 0 && t2 < 0)
			num = node->children[1];
		else
			break;
	}

// check for empty
	if (num < 0)
	{
		if (num != CONTENTS_SOLID)
		{
			trace->allsolid = false;
			if (num == CONTENTS_EMPTY)
				trace->inopen = true;
			else
				trace->inwater = true;
		}
		else if (entering)
			return HULL_ENTER_SOLID;
		else
			trace->startsolid = true;
		return HULL_CLEAR;		// empty
	}

// put the crosspoint DIST_EPSILON pixels on the near side
	if (t1 < 0)
		frac = (t1 + DIST_EPSILON)/(t1-t2);
	else
		frac = (t1 - DIST_EPSILON)/(t1-t2);
	if (frac < 0)
		frac = 0;
	if (frac > 1)
		frac = 1;

	midf = p1f + (p2f - p1f)*frac;
	for (i=0 ; i<3 ; i++)
		mid[i] = p1[i] + frac*(p2[i] - p1[i]);

	side = (t1 < 0);

// move up to the node
	hull_walk_t result = SV_HullWalk (hull, node->children[side], p1f, midf, p1, mid, trace, entering);
	if (result != HULL_CLEAR)
		return result;

#ifdef PARANOID
	if (SV_HullPointContents (hull, node->children[side], mid) == CONTENTS_SOLID)
	{
		Con_Printf ("mid PointInHullSolid\n");
		return HULL_HIT;
	}
#endif

	// Check the far side as we go.
	const int farChild = node->children[side^1];
	if (farChild != CONTENTS_SOLID)
	{
		result = SV_HullWalk (hull, farChild, midf, p2f, mid, p2, trace, true);
		if (result != HULL_ENTER_SOLID)
			return result;
	}

	if (trace->allsolid)
		return HULL_HIT;		// never got out of the solid area

//==================
// the other side of the node is solid, this is the impact point
//==================
	if (!side)
	{
		VectorCopy (plane->normal, trace->plane.normal);
		trace->plane.dist = plane->dist;
	}
	else
	{
		VectorSubtract (vec3_origin, plane->normal, trace->plane.normal);
		trace->plane.dist = -plane->dist;
	}

	while (SV_HullPointContents (hull, hull->firstclipnode, mid)
	== CONTENTS_SOLID)
	{ // shouldn't really happen, but does occasionally
		// QVR: a non-finite fraction can never back up past zero. Don't loop forever on a bad physics trace.
		if (IS_NAN (frac))
			return HULL_HIT;
		frac -= 0.1;
		if (frac < 0)
		{
			trace->fraction = midf;
			VectorCopy (mid, trace->endpos);
			if (VR_OnMainThread ()) // QVR: the hull's traces also run on the game's thread pool (vr/vr_ledges.cpp)
				Con_DPrintf ("backup past 0\n");
			return HULL_HIT;
		}
		midf = p1f + (p2f - p1f)*frac;
		for (i=0 ; i<3 ; i++)
			mid[i] = p1[i] + frac*(p2[i] - p1[i]);
	}

	trace->fraction = midf;
	VectorCopy (mid, trace->endpos);

	return HULL_HIT;
}

static qboolean SV_QuakeHullCheck (hull_t *hull, int num, float p1f, float p2f, vec3_t p1, vec3_t p2, trace_t *trace)
{
	return SV_HullWalk (hull, num, p1f, p2f, p1, p2, trace, false) == HULL_CLEAR;
}
// QVR END

#include "vr/iw/world_hullcompare.c" // QVR: sv_hulltrace_compare: the hull traces checked against each other (moved out as it was)

/*
=============================================================================

The PVS must include a small area around the client to allow head bobbing
or other small motion on the client side.  Otherwise, a bob might cause an
entity that should be visible to not show up, especially when the bob
crosses a waterline.

=============================================================================
*/

typedef struct {
    int bytes, capacity;
    byte *data;
} vis_scratch_t;
static vis_scratch_t vis_scratch;

void SV_AddToFatPVS (vec3_t org, mnode_t *node, qmodel_t *worldmodel) //johnfitz -- added worldmodel as a parameter
{
	int		i;
	byte	*pvs;
	mplane_t	*plane;
	float	d;

	while (1)
	{
	// if this is a leaf, accumulate the pvs bits
		if (node->contents < 0)
		{
			if (node->contents != CONTENTS_SOLID)
			{
				pvs = Mod_LeafPVS ( (mleaf_t *)node, worldmodel); //johnfitz -- worldmodel as a parameter
				for (i=0 ; i<vis_scratch.bytes ; i++)
					vis_scratch.data[i] |= pvs[i];
			}
			return;
		}

		plane = node->plane;
		d = DotProduct (org, plane->normal) - plane->dist;
		if (d > 8)
			node = node->children[0];
		else if (d < -8)
			node = node->children[1];
		else
		{	// go down both
			SV_AddToFatPVS (org, node->children[0], worldmodel); //johnfitz -- worldmodel as a parameter
			node = node->children[1];
		}
	}
}

/*
=============
SV_FatPVS

Calculates a PVS that is the inclusive or of all leafs within 8 pixels of the
given point.
=============
*/
byte *SV_FatPVS (vec3_t org, qmodel_t *worldmodel) //johnfitz -- added worldmodel as a parameter
{
	vis_scratch.bytes = (worldmodel->numleafs+7)>>3; // ericw -- was +31, assumed to be a bug/typo
	vis_scratch.bytes = (vis_scratch.bytes + VIS_ALIGN_MASK) & ~VIS_ALIGN_MASK; // round up
	if (vis_scratch.data == NULL || vis_scratch.bytes > vis_scratch.capacity)
	{
		vis_scratch.capacity = vis_scratch.bytes;
		vis_scratch.data = (byte *) VR_HeapRealloc (vis_scratch.data, vis_scratch.capacity); // QVR: was realloc (the counted heap: vr_alloccount)
		if (!vis_scratch.data)
			Sys_Error ("SV_FatPVS: realloc() failed on %d bytes", vis_scratch.capacity);
	}

	Q_memset (vis_scratch.data, 0, vis_scratch.bytes);
	SV_AddToFatPVS (org, worldmodel->nodes, worldmodel); //johnfitz -- worldmodel as a parameter
	VR_GeomodFatPVS (org, vis_scratch.data, vis_scratch.bytes, worldmodel); // QVR: opened through the carved world's boxes (vr/vr_geomod_vis.cpp: the eye in a crater, its leaf solid, sees what the crater's open leaves see)
	return vis_scratch.data;
}
