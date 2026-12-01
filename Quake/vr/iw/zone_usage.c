// QVR: the hunk's and the cache's usage (vr_limits) and the models kept on the hunk (Hunk_KeepLoaded).
// Moved as it was out of zone.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
===================
Hunk_Usage, Cache_Usage -- QVR (vr_limits)
===================
*/
void Hunk_Usage (int *used, int *peak, int *blocks)
{
	*used = hunk_low_used;
	*peak = hunk_peak;
	*blocks = hunk_count;
}

void Cache_Usage (size_t *used, size_t *peak, int *entries)
{
	*used = cache_used;
	*peak = cache_peak;
	*entries = cache_count;
}

/*
===================
Hunk_KeepLoaded -- QVR

A model whose data stays on the hunk (a sprite, a brush model) was just loaded: nothing frees under it until
Hunk_ClearKeep. Quake loads them only with the map, with no temporary allocation open; Quake VR also loads them during
play (a late precache: VR_LatePrecacheModel), maybe from QuakeC called while one is open, whose free would otherwise
free the model's memory. (SV_TouchLinks, VR_TouchLinks and SV_PushMove, which ran QuakeC inside one, keep their lists on
the temporary stack now: zone.h, Temp_Alloc.)
===================
*/
void Hunk_KeepLoaded (void)
{
	hunk_keep_mark = hunk_low_used;
}

/*
===================
Hunk_ClearKeep -- QVR: the memory is cleared (Host_ClearMemory), the models with it
===================
*/
void Hunk_ClearKeep (void)
{
	hunk_keep_mark = 0;
}
