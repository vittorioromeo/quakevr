// The colour the world, the liquids and the models write (after the frame data, which holds SceneTone): clamped at
// SceneTone.x (1, or the float scene's top), or, negative, drawn straight into the eye's 8-bit image (with
// the Quest's fixed foveation): times the exposure (-SceneTone.x), rolled off with the post-process's tone curve
// (QvrTonemap in common/tone.glsl, with vr_tonemap.hpp's knee 0.8 and white point 4: w = 16) instead of clipping at 1.
vec3 QvrSceneTone(vec3 c)
{
	if (SceneTone.x >= 0.0)
		return clamp(c, 0.0, SceneTone.x);
	c = max(c, 0.0) * -SceneTone.x;
	float m = max(c.r, max(c.g, c.b));
	if (m <= 0.8)
		return c;
	float t = (m - 0.8) / 0.2;
	float top = 0.8 + 0.2 * min(t * (1.0 + t / 256.0) / (1.0 + t), 1.0);
	float over = clamp((m - 1.0) / 3.0, 0.0, 1.0);
	return mix(c * (top / m), vec3(top), over * 0.8);
}
