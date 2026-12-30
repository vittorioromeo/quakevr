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

// QVR BEGIN: includes (the includes rounds: explicit headers for quakedef.h's split)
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
// QVR END

#define	PAINTBUFFER_SIZE	2048
static portable_samplepair_t paintbuffer[PAINTBUFFER_SIZE];
// QVR BEGIN: voice chat's channels painted apart (voicemic2), the mix kept aside meanwhile
// seat-shared: the mix's (one mix): QVR voice chat's channels painted apart (voicemic2), the mix kept aside meanwhile
static portable_samplepair_t voicebuffer[PAINTBUFFER_SIZE];
// seat-shared: (as above)
static portable_samplepair_t mainsave[PAINTBUFFER_SIZE];
// QVR END
static int		snd_scaletable[32][256];
static int		*snd_p, snd_linear_count;
static short	*snd_out;

static int		snd_vol;

// QVR BEGIN: mixedseats phase 4: the desk player's mix (snd_deskmode; its channels' deskleft and deskright): painted for each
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

// QVR END
static float	snd_lofreqlevel;
static float	snd_hifreqlevel;
// QVR BEGIN: smooth per-sample music gain ramp (instant click-free pause/resume & bgmvolume response)
void S_SetMusicTarget (float gain)
{
	if (!shm)
		return;
	shm->musictarget = gain;
	if (gain <= 0.f && s_rawend == 0)
		shm->musicgain = 0.f;
}
// QVR END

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

#include "vr/iw/snd_mix_transfertest.c" // QVR: vr_snd_outtest, the output stage on its own (moved out as it was)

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
		if (filter->memory != NULL) VR_HeapFree(filter->memory); // QVR: the counted heap (vr_alloc_sites)
		if (filter->kernel != NULL) VR_HeapFree(filter->kernel); // QVR: the counted heap (vr_alloc_sites)

		filter->M = M;
		filter->f_c = f_c;

		filter->parity = 0;
	// M + 1 rounded up to the next multiple of 16
		filter->kernelsize = (M + 1) + 16 - ((M + 1) % 16);
		filter->memory = (float *) VR_HeapCalloc(filter->kernelsize, sizeof(float)); // QVR: the counted heap (vr_alloc_sites)
		filter->kernel = (float *) VR_HeapCalloc(filter->kernelsize, sizeof(float)); // QVR: the counted heap (vr_alloc_sites)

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
	// QVR: was int mark (the input is s_filterinput, not the hunk)
	const float *kernel = filter->kernel;
	int parity;

	// QVR: a heap buffer kept between calls, not the hunk's top: the mix may run on the thread pool (S_MixKick), and the
	// hunk is the main thread's
	inputsize = sizeof(float) * (filter->kernelsize + count);
	// QVR BEGIN: the input in s_filterinput, not the hunk (the pool mix runs off the main thread)
	if (inputsize > s_filterinputsize)
	{
		s_filterinput = (float *) VR_HeapRealloc (s_filterinput, inputsize);
		s_filterinputsize = inputsize;
	}
	input = s_filterinput;
	// QVR END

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

	// QVR: was Hunk_FreeToLowMark (mark)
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

// QVR BEGIN: the tests' lowpass and the game-time render's filters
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

// QVR END
static void S_UpdateLevels (int endtime)
{
	int i;
	float scale, sum; // QVR: sum: the levels (below)

	if (snd_vol <= 0)
	{
		snd_lofreqlevel = snd_hifreqlevel = 0.f;
		S_SeatLevels (0.f, 1 << 20); // (QVR: theirs too)
		return;
	}

	scale = 0.5f / (snd_vol * 32768.f);
	sum = 0.f; // QVR: sum: the levels
	for (i = 0; i < endtime; i++)
	{
		float sample = (abs (paintbuffer[i].left) + abs (paintbuffer[i].right)) * scale;
		snd_lofreqlevel = LERP (snd_lofreqlevel, sample, 1e-3f);
		snd_hifreqlevel = LERP (snd_hifreqlevel, sample, 1e-2f);
		sum += sample; // QVR: sum: the levels
	}
	// QVR BEGIN: seatlocal: each seat's part of it
	if (endtime > 0)
		S_SeatLevels (sum / endtime, endtime); // QVR: seatlocal: each seat's part of it
	// QVR: in silence they ease down into denormals and then stay at the smallest one (its step rounds to 0), each
	// sample then 10-100 times slower to work out (vr_snd_bench: a quiet map's mix 3x dearer); 0 instead
	if (snd_lofreqlevel < 1e-20f)
		snd_lofreqlevel = 0.f;
	if (snd_hifreqlevel < 1e-20f)
		snd_hifreqlevel = 0.f;
	// QVR END
}

float S_GetLoFreqLevel (void)
{
	return snd_lofreqlevel;
}

#include "vr/iw/snd_mix_seatlevels.c" // QVR: seatlocal: each seat's levels for its pad's rumble (moved out as it was)

float S_GetHiFreqLevel (void)
{
	return snd_hifreqlevel;
}

void S_ClearFilteredLevels (void)
{
	snd_lofreqlevel = 0.f;
	snd_hifreqlevel = 0.f;
	// QVR BEGIN: clear each listener's levels and the separate desktop output's filter history
	if (shm)
		shm->desk_water[0] = shm->desk_water[1] = 0.f;
	memset (seatlevels.lo, 0, sizeof (seatlevels.lo));
	memset (seatlevels.hi, 0, sizeof (seatlevels.hi));
	// QVR END
}

#include "vr/iw/snd_mix_seatwater.c" // QVR: splitscreen: a seat under water hears its sounds muffled (moved out as it was)

/*
===============================================================================

CHANNEL MIXING

===============================================================================
*/

static void SND_PaintChannelFrom8 (channel_t *ch, const short *sfx, int endtime, int paintbufferstart); // QVR: sfx (run)
static void SND_PaintChannelFrom16 (channel_t *ch, const short *sfx, int endtime, int paintbufferstart); // QVR: sfx (run)
// QVR BEGIN: slow motion and full-band painting, the paint split by seat
static void SND_PaintChannelRate (channel_t *ch, sfxcache_t *sc, int start, int end, float rate, int full); // QVR
static void SND_PaintChannelFull (channel_t *ch, sfxcache_t *sc, const short *sfx, int count, int paintbufferstart); // QVR

#include "vr/iw/snd_mix_desk.c" // QVR: mixedseats: the desk player's mix and the output stats (moved out as it was)

/*
QVR: one channel painted into the paint buffer from `paintedtime` to `end` (S_PaintChannels' loop body; voicemic2: also
voice chat's channels, painted apart)
*/
static void S_PaintChannel (channel_t *ch, int end, float rate, int fullband)
{
	sfxcache_t	*sc;
	int		ltime, count, full;
	short		run[PAINTBUFFER_SIZE]; // QVR: the samples painted, at the mix's rate

	sc = S_LoadSound (ch->sfx);
	if (!sc)
		return;

	full = fullband == 2 && sc->step; // QVR: band-limited
	if (rate * S_CHANPITCH (ch) != 1.f) // QVR: slow motion (vr_timescale_sound), a pitch: read at that rate, interpolated
	{
		SND_PaintChannelRate (ch, sc, paintedtime, end, rate * S_CHANPITCH (ch), full);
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
			if (full) // QVR: band-limited
			{
				VR_SndFullRun (sc, ch->pos, count, run);
				SND_PaintChannelFull(ch, sc, run, count, ltime - paintedtime);
			}
			else
			{
				S_HeldRun (sc, ch->pos, count, run); // QVR: from the file's samples (they were written out so at the load)
				if (sc->width == 1)
					SND_PaintChannelFrom8(ch, run, count, ltime - paintedtime);
				else
					SND_PaintChannelFrom16(ch, run, count, ltime - paintedtime);
			}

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
// QVR END

void S_PaintChannels (int endtime)
{
	Uint64	painttime = SDL_GetPerformanceCounter (); // QVR: (S_OutputStats)
	int		i;
	int		end; // QVR: was int end, ltime, count (the paint in S_PaintChannel)
	channel_t	*ch;
// QVR BEGIN: slow motion: the sounds' playback rate (1 normal)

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
// QVR END

	snd_vol = sfxvolume.value * 256;

	while (paintedtime < endtime)
	{
	// if paintbuffer is smaller than DMA buffer
		end = endtime;
		if (endtime - paintedtime > PAINTBUFFER_SIZE)
			end = paintedtime + PAINTBUFFER_SIZE;

	// clear the paint buffer
		memset(paintbuffer, 0, (end - paintedtime) * sizeof(portable_samplepair_t));
		// QVR BEGIN: seatlocal: each seat's part of this stretch (its channels, before any ends in it)
		voices = 0;
		S_SeatShares (end - paintedtime); // QVR: seatlocal: each seat's part of this stretch (its channels, before any ends in it)
		if (!wet)
			VR_SndPaint (paintbuffer, paintedtime, end); // QVR: spatial audio's voices (vr/vr_audio.cpp)
		if (!wet)
			seatwet.accum[0] = seatwet.accum[1] = 0.f;
		if (snd_deskmode) // QVR: mixedseats: the desk player's (the channels where they are, before the paint below)
			S_DeskPaint (end - paintedtime, rate);
		// QVR END

	// paint in the channels.
		benchStage = VR_SndBenchNow (); // QVR: the sound bench
		for (pass = wet ? 0 : 1; pass < 2; pass++) // QVR: splitscreen: pass 0 a seat underwater channels (S_SeatWaterBus)
		{
			// QVR BEGIN: (each channel in its pass)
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
			// QVR END
				{
					voices = 1; // QVR: voice chat painted apart (below)
					continue; // QVR: voice chat painted apart (below)
				}
				// QVR BEGIN: mixedseats, shared: what the desk player's listener adds, in the one mix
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
				// QVR END

		// QVR BEGIN: voice chat's channels, apart (voicemic2): the mix kept aside while they are painted
		if (voices) // QVR: voice chat's channels, apart (voicemic2): the mix kept aside while they are painted
		{
			memcpy (mainsave, paintbuffer, (end - paintedtime) * sizeof(portable_samplepair_t));
			memset (paintbuffer, 0, (end - paintedtime) * sizeof(portable_samplepair_t));
			for (i = 0, ch = snd_channels; i < total_channels; i++, ch++)
			{
				if (ch->sfx && (ch->leftvol || ch->rightvol) && !VR_SndOwns (ch) && VR_VoicechatChannel (ch))
					S_PaintChannel (ch, end, rate, fullband);
		// QVR END
			}
			memcpy (voicebuffer, paintbuffer, (end - paintedtime) * sizeof(portable_samplepair_t)); // QVR: voice chat painted apart
			memcpy (paintbuffer, mainsave, (end - paintedtime) * sizeof(portable_samplepair_t)); // QVR: voice chat painted apart
		}

		VR_SndBenchAdd (VR_SNDBENCH_QUAKE, benchStage); // QVR: the sound bench
		benchStage = VR_SndBenchNow ();

	// clip each sample to 0dB, then reduce by 6dB (to leave some headroom for
	// the lowpass filter and the music). the lowpass will smooth out the
	// clipping
	// QVR: vr_snd_limiter: the effects keep what is over (the limiter below brings the whole mix down; vr/vr_audio.cpp)
		VR_SndBus (paintbuffer, end - paintedtime);
		// QVR BEGIN: mixedseats own-output DSP parity (headroom scaling + desk underwater filter before music)
		if (snd_deskmode == 2)
		{
			const int dcount = end - paintedtime;
			float desk_water[2] = {shm->desk_water[0], shm->desk_water[1]};
			VR_SndDeskBus (deskbuffer, dcount);
			if (S_DeskUnderwater () && shm && shm->speed > 0)
			{
				const float alpha = 1.f - expf (-2.f * (float) M_PI * 500.f / (float) shm->speed);
				for (i = 0; i < dcount; i++)
				{
					desk_water[0] += alpha * ((float) deskbuffer[i].left - desk_water[0]);
					desk_water[1] += alpha * ((float) deskbuffer[i].right - desk_water[1]);
					deskbuffer[i].left = (int) desk_water[0];
					deskbuffer[i].right = (int) desk_water[1];
				}
			}
			else if (dcount > 0)
			{
				desk_water[0] = (float) deskbuffer[dcount - 1].left;
				desk_water[1] = (float) deskbuffer[dcount - 1].right;
			}
			shm->desk_water[0] = desk_water[0];
			shm->desk_water[1] = desk_water[1];
		}
		// QVR END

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

			// QVR BEGIN: smooth ~15 ms per-sample music gain ramp (click-free pause/resume and instant bgmvolume response)
			float snd_musicgain = shm->musicgain;
			const float snd_musictarget = shm->musictarget;
			const float mstep = shm->speed > 0 ? 1.f / (0.015f * (float) shm->speed) : 1.f;
			for (i = paintedtime; i < stop; i++)
			{
				int ml, mr;
				if (snd_musicgain < snd_musictarget)
					snd_musicgain = q_min (snd_musictarget, snd_musicgain + mstep);
				else if (snd_musicgain > snd_musictarget)
					snd_musicgain = q_max (snd_musictarget, snd_musicgain - mstep);
				s = i & (MAX_RAW_SAMPLES - 1);
			// lower music by 6db to match sfx
				ml = (int) ((float) (s_rawsamples[s].left / 2) * snd_musicgain);
				mr = (int) ((float) (s_rawsamples[s].right / 2) * snd_musicgain);
				paintbuffer[i - paintedtime].left += ml;
				paintbuffer[i - paintedtime].right += mr;
				if (snd_deskmode == 2)
				{
					deskbuffer[i - paintedtime].left += ml;
					deskbuffer[i - paintedtime].right += mr;
				}
			}
			shm->musicgain = snd_musicgain;
			// QVR END
			//	if (i != end)
			//		Con_Printf ("partial stream\n");
			//	else
			//		Con_Printf ("full stream\n");
		}
		// QVR BEGIN: mixedseats: the desk player's own mix (limiter + ducking + output)
		if (snd_deskmode == 2) // QVR: mixedseats: the desk player's own mix to his output
		{
			Uint64 t0 = SDL_GetPerformanceCounter ();
			VR_SndDeskLimit (deskbuffer, end - paintedtime);
			S_CountLevel (deskbuffer, end - paintedtime, &snd_outstats.desksq, &snd_outstats.deskn, &snd_outstats.deskpeak);
			VR_DeskAudioOut (deskbuffer, end - paintedtime);
			snd_outstats.desk += SDL_GetPerformanceCounter () - t0;
		}
		// QVR END

	// transfer out according to DMA format
		// QVR BEGIN: vr_snd_limiter (loud sounds piling up brought down, not clipped)
		VR_SndLimit (paintbuffer, end - paintedtime); // QVR: vr_snd_limiter (loud sounds piling up brought down, not clipped)
		VR_SndCapture (paintbuffer, end - paintedtime); // QVR: vr_snd_capture
		S_CountLevel (paintbuffer, end - paintedtime, &snd_outstats.mainsq, &snd_outstats.mainn, &snd_outstats.mainpeak); // QVR
		snd_outstats.painted += end - paintedtime;
		// QVR END
		// QVR BEGIN: hold SDL audio lock only for the brief ring-buffer transfer (never across DSP/HRTF)
		SNDDMA_LockBuffer ();
		S_TransferPaintBuffer(end);
		SNDDMA_Submit ();
		// QVR END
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


static void SND_PaintChannelFrom8 (channel_t *ch, const short *sfx, int count, int paintbufferstart) // QVR: sfx: 16-bit (run)
{
	int	data;
	int		*lscale, *rscale; // QVR: no sfx here (the argument)
	int		i;

	// QVR BEGIN: louder than full (protocol.h SND_LOUD): past the scale table's top, its sums directly
	const int cap = S_CHAN8CAP (ch); // QVR: soundmix: full (255) times its category's gain (none past full: SND_LOUD)
	if (ch->leftvol > cap)
		ch->leftvol = cap;
	if (ch->rightvol > cap)
		ch->rightvol = cap;
	if (ch->leftvol > 255 || ch->rightvol > 255) // QVR: louder than full, or its category made louder (soundmix)
	{	// QVR: louder than full (protocol.h SND_LOUD): past the scale table's top, its sums directly
		const int lv = (int) (ch->leftvol * 256 * sfxvolume.value);
		const int rv = (int) (ch->rightvol * 256 * sfxvolume.value);
		for (i = 0; i < count; i++)
		{
			data = sfx[i] >> 8; // QVR: (run)
			paintbuffer[paintbufferstart + i].left += data * lv;
			paintbuffer[paintbufferstart + i].right += data * rv;
		}
		ch->pos += count;
		return;
	}
	// QVR END
	if (ch->leftvol > 255)
		ch->leftvol = 255;
	if (ch->rightvol > 255)
		ch->rightvol = 255;

	lscale = snd_scaletable[ch->leftvol >> 3];
	rscale = snd_scaletable[ch->rightvol >> 3]; // QVR: (sfx: the argument)

	for (i = 0; i < count; i++)
	{
		data = (sfx[i] >> 8) & 255; // QVR: (run)
		paintbuffer[paintbufferstart + i].left += lscale[data];
		paintbuffer[paintbufferstart + i].right += rscale[data];
	}

	ch->pos += count;
}

static void SND_PaintChannelFrom16 (channel_t *ch, const short *sfx, int count, int paintbufferstart) // QVR: sfx (run)
{
	int	data;
	int	left, right;
	int	leftvol, rightvol; // QVR: no sfx here (the argument)
	int	i;

	leftvol = ch->leftvol * snd_vol;
	rightvol = ch->rightvol * snd_vol;
	leftvol /= 256;
	rightvol /= 256; // QVR: (sfx: the argument)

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

#include "vr/iw/snd_mix_paintrate.c" // QVR: slow motion and full-band painting (moved out as it was)
