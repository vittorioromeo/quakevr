// QVR: a call's maps (R_BModelTextures, R_BModelCallTextures).
// Moved out of r_world.c, which includes this file at the same place (one translation unit: the
// same statics). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
R_BModelTextures -- QVR

A call's maps for texture `t` (NULL: white, showtris): the texture (NULL: none, the lightmap alone), its fullbright
(NULL: none), its normal map (or an external pack's, vr/vr_extmaps.cpp), its specular map (NULL: none); the external
maps' numbers in `extmat`; returns their call flags. R_BModelCallTextures: the four it draws with, none
missing.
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
