/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2010-2011 O. Sezer <sezero@users.sourceforge.net>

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

// snd_mem.c: sound caching

// QVR BEGIN: includes (the includes rounds: explicit headers for quakedef.h's split)
#include "q_defs.h"
#include <string.h>
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "console.h"
#include "q_sound.h"
#include "vr/vr_profile.h"
#include "vr/vr_alloccount.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_content.h"
// QVR END

/*
================
ResampleSfx
================
*/
static void ResampleSfx (sfx_t *sfx, int inrate, int inwidth, byte *data)
{
	int		outcount; // QVR: no srcsample, samplefrac, fracstep (S_HeldRun steps)
	float	stepscale;
	int		i;
	int		insamples; // QVR: the file's own
	sfxcache_t	*sc;

	sc = (sfxcache_t *) Cache_Check (&sfx->cache);
	if (!sc)
		return;

	stepscale = (float)inrate / shm->speed;	// this is usually 0.5, 1, or 2

	insamples = sc->insamples = sc->length; // QVR
	sc->inloop = sc->loopstart; // QVR
	outcount = sc->length / stepscale;
	sc->length = outcount;
	if (sc->loopstart != -1)
	// QVR BEGIN: downsampling can round loopstart up to length, causing an infinite loop in S_PaintChannels
	{
		sc->loopstart = sc->loopstart / stepscale;
		if (sc->loopstart >= sc->length)
			sc->loopstart = sc->length > 0 ? sc->length - 1 : -1;
	}
	// QVR END

	sc->speed = shm->speed;
	if (loadas8bit.value)
		sc->width = 1;
	else
		sc->width = inwidth;
	sc->stereo = 0;

// QVR BEGIN: the file's samples as they are, stepped through as they are mixed (S_HeldAt, S_HeldRun); Quake wrote them out
// at the mix's rate here, each held until the next (an 11 kHz sound's four times). 16-bit fixed-point step (S_STEP_ONE)
// eliminates -1.36% pitch drift and loop-seam truncation at 48 kHz.
	sc->step = inrate != shm->speed ? (int) ((double) inrate * S_STEP_ONE / shm->speed) : 0;
	sc->inwidth = sc->step ? inwidth : sc->width;
	for (i = 0; i < insamples; i++)
	{
		const int sample = inwidth == 2 ? LittleShort (((short *) data)[i]) : ((int) data[i] - 128) * 256;
		if (sc->inwidth == 2)
			((short *) sc->data)[i] = sample;
		else
			((signed char *) sc->data)[i] = sample >> 8;
	}
// QVR END
	if (sc->step)
		VR_SndFullPrepare (sc->step); // QVR: and band-limited (vr_snd_fullband), made as it is mixed too: its filter
}

// QVR BEGIN: the file's samples read at the mix's rate
void S_HeldRun (const sfxcache_t *sc, int pos, int count, short *out)
{
	const int	step = sc->step ? sc->step : S_STEP_ONE;
	const int	mask = sc->width == 1 ? ~255 : ~0;
	long long	at = (long long) pos * step;
	int		i;

	if (sc->inwidth == 2)
	{
		const short *in = (const short *) sc->data;
		for (i = 0; i < count; i++, at += step)
			out[i] = (short) (in[at >> S_STEP_SHIFT] & mask);
	}
	else
	{
		const signed char *in = (const signed char *) sc->data;
		for (i = 0; i < count; i++, at += step)
			out[i] = (short) (in[at >> S_STEP_SHIFT] * 256);
	}
}

int S_SfxBytes (const sfxcache_t *sc)
{
	return sc->insamples * sc->inwidth;
}
// QVR END

//=============================================================================

/*
==============
S_LoadSound
==============
*/
// QVR BEGIN: the perf recorder's sound loads (the rest below)
static sfxcache_t *S_LoadSoundRun (sfx_t *s);
sfxcache_t *S_LoadSound (sfx_t *s) // QVR: the perf recorder's sound loads (the rest below)
{
	double		t0;
	sfxcache_t	*loaded;

	if (!VR_PerfRecording() || !VR_OnMainThread () || Cache_Check (&s->cache))
		return S_LoadSoundRun (s);
	t0 = Sys_DoubleTime ();
	loaded = S_LoadSoundRun (s);
	VR_PerfEvent (VR_PERF_SOUND, (Sys_DoubleTime () - t0) * 1000.0, s->name);
	return loaded;
}

static sfxcache_t *S_LoadSoundRun (sfx_t *s)
// QVR END
{
	char	namebuffer[256];
	byte	*data;
	wavinfo_t	info;
	int		len;
	float	stepscale;
	float	ratescale; // QVR: a derived sound rate (slower: lower and longer)
	sfxcache_t	*sc;

// QVR BEGIN: off the main thread (the sound mix on the pool, S_MixKick) only a look: a load is the main thread's
	if (!VR_OnMainThread ())
		return (sfxcache_t *) Cache_Peek (&s->cache);

// QVR END
// see if still in memory
	sc = (sfxcache_t *) Cache_Check (&s->cache);
	if (sc)
		return sc;

//	Con_Printf ("S_LoadSound: %x\n", (int)stackbuf);

// load it in
	q_strlcpy(namebuffer, "sound/", sizeof(namebuffer));
	q_strlcat(namebuffer, s->name, sizeof(namebuffer));

//	Con_Printf ("loading %s\n",namebuffer);

	data = COM_LoadMallocFile (namebuffer, NULL);

	// QVR BEGIN: a name that already has the sound/ folder (a map's key: ad_tears' trigger_multiple has noise
	// "sound/ogre/ogidle2.wav"; Quake looked for sound/sound/...): the file under that name
	if (!data && !q_strncasecmp (s->name, "sound/", 6))
	{
		q_strlcpy(namebuffer, s->name, sizeof(namebuffer));
		data = COM_LoadMallocFile (namebuffer, NULL);
	}

	// VR: a sound made from one of Quake's when no file has its name (VR_SndDerived: played slower, lower)
	ratescale = 1.f;
	if (!data)
	{
		const char *source = VR_SndDerived (s->name, &ratescale);
		if (source)
		{
			q_strlcpy(namebuffer, "sound/", sizeof(namebuffer));
			q_strlcat(namebuffer, source, sizeof(namebuffer));
			data = COM_LoadMallocFile (namebuffer, NULL);
		}
	}

	// QVR: a sound made in memory (the wrist gadget's Doom's effects: vr_doom.cpp)
	if (!data)
	{
		int memsize = 0;
		data = VR_SndMemory (s->name, &memsize);
		if (!data) // QVR: or layered from Quake's own sounds (VR_SndLayered: the plasma gun's, the revolver's shots)
			data = VR_SndLayered (s->name, &memsize);
		if (data)
			com_filesize = memsize;
	}

	// QVR END
	if (!data)
	{
		Con_Printf ("Couldn't load %s\n", namebuffer);
		return NULL;
	}

	info = GetWavinfo (s->name, data, com_filesize);
	if (info.channels != 1)
	{
		VR_HeapFree (data); // QVR: the counted heap (vr_alloc_sites)
		Con_Printf ("%s is a stereo sample\n",s->name);
		return NULL;
	}

	if (info.width != 1 && info.width != 2)
	{
		VR_HeapFree (data); // QVR: the counted heap (vr_alloc_sites)
		Con_Printf("%s is not 8 or 16 bit\n", s->name);
		return NULL;
	}

	// QVR BEGIN: the player's own voice made feminine (vr_voice 1): 16-bit at the mix's rate, so not...
	if (ratescale != 1.f) // VR: a derived sound's rate (slower: lower and longer)
		info.rate = (int)(info.rate * ratescale + 0.5f);

	// QVR: the player's own voice made feminine (vr_voice 1): 16-bit at the mix's rate, so not resampled again
	if (info.samples > 0 && info.rate > 0)
	{
		int vsamples, vloop;
		short *voice = VR_SndVoice (s->name, data + info.dataofs, info.width, info.samples, info.rate, info.loopstart, shm->speed, &vsamples, &vloop);
		if (voice)
		{
			VR_HeapFree (data);
			data = (byte *) voice;
			info.dataofs = 0;
			info.width = 2;
			info.rate = shm->speed;
			info.samples = vsamples;
			info.loopstart = vloop;
		}
	}

	// QVR END
	stepscale = (float)info.rate / shm->speed;

	// QVR BEGIN: a broken file's rate (or none): under a 65536th of the mix's its step is 0, which says "at the mix's rate", and
	// the mix would read past its samples (sfxcache_t)
	if ((double) info.rate * S_STEP_ONE / shm->speed < 1.0)
	{
		VR_HeapFree (data);
		Con_Printf ("%s has a bad rate (%d)\n", s->name, info.rate);
		return NULL;
	}
	// QVR END

	len = info.samples / stepscale; // QVR: in samples of the mix (was the bytes of them)
	if (info.samples <= 0 || len <= 0) // QVR: guard negative/zero samples or resampled length
	{
		VR_HeapFree (data); // QVR: the counted heap (vr_alloc_sites)
		Con_Printf("%s has zero samples\n", s->name);
		return NULL;
	}

	// QVR BEGIN: wait for the pool's mix before populating cache so Cache_Peek never sees a half-written sfxcache_t; the file's samples (was len: the mix's)
	S_MixJoin ();
	sc = (sfxcache_t *) Cache_Alloc ( &s->cache, info.samples * info.width + sizeof(sfxcache_t), s->name);
	// QVR END
	if (!sc)
	{
		VR_HeapFree (data); // QVR: the counted heap (vr_alloc_sites)
		return NULL;
	}

	sc->length = info.samples;
	sc->loopstart = info.loopstart;
	sc->speed = info.rate;
	sc->width = info.width;
	sc->stereo = info.channels;

	ResampleSfx (s, sc->speed, sc->width, data + info.dataofs);

	VR_HeapFree (data); // QVR: the counted heap (vr_alloc_sites)

	return sc;
}

// QVR: WAV loading moved to vr/vr_wav.cpp for the server and mixer.
