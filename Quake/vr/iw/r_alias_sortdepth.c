// QVR: the opaque pass's order (R_AliasSortByProgram, R_AliasDrawsFirst); the shadow maps' casters (R_DrawAliasModelsDepth, R_DrawAliasModelsDepthLayered).
// Moved as it was out of r_alias.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=================
R_AliasSortByProgram -- QVR (questopt5-8)

The opaque pass's world models (gl_rmain.c, after the world) put in order of the program their last batch was shaded by
(model->vrdrawprog: the model's own; a model's entities stay together, in their order): each batch's switch of program
was most of its cost on the Quest (its driver checks the changed state at the draw: ~15 us a batch, ~2 us without the
switches). Any order of opaque, depth-tested draws gives the same picture (R_AliasDrawsFirst); the list was in the order
of the models' names' hashes. Returns ents itself when off (r_perf_off 256) or in use (R_AliasSortDone after the draw).
=================
*/
static entity_t	*aliassorted[MAX_VISEDICTS]; // seat-shared: one pass at a time
static int		aliassortbins[256]; // seat-shared
static qboolean	aliassortbusy; // seat-shared
entity_t **R_AliasSortByProgram (entity_t **ents, int count)
{
	int i, sum;
	if (count < 3 || count > MAX_VISEDICTS || aliassortbusy || (r_perf_mask & 256))
		return ents;
	memset (aliassortbins, 0, sizeof (aliassortbins));
	for (i = 0; i < count; i++)
		aliassortbins[ents[i]->model->vrdrawprog & 255]++;
	for (i = 0, sum = 0; i < 256; i++)
	{
		int n = aliassortbins[i];
		aliassortbins[i] = sum;
		sum += n;
	}
	for (i = 0; i < count; i++)
		aliassorted[aliassortbins[ents[i]->model->vrdrawprog & 255]++] = ents[i];
	aliassortbusy = true;
	return aliassorted;
}

void R_AliasSortDone (entity_t **list)
{
	if (list == aliassorted) // (not a nested call's unsorted list)
		aliassortbusy = false;
}

/*
=================
R_AliasDrawsFirst -- QVR

e is drawn before the world in the opaque pass (gl_rmain.c R_DrawEntitiesOnList): your own
models (VR_AliasPlayerFirst), opaque and drawn opaque throughout. Any order of opaque, depth-tested draws gives the same
picture; a skin with blended texels (TEXPREF_ALPHAPIXELS: R_FlushAliasInstances' transparent_state) would blend over the
world not drawn yet, so such models (and the holey ones, to be safe) stay after it. Discarded pixels (a morph, the
gates) leave the depth as it was: the world drawn after fills them.
=================
*/
int R_AliasDrawsFirst (entity_t *e) // (0 after the world; 1 before it; 2 before the 1s: questspikes4's armour shells)
{
	aliashdr_t *mainhdr, *hdr;
	int skinnum, anim, level;
	if (!e->model || e->model->type != mod_alias || !(level = VR_AliasPlayerFirst (e)))
		return false;
	if (!ENTALPHA_OPAQUE (e->alpha) || (e->model->flags & MF_HOLEY) || VR_AliasSolidGhost (e))
		return false;
	mainhdr = (aliashdr_t *)Mod_Extradata (e->model);
	for (hdr = VR_AliasSurfaceFirst (e, mainhdr); hdr; hdr = VR_AliasSurfaceNext (e, mainhdr, hdr))
	{
		skinnum = e->skinnum;
		if ((skinnum >= hdr->numskins) || (skinnum < 0)) skinnum = 0;
		for (anim = 0; anim < 4; anim++)
			if (hdr->gltextures[skinnum][anim] && (hdr->gltextures[skinnum][anim]->flags & TEXPREF_ALPHAPIXELS))
				return false;
	}
	return level;
}

/*
=================
R_DrawAliasModelsDepth -- QVR

The shadow maps' casters (vr/vr_lighting.cpp): their depth only, so none of the per-instance lighting (the light
under them, its direction, the ambient cube, glows, rim and reflections) is worked out for each face they are drawn in.
=================
*/
void R_DrawAliasModelsDepth (entity_t **ents, int count)
{
	int i;
	R_AliasPassBegin ();
	aliasdepth = true;
	for (i = 0; i < count; i++)
		R_ALIAS_STEP ("alias shadow model", R_DrawAliasModel_Real (ents[i], ALIAS_DEPTH, false)); // QVR: (vr_tracy_render_detail)
	R_FlushAliasInstances (false);
	aliasdepth = false;
	R_AliasPassEnd ();
}

/*
=================
R_DrawAliasModelsDepthLayered -- QVR

The shadow maps' casters drawn once into all of a light's faces they reach (vr/vr_lighting.cpp, vr_shadow_layered):
casters[i].bits the faces of casters[i].e (bit f: face f, drawn into viewport f through faceviewproj[f], 16 floats each; the
caller has culled them by face), their lerp, transforms and bones set up once instead of once per face. Needs
qvk_device ()->viewport_index and opaque skins (not MF_HOLEY: those keep their fragment shader).
=================
*/
void R_DrawAliasModelsDepthLayered (const alias_caster_t *casters, int count, const float *faceviewproj)
{
	int i;
	alias_shadow_group_t group;
	group.count = group.words = 0;
	aliasfacebuf.group = aliasdepthkeep && !vr_glpass_trace ? &group : NULL;
	R_AliasPassBegin ();
	memcpy (aliasfacebuf.viewproj, faceviewproj, sizeof (aliasfacebuf.viewproj));
	if (aliasfacebuf.group)
	{
		// Reserve for this light with room for new casters on the following lights.
		// A batch that would overrun the allocation uses its usual direct draw.
		_Static_assert (2 * MAX_ALIAS_INSTANCES <= 65536, "face word's 16-bit instance index");
		if (!aliasfacebuf.rows)
			aliasfacebuf.capacity = q_min (2 * MAX_ALIAS_INSTANCES, q_max (64, 2 * count));
		memcpy (group.faces.viewproj, faceviewproj, sizeof (group.faces.viewproj));
	}
	aliasdepth = true;
	for (i = 0; i < count; i++)
	{
		aliasfaces = &casters[i];
		R_ALIAS_STEP ("alias shadow model", R_DrawAliasModel_Real (casters[i].e, ALIAS_DEPTH, false)); // QVR: (vr_tracy_render_detail)
	}
	R_FlushAliasInstances (false);
	R_AliasSubmitShadows ();
	aliasfacebuf.group = NULL;
	aliasfaces = NULL;
	aliasdepth = false;
	R_AliasPassEnd ();
}
