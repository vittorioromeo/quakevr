// ParallaxUV (PARALLAX_FUNCTIONS, twice: QVR_SAMPLER_TWINS, vr_retro.h)
vec2 ParallaxUV(QVR_S tex, vec2 uv, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy, vec3 n, vec3 ray, float depth,
	float steps, vec4 uvclamp)
{
	ParallaxDist = 0.;
	float dist = length(ray);
	ray /= max(dist, 1e-3);
	float cosa = -dot(ray, n); // n faces the eye
	float det = dot(n, cross(dpdx, dpdy));
	float reach = ParallaxReach(dist, cosa, depth); // along the ray; times sin(a) along the surface
	if (reach * reach < 0.11 * max(dot(dpdx, dpdx), dot(dpdy, dpdy)) || abs(det) < 1e-12)
		return uv;
	vec3 dp2perp = cross(dpdy, n);
	vec3 dp1perp = cross(n, dpdx);
	float invDet = 1.0 / det;
	vec3 gu = (dp2perp * duvdx.x + dp1perp * duvdy.x) * invDet; // the coordinates' change per unit
	vec3 gv = (dp2perp * duvdx.y + dp1perp * duvdy.y) * invDet;
	vec3 shift = (ray + n * cosa) * reach; // along the surface, from the relief's top to its bottom
	vec2 duv = vec2(dot(shift, gu), dot(shift, gv));
	// the walk from uv - duv * plane (the top) to uv + duv * (1 - plane); the surface never below the texture's average
	// height (its smallest mip's), so a flat one (all at the top) or one mostly at the top isn't raised over the props
	float plane = ParallaxPlane > 0. ? min(ParallaxPlane, 1.0 - textureLod(QVR_T(tex), QVR_UV(uv), 16.0).a) : 0.;
	vec2 size = vec2(textureSize(QVR_T(tex), 0).xy);
	if (uvclamp.z > uvclamp.x || uvclamp.w > uvclamp.y)
	{
		vec2 margin = 0.5 / size;
		vec2 base = floor(uv - (uvclamp.xy + uvclamp.zw) * 0.5 + 0.5); // the whole textures the face is moved by
		vec2 lo = uvclamp.xy + base + margin - uv, hi = uvclamp.zw + base - margin - uv; // how far it may go
		float k = 1.0;
		for (int e = 0; e < 2; e++) // both ends of the walk
		{
			vec2 d = duv * (e == 0 ? 1.0 - plane : -plane);
			if (uvclamp.z > uvclamp.x && abs(d.x) > 1e-7)
				k = min(k, max((d.x > 0. ? hi.x : lo.x) / d.x, 0.));
			if (uvclamp.w > uvclamp.y && abs(d.y) > 1e-7)
				k = min(k, max((d.y > 0. ? hi.y : lo.y) / d.y, 0.));
		}
		duv *= k;
		reach *= k; // the hit as far from the surface as the texture shows (none at the face's edges)
	}
	uv -= duv * plane; // where the ray crosses the relief's top; ParallaxDist from the surface: less reach * plane
	float over_surface = reach * plane;
	float px = length(duvdx * size), py = length(duvdy * size); // the pixel's footprint in texels, its two ways
	float lod = max(log2(max(min(px, py), max(px, py) * 0.125)), 0.); // the mip level read (8x anisotropic)
	float texels = length(duv * size) * exp2(-lod); // the texels the ray crosses there
	steps = min(ceil(steps * mix(2.0, 0.5, cosa)), 64.0);
	steps = min(steps, max(4.0, ceil(texels * (Parallax2.x > 0. ? 1.0 : 1.5))));
	float stepsize = 1.0 / steps;
	float h = 1.0 - textureGrad(QVR_T(tex), QVR_UV(uv), duvdx, duvdy).a; // how deep the height field is, 0..1
	if (h <= 0.)
	{
		ParallaxDist = -over_surface;
		return uv;
	}
	float ray_depth = 0., prev = h; // prev: how far over the height field the ray was, the step before
	// four steps' reads at a time (independent: the GPU overlaps them), then the steps taken in order as before (the
	// same reads and result; up to 3 past the hit read for nothing): archive/ROUND21.md, Shader optimizations: retro and parallax
	bool done = false;
	for (int i = 1; i <= 64 && !done; i += 4)
	{
		float hs[4];
		for (int j = 0; j < 4; j++)
			hs[j] = 1.0 - textureGrad(QVR_T(tex), QVR_UV(uv + duv * (float(i + j) * stepsize)), duvdx, duvdy).a;
		for (int j = 0; j < 4; j++)
		{
			prev = h - ray_depth;
			ray_depth = float(i + j) * stepsize;
			h = hs[j];
			if (h <= ray_depth || float(i + j) >= steps)
			{
				done = true;
				break;
			}
		}
	}
	float over = h - ray_depth; // <= 0: under it
	if (over > 0.)
	{
		ParallaxDist = reach - over_surface;
		return uv + duv; // the bottom
	}
	// refined between the ray's depths a (over it: fa > 0) and b (under it: fb <= 0): regula falsi, the Illinois way
	// (the end kept twice running halved, so the bracket shrinks from both sides); the last guess not read
	float a = ray_depth - stepsize, b = ray_depth, fa = prev, fb = over;
	int refine = int(Parallax2.x), side = 0;
	for (int k = 0; k < 8 && k < refine; k++)
	{
		float t = a + (b - a) * fa / max(fa - fb, 1e-5);
		float ft = 1.0 - textureGrad(QVR_T(tex), QVR_UV(uv + duv * t), duvdx, duvdy).a - t;
		if (ft > 0.)
		{
			a = t;
			fa = ft;
			if (side > 0)
				fb *= 0.5;
			side = 1;
		}
		else
		{
			b = t;
			fb = ft;
			if (side < 0)
				fa *= 0.5;
			side = -1;
		}
	}
	float t = a + (b - a) * fa / max(fa - fb, 1e-5);
	ParallaxDist = reach * t - over_surface;
	return uv + duv * t;
}
