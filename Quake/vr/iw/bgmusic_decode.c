// QVR: vr_music_decode, the music decoder test.
// Moved as it was out of bgmusic.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/* QVR: vr_music_decode [track] [ms] [dump]: decodes the start of a CD track (the
 * map's own by default, 3000 ms) through the search, codec and stream
 * BGM_PlayCDtrack plays it with, and prints "VR music decode: track N ->
 * <file> (<ext>, <decoder>) R Hz, C ch: F frames, peak P, hash H, rewind ok"
 * (the loop's rewind reads the first block again) or why not.
 * For tests (questogg_test.sh: the Quest's Ogg decoder under -fakeandroid,
 * against the PC's) and Debug > Tools' "Music Decode". The codecs start with
 * the sound: none with -nosound.
 * dump (letters, digits, '_' and '-'): the decoded PCM is also written to <game dir>/<dump>.pcm, the samples as they
 * come, and the first block read again after the rewind to <dump>_rw.pcm (a decoder's output compared with
 * another's). */
static void BGM_Decode_f (void)
{
	const char *exts[countof(wanted_handlers)];
	unsigned int types[countof(wanted_handlers)];
	const int track = Cmd_Argc () > 1 ? atoi (Cmd_Argv (1)) : cl.cdtrack;
	const int ms = Cmd_Argc () > 2 ? q_max (1, atoi (Cmd_Argv (2))) : 3000;
	vr_musicfile_t file;
	snd_stream_t *stream;
	const char *decoder;
	byte raw[16384];
	unsigned int hash = 2166136261u, firsthash = 0;	/* FNV-1a of the PCM bytes (all, the first block's) */
	const char *rewound;
	int numexts, i, j, res = 0, frames = 0, want, framebytes, chunk, peak = 0, firstbytes = 0;
	const char *dumpname = Cmd_Argc () > 3 ? Cmd_Argv (3) : NULL;
	FILE *dump = NULL;

	numexts = BGM_StreamerExts (exts, types);
	if (numexts == 0)
	{
		Con_Printf ("VR music decode: track %d -> no music codecs (the sound off, -noextmusic or bgm_extmusic 0)\n", track);
		return;
	}
	if (!VR_FindMusicTrack (track, exts, numexts, &file))
	{
		Con_Printf ("VR music decode: track %d -> none\n", track);
		return;
	}
	for (i = 0; i < numexts && q_strcasecmp (exts[i], file.ext); i++)
		;
	if (i == numexts)
		return;
	stream = S_CodecOpenStreamAt (file.path, file.offset, file.length, file.pak, file.name, types[i], false);
	if (!stream)
	{
		Con_Printf ("VR music decode: track %d -> %s: not opened\n", track, file.path);
		return;
	}

	if (dumpname)
	{
		char dumppath[MAX_OSPATH];
		for (j = 0; dumpname[j] && (q_isalpha (dumpname[j]) || q_isdigit (dumpname[j]) || dumpname[j] == '_' || dumpname[j] == '-'); j++)
			;
		if (!j || dumpname[j] || q_snprintf (dumppath, sizeof (dumppath), "%s/%s.pcm", com_gamedir, dumpname) >= (int) sizeof (dumppath) ||
			!(dump = Sys_fopen (dumppath, "wb")))
		{
			Con_Printf ("VR music decode: track %d -> %s: no dump to \"%s\" (letters, digits, '_', '-')\n", track, file.path, dumpname);
			S_CodecCloseStream (stream);
			return;
		}
	}
	decoder = file.ext;
#if defined(USE_CODEC_VORBIS)
	if (types[i] == CODECTYPE_VORBIS)
		decoder = S_VORBIS_DecoderName ();
#endif
	framebytes = stream->info.width * stream->info.channels;
	want = (int) ((long long) stream->info.rate * ms / 1000);
	while (framebytes > 0 && frames < want)
	{
		chunk = q_min ((int) sizeof (raw) / framebytes, want - frames) * framebytes;
		res = S_CodecReadStream (stream, chunk, raw);
		if (res <= 0)
			break;
		if (dump)
			fwrite (raw, 1, res, dump);
		for (j = 0; j < res; j++)
			hash = (hash ^ raw[j]) * 16777619u;
		if (!firstbytes)
		{
			firstbytes = res;
			firsthash = hash;
		}
		if (stream->info.width == 2)
		{
			for (j = 0; j + 1 < res; j += 2)
			{
				short s;
				memcpy (&s, raw + j, sizeof (s));
				peak = q_max (peak, abs (s));
			}
		}
		frames += res / framebytes;
	}
	/* the loop's rewind (every CD track loops): the first block again, the same bytes */
	rewound = "rewind failed";
	if (firstbytes > 0 && S_CodecRewindStream (stream) == 0 && S_CodecReadStream (stream, firstbytes, raw) == firstbytes)
	{
		unsigned int again = 2166136261u;
		for (j = 0; j < firstbytes; j++)
			again = (again ^ raw[j]) * 16777619u;
		rewound = again == firsthash ? "rewind ok" : "rewind differs";
		if (dump)
		{
			char rwpath[MAX_OSPATH];
			FILE *rw;
			q_snprintf (rwpath, sizeof (rwpath), "%s/%s_rw.pcm", com_gamedir, dumpname);
			if ((rw = Sys_fopen (rwpath, "wb")) != NULL)
			{
				fwrite (raw, 1, firstbytes, rw);
				fclose (rw);
			}
		}
	}
	Con_Printf ("VR music decode: track %d -> %s%s%s (%s, %s) %d Hz, %d ch: %d frames, peak %d, hash %08x, %s%s\n", track,
		file.path, file.pak ? " : " : "", file.pak ? file.name : "", file.ext, decoder, stream->info.rate,
		stream->info.channels, frames, peak, hash, rewound, res < 0 ? ", read error" : "");
	if (dump)
		fclose (dump);
	S_CodecCloseStream (stream);
}
