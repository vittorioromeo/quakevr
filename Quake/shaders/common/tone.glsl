// QvrTonemap: Quake's gamma-encoded colours as they are shown (a lamp 1; in the float scene, lit walls up to about 4).
// Below the knee (kw.x) nothing changes: the tuned look (vr_light_contrast, bloom) stays. Above it the brightest
// channel is rolled off by an extended Reinhard shoulder (slope 1 at the knee) that reaches 1 at the white point
// (kw.y); the colour is scaled with it, keeping its hue and saturation (an orange light stays orange instead of
// clipping to yellow), and past 1 it turns whiter with how much brighter than 1 it was (0.8 of the way to white at
// the white point), so lava's hottest parts and a flash's core still look hot, yellow-white. QvrGrade: the colour
// looked up in a 3D table (vr_grade), blended in by strength. QvrTonemapTo: the same curve reaching `hi` instead of 1
// at the white point, whiter only past `hi` (flat HDR output, vr_flathdr.cpp: hi the screen's peak in Quake's gamma-
// encoded units of paper white; hi 1 is QvrTonemap, the same operations).
vec3 QvrTonemapTo(vec3 c, vec2 kw, float hi)
{
	float m = max(c.r, max(c.g, c.b));
	if (m <= kw.x)
		return c;
	float t = (m - kw.x) / (hi - kw.x);
	float w = (kw.y - kw.x) / (hi - kw.x);
	float top = kw.x + (hi - kw.x) * min(t * (1.0 + t / (w * w)) / (1.0 + t), 1.0);
	float over = clamp((m - hi) / max(kw.y - hi, 1e-4), 0.0, 1.0);
	return mix(c * (top / m), vec3(top), over * 0.8);
}
vec3 QvrTonemap(vec3 c, vec2 kw)
{
	return QvrTonemapTo(c, kw, 1.0);
}
vec3 QvrGrade(QVR_TEX lut, vec3 c, float strength)
{
	vec3 n = vec3(textureSize(QVR_3D(lut), 0));
	return mix(c, textureLod(QVR_3D(lut), clamp(c, 0.0, 1.0) * ((n - 1.0) / n) + 0.5 / n, 0.0).rgb, strength);
}
