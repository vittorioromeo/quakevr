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
// world.c -- world query functions

// QVR BEGIN: includes (the quakedef.h split: this file's own)
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include <string.h>
#include "cmd.h" // (vr/iw/*.c, included below)
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "vr/vr_profile.h"
#include "vr/vr_svtickprof.h" // QVR: the server tick's profiler (vr_svtickprof)
#include "host.h"
#include "vr/vr_alloccount.h"
#include "vr/vr_api_core.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_progs.h"
#include "vr/vr_api_phys.h"
#include "cvar_type.h"
// QVR END

/*

entities never clip against themselves, or their owner

line of sight checks trace->crosscontent, but bullets don't

*/


typedef struct
{
	vec3_t		boxmins, boxmaxs;// enclose the test object along entire move
	float		*mins, *maxs;	// size of the moving object
	vec3_t		mins2, maxs2;	// size when clipping against mosnters
	float		*start, *end;
	trace_t		trace;
	int			type;
	edict_t		*passedict;
	// QVR BEGIN: MOVE_HITGIBS, or a missile
	qboolean	hitgibs;		// QVR: MOVE_HITGIBS, or a missile
	float		hitmodel;		// QVR: MOVE_HITMODEL: its class's tolerance (-1: not precise, the boxes)
	int			hittype;		// QVR: (its type, with the class)
	const float	*portalturned;	// QVR: with portalplane: the box is turned (SV_MovePortalTurned)
	qboolean	bspbox;			// QVR: the player's narrower box against BSP models (vr_hull_width; vr/vr_hull.cpp)
	vec3_t		bspmins, bspmaxs;
	qboolean	entbox;			// QVR: ... and against other entities' boxes (vr_hull_ent_width)
	vec3_t		entmins, entmaxs;
	const float *portalplane; // clipped portion of a player straddling a gate
	qboolean	bodymove;		// QVR: a body's move (a box, not a shot): a player it meets shows it the narrower box
	qboolean	hitpass;		// QVR: MOVE_HITPASS: the pass entity itself is met (a shot's path come out of a teleporter)
	qboolean	hitowner;		// QVR: ... and its owner: that, or a missile carried through a teleporter (VR_PortalHitsOwner)
	qboolean	bsponly;		// QVR (questopt5): a sight line (MOVE_NOMONSTERS, not a missile's): only BSP models can stop it
	// QVR END
} moveclip_t;

// QVR BEGIN (questopt5): the server's speed-ups switched off by bit, for the headset's A/B (a test knob, never saved):
// 1 a move meets entities only short of where the world stops it (SV_MoveRun), 2 a sight line walks past every
// non-BSP entity at once (SV_ClipToLinks), 4 the weapon records' sweep checks the last referrers first (vr_server.cpp);
// questopt5-3: 8 the climbable ropes' look for new ropes steps the edict index (vr_climbrope.cpp), 16 Monster Health's
// look for new monsters steps the index's FL_MONSTER (vr_mgroups.cpp), 64 the armour sent checks only the entities
// that can have some (vr_agarmor.cpp serverFrame). questopt5-4: 32 SV_Physics visits only the awake edicts (sv_phys.c,
// vr_edictindex.cpp physActive), 128 the entity send and Box3D's sync and hull prebuild step through the edicts with a
// model (VR_EdictIndex_NextModel). questopt5-5: 256 MOVETYPE_NONE thinkers sleep until their think can fall due
// (VR_EdictIndex_PhysicsWake). questopt5-6: 512 navigation keeps no mover polygons (vr_nav.cpp), 1024 agpose's keys by a
// walk (vr_agpose.cpp). questopt5-7: 2048 agpose compares vr_agrunt_poses / vr_agrunt_ik_stretch at every lookup (no
// change counter). svtickopt: 65536 a fire test walks every map flame through the arrays' getters (vr_walltorch.cpp
// VR_WallTorch_FireAt). The renderer's own: r_perf_off (gl_rmain.c).
cvar_t sv_perf_off = {"sv_perf_off", "0", CVAR_NONE};
// QVR END


int SV_HullPointContents (hull_t *hull, int num, vec3_t p);

/*
===============================================================================

HULL BOXES

===============================================================================
*/


static	hull_t		box_hull;
static	mclipnode_t	box_clipnodes[6]; //johnfitz -- was dclipnode_t
static	mplane_t	box_planes[6];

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

	box_hull.clipnodes = box_clipnodes;
	box_hull.planes = box_planes;
	box_hull.firstclipnode = 0;
	box_hull.lastclipnode = 5;

	for (i=0 ; i<6 ; i++)
	{
		box_clipnodes[i].planenum = i;

		side = i&1;

		box_clipnodes[i].children[side] = CONTENTS_EMPTY;
		if (i != 5)
			box_clipnodes[i].children[side^1] = i + 1;
		else
			box_clipnodes[i].children[side^1] = CONTENTS_SOLID;

		box_planes[i].type = i>>1;
		box_planes[i].normal[i>>1] = 1;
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
	box_planes[0].dist = maxs[0];
	box_planes[1].dist = mins[0];
	box_planes[2].dist = maxs[1];
	box_planes[3].dist = mins[1];
	box_planes[4].dist = maxs[2];
	box_planes[5].dist = mins[2];

	return &box_hull;
}



/*
================
SV_HullForEntity

Returns a hull that can be used for testing or clipping an object of mins/maxs
size.
Offset is filled in to contain the adjustment that must be added to the
testing object's origin to get a point to use with the returned hull.
================
*/
hull_t *SV_HullForEntity (edict_t *ent, vec3_t mins, vec3_t maxs, vec3_t offset)
{
	qmodel_t	*model;
	vec3_t		size;
	vec3_t		hullmins, hullmaxs;
	hull_t		*hull;

// decide which clipping hull to use, based on the size
	if (ent->v.solid == SOLID_BSP)
	{	// explicit hulls in the BSP model
		if (ent->v.movetype != MOVETYPE_PUSH)
			Host_Error ("SOLID_BSP without MOVETYPE_PUSH (%s at %f %f %f)",
				    PR_GetString(ent->v.classname), ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]);

		model = sv.models[ (int)ent->v.modelindex ];

		if (!model || model->type != mod_brush)
			Host_Error ("SOLID_BSP with a non bsp model (%s at %f %f %f)",
				    PR_GetString(ent->v.classname), ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]);

		VectorSubtract (maxs, mins, size);
		if (size[0] < 3)
			hull = &model->hulls[0];
		else if (size[0] <= 32)
			hull = &model->hulls[1];
		else
			hull = &model->hulls[2];

// calculate an offset value to center the origin
		VectorSubtract (hull->clip_mins, mins, offset);
		VectorAdd (offset, ent->v.origin, offset);
	}
	else
	{	// create a temp hull from bounding box sizes

		VectorSubtract (ent->v.mins, maxs, hullmins);
		VectorSubtract (ent->v.maxs, mins, hullmaxs);
		hull = SV_HullForBox (hullmins, hullmaxs);

		VectorCopy (ent->v.origin, offset);
	}


	return hull;
}

/*
===============================================================================

ENTITY AREA CHECKING

===============================================================================
*/

typedef struct areanode_s
{
	int		axis;		// -1 = leaf node
	float	dist;
	struct areanode_s	*children[2];
	link_t	trigger_edicts;
	link_t	solid_edicts;
} areanode_t;

// Note: changing this can affect droptofloor
// QVR BEGIN: deeper (was 4: 16 leaves for a whole map), and loose: a node's children overlap by AREA_LOOSE units round its
// split, so an edict less than 2 * AREA_LOOSE across goes on down to a leaf rather than staying at the node whose split
// it crosses. With hundreds of props in a pile (Box3D's), every trace and touch near the pile walked all of them (the
// pile's node, and the straddlers of every split above it); now only the few cells round the box. The edicts each finds
// are the same (the order in which they are found differs).
#define	AREA_DEPTH	8
// QVR END
#define	AREA_NODES	(2<<AREA_DEPTH)
#define	AREA_LOOSE	32	// QVR: (above)

static	areanode_t	sv_areanodes[AREA_NODES];
static	int			sv_numareanodes;

#include "vr/iw/world_areaarray.c" // QVR: the area nodes' edict arrays (SV_AreaArrayAdd/Remove) (moved out as it was)

/*
===============
SV_CreateAreaNode

===============
*/
areanode_t *SV_CreateAreaNode (int depth, vec3_t mins, vec3_t maxs)
{
	areanode_t	*anode;
	vec3_t		size;
	vec3_t		mins1, maxs1, mins2, maxs2;

	anode = &sv_areanodes[sv_numareanodes];
	sv_numareanodes++;

	ClearLink (&anode->trigger_edicts);
	ClearLink (&anode->solid_edicts);

	if (depth == AREA_DEPTH)
	{
		anode->axis = -1;
		anode->children[0] = anode->children[1] = NULL;
		return anode;
	}

	VectorSubtract (maxs, mins, size);
	if (size[0] > size[1])
		anode->axis = 0;
	else
		anode->axis = 1;

	anode->dist = 0.5 * (maxs[anode->axis] + mins[anode->axis]);
	VectorCopy (mins, mins1);
	VectorCopy (mins, mins2);
	VectorCopy (maxs, maxs1);
	VectorCopy (maxs, maxs2);

	maxs1[anode->axis] = mins2[anode->axis] = anode->dist;

	anode->children[0] = SV_CreateAreaNode (depth+1, mins2, maxs2);
	anode->children[1] = SV_CreateAreaNode (depth+1, mins1, maxs1);

	return anode;
}

/*
===============
SV_ClearWorld

===============
*/
void SV_ClearWorld (void)
{
	SV_InitBoxHull ();

	memset (sv_areanodes, 0, sizeof(sv_areanodes));
	sv_numareanodes = 0;
	for (int i = 0; i < AREA_NODES; i++) // QVR: (their memory kept)
		sv_areaarrays[i].count = 0;
	VR_FindRadius_Reset (); // QVR: nothing linked: findradius tests every edict until it is linked again
	SV_CreateAreaNode (0, sv.worldmodel->mins, sv.worldmodel->maxs);
}


/*
===============
SV_UnlinkEdict

===============
*/
void SV_UnlinkEdict (edict_t *ent)
{
	if (!ent->area.prev)
		return;		// not linked in anywhere
	RemoveLink (&ent->area);
	ent->area.prev = ent->area.next = NULL;
	SV_AreaArrayRemove (ent); // QVR
	VR_FindRadius_Dirty (ent); // QVR: out of the grid (findradius tests it itself until it is linked again)
}


/*
====================
SV_AreaTriggerEdicts

Spike -- just builds a list of entities within the area, rather than walking
them and risking the list getting corrupt.
====================
*/
static void
SV_AreaTriggerEdicts ( edict_t *ent, areanode_t *node, edict_t **list, int *listcount, const int listspace )
{
	link_t		*l, *next;
	edict_t		*touch;

// touch linked edicts
	for (l = node->trigger_edicts.next ; l != &node->trigger_edicts ; l = next)
	{
		next = l->next;
		touch = EDICT_FROM_AREA(l);
		if (touch == ent)
			continue;
		if (!touch->v.touch || touch->v.solid != SOLID_TRIGGER)
			continue;
		if (ent->v.absmin[0] > touch->v.absmax[0]
		|| ent->v.absmin[1] > touch->v.absmax[1]
		|| ent->v.absmin[2] > touch->v.absmax[2]
		|| ent->v.absmax[0] < touch->v.absmin[0]
		|| ent->v.absmax[1] < touch->v.absmin[1]
		|| ent->v.absmax[2] < touch->v.absmin[2] )
			continue;

		if (*listcount == listspace)
			return; // should never happen

		list[*listcount] = touch;
		(*listcount)++;
	}

// recurse down both sides
	if (node->axis == -1)
		return;

	if ( ent->v.absmax[node->axis] > node->dist - AREA_LOOSE ) // QVR: loose (AREA_LOOSE)
		SV_AreaTriggerEdicts ( ent, node->children[0], list, listcount, listspace );
	if ( ent->v.absmin[node->axis] < node->dist + AREA_LOOSE ) // QVR: loose (AREA_LOOSE)
		SV_AreaTriggerEdicts ( ent, node->children[1], list, listcount, listspace );
}

#include "vr/iw/world_areaedicts.c" // QVR: the area queries (SV_AreaEdicts, unordered and radius candidates) (moved out as it was)

/*
====================
SV_TouchLinks

ericw -- copy the touching edicts to an array so we can avoid
iteating the trigger_edicts linked list while calling PR_ExecuteProgram
which could potentially corrupt the list while it's being iterated.
Based on code from Spike.
====================
*/
// QVR (gemrev3 4): SV_TouchLinks' loop, shared with SV_TouchHurtLinks: hurt_only, only the trigger_hurt brushes and no
// lying box's top (was its own copy of the loop)
static void SV_TouchTriggers (edict_t *ent, qboolean hurt_only)
{
	edict_t		**list;
	edict_t		*touch;
	int		old_self, old_other;
	int		i, listcount;
	int		mark;

	// QVR BEGIN
	mark = Temp_Mark (); // QVR: the temporary stack, not the hunk (zone.h)
	list = (edict_t **) Temp_Alloc (qcvm->num_edicts*sizeof(edict_t *));
	// QVR END

	listcount = 0;
	SV_AreaTriggerEdicts (ent, sv_areanodes, list, &listcount, qcvm->num_edicts);

	for (i = 0; i < listcount; i++)
	{
		touch = list[i];
	// re-validate in case of PR_ExecuteProgram having side effects that make
	// edicts later in the list no longer touch
		if (ent->free)
			break; // QVR: an earlier trigger's touch removed it: no more triggers fire on it (after vkQuake c664a5b3)
		if (touch == ent || touch->free)
			continue;
		if (!touch->v.touch || touch->v.solid != SOLID_TRIGGER)
			continue;
		if (hurt_only && strcmp (PR_GetString (touch->v.classname), "trigger_hurt")) // QVR (fixes1206)
			continue;
		if (ent->v.absmin[0] > touch->v.absmax[0]
		|| ent->v.absmin[1] > touch->v.absmax[1]
		|| ent->v.absmin[2] > touch->v.absmax[2]
		|| ent->v.absmax[0] < touch->v.absmin[0]
		|| ent->v.absmax[1] < touch->v.absmin[1]
		|| ent->v.absmax[2] < touch->v.absmin[2] )
			continue;
		if (!hurt_only && VR_HullTouchTop (ent) < touch->v.absmin[2]) // QVR: lying down, the lying box's top (vr_prone)
			continue;
		old_self = pr_global_struct->self;
		old_other = pr_global_struct->other;

		pr_global_struct->self = EDICT_TO_PROG(touch);
		pr_global_struct->other = EDICT_TO_PROG(ent);
		pr_global_struct->time = qcvm->time;
		PR_ExecuteProgram (touch->v.touch);

		pr_global_struct->self = old_self;
		pr_global_struct->other = old_other;
	}

// free the edicts array (QVR: was hunk-allocated: the temp arena's now)
	Temp_FreeToMark (mark);
}

void SV_TouchLinks (edict_t *ent)
{
	if (VR_TouchLinks (ent)) // QVR: hands and touchable non-triggers
		return;
	SV_TouchTriggers (ent, false); // QVR (gemrev3 4): the loop shared with SV_TouchHurtLinks
}

// QVR BEGIN: SV_TouchHurtLinks (fixes1206)
/*
====================
SV_TouchHurtLinks

QVR (fixes1206): SV_TouchLinks for the trigger_hurt brushes alone: an edict moved by its own physics, not SV_Physics
(a live monster's ragdoll, knocked down: vr_box3d_ragdoll.cpp), which no other trigger may meet (a teleporter or
a push would move it out from under its ragdoll), but a deadly pit's still kills.
====================
*/
void SV_TouchHurtLinks (edict_t *ent)
{
	if (ent->free || ent->v.solid == SOLID_NOT)
		return;
	SV_TouchTriggers (ent, true); // (gemrev3 4: was its own copy of SV_TouchLinks' loop)
}
// QVR END


/*
===============
SV_FindTouchedLeafs

===============
*/
void SV_FindTouchedLeafs (edict_t *ent, mnode_t *node)
{
	mplane_t	*splitplane;
	mleaf_t		*leaf;
	int			sides;
	int			leafnum;

	if (node->contents == CONTENTS_SOLID)
		return;

	if (ent->num_leafs == MAX_ENT_LEAFS)
		return;

// add an efrag if the node is a leaf

	if ( node->contents < 0)
	{
		leaf = (mleaf_t *)node;
		leafnum = leaf - sv.worldmodel->leafs - 1;

		ent->leafnums[ent->num_leafs] = leafnum;
		ent->num_leafs++;
		return;
	}

// NODE_MIXED

	splitplane = node->plane;
	sides = BOX_ON_PLANE_SIDE(ent->v.absmin, ent->v.absmax, splitplane);

// recurse down the contacted sides
	if (sides & 1)
		SV_FindTouchedLeafs (ent, node->children[0]);

	if (sides & 2)
		SV_FindTouchedLeafs (ent, node->children[1]);
}

/*
===============
SV_BoxInPVS
===============
*/
qboolean SV_BoxInPVS (vec3_t mins, vec3_t maxs, byte *pvs, mnode_t *node)
{
	mplane_t	*splitplane;
	mleaf_t		*leaf;
	int			sides;
	int			leafnum;

	if (node->contents == CONTENTS_SOLID)
		return false;

	if (node->contents < 0)
	{
		leaf = (mleaf_t *)node;
		leafnum = leaf - sv.worldmodel->leafs - 1;
		return pvs[leafnum >> 3] & (1 << (leafnum & 7));
	}

	splitplane = node->plane;
	sides = BOX_ON_PLANE_SIDE(mins, maxs, splitplane);

	if (sides & 1 && SV_BoxInPVS (mins, maxs, pvs, node->children[0]))
		return true;

	if (sides & 2 && SV_BoxInPVS (mins, maxs, pvs, node->children[1]))
		return true;

	return false;
}

/*
===============
SV_LinkEdict

===============
*/
// QVR BEGIN: the tick profiler's part (vr_svtickprof)
static void SV_LinkEdictRun (edict_t *ent, qboolean touch_triggers);

void SV_LinkEdict (edict_t *ent, qboolean touch_triggers)
{
	SVPROF (SVP_LINK, SV_LinkEdictRun (ent, touch_triggers));
}

static void SV_LinkEdictRun (edict_t *ent, qboolean touch_triggers) // QVR: was SV_LinkEdict
// QVR END
{
	areanode_t	*node;

	if (ent->area.prev)
		SV_UnlinkEdict (ent);	// unlink from old position

	if (ent == qcvm->edicts)
		return;		// don't add the world

	if (ent->free)
		return;

// set the abs box
	VectorAdd (ent->v.origin, ent->v.mins, ent->v.absmin);
	VectorAdd (ent->v.origin, ent->v.maxs, ent->v.absmax);

//
// to make items easier to pick up and allow them to be grabbed off
// of shelves, the abs sizes are expanded
//
	if ((int)ent->v.flags & FL_ITEM)
	{
		ent->v.absmin[0] -= 15;
		ent->v.absmin[1] -= 15;
		ent->v.absmax[0] += 15;
		ent->v.absmax[1] += 15;
	}
	else if (!VR_ExpandAbsBox (ent)) // QVR: easy hand-touch entities
	{	// because movement is clipped an epsilon away from an actual edge,
		// we must fully check even when bounding boxes don't quite touch
		ent->v.absmin[0] -= 1;
		ent->v.absmin[1] -= 1;
		ent->v.absmin[2] -= 1;
		ent->v.absmax[0] += 1;
		ent->v.absmax[1] += 1;
		ent->v.absmax[2] += 1;
	}

	VR_FindRadius_Linked (ent); // QVR: in the grid as it is now (or SOLID_NOT: not in it, and findradius skips it)
	SV_PushGridLinked (ent); // QVR: in the pushers' candidate grid too (this tick's, if built: sv_phys.c)

// link to PVS leafs
	ent->num_leafs = 0;
	if (ent->v.modelindex)
		SV_FindTouchedLeafs (ent, sv.worldmodel->nodes);

	if (ent->v.solid == SOLID_NOT)
		return;

// find the first node that the ent's box crosses
	node = sv_areanodes;
	while (1)
	{
		if (node->axis == -1)
			break;
		// QVR BEGIN: loose (AREA_LOOSE): a child takes what is on its side of the split or overhangs it by less than
		// AREA_LOOSE (either, the side of its middle)
		qboolean fits0 = ent->v.absmin[node->axis] > node->dist - AREA_LOOSE;
		qboolean fits1 = ent->v.absmax[node->axis] < node->dist + AREA_LOOSE;
		if (fits0 && fits1)
			node = node->children[ent->v.absmin[node->axis] + ent->v.absmax[node->axis] > 2 * node->dist ? 0 : 1];
		else if (fits0)
		// QVR END
			node = node->children[0];
		else if (fits1) // QVR: was absmax < dist (loose, above)
			node = node->children[1];
		else
			break;		// crosses the node
	}

// link it in

	if (ent->v.solid == SOLID_TRIGGER)
		InsertLinkBefore (&ent->area, &node->trigger_edicts);
	else
		InsertLinkBefore (&ent->area, &node->solid_edicts);
	SV_AreaArrayAdd (ent, (int) (node - sv_areanodes)); // QVR

// if touch_triggers, touch all entities at this node and decend for more
	if (touch_triggers)
		SVPROF (SVP_TOUCHLINKS, SV_TouchLinks ( ent )); // QVR: the tick profiler's part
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
==================
SV_PointContents

==================
*/
int SV_PointContents (vec3_t p)
{
	int		cont;

	// QVR BEGIN: a blast-carved sphere's inside is empty space -- the renderer discards the world's fragments there
	// (vr/vr_worldholes.cpp), so the hole is passable to the body as well as to the eye. (Water or lava a sphere
	// swallowed reads empty too: the surface there is not carved, a later polish.)
	if (VR_WorldHolesAt (p))
		return CONTENTS_EMPTY;
	// The carved world (vr/vr_geomod.cpp): inside a promoted box the world is its promoted brushes and what is left of
	// its own; the crater is empty.
	if (VR_GeomodPointContents (p, &cont))
		return cont;
	// QVR END

	cont = SV_HullPointContents (&sv.worldmodel->hulls[0], 0, p);
	if (cont <= CONTENTS_CURRENT_0 && cont >= CONTENTS_CURRENT_DOWN)
		cont = CONTENTS_WATER;
	return VR_LiquidContents (sv.worldmodel, p, cont); // QVR: was cont (a teleporter brush's water contents are not liquid)
}

int SV_TruePointContents (vec3_t p)
{
	return SV_HullPointContents (&sv.worldmodel->hulls[0], 0, p);
}

//===========================================================================

/*
============
SV_TestEntityPosition

This could be a lot more efficient...
============
*/
edict_t	*SV_TestEntityPosition (edict_t *ent)
{
	trace_t	trace;

	trace = SV_Move (ent->v.origin, ent->v.mins, ent->v.maxs, ent->v.origin, 0, ent);

	if (trace.startsolid)
		return trace.ent ? trace.ent : qcvm->edicts;

	return NULL;
}


/*
===============================================================================

LINE TESTING IN HULLS

===============================================================================
*/

#include "vr/iw/world_ftehull.c" // QVR: FTE's hull trace (SV_FteHullCheck: after vkQuake's Q1BSP_RecursiveHullTrace) (moved out as it was)

// QVR BEGIN: FTE's trace or Quake's (SV_QuakeHullCheck below: this function's old body)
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
	return SV_QuakeHullCheck (hull, num, p1f, p2f, p1, p2, trace);
}

/*
==================
SV_QuakeHullCheck (QVR: was SV_RecursiveHullCheck)

==================
*/
static qboolean SV_QuakeHullCheck (hull_t *hull, int num, float p1f, float p2f, vec3_t p1, vec3_t p2, trace_t *trace)
// QVR END
{
	mclipnode_t	*node; //johnfitz -- was dclipnode_t
	mplane_t	*plane;
	float		t1, t2;
	float		frac;
	int			i;
	vec3_t		mid;
	int			side;
	float		midf;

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
		else
			trace->startsolid = true;
		return true;		// empty
	}

	if (num < hull->firstclipnode || num > hull->lastclipnode)
		Sys_Error ("SV_RecursiveHullCheck: bad node number");

//
// find the point distances
//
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

#if 1
	if (t1 >= 0 && t2 >= 0)
		return SV_QuakeHullCheck (hull, node->children[0], p1f, p2f, p1, p2, trace); // QVR: was SV_RecursiveHullCheck
	if (t1 < 0 && t2 < 0)
		return SV_QuakeHullCheck (hull, node->children[1], p1f, p2f, p1, p2, trace); // QVR: was SV_RecursiveHullCheck
#else
	if ( (t1 >= DIST_EPSILON && t2 >= DIST_EPSILON) || (t2 > t1 && t1 >= 0) )
		return SV_QuakeHullCheck (hull, node->children[0], p1f, p2f, p1, p2, trace); // QVR: was SV_RecursiveHullCheck
	if ( (t1 <= -DIST_EPSILON && t2 <= -DIST_EPSILON) || (t2 < t1 && t1 <= 0) )
		return SV_QuakeHullCheck (hull, node->children[1], p1f, p2f, p1, p2, trace); // QVR: was SV_RecursiveHullCheck
#endif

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
	if (!SV_QuakeHullCheck (hull, node->children[side], p1f, midf, p1, mid, trace) ) // QVR: was SV_RecursiveHullCheck
		return false;

#ifdef PARANOID
	if (SV_HullPointContents (sv_hullmodel, mid, node->children[side])
	== CONTENTS_SOLID)
	{
		Con_Printf ("mid PointInHullSolid\n");
		return false;
	}
#endif

	if (SV_HullPointContents (hull, node->children[side^1], mid)
	!= CONTENTS_SOLID)
// go past the node
		return SV_QuakeHullCheck (hull, node->children[side^1], midf, p2f, mid, p2, trace); // QVR: was SV_RecursiveHullCheck

	if (trace->allsolid)
		return false;		// never got out of the solid area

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
		frac -= 0.1;
		if (frac < 0)
		{
			trace->fraction = midf;
			VectorCopy (mid, trace->endpos);
			if (VR_OnMainThread ()) // QVR: the hull's traces also run on the game's thread pool (vr/vr_ledges.cpp)
				Con_DPrintf ("backup past 0\n");
			return false;
		}
		midf = p1f + (p2f - p1f)*frac;
		for (i=0 ; i<3 ; i++)
			mid[i] = p1[i] + frac*(p2[i] - p1[i]);
	}

	trace->fraction = midf;
	VectorCopy (mid, trace->endpos);

	return false;
}

#include "vr/iw/world_hullcompare.c" // QVR: sv_hulltrace_compare: the hull traces checked against each other (moved out as it was)

/*
==================
SV_ClipMoveToEntity

Handles selection or creation of a clipping hull, and offseting (and
eventually rotation) of the end points
==================
*/
trace_t SV_ClipMoveToEntity (edict_t *ent, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end)
{
	trace_t		trace;
	vec3_t		offset;
	vec3_t		start_l, end_l;
	hull_t		*hull;

// fill in a default trace
	memset (&trace, 0, sizeof(trace_t));
	trace.fraction = 1;
	trace.allsolid = true;
	VectorCopy (end, trace.endpos);

// get the clipping hull
	hull = SV_HullForEntity (ent, mins, maxs, offset);

	VectorSubtract (start, offset, start_l);
	VectorSubtract (end, offset, end_l);

// trace a line through the apropriate clipping hull
	++vr_profcounts.hullchecks; // QVR: profile
	SV_RecursiveHullCheck (hull, hull->firstclipnode, 0, 1, start_l, end_l, &trace);

// fix trace up by the offset
	if (trace.fraction != 1)
		VectorAdd (trace.endpos, offset, trace.endpos);

// did we clip the move?
	if (trace.fraction < 1 || trace.startsolid  )
		trace.ent = ent;

	return trace;
}

#include "vr/iw/world_clipqvr.c" // QVR: the bodies' and corpses' clip boxes and the hit boxes (SV_ClipMoveToEntityQVR...) (moved out as it was)

//===========================================================================

/*
====================
SV_ClipToLinks

Mins and maxs enclose the entire area swept by the move
====================
*/
void SV_ClipToLinks ( areanode_t *node, moveclip_t *clip )
{
	link_t		*l, *next;
	edict_t		*touch;
	trace_t		trace;
	// QVR BEGIN: met as a solid prop's drawn shape (VR_PropClip)
	qboolean	propshape; // QVR: met as a solid prop's drawn shape (VR_PropClip)
	int			shot; // QVR: a grenade shots set off (VR_ShotTargetClip)
	qboolean	corpse, narrow; // QVR: a corpse in a body's way (VR_CorpseBox), met by the narrower box
	vec3_t		corpsemins, corpsemaxs;
	// QVR END

// touch linked edicts
	for (l = node->solid_edicts.next ; l != &node->solid_edicts ; l = next)
	{
		next = l->next;
		touch = EDICT_FROM_AREA(l);
		// QVR BEGIN (questopt5): a sight line meets only BSP models (the rules below pass every other entity for it: a shot
		// target's cube and a dropped item's shape are for shots and missiles, the corpse and contact rules then the
		// MOVE_NOMONSTERS line): skipped here before those calls (AD's woken maps: ~80 entities a line)
		if (clip->bsponly && touch->v.solid != SOLID_BSP)
			continue;
		propshape = false; // QVR
		corpse = false; // QVR
		// QVR END
		if (touch->v.solid == SOLID_NOT)
			continue;
		if (VR_AD_PelletsPass (clip->passedict, touch)) // QVR: AD support: a blast's pellets never stop one another (was touch == passedict)
			continue;
		// QVR BEGIN: a grenade shots set off (.vr_shot_radius: VR_ShotTargetClip): a shot or a missile meets a cube round it,
		// its owner's own shots too; any other move meets it by Quake's rules.
		if (touch != clip->passedict && touch->v.takedamage && touch->v.solid != SOLID_BSP
			&& clip->boxmins[0] <= touch->v.absmax[0] && clip->boxmins[1] <= touch->v.absmax[1]
			&& clip->boxmins[2] <= touch->v.absmax[2] && clip->boxmaxs[0] >= touch->v.absmin[0]
			&& clip->boxmaxs[1] >= touch->v.absmin[1] && clip->boxmaxs[2] >= touch->v.absmin[2])
		{
			shot = VR_ShotTargetClip (clip->passedict, touch, clip->start, clip->mins, clip->maxs, clip->end, clip->hittype, &trace);
			if (shot == 0)
				continue;
			if (shot > 0)
			{
				if (clip->trace.allsolid)
					return;
				if (trace.fraction < clip->trace.fraction)
				{
					qboolean wasStartSolid = clip->trace.startsolid;
					clip->trace = trace;
					clip->trace.startsolid = wasStartSolid;
				}
				continue;
			}
		}
		// QVR: a flying missile meets a dropped pickup lying loose (a backpack) at its drawn box as it lies, in its own move
		// (VR_ItemShotClip), not where FL_ITEM's grown box overlaps it (box3d::missileMeetsItem).
		if (touch->v.solid == SOLID_NOT_BUT_TOUCHABLE && touch != clip->passedict
			&& clip->boxmins[0] <= touch->v.absmax[0] && clip->boxmins[1] <= touch->v.absmax[1]
			&& clip->boxmins[2] <= touch->v.absmax[2] && clip->boxmaxs[0] >= touch->v.absmin[0]
			&& clip->boxmaxs[1] >= touch->v.absmin[1] && clip->boxmaxs[2] >= touch->v.absmin[2])
		{
			shot = VR_ItemShotClip (clip->passedict, touch, clip->start, clip->mins, clip->maxs, clip->end, &trace);
			if (shot == 0)
				continue;
			if (shot > 0)
			{
				if (clip->trace.allsolid)
					return;
				if (trace.fraction < clip->trace.fraction)
				{
					qboolean wasStartSolid = clip->trace.startsolid;
					clip->trace = trace;
					clip->trace.startsolid = wasStartSolid;
				}
				continue;
			}
		}
		// QVR: touchable non-solids never block, but shots and missiles stop at gibs and heads
		// (those that take damage: vr_gib_destroy).
		if (touch->v.solid == SOLID_NOT_BUT_TOUCHABLE && !(clip->hitgibs && touch->v.takedamage))
		{
			// QVR: but a corpse is in a player's or a monster's way (vr_corpse_collide_player, _monsters): its box, met by
			// the move's (the player's narrower one where it narrows, as SV_ClipMoveToBoxEntityQVR)
			if (!clip->bodymove || clip->hitmodel >= 0 || touch == clip->passedict)
				continue;
			narrow = clip->entbox;
			if (!VR_CorpseBox (clip->passedict, touch, clip->start, narrow ? clip->entmins : clip->mins,
				narrow ? clip->entmaxs : clip->maxs, corpsemins, corpsemaxs))
				continue;
			corpse = true;
		}
		if (touch == clip->passedict && !clip->hitpass)
			continue;
		// QVR: a player and the enemy his hand holds don't meet (vr_foegrab_step_in)
		if (clip->bodymove && VR_BodyContactPasses (clip->passedict, touch, clip->mins, clip->maxs))
			continue;
		// QVR: a player's box passes a prop or body he drags with H (vr_flat_grab_push): his walk pushes it through his hands
		if (clip->bodymove && clip->passedict && VR_DragPasses (clip->passedict, touch))
			continue;
		// QVR: a trigger linked as a solid (its solid changed after its link: game code's mistake, as the items a
		// trigger brings were, archive/ROUND22.md "The Matriarch of Decay") is passed through, not a fatal error; it is in
		// the right list at its next link.
		if (touch->v.solid == SOLID_TRIGGER)
		{
			Con_DWarning ("Trigger in clipping list: edict %d %s %s (passed through)\n", NUM_FOR_EDICT (touch),
				PR_GetString (touch->v.classname), PR_GetString (touch->v.model));
			continue;
		}
		// QVR END

		if (clip->type == MOVE_NOMONSTERS && touch->v.solid != SOLID_BSP)
			continue;

		// QVR BEGIN: a shot, missile or thrown thing meets another player's body as drawn (vr/vr_playerhit.cpp), not his box
		// (his drawn head reaches over it: its own bounds, not his box's)
		if (!corpse && touch->v.solid != SOLID_BSP && ((int)touch->v.flags & FL_CLIENT)
			&& !(clip->passedict && PROG_TO_EDICT(clip->passedict->v.owner) == touch && !clip->hitowner))
		{
			shot = VR_PlayerShotClip (touch, clip->start, clip->mins, clip->maxs, clip->end, clip->hittype, clip->hitmodel,
				clip->hitgibs, &trace);
			if (shot == 0)
				continue;
			if (shot > 0)
			{
				if (clip->trace.allsolid)
					return;
				if (trace.fraction < clip->trace.fraction)
				{
					qboolean wasStartSolid = clip->trace.startsolid;
					clip->trace = trace;
					clip->trace.startsolid = wasStartSolid;
				}
				continue;
			}
		}
		// QVR END

		if (clip->boxmins[0] > touch->v.absmax[0]
		|| clip->boxmins[1] > touch->v.absmax[1]
		|| clip->boxmins[2] > touch->v.absmax[2]
		|| clip->boxmaxs[0] < touch->v.absmin[0]
		|| clip->boxmaxs[1] < touch->v.absmin[1]
		|| clip->boxmaxs[2] < touch->v.absmin[2] )
			continue;

		if (clip->passedict && clip->passedict->v.size[0] && !touch->v.size[0])
			continue;	// points never interact

	// might intersect, so do an exact clip
		if (clip->trace.allsolid)
			return;
		if (clip->passedict)
		{
		 	if (PROG_TO_EDICT(touch->v.owner) == clip->passedict &&
				!VR_OwnPropMeets (clip->passedict, touch)) // QVR: not a solid prop a player threw
				continue;	// don't clip against own missiles
			// QVR BEGIN: but a missile come through a teleporter meets it: VR_PortalHitsOwner)
			if (PROG_TO_EDICT(clip->passedict->v.owner) == touch && !clip->hitowner)
				continue;	// don't clip against owner (QVR: but a missile come through a teleporter meets it: VR_PortalHitsOwner)
			if (touch->v.solid == SOLID_BBOX && VR_PoleSolidPasses (touch, clip->passedict))
				continue;	// QVR (ropes8d): a pole's box every climber on it passes, not only its owner
			// QVR END
		}

		// QVR BEGIN: precise hits (vr/vr_hitmodel.cpp): a monster's box (grown by the
		// tolerance) is only the broad phase; the move meets its model as drawn, or goes on through.
		// A monster moving (knocked back) into a missile doesn't meet it with its box: the missile's
		// own move meets its model.
		if (clip->passedict && VR_HitModelMoveFlags (touch) && VR_HitModelTarget (clip->passedict))
			continue;
		if (clip->portalplane && touch->v.solid != SOLID_BSP &&
			VR_HullClipPortal (touch, clip->start, clip->bspmins, clip->bspmaxs, clip->end,
				clip->portalplane, clip->portalturned, &trace))
		{
			// The clipped portion has already been tested against this solid.
		}
		else if (corpse) // QVR
			trace = SV_ClipMoveToCorpseQVR (touch, corpsemins, corpsemaxs, narrow, clip);
		else if (clip->hitmodel >= 0 && VR_HitModelTarget (touch))
		{
			if (!VR_HitModelClip (touch, clip->start, clip->mins, clip->maxs, clip->end, clip->hittype,
				clip->hitmodel, clip->trace.fraction, &trace))
				continue;
		}
		// QVR: missiles meet monsters with a fatter box, but not a corpse (vr_corpse_gib, touchable):
		// lying low, it would stop them well above it.
		else if (((int)touch->v.flags & FL_MONSTER) && touch->v.solid != SOLID_NOT_BUT_TOUCHABLE)
			trace = SV_ClipMoveToBoxEntityQVR (touch, clip->mins2, clip->maxs2, clip); // QVR
		// QVR: shots and missiles (and the flying grappling hook) meet a solid prop's drawn box as it is turned (a
		// tilted explosive box's empty corners let them by: vr_box3d_shot_shape).
		else if (touch->v.solid == SOLID_BBOX &&
			VR_PropShotClip (clip->passedict, touch, clip->start, clip->mins, clip->maxs, clip->end, clip->hittype, &trace))
			propshape = true;
		// QVR: a player's box meets a solid prop's drawn box as it is turned, not the box round it
		// (vr_box3d_player_shape).
		else if (touch->v.solid == SOLID_BBOX && clip->bodymove && clip->passedict &&
			VR_PropClip (clip->passedict, touch, clip->start, clip->mins, clip->maxs,
				clip->entbox ? clip->entmins : clip->mins,
				clip->entbox ? clip->entmaxs : clip->maxs,
				clip->end, &trace))
			propshape = true;
		else if (touch->v.solid != SOLID_BSP) // QVR
			trace = SV_ClipMoveToBoxEntityQVR (touch, clip->mins, clip->maxs, clip);
		// QVR END
		else
			trace = SV_ClipMoveToEntityQVR (touch, clip->start, clip->mins, clip->maxs, clip->end, clip); // QVR
		// QVR BEGIN: a pole's ledges and a prop toppled onto a player let him by
		if (touch->v.solid == SOLID_BBOX && trace.fraction < 1 && clip->passedict &&
			VR_PoleSolidLedge (touch, clip->passedict, &trace))
			continue;	// QVR (ropes11): a steep pole's boxes' ledges are passed (a body falls on beside it)
		// QVR: a player already inside a solid prop (toppled onto him) isn't held by it: he walks out. (Not with his
		// feet a little into its top: he is on it, and SV_CheckStuck puts him back on top.)
		if (trace.startsolid && clip->passedict &&
			VR_PropLetsOut (clip->passedict, touch, clip->start, clip->mins, clip->maxs, clip->end, propshape))
			continue;
		// QVR END
		if (trace.allsolid || trace.startsolid ||
		trace.fraction < clip->trace.fraction)
		{
			trace.ent = touch;
		 	if (clip->trace.startsolid)
			{
				clip->trace = trace;
				clip->trace.startsolid = true;
			}
			else
				clip->trace = trace;
		}
		else if (trace.startsolid)
			clip->trace.startsolid = true;
	}

// recurse down both sides
	if (node->axis == -1)
		return;

	if ( clip->boxmaxs[node->axis] > node->dist - AREA_LOOSE ) // QVR: loose (AREA_LOOSE)
		SV_ClipToLinks ( node->children[0], clip );
	if ( clip->boxmins[node->axis] < node->dist + AREA_LOOSE ) // QVR: loose (AREA_LOOSE)
		SV_ClipToLinks ( node->children[1], clip );
}


/*
==================
SV_MoveBounds
==================
*/
void SV_MoveBounds (vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, vec3_t boxmins, vec3_t boxmaxs)
{
	// QVR: was #if 0 / debug to test against everything (boxmins/maxs = -9999/9999) / #else -- dead upstream debug branch, cleanup3 2026-12-08
	int		i;

	for (i=0 ; i<3 ; i++)
	{
		if (end[i] > start[i])
		{
			boxmins[i] = start[i] + mins[i] - 1;
			boxmaxs[i] = end[i] + maxs[i] + 1;
		}
		else
		{
			boxmins[i] = end[i] + mins[i] - 1;
			boxmaxs[i] = start[i] + maxs[i] + 1;
		}
	}
	// QVR: was #endif (closed the dead #if 0 debug branch above), cleanup3 2026-12-08
}

/*
==================
SV_Move
==================
*/
static trace_t SV_MoveRun (vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int type, edict_t *passedict, const float *portalplane, const float *portalturned);

/*
==================
SV_MoveHoles

QVR: the blast-carved walls' pass-through (vr/vr_worldholes.cpp). A trace that stopped on the static world -- the
renderer discards the carved spheres' fragments, but the collision hull still stands there -- walks the crater with
the spheres' analytic reach (Q3's box test: the crater under the box's footprint, capped by the wall's probed
thickness), never re-tracing the un-carved hull. Doors, props and bodies are not carved (the walk's thickness probe
reads the world hull only), so only a world hit (edict 0) walks. Passable: the move resumes a fresh trace from
strictly behind the wall, where the hull is genuinely open, and the two merge (the fraction rescaled over the whole
move); the hole swallowing the move's whole rest completes it. Blocked: the trace is set in place at the crater's
contact. A buried box (startsolid) sitting in a crater's region -- inside a sphere, or near one by its own reach --
is let through (the hull is never carved, so a box sliding out of a crater reads buried even at its mouth); only one
buried far from every sphere is genuinely stuck. Capped: chained holes resume in turn. Main thread only (SV_Move):
the walk builds its carve record from the trace's exact hit and probes the wall's thickness, so nothing is cached.
==================
*/
static trace_t SV_MoveHoles (vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int type, edict_t *passedict, trace_t trace)
{
	vec3_t	dir, exitNormal, resume, centre, mid;
	float	len, resumeDist, stopDist;
	int		iter, res, i;

	VectorSubtract (end, start, dir);
	len = VectorNormalize (dir);
	if (len <= 0.f)
		return trace; // a point move: nowhere to walk

	for (iter = 0; iter < 4; ++iter)
	{
		trace_t	r;

		if (trace.startsolid || trace.allsolid)
		{	// the box is buried. The hull is never carved, so a box sliding out of a crater reads buried even at
			// its mouth -- its centre just outside the sphere, its body still in the lip hull -- and a stepwise
			// pass-through leaves it there each tick, frozen: so near a sphere (within its own reach beyond the
			// centre) the move is let through, and so is one wholly inside a sphere. Only a box buried far from
			// every sphere is genuinely stuck, and its trace is left as it is.
			trace_t	pass;
			float	he[3], reach;
			for (i = 0; i < 3; ++i)
			{
				mid[i] = (mins[i] + maxs[i]) * 0.5f;
				he[i]  = (maxs[i] - mins[i]) * 0.5f;
			}
			VectorAdd (start, mid, centre);
			reach = VectorNormalize (he); // the box's half-diagonal: how far its body reaches beyond its centre
			if (!VR_WorldHolesAt (centre) && !VR_WorldHolesNear (centre, reach))
				return trace; // buried far from every sphere: genuinely embedded, leave the trace as it is
			memset (&pass, 0, sizeof (pass));
			pass.fraction = 1.f;
			VectorCopy (end, pass.endpos);
			return pass;
		}

		if (trace.fraction >= 1.f || trace.ent != EDICT_NUM (0))
			return trace; // nothing hit, or not the static world: doors, props and bodies are never carved

		res = VR_WorldHolesWalk (start, mins, maxs, end, trace.fraction, trace.endpos,
			trace.plane.normal, trace.plane.dist, exitNormal, &resumeDist, &stopDist);
		if (res < 0)
			return trace; // not a carved wall, or blocked at the hit: leave the caller's trace as it is

		if (res == 1)
		{
			if (resumeDist >= len)
			{	// the hole swallows the move's whole rest: it completes through it
				trace_t	pass;
				memset (&pass, 0, sizeof (pass));
				pass.fraction = 1.f;
				VectorCopy (end, pass.endpos);
				return pass;
			}
			VectorMA (start, resumeDist, dir, resume);
			r = SV_MoveRun (resume, mins, maxs, end, type, passedict, NULL, NULL);
			if (r.startsolid || r.allsolid)
				return trace; // the box does not fit past the wall: blocked, as before
			if (r.fraction >= 1.f)
				return r; // the move goes through: nothing was met past the hole
			trace = r;
			trace.fraction = (resumeDist + r.fraction * (len - resumeDist)) / len; // rescaled over the whole move
			// (endpos, plane and ent are the resume's: the hit past the hole; the loop tries the next sphere)
		}
		else
		{	// blocked at the crater's contact: set the trace in place -- never re-trace the un-carved hull
			trace_t	stop;
			memset (&stop, 0, sizeof (stop));
			stop.fraction = stopDist / len;
			VectorMA (start, stopDist, dir, stop.endpos);
			VectorCopy (exitNormal, stop.plane.normal);
			stop.plane.dist = DotProduct (stop.endpos, exitNormal);
			stop.ent = trace.ent;
			return stop;
		}
	}
	return trace;
}

// QVR BEGIN: counted for the profiler; with vr_profile_detail 2, each timed ("trace"); the teleporters' moves
trace_t SV_Move (vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int type, edict_t *passedict)
{
	trace_t trace;
	const int svprof = vr_svprof_on; // QVR: the tick profiler's part (vr_svtickprof)
	++vr_profcounts.traces; // QVR: profile (the rest in SV_MoveRun)
	if (svprof)
		VR_SvProfPush (SVP_TRACE);
	if (!VR_PortalBodyMove (passedict, start, mins, maxs, end, type, &trace))
	{
		if (vr_profile_fine)
			VR_ProfileBegin ("trace");
		trace = SV_MoveRun (start, mins, maxs, end, type, passedict, NULL, NULL);
		trace = SV_MoveHoles (start, mins, maxs, end, type, passedict, trace); // QVR: the blast-carved spheres' pass-through
		if (vr_profile_fine)
			VR_ProfileEnd ();
	}
	if (svprof)
		VR_SvProfPop ();
	return trace;
}

trace_t SV_MovePortalHalf (vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int type,
	edict_t *passedict, const float plane[4])
{
	return SV_MoveRun (start, mins, maxs, end, type, passedict, plane, NULL);
}

trace_t SV_MovePortalTurned (vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int type,
	edict_t *passedict, const float plane[4], const float turned[12])
{
	return SV_MoveRun (start, mins, maxs, end, type, passedict, plane, turned);
}

/*
==================
SV_ClipToLeanBoxes

QVR: a shot, a missile or a point's trace (not a body's move) against the flat-screen players' leant upper bodies
(VR_LeanHitBoxes, vr/vr_flatmove.cpp: the head and the chest out of his box, while he leans round a corner). The nearer
hit wins, and it is his: the damage is his. His own shots and missiles pass them, as they pass his box.
==================
*/
static void SV_ClipToLeanBoxes (moveclip_t *clip)
{
	int			i, k, n;
	float		boxes[2][6];
	edict_t		*touch;
	trace_t		trace;
	hull_t		*hull;
	vec3_t		hullmins, hullmaxs;

	for (i = 1; i <= svs.maxclients; i++)
	{
		touch = EDICT_NUM (i);
		if (touch == clip->passedict)
			continue;
		if (clip->passedict && PROG_TO_EDICT (clip->passedict->v.owner) == touch && !clip->hitowner)
			continue;
		if (clip->passedict && PROG_TO_EDICT (touch->v.owner) == clip->passedict)
			continue;
		n = VR_LeanHitBoxes (touch, boxes);
		for (k = 0; k < n; k++)
		{
			if (clip->boxmins[0] > boxes[k][3] || clip->boxmins[1] > boxes[k][4] || clip->boxmins[2] > boxes[k][5] ||
				clip->boxmaxs[0] < boxes[k][0] || clip->boxmaxs[1] < boxes[k][1] || clip->boxmaxs[2] < boxes[k][2])
				continue;
			VectorSubtract (boxes[k], clip->maxs, hullmins);
			VectorSubtract (boxes[k] + 3, clip->mins, hullmaxs);
			hull = SV_HullForBox (hullmins, hullmaxs);
			memset (&trace, 0, sizeof (trace_t));
			trace.fraction = 1;
			trace.allsolid = true;
			VectorCopy (clip->end, trace.endpos);
			SV_RecursiveHullCheck (hull, hull->firstclipnode, 0, 1, (float *) clip->start, (float *) clip->end, &trace);
			if (trace.startsolid || trace.fraction >= clip->trace.fraction)
				continue; // (from inside it: not a hit on it; the world or a nearer one first)
			trace.ent = touch;
			clip->trace = trace;
		}
	}
}

static trace_t SV_MoveRun (vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int type, edict_t *passedict, const float *portalplane, const float *portalturned)
// QVR END
{
	moveclip_t	clip;
	int			i;

	memset ( &clip, 0, sizeof ( moveclip_t ) );

	// QVR BEGIN: a flag on the type (a traceline's "nomonsters").
	clip.hitgibs = (type & MOVE_HITGIBS) != 0;
	clip.hitmodel = VR_HitModelTolerance (type); // QVR: and precise hits (MOVE_HITMODEL and its class)
	clip.hitpass = (type & MOVE_HITPASS) != 0; // QVR: through a teleporter, at itself (your shot at your own image)
	clip.hitowner = clip.hitpass || VR_PortalHitsOwner (passedict);
	type &= ~MOVE_HITPASS;
	clip.hittype = type;
	type &= ~(MOVE_HITGIBS | MOVE_HITMODEL | MOVE_HITMODEL_CLASS);
	if (type == MOVE_MISSILE)
		clip.hitgibs = true;
	// QVR END

// clip to world
	// QVR BEGIN: the player's narrower box
	clip.portalplane = portalplane;
	clip.portalturned = portalturned;
	if (portalplane)
	{
		VectorCopy (mins, clip.bspmins);
		VectorCopy (maxs, clip.bspmaxs);
	}
	clip.bspbox = portalplane ? true : VR_HullMoveBox (passedict, mins, maxs, clip.bspmins, clip.bspmaxs); // QVR: the player's narrower box
	clip.entbox = VR_HullEntBox (passedict, mins, maxs, clip.entmins, clip.entmaxs); // QVR: ... against entities
	// QVR: a body moving (a box; not a shot, a missile or a precise hit's trace) meets players' narrower boxes
	clip.bodymove = type != MOVE_MISSILE && !clip.hitgibs && clip.hitmodel < 0 && maxs[0] - mins[0] > 0 && maxs[2] - mins[2] > 0;
	clip.trace = SV_ClipMoveToEntityQVR ( qcvm->edicts, start, mins, maxs, end, &clip ); // QVR
	// QVR END

	clip.start = start;
	clip.end = end;
	clip.mins = mins;
	clip.maxs = maxs;
	clip.type = type;
	clip.passedict = passedict;
	// QVR: a sight line meets only BSP models (questopt5); a flying missile's line also meets loose items: VR_ItemShotClip
	clip.bsponly = type == MOVE_NOMONSTERS && !(passedict && passedict->v.movetype == MOVETYPE_FLYMISSILE) &&
		!((int)sv_perf_off.value & 2);

	if (type == MOVE_MISSILE)
	{
		for (i=0 ; i<3 ; i++)
		{
			clip.mins2[i] = -VR_MissileExtent (15); // QVR
			clip.maxs2[i] = VR_MissileExtent (15); // QVR
		}
	}
	else
	{
		VectorCopy (mins, clip.mins2);
		VectorCopy (maxs, clip.maxs2);
	}

// create the bounding box of the entire move
	// QVR BEGIN (questopt5): only as far as the world stops it: an entity met farther on can't be the nearer hit (each
	// entity's own trace only replaces a nearer fraction; one at the start is in the box either way). A sight line
	// across a room walked every entity linked along its whole length.
	if (!portalplane && clip.trace.fraction < 1.f && !((int)sv_perf_off.value & 1))
	{
		vec3_t worldend;
		for (i=0 ; i<3 ; i++)
			worldend[i] = start[i] + clip.trace.fraction * (end[i] - start[i]);
		SV_MoveBounds ( start, clip.mins2, clip.maxs2, worldend, clip.boxmins, clip.boxmaxs );
	}
	else
		SV_MoveBounds ( start, clip.mins2, clip.maxs2, end, clip.boxmins, clip.boxmaxs );
	if (clip.hitmodel >= 0) // QVR: precise hits: the tolerance, and a model reaching out of its box (MOVE_HITMODEL_REACH)
	{
		for (i=0 ; i<3 ; i++)
		{
			clip.boxmins[i] -= clip.hitmodel + MOVE_HITMODEL_REACH;
			clip.boxmaxs[i] += clip.hitmodel + MOVE_HITMODEL_REACH;
		}
	}
	else if (clip.hitgibs || (clip.hittype & MOVE_HITMODEL)) // QVR: a shot or a missile: a grenade's cube reaching out of its point (VR_ShotTargetClip)
	{
		for (i=0 ; i<3 ; i++)
		{
			clip.boxmins[i] -= VR_SHOT_TARGET_REACH;
			clip.boxmaxs[i] += VR_SHOT_TARGET_REACH;
		}
	}
	// QVR END

// clip to entities
	SV_ClipToLinks ( sv_areanodes, &clip );
	// QVR BEGIN: a flat-screen player's leant upper body (vr/vr_flatmove.cpp)
	if (!clip.bodymove && type != MOVE_NOMONSTERS && !clip.trace.allsolid)
		SV_ClipToLeanBoxes (&clip); // QVR: a flat-screen player's leant upper body (vr/vr_flatmove.cpp)
	// QVR (ropes8c): a gun's shot, a melee blow or a missile meets the chains' links (vr/vr_climbrope.cpp; not the
	// grappling hook's, a thrown thing's or a body's move, nor sight lines: those pass, as through a rope)
	if (type != MOVE_NOMONSTERS && !clip.trace.allsolid && !clip.trace.startsolid &&
		(type == MOVE_MISSILE || ((clip.hittype & MOVE_HITMODEL) && ((clip.hittype & MOVE_HITMODEL_CLASS) >> MOVE_HITMODEL_CLASS_SHIFT) % 2 == 0)))
	{
		trace_t chain = clip.trace;
		if (VR_ChainShotClip (start, mins, maxs, end, passedict, &chain))
			clip.trace = chain;
	}
	// QVR END

	return clip.trace;
}

