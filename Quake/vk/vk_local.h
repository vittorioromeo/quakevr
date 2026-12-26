// Quake/vk/vk_local.h -- what the core's own files share. Nobody outside Quake/vk includes it.
#pragma once
#include "vk_native.h"
#define VK_FRAMES 3
#define VK_FN(name) extern PFN_##name name;                    // vk_functions.inc: the ~160 functions that we use, loaded for the device (1.1: section 8)
#include "vk_functions.inc"
#undef VK_FN
typedef enum { VKM_GPU, VKM_UPLOAD /* mapped, device local where there is such */, VKM_READBACK /* cached */, VKM_TILE /* lazily allocated */ } vk_memkind;
typedef struct { VkDeviceMemory memory; VkDeviceSize ofs, size; void *mapped; uint32_t block; } vk_memory;
typedef struct {
    qvk_image_desc desc; char name[48]; uint32_t generation; bool ours, lost /* its content was dropped: sampling it is an error */;
    VkImage image; VkFormat format; vk_memory mem; qvk_tex whole; // its place in the table, sampler 0
    VkImageLayout home;                                        // outside passes: READ_ONLY_OPTIMAL; GENERAL with QVK_STORED; a wrapped one's `outside`
    VkPipelineStageFlags2 readers;                             // who waits for its writers: fragment and compute, vertex too with QVK_IN_VERTEX
    uint64_t usedframe, madeframe;
} vk_image_slot;
typedef struct { char name[48]; uint32_t generation, size; VkBuffer buffer; vk_memory mem; uint64_t usedframe; } vk_buffer_slot;
struct qvk_cmd {
    VkCommandBuffer cb; qvk_stream stream; qvk_pass chain[4]; int step, steps; bool open;
    VkRenderPass renderpass; uint32_t signature;               // the part of a pipeline's key that the pass gives
    VkPipelineStageFlags2 wrotestages; VkAccessFlags2 wrote;   // not yet waited for: by dispatches, copies, and by draws whose shaders store (taken up at the pass's end)
    const qvk_view *view; uint32_t viewsets[QVK_VIEW_BLOCKS];  // offsets last bound
    struct { VkPipeline pipeline; uint32_t dynamic[8]; uint64_t set2; float push[32]; } sent; // what the command buffer already has
};
extern qvk_native vk;                                          // vk_device.c, with vk_caps, the limits and `bool vk_validating`
extern qvk_caps vk_caps;
extern VkPhysicalDeviceLimits vk_limits;
bool             vk_alloc (const VkMemoryRequirements *need, vk_memkind kind, bool linear, const char *name, vk_memory *out); // vk_memory.c
void             vk_free (vk_memory *m);                       // at once: deferred ones go through vk_defer
vk_image_slot   *vk_image (qvk_image i);                       // vk_image.c; NULL and an error for a stale handle
VkImageView      vk_image_view (qvk_image i, const qvk_view_of *v, bool attachment);
extern VkDescriptorSetLayout vk_table_layout; extern VkDescriptorSet vk_table;                                               // set 1
VkBuffer         vk_buffer (qvk_range r, VkDeviceSize *ofs);   // vk_buffer.c; an empty range: the empty buffer
VkCommandBuffer  vk_uploads (void);                            // vk_frame.c: the hidden stream before BEFORE
qvk_range        vk_staging (uint32_t size);
void             vk_defer (void (*fn) (uint64_t a, uint64_t b), uint64_t a, uint64_t b); // when this frame's value is reached
void             vk_image_to (qvk_cmd *c, qvk_image i, VkImageLayout layout, VkPipelineStageFlags2 stage, VkAccessFlags2 access); // for copies
void             vk_image_home (qvk_cmd *c, qvk_image i, VkPipelineStageFlags2 stage, VkAccessFlags2 wrote);
void             vk_settle (qvk_cmd *c);                       // one memory barrier for `wrote`: before a pass, a dispatch, a copy, at a stream's end
uint64_t         vk_done (void);                               // the timeline's value now
typedef struct { const char *name; const uint32_t *code[2]; uint32_t size[2]; uint8_t stages; uint16_t blocksize, storage, written, images, fields; uint32_t firstfield; } vk_program;
const vk_program *vk_programs (int *count);                    // vk_pack.c. fields: the block's textures (offset, kind, number type, stage), for the dummies and the checker
VkPipeline       vk_pipeline (const qvk_cmd *c, const qvk_state *s);    // vk_pipeline.c; 0: not there yet, the draw is left out and logged
VkPipeline       vk_compute (uint16_t program);
VkPipelineLayout vk_layout (void);                             // vk_descriptor.c: one for all programs
void             vk_check_draw (qvk_cmd *c, const qvk_draw_desc *d);    // vk_check.c, developer builds
void             vk_check_dispatch (qvk_cmd *c, const qvk_dispatch_desc *d);
void             vk_check_pass (qvk_cmd *c, bool begin);       // also fills what was dropped with pink
void             vk_error (const char *fmt, ...);              // names the open pass and the last program
void             vk_query_reset (int frame);                   // vk_query.c, when a frame opens; and a pass's two timestamps:
void             vk_pass_time (qvk_cmd *c, bool begin);
VkResult         vk_queue_submit (const VkSubmitInfo2 *s);     // vk_device.c: under the lock; device lost: the report, then the end
