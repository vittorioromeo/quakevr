#include "common/framedata.glsl"

#define CARVE_SPREAD 12.0 // vr_carvedtext.cpp's spread * grain
#define CARVE_LOW -11.5 // ... its margin * grain, half a texel in
#define CARVE_HIGH 59.5
#include "ambient/carvedtext.glsl"

QVR_BLOCK
{
	QVR_TEX CarvedLetters_;
};
#define CarvedLetters QVR_2D(CarvedLetters_)

layout(location=0) in vec3 in_pos;
layout(location=1) in vec2 in_line;
layout(location=2) flat in vec3 in_own;
layout(location=3) flat in vec3 in_before;
layout(location=4) flat in vec3 in_next;

layout(location=0) out vec4 out_fragcolor;

float CarveField(vec2 t, vec3 cell, float lod)
{
	vec2 uv = cell.xy + clamp(t - vec2(cell.z, 0.0), vec2(CARVE_LOW), vec2(CARVE_HIGH));
	return (textureLod(CarvedLetters, uv / vec2(textureSize(CarvedLetters, 0)), lod).r * 255.0 - 128.0) * (CARVE_SPREAD / 127.0);
}
float CarveNoise(vec2 p)
{
	vec2 i = floor(p), f = fract(p);
	f = f * f * (3.0 - 2.0 * f);
	vec4 h = fract(sin(vec4(dot(i, vec2(12.9898, 78.233)), dot(i + vec2(1.0, 0.0), vec2(12.9898, 78.233)), dot(i + vec2(0.0, 1.0), vec2(12.9898, 78.233)), dot(i + 1.0, vec2(12.9898, 78.233)))) * 4375.85453);
	return mix(mix(h.x, h.y, f.x), mix(h.z, h.w, f.x), f.y);
}
float CarveDepth(float field)
{
	float d = field - Burn.x, a = d + Cut.z;
	float deep = Cut.x * (d >= Cut.z ? d : a <= 0.0 ? 0.0 : a * a / (4.0 * Cut.z));
	return min(deep, Cut.y) * Up.w;
}
float CarveDepth(vec2 t, float lod)
{
	return CarveDepth(CarveField(t, in_own, lod));
}

void main()
{
	float texel = max(max(length(dFdx(in_line)), length(QVR_DFDY(in_line))), 1e-4); // texels a pixel
	float lod = max(log2(texel) - 0.5, 0.0);
	float relief = 1.0 - smoothstep(1.4, 4.0, texel); // (small on the screen: flat, the colour alone)
	vec2 t = in_line;
	float origin = CarveField(t, in_own, lod), field = origin;
	float light = 1.0, deepness = 0.5;
	if (relief > 0.0)
	{
		vec3 view = normalize(in_pos - EyePos);
		vec2 run = vec2(dot(view, Right.xyz), -dot(view, Up.xyz)) / max(-dot(view, Facing.xyz), 0.2);
		float reach = Cut.y * Up.w, stride = reach / 12.0, z0 = 0.0, g0 = -CarveDepth(origin);
		if (g0 < 0.0)
		{
			float z1 = 0.0, g1 = g0;
			for (int i = 1; i <= 12; i++)
			{
				z1 = stride * float(i);
				g1 = z1 - CarveDepth(in_line + run * z1, lod);
				if (g1 >= 0.0)
					break;
				z0 = z1;
				g0 = g1;
			}
			t = in_line + run * mix(z0, z1, clamp(-g0 / max(g1 - g0, 1e-4), 0.0, 1.0));
			field = CarveField(t, in_own, lod);
		}
		deepness = clamp(CarveDepth(field) / max(reach, 1e-4), 0.0, 1.0);
		float flat_light = Paint.w, cut_light = Paint.w * (1.0 - 0.45 * deepness);
		if (Cut.w > 0.0)
		{
			float e = max(0.75, texel * 0.5);
			vec2 slope = vec2(CarveDepth(t + vec2(e, 0.0), lod) - CarveDepth(t - vec2(e, 0.0), lod),
				CarveDepth(t + vec2(0.0, e), lod) - CarveDepth(t - vec2(0.0, e), lod)) / (2.0 * e);
			vec3 n = normalize(Facing.xyz + Right.xyz * slope.x - Up.xyz * slope.y);
			for (int i = 0; i < int(Cut.w); i++)
			{
				vec3 to = normalize(CutLights[i].xyz - in_pos);
				flat_light += CutLights[i].w * max(dot(Facing.xyz, to), 0.12);
				cut_light += CutLights[i].w * max(dot(n, to), 0.0);
			}
		}
		light = mix(1.0, clamp(cut_light / max(flat_light, 1e-3), 0.12, 2.2), relief);
	}
	// (a little wider than cut once a stroke is a pixel or two: it stays legible)
	float far = smoothstep(0.8, 2.5, texel);
	float inside = clamp((field - Burn.x * (1.0 - far)) / max(texel, 0.5) + 0.5 + 0.45 * smoothstep(1.0, 4.0, texel), 0.0, 1.0);
	vec3 wood = vec3(1.0);
	if (inside < 1.0)
	{
		float near = max(field, max(CarveField(t, in_before, lod), CarveField(t, in_next, lod)));
		wood = mix(wood, Rim.rgb, clamp((near + Rim.w) / max(texel, 0.5) + 0.5, 0.0, 1.0));
	}
	// The scorched wood: its grain along the line (the boards' way), another piece of it and another tone in each
	// letter; the black rim inside its edge. Far off: one colour, nearly the rim's.
	vec3 paint = Paint.rgb;
	if (inside > 0.0)
	{
		float letter = fract(sin(dot(in_own, vec3(0.1271, 0.3117, 0.0747))) * 437.585);
		vec2 at = t * vec2(0.07, 0.5) + letter * vec2(37.0, 91.0);
		at.y += 0.7 * CarveNoise(at * vec2(1.3, 0.35) + 11.0);
		float grain = CarveNoise(at) * 0.62 + CarveNoise(at * vec2(2.1, 2.7) + 5.0) * 0.38;
		paint *= 1.0 + Burn.z * (smoothstep(0.22, 0.78, grain) * 1.3 - 0.65) * (1.0 - smoothstep(1.2, 3.5, texel));
		paint *= 1.0 + Burn.w * (letter - 0.5) * vec3(1.0, 0.85, 0.7);
		float from = field - Burn.x, soft = max(0.6, texel * 0.6);
		float rim = 1.0 - smoothstep(Burn.y - soft, Burn.y + soft, from);
		paint = mix(paint, Burnt.rgb, mix(rim, 0.8, far));
	}
	vec3 f = mix(wood, paint * mix(0.65, 1.0 - 0.25 * deepness, relief), inside) * light;
	// The edges, in steps of whole texels: the upper left one in the letter's own shadow, the lower right one lit
	// (gone once they would be a pixel wide: small letters stay whole and black).
	if (texel < 2.0 && Edge.w > 0.0)
	{
		vec2 at = (floor(in_line / Edge.w) + 0.5) * Edge.w; // (at the brink: they stay put as the head moves)
		float soft = max(texel, 0.5), share = clamp(origin / soft + 0.5 - Burn.x / soft, 0.0, 1.0) * (1.0 - smoothstep(0.9, 2.0, texel)) * Up.w;
		float upper = clamp(0.5 - (CarveField(at - vec2(Edge.w), in_own, lod) - Burn.x) / soft, 0.0, 1.0);
		float lower = clamp(0.5 - (CarveField(at + vec2(Edge.w), in_own, lod) - Burn.x) / soft, 0.0, 1.0) * (1.0 - upper);
		f = mix(f, Edge.rgb * clamp(light, 0.8, 1.5), lower * share);
		f *= 1.0 - 0.7 * upper * share;
	}
	float dark = clamp(1.0 - min(f.r, min(f.g, f.b)), 0.0, 1.0);
	out_fragcolor = vec4(max(f - 1.0 + dark, vec3(0.0)), dark);
}
