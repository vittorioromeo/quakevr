// QVR: snd_mixstats.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: snd_mixstats [reset]: the pool's mix (snd_mixasync) and the mix-ahead's margin since the last reset
static void S_MixStats_f (void)
{
	const double rate = shm && shm->speed ? shm->speed / 1000.0 : 1.0;
	int i;
	S_MixJoin ();
	Con_Printf ("snd_mixstats: async %g, %d mixes posted (%.3f ms each on the pool), joins %.4f ms each (%d waited), "
		"%d paints, %d underruns, least lead %.1f ms (mixahead %g), %d main paints left to the pool (snd_mixasync_lead %g)\n",
		snd_mixasync.value, snd_mixstats.kicks,
		snd_mixstats.kicks ? snd_mixstats.jobms / snd_mixstats.kicks : 0.0,
		snd_mixstats.kicks ? snd_mixstats.waitms / snd_mixstats.kicks : 0.0, snd_mixstats.waits, snd_mixstats.paints,
		snd_mixstats.underruns, snd_mixstats.minlead >= 0 ? snd_mixstats.minlead / rate : -1.0, _snd_mixahead.value,
		snd_mixstats.lefttopool, snd_mixasync_lead.value);
	Con_Printf ("  the worst: a mix %.3f ms, a join's wait %.3f ms; a mix's wait in the pool's queue %.3f ms each, at "
		"most %.3f\n", snd_mixstats.jobmax, snd_mixstats.waitmax,
		snd_mixstats.kicks ? snd_mixstats.queuems / snd_mixstats.kicks : 0.0, snd_mixstats.queuemax); // (deepquest4)
	Con_Printf ("  %d sound calls queued while the mix ran (snd_deferstarts %g), at most %d at a join\n", snd_deferredtotal,
		snd_deferstarts.value, snd_deferredmax);
	Con_Printf ("  %d precaches of a loaded sound did not join (snd_precachenowait %g), %d of them with a mix on the "
		"pool\n", snd_precachenowaits, snd_precachenowait.value, snd_precachenowaitsposted); // (sndwait)
	for (i = 0; i < SND_JOINSITES && snd_joinsites[i].file; i++)
	{
		const sndjoinsite_t *s = &snd_joinsites[i];
		Con_Printf ("  joined at %s:%d: %d (%d waited, %.4f ms each)\n", COM_SkipPath (s->file), s->line, s->joins,
			s->waits, s->ms / s->joins);
	}
	Con_Printf ("  %d frame updates left for the next kick (snd_mixnowait %g: a worker still mixing), %d waited after all\n",
		snd_mixstats.late, snd_mixnowait.value, snd_mixstats.lateforced); // (mixstall)
	if (snd_mixrecworst.ms > 0.0)
		S_MixTracePrint ("longest", &snd_mixrecworst);
	if (Cmd_Argc () > 1 && !q_strcasecmp (Cmd_Argv (1), "reset"))
	{
		memset (&snd_mixrecworst, 0, sizeof (snd_mixrecworst));
		sndmixstats_t fresh = {false, 0, 0, 0.0, 0.0, 0, 0, -1, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0};
		snd_mixstats = fresh;
		memset (snd_joinsites, 0, sizeof (snd_joinsites));
		snd_deferredtotal = snd_deferredmax = 0;
		snd_precachenowaits = snd_precachenowaitsposted = 0;
	}
}
