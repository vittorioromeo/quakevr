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

#ifndef _QUAKE_WORLD_H
#define _QUAKE_WORLD_H

// QVR BEGIN: includes and C linkage (the quakedef.h split; C++ includers)
#include "q_defs.h"
#include "edict.h"
#include "gl_model.h"

#ifdef __cplusplus
extern "C" {
#endif
// QVR END

typedef struct
{
	vec3_t	normal;
	float	dist;
} plane_t;

typedef struct trace_t // QVR (includes12): tagged for forward typedefs (vr_api.h)
{
	qboolean	allsolid;	// if true, plane is not valid
	qboolean	startsolid;	// if true, the initial point was in a solid area
	qboolean	inopen, inwater;
	float	fraction;		// time completed, 1.0 = didn't hit anything
	vec3_t	endpos;			// final position
	plane_t	plane;			// surface normal at impact
	edict_t	*ent;			// entity the surface is on
} trace_t;


#define	MOVE_NORMAL		0
#define	MOVE_NOMONSTERS	1
#define	MOVE_MISSILE	2
// QVR BEGIN: flags added to a move type (the hit model, gibs, portals)
#define	MOVE_HITGIBS	256	// QVR, added to a type: also hit gibs and heads (touchable non-solids that take damage), as missiles do
#define	MOVE_HITMODEL	512	// QVR, added to a type: monsters' models, not their boxes (vr/vr_hitmodel.cpp)
#define	MOVE_HITMODEL_CLASS_SHIFT	10	// QVR: and its class (the tolerance) in the two bits above: guns, grapple, melee, thrown
#define	MOVE_HITMODEL_CLASS	(3 << MOVE_HITMODEL_CLASS_SHIFT)
#define	MOVE_PORTALS	4096	// QVR, traceline: on through the teleporters it crosses (vr/vr_portals.cpp, vr_portals_walk)
#define	MOVE_HITPASS	8192	// QVR, added to a type: the pass entity itself (and its owner) is hit: a path come out of a teleporter (your shot at your own image)
#define	MOVE_HITMODEL_REACH	96	// QVR: units a model is found out of its box (an ogre's chainsaw: 33; a walking monster drawn behind it: a dog's step, 64)
// QVR END


#if !defined(__cplusplus) || (!defined(QVR_CLIENT_TU) && !defined(QVR_SHARED_TU)) // QVR: lifecycle and links are server-only
void SV_ClearWorld (void);
// called after the world model has been loaded, before linking any entities

void SV_UnlinkEdict (edict_t *ent);
// call before removing an entity, and before trying to move one,
// so it doesn't clip against itself
// flags ent->v.modified

void SV_LinkEdict (edict_t *ent, qboolean touch_triggers);
void SV_TouchHurtLinks (edict_t *ent);		// QVR (world.c): the trigger_hurt brushes it meets touch it (a live monster's ragdoll)
void SV_PushGridLinked (edict_t *ent);		// QVR (sv_phys.c): SV_LinkEdict, its abs box set: in this tick's pusher grid
void SV_PushGridAllocated (edict_t *ent);	// QVR (sv_phys.c): ED_Alloc: a pusher candidate for the rest of the tick
// Needs to be called any time an entity changes origin, mins, maxs, or solid
// flags ent->v.modified
// sets ent->v.absmin and ent->v.absmax
// if touchtriggers, calls prog functions for the intersected triggers

// QVR: these use the server's live world and VM. Client code uses vr_trace_client.hpp.
#endif // QVR: world lifecycle
#if !defined(QVR_CLIENT_TU) && !defined(QVR_SHARED_TU)
int SV_PointContents (vec3_t p);
int SV_TruePointContents (vec3_t p);
// returns the CONTENTS_* value from the world at the given point.
// does not check any entities at all
// the non-true version remaps the water current contents to content_water

edict_t	*SV_TestEntityPosition (edict_t *ent);

trace_t SV_Move (vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int type, edict_t *passedict);
// mins and maxs are reletive

// if the entire move stays in a solid volume, trace.allsolid will be set

// if the starting point is in a solid, it will be allowed to move out
// to an open area

// nomonsters is used for line of sight or edge testing, where mosnters
// shouldn't be considered solid objects

// passedict is explicitly excluded from clipping checks (normally NULL)

// QVR BEGIN: SV_Move cut at a teleporter's plane (vr/vr_portals.cpp)
trace_t SV_MovePortalHalf (vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int type,
    edict_t *passedict, const float plane[4], int body); // body: PORTAL_BODY_...
// and a box turned about the middle of mins..maxs (its bound): turned, 9 floats its axes (columns), 3 its half size.
trace_t SV_MovePortalTurned (vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int type,
	edict_t *passedict, const float plane[4], const float turned[12], int body);
#define PORTAL_BODY_NONE	0	// not a body's own move (a hand's reach, a thing's place)
#define PORTAL_BODY_HERE	1	// a body's own move: its half where it stands, meeting other bodies as in the room
#define PORTAL_BODY_THERE	2	// ... its half out of the other gate
// QVR END

#endif // !QVR_CLIENT_TU

qboolean SV_RecursiveHullCheck (hull_t *hull, int num, float p1f, float p2f, vec3_t p1, vec3_t p2, trace_t *trace);
int SV_HullPointContents (hull_t *hull, int num, vec3_t p);
void SV_InitBoxHull (void);						// QVR (ropes8d): the box hull, also on a remote client (vr_climbrope.cpp clientSolidTrace)
hull_t *SV_HullForBox (vec3_t mins, vec3_t maxs);	// ... a box as a hull

#ifdef __cplusplus // QVR: closes the C linkage above
}
#endif
#endif	/* _QUAKE_WORLD_H */

