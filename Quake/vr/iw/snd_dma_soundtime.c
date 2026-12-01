// QVR: the sample counter rebased and the wrap test's jump.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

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
