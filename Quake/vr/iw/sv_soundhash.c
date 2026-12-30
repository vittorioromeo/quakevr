// QVR: map-local index of server->sound_precache, shared by SV_StartSoundPitch and SV_LocalSound.
// Index zero is reserved. At most MAX_SOUNDS - 1 names occupy a table of 2 * MAX_SOUNDS slots.
static unsigned int SV_SoundSlot (const server_t *server, const char *name)
{
	unsigned int slot = COM_HashString (name) % countof(server->sound_index);
	while (server->sound_index[slot] && strcmp (server->sound_precache[server->sound_index[slot]], name))
		slot = (slot + 1) % countof(server->sound_index);
	return slot;
}

static int SV_FindSoundPrecache (server_t *server, const char *sample)
{
	int i;

	if (!sample || !sample[0])
		return 0;

	// Precache entries can also be appended after spawn, including when restoring a save.
	for (i = server->sounds_indexed + 1; i < MAX_SOUNDS && server->sound_precache[i]; ++i)
	{
		unsigned int slot = SV_SoundSlot (server, server->sound_precache[i]);
		if (!server->sound_index[slot])
			server->sound_index[slot] = (unsigned short)i;
		server->sounds_indexed = i;
	}
	return server->sound_index[SV_SoundSlot (server, sample)];
}
