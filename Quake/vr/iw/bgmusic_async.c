// QVR: pause-reason bitmask, click-free target gain, and async background stream decoding.
// Included by bgmusic.c (one translation unit). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

static void BGM_ApplyPauseState (void)
{
	if (!bgmstream)
		return;
	if (bgmsource.pausemask)
	{
		if (bgmstream->status == STREAM_PLAY)
		{
			bgmstream->status = STREAM_PAUSE;
			bgmstream->volume = 0.f;
		}
	}
	else if (bgmstream->status == STREAM_PAUSE)
	{
		bgmstream->status = STREAM_PLAY;
	}
}

void BGM_PauseFor (unsigned int reason)
{
	bgmsource.pausemask |= reason;
	BGM_ApplyPauseState ();
}

void BGM_ResumeFor (unsigned int reason)
{
	bgmsource.pausemask &= ~reason;
	BGM_ApplyPauseState ();
}

float BGM_DesiredGain (void)
{
	if (!bgmstream || bgmstream->status != STREAM_PLAY || bgmsource.pausemask || bgmvolume.value <= 0.f)
		return 0.f;
	return CLAMP (0.f, bgmvolume.value, 1.f);
}

// Worker-safe decode chunk (no Con_Printf; returns >0 bytes, 0 clean EOF, <0 error code).
static int BGM_DecodeChunk (void *opaque, int maxBytes, void *buf, int loop)
{
	snd_stream_t *stream = (snd_stream_t *) opaque;
	qboolean did_rewind = false;

	for (;;)
	{
		int res = S_CodecReadStream (stream, maxBytes, buf);
		if (res > 0)
			return res;
		if (res == 0)
		{
			if (loop)
			{
				if (did_rewind)
					return -1001;
				res = S_CodecRewindStream (stream);
				if (res != 0)
					return res < 0 ? res : -1002;
				did_rewind = true;
				continue;
			}
			return 0;
		}
		return res;
	}
}

static void BGM_HandleDecodeResult (int res, const byte *buf)
{
	const int frameBytes = bgmstream->info.width * bgmstream->info.channels;
	if (res > 0)
	{
		const int fileSamples = res / frameBytes;
		if (fileSamples > 0)
			S_RawSamples (fileSamples, bgmstream->info.rate, bgmstream->info.width, bgmstream->info.channels, (byte *) buf, 1.f);
	}
	else if (res == 0)
	{
		// The decoder reaches EOF ahead of playback. Let the mixer consume the last chunk.
		bgmsource.draining = true;
	}
	else if (res == -1001)
	{
		Con_Printf ("Stream keeps returning EOF.\n");
		BGM_Stop ();
	}
	else if (res == -1002)
	{
		Con_Printf ("Stream seek error, stopping.\n");
		BGM_Stop ();
	}
	else
	{
		Con_Printf ("Stream read error (%i), stopping.\n", res);
		BGM_Stop ();
	}
}

// Number of complete source frames that fit the ring and the decoder's scratch buffer.
// Use a wide product even for small chunks: the source can be 192 kHz or higher.
static int BGM_ChunkBytes (int frameBytes)
{
	const int room = MAX_RAW_SAMPLES - (s_rawend - paintedtime);
	const int maxFrames = 16384 / frameBytes;
	const long long frames = (long long)room * bgmstream->info.rate / shm->speed;
	return room > 0 ? (int)q_min (frames, maxFrames) * frameBytes : 0;
}

static void BGM_DecodeNow (int bytes, int loop)
{
	byte raw[16384];
	int res = BGM_DecodeChunk (bgmstream, bytes, raw, loop);
	BGM_HandleDecodeResult (res, raw);
}

static void BGM_UpdateStreamAsync (void)
{
	int bytes, frameBytes, polled, res = 0;
	void *readyBuf = NULL;
	const int loop = bgmstream->loop && bgmloop;

	if (bgmstream->status != STREAM_PLAY || bgmsource.pausemask || !shm || shm->speed <= 0)
		return;
	if (bgmsource.draining)
	{
		if (s_rawend <= paintedtime)
			BGM_Stop ();
		return;
	}
	if (bgmstream->info.rate <= 0 || bgmstream->info.width < 1 || bgmstream->info.width > 2 ||
		bgmstream->info.channels < 1 || bgmstream->info.channels > 2)
	{
		BGM_Stop ();
		return;
	}
	if (bgmvolume.value <= 0.f)
		return;
	if (s_rawend < paintedtime)
	{
		s_rawend = paintedtime;
		S_RawClear ();
	}

	// Only block when starved. The same poll takes ownership of the result in both cases.
	polled = VR_MusicAsyncPoll (bgmstream, &res, &readyBuf, s_rawend == paintedtime);
	if (polled == 2)
		return;
	if (polled == 1)
	{
		BGM_HandleDecodeResult (res, (const byte *)readyBuf);
		if (!bgmstream || bgmsource.draining)
			return;
	}

	frameBytes = bgmstream->info.width * bgmstream->info.channels;
	bytes = BGM_ChunkBytes (frameBytes);
	if (s_rawend == paintedtime && bytes)
	{
		// Prime the first frame synchronously, then prefetch while it plays.
		BGM_DecodeNow (bytes, loop);
		if (!bgmstream || bgmsource.draining)
			return;
		bytes = BGM_ChunkBytes (frameBytes);
	}
	if (bytes && !VR_MusicAsyncKick (bgmstream, bytes, BGM_DecodeChunk, loop))
		BGM_DecodeNow (bytes, loop); // no worker pool during early startup
}
