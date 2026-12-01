// QVR: the server's QC float globals by name for the engine (PR_ServerGlobalFloat, PR_SetServerGlobalFloat).
// Moved as it was out of pr_edict.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: the server's QC float global `name` (0 without a server or such a global): the death menu reads
// vr_restart_queued (a respawn under way: menu.c M_CheckDeathMenu)
float PR_ServerGlobalFloat (const char *name)
{
	qcvm_t	*oldvm;
	ddef_t	*def;
	float	value = 0.f;

	if (!sv.active || !sv.qcvm.progs)
		return 0.f;
	PR_PushQCVM (&sv.qcvm, &oldvm);
	def = ED_FindGlobal (name);
	if (def && (def->type & ~DEF_SAVEGLOBAL) == ev_float && def->ofs < qcvm->progs->numglobals)
		value = G_FLOAT (def->ofs);
	PR_PopQCVM (oldvm);
	return value;
}

// QVR: sets the server's QC float global `name` (nothing without a server or such a global): the death menu's
// vr_death_menu_hold, vr_death_menu_asked and vr_death_menu_respawn (menu.c M_CheckDeathMenu, client.qc PlayerDeathThink)
qboolean PR_SetServerGlobalFloat (const char *name, float value)
{
	qcvm_t	*oldvm;
	ddef_t	*def;
	qboolean found = false;

	if (!sv.active || !sv.qcvm.progs)
		return false;
	PR_PushQCVM (&sv.qcvm, &oldvm);
	def = ED_FindGlobal (name);
	if (def && (def->type & ~DEF_SAVEGLOBAL) == ev_float && def->ofs < qcvm->progs->numglobals)
	{
		G_FLOAT (def->ofs) = value;
		found = true;
	}
	PR_PopQCVM (oldvm);
	return found;
}
