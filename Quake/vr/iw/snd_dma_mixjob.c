// QVR: the mix-ahead painted on the thread pool.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: snd_mixtrace: a mix's line
static void S_MixTracePrint (const char *what, const sndmixrec_t *r)
{
	const double rate = shm && shm->speed ? shm->speed / 1000.0 : 44.1;
	// (short lines, each with the tag: the console's log wraps long ones)
	Con_Printf ("mixtrace %s paint %d: %.3f ms on %s, %.3f queued; lock %.3f clock %.3f paint %.3f submit %.3f\n", what,
		r->seq, r->ms, r->thread == 0 ? "a pool worker" : r->thread == 1 ? "main at its join" : "main", r->queuedms,
		r->lockms, r->clockms, r->paintms, r->submitms);
	Con_Printf ("mixtrace   sound: %d samples (%.1f ms), lead %.1f ms, the device moved %.1f ms, %d channels\n", r->samples,
		r->samples / rate, r->lead / rate, r->moved / rate, r->channels);
	Con_Printf ("mixtrace   voices: %.3f ms (choice %.3f render %.3f), %d voices x %d frames, %d started, %d held\n",
		r->vr.spatialMs, r->vr.selectMs, r->vr.renderMs, r->vr.voices, r->vr.blocks, r->vr.started, r->vr.held);
	Con_Printf ("mixtrace   loops: sources %d here + %d helpers (idle %.3f ms), lanes %d + %d (idle %.3f ms)\n",
		r->vr.srcCaller, r->vr.srcHelpers, r->vr.srcWaitMs, r->vr.laneCaller, r->vr.laneHelpers, r->vr.laneWaitMs);
	Con_Printf ("mixtrace   thread: cpu %.3f ms, preempted %d, waits %d, page faults %d\n", r->vr.cpuMs, r->vr.preempted,
		r->vr.waited, r->vr.faults);
	Con_Printf ("mixtrace   %s\n", r->vr.pool);
}

// QVR: snd_mixtrace: a mix's record made (S_Update_'s end, on its thread: t0 its start, then the device locked, the
// mix's end known, the paint done)
static void S_MixTraceNote (sndmixrec_t *rec, double t0, double t1, double t2, double t3)
{
	const double now = Sys_DoubleTime ();
	VR_SndMixNote (1, &rec->vr);
	rec->seq = snd_mixstats.paints;
	rec->thread = !VR_OnMainThread () ? 0 : snd_mixjobqueued >= 0.0 ? 1 : 2;
	rec->queuedms = q_max (snd_mixjobqueued, 0.0);
	rec->ms = (now - t0) * 1000.0;
	rec->lockms = (t1 - t0) * 1000.0;
	rec->clockms = (t2 - t1) * 1000.0;
	rec->paintms = (t3 - t2) * 1000.0;
	rec->submitms = (now - t3) * 1000.0;
	if (rec->ms > snd_mixrecworst.ms)
		snd_mixrecworst = *rec;
	if (rec->ms >= snd_mixtrace.value && snd_mixreccount < SND_MIXRECS)
		snd_mixrecs[snd_mixreccount++] = *rec;
}

// QVR: snd_mixtrace: the lines of the mixes since the last join (the main thread, no mix on the pool)
static void S_MixTraceFlush (void)
{
	int i;
	for (i = 0; i < snd_mixreccount; i++)
		S_MixTracePrint ("mix", &snd_mixrecs[i]);
	snd_mixreccount = 0;
}

// QVR: the mix-ahead painted on the thread pool while the screen updates (snd_mixasync; vr/vr_audio.cpp VR_SndJobPost;
// docs/vr-port/archive/ROUND22.md, "Sound mix off the render path"), where R_RenderScene's S_ExtraUpdate painted it
static void S_MixJob (void *unused)
{
	const double t0 = Sys_DoubleTime ();
	const double queued = (t0 - snd_mixstats.posttime) * 1000.0; // (deepquest4: in the pool's queue)
	double ms;
	(void) unused;
	snd_mixjobqueued = queued; // (snd_mixtrace)
	S_Update_ ();
	snd_mixjobqueued = -1.0;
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
	if (CL_SeatDesk () > 0 && CL_SeatIndex () != 0)
		return; // (mixedseats: the desk seat's view being drawn: the mix is the headset player's, S_Update's)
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

// QVR: a mix still paints on its thread (snd_testclock: never told, or the samples would go by the threads' timing)
qboolean S_UpdateLater (void)
{
	snd_mixstats.late = snd_mixstats.posted && snd_testclock.value <= 0.f && !VR_SndJobReady ();
	return snd_mixstats.late;
}

qboolean S_UpdateIsLate (void)
{
	const qboolean late = snd_mixstats.late;
	snd_mixstats.late = false;
	return late;
}

void S_MixJoinAt (const char *file, int line)
{
	double	t0, ms;
	int	i;

	if (!VR_OnMainThread ())
		return;
	if (!snd_mixstats.posted)
	{
		S_MixTraceFlush ();
		S_RunDeferred (); // QVR: (none, unless the mix was joined by a path that left them)
		return;
	}
	t0 = Sys_DoubleTime ();
	snd_mixstats.posted = false;
	VR_SndJobWait ();
	ms = (Sys_DoubleTime () - t0) * 1000.0;
	if (snd_mixtrace.value > 0.f && ms >= snd_mixtrace.value)
		Con_Printf ("mixtrace join at %s:%d waited %.3f ms\n", COM_SkipPath (file), line, ms);
	S_MixTraceFlush ();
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
	// QVR: the calls queued while it ran (snd_deferstarts), in order (snd_mixtrace: when they took that long)
	t0 = Sys_DoubleTime ();
	i = snd_deferredcount;
	S_RunDeferred ();
	ms = (Sys_DoubleTime () - t0) * 1000.0;
	if (snd_mixtrace.value > 0.f && ms >= snd_mixtrace.value)
		Con_Printf ("mixtrace deferred: %d calls run at %s:%d, %.3f ms\n", i, COM_SkipPath (file), line, ms);
}

// QVR: q_sound.h's checked reads (development builds, the VR module's C++): on the main thread the channels and the
// mix's clock are read only with no mix on the pool; off it, they are the mix's own reads (its hooks)
void S_MixCheckAt (const char *file, int line)
{
	if (VR_OnMainThread () && snd_mixstats.posted)
		VR_SndMixRace (file, line);
}
