// Quake/vk/vk_thread.c -- the driver's recording calls on a thread of their own. The core calls vkCmdDraw and its kin as ever, but
// the pointers of vk_functions.inc lead here: each call is written down in a ring, with all that it points to, and the thread makes
// it, in the same order. The main thread pays 10 ns or so for a call instead of the driver's 50 to 500, and nothing for a submit.
// (What NVIDIA's OpenGL driver did by itself, and what DXVK does.)
//
// What stays on the main thread: everything but the calls into a command buffer, its begin and end, vkQueueSubmit2 and a plain
// present.
// - Objects are created there at once and destroyed when the timeline says so, which it does after the thread has submitted.
// - Whoever needs that all has been done says vk_thread_drain: a runtime's or a vendor's call (qvk_queue_lock does it), a wait for
//   the GPU, a read, more command buffers out of the pool that the thread records into, the layer's count of errors.
// - A submit's failure comes back with the next submit or wait.
// - On a headset of its own (caps.tiler) it also gives the eyes' images back to the runtime and ends the frame (qvk_queue_later).
// -vknothread: every call is made at once by the main thread, for comparisons and to look for a fault.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_pacer.h"
#include "../vr/vr_api_runtime.h"
#include "../vr/vr_profile.h"
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#else
#include "SDL.h"
#endif

#define RING (2u << 20) // bytes, a power of two: some 30,000 draws
#define KICK 4096u		// bytes that are written before the thread hears of them, unless a pass, a buffer or a submit ends before

typedef struct call_s {
	void (*run) (const struct call_s *c);
	VkCommandBuffer cb;
	uint32_t		bytes; // with what follows it
} call_t;

static byte			*ring;
static SDL_Thread	*thread;
static SDL_sem		*work, *idle;
static bool			 on;
static SDL_threadID	 mainthread;
static uint64_t		 written, told; // the main thread's: bytes written so far, and those that the thread was told of
static double		 waited;		// seconds that the main thread stood in vk_thread_drain

// Shared, each on a cache line of its own.
static struct {
	uint64_t published;
	char	 pad0[120];
	uint64_t done;
	char	 pad1[120];
	int32_t	 asleep, waiting, stop, result; // result: the first failed submit's
	char	 pad2[112];
} shared;

#define LOAD(x)		__atomic_load_n (&(x), __ATOMIC_ACQUIRE)
#define STORE(x, v) __atomic_store_n (&(x), (v), __ATOMIC_RELEASE)


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The main thread's side.

static void Publish (void)
{
	if (told == written)
		return;
	told = written;
	__atomic_store_n (&shared.published, written, __ATOMIC_SEQ_CST);
	if (__atomic_load_n (&shared.asleep, __ATOMIC_SEQ_CST) && __atomic_exchange_n (&shared.asleep, 0, __ATOMIC_SEQ_CST))
		SDL_SemPost (work);
}

static void WaitFor (uint64_t place)
{
	int spins;
	Publish ();
	for (spins = 0; LOAD (shared.done) < place; spins++)
		if (spins < 2000)
			vk_spin_pause ();
		else
		{
			__atomic_store_n (&shared.waiting, 1, __ATOMIC_SEQ_CST);
			// As with asleep, cancel only if the other side has not claimed
			// the wakeup. Otherwise consume exactly the one post it owes us.
			if (__atomic_load_n (&shared.done, __ATOMIC_SEQ_CST) < place ||
				!__atomic_exchange_n (&shared.waiting, 0, __ATOMIC_SEQ_CST))
				SDL_SemWait (idle);
		}
}

void vk_thread_drain (void)
{
	double then;
	if (!on || SDL_ThreadID () != mainthread)
		return;
	if (LOAD (shared.done) == written)
		return;
	VR_ProfileBegin ("recording thread wait");
	then = Sys_DoubleTime ();
	WaitFor (written);
	waited += Sys_DoubleTime () - then;
	VR_ProfileEnd ();
}

double vk_thread_waited (void) { return waited; }
bool   vk_thread_on (void) { return on; }

// Not a place in the ring's order: what the thread does with nothing.
static void Skip (const call_t *c) { (void) c; }

static void *New (void (*run) (const call_t *c), VkCommandBuffer cb, size_t size)
{
	uint32_t bytes = (uint32_t) ((size + 7) & ~(size_t) 7), at = (uint32_t) written & (RING - 1);
	call_t	*c;
	if (written - told >= KICK)
		Publish ();
	if (bytes > RING / 4)
		Sys_Error ("vk_thread: a call of %u bytes", bytes);
	if (at + bytes > RING)
	{ // the ring's end: nothing lies across it
		const uint32_t rest = RING - at;
		if (written + rest > LOAD (shared.done) + RING)
			WaitFor (written + rest - RING);
		c = (call_t *) (ring + at);
		if (rest >= sizeof (*c))
		{
			c->run = Skip;
			c->bytes = rest;
		} // (else the thread sees that no call fits there)
		written += rest;
		at = 0;
	}
	if (written + bytes > LOAD (shared.done) + RING)
		WaitFor (written + bytes - RING);
	c = (call_t *) (ring + at);
	c->run = run;
	c->cb = cb;
	c->bytes = bytes;
	written += bytes;
	return c;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The thread's.

static void Make_Later (const call_t *c);

static void Done (uint64_t at)
{
	__atomic_store_n (&shared.done, at, __ATOMIC_SEQ_CST);
	if (__atomic_load_n (&shared.waiting, __ATOMIC_SEQ_CST) && __atomic_exchange_n (&shared.waiting, 0, __ATOMIC_SEQ_CST))
		SDL_SemPost (idle);
}

static int SDLCALL Run (void *arg)
{
	uint64_t at = 0;
	VR_PreferFastCores ();
	// How long it looks for more before it sleeps: waking it costs the main thread some 5 us. A headset has no core to spare.
	const double patience = vk_caps.tiler ? 0.00002 : 0.0001;
	(void) arg;
	for (;;)
	{
		uint64_t end = LOAD (shared.published);
		if (at == end)
		{
			const double then = Sys_DoubleTime ();
			while ((end = LOAD (shared.published)) == at && Sys_DoubleTime () - then < patience)
				vk_spin_pause ();
			if (at == end)
			{
				if (LOAD (shared.stop))
					break;
				__atomic_store_n (&shared.asleep, 1, __ATOMIC_SEQ_CST);
				if (__atomic_load_n (&shared.published, __ATOMIC_SEQ_CST) != at || LOAD (shared.stop))
				{ // it came just now: whoever clears the flag has the post on their side
					if (!__atomic_exchange_n (&shared.asleep, 0, __ATOMIC_SEQ_CST))
						SDL_SemWait (work);
				}
				else
					SDL_SemWait (work);
				continue;
			}
		}
		while (at < end)
		{
			const uint32_t place = (uint32_t) at & (RING - 1);
			const call_t  *c = (const call_t *) (ring + place);
			if (RING - place < sizeof (*c))
			{
				at += RING - place;
				continue;
			}
			c->run (c);
			at += c->bytes;
			if (c->run == Make_Later && at < end)
				Done (at); // (who waits for it doesn't wait for what was written after it)
		}
		Done (at);
	}
	return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The calls. real_X is the driver's, Put_X stands in vkX's place, Make_X is what the thread does with what Put_X wrote.

#define CALL(name) static PFN_##name real_##name

#define PLAIN0(name)                                                                                                          \
	CALL (name);                                                                                                              \
	static void Make_##name (const call_t *c) { real_##name (c->cb); }                                                        \
	static VKAPI_ATTR void VKAPI_CALL Put_##name (VkCommandBuffer cb) { New (Make_##name, cb, sizeof (call_t)); }
#define PLAIN1(name, A)                                                                                                       \
	CALL (name);                                                                                                              \
	typedef struct {                                                                                                          \
		call_t c;                                                                                                             \
		A	   a;                                                                                                             \
	} name##_t;                                                                                                               \
	static void Make_##name (const call_t *c)                                                                                 \
	{                                                                                                                         \
		const name##_t *o = (const name##_t *) c;                                                                             \
		real_##name (c->cb, o->a);                                                                                            \
	}                                                                                                                         \
	static VKAPI_ATTR void VKAPI_CALL Put_##name (VkCommandBuffer cb, A a)                                                    \
	{                                                                                                                         \
		name##_t *o = (name##_t *) New (Make_##name, cb, sizeof (*o));                                                        \
		o->a = a;                                                                                                             \
	}
#define PLAIN2(name, A, B)                                                                                                    \
	CALL (name);                                                                                                              \
	typedef struct {                                                                                                          \
		call_t c;                                                                                                             \
		B	   b;                                                                                                             \
		A	   a;                                                                                                             \
	} name##_t;                                                                                                               \
	static void Make_##name (const call_t *c)                                                                                 \
	{                                                                                                                         \
		const name##_t *o = (const name##_t *) c;                                                                             \
		real_##name (c->cb, o->a, o->b);                                                                                      \
	}                                                                                                                         \
	static VKAPI_ATTR void VKAPI_CALL Put_##name (VkCommandBuffer cb, A a, B b)                                               \
	{                                                                                                                         \
		name##_t *o = (name##_t *) New (Make_##name, cb, sizeof (*o));                                                        \
		o->a = a;                                                                                                             \
		o->b = b;                                                                                                             \
	}
#define PLAIN3(name, A, B, C)                                                                                                 \
	CALL (name);                                                                                                              \
	typedef struct {                                                                                                          \
		call_t h;                                                                                                             \
		A	   a;                                                                                                             \
		B	   b;                                                                                                             \
		C	   c;                                                                                                             \
	} name##_t;                                                                                                               \
	static void Make_##name (const call_t *c)                                                                                 \
	{                                                                                                                         \
		const name##_t *o = (const name##_t *) c;                                                                             \
		real_##name (c->cb, o->a, o->b, o->c);                                                                                \
	}                                                                                                                         \
	static VKAPI_ATTR void VKAPI_CALL Put_##name (VkCommandBuffer cb, A a, B b, C c)                                          \
	{                                                                                                                         \
		name##_t *o = (name##_t *) New (Make_##name, cb, sizeof (*o));                                                        \
		o->a = a;                                                                                                             \
		o->b = b;                                                                                                             \
		o->c = c;                                                                                                             \
	}
#define PLAIN4(name, A, B, C, D)                                                                                              \
	CALL (name);                                                                                                              \
	typedef struct {                                                                                                          \
		call_t h;                                                                                                             \
		A	   a;                                                                                                             \
		B	   b;                                                                                                             \
		C	   c;                                                                                                             \
		D	   d;                                                                                                             \
	} name##_t;                                                                                                               \
	static void Make_##name (const call_t *c)                                                                                 \
	{                                                                                                                         \
		const name##_t *o = (const name##_t *) c;                                                                             \
		real_##name (c->cb, o->a, o->b, o->c, o->d);                                                                          \
	}                                                                                                                         \
	static VKAPI_ATTR void VKAPI_CALL Put_##name (VkCommandBuffer cb, A a, B b, C c, D d)                                     \
	{                                                                                                                         \
		name##_t *o = (name##_t *) New (Make_##name, cb, sizeof (*o));                                                        \
		o->a = a;                                                                                                             \
		o->b = b;                                                                                                             \
		o->c = c;                                                                                                             \
		o->d = d;                                                                                                             \
	}
#define PLAIN5(name, A, B, C, D, E)                                                                                           \
	CALL (name);                                                                                                              \
	typedef struct {                                                                                                          \
		call_t h;                                                                                                             \
		A	   a;                                                                                                             \
		B	   b;                                                                                                             \
		C	   c;                                                                                                             \
		D	   d;                                                                                                             \
		E	   e;                                                                                                             \
	} name##_t;                                                                                                               \
	static void Make_##name (const call_t *c)                                                                                 \
	{                                                                                                                         \
		const name##_t *o = (const name##_t *) c;                                                                             \
		real_##name (c->cb, o->a, o->b, o->c, o->d, o->e);                                                                    \
	}                                                                                                                         \
	static VKAPI_ATTR void VKAPI_CALL Put_##name (VkCommandBuffer cb, A a, B b, C c, D d, E e)                                \
	{                                                                                                                         \
		name##_t *o = (name##_t *) New (Make_##name, cb, sizeof (*o));                                                        \
		o->a = a;                                                                                                             \
		o->b = b;                                                                                                             \
		o->c = c;                                                                                                             \
		o->d = d;                                                                                                             \
		o->e = e;                                                                                                             \
	}

PLAIN2 (vkCmdBindPipeline, VkPipelineBindPoint, VkPipeline)
PLAIN3 (vkCmdBindIndexBuffer, VkBuffer, VkDeviceSize, VkIndexType)
PLAIN3 (vkCmdSetDepthBias, float, float, float)
PLAIN2 (vkCmdSetStencilReference, VkStencilFaceFlags, uint32_t)
PLAIN2 (vkCmdSetStencilCompareMask, VkStencilFaceFlags, uint32_t)
PLAIN2 (vkCmdSetStencilWriteMask, VkStencilFaceFlags, uint32_t)
PLAIN5 (vkCmdSetStencilOp, VkStencilFaceFlags, VkStencilOp, VkStencilOp, VkStencilOp, VkCompareOp)
PLAIN1 (vkCmdSetStencilTestEnable, VkBool32)
PLAIN1 (vkCmdSetCullMode, VkCullModeFlags)
PLAIN1 (vkCmdSetFrontFace, VkFrontFace)
PLAIN1 (vkCmdSetPrimitiveTopology, VkPrimitiveTopology)
PLAIN1 (vkCmdSetDepthTestEnable, VkBool32)
PLAIN1 (vkCmdSetDepthWriteEnable, VkBool32)
PLAIN1 (vkCmdSetDepthCompareOp, VkCompareOp)
PLAIN1 (vkCmdSetDepthBiasEnable, VkBool32)
PLAIN4 (vkCmdDraw, uint32_t, uint32_t, uint32_t, uint32_t)
PLAIN5 (vkCmdDrawIndexed, uint32_t, uint32_t, uint32_t, int32_t, uint32_t)
PLAIN4 (vkCmdDrawIndirect, VkBuffer, VkDeviceSize, uint32_t, uint32_t)
PLAIN4 (vkCmdDrawIndexedIndirect, VkBuffer, VkDeviceSize, uint32_t, uint32_t)
PLAIN3 (vkCmdDispatch, uint32_t, uint32_t, uint32_t)
PLAIN2 (vkCmdDispatchIndirect, VkBuffer, VkDeviceSize)
PLAIN4 (vkCmdFillBuffer, VkBuffer, VkDeviceSize, VkDeviceSize, uint32_t)
PLAIN3 (vkCmdBeginQuery, VkQueryPool, uint32_t, VkQueryControlFlags)
PLAIN2 (vkCmdEndQuery, VkQueryPool, uint32_t)
PLAIN3 (vkCmdWriteTimestamp2, VkPipelineStageFlags2, VkQueryPool, uint32_t)
PLAIN0 (vkCmdEndDebugUtilsLabelEXT)

// ---- one list of things behind the numbers
#define LISTED(name, T)                                                                                                       \
	CALL (name);                                                                                                              \
	typedef struct {                                                                                                          \
		call_t	 c;                                                                                                           \
		uint32_t first, count;                                                                                                \
		T		 list[];                                                                                                      \
	} name##_t;                                                                                                               \
	static void Make_##name (const call_t *c)                                                                                 \
	{                                                                                                                         \
		const name##_t *o = (const name##_t *) c;                                                                             \
		real_##name (c->cb, o->first, o->count, o->list);                                                                     \
	}                                                                                                                         \
	static VKAPI_ATTR void VKAPI_CALL Put_##name (VkCommandBuffer cb, uint32_t first, uint32_t count, const T *list)          \
	{                                                                                                                         \
		name##_t *o = (name##_t *) New (Make_##name, cb, sizeof (*o) + count * sizeof (T));                                   \
		o->first = first;                                                                                                     \
		o->count = count;                                                                                                     \
		memcpy (o->list, list, count * sizeof (T));                                                                           \
	}
LISTED (vkCmdSetViewport, VkViewport)
LISTED (vkCmdSetScissor, VkRect2D)
LISTED (vkCmdSetColorBlendEnableEXT, VkBool32)
LISTED (vkCmdSetColorBlendEquationEXT, VkColorBlendEquationEXT)
LISTED (vkCmdSetColorWriteMaskEXT, VkColorComponentFlags)

CALL (vkCmdSetFragmentShadingRateKHR);
typedef struct {
	call_t							   c;
	VkExtent2D						   size;
	VkFragmentShadingRateCombinerOpKHR ops[2];
} rate_t;
static void Make_Rate (const call_t *c)
{
	const rate_t *o = (const rate_t *) c;
	real_vkCmdSetFragmentShadingRateKHR (c->cb, &o->size, o->ops);
}
static VKAPI_ATTR void VKAPI_CALL Put_vkCmdSetFragmentShadingRateKHR (VkCommandBuffer cb, const VkExtent2D *size, const VkFragmentShadingRateCombinerOpKHR ops[2])
{
	rate_t *o = (rate_t *) New (Make_Rate, cb, sizeof (*o));
	o->size = *size;
	o->ops[0] = ops[0];
	o->ops[1] = ops[1];
}

CALL (vkCmdPushConstants);
typedef struct {
	call_t			   c;
	VkPipelineLayout   layout;
	VkShaderStageFlags stages;
	uint32_t		   ofs, size, pad;
	byte			   data[];
} push_t;
static void Make_Push (const call_t *c)
{
	const push_t *o = (const push_t *) c;
	real_vkCmdPushConstants (c->cb, o->layout, o->stages, o->ofs, o->size, o->data);
}
static VKAPI_ATTR void VKAPI_CALL Put_vkCmdPushConstants (VkCommandBuffer cb, VkPipelineLayout layout, VkShaderStageFlags stages, uint32_t ofs, uint32_t size, const void *data)
{
	push_t *o = (push_t *) New (Make_Push, cb, sizeof (*o) + size);
	o->layout = layout;
	o->stages = stages;
	o->ofs = ofs;
	o->size = size;
	memcpy (o->data, data, size);
}

CALL (vkCmdBindDescriptorSets);
typedef struct {
	call_t				c;
	VkPipelineLayout	layout;
	VkPipelineBindPoint point;
	uint32_t			first, count, offsets;
	VkDescriptorSet		sets[]; // the offsets behind them
} bind_t;
static void Make_Bind (const call_t *c)
{
	const bind_t *o = (const bind_t *) c;
	real_vkCmdBindDescriptorSets (c->cb, o->point, o->layout, o->first, o->count, o->sets, o->offsets, (const uint32_t *) (o->sets + o->count));
}
static VKAPI_ATTR void VKAPI_CALL Put_vkCmdBindDescriptorSets (VkCommandBuffer cb, VkPipelineBindPoint point, VkPipelineLayout layout, uint32_t first, uint32_t count,
															   const VkDescriptorSet *sets, uint32_t offsets, const uint32_t *offset)
{
	bind_t *o = (bind_t *) New (Make_Bind, cb, sizeof (*o) + count * sizeof (*sets) + offsets * sizeof (*offset));
	o->layout = layout;
	o->point = point;
	o->first = first;
	o->count = count;
	o->offsets = offsets;
	memcpy (o->sets, sets, count * sizeof (*sets));
	if (offsets)
		memcpy (o->sets + count, offset, offsets * sizeof (*offset));
}

// Each write's one buffer or image (all that vk_bind_given pushes).
CALL (vkCmdPushDescriptorSetKHR);
typedef struct {
	uint32_t binding, type;
	union {
		VkDescriptorBufferInfo buffer;
		VkDescriptorImageInfo  image;
	} u;
} pushed_t;
typedef struct {
	call_t				c;
	VkPipelineLayout	layout;
	VkPipelineBindPoint point;
	uint32_t			set, count, pad;
	pushed_t			list[];
} pushset_t;
#define MOST_PUSHED 32
static bool OfImage (VkDescriptorType t) { return t == VK_DESCRIPTOR_TYPE_STORAGE_IMAGE || t == VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT; }
static void Make_PushSet (const call_t *c)
{
	const pushset_t		*o = (const pushset_t *) c;
	VkWriteDescriptorSet w[MOST_PUSHED];
	uint32_t			 i;
	for (i = 0; i < o->count; i++)
	{
		w[i] = (VkWriteDescriptorSet) {
			.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstBinding = o->list[i].binding, .descriptorCount = 1, .descriptorType = (VkDescriptorType) o->list[i].type};
		if (OfImage (w[i].descriptorType))
			w[i].pImageInfo = &o->list[i].u.image;
		else
			w[i].pBufferInfo = &o->list[i].u.buffer;
	}
	real_vkCmdPushDescriptorSetKHR (c->cb, o->point, o->layout, o->set, o->count, w);
}
static VKAPI_ATTR void VKAPI_CALL Put_vkCmdPushDescriptorSetKHR (VkCommandBuffer cb, VkPipelineBindPoint point, VkPipelineLayout layout, uint32_t set, uint32_t count,
																 const VkWriteDescriptorSet *w)
{
	pushset_t *o;
	uint32_t   i;
	if (count > MOST_PUSHED)
		Sys_Error ("vk_thread: %u pushed descriptors", count);
	o = (pushset_t *) New (Make_PushSet, cb, sizeof (*o) + count * sizeof (pushed_t));
	o->layout = layout;
	o->point = point;
	o->set = set;
	o->count = count;
	for (i = 0; i < count; i++)
	{
		o->list[i].binding = w[i].dstBinding;
		o->list[i].type = w[i].descriptorType;
		if (OfImage (w[i].descriptorType))
			o->list[i].u.image = *w[i].pImageInfo;
		else
			o->list[i].u.buffer = *w[i].pBufferInfo;
	}
}

CALL (vkCmdBindVertexBuffers2);
typedef struct {
	call_t		 c;
	uint32_t	 first, pad;
	VkBuffer	 buffer;
	VkDeviceSize ofs;
} vertices_t;
static void Make_Vertices (const call_t *c)
{
	const vertices_t *o = (const vertices_t *) c;
	real_vkCmdBindVertexBuffers2 (c->cb, o->first, 1, &o->buffer, &o->ofs, NULL, NULL);
}
static VKAPI_ATTR void VKAPI_CALL Put_vkCmdBindVertexBuffers2 (VkCommandBuffer cb, uint32_t first, uint32_t count, const VkBuffer *buffers, const VkDeviceSize *ofs,
															   const VkDeviceSize *sizes, const VkDeviceSize *strides)
{
	uint32_t i;
	if (sizes || strides)
		Sys_Error ("vk_thread: vertex buffers with sizes or strides");
	for (i = 0; i < count; i++)
	{
		vertices_t *o = (vertices_t *) New (Make_Vertices, cb, sizeof (*o));
		o->first = first + i;
		o->buffer = buffers[i];
		o->ofs = ofs[i];
	}
}

// ---- barriers
CALL (vkCmdPipelineBarrier2);
typedef struct {
	call_t				  c;
	uint32_t			  memories, buffers, images, flags;
	VkImageMemoryBarrier2 list[]; // then the buffers', then the memories'
} barrier_t;
static void Make_Barrier (const call_t *c)
{
	const barrier_t				 *o = (const barrier_t *) c;
	const VkBufferMemoryBarrier2 *buffers = (const VkBufferMemoryBarrier2 *) (o->list + o->images);
	const VkDependencyInfo		  d = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
									   .dependencyFlags = o->flags,
									   .memoryBarrierCount = o->memories,
									   .pMemoryBarriers = (const VkMemoryBarrier2 *) (buffers + o->buffers),
									   .bufferMemoryBarrierCount = o->buffers,
									   .pBufferMemoryBarriers = buffers,
									   .imageMemoryBarrierCount = o->images,
									   .pImageMemoryBarriers = o->list};
	real_vkCmdPipelineBarrier2 (c->cb, &d);
}
static VKAPI_ATTR void VKAPI_CALL Put_vkCmdPipelineBarrier2 (VkCommandBuffer cb, const VkDependencyInfo *d)
{
	const size_t images = d->imageMemoryBarrierCount * sizeof (VkImageMemoryBarrier2), buffers = d->bufferMemoryBarrierCount * sizeof (VkBufferMemoryBarrier2),
				 memories = d->memoryBarrierCount * sizeof (VkMemoryBarrier2);
	barrier_t *o = (barrier_t *) New (Make_Barrier, cb, sizeof (*o) + images + buffers + memories);
	byte	  *to = (byte *) o->list;
	o->memories = d->memoryBarrierCount;
	o->buffers = d->bufferMemoryBarrierCount;
	o->images = d->imageMemoryBarrierCount;
	o->flags = d->dependencyFlags;
	if (images)
		memcpy (to, d->pImageMemoryBarriers, images);
	if (buffers)
		memcpy (to + images, d->pBufferMemoryBarriers, buffers);
	if (memories)
		memcpy (to + images + buffers, d->pMemoryBarriers, memories);
}

// ---- passes. Their steps are recorded in the command buffer itself
static const VkSubpassBeginInfo inlined = {.sType = VK_STRUCTURE_TYPE_SUBPASS_BEGIN_INFO, .contents = VK_SUBPASS_CONTENTS_INLINE};
static const VkSubpassEndInfo	ended = {.sType = VK_STRUCTURE_TYPE_SUBPASS_END_INFO};
CALL (vkCmdBeginRenderPass2);
CALL (vkCmdNextSubpass2);
CALL (vkCmdEndRenderPass2);
typedef struct {
	call_t				  c;
	VkRenderPassBeginInfo info;
	VkClearValue		  clears[];
} pass_t;
static void Make_Pass (const call_t *c)
{
	const pass_t		 *o = (const pass_t *) c;
	VkRenderPassBeginInfo info = o->info;
	info.pClearValues = o->clears;
	real_vkCmdBeginRenderPass2 (c->cb, &info, &inlined);
}
static VKAPI_ATTR void VKAPI_CALL Put_vkCmdBeginRenderPass2 (VkCommandBuffer cb, const VkRenderPassBeginInfo *info, const VkSubpassBeginInfo *how)
{
	pass_t *o = (pass_t *) New (Make_Pass, cb, sizeof (*o) + info->clearValueCount * sizeof (VkClearValue));
	if (info->pNext || how->contents != VK_SUBPASS_CONTENTS_INLINE)
		Sys_Error ("vk_thread: a render pass with more than it knows");
	o->info = *info;
	memcpy (o->clears, info->pClearValues, info->clearValueCount * sizeof (VkClearValue));
}
static void Make_Next (const call_t *c) { real_vkCmdNextSubpass2 (c->cb, &inlined, &ended); }
static VKAPI_ATTR void VKAPI_CALL Put_vkCmdNextSubpass2 (VkCommandBuffer cb, const VkSubpassBeginInfo *how, const VkSubpassEndInfo *end)
{
	(void) how;
	(void) end;
	New (Make_Next, cb, sizeof (call_t));
}
static void Make_EndPass (const call_t *c) { real_vkCmdEndRenderPass2 (c->cb, &ended); }
static VKAPI_ATTR void VKAPI_CALL Put_vkCmdEndRenderPass2 (VkCommandBuffer cb, const VkSubpassEndInfo *end)
{
	(void) end;
	New (Make_EndPass, cb, sizeof (call_t));
	Publish ();
}

CALL (vkCmdClearAttachments);
typedef struct {
	call_t			  c;
	VkClearAttachment what;
	VkClearRect		  where;
} clearpart_t;
static void Make_ClearPart (const call_t *c)
{
	const clearpart_t *o = (const clearpart_t *) c;
	real_vkCmdClearAttachments (c->cb, 1, &o->what, 1, &o->where);
}
static VKAPI_ATTR void VKAPI_CALL Put_vkCmdClearAttachments (VkCommandBuffer cb, uint32_t count, const VkClearAttachment *what, uint32_t rects, const VkClearRect *where)
{
	uint32_t i, k;
	for (i = 0; i < count; i++)
		for (k = 0; k < rects; k++)
		{
			clearpart_t *o = (clearpart_t *) New (Make_ClearPart, cb, sizeof (*o));
			o->what = what[i];
			o->where = where[k];
		}
}

// ---- clears and copies
#define CLEARS(name, V)                                                                                                       \
	CALL (name);                                                                                                              \
	typedef struct {                                                                                                          \
		call_t					c;                                                                                            \
		VkImage					image;                                                                                        \
		VkImageLayout			layout;                                                                                       \
		V						value;                                                                                        \
		uint32_t				count;                                                                                        \
		VkImageSubresourceRange ranges[];                                                                                     \
	} name##_t;                                                                                                               \
	static void Make_##name (const call_t *c)                                                                                 \
	{                                                                                                                         \
		const name##_t *o = (const name##_t *) c;                                                                             \
		real_##name (c->cb, o->image, o->layout, &o->value, o->count, o->ranges);                                             \
	}                                                                                                                         \
	static VKAPI_ATTR void VKAPI_CALL Put_##name (VkCommandBuffer cb, VkImage image, VkImageLayout layout, const V *value,    \
												  uint32_t count, const VkImageSubresourceRange *ranges)                      \
	{                                                                                                                         \
		name##_t *o = (name##_t *) New (Make_##name, cb, sizeof (*o) + count * sizeof (*ranges));                             \
		o->image = image;                                                                                                     \
		o->layout = layout;                                                                                                   \
		o->value = *value;                                                                                                    \
		o->count = count;                                                                                                     \
		memcpy (o->ranges, ranges, count * sizeof (*ranges));                                                                 \
	}
CLEARS (vkCmdClearColorImage, VkClearColorValue)
CLEARS (vkCmdClearDepthStencilImage, VkClearDepthStencilValue)

#define COPIES(name, I, R)                                                                                                    \
	CALL (name);                                                                                                              \
	typedef struct {                                                                                                          \
		call_t c;                                                                                                             \
		I	   info;                                                                                                          \
		R	   parts[];                                                                                                       \
	} name##_t;                                                                                                               \
	static void Make_##name (const call_t *c)                                                                                 \
	{                                                                                                                         \
		const name##_t *o = (const name##_t *) c;                                                                             \
		I				info = o->info;                                                                                       \
		info.pRegions = o->parts;                                                                                             \
		real_##name (c->cb, &info);                                                                                           \
	}                                                                                                                         \
	static VKAPI_ATTR void VKAPI_CALL Put_##name (VkCommandBuffer cb, const I *info)                                          \
	{                                                                                                                         \
		name##_t *o = (name##_t *) New (Make_##name, cb, sizeof (*o) + info->regionCount * sizeof (R));                       \
		o->info = *info;                                                                                                      \
		memcpy (o->parts, info->pRegions, info->regionCount * sizeof (R));                                                    \
	}
COPIES (vkCmdCopyBuffer2, VkCopyBufferInfo2, VkBufferCopy2)
COPIES (vkCmdCopyImage2, VkCopyImageInfo2, VkImageCopy2)
COPIES (vkCmdCopyBufferToImage2, VkCopyBufferToImageInfo2, VkBufferImageCopy2)
COPIES (vkCmdCopyImageToBuffer2, VkCopyImageToBufferInfo2, VkBufferImageCopy2)
COPIES (vkCmdBlitImage2, VkBlitImageInfo2, VkImageBlit2)
COPIES (vkCmdResolveImage2, VkResolveImageInfo2, VkImageResolve2)

CALL (vkCmdBeginDebugUtilsLabelEXT);
typedef struct {
	call_t c;
	char   name[];
} label_t;
static void Make_Label (const call_t *c)
{
	const VkDebugUtilsLabelEXT info = {.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT, .pLabelName = ((const label_t *) c)->name};
	real_vkCmdBeginDebugUtilsLabelEXT (c->cb, &info);
}
static VKAPI_ATTR void VKAPI_CALL Put_vkCmdBeginDebugUtilsLabelEXT (VkCommandBuffer cb, const VkDebugUtilsLabelEXT *info)
{
	const size_t size = strlen (info->pLabelName) + 1;
	label_t		*o = (label_t *) New (Make_Label, cb, sizeof (*o) + size);
	memcpy (o->name, info->pLabelName, size);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Command buffers and submits.

static void Failed (VkResult r)
{
	int32_t good = VK_SUCCESS;
	if (r < 0)
		__atomic_compare_exchange_n (&shared.result, &good, (int32_t) r, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
}

CALL (vkBeginCommandBuffer);
CALL (vkEndCommandBuffer);
typedef struct {
	call_t					  c;
	VkCommandBufferUsageFlags flags;
} begin_t;
static void Make_Begin (const call_t *c)
{
	const VkCommandBufferBeginInfo info = {.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, .flags = ((const begin_t *) c)->flags};
	Failed (real_vkBeginCommandBuffer (c->cb, &info));
}
static VKAPI_ATTR VkResult VKAPI_CALL Put_vkBeginCommandBuffer (VkCommandBuffer cb, const VkCommandBufferBeginInfo *info)
{
	((begin_t *) New (Make_Begin, cb, sizeof (begin_t)))->flags = info->flags;
	return VK_SUCCESS;
}
static void Make_End (const call_t *c) { Failed (real_vkEndCommandBuffer (c->cb)); }
static VKAPI_ATTR VkResult VKAPI_CALL Put_vkEndCommandBuffer (VkCommandBuffer cb)
{
	New (Make_End, cb, sizeof (call_t));
	return VK_SUCCESS;
}

typedef struct {
	call_t						   c;
	uint32_t					   waits, buffers, signals;
	bool						   latency;
	VkLatencySubmissionPresentIdNV id;
	VkSemaphoreSubmitInfo		   semaphores[4]; // the waits, then the signals
	VkCommandBufferSubmitInfo	   list[];
} submit_t;
static void Make_Submit (const call_t *c)
{
	const submit_t	   *o = (const submit_t *) c;
	const VkSubmitInfo2 info = {.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
								.pNext = o->latency ? &o->id : NULL,
								.waitSemaphoreInfoCount = o->waits,
								.pWaitSemaphoreInfos = o->semaphores,
								.commandBufferInfoCount = o->buffers,
								.pCommandBufferInfos = o->list,
								.signalSemaphoreInfoCount = o->signals,
								.pSignalSemaphoreInfos = o->semaphores + o->waits};
	if (LOAD (shared.result) >= 0)
		Failed (vk_queue_submit_now (&info));
}

VkResult vk_thread_result (void) { return (VkResult) LOAD (shared.result); }

VkResult vk_thread_submit (const VkSubmitInfo2 *s)
{
	submit_t *o;
	const VkBaseInStructure *next = (const VkBaseInStructure *) s->pNext;
	if (s->flags || (next && (next->sType != VK_STRUCTURE_TYPE_LATENCY_SUBMISSION_PRESENT_ID_NV || next->pNext)))
	{
		// Replay only knows the single Reflex structure. Submit anything else
		// in order while the caller still owns the entire chain.
		vk_thread_drain ();
		if (vk_thread_result () >= 0)
			Failed (vk_queue_submit_now (s));
		return vk_thread_result ();
	}
	if (s->waitSemaphoreInfoCount + s->signalSemaphoreInfoCount > countof (o->semaphores))
		Sys_Error ("vk_thread: a submit of %u semaphores", s->waitSemaphoreInfoCount + s->signalSemaphoreInfoCount);
	o = (submit_t *) New (Make_Submit, VK_NULL_HANDLE, sizeof (*o) + s->commandBufferInfoCount * sizeof (*s->pCommandBufferInfos));
	o->waits = s->waitSemaphoreInfoCount;
	o->buffers = s->commandBufferInfoCount;
	o->signals = s->signalSemaphoreInfoCount;
	o->latency = s->pNext != NULL; // (vk_reflex_submission's, the only one there is)
	if (o->latency)
	{
		o->id = *(const VkLatencySubmissionPresentIdNV *) s->pNext;
		o->id.pNext = NULL;
	}
	if (o->waits)
		memcpy (o->semaphores, s->pWaitSemaphoreInfos, o->waits * sizeof (o->semaphores[0]));
	memcpy (o->semaphores + o->waits, s->pSignalSemaphoreInfos, o->signals * sizeof (o->semaphores[0]));
	memcpy (o->list, s->pCommandBufferInfos, o->buffers * sizeof (o->list[0]));
	Publish ();
	return vk_thread_result ();
}

// The mirror has its own queue. Wake the presenter only once the draw that signals its binary semaphore has
// actually been submitted. No wait for the GPU, and a slow desktop cannot stall recording of the next eye.
static void Make_Mirror (const call_t *c)
{
	(void) c;
	vk_pace_ready (vk_thread_result ());
}

void vk_thread_mirror (void)
{
	New (Make_Mirror, VK_NULL_HANDLE, sizeof (call_t));
	Publish ();
}

// One present at a time: its answer is asked for before the next image is acquired or the swapchain changes.
typedef struct {
	call_t			 c;
	VkSwapchainKHR	 chain;
	vk_present_image image;
	uint64_t		 frame;
} present_t;
static uint64_t presentplace; // the ring's place behind the present, 0: none is out
static VkResult presentresult;
static void		Make_Present (const call_t *c)
{
	const present_t *o = (const present_t *) c;
	const int32_t	 failed = LOAD (shared.result); // (its semaphore would never be signalled)
	presentresult = failed < 0 ? (VkResult) failed : vk_present_one (o->chain, &o->image, o->frame);
}

void vk_thread_present (VkSwapchainKHR chain, const vk_present_image *image, uint64_t frame)
{
	present_t *o = (present_t *) New (Make_Present, VK_NULL_HANDLE, sizeof (*o));
	o->chain = chain;
	o->image = *image;
	o->frame = frame;
	presentplace = written;
	Publish ();
}

bool vk_thread_presented (VkResult *r)
{
	if (!presentplace)
		return false;
	if (LOAD (shared.done) < presentplace)
	{
		VR_ProfileBegin ("present wait");
		WaitFor (presentplace);
		VR_ProfileEnd ();
	}
	presentplace = 0;
	*r = presentresult;
	return true;
}

// A runtime's calls at a frame's end (vr_backend_openxr_frame.cpp): they need the submits before them, and nobody on the main
// thread needs them before the next frame.
typedef struct {
	call_t c;
	void (*fn) (void *ctx);
	void *ctx;
} later_t;
static void Make_Later (const call_t *c)
{
	const later_t *o = (const later_t *) c;
	o->fn (o->ctx);
}

uint64_t qvk_queue_later (void (*fn) (void *ctx), void *ctx)
{
	later_t *o;
	if (!on || SDL_ThreadID () != mainthread)
		return 0;
	o = (later_t *) New (Make_Later, VK_NULL_HANDLE, sizeof (*o));
	o->fn = fn;
	o->ctx = ctx;
	Publish ();
	return written;
}

void qvk_queue_later_wait (uint64_t place)
{
	// (closed since, perhaps open again: vk_thread_close has done all that there was)
	if (!on || SDL_ThreadID () != mainthread || place > written || LOAD (shared.done) >= place)
		return;
	VR_ProfileBegin ("xr end wait");
	WaitFor (place);
	VR_ProfileEnd ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define ALL_CALLS(X)                                                                                                          \
	X (vkCmdBindPipeline) X (vkCmdBindIndexBuffer) X (vkCmdSetDepthBias) X (vkCmdSetStencilReference) X (vkCmdSetStencilCompareMask) \
	X (vkCmdSetStencilWriteMask) X (vkCmdSetStencilOp) X (vkCmdSetStencilTestEnable) X (vkCmdSetCullMode) X (vkCmdSetFrontFace)      \
	X (vkCmdSetPrimitiveTopology) X (vkCmdSetDepthTestEnable) X (vkCmdSetDepthWriteEnable) X (vkCmdSetDepthCompareOp)                \
	X (vkCmdSetDepthBiasEnable) X (vkCmdDraw) X (vkCmdDrawIndexed) X (vkCmdDrawIndirect) X (vkCmdDrawIndexedIndirect) X (vkCmdDispatch) \
	X (vkCmdDispatchIndirect) X (vkCmdFillBuffer) X (vkCmdBeginQuery) X (vkCmdEndQuery) X (vkCmdWriteTimestamp2)                     \
	X (vkCmdEndDebugUtilsLabelEXT) X (vkCmdSetViewport) X (vkCmdSetScissor) X (vkCmdSetColorBlendEnableEXT)                          \
	X (vkCmdSetColorBlendEquationEXT) X (vkCmdSetColorWriteMaskEXT) X (vkCmdSetFragmentShadingRateKHR) X (vkCmdPushConstants)        \
	X (vkCmdBindDescriptorSets) X (vkCmdPushDescriptorSetKHR) X (vkCmdBindVertexBuffers2) X (vkCmdPipelineBarrier2)                  \
	X (vkCmdBeginRenderPass2) X (vkCmdNextSubpass2) X (vkCmdEndRenderPass2) X (vkCmdClearAttachments) X (vkCmdClearColorImage)       \
	X (vkCmdClearDepthStencilImage) X (vkCmdCopyBuffer2) X (vkCmdCopyImage2) X (vkCmdCopyBufferToImage2) X (vkCmdCopyImageToBuffer2) \
	X (vkCmdBlitImage2) X (vkCmdResolveImage2) X (vkCmdBeginDebugUtilsLabelEXT) X (vkBeginCommandBuffer) X (vkEndCommandBuffer)

void vk_thread_open (void)
{
	if (on || COM_CheckParm ("-vknothread"))
		return;
	memset (&shared, 0, sizeof (shared));
	written = told = presentplace = 0;
	waited = 0.0;
	mainthread = SDL_ThreadID ();
	ring = (byte *) malloc (RING);
	work = SDL_CreateSemaphore (0);
	idle = SDL_CreateSemaphore (0);
	thread = ring && work && idle ? SDL_CreateThread (Run, "vulkan recording", NULL) : NULL;
	if (!thread)
	{ // (then the main thread does it, as with -vknothread)
		Con_SafePrintf ("vk: no thread for the driver's calls: %s\n", SDL_GetError ());
		vk_thread_close ();
		return;
	}
#define TAKE(name)              \
	real_##name = name;         \
	if (name)                   \
		name = Put_##name;
	ALL_CALLS (TAKE)
#undef TAKE
	// A call that isn't written down above must not reach a command buffer beside the thread: better none at all.
	vkCmdUpdateBuffer = NULL;
	vkCmdSetBlendConstants = NULL;
	on = true;
}

void vk_thread_close (void)
{
	if (on)
	{
		vk_thread_drain ();
#define GIVE(name) name = real_##name;
		ALL_CALLS (GIVE)
#undef GIVE
		on = false;
	}
	if (thread)
	{
		STORE (shared.stop, 1);
		SDL_SemPost (work); // (one too many does no harm: it looks again)
		SDL_WaitThread (thread, NULL);
		thread = NULL;
	}
	if (work)
		SDL_DestroySemaphore (work);
	if (idle)
		SDL_DestroySemaphore (idle);
	work = idle = NULL;
	free (ring);
	ring = NULL;
}
