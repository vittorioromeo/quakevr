/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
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

// snd_dma.c -- main control for any streaming sound output device

// QVR BEGIN: includes (the includes rounds: explicit headers for quakedef.h's split)
#include "q_defs.h"
#include <stdlib.h>
#include <string.h>
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "bspfile.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "bgmusic.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "vr/vr_tracy.h"
#include "snd_codec.h"
#include "vr/vr_alloccount.h"
#include "vr/vr_api_host.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_content.h"
#include "cvar_type.h"
// QVR END

static void S_Play (void);
static void S_PlayVol (void);
static void S_SoundList (void);
static void S_Update_ (void);
static void GetSoundtime (void); // QVR: (S_MixLeftToPool)
void S_StopAllSounds (qboolean clear);
static void S_StopAllSoundsC (void);

void S_SetUnderwaterIntensity (float intensity);

// =======================================================================
// Internal sound data & structures
// =======================================================================

channel_t	snd_channels[MAX_CHANNELS];
int		total_channels;
static void S_Cutoffs_f (void); // QVR: snd_cutoffs (below)

static int	snd_blocked = 0;
static qboolean	snd_initialized = false;

static dma_t	sn;
volatile dma_t	*shm = NULL;

vec3_t		listener_origin;
vec3_t		listener_forward;
vec3_t		listener_right;
vec3_t		listener_up;

#include "vr/iw/snd_dma_seats.c" // QVR: splitscreen: the seats' listeners and the desk player's spatialization (moved out as it was)

#define	sound_nominal_clip_dist	1000.0

int		soundtime;	// sample PAIRS
int		paintedtime;	// sample PAIRS

int		s_rawend;
portable_samplepair_t	s_rawsamples[MAX_RAW_SAMPLES];


// QVR: 4096 (was 1024; full: Sys_Error): the sounds known are never freed, and the progs alone name ~400
#define	MAX_SFX		4096
static sfx_t	*known_sfx = NULL;	// hunk allocated [MAX_SFX]
static int	num_sfx;	// QVR: the slots used so far (a forgotten sound's, its name empty, is the next new one's)
#include "vr/iw/snd_dma_sfxlist.c" // QVR: the known sounds pinned, counted and forgotten (moved out as it was)

static sfx_t	*ambient_sfx[NUM_AMBIENTS];

static qboolean	sound_started = false;

cvar_t		bgmvolume = {"bgmvolume", "1", CVAR_ARCHIVE};
cvar_t		sfxvolume = {"volume", "1", CVAR_ARCHIVE}; // QVR: was "0.7" (volname: his default 1.0; vr_cvars.cpp migration 232)

cvar_t		precache = {"precache", "1", CVAR_NONE};
cvar_t		loadas8bit = {"loadas8bit", "0", CVAR_NONE};

cvar_t		sndspeed = {"sndspeed", "11025", CVAR_NONE};
cvar_t		snd_mixspeed = {"snd_mixspeed", "44100", CVAR_NONE};
cvar_t		snd_device = {"snd_device", "", CVAR_ARCHIVE}; // QVR: optional SDL output device name ("" = default)

cvar_t		snd_waterfx = {"snd_waterfx", "1", CVAR_ARCHIVE};

cvar_t		snd_filterquality = {"snd_filterquality", "5", CVAR_ARCHIVE};

static	cvar_t	nosound = {"nosound", "0", CVAR_NONE};
static	cvar_t	ambient_level = {"ambient_level", "0.3", CVAR_NONE};
static	cvar_t	ambient_fade = {"ambient_fade", "100", CVAR_NONE};
static	cvar_t	snd_noextraupdate = {"snd_noextraupdate", "0", CVAR_NONE};
static	cvar_t	snd_show = {"snd_show", "0", CVAR_NONE};
static	cvar_t	_snd_mixahead = {"_snd_mixahead", "0.1", CVAR_ARCHIVE};
static	cvar_t	snd_muteonfocusloss = {"snd_muteonfocusloss", "1", CVAR_ARCHIVE}; // QVR: Ironwail PR 609 (gera)
#include "vr/iw/snd_dma_mixstate.c" // QVR: the pool's mix and the deferred channel calls: cvars and state (moved out as it was)


#include "vr/iw/snd_dma_mixstats.c" // QVR: snd_mixstats (moved out as it was)

static void S_SoundInfo_f (void)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	if (!sound_started || !shm)
	{
		Con_Printf ("sound system not started\n");
		return;
	}

	Con_Printf("%d bit, %s, %d Hz\n", shm->samplebits,
			(shm->channels == 2) ? "stereo" : "mono", shm->speed);
	Con_Printf("%5d samples\n", shm->samples);
	Con_Printf("%5d samplepos\n", shm->samplepos);
	Con_Printf("%5d submission_chunk\n", shm->submission_chunk);
	Con_Printf("%5d total_channels\n", total_channels);
	Con_Printf("%p dma buffer\n", shm->buffer);
}


static void SND_Callback_sfxvolume (cvar_t *var)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	SND_InitScaletable ();
}

// QVR BEGIN: snd_muteonfocusloss turned off while the sound is held (the window without the focus): back at once
// QVR: S_BlockSound has one caller, the window's lost focus (in_sdl.c), and S_UnblockSound never asks the cvar: the
// focus regained frees the sound whatever the cvar was or is. Turned on while the window lacks the focus: from the
// next loss of it.
static void SND_Callback_snd_muteonfocusloss (cvar_t *var)
{
	if (var->value <= 0)
		S_UnblockSound ();
}

static void SND_Callback_snd_device (cvar_t *var)
{
	(void) var;
	if (!sound_started)
		return;
	S_MixJoin ();
	SNDDMA_Reopen ();
}
// QVR END

static void SND_Callback_snd_filterquality (cvar_t *var)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	if (snd_filterquality.value < 1 || snd_filterquality.value > 5)
	{
		Con_Printf ("snd_filterquality must be between 1 and 5\n");
		Cvar_SetQuick (&snd_filterquality, snd_filterquality.default_string);
	}
}

/*
================
S_Startup
================
*/
void S_Startup (void)
{
	if (!snd_initialized)
		return;

	sound_started = SNDDMA_Init(&sn);

	if (!sound_started)
	{
		Con_Printf("Failed initializing sound\n");
	}
	else
	{
		Con_Printf("Audio: %d bit, %s, %d Hz\n", shm->samplebits,
				(shm->channels == 2) ? "stereo" : "mono", shm->speed);
	}
}


/*
================
S_Init
================
*/
void S_Init (void)
{
	int i;

	if (snd_initialized)
	{
		Con_Printf("Sound is already initialized\n");
		return;
	}

	Cvar_RegisterVariable(&nosound);
	Cvar_RegisterVariable(&sfxvolume);
	Cvar_RegisterVariable(&precache);
	Cvar_RegisterVariable(&loadas8bit);
	Cvar_RegisterVariable(&bgmvolume);
	Cvar_RegisterVariable(&ambient_level);
	Cvar_RegisterVariable(&ambient_fade);
	Cvar_RegisterVariable(&snd_noextraupdate);
	Cvar_RegisterVariable(&snd_show);
	Cvar_RegisterVariable(&_snd_mixahead);
	Cvar_RegisterVariable(&snd_muteonfocusloss); // QVR: Ironwail PR 609 (gera)
	// QVR BEGIN: the pool's mix, the deferred starts and the VR sound cvars
	Cvar_RegisterVariable(&snd_mixasync); // QVR
	Cvar_RegisterVariable(&snd_mixasync_lead); // QVR
	Cvar_RegisterVariable(&snd_deferstarts); // QVR
	Cvar_RegisterVariable(&snd_precachenowait); // QVR
	Cvar_RegisterVariable(&snd_mixtrace); // QVR
	Cvar_RegisterVariable(&snd_testclock); // QVR
	Cmd_AddCommand("snd_mixstats", S_MixStats_f); // QVR
	Cmd_AddCommand("snd_cutoffs", S_Cutoffs_f); // QVR: the sounds cut off by others
	// QVR END
	Cvar_RegisterVariable(&sndspeed);
	Cvar_RegisterVariable(&snd_mixspeed);
	Cvar_RegisterVariable(&snd_device); // QVR: optional SDL output device name
	Cvar_RegisterVariable(&snd_filterquality);
	Cvar_RegisterVariable(&snd_waterfx);

	if (safemode || COM_CheckParm("-nosound"))
		return;

	Con_Printf("\nSound Initialization\n");

	Cmd_AddCommand("play", S_Play);
	Cmd_AddCommand("playvol", S_PlayVol);
	Cmd_AddCommand("stopsound", S_StopAllSoundsC);
	Cmd_AddCommand("soundlist", S_SoundList);
	Cmd_AddCommand("soundinfo", S_SoundInfo_f);

	i = COM_CheckParm("-sndspeed");
	if (i && i < com_argc-1)
	{
		Cvar_SetQuick (&sndspeed, com_argv[i + 1]);
	}

	i = COM_CheckParm("-mixspeed");
	if (i && i < com_argc-1)
	{
		Cvar_SetQuick (&snd_mixspeed, com_argv[i + 1]);
	}

	// QVR: no "loading all sounds as 8bit" on a small heap: the heap has no size since nohunk (2026-11-13), and the
	// memsize it read was 0 from then on, so every start loaded the sounds as 8-bit and opened the device as 8-bit
	// unsigned (snd_sdl.c): a -42 dB quantization hiss and crackle under every sound (vr_snd_outtest)

	Cvar_SetCallback(&sfxvolume, SND_Callback_sfxvolume);
	Cvar_SetCallback(&snd_filterquality, &SND_Callback_snd_filterquality);
	Cvar_SetCallback(&snd_muteonfocusloss, &SND_Callback_snd_muteonfocusloss); // QVR
	Cvar_SetCallback(&snd_device, &SND_Callback_snd_device); // QVR: hot-switch SDL output device

	SND_InitScaletable ();

	known_sfx = (sfx_t *) Hunk_AllocName (MAX_SFX*sizeof(sfx_t), "sfx_t");
	num_sfx = 0;

	snd_initialized = true;

	S_Startup ();
	if (sound_started == 0)
		return;

// provides a tick sound until washed clean
//	if (shm->buffer)
//		shm->buffer[4] = shm->buffer[5] = 0x7f;	// force a pop for debugging

	ambient_sfx[AMBIENT_WATER] = S_PrecacheSound ("ambience/water1.wav");
	ambient_sfx[AMBIENT_SKY] = S_PrecacheSound ("ambience/wind2.wav");

	S_CodecInit ();

	S_StopAllSounds (true);
}


// =======================================================================
// Shutdown sound engine
// =======================================================================
void S_Shutdown (void)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	if (!sound_started)
		return;

	sound_started = 0;
	snd_blocked = 0;

	S_CodecShutdown();

	SNDDMA_Shutdown();
	shm = NULL;
}


// =======================================================================
// Load a sound
// =======================================================================

/*
==================
S_FindName

==================
*/
static sfx_t *S_FindName (const char *name, qboolean pin) // QVR: pinned: never forgotten (S_ForgetGameSounds)
{
	int		i;
	sfx_t	*sfx;

	if (!name)
		Sys_Error ("S_FindName: NULL");

	if (strlen(name) >= MAX_QPATH)
		Sys_Error ("Sound name too long: %s", name);

// see if already loaded
	// QVR BEGIN: by its name's hash (was a compare with every name); a forgotten sound slot is the next new one
	i = S_SfxSlot (name);
	if (i >= 0)
	{
		sfx_pinned[i] |= pin; // pinned: never forgotten
		return &known_sfx[i];
	}

	i = S_SfxTakeSlot ();
	if (i < 0)
		Sys_Error ("S_FindName: out of sfx_t");

	S_MixCheckAt (__FILE__, __LINE__); // a slot named only joined (S_PrecacheLoaded; a development build ends here)
	sfx = &known_sfx[i];
	q_strlcpy (sfx->name, name, sizeof(sfx->name));
	S_SfxLink (i); // found by its name from now on
	// QVR END
	sfx->mixgen = 0; // QVR: soundmix: its categories looked up again (a slot renamed)
	sfx->mixpeak = 0.f; // QVR: soundmix
	sfx_pinned[i] = pin; // QVR: pinned: never forgotten

	return sfx;
}

#include "vr/iw/snd_dma_forget.c" // QVR: a game switch forgets the old game's sounds (moved out as it was)


/*
==================
S_TouchSound

==================
*/
void S_TouchSound (const char *name)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	sfx_t	*sfx;

	if (!sound_started)
		return;

	sfx = S_FindName (name, false); // QVR: not pinned: a game sound
	Cache_Check (&sfx->cache);
}

/*
==================
S_PrecacheSound

==================
*/
// QVR BEGIN: a precache of a sound already loaded: its name looked up, without the mix's join (snd_precachenowait)
/* The pool's mix (S_MixKick .. S_MixJoin) reads the table only through the channels: a channel's sfx_t and its
 * samples (Cache_Peek of sfx->cache, S_LoadSound off the main thread); it writes neither. The main thread alone writes
 * the table, and only joined: S_FindName names a slot (num_sfx, a name), S_LoadSound allocates the samples (the
 * cache pointer), S_ForgetGameSounds and Cache_Free clear them. A sound in the table and loaded needs none of that:
 * this reads the names (which nothing changes while the mix runs) and the cache pointer (set once, never moved: the
 * cache is plain heap blocks, zone.c), and writes only sfx_pinned (the main thread's own: the mixer never reads it).
 * Anything else (a new name, a sound not loaded, a slot reused) returns NULL: S_PrecacheSoundPinned joins and loads, as
 * before. The same table and samples either way, so the same mix (vr_snd_precache_test checks it under a fight). */
static sfx_t *S_PrecacheLoaded (const char *name, qboolean pin)
{
	int	i;

	if (!snd_precachenowait.value || !name || strlen (name) >= MAX_QPATH || !VR_OnMainThread ())
		return NULL; // (S_FindName's errors as before)
	i = S_SfxSlot (name);
	if (i < 0 || (precache.value && !Cache_Check (&known_sfx[i].cache)))
		return NULL; // (not loaded: the join and the load)
	sfx_pinned[i] |= pin;
	snd_precachenowaits++;
	snd_precachenowaitsposted += snd_mixstats.posted;
	return &known_sfx[i];
}

// QVR: the sound named is in the table and loaded (a look, the main thread's: vr_snd_precache_test's new sounds)
qboolean S_SoundLoaded (const char *name)
{
	const int	i = S_SfxSlot (name);

	return i >= 0 && Cache_Check (&known_sfx[i].cache) != NULL;
}
// QVR END

static sfx_t *S_PrecacheSoundPinned (const char *name, qboolean pin) // QVR: S_PrecacheSound pins (below)
{
	sfx_t	*sfx;

	// QVR BEGIN: a sound already loaded: no wait for the pool's mix (S_PrecacheLoaded); else joined, as before
	sfx = sound_started && !nosound.value ? S_PrecacheLoaded (name, pin) : NULL;
	if (sfx)
		return sfx;
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	// QVR END

	if (!sound_started || nosound.value)
		return NULL;

	sfx = S_FindName (name, pin); // QVR: pinned or not

// cache it in
	if (precache.value)
		S_LoadSound (sfx);

	return sfx;
}

// QVR BEGIN: the pointer may be kept for good (the engine's, the VR code's sounds): never forgotten
sfx_t *S_PrecacheSound (const char *name)
{
	return S_PrecacheSoundPinned (name, true);
}

// QVR: a game's sound (the map's precache list, cl.sound_precache), forgotten at a game switch (S_ForgetGameSounds)
sfx_t *S_PrecacheGameSound (const char *name)
{
	return S_PrecacheSoundPinned (name, false);
}

// QVR END

//=============================================================================

#include "vr/iw/snd_dma_cutoffs.c" // QVR: snd_cutoffs, the sounds a new one cut off (moved out as it was)

// QVR BEGIN: whether the channel plays a loop (its sample has a cue point)
static qboolean S_ChannelLoops (const channel_t *ch)
{
	const sfxcache_t *sc = ch->sfx ? (const sfxcache_t *) Cache_Peek (&ch->sfx->cache) : NULL;
	return sc && sc->loopstart >= 0;
}
// QVR END

/*
=================
SND_PickChannel

picks a channel based on priorities, empty slots, number of channels
=================
*/
channel_t *SND_PickChannel (int entnum, int entchannel)
{
	int	ch_idx;
	int	first_to_die;
	int	life_left;

// Check for replacement sound, or find the best one to replace
	first_to_die = -1;
	life_left = 0x7fffffff;
	for (ch_idx = NUM_AMBIENTS; ch_idx < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; ch_idx++)
	{
		// QVR: nor a local sound (-1: S_LocalSound's, the menus', the gadgets'), which took the player's first channel,
		// whatever played on it (a hard landing's "hnng" cut off by a menu's click; archive/ROUND22.md, "Sounds cut off: the audit")
		if (!S_AUTOCHANNEL (entchannel) && entchannel != -1	// channel 0 never overrides (QVR: nor the hands')
			&& snd_channels[ch_idx].entnum == entnum
			&& snd_channels[ch_idx].entchannel == entchannel) // QVR: was || entchannel == -1 (see above)
		{	// always override sound from same entity
			first_to_die = ch_idx;
			break;
		}

		// don't let monster sounds override player sounds
		if (snd_channels[ch_idx].entnum == cl.viewentity && entnum != cl.viewentity && snd_channels[ch_idx].sfx)
			continue;

		// QVR BEGIN: a loop out of hearing isn't painted, so its end lies ever further back: the first to die, though
		// channels were free, and silent for good once you came near again (an armed ogre's chainsaw). Loops go last
		{
			int life = snd_channels[ch_idx].end - paintedtime;
			if (S_ChannelLoops (&snd_channels[ch_idx]))
				life = q_max (life, 0) / 2 + 0x3fffffff;
			else
				life = q_min (life, 0x3ffffffe);
			if (life < life_left)
			{
				life_left = life;
				first_to_die = ch_idx;
			}
		}
		// QVR END
	}

	if (first_to_die == -1)
		return NULL;

	return &snd_channels[first_to_die];
}

/*
=================
SND_Spatialize

spatializes a channel
=================
*/
static void SND_SpatializeOne (channel_t *ch); // QVR: SND_Spatialize: each seat listener (below)
// QVR BEGIN: soundmix: the Sound Mixer's gain (vr/vr_soundmix.cpp)
static void SND_SpatializeSeats (channel_t *ch); // QVR: soundmix (below)

// QVR: soundmix: the player's own sound (his entity's; a seat's player's in splitscreen, the desk player's): the Sound
// Mixer's "when the player plays it" category (quakevr/data/sound_categories.txt)
int S_ChannelOwn (const channel_t *ch)
{
	int i;
	if (ch->entnum <= 0)
		return 0;
	if (ch->entnum == S_ListenerEntity ())
		return 1;
	for (i = 0; i < snd_seatlisteners; i++)
		if (ch->entnum == snd_seatent[i])
			return 1;
	return snd_deskmode && ch->entnum == snd_desk.ent;
}

// QVR: soundmix: the listener's own entity (the view entity; 0 none): the mixer's own examples
int S_ListenerEntity (void)
{
	return cl.viewentity;
}

// QVR: soundmix: the volumes at the ear times the channel's category's gain (the Sound Mixer, vr/vr_soundmix.cpp); the
// painters cap an 8-bit sound at full times it (S_CHAN8CAP), as they capped it at full. Each frame (S_Update), so a
// loop follows the slider; the spatial voices read mixgain (vr/vr_audio.cpp channelInput): dry and reverb together.
void SND_Spatialize (channel_t *ch)
{
	float g;
	SND_SpatializeSeats (ch);
	g = VR_SndMixGain (ch);
	ch->mixgain = g;
	if (g == 1.f)
		return;
	ch->leftvol = (int) (ch->leftvol * g);
	ch->rightvol = (int) (ch->rightvol * g);
}
// QVR END

static void SND_SpatializeSeats (channel_t *ch)
// QVR BEGIN: splitscreen: seats in tiles: from each seat's listener, the loudest kept (the nearest...
{
	// QVR: splitscreen: seats in tiles: from each seat's listener, the loudest kept (the nearest seat hears it best)
	if (snd_seatlisteners > 1)
	{
		vec3_t	org, right;
		int		i, left = 0, rgt = 0;
		for (i = 0; i < snd_seatlisteners; i++)
		{
			if (ch->entnum > 0 && ch->entnum == snd_seatent[i])
			{
				ch->leftvol = ch->rightvol = ch->master_vol; // (a seat's own player's sound)
				ch->seatwater = snd_seatwater[i];
				ch->seat = snd_seatidx[i]; // (seatlocal: his alone: his pain, his shots, his steps rumble his pad)
				return;
			}
		}
		VectorCopy (listener_origin, org);
		VectorCopy (listener_right, right);
		ch->seatwater = 0;
		for (i = 0; i < snd_seatlisteners; i++)
		{
			VectorCopy (snd_seatorg[i], listener_origin);
			VectorCopy (snd_seatright[i], listener_right);
			SND_SpatializeOne (ch);
			if (ch->leftvol + ch->rightvol > left + rgt)
			{
				left = ch->leftvol;
				rgt = ch->rightvol;
				ch->seatwater = snd_seatwater[i]; // (muffled as the seat hearing it best hears it)
				ch->seat = snd_seatidx[i];
			}
		}
		VectorCopy (org, listener_origin);
		VectorCopy (right, listener_right);
		ch->leftvol = left;
		ch->rightvol = rgt;
		return;
	}
	ch->seat = -1;
	SND_SpatializeOne (ch);
}

static void SND_SpatializeOne (channel_t *ch)
// QVR END
{
	vec_t	dot;
	vec_t	dist;
	vec_t	lscale, rscale, scale;
	vec3_t	source_vec;

	if (VR_SndSpatialize (ch)) // QVR: a hand's sound from the hand; a sound following its entity
		return;

// anything coming from the view entity will always be full volume
	if (ch->entnum == S_ListenerEntity ()) // QVR: soundmix: (the view entity read in one place)
	{
		ch->leftvol = ch->master_vol;
		ch->rightvol = ch->master_vol;
		return;
	}

// calculate stereo seperation and distance attenuation
	VectorSubtract(ch->origin, listener_origin, source_vec);
	dist = VectorNormalize(source_vec) * ch->dist_mult;
	dot = DotProduct(listener_right, source_vec);

	if (shm->channels == 1)
	{
		rscale = 1.0;
		lscale = 1.0;
	}
	else
	{
		rscale = 1.0 + dot;
		lscale = 1.0 - dot;
	}

// add in distance effect
	scale = (1.0 - dist) * rscale;
	ch->rightvol = (int) (ch->master_vol * scale);
	if (ch->rightvol < 0)
		ch->rightvol = 0;

	scale = (1.0 - dist) * lscale;
	ch->leftvol = (int) (ch->master_vol * scale);
	if (ch->leftvol < 0)
		ch->leftvol = 0;
}


// =======================================================================
// Start a sound effect
// =======================================================================

void S_StartSound (int entnum, int entchannel, sfx_t *sfx, vec3_t origin, float fvol, float attenuation)
{
	// QVR BEGIN: the channel calls deferred while the pool's mix runs
	S_StartSoundPitch (entnum, entchannel, sfx, origin, fvol, attenuation, 1.f);
}

#include "vr/iw/snd_dma_defer.c" // QVR: the channel calls deferred while the pool's mix runs (moved out as it was)

void S_StartSoundPitch (int entnum, int entchannel, sfx_t *sfx, vec3_t origin, float fvol, float attenuation, float pitch)
{
	// QVR: splitscreen: a seat not drawn starts no sound; seats in tiles: a sound every seat's client reads (the server's
	// to all in hearing) started once, by the first seat to read it this frame (heard from every seat's listener)
	if (!CL_SeatEffectFirst (SEATFX_SOUND, (sfx ? (int) (sfx - known_sfx) : -1) * 8192 + entnum * 8 + (entchannel & 7), origin))
		return;
	// QVR END

	if (!sound_started)
		return;

	if (!sfx)
		return;

	if (nosound.value)
		return;

	// QVR BEGIN: a player's voice sound in his own voice, not this client's (mpsync: vr_voice.cpp)
	sfx = VR_SndVoiceOf (entnum, sfx);

	// the sounds heard, for vr_mp_near (MP_PLAN.md, sync audit)
	VR_MpHeardSound (entnum, entchannel, sfx->name, origin); // QVR: the sounds heard, for vr_mp_near (MP_PLAN.md, sync audit)

	if (!VR_SndShot (entnum, entchannel, sfx, origin, &fvol, attenuation, &pitch)) // QVR: a shot varied, its layers started; an empty gun's click (vr/vr_gunsfx.cpp)
		return;

	if (S_Defer (SND_DEFER_START, entnum, entchannel, sfx, origin, fvol, attenuation, pitch)) // QVR: the mix running: queued
		return;
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first (and the calls queued before this one made)
	S_StartChannel (entnum, entchannel, sfx, origin, fvol, attenuation, pitch);
}

// QVR: S_StartSoundPitch's channel (the mix joined): its checks before it, made when it was called
static void S_StartChannel (int entnum, int entchannel, sfx_t *sfx, vec3_t origin, float fvol, float attenuation, float pitch)
{
	channel_t	*target_chan, *check;
	sfxcache_t	*sc;
	sfx_t		*old_sfx;
	vec3_t		old_origin;
	float		old_vol;
	float		old_atten;
	int			ch_idx;
	int			skip;

	if (!sound_started || !sfx)
		return; // (stopped while it waited)

	// QVR END
// pick a channel to play on
	target_chan = SND_PickChannel(entnum, entchannel);
	if (!target_chan)
		return;
	if (target_chan->sfx && target_chan->end > paintedtime) // QVR: a sound still playing cut off (snd_cutoffs)
		S_CountCutoff (target_chan, entnum, entchannel, sfx);

// keep track of the old sound playing on this channel (for demo rewinding)
	old_sfx = NULL;
	VectorCopy (origin, old_origin);
	old_vol = fvol;
	old_atten = attenuation;
	if (entnum > 0 && entchannel > 0 && !S_AUTOCHANNEL (entchannel) && target_chan->entnum == entnum && target_chan->entchannel == entchannel) // QVR: an auto channel never overrides
	{
		old_sfx = target_chan->sfx;
		VectorCopy (target_chan->origin, old_origin);
		old_vol = target_chan->master_vol;
		old_atten = target_chan->dist_mult * sound_nominal_clip_dist;
	}

// spatialize
	memset (target_chan, 0, sizeof(*target_chan));
	VectorCopy(origin, target_chan->origin);
	target_chan->dist_mult = attenuation / sound_nominal_clip_dist;
	target_chan->master_vol = (int) (fvol * 255);
	target_chan->entnum = entnum;
	target_chan->entchannel = entchannel;
	SND_Spatialize(target_chan);
	S_SpatializeDesk (target_chan); // QVR: mixedseats

	// QVR BEGIN: (audible to the desk player too) an entity's loop started out of hearing is kept, silent: heard once you
	// come near (dropped before, an armed ogre's chainsaw met on your way never idled). Its next sound or stop ends it
	if (!target_chan->leftvol && !target_chan->rightvol && !target_chan->deskleft && !target_chan->deskright &&
		(entnum <= 0 || entchannel <= 0 || S_AUTOCHANNEL (entchannel) || !(sc = S_LoadSound (sfx)) || sc->loopstart < 0))
		return;		// not audible at all
	// QVR END

// new channel
	sc = S_LoadSound (sfx);
	if (!sc)
	{
		target_chan->sfx = NULL;
		return;		// couldn't load the sound's data
	}

// if this is a looping sound and we're not rewinding, keep track of the previous sound playing
// on the same ent/channel so that when we do rewind past this frame we start playing it instead
	if (cls.demoplayback && cls.demospeed > 0.f && sc->loopstart != -1)
		CL_AddDemoRewindSound (entnum, entchannel, old_sfx, old_origin, old_vol, old_atten);

	target_chan->sfx = sfx;
	// QVR BEGIN: soundmix: its category's gain, which SND_Spatialize above couldn't know (the channel had no sfx yet): a
	// mix may paint it before S_Update looks at it again
	target_chan->mixgain = VR_SndMixGain (target_chan);
	target_chan->leftvol = (int) (target_chan->leftvol * target_chan->mixgain);
	target_chan->rightvol = (int) (target_chan->rightvol * target_chan->mixgain);
	target_chan->deskleft = (int) (target_chan->deskleft * target_chan->mixgain);
	target_chan->deskright = (int) (target_chan->deskright * target_chan->mixgain);
	// QVR END
	target_chan->pos = 0.0;
	target_chan->end = paintedtime + sc->length;
	// QVR BEGIN: its playback rate (snd_mix.c paints it at it; the voices read at it, vr/vr_audio.cpp)
	pitch = CLAMP (SND_PITCH_MIN, pitch, SND_PITCH_MAX);
	if (pitch != 1.f) // QVR: its playback rate (snd_mix.c paints it at it; the voices read at it, vr/vr_audio.cpp)
	{
		target_chan->pitch = pitch;
		target_chan->end = paintedtime + (int) (sc->length / pitch);
		target_chan->resampled = 1;
	}
	VR_SndHold (target_chan); // (after the test above: a loop started while the world stands is kept, silent)
	// QVR END

// if an identical sound has also been started this frame, offset the pos
// a bit to keep it from just making the first one louder
	check = &snd_channels[NUM_AMBIENTS];
	for (ch_idx = NUM_AMBIENTS; ch_idx < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; ch_idx++, check++)
	{
		if (check == target_chan)
			continue;
		if (check->sfx == sfx && !check->pos)
		{
			/*
			skip = rand () % (int)(0.1 * shm->speed);
			if (skip >= target_chan->end)
				skip = target_chan->end - 1;
			*/
			/* LordHavoc: fixed skip calculations */
			skip = 0.1 * shm->speed; /* 0.1 * sc->speed */
			if (skip > sc->length)
				skip = sc->length;
			if (skip > 0)
				skip = rand() % skip;
			target_chan->pos += skip;
			target_chan->end -= skip;
			break;
		}
	}
	VR_SndStarted (target_chan); // QVR: spatial audio (vr/vr_audio.cpp)
}

void S_StopSound (int entnum, int entchannel)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	int	i;

	// QVR BEGIN: every dynamic channel, each match (doorloop). It read 0 .. MAX_DYNAMIC_CHANNELS-1: the ambient
	// channels, and never the last NUM_AMBIENTS dynamic ones, so a loop that had landed on one of those (the channels
	// are taken least recently used first: any, after a fight) played on for ever after its stop (a door blown off
	// while it moved).
	for (i = NUM_AMBIENTS; i < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; i++)
	{
		if (snd_channels[i].entnum == entnum
			&& snd_channels[i].entchannel == entchannel)
		{
			snd_channels[i].end = 0;
			snd_channels[i].sfx = NULL; // QVR: and no return: each match
		}
	}
	// QVR END
}

void S_StopAllSounds (qboolean clear)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	int		i;

	if (!sound_started)
		return;

	total_channels = MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS;	// no statics

	for (i = 0; i < MAX_CHANNELS; i++)
	{
		if (snd_channels[i].sfx)
			snd_channels[i].sfx = NULL;
	}

	memset(snd_channels, 0, MAX_CHANNELS * sizeof(channel_t));
	VR_SndStopAll (); // QVR: spatial audio's voices let go of the channels (vr_audio.cpp)

	if (clear)
		S_ClearBuffer ();
}

static void S_StopAllSoundsC (void)
{
	SNDDMA_StopCarry (); // QVR
	S_StopAllSounds (true);
}

void S_ClearBuffer (void)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	int		clear;

	if (!sound_started || !shm)
		return;

	S_ClearFilteredLevels ();
	SNDDMA_LockBuffer ();
	if (! shm->buffer)
	{ // QVR BEGIN: unlock audio device on early return
		SNDDMA_Submit ();
		return;
	} // QVR END

	s_rawend = 0;
	S_RawClear (); // QVR: reset music resampler phase

	if (shm->samplebits == 8 && !shm->signed8)
		clear = 0x80;
	else
		clear = 0;

	memset (shm->buffer, clear, shm->samples * shm->samplebits / 8);
	memset (s_rawsamples, 0, sizeof (s_rawsamples));

	SNDDMA_Submit ();
}


/*
=================
S_StaticSound
=================
*/
void S_StaticSound (sfx_t *sfx, vec3_t origin, float vol, float attenuation)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	channel_t	*ss;
	sfxcache_t		*sc;

	if (CL_SeatHeadless ()) // QVR: splitscreen: a headless seat starts no sound (phase 8: a listener each)
		return;

	if (!sfx)
		return;

	if (total_channels == MAX_CHANNELS)
	{
		Con_Printf ("total_channels == MAX_CHANNELS\n");
		return;
	}

	ss = &snd_channels[total_channels];
	total_channels++;

	sc = S_LoadSound (sfx);
	if (!sc)
		return;

	if (sc->loopstart == -1)
	{
		Con_Printf ("Sound %s not looped\n", sfx->name);
		return;
	}

	ss->sfx = sfx;
	VectorCopy (origin, ss->origin);
	ss->master_vol = (int)vol;
	ss->dist_mult = (attenuation / 64) / sound_nominal_clip_dist;
	ss->end = paintedtime + sc->length;

	SND_Spatialize (ss);
	S_SpatializeDesk (ss); // QVR: mixedseats
}


//=============================================================================

/*
===================
S_UnderwaterIntensityForContents
===================
*/
static float S_UnderwaterIntensityForContents (int contents)
{
	switch (contents)
	{
		case CONTENTS_WATER:
		case CONTENTS_SLIME:
		case CONTENTS_LAVA:
			return 1.f;
		default:
			return 0.f;
	}
}

#include "vr/iw/snd_dma_seatambient.c" // QVR: splitscreen: the ambient sounds and water at each seat's leaf (moved out as it was)

/*
===================
S_UpdateAmbientSounds
===================
*/
static void S_UpdateAmbientSounds (void)
{
	mleaf_t			*l;
	int				ambient_channel;
	channel_t		*chan;
	float			vol, underwater;
	static float	levels[NUM_AMBIENTS];
	// QVR BEGIN: both outputs sample the same map. Cache the listener leaves for this update only.
	mleaf_t			*leaves[MAX_SPLITSEATS];
	qmodel_t		*world = cl.worldmodel;
	snd_desk.water = 0;
	// QVR END

// no ambients when disconnected
	if (cls.state != ca_connected || !world) // QVR
	{
		memset (levels, 0, sizeof (levels));
		S_SetUnderwaterIntensity (0.f);
		return;
	}

// calc ambient sound levels
	l = Mod_PointInLeaf (listener_origin, world); // QVR
	// QVR BEGIN: the second output has its own listener in the same world.
	if (snd_deskmode == 2)
	{
		const mleaf_t *desk = Mod_PointInLeaf (snd_desk.org, world);
		snd_desk.water = desk && S_UnderwaterIntensityForContents (desk->contents) > 0.f;
	}
	// QVR END
	// QVR BEGIN: splitscreen phase 8: the mix unfiltered, each channel muffled as its seat hears it...
	S_SeatsWater (world, leaves);
	if (snd_seatlisteners > 1)
		underwater = 0.f; // QVR: splitscreen phase 8: the mix unfiltered, each channel muffled as its seat hears it (snd_mix.c)
	else if (cl.forceunderwater)
	// QVR END
		underwater = 1.f;
	else if (l)
		underwater = S_UnderwaterIntensityForContents (l->contents);
	else
		underwater = 0.f;
	S_SetUnderwaterIntensity (underwater);
	if (!l || !ambient_level.value)
	{
		for (ambient_channel = 0; ambient_channel < NUM_AMBIENTS; ambient_channel++)
			snd_channels[ambient_channel].sfx = NULL;
		memset (levels, 0, sizeof (levels));
		return;
	}

	for (ambient_channel = 0; ambient_channel < NUM_AMBIENTS; ambient_channel++)
	{
		chan = &snd_channels[ambient_channel];
		chan->sfx = ambient_sfx[ambient_channel];

		vol = (int) (ambient_level.value * S_SeatsAmbient (l, leaves, ambient_channel, &chan->seatwater)); // QVR: (splitscreen: the loudest seat's)
		if (vol < 8.f)
			vol = 0.f;
		else if (vol > 255.f)
			vol = 255.f;

	// don't adjust volume too fast
		if (levels[ambient_channel] < vol)
		{
			levels[ambient_channel] += host_frametime * ambient_fade.value;
			if (levels[ambient_channel] > vol)
				levels[ambient_channel] = vol;
		}
		else if (levels[ambient_channel] > vol)
		{
			levels[ambient_channel] -= host_frametime * ambient_fade.value;
			if (levels[ambient_channel] < vol)
				levels[ambient_channel] = vol;
		}

		chan->leftvol = chan->rightvol = chan->master_vol = (int) levels[ambient_channel];
		chan->mixgain = VR_SndMixGain (chan); // QVR: soundmix: the place's own sounds (ambient: water, wind, slime, lava)
		chan->leftvol = chan->rightvol = (int) (chan->master_vol * chan->mixgain); // QVR: soundmix
		chan->seat = -1; // QVR: seatlocal: the place's own (wind, water): no seat's pad rumbles with it
	}
}


/*
===================
S_RawSamples		(from QuakeII)

Streaming music support. Byte swapping
of data must be handled by the codec.
Expects data in signed 16 bit, or unsigned
8 bit format.
===================
*/
#include "vr/iw/snd_dma_rawinterp.c" // QVR: linear-interpolated streaming music resampling with persistent phase

void S_RawSamples (int samples, int rate, int width, int channels, byte *data, float volume)
{
	// QVR BEGIN: join mix pool and use persistent-phase linear interpolation (snd_dma_rawinterp.c)
	S_MixJoin ();
	S_RawSamplesInterp (samples, rate, width, channels, data, volume);
	// QVR END
}

#include "vr/iw/snd_dma_mixpool.c" // QVR: whether S_Update leaves its paint to the pool's mix (moved out as it was)

/*
============
S_Update

Called once each time through the main loop
============
*/
void S_Update (vec3_t origin, vec3_t forward, vec3_t right, vec3_t up)
{
	// QVR BEGIN: the pool's mix (S_MixKick) done first; update click-free music gain target; snd_mixtrace
	S_MixJoin ();
	S_SetMusicTarget (BGM_DesiredGain ());
	const double	ut0 = snd_mixtrace.value > 0.f ? Sys_DoubleTime () : 0.0;
	double		ut1 = 0.0, ut2 = 0.0;
	// QVR END
	VR_TRACY_SCOPE("Audio update");
	int			i, j;
	int			total;
	channel_t	*ch;
	channel_t	*combine;

	if (!sound_started || (snd_blocked > 0))
		return;

	// QVR BEGIN: (GetSoundtime may run on the pool: told here, on the main thread)
	if (snd_wraps_told != snd_wraps) // QVR: (GetSoundtime may run on the pool: told here, on the main thread)
	{
		snd_wraps_told = snd_wraps;
		Con_Printf ("Sound: the sample counter wrapped (%d now)\n", paintedtime);
	}

	// QVR END
	VectorCopy(origin, listener_origin);
	VectorCopy(forward, listener_forward);
	VectorCopy(right, listener_right);
	VectorCopy(up, listener_up);
	// QVR BEGIN: splitscreen (0: one listener)
	snd_seatlisteners = CL_SeatListeners (snd_seatorg, snd_seatright, snd_seatent, snd_seatidx); // QVR: splitscreen (0: one listener)
	VR_SndListener (listener_origin, listener_forward, listener_right, listener_up); // QVR: the head (vr/vr_audio.cpp)
	if (ut0 > 0.0) // QVR
		ut1 = Sys_DoubleTime ();
	// QVR: mixedseats: the desk player's listener (none while seats share tiles: the splitscreen rule above has them)
	snd_deskmode = snd_seatlisteners > 1 ? 0 : VR_DeskAudioMode ();
	if (snd_deskmode && !CL_DeskListener (snd_desk.org, snd_desk.right, &snd_desk.ent))
		snd_deskmode = 0;
	snd_desk.level = VR_DeskAudioLevel ();
	// QVR END

// update general area ambient sound sources
	VR_SndHoldStep (); // QVR: hold world loops on both outputs, including map ambience
	S_UpdateAmbientSounds ();
	// QVR BEGIN: (his own output: the ambience as the headset's; shared: heard once)
	for (i = 0; i < NUM_AMBIENTS; i++) // QVR: (his own output: the ambience as the headset's; shared: heard once)
	{
		snd_channels[i].deskleft = snd_deskmode == 2 ? snd_channels[i].leftvol : 0;
		snd_channels[i].deskright = snd_deskmode == 2 ? snd_channels[i].rightvol : 0;
		VR_SndHold (&snd_channels[i]); // QVR: pause the ambient pair with the rest of the world
	}
	// QVR END

	combine = NULL;

// update spatialization for static and dynamic sounds
	ch = snd_channels + NUM_AMBIENTS;
	for (i = NUM_AMBIENTS; i < total_channels; i++, ch++)
	{
		if (!ch->sfx)
			continue;
		SND_Spatialize(ch);	// respatialize channel
		S_SpatializeDesk (ch); // QVR: mixedseats (before the static sounds are combined below: the headset's own volumes)
		VR_SndHold (ch); // QVR
		if (!ch->leftvol && !ch->rightvol)
			continue;

	// try to combine static sounds with a previous channel of the same
	// sound effect so we don't mix five torches every frame

		if (i >= MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS && !VR_SndKeepStatics ()) // QVR: spatial audio places each
		{
		// see if it can just use the last one
			if (combine && combine->sfx == ch->sfx)
			{
				combine->leftvol += ch->leftvol;
				combine->rightvol += ch->rightvol;
				ch->leftvol = ch->rightvol = 0;
				continue;
			}
		// search for one
			combine = snd_channels + MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS;
			for (j = MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS; j < i; j++, combine++)
			{
				if (combine->sfx == ch->sfx)
					break;
			}

			if (j == total_channels)
			{
				combine = NULL;
			}
			else
			{
				if (combine != ch)
				{
					combine->leftvol += ch->leftvol;
					combine->rightvol += ch->rightvol;
					ch->leftvol = ch->rightvol = 0;
				}
				continue;
			}
		}
	}
	VR_SndMixMeter (); // QVR: soundmix: the Sound Mixer's meters (vr/vr_soundmix.cpp)

//
// debugging output
//
	if (snd_show.value)
	{
		total = 0;
		ch = snd_channels;
		for (i = 0; i < total_channels; i++, ch++)
		{
			if (ch->sfx && (ch->leftvol || ch->rightvol) )
			{
				sfxcache_t *sc = (sfxcache_t *) Cache_Check (&ch->sfx->cache);
				if (snd_show.value >= 2.f)
				// QVR BEGIN: where it plays from, and a hand's sound's hand (vr/vr_audio.cpp handOf)
				{
					// QVR: where it plays from, and a hand's sound's hand (vr/vr_audio.cpp handOf)
					vec3_t	hand, d, head;
					int	h = VR_SndHandOf (ch, hand);
					char	extra[128] = "";
					if (h >= 0)
					{
						VectorSubtract (listener_origin, ch->origin, head);
						VectorSubtract (hand, ch->origin, d);
						q_snprintf (extra, sizeof (extra), " | %s hand %.0f %.0f %.0f (%.1f off; the head %.1f)", h ? "off" : "main",
							hand[0], hand[1], hand[2], VectorLength (d), VectorLength (head));
					}
					Con_SafePrintf ("L:%3i R:%3i | ENT:%5i CH:%3i | %s%s | pitch %.3f | at %.0f %.0f %.0f%s\n",
						ch->leftvol, ch->rightvol, ch->entnum, ch->entchannel, ch->sfx->name, sc && sc->loopstart >= 0 ? " [L]" : "",
						S_CHANPITCH (ch), ch->origin[0], ch->origin[1], ch->origin[2], extra);
				}
				// QVR END
				total++;
			}
		}

		Con_Printf ("----(%i)----\n", total);
	}

// add raw data from streamed samples
//	BGM_Update();	// moved to the main loop just before S_Update ()

// mix some sound
	if (ut0 > 0.0) // QVR
		ut2 = Sys_DoubleTime ();
	if (!S_MixLeftToPool ()) // QVR: the pool's mix paints it (snd_mixasync_lead)
		S_Update_();
	// QVR BEGIN: snd_mixtrace: the frame's own update (the main thread's), when it took that long
	if (ut0 > 0.0)
	{
		const double ut3 = Sys_DoubleTime ();
		if ((ut3 - ut0) * 1000.0 >= snd_mixtrace.value)
			Con_Printf ("mixtrace update %.2f ms: listener %.2f, %d channels %.2f, paint %.2f\n", (ut3 - ut0) * 1000.0,
				(ut1 - ut0) * 1000.0, total_channels, (ut2 - ut1) * 1000.0, (ut3 - ut2) * 1000.0);
	}
	// QVR END
}

#include "vr/iw/snd_dma_soundtime.c" // QVR: the sample counter rebased and the wrap test's jump (moved out as it was)

static void GetSoundtime (void)
{
	// QVR: was static buffers, oldsamplepos (snd_buffers, snd_oldsamplepos: file scope)
	int		samplepos;
	int		fullsamples;
	int		keep; // QVR: the raw rings kept on a wrap (below)

	fullsamples = shm->samples / shm->channels;

	// QVR BEGIN: snd_testclock: the frames run are the clock (a test's: the same samples painted in every run)
	if (snd_testclock.value > 0.f)
	{
		if (snd_testclock_base < 0) // (switched on: from what is painted so far, so every run starts with the same lead)
		{
			snd_testclock_base = paintedtime;
			snd_testclock_frame = host_framecount;
		}
		soundtime = snd_testclock_base
			+ (int) ((double) (host_framecount - snd_testclock_frame) * shm->speed / snd_testclock.value);
		return;
	}
	snd_testclock_base = -1;
	// QVR END

// it is possible to miscount buffers if it has wrapped twice between
// calls to S_Update.  Oh well.
	samplepos = SNDDMA_GetDMAPos();

	if (samplepos < snd_oldsamplepos) // QVR: file scope (was a static)
	{
		snd_buffers++;	// buffer wrapped // QVR: file scope (was a static)

		if (paintedtime > 0x40000000)
		{	// time to chop things off to avoid 32 bit limits
			// QVR BEGIN: was S_StopAllSounds after paintedtime = fullsamples: every sound stopped, the static ones (torches,
			// lava) for good after ~6h45m of play (vkQuake 03fa1ce8 kept the looping statics, restarted). Here all
			// counts move back by whole DMA buffers (soundtime, the output's place in the buffer unchanged) and, when
			// the buffer is smaller, whole raw sample rings (the music's samples where they are): nothing stops or skips.
			keep = 0;
			if (fullsamples < MAX_RAW_SAMPLES && MAX_RAW_SAMPLES % fullsamples == 0)
				keep = snd_buffers % (MAX_RAW_SAMPLES / fullsamples);
			S_RebaseSoundTime ((snd_buffers - keep) * fullsamples);
			snd_buffers = keep;
			snd_wraps++; // (told by S_Update: this may be the pool's mix)
			// QVR END
		}
	}
	snd_oldsamplepos = samplepos; // QVR: file scope (was a static)

	soundtime = snd_buffers*fullsamples + samplepos/shm->channels; // QVR: file scope (was a static)
}

#include "vr/iw/snd_dma_mixjob.c" // QVR: the mix-ahead painted on the thread pool (S_MixKick: S_ExtraUpdate's place, removed)

static void S_Update_ (void)
{
	unsigned int	endtime;
	int		samps;
	// QVR BEGIN: snd_mixtrace: this mix's record
	const qboolean	trace = snd_mixtrace.value > 0.f;
	sndmixrec_t	rec;
	double		t0 = 0.0, t1 = 0.0, t2 = 0.0, t3 = 0.0;
	int		i;
	// QVR END

	if (!sound_started || (snd_blocked > 0))
		return;

	// QVR BEGIN: snd_mixtrace
	if (trace)
	{
		memset (&rec, 0, sizeof (rec));
		VR_SndMixNote (0, NULL);
		t0 = Sys_DoubleTime ();
	}
	// QVR END
	// QVR BEGIN: do not hold SDL audio lock across S_PaintChannels; S_TransferPaintBuffer locks tightly around DMA write
	if (!shm || !shm->buffer)
		return;
	// QVR END
	if (trace) // QVR
		t1 = Sys_DoubleTime ();

// Updates DMA time
	GetSoundtime();
	// QVR BEGIN: snd_mixtrace
	if (trace)
	{
		rec.lead = paintedtime - soundtime;
		rec.moved = soundtime - snd_mixlastsoundtime;
		snd_mixlastsoundtime = soundtime;
		for (i = 0; i < total_channels; i++)
			rec.channels += snd_channels[i].sfx != NULL;
	}
	// QVR END

// check to make sure that we haven't overshot
	snd_mixstats.paints++; // QVR: snd_mixstats
	if (paintedtime < soundtime)
	{
	//	Con_Printf ("S_Update_ : overflow\n");
		snd_mixstats.underruns++; // QVR
		paintedtime = soundtime;
	}
	else if (snd_mixstats.minlead < 0 || paintedtime - soundtime < snd_mixstats.minlead) // QVR
		snd_mixstats.minlead = paintedtime - soundtime;

// mix ahead of current position
	endtime = soundtime + (unsigned int)(_snd_mixahead.value * shm->speed);
	samps = shm->samples >> (shm->channels - 1);
	endtime = q_min(endtime, (unsigned int)(soundtime + samps));
	endtime = VR_SndMixEnd (paintedtime, endtime); // QVR: whole frames of the spatial audio's voices
	// QVR BEGIN: snd_mixtrace
	if (trace)
	{
		rec.samples = q_max ((int) endtime - paintedtime, 0);
		t2 = Sys_DoubleTime ();
	}
	// QVR END

	S_PaintChannels (endtime);
	if (trace) // QVR
		t3 = Sys_DoubleTime ();

	// QVR: SNDDMA_Submit moved into S_PaintChannels right after S_TransferPaintBuffer
	if (trace) // QVR
		S_MixTraceNote (&rec, t0, t1, t2, t3);
}

void S_BlockSound (void)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
/* FIXME: do we really need the blocking at the
 * driver level?
 */
	if (snd_muteonfocusloss.value > 0 && sound_started && snd_blocked == 0)	/* ++snd_blocked == 1 */ // QVR: was if (sound_started && snd_blocked == 0) (Ironwail PR 609 (gera): snd_muteonfocusloss)
	{
		snd_blocked  = 1;
		SNDDMA_StopCarry (); // QVR
		S_ClearBuffer ();
		if (shm)
			SNDDMA_BlockSound();
	}
}

// QVR BEGIN: whether S_BlockSound holds the sound (vr_debug_window's report: the lost focus's test)
int S_SoundBlocked (void)
{
	return snd_blocked;
}

// QVR END
void S_UnblockSound (void)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	if (!sound_started || !snd_blocked)
		return;
	if (snd_blocked == 1)			/* --snd_blocked == 0 */
	{
		snd_blocked  = 0;
		SNDDMA_UnblockSound();
		S_ClearBuffer ();
	}
}

/*
===============================================================================

console functions

===============================================================================
*/

static void S_Play (void)
{
	static int hash = 345;
	int		i;
	char	name[256];
	sfx_t	*sfx;

	i = 1;
	while (i < Cmd_Argc())
	{
		q_strlcpy(name, Cmd_Argv(i), sizeof(name));
		if (!strrchr(Cmd_Argv(i), '.'))
		{
			q_strlcat(name, ".wav", sizeof(name));
		}
		sfx = S_PrecacheGameSound(name); // QVR: (not kept)
		S_StartSound(hash++, 0, sfx, listener_origin, 1.0, 1.0);
		i++;
	}
}

static void S_PlayVol (void)
{
	static int hash = 543;
	int		i;
	float	vol;
	char	name[256];
	sfx_t	*sfx;

	i = 1;
	while (i < Cmd_Argc())
	{
		q_strlcpy(name, Cmd_Argv(i), sizeof(name));
		if (!strrchr(Cmd_Argv(i), '.'))
		{
			q_strlcat(name, ".wav", sizeof(name));
		}
		sfx = S_PrecacheGameSound(name); // QVR: (not kept)
		// QVR BEGIN: the disarm's sting at the player's own volume; a silent one takes no channel
		vol = VR_SndOwnPlayVol (name, atof(Cmd_Argv(i + 1)));
		if (vol > 0.f)
			S_StartSound(hash++, 0, sfx, listener_origin, vol, 1.0);
		// QVR END
		i += 2;
	}
}

// QVR BEGIN: what the loaded sounds hold (S_LoadSound's blocks)
size_t S_SoundBytes (void)
{
	size_t total = 0;
	int i;
	for (i = 0; i < num_sfx; i++)
	{
		const sfxcache_t *sc = (const sfxcache_t *) Cache_Peek (&known_sfx[i].cache);
		if (sc)
			total += sizeof (*sc) + (size_t) S_SfxBytes (sc);
	}
	return total;
}
// QVR END

static void S_SoundList (void)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	int		i;
	sfx_t	*sfx;
	sfxcache_t	*sc;
	int	size, total;

	total = 0;
	for (sfx = known_sfx, i = 0; i < num_sfx; i++, sfx++)
	{
		sc = (sfxcache_t *) Cache_Check (&sfx->cache);
		if (!sc)
			continue;
		size = S_SfxBytes (sc); // QVR: the file's samples (was length*width*(stereo + 1): at the mix's rate)
		total += size;
		if (sc->loopstart >= 0)
			Con_SafePrintf ("L"); //johnfitz -- was Con_Printf
		else
			Con_SafePrintf (" "); //johnfitz -- was Con_Printf
		Con_SafePrintf("(%2db) %6i : %s\n", sc->inwidth*8, size, sfx->name); //johnfitz -- was Con_Printf // QVR: inwidth, the file's
	}
	Con_Printf ("%i sounds, %i bytes\n", num_sfx, total); //johnfitz -- added count
}


void S_LocalSound (const char *name)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	sfx_t	*sfx;
	// QVR BEGIN: a world UI panel's own computer sounds for the menu's (vr_menuui.cpp; counted for its test before the checks)
	name = VR_MenuLocalSound (name); // QVR
	// QVR END

	if (!CL_SeatDrawn ()) // QVR: splitscreen: a seat not drawn starts no sound (a drawn seat's own: S_StartSound)
		return;

	if (nosound.value)
		return;
	if (!sound_started)
		return;

	sfx = S_PrecacheGameSound (name); // QVR: (not kept)
	if (!sfx)
	{
		Con_Printf ("S_LocalSound: can't cache %s\n", name);
		return;
	}
	S_StartSound (cl.viewentity, -1, sfx, vec3_origin, 1, 1);
}

#include "vr/iw/snd_dma_carry.c" // QVR: a local sound heard over a level's load


void S_ClearPrecache (void)
{
}

void S_BeginPrecaching (void)
{
}

void S_EndPrecaching (void)
{
}
