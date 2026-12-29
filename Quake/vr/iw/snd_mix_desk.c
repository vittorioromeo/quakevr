// QVR: mixedseats: the desk player's mix and the output stats.
// Moved as it was out of snd_mix.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
QVR: mixedseats phase 4: a channel into the desk mix (deskbuffer) at its desk volumes, `count` samples from paintedtime,
read where it is now and not moved on (the headset's paint below moves it): a channel at its recorded rate is at
`length - (end - paintedtime)` (its end is kept so, whether the headset's paint ran it or skipped it), one resampled
(slow motion, a pitch) at pos + frac; a loop wraps to its start, a sound past its end stops.
*/
static void SND_PaintDesk (channel_t *ch, const sfxcache_t *sc, int count, float rate, qboolean advance)
{
	const int	length = sc->length;
	const int	loop = sc->loopstart >= 0 && sc->loopstart < length ? sc->loopstart : -1;
	const int	cap = sc->width == 1 ? S_CHAN8CAP (ch) : 0x7fff;
	const int	leftvol = q_min (ch->deskleft, cap) * snd_vol / 256;
	const int	rightvol = q_min (ch->deskright, cap) * snd_vol / 256;
	double		pos = ch->resampled ? ch->pos + (double)ch->frac : (double)(length - (ch->end - paintedtime));
	int		i;

	if (pos < 0.0)
		pos = 0.0;
	for (i = 0; i < count; i++)
	{
		int	at;
		int	data;
		if (pos >= length)
		{
			if (loop < 0)
			{
				if (advance)
					ch->sfx = NULL;
				return;
			}
			pos = loop + fmod (pos - length, (double)(length - loop));
		}
		at = (int)pos;
		data = S_HeldAt (sc, at);
		deskbuffer[i].left += data * leftvol;
		deskbuffer[i].right += data * rightvol;
		pos += rate;
	}
	if (advance)
	{
		if (pos >= length)
		{
			if (loop < 0)
			{
				ch->sfx = NULL;
				return;
			}
			pos = loop + fmod (pos - length, (double)(length - loop));
		}
		if (rate != 1.f)
		{
			ch->pos = (int)pos;
			ch->frac = (float)(pos - ch->pos);
			ch->end = paintedtime + count + (int)((length - pos) / rate);
			ch->resampled = 1;
		}
		else if (ch->resampled || paintedtime + count >= ch->end)
		{
			ch->resampled = 0;
			ch->frac = 0.f;
			ch->pos = (int)pos;
			ch->end = paintedtime + count + length - ch->pos;
		}
	}
}

// QVR: the desk mix's chunk: its channels painted (before the headset's paint moves them on)
static void S_DeskPaint (int count, float rate)
{
	channel_t	*ch = snd_channels;
	int		i;
	Uint64		t0 = SDL_GetPerformanceCounter ();
	memset (deskbuffer, 0, count * sizeof (portable_samplepair_t));
	for (i = 0; i < total_channels; i++, ch++)
	{
		sfxcache_t *sc;
		qboolean advance;
		if (!ch->sfx || (!ch->deskleft && !ch->deskright))
			continue;
		if (snd_deskmode == 1 && VR_VoicechatChannel (ch)) // (shared: voice chat keeps its own path, voicemic2)
			continue;
		sc = S_LoadSound (ch->sfx);
		if (sc)
		{
			advance = (!ch->leftvol && !ch->rightvol && !VR_SndOwns (ch));
			SND_PaintDesk (ch, sc, count, rate * S_CHANPITCH (ch), advance);
		}
	}
	snd_outstats.desk += SDL_GetPerformanceCounter () - t0;
}

// QVR: a mix's level into the output stats (8.8 fixed point samples)
static void S_CountLevel (const portable_samplepair_t *buf, int count, double *sq, int *n, int *peak)
{
	int i;
	for (i = 0; i < count; i++)
	{
		const int l = abs (buf[i].left) >> 8, r = abs (buf[i].right) >> 8;
		*sq += ((double)l * l + (double)r * r) / (32768.0 * 32768.0);
		*peak = q_max (*peak, q_max (l, r));
	}
	*n += count * 2;
}

void S_OutputStats (snd_outputstats_t *out, qboolean reset)
{
	const double freq = (double)SDL_GetPerformanceFrequency ();
	S_MixJoin ();
	out->paintsec = (double)snd_outstats.paint / freq;
	out->desksec = (double)snd_outstats.desk / freq;
	out->painted = snd_outstats.painted;
	out->mainrms = snd_outstats.mainn && snd_outstats.mainsq > 0.0 ? 10.0 * log10 (snd_outstats.mainsq / snd_outstats.mainn) : -200.0;
	out->deskrms = snd_outstats.deskn && snd_outstats.desksq > 0.0 ? 10.0 * log10 (snd_outstats.desksq / snd_outstats.deskn) : -200.0;
	out->mainpeak = snd_outstats.mainpeak;
	out->deskpeak = snd_outstats.deskpeak;
	if (reset)
		memset (&snd_outstats, 0, sizeof (snd_outstats));
}
