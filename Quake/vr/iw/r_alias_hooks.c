// QVR: the models' part of a view: what r_passes.c calls (r_passes.h).
// Included by r_alias.c (one translation unit). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=================
R_Alias_Gather -- QVR

What the models of a view need before its passes: the moving occluders' block (the world's shader reads it too), whether
something translucent is in sight, whether a solid ghost is (it writes depth among the translucent)
=================
*/
bool R_Alias_Gather (r_view_t *v)
{
	int opaque, translucent, i;
	entity_t **ents = R_GetVisEntities (mod_alias, true, &translucent);

	for (i = 0; i < translucent && !v->direct && !v->wants_solid_ghost; i++) // (a direct view's one pass writes its depth anyway)
		v->wants_solid_ghost = VR_AliasSolidGhost (ents[i]) != 0;
	v->oit = v->oit || (translucent && !v->direct && R_GetEffectiveAlphaMode () == ALPHAMODE_OIT);
	v->set.block[QVK_VB_OWN] = VR_AoBlock (v);
	R_GetVisEntities (mod_alias, false, &opaque);
	return opaque || translucent;
}

/*
=================
R_Alias_Draw -- QVR

The opaque models: your own and those nearest the eyes first (R_AliasDrawsFirst), an armour's shells before their wearers;
then the rest, by program (R_AliasSortByProgram)
=================
*/
static entity_t *aliasfirst[MAX_VISEDICTS], *aliasrest[MAX_VISEDICTS]; // seat-shared: one pass at a time
void R_Alias_Draw (qvk_cmd *c, const r_view_t *v)
{
	int i, count, numfirst = 0, numrest = 0, covers = 0;
	entity_t **ents = R_GetVisEntities (mod_alias, false, &count);

	(void) v;
	VR_ProfileBeginGPU ("alias"); // QVR: profile
	r_alias_opaque_pass = true; // (the batches numbered: vr_debug_alias_first; questperf2)
	VR_DebugAliasBatchesBegin ();
	for (i = 0; i < count; i++)
	{
		const int level = R_AliasDrawsFirst (ents[i]);
		if (level)
			aliasfirst[numfirst++] = ents[i];
		else
			aliasrest[numrest++] = ents[i];
		if (level == 2) // armour shells before their wearers (vr_alias_near_first): moved to the front
		{
			entity_t *tmp = aliasfirst[covers];
			aliasfirst[covers++] = aliasfirst[numfirst - 1];
			aliasfirst[numfirst - 1] = tmp;
		}
	}
	if (numfirst)
	{
		qvk_label_begin (c, "models drawn first");
		R_DrawAliasModels (aliasfirst, numfirst);
		qvk_label_end (c);
		ents = aliasrest;
		count = numrest;
	}
	qvk_label_begin (c, "models");
	ents = R_AliasSortByProgram (ents, count);
	R_DrawAliasModels (ents, count);
	R_AliasSortDone (ents);
	qvk_label_end (c);
	r_alias_opaque_pass = false;
	VR_ProfileEnd ();
}

void R_AliasTranslucent_Draw (qvk_cmd *c, const r_view_t *v)
{
	int count;
	entity_t **ents = R_GetVisEntities (mod_alias, true, &count);

	if (!count)
		return;
	VR_ProfileBeginGPU ("alias"); // QVR: profile
	qvk_label_begin (c, "translucent models");
	aliasoitpass = v->oit;
	R_DrawAliasModels (ents, count);
	aliasoitpass = false;
	qvk_label_end (c);
	VR_ProfileEnd ();
}

void R_ViewModel_Draw (qvk_cmd *c, const r_view_t *v)
{
	entity_t *e = &cl.viewent;

	(void) v;
	if (!R_IsViewModelVisible ())
		return;
	VR_ProfileBeginGPU ("view model"); // QVR: profile
	qvk_label_begin (c, "view model");
	aliaszrange = QVK_RANGE_VIEWMODEL; // hack the depth range to prevent view model from poking into walls
	R_DrawAliasModels (&e, 1);
	aliaszrange = QVK_RANGE_FULL;
	qvk_label_end (c);
	VR_ProfileEnd ();
}
