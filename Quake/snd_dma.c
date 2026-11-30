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
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "vr/vr_tracy.h"
#include "snd_codec.h"
#include "vr/vr_api_host.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_content.h"
#include "cvar_type.h"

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

// QVR: splitscreen: the drawn seats' listeners (seats in tiles: CL_SeatListeners, set by S_Update; 0 or 1: the one
// listener above, as before). A channel is spatialized from each and keeps the loudest (SND_Spatialize); a seat's own
// player's sounds are full volume, as the one player's are.
// seat-shared: the mix's, every seat's listener (S_Update)
static int		snd_seatlisteners;
// seat-shared: (the same)
static vec3_t	snd_seatorg[MAX_SPLITSEATS];
// seat-shared: (the same)
static vec3_t	snd_seatright[MAX_SPLITSEATS];
// seat-shared: (the same)
static int		snd_seatent[MAX_SPLITSEATS];
// QVR: seatlocal: each listener's seat (channel_t's seat: the seat hearing it best, whose controller its level rumbles)
// seat-shared: (the same)
static int		snd_seatidx[MAX_SPLITSEATS];
// QVR: splitscreen phase 8: each listener under water (its leaf's contents; seat 0's cl.forceunderwater too): the channels
// it hears best are muffled alone (channel_t's seatwater: snd_mix.c paints them apart and filters them).
// seat-shared: (the same)
static int		snd_seatwater[MAX_SPLITSEATS];

int S_SeatListeners (void)
{
	return snd_seatlisteners;
}

// QVR: mixedseats phase 4: the desk player's listener (CL_DeskListener) and how his sound is heard (q_sound.h snd_deskmode)
// seat-shared: the mix's (S_Update sets it; the pool's mix reads it between S_MixKick and S_MixJoin)
int		snd_deskmode;
// seat-shared: the desk listener (S_Update)
static struct
{
	vec3_t	org, right;
	int		ent;
	float	level; // shared: his listener's share
} snd_desk;

// QVR: a channel's volumes from the desk player's listener (channel_t's deskleft, deskright), as Quake spatializes from
// the one listener: his own player's sounds full. Shared (snd_deskmode 1): at vr_coop_flatseat_audio_level, less what
// the headset's listener already hears (leftvol, rightvol, just set): a sound both hear is not doubled, one only he is
// near is added (the splitscreen rule's nearest listener, kept off the headset's own mix and its spatial voices).
static void S_SpatializeDesk (channel_t *ch)
{
	vec3_t	v;
	float	l, r;
	if (!snd_deskmode)
	{
		ch->deskleft = ch->deskright = 0;
		return;
	}
	if (ch->entnum > 0 && ch->entnum == snd_desk.ent)
		l = r = (float) ch->master_vol;
	else
	{
		float dist, dot;
		VectorSubtract (ch->origin, snd_desk.org, v);
		dist = VectorNormalize (v) * ch->dist_mult;
		dot = shm && shm->channels == 1 ? 0.f : DotProduct (snd_desk.right, v);
		l = (float) ch->master_vol * (1.f - dist) * (1.f - dot);
		r = (float) ch->master_vol * (1.f - dist) * (1.f + dot);
	}
	if (snd_deskmode == 1)
	{
		l = l * snd_desk.level - (float) ch->leftvol;
		r = r * snd_desk.level - (float) ch->rightvol;
	}
	ch->deskleft = l > 0.f ? (int) l : 0;
	ch->deskright = r > 0.f ? (int) r : 0;
}

#define	sound_nominal_clip_dist	1000.0

int		soundtime;	// sample PAIRS
int		paintedtime;	// sample PAIRS

int		s_rawend;
portable_samplepair_t	s_rawsamples[MAX_RAW_SAMPLES];


// QVR: 4096 (was 1024; full: Sys_Error): the sounds known are never freed, and the progs alone name ~400
#define	MAX_SFX		4096
static sfx_t	*known_sfx = NULL;	// hunk allocated [MAX_SFX]
static int	num_sfx;	// QVR: the slots used so far (a forgotten sound's, its name empty, is the next new one's)
// QVR: a sound some code may hold the pointer of (S_PrecacheSound's: the engine's, the VR code's): never forgotten. The
// rest (the maps' precache lists, play, svc_localsound: S_PrecacheGameSound) are forgotten at a game switch
// (S_ForgetGameSounds), so a long session of many mods never fills the list.
static qboolean	sfx_pinned[MAX_SFX];
// QVR: the sample counter's wraps (GetSoundtime), and how many S_Update has told of
static int	snd_wraps;
static int	snd_wraps_told;
int S_SoundTimeWraps (void) { return snd_wraps; }
int S_KnownSfxCount (void) // QVR (vr_limits): the sounds known now
{
	int i, count = 0;
	for (i = 0; i < num_sfx; i++)
		count += known_sfx[i].name[0] != 0;
	return count;
}
// QVR: vr_snd_bench: the sounds in the cache now, the bytes of their samples as Quake mixes them and of their band-limited
// copies (vr_snd_fullband)
void S_SfxMemory (int *loaded, int *heldBytes, int *fullBytes)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	int i;
	*loaded = *heldBytes = *fullBytes = 0;
	for (i = 0; i < num_sfx; i++)
	{
		const sfxcache_t *sc = (const sfxcache_t *) Cache_Check (&known_sfx[i].cache);
		if (!sc)
			continue;
		(*loaded)++;
		*heldBytes += sc->length * sc->width;
		*fullBytes += sc->fullband ? sc->length * 2 : 0;
	}
}
int S_KnownSfxMax (void) { return MAX_SFX; }

// QVR: the samples of the sounds `match` names freed (the pool's mix joined first): each loads again as it next plays,
// a playing one at the next S_Update (vr_voice: the player's voice made again at its new settings)
void S_FlushSfxNamed (qboolean (*match) (const char *name))
{
	int i;
	if (!known_sfx)
		return;
	S_MixJoin ();
	for (i = 0; i < num_sfx; i++)
	{
		if (known_sfx[i].cache.data && known_sfx[i].name[0] && match (known_sfx[i].name))
			Cache_Free (&known_sfx[i].cache, false);
	}
}

static sfx_t	*ambient_sfx[NUM_AMBIENTS];

static qboolean	sound_started = false;

cvar_t		bgmvolume = {"bgmvolume", "1", CVAR_ARCHIVE};
cvar_t		sfxvolume = {"volume", "0.7", CVAR_ARCHIVE};

cvar_t		precache = {"precache", "1", CVAR_NONE};
cvar_t		loadas8bit = {"loadas8bit", "0", CVAR_NONE};

cvar_t		sndspeed = {"sndspeed", "11025", CVAR_NONE};
cvar_t		snd_mixspeed = {"snd_mixspeed", "44100", CVAR_NONE};

cvar_t		snd_waterfx = {"snd_waterfx", "1", CVAR_ARCHIVE};

cvar_t		snd_filterquality = {"snd_filterquality", "5", CVAR_ARCHIVE};

static	cvar_t	nosound = {"nosound", "0", CVAR_NONE};
static	cvar_t	ambient_level = {"ambient_level", "0.3", CVAR_NONE};
static	cvar_t	ambient_fade = {"ambient_fade", "100", CVAR_NONE};
static	cvar_t	snd_noextraupdate = {"snd_noextraupdate", "0", CVAR_NONE};
static	cvar_t	snd_show = {"snd_show", "0", CVAR_NONE};
static	cvar_t	_snd_mixahead = {"_snd_mixahead", "0.1", CVAR_ARCHIVE};
// QVR: the mix-ahead painted on the game's thread pool while the screen updates (S_MixKick: R_RenderScene's S_ExtraUpdate
// was it), joined before anything else touches the sound (S_MixJoin); 0: in R_RenderScene on the main thread, as it was
cvar_t		snd_mixasync = {"snd_mixasync", "1", CVAR_NONE};
// QVR: S_Update's own paint left to the pool's mix while what is painted leads the device by at least this share of the
// mix-ahead (questframe, 2026-11-28): with both painting, whichever paint crossed the spatial audio's next frame took its
// reverb's convolution (~2 ms on the Quest), so every other one landed on the main thread (the hub: 2.1-3.4 ms every
// 3-10 frames). 0: S_Update paints too, as it did; a lead under it (a long frame) still paints there.
cvar_t		snd_mixasync_lead = {"snd_mixasync_lead", "0.6", CVAR_NONE};
// QVR: a sound started on the main thread while the pool's mix runs waits in a queue instead of joining the mix
// (questspikes, 2026-11-29): the frame's view set-up (gore sounds, the gadget's chime) came just after the screen
// update's kick, so each such frame waited for the whole mix (4-11 ms on the Quest in a gore burst, the pool busy with
// Box3D). The next join (S_Update's, before the next kick, or any other sound call's) starts them in order, so the same
// mix paints them at the same paintedtime. 0: every start joins at once, as before.
cvar_t		snd_deferstarts = {"snd_deferstarts", "1", CVAR_NONE};
typedef struct
{
	int		kind;		// SND_DEFER_*
	int		entnum, entchannel, seat;
	sfx_t		*sfx;
	vec3_t		origin;
	float		fvol, attenuation, pitch;
} snddeferred_t;
enum { SND_DEFER_START, SND_DEFER_MOVE };
#define SND_DEFERRED_MAX	128
// seat-shared: the mix's one queue, each call keeping the seat it was made in (S_RunDeferred makes it in that seat)
static snddeferred_t	snd_deferred[SND_DEFERRED_MAX];
// seat-shared: (the same)
static int		snd_deferredcount;
// seat-shared: (the same) snd_mixstats: queued since the last reset
static int		snd_deferredtotal;
// seat-shared: (the same) ... the most at one join
static int		snd_deferredmax;
static void S_StartChannel (int entnum, int entchannel, sfx_t *sfx, vec3_t origin, float fvol, float attenuation, float pitch);
static void S_MoveEntityChannels (int entnum, const vec3_t origin);

// QVR: the pool's mix (S_MixKick .. S_MixJoin) and the mix-ahead's margin, since start-up or `snd_mixstats reset`.
// Written by S_Update_ on either thread (never both at once: the main thread joins first); read on the main thread.
typedef struct
{
	qboolean	posted;		// a mix on the pool, not joined yet (the main thread's)
	int		kicks;		// mixes posted to the pool
	int		waits;		// joins that waited over 50 microseconds for it
	double		jobms;		// the posted mixes' time, summed (on whichever thread ran them)
	double		waitms;		// the joins' time, summed (the main thread's cost besides the kick)
	int		paints;		// S_Update_ calls that painted
	int		underruns;	// ... that found the device past what was painted (it played old samples: a glitch)
	int		minlead;	// sample pairs painted ahead of the device at a paint's start, the least (-1: none yet)
	int		lefttopool;	// S_Update paints left to the pool's mix (snd_mixasync_lead)
	int		lastkicks;	// kicks at the last S_Update (a mix ran on the pool since: the pool works)
} sndmixstats_t;
static sndmixstats_t	snd_mixstats = {false, 0, 0, 0.0, 0.0, 0, 0, -1, 0, 0};
// QVR: snd_mixstats: the joins that found a mix posted, by where (S_MixJoin's __FILE__ and __LINE__)
typedef struct
{
	const char	*file;
	int		line, joins, waits;
	double		ms;
} sndjoinsite_t;
#define SND_JOINSITES	32
static sndjoinsite_t	snd_joinsites[SND_JOINSITES];


// QVR: snd_mixstats [reset]: the pool's mix (snd_mixasync) and the mix-ahead's margin since the last reset
static void S_MixStats_f (void)
{
	const double rate = shm && shm->speed ? shm->speed / 1000.0 : 1.0;
	int i;
	S_MixJoin ();
	Con_Printf ("snd_mixstats: async %g, %d mixes posted (%.3f ms each on the pool), joins %.4f ms each (%d waited), "
		"%d paints, %d underruns, least lead %.1f ms (mixahead %g), %d main paints left to the pool (snd_mixasync_lead %g)\n",
		snd_mixasync.value, snd_mixstats.kicks,
		snd_mixstats.kicks ? snd_mixstats.jobms / snd_mixstats.kicks : 0.0,
		snd_mixstats.kicks ? snd_mixstats.waitms / snd_mixstats.kicks : 0.0, snd_mixstats.waits, snd_mixstats.paints,
		snd_mixstats.underruns, snd_mixstats.minlead >= 0 ? snd_mixstats.minlead / rate : -1.0, _snd_mixahead.value,
		snd_mixstats.lefttopool, snd_mixasync_lead.value);
	Con_Printf ("  %d sound calls queued while the mix ran (snd_deferstarts %g), at most %d at a join\n", snd_deferredtotal,
		snd_deferstarts.value, snd_deferredmax);
	for (i = 0; i < SND_JOINSITES && snd_joinsites[i].file; i++)
	{
		const sndjoinsite_t *s = &snd_joinsites[i];
		Con_Printf ("  joined at %s:%d: %d (%d waited, %.4f ms each)\n", COM_SkipPath (s->file), s->line, s->joins,
			s->waits, s->ms / s->joins);
	}
	if (Cmd_Argc () > 1 && !q_strcasecmp (Cmd_Argv (1), "reset"))
	{
		sndmixstats_t fresh = {false, 0, 0, 0.0, 0.0, 0, 0, -1, 0, 0};
		snd_mixstats = fresh;
		memset (snd_joinsites, 0, sizeof (snd_joinsites));
		snd_deferredtotal = snd_deferredmax = 0;
	}
}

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
	Cvar_RegisterVariable(&snd_mixasync); // QVR
	Cvar_RegisterVariable(&snd_mixasync_lead); // QVR
	Cvar_RegisterVariable(&snd_deferstarts); // QVR
	Cmd_AddCommand("snd_mixstats", S_MixStats_f); // QVR
	Cmd_AddCommand("snd_cutoffs", S_Cutoffs_f); // QVR: the sounds cut off by others
	Cvar_RegisterVariable(&sndspeed);
	Cvar_RegisterVariable(&snd_mixspeed);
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
static sfx_t *S_FindName (const char *name, qboolean pin)
{
	int		i;
	int		freeslot = -1; // QVR: the first forgotten sound's slot
	sfx_t	*sfx;

	if (!name)
		Sys_Error ("S_FindName: NULL");

	if (strlen(name) >= MAX_QPATH)
		Sys_Error ("Sound name too long: %s", name);

// see if already loaded
	for (i = 0; i < num_sfx; i++)
	{
		if (!known_sfx[i].name[0])
		{
			if (freeslot < 0)
				freeslot = i;
			continue;
		}
		if (!strcmp(known_sfx[i].name, name))
		{
			sfx_pinned[i] |= pin;
			return &known_sfx[i];
		}
	}

	if (freeslot >= 0)
		i = freeslot;
	else if (num_sfx == MAX_SFX)
		Sys_Error ("S_FindName: out of sfx_t");
	else
		num_sfx++;

	sfx = &known_sfx[i];
	q_strlcpy (sfx->name, name, sizeof(sfx->name));
	sfx_pinned[i] = pin;

	return sfx;
}

// QVR: whether a channel plays it
static qboolean S_SfxOnChannel (const sfx_t *sfx)
{
	int i;
	for (i = 0; i < MAX_CHANNELS; i++)
	{
		if (snd_channels[i].sfx == sfx)
			return true;
	}
	return false;
}

/*
==================
S_ForgetGameSounds

QVR: a game switch (COM_SwitchGameInternal, the client disconnected, the cache flushed): the sounds no code holds
(S_PrecacheGameSound's: the old game's maps', play's) forgotten, their slots free for the next game's. After vkQuake
5e58858c, which frees the oldest half of a full list and moves the rest down; here no slot moves, so the pointers the
engine and the VR code hold (S_PrecacheSound's, pinned) stay valid. Returns how many were forgotten.
==================
*/
int S_ForgetGameSounds (void)
{
	int		i, j;
	int		forgotten = 0;
	sfx_t	*sfx;

	if (!known_sfx)
		return 0;
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first

	for (i = 0; i < num_sfx; i++)
	{
		sfx = &known_sfx[i];
		if (!sfx->name[0] || sfx_pinned[i])
			continue;
		if (S_SfxOnChannel (sfx) || VR_SndHoldsSfx (sfx))
			continue; // (still sounding: kept)
		for (j = 0; j < MAX_SOUNDS; j++)
		{
			if (cl.sound_precache[j] == sfx)
				cl.sound_precache[j] = NULL;
		}
		if (sfx->cache.data)
			Cache_Free (&sfx->cache, false);
		memset (sfx, 0, sizeof (*sfx));
		forgotten++;
	}
	while (num_sfx > 0 && !known_sfx[num_sfx - 1].name[0])
		num_sfx--;

	return forgotten;
}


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

	sfx = S_FindName (name, false);
	Cache_Check (&sfx->cache);
}

/*
==================
S_PrecacheSound

==================
*/
static sfx_t *S_PrecacheSoundPinned (const char *name, qboolean pin)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	sfx_t	*sfx;

	if (!sound_started || nosound.value)
		return NULL;

	sfx = S_FindName (name, pin);

// cache it in
	if (precache.value)
		S_LoadSound (sfx);

	return sfx;
}

// QVR: the pointer may be kept for good (the engine's, the VR code's sounds): never forgotten
sfx_t *S_PrecacheSound (const char *name)
{
	return S_PrecacheSoundPinned (name, true);
}

// QVR: a game's sound (the map's precache list, cl.sound_precache), forgotten at a game switch (S_ForgetGameSounds)
sfx_t *S_PrecacheGameSound (const char *name)
{
	return S_PrecacheSoundPinned (name, false);
}


//=============================================================================

/*
=================
SND_PickChannel

picks a channel based on priorities, empty slots, number of channels
=================
*/
// QVR: the sounds still playing that a new one cut off (snd_cutoffs; archive/ROUND22.md, "Sounds cutting each other off"):
// replaced on their entity's own channel, or taken as the oldest when no channel was free (and of those, the player's).
static int cutSameChannel, cutNoFreeChannel, cutPlayer;
static qboolean cutLog;

static void S_CountCutoff (const channel_t *ch, int entnum, int entchannel, const sfx_t *by)
{
	const qboolean same = !S_AUTOCHANNEL (entchannel) && ch->entnum == entnum &&
		(ch->entchannel == entchannel || entchannel == -1); // (-1: a local sound, which took any of the entity's before)
	if (same)
		cutSameChannel++;
	else
		cutNoFreeChannel++;
	if (ch->entnum == cl.viewentity)
		cutPlayer++;
	if (cutLog)
		Con_Printf ("snd_cutoffs: %s (entity %d channel %d) cut off by %s (%s)\n", ch->sfx->name, ch->entnum, ch->entchannel,
			by->name, entchannel == -1 && same ? "a local sound" : same ? "same channel" : "no free channel");
}

// snd_cutoffs [reset | log]: the counts; "reset" zeroes them; "log" prints each cut-off from now on (again: stops).
static void S_Cutoffs_f (void)
{
	if (Cmd_Argc () > 1 && !q_strcasecmp (Cmd_Argv (1), "reset"))
	{
		cutSameChannel = cutNoFreeChannel = cutPlayer = 0;
		Con_Printf ("snd_cutoffs: reset\n");
		return;
	}
	if (Cmd_Argc () > 1 && !q_strcasecmp (Cmd_Argv (1), "log"))
	{
		cutLog = !cutLog;
		Con_Printf ("snd_cutoffs: logging %s\n", cutLog ? "on" : "off");
		return;
	}
	Con_Printf ("snd_cutoffs: %d same channel, %d no free channel, %d of them the player's\n", cutSameChannel,
		cutNoFreeChannel, cutPlayer);
}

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
			&& snd_channels[ch_idx].entchannel == entchannel)
		{	// always override sound from same entity
			first_to_die = ch_idx;
			break;
		}

		// don't let monster sounds override player sounds
		if (snd_channels[ch_idx].entnum == cl.viewentity && entnum != cl.viewentity && snd_channels[ch_idx].sfx)
			continue;

		if (snd_channels[ch_idx].end - paintedtime < life_left)
		{
			life_left = snd_channels[ch_idx].end - paintedtime;
			first_to_die = ch_idx;
		}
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
static void SND_SpatializeOne (channel_t *ch);

void SND_Spatialize (channel_t *ch)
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
{
	vec_t	dot;
	vec_t	dist;
	vec_t	lscale, rscale, scale;
	vec3_t	source_vec;

	if (VR_SndSpatialize (ch)) // QVR: a hand's sound from the hand; a sound following its entity
		return;

// anything coming from the view entity will always be full volume
	if (ch->entnum == cl.viewentity)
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
	S_StartSoundPitch (entnum, entchannel, sfx, origin, fvol, attenuation, 1.f);
}

// QVR: a channel call queued while the pool's mix runs (snd_deferstarts); false: none queued, make it now (joined)
static qboolean S_Defer (int kind, int entnum, int entchannel, sfx_t *sfx, const vec3_t origin, float fvol, float attenuation,
	float pitch)
{
	snddeferred_t *d;
	if (!snd_deferstarts.value || !snd_mixstats.posted || !VR_OnMainThread () || snd_deferredcount >= SND_DEFERRED_MAX)
		return false;
	d = &snd_deferred[snd_deferredcount++];
	d->kind = kind;
	d->entnum = entnum;
	d->entchannel = entchannel;
	d->seat = CL_SeatIndex ();
	d->sfx = sfx;
	VectorCopy (origin, d->origin);
	d->fvol = fvol;
	d->attenuation = attenuation;
	d->pitch = pitch;
	snd_deferredtotal++;
	return true;
}

// QVR: the queued calls made, in order, in the seat each was made in (S_MixJoinAt, the mix done)
static void S_RunDeferred (void)
{
	int i, n = snd_deferredcount, was;
	if (!n)
		return;
	snd_deferredcount = 0;
	snd_deferredmax = q_max (snd_deferredmax, n);
	was = CL_SeatIndex ();
	for (i = 0; i < n; i++)
	{
		snddeferred_t *d = &snd_deferred[i];
		if (d->seat != CL_SeatIndex ())
			CL_SeatSet (d->seat);
		if (d->kind == SND_DEFER_MOVE)
			S_MoveEntityChannels (d->entnum, d->origin);
		else
			S_StartChannel (d->entnum, d->entchannel, d->sfx, d->origin, d->fvol, d->attenuation, d->pitch);
	}
	if (CL_SeatIndex () != was)
		CL_SeatSet (was);
}

// QVR: every dynamic channel of an entity moved to a point (the gadget's chime and tap stay at its screen), queued
// while the mix runs (snd_deferstarts)
static void S_MoveEntityChannels (int entnum, const vec3_t origin)
{
	int i;
	for (i = NUM_AMBIENTS; i < total_channels && i < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; i++)
	{
		channel_t *ch = &snd_channels[i];
		if (ch->sfx && ch->entnum == entnum)
			VectorCopy (origin, ch->origin);
	}
}

void S_MoveEntitySounds (int entnum, const vec3_t origin)
{
	if (S_Defer (SND_DEFER_MOVE, entnum, 0, NULL, origin, 0.f, 0.f, 1.f))
		return;
	S_MixJoin ();
	S_MoveEntityChannels (entnum, origin);
}

void S_StartSoundPitch (int entnum, int entchannel, sfx_t *sfx, vec3_t origin, float fvol, float attenuation, float pitch)
{
	// QVR: splitscreen: a seat not drawn starts no sound; seats in tiles: a sound every seat's client reads (the server's
	// to all in hearing) started once, by the first seat to read it this frame (heard from every seat's listener)
	if (!CL_SeatEffectFirst (SEATFX_SOUND, (sfx ? (int) (sfx - known_sfx) : -1) * 8192 + entnum * 8 + (entchannel & 7), origin))
		return;

	if (!sound_started)
		return;

	if (!sfx)
		return;

	if (nosound.value)
		return;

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
	if (entnum > 0 && entchannel > 0 && !S_AUTOCHANNEL (entchannel) && target_chan->entnum == entnum && target_chan->entchannel == entchannel)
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

	if (!target_chan->leftvol && !target_chan->rightvol && !target_chan->deskleft && !target_chan->deskright) // QVR: (or the desk player's)
		return;		// not audible at all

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
	target_chan->pos = 0.0;
	target_chan->end = paintedtime + sc->length;
	pitch = CLAMP (SND_PITCH_MIN, pitch, SND_PITCH_MAX);
	if (pitch != 1.f) // QVR: its playback rate (snd_mix.c paints it at it; the voices read at it, vr/vr_audio.cpp)
	{
		target_chan->pitch = pitch;
		target_chan->end = paintedtime + (int) (sc->length / pitch);
		target_chan->resampled = 1;
	}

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

	for (i = 0; i < MAX_DYNAMIC_CHANNELS; i++)
	{
		if (snd_channels[i].entnum == entnum
			&& snd_channels[i].entchannel == entchannel)
		{
			snd_channels[i].end = 0;
			snd_channels[i].sfx = NULL;
			return;
		}
	}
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
		return;

	s_rawend = 0;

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

/*
===================
S_UpdateAmbientSounds
===================
*/
// QVR: splitscreen: an ambient channel's level at the listener's leaf; seats in tiles: the loudest seat's leaf's
static int S_SeatsAmbient (mleaf_t *l, int ambient_channel, int *water)
{
	int i, level = snd_seatlisteners > 0 ? -1 : l->ambient_sound_level[ambient_channel];
	*water = 0;
	for (i = 0; i < snd_seatlisteners; i++)
	{
		mleaf_t *sl = Mod_PointInLeaf (snd_seatorg[i], cl.worldmodel);
		if (sl && sl->ambient_sound_level[ambient_channel] > level)
		{
			level = sl->ambient_sound_level[ambient_channel];
			*water = snd_seatwater[i]; // (phase 8: muffled as that seat hears it)
		}
	}
	return level;
}

// QVR: splitscreen phase 8: each listener under water or not (seats in tiles; 0: none)
static void S_SeatsWater (void)
{
	int i;
	for (i = 0; i < snd_seatlisteners; i++)
	{
		mleaf_t *sl = cl.worldmodel ? Mod_PointInLeaf (snd_seatorg[i], cl.worldmodel) : NULL;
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

static void S_UpdateAmbientSounds (void)
{
	mleaf_t			*l;
	int				ambient_channel;
	channel_t		*chan;
	float			vol, underwater;
	static float	levels[NUM_AMBIENTS];

// no ambients when disconnected
	if (cls.state != ca_connected || !cl.worldmodel)
	{
		memset (levels, 0, sizeof (levels));
		S_SetUnderwaterIntensity (0.f);
		return;
	}

// calc ambient sound levels
	l = Mod_PointInLeaf (listener_origin, cl.worldmodel);
	S_SeatsWater ();
	if (snd_seatlisteners > 1)
		underwater = 0.f; // QVR: splitscreen phase 8: the mix unfiltered, each channel muffled as its seat hears it (snd_mix.c)
	else if (cl.forceunderwater)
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

		vol = (int) (ambient_level.value * S_SeatsAmbient (l, ambient_channel, &chan->seatwater)); // QVR: (splitscreen: the loudest seat's)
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
void S_RawSamples (int samples, int rate, int width, int channels, byte *data, float volume)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	int i;
	int src, dst;
	float scale;
	int intVolume;

	if (s_rawend < paintedtime)
		s_rawend = paintedtime;

	scale = (float) rate / shm->speed;
	intVolume = (int) (256 * volume);

	if (channels == 2 && width == 2)
	{
		for (i = 0; ; i++)
		{
			src = i * scale;
			if (src >= samples)
				break;
			dst = s_rawend & (MAX_RAW_SAMPLES - 1);
			s_rawend++;
			s_rawsamples [dst].left = ((short *) data)[src * 2] * intVolume;
			s_rawsamples [dst].right = ((short *) data)[src * 2 + 1] * intVolume;
		}
	}
	else if (channels == 1 && width == 2)
	{
		for (i = 0; ; i++)
		{
			src = i * scale;
			if (src >= samples)
				break;
			dst = s_rawend & (MAX_RAW_SAMPLES - 1);
			s_rawend++;
			s_rawsamples [dst].left = ((short *) data)[src] * intVolume;
			s_rawsamples [dst].right = ((short *) data)[src] * intVolume;
		}
	}
	else if (channels == 2 && width == 1)
	{
		intVolume *= 256;

		for (i = 0; ; i++)
		{
			src = i * scale;
			if (src >= samples)
				break;
			dst = s_rawend & (MAX_RAW_SAMPLES - 1);
			s_rawend++;
		//	s_rawsamples [dst].left = ((signed char *) data)[src * 2] * intVolume;
		//	s_rawsamples [dst].right = ((signed char *) data)[src * 2 + 1] * intVolume;
			s_rawsamples [dst].left = (((byte *) data)[src * 2] - 128) * intVolume;
			s_rawsamples [dst].right = (((byte *) data)[src * 2 + 1] - 128) * intVolume;
		}
	}
	else if (channels == 1 && width == 1)
	{
		intVolume *= 256;

		for (i = 0; ; i++)
		{
			src = i * scale;
			if (src >= samples)
				break;
			dst = s_rawend & (MAX_RAW_SAMPLES - 1);
			s_rawend++;
		//	s_rawsamples [dst].left = ((signed char *) data)[src] * intVolume;
		//	s_rawsamples [dst].right = ((signed char *) data)[src] * intVolume;
			s_rawsamples [dst].left = (((byte *) data)[src] - 128) * intVolume;
			s_rawsamples [dst].right = (((byte *) data)[src] - 128) * intVolume;
		}
	}
}

/*
============
S_Update

Called once each time through the main loop
============
*/
// QVR: whether S_Update leaves its paint to the pool's mix (snd_mixasync_lead): a mix ran on the pool since the last
// S_Update (one is posted every screen update) and what is painted leads the device by the share of the mix-ahead
static qboolean S_MixLeftToPool (void)
{
	const int kicked = snd_mixstats.kicks != snd_mixstats.lastkicks;
	int lead;
	snd_mixstats.lastkicks = snd_mixstats.kicks;
	if (!kicked || !snd_mixasync.value || snd_mixasync_lead.value <= 0.f || snd_noextraupdate.value || !shm)
		return false;
	SNDDMA_LockBuffer ();
	if (!shm->buffer)
	{
		SNDDMA_Submit ();
		return false;
	}
	GetSoundtime ();
	SNDDMA_Submit ();
	lead = paintedtime - soundtime;
	if (lead < (int) (snd_mixasync_lead.value * _snd_mixahead.value * shm->speed))
		return false;
	snd_mixstats.lefttopool++;
	return true;
}

void S_Update (vec3_t origin, vec3_t forward, vec3_t right, vec3_t up)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	VR_TRACY_SCOPE("Audio update");
	int			i, j;
	int			total;
	channel_t	*ch;
	channel_t	*combine;

	if (!sound_started || (snd_blocked > 0))
		return;

	if (snd_wraps_told != snd_wraps) // QVR: (GetSoundtime may run on the pool: told here, on the main thread)
	{
		snd_wraps_told = snd_wraps;
		Con_Printf ("Sound: the sample counter wrapped (%d now)\n", paintedtime);
	}

	VectorCopy(origin, listener_origin);
	VectorCopy(forward, listener_forward);
	VectorCopy(right, listener_right);
	VectorCopy(up, listener_up);
	snd_seatlisteners = CL_SeatListeners (snd_seatorg, snd_seatright, snd_seatent, snd_seatidx); // QVR: splitscreen (0: one listener)
	VR_SndListener (listener_origin, listener_forward, listener_right, listener_up); // QVR: the head (vr/vr_audio.cpp)
	// QVR: mixedseats: the desk player's listener (none while seats share tiles: the splitscreen rule above has them)
	snd_deskmode = snd_seatlisteners > 1 ? 0 : VR_DeskAudioMode ();
	if (snd_deskmode && !CL_DeskListener (snd_desk.org, snd_desk.right, &snd_desk.ent))
		snd_deskmode = 0;
	snd_desk.level = VR_DeskAudioLevel ();

// update general area ambient sound sources
	S_UpdateAmbientSounds ();
	for (i = 0; i < NUM_AMBIENTS; i++) // QVR: (his own output: the ambience as the headset's; shared: heard once)
	{
		snd_channels[i].deskleft = snd_deskmode == 2 ? snd_channels[i].leftvol : 0;
		snd_channels[i].deskright = snd_deskmode == 2 ? snd_channels[i].rightvol : 0;
	}

	combine = NULL;

// update spatialization for static and dynamic sounds
	ch = snd_channels + NUM_AMBIENTS;
	for (i = NUM_AMBIENTS; i < total_channels; i++, ch++)
	{
		if (!ch->sfx)
			continue;
		SND_Spatialize(ch);	// respatialize channel
		S_SpatializeDesk (ch); // QVR: mixedseats (before the static sounds are combined below: the headset's own volumes)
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
				total++;
			}
		}

		Con_Printf ("----(%i)----\n", total);
	}

// add raw data from streamed samples
//	BGM_Update();	// moved to the main loop just before S_Update ()

// mix some sound
	if (!S_MixLeftToPool ()) // QVR: the pool's mix paints it (snd_mixasync_lead)
		S_Update_();
}

/*
==================
S_RebaseSoundTime

QVR: the sample counter (paintedtime) moved back by delta samples (forward if negative), with everything that counts
on it: the channels' ends, the raw samples' (the music's), spatial audio's carried render. The caller moves soundtime's
buffers as far (GetSoundtime's wrap; the wrap test's jump).
==================
*/
void S_RebaseSoundTime (int delta)
{
	int i;

	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	for (i = 0; i < MAX_CHANNELS; i++)
	{
		if (snd_channels[i].sfx)
			snd_channels[i].end -= delta;
	}
	// (none buffered: at the new counter, not a stale end the move put ahead of it)
	s_rawend = s_rawend >= paintedtime ? s_rawend - delta : paintedtime - delta;
	paintedtime -= delta;
	VR_SndRebase (delta);
}

// QVR: GetSoundtime's (were its own statics): the DMA buffer's passes counted, its last position
static int	snd_buffers;
static int	snd_oldsamplepos;

// QVR: the wrap test (vr_snd_wrap_test): the counter jumped forward by whole buffers, as if the game had run that long
void S_SoundTimeJump (int buffers)
{
	if (!shm || !sound_started)
		return;
	S_RebaseSoundTime (-buffers * (shm->samples / shm->channels));
	snd_buffers += buffers;
	soundtime += buffers * (shm->samples / shm->channels);
}

static void GetSoundtime (void)
{
	int		samplepos;
	int		fullsamples;
	int		keep;

	fullsamples = shm->samples / shm->channels;

// it is possible to miscount buffers if it has wrapped twice between
// calls to S_Update.  Oh well.
	samplepos = SNDDMA_GetDMAPos();

	if (samplepos < snd_oldsamplepos)
	{
		snd_buffers++;	// buffer wrapped

		if (paintedtime > 0x40000000)
		{	// time to chop things off to avoid 32 bit limits
			// QVR: was S_StopAllSounds after paintedtime = fullsamples: every sound stopped, the static ones (torches,
			// lava) for good after ~6h45m of play (vkQuake 03fa1ce8 kept the looping statics, restarted). Here all
			// counts move back by whole DMA buffers (soundtime, the output's place in the buffer unchanged) and, when
			// the buffer is smaller, whole raw sample rings (the music's samples where they are): nothing stops or skips.
			keep = 0;
			if (fullsamples < MAX_RAW_SAMPLES && MAX_RAW_SAMPLES % fullsamples == 0)
				keep = snd_buffers % (MAX_RAW_SAMPLES / fullsamples);
			S_RebaseSoundTime ((snd_buffers - keep) * fullsamples);
			snd_buffers = keep;
			snd_wraps++; // (told by S_Update: this may be the pool's mix)
		}
	}
	snd_oldsamplepos = samplepos;

	soundtime = snd_buffers*fullsamples + samplepos/shm->channels;
}

void S_ExtraUpdate (void)
{
	S_MixJoin (); // QVR
	if (snd_noextraupdate.value)
		return;		// don't pollute timings
	S_Update_();
}

// QVR: the mix-ahead painted on the thread pool while the screen updates (snd_mixasync; vr/vr_audio.cpp VR_SndJobPost;
// docs/vr-port/archive/ROUND22.md, "Sound mix off the render path"), where R_RenderScene's S_ExtraUpdate painted it
static void S_MixJob (void *unused)
{
	const double t0 = Sys_DoubleTime ();
	(void) unused;
	S_Update_ ();
	snd_mixstats.jobms += (Sys_DoubleTime () - t0) * 1000.0;
}

void S_MixKick (qboolean extra)
{
	int		i;
	channel_t	*ch;

	if (snd_mixstats.posted || snd_noextraupdate.value)
		return; // (one on the pool at a time: the render's call finds the screen update's posted)
	if (!snd_mixasync.value || !sound_started || snd_blocked > 0)
	{
		if (extra)
			S_ExtraUpdate ();
		return;
	}
	// The playing sounds' samples in memory, at the head of the cache's LRU: a load is the main thread's (S_LoadSound
	// off it only looks), and every channel playing has its sound loaded already (S_StartSound), so this finds them.
	for (i = 0, ch = snd_channels; i < total_channels; i++, ch++)
	{
		if (ch->sfx)
			S_LoadSound (ch->sfx);
	}
	snd_mixstats.posted = VR_SndJobPost (S_MixJob) != 0;
	if (!snd_mixstats.posted)
	{
		if (extra)
			S_ExtraUpdate (); // (no thread pool)
		return;
	}
	snd_mixstats.kicks++;
}

void S_MixJoinAt (const char *file, int line)
{
	double	t0, ms;
	int	i;

	if (!VR_OnMainThread ())
		return;
	if (!snd_mixstats.posted)
	{
		S_RunDeferred (); // QVR: (none, unless the mix was joined by a path that left them)
		return;
	}
	t0 = Sys_DoubleTime ();
	snd_mixstats.posted = false;
	VR_SndJobWait ();
	ms = (Sys_DoubleTime () - t0) * 1000.0;
	snd_mixstats.waitms += ms;
	if (ms > 0.05)
		snd_mixstats.waits++;
	for (i = 0; i < SND_JOINSITES; i++) // (snd_mixstats: who joined)
	{
		sndjoinsite_t *s = &snd_joinsites[i];
		if (s->file && (s->line != line || strcmp (s->file, file)))
			continue;
		s->file = file;
		s->line = line;
		s->joins++;
		s->waits += ms > 0.05;
		s->ms += ms;
		break;
	}
	S_RunDeferred (); // QVR: the calls queued while it ran (snd_deferstarts), in order
}

// QVR: q_sound.h's checked reads (development builds, the VR module's C++): on the main thread the channels and the
// mix's clock are read only with no mix on the pool; off it, they are the mix's own reads (its hooks)
void S_MixCheckAt (const char *file, int line)
{
	if (VR_OnMainThread () && snd_mixstats.posted)
		VR_SndMixRace (file, line);
}

static void S_Update_ (void)
{
	unsigned int	endtime;
	int		samps;

	if (!sound_started || (snd_blocked > 0))
		return;

	SNDDMA_LockBuffer ();
	if (! shm->buffer)
		return;

// Updates DMA time
	GetSoundtime();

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

	S_PaintChannels (endtime);

	SNDDMA_Submit ();
}

void S_BlockSound (void)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
/* FIXME: do we really need the blocking at the
 * driver level?
 */
	if (sound_started && snd_blocked == 0)	/* ++snd_blocked == 1 */
	{
		snd_blocked  = 1;
		S_ClearBuffer ();
		if (shm)
			SNDDMA_BlockSound();
	}
}

// QVR: whether S_BlockSound holds the sound (vr_debug_window's report: the lost focus's test)
int S_SoundBlocked (void)
{
	return snd_blocked;
}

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
		vol = atof(Cmd_Argv(i + 1));
		S_StartSound(hash++, 0, sfx, listener_origin, vol, 1.0);
		i += 2;
	}
}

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
		size = sc->length*sc->width*(sc->stereo + 1);
		total += size;
		if (sc->loopstart >= 0)
			Con_SafePrintf ("L"); //johnfitz -- was Con_Printf
		else
			Con_SafePrintf (" "); //johnfitz -- was Con_Printf
		Con_SafePrintf("(%2db) %6i : %s\n", sc->width*8, size, sfx->name); //johnfitz -- was Con_Printf
	}
	Con_Printf ("%i sounds, %i bytes\n", num_sfx, total); //johnfitz -- added count
}


void S_LocalSound (const char *name)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	sfx_t	*sfx;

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


void S_ClearPrecache (void)
{
}

void S_BeginPrecaching (void)
{
}

void S_EndPrecaching (void)
{
}
