// QVR: the world's textures in arrays (vr/vr_worldarrays.cpp; R_WorldInArrays: the Quest, -vkmobile): the calls merged, the
// arrays' draws. r_world.c includes this file (one translation unit: the same statics). Not compiled on its own
// (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
R_PlanMerge, R_DispatchMerges, R_DrawBatchArrays -- QVR

A batch of the opaque world whose textures are in arrays, drawn with its program's array twin (WORLD_ARRAYS): the calls of
the same four arrays as one draw (a group: their culled indices one after another, arrays_merge.comp; each vertex's call from
its command through CmdCall), the rest of them (instanced, or a command that is already taken) a draw each with their layer.
The calls' order changes from texture to texture, never within one. The view's merges are one dispatch, beside its cull and
before its passes: nothing between the draws of a pass, which would end it on a tiler. The depth pre-pass draws the same
merges.
=============
*/
#define MERGE_EXACT			0x80000000u // an item's command is of the kept ones: its count known here, in bits 12-30 of its group
#define MERGE_GROUP_BITS	12
#define MERGE_LAST			0x80000000u // a group's last item writes its draw
typedef struct { uint32_t cmd, groupfirst, base, group; } bmodel_merge_item_t; // arrays_merge.comp's items
typedef struct
{
	const bmodel_gpu_call_t	*like;	// its first call: its four arrays (and their samplers) are the group's
	int			count, items;		// its calls, those that have their item already
	uint32_t	capacity, exact;	// its most indices, those of the kept commands placed so far
	int			firstitem, number;	// ... in the view's items and its merged draws
	uint32_t	base;				// its indices' start
} bmodel_merge_group_t;
SDL_COMPILE_TIME_ASSERT (bmodel_merge_exact, QVR_BRUSH_SLOT_INDEXES < (1 << (31 - MERGE_GROUP_BITS)));

static struct { // seat-shared: the view's that is drawn now (bplan's), and scratch of a batch
	bmodel_merge_item_t		*items;
	int						numitems, maxitems, numdraws;
	uint32_t				indices;		// the most that the merges can write
	qvk_range				indexbuf, cmdbuf;
	bmodel_merge_group_t	*groups;		// a batch's
	int						maxgroups;
	int						*groupof;		// a batch's calls': its group, -1: not merged
	uint32_t				*exact;			// ... the indices of a kept command (0: a culled one, counted by the GPU)
	int						maxgroupof, maxexact;
	uint32_t				*cmdcall;		// a command's call in the batch
	unsigned				*cmdstamp;		// ... the batch that took it last
	unsigned				stamp;
	int						numcmds;		// their room: gl_bmodel_numcmds
} bmerge;

static void R_MergeStamps (void)
{
	if (bmerge.numcmds != gl_bmodel_numcmds) // the map's commands
	{
		VR_HeapFree (bmerge.cmdcall);
		VR_HeapFree (bmerge.cmdstamp);
		bmerge.numcmds = gl_bmodel_numcmds;
		bmerge.cmdcall = (uint32_t *) VR_HeapCalloc (q_max (bmerge.numcmds, 1), sizeof (bmerge.cmdcall[0]));
		bmerge.cmdstamp = (unsigned *) VR_HeapCalloc (q_max (bmerge.numcmds, 1), sizeof (bmerge.cmdstamp[0]));
		if (!bmerge.cmdcall || !bmerge.cmdstamp)
			Sys_Error ("R_MergeStamps: out of memory (%d commands)", bmerge.numcmds);
	}
	if (++bmerge.stamp == 0)
	{
		memset (bmerge.cmdstamp, 0, sizeof (bmerge.cmdstamp[0]) * q_max (bmerge.numcmds, 1));
		bmerge.stamp = 1;
	}
}

static int R_MergeGroup (int *numgroups, const bmodel_gpu_call_t *call)
{
	int g;
	for (g = 0; g < *numgroups; g++)
	{
		const bmodel_gpu_call_t *like = bmerge.groups[g].like;
		if (like->tex == call->tex && like->fullbright == call->fullbright && like->normalmap == call->normalmap && like->specularmap == call->specularmap &&
			(like->flags & 2) == (call->flags & 2))
			return g;
	}
	bmerge.groups = (bmodel_merge_group_t *) R_PlanRoom (bmerge.groups, &bmerge.maxgroups, g + 1, sizeof (bmerge.groups[0]));
	memset (&bmerge.groups[g], 0, sizeof (bmerge.groups[g]));
	bmerge.groups[g].like = call;
	++*numgroups;
	return g;
}

static void R_PlanMerge (bmodel_batch_t *b)
{
	int		i, k, g, numgroups = 0, numitems = 0, top = 0;
	int		run = -1;

	bmerge.groupof = (int *) R_PlanRoom (bmerge.groupof, &bmerge.maxgroupof, b->count, sizeof (bmerge.groupof[0]));
	bmerge.exact = (uint32_t *) R_PlanRoom (bmerge.exact, &bmerge.maxexact, b->count, sizeof (bmerge.exact[0]));
	R_MergeStamps ();

	// each call's place: in its group (one instance, a command that no call of the batch has taken), or alone
	for (i = 0; i < b->count; i++)
	{
		const int		call = b->first + i, cmd = bplan.places[call].cmd;
		const bool		kept = !(bplan.remaps[call].src_call & BMODEL_VIEWCMD);
		int				vcmd = gl_bmodel_litcmd_first >= 0 && cmd >= gl_bmodel_litcmd_first ? cmd - gl_bmodel_litcmd_first : cmd; // a lit command's vertices name its texture's (C4v)
		int				most = cmd >= 0 && cmd < bmerge.numcmds ? gl_bmodel_cmdcap[cmd] : 0;

		bmerge.groupof[i] = -1;
		bmerge.exact[i] = 0;
		if (!bplan.places[call].arrays)
			continue;
		b->arrays = true;
		if (most < 0) // geomodbatch: a runtime brush's slot or group command: its vertices name its slot's
			vcmd = R_RuntimeVertexCmd (cmd);
		if (kept)
			most = cmd < gl_bmodel_cmds_count ? (int) gl_bmodel_cmds[cmd].count : 0;
		if (bplan.places[call].instances != 1 || most <= 0 || vcmd < 0 || vcmd >= bmerge.numcmds || (kept && most >= 1 << (31 - MERGE_GROUP_BITS)))
			continue;
		if (bmerge.cmdstamp[cmd] == bmerge.stamp || (kept && vcmd != cmd && bmerge.cmdstamp[vcmd] == bmerge.stamp))
			continue;
		if (bmerge.numitems + numitems >= 65535 || bmerge.numdraws + numgroups >= 1 << MERGE_GROUP_BITS) // (a dispatch's groups; an item's bits)
			continue;
		g = R_MergeGroup (&numgroups, &bplan.calls[call]);
		if (vcmd != cmd && (kept || bmerge.cmdstamp[vcmd] != bmerge.stamp)) // (a lit command's texture: the same call's numbers)
			bmerge.cmdcall[vcmd] = (uint32_t) call;
		bmerge.cmdstamp[cmd] = bmerge.stamp;
		bmerge.cmdcall[cmd] = (uint32_t) call;
		if (kept) // (a group's copy: its slot's command is taken too, its piece's own call then alone)
			bmerge.cmdstamp[vcmd] = bmerge.stamp;
		top = q_max (top, vcmd + 1);
		bmerge.groupof[i] = g;
		bmerge.exact[i] = kept ? (uint32_t) most : 0;
		bmerge.groups[g].count++;
		bmerge.groups[g].capacity += (uint32_t) most;
		numitems++;
	}

	// the runs that are drawn a call at a time, of arrays or not
	b->firstrun = bplan.numruns;
	for (i = 0; i < b->count; i++)
	{
		const bool arrays = bplan.places[b->first + i].arrays;
		if (bmerge.groupof[i] >= 0)
		{
			run = -1;
			continue;
		}
		if (run < 0 || bplan.runs[run].arrays != arrays)
		{
			bplan.runs = (bmodel_run_t *) R_PlanRoom (bplan.runs, &bplan.maxruns, bplan.numruns + 1, sizeof (bplan.runs[0]));
			run = bplan.numruns++;
			bplan.runs[run].first = b->first + i;
			bplan.runs[run].count = 0;
			bplan.runs[run].arrays = arrays;
		}
		bplan.runs[run].count++;
	}
	b->numruns = bplan.numruns - b->firstrun;
	b->firstmerge = bmerge.numdraws;
	b->nummerges = numgroups;
	b->mergeditems = numitems;
	if (!numitems)
		return;

	bmerge.items = (bmodel_merge_item_t *) R_PlanRoom (bmerge.items, &bmerge.maxitems, bmerge.numitems + numitems, sizeof (bmerge.items[0]));
	for (g = 0; g < numgroups; g++)
	{
		bmodel_merge_group_t *group = &bmerge.groups[g];
		group->number = bmerge.numdraws++;
		group->firstitem = bmerge.numitems;
		group->base = bmerge.indices;
		bmerge.numitems += group->count;
		bmerge.indices += group->capacity;
	}
	// a group's culled commands first (their places are summed on the GPU, by a loop over them alone), then the kept ones at
	// places known here
	for (k = 0; k < 2; k++)
		for (i = 0; i < b->count; i++)
		{
			const uint32_t			exact = bmerge.exact[i];
			bmodel_merge_group_t	*group;
			bmodel_merge_item_t		*item;
			if (bmerge.groupof[i] < 0 || (exact != 0) != (k == 1))
				continue;
			group = &bmerge.groups[bmerge.groupof[i]];
			item = &bmerge.items[group->firstitem + group->items++];
			item->cmd = exact ? bplan.remaps[b->first + i].src_call | MERGE_EXACT : bplan.remaps[b->first + i].src_call & ~BMODEL_VIEWCMD;
			item->groupfirst = (uint32_t) group->firstitem;
			item->base = group->base + group->exact;
			item->group = (uint32_t) group->number | exact << MERGE_GROUP_BITS | (group->items == group->count ? MERGE_LAST : 0);
			group->exact += exact;
		}
	b->cmdcall = qvk_upload (bmerge.cmdcall, (uint32_t) (top * sizeof (bmerge.cmdcall[0]))); // (up to the highest that a vertex names)
}

static void R_PlanMerges (void)
{
	int i;
	bmerge.numitems = bmerge.numdraws = 0;
	bmerge.indices = 0;
	bplan.numruns = 0;
	if (!bplan.inarrays)
		return;
	for (i = 0; i < bplan.numbatches; i++)
	{
		bmodel_batch_t			*b = &bplan.batches[i];
		const bmodel_batch_t	*before = i ? b - 1 : NULL;
		if (b->list != BL_OPAQUE)
			continue;
		if (before && before->list == BL_OPAQUE && before->first == b->first && before->count == b->count) // the relief, far: the near one's calls (R_PlanSolid)
		{
			b->arrays = before->arrays;
			b->firstrun = before->firstrun, b->numruns = before->numruns;
			b->firstmerge = before->firstmerge, b->nummerges = before->nummerges, b->mergeditems = before->mergeditems;
			b->cmdcall = before->cmdcall;
			continue;
		}
		R_PlanMerge (b);
	}
}

// Behind the view's cull, whose commands and indices it reads.
static void R_DispatchMerges (qvk_cmd *c)
{
	const qvk_block_world_arrays_merge block = {.IndexBase = 0}; // (the draws' index buffer begins with the merges')
	if (!bmerge.numitems)
		return;
	bmerge.indexbuf = qvk_gpu_space (bmerge.indices * (uint32_t) sizeof (uint32_t));
	bmerge.cmdbuf = qvk_gpu_space ((uint32_t) (bmerge.numdraws * sizeof (bmodel_draw_indirect_t)));
	{
		const qvk_bind bufs[] = {
			{4, bplan.viewcmds},
			{5, qvk_all (gl_bmodel_indirect_buffer)},
			{6, bmerge.cmdbuf},
			{7, qvk_upload (bmerge.items, (uint32_t) (bmerge.numitems * sizeof (bmerge.items[0])))},
			{8, {gl_bmodel_ibo, 0, bplan.indexbytes}},
			{9, bmerge.indexbuf},
		};
		qvk_dispatch (c, &(qvk_dispatch_desc) {.program = QVK_WORLD_ARRAYS_MERGE, .block = &block, .blocksize = sizeof (block), .storage = bufs, .numstorage = countof (bufs),
											   .x = (uint32_t) bmerge.numitems, .y = 1, .z = 1});
	}
}

// `d`: the batch's draw as it would be without arrays, `block` its block.
static void R_DrawBatchArrays (qvk_cmd *c, const bmodel_batch_t *b, const qvk_draw_desc *d, qvk_block_sky_cubemap *block)
{
	const uint32_t	stride = sizeof (bmodel_draw_indirect_t);
	const qvk_bind	bufs[] = {{1, bplan.callbuf}, {2, bplan.instancebuf}, {5, qvk_all (gl_bmodel_vertcmd_buffer)}, {6, b->cmdcall}};
	qvk_state		twin = *d->state;
	int				i, alone = 0, bound = 0;

	COMPILE_TIME_ASSERT (twin_next, QVK_WORLD_AT (0, 0, 0, 1) == QVK_WORLD_AT (0, 0, 0, 0) + 1 && QVK_WORLD_DEPTH_AT (1) == QVK_WORLD_DEPTH_AT (0) + 1);
	twin.program++; // (WORLD_ARRAYS is its last axis)
	if (b->nummerges)
	{
		qvk_draw_desc merged = *d;
		block->FirstCall = -1;
		merged.state = &twin;
		merged.storage = bufs;
		merged.numstorage = countof (bufs);
		merged.indices = bmerge.indexbuf;
		merged.indirect = (qvk_range) {bmerge.cmdbuf.buf, bmerge.cmdbuf.ofs + (uint32_t) b->firstmerge * stride, (uint32_t) b->nummerges * stride};
		merged.numindirect = (uint32_t) b->nummerges;
		qvk_draw (c, &merged);
	}
	for (i = b->firstrun; i < b->firstrun + b->numruns; i++)
	{
		const bmodel_run_t	*r = &bplan.runs[i];
		qvk_draw_desc		run = *d;
		block->FirstCall = r->first;
		if (r->arrays)
		{
			run.state = &twin;
			run.storage = bufs;
			run.numstorage = countof (bufs);
			alone += r->count;
		}
		else
			bound += r->count;
		run.indirect = (qvk_range) {bplan.cmdbuf.buf, bplan.cmdbuf.ofs + (uint32_t) r->first * stride, (uint32_t) r->count * stride};
		run.numindirect = (uint32_t) r->count;
		qvk_draw (c, &run);
	}
	VR_WorldArraysCount (b->nummerges, b->mergeditems, alone, bound);
}
