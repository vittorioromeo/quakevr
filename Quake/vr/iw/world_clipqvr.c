// QVR: the bodies' and corpses' clip boxes and the hit boxes (SV_ClipMoveToEntityQVR...).
// Moved as it was out of world.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==================
SV_ClipMoveToEntityQVR

QVR: SV_ClipMoveToEntity, but a BSP model met by the move's narrower box (vr_hull_width; vr/vr_hull.cpp) is
traced against the brushes rebuilt from its hull 0.
==================
*/
static trace_t SV_ClipMoveToEntityQVR (edict_t *ent, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, const moveclip_t *clip)
{
	trace_t		trace;

	if (clip->portalplane && VR_HullClipPortal (ent, start, clip->bspmins, clip->bspmaxs,
		end, clip->portalplane, clip->portalturned, NULL, NULL, &trace))
		return trace;
	// The carved world (vr/vr_geomod.cpp): a world move reaching a promoted box meets the world's brushes less the
	// promoted ones (with the move's narrower box, if it has one)
	if (ent == qcvm->edicts && !clip->portalplane)
	{
		int carvedhit; // (carvedtrace: its own part in the tick profiler, "carved world clip")
		const int carvedprof = vr_svprof_on;
		memset (&trace, 0, sizeof(trace_t));
		if (carvedprof)
			VR_SvProfPush (VR_SvProfNamed ("carved world clip"));
		carvedhit = VR_GeomodClipWorld (start, clip->bspbox ? clip->bspmins : mins, clip->bspbox ? clip->bspmaxs : maxs, end, &trace, clip->rocket);
		if (carvedprof)
			VR_SvProfPop ();
		if (carvedhit)
		{
			if (trace.fraction < 1 || trace.startsolid)
				trace.ent = ent;
			return trace;
		}
	}
	// A static brush entity carved as the world (vr/vr_geomod.hpp, "Static brush entities"): its brushes less the boxes
	if (ent != qcvm->edicts && !clip->portalplane && ent->v.solid == SOLID_BSP)
	{
		memset (&trace, 0, sizeof(trace_t));
		if (VR_GeomodClipEntity (ent, start, clip->bspbox ? clip->bspmins : mins, clip->bspbox ? clip->bspmaxs : maxs, end, &trace))
			return trace;
	}
	if (clip->bspbox && ent->v.solid == SOLID_BSP)
	{
		memset (&trace, 0, sizeof(trace_t));
		if (VR_HullClipBSP (ent, start, clip->bspmins, clip->bspmaxs, end, &trace, clip->rocket))
		{
			if (trace.fraction < 1 || trace.startsolid)
				trace.ent = ent;
			return trace;
		}
	}
	// A crater's group (geomoddraw): its pieces' boxes met, not its merged hull
	if (ent != qcvm->edicts && ent->v.solid == SOLID_BSP)
	{
		memset (&trace, 0, sizeof(trace_t));
		if (VR_HullClipGroup (ent, start, mins, maxs, end, &trace))
			return trace;
	}
	return SV_ClipMoveToEntity (ent, start, mins, maxs, end);
}

/*
==================
SV_ClipMoveToBoxEntityQVR

QVR: SV_ClipMoveToEntity for an entity's box (not SOLID_BSP), with the players' narrower boxes (vr_hull_ent_width;
vr/vr_hull.cpp): the moving player's own box when it narrows against this entity, and the entity's when it is a
player that a body moves into (or its hit box, vr_hull_hit_width, when a shot or missile does).
==================
*/
static trace_t SV_ClipMoveToBoxEntityQVR (edict_t *touch, vec3_t mins, vec3_t maxs, const moveclip_t *clip)
{
	trace_t		trace;
	vec3_t		tmins, tmaxs, hullmins, hullmaxs;
	const float	*m = mins, *M = maxs;
	hull_t		*hull;
	vec3_t		start_l, end_l;
	qboolean	narrowtouch;
	qboolean	pair; // a player's and a monster's bodies (vr_body_monster_inset; VR_BodyContactHull)

	pair = clip->bodymove && VR_BodyContactHull (clip->passedict, touch, mins, maxs, hullmins, hullmaxs);
	if (!pair)
	{
		if (clip->entbox)
		{
			m = clip->entmins;
			M = clip->entmaxs;
		}
		narrowtouch = clip->bodymove ? VR_HullTouchBox (touch, clip->passedict, tmins, tmaxs)
			: VR_HullHitBox (touch, tmins, tmaxs, clip->hitmodel >= 0 || clip->hitgibs || clip->type == MOVE_MISSILE); // a shot or missile: the player's hit box (vr_hull_hit_width, vr_hull_hit_head)
		if (m == mins && !narrowtouch)
			return SV_ClipMoveToEntity (touch, clip->start, mins, maxs, clip->end);

		// SV_HullForEntity's box, with the narrower boxes
		VectorSubtract (narrowtouch ? tmins : touch->v.mins, M, hullmins);
		VectorSubtract (narrowtouch ? tmaxs : touch->v.maxs, m, hullmaxs);
	}
	hull = SV_HullForBox (hullmins, hullmaxs);

	memset (&trace, 0, sizeof(trace_t));
	trace.fraction = 1;
	trace.allsolid = true;
	VectorCopy (clip->end, trace.endpos);
	VectorSubtract (clip->start, touch->v.origin, start_l);
	VectorSubtract (clip->end, touch->v.origin, end_l);
	++vr_profcounts.hullchecks;
	SV_RecursiveHullCheck (hull, hull->firstclipnode, 0, 1, start_l, end_l, &trace);
	// a player and a monster already in each other: a move that goes no deeper passes (they never stick)
	if (pair && trace.startsolid && VR_BodyContactLetsOut (clip->passedict, touch, hullmins, hullmaxs, start_l, end_l))
	{
		memset (&trace, 0, sizeof(trace_t));
		trace.fraction = 1;
		VectorCopy (clip->end, trace.endpos);
		return trace;
	}
	if (trace.fraction != 1)
		VectorAdd (trace.endpos, touch->v.origin, trace.endpos);
	if (trace.fraction < 1 || trace.startsolid)
		trace.ent = touch;
	return trace;
}

/*
==================
SV_ClipMoveToPortalEntityQVR

QVR: half of a move at a teleporter's gate (SV_MovePortalHalf) against an entity's box (not SOLID_BSP). A body's half
meets it exactly where the whole body does in the room (SV_ClipMoveToBoxEntityQVR's boxes: a player's narrower one, a
player's and a monster's bodies closer still): with its raw box, two bodies side by side were "in each other" as soon
as one of them reached into a gate, and neither could move (docs/vr-port/archive/ROUND28.md, player11).
==================
*/
static qboolean SV_ClipMoveToPortalEntityQVR (edict_t *touch, const moveclip_t *clip, trace_t *trace)
{
	vec3_t		tmins, tmaxs, emins, emaxs, hullmins, hullmaxs, start_l, end_l;
	edict_t		*mover = clip->passedict;
	qboolean	narrow, enarrow, pair;
	float		mid, half;
	int			i;

	narrow = clip->bodymove && VR_HullTouchBox (touch, mover, tmins, tmaxs);
	if (!clip->bodymove || !clip->portalbody || !mover)
		return VR_HullClipPortal (touch, clip->start, clip->bspmins, clip->bspmaxs, clip->end, clip->portalplane,
			clip->portalturned, narrow ? tmins : NULL, narrow ? tmaxs : NULL, trace);
	pair = VR_BodyContactHull (mover, touch, mover->v.mins, mover->v.maxs, hullmins, hullmaxs);
	if (!pair)
	{
		enarrow = VR_HullEntBox (mover, mover->v.mins, mover->v.maxs, emins, emaxs);
		VectorSubtract (narrow ? tmins : touch->v.mins, enarrow ? emaxs : mover->v.maxs, hullmins);
		VectorSubtract (narrow ? tmaxs : touch->v.maxs, enarrow ? emins : mover->v.mins, hullmaxs);
	}
	// The box that the half (the body's box against the map, which the gate's plane cuts) meets in that hull
	for (i = 0; i < 3; i++)
	{
		mid = (clip->bspmins[i] + clip->bspmaxs[i]) * 0.5f;
		half = clip->portalturned ? clip->portalturned[9 + i] : (clip->bspmaxs[i] - clip->bspmins[i]) * 0.5f;
		tmins[i] = hullmins[i] + mid + half;
		tmaxs[i] = hullmaxs[i] + mid - half;
		if (tmins[i] > tmaxs[i])
			tmins[i] = tmaxs[i] = (tmins[i] + tmaxs[i]) * 0.5f;
	}
	if (!VR_HullClipPortal (touch, clip->start, clip->bspmins, clip->bspmaxs, clip->end, clip->portalplane,
			clip->portalturned, tmins, tmaxs, trace))
		return false;
	VectorSubtract (clip->start, touch->v.origin, start_l);
	VectorSubtract (clip->end, touch->v.origin, end_l);
	if (pair && trace->startsolid && VR_BodyContactLetsOut (mover, touch, hullmins, hullmaxs, start_l, end_l))
	{
		memset (trace, 0, sizeof(trace_t));
		trace->fraction = 1;
		VectorCopy (clip->end, trace->endpos);
	}
	return true;
}

/*
==================
SV_ClipMoveToCorpseQVR

QVR: a body's move against a corpse in its way (VR_CorpseBox): its box `cmins`, `cmaxs` (from its origin), met by the
move's box (`narrow`: the player's narrower one, as SV_ClipMoveToBoxEntityQVR).
==================
*/
static trace_t SV_ClipMoveToCorpseQVR (edict_t *touch, const vec3_t cmins, const vec3_t cmaxs, qboolean narrow, const moveclip_t *clip)
{
	trace_t		trace;
	vec3_t		hullmins, hullmaxs, start_l, end_l;
	const float	*m = narrow ? clip->entmins : clip->mins, *M = narrow ? clip->entmaxs : clip->maxs;
	hull_t		*hull;

	VectorSubtract (cmins, M, hullmins);
	VectorSubtract (cmaxs, m, hullmaxs);
	hull = SV_HullForBox (hullmins, hullmaxs);

	memset (&trace, 0, sizeof(trace_t));
	trace.fraction = 1;
	trace.allsolid = true;
	VectorCopy (clip->end, trace.endpos);
	VectorSubtract (clip->start, touch->v.origin, start_l);
	VectorSubtract (clip->end, touch->v.origin, end_l);
	++vr_profcounts.hullchecks;
	SV_RecursiveHullCheck (hull, hull->firstclipnode, 0, 1, start_l, end_l, &trace);
	if (trace.fraction != 1)
		VectorAdd (trace.endpos, touch->v.origin, trace.endpos);
	if (trace.fraction < 1 || trace.startsolid)
		trace.ent = touch;
	return trace;
}
