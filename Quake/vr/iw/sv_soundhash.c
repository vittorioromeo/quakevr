// QVR: O(1) open-addressed hash table over sv.sound_precache[1..MAX_SOUNDS-1] (included by sv_main.c).
// Avoids linear strcmp scans on every SV_StartSound2 / SV_LocalSound call during heavy combat.

#define SV_SOUNDHASH_SIZE 2048
#define SV_SOUNDHASH_MASK (SV_SOUNDHASH_SIZE - 1)

typedef struct
{
	const char	*name;
	int			index;
} sv_soundhash_slot_t;

static sv_soundhash_slot_t	sv_soundhash[SV_SOUNDHASH_SIZE];
static const qmodel_t		*sv_soundhash_world;
static int					sv_soundhash_count;

static unsigned int SV_SoundHashStr (const char *s)
{
	unsigned int h = 2166136261u;
	while (*s)
	{
		h ^= (unsigned char)*s++;
		h *= 16777619u;
	}
	return h;
}

static void SV_SoundHashSync (void)
{
	if (sv_soundhash_world != sv.worldmodel ||
		(sv_soundhash_count > 1 && !sv.sound_precache[1]) ||
		sv_soundhash_count < 1)
	{
		memset (sv_soundhash, 0, sizeof(sv_soundhash));
		sv_soundhash_world = sv.worldmodel;
		sv_soundhash_count = 1;
	}

	while (sv_soundhash_count < MAX_SOUNDS && sv.sound_precache[sv_soundhash_count])
	{
		const char *name = sv.sound_precache[sv_soundhash_count];
		unsigned int slot = SV_SoundHashStr (name) & SV_SOUNDHASH_MASK;
		while (sv_soundhash[slot].name)
		{
			if (!strcmp (sv_soundhash[slot].name, name))
				break;
			slot = (slot + 1) & SV_SOUNDHASH_MASK;
		}
		if (!sv_soundhash[slot].name)
		{
			sv_soundhash[slot].name = name;
			sv_soundhash[slot].index = sv_soundhash_count;
		}
		sv_soundhash_count++;
	}
}

static int SV_FindSoundPrecache (const char *sample)
{
	unsigned int slot;

	if (!sample || !sample[0])
		return 0;

	SV_SoundHashSync ();

	slot = SV_SoundHashStr (sample) & SV_SOUNDHASH_MASK;
	while (sv_soundhash[slot].name)
	{
		if (!strcmp (sv_soundhash[slot].name, sample))
			return sv_soundhash[slot].index;
		slot = (slot + 1) & SV_SOUNDHASH_MASK;
	}
	return 0;
}
