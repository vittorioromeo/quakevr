// QVR: vr_world_fragments, a debug tool (Debug > Profiling and Memory).
// Moved out of r_world.c, which includes this file at the same place (one translation unit: the
// same statics). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
R_WorldFragments_f

QVR: vr_world_fragments [passes] (a debug tool: Debug > Profiling and Memory): over the next passes (16) of the opaque
world and brush models, the fragments their depth pre-pass and their shading pass run the fragment shader on
(pipeline statistics), and the shading pass's kept ones (samples passed): shaded over kept is the shading wasted on
hidden pixels (whether the depth-writing programs still reject them early: vr_parallax_depth_write). The counts come
some frames later: the line is printed when the last one is there.
=============
*/
#define WORLDFRAGMENTS_PENDING 64 // passes drawn whose counts aren't there yet: some frames of them
typedef struct
{
	qvk_query	invocations, samples;	// fragment shader invocations; samples passed (0: a pre-pass)
} worldfragments_pass_t;
typedef struct
{
	int		left, passes;
	double	prepass, shaded, kept;
	int		splits;			// the passes drawn split (R_PlanSolid)
	int		pdo;
	float	splitat;
	worldfragments_pass_t	pending[WORLDFRAGMENTS_PENDING];
	int		numpending;
} worldfragments_t;
static worldfragments_t worldfragments; // seat-shared: a debug tool's

void R_WorldFragments_f (void)
{
	memset (&worldfragments, 0, sizeof (worldfragments));
	worldfragments.left = Cmd_Argc () > 1 ? q_max (1, atoi (Cmd_Argv (1))) : 16;
	Con_Printf ("vr_world_fragments: counting the next %d opaque world passes\n", worldfragments.left);
}

// Before a view's world: the counts that are there now, and the line once all of them are.
static void R_WorldFragmentsRead (void)
{
	int i, kept = 0;
	if (!worldfragments.numpending)
		return;
	for (i = 0; i < worldfragments.numpending; i++)
	{
		const worldfragments_pass_t p = worldfragments.pending[i];
		uint64_t invocations[4], samples[4] = {0};
		if (!qvk_query_done (p.invocations, invocations) || (p.samples.id && !qvk_query_done (p.samples, samples)))
		{
			worldfragments.pending[kept++] = p;
			continue;
		}
		if (!p.samples.id)
		{
			worldfragments.prepass += (double) invocations[2];
			continue;
		}
		worldfragments.shaded += (double) invocations[2];
		worldfragments.kept += (double) samples[0];
		worldfragments.passes++;
	}
	worldfragments.numpending = kept;
	if (kept || worldfragments.left > 0 || !worldfragments.passes)
		return;
	Con_Printf ("vr_world_fragments: %d passes (pdo %d, split %d at %.0f): a pass's pre-pass shaded %.0f, "
		"shading shaded %.0f, kept %.0f: shaded/kept %.3f\n", worldfragments.passes, worldfragments.pdo,
		worldfragments.splits, worldfragments.splitat,
		worldfragments.prepass / worldfragments.passes,
		worldfragments.shaded / worldfragments.passes, worldfragments.kept / worldfragments.passes,
		worldfragments.shaded / q_max (worldfragments.kept, 1.0));
	memset (&worldfragments, 0, sizeof (worldfragments));
}

static void R_WorldFragmentsBegin (qvk_cmd *c, bool shading)
{
	worldfragments_pass_t *p = &worldfragments.pending[worldfragments.numpending];
	if (worldfragments.left <= 0 || worldfragments.numpending == WORLDFRAGMENTS_PENDING)
		return;
	p->invocations = qvk_query_begin (c, QVK_Q_STATS, "world fragments");
	p->samples = shading ? qvk_query_begin (c, QVK_Q_SAMPLES, "world samples") : (qvk_query) {0};
}

static void R_WorldFragmentsEnd (qvk_cmd *c, bool shading)
{
	const worldfragments_pass_t *p = &worldfragments.pending[worldfragments.numpending];
	if (worldfragments.left <= 0 || worldfragments.numpending == WORLDFRAGMENTS_PENDING)
		return;
	if (shading)
	{
		qvk_query_end (c, p->samples);
		worldfragments.left--;
		worldfragments.pdo = r_framedata.parallax2[3] > 0.f ? 1 : 0;
		worldfragments.splits += bplan.split ? (bplan.prepass ? 2 : 1) : 0; // (the pre-pass is split alike)
		worldfragments.splitat = r_framedata.parallax3[1];
	}
	qvk_query_end (c, p->invocations);
	worldfragments.numpending++;
}
