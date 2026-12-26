// A picture in a rectangle of the target: two triangles, no vertices.
#include "post/picture_block.glsl"
layout(location = 0) out vec2 out_uv;

void main()
{
	int i = gl_VertexIndex % 6; // 0 1 2, 2 1 3
	i = i < 3 ? i : i == 3 ? 2 : i == 4 ? 1 : 3;
	vec2 at = vec2(i & 1, i >> 1);
	out_uv = mix(Part.xy, Part.zw, at);
	gl_Position = vec4(mix(Place.xy, Place.zw, at) * 2.0 - 1.0, 0.0, 1.0);
}
