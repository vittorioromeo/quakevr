// QVR: vr_world_fragments, a debug tool (Debug > Profiling and Memory).
// Moved as it was out of r_world.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
R_WorldFragments_f

QVR: vr_world_fragments [passes] (a debug tool: Debug > Profiling and Memory): over the next passes (16) of the opaque
world and brush models, the fragments their depth pre-pass and their shading pass run the fragment shader on
(pipeline statistics), and the shading pass's kept ones (samples passed): shaded over kept is the shading wasted on
hidden pixels (whether the depth-writing programs still reject them early: vr_parallax_depth_write). Each
pass's counts are read at once (a stall: for measuring counts, not times).
=============
*/
#define QVR_GL_FRAGMENT_SHADER_INVOCATIONS 0x82F4 // GL 4.6 / ARB_pipeline_statistics_query
typedef struct
{
	int		left, passes;
	GLuint	queries[2];		// fragment shader invocations, samples passed
	double	prepass, shaded, kept;
	int		splits;			// the passes drawn split (R_DrawSolidSplit)
} worldfragments_t;
static worldfragments_t worldfragments;

void R_WorldFragments_f (void)
{
	if (VR_GLESCompat ())
	{
		Con_Printf ("vr_world_fragments: not under -glescompat (OpenGL ES has no pipeline statistics or sample counts)\n");
		return;
	}
	if (worldfragments.queries[0])
		GL_DeleteQueriesFunc (2, worldfragments.queries);
	memset (&worldfragments, 0, sizeof (worldfragments));
	GL_GenQueriesFunc (2, worldfragments.queries);
	worldfragments.left = Cmd_Argc () > 1 ? q_max (1, atoi (Cmd_Argv (1))) : 16;
	Con_Printf ("vr_world_fragments: counting the next %d opaque world passes\n", worldfragments.left);
}

static void R_WorldFragmentsBegin (qboolean shading)
{
	if (worldfragments.left <= 0)
		return;
	GL_BeginQueryFunc (QVR_GL_FRAGMENT_SHADER_INVOCATIONS, worldfragments.queries[0]);
	if (shading)
		GL_BeginQueryFunc (GL_SAMPLES_PASSED, worldfragments.queries[1]);
}

static void R_WorldFragmentsEnd (qboolean shading)
{
	GLuint64 invocations = 0, samples = 0;
	if (worldfragments.left <= 0)
		return;
	GL_EndQueryFunc (QVR_GL_FRAGMENT_SHADER_INVOCATIONS);
	GL_GetQueryObjectui64vFunc (worldfragments.queries[0], GL_QUERY_RESULT, &invocations);
	if (!shading)
	{
		worldfragments.prepass += (double)invocations;
		return;
	}
	GL_EndQueryFunc (GL_SAMPLES_PASSED);
	GL_GetQueryObjectui64vFunc (worldfragments.queries[1], GL_QUERY_RESULT, &samples);
	worldfragments.shaded += (double)invocations;
	worldfragments.kept += (double)samples;
	worldfragments.passes++;
	if (--worldfragments.left > 0)
		return;
	Con_Printf ("vr_world_fragments: %d passes (pdo %d, split %d at %.0f): a pass's pre-pass shaded %.0f, "
		"shading shaded %.0f, kept %.0f: shaded/kept %.3f\n", worldfragments.passes, r_framedata.parallax2[3] > 0.f ? 1 : 0,
		worldfragments.splits, r_framedata.parallax3[1],
		worldfragments.prepass / worldfragments.passes,
		worldfragments.shaded / worldfragments.passes, worldfragments.kept / worldfragments.passes,
		worldfragments.shaded / q_max (worldfragments.kept, 1.0));
	GL_DeleteQueriesFunc (2, worldfragments.queries);
	worldfragments.queries[0] = worldfragments.queries[1] = 0;
}
