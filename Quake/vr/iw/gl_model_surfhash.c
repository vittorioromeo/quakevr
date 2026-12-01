// QVR: mod_surfhash, the world's faces' checksum (vr_jobs_parallel's check).
// Moved as it was out of gl_model.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
===============
QVR: mod_surfhash: a checksum of the world model's faces as loaded (each one's extents, texture mins, bounds, flags):
the same with the job pool's load (vr_jobs_parallel 1) and without (0), the faces' part of Mod_LoadFaces.
===============
*/
static void Mod_SurfHash_f (void)
{
	qmodel_t	*m = cl.worldmodel;
	unsigned	h = 2166136261u;
	int			i;
	size_t		k;

	if (!m)
	{
		Con_Printf ("mod_surfhash: no map\n");
		return;
	}
	for (i = 0; i < m->numsurfaces; i++)
	{
		const msurface_t *s = &m->surfaces[i];
		const unsigned char *parts[4] = {(const unsigned char *)s->extents, (const unsigned char *)s->texturemins,
			(const unsigned char *)s->mins, (const unsigned char *)s->maxs};
		const size_t sizes[4] = {sizeof (s->extents), sizeof (s->texturemins), sizeof (s->mins), sizeof (s->maxs)};
		int p;
		for (p = 0; p < 4; p++)
			for (k = 0; k < sizes[p]; k++)
				h = (h ^ parts[p][k]) * 16777619u;
		h = (h ^ (unsigned)s->flags) * 16777619u;
	}
	Con_Printf ("mod_surfhash: %s, %d faces: %08x\n", m->name, m->numsurfaces, h);
}
