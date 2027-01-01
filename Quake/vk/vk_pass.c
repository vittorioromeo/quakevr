// Quake/vk/vk_pass.c -- passes and chains of steps: render pass objects and framebuffers (made once, found again), the barriers that
// take a pass's targets from home and back, viewports, clears, and what interrupts a pass: a read in the middle, an error's jump.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"

#define MOST_ATTACHMENTS 16
#define NONE			 -1
#define COLORS			 4

#define TESTS_Z	   (VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT)
#define DRAWS	   (VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT | TESTS_Z)
#define USES_COLOR (VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT)
#define USES_Z	   (VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT)
#define WRITES	   (VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT)

typedef struct {
	int32_t format, samples, load, store, stencilload, stencilstore, first, last; // the last two: layouts
} attachment_t;

typedef struct { // places in the list of attachments, or NONE
	int32_t	 color[COLORS], resolve[COLORS], depth, depthresolve, input[2]; // input: the colour, the depth
	int32_t	 colorlayout[COLORS], depthlayout, inputlayout[2];
	uint32_t kept; // that this step doesn't touch, and that a later one still needs
} refs_t;

typedef struct { // a render pass object is made of this and of nothing else
	int32_t		 count, steps, views, map, rate, texel[2];
	attachment_t att[MOST_ATTACHMENTS];
	refs_t		 step[4];
} recipe_t;

typedef struct {
	uint64_t	 hash;
	recipe_t	 recipe;
	VkRenderPass pass;
	uint32_t	 shape;
	char		 name[48]; // of the first pass that wanted it: the layer's messages have it
} object_t;

typedef struct {
	VkImageView	  views[MOST_ATTACHMENTS];
	uint32_t	  count, shape;
	int			  width, height;
	VkFramebuffer framebuffer;
} frame_t;

typedef struct { // an attachment of an open pass
	qvk_image			  image;
	int					  level, layer, firststep;
	bool				  depth, resolve, readonly, map, tile, lost;
	VkPipelineStageFlags2 stages;
	VkAccessFlags2		  access;
	VkImageLayout		  home;
	qvk_load			  load;
	float				  clear[4];
} use_t;

typedef struct {
	qvk_cmd		*c; // NULL: no pass is open
	recipe_t	 recipe;
	use_t		 uses[MOST_ATTACHMENTS];
	VkImageView	 views[MOST_ATTACHMENTS];
	VkFramebuffer framebuffer;
	const object_t *object;
	VkRect2D	 area;
	bool		 whole, broken, begun; // begun: its render pass is open
} open_t;

vk_stream_state vk_states[QVK_STREAMS];

static open_t	  opened[QVK_STREAMS];
static object_t **objects;
static int		  numobjects, maxobjects;
static vk_shape **shapes;
static int		  numshapes, maxshapes;
static frame_t	 *framebuffers;
static int		  numframebuffers, maxframebuffers;
static uint32_t	  texelmin[2], texelmax[2]; // of a shading rate image

uint64_t vk_hash (const void *data, size_t size) // of whole words
{
	const uint32_t *w = (const uint32_t *) data;
	uint64_t		h = 14695981039346656037ull;
	size_t			i;
	for (i = 0; i < size / 4; i++)
	{
		h = (h ^ w[i]) * 0x9E3779B97F4A7C15ull;
		h ^= h >> 32;
	}
	return h;
}

static void *Room (void *list, int count, int *most, size_t bytes)
{
	if (count < *most)
		return list;
	*most = q_max (*most * 2, 32);
	list = realloc (list, *most * bytes);
	if (!list)
		Sys_Error ("vk_pass: out of memory");
	return list;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Render pass objects. A pipeline fits every one of the same shape, so the dependencies between steps are the same for all of them.

static VkAttachmentReference2 Reference (int32_t at, int32_t layout, VkImageAspectFlags aspect)
{
	return (VkAttachmentReference2) {.sType = VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2,
									 .attachment = at == NONE ? VK_ATTACHMENT_UNUSED : (uint32_t) at,
									 .layout = at == NONE ? VK_IMAGE_LAYOUT_UNDEFINED : (VkImageLayout) layout,
									 .aspectMask = aspect};
}

static VkRenderPass MakeObject (const recipe_t *r)
{
	typedef struct {
		VkAttachmentReference2					color[COLORS], resolve[COLORS], depth, depthresolve, input[2], rate;
		VkSubpassDescriptionDepthStencilResolve depthmode;
		VkFragmentShadingRateAttachmentInfoKHR	rates;
		uint32_t								kept[MOST_ATTACHMENTS];
	} parts_t;
	parts_t					 parts[4];
	VkAttachmentDescription2 att[MOST_ATTACHMENTS];
	VkSubpassDescription2	 steps[4];
	VkSubpassDependency2	 waits[3];
	const uint32_t			 both = 3;
	VkRenderPass			 out = VK_NULL_HANDLE;
	int						 i, s, k;
	const VkRenderPassFragmentDensityMapCreateInfoEXT map = {.sType = VK_STRUCTURE_TYPE_RENDER_PASS_FRAGMENT_DENSITY_MAP_CREATE_INFO_EXT,
															 .fragmentDensityMapAttachment = {(uint32_t) r->map, VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT}};
	const VkRenderPassCreateInfo2					  info = {.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO_2,
															  .pNext = r->map != NONE ? &map : NULL,
															  .attachmentCount = (uint32_t) r->count,
															  .pAttachments = att,
															  .subpassCount = (uint32_t) r->steps,
															  .pSubpasses = steps,
															  .dependencyCount = (uint32_t) r->steps - 1,
															  .pDependencies = waits,
															  .correlatedViewMaskCount = r->views > 1,
															  .pCorrelatedViewMasks = &both};
	for (i = 0; i < r->count; i++)
		att[i] = (VkAttachmentDescription2) {.sType = VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2,
											 .format = (VkFormat) r->att[i].format,
											 .samples = (VkSampleCountFlagBits) r->att[i].samples,
											 .loadOp = (VkAttachmentLoadOp) r->att[i].load,
											 .storeOp = (VkAttachmentStoreOp) r->att[i].store,
											 .stencilLoadOp = (VkAttachmentLoadOp) r->att[i].stencilload,
											 .stencilStoreOp = (VkAttachmentStoreOp) r->att[i].stencilstore,
											 .initialLayout = (VkImageLayout) r->att[i].first,
											 .finalLayout = (VkImageLayout) r->att[i].last};
	for (s = 0; s < r->steps; s++)
	{
		const refs_t *f = &r->step[s];
		parts_t		 *p = &parts[s];
		uint32_t	  colors = 0, kept = 0;
		bool		  resolves = false;
		const void	 *next = NULL;
		for (k = 0; k < COLORS; k++)
		{
			p->color[k] = Reference (f->color[k], f->colorlayout[k], VK_IMAGE_ASPECT_COLOR_BIT);
			p->resolve[k] = Reference (f->resolve[k], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_ASPECT_COLOR_BIT);
			if (f->color[k] != NONE)
				colors = k + 1;
			resolves |= f->resolve[k] != NONE;
		}
		// (Both: the specification has the aspects read of input attachments alone, and NVIDIA's driver leaves the stencil out of a step that names the depth.)
		p->depth = Reference (f->depth, f->depthlayout, VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT);
		p->input[0] = Reference (f->input[0], f->inputlayout[0], VK_IMAGE_ASPECT_COLOR_BIT);
		p->input[1] = Reference (f->input[1], f->inputlayout[1], VK_IMAGE_ASPECT_DEPTH_BIT);
		for (i = 0; i < r->count; i++)
			if (f->kept >> i & 1)
				p->kept[kept++] = (uint32_t) i;
		if (f->depthresolve != NONE)
		{
			const VkFormat format = (VkFormat) r->att[f->depthresolve].format;
			const bool	   stencil = format != VK_FORMAT_D16_UNORM && format != VK_FORMAT_D32_SFLOAT;
			p->depthresolve = Reference (f->depthresolve, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT);
			p->depthmode = (VkSubpassDescriptionDepthStencilResolve) {.sType = VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_DEPTH_STENCIL_RESOLVE,
																	  .pNext = next,
																	  .depthResolveMode = VK_RESOLVE_MODE_SAMPLE_ZERO_BIT,
																	  .stencilResolveMode = stencil ? VK_RESOLVE_MODE_SAMPLE_ZERO_BIT : VK_RESOLVE_MODE_NONE,
																	  .pDepthStencilResolveAttachment = &p->depthresolve};
			next = &p->depthmode;
		}
		if (r->rate != NONE)
		{
			p->rate = Reference (r->rate, VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR, VK_IMAGE_ASPECT_COLOR_BIT);
			p->rates = (VkFragmentShadingRateAttachmentInfoKHR) {.sType = VK_STRUCTURE_TYPE_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR,
																 .pNext = next,
																 .pFragmentShadingRateAttachment = &p->rate,
																 .shadingRateAttachmentTexelSize = {(uint32_t) r->texel[0], (uint32_t) r->texel[1]}};
			next = &p->rates;
		}
		steps[s] = (VkSubpassDescription2) {.sType = VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_2,
											.pNext = next,
											.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
											.viewMask = r->views > 1 ? both : 0,
											.inputAttachmentCount = f->input[1] != NONE ? 2 : f->input[0] != NONE,
											.pInputAttachments = p->input,
											.colorAttachmentCount = colors,
											.pColorAttachments = p->color,
											.pResolveAttachments = resolves ? p->resolve : NULL,
											.pDepthStencilAttachment = f->depth != NONE ? &p->depth : NULL,
											.preserveAttachmentCount = kept,
											.pPreserveAttachments = p->kept};
		if (s)
			waits[s - 1] = (VkSubpassDependency2) {.sType = VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2,
												   .srcSubpass = (uint32_t) s - 1,
												   .dstSubpass = (uint32_t) s,
												   .srcStageMask = (VkPipelineStageFlags) DRAWS,
												   .dstStageMask = (VkPipelineStageFlags) DRAWS | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
												   .srcAccessMask = (VkAccessFlags) WRITES,
												   .dstAccessMask = (VkAccessFlags) (USES_COLOR | USES_Z) | VK_ACCESS_INPUT_ATTACHMENT_READ_BIT,
												   .dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT | (r->views > 1 ? VK_DEPENDENCY_VIEW_LOCAL_BIT : 0)};
		// The next step can write depth again after reading it as an input attachment.
		if (s && r->step[s - 1].input[1] != NONE && f->depth != NONE)
		{
			waits[s - 1].srcStageMask |= VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
			waits[s - 1].srcAccessMask |= VK_ACCESS_INPUT_ATTACHMENT_READ_BIT;
		}
	}
	vk_must (vkCreateRenderPass2 (vk.device, &info, NULL, &out), "vkCreateRenderPass2");
	return out;
}

const vk_shape *vk_shape_of (uint32_t signature) { return shapes[signature >> 2]; }

// A shading rate image's texel size, two powers of two: pipelines of passes that differ there can't be shared.
static uint8_t RateWord (const int32_t texel[2])
{
	int k, n, word = 0;
	for (k = 0; k < 2; k++)
	{
		for (n = 1; texel[k] >> n; n++)
			;
		word |= n << k * 4;
	}
	return (uint8_t) word;
}

static vk_shape *FindShape (const vk_shape *want, uint32_t *at)
{
	vk_shape *s;
	int		  i;
	for (i = 0; i < numshapes; i++)
		if (!memcmp (shapes[i]->step, want->step, sizeof (want->step)) && shapes[i]->steps == want->steps && shapes[i]->views == want->views &&
			shapes[i]->map == want->map && shapes[i]->rate == want->rate)
		{
			*at = (uint32_t) i;
			return shapes[i];
		}
	shapes = (vk_shape **) Room (shapes, numshapes, &maxshapes, sizeof (*shapes));
	s = (vk_shape *) calloc (1, sizeof (*s));
	if (!s)
		Sys_Error ("vk_pass: out of memory");
	*s = *want;
	s->renderpass = VK_NULL_HANDLE;
	shapes[numshapes] = s;
	*at = (uint32_t) numshapes++;
	return s;
}

static const object_t *FindObject (const recipe_t *r, const vk_shape *shape, const char *name)
{
	const uint64_t hash = vk_hash (r, sizeof (*r));
	object_t	  *o;
	vk_shape	  *s;
	int			   i;
	for (i = 0; i < numobjects; i++)
		if (objects[i]->hash == hash && !memcmp (&objects[i]->recipe, r, sizeof (*r)))
			return objects[i];
	objects = (object_t **) Room (objects, numobjects, &maxobjects, sizeof (*objects));
	o = (object_t *) calloc (1, sizeof (*o));
	if (!o)
		Sys_Error ("vk_pass: out of memory");
	objects[numobjects++] = o;
	o->hash = hash;
	o->recipe = *r;
	o->pass = MakeObject (r);
	q_strlcpy (o->name, name, sizeof (o->name));
	vk_name (VK_OBJECT_TYPE_RENDER_PASS, (uint64_t) o->pass, name);
	s = FindShape (shape, &o->shape);
	if (!s->renderpass)
		s->renderpass = o->pass;
	return o;
}

// For a pipeline that is made before its first pass: any object of the shape will do.
uint32_t vk_shape_find (const vk_shape *any)
{
	uint32_t	   at;
	const vk_shape *want, *shape;
	vk_shape	   own = *any;
	recipe_t	   r;
	int			   s, k, i;
	memset (&r, 0, sizeof (r));
	r.texel[0] = own.rate ? (int32_t) texelmax[0] : 0;
	r.texel[1] = own.rate ? (int32_t) texelmax[1] : 0;
	if (own.rate)
		own.rate = RateWord (r.texel);
	want = &own;
	shape = FindShape (want, &at);
	if (shape->renderpass)
		return at << 2;
	r.steps = want->steps;
	r.views = want->views;
	r.map = r.rate = NONE;
	for (s = 0; s < want->steps; s++)
	{
		const vk_stepshape *w = &want->step[s];
		refs_t			   *f = &r.step[s];
		memset (f, 0xFF, offsetof (refs_t, colorlayout)); // NONE
		for (k = 0; k <= COLORS; k++)
		{
			const bool		 depth = k == COLORS;
			const qvk_format format = depth ? w->depth : w->color[k];
			for (i = 0; format && i < 1 + (w->resolves >> (depth ? 7 : k) & 1); i++)
			{
				const int32_t layout = depth ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
				int32_t		 *to = depth ? (i ? &f->depthresolve : &f->depth) : (i ? &f->resolve[k] : &f->color[k]);
				if (r.count >= MOST_ATTACHMENTS - 2)
					return at << 2; // (the first pass of this shape brings its own)
				r.att[r.count] = (attachment_t) {vk_format (format),
												 i ? 1 : w->samples,
												 VK_ATTACHMENT_LOAD_OP_DONT_CARE,
												 VK_ATTACHMENT_STORE_OP_DONT_CARE,
												 VK_ATTACHMENT_LOAD_OP_DONT_CARE,
												 VK_ATTACHMENT_STORE_OP_DONT_CARE,
												 layout,
												 layout};
				*to = r.count++;
				if (!i && depth)
					f->depthlayout = layout;
				else if (!i)
					f->colorlayout[k] = layout;
			}
		}
		for (k = 0; k <= COLORS; k++)
			if (w->reads >> (k == COLORS ? 7 : k) & 1)
				for (i = s - 1; i >= 0; i--)
				{
					const int32_t from = k == COLORS ? r.step[i].depth : r.step[i].color[k];
					if (from == NONE)
						continue;
					f->input[k == COLORS] = from;
					f->inputlayout[k == COLORS] = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL;
					if (k < COLORS && w->reads & VK_READS_OWN)
					{
						f->color[k] = from;
						f->colorlayout[k] = f->inputlayout[0] = VK_IMAGE_LAYOUT_GENERAL;
					}
					r.att[from].last = f->inputlayout[k == COLORS];
					break;
				}
	}
	if (want->map)
	{
		const int32_t layout = VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT;
		r.map = r.count++;
		r.att[r.map] = (attachment_t) {VK_FORMAT_R8G8_UNORM, 1, VK_ATTACHMENT_LOAD_OP_LOAD, VK_ATTACHMENT_STORE_OP_DONT_CARE, VK_ATTACHMENT_LOAD_OP_DONT_CARE,
									   VK_ATTACHMENT_STORE_OP_DONT_CARE, layout, layout};
	}
	if (want->rate)
	{
		const int32_t layout = VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR;
		r.rate = r.count++;
		r.att[r.rate] = (attachment_t) {VK_FORMAT_R8_UINT, 1, VK_ATTACHMENT_LOAD_OP_LOAD, VK_ATTACHMENT_STORE_OP_NONE, VK_ATTACHMENT_LOAD_OP_DONT_CARE,
										VK_ATTACHMENT_STORE_OP_DONT_CARE, layout, layout};
	}
	FindObject (&r, want, "warm");
	return at << 2;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Framebuffers.

static VkFramebuffer FindFramebuffer (const open_t *o)
{
	const VkFramebufferCreateInfo info = {.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
										  .renderPass = o->object->pass,
										  .attachmentCount = (uint32_t) o->recipe.count,
										  .pAttachments = o->views,
										  .width = (uint32_t) vk_states[o->c->stream].width,
										  .height = (uint32_t) vk_states[o->c->stream].height,
										  .layers = 1};
	frame_t						 *f;
	int							  i;
	for (i = 0; i < numframebuffers; i++)
	{
		f = &framebuffers[i];
		if (f->shape == o->object->shape && f->count == info.attachmentCount && f->width == (int) info.width && f->height == (int) info.height &&
			!memcmp (f->views, o->views, f->count * sizeof (f->views[0])))
			return f->framebuffer;
	}
	framebuffers = (frame_t *) Room (framebuffers, numframebuffers, &maxframebuffers, sizeof (*framebuffers));
	f = &framebuffers[numframebuffers++];
	memset (f, 0, sizeof (*f));
	memcpy (f->views, o->views, sizeof (f->views));
	f->count = info.attachmentCount;
	f->shape = o->object->shape;
	f->width = (int) info.width;
	f->height = (int) info.height;
	vk_must (vkCreateFramebuffer (vk.device, &info, NULL, &f->framebuffer), "vkCreateFramebuffer");
	vk_name (VK_OBJECT_TYPE_FRAMEBUFFER, (uint64_t) f->framebuffer, o->c->chain[0].name);
	return f->framebuffer;
}

// The view is destroyed now, long after the last frame that drew with it.
void vk_view_gone (VkImageView view)
{
	int		 i;
	uint32_t k;
	for (i = 0; i < numframebuffers; i++)
		for (k = 0; k < framebuffers[i].count; k++)
			if (framebuffers[i].views[k] == view)
			{
				vkDestroyFramebuffer (vk.device, framebuffers[i].framebuffer, NULL);
				framebuffers[i--] = framebuffers[--numframebuffers];
				break;
			}
	vk_sets_forget ();
}

void vk_passes_open (void)
{
	if (vk_caps.rate_image)
	{
		VkPhysicalDeviceFragmentShadingRatePropertiesKHR rates = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_PROPERTIES_KHR};
		VkPhysicalDeviceProperties2						 p = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &rates};
		vkGetPhysicalDeviceProperties2 (vk.gpu, &p);
		texelmin[0] = rates.minFragmentShadingRateAttachmentTexelSize.width;
		texelmin[1] = rates.minFragmentShadingRateAttachmentTexelSize.height;
		texelmax[0] = rates.maxFragmentShadingRateAttachmentTexelSize.width;
		texelmax[1] = rates.maxFragmentShadingRateAttachmentTexelSize.height;
        vk_caps.rate_width = (int)texelmax[0];
        vk_caps.rate_height = (int)texelmax[1];
        vk_caps.layered_rate = rates.layeredShadingRateAttachments;
        // The PC gaze shader stores straight into the attachment. Check the combined use, including
        // the overlay and transfers. Some devices expose storage and shading rate separately.
        vk_caps.rate_storage = !vk_caps.tiler && !vk_has (VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME) &&
                               vk_format_fits (VK_FORMAT_R8_UINT, VK_IMAGE_TYPE_2D,
                                               VK_IMAGE_USAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR | VK_IMAGE_USAGE_STORAGE_BIT |
                                               VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT, 0, 1);
        vk_caps.rate2 = vk_caps.rate4 = 0;
        // A 4x4 fragment isn't universal, and with MSAA a device can offer fewer rates.
        uint32_t count = 0;
        if (vkGetPhysicalDeviceFragmentShadingRatesKHR && vkGetPhysicalDeviceFragmentShadingRatesKHR (vk.gpu, &count, NULL) == VK_SUCCESS && count)
        {
            VkPhysicalDeviceFragmentShadingRateKHR *list = calloc (count, sizeof (*list));
            if (list)
            {
                for (uint32_t i = 0; i < count; ++i)
                    list[i].sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_KHR;
                if (vkGetPhysicalDeviceFragmentShadingRatesKHR (vk.gpu, &count, list) == VK_SUCCESS)
                    for (uint32_t i = 0; i < count; ++i)
                    {
                        const VkExtent2D size = list[i].fragmentSize;
                        if (size.width == 2 && size.height == 2)
                            vk_caps.rate2 |= list[i].sampleCounts;
                        else if (size.width == 4 && size.height == 4)
                            vk_caps.rate4 |= list[i].sampleCounts;
                    }
                free (list);
            }
        }
        Con_SafePrintf ("vk: shading rate tile %dx%d, layers %d, 2x2 samples 0x%x, 4x4 samples 0x%x\n", vk_caps.rate_width, vk_caps.rate_height, vk_caps.layered_rate, vk_caps.rate2, vk_caps.rate4);
	}
}

void vk_passes_close (void) // the device is idle
{
	int i;
	for (i = 0; i < numframebuffers; i++)
		vkDestroyFramebuffer (vk.device, framebuffers[i].framebuffer, NULL);
	for (i = 0; i < numobjects; i++)
	{
		vkDestroyRenderPass (vk.device, objects[i]->pass, NULL);
		free (objects[i]);
	}
	for (i = 0; i < numshapes; i++)
		free (shapes[i]);
	free (framebuffers);
	free (objects);
	free (shapes);
	framebuffers = NULL;
	objects = NULL;
	shapes = NULL;
	numframebuffers = maxframebuffers = numobjects = maxobjects = numshapes = maxshapes = 0;
	memset (opened, 0, sizeof (opened));
	memset (vk_states, 0, sizeof (vk_states));
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// What a chain is made of.

static int Attach (open_t *o, const qvk_target *t, bool resolve, bool depth, int step, bool readonly)
{
	const qvk_image		 image = resolve ? t->resolve : t->image;
	const int			 level = resolve ? 0 : t->level, layer = resolve ? t->resolvelayer : t->layer;
	const vk_image_slot *slot;
	recipe_t			*r = &o->recipe;
	attachment_t		*a;
	use_t				*u;
	int					 i;
	qvk_view_of			 of = {.level = level, .levels = 1, .layer = layer, .layers = r->views};
	for (i = 0; i < r->count; i++)
		if (o->uses[i].image.id == image.id && o->uses[i].level == level && o->uses[i].layer == layer)
			break;
	a = &r->att[i];
	u = &o->uses[i];
	if (i == r->count)
	{
		slot = vk_image (image);
		if (!slot || i >= MOST_ATTACHMENTS - 2)
		{
			if (slot)
				vk_error ("pass \"%s\": more than %d targets", o->c->chain[step].name, MOST_ATTACHMENTS - 2);
			return NONE;
		}
		o->views[i] = vk_image_view (image, &of, true);
		if (!o->views[i])
			return NONE;
		memset (a, 0, sizeof (*a));
		a->format = vk_format (slot->desc.format);
		a->samples = slot->desc.samples;
		*u = (use_t) {.image = image,
					  .level = level,
					  .layer = layer,
					  .firststep = step,
					  .depth = depth,
					  .resolve = resolve,
					  .readonly = depth,
					  .tile = (slot->desc.use & QVK_TILE) != 0,
					  .home = slot->home,
					  .load = resolve ? QVK_DISCARD : t->load};
		memcpy (u->clear, t->clear, sizeof (u->clear));
		if (u->tile && u->load == QVK_LOAD)
		{
			vk_error ("pass \"%s\": loads \"%s\", which lives in the tile", o->c->chain[step].name, slot->name);
			u->load = QVK_DISCARD;
		}
		r->count++;
	}
	else if (!resolve && step != u->firststep && t->load == QVK_CLEAR)
		vk_error ("pass \"%s\": clears a target that an earlier step of its chain drew into: qvk_clear_rect", o->c->chain[step].name);
	u->readonly &= readonly;
	u->lost = !resolve && t->store == QVK_DROP; // the last step's word counts
	u->stages |= resolve ? DRAWS : depth ? TESTS_Z : VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
	u->access |= (depth ? USES_Z : 0) | (depth && !resolve ? 0 : USES_COLOR);
	if (depth && u->readonly) // sampled meanwhile
	{
		u->stages |= VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
		u->access |= VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
	}
	return i;
}

static void Note (recipe_t *r, int32_t at, VkImageLayout layout, uint32_t *used)
{
	if (at == NONE)
		return;
	if (!r->att[at].first)
		r->att[at].first = layout;
	r->att[at].last = layout;
	*used |= 1u << at;
}

static bool AttachMap (open_t *o, qvk_image image, bool density)
{
	const vk_image_slot *slot = vk_image (image);
	recipe_t			*r = &o->recipe;
	const VkImageLayout	 layout = density ? VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT : VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR;
	const int			 at = r->count, layers = slot ? vk_image_layers (&slot->desc) : 0;
	qvk_view_of			 of = {.levels = 1, .layers = q_min (r->views, layers)};
	// The runtime supplies a density map with the same layers as the colour image.
	// In a two-pass frame the right eye starts at layer one even for a tile-only scene.
	if (density && r->views == 1 && layers > 1)
		of.layer = o->c->chain[0].color[0].layer;
	if (!slot)
		return false;
	if (!density)
	{
		// The rate grid must cover the framebuffer even when only a smaller area is drawn.
		const vk_stream_state *st = &vk_states[o->c->stream];
		if ((uint64_t) slot->desc.width * texelmax[0] < (uint32_t) st->width ||
			(uint64_t) slot->desc.height * texelmax[1] < (uint32_t) st->height)
		{
			vk_error ("shading rate image \"%s\" (%dx%d at most %ux%u pixels per tile) does not cover the %dx%d framebuffer",
					  slot->name, slot->desc.width, slot->desc.height, texelmax[0], texelmax[1], st->width, st->height);
			return false;
		}
	}
	if (!(o->views[at] = vk_image_view (image, &of, true)))
		return false;
	r->count++;
	r->att[at] = (attachment_t) {slot->format,
								 1,
								 VK_ATTACHMENT_LOAD_OP_LOAD,
								 density ? VK_ATTACHMENT_STORE_OP_DONT_CARE : VK_ATTACHMENT_STORE_OP_NONE,
								 VK_ATTACHMENT_LOAD_OP_DONT_CARE,
								 VK_ATTACHMENT_STORE_OP_DONT_CARE,
								 layout,
								 layout};
	o->uses[at] = (use_t) {.image = image,
						   .readonly = true,
						   .map = true,
						   .home = slot->home,
						   .stages = density ? VK_PIPELINE_STAGE_2_FRAGMENT_DENSITY_PROCESS_BIT_EXT : VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR,
						   .access = density ? VK_ACCESS_2_FRAGMENT_DENSITY_MAP_READ_BIT_EXT : VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR};
	if (density)
	{
		r->map = at;
		return true;
	}
	r->rate = at;
	for (r->texel[0] = (int32_t) texelmin[0]; r->texel[0] < (int32_t) texelmax[0] && r->texel[0] * slot->desc.width < vk_states[o->c->stream].width; r->texel[0] *= 2)
		;
	for (r->texel[1] = (int32_t) texelmin[1]; r->texel[1] < (int32_t) texelmax[1] && r->texel[1] * slot->desc.height < vk_states[o->c->stream].height; r->texel[1] *= 2)
		;
	return true;
}

static qvk_format FormatAt (const open_t *o, int32_t at) { return at == NONE ? QVK_FMT_NONE : vk_image (o->uses[at].image)->desc.format; }

// Fills the recipe, the uses and the views of the open pass; false: something in it doesn't exist (said).
static bool Describe (open_t *o, vk_shape *shape)
{
	qvk_cmd	 *c = o->c;
	recipe_t *r = &o->recipe;
	uint32_t  used[4] = {0};
	int		  s, k, i;
	bool	  good = true;

	memset (r, 0, sizeof (*r));
	memset (shape, 0, sizeof (*shape));
	memset (o->uses, 0, sizeof (o->uses));
	r->steps = c->steps;
	r->views = c->chain[0].views > 1 ? 2 : 1;
	r->map = r->rate = NONE;
	for (s = 0; s < c->steps; s++)
	{
		const qvk_pass *p = &c->chain[s];
		refs_t		   *f = &r->step[s];
		vk_stepshape   *w = &shape->step[s];
		const bool		stencil = p->depth.image.id && vk_has_stencil (qvk_image_info (p->depth.image)->format);
		memset (f, 0xFF, offsetof (refs_t, colorlayout)); // NONE
		for (k = 0; k < COLORS; k++)
		{
			if (p->color[k].image.id)
				good &= (f->color[k] = Attach (o, &p->color[k], false, false, s, false)) != NONE;
			if (p->color[k].image.id && p->color[k].resolve.id)
				good &= (f->resolve[k] = Attach (o, &p->color[k], true, false, s, false)) != NONE;
		}
		if (p->depth.image.id)
			good &= (f->depth = Attach (o, &p->depth, false, true, s, p->depth_readonly)) != NONE;
		if (p->depth.image.id && p->depth.resolve.id)
			good &= (f->depthresolve = Attach (o, &p->depth, true, true, s, false)) != NONE;
		for (k = 0; k <= COLORS; k++)
		{
			const bool depth = k == COLORS;
			if (!(p->tile_reads >> (depth ? 7 : k) & 1))
				continue;
			for (i = s - 1; i >= 0 && (depth ? r->step[i].depth : r->step[i].color[k]) == NONE; i--)
				;
			if (i < 0)
			{
				vk_error ("pass \"%s\": no step before it has the %s that it reads in the tile", p->name, depth ? "depth" : "colour");
				good = false;
				continue;
			}
			if (f->input[depth] != NONE)
				vk_error ("pass \"%s\": reads two colours in the tile", p->name);
			i = f->input[depth] = depth ? r->step[i].depth : r->step[i].color[k];
			o->uses[i].stages |= VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
			if (!(vk_image (o->uses[i].image)->desc.use & QVK_TILE_READ))
			{
				vk_error ("pass \"%s\": \"%s\" is read in the tile and wasn't made with QVK_TILE_READ", p->name, vk_image (o->uses[i].image)->name);
				good = false;
			}
		}
		if (!good)
			return false;
		// Layouts. Of a depth that is only read, READ_ONLY_OPTIMAL is what everybody samples it in at home.
		for (k = 0; k < COLORS; k++)
		{
			f->colorlayout[k] = f->color[k] == NONE			   ? 0
								: f->color[k] == f->input[0] ? VK_IMAGE_LAYOUT_GENERAL
															   : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
			Note (r, f->color[k], (VkImageLayout) f->colorlayout[k], &used[s]);
			Note (r, f->resolve[k], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, &used[s]);
			w->color[k] = FormatAt (o, f->color[k]);
			if (f->resolve[k] != NONE && c->steps > 1)
				w->resolves |= 1u << k;
		}
		f->depthlayout = f->depth == NONE		? 0
						 : !p->depth_readonly ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL
						 : stencil			  ? VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL
											  : VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL;
		Note (r, f->depth, (VkImageLayout) f->depthlayout, &used[s]);
		Note (r, f->depthresolve, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, &used[s]);
		w->depth = FormatAt (o, f->depth);
		if (f->depthresolve != NONE && c->steps > 1)
			w->resolves |= 0x80;
		w->reads = p->tile_reads;
		for (k = 0; k < 2; k++)
			if (f->input[k] != NONE)
			{
				f->inputlayout[k] = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL;
				for (i = 0; i < COLORS; i++)
					if (f->color[i] == f->input[k])
					{
						f->inputlayout[k] = VK_IMAGE_LAYOUT_GENERAL;
						w->reads |= VK_READS_OWN; // (another render pass to a pipeline than one that reads an image that it doesn't draw into)
					}
				if (f->depth == f->input[k])
					f->inputlayout[k] = f->depthlayout;
				Note (r, f->input[k], (VkImageLayout) f->inputlayout[k], &used[s]);
			}
		if (f->input[1] != NONE && f->input[1] == f->depth && !p->depth_readonly)
			vk_error ("pass \"%s\": reads the depth in the tile, so it can't write it: depth_readonly", p->name);
		w->samples = 1;
		for (k = 0; k <= COLORS; k++)
			if ((k == COLORS ? f->depth : f->color[k]) != NONE)
				w->samples = (uint8_t) r->att[k == COLORS ? f->depth : f->color[k]].samples;
	}
	if (c->chain[0].rate.id && (vk_has (VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME) || vk_has (VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME)) &&
		!AttachMap (o, c->chain[0].rate, vk_has (VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME)))
		return false;
	for (s = 0; s < c->steps; s++)
	{
		uint32_t before = 0, after = 0;
		for (i = 0; i < c->steps; i++)
			if (i < s)
				before |= used[i];
			else if (i > s)
				after |= used[i];
		r->step[s].kept = before & after & ~used[s];
	}
	shape->steps = (uint8_t) c->steps;
	shape->views = (uint8_t) r->views;
	shape->map = r->map != NONE;
	shape->rate = r->rate != NONE ? RateWord (r->texel) : 0;
	return true;
}

static const int32_t loads[] = {[QVK_LOAD] = VK_ATTACHMENT_LOAD_OP_LOAD, [QVK_CLEAR] = VK_ATTACHMENT_LOAD_OP_CLEAR, [QVK_DISCARD] = VK_ATTACHMENT_LOAD_OP_DONT_CARE};

// again: after a read in the middle. What was drawn before it is loaded.
static void ChooseOps (open_t *o, bool again)
{
	// On a PC's card dropping saves nothing, and keeping lets a test's read interrupt the pass.
	const bool keep = VK_DEVELOPER && !vk_caps.tiler;
	bool	   stencildrop = false, begun = false;
	int		   i, s;
	for (s = 0; s < o->c->steps; s++)
		if (o->c->chain[s].depth.image.id)
			stencildrop = o->c->chain[s].stencil_drop;
	for (i = 0; i < o->recipe.count; i++)
	{
		attachment_t *a = &o->recipe.att[i];
		use_t		 *u = &o->uses[i];
		const bool	  drop = u->lost && (u->tile || !keep);
		if (u->map)
			continue;
		if (again && u->firststep <= o->c->step)
		{
			begun |= drop && !u->readonly;
			u->load = u->tile ? QVK_CLEAR : drop && u->load == QVK_CLEAR ? QVK_CLEAR : QVK_LOAD;
		}
		a->load = loads[u->load];
		a->store = u->depth && u->readonly ? VK_ATTACHMENT_STORE_OP_NONE : drop ? VK_ATTACHMENT_STORE_OP_DONT_CARE : VK_ATTACHMENT_STORE_OP_STORE;
		a->stencilload = u->depth ? a->load : VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		a->stencilstore = u->depth && !drop && !(stencildrop && !u->resolve && !keep) ? VK_ATTACHMENT_STORE_OP_STORE : VK_ATTACHMENT_STORE_OP_DONT_CARE;
	}
	if (begun)
		Con_SafePrintf ("vk: a read in the middle of the pass \"%s\": its dropped targets begin anew\n", o->c->chain[o->c->step].name);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Away from home and back: only the parts that the pass draws into, so the image's other levels and layers can be sampled meanwhile.

static void Travel (const open_t *o, bool out, bool again)
{
	VkImageMemoryBarrier2 list[MOST_ATTACHMENTS];
	VkDependencyInfo	  d = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .pImageMemoryBarriers = list};
	int					  i;
	for (i = 0; i < o->recipe.count; i++)
	{
		const use_t				 *u = &o->uses[i];
		const vk_image_slot		 *slot = vk_image (u->image);
		const attachment_t		 *a = &o->recipe.att[i];
		const bool				  is3d = slot && slot->desc.kind == QVK_3D;
		const VkImageAspectFlags  aspect = !u->depth ? VK_IMAGE_ASPECT_COLOR_BIT
															 : VK_IMAGE_ASPECT_DEPTH_BIT | (vk_has_stencil (slot ? slot->desc.format : QVK_D16) ? VK_IMAGE_ASPECT_STENCIL_BIT : 0);
		VkImageMemoryBarrier2	 *b;
		int						  k = 0;
		if (!slot || (u->tile && !out) || (u->map && a->first == (int32_t) u->home))
			continue;
		while (is3d && k < i && !(o->uses[k].image.id == u->image.id && o->uses[k].level == u->level))
			k++;
		if (is3d && k < i) // another slice of it is a target too, and a level of a volume travels as a whole
			continue;
		b = &list[d.imageMemoryBarrierCount++];
		*b = (VkImageMemoryBarrier2) {.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
									  .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
									  .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
									  .image = slot->image,
									  .subresourceRange = {aspect, (uint32_t) u->level, 1, is3d ? 0 : (uint32_t) u->layer, is3d || u->map ? VK_REMAINING_ARRAY_LAYERS : (uint32_t) o->recipe.views}};
		if (out)
		{
			// What a clear or a full screen replaces needn't be brought along; outside of a smaller area it stays.
			const bool fresh = u->tile || (u->load != QVK_LOAD && o->whole && !again && !u->map && !is3d); // (3D: its other slices stay)
			b->srcStageMask = u->tile ? u->stages : slot->readers;
			b->srcAccessMask = u->tile ? u->access & WRITES : 0;
			b->oldLayout = fresh ? VK_IMAGE_LAYOUT_UNDEFINED : u->home;
			b->newLayout = (VkImageLayout) a->first;
			b->dstStageMask = u->access & VK_ACCESS_2_SHADER_SAMPLED_READ_BIT ? u->stages : u->stages & ~VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
			b->dstAccessMask = u->access;
		}
		else
		{
			b->srcStageMask = u->stages;
			b->srcAccessMask = u->access & WRITES;
			b->oldLayout = (VkImageLayout) a->last;
			b->newLayout = u->home;
			b->dstStageMask = slot->readers;
			b->dstAccessMask = vk_image_access (slot);
		}
	}
	if (d.imageMemoryBarrierCount)
		vkCmdPipelineBarrier2 (o->c->cb, &d);
}

static VkClearValue ClearValue (qvk_format format, const float v[4])
{
	VkClearValue out;
	int			 k;
	memset (&out, 0, sizeof (out));
	if (format >= QVK_D16)
		out.depthStencil = (VkClearDepthStencilValue) {v[0], 0};
	else
		for (k = 0; k < 4; k++)
			if (format == QVK_R8UI || format == QVK_R32UI || format == QVK_RG32UI || format == QVK_RGBA32UI)
				out.color.uint32[k] = (uint32_t) v[k];
			else if (format == QVK_RGBA16I)
				out.color.int32[k] = (int32_t) v[k];
			else
				out.color.float32[k] = v[k];
	return out;
}

static const VkSubpassBeginInfo inlined = {.sType = VK_STRUCTURE_TYPE_SUBPASS_BEGIN_INFO, .contents = VK_SUBPASS_CONTENTS_INLINE};
static const VkSubpassEndInfo	ended = {.sType = VK_STRUCTURE_TYPE_SUBPASS_END_INFO};

static void Begin (open_t *o, const vk_shape *shape, bool again)
{
	qvk_cmd				 *c = o->c;
	VkClearValue		  clears[MOST_ATTACHMENTS];
	VkRenderPassBeginInfo info = {.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO, .renderArea = o->area, .pClearValues = clears};
	int					  i;
	ChooseOps (o, again);
	o->object = FindObject (&o->recipe, shape, c->chain[0].name);
	o->framebuffer = FindFramebuffer (o);
	for (i = 0; i < o->recipe.count; i++)
	{
		vk_image_slot *slot = vk_image (o->uses[i].image);
		clears[i] = ClearValue (slot->desc.format, o->uses[i].clear);
		slot->usedframe = qvk_frame_number ();
	}
	info.renderPass = o->object->pass;
	info.framebuffer = o->framebuffer;
	info.clearValueCount = (uint32_t) o->recipe.count;
	Travel (o, true, again);
	vkCmdBeginRenderPass2 (c->cb, &info, &inlined);
	o->begun = true;
	c->renderpass = o->object->pass;
	c->signature = o->object->shape << 2 | (uint32_t) c->step;
	memset (&c->sent, 0, sizeof (c->sent));
}

// The steps from the one that is open to the last, then the end; the targets go home.
static void End (open_t *o)
{
	qvk_cmd *c = o->c;
	int		 s;
	for (s = c->step + 1; s < c->steps; s++)
		vkCmdNextSubpass2 (c->cb, &inlined, &ended);
	vkCmdEndRenderPass2 (c->cb, &ended);
	o->begun = false;
	Travel (o, false, false);
	memset (&c->sent, 0, sizeof (c->sent));
}

// What the draws of the step that begins need to know of it.
static void EnterStep (open_t *o)
{
	qvk_cmd			*c = o->c;
	const qvk_pass	*p = &c->chain[c->step];
	const refs_t	*f = &o->recipe.step[c->step];
	vk_stream_state *st = &vk_states[c->stream];
	int				 k;
	c->view = NULL;
	c->signature = o->object->shape << 2 | (uint32_t) c->step;
	st->viewset = VK_NULL_HANDLE;
	st->pipeline = VK_NULL_HANDLE; // (the share of the samples and the turn count too)
	st->hasdepth = f->depth != NONE;
	st->hasstencil = st->hasdepth && vk_has_stencil (qvk_image_info (p->depth.image)->format);
	st->readonly = p->depth_readonly;
	for (st->colors = 0, k = 0; k < COLORS; k++)
		if (f->color[k] != NONE)
			st->colors = k + 1;
	for (k = 0; k < 2; k++)
	{
		const int32_t at = f->input[k];
		st->inputs[k] = VK_NULL_HANDLE;
		st->inputlayouts[k] = VK_IMAGE_LAYOUT_UNDEFINED;
		if (at == NONE)
			continue;
		st->inputs[k] = o->views[at];
		if (k) // the depth without its stencil
		{
			const qvk_view_of of = {.level = o->uses[at].level, .levels = 1, .layer = o->uses[at].layer, .layers = o->recipe.views, .aspect = QVK_ASPECT_DEPTH};
			st->inputs[k] = vk_image_view (o->uses[at].image, &of, false);
			// Allowed: the specification has a rule for each aspect (VUID-vkCmdDraw-None-10796, -10797), and nothing writes the depth here.
			// The layer took the stencil's writing for a race in the probe, never yet in a pass of ours (archive/vulkan/mail/B2.md, 5).
			if (st->hasstencil && f->depth == at)
				vk_validation_apart (o->object->name, vk_image (o->uses[at].image)->name);
		}
		st->inputlayouts[k] = (VkImageLayout) f->inputlayout[k];
	}
}

static qvk_rect Within (qvk_rect r, const qvk_rect *area)
{
	const int x1 = q_min (r.x + r.w, area->x + area->w), y1 = q_min (r.y + r.h, area->y + area->h);
	r.x = CLAMP (area->x, r.x, area->x + area->w); // (one that lies beyond the far edge too: a flipped pass counts from there)
	r.y = CLAMP (area->y, r.y, area->y + area->h);
	r.w = q_max (x1 - r.x, 0);
	r.h = q_max (y1 - r.y, 0);
	return r;
}

// GL's rows to the image's, inside the pass's area.
VkRect2D vk_pass_rect (const qvk_cmd *c, qvk_rect r)
{
	const vk_stream_state *st = &vk_states[c->stream];
	r = Within (r, &st->area);
	return (VkRect2D) {{r.x, st->flipped ? st->height - r.y - r.h : r.y}, {(uint32_t) r.w, (uint32_t) r.h}};
}

qvk_cmd *qvk_pass_begin (qvk_stream s, const qvk_pass *chain, int count)
{
	open_t			*o = &opened[s];
	vk_stream_state *st = &vk_states[s];
	const qvk_rect	*a = &chain[0].area;
	qvk_cmd			*c;
	vk_shape		 shape;
	int				 i, t, w, h, depth;
	bool			 good = true;
	if (o->c)
	{
		vk_error ("pass \"%s\": its stream has \"%s\" open", chain[0].name, o->c->chain[o->c->step].name);
		return NULL;
	}
	if (count < 1 || count > (int) countof (c->chain))
	{
		vk_error ("pass \"%s\": %d steps", chain[0].name, count);
		return NULL;
	}
	for (i = 0; i < count; i++)
	{
		bool any = chain[i].depth.image.id != 0;
		for (t = 0; t < COLORS; t++)
			any |= chain[i].color[t].image.id != 0;
		if (!any)
			vk_error ("pass \"%s\": no target", chain[i].name);
		good &= any;
	}
	if (!good)
		return NULL;

	c = qvk_stream_cmd (s);
	memcpy (c->chain, chain, count * sizeof (*chain));
	c->step = 0;
	c->steps = count;
	o->c = c;
	for (t = 0; t < COLORS && !chain[0].color[t].image.id; t++)
		;
	{
		const qvk_target *first = t < COLORS ? &chain[0].color[t] : &chain[0].depth;
		vk_image_level_size (qvk_image_info (first->image), first->level, &w, &h, &depth);
	}
	st->width = w;
	st->height = h;
	st->area = (qvk_rect) {0, 0, w, h};
	o->whole = !a->w && !a->h;
	if (!o->whole)
	{
		st->area = Within (*a, &st->area);
		o->whole = st->area.w == w && st->area.h == h;
	}
	st->flipped = chain[0].flipped;
	st->dispatched = false;
	st->viewports[0] = o->whole ? (qvk_rect) {0, 0, w, h} : *a;
	st->numviewports = 1;
	st->stencil = QVK_ST_OFF;
	st->serial++;
	o->area = vk_pass_rect (c, st->area);
	if (!st->area.w || !st->area.h || !Describe (o, &shape))
	{
		if (!st->area.w || !st->area.h)
			vk_error ("pass \"%s\": its area %d %d %dx%d is outside of its target, %dx%d", chain[0].name, a->x, a->y, a->w, a->h, w, h);
		o->c = NULL;
		return NULL;
	}
	c->open = true;
	vk_crumb (chain[0].name);
	vk_check_pass (c, true);
	vk_pass_time (c, true);
	vk_settle (c); // include the wait for any preceding compute writes in the consumer pass
	qvk_label_begin (c, chain[0].name);
	Begin (o, &shape, false);
	EnterStep (o);
	return c;
}

void qvk_pass_next (qvk_cmd *c)
{
	open_t *o = c ? &opened[c->stream] : NULL;
	if (!c)
		return;
	if (!c->open || c->step + 1 >= c->steps)
	{
		vk_error ("pass \"%s\": no step after its %d", c->chain[c->step].name, c->steps);
		return;
	}
	vk_query_leave (c, false);
	vkCmdNextSubpass2 (c->cb, &inlined, &ended);
	c->step++;
	memset (&c->sent, 0, sizeof (c->sent)); // (in a pass of two views everything bound is undefined now)
	EnterStep (o);
}

static void Finish (open_t *o)
{
	qvk_cmd *c = o->c;
	int		 i;
	End (o);
	c->open = false;
	c->view = NULL;
	vk_states[c->stream].viewset = VK_NULL_HANDLE;
	for (i = 0; i < o->recipe.count; i++)
	{
		vk_image_slot *slot = vk_image (o->uses[i].image);
		if (slot && slot->ours && !o->uses[i].tile && !o->uses[i].map && !(o->uses[i].depth && o->uses[i].readonly))
			slot->lost = o->uses[i].lost;
	}
	qvk_label_end (c);
	vk_pass_time (c, false);
	vk_check_pass (c, false);
	o->c = NULL;
}

void qvk_pass_end (qvk_cmd *c)
{
	if (!c)
		return;
	if (!c->open)
	{
		vk_error ("pass \"%s\" ended twice", c->chain[c->step].name);
		return;
	}
	if (c->step + 1 != c->steps)
		vk_error ("pass \"%s\" ended at step %d of %d", c->chain[c->step].name, c->step + 1, c->steps);
	vk_query_leave (c, false);
	Finish (&opened[c->stream]);
}

void qvk_passes_abort (void)
{
	int s;
	for (s = 0; s < QVK_STREAMS; s++)
	{
		if (opened[s].begun)
		{
			vk_query_leave (opened[s].c, true);
			Finish (&opened[s]);
		}
		else if (opened[s].c) // the error came as it began
		{
			opened[s].c->open = opened[s].broken = false;
			opened[s].c->view = NULL;
			opened[s].c = NULL;
		}
		vk_query_abort (vk_stream ((qvk_stream) s));
	}
}

void vk_passes_break (void)
{
	int s;
	for (s = 0; s < QVK_STREAMS; s++)
		if (opened[s].c)
		{
			vk_query_break (opened[s].c, true);
			End (&opened[s]);
			opened[s].broken = true;
		}
}

void vk_passes_resume (void)
{
	int s, k;
	for (s = 0; s < QVK_STREAMS; s++)
		if (opened[s].broken)
		{
			open_t *o = &opened[s];
			o->broken = false;
			vk_stream_begin (o->c);
			Begin (o, vk_shape_of (o->object->shape << 2), true);
			for (k = 0; k < o->c->step; k++)
				vkCmdNextSubpass2 (o->c->cb, &inlined, &ended);
			vk_query_resume (o->c, true);
		}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void qvk_viewports (qvk_cmd *c, const qvk_rect *r, int count)
{
	vk_stream_state *st = c ? &vk_states[c->stream] : NULL;
	if (!c)
		return;
	if (!c->open || count < 1 || count > (int) countof (st->viewports))
	{
		vk_error ("qvk_viewports: %d of them, pass %s", count, c->open ? "open" : "not open");
		return;
	}
	if (count > 1 && !vk_caps.viewport_index)
	{
		vk_error ("pass \"%s\": %d viewports, and this device has one at a time (qvk_caps.viewport_index)", c->chain[c->step].name, count);
		count = 1;
	}
	memcpy (st->viewports, r, count * sizeof (*r));
	st->numviewports = count;
	st->serial++;
	if (vk_recording)
		vk_record_viewports (c, r, count);
}

void qvk_clear_rect (qvk_cmd *c, int target, qvk_rect r, const float value[4])
{
	const qvk_pass	 *p = c ? &c->chain[c->step] : NULL;
	const qvk_target *t = !c ? NULL : target == 4 ? &p->depth : &p->color[CLAMP (0, target, 3)];
	VkClearAttachment what = {.colorAttachment = (uint32_t) CLAMP (0, target, 3)};
	VkClearRect		  where = {.layerCount = 1};
	qvk_format		  format;
	if (!c)
		return;
	if (!c->open || target < 0 || target > 4 || !t->image.id)
	{
		vk_error ("qvk_clear_rect: target %d, pass %s", target, c->open ? "open" : "not open");
		return;
	}
	if (vk_recording)
		vk_record_clear (c, target, r, value);
	format = qvk_image_info (t->image)->format;
	what.clearValue = ClearValue (format, value);
	what.aspectMask = target < 4 ? VK_IMAGE_ASPECT_COLOR_BIT : (p->depth_readonly ? 0 : VK_IMAGE_ASPECT_DEPTH_BIT) | (vk_has_stencil (format) ? VK_IMAGE_ASPECT_STENCIL_BIT : 0);
	if (target == 4)
		what.clearValue.depthStencil.stencil = (uint32_t) value[1];
	where.rect = vk_pass_rect (c, r);
	if (where.rect.extent.width && where.rect.extent.height && what.aspectMask)
		vkCmdClearAttachments (c->cb, 1, &what, 1, &where);
}

void qvk_stencil_default (qvk_cmd *c, uint8_t stencil)
{
	if (!c)
		return;
	if (!c->open)
		vk_error ("qvk_stencil_default: no pass open");
	else
	{
		vk_check_stencil (c, stencil);
		vk_states[c->stream].stencil = stencil;
	}
}

// How many hardware passes the Quest's driver makes of the open pass; -1: it doesn't say.
int vk_pass_tiles (const qvk_cmd *c)
{
	uint32_t count = 0;
	if (!vk_has (VK_QCOM_TILE_PROPERTIES_EXTENSION_NAME) || !vkGetFramebufferTilePropertiesQCOM)
		return -1;
	vkGetFramebufferTilePropertiesQCOM (vk.device, opened[c->stream].framebuffer, &count, NULL);
	return (int) count;
}
