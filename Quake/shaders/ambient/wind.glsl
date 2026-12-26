// The map's gusts (vr_wind.hpp) at a place, for the vertex shaders of what sways (after FRAMEDATA_BUFFER): the way it
// blows, as long as it is strong; `back` seconds ago. vr_wind.cpp's at() and shape() are the same on the CPU.
float QvrGustShape(float u)
{
	return smoothstep(0.0, 0.35, u) * (1.0 - smoothstep(0.45, 1.0, u));
}
vec2 QvrGust(vec2 p, float back)
{
	if (Wind[0].z == 0.0)
		return vec2(0.0);
	vec2 off = p - Wind[0].xy;
	float a = Wind[1].z - back - clamp(dot(off, Wind[2].xy), -Wind[0].z, Wind[0].z);
	float b = Wind[3].z - back - clamp(dot(off, Wind[4].xy), -Wind[0].z, Wind[0].z);
	return Wind[1].xy * QvrGustShape(a * Wind[1].w) + Wind[3].xy * QvrGustShape(b * Wind[3].w);
}
