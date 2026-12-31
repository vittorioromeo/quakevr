/*
 * Ogg/Vorbis streaming music support, loosely based on several open source
 * Quake engine based projects with many modifications.
 *
 * Copyright (C) 2010-2012 O.Sezer <sezero@users.sourceforge.net>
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
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include <stdio.h>
#include "common.h"
#include "zone.h"
#include "console.h"

#if defined(USE_CODEC_VORBIS)
#include "snd_codec.h"
#include "snd_codeci.h"
#include "snd_vorbis.h"
#include "vr/vr_api_fs.h"
// QVR END

// QVR BEGIN: the decoders: libvorbisfile and/or stb_vorbis (the Quest's)
/* QVR: the decoders. VORBIS_USE_STB: stb_vorbis alone (a build without
 * libvorbisfile: the Quest's Android build). libvorbisfile (or Tremor) with
 * QVR_STB_VORBIS: stb_vorbis in the fake-Android mode only (-fakeandroid),
 * so the Quest's decoder is tested on the PC (vr_music_decode,
 * Misc/quakevr/questogg_test.sh); Quake/vr/external/stb_vorbis/README.md.
 * The same codec either way: the "ogg" extension, the same music path. */
#if defined(VORBIS_USE_STB)
#define VORBIS_HAVE_LIB 0
#define VORBIS_HAVE_STB 1
#elif defined(QVR_STB_VORBIS)
#define VORBIS_HAVE_LIB 1
#define VORBIS_HAVE_STB 1
#else
#define VORBIS_HAVE_LIB 1
#define VORBIS_HAVE_STB 0
#endif

#if VORBIS_HAVE_LIB
// QVR END
#define OV_EXCLUDE_STATIC_CALLBACKS
#if defined(VORBIS_USE_TREMOR)
/* for Tremor / Vorbisfile api differences,
 * see doc/diff.html in the Tremor package. */
#include <tremor/ivorbisfile.h>
#else
#include <vorbis/vorbisfile.h>
#endif
// QVR BEGIN: stb_vorbis declarations (the Quest decoder)
#endif

#if VORBIS_HAVE_STB
#define STB_VORBIS_HEADER_ONLY
#define FILE fshandle_t /* (it reads through FS_*: vr/vr_stb_vorbis.c) */
#include "vr/external/stb_vorbis/stb_vorbis.c"
#undef FILE
#endif
// QVR END

/* Vorbis codec can return the samples in a number of different
 * formats, we use the standard signed short format. */
#define VORBIS_SAMPLEBITS 16
#define VORBIS_SAMPLEWIDTH 2
#define VORBIS_SIGNED_DATA 1

#include "vr/iw/snd_vorbis_state.c" // QVR: the streams' decoder state and choice (libvorbisfile or stb_vorbis) (moved out as it was)

#if VORBIS_HAVE_LIB // QVR: libvorbisfile's callbacks (none in an stb_vorbis-only build)
/* CALLBACK FUNCTIONS: */

static int ovc_fclose (void *f)
{
	return 0;		/* we fclose() elsewhere. */
}

static int ovc_fseek (void *f, ogg_int64_t off, int whence)
{
	if (f == NULL) return (-1);
	return FS_fseek((fshandle_t *)f, (long) off, whence);
}

static ov_callbacks ovc_qfs =
{
	(size_t (*)(void *, size_t, size_t, void *))	FS_fread,
	(int (*)(void *, ogg_int64_t, int))		ovc_fseek,
	(int (*)(void *))				ovc_fclose,
	(long (*)(void *))				FS_ftell
};
#endif // QVR (VORBIS_HAVE_LIB)

static qboolean S_VORBIS_CodecInitialize (void)
{
	return true;
}

static void S_VORBIS_CodecShutdown (void)
{
}

#if VORBIS_HAVE_LIB // QVR: libvorbisfile's open and read (stb_vorbis's below)
static qboolean S_VORBIS_OpenLib (snd_stream_t *stream, vorbis_stream_t *vs) // QVR: was S_VORBIS_CodecOpenStream (its libvorbisfile part)
{
	OggVorbis_File *ovFile = &vs->ov; // QVR: the stream state (vorbis_stream_t)
	vorbis_info *ovf_info;
	long numstreams;
	int res;
// QVR: was the Z_Malloc and stream->priv set here (now the caller, S_VORBIS_CodecOpenStream)

	res = ov_open_callbacks(&stream->fh, ovFile, NULL, 0, ovc_qfs);
	if (res != 0)
	{
		Con_Printf("%s is not a valid Ogg Vorbis file (error %i).\n",
				stream->name, res);
		return false; // QVR: nothing to clear yet
	}

	if (!ov_seekable(ovFile))
	{
		Con_Printf("Stream %s not seekable.\n", stream->name);
		goto _fail;
	}

	ovf_info = ov_info(ovFile, 0);
	if (!ovf_info)
	{
		Con_Printf("Unable to get stream info for %s.\n", stream->name);
		goto _fail;
	}

	/* FIXME: handle section changes */
	numstreams = ov_streams(ovFile);
	if (numstreams != 1)
	{
		Con_Printf("More than one (%ld) stream in %s.\n",
					numstreams, stream->name);
		goto _fail;
	}

	if (ovf_info->channels != 1 && ovf_info->channels != 2)
	{
		Con_Printf("Unsupported number of channels %d in %s\n",
					ovf_info->channels, stream->name);
		goto _fail;
	}

	// QVR BEGIN: guard invalid sample rate
	if (ovf_info->rate <= 0)
	{
		Con_Printf("Invalid sample rate %ld in %s\n", ovf_info->rate, stream->name);
		goto _fail;
	}
	// QVR END
	stream->info.rate = ovf_info->rate;
	vs->channels = ovf_info->channels; // QVR: the stream info set by the caller
	return true;
_fail:
	ov_clear(ovFile); // QVR: the caller frees the state
	return false;
}

static int S_VORBIS_ReadLib (vorbis_stream_t *vs, int bytes, void *buffer) // QVR: was S_VORBIS_CodecReadStream (its libvorbisfile part)
{
	int	section;	/* FIXME: handle section changes */
	int	cnt, res, rem;
	char *	ptr;

	cnt = 0; rem = bytes;
	ptr = (char *) buffer;
	while (1)
	{
	/* # ov_read() from libvorbisfile returns the decoded PCM audio
	 *   in requested endianness, signedness and word size.
	 * # ov_read() from Tremor (libvorbisidec) returns decoded audio
	 *   always in host-endian, signed 16 bit PCM format.
	 * # For both of the libraries, if the audio is multichannel,
	 *   the channels are interleaved in the output buffer.
	 */
		res = ov_read( &vs->ov, ptr, rem, // QVR: the stream state
#ifndef VORBIS_USE_TREMOR
				host_bigendian,
				VORBIS_SAMPLEWIDTH,
				VORBIS_SIGNED_DATA,
#endif
				&section );
		if (res == OV_HOLE) // QVR: benign interruption in Ogg stream, keep reading
			continue;
		if (res <= 0)
			break;
		rem -= res;
		cnt += res;
		if (rem <= 0)
			break;
		ptr += res;
	}

	if (res < 0 && cnt == 0) // QVR: do not discard already decoded bytes on trailing error
		return res;
	return cnt;
}
// QVR BEGIN: stb_vorbis's open and read (the Quest's decoder)
#endif	/* VORBIS_HAVE_LIB */

#include "vr/iw/snd_vorbis_stb.c" // QVR: stb_vorbis's open and read (the Quest's decoder) (moved out as it was)

static qboolean S_VORBIS_CodecOpenStream (snd_stream_t *stream)
{
	vorbis_stream_t *vs;
	qboolean ok;

	vs = (vorbis_stream_t *) Z_Malloc(sizeof(vorbis_stream_t));
	stream->priv = vs;
#if VORBIS_HAVE_STB
	if (S_VORBIS_UseStb ())
		ok = S_VORBIS_OpenStb (stream, vs);
	else
#endif
	{
#if VORBIS_HAVE_LIB
		ok = S_VORBIS_OpenLib (stream, vs);
#else
		ok = false;
#endif
	}
	if (!ok)
	{
		Z_Free(vs);
		stream->priv = NULL;
		return false;
	}

	stream->info.channels = vs->channels;
	stream->info.bits = VORBIS_SAMPLEBITS;
	stream->info.width = VORBIS_SAMPLEWIDTH;
	return true;
}

static int S_VORBIS_CodecReadStream (snd_stream_t *stream, int bytes, void *buffer)
{
	vorbis_stream_t *vs = (vorbis_stream_t *) stream->priv;

#if VORBIS_HAVE_STB
	if (vs->stb)
		return S_VORBIS_ReadStb (vs, bytes, buffer);
#endif
#if VORBIS_HAVE_LIB
	return S_VORBIS_ReadLib (vs, bytes, buffer);
#else
	return -1;
#endif
}
// QVR END

static void S_VORBIS_CodecCloseStream (snd_stream_t *stream)
{
	// QVR BEGIN: libvorbisfile or stb_vorbis
	vorbis_stream_t *vs = (vorbis_stream_t *) stream->priv;

#if VORBIS_HAVE_STB
	if (vs->stb)
		stb_vorbis_close (vs->stb);	/* (not the file: S_CodecUtilClose's) */
	else
#endif
	{
#if VORBIS_HAVE_LIB
		ov_clear(&vs->ov);
#endif
	}
	Z_Free(vs);
	// QVR END
	S_CodecUtilClose(&stream);
}

static int S_VORBIS_CodecRewindStream (snd_stream_t *stream)
{
	// QVR BEGIN: libvorbisfile or stb_vorbis
	vorbis_stream_t *vs = (vorbis_stream_t *) stream->priv;

#if VORBIS_HAVE_STB
	if (vs->stb)
		return stb_vorbis_seek_start (vs->stb) ? 0 : -1;
#endif
#if VORBIS_HAVE_LIB
/* for libvorbisfile, the ov_time_seek() position argument
 * is seconds as doubles, whereas for Tremor libvorbisidec
 * it is milliseconds as 64 bit integers.
 */
	return ov_time_seek (&vs->ov, 0);
#else
	return -1;
#endif
	// QVR END
}

snd_codec_t vorbis_codec =
{
	CODECTYPE_VORBIS,
	true,	/* always available. */
	"ogg",
	S_VORBIS_CodecInitialize,
	S_VORBIS_CodecShutdown,
	S_VORBIS_CodecOpenStream,
	S_VORBIS_CodecReadStream,
	S_VORBIS_CodecRewindStream,
	NULL, /* jump */
	S_VORBIS_CodecCloseStream,
	NULL
};

#endif	/* USE_CODEC_VORBIS */

