// VK_NV_low_latency2. A frame ID follows one simulation through all of its
// submissions. The per-swapchain present sequence is a separate counter.
#include "../q_stdinc.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_reflex.h"

static struct {
	VkSwapchainKHR chain;
	VkSemaphore awake;
	VkLatencySubmissionPresentIdNV frame;
	bool rendering;
	uint64_t value;
	unsigned mode, interval, applied, appliedInterval;
	const char *why;
} reflex;

const char *qvk_reflex_reason (void)
{
	if (!vk.device || !vk_has (VK_KHR_SWAPCHAIN_EXTENSION_NAME))
		return "Needs a Vulkan window.";
	if (!vk_has (VK_KHR_PRESENT_ID_EXTENSION_NAME))
		return "VK_KHR_present_id unavailable.";
	if (!vk_has (VK_NV_LOW_LATENCY_2_EXTENSION_NAME) || !vkSetLatencySleepModeNV || !vkLatencySleepNV ||
		!vkSetLatencyMarkerNV || !vkGetLatencyTimingsNV)
		return "VK_NV_low_latency2 unavailable.";
	return reflex.why;
}

bool vk_reflex_wanted (void) { return reflex.mode != 0 && !qvk_reflex_reason (); }

void vk_reflex_refused (const char *why)
{
	reflex.why = why;
	reflex.applied = 0;
	reflex.frame.presentID = 0;
	Con_SafePrintf ("reflex: %s\n", why);
}

// The frame generation worker presents on this same swapchain. Exclude its
// host access during latency API calls, never during the semaphore wait.
static void Apply (void)
{
	if (!reflex.chain || reflex.why ||
		(reflex.applied == reflex.mode && reflex.appliedInterval == reflex.interval))
		return;
	const VkLatencySleepModeInfoNV info = {.sType = VK_STRUCTURE_TYPE_LATENCY_SLEEP_MODE_INFO_NV,
										   .lowLatencyMode = reflex.mode >= 1, .lowLatencyBoost = reflex.mode >= 2,
										   .minimumIntervalUs = reflex.mode ? reflex.interval : 0};
	qvk_queue_lock ();
	VkResult r = vkSetLatencySleepModeNV (vk.device, reflex.chain, &info);
	qvk_queue_unlock ();
	if (r != VK_SUCCESS)
	{
		if (r == VK_ERROR_DEVICE_LOST)
			vk_must (r, "vkSetLatencySleepModeNV");
		vk_reflex_refused ("Driver refused the requested low latency mode.");
		return;
	}
	reflex.applied = reflex.mode;
	reflex.appliedInterval = reflex.interval;
}

void qvk_reflex_set (unsigned mode, unsigned limit_us)
{
	reflex.frame.presentID = 0;
	reflex.mode = mode;
	reflex.interval = mode ? limit_us : 0;
	if (!mode)
		reflex.why = NULL;
	Apply ();
}

void vk_reflex_attach (VkSwapchainKHR chain)
{
	reflex.chain = chain;
	reflex.frame.presentID = 0;
	reflex.applied = reflex.appliedInterval = 0;
	if (chain)
		Apply ();
}

void vk_reflex_close (void)
{
	if (reflex.awake)
		vkDestroySemaphore (vk.device, reflex.awake, NULL);
	memset (&reflex, 0, sizeof (reflex));
}

unsigned qvk_reflex_active (void) { return reflex.applied; }

bool qvk_reflex_wait (uint64_t id)
{
	if (!reflex.applied || !reflex.chain || !id)
		return false;
	if (!reflex.awake)
	{
		const VkSemaphoreTypeCreateInfo type = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO, .semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE};
		const VkSemaphoreCreateInfo create = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO, .pNext = &type};
		vk_must (vkCreateSemaphore (vk.device, &create, NULL, &reflex.awake), "Reflex semaphore");
	}
	const VkLatencySleepInfoNV sleep = {.sType = VK_STRUCTURE_TYPE_LATENCY_SLEEP_INFO_NV, .signalSemaphore = reflex.awake, .value = ++reflex.value};
	const VkSemaphoreWaitInfo wait = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO, .semaphoreCount = 1,
									   .pSemaphores = &reflex.awake, .pValues = &sleep.value};
	qvk_queue_lock ();
	VkResult r = vkLatencySleepNV (vk.device, reflex.chain, &sleep);
	qvk_queue_unlock ();
	if (r == VK_SUCCESS)
		r = vkWaitSemaphores (vk.device, &wait, 2000000000ull);
	if (r != VK_SUCCESS)
	{
		if (r == VK_ERROR_DEVICE_LOST)
			vk_must (r, "Reflex wait");
		vk_reflex_refused ("Low latency wait failed.");
		return false;
	}
	reflex.rendering = false;
	reflex.frame = (VkLatencySubmissionPresentIdNV) {.sType = VK_STRUCTURE_TYPE_LATENCY_SUBMISSION_PRESENT_ID_NV, .presentID = id};
	return true;
}

// A loading panel can submit and present between input and simulation end.
// Its presents must never close the frame being simulated.
const void *vk_reflex_submission (void)
{
	return reflex.rendering && reflex.frame.presentID ? &reflex.frame : NULL;
}

bool qvk_reflex_mark (int marker)
{
	if (!reflex.frame.presentID || !reflex.chain || marker < 0 || marker > 6)
		return false;
	const VkSetLatencyMarkerInfoNV info = {.sType = VK_STRUCTURE_TYPE_SET_LATENCY_MARKER_INFO_NV, .presentID = reflex.frame.presentID, .marker = (VkLatencyMarkerNV) marker};
	if (marker == VK_LATENCY_MARKER_RENDERSUBMIT_END_NV)
		qvk_queue_lock (); // (after the submits themselves)
	else
		qvk_queue_hold ();
	vkSetLatencyMarkerNV (vk.device, reflex.chain, &info);
	qvk_queue_unlock ();
	if (marker == VK_LATENCY_MARKER_RENDERSUBMIT_START_NV)
		reflex.rendering = true;
	if (marker == VK_LATENCY_MARKER_PRESENT_END_NV)
		reflex.frame.presentID = 0;
	return true;
}

qvk_latency qvk_reflex_timings (uint64_t first)
{
	qvk_latency result = {0};
	if (!reflex.chain || !reflex.applied)
		return result;
	VkLatencyTimingsFrameReportNV rows[64];
	VkGetLatencyMarkerInfoNV query = {.sType = VK_STRUCTURE_TYPE_GET_LATENCY_MARKER_INFO_NV, .timingCount = countof (rows), .pTimings = rows};
	for (uint32_t i = 0; i < countof (rows); ++i)
		rows[i] = (VkLatencyTimingsFrameReportNV) {.sType = VK_STRUCTURE_TYPE_LATENCY_TIMINGS_FRAME_REPORT_NV};
	qvk_queue_lock ();
	vkGetLatencyTimingsNV (vk.device, reflex.chain, &query);
	qvk_queue_unlock ();
	for (uint32_t i = 0; i < query.timingCount; ++i)
	{
		const VkLatencyTimingsFrameReportNV *r = &rows[i];
		if (!r->presentID || r->presentID < first || !r->simStartTimeUs || !r->gpuRenderStartTimeUs ||
			r->presentEndTimeUs < r->simStartTimeUs || r->gpuRenderEndTimeUs < r->simStartTimeUs ||
			r->gpuRenderEndTimeUs < r->gpuRenderStartTimeUs)
			continue;
		++result.frames;
		result.sim_to_present += (double) (r->presentEndTimeUs - r->simStartTimeUs);
		result.sim_to_gpu_end += (double) (r->gpuRenderEndTimeUs - r->simStartTimeUs);
		result.gpu_render += (double) (r->gpuRenderEndTimeUs - r->gpuRenderStartTimeUs);
	}
	if (result.frames)
	{
		const double scale = 0.001 / result.frames;
		result.sim_to_present *= scale;
		result.sim_to_gpu_end *= scale;
		result.gpu_render *= scale;
	}
	return result;
}

// Record the end of CPU submission here. The worker marks the actual
// present with this ID even if the next simulation has started by then.
uint64_t vk_reflex_handoff (void)
{
	if (!vk_reflex_submission ())
		return 0;
	const uint64_t frame = reflex.frame.presentID;
	qvk_reflex_mark (VK_LATENCY_MARKER_RENDERSUBMIT_END_NV);
	reflex.frame.presentID = 0;
	return frame;
}
