// QVR: the world's textures in arrays: the merges, pre-merges and arrays' draws (vr/vr_worldarrays.cpp); qfov3's one pass.
// Moved as it was out of r_world.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
R_MergeBModelCallsArrays, R_DrawBModelCallsArrays -- QVR

The flush's calls whose textures are in arrays (vr/vr_worldarrays.cpp; any call for a program reading no texture: the
depth pre-pass), drawn with the program's array twin: each set's calls of one instance as one draw (a group: their
gathered indices one after another, world_arrays_merge_compute_shader; each vertex's call from its command through
CmdCall), the rest of its calls (instanced, or a command already taken) alone with their layer. The calls' order
changes from texture to texture, never within one (the same as the bound path's within a texture). `bound`: the calls
drawn before on the bound path (the report). The merge is dispatched beside the gather (R_FlushBModelCalls), under
its barrier: no compute pass of its own between the draws (on a tiler each one may end the render pass).
=============
*/
typedef struct { int numgroups, numitems; GLuint capacity, idxbuf, grpbuf; size_t idxofs, grpofs; } bmodel_merge_t;
static int bmodel_cmd_top; // seat-shared: the renderer's, remade by each merge: the last merge's highest vertex command + 1: CmdCall's entries a merged draw reads
static bmodel_merge_t bmodel_merge; // R_MergeBModelCallsArrays' groups, for R_DrawBModelCallsArrays
// geomodbatch: a merged call's indices when its command is a runtime brush's (known here: 0 for the others, whose
// count is the cull's), and each group's runtime indices placed so far
static GLuint bmodel_call_exact[MAX_BMODEL_DRAWS]; // seat-shared: a flush's scratch (one GL context draws every seat)
static GLuint bmodel_group_exact[MAX_BMODEL_DRAWS]; // seat-shared: the same
// geomodbatch: an item's fields (world_arrays_merge_compute_shader): x its command (+ QVR_MERGE_EXACT: a runtime
// brush's, its count known when planned), w its group (QVR_MERGE_GROUP_BITS), that count above them, its last's flag
#define QVR_MERGE_EXACT			0x80000000u
#define QVR_MERGE_GROUP_BITS	12
SDL_COMPILE_TIME_ASSERT (bmodel_merge_groups, MAX_BMODEL_DRAWS <= (1 << QVR_MERGE_GROUP_BITS));
SDL_COMPILE_TIME_ASSERT (bmodel_merge_exact, QVR_BRUSH_SLOT_INDEXES < (1 << (31 - QVR_MERGE_GROUP_BITS)));

// The merge of `items` (numgroups groups, capacity indices) into idxbuf at idxofs and the groups' draws into grpbuf at grpofs.
static void R_DispatchBModelMerge (const bmodel_merge_item_t *items, int numitems, int numgroups, GLuint capacity,
	GLuint idxbuf, size_t idxofs, GLuint grpbuf, size_t grpofs)
{
	GLuint	buf;
	GLbyte	*ofs;

	GL_UseProgram (GL_WorldArraysMergeProgram ());
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 5, gl_bmodel_indirect_buffer.id, 0, gl_bmodel_indirect_buffer_size);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 6, grpbuf, grpofs, sizeof (bmodel_draw_indirect_t) * numgroups);
	GL_Upload (GL_SHADER_STORAGE_BUFFER, items, sizeof (items[0]) * numitems, &buf, &ofs);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 7, buf, (GLintptr)ofs, sizeof (items[0]) * numitems);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 8, gl_bmodel_ibo.id, 0, gl_bmodel_ibo_size);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 9, idxbuf, idxofs, sizeof (GLuint) * q_max (capacity, 1u));
	GL_Uniform1iFunc (0, (GLint) (idxofs / sizeof (GLuint)));
	GL_DispatchComputeFunc (numitems, 1, 1);
}

// QVR: dispatch: the merge dispatched now (else only planned: qfov3, R_UsePreMergedBModelCalls)
static qboolean R_MergeBModelCallsArrays (qboolean depthonly, qboolean dispatch)
{
	int			i, g, k, cap, numgroups = 0, numitems = 0;
	GLuint		capacity = 0;
	GLuint		idxbuf = 0, grpbuf = 0;
	size_t		idxofs = 0, grpofs = 0;
	int			*groupfirst = bmodel_group_first, *groupcount = bmodel_group_count;
	GLuint		*groupbase = bmodel_group_base;
	qboolean	*merged = bmodel_call_merged;

	if (bmodel_cmd_count != gl_bmodel_numcmds) // the map's commands
	{
		VR_HeapFree (bmodel_cmd_call);
		VR_HeapFree (bmodel_cmd_stamp);
		bmodel_cmd_count = gl_bmodel_numcmds;
		bmodel_cmd_call = (GLuint *) VR_HeapCalloc (q_max (bmodel_cmd_count, 1), sizeof (bmodel_cmd_call[0]));
		bmodel_cmd_stamp = (unsigned *) VR_HeapCalloc (q_max (bmodel_cmd_count, 1), sizeof (bmodel_cmd_stamp[0]));
		if (!bmodel_cmd_call || !bmodel_cmd_stamp)
			Sys_Error ("R_DrawBModelCallsArrays: out of memory (%d commands)", bmodel_cmd_count);
	}
	bmodel_cmd_top = 0;
	if (++bmodel_flush_stamp == 0)
	{
		memset (bmodel_cmd_stamp, 0, sizeof (bmodel_cmd_stamp[0]) * q_max (bmodel_cmd_count, 1));
		bmodel_flush_stamp = 1;
	}

	// the groups (a set each, one for a program reading no texture), in the order their first calls came; each call's
	// place: merged (one instance, its command's first call here, a map's command) or alone
	for (i = 0; i < num_bmodel_calls; i++)
	{
		int key = depthonly ? 0 : bmodel_calls.bound.set[i], cmd = bmodel_calls.bound.cmd[i];
		int vcmd = gl_bmodel_litcmd_first >= 0 && cmd >= gl_bmodel_litcmd_first ? cmd - gl_bmodel_litcmd_first : cmd; // QVR: a lit command's vertices are its texture's (C4v)
		bmodel_group_of[i] = -1;
		merged[i] = false;
		if (!depthonly && key < 0)
			continue;
		if (bmodel_seg_first >= 0 && i >= bmodel_seg_first) // QVR: the second program's calls in groups of their own (C4v)
			key |= 0x40000000;
		for (g = 0; g < numgroups; g++)
			if (bmodel_group_key[g] == key)
				break;
		if (g == numgroups)
		{
			bmodel_group_key[numgroups] = key;
			groupcount[numgroups] = 0;
			groupbase[numgroups] = 0;
			numgroups++;
		}
		bmodel_group_of[i] = g;
		bmodel_call_exact[i] = 0;
		cap = cmd >= 0 && cmd < bmodel_cmd_count ? gl_bmodel_cmdcap[cmd] : 0;
		if (cap < 0) // geomodbatch: a runtime brush's slot or group command: its count the copy's, its vertices' command its slot's
		{
			vcmd = R_RuntimeVertexCmd (cmd);
			cap = vcmd >= 0 && vcmd < bmodel_cmd_count ? (int) gl_bmodel_cmds[cmd].count : 0;
			bmodel_call_exact[i] = (GLuint) cap;
		}
		if (bmodel_calls.bound.numinst[i] == 1 && cap > 0 && bmodel_cmd_stamp[cmd] != bmodel_flush_stamp &&
			(!bmodel_call_exact[i] || vcmd == cmd || bmodel_cmd_stamp[vcmd] != bmodel_flush_stamp))
		{
			bmodel_cmd_stamp[cmd] = bmodel_flush_stamp;
			bmodel_cmd_call[cmd] = (GLuint) i;
			if (vcmd != cmd && bmodel_cmd_stamp[vcmd] != bmodel_flush_stamp) // QVR: CmdCall reads the texture's command: its call the same as this one (C4v)
				bmodel_cmd_call[vcmd] = (GLuint) i;
			if (bmodel_call_exact[i]) // (a group's copy: its slot's command taken too, its piece's own call then alone)
				bmodel_cmd_stamp[vcmd] = bmodel_flush_stamp;
			bmodel_cmd_top = q_max (bmodel_cmd_top, vcmd + 1);
			merged[i] = true;
			groupcount[g]++;
			groupbase[g] += (GLuint) cap; // (its capacity, for now)
		}
	}
	for (g = 0, k = 0; g < numgroups; g++) // each group's first item and indices' start
	{
		GLuint gcap = groupbase[g];
		groupfirst[g] = k;
		groupbase[g] = capacity;
		capacity += gcap;
		k += groupcount[g];
		groupcount[g] = 0;
		bmodel_group_exact[g] = 0;
	}
	// geomodbatch: each group's items, the culled commands' first (the merge's offsets: theirs summed on the GPU, a
	// loop over them only), then the runtime brushes' at offsets known here past them; the calls' order changes from
	// command to command only, as the merge's draw before its group's calls alone always did
	for (k = 0; k < 2; k++)
		for (i = 0; i < num_bmodel_calls; i++)
		{
			bmodel_merge_item_t *item;
			const GLuint exact = bmodel_call_exact[i];
			if (!merged[i] || (exact != 0) != (k == 1))
				continue;
			g = bmodel_group_of[i];
			item = &bmodel_merge_items[groupfirst[g] + groupcount[g]++];
			item->cmd = (GLuint) bmodel_calls.bound.cmd[i] | (exact ? QVR_MERGE_EXACT : 0u);
			item->groupfirst = (GLuint) groupfirst[g];
			item->base = groupbase[g] + bmodel_group_exact[g];
			item->group = (GLuint) g | (exact << QVR_MERGE_GROUP_BITS);
			bmodel_group_exact[g] += exact;
			numitems++;
		}
	for (g = 0; g < numgroups; g++) // its last item writes its draw
		if (groupcount[g] > 0)
			bmodel_merge_items[groupfirst[g] + groupcount[g] - 1].group |= 0x80000000u;

	if (numitems > 0 && dispatch)
	{
		GL_ReserveDeviceMemory (GL_ELEMENT_ARRAY_BUFFER, sizeof (GLuint) * q_max (capacity, 1u), &idxbuf, &idxofs);
		GL_ReserveDeviceMemory (GL_DRAW_INDIRECT_BUFFER, sizeof (bmodel_draw_indirect_t) * numgroups, &grpbuf, &grpofs);
		R_DispatchBModelMerge (bmodel_merge_items, numitems, numgroups, capacity, idxbuf, idxofs, grpbuf, grpofs); // (the barrier: the gather's, R_FlushBModelCalls)
	}
	bmodel_merge.numgroups = numgroups;
	bmodel_merge.numitems = numitems;
	bmodel_merge.capacity = capacity;
	bmodel_merge.idxbuf = idxbuf;
	bmodel_merge.idxofs = idxofs;
	bmodel_merge.grpbuf = grpbuf;
	bmodel_merge.grpofs = grpofs;
	return numitems > 0;
}

/*
=============
R_PreMergeBModelCalls -- QVR

qfov3: the arrays' merges without a compute between an eye's draws. Each flush's plan (its merge items)
is kept per scene of the frame (the eyes, in their order) and flush; at the next frame's same scene, before its clear
(R_RenderScene), every kept plan is dispatched into buffers of its own with this frame's cull. A flush whose plan is the
one dispatched for it draws its groups from them; any other (a new plan: a texture's set, a split changed) draws its calls
alone this frame, its plan dispatched from the next. The world's plans are the same frame after frame.
=============
*/
#define QVR_PREMERGE_SCENES		4
#define QVR_PREMERGE_FLUSHES	24
typedef struct
{
	bmodel_merge_item_t	*items;		// the plan (heap), itemcap of room
	int					itemcap, numitems, numgroups;
	GLuint				capacity;
	int					serial;		// gl_bmodel_buildserial at the plan (another map: never dispatched)
	GLuint				idxbuf, grpbuf;	// its own buffers, idxsize and grpsize bytes
	size_t				idxsize, grpsize;
	qboolean			ready;		// dispatched for this frame's scene
} bmodel_premerge_t;
static bmodel_premerge_t	bmodel_premerge[QVR_PREMERGE_SCENES][QVR_PREMERGE_FLUSHES];
static int					bmodel_premerge_scene = -1;	// this scene's (-1: none, past the last)
static int					bmodel_premerge_flush;		// this scene's next flush
static int					bmodel_premerge_frame = -1;	// host_framecount of the scenes counted
static int					bmodel_premerge_count;		// the scenes in this frame so far

static void R_PremergeBuffer (GLuint *buf, size_t *size, size_t need, GLenum target, const char *name)
{
	if (*buf && *size >= need)
		return;
	if (*buf)
		GL_DeleteBuffer (*buf);
	*size = need + need / 2;
	*buf = GL_CreateBuffer (target, GL_DYNAMIC_DRAW, name, *size, NULL);
}

void R_PreMergeBModelCalls (void)
{
	int k, dispatched = 0;

	if (bmodel_premerge_frame != host_framecount)
	{
		bmodel_premerge_frame = host_framecount;
		bmodel_premerge_count = 0;
	}
	bmodel_premerge_scene = bmodel_premerge_count < QVR_PREMERGE_SCENES ? bmodel_premerge_count : -1;
	bmodel_premerge_count++;
	bmodel_premerge_flush = 0;
	if (bmodel_premerge_scene < 0)
		return;
	for (k = 0; k < QVR_PREMERGE_FLUSHES; k++)
	{
		bmodel_premerge_t *p = &bmodel_premerge[bmodel_premerge_scene][k];
		if (p->ready) // dispatched for this scene last frame and not drawn from (its flush gone: single-pass stereo's eyes
			p->numitems = 0; // draw no world): not dispatched again until a flush plans it anew (questopt6f)
		p->ready = false;
		if (p->numitems <= 0 || p->serial != gl_bmodel_buildserial || gl_bindless_able || !VR_GLOnePass () ||
			!gl_bmodel_indirect_buffer.id || !GL_WorldArraysMergeProgram ())
			continue;
		if (!dispatched)
			GL_BeginGroup ("cs: arrays merges (before the clear)");
		R_PremergeBuffer (&p->idxbuf, &p->idxsize, sizeof (GLuint) * q_max (p->capacity, 1u), GL_ELEMENT_ARRAY_BUFFER, "arrays merge indices");
		R_PremergeBuffer (&p->grpbuf, &p->grpsize, sizeof (bmodel_draw_indirect_t) * p->numgroups, GL_DRAW_INDIRECT_BUFFER, "arrays merge draws");
		R_DispatchBModelMerge (p->items, p->numitems, p->numgroups, p->capacity, p->idxbuf, 0, p->grpbuf, 0);
		p->ready = true;
		dispatched++;
	}
	if (dispatched)
	{
		GL_MemoryBarrierFunc (GL_COMMAND_BARRIER_BIT | GL_ELEMENT_ARRAY_BARRIER_BIT);
		GL_EndGroup ();
	}
}

// The flush's plan (R_MergeBModelCallsArrays, not dispatched) drawn from its scene's dispatch when it is the same plan,
// else alone; kept for the next frame's dispatch either way.
static void R_UsePreMergedBModelCalls (void)
{
	int i, g;
	bmodel_premerge_t *p = NULL;
	qboolean same = false;

	if (bmodel_premerge_scene >= 0 && bmodel_premerge_flush < QVR_PREMERGE_FLUSHES)
		p = &bmodel_premerge[bmodel_premerge_scene][bmodel_premerge_flush++];
	if (p)
	{
		same = p->ready && p->serial == gl_bmodel_buildserial && p->numitems == bmodel_merge.numitems &&
			p->numgroups == bmodel_merge.numgroups && p->capacity == bmodel_merge.capacity &&
			!memcmp (p->items, bmodel_merge_items, sizeof (bmodel_merge_items[0]) * bmodel_merge.numitems);
		p->ready = false; // (used once)
		if (!same)
		{
			if (p->itemcap < bmodel_merge.numitems)
			{
				VR_HeapFree (p->items);
				p->itemcap = bmodel_merge.numitems + 64;
				p->items = (bmodel_merge_item_t *) VR_HeapCalloc (p->itemcap, sizeof (p->items[0]));
				if (!p->items)
					p->itemcap = 0;
			}
			p->numitems = p->items ? bmodel_merge.numitems : 0;
			if (p->numitems)
				memcpy (p->items, bmodel_merge_items, sizeof (bmodel_merge_items[0]) * p->numitems);
			p->numgroups = bmodel_merge.numgroups;
			p->capacity = bmodel_merge.capacity;
			p->serial = gl_bmodel_buildserial;
		}
	}
	if (same)
	{
		bmodel_merge.idxbuf = p->idxbuf;
		bmodel_merge.idxofs = 0;
		bmodel_merge.grpbuf = p->grpbuf;
		bmodel_merge.grpofs = 0;
		return;
	}
	for (i = 0; i < num_bmodel_calls; i++) // not this frame: every call alone
		bmodel_call_merged[i] = false;
	for (g = 0; g < bmodel_merge.numgroups; g++)
		bmodel_group_count[g] = 0;
	bmodel_merge.numitems = 0;
}

static void R_DrawBModelCallsArrays (GLuint twin, GLuint twin2, qboolean depthonly, GLuint cmdbuf, size_t cmdofs, int bound) // QVR: twin2: the second program's (C4v; 0 none)
{
	int			i, g, alone = 0, many = 0;
	int			numgroups = bmodel_merge.numgroups;
	GLuint		buf;
	GLbyte		*ofs;
	int			*groupcount = bmodel_group_count;
	qboolean	*merged = bmodel_call_merged;

	GL_UseProgram (twin);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 5, gl_bmodel_vertcmd_buffer.id, 0, gl_bmodel_vbo_size / sizeof (glvert_t) * sizeof (GLuint));
	GL_Upload (GL_SHADER_STORAGE_BUFFER, bmodel_cmd_call, sizeof (bmodel_cmd_call[0]) * q_max (bmodel_cmd_top, 1), &buf, &ofs); // (up to bmodel_cmd_top: the slots' and groups' reserve past it is 96 KB at 1024 slots, 0.04 ms a frame on the Quest)
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 6, buf, (GLintptr)ofs, sizeof (bmodel_cmd_call[0]) * q_max (bmodel_cmd_top, 1));
	for (g = 0; g < numgroups; g++)
	{
		if (twin2) // QVR: the group's program (C4v)
			GL_UseProgram ((bmodel_group_key[g] & 0x40000000) ? twin2 : twin);
		if (!depthonly)
			VR_WorldArraysBind (bmodel_group_key[g] & ~0x40000000);
		if (groupcount[g] > 0)
		{
			GL_Uniform1iFunc (0, -1);
			GL_BindBuffer (GL_ELEMENT_ARRAY_BUFFER, bmodel_merge.idxbuf);
			GL_BindBuffer (GL_DRAW_INDIRECT_BUFFER, bmodel_merge.grpbuf);
			VR_GLProbeState ("a world arrays group"); // QVR: vr_gl_probe (Debug > Profiling and Memory)
			GL_DrawElementsIndirectFunc (GL_TRIANGLES, GL_UNSIGNED_INT, (const byte *)(bmodel_merge.grpofs + g * sizeof (bmodel_draw_indirect_t)));
			many++;
		}
		GL_BindBuffer (GL_ELEMENT_ARRAY_BUFFER, gl_bmodel_ibo.id);
		GL_BindBuffer (GL_DRAW_INDIRECT_BUFFER, cmdbuf);
		for (i = 0; i < num_bmodel_calls; i++)
		{
			if (bmodel_group_of[i] != g || merged[i])
				continue;
			GL_Uniform1iFunc (0, i);
			if (!cmdbuf) // QVR: without the gather (qfov3): each call's own command
			{
				GL_BindBuffer (GL_DRAW_INDIRECT_BUFFER, bmodel_call_cmdbuf[i]);
				GL_DrawElementsIndirectFunc (GL_TRIANGLES, GL_UNSIGNED_INT, (const byte *)bmodel_call_cmdofs[i]);
			}
			else
				GL_DrawElementsIndirectFunc (GL_TRIANGLES, GL_UNSIGNED_INT, (const byte *)(cmdofs + i * sizeof (bmodel_draw_indirect_t)));
			alone++;
		}
	}
	VR_WorldArraysCount (many, bmodel_merge.numitems, alone, bound);
}


/*
=============
R_BModelCallsOnePass -- QVR

qfov3 (the bound path under OpenGL ES): the flush's calls drawn without the gather, so that no compute
runs between an eye's draws (on a tiler each dispatch ends the render pass: the passes after it reload the colours and
depths, and the runtime's foveation scales only a pass that starts cleared). On ES the gather only copies a command
(its instances' count; baseInstance must be 0): a call of one instance is drawn from the cull's command itself, a call of
more from a command made here from the brush model's own (gl_bmodel_cmds: those the cull never changes). False (the
gather then): a call of more instances on a command the cull fills (the world drawn twice through a teleporter's gate).
=============
*/
static qboolean R_BModelCallsOnePass (void)
{
	int		i, n = 0;
	const int	culledcmds = R_CulledCommands (); // (the world's and the still brush models': quest90)
	GLuint	buf = 0;
	GLbyte	*ofs = NULL;

	bmodel_onepass_why = 0;
	if (gl_bindless_able || !VR_GLOnePass ())
		return false;
	for (i = 0; i < num_bmodel_calls; i++)
	{
		int cmd = bmodel_calls.bound.cmd[i];
		qboolean culled = cmd < culledcmds || (gl_bmodel_litcmd_first >= 0 && cmd >= gl_bmodel_litcmd_first &&
			cmd < gl_bmodel_litcmd_first + gl_bmodel_litcmd_count);
		if (bmodel_calls.bound.numinst[i] == 1)
			continue;
		if (culled || cmd < 0 || cmd >= gl_bmodel_cmds_count)
		{
			bmodel_onepass_why = culled ? 1 : 2; // (questnight: vr_world_texarrays_report counts each)
			return false;
		}
		bmodel_onepass_cmds[n] = gl_bmodel_cmds[cmd];
		bmodel_onepass_cmds[n].instanceCount = bmodel_onepass_cmds[n].count ? (GLuint) bmodel_calls.bound.numinst[i] : 0u;
		bmodel_onepass_cmds[n].baseInstance = 0;
		n++;
	}
	if (n > 0)
		GL_Upload (GL_DRAW_INDIRECT_BUFFER, bmodel_onepass_cmds, sizeof (bmodel_onepass_cmds[0]) * n, &buf, &ofs);
	for (i = 0, n = 0; i < num_bmodel_calls; i++)
	{
		if (bmodel_calls.bound.numinst[i] == 1)
		{
			bmodel_call_cmdbuf[i] = gl_bmodel_indirect_buffer.id;
			bmodel_call_cmdofs[i] = (size_t) bmodel_calls.bound.cmd[i] * sizeof (bmodel_draw_indirect_t);
		}
		else
		{
			bmodel_call_cmdbuf[i] = buf;
			bmodel_call_cmdofs[i] = (size_t) ofs + n++ * sizeof (bmodel_draw_indirect_t);
		}
	}
	return true;
}
