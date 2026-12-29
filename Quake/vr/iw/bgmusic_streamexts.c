// QVR: the music files outside the search path (owned installs).
// Moved as it was out of bgmusic.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/* QVR: the extensions the streaming handlers play (none with external music off) */
static int BGM_StreamerExts (const char **exts, unsigned int *types)
{
	int numexts = 0;
	music_handler_t *handler;

	if (!music_handlers || no_extmusic || !bgm_extmusic.value)
		return 0;
	for (handler = music_handlers; handler; handler = handler->next)
	{
		if (handler->is_available <= 0 || handler->player != BGM_STREAMER || !CDRIPTYPE (handler->type))
			continue;
		exts[numexts] = handler->ext;
		types[numexts] = handler->type;
		numexts++;
	}
	return numexts;
}

/* QVR: whether BGM_PlayCDtrack would find the track (target_vr_music's
 * campaign tracks: a map switches to one only when the player has it) */
static qboolean BGM_TrackAvailable (int track)
{
	const char *exts[countof(wanted_handlers)];
	unsigned int types[countof(wanted_handlers)];
	vr_musicfile_t file;
	int numexts = BGM_StreamerExts (exts, types);

	return numexts > 0 && VR_FindMusicTrack (track, exts, numexts, &file);
}

static int BGM_TrackAvailableHook (int track)
{
	return BGM_TrackAvailable (track) ? 1 : 0;
}
