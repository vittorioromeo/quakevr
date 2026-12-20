// QVR: C4v's segments (R_BModelCallsSegment); a call's maps (R_BModelTextures, R_BModelCallTextures).
// Moved as it was out of r_world.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
R_BModelCallsSegment -- QVR

C4v: the calls added from here on drawn with `program` in the same flush (one gather: on a tiler a compute pass
between draws may end the render pass).
=============
*/
static void R_BModelCallsSegment (GLuint program)
{
	if (program == bmodel_batch_program && bmodel_seg_first < 0)
		return;
	bmodel_seg_first = num_bmodel_calls;
	bmodel_seg_program = program;
}

/*
=============
R_BModelTextures -- QVR

A call's maps for texture `t` (NULL: white, showtris): the texture (NULL: none, the lightmap alone), its fullbright
(NULL: none), its normal map (or an external pack's, vr/vr_extmaps.cpp), its specular map (NULL: none); the external
maps' numbers in `extmat`; returns their call flags. R_BModelCallTextures: the four the bound path binds.
=============
*/
static unsigned R_BModelTextures (texture_t *t, gltexture_t **tx, gltexture_t **fb, gltexture_t **nm, gltexture_t **spec, float extmat[4])
{
	unsigned extflags;
	if (t)
	{
		*tx = t->gltexture;
		*fb = t->fullbright;
		if (r_lightmap_cheatsafe)
			*tx = *fb = NULL;
		if (!gl_fullbrights.value && t->type != TEXTYPE_SKY)
			*fb = NULL;
	}
	else
	{
		*tx = *fb = whitetexture;
	}
	*nm = TexMgr_NormalMap (*tx); // QVR: or an external pack's, its specular map, its glow hidden (vr/vr_extmaps.cpp)
	extflags = VR_ExtMapsCall (*tx && t ? t : NULL, nm, spec, fb, extmat);
	VR_PBRStrength (*nm, &extmat[0], &extmat[3]); // QVR: independent component provenance after authored pack selection
	if (TexMgr_NormalMapWaterOnly (*nm)) // QVR: a sharp texture's heights are the wet ground's alone: no parallax on it
		extmat[3] = 0.f;
	return extflags;
}

void R_BModelCallTextures (texture_t *t, gltexture_t *out[4])
{
	gltexture_t *tx, *fb, *nm, *spec;
	float extmat[4];
	R_BModelTextures (t, &tx, &fb, &nm, &spec, extmat);
	out[0] = tx ? tx : greytexture;
	out[1] = fb ? fb : blacktexture;
	out[2] = nm;
	out[3] = spec ? spec : whitetexture;
}
