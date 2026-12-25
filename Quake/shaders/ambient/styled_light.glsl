// The grass's and the hanging moss's light at their light styles' levels now (vr_grass.cpp, vr_amb_moss.cpp):
// `name`(base) from the instance's packed styles `styles` (each style * 256 + its share of the light, 0-255) and the
// uniform block's levels `table` (4 a vec4), clamped to [`lo`, 2.2]. No styles: the light as it is; a style left out
// (past the table) at its level 1.
vec3 QVR_STYLED_LIGHT_NAME(vec3 base)
{
	vec4 idx = floor(QVR_STYLED_LIGHT_STYLES * (1.0 / 256.0));
	vec4 w = (QVR_STYLED_LIGHT_STYLES - idx * 256.0) * (1.0 / 255.0);
	float total = w.x + w.y + w.z + w.w;
	if (total <= 0.0)
		return base;
	ivec4 i = ivec4(idx);
	vec4 lv = vec4(QVR_STYLED_LIGHT_TABLE[i.x >> 2][i.x & 3], QVR_STYLED_LIGHT_TABLE[i.y >> 2][i.y & 3],
	               QVR_STYLED_LIGHT_TABLE[i.z >> 2][i.z & 3], QVR_STYLED_LIGHT_TABLE[i.w >> 2][i.w & 3]);
	return clamp(base * (dot(w, lv) + max(1.0 - total, 0.0)), QVR_STYLED_LIGHT_LO, 2.2);
}
