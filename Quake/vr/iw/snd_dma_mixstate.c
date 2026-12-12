// QVR: the pool's mix and the deferred channel calls: cvars and state.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: the mix-ahead painted on the game's thread pool while the screen updates (S_MixKick: R_RenderScene's S_ExtraUpdate
// was it), joined before anything else touches the sound (S_MixJoin); 0: in R_RenderScene on the main thread, as it was
cvar_t		snd_mixasync = {"snd_mixasync", "1", CVAR_NONE};
// QVR: S_Update's own paint left to the pool's mix while what is painted leads the device by at least this share of the
// mix-ahead (questframe, 2026-11-28): with both painting, whichever paint crossed the spatial audio's next frame took its
// reverb's convolution (~2 ms on the Quest), so every other one landed on the main thread (the hub: 2.1-3.4 ms every
// 3-10 frames). 0: S_Update paints too, as it did; a lead under it (a long frame) still paints there.
cvar_t		snd_mixasync_lead = {"snd_mixasync_lead", "0.6", CVAR_NONE};
// QVR: a sound started on the main thread while the pool's mix runs waits in a queue instead of joining the mix
// (questspikes, 2026-11-29): the frame's view set-up (gore sounds, the gadget's chime) came just after the screen
// update's kick, so each such frame waited for the whole mix (4-11 ms on the Quest in a gore burst, the pool busy with
// Box3D). The next join (S_Update's, before the next kick, or any other sound call's) starts them in order, so the same
// mix paints them at the same paintedtime. 0: every start joins at once, as before.
cvar_t		snd_deferstarts = {"snd_deferstarts", "1", CVAR_NONE};
// QVR: a precache of a sound already in the table and loaded only looks its name up, without joining the pool's mix
// (sndwait, 2026-12-07: a monster spawned mid-game, and the VR code's own precaches of its sounds, waited 4-8 ms on the
// Quest for the mix at snd_dma.c S_PrecacheSoundPinned). Safe: S_PrecacheLoaded's comment. 0: every precache joins, as
// before. snd_mixstats counts those that did not.
cvar_t		snd_precachenowait = {"snd_precachenowait", "1", CVAR_NONE};
// seat-shared: snd_mixstats: the precaches that skipped the join (snd_precachenowait) since the last reset
static int		snd_precachenowaits;
// seat-shared: (the same) ... of them those made while a mix was on the pool (a wait they spared)
static int		snd_precachenowaitsposted;
typedef struct
{
	int		kind;		// SND_DEFER_*
	int		entnum, entchannel, seat;
	sfx_t		*sfx;
	vec3_t		origin;
	float		fvol, attenuation, pitch;
} snddeferred_t;
enum { SND_DEFER_START, SND_DEFER_MOVE };
#define SND_DEFERRED_MAX	128
// seat-shared: the mix's one queue, each call keeping the seat it was made in (S_RunDeferred makes it in that seat)
static snddeferred_t	snd_deferred[SND_DEFERRED_MAX];
// seat-shared: (the same)
static int		snd_deferredcount;
// seat-shared: (the same) snd_mixstats: queued since the last reset
static int		snd_deferredtotal;
// seat-shared: (the same) ... the most at one join
static int		snd_deferredmax;
static void S_StartChannel (int entnum, int entchannel, sfx_t *sfx, vec3_t origin, float fvol, float attenuation, float pitch);
static void S_MoveEntityChannels (int entnum, const vec3_t origin);

// QVR: the pool's mix (S_MixKick .. S_MixJoin) and the mix-ahead's margin, since start-up or `snd_mixstats reset`.
// Written by S_Update_ on either thread (never both at once: the main thread joins first); read on the main thread.
typedef struct
{
	qboolean	posted;		// a mix on the pool, not joined yet (the main thread's)
	int		kicks;		// mixes posted to the pool
	int		waits;		// joins that waited over 50 microseconds for it
	double		jobms;		// the posted mixes' time, summed (on whichever thread ran them)
	double		waitms;		// the joins' time, summed (the main thread's cost besides the kick)
	int		paints;		// S_Update_ calls that painted
	int		underruns;	// ... that found the device past what was painted (it played old samples: a glitch)
	int		minlead;	// sample pairs painted ahead of the device at a paint's start, the least (-1: none yet)
	int		lefttopool;	// S_Update paints left to the pool's mix (snd_mixasync_lead)
	int		lastkicks;	// kicks at the last S_Update (a mix ran on the pool since: the pool works)
	// (deepquest4) the worst of them: one mix's time, one join's wait, and a posted mix's time in the pool's queue
	// before it started (summed and the worst; posttime: when the last one was posted)
	double		jobmax;
	double		waitmax;
	double		queuems;
	double		queuemax;
	double		posttime;
	// (mixstall, snd_mixnowait) the frames' updates that found a worker still mixing and were made at the next kick, and
	// the frame joins that waited after all (the mix later than snd_mixnowait)
	int		late;
	int		lateforced;
	int		updates;	// S_Update calls that ran (each frame's one: at its end or at the next kick)
} sndmixstats_t;
static sndmixstats_t	snd_mixstats = {false, 0, 0, 0.0, 0.0, 0, 0, -1, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0};
// QVR: snd_mixstats: the joins that found a mix posted, by where (S_MixJoin's __FILE__ and __LINE__)
typedef struct
{
	const char	*file;
	int		line, joins, waits;
	double		ms;
} sndjoinsite_t;
#define SND_JOINSITES	32
static sndjoinsite_t	snd_joinsites[SND_JOINSITES];
// QVR: the frame's own sound update may leave a mix a worker still runs (mixstall, 2026-12-12). The update
// (BGM_Update, S_Update: right after the screen update the mix was posted before) joins the mix every frame; on the
// Quest, in a blast, the mix's worker was off its core for 4-10 ms at a time (a mix of 1.2-3.3 ms of CPU lasted 5-13
// ms, once 21) and the main thread stood waiting for it. The cause was the pool (5 workers on the game's 3 CPUs:
// vr_jobs_engine.cpp fitCpus, fixed there). This is a guard for a mix late for any other reason, OFF by default (0:
// the frame joins and waits, as it always did): while the mix is under way and was posted less than this many
// milliseconds ago, the update is left for the next kick (S_MixKick, before the next screen update: the music fed,
// the channels spatialized with the listener it was called with, then the new mix), and the sounds started
// meanwhile stay queued (snd_deferstarts) for the same join. No mix is posted without an update before it, and no
// update is later than this; what the mix paints is ahead of the device by the mix-ahead (0.1 s), so a mix this
// late is still in time. Not covered: the VR code's own reads of the channels in the next frame's logic (the loop
// sounds: drill, slide, torches) still join. snd_mixstats counts both; vr_snd_nowait_test.
cvar_t		snd_mixnowait = {"snd_mixnowait", "0", CVAR_NONE};
// QVR: a test's aid (vr_snd_nowait_test): the pool's mix lasts this many milliseconds longer (its thread spinning, as
// a worker the system does not schedule). 0: off.
cvar_t		snd_mixtest_slow = {"snd_mixtest_slow", "0", CVAR_NONE};
typedef struct
{
	qboolean	pending;	// S_Update found a worker still mixing: made at the next kick
	vec3_t		origin, forward, right, up; // ... with the listener it was called with
} sndlateupdate_t;
// seat-shared: the mix's (one mix): the frame's update left for the next kick (snd_mixnowait)
static sndlateupdate_t	snd_lateupdate;
// QVR: snd_mixtrace <ms> (mixstall, 2026-12-12): every mix (S_Update_) and every join's wait of at least that many
// milliseconds printed with what it was made of -- the sound it painted, its stages, the voices' render and who ran
// its parallel loops, its thread's CPU time against its wall time (the rest: waiting or not scheduled), what the pool
// ran as it began. snd_mixstats lists the worst one since its reset. 0: off, nothing measured.
cvar_t		snd_mixtrace = {"snd_mixtrace", "0", CVAR_NONE};
typedef struct
{
	int		seq;		// which paint (snd_mixstats.paints)
	int		thread;		// 0 a pool worker, 1 the main thread at a join (the job still queued: run there), 2 the main thread's own paint
	double		ms, queuedms, lockms, clockms, paintms, submitms; // all of it; in the pool's queue before; its stages
	int		samples;	// sample pairs painted
	int		lead;		// ... painted ahead of the device as it began (under 0: an underrun)
	int		moved;		// ... the device played since the mix before
	int		channels;	// channels playing
	vrsndmixnote_t	vr;		// the voices' part, the thread's (VR_SndMixNote)
} sndmixrec_t;
#define SND_MIXRECS	16
// seat-shared: the mix's (one mix): snd_mixtrace's lines for the next join to print (the mix may be the pool's)
static sndmixrec_t	snd_mixrecs[SND_MIXRECS];
// seat-shared: (the same)
static int		snd_mixreccount;
// seat-shared: (the same) the longest mix since `snd_mixstats reset`
static sndmixrec_t	snd_mixrecworst;
// seat-shared: (the same) the pool's job's time in the queue for its S_Update_'s line (under 0: not the job)
static double		snd_mixjobqueued = -1.0;
// seat-shared: (the same) the device's place at the mix before
static int		snd_mixlastsoundtime;
static void S_MixTracePrint (const char *what, const sndmixrec_t *r);
