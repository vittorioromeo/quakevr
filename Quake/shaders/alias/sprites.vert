#include "common/framedata.glsl"

layout(location=0) in vec3 in_pos;
layout(location=1) in vec2 in_uv;

layout(location=0) out vec2 out_uv;
layout(location=1) out vec3 out_pos;
layout(location=2) out float out_depth; // QVR: the distance along the view (soft sprites)

void main()
{
	gl_Position = ViewProj * vec4(in_pos, 1.0);
	out_pos = in_pos - EyePos;
	out_uv = in_uv;
	out_depth = gl_Position.w; // QVR
}
