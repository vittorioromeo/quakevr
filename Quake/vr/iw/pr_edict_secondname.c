// QVR: ED_PromoteSecondName: Quoth's second and third names (targetname2, targetname3).
// Moved as it was out of pr_edict.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
====================
ED_PromoteSecondName

QVR: Quoth's second and third names (targetname2, targetname3: docs/vr-port/QUOTH.md). An entity known only by one
of them (kellbase1's count2 and count3: AD's trigger_counter removes itself without a targetname; a door would open
by touch) takes it as its targetname, the field cleared; a name it keeps beside its targetname stays an alias
(vr_quoth.qc). No official or AD map has either key.
====================
*/
static const char *const ed_secondnames[] = {"targetname2", "targetname3"};

static void ED_PromoteSecondName (edict_t *ent)
{
	ddef_t *name = ED_FindField ("targetname");
	int	   *v = (int *)&ent->v;
	size_t	i;
	if (!name || (name->type & ~DEF_SAVEGLOBAL) != ev_string || *PR_GetString (v[name->ofs]))
		return;
	for (i = 0; i < countof (ed_secondnames); i++)
	{
		ddef_t *second = ED_FindField (ed_secondnames[i]);
		if (second && (second->type & ~DEF_SAVEGLOBAL) == ev_string && *PR_GetString (v[second->ofs]))
		{
			v[name->ofs] = v[second->ofs];
			v[second->ofs] = 0;
			return;
		}
	}
}
