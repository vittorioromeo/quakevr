// Quake/vk/vk_buffer.c -- buffers, one kind for all uses, and the frame's own memory: what qvk_upload and qvk_gpu_space hand out.
// Writes are copied in the uploads stream (vk_frame.c), before anything else that is recorded in this round.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"

#define PIECE_BYTES (8u << 20) // of a large write: so the staging memory is flushed in between
#define CHUNK_BYTES (vk_caps.tiler ? 2u << 20 : 8u << 20) // of the frame's memory: there are six at least, three frames of two kinds
#define RING_ALIGN	256u
#define EMPTY_BYTES 256u

typedef struct {
	vk_buffer_slot s;
	vk_memkind	   kind;
	uint64_t	   epoch; // of `wrote`: older ones are already waited for
	int			   numwrote;
	uint32_t	   from, to; // all of `wrote` lies in there
	struct {
		uint32_t ofs, size;
	} wrote[8];
} buffer_t;

typedef struct {
	qvk_buffer buf;
	uint32_t   size, pos;
	uint64_t   last; // frame that used it
} chunk_t;

typedef struct {
	chunk_t *chunks;
	int		 count, capacity;
} ring_t;

static vk_slots	  buffers = {.bytes = sizeof (buffer_t)};
static qvk_buffer empty;
static ring_t	  rings[VK_FRAMES][2]; // [1]: the GPU's
static int		  ringframe;		   // the one that is being recorded
uint32_t		  vk_ring_most[2];

static buffer_t *Slot (qvk_buffer b, const char *what)
{
	buffer_t *slot = (buffer_t *) vk_slot_of (&buffers, b.id);
	if (!slot)
	{
		const buffer_t *old = (const buffer_t *) vk_slot_last (&buffers, b.id);
		vk_error ("%s: a stale buffer or range (%x, now or last \"%s\")", what, b.id, old ? old->s.name : "?");
	}
	return slot;
}

vk_buffer_slot *vk_buffer_slot_of (qvk_buffer b, const char *what)
{
	buffer_t *slot = Slot (b, what);
	return slot ? &slot->s : NULL;
}

uint32_t vk_buffers_live (void) { return buffers.live; }
bool	 vk_buffer_alive (qvk_buffer b) { return vk_slot_of (&buffers, b.id) != NULL; }
bool	 vk_buffer_mapped (qvk_buffer b)
{
	const buffer_t *slot = (const buffer_t *) vk_slot_of (&buffers, b.id);
	return slot && slot->kind != VKM_GPU;
}

vk_buffer_slot *vk_buffer_each (uint32_t *at, qvk_buffer *b)
{
	buffer_t *slot = (buffer_t *) vk_slot_each (&buffers, at, &b->id);
	return slot ? &slot->s : NULL;
}

static buffer_t *NewBuffer (const char *name, uint32_t size, vk_memkind kind, qvk_buffer *out)
{
	const VkBufferCreateInfo info = {
		.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
		.size = ((VkDeviceSize) q_max (size, 1u) + 3) & ~(VkDeviceSize) 3, // (vkCmdFillBuffer counts in words)
		.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
				 VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT,
	};
	VkBindBufferMemoryInfo			bind = {.sType = VK_STRUCTURE_TYPE_BIND_BUFFER_MEMORY_INFO};
	buffer_t					   *b = (buffer_t *) vk_slot_new (&buffers, &out->id);

	q_strlcpy (b->s.name, name ? name : "?", sizeof (b->s.name));
	b->s.size = size;
	b->kind = kind;
	vk_must (vkCreateBuffer (vk.device, &info, NULL, &b->s.buffer), "vkCreateBuffer");
	bind.buffer = b->s.buffer;
	if (!vk_alloc_resource (b->s.buffer, VK_NULL_HANDLE, kind, b->s.name, &b->s.mem))
		Sys_Error ("Out of video memory: buffer \"%s\", %u KB", b->s.name, size >> 10);
	bind.memory = b->s.mem.memory;
	bind.memoryOffset = b->s.mem.ofs;
	vk_must (vkBindBufferMemory2 (vk.device, 1, &bind), "vkBindBufferMemory2");
	vk_name (VK_OBJECT_TYPE_BUFFER, (uint64_t) b->s.buffer, b->s.name);
	return b;
}

// Before a copy or a fill writes there: waits for frames that still read it, and for this round's own writes to the same bytes.
static void BeforeWrite (buffer_t *b, uint32_t ofs, uint32_t size)
{
	const uint64_t epoch = vk_uploads_epoch ();
	int			   i;
	if (b->s.usedframe && b->s.usedframe + VK_FRAMES > qvk_frame_number ())
		vk_uploads_older ();
	if (b->epoch != epoch || !b->numwrote)
	{
		b->numwrote = 0;
		b->from = ofs;
		b->to = ofs + size;
	}
	else if (ofs < b->to && b->from < ofs + size)
		for (i = 0; i < b->numwrote; i++)
			if (ofs < b->wrote[i].ofs + b->wrote[i].size && b->wrote[i].ofs < ofs + size)
			{
				vk_uploads_again ();
				b->numwrote = 0;
				b->from = ofs;
				b->to = ofs + size;
			}
	if (b->numwrote == (int) countof (b->wrote))
	{ // (as one from now on, with the gaps: who writes into one waits for nothing, once)
		b->wrote[0].ofs = b->from;
		b->wrote[0].size = b->to - b->from;
		b->numwrote = 1;
	}
	b->from = q_min (b->from, ofs);
	b->to = q_max (b->to, ofs + size);
	b->epoch = vk_uploads_epoch ();
	b->wrote[b->numwrote].ofs = ofs;
	b->wrote[b->numwrote].size = size;
	b->numwrote++;
}

static void Copy (VkBuffer from, VkDeviceSize fromofs, VkBuffer to, VkDeviceSize toofs, VkDeviceSize size)
{
	const VkBufferCopy2 part = {.sType = VK_STRUCTURE_TYPE_BUFFER_COPY_2, .srcOffset = fromofs, .dstOffset = toofs, .size = size};
	vk_uploads_to_buffer (to, from, &part);
}

static void Loud (buffer_t *b, uint32_t from) // what nobody wrote yet
{
	const uint32_t to = (b->s.size + 3) & ~3u;
	from = (from + 3) & ~3u;
	if (!VK_DEVELOPER || from >= to)
		return;
	BeforeWrite (b, from, to - from);
	vkCmdFillBuffer (vk_uploads (), b->s.buffer, from, to - from, 0xCDCDCDCD);
}

static void Write (buffer_t *b, uint32_t ofs, const void *data, uint32_t size)
{
	while (size)
	{
		const uint32_t	n = q_min (size, PIECE_BYTES);
		const qvk_range from = vk_staging (n); // (may flush the round: before the barriers)
		VkDeviceSize	fromofs;
		const VkBuffer	source = vk_buffer (from, &fromofs);
		memcpy (qvk_ptr (from), data, n);
		BeforeWrite (b, ofs, n);
		Copy (source, fromofs, b->s.buffer, ofs, n);
		data = (const byte *) data + n;
		ofs += n;
		size -= n;
	}
}

qvk_buffer qvk_buffer_create (const char *name, uint32_t size, const void *data)
{
	qvk_buffer out;
	buffer_t  *b = NewBuffer (name, size, VKM_GPU, &out);
	if (data)
		Write (b, 0, data, size);
	else
		Loud (b, 0);
	return out;
}

bool qvk_buffer_used_this_frame (qvk_buffer b)
{
	const buffer_t *slot = Slot (b, "qvk_buffer_used_this_frame");
	return slot && slot->s.usedframe == qvk_frame_number ();
}

void qvk_buffer_write (qvk_buffer b, uint32_t ofs, const void *data, uint32_t size)
{
	buffer_t *slot = Slot (b, "qvk_buffer_write");
	if (!slot)
		return;
	if (ofs > slot->s.size || size > slot->s.size - ofs)
		vk_error ("qvk_buffer_write: \"%s\" has %u bytes, not %u at %u", slot->s.name, slot->s.size, size, ofs);
	else if (slot->kind != VKM_GPU)
		vk_error ("qvk_buffer_write: \"%s\" is the frame's memory: qvk_ptr", slot->s.name);
	else
	{
		vk_check_buffer_write ((qvk_range) {b, ofs, size}, "qvk_buffer_write");
		Write (slot, ofs, data, size);
	}
}

void qvk_buffer_grow (qvk_buffer *b, uint32_t size)
{
	buffer_t *old = b->id ? Slot (*b, "qvk_buffer_grow") : NULL, *larger;
	qvk_buffer out;
	if (b->id && (!old || old->s.size >= size))
		return;
	larger = NewBuffer (old ? old->s.name : "?", size, VKM_GPU, &out);
	if (old && old->s.size)
	{
		// Earlier streams publish storage writes at stream end. Uploads precede this round's streams.
		if (old->epoch == vk_uploads_epoch () && old->numwrote)
			vk_uploads_again (); // what this round wrote into the old one comes first
		BeforeWrite (larger, 0, old->s.size);
		Copy (old->s.buffer, 0, larger->s.buffer, 0, old->s.size);
	}
	// The word that the old one's last bytes end in stays as it is: the fill counts in words.
	Loud (larger, old ? old->s.size : 0);
	if (b->id)
		qvk_buffer_destroy (b);
	*b = out;
}

typedef struct {
	VkBuffer  buffer;
	vk_memory mem;
} grave_t;

static void Bury (uint64_t a, uint64_t b)
{
	grave_t *g = (grave_t *) (uintptr_t) a;
	(void) b;
	vkDestroyBuffer (vk.device, g->buffer, NULL);
	vk_free (&g->mem);
	free (g);
}

void qvk_buffer_destroy (qvk_buffer *b)
{
	buffer_t *slot = b->id ? Slot (*b, "qvk_buffer_destroy") : NULL;
	if (slot)
	{
		grave_t *g = (grave_t *) malloc (sizeof (*g));
		if (!g)
			Sys_Error ("qvk_buffer_destroy: out of memory");
		g->buffer = slot->s.buffer;
		g->mem = slot->s.mem;
		vk_defer (Bury, (uint64_t) (uintptr_t) g, 0);
		vk_slot_free (&buffers, b->id);
	}
	b->id = 0;
}

qvk_range qvk_all (qvk_buffer b)
{
	const buffer_t *slot = b.id ? Slot (b, "qvk_all") : NULL;
	return (qvk_range) {b, 0, slot ? slot->s.size : 0};
}

VkBuffer vk_buffer (qvk_range r, VkDeviceSize *ofs)
{
	buffer_t *slot = r.size ? Slot (r.buf, "a range") : NULL;
	if (slot && (r.ofs > slot->s.size || r.size > slot->s.size - r.ofs))
	{
		vk_error ("a range of %u bytes at %u in \"%s\", which has %u", r.size, r.ofs, slot->s.name, slot->s.size);
		slot = NULL;
	}
	if (!slot)
	{
		slot = (buffer_t *) vk_slot_of (&buffers, empty.id);
		r.ofs = 0;
	}
	slot->s.usedframe = qvk_frame_number ();
	*ofs = r.ofs;
	return slot->s.buffer;
}

void *qvk_ptr (qvk_range r)
{
	const buffer_t *slot = Slot (r.buf, "qvk_ptr");
	if (!slot)
		return NULL;
	if (slot->kind == VKM_GPU || !slot->s.mem.mapped || r.ofs > slot->s.size || r.size > slot->s.size - r.ofs)
	{
		vk_error ("qvk_ptr: %u bytes at %u of \"%s\" can't be written by the CPU", r.size, r.ofs, slot->s.name);
		return NULL;
	}
	return (byte *) slot->s.mem.mapped + r.ofs;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The frame's memory: chunks of 8 MB (a tiler's: 2), more of them when they are full, so nothing that was handed out ever moves.

qvk_buffer vk_chunk_create (const char *name, uint32_t size, vk_memkind kind)
{
	qvk_buffer out;
	NewBuffer (name, size, kind, &out);
	return out;
}

static qvk_range Ring (uint32_t size, bool gpu)
{
	ring_t		  *ring = &rings[ringframe][gpu];
	const uint32_t need = (size + RING_ALIGN - 1) & ~(RING_ALIGN - 1);
	chunk_t		  *c;
	int			   i;
	qvk_range	   r = {.size = size};
	if (size > 1u << 30)
		Sys_Error ("%s: %u MB at once", gpu ? "qvk_gpu_space" : "qvk_upload", size >> 20);
	for (i = 0; i < ring->count && need > ring->chunks[i].size - ring->chunks[i].pos; i++)
		;
	if (i == ring->count)
	{
		if (i == ring->capacity)
		{
			ring->capacity = q_max (4, i * 2);
			ring->chunks = (chunk_t *) realloc (ring->chunks, ring->capacity * sizeof (*ring->chunks));
			if (!ring->chunks)
				Sys_Error ("qvk_upload: out of memory");
		}
		c = &ring->chunks[ring->count++];
		c->size = q_max ((need + CHUNK_BYTES - 1) / CHUNK_BYTES, 1u) * CHUNK_BYTES; // (whole ones: a piece that grows from frame to frame fits again)
		c->pos = 0;
		c->buf = vk_chunk_create (gpu ? "the frame's GPU memory" : "the frame's memory", c->size, gpu ? VKM_GPU : VKM_UPLOAD);
	}
	c = &ring->chunks[i];
	c->last = qvk_frame_number ();
	r.buf = c->buf;
	r.ofs = c->pos;
	c->pos += need;
	return r;
}

qvk_range qvk_gpu_space (uint32_t size) { return Ring (size, true); }

qvk_range qvk_upload (const void *data, uint32_t size)
{
	const qvk_range r = Ring (size, false);
	if (data && size)
		memcpy (qvk_ptr (r), data, size);
	return r;
}

// A frame's chunks that no frame used since `idle` frames go back.
static void DropChunks (int frame, uint64_t idle)
{
	int k, i;
	for (k = 0; k < 2; k++)
	{
		ring_t *ring = &rings[frame][k];
		for (i = 0; i < ring->count; i++)
			if (ring->chunks[i].last + idle < qvk_frame_number ())
			{
				qvk_buffer_destroy (&ring->chunks[i].buf);
				ring->chunks[i--] = ring->chunks[--ring->count];
			}
	}
}

void vk_ring_end (void)
{
	int k, i;
	for (k = 0; k < 2; k++)
	{
		uint32_t used = 0;
		for (i = 0; i < rings[ringframe][k].count; i++)
			if (rings[ringframe][k].chunks[i].pos) // whoever kept a range over the frame's end holds a stale one now
			{
				used += rings[ringframe][k].chunks[i].pos;
				vk_slot_renew (&buffers, &rings[ringframe][k].chunks[i].buf.id);
			}
		vk_ring_most[k] = q_max (vk_ring_most[k], used);
	}
}

void vk_ring_open (int frame)
{
	int k, i;
	ringframe = frame;
	for (k = 0; k < 2; k++)
		for (i = 0; i < rings[frame][k].count; i++)
			rings[frame][k].chunks[i].pos = 0;
	DropChunks (frame, 240);
}

void vk_ring_trim (void)
{
	int f;
	for (f = 0; f < VK_FRAMES; f++)
		DropChunks (f, 0);
}

void vk_buffers_open (void)
{
	NewBuffer ("the empty buffer", EMPTY_BYTES, VKM_GPU, &empty);
}

void vk_buffers_clean (void) // when a round can be recorded: what the empty buffer holds
{
	buffer_t *b = (buffer_t *) vk_slot_of (&buffers, empty.id);
	vkCmdFillBuffer (vk_uploads (), b->s.buffer, 0, EMPTY_BYTES, 0);
}

void vk_buffers_close (void)
{
	uint32_t  i = 0, id;
	buffer_t *b;
	int		  f, k;
	while ((b = (buffer_t *) vk_slot_each (&buffers, &i, &id)) != NULL)
	{ // (who forgot to destroy his is the leak checks' matter: at the game's end all goes)
		vkDestroyBuffer (vk.device, b->s.buffer, NULL);
		vk_free (&b->s.mem);
	}
	for (f = 0; f < VK_FRAMES; f++)
		for (k = 0; k < 2; k++)
			free (rings[f][k].chunks);
	memset (rings, 0, sizeof (rings));
	ringframe = 0;
	empty.id = 0;
	vk_slots_close (&buffers);
}

void vk_buffers_report (void (*line) (void *ctx, const char *name, qvk_image image, uint64_t bytes, uint32_t frame), void *ctx)
{
	uint32_t		i = 0, id;
	const buffer_t *b;
	while ((b = (const buffer_t *) vk_slot_each (&buffers, &i, &id)) != NULL)
		line (ctx, b->s.name, (qvk_image) {0}, b->s.mem.size, (uint32_t) b->s.usedframe);
}

// qvk_read_buffer is in vk_frame.c, beside qvk_read: both submit and wait.
