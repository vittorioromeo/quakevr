// Quake/vk/vk_stub.c -- qvk.h and vk_native.h without a device, for as long as the Vulkan port runs (DESIGN.md, 11): what isn't
// there yet is answered plausibly, so that code written against the contract builds, runs and can be tested before the core is
// done. Images keep their description (no pixels: qvk_read gives zeros), buffers and uploads are real memory, passes and draws
// check only what the contract says about their order, queries and tickets are done at once.
// Each part goes by itself when its real file arrives: CMake defines QVK_HAVE_<file> here for every file of Quake/vk. A function
// that its owner put into another file than here says "duplicate symbol" at link: move it into that file's part.
#include "../q_defs.h"
#include <stdlib.h>
#include <string.h>
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"

#define INDEX_BITS 20
#define INDEX_MASK ((1u << INDEX_BITS) - 1)
#define SLOT_ID(index, generation) ((index) | (generation) << INDEX_BITS)

#ifndef QVK_HAVE_VK_CHECK
uint32_t vk_errors;
char	 vk_errortext[1024];
bool	 vk_errors_expected, vk_checking;
void	 vk_check_open (void) {}
void	 vk_check_close (void) {}
void	 vk_check_round (void) {}
void	 vk_check_stencil (qvk_cmd *c, uint8_t stencil) { (void) c, (void) stencil; }
void	 vk_check_buffer_write (qvk_range r, const char *what) { (void) r, (void) what; }
void	 vk_check_image (const qvk_cmd *c, qvk_image i, int level, int layer, const qvk_rect *r, vk_touch how, const char *what)
{
	(void) c, (void) i, (void) level, (void) layer, (void) r, (void) how, (void) what;
}

void vk_error (const char *fmt, ...) // a developer build's core stops here; the stub says it and goes on, since nothing is drawn anyway
{
	va_list args;
	va_start (args, fmt);
	q_vsnprintf (vk_errortext, sizeof (vk_errortext), fmt, args);
	va_end (args);
	vk_errors++;
	if (!vk_errors_expected)
		Con_SafePrintf ("qvk: %s\n", vk_errortext);
}
void vk_check_draw (qvk_cmd *c, const qvk_draw_desc *d) { (void) c, (void) d; } // (the core's other files call these three)
void vk_check_dispatch (qvk_cmd *c, const qvk_dispatch_desc *d) { (void) c, (void) d; }
void vk_check_pass (qvk_cmd *c, bool begin) { (void) c, (void) begin; }
#endif

#ifndef QVK_HAVE_VK_DEVICE
static qvk_caps stubcaps = {
	.dynamic_blend = true,
	.viewport_index = true,
	.multiview = true,
	.max_samples = 8,
	.max_image = 16384,
	.memory = 8ull << 30,
	.name = "stub",
	.driver = "no device (vk_stub.c)",
};
static qvk_native stubnative;

bool qvk_init (const qvk_init_desc *d)
{
#ifdef __ANDROID__
	const bool mobile = true;
#else
	const bool mobile = d->mobile;
#endif
	(void) d;
	stubcaps.tiler = mobile;
	stubcaps.viewport_index = stubcaps.dynamic_blend = !mobile;
	return true;
}
void qvk_shutdown (void) {}
const qvk_caps *qvk_device (void) { return &stubcaps; }
const qvk_native *qvk_native_device (void) { return &stubnative; }
bool qvk_native_extension (bool device, const char *name) { (void) device; (void) name; return false; }
uint64_t qvk_native_completed_frame (void) { return qvk_frame_number (); }
void qvk_device_hooks_add (const qvk_device_hooks *h) { (void) h; }
void qvk_queue_lock (void) {}
void qvk_queue_unlock (void) {}
#endif

#ifndef QVK_HAVE_VK_IMAGE
typedef struct
{
	qvk_image_desc desc;
	char		   name[48];
	uint32_t	   generation;
	bool		   used;
} stubimage_t;
typedef struct
{
	qvk_image	image;
	qvk_view_of view;
	bool		used;
} stubpart_t;

static stubimage_t *images;
static uint32_t		numimages;
static stubpart_t  *parts; // qvk_sample_part's, each with a place of its own in the table's upper half
static uint32_t		numparts;
static qvk_sampler	samplers[64];
static int			numsamplers;

#define PARTS_FROM (1u << (INDEX_BITS - 1))

static stubimage_t *ImageSlot (qvk_image i, const char *what)
{
	const uint32_t index = i.id & INDEX_MASK;
	if (index < numimages && images[index].used && images[index].generation == i.id >> INDEX_BITS)
		return &images[index];
	vk_error ("%s: a stale image (%u, once \"%s\")", what, i.id, index < numimages ? images[index].name : "?");
	return NULL;
}

static qvk_image_desc WholeDesc (const qvk_image_desc *d)
{
	qvk_image_desc out = *d;
	int			   size;
	out.width = q_max (out.width, 1);
	out.height = q_max (out.height, 1);
	out.depth = q_max (out.depth, 1);
	out.layers = q_max (out.layers, 1);
	out.samples = q_max (out.samples, 1);
	if (out.levels < 0)
		for (out.levels = 1, size = q_max (q_max (out.width, out.height), out.depth); size > 1; size >>= 1)
			out.levels++;
	out.levels = q_max (out.levels, 1);
	return out;
}

qvk_image qvk_image_create (const qvk_image_desc *d)
{
	uint32_t	   i;
	stubimage_t	  *slot;
	qvk_image	   out;
	qvk_image_desc want = WholeDesc (d); // copied, and its name, before the table moves: d may be qvk_image_info's
	char		   name[sizeof (slot->name)];

	q_strlcpy (name, d->name ? d->name : "?", sizeof (name));
	want.name = NULL; // (qvk_image_info gives the slot's own)
	for (i = 1; i < numimages && images[i].used; i++)
		;
	if (i >= numimages)
	{
		const uint32_t count = q_max (numimages * 2, 1024u);
		images = (stubimage_t *) realloc (images, count * sizeof (*images));
		if (!images)
			Sys_Error ("qvk_image_create: no memory");
		memset (images + numimages, 0, (count - numimages) * sizeof (*images));
		i = q_max (numimages, 1u);
		numimages = count;
	}
	slot = &images[i];
	slot->used = true;
	slot->generation = (slot->generation + 1) & 0xFFF;
	slot->desc = want;
	q_strlcpy (slot->name, name, sizeof (slot->name));
	out.id = SLOT_ID (i, slot->generation);
	return out;
}

bool qvk_image_ensure (qvk_image *i, const qvk_image_desc *d)
{
	if (i->id)
	{
		const stubimage_t	*slot = ImageSlot (*i, "qvk_image_ensure");
		const qvk_image_desc want = WholeDesc (d);
		if (slot && slot->desc.format == want.format && slot->desc.kind == want.kind && slot->desc.width == want.width &&
			slot->desc.height == want.height && slot->desc.depth == want.depth && slot->desc.layers == want.layers &&
			slot->desc.levels == want.levels && slot->desc.samples == want.samples && slot->desc.use == want.use)
			return false;
		qvk_image_destroy (i);
	}
	*i = qvk_image_create (d);
	return true;
}

void qvk_image_destroy (qvk_image *i)
{
	stubimage_t *slot = i->id ? ImageSlot (*i, "qvk_image_destroy") : NULL;
	uint32_t	 p;
	if (slot)
	{
		slot->used = false;
		for (p = 0; p < numparts; p++)
			if (parts[p].image.id == i->id)
				parts[p].used = false;
	}
	i->id = 0;
}

const qvk_image_desc *qvk_image_info (qvk_image i)
{
	static qvk_image_desc none = {.name = "none", .format = QVK_RGBA8, .width = 1, .height = 1, .depth = 1, .layers = 1, .levels = 1, .samples = 1};
	stubimage_t			 *slot = i.id ? ImageSlot (i, "qvk_image_info") : NULL;
	if (!slot)
		return &none;
	slot->desc.name = slot->name;
	return &slot->desc;
}

void qvk_image_write (qvk_image i, int level, int layer, qvk_rect r, const void *rows, int rowbytes)
{
	const qvk_image_desc *d = qvk_image_info (i);
	const int			  layers = d->kind == QVK_3D ? q_max (d->depth >> level, 1) : d->kind == QVK_CUBE ? d->layers * 6 : d->layers;
	(void) rowbytes;
	if (!i.id || !rows || level < 0 || level >= d->levels || layer < 0 || layer >= layers || r.x < 0 || r.y < 0 ||
		r.x + r.w > q_max (d->width >> level, 1) || r.y + r.h > q_max (d->height >> level, 1))
		vk_error ("qvk_image_write: \"%s\" has no part %d %d %dx%d at level %d, layer %d", d->name, r.x, r.y, r.w, r.h, level, layer);
}

void qvk_image_clear (qvk_image i, const float rgba[4])
{
	(void) rgba;
	if (!i.id)
		vk_error ("qvk_image_clear: no image");
	else
		ImageSlot (i, "qvk_image_clear");
}

static qvk_tex SamplerPlace (qvk_sampler s)
{
	int i;
	for (i = 0; i < numsamplers && samplers[i] != s; i++)
		;
	if (i == countof (samplers))
	{
		vk_error ("more than %d samplers", (int) countof (samplers));
		return 0;
	}
	if (i == numsamplers)
		samplers[numsamplers++] = s;
	return (qvk_tex) i << INDEX_BITS;
}

qvk_tex qvk_sample (qvk_image i, qvk_sampler s)
{
	if (i.id && !ImageSlot (i, "qvk_sample"))
		i.id = 0;
	return (i.id & INDEX_MASK) | SamplerPlace (s);
}

qvk_tex qvk_sample_part (qvk_image i, qvk_sampler s, const qvk_view_of *v)
{
	uint32_t p, empty = numparts;
	if (!i.id || !ImageSlot (i, "qvk_sample_part"))
		return SamplerPlace (s);
	for (p = 0; p < numparts; p++)
	{
		if (!parts[p].used)
			empty = p;
		else if (parts[p].image.id == i.id && !memcmp (&parts[p].view, v, sizeof (*v)))
			return (PARTS_FROM + p) | SamplerPlace (s);
	}
	if (empty == numparts)
	{
		const uint32_t count = q_max (numparts * 2, 256u);
		parts = (stubpart_t *) realloc (parts, count * sizeof (*parts));
		if (!parts)
			Sys_Error ("qvk_sample_part: no memory");
		memset (parts + numparts, 0, (count - numparts) * sizeof (*parts));
		numparts = count;
	}
	parts[empty].image = i;
	parts[empty].view = *v;
	parts[empty].used = true;
	return (PARTS_FROM + empty) | SamplerPlace (s);
}

qvk_tex qvk_black (qvk_kind k) { return PARTS_FROM - 1 - (qvk_tex) k; }

void qvk_sampler_settings (int filtermode, float anisotropy, float worldbias, float canvasbias)
{
	(void) filtermode, (void) anisotropy, (void) worldbias, (void) canvasbias;
}

qvk_image qvk_image_wrap (VkImage image, const qvk_image_desc *d, VkFormat create, VkImageLayout outside)
{
	(void) image, (void) create, (void) outside;
	return qvk_image_create (d);
}
void		qvk_image_unwrap (qvk_image *i) { qvk_image_destroy (i); }
VkImageView qvk_native_view (qvk_image i, const qvk_view_of *v)
{
	(void) i, (void) v;
	return VK_NULL_HANDLE;
}

void qvk_memory_report (void (*line) (void *ctx, const char *name, qvk_image image, uint64_t bytes, uint32_t frame), void *ctx)
{
	uint32_t i;
	for (i = 1; i < numimages; i++)
		if (images[i].used)
			line (ctx, images[i].name, (qvk_image) {i}, 0, 0);
}
#endif

#ifndef QVK_HAVE_VK_BUFFER
typedef struct
{
	byte	*data;
	uint32_t size, generation;
	char	 name[48];
	bool	 used;
} stubbuffer_t;

static stubbuffer_t *buffers;
static uint32_t		 numbuffers;
// The frame's memory, as in the core: chunks one after another, all of them free again when the next frame opens.
static qvk_buffer	 chunks[256];
static uint32_t		 numchunks, chunk, chunkpos; // chunkpos: where the next range goes in chunks[chunk]
static uint64_t		 chunkframe;

#define CHUNK_BYTES (8u << 20)
#define CHUNK_ALIGN 256u

static stubbuffer_t *BufferSlot (qvk_buffer b, const char *what)
{
	const uint32_t index = b.id & INDEX_MASK;
	if (index < numbuffers && buffers[index].used && buffers[index].generation == b.id >> INDEX_BITS)
		return &buffers[index];
	vk_error ("%s: a stale buffer (%u, once \"%s\")", what, b.id, index < numbuffers ? buffers[index].name : "?");
	return NULL;
}

static qvk_buffer NewBuffer (const char *name, uint32_t size)
{
	uint32_t	  i;
	stubbuffer_t *slot;
	qvk_buffer	  out;
	for (i = 1; i < numbuffers && buffers[i].used; i++)
		;
	if (i >= numbuffers)
	{
		const uint32_t count = q_max (numbuffers * 2, 256u);
		buffers = (stubbuffer_t *) realloc (buffers, count * sizeof (*buffers));
		if (!buffers)
			Sys_Error ("qvk_buffer_create: no memory");
		memset (buffers + numbuffers, 0, (count - numbuffers) * sizeof (*buffers));
		i = q_max (numbuffers, 1u);
		numbuffers = count;
	}
	slot = &buffers[i];
	slot->data = (byte *) calloc (1, q_max (size, 1u));
	if (!slot->data)
		Sys_Error ("qvk_buffer_create: no memory for %u bytes of \"%s\"", size, name);
	slot->size = size;
	slot->used = true;
	slot->generation = (slot->generation + 1) & 0xFFF;
	q_strlcpy (slot->name, name ? name : "?", sizeof (slot->name));
	out.id = SLOT_ID (i, slot->generation);
	return out;
}

qvk_buffer qvk_buffer_create (const char *name, uint32_t size, const void *data)
{
	const qvk_buffer b = NewBuffer (name, size);
	if (data)
		qvk_buffer_write (b, 0, data, size);
	return b;
}

bool qvk_buffer_used_this_frame (qvk_buffer b)
{
	(void) b;
	return false;
}

void qvk_buffer_write (qvk_buffer b, uint32_t ofs, const void *data, uint32_t size)
{
	stubbuffer_t *slot = BufferSlot (b, "qvk_buffer_write");
	if (!slot)
		return;
	if (ofs > slot->size || size > slot->size - ofs)
		vk_error ("qvk_buffer_write: \"%s\" has %u bytes, not %u at %u", slot->name, slot->size, size, ofs);
	else if (size)
		memcpy (slot->data + ofs, data, size);
}

void qvk_buffer_grow (qvk_buffer *b, uint32_t size)
{
	stubbuffer_t *slot = b->id ? BufferSlot (*b, "qvk_buffer_grow") : NULL;
	qvk_buffer	  larger;
	char		  name[48];
	if (slot && slot->size >= size)
		return;
	q_strlcpy (name, slot ? slot->name : "?", sizeof (name));
	larger = NewBuffer (name, size);
	slot = b->id ? BufferSlot (*b, "qvk_buffer_grow") : NULL; // (the slots may have moved)
	if (slot)
		qvk_buffer_write (larger, 0, slot->data, slot->size);
	qvk_buffer_destroy (b);
	*b = larger;
}

void qvk_buffer_destroy (qvk_buffer *b)
{
	stubbuffer_t *slot = b->id ? BufferSlot (*b, "qvk_buffer_destroy") : NULL;
	if (slot)
	{
		free (slot->data);
		slot->data = NULL;
		slot->used = false;
	}
	b->id = 0;
}

qvk_range qvk_all (qvk_buffer b)
{
	const stubbuffer_t *slot = b.id ? BufferSlot (b, "qvk_all") : NULL;
	return (qvk_range) {b, 0, slot ? slot->size : 0};
}

qvk_range qvk_gpu_space (uint32_t size)
{
	qvk_range r = {.size = size};
	uint32_t  room;
	if (chunkframe != qvk_frame_number ())
	{
		chunkframe = qvk_frame_number ();
		chunk = chunkpos = 0;
	}
	for (; chunk < numchunks && size > qvk_all (chunks[chunk]).size - chunkpos; chunk++)
		chunkpos = 0;
	if (chunk == countof (chunks))
		Sys_Error ("qvk_upload: over %u chunks in one frame", numchunks);
	if (chunk == numchunks)
		chunks[numchunks++] = NewBuffer ("the frame's memory", q_max (size, CHUNK_BYTES));
	r.buf = chunks[chunk];
	r.ofs = chunkpos;
	room = qvk_all (r.buf).size - chunkpos;
	chunkpos += room - size < CHUNK_ALIGN ? room : (size + CHUNK_ALIGN - 1) & ~(CHUNK_ALIGN - 1);
	return r;
}

qvk_range qvk_upload (const void *data, uint32_t size)
{
	const qvk_range r = qvk_gpu_space (size);
	if (data && size)
		memcpy (qvk_ptr (r), data, size);
	return r;
}

void *qvk_ptr (qvk_range r)
{
	stubbuffer_t *slot = BufferSlot (r.buf, "qvk_ptr");
	if (!slot || r.ofs > slot->size || r.size > slot->size - r.ofs)
		return NULL;
	return slot->data + r.ofs;
}

bool qvk_read_buffer (qvk_range r, void *out)
{
	const void *from = qvk_ptr (r);
	if (from)
		memcpy (out, from, r.size);
	return from != NULL;
}
#endif

#ifndef QVK_HAVE_VK_FRAME
static qvk_cmd	streams[QVK_STREAMS] = {{.stream = QVK_BEFORE}, {.stream = QVK_VIEWS}, {.stream = QVK_EYES}, {.stream = QVK_WINDOW}};
static uint64_t framenumber = 1;

qvk_cmd *qvk_stream_cmd (qvk_stream s) { return &streams[s]; }
void	 qvk_submit (qvk_stream upto) { (void) upto; }
bool	 qvk_frame_end (void)
{
	framenumber++;
	return true;
}
uint64_t qvk_frame_number (void) { return framenumber; }
void	 qvk_wait_idle (void) {}
bool	 qvk_read (qvk_image i, int level, int layer, qvk_rect r, qvk_format as, void *out)
{
	static const byte texelbytes[QVK_FMT_COUNT] = {0, 4, 4, 4, 4, 8, 16, 4, 1, 2, 1, 4, 2, 4, 4, 8, 8, 16, 2, 4, 8, 4};
	const qvk_format  format = as ? as : qvk_image_info (i)->format;
	(void) level, (void) layer;
	memset (out, 0, (size_t) r.w * r.h * texelbytes[format]);
	return i.id != 0;
}
VkCommandBuffer qvk_native_begin (qvk_cmd *c, const qvk_image *reads, int numreads, const qvk_image *writes, int numwrites)
{
	(void) c, (void) reads, (void) numreads, (void) writes, (void) numwrites;
	return VK_NULL_HANDLE;
}
void qvk_native_end (qvk_cmd *c) { (void) c; }
#endif

#ifndef QVK_HAVE_VK_PASS
void vk_passes_break (void) {} // (they record nothing: nothing to interrupt)
void vk_passes_resume (void) {}

static qvk_view passviews[QVK_STREAMS];

qvk_cmd *qvk_pass_begin (qvk_stream s, const qvk_pass *chain, int count)
{
	qvk_cmd *c;
	int		 i, t;
	if (count < 1 || count > (int) countof (c->chain))
	{
		vk_error ("pass \"%s\": %d steps", chain[0].name, count);
		return NULL;
	}
	c = qvk_stream_cmd (s); // (an error when it has one open)
	if (c->open)
		return NULL;
	for (i = 0; i < count; i++)
	{
		bool any = chain[i].depth.image.id != 0;
		c->chain[i] = chain[i];
		for (t = 0; t < (int) countof (chain[i].color); t++)
			any |= chain[i].color[t].image.id != 0;
		if (!any)
			vk_error ("pass \"%s\": no target", chain[i].name);
	}
	c->step = 0;
	c->steps = count;
	c->view = NULL;
	vk_check_pass (c, true);
	c->open = true;
	return c;
}

void qvk_pass_next (qvk_cmd *c)
{
	if (!c->open || c->step + 1 >= c->steps)
		vk_error ("pass \"%s\": no step after its %d", c->chain[c->step].name, c->steps);
	else
	{
		vk_query_leave (c, false);
		c->step++;
		c->view = NULL;
	}
}

static void EndPass (qvk_cmd *c, bool jumped)
{
	vk_query_leave (c, jumped);
	c->open = false;
	c->view = NULL;
	vk_check_pass (c, false);
}

void qvk_pass_end (qvk_cmd *c)
{
	if (!c->open)
	{
		vk_error ("pass \"%s\" ended twice", c->chain[c->step].name);
		return;
	}
	if (c->step + 1 != c->steps)
		vk_error ("pass \"%s\" ended at step %d of %d", c->chain[c->step].name, c->step + 1, c->steps);
	EndPass (c, false);
}

void qvk_passes_abort (void)
{
	int s;
	for (s = 0; s < QVK_STREAMS; s++)
	{
		qvk_cmd *c = vk_stream (s);
		if (c->open)
			EndPass (c, true);
		vk_query_abort (c);
	}
}

void qvk_viewports (qvk_cmd *c, const qvk_rect *r, int count)
{
	if (!c->open || count < 1 || count > 16)
		vk_error ("qvk_viewports: %d of them, pass %s", count, c->open ? "open" : "not open");
	else if (vk_recording)
		vk_record_viewports (c, r, count);
}

void qvk_clear_rect (qvk_cmd *c, int target, qvk_rect r, const float value[4])
{
	if (!c->open || target < 0 || target > 4)
		vk_error ("qvk_clear_rect: target %d, pass %s", target, c->open ? "open" : "not open");
	else if (vk_recording)
		vk_record_clear (c, target, r, value);
}

void qvk_stencil_default (qvk_cmd *c, uint8_t stencil)
{
	if (!c->open)
		vk_error ("qvk_stencil_default: no pass open");
	vk_check_stencil (c, stencil);
}
#endif

#ifndef QVK_HAVE_VK_DESCRIPTOR
void qvk_set_view (qvk_cmd *c, const qvk_view *v)
{
	#ifndef QVK_HAVE_VK_PASS
	passviews[c->stream] = *v; // (the caller's may be gone at the draw)
	c->view = &passviews[c->stream];
	#else
	c->view = v;
	#endif
}
#endif

#ifndef QVK_HAVE_VK_DRAW
void qvk_draw (qvk_cmd *c, const qvk_draw_desc *d)
{
	vk_check_draw (c, d);
}

void qvk_dispatch (qvk_cmd *c, const qvk_dispatch_desc *d)
{
	vk_check_dispatch (c, d);
}
#endif

#ifndef QVK_HAVE_VK_PIPELINE
static uint32_t settingsword;

void qvk_constants (uint32_t settings) { settingsword = settings; }
uint32_t vk_settings_word (void) { return settingsword; }
bool vk_pipelines_patient (bool on) { return on; }
void qvk_pipelines_warm (const char *list, const char *group, int samples) { (void) list, (void) group, (void) samples; }
int	 qvk_pipelines_left (void) { return 0; }
#endif

#ifndef QVK_HAVE_VK_COPY
static void OutsidePasses (const qvk_cmd *c, const char *what)
{
	if (c->open)
		vk_error ("%s in pass \"%s\"", what, c->chain[c->step].name);
}

void qvk_copy (qvk_cmd *c, qvk_image to, int tolevel, int tolayer, int x, int y, qvk_image from, int fromlevel, int fromlayer, qvk_rect part)
{
	(void) tolevel, (void) tolayer, (void) x, (void) y, (void) fromlevel, (void) fromlayer, (void) part;
	OutsidePasses (c, "qvk_copy");
	if (qvk_image_info (to)->format != qvk_image_info (from)->format)
		vk_error ("qvk_copy: two formats");
}

void qvk_scale (qvk_cmd *c, qvk_image to, int tolevel, int tolayer, qvk_rect tr, qvk_image from, int fromlevel, int fromlayer, qvk_rect fr, bool linear)
{
	(void) to, (void) tolevel, (void) tolayer, (void) tr, (void) from, (void) fromlevel, (void) fromlayer, (void) fr, (void) linear;
	OutsidePasses (c, "qvk_scale");
}

void qvk_mips (qvk_cmd *c, qvk_image i, int layer)
{
	(void) i, (void) layer;
	OutsidePasses (c, "qvk_mips");
}

static struct
{
	void	*data;
	uint32_t size;
} tickets[64];

uint32_t qvk_read_later (qvk_cmd *c, qvk_image i, int level, int layer, qvk_rect r, qvk_format as)
{
	uint32_t t;
	OutsidePasses (c, "qvk_read_later");
	for (t = 0; t < countof (tickets) && tickets[t].data; t++)
		;
	if (t == countof (tickets))
	{
		vk_error ("qvk_read_later: %d tickets never freed", (int) countof (tickets));
		return 0;
	}
	tickets[t].data = calloc ((size_t) r.w * r.h, 16);
	if (!tickets[t].data)
		return 0;
	qvk_read (i, level, layer, r, as, tickets[t].data);
	return t + 1;
}

const void *qvk_read_map (uint32_t ticket) { return ticket && ticket <= countof (tickets) ? tickets[ticket - 1].data : NULL; }

void qvk_read_free (uint32_t ticket)
{
	if (!ticket || ticket > countof (tickets) || !tickets[ticket - 1].data)
	{
		vk_error ("qvk_read_free: ticket %u isn't out", ticket);
		return;
	}
	free (tickets[ticket - 1].data);
	tickets[ticket - 1].data = NULL;
}
#endif

#ifndef QVK_HAVE_VK_QUERY
void vk_query_reset (int frame) { (void) frame; } // (the core's frames and passes call these two)
void vk_pass_time (qvk_cmd *c, bool begin) { (void) c, (void) begin; }
void vk_query_leave (qvk_cmd *c, bool jumped) { (void) c, (void) jumped; }
void vk_query_abort (qvk_cmd *c) { (void) c; }
void vk_query_break (qvk_cmd *c, bool inpass) { (void) c, (void) inpass; }
void vk_query_resume (qvk_cmd *c, bool inpass) { (void) c, (void) inpass; }

static struct
{
	qvk_query_kind kind;
	double		   begun, seconds;
	bool		   ended;
} queries[256];
static uint32_t nextquery;

qvk_query qvk_query_begin (qvk_cmd *c, qvk_query_kind k, const char *name)
{
	const uint32_t i = nextquery++ % countof (queries);
	(void) c, (void) name;
	queries[i].kind = k;
	queries[i].begun = Sys_DoubleTime ();
	queries[i].ended = false;
	return (qvk_query) {i + 1};
}

void qvk_query_end (qvk_cmd *c, qvk_query q)
{
	(void) c;
	if (!q.id || q.id > countof (queries))
		return;
	queries[q.id - 1].seconds = Sys_DoubleTime () - queries[q.id - 1].begun;
	queries[q.id - 1].ended = true;
}

bool qvk_query_done (qvk_query q, uint64_t out[4])
{
	if (!q.id || q.id > countof (queries) || !queries[q.id - 1].ended)
		return false;
	memset (out, 0, 4 * sizeof (*out));
	out[0] = queries[q.id - 1].kind == QVK_Q_TIME ? (uint64_t) (queries[q.id - 1].seconds * 1e9) : 1;
	return true;
}

void qvk_label_begin (qvk_cmd *c, const char *name) { (void) c, (void) name; }
void qvk_label_end (qvk_cmd *c) { (void) c; }
#endif

#ifndef QVK_HAVE_VK_WINDOW
qvk_output qvk_window_available (void) { return QVK_SDR; }
qvk_output qvk_window_output (void) { return QVK_SDR; }
void qvk_window_hdr (const qvk_hdr *source) { (void) source; }
uint32_t qvk_window_shown (void) { return 0; }
void qvk_window_watch (bool enable) { (void) enable; }
qvk_screen qvk_window_take (void) { return (qvk_screen) {0}; }
static qvk_window_mode windowmode = {1280, 720, 0, false, QVK_SDR};
static qvk_image	   windowimage;

void qvk_window_set (const qvk_window_mode *m) { windowmode = *m; }

qvk_image qvk_window_image (void)
{
	const qvk_image_desc d = {
		.name = "window",
		.format = QVK_RGBA8,
		.width = windowmode.width,
		.height = windowmode.height,
		.use = QVK_DRAWN | QVK_COPIED,
	};
	qvk_image_ensure (&windowimage, &d);
	return windowimage;
}

void qvk_present (void) {}
#endif
