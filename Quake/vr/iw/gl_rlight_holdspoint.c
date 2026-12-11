// QVR: R_SurfaceHoldsPoint: a light point on the surface itself, not only in its extents' box.
// Moved as it was out of gl_rlight.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
R_SurfaceHoldsPoint

Whether a point on a surface's plane is on the surface. A surface's texture extents are only the box round it in its
texture's axes: a thin diagonal band's box is half a room, of luxels outside it that are dark. A surface is convex, so the
point is on the one side of all its edges (or within half a unit of them: the gaps at T-junctions are no way through).
=============
*/
qboolean R_SurfaceHoldsPoint (const msurface_t *surf, const float *p)
{
	return R_SurfaceHoldsPointOf (cl.worldmodel, surf, p);
}

// QVR: the same of a given world model (modellight2: the light grid's probes on the pool read no cl.worldmodel)
qboolean R_SurfaceHoldsPointOf (const qmodel_t *world, const msurface_t *surf, const float *p)
{
	const float		*n = surf->plane->normal;
	qboolean		left = false, right = false;
	int				i;

	for (i = 0; i < surf->numedges; i++)
	{
		const int		e = world->surfedges[surf->firstedge + i];
		const medge_t	*edge = &world->edges[e >= 0 ? e : -e];
		const float		*a = world->vertexes[edge->v[e >= 0 ? 0 : 1]].position;
		const float		*b = world->vertexes[edge->v[e >= 0 ? 1 : 0]].position;
		vec3_t			along, out, to;
		float			side, slack;

		VectorSubtract (b, a, along);
		VectorSubtract (p, a, to);
		CrossProduct (along, n, out);
		side = DotProduct (out, to);
		slack = 0.5f * VectorLength (along);
		left = left || side < -slack;
		right = right || side > slack;
		if (left && right)
			return false;
	}
	return true;
}
