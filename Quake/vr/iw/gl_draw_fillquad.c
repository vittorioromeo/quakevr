// QVR: any four-cornered shape filled (flatscreen play's hit markers).
// Moved as it was out of gl_draw.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
Draw_FillQuad -- QVR

Fills any four-cornered shape (xy: 4 corners, x then y, in order round it) with a single color: flatscreen play's hit marks
=============
*/
void Draw_FillQuad (const float *xy, const float *rgb, float alpha)
{
	guivertex_t *verts;
	int i;

	if (alpha <= 0.f)
		return;

	Draw_PushCanvasColor (rgb[0], rgb[1], rgb[2], alpha);
	Draw_SetTexture (whitetexture);

	verts = Draw_AllocQuad ();
	for (i = 0; i < 4; i++)
		Draw_SetVertex (verts++, xy[i*2], xy[i*2+1], 0.f, 0.f);

	Draw_PopCanvasColor ();
}

