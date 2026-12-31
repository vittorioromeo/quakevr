// Quake/vk/vk_native.h -- raw handles. Included by vr_backend_openxr*.cpp, vk_ngx.cpp, vk_reflex.c, vr_tracy.cpp and vk/*.c alone.
#pragma once
#include "qvk.h"
#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES                                       // every function is one of vk_functions.inc's pointers
#endif
#include "vulkan/vulkan_core.h"                                // vr/external/vulkan: one set of headers for all platforms
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { VkInstance instance; VkPhysicalDevice gpu; VkDevice device; VkQueue queue, queue2; uint32_t family; PFN_vkGetInstanceProcAddr getproc; bool xr_instance, xr_device; } qvk_native;
const qvk_native *qvk_native_device (void);
bool qvk_native_extension (bool device, const char *name); // for runtimes started after video init
uint64_t qvk_native_completed_frame (void);                // all commands and deferred destructions through this frame are finished
typedef struct {                                               // set before qvk_init by whoever must have a say in the device (OpenXR, NGX, Reflex): several, all heard
    VkResult (*make_instance) (void *ctx, const VkInstanceCreateInfo *ci, VkInstance *out);          // NULL: ours
    VkPhysicalDevice (*pick) (void *ctx, VkInstance instance);                                       // NULL: discrete first
    VkResult (*make_device) (void *ctx, VkPhysicalDevice gpu, const VkDeviceCreateInfo *ci, VkDevice *out); // NULL: ours
    int (*extensions) (void *ctx, bool device, const char **names, int max);                         // wanted, not required
    void *ctx;
    bool xr_vulkan2; // creation callbacks use XR_KHR_vulkan_enable2
} qvk_device_hooks;
void            qvk_device_hooks_add (const qvk_device_hooks *h);
void            qvk_device_hooks_remove (void *ctx); // discard a pending registration before its context dies
qvk_image       qvk_image_wrap (VkImage image, const qvk_image_desc *d, VkFormat create, VkImageLayout outside); // a runtime's image: handed over and given back in `outside`.
                                                               // d->use as its swapchain was made: without QVK_TILE_READ a chain that reads it is refused. Drawn into by flipped passes alone
void            qvk_image_unwrap (qvk_image *i);               // its views die when the frames that use it are done; the runtime's swapchain after that
VkImage         qvk_native_image (qvk_image i, VkFormat *format);
VkImageView     qvk_native_view (qvk_image i, const qvk_view_of *v);
VkCommandBuffer qvk_native_begin (qvk_cmd *c, const qvk_image *reads, int numreads, const qvk_image *writes, int numwrites); // reads sampled, writes GENERAL; outside passes
void            qvk_native_end (qvk_cmd *c);                   // whatever it bound is forgotten
void            qvk_queue_lock (void);                         // round every call of a runtime or a vendor that may use the queue, and round our submits
void            qvk_queue_unlock (void);
void            qvk_queue_hold (void);                         // the lock alone: for a call that uses the queue but needs nothing of what was submitted before
// fn on the recording thread, after all that was submitted before it; it takes the lock itself, and ctx stays until it is done. Its place, for the wait.
// 0: no such thread (-vknothread), or not asked by the main one: nothing was done.
uint64_t        qvk_queue_later (void (*fn) (void *ctx), void *ctx);
void            qvk_queue_later_wait (uint64_t place);         // until that one is done
#ifdef __cplusplus
}
#endif
