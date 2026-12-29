// QVR: linear-interpolated streaming music resampling with persistent fractional phase across chunks.
// Included by snd_dma.c (one translation unit). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// seat-shared: streaming music resampler phase and previous-chunk tail sample (reset on stop or underrun)
static double	s_rawfrac;
static int		s_rawprev[2];
static qboolean	s_rawhaveprev;

void S_RawClear (void)
{
	s_rawfrac = 0.0;
	s_rawprev[0] = s_rawprev[1] = 0;
	s_rawhaveprev = false;
}

static inline void S_RawReadSample (const byte *data, int idx, int width, int channels, int *outL, int *outR)
{
	if (idx < 0)
	{
		*outL = s_rawprev[0];
		*outR = s_rawprev[1];
		return;
	}
	if (width == 2)
	{
		const short *s = (const short *) data;
		if (channels == 2)
		{
			*outL = s[idx * 2];
			*outR = s[idx * 2 + 1];
		}
		else
		{
			*outL = *outR = s[idx];
		}
	}
	else
	{
		if (channels == 2)
		{
			*outL = ((int) data[idx * 2] - 128) * 256;
			*outR = ((int) data[idx * 2 + 1] - 128) * 256;
		}
		else
		{
			*outL = *outR = ((int) data[idx] - 128) * 256;
		}
	}
}

static void S_RawSamplesInterp (int samples, int rate, int width, int channels, const byte *data, float volume)
{
	int intVolume = (int) (256 * volume);
	int dst;

	if (samples <= 0 || rate <= 0 || !shm || shm->speed <= 0)
		return;

	if (s_rawend < paintedtime)
	{
		s_rawend = paintedtime;
		S_RawClear ();
	}

	if (rate == shm->speed)
	{
		int i;
		S_RawClear ();
		if (channels == 2 && width == 2)
		{
			const short *s = (const short *) data;
			for (i = 0; i < samples; i++)
			{
				dst = s_rawend & (MAX_RAW_SAMPLES - 1);
				s_rawend++;
				s_rawsamples[dst].left = s[i * 2] * intVolume;
				s_rawsamples[dst].right = s[i * 2 + 1] * intVolume;
			}
		}
		else if (channels == 1 && width == 2)
		{
			const short *s = (const short *) data;
			for (i = 0; i < samples; i++)
			{
				dst = s_rawend & (MAX_RAW_SAMPLES - 1);
				s_rawend++;
				s_rawsamples[dst].left = s[i] * intVolume;
				s_rawsamples[dst].right = s[i] * intVolume;
			}
		}
		else
		{
			for (i = 0; i < samples; i++)
			{
				int l, r;
				S_RawReadSample (data, i, width, channels, &l, &r);
				dst = s_rawend & (MAX_RAW_SAMPLES - 1);
				s_rawend++;
				s_rawsamples[dst].left = l * intVolume;
				s_rawsamples[dst].right = r * intVolume;
			}
		}
		S_RawReadSample (data, samples - 1, width, channels, &s_rawprev[0], &s_rawprev[1]);
		s_rawhaveprev = true;
		return;
	}

	{
		const double step = (double) rate / (double) shm->speed;
		double pos = s_rawfrac;
		const double limit = (double) (samples - 1);

		if (!s_rawhaveprev && pos < 0.0)
			pos = 0.0;

		while (pos <= limit)
		{
			int idx = (pos < 0.0) ? -1 : (int) pos;
			float frac = (float) (pos - idx);
			int l0, r0, l1, r1;
			int idx1 = idx + 1 < samples ? idx + 1 : samples - 1;

			S_RawReadSample (data, idx, width, channels, &l0, &r0);
			S_RawReadSample (data, idx1, width, channels, &l1, &r1);
			dst = s_rawend & (MAX_RAW_SAMPLES - 1);
			s_rawend++;
			s_rawsamples[dst].left = (int) ((l0 + (l1 - l0) * frac) * intVolume);
			s_rawsamples[dst].right = (int) ((r0 + (r1 - r0) * frac) * intVolume);
			pos += step;
		}
		S_RawReadSample (data, samples - 1, width, channels, &s_rawprev[0], &s_rawprev[1]);
		s_rawhaveprev = true;
		s_rawfrac = pos - (double) samples;
	}
}
