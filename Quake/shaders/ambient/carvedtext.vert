// letters cut into signs (vr/vr_carvedtext.cpp): their squares on the surface, multiplying what is drawn there
#include "common/framedata.glsl"

#include "ambient/carvedtext.glsl"

layout(location=0) in vec3 in_pos;
layout(location=1) in vec2 in_line;
layout(location=2) in vec3 in_own;
layout(location=3) in vec3 in_before;
layout(location=4) in vec3 in_next;

layout(location=0) out vec3 out_pos;
layout(location=1) out vec2 out_line;
layout(location=2) flat out vec3 out_own;
layout(location=3) flat out vec3 out_before;
layout(location=4) flat out vec3 out_next;

void main()
{
	out_pos = in_pos;
	out_line = in_line;
	out_own = in_own;
	out_before = in_before;
	out_next = in_next;
	// (over the surface, a little more far off, against z-fighting and the wood's own raised relief)
	gl_Position = ViewProj * vec4(in_pos + Facing.xyz * (0.12 + length(in_pos - EyePos) * 0.0012), 1.0);
}
