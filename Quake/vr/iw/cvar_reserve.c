// QVR: no fixed cvar count: the list and the hash map grow, sorted lazily (Cvar_Reserve, Cvar_EnsureSorted).
// Moved as it was out of cvar.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
============
Cvar_Reserve -- QVR

Room for one more cvar: the list grows, and the hash map stays at most half full.
============
*/
static void Cvar_Reserve (void)
{
	int i;

	if (cvar_count == cvar_capacity)
	{
		int newcap = cvar_capacity ? cvar_capacity * 2 : 16384;
		cvar_t **newlist = (cvar_t **) VR_HeapRealloc (cvar_list, newcap * sizeof (*newlist));
		if (!newlist)
			Sys_Error ("Cvar_RegisterVariable: out of memory for %d cvars", newcap);
		cvar_list = newlist;
		cvar_capacity = newcap;
	}

	if ((size_t) (cvar_count + 1) * 2 > cvar_hash_capacity)
	{
		size_t newcap = cvar_hash_capacity ? cvar_hash_capacity * 2 : 32768;
		VR_HeapFree (cvar_hashmap);
		cvar_hashmap = (cvar_t **) VR_HeapCalloc (newcap, sizeof (*cvar_hashmap));
		if (!cvar_hashmap)
			Sys_Error ("Cvar_RegisterVariable: out of memory for the hash map (%d cvars)", cvar_count + 1);
		cvar_hash_capacity = newcap;
		for (i = 0; i < cvar_count; i++)
			Cvar_AddToHashMap (cvar_list[i]);
	}
}

static int Cvar_CompareNames (const void *a, const void *b)
{
	return strcmp ((*(cvar_t *const *) a)->name, (*(cvar_t *const *) b)->name);
}

/*
============
Cvar_EnsureSorted -- QVR

The list in name order, and each cvar's next the following one.
============
*/
static void Cvar_EnsureSorted (void)
{
	int i;

	if (cvar_sorted)
		return;
	qsort (cvar_list, cvar_count, sizeof (cvar_list[0]), Cvar_CompareNames);
	for (i = 0; i < cvar_count; i++)
		cvar_list[i]->next = i + 1 < cvar_count ? cvar_list[i + 1] : NULL;
	cvar_sorted = true;
}
