#include "common/constants.glsl"
#define MAX_LIGHTS    MAX_DLIGHTS

struct Light
{
	vec3	origin;
	float	radius;
	vec3	color;
	float	minlight;
	vec4	shadow; // QVR: vr/vr_lighting.cpp
	vec4	shadow2; // QVR
	vec4	spot; // QVR: a spot light's cone (zero: a point light)
	vec4 gateplane, gatelo, gatehi, gateinverse[3], gateshadow; // QVR: portal light
};

QVR_VIEW_BUFFER(QVR_VS_LIGHTS) LightBuffer
{
	float	LightStyles[MAX_LIGHTSTYLES];
	Light	Lights[];
};

float GetLightStyle(uint index)
{
	float result;
	if (index < uint(MAX_LIGHTSTYLES))
		result = LightStyles[index];
	else
		result = 1.0;
	return result;
}
