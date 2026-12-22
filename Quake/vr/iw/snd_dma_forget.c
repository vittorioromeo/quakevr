// QVR: a game switch forgets the old game's sounds.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: whether a channel plays it
static qboolean S_SfxOnChannel (const sfx_t *sfx)
{
	int i;
	for (i = 0; i < MAX_CHANNELS; i++)
	{
		if (snd_channels[i].sfx == sfx)
			return true;
	}
	return false;
}

/*
==================
S_ForgetGameSounds

QVR: a game switch (COM_SwitchGameInternal, the client disconnected, the cache flushed): the sounds no code holds
(S_PrecacheGameSound's: the old game's maps', play's) forgotten, their slots free for the next game's. After vkQuake
5e58858c, which frees the oldest half of a full list and moves the rest down; here no slot moves, so the pointers the
engine and the VR code hold (S_PrecacheSound's, pinned) stay valid. Returns how many were forgotten.
==================
*/
int S_ForgetGameSounds (void)
{
	int		i, j;
	int		forgotten = 0;
	sfx_t	*sfx;

	if (!known_sfx)
		return 0;
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first

	for (i = 0; i < num_sfx; i++)
	{
		sfx = &known_sfx[i];
		if (!sfx->name[0] || sfx_pinned[i])
			continue;
		if (S_SfxOnChannel (sfx) || VR_SndHoldsSfx (sfx))
			continue; // (still sounding: kept)
		for (j = 0; j < MAX_SOUNDS; j++)
		{
			if (cl.sound_precache[j] == sfx)
				cl.sound_precache[j] = NULL;
		}
		if (sfx->cache.data)
			Cache_Free (&sfx->cache, false);
		memset (sfx, 0, sizeof (*sfx));
		forgotten++;
	}
	while (num_sfx > 0 && !known_sfx[num_sfx - 1].name[0])
		num_sfx--;
	S_SfxRelink ();

	return forgotten;
}
