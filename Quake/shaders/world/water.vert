#include "world/bindless.glsl"
#include "common/framedata.glsl"
#include "world/calls.glsl"
#include "world/instances.glsl"
#include "world/vertex.glsl"
#include "world/liquid_swell.glsl"
layout(location=5) in vec3 in_surfacecentre; // QVR: BSP teleporter visual scaling pivot
layout(location=4) in float in_swellpin; // QVR: the geometric waves' mesh (vr/vr_water.cpp); 0 elsewhere (unset)

layout(location=0) flat out float out_alpha;layout(location=1) out vec2 out_uv;
layout(location=2) out vec3 out_pos;
#if BINDLESS
	layout(location=3) flat out uvec2 out_sampler;
#endif
layout(location=4) flat out uint out_flags; // QVR: the liquid's kind
layout(location=20) out float out_rim; // QVR: 1 + the distance to the shore (the swells' mesh), 0 unknown: the foam
#include "common/temporal.glsl" // temporal AA's motion vectors (vr/vr_temporal.cpp)
// The vertex's clip position a frame ago (0: it does not move by itself; the camera's motion comes from the depth).
layout(location=29) out vec4 out_prevclip;

void main()
{
	Call call = call_data[DRAW_ID];
	int instance_id = GET_INSTANCE_ID(call);
	Instance instance = instance_data[instance_id];
// teleporters' look: the surface drawn towards its centre (TeleportLook)
	vec3 position = LiquidKind(call.flags) == 3u ? in_surfacecentre + (in_pos - in_surfacecentre) * TeleportLook.x : in_pos;
	vec3 pos = Transform(position, instance);
	gl_Position = ViewProj * vec4(pos, 1.0);
	if (in_swellpin > 0.) // QVR: the geometric waves (vr/vr_water.cpp); out_pos stays the flat surface's
		gl_Position = ViewProj * vec4(LiquidDisplace(pos, in_swellpin, LiquidKind(call.flags)), 1.0);
	out_prevclip = vec4(0.0); // QVR: temporal AA: where it was a frame ago (the waves as now)
#ifndef QVR_MULTIVIEW
	if (TemporalJitter.w > 0.0)
		out_prevclip = PrevViewProj * vec4(in_swellpin > 0. ? LiquidDisplace(TransformPrev(position, instance), in_swellpin, LiquidKind(call.flags)) : TransformPrev(position, instance), 1.0);
#endif
	out_rim = in_swellpin; // QVR
	out_uv = in_uv.xy;
	out_pos = pos - EyePos;
	out_flags = call.flags; // QVR
	out_alpha = instance.alpha < 0.0 ? call.wateralpha : instance.alpha;
#if BINDLESS
	out_sampler = call.txhandle;
#endif
}
