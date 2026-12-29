// Quake/vk/vk_descriptor.c -- the one pipeline layout of all programs, and its sets: 0 the view's, 1 the texture table (vk_image.c),
// 2 the draw's buffers and images, 3 a draw's textures when the pack has them in a set of their own (pack.py --textures own).
// Set 2 is pushed on the PC; a Quest's driver takes longer for a push than for a set of ours (DESIGN.md, decision 8), so there and
// with -vkmobile it is one. Sets are found again within a frame by what is in them; a frame's pools are empty when its place comes round.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_pack.h"

#define POOL_SETS 64
#define MOST_OWN  64 // descriptors of a draw in set 3
#define KEY_WORDS (QVK_VIEW_BLOCKS * 2 + QVK_VIEW_STORAGES * 3 + QVK_VIEW_IMAGES)
_Static_assert (KEY_WORDS <= countof (vk_states[0].viewkey), "a view's key fits");

typedef struct {
	uint64_t		hash;
	uint32_t		key, words; // place in the cache's words
	VkDescriptorSet set;
} found_t;

typedef struct {
	found_t	 *list; // open addressing; a power of two
	uint32_t  size, count;
	uint32_t *words;
	uint32_t  numwords, maxwords;
} cache_t;

typedef struct {
	VkDescriptorPool *pools;
	int				  count, now; // now: the pool that sets come from
	int				  used;		  // sets of it
	cache_t			  cache;
} kind_t;

static VkDescriptorSetLayout viewlayout, drawlayout, ownlayout;
static VkPipelineLayout		 layout;
enum { VIEW, OWN, DRAW, KINDS };
static kind_t				 kinds[VK_FRAMES][KINDS]; // the view's, a draw's own textures, the rest of a draw's
static int					 current;
static qvk_buffer			 zeros; // an empty block's: as long as the longest
static qvk_buffer			 onevertex;
static uint32_t				 owncount[MOST_OWN], numown; // of each of set 3's bindings

VkPipelineLayout vk_layout (void) { return layout; }
qvk_range		 vk_one_vertex (void) { return (qvk_range) {onevertex, 0, 16}; }

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Finding a set by its contents.

static void Forget (cache_t *c)
{
	if (c->count)
		memset (c->list, 0, c->size * sizeof (*c->list));
	c->count = c->numwords = 0;
}

static found_t *Place (cache_t *c, uint64_t hash, const uint32_t *key, uint32_t words)
{
	uint32_t i = (uint32_t) hash & (c->size - 1);
	for (; c->list[i].set; i = (i + 1) & (c->size - 1))
		if (c->list[i].hash == hash && c->list[i].words == words && !memcmp (c->words + c->list[i].key, key, words * 4))
			break;
	return &c->list[i];
}

static void Grow (cache_t *c, uint32_t words)
{
	if (c->numwords + words > c->maxwords)
	{
		c->maxwords = q_max (c->maxwords * 2, 8192u);
		c->words = (uint32_t *) realloc (c->words, c->maxwords * sizeof (*c->words));
	}
	if (c->count * 2 >= c->size)
	{
		found_t		  *old = c->list;
		const uint32_t size = c->size;
		uint32_t	   i;
		c->size = q_max (size * 2, 256u);
		c->list = (found_t *) calloc (c->size, sizeof (*c->list));
		for (i = 0; c->list && i < size; i++)
			if (old[i].set)
				*Place (c, old[i].hash, c->words + old[i].key, old[i].words) = old[i];
		free (old);
	}
	if (!c->words || !c->list)
		Sys_Error ("vk_descriptor: out of memory");
}

// Set 2 as a set of ours: the big block's offset is given when the set is bound, so draws that differ in their block alone share a
// set. It is the ninth such buffer beside the view's eight, and eight is all that Vulkan promises.
static bool blockmoves;

static VkDescriptorType BlockType (void) { return blockmoves ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC : VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER; }

static VkDescriptorPool NewPool (int kind)
{
	const VkDescriptorPoolSize		 sizes[KINDS][4] = {{{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, POOL_SETS * QVK_VIEW_IMAGES},
														 {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, POOL_SETS * QVK_VIEW_BLOCKS},
														 {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, POOL_SETS * QVK_VIEW_STORAGES}},
														{{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, POOL_SETS * MOST_OWN}},
														{{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, POOL_SETS * QVK_DRAW_BUFFERS},
														 {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, POOL_SETS * QVK_DRAW_IMAGES},
														 {VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, POOL_SETS * QVK_DRAW_INPUTS},
														 {BlockType (), POOL_SETS}}};
	const uint32_t					 numsizes[KINDS] = {3, 1, 4};
	const VkDescriptorPoolCreateInfo info = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, .maxSets = POOL_SETS, .poolSizeCount = numsizes[kind], .pPoolSizes = sizes[kind]};
	VkDescriptorPool out = VK_NULL_HANDLE;
	vk_must (vkCreateDescriptorPool (vk.device, &info, NULL, &out), "vkCreateDescriptorPool");
	return out;
}

// The set of these words; *fresh: it has to be written.
static VkDescriptorSet Find (int kind, const uint32_t *key, uint32_t words, bool *fresh)
{
	kind_t		  *k = &kinds[current][kind];
	cache_t		  *c = &k->cache;
	const uint64_t hash = vk_hash (key, words * 4);
	found_t		  *f;
	Grow (c, words);
	f = Place (c, hash, key, words);
	*fresh = !f->set;
	if (f->set)
		return f->set;
	if (k->count && k->used == POOL_SETS)
	{
		k->now++;
		k->used = 0;
	}
	if (k->now == k->count)
	{
		k->pools = (VkDescriptorPool *) realloc (k->pools, (k->count + 1) * sizeof (*k->pools));
		if (!k->pools)
			Sys_Error ("vk_descriptor: out of memory");
		k->pools[k->count++] = NewPool (kind);
	}
	{
		const VkDescriptorSetAllocateInfo info = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
												  .descriptorPool = k->pools[k->now],
												  .descriptorSetCount = 1,
												  .pSetLayouts = kind == VIEW ? &viewlayout : kind == OWN ? &ownlayout : &drawlayout};
		vk_must (vkAllocateDescriptorSets (vk.device, &info, &f->set), "vkAllocateDescriptorSets");
	}
	k->used++;
	f->hash = hash;
	f->words = words;
	f->key = c->numwords;
	memcpy (c->words + c->numwords, key, words * 4);
	c->numwords += words;
	c->count++;
	return f->set;
}

void vk_sets_forget (void)
{
	int s, k;
	for (k = 0; k < KINDS; k++)
		Forget (&kinds[current][k].cache);
	for (s = 0; s < QVK_STREAMS; s++)
		vk_states[s].viewknown = false;
}

void vk_sets_frame (int frame)
{
	int k, i;
	current = frame;
	for (k = 0; k < KINDS; k++)
	{
		kind_t *kind = &kinds[frame][k];
		for (i = 0; i < kind->count && i <= kind->now; i++)
			vkResetDescriptorPool (vk.device, kind->pools[i], 0);
		kind->now = kind->used = 0;
	}
	vk_sets_forget ();
	for (i = 0; i < QVK_STREAMS; i++) // (a view set outside of passes, for dispatches: it is the frame's)
	{
		vk_stream ((qvk_stream) i)->view = NULL;
		vk_states[i].viewset = VK_NULL_HANDLE;
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The view.

void qvk_set_view (qvk_cmd *c, const qvk_view *v)
{
	vk_stream_state *st = c ? &vk_states[c->stream] : NULL; // (NULL: a pass that was refused)
	uint32_t		 key[KEY_WORDS], n = 0;
	VkBuffer		 blocks[QVK_VIEW_BLOCKS];
	uint32_t		 ranges[QVK_VIEW_BLOCKS];
	bool			 fresh;
	int				 i;

	if (!c)
		return;
	vk_stream_begin (c);
	st->view = *v;
	c->view = &st->view;
	for (i = 0; i < QVK_VIEW_BLOCKS; i++)
	{
		const uint32_t		  most = q_max (vk_view_block_size (i), 16u);
		const qvk_range		  r = v->block[i].size ? v->block[i] : (qvk_range) {zeros, 0, most};
		const vk_buffer_slot *slot = vk_buffer_slot_of (r.buf, "a view's block");
		VkDeviceSize		  ofs;
		blocks[i] = vk_buffer (r, &ofs);
		c->viewsets[i] = (uint32_t) ofs;
		// The range begins at the dynamic offset. In particular OWN is shared by AO and smaller blocks
		// (e.g. moss): advertising the largest would overlap later uploads, including writable storage.
		ranges[i] = slot && slot->size > ofs ? q_min (q_min (most, r.size), slot->size - (uint32_t) ofs) : 16;
		key[n++] = r.buf.id;
		key[n++] = ranges[i];
	}
	for (i = 0; i < QVK_VIEW_STORAGES; i++)
	{
		key[n++] = v->storage[i].size ? v->storage[i].buf.id : 0;
		key[n++] = v->storage[i].size ? v->storage[i].ofs : 0;
		key[n++] = v->storage[i].size;
	}
	for (i = 0; i < QVK_VIEW_IMAGES; i++)
		key[n++] = v->image[i];
	if (st->viewknown && st->viewset && !memcmp (key, st->viewkey, sizeof (key)))
		return; // only offsets are other ones

	st->viewset = Find (VIEW, key, n, &fresh);
	memcpy (st->viewkey, key, sizeof (key));
	st->viewknown = true;
	if (fresh)
	{
		const vk_view_image_kind *imagekinds = vk_view_image_kinds ();
		VkDescriptorBufferInfo	  buffers[QVK_VIEW_BLOCKS + QVK_VIEW_STORAGES];
		VkDescriptorImageInfo	  images[QVK_VIEW_IMAGES];
		VkWriteDescriptorSet	  w[3];
		for (i = 0; i < QVK_VIEW_BLOCKS; i++)
			buffers[i] = (VkDescriptorBufferInfo) {blocks[i], 0, ranges[i]};
		for (i = 0; i < QVK_VIEW_STORAGES; i++)
		{
			VkDescriptorBufferInfo *b = &buffers[QVK_VIEW_BLOCKS + i];
			b->buffer = vk_buffer (v->storage[i], &b->offset);
			b->range = v->storage[i].size ? v->storage[i].size : VK_WHOLE_SIZE;
		}
		for (i = 0; i < QVK_VIEW_IMAGES; i++)
		{
			const vk_view_image_kind *k = &imagekinds[i];
			qvk_tex					  t = v->image[i];
			if (!(t & 0xFFFFF))
				t = k->kind == VK_FIELD_UNUSED ? 0 : vk_dummy ((qvk_kind) k->kind, k->number, k->flags & VK_FIELD_MS, k->flags & VK_FIELD_SHADOW);
			vk_tex_info (t, &images[i]);
		}
		w[0] = (VkWriteDescriptorSet) {.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
									   .dstSet = st->viewset,
									   .dstBinding = 0,
									   .descriptorCount = 1,
									   .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC,
									   .pBufferInfo = buffers};
		w[0].descriptorCount = QVK_VIEW_BLOCKS; // (it runs on through the bindings behind: they are alike)
		w[1] = w[0];
		w[1].dstBinding = 8;
		w[1].descriptorCount = QVK_VIEW_STORAGES;
		w[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
		w[1].pBufferInfo = buffers + QVK_VIEW_BLOCKS;
		w[2] = w[0];
		w[2].dstBinding = 16;
		w[2].descriptorCount = QVK_VIEW_IMAGES;
		w[2].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		w[2].pBufferInfo = NULL;
		w[2].pImageInfo = images;
		vkUpdateDescriptorSets (vk.device, 3, w, 0, NULL);
	}
}

void vk_bind_table (qvk_cmd *c, VkPipelineBindPoint point)
{
	vk_bound *b = &vk_states[c->stream].b;
	if (b->table)
		return;
	vkCmdBindDescriptorSets (c->cb, point, layout, 1, 1, &vk_table, 0, NULL);
	b->table = true;
}

void vk_bind_view (qvk_cmd *c, VkPipelineBindPoint point)
{
	vk_stream_state *st = &vk_states[c->stream];
	vk_bound		*b = &st->b;
	if (b->viewset == st->viewset && !memcmp (b->offsets, c->viewsets, sizeof (b->offsets)))
		return;
	{
		const VkDescriptorSet sets[2] = {st->viewset, vk_table};
		vkCmdBindDescriptorSets (c->cb, point, layout, 0, b->table ? 1 : 2, sets, QVK_VIEW_BLOCKS, c->viewsets);
	}
	b->table = true;
	b->viewset = st->viewset;
	memcpy (b->offsets, c->viewsets, sizeof (b->offsets));
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Set 2.

static void Give (vk_bound *b, uint32_t binding, uint64_t object, uint32_t ofs, uint32_t size)
{
	const uint32_t bit = 1u << binding;
	vk_given	  *g = &b->give[binding];
	b->given |= bit;
	if (b->has & bit && g->object == object && g->ofs == ofs && g->size == size)
		return;
	g->object = object;
	g->ofs = ofs;
	g->size = size;
	b->fresh |= bit;
}

void vk_give_buffer (qvk_cmd *c, uint32_t binding, qvk_range r)
{
	Give (&vk_states[c->stream].b, binding, r.size ? r.buf.id : 0, r.size ? r.ofs : 0, r.size);
}

void vk_give_image (qvk_cmd *c, uint32_t binding, VkImageView view, VkImageLayout layout)
{
	Give (&vk_states[c->stream].b, binding, (uint64_t) view, (uint32_t) layout, 0);
}

void vk_bind_given (qvk_cmd *c, VkPipelineBindPoint point)
{
	vk_bound			  *b = &vk_states[c->stream].b;
	VkWriteDescriptorSet   w[27];
	VkDescriptorBufferInfo buffers[17];
	VkDescriptorImageInfo  images[10];
	uint32_t			   key[1 + 27 * 4], words = 1, n = 0, nb = 0, ni = 0, left;
	VkDescriptorSet		   set = VK_NULL_HANDLE;
	bool				   fresh = true;
	const uint32_t		   given = b->given;
	uint32_t			   blockofs = 0;

	if (!b->fresh)
	{ // (a set may hold more than this program reads)
		b->given = 0;
		return;
	}
	if (!vk_on11 && b->fresh == 1u << 31)
	{ // a block alone: what most draws of a list change
		const vk_given		  *g = &b->give[31];
		VkDescriptorBufferInfo info;
		VkWriteDescriptorSet   one = {.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
									  .dstBinding = 31,
									  .descriptorCount = 1,
									  .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
									  .pBufferInfo = &info};
		info.buffer = vk_buffer ((qvk_range) {{(uint32_t) g->object}, g->ofs, g->size}, &info.offset);
		info.range = g->size ? g->size : VK_WHOLE_SIZE;
		vkCmdPushDescriptorSetKHR (c->cb, point, layout, 2, 1, &one);
		b->has |= b->fresh;
		b->given = b->fresh = 0;
		return;
	}
	if (vk_on11)
	{ // the whole of what the program has
		key[0] = given;
		for (left = given; left; left &= left - 1)
		{
			memcpy (&key[words], &b->give[__builtin_ctz (left)], 16);
			words += 4;
		}
		if (blockmoves && given >> 31)
		{ // (the last one)
			blockofs = b->give[31].ofs;
			key[words - 2] = 0;
		}
		set = Find (DRAW, key, words, &fresh);
	}
	if (fresh)
	{
		for (left = vk_on11 ? given : b->fresh; left; left &= left - 1)
		{
			const uint32_t k = (uint32_t) __builtin_ctz (left);
			const vk_given *g = &b->give[k];
			w[n] = (VkWriteDescriptorSet) {.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = set, .dstBinding = k, .descriptorCount = 1};
			if (k < 16 || k == 31)
			{
				VkDescriptorBufferInfo *info = &buffers[nb++];
				info->buffer = vk_buffer ((qvk_range) {{(uint32_t) g->object}, g->ofs, g->size}, &info->offset);
				info->range = g->size ? g->size : VK_WHOLE_SIZE; // (the empty buffer's)
				w[n].descriptorType = k < 16 ? VK_DESCRIPTOR_TYPE_STORAGE_BUFFER : BlockType ();
				if (blockmoves && k == 31)
					info->offset = 0;
				w[n].pBufferInfo = info;
			}
			else
			{
				images[ni] = (VkDescriptorImageInfo) {VK_NULL_HANDLE, (VkImageView) g->object, (VkImageLayout) g->ofs};
				w[n].descriptorType = k < 24 ? VK_DESCRIPTOR_TYPE_STORAGE_IMAGE : VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT;
				w[n].pImageInfo = &images[ni++];
			}
			n++;
		}
		if (vk_on11)
			vkUpdateDescriptorSets (vk.device, n, w, 0, NULL);
		else
			vkCmdPushDescriptorSetKHR (c->cb, point, layout, 2, n, w);
	}
	if (vk_on11)
	{
		vkCmdBindDescriptorSets (c->cb, point, layout, 2, 1, &set, blockmoves, &blockofs);
		b->drawset = set;
		b->has = given; // nothing else is in it
	}
	else
		b->has |= b->fresh;
	b->given = b->fresh = 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// A draw's own textures.

void vk_bind_own (qvk_cmd *c, VkPipelineBindPoint point, uint16_t program, const void *block)
{
	vk_bound			 *b = &vk_states[c->stream].b;
	const vk_program	 *p = &vk_programs (NULL)[program];
	const vk_field		 *f = vk_fields () + p->firstfield;
	uint32_t			  key[MOST_OWN + 1], n = 0, k, i;
	VkDescriptorImageInfo images[MOST_OWN];
	VkWriteDescriptorSet  w[MOST_OWN];
	VkDescriptorSet		  set;
	bool				  fresh;
	if (!p->fields)
		return;
	key[n++] = program;
	for (k = 0; k < p->fields; k++)
		for (i = 0; i < f[k].count && f[k].kind != VK_FIELD_UNUSED && n <= MOST_OWN; i++)
			memcpy (&key[n++], (const byte *) block + f[k].offset + i * 4, 4); // (its empty ones are the dummies already)
	if (n == 1)
		return;
	set = Find (OWN, key, n, &fresh);
	if (fresh)
	{
		uint32_t writes = 0;
		for (k = 0, n = 0; k < p->fields; k++)
		{
			if (f[k].kind == VK_FIELD_UNUSED)
				continue;
			w[writes++] = (VkWriteDescriptorSet) {.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
												  .dstSet = set,
												  .dstBinding = f[k].binding,
												  .descriptorCount = f[k].count,
												  .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
												  .pImageInfo = &images[n]};
			for (i = 0; i < f[k].count; i++, n++)
				vk_tex_info (key[n + 1], &images[n]);
		}
		vkUpdateDescriptorSets (vk.device, writes, w, 0, NULL);
	}
	if (b->ownset != set)
		vkCmdBindDescriptorSets (c->cb, point, layout, 3, 1, &set, 0, NULL);
	b->ownset = set;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static VkDescriptorSetLayout MakeLayout (const VkDescriptorSetLayoutBinding *bindings, uint32_t count, VkDescriptorSetLayoutCreateFlags flags, const char *name)
{
	const VkDescriptorSetLayoutCreateInfo info = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO, .flags = flags, .bindingCount = count, .pBindings = bindings};
	VkDescriptorSetLayout out = VK_NULL_HANDLE;
	vk_must (vkCreateDescriptorSetLayout (vk.device, &info, NULL, &out), "vkCreateDescriptorSetLayout");
	vk_name (VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT, (uint64_t) out, name);
	return out;
}

uint32_t vk_sets_prepare (void)
{
	uint32_t i, k;
	numown = 0;
	memset (owncount, 0, sizeof (owncount));
	if (vk_pack_own_textures ())
	{ // one layout for all programs: each binding as wide as the widest program has it
		int				  count;
		const vk_program *p = vk_programs (&count);
		const vk_field	 *f = vk_fields ();
		uint32_t		  total = 0;
		for (i = 0; i < (uint32_t) count; i++)
			for (k = p[i].firstfield; k < p[i].firstfield + p[i].fields; k++)
				if (f[k].kind != VK_FIELD_UNUSED)
				{
					if (f[k].binding >= MOST_OWN)
						Sys_Error ("%s: more than %d textures of its own", p[i].name, MOST_OWN);
					owncount[f[k].binding] = q_max (owncount[f[k].binding], (uint32_t) f[k].count);
					numown = q_max (numown, f[k].binding + 1u);
				}
		for (i = 0; i < numown; i++)
		{
			owncount[i] = q_max (owncount[i], 1u);
			total += owncount[i];
		}
		if (total > MOST_OWN)
			Sys_Error ("The programs' own textures need a set of %u descriptors, more than %d", total, MOST_OWN);
		return total;
	}
	return 0;
}

void vk_sets_open (void)
{
	const VkShaderStageFlags	 all = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT | VK_SHADER_STAGE_COMPUTE_BIT;
	const VkPushConstantRange	 push = {all, 0, 128};
	VkDescriptorSetLayoutBinding b[MOST_OWN];
	VkDescriptorSetLayout		 sets[4];
	uint32_t					 n = 0, i, most = 256;
	VkPipelineLayoutCreateInfo	 info = {
		  .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO, .setLayoutCount = 3, .pSetLayouts = sets, .pushConstantRangeCount = 1, .pPushConstantRanges = &push};

	for (i = 0; i < QVK_VIEW_BLOCKS; i++)
		b[n++] = (VkDescriptorSetLayoutBinding) {i, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1, all, NULL};
	for (i = 0; i < QVK_VIEW_STORAGES; i++)
		b[n++] = (VkDescriptorSetLayoutBinding) {8 + i, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, all, NULL};
	for (i = 0; i < QVK_VIEW_IMAGES; i++)
		b[n++] = (VkDescriptorSetLayoutBinding) {16 + i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, all, NULL};
	sets[0] = viewlayout = MakeLayout (b, n, 0, "the view's set");
	sets[1] = vk_table_layout;
	n = 0;
	for (i = 0; i < QVK_DRAW_BUFFERS; i++)
		b[n++] = (VkDescriptorSetLayoutBinding) {i, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, all, NULL};
	for (i = 0; i < QVK_DRAW_IMAGES; i++)
		b[n++] = (VkDescriptorSetLayoutBinding) {16 + i, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, NULL};
	for (i = 0; i < QVK_DRAW_INPUTS; i++)
		b[n++] = (VkDescriptorSetLayoutBinding) {24 + i, VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, 1, VK_SHADER_STAGE_FRAGMENT_BIT, NULL};
	blockmoves = vk_on11 && vk_limits.maxDescriptorSetUniformBuffersDynamic > QVK_VIEW_BLOCKS;
	b[n++] = (VkDescriptorSetLayoutBinding) {31, BlockType (), 1, all, NULL};
	sets[2] = drawlayout = MakeLayout (b, n, vk_on11 ? 0 : VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT, "a draw's set");

	// Set 3's bindings and the device limits must use the same widths, including holes.
	if (vk_pack_own_textures ())
	{
		for (i = 0; i < numown; i++)
			b[i] = (VkDescriptorSetLayoutBinding) {i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, owncount[i], all, NULL};
		sets[3] = ownlayout = MakeLayout (b, numown, 0, "a draw's own textures");
		info.setLayoutCount = 4;
	}
	vk_must (vkCreatePipelineLayout (vk.device, &info, NULL, &layout), "vkCreatePipelineLayout");
	vk_name (VK_OBJECT_TYPE_PIPELINE_LAYOUT, (uint64_t) layout, "every program's layout");

	for (i = 0; i < QVK_VIEW_BLOCKS; i++)
		most = q_max (most, vk_view_block_size (i));
	{
		void *none = calloc (1, most);
		if (!none)
			Sys_Error ("vk_descriptor: out of memory");
		zeros = qvk_buffer_create ("an empty block", most, none);
		free (none);
	}
	{
		const float one[4] = {0.f, 0.f, 0.f, 1.f};
		onevertex = qvk_buffer_create ("an attribute that isn't there", sizeof (one), one);
	}
	current = 0;
}

void vk_sets_close (void) // the device is idle
{
	int f, k, i;
	for (f = 0; f < VK_FRAMES; f++)
		for (k = 0; k < KINDS; k++)
		{
			kind_t *kind = &kinds[f][k];
			for (i = 0; i < kind->count; i++)
				vkDestroyDescriptorPool (vk.device, kind->pools[i], NULL);
			free (kind->pools);
			free (kind->cache.list);
			free (kind->cache.words);
		}
	memset (kinds, 0, sizeof (kinds));
	vkDestroyPipelineLayout (vk.device, layout, NULL);
	vkDestroyDescriptorSetLayout (vk.device, viewlayout, NULL);
	vkDestroyDescriptorSetLayout (vk.device, drawlayout, NULL);
	if (ownlayout)
		vkDestroyDescriptorSetLayout (vk.device, ownlayout, NULL);
	layout = VK_NULL_HANDLE;
	viewlayout = drawlayout = ownlayout = VK_NULL_HANDLE;
	zeros.id = onevertex.id = 0; // (its memory goes with the buffers)
}
