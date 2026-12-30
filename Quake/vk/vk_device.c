// Quake/vk/vk_device.c -- instance, device, queues, and what the device must have: one table for the PC's Vulkan 1.3 and for the
// 1.1 device with extensions by name that every Quest is asked for (and a PC with -vkmobile). DESIGN.md, section 8.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "../platform.h"
#include "vk_core.h"
#include "vk_pacer.h"
#include "vk_pack.h"
#include "../vr/vr_api_runtime.h" // (VR_TimeQuitMark)
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#include <SDL2/SDL_vulkan.h>
#else
#include "SDL.h"
#include "SDL_vulkan.h"
#endif
#ifdef __ANDROID__
#include <dlfcn.h>
#endif

#define VK_FN(name) PFN_##name name;
#include "vk_functions.inc"
#undef VK_FN

qvk_native			   vk;
qvk_caps			   vk_caps;
VkPhysicalDeviceLimits vk_limits;
bool				   vk_validating, vk_named, vk_on11, vk_lost, vk_lose_planted;
uint32_t			   vk_tablemax;

static SDL_mutex		*queuelock, *messagelock;
static qvk_device_hooks	 hooks[8];
static int				 numhooks;
static VkDebugUtilsMessengerEXT messenger;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The table: what is asked for, and nothing else is (PROBES.md, 3: one feature too many made geometry cost x1.37 on the Quest).

typedef enum { NEED, MAY, STORE_NONE /* one of these is needed: they give the same STORE_OP_NONE */ } need_t;
enum { ON_PC = 1, ON_11 = 2, ON_ALL = 3 }; // which device asks: what a PC alone may have is hidden from -vkmobile here

typedef struct {
	const char *name;
	uint32_t	core; // in the core from this version on; 0: never
	need_t		need;
	int			where;
	bool		window; // only with a window
	bool		ngx;    // vendor features on the Windows desktop only
} extension_t;

static const extension_t extensions[] = {
	{VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME, VK_API_VERSION_1_3, NEED, ON_ALL},
	{VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME, VK_API_VERSION_1_2, NEED, ON_ALL},
	{VK_KHR_CREATE_RENDERPASS_2_EXTENSION_NAME, VK_API_VERSION_1_2, NEED, ON_ALL},
	{VK_KHR_DEPTH_STENCIL_RESOLVE_EXTENSION_NAME, VK_API_VERSION_1_2, NEED, ON_ALL},
	{VK_KHR_COPY_COMMANDS_2_EXTENSION_NAME, VK_API_VERSION_1_3, NEED, ON_ALL},
	{VK_KHR_UNIFORM_BUFFER_STANDARD_LAYOUT_EXTENSION_NAME, VK_API_VERSION_1_2, NEED, ON_ALL},
	{VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME, VK_API_VERSION_1_2, NEED, ON_ALL},
	{VK_EXT_SCALAR_BLOCK_LAYOUT_EXTENSION_NAME, VK_API_VERSION_1_2, NEED, ON_ALL},
	{VK_EXT_HOST_QUERY_RESET_EXTENSION_NAME, VK_API_VERSION_1_2, NEED, ON_ALL},
	{VK_EXT_EXTENDED_DYNAMIC_STATE_EXTENSION_NAME, VK_API_VERSION_1_3, NEED, ON_ALL},
	{VK_EXT_EXTENDED_DYNAMIC_STATE_2_EXTENSION_NAME, VK_API_VERSION_1_3, NEED, ON_ALL},
	{VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME, 0, NEED, ON_PC},
	{VK_EXT_PROVOKING_VERTEX_EXTENSION_NAME, 0, NEED, ON_ALL},
	{VK_QCOM_RENDER_PASS_STORE_OPS_EXTENSION_NAME, VK_API_VERSION_1_3, STORE_NONE, ON_ALL},
	{VK_EXT_LOAD_STORE_OP_NONE_EXTENSION_NAME, VK_API_VERSION_1_3, STORE_NONE, ON_ALL},
	{VK_KHR_LOAD_STORE_OP_NONE_EXTENSION_NAME, VK_API_VERSION_1_3, STORE_NONE, ON_ALL},
	{VK_EXT_DEVICE_FAULT_EXTENSION_NAME, 0, MAY, ON_ALL},
	{VK_EXT_LINE_RASTERIZATION_EXTENSION_NAME, 0, MAY, ON_ALL},
	{VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME, 0, MAY, ON_11},
	{VK_EXT_FRAGMENT_DENSITY_MAP_2_EXTENSION_NAME, 0, MAY, ON_11},
	{VK_QCOM_FRAGMENT_DENSITY_MAP_OFFSET_EXTENSION_NAME, 0, MAY, ON_11},
	{VK_QCOM_TILE_PROPERTIES_EXTENSION_NAME, 0, MAY, ON_11},
	{VK_EXT_SHADER_VIEWPORT_INDEX_LAYER_EXTENSION_NAME, 0, MAY, ON_PC}, // (in 1.2's core as a feature of a struct that 1.1 hasn't: by name)
	{VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME, 0, MAY, ON_PC},
	{VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME, 0, MAY, ON_PC},
	{VK_KHR_SWAPCHAIN_EXTENSION_NAME, 0, NEED, ON_ALL, true},
	{VK_KHR_EXTERNAL_MEMORY_EXTENSION_NAME, 0, MAY, ON_PC},
	{VK_KHR_EXTERNAL_SEMAPHORE_EXTENSION_NAME, 0, MAY, ON_PC},
	{VK_KHR_EXTERNAL_FENCE_EXTENSION_NAME, 0, MAY, ON_PC},
	{VK_KHR_DEDICATED_ALLOCATION_EXTENSION_NAME, 0, MAY, ON_PC},
	{VK_KHR_GET_MEMORY_REQUIREMENTS_2_EXTENSION_NAME, 0, MAY, ON_PC},
#ifdef _WIN32
	{"VK_KHR_external_memory_win32", 0, MAY, ON_PC},
	{"VK_KHR_win32_keyed_mutex", 0, MAY, ON_PC},
	{"VK_KHR_external_semaphore_win32", 0, MAY, ON_PC},
	{"VK_KHR_external_fence_win32", 0, MAY, ON_PC},
#else
	{VK_KHR_EXTERNAL_MEMORY_FD_EXTENSION_NAME, 0, MAY, ON_PC},
	{VK_KHR_EXTERNAL_SEMAPHORE_FD_EXTENSION_NAME, 0, MAY, ON_PC},
	{VK_KHR_EXTERNAL_FENCE_FD_EXTENSION_NAME, 0, MAY, ON_PC},
#endif
	{VK_EXT_HDR_METADATA_EXTENSION_NAME, 0, MAY, ON_PC, true},
	{VK_KHR_PRESENT_ID_EXTENSION_NAME, 0, MAY, ON_PC, true},
	{VK_NV_LOW_LATENCY_2_EXTENSION_NAME, 0, MAY, ON_PC, true},
#ifdef _WIN32
	{VK_NVX_BINARY_IMPORT_EXTENSION_NAME, 0, MAY, ON_PC, false, true},
	{VK_NVX_IMAGE_VIEW_HANDLE_EXTENSION_NAME, 0, MAY, ON_PC, false, true},
	{VK_KHR_BUFFER_DEVICE_ADDRESS_EXTENSION_NAME, 0, MAY, ON_PC, false, true},
#endif
};

// Each extension's own struct, on both versions: VkPhysicalDeviceVulkan12Features and its kin don't exist for a 1.1 device.
typedef struct {
	VkPhysicalDeviceFeatures2							core;
	VkPhysicalDeviceMultiviewFeatures					multiview;
	VkPhysicalDeviceShaderDrawParametersFeatures		drawparameters;
	VkPhysicalDeviceSynchronization2Features			sync2;
	VkPhysicalDeviceTimelineSemaphoreFeatures			timeline;
	VkPhysicalDeviceUniformBufferStandardLayoutFeatures standardlayout;
	VkPhysicalDeviceDescriptorIndexingFeatures			indexing;
	VkPhysicalDeviceScalarBlockLayoutFeatures			scalar;
	VkPhysicalDeviceHostQueryResetFeatures				queryreset;
	VkPhysicalDeviceExtendedDynamicStateFeaturesEXT		dynamic1;
	VkPhysicalDeviceExtendedDynamicState2FeaturesEXT	dynamic2;
	VkPhysicalDeviceLineRasterizationFeaturesEXT		lines;
	VkPhysicalDeviceProvokingVertexFeaturesEXT			provoking;
	VkPhysicalDeviceFaultFeaturesEXT					fault;
	VkPhysicalDeviceFragmentDensityMapFeaturesEXT		density;
	VkPhysicalDeviceFragmentDensityMap2FeaturesEXT		density2;
	VkPhysicalDeviceFragmentDensityMapOffsetFeaturesEXT densityoffset;
	VkPhysicalDeviceTilePropertiesFeaturesQCOM			tileproperties;
	VkPhysicalDeviceExtendedDynamicState3FeaturesEXT	dynamic3;
	VkPhysicalDeviceFragmentShadingRateFeaturesKHR		shadingrate;
	VkPhysicalDevicePresentIdFeaturesKHR presentid;
	VkPhysicalDeviceBufferDeviceAddressFeatures address;
} features_t;

typedef struct {
	const char	   *extension; // NULL: core 1.1
	bool			only11;	   // its struct belongs to the extension: a 1.3 device has it without asking
	VkStructureType type;
	size_t			offset;
} struct_t;

#define ROW(extension, only11, type, member) {extension, only11, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_##type, offsetof (features_t, member)}
static const struct_t structs[] = {
	ROW (VK_KHR_PRESENT_ID_EXTENSION_NAME, false, PRESENT_ID_FEATURES_KHR, presentid),
	ROW (VK_KHR_BUFFER_DEVICE_ADDRESS_EXTENSION_NAME, false, BUFFER_DEVICE_ADDRESS_FEATURES, address),
	ROW (NULL, false, MULTIVIEW_FEATURES, multiview),
	ROW (NULL, false, SHADER_DRAW_PARAMETERS_FEATURES, drawparameters),
	ROW (VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME, false, SYNCHRONIZATION_2_FEATURES, sync2),
	ROW (VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME, false, TIMELINE_SEMAPHORE_FEATURES, timeline),
	ROW (VK_KHR_UNIFORM_BUFFER_STANDARD_LAYOUT_EXTENSION_NAME, false, UNIFORM_BUFFER_STANDARD_LAYOUT_FEATURES, standardlayout),
	ROW (VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME, false, DESCRIPTOR_INDEXING_FEATURES, indexing),
	ROW (VK_EXT_SCALAR_BLOCK_LAYOUT_EXTENSION_NAME, false, SCALAR_BLOCK_LAYOUT_FEATURES, scalar),
	ROW (VK_EXT_HOST_QUERY_RESET_EXTENSION_NAME, false, HOST_QUERY_RESET_FEATURES, queryreset),
	ROW (VK_EXT_EXTENDED_DYNAMIC_STATE_EXTENSION_NAME, true, EXTENDED_DYNAMIC_STATE_FEATURES_EXT, dynamic1),
	ROW (VK_EXT_EXTENDED_DYNAMIC_STATE_2_EXTENSION_NAME, true, EXTENDED_DYNAMIC_STATE_2_FEATURES_EXT, dynamic2),
	ROW (VK_EXT_LINE_RASTERIZATION_EXTENSION_NAME, false, LINE_RASTERIZATION_FEATURES_EXT, lines),
	ROW (VK_EXT_PROVOKING_VERTEX_EXTENSION_NAME, false, PROVOKING_VERTEX_FEATURES_EXT, provoking),
	ROW (VK_EXT_DEVICE_FAULT_EXTENSION_NAME, false, FAULT_FEATURES_EXT, fault),
	ROW (VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME, false, FRAGMENT_DENSITY_MAP_FEATURES_EXT, density),
	ROW (VK_EXT_FRAGMENT_DENSITY_MAP_2_EXTENSION_NAME, false, FRAGMENT_DENSITY_MAP_2_FEATURES_EXT, density2),
	ROW (VK_QCOM_FRAGMENT_DENSITY_MAP_OFFSET_EXTENSION_NAME, false, FRAGMENT_DENSITY_MAP_OFFSET_FEATURES_EXT, densityoffset),
	ROW (VK_QCOM_TILE_PROPERTIES_EXTENSION_NAME, false, TILE_PROPERTIES_FEATURES_QCOM, tileproperties),
	ROW (VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME, false, EXTENDED_DYNAMIC_STATE_3_FEATURES_EXT, dynamic3),
	ROW (VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME, false, FRAGMENT_SHADING_RATE_FEATURES_KHR, shadingrate),
};
#undef ROW

typedef struct {
	const char *name, *extension; // NULL: core 1.1's
	size_t		offset;
	need_t		need;
	int			where;
} feature_t;

#define CORE(name, need, where)				{#name, NULL, offsetof (features_t, core.features.name), need, where}
#define OWN(extension, member, name, need)	{#name, extension, offsetof (features_t, member.name), need, ON_ALL}
static const feature_t features[] = {
	OWN (VK_KHR_PRESENT_ID_EXTENSION_NAME, presentid, presentId, MAY),
	OWN (VK_KHR_BUFFER_DEVICE_ADDRESS_EXTENSION_NAME, address, bufferDeviceAddress, MAY),
	CORE (shaderStorageImageExtendedFormats, NEED, ON_ALL),
	CORE (multiDrawIndirect, NEED, ON_ALL),
	CORE (drawIndirectFirstInstance, NEED, ON_ALL),
	CORE (independentBlend, NEED, ON_ALL),
	CORE (depthClamp, NEED, ON_ALL),
	CORE (fillModeNonSolid, NEED, ON_ALL),
	CORE (sampleRateShading, NEED, ON_ALL),
	CORE (samplerAnisotropy, NEED, ON_ALL),
	CORE (shaderClipDistance, NEED, ON_ALL),
	CORE (alphaToOne, MAY, ON_ALL),
	CORE (geometryShader, NEED, ON_ALL), // (gl_PrimitiveID in fragment shaders)
	CORE (fragmentStoresAndAtomics, NEED, ON_ALL),
	CORE (vertexPipelineStoresAndAtomics, NEED, ON_ALL),
	CORE (multiViewport, MAY, ON_PC),
	CORE (occlusionQueryPrecise, MAY, ON_ALL),
	CORE (pipelineStatisticsQuery, MAY, ON_ALL),
	OWN (NULL, multiview, multiview, NEED),
	OWN (NULL, drawparameters, shaderDrawParameters, NEED),
	OWN (VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME, sync2, synchronization2, NEED),
	OWN (VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME, timeline, timelineSemaphore, NEED),
	OWN (VK_KHR_UNIFORM_BUFFER_STANDARD_LAYOUT_EXTENSION_NAME, standardlayout, uniformBufferStandardLayout, NEED),
	CORE (shaderSampledImageArrayDynamicIndexing, NEED, ON_ALL), // (the texture table's index is never a constant)
	OWN (VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME, indexing, shaderSampledImageArrayNonUniformIndexing, NEED),
	OWN (VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME, indexing, descriptorBindingSampledImageUpdateAfterBind, NEED),
	OWN (VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME, indexing, descriptorBindingUpdateUnusedWhilePending, NEED), // (the table gets places while frames that don't use them run)
	OWN (VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME, indexing, descriptorBindingPartiallyBound, NEED),
	OWN (VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME, indexing, runtimeDescriptorArray, NEED),
	OWN (VK_EXT_SCALAR_BLOCK_LAYOUT_EXTENSION_NAME, scalar, scalarBlockLayout, NEED),
	OWN (VK_EXT_HOST_QUERY_RESET_EXTENSION_NAME, queryreset, hostQueryReset, NEED),
	OWN (VK_EXT_EXTENDED_DYNAMIC_STATE_EXTENSION_NAME, dynamic1, extendedDynamicState, NEED),
	OWN (VK_EXT_EXTENDED_DYNAMIC_STATE_2_EXTENSION_NAME, dynamic2, extendedDynamicState2, NEED),
	OWN (VK_EXT_LINE_RASTERIZATION_EXTENSION_NAME, lines, bresenhamLines, MAY),
	OWN (VK_EXT_PROVOKING_VERTEX_EXTENSION_NAME, provoking, provokingVertexLast, NEED),
	OWN (VK_EXT_DEVICE_FAULT_EXTENSION_NAME, fault, deviceFault, MAY),
	OWN (VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME, density, fragmentDensityMap, MAY),
	OWN (VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME, density, fragmentDensityMapNonSubsampledImages, MAY),
	OWN (VK_EXT_FRAGMENT_DENSITY_MAP_2_EXTENSION_NAME, density2, fragmentDensityMapDeferred, MAY),
	OWN (VK_QCOM_FRAGMENT_DENSITY_MAP_OFFSET_EXTENSION_NAME, densityoffset, fragmentDensityMapOffset, MAY),
	OWN (VK_QCOM_TILE_PROPERTIES_EXTENSION_NAME, tileproperties, tileProperties, MAY),
	OWN (VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME, dynamic3, extendedDynamicState3ColorBlendEnable, MAY),
	OWN (VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME, dynamic3, extendedDynamicState3ColorBlendEquation, MAY),
	OWN (VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME, dynamic3, extendedDynamicState3ColorWriteMask, MAY),
	OWN (VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME, shadingrate, pipelineFragmentShadingRate, MAY),
	OWN (VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME, shadingrate, attachmentFragmentShadingRate, MAY),
};
#undef CORE
#undef OWN

// What the core and the shaders use of a device: binding numbers and sizes of DESIGN.md, sections 4 and 8.
#define NEED_PUSH_BYTES		 128
#define NEED_FS_COMPONENTS	 108 // (a fragment shader's inputs up to location 26, the last that a pack for the Quest may use)

static features_t have, want; // of the device: what it has of the table, what it was asked for
static const char *ask[64];	  // extensions it was asked for
static uint32_t	   numask;
static uint32_t	   api; // asked for: 1.1 or 1.3

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The validation layer's messages.

typedef struct {
	char	 id[96];
	char	*text; // the first one's
	uint32_t count;
	bool	 error, printed;
} message_t;

static message_t messages[64];
static int		 nummessages;
static uint32_t	 errors_, apart, expected;
static char		 expecting[128];
static bool		 expects, strictValidation;
static struct {
	char pass[48], image[48];
} aparts[16];
static int numaparts;

static qvk_log_message diagnostic;

// Some draws share a descriptor but address disjoint vertices. Only classify the layer's
// range warning separately within the same annotated batch and for the exact buffer.
static uint32_t vertexBatch, vertexApart;

bool qvk_label_disjoint_vertices (qvk_cmd *c, qvk_range r)
{
	char name[48];
	const vk_buffer_slot *b;
	if (!vk_validating || strictValidation || !c || !r.size)
		return false;
	b = vk_buffer_slot_of (r.buf, "qvk_label_disjoint_vertices");
	if (!b)
		return false;
	q_snprintf (name, sizeof (name), "vertices.%llx.%x.", (unsigned long long) (uint64_t) b->buffer, ++vertexBatch);
	qvk_label_begin (c, name);
	return true;
}

static bool SeparateVertices (const VkDebugUtilsMessengerCallbackDataEXT *data, const char *text)
{
	const char *previous = strstr (text, "by another vkCmdDrawIndexed[");
	const char *label;
	if (!previous || !data->cmdBufLabelCount || !strstr (text, "VK_SHADER_STAGE_VERTEX_BIT writes to VkBuffer"))
		return false;
	label = data->pCmdBufLabels[0].pLabelName;
	if (!label || strncmp (label, "vertices.", 9) || !strstr (previous, label))
		return false;
	for (uint32_t i = 0; i < data->objectCount; i++)
	{
		const VkDebugUtilsObjectNameInfoEXT *object = &data->pObjects[i];
		if (object->objectType == VK_OBJECT_TYPE_BUFFER)
		{
			char prefix[32];
			q_snprintf (prefix, sizeof (prefix), "vertices.%llx.", (unsigned long long) object->objectHandle);
			if (!strncmp (label, prefix, strlen (prefix)))
				return true;
		}
	}
	return false;
}

static VkBool32 VKAPI_PTR OnMessage (VkDebugUtilsMessageSeverityFlagBitsEXT severity, VkDebugUtilsMessageTypeFlagsEXT types,
									 const VkDebugUtilsMessengerCallbackDataEXT *data, void *user)
{
	const char *id = data->pMessageIdName ? data->pMessageIdName : "unnamed", *text = data->pMessage ? data->pMessage : "";
	const bool	error = severity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
	int			i;
	(void) types, (void) user;
	if (!strcmp (id, "Loader Message")) // about other programs' layers
		return VK_FALSE;
	SDL_LockMutex (messagelock);
	if (diagnostic)
		diagnostic (types, (unsigned) data->messageIdNumber, severity, id, text);
	if (expects && (strstr (id, expecting) || strstr (text, expecting)))
	{
		expected++;
		SDL_UnlockMutex (messagelock);
		return VK_FALSE;
	}
	if (error && !strictValidation && strstr (id, "READ-AFTER-WRITE"))
		for (i = 0; i < numaparts; i++)
			if (strstr (text, aparts[i].pass) && strstr (text, aparts[i].image))
			{
				apart++;
				SDL_UnlockMutex (messagelock);
				return VK_FALSE;
			}
	if (error && !strictValidation && strstr (id, "WRITE-AFTER-WRITE") && SeparateVertices (data, text))
	{
		apart++;
		vertexApart++;
		SDL_UnlockMutex (messagelock);
		return VK_FALSE;
	}
	errors_ += error;
	for (i = 0; i < nummessages && strcmp (messages[i].id, id); i++)
		;
	if (i < (int) countof (messages))
	{
		message_t *m = &messages[i];
		if (i == nummessages)
		{
			nummessages++;
			q_strlcpy (m->id, id, sizeof (m->id));
			m->text = strdup (text);
			m->error = error;
		}
		m->count++;
	}
	SDL_UnlockMutex (messagelock);
	return VK_FALSE;
}

// The first of each kind, by the main thread: the console isn't for the driver's threads.
void vk_validation_print (void)
{
	int i;
	if (!vk_validating)
		return;
	// Driver callbacks append under this lock, even while the frame ends.
	SDL_LockMutex (messagelock);
	for (i = 0; i < nummessages; i++)
		if (!messages[i].printed)
		{
			messages[i].printed = true;
			Con_SafePrintf ("vk %s: %s: %s\n", messages[i].error ? "error" : "warning", messages[i].id, messages[i].text ? messages[i].text : "");
		}
	SDL_UnlockMutex (messagelock);
}

static uint32_t ValidationCount (const uint32_t *field)
{
	uint32_t count;
	if (!messagelock) // self-tests also query the final counts after shutdown
		return *field;
	SDL_LockMutex (messagelock);
	count = *field;
	SDL_UnlockMutex (messagelock);
	return count;
}

uint32_t vk_validation_errors (void)
{
	vk_thread_drain ();
	return ValidationCount (&errors_);
}
uint32_t vk_validation_apart_count (void) { return ValidationCount (&apart); }

void vk_validation_apart (const char *pass, const char *image)
{
	int i;
	if (!vk_validating)
		return;
	for (i = 0; i < numaparts; i++)
		if (!strcmp (aparts[i].pass, pass) && !strcmp (aparts[i].image, image))
			return;
	if (numaparts == (int) countof (aparts))
		return;
	SDL_LockMutex (messagelock);
	q_strlcpy (aparts[numaparts].pass, pass, sizeof (aparts[0].pass));
	q_strlcpy (aparts[numaparts].image, image, sizeof (aparts[0].image));
	numaparts++;
	SDL_UnlockMutex (messagelock);
}

void vk_expect (const char *part)
{
	vk_thread_drain ();
	SDL_LockMutex (messagelock);
	q_strlcpy (expecting, part, sizeof (expecting));
	expects = true;
	expected = 0;
	SDL_UnlockMutex (messagelock);
}

uint32_t vk_expect_end (void)
{
	uint32_t count;
	vk_thread_drain ();
	SDL_LockMutex (messagelock);
	expects = false;
	count = expected;
	SDL_UnlockMutex (messagelock);
	return count;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Failures.

static char		crumbs[24][48]; // the last passes and submits
static uint32_t numcrumbs;

void vk_crumb (const char *name) { q_strlcpy (crumbs[numcrumbs++ % countof (crumbs)], name, sizeof (crumbs[0])); }

static const char *ResultName (VkResult r)
{
	switch (r)
	{
	case VK_ERROR_OUT_OF_HOST_MEMORY: return "out of memory";
	case VK_ERROR_OUT_OF_DEVICE_MEMORY: return "out of video memory";
	case VK_ERROR_INITIALIZATION_FAILED: return "the driver couldn't start";
	case VK_ERROR_DEVICE_LOST: return "the graphics device was lost";
	case VK_ERROR_LAYER_NOT_PRESENT: return "no such layer";
	case VK_ERROR_EXTENSION_NOT_PRESENT: return "no such extension";
	case VK_ERROR_FEATURE_NOT_PRESENT: return "no such feature";
	case VK_ERROR_INCOMPATIBLE_DRIVER: return "no driver for this version of Vulkan";
	case VK_ERROR_FORMAT_NOT_SUPPORTED: return "no such format";
	default: return "error";
	}
}

static const char *FailText (const char *what, VkResult r)
{
	return va ("%s: %s (%d)", what, ResultName (r), (int) r);
}

static FUNC_NORETURN void DeviceLost (const char *what)
{
	char		 text[4096];
	size_t		 at;
	uint32_t	 i, first = numcrumbs > countof (crumbs) ? numcrumbs - (uint32_t) countof (crumbs) : 0;
	vk_lost = true;
	vk_validation_print ();
	at = q_snprintf (text, sizeof (text), "The graphics device was lost (%s, frame %u).\nLast:", what, (unsigned) qvk_frame_number ());
	for (i = first; i < numcrumbs && at < sizeof (text); i++)
		at += q_snprintf (text + at, sizeof (text) - at, " %s;", crumbs[i % countof (crumbs)]);
	for (i = 0; i < QVK_STREAMS && at < sizeof (text); i++)
		if (vk_stream ((qvk_stream) i)->open)
			at += q_snprintf (text + at, sizeof (text) - at, "\nOpen: \"%s\"", vk_stream ((qvk_stream) i)->chain[vk_stream ((qvk_stream) i)->step].name);
	if (!vk_lose_planted && vkGetDeviceFaultInfoEXT && vk_has (VK_EXT_DEVICE_FAULT_EXTENSION_NAME))
	{
		VkDeviceFaultCountsEXT counts = {.sType = VK_STRUCTURE_TYPE_DEVICE_FAULT_COUNTS_EXT};
		if (vkGetDeviceFaultInfoEXT (vk.device, &counts, NULL) >= 0)
		{
			VkDeviceFaultInfoEXT info = {.sType = VK_STRUCTURE_TYPE_DEVICE_FAULT_INFO_EXT};
			info.pAddressInfos = (VkDeviceFaultAddressInfoEXT *) calloc (counts.addressInfoCount + 1, sizeof (*info.pAddressInfos));
			info.pVendorInfos = (VkDeviceFaultVendorInfoEXT *) calloc (counts.vendorInfoCount + 1, sizeof (*info.pVendorInfos));
			counts.vendorBinarySize = 0; // (the driver's own dump: not for a text)
			if (info.pAddressInfos && info.pVendorInfos && vkGetDeviceFaultInfoEXT (vk.device, &counts, &info) >= 0)
			{
				if (at < sizeof (text))
					at += q_snprintf (text + at, sizeof (text) - at, "\nThe driver says: %s", info.description);
				for (i = 0; i < counts.addressInfoCount && at < sizeof (text); i++)
					at += q_snprintf (text + at, sizeof (text) - at, "\n address %llx, kind %d", (unsigned long long) info.pAddressInfos[i].reportedAddress,
									  (int) info.pAddressInfos[i].addressType);
				for (i = 0; i < counts.vendorInfoCount && at < sizeof (text); i++)
					at += q_snprintf (text + at, sizeof (text) - at, "\n %s (%llx, %llx)", info.pVendorInfos[i].description,
									  (unsigned long long) info.pVendorInfos[i].vendorFaultCode, (unsigned long long) info.pVendorInfos[i].vendorFaultData);
			}
		}
	}
	Sys_Error ("%s", text);
}

void vk_must (VkResult r, const char *what)
{
	if (r >= VK_SUCCESS)
		return;
	if (r == VK_ERROR_DEVICE_LOST)
		DeviceLost (what);
	Sys_Error ("Vulkan: %s", FailText (what, r));
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The loader, and the validation layer that has to be put in front of it by hand on a Quest.

// Functions newer than Vulkan 1.1 (vk_functions.inc uses 27): a 1.1 device has them under their extension's name.
static const char *const newer[] = {
	"vkQueueSubmit2", "vkGetSemaphoreCounterValue", "vkWaitSemaphores", "vkCreateRenderPass2", "vkCmdBeginRenderPass2",
	"vkCmdNextSubpass2", "vkCmdEndRenderPass2", "vkCmdBindVertexBuffers2", "vkCmdSetStencilOp", "vkCmdSetStencilTestEnable", "vkCmdSetCullMode",
	"vkCmdSetFrontFace", "vkCmdSetPrimitiveTopology", "vkCmdSetDepthTestEnable", "vkCmdSetDepthWriteEnable", "vkCmdSetDepthCompareOp",
	"vkCmdSetDepthBiasEnable", "vkCmdPipelineBarrier2", "vkCmdCopyBuffer2", "vkCmdCopyImage2", "vkCmdCopyBufferToImage2",
	"vkCmdCopyImageToBuffer2", "vkCmdBlitImage2", "vkCmdResolveImage2", "vkResetQueryPool", "vkCmdWriteTimestamp2",
};

static PFN_vkVoidFunction Ask (const char *name, bool device)
{
	return device ? vkGetDeviceProcAddr (vk.device, name) : vkGetInstanceProcAddr (vk.instance, name);
}

static PFN_vkVoidFunction Find (const char *name, bool device)
{
	size_t i;
	if (vk_on11 && !strcmp (name, "vkCmdPushDescriptorSetKHR"))
		return NULL;
	for (i = 0; vk_on11 && i < countof (newer); i++)
		if (!strcmp (newer[i], name))
		{
			PFN_vkVoidFunction f = Ask (va ("%sKHR", name), device);
			if (!f)
				f = Ask (va ("%sEXT", name), device);
			return f ? f : Ask (name, device);
		}
	return Ask (name, device);
}

// The functions whose first argument is an instance or a physical device come from the instance; the rest from the device.
static bool OfDevice (const char *name)
{
	return strncmp (name, "vkGetPhysicalDevice", 19) && strncmp (name, "vkEnumerate", 11) && strcmp (name, "vkDestroyInstance") &&
		   strcmp (name, "vkCreateDevice") && strcmp (name, "vkGetDeviceProcAddr") && strcmp (name, "vkDestroySurfaceKHR") &&
		   strcmp (name, "vkCreateDebugUtilsMessengerEXT") && strcmp (name, "vkDestroyDebugUtilsMessengerEXT") &&
		   strcmp (name, "vkCreateInstance") && strcmp (name, "vkGetInstanceProcAddr");
}

static void LoadFunctions (bool device)
{
	const PFN_vkGetInstanceProcAddr ask0 = vkGetInstanceProcAddr;
#define VK_FN(name)                                   \
	if (OfDevice (#name) == device && !name)          \
		name = (PFN_##name) Find (#name, device);
#include "vk_functions.inc"
#undef VK_FN
	vkGetInstanceProcAddr = ask0;
}

static void *loaderLibrary;
static bool bysdl; // SDL opened the loader: it knows what a window's surface needs

static bool OpenLoader (bool window)
{
	bysdl = window && !SDL_Vulkan_LoadLibrary (NULL);
	if (bysdl)
		vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr) SDL_Vulkan_GetVkGetInstanceProcAddr ();
	else
	{ // without a window, or with one of a video driver that has no Vulkan: tests
#if defined(_WIN32)
		loaderLibrary = Sys_LoadLibrary ("vulkan-1.dll");
#elif defined(__ANDROID__)
		loaderLibrary = Sys_LoadLibrary ("libvulkan.so");
#else
		loaderLibrary = Sys_LoadLibrary ("libvulkan.so.1");
#endif
		vkGetInstanceProcAddr = loaderLibrary ? (PFN_vkGetInstanceProcAddr) Sys_GetLibraryFunction (loaderLibrary, "vkGetInstanceProcAddr") : NULL;
	}
	if (!vkGetInstanceProcAddr)
		return false;
	vkEnumerateInstanceVersion = (PFN_vkEnumerateInstanceVersion) vkGetInstanceProcAddr (NULL, "vkEnumerateInstanceVersion");
	vkEnumerateInstanceExtensionProperties = (PFN_vkEnumerateInstanceExtensionProperties) vkGetInstanceProcAddr (NULL, "vkEnumerateInstanceExtensionProperties");
	vkEnumerateInstanceLayerProperties = (PFN_vkEnumerateInstanceLayerProperties) vkGetInstanceProcAddr (NULL, "vkEnumerateInstanceLayerProperties");
	vkCreateInstance = (PFN_vkCreateInstance) vkGetInstanceProcAddr (NULL, "vkCreateInstance");
	return vkCreateInstance != NULL;
}

#ifdef __ANDROID__
// Android's loader takes layers from an app's package by a system setting alone. So the core does the loader's part, as
// Misc/quakevr/vulkan/probe does: a layer learns from a structure in front of the create info whom it calls (vk_layer.h).
typedef enum { VK_LAYER_LINK_INFO_ = 0 } layerfunction_t;
typedef struct layerlink_s {
	struct layerlink_s		 *next;
	PFN_vkGetInstanceProcAddr instance;
	PFN_vkVoidFunction		  physical;
} layerlink_t;
typedef struct {
	VkStructureType sType;
	const void	   *pNext;
	layerfunction_t function;
	layerlink_t	   *link;
} layerinstance_t;
typedef struct devicelink_s {
	struct devicelink_s		 *next;
	PFN_vkGetInstanceProcAddr instance;
	PFN_vkGetDeviceProcAddr	  device;
} devicelink_t;
typedef struct {
	VkStructureType sType;
	const void	   *pNext;
	layerfunction_t function;
	devicelink_t   *link;
} layerdevice_t;

static struct {
	void *library;
	PFN_vkGetInstanceProcAddr ask, loader; // the layer's; the one below it
	PFN_vkGetDeviceProcAddr	  device;
	bool					  ownmessages; // VK_EXT_debug_utils is the layer's: the loader mustn't hear of it
	layerlink_t				  link;
	layerinstance_t			  instance;
	devicelink_t			  dlink;
	layerdevice_t			  dinstance;
} byhand;

static VKAPI_ATTR VkResult VKAPI_CALL CreateBelow (const VkInstanceCreateInfo *ci, const VkAllocationCallbacks *a, VkInstance *out)
{
	const PFN_vkCreateInstance create = (PFN_vkCreateInstance) byhand.loader (NULL, "vkCreateInstance");
	if (!byhand.ownmessages || !ci->enabledExtensionCount)
		return create (ci, a, out);

	// Keep every extension passed through the layer except its own debug utils.
	VkInstanceCreateInfo mine = *ci;
	const char **names = (const char **) malloc (sizeof (*names) * ci->enabledExtensionCount);
	if (!names)
		return VK_ERROR_OUT_OF_HOST_MEMORY;
	mine.enabledExtensionCount = 0;
	for (uint32_t i = 0; i < ci->enabledExtensionCount; i++)
		if (strcmp (ci->ppEnabledExtensionNames[i], VK_EXT_DEBUG_UTILS_EXTENSION_NAME))
			names[mine.enabledExtensionCount++] = ci->ppEnabledExtensionNames[i];
	mine.ppEnabledExtensionNames = names;
	const VkResult r = create (&mine, a, out);
	free (names);
	return r;
}

static VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL AskBelow (VkInstance instance, const char *name)
{
	return strcmp (name, "vkCreateInstance") ? byhand.loader (instance, name) : (PFN_vkVoidFunction) CreateBelow;
}

static bool LayerByHand (void)
{
	const char *path = getenv ("QVR_VK_LAYER"); // (a program of adb's names it; the game has it in its package)
	void	   *lib = dlopen (path ? path : "libVkLayer_khronos_validation.so", RTLD_NOW | RTLD_LOCAL);
	memset (&byhand, 0, sizeof (byhand));
	if (!lib)
	{
		Con_SafePrintf ("vk: no validation layer: %s\n", dlerror ());
		return false;
	}
	byhand.library = lib;
	byhand.ask = (PFN_vkGetInstanceProcAddr) dlsym (lib, "vkGetInstanceProcAddr");
	byhand.loader = vkGetInstanceProcAddr;
	return byhand.ask != NULL;
}
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct {
	VkExtensionProperties *list;
	uint32_t			   count;
} offered_t;

static bool Offers (const offered_t *o, const char *name)
{
	uint32_t i;
	for (i = 0; i < o->count; i++)
		if (!strcmp (o->list[i].extensionName, name))
			return true;
	return false;
}

static offered_t InstanceOffers (void)
{
	offered_t o = {NULL, 0};
	vkEnumerateInstanceExtensionProperties (NULL, &o.count, NULL);
	o.list = (VkExtensionProperties *) calloc (o.count + 1, sizeof (*o.list));
	if (!o.list || vkEnumerateInstanceExtensionProperties (NULL, &o.count, o.list) < 0)
		o.count = 0;
	return o;
}

static offered_t DeviceOffers (VkPhysicalDevice gpu)
{
	offered_t o = {NULL, 0};
	vkEnumerateDeviceExtensionProperties (gpu, NULL, &o.count, NULL);
	o.list = (VkExtensionProperties *) calloc (o.count + 1, sizeof (*o.list));
	if (!o.list || vkEnumerateDeviceExtensionProperties (gpu, NULL, &o.count, o.list) < 0)
		o.count = 0;
	return o;
}

static void AddName (const char **names, uint32_t *count, uint32_t max, const char *name)
{
	uint32_t i;
	for (i = 0; i < *count; i++)
		if (!strcmp (names[i], name))
			return;
	if (*count < max)
		names[(*count)++] = name;
}

// What the hooks (OpenXR, NGX, Reflex) would like, as far as it is offered.
static void AddHooked (const char **names, uint32_t *count, uint32_t max, bool device, const offered_t *o)
{
	const char *theirs[64];
	int			h, i, n;
	for (h = 0; h < numhooks; h++)
		if (hooks[h].extensions)
			for (i = 0, n = hooks[h].extensions (hooks[h].ctx, device, theirs, countof (theirs)); i < n; i++)
			{
				if (Offers (o, theirs[i]))
					AddName (names, count, max, theirs[i]);
				else
					Con_SafePrintf ("vk: %s is wanted and not offered\n", theirs[i]);
			}
}

static const char layername[] = "VK_LAYER_KHRONOS_validation";

// Hook-provided names can belong to a runtime that later shuts down. Keep our own copies.
static char enablednames[2][64][VK_MAX_EXTENSION_NAME_SIZE];
static uint32_t enabledcount[2];

static void RememberExtensions (bool device, const char **names, uint32_t count)
{
	uint32_t i;
	enabledcount[device] = count;
	for (i = 0; i < count; ++i)
	{
		q_strlcpy (enablednames[device][i], names[i], VK_MAX_EXTENSION_NAME_SIZE);
		names[i] = enablednames[device][i];
	}
}

bool qvk_native_extension (bool device, const char *name)
{
	uint32_t i;
	for (i = 0; i < enabledcount[device]; ++i)
		if (!strcmp (name, enablednames[device][i]))
			return true;
	return device && vk_has (name);
}

static const char *const layers[1] = {layername};

static bool HasLayer (const char *name)
{
	VkLayerProperties *list;
	uint32_t		   i, count = 0;
	bool			   found = false;
	vkEnumerateInstanceLayerProperties (&count, NULL);
	list = (VkLayerProperties *) calloc (count + 1, sizeof (*list));
	if (list && vkEnumerateInstanceLayerProperties (&count, list) >= 0)
		for (i = 0; i < count; i++)
			found |= !strcmp (list[i].layerName, name);
	free (list);
	return found;
}

// (static: the layer reads its settings after vkCreateInstance too)
static const VkBool32		   on = VK_TRUE, off = VK_FALSE;
static const VkLayerSettingEXT layersettings[] = {
	{layername, "validate_sync", VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &on},
	{layername, "syncval_shader_accesses_heuristic", VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &on}, // or no race between two shaders is ever seen
	{layername, "enable_message_limit", VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &off}, // or it says nothing more of a kind after ten, those counted apart among them
};
static const VkLayerSettingsCreateInfoEXT layersettingsinfo = {VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT, NULL, countof (layersettings), layersettings};

static const char *MakeInstance (const qvk_init_desc *d)
{
	const VkDebugUtilsMessengerCreateInfoEXT  minfo = {
		 .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
		 .messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT,
		 .messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
		 .pfnUserCallback = OnMessage,
	};
	const VkApplicationInfo app = {
		.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO, .pApplicationName = "Quake VR", .pEngineName = "Ironwail", .apiVersion = api};
	VkInstanceCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .pApplicationInfo = &app};
	const char			*names[64];
	uint32_t			 version = VK_API_VERSION_1_0, count = 0;
	offered_t			 offered;
	VkResult			 r = VK_SUCCESS;
	int					 h;
	bool				 made = false, layer = false;

	if (vkEnumerateInstanceVersion)
		vkEnumerateInstanceVersion (&version);
	if (version < VK_API_VERSION_1_1)
		return "The Vulkan loader of this system is only version 1.0. A newer graphics driver brings one.";
	offered = InstanceOffers ();
	if (bysdl)
	{ // (not by the window: SDL refuses one that was made without its Vulkan flag)
		unsigned int n = 0;
		if (SDL_Vulkan_GetInstanceExtensions (NULL, &n, NULL) && n < countof (names) && SDL_Vulkan_GetInstanceExtensions (NULL, &n, names))
			count = n;
		else
		{
			free (offered.list);
			return va ("SDL names no Vulkan extensions for a window: %s", SDL_GetError ());
		}
		if (Offers (&offered, VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME))
			AddName (names, &count, countof (names), VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME);
	}
	// (-vknocheck: what a release costs, for timings: no names either)
	vk_named = (d->validate || (VK_DEVELOPER && !COM_CheckParm ("-vknocheck"))) && Offers (&offered, VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
	if (d->validate)
	{
		layer = HasLayer (layername);
		if (layer)
		{
			ci.enabledLayerCount = 1;
			ci.ppEnabledLayerNames = layers;
			vk_named = true;
		}
#ifdef __ANDROID__
		// adb shell tests have no APK. Never interpose the layer by hand on a runtime:
		// it would not see OpenXR create the images the game draws into.
		else if (!numhooks)
		{
			layer = LayerByHand ();
			if (layer && !vk_named)
				byhand.ownmessages = vk_named = true;
		}
#endif
		if (!layer)
			Con_SafePrintf ("vk: -vkdebug, but %s isn't there (VK_ADD_LAYER_PATH names its folder)\n", layername);
	}
	if (vk_named)
		AddName (names, &count, countof (names), VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
	if (!vk_on11)
	{
		// SteamVR can start after the window. It asks for the NV capability name even alongside KHR.
		static const char *sharing[] = {VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME, VK_KHR_EXTERNAL_MEMORY_CAPABILITIES_EXTENSION_NAME,
			VK_KHR_EXTERNAL_SEMAPHORE_CAPABILITIES_EXTENSION_NAME, VK_KHR_EXTERNAL_FENCE_CAPABILITIES_EXTENSION_NAME,
			VK_NV_EXTERNAL_MEMORY_CAPABILITIES_EXTENSION_NAME};
		for (unsigned i = 0; i < countof (sharing); ++i)
			if (Offers (&offered, sharing[i]))
				AddName (names, &count, countof (names), sharing[i]);
	}
	AddHooked (names, &count, countof (names), false, &offered);
	free (offered.list);
	vk_validating = layer;
	strictValidation = layer && COM_CheckParm ("-vkstrict"); // expose even the diagnostics counted apart
	diagnostic = d->diagnostic;
	if (diagnostic)
		diagnostic (0, 0, 0, "Vulkan", layer ? "Validation enabled" : "Validation layer unavailable");
	ci.enabledExtensionCount = count;
	ci.ppEnabledExtensionNames = names;
	if (layer)
		ci.pNext = &layersettingsinfo;
#ifdef __ANDROID__
	if (layer && !ci.enabledLayerCount)
	{
		byhand.link.instance = AskBelow;
		byhand.instance.sType = VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO;
		byhand.instance.pNext = ci.pNext;
		byhand.instance.link = &byhand.link;
		ci.pNext = &byhand.instance;
		vkGetInstanceProcAddr = byhand.ask;
		vkCreateInstance = (PFN_vkCreateInstance) byhand.ask (NULL, "vkCreateInstance");
	}
#endif
	vk.getproc = vkGetInstanceProcAddr;
	RememberExtensions (false, names, count);
	for (h = 0; h < numhooks && !made; h++)
		if (hooks[h].make_instance)
		{
			r = hooks[h].make_instance (hooks[h].ctx, &ci, &vk.instance);
			vk.xr_instance = hooks[h].xr_vulkan2;
			made = true;
		}
	if (!made)
		r = vkCreateInstance (&ci, NULL, &vk.instance);
	if (r < 0)
		return FailText ("No Vulkan instance", r);
#ifdef __ANDROID__
	if (layer && !ci.enabledLayerCount)
		byhand.device = (PFN_vkGetDeviceProcAddr) byhand.loader (vk.instance, "vkGetDeviceProcAddr");
#endif
	LoadFunctions (false);
	if (layer && vkCreateDebugUtilsMessengerEXT)
		vkCreateDebugUtilsMessengerEXT (vk.instance, &minfo, NULL, &messenger);
	return NULL;
}

// Safe mode's (qvk_init_desc.plain): what a driver may stumble over and every path has a way without.
static bool plainstart;
static bool Extra (const extension_t *e)
{
	static const char *const extras[] = {VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME, VK_EXT_FRAGMENT_DENSITY_MAP_2_EXTENSION_NAME,
		VK_QCOM_FRAGMENT_DENSITY_MAP_OFFSET_EXTENSION_NAME, VK_QCOM_TILE_PROPERTIES_EXTENSION_NAME, VK_EXT_SHADER_VIEWPORT_INDEX_LAYER_EXTENSION_NAME,
		VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME, VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME, VK_EXT_HDR_METADATA_EXTENSION_NAME,
		VK_KHR_PRESENT_ID_EXTENSION_NAME, VK_NV_LOW_LATENCY_2_EXTENSION_NAME};
	size_t i;
	for (i = 0; i < countof (extras); i++)
		if (!strcmp (extras[i], e->name))
			return true;
	return e->ngx;
}

static VkBool32 *Bit (features_t *f, size_t offset) { return (VkBool32 *) ((byte *) f + offset); }

// A device has a density map or shading rates, never both switched on. A headset whose GPU takes a rate image of a layer an eye
// (the Quest 3; not the Quest 2 and Pro) has the rates: they reach finer than the driver's bins, and what must stay sharp in the
// periphery can (QVK_FULL_RATE). -vkmap: its density map all the same; -vkrates: the rates with -vkmobile too.
static bool headrates;
static bool RatesOnHead (VkPhysicalDevice gpu, const offered_t *offered)
{
	VkPhysicalDeviceFragmentShadingRateFeaturesKHR	 f = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_FEATURES_KHR};
	VkPhysicalDeviceFragmentShadingRatePropertiesKHR r = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_PROPERTIES_KHR};
	VkPhysicalDeviceFeatures2						 features2 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, .pNext = &f};
	VkPhysicalDeviceProperties2						 properties2 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &r};
#ifdef __ANDROID__
	const bool wanted = !COM_CheckParm ("-vkmap");
#else
	const bool wanted = COM_CheckParm ("-vkrates") != 0;
#endif
	if (!vk_on11 || !wanted || !Offers (offered, VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME))
		return false;
	vkGetPhysicalDeviceFeatures2 (gpu, &features2);
	vkGetPhysicalDeviceProperties2 (gpu, &properties2);
	return f.pipelineFragmentShadingRate && f.attachmentFragmentShadingRate && r.layeredShadingRateAttachments;
}

static bool Mine (const extension_t *e, bool window)
{
	if (headrates)
	{
		if (strstr (e->name, "fragment_density_map"))
			return false;
		if (!strcmp (e->name, VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME))
			return true;
	}
	return (e->where & (vk_on11 ? ON_11 : ON_PC)) && (!e->window || window);
}

static bool InCore (const char *extension)
{
	size_t i;
	for (i = 0; i < countof (extensions); i++)
		if (!strcmp (extensions[i].name, extension))
			return extensions[i].core && api >= extensions[i].core;
	return false;
}

bool vk_has (const char *extension)
{
	uint32_t i;
	for (i = 0; i < numask; i++)
		if (!strcmp (ask[i], extension))
			return true;
	return InCore (extension);
}

// Chains the structs of what is asked for (or is in the core) behind f->core.
static void Chain (features_t *f)
{
	VkBaseOutStructure *last;
	size_t				i;
	f->core.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
	f->core.pNext = NULL;
	last = (VkBaseOutStructure *) &f->core;
	for (i = 0; i < countof (structs); i++)
	{
		VkBaseOutStructure *s = (VkBaseOutStructure *) ((byte *) f + structs[i].offset);
		if (structs[i].extension && !vk_has (structs[i].extension))
			continue;
		if (structs[i].only11 && !vk_on11)
			continue;
		s->sType = structs[i].type;
		s->pNext = NULL;
		last->pNext = s;
		last = s;
	}
}

static void Lacks (char *list, size_t size, const char *name)
{
	if (*list)
		q_strlcat (list, ", ", size);
	q_strlcat (list, name, size);
}

// Set 0 and the optional set 3 each bind combined images and samplers. The table in set 1
// adds its own samplers to the update-after-bind limits. Set 2 is pushed only on the PC.
uint32_t vk_layout_limits (const VkPhysicalDeviceLimits *limits, const VkPhysicalDeviceDescriptorIndexingProperties *indexing,
                           bool mobile, uint32_t pushed, uint32_t own, char *lacks, size_t size)
{
	const uint32_t ordinary = QVK_VIEW_IMAGES + own;
	const uint32_t samplers = ordinary + QVK_TABLE_SAMPLERS;
	uint32_t table = q_min (indexing->maxDescriptorSetUpdateAfterBindSampledImages, indexing->maxPerStageDescriptorUpdateAfterBindSampledImages);
	table = q_min (table, indexing->maxPerStageUpdateAfterBindResources);
	table = q_min (table, indexing->maxUpdateAfterBindDescriptorsInAllPools);
	table = q_min (65536u, table > 256 ? table - 256 : 0); // keep room for resources outside the table
#define LEAST(limit, value, text) \
	if ((limit) < (value))        \
		Lacks (lacks, size, va ("%d %s (it has %d)", (int) (value), text, (int) (limit)));
	LEAST (limits->maxPushConstantsSize, NEED_PUSH_BYTES, "bytes of push constants")
	LEAST (limits->maxPerStageDescriptorStorageBuffers, QVK_VIEW_STORAGES + QVK_DRAW_BUFFERS, "storage buffers in a stage")
	LEAST (limits->maxPerStageDescriptorStorageImages, QVK_DRAW_IMAGES, "storage images in a stage")
	LEAST (limits->maxPerStageDescriptorSampledImages, ordinary, "sampled images in a stage")
	LEAST (limits->maxDescriptorSetSampledImages, ordinary, "sampled images across sets")
	LEAST (limits->maxPerStageDescriptorSamplers, ordinary, "samplers in a stage")
	LEAST (limits->maxDescriptorSetSamplers, ordinary, "samplers across sets")
	LEAST (q_max (limits->maxPerStageDescriptorSamplers, indexing->maxPerStageDescriptorUpdateAfterBindSamplers), samplers, "samplers in a stage including the table")
	LEAST (q_max (limits->maxDescriptorSetSamplers, indexing->maxDescriptorSetUpdateAfterBindSamplers), samplers, "samplers across sets including the table")
	LEAST (limits->maxDescriptorSetUniformBuffersDynamic, QVK_VIEW_BLOCKS, "dynamic uniform buffers")
	LEAST (limits->maxFragmentInputComponents, NEED_FS_COMPONENTS, "components of a fragment shader's inputs")
	if (!mobile)
	{
		LEAST (pushed, QVK_DRAW_DESCRIPTORS, "pushed descriptors")
	}
	LEAST (table, 4096u, "places in the texture table")
#undef LEAST
	return table;
}

// Fills ask, have, want, vk_limits for this GPU; false: `lacks` says what it hasn't got.
static bool Check (VkPhysicalDevice gpu, bool window, uint32_t own, char *lacks, size_t size)
{
	VkPhysicalDeviceDescriptorIndexingProperties indexing = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_PROPERTIES};
	VkPhysicalDevicePushDescriptorPropertiesKHR	 pushed = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_DESCRIPTOR_PROPERTIES_KHR, .pNext = &indexing};
	VkPhysicalDeviceProperties2					 p = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
	offered_t									 offered;
	const char									*none = NULL;
	size_t										 i;

	*lacks = 0;
	vkGetPhysicalDeviceProperties2 (gpu, &p);
	if (COM_CheckParm ("-vkold")) // a check of the message: a driver of before
		p.properties.apiVersion = VK_API_VERSION_1_0;
	if (p.properties.apiVersion < api)
	{
		q_snprintf (lacks, size, "Vulkan %d.%d (it has %d.%d)", VK_API_VERSION_MAJOR (api), VK_API_VERSION_MINOR (api), VK_API_VERSION_MAJOR (p.properties.apiVersion),
					VK_API_VERSION_MINOR (p.properties.apiVersion));
		return false;
	}

	offered = DeviceOffers (gpu);
	headrates = RatesOnHead (gpu, &offered);
	numask = 0;
	for (i = 0; i < countof (extensions); i++)
	{
		const extension_t *e = &extensions[i];
		if (!Mine (e, window) || (e->ngx && p.properties.vendorID != 0x10de) || (plainstart && Extra (e)))
			continue;
		if (e->core && api >= e->core)
		{
			if (e->need == STORE_NONE)
				none = e->name;
		}
		else if (Offers (&offered, e->name))
		{
			if (e->need == STORE_NONE && none)
				continue; // one is enough
			if (e->need == STORE_NONE)
				none = e->name;
			AddName (ask, &numask, countof (ask), e->name);
		}
		else if (e->need == NEED)
			Lacks (lacks, size, e->name);
	}
	if (!none)
		Lacks (lacks, size, "a render pass's store operation NONE (VK_QCOM_render_pass_store_ops, VK_EXT_load_store_op_none or VK_KHR_load_store_op_none)");

	memset (&have, 0, sizeof (have));
	Chain (&have);
	vkGetPhysicalDeviceFeatures2 (gpu, &have.core);
	if (COM_CheckParm ("-vknoalphatoone")) // exercise the cutout fallback on a device with the feature
		have.core.features.alphaToOne = VK_FALSE;
	memset (&want, 0, sizeof (want));
	for (i = 0; i < countof (features); i++)
	{
		const feature_t *f = &features[i];
		size_t			 e;
		if (!(f->where & (vk_on11 ? ON_11 : ON_PC)))
			continue;
		if (f->extension && f->need == NEED && !vk_has (f->extension))
			continue; // (said above)
		for (e = 0; f->extension && e < countof (structs) && (!structs[e].extension || strcmp (structs[e].extension, f->extension)); e++)
			;
		if (f->extension && e < countof (structs) && structs[e].only11 && !vk_on11)
			continue; // (in the core without a switch)
		if (*Bit (&have, f->offset))
			*Bit (&want, f->offset) = VK_TRUE;
		else if (f->need == NEED)
			Lacks (lacks, size, f->name);
	}

	// An optional extension without its features is dead weight, and a layer complains of features without their extension.
	for (i = 0; i < countof (structs); i++)
	{
		size_t	 f, e;
		uint32_t n;
		bool	 any = false, own = false;
		if (!structs[i].extension || !vk_has (structs[i].extension) || InCore (structs[i].extension))
			continue;
		for (f = 0; f < countof (features); f++)
			if (features[f].extension && !strcmp (features[f].extension, structs[i].extension))
			{
				own = true;
				any |= *Bit (&want, features[f].offset) != 0;
			}
		for (e = 0; e < countof (extensions) && strcmp (extensions[e].name, structs[i].extension); e++)
			;
		if (own && !any && extensions[e].need == MAY)
			for (n = 0; n < numask; n++)
				if (!strcmp (ask[n], structs[i].extension))
					ask[n] = ask[--numask];
	}
	if (vk_has (VK_EXT_FRAGMENT_DENSITY_MAP_2_EXTENSION_NAME) && !vk_has (VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME))
		Lacks (lacks, size, VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME);
	// Low latency requires a timeline semaphore and present IDs. Optional on
	// desktops and never requested on a headless, mobile or compute-only device.
	if (!vk_has (VK_KHR_PRESENT_ID_EXTENSION_NAME))
		for (uint32_t n=0; n<numask; ++n)
			if (!strcmp (ask[n], VK_NV_LOW_LATENCY_2_EXTENSION_NAME))
			{
				ask[n]=ask[--numask];
				break;
			}
	AddHooked (ask, &numask, countof (ask), true, &offered);
	free (offered.list);

	p.pNext = vk_on11 ? (void *)&indexing : (void *)&pushed;
	vkGetPhysicalDeviceProperties2 (gpu, &p);
	vk_limits = p.properties.limits;
	vk_tablemax = vk_layout_limits (&vk_limits, &indexing, vk_on11, pushed.maxPushDescriptors, own, lacks, size);
	if (vk_limits.maxBoundDescriptorSets < (vk_pack_own_textures () ? 4u : 3u))
		Lacks (lacks, size, va ("%d descriptor sets (it has %d)", vk_pack_own_textures () ? 4 : 3, (int) vk_limits.maxBoundDescriptorSets));
	if (vk_on11)
	{ // no more than the Quest Pro has, on a Quest 3 and with -vkmobile too: CAPS.md
		vk_limits.maxBoundDescriptorSets = q_min (vk_limits.maxBoundDescriptorSets, 4u);
		vk_limits.maxPushConstantsSize = q_min (vk_limits.maxPushConstantsSize, 128u);
	}
	return !*lacks;
}

static const char *PickDevice (bool window)
{
	const uint32_t own = vk_sets_prepare ();
	VkPhysicalDevice list[16];
	uint32_t		 count = countof (list), i;
	int				 h, asked = COM_CheckParm ("-gpu"), round;
	char			 lacks[1024], first[1200] = "";

	for (h = 0; h < numhooks; h++)
		if (hooks[h].pick && (vk.gpu = hooks[h].pick (hooks[h].ctx, vk.instance)) != VK_NULL_HANDLE)
			break;
	if (vk.gpu)
	{
		list[0] = vk.gpu;
		count = 1;
		asked = 0;
	}
	else if (vkEnumeratePhysicalDevices (vk.instance, &count, list) < 0 || !count)
		return "This system has no graphics driver with Vulkan.";
	if (asked && asked + 1 < com_argc)
	{
		const uint32_t n = (uint32_t) Q_atoi (com_argv[asked + 1]);
		if (n < count)
		{
			list[0] = list[n];
			count = 1;
		}
	}
	for (round = 0; round < 3; round++) // discrete, integrated, any
		for (i = 0; i < count; i++)
		{
			VkPhysicalDeviceProperties2 p = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
			int							kind;
			vkGetPhysicalDeviceProperties2 (list[i], &p);
			kind = p.properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 0 : p.properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ? 1 : 2;
			if (kind != round)
				continue;
			if (Check (list[i], window, own, lacks, sizeof (lacks)))
			{
				vk.gpu = list[i];
				return NULL;
			}
			if (!*first)
				q_snprintf (first, sizeof (first), "The graphics driver of the %s lacks: %s.\nA newer driver may have it.", p.properties.deviceName, lacks);
		}
	return va ("%s", first);
}

static const char *MakeDevice (void)
{
	const float				 priorities[2] = {1.f, 1.f};
	VkQueueFamilyProperties2 families[16];
	uint32_t				 count = countof (families), i;
	VkDeviceQueueCreateInfo	 queue = {.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, .queueCount = 1, .pQueuePriorities = priorities};
	VkDeviceCreateInfo		 ci = {.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO, .queueCreateInfoCount = 1, .pQueueCreateInfos = &queue};
	VkDeviceQueueInfo2		 get = {.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_INFO_2};
	VkResult				 r = VK_SUCCESS;
	int						 h;
	bool					 made = false;

	for (i = 0; i < countof (families); i++)
		families[i] = (VkQueueFamilyProperties2) {.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2};
	vkGetPhysicalDeviceQueueFamilyProperties2 (vk.gpu, &count, families);
	for (i = 0; i < count; i++)
		if ((families[i].queueFamilyProperties.queueFlags & (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT)) == (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT))
			break;
	if (i == count)
		return "The graphics driver has no queue that draws and computes.";
	vk.family = queue.queueFamilyIndex = i;
	queue.queueCount = plainstart ? 1 : q_min (families[i].queueFamilyProperties.queueCount, 2u);

	Chain (&want);
	ci.pNext = &want.core;
	RememberExtensions (true, ask, numask);
	ci.enabledExtensionCount = numask;
	ci.ppEnabledExtensionNames = ask;
#ifdef __ANDROID__
	if (vk_validating && byhand.device)
	{
		byhand.dlink.instance = byhand.loader;
		byhand.dlink.device = byhand.device;
		byhand.dinstance.sType = VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO;
		byhand.dinstance.pNext = ci.pNext;
		byhand.dinstance.link = &byhand.dlink;
		ci.pNext = &byhand.dinstance;
	}
#endif
	for (h = 0; h < numhooks && !made; h++)
		if (hooks[h].make_device)
		{
			r = hooks[h].make_device (hooks[h].ctx, vk.gpu, &ci, &vk.device);
			vk.xr_device = hooks[h].xr_vulkan2;
			made = true;
		}
	if (!made)
		r = vkCreateDevice (vk.gpu, &ci, NULL, &vk.device);
	if (r < 0)
		return FailText ("No Vulkan device", r);
	LoadFunctions (true);
	if (!vk_on11 && !vkCmdPushDescriptorSetKHR)
		return "The Vulkan driver enabled VK_KHR_push_descriptor without vkCmdPushDescriptorSetKHR.";
	get.queueFamilyIndex = vk.family;
	vkGetDeviceQueue2 (vk.device, &get, &vk.queue);
	if (queue.queueCount > 1)
	{
		get.queueIndex = 1;
		vkGetDeviceQueue2 (vk.device, &get, &vk.queue2);
	}
	vk.getproc = vkGetInstanceProcAddr;
	return NULL;
}

static void FillCaps (bool mobile)
{
	VkPhysicalDeviceDriverProperties  driver = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES};
	VkPhysicalDeviceProperties2		  p = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = vk_on11 ? NULL : &driver};
	VkPhysicalDeviceMemoryProperties2 m = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PROPERTIES_2};
	VkSampleCountFlags				  samples;
	uint32_t						  i;

	vkGetPhysicalDeviceProperties2 (vk.gpu, &p);
	vkGetPhysicalDeviceMemoryProperties2 (vk.gpu, &m);
	memset (&vk_caps, 0, sizeof (vk_caps));
#ifdef __ANDROID__
	vk_caps.tiler = true;
#else
	vk_caps.tiler = mobile;
#endif
	vk_caps.rg11_blit = vk_can_scale (QVK_RG11B10F, QVK_RG11B10F, true);
	vk_caps.alpha_to_one = want.core.features.alphaToOne != VK_FALSE;
	if (!vk_caps.alpha_to_one)
		Con_SafePrintf ("VK_DEVICE: no alphaToOne, using alpha testing for MSAA cutouts\n");
	vk_caps.subsampled = want.density.fragmentDensityMap && !want.density.fragmentDensityMapNonSubsampledImages;
	vk_caps.dynamic_blend = want.dynamic3.extendedDynamicState3ColorBlendEnable && want.dynamic3.extendedDynamicState3ColorBlendEquation &&
							want.dynamic3.extendedDynamicState3ColorWriteMask;
	vk_caps.viewport_index = want.core.features.multiViewport && vk_has (VK_EXT_SHADER_VIEWPORT_INDEX_LAYER_EXTENSION_NAME);
	vk_caps.foveation = want.density.fragmentDensityMap || (want.shadingrate.attachmentFragmentShadingRate && want.shadingrate.pipelineFragmentShadingRate);
	vk_caps.rate_image = want.shadingrate.attachmentFragmentShadingRate && want.shadingrate.pipelineFragmentShadingRate;
	vk_caps.multiview = want.multiview.multiview != 0;
	vk_caps.hdr = vk_has (VK_EXT_HDR_METADATA_EXTENSION_NAME);
	vk_caps.second_queue = vk.queue2 != VK_NULL_HANDLE;
	samples = vk_limits.framebufferColorSampleCounts & vk_limits.framebufferDepthSampleCounts & vk_limits.framebufferStencilSampleCounts;
	for (vk_caps.max_samples = vk_on11 ? 4 : 8; vk_caps.max_samples > 1 && !(samples & vk_caps.max_samples); vk_caps.max_samples >>= 1) // (no Quest has 8)
		;
	vk_caps.max_image = (int) vk_limits.maxImageDimension2D;
	for (i = 0; i < m.memoryProperties.memoryHeapCount; i++)
		if (m.memoryProperties.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT)
			vk_caps.memory = q_max (vk_caps.memory, m.memoryProperties.memoryHeaps[i].size);
	q_strlcpy (vk_caps.name, p.properties.deviceName, sizeof (vk_caps.name));
	if (vk_on11)
		q_snprintf (vk_caps.driver, sizeof (vk_caps.driver), "%u.%u.%u", VK_API_VERSION_MAJOR (p.properties.driverVersion), VK_API_VERSION_MINOR (p.properties.driverVersion),
					VK_API_VERSION_PATCH (p.properties.driverVersion));
	else
		q_snprintf (vk_caps.driver, sizeof (vk_caps.driver), "%s %s", driver.driverName, driver.driverInfo);
	Con_SafePrintf ("VK_DEVICE: %s, driver %s, Vulkan %d.%d of %d.%d.%d%s, samples %d, table %u, queues %d,%s%s%s%s%s %d extensions%s\n", vk_caps.name, vk_caps.driver,
					VK_API_VERSION_MAJOR (api), VK_API_VERSION_MINOR (api), VK_API_VERSION_MAJOR (p.properties.apiVersion), VK_API_VERSION_MINOR (p.properties.apiVersion),
					VK_API_VERSION_PATCH (p.properties.apiVersion), mobile ? " (-vkmobile)" : "", vk_caps.max_samples, vk_tablemax, vk.queue2 ? 2 : 1,
					vk_caps.dynamic_blend ? " dynamic blend," : "", vk_caps.viewport_index ? " viewport index," : "", vk_caps.foveation ? " foveation," : "",
					vk_caps.subsampled ? " subsampled," : "", vk_has (VK_EXT_DEVICE_FAULT_EXTENSION_NAME) ? " device fault," : "", (int) numask,
					vk_validating ? ", validation on" : "");
	if (want.lines.bresenhamLines)
		Con_SafePrintf ("vk: Bresenham wound edges\n");
}

static void ForgetFunctions (void)
{
#define VK_FN(name) name = NULL;
#include "vk_functions.inc"
#undef VK_FN
}

static void Close (void)
{
	int i;
	if (vk.device)
		vkDestroyDevice (vk.device, NULL);
	if (messenger)
		vkDestroyDebugUtilsMessengerEXT (vk.instance, messenger, NULL);
	if (vk.instance)
		vkDestroyInstance (vk.instance, NULL);
	messenger = VK_NULL_HANDLE;
	memset (&vk, 0, sizeof (vk));
	vk_validation_print ();
	if (vk_validating)
	{
		for (i = 0; i < nummessages; i++)
			if (messages[i].count > 1)
				Con_SafePrintf ("vk validation: %s x%u\n", messages[i].id, messages[i].count);
		Con_SafePrintf ("vk validation: %u errors%s\n", errors_, apart ? va (", %u counted apart (%u stencil/depth, %u disjoint vertex writes)", apart, apart - vertexApart, vertexApart) : "");
	}
	for (i = 0; i < nummessages; i++)
		free (messages[i].text);
	memset (messages, 0, sizeof (messages));
	nummessages = numaparts = 0;
	diagnostic = NULL;
	vk_validating = vk_named = false;
	SDL_DestroyMutex (queuelock);
	SDL_DestroyMutex (messagelock);
	queuelock = messagelock = NULL;
	ForgetFunctions ();
#ifdef __ANDROID__
	if (byhand.library)
		dlclose (byhand.library);
	memset (&byhand, 0, sizeof (byhand));
#endif
	if (loaderLibrary)
		Sys_CloseLibrary (loaderLibrary);
	loaderLibrary = NULL;
	if (bysdl)
		SDL_Vulkan_UnloadLibrary ();
	bysdl = false;
}

bool qvk_init (const qvk_init_desc *d)
{
	const char *why = NULL;
	if (vk.device)
		return true;
#ifdef __ANDROID__
	vk_on11 = true;
#else
	vk_on11 = d->mobile;
#endif
	api = vk_on11 ? VK_API_VERSION_1_1 : VK_API_VERSION_1_3;
	vk_lost = false;
	plainstart = d->plain;
	vk_fresh = d->fresh;
	errors_ = apart = vertexApart = 0; // (kept after a close: a self-test's verdict counts what came then)
	queuelock = SDL_CreateMutex ();
	messagelock = SDL_CreateMutex ();
	if (!OpenLoader (d->window != NULL))
		why = "This system has no Vulkan: the graphics driver brings it.";
	if (!why)
		why = MakeInstance (d);
	// Trials and replays must use the requested shaders. Falling back to the built-in
	// pack would silently time the same code on both sides of a comparison.
	const int packarg = COM_CheckParm ("-vkpack");
	if (!why && packarg && (packarg + 1 >= com_argc || !vk_pack_load (com_argv[packarg + 1])))
		why = "Cannot load the shader pack requested with -vkpack. Check the path and rebuild it for this executable.";
	if (!why)
		why = PickDevice (bysdl);
	if (!why)
		why = MakeDevice ();
	numhooks = 0; // the device owns no reference to the runtime or vendor that helped create it
	if (why)
	{
		char text[1400];
		q_snprintf (text, sizeof (text), "Quake VR can't start its renderer.\n%s", why);
		Close ();
		Con_SafePrintf ("vk: %s\n", text);
		PL_ErrorDialog (text);
		return false;
	}
	if (d->window && !bysdl)
		Con_SafePrintf ("vk: this video driver has no Vulkan: no swapchain\n");
	FillCaps (d->mobile);
	vk_check_open ();
	vk_thread_open ();
	vk_buffers_open ();
	vk_frame_open ();
	vk_images_open ();
	vk_dump_commands ();
	vk_record_commands ();
	vk_passes_open ();
	vk_sets_open ();
	vk_pipelines_open ();
	vk_window_open (d, bysdl);
	return true;
}

void qvk_shutdown (void)
{
	if (!vk.device)
		return;
	// Device loss skips GPU waits. Even then the recorder must finish with
	// the handles before qvk_wait_idle runs deferred destruction.
	vk_thread_drain ();
	qvk_wait_idle ();
	vk_pace_wait ();
	vk_thread_close ();
	vk_window_close ();
	// Named one by one in the log: Windows can hold any of them up for as long as it clears away another game's
	// video memory that was killed just before (vkDestroyDevice, and the end of a thread that used the GPU: in the kernel).
	VR_TimeQuitMark ("video: GPU idle, swapchain gone");
	vk_copies_close ();
	vk_query_close ();
	vk_check_close ();
	if (VR_QuitBounded () && vk_pipelines_finish ())
		VR_QuitNow ("a pipeline is still being compiled"); // (vkDestroyDevice under a compile is a crash)
	vk_pipelines_close ();
	VR_TimeQuitMark ("video: pipelines and their threads");
	vk_sets_close ();
	vk_passes_close ();
	vk_images_close ();
	vk_buffers_close ();
	vk_frame_close ();
	vk_memory_close ();
	VR_TimeQuitMark ("video: images, buffers, memory");
	Close ();
	VR_TimeQuitMark ("video: Vulkan device");
}

const qvk_caps	 *qvk_device (void) { return &vk_caps; }
const qvk_native *qvk_native_device (void) { return &vk; }

void qvk_device_hooks_add (const qvk_device_hooks *h)
{
	if (numhooks == (int) countof (hooks))
		vk_error ("qvk_device_hooks_add: more than %d", (int) countof (hooks));
	else
		hooks[numhooks++] = *h;
}

void qvk_device_hooks_remove (void *ctx)
{
	int out = 0;
	for (int i = 0; i < numhooks; ++i)
		if (hooks[i].ctx != ctx)
			hooks[out++] = hooks[i];
	numhooks = out;
}

// (recursive: a runtime's call inside our own is fine. Whatever it does comes after all that was submitted before)
void qvk_queue_lock (void)
{
	vk_thread_drain ();
	SDL_LockMutex (queuelock);
}
void qvk_queue_unlock (void) { SDL_UnlockMutex (queuelock); }
void qvk_queue_hold (void) { SDL_LockMutex (queuelock); }

VkResult vk_queue_submit_now (const VkSubmitInfo2 *s)
{
	VkResult r;
	SDL_LockMutex (queuelock);
	r = vkQueueSubmit2 (vk.queue, 1, s, VK_NULL_HANDLE);
	SDL_UnlockMutex (queuelock);
	return r;
}

VkResult vk_queue_submit (const VkSubmitInfo2 *s)
{
	VkResult r;
	if (vk_lost)
		return VK_ERROR_DEVICE_LOST;
	r = vk_thread_on () ? vk_thread_submit (s) : vk_queue_submit_now (s);
	vk_must (r, "vkQueueSubmit2");
	return r;
}

void vk_name (VkObjectType type, uint64_t handle, const char *name)
{
	const VkDebugUtilsObjectNameInfoEXT info = {VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT, NULL, type, handle, name};
	if (vk_named && vkSetDebugUtilsObjectNameEXT)
		vkSetDebugUtilsObjectNameEXT (vk.device, &info);
}

bool vk_format_fits (VkFormat format, VkImageType type, VkImageUsageFlags usage, VkImageCreateFlags flags, int samples)
{
	const VkPhysicalDeviceImageFormatInfo2 info = {
		.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_FORMAT_INFO_2, .format = format, .type = type, .tiling = VK_IMAGE_TILING_OPTIMAL, .usage = usage, .flags = flags};
	VkImageFormatProperties2 p = {.sType = VK_STRUCTURE_TYPE_IMAGE_FORMAT_PROPERTIES_2};
	return vkGetPhysicalDeviceImageFormatProperties2 (vk.gpu, &info, &p) == VK_SUCCESS && (p.imageFormatProperties.sampleCounts & samples);
}
