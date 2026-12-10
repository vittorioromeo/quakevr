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
	return q_max (0, q_min (wanted, QVR_BRUSH_MAX_SLOTS));
}

const qvr_brush_reserve_t *R_RuntimeBrushReserve (void)
{
	return &brush_reserve;
}

// QVR (geomodquest): a slot's range of a buffer the frames in flight draw from written. A glBufferSubData there is a
// copy of the whole buffer on the Quest's Adreno (the world's vertices: 15-25 ms a brush; QUEST_OPTIMISATIONS.md, "the
// frame buffers' uploads"); mapped unsynchronized it is not. No draw in flight reads the range: a slot is written
// for a brush not drawn yet (hidden, staged) or not drawn from it (its model's commands zeroed until written), and a
// freed slot is taken again only frames later (vr_brushes.cpp takeSlot); a shown brush's same vertices written again.
static void R_RuntimeBrushWrite (GLenum target, GLintptr offset, GLsizeiptr size, const void *data)
{
#ifdef __ANDROID__ // (the PC's drivers take a glBufferSubData there without a copy: unchanged)
	void *p = GL_MapBufferRangeFunc (target, offset, size, GL_MAP_WRITE_BIT | GL_MAP_UNSYNCHRONIZED_BIT);
#else
	void *p = NULL;
#endif
	if (!p)
	{
		GL_BufferSubDataFunc (target, offset, size, data);
		return;
	}
	memcpy (p, data, size);
	GL_UnmapBufferFunc (target);
}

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
		R_RuntimeBrushWrite (GL_ARRAY_BUFFER, (GLintptr) ((brush_reserve.firstvert + slot * QVR_BRUSH_SLOT_VERTS) * sizeof (glvert_t)),
			numverts * sizeof (glvert_t), verts);
	}
	if (numindexes > 0)
	{
		GL_BindBuffer (GL_ELEMENT_ARRAY_BUFFER, gl_bmodel_ibo);
		R_RuntimeBrushWrite (GL_ELEMENT_ARRAY_BUFFER, (GLintptr) ((brush_reserve.firstindex + slot * QVR_BRUSH_SLOT_INDEXES) * sizeof (GLuint)),
			numindexes * sizeof (GLuint), indexes);
	}
	memset (all, 0, sizeof (all));
	if (numcmds > 0)
		memcpy (all, cmds, numcmds * sizeof (all[0]));
	if (gl_bmodel_cmds && brush_reserve.firstcmd + (slot + 1) * QVR_BRUSH_SLOT_CMDS <= gl_bmodel_cmds_count) // QVR: the copy too (qfov3)
		memcpy (gl_bmodel_cmds + brush_reserve.firstcmd + slot * QVR_BRUSH_SLOT_CMDS, all, sizeof (all));
	GL_BindBuffer (GL_SHADER_STORAGE_BUFFER, gl_bmodel_indirect_buffer);
	R_RuntimeBrushWrite (GL_SHADER_STORAGE_BUFFER, (GLintptr) ((brush_reserve.firstcmd + slot * QVR_BRUSH_SLOT_CMDS) * sizeof (all[0])),
		sizeof (all), all);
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
