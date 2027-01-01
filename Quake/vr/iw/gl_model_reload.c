// QVR: Mod_ReloadAliasModel, an alias model read again (vr_hand_reload).
// Moved as it was out of gl_model.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
===================
Mod_ForgetAliasModel -- QVR (textweaks): a loaded alias model's data let go: made again when it is next asked for by name
===================
*/
static int Mod_ForgetAliasModel (qmodel_t *mod, int *sharing)
{
	int i, numsharing = 0;
	qmodel_t *m;
	aliashdr_t *hdr;
	const model_view_t *view = Mod_View ();
	// Drop borrowers before freeing the owner, even for lazy reloads.
	for (i = 0, m = mod_known; view && i < mod_numknown; i++, m++) // read again after it: its textures are freed now
	{
		hdr = m != mod && m->type == mod_alias && !m->needload ? (aliashdr_t *) Cache_Check (&m->cache) : NULL;
		if (hdr && view->skinOwner (hdr) == mod)
		{
			view->releaseBuffer (m);
			Cache_Free (&m->cache, true);
			m->needload = true;
			if (sharing)
				sharing[numsharing++] = i;
		}
	}
	if (view)
	{
		view->releaseBuffer (mod);
		view->releaseTextures (mod);
	}
	if (Cache_Check (&mod->cache))
		Cache_Free (&mod->cache, true);
	mod->needload = true;
	return numsharing;
}

/*
===================
Mod_ReloadAliasModel -- QVR: an alias model read again from its files (vr_hand_reload: the hand edited in Blender)
===================
*/
void Mod_ReloadAliasModel (qmodel_t *mod)
{
	int			i, numsharing = 0;
	int			sharing[MAX_MOD_KNOWN]; // (startupfast2: the models whose skins are its textures, Mod_SharedSkins)

	if (mod->type != mod_alias)
		return;
	numsharing = Mod_ForgetAliasModel (mod, sharing);
	Mod_LoadModel (mod, false);
	for (i = 0; i < numsharing; i++)
		Mod_LoadModel (&mod_known[sharing[i]], false);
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
			Mod_ForgetAliasModel (mod, NULL);
		n += how != 0;
	}
	return n;
}
