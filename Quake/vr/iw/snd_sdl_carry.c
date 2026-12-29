// QVR: one sound carried over a level's load, mixed in by the device's callback.
// Included by snd_sdl.c (one translation unit). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// A load stops every sound, and nothing paints the ring buffer while it runs. The device's own thread goes on asking for
// samples, so a sound handed to it whole is heard whole (S_CarrySound: the portal's, vr_gatetransition.cpp). Written
// under SDL's audio lock; freed by the main thread only. Its state is the device's (dma_t's carry).
static void SNDDMA_PaintCarry (short *out, int frames)
{
	int i, c;

	for (i = 0; i < frames && shm->carrypos < shm->carrylength; i++, shm->carrypos++)
	{
		for (c = 0; c < shm->channels; c++, out++)
			*out = (short) CLAMP (-32768, *out + shm->carry[shm->carrypos], 32767);
	}
}

// Takes over the samples (VR_HeapAlloc's); the one before ends. False: not a 16-bit device, the samples freed.
qboolean SNDDMA_Carry (short *data, int length)
{
	short *old;

	if (!data || length <= 0 || !shm || shm->samplebits != 16)
	{
		if (data)
			VR_HeapFree (data);
		return false;
	}
	if (snd_sdl_dev)
		SDL_LockAudioDevice (snd_sdl_dev);
	old = shm->carry;
	shm->carry = data;
	shm->carrylength = length;
	shm->carrypos = 0;
	if (snd_sdl_dev)
		SDL_UnlockAudioDevice (snd_sdl_dev);
	if (old)
		VR_HeapFree (old);
	return true;
}

void SNDDMA_StopCarry (void)
{
	short *old;

	if (!shm || !shm->carry)
		return;
	if (snd_sdl_dev)
		SDL_LockAudioDevice (snd_sdl_dev);
	old = shm->carry;
	shm->carry = NULL;
	shm->carrylength = shm->carrypos = 0;
	if (snd_sdl_dev)
		SDL_UnlockAudioDevice (snd_sdl_dev);
	VR_HeapFree (old);
}

// Seconds of it heard so far; *length: of all of it (0: none).
float SNDDMA_Carried (float *length)
{
	int pos = 0, all = 0, speed = 1;

	if (shm)
	{
		if (snd_sdl_dev)
			SDL_LockAudioDevice (snd_sdl_dev);
		pos = shm->carrypos;
		all = shm->carrylength;
		speed = shm->speed;
		if (snd_sdl_dev)
			SDL_UnlockAudioDevice (snd_sdl_dev);
	}
	*length = (float) all / speed;
	return (float) pos / speed;
}
