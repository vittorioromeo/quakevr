// QVR: map-local index of sv.sound_precache, shared by SV_StartSoundPitch and SV_LocalSound.
// Index zero is reserved. At most MAX_SOUNDS - 1 names occupy a table of 2 * MAX_SOUNDS slots.
static unsigned int SV_SoundSlot (const char *name)
{
	unsigned int slot = COM_HashString (name) % countof(sv.sound_index);
	while (sv.sound_index[slot] && strcmp (sv.sound_precache[sv.sound_index[slot]], name))
		slot = (slot + 1) % countof(sv.sound_index);
	return slot;
}

static int SV_FindSoundPrecache (const char *sample)
{
	int i;

	if (!sample || !sample[0])
		return 0;

	// Precache entries can also be appended after spawn, including when restoring a save.
	for (i = sv.sounds_indexed + 1; i < MAX_SOUNDS && sv.sound_precache[i]; ++i)
	{
		unsigned int slot = SV_SoundSlot (sv.sound_precache[i]);
		if (!sv.sound_index[slot])
			sv.sound_index[slot] = (unsigned short)i;
		sv.sounds_indexed = i;
	}
	return sv.sound_index[SV_SoundSlot (sample)];
}
