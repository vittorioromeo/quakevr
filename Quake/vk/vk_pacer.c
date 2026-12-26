// The render thread acquires the images and submits the draws. A single
// worker paces the presents while the host simulates the next real frame.
// One job at most. Wait for it before the next acquire or swapchain change.
#include "../q_stdinc.h"
#include "../sys.h"
#include "vk_pacer.h"
#include "vk_reflex.h"
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#else
#include "SDL.h"
#endif
#include <math.h>

typedef struct {
	double time, gap, squares, toReal, toGen, calls;
	unsigned gaps, real, gen, intoReal, intoGen;
	bool lastReal;
} pace_stats;
static struct {
	SDL_Thread *thread;
	SDL_mutex *lock;
	SDL_cond *condition;
	bool stop, pending, collect;
	vk_present_job job;
	VkResult result;
	uint32_t shown;
	pace_stats stats;
	double held;
} pacer;

static void PresentMarker (VkSwapchainKHR chain, uint64_t frame, VkLatencyMarkerNV marker)
{
	const VkSetLatencyMarkerInfoNV info = {.sType = VK_STRUCTURE_TYPE_SET_LATENCY_MARKER_INFO_NV, .presentID = frame, .marker = marker};
	vkSetLatencyMarkerNV (vk.device, chain, &info);
}

VkResult vk_present_one (VkSwapchainKHR chain, const vk_present_image *item, uint64_t frame)
{
	const VkPresentIdKHR id = {.sType = VK_STRUCTURE_TYPE_PRESENT_ID_KHR, .swapchainCount = 1, .pPresentIds = &item->serial};
	const VkPresentInfoKHR info = {.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR, .pNext = item->serial ? &id : NULL,
		.waitSemaphoreCount = 1, .pWaitSemaphores = &item->done, .swapchainCount = 1, .pSwapchains = &chain, .pImageIndices = &item->index};
	VkResult result;
	qvk_queue_lock ();
	if (frame)
		PresentMarker (chain, frame, VK_LATENCY_MARKER_PRESENT_START_NV);
	result = vkQueuePresentKHR (vk.queue2 ? vk.queue2 : vk.queue, &info);
	if (frame)
		PresentMarker (chain, frame, VK_LATENCY_MARKER_PRESENT_END_NV);
	qvk_queue_unlock ();
	return result;
}

static void Sample (double when, double ended, bool real)
{
	pace_stats *s = &pacer.stats;
	if (s->time)
	{
		const double gap = (when - s->time) * 1000.0;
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
		s->real++;
	else
		s->gen++;
}

static void RunJob (void)
{
	const vk_present_job *j = &pacer.job;
	const VkSemaphoreWaitInfo wait = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO, .semaphoreCount = 1, .pSemaphores = &j->ready, .pValues = &j->value};
	// Do not call vk_wait_for on the worker. Its cached counter is renderer-owned.
	VkResult result = vkWaitSemaphores (vk.device, &wait, 2000000000ull);
	double target = Sys_DoubleTime ();
	if (result == VK_TIMEOUT)
		result = VK_SUCCESS; // queue waits still order presentation
	for (unsigned n = 0; n < j->count && result >= 0; ++n)
	{
		const bool real = n + 1 == j->count;
		double when, left;
		while ((left = target - (when = Sys_DoubleTime ())) > 0.0)
			if (left > 0.0012)
				SDL_Delay ((Uint32) (left * 1000.0 - 0.2));
		const VkResult r = vk_present_one (j->chain, &j->images[n], real ? j->frame : 0);
		if (r != VK_SUCCESS)
			result = r;
		if (r >= 0)
		{
			Sample (when, Sys_DoubleTime (), real);
			++pacer.shown;
		}
		target += j->spacing;
	}
	pacer.result = result;
}

static int SDLCALL Worker (void *arg)
{
	(void) arg;
	SDL_LockMutex (pacer.lock);
	for (;;)
	{
		while (!pacer.pending && !pacer.stop)
			SDL_CondWait (pacer.condition, pacer.lock);
		if (pacer.stop)
			break;
		SDL_UnlockMutex (pacer.lock);
		RunJob ();
		SDL_LockMutex (pacer.lock);
		pacer.pending = false;
		SDL_CondBroadcast (pacer.condition);
	}
	SDL_UnlockMutex (pacer.lock);
	return 0;
}

static void Wait (void)
{
	if (!pacer.thread || !pacer.collect)
		return;
	const double then = Sys_DoubleTime ();
	SDL_LockMutex (pacer.lock);
	while (pacer.pending)
		SDL_CondWait (pacer.condition, pacer.lock);
	SDL_UnlockMutex (pacer.lock);
	pacer.held += Sys_DoubleTime () - then;
}

void vk_pace_submit (const vk_present_job *job)
{
	if (!pacer.lock)
	{
		pacer.lock = SDL_CreateMutex ();
		pacer.condition = SDL_CreateCond ();
		if (pacer.lock && pacer.condition)
			pacer.thread = SDL_CreateThread (Worker, "generated presents", NULL);
	}
	pacer.job = *job;
	pacer.shown = 0;
	pacer.collect = true;
	if (!pacer.thread)
	{
		RunJob ();
		return;
	}
	SDL_LockMutex (pacer.lock);
	pacer.pending = true;
	SDL_CondSignal (pacer.condition);
	SDL_UnlockMutex (pacer.lock);
}

VkResult vk_pace_finish (uint32_t *shown)
{
	if (!pacer.collect)
		return VK_SUCCESS;
	Wait ();
	pacer.collect = false;
	*shown += pacer.shown;
	return pacer.result;
}

qvk_pair_stats qvk_pair_measure (bool reset)
{
	Wait ();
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
	Wait ();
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
