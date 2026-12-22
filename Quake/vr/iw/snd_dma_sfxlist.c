// QVR: the known sounds pinned, counted and forgotten.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: a sound some code may hold the pointer of (S_PrecacheSound's: the engine's, the VR code's): never forgotten. The
// rest (the maps' precache lists, play, svc_localsound: S_PrecacheGameSound) are forgotten at a game switch
// (S_ForgetGameSounds), so a long session of many mods never fills the list.
static qboolean	sfx_pinned[MAX_SFX];
// QVR: the known sounds by their names' hashes (S_FindName compared every name for every sound asked for by name): the
// slots of a hash in a chain. The table holds it itself: slot h has the head of hash h's chain (sfx_t hashhead) beside its
// own sound's link (hashnext). A slot with an empty name (a forgotten sound's) is in no chain. The main thread's alone, as
// the names (S_FindName, S_ForgetGameSounds).
static unsigned S_SfxHash (const char *name)
{
	unsigned h = 2166136261u;
	for (; *name; name++)
		h = (h ^ (unsigned char) *name) * 16777619u;
	return h % MAX_SFX; // (a power of two)
}
// QVR: the slot of the sound named (a name is in one slot at most), or -1
static int S_SfxSlot (const char *name)
{
	int i;
	if (!known_sfx)
		return -1; // (no sound: S_Init)
	for (i = known_sfx[S_SfxHash (name)].hashhead - 1; i >= 0; i = known_sfx[i].hashnext - 1)
	{
		if (!strcmp (known_sfx[i].name, name))
			return i;
	}
	return -1;
}
// QVR: a slot for a new sound: the first forgotten one, else the next unused one (-1: the table is full)
static int S_SfxTakeSlot (void)
{
	int i;
	for (i = 0; i < num_sfx; i++)
	{
		if (!known_sfx[i].name[0])
			return i;
	}
	return num_sfx < MAX_SFX ? num_sfx++ : -1;
}
// QVR: slot i has its name now: into its chain
static void S_SfxLink (int i)
{
	sfx_t	*head;
	if (!known_sfx[i].name[0])
		return;
	head = &known_sfx[S_SfxHash (known_sfx[i].name)];
	known_sfx[i].hashnext = head->hashhead;
	head->hashhead = (short) (i + 1);
}
// QVR: the chains made again (S_ForgetGameSounds emptied slots)
static void S_SfxRelink (void)
{
	int i;
	for (i = 0; i < MAX_SFX; i++)
		known_sfx[i].hashhead = known_sfx[i].hashnext = 0;
	for (i = 0; i < num_sfx; i++)
		S_SfxLink (i);
}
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
// QVR: vr_snd_bench: the sounds in the cache now, the bytes of their samples as their files have them and of their band-limited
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
		*heldBytes += S_SfxHeldBytes (sc);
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
