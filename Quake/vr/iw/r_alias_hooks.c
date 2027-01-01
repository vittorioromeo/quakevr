// QVR: the models' part of a view: what r_passes.c calls (r_passes.h).
// Included by r_alias.c (one translation unit). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=================
R_Alias_Gather -- QVR

What the models of a view need before its passes: the moving occluders' block (the world's shader reads it too), whether
something translucent is in sight, whether a solid ghost is (it writes depth among the translucent)
=================
*/
// A gather and its draws finish before the next view starts.
static entity_t *aliasfirst[MAX_VISEDICTS];
static struct {
	entity_t *opaque[MAX_VISEDICTS], *blended[MAX_VISEDICTS];
	int numfirst, numrest, numblended;
	bool opaqueLooked, blendedLooked;
} aliasrest;

static client_state_t *AliasClient (void)
{
	return &cl;
}

static qboolean R_AliasPassedOver (const r_view_t *v, entity_t *e);

static void GatherBlended (r_view_t *v, entity_t **ents, int count, bool cull, bool oit)
{
	aliasrest.blendedLooked = cull;
	aliasrest.numblended = 0;
	for (int i = 0; i < count; i++)
	{
		if (cull && R_AliasPassedOver (v, ents[i]))
			continue;
		aliasrest.blended[aliasrest.numblended++] = ents[i];
		if (!v->direct && !v->wants_solid_ghost)
			v->wants_solid_ghost = VR_AliasSolidGhost (ents[i]) != 0;
	}
	v->oit = v->oit || (aliasrest.numblended && !v->direct && oit);
}

bool R_Alias_Gather (r_view_t *v)
{
	// A gate can split a model. Pose diagnostics need hidden models too.
	const bool cull = !VR_PortalAliasMay () && R_AliasTransformsUnlogged () && !VR_DrawnLerpWatching ();
	int count, covers = 0;
	entity_t **ents = R_GetVisEntities (mod_alias, true, &count);
	GatherBlended (v, ents, count, cull, R_GetEffectiveAlphaMode () == ALPHAMODE_OIT);
	v->set.block[QVK_VB_OWN] = VR_AoBlock (v);
	ents = R_GetVisEntities (mod_alias, false, &count);
	aliasrest.opaqueLooked = cull && count >= 16; // small opaque lists can cull at draw time
	aliasrest.numfirst = aliasrest.numrest = 0;
	for (int i = 0; i < count; i++)
	{
		if (aliasrest.opaqueLooked && R_AliasPassedOver (v, ents[i]))
			continue;
		const int level = R_AliasDrawsFirst (ents[i]);
		if (level)
			aliasfirst[aliasrest.numfirst++] = ents[i];
		else
			aliasrest.opaque[aliasrest.numrest++] = ents[i];
		if (level == 2) // armour shells before their wearers (vr_alias_near_first): moved to the front
		{
			entity_t *tmp = aliasfirst[covers];
			aliasfirst[covers++] = aliasfirst[aliasrest.numfirst - 1];
			aliasfirst[aliasrest.numfirst - 1] = tmp;
		}
	}
	return aliasrest.numfirst || aliasrest.numrest || aliasrest.numblended;
}

/*
=================
R_AliasPassedOver -- QVR

Whether e isn't in sight, tested before anything is worked out for it during gather. Its animation only goes on then, as
R_AliasTransform would have it: one that stood still meanwhile would blend from an old pose as it comes into sight. The
posed ones' boxes come with their bones: they are tested where they are drawn, but for the bodies on the authored rig and
their armour (R_AliasPosedPassedOver).
=================
*/
// A body on the authored rig, its plates or its leather: out of sight by a box that holds the body in any pose, so
// that none of its bones or leather is worked out. Else its posed box is tested where it is drawn.
static qboolean R_AliasPosedPassedOver (const r_view_t *v, entity_t *e, aliashdr_t *hdr)
{
	lerpdata_t	lerpdata;
	vec3_t		mins, maxs;
	const entity_t	*body;

	if (hdr->poseverttype != PV_IQM || VR_IsViewEntity (e) || VR_FlatModelFovEntity (e) || !VR_AliasCullPosedOn (e, false))
		return false;
	body = VR_AliasPosedReach (e, mins, maxs);
	if (!body)
		return false;
	R_SetupAliasFrameCore (e, hdr, &lerpdata);
	R_SetupEntityTransform (e, &lerpdata);
	VectorAdd (lerpdata.origin, mins, mins); // (round where it is drawn, not where it was sent)
	VectorAdd (lerpdata.origin, maxs, maxs);
	if (!R_CullBox (mins, maxs) && !VR_OccludedAhead (v, body, mins, maxs, hdr->numtris))
		return false;
	VR_AliasPosedPassed (e);
	return true;
}

static qboolean R_AliasPassedOver (const r_view_t *v, entity_t *e)
{
	aliashdr_t	*hdr = (aliashdr_t *) Mod_Extradata (e->model);
	lerpdata_t	lerpdata;
	vec3_t		mins, maxs;

	if (!R_AliasEarlyBounds (e, hdr))
		return R_AliasPosedPassedOver (v, e, hdr);
	R_GetEntityBounds (e, mins, maxs);
	if (!R_CullBox (mins, maxs) && !VR_Occluded (v, e, mins, maxs, hdr->numtris))
		return false;
	R_SetupAliasFrameCore (e, hdr, &lerpdata);
	R_SetupEntityTransform (e, &lerpdata);
	return true;
}

#ifndef QVR_RELEASE
bool R_TestAliasOIT (void)
{
	// One translucent model behind the near side of a frustum plane.
	entity_t e = {0}, *one = &e;
	r_view_t v = {0};
	mplane_t saved = frustum[0];
	for (int i = 1; i < MAX_MODELS && AliasClient ()->model_precache[i]; ++i)
	{
		qmodel_t *model = AliasClient ()->model_precache[i];
		if (model->type == mod_alias && ((aliashdr_t *) Mod_Extradata (model))->poseverttype != PV_IQM)
		{
			e.model = model;
			break;
		}
	}
	if (!e.model)
		return true; // synthetic scenes without a Quake model
	e.alpha = 128;
	e.origin[0] = -8192;
	frustum[0] = (mplane_t) {.normal = {1, 0, 0}};
	GatherBlended (&v, &one, 1, true, true);
	frustum[0] = saved;
	const bool hidden = !aliasrest.numblended && !v.oit;
	v.oit = true; // another producer
	GatherBlended (&v, &one, 0, true, true);
	const bool kept = v.oit;
	v.oit = false;
	GatherBlended (&v, &one, 1, false, true); // portal, conservative
	const bool shown = aliasrest.numblended == 1 && v.oit;
	aliasrest.numblended = aliasrest.blendedLooked = 0;
	return hidden && kept && shown;
}
#endif

/*
=================
R_Alias_Draw -- QVR

The pass walker times all three draw hooks (r_passes.c, hookscopes). A second scope here charges their CPU time twice.
The opaque models: your own and those nearest the eyes first (R_AliasDrawsFirst), an armour's shells before their wearers;
then the rest, by program (R_AliasSortByProgram)
=================
*/
void R_AliasNear_Draw (qvk_cmd *c, const r_view_t *v)
{
	(void) v;
	if (!aliasrest.numfirst)
		return;
	r_alias_opaque_pass = true;
	qvk_label_begin (c, "models drawn first");
	R_DrawAliasModels (aliasfirst, aliasrest.numfirst, aliasrest.opaqueLooked);
	qvk_label_end (c);
	r_alias_opaque_pass = false;
}

void R_Alias_Draw (qvk_cmd *c, const r_view_t *v)
{
	entity_t **ents;
	(void) v;
	if (!aliasrest.numrest)
		return;
	r_alias_opaque_pass = true;
	qvk_label_begin (c, "models");
	ents = R_AliasSortByProgram (aliasrest.opaque, aliasrest.numrest);
	R_DrawAliasModels (ents, aliasrest.numrest, aliasrest.opaqueLooked);
	R_AliasSortDone (ents);
	qvk_label_end (c);
	r_alias_opaque_pass = false;
}

void R_AliasTranslucent_Draw (qvk_cmd *c, const r_view_t *v)
{
	if (!aliasrest.numblended)
		return;
	qvk_label_begin (c, "translucent models");
	aliasoitpass = v->oit;
	R_DrawAliasModels (aliasrest.blended, aliasrest.numblended, aliasrest.blendedLooked);
	aliasoitpass = false;
	qvk_label_end (c);
}

void R_ViewModel_Draw (qvk_cmd *c, const r_view_t *v)
{
	entity_t *e = &AliasClient ()->viewent;

	(void) v;
	if (!R_IsViewModelVisible ())
		return;
	qvk_label_begin (c, "view model");
	aliaszrange = QVK_RANGE_VIEWMODEL; // hack the depth range to prevent view model from poking into walls
	R_DrawAliasModels (&e, 1, false);
	aliaszrange = QVK_RANGE_FULL;
	qvk_label_end (c);
}
