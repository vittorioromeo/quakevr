// QVR: S_CarrySound, a local sound that a level change doesn't stop.
// Included by snd_dma.c (one translation unit: its statics). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// Like S_LocalSound, but heard whole while a map loads: the device's callback plays it (snd_sdl_carry.c), not a channel.
// Its volume is the effects' as it starts.
void S_CarrySound (const char *name)
{
	const sfxcache_t	*sc;
	sfx_t				*sfx;
	short				*data;
	float				scale;
	int					i;

	if (!sound_started || nosound.value || snd_blocked > 0 || !shm)
		return;
	S_MixJoin ();
	sfx = S_PrecacheGameSound (name);
	sc = sfx ? S_LoadSound (sfx) : NULL;
	if (!sc)
	{
		Con_Printf ("S_CarrySound: can't cache %s\n", name);
		return;
	}
	if (sc->length < 1)
		return;

	scale = CLAMP (0.f, sfxvolume.value, 1.f) * (sc->step ? S_FULLBAND_SCALE : 1);
	data = (short *) VR_HeapMalloc (sc->length * sizeof (short));
	if (sc->step)
		VR_SndFullRun (sc, 0, sc->length, data);
	else
		S_HeldRun (sc, 0, sc->length, data);
	for (i = 0; i < sc->length; i++)
	{
		const float v = scale * data[i];
		data[i] = (short) CLAMP (-32768.f, v, 32767.f);
	}
	if (!SNDDMA_Carry (data, sc->length))
		S_LocalSound (name);
}
