// QVR: vr_world_fragments and vr_world_culled, debug tools (Debug > Profiling and Memory).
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

/*
=============
R_WorldCulled_f, R_WorldCulledView

QVR: vr_world_culled <file> [frames] (a debug tool: the Vulkan port's check): of each view of the next frame (or frames),
what its cull left of the map's commands: a line a view, then a line a command with its indices. The same numbers as those
that the OpenGL game's culls left in its command buffer (vr_dump buffer "bmodel indirect cmds").
=============
*/
static struct { char file[MAX_OSPATH]; int left; uint64_t frame; } worldculled; // seat-shared: a debug tool's

void R_WorldCulled_f (void)
{
	FILE *f;
	if (Cmd_Argc () < 2)
	{
		Con_Printf ("vr_world_culled: the opaque world drew last with \"%s\"; %d calls, pre-pass %d\n",
			R_WorldSolidProgramName (), bplan.numcalls, (int) bplan.prepass);
		Con_Printf ("vr_world_culled <file> [frames]\n");
		return;
	}
	q_strlcpy (worldculled.file, Cmd_Argv (1), sizeof (worldculled.file));
	worldculled.left = Cmd_Argc () > 2 ? q_max (1, atoi (Cmd_Argv (2))) : 1;
	worldculled.frame = 0;
	f = Sys_fopen (worldculled.file, "w");
	if (f)
		fclose (f);
}

// Behind the view's cull (R_DispatchPlan): waits for the GPU.
static void R_WorldCulledView (void)
{
	const int				count = R_CulledCommands () + gl_bmodel_litcmd_count;
	bmodel_draw_indirect_t	*cmds;
	FILE					*f;
	int						i, merged = 0;

	if (!worldculled.left)
		return;
	if (worldculled.frame && worldculled.frame != qvk_frame_number () && --worldculled.left == 0)
	{
		Con_Printf ("vr_world_culled: written to %s\n", worldculled.file);
		return;
	}
	worldculled.frame = qvk_frame_number ();
	cmds = (bmodel_draw_indirect_t *) VR_HeapCalloc (q_max (count, 1), sizeof (cmds[0]));
	f = Sys_fopen (worldculled.file, "a");
	if (cmds && f && count && qvk_read_buffer (bplan.viewcmds, cmds))
	{
		for (i = 0; i < bplan.numbatches; i++)
			merged += bplan.batches[i].mergeditems;
		fprintf (f, "view frame %llu view %d commands %d lit %d calls %d batches %d merged %d\n", (unsigned long long) worldculled.frame, bcull.views, R_CulledCommands (), gl_bmodel_litcmd_count,
			bplan.numcalls, bplan.numbatches, merged);
		for (i = 0; i < count; i++)
			fprintf (f, "%d %u\n", i < R_CulledCommands () ? i : i - R_CulledCommands () + gl_bmodel_litcmd_first, cmds[i].count);
	}
	if (f)
		fclose (f);
	VR_HeapFree (cmds);
}
