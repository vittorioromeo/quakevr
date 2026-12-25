// the ambient effects' cobwebs and flies (vr/vr_amb_webs.cpp, vr/vr_amb_flies.cpp; ambwebs)
// Vertices built on the CPU each frame (a web's small grid, a fly's speck): world position, a uv in the 256 x 64
// atlas, the light on it (rgb, 0.5: Quake's full light) and its alpha; blended, fogged, toned as the scene.
// burnall: a burning web's vertices carry the seconds since the fire's front passed them (in_fire; under 0: still to
// come, far under: nothing burns), and its threads burn as the grass's blades do (QvrFireClock, QvrFireLight): the
// front uneven by patch and by texel, each texel of thread catching at its own moment, bright as the fire's line
// crosses it and gone behind it, a few left as embers that fall and die out.
#include "common/framedata.glsl"

layout(location=0) in vec3 in_pos;
layout(location=1) in vec2 in_uv;
layout(location=2) in vec4 in_color;
layout(location=3) in float in_fire;

layout(location=0) out vec2 out_uv;
layout(location=1) out vec4 out_color;
layout(location=2) out vec3 out_viewVec;
layout(location=3) out float out_fire;

void main()
{
	out_uv = in_uv;
	out_color = in_color;
	out_fire = in_fire;
	out_viewVec = in_pos - EyePos;
	gl_Position = ViewProj * vec4(in_pos, 1.0);
}
