// Quake/vk/vk_frame.c -- the frame: three in flight, one timeline whose value counts the submits, the four streams and the hidden
// uploads stream before them, staging memory, deferred deletion, and reading back for tests and tools.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "../vr/vr_profile.h"
#include "vk_core.h"

#define STAGING_CHUNK (8u << 20)
#define STAGING_ROUND (64u << 20)  // staged bytes after which the uploads are submitted by themselves
#define STAGING_MOST  (192u << 20) // in flight: a load waits then
#define PENDING		  UINT64_MAX   // of a value: what is recorded and not submitted

typedef struct {
	VkCommandPool	 pool;
	VkCommandBuffer *cbs;
	int				 count, used;
	uint64_t		 value; // of its last submit
} frame_t;

typedef struct {
	qvk_buffer buf;
	uint32_t   size, pos;
	uint64_t   value, frame;
} staging_t;

typedef struct {
	void (*fn) (uint64_t a, uint64_t b);
	uint64_t a, b, value;
} deferred_t;

static const char *const streamnames[QVK_STREAMS] = {"BEFORE", "VIEWS", "EYES", "WINDOW"};

static VkSemaphore timeline;
static uint64_t	   submitted, reached; // reached: the last value that was seen or waited for
static uint64_t	   framenumber = 1;
static frame_t	   frames[VK_FRAMES];
static int		   current;
static qvk_cmd	   streams[QVK_STREAMS];

static VkCommandBuffer uploads;
static uint64_t		   epoch = 1;
static bool			   roundopen, olderwaited, olderasked; // roundopen: something is in it or gathered for it

typedef struct {
	VkImage			   to;
	VkBuffer		   from;
	uint32_t		   count;
	VkBufferImageCopy2 parts[32];
} toimage_t;

typedef struct {
	VkBuffer	  to, from;
	uint32_t	  count;
	VkBufferCopy2 parts[64];
} tobuffer_t;

static toimage_t			 toimages[16];
static tobuffer_t			 tobuffers[8];
static VkImageMemoryBarrier2 moves[64];
static uint32_t				 numtoimages, numtobuffers, nummoves;

static staging_t *staging;
static int		  numstaging, stagingnow = -1;
static uint32_t	  staged; // since the last submit of uploads

static deferred_t *deferred;
static int		   numdeferred, maxdeferred;

static VkSemaphore shownwait, shownsignal; // of the next submit: the screen's image is ours, it is drawn (vk_submit_shown)

static struct {
	qvk_image images[32];
	int		  count;
	bool	  open;
} native; // qvk_native_begin's

static void Barrier (VkCommandBuffer cb, VkPipelineStageFlags2 from, VkAccessFlags2 wrote, VkPipelineStageFlags2 to, VkAccessFlags2 access)
{
	const VkMemoryBarrier2 b = {
		.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2, .srcStageMask = from, .srcAccessMask = wrote, .dstStageMask = to, .dstAccessMask = access};
	const VkDependencyInfo d = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = &b};
	vkCmdPipelineBarrier2 (cb, &d);
}

static VkCommandBuffer BeginCommands (const char *name)
{
	const VkCommandBufferBeginInfo begin = {.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
	frame_t						  *f = &frames[current];
	VkCommandBuffer				   cb;
	if (f->used == f->count)
	{
		const int					more = 8;
		vk_thread_drain (); // (it records into others of this pool)
		VkCommandBufferAllocateInfo info = {
			.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = f->pool, .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY, .commandBufferCount = more};
		f->cbs = (VkCommandBuffer *) realloc (f->cbs, (f->count + more) * sizeof (*f->cbs));
		if (!f->cbs)
			Sys_Error ("vk: out of memory");
		vk_must (vkAllocateCommandBuffers (vk.device, &info, f->cbs + f->count), "vkAllocateCommandBuffers");
		f->count += more;
	}
	cb = f->cbs[f->used++];
	vk_name (VK_OBJECT_TYPE_COMMAND_BUFFER, (uint64_t) (uintptr_t) cb, name); // (before the thread has it)
	vk_must (vkBeginCommandBuffer (cb, &begin), "vkBeginCommandBuffer");
	return cb;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The timeline.

uint64_t vk_submitted (void) { return submitted; }
VkSemaphore vk_frame_timeline (void) { return timeline; }

uint64_t vk_done (void)
{
	// The layer takes the asking for a wait, and would miss what two frames do to each other: with it on, only waits count.
	if (!vk_validating && !vk_lost && reached < submitted)
		vk_must (vkGetSemaphoreCounterValue (vk.device, timeline, &reached), "vkGetSemaphoreCounterValue");
	return reached;
}

static void RunDeferred (void)
{
	int i, kept = 0;
	for (i = 0; i < numdeferred; i++)
	{
		const deferred_t d = deferred[i];
		if (d.value <= reached)
			d.fn (d.a, d.b); // (what it defers itself goes to the list's end: this loop still gets there, and keeps it)
		else
			deferred[kept++] = d;
	}
	numdeferred = kept;
}

// Everything recorded so far is submitted: what was destroyed before goes when that is done.
static void DeferredSubmitted (void)
{
	int i;
	for (i = 0; i < numdeferred; i++)
		if (deferred[i].value == PENDING)
			deferred[i].value = submitted;
}

void vk_wait_for (uint64_t value)
{
	const VkSemaphoreWaitInfo info = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO, .semaphoreCount = 1, .pSemaphores = &timeline, .pValues = &value};
	if (value <= reached)
		return;
	if (vk_lost) // (its work counts as done: nobody waits for ever)
	{
		reached = value;
		return;
	}
	if (vk_done () >= value) // (cheaper than a wait, and the usual case)
		return;
	vk_thread_drain (); // what failed there would never be signalled
	vk_must (vk_thread_result (), "vkQueueSubmit2");
	vk_must (vkWaitSemaphores (vk.device, &info, UINT64_MAX), "vkWaitSemaphores");
	reached = value;
}

void vk_defer (void (*fn) (uint64_t a, uint64_t b), uint64_t a, uint64_t b)
{
	if (numdeferred == maxdeferred)
	{
		maxdeferred = q_max (maxdeferred * 2, 256);
		deferred = (deferred_t *) realloc (deferred, maxdeferred * sizeof (*deferred));
		if (!deferred)
			Sys_Error ("vk_defer: out of memory");
	}
	deferred[numdeferred++] = (deferred_t) {fn, a, b, PENDING};
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The uploads stream.

// What was gathered: what it waits for, then the copies. They touch each other nowhere, so their order is nobody's matter.
static void Gathered (void)
{
	const VkMemoryBarrier2 older = {.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
									.srcStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
									.dstStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT};
	const VkDependencyInfo d = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
								.memoryBarrierCount = olderasked,
								.pMemoryBarriers = &older,
								.imageMemoryBarrierCount = nummoves,
								.pImageMemoryBarriers = moves};
	uint32_t			   k;
	if (olderasked || nummoves)
		vkCmdPipelineBarrier2 (uploads, &d);
	for (k = 0; k < numtoimages; k++)
	{
		const VkCopyBufferToImageInfo2 info = {.sType = VK_STRUCTURE_TYPE_COPY_BUFFER_TO_IMAGE_INFO_2,
											   .srcBuffer = toimages[k].from,
											   .dstImage = toimages[k].to,
											   .dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
											   .regionCount = toimages[k].count,
											   .pRegions = toimages[k].parts};
		vkCmdCopyBufferToImage2 (uploads, &info);
	}
	for (k = 0; k < numtobuffers; k++)
	{
		const VkCopyBufferInfo2 info = {.sType = VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2,
										.srcBuffer = tobuffers[k].from,
										.dstBuffer = tobuffers[k].to,
										.regionCount = tobuffers[k].count,
										.pRegions = tobuffers[k].parts};
		vkCmdCopyBuffer2 (uploads, &info);
	}
	numtoimages = numtobuffers = nummoves = 0;
	olderasked = false;
}

uint64_t vk_uploads_epoch (void)
{
	if (!roundopen)
	{
		roundopen = true;
		olderwaited = false;
		epoch++;
	}
	return epoch;
}

VkCommandBuffer vk_uploads (void)
{
	vk_uploads_epoch ();
	if (!uploads)
	{
		uploads = BeginCommands ("uploads");
		vk_query_batch_start (uploads, 0);
	}
	Gathered ();
	return uploads;
}

void vk_uploads_move (const VkImageMemoryBarrier2 *b)
{
	if (nummoves == countof (moves))
		vk_uploads ();
	moves[nummoves++] = *b;
}

void vk_uploads_to_image (VkImage to, VkBuffer from, const VkBufferImageCopy2 *part)
{
	uint32_t   k = numtoimages;
	toimage_t *t;
	while (k && (toimages[k - 1].to != to || toimages[k - 1].from != from))
		k--;
	if (k ? toimages[k - 1].count == countof (toimages[0].parts) : numtoimages == countof (toimages))
	{
		vk_uploads ();
		k = 0;
	}
	if (!k)
	{
		k = ++numtoimages;
		toimages[k - 1].to = to;
		toimages[k - 1].from = from;
		toimages[k - 1].count = 0;
	}
	t = &toimages[k - 1];
	t->parts[t->count++] = *part;
}

void vk_uploads_to_buffer (VkBuffer to, VkBuffer from, const VkBufferCopy2 *part)
{
	uint32_t	k = numtobuffers;
	tobuffer_t *t;
	while (k && (tobuffers[k - 1].to != to || tobuffers[k - 1].from != from))
		k--;
	if (k ? tobuffers[k - 1].count == countof (tobuffers[0].parts) : numtobuffers == countof (tobuffers))
	{
		vk_uploads ();
		k = 0;
	}
	if (!k)
	{
		k = ++numtobuffers;
		tobuffers[k - 1].to = to;
		tobuffers[k - 1].from = from;
		tobuffers[k - 1].count = 0;
	}
	t = &tobuffers[k - 1];
	t->parts[t->count++] = *part;
}

void vk_uploads_again (void)
{
	Barrier (vk_uploads (), VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
			 VK_ACCESS_2_TRANSFER_READ_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT);
	epoch++;
}

void vk_uploads_older (void)
{
	vk_uploads_epoch ();
	olderasked |= !olderwaited; // (with what is gathered next)
	olderwaited = true;
}

static VkCommandBuffer EndUploads (void)
{
	const VkMemoryBarrier2 after = {.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
									.srcStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
									.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,
									.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
									.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT};
	VkCommandBuffer		   cb;
	if (!roundopen)
		return VK_NULL_HANDLE;
	cb = vk_uploads ();
	vk_images_settle (cb, &after);
	vk_must (vkEndCommandBuffer (cb), "vkEndCommandBuffer");
	uploads = VK_NULL_HANDLE;
	roundopen = false;
	return cb;
}

static void Submit (const VkCommandBuffer *cbs, int count, const char *what)
{
	VkCommandBufferSubmitInfo	list[QVK_STREAMS + 1];
	const VkSemaphoreSubmitInfo wait = {
		.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = shownwait, .stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT};
	const VkSemaphoreSubmitInfo signals[2] = {
		{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = timeline, .value = submitted + 1, .stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT},
		{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = shownsignal, .stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT}};
	const VkSubmitInfo2 info = {.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
								.pNext = vk_reflex_submission (),
								.waitSemaphoreInfoCount = shownwait ? 1 : 0,
								.pWaitSemaphoreInfos = &wait,
								.commandBufferInfoCount = (uint32_t) count,
								.pCommandBufferInfos = list,
								.signalSemaphoreInfoCount = shownsignal ? 2 : 1,
								.pSignalSemaphoreInfos = signals};
	int					i;
	for (i = 0; i < count; i++)
		list[i] = (VkCommandBufferSubmitInfo) {.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO, .commandBuffer = cbs[i]};
	vk_crumb (what);
	VR_ProfileBegin ("driver submit");
	vk_queue_submit (&info);
	VR_ProfileEnd ();
	shownwait = shownsignal = VK_NULL_HANDLE;
	submitted++;
	frames[current].value = submitted;
}

// The staging memory of what was submitted: free again when that is done.
static void StagingSubmitted (void)
{
	int i;
	for (i = 0; i < numstaging; i++)
		if (staging[i].value == PENDING)
			staging[i].value = submitted;
	staged = 0;
}

static void FlushUploads (void)
{
	const VkCommandBuffer cb = EndUploads ();
	int					  s;
	if (!cb)
		return;
	Submit (&cb, 1, "uploads");
	StagingSubmitted ();
	for (s = 0; s < QVK_STREAMS; s++)
		if (streams[s].cb) // it may use what was destroyed since
			return;
	// A load, with no frame ending: the old map's memory goes while the new one's textures come.
	DeferredSubmitted ();
	vk_done ();
	RunDeferred ();
}

qvk_range vk_staging (uint32_t size)
{
	const uint32_t need = (size + 255) & ~255u;
	staging_t	  *s = NULL;
	int			   i;

	if (staged && staged + need > STAGING_ROUND)
		FlushUploads ();
	if (stagingnow >= 0 && need <= staging[stagingnow].size - staging[stagingnow].pos)
		s = &staging[stagingnow];
	while (!s)
	{
		uint64_t oldest = PENDING, bytes = 0;
		uint64_t done = vk_done ();
		for (i = 0; i < numstaging && !(staging[i].value <= done && staging[i].size >= need); i++)
			if (staging[i].value != PENDING && staging[i].value > done)
			{
				bytes += staging[i].size;
				oldest = q_min (oldest, staging[i].value);
			}
		if (i == numstaging && bytes >= STAGING_MOST)
		{ // a load that is faster than the GPU
			vk_wait_for (oldest);
			RunDeferred ();
			continue;
		}
		if (i == numstaging)
		{
			staging = (staging_t *) realloc (staging, (numstaging + 1) * sizeof (*staging));
			if (!staging)
				Sys_Error ("vk_staging: out of memory");
			staging[i].size = q_max (need, STAGING_CHUNK);
			// The CPU's own cached memory: a map's textures are copied into it at 20 GB/s, into the GPU's at 8.
			staging[i].buf = vk_chunk_create ("staging", staging[i].size, VKM_READBACK);
			numstaging++;
		}
		staging[i].pos = 0;
		stagingnow = i;
		s = &staging[i];
	}
	{
		const qvk_range r = {s->buf, s->pos, size};
		s->pos += need;
		s->value = PENDING;
		s->frame = framenumber;
		staged += need;
		return r;
	}
}

static void DropStaging (uint64_t idle)
{
	int i;
	for (i = 0; i < numstaging; i++)
		if (staging[i].value <= reached && staging[i].frame + idle < framenumber)
		{
			qvk_buffer_destroy (&staging[i].buf);
			staging[i--] = staging[--numstaging];
			stagingnow = -1; // (the others moved)
		}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The streams.

void vk_stream_begin (qvk_cmd *c)
{
	if (c->cb)
		return;
	c->cb = BeginCommands (streamnames[c->stream]);
	vk_query_batch_start (c->cb, c->stream + 1);
	c->wrotestages = 0;
	c->wrote = 0;
	memset (&c->sent, 0, sizeof (c->sent));
	vk_query_resume (c, false);
	vk_states[c->stream].dispatched = false;
}

qvk_cmd *vk_stream (qvk_stream s) { return &streams[s]; }

qvk_cmd *qvk_stream_cmd (qvk_stream s)
{
	qvk_cmd *c = &streams[s];
	if (c->open)
		vk_error ("qvk_stream_cmd (%s): its pass \"%s\" is open", streamnames[s], c->chain[c->step].name);
	vk_stream_begin (c);
	return c;
}

void vk_settle (qvk_cmd *c)
{
	if (!c->wrotestages)
		return;
	Barrier (c->cb, c->wrotestages, c->wrote, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT);
	c->wrotestages = 0;
	c->wrote = 0;
}

// What the streams have recorded stays as it is, and so does what was destroyed since: they still use it.
void vk_run_now (void (*record) (VkCommandBuffer cb, void *ctx), void *ctx)
{
	const VkCommandBuffer cb = BeginCommands ("the recorder");
	record (cb, ctx);
	vk_must (vkEndCommandBuffer (cb), "vkEndCommandBuffer");
	Submit (&cb, 1, "the recorder");
	vk_wait_for (submitted);
}

static void RecordRound (void)
{
	const char *inpass = NULL;
	int			s;
	for (s = 0; s < QVK_STREAMS; s++)
		if (streams[s].open)
			inpass = streams[s].chain[streams[s].step].name;
	FlushUploads (); // (they come before everything: the file's images and buffers are as they left them)
	vk_record_round (inpass);
}

// Everything that is recorded, in the streams' order; what was destroyed so far goes when it is done.
static void SubmitAll (const char *what)
{
	VkCommandBuffer cbs[QVK_STREAMS + 1];
	int				count = 0, s;
	if (vk_recording)
		RecordRound ();
	int last = QVK_STREAMS - 1;
	while (last >= 0 && !streams[last].cb)
		--last;
	if ((cbs[count] = EndUploads ()) != VK_NULL_HANDLE)
		count++;
	for (s = 0; s < QVK_STREAMS; s++)
	{
		qvk_cmd *c = &streams[s];
		if (!c->cb)
			continue;
		vk_query_break (c, false);
		vk_query_stream_end (c);
		if (s == last)
			vk_query_batch_end (c, shownsignal != VK_NULL_HANDLE);
		vk_must (vkEndCommandBuffer (c->cb), "vkEndCommandBuffer");
		cbs[count++] = c->cb;
		c->cb = VK_NULL_HANDLE;
		memset (&c->sent, 0, sizeof (c->sent));
	}
	if (count || shownwait || shownsignal)
		Submit (cbs, count, what);
	StagingSubmitted ();
	DeferredSubmitted ();
	vk_check_round ();
}

static void ExpectClosed (const char *what)
{
	int s;
	for (s = 0; s < QVK_STREAMS; s++)
		if (streams[s].open)
			vk_error ("%s: the pass \"%s\" is open in %s", what, streams[s].chain[streams[s].step].name, streamnames[s]);
	if (native.open)
		vk_error ("%s: inside qvk_native_begin and end", what);
}

void qvk_submit (qvk_stream upto)
{
	int s;
	ExpectClosed ("qvk_submit");
	for (s = upto + 1; s < QVK_STREAMS; s++)
		if (streams[s].cb)
			vk_error ("qvk_submit (%s): something is recorded in %s, which would run before what comes next", streamnames[upto], streamnames[s]);
	SubmitAll (va ("submit %s of frame %u", streamnames[upto], (unsigned) framenumber));
}

void vk_submit_shown (VkSemaphore wait, VkSemaphore signal)
{
	ExpectClosed ("the window's present");
	shownwait = wait;
	shownsignal = signal;
	SubmitAll (va ("the window's present in frame %u", (unsigned) framenumber));
}

static void OpenFrame (void)
{
	frame_t *f = &frames[current];
	vk_wait_for (f->value);
	RunDeferred ();
	vk_must (vkResetCommandPool (vk.device, f->pool, 0), "vkResetCommandPool");
	f->used = 0;
	vk_ring_open (current);
	DropStaging (240);
	vk_images_frame ();
	vk_sets_frame (current);
	vk_query_reset (current);
	vk_copies_frame ();
}

bool qvk_frame_end (void)
{
	if (vk_lost)
		return false;
	ExpectClosed ("qvk_frame_end");
	SubmitAll (va ("end of frame %u", (unsigned) framenumber));
	vk_record_frame (false);
	vk_ring_end ();
	framenumber++;
	current = (current + 1) % VK_FRAMES;
	OpenFrame ();
	vk_record_frame (true);
	vk_validation_print ();
	return !vk_lost;
}

uint64_t qvk_frame_number (void) { return framenumber; }

// OpenFrame waits for this slot's last use and runs its deferred deletions. A runtime may
// destroy a swapchain once the image views from its last frame have been released.
uint64_t qvk_native_completed_frame (void) { return framenumber > VK_FRAMES ? framenumber - VK_FRAMES : 0; }

void qvk_wait_idle (void)
{
	vk_wait_for (submitted);
	RunDeferred ();
}

void vk_trim (void)
{
	ExpectClosed ("vk_trim");
	SubmitAll ("trim");
	qvk_wait_idle ();
	vk_ring_trim ();
	vk_copies_trim ();
	DropStaging (0);
	SubmitAll ("trim"); // (their buffers are deferred like any)
	RunDeferred ();
	vk_memory_trim ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Reading: tests and tools. Submits what is recorded, waits for it, copies, waits again.

static bool ReadBack (void (*copy) (VkCommandBuffer cb, VkBuffer to, void *ctx), void *ctx, uint32_t size, void (*take) (const void *rows, void *ctx))
{
	qvk_buffer		 to;
	qvk_range		 r;
	VkDeviceSize	 ofs;
	VkBuffer		 buffer;
	VkCommandBuffer	 cb;
	vk_buffer_slot	*slot;

	to = vk_chunk_create ("read back", size, VKM_READBACK);
	r = qvk_all (to);
	buffer = vk_buffer (r, &ofs);
	cb = BeginCommands ("read back");
	copy (cb, buffer, ctx);
	Barrier (cb, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_HOST_BIT, VK_ACCESS_2_HOST_READ_BIT);
	vk_must (vkEndCommandBuffer (cb), "vkEndCommandBuffer");
	Submit (&cb, 1, "read back");
	vk_wait_for (submitted);
	slot = vk_buffer_slot_of (to, "read back");
	take (slot->mem.mapped, ctx);
	qvk_buffer_destroy (&to);
	DeferredSubmitted (); // nothing is recorded and the GPU is idle: at once, or a dump of all textures holds a copy of each till the frame's end
	RunDeferred ();
	return true;
}

typedef struct {
	qvk_image			  image;
	const qvk_image_desc *d;
	const vk_image_slot	 *slot;
	int					  level, layer, height;
	qvk_rect			  r;
	bool				  stencil, top; // top: the image's first row is the picture's top
	qvk_format			  raw, as;		// what the buffer gets; what the caller wants
	byte				 *out;
} readimage_t;

static void CopyImage (VkCommandBuffer cb, VkBuffer to, void *ctx)
{
	const readimage_t *q = (const readimage_t *) ctx;
	const bool		   depth = q->d->format >= QVK_D16, is3d = q->d->kind == QVK_3D;
	qvk_cmd			   c = {.cb = cb};
	const int		   y = q->top ? q->height - q->r.y - q->r.h : q->r.y;
	const VkBufferImageCopy2 part = {
		.sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2,
		.imageSubresource = {q->stencil ? VK_IMAGE_ASPECT_STENCIL_BIT : depth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT, (uint32_t) q->level,
							 is3d ? 0 : (uint32_t) q->layer, 1},
		.imageOffset = {q->r.x, y, is3d ? q->layer : 0},
		.imageExtent = {(uint32_t) q->r.w, (uint32_t) q->r.h, 1},
	};
	const VkCopyImageToBufferInfo2 info = {.sType = VK_STRUCTURE_TYPE_COPY_IMAGE_TO_BUFFER_INFO_2,
										   .srcImage = q->slot->image,
										   .srcImageLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
										   .dstBuffer = to,
										   .regionCount = 1,
										   .pRegions = &part};
	vk_image_to (&c, q->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_READ_BIT);
	vkCmdCopyImageToBuffer2 (cb, &info);
	vk_image_home (&c, q->image, VK_PIPELINE_STAGE_2_COPY_BIT, 0);
}

static void TakeImage (const void *rows, void *ctx)
{
	const readimage_t *q = (const readimage_t *) ctx;
	const uint32_t	   from = vk_texel_bytes (q->raw) * q->r.w, to = vk_texel_bytes (q->as) * q->r.w;
	int				   y;
	for (y = 0; y < q->r.h; y++)
		vk_convert (q->raw, (const byte *) rows + (size_t) from * (q->top ? q->r.h - 1 - y : y), q->as, q->out + (size_t) to * y, q->r.w);
}

bool qvk_read (qvk_image i, int level, int layer, qvk_rect r, qvk_format as, void *out)
{
	readimage_t			 q = {.image = i, .level = level, .layer = layer, .r = r, .out = (byte *) out};
	const vk_image_slot *slot = vk_image (i);
	int					 w, h, depth, layers;
	bool				 is_depth;
	if (!slot)
		return false;
	q.slot = slot;
	q.d = &slot->desc;
	vk_image_level_size (q.d, level, &w, &h, &depth);
	layers = q.d->kind == QVK_3D ? depth : vk_image_layers (q.d);
	if (level < 0 || level >= q.d->levels || layer < 0 || layer >= layers || r.x < 0 || r.y < 0 || r.w < 1 || r.h < 1 || r.x + r.w > w || r.y + r.h > h)
	{
		vk_error ("qvk_read: \"%s\" has no part %d %d %dx%d at level %d, layer %d", slot->name, r.x, r.y, r.w, r.h, level, layer);
		return false;
	}
	if (q.d->samples > 1 || (q.d->use & QVK_TILE) || (!slot->ours && !(q.d->use & QVK_COPIED)))
	{
		vk_error ("qvk_read: \"%s\" can't be read: %s", slot->name,
				  q.d->samples > 1 ? "it has several samples, resolve it first" : slot->ours ? "it lives in the tile" : "the runtime didn't make it for copies");
		return false;
	}
	is_depth = q.d->format >= QVK_D16;
	q.stencil = is_depth && as == QVK_R8UI && vk_has_stencil (q.d->format);
	q.height = h;
	q.top = !slot->ours;
	// Depth without its stencil: D24 comes as 32 bits with 8 unused ones, which is what vk_convert takes for QVK_D24_S8.
	q.raw = q.stencil ? QVK_R8UI : q.d->format == QVK_D32F_S8 || (q.d->format == QVK_D24_S8 && slot->format != VK_FORMAT_D24_UNORM_S8_UINT) ? QVK_D32F : q.d->format;
	q.as = as ? as : is_depth ? QVK_R32F : q.d->format;
	vk_passes_break ();
	SubmitAll ("before a read");
	ReadBack (CopyImage, &q, (uint32_t) (vk_texel_bytes (q.raw) * (size_t) r.w * r.h), TakeImage);
	vk_passes_resume ();
	return true;
}

typedef struct {
	qvk_range r;
	void	 *out;
} readbuffer_t;

static void CopyBuffer (VkCommandBuffer cb, VkBuffer to, void *ctx)
{
	const readbuffer_t *q = (const readbuffer_t *) ctx;
	VkBufferCopy2		part = {.sType = VK_STRUCTURE_TYPE_BUFFER_COPY_2, .size = q->r.size};
	VkCopyBufferInfo2	info = {.sType = VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2, .dstBuffer = to, .regionCount = 1, .pRegions = &part};
	info.srcBuffer = vk_buffer (q->r, &part.srcOffset);
	vkCmdCopyBuffer2 (cb, &info);
}

static void TakeBuffer (const void *rows, void *ctx)
{
	const readbuffer_t *q = (const readbuffer_t *) ctx;
	memcpy (q->out, rows, q->r.size);
}

bool qvk_read_buffer (qvk_range r, void *out)
{
	readbuffer_t		  q = {r, out};
	const vk_buffer_slot *slot = vk_buffer_slot_of (r.buf, "qvk_read_buffer");
	if (!slot)
		return false;
	if (r.ofs > slot->size || r.size > slot->size - r.ofs)
	{
		vk_error ("qvk_read_buffer: \"%s\" has %u bytes, not %u at %u", slot->name, slot->size, r.size, r.ofs);
		return false;
	}
	if (!r.size)
		return true;
	vk_passes_break ();
	SubmitAll ("before a read");
	ReadBack (CopyBuffer, &q, r.size, TakeBuffer);
	vk_passes_resume ();
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// A vendor's own commands (NGX) in one of our streams.

VkCommandBuffer qvk_native_begin (qvk_cmd *c, const qvk_image *reads, int numreads, const qvk_image *writes, int numwrites)
{
	int i;
	if (c->open || native.open || numreads + numwrites > (int) countof (native.images))
	{
		vk_error ("qvk_native_begin: %s", c->open ? "a pass is open" : native.open ? "twice" : "too many images");
		return VK_NULL_HANDLE;
	}
	vk_stream_begin (c);
	vk_settle (c);
	if (vk_recording)
		vk_record_left_out ("a vendor's commands (qvk_native_begin)");
	native.open = true;
	native.count = 0;
	for (i = 0; i < numreads + numwrites; i++)
	{
		const bool		wrote = i >= numreads;
		const qvk_image image = wrote ? writes[i - numreads] : reads[i];
		if (!vk_image (image))
			continue;
		vk_check_image (c, image, wrote ? 0 : -1, -1, NULL, wrote ? VK_WRITES : VK_READS, "qvk_native_begin");
		vk_image_to (c, image, wrote ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
					 wrote ? VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT : VK_ACCESS_2_SHADER_SAMPLED_READ_BIT);
		native.images[native.count++] = image;
	}
	vk_thread_drain (); // the vendor records into it here and now
	return c->cb;
}

void qvk_native_end (qvk_cmd *c)
{
	int i;
	if (!native.open)
	{
		vk_error ("qvk_native_end without its begin");
		return;
	}
	native.open = false;
	for (i = 0; i < native.count; i++)
		vk_image_home (c, native.images[i], VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_WRITE_BIT);
	c->wrotestages |= VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT; // (whatever buffers it has of its own)
	c->wrote |= VK_ACCESS_2_MEMORY_WRITE_BIT;
	memset (&c->sent, 0, sizeof (c->sent));
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void vk_frame_open (void)
{
	const VkSemaphoreTypeCreateInfo type = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO, .semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE};
	const VkSemaphoreCreateInfo		info = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO, .pNext = &type};
	const VkCommandPoolCreateInfo	pool = {
		  .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, .flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT, .queueFamilyIndex = vk.family};
	int								i;
	vk_must (vkCreateSemaphore (vk.device, &info, NULL, &timeline), "vkCreateSemaphore");
	vk_name (VK_OBJECT_TYPE_SEMAPHORE, (uint64_t) timeline, "the frames' timeline");
	memset (frames, 0, sizeof (frames));
	memset (streams, 0, sizeof (streams));
	for (i = 0; i < VK_FRAMES; i++)
		vk_must (vkCreateCommandPool (vk.device, &pool, NULL, &frames[i].pool), "vkCreateCommandPool");
	for (i = 0; i < QVK_STREAMS; i++)
		streams[i].stream = (qvk_stream) i;
	submitted = reached = 0;
	framenumber = 1;
	current = 0;
	vk_buffers_clean ();
}

void vk_frame_close (void) // the device is idle, images and buffers are gone
{
	int i;
	for (i = 0; i < numdeferred; i++) // what was destroyed in the frame that never ended
		deferred[i].fn (deferred[i].a, deferred[i].b);
	for (i = 0; i < VK_FRAMES; i++)
	{
		vkDestroyCommandPool (vk.device, frames[i].pool, NULL);
		free (frames[i].cbs);
	}
	vkDestroySemaphore (vk.device, timeline, NULL);
	free (deferred);
	free (staging);
	deferred = NULL;
	staging = NULL;
	numdeferred = maxdeferred = numstaging = 0;
	stagingnow = -1;
	staged = 0;
	uploads = VK_NULL_HANDLE;
	roundopen = olderasked = false;
	numtoimages = numtobuffers = nummoves = 0;
	memset (frames, 0, sizeof (frames));
	memset (streams, 0, sizeof (streams));
	memset (&native, 0, sizeof (native));
}
