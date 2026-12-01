// QVR: the channel calls deferred while the pool's mix runs.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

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
