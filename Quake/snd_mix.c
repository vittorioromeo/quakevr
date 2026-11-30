/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2010-2011 O. Sezer <sezero@users.sourceforge.net>
Copyright (C) 2010-2014 QuakeSpasm developers

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/
// snd_mix.c -- portable code to mix sounds for snd_dma.c

#include "q_defs.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "q_sound.h"
#include "client.h"
#include "host.h"
#include "vr/vr_alloccount.h"
#include "SDL_stdinc.h"
#include "SDL_timer.h"
#include "vr/vr_api_host.h"
#include "vr/vr_api_content.h"
#include "cvar_type.h"

#define	PAINTBUFFER_SIZE	2048
static portable_samplepair_t paintbuffer[PAINTBUFFER_SIZE];
// seat-shared: the mix's (one mix): QVR voice chat's channels painted apart (voicemic2), the mix kept aside meanwhile
static portable_samplepair_t voicebuffer[PAINTBUFFER_SIZE];
// seat-shared: (as above)
static portable_samplepair_t mainsave[PAINTBUFFER_SIZE];
static int		snd_scaletable[32][256];
static int		*snd_p, snd_linear_count;
static short	*snd_out;

static int		snd_vol;

// QVR: mixedseats phase 4: the desk player's mix (snd_deskmode; its channels' deskleft and deskright): painted for each
// chunk before the headset's (reading each sound where the channel is now, never moving it on), then added to the paint
// buffer (shared) or sent to his own output with the music (VR_DeskAudioOut)
// seat-shared: the mix's
static portable_samplepair_t deskbuffer[PAINTBUFFER_SIZE];
// QVR: the outputs' levels and the mix's cost (S_OutputStats)
// seat-shared: the mix's
static struct
{
	Uint64	paint, desk;	// performance counter ticks
	int		painted;
	double	mainsq, desksq;	// sums of squared samples (full scale 1)
	int		mainn, deskn;
	int		mainpeak, deskpeak;
} snd_outstats;

static float	snd_lofreqlevel;
static float	snd_hifreqlevel;

static void Snd_WriteLinearBlastStereo16 (void)
{
	int		i;
	int		val;

	for (i = 0; i < snd_linear_count; i += 2)
	{
		val = snd_p[i] / 256;
		if (val > 0x7fff)
			snd_out[i] = 0x7fff;
		else if (val < (short)0x8000)
			snd_out[i] = (short)0x8000;
		else
			snd_out[i] = val;

		val = snd_p[i+1] / 256;
		if (val > 0x7fff)
			snd_out[i+1] = 0x7fff;
		else if (val < (short)0x8000)
			snd_out[i+1] = (short)0x8000;
		else
			snd_out[i+1] = val;
	}
}

static void S_TransferStereo16 (int endtime)
{
	int		lpos;
	int		lpaintedtime;

	snd_p = (int *) paintbuffer;
	lpaintedtime = paintedtime;

	while (lpaintedtime < endtime)
	{
	// handle recirculating buffer issues
		lpos = lpaintedtime & ((shm->samples >> 1) - 1);

		snd_out = (short *)shm->buffer + (lpos << 1);

		snd_linear_count = (shm->samples >> 1) - lpos;
		if (lpaintedtime + snd_linear_count > endtime)
			snd_linear_count = endtime - lpaintedtime;

		snd_linear_count <<= 1;

	// write a linear blast of samples
		Snd_WriteLinearBlastStereo16 ();

		snd_p += snd_linear_count;
		lpaintedtime += (snd_linear_count >> 1);
	}
}

static void S_TransferPaintBuffer (int endtime)
{
	int	out_idx, out_mask;
	int	count, step, val;
	int	*p;

	if (shm->samplebits == 16 && shm->channels == 2)
	{
		S_TransferStereo16 (endtime);
		return;
	}

	p = (int *) paintbuffer;
	count = (endtime - paintedtime) * shm->channels;
	out_mask = shm->samples - 1;
	out_idx = paintedtime * shm->channels & out_mask;
	step = 3 - shm->channels;

	if (shm->samplebits == 16)
	{
		short *out = (short *)shm->buffer;
		while (count--)
		{
			val = *p / 256;
			p+= step;
			if (val > 0x7fff)
				val = 0x7fff;
			else if (val < (short)0x8000)
				val = (short)0x8000;
			out[out_idx] = val;
			out_idx = (out_idx + 1) & out_mask;
		}
	}
	else if (shm->samplebits == 8 && !shm->signed8)
	{
		unsigned char *out = shm->buffer;
		while (count--)
		{
			val = *p / 256;
			p+= step;
			if (val > 0x7fff)
				val = 0x7fff;
			else if (val < (short)0x8000)
				val = (short)0x8000;
			out[out_idx] = (val / 256) + 128;
			out_idx = (out_idx + 1) & out_mask;
		}
	}
	else if (shm->samplebits == 8)	/* S8 format, e.g. with Amiga AHI */
	{
		signed char *out = (signed char *) shm->buffer;
		while (count--)
		{
			val = *p / 256;
			p+= step;
			if (val > 0x7fff)
				val = 0x7fff;
			else if (val < (short)0x8000)
				val = (short)0x8000;
			out[out_idx] = (val / 256);
			out_idx = (out_idx + 1) & out_mask;
		}
	}
}

/*
==============
S_TransferTest

QVR: the output stage on its own (vr_snd_outtest, vr/vr_audiotest_out.cpp): n stereo frames of paint (the paint
buffer's scale: a 16-bit sample times 256) through S_TransferPaintBuffer into fmt's buffer, as the mix writes them to
the device in fmt's format and channels (fmt->samples a power of two, at least n * channels). The pool's mix is
joined first and the device's callback locked out while shm is fmt; the live buffer and the mix's time untouched.
==============
*/
void S_TransferTest (dma_t *fmt, const portable_samplepair_t *paint, int n)
{
	volatile dma_t	*live = shm;
	int		livetime = paintedtime;

	S_MixJoin ();
	if (n > PAINTBUFFER_SIZE)
		n = PAINTBUFFER_SIZE;
	memcpy (paintbuffer, paint, n * sizeof (*paint));
	if (live)
		SNDDMA_LockBuffer ();
	shm = fmt;
	paintedtime = 0;
	S_TransferPaintBuffer (n);
	shm = live;
	paintedtime = livetime;
	if (live)
		SNDDMA_Submit ();
}

/*
==============
S_MakeBlackmanWindowKernel

Makes a lowpass filter kernel, from equation 16-4 in
"The Scientist and Engineer's Guide to Digital Signal Processing"

M is the kernel size (not counting the center point), must be even
kernel has room for M+1 floats
f_c is the filter cutoff frequency, as a fraction of the samplerate
==============
*/
static void S_MakeBlackmanWindowKernel(float *kernel, int M, float f_c)
{
	int i;
	for (i = 0; i <= M; i++)
	{
		if (i == M/2)
		{
			kernel[i] = 2 * M_PI * f_c;
		}
		else
		{
			kernel[i] = ( sin(2 * M_PI * f_c * (i - M/2.0)) / (i - (M/2.0)) )
				* (0.42 - 0.5*cos(2 * M_PI * i / (double)M)
				   + 0.08*cos(4 * M_PI * i / (double)M) );
		}
	}

// normalize the kernel so all of the values sum to 1
	{
		float sum = 0;
		for (i = 0; i <= M; i++)
		{
			sum += kernel[i];
		}

		for (i = 0; i <= M; i++)
		{
			kernel[i] /= sum;
		}
	}
}

typedef struct {
	float *memory;  // kernelsize floats
	float *kernel;  // kernelsize floats
	int kernelsize; // M+1, rounded up to be a multiple of 16
	int M;			// M value used to make kernel, even
	int parity;		// 0-3
	float f_c;		// cutoff frequency, [0..1], fraction of sample rate
} filter_t;

static void S_UpdateFilter(filter_t *filter, int M, float f_c)
{
	if (filter->f_c != f_c || filter->M != M)
	{
		if (filter->memory != NULL) VR_HeapFree(filter->memory);
		if (filter->kernel != NULL) VR_HeapFree(filter->kernel);

		filter->M = M;
		filter->f_c = f_c;

		filter->parity = 0;
	// M + 1 rounded up to the next multiple of 16
		filter->kernelsize = (M + 1) + 16 - ((M + 1) % 16);
		filter->memory = (float *) VR_HeapCalloc(filter->kernelsize, sizeof(float));
		filter->kernel = (float *) VR_HeapCalloc(filter->kernelsize, sizeof(float));

		if (!filter->memory || !filter->kernel)
			Sys_Error ("S_UpdateFilter: out of memory (%" SDL_PRIu64 " bytes)", (uint64_t)(filter->kernelsize * sizeof (float)));

		S_MakeBlackmanWindowKernel(filter->kernel, M, f_c);
	}
}

/*
==============
S_ApplyFilter

Lowpass-filter the given buffer containing 44100Hz audio.

As an optimization, it decimates the audio to 11025Hz (setting every sample
position that's not a multiple of 4 to 0), then convoluting with the filter
kernel is 4x faster, because we can skip 3/4 of the input samples that are
known to be 0 and skip 3/4 of the filter kernel.
==============
*/
static float	*s_filterinput; // QVR: S_ApplyFilter's input (was the hunk's), grown as needed
static size_t	s_filterinputsize;

static void S_ApplyFilter(filter_t *filter, int *data, int stride, int count)
{
	int i, j;
	size_t inputsize;
	float *input;
	const int kernelsize = filter->kernelsize;
	const float *kernel = filter->kernel;
	int parity;

	// QVR: a heap buffer kept between calls, not the hunk's top: the mix may run on the thread pool (S_MixKick), and the
	// hunk is the main thread's
	inputsize = sizeof(float) * (filter->kernelsize + count);
	if (inputsize > s_filterinputsize)
	{
		s_filterinput = (float *) VR_HeapRealloc (s_filterinput, inputsize);
		s_filterinputsize = inputsize;
	}
	input = s_filterinput;

// set up the input buffer
// memory holds the previous filter->kernelsize samples of input.
	memcpy(input, filter->memory, filter->kernelsize * sizeof(float));

	for (i=0; i<count; i++)
	{
		input[filter->kernelsize+i] = data[i * stride] / (32768.0 * 256.0);
	}

// copy out the last filter->kernelsize samples to 'memory' for next time
	memcpy(filter->memory, input + count, filter->kernelsize * sizeof(float));

// apply the filter
	parity = filter->parity;

	for (i=0; i<count; i++)
	{
		const float *input_plus_i = input + i;
		float val[4] = {0, 0, 0, 0};

		for (j = (4 - parity) % 4; j < kernelsize; j+=16)
		{
			val[0] += kernel[j] * input_plus_i[j];
			val[1] += kernel[j+4] * input_plus_i[j+4];
			val[2] += kernel[j+8] * input_plus_i[j+8];
			val[3] += kernel[j+12] * input_plus_i[j+12];
		}

	// 4.0 factor is to increase volume by 12 dB; this is to make up the
	// volume drop caused by the zero-filling this filter does.
		data[i * stride] = (val[0] + val[1] + val[2] + val[3])
			* (32768.0 * 256.0 * 4.0);

		parity = (parity + 1) % 4;
	}

	filter->parity = parity;
}

/*
==============
S_LowpassFilter

lowpass filters 24-bit integer samples in 'data' (stored in 32-bit ints).
assumes 44100Hz sample rate, and lowpasses at around 5kHz
memory should be a zero-filled filter_t struct
==============
*/
static void S_LowpassFilter(int *data, int stride, int count,
							filter_t *memory)
{
	int M;
	float bw, f_c;

	switch ((int)snd_filterquality.value)
	{
	case 1:
		M = 126; bw = 0.900; break;
	case 2:
		M = 150; bw = 0.915; break;
	case 3:
		M = 174; bw = 0.930; break;
	case 4:
		M = 198; bw = 0.945; break;
	case 5:
	default:
		M = 222; bw = 0.960; break;
	}

	f_c = (bw * 11025 / 2.0) / 44100.0;

	S_UpdateFilter(memory, M, f_c);
	S_ApplyFilter(memory, data, stride, count);
}

/*
===============================================================================

UNDERWATER EFFECT

===============================================================================
*/

static struct {
	float	intensity;
	float	alpha;
	float	accum[2];
} underwater = {0.f, 1.f, {0.f, 0.f}};

extern cvar_t snd_waterfx;

void S_SetUnderwaterIntensity (float target)
{
	target *= CLAMP (0.f, snd_waterfx.value, 2.f);
	if (underwater.intensity < target)
	{
		underwater.intensity += host_frametime * 4.f;
		underwater.intensity = q_min (underwater.intensity, target);
	}
	else if (underwater.intensity > target)
	{
		underwater.intensity -= host_frametime * 4.f;
		underwater.intensity = q_max (underwater.intensity, target);
	}
	underwater.alpha = exp (-underwater.intensity * log (12.f));
}

static void S_UnderwaterFilter (int endtime)
{
	int i;
	if (!underwater.intensity)
	{
		if (endtime > 0)
		{
			underwater.accum[0] = paintbuffer[endtime-1].left;
			underwater.accum[1] = paintbuffer[endtime-1].right;
		}
		return;
	}
	for (i = 0; i < endtime; i++)
	{
		underwater.accum[0] += underwater.alpha * (paintbuffer[i].left  - underwater.accum[0]);
		underwater.accum[1] += underwater.alpha * (paintbuffer[i].right - underwater.accum[1]);
		paintbuffer[i].left  = (int) underwater.accum[0];
		paintbuffer[i].right = (int) underwater.accum[1];
	}
}

/*
QVR: the 11 kHz lowpass on a buffer of the tests' (vr/vr_audiotest.cpp: the voices through it), with its own memories
(side 0 or 1; `reset`: cleared first).
*/
void S_LowpassTest (int *data, int stride, int count, int side, int reset)
{
	static filter_t	test[2];
	filter_t	*f = &test[side & 1];

	if (reset && f->memory)
	{
		memset (f->memory, 0, f->kernelsize * sizeof(float));
		f->parity = 0;
	}
	S_LowpassFilter (data, stride, count, f);
}

/*
QVR: the game-time render's (vr/vr_audio.cpp, VR_SndShadow) lowpass and underwater filter: as the live mix's, with
their own memories (its samples are another stream: the effects at their normal speed in the game's time).
*/
void S_ShadowFilters (portable_samplepair_t *buffer, const portable_samplepair_t *fullband, int count)
{
	static filter_t	shadow_l, shadow_r;
	static float	accum[2];
	int		i;

	if (sndspeed.value == 11025 && shm->speed == 44100 && VR_SndFullBand () < 2)
	{
		S_LowpassFilter((int *)buffer,       2, count, &shadow_l);
		S_LowpassFilter(((int *)buffer) + 1, 2, count, &shadow_r);
	}
	if (fullband) // the voices held out of the lowpass (vr_snd_fullband)
	{
		for (i = 0; i < count; i++)
		{
			buffer[i].left += fullband[i].left;
			buffer[i].right += fullband[i].right;
		}
	}
	if (!underwater.intensity)
	{
		if (count > 0)
		{
			accum[0] = buffer[count-1].left;
			accum[1] = buffer[count-1].right;
		}
		return;
	}
	for (i = 0; i < count; i++)
	{
		accum[0] += underwater.alpha * (buffer[i].left  - accum[0]);
		accum[1] += underwater.alpha * (buffer[i].right - accum[1]);
		buffer[i].left  = (int) accum[0];
		buffer[i].right = (int) accum[1];
	}
}

static void S_SeatLevels (float mean, int count); // QVR: seatlocal (below)

static void S_UpdateLevels (int endtime)
{
	int i;
	float scale, sum;

	if (snd_vol <= 0)
	{
		snd_lofreqlevel = snd_hifreqlevel = 0.f;
		S_SeatLevels (0.f, 1 << 20); // (QVR: theirs too)
		return;
	}

	scale = 0.5f / (snd_vol * 32768.f);
	sum = 0.f;
	for (i = 0; i < endtime; i++)
	{
		float sample = (abs (paintbuffer[i].left) + abs (paintbuffer[i].right)) * scale;
		snd_lofreqlevel = LERP (snd_lofreqlevel, sample, 1e-3f);
		snd_hifreqlevel = LERP (snd_hifreqlevel, sample, 1e-2f);
		sum += sample;
	}
	if (endtime > 0)
		S_SeatLevels (sum / endtime, endtime); // QVR: seatlocal: each seat's part of it
	// QVR: in silence they ease down into denormals and then stay at the smallest one (its step rounds to 0), each
	// sample then 10-100 times slower to work out (vr_snd_bench: a quiet map's mix 3x dearer); 0 instead
	if (snd_lofreqlevel < 1e-20f)
		snd_lofreqlevel = 0.f;
	if (snd_hifreqlevel < 1e-20f)
		snd_hifreqlevel = 0.f;
}

float S_GetLoFreqLevel (void)
{
	return snd_lofreqlevel;
}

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

static void S_SeatShares (void)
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
		const float vol = (float) (ch->leftvol + ch->rightvol);
		if (!ch->sfx || vol <= 0.f)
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

float S_GetHiFreqLevel (void)
{
	return snd_hifreqlevel;
}

void S_ClearFilteredLevels (void)
{
	snd_lofreqlevel = 0.f;
	snd_hifreqlevel = 0.f;
}

// QVR: splitscreen phase 8: the channels heard best by a seat under water (channel_t's seatwater; several listeners)
// painted apart, muffled at full strength (snd_waterfx) and added to the others: the seat in the water hears its sounds
// muffled, the seat on land its own clear (one listener: the whole mix filtered by S_UnderwaterFilter, as before).
// seat-shared: the mix's (its pool thread, after S_Update)
static struct {
	portable_samplepair_t	buffer[PAINTBUFFER_SIZE];
	float	accum[2];
} seatwet;

static void S_SeatWaterBus (int count)
{
	int i;
	const float alpha = exp (-CLAMP (0.f, snd_waterfx.value, 2.f) * log (12.f));
	for (i = 0; i < count; i++)
	{
		seatwet.accum[0] += alpha * (paintbuffer[i].left  - seatwet.accum[0]);
		seatwet.accum[1] += alpha * (paintbuffer[i].right - seatwet.accum[1]);
		seatwet.buffer[i].left  = (int) seatwet.accum[0];
		seatwet.buffer[i].right = (int) seatwet.accum[1];
	}
	memset (paintbuffer, 0, count * sizeof (portable_samplepair_t));
}

/*
===============================================================================

CHANNEL MIXING

===============================================================================
*/

static void SND_PaintChannelFrom8 (channel_t *ch, sfxcache_t *sc, int endtime, int paintbufferstart);
static void SND_PaintChannelFrom16 (channel_t *ch, sfxcache_t *sc, int endtime, int paintbufferstart);
static void SND_PaintChannelRate (channel_t *ch, sfxcache_t *sc, int start, int end, float rate, const short *full); // QVR
static void SND_PaintChannelFull (channel_t *ch, sfxcache_t *sc, int count, int paintbufferstart); // QVR

/*
QVR: mixedseats phase 4: a channel into the desk mix (deskbuffer) at its desk volumes, `count` samples from paintedtime,
read where it is now and not moved on (the headset's paint below moves it): a channel at its recorded rate is at
`length - (end - paintedtime)` (its end is kept so, whether the headset's paint ran it or skipped it), one resampled
(slow motion, a pitch) at pos + frac; a loop wraps to its start, a sound past its end stops.
*/
static void SND_PaintDesk (const channel_t *ch, const sfxcache_t *sc, int count, float rate)
{
	const int	length = sc->length;
	const int	loop = sc->loopstart >= 0 && sc->loopstart < length ? sc->loopstart : -1;
	const int	leftvol = ch->deskleft * snd_vol / 256;
	const int	rightvol = ch->deskright * snd_vol / 256;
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
				return;
			pos = loop + fmod (pos - length, (double)(length - loop));
		}
		at = (int)pos;
		data = sc->width == 1 ? (signed char)sc->data[at] * 256 : ((const signed short *)sc->data)[at];
		deskbuffer[i].left += data * leftvol;
		deskbuffer[i].right += data * rightvol;
		pos += rate;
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
		if (!ch->sfx || (!ch->deskleft && !ch->deskright))
			continue;
		if (snd_deskmode == 1 && VR_VoicechatChannel (ch)) // (shared: voice chat keeps its own path, voicemic2)
			continue;
		sc = S_LoadSound (ch->sfx);
		if (sc)
			SND_PaintDesk (ch, sc, count, rate * S_CHANPITCH (ch));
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

/*
QVR: one channel painted into the paint buffer from `paintedtime` to `end` (S_PaintChannels' loop body; voicemic2: also
voice chat's channels, painted apart)
*/
static void S_PaintChannel (channel_t *ch, int end, float rate, int fullband)
{
	sfxcache_t	*sc;
	int		ltime, count;

	sc = S_LoadSound (ch->sfx);
	if (!sc)
		return;

	if (rate * S_CHANPITCH (ch) != 1.f) // QVR: slow motion (vr_timescale_sound), a pitch: read at that rate, interpolated
	{
		SND_PaintChannelRate (ch, sc, paintedtime, end, rate * S_CHANPITCH (ch), fullband == 2 ? S_FullBandData (sc) : NULL);
		return;
	}
	if (ch->resampled) // QVR: back from slow motion: the end in the sound's own samples again
	{
		ch->resampled = 0;
		ch->frac = 0.f;
		ch->end = paintedtime + sc->length - ch->pos;
	}

	ltime = paintedtime;

	while (ltime < end)
	{	// paint up to end
		if (ch->end < end)
			count = ch->end - ltime;
		else
			count = end - ltime;

		if (count > 0)
		{
			// the last param to SND_PaintChannelFrom is the index
			// to start painting to in the paintbuffer, usually 0.
			if (fullband == 2 && sc->fullband) // QVR: the band-limited copy
				SND_PaintChannelFull(ch, sc, count, ltime - paintedtime);
			else if (sc->width == 1)
				SND_PaintChannelFrom8(ch, sc, count, ltime - paintedtime);
			else
				SND_PaintChannelFrom16(ch, sc, count, ltime - paintedtime);

			ltime += count;
		}

	// if at end of loop, restart
		if (ltime >= ch->end)
		{
			if (sc->loopstart >= 0)
			{
				ch->pos = sc->loopstart;
				ch->end = ltime + sc->length - ch->pos;
			}
			else
			{	// channel just stopped
				ch->sfx = NULL;
				return;
			}
		}
	}
}

void S_PaintChannels (int endtime)
{
	Uint64	painttime = SDL_GetPerformanceCounter (); // QVR: (S_OutputStats)
	int		i;
	int		end;
	channel_t	*ch;

	float	rate = VR_SndRate (); // QVR: slow motion: the sounds' playback rate (1 normal)
	int	fullband = VR_SndFullBand (); // QVR: vr_snd_fullband (2: Quake's channels band-limited, no 11 kHz lowpass)

	double	bench = VR_SndBenchNow (), benchStage; // QVR: vr_snd_bench's stages (0 when it isn't recording)
	int	pass, wet = S_SeatsUnderwater (); // QVR: splitscreen phase 8: the muffled channels painted first, apart
	// QVR: voicemic2: with Quake's 11 kHz lowpass on, voice chat's channels (the others' voices not given to spatial audio,
	// Test Microphone's playback) are painted apart and added after it (VR_SndAddVoices): the lowpass works on every
	// fourth sample (Quake's 11 kHz sounds held), so a 44 kHz voice through it lost all above 5 kHz and folded what was
	// above back down as a buzz.
	int	voicesApart = sndspeed.value == 11025 && shm->speed == 44100 && fullband < 2;
	int	voices;

	snd_vol = sfxvolume.value * 256;

	while (paintedtime < endtime)
	{
	// if paintbuffer is smaller than DMA buffer
		end = endtime;
		if (endtime - paintedtime > PAINTBUFFER_SIZE)
			end = paintedtime + PAINTBUFFER_SIZE;

	// clear the paint buffer
		memset(paintbuffer, 0, (end - paintedtime) * sizeof(portable_samplepair_t));
		voices = 0;
		S_SeatShares (); // QVR: seatlocal: each seat's part of this stretch (its channels, before any ends in it)
		if (!wet)
			VR_SndPaint (paintbuffer, paintedtime, end); // QVR: spatial audio's voices (vr/vr_audio.cpp)
		if (!wet)
			seatwet.accum[0] = seatwet.accum[1] = 0.f;
		if (snd_deskmode) // QVR: mixedseats: the desk player's (the channels where they are, before the paint below)
			S_DeskPaint (end - paintedtime, rate);

	// paint in the channels.
		benchStage = VR_SndBenchNow ();
		for (pass = wet ? 0 : 1; pass < 2; pass++)
		{
			if (pass == 1 && wet)
			{
				S_SeatWaterBus (end - paintedtime); // (the muffled channels kept apart, filtered)
				VR_SndPaint (paintbuffer, paintedtime, end);
			}
			ch = snd_channels;
			for (i = 0; i < total_channels; i++, ch++)
			{
				if (!ch->sfx)
					continue;
				if (!ch->leftvol && !ch->rightvol)
					continue;
				if (wet && (ch->seatwater != 0) != (pass == 0)) // QVR: (each channel in its pass)
					continue;
				if (VR_SndOwns (ch)) // QVR: a spatial audio voice renders it
					continue;
				if (voicesApart && VR_VoicechatChannel (ch)) // QVR: voice chat's, painted apart below (voicemic2)
				{
					voices = 1;
					continue;
				}
				S_PaintChannel (ch, end, rate, fullband);
			}
		}
		if (wet) // (the muffled channels added back)
		{
			for (i = 0; i < end - paintedtime; i++)
			{
				paintbuffer[i].left  += seatwet.buffer[i].left;
				paintbuffer[i].right += seatwet.buffer[i].right;
			}
		}
		if (snd_deskmode == 1) // QVR: mixedseats, shared: what the desk player's listener adds, in the one mix
		{
			for (i = 0; i < end - paintedtime; i++)
			{
				paintbuffer[i].left  += deskbuffer[i].left;
				paintbuffer[i].right += deskbuffer[i].right;
			}
		}

		if (voices) // QVR: voice chat's channels, apart (voicemic2): the mix kept aside while they are painted
		{
			memcpy (mainsave, paintbuffer, (end - paintedtime) * sizeof(portable_samplepair_t));
			memset (paintbuffer, 0, (end - paintedtime) * sizeof(portable_samplepair_t));
			for (i = 0, ch = snd_channels; i < total_channels; i++, ch++)
			{
				if (ch->sfx && (ch->leftvol || ch->rightvol) && !VR_SndOwns (ch) && VR_VoicechatChannel (ch))
					S_PaintChannel (ch, end, rate, fullband);
			}
			memcpy (voicebuffer, paintbuffer, (end - paintedtime) * sizeof(portable_samplepair_t));
			memcpy (paintbuffer, mainsave, (end - paintedtime) * sizeof(portable_samplepair_t));
		}

		VR_SndBenchAdd (VR_SNDBENCH_QUAKE, benchStage);
		benchStage = VR_SndBenchNow ();

	// clip each sample to 0dB, then reduce by 6dB (to leave some headroom for
	// the lowpass filter and the music). the lowpass will smooth out the
	// clipping
	// QVR: vr_snd_limiter: the effects keep what is over (the limiter below brings the whole mix down; vr/vr_audio.cpp)
		VR_SndBus (paintbuffer, end - paintedtime);

	// apply a lowpass filter
		if (sndspeed.value == 11025 && shm->speed == 44100 && fullband < 2) // QVR: not with vr_snd_fullband 2
		{
			static filter_t memory_l, memory_r;
			S_LowpassFilter((int *)paintbuffer,       2, end - paintedtime, &memory_l);
			S_LowpassFilter(((int *)paintbuffer) + 1, 2, end - paintedtime, &memory_r);
		}
		VR_SndBypass (paintbuffer, end - paintedtime); // QVR: the voices held out of it (vr_snd_fullband)
		if (voices)
			VR_SndAddVoices (paintbuffer, voicebuffer, end - paintedtime); // QVR: voice chat's, after it (voicemic2)

		S_UnderwaterFilter (end - paintedtime);
		S_UpdateLevels (end - paintedtime);
		VR_SndBenchAdd (VR_SNDBENCH_FILTERS, benchStage);
		VR_SndShadow (end - paintedtime); // QVR: the game-time render (vr_timescale_wav; vr/vr_audio.cpp)

	// paint in the music
		if (s_rawend >= paintedtime)
		{	// copy from the streaming sound source
			int		s;
			int		stop;

			stop = (end < s_rawend) ? end : s_rawend;

			for (i = paintedtime; i < stop; i++)
			{
				s = i & (MAX_RAW_SAMPLES - 1);
			// lower music by 6db to match sfx
				paintbuffer[i - paintedtime].left += s_rawsamples[s].left / 2;
				paintbuffer[i - paintedtime].right += s_rawsamples[s].right / 2;
				if (snd_deskmode == 2) // QVR: mixedseats: his own output has the music too
				{
					deskbuffer[i - paintedtime].left += s_rawsamples[s].left / 2;
					deskbuffer[i - paintedtime].right += s_rawsamples[s].right / 2;
				}
			}
			//	if (i != end)
			//		Con_Printf ("partial stream\n");
			//	else
			//		Con_Printf ("full stream\n");
		}
		if (snd_deskmode == 2) // QVR: mixedseats: the desk player's own mix to his output
		{
			Uint64 t0 = SDL_GetPerformanceCounter ();
			S_CountLevel (deskbuffer, end - paintedtime, &snd_outstats.desksq, &snd_outstats.deskn, &snd_outstats.deskpeak);
			VR_DeskAudioOut (deskbuffer, end - paintedtime);
			snd_outstats.desk += SDL_GetPerformanceCounter () - t0;
		}

	// transfer out according to DMA format
		VR_SndLimit (paintbuffer, end - paintedtime); // QVR: vr_snd_limiter (loud sounds piling up brought down, not clipped)
		VR_SndCapture (paintbuffer, end - paintedtime); // QVR: vr_snd_capture
		S_CountLevel (paintbuffer, end - paintedtime, &snd_outstats.mainsq, &snd_outstats.mainn, &snd_outstats.mainpeak); // QVR
		snd_outstats.painted += end - paintedtime;
		S_TransferPaintBuffer(end);
		paintedtime = end;
	}
	VR_SndBenchAdd (VR_SNDBENCH_PAINT, bench);
	snd_outstats.paint += SDL_GetPerformanceCounter () - painttime; // QVR
}

void SND_InitScaletable (void)
{
	int		i, j;
	int		scale;

	for (i = 0; i < 32; i++)
	{
		scale = i * 8 * 256 * sfxvolume.value;
		for (j = 0; j < 256; j++)
		{
		/* When compiling with gcc-4.1.0 at optimisations O1 and
		   higher, the tricky signed char type conversion is not
		   guaranteed. Therefore we explicity calculate the signed
		   value from the index as required. From Kevin Shanahan.
		   See: http://gcc.gnu.org/bugzilla/show_bug.cgi?id=26719
		*/
		//	snd_scaletable[i][j] = ((signed char)j) * scale;
			snd_scaletable[i][j] = ((j < 128) ?  j : j - 256) * scale;
		}
	}
}


static void SND_PaintChannelFrom8 (channel_t *ch, sfxcache_t *sc, int count, int paintbufferstart)
{
	int	data;
	int		*lscale, *rscale;
	unsigned char	*sfx;
	int		i;

	if (ch->master_vol > 255 && (ch->leftvol > 255 || ch->rightvol > 255))
	{	// QVR: louder than full (protocol.h SND_LOUD): past the scale table's top, its sums directly
		const int lv = (int) (ch->leftvol * 256 * sfxvolume.value);
		const int rv = (int) (ch->rightvol * 256 * sfxvolume.value);
		sfx = (unsigned char *)sc->data + ch->pos;
		for (i = 0; i < count; i++)
		{
			data = sfx[i];
			data = data < 128 ? data : data - 256; // (signed: as the scale table's)
			paintbuffer[paintbufferstart + i].left += data * lv;
			paintbuffer[paintbufferstart + i].right += data * rv;
		}
		ch->pos += count;
		return;
	}
	if (ch->leftvol > 255)
		ch->leftvol = 255;
	if (ch->rightvol > 255)
		ch->rightvol = 255;

	lscale = snd_scaletable[ch->leftvol >> 3];
	rscale = snd_scaletable[ch->rightvol >> 3];
	sfx = (unsigned char *)sc->data + ch->pos;

	for (i = 0; i < count; i++)
	{
		data = sfx[i];
		paintbuffer[paintbufferstart + i].left += lscale[data];
		paintbuffer[paintbufferstart + i].right += rscale[data];
	}

	ch->pos += count;
}

static void SND_PaintChannelFrom16 (channel_t *ch, sfxcache_t *sc, int count, int paintbufferstart)
{
	int	data;
	int	left, right;
	int	leftvol, rightvol;
	signed short	*sfx;
	int	i;

	leftvol = ch->leftvol * snd_vol;
	rightvol = ch->rightvol * snd_vol;
	leftvol /= 256;
	rightvol /= 256;
	sfx = (signed short *)sc->data + ch->pos;

	for (i = 0; i < count; i++)
	{
		data = sfx[i];
	// this was causing integer overflow as observed in quakespasm
	// with the warpspasm mod moved >>8 to left/right volume above.
	//	left = (data * leftvol) >> 8;
	//	right = (data * rightvol) >> 8;
		left = data * leftvol;
		right = data * rightvol;
		paintbuffer[paintbufferstart + i].left += left;
		paintbuffer[paintbufferstart + i].right += right;
	}

	ch->pos += count;
}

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
	const int	cap = sc->width == 1 && ch->master_vol <= 255 ? 255 : 0x7fff; // (QVR: SND_LOUD's past it)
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
