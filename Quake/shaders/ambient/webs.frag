#include "common/framedata.glsl"

QVR_BLOCK
{
	vec4 WebFire; // x: the fire's glow (vr_burnfx_glow), y: a thread's fire time (s), z: time (the flicker), w: 0
	QVR_TEX Tex_;
};
#define Tex QVR_2D(Tex_)

layout(location=0) in vec2 in_uv;
layout(location=1) in vec4 in_color;
layout(location=2) in vec3 in_viewVec;
layout(location=3) in float in_fire;

layout(location=0) out vec4 out_fragcolor;

#define QVR_HASH12_NAME WebHash
#include "common/hash12.glsl"

#include "ambient/fire_clock.glsl"

#include "ambient/fire_light.glsl"

void main()
{
	vec4 t = texture(Tex, in_uv);
	float a = t.a * in_color.a;
	vec3 lit = t.rgb * in_color.rgb * 2.0;
	if (t.a < 0.004)
        discard; // fire glow also needs a visible thread (alpha above 0.02)
    if (in_fire > 0.0)
	{
		// (the front's unevenness small beside the grass's: a web is a hand or two across, and what the front leaves
		// behind for a moment hangs in the air)
		vec2 cell = floor(in_uv * vec2(textureSize(Tex, 0)));
		float f1 = WebHash(cell + vec2(13.1, 57.9));
		float f2 = WebHash(cell + vec2(91.7, 3.3));
		float since = in_fire - 0.07 * WebHash(floor(cell / 3.0) + vec2(41.3, 7.7)) - 0.04 * f2;
		if (since > 0.0)
		{
			vec2 fire = QvrFireClock(min(since / WebFire.y, 1.0), f1);
			// (a texel of thread is all edge: the line crosses it early in its burn, and it is gone behind the line
			// but for the embers)
			float above = (fire.x - 0.12) * 1.4;
			float flick = 0.7 + 0.3 * sin(WebFire.z * 23.0 + f1 * 41.0 + cell.y * 2.3);
			// (a thread a texel wide: its fire half again as bright, to be seen against a lit web)
			vec3 glow = QvrFireLight(above, 0.0, fire, f1, f2, flick, WebFire.x * 1.6);
			float thread = smoothstep(0.02, 0.3, t.a) * in_color.a / max(in_color.a, 0.35);
			float left = (1.0 - smoothstep(0.2, 0.65, fire.x)) * step(0.0001, fire.y);
			float ga = thread * clamp(max(glow.r, glow.g), 0.0, 1.0);
			float la = a * left;
			a = max(la, ga);
			lit = (lit * (1.0 - 0.7 * smoothstep(0.0, 0.2, fire.x)) * la + glow * thread) / max(a, 0.001);
		}
	}
	if (a < 0.004)
		discard;
	vec3 c = ApplyFog(lit, in_viewVec);
	out_fragcolor = vec4(QvrSceneTone(c), a);
}
