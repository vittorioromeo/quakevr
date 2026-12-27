// Quake/vk/vk_query.c -- timestamps, counts of samples, shader statistics and labels. Nothing here waits: a frame's results are taken
// when its place among the frames in flight comes round again, whatever the GPU gave by then.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"

#define ENTRIES		 8192 // queries remembered: some eighty frames of them
#define POOL_QUERIES 1024
#define PLACES		 2 // of every query: a pass of two views takes two (of a timestamp the first counts), and lavapipe two behind such a pass as well
#define MOST_BATCHES 32
#define MOST_OPEN	 16

typedef enum { P_TIME, P_SAMPLES, P_STATS, P_KINDS } poolkind_t;

typedef struct {
	uint64_t ticks, available;
} timestamp_t;

typedef struct {
	VkQueryPool  pool;
	int			 used; // of POOL_QUERIES / PLACES
	bool		 taken;
	timestamp_t *times; // only for P_TIME, kept for the life of this pool
} pool_t;

typedef struct {
	pool_t *pools;
	int		count;
} pools_t;

typedef struct {
	int32_t	 pool, place;
	uint32_t entry; // whose
	bool	 ends;	// a timestamp: the later one
} part_t;		// one query of Vulkan's: a timestamp, or a count between two interruptions of its pass

typedef struct {
	char	   name[48];
	qvk_stream stream;
} passname_t;

typedef struct {
	passname_t pass;
	uint32_t   from, to; // timestamp indices
	bool	   ended;
} passtime_t;

typedef struct {
	passname_t pass;
	uint64_t   from, to; // nanoseconds
} passresult_t;

typedef struct {
	pools_t	   kinds[P_KINDS];
	part_t	  *parts[P_KINDS];
	int		   numparts[P_KINDS], maxparts[P_KINDS];
	struct {
		int finish, start; // end of a render batch and start of the next one
		int first;        // rank of the first command buffer on the queue
		int passes;       // pass count at the boundary
	} gaps[MOST_BATCHES];
	int numgaps, viewsStart;
	passtime_t *passes;
	int		   numpasses, maxpasses;
	uint64_t   number; // the frame's
} frame_t;

typedef struct {
	uint32_t	   id;
	qvk_query_kind kind;
	bool		   open, done;
	uint64_t	   out[4], from;
	char		   name[32];
} entry_t;

typedef struct {
	uint32_t   entry;
	poolkind_t kind;
	int		   part; // -1: interrupted
	int		   step; // of the pass it began in; -1: outside
} open_t;

typedef struct {
	open_t open[MOST_OPEN];
	int	   numopen;
	char   labels[MOST_OPEN][48];
	int	   numlabels, numlost; // lost: deeper than the list is
	int	   pass;			   // index of the pass whose begin has its timestamp; -1: none
} stream_t;

static frame_t	  frames[VK_FRAMES];
static int		  current;
static entry_t	  entries[ENTRIES];
static uint32_t	  nextentry;
static stream_t	  streams[QVK_STREAMS] = {{.pass = -1}, {.pass = -1}, {.pass = -1}, {.pass = -1}};
static passresult_t *donepasses; // of the newest frame that is done
static uint64_t doneframe;
static int numdone, maxdone;
static uint64_t idleNs;
static double	  tick; // ns
static uint64_t	  tickmask;
static bool		  asked, precise, statistics;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Pools.

static const int numbers[P_KINDS] = {1, 1, 3};

static void Ask (void)
{
	VkQueueFamilyProperties2  families[16];
	uint32_t				  count = countof (families), k;
	VkPhysicalDeviceFeatures2 f = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
	for (k = 0; k < count; k++)
		families[k] = (VkQueueFamilyProperties2) {.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2};
	vkGetPhysicalDeviceQueueFamilyProperties2 (vk.gpu, &count, families);
	k = vk.family < count ? families[vk.family].queueFamilyProperties.timestampValidBits : 0;
	tickmask = k >= 64 ? UINT64_MAX : ((uint64_t) 1 << k) - 1;
	tick = (double) vk_limits.timestampPeriod;
	vkGetPhysicalDeviceFeatures2 (vk.gpu, &f); // (the device was asked for with both wherever there are such: vk_device.c)
	precise = f.features.occlusionQueryPrecise;
	statistics = f.features.pipelineStatisticsQuery;
	asked = true;
	if (!tickmask || !statistics)
		Con_SafePrintf ("vk: this device has no %s\n", tickmask ? "shader statistics" : "timestamps");
}

static VkQueryPool MakePool (poolkind_t kind)
{
	const VkQueryPoolCreateInfo info = {
		.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,
		.queryType = kind == P_TIME ? VK_QUERY_TYPE_TIMESTAMP : kind == P_SAMPLES ? VK_QUERY_TYPE_OCCLUSION : VK_QUERY_TYPE_PIPELINE_STATISTICS,
		.queryCount = POOL_QUERIES,
		.pipelineStatistics = kind == P_STATS ? VK_QUERY_PIPELINE_STATISTIC_VERTEX_SHADER_INVOCATIONS_BIT | VK_QUERY_PIPELINE_STATISTIC_CLIPPING_INVOCATIONS_BIT |
													VK_QUERY_PIPELINE_STATISTIC_FRAGMENT_SHADER_INVOCATIONS_BIT
											  : 0,
	};
	VkQueryPool pool = VK_NULL_HANDLE;
	vk_must (vkCreateQueryPool (vk.device, &info, NULL, &pool), "vkCreateQueryPool");
	vk_name (VK_OBJECT_TYPE_QUERY_POOL, (uint64_t) pool, kind == P_TIME ? "timestamps" : kind == P_SAMPLES ? "samples" : "shader statistics");
	vkResetQueryPool (vk.device, pool, 0, POOL_QUERIES);
	return pool;
}

static void *Grown (void *list, size_t bytes)
{
	list = realloc (list, bytes);
	if (!list)
		Sys_Error ("vk_query: out of memory");
	return list;
}

// A new query of Vulkan's in this frame; its index among the kind's parts.
static int NewPart (poolkind_t kind, uint32_t entry, bool ends)
{
	frame_t *f = &frames[current];
	pools_t *p = &f->kinds[kind];
	int		 k;
	for (k = 0; k < p->count && p->pools[k].used == POOL_QUERIES / PLACES; k++)
		;
	if (k == p->count)
	{
		p->pools = (pool_t *) Grown (p->pools, (k + 1) * sizeof (*p->pools));
		p->pools[k] = (pool_t) {.pool = MakePool (kind)};
		p->count++;
	}
	if (f->numparts[kind] == f->maxparts[kind])
	{
		f->maxparts[kind] = q_max (f->maxparts[kind] * 2, 64);
		f->parts[kind] = (part_t *) Grown (f->parts[kind], f->maxparts[kind] * sizeof (part_t));
	}
	f->parts[kind][f->numparts[kind]] = (part_t) {k, p->pools[k].used++ * PLACES, entry, ends};
	return f->numparts[kind]++;
}

static int Stamp (qvk_cmd *c, uint32_t entry, bool ends)
{
	const int	  k = NewPart (P_TIME, entry, ends);
	const part_t *p = &frames[current].parts[P_TIME][k];
	// Never ALL_COMMANDS: behind a dispatch the Quest writes that one while the work still runs.
	if (tickmask)
		vkCmdWriteTimestamp2 (c->cb, VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT, frames[current].kinds[P_TIME].pools[p->pool].pool, (uint32_t) p->place);
	return k;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Results. The frame's work is done; what isn't there now (the Quest's second place of a statistics query) never comes.

// TakeFrame is the only reader, after this frame slot's submission has finished.
// Fetch a pool on first use: a stream start without a matching pass needs no read.
static bool TakeTime (pool_t *pool, int place, uint64_t *out)
{
	if (!tickmask)
		return false;
	if (!pool->taken)
	{
		const uint32_t count = (uint32_t) pool->used * PLACES;
		const size_t   bytes = count * sizeof (*pool->times);
		if (!pool->times)
			pool->times = (timestamp_t *) Grown (NULL, POOL_QUERIES * sizeof (*pool->times));
		const VkResult r = vkGetQueryPoolResults (vk.device, pool->pool, 0, count, bytes, pool->times, sizeof (*pool->times),
												  VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WITH_AVAILABILITY_BIT);
		// VK_NOT_READY is normal for unused second places. Each availability word still counts.
		if (r < 0)
			memset (pool->times, 0, bytes);
		pool->taken = true;
	}
	if (!pool->times[place].available)
		return false;
	*out = pool->times[place].ticks; // only the first place, even in multiview
	return true;
}

static bool Take (frame_t *f, poolkind_t kind, const part_t *p, uint64_t out[3])
{
	pool_t *pool = &f->kinds[kind].pools[p->pool];
	if (kind == P_TIME)
		return TakeTime (pool, p->place, out);

	uint64_t		  got[PLACES][4] = {{0}};
	const VkDeviceSize stride = (VkDeviceSize) (numbers[kind] + 1) * sizeof (uint64_t);
	uint64_t		  flat[PLACES * 4] = {0};
	int				  k, n;
	bool			  any = false;
	const VkResult	  r = vkGetQueryPoolResults (vk.device, pool->pool, (uint32_t) p->place, PLACES, sizeof (flat), flat, stride,
												 VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WITH_AVAILABILITY_BIT);
	out[0] = out[1] = out[2] = 0;
	if (r < 0)
		return false;
	for (k = 0; k < PLACES; k++)
	{
		memcpy (got[k], flat + k * (numbers[kind] + 1), (size_t) stride);
		if (!got[k][numbers[kind]])
			continue;
		any = true;
		for (n = 0; n < numbers[kind]; n++)
			out[n] += got[k][n]; // (of a pass of two views each view's own count, or all of it in the first)
	}
	return any;
}

static uint64_t Nanoseconds (uint64_t ticks) { return (uint64_t) ((double) (ticks & tickmask) * tick); }

// Short forward intervals can straddle the counter wrap. A larger modular
// distance indicates overlapping stages (e.g. VIEWS starting before BEFORE ends).
static uint64_t ElapsedNs (uint64_t from, uint64_t to)
{
	const uint64_t delta = (to - from) & tickmask;
	return delta <= tickmask / 2 ? Nanoseconds (delta) : 0;
}

static void TakeFrame (frame_t *f)
{
	uint64_t out[3];
	int		 kind, k, n;
	for (kind = 0; kind < P_KINDS; kind++)
		for (k = 0; k < f->numparts[kind]; k++)
		{
			const part_t *p = &f->parts[kind][k];
			entry_t		 *e = &entries[p->entry % ENTRIES];
			if (!p->entry || e->id != p->entry || !Take (f, (poolkind_t) kind, p, out))
				continue;
			if (kind != P_TIME)
				for (n = 0; n < 3; n++)
					e->out[n] += out[n];
			else if (p->ends)
			{
				e->out[0] = ElapsedNs (e->from, out[0]);
				e->out[1] = Nanoseconds (e->from);
			}
			else
				e->from = out[0];
		}
	for (kind = 0; kind < P_KINDS; kind++)
		for (k = 0; k < f->numparts[kind]; k++)
		{
			entry_t *e = &entries[f->parts[kind][k].entry % ENTRIES];
			if (e->id == f->parts[kind][k].entry && e->id && !e->open)
			{
				if (e->kind == QVK_Q_ANY)
					e->out[0] = e->out[0] != 0;
				e->done = true;
			}
		}
	if (f->numpasses && tickmask)
	{
		if (f->numpasses > maxdone)
		{
			maxdone = f->maxpasses;
			donepasses = (passresult_t *) Grown (donepasses, maxdone * sizeof (*donepasses));
		}
		numdone = 0;
		doneframe = f->number;
		idleNs = 0;
		for (k = 0; k < f->numgaps; k++)
		{
			uint64_t finish[3], start[3];
			if (f->gaps[k].start < 0 || f->gaps[k].passes >= f->numpasses)
				continue;
			if (Take (f, P_TIME, &f->parts[P_TIME][f->gaps[k].finish], finish) &&
				Take (f, P_TIME, &f->parts[P_TIME][f->gaps[k].start], start))
			{
				// A later batch can start while the earlier batch is still in flight.
				idleNs += ElapsedNs (finish[0], start[0]);
			}
		}
		for (k = 0; k < f->numpasses; k++)
		{
			uint64_t from[3], to[3];
			if (!f->passes[k].ended || !Take (f, P_TIME, &f->parts[P_TIME][f->passes[k].from], from) || !Take (f, P_TIME, &f->parts[P_TIME][f->passes[k].to], to))
				continue;
			passresult_t *result = &donepasses[numdone++];
			result->pass = f->passes[k].pass;
			result->from = Nanoseconds (from[0]);
			result->to = result->from + ElapsedNs (from[0], to[0]);
		}
	}
}

// A frame opens: what the frame that had this place before measured, then its pools are empty again.
void vk_query_reset (int frame)
{
	frame_t *f = &frames[frame];
	int		 kind, k, s;
	if (!asked)
		Ask ();
	for (s = 0; s < QVK_STREAMS; s++)
	{
		stream_t *st = &streams[s];
		if (st->numopen)
			vk_error ("the query \"%s\" is still open at its frame's end: qvk_query_end is missing", entries[st->open[st->numopen - 1].entry % ENTRIES].name);
		if (st->numlabels)
			vk_error ("the label \"%s\" is still open at its frame's end: qvk_label_end is missing", st->labels[st->numlabels - 1]);
		while (st->numopen)
			entries[st->open[--st->numopen].entry % ENTRIES].open = false;
		*st = (stream_t) {.pass = -1};
	}
	current = frame;
	TakeFrame (f);
	for (kind = 0; kind < P_KINDS; kind++)
	{
		for (k = 0; k < f->kinds[kind].count; k++)
			if (f->kinds[kind].pools[k].used)
			{
				vkResetQueryPool (vk.device, f->kinds[kind].pools[k].pool, 0, (uint32_t) f->kinds[kind].pools[k].used * PLACES);
				f->kinds[kind].pools[k].used = 0;
				f->kinds[kind].pools[k].taken = false;
			}
		f->numparts[kind] = 0;
	}
	f->numgaps = 0;
	f->numpasses = 0;
	f->number = qvk_frame_number ();
}

void vk_query_close (void)
{
	int f, kind, k;
	for (f = 0; f < VK_FRAMES; f++)
	{
		free (frames[f].passes);
		for (kind = 0; kind < P_KINDS; kind++)
		{
			for (k = 0; k < frames[f].kinds[kind].count; k++)
			{
				vkDestroyQueryPool (vk.device, frames[f].kinds[kind].pools[k].pool, NULL);
				free (frames[f].kinds[kind].pools[k].times);
			}
			free (frames[f].kinds[kind].pools);
			free (frames[f].parts[kind]);
		}
	}
	free (donepasses);
	donepasses = NULL;
	maxdone = 0;
	doneframe = 0;
	memset (frames, 0, sizeof (frames));
	memset (entries, 0, sizeof (entries));
	for (k = 0; k < QVK_STREAMS; k++)
		streams[k] = (stream_t) {.pass = -1};
	current = numdone = 0;
	idleNs = 0;
	nextentry = 0;
	asked = false;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Queries.

static const poolkind_t poolof[] = {P_TIME, P_SAMPLES, P_SAMPLES, P_STATS};
static const char *const kindnames[] = {"time", "count of samples", "count of samples", "shader statistics"};

static bool Counted (const open_t *o) { return o->kind == P_SAMPLES || (o->kind == P_STATS && statistics); }

static void BeginPart (qvk_cmd *c, open_t *o)
{
	const part_t *p;
	if (!Counted (o))
		return;
	o->part = NewPart (o->kind, o->entry, false);
	p = &frames[current].parts[o->kind][o->part];
	vkCmdBeginQuery (c->cb, frames[current].kinds[o->kind].pools[p->pool].pool, (uint32_t) p->place,
					 o->kind == P_SAMPLES && precise && entries[o->entry % ENTRIES].kind == QVK_Q_SAMPLES ? VK_QUERY_CONTROL_PRECISE_BIT : 0);
}

static void EndPart (qvk_cmd *c, open_t *o)
{
	const part_t *p;
	if (!Counted (o) || o->part < 0)
		return;
	p = &frames[current].parts[o->kind][o->part];
	vkCmdEndQuery (c->cb, frames[current].kinds[o->kind].pools[p->pool].pool, (uint32_t) p->place);
	o->part = -1;
}

static int Where (const qvk_cmd *c) { return c->open ? c->step : -1; }

qvk_query qvk_query_begin (qvk_cmd *c, qvk_query_kind k, const char *name)
{
	stream_t *st;
	entry_t	 *e;
	open_t	 *o;
	int		  i;
	if (!c) // (a pass that was refused)
		return (qvk_query) {0};
	st = &streams[c->stream];
	for (i = 0; i < st->numopen; i++)
		if (k != QVK_Q_TIME && st->open[i].kind == poolof[k])
		{
			vk_error ("qvk_query_begin: \"%s\" while \"%s\", also a %s, is open: one of a kind at a time", name, entries[st->open[i].entry % ENTRIES].name, kindnames[k]);
			return (qvk_query) {0};
		}
	if (st->numopen == MOST_OPEN)
	{
		vk_error ("qvk_query_begin: \"%s\": %d are open already", name, MOST_OPEN);
		return (qvk_query) {0};
	}
	vk_stream_begin (c);
	if (!++nextentry)
		nextentry = ENTRIES;
	e = &entries[nextentry % ENTRIES];
	*e = (entry_t) {.id = nextentry, .kind = k, .open = true};
	q_strlcpy (e->name, name ? name : "?", sizeof (e->name));
	o = &st->open[st->numopen++];
	*o = (open_t) {nextentry, poolof[k], -1, Where (c)};
	if (k == QVK_Q_TIME)
		Stamp (c, nextentry, false);
	else
		BeginPart (c, o);
	return (qvk_query) {nextentry};
}

static void EndQuery (qvk_cmd *c, int at)
{
	stream_t *st = &streams[c->stream];
	open_t	  o = st->open[at];
	if (o.kind == P_TIME)
		Stamp (c, o.entry, true);
	else
		EndPart (c, &o);
	entries[o.entry % ENTRIES].open = false;
	if (o.kind == P_STATS && !statistics)
		entries[o.entry % ENTRIES].done = true; // zeros
	memmove (st->open + at, st->open + at + 1, (size_t) (st->numopen - at - 1) * sizeof (*st->open));
	st->numopen--;
}

void qvk_query_end (qvk_cmd *c, qvk_query q)
{
	stream_t *st;
	int		  i;
	if (!c || !q.id) // (its begin has said why)
		return;
	st = &streams[c->stream];
	for (i = 0; i < st->numopen && st->open[i].entry != q.id; i++)
		;
	if (i == st->numopen)
	{
		const entry_t *e = &entries[q.id % ENTRIES];
		vk_error ("qvk_query_end: \"%s\" isn't open in this stream", e->id == q.id ? e->name : "?");
		return;
	}
	if (st->open[i].step != Where (c))
		vk_error ("qvk_query_end: \"%s\" began %s and ends %s: both in one step of one pass, or both outside", entries[q.id % ENTRIES].name,
				  st->open[i].step < 0 ? "outside a pass" : "in a pass", c->open ? va ("in the pass \"%s\"", c->chain[c->step].name) : "outside");
	vk_stream_begin (c);
	EndQuery (c, i);
}

bool qvk_query_done (qvk_query q, uint64_t out[4])
{
	const entry_t *e = &entries[q.id % ENTRIES];
	if (!q.id || e->id != q.id) // none, or so old that it was forgotten: nobody shall wait for it for ever
	{
		memset (out, 0, 4 * sizeof (*out));
		return true;
	}
	if (!e->done)
		return false;
	memcpy (out, e->out, sizeof (e->out));
	return true;
}

// Counts end, and go on in the next command buffer as another part of the same query; a time runs through. inpass: a pass is
// interrupted (a qvk_read) and its render pass is about to end: only those begun in it, the others may not end there. Else the
// command buffer is about to end: all that are left.
void vk_query_break (qvk_cmd *c, bool inpass)
{
	stream_t *st = &streams[c->stream];
	int		  i;
	for (i = 0; i < st->numopen; i++)
		if (st->open[i].part >= 0 && (st->open[i].step >= 0 || !inpass))
			EndPart (c, &st->open[i]);
}

// inpass: those of the step that is open, when its render pass is there again; else those begun outside, by vk_stream_begin.
void vk_query_resume (qvk_cmd *c, bool inpass)
{
	stream_t *st = &streams[c->stream];
	int		  i;
	for (i = 0; i < st->numopen; i++)
		if (st->open[i].kind != P_TIME && st->open[i].part < 0 && (st->open[i].step >= 0) == inpass)
			BeginPart (c, &st->open[i]);
}

// A pass's step is about to end: its counts end with it. Whoever forgot one is told, unless an error jumped out of the pass.
void vk_query_leave (qvk_cmd *c, bool jumped)
{
	stream_t *st = &streams[c->stream];
	int		  i;
	for (i = st->numopen - 1; i >= 0; i--)
		if (st->open[i].step >= 0)
		{
			if (!jumped)
				vk_error ("the query \"%s\" is still open as its step ends: qvk_query_end is missing", entries[st->open[i].entry % ENTRIES].name);
			EndQuery (c, i);
		}
}

// What an error jumped out of, outside passes: for every stream, when its pass has ended.
void vk_query_abort (qvk_cmd *c)
{
	stream_t *st = &streams[c->stream];
	if (st->numopen || st->numlabels)
		vk_stream_begin (c);
	while (st->numopen)
		EndQuery (c, st->numopen - 1);
	while (st->numlabels || st->numlost)
		qvk_label_end (c);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// A pass's two timestamps: before its render pass begins and after it has ended.

static void Time (qvk_cmd *c, bool begin, const char *name)
{
	stream_t   *st = &streams[c->stream];
	frame_t	   *f = &frames[current];
	passtime_t *p;
	if (begin)
	{
		st->pass = -1;
		if (f->numpasses == f->maxpasses)
		{
			f->maxpasses = q_max (f->maxpasses * 2, 64);
			f->passes = (passtime_t *) Grown (f->passes, f->maxpasses * sizeof (*f->passes));
		}
		vk_stream_begin (c);
		p = &f->passes[f->numpasses];
		q_strlcpy (p->pass.name, name ? name : "?", sizeof (p->pass.name));
		p->pass.stream = c->stream;
		p->ended = false;
		p->from = (uint32_t) Stamp (c, 0, false);
		st->pass = f->numpasses++;
	}
	else if (st->pass >= 0)
	{
		p = &f->passes[st->pass];
		p->to = (uint32_t) Stamp (c, 0, true);
		p->ended = true;
		st->pass = -1;
	}
}

void vk_pass_time (qvk_cmd *c, bool begin)
{
	Time (c, begin, begin ? c->chain[0].name : NULL);
}

// Compute writes at the end of BEFORE become visible here to the indirect
// draws in VIEWS. Time that existing barrier separately from both consumers
// and queue idle. This operation is outside render passes on desktop only.
void vk_query_stream_end (qvk_cmd *c)
{
	if (!c->wrotestages)
		return;
	if (qvk_device ()->tiler || !tickmask)
	{
		vk_settle (c);
		return;
	}
	Time (c, true, "stream storage barrier");
	vk_settle (c);
	// A bottom-of-pipe stamp in BEFORE can retire before its writes have
	// become visible to VIEWS. Time through the start of the consuming
	// command buffer in this same submission, before any of its work.
	const int pass = streams[c->stream].pass;
	if (pass >= 0 && c->stream == QVK_BEFORE && vk_stream (QVK_VIEWS)->cb)
	{
		frame_t *f = &frames[current];
		f->passes[pass].to = (uint32_t) f->viewsStart;
		f->passes[pass].ended = true;
		streams[c->stream].pass = -1;
	}
	else
		Time (c, false, NULL);
}

// Only count the empty interval between the last stage of one submission
// and the first stage of the next. The host can record the streams out of
// order. The first buffer on the queue (uploads first) supplies the start.
void vk_query_batch_start (VkCommandBuffer cb, int rank)
{
	frame_t *f = &frames[current];
	if (rank == QVK_VIEWS + 1 && tickmask && !qvk_device ()->tiler)
		f->viewsStart = Stamp (vk_stream (QVK_VIEWS), 0, true);
	const int k = f->numgaps - 1;
	if (k < 0 || rank >= f->gaps[k].first)
		return;
	f->gaps[k].first = rank;
	const int place = NewPart (P_TIME, 0, false);
	const part_t *p = &f->parts[P_TIME][place];
	f->gaps[k].start = place;
	vkCmdWriteTimestamp2 (cb, VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT, f->kinds[P_TIME].pools[p->pool].pool, (uint32_t) p->place);
}

void vk_query_batch_end (qvk_cmd *last, bool present)
{
	frame_t *f = &frames[current];
	if (!tickmask || !f->numpasses || qvk_device ()->tiler)
		return;
	// The profiler accounts for the acquire before a present separately.
	if (f->numgaps)
	{
		f->gaps[f->numgaps-1].first = -1;
		if (present)
			f->gaps[f->numgaps-1].start = -1;
	}
	if (present || f->numgaps == MOST_BATCHES)
		return;
	const int k = f->numgaps++;
	f->gaps[k].finish = Stamp (last, 0, true);
	f->gaps[k].start = -1;
	f->gaps[k].first = QVK_STREAMS + 1;
	f->gaps[k].passes = f->numpasses;
}

uint64_t qvk_submission_idle (void) { return idleNs; }

uint64_t qvk_pass_times (void (*line) (void *ctx, const char *name, qvk_stream s, uint64_t from, uint64_t to), void *ctx)
{
	int k;
	for (k = 0; k < numdone && line; k++)
		line (ctx, donepasses[k].pass.name, donepasses[k].pass.stream, donepasses[k].from, donepasses[k].to);
	return doneframe;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Labels: names for RenderDoc and the layer.

void qvk_label_begin (qvk_cmd *c, const char *name)
{
	stream_t				  *st;
	const VkDebugUtilsLabelEXT info = {.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT, .pLabelName = name ? name : "?"};
	if (!c)
		return;
	st = &streams[c->stream];
	vk_stream_begin (c);
	if (st->numlabels == MOST_OPEN)
	{
		st->numlost++;
		return;
	}
	q_strlcpy (st->labels[st->numlabels++], info.pLabelName, sizeof (st->labels[0]));
	if (vk_named)
		vkCmdBeginDebugUtilsLabelEXT (c->cb, &info);
}

void qvk_label_end (qvk_cmd *c)
{
	stream_t *st;
	if (!c)
		return;
	st = &streams[c->stream];
	if (st->numlost)
	{
		st->numlost--;
		return;
	}
	if (!st->numlabels)
	{
		vk_error ("qvk_label_end: no label is open in this stream");
		return;
	}
	vk_stream_begin (c);
	st->numlabels--;
	if (vk_named)
		vkCmdEndDebugUtilsLabelEXT (c->cb);
}

const char *vk_label (const qvk_cmd *c)
{
	const stream_t *st = &streams[c->stream];
	return st->numlabels ? st->labels[st->numlabels - 1] : NULL;
}
