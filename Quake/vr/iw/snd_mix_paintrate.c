// QVR: slow motion and full-band painting.
// Moved as it was out of snd_mix.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
QVR: slow motion (vr_timescale_sound): paints the channel from output sample `start` to `end`, reading its sound at
`rate` of its samples per output sample (slower and lower under 1), linearly interpolated (from `full`, the band-limited
copy, when not NULL: vr_snd_fullband 2); loops as the others do. Its
end is kept in output samples at that rate (the channel's life, S_StartSound's choice of a channel to reuse).
*/
static void SND_PaintChannelRate (channel_t *ch, sfxcache_t *sc, int start, int end, float rate, const short *full)
{
	const int	length = sc->length;
	const int	loop = sc->loopstart >= 0 && sc->loopstart < length ? sc->loopstart : -1;
	const int	leftvol = ch->leftvol * snd_vol / 256;
	const int	rightvol = ch->rightvol * snd_vol / 256;
	double		pos = ch->pos + (double)ch->frac;
	int		i;

	for (i = start; i < end; i++)
	{
		int	i0, i1;
		float	f, s0, s1, data;

		if (pos >= length)
		{
			if (loop < 0)
			{
				ch->sfx = NULL;
				return;
			}
			pos = loop + fmod (pos - length, (double)(length - loop));
		}
		i0 = (int)pos;
		i1 = i0 + 1 < length ? i0 + 1 : (loop >= 0 ? loop : i0);
		f = (float)(pos - i0);
		if (full) // (windowed sinc: linearly, its highs' images would be heard without the 11 kHz lowpass)
		{
			s0 = s1 = VR_SndFullBandAt (full, length, loop, pos) * S_FULLBAND_SCALE;
		}
		else if (sc->width == 1) // 8-bit samples as 16-bit ones (the scale table's * 256)
		{
			s0 = (float)((signed char)sc->data[i0] * 256);
			s1 = (float)((signed char)sc->data[i1] * 256);
		}
		else
		{
			s0 = (float)((signed short *)sc->data)[i0];
			s1 = (float)((signed short *)sc->data)[i1];
		}
		data = s0 + (s1 - s0) * f;
		paintbuffer[i - paintedtime].left += (int)(data * leftvol);
		paintbuffer[i - paintedtime].right += (int)(data * rightvol);
		pos += rate;
	}

	ch->pos = (int)pos;
	ch->frac = (float)(pos - ch->pos);
	ch->end = end + (int)((length - pos) / rate);
	ch->resampled = 1;
}

/*
QVR: vr_snd_fullband 2: paints the channel from its sound's band-limited copy (S_FullBandData; 16-bit, the 8-bit
sounds' samples * 256 as the scale table's), at SND_PaintChannelFrom8/16's volumes.
*/
static void SND_PaintChannelFull (channel_t *ch, sfxcache_t *sc, int count, int paintbufferstart)
{
	const short	*sfx = S_FullBandData (sc) + ch->pos;
	const int	cap = sc->width == 1 ? S_CHAN8CAP (ch) : 0x7fff; // (QVR: SND_LOUD's past it; soundmix: its gain)
	const int	leftvol = q_min (ch->leftvol, cap) * snd_vol / 256 * S_FULLBAND_SCALE;
	const int	rightvol = q_min (ch->rightvol, cap) * snd_vol / 256 * S_FULLBAND_SCALE;
	int		i;

	for (i = 0; i < count; i++)
	{
		paintbuffer[paintbufferstart + i].left += sfx[i] * leftvol;
		paintbuffer[paintbufferstart + i].right += sfx[i] * rightvol;
	}
	ch->pos += count;
}
