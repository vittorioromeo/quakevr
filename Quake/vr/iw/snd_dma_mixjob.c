// QVR: the mix-ahead painted on the thread pool.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: the mix-ahead painted on the thread pool while the screen updates (snd_mixasync; vr/vr_audio.cpp VR_SndJobPost;
// docs/vr-port/archive/ROUND22.md, "Sound mix off the render path"), where R_RenderScene's S_ExtraUpdate painted it
static void S_MixJob (void *unused)
{
	const double t0 = Sys_DoubleTime ();
	const double queued = (t0 - snd_mixstats.posttime) * 1000.0; // (deepquest4: in the pool's queue)
	double ms;
	(void) unused;
	S_Update_ ();
	ms = (Sys_DoubleTime () - t0) * 1000.0;
	snd_mixstats.jobms += ms;
	snd_mixstats.jobmax = q_max (snd_mixstats.jobmax, ms);
	snd_mixstats.queuems += queued;
	snd_mixstats.queuemax = q_max (snd_mixstats.queuemax, queued);
}

void S_MixKick (qboolean extra)
{
	int		i, playing = 0;
	channel_t	*ch;

	if (snd_mixstats.posted || snd_noextraupdate.value)
		return; // (one on the pool at a time: the render's call finds the screen update's posted)
	if (!snd_mixasync.value || !sound_started || snd_blocked > 0)
	{
		if (extra)
			S_ExtraUpdate ();
		return;
	}
	// The playing sounds' samples in memory, at the head of the cache's LRU: a load is the main thread's (S_LoadSound
	// off it only looks), and every channel playing has its sound loaded already (S_StartSound), so this finds them.
	for (i = 0, ch = snd_channels; i < total_channels; i++, ch++)
	{
		if (ch->sfx)
		{
			S_LoadSound (ch->sfx);
			playing++;
		}
	}
	snd_mixstats.posttime = Sys_DoubleTime (); // (deepquest4: its time in the pool's queue)
	snd_mixstats.posted = VR_SndJobPost (S_MixJob) != 0;
	if (!snd_mixstats.posted)
	{
		if (extra)
			S_ExtraUpdate (); // (no thread pool)
		return;
	}
	snd_mixstats.kicks++;
	VR_SndPrecacheStress (playing); // QVR: (vr_snd_precache_test's frame, while the mix paints; else nothing)
}

void S_MixJoinAt (const char *file, int line)
{
	double	t0, ms;
	int	i;

	if (!VR_OnMainThread ())
		return;
	if (!snd_mixstats.posted)
	{
		S_RunDeferred (); // QVR: (none, unless the mix was joined by a path that left them)
		return;
	}
	t0 = Sys_DoubleTime ();
	snd_mixstats.posted = false;
	VR_SndJobWait ();
	ms = (Sys_DoubleTime () - t0) * 1000.0;
	snd_mixstats.waitms += ms;
	snd_mixstats.waitmax = q_max (snd_mixstats.waitmax, ms); // (deepquest4)
	if (ms > 0.05)
		snd_mixstats.waits++;
	for (i = 0; i < SND_JOINSITES; i++) // (snd_mixstats: who joined)
	{
		sndjoinsite_t *s = &snd_joinsites[i];
		if (s->file && (s->line != line || strcmp (s->file, file)))
			continue;
		s->file = file;
		s->line = line;
		s->joins++;
		s->waits += ms > 0.05;
		s->ms += ms;
		break;
	}
	S_RunDeferred (); // QVR: the calls queued while it ran (snd_deferstarts), in order
}

// QVR: q_sound.h's checked reads (development builds, the VR module's C++): on the main thread the channels and the
// mix's clock are read only with no mix on the pool; off it, they are the mix's own reads (its hooks)
void S_MixCheckAt (const char *file, int line)
{
	if (VR_OnMainThread () && snd_mixstats.posted)
		VR_SndMixRace (file, line);
}
