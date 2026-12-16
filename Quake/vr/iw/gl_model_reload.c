// QVR: Mod_ReloadAliasModel, an alias model read again (vr_hand_reload).
// Moved as it was out of gl_model.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
===================
Mod_ReloadAliasModel -- QVR: an alias model read again from its files (vr_hand_reload: the hand edited in Blender)
===================
*/
void Mod_ReloadAliasModel (qmodel_t *mod)
{
	int			i, numsharing = 0;
	int			sharing[MAX_MOD_KNOWN]; // (startupfast2: the models whose skins are its textures, Mod_SharedSkins)
	qmodel_t	*m;
	aliashdr_t	*hdr;

	if (mod->type != mod_alias)
		return;
	for (i = 0, m = mod_known; i < mod_numknown; i++, m++) // read again after it: its textures are freed now
	{
		hdr = m != mod && m->type == mod_alias && !m->needload ? (aliashdr_t *) Cache_Check (&m->cache) : NULL;
		if (hdr && hdr->gltextures[0][0] && hdr->gltextures[0][0]->owner == mod)
		{
			if (Mod_View ()) Mod_View ()->releaseBuffer (m);
			Cache_Free (&m->cache, true);
			m->needload = true;
			sharing[numsharing++] = i;
		}
	}
	if (Mod_View ()) Mod_View ()->releaseBuffer (mod);
	if (Mod_View ()) Mod_View ()->releaseTextures (mod);
	if (Cache_Check (&mod->cache))
		Cache_Free (&mod->cache, true);
	mod->needload = true;
	Mod_LoadModel (mod, false);
	for (i = 0; i < numsharing; i++)
		Mod_LoadModel (&mod_known[sharing[i]], false);
}

/*
===================
Mod_ForgetAliasModel -- QVR (textweaks): a loaded alias model's data let go: made again when it is next asked for by name
===================
*/
static void Mod_ForgetAliasModel (qmodel_t *mod)
{
	if (Mod_View ()) Mod_View ()->releaseBuffer (mod);
	if (Mod_View ()) Mod_View ()->releaseTextures (mod);
	if (Cache_Check (&mod->cache))
		Cache_Free (&mod->cache, true);
	mod->needload = true;
}

/*
===================
Mod_ReloadAliasModels -- QVR: vr_model_reload: every loaded alias model whose name `match` accepts (1), read again; (2:
only let go, Mod_ForgetAliasModel: one nothing of this map uses); the number of them
===================
*/
int Mod_ReloadAliasModels (int (*match) (const char *name, void *ctx), void *ctx)
{
	int		i, how, n = 0;
	qmodel_t	*mod;

	for (i=0 , mod=mod_known ; i<mod_numknown ; i++, mod++)
	{
		how = mod->type == mod_alias && !mod->needload ? match (mod->name, ctx) : 0;
		if (how == 1)
			Mod_ReloadAliasModel (mod);
		else if (how == 2)
			Mod_ForgetAliasModel (mod);
		n += how != 0;
	}
	return n;
}
