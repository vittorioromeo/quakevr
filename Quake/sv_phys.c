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
// sv_phys.c

// QVR BEGIN: includes (the quakedef.h split: this file's own)
#include "vr/iw/pr_extfields.h" // QVR
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include "cmd.h" // (vr/iw/*.c, included below)
#include <math.h>
#include <string.h> // (vr/iw/sv_phys_pushgrid.c, included below: memset)
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "zone.h"
#include "mathlib.h"
#ifdef USE_SSE2
#include <emmintrin.h> // (its SSE2 paths)
#endif
#include "cvar.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "host.h"
#include "vr/vr_tracy.h"
#include "vr/vr_api_core.h"
#include "vr/vr_api_host.h"
#include "vr/vr_api_progs.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_phys.h"
#include "vr/vr_svtickprof.h" // QVR: the server tick's profiler (vr_svtickprof)
#include "cvar_type.h"
// QVR END

// QVR: `call` in a profiling zone of its own (Release-Tracy; nothing in other builds): the player's physics, a few a tick
#define SV_ZONE(name, call) do { VR_TRACY_SCOPE (name); call; } while (0)

/*


pushmove objects do not obey gravity, and do not interact with each other or trigger fields, but block normal movement and push normal objects when they move.

onground is set for toss objects when they come to a complete rest.  it is set for steping or walking objects

doors, plats, etc are SOLID_BSP, and MOVETYPE_PUSH
bonus items are SOLID_TRIGGER touch, and MOVETYPE_TOSS
corpses are SOLID_NOT and MOVETYPE_TOSS
crates are SOLID_BBOX and MOVETYPE_TOSS
walking monsters are SOLID_SLIDEBOX and MOVETYPE_STEP
flying/floating monsters are SOLID_SLIDEBOX and MOVETYPE_FLY

solid_edge items only clip against bsp models.

*/

#include "vr/vr_movement_settings.h" // QVR: movement tuning shared with prediction
cvar_t	sv_maxvelocity = {"sv_maxvelocity","2000",CVAR_NONE};
cvar_t	sv_nostep = {"sv_nostep","0",CVAR_NONE};
cvar_t	sv_freezenonclients = {"sv_freezenonclients","0",CVAR_NONE};


#define	MOVE_EPSILON	0.01

void SV_Physics_Toss (edict_t *ent);
// QVR: was SV_CheckAllEnts (dead upstream debug function + banner, 25 lines; cleanup3 2026-12-08)


/*
================
SV_CheckVelocity
================
*/
void SV_CheckVelocity (edict_t *ent)
{
	int		i;
	// QVR: AD's small-collision shells use FLY but still need the same speed and direction as large shells.
	const qboolean missile = (int)ent->v.movetype == MOVETYPE_FLYMISSILE ||
		((int)ent->v.movetype == MOVETYPE_FLY && !strcmp (PR_GetString (ent->v.classname), "proj_bullet"));

//
// bound velocity
//
	for (i=0 ; i<3 ; i++)
	{
		if (IS_NAN(ent->v.velocity[i]))
		{
			Con_Printf ("Got a NaN velocity on %s\n", PR_GetString(ent->v.classname));
			ent->v.velocity[i] = 0;
		}
		if (IS_NAN(ent->v.origin[i]))
		{
			Con_Printf ("Got a NaN origin on %s\n", PR_GetString(ent->v.classname));
			ent->v.origin[i] = 0;
		}
		// QVR BEGIN: a missile (MOVETYPE_FLYMISSILE: a nail, a bolt) is bounded below, its direction kept: clamped an axis at a
		// time, one flying faster than sv_maxvelocity along an axis was turned off its aim (the nail pistol's 2600 u/s
		// nails, aimed along a world axis, went up to 3.9 degrees off the sights: docs/vr-port/archive/ROUND22.md, "Nail pistol
		// shot angle").
		if (missile)
			continue;
		// QVR END
		if (ent->v.velocity[i] > sv_maxvelocity.value)
			ent->v.velocity[i] = sv_maxvelocity.value;
		else if (ent->v.velocity[i] < -sv_maxvelocity.value)
			ent->v.velocity[i] = -sv_maxvelocity.value;
	}
	// QVR BEGIN: a missile's speed bounded as a whole, its direction kept (above)
	if (missile)
	{
		float top = q_max (sv_maxvelocity.value * 1.7320508f, 4500.f);
		const float speed = VectorLength (ent->v.velocity);
		// Leave room for the nail pistol's 4765.5 u/s plus inherited motion. Keep other missiles' cap.
		if (speed > top)
		{
			const char *name = PR_GetString (ent->v.classname);
			if (!strcmp (name, "spike") || !strcmp (name, "lava_spike"))
				top = q_max (top, 6000.f);
		}
		if (speed > top && top > 0.f)
			VectorScale (ent->v.velocity, top / speed, ent->v.velocity);
	}
	// QVR END
}

/*
=============
SV_RunThink

Runs thinking code if time.  There is some play in the exact time the think
function will be called, because it is called before any movement is done
in a frame.  Not used for pushmove objects, because they must be exact.
Returns false if the entity removed itself.
=============
*/
qboolean SV_RunThink (edict_t *ent)
{
	float	thinktime;

	if (!VR_RunThink2 (ent)) // QVR: second think timer
		return false;

	thinktime = ent->v.nextthink;
	if (thinktime <= 0 || thinktime > qcvm->time + VR_ThinkFrame (host_frametime)) // QVR: the world's frame, in the player's time too
		return true;

	if (VR_ThinkSpreadDefer (ent))
		return true; // QVR: a crowd's think waits a frame (vr_think_spread); it runs next frame at that frame's time

	if (thinktime < qcvm->time)
		thinktime = qcvm->time;	// don't let things stay in the past.
								// it is possible to start that way
								// by a trigger with a local time.

	ent->oldthinktime = thinktime;
	ent->oldframe = ent->v.frame; //johnfitz

	ent->v.nextthink = 0;
	pr_global_struct->time = thinktime;
	pr_global_struct->self = EDICT_TO_PROG(ent);
	pr_global_struct->other = EDICT_TO_PROG(qcvm->edicts);
	PR_ExecuteProgram (ent->v.think);
	ent->thinkcount += 1; // QVR: its thinks (the game's thinkcount)
	VR_ThinkSpreadRan (ent); // QVR: vr_think_spread_stats

	return !ent->free;
}

/*
==================
SV_Impact

Two entities have touched, so run their touch functions
==================
*/
void SV_Impact (edict_t *e1, edict_t *e2)
{
	int		old_self, old_other;

	old_self = pr_global_struct->self;
	old_other = pr_global_struct->other;

	pr_global_struct->time = qcvm->time;
	VR_ShootlightsImpact (e1, e2); // QVR: a missile meeting a lamp of a light texture (shootlights)
	if (e1->v.touch && e1->v.solid != SOLID_NOT)
	{
		pr_global_struct->self = EDICT_TO_PROG(e1);
		pr_global_struct->other = EDICT_TO_PROG(e2);
		PR_ExecuteProgram (e1->v.touch);
	}

	// QVR: never a freed e2's touch (e1's touch can remove it; after vkQuake c664a5b3). A freed e1 still reaches e2's touch as
	// `other`, as in id's engine: a missile removing itself in its touch is the usual case and QC expects e2's to run.
	if (!e2->free && e2->v.touch && e2->v.solid != SOLID_NOT && !VR_FlatPressClaims (e1, e2)) // QVR: not a button a flat hand reaches for (its touch presses it)
	{
		pr_global_struct->self = EDICT_TO_PROG(e2);
		pr_global_struct->other = EDICT_TO_PROG(e1);
		PR_ExecuteProgram (e2->v.touch);
	}

	pr_global_struct->self = old_self;
	pr_global_struct->other = old_other;
}


/*
==================
ClipVelocity

Slide off of the impacting object
returns the blocked flags (1 = floor, 2 = step / wall)
==================
*/
#define	STOP_EPSILON	0.1

int ClipVelocity (vec3_t in, vec3_t normal, vec3_t out, float overbounce)
{
	float	backoff;
	float	change;
	int		i, blocked;

	blocked = 0;
	if (normal[2] > 0)
		blocked |= 1;		// floor
	if (!normal[2])
		blocked |= 2;		// step

	backoff = DotProduct (in, normal) * overbounce;

	for (i=0 ; i<3 ; i++)
	{
		change = normal[i]*backoff;
		out[i] = in[i] - change;
		if (out[i] > -STOP_EPSILON && out[i] < STOP_EPSILON)
			out[i] = 0;
	}

	return blocked;
}


/*
============
SV_FlyMove

The basic solid body movement clip that slides along multiple planes
Returns the clipflags if the velocity was modified (hit something solid)
1 = floor
2 = wall / step
4 = dead stop
If steptrace is not NULL, the trace of any vertical wall hit will be stored
============
*/
#define	MAX_CLIP_PLANES	5
int SV_FlyMove (edict_t *ent, float time, trace_t *steptrace)
{
	int			bumpcount, numbumps;
	vec3_t		dir;
	float		d;
	int			numplanes;
	vec3_t		planes[MAX_CLIP_PLANES];
	vec3_t		primal_velocity, original_velocity, new_velocity;
	int			i, j;
	trace_t		trace;
	vec3_t		end;
	float		time_left;
	int			blocked;
	int			grip; // QVR

	numbumps = 4;

	blocked = 0;
	VectorCopy (ent->v.velocity, original_velocity);
	VectorCopy (ent->v.velocity, primal_velocity);
	numplanes = 0;

	time_left = time;

	for (bumpcount=0 ; bumpcount<numbumps ; bumpcount++)
	{
		if (!ent->v.velocity[0] && !ent->v.velocity[1] && !ent->v.velocity[2])
			break;

		for (i=0 ; i<3 ; i++)
			end[i] = ent->v.origin[i] + time_left * ent->v.velocity[i];

		// QVR BEGIN: a player's move traces, zoned (the C6 hitches: archive/ROUND22.md)
#ifdef QVR_TRACY
		if (NUM_FOR_EDICT (ent) <= svs.maxclients)
		{
			VR_TRACY_SCOPE ("SV client move trace");
			trace = SV_Move (ent->v.origin, ent->v.mins, ent->v.maxs, end, false, ent);
		}
		else
#endif
		// QVR END
		trace = SV_Move (ent->v.origin, ent->v.mins, ent->v.maxs, end, false, ent);
		VR_WalkMoveDebug (ent, "  bump", &trace); // QVR: vr_debug_walkmove

		if (trace.allsolid)
		{	// entity is trapped in another solid
			VectorCopy (vec3_origin, ent->v.velocity);
			return 3;
		}

		if (trace.fraction > 0)
		{	// actually covered some distance
			VectorCopy (trace.endpos, ent->v.origin);
			VR_FindRadius_Dirty (ent); // QVR: moved, not linked before SV_Impact's QuakeC (findradius tests it by itself)
			VectorCopy (ent->v.velocity, original_velocity);
			numplanes = 0;
		}

		if (trace.fraction == 1)
			 break;		// moved the entire distance

		if (!trace.ent)
			Sys_Error ("SV_FlyMove: !trace.ent");

		grip = VR_CarvedGround (ent, &trace); // QVR: a hole's own steep face: stood on, or climbed as a step
		if (trace.plane.normal[2] > 0.7 || grip == VR_GRIP_STAND) // QVR
		{
			blocked |= 1;		// floor
			if (trace.ent->v.solid == SOLID_BSP || VR_StandsOn (ent, trace.ent, trace.plane.normal)) // QVR: a player on a solid prop
			{
				ent->v.flags =	(int)ent->v.flags | FL_ONGROUND;
				ent->v.groundentity = EDICT_TO_PROG(trace.ent);
				VR_GroundPlaneMet (ent, trace.plane.normal); // QVR: vr_slope_walk
			}
		}
		else
			VR_PlayerBumps (ent, trace.ent, trace.plane.normal); // QVR: a player walking into a solid prop shoves it
		if (!trace.plane.normal[2] || grip == VR_GRIP_STEP) // QVR
		{
			blocked |= 2;		// step
			if (steptrace)
				*steptrace = trace;	// save for player extrafriction
		}

//
// run the impact function
//
		// QVR BEGIN: a player's impacts, zoned (QC and the VR hooks round it)
#ifdef QVR_TRACY
		if (NUM_FOR_EDICT (ent) <= svs.maxclients)
		{
			VR_TRACY_SCOPE ("SV client impact");
			SV_Impact (ent, trace.ent);
		}
		else
#endif
		// QVR END
		SV_Impact (ent, trace.ent);
		if (ent->free)
			break;		// removed by the impact function


		time_left -= time_left * trace.fraction;

	// QVR BEGIN: the same plane again, not moved since: as Quake 3's slide move, nudge the velocity out of it (1 unit a second)
	// and go on; with itself as a crease it stopped dead. A solid prop's trace (Quake 3's brush trace,
	// vr_box3d_player_shape) does this: sliding along its face from DIST_EPSILON off it, ClipVelocity's STOP_EPSILON
	// leaves the velocity a hair into it, which its trace meets at once (a player sliding down a steep box was stopped
	// every few frames: archive/ROUND21.md, "Sliding off steep boxes"). Quake's hull traces only meet a plane they cross.
		for (i=0 ; i<numplanes ; i++)
			if (DotProduct (trace.plane.normal, planes[i]) > 0.99)
				break;
		if (i < numplanes)
		{
			if (steptrace) // walking player: adjacent walkable slopes can meet this test too
				VR_NudgeWalkPlane (ent->v.velocity, trace.plane.normal, planes[i]);
			else
				VectorAdd (trace.plane.normal, ent->v.velocity, ent->v.velocity);
			VR_FindRadius_MayMove (ent); // QVR (questopt5-19): findradiusmoving's movers
			continue;
		}
	// QVR END

	// cliped to another plane
		if (numplanes >= MAX_CLIP_PLANES)
		{	// this shouldn't really happen
			VectorCopy (vec3_origin, ent->v.velocity);
			return 3;
		}

		VectorCopy (trace.plane.normal, planes[numplanes]);
		numplanes++;

//
// modify original_velocity so it parallels all of the clip planes
//
		for (i=0 ; i<numplanes ; i++)
		{
			ClipVelocity (original_velocity, planes[i], new_velocity, 1);
			for (j=0 ; j<numplanes ; j++)
				if (j != i)
				{
					if (DotProduct (new_velocity, planes[j]) < 0)
						break;	// not ok
				}
			if (j == numplanes)
				break;
		}

		if (i != numplanes)
		{	// go along this plane
			VectorCopy (new_velocity, ent->v.velocity);
			VR_FindRadius_MayMove (ent); // QVR (questopt5-19): findradiusmoving's movers
		}
		else
		{	// go along the crease
			if (numplanes != 2)
			{
//				Con_Printf ("clip velocity, numplanes == %i\n",numplanes);
				VectorCopy (vec3_origin, ent->v.velocity);
				return 7;
			}
			CrossProduct (planes[0], planes[1], dir);
			d = DotProduct (dir, ent->v.velocity);
			VectorScale (dir, d, ent->v.velocity);
			VR_FindRadius_MayMove (ent); // QVR (questopt5-19): findradiusmoving's movers
		}

//
// if original velocity is against the original velocity, stop dead
// to avoid tiny occilations in sloping corners
//
		if (DotProduct (ent->v.velocity, primal_velocity) <= 0)
		{
			VectorCopy (vec3_origin, ent->v.velocity);
			return blocked;
		}
	}

	return blocked;
}


/*
============
SV_AddGravity

============
*/
void SV_AddGravity (edict_t *ent)
{
	float	ent_gravity;
	eval_t	*val;

	val = GetEdictGravity (ent); // QVR: not found by name each time
	if (val && val->_float)
		ent_gravity = val->_float;
	else
		ent_gravity = 1.0;

	ent->v.velocity[2] -= ent_gravity * sv_gravity.value * host_frametime;
	VR_FindRadius_MayMove (ent); // QVR (questopt5-19): findradiusmoving's movers
}


/*
===============================================================================

PUSHMOVE

===============================================================================
*/

/*
============
SV_PushEntity

Does not change the entities velocity at all
============
*/
trace_t SV_PushEntity (edict_t *ent, vec3_t push)
{
	trace_t	trace;
	vec3_t	end;

	VectorAdd (ent->v.origin, push, end);

	if (ent->v.movetype == MOVETYPE_FLYMISSILE)
		trace = SV_Move (ent->v.origin, ent->v.mins, ent->v.maxs, end, MOVE_MISSILE | VR_HitModelMoveFlags (ent), ent); // QVR: precise hits
	else if (ent->v.solid == SOLID_TRIGGER || ent->v.solid == SOLID_NOT || ent->v.solid == SOLID_NOT_BUT_TOUCHABLE) // QVR
	// only clip against bmodels
		trace = SV_Move (ent->v.origin, ent->v.mins, ent->v.maxs, end, MOVE_NOMONSTERS, ent);
	else
		trace = SV_Move (ent->v.origin, ent->v.mins, ent->v.maxs, end, MOVE_NORMAL | VR_HitModelMoveFlags (ent), ent); // QVR: a grenade's too
	VR_SelfShotMove (ent, &trace, end); // QVR: a hand's missile meets its shooter's own drawn body first (vr_selfshot)

	VectorCopy (trace.endpos, ent->v.origin);
	SV_LinkEdict (ent, true);

	// QVR BEGIN: SV_LinkEdict (true) runs the triggers' touches, which can free ent or trace.ent: no impact then (after vkQuake
	// 5dfca693, 96dae868)
	if (trace.ent && !ent->free && !trace.ent->free)
	{
		VR_MissileHitDebug (ent, trace.ent, &trace); // QVR: vr_debug_missiles
		SV_Impact (ent, trace.ent);
	}
	// QVR END

	return trace;
}


// QVR BEGIN (ambfix3, his flat note e1m4 15-32-40): a map pickup floating at Item Float Height (VR_PickupObj_Place:
// MOVETYPE_NONE, touchable, until a hand takes or knocks it) over the pusher PlaceItem dropped it onto rides it, as
// Quake's item (MOVETYPE_TOSS, on the ground on it) does: e1m4's armour comes down on its train.
static qboolean SV_FloatingRider (edict_t *check, edict_t *pusher)
{
	return check->v.movetype == MOVETYPE_NONE && ((int)check->v.flags & FL_ITEM) &&
		check->v.solid == SOLID_NOT_BUT_TOUCHABLE && PROG_TO_EDICT (check->v.groundentity) == pusher;
}
// QVR END

#include "vr/iw/sv_phys_pushgrid.c" // QVR: the pushers' candidate grid (sv_fastpushmove) (moved out as it was)
/*
============
SV_PushMove
============
*/
cvar_t sv_gameplayfix_elevators = {"sv_gameplayfix_elevators", "2", CVAR_ARCHIVE}; // 0=off; 1=clients only; 2=all entities
void SV_PushMove (edict_t *pusher, float movetime)
{
	int			i, e;
	vec3_t		querymins, querymaxs; // QVR: the sweep (the grid's query)
	qboolean	fast; // QVR: the grid's candidates, else every edict
	int			ci; // QVR: the next candidate
	edict_t		*check, *block;
	qboolean	hanging; // QVR
	vec4_t		mins, maxs, move;
	vec3_t		entorig, pushorig;
	float		solid_backup;
	int			num_moved;
	edict_t		**moved_edict; //johnfitz -- dynamically allocate
	vec3_t		*moved_from; //johnfitz -- dynamically allocate
	int			mark; //johnfitz

	if (!pusher->v.velocity[0] && !pusher->v.velocity[1] && !pusher->v.velocity[2])
	{
		pusher->v.ltime += movetime;
		return;
	}

	for (i=0 ; i<3 ; i++)
	{
		move[i] = pusher->v.velocity[i] * movetime;
		mins[i] = pusher->v.absmin[i] + move[i];
		maxs[i] = pusher->v.absmax[i] + move[i];
		querymins[i] = q_min (pusher->v.absmin[i], mins[i]); // QVR: riders sit on the old box
		querymaxs[i] = q_max (pusher->v.absmax[i], maxs[i]);
	}
	querymaxs[2] += VR_PushFloatReach (); // QVR (ambfix3): the map's pickups floating over it ride it too (below)

	VectorCopy (pusher->v.origin, pushorig);

// move the pusher to it's final position

	VectorAdd (pusher->v.origin, move, pusher->v.origin);
	pusher->v.ltime += movetime;
	SV_LinkEdict (pusher, false);

	//johnfitz -- dynamically allocate
	mark = Temp_Mark (); // QVR: the temporary stack, not the hunk (zone.h)
	moved_edict = (edict_t **) Temp_Alloc (qcvm->num_edicts*sizeof(edict_t *));
	moved_from = (vec3_t *) Temp_Alloc (qcvm->num_edicts*sizeof(vec3_t));
	//johnfitz

// see if any solid entities are inside the final position
	num_moved = 0;
	// QVR BEGIN: from the second pusher moving this tick, the grid's candidates near the sweep (see above)
	fast = false;
	ci = 0;
	if (sv_fastpushmove.value && qcvm == &sv.qcvm)
	{
		if (!pushgrid.active && ++pushgrid.movers >= (sv_fastpushmove.value >= 2 ? 1 : 2)) // (2: from the first, to test it)
			PushGrid_Build ();
		pushgrid.regather = false;
		if (pushgrid.active)
			fast = PushGrid_Gather (querymins, querymaxs, qcvm->edicts);
		if (fast)
		{
			sv_pushgrid_pushes++;
			sv_pushgrid_cands += pushgrid.numcand;
			if (sv_fastpushmove.value >= 2)
				PushGrid_Verify (pusher, mins, maxs);
		}
	}
	check = qcvm->edicts;
	e = 0;
	for (;;)
	{
		qboolean riding, floating;
		int movemask;
		if (fast)
		{
			if (pushgrid.regather)
			{	// an edict past this one moved or came: the rest again
				pushgrid.regather = false;
				ci = 0;
				fast = PushGrid_Gather (querymins, querymaxs, check);
			}
		}
		if (fast)
		{
			if (ci >= pushgrid.numcand)
				break;
			check = pushgrid.cand[ci++];
			e = NUM_FOR_EDICT (check);
			pushgrid.cursor = check;
		}
		else
		{
			if (++e >= qcvm->num_edicts)
				break;
			check = NEXT_EDICT (check);
		}
		if (check->free)
			continue;
		movemask = 1 << (int)check->v.movetype;
		floating = SV_FloatingRider (check, pusher); // QVR (ambfix3): a map pickup floating over it rides it
		if (!floating && (movemask & ((1<<MOVETYPE_PUSH) | (1<<MOVETYPE_NONE) | (1<<MOVETYPE_NOCLIP))))
			continue;
	// if the entity is standing on the pusher, it will definately be moved
		// QVR: or a player hanging from it (only a client hangs; VR_ClimbHangsFrom is 0 for the rest). Its
		// box tested before Box3D's skip (both only read): most of a big map's entities are nowhere near the pusher
		// (MG3.md M3-28: secret2's movers walk 1800 entities each), the same ones moved or skipped as before.
		hanging = e <= svs.maxclients ? VR_ClimbHangsFrom (check, pusher) : 0;
		riding = (((int)check->v.flags & FL_ONGROUND) && PROG_TO_EDICT(check->v.groundentity) == pusher) || hanging || floating;
		if (!riding)
		{
#ifdef USE_SSE2
			__m128 check_absmin_vec = _mm_loadu_ps (check->v.absmin);
			__m128 check_absmax_vec = _mm_loadu_ps (check->v.absmax);
			__m128 maxs_vec = _mm_loadu_ps (maxs);
			__m128 mins_vec = _mm_loadu_ps (mins);
			if (_mm_movemask_ps (_mm_cmpnlt_ps (check_absmin_vec, maxs_vec)) & 7)
				continue;
			if (_mm_movemask_ps (_mm_cmpngt_ps (check_absmax_vec, mins_vec)) & 7)
				continue;
#else
			if ( check->v.absmin[0] >= maxs[0]
			|| check->v.absmin[1] >= maxs[1]
			|| check->v.absmin[2] >= maxs[2]
			|| check->v.absmax[0] <= mins[0]
			|| check->v.absmax[1] <= mins[1]
			|| check->v.absmax[2] <= mins[2] )
				continue;
#endif
		}
		if (VR_PushSkips (check)) // QVR: Box3D's rigid bodies ride it by contact
			continue;
		if (!riding)
		{
		// see if the ent's bbox is inside the pusher's final position
			if (!SV_TestEntityPosition (check))
				continue;
		}
		// QVR END

	// remove the onground flag for non-players
		if (check->v.movetype != MOVETYPE_WALK)
			check->v.flags = (int)check->v.flags & ~FL_ONGROUND;

		VectorCopy (check->v.origin, entorig);
		VectorCopy (check->v.origin, moved_from[num_moved]);
		moved_edict[num_moved] = check;
		num_moved++;

		// try moving the contacted entity
		// https://www.quake-info-pool.net/q1/qfix.htm#movetype_push
		solid_backup = pusher->v.solid;
		if (solid_backup == SOLID_BSP ||
			solid_backup == SOLID_BBOX ||
			solid_backup == SOLID_SLIDEBOX)
		{
			pusher->v.solid = SOLID_NOT;
			SV_PushEntity (check, move);
			pusher->v.solid = solid_backup;
			VR_FindRadius_Dirty (pusher); // QVR: solid again in C (findradius tests it by itself until it is linked)
		}

	// if it is still inside the pusher, block
		block = SV_TestEntityPosition (check);
		if (!block && hanging && VR_ClimbCarryBlocked (check, pusher, entorig, move)) // QVR: carried into something
			block = qcvm->edicts;
		if (block)
		{	// fail the move
			if (check->v.mins[0] == check->v.maxs[0])
				continue;
			if (check->v.solid == SOLID_NOT_BUT_TOUCHABLE) // QVR: never blocks
				continue;
			if (check->v.solid == SOLID_NOT || check->v.solid == SOLID_TRIGGER)
			{	// corpse
				check->v.mins[0] = check->v.mins[1] = 0;
				VectorCopy (check->v.mins, check->v.maxs);
				continue;
			}

			// try moving the entity up a bit if it's blocked by the pusher while also standing on it
			if (riding && block == pusher &&
				(sv_gameplayfix_elevators.value >= 2.f ||
				(sv_gameplayfix_elevators.value && e <= svs.maxclients)))
			{
				check->v.origin[2] += DIST_EPSILON;
				if (!SV_TestEntityPosition (check))
				{
					// notify developer about potential issue
					if (map_checks.value || developer.value)
					{
						vec3_t check_center, pusher_center;

						VectorAdd (check->v.absmin, check->v.absmax, check_center);
						VectorScale (check_center, 0.5f, check_center);
						VectorAdd (pusher->v.absmin, pusher->v.absmax, pusher_center);
						VectorScale (pusher_center, 0.5f, pusher_center);

						Con_Warning ("sv_gameplayfix_elevators nudged %s #%d at (%.0f %.0f %.0f) above %s #%d at (%.0f %.0f %.0f)\n",
							PR_GetString (check->v.classname), NUM_FOR_EDICT (check), check_center[0], check_center[1], check_center[2],
							PR_GetString (pusher->v.classname), NUM_FOR_EDICT (pusher), pusher_center[0], pusher_center[1], pusher_center[2]
						);
					}

					// move on to next entity
					continue;
				}
			}

			VectorCopy (entorig, check->v.origin);
			SV_LinkEdict (check, true);

			VectorCopy (pushorig, pusher->v.origin);
			SV_LinkEdict (pusher, false);
			pusher->v.ltime -= movetime;

			// if the pusher has a "blocked" function, call it
			// otherwise, just stay in place until the obstacle is gone
			if (pusher->v.blocked)
			{
				pr_global_struct->self = EDICT_TO_PROG(pusher);
				pr_global_struct->other = EDICT_TO_PROG(check);
				PR_ExecuteProgram (pusher->v.blocked);
			}

		// move back any entities we already moved
			for (i=0 ; i<num_moved ; i++)
			{
				VectorCopy (moved_from[i], moved_edict[i]->v.origin);
				SV_LinkEdict (moved_edict[i], false);
			}
			Temp_FreeToMark (mark); //johnfitz
			pushgrid.cursor = NULL; // QVR
			return;
		}
	}
	pushgrid.cursor = NULL; // QVR

	VR_ClimbCarried (pusher, move); // QVR: the holds on it moved with it
	Temp_FreeToMark (mark); //johnfitz

}

/*
================
SV_Physics_Pusher

================
*/
void SV_Physics_Pusher (edict_t *ent)
{
	float	thinktime;
	float	oldltime;
	float	movetime;

	oldltime = ent->v.ltime;

	thinktime = ent->v.nextthink;
	if (thinktime < ent->v.ltime + host_frametime)
	{
		movetime = thinktime - ent->v.ltime;
		if (movetime < 0)
			movetime = 0;
	}
	else
		movetime = host_frametime;

	if (movetime)
	{
		SV_PushMove (ent, movetime);	// advances ent->v.ltime if not blocked
	}

	if (thinktime > oldltime && thinktime <= ent->v.ltime)
	{
		ent->v.nextthink = 0;
		pr_global_struct->time = qcvm->time;
		pr_global_struct->self = EDICT_TO_PROG(ent);
		pr_global_struct->other = EDICT_TO_PROG(qcvm->edicts);
		PR_ExecuteProgram (ent->v.think);
		if (ent->free)
			return;
	}

}


/*
===============================================================================

CLIENT MOVEMENT

===============================================================================
*/

/*
=============
SV_CheckStuck

This is a big hack to try and fix the rare case of getting stuck in the world
clipping hull.
=============
*/
void SV_CheckStuck (edict_t *ent)
{
	int		i, j;
	int		z;
	vec3_t	org;

	if (!SV_TestEntityPosition(ent))
	{
		VectorCopy (ent->v.origin, ent->v.oldorigin);
		return;
	}

	VectorCopy (ent->v.origin, org);
	VectorCopy (ent->v.oldorigin, ent->v.origin);
	if (!SV_TestEntityPosition(ent))
	{
		Con_DPrintf ("Unstuck.\n");
		SV_LinkEdict (ent, true);
		return;
	}

	// QVR BEGIN: to the nearest free spot (vr_unstick)
	VectorCopy (org, ent->v.origin);
	if (VR_Unstick (ent))
		return;
	// QVR END

	for (z=0 ; z< 18 ; z++)
		for (i=-1 ; i <= 1 ; i++)
			for (j=-1 ; j <= 1 ; j++)
			{
				ent->v.origin[0] = org[0] + i;
				ent->v.origin[1] = org[1] + j;
				ent->v.origin[2] = org[2] + z;
				if (!SV_TestEntityPosition(ent))
				{
					Con_DPrintf ("Unstuck.\n");
					SV_LinkEdict (ent, true);
					return;
				}
			}

	VectorCopy (org, ent->v.origin);
	Con_DPrintf ("player is stuck.\n");
}


/*
=============
SV_CheckWater
=============
*/
qboolean SV_CheckWater (edict_t *ent)
{
	vec3_t	point;
	int		cont;
	float	oldwaterlevel = ent->v.waterlevel; // QVR

	point[0] = ent->v.origin[0];
	point[1] = ent->v.origin[1];
	point[2] = ent->v.origin[2] + ent->v.mins[2] + 1;

	ent->v.waterlevel = 0;
	ent->v.watertype = CONTENTS_EMPTY;
	cont = SV_PointContents (point);
	if (cont <= CONTENTS_WATER)
	{
		ent->v.watertype = cont;
		ent->v.waterlevel = 1;
		point[2] = VR_HullWaistZ (ent); // QVR: lying down, the lying box's middle (vr_prone); else the box's
		cont = SV_PointContents (point);
		if (cont <= CONTENTS_WATER)
		{
			ent->v.waterlevel = 2;
			point[2] = ent->v.origin[2] + ent->v.view_ofs[2];
			cont = SV_PointContents (point);
			if (cont <= CONTENTS_WATER)
				ent->v.waterlevel = 3;
		}
	}

	VR_OnWaterLevelChange (ent, oldwaterlevel); // QVR

	return ent->v.waterlevel > 1;
}

/*
============
SV_WallFriction

============
*/
void SV_WallFriction (edict_t *ent, trace_t *trace)
{
	vec3_t		forward, right, up;
	float		d, i;
	vec3_t		into, side;

	AngleVectors (ent->v.v_angle, forward, right, up);
	d = DotProduct (trace->plane.normal, forward);

	d += 0.5;
	if (d >= 0)
		return;

// cut the tangential velocity
	i = DotProduct (trace->plane.normal, ent->v.velocity);
	VectorScale (trace->plane.normal, i, into);
	VectorSubtract (ent->v.velocity, into, side);

	ent->v.velocity[0] = side[0] * (1 + d);
	ent->v.velocity[1] = side[1] * (1 + d);
}

/*
=====================
SV_TryUnstick

Player has come to a dead stop, possibly due to the problem with limited
float precision at some angle joins in the BSP hull.

Try fixing by pushing one pixel in each direction.

This is a hack, but in the interest of good gameplay...
======================
*/
int SV_TryUnstick (edict_t *ent, vec3_t oldvel)
{
	int		i;
	vec3_t	oldorg;
	vec3_t	dir;
	int		clip;
	trace_t	steptrace;

	VectorCopy (ent->v.origin, oldorg);
	VectorCopy (vec3_origin, dir);

	for (i=0 ; i<8 ; i++)
	{
// try pushing a little in an axial direction
		switch (i)
		{
			case 0:	dir[0] = 2; dir[1] = 0; break;
			case 1:	dir[0] = 0; dir[1] = 2; break;
			case 2:	dir[0] = -2; dir[1] = 0; break;
			case 3:	dir[0] = 0; dir[1] = -2; break;
			case 4:	dir[0] = 2; dir[1] = 2; break;
			case 5:	dir[0] = -2; dir[1] = 2; break;
			case 6:	dir[0] = 2; dir[1] = -2; break;
			case 7:	dir[0] = -2; dir[1] = -2; break;
		}

		SV_PushEntity (ent, dir);

// retry the original move
		ent->v.velocity[0] = oldvel[0];
		ent->v. velocity[1] = oldvel[1];
		ent->v. velocity[2] = 0;
		clip = SV_FlyMove (ent, 0.1, &steptrace);

		if ( fabs(oldorg[1] - ent->v.origin[1]) > 4
			|| fabs(oldorg[0] - ent->v.origin[0]) > 4 )
		{
		//	Con_DPrintf ("unstuck!\n");
			return clip;
		}

// go back to the original pos and try again
		VectorCopy (oldorg, ent->v.origin);
	}

	VectorCopy (vec3_origin, ent->v.velocity);
	return 7;		// still not moving
}

/*
=====================
SV_WalkMove

Only used by players
======================
*/
#define	STEPSIZE	18
void SV_WalkMove (edict_t *ent)
{
	vec3_t		upmove, downmove;
	vec3_t		oldorg, oldvel;
	vec3_t		nosteporg, nostepvel;
	int			clip;
	int			oldonground;
	trace_t		steptrace, downtrace;

//
// do a regular slide move unless it looks like you ran into a step
//
	oldonground = (int)ent->v.flags & FL_ONGROUND;
	ent->v.flags = (int)ent->v.flags & ~FL_ONGROUND;

	memset (&steptrace, 0, sizeof (steptrace)); // QVR: an all solid move sets none, and SV_WallFriction read it: thousands of u/s (flatshove)
	VectorCopy (ent->v.origin, oldorg);
	VectorCopy (ent->v.velocity, oldvel);

	VR_WalkMoveDebug (ent, "walk", NULL); // QVR: vr_debug_walkmove
	clip = SV_FlyMove (ent, host_frametime, &steptrace);
	VR_WalkMoveDebug (ent, clip & 2 ? "slid, blocked by a step" : "slid", NULL); // QVR

	if ( !(clip & 2) )
		return;		// move didn't block on a step

	if (!oldonground && ent->v.waterlevel == 0 && !VR_SlideStepUp (ent) && !VR_CarvedWedged (ent, oldorg, oldvel, &steptrace)) // QVR: a slide on the ground steps up too; held between a hole's faces
		return;		// don't stair up while jumping

	if (ent->v.movetype != MOVETYPE_WALK)
		return;		// gibbed by a trigger

	if (sv_nostep.value)
		return;

	if ( (int)ent->v.flags & FL_WATERJUMP ) // QVR: was sv_player's: the last client whose input was read, not the one moving
		return;

	VectorCopy (ent->v.origin, nosteporg);
	VectorCopy (ent->v.velocity, nostepvel);

//
// try moving up and forward to go up a step
//
	VectorCopy (oldorg, ent->v.origin);	// back to start pos

	VectorCopy (vec3_origin, upmove);
	VectorCopy (vec3_origin, downmove);
	upmove[2] = VR_StepSize (STEPSIZE); // QVR
	downmove[2] = -VR_StepSize (STEPSIZE) + oldvel[2]*host_frametime; // QVR

// move up
	SV_PushEntity (ent, upmove);	// FIXME: don't link?

// move forward
	ent->v.velocity[0] = oldvel[0];
	ent->v. velocity[1] = oldvel[1];
	ent->v. velocity[2] = 0;
	clip = SV_FlyMove (ent, host_frametime, &steptrace);

// check for stuckness, possibly due to the limited precision of floats
// in the clipping hulls
	if (clip)
	{
		if ( fabs(oldorg[1] - ent->v.origin[1]) < 0.03125
		&& fabs(oldorg[0] - ent->v.origin[0]) < 0.03125
		&& !VR_RagBodyMet (ent) ) // QVR: not round a staggering enemy's body
		{	// stepping up didn't make any progress
			SV_ZONE ("SV client try unstick", clip = SV_TryUnstick (ent, oldvel)); // QVR: (zone)
		}
	}

// extra friction based on view angle
	if ( clip & 2 )
		SV_WallFriction (ent, &steptrace);

// move down
	VR_WalkMoveDebug (ent, "stepped up and on", NULL); // QVR: vr_debug_walkmove
	downtrace = SV_PushEntity (ent, downmove);	// FIXME: don't link?
	VR_WalkMoveDebug (ent, downtrace.plane.normal[2] > 0.7 ? "stepped down: kept" : "stepped down: not ground, the slide kept", &downtrace); // QVR

	if (downtrace.plane.normal[2] > 0.7 || VR_CarvedGround (ent, &downtrace) == VR_GRIP_STAND) // QVR: a hole's slope
	{
		if (ent->v.solid == SOLID_BSP)
		{
			ent->v.flags =	(int)ent->v.flags | FL_ONGROUND;
			if (downtrace.ent && !downtrace.ent->free) // QVR: SV_PushEntity's touches can free it (after vkQuake 96dae868)
				ent->v.groundentity = EDICT_TO_PROG(downtrace.ent);
		}
		VR_GroundPlaneMet (ent, downtrace.plane.normal); // QVR: vr_slope_walk
	}
	// QVR BEGIN: on a hole's steep face, the ground he can stand on just ahead: on the ground, for the next step
	else if (VR_CarvedStepKept (ent, oldorg, &downtrace))
	{
		ent->v.flags = (int)ent->v.flags | FL_ONGROUND;
		if (downtrace.ent && !downtrace.ent->free)
			ent->v.groundentity = EDICT_TO_PROG(downtrace.ent);
		VR_GroundPlaneMet (ent, downtrace.plane.normal);
	}
	// QVR END
	else
	{
// if the push down didn't end up on good ground, use the move without
// the step up.  This happens near wall / slope combinations, and can
// cause the player to hop up higher on a slope too steep to climb
		VectorCopy (nosteporg, ent->v.origin);
		VectorCopy (nostepvel, ent->v.velocity);
		VR_FindRadius_MayMove (ent); // QVR (questopt5-19): findradiusmoving's movers
	}
}


/*
================
SV_Physics_Client

Player character actions
================
*/
void SV_Physics_Client (edict_t	*ent, int num)
{
	qboolean wasunderwater, forceunderwater;
	int special; // QVR

	if ( ! svs.clients[num-1].active )
		return;		// unconnected slot

//
// call standard client pre-think
//
	pr_global_struct->time = qcvm->time;
	pr_global_struct->self = EDICT_TO_PROG(ent);
	SV_ZONE ("SV client climb prethink", VR_ClimbPreThink (ent)); // QVR: ledge holds
	SV_ZONE ("SV client foegrab prethink", VR_FoeGrabPreThink (ent)); // QVR: holds on enemies (vr_foegrab)
	SV_ZONE ("SV client PlayerPreThink", PR_ExecuteProgram (pr_global_struct->PlayerPreThink));

//
// do a move
//
	SV_CheckVelocity (ent);
	SV_ZONE ("SV client premove", VR_ClientPreMove (ent)); // QVR: hand and weapon touches

//
// decide which move function to call
//
	// QVR BEGIN: a teleport, hanging from a ledge, mantling
	SV_ZONE ("SV client special move", special = VR_ClientSpecialMove (ent));
	switch (special)
	{
	case -1:
		return;
	case 1:
		goto postthink;
	}
	// QVR END

	switch ((int)ent->v.movetype)
	{
	case MOVETYPE_NONE:
		if (!SV_RunThink (ent))
			return;
		break;

	case MOVETYPE_WALK:
		if (!SV_RunThink (ent))
			return;
		// QVR BEGIN: a remote client's moves one by one, each for its own frame (vr/vr_predict.cpp, B8)
		if (VR_PredictWalks (ent)) // QVR: a remote client's moves one by one, each for its own frame (vr/vr_predict.cpp, B8)
		{
			SV_ZONE ("SV client predicted walk", VR_PredictPhysics (ent));
			break;
		}
		// QVR END
		if (!SV_CheckWater (ent) && ! ((int)ent->v.flags & FL_WATERJUMP) )
		{
			vec3_t nogravity; // QVR
			VectorCopy (ent->v.velocity, nogravity); // QVR
			SV_AddGravity (ent);
			// QVR BEGIN: on a walkable slope, only its part into it (vr_slope_walk)
			VR_GroundGravity (ent, nogravity); // QVR: on a walkable slope, only its part into it (vr_slope_walk)
		}
		SV_ZONE ("SV client check stuck", SV_CheckStuck (ent)); // QVR: (zones)
		SV_ZONE ("SV client walk move", SV_WalkMove (ent));
			// QVR END
		break;

	case MOVETYPE_TOSS:
	case MOVETYPE_BOUNCE:
	case MOVETYPE_GIB:
		SV_Physics_Toss (ent);
		break;

	case MOVETYPE_FLY:
		if (!SV_RunThink (ent))
			return;
		SV_FlyMove (ent, host_frametime, NULL);
		break;

	case MOVETYPE_NOCLIP:
		if (!SV_RunThink (ent))
			return;
		VectorMA (ent->v.origin, host_frametime, ent->v.velocity, ent->v.origin);
		break;

	default:
		Sys_Error ("SV_Physics_client: bad movetype %i", (int)ent->v.movetype);
	}
	if (!VR_PredictWalks (ent)) // QVR: (one by one: in each move)
		SV_ZONE ("SV client roomscale move", VR_ClientRoomscaleMove (ent)); // QVR

postthink: // QVR
//
// call standard player post-think
//
	SV_ZONE ("SV client link", SV_LinkEdict (ent, true)); // QVR: (zone)

	wasunderwater = ent->v.waterlevel >= 3;

	pr_global_struct->time = qcvm->time;
	pr_global_struct->self = EDICT_TO_PROG(ent);
	SV_ZONE ("SV client before postthink", VR_BeforePlayerPostThink (ent)); // QVR: his hands where he is now
	SV_ZONE ("SV client PlayerPostThink", PR_ExecuteProgram (pr_global_struct->PlayerPostThink));

	forceunderwater = !wasunderwater && ent->v.waterlevel >= 3;
	if (forceunderwater != ent->forcewater)
	{
		ent->forcewater = forceunderwater;
		ent->sendforcewater = true;
	}
	VR_PmoveTrace (ent); // QVR: vr_pmove_trace (MP_PLAN B11b)
}

//============================================================================

/*
=============
SV_Physics_None

Non moving objects can only think
=============
*/
void SV_Physics_None (edict_t *ent)
{
// regular thinking
	SV_RunThink (ent);
}

/*
=============
SV_Physics_Noclip

A moving object that doesn't obey physics
=============
*/
void SV_Physics_Noclip (edict_t *ent)
{
// regular thinking
	if (!SV_RunThink (ent))
		return;

	VectorMA (ent->v.angles, host_frametime, ent->v.avelocity, ent->v.angles);
	VectorMA (ent->v.origin, host_frametime, ent->v.velocity, ent->v.origin);

	SV_LinkEdict (ent, false);
}

/*
==============================================================================

TOSS / BOUNCE

==============================================================================
*/

/*
=============
SV_CheckWaterTransition

=============
*/
void SV_CheckWaterTransition (edict_t *ent)
{
	int		cont;

	cont = VR_EntityContents (ent); // QVR: was SV_PointContents (ent->v.origin): the BSP not walked again while it stays put

	if (!ent->v.watertype)
	{	// just spawned here
		ent->v.watertype = cont;
		ent->v.waterlevel = 1;
		return;
	}

	if (cont <= CONTENTS_WATER)
	{
		if (ent->v.watertype == CONTENTS_EMPTY && VR_AllowWaterSplash (ent)) // QVR
		{	// just crossed into water
			SV_StartSound (ent, 0, "misc/h2ohit1.wav", 255, 1);
		}
		ent->v.watertype = cont;
		ent->v.waterlevel = 1;
	}
	else
	{
		if (ent->v.watertype != CONTENTS_EMPTY && VR_AllowWaterSplash (ent)) // QVR
		{	// just crossed into water
			SV_StartSound (ent, 0, "misc/h2ohit1.wav", 255, 1);
		}
		ent->v.watertype = CONTENTS_EMPTY;
		ent->v.waterlevel = cont;
	}
}

/*
=============
SV_Physics_Toss

Toss, bounce, and fly movement.  When onground, do nothing.
=============
*/
void SV_Physics_Toss (edict_t *ent)
{
	trace_t	trace;
	vec3_t	move;
	float	backoff;

	// regular thinking
	if (!SV_RunThink (ent))
		return;

	if (VR_RigidToss (ent)) // QVR: thrown weapons fly, bounce and settle as rigid bodies
		return;

// if onground, return without moving
	if ( ((int)ent->v.flags & FL_ONGROUND) && VR_TossKeepsGround (ent) ) // QVR: unless its support went away
		return;

	SV_CheckVelocity (ent);

// add gravity
	if (ent->v.movetype != MOVETYPE_FLY
	&& ent->v.movetype != MOVETYPE_FLYMISSILE)
		SV_AddGravity (ent);

// move angles
	VectorMA (ent->v.angles, host_frametime, ent->v.avelocity, ent->v.angles);

// move origin
	VR_PortalToss (ent); // QVR: carried through a teleporter its path crosses (vr/vr_portals.cpp)
	VectorScale (ent->v.velocity, host_frametime, move);
	trace = SV_PushEntity (ent, move);
	if (trace.fraction == 1 && !ent->free && ent->v.movetype == MOVETYPE_FLYMISSILE)
		VR_MissileFlight (ent); // QVR: prepare a possible crater while the rocket is flying
	if (trace.fraction == 1)
		return;
	if (ent->free)
		return;

	if (ent->v.movetype == MOVETYPE_BOUNCE)
		backoff = 1.5;
	else
		backoff = 1;

	ClipVelocity (ent->v.velocity, trace.plane.normal, ent->v.velocity, backoff);

// stop if on ground
	if (trace.plane.normal[2] > 0.7)
	{
		if (ent->v.velocity[2] < 60 || ent->v.movetype != MOVETYPE_BOUNCE)
		{
			ent->v.flags = (int)ent->v.flags | FL_ONGROUND;
			if (trace.ent && !trace.ent->free) // QVR: SV_PushEntity's touches can free it (after vkQuake 96dae868)
				ent->v.groundentity = EDICT_TO_PROG(trace.ent);
			VectorCopy (vec3_origin, ent->v.velocity);
			VectorCopy (vec3_origin, ent->v.avelocity);
		}
	}

// check for in water
	SV_CheckWaterTransition (ent);
}

/*
===============================================================================

STEPPING MOVEMENT

===============================================================================
*/

/*
=============
SV_Physics_Step

Monsters freefall when they don't have a ground entity, otherwise
all movement is done with discrete steps.

This is also used for objects that have become still on the ground, but
will fall if the floor is pulled out from under them.
=============
*/
void SV_Physics_Step (edict_t *ent)
{
	qboolean	hitsound;

// freefall if not onground
	if ( ! ((int)ent->v.flags & (FL_ONGROUND | FL_FLY | FL_SWIM) ) )
	{
		if (ent->v.velocity[2] < sv_gravity.value*-0.1)
			hitsound = true;
		else
			hitsound = false;

		float fall; // QVR: the speed it comes down at, for its fall damage

		SV_AddGravity (ent);
		SV_CheckVelocity (ent);
		fall = -ent->v.velocity[2]; // QVR: (above)
		SV_FlyMove (ent, host_frametime, NULL);
		if (ent->free)
			return; // QVR: removed by an impact (after vkQuake 43d02d34)
		SV_LinkEdict (ent, true);
		if (ent->free)
			return; // QVR: removed by a trigger's touch

		if ( (int)ent->v.flags & FL_ONGROUND )	// just hit ground
		{
			if (hitsound)
				SV_StartSound (ent, 0, "demon/dland2.wav", 255, 1);
			if (fall > 0)
				VR_MonsterFell (ent, fall); // QVR: a live monster's fall damage (QC VR_Monster_Fall)
		}
		else
			VR_MonsterOffHead (ent); // QVR: held up by somebody's head: it slides off (vr/vr_unstick.cpp)
	}

// regular thinking
	SV_RunThink (ent);

	// QVR BEGIN: walked (or leapt) through a paired teleporter (vr/vr_portals.cpp)
	if (!ent->free)
		VR_PortalMonsterCross (ent); // QVR: walked (or leapt) through a paired teleporter (vr/vr_portals.cpp)
	if (!ent->free)
		VR_UnstickMonster (ent); // QVR: inside the map and not moving for a while: to the nearest free spot (vr_unstick_monsters)
	// QVR END

	if (!ent->free) // QVR: one its think removed is at the map's origin now: a splash there
		SV_CheckWaterTransition (ent);
}


//============================================================================

/*
================
SV_Physics

================
*/
// QVR BEGIN: `call` in a profiling zone of its own (Release-Tracy; nothing in other builds), with vr_tracy_physics_detail 1
// only: two or three zones per edict a tick inflate "Server physics" by about 0.1 ms. The player's is always zoned.
#ifdef QVR_TRACY
#define SV_PHYS_ZONE(name, call) do { if (vr_tracy_physics_zones) { VR_TRACY_SCOPE (name); call; } else { call; } } while (0)
#else
#define SV_PHYS_ZONE(name, call) do { call; } while (0)
#endif
// QVR END

void SV_Physics (void)
{
	VR_TRACY_SCOPE("Server physics"); // QVR: profiling builds' zone
	int	i;
	int	entity_cap; // For sv_freezenonclients 
	edict_t	*ent;
	double	vrworld; // QVR: VR_PhysicsEntityBegin's
	qboolean awakeonly; // QVR: past the clients, the awake edicts only (questopt5-4)
	const int svprof = vr_svprof_on; // QVR: the tick profiler's part (vr_svtickprof)

	if (svprof)
		VR_SvProfPush (SVP_PHYSICS); // QVR
// let the progs know that a new frame has started
	pr_global_struct->self = EDICT_TO_PROG(qcvm->edicts);
	pr_global_struct->other = EDICT_TO_PROG(qcvm->edicts);
	pr_global_struct->time = qcvm->time;
	// QVR BEGIN: no grid until a second pusher moves (a Host_Error mid-tick left none behind either)
	PushGrid_EndTick (); // QVR: no grid until a second pusher moves (a Host_Error mid-tick left none behind either)
	// QVR: "Server physics" split into its three parts (profiling builds), so that its own time is only the few
	// statements between them (Tracy qvr_gpu1: 0.27 ms a frame of self time was unattributed)
	SV_ZONE ("SV StartFrame", PR_ExecuteProgram (pr_global_struct->StartFrame));
	// QVR END


//
// treat each object in turn
//
	ent = qcvm->edicts;

	if (sv_freezenonclients.value)
	  entity_cap = svs.maxclients + 1; // Only run physics on clients and the world
	else
	  entity_cap = qcvm->num_edicts;

	// QVR BEGIN: the edicts' loop in a zone of its own: its own time is the loop's (reading every edict,...
	{ // QVR: the edicts' loop in a zone of its own: its own time is the loop's (reading every edict, the sendinterval) and,
	  // with vr_tracy_physics_detail 1, the per-edict zones' own cost
	VR_TRACY_SCOPE ("SV edicts");
	VR_TracyText (va ("%d edicts", entity_cap));
	// QVR (questopt5-4): past the clients, only the awake edicts (vr_edictindex.cpp physActive): an edict whose visit
	// would do nothing (free, or MOVETYPE_NONE with no think set) sleeps until a store to .movetype, .nextthink or
	// .nextthink2 or the engine's change wakes it; in edict order, up to entity_cap, as the walk. A force_retouch visits
	// every edict. ad_sepulcher: ~4,000 of 4,568 asleep. sv_perf_off 32: the walk.
	awakeonly = !((int)sv_perf_off.value & 32);
	if (awakeonly)
		VR_EdictIndex_PhysicsWake (); // QVR (questopt5-5): the thinkers asleep until a think falls due this frame
	VR_EdictIndex_PhysicsCheck ();
	//for (i=0 ; i<sv.num_edicts ; i++, ent = NEXT_EDICT(ent))
	for (i=0 ; i<entity_cap ; i++)
	{
		if (awakeonly && i > svs.maxclients && !pr_global_struct->force_retouch)
		{
			int next = VR_EdictIndex_NextPhysics (i, entity_cap);
			if (next < 0)
				awakeonly = false; // (no index: the walk)
			else if (next >= entity_cap)
				break;
			else
				i = next;
		}
		ent = EDICT_NUM (i);
		if (ent->free)
		{
			if (awakeonly && i > svs.maxclients)
				VR_EdictIndex_PhysicsVisited (i); // QVR
			continue;
		}

		if (pr_global_struct->force_retouch)
		{
			SV_PHYS_ZONE ("SV edict retouch", SV_LinkEdict (ent, true));	// force retouch even for stationary
			if (ent->free)
				continue; // QVR: a trigger's touch removed it (after vkQuake f99e66cc)
		}

		if (i > svs.maxclients && VR_MonsterFrozen (ent))
			continue; // QVR: Debug > Cheats and Recording's Freeze Monsters (vr_freeze_monsters)

		// QVR: each edict's part in a zone of its own (profiling builds only: SV_PHYS_ZONE), by its movetype
		SV_PHYS_ZONE ("SV edict VR begin", SVPROF (SVP_PHYS_VR, vrworld = VR_PhysicsEntityBegin (ent, i))); // QVR: slow motion's Sandevistan: the player and its missiles in its own time
		if (i > 0 && i <= svs.maxclients)
			SV_ZONE ("SV edict client", SVPROF (SVP_CLIENT, SV_Physics_Client (ent, i))); // (always: one per player)
		else if (ent->v.movetype == MOVETYPE_PUSH)
			SV_PHYS_ZONE ("SV edict push", SVPROF (SVP_PHYS_PUSH, SV_Physics_Pusher (ent)));
		else if (ent->v.movetype == MOVETYPE_NONE)
			SV_PHYS_ZONE ("SV edict none", SVPROF (SVP_PHYS_OTHER, SV_Physics_None (ent)));
		else if (ent->v.movetype == MOVETYPE_NOCLIP)
			SV_PHYS_ZONE ("SV edict noclip", SVPROF (SVP_PHYS_OTHER, SV_Physics_Noclip (ent)));
		else if (ent->v.movetype == MOVETYPE_STEP)
			SV_PHYS_ZONE ("SV edict step", SVPROF (SVP_PHYS_STEP, SV_Physics_Step (ent)));
		else if (ent->v.movetype == MOVETYPE_TOSS
		|| ent->v.movetype == MOVETYPE_GIB
		|| ent->v.movetype == MOVETYPE_BOUNCE
		|| ent->v.movetype == MOVETYPE_FLY
		|| ent->v.movetype == MOVETYPE_FLYMISSILE)
			SV_PHYS_ZONE ("SV edict toss", SVPROF (SVP_PHYS_TOSS, SV_Physics_Toss (ent)));
		else
			Sys_Error ("SV_Physics: bad movetype %i", (int)ent->v.movetype);
		if (vrworld > 0.0)
			SV_PHYS_ZONE ("SV edict VR end", SVPROF (SVP_PHYS_VR, VR_PhysicsEntityEnd (ent, i, vrworld))); // QVR
		// QVR END

	//johnfitz -- PROTOCOL_FITZQUAKE
	//capture interval to nextthink here and send it to client for better
	//lerp timing, but only if interval is not 0.1 (which client assumes)
		ent->sendinterval = false;
		if (!ent->free && ent->v.nextthink > qcvm->time && (ent->v.movetype == MOVETYPE_STEP || ent->v.movetype == MOVETYPE_WALK || ent->v.frame != ent->oldframe))
		{
			int j = Q_rint((ent->v.nextthink-ent->oldthinktime)*255);
			if (j >= 0 && j < 256 && j != 25 && j != 26) //25 and 26 are close enough to 0.1 to not send
				ent->sendinterval = true;
		}
	//johnfitz
		if (awakeonly && i > svs.maxclients)
			VR_EdictIndex_PhysicsVisited (i); // QVR: asleep again if its visit left nothing to do
	}
	// QVR BEGIN: the edicts' loop's zone closed; the frame's VR work (monster health, footsteps, rigid bodies)
	} // ("SV edicts")

	SVPROF (SVP_MONHEALTH, VR_MonsterHealth_Frame ()); // QVR: Combat > Monster Health's cut on the monsters seen for the first time
	if (!sv_freezenonclients.value)
		SVPROF (SVP_FOOTSTEPS, VR_Footsteps_Frame ()); // QVR: the enemies' footsteps

	if (!sv_freezenonclients.value)
		SV_ZONE ("SV physics frame end", SVPROF (SVP_PHYSFRAMEEND, VR_PhysicsFrameEnd ())); // QVR: the rigid bodies' world steps (Box3D)
	// QVR END

	if (pr_global_struct->force_retouch)
		pr_global_struct->force_retouch--;

	PushGrid_EndTick (); // QVR

	if (!sv_freezenonclients.value)
	  qcvm->time += host_frametime;
	if (svprof)
		VR_SvProfPop (); // QVR
}
