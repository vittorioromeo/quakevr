// dynamic ambient occlusion (vr/vr_ao.cpp): ellipsoids round monsters, items, gibs and your body, boxes round
// brush models (doors, lifts, the item boxes), darkening the baked light near them; in world space, the same in both
// eyes. Uniform block 2 (vr_ao.cpp's GpuBlock): up to 64 occluders of 6 vec4s (the centre and the reach round it; 3
// rows into its own space: an ellipsoid's unit sphere, a box's frame; its radii squared or half sizes, w 1 a box;
// strength, reach (an ellipsoid's in radii, a box's in units), -, its model's group), and each eye's screen tiles (the
// light clusters' 32 x 16, two per uvec4) and depth slices (their 32): which occluders can reach the tile, and the
// slice. Needs LIGHT_BUFFER's tile counts and the frame data's ZLogScale and ZLogBias.
layout(std140, binding=2) uniform AOBlock
{
	vec4	AOParams; // x the occluders (0: none)
	vec4	AOOcc[64 * 6];
	uvec4	AOTiles[LIGHT_TILES_X * LIGHT_TILES_Y / 2];
	uvec4	AOSlices[LIGHT_TILES_Z / 2]; // the light clusters' depth slices, two per uvec4: which occluders reach their depths
};

// An edge's term in Lambert's formula over 2 pi (a, b: unit vectors to its ends): the angle between them over its sine
// by Heitz et al.'s rational fit ("Real-Time Polygonal-Light Shading with Linearly Transformed Cosines"), no atan.
float AOEdge(vec3 a, vec3 b, vec3 n)
{
	float x = dot(a, b), y = abs(x);
	float v = (0.8543985 + (0.4965155 + 0.0145206 * y) * y) / (3.4175940 + (4.1616724 + y) * y);
	return dot(n, cross(a, b)) * (x > 0.0 ? v : 0.5 * inversesqrt(max(1.0 - x * x, 1e-7)) - v);
}
float AOFace(vec3 p, vec3 n, vec3 o, vec3 u, vec3 w) // a box face (centre o, half edges u and w, u x w outwards)
{
	vec3 a = normalize(o - u - w - p), b = normalize(o + u - w - p), c = normalize(o + u + w - p), d = normalize(o - u + w - p);
	return AOEdge(a, b, n) + AOEdge(b, c, n) + AOEdge(c, d, n) + AOEdge(d, a, n);
}
// A box's occlusion at p (normal n; both in its frame; r its half sizes): the form factor of the faces facing p. Not
// clipped at p's horizon: a box partly behind the surface counts less than it should. A face in p's own plane (a wall
// flush with a door or a lift's side) is not seen: its polygon would wind round p and count as the whole hemisphere.
float AOBox(vec3 p, vec3 n, vec3 r)
{
	vec3 s = sign(p);
	float sum = 0.0;
	if (abs(p.x) > r.x + 0.125)
		sum += AOFace(p, n, vec3(s.x * r.x, 0.0, 0.0), s.x > 0. ? vec3(0.0, r.y, 0.0) : vec3(0.0, 0.0, r.z), s.x > 0. ? vec3(0.0, 0.0, r.z) : vec3(0.0, r.y, 0.0));
	if (abs(p.y) > r.y + 0.125)
		sum += AOFace(p, n, vec3(0.0, s.y * r.y, 0.0), s.y > 0. ? vec3(0.0, 0.0, r.z) : vec3(r.x, 0.0, 0.0), s.y > 0. ? vec3(r.x, 0.0, 0.0) : vec3(0.0, 0.0, r.z));
	if (abs(p.z) > r.z + 0.125)
		sum += AOFace(p, n, vec3(0.0, 0.0, s.z * r.z), s.z > 0. ? vec3(r.x, 0.0, 0.0) : vec3(0.0, r.y, 0.0), s.z > 0. ? vec3(0.0, r.y, 0.0) : vec3(r.x, 0.0, 0.0));
	return clamp(-sum, 0.0, 1.0);
}
// An ellipsoid's occlusion at q (normal m; both in its unit sphere's space): a sphere's form factor, s^2 cos (s the
// sine of its angular radius, cos towards its centre), smoothed where it sinks below the horizon ((cos + s)^2 / 4s),
// fading out to none at `reach` radii.
float AOEllipsoid(vec3 q, vec3 m, float reach)
{
	float d = max(length(q), 1e-4);
	float invd = 1.0 / d;
	float h = -dot(m, q) * invd;
	float s = min(invd, 1.0);
	float ff = h >= s ? h * s * s : h <= -s ? 0.0 : (h + s) * (h + s) * s * 0.25;
	return ff * (1.0 - smoothstep(1.0, reach, d));
}
// The normal the occlusion is worked out for: leaning towards where the baked light comes from (l: the deluxemap's
// direction or the model's light; zero: from above, as Quake's lamps mostly are). The light is mostly direct, from
// lamps: a lift below a wall hides little of the lamp above it, though it fills much of the wall's hemisphere.
vec3 AONormal(vec3 n, vec3 l)
{
	vec3 m = n + 0.6 * (dot(l, l) > 0. ? l : vec3(0.0, 0.0, 1.0));
	return dot(m, m) > 0.04 ? normalize(m) : n;
}
// The light left at p (normal n) by the occluders of its tile (coord: the light clusters' screen coordinates), 1 none;
// `self` the receiver's own group (0 none), which does not darken it. Each occluder takes away its share (at most
// 90%), the shares multiplied.
float DynamicAO(vec3 p, vec3 n, float self, vec2 coord, float depth)
{
	if (AOParams.x <= 0.)
		return 1.0;
	ivec2 t = clamp(ivec2(coord), ivec2(0), ivec2(LIGHT_TILES_X - 1, LIGHT_TILES_Y - 1));
	int tile = t.x + t.y * LIGHT_TILES_X;
	uvec4 pair = AOTiles[tile >> 1];
	uvec2 mask = (tile & 1) != 0 ? pair.zw : pair.xy;
	int slice = clamp(int(floor(log2(depth) * ZLogScale + ZLogBias)), 0, LIGHT_TILES_Z - 1);
	uvec4 spair = AOSlices[slice >> 1];
	mask &= (slice & 1) != 0 ? spair.zw : spair.xy;
	float vis = 1.0;
	vec4 hp = vec4(p, 1.0);
	for (int i = 0; i < 2; i++)
	{
		uint bits = mask[i];
		while (bits != 0u)
		{
			int j = findLSB(bits);
			bits ^= 1u << j;
			int o = (i * 32 + j) * 6;
			vec4 c = AOOcc[o];
			vec3 d = p - c.xyz;
			vec4 k = AOOcc[o + 5];
			if (dot(d, d) >= c.w * c.w || k.w == self)
				continue;
			vec4 r0 = AOOcc[o + 1], r1 = AOOcc[o + 2], r2 = AOOcc[o + 3], sz = AOOcc[o + 4];
			vec3 q = vec3(dot(r0, hp), dot(r1, hp), dot(r2, hp));
			vec3 e = sz.w > 0.5 ? max(abs(q) - sz.xyz, 0.0) : q; // from its faces, or its centre in radii
			float d2 = dot(e, e);
			if (d2 >= k.y * k.y) // out of its reach
				continue;
			vec3 m = vec3(dot(r0.xyz, n), dot(r1.xyz, n), dot(r2.xyz, n));
			float ao;
			if (sz.w > 0.5)
			{
				if (dot(m, q) >= dot(abs(m), sz.xyz)) // all of it behind p's plane
					continue;
				ao = AOBox(q, m, sz.xyz) * (1.0 - smoothstep(0.25 * k.y, k.y, sqrt(d2)));
			}
			else
				ao = AOEllipsoid(q, normalize(m * sz.xyz), k.y);
			vis *= 1.0 - min(ao * k.x, 0.9);
			if (vis <= 0.1) // at the floor: the occluders left (each a share of what is left) keep it there
				return 0.1;
		}
	}
	return max(vis, 0.1);
}
