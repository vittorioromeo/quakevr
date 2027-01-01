// QVR: the opaque world's draws split (R_PlanParts, R_PlanSolid).
// Moved out of r_world.c, which includes this file at the same place (one translation unit: the
// same statics). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

static void R_AddBModelPassCalls (int from, int to, textype_t texbegin, textype_t texend, brushpass_t pass); // QVR

/*
=============
R_BModelMarkPart -- QVR

The batch for a brush model. Unmarked (1), marked (2), and when split further, carved (3). Marks include live ones
(the boxes made in the game, the map's own entities carved as the world: retro[3]), or a baked page on one of its faces.
A held prop's blood and the grab's glow count too: the program without the marks' code draws neither.
=============
*/
static int R_BModelMarkPart (const qmodel_t *model, int baseinst, int numinst)
{
	bool marked = false;
	int i;
	for (i = 0; i < numinst; i++)
	{
		const bmodel_gpu_instance_t *inst = &bmodel_instances[baseinst + i];
		if (r_litreuse.carved && inst->retro[3] == 2.f)
			return 3;
		marked |= inst->retro[3] > 0.f || inst->wound[0] > 0.f || inst->glow > 0.f;
	}
	return marked || VR_WorldModelMarked (model) ? 2 : 1;
}

/*
=============
R_PlanParts -- QVR

C4v (QUEST_OPTIMISATIONS.md 6zb): the batches of an opaque pass (the solids or the fences) with `state`, `depth` their
program in the depth pre-pass. Split by surface (r_world_litsplit, vr_gl_world_unlit 2) with its program the world's plain
one: the world's unlit surfaces (and the brush entities unless a light touches one) with its form without the lights' loop,
the lit ones with it. Split by the marks (R_WorldMarkSplit) with its program the unlit world's: likewise, the unmarked faces
and brush entities with its form without the marks' code. Else every call in one batch (the lit commands too: the cull
filled them).
=============
*/
// Dynamic lightmaps don't cover generated brush groups. Only split a pass
// that actually contains one of those groups.
static bool R_NeedsLitGroups (int from, int to)
{
	int i;
	if (bplan.groups != GROUPS_ALL || !VR_WorldGroupsLit ())
		return false;
	for (i = from; i < to; i++)
		if (VR_IsBrushGroup (bplan.ents[i]))
			return true;
	return false;
}

static void R_PlanParts (int from, int to, brushpass_t pass, qvk_state state, uint16_t depth)
{
	const textype_t	texbegin = pass == BP_ALPHATEST ? TEXTYPE_CUTOUT : (textype_t) 0;
	const textype_t	texend = pass == BP_ALPHATEST ? (textype_t) (TEXTYPE_CUTOUT + 1) : TEXTYPE_CUTOUT;
	const int		dither = R_WorldDither ();
	const uint16_t	program = state.program;
	uint16_t		first = 0; // the program of the first part of a split (0: none), `program` the second's
	int				k;

	if (r_world_litsplit >= 0)
	{
		if (pass == BP_ALPHATEST && program == QVK_WORLD_BOUGHS_AT (0, dither, 0, 0)) // (a tree's bough touched: vr/vr_treeboughs.cpp)
			first = QVK_WORLD_BOUGHS_AT (0, dither, 1, 0);
		else if (program == QVK_WORLD_AT (0, dither, pass == BP_ALPHATEST, 0))
			first = QVK_WORLD_UNLIT_AT (dither, pass == BP_ALPHATEST, 0);
	}
	else if (r_litreuse.marksplit && pass == BP_SOLID && // the marks' (R_WorldMarkSplit)
			 (program == QVK_WORLD_UNLIT_AT (dither, QVK_WORLD_UNLIT_MODE_SOLID, 0) || program == QVK_WORLD_UNLIT_DECAL_RETRO_AT (dither, 0)))
		first = QVK_WORLD_UNLIT_NOMARKS_AT (dither, 0);

	// The Quest's dynamic light texture covers the map's original faces. The
	// crater slots have no texels in it. Draw just those pieces with the usual
	// lights loop so a torch or flashlight still lights the edge of a hole.
	const bool litgroups = (pass == BP_ALPHATEST || r_framedata.parallax2[3] <= 0.f) && R_NeedsLitGroups (from, to);
	const bool carved = first && pass == BP_SOLID && r_litreuse.carved;
	const int last = first ? 2 + carved : 0;
	for (k = first ? 1 : 0; k <= last + litgroups; k++)
	{
		bmodel_batch_t *b;
		if (litgroups)
			bplan.groups = k > last ? GROUPS_ONLY : GROUPS_SKIP;
		state.program = k > last ? R_ChooseBModelProgram (false, pass == BP_ALPHATEST, false) : k == 1 ? first : program;
		b = R_BeginBatch (BL_OPAQUE, state);
		b->depth = depth;
		b->solid = pass == BP_SOLID;
		b->uncarved = k > last || (carved && k != 3);
		bplan.part = k > last ? 0 : k;
		R_AddBModelPassCalls (from, to, texbegin, texend, pass);
		bplan.part = 0;
		R_EndBatch (b);
	}
	if (litgroups)
		bplan.groups = GROUPS_ALL;
}

/*
=============
R_PlanSolid

QVR: the opaque world and brush models, with their depth pre-pass: the same calls, depth only, so that their costly shading
(parallax, bumps, the lights' shadows) runs once a pixel, for the nearest surface only, not for the ones drawn over later.
The vertex shader's gl_Position is invariant: the same depths, which the shading pass then passes. Not on a tiler: there it
costs more than it saves (0.15-0.74 ms of the GPU in the hub, ROUND28 "questprepass"), but for the parallax depth write,
whose shading is bounded by its depths.

With the parallax depth write (vr_parallax_depth_write) they are split three ways, one program writing gl_FragDepth, the
other not. The NVIDIA driver runs every fragment of a program that writes gl_FragDepth (no early depth test, whatever its
layout), so the pre-pass's depth saved it nothing and the costly shading ran on every hidden pixel too (2.5-3.2x the pixels
kept in ad_tfuma; archive/ROUND22.md, "Parallax depth write's cost"). Here only the textures with relief (extmat[3] > 0),
nearer than Parallax3.y in view depth (clip plane 2, the world's vertex shader), go to that program; the same textures
further away, and the textures without relief, to the flat one, whose fragments are still rejected early. The picture is the
same: further than the parallax's reach and without relief, the relief's program writes the surface's own depth too.
Parallax3.y 0 (no split): all to the relief's program, as before.
=============
*/
static void R_PlanSolidPass (int count)
{
	const bool		pdo = r_framedata.parallax2[3] > 0.f;
	const uint16_t	relief = R_ChooseBModelProgram (false, false, pdo);
	const uint16_t	flat = r_framedata.parallax3[1] > 0.f ? R_ChooseBModelProgram (false, false, false) : relief;
	// while the carved world has boxes (vr/vr_geomod_draw.cpp) the pre-pass discards the world's own fragments in them too, else
	// their depth keeps the crater occluded; a world's first frame too (grassblast: the pipeline's first use behind the loading screen)
	const int		holes = VR_GeomodBoxesCount () + VR_GeomodHolesWarm (cl.worldmodel, r_framecount);
	const uint16_t	flatdepth = !bplan.prepass ? 0 : holes > 0 ? QVK_WORLD_DEPTH_HOLES_AT (0) : QVK_WORLD_DEPTH_AT (0);
	const uint16_t	reliefdepth = bplan.prepass && pdo ? QVK_WORLD_DEPTH_PDO_AT (0) : flatdepth;
	qvk_state		state = R_BModelState (relief, VR_PermDecalsOn () ? QVK_V_WORLD_DECALS : QVK_V_WORLD, false); // (the permanent decals' layer: vr/vr_permdecals.cpp)
	bmodel_batch_t	*b;

	r_world_solid_program = relief;
	state.planes = 1 << 1; // a teleporter's half
	if (relief == flat)
	{
		R_PlanParts (0, count, BP_SOLID, state, reliefdepth);
		return;
	}

	bplan.split = true;
	state.planes |= 1 << 2;
	bplan.relief = 1;
	b = R_BeginBatch (BL_OPAQUE, state); // the relief, near
	b->depth = reliefdepth;
	b->solid = true;
	R_AddBModelPassCalls (0, count, (textype_t) 0, TEXTYPE_CUTOUT, BP_SOLID);
	b = R_EndBatch (b);
	if (b) // the relief, far: the same calls
	{
		const int first = b->first, calls = b->count;
		state.program = flat;
		b = R_BeginBatch (BL_OPAQUE, state);
		b->depth = flatdepth;
		b->solid = true;
		b->first = first;
		b->count = calls;
	}
	state.planes = 1 << 1;
	state.program = flat;
	bplan.relief = 2;
	b = R_BeginBatch (BL_OPAQUE, state); // no relief
	b->depth = flatdepth;
	b->solid = true;
	R_AddBModelPassCalls (0, count, (textype_t) 0, TEXTYPE_CUTOUT, BP_SOLID);
	R_EndBatch (b);
	bplan.relief = 0;
}

static void R_PlanSolid (int count)
{
	// The PDO program already evaluates lights. Its distant and flat draws
	// use the ordinary program, which may omit them for the lightmapped world.
	if (r_framedata.parallax2[3] > 0.f && r_framedata.parallax3[1] > 0.f && R_NeedsLitGroups (0, count))
	{
		bplan.groups = GROUPS_SKIP;
		R_PlanSolidPass (count);
		bplan.groups = GROUPS_ONLY;
		R_PlanSolidPass (count);
		bplan.groups = GROUPS_ALL;
	}
	else
		R_PlanSolidPass (count);
}

/*
=============
R_PlanFences -- QVR
=============
*/
static void R_PlanFences (int count)
{
	qvk_state state = R_BModelState (R_ChooseBModelProgram (false, true, false), VR_TreeSwayOn () ? QVK_V_WORLD_WIND : QVK_V_WORLD, false); // (the boughs' roots: vr/vr_treesway.cpp)
	state.planes = 1 << 1;
	if (VR_AlphaToCoverage ()) // their edges by alpha to coverage (vr_alpha_coverage, MSAA)
		state.flags |= QVK_COVERAGE;
	R_PlanParts (0, count, BP_ALPHATEST, state, 0);
}

/*
=============
R_PlanTranslucentPass -- QVR

The solid or fence textures of translucent entities; blended or into the OIT targets, as the view has it when they are drawn.
=============
*/
static void R_PlanTranslucentPass (int from, int to, brushpass_t pass)
{
	const bool		fence = pass == BP_ALPHATEST;
	const qvk_vertex vertex = fence ? VR_TreeSwayOn () ? QVK_V_WORLD_WIND : QVK_V_WORLD : VR_PermDecalsOn () ? QVK_V_WORLD_DECALS : QVK_V_WORLD;
	bmodel_batch_t	*b = R_BeginBatch (BL_TRANSLUCENT, R_BModelState (R_ChooseBModelProgram (false, fence, false), vertex, true));
	b->oit = R_ChooseBModelProgram (true, fence, false);
	b->state.planes = 1 << 1;
	R_AddBModelPassCalls (from, to, fence ? TEXTYPE_CUTOUT : (textype_t) 0, fence ? (textype_t) (TEXTYPE_CUTOUT + 1) : TEXTYPE_CUTOUT, pass);
	R_EndBatch (b);
}
