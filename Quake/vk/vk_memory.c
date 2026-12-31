// Quake/vk/vk_memory.c -- device memory: blocks of 64 MB (a tiler's: 16) cut up by best fit, dedicated blocks when required or over 16 MB,
// none over 1 GB. Images and linear things (buffers) never share a block. Whatever is mapped is mapped once and is coherent.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"

#define BLOCK_BYTES (vk_caps.tiler ? 16ull << 20 : 64ull << 20) // a headset's memory is the system's too: what lies free in the blocks is lost to it
#define OWN_BYTES	(16ull << 20)								// no more than a block
#define MOST_BYTES	(1ull << 30)

typedef struct {
	VkDeviceSize ofs, size;
} span_t;

typedef struct {
	VkDeviceMemory memory; // 0: this place is free
	VkDeviceSize   size;
	byte		  *mapped;
	uint32_t	   type, pieces;
	bool		   linear, own;
	span_t		  *spans; // free ones, by offset, never two side by side
	int			   numspans, maxspans;
} block_t;

static block_t *blocks; // vk_memory.block is an index + 1: they move, the indices don't
static uint32_t numblocks;
static uint32_t allocations;
static VkPhysicalDeviceMemoryProperties2 properties; // asked for at the first allocation

static VkPhysicalDeviceMemoryProperties *Properties (void)
{
	if (!properties.memoryProperties.memoryTypeCount)
	{
		properties = (VkPhysicalDeviceMemoryProperties2) {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PROPERTIES_2};
		vkGetPhysicalDeviceMemoryProperties2 (vk.gpu, &properties);
	}
	return &properties.memoryProperties;
}

// How well a memory type serves a kind: 0 not at all.
static int Score (VkMemoryPropertyFlags f, vk_memkind kind)
{
	const bool local = f & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, visible = f & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
	const bool cached = f & VK_MEMORY_PROPERTY_HOST_CACHED_BIT, lazy = f & VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT;
	// Protected memory, and AMD's uncached kinds, are for those who asked for the feature.
	if (f & ~(VkMemoryPropertyFlags) (VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT |
									  VK_MEMORY_PROPERTY_HOST_CACHED_BIT | VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT))
		return 0;
	if (lazy)
		return kind == VKM_TILE ? 100 : 0;
	if (kind == VKM_GPU || kind == VKM_TILE)
		return 1 + (local ? 8 : 0) + (visible ? 0 : 4) + (cached ? 0 : 2);
	if (!visible || !(f & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
		return 0;
	if (kind == VKM_UPLOAD)
		return 1 + (local ? 4 : 0) + (cached ? 0 : 2);
	return 1 + (cached ? 4 : 0) + (local ? 0 : 2);
}

static void InsertSpan (block_t *b, int at, span_t s)
{
	if (b->numspans == b->maxspans)
	{
		b->maxspans = q_max (b->maxspans * 2, 16);
		b->spans = (span_t *) realloc (b->spans, b->maxspans * sizeof (*b->spans));
		if (!b->spans)
			Sys_Error ("vk_alloc: out of memory");
	}
	memmove (b->spans + at + 1, b->spans + at, (b->numspans - at) * sizeof (*b->spans));
	b->spans[at] = s;
	b->numspans++;
}

static void RemoveSpan (block_t *b, int at)
{
	b->numspans--;
	memmove (b->spans + at, b->spans + at + 1, (b->numspans - at) * sizeof (*b->spans));
}

// Vulkan memory requirements give power-of-two alignment.
static VkDeviceSize AlignUp (VkDeviceSize v, VkDeviceSize a) { return (v + a - 1) & ~(a - 1); }

static int NewBlock (uint32_t type, VkDeviceSize size, bool linear, bool own, const VkMemoryDedicatedAllocateInfo *dedicated, const char *name)
{
	const VkMemoryAllocateInfo info = {.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .pNext = dedicated, .allocationSize = size, .memoryTypeIndex = type};
	VkDeviceMemory			   memory = VK_NULL_HANDLE;
	block_t					  *b;
	uint32_t				   i;
	const VkResult			   r = vkAllocateMemory (vk.device, &info, NULL, &memory);
	if (r == VK_ERROR_DEVICE_LOST)
		vk_must (r, "vkAllocateMemory");
	if (r < 0)
		return -1;
	allocations++;
	for (i = 0; i < numblocks && blocks[i].memory; i++)
		;
	if (i == numblocks)
	{
		const uint32_t count = q_max (numblocks * 2, 32u);
		blocks = (block_t *) realloc (blocks, count * sizeof (*blocks));
		if (!blocks)
			Sys_Error ("vk_alloc: out of memory");
		memset (blocks + numblocks, 0, (count - numblocks) * sizeof (*blocks));
		numblocks = count;
	}
	b = &blocks[i];
	b->memory = memory;
	b->size = size;
	b->type = type;
	b->linear = linear;
	b->own = own;
	b->pieces = 0;
	b->numspans = 0;
	b->mapped = NULL;
	InsertSpan (b, 0, (span_t) {0, size});
	vk_name (VK_OBJECT_TYPE_DEVICE_MEMORY, (uint64_t) memory, own ? name : linear ? "a block of buffers" : "a block of images");
	return (int) i;
}

static void FreeBlock (block_t *b)
{
	vkFreeMemory (vk.device, b->memory, NULL); // (unmaps it)
	free (b->spans);
	memset (b, 0, sizeof (*b));
}

static void Take (int block, int at, VkDeviceSize ofs, VkDeviceSize size, vk_memkind kind, vk_memory *out)
{
	block_t			  *b = &blocks[block];
	const span_t	   s = b->spans[at];
	const VkDeviceSize end = s.ofs + s.size;
	RemoveSpan (b, at);
	if (end > ofs + size)
		InsertSpan (b, at, (span_t) {ofs + size, end - ofs - size});
	if (ofs > s.ofs)
		InsertSpan (b, at, (span_t) {s.ofs, ofs - s.ofs});
	b->pieces++;
	out->memory = b->memory;
	out->ofs = ofs;
	out->size = size;
	// A coherent type can serve both GPU and host requests. Map only on first host use.
	if (kind == VKM_UPLOAD || kind == VKM_READBACK)
	{
		if (!b->mapped)
		{
			void *base = NULL;
			vk_must (vkMapMemory (vk.device, b->memory, 0, VK_WHOLE_SIZE, 0, &base), "vkMapMemory");
			b->mapped = (byte *) base;
		}
		out->mapped = b->mapped + ofs;
	}
	out->block = (uint32_t) block + 1;
}

static bool FromType (const VkMemoryRequirements *need, uint32_t type, vk_memkind kind, bool linear,
					  const VkMemoryDedicatedAllocateInfo *dedicated, bool required, const char *name, vk_memory *out)
{
	uint32_t	 i;
	int			 s, bestblock = -1, bestspan = 0;
	VkDeviceSize best = ~0ull, bestofs = 0;
	const bool shared = !required && need->size <= OWN_BYTES;
	if (shared)
		for (i = 0; i < numblocks; i++)
		{
			const block_t *b = &blocks[i];
			if (!b->memory || b->own || b->type != type || b->linear != linear)
				continue;
			for (s = 0; s < b->numspans; s++)
			{
				if (b->spans[s].size < need->size || b->spans[s].size >= best)
					continue;
				const VkDeviceSize ofs = AlignUp (b->spans[s].ofs, need->alignment), end = b->spans[s].ofs + b->spans[s].size;
				if (ofs + need->size <= end)
				{
					best = b->spans[s].size;
					bestblock = (int) i;
					bestspan = s;
					bestofs = ofs;
				}
			}
		}
	if (bestblock < 0 && shared)
		bestblock = NewBlock (type, BLOCK_BYTES, linear, false, NULL, name);
	if (bestblock < 0) // required, large or no whole block left: bind just this resource at offset zero
		bestblock = NewBlock (type, need->size, linear, true, dedicated, name);
	if (bestblock < 0)
		return false;
	Take (bestblock, bestspan, bestofs, need->size, kind, out);
	return true;
}

static bool Alloc (const VkMemoryRequirements *need, vk_memkind kind, bool linear, const VkMemoryDedicatedAllocateInfo *dedicated,
				   bool required, const char *name, vk_memory *out)
{
	const VkPhysicalDeviceMemoryProperties *p = Properties ();
	int										round;
	memset (out, 0, sizeof (*out));
	if (need->size > MOST_BYTES)
	{
		vk_error ("\"%s\" wants %u MB: no memory is over 1 GB", name, (unsigned) (need->size >> 20));
		return false;
	}
	for (round = 0; round < 2; round++)
	{
		uint32_t tried = 0;
		for (;;)
		{ // the best type first, then the next: a full heap isn't the end yet
			uint32_t i, type = 0;
			int		 best = 0;
			for (i = 0; i < p->memoryTypeCount; i++)
			{
				const int score = (need->memoryTypeBits & ~tried) >> i & 1 ? Score (p->memoryTypes[i].propertyFlags, kind) : 0;
				if (score > best)
				{
					best = score;
					type = i;
				}
			}
			if (!best)
				break;
			if (FromType (need, type, kind, linear, dedicated, required, name, out))
				return true;
			// Give the preferred heap another chance before spilling to a lower ranked type.
			if (!round)
			{
				vk_memory_trim ();
				break;
			}
			tried |= 1u << type;
		}
	}
	return false;
}

bool vk_alloc_resource (VkBuffer buffer, VkImage image, vk_memkind kind, const char *name, vk_memory *out)
{
	VkMemoryDedicatedRequirements flags = {.sType = VK_STRUCTURE_TYPE_MEMORY_DEDICATED_REQUIREMENTS};
	VkMemoryRequirements2 need = {.sType = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2, .pNext = &flags};
	const VkMemoryDedicatedAllocateInfo dedicated = {.sType = VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO, .buffer = buffer, .image = image};
	if (buffer)
	{
		const VkBufferMemoryRequirementsInfo2 ask = {.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_REQUIREMENTS_INFO_2, .buffer = buffer};
		vkGetBufferMemoryRequirements2 (vk.device, &ask, &need);
	}
	else
	{
		const VkImageMemoryRequirementsInfo2 ask = {.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2, .image = image};
		vkGetImageMemoryRequirements2 (vk.device, &ask, &need);
	}
	return Alloc (&need.memoryRequirements, kind, buffer != VK_NULL_HANDLE, &dedicated, flags.requiresDedicatedAllocation, name, out);
}

void vk_free (vk_memory *m)
{
	block_t *b;
	span_t	 s;
	uint32_t i;
	int		 at, low, high;
	if (!m->block)
		return;
	b = &blocks[m->block - 1];
	s = (span_t) {m->ofs, m->size};
	for (low = 0, high = b->numspans; low < high;)
	{
		const int middle = (low + high) / 2;
		if (b->spans[middle].ofs < s.ofs)
			low = middle + 1;
		else
			high = middle;
	}
	at = low;
	if (at < b->numspans && s.ofs + s.size == b->spans[at].ofs)
	{
		s.size += b->spans[at].size;
		RemoveSpan (b, at);
	}
	if (at > 0 && b->spans[at - 1].ofs + b->spans[at - 1].size == s.ofs)
		b->spans[at - 1].size += s.size;
	else
		InsertSpan (b, at, s);
	b->pieces--;
	memset (m, 0, sizeof (*m));
	if (b->pieces)
		return;
	if (b->own)
		FreeBlock (b);
	else // one empty block of a kind stays, so that a pair of make and free at its edge doesn't ask the driver each time
		for (i = 0; i < numblocks; i++)
			if (&blocks[i] != b && blocks[i].memory && !blocks[i].own && !blocks[i].pieces && blocks[i].type == b->type && blocks[i].linear == b->linear)
			{
				FreeBlock (b);
				break;
			}
}

bool vk_memory_lazy (const vk_memory *m)
{
	return m->block && (Properties ()->memoryTypes[blocks[m->block - 1].type].propertyFlags & VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT);
}

vk_memory_numbers vk_memory_count (void)
{
	vk_memory_numbers n = {.allocations = allocations};
	uint32_t		  i;
	int				  s;
	for (i = 0; i < numblocks; i++)
		if (blocks[i].memory)
		{
			n.blocks++;
			n.pieces += blocks[i].pieces;
			n.blockbytes += blocks[i].size;
			n.usedbytes += blocks[i].size;
			for (s = 0; s < blocks[i].numspans; s++)
				n.usedbytes -= blocks[i].spans[s].size;
		}
	return n;
}

void vk_memory_trim (void)
{
	uint32_t i;
	for (i = 0; i < numblocks; i++)
		if (blocks[i].memory && !blocks[i].pieces)
			FreeBlock (&blocks[i]);
}

void vk_memory_close (void)
{
	const vk_memory_numbers n = vk_memory_count ();
	uint32_t				i;
	if (n.pieces)
		Con_SafePrintf ("vk: %u pieces of memory (%u KB) were never freed\n", n.pieces, (unsigned) (n.usedbytes >> 10));
	for (i = 0; i < numblocks; i++)
		if (blocks[i].memory)
			FreeBlock (&blocks[i]);
	free (blocks);
	blocks = NULL;
	numblocks = allocations = 0;
	memset (&properties, 0, sizeof (properties));
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Slots of images and buffers: they never move, and the one that was freed first is used again first, so that a stale handle
// meets its own generation only after 4096 rounds through all that are free.

#define PAGE_SLOTS 1024u
#define INDEX_BITS 20
#define INDEX_MASK ((1u << INDEX_BITS) - 1)

static void MoreSlots (vk_slots *s)
{
	const uint32_t from = s->count, count = from + PAGE_SLOTS;
	uint32_t	   i;
	if (count > INDEX_MASK)
		Sys_Error ("vk: more than %u objects at once", from);
	s->pages = (byte **) realloc (s->pages, count / PAGE_SLOTS * sizeof (*s->pages));
	s->state = (vk_slot_state *) realloc (s->state, count * sizeof (*s->state));
	if (!s->pages || !s->state || !(s->pages[from / PAGE_SLOTS] = (byte *) calloc (PAGE_SLOTS, s->bytes)))
		Sys_Error ("vk: out of memory");
	for (i = from; i < count; i++)
		s->state[i] = (vk_slot_state) {.next = i + 1 < count ? i + 1 : 0};
	s->count = count;
	if (!from)
		s->firstfree = 1; // place 0 is no object's
	else if (s->firstfree)
		s->state[s->lastfree].next = from;
	else
		s->firstfree = from;
	s->lastfree = count - 1;
}

static void *SlotAt (const vk_slots *s, uint32_t i) { return s->pages[i / PAGE_SLOTS] + (size_t) (i % PAGE_SLOTS) * s->bytes; }

void *vk_slot_new (vk_slots *s, uint32_t *id)
{
	uint32_t i;
	void	*slot;
	if (!s->firstfree)
		MoreSlots (s);
	i = s->firstfree;
	s->firstfree = s->state[i].next;
	s->state[i].used = true;
	s->live++;
	*id = i | (uint32_t) s->state[i].generation << INDEX_BITS;
	slot = SlotAt (s, i);
	memset (slot, 0, s->bytes);
	return slot;
}

void *vk_slot_of (const vk_slots *s, uint32_t id)
{
	const uint32_t i = id & INDEX_MASK;
	return i && i < s->count && s->state[i].used && s->state[i].generation == id >> INDEX_BITS ? SlotAt (s, i) : NULL;
}

void *vk_slot_last (const vk_slots *s, uint32_t id)
{
	const uint32_t i = id & INDEX_MASK;
	return i && i < s->count ? SlotAt (s, i) : NULL;
}

void *vk_slot_each (const vk_slots *s, uint32_t *i, uint32_t *id)
{
	while (++*i < s->count)
		if (s->state[*i].used)
		{
			*id = *i | (uint32_t) s->state[*i].generation << INDEX_BITS;
			return SlotAt (s, *i);
		}
	return NULL;
}

void vk_slot_renew (vk_slots *s, uint32_t *id)
{
	const uint32_t i = *id & INDEX_MASK;
	s->state[i].generation = (s->state[i].generation + 1) & 0xFFF;
	*id = i | (uint32_t) s->state[i].generation << INDEX_BITS;
}

void vk_slot_free (vk_slots *s, uint32_t id)
{
	const uint32_t i = id & INDEX_MASK;
	if (!vk_slot_of (s, id))
	{
		vk_error ("vk_slot_free: invalid or stale slot %x", id);
		return;
	}
	vk_slot_renew (s, &id);
	s->state[i].used = false;
	s->state[i].next = 0;
	if (s->firstfree)
		s->state[s->lastfree].next = i;
	else
		s->firstfree = i;
	s->lastfree = i;
	s->live--;
}

void vk_slots_close (vk_slots *s)
{
	uint32_t i;
	for (i = 0; i < s->count / PAGE_SLOTS; i++)
		free (s->pages[i]);
	free (s->pages);
	free (s->state);
	s->pages = NULL;
	s->state = NULL;
	s->count = s->live = s->firstfree = s->lastfree = 0;
}
