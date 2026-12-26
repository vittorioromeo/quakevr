// The grass's uniform block (vr_grass.cpp GrassUbo), in both stages.
#include "common/constants.glsl"
layout(std140, binding=2) uniform GrassUBO
{
	vec4 GrassParams0; // x: time, y: windStrength, z: maxDist, w: heightScale
	vec4 GrassParams1; // x: fadeStart, y: segments, z: the cut map's span (grasscut: the tallest blade, units), w: 0
	vec4 GrassParams2; // x: numDlights, y: interactOn, z: bend strength, w: lean scale
	vec4 GrassParams3; // x: gust speed, y: texel size, z: most bend (radians), w: 0
	vec4 GrassLook0;   // x: desaturation, y: brightness, z: tip brightness, w: root brightness
	vec4 GrassLook1;   // x: floor colour mix, y: mottling, z: dark specks, w: contact shading (grassshade)
	vec4 GrassThin;    // the far grass: x: thins past this (units), y: how fast (a power), z: the blades left at most this much wider, w: 0
	vec4 GrassParams4; // x: crushed blade's angle (radians, 0 off), y: the bend's share at the root, z: a burning blade's glow (vr_burnfx_glow), w: 0
	vec4 GrassMap0;    // the bend map (vr_grassbend.cpp): x: texel size (units), y: texels across, zw: the window's centre cell
	vec4 GrassMap1;    // x, y: its bends fade out between these distances from its centre, z: spring, w: 1 shows it (Debug)
	vec4 GrassBurn0;   // the burn map (vr_grassburn.cpp): x: units its texture spans, y: 1 live (2 shown, Debug), zw: the window's first chunk
	vec4 GrassBurn1;   // x: a burnt blade's height share, y: darkness, z: lean (radians), w: stillness (wind and bending taken away)
	vec4 GrassDlightPosRad[16];
	vec4 GrassDlightColor[16];  // rgb: its colour, w: the share its shadow lets through (fading; 0 a full shadow)
	vec4 GrassDlightSpot[16];   // a spot light's cone as the world's (gpulight_t spot: SpotCone); zero: a point light
	vec4 GrassDlightShadow[16]; // its shadow map's tile in ShadowAtlas: xy origin, z size (0: none), w a spot's spread (0: six faces)
	vec4 GrassLightStyles[MAX_LIGHTSTYLES / 4]; // grassshade: the light styles' levels now (1: 'm'), 4 a vec4
};
