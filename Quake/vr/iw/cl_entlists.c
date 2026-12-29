// cl_entlists.c -- included by cl_main.c: a client's entities by kind (clentlists_t, client.h), so that the effects
// which look at every entity each frame walk one short list instead of the whole table each.
//
// A list holds the numbers, ascending, of the entities which had a model of its kind when it was made. It says which
// entities are worth a look, never that one passes: every caller still tests what it tested in a walk over the table
// (the model, its message's time, its own player...), so it finds the same ones in the same order.
// Why none is missing: only CL_ParseUpdate gives an entity a model where it had none, and it counts itself
// (entityupdates), which makes the lists again at the next question. The rest only takes a model away (CL_RelinkEntities)
// or shows a humanoid's skinned copy in its .mdl's place (vr_ragdoll.cpp, vr_rig2.cpp): no brush, fire or tank either way.

static qboolean CL_EntListFire (const qmodel_t *model)
{
	switch (VR_ModelIdentity (model))
	{
	case VR_MODEL_ID_Flame:
	case VR_MODEL_ID_Flame2:
	case VR_MODEL_ID_Candle:
	case VR_MODEL_ID_Lantern:
	case VR_MODEL_ID_Vrtorch:
	case VR_MODEL_ID_AdBrazierShort: // AD support: the toolgun's in any game too
	case VR_MODEL_ID_AdBrazierTall:
	case VR_MODEL_ID_AdFlameBig:
	case VR_MODEL_ID_AdLongTorch:
		return true;
	default:
		return false;
	}
}

// Room for every entity in each list, with the entity table (CL_ClearState): no allocation in play.
static void CL_AllocEntLists (clentlists_t *l, int most, unsigned int updates)
{
	int *nums = l->nums[0] ? l->nums[0] : (int *) Hunk_AllocName (ENTLIST_COUNT * most * sizeof (int), "cl_entlists");
	int kind;

	for (kind = 0; kind < ENTLIST_COUNT; kind++)
	{
		l->nums[kind] = nums + kind * most;
		l->count[kind] = 0;
	}
	l->num_entities = 0;
	l->updates = updates;
}

const clentlists_t *CL_EntListsOf (const clientseat_t *net)
{
	clentlists_t *l = (clentlists_t *) &net->entlists; // (kept answers: the seat itself is never const)
	const int num_entities = net->entities ? net->cstate.num_entities : 0;
	int i;

	if (l->updates == net->entityupdates && l->num_entities == num_entities)
		return l;

	l->updates = net->entityupdates;
	l->num_entities = num_entities;
	memset (l->count, 0, sizeof (l->count));
	for (i = 1; i < num_entities; i++)
	{
		const qmodel_t *model = net->entities[i].model;
		if (!model)
			continue;
		l->nums[ENTLIST_MODEL][l->count[ENTLIST_MODEL]++] = i;
		if (model->type == mod_brush)
			l->nums[ENTLIST_BRUSH][l->count[ENTLIST_BRUSH]++] = i;
		else if (CL_EntListFire (model))
			l->nums[ENTLIST_FIRE][l->count[ENTLIST_FIRE]++] = i;
		else if (VR_ModelHasTrait (model, VR_MODEL_TRAIT_FuelTank))
			l->nums[ENTLIST_TANK][l->count[ENTLIST_TANK]++] = i;
	}
	return l;
}
