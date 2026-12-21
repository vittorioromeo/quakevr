// QVR: wounds painted on models (R_PaintAliasWounds: vr/vr_wounds.cpp).
// Moved as it was out of r_alias.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=================
R_PaintAliasWounds -- QVR

Wounds painted on models (vr/vr_wounds.cpp): `e` as it is drawn this frame (its pose, its lerp, its place; a posed
skeleton's bones), drawn into the bound framebuffer (its wound mask's layer; the viewport: its region) laid out by its
skin's coordinates, with `numsplats` splats (five vec4 each: gl_shaders.h's wound_paint_fragment_shader). The caller
sets the blending (the most of what is there and what is painted). Its first surface only (the one its mask is for),
and a body's detailed head's mesh (VR_RangerHeadPaints: his texels in the body's head block). Your body as seen from
outside, with its head (VR_AliasWoundBonePoses: the eye views collapse it).
`side` 0 or 1: only that side of a mask kept per side (your body's: its left and middle, its right), -1 all of it.
Its triangles, then their edges as lines: a texel a triangle's edge crosses without covering its middle is painted too
(the skin is read there at the edges of its islands).
=================
*/
qboolean R_PaintAliasWounds (entity_t *e, int numsplats, const float *splats, int side)
{
	aliashdr_t	*hdr, *surf;
	lerpdata_t	lerpdata;
	float		model_matrix[16];
	int			totalverts, numbones;
	const float	*bones;
	GLuint		buf, bonebuf;
	GLbyte		*ofs, *boneofs;
	GLuint		buffers[2];
	GLintptr	offsets[2];
	GLsizeiptr	sizes[2];
	struct
	{
		float	matviewproj[16];
		vec3_t	eyepos;
		float	_pad;
		vec4_t	fog;
		float	dither;
		float	_padding[3];
		int		basevertex; // QVR (questopt5-12): BatchBaseVertex (0: drawn by its pool offsets, as before)
		unsigned	posebase, fracbase; // QVR (questopt5-12): BatchPoseBase, BatchFracBase (the whole pool bound)
		int		_basepad;
		aliasinstance_t inst;
	} data;

	if (!e->model || e->model->type != mod_alias || numsplats <= 0)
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
	data.matviewproj[0] = data.matviewproj[5] = data.matviewproj[10] = data.matviewproj[15] = 1.f; // unused: the skin's layout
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

	GL_UseProgram (glprogs.woundpaint[hdr->poseverttype]);
	GL_SetState (GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS (hdr->poseverttype == PV_IQM ? 5 : 1));
	GL_Upload (GL_SHADER_STORAGE_BUFFER, &data, sizeof (data), &buf, &ofs);

	buffers[0] = buf;
	offsets[0] = (GLintptr) ofs;
	sizes[0] = sizeof (data);
	numbones = hdr->poseverttype == PV_IQM ? VR_AliasWoundBonePoses (e, &bones) : 0; // QVR: your body with its head
	if (numbones)
	{
		GL_Upload (GL_SHADER_STORAGE_BUFFER, bones, sizeof (bonepose_t) * numbones, &bonebuf, &boneofs);
		buffers[1] = bonebuf; offsets[1] = (GLintptr) boneofs; sizes[1] = sizeof (bonepose_t) * numbones;
	}
	else if (hdr->poseverttype == PV_IQM)
	{
		buffers[1] = e->model->meshvbo; offsets[1] = hdr->vboposeofs; sizes[1] = sizeof (bonepose_t) * hdr->numbones * hdr->numposes;
	}
	else if (hdr->poseverttype == PV_MD3)
	{
		buffers[1] = e->model->meshvbo; offsets[1] = hdr->vbovertofs; sizes[1] = sizeof (md3pose_t) * totalverts * hdr->numposes;
	}
	else
	{
		buffers[1] = e->model->meshvbo; offsets[1] = hdr->vbovertofs; sizes[1] = sizeof (meshxyz_t) * totalverts * hdr->numposes;
	}

	GL_BindBuffer (GL_ARRAY_BUFFER, e->model->meshvbo);
	GL_BindBuffer (GL_ELEMENT_ARRAY_BUFFER, e->model->meshindexesvbo);
	GL_BindBuffersRange (GL_SHADER_STORAGE_BUFFER, 1, 2, buffers, offsets, sizes);
	if (hdr->poseverttype == PV_QUAKE1) // QVR: the dequantised offsets (PoseFrac: vr/vr_mdldequant.cpp)
		GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 11, e->model->meshvbo, hdr->vbofracofs, sizeof (unsigned) * totalverts * hdr->numposes);
	VR_AnimSmoothBind (e, 1); // QVR: r_lerpmodels 3's swings (its rig: the rest pose, the bones)
	VR_DentBind (); // QVR: the flesh dents (Dents: vr/vr_dents.cpp)
	VR_BarrelMaskBind (); // QVR: hot barrels' masks (BarrelMasks: vr/vr_barrelmask.cpp)
	VR_HumlookBind (); // QVR: the armed humanoids' recolour masks (HumMasks: vr/vr_humlook.cpp)
	if (hdr->poseverttype == PV_IQM)
	{
		GL_VertexAttribPointerFunc (0, 3, GL_FLOAT, GL_FALSE, sizeof (iqmvert_t), (void*)(hdr->vbovertofs + offsetof (iqmvert_t, xyz)));
		GL_VertexAttribPointerFunc (1, 4, GL_BYTE, GL_TRUE, sizeof (iqmvert_t), (void*)(hdr->vbovertofs + offsetof (iqmvert_t, norm)));
		GL_VertexAttribPointerFunc (2, 2, GL_FLOAT, GL_FALSE, sizeof (iqmvert_t), (void*)(hdr->vbovertofs + offsetof (iqmvert_t, st)));
		GL_VertexAttribPointerFunc (3, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof (iqmvert_t), (void*)(hdr->vbovertofs + offsetof (iqmvert_t, weight)));
		GL_VertexAttribIPointerFunc (4, 4, GL_UNSIGNED_BYTE, sizeof (iqmvert_t), (void*)(hdr->vbovertofs + offsetof (iqmvert_t, idx)));
	}
	else
	{
		GL_VertexAttribPointerFunc (0, 2, GL_FLOAT, GL_FALSE, sizeof (meshst_t), (void*)hdr->vbostofs);
	}

	GL_Uniform1iFunc (0, numsplats);
	GL_Uniform4fvFunc (1, numsplats * 5, splats);

	for (surf = hdr; surf; surf = Mod_NextSurface (surf)) // QVR: and the body's detailed head's mesh (its texels the body's head block's)
	{
		if (surf != hdr && !VR_RangerHeadPaints (surf))
			continue;
		GL_DrawElementsInstancedFunc (GL_TRIANGLES, surf->numindexes, GL_UNSIGNED_SHORT, (void*)surf->eboofs, 1);
		if (VR_GLPolygonMode (GL_LINE)) // QVR: ES has no lines mode: there the same triangles again painted nothing new (astraquest)
		{
			GL_DrawElementsInstancedFunc (GL_TRIANGLES, surf->numindexes, GL_UNSIGNED_SHORT, (void*)surf->eboofs, 1);
			VR_GLPolygonMode (GL_FILL);
		}
	}
	return true;
}
