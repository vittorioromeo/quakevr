// QVR: the liquids' wave mesh (R_PlanLiquidMesh: vr/vr_water.cpp).
// Moved out of r_world.c, which includes this file at the same place (one translation unit: the
// same statics). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
R_RisenWorldInstance

The world's instance `z` units higher: a flood's surface that rises or drains (zOffset) moves as a whole, so that its height
changes with full colour, lighting, waves, refraction and shoreline foam. An instance of its own for each height, behind the
entities'. `insts`, `heights`: those made so far for this batch (count of them, the first the world's own).
=============
*/
#define LIQUID_RISES 65
static int R_RisenWorldInstance (float z, int insts[LIQUID_RISES], float heights[LIQUID_RISES], int *count)
{
	bmodel_gpu_instance_t *inst;
	int r;
	for (r = 0; r < *count; r++)
		if (heights[r] == z)
			return insts[r];
	if (*count == LIQUID_RISES || bplan.numinstances == (int) countof (bmodel_instances))
		return insts[0];
	inst = &bmodel_instances[bplan.numinstances];
	*inst = bmodel_instances[insts[0]];
	inst->mat[11] += z;
	inst->prevmat[11] += z;
	heights[*count] = z;
	return insts[(*count)++] = bplan.numinstances++;
}

/*
=============
R_PlanLiquidMesh

QVR: the world's liquids of this pass (translucent or not) from the geometric waves' mesh (vr/vr_water.cpp,
vr_water_geo_waves): its own vertex and index buffers, a pin per vertex (attribute 4) for the vertex shaders' swells. The
calls are Ironwail's (R_AddBModelCall), their commands the ranges of the faces seen this view (VR_WaterMarkVis), not the
GPU's culling's.
=============
*/
static void R_PlanLiquidMesh (bmodel_list_t list, qvk_state state, uint16_t oit, qboolean translucent)
{
	qmodel_t		*model = cl.worldmodel;
	entity_t		*worldent = &cl_entities[0];
	int				insts[LIQUID_RISES] = {0}; // (the world is the first of the entities: instance 0)
	float			heights[LIQUID_RISES] = {0.f};
	int				numheights = 1;
	bmodel_batch_t	*b;
	int				j, k, n;

	state.vertex = QVK_V_LIQUID;
	for (j = model->texofs[TEXTYPE_FIRSTLIQUID]; j < model->texofs[TEXTYPE_LASTLIQUID+1]; j++)
	{
		texture_t *t = model->textures[model->usedtextures[j]];
		const unsigned *ranges;
		const float *zoffsets;
		if ((R_WaterAlphaForEntityTextureType (worldent, t->type) < 1.f) != translucent)
			continue;
		n = VR_WaterMeshRanges (model->usedtextures[j], &ranges, &zoffsets);
		if (!n)
			continue;

		// All ranges of this texture use one material, even on a flood sheet. Each
		// indirect command still selects its own height with gl_InstanceIndex.
		b = R_BeginBatch (list, state);
		b->oit = oit;
		b->firstcmd = bplan.nummeshcmds;
		b->meshcmds = n;
		R_AddBModelCall (0, insts[0], 1, R_TextureAnimation (t, 0), false, worldent);
		bplan.meshcmds = (bmodel_draw_indirect_t *) R_PlanRoom (bplan.meshcmds, &bplan.maxmeshcmds, bplan.nummeshcmds + n, sizeof (bplan.meshcmds[0]));
		for (k = 0; k < n; k++)
		{
			const int inst = R_RisenWorldInstance (zoffsets[k], insts, heights, &numheights);
			bplan.meshcmds[bplan.nummeshcmds++] = (bmodel_draw_indirect_t) {.count = ranges[k * 2 + 1], .instanceCount = 1, .firstIndex = ranges[k * 2], .baseInstance = (uint32_t) inst};
		}
		R_EndBatch (b);
	}
}
