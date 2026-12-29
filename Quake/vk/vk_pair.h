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
// Install the benchmark's gap buffer, or NULL to stop. Returns the number written to the previous buffer.
unsigned qvk_pair_record (float *gaps, unsigned capacity);
#ifdef __cplusplus
}
#endif
