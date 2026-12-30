// QVR: the area nodes' edict arrays (SV_AreaArrayAdd/Remove).
// Included by world.c, not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: each node's linked edicts (both lists) in an array as well, in no order (the last one moved into a removed one's
// place: edict_t's areanode, areaslot): SV_AreaEdictsUnordered reads their boxes without chasing the links one by one
// (each link a load waiting on the last). The same edicts as the lists, so the same ones found; in another order.
// Each slot also keeps the edict's abs box as it was linked (boxes): SV_AreaEdictsUnordered reads those, not the edicts.
typedef struct
{
	edict_t		*ent;
	uint64_t	order;	// 0 for trigger links, otherwise insertion order with the low bit set for players
} areaentry_t;

typedef struct
{
	areaentry_t	*ents;
	float	(*boxes)[6];	// [space] absmin, absmax when linked
	int		count, space;
} areaarray_t;

// Most nodes hold only a few edicts. Keep the first slots separate from the compact node descriptors
// so queries of empty subtrees do not touch the box storage. Larger nodes keep their heap arrays across maps.
enum { AREA_LOCAL = 8 };
static struct
{
	areaarray_t nodes[AREA_NODES];
	uint64_t linkSerial;
	struct
	{
		areaentry_t ents[AREA_LOCAL];
		float boxes[AREA_LOCAL][6];
	} local[AREA_NODES];
} sv_areaarrays;

static void SV_AreaArrayAdd (edict_t *ent, int node)
{
	areaarray_t *a = &sv_areaarrays.nodes[node];
	if (!a->space)
	{
		a->space = AREA_LOCAL;
		a->ents = sv_areaarrays.local[node].ents;
		a->boxes = sv_areaarrays.local[node].boxes;
	}
	else if (a->count == a->space)
	{
		const qboolean local = a->space == AREA_LOCAL;
		a->space *= 2;
		a->ents = (areaentry_t *) VR_HeapRealloc (local ? NULL : a->ents, a->space * sizeof (*a->ents));
		a->boxes = (float (*)[6]) VR_HeapRealloc (local ? NULL : a->boxes, a->space * sizeof (a->boxes[0]));
		if (!a->ents || !a->boxes)
			Sys_Error ("SV_AreaArrayAdd: out of memory");
		if (local)
		{
			memcpy (a->ents, sv_areaarrays.local[node].ents, sizeof (sv_areaarrays.local[node].ents));
			memcpy (a->boxes, sv_areaarrays.local[node].boxes, sizeof (sv_areaarrays.local[node].boxes));
		}
	}
	ent->areanode = node;
	ent->areaslot = a->count;
	VectorCopy (ent->v.absmin, a->boxes[a->count]);
	VectorCopy (ent->v.absmax, a->boxes[a->count] + 3);
	const uint64_t order = ent->v.solid == SOLID_TRIGGER ? 0 : (++sv_areaarrays.linkSerial << 1) | (((int)ent->v.flags & FL_CLIENT) != 0);
	a->ents[a->count++] = (areaentry_t) {ent, order};
}

static void SV_AreaArrayRemove (edict_t *ent)
{
	areaarray_t *a;
	areaentry_t last;
	if (ent->areanode < 0 || ent->areanode >= AREA_NODES)
		return;
	a = &sv_areaarrays.nodes[ent->areanode];
	if (ent->areaslot < 0 || ent->areaslot >= a->count || a->ents[ent->areaslot].ent != ent)
		return; // (not in it: linked before the world was cleared)
	if (--a->count == ent->areaslot)
		return;
	last = a->ents[a->count];
	a->ents[ent->areaslot] = last;
	memcpy (a->boxes[ent->areaslot], a->boxes[a->count], sizeof (a->boxes[0]));
	last.ent->areaslot = ent->areaslot;
}

static inline int SV_AreaOutside (const float *mins, const float *maxs, const float *b)
{
	// Read all six packed bounds together. A rejection takes one branch, whichever axis separated them.
	return (mins[0] > b[3]) | (mins[1] > b[4]) | (mins[2] > b[5]) |
		(maxs[0] < b[0]) | (maxs[1] < b[1]) | (maxs[2] < b[2]);
}

// Clip tests can spend more time chasing the solid links than testing the few boxes in the way.
// Recreate their order (InsertLinkBefore appends) for equal hits. For short lists or many overlaps
// use the links directly. Always include players whose drawn head can extend outside the linked box.
enum { CLIP_PACKED_MAX = 16 };
static int SV_ClipCandidates (const areaarray_t *a, const float *mins, const float *maxs, areaentry_t *found)
{
	int n = 0;
	if (a->count < 6)
		return -1;
	for (int i = 0; i < a->count; i++)
	{
		const areaentry_t e = a->ents[i];
		if (!e.order || (SV_AreaOutside (mins, maxs, a->boxes[i]) && !(e.order & 1)))
			continue;
		if (n == CLIP_PACKED_MAX)
			return -1;
		int j = n++;
		while (j && found[j-1].order > e.order)
		{
			found[j] = found[j-1];
			j--;
		}
		found[j] = e;
	}
	return n;
}
