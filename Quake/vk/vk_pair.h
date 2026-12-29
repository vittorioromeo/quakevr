// Generated pictures, in display order, followed by the real one.
// All image handles remain owned by the game. The window consumes these
// requests on the render thread before it queues the presents.
#pragma once
#include "qvk.h"
#ifdef __cplusplus
extern "C" {
#endif

enum { QVK_MAX_GENERATED = 3 };
typedef struct {
	qvk_image real, hudless, generated[QVK_MAX_GENERATED];
	unsigned count; // excludes the real frame
	double start; // benchmark only, after the Reflex wait and before simulation
	float gain; // inverse of the normalisation used by NGX
	double spacing; // seconds between presents
} qvk_pair;
typedef struct {
	unsigned real, generated;
	double meanGapMs, spreadGapMs, meanGenToRealMs, meanRealToGenMs, meanCallMs;
	double heldSeconds;
} qvk_pair_stats;

// Desired extra images versus those the current swapchain can actually supply.
static inline unsigned qvk_pair_limit (unsigned want, unsigned batch)
{
	return !batch ? 0 : want < batch ? want : batch - 1;
}
unsigned qvk_pair_capacity (unsigned want, unsigned *generation);
unsigned qvk_pair_shown (void);
bool qvk_pair_request (const qvk_pair *p);
void qvk_pair_draw (qvk_image to, const qvk_pair *p, unsigned index, bool pq);
qvk_pair_stats qvk_pair_measure (bool reset);
// The caller owns the buffers. The worker has sole access from installation until qvk_pair_record (NULL) returns.
typedef struct {
	float *gaps, *latencies;
	unsigned gapCapacity, latencyCapacity, gapCount, latencyCount;
} qvk_pair_samples;
void qvk_pair_record (qvk_pair_samples *samples);
#ifdef __cplusplus
}
#endif
