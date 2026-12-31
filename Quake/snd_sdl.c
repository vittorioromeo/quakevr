/*
 * snd_sdl.c - SDL audio driver for Hexen II: Hammer of Thyrion (uHexen2)
 * based on implementations found in the quakeforge and ioquake3 projects.
 *
 * Copyright (C) 1999-2005 Id Software, Inc.
 * Copyright (C) 2005-2012 O.Sezer <sezero@users.sourceforge.net>
 * Copyright (C) 2010-2014 QuakeSpasm developers
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

// QVR BEGIN: includes (the includes rounds: explicit headers for quakedef.h's split)
#include "q_defs.h"
#include <string.h>
#include "strl_fn.h"
#include "common.h"
#include "console.h"
#include "q_sound.h"
#include "vr/vr_alloccount.h"
#include "SDL_audio.h"
#include "SDL_error.h"
#include "SDL_platform.h"
#include "SDL_stdinc.h"
#include "SDL_version.h"
// QVR END

#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#else
#include "SDL.h"
#endif

static int	buffersize;

// QVR BEGIN: the system's default output device as SDL reports it at init (SDL_GetDefaultAudioInfo, SDL 2.24): what the
// stream is converted to (Virtual Desktop's own device is 48 kHz). The log used to name device 0, not the default.
static struct
{
	char	name[128];
	int		rate, channels;
} snd_default;

const char *SNDDMA_DefaultDevice (int *rate, int *channels)
{
	*rate = snd_default.rate;
	*channels = snd_default.channels;
	return snd_default.name;
}

// QVR END

#include "vr/iw/snd_sdl_carry.c" // QVR: one sound heard over a level's load

static void SDLCALL paint_audio (void *unused, Uint8 *stream, int len)
{
	int	pos, tobufend;
	int	len1, len2;
	int	silence; // QVR

	if (!shm)
	{	/* shouldn't happen, but just in case */
		memset(stream, 0, len);
		return;
	}

	silence = shm->samplebits == 8 && !shm->signed8 ? 0x80 : 0; // QVR (as S_ClearBuffer's)
	pos = (shm->samplepos * (shm->samplebits / 8));
	if (pos >= buffersize)
		shm->samplepos = pos = 0;

	tobufend = buffersize - pos;  /* bytes to buffer's end. */
	len1 = len;
	len2 = 0;

	if (len1 > tobufend)
	{
		len1 = tobufend;
		len2 = len - len1;
	}

	memcpy(stream, shm->buffer + pos, len1);
	// QVR: played once: past the end of what is mixed (a frame longer than _snd_mixahead) silence, not the ring again
	memset(shm->buffer + pos, silence, len1);

	if (len2 <= 0)
	{
		shm->samplepos += (len1 / (shm->samplebits / 8));
	}
	else
	{	/* wraparound? */
		memcpy(stream + len1, shm->buffer, len2);
		memset(shm->buffer, silence, len2); // QVR
		shm->samplepos = (len2 / (shm->samplebits / 8));
	}

	if (shm->samplepos >= shm->samples) // QVR: samplepos is in mono samples, not bytes (buffersize)
		shm->samplepos = 0;
	if (shm->carrypos < shm->carrylength) // QVR: a sound carried over a level's load
		SNDDMA_PaintCarry ((short *) stream, len / (int) (sizeof (short) * shm->channels));
}

// QVR BEGIN: use the same callback size and sample format on startup and device changes.
static SDL_AudioSpec SNDDMA_Spec (int rate, SDL_AudioFormat format)
{
	SDL_AudioSpec desired;
	SDL_zero (desired);
	desired.freq = rate > 0 ? rate : 44100;
	desired.format = format;
	desired.channels = 2; /* = desired_channels; */
	if (desired.freq <= 11025)
		desired.samples = 256;
	else if (desired.freq <= 22050)
		desired.samples = 512;
	else if (desired.freq <= 44100)
		desired.samples = 1024;
	else if (desired.freq <= 56000)
		desired.samples = 2048; /* for 48 kHz */
	else
		desired.samples = 4096; /* for 96 kHz */
	desired.callback = paint_audio;
	return desired;
}

qboolean SNDDMA_Init (dma_t *dma)
{
	SDL_AudioSpec desired;
	SDL_AudioDeviceID output;
	int		tmp, val;
	char	drivername[128];
	const char *driver, *device;

	if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0)
	{
		Con_Printf("Couldn't init SDL audio: %s\n", SDL_GetError());
		return false;
	}

	desired = SNDDMA_Spec (snd_mixspeed.value, loadas8bit.value ? AUDIO_U8 : AUDIO_S16SYS);
	// QVR END

	/* Open the audio device */
	// QVR BEGIN: SDL_OpenAudioDevice with optional snd_device and fallback to system default
	{
		const char *want_dev = snd_device.string[0] ? snd_device.string : NULL;
		output = SDL_OpenAudioDevice (want_dev, 0, &desired, NULL, 0);
		if (!output && want_dev)
		{
			Con_Printf ("Couldn't open SDL audio device \"%s\" (%s); falling back to default\n", want_dev, SDL_GetError ());
			output = SDL_OpenAudioDevice (NULL, 0, &desired, NULL, 0);
		}
		if (!output)
		{
			Con_Printf ("Couldn't open SDL audio: %s\n", SDL_GetError ());
			SDL_QuitSubSystem (SDL_INIT_AUDIO);
			return false;
		}
	}
	// QVR END

	memset ((void *) dma, 0, sizeof(dma_t));
	dma->device = output; // QVR: assigned while the callback is paused
	dma->musictarget = 1.f; // QVR
	shm = dma;

	/* Fill the audio DMA information block */
	/* Since we passed NULL as the 'obtained' spec to SDL_OpenAudio(),
	 * SDL will convert to hardware format for us if needed, hence we
	 * directly use the desired values here. */
	shm->samplebits = (desired.format & 0xFF); /* first byte of format is bits */
	shm->signed8 = (desired.format == AUDIO_S8);
	shm->speed = desired.freq;
	shm->channels = desired.channels;
	tmp = (desired.samples * desired.channels) * 10;
	if (tmp & (tmp - 1))
	{	/* make it a power of two */
		val = 1;
		while (val < tmp)
			val <<= 1;

		tmp = val;
	}
	shm->samples = tmp;
	shm->samplepos = 0;
	shm->submission_chunk = 1;

	Con_Printf ("SDL audio spec  : %d Hz, %d samples, %d channels\n",
			desired.freq, desired.samples, desired.channels);

	driver = SDL_GetCurrentAudioDriver();
	// QVR BEGIN: the default output device as SDL reports it
	{
		char *defname = NULL;
		SDL_AudioSpec defspec;
		memset (&snd_default, 0, sizeof (snd_default));
		SDL_zero (defspec);
#if SDL_VERSION_ATLEAST (2, 24, 0) // (SDL_GetDefaultAudioInfo: older system SDLs, e.g. Ubuntu 22.04's 2.0.20, name the first device)
		if (SDL_GetDefaultAudioInfo (&defname, &defspec, SDL_FALSE) == 0)
		{
			q_strlcpy (snd_default.name, defname ? defname : "(default)", sizeof (snd_default.name));
			snd_default.rate = defspec.freq;
			snd_default.channels = defspec.channels;
			SDL_free (defname);
		}
		else
#else
		(void)defname;
		(void)defspec;
#endif
		{
			device = SDL_GetAudioDeviceName (0, SDL_FALSE);
			q_strlcpy (snd_default.name, device ? device : "(UNKNOWN)", sizeof (snd_default.name));
		}
		device = snd_default.name;
	}
	// QVR END
	q_snprintf(drivername, sizeof(drivername), "%s - %s",
		driver != NULL ? driver : "(UNKNOWN)",
		device != NULL ? device : "(UNKNOWN)");
	buffersize = shm->samples * (shm->samplebits / 8);
	Con_Printf ("SDL audio driver: %s, %d bytes buffer\n", drivername, buffersize);
	if (snd_default.rate) // QVR: the device own rate and channels
		Con_Printf ("SDL audio device: %d Hz, %d channels (the mix's %d Hz %d-bit converted by SDL)\n",
			snd_default.rate, snd_default.channels, shm->speed, shm->samplebits);

	shm->buffer = (unsigned char *) VR_HeapCalloc (1, buffersize); // QVR: the counted heap (vr_alloc_sites)
	if (!shm->buffer)
	{
		SDL_CloseAudioDevice(shm->device); // QVR: SDL2 device id
		shm->device = 0; // QVR
		SDL_QuitSubSystem(SDL_INIT_AUDIO);
		shm = NULL;
		Con_Printf ("Failed allocating memory for SDL audio\n");
		return false;
	}

	SDL_PauseAudioDevice(shm->device, 0); // QVR: SDL2 device id

	return true;
}

// QVR BEGIN: hot-switch the output device without losing loaded sounds or channels
qboolean SNDDMA_Reopen (void)
{
	SDL_AudioSpec desired;
	SDL_AudioDeviceID next;
	const char *want_dev;

	if (!shm || !shm->buffer)
		return false;

	desired = SNDDMA_Spec (shm->speed, shm->samplebits == 8 ? (shm->signed8 ? AUDIO_S8 : AUDIO_U8) : AUDIO_S16SYS);
	want_dev = snd_device.string[0] ? snd_device.string : NULL;
	next = SDL_OpenAudioDevice (want_dev, 0, &desired, NULL, 0);
	if (!next && want_dev)
	{
		Con_Printf ("Couldn't open SDL audio device \"%s\" (%s); keeping current output\n", want_dev, SDL_GetError ());
		return false;
	}
	if (!next)
		return false;

	if (shm->device)
		SDL_CloseAudioDevice (shm->device);
	shm->device = next;
	if (!S_SoundBlocked ()) // the new device starts paused, including when switching while unfocused
		SDL_PauseAudioDevice (shm->device, 0);
	Con_Printf ("SDL audio output switched to: %s\n", want_dev ? want_dev : "(default)");
	return true;
}
// QVR END

int SNDDMA_GetDMAPos (void)
{
	// QVR BEGIN: read samplepos safely under a brief device lock (S_PaintChannels no longer holds the lock)
	int pos;
	SNDDMA_LockBuffer ();
	pos = shm->samplepos;
	SNDDMA_Submit ();
	return pos;
	// QVR END
}

void SNDDMA_Shutdown (void)
{
	if (shm)
	{
		Con_Printf ("Shutting down SDL sound\n");
		SNDDMA_StopCarry (); // QVR
		// QVR BEGIN: close SDL2 audio device id
		if (shm->device)
		{
			SDL_CloseAudioDevice (shm->device);
			shm->device = 0;
		}
		// QVR END
		SDL_QuitSubSystem(SDL_INIT_AUDIO);
		if (shm->buffer)
			VR_HeapFree (shm->buffer); // QVR: the counted heap (vr_alloc_sites)
		shm->buffer = NULL;
		shm = NULL;
	}
}

void SNDDMA_LockBuffer (void)
{
	if (shm && shm->device) // QVR: SDL2 device id
		SDL_LockAudioDevice (shm->device); // QVR
}

void SNDDMA_Submit (void)
{
	if (shm && shm->device) // QVR: SDL2 device id
		SDL_UnlockAudioDevice (shm->device); // QVR
}

void SNDDMA_BlockSound (void)
{
	if (shm && shm->device) // QVR: SDL2 device id
		SDL_PauseAudioDevice (shm->device, 1); // QVR
}

void SNDDMA_UnblockSound (void)
{
	if (shm && shm->device) // QVR: SDL2 device id
		SDL_PauseAudioDevice (shm->device, 0); // QVR
}

