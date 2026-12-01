// QVR: FTE's hull trace (SV_FteHullCheck: after vkQuake's Q1BSP_RecursiveHullTrace).
// Moved as it was out of world.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==================
QVR: FTE's hull trace (after vkQuake world.c's Q1BSP_RecursiveHullTrace, default on since vkQuake 13b4b73a)

Quake's trace below splits a move at a point DIST_EPSILON short of each plane it crosses, so the halves overlap or
leave a gap, and asks the far child's contents at that point with a separate walk down the tree; an impact then backs
off in tenths of the move while the point is still in solid ("backup past 0"). FTE's recurses at the plane itself,
tests the far side with the same recursion (one precision for both), and puts the impact DIST_EPSILON off the hit
plane from the move's own start and end: no gaps between the halves (thin brushes, sharp corners: fewer moves that
slip through or stick), no second walk. Thread-safe like Quake's (vr_ledges.cpp traces on the job pool): its state is
the caller's. sv_fte_hulltrace 0: Quake's (to compare).
==================
*/
cvar_t sv_fte_hulltrace = {"sv_fte_hulltrace", "0", CVAR_NONE}; // QVR: 1 = FTE's hull trace, 0 = Quake's (default 0: the tests pass with 1, but it was 3-14% slower in SV_Physics in play: archive/ROUND25.md, "vkbench")

enum { rht_solid, rht_empty, rht_impact };

typedef struct
{
	vec3_t			start, end;
	mclipnode_t		*clipnodes;
	mplane_t		*planes;
} rhtctx_t;

static int SV_FteHullTrace (const rhtctx_t *ctx, int num, float p1f, float p2f, const vec3_t p1, const vec3_t p2, trace_t *trace)
{
	mclipnode_t	*node;
	mplane_t	*plane;
	float		t1, t2, midf;
	vec3_t		mid;
	int			side, rht, i;

reenter:
	if (num < 0)
	{	// a leaf
		if (num == CONTENTS_SOLID)
		{
			if (trace->allsolid)
				trace->startsolid = true;
			return rht_solid;
		}
		trace->allsolid = false;
		if (num == CONTENTS_EMPTY)
			trace->inopen = true;
		else
			trace->inwater = true;
		return rht_empty;
	}

	node = ctx->clipnodes + num;
	plane = ctx->planes + node->planenum;
	if (plane->type < 3)
	{
		t1 = p1[plane->type] - plane->dist;
		t2 = p2[plane->type] - plane->dist;
	}
	else
	{
		t1 = DoublePrecisionDotProduct (plane->normal, p1) - plane->dist;
		t2 = DoublePrecisionDotProduct (plane->normal, p2) - plane->dist;
	}

	// wholly on one side: on down that side
	if (t1 >= 0 && t2 >= 0)
	{
		num = node->children[0];
		goto reenter;
	}
	if (t1 < 0 && t2 < 0)
	{
		num = node->children[1];
		goto reenter;
	}

	// the crossing, from the whole move's ends (the same precision at every depth)
	if (plane->type < 3)
	{
		t1 = ctx->start[plane->type] - plane->dist;
		t2 = ctx->end[plane->type] - plane->dist;
	}
	else
	{
		t1 = DotProduct (plane->normal, ctx->start) - plane->dist;
		t2 = DotProduct (plane->normal, ctx->end) - plane->dist;
	}
	side = t1 < 0;
	midf = t1 / (t1 - t2);
	if (midf < p1f)
		midf = p1f;
	if (midf > p2f)
		midf = p2f;
	for (i = 0; i < 3; i++)
		mid[i] = ctx->start[i] + (ctx->end[i] - ctx->start[i]) * midf;

	rht = SV_FteHullTrace (ctx, node->children[side], p1f, midf, p1, mid, trace);
	if (rht != rht_empty && !trace->allsolid)
		return rht;
	rht = SV_FteHullTrace (ctx, node->children[side ^ 1], midf, p2f, mid, p2, trace);
	if (rht != rht_solid)
		return rht;

	// the far side is solid: the impact, on the plane facing the start
	if (side)
	{
		trace->plane.dist = -plane->dist;
		VectorSubtract (vec3_origin, plane->normal, trace->plane.normal);
	}
	else
	{
		trace->plane.dist = plane->dist;
		VectorCopy (plane->normal, trace->plane.normal);
	}
	t1 = DoublePrecisionDotProduct (trace->plane.normal, ctx->start) - trace->plane.dist;
	t2 = DoublePrecisionDotProduct (trace->plane.normal, ctx->end) - trace->plane.dist;
	midf = (t1 - DIST_EPSILON) / (t1 - t2);
	if (midf < 0.f)
		midf = 0.f;
	if (midf > 1.f)
		midf = 1.f;
	trace->fraction = midf;
	for (i = 0; i < 3; i++)
		trace->endpos[i] = ctx->start[i] + (ctx->end[i] - ctx->start[i]) * midf;
	return rht_impact;
}

static qboolean SV_QuakeHullCheck (hull_t *hull, int num, float p1f, float p2f, vec3_t p1, vec3_t p2, trace_t *trace);

// a whole move (fractions 0 to 1) by FTE's trace
static qboolean SV_FteHullCheck (hull_t *hull, int num, vec3_t p1, vec3_t p2, trace_t *trace)
{
	rhtctx_t ctx;
	if (p1[0] == p2[0] && p1[1] == p2[1] && p1[2] == p2[2])
	{	// a point crosses no plane
		int c = SV_HullPointContents (hull, num, p1);
		if (c == CONTENTS_SOLID)
			trace->startsolid = true;
		else
		{
			trace->allsolid = false;
			if (c == CONTENTS_EMPTY)
				trace->inopen = true;
			else
				trace->inwater = true;
		}
		return true;
	}
	VectorCopy (p1, ctx.start);
	VectorCopy (p2, ctx.end);
	ctx.clipnodes = hull->clipnodes;
	ctx.planes = hull->planes;
	return SV_FteHullTrace (&ctx, num, 0.f, 1.f, p1, p2, trace) != rht_impact;
}
