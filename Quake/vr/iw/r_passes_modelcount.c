// vr_model_fragments [passes] (a debug tool: Debug > Profiling and Memory): over the next passes (16) in which the opaque models
// draw, their GPU time, vertex shader runs, triangles, fragment shader runs and samples kept, a pass's average, in the console.
// Read back when the GPU is done, never waited for. Included by r_passes.c alone, whose DRAW calls it.
// On NVIDIA the fragment count behaves as the fragments rasterized, not those shaded (modeldiscard, ROUND28): only the GPU
// time shows what early depth rejection saves. On a tiler a time inside a pass means nothing: none is taken.

enum { MC_MOST = 256, MC_KINDS = 3 };

typedef struct
{
	int		  left, count, read; // passes still to count; counted; of those, read back
	bool	  timed;
	qvk_query queries[MC_MOST][MC_KINDS]; // time, shader statistics, samples
	double	  sum[5];
} modelcount_t;

static modelcount_t modelcount;

static void R_ModelFragments_f (void)
{
	memset (&modelcount, 0, sizeof (modelcount));
	modelcount.timed = !qvk_device ()->tiler;
	modelcount.left = CLAMP (1, Cmd_Argc () > 1 ? Q_atoi (Cmd_Argv (1)) : 16, MC_MOST);
	Con_Printf ("vr_model_fragments: counting the next %d opaque model passes\n", modelcount.left);
}

static void ModelCountBegin (qvk_cmd *c)
{
	qvk_query *q = modelcount.queries[modelcount.count];
	q[0] = modelcount.timed ? qvk_query_begin (c, QVK_Q_TIME, "model count: time") : (qvk_query) {0};
	q[1] = qvk_query_begin (c, QVK_Q_STATS, "model count: shaders");
	q[2] = qvk_query_begin (c, QVK_Q_SAMPLES, "model count: samples");
}

static void ModelCountEnd (qvk_cmd *c)
{
	qvk_query *q = modelcount.queries[modelcount.count++];
	qvk_query_end (c, q[2]);
	qvk_query_end (c, q[1]);
	qvk_query_end (c, q[0]);
	modelcount.left--;
}

static void ModelCountRead (void) // (once a view while any are out)
{
	uint64_t v[MC_KINDS][4];
	int		 k;
	double	 n;
	while (modelcount.read < modelcount.count)
	{
		for (k = 0; k < MC_KINDS; k++)
			if (!qvk_query_done (modelcount.queries[modelcount.read][k], v[k]))
				return;
		modelcount.sum[0] += (double) v[0][0] * 1e-6;
		for (k = 0; k < 3; k++)
			modelcount.sum[1 + k] += (double) v[1][k];
		modelcount.sum[4] += (double) v[2][0];
		modelcount.read++;
	}
	if (modelcount.left)
		return;
	n = modelcount.count;
	Con_Printf ("vr_model_fragments: %d passes; a pass's ms, vertices, triangles, fragments, samples kept: %.3f%s, %.0f, %.0f, %.0f, %.0f\n", modelcount.count, modelcount.sum[0] / n,
				modelcount.timed ? "" : " (no time inside a pass on this GPU)", modelcount.sum[1] / n, modelcount.sum[2] / n, modelcount.sum[3] / n, modelcount.sum[4] / n);
	modelcount.count = modelcount.read = 0;
}
