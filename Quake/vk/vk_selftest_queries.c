// Quake/vk/vk_selftest_queries.c -- `-vkselftest queries`: times that grow with the work, how late they come, counts over an interrupted
// pass, a pass's timestamps, labels, what an error leaves open, faults on purpose.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"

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

// More in one frame than one pool holds, over more frames than are in flight, labels between them.
static void Many (void)
{
	enum { COUNT = 1500 };
	static qvk_query q[COUNT];
	uint64_t		 out[4];
	int				 frame, k, missing = 0;
	for (frame = 0; frame < 8; frame++)
	{
		qvk_cmd *c = qvk_stream_cmd ((qvk_stream) (frame % QVK_STREAMS));
		qvk_label_begin (c, "many times");
		for (k = 0; k < COUNT; k++)
		{
			q[k] = qvk_query_begin (c, k % 3 ? QVK_Q_TIME : k % 2 ? QVK_Q_SAMPLES : QVK_Q_ANY, "one of many");
			qvk_query_end (c, q[k]);
		}
		qvk_label_end (c);
		if (frame < 7)
			qvk_frame_end ();
	}
	Wait (q[0], out);
	for (k = 0; k < COUNT; k++)
		missing += !qvk_query_done (q[k], out) || (k % 3 == 0 && out[0]);
	vk_check (!missing, "%d of %d queries have no result, or counted samples where nothing was drawn", missing, COUNT);
	vk_check (qvk_query_done ((qvk_query) {0}, out) && !out[0], "no query has no end");
}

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
	Con_SafePrintf ("queries: %u faults on purpose, each said in words\n", faults);
}

void vk_selftest_queries (void)
{
	faults = 0;
	work = qvk_buffer_create ("work", 2 * WORK_BYTES, NULL);
	qvk_frame_end ();
	Times ();
	Many ();
	Abort ();
	Faults ();
	qvk_buffer_destroy (&work);
	qvk_frame_end ();
	vk_trim ();
}
#endif
