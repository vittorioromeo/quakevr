// QVR: the area queries (SV_AreaEdicts, unordered and radius candidates).
// Moved as it was out of world.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
====================
SV_AreaEdicts

QVR: appends to `list` the linked edicts, triggers and solids alike, whose boxes touch mins..maxs (edges included),
for VR_TouchLinks (vr/vr_physics.cpp): a walk down the area nodes instead of a scan of every edict.
====================
*/
static void SV_AreaEdictsR (areanode_t *node, const float *mins, const float *maxs, edict_t **list, int *listcount, int listspace)
{
	link_t		*l, *start;
	edict_t		*touch;
	int			i;

	for (i = 0; i < 2; i++)
	{
		start = i ? &node->solid_edicts : &node->trigger_edicts;
		for (l = start->next ; l != start ; l = l->next)
		{
			touch = EDICT_FROM_AREA(l);
			if (mins[0] > touch->v.absmax[0] || mins[1] > touch->v.absmax[1] || mins[2] > touch->v.absmax[2]
			|| maxs[0] < touch->v.absmin[0] || maxs[1] < touch->v.absmin[1] || maxs[2] < touch->v.absmin[2])
				continue;
			if (*listcount == listspace)
				return;
			list[(*listcount)++] = touch;
		}
	}

	if (node->axis == -1)
		return;
	if (maxs[node->axis] >= node->dist - AREA_LOOSE) // QVR: loose (AREA_LOOSE)
		SV_AreaEdictsR (node->children[0], mins, maxs, list, listcount, listspace);
	if (mins[node->axis] <= node->dist + AREA_LOOSE)
		SV_AreaEdictsR (node->children[1], mins, maxs, list, listcount, listspace);
}

void SV_AreaEdicts (const float *mins, const float *maxs, edict_t **list, int *listcount, int listspace)
{
	SV_AreaEdictsR (sv_areanodes, mins, maxs, list, listcount, listspace);
}

/*
====================
SV_AreaEdictsUnordered

QVR: SV_AreaEdicts' edicts in no particular order (the nodes' arrays: sv_areaarrays), for VR_TouchLinks, which puts
them in edict order.
====================
*/
static void SV_AreaEdictsUnorderedR (areanode_t *node, const float *mins, const float *maxs, edict_t **list, int *listcount, int listspace)
{
	const areaarray_t *a = &sv_areaarrays.nodes[node - sv_areanodes];
	edict_t		*touch;
	int			i;

	for (i = 0; i < a->count; i++)
	{
		touch = a->ents[i];
		if (mins[0] > touch->v.absmax[0] || mins[1] > touch->v.absmax[1] || mins[2] > touch->v.absmax[2]
		|| maxs[0] < touch->v.absmin[0] || maxs[1] < touch->v.absmin[1] || maxs[2] < touch->v.absmin[2])
			continue;
		if (*listcount == listspace)
			return;
		list[(*listcount)++] = touch;
	}

	if (node->axis == -1)
		return;
	if (maxs[node->axis] >= node->dist - AREA_LOOSE)
		SV_AreaEdictsUnorderedR (node->children[0], mins, maxs, list, listcount, listspace);
	if (mins[node->axis] <= node->dist + AREA_LOOSE)
		SV_AreaEdictsUnorderedR (node->children[1], mins, maxs, list, listcount, listspace);
}

void SV_AreaEdictsUnordered (const float *mins, const float *maxs, edict_t **list, int *listcount, int listspace)
{
	SV_AreaEdictsUnorderedR (sv_areanodes, mins, maxs, list, listcount, listspace);
}

/*
====================
SV_AreaRadiusCandidates

QVR: the linked edicts whose boxes as they were linked touch mins..maxs, in no order, for findradius
(vr/vr_findradius.cpp): the same walk as SV_AreaEdictsUnordered, but the boxes are read from the nodes' arrays, not
from the edicts (each edict is kilobytes away from the next: a page each). An edict changed since it was linked is
findradius's to test itself.
====================
*/
static void SV_AreaRadiusCandidatesR (areanode_t *node, const float *mins, const float *maxs, edict_t **list, int *listcount, int listspace)
{
	const areaarray_t *a = &sv_areaarrays.nodes[node - sv_areanodes];
	int			i;

	for (i = 0; i < a->count; i++)
	{
		const float *b = a->boxes[i];
		if (mins[0] > b[3] || mins[1] > b[4] || mins[2] > b[5] || maxs[0] < b[0] || maxs[1] < b[1] || maxs[2] < b[2])
			continue;
		if (*listcount == listspace)
			return;
		list[(*listcount)++] = a->ents[i];
	}

	if (node->axis == -1)
		return;
	if (maxs[node->axis] >= node->dist - AREA_LOOSE)
		SV_AreaRadiusCandidatesR (node->children[0], mins, maxs, list, listcount, listspace);
	if (mins[node->axis] <= node->dist + AREA_LOOSE)
		SV_AreaRadiusCandidatesR (node->children[1], mins, maxs, list, listcount, listspace);
}

void SV_AreaRadiusCandidates (const float *mins, const float *maxs, edict_t **list, int *listcount, int listspace)
{
	SV_AreaRadiusCandidatesR (sv_areanodes, mins, maxs, list, listcount, listspace);
}
