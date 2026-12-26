// QVR: the runtime brushes' slots, upload and lightmaps (vr/vr_brushes.cpp).
// Moved as it was out of r_brush.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
===============
R_RuntimeBrushReserve, R_RuntimeBrushUpload, R_RuntimeBrushLightmap -- QVR

The runtime brushes' slots (vr/vr_brushes.cpp; vr_api_render.h): written when a brush is made, changed or removed.
===============
*/
int R_RuntimeBrushSlotsFor (int wanted)
{
	if (brush_reserve_room > 0) // (geomodcap: the lightmap's height, its row of blocks set at the map's load)
		wanted = q_min (wanted, brush_reserve_room);
	return q_max (0, q_min (wanted, QVR_BRUSH_MAX_SLOTS));
}

const qvr_brush_reserve_t *R_RuntimeBrushReserve (void)
{
	return &brush_reserve;
}

// QVR (brushgrow): the shaders' scale of the vertices' lightmap v (the frame data's LightmapScale.y): their divisor
// over the texture's height now (1 until a growth in place makes the texture taller)
float R_LightmapVScale (void)
{
	return lightmap_vheight > 0 && lightmap_height > 0 ? (float) lightmap_vheight / (float) lightmap_height : 1.f;
}

// Nothing is left for the frame: a piece is written where it is made or changed (R_RuntimeBrushUpload, R_LightPart), before any view.
void VR_RuntimeBrushes_Frame (const r_view_t *views, int count)
{
	(void) views, (void) count;
}

// A page's part from its copy, before this frame's passes; the frames in flight have read the old texels by then. In a frame that
// made the page taller its old rows arrive by a copy of their own, behind the frame's uploads (TexMgr_GrowLightmap), and would cover
// what an upload wrote there: such a part goes in behind that copy.
static void R_LightPageWrite (gltexture_t *page, const unsigned *data, qvk_rect r)
{
	const qvk_image_desc	desc = {.name = "lightmap part", .format = QVK_RGBA8, .width = r.w, .height = r.h};
	const qvk_rect			whole = {0, 0, r.w, r.h};
	const unsigned			*texels = data + (size_t) r.y * lightmap_width + r.x;
	const int				rowbytes = lightmap_width * (int) sizeof (unsigned);
	qvk_image				part;

	if (lightmap_grownframe != qvk_frame_number ())
	{
		qvk_image_write (page->image, 0, 0, r, texels, rowbytes);
		return;
	}
	lightparts.grown++;
	part = qvk_image_create (&desc);
	qvk_image_write (part, 0, 0, whole, texels, rowbytes);
	qvk_copy (qvk_stream_cmd (QVK_BEFORE), page->image, 0, 0, r.x, r.y, part, 0, 0, whole);
	qvk_image_destroy (&part);
}

// A crater's light fades in by a hundred small parts a frame, most of them side by side, and to write one costs the CPU as much as some
// kilobytes more in another. So whoever writes many holds them: parts are joined where the rectangle round two has little else in it,
// and written at the release. The pages' copies have the last texels of all of them.
static void R_LightPartsWrite (int lux)
{
	int i;

	for (i = 0; i < lightparts.page[lux].count; i++)
		R_LightPageWrite (lux ? lux_texture : lightmap_texture, lux ? lux_data : lightmap_data, lightparts.page[lux].r[i]);
	lightparts.page[lux].count = 0;
}

static void R_LightPart (int lux, qvk_rect r)
{
	int i;

	for (i = 0; i < lightparts.page[lux].count; i++)
	{
		const qvk_rect	*o = &lightparts.page[lux].r[i];
		const int		x = q_min (r.x, o->x), y = q_min (r.y, o->y);
		const int		w = q_max (r.x + r.w, o->x + o->w) - x, h = q_max (r.y + r.h, o->y + o->h) - y;

		if (w * h > r.w * r.h + o->w * o->h + LIGHTPART_WASTE)
			continue;
		r = (qvk_rect) {x, y, w, h};
		lightparts.page[lux].r[i] = lightparts.page[lux].r[--lightparts.page[lux].count];
		i = -1; // (the larger one may reach others)
	}
	lightparts.page[lux].r[lightparts.page[lux].count++] = r;
	if (!lightparts.held || lightparts.page[lux].count == (int) countof (lightparts.page[lux].r))
		R_LightPartsWrite (lux);
}

void R_LightPagesHold (void)
{
	lightparts.held++;
}

void R_LightPagesRelease (void)
{
	if (--lightparts.held)
		return;
	R_LightPartsWrite (0);
	R_LightPartsWrite (1);
}

/*
===============
R_RuntimeBrushGrow -- QVR (brushgrow)

The reserve grown to VR_RuntimeBrushSlots's slots where it is: what a rebuild makes (R_RuntimeBrushRebuild below),
without making the world's part again. The new slots' lightmap rectangles taken after the old ones (AllocBlock goes on
where the load's packing stopped: the same places a rebuild gives them), the texture made taller only if they need
more rows (TexMgr_GrowLightmap: the old rows copied on the GPU, the new ones uploaded; the world's vertices keep their
lightmap coordinates, divided by lightmap_vheight: R_LightmapVScale); the brush buffers made larger with the world's
vertices, indices, commands and vertex commands copied on the GPU with the old slots' (their brushes and floods as
written: not written again), the new slots' and the groups' commands empty (the groups written again after:
VR_RuntimeBrushGroupsMoved), the world's lit commands (C4v) moved past them. The world's surface and
mark buffers, the texture arrays (vr_worldarrays.cpp) and the lit leaves stay. false: not here (no reserve yet, the
row of blocks would widen, no GPU copy): the caller rebuilds.
===============
*/
static qboolean R_RuntimeBrushGrow (void)
{
	const double	t0 = Sys_DoubleTime ();
	double			t1, t2, t3;
	const int		had = brush_reserve.slots;
	const int		want = R_RuntimeBrushSlotsFor (VR_RuntimeBrushSlots ());
	const int		xblocks = lightmap_width / LMBLOCK_WIDTH;
	const int		oldcount = lightmap_count, oldh = lightmap_height;
	const int		firstcmd = brush_reserve.firstcmd, firstindex = brush_reserve.firstindex, firstvert = brush_reserve.firstvert;
	const int		oldnumtex = firstcmd + had * QVR_BRUSH_SLOT_CMDS * 3 + gl_bmodel_litcmd_count;
	const int		numtex = firstcmd + want * QVR_BRUSH_SLOT_CMDS * 3 + gl_bmodel_litcmd_count;
	const int		slotsend = firstcmd + want * QVR_BRUSH_SLOT_CMDS * 3; // (the slots' and groups' commands end)
	const int		keepcmd = firstcmd + had * QVR_BRUSH_SLOT_CMDS; // (the world's and the old slots' commands kept)
	bmodel_draw_indirect_t *tail;
	int				i, s, x, y, yblocks, newh, litsum = 0, numindexes, numverts;

	for (i = 0; i < gl_bmodel_litcmd_count && gl_bmodel_litcmd_cap; i++)
		litsum += gl_bmodel_litcmd_cap[i];
	// (the lit commands' room past the slots: the world's indices again, every surface's: GL_BuildBModelMarkBuffers)
	numindexes = (int) (gl_bmodel_ibo_size / sizeof (uint32_t)) + (want - had) * QVR_BRUSH_SLOT_INDEXES;
	numverts = firstvert + want * QVR_BRUSH_SLOT_VERTS;
	// (the layout GL_BuildBModelMarkBuffers and GL_BuildBModelVertexBuffer made, else a rebuild)
	if (want <= had || had <= 0 || xblocks <= 0 || !cl.worldmodel || !lightmap_texture || !lightmap_data ||
		!brush_reserve_lmblock || !brush_reserve_lmxy || (lux_texture && !lux_data) || !gl_bmodel_vbo.id || !gl_bmodel_ibo.id ||
		!gl_bmodel_indirect_buffer.id || (gl_bmodel_litcmd_count > 0 && !gl_bmodel_litcmd_cap) ||
		gl_bmodel_vbo_size != (size_t) (firstvert + had * QVR_BRUSH_SLOT_VERTS) * sizeof (glvert_t) ||
		gl_bmodel_ibo_size < (size_t) (firstindex + had * QVR_BRUSH_SLOT_INDEXES + litsum) * sizeof (uint32_t) ||
		gl_bmodel_indirect_buffer_size != (size_t) oldnumtex * sizeof (bmodel_draw_indirect_t) ||
		(gl_bmodel_cmds && gl_bmodel_cmds_count != oldnumtex) || (gl_bmodel_cmdcap && gl_bmodel_numcmds != oldnumtex) ||
		brush_reserve.firstgroupcmd != firstcmd + had * QVR_BRUSH_SLOT_CMDS ||
		(gl_bmodel_litcmd_count > 0 && gl_bmodel_litcmd_first != firstcmd + had * QVR_BRUSH_SLOT_CMDS * 3))
	{
		Con_DPrintf ("brushes: the reserve not grown in place (none yet, or not the load's layout): made again\n");
		return false;
	}

	// The new slots' rectangles (a rebuild repacks everything: these blocks are dropped with it if it must)
	{
		short	*lmblock = (short *) VR_HeapRealloc (brush_reserve_lmblock, (size_t) want * 3 * sizeof (short));
		int		*lmxy;
		if (!lmblock)
			Sys_Error ("R_RuntimeBrushGrow: out of memory for %d runtime brush slots", want);
		brush_reserve_lmblock = lmblock;
		lmxy = (int *) VR_HeapRealloc (brush_reserve_lmxy, (size_t) want * 2 * sizeof (int));
		if (!lmxy)
			Sys_Error ("R_RuntimeBrushGrow: out of memory for %d runtime brush slots", want);
		brush_reserve_lmxy = lmxy;
		brush_reserve.lmxy = lmxy;
	}
	for (s = had; s < want; s++)
		brush_reserve_lmblock[s * 3] = (short) AllocBlock (QVR_BRUSH_SLOT_LMW, QVR_BRUSH_SLOT_LMH,
			&brush_reserve_lmblock[s * 3 + 1], &brush_reserve_lmblock[s * 3 + 2]);
	yblocks = (lightmap_count + xblocks - 1) / xblocks;
	newh = yblocks * LMBLOCK_HEIGHT;
	if (q_max ((int) ceil (sqrt (lightmap_count)), brush_reserve_xblocks) != xblocks || newh > gl_max_texture_size ||
		newh < oldh)
	{
		brush_reserve.slots = had; // (its rectangles as they were: the rebuild makes them all again)
		Con_DPrintf ("brushes: the reserve not grown in place (the lightmap would widen or pass the most): made again\n");
		return false;
	}
	for (i = oldcount; i < lightmap_count; i++)
	{
		lightmaps[i].xofs = (i % xblocks) * LMBLOCK_WIDTH;
		lightmaps[i].yofs = (i / xblocks) * LMBLOCK_HEIGHT;
	}

	t1 = Sys_DoubleTime ();
	// The texels: the new rows as a load makes them (no surface there: black, grey in an unlit map), the new slots grey
	// (the light straight on in the lux). Within lightmap_caprows the rows are there already, never written: zero.
	if (newh > lightmap_caprows)
	{
		const size_t	texels = (size_t) lightmap_width * newh, from = (size_t) lightmap_width * lightmap_caprows;
		unsigned		*data = (unsigned *) VR_HeapRealloc (lightmap_data, texels * sizeof (unsigned));
		if (!data)
			Sys_Error ("R_RuntimeBrushGrow: out of memory on %" SDL_PRIu64 " bytes", (uint64_t) (texels * sizeof (unsigned)));
		lightmap_data = data;
		memset (lightmap_data + from, 0, (texels - from) * sizeof (unsigned));
		if (lux_data)
		{
			data = (unsigned *) VR_HeapRealloc (lux_data, texels * sizeof (unsigned));
			if (!data)
				Sys_Error ("R_RuntimeBrushGrow: out of memory on %" SDL_PRIu64 " bytes", (uint64_t) (texels * sizeof (unsigned)));
			lux_data = data;
			memset (lux_data + from, 0, (texels - from) * sizeof (unsigned));
		}
		lightmap_caprows = newh;
	}
	if (newh > oldh && !cl.worldmodel->lightdata) // (an unlit map: grey, as GL_BuildLightmaps fills it)
	{
		size_t t;
		for (t = (size_t) lightmap_width * oldh; t < (size_t) lightmap_width * newh; t++)
			lightmap_data[t] = 0xff808080u;
	}
	for (s = had; s < want; s++)
	{
		const lightmap_t *slm = &lightmaps[brush_reserve_lmblock[s * 3]];
		brush_reserve_lmxy[s * 2] = slm->xofs + brush_reserve_lmblock[s * 3 + 1];
		brush_reserve_lmxy[s * 2 + 1] = slm->yofs + brush_reserve_lmblock[s * 3 + 2];
		for (y = 0; y < QVR_BRUSH_SLOT_LMH; y++)
			for (x = 0; x < QVR_BRUSH_SLOT_LMW; x++)
			{
				const size_t at = (size_t) (brush_reserve_lmxy[s * 2 + 1] + y) * lightmap_width + brush_reserve_lmxy[s * 2] + x;
				lightmap_data[at] = 0xff808080u;
				if (lux_data)
					lux_data[at] = 0xffff8080u;
			}
	}
	lightmap_height = newh;
	brush_reserve.slots = want;
	t2 = Sys_DoubleTime ();
	R_LightPagesHold ();
	for (s = had; s < want; s++) // (the new slots in the old rows, before those are copied; the growth's upload has the others)
		if (brush_reserve_lmxy[s * 2 + 1] < oldh)
		{
			const qvk_rect r = {brush_reserve_lmxy[s * 2], brush_reserve_lmxy[s * 2 + 1], QVR_BRUSH_SLOT_LMW, QVR_BRUSH_SLOT_LMH};
			R_LightPart (0, r);
			if (lux_texture)
				R_LightPart (1, r);
		}
	R_LightPagesRelease ();
	if (newh > oldh)
	{
		if (!TexMgr_GrowLightmap (lightmap_texture, newh, (byte *) lightmap_data) ||
			(lux_texture && !TexMgr_GrowLightmap (lux_texture, newh, (byte *) lux_data)))
			return false; // (its texels as a rebuild keeps them: GL_BuildLightmaps' kept rows)
		lightmap_grownframe = qvk_frame_number ();
	}

	t3 = Sys_DoubleTime ();
	// The buffers: the world's part and the old slots' copied (their brushes and floods stay as they were written: the
	// texture's old rows have their light), the new slots' and the groups' commands empty after them (the groups written
	// again: VR_RuntimeBrushGroupsMoved), the lit commands past them
	tail = (bmodel_draw_indirect_t *) VR_HeapCalloc (numtex - keepcmd, sizeof (tail[0]));
	if (!tail)
		Sys_Error ("R_RuntimeBrushGrow: out of memory (%d commands)", numtex - keepcmd);
	for (i = keepcmd; i < numtex; i++) // (as GL_BuildBModelMarkBuffers makes them: empty, after the world's indices)
	{
		tail[i - keepcmd].firstIndex = (uint32_t) firstindex;
		tail[i - keepcmd].instanceCount = 1;
	}
	for (i = 0, litsum = firstindex + want * QVR_BRUSH_SLOT_INDEXES; i < gl_bmodel_litcmd_count; i++)
	{
		tail[slotsend - keepcmd + i].firstIndex = (uint32_t) litsum;
		litsum += gl_bmodel_litcmd_cap[i];
	}
	// (a new buffer each, the frames in flight keep the old one till they are done; the new slots' own bytes are written before
	// they are drawn. The views' regions behind the indices move with their end: whoever culls next fills them)
	gl_bmodel_vbo_size = (size_t) numverts * sizeof (glvert_t);
	qvk_buffer_grow (&gl_bmodel_vbo, (uint32_t) gl_bmodel_vbo_size);
	gl_bmodel_ibo_size = (size_t) numindexes * sizeof (uint32_t);
	qvk_buffer_grow (&gl_bmodel_ibo, (uint32_t) gl_bmodel_ibo_size + (uint32_t) bmodel_regions * R_RegionIndexes () * (uint32_t) sizeof (uint32_t));
	gl_bmodel_indirect_buffer_size = (size_t) numtex * sizeof (tail[0]);
	qvk_buffer_grow (&gl_bmodel_indirect_buffer, (uint32_t) gl_bmodel_indirect_buffer_size);
	qvk_buffer_write (gl_bmodel_indirect_buffer, (uint32_t) (keepcmd * sizeof (tail[0])), tail, (uint32_t) ((numtex - keepcmd) * sizeof (tail[0])));
	if (gl_bmodel_vertcmd_buffer.id) // (the textures' arrays')
		qvk_buffer_grow (&gl_bmodel_vertcmd_buffer, (uint32_t) ((size_t) numverts * sizeof (uint32_t)));
	if (gl_bmodel_cmds) // (the bound path's copy)
	{
		bmodel_draw_indirect_t *cmds = (bmodel_draw_indirect_t *) VR_HeapRealloc (gl_bmodel_cmds, numtex * sizeof (cmds[0]));
		if (!cmds)
			Sys_Error ("R_RuntimeBrushGrow: out of memory (%d commands)", numtex);
		memcpy (cmds + keepcmd, tail, (numtex - keepcmd) * sizeof (cmds[0]));
		gl_bmodel_cmds = cmds;
		gl_bmodel_cmds_count = numtex;
	}
	if (gl_bmodel_cmdcap)
	{
		int *cap = (int *) VR_HeapRealloc (gl_bmodel_cmdcap, numtex * sizeof (cap[0]));
		if (!cap)
			Sys_Error ("R_RuntimeBrushGrow: out of memory (%d commands)", numtex);
		for (i = firstcmd; i < slotsend; i++)
			cap[i] = -1;
		for (i = 0; i < gl_bmodel_litcmd_count; i++)
			cap[slotsend + i] = gl_bmodel_litcmd_cap[i];
		gl_bmodel_cmdcap = cap;
		gl_bmodel_numcmds = numtex;
	}
	VR_HeapFree (tail);
	brush_reserve.firstgroupcmd = firstcmd + want * QVR_BRUSH_SLOT_CMDS;
	if (gl_bmodel_litcmd_count > 0)
		gl_bmodel_litcmd_first = slotsend;
	gl_bmodel_buildserial++; // (r_world.c's kept merge plans: the commands moved)
	Con_DPrintf ("brushes: in place: rectangles %.1f ms, texels %.1f, texture %.1f, buffers %.1f\n", (t1 - t0) * 1000.0,
		(t2 - t1) * 1000.0, (t3 - t2) * 1000.0, (Sys_DoubleTime () - t3) * 1000.0);
	return true;
}

// QVR (geomodcap): the reserve made again, VR_RuntimeBrushSlots's slots now (it grows): the lightmaps and the brush
// buffers built again as R_NewMap builds them (the map's texels from its samples: a carve's relit ones too; its blocks
// where they were, GL_BuildLightmaps keeping the row's width), every runtime brush and flood written again into its
// slot (VR_RuntimeBrushesUpload: not drawn until then). The old textures freed (a load's are its world's, freed with it).
// brushgrow: first grown in place (R_RuntimeBrushGrow), the world's part and the slots there left as they are (only
// the groups' commands written again: 1 returned); made again only if it can't (0: every slot to be written again).
int R_RuntimeBrushRebuild (void)
{
	const int framecount = r_framecount;

	if (!cl.worldmodel || !lightmap_texture)
		return 0;
	{
		const double g0 = Sys_DoubleTime ();
		const int had = brush_reserve.slots, oldh = lightmap_height;
		if (R_RuntimeBrushGrow ())
		{
			const double g1 = Sys_DoubleTime ();
			VR_RuntimeBrushGroupsMoved ();
			Con_DPrintf ("brushes: grown in place %d -> %d slots, lightmap %dx%d -> %d rows, %.1f ms, upload %.1f\n", had,
				brush_reserve.slots, lightmap_width, oldh, lightmap_height, (g1 - g0) * 1000.0,
				(Sys_DoubleTime () - g1) * 1000.0);
			return 1;
		}
	}
	TexMgr_FreeTexture (lightmap_texture);
	if (lux_texture)
		TexMgr_FreeTexture (lux_texture);
	lightmap_texture = NULL;
	lux_texture = NULL;
	const double t0 = Sys_DoubleTime (); // (perfnight_pc: each step's time, developer 1)
	brush_reserve_growing = true;
	GL_BuildLightmaps ();
	brush_reserve_growing = false;
	const double t1 = Sys_DoubleTime ();
	GL_DeleteBModelBuffers ();
	GL_BuildBModelVertexBuffer ();
	const double t2 = Sys_DoubleTime ();
	GL_BuildBModelMarkBuffers ();
	const double t3 = Sys_DoubleTime ();
	VR_RuntimeBrushesUpload ();
	r_framecount = framecount; // (GL_BuildLightmaps' 1: no dlight cache at a load)
	Con_DPrintf ("brushes: rebuilt %dx%d lightmap %.1f ms, vertices %.1f, marks %.1f, upload %.1f\n", lightmap_width,
		lightmap_height, (t1 - t0) * 1000.0, (t2 - t1) * 1000.0, (t3 - t2) * 1000.0, (Sys_DoubleTime () - t3) * 1000.0);
	return 0;
}

// QVR (geomodcap): the lightmap's bytes (the texture and its copy, the light's directions' too).
double R_LightmapBytes (void)
{
	return (double) lightmap_width * lightmap_height * sizeof (unsigned) * 2 * (lux_data ? 2 : 1);
}

// QVR (geomodquest): a slot's ranges of the buffers the frames in flight draw from: the writes come behind those frames' draws
// (qvk_buffer_write). This frame's own draws read what is written last before its passes: a slot is written for a brush not
// drawn yet (hidden, staged) or not drawn from it (its model's commands zeroed until written), and a freed slot is taken again
// only frames later (vr_brushes.cpp takeSlot); a shown brush's same vertices written again.
void R_RuntimeBrushUpload (int slot, const void *verts, int numverts, const unsigned *indexes, int numindexes,
	const void *cmds, int numcmds)
{
	bmodel_draw_indirect_t	all[QVR_BRUSH_SLOT_CMDS];

	if (slot < 0 || slot >= brush_reserve.slots || !gl_bmodel_vbo.id || !gl_bmodel_ibo.id || !gl_bmodel_indirect_buffer.id)
		return;
	numverts = q_min (numverts, QVR_BRUSH_SLOT_VERTS);
	numindexes = q_min (numindexes, QVR_BRUSH_SLOT_INDEXES);
	numcmds = q_min (numcmds, QVR_BRUSH_SLOT_CMDS);
	if (numverts > 0)
		qvk_buffer_write (gl_bmodel_vbo, (uint32_t) ((brush_reserve.firstvert + slot * QVR_BRUSH_SLOT_VERTS) * sizeof (glvert_t)), verts,
			(uint32_t) (numverts * sizeof (glvert_t)));
	if (numindexes > 0)
		qvk_buffer_write (gl_bmodel_ibo, (uint32_t) ((brush_reserve.firstindex + slot * QVR_BRUSH_SLOT_INDEXES) * sizeof (uint32_t)), indexes,
			(uint32_t) (numindexes * sizeof (uint32_t)));
	memset (all, 0, sizeof (all));
	if (numcmds > 0)
		memcpy (all, cmds, numcmds * sizeof (all[0]));
	if (gl_bmodel_cmds && brush_reserve.firstcmd + (slot + 1) * QVR_BRUSH_SLOT_CMDS <= gl_bmodel_cmds_count) // QVR: the copy too (qfov3)
		memcpy (gl_bmodel_cmds + brush_reserve.firstcmd + slot * QVR_BRUSH_SLOT_CMDS, all, sizeof (all));
	qvk_buffer_write (gl_bmodel_indirect_buffer, (uint32_t) ((brush_reserve.firstcmd + slot * QVR_BRUSH_SLOT_CMDS) * sizeof (all[0])), all, sizeof (all));
	if (gl_bmodel_vertcmd_buffer.id) // QVR (geomodbatch): the textures' arrays: each vertex's command, as the map's
	{
		uint32_t	vertcmd[QVR_BRUSH_SLOT_VERTS];
		const int	firstvert = brush_reserve.firstvert + slot * QVR_BRUSH_SLOT_VERTS;
		const int	firstindex = brush_reserve.firstindex + slot * QVR_BRUSH_SLOT_INDEXES;
		const int	firstcmd = brush_reserve.firstcmd + slot * QVR_BRUSH_SLOT_CMDS;
		int			j, k;

		for (k = 0; k < QVR_BRUSH_SLOT_VERTS; k++)
			vertcmd[k] = (uint32_t) firstcmd;
		for (j = 0; j < numcmds; j++)
			for (k = 0; k < (int) all[j].count; k++)
			{
				const int at = (int) all[j].firstIndex - firstindex + k;
				const int v = at >= 0 && at < numindexes ? (int) indexes[at] - firstvert : -1;
				if (v >= 0 && v < QVR_BRUSH_SLOT_VERTS)
					vertcmd[v] = (uint32_t) (firstcmd + j);
			}
		qvk_buffer_write (gl_bmodel_vertcmd_buffer, (uint32_t) (firstvert * sizeof (vertcmd[0])), vertcmd, sizeof (vertcmd));
	}
}

// QVR (geomodbatch): the command a runtime brush command's vertices name (gl_bmodel_vertcmd_buffer, the arrays' merge:
// r_world.c CmdCall): a slot's its own; a group's the slot command it copies (the same first index, in the copy kept
// for the bound path); -1: none (not a runtime command, or its slot's commands changed since).
int R_RuntimeVertexCmd (int cmd)
{
	const int groupend = brush_reserve.firstgroupcmd + brush_reserve.slots * QVR_BRUSH_SLOT_CMDS * 2;
	int slot, j, first;

	if (cmd < brush_reserve.firstcmd || cmd >= groupend || !gl_bmodel_cmds || cmd >= gl_bmodel_cmds_count)
		return -1;
	if (cmd < brush_reserve.firstgroupcmd)
		return cmd;
	slot = ((int) gl_bmodel_cmds[cmd].firstIndex - brush_reserve.firstindex) / QVR_BRUSH_SLOT_INDEXES;
	if (slot < 0 || slot >= brush_reserve.slots || gl_bmodel_cmds[cmd].count == 0)
		return -1;
	first = brush_reserve.firstcmd + slot * QVR_BRUSH_SLOT_CMDS;
	for (j = 0; j < QVR_BRUSH_SLOT_CMDS && first + j < gl_bmodel_cmds_count; j++)
		if (gl_bmodel_cmds[first + j].firstIndex == gl_bmodel_cmds[cmd].firstIndex && gl_bmodel_cmds[first + j].count)
			return first + j;
	return -1;
}

// QVR (geomodcap2): the groups' commands (vr_brushes.cpp Group): `numcmds` at the groups' command `first`, and their
// copy; a run no frame in flight draws from (a group's run taken anew at each change, the old one rested).
void R_RuntimeGroupCommands (int first, const void *cmds, int numcmds)
{
	const int at = brush_reserve.firstgroupcmd + first;

	if (first < 0 || numcmds <= 0 || first + numcmds > brush_reserve.slots * QVR_BRUSH_SLOT_CMDS * 2 || !gl_bmodel_indirect_buffer.id)
		return;
	if (gl_bmodel_cmds && at + numcmds <= gl_bmodel_cmds_count)
		memcpy (gl_bmodel_cmds + at, cmds, numcmds * sizeof (bmodel_draw_indirect_t));
	qvk_buffer_write (gl_bmodel_indirect_buffer, (uint32_t) (at * sizeof (bmodel_draw_indirect_t)), cmds,
		(uint32_t) (numcmds * sizeof (bmodel_draw_indirect_t)));
}

// QVR (carvefast3): texels `part` (x, y, w, h in the slot's rectangle; NULL: all of it) of `texels` (the whole
// rectangle's, QVR_BRUSH_SLOT_LMW a row) into the lightmap or the lux: the copy and the texture.
static void R_RuntimeBrushLightmapWrite (int lux, int x, int y, const unsigned *texels, const int *part)
{
	unsigned *data = lux ? lux_data : lightmap_data;
	int r, px = 0, py = 0, pw = QVR_BRUSH_SLOT_LMW, ph = QVR_BRUSH_SLOT_LMH;

	if (part)
	{
		px = part[0];
		py = part[1];
		pw = part[2];
		ph = part[3];
		if (px < 0 || py < 0 || pw <= 0 || ph <= 0 || px + pw > QVR_BRUSH_SLOT_LMW || py + ph > QVR_BRUSH_SLOT_LMH)
			return;
	}
	for (r = 0; r < ph; r++)
		memcpy (data + (y + py + r) * lightmap_width + x + px, texels + (py + r) * QVR_BRUSH_SLOT_LMW + px, pw * sizeof (unsigned));
	R_LightPart (lux, (qvk_rect) {x + px, y + py, pw, ph});
}

// QVR (carvefast3): R_RuntimeBrushLightmap's, a part of each (x, y, w, h in the slot's rectangle; NULL: all of it; an
// empty one: not written): a fade's steps write only the texels the new light changed (vr_brushes.cpp bakeFades).
void R_RuntimeBrushLightmapPart (int slot, const unsigned *texels, const int *lightpart, const unsigned *lux, const int *luxpart)
{
	int x, y;

	if (slot < 0 || slot >= brush_reserve.slots || !lightmap_texture || !lightmap_data || !brush_reserve_lmxy)
		return;
	x = brush_reserve_lmxy[slot * 2];
	y = brush_reserve_lmxy[slot * 2 + 1];
	if (texels)
		R_RuntimeBrushLightmapWrite (0, x, y, texels, lightpart);
	if (lux && lux_texture && lux_data)
		R_RuntimeBrushLightmapWrite (1, x, y, lux, luxpart);
	if (VR_PerfRecording()) // QVR: the perf recorder (its time is the driver's, later: a count)
		VR_PerfEvent (VR_PERF_LIGHTMAP, 0.0, "runtime brush");
}

void R_RuntimeBrushLightmap (int slot, const unsigned *texels, const unsigned *lux)
{
	if (!texels)
		return;
	R_RuntimeBrushLightmapPart (slot, texels, NULL, lux, NULL);
}

/*
===============
R_WorldSurfaceLightmap, R_WorldLightmapWrite -- QVR (geomodrelight: vr/vr_worldrelight.cpp)

A world surface's light made again in the game (its samples changed by a carve), faded in.
===============
*/
int R_WorldSurfaceLightmap (void *surfp, unsigned *from, unsigned *to, int cap, int rect[4])
{
	msurface_t			*surf = (msurface_t *) surfp;
	const lightmap_t	*lm;
	int					r, w, h;

	if (!cl.worldmodel || !cl.worldmodel->lightdata || !lightmap_texture || !lightmap_data || !surf || !surf->samples ||
		surf->styles[0] == 255 || surf->lightmaptexturenum < 0 || surf->lightmaptexturenum >= lightmap_count)
		return 0;
	lm = &lightmaps[surf->lightmaptexturenum];
	w = ((surf->extents[0] >> 4) + 1) * GL_NumLightmapTaps (surf);
	h = (surf->extents[1] >> 4) + 1;
	rect[0] = lm->xofs + surf->light_s;
	rect[1] = lm->yofs + surf->light_t;
	rect[2] = w;
	rect[3] = h;
	if (rect[0] < 0 || rect[1] < 0 || rect[0] + w > lightmap_width || rect[1] + h > lightmap_height)
		return 0;
	if (!from || !to)
		return w * h;
	if (w * h > cap)
		return 0;
	// (made where the texture's copy is, then the copy put back as it was: the caller writes when it wants)
	for (r = 0; r < h; r++)
		memcpy (from + r * w, lightmap_data + (rect[1] + r) * lightmap_width + rect[0], w * sizeof (unsigned));
	GL_FillSurfaceLightmap (surf);
	for (r = 0; r < h; r++)
	{
		memcpy (to + r * w, lightmap_data + (rect[1] + r) * lightmap_width + rect[0], w * sizeof (unsigned));
		memcpy (lightmap_data + (rect[1] + r) * lightmap_width + rect[0], from + r * w, w * sizeof (unsigned));
	}
	return w * h;
}

void R_WorldLightmapWrite (const int rect[4], const unsigned *texels)
{
	int r;

	if (!lightmap_texture || !lightmap_data || !texels || rect[2] <= 0 || rect[3] <= 0 || rect[0] < 0 || rect[1] < 0 ||
		rect[0] + rect[2] > lightmap_width || rect[1] + rect[3] > lightmap_height)
		return;
	for (r = 0; r < rect[3]; r++)
		memcpy (lightmap_data + (rect[1] + r) * lightmap_width + rect[0], texels + r * rect[2], rect[2] * sizeof (unsigned));
	R_LightPart (0, (qvk_rect) {rect[0], rect[1], rect[2], rect[3]});
	if (VR_PerfRecording())
		VR_PerfEvent (VR_PERF_LIGHTMAP, 0.0, "world relight");
}

// vr_lightmap_check (tests, Misc/quakevr/vulkan/world_buffers.py): the pages as the GPU has them now against their copies
static int R_LightPageOther (gltexture_t *page, const unsigned *data)
{
	const int	numtexels = lightmap_width * lightmap_height;
	unsigned	*texels;
	int			i, other = 0;

	if (!page || !data)
		return 0;
	texels = (unsigned *) VR_HeapCalloc (numtexels, sizeof (unsigned));
	if (!texels || !qvk_read (page->image, 0, 0, (qvk_rect) {0, 0, lightmap_width, lightmap_height}, QVK_RGBA8, texels))
		other = -1;
	for (i = 0; i < numtexels && other >= 0; i++)
		other += texels[i] != data[i];
	VR_HeapFree (texels);
	return other;
}

void R_LightmapCheck_f (void)
{
	Con_Printf ("vr_lightmap_check: %dx%d, other than their copies: %d texels, %d directions; %d parts written behind a growth\n",
		lightmap_width, lightmap_height, R_LightPageOther (lightmap_texture, lightmap_data), R_LightPageOther (lux_texture, lux_data),
		lightparts.grown);
}

// vr_brush_regions [views] (tests, world_buffers.py): room for so many views' regions asked for, and where each of them lies
void R_WorldIndexRegions_f (void)
{
	int i;

	if (Cmd_Argc () > 1)
		R_WorldIndexRegions (atoi (Cmd_Argv (1)));
	Con_Printf ("vr_brush_regions: %d views, %d static bytes, %d culled commands, lit %d from %d, split %d; %d slots from command %d, vertex %d, light %dx%d\n",
		bmodel_regions, (int) gl_bmodel_ibo_size, brush_reserve.culledcmds, gl_bmodel_litcmd_count, gl_bmodel_litcmd_first, R_WorldSplitForms (),
		brush_reserve.slots, brush_reserve.firstcmd, brush_reserve.firstvert, lightmap_width, lightmap_vheight);
	for (i = 0; i < bmodel_regions; i++)
	{
		const qvr_index_region_t r = R_WorldIndexRegion (i);
		Con_Printf ("vr_brush_regions: view %d: culled %u, lit %u\n", i, r.culled, r.lit);
	}
}

int R_WorldLightmapRead (const int rect[4], unsigned *texels)
{
	int r;

	if (!lightmap_data || !texels || rect[2] <= 0 || rect[3] <= 0 || rect[0] < 0 || rect[1] < 0 ||
		rect[0] + rect[2] > lightmap_width || rect[1] + rect[3] > lightmap_height)
		return 0;
	for (r = 0; r < rect[3]; r++)
		memcpy (texels + r * rect[2], lightmap_data + (rect[1] + r) * lightmap_width + rect[0], rect[2] * sizeof (unsigned));
	return 1;
}
