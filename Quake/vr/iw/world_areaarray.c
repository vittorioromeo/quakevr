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

#include "../vr_boxpack.h"
typedef struct
{
	vr_boxpack_t bounds;
	unsigned players;
} areagroup_t;

typedef struct
{
	areaentry_t	*ents;
	areagroup_t *boxes; // linked bounds in groups
	int		count, space;
} areaarray_t;

// Most nodes hold only a few edicts. Keep the first slots separate from the compact node descriptors
// so queries of empty subtrees do not touch the box storage. Larger nodes keep their heap arrays across maps.
enum { AREA_LOCAL = VR_BOX_LANES };
static struct
{
	areaarray_t nodes[AREA_NODES];
	uint64_t linkSerial;
	struct
	{
		areaentry_t ents[AREA_LOCAL];
		areagroup_t boxes[AREA_LOCAL / VR_BOX_LANES];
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
		a->boxes = (areagroup_t *) VR_HeapRealloc (local ? NULL : a->boxes, a->space / VR_BOX_LANES * sizeof (*a->boxes));
		if (!a->ents || !a->boxes)
			Sys_Error ("SV_AreaArrayAdd: out of memory");
		const int added = a->space / (2 * VR_BOX_LANES);
		memset (a->boxes + added, 0, added * sizeof (*a->boxes));
		if (local)
		{
			memcpy (a->ents, sv_areaarrays.local[node].ents, sizeof (sv_areaarrays.local[node].ents));
			memcpy (a->boxes, sv_areaarrays.local[node].boxes, sizeof (sv_areaarrays.local[node].boxes));
		}
	}
	ent->areanode = node;
	ent->areaslot = a->count;
	areagroup_t *b = &a->boxes[a->count / VR_BOX_LANES];
	const int lane = a->count % VR_BOX_LANES;
	VR_BoxPackSet (&b->bounds, lane, ent->v.absmin, ent->v.absmax);
	const uint64_t order = ent->v.solid == SOLID_TRIGGER ? 0 : (++sv_areaarrays.linkSerial << 1) | (((int)ent->v.flags & FL_CLIENT) != 0);
	b->players = (b->players & ~(1u << lane)) | ((unsigned)(order & 1) << lane);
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
	areagroup_t *dst = &a->boxes[ent->areaslot / VR_BOX_LANES];
	const areagroup_t *src = &a->boxes[a->count / VR_BOX_LANES];
	const int to = ent->areaslot % VR_BOX_LANES, from = a->count % VR_BOX_LANES;
	for (int i = 0; i < 3; i++)
	{
		dst->bounds.lo[i][to] = src->bounds.lo[i][from];
		dst->bounds.hi[i][to] = src->bounds.hi[i][from];
	}
	dst->players = (dst->players & ~(1u << to)) | ((unsigned)(last.order & 1) << to);
	last.ent->areaslot = ent->areaslot;
}

static inline unsigned SV_AreaHits (const areaarray_t *a, int base, const float *mins, const float *maxs, qboolean players)
{
	const areagroup_t *b = &a->boxes[base / VR_BOX_LANES];
	unsigned mask = VR_BoxPackHits (&b->bounds, mins, maxs);
	if (players)
		mask |= b->players;
	return mask & ((1u << q_min (a->count - base, (int)VR_BOX_LANES)) - 1);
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
	for (int i = 0; i < a->count; i += VR_BOX_LANES)
	{
		for (unsigned hits = SV_AreaHits (a, i, mins, maxs, true); hits; hits &= hits - 1)
		{
			const areaentry_t e = a->ents[i + __builtin_ctz (hits)];
			if (!e.order)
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
	}
	return n;
}
