// Presentation jobs contain no render-thread image handles.
#pragma once
#include "vk_core.h"
#include "vk_pair.h"

typedef struct {
	VkSemaphore done;
	uint32_t index;
	uint64_t serial;
} vk_present_image;
typedef struct {
	VkSwapchainKHR chain;
	VkSemaphore ready;
	uint64_t value, frame;
	unsigned count; // includes real
	vk_present_image images[QVK_MAX_GENERATED + 1];
	double start;
} vk_present_job;

typedef struct {
	double ready, samples[5];
	unsigned used, next;
} vk_pace_history;

double vk_pace_spacing (vk_pace_history *history, double ready, double lastReal, unsigned count);
VkQueue vk_present_queue (bool latency);
VkResult vk_present_one (VkSwapchainKHR chain, const vk_present_image *item, uint64_t frame);
unsigned vk_pace_generated (void);
void vk_pace_submit (const vk_present_job *job);
bool vk_mirror_pending (void); // the second queue still has the previous mirror
void vk_pace_ready (VkResult submitted); // called after the mirror's signal submission, including on the recording thread
void vk_thread_mirror (void);
void vk_thread_present (VkSwapchainKHR chain, const vk_present_image *image, uint64_t frame); // on the recording thread (vk_thread.c)
bool vk_thread_presented (VkResult *r); // waits for it; false: there was none
VkResult vk_pace_finish (uint32_t *shown);
void vk_pace_wait (void); // wait without processing results, including during teardown
void vk_pace_close (void);
VkSemaphore vk_frame_timeline (void);
uint64_t vk_reflex_handoff (void);
