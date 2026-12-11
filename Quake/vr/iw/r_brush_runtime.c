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

// QVR (geomodcap): the reserve made again, VR_RuntimeBrushSlots's slots now (it grows): the lightmaps and the brush
// buffers built again as R_NewMap builds them (the map's texels from its samples: a carve's relit ones too; its blocks
// where they were, GL_BuildLightmaps keeping the row's width), every runtime brush and flood written again into its
// slot (VR_RuntimeBrushesUpload: not drawn until then). The old textures freed (a load's are its world's, freed with it).
void R_RuntimeBrushRebuild (void)
{
	const int framecount = r_framecount;

	if (!cl.worldmodel || !lightmap_texture)
		return;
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
	GL_ClearBindings ();
	const double t3 = Sys_DoubleTime ();
	VR_RuntimeBrushesUpload ();
	r_framecount = framecount; // (GL_BuildLightmaps' 1: no dlight cache at a load)
	Con_DPrintf ("brushes: rebuilt %dx%d lightmap %.1f ms, vertices %.1f, marks %.1f, upload %.1f\n", lightmap_width,
		lightmap_height, (t1 - t0) * 1000.0, (t2 - t1) * 1000.0, (t3 - t2) * 1000.0, (Sys_DoubleTime () - t3) * 1000.0);
}

// QVR (geomodcap): a slot's bytes: its share of the brush buffers (vertices, indices, the draw commands and their
// copy) and of the lightmap (the texture and its copy, the light's directions' too when the map has them).
int R_RuntimeBrushSlotBytes (void)
{
	const int lm = QVR_BRUSH_SLOT_LMW * QVR_BRUSH_SLOT_LMH * (int) sizeof (unsigned) * 2;
	const int lux = cl.worldmodel && cl.worldmodel->luxdata;
	return QVR_BRUSH_SLOT_VERTS * (int) sizeof (glvert_t) + QVR_BRUSH_SLOT_INDEXES * (int) sizeof (GLuint) +
		QVR_BRUSH_SLOT_CMDS * (int) sizeof (bmodel_draw_indirect_t) * 2 * 3 + (lux ? lm * 2 : lm);
}

// QVR (geomodcap): the lightmap's bytes (the texture and its copy, the light's directions' too).
double R_LightmapBytes (void)
{
	return (double) lightmap_width * lightmap_height * sizeof (unsigned) * 2 * (lux_data ? 2 : 1);
}

// QVR (geomodquest): a slot's ranges of the buffers the frames in flight draw from, written unsynchronized on the Quest
// (GL_WriteBufferRange). No draw in flight reads them: a slot is written for a brush not drawn yet (hidden, staged) or
// not drawn from it (its model's commands zeroed until written), and a freed slot is taken again only frames later
// (vr_brushes.cpp takeSlot); a shown brush's same vertices written again.
void R_RuntimeBrushUpload (int slot, const void *verts, int numverts, const unsigned *indexes, int numindexes,
	const void *cmds, int numcmds)
{
	bmodel_draw_indirect_t	all[QVR_BRUSH_SLOT_CMDS];

	if (slot < 0 || slot >= brush_reserve.slots || !gl_bmodel_vbo || !gl_bmodel_ibo || !gl_bmodel_indirect_buffer)
		return;
	numverts = q_min (numverts, QVR_BRUSH_SLOT_VERTS);
	numindexes = q_min (numindexes, QVR_BRUSH_SLOT_INDEXES);
	numcmds = q_min (numcmds, QVR_BRUSH_SLOT_CMDS);
	if (numverts > 0)
	{
		GL_BindBuffer (GL_ARRAY_BUFFER, gl_bmodel_vbo);
		GL_WriteBufferRange (GL_ARRAY_BUFFER, (GLintptr) ((brush_reserve.firstvert + slot * QVR_BRUSH_SLOT_VERTS) * sizeof (glvert_t)),
			numverts * sizeof (glvert_t), verts);
	}
	if (numindexes > 0)
	{
		GL_BindBuffer (GL_ELEMENT_ARRAY_BUFFER, gl_bmodel_ibo);
		GL_WriteBufferRange (GL_ELEMENT_ARRAY_BUFFER, (GLintptr) ((brush_reserve.firstindex + slot * QVR_BRUSH_SLOT_INDEXES) * sizeof (GLuint)),
			numindexes * sizeof (GLuint), indexes);
	}
	memset (all, 0, sizeof (all));
	if (numcmds > 0)
		memcpy (all, cmds, numcmds * sizeof (all[0]));
	if (gl_bmodel_cmds && brush_reserve.firstcmd + (slot + 1) * QVR_BRUSH_SLOT_CMDS <= gl_bmodel_cmds_count) // QVR: the copy too (qfov3)
		memcpy (gl_bmodel_cmds + brush_reserve.firstcmd + slot * QVR_BRUSH_SLOT_CMDS, all, sizeof (all));
	GL_BindBuffer (GL_SHADER_STORAGE_BUFFER, gl_bmodel_indirect_buffer);
	GL_WriteBufferRange (GL_SHADER_STORAGE_BUFFER, (GLintptr) ((brush_reserve.firstcmd + slot * QVR_BRUSH_SLOT_CMDS) * sizeof (all[0])),
		sizeof (all), all);
	if (gl_bmodel_vertcmd_buffer) // QVR (geomodbatch): the bound path's arrays: each vertex's command, as the map's
	{
		GLuint		vertcmd[QVR_BRUSH_SLOT_VERTS];
		const int	firstvert = brush_reserve.firstvert + slot * QVR_BRUSH_SLOT_VERTS;
		const int	firstindex = brush_reserve.firstindex + slot * QVR_BRUSH_SLOT_INDEXES;
		const int	firstcmd = brush_reserve.firstcmd + slot * QVR_BRUSH_SLOT_CMDS;
		int			j, k;

		for (k = 0; k < QVR_BRUSH_SLOT_VERTS; k++)
			vertcmd[k] = (GLuint) firstcmd;
		for (j = 0; j < numcmds; j++)
			for (k = 0; k < (int) all[j].count; k++)
			{
				const int at = (int) all[j].firstIndex - firstindex + k;
				const int v = at >= 0 && at < numindexes ? (int) indexes[at] - firstvert : -1;
				if (v >= 0 && v < QVR_BRUSH_SLOT_VERTS)
					vertcmd[v] = (GLuint) (firstcmd + j);
			}
		GL_BindBuffer (GL_SHADER_STORAGE_BUFFER, gl_bmodel_vertcmd_buffer);
		GL_WriteBufferRange (GL_SHADER_STORAGE_BUFFER, (GLintptr) (firstvert * sizeof (vertcmd[0])), sizeof (vertcmd), vertcmd);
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

	if (first < 0 || numcmds <= 0 || first + numcmds > brush_reserve.slots * QVR_BRUSH_SLOT_CMDS * 2 || !gl_bmodel_indirect_buffer)
		return;
	if (gl_bmodel_cmds && at + numcmds <= gl_bmodel_cmds_count)
		memcpy (gl_bmodel_cmds + at, cmds, numcmds * sizeof (bmodel_draw_indirect_t));
	GL_BindBuffer (GL_SHADER_STORAGE_BUFFER, gl_bmodel_indirect_buffer);
	GL_WriteBufferRange (GL_SHADER_STORAGE_BUFFER, (GLintptr) (at * sizeof (bmodel_draw_indirect_t)),
		numcmds * sizeof (bmodel_draw_indirect_t), cmds);
}

void R_RuntimeBrushLightmap (int slot, const unsigned *texels, const unsigned *lux)
{
	int x, y, r;

	if (slot < 0 || slot >= brush_reserve.slots || !lightmap_texture || !lightmap_data || !brush_reserve_lmxy || !texels)
		return;
	x = brush_reserve_lmxy[slot * 2];
	y = brush_reserve_lmxy[slot * 2 + 1];
	for (r = 0; r < QVR_BRUSH_SLOT_LMH; r++)
		memcpy (lightmap_data + (y + r) * lightmap_width + x, texels + r * QVR_BRUSH_SLOT_LMW, QVR_BRUSH_SLOT_LMW * sizeof (unsigned));
	// (GL_Bind skips a texture already bound there, unit and all: the null texture first makes it select unit 0)
	GL_Bind (GL_TEXTURE0, NULL);
	GL_Bind (GL_TEXTURE0, lightmap_texture);
	glTexSubImage2D (GL_TEXTURE_2D, 0, x, y, QVR_BRUSH_SLOT_LMW, QVR_BRUSH_SLOT_LMH, GL_RGBA, GL_UNSIGNED_BYTE, texels);
	if (lux && lux_texture && lux_data)
	{
		for (r = 0; r < QVR_BRUSH_SLOT_LMH; r++)
			memcpy (lux_data + (y + r) * lightmap_width + x, lux + r * QVR_BRUSH_SLOT_LMW, QVR_BRUSH_SLOT_LMW * sizeof (unsigned));
		GL_Bind (GL_TEXTURE0, NULL);
		GL_Bind (GL_TEXTURE0, lux_texture);
		glTexSubImage2D (GL_TEXTURE_2D, 0, x, y, QVR_BRUSH_SLOT_LMW, QVR_BRUSH_SLOT_LMH, GL_RGBA, GL_UNSIGNED_BYTE, lux);
	}
	if (vr_perf_recording) // QVR: the perf recorder (its time is the driver's, later: a count)
		VR_PerfEvent (VR_PERF_LIGHTMAP, 0.0, "runtime brush");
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
	GL_Bind (GL_TEXTURE0, NULL);
	GL_Bind (GL_TEXTURE0, lightmap_texture);
	glTexSubImage2D (GL_TEXTURE_2D, 0, rect[0], rect[1], rect[2], rect[3], GL_RGBA, GL_UNSIGNED_BYTE, texels);
	if (vr_perf_recording)
		VR_PerfEvent (VR_PERF_LIGHTMAP, 0.0, "world relight");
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
