// QVR (drawcalls): the 2D quads grouped by texture where they do not overlap (vr_draw_merge 2).
// gl_draw.c includes this file before Draw_Flush (one translation unit: its statics). Not compiled on its own
// (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
Draw_GroupSegment, Draw_FlushGrouped -- QVR (drawcalls)

Ironwail draws the batched quads whenever the texture changes: the wrist gadget's screen, text between its panels and
icons, was 28 draws a frame. With vr_draw_merge 2 a texture change only closes a segment (the quads since the last
change, one texture); the flush then draws each texture's segments as one draw where that keeps every pixel's
result: a segment joins an earlier draw of its texture only if nothing drawn between that draw and the segment's place
overlaps it (the quads' boxes in the batch's space, touching counted as overlapping), and within a draw the segments
keep their order. Blending is per pixel, so a quad's place relative to the quads it does not touch changes nothing.
Anything else that changes the drawing (blend, scissor, viewport, recolour) flushes as before.
================
*/
#define DRAW_MAX_SEGMENTS 256
typedef struct
{
	gltexture_t	*tex;
	int			first, count;	// quads
	int			group;			// the draw it is in (Draw_FlushGrouped)
	float		box[4];			// its quads' positions' bounds: x0, y0, x1, y1
} drawsegment_t;
static drawsegment_t	draw_segments[DRAW_MAX_SEGMENTS]; // seat-shared: the 2D batch's (one at a time, as batchverts)
static int				draw_numsegments; // seat-shared
static int				draw_segmentstart; // seat-shared: the open segment's first quad (its texture: glcanvas.texture)

// The quads since draw_segmentstart closed as a segment of glcanvas.texture; false: no room (flush first)
static qboolean Draw_GroupSegment (void)
{
	drawsegment_t *s;
	int i;
	if (numbatchquads <= draw_segmentstart)
		return true;
	if (draw_numsegments == DRAW_MAX_SEGMENTS)
		return false;
	s = &draw_segments[draw_numsegments++];
	s->tex = glcanvas.texture;
	s->first = draw_segmentstart;
	s->count = numbatchquads - draw_segmentstart;
	s->group = -1;
	s->box[0] = s->box[2] = batchverts[4 * s->first].pos[0];
	s->box[1] = s->box[3] = batchverts[4 * s->first].pos[1];
	for (i = 4 * s->first; i < 4 * numbatchquads; i++)
	{
		s->box[0] = q_min (s->box[0], batchverts[i].pos[0]);
		s->box[1] = q_min (s->box[1], batchverts[i].pos[1]);
		s->box[2] = q_max (s->box[2], batchverts[i].pos[0]);
		s->box[3] = q_max (s->box[3], batchverts[i].pos[1]);
	}
	draw_segmentstart = numbatchquads;
	return true;
}

// Draw_SetTexture under vr_draw_merge 2: true when the change only closed a segment (no flush needed)
static qboolean Draw_GroupTexture (gltexture_t *tex)
{
	if (!(VR_DrawMerge () & 2) || draw_numsegments >= DRAW_MAX_SEGMENTS - 1 || !Draw_GroupSegment ()) // (one kept for the flush's last)
		return false;
	glcanvas.texture = tex;
	return true;
}

// Draw_Flush's draws when segments were closed: the open one closed too, each placed, then a draw a group
static void Draw_FlushGrouped (void)
{
	gltexture_t	*grouptex[DRAW_MAX_SEGMENTS];
	int			groupquads[DRAW_MAX_SEGMENTS];
	int			numgroups = 0, i, j, g, n;
	qvk_cmd		*c;
	qvk_range	vertices;
	guivertex_t	*out;
	qboolean	scrap = false;

	if (!Draw_GroupSegment ()) // (room kept: Draw_SetTexture flushes before the last one)
		Sys_Error ("Draw_FlushGrouped: no room for the last segment");
	for (i = 0; i < draw_numsegments; i++)
	{
		drawsegment_t *s = &draw_segments[i];
		int lowest = 0; // the first draw it may join: after every overlapping earlier segment of another texture
		for (j = 0; j < i; j++)
		{
			const drawsegment_t *e = &draw_segments[j];
			if (e->box[0] > s->box[2] || s->box[0] > e->box[2] || e->box[1] > s->box[3] || s->box[1] > e->box[3])
				continue;
			lowest = q_max (lowest, e->group + (e->tex != s->tex));
		}
		for (g = lowest; g < numgroups && grouptex[g] != s->tex; g++)
			;
		if (g == numgroups)
		{
			grouptex[numgroups] = s->tex;
			groupquads[numgroups++] = 0;
		}
		s->group = g;
		groupquads[g] += s->count;
		scrap |= s->tex == scrap_texture;
	}
	if (scrap_dirty && scrap)
		Scrap_Upload ();
	c = Draw_BatchPass ();
	if (c)
	{
		// the quads draw by draw, each draw's segments in order: straight into the frame's memory
		vertices = qvk_upload (NULL, sizeof (batchverts[0]) * 4 * numbatchquads);
		out = (guivertex_t *) qvk_ptr (vertices);
		for (g = 0, n = 0; g < numgroups; g++)
		{
			for (i = 0; i < draw_numsegments; i++)
				if (draw_segments[i].group == g)
				{
					memcpy (out + 4 * n, batchverts + 4 * draw_segments[i].first, sizeof (batchverts[0]) * 4 * draw_segments[i].count);
					n += draw_segments[i].count;
				}
			Draw_Quads (c, grouptex[g], vertices, n - groupquads[g], groupquads[g]);
		}
	}

	numbatchquads = 0;
	draw_numsegments = 0;
	draw_segmentstart = 0;
}
