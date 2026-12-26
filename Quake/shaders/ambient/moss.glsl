#include "common/constants.glsl"
layout(std140, binding=2) uniform MossUBO
{
	vec4 MossParams0; // x: time, y: wind strength (the grass's), z: draw distance, w: its fade's start
	vec4 MossParams1; // x: gust speed (the grass's), y: segments, z: push scale, w: pushers
	vec4 MossParams2; // x: dynamic lights, y: brightness, z: texel size (units), w: 1 tinted by kind (Debug)
	vec4 MossParams3; // x: sway scale, y: cl.time (the burns' clock), z: the fire's glow (vr_burnfx_glow), w: the fire's time (s; vr_burnfx.hpp fireTime)
	vec4 MossParams4; // a burning strand far off, its whole length alight: x: from this far (units), y: all in at this far, z: times (0: never)
	vec4 MossPusher[MOSS_MAX_PUSHERS];  // a body's upright axis: xy, z its bottom, w its radius
	vec4 MossPusherB[MOSS_MAX_PUSHERS]; // x: its top, y: its strength, zw: sweep
	vec4 MossDlightPosRad[MOSS_MAX_DLIGHTS];
	vec4 MossDlightColor[MOSS_MAX_DLIGHTS];
	vec4 MossDlightSpot[MOSS_MAX_DLIGHTS]; // a spot light's cone (gpulight_t spot); zero: a point light
	vec4 MossLightStyles[MAX_LIGHTSTYLES / 4]; // the light styles' levels now (1: 'm')
};
