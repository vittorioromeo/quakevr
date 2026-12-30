// QVR: splitscreen: the ambient sounds and water at each seat's leaf.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: splitscreen: an ambient channel's level at the listener's leaf; seats in tiles: the loudest seat's leaf's
static int S_SeatsAmbient (mleaf_t *l, mleaf_t *const *leaves, int ambient_channel, int *water)
{
	int i, level = snd_seatlisteners > 0 ? -1 : l->ambient_sound_level[ambient_channel];
	*water = 0;
	for (i = 0; i < snd_seatlisteners; i++)
	{
		mleaf_t *sl = leaves[i];
		if (sl && sl->ambient_sound_level[ambient_channel] > level)
		{
			level = sl->ambient_sound_level[ambient_channel];
			*water = snd_seatwater[i]; // (phase 8: muffled as that seat hears it)
		}
	}
	return level;
}

// QVR: splitscreen phase 8: each listener under water or not (seats in tiles; 0: none)
static void S_SeatsWater (qmodel_t *world, mleaf_t **leaves)
{
	int i;
	for (i = 0; i < snd_seatlisteners; i++)
	{
		mleaf_t *sl = Mod_PointInLeaf (snd_seatorg[i], world);
		leaves[i] = sl;
		snd_seatwater[i] = (sl && S_UnderwaterIntensityForContents (sl->contents) > 0.f) ||
			(cl.forceunderwater && snd_seatent[i] == cl.viewentity);
	}
}

int S_SeatWater (int listener)
{
	return listener >= 0 && listener < snd_seatlisteners ? snd_seatwater[listener] : 0;
}

int S_SeatsUnderwater (void)
{
	int i;
	for (i = 0; snd_seatlisteners > 1 && i < snd_seatlisteners; i++)
	{
		if (snd_seatwater[i])
			return 1;
	}
	return 0;
}
