// QVR: a held brush prop's wounds (R_BModelCentre, R_PaintBrushWounds).
// Moved out of r_world.c, which includes this file at the same place (one translation unit: the
// same statics). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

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

A held prop's blood (vr/vr_wounds.cpp): brush model `e`'s box, as it is drawn this frame, drawn into the open pass (its
box mask's layer; the viewport: its region), each side of the box into its cell (shaders/alias/wound_paint_box.vert), with
`numsplats` splats (five vec4 each: shaders/alias/wound_paint.frag). `as`: the blending, stencil and flags; NULL: painted,
the larger of what is there and the splat.
=================
*/
qboolean R_PaintBrushWounds (entity_t *e, int numsplats, const float *splats, const qvk_state *as)
{
	const r_view_t *v;
	qvk_cmd	*c = R_OpenPass (&v);
	qvk_state state = as ? *as : (qvk_state) {.blend = QVK_BLEND_MAX};
	qvk_block_wound_paint_box b = {0};
	float	mat[16], *centre = b.BoxCentre, *half = b.BoxHalf;
	int		i;

	if (!c || !e->model || e->model->type != mod_brush || numsplats <= 0)
		return false;
	R_BModelMatrix (e, mat);
	MatrixTranspose4x3 (mat, &b.BoxWorld[0][0]);
	for (i = 0; i < 3; i++)
	{
		centre[i] = 0.5f * (e->model->mins[i] + e->model->maxs[i]);
		half[i] = 0.5f * (e->model->maxs[i] - e->model->mins[i]);
		centre[3] = q_max (centre[3], 2.f * half[i]);
	}
	if (centre[3] <= 0.f)
		return false;

	b.NumSplats = q_min (numsplats, (int) (sizeof (b.Splats) / (5 * sizeof (float[4]))));
	memcpy (b.Splats, splats, (size_t) b.NumSplats * 5 * sizeof (float[4]));
	state.program = QVK_WOUND_PAINT_BOX;
	state.vertex = QVK_V_NONE;
	state.cull = QVK_CULL_NONE;
	state.z = QVK_Z_OFF;
	qvk_draw (c, &(qvk_draw_desc) {.state = &state, .block = &b, .blocksize = sizeof (b), .count = 36});
	return true;
}
