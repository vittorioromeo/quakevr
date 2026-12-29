// QVR: stb_vorbis's open and read (the Quest's decoder).
// Moved as it was out of snd_vorbis.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

#if VORBIS_HAVE_STB
/* QVR: stb_vorbis reads the stream's part of its file itself (a pak's
 * entry, a rerelease's file in place: fh.start, fh.length) */
static qboolean S_VORBIS_OpenStb (snd_stream_t *stream, vorbis_stream_t *vs)
{
	stb_vorbis_info info;
	int err = 0;

	if (fseek (stream->fh.file, stream->fh.start, SEEK_SET) != 0)
	{
		Con_Printf ("Couldn't seek in %s.\n", stream->name);
		return false;
	}
	vs->stb = stb_vorbis_open_file_section (stream->fh.file, 0, &err, NULL, (unsigned int) stream->fh.length);
	if (!vs->stb)
	{
		Con_Printf ("%s is not a valid Ogg Vorbis file (stb_vorbis error %i).\n", stream->name, err);
		return false;
	}
	info = stb_vorbis_get_info (vs->stb);
	if (info.channels != 1 && info.channels != 2)
	{
		Con_Printf ("Unsupported number of channels %d in %s\n", info.channels, stream->name);
		stb_vorbis_close (vs->stb);
		vs->stb = NULL;
		return false;
	}
	if (info.sample_rate == 0)
	{
		Con_Printf ("Invalid sample rate 0 in %s\n", stream->name);
		stb_vorbis_close (vs->stb);
		vs->stb = NULL;
		return false;
	}
	stream->info.rate = (int) info.sample_rate;
	vs->channels = info.channels;
	return true;
}

/* host-endian signed 16-bit, interleaved, as ov_read gives it */
static int S_VORBIS_ReadStb (vorbis_stream_t *vs, int bytes, void *buffer)
{
	const int framebytes = VORBIS_SAMPLEWIDTH * vs->channels;
	int frames = bytes / framebytes, cnt = 0, got;
	short *ptr = (short *) buffer;

	while (frames > 0)
	{
		got = stb_vorbis_get_samples_short_interleaved (vs->stb, vs->channels, ptr, frames * vs->channels);
		if (got <= 0)
		{
			if (cnt == 0 && stb_vorbis_get_error (vs->stb) != VORBIS__no_error)
				return -1;
			break;
		}
		ptr += got * vs->channels;
		cnt += got * framebytes;
		frames -= got;
	}
	return cnt;
}
#endif	/* VORBIS_HAVE_STB */
