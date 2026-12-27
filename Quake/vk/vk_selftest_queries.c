// Quake/vk/vk_selftest_queries.c -- `-vkselftest queries`: times that grow with the work, how late they come, counts of real draws,
// over an interrupted pass too, a pass's timestamps, labels, what an error leaves open, faults on purpose.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#ifdef QVK_HAVE_VK_DRAW
#include "qvk_programs.h"
#endif

#if VK_DEVELOPER
#define WORK_BYTES (32u << 20)

static qvk_buffer work;
static uint32_t	  before, faults;

static void Copies (qvk_cmd *c, int count) // work that takes time
{
	VkBufferCopy2	  part = {.sType = VK_STRUCTURE_TYPE_BUFFER_COPY_2, .size = WORK_BYTES};
	VkCopyBufferInfo2 info = {.sType = VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2, .regionCount = 1, .pRegions = &part};
	info.srcBuffer = vk_buffer ((qvk_range) {work, 0, WORK_BYTES}, &part.srcOffset);
	info.dstBuffer = vk_buffer ((qvk_range) {work, WORK_BYTES, WORK_BYTES}, &part.dstOffset);
	while (count--)
	{
		vkCmdCopyBuffer2 (c->cb, &info);
		c->wrotestages |= VK_PIPELINE_STAGE_2_COPY_BIT;
		c->wrote |= VK_ACCESS_2_TRANSFER_WRITE_BIT;
		vk_settle (c);
	}
}

static int Wait (qvk_query q, uint64_t out[4])
{
	int frames;
	for (frames = 0; !qvk_query_done (q, out) && frames < 10; frames++)
		qvk_frame_end ();
	return frames;
}

typedef struct {
	const char *name;
	uint64_t	ns;
	int			count;
} sought_t;

static void Seek (void *ctx, const char *name, qvk_stream s, uint64_t from, uint64_t to)
{
	sought_t *w = (sought_t *) ctx;
	(void) s;
	if (strcmp (name, w->name))
		return;
	w->count++;
	w->ns += to - from;
}

static void Times (void)
{
	uint64_t  few[4], many[4], whole[4], late[4];
	qvk_cmd	 *c = qvk_stream_cmd (QVK_VIEWS);
	qvk_query a, b, all, across;
	double	  start = Sys_DoubleTime (), wall;
	uint32_t  word;
	int		  frames, k;
	uint64_t  number;
	sought_t  first = {"a made-up pass"}, second = {"another"};

	all = qvk_query_begin (c, QVK_Q_TIME, "all of it");
	a = qvk_query_begin (c, QVK_Q_TIME, "few copies");
	Copies (c, 2);
	qvk_query_end (c, a);
	b = qvk_query_begin (c, QVK_Q_TIME, "many copies");
	Copies (c, 40);
	qvk_query_end (c, b);
	qvk_query_end (c, all);
	vk_check (!qvk_query_done (a, few), "a time was there before its frame's submit");
	frames = Wait (a, few);
	wall = (Sys_DoubleTime () - start) * 1e9;
	vk_check (frames <= VK_FRAMES, "a time came after %d frames", frames);
	vk_check (qvk_query_done (b, many) && qvk_query_done (all, whole), "three times of a frame didn't come together");
	Con_SafePrintf ("queries: 64 MB copied in %.3f ms, 1280 MB in %.3f ms, both in %.3f ms; there after %d frames\n", few[0] * 1e-6, many[0] * 1e-6, whole[0] * 1e-6, frames);
	vk_check (few[0] > 0 && many[0] > few[0] * 3, "times don't grow with the work: %u and %u us", (unsigned) (few[0] / 1000), (unsigned) (many[0] / 1000));
	vk_check (whole[0] >= many[0] && (double) whole[0] < wall * 1.05, "a time around the others is %u us, by the clock on the wall at most %u", (unsigned) (whole[0] / 1000),
			  (unsigned) (wall / 1000));

	// A time that runs over a qvk_read, which submits in its middle.
	across = qvk_query_begin (c, QVK_Q_TIME, "over a read");
	Copies (c, 10);
	vk_check (qvk_read_buffer ((qvk_range) {work, 0, 4}, &word), "a read");
	c = qvk_stream_cmd (QVK_VIEWS);
	Copies (c, 10);
	qvk_query_end (c, across);
	Wait (across, late);
	vk_check (late[0] > few[0], "a time over a read: %u us", (unsigned) (late[0] / 1000));

	// A pass's own.
	c = qvk_stream_cmd (QVK_EYES);
	c->chain[0].name = "a made-up pass";
	vk_pass_time (c, true);
	Copies (c, 10);
	vk_pass_time (c, false);
	c->chain[0].name = "another";
	vk_pass_time (c, true);
	vk_pass_time (c, false);
	number = qvk_frame_number ();
	for (k = 0; k < VK_FRAMES; k++)
		qvk_frame_end ();
	vk_check (qvk_pass_times (Seek, &first) == number, "the passes' times are of another frame");
	qvk_pass_times (Seek, &second);
	vk_check (first.count == 1 && second.count == 1 && first.ns > second.ns * 2 && first.ns > few[0], "a pass's times: %d of %u us, %d of %u us", first.count,
			  (unsigned) (first.ns / 1000), second.count, (unsigned) (second.ns / 1000));
}

// Several seats can record more than 256 passes. Cross two timestamp pool boundaries.
static void ManyPasses (void)
{
	enum { COUNT = 513 };
	sought_t find = {"repeated pass"}, tail = {"final pass"};
	qvk_cmd *c = qvk_stream_cmd (QVK_EYES);
	const uint64_t number = qvk_frame_number ();
	int k;
	for (k = 0; k < COUNT; k++)
	{
		c->chain[0].name = k == COUNT - 1 ? tail.name : find.name;
		vk_pass_time (c, true);
		vk_pass_time (c, false);
	}
	for (k = 0; k < VK_FRAMES; k++)
		qvk_frame_end ();
	vk_check (qvk_pass_times (Seek, &find) == number, "many passes reported for the wrong frame");
	qvk_pass_times (Seek, &tail);
	vk_check (find.count == COUNT - 1 && tail.count == 1, "read %d of %d pass times, last pass seen %d times", find.count + tail.count, COUNT, tail.count);
}

// More in one frame than one pool holds, over more frames than are in flight, labels between them.
static void Many (void)
{
	enum { COUNT = 1500 };
	static qvk_query q[COUNT];
	qvk_query		 span = {0};
	sought_t		 tail = {"last pool"};
	uint64_t		 out[4];
	int				 frame, k, missing = 0;
	for (frame = 0; frame < 8; frame++)
	{
		qvk_cmd *c = qvk_stream_cmd ((qvk_stream) (frame % QVK_STREAMS));
		// In the reused slot, time from the first pool through a pass in the last one.
		if (frame == 7)
			span = qvk_query_begin (c, QVK_Q_TIME, "across pools");
		qvk_label_begin (c, "many times");
		for (k = 0; k < COUNT; k++)
		{
			q[k] = qvk_query_begin (c, k % 3 ? QVK_Q_TIME : k % 2 ? QVK_Q_SAMPLES : QVK_Q_ANY, "one of many");
			qvk_query_end (c, q[k]);
		}
		qvk_label_end (c);
		if (frame < 7)
			qvk_frame_end ();
		else
		{
			c->chain[0].name = tail.name;
			vk_pass_time (c, true);
			Copies (c, 2);
			vk_pass_time (c, false);
			qvk_query_end (c, span);
			vk_check (!qvk_query_done (span, out), "a reused timestamp pool gave a time before submit");
		}
	}
	Wait (q[0], out);
	qvk_pass_times (Seek, &tail);
	vk_check (tail.count == 1 && tail.ns && qvk_query_done (span, out) && out[0] >= tail.ns, "a time across pools failed to include the last pass");
	for (k = 0; k < COUNT; k++)
		missing += !qvk_query_done (q[k], out) || (k % 3 == 0 && out[0]);
	vk_check (!missing, "%d of %d queries have no result, or counted samples where nothing was drawn", missing, COUNT);
	vk_check (qvk_query_done ((qvk_query) {0}, out) && !out[0], "no query has no end");
}

#ifdef QVK_HAVE_VK_DRAW
static void Triangle (qvk_cmd *c, qvk_rect r) // over the whole picture, cut to r
{
	const qvk_state			  s = {.program = QVK_FORMS_BIG, .cull = QVK_CULL_NONE};
	const qvk_block_forms_big b = {.Source_ = qvk_black (QVK_2D)};
	const qvk_draw_desc		  d = {.state = &s, .block = &b, .blocksize = sizeof (b), .count = 3, .scissor = r};
	qvk_draw (c, &d);
}

// Triangles whose pixels are known, some reads between them that interrupt their pass. around: the query runs around the pass.
static void Count (qvk_query_kind kind, int views, int reads, bool around)
{
	enum { W = 24, H = 16 };
	static const qvk_view view;
	const qvk_image_desc  d = {.name = "counted", .format = QVK_RGBA8, .kind = views > 1 ? QVK_2D_ARRAY : QVK_2D, .width = W, .height = H, .layers = views, .use = QVK_DRAWN};
	const qvk_rect		  all = {0, 0, W, H}, some = {2, 4, 6, 8}, beyond = {W + 4, 0, 4, 4};
	const int			  draws = 1 + q_max (reads, 1);
	const uint64_t		  pixels = (uint64_t) views * (W * H + (draws - 1) * 6 * 8);
	qvk_image			  i = qvk_image_create (&d);
	const qvk_pass		  p = {.name = "counted", .color = {{.image = i, .load = QVK_CLEAR}}, .views = (uint8_t) views};
	qvk_cmd				 *c = qvk_stream_cmd (QVK_EYES);
	qvk_query			  q = {0}, none = {0};
	uint64_t			  out[4], nothing[4] = {0};
	uint32_t			  word;
	int					  k;
	char				  text[64];
	q_snprintf (text, sizeof (text), "kind %d, %d views, %d reads%s", kind, views, reads, around ? ", around the pass" : "");
	if (around)
		q = qvk_query_begin (c, kind, "around a pass");
	c = qvk_pass_begin (QVK_EYES, &p, 1);
	qvk_set_view (c, &view);
	if (!around)
	{
		Triangle (c, all); // (before it and after it: not counted)
		q = qvk_query_begin (c, kind, "in a pass");
	}
	Triangle (c, all);
	for (k = 1; k < draws; k++)
	{
		if (reads)
			vk_check (qvk_read_buffer ((qvk_range) {work, 0, 4}, &word), "a read in the middle of a pass");
		Triangle (c, some);
	}
	if (!around)
	{
		qvk_query_end (c, q);
		Triangle (c, all);
		none = qvk_query_begin (c, kind, "nothing to see");
		Triangle (c, beyond);
		qvk_query_end (c, none);
	}
	qvk_pass_end (c);
	if (around)
		qvk_query_end (c, q);
	Wait (q, out);
	vk_check (qvk_query_done (none, nothing), "the second count of a frame didn't come with the first");
	if (kind == QVK_Q_ANY)
		vk_check (out[0] == 1 && !nothing[0], "%s: %u, and %u where nothing is", text, (unsigned) out[0], (unsigned) nothing[0]);
	else if (kind == QVK_Q_SAMPLES)
		vk_check (out[0] == pixels && !nothing[0], "%s: %u samples, not %u; %u where nothing is", text, (unsigned) out[0], (unsigned) pixels, (unsigned) nothing[0]);
	else
	{
		// A device may shade a view's vertices for both at once, and may count what helps at a triangle's edge.
		vk_check (out[0] >= (uint64_t) draws * 3 && out[0] <= (uint64_t) (draws * 3 * views), "%s: %u vertices of %d triangles", text, (unsigned) out[0], draws);
		vk_check (out[1] >= (uint64_t) draws && out[1] <= (uint64_t) (draws * views), "%s: %u primitives of %d", text, (unsigned) out[1], draws);
		vk_check (out[2] >= pixels && out[2] <= pixels + pixels / 8, "%s: %u fragments of %u pixels", text, (unsigned) out[2], (unsigned) pixels);
		vk_check (!nothing[2], "%s: %u fragments where nothing is", text, (unsigned) nothing[2]);
	}
	qvk_image_destroy (&i);
}

static void Counts (void)
{
	VkPhysicalDeviceFeatures2 f = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
	const uint32_t			  errors = vk_errors;
	int						  kind, views, reads, cases = 0;
	vkGetPhysicalDeviceFeatures2 (vk.gpu, &f);
	vk_pipelines_patient (true);
	for (kind = QVK_Q_ANY; kind <= QVK_Q_STATS; kind++)
	{
		if ((kind == QVK_Q_STATS && !f.features.pipelineStatisticsQuery) || (kind == QVK_Q_SAMPLES && !f.features.occlusionQueryPrecise))
			continue;
		for (reads = 0; reads < 3; reads++, cases++)
		{
			for (views = 1; views <= 2; views++)
				Count ((qvk_query_kind) kind, views, reads, false);
			Count ((qvk_query_kind) kind, 1, reads, true);
		}
	}
	vk_check (vk_errors == errors, "an error while counting: %s", vk_errortext);
	Con_SafePrintf ("queries: pixels, vertices and fragments of real draws counted, %d cases, each in one view, in two and around its pass\n", cases);
}
#endif

static void Abort (void)
{
	qvk_cmd		  *c = qvk_stream_cmd (QVK_VIEWS);
	const uint32_t errors = vk_errors;
	uint64_t	   out[4];
	const qvk_query a = qvk_query_begin (c, QVK_Q_TIME, "left open"), b = qvk_query_begin (c, QVK_Q_SAMPLES, "left open too");
	qvk_label_begin (c, "outer");
	qvk_label_begin (c, "inner");
	vk_check (vk_label (c) && !strcmp (vk_label (c), "inner"), "the innermost label");
	vk_query_abort (c);
	vk_check (!vk_label (c), "a label is open after an abort");
	Wait (b, out);
	vk_check (qvk_query_done (a, out) && qvk_query_done (b, out) && vk_errors == errors, "queries that an error left open");
}

static void Fault (const char *want, const char *want2)
{
	if (!want)
	{
		before = vk_errors;
		vk_errors_expected = true;
		return;
	}
	vk_check (vk_errors == before + 1 && strstr (vk_errortext, want) && strstr (vk_errortext, want2), "a fault (%s) said %u times: %s", want, vk_errors - before, vk_errortext);
	vk_errors = before;
	vk_errors_expected = false;
	faults++;
}

#define FAULT(call, want, want2) (Fault (NULL, NULL), (void) (call), Fault (want, want2))

static void Faults (void)
{
	qvk_cmd		   *c = qvk_stream_cmd (QVK_VIEWS);
	const qvk_query a = qvk_query_begin (c, QVK_Q_SAMPLES, "pixels of the sun");
	qvk_query		b;
	FAULT (qvk_query_begin (c, QVK_Q_ANY, "pixels of the moon"), "pixels of the moon", "pixels of the sun");
	FAULT (qvk_query_end (qvk_stream_cmd (QVK_EYES), a), "pixels of the sun", "isn't open in this stream");
	qvk_query_end (c, a);
	FAULT (qvk_query_end (c, a), "pixels of the sun", "isn't open");
	FAULT (qvk_label_end (c), "qvk_label_end", "no label");
	b = qvk_query_begin (c, QVK_Q_TIME, "for ever");
	FAULT (qvk_frame_end (), "for ever", "qvk_query_end is missing");
	(void) b;
	c = qvk_stream_cmd (QVK_VIEWS);
	qvk_label_begin (c, "a group");
	FAULT (qvk_frame_end (), "a group", "qvk_label_end is missing");
	// A pass that was refused: what is asked of it does nothing.
	before = vk_errors;
	qvk_label_begin (NULL, "nowhere");
	b = qvk_query_begin (NULL, QVK_Q_SAMPLES, "nowhere");
	qvk_query_end (NULL, b);
	qvk_label_end (NULL);
	vk_check (!b.id && vk_errors == before, "queries and labels of no pass: %s", vk_errortext);
	Con_SafePrintf ("queries: %u faults on purpose, each said in words\n", faults);
}

void vk_selftest_queries (void)
{
	faults = 0;
	work = qvk_buffer_create ("work", 2 * WORK_BYTES, NULL);
	qvk_frame_end ();
	Times ();
	ManyPasses ();
	Many ();
#ifdef QVK_HAVE_VK_DRAW
	Counts ();
#endif
	Abort ();
	Faults ();
	qvk_buffer_destroy (&work);
	qvk_frame_end ();
	vk_trim ();
}
#endif
