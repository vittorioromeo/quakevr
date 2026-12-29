// QVR: pause-reason bitmask, click-free target gain, and async background stream decoding.
// Included by bgmusic.c (one translation unit). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// seat-shared: music pause reason mask (each subsystem owns its own bit so unpausing one never overrides another)
static unsigned int	bgm_pausemask;

static void BGM_ApplyPauseState (void)
{
	if (!bgmstream)
		return;
	if (bgm_pausemask)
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
	bgm_pausemask |= reason;
	BGM_ApplyPauseState ();
}

void BGM_ResumeFor (unsigned int reason)
{
	bgm_pausemask &= ~reason;
	BGM_ApplyPauseState ();
}

float BGM_DesiredGain (void)
{
	if (!bgmstream || bgmstream->status != STREAM_PLAY || bgm_pausemask || bgmvolume.value <= 0.f)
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
		BGM_Stop ();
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

static void BGM_UpdateStreamAsync (void)
{
	int	bufferSamples, fileSamples, fileBytes, frameBytes;
	int	polled, res = 0;
	void	*readyBuf = NULL;
	const int loop = (bgmstream->loop && bgmloop) ? 1 : 0;

	if (bgmstream->status != STREAM_PLAY || bgm_pausemask)
		return;

	if (bgmstream->info.rate <= 0 || bgmstream->info.width <= 0 || bgmstream->info.channels <= 0)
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

	frameBytes = bgmstream->info.width * bgmstream->info.channels;

	/* Drain any already-finished async decode chunk first (zero main-thread stall). */
	polled = VR_MusicAsyncPoll (bgmstream, &res, &readyBuf);
	if (polled == 1)
	{
		BGM_HandleDecodeResult (res, (const byte *) readyBuf);
		if (!bgmstream)
			return;
	}
	else if (polled == 2)
	{
		/* Worker still decoding; only wait if the raw ring is completely starved. */
		if (s_rawend <= paintedtime)
		{
			VR_MusicAsyncWait ();
			polled = VR_MusicAsyncPoll (bgmstream, &res, &readyBuf);
			if (polled == 1)
			{
				BGM_HandleDecodeResult (res, (const byte *) readyBuf);
				if (!bgmstream)
					return;
			}
		}
		else
			return;
	}

	/* Compute how much more PCM the raw ring can accept and prefetch the next chunk asynchronously. */
	bufferSamples = MAX_RAW_SAMPLES - (s_rawend - paintedtime);
	if (bufferSamples <= 0)
		return;
	fileSamples = bufferSamples * bgmstream->info.rate / shm->speed;
	if (fileSamples <= 0)
		return;
	fileBytes = fileSamples * frameBytes;
	if (fileBytes > 16384)
		fileBytes = (16384 / frameBytes) * frameBytes;
	if (fileBytes < frameBytes)
		return;

	/* On initial start (raw ring empty), decode synchronously once so playback starts without a 1-frame gap, then kick async. */
	if (s_rawend <= paintedtime)
	{
		byte raw[16384];
		res = BGM_DecodeChunk (bgmstream, fileBytes, raw, loop);
		BGM_HandleDecodeResult (res, raw);
		if (!bgmstream)
			return;
		bufferSamples = MAX_RAW_SAMPLES - (s_rawend - paintedtime);
		fileSamples = bufferSamples > 0 ? bufferSamples * bgmstream->info.rate / shm->speed : 0;
		fileBytes = fileSamples * frameBytes;
		if (fileBytes > 16384)
			fileBytes = (16384 / frameBytes) * frameBytes;
		if (fileBytes < frameBytes)
			return;
	}

	if (!VR_MusicAsyncKick (bgmstream, fileBytes, BGM_DecodeChunk, loop))
	{
		/* No worker pool (early init/dedicated): fall back to synchronous decode. */
		byte raw[16384];
		res = BGM_DecodeChunk (bgmstream, fileBytes, raw, loop);
		BGM_HandleDecodeResult (res, raw);
	}
}
