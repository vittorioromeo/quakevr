// The flushes' program: a slot's quad, the mark's texel read as the live marks read it, its factor halved (the blend
// doubles it: GL_DST_COLOR, GL_SRC_COLOR multiplies the slot by it, in 0..2).
layout(location=0) in vec4 in_posst;
layout(location=1) in vec4 in_cell;
layout(location=0) out vec2 out_st;
layout(location=1) flat out vec2 out_cell;
void main()
{
	gl_Position = vec4(in_posst.xy, 0.0, 1.0);
	out_st = in_posst.zw;
	out_cell = in_cell.xy;
}
