/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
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
// sound.h -- client sound i/o functions

#ifndef __QUAKE_SOUND__
#define __QUAKE_SOUND__

// QVR BEGIN: includes (the includes rounds); C++ linkage (the whole header)
#include "q_limits.h"
#include "zone.h"
#include "cvar.h"

#ifdef __cplusplus
extern "C" {
#endif

// QVR END
/* !!! if this is changed, it must be changed in asm_i386.h too !!! */
typedef struct portable_samplepair_t // QVR (includes12): tagged for forward typedefs (vr_api.h)
{
	int left;
	int right;
} portable_samplepair_t;

typedef struct sfx_s
{
	char	name[MAX_QPATH];
	cache_user_t	cache;
	// QVR BEGIN: soundmix: its mixer categories (vr/vr_soundmix.cpp; 0 mixgen: not yet looked up, a slot renamed)
	int	mixgen;		/* QVR: the rules' generation mixcat and mixown were found by */
	signed char	mixcat;	/* QVR: its category (quakevr/data/sound_categories.txt) */
	signed char	mixown;	/* QVR: ... when the player himself plays it */
	float	mixpeak;	/* QVR: its loudest sample, 0..1 (0: not measured yet): the mixer's meters */
	short	hashhead;	/* QVR: the first sound whose name's hash is this slot's number, as slot + 1 (0: none) */
	short	hashnext;	/* QVR: the next sound of this one's own hash, as slot + 1 (vr/iw/snd_dma_sfxlist.c) */
	// QVR END
} sfx_t;

/* !!! if this is changed, it must be changed in asm_i386.h too !!! */
typedef struct sfxcache_s // QVR: the tag (vr_api_types.h)
{
	int	length;
	int	loopstart;
	int	speed;
	int	width;
	int	stereo;
	// QVR BEGIN: the file's own samples, stepped through at the mix's rate (S_HeldAt, S_HeldRun)
	int	step;	/* the file's samples a sample of the mix, in S_STEP_ONE (65536)ths; 0: loaded at the mix's rate (data has `length` samples) */
	int	inwidth;	/* bytes a sample in data (8-bit ones signed); width: as they are mixed (loadas8bit) */
	int	insamples;	/* the samples in data */
	int	inloop;	/* the loop's start in them, -1 none (loopstart: at the mix's rate) */
	// QVR END
	byte	data[1];	/* variable sized	*/
} sfxcache_t;

// QVR BEGIN: a sound's samples at the mix's rate: held as Quake resamples them, or band-limited (VR_SndFullRun)
/* QVR: 16-bit fixed-point step precision (eliminates pitch drift and loop-seam truncation at 48 kHz) */
#define S_STEP_SHIFT		16
#define S_STEP_ONE			(1 << S_STEP_SHIFT)

/* QVR: VR_SndFullRun (vr_snd_fullband: a sound with a `step`, without the images of Quake's held samples) gives the sound
   at 1/S_FULLBAND_SCALE (room for the band-limiting's overshoot of a sound clipped at full scale, id's explosions: clipped
   again, that came out as hiss): its samples times S_FULLBAND_SCALE are S_HeldRun's. */
#define S_FULLBAND_SCALE	2

/* QVR: sample i (of `length`, at the mix's rate) as Quake resamples a sound: the file's sample at that time, held until
   its next one. 16-bit (an 8-bit one times 256). */
static inline int S_HeldAt (const sfxcache_t *sc, int i)
{
	const int	at = sc->step ? (int) (((long long) i * sc->step) >> S_STEP_SHIFT) : i;
	const int	sample = sc->inwidth == 2 ? ((const short *) sc->data)[at] : ((const signed char *) sc->data)[at] * 256;
	return sc->width == 1 ? sample & ~255 : sample; // (loadas8bit: a 16-bit file's high bytes)
}
void S_HeldRun (const sfxcache_t *sc, int pos, int count, short *out); /* QVR: S_HeldAt of pos and the `count` - 1 after it */
int S_SfxBytes (const sfxcache_t *sc); /* QVR: the bytes of its samples in data */

// QVR END
typedef struct
{
	int	channels;
	int	samples;		/* mono samples in buffer			*/
	int	submission_chunk;	/* don't mix less than this #			*/
	int	samplepos;		/* in mono samples				*/
	int	samplebits;
	int	signed8;		/* device opened for S8 format? (e.g. Amiga AHI) */
	int	speed;
	unsigned char	*buffer;
	short	*carry;		/* QVR: a sound the device's callback mixes in (vr/iw/snd_sdl_carry.c): mono, at its rate */
	int	carrylength, carrypos;	/* QVR */
	// QVR BEGIN: shared playback device and its mix history, reset with the DMA buffer
	unsigned int	device;
	float	musictarget, musicgain;
	float	desk_water[2];
	double	rawfrac;
	int	rawprev[2];
	// QVR END
} dma_t;

/* !!! if this is changed, it must be changed in asm_i386.h too !!! */
typedef struct channel_t // QVR (includes12): tagged for forward typedefs (vr_api.h)
{
	sfx_t	*sfx;			/* sfx number					*/
	int	leftvol;		/* 0-255 volume					*/
	int	rightvol;		/* 0-255 volume					*/
	int	end;			/* end time in global paintsamples		*/
	int	pos;			/* sample position in sfx			*/
	int	looping;		/* where to loop, -1 = no looping		*/
	int	entnum;			/* to allow overriding a specific sound		*/
	int	entchannel;
	vec3_t	origin;			/* origin of sound effect			*/
	vec_t	dist_mult;		/* distance multiplier (attenuation/clipK)	*/
	int	master_vol;		/* 0-255 master volume				*/
	// QVR BEGIN: slow motion: the fraction of a sample past pos (snd_mix.c, SND_PaintChannelRate)
	float	frac;			/* QVR: slow motion: the fraction of a sample past pos (snd_mix.c, SND_PaintChannelRate) */
	int	resampled;		/* QVR: ... and end counts output samples at that rate */
	float	pitch;			/* QVR: its playback rate (protocol.h SND_PITCH; 0 or 1 as recorded): S_CHANPITCH */
	int	seatwater;		/* QVR: splitscreen: the seat hearing it best is under water (several listeners): muffled alone */
	int	seat;			/* QVR: seatlocal: the seat hearing it best (its own player's sound: his; -1: one listener) */
	int	deskleft;		/* QVR: mixedseats: its volumes from the desk player's listener (snd_deskmode; shared: what */
	int	deskright;		/* the headset's listener does not already hear, at vr_coop_flatseat_audio_level) */
	float	mixgain;		/* QVR: soundmix: its category's gain, in leftvol and rightvol (SND_Spatialize; vr/vr_soundmix.cpp) */
	// QVR END
} channel_t;

/* QVR: a channel's playback rate (1 as recorded) */
#define S_CHANPITCH(ch)	((ch)->pitch > 0.f ? (ch)->pitch : 1.f)
// QVR BEGIN: soundmix: the Sound Mixer (vr/vr_soundmix.cpp)
/* QVR: soundmix: an 8-bit sound's volume at the ear goes no higher than full (255) times its category's gain (none
   past full: SND_LOUD); the gain 1 as Quake's 255 */
#define S_CHAN8CAP(ch)	((ch)->master_vol > 255 ? 0x7fff : (ch)->mixgain == 1.f ? 255 : (int) (255.f * (ch)->mixgain))
int S_ChannelOwn (const channel_t *ch); /* QVR: soundmix: the player's own sound (his, a seat's, the desk player's) */
int S_ListenerEntity (void); /* QVR: soundmix: the listener's own entity (the view entity; 0 none) */
// QVR END

// QVR BEGIN: shared WAV metadata
#include "vr/vr_wav.h"
// QVR END

void S_Init (void);
void S_Startup (void);
void S_Shutdown (void);
/* QVR: a channel that never overrides another sound of its entity's: 0, and the hands' (protocol.h SND_CHAN_HAND) */
#define S_AUTOCHANNEL(c)	((c) == 0 || (c) == 8 || (c) == 9)
void S_StartSound (int entnum, int entchannel, sfx_t *sfx, vec3_t origin, float fvol, float attenuation);
void S_StartSoundPitch (int entnum, int entchannel, sfx_t *sfx, vec3_t origin, float fvol, float attenuation, float pitch); /* QVR: at playback rate `pitch` (1 as recorded) */
void S_MoveEntitySounds (int entnum, const vec3_t origin); /* QVR: an entity's playing sounds moved to a point (queued while the pool's mix runs: snd_deferstarts) */
void S_SetLoop (int entnum, int entchannel, sfx_t *sfx, vec3_t origin, float fvol, float attenuation, float pitch); /* QVR: a looping sound started, brought up to date or ended (fvol 0), queued while the pool's mix runs (audio::LoopHandle) */
void S_StaticSound (sfx_t *sfx, vec3_t origin, float vol, float attenuation);
void S_StopSound (int entnum, int entchannel);
void S_StopAllSounds(qboolean clear);
void S_ClearBuffer (void);
void S_Update (vec3_t origin, vec3_t forward, vec3_t right, vec3_t up);
// QVR BEGIN: splitscreen and desk listeners
int S_SeatListeners (void);	/* splitscreen: the drawn seats' listeners this frame (0 or 1: one, as before) */
int S_SeatWater (int listener);	/* splitscreen phase 8: that listener under water (its channels muffled alone) */
int S_SeatsUnderwater (void);	/* ... any of them (snd_mix.c paints their channels apart) */
int S_DeskUnderwater (void);	/* mixedseats mode 2 desk listener under water */
// QVR END
// QVR BEGIN: the mix on the thread pool (snd_mixasync), S_ExtraUpdate removed
void S_MixKick (void);	/* QVR: the frame's mix on the thread pool (snd_mixasync), once, before the screen update (host.c); without the pool S_Update paints */
void S_MixJoinAt (const char *file, int line);	/* QVR: the pool's mix done (every sound entry point, the cache's frees and moves); a no-op off the main thread */
qboolean S_UpdateLater (void);	/* QVR: the pool's mix still paints (S_MixJoin would wait): the frame's S_Update is left for the next frame's start */
qboolean S_UpdateIsLate (void);	/* QVR: ... and it was: to be made now (told once) */
#define S_MixJoin() S_MixJoinAt (__FILE__, __LINE__)	/* (snd_mixstats lists the joins by where) */
void S_TransferTest (dma_t *fmt, const portable_samplepair_t *paint, int n);	/* QVR: the output stage alone into fmt's buffer (vr_snd_outtest) */
const char *SNDDMA_DefaultDevice (int *rate, int *channels);	/* QVR: the system's default output device as SDL reports it (its name; rate and channels 0 when unknown) */

/* QVR: mixedseats phase 4 (docs/vr-port/SPLITSCREEN.md section 44, "Phase 4"): the desk player's listener beside the
 * headset's. snd_deskmode (set by S_Update from VR_DeskAudioMode, with the desk listener there): 0 none; 1 shared: what
 * the desk listener hears beyond the headset's listener mixed into the one output at vr_coop_flatseat_audio_level; 2
 * the desk player's own mix (his listener alone) to his own output device (VR_DeskAudioOut), the headset's mix from
 * the headset's listener alone. */
extern int snd_deskmode;
typedef struct
{
	double	paintsec;	/* S_PaintChannels' time (seconds of CPU, the desk's part in it) */
	double	desksec;	/* the desk mix's own part: its channels painted, its output */
	int	painted;	/* samples painted */
	double	mainrms;	/* the outputs' levels (dB of full scale; -200: silent or none) and loudest samples */
	double	deskrms;
	int	mainpeak, deskpeak;
} snd_outputstats_t;
void S_OutputStats (snd_outputstats_t *out, qboolean reset);	/* QVR: the outputs' levels and the mix's cost since the last reset */
// QVR END

void S_BlockSound (void);
void S_UnblockSound (void);
int S_SoundBlocked (void); // QVR

sfx_t *S_PrecacheSound (const char *sample);
// QVR BEGIN: a map's sound, nobody keeps the pointer: forgotten at a game switch
sfx_t *S_PrecacheGameSound (const char *sample); /* QVR: a map's sound, nobody keeps the pointer: forgotten at a game switch */
size_t S_SoundBytes (void); /* QVR: what the loaded sounds hold (vr_memstats) */
int S_ForgetGameSounds (void); /* QVR: a game switch: S_PrecacheGameSound's sounds no channel plays forgotten (their slots reused) */
qboolean S_SoundLoaded (const char *name); /* QVR: the sound is in the table and loaded (the main thread's look; vr_snd_precache_test) */
void S_RebaseSoundTime (int delta); /* QVR: the sample counter, every channel's end and the raw samples' moved back by delta */
void S_SoundTimeJump (int buffers); /* QVR: vr_snd_wrap_test: the counter forward by whole DMA buffers */
int S_SoundTimeWraps (void); /* QVR: the sample counter's wraps so far */
// QVR END
void S_TouchSound (const char *sample);
void S_ClearPrecache (void);
void S_BeginPrecaching (void);
void S_EndPrecaching (void);
void S_PaintChannels (int endtime);
void S_ShadowFilters (portable_samplepair_t *buffer, const portable_samplepair_t *voices, int count);	/* QVR: the game-time render's lowpass and underwater filter (vr/vr_audio.cpp); `voices` added after the lowpass */
void S_LowpassTest (int *data, int stride, int count, int side, int reset);	/* QVR: the 11 kHz lowpass on a test buffer (vr/vr_audiotest.cpp) */
float S_GetLoFreqLevel (void);
float S_GetHiFreqLevel (void);
/* QVR: seatlocal: the levels of what seat `seat` hears best (seats in tiles: its own player's sounds and those nearest
   it; one listener: the whole mix's, S_GetLoFreqLevel's): its controller's rumble (in_sdl.c) */
void S_GetSeatFreqLevels (int seat, float *lo, float *hi);
void S_ClearFilteredLevels (void);

/* picks a channel based on priorities, empty slots, number of channels */
channel_t *SND_PickChannel (int entnum, int entchannel);

/* spatializes a channel */
void SND_Spatialize (channel_t *ch);

/* music stream support */
void S_RawSamples(int samples, int rate, int width, int channels, byte * data, float volume);
void S_RawClear(void); /* QVR: reset streaming music resampler phase (bgmusic.c BGM_Stop) */
void S_SetMusicTarget(float gain); /* QVR: click-free music gain ramp target in S_PaintChannels */
				/* Expects data in signed 16 bit, or unsigned 8 bit format. */

/* initializes cycling through a DMA buffer and returns information on it */
qboolean SNDDMA_Init(dma_t *dma);

/* gets the current DMA position */
int SNDDMA_GetDMAPos(void);

/* shutdown the DMA xfer. */
void SNDDMA_Shutdown(void);

/* validates & locks the dma buffer */
void SNDDMA_LockBuffer(void);

/* unlocks the dma buffer / sends sound to the device */
void SNDDMA_Submit(void);

/* blocks sound output upon window focus loss */
void SNDDMA_BlockSound(void);

/* unblocks the output upon window focus gain */
void SNDDMA_UnblockSound(void);
qboolean SNDDMA_Reopen(void); /* QVR: hot-switch SDL output device on snd_device change */
extern cvar_t snd_device; /* QVR: optional output device name ("" = system default) */

/* ====================================================================
 * User-setable variables
 * ====================================================================
 */

#define	MAX_CHANNELS		1024 // ericw -- was 512 /* johnfitz -- was 128 */
#define	MAX_DYNAMIC_CHANNELS	128 /* johnfitz -- was 8   */

extern	channel_t	snd_channels[MAX_CHANNELS];
/* 0 to MAX_DYNAMIC_CHANNELS-1	= normal entity sounds
 * MAX_DYNAMIC_CHANNELS to MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS -1 = water, etc
 * MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS to total_channels = static sounds
 */

extern	volatile dma_t	*shm;

extern	int		total_channels;
extern	int		soundtime;
extern	int		paintedtime;
extern	int		s_rawend;

// QVR BEGIN: development builds (all but a release, QVR_RELEASE): the VR module's C++ reads the...
/* QVR: development builds (all but a release, QVR_RELEASE): the VR module's C++ reads the channels and the mix's clock
 * through S_MixCheckAt: on the main thread only with no mix on the pool (S_MixKick .. S_MixJoin), else the game ends
 * with the crash report naming the reader's file and line (vr/vr_audio.cpp VR_SndMixRace); off the main thread, the
 * mix's own reads (S_MixJob and its hooks) pass. A channel_t kept by pointer is not checked. Ironwail's C files join by
 * hand (S_MixJoin). docs/vr-port/CODE_STYLE.md, "Threads". */
void S_MixCheckAt (const char *file, int line);
#if defined (__cplusplus) && !defined (QVR_RELEASE)
#define snd_channels	(S_MixCheckAt (__FILE__, __LINE__), snd_channels)
#define paintedtime	(S_MixCheckAt (__FILE__, __LINE__), paintedtime)
#define soundtime	(S_MixCheckAt (__FILE__, __LINE__), soundtime)
#endif

// QVR END
extern	vec3_t		listener_origin;
extern	vec3_t		listener_forward;
extern	vec3_t		listener_right;
extern	vec3_t		listener_up;

extern	cvar_t		sndspeed;
extern	cvar_t		snd_mixspeed;
extern	cvar_t		snd_filterquality;
extern	cvar_t		sfxvolume;
extern	cvar_t		loadas8bit;

#define	MAX_RAW_SAMPLES	8192
extern	portable_samplepair_t	s_rawsamples[MAX_RAW_SAMPLES];

extern	cvar_t		bgmvolume;

void S_LocalSound (const char *name);
// QVR BEGIN: a local sound heard whole over a level's load, played by the device's callback (vr/iw/snd_dma_carry.c, snd_sdl_carry.c)
void S_CarrySound (const char *name);
qboolean SNDDMA_Carry (short *data, int length);
void SNDDMA_StopCarry (void);
float SNDDMA_Carried (float *length);
// QVR END
sfxcache_t *S_LoadSound (sfx_t *s);

// QVR: GetWavinfo is declared in vr_wav.h.

void SND_InitScaletable (void);

#ifdef __cplusplus
} // QVR: C++ linkage (the whole header)
#endif
#endif	/* __QUAKE_SOUND__ */

