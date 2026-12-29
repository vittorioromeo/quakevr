QVR_BLOCK
{
	QVR_TEX DecalAtlas_;
};
#define DecalAtlas QVR_2D(DecalAtlas_)
layout(location=0) in vec2 in_st;
layout(location=1) flat in vec2 in_cell;
layout(location=0) out vec4 out_color;
void main()
{
	if (in_cell.x < -0.5) // (a slot emptied: drawn without blending)
	{
		out_color = vec4(vec3(512.0 / 1023.0), 1.0);
		return;
	}
	const vec2 inset = vec2(0.5 / 2048.0, 0.5 / 1280.0);
	const vec2 cellsize = vec2(1.0 / 8.0, 1.0 / 5.0);
	int cell = int(in_cell.x + 0.5);
	// Keep the inset separate from the scale. Contracting them can move a filtered sample across a stamp edge.
	precise vec2 at = vec2(float(cell % 8), float(cell / 8)) * cellsize + inset + in_st * (cellsize - 2.0 * inset);
	vec2 dx = dFdx(at), dy = QVR_DFDY(at);
	if (any(lessThan(in_st, vec2(0.0))) || any(greaterThan(in_st, vec2(1.0))))
		discard;
	vec4 t = textureGrad(DecalAtlas, at, dx, dy);
	if (t.a < 1.0 / 255.0)
		discard; // (nothing of the mark's here: the blood's min would take a scuff's lighter dust under it to no change)
	out_color = vec4((t.rgb * in_cell.y + (1.0 - t.a)) * 0.5, 0.5);
}
