// QVR: the opaque world's draws split (R_AddBModelPassCallsSplit, R_DrawSolidSplit).
// Moved as it was out of r_world.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

static void R_AddBModelPassCalls (entity_t **ents, int count, textype_t texbegin, textype_t texend, brushpass_t pass); // QVR

/*
=============
R_AddBModelPassCallsSplit -- QVR

C4v (QUEST_OPTIMISATIONS.md 6zb): the pass's calls, after R_ResetBModelCalls (program). Split by surface (r_world_litsplit,
the ES profile's vr_gl_world_unlit 2) with `program` the world's plain one: the world's unlit surfaces (and the brush
entities unless a light touches one) with its form without the lights' loop, the lit ones with `program`, in one
flush. Else every call with `program` (the lit commands too: the cull filled them). Split by the marks (R_WorldMarkSplit)
with `program` the unlit world's: likewise, the unmarked faces and brush entities with its form without the marks' code.
=============
*/
static void R_AddBModelPassCallsSplit (entity_t **ents, int count, textype_t texbegin, textype_t texend, brushpass_t pass, GLuint program);

/*
=============
R_BModelMarked -- QVR

Whether a mark can show on a batch of brush entities (instances filled from `baseinst` on): those that take the live ones
(the boxes made in the game, the map's own entities carved as the world: retro[3]), or a baked page on one of its faces.
=============
*/
static qboolean R_BModelMarked (const qmodel_t *model, int baseinst, int numinst)
{
	int i;
	for (i = 0; i < numinst; i++)
		if (bmodel_instances[baseinst + i].retro[3] > 0.f)
			return true;
	return VR_WorldModelMarked (model) != 0;
}

static void R_AddBModelPassCallsSplit (entity_t **ents, int count, textype_t texbegin, textype_t texend, brushpass_t pass, GLuint program)
{
	int dither, alphatest = pass == BP_ALPHATEST;
	GLuint first = 0; // the program of the first part of a split (0: none), `program` the second's
	if (r_world_litsplit >= 0 && (pass == BP_SOLID || pass == BP_ALPHATEST))
	{
		GLuint plain, unlit;
		dither = R_WorldDither ();
		plain = glprogs.world[0][dither][alphatest];
		unlit = glprogs.world_unlit[dither][alphatest];
		if (alphatest && program == glprogs.world_boughs[0][dither][0]) // (a tree's bough touched: vr/vr_treeboughs.cpp)
		{
			plain = program;
			unlit = unlit ? GL_WorldBoughsProgram (0, dither, 1) : 0;
		}
		if (program == plain)
			first = unlit;
	}
	else if (r_litreuse.marksplit && pass == BP_SOLID) // the marks' (R_WorldMarkSplit)
	{
		dither = R_WorldDither ();
		if (program == glprogs.world_unlit[dither][0] || program == glprogs.world_unlit_decal_retro[dither])
			first = GL_WorldUnlitNoMarksProgram (dither);
	}
	if (first && num_bmodel_calls == 0)
	{
		bmodel_batch_program = first;
		bmodel_lit_mode = 1;
		R_AddBModelPassCalls (ents, count, texbegin, texend, pass);
		R_BModelCallsSegment (program);
		bmodel_lit_mode = 2;
		R_AddBModelPassCalls (ents, count, texbegin, texend, pass);
		bmodel_lit_mode = 0;
		return;
	}
	R_AddBModelPassCalls (ents, count, texbegin, texend, pass);
}

/*
=============
R_DrawSolidSplit

QVR: the opaque world's draws with the parallax depth write (vr_parallax_depth_write) split three ways, `reliefprog`
writing gl_FragDepth, `flatprog` not. This NVIDIA driver runs every fragment of a program that writes gl_FragDepth
(no early depth test, whatever its layout), so the pre-pass's depth saved it nothing and the costly shading ran on
every hidden pixel too (2.5-3.2x the pixels kept in ad_tfuma; archive/ROUND22.md, "Parallax depth write's cost"). Here only
the textures with relief (extmat[3] > 0), nearer than Parallax3.y in view depth (GL_CLIP_DISTANCE2, the world vertex
shader), go to `reliefprog`; the same textures further away, and the textures without relief, to `flatprog`, whose
fragments the driver still rejects early. The picture is the same: further than the parallax's reach and without
relief, `reliefprog` writes the surface's own depth too. Parallax3.y 0 (no split): all to `reliefprog`, as before.
=============
*/
static void R_DrawSolidSplit (entity_t **ents, int count, textype_t texbegin, textype_t texend, GLuint reliefprog, GLuint flatprog)
{
	if (r_framedata.parallax3[1] <= 0.f || reliefprog == flatprog)
	{
		R_ResetBModelCalls (reliefprog);
		R_AddBModelPassCallsSplit (ents, count, texbegin, texend, BP_SOLID, reliefprog); // QVR: (C4v)
		R_FlushBModelCalls ();
		return;
	}
	if (worldfragments.left > 0) // (vr_world_fragments)
		worldfragments.splits++;
	glEnable (GL_CLIP_DISTANCE2);
	bmodel_relief_filter = 1;
	R_ResetBModelCalls (reliefprog); // the relief, near
	R_AddBModelPassCalls (ents, count, texbegin, texend, BP_SOLID);
	R_FlushBModelCalls ();
	R_ResetBModelCalls (flatprog); // the relief, far
	R_AddBModelPassCalls (ents, count, texbegin, texend, BP_SOLID);
	R_FlushBModelCalls ();
	glDisable (GL_CLIP_DISTANCE2);
	bmodel_relief_filter = 2;
	R_ResetBModelCalls (flatprog); // no relief
	R_AddBModelPassCalls (ents, count, texbegin, texend, BP_SOLID);
	R_FlushBModelCalls ();
	bmodel_relief_filter = 0;
}
