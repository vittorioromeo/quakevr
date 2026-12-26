// Vulkan latency controls shared with the host's frame pacing and diagnostics.
#pragma once
#include "qvk.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int frames;
    double sim_to_present, sim_to_gpu_end, gpu_render;
} qvk_latency;
const char *qvk_reflex_reason (void);
void qvk_reflex_set (unsigned mode, unsigned limit_us);
unsigned qvk_reflex_active (void);
bool qvk_reflex_wait (uint64_t id);
bool qvk_reflex_mark (int marker);
qvk_latency qvk_reflex_timings (uint64_t first);
#ifdef __cplusplus
}
#endif
