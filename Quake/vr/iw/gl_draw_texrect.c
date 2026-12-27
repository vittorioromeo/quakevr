// QVR: a texture drawn whole over a rectangle (the wrist gadget's Doom screen).
// Moved as it was out of gl_draw.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
Draw_TextureRect -- QVR: a texture of the texture manager drawn whole over a rectangle (the wrist gadget's Doom screen:
vr_gfx_gl.cpp draw2D::picture)
=============
*/
void Draw_TextureRect (float x, float y, float w, float h, gltexture_t *tex, float alpha)
{
	guivertex_t	*verts;

	if (!tex || alpha <= 0.0f)
		return;
	Draw_SetTexture (tex);
	Draw_PushCanvasColor (1.f, 1.f, 1.f, alpha);
	verts = Draw_AllocQuad ();
	Draw_SetVertex (verts++, x,   y,   0.f, 0.f);
	Draw_SetVertex (verts++, x+w, y,   1.f, 0.f);
	Draw_SetVertex (verts++, x+w, y+h, 1.f, 1.f);
	Draw_SetVertex (verts++, x,   y+h, 0.f, 1.f);
	Draw_PopCanvasColor ();
}

