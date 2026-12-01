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
	if (mod->type != mod_alias)
		return;
	GLMesh_DeleteVertexBuffer (mod);
	TexMgr_FreeTexturesForOwner (mod);
	if (Cache_Check (&mod->cache))
		Cache_Free (&mod->cache, true);
	mod->needload = true;
	Mod_LoadModel (mod, false);
}

/*
===================
Mod_ReloadAliasModels -- QVR: vr_model_reload: every loaded alias model whose name `match` accepts, read again; the
number read
===================
*/
int Mod_ReloadAliasModels (qboolean (*match) (const char *name, void *ctx), void *ctx)
{
	int		i, n = 0;
	qmodel_t	*mod;

	for (i=0 , mod=mod_known ; i<mod_numknown ; i++, mod++)
	{
		if (mod->type == mod_alias && !mod->needload && match (mod->name, ctx))
		{
			Mod_ReloadAliasModel (mod);
			n++;
		}
	}
	return n;
}
