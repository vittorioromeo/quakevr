// One worker for generated frames or the headset mirror. One job at most. Before the next acquire or
// swapchain change, finish the previous job. A busy mirror can skip a frame without delaying the headset.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "vk_core.h"
#include "vk_pacer.h"
#include "../vr/vr_api_runtime.h"
#include "vk_reflex.h"
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#else
#include "SDL.h"
#endif
#include <math.h>

int VR_HiResSleepUntil (double endtime, double *now); // vr_sleep.cpp

typedef struct {
	double time, gap, squares, toReal, toGen, calls;
	unsigned gaps, real, gen, intoReal, intoGen;
	bool lastReal;
} pace_stats;
static struct {
	SDL_Thread *thread;
	SDL_mutex *lock;
	SDL_cond *condition;
	bool stop, pending, ready, collect;
	vk_present_job job;
	VkResult result;
	uint32_t shown;
	pace_stats stats;
	qvk_pair_samples *samples;
	double held;
	double lastReal;
	vk_pace_history history;
} pacer;

// Published by vk_pace_finish on the render thread, independent of benchmark resets.
static unsigned generatedShown;
unsigned vk_pace_generated (void) { return generatedShown; }

static void PresentMarker (VkSwapchainKHR chain, uint64_t frame, VkLatencyMarkerNV marker)
{
	const VkSetLatencyMarkerInfoNV info = {.sType = VK_STRUCTURE_TYPE_SET_LATENCY_MARKER_INFO_NV, .presentID = frame, .marker = marker};
	vkSetLatencyMarkerNV (vk.device, chain, &info);
}

// Reflex waits before reading the next input. Keep all presents for that swapchain, including generated
// images, on the render queue to avoid a cross-queue wait. A headset mirror can run independently.
VkQueue vk_present_queue (bool latency)
{
	return latency || !vk.queue2 ? vk.queue : vk.queue2;
}

static VkResult Present (VkSwapchainKHR chain, const vk_present_image *item, uint64_t frame)
{
	const VkPresentIdKHR id = {.sType = VK_STRUCTURE_TYPE_PRESENT_ID_KHR, .swapchainCount = 1, .pPresentIds = &item->serial};
	const VkPresentInfoKHR info = {.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR, .pNext = item->serial ? &id : NULL,
		.waitSemaphoreCount = 1, .pWaitSemaphores = &item->done, .swapchainCount = 1, .pSwapchains = &chain, .pImageIndices = &item->index};
	VkResult result;
	if (frame)
		PresentMarker (chain, frame, VK_LATENCY_MARKER_PRESENT_START_NV);
	result = vkQueuePresentKHR (vk_present_queue (item->serial != 0), &info);
	if (frame)
		PresentMarker (chain, frame, VK_LATENCY_MARKER_PRESENT_END_NV);
	return result;
}

VkResult vk_present_one (VkSwapchainKHR chain, const vk_present_image *item, uint64_t frame)
{
	qvk_queue_lock ();
	// A failed submit never signals the image semaphore. This also covers a worker creation failure.
	const VkResult submitted = vk_thread_on () ? vk_thread_result () : VK_SUCCESS;
	const VkResult result = submitted < 0 ? submitted : Present (chain, item, frame);
	qvk_queue_unlock ();
	return result;
}

static void Sample (double when, double ended, bool real)
{
	pace_stats *s = &pacer.stats;
	qvk_pair_samples *samples = pacer.samples;
	if (s->time)
	{
		const double gap = (when - s->time) * 1000.0;
		if (samples && samples->gapCount < samples->gapCapacity)
			samples->gaps[samples->gapCount++] = (float) gap;
		s->gap += gap;
		s->squares += gap * gap;
		s->gaps++;
		if (real && !s->lastReal)
		{
			s->toReal += gap;
			s->intoReal++;
		}
		if (!real && s->lastReal)
		{
			s->toGen += gap;
			s->intoGen++;
		}
	}
	s->lastReal = real;
	s->time = when;
	s->calls += (ended - when) * 1000.0;
	if (real)
	{
		if (samples && pacer.job.frame && pacer.job.start > 0. && samples->latencyCount < samples->latencyCapacity)
			samples->latencies[samples->latencyCount++] = (float) ((ended - pacer.job.start) * 1000.);
		pacer.lastReal = when;
		s->real++;
	}
	else
		s->gen++;
}

// Pace from the arrival of the first image on the GPU. Submission intervals also contain
// the main thread's wait for the preceding pair, feeding a long or short delay into the next one.
double vk_pace_spacing (vk_pace_history *h, double ready, double lastReal, unsigned count)
{
	const double dt = ready - h->ready;
	if (h->ready > 0. && dt > 0. && dt < 0.1)
	{
		h->samples[h->next] = dt;
		h->next = (h->next + 1) % countof (h->samples);
		if (h->used < countof (h->samples))
			++h->used;
	}
	else
		h->used = h->next = 0;
	h->ready = ready;

	// Average the middle three of the last five intervals. A stall and the catch-up
	// frame right after it should affect neither the cadence nor the response to a rate change.
	double sum = 0., lo = 1., hi = 0.;
	for (unsigned n = 0; n < h->used; ++n)
	{
		sum += h->samples[n];
		lo = q_min (lo, h->samples[n]);
		hi = q_max (hi, h->samples[n]);
	}
	const double period = h->used > 2 ? (sum - lo - hi) / (h->used - 2) : h->used ? sum / h->used : 1. / 60.;
	// After sustained slow frames the next pair can already be waiting. Bound the delay
	// by how quickly that pair arrived, leaving ordinary variations in the gap alone.
	const double gap = ready - lastReal;
	if (lastReal > 0. && gap > 0. && period / count > 2. * gap)
	{
		// The last real image held up an already available batch. Start measuring
		// afresh here or the old samples delay every other batch during recovery.
		h->used = h->next = 0;
		return 2. * gap;
	}
	return period / count;
}

static void RunJob (void)
{
	const vk_present_job *j = &pacer.job;
	if (j->count == 1)
	{
		// Only the mirror uses this path. Queue 2 is exclusively ours until the window collects this job.
		// Taking the render queue's lock here would stall both the recorder and the XR runtime.
		if (pacer.result >= 0)
			pacer.result = Present (j->chain, j->images, 0);
		pacer.shown = pacer.result >= 0;
		return;
	}
	const VkSemaphoreWaitInfo wait = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO, .semaphoreCount = 1, .pSemaphores = &j->ready, .pValues = &j->value};
	// Do not call vk_wait_for on the worker. Its cached counter is renderer-owned.
	VkResult result = vkWaitSemaphores (vk.device, &wait, 2000000000ull);
	double target = Sys_DoubleTime ();
	const double spacing = vk_pace_spacing (&pacer.history, target, pacer.lastReal, j->count);
	if (result == VK_TIMEOUT)
		result = VK_SUCCESS; // queue waits still order presentation
	for (unsigned n = 0; n < j->count && result >= 0; ++n)
	{
		const bool real = n + 1 == j->count;
		double when = Sys_DoubleTime ();
		const bool hires = when < target && VR_HiResSleepUntil (target, &when);
		while (when < target)
		{
			const double left = target - when;
			if (!hires && left > 0.0012)
				SDL_Delay ((Uint32) (left * 1000.0 - 0.2));
			else
				vk_spin_pause ();
			when = Sys_DoubleTime ();
		}
		const VkResult r = vk_present_one (j->chain, &j->images[n], real ? j->frame : 0);
		if (r != VK_SUCCESS)
			result = r;
		if (r >= 0)
		{
			Sample (when, Sys_DoubleTime (), real);
			++pacer.shown;
		}
		target += spacing;
	}
	pacer.result = result;
}

static int SDLCALL Worker (void *arg)
{
	(void) arg;
	VR_PreferFastCores ();
	SDL_LockMutex (pacer.lock);
	for (;;)
	{
		while (!pacer.ready && !pacer.stop)
			SDL_CondWait (pacer.condition, pacer.lock);
		if (pacer.stop)
			break;
		SDL_UnlockMutex (pacer.lock);
		RunJob ();
		SDL_LockMutex (pacer.lock);
		pacer.ready = pacer.pending = false;
		SDL_CondBroadcast (pacer.condition);
	}
	SDL_UnlockMutex (pacer.lock);
	return 0;
}

void vk_pace_wait (void)
{
	if (!pacer.thread || !pacer.collect)
		return;
	const double then = Sys_DoubleTime ();
	SDL_LockMutex (pacer.lock);
	while (pacer.pending)
		SDL_CondWait (pacer.condition, pacer.lock);
	SDL_UnlockMutex (pacer.lock);
	if (pacer.job.count > 1)
		pacer.held += Sys_DoubleTime () - then;
}

bool vk_mirror_pending (void)
{
	if (!pacer.collect || pacer.job.count != 1 || !pacer.thread)
		return false;
	SDL_LockMutex (pacer.lock);
	const bool busy = pacer.pending;
	SDL_UnlockMutex (pacer.lock);
	return busy;
}

void vk_pace_ready (VkResult submitted)
{
	SDL_LockMutex (pacer.lock);
	pacer.result = submitted;
	pacer.ready = true;
	// Both the worker and the window can be asleep here. Waking only the latter deadlocks.
	SDL_CondBroadcast (pacer.condition);
	SDL_UnlockMutex (pacer.lock);
}

void vk_pace_submit (const vk_present_job *job)
{
	if (!pacer.lock)
	{
		pacer.lock = SDL_CreateMutex ();
		pacer.condition = SDL_CreateCond ();
		if (pacer.lock && pacer.condition)
			pacer.thread = SDL_CreateThread (Worker, "window presents", NULL);
	}
	if (job->chain != pacer.job.chain || job->count != pacer.job.count)
	{
		pacer.history = (vk_pace_history) {0};
		pacer.lastReal = 0.;
	}
	pacer.job = *job;
	pacer.shown = 0;
	pacer.collect = true;
	if (!pacer.thread)
	{
		if (job->count == 1)
		{
			pacer.result = vk_present_one (job->chain, job->images, 0);
			pacer.shown = pacer.result >= 0;
		}
		else
			RunJob ();
		return;
	}
	SDL_LockMutex (pacer.lock);
	pacer.pending = true;
	SDL_UnlockMutex (pacer.lock);
	if (job->count == 1 && vk_thread_on ())
		vk_thread_mirror ();
	else
		vk_pace_ready (VK_SUCCESS);
}

VkResult vk_pace_finish (uint32_t *shown)
{
	if (!pacer.collect)
		return VK_SUCCESS;
	vk_pace_wait ();
	pacer.collect = false;
	*shown += pacer.shown;
	if (pacer.job.count > 1)
		generatedShown += pacer.shown < pacer.job.count ? pacer.shown : pacer.job.count - 1;
	return pacer.result;
}

void qvk_pair_record (qvk_pair_samples *samples)
{
	vk_pace_wait ();
	pacer.samples = samples;
}

qvk_pair_stats qvk_pair_measure (bool reset)
{
	if (pacer.job.count > 1)
		vk_pace_wait ();
	const pace_stats *s = &pacer.stats;
	const double mean = s->gaps ? s->gap / s->gaps : 0.;
	const double variance = s->gaps ? s->squares / s->gaps - mean * mean : 0.;
	const qvk_pair_stats out = {s->real, s->gen, mean, sqrt (variance > 0. ? variance : 0.),
		s->intoReal ? s->toReal / s->intoReal : 0., s->intoGen ? s->toGen / s->intoGen : 0.,
		s->real + s->gen ? s->calls / (s->real + s->gen) : 0., pacer.held};
	if (reset)
		pacer.stats = (pace_stats) {0};
	return out;
}

void vk_pace_close (void)
{
	vk_pace_wait ();
	if (pacer.thread)
	{
		SDL_LockMutex (pacer.lock);
		pacer.stop = true;
		SDL_CondSignal (pacer.condition);
		SDL_UnlockMutex (pacer.lock);
		SDL_WaitThread (pacer.thread, NULL);
	}
	if (pacer.condition)
		SDL_DestroyCond (pacer.condition);
	if (pacer.lock)
		SDL_DestroyMutex (pacer.lock);
	memset (&pacer, 0, sizeof (pacer));
}
