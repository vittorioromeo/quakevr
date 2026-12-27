// Quake/vk/vk_draw.c -- draws and dispatches. Each carries all it needs; what the command buffer already has isn't said again.
// Nothing here allocates, looks a name up or takes a lock, once a draw's pipeline and sets are there.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "../vr/vr_profile.h" // (its count of the draws)
#include "vk_core.h"
#include "vk_pack.h"

#define ALL_STAGES (VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT | VK_SHADER_STAGE_COMPUTE_BIT)

typedef struct {
	uint8_t test, write, op;
} ztest_t;

static const ztest_t ztests[] = {
	[QVK_Z_OFF] = {0, 0, VK_COMPARE_OP_ALWAYS},			 [QVK_Z_TEST] = {1, 0, VK_COMPARE_OP_GREATER_OR_EQUAL},
	[QVK_Z_WRITE] = {1, 1, VK_COMPARE_OP_GREATER_OR_EQUAL}, [QVK_Z_ALWAYS_WRITE] = {1, 1, VK_COMPARE_OP_ALWAYS},
	[QVK_Z_BEHIND] = {1, 0, VK_COMPARE_OP_LESS},			 [QVK_Z_NEARER] = {1, 0, VK_COMPARE_OP_GREATER},
	[QVK_Z_EQUAL] = {1, 0, VK_COMPARE_OP_EQUAL},
};

typedef struct {
	uint8_t pass, op, reference, compare, write; // VkStencilOp, VkCompareOp, the two masks
	bool	own;								  // the reference is the draw's stencilref
} stencil_t;

static const float nearest[] = {[QVK_RANGE_FULL] = 0.f, [QVK_RANGE_VIEWMODEL] = 0.7f, [QVK_RANGE_NEAR] = 1.f}; // qvk_zrange: up to 1

static const stencil_t stencils[] = {
	[QVK_ST_MARK_SKY] = {VK_STENCIL_OP_REPLACE, VK_COMPARE_OP_ALWAYS, 1, 1, 1},
	[QVK_ST_ON_SKY] = {VK_STENCIL_OP_KEEP, VK_COMPARE_OP_EQUAL, 1, 1, 0},
	[QVK_ST_MARK_OIT] = {VK_STENCIL_OP_REPLACE, VK_COMPARE_OP_ALWAYS, 2, 2, 2},
	[QVK_ST_ON_OIT] = {VK_STENCIL_OP_KEEP, VK_COMPARE_OP_EQUAL, 2, 2, 0},
	[QVK_ST_MARK_REACTIVE] = {VK_STENCIL_OP_REPLACE, VK_COMPARE_OP_ALWAYS, 4, 4, 4},
	[QVK_ST_ONCE] = {VK_STENCIL_OP_REPLACE, VK_COMPARE_OP_NOT_EQUAL, 0x80, 0x80, 0x80},
	[QVK_ST_ONCE_CLEAR] = {VK_STENCIL_OP_ZERO, VK_COMPARE_OP_ALWAYS, 0, 0x80, 0x80},
	[QVK_ST_UNDER_SKIP] = {VK_STENCIL_OP_KEEP, VK_COMPARE_OP_NOT_EQUAL, 0, 0x7C, 0, true},
	[QVK_ST_UNDER_MARK] = {VK_STENCIL_OP_REPLACE, VK_COMPARE_OP_NOT_EQUAL, 0, 0x7C, 0x7C, true},
	[QVK_ST_UNDER_CLEAR] = {VK_STENCIL_OP_ZERO, VK_COMPARE_OP_ALWAYS, 0, 0x7C, 0x7C},
	[QVK_ST_WASH] = {VK_STENCIL_OP_INCREMENT_AND_CLAMP, VK_COMPARE_OP_EQUAL, 0, 0xFF, 0xFF},
};

// The command buffer is new, or a pass or its step has begun: nothing counts as bound.
static vk_bound *Bound (qvk_cmd *c)
{
	vk_bound *b = &vk_states[c->stream].b;
	if (!c->sent.pipeline)
	{
		memset (b, 0xFF, sizeof (*b));
		b->viewset = b->ownset = b->drawset = VK_NULL_HANDLE;
		b->has = b->given = b->fresh = 0;
		b->table = false;
		b->pushed = b->flags = 0;
	}
	return b;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// What a draw and a dispatch have alike: block, textures, storage.

// The block with a dummy in each empty field that isn't a plain 2D one (its 0 is black already).
static const void *Filled (const vk_program *p, const void *block, uint32_t *tmp, qvk_range *uploaded)
{
	const vk_field *f = vk_fields () + p->firstfield;
	const void	   *out = block;
	uint32_t		k, i;
	for (k = 0; k < p->fields; k++, f++)
	{
		if ((f->kind == QVK_2D && f->number == VK_NUMBER_FLOAT && !f->flags) || f->kind == VK_FIELD_UNUSED)
			continue;
		for (i = 0; i < f->count; i++)
			if (!(((const uint32_t *) block)[f->offset / 4 + i] & 0xFFFFF))
			{
				if (out == block)
				{
					if (tmp)
						memcpy (tmp, block, p->blocksize);
					else
					{
						// Large blocks go straight into the upload ring. Patch in place and keep
						// reading the source, as writes to the GPU mapping may be combined.
						*uploaded = qvk_upload (block, p->blocksize);
						tmp = (uint32_t *) qvk_ptr (*uploaded);
					}
					out = tmp;
				}
				tmp[f->offset / 4 + i] = vk_dummy ((qvk_kind) f->kind, f->number, f->flags & VK_FIELD_MS, f->flags & VK_FIELD_SHADOW);
			}
	}
	return out;
}

static bool SameRange (const qvk_range *a, const qvk_range *b) { return a->buf.id == b->buf.id && a->ofs == b->ofs && a->size == b->size; }

// A written buffer that nothing is given for: the layer takes the empty one for a place that two draws race for, though none
// writes it. While it looks, each draw has a place of its own.
static qvk_range WrittenRange (const vk_program *p, uint32_t slot, qvk_range r)
{
	static const uint32_t none[4];
	return r.size || !vk_validating || !(p->written >> slot & 1) ? r : qvk_upload (none, sizeof (none));
}

// Storage masks combine the two graphics stages. Keep possible fragment reads across submissions until
// OpenFrame has waited for their frame. Collisions and gaps between ranges can only add waits.
typedef struct {
	uint64_t frame;
	uint32_t first, end;
} fragment_read_t;

static fragment_read_t fragmentReads[1024];
static bool fragmentWaited[QVK_STREAMS];

static void FragmentRead (qvk_range r, uint64_t frame)
{
	fragment_read_t *read = &fragmentReads[r.buf.id % countof (fragmentReads)];
	if (!r.size)
		return;
	if (!read->frame || frame - read->frame >= VK_FRAMES)
	{
		read->first = r.ofs;
		read->end = r.ofs + r.size;
	}
	else
	{
		read->first = q_min (read->first, r.ofs);
		read->end = q_max (read->end, r.ofs + r.size);
	}
	read->frame = frame;
}

static void GiveStorage (qvk_cmd *c, const vk_program *p, const qvk_bind *binds, uint32_t numbinds)
{
	const uint64_t frame = c->open && (p->stages & VK_STAGE_FS) ? qvk_frame_number () : 0;
	uint32_t left = p->storage, k;
	for (k = 0; k < numbinds; k++)
		if (left >> binds[k].slot & 1) // (another isn't the program's: the checker's matter)
		{
			left &= ~(1u << binds[k].slot);
			if (frame)
				FragmentRead (binds[k].r, frame);
			vk_give_buffer (c, binds[k].slot, WrittenRange (p, binds[k].slot, binds[k].r));
		}
	for (; left; left &= left - 1) // nobody named these: the empty buffer
	{
		k = (uint32_t) __builtin_ctz (left);
		vk_give_buffer (c, k, WrittenRange (p, k, (qvk_range) {{0}, 0, 0}));
	}
}

static void GiveBlock (qvk_cmd *c, vk_bound *b, const vk_program *p, const vk_program_more *m, uint16_t program, const void *block, VkPipelineBindPoint point)
{
	uint32_t tmp[sizeof (c->sent.push) / sizeof (uint32_t)];
	qvk_range uploaded = {0};
	const bool big = (m->uses & VK_BIG_BLOCK) != 0;
	if (!p->blocksize)
		return;
	block = Filled (p, block, big ? NULL : tmp, &uploaded);
	if (vk_pack_own_textures ())
		vk_bind_own (c, point, program, block);
	if (big)
		vk_give_buffer (c, 31, uploaded.size ? uploaded : qvk_upload (block, p->blocksize));
	else if (b->pushed < p->blocksize || memcmp (c->sent.push, block, p->blocksize))
	{
		const uint32_t size = (p->blocksize + 3u) & ~3u;
		memcpy (c->sent.push, block, p->blocksize);
		vkCmdPushConstants (c->cb, vk_layout (), ALL_STAGES, 0, size, c->sent.push);
		b->pushed = q_max (b->pushed, (uint32_t) p->blocksize); // (what lies behind a shorter one is still there)
	}
}

static bool GoodBlock (const qvk_cmd *c, const vk_program *p, const void *block, uint32_t size)
{
	if (size == p->blocksize && (block || !size))
		return true;
	vk_error ("%s%s%s\"%s\": a block of %u bytes, the program's has %u", c->open ? "pass \"" : "", c->open ? c->chain[c->step].name : "", c->open ? "\": " : "", p->name,
			  block ? size : 0, p->blocksize);
	return false;
}

static bool NeedsView (const vk_program *p, const vk_program_more *m)
{
	(void) p;
	return m->viewblocks || m->viewstorages || m->viewimages;
}

// The last pipelines by all that one is chosen by: two states in turn, which a list of draws often has, look nothing up.
typedef struct {
	qvk_state  state;
	uint32_t   signature, epoch;
	float	   shading;
	uint8_t	   many, flipped;
	VkPipeline pipeline; // 0: none is kept here
} lastpipeline_t;
static lastpipeline_t last[64];

static VkPipeline Pipeline (const qvk_cmd *c, vk_stream_state *st, const qvk_state *s)
{
	const float	  shading = c->chain[c->step].sample_shading;
	const uint8_t many = st->numviewports > 1, flipped = st->flipped;
	uint64_t	  words[2];
	uint32_t	  k;
	_Static_assert (sizeof (*s) <= sizeof (words), "a state is two words");
	if (st->pipeline && st->signature == c->signature && st->epoch == vk_pipelines_epoch && st->many == many && !memcmp (&st->state, s, sizeof (*s)))
		return st->pipeline;
	memset (words, 0, sizeof (words));
	memcpy (words, s, sizeof (*s));
	k = (uint32_t) (((words[0] ^ words[1] * 0x9E3779B97F4A7C15ull ^ c->signature) * 0x9E3779B97F4A7C15ull) >> 58);
	if (last[k].pipeline && last[k].epoch == vk_pipelines_epoch && last[k].signature == c->signature && last[k].shading == shading && last[k].many == many &&
		last[k].flipped == flipped && !memcmp (&last[k].state, s, sizeof (*s)))
	{
		st->pipeline = last[k].pipeline;
		st->signature = c->signature;
		st->epoch = vk_pipelines_epoch;
		st->many = many;
		st->state = *s;
		return st->pipeline;
	}
	last[k].pipeline = vk_pipeline (c, s);
	last[k].state = *s;
	last[k].signature = c->signature;
	last[k].epoch = vk_pipelines_epoch;
	last[k].shading = shading;
	last[k].many = many;
	last[k].flipped = flipped;
	return last[k].pipeline;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The state that isn't the pipeline's.

static void SetViewports (qvk_cmd *c, const vk_stream_state *st, qvk_zrange range)
{
	VkViewport		   v[16];
	const int		   count = st->numviewports > 1 ? 16 : 1;
	int				   i;
	for (i = 0; i < count; i++)
	{
		const qvk_rect *r = &st->viewports[i < st->numviewports ? i : 0];
		v[i] = (VkViewport) {(float) r->x, (float) r->y, (float) q_max (r->w, 1), (float) q_max (r->h, 1), nearest[range], 1.f};
		if (st->flipped)
		{
			v[i].y = (float) (st->height - r->y);
			v[i].height = -v[i].height;
		}
	}
	vkCmdSetViewport (c->cb, 0, count, v);
}

static void SetStencil (qvk_cmd *c, vk_bound *b, const vk_stream_state *st, const qvk_draw_desc *d)
{
	const VkStencilFaceFlags both = VK_STENCIL_FACE_FRONT_AND_BACK;
	const int				 preset = st->hasstencil ? (d->state->stencil ? d->state->stencil : st->stencil) : QVK_ST_OFF;
	const stencil_t			*s = &stencils[preset];
	const uint8_t			 reference = s->own ? d->stencilref : s->reference;
	if (b->stest != (preset != QVK_ST_OFF))
	{
		b->stest = preset != QVK_ST_OFF;
		vkCmdSetStencilTestEnable (c->cb, b->stest);
	}
	if (b->spreset != preset)
	{
		b->spreset = preset;
		vkCmdSetStencilOp (c->cb, both, VK_STENCIL_OP_KEEP, (VkStencilOp) s->pass, VK_STENCIL_OP_KEEP, (VkCompareOp) s->op);
		vkCmdSetStencilCompareMask (c->cb, both, s->compare);
		vkCmdSetStencilWriteMask (c->cb, both, s->write);
		vkCmdSetStencilReference (c->cb, both, reference);
		b->stencilref = reference;
	}
	else if (b->stencilref != reference)
	{
		b->stencilref = reference;
		vkCmdSetStencilReference (c->cb, both, reference);
	}
}

static void SetBlend (qvk_cmd *c, vk_bound *b, const vk_stream_state *st, const qvk_state *s)
{
	const int32_t masks = (int32_t) vk_masks (s, st->colors);
	const uint32_t n = (uint32_t) st->colors;
	uint32_t	   k;
	if (b->blend != s->blend)
	{
		VkBool32				on[4];
		VkColorBlendEquationEXT e[4];
		for (k = 0; k < n; k++)
		{
			on[k] = vk_blends (s->blend, (int) k);
			e[k] = vk_blend_equation (s->blend, (int) k);
		}
		vkCmdSetColorBlendEnableEXT (c->cb, 0, n, on);
		vkCmdSetColorBlendEquationEXT (c->cb, 0, n, e);
		b->blend = s->blend;
	}
	if (b->masks != masks)
	{
		VkColorComponentFlags m[4];
		for (k = 0; k < n; k++)
			m[k] = (VkColorComponentFlags) (masks >> k * 4 & 15);
		vkCmdSetColorWriteMaskEXT (c->cb, 0, n, m);
		b->masks = masks;
	}
}

static void SetState (qvk_cmd *c, vk_bound *b, const vk_stream_state *st, const qvk_draw_desc *d)
{
	const qvk_state *s = d->state;
	const ztest_t	*z = &ztests[s->z];
	const int		 test = st->hasdepth && z->test, write = test && z->write && !st->readonly;
	const int		 cull = s->cull == QVK_CULL_NONE ? VK_CULL_MODE_NONE : s->cull == QVK_CULL_FRONT ? VK_CULL_MODE_FRONT_BIT : VK_CULL_MODE_BACK_BIT;
	// GL's clockwise front: the two APIs count a triangle's area with opposite signs.
	const int front = st->flipped ? VK_FRONT_FACE_CLOCKWISE : VK_FRONT_FACE_COUNTER_CLOCKWISE;
	const int topology = s->topology == QVK_LINES			 ? VK_PRIMITIVE_TOPOLOGY_LINE_LIST
						 : s->topology == QVK_TRIANGLE_STRIP ? VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP
															 : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	if (b->cull != cull)
		vkCmdSetCullMode (c->cb, (VkCullModeFlags) (b->cull = (int8_t) cull));
	if (b->front != front)
		vkCmdSetFrontFace (c->cb, (VkFrontFace) (b->front = (int8_t) front));
	if (b->topology != topology)
		vkCmdSetPrimitiveTopology (c->cb, (VkPrimitiveTopology) (b->topology = (int8_t) topology));
	if (b->ztest != test)
		vkCmdSetDepthTestEnable (c->cb, (VkBool32) (b->ztest = (int8_t) test));
	if (b->zwrite != write)
		vkCmdSetDepthWriteEnable (c->cb, (VkBool32) (b->zwrite = (int8_t) write));
	if (b->zop != z->op)
		vkCmdSetDepthCompareOp (c->cb, (VkCompareOp) (b->zop = (int8_t) z->op));
	if (vk_shape_of (c->signature)->rate)
	{
		const int full = (s->flags & QVK_FULL_RATE) != 0;
		if (b->fullrate != full)
		{
			const VkExtent2D						 one = {1, 1};
			const VkFragmentShadingRateCombinerOpKHR ops[2] = {VK_FRAGMENT_SHADING_RATE_COMBINER_OP_KEEP_KHR,
															   full ? VK_FRAGMENT_SHADING_RATE_COMBINER_OP_KEEP_KHR : VK_FRAGMENT_SHADING_RATE_COMBINER_OP_REPLACE_KHR};
			vkCmdSetFragmentShadingRateKHR (c->cb, &one, ops);
			b->fullrate = (int8_t) full;
		}
	}
	if (vk_caps.dynamic_blend && st->colors)
		SetBlend (c, b, st, s);
}

static void SetOffset (qvk_cmd *c, vk_bound *b, const qvk_draw_desc *d)
{
	// The engine's OFFSET_* push away by its sign; reversed depth turns both around.
	const int	o = d->state->offset;
	const float units = -((float) o + d->offset), slope = -((o > 0 ? 1.f : o < 0 ? -1.f : 0.f) + d->slope);
	const bool	any = units != 0.f || slope != 0.f, had = b->flags & 2;
	if (!(b->flags & 4) || had != any)
	{
		vkCmdSetDepthBiasEnable (c->cb, any);
		b->flags = (uint8_t) ((b->flags & ~2) | 4 | (any ? 2 : 0));
	}
	if (b->units != units || b->slope != slope) // (NaN at first: unequal)
	{
		vkCmdSetDepthBias (c->cb, units, 0.f, slope);
		b->units = units;
		b->slope = slope;
	}
}

static void SetScissor (qvk_cmd *c, vk_bound *b, const vk_stream_state *st, const qvk_draw_desc *d)
{
	const VkRect2D r = vk_pass_rect (c, d->scissor.w ? d->scissor : st->area);
	VkRect2D	   all[16];
	int			   i;
	if (!memcmp (&r, &b->scissor, sizeof (r)))
		return;
	b->scissor = r;
	if (st->numviewports < 2)
	{
		vkCmdSetScissor (c->cb, 0, 1, &r);
		return;
	}
	for (i = 0; i < 16; i++)
		all[i] = r;
	vkCmdSetScissor (c->cb, 0, 16, all);
}

static void BindVertices (qvk_cmd *c, vk_bound *b, const qvk_draw_desc *d)
{
	const uint32_t used = vk_vertex_buffers (d->state->vertex, d->state->program);
	VkDeviceSize   ofs;
	VkBuffer	   buffer;
	uint32_t	   k;
	for (k = 0; k < 2; k++)
		if (used >> k & 1 && !SameRange (&b->vertices[k], &d->vertices[k]))
		{
			b->vertices[k] = d->vertices[k];
			buffer = vk_buffer (d->vertices[k], &ofs);
			vkCmdBindVertexBuffers2 (c->cb, k, 1, &buffer, &ofs, NULL, NULL);
		}
	if (used & 4 && !(b->flags & 1))
	{
		b->flags |= 1;
		buffer = vk_buffer (vk_one_vertex (), &ofs);
		vkCmdBindVertexBuffers2 (c->cb, 2, 1, &buffer, &ofs, NULL, NULL);
	}
	if (d->indices.size && (!SameRange (&b->indices, &d->indices) || b->indexbytes != d->indexbytes))
	{
		b->indices = d->indices;
		b->indexbytes = d->indexbytes;
		buffer = vk_buffer (d->indices, &ofs);
		vkCmdBindIndexBuffer (c->cb, buffer, ofs, d->indexbytes == 4 ? VK_INDEX_TYPE_UINT32 : VK_INDEX_TYPE_UINT16);
	}
}

void qvk_draw (qvk_cmd *c, const qvk_draw_desc *d)
{
	vk_stream_state		  *st;
	const vk_program	  *p;
	const vk_program_more *m;
	const char			  *wrong;
	VkPipeline			   pipeline;
	vk_bound			  *b;
	int					   k;

	if (!c) // (a pass that was refused)
		return;
	vr_profcounts.drawcalls++;
	st = &vk_states[c->stream];
	wrong = !c->open ? "no pass is open" : !c->view ? "qvk_set_view must come first, in every step" : !d->state ? "it has no state" : NULL;
	if (wrong)
	{
		vk_error ("qvk_draw%s%s%s: %s", c->open ? " in pass \"" : "", c->open ? c->chain[c->step].name : "", c->open ? "\"" : "", wrong);
		return;
	}
	vk_check_draw (c, d);
	pipeline = Pipeline (c, st, d->state);
	if (!pipeline)
		return;
	p = &vk_programs (NULL)[d->state->program];
	m = vk_more (d->state->program);
	if (!GoodBlock (c, p, d->block, d->blocksize))
		return;

	b = Bound (c);
	if (c->sent.pipeline != pipeline)
	{
		vkCmdBindPipeline (c->cb, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
		c->sent.pipeline = pipeline;
	}
	vk_bind_view (c, VK_PIPELINE_BIND_POINT_GRAPHICS);
	GiveBlock (c, b, p, m, d->state->program, d->block, VK_PIPELINE_BIND_POINT_GRAPHICS);
	if (p->storage)
		GiveStorage (c, p, d->storage, d->numstorage);
	if (m->viewstorages && (p->stages & VK_STAGE_FS))
	{
		const uint64_t frame = qvk_frame_number ();
		uint32_t mask = m->viewstorages;
		for (; mask; mask &= mask - 1)
			FragmentRead (c->view->storage[__builtin_ctz (mask)], frame);
	}
	if (m->uses & VK_USES_TILE)
		for (k = 0; k < 2; k++)
			if (st->inputs[k])
				vk_give_image (c, 24 + (uint32_t) k, st->inputs[k], st->inputlayouts[k]);
	vk_bind_given (c, VK_PIPELINE_BIND_POINT_GRAPHICS);

	if (b->serial != st->serial || b->zrange != d->zrange)
	{
		SetViewports (c, st, d->zrange);
		memset (&b->scissor, 0xFF, sizeof (b->scissor));
		b->serial = st->serial;
		b->zrange = (uint8_t) d->zrange;
	}
	SetScissor (c, b, st, d);
	if (memcmp (&b->state, d->state, sizeof (b->state)))
	{
		SetState (c, b, st, d);
		b->state = *d->state;
	}
	SetStencil (c, b, st, d);
	SetOffset (c, b, d);
	BindVertices (c, b, d);

	if (d->indirect.size)
	{
		VkDeviceSize   ofs;
		const VkBuffer buffer = vk_buffer (d->indirect, &ofs);
		if (d->indices.size)
			vkCmdDrawIndexedIndirect (c->cb, buffer, ofs, d->numindirect, sizeof (VkDrawIndexedIndirectCommand));
		else
			vkCmdDrawIndirect (c->cb, buffer, ofs, d->numindirect, sizeof (VkDrawIndirectCommand));
	}
	else if (d->indices.size)
		vkCmdDrawIndexed (c->cb, d->count, q_max (d->instances, 1u), d->first, d->base, d->firstinstance);
	else
		vkCmdDraw (c->cb, d->count, q_max (d->instances, 1u), d->first, d->firstinstance);
	if (p->written)
	{
		c->wrotestages |= VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
		c->wrote |= VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// BEFORE has seen all draws that can precede it. In later streams an earlier stream can still
// record draws after this dispatch was recorded, so wait once even if the buffer isn't known yet.
static bool WaitForFragments (const qvk_cmd *c, const qvk_dispatch_desc *d, uint32_t written)
{
	uint32_t k;
	if (vk_states[c->stream].dispatched && fragmentWaited[c->stream])
		return false;
	for (k = 0; k < d->numstorage; k++)
	{
		const qvk_bind *b = &d->storage[k];
		const qvk_range r = b->r;
		const fragment_read_t *read = &fragmentReads[r.buf.id % countof (fragmentReads)];
		if (!r.size || b->slot >= 16 || !(written >> b->slot & 1))
			continue;
		if (c->stream != QVK_BEFORE || (read->frame && qvk_frame_number () - read->frame < VK_FRAMES &&
			r.ofs < read->end && read->first < r.ofs + r.size))
			return true;
	}
	return false;
}

// Images marked QVK_IN_TURNS are only reused after their readers have finished.
VkPipelineStageFlags2 vk_dispatch_waits (const qvk_cmd *c, const qvk_dispatch_desc *d)
{
	const vk_program	 *p = &vk_programs (NULL)[d->program];
	VkPipelineStageFlags2 stages = 0;
	uint32_t			  k;
	if (!vk_states[c->stream].dispatched && (p->written || p->images >> 8))
		stages = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT | VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT;
	// A read-only dispatch leaves no pending writes for vk_settle. Order its reads before reuse.
	if (p->written && !(c->wrotestages & VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT))
		stages |= VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
	if (p->written && WaitForFragments (c, d, p->written))
		stages |= VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
	for (k = 0; k < d->numimages; k++)
		if (p->images >> (8 + d->images[k].slot) & 1)
		{ // (all that may read it: nobody notes who samples through an index that was kept)
			const vk_image_slot *slot = vk_image (d->images[k].image);
			stages |= slot && !(slot->desc.use & QVK_IN_TURNS) ? slot->readers : 0;
		}
	return d->apart ? stages & ~VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT : stages;
}

static void WaitForReaders (qvk_cmd *c, const vk_program *p, const qvk_dispatch_desc *d)
{
	const VkPipelineStageFlags2 stages = vk_dispatch_waits (c, d);
	if (stages)
	{
		const VkMemoryBarrier2 b = {.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2, .srcStageMask = stages, .dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT};
		const VkDependencyInfo info = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = &b};
		vkCmdPipelineBarrier2 (c->cb, &info);
	}
	if (p->written || p->images >> 8)
	{
		if (!vk_states[c->stream].dispatched)
			fragmentWaited[c->stream] = false;
		if (stages & VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT)
			fragmentWaited[c->stream] = true;
		vk_states[c->stream].dispatched = true;
	}
}

// Its storage images' views, by slot; false: one is missing or can't be stored to (said).
static bool StorageViews (const vk_program *p, const qvk_dispatch_desc *d, VkImageView views[8])
{
	uint32_t left = (p->images | p->images >> 8) & 0xFF, k;
	for (k = 0; k < d->numimages; k++)
	{
		const qvk_bind_image *i = &d->images[k];
		const qvk_view_of	  of = {.level = i->level, .levels = 1};
		const vk_image_slot	 *slot = vk_image (i->image);
		if (!slot || !(left >> i->slot & 1))
			continue;
		if (!(slot->desc.use & QVK_STORED))
		{
			vk_error ("the dispatch of \"%s\": \"%s\" wasn't made with QVK_STORED", p->name, slot->name);
			return false;
		}
		views[i->slot] = vk_image_view (i->image, &of, false);
		if (views[i->slot])
			left &= ~(1u << i->slot);
	}
	if (left)
		vk_error ("the dispatch of \"%s\": a storage image that it uses is missing (slots %x)", p->name, left);
	return !left;
}

void qvk_dispatch (qvk_cmd *c, const qvk_dispatch_desc *d)
{
	const vk_program	  *p;
	const vk_program_more *m;
	VkPipeline			   pipeline;
	VkImageView			   views[8] = {VK_NULL_HANDLE};
	vk_bound			  *b;
	uint32_t			   k;
	if (c->open)
	{
		vk_error ("qvk_dispatch in pass \"%s\"", c->chain[c->step].name);
		return;
	}
	vk_stream_begin (c); // (a read since the caller got it took its command buffer)
	vk_check_dispatch (c, d);
	pipeline = vk_compute (d->program);
	if (!pipeline)
		return;
	p = &vk_programs (NULL)[d->program];
	m = vk_more (d->program);
	if (!GoodBlock (c, p, d->block, d->blocksize))
		return;
	if (!c->view && NeedsView (p, m))
	{
		vk_error ("the dispatch of \"%s\" reads the view: qvk_set_view on its stream first", p->name);
		return;
	}
	if (!StorageViews (p, d, views) || (!d->indirect.size && (!d->x || !d->y || !d->z)))
		return;
	WaitForReaders (c, p, d);
	if (!d->apart)
		vk_settle (c);
	vk_crumb (p->name);

	b = Bound (c);
	if (c->sent.pipeline != pipeline)
	{
		vkCmdBindPipeline (c->cb, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
		c->sent.pipeline = pipeline;
	}
	if (c->view)
		vk_bind_view (c, VK_PIPELINE_BIND_POINT_COMPUTE);
	else
		vk_bind_table (c, VK_PIPELINE_BIND_POINT_COMPUTE);
	GiveBlock (c, b, p, m, d->program, d->block, VK_PIPELINE_BIND_POINT_COMPUTE);
	if (p->storage)
		GiveStorage (c, p, d->storage, d->numstorage);
	for (k = 0; k < d->numimages; k++)
	{
		const uint32_t slot = d->images[k].slot;
		vk_image_slot *image = slot < 8 && views[slot] ? vk_image (d->images[k].image) : NULL;
		if (!image)
			continue;
		image->usedframe = qvk_frame_number ();
		if (p->images >> (8 + slot) & 1)
			image->lost = false;
		vk_give_image (c, 16u + slot, views[slot], VK_IMAGE_LAYOUT_GENERAL);
	}
	vk_bind_given (c, VK_PIPELINE_BIND_POINT_COMPUTE);
	if (d->indirect.size)
	{
		VkDeviceSize   ofs;
		const VkBuffer buffer = vk_buffer (d->indirect, &ofs);
		vkCmdDispatchIndirect (c->cb, buffer, ofs);
	}
	else
		vkCmdDispatch (c->cb, d->x, d->y, d->z);
	if (p->written || p->images >> 8)
	{
		c->wrotestages |= VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
		c->wrote |= VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
	}
}
