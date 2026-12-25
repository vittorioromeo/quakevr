#include "world/bindless.glsl"
#include "common/framedata.glsl"
#include "world/calls.glsl"
#include "world/instances.glsl"
#include "world/vertex.glsl"

void main()
{
	Call call = call_data[DRAW_ID];
	int instance_id = GET_INSTANCE_ID(call);
	Instance instance = instance_data[instance_id];
	gl_Position = ViewProj * vec4(Transform(in_pos, instance), 1.0);
}
