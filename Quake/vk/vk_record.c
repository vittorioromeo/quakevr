#include "../q_stdinc.h"
#include "vk_core.h"
bool vk_recording;
void vk_record_pass (qvk_cmd *c, bool begin) { (void) c, (void) begin; }
void vk_record_stencil (qvk_cmd *c, uint8_t stencil) { (void) c, (void) stencil; }
void vk_record_draw (qvk_cmd *c, const qvk_draw_desc *d) { (void) c, (void) d; }
void vk_record_dispatch (qvk_cmd *c, const qvk_dispatch_desc *d) { (void) c, (void) d; }
