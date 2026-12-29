// Quake/vk/vk_image.c -- images, their views, the texture table (descriptor set 1) with its samplers, the dummies that empty
// fields read, and the layouts: outside a pass every image is in its home layout, whoever moves it brings it back.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_pack.h"
#include <math.h>

#define PLACE_BITS	20
#define PLACE_MASK	((1u << PLACE_BITS) - 1)
#define NO_PLACE	UINT32_MAX
#define PIECE_BYTES (8u << 20)

typedef enum { AS_NONE, AS_UNORM8, AS_BGRA8, AS_RGB10A2, AS_HALF, AS_FLOAT, AS_RG11B10, AS_UINT8, AS_UINT32, AS_INT16, AS_UNORM16, AS_D24 } texel_t;

typedef struct {
	VkFormat vk;
	uint8_t	 bytes, channels, texel; // of a depth format: of its depth
	bool	 depth, stencil;
} format_t;

static const format_t formats[QVK_FMT_COUNT] = {
	[QVK_FMT_NONE] = {VK_FORMAT_UNDEFINED, 1, 1, AS_NONE},
	[QVK_RGBA8] = {VK_FORMAT_R8G8B8A8_UNORM, 4, 4, AS_UNORM8},
	[QVK_RGBA8_SRGB] = {VK_FORMAT_R8G8B8A8_SRGB, 4, 4, AS_UNORM8}, // (read as it is stored, as glReadPixels did)
	[QVK_BGRA8] = {VK_FORMAT_B8G8R8A8_UNORM, 4, 4, AS_BGRA8},
	[QVK_RGB10A2] = {VK_FORMAT_A2B10G10R10_UNORM_PACK32, 4, 4, AS_RGB10A2},
	[QVK_RGBA16F] = {VK_FORMAT_R16G16B16A16_SFLOAT, 8, 4, AS_HALF},
	[QVK_RGBA32F] = {VK_FORMAT_R32G32B32A32_SFLOAT, 16, 4, AS_FLOAT},
	[QVK_RG11B10F] = {VK_FORMAT_B10G11R11_UFLOAT_PACK32, 4, 3, AS_RG11B10},
	[QVK_R8] = {VK_FORMAT_R8_UNORM, 1, 1, AS_UNORM8},
	[QVK_RG8] = {VK_FORMAT_R8G8_UNORM, 2, 2, AS_UNORM8},
	[QVK_R8UI] = {VK_FORMAT_R8_UINT, 1, 1, AS_UINT8},
	[QVK_R32UI] = {VK_FORMAT_R32_UINT, 4, 1, AS_UINT32},
	[QVK_R16F] = {VK_FORMAT_R16_SFLOAT, 2, 1, AS_HALF},
	[QVK_R32F] = {VK_FORMAT_R32_SFLOAT, 4, 1, AS_FLOAT},
	[QVK_RG16F] = {VK_FORMAT_R16G16_SFLOAT, 4, 2, AS_HALF},
	[QVK_RG32UI] = {VK_FORMAT_R32G32_UINT, 8, 2, AS_UINT32},
	[QVK_RGBA16I] = {VK_FORMAT_R16G16B16A16_SINT, 8, 4, AS_INT16},
	[QVK_RGBA32UI] = {VK_FORMAT_R32G32B32A32_UINT, 16, 4, AS_UINT32},
	[QVK_D16] = {VK_FORMAT_D16_UNORM, 2, 1, AS_UNORM16, true},
	[QVK_D32F] = {VK_FORMAT_D32_SFLOAT, 4, 1, AS_FLOAT, true},
	[QVK_D32F_S8] = {VK_FORMAT_D32_SFLOAT_S8_UINT, 4, 1, AS_FLOAT, true, true},
	[QVK_D24_S8] = {VK_FORMAT_D24_UNORM_S8_UINT, 4, 1, AS_D24, true, true},
};

typedef struct {
	qvk_view_of of;
	bool		attachment;
	VkImageView view;
	uint32_t	place; // in the table, or NO_PLACE
} part_t;

typedef struct {
	int		 level, layer; // -1: all
	qvk_rect r;
} region_t;

typedef struct {
	vk_image_slot		  s;
	VkFormat			  viewformat; // a runtime's image may have been made as another one
	VkPipelineStageFlags2 nowstages;  // of the last move away from home
	VkAccessFlags2		  nowwrote;
	VkImageLayout		  now;
	bool				  fresh;	// UNDEFINED: nothing was ever in it
	bool				  writing;	// in TRANSFER_DST in this round's uploads
	int					  touched;	// 1 + its place in the list that goes home at the round's end
	uint64_t			  epoch;	// of the next two: what was written in it, in `wrote`
	int					  numwrote, lastwrote;
	part_t				 *parts; // [0] the whole image, when it may be sampled
	int					  numparts, maxparts;
} image_t;

typedef struct {
	int	  filtermode;
	float anisotropy, worldbias, canvasbias;
} settings_t;

typedef struct {
	region_t where;
	int		 before; // of the same image
} wrote_t;
#define MOST_WROTE 32 // of an image before a barrier: each is held against all of them

VkDescriptorSetLayout vk_table_layout;
VkDescriptorSet		  vk_table;

static VkDescriptorPool tablepool;
static uint32_t		   *freeplaces, numfreeplaces, maxfreeplaces, nextplace;
static VkDescriptorImageInfo *places; // what each has, for the sets of vk_descriptor.c
static vk_slots			images = {.bytes = sizeof (image_t)};
static struct {
	qvk_image	image;
	qvk_view_of of;
} *placeof; // what each place shows, for the checker, the recorder, dumps
static uint32_t maxplaceof;
static uint32_t		   *touched;
static int				numtouched, maxtouched;
static wrote_t			wrote[1024]; // this epoch's, all images'
static int				numwrote;
static uint64_t			wroteepoch;
static VkFormat			d24s8; // or what stands for it

static qvk_sampler samplerkeys[QVK_TABLE_SAMPLERS];
static VkSampler   samplers[QVK_TABLE_SAMPLERS];
static int		   numsamplers;
static settings_t  settings = {2, 1.f, 0.f, 0.f}, wanted = {2, 1.f, 0.f, 0.f};

static qvk_image dummies[4][3], msdummies[2][3], shadowdummies[3]; // msdummies: [1] an array
static qvk_tex	 dummytex[4][3], msdummytex[2][3], shadowdummytex[3];

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Formats and texels.

VkFormat vk_format (qvk_format f) { return f == QVK_D24_S8 && d24s8 ? d24s8 : formats[f].vk; }
bool	 vk_has_stencil (qvk_format f) { return formats[f].stencil; }
uint32_t vk_texel_bytes (qvk_format f) { return formats[f].bytes; }
int		 vk_image_layers (const qvk_image_desc *d) { return d->kind == QVK_CUBE ? d->layers * 6 : d->kind == QVK_3D ? 1 : d->layers; }

void vk_image_level_size (const qvk_image_desc *d, int level, int *w, int *h, int *depth)
{
	level = CLAMP (0, level, 31);
	*w = q_max (d->width >> level, 1);
	*h = q_max (d->height >> level, 1);
	*depth = d->kind == QVK_3D ? q_max (d->depth >> level, 1) : 1;
}

// A float of `mantissa` bits, five of exponent and no sign (R11, G11, B10), or a half without its sign.
static float SmallToFloat (uint32_t v, int mantissa)
{
	const uint32_t m = v & ((1u << mantissa) - 1), e = v >> mantissa & 31;
	if (e == 31)
		return m ? NAN : INFINITY;
	return e ? ldexpf (1.f + (float) m / (float) (1u << mantissa), (int) e - 15) : ldexpf ((float) m / (float) (1u << mantissa), -14);
}

static uint32_t FloatToSmall (float f, int mantissa)
{
	int			   e;
	uint32_t	   m;
	const uint32_t inf = 31u << mantissa;
	if (f != f)
		return inf | 1;
	if (f <= 0.f)
		return 0;
	if (f >= 65536.f)
		return inf;
	frexpf (f, &e); // f = 0.5..1 * 2^e
	e = q_max (e - 1, -14);
	m = (uint32_t) rintf (ldexpf (f, mantissa - e));
	return ((uint32_t) (e + 14) << mantissa) + m; // (m has the leading one of a normal number: it counts the exponent up)
}

typedef struct {
	bool	 whole; // the numbers are integers, in i
	float	 f[4];
	int64_t	 i[4];
} rgba_t;

static rgba_t Decode (qvk_format format, const byte *p)
{
	const format_t *f = &formats[format];
	rgba_t			c = {.f = {0.f, 0.f, 0.f, 1.f}, .i = {0, 0, 0, 1}};
	uint32_t		u[4] = {0};
	uint16_t		h[4] = {0};
	int				k;
	switch (f->texel)
	{
	case AS_UNORM8:
		for (k = 0; k < f->channels; k++)
			c.f[k] = p[k] / 255.f;
		break;
	case AS_BGRA8:
		for (k = 0; k < 4; k++)
			c.f[k] = p[k < 3 ? 2 - k : 3] / 255.f;
		break;
	case AS_RGB10A2:
		memcpy (u, p, 4);
		for (k = 0; k < 3; k++)
			c.f[k] = (float) (u[0] >> 10 * k & 1023) / 1023.f;
		c.f[3] = (float) (u[0] >> 30) / 3.f;
		break;
	case AS_HALF:
		memcpy (h, p, f->bytes);
		for (k = 0; k < f->channels; k++)
			c.f[k] = SmallToFloat (h[k] & 0x7FFF, 10) * (h[k] & 0x8000 ? -1.f : 1.f);
		break;
	case AS_FLOAT:
		memcpy (c.f, p, f->bytes);
		break;
	case AS_RG11B10:
		memcpy (u, p, 4);
		c.f[0] = SmallToFloat (u[0] & 2047, 6);
		c.f[1] = SmallToFloat (u[0] >> 11 & 2047, 6);
		c.f[2] = SmallToFloat (u[0] >> 22, 5);
		break;
	case AS_UINT8:
		c.i[0] = p[0];
		break;
	case AS_UINT32:
		memcpy (u, p, f->bytes);
		for (k = 0; k < f->channels; k++)
			c.i[k] = u[k];
		break;
	case AS_INT16:
		memcpy (h, p, f->bytes);
		for (k = 0; k < f->channels; k++)
			c.i[k] = (int16_t) h[k];
		break;
	case AS_UNORM16:
		memcpy (h, p, 2);
		c.f[0] = h[0] / 65535.f;
		break;
	case AS_D24:
		memcpy (u, p, 4);
		c.f[0] = (float) ((double) (u[0] & 0xFFFFFF) / 16777215.0);
		break;
	default:
		break;
	}
	c.whole = f->texel == AS_UINT8 || f->texel == AS_UINT32 || f->texel == AS_INT16;
	for (k = 0; k < 4; k++)
		if (c.whole)
			c.f[k] = (float) c.i[k];
		else
			c.i[k] = (int64_t) CLAMP (-2147483648.f, c.f[k], 4294967040.f); // (a NaN becomes the lower end)
	return c;
}

static uint32_t Unorm (float v, float most) { return (uint32_t) (CLAMP (0.f, v, 1.f) * most + 0.5f); }

static void Encode (qvk_format format, const rgba_t *c, byte *p)
{
	const format_t *f = &formats[format];
	uint32_t		u[4];
	uint16_t		h[4];
	int				k;
	switch (f->texel)
	{
	case AS_UNORM8:
		for (k = 0; k < f->channels; k++)
			p[k] = (byte) Unorm (c->f[k], 255.f);
		break;
	case AS_BGRA8:
		for (k = 0; k < 4; k++)
			p[k < 3 ? 2 - k : 3] = (byte) Unorm (c->f[k], 255.f);
		break;
	case AS_RGB10A2:
		u[0] = Unorm (c->f[0], 1023.f) | Unorm (c->f[1], 1023.f) << 10 | Unorm (c->f[2], 1023.f) << 20 | Unorm (c->f[3], 3.f) << 30;
		memcpy (p, u, 4);
		break;
	case AS_HALF:
		for (k = 0; k < f->channels; k++)
			h[k] = (uint16_t) (FloatToSmall (fabsf (c->f[k]), 10) | (signbit (c->f[k]) ? 0x8000 : 0));
		memcpy (p, h, f->bytes);
		break;
	case AS_FLOAT:
		memcpy (p, c->f, f->bytes);
		break;
	case AS_RG11B10:
		u[0] = FloatToSmall (c->f[0], 6) | FloatToSmall (c->f[1], 6) << 11 | FloatToSmall (c->f[2], 5) << 22;
		memcpy (p, u, 4);
		break;
	case AS_UINT8:
		p[0] = (byte) c->i[0];
		break;
	case AS_UINT32:
		for (k = 0; k < f->channels; k++)
			u[k] = (uint32_t) c->i[k];
		memcpy (p, u, f->bytes);
		break;
	case AS_INT16:
		for (k = 0; k < f->channels; k++)
			h[k] = (uint16_t) c->i[k];
		memcpy (p, h, f->bytes);
		break;
	case AS_UNORM16:
		h[0] = (uint16_t) Unorm (c->f[0], 65535.f);
		memcpy (p, h, 2);
		break;
	case AS_D24:
		u[0] = (uint32_t) (CLAMP (0.0, (double) c->f[0], 1.0) * 16777215.0 + 0.5);
		memcpy (p, u, 4);
		break;
	default:
		break;
	}
}

void vk_convert (qvk_format from, const void *src, qvk_format to, void *dst, uint32_t count)
{
	const byte *s = (const byte *) src;
	byte	   *d = (byte *) dst;
	uint32_t	i;
	if (formats[from].texel == formats[to].texel && formats[from].channels == formats[to].channels)
		memcpy (dst, src, (size_t) count * formats[from].bytes);
	else
		for (i = 0; i < count; i++, s += formats[from].bytes, d += formats[to].bytes)
		{
			const rgba_t c = Decode (from, s);
			Encode (to, &c, d);
		}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Slots.

static image_t *Slot (qvk_image i, const char *what)
{
	image_t *img = (image_t *) vk_slot_of (&images, i.id);
	if (!img)
	{
		const image_t *old = (const image_t *) vk_slot_last (&images, i.id);
		vk_error ("%s: a stale image (%x, now or last \"%s\")", what, i.id, old ? old->s.name : "?");
	}
	return img;
}

vk_image_slot *vk_image (qvk_image i)
{
	image_t *img = Slot (i, "an image");
	return img ? &img->s : NULL;
}

uint32_t vk_images_live (void) { return images.live; }

static qvk_image_desc WholeDesc (const qvk_image_desc *d)
{
	qvk_image_desc out = *d;
	int			   size;
	out.width = q_max (out.width, 1);
	out.height = q_max (out.height, 1);
	out.depth = out.kind == QVK_3D ? q_max (out.depth, 1) : 1;
	out.layers = out.kind == QVK_2D || out.kind == QVK_3D ? 1 : q_max (out.layers, 1);
	out.samples = q_max (out.samples, 1);
	if (out.levels < 0)
		for (out.levels = 1, size = q_max (q_max (out.width, out.height), out.depth); size > 1; size >>= 1)
			out.levels++;
	out.levels = q_max (out.levels, 1);
	return out;
}

static VkImageAspectFlags Aspects (const image_t *img)
{
	const format_t *f = &formats[img->s.desc.format];
	return !f->depth ? VK_IMAGE_ASPECT_COLOR_BIT : VK_IMAGE_ASPECT_DEPTH_BIT | (f->stencil ? VK_IMAGE_ASPECT_STENCIL_BIT : 0); // (a barrier names both)
}

// Who uses it at home, and how.
static VkAccessFlags2 HomeAccess (const image_t *img)
{
	if (!img->s.ours) // Match the runtime stages chosen in qvk_image_wrap.
	{
		if (img->s.home == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL)
			return VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
		if (img->s.home == VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT)
			return VK_ACCESS_2_FRAGMENT_DENSITY_MAP_READ_BIT_EXT;
		return VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
	}
	return VK_ACCESS_2_SHADER_SAMPLED_READ_BIT | (img->s.desc.use & QVK_STORED ? VK_ACCESS_2_SHADER_STORAGE_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT : 0);
}

VkAccessFlags2 vk_image_access (const vk_image_slot *slot) { return HomeAccess ((const image_t *) slot); }

static VkImageMemoryBarrier2 Move (const image_t *img, VkImageLayout from, VkPipelineStageFlags2 fromstages, VkAccessFlags2 wrote, VkImageLayout to,
								   VkPipelineStageFlags2 tostages, VkAccessFlags2 access)
{
	return (VkImageMemoryBarrier2) {
		.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
		.srcStageMask = fromstages,
		.srcAccessMask = wrote,
		.dstStageMask = tostages,
		.dstAccessMask = access,
		.oldLayout = from,
		.newLayout = to,
		.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
		.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
		.image = img->s.image,
		.subresourceRange = {Aspects (img), 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS},
	};
}

static void Barriers (VkCommandBuffer cb, const VkImageMemoryBarrier2 *list, uint32_t count)
{
	const VkDependencyInfo d = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .imageMemoryBarrierCount = count, .pImageMemoryBarriers = list};
	if (count)
		vkCmdPipelineBarrier2 (cb, &d);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The table.

static void SetPlace (uint32_t place, VkImageView view, VkImageLayout layout)
{
	const VkDescriptorImageInfo info = {.imageView = view, .imageLayout = layout};
	places[place] = info;
	const VkWriteDescriptorSet	write = {.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
										 .dstSet = vk_table,
										 .dstBinding = 0,
										 .dstArrayElement = place,
										 .descriptorCount = 1,
										 .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
										 .pImageInfo = &info};
	vkUpdateDescriptorSets (vk.device, 1, &write, 0, NULL);
}

static uint32_t NewPlace (void)
{
	if (numfreeplaces)
		return freeplaces[--numfreeplaces];
	if (nextplace == vk_tablemax)
		Sys_Error ("vk: the texture table's %u places are taken", vk_tablemax);
	return nextplace++;
}

// No frame reads it any more. It shows black until someone else gets it: a stale index then costs a picture, not the device.
static void FreePlace (uint32_t place)
{
	const image_t *black = (const image_t *) vk_slot_of (&images, dummies[QVK_2D][VK_NUMBER_FLOAT].id);
	if (!vk_table)
		return;
	if (black)
		SetPlace (place, black->parts[0].view, black->s.home);
	if (place < maxplaceof) // (whoever still finds it in an old buffer: the recorder)
		placeof[place].image = (qvk_image) {0};
	if (numfreeplaces == maxfreeplaces)
	{
		maxfreeplaces = q_max (maxfreeplaces * 2, 1024u);
		freeplaces = (uint32_t *) realloc (freeplaces, maxfreeplaces * sizeof (*freeplaces));
		if (!freeplaces)
			Sys_Error ("vk: out of memory");
	}
	freeplaces[numfreeplaces++] = place;
}

static VkSampler MakeSampler (qvk_sampler s)
{
	const bool			shadow = s & QVK_SHADOW, mips = s & (QVK_MIP_NEAREST | QVK_MIP_LINEAR);
	const int			mode = CLAMP (0, settings.filtermode, 5); // gl_texturemode's six: nearest, then linear, each without mips, with nearest, with linear ones
	const bool			linear = s & QVK_BY_MODE ? mode >= 3 : (s & QVK_LINEAR) != 0;
	const bool			miplinear = s & QVK_BY_MODE ? mode % 3 == 2 : (s & QVK_MIP_LINEAR) != 0;
	const bool			mipped = mips && (!(s & QVK_BY_MODE) || mode % 3);
	float				anisotropy = s & QVK_ANISO16 ? 16.f : s & QVK_ANISO8 ? 8.f : s & QVK_TUNED ? settings.anisotropy : 1.f;
	const float			bias = (s & QVK_TUNED ? settings.worldbias : 0.f) + (s & QVK_CANVAS_BIAS ? settings.canvasbias : 0.f);
	const VkSamplerAddressMode edge = s & QVK_REPEAT	? VK_SAMPLER_ADDRESS_MODE_REPEAT
									  : s & QVK_BORDER0 ? VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER
														: VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
	VkSamplerCreateInfo info = {
		.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
		.magFilter = linear && !(s & QVK_MAG_NEAREST) ? VK_FILTER_LINEAR : VK_FILTER_NEAREST,
		.minFilter = linear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST,
		.mipmapMode = miplinear && mipped ? VK_SAMPLER_MIPMAP_MODE_LINEAR : VK_SAMPLER_MIPMAP_MODE_NEAREST,
		.addressModeU = edge,
		.addressModeV = edge,
		.addressModeW = edge,
		.mipLodBias = CLAMP (-vk_limits.maxSamplerLodBias, bias, vk_limits.maxSamplerLodBias),
		.compareEnable = shadow,
		.compareOp = shadow ? VK_COMPARE_OP_GREATER_OR_EQUAL : VK_COMPARE_OP_NEVER,
		.maxLod = mipped ? VK_LOD_CLAMP_NONE : 0.25f, // (0.25: level 0 alone, as the specification says it for GL's filters without mips)
		.borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK,
	};
	VkSampler out = VK_NULL_HANDLE;
	anisotropy = q_min (anisotropy, vk_limits.maxSamplerAnisotropy);
	info.anisotropyEnable = anisotropy > 1.f;
	info.maxAnisotropy = info.anisotropyEnable ? anisotropy : 1.f;
	vk_must (vkCreateSampler (vk.device, &info, NULL, &out), "vkCreateSampler");
	vk_name (VK_OBJECT_TYPE_SAMPLER, (uint64_t) out, va ("sampler %x", s));
	return out;
}

void vk_tex_info (qvk_tex t, VkDescriptorImageInfo *out)
{
	const uint32_t place = t & PLACE_MASK;
	*out = places[place < nextplace ? place : 0];
	out->sampler = samplers[t >> PLACE_BITS < (uint32_t) numsamplers ? t >> PLACE_BITS : 0];
}

static void SetSampler (int place)
{
	const VkDescriptorImageInfo info = {.sampler = samplers[place]};
	const VkWriteDescriptorSet	write = {.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
										 .dstSet = vk_table,
										 .dstBinding = 1,
										 .dstArrayElement = (uint32_t) place,
										 .descriptorCount = 1,
										 .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER,
										 .pImageInfo = &info};
	vkUpdateDescriptorSets (vk.device, 1, &write, 0, NULL);
}

static qvk_tex SamplerPlace (qvk_sampler s)
{
	int i;
	for (i = 0; i < numsamplers; i++)
		if (samplerkeys[i] == s)
			return (qvk_tex) i << PLACE_BITS;
	if (i == QVK_TABLE_SAMPLERS)
	{
		vk_error ("sampler %x: there are %d different ones already", s, QVK_TABLE_SAMPLERS);
		return 0;
	}
	samplerkeys[i] = s;
	samplers[i] = MakeSampler (s);
	numsamplers++;
	SetSampler (i);
	return (qvk_tex) i << PLACE_BITS;
}

void qvk_sampler_settings (int filtermode, float anisotropy, float worldbias, float canvasbias)
{
	wanted = (settings_t) {filtermode, anisotropy, worldbias, canvasbias};
}

void vk_sampler_settings_now (int *filtermode, float *anisotropy, float *worldbias, float *canvasbias)
{
	*filtermode = settings.filtermode;
	*anisotropy = settings.anisotropy;
	*worldbias = settings.worldbias;
	*canvasbias = settings.canvasbias;
}

void vk_images_frame (void)
{
	int i;
	if (!memcmp (&wanted, &settings, sizeof (settings)))
		return;
	settings = wanted;
	vk_wait_for (vk_submitted ()); // frames that run use these places: a setting changed in a menu may cost that
	for (i = 0; i < numsamplers; i++)
		if (samplerkeys[i] & (QVK_BY_MODE | QVK_TUNED | QVK_CANVAS_BIAS))
		{
			vkDestroySampler (vk.device, samplers[i], NULL);
			samplers[i] = MakeSampler (samplerkeys[i]);
			SetSampler (i);
		}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Views.

static bool SameView (const qvk_view_of *a, const qvk_view_of *b)
{
	return a->level == b->level && a->levels == b->levels && a->layer == b->layer && a->layers == b->layers && a->as == b->as && a->aspect == b->aspect;
}

static const VkImageViewType viewtypes[] = {VK_IMAGE_VIEW_TYPE_2D, VK_IMAGE_VIEW_TYPE_2D_ARRAY, VK_IMAGE_VIEW_TYPE_CUBE, VK_IMAGE_VIEW_TYPE_3D};

static part_t *Part (image_t *img, const qvk_view_of *of, bool attachment)
{
	const qvk_image_desc		*d = &img->s.desc;
	const format_t				*f = &formats[d->format];
	const bool					 slices = d->kind == QVK_3D && attachment;
	qvk_view_of					 v = of ? *of : (qvk_view_of) {.levels = attachment};
	const int					 layers = slices ? q_max (d->depth >> CLAMP (0, v.level, 31), 1) : vk_image_layers (d);
	VkImageViewUsageCreateInfo	 usage = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_USAGE_CREATE_INFO};
	VkImageViewCreateInfo		 info = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, .image = img->s.image};
	const bool					 one = v.layers == 1; // one named layer is a 2D image, all of them are what the image is
	part_t						*p;
	int							 i;

	if (v.level < 0 || v.level >= d->levels || v.layer < 0 || v.layer >= layers || v.levels < 0 || v.layers < 0 ||
		v.levels > d->levels - v.level || v.layers > layers - v.layer)
	{
		vk_error ("\"%s\" has no part of levels %d+%d, layers %d+%d", img->s.name, v.level, v.levels, v.layer, v.layers);
		return NULL;
	}
	v.levels = v.levels > 0 ? v.levels : attachment ? 1 : d->levels - v.level;
	for (i = 0; i < img->numparts; i++)
		if (img->parts[i].attachment == attachment && SameView (&img->parts[i].of, &v))
			return &img->parts[i];

	info.format = v.as ? vk_format (v.as) : img->viewformat;
	if (info.format != img->s.format && img->s.ours && !(d->format == QVK_RGBA8_SRGB && v.as == QVK_RGBA8))
	{
		vk_error ("\"%s\" can't be seen in another format: only an sRGB one as plain", img->s.name);
		return NULL;
	}
	info.subresourceRange.baseMipLevel = (uint32_t) v.level;
	info.subresourceRange.levelCount = (uint32_t) v.levels;
	info.subresourceRange.baseArrayLayer = (uint32_t) v.layer;
	info.subresourceRange.layerCount = (uint32_t) (v.layers ? v.layers : layers - v.layer);
	info.subresourceRange.aspectMask = !f->depth						? VK_IMAGE_ASPECT_COLOR_BIT
									   : attachment						? Aspects (img)
									   : v.aspect == QVK_ASPECT_STENCIL ? VK_IMAGE_ASPECT_STENCIL_BIT
																		: VK_IMAGE_ASPECT_DEPTH_BIT;
	if (d->kind == QVK_3D && !attachment)
	{
		if (v.layer || v.layers)
		{
			vk_error ("\"%s\": a slice of a 3D image can't be sampled alone", img->s.name);
			return NULL;
		}
		info.viewType = VK_IMAGE_VIEW_TYPE_3D;
	}
	else if (one || (attachment && d->kind == QVK_2D))
		info.viewType = VK_IMAGE_VIEW_TYPE_2D;
	else if (attachment || (d->kind == QVK_CUBE && info.subresourceRange.layerCount != 6))
		info.viewType = VK_IMAGE_VIEW_TYPE_2D_ARRAY;
	else
		info.viewType = viewtypes[d->kind];
	if (info.format != img->s.format && img->s.ours)
	{ // (sRGB can't be stored to, so the plain view of such an image isn't either)
		usage.usage = (d->use & QVK_TILE ? 0 : VK_IMAGE_USAGE_SAMPLED_BIT) | (d->use & QVK_DRAWN ? VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT : 0) |
					  (d->use & QVK_TILE_READ ? VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT : 0);
		info.pNext = &usage;
	}
	if (img->numparts == img->maxparts)
	{
		img->maxparts = q_max (1, img->numparts * 2);
		img->parts = (part_t *) realloc (img->parts, img->maxparts * sizeof (*img->parts));
		if (!img->parts)
			Sys_Error ("vk: out of memory");
	}
	p = &img->parts[img->numparts];
	p->of = v;
	p->attachment = attachment;
	p->place = NO_PLACE;
	vk_must (vkCreateImageView (vk.device, &info, NULL, &p->view), "vkCreateImageView");
	vk_name (VK_OBJECT_TYPE_IMAGE_VIEW, (uint64_t) p->view, img->s.name);
	img->numparts++;
	return p;
}

VkImageView vk_image_view (qvk_image i, const qvk_view_of *v, bool attachment)
{
	image_t *img = Slot (i, "a view");
	part_t	*p = img ? Part (img, v, attachment) : NULL;
	return p ? p->view : VK_NULL_HANDLE;
}

VkImage qvk_native_image (qvk_image i, VkFormat *format)
{
	image_t *img = Slot (i, "qvk_native_image");
	if (!img)
		return VK_NULL_HANDLE;
	*format = img->viewformat;
	return img->s.image;
}

VkImageView qvk_native_view (qvk_image i, const qvk_view_of *v) { return vk_image_view (i, v, false); }

static void PlaceShows (uint32_t place, qvk_image i, const qvk_view_of *of)
{
	if (place >= maxplaceof)
	{
		maxplaceof = q_max (maxplaceof * 2, q_max (place + 1, 1024u));
		placeof = realloc (placeof, maxplaceof * sizeof (*placeof));
		if (!placeof)
			Sys_Error ("vk: out of memory");
	}
	placeof[place].image = i;
	placeof[place].of = *of;
}

static uint32_t PartPlace (image_t *img, part_t *p, qvk_image i)
{
	if (p->place == NO_PLACE)
	{
		p->place = NewPlace ();
		SetPlace (p->place, p->view, img->s.home);
		PlaceShows (p->place, i, &p->of);
	}
	return p->place;
}

bool vk_place_at (uint32_t place, qvk_image *i, qvk_view_of *v)
{
	if (place >= q_min (nextplace, maxplaceof))
		return false;
	*i = placeof[place].image;
	*v = placeof[place].of;
	return true;
}

void vk_places_from (uint32_t first) { nextplace = q_max (nextplace, first); }

void vk_place_show (uint32_t place, qvk_image i, const qvk_view_of *v)
{
	image_t *img = Slot (i, "vk_place_show");
	part_t	*p = img ? Part (img, v, false) : NULL;
	if (!p || place >= vk_tablemax)
		return;
	vk_places_from (place + 1);
	PlaceShows (place, i, &p->of);
	SetPlace (place, p->view, img->s.home);
}

int			vk_samplers (void) { return numsamplers; }
qvk_sampler vk_sampler_at (uint32_t place) { return place < (uint32_t) numsamplers ? samplerkeys[place] : 0; }
bool		vk_image_alive (qvk_image i) { return vk_slot_of (&images, i.id) != NULL; }

vk_image_slot *vk_image_each (uint32_t *at, qvk_image *i)
{
	image_t *img = (image_t *) vk_slot_each (&images, at, &i->id);
	return img ? &img->s : NULL;
}

static bool Sampled (const image_t *img)
{
	if (img->s.ours && !(img->s.desc.use & QVK_TILE))
		return true;
	vk_error ("\"%s\" can't be sampled: %s", img->s.name, img->s.ours ? "it lives in the tile (QVK_TILE_READ)" : "it is a runtime's");
	return false;
}

qvk_tex qvk_sample (qvk_image i, qvk_sampler s)
{
	image_t *img = i.id ? Slot (i, "qvk_sample") : NULL;
	if (!img || !Sampled (img))
		return SamplerPlace (s); // (place 0: the 2D dummy)
	img->s.usedframe = qvk_frame_number ();
	return img->s.whole | SamplerPlace (s);
}

qvk_tex qvk_sample_part (qvk_image i, qvk_sampler s, const qvk_view_of *v)
{
	image_t *img = i.id ? Slot (i, "qvk_sample_part") : NULL;
	part_t	*p = img && Sampled (img) ? Part (img, v, false) : NULL;
	if (!p)
		return SamplerPlace (s);
	img->s.usedframe = qvk_frame_number ();
	return PartPlace (img, p, i) | SamplerPlace (s);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Writing, in the uploads stream.

static void Touch (image_t *img, uint32_t id)
{
	if (img->touched)
		return;
	if (numtouched == maxtouched)
	{
		maxtouched = q_max (maxtouched * 2, 256);
		touched = (uint32_t *) realloc (touched, maxtouched * sizeof (*touched));
		if (!touched)
			Sys_Error ("vk: out of memory");
	}
	touched[numtouched++] = id;
	img->touched = numtouched;
}

static VkImageMemoryBarrier2 GoHome (image_t *img)
{
	const VkImageLayout from = img->writing ? VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL : VK_IMAGE_LAYOUT_UNDEFINED;
	img->touched = 0;
	img->fresh = img->writing = false;
	return Move (img, from, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, from ? VK_ACCESS_2_TRANSFER_WRITE_BIT : 0, img->s.home, img->s.readers, HomeAccess (img));
}

void vk_images_settle (VkCommandBuffer cb, const VkMemoryBarrier2 *others)
{
	VkImageMemoryBarrier2 list[64];
	VkDependencyInfo	  d = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = others, .pImageMemoryBarriers = list};
	uint32_t			  count = 0;
	int					  i;
	for (i = 0; i < numtouched; i++)
	{
		list[count++] = GoHome ((image_t *) vk_slot_of (&images, touched[i]));
		if (count == countof (list))
		{
			Barriers (cb, list, count);
			count = 0;
		}
	}
	d.imageMemoryBarrierCount = count;
	vkCmdPipelineBarrier2 (cb, &d);
	numtouched = 0;
}

static bool Apart (const region_t *a, const region_t *b)
{
	return (a->level >= 0 && b->level >= 0 && a->level != b->level) || (a->layer >= 0 && b->layer >= 0 && a->layer != b->layer) || a->r.x >= b->r.x + b->r.w ||
		   b->r.x >= a->r.x + a->r.w || a->r.y >= b->r.y + b->r.h || b->r.y >= a->r.y + a->r.h;
}

// Before a copy or a clear goes there: in TRANSFER_DST, after its readers of earlier frames and after what this round wrote to the same texels.
static void BeforeWrite (image_t *img, uint32_t id, region_t where)
{
	int i;
	if (!img->writing)
	{
		const VkImageMemoryBarrier2 b =
			Move (img, img->fresh ? VK_IMAGE_LAYOUT_UNDEFINED : img->s.home, img->fresh ? VK_PIPELINE_STAGE_2_NONE : img->s.readers, 0,
				  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
		vk_uploads_move (&b);
		Touch (img, id);
		img->writing = true;
		img->fresh = false;
		img->numwrote = 0;
	}
	if (img->epoch != vk_uploads_epoch ())
		img->numwrote = 0;
	if (wroteepoch != vk_uploads_epoch ())
		numwrote = 0;
	for (i = img->numwrote ? img->lastwrote : -1; i >= 0 && Apart (&wrote[i].where, &where); i = wrote[i].before)
		;
	if (i >= 0 || img->numwrote == MOST_WROTE || numwrote == (int) countof (wrote))
	{
		vk_uploads_again ();
		img->numwrote = numwrote = 0;
	}
	img->epoch = wroteepoch = vk_uploads_epoch ();
	wrote[numwrote] = (wrote_t) {where, img->numwrote++ ? img->lastwrote : -1};
	img->lastwrote = numwrote++;
	img->s.lost = false;
}

static bool Writable (const image_t *img, const char *what)
{
	const char *why = !img->s.ours ? "it is a runtime's, whose rows are the other way up" : img->s.desc.use & QVK_TILE ? "it lives in the tile" : NULL;
	if (why)
		vk_error ("%s: \"%s\" can't be written: %s", what, img->s.name, why);
	return !why;
}

void qvk_image_write (qvk_image i, int level, int layer, qvk_rect r, const void *rows, int rowbytes)
{
	image_t				 *img = Slot (i, "qvk_image_write");
	const qvk_image_desc *d;
	int					  w, h, depth, layers, y, most;
	uint32_t			  tight;
	if (!img || !Writable (img, "qvk_image_write"))
		return;
	d = &img->s.desc;
	vk_image_level_size (d, level, &w, &h, &depth);
	layers = d->kind == QVK_3D ? depth : vk_image_layers (d);
	if (!rows || level < 0 || level >= d->levels || layer < 0 || layer >= layers || r.x < 0 || r.y < 0 || r.w < 1 || r.h < 1 || r.w > w - r.x || r.h > h - r.y)
	{
		vk_error ("qvk_image_write: \"%s\" has no part %d %d %dx%d at level %d, layer %d", img->s.name, r.x, r.y, r.w, r.h, level, layer);
		return;
	}
	if (formats[d->format].depth || d->samples > 1)
	{
		vk_error ("qvk_image_write: \"%s\" has %s", img->s.name, d->samples > 1 ? "several samples" : "depth");
		return;
	}
	vk_check_image (NULL, i, level, layer, &r, VK_WRITES, "qvk_image_write");
	tight = vk_texel_bytes (d->format) * (uint32_t) r.w;
	rowbytes = rowbytes ? rowbytes : (int) tight;
	most = (int) q_max (PIECE_BYTES / tight, 1u);
	for (y = 0; y < r.h; y += most)
	{
		const int				 n = q_min (r.h - y, most);
		const qvk_range			 from = vk_staging (tight * (uint32_t) n); // (may flush the round: before the barriers)
		byte					*to = (byte *) qvk_ptr (from);
		const region_t			 where = {level, layer, {r.x, r.y + y, r.w, n}};
		VkBufferImageCopy2		 part = {.sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2};
		VkBuffer				 source;
		int						 k;
		if (rowbytes == (int) tight)
			memcpy (to, (const byte *) rows + (size_t) y * tight, (size_t) n * tight);
		else
			for (k = 0; k < n; k++)
				memcpy (to + (size_t) k * tight, (const byte *) rows + (ptrdiff_t) (y + k) * rowbytes, tight);
		source = vk_buffer (from, &part.bufferOffset);
		part.imageSubresource = (VkImageSubresourceLayers) {VK_IMAGE_ASPECT_COLOR_BIT, (uint32_t) level, d->kind == QVK_3D ? 0 : (uint32_t) layer, 1};
		part.imageOffset = (VkOffset3D) {r.x, r.y + y, d->kind == QVK_3D ? layer : 0};
		part.imageExtent = (VkExtent3D) {(uint32_t) r.w, (uint32_t) n, 1};
		BeforeWrite (img, i.id, where);
		vk_uploads_to_image (img->s.image, source, &part);
	}
}

static void Clear (image_t *img, uint32_t id, const float rgba[4], uint32_t stencil)
{
	const region_t				  all = {-1, -1, {0, 0, INT_MAX, INT_MAX}};
	VkCommandBuffer				  cb;
	const VkImageSubresourceRange range = {Aspects (img), 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
	const format_t				 *f = &formats[img->s.desc.format];
	VkClearColorValue			  c;
	int							  k;
	BeforeWrite (img, id, all);
	cb = vk_uploads ();
	if (f->depth)
	{
		const VkClearDepthStencilValue v = {rgba[0], stencil};
		vkCmdClearDepthStencilImage (cb, img->s.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &v, 1, &range);
		return;
	}
	for (k = 0; k < 4; k++)
		if (f->texel == AS_UINT8 || f->texel == AS_UINT32)
		{
			const uint32_t limit = f->texel == AS_UINT8 ? UINT8_MAX : UINT32_MAX;
			c.uint32[k] = !(rgba[k] > 0.f) ? 0u : rgba[k] >= (float) limit ? limit : (uint32_t) rgba[k];
		}
		else if (f->texel == AS_INT16)
			c.int32[k] = isnan (rgba[k]) ? 0 : (int32_t) CLAMP ((float) INT16_MIN, rgba[k], (float) INT16_MAX);
		else
			c.float32[k] = rgba[k];
	vkCmdClearColorImage (cb, img->s.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &c, 1, &range);
}

void qvk_image_clear (qvk_image i, const float rgba[4])
{
	image_t *img = Slot (i, "qvk_image_clear");
	if (!img || !Writable (img, "qvk_image_clear"))
		return;
	vk_check_image (NULL, i, -1, -1, NULL, VK_CLEARS, "qvk_image_clear");
	Clear (img, i.id, rgba, 0);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Making and unmaking.

static void Refuse (const image_t *img, const char *why)
{
	const qvk_image_desc *d = &img->s.desc;
	Sys_Error ("Image \"%s\" (format %d, kind %d, %dx%dx%d, %d layers, %d levels, %d samples, use %x): %s", img->s.name, d->format, d->kind, d->width, d->height,
			   d->depth, d->layers, d->levels, d->samples, d->use, why);
}

static image_t *NewSlot (const qvk_image_desc *want, qvk_image *out)
{
	qvk_image_desc d = WholeDesc (want); // copied first, and its name: they may be a destroyed image's, whose slot this one gets
	char		   name[sizeof (((image_t *) 0)->s.name)];
	image_t		  *img;
	q_strlcpy (name, want->name ? want->name : "?", sizeof (name));
	img = (image_t *) vk_slot_new (&images, &out->id);
	memcpy (img->s.name, name, sizeof (name));
	d.name = img->s.name;
	img->s.desc = d;
	return img;
}

static const float loud[4] = {1.f, 0.f, 1.f, 1.f}; // what a new image holds in a developer build

qvk_image qvk_image_create (const qvk_image_desc *want)
{
	qvk_image			out;
	image_t			   *img;
	qvk_image_desc	   *d;
	const format_t	   *f;
	const bool			tile = want->use & QVK_TILE;
	VkImageCreateInfo	info = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .tiling = VK_IMAGE_TILING_OPTIMAL};
	VkBindImageMemoryInfo		   bind = {.sType = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO};

	img = NewSlot (want, &out);
	d = &img->s.desc;
	f = &formats[d->format];
	img->s.ours = true;
	img->s.madeframe = qvk_frame_number ();
	img->s.format = img->viewformat = vk_format (d->format);
	img->s.home = tile ? VK_IMAGE_LAYOUT_UNDEFINED : d->use & QVK_STORED ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL;
	img->s.readers = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT |
					 (d->use & QVK_IN_VERTEX ? VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT : 0);
	img->now = img->s.home;

	info.imageType = d->kind == QVK_3D ? VK_IMAGE_TYPE_3D : VK_IMAGE_TYPE_2D;
	info.format = img->s.format;
	info.extent = (VkExtent3D) {(uint32_t) d->width, (uint32_t) d->height, (uint32_t) d->depth};
	info.mipLevels = (uint32_t) d->levels;
	info.arrayLayers = (uint32_t) vk_image_layers (d);
	info.samples = (VkSampleCountFlagBits) d->samples;
	info.flags = (d->kind == QVK_CUBE ? VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT : 0) |
				 (d->kind == QVK_3D && (d->use & QVK_DRAWN) ? VK_IMAGE_CREATE_2D_ARRAY_COMPATIBLE_BIT : 0) |
				 (d->format == QVK_RGBA8_SRGB ? VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT : 0);
	info.usage = (d->use & QVK_DRAWN ? (f->depth ? VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT : VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) : 0) |
				 (d->use & QVK_TILE_READ ? VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT : 0);
	if (d->use & QVK_RATE && vk_caps.foveation)
		info.usage |= vk_caps.rate_image ? VK_IMAGE_USAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR : VK_IMAGE_USAGE_FRAGMENT_DENSITY_MAP_BIT_EXT;
	if (tile)
		info.usage |= VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT;
	else
		info.usage |= VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
					  (d->use & QVK_STORED ? VK_IMAGE_USAGE_STORAGE_BIT : 0);
	if (!f->bytes || (tile && (!(d->use & QVK_DRAWN) || (d->use & QVK_STORED))))
		Refuse (img, "such an image makes no sense");
	if (VK_DEVELOPER && !vk_format_fits (info.format, info.imageType, info.usage, info.flags, d->samples))
		Refuse (img, "this graphics driver has no such image");
	vk_must (vkCreateImage (vk.device, &info, NULL, &img->s.image), "vkCreateImage");
	bind.image = img->s.image;
	if (!vk_alloc_resource (VK_NULL_HANDLE, img->s.image, tile ? VKM_TILE : VKM_GPU, img->s.name, &img->s.mem))
		Refuse (img, "out of video memory");
	bind.memory = img->s.mem.memory;
	bind.memoryOffset = img->s.mem.ofs;
	vk_must (vkBindImageMemory2 (vk.device, 1, &bind), "vkBindImageMemory2");
	vk_name (VK_OBJECT_TYPE_IMAGE, (uint64_t) img->s.image, img->s.name);
	if (tile)
		return out;
	img->fresh = true;
	Touch (img, out.id);
	vk_uploads_epoch (); // (the round isn't empty: it takes the image home)
	img->s.whole = PartPlace (img, Part (img, NULL, false), out);
	if (VK_DEVELOPER)
		Clear (img, out.id, loud, 0xCD);
	return out;
}

bool qvk_image_ensure (qvk_image *i, const qvk_image_desc *d)
{
	if (i->id)
	{
		const image_t		*img = Slot (*i, "qvk_image_ensure");
		const qvk_image_desc want = WholeDesc (d);
		const qvk_image_desc *is = img ? &img->s.desc : NULL;
		if (is && is->format == want.format && is->kind == want.kind && is->width == want.width && is->height == want.height && is->depth == want.depth &&
			is->layers == want.layers && is->levels == want.levels && is->samples == want.samples && is->use == want.use)
			return false;
		qvk_image_destroy (i);
	}
	*i = qvk_image_create (d);
	return true;
}

typedef struct {
	VkImage	  image; // 0: a runtime's
	vk_memory mem;
	part_t	 *parts;
	int		  numparts;
} grave_t;

static void Unmake (grave_t *g)
{
	int k;
	for (k = 0; k < g->numparts; k++)
	{
		if (g->parts[k].place != NO_PLACE)
			FreePlace (g->parts[k].place);
		vk_view_gone (g->parts[k].view);
		vkDestroyImageView (vk.device, g->parts[k].view, NULL);
	}
	if (g->image)
		vkDestroyImage (vk.device, g->image, NULL);
	vk_free (&g->mem);
	free (g->parts);
}

static void Bury (uint64_t a, uint64_t b)
{
	grave_t *g = (grave_t *) (uintptr_t) a;
	(void) b;
	Unmake (g);
	free (g);
}

static void Destroy (qvk_image *i, bool ours, const char *what)
{
	image_t *img = i->id ? Slot (*i, what) : NULL;
	grave_t *g;
	if (img && vk_recording)
		vk_record_gone (*i);
	if (img && img->s.ours != ours)
		vk_error ("%s: \"%s\" is %s", what, img->s.name, ours ? "a runtime's: qvk_image_unwrap" : "ours: qvk_image_destroy");
	else if (img)
	{
		if (img->touched)
		{ // what this round recorded may still draw with it, at home
			const int					at = img->touched - 1;
			const VkImageMemoryBarrier2 b = GoHome (img);
			Barriers (vk_uploads (), &b, 1);
			touched[at] = touched[--numtouched];
			if (at < numtouched)
				((image_t *) vk_slot_of (&images, touched[at]))->touched = at + 1;
		}
		g = (grave_t *) malloc (sizeof (*g));
		if (!g)
			Sys_Error ("%s: out of memory", what);
		*g = (grave_t) {ours ? img->s.image : VK_NULL_HANDLE, img->s.mem, img->parts, img->numparts};
		vk_defer (Bury, (uint64_t) (uintptr_t) g, 0);
		vk_slot_free (&images, i->id);
	}
	i->id = 0;
}

void qvk_image_destroy (qvk_image *i) { Destroy (i, true, "qvk_image_destroy"); }
void qvk_image_unwrap (qvk_image *i) { Destroy (i, false, "qvk_image_unwrap"); }

qvk_image qvk_image_wrap (VkImage image, const qvk_image_desc *d, VkFormat create, VkImageLayout outside)
{
	qvk_image out;
	image_t	 *img = NewSlot (d, &out);
	img->s.madeframe = qvk_frame_number ();
	img->s.image = image;
	img->s.format = create;
	img->viewformat = vk_format (d->format);
	img->s.home = img->now = outside;
	img->s.readers = outside == VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT ? VK_PIPELINE_STAGE_2_FRAGMENT_DENSITY_PROCESS_BIT_EXT :
                      outside == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL ? VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT :
                      VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
	vk_name (VK_OBJECT_TYPE_IMAGE, (uint64_t) image, img->s.name);
	return out;
}

static const qvk_image_desc nodesc = {.name = "none", .format = QVK_RGBA8, .width = 1, .height = 1, .depth = 1, .layers = 1, .levels = 1, .samples = 1};

const qvk_image_desc *qvk_image_info (qvk_image i)
{
	const image_t			   *img = i.id ? Slot (i, "qvk_image_info") : NULL;
	return img ? &img->s.desc : &nodesc;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Away from home and back, in a stream: for copies, blits, a vendor's commands.

void vk_image_to (qvk_cmd *c, qvk_image i, VkImageLayout layout, VkPipelineStageFlags2 stage, VkAccessFlags2 access)
{
	const VkAccessFlags2 writes = VK_ACCESS_2_MEMORY_WRITE_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT | VK_ACCESS_2_SHADER_WRITE_BIT | VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT |
								  VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
	image_t				 *img = Slot (i, "a copy");
	VkImageMemoryBarrier2 b;
	if (!img)
		return;
	vk_stream_begin (c); // (a read or a submit since the caller got it took its command buffer)
	vk_settle (c);		 // what was stored there before
	b = Move (img, img->now, img->nowstages ? img->nowstages : img->s.readers, img->nowwrote, layout, stage, access);
	Barriers (c->cb, &b, 1);
	img->now = layout;
	img->nowstages = stage;
	img->nowwrote = access & writes;
	img->s.usedframe = qvk_frame_number ();
	if (img->nowwrote)
		img->s.lost = false;
}

void vk_image_home (qvk_cmd *c, qvk_image i, VkPipelineStageFlags2 stage, VkAccessFlags2 wrote)
{
	image_t				 *img = Slot (i, "a copy's end");
	VkImageMemoryBarrier2 b;
	if (!img)
		return;
	b = Move (img, img->now, stage, wrote, img->s.home, img->s.readers, HomeAccess (img));
	Barriers (c->cb, &b, 1);
	img->now = img->s.home;
	img->nowstages = 0;
	img->nowwrote = 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

qvk_tex vk_dummy (qvk_kind kind, int number, bool ms, bool shadow)
{
	return ms ? msdummytex[kind == QVK_2D_ARRAY][number] : shadow ? shadowdummytex[kind == QVK_3D ? QVK_2D : kind] : dummytex[kind][number];
}

qvk_tex qvk_black (qvk_kind k) { return dummytex[k][VK_NUMBER_FLOAT]; }

static qvk_image Dummy (const char *name, qvk_format f, qvk_kind kind, int samples, float alpha, qvk_tex *tex, qvk_sampler s)
{
	const qvk_image_desc d = {.name = name, .format = f, .kind = kind, .samples = samples, .use = QVK_IN_VERTEX};
	const float			 rgba[4] = {0.f, 0.f, 0.f, alpha};
	const qvk_image		 i = qvk_image_create (&d);
	qvk_image_clear (i, rgba);
	*tex = qvk_sample (i, s);
	return i;
}

static void MakeTable (void)
{
	const VkShaderStageFlags		   stages = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT | VK_SHADER_STAGE_COMPUTE_BIT;
	const VkDescriptorSetLayoutBinding bindings[2] = {
		{0, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, vk_tablemax, stages, NULL},
		{1, VK_DESCRIPTOR_TYPE_SAMPLER, QVK_TABLE_SAMPLERS, stages, NULL},
	};
	const VkDescriptorBindingFlags all =
		VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT | VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT | VK_DESCRIPTOR_BINDING_UPDATE_UNUSED_WHILE_PENDING_BIT;
	const VkDescriptorBindingFlags					  flags[2] = {all, all};
	const VkDescriptorSetLayoutBindingFlagsCreateInfo flagsinfo = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO, .bindingCount = 2, .pBindingFlags = flags};
	const VkDescriptorSetLayoutCreateInfo layout = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
													.pNext = &flagsinfo,
													.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT,
													.bindingCount = 2,
													.pBindings = bindings};
	const VkDescriptorPoolSize			  sizes[2] = {{VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, vk_tablemax}, {VK_DESCRIPTOR_TYPE_SAMPLER, QVK_TABLE_SAMPLERS}};
	const VkDescriptorPoolCreateInfo	  pool = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
												  .flags = VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT,
												  .maxSets = 1,
												  .poolSizeCount = 2,
												  .pPoolSizes = sizes};
	VkDescriptorSetAllocateInfo			  set = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, .descriptorSetCount = 1, .pSetLayouts = &vk_table_layout};
	vk_must (vkCreateDescriptorSetLayout (vk.device, &layout, NULL, &vk_table_layout), "the texture table's layout");
	vk_must (vkCreateDescriptorPool (vk.device, &pool, NULL, &tablepool), "the texture table's pool");
	set.descriptorPool = tablepool;
	vk_must (vkAllocateDescriptorSets (vk.device, &set, &vk_table), "the texture table");
	vk_name (VK_OBJECT_TYPE_DESCRIPTOR_SET, (uint64_t) vk_table, "the texture table");
	places = (VkDescriptorImageInfo *) calloc (vk_tablemax, sizeof (*places));
	if (!places)
		Sys_Error ("vk: out of memory");
}

static const qvk_format dummyformats[3] = {QVK_RGBA8, QVK_RGBA16I, QVK_RGBA32UI}; // by VK_NUMBER_*

void vk_images_open (void)
{
	const VkImageUsageFlags	 use = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
	const VkSampleCountFlags whole = vk_limits.sampledImageIntegerSampleCounts;
	int						 k, n;
	// AMD has no D24_S8: 32 bits of depth stand for it.
	d24s8 = vk_format_fits (VK_FORMAT_D24_UNORM_S8_UINT, VK_IMAGE_TYPE_2D, use, 0, 1) ? VK_FORMAT_D24_UNORM_S8_UINT : VK_FORMAT_D32_SFLOAT_S8_UINT;
	settings = wanted;
	MakeTable ();
	SamplerPlace (QVK_NEAREST); // place 0, as image place 0 is the 2D dummy: a zeroed field samples black
	for (n = 0; n < 3; n++)
		for (k = 0; k < 4; k++)
			dummies[k][n] = Dummy ("empty", dummyformats[n], (qvk_kind) k, 1, 1.f, &dummytex[k][n], QVK_NEAREST);
	for (n = 0; n < 3; n++) // (integers of several samples: not everywhere)
		if (!n || (whole & 4 && vk_format_fits (vk_format (dummyformats[n]), VK_IMAGE_TYPE_2D, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT, 0, 4)))
			for (k = 0; k < 2; k++)
				msdummies[k][n] = Dummy ("empty, 4 samples", dummyformats[n], k ? QVK_2D_ARRAY : QVK_2D, 4, 1.f, &msdummytex[k][n], QVK_NEAREST);
	for (k = 0; k < 3; k++) // compares GREATER_OR_EQUAL with 0: lit
		shadowdummies[k] = Dummy ("empty shadow map", QVK_D16, (qvk_kind) k, 1, 1.f, &shadowdummytex[k], QVK_SHADOW);
	vk_places_from (VK_FIRST_PLACE);
}

void vk_images_close (void)
{
	uint32_t i = 0, id;
	image_t *img;
	int		 k;
	vkDestroyDescriptorPool (vk.device, tablepool, NULL);
	vkDestroyDescriptorSetLayout (vk.device, vk_table_layout, NULL);
	tablepool = VK_NULL_HANDLE;
	vk_table_layout = VK_NULL_HANDLE;
	vk_table = VK_NULL_HANDLE; // (FreePlace: nothing to do any more, for those that are deferred as well)
	while ((img = (image_t *) vk_slot_each (&images, &i, &id)) != NULL)
	{
		grave_t g = {img->s.ours ? img->s.image : VK_NULL_HANDLE, img->s.mem, img->parts, img->numparts};
		Unmake (&g);
	}
	for (k = 0; k < numsamplers; k++)
		vkDestroySampler (vk.device, samplers[k], NULL);
	free (freeplaces);
	free (touched);
	free (placeof);
	placeof = NULL;
	maxplaceof = 0;
	free (places);
	freeplaces = touched = NULL;
	places = NULL;
	numfreeplaces = maxfreeplaces = nextplace = 0;
	numtouched = maxtouched = numsamplers = 0;
	memset (dummies, 0, sizeof (dummies));
	memset (msdummies, 0, sizeof (msdummies));
	memset (shadowdummies, 0, sizeof (shadowdummies));
	vk_slots_close (&images);
}

void qvk_memory_report (void (*line) (void *ctx, const char *name, qvk_image image, uint64_t bytes, uint32_t frame), void *ctx)
{
	uint32_t	   i = 0, id;
	const image_t *img;
	while ((img = (const image_t *) vk_slot_each (&images, &i, &id)) != NULL)
		line (ctx, img->s.name, (qvk_image) {id}, vk_memory_lazy (&img->s.mem) ? 0 : img->s.mem.size, (uint32_t) img->s.usedframe);
	vk_buffers_report (line, ctx);
}
