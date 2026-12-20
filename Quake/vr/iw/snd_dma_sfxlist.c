// QVR: the known sounds pinned, counted and forgotten.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: a sound some code may hold the pointer of (S_PrecacheSound's: the engine's, the VR code's): never forgotten. The
// rest (the maps' precache lists, play, svc_localsound: S_PrecacheGameSound) are forgotten at a game switch
// (S_ForgetGameSounds), so a long session of many mods never fills the list.
static qboolean	sfx_pinned[MAX_SFX];
// QVR: the sample counter's wraps (GetSoundtime), and how many S_Update has told of
static int	snd_wraps;
static int	snd_wraps_told;
int S_SoundTimeWraps (void) { return snd_wraps; }
int S_KnownSfxCount (void) // QVR (vr_limits): the sounds known now
{
	int i, count = 0;
	for (i = 0; i < num_sfx; i++)
		count += known_sfx[i].name[0] != 0;
	return count;
}
// QVR: vr_snd_bench: the sounds in the cache now, the bytes of their samples as Quake mixes them and of their band-limited
// copies (vr_snd_fullband)
void S_SfxMemory (int *loaded, int *heldBytes, int *fullBytes)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	int i;
	*loaded = *heldBytes = *fullBytes = 0;
	for (i = 0; i < num_sfx; i++)
	{
		const sfxcache_t *sc = (const sfxcache_t *) Cache_Check (&known_sfx[i].cache);
		if (!sc)
			continue;
		(*loaded)++;
		*heldBytes += sc->length * sc->width;
		*fullBytes += sc->fullband ? sc->length * 2 : 0;
	}
}
int S_KnownSfxMax (void) { return MAX_SFX; }
// QVR: soundmix: the known sounds' slots in turn (a forgotten one's name empty), for the Sound Mixer's check and examples
int S_KnownSfxSlots (void) { return num_sfx; }
sfx_t *S_KnownSfxAt (int i) { return i >= 0 && i < num_sfx ? &known_sfx[i] : NULL; }

// QVR: the samples of the sounds `match` names freed (the pool's mix joined first): each loads again as it next plays,
// a playing one at the next S_Update (vr_voice: the player's voice made again at its new settings)
void S_FlushSfxNamed (qboolean (*match) (const char *name))
{
	int i;
	if (!known_sfx)
		return;
	S_MixJoin ();
	for (i = 0; i < num_sfx; i++)
	{
		if (known_sfx[i].cache.data && known_sfx[i].name[0] && match (known_sfx[i].name))
			Cache_Free (&known_sfx[i].cache, false);
	}
}
