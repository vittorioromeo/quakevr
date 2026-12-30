// Quake/vk/vk_window.c -- the desktop window: our own image, GL's rows, that all draw into and that stays there (screenshots, the
// loading panel, a run with no window); the surface; the swapchain, which gets that image flipped by one draw at the frame's end.
// Whatever happens to the window (resized, minimised, hidden, lost) the frame goes on: only its present is left out.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../cmd.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_reflex.h"
#include "vk_pacer.h"
#include "qvk_programs.h"
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#include <SDL2/SDL_vulkan.h>
#else
#include "SDL.h"
#include "SDL_vulkan.h"
#endif

int VR_HeadsetUp (void); // vr_main.cpp

#define MOST_SHOWN 16
#define PATIENCE   (100u * 1000 * 1000) // ns for an image on a flat screen: a window that nobody sees may never give one back
#define AGAIN	   0.25					// s between two tries at a surface or a swapchain that can't be had now

typedef struct {
	VkSemaphore drawn; // the present waits for it. Free again when the image is acquired again
	qvk_image	image;
} shown_t;

typedef struct {
	VkSwapchainKHR	 chain;
	uint32_t		 count;
	shown_t			 shown[MOST_SHOWN];
	VkExtent2D		 size;
	VkPresentModeKHR how;
	int				 vsync; // the mode that it was made for
	bool watched, watchRequested;
	qvk_output requested, output;
	int				 width, height;
	bool latency;
	VkQueue presentQueue;
	unsigned reserved, batchLimit;
	uint64_t presentid;
	// Nonblocking FIFO mirror acquire, retained across skipped window frames.
	VkFence acquired;
	uint32_t pendingImage;
	bool pending;
	VkResult acquiredResult;
} chain_t;

static SDL_Window	  *window; // NULL: no picture leaves the game (-novkwindow, no Vulkan in SDL's driver, self-tests)
static qvk_window_mode mode = {1280, 720, 0, false, QVK_SDR};
static qvk_hdr hdr;
static qvk_screen capture;
static bool watchpresent;
static qvk_pair requested;
static unsigned extraImages, nextExtra, chainGeneration, partialGenerated;
static qvk_image	   picture;

static VkSurfaceKHR surface;
static chain_t		now;
static bool			stale;	   // the swapchain no longer fits its window
static double		tryagain;  // not before this time
static int			saidwhy;   // the last result that was printed
static struct {
	VkSemaphore got;
	uint64_t	value; // of the submit that waited for it
} waits[VK_FRAMES + 1];
static int nextwait;

static vk_window_numbers numbers;
static const qvk_state	 wholepicture = {.program = QVK_PICTURE, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};
bool					 vk_window_small, vk_window_watch, vk_window_mirror;
uint32_t				 vk_window_ticket, vk_window_without;
static qvk_image		 corners; // vk_window_corners: over the picture that is shown

static const char *HowName (VkPresentModeKHR how)
{
	return how == VK_PRESENT_MODE_IMMEDIATE_KHR		 ? "IMMEDIATE"
		   : how == VK_PRESENT_MODE_MAILBOX_KHR		 ? "MAILBOX"
		   : how == VK_PRESENT_MODE_FIFO_RELAXED_KHR ? "FIFO_RELAXED"
													 : "FIFO";
}

static void NotNow (const char *what, int why)
{
	tryagain = Sys_DoubleTime () + AGAIN;
	if (saidwhy != why)
		Con_SafePrintf ("vk: no picture in the window: %s (%d)\n", what, why);
	saidwhy = why;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The surface and the swapchain.

static bool MakeSurface (void)
{
	VkBool32 fits = VK_FALSE;
	if (!SDL_Vulkan_CreateSurface (window, vk.instance, &surface))
	{
		surface = VK_NULL_HANDLE;
		NotNow (SDL_GetError (), -1);
		return false;
	}
	if (vkGetPhysicalDeviceSurfaceSupportKHR (vk.gpu, vk.family, surface, &fits) == VK_SUCCESS && fits)
		return true;
	vkDestroySurfaceKHR (vk.instance, surface, NULL);
	surface = VK_NULL_HANDLE;
	window = NULL;
	Con_SafePrintf ("vk: this device can't show pictures in the window\n");
	return false;
}

static void DestroyChain (uint64_t a, uint64_t b)
{
	chain_t *old = (chain_t *) (uintptr_t) a;
	uint32_t i;
	(void) b;
	for (i = 0; i < old->count; i++)
		vkDestroySemaphore (vk.device, old->shown[i].drawn, NULL);
	if (old->acquired)
		vkDestroyFence (vk.device, old->acquired, NULL);
	vkDestroySwapchainKHR (vk.device, old->chain, NULL);
	free (old);
}

// The presents have run, the views go before the images: nothing of it is left when this returns. closing: the device is idle, and
// what is recorded is never submitted.
static void DropChain (chain_t *c, bool closing)
{
	chain_t *old;
	uint32_t i;
	if (!c->chain)
		return;
	if (!vk_lost || vk_lose_planted)
	{
		// PollMirror already acquired an image. Queue idle alone does not
		// retire the outstanding WSI fence signal, even on suspend or close.
		if (c->pending)
		{
			VkResult r;
			do
				r = vkWaitForFences (vk.device, 1, &c->acquired, VK_TRUE, UINT64_MAX);
			while (r == VK_TIMEOUT);
			vk_must (r, "vkWaitForFences (retiring mirror)");
		}
		qvk_queue_lock ();
		const VkResult idle = vkQueueWaitIdle (c->presentQueue);
		qvk_queue_unlock ();
		vk_must (idle, "vkQueueWaitIdle (retiring swapchain)");
	}
	vk_reflex_attach (VK_NULL_HANDLE);
	old = (chain_t *) malloc (sizeof (*old));
	if (!old)
		Sys_Error ("vk: out of memory");
	*old = *c;
	memset (c, 0, sizeof (*c));
	for (i = 0; i < old->count; i++)
		qvk_image_unwrap (&old->shown[i].image);
	if (closing)
	{
		DestroyChain ((uint64_t) (uintptr_t) old, 0);
		return;
	}
	vk_defer (DestroyChain, (uint64_t) (uintptr_t) old, 0);
	qvk_submit (QVK_WINDOW);
	qvk_wait_idle ();
}

static void LoseSurface (int why)
{
	DropChain (&now, false);
	if (surface)
		vkDestroySurfaceKHR (vk.instance, surface, NULL);
	surface = VK_NULL_HANDLE;
	numbers.lost++;
	NotNow ("its surface is gone", why);
}

// 0 never waits for the display (IMMEDIATE tears, as OpenGL's swap interval 0 does), 1 and more wait, below 0 a late frame doesn't.
static VkPresentModeKHR ChooseHow (int vsync)
{
	VkPresentModeKHR have[16];
	uint32_t		 count = countof (have), i, mask = 0;
	if (vkGetPhysicalDeviceSurfacePresentModesKHR (vk.gpu, surface, &count, have) < 0)
		count = 0;
	for (i = 0; i < count; i++)
		if ((uint32_t) have[i] < 32)
			mask |= 1u << have[i] & ~vk_window_without;
	if (!vsync && mask >> VK_PRESENT_MODE_IMMEDIATE_KHR & 1)
		return VK_PRESENT_MODE_IMMEDIATE_KHR;
	if (!vsync && mask >> VK_PRESENT_MODE_MAILBOX_KHR & 1)
		return VK_PRESENT_MODE_MAILBOX_KHR;
	if (vsync < 0 && mask >> VK_PRESENT_MODE_FIFO_RELAXED_KHR & 1)
		return VK_PRESENT_MODE_FIFO_RELAXED_KHR;
	return VK_PRESENT_MODE_FIFO_KHR;
}

// Our picture is what the screen shows, as numbers: a UNORM format, or the display's brightness would be turned twice.
// Prefer linear scRGB, preserving the desktop compositors' extended gamut.
// PQ is available on WSI implementations exposing only a ten-bit HDR surface.
static qvk_output HdrFormat (const VkSurfaceFormatKHR *have, uint32_t count, VkSurfaceFormatKHR *out, qvk_format *format)
{
	for (uint32_t i = 0; i < count; ++i)
		if (have[i].colorSpace == VK_COLOR_SPACE_EXTENDED_SRGB_LINEAR_EXT && have[i].format == VK_FORMAT_R16G16B16A16_SFLOAT)
		{
			*out = have[i];
			*format = QVK_RGBA16F;
			return QVK_SCRGB;
		}
	for (uint32_t i = 0; i < count; ++i)
		if (have[i].colorSpace == VK_COLOR_SPACE_HDR10_ST2084_EXT && have[i].format == VK_FORMAT_A2B10G10R10_UNORM_PACK32)
		{
			*out = have[i];
			*format = QVK_RGB10A2;
			return QVK_HDR10;
		}
	return QVK_SDR;
}

qvk_output qvk_window_available (void)
{
	VkSurfaceFormatKHR have[128], out;
	uint32_t count = countof (have);
	qvk_format f;
	if (!surface || vkGetPhysicalDeviceSurfaceFormatsKHR (vk.gpu, surface, &count, have) < 0)
		return QVK_SDR;
	return HdrFormat (have, count, &out, &f);
}

static bool ChooseFormat (VkSurfaceFormatKHR *out, qvk_format *format, qvk_output *output)
{
	VkSurfaceFormatKHR have[128];
	uint32_t count = countof (have);
	if (vkGetPhysicalDeviceSurfaceFormatsKHR (vk.gpu, surface, &count, have) < 0)
		return false;
	if (mode.output != QVK_SDR && (*output = HdrFormat (have, count, out, format)) != QVK_SDR)
		return true;
	for (uint32_t i = 0; i < count; i++)
		if (have[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR && (have[i].format == VK_FORMAT_B8G8R8A8_UNORM || have[i].format == VK_FORMAT_R8G8B8A8_UNORM))
		{
			*out = have[i];
			*format = have[i].format == VK_FORMAT_B8G8R8A8_UNORM ? QVK_BGRA8 : QVK_RGBA8;
			return true;
		}
	return false;
}

static void SetMetadata (void)
{
	if (now.output != QVK_SDR && vkSetHdrMetadataEXT && vk_has (VK_EXT_HDR_METADATA_EXTENSION_NAME) && hdr.peak > 0.f)
	{
		VkHdrMetadataEXT info = {.sType = VK_STRUCTURE_TYPE_HDR_METADATA_EXT,
								 .displayPrimaryRed = {0.64f, 0.33f}, .displayPrimaryGreen = {0.30f, 0.60f},
								 .displayPrimaryBlue = {0.15f, 0.06f}, .whitePoint = {0.3127f, 0.3290f},
								 .maxLuminance = hdr.peak, .minLuminance = 0.f, .maxContentLightLevel = hdr.peak,
								 .maxFrameAverageLightLevel = hdr.full > 0.f ? q_min (hdr.full, hdr.peak) : hdr.peak};
		vkSetHdrMetadataEXT (vk.device, 1, &now.chain, &info);
	}
}

qvk_output qvk_window_output (void) { return now.output; }
void qvk_window_lose (void) { vk_window_lose (); }
uint32_t qvk_window_chains (void) { return numbers.chains; }
uint32_t qvk_window_shown (void) { return numbers.shown; }
void qvk_window_hdr (const qvk_hdr *source)
{
	bool update = source && (source->peak != hdr.peak || source->full != hdr.full);
	hdr = source ? *source : (qvk_hdr) {0};
	if (update)
	{
		qvk_window_finish ();
		if (now.chain)
			SetMetadata ();
	}
}

void qvk_window_watch (bool enable) { watchpresent = enable; }
qvk_screen qvk_window_take (void)
{
	const qvk_screen result = capture;
	capture = (qvk_screen) {0};
	return result;
}

static bool Mirror (void)
{
	return !mode.vsync && (vk_window_mirror || VR_HeadsetUp ());
}

// Avoid a cross-queue wait on every uncapped desktop frame. Keep the headset mirror independent,
// and keep Reflex's markers and presents together on the render queue.
static VkQueue PresentQueue (bool latency)
{
	return !latency && vk.queue2 && (mode.vsync || Mirror ()) ? vk.queue2 : vk.queue;
}

static bool MakeChain (void)
{
	const VkSemaphoreCreateInfo semaphore = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
	VkSurfaceCapabilitiesKHR	caps;
	VkSwapchainCreateInfoKHR	info = {.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR, .surface = surface, .imageArrayLayers = 1, .clipped = VK_TRUE};
	VkSurfaceFormatKHR			format;
	VkImage						images[MOST_SHOWN];
	chain_t						made = {.vsync = mode.vsync, .requested = mode.output, .width = mode.width, .height = mode.height};
	qvk_image_desc				d = {.name = "the screen's", .use = QVK_DRAWN};
	VkResult					r = vkGetPhysicalDeviceSurfaceCapabilitiesKHR (vk.gpu, surface, &caps);
	uint32_t					i;
	if (r == VK_ERROR_SURFACE_LOST_KHR)
	{
		LoseSurface (r);
		return false;
	}
	vk_must (r, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
	made.size = caps.currentExtent;
	if (made.size.width == UINT32_MAX) // (Wayland: the window is as large as what is shown in it)
		made.size = (VkExtent2D) {CLAMP (caps.minImageExtent.width, (uint32_t) mode.width, caps.maxImageExtent.width),
								  CLAMP (caps.minImageExtent.height, (uint32_t) mode.height, caps.maxImageExtent.height)};
	if (!made.size.width || !made.size.height || vk_window_small) // minimised
		return false;
	if (!ChooseFormat (&format, &d.format, &made.output))
	{
		NotNow ("it takes no format of eight bits a colour", 1);
		return false;
	}
	made.how = ChooseHow (mode.vsync);
	made.reserved = extraImages;
	info.minImageCount = q_max (caps.minImageCount + q_max (1u, extraImages), 3u);
	if (caps.maxImageCount)
		info.minImageCount = q_min (info.minImageCount, caps.maxImageCount);
	info.imageFormat = format.format;
	info.imageColorSpace = format.colorSpace;
	info.imageExtent = made.size;
	info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
	made.watchRequested = vk_window_watch || watchpresent;
	made.watched = made.watchRequested && (caps.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_SRC_BIT);
	if (made.watched)
	{
		info.imageUsage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
		d.use |= QVK_COPIED;
	}
	info.preTransform = caps.supportedTransforms & VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR ? VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR : caps.currentTransform;
	info.compositeAlpha = caps.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR
							  ? VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR
							  : (VkCompositeAlphaFlagBitsKHR) (caps.supportedCompositeAlpha & (0u - caps.supportedCompositeAlpha)); // (the lowest that there is)
	info.presentMode = made.how;
	info.oldSwapchain = now.chain;
	const VkSwapchainLatencyCreateInfoNV latency = {.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_LATENCY_CREATE_INFO_NV, .latencyModeEnable = VK_TRUE};
	made.latency = vk_reflex_wanted ();
	made.presentQueue = PresentQueue (made.latency);
	if (made.latency)
		info.pNext = &latency;
	r = vkCreateSwapchainKHR (vk.device, &info, NULL, &made.chain);
	DropChain (&now, false); // (retired by the call, whatever came of it)
	if (r == VK_ERROR_SURFACE_LOST_KHR)
	{
		LoseSurface (r);
		return false;
	}
	if (r < 0)
	{ // (the window changes this moment, or another program has it)
		if (r == VK_ERROR_DEVICE_LOST || r == VK_ERROR_OUT_OF_HOST_MEMORY || r == VK_ERROR_OUT_OF_DEVICE_MEMORY)
			vk_must (r, "vkCreateSwapchainKHR");
		if (made.latency)
			vk_reflex_refused ("Unable to create a low-latency swapchain.");
		NotNow ("it takes no swapchain now", r);
		return false;
	}
	made.count = countof (images);
	r = vkGetSwapchainImagesKHR (vk.device, made.chain, &made.count, images);
	if (r == VK_INCOMPLETE)
		Sys_Error ("vk: the window's swapchain has more than %d images", MOST_SHOWN);
	vk_must (r, "vkGetSwapchainImagesKHR");
	d.width = (int) made.size.width;
	d.height = (int) made.size.height;
	for (i = 0; i < made.count; i++)
	{
		made.shown[i].image = qvk_image_wrap (images[i], &d, format.format, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
		vk_must (vkCreateSemaphore (vk.device, &semaphore, NULL, &made.shown[i].drawn), "vkCreateSemaphore");
		vk_name (VK_OBJECT_TYPE_SEMAPHORE, (uint64_t) made.shown[i].drawn, "drawn, to be shown");
	}
	made.batchLimit = made.count - caps.minImageCount + 1u;
	now = made;
	vk_reflex_attach (made.latency ? made.chain : VK_NULL_HANDLE);
	SetMetadata ();
	stale = false;
	saidwhy = 0;
	numbers.chains++;
	numbers.width = d.width;
	numbers.height = d.height;
	numbers.how = HowName (made.how);
	if (numbers.chains == 1)
		Con_SafePrintf ("VK_WINDOW: %dx%d, %s, %u images, vsync %d: %s\n", d.width, d.height, now.output == QVK_SCRGB ? "scRGB" : now.output == QVK_HDR10 ? "HDR10" : d.format == QVK_BGRA8 ? "BGRA8" : "RGBA8", made.count, mode.vsync, HowName (made.how));
	else
		Con_DPrintf ("VK_WINDOW: %dx%d, %s, %u images, vsync %d: %s\n", d.width, d.height, now.output == QVK_SCRGB ? "scRGB" : now.output == QVK_HDR10 ? "HDR10" : d.format == QVK_BGRA8 ? "BGRA8" : "RGBA8", made.count, mode.vsync, HowName (made.how));
	return true;
}

static bool Compatible (void)
{
	return now.chain && !stale && !vk_window_small && (now.watchRequested || (!vk_window_watch && !watchpresent)) && now.vsync == mode.vsync && now.requested == mode.output && now.latency == vk_reflex_wanted () &&
		now.presentQueue == PresentQueue (now.latency) && now.width == mode.width && now.height == mode.height;
}

static bool Ready (void)
{
	if (Compatible () && now.reserved >= extraImages)
		return true;
	// Do not block a resize of the mirror on an image that the compositor still owns.
	if (now.pending && vkGetFenceStatus (vk.device, now.acquired) == VK_NOT_READY)
		return false;
	if (Sys_DoubleTime () < tryagain)
		return false;
	if (!(surface || MakeSurface ()) || !MakeChain ())
		return false;
	++chainGeneration;
	return true;
}

// Whether the swapchain's size is still the window's: "suboptimal" is said for less, on every present of some systems.
static bool Fits (void)
{
	VkSurfaceCapabilitiesKHR caps;
	return vkGetPhysicalDeviceSurfaceCapabilitiesKHR (vk.gpu, surface, &caps) == VK_SUCCESS &&
		   (caps.currentExtent.width == UINT32_MAX || (caps.currentExtent.width == now.size.width && caps.currentExtent.height == now.size.height));
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The present.

static void DrawInto (qvk_image to, qvk_image picture, bool flipped)
{
	const qvk_image_desc  *from = qvk_image_info (picture), *d = qvk_image_info (to);
	const qvk_pass		   p = {.name = "the window's picture to the screen", .color = {{.image = to, .load = QVK_DISCARD}}, .flipped = flipped};
	const qvk_view		   view = {0};
	const bool			   same = (from->width == d->width && from->height == d->height) || picture.id == corners.id;
	qvk_block_picture	   block = {.Place = {0.f, 0.f, 1.f, 1.f}, .Part = {0.f, 0.f, 1.f, 1.f}, .Tint = {1.f, 1.f, 1.f, 1.f}};
	const bool			   was = vk_pipelines_patient (true);
	qvk_cmd				  *c = qvk_pass_begin (QVK_WINDOW, &p, 1);
	block.Picture_ = qvk_sample (picture, same ? QVK_NEAREST : QVK_LINEAR);
	if (c)
	{
		qvk_set_view (c, &view);
		qvk_draw (c, &(qvk_draw_desc) {.state = &wholepicture, .block = &block, .blocksize = sizeof (block), .count = 6});
		qvk_pass_end (c);
	}
	vk_pipelines_patient (was);
}

static void DrawHdr (qvk_image to)
{
	const qvk_pass p = {.name = "HDR display", .color = {{.image = to, .load = QVK_DISCARD}}, .flipped = true};
	const qvk_state state = {.program = QVK_FLAT_HDR_PRESENT, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};
	const qvk_view view = {0};
	const qvk_block_flat_hdr_present block = {
		.Map = {hdr.paper, hdr.top, now.output == QVK_HDR10 ? 1.f : 0.f, 0.f},
		.Curve = {hdr.gamma, hdr.whiten, hdr.knee, hdr.white}, .Src_ = qvk_sample (hdr.image, QVK_NEAREST)};
	const bool was = vk_pipelines_patient (true);
	qvk_cmd *c = qvk_pass_begin (QVK_WINDOW, &p, 1);
	if (c)
	{
		qvk_set_view (c, &view);
		qvk_draw (c, &(qvk_draw_desc) {.state = &state, .block = &block, .blocksize = sizeof (block), .count = 3});
		qvk_pass_end (c);
	}
	vk_pipelines_patient (was);
}

unsigned qvk_pair_capacity (unsigned want, unsigned *generation)
{
	// Reconfigure at the normal acquire boundary. Never touch in-flight
	// presents or create the swapchain from inside a recorded scene.
	nextExtra = q_min (want, (unsigned) QVK_MAX_GENERATED);
	*generation = chainGeneration;
	if (!window || vk_lost || !Compatible () || now.reserved < nextExtra)
		return 0;
	return qvk_pair_limit (nextExtra, now.batchLimit);
}

unsigned qvk_pair_shown (void)
{
	return partialGenerated + vk_pace_generated ();
}

bool qvk_pair_request (const qvk_pair *p)
{
	if (!window || vk_lost || !p->count || !Compatible () || p->count > qvk_pair_limit (QVK_MAX_GENERATED, now.batchLimit) || !p->real.id || !p->hudless.id)
		return false;
	for (unsigned n = 0; n < p->count; ++n)
		if (!p->generated[n].id)
			return false;
	requested = *p;
	return true;
}

void qvk_pair_draw (qvk_image to, const qvk_pair *p, unsigned index, bool pq)
{
	const bool made = index < p->count;
	const qvk_pass pass = {.name = "frame generation present", .color = {{.image = to, .load = QVK_DISCARD}}, .flipped = true};
	const qvk_state state = {.program = QVK_FRAME_GENERATION_PRESENT, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};
	const qvk_view view = {0};
	const qvk_block_frame_generation_present block = {
		.Params = {p->gain, made ? 1.f : 0.f, pq ? 1.f : 0.f, 0.f},
		.Real_ = qvk_sample (p->real, QVK_NEAREST),
		.Bare_ = qvk_sample (made ? p->hudless : p->real, QVK_NEAREST),
		.Made_ = qvk_sample (made ? p->generated[index] : p->real, QVK_NEAREST)};
	const bool was = vk_pipelines_patient (true);
	qvk_cmd *c = qvk_pass_begin (QVK_WINDOW, &pass, 1);
	if (c)
	{
		qvk_set_view (c, &view);
		qvk_draw (c, &(qvk_draw_desc) {.state = &state, .block = &block, .blocksize = sizeof (block), .count = 3});
		qvk_pass_end (c);
	}
	vk_pipelines_patient (was);
}

// Some desktops offer only FIFO. A zero-timeout acquire can succeed long before the display releases the
// image. A semaphore wait for that image on our graphics queue would then delay BOTH eyes of the next frame.
// Keep at most one such image, and draw the latest mirror when ownership actually arrives.
static VkResult PollMirror (uint32_t *index)
{
	if (!now.acquired)
	{
		const VkFenceCreateInfo info = {.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
		vk_must (vkCreateFence (vk.device, &info, NULL, &now.acquired), "vkCreateFence (mirror)");
	}
	if (!now.pending)
	{
		const VkResult r = vkAcquireNextImageKHR (vk.device, now.chain, 0, VK_NULL_HANDLE, now.acquired, &now.pendingImage);
		if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR)
			return r;
		now.acquiredResult = r;
		now.pending = true;
	}
	const VkResult r = vkWaitForFences (vk.device, 1, &now.acquired, VK_TRUE, 0);
	if (r != VK_SUCCESS)
		return r;
	vk_must (vkResetFences (vk.device, 1, &now.acquired), "vkResetFences (mirror)");
	now.pending = false;
	*index = now.pendingImage;
	return now.acquiredResult;
}

static VkResult Record (vk_present_image *item, const qvk_pair *p, unsigned n)
{
	const uint64_t patience = Mirror () ? 0 : PATIENCE; // a headset's frame never waits for the desktop
	const int	   w = nextwait;
	const bool	   recording = vk_recording;
	VkResult	   r;
	uint32_t	   i = 0;

	const bool poll = now.pending || (!patience && !p && !now.latency && now.how == VK_PRESENT_MODE_FIFO_KHR);
	if (poll)
		r = PollMirror (&i);
	else
	{
		vk_wait_for (waits[w].value); // normally four presents ago, except when testing several presents per frame
		r = vkAcquireNextImageKHR (vk.device, now.chain, patience, waits[w].got, VK_NULL_HANDLE, &i);
	}
	if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR)
		return r;
	if (!poll)
		nextwait = (nextwait + 1) % (int) countof (waits);
	vk_recording = false; // (nobody can open a file whose last pass draws into this window)
	if (p)
		qvk_pair_draw (now.shown[i].image, p, n, now.output == QVK_HDR10);
	else if (now.output != QVK_SDR && hdr.image.id)
		DrawHdr (now.shown[i].image);
	else
		DrawInto (now.shown[i].image, picture, true);
	if (watchpresent && now.watched && !capture.ticket && (!p || n == p->count))
	{
		const qvk_rect area = {0, 0, (int) now.size.width, (int) now.size.height};
		capture = (qvk_screen) {qvk_read_later (qvk_stream_cmd (QVK_WINDOW), now.shown[i].image, 0, 0, area, QVK_RGBA32F),
								area.w, area.h, now.output};
		watchpresent = false;
	}
	if (vk_window_watch && now.watched && !vk_window_ticket)
		vk_window_ticket = qvk_read_later (qvk_stream_cmd (QVK_WINDOW), now.shown[i].image, 0, 0, (qvk_rect) {0, 0, (int) now.size.width, (int) now.size.height}, QVK_RGBA8);
	vk_submit_shown (poll ? VK_NULL_HANDLE : waits[w].got, now.shown[i].drawn);
	vk_recording = recording;
	if (!poll)
		waits[w].value = vk_submitted ();
	*item = (vk_present_image) {now.shown[i].drawn, i, now.latency ? ++now.presentid : 0, now.presentQueue};
	return r;
}

static VkResult Show (const qvk_pair *p)
{
	vk_present_job job = {.chain = now.chain, .ready = vk_frame_timeline ()};
	VkResult r = VK_SUCCESS;
	// Very small swapchains still show the real frame. Never acquire more
	// images at once than this surface can guarantee.
	if (p && p->count + 1 > now.batchLimit)
		p = NULL;
	const unsigned count = p ? p->count + 1 : 1;
	for (unsigned n = 0; n < count; ++n)
	{
		vk_present_image *item = &job.images[n];
		const VkResult made = Record (item, p, n);
		if (made != VK_SUCCESS && made != VK_SUBOPTIMAL_KHR)
		{
			// A resize between two acquires must not leak the first image.
			for (unsigned i = 0; i < n; ++i)
			{
				const VkResult sent = vk_present_one (now.chain, &job.images[i], 0);
				if (sent == VK_ERROR_DEVICE_LOST)
					return sent;
				if (sent >= 0)
				{
					numbers.shown++;
					++partialGenerated; // the real frame is always acquired last
				}
			}
			return made;
		}
		if (made == VK_SUBOPTIMAL_KHR)
			r = made;
		if (!n)
			job.value = vk_submitted ();
	}
	job.frame = now.latency ? vk_reflex_handoff () : 0;
	if (p)
	{
		job.start = p->start;
		job.count = count;
		vk_thread_drain (); // (its presents wait for semaphores that these submits signal)
		vk_pace_submit (&job);
		return r;
	}
	// Even an IMMEDIATE present can be paced by the compositor. Keep it off the recording thread for a headset
	// mirror where we have a second queue. Reflex's markers need the same lock as its presents.
	if (vk.queue2 && !now.latency && Mirror ())
	{
		job.count = 1;
		vk_pace_submit (&job);
		return r;
	}
	// With vsync the wait for the display keeps the next frame's input fresh: here.
	if (vk_thread_on () && !mode.vsync)
	{
		vk_thread_present (now.chain, job.images, job.frame);
		return r;
	}
	const VkResult shown = vk_present_one (now.chain, job.images, job.frame);
	if (shown >= 0)
		numbers.shown++;
	return shown == VK_SUCCESS ? r : shown;
}

void qvk_window_finish (void)
{
	VkResult r = vk_pace_finish (&numbers.shown);
	if (vk_thread_presented (&r) && r >= 0)
		numbers.shown++;
	if (r == VK_ERROR_SURFACE_LOST_KHR)
		LoseSurface (r);
	else if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR)
		stale = r == VK_ERROR_OUT_OF_DATE_KHR || !Fits ();
	else if (r < 0)
		vk_must (r, "the window's present");
}

bool qvk_present (void)
{
	int tries;
	const qvk_pair pair = requested;
	requested = (qvk_pair) {0};
	extraImages = q_max (pair.count, nextExtra);
	nextExtra = 0;
	const unsigned generation = chainGeneration;
	if (!window || vk_lost)
		return false;
	qvk_window_image ();
	if (corners.id)
		DrawInto (picture, corners, false);
	// All else first: the screen's image holds back nothing but the draw into it.
	qvk_submit (QVK_WINDOW);
	if (!pair.count && !watchpresent && !vk_window_watch && Mirror () && vk_mirror_pending ())
	{
		numbers.skipped++;
		return false; // the previous image is still being presented, don't acquire another
	}
	qvk_window_finish ();
	for (tries = 0; tries < 2; tries++)
	{
		VkResult r;
		if (!Ready ())
			break;
		r = Show (pair.count && generation == chainGeneration ? &pair : NULL);
		if (r == VK_SUCCESS)
			return true;
		if (r == VK_SUBOPTIMAL_KHR)
		{
			stale = !Fits ();
			return true;
		}
		if (r == VK_NOT_READY || r == VK_TIMEOUT)
			break;
		if (r == VK_ERROR_SURFACE_LOST_KHR)
		{
			LoseSurface (r);
			break;
		}
		if (r != VK_ERROR_OUT_OF_DATE_KHR)
			vk_must (r, "the window's present");
		stale = true; // (at once, with the size that it has now)
	}
	numbers.skipped++;
	return false;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void qvk_window_suspend (void)
{
	// A loading frame may have presented before OpenXR started. Keep the surface for Ready ().
	const qvk_image_desc *d;
	if (vk_lost)
		return;
	// A lost surface can leave just the old picture. Keep a token already made at the new size.
	d = picture.id ? qvk_image_info (picture) : NULL;
	if (!now.chain && (!d || (d->width == mode.width && d->height == mode.height)))
		return;
	qvk_window_finish ();
	if (picture.id)
		qvk_image_destroy (&picture);
	DropChain (&now, false);
}

void qvk_window_set (const qvk_window_mode *m)
{
	if (m->width != mode.width || m->height != mode.height || m->vsync != mode.vsync || m->floating != mode.floating || m->output != mode.output)
		tryagain = 0.0; // (told each frame, mostly the same)
	mode = *m;
	mode.width = q_max (mode.width, 1);
	mode.height = q_max (mode.height, 1);
}

qvk_image qvk_window_image (void)
{
	const qvk_image_desc d = {
		.name = "window", .format = mode.floating ? QVK_RGBA16F : QVK_RGBA8, .width = mode.width, .height = mode.height, .use = QVK_DRAWN | QVK_COPIED};
	const float black[4] = {0.f, 0.f, 0.f, 1.f};
	if (qvk_image_ensure (&picture, &d))
		qvk_image_clear (picture, black); // (a frame that draws nothing is still shown)
	return picture;
}

vk_window_numbers vk_window_count (void)
{
	qvk_window_finish ();
	return numbers;
}

#if VK_DEVELOPER
static void Corners_f (void) // vk_window_corners: which way up is the picture that is shown? And a screenshot's?
{
	const qvk_image_desc d = {.name = "corners", .format = QVK_RGBA8, .width = VK_CORNERS_WIDTH, .height = VK_CORNERS_HEIGHT};
	byte				 rows[VK_CORNERS_WIDTH * VK_CORNERS_HEIGHT * 4];
	if (corners.id)
	{
		qvk_image_destroy (&corners);
		return;
	}
	vk_window_corners (rows);
	corners = qvk_image_create (&d);
	qvk_image_write (corners, 0, 0, (qvk_rect) {0, 0, d.width, d.height}, rows, 0);
}

static void Lose_f (void) // vk_window_lose: as if the system had taken the window's surface back
{
	vk_window_lose ();
	Con_Printf ("vk_window_test: the surface is lost\n");
}

static void Count_f (void)
{
	Con_Printf ("vk_window_test: %u swapchains, the last %dx%d %s; %u frames shown, %u left out, %u surfaces lost\n", numbers.chains, numbers.width, numbers.height,
				numbers.how ? numbers.how : "none", numbers.shown, numbers.skipped, numbers.lost);
}
#endif

void vk_window_lose (void)
{
	qvk_window_finish ();
	if (surface)
		LoseSurface (VK_ERROR_SURFACE_LOST_KHR);
	tryagain = 0.0;
}

void vk_window_open (const qvk_init_desc *d, bool bysdl)
{
	const VkSemaphoreCreateInfo semaphore = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
	int							i;
	memset (&numbers, 0, sizeof (numbers));
#if VK_DEVELOPER
	Cmd_AddCommand ("vk_window_corners", Corners_f);
	Cmd_AddCommand ("vk_window_lose", Lose_f);
	Cmd_AddCommand ("vk_window_count", Count_f);
#endif
	if (!d->window || !bysdl || !vk_has (VK_KHR_SWAPCHAIN_EXTENSION_NAME))
		return;
	window = (SDL_Window *) d->window;
	for (i = 0; i < (int) countof (waits); i++)
	{
		vk_must (vkCreateSemaphore (vk.device, &semaphore, NULL, &waits[i].got), "vkCreateSemaphore");
		vk_name (VK_OBJECT_TYPE_SEMAPHORE, (uint64_t) waits[i].got, "the screen's image is ours");
	}
	MakeSurface ();
}

void vk_window_close (void) // before the images: the device is idle
{
	int i;
	if (capture.ticket)
		qvk_read_free (capture.ticket);
	capture = (qvk_screen) {0};
	watchpresent = false;
	vk_pace_close ();
	requested = (qvk_pair) {0};
	extraImages = nextExtra = 0;
	hdr = (qvk_hdr) {0};
	DropChain (&now, true);
	vk_reflex_close ();
	if (surface)
		vkDestroySurfaceKHR (vk.instance, surface, NULL);
	for (i = 0; i < (int) countof (waits); i++)
		if (waits[i].got)
			vkDestroySemaphore (vk.device, waits[i].got, NULL);
	memset (waits, 0, sizeof (waits));
	surface = VK_NULL_HANDLE;
	window = NULL;
	nextwait = saidwhy = 0;
	stale = false;
	tryagain = 0.0;
	if (picture.id)
		qvk_image_destroy (&picture);
	if (corners.id)
		qvk_image_destroy (&corners);
}
