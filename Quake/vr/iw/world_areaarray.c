// QVR: the area nodes' edict arrays (SV_AreaArrayAdd/Remove).
// Moved as it was out of world.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: each node's linked edicts (both lists) in an array as well, in no order (the last one moved into a removed one's
// place: edict_t's areanode, areaslot): SV_AreaEdictsUnordered reads their boxes without chasing the links one by one
// (each link a load waiting on the last). The same edicts as the lists, so the same ones found; in another order.
// Each slot also keeps the edict's abs box as it was linked (boxes): SV_AreaRadiusCandidates reads those, not the edicts.
typedef struct
{
	edict_t	**ents;
	float	(*boxes)[6];	// [space] absmin, absmax when linked
	int		count, space;
} areaarray_t;
static	areaarray_t	sv_areaarrays[AREA_NODES];

static void SV_AreaArrayAdd (edict_t *ent, int node)
{
	areaarray_t *a = &sv_areaarrays[node];
	if (a->count == a->space)
	{
		a->space = a->space ? a->space * 2 : 64;
		a->ents = (edict_t **) VR_HeapRealloc (a->ents, a->space * sizeof (edict_t *));
		a->boxes = (float (*)[6]) VR_HeapRealloc (a->boxes, a->space * sizeof (a->boxes[0]));
		if (!a->ents || !a->boxes)
			Sys_Error ("SV_AreaArrayAdd: out of memory");
	}
	ent->areanode = node;
	ent->areaslot = a->count;
	VectorCopy (ent->v.absmin, a->boxes[a->count]);
	VectorCopy (ent->v.absmax, a->boxes[a->count] + 3);
	a->ents[a->count++] = ent;
}

static void SV_AreaArrayRemove (edict_t *ent)
{
	areaarray_t *a;
	edict_t *last;
	if (ent->areanode < 0 || ent->areanode >= AREA_NODES)
		return;
	a = &sv_areaarrays[ent->areanode];
	if (ent->areaslot < 0 || ent->areaslot >= a->count || a->ents[ent->areaslot] != ent)
		return; // (not in it: linked before the world was cleared)
	last = a->ents[--a->count];
	a->ents[ent->areaslot] = last;
	memcpy (a->boxes[ent->areaslot], a->boxes[a->count], sizeof (a->boxes[0]));
	last->areaslot = ent->areaslot;
}
