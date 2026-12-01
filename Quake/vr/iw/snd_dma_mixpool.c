// QVR: whether S_Update leaves its paint to the pool's mix.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: whether S_Update leaves its paint to the pool's mix (snd_mixasync_lead): a mix ran on the pool since the last
// S_Update (one is posted every screen update) and what is painted leads the device by the share of the mix-ahead
static qboolean S_MixLeftToPool (void)
{
	const int kicked = snd_mixstats.kicks != snd_mixstats.lastkicks;
	int lead;
	snd_mixstats.lastkicks = snd_mixstats.kicks;
	if (!kicked || !snd_mixasync.value || snd_mixasync_lead.value <= 0.f || snd_noextraupdate.value || !shm)
		return false;
	SNDDMA_LockBuffer ();
	if (!shm->buffer)
	{
		SNDDMA_Submit ();
		return false;
	}
	GetSoundtime ();
	SNDDMA_Submit ();
	lead = paintedtime - soundtime;
	if (lead < (int) (snd_mixasync_lead.value * _snd_mixahead.value * shm->speed))
		return false;
	snd_mixstats.lefttopool++;
	return true;
}
