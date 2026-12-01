// QVR: Mod_AliasSortKey, an alias model's sort key (QUEST_OPTIMISATIONS.md 6zc).
// Moved as it was out of gl_model.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=================
Mod_AliasSortKey -- QVR

An alias model's key in R_SortEntities: the name's hash over the model bits but the alpha-test bit. It was masked
with MODSORT_FRAMEMASK: 16 keys for every alias model, so models sharing one were drawn interleaved in entity order,
a batch each; and the models made in memory (VR_SyntheticModel: an armed grunt's "#rig2", "#armor", "#bridge") kept
their source's or none (QUEST_OPTIMISATIONS.md 6zc).
=================
*/
static void Mod_AliasSortKey (qmodel_t *mod)
{
	mod->sortkey = ((CRC_Block (mod->name, strlen(mod->name)) >> 1) & (MODSORT_MODELMASK >> 1)) << MODSORT_FRAMEBITS;
	if (mod->flags & MF_HOLEY)
		mod->sortkey |= MODSORT_ALIAS_ALPHATEST;
	else
		mod->sortkey &= ~MODSORT_ALIAS_ALPHATEST;
}
