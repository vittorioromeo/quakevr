/*
 * Background music handling for Quakespasm (adapted from uHexen2)
 * Handles streaming music as raw sound samples and runs the midi driver
 *
 * Copyright (C) 1999-2005 Id Software, Inc.
 * Copyright (C) 2010-2018 O.Sezer <sezero@users.sourceforge.net>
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
 *
 */

// QVR BEGIN: includes (the includes rounds: explicit headers for quakedef.h's split)
#include "q_defs.h"
#include <stdio.h> // QVR: (vr_music_decode's dump)
#include <stdlib.h>
#include <string.h>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "cdaudio.h"
#include "snd_codec.h"
#include "bgmusic.h"
#include "vr/vr_api_content.h"
#include "cvar_type.h"
#include "snd_vorbis.h"
#include "q_ctype.h" // QVR: (vr_music_decode's dump: iw/bgmusic_decode.c)
#include "sys.h" // QVR: (the same)
// QVR END

#define MUSIC_DIRNAME	"music"

qboolean	bgmloop;
cvar_t		bgm_extmusic = {"bgm_extmusic", "1", CVAR_ARCHIVE};

static qboolean	no_extmusic= false;
static float	old_volume = -1.0f;

typedef enum _bgm_player
{
	BGM_NONE = -1,
	BGM_MIDIDRV = 1,
	BGM_STREAMER
} bgm_player_t;

typedef struct music_handler_s
{
	unsigned int	type;	/* 1U << n (see snd_codec.h)	*/
	bgm_player_t	player;	/* Enumerated bgm player type	*/
	int	is_available;	/* -1 means not present		*/
	const char	*ext;	/* Expected file extension	*/
	const char	*dir;	/* Where to look for music file */
	struct music_handler_s	*next;
} music_handler_t;

static music_handler_t wanted_handlers[] =
{
	{ CODECTYPE_VORBIS,BGM_STREAMER,-1,  "ogg", MUSIC_DIRNAME, NULL },
	{ CODECTYPE_OPUS, BGM_STREAMER, -1, "opus", MUSIC_DIRNAME, NULL },
	{ CODECTYPE_MP3,  BGM_STREAMER, -1,  "mp3", MUSIC_DIRNAME, NULL },
	{ CODECTYPE_FLAC, BGM_STREAMER, -1, "flac", MUSIC_DIRNAME, NULL },
	{ CODECTYPE_WAV,  BGM_STREAMER, -1,  "wav", MUSIC_DIRNAME, NULL },
	{ CODECTYPE_MOD,  BGM_STREAMER, -1,  "it",  MUSIC_DIRNAME, NULL },
	{ CODECTYPE_MOD,  BGM_STREAMER, -1,  "s3m", MUSIC_DIRNAME, NULL },
	{ CODECTYPE_MOD,  BGM_STREAMER, -1,  "xm",  MUSIC_DIRNAME, NULL },
	{ CODECTYPE_MOD,  BGM_STREAMER, -1,  "mod", MUSIC_DIRNAME, NULL },
	{ CODECTYPE_UMX,  BGM_STREAMER, -1,  "umx", MUSIC_DIRNAME, NULL },
	{ CODECTYPE_NONE, BGM_NONE,     -1,   NULL,         NULL,  NULL }
};

static music_handler_t *music_handlers = NULL;

#define ANY_CODECTYPE	0xFFFFFFFF
#define CDRIP_TYPES	(CODECTYPE_VORBIS | CODECTYPE_MP3 | CODECTYPE_FLAC | CODECTYPE_WAV | CODECTYPE_OPUS)
#define CDRIPTYPE(x)	(((x) & CDRIP_TYPES) != 0)

static snd_stream_t *bgmstream = NULL;
// QVR BEGIN: one playback source for the mixer, including pause reasons that can outlive a track
static struct
{
	char path[MAX_OSPATH];
	long offset;
	unsigned pausemask;
	qboolean draining;
} bgmsource;
// QVR END

static void BGM_Play_f (void)
{
	if (Cmd_Argc() == 2) {
		BGM_Play (Cmd_Argv(1));
	}
	else {
		if (bgmstream)
		{
			char path[MAX_QPATH];
			COM_StripExtension (COM_SkipPath (bgmstream->name), path, sizeof (path));
			Con_Printf ("Playing %s, use 'music <musicfile>' to change\n", path);
		}
		else
			Con_Printf ("music <musicfile>\n");
	}
}

static void BGM_Pause_f (void)
{
	BGM_Pause ();
}

static void BGM_Resume_f (void)
{
	BGM_Resume ();
}

static void BGM_Loop_f (void)
{
	if (Cmd_Argc() == 2) {
		if (q_strcasecmp(Cmd_Argv(1),  "0") == 0 ||
		    q_strcasecmp(Cmd_Argv(1),"off") == 0)
			bgmloop = false;
		else if (q_strcasecmp(Cmd_Argv(1), "1") == 0 ||
			 q_strcasecmp(Cmd_Argv(1),"on") == 0)
			bgmloop = true;
		else if (q_strcasecmp(Cmd_Argv(1),"toggle") == 0)
			bgmloop = !bgmloop;

		// QVR BEGIN: module codecs read the loop flag on the decode thread
		if (bgmstream)
		{
			VR_MusicAsyncWait ();
			bgmstream->loop = bgmloop;
		}
		// QVR END
	}

	if (bgmloop)
		Con_Printf("Music will be looped\n");
	else
		Con_Printf("Music will not be looped\n");
}

static void BGM_Stop_f (void)
{
	BGM_Stop();
}

static void BGM_Jump_f (void)
{
	if (Cmd_Argc() != 2) {
		Con_Printf ("music_jump <ordernum>\n");
	}
	else if (bgmstream) {
		// QVR BEGIN: failed seeks leave the pending samples intact
		VR_MusicAsyncWait ();
		if (S_CodecJumpToOrder (bgmstream, atoi(Cmd_Argv(1))) >= 0)
		{
			S_MixJoin ();
			VR_MusicAsyncDiscard ();
			bgmsource.draining = false;
			s_rawend = 0;
			S_RawClear ();
		}
		// QVR END
	}
}

static void BGM_Decode_f (void); // QVR: vr_music_decode (below)
// QVR BEGIN: synthetic decoder and resampler test
#ifndef QVR_NO_TESTS
static void BGM_StreamTest_f (void);
#endif
// QVR END
static int BGM_TrackAvailableHook (int track); // QVR: vr_music.cpp availability hook

qboolean BGM_Init (void)
{
	music_handler_t *handlers = NULL;
	int i;

	Cvar_RegisterVariable(&bgm_extmusic);
	Cmd_AddCommand("music", BGM_Play_f);
	Cmd_AddCommand("music_pause", BGM_Pause_f);
	Cmd_AddCommand("music_resume", BGM_Resume_f);
	Cmd_AddCommand("music_loop", BGM_Loop_f);
	Cmd_AddCommand("music_stop", BGM_Stop_f);
	Cmd_AddCommand("music_jump", BGM_Jump_f);
	// QVR BEGIN: music diagnostics
	Cmd_AddCommand("vr_music_decode", BGM_Decode_f);
#ifndef QVR_NO_TESTS
	Cmd_AddCommand("vr_music_stream_test", BGM_StreamTest_f);
#endif
	// QVR END

	if (COM_CheckParm("-noextmusic") != 0)
		no_extmusic = true;

	bgmloop = true;

	for (i = 0; wanted_handlers[i].type != CODECTYPE_NONE; i++)
	{
		switch (wanted_handlers[i].player)
		{
		case BGM_MIDIDRV:
		/* not supported in quake */
			break;
		case BGM_STREAMER:
			wanted_handlers[i].is_available =
				S_CodecIsAvailable(wanted_handlers[i].type);
			break;
		case BGM_NONE:
		default:
			break;
		}
		if (wanted_handlers[i].is_available != -1)
		{
			if (handlers)
			{
				handlers->next = &wanted_handlers[i];
				handlers = handlers->next;
			}
			else
			{
				music_handlers = &wanted_handlers[i];
				handlers = music_handlers;
			}
		}
	}

	VR_SetMusicTrackAvailableHook (BGM_TrackAvailableHook); // QVR
	return true;
}

void BGM_Shutdown (void)
{
	VR_SetMusicTrackAvailableHook (NULL); // QVR
	BGM_Stop();
/* sever our connections to
 * midi_drv and snd_codec */
	music_handlers = NULL;
}

static void BGM_Play_noext (const char *filename, unsigned int allowed_types)
{
	char tmp[MAX_QPATH];
	music_handler_t *handler;

	handler = music_handlers;
	while (handler)
	{
		if (! (handler->type & allowed_types))
		{
			handler = handler->next;
			continue;
		}
		if (!handler->is_available)
		{
			handler = handler->next;
			continue;
		}
		q_snprintf(tmp, sizeof(tmp), "%s/%s.%s",
			   handler->dir, filename, handler->ext);
		switch (handler->player)
		{
		case BGM_MIDIDRV:
		/* not supported in quake */
			break;
		case BGM_STREAMER:
			bgmstream = S_CodecOpenStreamType(tmp, handler->type, bgmloop);
			if (bgmstream)
				return;		/* success */
			break;
		case BGM_NONE:
		default:
			break;
		}
		handler = handler->next;
	}

	Con_Printf("Couldn't handle music file %s\n", filename);
}

void BGM_Play (const char *filename)
{
	char tmp[MAX_QPATH];
	const char *ext;
	music_handler_t *handler;

	BGM_Stop();

	if (music_handlers == NULL)
		return;

	if (!filename || !*filename)
	{
		Con_DPrintf("null music file name\n");
		return;
	}

	ext = COM_FileGetExtension(filename);
	if (! *ext)	/* try all things */
	{
		BGM_Play_noext(filename, ANY_CODECTYPE);
		return;
	}

	handler = music_handlers;
	while (handler)
	{
		if (handler->is_available &&
		    !q_strcasecmp(ext, handler->ext))
			break;
		handler = handler->next;
	}
	if (!handler)
	{
		Con_Printf("Unhandled extension for %s\n", filename);
		return;
	}
	q_snprintf(tmp, sizeof(tmp), "%s/%s", handler->dir, filename);
	switch (handler->player)
	{
	case BGM_MIDIDRV:
	/* not supported in quake */
		break;
	case BGM_STREAMER:
		bgmstream = S_CodecOpenStreamType(tmp, handler->type, bgmloop);
		if (bgmstream)
			return;		/* success */
		break;
	case BGM_NONE:
	default:
		break;
	}

	Con_Printf("Couldn't handle music file %s\n", filename);
}

#include "vr/iw/bgmusic_streamexts.c" // QVR: the music files outside the search path (owned installs) (moved out as it was)

void BGM_PlayCDtrack (byte track, qboolean looping)
{
// QVR BEGIN: the track is found per campaign (vr_music.cpp): a mod's or map
// package's own track first, as the search path always had it, then the
// active campaign's and Quake's, in the game folders on the search path or
// read in place from the owned rerelease/store installs (the original Steam
// Quake ships no music: its tracks are in the rerelease's folders).
// Within one search path entry, the handler order picks the extension.
// QVR END
	// QVR BEGIN: the CD track found where the music search finds it (owned installs, packages)
	const char *exts[countof(wanted_handlers)];
	unsigned int types[countof(wanted_handlers)];
	int numexts, i;
	qboolean found = false;
	vr_musicfile_t file;

	numexts = BGM_StreamerExts (exts, types);
	if (numexts > 0)
		found = VR_FindMusicTrack (track, exts, numexts, &file);
	// QVR END

	/* if replaying the same track, just resume playing instead of stopping and restarting*/
	if (bgmstream && found && bgmsource.path[0] && !strcmp (file.path, bgmsource.path) && file.offset == bgmsource.offset) // QVR: the same file playing: resumed
	{
		BGM_ResumeFor (BGM_PAUSE_USER | BGM_PAUSE_DISCONNECT); // QVR: clear user/disconnect pause bits
		return;
	}

	BGM_Stop();
	if (CDAudio_Play(track, looping) == 0)
		return;			/* success */

	if (!found) // QVR: none found
		return;

	for (i = 0; i < numexts && q_strcasecmp (exts[i], file.ext); i++) // QVR: the found file codec
		;
	if (i == numexts)
		return;
	bgmstream = S_CodecOpenStreamAt (file.path, file.offset, file.length, file.pak, file.name, types[i], looping && bgmloop); // QVR: the file read in place (respect looping arg)
	if (! bgmstream)
	{
		Con_Printf("Couldn't handle music file %s\n", file.path); // QVR: was the search path handler loop
		return;
	}
	// QVR BEGIN: the file playing (resume check), clear disconnect pause bit, and log line
	BGM_ResumeFor (BGM_PAUSE_DISCONNECT);
	q_strlcpy (bgmsource.path, file.path, sizeof (bgmsource.path));
	bgmsource.offset = file.offset;
	Con_Printf ("[skipnotify]VR music: track %d -> %s%s%s (from %s)\n", (int)track, file.path,
		file.pak ? " : " : "", file.pak ? file.name : "", file.source);
	// QVR END
}

#include "vr/iw/bgmusic_decode.c" // QVR: vr_music_decode, the music decoder test (moved out as it was)
// QVR BEGIN: pause bitmask, click-free target gain and async decode
#include "vr/iw/bgmusic_async.c"
#ifndef QVR_NO_TESTS
#include "vr/vr_api_runtime.h"
#include "vr/iw/bgmusic_async_test.c"

static void BGM_StreamTest_f (void)
{
	const int passed = BGM_StreamTest ();
	VR_TestVerdict ("vr_music_stream_test", passed, 5 - passed);
}
#endif
// QVR END

void BGM_Stop (void)
{
	// QVR BEGIN: join mixer and async decode before closing stream or clearing raw ring
	S_MixJoin ();
	VR_MusicAsyncDiscard ();
	bgmsource.draining = false;
	bgmsource.pausemask &= ~(BGM_PAUSE_USER | BGM_PAUSE_DISCONNECT);
	bgmsource.path[0] = 0; // QVR: the file playing: none
	// QVR END
	if (bgmstream)
	{
		bgmstream->status = STREAM_NONE;
		S_CodecCloseStream(bgmstream);
		bgmstream = NULL;
		s_rawend = 0;
		S_RawClear (); // QVR: reset resampler phase
		S_SetMusicTarget (0.f); // QVR: silence music ramp
	}
}

void BGM_Pause (void)
{
	BGM_PauseFor (BGM_PAUSE_USER); // QVR: pause-reason bitmask (bgmusic_async.c)
}

void BGM_Resume (void)
{
	BGM_ResumeFor (BGM_PAUSE_USER); // QVR: pause-reason bitmask (bgmusic_async.c)
}

static void BGM_UpdateStream (void)
{
	BGM_UpdateStreamAsync (); // QVR: async background decoding (bgmusic_async.c)
}

void BGM_Update (void)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	if (old_volume != bgmvolume.value)
	{
		if (bgmvolume.value < 0)
			Cvar_SetQuick (&bgmvolume, "0");
		else if (bgmvolume.value > 1)
			Cvar_SetQuick (&bgmvolume, "1");
		old_volume = bgmvolume.value;
	}
	if (bgmstream)
		BGM_UpdateStream ();
}

