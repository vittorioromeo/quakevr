// replay.c -- runs a recorded frame (vr_record_frame, Quake/vk/vk_record.h) over and over without the game: does it still draw the same,
// and what does each pass cost the GPU when it is made otherwise. Built with Quake/vk's own files and selftest_main.c, which stands
// in for the engine; replay.py builds it, runs it on the PC, in WSL and on a headset, and has the list of the switches.
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "console.h"
#include "vk/vk_core.h"
#include "vk/vk_pack.h"
#include "vk/vk_record.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define SeekTo(f, at) _fseeki64 (f, (long long) (at), SEEK_SET)
#else
#define SeekTo(f, at) fseeko (f, (off_t) (at), SEEK_SET)
#endif
#define PLACE_MASK 0xFFFFFu
#define EYES_BYTES 176 // QvrEyes, prelude.glsl: two matrices, two positions, the target's size

typedef struct {
	vkr_image h;
	qvk_image image, plain; // plain: ours. A runtime's image is one of ours, wrapped
	uint32_t  contents;
} image_t;

typedef struct {
	vkr_buffer h;
	qvk_buffer buffer;
	uint32_t   contents;
} buffer_t;

typedef struct {
	uint32_t   type, index;
	vkr_texels t;
	vkr_bytes  b;
	uint64_t   at, size; // in the file
	byte	  *data;	 // when it was read
} content_t;

typedef struct {
	byte	*data;
	uint64_t size;
} round_t;

typedef struct { // a stream while its calls run
	const vkr_call *pass;	// the open one
	int				step, steps; // of the recording; that this replay runs
	int				eye;	// -1: as it was recorded; else a pass of two views is run as two, and this is the one
	qvk_cmd		   *c;
} stream_t;

typedef struct {
	char	 name[48];
	uint32_t count; // passes of that name a frame
	double	 now, sum, least;
} time_line_t;

typedef struct {
	int		  width, height, views;
	qvk_image image;
} ratemap_t;

static struct {
	const char *file, *out;
	int			times, steps, foveation; // steps 0: all; foveation -1: as it was recorded
	bool		check, apart, stores;
	float		tolerance, share; // of an image's numbers, percent, may be over the tolerance
} opt;

static FILE		  *file;
static vkr_head	   head;
static image_t	  *images;
static buffer_t	  *buffers;
static vkr_program *programs;
static uint16_t	  *program; // this pack's numbers; 0: no code for this device
static vkr_place  *places;
static content_t  *contents;
static round_t	  *rounds;
static uint32_t	   numimages, numbuffers, numprograms, numplaces, numcontents, numrounds;
static uint32_t	   secondeye[PLACE_MASK + 1]; // of a place that shows both eyes' layers: the place of the right one's
static bool		   anyrate;
static stream_t	   streams[QVK_STREAMS];
static uint32_t	   roundnow, leftout;
static byte		  *block; // a draw's, for the second eye: that has textures of its own
static uint32_t	   blockroom;
static ratemap_t   ratemaps[32];
static int		   numratemaps;
static time_line_t lines[256];
static int		   numlines, timedframes;
static double	   framesum, frameleast = 1e30;
static uint64_t	   lasttimed; // frame

static void *Room (void *list, uint32_t *count, uint32_t need, size_t bytes)
{
	if (need > *count)
	{
		list = realloc (list, need * bytes);
		if (!list)
			Sys_Error ("replay: out of memory");
		memset ((byte *) list + *count * bytes, 0, (need - *count) * bytes);
		*count = need;
	}
	return list;
}

static void Read (void *out, uint64_t size)
{
	if (size && fread (out, 1, size, file) != size)
		Sys_Error ("replay: %s is cut short", opt.file);
}

static void *ReadNew (uint64_t size)
{
	void *out = malloc (size ? size : 1);
	if (!out)
		Sys_Error ("replay: out of memory (%u MB)", (unsigned) (size >> 20));
	Read (out, size);
	return out;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The file.

static void ReadContent (const vkr_chunk *h, uint64_t at)
{
	content_t *c;
	contents = (content_t *) Room (contents, &numcontents, numcontents + 1, sizeof (*contents));
	c = &contents[numcontents - 1];
	c->type = h->type;
	c->index = h->index;
	if (h->type == VKR_BYTES || h->type == VKR_RESULT_BYTES)
		Read (&c->b, sizeof (c->b));
	else
		Read (&c->t, sizeof (c->t));
	c->at = at + (h->type == VKR_BYTES || h->type == VKR_RESULT_BYTES ? sizeof (c->b) : sizeof (c->t));
	c->size = h->bytes - (c->at - at);
}

static void ReadFile (void)
{
	vkr_chunk h;
	uint64_t  at = 0;
	file = fopen (opt.file, "rb");
	if (!file)
		Sys_Error ("replay: no file %s", opt.file);
	do
	{
		SeekTo (file, at);
		Read (&h, sizeof (h));
		at += sizeof (h);
		switch (h.type)
		{
		case VKR_HEAD:
			if (h.bytes != sizeof (head))
				Sys_Error ("replay: %s is no recorded frame of this version of the core", opt.file);
			Read (&head, sizeof (head));
			if (head.magic != VKR_MAGIC || !head.whole || (head.structs != VKR_STRUCTS && head.structs != VKR_STRUCTS_FOR (2)))
				Sys_Error ("replay: %s %s", opt.file, head.magic != VKR_MAGIC || !head.whole ? "is no recorded frame, or was never finished" : "was recorded by another version of the core");
			break;
		case VKR_IMAGE:
			images = (image_t *) Room (images, &numimages, h.index + 1, sizeof (*images));
			Read (&images[h.index].h, sizeof (vkr_image));
			break;
		case VKR_BUFFER:
			buffers = (buffer_t *) Room (buffers, &numbuffers, h.index + 1, sizeof (*buffers));
			Read (&buffers[h.index].h, sizeof (vkr_buffer));
			break;
		case VKR_PROGRAM:
			programs = (vkr_program *) Room (programs, &numprograms, h.index + 1, sizeof (*programs));
			Read (&programs[h.index], sizeof (vkr_program));
			break;
		case VKR_PLACE:
			places = (vkr_place *) ReadNew (h.bytes);
			numplaces = (uint32_t) (h.bytes / sizeof (*places));
			break;
		case VKR_TEXELS:
		case VKR_BYTES:
		case VKR_RESULT:
		case VKR_RESULT_BYTES:
			ReadContent (&h, at);
			break;
		case VKR_CALLS:
			rounds = (round_t *) Room (rounds, &numrounds, h.index + 1, sizeof (*rounds));
			rounds[h.index].size = h.bytes;
			rounds[h.index].data = (byte *) ReadNew (h.bytes);
			break;
		case VKR_END:
			break;
		default:
			Sys_Error ("replay: %s is broken (a chunk of type %u)", opt.file, h.type);
		}
		at += h.bytes;
	} while (h.type != VKR_END);
}

static byte *DataOf (content_t *c)
{
	if (!c->data)
	{
		SeekTo (file, c->at);
		c->data = (byte *) ReadNew (c->size);
	}
	return c->data;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Its objects, made anew.

// The right eye's layer of a picture of both, as an array of one layer: what a pass of that eye alone reads at layer 0.
static void ShowSecondEye (const vkr_place *p, uint32_t place)
{
	const vk_image_slot	 *slot = vk_image (images[p->image].plain);
	const bool			  depth = slot->desc.format >= QVK_D16;
	VkImageViewCreateInfo info = {
		.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
		.image = slot->image,
		.viewType = VK_IMAGE_VIEW_TYPE_2D_ARRAY,
		.format = p->view.as ? vk_format (p->view.as) : slot->format,
		.subresourceRange = {!depth ? VK_IMAGE_ASPECT_COLOR_BIT : p->view.aspect == QVK_ASPECT_STENCIL ? VK_IMAGE_ASPECT_STENCIL_BIT : VK_IMAGE_ASPECT_DEPTH_BIT, (uint32_t) p->view.level,
							 p->view.levels ? (uint32_t) p->view.levels : VK_REMAINING_MIP_LEVELS, 1, 1}};
	VkDescriptorImageInfo shown = {.imageLayout = slot->home};
	VkWriteDescriptorSet  write = {.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
								   .dstSet = vk_table,
								   .dstArrayElement = place,
								   .descriptorCount = 1,
								   .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
								   .pImageInfo = &shown};
	vk_must (vkCreateImageView (vk.device, &info, NULL, &shown.imageView), "vkCreateImageView"); // (gone with the program)
	vkUpdateDescriptorSets (vk.device, 1, &write, 0, NULL);
	secondeye[p->place] = place;
}

static bool BothEyes (const vkr_place *p)
{
	const qvk_image_desc *d = &images[p->image].h.desc;
	return d->kind == QVK_2D_ARRAY && d->layers == 2 && !p->view.layer && p->view.layers != 1;
}

static void MakeImages (void)
{
	uint32_t i, top = VK_FIRST_PLACE;
	for (i = 0; i < numplaces; i++)
		top = q_max (top, places[i].place + 1);
	if (top + numplaces >= vk_tablemax)
		Sys_Error ("replay: the frame's textures lie up to place %u of the table, this device has %u", top, vk_tablemax);
	vk_places_from (top);
	for (i = 1; i < numimages; i++)
	{
		image_t		  *m = &images[i];
		qvk_image_desc d = m->h.desc;
		d.name = m->h.name;
		// The engine rotates three independent images. Replaying a single recorded
		// frame repeatedly reuses one, so keep its read-to-write dependencies.
		d.use &= ~(uint32_t) QVK_IN_TURNS;
		if (opt.stores && d.use & QVK_TILE)
			d.use &= ~(uint32_t) QVK_TILE; // (kept in memory like the others)
		if (!m->h.ours)
			d.use |= QVK_COPIED | QVK_DRAWN;
		m->image = m->plain = qvk_image_create (&d);
		if (!m->h.ours)
			m->image = qvk_image_wrap (vk_image (m->plain)->image, &d, vk_image (m->plain)->format, vk_image (m->plain)->home);
	}
	for (i = 0; i < numplaces; i++)
	{
		vk_place_show (places[i].place, images[places[i].image].plain, &places[i].view);
		if (opt.apart && BothEyes (&places[i]))
			ShowSecondEye (&places[i], top + i);
	}
}

static void Make (void)
{
	uint32_t i;
	int		 count;
	for (i = 0; i < head.numsamplers; i++)
		if (qvk_sample ((qvk_image) {0}, head.samplers[i]) != i << 20)
			Sys_Error ("replay: sampler %u (%x) has another place here", i, head.samplers[i]);
	MakeImages ();
	for (i = 1; i < numbuffers; i++)
		buffers[i].buffer = qvk_buffer_create (buffers[i].h.name, buffers[i].h.size, NULL);
	program = (uint16_t *) calloc (numprograms + 1, sizeof (*program));
	vk_programs (&count);
	for (i = 1; i < numprograms; i++)
	{
		const uint16_t p = vk_pack_find (programs[i].name);
		if (!p || vk_programs (NULL)[p].blocksize != programs[i].blocksize)
			Sys_Error ("replay: the program \"%s\" %s", programs[i].name, p ? "has another block than when the frame was recorded" : "isn't in this pack");
		if (vk_programs (NULL)[p].stages)
			program[i] = p;
		else
			Con_SafePrintf ("replay: no code for \"%s\" on this device: its draws are left out\n", programs[i].name);
	}
	for (i = 0; i < numcontents; i++)
		if (contents[i].type == VKR_TEXELS)
			images[contents[i].index].contents |= 1u << q_min (contents[i].t.round, 31u);
		else if (contents[i].type == VKR_BYTES)
			buffers[contents[i].index].contents |= 1u << q_min (contents[i].b.round, 31u);
}

// What the frame finds there. Again before each run, where it writes itself or where a later round is given something else.
static bool Plant (uint32_t round, bool first)
{
	uint32_t i;
	bool	 any = false;
	for (i = 0; i < numcontents; i++)
	{
		content_t *c = &contents[i];
		bool	   again;
		if (c->type == VKR_RESULT || c->type == VKR_RESULT_BYTES || (c->type == VKR_BYTES ? c->b.round : c->t.round) != round)
			continue;
		if (c->type == VKR_BYTES)
			again = buffers[c->index].h.written || buffers[c->index].contents != 1u << round;
		else
			again = images[c->index].h.written || images[c->index].contents != 1u << round;
		if (!first && !again)
			continue;
		any = true;
		DataOf (c);
		if (c->type == VKR_BYTES)
			qvk_buffer_write (buffers[c->index].buffer, c->b.ofs, c->data, q_min (c->b.size, buffers[c->index].h.size - c->b.ofs));
		else
			vk_image_plant (qvk_stream_cmd (QVK_BEFORE), images[c->index].plain, c->t.level, c->t.layer, (qvk_format) c->t.as, c->data);
		if (!again && !(opt.apart && c->type == VKR_BYTES))
		{
			free (c->data);
			c->data = NULL;
		}
	}
	return any;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The calls.

static qvk_range Range (qvk_range r)
{
	r.buf = r.buf.id ? buffers[r.buf.id].buffer : (qvk_buffer) {0};
	return r;
}

// Full in the middle, a half and a quarter a side further out: strength 1 to 3 brings the edges inwards.
static qvk_image RateMap (int width, int height, int views)
{
	const float		 inner = 1.1f - 0.2f * (float) opt.foveation, outer = inner + 0.3f;
	// Quest 3 uses a shading rate image like the PC. Only a density map needs two channels.
	const bool density = !vk_caps.rate_image;
	const int tw = density ? 32 : vk_caps.rate_width, th = density ? 32 : vk_caps.rate_height;
	const int w = (width + tw - 1) / tw, h = (height + th - 1) / th, bytes = density ? 2 : 1;
	const qvk_image_desc d = {.name = "replay: foveation", .format = density ? QVK_RG8 : QVK_R8UI,
							  .kind = views == 2 ? QVK_2D_ARRAY : QVK_2D, .width = w, .height = h, .layers = views,
							  .use = QVK_RATE};
	byte *rows, texel0[4];
	int	  i, x, y;
	for (i = 0; i < numratemaps; i++)
		if (ratemaps[i].width == width && ratemaps[i].height == height && ratemaps[i].views == views)
			return ratemaps[i].image;
	if (numratemaps == (int) countof (ratemaps))
		Sys_Error ("replay: foveated passes of more than %d sizes", numratemaps);
	rows = (byte *) malloc ((size_t) w * h * bytes);
	for (y = 0; y < h; y++)
		for (x = 0; x < w; x++)
		{
			const float fx = ((float) x + 0.5f) / (float) w * 2.f - 1.f, fy = ((float) y + 0.5f) / (float) h * 2.f - 1.f, r = sqrtf (fx * fx + fy * fy);
			const int	ring = r < inner ? 0 : r < outer ? 1 : 2;
			if (density)
				rows[(y * w + x) * 2] = rows[(y * w + x) * 2 + 1] = (byte) (255 >> ring);
			else
				rows[y * w + x] = (byte) (ring << 2 | ring);
		}
	ratemaps[i] = (ratemap_t) {width, height, views, qvk_image_create (&d)};
	for (y = 0; y < views; y++)
		qvk_image_write (ratemaps[i].image, 0, y, (qvk_rect) {0, 0, w, h}, rows, 0);
	free (rows);
	if (density) // the CPU reads a density map as the pass begins: the GPU must have filled it by then
		qvk_read (ratemaps[i].image, 0, 0, (qvk_rect) {0, 0, 1, 1}, QVK_FMT_NONE, texel0);
	numratemaps++;
	return ratemaps[i].image;
}

static void Target (qvk_target *t, int eye)
{
	const bool kept = opt.stores;
	if (t->image.id && kept)
		t->store = QVK_STORE;
	t->image = t->image.id ? images[t->image.id].image : (qvk_image) {0};
	t->resolve = t->resolve.id ? images[t->resolve.id].image : (qvk_image) {0};
	if (eye >= 0)
		t->layer = t->resolvelayer = eye;
}

static void Pass (stream_t *s, const vkr_call *e, int eye)
{
	const vkr_step *steps = (const vkr_step *) (e + 1);
	const int		count = opt.steps ? q_min (opt.steps, e->count) : e->count;
	qvk_pass		chain[4];
	int				i, k;
	if (eye < 0 && opt.apart && steps[0].pass.views == 2)
		eye = 0;
	for (i = 0; i < count; i++)
	{
		qvk_pass *p = &chain[i];
		*p = steps[i].pass;
		p->name = steps[i].name;
		for (k = 0; k < 4; k++)
			Target (&p->color[k], eye);
		Target (&p->depth, eye);
		p->stencil_drop &= !opt.stores;
		if (eye >= 0)
			p->views = 1;
		p->rate = p->rate.id ? images[p->rate.id].image : (qvk_image) {0};
	}
	if (opt.foveation >= 0 && (anyrate ? chain[0].rate.id != 0 : e->stream == QVK_EYES && chain[0].depth.image.id))
	{
		const qvk_target	 *t = chain[0].color[0].image.id ? &chain[0].color[0] : &chain[0].depth;
		const qvk_image_desc *d = qvk_image_info (t->image);
		chain[0].rate = opt.foveation && vk_caps.foveation ? RateMap (d->width, d->height, q_max (chain[0].views, 1)) : (qvk_image) {0};
	}
	s->pass = e;
	s->step = 0;
	s->steps = count;
	s->eye = eye;
	s->c = qvk_pass_begin ((qvk_stream) e->stream, chain, count);
	if (!s->c)
		Sys_Error ("replay: the pass \"%s\" can't be begun", steps[0].name);
}

static const byte *BytesOf (qvk_range r) // (of the file's numbers) what the CPU gave the frame there
{
	uint32_t i;
	for (i = numcontents; i-- > 0;)
	{
		const content_t *c = &contents[i];
		if (c->type == VKR_BYTES && c->index == r.buf.id && c->b.round <= roundnow && c->b.ofs <= r.ofs && r.ofs + r.size <= c->b.ofs + c->b.size)
			return DataOf (&contents[i]) + (r.ofs - c->b.ofs);
	}
	return NULL;
}

static void View (qvk_cmd *c, const qvk_view *recorded, int eye)
{
	qvk_view v = *recorded;
	int		 k;
	for (k = 0; k < QVK_VIEW_BLOCKS; k++)
		v.block[k] = Range (v.block[k]);
	for (k = 0; k < QVK_VIEW_STORAGES; k++)
		v.storage[k] = Range (v.storage[k]);
	if (eye == 1)
	{
		const qvk_range r = recorded->block[QVK_VB_EYES];
		const byte	   *eyes = r.size >= EYES_BYTES ? BytesOf (r) : NULL;
		byte			swapped[EYES_BYTES];
		if (eyes)
		{
			memcpy (swapped, eyes + 64, 64);
			memcpy (swapped + 64, eyes, 64);
			memcpy (swapped + 128, eyes + 144, 16);
			memcpy (swapped + 144, eyes + 128, 16);
			memcpy (swapped + 160, eyes + 160, 16);
			v.block[QVK_VB_EYES] = qvk_upload (swapped, sizeof (swapped));
		}
		for (k = 0; k < QVK_VIEW_IMAGES; k++)
			if (secondeye[v.image[k] & PLACE_MASK])
				v.image[k] = (v.image[k] & ~PLACE_MASK) | secondeye[v.image[k] & PLACE_MASK];
	}
	qvk_set_view (c, &v);
}

static int Binds (qvk_bind *out, const byte *from, uint32_t count)
{
	uint32_t k;
	memcpy (out, from, count * sizeof (*out));
	for (k = 0; k < count; k++)
		out[k].r = Range (out[k].r);
	return (int) count;
}

static void Draw (qvk_cmd *c, const vkr_call *e, int eye)
{
	const byte	 *at = (const byte *) (e + 1);
	vkr_draw	  d;
	qvk_bind	  binds[32];
	const vk_field *f;
	const vk_program *p;
	uint32_t	  k, i, tex;
	memcpy (&d, at, sizeof (d));
	d.state.program = program[d.state.program];
	if (!d.state.program)
	{
		leftout++;
		return;
	}
	at += VKR_ALIGN ((uint32_t) sizeof (d), 8u);
	d.d.state = &d.state;
	d.d.block = d.d.blocksize ? at : NULL;
	Binds (binds, at + VKR_ALIGN (d.d.blocksize, 8u), d.d.numstorage);
	d.d.storage = binds;
	d.d.vertices[0] = Range (d.d.vertices[0]);
	d.d.vertices[1] = Range (d.d.vertices[1]);
	d.d.indices = Range (d.d.indices);
	d.d.indirect = Range (d.d.indirect);
	if (eye == 1 && d.d.blocksize)
	{
		block = (byte *) Room (block, &blockroom, d.d.blocksize, 1);
		memcpy (block, at, d.d.blocksize);
		d.d.block = block;
		p = &vk_programs (NULL)[d.state.program];
		for (k = 0, f = vk_fields () + p->firstfield; k < p->fields; k++, f++)
			for (i = 0; f->kind == QVK_2D_ARRAY && i < f->count; i++)
			{
				memcpy (&tex, block + f->offset + i * 4, 4);
				if (secondeye[tex & PLACE_MASK])
					tex = (tex & ~PLACE_MASK) | secondeye[tex & PLACE_MASK];
				memcpy (block + f->offset + i * 4, &tex, 4);
			}
	}
	qvk_draw (c, &d.d);
}

static void Dispatch (qvk_cmd *c, const vkr_call *e)
{
	const byte		 *at = (const byte *) (e + 1);
	qvk_dispatch_desc d;
	qvk_bind		  binds[32];
	qvk_bind_image	  stored[8];
	uint32_t		  k;
	memcpy (&d, at, sizeof (d));
	d.program = program[d.program];
	if (!d.program)
	{
		leftout++;
		return;
	}
	at += VKR_ALIGN ((uint32_t) sizeof (d), 8u);
	d.block = d.blocksize ? at : NULL;
	at += VKR_ALIGN (d.blocksize, 8u);
	Binds (binds, at, d.numstorage);
	at += d.numstorage * sizeof (qvk_bind);
	d.numimages = q_min (d.numimages, (uint32_t) countof (stored));
	memcpy (stored, at, d.numimages * sizeof (*stored));
	for (k = 0; k < d.numimages; k++)
		stored[k].image = stored[k].image.id ? images[stored[k].image.id].image : (qvk_image) {0};
	d.storage = binds;
	d.images = stored;
	d.indirect = Range (d.indirect);
	qvk_dispatch (c, &d);
}

static void Copy (qvk_cmd *c, const vkr_call *e)
{
	const vkr_copy *p = (const vkr_copy *) (e + 1);
	if (e->op == VKR_MIPS)
		qvk_mips (c, images[p->to].image, p->tolayer);
	else if (e->op == VKR_COPY)
		qvk_copy (c, images[p->to].image, p->tolevel, p->tolayer, p->tr.x, p->tr.y, images[p->from].image, p->fromlevel, p->fromlayer, p->fr);
	else
		qvk_scale (c, images[p->to].image, p->tolevel, p->tolayer, p->tr, images[p->from].image, p->fromlevel, p->fromlayer, p->fr, e->op == VKR_SCALE_LINEAR);
}

static void Calls (const byte *from, const byte *end, int only, int eye);

static void One (const vkr_call *e, int eye)
{
	stream_t *s = &streams[e->stream];
	if (e->op == VKR_PASS)
	{
		Pass (s, e, eye);
		return;
	}
	if (s->pass)
	{
		if (e->op == VKR_NEXT)
		{
			if (++s->step < s->steps)
				qvk_pass_next (s->c);
			return;
		}
		if (e->op == VKR_PASS_END)
		{
			const byte *begin = (const byte *) s->pass;
			const int	was = s->eye;
			while (s->c->step + 1 < s->c->steps) // (an error had jumped out of it)
				qvk_pass_next (s->c);
			qvk_pass_end (s->c);
			s->pass = NULL;
			if (was == 0)
				Calls (begin, (const byte *) (e + 1), (int) e->stream, 1);
			return;
		}
		if (s->step >= s->steps) // (a step that this replay doesn't run)
			return;
	}
	else
		s->c = qvk_stream_cmd ((qvk_stream) e->stream);
	// v2 kept just one word for the frame. The world and even adjacent model
    // batches can require different specialisation constants in the same pass.
    if (head.structs == VKR_STRUCTS && (e->op == VKR_DRAW || e->op == VKR_DISPATCH))
        qvk_constants (e->settings);
    switch (e->op)
    {
    case VKR_VIEWPORTS:
		qvk_viewports (s->c, (const qvk_rect *) (e + 1), e->count);
		break;
	case VKR_CLEAR:
	{
		const vkr_clear *k = (const vkr_clear *) (e + 1);
		qvk_clear_rect (s->c, k->target, k->r, k->value);
		break;
	}
	case VKR_STENCIL:
		qvk_stencil_default (s->c, (uint8_t) e->count);
		break;
	case VKR_VIEW:
		View (s->c, (const qvk_view *) (e + 1), s->pass ? s->eye : -1);
		break;
	case VKR_DRAW:
		Draw (s->c, e, s->eye);
		break;
	case VKR_DISPATCH:
		Dispatch (s->c, e);
		break;
	case VKR_COPY:
	case VKR_SCALE:
	case VKR_SCALE_LINEAR:
	case VKR_MIPS:
		Copy (s->c, e);
		break;
	default:
		Sys_Error ("replay: a call of kind %d", e->op);
	}
}

static void Calls (const byte *from, const byte *end, int only, int eye) // only: this stream's, or -1
{
	while (from < end)
	{
		const vkr_call *e = (const vkr_call *) from;
		from += sizeof (*e) + e->bytes;
		if (only < 0 || (int) e->stream == only)
			One (e, eye);
	}
}

static void FindRates (void)
{
	uint32_t r;
	for (r = 0; r < numrounds; r++)
	{
		const byte *at = rounds[r].data, *end = at + rounds[r].size;
		while (at < end)
		{
			const vkr_call *e = (const vkr_call *) at;
			if (e->op == VKR_PASS)
				anyrate |= ((const vkr_step *) (e + 1))->pass.rate.id != 0;
			at += sizeof (*e) + e->bytes;
		}
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// What it costs.

static void OnePass (void *ctx, const char *name, qvk_stream s, uint64_t from, uint64_t to)
{
	int k;
	(void) s;
	for (k = 0; k < numlines && strcmp (lines[k].name, name); k++)
		;
	if (k == (int) countof (lines))
		return;
	if (k == numlines)
	{
		q_strlcpy (lines[k].name, name, sizeof (lines[k].name));
		lines[k].least = 1e30;
		numlines++;
	}
	if (lines[k].now < 0.0)
	{
		lines[k].now = 0.0;
		lines[k].count = 0;
	}
	lines[k].now += (double) (to - from) * 1e-6;
	lines[k].count++;
	*(double *) ctx += (double) (to - from) * 1e-6;
}

static void TakeTimes (void)
{
	double			sum = 0.0;
	uint64_t		number;
	int				k;
	for (k = 0; k < numlines; k++)
		lines[k].now = -1.0;
	number = qvk_pass_times (OnePass, &sum);
	if (number == lasttimed || sum <= 0.0) // (the frames that only put things back have no passes)
		return;
	lasttimed = number;
	timedframes++;
	framesum += sum;
	frameleast = q_min (frameleast, sum);
	for (k = 0; k < numlines; k++)
		if (lines[k].now >= 0.0)
		{
			lines[k].sum += lines[k].now;
			lines[k].least = q_min (lines[k].least, lines[k].now);
		}
}

static void SayTimes (void)
{
	int k;
	if (!timedframes)
		return;
	Con_SafePrintf ("replay:   mean ms   least ms   pass (of %d frames that were timed)\n", timedframes);
	for (k = 0; k < numlines; k++)
		Con_SafePrintf ("replay: %9.3f  %9.3f   %s%s\n", lines[k].sum / timedframes, lines[k].least, lines[k].name, lines[k].count > 1 ? va (" x%u", lines[k].count) : "");
	Con_SafePrintf ("replay: %9.3f  %9.3f   all passes\n", framesum / timedframes, frameleast);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Is it the same picture?

static void WritePicture (const content_t *c, const float *rgba)
{
	char  path[1024], *p;
	FILE *f;
	int	  x, y, k;
	q_snprintf (path, sizeof (path), "%s/%03u_%s_%d_%d%s.ppm", opt.out, c->index, images[c->index].h.name, c->t.level, c->t.layer, c->t.as == QVK_R8UI ? "_stencil" : "");
	for (p = path + strlen (opt.out) + 1; *p; p++)
		if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') || *p == '.' || *p == '_' || *p == '-'))
			*p = '_';
	f = fopen (path, "wb");
	if (!f)
	{
		Con_SafePrintf ("replay: cannot write %s\n", path);
		return;
	}
	fprintf (f, "P6\n%d %d\n255\n", c->t.width, c->t.height);
	for (y = 0; y < c->t.height; y++) // (a runtime's image has its first row on top, ours below)
		for (x = 0; x < c->t.width; x++)
			for (k = 0; k < 3; k++)
				fputc ((int) (CLAMP (0.f, rgba[((images[c->index].h.ours ? c->t.height - 1 - y : y) * c->t.width + x) * 4 + k], 1.f) * 255.f + 0.5f), f);
	fclose (f);
}

static int ByWord (const void *a, const void *b)
{
	const uint32_t x = *(const uint32_t *) a, y = *(const uint32_t *) b;
	return x < y ? -1 : x > y;
}

// What the shaders wrote into buffers. Whoever counts up with an atomic gives his records another order each time: then the same words
// must be there, in any order.
static bool CompareBuffers (void)
{
	uint32_t i, k, parts = 0, exact = 0, bad = 0;
	for (i = 0; i < numcontents; i++)
	{
		content_t	  *c = &contents[i];
		const uint32_t words = c->b.size / 4;
		uint32_t	  *want, *got, over = 0;
		if (c->type != VKR_RESULT_BYTES)
			continue;
		parts++;
		want = (uint32_t *) DataOf (c);
		got = (uint32_t *) calloc (words + 1, 4);
		if (!got)
			Sys_Error ("replay: out of memory");
		k = q_min (words * 4, buffers[c->index].h.size - c->b.ofs);
		qvk_read_buffer ((qvk_range) {buffers[c->index].buffer, c->b.ofs, k}, got);
		if (!memcmp (want, got, k))
			exact++;
		else
		{
			qsort (want, k / 4, 4, ByWord);
			qsort (got, k / 4, 4, ByWord);
			for (k /= 4; k--;)
			{
				float a, b;
				memcpy (&a, &want[k], 4);
				memcpy (&b, &got[k], 4);
				over += want[k] != got[k] && !(opt.tolerance > 0.f && fabsf (a - b) <= opt.tolerance * q_max (fabsf (a), 1e-6f));
			}
			if ((double) over * 100.0 > (double) opt.share * words)
			{
				bad++;
				Con_SafePrintf ("replay: buffer \"%s\": %u of the %u words that shaders wrote at %u are others\n", buffers[c->index].h.name, over, words, c->b.ofs);
			}
		}
		free (c->data);
		c->data = NULL;
		free (got);
	}
	Con_SafePrintf ("REPLAY buffers: %s (%u parts that shaders wrote, %u the same to the bit, %u in another order%s, %u not)\n", bad ? "FAIL" : "PASS", parts, exact, parts - exact - bad,
					opt.tolerance > 0.f ? " or nearly" : "", bad);
	return !bad;
}

static bool Compare (void)
{
	uint32_t i, parts = 0, exact = 0, bad = 0;
	float	 most = 0.f;
	for (i = 0; i < numcontents; i++)
	{
		content_t		*c = &contents[i];
		const qvk_format raw = (qvk_format) c->t.as, as = raw >= QVK_D16 ? QVK_R32F : raw;
		const uint32_t	 texels = (uint32_t) (c->t.width * c->t.height);
		byte			*want, *got;
		float			*a, *b, worst = 0.f;
		uint32_t		 k, over = 0;
		if (c->type != VKR_RESULT)
			continue;
		parts++;
		want = (byte *) malloc ((size_t) texels * vk_texel_bytes (as));
		got = (byte *) malloc ((size_t) texels * vk_texel_bytes (as));
		a = (float *) malloc ((size_t) texels * 16);
		b = (float *) malloc ((size_t) texels * 16);
		if (!want || !got || !a || !b)
			Sys_Error ("replay: out of memory");
		vk_convert (raw, DataOf (c), as, want, texels);
		free (c->data);
		c->data = NULL;
		qvk_read (images[c->index].plain, c->t.level, c->t.layer, (qvk_rect) {0, 0, c->t.width, c->t.height}, as, got);
		vk_convert (as, got, QVK_RGBA32F, b, texels);
		if (opt.out)
			WritePicture (c, b);
		if (!memcmp (want, got, (size_t) texels * vk_texel_bytes (as)))
			exact++;
		else
		{
			vk_convert (as, want, QVK_RGBA32F, a, texels);
			for (k = 0; k < texels * 4; k++)
				if (!(a[k] == b[k] || (a[k] != a[k] && b[k] != b[k])))
				{ // (of a number over 1: its share)
					const float d = fabsf (a[k] - b[k]) / q_max (fabsf (a[k]), 1.f);
					over += !(d <= opt.tolerance);
					worst = q_max (worst, d == d ? d : 1e30f);
				}
			most = q_max (most, worst);
			if ((double) over * 100.0 > (double) opt.share * texels * 4)
			{
				bad++;
				Con_SafePrintf ("replay: \"%s\" level %d layer %d%s: %u of %u numbers differ by more than %g, at most by %g\n", images[c->index].h.name, c->t.level, c->t.layer,
								raw == QVK_R8UI && images[c->index].h.desc.format >= QVK_D16 ? " (stencil)" : "", over, texels * 4, opt.tolerance, worst);
			}
		}
		free (want);
		free (got);
		free (a);
		free (b);
	}
	Con_SafePrintf ("REPLAY check: %s (%u pictures that the frame left, %u the same to the bit, %u within %g but for at most %g %% of their numbers, %u not; the farthest number %g)\n", bad || !parts ? "FAIL" : "PASS", parts, exact,
					parts - exact - bad, opt.tolerance, opt.share, bad, most);
	return !bad && parts;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static const char *Word (const char *name)
{
	const int p = COM_CheckParm (name);
	return p && p + 1 < com_argc ? com_argv[p + 1] : NULL;
}

int VK_Replay (void)
{
	const qvk_init_desc d = {.validate = COM_CheckParm ("-vkdebug") != 0, .mobile = COM_CheckParm ("-vkmobile") != 0};
	const char		   *times = Word ("-times"), *steps = Word ("-steps"), *foveation = Word ("-foveation"), *tolerance = Word ("-tolerance"), *share = Word ("-share"), *eyes = Word ("-eyes");
	bool				good = true;
	uint32_t			r;
	int					i;
	opt.file = Word ("-replay");
	opt.out = Word ("-pictures");
	opt.times = times ? q_max (atoi (times), 1) : 100;
	opt.steps = steps ? atoi (steps) : 0;
	opt.foveation = foveation ? CLAMP (0, atoi (foveation), 3) : -1;
	opt.tolerance = tolerance ? (float) atof (tolerance) : 0.f;
	opt.share = share ? (float) atof (share) : 0.f;
	opt.check = COM_CheckParm ("-check") != 0;
	opt.stores = COM_CheckParm ("-stores") != 0;
	opt.apart = eyes && !strcmp (eyes, "apart");
	if (!opt.file || !qvk_init (&d))
	{
		Con_SafePrintf ("REPLAY: FAIL (%s)\n", opt.file ? "no device" : "-replay <file>");
		return 1;
	}
	if (opt.apart || opt.stores || opt.steps)
		vk_checking = false; // (it knows neither the places that this program writes itself, nor why a step is missing)
	ReadFile ();
	FindRates ();
	Con_SafePrintf ("replay: %s, recorded on %s%s: %u images, %u buffers, %u programs, %u round%s\n", opt.file, head.device, head.tiler ? " (a tiler)" : "", numimages ? numimages - 1 : 0,
					numbuffers ? numbuffers - 1 : 0, numprograms ? numprograms - 1 : 0, numrounds, numrounds == 1 ? "" : "s");
	if (head.pack != vk_pack_hash ())
		Con_SafePrintf ("replay: another shader pack than the recording's\n");
	if (opt.foveation > 0 && !vk_caps.foveation)
		Con_SafePrintf ("replay: this device has no foveation: -foveation does nothing\n");
	vk_pipelines_patient (true);
	qvk_constants (head.settings);
	qvk_sampler_settings (head.filtermode, head.anisotropy, head.worldbias, head.canvasbias);
	Make ();
	Plant (0, true);
	qvk_frame_end ();
	for (i = 0; i < opt.times; i++)
	{
		if (i && Plant (0, false))
			qvk_frame_end (); // (by itself: what it costs isn't the frame's)
		for (r = 0; r < numrounds; r++)
		{
			roundnow = r;
			if (r)
				Plant (r, true);
			Calls (rounds[r].data, rounds[r].data + rounds[r].size, -1, -1);
			if (r + 1 < numrounds)
				qvk_submit (QVK_WINDOW);
		}
		qvk_frame_end ();
		TakeTimes ();
	}
	for (i = 0; i < 4; i++)
	{
		qvk_frame_end ();
		TakeTimes ();
	}
	qvk_wait_idle ();
	SayTimes ();
	if (leftout)
		Con_SafePrintf ("replay: %u draws and dispatches a frame were left out\n", leftout / (uint32_t) opt.times);
	if (opt.check || opt.out)
	{
		good = Compare ();
		good &= CompareBuffers ();
		good |= !opt.check;
	}
	good &= !vk_errors;
	vk_validation_print ();
	good &= !vk_validation_errors ();
	qvk_shutdown ();
	Con_SafePrintf ("REPLAY: %s (%d times on %s; %s; %u errors of the core)\n", good ? "PASS" : "FAIL", opt.times, vk_caps.name, d.validate ? "under validation" : "without validation", vk_errors);
	return good ? 0 : 1;
}
