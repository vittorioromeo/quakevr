// Quake/vk/vk_record.c -- one frame into a file: its calls, and what the images and buffers that they use held before. The replayer
// (Misc/quakevr/vulkan/replay) runs it over and over without the game. `vr_record_frame <file>`, developer builds.
//
// The calls are noted as the core gets them (the checker's hooks hand them over), with the file's numbers for the handles. What is in
// an image or a buffer is read just before a round is submitted: the uploads are done by then, the streams' commands not begun. An
// image that a pass replaces whole before anyone reads it isn't saved. The game stands still for as long as the writing takes.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../cmd.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_pack.h"
#include "vk_record.h"
#include <stdio.h>

bool vk_recording;

#if VK_DEVELOPER
#define INDEX_MASK	0xFFFFFu
#define BATCH_BYTES (64u << 20) // read back at once
#define NEVER		UINT32_MAX

typedef struct {
	qvk_image	  handle;
	vk_image_slot slot; // as it was: the handle may be stale by the time its content is read, the image itself lives till the round is done
	uint32_t	  need, over; // this round: when it is first used, and first replaced whole. In the order of the GPU: Key
	bool		  known; // the file has its content, or can make it
	bool		  written, dropped, nostencil;
} recimage_t;

typedef struct {
	qvk_buffer	   handle;
	vk_buffer_slot slot;
	uint32_t	   lo, end;			  // this round's uses
	uint32_t	   knownlo, knownend; // that the file has
	uint32_t	   wrotelo, wroteend; // by the frame's shaders
	bool		   mapped, written;
} recbuffer_t;

typedef struct {
	uint32_t buffer, lo, end;
} scan_t; // it may hold textures' places

typedef struct {
	uint32_t type, index; // VKR_TEXELS, VKR_BYTES, VKR_RESULT, VKR_RESULT_BYTES
	int		 level, layer, width, height;
	bool	 stencil;
	uint32_t ofs, size; // of a buffer; size: also of an image's rows
	uint32_t at;		// in the memory that it is copied to
} piece_t;

typedef struct {
	void	*items;
	uint32_t count, most;
} list_t;

static char		  path[1024];
static bool		  havecommand, asked, good;
static FILE		 *file;
static uint64_t	  filebytes;
static vkr_head	  head;
static double	  began;
static list_t	  images, buffers, programs, places, scans, pieces, calls;
static uint32_t	 *imageat, *bufferat, numimageat, numbufferat; // by a handle's index: the number in the list + 1
static uint8_t	 *placeseen;
static uint32_t	  sequence, passes, draws, dispatches;
static int		  steps[QVK_STREAMS]; // that the file is at
static qvk_view	  views[QVK_STREAMS];
static bool		  viewknown[QVK_STREAMS];
static qvk_buffer readback;
static uint32_t	  readbacksize;

static void *Add (list_t *l, uint32_t count, size_t bytes) // zeroed
{
	void *out;
	if (l->count + count > l->most)
	{
		l->most = q_max (l->most * 2, l->count + count + 256);
		l->items = realloc (l->items, l->most * bytes);
		if (!l->items)
			Sys_Error ("vr_record_frame: out of memory");
	}
	out = (byte *) l->items + l->count * bytes;
	memset (out, 0, count * bytes);
	l->count += count;
	return out;
}

static recimage_t  *Images (void) { return (recimage_t *) images.items; }
static recbuffer_t *Buffers (void) { return (recbuffer_t *) buffers.items; }

static uint32_t *At (uint32_t **list, uint32_t *count, uint32_t id)
{
	const uint32_t index = id & INDEX_MASK;
	if (index >= *count)
	{
		const uint32_t more = q_max (*count * 2, q_max (index + 1, 4096u));
		*list = (uint32_t *) realloc (*list, more * sizeof (**list));
		if (!*list)
			Sys_Error ("vr_record_frame: out of memory");
		memset (*list + *count, 0, (more - *count) * sizeof (**list));
		*count = more;
	}
	return &(*list)[index];
}

static void FreeAll (void)
{
	list_t *all[] = {&images, &buffers, &programs, &places, &scans, &pieces, &calls};
	size_t	k;
	for (k = 0; k < countof (all); k++)
	{
		free (all[k]->items);
		memset (all[k], 0, sizeof (*all[k]));
	}
	free (imageat);
	free (bufferat);
	free (placeseen);
	imageat = bufferat = NULL;
	placeseen = NULL;
	numimageat = numbufferat = 0;
	if (readback.id)
		qvk_buffer_destroy (&readback);
	readbacksize = 0;
}

static void Stop (void)
{
	vk_recording = false;
	vk_pipelines_patient (COM_CheckParm ("-vkselftest") != 0);
	if (file)
		fclose (file);
	file = NULL;
	FreeAll ();
}

static void Fail (const char *why)
{
	if (!vk_recording)
		return;
	Con_SafePrintf ("vr_record_frame: FAIL %s\n", why);
	Stop ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// What the calls use, under the file's numbers.

// When the GPU gets there: streams run one after the other, whatever was called first.
static uint32_t Key (const qvk_cmd *c) { return (uint32_t) c->stream << 28 | sequence; }

static uint32_t ImageNumber (qvk_image i) // 0: none, or one that was stale before the frame (the checker's matter)
{
	uint32_t   *at, n;
	recimage_t *r;
	if (!i.id)
		return 0;
	if (!vk_image_alive (i)) // (destroyed in this frame, which may still sample it: vk_record_gone)
	{
		for (n = images.count; n && Images ()[n - 1].handle.id != i.id; n--)
			;
		return n;
	}
	at = At (&imageat, &numimageat, i.id);
	if (*at && Images ()[*at - 1].handle.id == i.id)
		return *at;
	r = (recimage_t *) Add (&images, 1, sizeof (*r));
	r->handle = i;
	r->slot = *vk_image (i);
	r->need = r->over = NEVER;
	return *at = images.count;
}

static uint32_t UseImage (const qvk_cmd *c, qvk_image i)
{
	const uint32_t n = ImageNumber (i);
	if (n)
		Images ()[n - 1].need = q_min (Images ()[n - 1].need, Key (c));
	return n;
}

static void WritesImage (uint32_t n)
{
	if (n)
	{
		Images ()[n - 1].written = true;
		Images ()[n - 1].dropped = Images ()[n - 1].nostencil = false;
	}
}

static qvk_range UseRange (qvk_range r, bool written)
{
	uint32_t	*at;
	recbuffer_t *b;
	if (!r.size || !vk_buffer_alive (r.buf))
		return (qvk_range) {{0}, 0, 0};
	at = At (&bufferat, &numbufferat, r.buf.id);
	if (!*at || Buffers ()[*at - 1].handle.id != r.buf.id)
	{
		b = (recbuffer_t *) Add (&buffers, 1, sizeof (*b));
		b->handle = r.buf;
		b->slot = *vk_buffer_slot_of (r.buf, "vr_record_frame");
		b->mapped = vk_buffer_mapped (r.buf);
		b->lo = b->wrotelo = NEVER;
		*at = buffers.count;
	}
	b = &Buffers ()[*at - 1];
	b->lo = q_min (b->lo, r.ofs);
	b->end = q_max (b->end, r.ofs + r.size);
	if (written)
	{
		b->written = true;
		b->wrotelo = q_min (b->wrotelo, r.ofs);
		b->wroteend = q_max (b->wroteend, r.ofs + r.size);
	}
	r.buf.id = *at;
	return r;
}

static void ScanRange (qvk_range r) // (of the file's numbers)
{
	const scan_t *last = scans.count ? (const scan_t *) scans.items + scans.count - 1 : NULL;
	if (!r.size || (last && last->buffer == r.buf.id && last->lo == r.ofs && last->end == r.ofs + r.size))
		return;
	*(scan_t *) Add (&scans, 1, sizeof (scan_t)) = (scan_t) {r.buf.id, r.ofs, r.ofs + r.size};
	Buffers ()[r.buf.id - 1].knownend = 0; // (read again, for its words)
}

// A texture's place, with the image behind it. key: when it is read; 0 for one out of a buffer.
static void UsePlace (uint32_t place, uint32_t key)
{
	qvk_image	i;
	qvk_view_of v;
	uint32_t	n;
	if (place < VK_FIRST_PLACE || place >= vk_tablemax || !vk_place_at (place, &i, &v))
		return;
	n = ImageNumber (i);
	if (!n)
		return;
	Images ()[n - 1].need = q_min (Images ()[n - 1].need, key);
	if (!placeseen[place])
	{
		placeseen[place] = 1;
		*(vkr_place *) Add (&places, 1, sizeof (vkr_place)) = (vkr_place) {place, n, v};
	}
}

static uint16_t ProgramNumber (uint16_t program)
{
	const uint16_t *list = (const uint16_t *) programs.items;
	uint32_t		k;
	for (k = 0; k < programs.count; k++)
		if (list[k] == program)
			return (uint16_t) (k + 1);
	*(uint16_t *) Add (&programs, 1, sizeof (program)) = program;
	return (uint16_t) programs.count;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The calls.

static byte *Call (vkr_op op, const qvk_cmd *c, int count, size_t bytes) // the payload, good till the next call
{
	const uint32_t padded = VKR_ALIGN ((uint32_t) bytes, 16u);
	vkr_call	  *e = (vkr_call *) Add (&calls, (uint32_t) sizeof (vkr_call) + padded, 1);
	e->op = (uint16_t) op;
	e->count = (uint16_t) count;
	e->stream = c->stream;
	e->bytes = padded;
    e->settings = op == VKR_DRAW || op == VKR_DISPATCH ? vk_settings_word () : 0;
	sequence++;
	return (byte *) (e + 1);
}

static void Catch (const qvk_cmd *c) // up with the pass's step
{
	for (; c->open && steps[c->stream] < c->step; steps[c->stream]++)
	{
		Call (VKR_NEXT, c, 0, 0);
		viewknown[c->stream] = false;
	}
}

static bool Whole (const qvk_pass *p, const qvk_target *t, int layer) // the pass replaces all that the image has
{
	const vk_image_slot *s = vk_image (t->image);
	return !p->area.w && s->desc.levels == 1 && s->desc.kind != QVK_3D && vk_image_layers (&s->desc) <= (p->views == 2 ? 2 : 1) && (p->views == 2 || !layer);
}

static uint32_t Target (const qvk_cmd *c, int step, const qvk_target *t)
{
	const uint32_t n = ImageNumber (t->image);
	int			   s, k;
	for (s = 0; s < step; s++)
		for (k = 0; k < 5; k++)
		{
			const qvk_target *was = k < 4 ? &c->chain[s].color[k] : &c->chain[s].depth;
			if (was->image.id == t->image.id && was->level == t->level && was->layer == t->layer)
				return n; // (it goes on)
		}
	if (n && t->load != QVK_LOAD && Whole (&c->chain[step], t, t->layer))
		Images ()[n - 1].over = q_min (Images ()[n - 1].over, Key (c));
	else
		UseImage (c, t->image);
	return n;
}

static void Pass (qvk_cmd *c)
{
	vkr_step out[countof (c->chain)];
	int		 s, k;
	memset (out, 0, sizeof (out));
	for (s = 0; s < c->steps; s++)
	{
		const qvk_pass *p = &c->chain[s];
		out[s].pass = *p;
		out[s].pass.name = NULL;
		q_strlcpy (out[s].name, p->name ? p->name : "?", sizeof (out[s].name));
		out[s].pass.rate.id = UseImage (c, p->rate);
		for (k = 0; k < 5; k++)
		{
			const qvk_target *t = k < 4 ? &p->color[k] : &p->depth;
			qvk_target		 *o = k < 4 ? &out[s].pass.color[k] : &out[s].pass.depth;
			if (!t->image.id)
				continue;
			o->image.id = Target (c, s, t);
			if (t->resolve.id)
			{
				const qvk_target into = {.image = t->resolve, .layer = t->resolvelayer};
				o->resolve.id = ImageNumber (t->resolve);
				if (o->resolve.id && Whole (p, &into, into.layer))
					Images ()[o->resolve.id - 1].over = q_min (Images ()[o->resolve.id - 1].over, Key (c));
				else
					UseImage (c, t->resolve);
			}
		}
	}
	memcpy (Call (VKR_PASS, c, c->steps, c->steps * sizeof (*out)), out, c->steps * sizeof (*out));
	steps[c->stream] = 0;
	viewknown[c->stream] = false;
	passes++;
}

static void PassEnd (qvk_cmd *c)
{
	int s, k;
	Call (VKR_PASS_END, c, 0, 0);
	viewknown[c->stream] = false;
	for (s = 0; s < c->steps; s++) // (the last step that names an image says whether it is kept)
		for (k = 0; k < 5; k++)
		{
			const qvk_pass	 *p = &c->chain[s];
			const qvk_target *t = k < 4 ? &p->color[k] : &p->depth;
			const uint32_t	  n = ImageNumber (t->image);
			if (n && !(k == 4 && p->depth_readonly))
			{
				WritesImage (n);
				Images ()[n - 1].dropped = t->store == QVK_DROP;
				Images ()[n - 1].nostencil = k == 4 && p->stencil_drop;
			}
			WritesImage (ImageNumber (t->resolve));
		}
}

void vk_record_pass (qvk_cmd *c, bool begin)
{
	if (begin)
		Pass (c);
	else
		PassEnd (c);
}

void vk_record_stencil (qvk_cmd *c, uint8_t stencil)
{
	Catch (c);
	Call (VKR_STENCIL, c, stencil, 0);
}

void vk_record_viewports (qvk_cmd *c, const qvk_rect *r, int count)
{
	Catch (c);
	memcpy (Call (VKR_VIEWPORTS, c, count, count * sizeof (*r)), r, count * sizeof (*r));
}

void vk_record_clear (qvk_cmd *c, int target, qvk_rect r, const float value[4])
{
	vkr_clear *e;
	Catch (c);
	e = (vkr_clear *) Call (VKR_CLEAR, c, 0, sizeof (*e));
	e->target = target;
	e->r = r;
	memcpy (e->value, value, sizeof (e->value));
}

static void View (const qvk_cmd *c)
{
	qvk_view *last = &views[c->stream], out;
	int		  k;
	if (!c->view || (viewknown[c->stream] && !memcmp (last, c->view, sizeof (*last))))
		return;
	*last = out = *c->view;
	viewknown[c->stream] = true;
	for (k = 0; k < QVK_VIEW_BLOCKS; k++)
		out.block[k] = UseRange (out.block[k], false);
	for (k = 0; k < QVK_VIEW_STORAGES; k++)
		out.storage[k] = UseRange (out.storage[k], false);
	for (k = 0; k < QVK_VIEW_IMAGES; k++)
		UsePlace (out.image[k] & INDEX_MASK, Key (c));
	memcpy (Call (VKR_VIEW, c, 0, sizeof (out)), &out, sizeof (out));
}

// Block, buffers and textures of a draw or a dispatch; the binds with the file's numbers.
static bool Program (const qvk_cmd *c, uint16_t program, const void *block, uint32_t blocksize, const qvk_bind *storage, uint32_t numstorage, qvk_bind *out)
{
	int				  count;
	const vk_program *p = vk_programs (&count);
	const vk_field	 *f;
	uint32_t		  k, i, tex;
	if (!program || program >= count || (blocksize && !block) || blocksize != p[program].blocksize || numstorage > 32)
		return false; // (the core refuses it too)
	p += program;
	for (k = 0; k < numstorage; k++)
	{
		out[k] = storage[k];
		out[k].r = UseRange (storage[k].r, p->written >> storage[k].slot & 1);
	}
	for (k = 0, f = vk_fields () + p->firstfield; k < p->fields; k++, f++)
		for (i = 0; i < f->count; i++)
		{
			memcpy (&tex, (const byte *) block + f->offset + i * sizeof (tex), sizeof (tex));
			UsePlace (tex & INDEX_MASK, Key (c));
		}
	if (vk_more (program)->uses & VK_USES_RECORDS)
	{
		for (k = 0; k < numstorage; k++)
			ScanRange (out[k].r);
		for (k = 0; c->view && k < QVK_VIEW_STORAGES; k++)
			if (vk_more (program)->viewstorages >> k & 1)
				ScanRange (UseRange (c->view->storage[k], false));
	}
	return true;
}

void vk_record_draw (qvk_cmd *c, const qvk_draw_desc *d)
{
	const uint32_t blockat = VKR_ALIGN ((uint32_t) sizeof (vkr_draw), 8u), bindsat = blockat + VKR_ALIGN (d->blocksize, 8u);
	qvk_bind	   binds[32];
	vkr_draw	   out;
	byte		  *e;
	Catch (c);
	View (c);
	memset (&out, 0, sizeof (out));
	memset (binds, 0, sizeof (binds));
	if (!Program (c, d->state->program, d->block, d->blocksize, d->storage, d->numstorage, binds))
		return;
	out.d = *d;
	out.d.state = NULL;
	out.d.block = NULL;
	out.d.storage = NULL;
	out.state = *d->state;
	out.state.program = ProgramNumber (d->state->program);
	out.d.vertices[0] = UseRange (d->vertices[0], false);
	out.d.vertices[1] = UseRange (d->vertices[1], false);
	out.d.indices = UseRange (d->indices, false);
	out.d.indirect = UseRange (d->indirect, false);
	e = Call (VKR_DRAW, c, 0, bindsat + d->numstorage * sizeof (*binds));
	memcpy (e, &out, sizeof (out));
	if (d->blocksize)
		memcpy (e + blockat, d->block, d->blocksize);
	memcpy (e + bindsat, binds, d->numstorage * sizeof (*binds));
	draws++;
}

void vk_record_dispatch (qvk_cmd *c, const qvk_dispatch_desc *d)
{
	const uint32_t	  blockat = VKR_ALIGN ((uint32_t) sizeof (*d), 8u), bindsat = blockat + VKR_ALIGN (d->blocksize, 8u);
	const uint32_t	  imagesat = bindsat + d->numstorage * (uint32_t) sizeof (qvk_bind);
	qvk_bind		  binds[32];
	qvk_dispatch_desc out = *d;
	qvk_bind_image	 *o;
	byte			 *e;
	uint32_t		  k;
	View (c);
	memset (binds, 0, sizeof (binds));
	if (!Program (c, d->program, d->block, d->blocksize, d->storage, d->numstorage, binds))
		return;
	for (k = 0; k < d->numimages; k++)
	{
		const uint32_t n = UseImage (c, d->images[k].image);
		if (vk_programs (NULL)[d->program].images >> (8 + d->images[k].slot) & 1)
			WritesImage (n);
	}
	out.program = ProgramNumber (d->program);
	out.block = NULL;
	out.storage = NULL;
	out.images = NULL;
	out.indirect = UseRange (d->indirect, false);
	e = Call (VKR_DISPATCH, c, 0, imagesat + d->numimages * sizeof (*o));
	memcpy (e, &out, sizeof (out));
	if (d->blocksize)
		memcpy (e + blockat, d->block, d->blocksize);
	memcpy (e + bindsat, binds, d->numstorage * sizeof (*binds));
	for (k = 0, o = (qvk_bind_image *) (e + imagesat); k < d->numimages; k++)
	{
		o[k] = d->images[k];
		o[k].image.id = ImageNumber (d->images[k].image);
	}
	dispatches++;
}

void vk_record_copy (qvk_cmd *c, qvk_image to, int tolevel, int tolayer, qvk_rect tr, qvk_image from, int fromlevel, int fromlayer, qvk_rect fr, int how)
{
	const uint32_t f = UseImage (c, from), t = UseImage (c, to);
	WritesImage (t);
	*(vkr_copy *) Call ((vkr_op) how, c, 0, sizeof (vkr_copy)) = (vkr_copy) {t, f, tolevel, tolayer, fromlevel, fromlayer, tr, fr};
}

void vk_record_mips (qvk_cmd *c, qvk_image i, int layer)
{
	const uint32_t n = UseImage (c, i);
	WritesImage (n);
	*(vkr_copy *) Call (VKR_MIPS, c, 0, sizeof (vkr_copy)) = (vkr_copy) {.to = n, .tolayer = layer};
}

void vk_record_upload (qvk_image i, qvk_buffer b)
{
	const uint32_t image = i.id ? *At (&imageat, &numimageat, i.id) : 0, buffer = b.id ? *At (&bufferat, &numbufferat, b.id) : 0;
	if (image && Images ()[image - 1].handle.id == i.id)
	{
		Images ()[image - 1].known = false;
		Images ()[image - 1].slot.lost = false;
	}
	if (buffer && Buffers ()[buffer - 1].handle.id == b.id)
		Buffers ()[buffer - 1].knownend = 0;
}

void vk_record_gone (qvk_image i) { ImageNumber (i); }

void vk_record_left_out (const char *what)
{
	Con_SafePrintf ("vr_record_frame: %s: left out, the replayed frame lacks what comes of it\n", what);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The file.

static void Bytes (const void *data, size_t size)
{
	if (!file || !size)
		return;
	if (fwrite (data, 1, size, file) != size)
		Fail (va ("cannot write %s", path));
	filebytes += size;
}

static void Chunk (vkr_type type, uint32_t index, const void *data, size_t size, const void *more, size_t moresize)
{
	const vkr_chunk h = {type, index, size + moresize};
	Bytes (&h, sizeof (h));
	Bytes (data, size);
	Bytes (more, moresize);
}

static qvk_format RawOf (const vk_image_slot *s, bool stencil) // what a copy of it gives
{
	const qvk_format f = s->desc.format;
	return stencil ? QVK_R8UI : f == QVK_D32F_S8 || (f == QVK_D24_S8 && s->format != VK_FORMAT_D24_UNORM_S8_UINT) ? QVK_D32F : f;
}

static void Wait (VkCommandBuffer cb, VkPipelineStageFlags2 from, VkAccessFlags2 wrote, VkPipelineStageFlags2 to, VkAccessFlags2 access)
{
	const VkMemoryBarrier2 b = {
		.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2, .srcStageMask = from, .srcAccessMask = wrote, .dstStageMask = to, .dstAccessMask = access};
	const VkDependencyInfo d = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = &b};
	vkCmdPipelineBarrier2 (cb, &d);
}

static void Move (VkCommandBuffer cb, const vk_image_slot *s, bool back) // (vk_image_to wants a handle that is still good)
{
	const VkImageLayout		 src = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
	const VkImageAspectFlags all = VK_IMAGE_ASPECT_DEPTH_BIT | (vk_has_stencil (s->desc.format) ? VK_IMAGE_ASPECT_STENCIL_BIT : 0);
	const VkImageMemoryBarrier2 b = {
		.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
		.srcStageMask = back ? VK_PIPELINE_STAGE_2_COPY_BIT : VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
		.srcAccessMask = back ? 0 : VK_ACCESS_2_MEMORY_WRITE_BIT,
		.dstStageMask = back ? VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT : VK_PIPELINE_STAGE_2_COPY_BIT,
		.dstAccessMask = back ? VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT : VK_ACCESS_2_TRANSFER_READ_BIT,
		.oldLayout = back ? src : s->home,
		.newLayout = back ? s->home : src,
		.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
		.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
		.image = s->image,
		.subresourceRange = {s->desc.format < QVK_D16 ? VK_IMAGE_ASPECT_COLOR_BIT : all, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS},
	};
	const VkDependencyInfo d = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .imageMemoryBarrierCount = 1, .pImageMemoryBarriers = &b};
	vkCmdPipelineBarrier2 (cb, &d);
}

static void CopyRows (VkCommandBuffer cb, const piece_t *p, VkBuffer to)
{
	const vk_image_slot			  *s = &Images ()[p->index - 1].slot;
	const bool					   is3d = s->desc.kind == QVK_3D;
	const VkImageAspectFlags	   aspect = p->stencil ? VK_IMAGE_ASPECT_STENCIL_BIT : s->desc.format >= QVK_D16 ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
	const VkBufferImageCopy2	   part = {.sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2,
										   .bufferOffset = p->at,
										   .imageSubresource = {aspect, (uint32_t) p->level, is3d ? 0 : (uint32_t) p->layer, 1},
										   .imageOffset = {0, 0, is3d ? p->layer : 0},
										   .imageExtent = {(uint32_t) p->width, (uint32_t) p->height, 1}};
	const VkCopyImageToBufferInfo2 info = {.sType = VK_STRUCTURE_TYPE_COPY_IMAGE_TO_BUFFER_INFO_2,
										   .srcImage = s->image,
										   .srcImageLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
										   .dstBuffer = to,
										   .regionCount = 1,
										   .pRegions = &part};
	vkCmdCopyImageToBuffer2 (cb, &info);
}

static void CopyPieces (VkCommandBuffer cb, void *ctx) // the pieces of an image lie one behind the other
{
	const piece_t *p = (const piece_t *) pieces.items;
	VkDeviceSize   base;
	const VkBuffer to = vk_buffer (qvk_all (readback), &base);
	uint32_t	   k, open = 0;
	(void) ctx;
	Wait (cb, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_WRITE_BIT, VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_READ_BIT);
	for (k = 0; k < pieces.count; k++, p++)
	{
		if (p->type == VKR_BYTES || p->type == VKR_RESULT_BYTES)
		{
			const VkBufferCopy2		part = {.sType = VK_STRUCTURE_TYPE_BUFFER_COPY_2, .srcOffset = p->ofs, .dstOffset = p->at, .size = p->size};
			const VkCopyBufferInfo2 info = {
				.sType = VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2, .srcBuffer = Buffers ()[p->index - 1].slot.buffer, .dstBuffer = to, .regionCount = 1, .pRegions = &part};
			vkCmdCopyBuffer2 (cb, &info);
			continue;
		}
		if (open != p->index)
		{
			if (open)
				Move (cb, &Images ()[open - 1].slot, true);
			Move (cb, &Images ()[p->index - 1].slot, false);
			open = p->index;
		}
		CopyRows (cb, p, to);
	}
	if (open)
		Move (cb, &Images ()[open - 1].slot, true);
	Wait (cb, VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_HOST_BIT, VK_ACCESS_2_HOST_READ_BIT);
}

// Textures' indices in a buffer: any word that could be one. What only looks like one costs a picture too many in the file.
static void ScanWords (const piece_t *p, const byte *data)
{
	const scan_t *s = (const scan_t *) scans.items;
	uint32_t	  k, at, word;
	for (k = 0; k < scans.count; k++, s++)
		if (s->buffer == p->index)
			for (at = VKR_ALIGN (q_max (s->lo, p->ofs), 4u); at + 4 <= q_min (s->end, p->ofs + p->size); at += 4)
			{
				memcpy (&word, data + (at - p->ofs), sizeof (word));
				if (word >> 20 < (uint32_t) vk_samplers ())
					UsePlace (word & INDEX_MASK, 0);
			}
}

static void FlushPieces (void)
{
	const byte *memory;
	uint32_t	k;
	if (!pieces.count || !vk_recording)
		return;
	vk_run_now (CopyPieces, NULL);
	memory = (const byte *) vk_buffer_slot_of (readback, "vr_record_frame")->mem.mapped;
	for (k = 0; k < pieces.count; k++) // (none is left once the file has failed)
	{
		const piece_t p = ((const piece_t *) pieces.items)[k];
		if (p.type == VKR_BYTES || p.type == VKR_RESULT_BYTES)
		{
			const vkr_bytes h = {head.rounds, p.ofs, p.size, 0};
			if (p.type == VKR_BYTES)
				ScanWords (&p, memory + p.at);
			Chunk ((vkr_type) p.type, p.index, &h, sizeof (h), memory + p.at, p.size);
		}
		else
		{
			const vkr_texels h = {head.rounds, p.level, p.layer, RawOf (&Images ()[p.index - 1].slot, p.stencil), p.width, p.height, {0}};
			Chunk ((vkr_type) p.type, p.index, &h, sizeof (h), memory + p.at, p.size);
		}
	}
	pieces.count = 0;
}

static void AddPiece (piece_t p)
{
	const piece_t *last = pieces.count ? (const piece_t *) pieces.items + pieces.count - 1 : NULL;
	p.at = last ? VKR_ALIGN (last->at + last->size, 256u) : 0;
	if (last && (uint64_t) p.at + p.size > readbacksize)
	{
		FlushPieces ();
		p.at = 0;
	}
	if (!vk_recording)
		return;
	if (p.size > readbacksize)
	{
		if (readback.id)
			qvk_buffer_destroy (&readback);
		readbacksize = q_max (p.size, BATCH_BYTES);
		readback = vk_chunk_create ("the recorder's memory", readbacksize, VKM_READBACK);
	}
	*(piece_t *) Add (&pieces, 1, sizeof (p)) = p;
}

static void AddImage (vkr_type type, uint32_t n)
{
	const recimage_t r = Images ()[n - 1];
	const int		 aspects = vk_has_stencil (r.slot.desc.format) && !(type == VKR_RESULT && r.nostencil) ? 2 : 1;
	int				 level, layer, k, w, h, depth;
	for (k = 0; k < aspects; k++)
		for (level = 0; level < r.slot.desc.levels; level++)
		{
			vk_image_level_size (&r.slot.desc, level, &w, &h, &depth);
			for (layer = 0; layer < (r.slot.desc.kind == QVK_3D ? depth : vk_image_layers (&r.slot.desc)); layer++)
				AddPiece ((piece_t) {.type = type,
									 .index = n,
									 .level = level,
									 .layer = layer,
									 .width = w,
									 .height = h,
									 .stencil = k == 1,
									 .size = vk_texel_bytes (RawOf (&r.slot, k == 1)) * (uint32_t) w * (uint32_t) h});
		}
}

static bool Readable (const vk_image_slot *s) { return s->desc.samples == 1 && !(s->desc.use & QVK_TILE) && (s->ours || s->desc.use & QVK_COPIED); }

static void AddBuffer (vkr_type type, uint32_t n, uint32_t at, uint32_t end)
{
	for (; at < end; at += BATCH_BYTES)
		AddPiece ((piece_t) {.type = type, .index = n, .ofs = at, .size = q_min (end - at, BATCH_BYTES)});
}

static void SaveBuffers (void)
{
	uint32_t n, at, end;
	for (n = 1; n <= buffers.count; n++) // (none is left once the file has failed)
	{
		recbuffer_t *b = &Buffers ()[n - 1];
		if (b->lo >= b->end)
			continue;
		at = b->lo & ~3u; // whole words
		end = VKR_ALIGN (b->end, 4u);
		b->lo = NEVER;
		b->end = 0;
		if (!b->mapped && b->knownend)
		{
			if (at >= b->knownlo && end <= b->knownend)
				continue;
			at = q_min (at, b->knownlo); // all that was asked of it so far
			end = q_max (end, b->knownend);
		}
		b->knownlo = at;
		b->knownend = end;
		AddBuffer (VKR_BYTES, n, at, end);
	}
	FlushPieces ();
}

static void SaveImages (void)
{
	uint32_t n;
	for (n = 1; n <= images.count; n++)
	{
		recimage_t *r = &Images ()[n - 1];
		const bool	before = !r->known && r->need < r->over;
		if (r->need == NEVER && r->over == NEVER)
			continue;
		r->known = true;
		r->need = r->over = NEVER;
		if (!before || r->slot.lost || r->slot.desc.use & QVK_TILE)
			continue;
		if (Readable (&r->slot))
			AddImage (VKR_TEXELS, n);
		else
			vk_record_left_out (va ("what \"%s\" (%s) held before the frame", r->slot.name, r->slot.ours ? "several samples" : "a runtime's, not made for copies"));
	}
	FlushPieces ();
}

void vk_record_round (const char *inpass)
{
	int s;
	if (inpass)
	{
		Fail (va ("something was read in the middle of the pass \"%s\"", inpass));
		return;
	}
	if (!calls.count)
		return;
	SaveBuffers (); // (its words name more images)
	SaveImages ();
	Chunk (VKR_CALLS, head.rounds, calls.items, calls.count, NULL, 0);
	head.rounds++;
	calls.count = scans.count = 0;
	sequence = 0;
	for (s = 0; s < QVK_STREAMS; s++)
		viewknown[s] = false;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Beginning and end.

static void Begin (void)
{
	asked = false;
	FreeAll ();
	file = fopen (path, "wb+");
	placeseen = (uint8_t *) calloc (vk_tablemax, 1);
	if (!file || !placeseen)
	{
		Con_SafePrintf ("vr_record_frame: FAIL cannot write %s\n", path);
		FreeAll ();
		return;
	}
	filebytes = 0;
	sequence = passes = draws = dispatches = 0;
	began = Sys_DoubleTime ();
	memset (&head, 0, sizeof (head));
	memset (viewknown, 0, sizeof (viewknown));
	vk_recording = true;
	Chunk (VKR_HEAD, 0, &head, sizeof (head), NULL, 0); // (written again when all is known)
	vk_pipelines_patient (true);						// (a draw left out for want of a pipeline would be in the file)
}

// Without what an upload changed after the last use: the calls don't tell of that.
static void SaveResults (void)
{
	uint32_t n;
	for (n = 1; n <= images.count; n++)
	{
		const recimage_t *r = &Images ()[n - 1];
		if (r->written && r->known && !r->dropped && vk_image_alive (r->handle) && !vk_image (r->handle)->lost && Readable (&r->slot))
			AddImage (VKR_RESULT, n);
	}
	for (n = 1; n <= buffers.count; n++)
	{
		const recbuffer_t *b = &Buffers ()[n - 1];
		if (b->written && b->knownend && !b->mapped && vk_buffer_alive (b->handle))
			AddBuffer (VKR_RESULT_BYTES, n, b->wrotelo & ~3u, VKR_ALIGN (b->wroteend, 4u));
	}
	FlushPieces ();
}

static void SaveNames (void)
{
	uint32_t n;
	for (n = 1; n <= images.count; n++)
	{
		const recimage_t *r = &Images ()[n - 1];
		vkr_image		  out = {.desc = r->slot.desc, .ours = r->slot.ours, .written = r->written, .home = (int32_t) r->slot.home};
		out.desc.name = NULL;
		q_strlcpy (out.name, r->slot.name, sizeof (out.name));
		Chunk (VKR_IMAGE, n, &out, sizeof (out), NULL, 0);
	}
	for (n = 1; n <= buffers.count; n++)
	{
		const recbuffer_t *b = &Buffers ()[n - 1];
		vkr_buffer		   out = {.size = b->slot.size, .mapped = b->mapped, .written = b->written};
		q_strlcpy (out.name, b->slot.name, sizeof (out.name));
		Chunk (VKR_BUFFER, n, &out, sizeof (out), NULL, 0);
	}
	for (n = 1; n <= programs.count; n++)
	{
		const vk_program *p = &vk_programs (NULL)[((const uint16_t *) programs.items)[n - 1]];
		vkr_program		  out = {.blocksize = p->blocksize};
		q_strlcpy (out.name, p->name, sizeof (out.name));
		Chunk (VKR_PROGRAM, n, &out, sizeof (out), NULL, 0);
	}
	Chunk (VKR_PLACE, 0, places.items, places.count * sizeof (vkr_place), NULL, 0);
	Chunk (VKR_END, 0, NULL, 0, NULL, 0);
}

static void Finish (void)
{
	const uint64_t before = filebytes;
	int			   k;
	if (!head.rounds)
	{
		Fail ("the frame called nothing of the core");
		return;
	}
	SaveResults ();
	SaveNames ();
	if (!vk_recording)
		return;
	head.magic = VKR_MAGIC;
	head.structs = VKR_STRUCTS;
	head.pack = vk_pack_hash ();
	head.settings = vk_settings_word ();
	head.tiler = vk_caps.tiler;
	head.whole = true;
	head.numsamplers = (uint32_t) vk_samplers ();
	for (k = 0; k < (int) countof (head.samplers); k++)
		head.samplers[k] = vk_sampler_at ((uint32_t) k);
	vk_sampler_settings_now (&head.filtermode, &head.anisotropy, &head.worldbias, &head.canvasbias);
	q_strlcpy (head.device, vk_caps.name, sizeof (head.device));
	fseek (file, (long) sizeof (vkr_chunk), SEEK_SET);
	Bytes (&head, sizeof (head));
	good = vk_recording && fclose (file) == 0;
	file = NULL;
	Con_SafePrintf ("vr_record_frame: %s%s: %u passes, %u draws, %u dispatches in %u round%s; %u images, %u buffers, %u programs; %.1f MB before the frame, %.1f MB after it; %.1f s\n",
					good ? "" : "FAIL (is the disk full?) ", path, passes, draws, dispatches, head.rounds, head.rounds == 1 ? "" : "s", images.count, buffers.count, programs.count,
					(double) before / 1048576.0, (double) (filebytes - before) / 1048576.0, Sys_DoubleTime () - began);
	Stop ();
}

bool vk_record_good (void) { return good; }

bool vk_record_ask (const char *where)
{
	if (vk_recording || strlen (where) >= sizeof (path))
		return false;
	q_strlcpy (path, where, sizeof (path));
	asked = true;
	good = false;
	return true;
}

void vk_record_frame (bool opens)
{
	if (!opens && vk_recording)
		Finish ();
	else if (opens && asked)
		Begin ();
}

static void RecordFrame_f (void)
{
	if (!qvk_native_device ()->device)
		Con_Printf ("vr_record_frame: FAIL no device\n");
	else if (Cmd_Argc () != 2)
		Con_Printf ("vr_record_frame <file>: the next frame, for Misc/quakevr/vulkan/replay/replay.py\n");
	else
		vk_record_ask (Cmd_Argv (1));
}

void vk_record_commands (void)
{
	if (havecommand)
		return;
	havecommand = true;
	Cmd_AddCommand ("vr_record_frame", RecordFrame_f);
}

#else
void vk_record_commands (void) {}
bool vk_record_ask (const char *where)
{
	(void) where;
	return false;
}
bool vk_record_good (void) { return false; }
void vk_record_frame (bool opens) { (void) opens; }
void vk_record_round (const char *inpass) { (void) inpass; }
void vk_record_left_out (const char *what) { (void) what; }
void vk_record_gone (qvk_image i) { (void) i; }
void vk_record_pass (qvk_cmd *c, bool begin) { (void) c, (void) begin; }
void vk_record_stencil (qvk_cmd *c, uint8_t stencil) { (void) c, (void) stencil; }
void vk_record_draw (qvk_cmd *c, const qvk_draw_desc *d) { (void) c, (void) d; }
void vk_record_dispatch (qvk_cmd *c, const qvk_dispatch_desc *d) { (void) c, (void) d; }
void vk_record_viewports (qvk_cmd *c, const qvk_rect *r, int count) { (void) c, (void) r, (void) count; }
void vk_record_clear (qvk_cmd *c, int target, qvk_rect r, const float value[4]) { (void) c, (void) target, (void) r, (void) value; }
void vk_record_mips (qvk_cmd *c, qvk_image i, int layer) { (void) c, (void) i, (void) layer; }
void vk_record_upload (qvk_image i, qvk_buffer b) { (void) i, (void) b; }
void vk_record_copy (qvk_cmd *c, qvk_image to, int tolevel, int tolayer, qvk_rect tr, qvk_image from, int fromlevel, int fromlayer, qvk_rect fr, int how)
{
	(void) c, (void) to, (void) tolevel, (void) tolayer, (void) tr, (void) from, (void) fromlevel, (void) fromlayer, (void) fr, (void) how;
}
#endif
