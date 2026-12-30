// QVR: the unlit world split by its marks (the faces without one drawn without the marks' code).
// Included by r_world.c (one translation unit: its statics). Not compiled on its own (Quake/vr/iw/README.md;
// IRONWAIL_DIFF.md).

/*
===============
R_WorldMarkBytes -- QVR

The marked faces' bits' size: a bit a surface of the map `m` (the world), whole words.
===============
*/
static size_t R_WorldMarkBytes (const qmodel_t *m)
{
	return (size_t)((m->numsurfaces + 31) >> 5) * sizeof (uint32_t);
}

/*
===============
R_WorldMarkSplit -- QVR

The unlit world (no lights' loop: VR_WorldUnlit) split by its marks: the cull sends the solid faces with a mark on them
(a live one reaching it, a baked page: VR_WorldMarkedSurfaces) to their texture's lit command, unused then, drawn with
the program there was; the others are drawn by its form without the marks' code (world_unlit_nomarks), which
finds nothing on them. The bits go to the cull after the view's PVS, in the same upload. Only the commands a marked
face in view can fill are drawn (r_world_littex: the cull's own tests, a unit wider).
r_perf_off 536870912 (a measure): not split.
===============
*/
static void R_WorldMarkSplit (const qmodel_t *m)
{
	const size_t	at = (((m->numleafs + 7) >> 3) + VIS_ALIGN_MASK) & ~VIS_ALIGN_MASK; // (as the vis buffers)
	const int		words = (int)(R_WorldMarkBytes (m) / sizeof (uint32_t)), solid = m->texofs[TEXTYPE_DEFAULT + 1];
	uint32_t		*bits;
	const unsigned	*carved;
	int				w, i, k;

	if (r_world_litsplit >= 0 || solid > gl_bmodel_litcmd_count || !r_world_littex || !r_litsurftex || (r_perf_mask & 536870912) ||
		!VR_WorldUnlit () || !R_WorldSplitForms ())
		return;
	bits = (uint32_t *)(r_lightsvis + at);
	memset (bits, 0, words * sizeof (bits[0]));
	VR_WorldMarkedSurfaces (bits, words);
	// A discard anywhere in the fragment shader defeats early depth rejection on Adreno.
	// Send any face a cut reaches to its existing marked command. Only those commands
	// need the discard, even if a different face uses the same texture.
	carved = qvk_device ()->tiler ? VR_WorldCarvedSurfaces (words) : NULL;
	r_litreuse.carved = carved != NULL;
	memset (r_world_littex, 0, gl_bmodel_litcmd_count);
	r_litreuse.valid = false; // (the lights' answer overwritten: R_WorldLitTextures)
	for (w = 0; w < words; w++)
	{
		if (carved)
			bits[w] |= carved[w];
		if (!bits[w])
			continue;
		for (i = w * 32; i < q_min (w * 32 + 32, m->numsurfaces); i++)
		{
			const msurface_t *s = &m->surfaces[i];
			const int tex = r_litsurftex[i];
			const float flip = (s->flags & SURF_PLANEBACK) ? -1.f : 1.f;
			const unsigned bit = 1u << (i & 31);
			if (!(bits[w] & bit) || tex < 0 || tex >= solid)
				continue;
			const byte need = (carved && (carved[w] & bit)) ? 2 : 1;
			if (r_world_littex[tex] >= need)
				continue;
			if ((DotProduct (s->plane->normal, r_markframe.vieworg) - s->plane->dist) * flip < -1.f &&
				(DotProduct (s->plane->normal, r_markframe.vieworg2) - s->plane->dist) * flip < -1.f)
				continue;
			for (k = 0; k < 4; k++)
			{
				const float *p = r_markframe.frustum[k];
				if (p[0] * (p[0] < 0.f ? s->mins[0] : s->maxs[0]) + p[1] * (p[1] < 0.f ? s->mins[1] : s->maxs[1]) +
					p[2] * (p[2] < 0.f ? s->mins[2] : s->maxs[2]) < p[3] - 1.f)
					break;
			}
			if (k == 4)
				r_world_littex[tex] = need;
		}
	}
	r_litreuse.marksplit = words * sizeof (bits[0]);
	r_world_litskip = true;
	r_markframe.litinfo[2] = (uint32_t) solid;
	r_markframe.litinfo[3] = (uint32_t)(at / sizeof (uint32_t));
}
