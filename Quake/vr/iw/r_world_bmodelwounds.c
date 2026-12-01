// QVR: a held brush prop's wounds (R_BModelCentre, R_PaintBrushWounds).
// Moved as it was out of r_world.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=================
R_BModelCentre -- QVR

Where the middle of brush model `e`'s box is drawn this frame (vr/vr_wounds.cpp's tests).
=================
*/
void R_BModelCentre (entity_t *e, float out[3])
{
	float	mat[16];
	vec3_t	mid;
	int		i;

	R_BModelMatrix (e, mat);
	for (i = 0; i < 3; i++)
		mid[i] = 0.5f * (e->model->mins[i] + e->model->maxs[i]);
	for (i = 0; i < 3; i++)
		out[i] = mat[i] * mid[0] + mat[4 + i] * mid[1] + mat[8 + i] * mid[2] + mat[12 + i];
}

/*
=================
R_PaintBrushWounds -- QVR

A held prop's blood (vr/vr_wounds.cpp): brush model `e`'s box, as it is drawn this frame, drawn into the bound
framebuffer (its box mask's layer; the viewport: its region), each side of the box into its cell (vr_glsl.h's
QVR_BOX_WOUND_PAINT_VS), with `numsplats` splats (five vec4 each: the wound paint's fragment shader). The caller sets
the blending.
=================
*/
qboolean R_PaintBrushWounds (entity_t *e, int numsplats, const float *splats)
{
	float	mat[16], world[12], centre[4], half[4];
	int		i;

	if (!e->model || e->model->type != mod_brush || numsplats <= 0)
		return false;
	R_BModelMatrix (e, mat);
	MatrixTranspose4x3 (mat, world);
	centre[3] = 0.f;
	for (i = 0; i < 3; i++)
	{
		centre[i] = 0.5f * (e->model->mins[i] + e->model->maxs[i]);
		half[i] = 0.5f * (e->model->maxs[i] - e->model->mins[i]);
		centre[3] = q_max (centre[3], 2.f * half[i]);
	}
	half[3] = 0.f;
	if (centre[3] <= 0.f)
		return false;

	GL_UseProgram (glprogs.woundpaintbox);
	GL_SetState (GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS (0));
	GL_Uniform1iFunc (0, numsplats);
	GL_Uniform4fvFunc (1, numsplats * 5, splats);
	GL_Uniform4fvFunc (81, 3, world);
	GL_Uniform4fvFunc (84, 1, centre);
	GL_Uniform4fvFunc (85, 1, half);
	glDrawArrays (GL_TRIANGLES, 0, 36);
	return true;
}
