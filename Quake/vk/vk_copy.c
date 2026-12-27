// Quake/vk/vk_copy.c -- copies between images, scaled copies, mip levels, and images read back while the game goes on: a ticket now, its
// rows a few frames later, in the very memory that the GPU wrote.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_record.h"

#define TICKETS		64
#define TICKET_BITS 8	// of a ticket: its place + 1; above them the place's count of tickets
#define IDLE_FRAMES 240 // after which a free place gives its buffer back

typedef struct {
	const char	  *what; // the caller, for errors
	qvk_image	   image;
	vk_image_slot *slot;
	int			   level, layer, w, h;
} side_t; // one side of a copy
typedef enum { FROM, TO, READ /* a runtime's image too */ } use_t;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// What may be copied.

static bool Outside (qvk_cmd *c, const char *what)
{
	if (c->open)
	{
		vk_error ("%s: the pass \"%s\" of its stream is open. Copies go before a pass or after its end", what, c->chain[c->step].name);
		return false;
	}
	vk_stream_begin (c);
	return true;
}

static bool Side (side_t *s, const char *what, qvk_image i, int level, int layer, qvk_rect r, use_t use)
{
	const qvk_image_desc *d;
	const char			 *why = NULL;
	int					  depth, layers;
	*s = (side_t) {what, i, vk_image (i), level, layer, 0, 0};
	if (!s->slot)
		return false;
	d = &s->slot->desc;
	if (!s->slot->ours && use != READ)
		why = "is a runtime's, whose rows are the other way up: draw into it with a flipped pass";
	else if (d->use & QVK_TILE)
		why = "lives in the tile: it is gone when its pass ends";
	else if (!s->slot->ours && !(d->use & QVK_COPIED))
		why = "wasn't made for copies by its runtime";
	else if (use != TO && s->slot->lost)
		why = "was dropped by its last pass (QVK_DROP): there is nothing to copy";
	if (why)
	{
		vk_error ("%s: \"%s\" %s", what, s->slot->name, why);
		return false;
	}
	vk_image_level_size (d, level, &s->w, &s->h, &depth);
	layers = d->kind == QVK_3D ? depth : vk_image_layers (d);
	if (level < 0 || level >= d->levels || layer < 0 || layer >= layers || r.x < 0 || r.y < 0 || r.w < 1 || r.h < 1 || r.x + r.w > s->w || r.y + r.h > s->h)
	{
		vk_error ("%s: \"%s\" (%dx%d, %d levels, %d layers) has no part %d %d %dx%d at level %d, layer %d", what, s->slot->name, d->width, d->height, d->levels, layers, r.x,
				  r.y, r.w, r.h, level, layer);
		return false;
	}
	return true;
}

static VkImageAspectFlags Aspects (qvk_format f)
{
	return f < QVK_D16 ? VK_IMAGE_ASPECT_COLOR_BIT : VK_IMAGE_ASPECT_DEPTH_BIT | (vk_has_stencil (f) ? VK_IMAGE_ASPECT_STENCIL_BIT : 0);
}

static VkImageSubresourceLayers Layers (const side_t *s)
{
	return (VkImageSubresourceLayers) {Aspects (s->slot->desc.format), (uint32_t) s->level, s->slot->desc.kind == QVK_3D ? 0 : (uint32_t) s->layer, 1};
}

static VkOffset3D At (const side_t *s, int x, int y) { return (VkOffset3D) {x, y, s->slot->desc.kind == QVK_3D ? s->layer : 0}; }

static bool Overlap (const side_t *a, qvk_rect r, const side_t *b, qvk_rect q)
{
	return a->image.id == b->image.id && a->level == b->level && a->layer == b->layer && r.x < q.x + q.w && q.x < r.x + r.w && r.y < q.y + q.h && q.y < r.y + r.h;
}

// Both sides in the layouts of a copy, an image that is both in the one that serves both; and home again.
static void Open (qvk_cmd *c, const side_t *to, const side_t *from, VkPipelineStageFlags2 stage, VkImageLayout *tolayout, VkImageLayout *fromlayout)
{
	if (to->image.id == from->image.id)
	{
		*tolayout = *fromlayout = VK_IMAGE_LAYOUT_GENERAL;
		vk_image_to (c, to->image, VK_IMAGE_LAYOUT_GENERAL, stage, VK_ACCESS_2_TRANSFER_READ_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT);
		return;
	}
	*tolayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
	*fromlayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
	vk_image_to (c, from->image, *fromlayout, stage, VK_ACCESS_2_TRANSFER_READ_BIT);
	vk_image_to (c, to->image, *tolayout, stage, VK_ACCESS_2_TRANSFER_WRITE_BIT);
}

static void Close (qvk_cmd *c, const side_t *to, const side_t *from, VkPipelineStageFlags2 stage)
{
	if (to->image.id != from->image.id)
		vk_image_home (c, from->image, stage, 0);
	vk_image_home (c, to->image, stage, VK_ACCESS_2_TRANSFER_WRITE_BIT);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Copies.

static const char *const kindnames[] = {"a 2D image", "a 2D array", "a cube", "a 3D image"};

void qvk_copy (qvk_cmd *c, qvk_image toimage, int tolevel, int tolayer, int x, int y, qvk_image fromimage, int fromlevel, int fromlayer, qvk_rect part)
{
	const char	  *what = "qvk_copy";
	const qvk_rect there = {x, y, part.w, part.h};
	side_t		   to, from;
	VkImageLayout  tolayout, fromlayout;
	VkExtent3D	   extent;
	int			   tosamples, fromsamples;
	if (!Outside (c, what) || !Side (&from, what, fromimage, fromlevel, fromlayer, part, FROM) || !Side (&to, what, toimage, tolevel, tolayer, there, TO))
		return;
	tosamples = to.slot->desc.samples;
	fromsamples = from.slot->desc.samples;
	if (to.slot->desc.format != from.slot->desc.format)
	{
		vk_error ("%s: \"%s\" and \"%s\" have two formats (%d and %d): qvk_scale converts", what, to.slot->name, from.slot->name, to.slot->desc.format, from.slot->desc.format);
		return;
	}
	if (tosamples != fromsamples && (tosamples > 1 || from.slot->desc.format >= QVK_D16))
	{
		vk_error ("%s: \"%s\" has %d samples, \"%s\" %d: only colour can be resolved, into one sample", what, to.slot->name, tosamples, from.slot->name, fromsamples);
		return;
	}
	if (Overlap (&to, there, &from, part))
	{
		vk_error ("%s: a part of \"%s\" onto itself (level %d, layer %d)", what, to.slot->name, tolevel, tolayer);
		return;
	}
	vk_check_image (c, fromimage, fromlevel, fromlayer, &part, VK_READS, what);
	vk_check_image (c, toimage, tolevel, tolayer, &there, VK_WRITES, what);
	if (vk_recording)
		vk_record_copy (c, toimage, tolevel, tolayer, there, fromimage, fromlevel, fromlayer, part, VKR_COPY);
	extent = (VkExtent3D) {(uint32_t) part.w, (uint32_t) part.h, 1};
	if (tosamples == fromsamples)
	{
		const VkImageCopy2 region = {.sType = VK_STRUCTURE_TYPE_IMAGE_COPY_2,
									 .srcSubresource = Layers (&from),
									 .srcOffset = At (&from, part.x, part.y),
									 .dstSubresource = Layers (&to),
									 .dstOffset = At (&to, x, y),
									 .extent = extent};
		VkCopyImageInfo2   info = {
			  .sType = VK_STRUCTURE_TYPE_COPY_IMAGE_INFO_2, .srcImage = from.slot->image, .dstImage = to.slot->image, .regionCount = 1, .pRegions = &region};
		Open (c, &to, &from, VK_PIPELINE_STAGE_2_COPY_BIT, &tolayout, &fromlayout);
		info.srcImageLayout = fromlayout;
		info.dstImageLayout = tolayout;
		vkCmdCopyImage2 (c->cb, &info);
		Close (c, &to, &from, VK_PIPELINE_STAGE_2_COPY_BIT);
	}
	else
	{
		const VkImageResolve2 region = {.sType = VK_STRUCTURE_TYPE_IMAGE_RESOLVE_2,
										.srcSubresource = Layers (&from),
										.srcOffset = At (&from, part.x, part.y),
										.dstSubresource = Layers (&to),
										.dstOffset = At (&to, x, y),
										.extent = extent};
		VkResolveImageInfo2	  info = {
			  .sType = VK_STRUCTURE_TYPE_RESOLVE_IMAGE_INFO_2, .srcImage = from.slot->image, .dstImage = to.slot->image, .regionCount = 1, .pRegions = &region};
		Open (c, &to, &from, VK_PIPELINE_STAGE_2_RESOLVE_BIT, &tolayout, &fromlayout);
		info.srcImageLayout = fromlayout;
		info.dstImageLayout = tolayout;
		vkCmdResolveImage2 (c->cb, &info);
		Close (c, &to, &from, VK_PIPELINE_STAGE_2_RESOLVE_BIT);
	}
}

// Rows into any image of one sample, with depth too, which qvk_image_write doesn't: self-tests and the replayer. `as`: the rows'
// format, NONE for the image's own; R8UI for an image with a stencil means that.
void vk_image_plant (qvk_cmd *c, qvk_image i, int level, int layer, qvk_format as, const void *rows)
{
	const char				*what = "vk_image_plant";
	const VkPipelineStageFlags2 stage = VK_PIPELINE_STAGE_2_COPY_BIT;
	VkBufferImageCopy2		 part = {.sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2};
	VkCopyBufferToImageInfo2 info = {
		.sType = VK_STRUCTURE_TYPE_COPY_BUFFER_TO_IMAGE_INFO_2, .dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, .regionCount = 1, .pRegions = &part};
	side_t	   s;
	qvk_format raw;
	qvk_range  r;
	bool	   stencil;
	if (!Outside (c, what) || !Side (&s, what, i, level, layer, (qvk_rect) {0, 0, 1, 1}, TO))
		return;
	stencil = as == QVK_R8UI && vk_has_stencil (s.slot->desc.format);
	raw = stencil ? QVK_R8UI : s.slot->desc.format;
	if (raw == QVK_D32F_S8 || (raw == QVK_D24_S8 && s.slot->format != VK_FORMAT_D24_UNORM_S8_UINT))
		raw = QVK_D32F;
	r = qvk_upload (NULL, vk_texel_bytes (raw) * (uint32_t) s.w * (uint32_t) s.h);
	vk_convert (as ? as : s.slot->desc.format, rows, raw, qvk_ptr (r), (uint32_t) s.w * (uint32_t) s.h);
	vk_check_image (c, i, level, layer, NULL, VK_WRITES, what);
	if (vk_recording)
		vk_record_left_out ("vk_image_plant");
	part.imageSubresource = Layers (&s);
	if (raw != s.slot->desc.format || raw >= QVK_D16)
		part.imageSubresource.aspectMask = stencil ? VK_IMAGE_ASPECT_STENCIL_BIT : VK_IMAGE_ASPECT_DEPTH_BIT;
	part.imageOffset = At (&s, 0, 0);
	part.imageExtent = (VkExtent3D) {(uint32_t) s.w, (uint32_t) s.h, 1};
	info.srcBuffer = vk_buffer (r, &part.bufferOffset);
	info.dstImage = s.slot->image;
	vk_image_to (c, i, info.dstImageLayout, stage, VK_ACCESS_2_TRANSFER_WRITE_BIT);
	vkCmdCopyBufferToImage2 (c->cb, &info);
	vk_image_home (c, i, stage, VK_ACCESS_2_TRANSFER_WRITE_BIT);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Scaled copies: blits.

static VkFormatFeatureFlags features[QVK_FMT_COUNT]; // of the optimal tiling; 0: not asked yet

static VkFormatFeatureFlags Features (qvk_format f)
{
	VkFormatProperties2 p = {.sType = VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_2};
	if (!features[f])
	{
		vkGetPhysicalDeviceFormatProperties2 (vk.gpu, vk_format (f), &p);
		features[f] = p.formatProperties.optimalTilingFeatures;
	}
	return features[f];
}

static int NumberOf (qvk_format f)
{
	return f == QVK_R8UI || f == QVK_R32UI || f == QVK_RG32UI || f == QVK_RGBA32UI ? 1 : f == QVK_RGBA16I ? 2 : f >= QVK_D16 ? 3 + f : 0;
}

bool vk_can_scale (qvk_format to, qvk_format from, bool linear)
{
	const VkFormatFeatureFlags read = VK_FORMAT_FEATURE_BLIT_SRC_BIT | (linear ? VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT : 0);
	return NumberOf (to) == NumberOf (from) && (!linear || !NumberOf (from)) && (Features (from) & read) == read && Features (to) & VK_FORMAT_FEATURE_BLIT_DST_BIT;
}

static bool CanScale (const char *what, const side_t *to, const side_t *from, bool linear)
{
	const char *why = NULL;
	if (to->slot->desc.samples > 1 || from->slot->desc.samples > 1)
		why = "one of them has several samples: resolve first (qvk_copy)";
	else if (NumberOf (to->slot->desc.format) != NumberOf (from->slot->desc.format))
		why = "one is of whole numbers or depth and the other isn't";
	else if (linear && NumberOf (from->slot->desc.format))
		why = "whole numbers and depth have no linear filter";
	else if (!vk_can_scale (to->slot->desc.format, from->slot->desc.format, linear))
		why = "this device can't scale such a format";
	if (why)
		vk_error ("%s: \"%s\" (format %d) from \"%s\" (format %d): %s", what, to->slot->name, to->slot->desc.format, from->slot->name, from->slot->desc.format, why);
	return !why;
}

static void Blit (VkCommandBuffer cb, VkImage to, VkImageLayout tolayout, VkImage from, VkImageLayout fromlayout, const VkImageBlit2 *region, bool linear)
{
	const VkBlitImageInfo2 info = {.sType = VK_STRUCTURE_TYPE_BLIT_IMAGE_INFO_2,
								   .srcImage = from,
								   .srcImageLayout = fromlayout,
								   .dstImage = to,
								   .dstImageLayout = tolayout,
								   .regionCount = 1,
								   .pRegions = region,
								   .filter = linear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST};
	vkCmdBlitImage2 (cb, &info);
}

static void Corners (VkOffset3D out[2], const side_t *s, qvk_rect r)
{
	out[0] = At (s, r.x, r.y);
	out[1] = (VkOffset3D) {r.x + r.w, r.y + r.h, out[0].z + 1};
}

void qvk_scale (qvk_cmd *c, qvk_image toimage, int tolevel, int tolayer, qvk_rect tr, qvk_image fromimage, int fromlevel, int fromlayer, qvk_rect fr, bool linear)
{
	const char	 *what = "qvk_scale";
	side_t		  to, from;
	VkImageLayout tolayout, fromlayout;
	VkImageBlit2  region = {.sType = VK_STRUCTURE_TYPE_IMAGE_BLIT_2};
	if (!Outside (c, what) || !Side (&from, what, fromimage, fromlevel, fromlayer, fr, FROM) || !Side (&to, what, toimage, tolevel, tolayer, tr, TO) ||
		!CanScale (what, &to, &from, linear))
		return;
	if ((to.slot->desc.kind == QVK_3D) != (from.slot->desc.kind == QVK_3D))
	{
		vk_error ("%s: \"%s\" is %s, \"%s\" %s", what, to.slot->name, kindnames[to.slot->desc.kind], from.slot->name, kindnames[from.slot->desc.kind]);
		return;
	}
	if (Overlap (&to, tr, &from, fr))
	{
		vk_error ("%s: a part of \"%s\" onto itself (level %d, layer %d)", what, to.slot->name, tolevel, tolayer);
		return;
	}
	vk_check_image (c, fromimage, fromlevel, fromlayer, &fr, VK_READS, what);
	vk_check_image (c, toimage, tolevel, tolayer, &tr, VK_WRITES, what);
	if (vk_recording)
		vk_record_copy (c, toimage, tolevel, tolayer, tr, fromimage, fromlevel, fromlayer, fr, linear ? VKR_SCALE_LINEAR : VKR_SCALE);
	region.srcSubresource = Layers (&from);
	region.dstSubresource = Layers (&to);
	Corners (region.srcOffsets, &from, fr);
	Corners (region.dstOffsets, &to, tr);
	Open (c, &to, &from, VK_PIPELINE_STAGE_2_BLIT_BIT, &tolayout, &fromlayout);
	Blit (c->cb, to.slot->image, tolayout, from.slot->image, fromlayout, &region, linear);
	Close (c, &to, &from, VK_PIPELINE_STAGE_2_BLIT_BIT);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Mip levels: each from the one above it. The image is in the layout of a source; a level leaves it while it is written.

static VkImageMemoryBarrier2 LevelTo (VkImage image, VkImageSubresourceRange range, bool write)
{
	return (VkImageMemoryBarrier2) {
		.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
		.srcStageMask = VK_PIPELINE_STAGE_2_BLIT_BIT,
		.srcAccessMask = write ? 0 : VK_ACCESS_2_TRANSFER_WRITE_BIT,
		.dstStageMask = VK_PIPELINE_STAGE_2_BLIT_BIT,
		.dstAccessMask = write ? VK_ACCESS_2_TRANSFER_WRITE_BIT : VK_ACCESS_2_TRANSFER_READ_BIT,
		.oldLayout = write ? VK_IMAGE_LAYOUT_UNDEFINED : VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, // (its old content isn't needed)
		.newLayout = write ? VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
		.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
		.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
		.image = image,
		.subresourceRange = range,
	};
}

void qvk_mips (qvk_cmd *c, qvk_image i, int layer)
{
	const char			   *what = "qvk_mips";
	const vk_image_slot	   *slot = vk_image (i);
	const int				one = q_max (layer, 0);
	const qvk_image_desc   *d;
	VkImageSubresourceRange range;
	side_t					s;
	int						level;
	if (!slot || !Outside (c, what) || !Side (&s, what, i, 0, one, (qvk_rect) {0, 0, 1, 1}, FROM))
		return;
	d = &slot->desc;
	if (layer >= 0 && d->kind == QVK_3D)
	{
		vk_error ("%s: \"%s\" is a 3D image, whose levels are made of all slices: layer -1", what, slot->name);
		return;
	}
	if (d->levels < 2 || !CanScale (what, &s, &s, true))
		return;
	vk_check_image (c, i, 0, layer, NULL, VK_READS, what);
	for (level = 1; level < d->levels; level++)
		vk_check_image (c, i, level, layer, NULL, VK_WRITES, what);
	if (vk_recording)
		vk_record_mips (c, i, layer);
	range = (VkImageSubresourceRange) {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, (uint32_t) one, layer < 0 ? (uint32_t) vk_image_layers (d) : 1};
	vk_image_to (c, i, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_PIPELINE_STAGE_2_BLIT_BIT, VK_ACCESS_2_TRANSFER_READ_BIT);
	for (level = 1; level <= d->levels; level++)
	{ // the level before can be read now, this one written: one barrier for both
		VkImageMemoryBarrier2  b[2];
		const VkDependencyInfo dep = {
			.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .imageMemoryBarrierCount = level > 1 && level < d->levels ? 2 : 1, .pImageMemoryBarriers = b};
		VkImageBlit2 region = {.sType = VK_STRUCTURE_TYPE_IMAGE_BLIT_2};
		int			 n = 0, w, h, depth;
		if (level > 1)
		{
			range.baseMipLevel = (uint32_t) level - 1;
			b[n++] = LevelTo (slot->image, range, false);
		}
		if (level < d->levels)
		{
			range.baseMipLevel = (uint32_t) level;
			b[n++] = LevelTo (slot->image, range, true);
		}
		vkCmdPipelineBarrier2 (c->cb, &dep);
		if (level == d->levels)
			break;
		vk_image_level_size (d, level - 1, &w, &h, &depth);
		region.srcSubresource = (VkImageSubresourceLayers) {VK_IMAGE_ASPECT_COLOR_BIT, (uint32_t) level - 1, range.baseArrayLayer, range.layerCount};
		region.srcOffsets[1] = (VkOffset3D) {w, h, depth};
		vk_image_level_size (d, level, &w, &h, &depth);
		region.dstSubresource = (VkImageSubresourceLayers) {VK_IMAGE_ASPECT_COLOR_BIT, (uint32_t) level, range.baseArrayLayer, range.layerCount};
		region.dstOffsets[1] = (VkOffset3D) {w, h, depth};
		Blit (c->cb, slot->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, slot->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, &region, true);
	}
	vk_image_home (c, i, VK_PIPELINE_STAGE_2_BLIT_BIT, 0);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Reading back later. A place keeps its buffer for the next ticket: a gate's picture is 33.5 MB, too much to allocate in a frame.

typedef enum { T_FREE, T_COPYING, T_READY, T_LEFT /* freed before its copy was done */ } ticketstate_t;

typedef struct {
	ticketstate_t state;
	uint32_t	  count; // of the tickets that had this place
	qvk_buffer	  buf;
	uint32_t	  size;
	byte	 *rows; // in the buffer's memory
	void		 *converted;
	qvk_format	  raw, as;
	uint32_t	  texels, flipRows;
	uint64_t	  frame; // T_READY: since when; T_FREE: the last use
	double		  time;
	bool		  told;
	char		  name[48];
} ticket_t;

static ticket_t tickets[TICKETS];
double			vk_ticketpatience = 20.0; // seconds (and 1000 frames) that a ticket may lie about before it is an error

static void Arrived (uint64_t place, uint64_t count)
{
	ticket_t *t = &tickets[place];
	if (t->count != (uint32_t) count) // (the core was closed since)
		return;
	t->state = t->state == T_LEFT ? T_FREE : T_READY;
	t->frame = qvk_frame_number ();
	t->time = Sys_DoubleTime ();
}

static ticket_t *NewTicket (uint32_t size)
{
	ticket_t *best = NULL, *empty = NULL;
	int		  k;
	for (k = 0; k < TICKETS; k++)
	{
		ticket_t *t = &tickets[k];
		if (t->state != T_FREE)
			continue;
		if (!t->buf.id)
			empty = empty ? empty : t;
		else if (t->size >= size && t->size / 4 <= size && (!best || t->size < best->size))
			best = t;
	}
	if (best)
		return best;
	for (k = 0; k < TICKETS && !empty; k++)
		if (tickets[k].state == T_FREE)
		{
			qvk_buffer_destroy (&tickets[k].buf);
			empty = &tickets[k];
		}
	if (!empty)
		return NULL;
	empty->buf = vk_chunk_create ("read back later", size, VKM_READBACK);
	empty->size = size;
	empty->rows = vk_buffer_slot_of (empty->buf, "read back later")->mem.mapped;
	return empty;
}

static ticket_t *TicketOf (uint32_t ticket, const char *what)
{
	const uint32_t place = (ticket & ((1u << TICKET_BITS) - 1)) - 1;
	ticket_t	  *t = place < TICKETS ? &tickets[place] : NULL;
	if (t && t->count << TICKET_BITS >> TICKET_BITS == ticket >> TICKET_BITS && (t->state == T_COPYING || t->state == T_READY))
		return t;
	vk_error ("%s: ticket %x isn't out%s%s%s", what, ticket, t ? " (its place had \"" : "", t ? t->name : "", t ? "\" last)" : "");
	return NULL;
}

uint32_t qvk_read_later (qvk_cmd *c, qvk_image i, int level, int layer, qvk_rect r, qvk_format as)
{
	const char				*what = "qvk_read_later";
	const vk_image_slot		*slot = vk_image (i);
	const qvk_image_desc	*d;
	const VkMemoryBarrier2	 toHost = {.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
									   .srcStageMask = VK_PIPELINE_STAGE_2_COPY_BIT,
									   .srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,
									   .dstStageMask = VK_PIPELINE_STAGE_2_HOST_BIT,
									   .dstAccessMask = VK_ACCESS_2_HOST_READ_BIT};
	const VkDependencyInfo	 dep = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = &toHost};
	VkCopyImageToBufferInfo2 info = {.sType = VK_STRUCTURE_TYPE_COPY_IMAGE_TO_BUFFER_INFO_2, .srcImageLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL};
	VkBufferImageCopy2 part = {.sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2};
	VkDeviceSize			 ofs;
	side_t					 s;
	ticket_t				*t;
	bool					 depth, stencil, top;
	if (!slot || !Outside (c, what) || !Side (&s, what, i, level, layer, r, READ))
		return 0;
	top = !slot->ours; // a runtime's: its first row is the picture's top
	d = &slot->desc;
	if (d->samples > 1)
	{
		vk_error ("%s: \"%s\" has several samples, resolve it first", what, slot->name);
		return 0;
	}
	vk_check_image (c, i, level, layer, &r, VK_READS, what);
	// The same formats as qvk_read's: R8UI of an image with a stencil is the stencil, depth comes as float unless something else is asked for.
	depth = d->format >= QVK_D16;
	stencil = depth && as == QVK_R8UI && vk_has_stencil (d->format);
	{
		const qvk_format raw = stencil																											 ? QVK_R8UI
							   : d->format == QVK_D32F_S8 || (d->format == QVK_D24_S8 && slot->format != VK_FORMAT_D24_UNORM_S8_UINT) ? QVK_D32F
																																			 : d->format;
		const uint64_t	 bytes = (uint64_t) vk_texel_bytes (raw) * (uint64_t) r.w * (uint64_t) r.h;
		t = bytes <= 1u << 30 ? NewTicket ((uint32_t) bytes) : NULL;
		if (!t)
		{
			vk_error ("%s: \"%s\": %s", what, slot->name, bytes <= 1u << 30 ? va ("%d tickets are out and were never freed", TICKETS) : "over 1 GB at once");
			return 0;
		}
		t->raw = raw;
		t->as = as ? as : depth ? QVK_R32F : d->format;
	}
	t->state = T_COPYING;
	t->count = (t->count + 1) & ((1u << (32 - TICKET_BITS)) - 1);
	t->count = q_max (t->count, 1u);
	t->texels = (uint32_t) r.w * (uint32_t) r.h;
	t->flipRows = top && r.h > 1 ? (uint32_t) r.h : 0;
	t->told = false;
	q_strlcpy (t->name, slot->name, sizeof (t->name));

	// As in qvk_read, copy a single rectangle even for a runtime image. A region per
	// row can exceed the recorder ring limit and misalign narrow depth/stencil rows.
	info.dstBuffer = vk_buffer ((qvk_range) {t->buf, 0, t->size}, &ofs);
	part.bufferOffset = ofs;
	part.imageSubresource = Layers (&s);
	part.imageSubresource.aspectMask = stencil ? VK_IMAGE_ASPECT_STENCIL_BIT : depth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
	part.imageOffset = At (&s, r.x, top ? s.h - r.y - r.h : r.y);
	part.imageExtent = (VkExtent3D) {(uint32_t) r.w, (uint32_t) r.h, 1};
	info.srcImage = slot->image;
	info.regionCount = 1;
	info.pRegions = &part;
	vk_image_to (c, i, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_READ_BIT);
	vkCmdCopyImageToBuffer2 (c->cb, &info);
	vk_image_home (c, i, VK_PIPELINE_STAGE_2_COPY_BIT, 0);
	vkCmdPipelineBarrier2 (c->cb, &dep);
	vk_defer (Arrived, (uint64_t) (t - tickets), t->count);
	return (uint32_t) (t - tickets) + 1 | t->count << TICKET_BITS;
}

const void *qvk_read_map (uint32_t ticket)
{
	ticket_t *t = TicketOf (ticket, "qvk_read_map");
	if (!t || t->state != T_READY)
		return NULL;
	if (t->converted)
		return t->converted;
	const bool same = (t->raw == t->as || (t->raw <= QVK_RGBA8_SRGB && t->as <= QVK_RGBA8_SRGB) || (t->raw == QVK_D32F && t->as == QVK_R32F));
	const uint32_t rows = t->flipRows ? t->flipRows : 1;
	const uint32_t width = t->texels / rows;
	const size_t stride = (size_t) width * vk_texel_bytes (t->raw);
	if (!same)
	{
		// Convert directly into GL row order. For our own images this
		// remains a single conversion of all texels.
		const size_t out = (size_t) width * vk_texel_bytes (t->as);
		t->converted = malloc (rows * out);
		if (!t->converted)
			Sys_Error ("qvk_read_map: out of memory");
		for (uint32_t y = 0; y < rows; y++)
			vk_convert (t->raw, t->rows + (rows - 1 - y) * stride, t->as, (byte *) t->converted + y * out, width);
		return t->converted;
	}
	// Swap once, after completion and before handing out the mapped pointer.
	if (t->flipRows)
	{
		byte *row = (byte *) malloc (stride);
		if (!row)
			Sys_Error ("qvk_read_map: out of memory");
		for (uint32_t y = 0; y < rows / 2; y++)
		{
			byte *a = t->rows + y * stride, *b = t->rows + (rows - 1 - y) * stride;
			memcpy (row, a, stride);
			memcpy (a, b, stride);
			memcpy (b, row, stride);
		}
		free (row);
		t->flipRows = 0;
	}
	return t->rows;
}

void qvk_read_free (uint32_t ticket)
{
	ticket_t *t = TicketOf (ticket, "qvk_read_free");
	if (!t)
		return;
	t->state = t->state == T_COPYING ? T_LEFT : T_FREE;
	t->frame = qvk_frame_number ();
	free (t->converted);
	t->converted = NULL;
}

// A frame opens: buffers that nobody used for a while go back, and who forgot his ticket is told.
void vk_copies_frame (void)
{
	const uint64_t now = qvk_frame_number ();
	int			   k;
	for (k = 0; k < TICKETS; k++)
	{
		ticket_t *t = &tickets[k];
		if (t->state == T_FREE && t->buf.id && t->frame + IDLE_FRAMES < now)
			qvk_buffer_destroy (&t->buf);
		else if (VK_DEVELOPER && t->state == T_READY && !t->told && t->frame + 1000 < now && t->time + vk_ticketpatience < Sys_DoubleTime ())
		{
			t->told = true;
			vk_error ("a ticket was never freed: qvk_read_later of \"%s\", ready since frame %u. qvk_read_free must come once for every ticket", t->name, (unsigned) t->frame);
		}
	}
}

void vk_copies_trim (void) // the GPU is idle
{
	int k;
	for (k = 0; k < TICKETS; k++)
		if (tickets[k].state == T_FREE && tickets[k].buf.id)
			qvk_buffer_destroy (&tickets[k].buf);
}

void vk_copies_close (void) // (the buffers go with all others)
{
	int k;
	for (k = 0; k < TICKETS; k++)
	{
		free (tickets[k].converted);
		tickets[k] = (ticket_t) {.count = tickets[k].count + 1};
	}
	memset (features, 0, sizeof (features));
}
