// QVR: local developer overlays. Adapted from Ironwail's gl_rmain, gl_rmisc and
// gl_screen (GPL v2 or later). Only invoked on request, never in the gameplay tick.
#include "q_defs.h"
#include "common.h"
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "net.h"
#include "gl_model.h"
#include "q_debug_boxes.h"
#include <float.h>
#include <string.h>

extern byte *SV_FatPVS (vec3_t org, qmodel_t *worldmodel);
extern qboolean SV_EdictInPVS (edict_t *test, byte *pvs);
extern qboolean SV_BoxInPVS (vec3_t mins, vec3_t maxs, byte *pvs, mnode_t *node);

static edict_t *DebugViewer (int seat)
{
	int i;
	if (!sv.active || !svs.clients || !sv.qcvm.edicts || seat < 0)
		return NULL;
	for (i = 0; i < svs.maxclients; ++i)
	{
		const client_t *client = &svs.clients[i];
		if (client->active && client->netconnection && NET_QSocketLocalSeat (client->netconnection) == seat)
			return client->edict;
	}
	return NULL;
}

void SV_DebugClassnames (int seat, const char *partial, void (*visit)(const char *,const char *))
{
	int i;
	qcvm_t *old;
	edict_t *ed, *viewer = DebugViewer (seat);
	if (!viewer)
		return;
	PR_PushQCVM (&sv.qcvm, &old);
	for (i = 1, ed = NEXT_EDICT (qcvm->edicts); i < qcvm->num_edicts; i++, ed = NEXT_EDICT (ed))
	{
		if (ed != viewer && !ed->free && ed->v.classname)
		{
			const char *name = PR_GetString (ed->v.classname);
			if (*name)
				visit (name, partial);
		}
	}
	PR_PopQCVM (old);
}

static void DebugAdd (debug_boxes_t *out, edict_t *ed, int flags)
{
	int number = NUM_FOR_EDICT (ed);
	int index = out->lookup[number] - 1;
	if (index < 0)
	{
		const int model = (int)ed->v.modelindex;
		debug_box_t box = {0};
		box.number = number;
		box.alive = ed->v.health > 0;
		box.modeltype = model >= 0 && model < MAX_MODELS && sv.models[model] ? (int)sv.models[model]->type : -1;
		VectorCopy (ed->v.origin, box.origin);
		VectorCopy (ed->v.mins, box.mins);
		VectorCopy (ed->v.maxs, box.maxs);
		index = (int)VEC_SIZE (out->boxes);
		VEC_PUSH (out->boxes, box);
		out->lookup[number] = index + 1;
	}
	if (flags)
	{
		debug_box_t *box = &out->boxes[index];
		if (!box->links)
			VEC_PUSH (out->linked, index);
		box->links |= flags;
	}
}

static void DebugFields (debug_boxes_t *out, edict_t *ed)
{
	int i;
	for (i = 1; i < qcvm->progs->numfielddefs; i++)
	{
		ddef_t *d = &qcvm->fielddefs[i];
		if (d->ofs*4 == offsetof (entvars_t, classname) || !ED_IsRelevantField (ed, d))
			continue;
		MultiString_Append (&out->fields, PR_GetString (d->s_name));
		MultiString_Append (&out->fields, ED_FieldValueString (ed, d));
	}
}

void SV_DebugBoxes (const debug_query_t *query, debug_boxes_t *out)
{
	edict_t *ed, *focused = NULL, *viewer = DebugViewer (query->seat);
	qcvm_t *old;
	int i, j;
	byte *pvs;
	float dist, bestdist, extend;
	vec3_t mins, maxs;
	const int mode = query->mode;
	if (!viewer || svs.maxclients != 1 || !sv.worldmodel)
		return;
	PR_PushQCVM (&sv.qcvm, &old);
	while (VEC_SIZE (out->lookup) < (size_t)qcvm->num_edicts)
		VEC_PUSH (out->lookup, 0);
	memset (out->lookup, 0, qcvm->num_edicts * sizeof (int));

	// Use PVS if r_showbboxes >= 2, or if r_showbboxes is 0 (which means r_showfields is active)
	if (mode >= 2 || mode == 0)
	{
		vec3_t org;
		VectorAdd (viewer->v.origin, viewer->v.view_ofs, org);
		pvs = SV_FatPVS (org, sv.worldmodel);
	}
	else
		pvs = NULL;

	// Iterate over all server entities
	bestdist = FLT_MAX;
	for (i=1, ed=NEXT_EDICT(qcvm->edicts) ; i<qcvm->num_edicts ; i++, ed=NEXT_EDICT(ed))
	{
		if (ed == viewer || ed->free)
			continue; // don't draw player's own bbox or freed edicts

		if (query->think && (ed->v.nextthink <= 0) == (query->think > 0))
			continue;

		if (query->health && (ed->v.health <= 0) == (query->health > 0))
			continue;

		// Compute bounding box (16 units wide for point entities)
		extend = VectorCompare (ed->v.mins, ed->v.maxs) ? 8.f : 0.f;
		for (j = 0; j < 3; j++)
		{
			mins[j] = ed->v.origin[j] + ed->v.mins[j] - extend;
			maxs[j] = ed->v.origin[j] + ed->v.maxs[j] + extend;
		}

		// Frustum culling
		if (query->culled (mins, maxs))
			continue;

		// Classname or edict num filter
		if (query->matches && !query->matches (i, ed->v.classname ? PR_GetString (ed->v.classname) : NULL))
			continue;

		// PVS filter
		if (pvs)
		{
			qboolean inpvs =
				ed->num_leafs ?
					SV_EdictInPVS (ed, pvs) :
					SV_BoxInPVS (ed->v.absmin, ed->v.absmax, pvs, sv.worldmodel->nodes)
			;
			if (!inpvs)
				continue;
		}

		// Keep track of the closest bounding box intersecting the center ray
		// Note: if we're inside the box (dist == 0), we ignore this entity
		if (RayVsBox (query->eye, query->reciprocal, mins, maxs, &dist) && dist > 0.f && dist < bestdist)
		{
			bestdist = dist;
			focused = ed;
		}

		// Add edict to list
		DebugAdd (out, ed, 0);
	}

	if (focused)
		VEC_PUSH (out->linked, out->lookup[NUM_FOR_EDICT (focused)] - 1);

	if (focused && query->links)
	{
		// Find outgoing links (entity field references other than .chain)
		if (query->links & SHOWBBOX_LINK_OUTGOING)
		{
			for (i = 0; i < qcvm->numentityfields; i++)
			{
				eval_t *val = (eval_t *)((char *)&focused->v + qcvm->entityfieldofs[i]);
				if (qcvm->entityfieldofs[i] == offsetof (entvars_t, chain) || !val->edict)
					continue;
				if (val->edict < 0 || val->edict % qcvm->edict_size || val->edict / qcvm->edict_size >= qcvm->num_edicts)
					continue;
				ed = PROG_TO_EDICT (val->edict);
				if (ed == focused || ed->free || ed == viewer)
					continue;
				DebugAdd (out, ed, SHOWBBOX_LINK_OUTGOING);
			}
		}

		// Inspect all other edicts to find incoming links
		// (either entity field references or target/targetname matches)
		if (query->links & SHOWBBOX_LINK_INCOMING || query->targets)
		{
			const char *focus_target = PR_GetString (focused->v.target);
			const char *focus_targetname = PR_GetString (focused->v.targetname);

			for (i=1, ed=NEXT_EDICT(qcvm->edicts) ; i<qcvm->num_edicts ; i++, ed=NEXT_EDICT(ed))
			{
				if (ed == viewer || ed->free || ed == focused)
					continue;

				// Check target/targetname matches
				if (query->targets && (*focus_target || *focus_targetname))
				{
					const char *target = PR_GetString (ed->v.target);
					const char *targetname = PR_GetString (ed->v.targetname);

					if ((query->links & SHOWBBOX_LINK_INCOMING) && *focus_targetname && !strcmp (focus_targetname, target))
						DebugAdd (out, ed, SHOWBBOX_LINK_INCOMING);
					if ((query->links & SHOWBBOX_LINK_OUTGOING) && *focus_target && !strcmp (focus_target, targetname))
						DebugAdd (out, ed, SHOWBBOX_LINK_OUTGOING);
				}

				// Check for entity field references (other than .chain)
				if (query->links & SHOWBBOX_LINK_INCOMING)
				{
					for (j = 0; j < qcvm->numentityfields; j++)
					{
						eval_t *val = (eval_t *)((char *)&ed->v + qcvm->entityfieldofs[j]);
						if (qcvm->entityfieldofs[j] == offsetof (entvars_t, chain) || !val->edict)
							continue;
						if (val->edict == EDICT_TO_PROG (focused))
						{
							DebugAdd (out, ed, SHOWBBOX_LINK_INCOMING);
							break;
						}
					}
				}
			}
		}
	}

	for (i = 0; i < (int)VEC_SIZE (out->linked); i++)
	{
		debug_box_t *box = &out->boxes[out->linked[i]];
		ed = EDICT_NUM (box->number);
		box->name = VEC_SIZE (out->names);
		MultiString_Append (&out->names, PR_GetString (ed->v.classname));
	}
	if (focused && query->fields)
		DebugFields (out, focused);
	PR_PopQCVM (old);
}
