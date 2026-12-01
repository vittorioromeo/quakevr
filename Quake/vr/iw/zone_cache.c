// QVR: the cache's entry list and Hunk_MoveToCache (archive/ROUND25.md, "nohunk").
// Moved as it was out of zone.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

static void Cache_Link (memblock_t *b)
{
	if (!cache_head.cnext)
		cache_head.cnext = cache_head.cprev = &cache_head;
	b->cnext = cache_head.cnext;
	b->cprev = &cache_head;
	cache_head.cnext->cprev = b;
	cache_head.cnext = b;
	cache_used += (size_t) b->total;
	cache_count++;
	if (cache_used > cache_peak)
		cache_peak = cache_used;
}

/*
===================
Hunk_MoveToCache -- QVR (archive/ROUND25.md, "nohunk")

What the loaders did as "Cache_Alloc (c, Hunk_LowMark () - start); memcpy (c->data, data, ...); Hunk_FreeToLowMark
(start)", without the copy: every hunk block pushed since `start` goes to the cache entry, `data` (one of those blocks,
the model's header) its data. The blocks stay where they are, so the offsets between them stay valid.
===================
*/
void *Hunk_MoveToCache (int start, cache_user_t *c, void *data, const char *name)
{
	memblock_t	*owner = NULL, *owned = NULL, *b, *next;
	int			total = 0;

	Zone_CheckThread ();
	if (c->data)
		Sys_Error ("Hunk_MoveToCache: already allocated");
	if (start < 0 || start > hunk_low_used)
		Sys_Error ("Hunk_MoveToCache: bad mark %i", start);
	for (b = hunk_top; b && b->mark >= start; b = b->hprev)
		if (MEMDATA (b) == data)
			owner = b;
	if (!owner)
		Sys_Error ("Hunk_MoveToCache: %s's data is not a hunk block above the mark", name);
	if (start < hunk_keep_mark && hunk_keep_mark <= hunk_low_used)
	{
		Con_DPrintf ("Hunk_MoveToCache: %s took a model kept on the hunk with it\n", name);
		hunk_keep_mark = start;
	}

	for (b = hunk_top; b && b->mark >= start; b = next)
	{
		next = b->hprev;
		Mem_CheckBlock (b, HUNK_SENTINEL, "Hunk_MoveToCache");
		VR_TracyFree (MEMDATA (b));
		total += b->size;
		hunk_count--;
		if (b != owner)
		{
			b->hprev = owned;
			owned = b;
		}
	}
	hunk_top = b;
	hunk_low_used = start;

	// the owner becomes a cache block (its tail rewritten with the cache's sentinel)
	owner->hprev = NULL;
	owner->owned = owned;
	owner->user = c;
	owner->total = total;
	owner->sentinel = CACHE_SENTINEL;
#ifndef NDEBUG
	{
		const int s = CACHE_SENTINEL;
		memcpy ((byte *) owner + owner->size - MEM_TAIL, &s, sizeof (s));
	}
#endif
	q_strlcpy (owner->name, name, MEMNAME_LEN);
	Cache_Link (owner);
	c->data = data;
	VR_TracyAlloc (data, (unsigned long long) total, 2, 0);
	return data;
}
