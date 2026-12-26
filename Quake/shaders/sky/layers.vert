#include "world/bindless.glsl"
#include "common/framedata.glsl"
#include "world/calls.glsl"
#include "world/instances.glsl"
#include "world/vertex.glsl"

layout(location=0) out vec3 out_dir;
layout(location=1) flat out uvec2 out_textures;

void main()
{
	Call call = call_data[DRAW_ID];
	int instance_id = GET_INSTANCE_ID(call);
	Instance instance = instance_data[instance_id];
	vec3 pos = Transform(in_pos, instance);
	gl_Position = ViewProj * vec4(pos, 1.0);
	out_dir = pos - EyePos;
	out_dir.z *= 3.0; // flatten the sphere
	out_textures = uvec2(call.tex, call.fullbright);
}
