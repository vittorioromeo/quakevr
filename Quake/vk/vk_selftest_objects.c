// Quake/vk/vk_selftest_objects.c -- `-vkselftest objects`: 100,000 creates, writes, grows and destroys over 500 frames with a copy of
// every content on the CPU, reads back compared with it, memory back to its start; a runtime's image read with GL's rows; a load
// between two frames; faults on purpose, which must be reported.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include <math.h>

#if VK_DEVELOPER
#define OPERATIONS 100000
#define FRAMES	   500
#define MOSTBUFFERS 700
#define MOSTIMAGES	500

typedef struct {
	qvk_buffer b;
	uint32_t   size;
	byte	  *data, *known; // known: 1 for every byte that somebody wrote
} testbuffer_t;

typedef struct {
	qvk_image	   i;
	qvk_image_desc d;
	int			   layers;
	byte		 **data; // of each level and layer: its texels, or NULL as long as they aren't all known
} testimage_t;

static testbuffer_t buffers[MOSTBUFFERS];
static testimage_t	images[MOSTIMAGES];
static uint64_t		seed;
static uint32_t		made, written, grown, gone, compared;

static uint32_t Random (void)
{
	seed ^= seed << 13;
	seed ^= seed >> 7;
	seed ^= seed << 17;
	return (uint32_t) (seed >> 16);
}

static uint32_t Below (uint32_t n) { return Random () % n; }

static void *Need (size_t size)
{
	void *p = calloc (1, q_max (size, (size_t) 1));
	if (!p)
		Sys_Error ("selftest: out of memory");
	return p;
}

static void Fill (byte *p, size_t size)
{
	const uint32_t a = Random () | 1;
	uint32_t	   v = Random ();
	size_t		   i;
	for (i = 0; i < size; i++, v = v * 1664525 + a)
		p[i] = (byte) (v >> 24);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static uint32_t SomeSize (void)
{
	const uint32_t kind = Below (1000);
	return kind < 2 ? (17u << 20) + Below (1 << 20) /* over 16 MB: memory of its own */ : kind < 40 ? 1 + Below (1 << 20) : kind < 300 ? 1 + Below (1 << 16) : 1 + Below (1 << 12);
}

static void MakeBuffer (testbuffer_t *t)
{
	t->size = SomeSize ();
	t->data = (byte *) Need (t->size);
	t->known = (byte *) Need (t->size);
	made++;
	if (Below (3))
	{
		Fill (t->data, t->size);
		memset (t->known, 1, t->size);
		t->b = qvk_buffer_create ("test buffer", t->size, t->data);
	}
	else
		t->b = qvk_buffer_create ("test buffer", t->size, NULL);
}

static void WriteBuffer (testbuffer_t *t)
{
	const uint32_t ofs = Below (t->size), size = q_min (1 + Below (Below (8) ? 4096 : 1 << 20), t->size - ofs);
	Fill (t->data + ofs, size);
	memset (t->known + ofs, 1, size);
	qvk_buffer_write (t->b, ofs, t->data + ofs, size);
	written++;
}

static void GrowBuffer (testbuffer_t *t)
{
	const uint32_t size = t->size + 1 + Below (q_min (t->size, 1u << 20) + 64);
	byte		  *data = (byte *) Need (size), *known = (byte *) Need (size);
	memcpy (data, t->data, t->size);
	memcpy (known, t->known, t->size);
	free (t->data);
	free (t->known);
	t->data = data;
	t->known = known;
	t->size = size;
	qvk_buffer_grow (&t->b, size);
	grown++;
}

static void DropBuffer (testbuffer_t *t)
{
	qvk_buffer_destroy (&t->b);
	free (t->data);
	free (t->known);
	memset (t, 0, sizeof (*t));
	gone++;
}

static void CompareBytes (const testbuffer_t *t, uint32_t ofs, uint32_t size, const byte *got, const char *what)
{
	uint32_t i;
	for (i = 0; i < size && (!t->known[ofs + i] || got[i] == t->data[ofs + i]); i++)
		;
	vk_check (i == size, "%s: byte %u of a buffer of %u is %02x, not %02x", what, ofs + i, t->size, i < size ? got[i] : 0, i < size ? t->data[ofs + i] : 0);
	compared++;
}

static void CompareBuffer (const testbuffer_t *t)
{
	const uint32_t ofs = Below (4) ? 0 : Below (t->size), size = t->size - ofs;
	byte		  *got = (byte *) Need (size);
	if (qvk_read_buffer ((qvk_range) {t->b, ofs, size}, got))
		CompareBytes (t, ofs, size, got, "qvk_read_buffer");
	else
		vk_check (false, "qvk_read_buffer refused");
	free (got);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static byte **Part (testimage_t *t, int level, int layer) { return &t->data[level * t->layers + layer]; } // (a 3D image: the slices of level 0 are the most)

static size_t LevelBytes (const testimage_t *t, int level, int *w, int *h, int *layers)
{
	int depth;
	vk_image_level_size (&t->d, level, w, h, &depth);
	*layers = t->d.kind == QVK_3D ? depth : t->layers;
	return (size_t) *w * *h * vk_texel_bytes (t->d.format);
}

static void WriteImagePart (testimage_t *t, int level, int layer, bool whole)
{
	const uint32_t texel = vk_texel_bytes (t->d.format);
	int			   w, h, layers, y, rowbytes;
	const size_t   bytes = LevelBytes (t, level, &w, &h, &layers);
	byte		 **data = Part (t, level, layer), *rows;
	qvk_rect	   r = {0, 0, w, h};
	if (!*data)
	{
		*data = (byte *) Need (bytes);
		whole = true;
	}
	if (!whole)
	{
		r.x = (int) Below ((uint32_t) w);
		r.y = (int) Below ((uint32_t) h);
		r.w = 1 + (int) Below ((uint32_t) (w - r.x));
		r.h = 1 + (int) Below ((uint32_t) (h - r.y));
	}
	rowbytes = r.w * (int) texel + (Below (2) ? 0 : (int) Below (40)); // rows with a gap, as a part of a larger picture has them
	rows = (byte *) Need ((size_t) rowbytes * r.h);
	Fill (rows, (size_t) rowbytes * r.h);
	qvk_image_write (t->i, level, layer, r, rows, rowbytes == r.w * (int) texel ? 0 : rowbytes);
	for (y = 0; y < r.h; y++)
		memcpy (*data + ((size_t) (r.y + y) * w + r.x) * texel, rows + (size_t) y * rowbytes, (size_t) r.w * texel);
	free (rows);
	written++;
}

static void ClearImage (testimage_t *t)
{
	const float	   rgba[4] = {(float) Below (2), (float) Below (2), (float) Below (2), (float) Below (2)};
	const uint32_t texel = vk_texel_bytes (t->d.format);
	byte		   one[16];
	int			   level, layer, w, h, layers;
	size_t		   bytes, k;
	qvk_image_clear (t->i, rgba);
	vk_convert (QVK_RGBA32F, rgba, t->d.format, one, 1);
	for (level = 0; level < t->d.levels; level++)
	{
		bytes = LevelBytes (t, level, &w, &h, &layers);
		for (layer = 0; layer < layers; layer++)
		{
			byte **data = Part (t, level, layer);
			if (!*data)
				*data = (byte *) Need (bytes);
			for (k = 0; k < bytes; k += texel)
				memcpy (*data + k, one, texel);
		}
	}
	written++;
}

static void MakeImage (testimage_t *t)
{
	static const qvk_format formats[] = {QVK_RGBA8, QVK_RGBA8_SRGB, QVK_BGRA8, QVK_RGB10A2, QVK_RGBA16F, QVK_RGBA32F, QVK_RG11B10F, QVK_R8,
										 QVK_RG8,	QVK_R8UI,		QVK_R32UI, QVK_R16F,	QVK_R32F,	 QVK_RG16F,	  QVK_RG32UI,	QVK_RGBA16I, QVK_RGBA32UI};
	const uint32_t			kind = Below (1000);
	const int				most = kind < 2 ? 2100 : kind < 20 ? 512 : 64;
	qvk_image_desc			d = {.name = "test image", .format = kind < 2 ? QVK_RGBA8 : formats[Below (countof (formats))], .kind = kind < 2 ? QVK_2D : (qvk_kind) Below (4)};
	d.width = kind < 2 ? most : 1 + (int) Below ((uint32_t) most);
	d.height = kind < 2 ? most : d.kind == QVK_CUBE ? d.width : 1 + (int) Below ((uint32_t) most);
	d.depth = d.kind == QVK_3D ? 1 + (int) Below (12) : 0;
	d.layers = d.kind == QVK_2D_ARRAY ? 1 + (int) Below (5) : 0;
	d.levels = kind < 2 ? 1 : Below (2) ? -1 : 1;
	d.use = Below (4) || d.format == QVK_RGBA8_SRGB || d.format == QVK_BGRA8 ? 0 : QVK_DRAWN;
	if (Below (8) == 0)
		d.use |= QVK_IN_VERTEX;
	if ((d.format == QVK_RGBA8 || d.format == QVK_RGBA16F || d.format == QVK_R32F || d.format == QVK_R32UI) && !Below (4))
		d.use |= QVK_STORED;
	if (d.kind == QVK_3D)
		d.use &= ~(uint32_t) QVK_DRAWN;
	t->i = qvk_image_create (&d);
	t->d = *qvk_image_info (t->i);
	t->layers = d.kind == QVK_3D ? t->d.depth : vk_image_layers (&t->d);
	t->data = (byte **) Need (sizeof (*t->data) * t->d.levels * t->layers);
	made++;
	if (Below (2))
		WriteImagePart (t, 0, 0, true);
}

static void DropImage (testimage_t *t)
{
	int k;
	for (k = 0; k < t->d.levels * t->layers; k++)
		free (t->data[k]);
	free (t->data);
	qvk_image_destroy (&t->i);
	memset (t, 0, sizeof (*t));
	gone++;
}

static void WriteImage (testimage_t *t)
{
	int		  w, h, layers;
	const int level = (int) Below ((uint32_t) t->d.levels);
	LevelBytes (t, level, &w, &h, &layers);
	if (Below (12))
		WriteImagePart (t, level, (int) Below ((uint32_t) layers), Below (3) == 0);
	else
		ClearImage (t);
}

static uint32_t halves[4]; // differing halves of the 16F formats, by what was written: a number, a denormal, an infinity, a NaN
static uint32_t nannotnan; // of the NaNs those that came back as something else

static void Differences (const testimage_t *t, const byte *got, const byte *want, size_t size)
{
	size_t k;
	if (t->d.format != QVK_RGBA16F && t->d.format != QVK_R16F && t->d.format != QVK_RG16F)
		return;
	for (k = 0; k < size; k += 2)
	{
		uint16_t g, w;
		int		 kind;
		memcpy (&g, got + k, 2);
		memcpy (&w, want + k, 2);
		if (g == w)
			continue;
		kind = (w & 0x7C00) == 0x7C00 ? (w & 0x3FF ? 3 : 2) : (w & 0x7C00) ? 0 : 1;
		if (kind == 3 && !((g & 0x7C00) == 0x7C00 && (g & 0x3FF)))
			nannotnan++;
		if (halves[kind]++ < 6)
			Con_SafePrintf ("  half %04x came back as %04x\n", w, g);
	}
}

static void CompareImage (testimage_t *t, bool all)
{
	const uint32_t texel = vk_texel_bytes (t->d.format);
	int			   level, layer, w, h, layers, y;
	for (level = 0; level < t->d.levels; level++)
	{
		const size_t bytes = LevelBytes (t, level, &w, &h, &layers);
		for (layer = 0; layer < layers; layer++)
		{
			const byte *data = *Part (t, level, layer);
			qvk_rect	r = {0, 0, w, h};
			byte	   *got;
			if (!data || (!all && Below (4)))
				continue;
			if (Below (3) == 0)
			{
				r.x = (int) Below ((uint32_t) w);
				r.y = (int) Below ((uint32_t) h);
				r.w = 1 + (int) Below ((uint32_t) (w - r.x));
				r.h = 1 + (int) Below ((uint32_t) (h - r.y));
			}
			got = (byte *) Need (bytes);
			if (!qvk_read (t->i, level, layer, r, QVK_FMT_NONE, got))
				vk_check (false, "qvk_read refused");
			for (y = 0; y < r.h && !memcmp (got + (size_t) y * r.w * texel, data + ((size_t) (r.y + y) * w + r.x) * texel, (size_t) r.w * texel); y++)
				;
			for (int row = 0; row < r.h; row++)
				Differences (t, got + (size_t) row * r.w * texel, data + ((size_t) (r.y + row) * w + r.x) * texel, (size_t) r.w * texel);
			vk_check (y == r.h, "qvk_read: row %d of level %d, layer %d of an image of format %d, kind %d, %dx%d", r.y + y, level, layer, t->d.format, t->d.kind, w, h);
			free (got);
			compared++;
		}
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static qvk_range GpuCopy (qvk_cmd *c, qvk_range from) // as a dispatch would read it: in a stream, while later frames write it already
{
	const qvk_range	  to = qvk_gpu_space (from.size);
	VkBufferCopy2	  part = {.sType = VK_STRUCTURE_TYPE_BUFFER_COPY_2, .size = from.size};
	VkCopyBufferInfo2 info = {.sType = VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2, .regionCount = 1, .pRegions = &part};
	info.srcBuffer = vk_buffer (from, &part.srcOffset);
	info.dstBuffer = vk_buffer (to, &part.dstOffset);
	vkCmdCopyBuffer2 (c->cb, &info);
	c->wrotestages |= VK_PIPELINE_STAGE_2_COPY_BIT;
	c->wrote |= VK_ACCESS_2_TRANSFER_WRITE_BIT;
	return to;
}

static testbuffer_t *SomeBuffer (void)
{
	testbuffer_t *t = &buffers[Below (MOSTBUFFERS)];
	return t->b.id ? t : NULL;
}

static testimage_t *SomeImage (void)
{
	testimage_t *t = &images[Below (MOSTIMAGES)];
	return t->i.id ? t : NULL;
}

static void Operation (void)
{
	for (;;)
	{
		const uint32_t kind = Below (100);
		if (kind < 30)
		{
			testbuffer_t *t = &buffers[Below (MOSTBUFFERS)];
			if (t->b.id)
				DropBuffer (t);
			else
				MakeBuffer (t);
			return;
		}
		if (kind < 45)
		{
			testimage_t *t = &images[Below (MOSTIMAGES)];
			if (t->i.id)
				DropImage (t);
			else
				MakeImage (t);
			return;
		}
		if (kind < 80)
		{
			testbuffer_t *t = SomeBuffer ();
			if (!t)
				continue;
			if (kind < 50 && t->size < 24u << 20)
				GrowBuffer (t);
			else
				WriteBuffer (t);
			return;
		}
		{
			testimage_t *t = SomeImage ();
			if (!t)
				continue;
			WriteImage (t);
			return;
		}
	}
}

static void Frame (int number)
{
	testbuffer_t *t;
	testimage_t	 *g;
	byte		  mine[5000], back[5000];
	qvk_range	  ring, copy = {{0}, 0, 0};
	uint32_t	  ofs = 0;
	int			  k;
	for (k = 0; k < OPERATIONS / FRAMES; k++)
		Operation ();
	Fill (mine, sizeof (mine));
	ring = qvk_upload (mine, 1 + Below (sizeof (mine)));
	vk_check (!(ring.ofs & 255), "qvk_upload: alignment");
	if ((t = SomeBuffer ()) != NULL)
	{
		ofs = Below (t->size) & ~3u;
		copy = GpuCopy (qvk_stream_cmd (QVK_VIEWS), (qvk_range) {t->b, ofs, t->size - ofs});
	}
	ring = GpuCopy (qvk_stream_cmd (QVK_EYES), ring);
	if ((g = SomeImage ()) != NULL)
	{ // what a sampling tool calls each frame; the pictures of it are piece B2's test
		const qvk_view_of part = {.level = g->d.levels - 1, .levels = 1};
		const qvk_tex	  a = qvk_sample (g->i, QVK_LINEAR | QVK_MIP_LINEAR | QVK_TUNED), b = qvk_sample_part (g->i, QVK_NEAREST, &part);
		vk_check (a != b && (a & 0xFFFFF) && qvk_sample (g->i, QVK_LINEAR | QVK_MIP_LINEAR | QVK_TUNED) == a && qvk_sample_part (g->i, QVK_NEAREST, &part) == b,
				  "places in the table: %x %x", a, b);
	}
	if (number % 4 == 0)
	{
		if (t)
		{
			byte *got = (byte *) Need (copy.size);
			vk_check (qvk_read_buffer (copy, got), "qvk_read_buffer of qvk_gpu_space");
			CompareBytes (t, ofs, copy.size, got, "a copy in a stream");
			free (got);
		}
		vk_check (qvk_read_buffer (ring, back) && !memcmp (back, mine, ring.size), "qvk_upload's bytes, copied in a stream");
		if ((t = SomeBuffer ()) != NULL)
			CompareBuffer (t);
		if ((g = SomeImage ()) != NULL)
			CompareImage (g, false);
	}
	if (number % 100 == 50)
		qvk_sampler_settings (number / 100, 4.f, -0.5f, 0.25f);
	if (number % 37 == 0)
		qvk_submit (QVK_WINDOW); // a seat's round
	vk_check (qvk_frame_end (), "qvk_frame_end");
}

static void Settle (void)
{
	qvk_frame_end ();
	vk_trim ();
}

static void Churn (void)
{
	vk_memory_numbers start, most = {0}, end;
	uint32_t		  imagesbefore, buffersbefore;
	int				  k;
	Settle ();
	start = vk_memory_count ();
	imagesbefore = vk_images_live ();
	buffersbefore = vk_buffers_live ();
	for (k = 0; k < FRAMES; k++)
	{
		vk_memory_numbers now;
		Frame (k);
		now = vk_memory_count ();
		if (now.blockbytes > most.blockbytes)
			most = now;
	}
	Con_SafePrintf ("objects: %u made, %u writes, %u grown, %u destroyed over %d frames; most: %u MB in %u blocks, %u%% used, %u pieces; %u images, %u buffers live\n", made,
					written, grown, gone, FRAMES, (unsigned) (most.blockbytes >> 20), most.blocks, (unsigned) (most.usedbytes * 100 / q_max (most.blockbytes, (uint64_t) 1)),
					most.pieces, vk_images_live (), vk_buffers_live ());
	vk_check (made + written + grown + gone >= OPERATIONS, "%u operations", made + written + grown + gone);
	for (k = 0; k < MOSTBUFFERS; k++)
		if (buffers[k].b.id)
		{
			CompareBuffer (&buffers[k]);
			DropBuffer (&buffers[k]);
		}
	for (k = 0; k < MOSTIMAGES; k++)
		if (images[k].i.id)
		{
			CompareImage (&images[k], true);
			DropImage (&images[k]);
		}
	Settle ();
	end = vk_memory_count ();
	Con_SafePrintf ("objects: differing halves: %u numbers, %u denormals, %u infinities, %u NaNs (%u not a NaN any more)\n", halves[0], halves[1], halves[2], halves[3], nannotnan);
	Con_SafePrintf ("objects: %u contents compared; memory %u KB in %u pieces before, %u KB in %u after, %u vkAllocateMemory\n", compared, (unsigned) (start.usedbytes >> 10),
					start.pieces, (unsigned) (end.usedbytes >> 10), end.pieces, end.allocations);
	vk_check (end.blockbytes == start.blockbytes && end.usedbytes == start.usedbytes && end.pieces == start.pieces && end.blocks == start.blocks,
			  "memory isn't back at its start: %u blocks, %u pieces, %u KB", end.blocks, end.pieces, (unsigned) (end.usedbytes >> 10));
	vk_check (vk_images_live () == imagesbefore && vk_buffers_live () == buffersbefore, "%u images, %u buffers left", vk_images_live () - imagesbefore,
			  vk_buffers_live () - buffersbefore);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// A runtime's image: made and filled here as OpenXR would, its first row the picture's top.

#define RUNTIME_W 67
#define RUNTIME_H 41

static uint32_t RuntimePixel (int x, int fromtop, int layer) { return (uint32_t) (x | fromtop << 8 | layer << 16 | 0xFF000000u); }

static void Runtime (void)
{
	const VkImageCreateInfo info = {
		.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
		.flags = VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT,
		.imageType = VK_IMAGE_TYPE_2D,
		.format = VK_FORMAT_R8G8B8A8_SRGB,
		.extent = {RUNTIME_W, RUNTIME_H, 1},
		.mipLevels = 1,
		.arrayLayers = 2,
		.samples = VK_SAMPLE_COUNT_1_BIT,
		.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
	};
	const qvk_image_desc d = {
		.name = "a runtime's image", .format = QVK_RGBA8, .kind = QVK_2D_ARRAY, .width = RUNTIME_W, .height = RUNTIME_H, .layers = 2, .use = QVK_DRAWN | QVK_COPIED};
	VkImage						   image = VK_NULL_HANDLE;
	VkImageMemoryRequirementsInfo2 ask = {.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2};
	VkMemoryRequirements2		   need = {.sType = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2};
	VkBindImageMemoryInfo		   bind = {.sType = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO};
	const VkImageSubresourceRange  whole = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 2};
	VkImageMemoryBarrier2		   b = {.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2, .subresourceRange = whole};
	const VkDependencyInfo		   dep = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .imageMemoryBarrierCount = 1, .pImageMemoryBarriers = &b};
	VkBufferImageCopy2			   part = {
				   .sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2, .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 2}, .imageExtent = {RUNTIME_W, RUNTIME_H, 1}};
	VkCopyBufferToImageInfo2 copy = {.sType = VK_STRUCTURE_TYPE_COPY_BUFFER_TO_IMAGE_INFO_2, .regionCount = 1, .pRegions = &part};
	static uint32_t			 rows[2][RUNTIME_H][RUNTIME_W], got[RUNTIME_H * RUNTIME_W];
	static float			 floats[RUNTIME_H * RUNTIME_W][4];
	const qvk_rect			 all = {0, 0, RUNTIME_W, RUNTIME_H}, some = {5, 7, 20, 11};
	const float				 black[4] = {0};
	vk_memory				 mem;
	qvk_range				 r;
	qvk_image				 wrapped;
	qvk_cmd					*c;
	uint32_t				 errors;
	int						 x, y, layer;

	vk_must (vkCreateImage (vk.device, &info, NULL, &image), "vkCreateImage");
	ask.image = bind.image = b.image = copy.dstImage = image;
	vkGetImageMemoryRequirements2 (vk.device, &ask, &need);
	if (!vk_alloc (&need.memoryRequirements, VKM_GPU, false, "a runtime's", &mem))
		Sys_Error ("selftest: no memory");
	bind.memory = mem.memory;
	bind.memoryOffset = mem.ofs;
	vk_must (vkBindImageMemory2 (vk.device, 1, &bind), "vkBindImageMemory2");
	for (layer = 0; layer < 2; layer++)
		for (y = 0; y < RUNTIME_H; y++)
			for (x = 0; x < RUNTIME_W; x++)
				rows[layer][y][x] = RuntimePixel (x, y, layer);

	wrapped = qvk_image_wrap (image, &d, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
	r = qvk_upload (rows, sizeof (rows));
	c = qvk_stream_cmd (QVK_EYES);
	b.srcStageMask = VK_PIPELINE_STAGE_2_NONE;
	b.dstStageMask = VK_PIPELINE_STAGE_2_COPY_BIT;
	b.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
	b.newLayout = copy.dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
	vkCmdPipelineBarrier2 (c->cb, &dep);
	copy.srcBuffer = vk_buffer (r, &part.bufferOffset);
	vkCmdCopyBufferToImage2 (c->cb, &copy);
	b.srcStageMask = VK_PIPELINE_STAGE_2_COPY_BIT;
	b.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
	b.dstStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
	b.dstAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
	b.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
	b.newLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
	vkCmdPipelineBarrier2 (c->cb, &dep);

	for (layer = 0; layer < 2; layer++)
	{
		int wrong = 0;
		vk_check (qvk_read (wrapped, 0, layer, all, QVK_FMT_NONE, got), "a wrapped image read");
		for (y = 0; y < RUNTIME_H; y++)
			for (x = 0; x < RUNTIME_W; x++)
				wrong += got[y * RUNTIME_W + x] != RuntimePixel (x, RUNTIME_H - 1 - y, layer);
		vk_check (!wrong, "a wrapped image: %d pixels aren't in GL's rows (layer %d)", wrong, layer);
		wrong = 0;
		vk_check (qvk_read (wrapped, 0, layer, some, QVK_RGBA32F, floats), "a part of a wrapped image read");
		for (y = 0; y < some.h; y++)
			for (x = 0; x < some.w; x++)
			{
				const float *f = floats[y * some.w + x];
				wrong += f[0] != (float) (some.x + x) / 255.f || f[1] != (float) (RUNTIME_H - 1 - some.y - y) / 255.f || f[2] != (float) layer / 255.f || f[3] != 1.f;
			}
		vk_check (!wrong, "a part of a wrapped image as floats: %d pixels (layer %d)", wrong, layer);
	}
	vk_check (vk_image_view (wrapped, NULL, true) != VK_NULL_HANDLE, "a wrapped image's plain view");

	errors = vk_errors;
	vk_errors_expected = true;
	qvk_image_write (wrapped, 0, 0, all, rows, 0);
	qvk_image_clear (wrapped, black);
	vk_errors_expected = false;
	vk_check (vk_errors == errors + 2, "a write and a clear into a runtime's image: %u refused", vk_errors - errors);
	vk_errors = errors;
	qvk_image_unwrap (&wrapped);
	qvk_frame_end ();
	qvk_wait_idle ();
	vkDestroyImage (vk.device, image, NULL);
	vk_free (&mem);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// A load between two frames: 320 MB of textures and buffers with no frame ending, each written as it is made.

static void Load (void)
{
	enum { COUNT = 80, SIDE = 1024 };
	static qvk_image	 textures[COUNT];
	static qvk_buffer	 meshes[COUNT];
	const qvk_image_desc d = {.name = "a load's texture", .format = QVK_RGBA8, .width = SIDE, .height = SIDE, .levels = 2};
	const qvk_rect		 all = {0, 0, SIDE, SIDE}, half = {0, 0, SIDE / 2, SIDE / 2}, one = {SIDE - 1, SIDE - 1, 1, 1};
	uint32_t			*rows = (uint32_t *) Need (SIDE * SIDE * 4), word;
	const uint64_t		 before = vk_submitted (), frame = qvk_frame_number ();
	int					 k, y;
	for (k = 0; k < COUNT; k++)
	{
		for (y = 0; y < SIDE * SIDE; y++)
			rows[y] = (uint32_t) (y * 2654435761u) + (uint32_t) k;
		textures[k] = qvk_image_create (&d);
		qvk_image_write (textures[k], 0, 0, all, rows, 0);
		qvk_image_write (textures[k], 1, 0, half, rows, 0);
		meshes[k] = qvk_buffer_create ("a load's mesh", 100000, rows);
	}
	vk_check (vk_submitted () > before + 3, "a load of %d MB was submitted %d times", COUNT * 5, (int) (vk_submitted () - before));
	vk_check (qvk_frame_number () == frame, "a load ended a frame");
	for (k = 0; k < COUNT; k++)
	{
		vk_check (qvk_read (textures[k], 0, 0, one, QVK_FMT_NONE, &word) && word == (uint32_t) ((SIDE * SIDE - 1) * 2654435761u) + (uint32_t) k, "a load's texture %d: %08x", k,
				  word);
		vk_check (qvk_read_buffer ((qvk_range) {meshes[k], 99996, 4}, &word) && word == 24999u * 2654435761u + (uint32_t) k, "a load's mesh %d: %08x", k, word);
	}
	qvk_frame_end ();
	// Between two frames, and one that is made and gone at once.
	rows[0] = 0x12345678;
	qvk_buffer_write (meshes[0], 8, rows, 4);
	vk_check (qvk_read_buffer ((qvk_range) {meshes[0], 8, 4}, &word) && word == 0x12345678, "a write right after a frame's end: %08x", word);
	for (k = 0; k < COUNT; k++)
	{
		qvk_image_destroy (&textures[k]);
		qvk_buffer_destroy (&meshes[k]);
	}
	free (rows);
	Settle ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Depth, conversions, the small promises.

static void Small (void)
{
	const qvk_format	 depths[] = {QVK_D16, QVK_D32F, QVK_D32F_S8, QVK_D24_S8};
	const float			 quarter[4] = {0.25f};
	const qvk_rect		 part = {3, 2, 5, 4};
	const qvk_image_desc several = {.name = "4 samples", .format = QVK_RGBA8, .width = 8, .height = 8, .samples = 4, .use = QVK_DRAWN};
	const qvk_image_desc tile = {.name = "in the tile", .format = QVK_D24_S8, .width = 64, .height = 64, .samples = 4, .use = QVK_DRAWN | QVK_TILE};
	float				 f[20];
	byte				 s[20];
	uint32_t			 h, errors;
	size_t				 k;
	qvk_image			 i;
	qvk_image_desc		 d;
	int					 wrong = 0, y;

	for (h = 0; h < 65536; h++)
	{ // every half through a float and back; every R11 and B10
		const uint16_t half = (uint16_t) h;
		uint16_t	   back;
		float		   v[4];
		uint32_t	   small = (h & 2047) | (h & 2047) << 11 | (h & 1023) << 22, smallback;
		vk_convert (QVK_R16F, &half, QVK_R32F, v, 1);
		vk_convert (QVK_R32F, v, QVK_R16F, &back, 1);
		wrong += back != half && v[0] == v[0];
		vk_convert (QVK_RG11B10F, &small, QVK_RGBA32F, v, 1);
		vk_convert (QVK_RGBA32F, v, QVK_RG11B10F, &smallback, 1);
		wrong += smallback != small && v[0] == v[0] && v[2] == v[2];
	}
	vk_check (!wrong, "%d halves or small floats don't come back", wrong);

	for (k = 0; k < countof (depths); k++)
	{
		d = (qvk_image_desc) {.name = "depth", .format = depths[k], .kind = QVK_2D_ARRAY, .width = 16, .height = 9, .layers = 2, .use = QVK_DRAWN};
		i = qvk_image_create (&d);
		qvk_image_clear (i, quarter);
		vk_check (qvk_read (i, 0, 1, part, QVK_FMT_NONE, f), "depth read");
		for (y = 0; y < 20 && fabsf (f[y] - 0.25f) < 0.0001f; y++)
			;
		vk_check (y == 20, "depth format %d reads %f, not 0.25", depths[k], y < 20 ? f[y] : 0.f);
		if (vk_has_stencil (depths[k]))
			vk_check (qvk_read (i, 0, 1, part, QVK_R8UI, s) && !s[0] && !s[19], "stencil of format %d reads %d", depths[k], s[0]);
		vk_check (!qvk_image_ensure (&i, &d), "qvk_image_ensure made the same image again");
		d.width = 17;
		vk_check (qvk_image_ensure (&i, &d) && qvk_image_info (i)->width == 17, "qvk_image_ensure didn't make another one");
		qvk_image_destroy (&i);
	}

	i = qvk_image_create (&several);
	errors = vk_errors;
	vk_errors_expected = true;
	vk_check (!qvk_read (i, 0, 0, part, QVK_FMT_NONE, f) && vk_errors == errors + 1, "an image of several samples was read");
	vk_errors_expected = false;
	vk_errors = errors;
	qvk_image_destroy (&i);
	i = qvk_image_create (&tile);
	vk_check (vk_image_view (i, NULL, true) != VK_NULL_HANDLE, "a tile image's view");
	Con_SafePrintf ("objects: an image that lives in the tile has %s\n", vk_memory_lazy (&vk_image (i)->mem) ? "lazily allocated memory" : "plain memory (no such type here)");
	qvk_image_destroy (&i);

	vk_check (qvk_sample ((qvk_image) {0}, QVK_NEAREST) == 0 && qvk_black (QVK_2D) == 0, "an empty field isn't the 2D dummy");
	vk_check (qvk_image_info ((qvk_image) {0})->width == 1, "qvk_image_info of none");
	vk_check (qvk_black (QVK_CUBE) && qvk_black (QVK_3D) != qvk_black (QVK_2D_ARRAY), "the dummies' places");
	Settle ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Faults on purpose: the core's own, then the layer's, which also shows that the layer is awake.

static void Faults (void)
{
	const uint32_t errors = vk_errors;
	uint32_t	   word = 1, n = 0, came;
	qvk_buffer	   b = qvk_buffer_create ("a deliberate fault", 64, NULL), old = b;
	qvk_range	   kept = qvk_upload (&word, 4);
	qvk_cmd		  *c;
	VkDeviceSize   ofs;
	VkBuffer	   buffer;
	VkSampler	   sampler = VK_NULL_HANDLE;
	const VkSamplerCreateInfo wrong = {.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO, .minLod = 2.f, .maxLod = 1.f};

	vk_errors_expected = true;
	qvk_buffer_write (b, 62, &word, 4);
	vk_check (vk_errors == errors + ++n && strstr (vk_errortext, "a deliberate fault"), "a write past a buffer's end said: %s", vk_errortext);
	qvk_buffer_destroy (&b);
	qvk_buffer_write (old, 0, &word, 4);
	vk_check (vk_errors == errors + ++n && strstr (vk_errortext, "stale") && strstr (vk_errortext, "a deliberate fault"), "a write to a destroyed buffer said: %s", vk_errortext);
	qvk_frame_end ();
	qvk_ptr (kept);
	vk_check (vk_errors == errors + ++n && strstr (vk_errortext, "stale"), "a range kept over a frame's end said: %s", vk_errortext);
	vk_errors_expected = false;
	Con_SafePrintf ("objects: %u faults of the core on purpose, the last reported as: %s\n", n, vk_errortext);
	vk_errors = errors;

	if (!vk_validating)
		return;
	b = qvk_buffer_create ("a deliberate race", 64, NULL);
	qvk_frame_end ();
	vk_expect ("SYNC-HAZARD-WRITE-AFTER-WRITE");
	c = qvk_stream_cmd (QVK_BEFORE);
	buffer = vk_buffer (qvk_all (b), &ofs);
	vkCmdFillBuffer (c->cb, buffer, 0, 64, 1);
	vkCmdFillBuffer (c->cb, buffer, 0, 64, 2); // no barrier
	c->wrotestages |= VK_PIPELINE_STAGE_2_CLEAR_BIT;
	c->wrote |= VK_ACCESS_2_TRANSFER_WRITE_BIT;
	qvk_frame_end ();
	qvk_wait_idle ();
	came = vk_expect_end ();
	vk_check (came == 1, "a missing barrier was reported %u times", came);
	vk_expect ("VUID-VkSamplerCreateInfo-maxLod-01973"); // the most below the least
	vk_must (vkCreateSampler (vk.device, &wrong, NULL, &sampler), "vkCreateSampler");
	vkDestroySampler (vk.device, sampler, NULL);
	came += vk_expect_end ();
	vk_check (came == 2, "a wrong sampler was reported %u times", came - 1);
	Con_SafePrintf ("objects: %u faults for the layer on purpose, both reported\n", came);
	qvk_buffer_destroy (&b);
	Settle ();
}

void vk_selftest_objects (void)
{
	const int p = COM_CheckParm ("-vkseed");
	seed = 0x9E3779B97F4A7C15ull + (p && p + 1 < com_argc ? (uint64_t) Q_atoi (com_argv[p + 1]) : 0);
	made = written = grown = gone = compared = 0;
	Small ();
	Runtime ();
	Load ();
	Churn ();
	Faults ();
}
#endif
