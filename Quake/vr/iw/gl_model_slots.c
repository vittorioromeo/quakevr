// QVR (modknown): the known models' slots given back at a map change, so that a long session never fills them.
// Included by gl_model.c (one translation unit: the same statics). Not compiled on its own (Quake/vr/iw/README.md).
//
// Every map brings names of its own: its file, its brush models, a rubble model for each of its wall textures
// (vr/vr_rubble.cpp), its monsters' limb and armour models. A name kept its slot for the whole session, so seven Arcane
// Dimensions maps in a row filled the 4096 ("mod_numknown == MAX_MOD_KNOWN"). Now a map change that finds more than
// MOD_SLOTS_KEEP of them in use empties those no later map asks for, and the least recently asked for if that isn't
// enough. Below it nothing changes: a map played again finds its models loaded.

#define MOD_SLOTS_KEEP (MAX_MOD_KNOWN / 2) // at most these survive a map change: the next map has as many for itself

static struct
{
	int		keep;				// vr_model_slots keep <n>: a test's (0: MOD_SLOTS_KEEP)
	int		limit;				// vr_model_slots limit <n>: a test's smaller table (0: MAX_MOD_KNOWN)
	int		mapnum;				// the map changes so far (qmodel_t::lastmap)
	int		peak;				// the most slots ever in use
	int		changes, emptied;	// the map changes that emptied some, and how many in all
	double	lastms;				// the last one's time
} mod_slots; // seat-shared: the models are every seat's

static int Mod_SlotsKeep (void)
{
	return mod_slots.keep > 0 ? mod_slots.keep : MOD_SLOTS_KEEP;
}

static int Mod_SlotsLimit (void)
{
	return mod_slots.limit > 0 ? q_min (mod_slots.limit, MAX_MOD_KNOWN) : MAX_MOD_KNOWN;
}

// No slot for `name`: this map's own models fill what the old maps' left (at least half the table). The map can't go on,
// the game can: the next map change empties the slots.
static void Mod_SlotsFull (const char *name)
{
	Host_Error ("This map needs more models than the game can hold: all %i slots are in use, none is left for %s.\n"
		"(They count its monsters, items, doors and lifts, and their parts.) Other maps still load.",
		Mod_SlotsLimit (), name);
}

int Mod_KnownUsed (void)
{
	int i, used = 0;

	for (i = 0; i < mod_numknown; i++)
		used += mod_known[i].name[0] != 0;
	return used;
}

static qboolean Mod_SlotDropped (const qmodel_t *mod)
{
	return mod->dropped;
}

// A model only its own map asks for: a brush model or a sprite (its data goes with the map anyway, Mod_ClearAll; the item
// boxes stay loaded: VR_MapModelKept), or the rubble of one of its wall textures (made again in under 0.3 ms).
static qboolean Mod_OneMapsModel (const qmodel_t *mod)
{
	if (mod->type != mod_alias)
		return !VR_MapModelKept (mod);
	return !strncmp (mod->name, "progs/vr_rubble.mdl#", 20);
}

/*
===================
Mod_DropOldModels -- the models to go marked (qmodel_t::dropped), until `keep` at most are left; how many are marked
===================
*/
static int Mod_DropOldModels (int keep)
{
	const model_view_t	*view = Mod_View ();
	int					i, oldest, used = Mod_KnownUsed (), before = used;
	qmodel_t			*mod, *owner;
	const aliashdr_t	*hdr;

	for (i = 0, mod = mod_known; i < mod_numknown; i++, mod++)
		mod->dropped = false;
	if (used <= keep)
		return 0;

	// Those of one map first and all of them: they cost the next map nothing, and the more go now the longer until the
	// next time (what keeps models' pointers is made again after each: VR_OnModelSlotsEmptied).
	for (i = 0, mod = mod_known; i < mod_numknown; i++, mod++)
	{
		if (mod->name[0] && Mod_OneMapsModel (mod))
		{
			mod->dropped = true;
			used--;
		}
	}

	// Then the alias models (monsters, their limbs and armour, guns: later maps have them too), those asked for the
	// longest ago first, all of one map's at once.
	while (used > keep)
	{
		oldest = INT_MAX;
		for (i = 0, mod = mod_known; i < mod_numknown; i++, mod++)
			if (mod->name[0] && mod->type == mod_alias && !mod->dropped)
				oldest = q_min (oldest, mod->lastmap);
		if (oldest == INT_MAX)
			break;
		for (i = 0, mod = mod_known; i < mod_numknown; i++, mod++)
		{
			if (mod->name[0] && mod->type == mod_alias && !mod->dropped && mod->lastmap == oldest)
			{
				mod->dropped = true;
				used--;
			}
		}
	}

	// A model whose skins a kept one draws with stays (Mod_SharedSkins: the textures are freed with their owner).
	for (i = 0, mod = mod_known; view && i < mod_numknown; i++, mod++)
	{
		if (!mod->name[0] || mod->dropped || mod->type != mod_alias || mod->needload)
			continue;
		hdr = (const aliashdr_t *) Cache_Check (&mod->cache);
		owner = hdr ? view->skinOwner (hdr) : NULL;
		if (owner && owner->dropped)
		{
			owner->dropped = false;
			used++;
		}
	}
	return before - used;
}

/*
===================
Mod_EmptyOldSlots -- Mod_ClearAll's end: the old maps' models let go, their slots for the next new names

VR_OnClearMemory has run: the server's and the clients' worlds are forgotten and the pool's jobs that read models
joined. What still holds a model by its pointer across maps forgets it in VR_OnModelSlotsEmptied, as at a game switch.
===================
*/
static void Mod_EmptyOldSlots (void)
{
	const model_view_t	*view = Mod_View ();
	const double		t0 = Sys_DoubleTime ();
	int					i, dropped, last = 0;
	qmodel_t			*mod;

	mod_slots.peak = q_max (mod_slots.peak, Mod_KnownUsed ());
	mod_slots.mapnum++;
	dropped = Mod_DropOldModels (Mod_SlotsKeep ());
	if (!dropped)
		return;

	if (view)
		view->releaseOwnersTextures (Mod_SlotDropped);
	for (i = 0, mod = mod_known; i < mod_numknown; i++, mod++)
	{
		if (mod->dropped)
		{
			if (mod->type == mod_alias)
			{
				if (view)
					view->releaseBuffer (mod);
				if (Cache_Check (&mod->cache))
					Cache_Free (&mod->cache, false); // (its textures: above)
			}
			VR_ModelSourcesForget (mod);
			memset (mod, 0, sizeof (*mod));
			mod->needload = true; // (an empty slot, as Mod_ResetAll's)
		}
		else if (mod->name[0])
			last = i + 1;
	}
	mod_numknown = last;
	VR_OnModelSlotsEmptied ();

	mod_slots.changes++;
	mod_slots.emptied += dropped;
	mod_slots.lastms = (Sys_DoubleTime () - t0) * 1000.0;
	Con_DPrintf ("model slots: %i emptied (%.1f ms), %i left\n", dropped, mod_slots.lastms, Mod_KnownUsed ());
}

/*
===================
Mod_Slots_f -- vr_model_slots: the slots in use; tests': "keep <n>": at most n survive a map change, "limit <n>": the
table holds n (0: the defaults)
===================
*/
static void Mod_Slots_f (void)
{
	if (Cmd_Argc () > 2 && !strcmp (Cmd_Argv (1), "keep"))
		// "trim" forces a cleanup of map-specific models without evicting the current alias models.
		mod_slots.keep = !strcmp (Cmd_Argv (2), "trim") ? q_max (1, Mod_KnownUsed () - 1) : Q_atoi (Cmd_Argv (2));
	if (Cmd_Argc () > 2 && !strcmp (Cmd_Argv (1), "limit"))
		mod_slots.limit = Q_atoi (Cmd_Argv (2));
	mod_slots.peak = q_max (mod_slots.peak, Mod_KnownUsed ());
	Con_Printf ("model slots: %i in use, peak %i of %i; %i emptied by %i map changes (the last %.1f ms; over %i)\n",
		Mod_KnownUsed (), mod_slots.peak, MAX_MOD_KNOWN, mod_slots.emptied, mod_slots.changes,
		mod_slots.lastms, Mod_SlotsKeep ());
}
