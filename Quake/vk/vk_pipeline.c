// Quake/vk/vk_pipeline.c -- pipelines: made once for each different key, on threads of their own before they are needed (the warm
// list, Quake/shaders/pipelines.txt), kept in the driver's own form in a file. Promote a needed entry to the head and wait only
// for it. Never skip a producer: its result can be read by another pass this frame or kept for all following frames.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "../vr/vr_api_runtime.h" // (VR_ThreadsNormalPriority)
#include "vk_core.h"
#include "vk_pack.h"
#include "qvk_programs.h"
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#else
#include "SDL.h"
#endif

#define MOST_THREADS 16
#define SAVE_COUNT	 32	 // made since the file was written: again, or after
#define SAVE_SECONDS 2.0 // whichever comes first
#define QUIT_SECONDS 2.0 // a quit waits this long, from its start, for what is being compiled
#define COMPUTE		 UINT32_MAX // a key's signature
#define KEYED_FLAGS	 (QVK_WIRE | QVK_DEPTH_CLAMP | QVK_COVERAGE)

typedef struct {
	uint32_t signature, settings;
	uint16_t program, flags;
	uint8_t	 vertex, lines, planes, flipped;
	uint8_t	 many, shading; // 16 viewports; the least share of the samples that is shaded, in %
	uint8_t	 blend, pad;	// 0 where it is dynamic, as the masks are
	uint16_t masks;			// four bits a target
	uint16_t pad2;
} pkey_t;

typedef enum { WAITING, READY, FAILED } made_t;

typedef struct entry_s {
	pkey_t			key;
	int				made; // made_t, written by the thread that made it: after `pipeline`
	VkPipeline		pipeline;
	vk_shape		shape;
	struct entry_s *next; // of the queue
} entry_t;

typedef struct {
	uint8_t	 binding[16];
	uint16_t have; // locations
	VkFormat format[16];
	uint16_t offset[16];
	uint16_t whole, bybinding[3]; // masks of integer attributes and the locations each buffer supplies
	uint16_t stride[2];
	bool	 instanced[2];
} vertex_t;

typedef struct {
	char	 magic[4];
	uint32_t version, vendor, device, driver;
	uint8_t	 uuid[VK_UUID_SIZE];
	uint64_t pack, hash; // the shaders'; the data's
	uint32_t size, pad;
} cachehead_t;

uint32_t vk_pipelines_epoch = 1;

static entry_t **table; // open addressing; a power of two. The main thread's alone
static uint32_t	 tablesize, numentries;
static uint32_t	 word; // the settings
static bool		 patient, quitting, logWaits;
static uint32_t	 missed;
static struct { unsigned made, waited; double makeMs, waitMs; } firstUse;

void vk_pipeline_times (void)
{
	Con_SafePrintf ("pipeline first use: %u compiled (%.3f ms), %u queued waits (%.3f ms)\n",
		firstUse.made, firstUse.makeMs, firstUse.waited, firstUse.waitMs);
}

static SDL_mutex  *lock; // the queue's, and `done`'s
static SDL_cond	  *more, *done;
static SDL_Thread *threads[MOST_THREADS];
static int		   numthreads, waiting; // entries that aren't made
static int		   running;				// of those: a thread is at it
static double	   stopped;				// when qvk_pipelines_stop came
static entry_t	  *first, *last;

static VkPipelineCache cache;
static char			   cachepath[MAX_OSPATH];
static bool			   cachewrites, cachetaken, saving; // saving: a thread is at it
static int			   unsaved;							// pipelines since the last write
static size_t		   savedsize;						// of the driver's data in the file
static double		   savedat, savetime;				// when; seconds that writing took in all
static uint32_t		   saves, savefailures, unchanged;
static FILE			  *record;

static vertex_t vertices[QVK_V_COUNT];

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Names, for the list, the log and the record.

static const char *const blendnames[] = {"NONE", "ALPHA", "CANVAS", "PREMUL", "ADD", "ALPHA_ADD", "MUL", "MOD", "MOD2X", "UNDER", "REVSUB", "MIN", "MAX", "OIT"};
static const char *const vertexnames[] = {
#define V(name, stride0, stride1, attributes) #name,
#include "qvk_vertex.inc"
#undef V
};
static const char *const vertextexts[] = {
#define V(name, stride0, stride1, attributes) attributes,
#include "qvk_vertex.inc"
#undef V
};
static const uint16_t vertexstrides[][2] = {
#define V(name, stride0, stride1, attributes) {stride0, stride1},
#include "qvk_vertex.inc"
#undef V
};
static const struct {
	const char *name;
	qvk_format	format;
} formatnames[] = {{"RGBA8", QVK_RGBA8},	 {"RGBA8_SRGB", QVK_RGBA8_SRGB}, {"SRGB8_A8", QVK_RGBA8_SRGB}, {"BGRA8", QVK_BGRA8}, {"RGB10_A2", QVK_RGB10A2},
				   {"RGBA16F", QVK_RGBA16F}, {"RGBA32F", QVK_RGBA32F},		 {"R11G11B10F", QVK_RG11B10F}, {"R8", QVK_R8},		 {"RG8", QVK_RG8},
				   {"R8UI", QVK_R8UI},		 {"R32UI", QVK_R32UI},			 {"R16F", QVK_R16F},		   {"R32F", QVK_R32F},	 {"RG16F", QVK_RG16F},
				   {"RG32UI", QVK_RG32UI},	 {"RGBA16I", QVK_RGBA16I},		 {"RGBA32UI", QVK_RGBA32UI},   {"D16", QVK_D16},	 {"D32F", QVK_D32F},
				   {"D32FS8", QVK_D32F_S8},	 {"D24S8", QVK_D24_S8}};
static const struct {
	const char *name;
	uint16_t	flag;
} flagnames[] = {{"WIRE", QVK_WIRE}, {"DEPTH_CLAMP", QVK_DEPTH_CLAMP}, {"COVERAGE", QVK_COVERAGE}, {"NOT_PER_SAMPLE", QVK_NOT_PER_SAMPLE}, {"MOTION", QVK_MOTION}, {"FULL_RATE", QVK_FULL_RATE}};

static const char *FormatName (int f)
{
	size_t i;
	for (i = 0; i < countof (formatnames); i++)
		if ((int) formatnames[i].format == f)
			return formatnames[i].name;
	return "-";
}

// The line of pipelines.txt that makes this one. What the pass has beside GL's words: Misc/quakevr/vulkan/pipelines.py.
static void Line (const entry_t *e, const qvk_state *s, bool persample, char *out, size_t size)
{
	const pkey_t *k = &e->key;
	const char	 *name = vk_programs (NULL)[k->program].name, *space = strchr (name, ' ');
	char		  settings[16] = "-", planes[32] = "";
	size_t		  n;
	int			  i, j;
	q_snprintf (out, size, "%-5s  ", vk_on11 ? "quest" : "play");
	q_strlcat (out, name, size);
	if (space) // "world MODE=1 MARKS=0" is world[MODE=1,MARKS=0]
	{
		char *p = strchr (out + 7, ' ');
		for (*p++ = '['; *p; p++)
			if (*p == ' ')
				*p = ',';
		q_strlcat (out, "]", size);
	}
	if (k->settings)
		q_snprintf (settings, sizeof (settings), "0x%x", k->settings);
	for (i = 0; i < 8; i++)
		if (k->planes >> i & 1)
			q_strlcat (planes, va ("%s%d", *planes ? "+" : "", i), sizeof (planes));
	n = strlen (out);
	q_snprintf (out + n, size - n, "  %s  %s  ", settings, *planes ? planes : "-");
	if (k->signature == COMPUTE)
	{
		q_strlcat (out, "-  dispatch", size);
		return;
	}
	{
		char mask[16] = "", flags[80] = "";
		if (s->flags & QVK_NO_COLOR)
			q_strlcpy (mask, "NO_COLOR", sizeof (mask));
		else if ((s->flags & (QVK_ONLY_RGB | QVK_ONLY_A)) == QVK_ONLY_RGB)
			q_strlcpy (mask, "RGB", sizeof (mask));
		else if (!(s->flags & (QVK_ONLY_RGB | QVK_ONLY_A)))
			q_strlcpy (mask, "RGBA", sizeof (mask));
		else
			for (i = 0; i < 4; i++)
				if (s->flags & QVK_ONLY_R << i)
					q_strlcat (mask, va ("%s%c", *mask ? "+" : "", "RGBA"[i]), sizeof (mask));
		for (i = 0; i < (int) countof (flagnames); i++)
			if (s->flags & flagnames[i].flag)
				q_strlcat (flags, va ("%s%s", *flags ? "+" : "", flagnames[i].name), sizeof (flags));
		q_strlcat (out, va ("%s|%s|%s|%s|%s  %s:", blendnames[s->blend], mask, *flags ? flags : "-", vertexnames[s->vertex], k->lines ? "LINES" : "TRIANGLES", e->shape.step[0].color[0] ? "scene" : "shadow"), size);
	}
	for (i = 0; i < e->shape.steps; i++)
	{
		const vk_stepshape *t = &e->shape.step[i];
		int					most = 0;
		for (j = 0; j < 4; j++)
			if (t->color[j])
				most = j + 1;
		q_strlcat (out, i ? ">" : "", size);
		for (j = 0; j < most; j++)
			q_strlcat (out, va ("%s%s", j ? "+" : "", FormatName (t->color[j])), size);
		q_strlcat (out, va ("%s/%s/x%d", most ? "" : "-", t->depth ? FormatName (t->depth) : "-", t->samples), size);
		if (t->reads)
			q_strlcat (out, va ("/r%x", t->reads), size);
		if (t->resolves)
			q_strlcat (out, va ("/e%x", t->resolves), size);
	}
	q_strlcat (out, va ("/v%d", e->shape.views), size);
	if (k->signature & 3)
		q_strlcat (out, va ("/step%d", (int) (k->signature & 3)), size);
	if (persample && k->shading)
		q_strlcat (out, va ("/shading%d", k->shading), size);
	q_strlcat (out, va ("%s%s%s%s", e->shape.map ? "/map" : "", e->shape.rate ? "/rate" : "", k->flipped ? "/flipped" : "", k->many ? "/viewports" : ""), size);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The vertex layouts of qvk_vertex.inc.

static void ReadLayouts (void)
{
	int v;
	memset (vertices, 0, sizeof (vertices));
	for (v = 0; v < QVK_V_COUNT; v++)
	{
		vertex_t   *out = &vertices[v];
		const char *p = vertextexts[v];
		int			binding = 0;
		out->stride[0] = vertexstrides[v][0];
		out->stride[1] = vertexstrides[v][1];
		while (*p)
		{
			if (*p == '|')
				binding = 1;
			else if (*p == '*')
				out->instanced[binding] = true;
			else if (*p != ' ')
			{
				const int at = atoi (p);
				while (*p != ':')
					p++;
				p++;
				out->have |= 1u << at;
				out->binding[at] = (uint8_t) (*p == 'z' ? 2 : binding);
				out->format[at] = *p == 'f'	  ? (p[1] == '1'   ? VK_FORMAT_R32_SFLOAT
												 : p[1] == '2' ? VK_FORMAT_R32G32_SFLOAT
												 : p[1] == '3' ? VK_FORMAT_R32G32B32_SFLOAT
															   : VK_FORMAT_R32G32B32A32_SFLOAT)
								  : *p == 'n' ? VK_FORMAT_R8G8B8A8_UNORM
								  : *p == 's' ? VK_FORMAT_R8G8B8A8_SNORM
								  : *p == 'b' ? VK_FORMAT_R8G8B8A8_UINT
								  : *p == 'h' ? VK_FORMAT_R16G16B16A16_UINT
								  : *p == 'u' ? VK_FORMAT_R32_UINT
											  : VK_FORMAT_R32G32B32A32_SFLOAT; // z
				out->bybinding[out->binding[at]] |= 1u << at;
				if (*p == 'b' || *p == 'h' || *p == 'u')
					out->whole |= 1u << at;
				while (*p && *p != ' ' && *p != '@')
					p++;
				if (*p == '@')
					out->offset[at] = (uint16_t) atoi (p + 1);
				while (*p && *p != ' ')
					p++;
				continue;
			}
			p++;
		}
	}
}

// The buffers that a program's attributes come from: bits 0 and 1 the draw's, 2 the one with (0,0,0,1).
uint32_t vk_vertex_buffers (uint8_t vertex, uint16_t program)
{
	const uint16_t used = vk_more (program)->locations;
	const uint16_t *mask = vertices[vertex].bybinding;
	return (used & mask[0] ? 1u : 0u) | (used & mask[1] ? 2u : 0u) | (used & mask[2] ? 4u : 0u);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Blending and masks.

static VkColorBlendEquationEXT Same (VkBlendFactor from, VkBlendFactor to) { return (VkColorBlendEquationEXT) {from, to, VK_BLEND_OP_ADD, from, to, VK_BLEND_OP_ADD}; }

VkColorBlendEquationEXT vk_blend_equation (int blend, int target)
{
	VkColorBlendEquationEXT e = Same (VK_BLEND_FACTOR_ONE, VK_BLEND_FACTOR_ONE);
	switch (blend)
	{
	case QVK_BLEND_ALPHA:
		return Same (VK_BLEND_FACTOR_SRC_ALPHA, VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA);
	case QVK_BLEND_CANVAS:
		e = Same (VK_BLEND_FACTOR_SRC_ALPHA, VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA);
		e.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
		return e;
	case QVK_BLEND_PREMUL:
		return Same (VK_BLEND_FACTOR_ONE, VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA);
	case QVK_BLEND_ALPHA_ADD:
		return Same (VK_BLEND_FACTOR_SRC_ALPHA, VK_BLEND_FACTOR_ONE);
	case QVK_BLEND_MUL:
		return Same (VK_BLEND_FACTOR_ZERO, VK_BLEND_FACTOR_SRC_COLOR);
	case QVK_BLEND_MOD:
		return Same (VK_BLEND_FACTOR_DST_COLOR, VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA);
	case QVK_BLEND_MOD2X:
		return Same (VK_BLEND_FACTOR_DST_COLOR, VK_BLEND_FACTOR_SRC_COLOR);
	case QVK_BLEND_UNDER:
		return Same (VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA, VK_BLEND_FACTOR_ONE);
	case QVK_BLEND_REVSUB:
		e.colorBlendOp = e.alphaBlendOp = VK_BLEND_OP_REVERSE_SUBTRACT;
		return e;
	case QVK_BLEND_MIN:
		e.colorBlendOp = e.alphaBlendOp = VK_BLEND_OP_MIN;
		return e;
	case QVK_BLEND_MAX:
		e.colorBlendOp = e.alphaBlendOp = VK_BLEND_OP_MAX;
		return e;
	case QVK_BLEND_OIT:
		return target ? Same (VK_BLEND_FACTOR_ZERO, VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR) : e;
	default: // ADD
		return e;
	}
}

bool vk_blends (int blend, int target) { return blend == QVK_BLEND_OIT ? target < 2 : blend != QVK_BLEND_NONE && !target; }

// What a draw writes, four bits a target: the others are written by a draw that says so (OIT, QVK_MOTION), and none that the program doesn't give.
uint32_t vk_masks (const qvk_state *s, int colors)
{
	const uint32_t outputs = vk_more (s->program)->outputs;
	const uint32_t only = s->flags / QVK_ONLY_R & 15;
	uint32_t	   out = 0;
	int			   k;
	if (s->flags & QVK_NO_COLOR)
		return 0;
	for (k = 0; k < colors; k++)
		if (outputs >> k & 1 && (!k || s->flags & QVK_MOTION || (k == 1 && s->blend == QVK_BLEND_OIT)))
			out |= (k || !only ? 15 : only) << k * 4;
	return out;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Making one: on any thread.

static VkShaderModule Module (uint16_t program, int stage, uint32_t settings)
{
	VkShaderModuleCreateInfo info = {.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
	VkShaderModule			 out = VK_NULL_HANDLE;
	uint32_t				 size;
	info.pCode = vk_pack_code (program, stage, settings, &size);
	info.codeSize = size;
	vk_must (vkCreateShaderModule (vk.device, &info, NULL, &out), "vkCreateShaderModule");
	return out;
}

static int StepColors (const vk_stepshape *s)
{
	int k, n = 0;
	for (k = 0; k < 4; k++)
		if (s->color[k])
			n = k + 1;
	return n;
}

static VkResult MakeGraphics (entry_t *e, const VkSpecializationInfo *constants)
{
	const pkey_t			*k = &e->key;
	const vk_program		*p = &vk_programs (NULL)[k->program];
	const vk_program_more	*m = vk_more (k->program);
	const vertex_t			*v = &vertices[k->vertex];
	const vk_stepshape		*step = &e->shape.step[k->signature & 3];
	const int				 colors = StepColors (step);
	const uint32_t			 used = vk_vertex_buffers (k->vertex, k->program);
	VkPipelineShaderStageCreateInfo stages[2];
	VkVertexInputBindingDescription	  bindings[3];
	VkVertexInputAttributeDescription attributes[16];
	VkPipelineColorBlendAttachmentState blends[4];
	VkDynamicState			 dynamic[24] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_DEPTH_BIAS, VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE,
											VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK, VK_DYNAMIC_STATE_STENCIL_WRITE_MASK, VK_DYNAMIC_STATE_STENCIL_REFERENCE, VK_DYNAMIC_STATE_STENCIL_OP,
											VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE, VK_DYNAMIC_STATE_CULL_MODE, VK_DYNAMIC_STATE_FRONT_FACE, VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY,
											VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE, VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE, VK_DYNAMIC_STATE_DEPTH_COMPARE_OP};
	// The single-sample wound masks use the line diamond test to extend a skin island to its edge texels.
	// Keep the default lines on devices without bresenhamLines and for every other program.
	const VkPipelineRasterizationLineStateCreateInfoEXT lines = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_LINE_STATE_CREATE_INFO_EXT, .lineRasterizationMode = VK_LINE_RASTERIZATION_MODE_BRESENHAM_EXT};
	const bool woundlines = (k->flags & QVK_WIRE) && k->program >= QVK_WOUND_PAINT && k->program <= QVK_WOUND_PAINT_AT (2) &&
							vk_has (VK_EXT_LINE_RASTERIZATION_EXTENSION_NAME);
	const VkPipelineRasterizationProvokingVertexStateCreateInfoEXT provoking = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_PROVOKING_VERTEX_STATE_CREATE_INFO_EXT, .pNext = woundlines ? &lines : NULL,
		.provokingVertexMode = VK_PROVOKING_VERTEX_MODE_LAST_VERTEX_EXT};
	VkPipelineVertexInputStateCreateInfo   input = {.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO, .pVertexBindingDescriptions = bindings, .pVertexAttributeDescriptions = attributes};
	VkPipelineInputAssemblyStateCreateInfo assembly = {.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
													   .topology = k->lines ? VK_PRIMITIVE_TOPOLOGY_LINE_LIST : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST};
	VkPipelineViewportStateCreateInfo	   viewport = {.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO, .viewportCount = k->many ? 16 : 1, .scissorCount = k->many ? 16 : 1};
	VkPipelineRasterizationStateCreateInfo raster = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
													 .pNext = &provoking,
													 .depthClampEnable = (k->flags & QVK_DEPTH_CLAMP) != 0,
													 .polygonMode = k->flags & QVK_WIRE ? VK_POLYGON_MODE_LINE : VK_POLYGON_MODE_FILL,
													 .lineWidth = 1.f};
	VkPipelineMultisampleStateCreateInfo   samples = {.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
													  .rasterizationSamples = (VkSampleCountFlagBits) step->samples,
													  .sampleShadingEnable = k->shading != 0,
													  .minSampleShading = k->shading / 100.f,
													  .alphaToCoverageEnable = (k->flags & QVK_COVERAGE) != 0,
													  .alphaToOneEnable = vk_caps.alpha_to_one && (k->flags & QVK_COVERAGE) != 0};
	VkPipelineDepthStencilStateCreateInfo  depth = {.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
	VkPipelineColorBlendStateCreateInfo	   blend = {.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO, .attachmentCount = (uint32_t) colors, .pAttachments = blends};
	VkPipelineDynamicStateCreateInfo	   dynamics = {.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO, .dynamicStateCount = 15, .pDynamicStates = dynamic};
	VkGraphicsPipelineCreateInfo		   info = {.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
												   .pStages = stages,
												   .pVertexInputState = &input,
												   .pInputAssemblyState = &assembly,
												   .pViewportState = &viewport,
												   .pRasterizationState = &raster,
												   .pMultisampleState = &samples,
												   .pDepthStencilState = &depth,
												   .pColorBlendState = &blend,
												   .pDynamicState = &dynamics,
												   .layout = vk_layout (),
												   .renderPass = e->shape.renderpass,
												   .subpass = k->signature & 3};
	VkResult r;
	int		 i;

	for (i = 0; i < 2; i++)
		if (p->code[i])
			stages[info.stageCount++] = (VkPipelineShaderStageCreateInfo) {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
																		   .stage = i ? VK_SHADER_STAGE_FRAGMENT_BIT : VK_SHADER_STAGE_VERTEX_BIT,
																		   .module = Module (k->program, i, k->settings),
																		   .pName = "main",
																		   .pSpecializationInfo = constants};
	for (i = 0; i < 3; i++)
		if (used >> i & 1)
			bindings[input.vertexBindingDescriptionCount++] =
				(VkVertexInputBindingDescription) {(uint32_t) i, i < 2 ? v->stride[i] : 0, i < 2 && v->instanced[i] ? VK_VERTEX_INPUT_RATE_INSTANCE : VK_VERTEX_INPUT_RATE_VERTEX};
	for (i = 0; i < 16; i++)
		if (m->attributes[i])
			attributes[input.vertexAttributeDescriptionCount++] = (VkVertexInputAttributeDescription) {(uint32_t) i, v->binding[i], v->format[i], v->offset[i]};
	for (i = 0; i < colors; i++)
	{
		const VkColorBlendEquationEXT q = vk_blend_equation (k->blend, i);
		blends[i] = (VkPipelineColorBlendAttachmentState) {vk_blends (k->blend, i),	 q.srcColorBlendFactor, q.dstColorBlendFactor, q.colorBlendOp, q.srcAlphaBlendFactor,
														   q.dstAlphaBlendFactor, q.alphaBlendOp,			  k->masks >> i * 4 & 15u};
	}
	if (vk_caps.dynamic_blend && colors)
	{
		dynamic[dynamics.dynamicStateCount++] = VK_DYNAMIC_STATE_COLOR_BLEND_ENABLE_EXT;
		dynamic[dynamics.dynamicStateCount++] = VK_DYNAMIC_STATE_COLOR_BLEND_EQUATION_EXT;
		dynamic[dynamics.dynamicStateCount++] = VK_DYNAMIC_STATE_COLOR_WRITE_MASK_EXT;
	}
	if (e->shape.rate)
		dynamic[dynamics.dynamicStateCount++] = VK_DYNAMIC_STATE_FRAGMENT_SHADING_RATE_KHR;
	r = vkCreateGraphicsPipelines (vk.device, cache, 1, &info, NULL, &e->pipeline);
	for (i = 0; i < (int) info.stageCount; i++)
		vkDestroyShaderModule (vk.device, stages[i].module, NULL);
	return r;
}

static const VkSpecializationMapEntry constantmap[3] = {{0, 0, 4}, {1, 4, 4}, {2, 8, 4}}; // prelude.glsl's constants

static void Make (entry_t *e)
{
	const uint32_t						  values[3] = {e->key.planes, e->key.settings, e->key.flipped};
	const VkSpecializationInfo			  constants = {3, constantmap, sizeof (values), values};
	VkResult							  r;
	if (e->key.signature == COMPUTE)
	{
		VkComputePipelineCreateInfo info = {.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO, .layout = vk_layout ()};
		info.stage = (VkPipelineShaderStageCreateInfo) {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
														.stage = VK_SHADER_STAGE_COMPUTE_BIT,
														.module = Module (e->key.program, 0, e->key.settings),
														.pName = "main",
														.pSpecializationInfo = &constants};
		r = vkCreateComputePipelines (vk.device, cache, 1, &info, NULL, &e->pipeline);
		vkDestroyShaderModule (vk.device, info.stage.module, NULL);
	}
	else
		r = MakeGraphics (e, &constants);
	if (r < 0)
		Con_SafePrintf ("vk: the pipeline of \"%s\" can't be made: error %d\n", vk_programs (NULL)[e->key.program].name, (int) r);
	else
		vk_name (VK_OBJECT_TYPE_PIPELINE, (uint64_t) e->pipeline, vk_programs (NULL)[e->key.program].name);
	__atomic_add_fetch (&unsaved, 1, __ATOMIC_RELAXED);
	__atomic_store_n (&e->made, r < 0 ? FAILED : READY, __ATOMIC_RELEASE);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The driver's cache, in a file: a name of its own for each device, checked before it is given to the driver.

static cachehead_t CacheHead (const void *data, uint32_t size)
{
	VkPhysicalDeviceProperties2 p = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
	cachehead_t					h;
	uint64_t					hash = 14695981039346656037ull;
	uint32_t					i;
	vkGetPhysicalDeviceProperties2 (vk.gpu, &p);
	memset (&h, 0, sizeof (h));
	memcpy (h.magic, "QVPC", 4);
	h.version = 1;
	h.vendor = p.properties.vendorID;
	h.device = p.properties.deviceID;
	h.driver = p.properties.driverVersion;
	memcpy (h.uuid, p.properties.pipelineCacheUUID, sizeof (h.uuid));
	h.pack = vk_pack_hash ();
	h.size = size;
	for (i = 0; i < size; i++)
		hash = (hash ^ ((const byte *) data)[i]) * 1099511628211ull;
	h.hash = hash;
	return h;
}

bool vk_fresh; // qvk_init_desc.fresh

static void OpenCache (void)
{
	VkPipelineCacheCreateInfo info = {.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
	const int				  p = COM_CheckParm ("-vkcache");
	byte					 *data = NULL;
	FILE					 *f;
	cachepath[0] = 0;
	cachetaken = saving = false;
	unsaved = 0;
	savedsize = 0;
	saves = savefailures = unchanged = 0;
	savetime = 0;
	savedat = Sys_DoubleTime ();
	if (p && p + 1 < com_argc)
		q_strlcpy (cachepath, com_argv[p + 1], sizeof (cachepath));
	else if (com_numbasedirs && !COM_CheckParm ("-vkselftest"))
	{
		const char *base = com_basedirs[com_numbasedirs - 1];
		Sys_mkdir (va ("%s/cache", base));
		Sys_mkdir (va ("%s/cache/pipelines", base));
		q_snprintf (cachepath, sizeof (cachepath), "%s/cache/pipelines/%08x%s.bin", base, (unsigned) vk_hash (vk_caps.name, sizeof (vk_caps.name)), vk_on11 ? "_11" : "");
	}
	cachewrites = *cachepath && !COM_CheckParm ("-vkcacheread"); // (a test's child reads it and never writes it)
	f = *cachepath && !vk_fresh ? Sys_fopen (cachepath, "rb") : NULL; // (written anew: a file a driver crashes on is gone with it)
	if (f)
	{
		cachehead_t h, want;
		const char *why = "is cut short";
		if (fread (&h, sizeof (h), 1, f) == 1 && h.size < 1u << 30 && (data = (byte *) malloc (h.size + 1)) != NULL && fread (data, 1, h.size, f) == h.size)
		{
			want = CacheHead (data, h.size);
			why = memcmp (&h, &want, sizeof (h)) ? "is another driver's, other shaders' or broken" : NULL;
			if (!why)
			{
				info.initialDataSize = h.size;
				info.pInitialData = data;
				cachetaken = true;
				savedsize = h.size;
			}
		}
		fclose (f);
		Con_SafePrintf ("vk: the pipelines' file %s %s\n", cachepath, why ? why : va ("(%u KB) is taken", h.size >> 10));
	}
	vk_must (vkCreatePipelineCache (vk.device, &info, NULL, &cache), "vkCreatePipelineCache");
	free (data);
}

// Under another name first, so that nobody ever finds half a file. By one thread at a time; the others make pipelines meanwhile.
static bool SaveCache (void)
{
	const int	 count = __atomic_exchange_n (&unsaved, 0, __ATOMIC_RELAXED);
	const double start = Sys_DoubleTime ();
	size_t		 size = 0, room;
	byte		*data = NULL;
	VkResult	 r = VK_INCOMPLETE;
	int			 tries;
	bool		 good = false;
	if (!count || !cachewrites || vkGetPipelineCacheData (vk.device, cache, &size, NULL) < 0)
		return true;
	if (size == savedsize)
	{
		// A driver can keep returning just its header, even after compiling hundreds of pipelines.
		unchanged++;
		return true;
	}
	for (tries = 0; tries < 4 && r == VK_INCOMPLETE; tries++) // (it grows while we look)
	{
		free (data);
		room = size + size / 4 + (1u << 20);
		data = (byte *) malloc (room);
		if (!data)
			return false;
		size = room;
		r = vkGetPipelineCacheData (vk.device, cache, &size, data);
	}
	if (r == VK_SUCCESS)
	{
		char			  temp[MAX_OSPATH + 8];
		const cachehead_t h = CacheHead (data, (uint32_t) size);
		FILE			 *f;
		q_snprintf (temp, sizeof (temp), "%s.new", cachepath);
		f = Sys_fopen (temp, "wb");
		good = f && fwrite (&h, sizeof (h), 1, f) == 1 && fwrite (data, 1, size, f) == size;
		good = f && !fclose (f) && good;
		good = good && !Sys_ReplaceFile (temp, cachepath);
	}
	if (good)
	{
		savedsize = size;
		saves++;
	}
	else
	{ // somebody else may have it open for a moment: with the next one; a full disk stays full
		__atomic_add_fetch (&unsaved, count, __ATOMIC_RELAXED);
		if (++savefailures == 3)
			cachewrites = false;
	}
	free (data);
	savedat = Sys_DoubleTime ();
	savetime += savedat - start;
	return good;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The threads. Not the game's jobs: a compile takes up to a second, and those are made and remade as the game runs.

static bool NeedsSaving (void)
{
	const int n = __atomic_load_n (&unsaved, __ATOMIC_RELAXED);
	return n && (!waiting || n >= SAVE_COUNT || Sys_DoubleTime () >= savedat + SAVE_SECONDS);
}

static int SDLCALL Work (void *ctx)
{
	(void) ctx;
	SDL_SetThreadPriority (SDL_THREAD_PRIORITY_LOW);
	SDL_LockMutex (lock);
	for (;;)
	{
		entry_t *e = first;
		if (quitting)
			break;
		if (!e)
		{
			SDL_CondWait (more, lock);
			continue;
		}
		first = e->next;
		if (!first)
			last = NULL;
		running++;
		SDL_UnlockMutex (lock);
		Make (e);
		SDL_LockMutex (lock);
		running--;
		waiting--;
		SDL_CondBroadcast (done);
		// The file is written as they get done: a headset's first start makes them for a minute, and may be ended before that.
		while (!saving && !quitting && NeedsSaving ())
		{
			bool good;
			saving = true;
			SDL_UnlockMutex (lock);
			good = SaveCache ();
			SDL_LockMutex (lock);
			saving = false;
			SDL_CondBroadcast (done);
			if (!good)
				break;
		}
	}
	SDL_UnlockMutex (lock);
	return 0;
}

// Assemble a warm request on the render thread, then publish the whole
// list with a single lock. First draws selected by the current mode precede speculative
// work, in manifest order. No worker can see a partially linked list.
typedef struct {
	entry_t *head, *tail;
	int count;
} warm_list_t;

static void AppendWarm (warm_list_t *list, entry_t *e)
{
	if (list->tail)
		list->tail->next = e;
	else
		list->head = e;
	list->tail = e;
	list->count++;
}

static void QueueWarm (const warm_list_t *list, bool priority)
{
	if (!list->head)
		return;
	if (!numthreads && !quitting)
	{
		const int want = CLAMP (2, SDL_GetCPUCount () / (vk_on11 ? 1 : 2), vk_on11 ? 4 : MOST_THREADS);
		while (numthreads < want && (threads[numthreads] = SDL_CreateThread (Work, "pipelines", NULL)) != NULL)
			numthreads++;
	}
	if (quitting || !numthreads)
	{
		for (entry_t *e = list->head; e; e = e->next)
			Make (e);
		return;
	}
	SDL_LockMutex (lock);
	if (priority && first)
	{
		list->tail->next = first;
		first = list->head;
	}
	else
	{
		if (last)
			last->next = list->head;
		else
			first = list->head;
		last = list->tail;
	}
	waiting += list->count;
	SDL_CondBroadcast (more);
	SDL_UnlockMutex (lock);
}

// First use on the render thread. If work hasn't started yet, take it out of the
// prewarm queue and compile here, just as on a miss. Waiting for a low-priority worker
// to finish an unrelated pipeline first can stall a draw even on a cache hit.
static void Finish (entry_t *e)
{
	entry_t *before = NULL, *at;
	SDL_LockMutex (lock);
	for (at = first; at && at != e; at = at->next)
		before = at;
	if (at)
	{
		if (before)
			before->next = e->next;
		else
			first = e->next;
		if (last == e)
			last = before;
		running++;
		SDL_UnlockMutex (lock);
		Make (e);
		SDL_LockMutex (lock);
		running--;
		waiting--;
		SDL_CondBroadcast (done);
	}
	else
	{
		while (__atomic_load_n (&e->made, __ATOMIC_ACQUIRE) == WAITING)
			SDL_CondWait (done, lock);
	}
	SDL_UnlockMutex (lock);
}

int qvk_pipelines_left (void)
{
	int n;
	if (!lock)
		return 0;
	SDL_LockMutex (lock);
	n = waiting;
	SDL_UnlockMutex (lock);
	return n;
}

static void Drain (void)
{
	SDL_LockMutex (lock);
	while ((quitting ? running : waiting) || saving)
		SDL_CondWait (done, lock);
	SDL_UnlockMutex (lock);
}

uint32_t vk_pipelines_saves (double *seconds, uint32_t *skipped)
{
	Drain ();
	*skipped = unchanged;
	*seconds = savetime;
	return saves;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Finding them.

static entry_t **Slot (const pkey_t *k)
{
	uint32_t i = (uint32_t) vk_hash (k, sizeof (*k)) & (tablesize - 1);
	while (table[i] && memcmp (&table[i]->key, k, sizeof (*k)))
		i = (i + 1) & (tablesize - 1);
	return &table[i];
}

static entry_t *Enter (const pkey_t *k)
{
	entry_t **at, **old = table;
	uint32_t  i, size = tablesize;
	if (numentries * 2 >= tablesize)
	{
		tablesize = q_max (tablesize * 2, 1024u);
		table = (entry_t **) calloc (tablesize, sizeof (*table));
		for (i = 0; table && i < size; i++)
			if (old[i])
				*Slot (&old[i]->key) = old[i];
		free (old);
	}
	at = table ? Slot (k) : NULL;
	if (at && !*at)
	{
		*at = (entry_t *) calloc (1, sizeof (**at));
		numentries++;
		if (*at)
		{
			(*at)->key = *k;
			if (k->signature != COMPUTE)
				(*at)->shape = *vk_shape_of (k->signature);
		}
	}
	if (!at || !*at)
		Sys_Error ("vk_pipeline: out of memory");
	return *at;
}

// Why this program can't be drawn with these vertices; NULL: it can.
static const char *Unfit (const vk_program *p, const qvk_state *s)
{
	const vk_program_more *m = vk_more (s->program);
	int					   i;
	if (s->vertex >= QVK_V_COUNT || s->blend > QVK_BLEND_OIT || s->topology > QVK_LINES)
		return "its state has a number that there isn't";
	if (!(p->stages & VK_STAGE_VS))
		return "it is a compute program";
	if (m->uses & VK_USES_VIEWPORTS && !vk_caps.viewport_index)
		return "it writes gl_ViewportIndex, and this device can't (qvk_caps.viewport_index)";
	if (!(m->locations & ~vertices[s->vertex].have) && !((m->integers ^ vertices[s->vertex].whole) & m->locations))
		return NULL;
	// Only a malformed draw needs the exact location for diagnostics.
	for (i = 0; i < 16; i++)
		if (m->attributes[i])
		{
			if (!(vertices[s->vertex].have >> i & 1))
				return va ("it reads the vertices' attribute %d, which the layout %s hasn't", i, vertexnames[s->vertex]);
			if ((m->integers ^ vertices[s->vertex].whole) >> i & 1)
				return va ("it reads the vertices' attribute %d as %s, and the layout %s has it otherwise", i, m->attributes[i] & 0x10 ? "integers" : "floats", vertexnames[s->vertex]);
		}
	return NULL;
}

static bool HasCode (uint16_t program, const char *what)
{
	int				  count;
	const vk_program *p = vk_programs (&count);
	if (program && program < count && p[program].stages)
		return true;
	if (program && program < count)
		vk_error ("%s with \"%s\": this platform's shader pack has no code of it (`only pc` in programs.txt)", what, p[program].name);
	else
		vk_error ("%s with no program (%u)", what, program);
	return false;
}

static pkey_t KeyOf (const qvk_state *s, uint32_t signature, const vk_shape *shape, bool flipped, bool many, float shading, uint32_t settings)
{
	const vk_program_more *m = vk_more (s->program);
	const vk_stepshape	  *step = &shape->step[signature & 3];
	pkey_t				   k;
	memset (&k, 0, sizeof (k));
	k.signature = signature;
	k.settings = settings & m->settings;
	k.program = s->program;
	k.flags = s->flags & KEYED_FLAGS & (step->samples > 1 ? ~0 : ~QVK_COVERAGE);
	k.vertex = s->vertex;
	k.lines = s->topology == QVK_LINES;
	k.planes = s->planes & m->planes;
	k.flipped = flipped && m->uses & VK_USES_FLIPPED;
	k.many = many;
	if (step->samples > 1 && shading > 0.f && !(s->flags & QVK_NOT_PER_SAMPLE))
		k.shading = (uint8_t) CLAMP (1.f, shading * 100.f + 0.5f, 100.f);
	if (!vk_caps.dynamic_blend)
	{
		k.blend = s->blend;
		k.masks = (uint16_t) vk_masks (s, StepColors (step));
	}
	return k;
}

static VkPipeline Use (entry_t *e, const qvk_state *s, bool fresh, bool wait)
{
	if (fresh)
	{
		char text[600];
		if (record || !wait)
			Line (e, s, true, text, sizeof (text));
		if (record)
		{
			fprintf (record, "%s\n", text);
			fflush (record);
		}
		if (!wait)
		{
			missed++;
			Con_SafePrintf ("PIPELINE MISSED %s\n", text);
		}
		// A first use has to wait anyway. Reserve the low priority queue for prewarming.
		const double start = Sys_DoubleTime ();
		Make (e);
		firstUse.made++;
		firstUse.makeMs += (Sys_DoubleTime () - start) * 1000.;
	}
	if (__atomic_load_n (&e->made, __ATOMIC_ACQUIRE) == WAITING)
	{
		const double start = Sys_DoubleTime ();
		Finish (e);
		firstUse.waited++;
		const double ms = (Sys_DoubleTime () - start) * 1000.;
		firstUse.waitMs += ms;
		if (logWaits)
		{
			char text[600];
			Line (e, s, true, text, sizeof (text));
			Con_SafePrintf ("PIPELINE WAIT %.3f ms %s\n", ms, text);
		}
	}
	return e->pipeline;
}

VkPipeline vk_pipeline (const qvk_cmd *c, const qvk_state *s)
{
	const vk_stream_state *st = &vk_states[c->stream];
	const vk_shape		  *shape = vk_shape_of (c->signature);
	entry_t				  *e;
	uint32_t			   before = numentries;
	pkey_t				   k;
	const char			  *why;
	if (!HasCode (s->program, "a draw"))
		return VK_NULL_HANDLE;
	why = Unfit (&vk_programs (NULL)[s->program], s);
	if (!why && vk_more (s->program)->uses & VK_USES_TILE && !shape->step[c->signature & 3].reads)
		why = "it reads the tile, and this step has no tile_reads";
	if (why)
	{
		vk_error ("pass \"%s\": a draw with \"%s\": %s", c->chain[c->step].name, vk_programs (NULL)[s->program].name, why);
		return VK_NULL_HANDLE;
	}
	k = KeyOf (s, c->signature, shape, st->flipped, st->numviewports > 1, c->chain[c->step].sample_shading, word);
	e = Enter (&k);
	return Use (e, s, numentries != before, patient);
}

VkPipeline vk_compute (uint16_t program)
{
	const uint32_t before = numentries;
	pkey_t		   k;
	entry_t		  *e;
	if (!HasCode (program, "a dispatch"))
		return VK_NULL_HANDLE;
	if (!(vk_programs (NULL)[program].stages & VK_STAGE_CS))
	{
		vk_error ("a dispatch with \"%s\", which draws", vk_programs (NULL)[program].name);
		return VK_NULL_HANDLE;
	}
	memset (&k, 0, sizeof (k));
	k.signature = COMPUTE;
	k.program = program;
	k.settings = word & vk_more (program)->settings;
	e = Enter (&k);
	return Use (e, NULL, numentries != before, patient);
}

void qvk_constants (uint32_t settings)
{
	if (settings == word)
		return;
	word = settings;
	vk_pipelines_epoch++;
}

uint32_t vk_settings_word (void) { return word; }
bool	 vk_pipelines_patient (bool on)
{
	const bool was = patient;
	patient = on;
	return was;
}
uint32_t vk_pipelines_missed (void) { return missed; }
bool	 vk_pipelines_cached (void) { return cachetaken; }

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The warm list: pipelines.txt's text (its head has the grammar), of which the lines of one group are made; group NULL: all.

static int NameOf (const char *const *names, int count, const char *text, size_t length)
{
	int i;
	for (i = 0; i < count; i++)
		if (strlen (names[i]) == length && !strncmp (names[i], text, length))
			return i;
	return -1;
}

static int FormatOf (const char *text, size_t length)
{
	size_t i;
	if (length == 1 && *text == '-')
		return QVK_FMT_NONE;
	for (i = 0; i < countof (formatnames); i++)
		if (strlen (formatnames[i].name) == length && !strncmp (formatnames[i].name, text, length))
			return formatnames[i].format;
	return -1;
}

static size_t Span (const char *text, const char *ends) { return strcspn (text, ends); }

// "scene:RGBA16F+RG8/D32FS8/x4/v2", a chain's steps with '>' between them. False: something in it that there isn't.
static bool ReadPass (const char *p, vk_shape *shape, int *step, float *shading, bool *flipped, bool *many)
{
	int s = 0, k;
	memset (shape, 0, sizeof (*shape));
	*step = 0;
	*shading = 0.f;
	*flipped = *many = false;
	shape->steps = shape->views = 1;
	p = strchr (p, ':');
	if (!p)
		return false;
	p++;
	if (!strncmp (p, "window", 6)) // the picture that is presented
	{
		shape->step[0].color[0] = QVK_RGBA8;
		p += 6;
	}
	else
		goto formats;
	for (;;)
	{
		size_t n;
		if (*p == '>')
		{
			if (++s == 4)
				return false;
			shape->steps++;
			p++;
		formats:
			for (k = 0; k < 4; k++)
			{
				n = Span (p, "+/");
				if (FormatOf (p, n) < 0)
					return false;
				shape->step[s].color[k] = (uint8_t) FormatOf (p, n);
				p += n;
				if (*p != '+')
					break;
				p++;
			}
			if (*p++ != '/')
				return false;
			n = Span (p, "/>");
			if (FormatOf (p, n) < 0)
				return false;
			shape->step[s].depth = (uint8_t) FormatOf (p, n);
			p += n;
			continue;
		}
		if (!*p)
			break;
		if (*p++ != '/')
			return false;
		n = Span (p, "/>");
		if (*p == 'x')
			shape->step[s].samples = (uint8_t) atoi (p + 1);
		else if (!strncmp (p, "viewports", n))
			*many = true;
		else if (*p == 'v')
			shape->views = (uint8_t) atoi (p + 1);
		else if (!strncmp (p, "map", n))
			shape->map = 1;
		else if (!strncmp (p, "rate", n))
			shape->rate = VK_RATE_ANY;
		else if (*p == 'r')
			shape->step[s].reads = (uint8_t) strtoul (p + 1, NULL, 16);
		else if (*p == 'e')
			shape->step[s].resolves = (uint8_t) strtoul (p + 1, NULL, 16);
		else if (!strncmp (p, "step", 4))
			*step = atoi (p + 4);
		else if (!strncmp (p, "shading", 7))
			*shading = (float) atoi (p + 7) / 100.f;
		else if (!strncmp (p, "flipped", n))
			*flipped = true;
		else
			return false;
		p += n;
	}
	for (k = 0; k < shape->steps; k++)
		if (!shape->step[k].samples || shape->step[k].samples > vk_caps.max_samples)
			return false;
	return *step < shape->steps && shape->views <= 2;
}

static bool ReadState (const char *p, const char *planes, qvk_state *s)
{
	size_t n = Span (p, "|");
	int	   k = NameOf (blendnames, countof (blendnames), p, n);
	memset (s, 0, sizeof (*s));
	if (k < 0 || !p[n])
		return false;
	s->blend = (uint8_t) k;
	p += n + 1;
	n = Span (p, "|");
	if (!strncmp (p, "NO_COLOR", 8))
		s->flags |= QVK_NO_COLOR;
	else if (n != 4 || strncmp (p, "RGBA", 4))
		for (k = 0; k < (int) n; k++)
			s->flags |= p[k] == 'R' ? QVK_ONLY_R : p[k] == 'G' ? QVK_ONLY_G : p[k] == 'B' ? QVK_ONLY_B : p[k] == 'A' ? QVK_ONLY_A : 0;
	p += n + 1;
	while (*p && *p != '|')
	{
		n = Span (p, "+|");
		for (k = 0; k < (int) countof (flagnames); k++)
			if (strlen (flagnames[k].name) == n && !strncmp (flagnames[k].name, p, n))
				s->flags |= flagnames[k].flag;
		p += n + (p[n] == '+');
	}
	if (!*p)
		return false;
	p++;
	n = Span (p, "|");
	k = NameOf (vertexnames, countof (vertexnames), p, n);
	if (k < 0 || !p[n])
		return false;
	s->vertex = (uint8_t) k;
	p += n + 1;
	if (strcmp (p, "TRIANGLES") && strcmp (p, "LINES")) // (GL's points: they are quads here)
		return false;
	s->topology = *p == 'L' ? QVK_LINES : QVK_TRIANGLES;
	for (; *planes; planes++)
		if (*planes >= '0' && *planes <= '7')
			s->planes |= 1u << (*planes - '0');
	return true;
}

// Both versions can occur in a desktop pass, e.g. when switching weapons.
// The opaque shader uses the same vertex layout, pass and specialization bits.
static uint16_t OpaqueAlias (uint16_t program)
{
	if (program >= QVK_ALIAS && program < QVK_ALIAS_AT (1, 0, 0, 0))
		for (int mode = 0; mode < 3; mode++)
			for (int pose = 0; pose < 3; pose++)
				if (program == QVK_ALIAS_AT (0, mode, 0, pose))
					return QVK_ALIAS_OPAQUE_AT (mode, pose);
	return 0;
}

static void Warm (const char *list, const char *group, int samples, bool halfMotion)
{
	warm_list_t active = {0}, pending = {0};
	int unknown = 0, odd = 0, had = 0;
	double start = Sys_DoubleTime ();
	while (list && *list)
	{
		const size_t length = strcspn (list, "\r\n");
		char		 line[768], *words[7], *p = line;
		int			 count = 0;
		uint16_t	 program;
		uint32_t	 before = numentries, settings;
		pkey_t		 k;
		// Copy this line only. strlcpy would walk the entire remainder for its return value.
		const size_t copied = q_min (sizeof (line) - 1, length);
		memcpy (line, list, copied);
		line[copied] = 0;
		list += length;
		list += strspn (list, "\r\n");
		line[strcspn (line, "#")] = 0;
		while (count < 7)
		{
			p += strspn (p, " \t");
			if (!*p)
				break;
			words[count++] = p;
			p += strcspn (p, " \t");
			if (*p)
				*p++ = 0;
		}
		if (count < 6 || (group && strcmp (words[0], group)) || (halfMotion && !strstr (words[5], "+RGBA32F/")))
			continue;
		// The first step determines the scene sample count, even when a
		// later step resolves into a single-sampled output. Filter before
		// doing any program lookups or creating compatible render passes.
		if (samples)
		{
			const char *x = strstr (words[5], "/x");
			if (samples != (x ? atoi (x + 2) : 1))
				continue;
		}
		for (p = words[1]; *p; p++) // world[MODE=1,MARKS=0] is "world MODE=1 MARKS=0"
			if (*p == '[' || *p == ',')
				*p = ' ';
			else if (*p == ']')
				*p-- = 0;
		program = vk_pack_find (words[1]);
		if (!program)
		{
			unknown++; // a program that isn't ported yet, or the other platform's
			continue;
		}
		bool priority = count == 7 && !strcmp (words[6], "first");
		settings = (uint32_t) strtoul (words[2], NULL, 0);
		if (!strcmp (words[5], "dispatch"))
		{
			if (!(vk_programs (NULL)[program].stages & VK_STAGE_CS))
			{
				odd++;
				continue;
			}
			memset (&k, 0, sizeof (k));
			k.signature = COMPUTE;
			k.program = program;
			k.settings = settings & vk_more (program)->settings;
		}
		else
		{
			vk_shape  shape;
			qvk_state s;
			int		  step;
			float	  shading;
			bool	  flipped, many;
			uint32_t  signature;
			if (!ReadState (words[4], words[3], &s) || !ReadPass (words[5], &shape, &step, &shading, &flipped, &many))
			{
				odd++;
				continue;
			}
			s.program = program;
			if (halfMotion)
			{
				if (shape.step[0].color[1] != QVK_RGBA32F)
					continue;
				shape.step[0].color[1] = QVK_RGBA16F;
			}
			if (shape.map && vk_on11 && vk_caps.rate_image) // (-vkrates: the headset's lines)
			{
				shape.map = 0;
				shape.rate = VK_RATE_ANY;
			}
			if (Unfit (&vk_programs (NULL)[program], &s) || (vk_more (program)->uses & VK_USES_TILE && !shape.step[step].reads) || (many && !vk_caps.viewport_index) || (shape.map && (!vk_on11 || !vk_caps.foveation)) || (shape.rate && !vk_caps.rate_image))
			{
				odd++;
				continue;
			}
			signature = vk_shape_find (&shape) | (uint32_t) step;
			if (!vk_shape_of (signature)->renderpass)
			{
				odd++;
				continue;
			}
			// The headset can reach its first portal or split view while optional layouts are
			// still compiling. Prefer foveated stereo and direct eye passes to single-view intermediates.
			if (vk_on11 && (shape.map || shape.rate) && (shape.views > 1 || shape.step[0].color[0] == QVK_RGBA8))
				priority = true;
			k = KeyOf (&s, signature, vk_shape_of (signature), flipped, many, shading, settings);
		}
		{
			warm_list_t *batch = priority ? &active : &pending;
			entry_t *e = Enter (&k);
			if (numentries == before)
				had++;
			else
				AppendWarm (batch, e);
			// Opaque models and the carved world use the same states as their regular shaders.
			const uint16_t opaque = !vk_caps.tiler && k.blend == QVK_BLEND_NONE ? OpaqueAlias (program) : 0;
			if (opaque || (vk_more (program)->settings & ~k.settings & QVK_SET_WORLD_CARVED))
			{
				before = numentries;
				if (opaque)
					k.program = opaque;
				else
					k.settings |= QVK_SET_WORLD_CARVED;
				e = Enter (&k);
				if (numentries != before)
					AppendWarm (batch, e);
			}
		}
	}
	QueueWarm (&active, true);
	QueueWarm (&pending, false);
	Con_SafePrintf ("vk: %d pipelines are being made (%s; %d are there already, %d lines name no program of this pack, %d a state or pass that this device hasn't), %.1f ms\n", pending.count + active.count,
					group ? group : "all groups", had, unknown, odd, (Sys_DoubleTime () - start) * 1000.0);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void qvk_pipelines_warm (const char *list, const char *group, int samples)
{
	Warm (list, group, samples, false);
}

void qvk_pipelines_warm_half_motion (const char *list)
{
	Warm (list, vk_caps.tiler ? "quest" : "play", 1, true);
}

static void Destroy (uint64_t a, uint64_t b)
{
	(void) b;
	vkDestroyPipeline (vk.device, (VkPipeline) a, NULL);
}

bool vk_pipelines_reload (const char *path)
{
	const bool own = vk_pack_own_textures ();
	uint32_t   i, dropped = 0;
	entry_t	 **old = table;
	uint32_t   size = tablesize;
	Drain (); // (they read the pack)
	if (!vk_pack_load (path))
		return false;
	if (own != vk_pack_own_textures ())
		Sys_Error ("%s has its textures %s: start with -vkpack", path, own ? "in the table" : "in a set of their own");
	table = (entry_t **) calloc (q_max (tablesize, 1u), sizeof (*table));
	if (!table)
		Sys_Error ("vk_pipeline: out of memory");
	numentries = 0;
	for (i = 0; i < size; i++)
	{
		if (!old[i])
			continue;
		if (vk_pack_changed (old[i]->key.program))
		{
			vk_defer (Destroy, (uint64_t) old[i]->pipeline, 0);
			free (old[i]);
			dropped++;
			continue;
		}
		*Slot (&old[i]->key) = old[i];
		numentries++;
	}
	free (old);
	vk_pipelines_epoch++;
	Con_SafePrintf ("vk: %s is taken, %u pipelines are out of date\n", path, dropped);
	return true;
}

void vk_pipelines_open (void)
{
	const int p = COM_CheckParm ("-vkrecordpipelines");
	ReadLayouts ();
	lock = SDL_CreateMutex ();
	more = SDL_CreateCond ();
	done = SDL_CreateCond ();
	quitting = false;
	running = 0;
	missed = 0;
	memset (&firstUse, 0, sizeof (firstUse));
	record = p && p + 1 < com_argc ? Sys_fopen (com_argv[p + 1], "a") : NULL;
	patient = p || COM_CheckParm ("-vkselftest");
	logWaits = COM_CheckParm ("-vkpipelinewaits") != 0;
	vk_pipelines_epoch++;
	OpenCache ();
}

// The game is closing: the threads begin nothing any more, and what they are at (they have low priority) no longer runs behind
// everything else on a full PC.
void qvk_pipelines_stop (void)
{
	if (!lock || quitting)
		return;
	SDL_LockMutex (lock);
	quitting = true;
	stopped = Sys_DoubleTime ();
	SDL_CondBroadcast (more);
	SDL_UnlockMutex (lock);
	VR_ThreadsNormalPriority ();
}

// The file written, and at most QUIT_SECONDS from the stop waited for the compiles. How many still run: while there is one,
// nothing that it uses may be destroyed, and no call ends it.
int vk_pipelines_finish (void)
{
	int	   left, ms;
	double until;
	qvk_pipelines_stop ();
	until = stopped + QUIT_SECONDS;
	SDL_LockMutex (lock);
	while (saving || (running && Sys_DoubleTime () < until)) // (a thread that writes the file: two would write the same one)
	{
		ms = (int) ((until - Sys_DoubleTime ()) * 1000.0) + 1;
		SDL_CondWaitTimeout (done, lock, (uint32_t) CLAMP (1, ms, 1000));
	}
	left = running;
	SDL_UnlockMutex (lock);
	SaveCache (); // (beside a compile too: the driver guards its cache itself, vkCreatePipelineCache's flags being 0)
	return left;
}

void vk_pipelines_close (void) // the device is idle
{
	uint32_t i;
	qvk_pipelines_stop ();
	for (i = 0; i < (uint32_t) numthreads; i++)
		SDL_WaitThread (threads[i], NULL);
	SaveCache ();
	numthreads = waiting = 0;
	first = last = NULL;
	for (i = 0; i < tablesize; i++)
		if (table[i])
		{
			vkDestroyPipeline (vk.device, table[i]->pipeline, NULL);
			free (table[i]);
		}
	free (table);
	table = NULL;
	tablesize = numentries = 0;
	vkDestroyPipelineCache (vk.device, cache, NULL);
	cache = VK_NULL_HANDLE;
	SDL_DestroyMutex (lock);
	SDL_DestroyCond (more);
	SDL_DestroyCond (done);
	lock = NULL;
	more = done = NULL;
	if (record)
		fclose (record);
	record = NULL;
}
