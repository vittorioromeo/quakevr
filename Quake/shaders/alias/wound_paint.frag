// QVR: wounds painted on models (vr/vr_wounds.cpp): the model drawn into its mask, laid out by its skin's coordinates
// (alias_vertex_shader with WOUNDPAINT; in_pos: the world, as the model is now), each texel given the most any splat
// paints at the model's surface there (blended by max): r blood, g char, b wetness, a heat. Distances are the world's,
// so a splat goes across the skin's seams as it goes across the model.
layout(location=0) in vec2 in_texcoord;
layout(location=2) in vec3 in_pos;
layout(location=3) in vec3 in_nor;

#include "alias/wound_paint_block.glsl"

layout(location=0) out vec4 out_fragcolor;

// Match the fused multiply-add of the original hashes. A rounding here can move a whole drop or spike.
float PaintHash(float n)
{
	return fract(sin(fma(n, 12.9898, 4.1414)) * 43758.5453);
}

float PaintHash3(vec3 p)
{
	p = fract(fma(p, vec3(0.3183099), vec3(0.1))) * 17.0;
	return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}

float PaintNoise(vec3 x)
{
	vec3 i = floor(x), f = fract(x);
	f = f * f * (3.0 - 2.0 * f);
	vec2 o = vec2(0.0, 1.0);
	return mix(mix(mix(PaintHash3(i + o.xxx), PaintHash3(i + o.yxx), f.x), mix(PaintHash3(i + o.xyx), PaintHash3(i + o.yyx), f.x), f.y),
		mix(mix(PaintHash3(i + o.xxy), PaintHash3(i + o.yxy), f.x), mix(PaintHash3(i + o.xyy), PaintHash3(i + o.yyy), f.x), f.y), f.z);
}

// A wound (shape 0): a star of blood round the axis (its core darkest), a few drops spattered round it, and a run
// dripping down the surface from it. 1 at the middle, 0.5 out to the star's tips.
float PaintWound(vec3 v, vec3 nrm, vec4 s0, vec4 s1, vec4 s3, vec4 s4)
{
	vec3 a = s1.xyz;
	if (dot(nrm, a) < s4.y)
		return 0.0;
	float h = dot(v, a);
	float val = 0.0;
	float r0 = s0.w;
	float seed = s3.w;
	vec3 q = v - h * a;
	vec3 e = s3.xyz - a * dot(s3.xyz, a);
	e = dot(e, e) > 1e-4 ? normalize(e) : normalize(cross(a, abs(a.z) < 0.9 ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0)));
	vec2 k = vec2(dot(q, e) / max(s4.z, 1.0), dot(q, cross(a, e)));
	float r = length(k);
	// Drops reach at most (2.0 + 0.22) radii. The run below can extend much farther.
	if (abs(h) <= s4.x && r < 2.25 * r0)
	{
		// Maximum spike length is 1.15 * 1.125 radii.
		if (r == 0.0)
			return 1.0; // the centre, where atan(0, 0) has no direction
		if (r < 1.3 * r0)
		{
			// 6..9 spikes of their own widths and lengths round a round middle, the edge ragged
			float spikes = 6.0 + floor(PaintHash(seed) * 4.0);
			float sa = (atan(k.y, k.x) / 6.2831853 + 0.5) * spikes + PaintHash(seed + 1.7);
			float si = mod(floor(sa), spikes);
			float width = 0.55 + 0.4 * PaintHash(seed + si * 3.3);
			float prof = max(1.0 - abs(fract(sa) - 0.5) / (0.5 * width), 0.0);
			float len = 0.55 + 0.75 * PaintHash(seed + si * 7.13);
			float rag = 1.0 + 0.25 * (PaintHash(seed + floor(sa * 5.0) * 1.31) - 0.5);
			float rs = r0 * (0.5 + 0.5 * len * prof) * rag;
			if (r < rs)
				val = mix(0.5, 1.0, clamp(1.0 - r / (0.8 * r0), 0.0, 1.0));
		}
		for (int j = 0; j < 5; j++) // drops spattered round it
		{
			float fj = float(j);
			if (PaintHash(seed + fj * 9.7) > 0.7)
				continue;
			float an = PaintHash(seed + fj * 3.1) * 6.2831853;
			vec2 c = vec2(cos(an), sin(an)) * r0 * (1.1 + 0.9 * PaintHash(seed + fj * 5.3));
			if (length(k - c) < r0 * (0.1 + 0.12 * PaintHash(seed + fj * 1.9)))
				val = max(val, 0.55);
		}
	}
	if (s4.w > 0.0) // the run: down the surface, thinning
	{
		vec3 side = cross(vec3(0.0, 0.0, 1.0), a);
		float sl = length(side);
		float down = -v.z;
		if (sl > 0.3 && down > 0.0 && down < s4.w && abs(h) < s4.x + down * 0.6)
		{
			float width = max(r0 * 0.2 * (1.0 - 0.5 * down / s4.w), 0.45);
			if (abs(dot(v, side / sl)) < width)
				val = max(val, 0.55 + 0.25 * (1.0 - down / s4.w));
		}
	}
	return val;
}

// A burn (shape 1: facing along the axis) or a blast (2: facing its centre): charred round the centre (fully to s4.x
// from it), ragged, none at the radius.
float PaintBurn(vec3 v, vec3 p, vec3 nrm, vec4 s0, vec4 s1, vec4 s3, vec4 s4, bool blast)
{
	float d = length(v);
	float face = blast ? dot(nrm, -v / max(d, 1e-3)) : dot(nrm, s1.xyz);
	if (face < s4.y || d >= s0.w)
		return 0.0;
	vec3 x = (p - s3.xyz) * s4.z + s3.w; // s3.xyz: how far it moved since it was struck
	float n = PaintNoise(x) * 0.65 + PaintNoise(x * 2.3 + 5.1) * 0.35;
	float t = clamp((s0.w - d) / max(s0.w - s4.x, 1e-3), 0.0, 1.0); // 1 within s4.x of the centre, 0 at the radius
	return clamp(t * 1.1 + (n - 0.5) * 2.2 - 0.35, 0.0, 1.0); // blotchy: holes, and deeper patches
}

// A liquid (shape 3): all under its surface (s0.z; ragged), the deeper the more (fully s0.w under it); s4.z > 0: only
// in patches (lava, slime eating in).
float PaintLiquid(vec3 p, vec4 s0, vec4 s3, vec4 s4)
{
	if (p.z > s0.z + 1.5)
		return 0.0;
	float under = s0.z - p.z;
	if (under < -1.5) // above even the highest crest
		return 0.0;
	under += (PaintNoise(p * 0.45 + s3.w) - 0.5) * 3.0;
	if (under < 0.0)
		return 0.0;
	float val = clamp(0.5 + 0.5 * under / s0.w, 0.0, 1.0);
	if (s4.x > 0.0) val *= 1.0 - smoothstep(s4.x * 0.8, s4.x, distance(p, s3.xyz)); // bounded wrist smear
	if (s4.z > 0.0)
	{
		float n = PaintNoise(p * 0.3 + s3.w) * 0.6 + PaintNoise(p * 0.9 + 3.7) * 0.4;
		val *= step(s4.z, n);
	}
	return val;
}

// Rain running down (shape 5; s0.xyz the thing's origin): how fast it takes the blood off here, 1 where it goes last,
// 3 in the streaks it runs in, long down the thing.
float PaintRain(vec3 v, float seed)
{
	float n = PaintNoise(vec3(v.xy * 1.1, v.z * 0.16) + seed) * 0.6 + PaintNoise(vec3(v.xy * 2.7, v.z * 0.35) + seed + 7.3) * 0.4;
	return 1.0 + 2.0 * smoothstep(0.42, 0.62, n);
}

// A spatter's drops in the cells of x (a lattice of unit cells): one in a cell by chance `chance`, round, a little
// drawn out along `dir` (thrown that way), its middle darker (a thick drop's). 0 where none.
float SpatterDrops(vec3 x, vec3 dir, float chance)
{
	vec3 c = floor(x);
	if (PaintHash3(c + 0.37) >= chance)
		return 0.0;
	vec3 o = vec3(PaintHash3(c + 1.13), PaintHash3(c + 2.31), PaintHash3(c + 3.77)) * 0.4 + 0.3;
	float r = mix(0.12, 0.3, PaintHash3(c + 4.91));
	vec3 q = x - c - o;
	float along = dot(q, dir);
	float dd = sqrt(max(dot(q, q) - along * along, 0.0) + along * along / 2.4); // (drawn out half as long again)
	return dd < r ? mix(0.5, 0.9, 1.0 - dd / r) : 0.0;
}

// A spatter (shape 4): blood thrown from its centre onto what faces it: all of it covered within s4.x of the centre,
// past it a share s4.w x (s4.x / distance)^2 (none at the radius) as drops, s4.z cells a unit (big ones about a third
// of a cell across, specks a third of that), where it is dense smeared together; s4.y the least the surface faces it.
float PaintSpatter(vec3 v, vec3 p, vec3 nrm, vec4 s0, vec4 s3, vec4 s4)
{
	float d = length(v);
	vec3 dir = v / max(d, 1e-3);
	if (d >= s0.w || dot(nrm, -dir) < s4.y)
		return 0.0;
	float q = d / max(s4.x, 0.1);
	float share = clamp(d <= s4.x ? 1.0 : s4.w / (q * q), 0.0, 1.0) * clamp((s0.w - d) / max(s0.w * 0.15, 1e-3), 0.0, 1.0);
	vec3 x = p * s4.z + s3.w;
	float val = max(SpatterDrops(x, dir, min(1.0, share * 6.0)), SpatterDrops(x * 2.7 + 11.3, dir, min(1.0, share * 3.0)) * 0.9);
	if (share > 0.3) // dense: run together
	{
		float n = PaintNoise(x * 0.8) * 0.7 + PaintNoise(x * 2.3 + 3.7) * 0.3;
		float cut = mix(0.75, 0.2, (share - 0.3) / 0.7);
		if (n > cut)
			val = max(val, mix(0.5, 0.95, clamp((n - cut) * 5.0, 0.0, 1.0)));
	}
	return val;
}

void main()
{
	vec3 p = in_pos;
	// A triangle folded away to nothing (a posed body's parts hidden inside others: its skin still takes its texels)
	// is not the model's surface: nothing painted there.
	if (dot(dFdx(p), dFdx(p)) + dot(QVR_DFDY(p), QVR_DFDY(p)) < 1e-6)
		discard;
	vec3 nrm = normalize(in_nor);
	vec4 total = vec4(0.0);
	for (int i = 0; i < NumSplats; i++)
	{
		vec4 s0 = Splats[i * 5], s1 = Splats[i * 5 + 1], s2 = Splats[i * 5 + 2], s3 = Splats[i * 5 + 3], s4 = Splats[i * 5 + 4];
		vec3 v = p - s0.xyz;
		int shape = int(s1.w + 0.5);
		float val;
		if (shape == 0)
			val = PaintWound(v, nrm, s0, s1, s3, s4);
		else if (shape == 3)
			val = PaintLiquid(p, s0, s3, s4);
		else if (shape == 5)
			val = PaintRain(v, s3.w);
		else if (shape == 4)
			val = PaintSpatter(v, p, nrm, s0, s3, s4);
		else
			val = PaintBurn(v, p, nrm, s0, s1, s3, s4, shape == 2);
		total = max(total, s2 * val);
	}
	out_fragcolor = total;
} // wounds painted on models (vr/vr_wounds.cpp)
