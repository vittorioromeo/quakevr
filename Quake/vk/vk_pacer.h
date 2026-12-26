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
	double spacing;
	unsigned count; // includes real
	vk_present_image images[QVK_MAX_GENERATED + 1];
} vk_present_job;

VkResult vk_present_one (VkSwapchainKHR chain, const vk_present_image *item, uint64_t frame);
void vk_pace_submit (const vk_present_job *job);
void vk_thread_present (VkSwapchainKHR chain, const vk_present_image *image, uint64_t frame); // on the recording thread (vk_thread.c)
bool vk_thread_presented (VkResult *r); // waits for it; false: there was none
VkResult vk_pace_finish (uint32_t *shown);
void vk_pace_close (void);
VkSemaphore vk_frame_timeline (void);
uint64_t vk_reflex_handoff (void);
