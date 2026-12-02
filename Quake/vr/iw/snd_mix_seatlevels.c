// QVR: seatlocal: each seat's levels for its pad's rumble.
// Moved as it was out of snd_mix.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
QVR: seatlocal: the levels of what each seat hears best (channel_t's seat: its own player's sounds, and the others'
nearest it), for each controller's rumble (in_sdl.c: before, every pad rumbled with the one mix: Player 1 hurt shook
Player 2's pad). Each painted stretch's level is shared out by its channels' volumes as their seats hear them
(S_SeatShares), then eased as the whole mix's is.
*/
// seat-shared: the mix's levels, by seat (its pool thread, after S_Update)
static struct {
	float	share[MAX_SPLITSEATS]; // this stretch's part of the level each seat's channels make
	float	lo[MAX_SPLITSEATS], hi[MAX_SPLITSEATS];
} seatlevels;

// bloodseat: how loud a channel's own samples are in this stretch (0..1, their mean size, every 8th read): a channel's
// share went by its volume alone, so another seat's quiet channel (a step's tail, a hum at full volume but near silent)
// took a part of the hit player's pain in proportion, and that seat's pad rumbled with his hit.
static float S_SeatChannelLoudness (const channel_t *ch, int count)
{
	const sfxcache_t *sc = (const sfxcache_t *) Cache_Check (&ch->sfx->cache);
	int i, n, sum = 0, reads = 0;
	if (!sc || ch->pos < 0 || ch->pos >= sc->length)
		return 0.f;
	n = sc->length - ch->pos;
	if (n > count)
		n = count;
	if (sc->width == 1)
	{
		const unsigned char *d = (const unsigned char *) sc->data + ch->pos;
		for (i = 0; i < n; i += 8, reads++)
			sum += abs (d[i] < 128 ? d[i] : d[i] - 256) << 8; // (signed, as SND_PaintChannelFrom8 reads it)
	}
	else
	{
		const short *d = (const short *) sc->data + ch->pos;
		for (i = 0; i < n; i += 8, reads++)
			sum += abs (d[i]);
	}
	return reads > 0 ? (float) sum / ((float) reads * 32768.f) : 0.f;
}

static void S_SeatShares (int count)
{
	int i, s;
	float total = 0.f;
	const channel_t *ch = snd_channels;
	for (s = 0; s < MAX_SPLITSEATS; s++)
		seatlevels.share[s] = 0.f;
	if (S_SeatListeners () <= 1)
		return;
	for (i = 0; i < total_channels; i++, ch++)
	{
		float vol = (float) (ch->leftvol + ch->rightvol);
		if (!ch->sfx || vol <= 0.f)
			continue;
		vol *= S_SeatChannelLoudness (ch, count); // (what it plays now, not only how loud it may)
		if (vol <= 0.f)
			continue;
		total += vol;
		if (ch->seat >= 0 && ch->seat < MAX_SPLITSEATS)
			seatlevels.share[ch->seat] += vol;
	}
	for (s = 0; s < MAX_SPLITSEATS; s++)
		seatlevels.share[s] = total > 0.f ? seatlevels.share[s] / total : 0.f;
}

static void S_SeatLevels (float mean, int count)
{
	int s;
	const float klo = 1.f - (float) pow (1.0 - 1e-3, count), khi = 1.f - (float) pow (1.0 - 1e-2, count); // (S_UpdateLevels' ease over `count` samples)
	for (s = 0; s < MAX_SPLITSEATS; s++)
	{
		const float target = mean * seatlevels.share[s];
		seatlevels.lo[s] = LERP (seatlevels.lo[s], target, klo);
		seatlevels.hi[s] = LERP (seatlevels.hi[s], target, khi);
		if (seatlevels.lo[s] < 1e-20f)
			seatlevels.lo[s] = 0.f;
		if (seatlevels.hi[s] < 1e-20f)
			seatlevels.hi[s] = 0.f;
	}
}

void S_GetSeatFreqLevels (int seat, float *lo, float *hi)
{
	if (S_SeatListeners () <= 1)
	{
		*lo = snd_lofreqlevel;
		*hi = snd_hifreqlevel;
		return;
	}
	*lo = seat >= 0 && seat < MAX_SPLITSEATS ? seatlevels.lo[seat] : 0.f;
	*hi = seat >= 0 && seat < MAX_SPLITSEATS ? seatlevels.hi[seat] : 0.f;
}
