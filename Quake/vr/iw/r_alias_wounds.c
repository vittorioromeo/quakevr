// QVR: wounds painted on models (R_PaintAliasWounds: vr/vr_wounds.cpp).
// Included by r_alias.c. Not compiled on its own.

/*
=================
R_PaintAliasWounds -- QVR

Wounds painted on models (vr/vr_wounds.cpp): `e` as it is drawn this frame (its pose, its lerp, its place; a posed
skeleton's bones), drawn into the open pass (its wound mask's layer; the viewport: its region) laid out by its
skin's coordinates, with `numsplats` splats (five vec4 each: shaders/alias/wound_paint.frag). The caller
supplies the wash state, NULL to paint (the larger of the mask and the splat). Its first surface only (the one its mask is for),
and a body's detailed head's mesh (VR_RangerHeadPaints: his texels in the body's head block). Your body as seen from
outside, with its head (VR_AliasWoundBonePoses: the eye views collapse it).
`side` 0 or 1: only that side of a mask kept per side (your body's: its left and middle, its right), -1 all of it.
Its triangles, then their edges as lines: a texel a triangle's edge crosses without covering its middle is painted too
(the skin is read there at the edges of its islands).
=================
*/
qboolean R_PaintAliasWounds (entity_t *e, int numsplats, const float *splats, int side, const qvk_state *as)
{
	aliashdr_t	*hdr, *surf;
	lerpdata_t	lerpdata;
	float		model_matrix[16];
	int			totalverts, numbones;
	const float	*bones;
	aliasdraw_t a = {0};
	qvk_block_wound_paint block = {0};
	int i;
	struct
	{
		aliasglobal_t global;
		aliasinstance_t inst;
	} data;

	a.c = R_OpenPass (NULL);
	if (!a.c || !e->model || e->model->type != mod_alias || numsplats <= 0)
		return false;
	hdr = (aliashdr_t *) Mod_Extradata (e->model);
	if (!hdr || hdr->poseverttype > PV_MD3)
		return false;

	R_SetupAliasFrame (e, hdr, &lerpdata);
	R_SetupEntityTransform (e, &lerpdata);
	if (lerpdata.pose1 == lerpdata.pose2)
		lerpdata.blend = 0.f;
	R_EntityMatrix (model_matrix, lerpdata.origin, lerpdata.angles, e->scale);
	VR_AliasPreTransform (e, model_matrix);
	ApplyTranslation (model_matrix, hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]);
	ApplyScale (model_matrix, hdr->scale[0], hdr->scale[1], hdr->scale[2]);
	VR_AliasPostTransform (e, model_matrix);

	for (surf = hdr, totalverts = 0; surf; surf = Mod_NextSurface (surf))
		totalverts += surf->numverts_vbo;

	memset (&data, 0, sizeof (data));
	MatrixTranspose4x3 (model_matrix, data.inst.worldmatrix);
	data.inst.alpha = 1.f;
	data.inst.pose1 = lerpdata.pose1;
	data.inst.pose2 = lerpdata.pose2;
	data.inst.blend = lerpdata.blend;
	if (hdr->poseverttype == PV_IQM)
	{
		data.inst.pose1 *= hdr->numbones;
		data.inst.pose2 *= hdr->numbones;
	}
	else
	{
		data.inst.pose1 *= totalverts;
		data.inst.pose2 *= totalverts;
	}
	data.inst.padding = VR_AliasZeroBlend (e, hdr, totalverts);
	data.inst.motion[0] = data.inst.motion[1] = -1; // QVR: (no temporal AA slots)
	VR_AliasWoundPaintSide (e, side, data.inst.vr.woundside);
	R_AliasSmoothInstance (e, hdr, &lerpdata, totalverts, &data.inst, 0, 1); // QVR: r_lerpmodels 3, as it is drawn

	block.NumSplats = q_min (numsplats, (int) (sizeof (block.Splats) / (5 * sizeof (float[4]))));
	memcpy (block.Splats, splats, (size_t) block.NumSplats * 5 * sizeof (float[4]));
	a.state = as ? *as : (qvk_state) {.blend = QVK_BLEND_MAX};
	a.state.program = QVK_WOUND_PAINT_AT (hdr->poseverttype);
	a.state.cull = QVK_CULL_NONE;
	a.d.state = &a.state;
	a.d.block = &block;
	a.d.blocksize = sizeof (block);
	a.d.storage = a.binds;
	a.d.numstorage = ALIASBIND_DENTS + 1;
	for (i = 0; i <= ALIASBIND_DENTS; i++)
		a.binds[i].slot = aliasslots[i];

	// Same mesh pool, poses and dequantisation as the eyes, with the head's bones intact.
	R_AliasMesh (e->model, hdr, hdr->poseverttype, &a);
	data.global.basevertex = a.d.base;
	numbones = hdr->poseverttype == PV_IQM ? VR_AliasWoundBonePoses (e, &bones) : 0;
	if (numbones)
		a.binds[ALIASBIND_POSES].r = qvk_upload (bones, (uint32_t) (sizeof (bonepose_t) * numbones));
	else if (hdr->poseverttype == PV_IQM)
		a.binds[ALIASBIND_POSES].r = (qvk_range) {e->model->meshvbo, (uint32_t) hdr->vboposeofs, (uint32_t) (sizeof (bonepose_t) * hdr->numbones * hdr->numposes)};
	else
		R_AliasPoses (e->model, hdr, hdr->poseverttype, &a, &data.global.posebase, &data.global.fracbase);
	VR_AnimSmoothBuffers (e, 1, &a.binds[ALIASBIND_REST].r, &a.binds[ALIASBIND_SWINGS].r);
	a.binds[ALIASBIND_DENTS].r = VR_DentRows ();
	a.binds[ALIASBIND_INSTANCES].r = qvk_upload (&data, sizeof (data));

	for (surf = hdr; surf; surf = Mod_NextSurface (surf))
	{
		if (surf != hdr && !VR_RangerHeadPaints (surf))
			continue;
		R_AliasDrawSurf (&a, surf);
		a.state.flags |= QVK_WIRE;
		R_AliasDrawSurf (&a, surf);
		a.state.flags &= ~QVK_WIRE;
	}
	return true;
}
