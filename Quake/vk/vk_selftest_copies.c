// Quake/vk/vk_selftest_copies.c -- `-vkselftest copies`: every level and layer of every format and kind copied, resolved, scaled and
// made into mip levels, each compared with the same done on the CPU; reads for later, one of 33 MB that a job reads while frames go
// on; faults on purpose.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "SDL.h"
#include <math.h>

#if VK_DEVELOPER
typedef struct {
	qvk_image	   i;
	qvk_image_desc d;
	byte		 **data; // of each level and layer
	int			   layers; // of level 0
} pic_t;

static uint64_t seed;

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

static void Settle (void)
{
	qvk_frame_end ();
	vk_trim ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Images with their content beside them.

static void Size (const pic_t *p, int level, int *w, int *h, int *layers)
{
	int depth;
	vk_image_level_size (&p->d, level, w, h, &depth);
	*layers = p->d.kind == QVK_3D ? depth : p->layers;
}

static byte **Data (pic_t *p, int level, int layer) { return &p->data[level * p->layers + layer]; }

// Texels that every format holds as they are: numbers from 0 to 1, or any whole ones.
static void Paint (qvk_format f, byte *rows, uint32_t texels)
{
	const uint32_t bytes = vk_texel_bytes (f);
	uint32_t	   k;
	for (k = 0; k < texels; k++)
	{
		const float rgba[4] = {(float) Below (1024) / 1023.f, (float) Below (1024) / 1023.f, (float) Below (1024) / 1023.f, (float) Below (1024) / 1023.f};
		uint32_t	whole[4] = {Random (), Random (), Random (), Random ()};
		if (f == QVK_R8UI || f == QVK_R32UI || f == QVK_RG32UI || f == QVK_RGBA16I || f == QVK_RGBA32UI)
			memcpy (rows + (size_t) k * bytes, whole, bytes);
		else
			vk_convert (QVK_RGBA32F, rgba, f, rows + (size_t) k * bytes, 1);
	}
}

static qvk_format DepthRaw (const pic_t *p) // what a copy of its depth to a buffer gives
{
	return p->d.format == QVK_D32F_S8 || (p->d.format == QVK_D24_S8 && vk_image (p->i)->format != VK_FORMAT_D24_UNORM_S8_UINT) ? QVK_D32F : p->d.format;
}

// Into a depth image: qvk_image_write doesn't do that.
static void Plant (pic_t *p, int level, int layer, const byte *rows)
{
	int						 w, h, layers;
	uint32_t				 texels;
	qvk_range				 r;
	qvk_cmd					*c = qvk_stream_cmd (QVK_BEFORE);
	VkBufferImageCopy2		 part = {.sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2,
									 .imageSubresource = {VK_IMAGE_ASPECT_DEPTH_BIT, (uint32_t) level, (uint32_t) layer, 1}};
	VkCopyBufferToImageInfo2 info = {.sType = VK_STRUCTURE_TYPE_COPY_BUFFER_TO_IMAGE_INFO_2,
									 .dstImage = vk_image (p->i)->image,
									 .dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
									 .regionCount = 1,
									 .pRegions = &part};
	Size (p, level, &w, &h, &layers);
	texels = (uint32_t) w * (uint32_t) h;
	r = qvk_upload (NULL, texels * vk_texel_bytes (DepthRaw (p)));
	memcpy (qvk_ptr (r), rows, r.size);
	part.imageExtent = (VkExtent3D) {(uint32_t) w, (uint32_t) h, 1};
	info.srcBuffer = vk_buffer (r, &part.bufferOffset);
	vk_image_to (c, p->i, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
	vkCmdCopyBufferToImage2 (c->cb, &info);
	vk_image_home (c, p->i, VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
}

static pic_t MakePic (const char *name, qvk_format f, qvk_kind kind, int w, int h, int layers, int levels)
{
	pic_t				 p = {0};
	const qvk_image_desc d = {.name = name,
							  .format = f,
							  .kind = kind,
							  .width = w,
							  .height = h,
							  .depth = kind == QVK_3D ? layers : 0,
							  .layers = kind == QVK_3D ? 0 : layers,
							  .levels = levels,
							  .use = QVK_COPIED | (f >= QVK_D16 ? QVK_DRAWN : 0)};
	int					 level, layer;
	p.i = qvk_image_create (&d);
	p.d = *qvk_image_info (p.i);
	p.layers = kind == QVK_3D ? p.d.depth : vk_image_layers (&p.d);
	p.data = (byte **) Need (sizeof (*p.data) * p.d.levels * p.layers);
	for (level = 0; level < p.d.levels; level++)
	{
		Size (&p, level, &w, &h, &layers);
		for (layer = 0; layer < layers; layer++)
		{
			byte *rows = *Data (&p, level, layer) = (byte *) Need ((size_t) w * h * vk_texel_bytes (f));
			Paint (f >= QVK_D16 ? DepthRaw (&p) : f, rows, (uint32_t) (w * h));
			if (f >= QVK_D16)
				Plant (&p, level, layer, rows);
			else
				qvk_image_write (p.i, level, layer, (qvk_rect) {0, 0, w, h}, rows, 0);
		}
	}
	return p;
}

static void DropPic (pic_t *p)
{
	int k;
	for (k = 0; k < p->d.levels * p->layers; k++)
		free (p->data[k]);
	free (p->data);
	qvk_image_destroy (&p->i);
}

static uint32_t compared;

// Whole numbers and copies: the same bytes. After a filter: as near as its arithmetic lets it be.
static void SamePart (const pic_t *p, int level, int layer, const byte *got, const byte *want, uint32_t texels, float slack, const char *what)
{
	const qvk_format f = p->d.format >= QVK_D16 ? DepthRaw (p) : p->d.format;
	const uint32_t	 bytes = vk_texel_bytes (f);
	uint32_t		 k = 0;
	float			 most = 0.f;
	int				 n;
	compared++;
	if (slack > 0.f)
	{
		for (k = 0; k < texels && most <= slack; k++)
		{
			float a[4], b[4];
			vk_convert (f, got + (size_t) k * bytes, QVK_RGBA32F, a, 1);
			vk_convert (f, want + (size_t) k * bytes, QVK_RGBA32F, b, 1);
			for (n = 0; n < 4; n++)
				most = q_max (most, n == 3 && f == QVK_RGB10A2 && fabsf (a[n] - b[n]) < 0.34f ? 0.f : fabsf (a[n] - b[n])); // (two bits: a half is rounded either way)
		}
		vk_check (most <= slack, "%s: texel %u of \"%s\" (format %d, kind %d), level %d, layer %d, is %.4f away", what, k - 1, p->d.name, p->d.format, p->d.kind, level, layer,
				  most);
		return;
	}
	if (f == QVK_D24_S8) // of 32 bits the upper eight belong to nobody
		while (k < texels && !((((const uint32_t *) got)[k] ^ ((const uint32_t *) want)[k]) & 0xFFFFFF))
			k++;
	else if (memcmp (got, want, (size_t) texels * bytes))
		while (!memcmp (got + (size_t) k * bytes, want + (size_t) k * bytes, bytes))
			k++;
	else
		k = texels;
	vk_check (k == texels, "%s: texel %u of \"%s\" (format %d, kind %d), level %d, layer %d, is wrong", what, k, p->d.name, p->d.format, p->d.kind, level, layer);
}

static void ComparePic (pic_t *p, float slack, const char *what)
{
	int level, layer, w, h, layers;
	for (level = 0; level < p->d.levels; level++)
	{
		Size (p, level, &w, &h, &layers);
		for (layer = 0; layer < layers; layer++)
		{
			byte *got = (byte *) Need ((size_t) w * h * 16);
			vk_check (qvk_read (p->i, level, layer, (qvk_rect) {0, 0, w, h}, p->d.format >= QVK_D16 ? DepthRaw (p) : QVK_FMT_NONE, got), "%s: qvk_read refused", what);
			SamePart (p, level, layer, got, *Data (p, level, layer), (uint32_t) (w * h), slack, what);
			free (got);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Copies.

static void CopyBoth (qvk_stream s, pic_t *to, int tolevel, int tolayer, int x, int y, pic_t *from, int fromlevel, int fromlayer, qvk_rect r)
{
	const uint32_t bytes = vk_texel_bytes (to->d.format >= QVK_D16 ? DepthRaw (to) : to->d.format);
	int			   tw, th, fw, fh, layers, row;
	Size (to, tolevel, &tw, &th, &layers);
	Size (from, fromlevel, &fw, &fh, &layers);
	qvk_copy (qvk_stream_cmd (s), to->i, tolevel, tolayer, x, y, from->i, fromlevel, fromlayer, r);
	for (row = 0; row < r.h; row++)
		memmove (*Data (to, tolevel, tolayer) + ((size_t) (y + row) * tw + x) * bytes, *Data (from, fromlevel, fromlayer) + ((size_t) (r.y + row) * fw + r.x) * bytes,
				 (size_t) r.w * bytes);
}

static void SomeCopy (qvk_stream s, pic_t *to, pic_t *from)
{
	const int tolevel = (int) Below ((uint32_t) to->d.levels), fromlevel = (int) Below ((uint32_t) from->d.levels);
	int		  tw, th, tl, fw, fh, fl, tolayer, fromlayer;
	qvk_rect  r;
	Size (to, tolevel, &tw, &th, &tl);
	Size (from, fromlevel, &fw, &fh, &fl);
	tolayer = (int) Below ((uint32_t) tl);
	fromlayer = (int) Below ((uint32_t) fl);
	if (to == from && tolevel == fromlevel && tolayer == fromlayer)
		return;
	r.w = 1 + (int) Below ((uint32_t) q_min (tw, fw));
	r.h = 1 + (int) Below ((uint32_t) q_min (th, fh));
	r.x = (int) Below ((uint32_t) (fw - r.w + 1));
	r.y = (int) Below ((uint32_t) (fh - r.h + 1));
	if (to->d.format >= QVK_D16 && to->d.format != QVK_D16 && to->d.format != QVK_D32F && Below (2))
		r = (qvk_rect) {0, 0, q_min (tw, fw), q_min (th, fh)};
	CopyBoth (s, to, tolevel, tolayer, (int) Below ((uint32_t) (tw - r.w + 1)), (int) Below ((uint32_t) (th - r.h + 1)), from, fromlevel, fromlayer, r);
}

static const char *const kinds[] = {"2D", "array", "cube", "3D"};

static void Copies (void)
{
	int f, kind, k, level, layer, w, h, layers;
	for (f = QVK_RGBA8; f < QVK_FMT_COUNT; f++)
		for (kind = QVK_2D; kind <= QVK_3D; kind++)
		{
			const int side = 24 + (int) Below (20), deep = kind == QVK_3D ? 5 : kind == QVK_2D_ARRAY ? 3 : 1;
			pic_t	  a, b;
			if (f >= QVK_D16 && kind == QVK_3D)
				continue;
			a = MakePic (va ("a %s", kinds[kind]), (qvk_format) f, (qvk_kind) kind, side, kind == QVK_CUBE ? side : side - 7, deep, -1);
			b = MakePic (va ("b %s", kinds[kind]), (qvk_format) f, (qvk_kind) kind, side, kind == QVK_CUBE ? side : side - 7, deep, -1);
			for (level = 0; level < a.d.levels; level++) // every level and layer once, whole
			{
				Size (&a, level, &w, &h, &layers);
				for (layer = 0; layer < layers; layer++)
					CopyBoth (QVK_BEFORE, &b, level, layers - 1 - layer, 0, 0, &a, level, layer, (qvk_rect) {0, 0, w, h});
			}
			ComparePic (&b, 0.f, "copied whole");
			for (k = 0; k < 60; k++) // then parts, from stream to stream and frame to frame, inside one image too
			{
				if (k % 20 == 0)
					qvk_frame_end ();
				SomeCopy ((qvk_stream) (k % 20 / 5), Below (2) ? &a : &b, Below (2) ? &a : &b);
			}
			ComparePic (&a, 0.f, "copied in parts");
			ComparePic (&b, 0.f, "copied in parts");
			DropPic (&a);
			DropPic (&b);
		}
	Settle ();
}

// One colour a layer in an image of four samples: what differs from sample to sample is drawn, piece B2's test.
static void Resolves (void)
{
	const qvk_format	 formats[] = {QVK_RGBA8, QVK_RGBA8_SRGB, QVK_RGBA16F, QVK_RG11B10F, QVK_RGB10A2, QVK_R8, QVK_RG16F};
	const qvk_image_desc from = {.name = "four samples", .kind = QVK_2D_ARRAY, .width = 40, .height = 30, .layers = 3, .samples = 4, .use = QVK_DRAWN | QVK_COPIED};
	const qvk_image_desc to = {.name = "resolved", .kind = QVK_2D_ARRAY, .width = 80, .height = 60, .layers = 3, .levels = 2, .use = QVK_DRAWN | QVK_COPIED};
	const qvk_rect		 part = {8, 4, 25, 20};
	const float			 none[4] = {0.f, 0.f, 0.f, 0.f};
	static float		 got[30 * 40][4];
	size_t				 k;
	int					 layer, x, y, n, wrong = 0;
	for (k = 0; k < countof (formats); k++)
	{
		qvk_image_desc fd = from, td = to;
		qvk_image	   a, b;
		fd.format = td.format = formats[k];
		a = qvk_image_create (&fd);
		b = qvk_image_create (&td);
		qvk_image_clear (b, none);
		{
			qvk_cmd *c = qvk_stream_cmd (QVK_BEFORE);
			vk_image_to (c, a, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_2_CLEAR_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
			for (layer = 0; layer < 3; layer++)
			{
				const VkClearColorValue		  v = {.float32 = {layer == 0, layer == 1, layer == 2, 1.f}};
				const VkImageSubresourceRange range = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, (uint32_t) layer, 1};
				vkCmdClearColorImage (c->cb, vk_image (a)->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &v, 1, &range);
			}
			vk_image_home (c, a, VK_PIPELINE_STAGE_2_CLEAR_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
			for (layer = 0; layer < 3; layer++)
				qvk_copy (qvk_stream_cmd (QVK_VIEWS), b, 1, 2 - layer, 3, 5, a, 0, layer, part);
		}
		for (layer = 0; layer < 3; layer++)
		{
			vk_check (qvk_read (b, 1, 2 - layer, (qvk_rect) {0, 0, 40, 30}, QVK_RGBA32F, got), "a resolved image read");
			for (y = 0; y < 30; y++)
				for (x = 0; x < 40; x++)
				{
					const bool in = x >= 3 && x < 3 + part.w && y >= 5 && y < 5 + part.h;
					const int  channels = formats[k] == QVK_R8 ? 1 : formats[k] == QVK_RG16F ? 2 : 3;
					for (n = 0; n < channels; n++)
						wrong += got[y * 40 + x][n] != (in && n == layer ? 1.f : 0.f);
				}
			compared++;
		}
		vk_check (!wrong, "resolves of format %d: %d numbers are wrong", formats[k], wrong);
		qvk_image_destroy (&a);
		qvk_image_destroy (&b);
	}
	Settle ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Scaling: Vulkan's rules for a blit, done here.

static float Linear (float v) { return v <= 0.04045f ? v / 12.92f : powf ((v + 0.055f) / 1.055f, 2.4f); }
static float Srgb (float v) { return v <= 0.0031308f ? v * 12.92f : 1.055f * powf (v, 1.f / 2.4f) - 0.055f; }

static void Texel (pic_t *p, int level, int layer, int x, int y, float out[4])
{
	int w, h, layers, n;
	Size (p, level, &w, &h, &layers);
	x = CLAMP (0, x, w - 1);
	y = CLAMP (0, y, h - 1);
	layer = CLAMP (0, layer, layers - 1);
	vk_convert (p->d.format, *Data (p, level, layer) + ((size_t) y * w + x) * vk_texel_bytes (p->d.format), QVK_RGBA32F, out, 1);
	for (n = 0; n < 3 && p->d.format == QVK_RGBA8_SRGB; n++)
		out[n] = Linear (out[n]);
}

// The texel of `to` whose place in `from` is (u, v, z), in texels; a 3D image's layers are filtered too.
static void Sample (pic_t *from, int level, float u, float v, float z, bool deep, bool linear, float out[4])
{
	int	  n, k;
	float all[4] = {0};
	if (!linear)
	{
		Texel (from, level, (int) floorf (z), (int) floorf (u), (int) floorf (v), out);
		return;
	}
	u -= 0.5f;
	v -= 0.5f;
	z -= deep ? 0.5f : 0.f;
	for (k = 0; k < 8; k++)
	{
		const float a = u - floorf (u), b = v - floorf (v), d = z - floorf (z);
		const float weight = (k & 1 ? a : 1.f - a) * (k & 2 ? b : 1.f - b) * (k & 4 ? d : 1.f - d);
		float		t[4];
		if (weight == 0.f)
			continue;
		Texel (from, level, (int) floorf (z) + (k >> 2), (int) floorf (u) + (k & 1), (int) floorf (v) + (k >> 1 & 1), t);
		for (n = 0; n < 4; n++)
			all[n] += weight * t[n];
	}
	memcpy (out, all, sizeof (all));
}

static void Store (pic_t *to, int level, int layer, int x, int y, float v[4])
{
	int w, h, layers, n;
	Size (to, level, &w, &h, &layers);
	for (n = 0; n < 3 && to->d.format == QVK_RGBA8_SRGB; n++)
		v[n] = Srgb (v[n]);
	vk_convert (QVK_RGBA32F, v, to->d.format, *Data (to, level, layer) + ((size_t) y * w + x) * vk_texel_bytes (to->d.format), 1);
}

static float Slack (qvk_format f) { return f == QVK_RG11B10F ? 0.035f : f == QVK_RGBA8_SRGB ? 0.03f : 0.012f; }

static const qvk_format scaled[] = {QVK_RGBA8, QVK_RGBA8_SRGB, QVK_BGRA8, QVK_RGB10A2, QVK_RGBA16F, QVK_RG11B10F, QVK_R8, QVK_RG8, QVK_R16F, QVK_RG16F};

static void ScaleBoth (pic_t *to, int tolevel, int tolayer, qvk_rect tr, pic_t *from, int fromlevel, int fromlayer, qvk_rect fr, bool linear)
{
	int	  x, y;
	float v[4];
	qvk_scale (qvk_stream_cmd (QVK_VIEWS), to->i, tolevel, tolayer, tr, from->i, fromlevel, fromlayer, fr, linear);
	for (y = 0; y < tr.h; y++)
		for (x = 0; x < tr.w; x++)
		{
			const float u = (float) fr.x + ((float) x + 0.5f) * (float) fr.w / (float) tr.w, t = (float) fr.y + ((float) y + 0.5f) * (float) fr.h / (float) tr.h;
			Sample (from, fromlevel, u, t, (float) fromlayer + (from->d.kind == QVK_3D ? 0.5f : 0.f), from->d.kind == QVK_3D, linear, v);
			Store (to, tolevel, tolayer, tr.x + x, tr.y + y, v);
		}
}

static int refused;

static void Scales (void)
{
	size_t a, b;
	int	   kind;
	for (a = 0; a < countof (scaled); a++)
		for (b = 0; b < countof (scaled); b++)
		{
			pic_t from, to;
			if (!vk_can_scale (scaled[b], scaled[a], true))
			{
				refused++;
				continue;
			}
			from = MakePic ("scaled from", scaled[a], QVK_2D_ARRAY, 60, 36, 3, 2);
			to = MakePic ("scaled to", scaled[b], QVK_2D_ARRAY, 90, 72, 2, 2);
			ScaleBoth (&to, 0, 1, (qvk_rect) {0, 0, 60, 72}, &from, 0, 2, (qvk_rect) {0, 0, 20, 24}, false); // x 3, nearest
			ScaleBoth (&to, 1, 0, (qvk_rect) {10, 5, 20, 12}, &from, 0, 1, (qvk_rect) {0, 0, 60, 36}, false); // to a third
			ScaleBoth (&to, 0, 0, (qvk_rect) {7, 9, 30, 18}, &from, 0, 0, (qvk_rect) {0, 0, 60, 36}, true); // to a half
			ScaleBoth (&to, 1, 1, (qvk_rect) {0, 0, 45, 36}, &from, 1, 2, (qvk_rect) {4, 2, 18, 12}, true);
			ComparePic (&to, Slack (scaled[b]) + (scaled[a] == QVK_RG11B10F ? 0.02f : 0.f), "scaled");
			DropPic (&from);
			DropPic (&to);
		}
	// From level to level of one image, a cube's faces, a 3D image's slices.
	for (kind = QVK_2D; kind <= QVK_3D; kind++)
	{
		pic_t p = MakePic ("scaled onto itself", QVK_RGBA8, (qvk_kind) kind, 48, 48, kind == QVK_3D ? 8 : kind == QVK_2D_ARRAY ? 4 : 1, 3);
		ScaleBoth (&p, 1, 0, (qvk_rect) {4, 8, 16, 16}, &p, 0, 0, (qvk_rect) {0, 0, 48, 48}, false); // (to a half would ask between two texels)
		if (kind != QVK_2D)
			ScaleBoth (&p, 0, 2, (qvk_rect) {5, 6, 30, 30}, &p, 0, 1, (qvk_rect) {7, 8, 10, 10}, false);
		ComparePic (&p, 0.f, "scaled onto itself");
		DropPic (&p);
	}
	Settle ();
}

static void Mips (void)
{
	size_t f;
	int	   kind, turn, level, layer, x, y, w, h, layers, fw, fh, fl;
	float  v[4];
	for (f = 0; f < countof (scaled); f++)
		for (kind = QVK_2D; kind <= QVK_3D; kind++)
			for (turn = 0; turn < 3; turn++) // a power of two, another size, one layer alone
			{
				const int side = turn == 1 ? 45 : 64, tall = kind == QVK_CUBE ? side : turn == 1 ? 27 : 32, deep = kind == QVK_3D ? (turn == 1 ? 11 : 8) : kind == QVK_2D_ARRAY ? 3 : 1;
				pic_t	  p;
				int		  one = -1;
				if (!vk_can_scale (scaled[f], scaled[f], true))
				{
					refused++;
					continue;
				}
				p = MakePic (va ("levels of %s", kinds[kind]), scaled[f], (qvk_kind) kind, side, tall, deep, -1);
				if (turn == 2 && kind != QVK_3D)
					one = p.layers - 1;
				qvk_mips (qvk_stream_cmd ((qvk_stream) Below (QVK_STREAMS)), p.i, one);
				for (level = 1; level < p.d.levels; level++)
				{
					Size (&p, level, &w, &h, &layers);
					Size (&p, level - 1, &fw, &fh, &fl);
					// What the device made of the level before is what it goes on from: each level is judged by itself.
					for (layer = 0; layer < layers; layer++)
						for (y = 0; y < h && (one < 0 || layer == one); y++)
							for (x = 0; x < w; x++)
							{
								const float z = kind == QVK_3D ? ((float) layer + 0.5f) * (float) fl / (float) layers : (float) layer;
								Sample (&p, level - 1, ((float) x + 0.5f) * (float) fw / (float) w, ((float) y + 0.5f) * (float) fh / (float) h, z, kind == QVK_3D, true, v);
								Store (&p, level, layer, x, y, v);
							}
					for (layer = 0; layer < layers; layer++)
					{
						byte *got = (byte *) Need ((size_t) w * h * 16), *want = *Data (&p, level, layer);
						vk_check (qvk_read (p.i, level, layer, (qvk_rect) {0, 0, w, h}, QVK_FMT_NONE, got), "a level read");
						SamePart (&p, level, layer, got, want, (uint32_t) (w * h), one < 0 || layer == one ? Slack (scaled[f]) : 0.f, one < 0 ? "qvk_mips" : "qvk_mips of one layer");
						memcpy (want, got, (size_t) w * h * vk_texel_bytes (scaled[f]));
						free (got);
					}
				}
				DropPic (&p);
			}
	Settle ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Reads for later.

static const void *Wait (uint32_t ticket, int *frames)
{
	const void *rows = NULL;
	for (*frames = 0; *frames < 8 && !(rows = qvk_read_map (ticket)); ++*frames)
		qvk_frame_end ();
	return rows;
}

static void Later (void)
{
	const qvk_format formats[] = {QVK_RGBA8, QVK_BGRA8, QVK_RGBA16F, QVK_R32UI, QVK_D16, QVK_D32F, QVK_D24_S8, QVK_D32F_S8};
	size_t			 f;
	int				 kind, level, layer, w, h, layers, n, frames, most = 0;
	for (f = 0; f < countof (formats); f++)
		for (kind = QVK_2D; kind <= QVK_3D; kind++)
		{
			uint32_t tickets[64];
			pic_t	 p;
			if (formats[f] >= QVK_D16 && kind == QVK_3D)
				continue;
			p = MakePic ("read later", formats[f], (qvk_kind) kind, 30, kind == QVK_CUBE ? 30 : 21, kind == QVK_3D ? 6 : kind == QVK_2D_ARRAY ? 3 : 1, -1);
			for (level = n = 0; level < p.d.levels; level++)
			{
				Size (&p, level, &w, &h, &layers);
				for (layer = 0; layer < layers; layer++)
					tickets[n++] = qvk_read_later (qvk_stream_cmd (QVK_WINDOW), p.i, level, layer, (qvk_rect) {0, 0, w, h}, formats[f] >= QVK_D16 ? DepthRaw (&p) : QVK_FMT_NONE);
			}
			vk_check (!qvk_read_map (tickets[0]), "a ticket had its rows before its frame was submitted");
			for (level = n = 0; level < p.d.levels; level++)
			{
				Size (&p, level, &w, &h, &layers);
				for (layer = 0; layer < layers; layer++, n++)
				{
					const byte *rows = (const byte *) Wait (tickets[n], &frames);
					most = q_max (most, frames);
					vk_check (rows != NULL, "a ticket's rows never came");
					if (rows)
						SamePart (&p, level, layer, rows, *Data (&p, level, layer), (uint32_t) (w * h), 0.f, "read later");
					qvk_read_free (tickets[n]);
				}
			}
			DropPic (&p);
		}
	Con_SafePrintf ("copies: the rows of a ticket came after %d frames\n", most);
	{ // another format, a part, one given back before its rows came, a runtime's image
		pic_t				 p = MakePic ("in another format", QVK_BGRA8, QVK_2D, 33, 17, 1, 1);
		const qvk_rect		 r = {5, 3, 20, 9};
		const uint32_t		 a = qvk_read_later (qvk_stream_cmd (QVK_VIEWS), p.i, 0, 0, r, QVK_RGBA8), early = qvk_read_later (qvk_stream_cmd (QVK_VIEWS), p.i, 0, 0, r, QVK_FMT_NONE);
		const qvk_image_desc d = {.name = "a runtime's", .format = QVK_BGRA8, .width = 33, .height = 17, .use = QVK_COPIED};
		qvk_image			 wrapped = qvk_image_wrap (vk_image (p.i)->image, &d, VK_FORMAT_B8G8R8A8_UNORM, VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL);
		const uint32_t		 b = qvk_read_later (qvk_stream_cmd (QVK_EYES), wrapped, 0, 0, r, QVK_FMT_NONE);
		const byte			*rows, *data = *Data (&p, 0, 0);
		int					 x, y, wrong = 0;
		qvk_read_free (early);
		rows = (const byte *) Wait (a, &frames);
		for (y = 0; y < r.h; y++)
			for (x = 0; x < r.w; x++)
			{
				const byte *is = rows + (y * r.w + x) * 4, *was = data + ((r.y + y) * 33 + r.x + x) * 4;
				wrong += is[0] != was[2] || is[1] != was[1] || is[2] != was[0] || is[3] != was[3];
			}
		vk_check (!wrong, "a ticket in another format: %d pixels are wrong", wrong);
		rows = (const byte *) Wait (b, &frames);
		for (y = 0; y < r.h; y++) // its first row is the picture's top
			wrong += memcmp (rows + y * r.w * 4, data + ((17 - 1 - r.y - y) * 33 + r.x) * 4, (size_t) r.w * 4) != 0;
		vk_check (!wrong, "a ticket of a runtime's image: %d rows are wrong", wrong);
		qvk_read_free (a);
		qvk_read_free (b);
		qvk_image_unwrap (&wrapped);
		DropPic (&p);
	}
	Settle ();
}

#define GATE_SIDE  2048
#define GATE_WORDS (GATE_SIDE * GATE_SIDE * 2) // 33.5 MB: RGBA16F

static uint32_t GateWord (uint32_t k, uint32_t number) { return (k * 2654435761u + number) & 0x3BFF3BFFu; } // (as halves: finite)

typedef struct {
	const uint32_t *rows;
	uint32_t		number, wrong;
	SDL_atomic_t	done;
} job_t;

static int GateJob (void *data) // what packs a gate's picture, on its own thread
{
	job_t	*j = (job_t *) data;
	uint32_t k, round;
	for (round = 0; round < 4; round++) // (so that frames pass while it reads)
		for (k = 0; k < GATE_WORDS; k++)
			j->wrong += j->rows[k] != GateWord (k, j->number);
	SDL_AtomicSet (&j->done, 1);
	return 0;
}

static void Gate (void)
{
	const qvk_image_desc d = {.name = "a gate's picture", .format = QVK_RGBA16F, .width = GATE_SIDE, .height = GATE_SIDE, .use = QVK_COPIED};
	const qvk_rect		 all = {0, 0, GATE_SIDE, GATE_SIDE};
	uint32_t			*rows = (uint32_t *) Need (GATE_WORDS * 4), k, number, allocations = 0;
	qvk_image			 i = qvk_image_create (&d);
	double				 start, mapping, most = 0.0;
	int					 frames, during;
	for (number = 1; number <= 3; number++)
	{
		job_t		j = {.number = number};
		uint32_t	ticket;
		SDL_Thread *thread;
		for (k = 0; k < GATE_WORDS; k++)
			rows[k] = GateWord (k, number);
		qvk_image_write (i, 0, 0, all, rows, 0);
		ticket = qvk_read_later (qvk_stream_cmd (QVK_BEFORE), i, 0, 0, all, QVK_FMT_NONE);
		start = Sys_DoubleTime ();
		j.rows = (const uint32_t *) Wait (ticket, &frames);
		vk_check (j.rows != NULL, "a gate's picture never came");
		if (!j.rows)
			break;
		start = Sys_DoubleTime ();
		mapping = qvk_read_map (ticket) == j.rows ? Sys_DoubleTime () - start : 1.0;
		most = q_max (most, mapping);
		thread = SDL_CreateThread (GateJob, "gate", &j);
		// Meanwhile frames go on, write the image again and read others.
		for (during = 0; !SDL_AtomicGet (&j.done) && during < 100000; during++)
		{
			const uint32_t small = qvk_read_later (qvk_stream_cmd (QVK_BEFORE), i, 0, 0, (qvk_rect) {0, 0, 512, 512}, QVK_FMT_NONE);
			if (during < 4)
				qvk_image_write (i, 0, 0, (qvk_rect) {0, 0, GATE_SIDE, 64}, rows + 64, 0);
			qvk_frame_end ();
			qvk_read_free (small);
		}
		SDL_WaitThread (thread, NULL);
		vk_check (!j.wrong, "a job read %u wrong words of a gate's picture", j.wrong);
		vk_check (during > 0, "no frame passed while a job read");
		qvk_read_free (ticket);
		if (number == 2)
			allocations = vk_memory_count ().allocations;
		if (number > 1)
			vk_check (vk_memory_count ().allocations == allocations, "the third 33 MB read allocated memory again");
		Con_SafePrintf ("copies: 33.5 MB read later: there after %d frames, lent in %.3f ms, read by a job over %d frames\n", frames, mapping * 1000.0, during);
	}
	vk_check (most < 0.001, "qvk_read_map took %.2f ms: it lends, it doesn't copy", most * 1000.0);
	free (rows);
	qvk_image_destroy (&i);
	Settle ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Faults on purpose: refused, with words that name what is wrong.

static uint32_t faults, before;

static void Fault (const char *want, const char *want2)
{
	if (!want)
	{
		before = vk_errors;
		vk_errors_expected = true;
		return;
	}
	vk_check (vk_errors == before + 1 && strstr (vk_errortext, want) && strstr (vk_errortext, want2), "a fault (%s) said %u times: %s", want, vk_errors - before, vk_errortext);
	vk_errors = before;
	vk_errors_expected = false;
	faults++;
}

#define FAULT(call, want, want2) (Fault (NULL, NULL), (void) (call), Fault (want, want2))

static void Faults (void)
{
	const qvk_rect		 r = {0, 0, 16, 16}, half = {0, 0, 8, 8};
	const qvk_image_desc several = {.name = "with four samples", .format = QVK_RGBA8, .width = 32, .height = 32, .samples = 4, .use = QVK_DRAWN};
	const qvk_image_desc tile = {.name = "in the tile", .format = QVK_RGBA8, .width = 32, .height = 32, .use = QVK_DRAWN | QVK_TILE};
	const qvk_image_desc theirs = {.name = "a runtime's", .format = QVK_RGBA8, .width = 32, .height = 32, .use = QVK_COPIED};
	pic_t				 a = MakePic ("picture A", QVK_RGBA8, QVK_2D, 32, 32, 1, 3), b = MakePic ("picture B", QVK_RGBA8, QVK_2D, 32, 32, 1, 3);
	pic_t				 whole = MakePic ("whole numbers", QVK_R32UI, QVK_2D, 32, 32, 1, 3), deep = MakePic ("a volume", QVK_RGBA8, QVK_3D, 32, 32, 4, 3);
	qvk_image			 ms = qvk_image_create (&several), t = qvk_image_create (&tile), gone;
	qvk_image			 wrapped = qvk_image_wrap (vk_image (a.i)->image, &theirs, VK_FORMAT_R8G8B8A8_UNORM, VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL);
	qvk_cmd				*c = qvk_stream_cmd (QVK_VIEWS);
	uint32_t			 ticket, k;

	c->open = true;
	c->chain[0].name = "scene";
	FAULT (qvk_copy (c, b.i, 0, 0, 0, 0, a.i, 0, 0, r), "qvk_copy", "\"scene\"");
	FAULT (qvk_scale (c, b.i, 0, 0, r, a.i, 0, 0, half, true), "qvk_scale", "\"scene\"");
	FAULT (qvk_mips (c, a.i, -1), "qvk_mips", "\"scene\"");
	FAULT (qvk_read_later (c, a.i, 0, 0, r, QVK_FMT_NONE), "qvk_read_later", "\"scene\"");
	c->open = false;

	FAULT (qvk_copy (c, wrapped, 0, 0, 0, 0, b.i, 0, 0, r), "a runtime's", "flipped");
	FAULT (qvk_scale (c, wrapped, 0, 0, r, b.i, 0, 0, half, true), "a runtime's", "flipped");
	FAULT (qvk_mips (c, wrapped, -1), "a runtime's", "flipped");
	FAULT (qvk_copy (c, b.i, 0, 0, 0, 0, whole.i, 0, 0, r), "whole numbers", "two formats");
	FAULT (qvk_copy (c, ms, 0, 0, 0, 0, a.i, 0, 0, r), "with four samples", "resolved");
	FAULT (qvk_copy (c, b.i, 0, 0, 0, 0, t, 0, 0, r), "in the tile", "when its pass ends");
	FAULT (qvk_copy (c, b.i, 0, 0, 20, 0, a.i, 0, 0, r), "picture B", "has no part");
	FAULT (qvk_copy (c, b.i, 3, 0, 0, 0, a.i, 0, 0, r), "picture B", "level 3");
	FAULT (qvk_copy (c, a.i, 0, 0, 8, 8, a.i, 0, 0, r), "picture A", "onto itself");
	FAULT (qvk_scale (c, b.i, 0, 0, r, whole.i, 0, 0, half, false), "whole numbers", "the other isn't");
	FAULT (qvk_mips (c, whole.i, -1), "whole numbers", "no linear filter");
	FAULT (qvk_mips (c, deep.i, 1), "a volume", "layer -1");
	FAULT (qvk_scale (c, b.i, 0, 0, r, deep.i, 0, 0, half, true), "a volume", "a 3D image");
	FAULT (qvk_read_later (c, ms, 0, 0, r, QVK_FMT_NONE), "with four samples", "resolve");
	vk_image (a.i)->lost = true;
	FAULT (qvk_copy (c, b.i, 0, 0, 0, 0, a.i, 0, 0, r), "picture A", "dropped");
	vk_image (a.i)->lost = false;
	gone = whole.i;
	DropPic (&whole);
	FAULT (qvk_copy (c, b.i, 0, 0, 0, 0, gone, 0, 0, r), "stale", "whole numbers");

	ticket = qvk_read_later (c, a.i, 0, 0, r, QVK_FMT_NONE);
	qvk_read_free (ticket);
	FAULT (qvk_read_free (ticket), "qvk_read_free", "picture A");
	FAULT (qvk_read_map (ticket), "qvk_read_map", "picture A");
	FAULT (qvk_read_free (0), "qvk_read_free", "isn't out");
	ticket = qvk_read_later (c, a.i, 0, 0, r, QVK_FMT_NONE);
	vk_ticketpatience = 0.0;
	for (k = 0; k < 1003; k++)
		qvk_frame_end ();
	FAULT (qvk_frame_end (), "never freed", "picture A");
	qvk_frame_end (); // (said once)
	vk_ticketpatience = 20.0;
	qvk_read_free (ticket);

	Con_SafePrintf ("copies: %u faults on purpose, each refused in words, such as: %s\n", faults, vk_errortext);
	qvk_image_unwrap (&wrapped);
	qvk_image_destroy (&ms);
	qvk_image_destroy (&t);
	DropPic (&a);
	DropPic (&b);
	DropPic (&deep);
	Settle ();
}

void vk_selftest_copies (void)
{
	const int		  p = COM_CheckParm ("-vkseed");
	vk_memory_numbers start, end;
	seed = 0x9E3779B97F4A7C15ull + (p && p + 1 < com_argc ? (uint64_t) Q_atoi (com_argv[p + 1]) : 0);
	compared = faults = 0;
	refused = 0;
	Settle ();
	start = vk_memory_count ();
	Copies ();
	Resolves ();
	Scales ();
	Mips ();
	Later ();
	Gate ();
	Faults ();
	end = vk_memory_count ();
	vk_check (end.usedbytes == start.usedbytes && end.pieces == start.pieces, "memory isn't back at its start: %u pieces, not %u", end.pieces, start.pieces);
	Con_SafePrintf ("copies: %u levels and layers compared%s\n", compared, refused ? va ("; %d pairs of formats that this device can't scale left out", refused) : "");
}
#endif
