// the decals on the world's own surfaces (vr/vr_decals.cpp), applied in its shader as DOOM (2016)
// and its clustered forward decals do: each pixel finds the decals over it and puts them on its texture, before its
// light, where the parallax mapping moved it (so they follow the relief as the texture does, and take the light, the
// sheen and the fog as it does). The decals are found in a grid over the world, its cells hashed into buckets
// (DecalGrid: [0] the buckets' mask + a cell's size << 24, then each bucket's list's start << 8 | its length (255 at most: the marks whose
// cells there reach their rectangle, each listed in all its buckets or none: vr_decals.cpp worldBuckets), then the
// lists). A decal is on a face turned towards its normal (60 degrees at most) whose plane passes within n.w of its
// middle, over its rectangle (projected along its normal), as clipToWorld laid the meshes. Spreading (a pool, a run),
// darkening (drying), showing and fading are worked out from its age, as appendDecal's; with retro textures on decals,
// read through their set: m = its texel (premultiplied, times its colour) + 1 - its alpha, on the texture as the
// meshes' modulating blend put it on the lit scene (multiplications: in any order).
struct Decal
{
	vec4	centre; // xyz its middle, w its cell in the atlas (8 x 5)
	vec4	u; // xyz its length's way (a unit), w half its length
	vec4	v; // xyz its width's way, w half its width
	vec4	n; // xyz the normal of the surface it was laid on, w how far from its plane a surface takes it
	vec4	time; // x when it shows (DecalClock.x's clock), y seconds it spreads over (0: at once), z from this part of its size, w how much darker it gets (+2: spreading from its -u end, a run)
	vec4	carve; // x its crater's depth in units (0: flat), y its radius, z its rim's height over its depth, w its dark core's part of the radius + 2 x its shape (0 a pit, 1 a nail's hole, 2 a blast's crater)
};
QVR_VIEW_BUFFER(QVR_VS_DECALS) DecalBuffer
{
	Decal Decals[];
};
QVR_VIEW_BUFFER(QVR_VS_DECALGRID) DecalGridBuffer
{
	uint DecalGrid[];
};
QVR_VIEW_IMAGE(QVR_VI_DECAL_ATLAS) QVR_MP sampler2D DecalAtlas;
#if !NO_DECAL_RETRO // the retro reads once more, of an image
#define QVR_IMAGE_FORM 1
#include "common/texture_form.glsl"
#include "common/retro_samplers.glsl"
#undef QVR_IMAGE_FORM
#include "common/texture_form.glsl"
#endif

// How far along the surface the parallax mapping moved this pixel's texture coordinates (by duv), in the world.
vec3 ParallaxShiftWorld(vec2 duv, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy)
{
	float det = duvdx.x * duvdy.y - duvdx.y * duvdy.x;
	if (abs(det) < 1e-12)
		return vec3(0.0);
	float a = (duv.x * duvdy.y - duv.y * duvdy.x) / det;
	float b = (duvdx.x * duv.y - duvdx.y * duv.x) / det;
	return dpdx * a + dpdy * b;
}
// ... and back: a move along the surface (in the world) as one of its texture coordinates (none if the frame is flat).
vec2 WorldShiftUV(vec3 s, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy)
{
	float xx = dot(dpdx, dpdx), xy = dot(dpdx, dpdy), yy = dot(dpdy, dpdy);
	float det = xx * yy - xy * xy;
	if (abs(det) < 1e-20)
		return vec2(0.0);
	float sx = dot(dpdx, s), sy = dot(dpdy, s);
	return duvdx * ((sx * yy - sy * xy) / det) + duvdy * ((sy * xx - sx * xy) / det);
}

// QVR: the carved decals (vr_decal_carve). A round mark's ragged edge: its radius's factor along dir (a few harmonics of
// the angle, made from the direction itself: no atan), turned by rot (each mark's own), `amount` of it.
float CarveRag(vec2 dir, vec2 rot, float amount)
{
	float c = dir.x * rot.x - dir.y * rot.y, s = dir.x * rot.y + dir.y * rot.x;
	return 1.0 + amount * (0.08 * (4.0 * c * c * c - 3.0 * c) + 0.06 * (2.0 * c * s) + 0.04 * (3.0 * s - 4.0 * s * s * s));
}
// A round mark's height at x (its radius 1): k.y its depth, k.z its rim's height, k.w its shape (0 a pit: a bowl; 1 a
// nail's hole: steep walls; 2 a blast's crater: wide and smooth; 3 a blunt blow's dent: shallow, rounded).
float CarveProfile(float x, vec4 k)
{
	float x2 = x * x, b = max(1.0 - x2, 0.0);
	float bowl = k.w < 0.5 ? b : k.w < 1.5 ? sqrt(max(1.0 - x2 * x2, 0.0)) : k.w < 2.5 ? b * (1.0 - 0.35 * x2) : b * sqrt(b);
	float rr = (x - 1.0) / (k.w > 2.5 ? 0.4 : k.w > 1.5 ? 0.35 : 0.25);
	return -k.y * bowl + k.z * exp(-rr * rr);
}
// A blade's groove (shape 4) at q: along u its length (k.x * e each way), across v its width (k.x each way), its depth
// and width tapering to its ends, a rounded V across. facet: a straight V, the taper in 3 steps each way.
float CarveGroove(vec2 q, vec4 k, float e, bool facet)
{
	float xs = abs(q.x) / (k.x * e), ta;
	if (facet)
	{
		float xf = xs * 3.0, x0 = floor(xf) * (1.0 / 3.0), x1 = x0 + 1.0 / 3.0;
		ta = mix(sqrt(max(1.0 - x0 * x0, 0.0)), sqrt(max(1.0 - x1 * x1, 0.0)), fract(xf));
	}
	else
		ta = sqrt(max(1.0 - xs * xs, 0.0));
	float yn = abs(q.y) / (k.x * (0.3 + 0.7 * ta));
	float v = max(1.0 - yn, 0.0);
	v = facet ? v : v * (2.0 - v);
	float rr = (yn - 1.0) / 0.35;
	return (-k.y * v + k.z * exp(-rr * rr)) * ta;
}
// A carved mark's height over the surface at q (in units, about its middle, along its u and v), k: its radius (a
// groove's half width), depth, rim's height and shape (CarveProfile's, 4 a groove e times as long as wide); rot turns its
// ragged edge. facet (vr_decal_carve_style 2): low-poly, flat facets: 8 sides round, 3 rings out (a polygon's corners on
// the ragged edge, the height linear across each ring of each side).
float CarveHeight(vec2 q, vec4 k, vec2 rot, float e, bool facet)
{
	if (k.w > 3.5)
		return CarveGroove(q, k, e, facet);
	float amount = k.w > 2.5 ? 0.5 : 1.0;
	if (facet)
	{
		const float sec = 0.78539816;
		float i0 = floor(atan(q.y, q.x == 0.0 && q.y == 0.0 ? 1.0 : q.x) / sec) * sec;
		vec2 d0 = vec2(cos(i0), sin(i0)), d1 = vec2(d0.x - d0.y, d0.x + d0.y) * 0.70710678; // (the next corner: 45 degrees on)
		vec2 v0 = d0 * (k.x * CarveRag(d0, rot, amount)), v1 = d1 * (k.x * CarveRag(d1, rot, amount));
		float x = (q.x * (v1.y - v0.y) + q.y * (v0.x - v1.x)) / (v0.x * v1.y - v0.y * v1.x); // q = a v0 + b v1: x = a + b
		float xf = x * 3.0, x0 = floor(xf) * (1.0 / 3.0);
		return mix(CarveProfile(x0, k), CarveProfile(x0 + 1.0 / 3.0, k), fract(xf));
	}
	float r = length(q);
	vec2 dir = r > 1e-4 ? q / r : vec2(1.0, 0.0);
	return CarveProfile(r / (k.x * CarveRag(dir, rot, amount)), k);
}
// The retro style (vr_decal_carve_style 1): q moved to the middle of the wall's texel block it is in (toB: the mark's
// u, v to the texture's blocks; b0: the blocks at its middle; fromB back).
vec2 CarveSnap(vec2 q, bool snap, mat2 toB, mat2 fromB, vec2 b0)
{
	return snap ? fromB * (floor(toB * q + b0) + 0.5 - b0) : q;
}
// The height the ray meets: snapped, a block's height is its middle's, in steps of a quarter of the depth.
float CarveSample(vec2 q, vec4 k, vec2 rot, float e, bool facet, bool snap, mat2 toB, mat2 fromB, vec2 b0)
{
	if (!snap)
		return CarveHeight(q, k, rot, e, facet);
	float st = max(k.y * 0.25, 0.05);
	return floor(CarveHeight(CarveSnap(q, true, toB, fromB, b0), k, rot, e, false) / st + 0.5) * st;
}

// Distance to the closest exposed polygon edge. A world-space grain keeps
// facets continuous across T-junctions and unchanged when a cut is widened.
float RimGrain(vec3 p)
{
	vec3 a = fract(floor(p) * vec3(0.1031,0.11369,0.13787));
	a += dot(a,a.yzx + 19.19);
	return fract((a.x + a.y) * a.z);
}

float RimHeight(vec3 p, float d, float width, float scale)
{
	vec3 skew = p + 0.48 * p.zxy - 0.33 * p.yzx;
	float rock = RimGrain(skew * (2.1 / scale));
	float grit = RimGrain(skew * (8.0 / scale));
	float t = d / width + 0.37 * (rock - 0.5) + 0.14 * (grit - 0.5);
	float lip = smoothstep(0.34,0.55,t) * (1.0-smoothstep(0.55,0.73,t));
	return (1.0-smoothstep(0.38,0.68,t)) * (0.95 - 0.72 * t + (grit - 0.5) * 0.19) - lip * 0.11;
}

// vr_decals.cpp RimField. The hash is by tile in the dominant projection.
// Resolve the actual plane against the owning strip (overlapping floors, the
// opposite side of a wall). Zero means no coverage. Entries are one-based.
uint BakedRim(uint base, vec3 q, vec3 facing)
{
    vec3 a=abs(facing);
    int z=a.x>=a.y && a.x>=a.z ? 0 : a.y>=a.z ? 1 : 2;
    ivec2 pixel=ivec2(floor(vec2(q[(z+1)%3],q[(z+2)%3])));
    ivec2 tile=pixel>>4;
    uint h=uint(tile.x)*73856093u ^ uint(tile.y)*19349663u ^ uint(z)*83492791u;
    uint cell=uint((pixel.y&15)*16+(pixel.x&15));
    for(uint i=DecalGrid[base+(h&2047u)]; i!=0u; i=DecalGrid[base+i])
    {
        if(DecalGrid[base+i+1u]!=uint(tile.x) || DecalGrid[base+i+2u]!=uint(tile.y)) continue;
        uint pair=DecalGrid[base+i+4u+(cell>>1)];
        uint id=(pair>>((cell&1u)*16u))&65535u;
        if(id==0u) continue;
        uint k=DecalGrid[base-id];
        vec4 n=Decals[k].n;
        if(dot(n.xyz,facing)>0.99 && abs(dot(q-Decals[k].centre.xyz,n.xyz))<=n.w)
            return k+1u;
    }
    return 0u;
}

// The first carved decal at p (where the parallax mapping put the surface; q its own point, facing its normal, dpdx and
// dpdy its derivatives across the screen): the eye's ray marched into its crater (parallax occlusion: steps down from
// its rim's top to its floor, the hit refined between the last two), as many steps as the ray crosses pixels (fewer far
// off, 3 at least, DecalCarve.z at most). shift: how far along the surface the hit is from p; bend: its normal there
// less the decal's; dark: its colour's factor (deeper darker, its core darker still); light: where the baked light is
// guessed to come from (its v: turned towards the light that reaches it, vr_decals.cpp). Flat (false): none here,
// beyond DecalCarve.w, or one spanning a pixel or two (it flattens as it shrinks, and as it fades out). tuv: the
// texture's coordinates at p, duvdx and duvdy their derivatives, grid: its texel blocks across it (the retro style's;
// DecalCarve.z's 128s: the style, 0 smooth, 1 retro, 2 faceted, 3 retro on retro textures' blocks, else smooth).
bool CarveAt(vec3 p, vec3 q, vec3 facing, vec3 dpdx, vec3 dpdy, vec2 tuv, vec2 duvdx, vec2 duvdy, vec2 grid, out vec3 shift, out vec3 bend, out float dark, out vec3 light, out float spall)
{
	spall = 0.0;
	shift = vec3(0.0);
	bend = vec3(0.0);
	dark = 1.0;
	light = facing;
	uint mask = DecalGrid[0];
	ivec3 c = ivec3(floor(p / float(mask >> 24)));
	mask &= 0xffffffu;
	uint h = (uint(c.x) * 73856093u) ^ (uint(c.y) * 19349663u) ^ (uint(c.z) * 83492791u);
	uint bucket = DecalGrid[1u + (h & mask)];
	uint first = 3u + mask + (bucket >> 8), count = bucket & 255u;
	uint field=DecalGrid[2u+mask];
    if(count==0u && field==0u)
        return false;
	vec3 eye = p - EyePos;
	float dist = length(eye);
	float fade = 1.0 - smoothstep(0.5 * DecalCarve.w, DecalCarve.w, dist);
	if (fade <= 0.0)
		return false;
	vec3 view = eye / max(dist, 1e-3);
	float foot = max(max(length(dpdx), length(dpdy)), 1e-4); // units a pixel
	float style = floor(DecalCarve.z * (1.0 / 128.0)), maxSteps = DecalCarve.z - 128.0 * style;
	if (style > 2.5)
		style = Retro > 0 && RetroP0.w > 0.0 && RetroFar < 1.0 ? 1.0 : 0.0;
	bool facet = style > 1.5, retro = style > 0.5 && style < 1.5 && grid.x > 0.0 && grid.y > 0.0;
	float nearest = 1.0;
	uint rimIndex = 0u;
    if(field==0xffffffffu)
    {
        for(uint k=0u;k<count;++k)
        {
            uint at=DecalGrid[first+k];
            vec4 c4=Decals[at].centre;
            if(c4.w>=0.0) continue;
            vec4 n4=Decals[at].n;
            vec3 delta=q-c4.xyz;
            if(dot(facing,n4.xyz)<0.99 || abs(dot(delta,n4.xyz))>n4.w) continue;
            vec4 cv=Decals[at].carve;
            float along=max(abs(dot(delta,Decals[at].u.xyz))-cv.z,0.0);
            float d=length(vec2(along,dot(delta,Decals[at].v.xyz)))/cv.y;
            if(d<nearest) {nearest=d; rimIndex=at;}
        }
    }
    else if(field!=0u)
    {
        uint id=BakedRim(field,q,facing);
        if(id!=0u)
        {
            rimIndex=id-1u;
            Decal edge=Decals[rimIndex];
            vec3 delta=q-edge.centre.xyz;
            float along=max(abs(dot(delta,edge.u.xyz))-edge.carve.z,0.0);
            nearest=length(vec2(along,dot(delta,edge.v.xyz)))/edge.carve.y;
        }
    }
    if(nearest<0.76) count=0u;
	for (uint k = 0u; k < count; k++)
	{
		uint at = DecalGrid[first + k];
		vec4 cv = Decals[at].carve;
		if (cv.x <= 0.0) // flat (blood, a scorch of lightning): the early way out
			continue;
		vec4 n4 = Decals[at].n, c4 = Decals[at].centre;
		if (dot(facing, n4.xyz) < 0.5 || abs(dot(c4.xyz - q, facing)) > n4.w)
			continue;
		vec4 u4 = Decals[at].u, v4 = Decals[at].v;
		if (c4.w < 0.0) continue;
		vec3 off = p - c4.xyz;
		vec2 q0 = vec2(dot(off, u4.xyz), dot(off, v4.xyz));
		float R = cv.y;
		float el = cv.w > 7.5 ? max(u4.w / max(v4.w, 1e-3), 1.0) : 1.0; // a groove's length over its width
		vec2 sc = vec2(1.0 / el, 1.0), q0s = q0 * sc;
		float age = DecalClock.x - Decals[at].time.x;
		float a = clamp((DecalClock.y - age) / 5.0, 0.0, 1.0);
		float strength = fade * a * smoothstep(1.0, 3.0, R / foot); // (flattening far off, small on the screen, fading out)
		float D = cv.x * DecalCarve.x * strength;
		if (age < 0.0 || D < 0.02 || dot(q0s, q0s) > R * R * 9.0)
			continue;
		float rimH = D * cv.z * DecalCarve.y;
		float shape = floor(cv.w * 0.5);
		vec4 kk = vec4(R, D, rimH, shape);
		vec3 n = n4.xyz;
		float vz = min(dot(view, n), -0.12); // into it (grazing rays: their reach bounded)
		vec2 slope = vec2(dot(view, u4.xyz), dot(view, v4.xyz)) / -vz; // along it per unit down
		// the ray from the rim's top to the floor: missing the crater and its rim (1.6 radii), flat here
		vec2 ra = q0 - slope * rimH, rb = q0 + slope * D, ab = rb - ra;
		vec2 near = (ra + ab * clamp(-dot(ra, ab) / max(dot(ab, ab), 1e-8), 0.0, 1.0)) * sc;
		if (dot(near, near) > R * R * 2.56)
			continue;
		float ang = fract(sin(dot(c4.xyz, vec3(12.9898, 78.233, 37.719))) * 43758.5453) * 6.2831853;
		vec2 rot = vec2(cos(ang), sin(ang));
		// The retro style: the heights block by block, the wall's texel blocks (a block a pixel and a half wide or more)
		bool snap = false;
		mat2 toB = mat2(1.0), fromB = mat2(1.0);
		vec2 b0 = vec2(0.0);
		if (retro)
		{
			toB = mat2(WorldShiftUV(u4.xyz, duvdx, duvdy, dpdx, dpdy) * grid, WorldShiftUV(v4.xyz, duvdx, duvdy, dpdx, dpdy) * grid);
			float bd = abs(determinant(toB));
			snap = bd > 1e-8 && inversesqrt(bd) > foot * 1.5;
			if (snap)
			{
				fromB = inverse(toB);
				b0 = tuv * grid - toB * q0;
			}
		}
		float steps = clamp(ceil(length(ab) / foot * 0.5) + 2.0, 3.0, max(maxSteps, 3.0));
		float ds = (D + rimH) / steps;
		float s0 = -rimH, g0 = s0 + CarveSample(ra, kk, rot, el, facet, snap, toB, fromB, b0), s1 = s0, g1 = g0; // g: the ray's depth past the surface's
		for (float i = 1.0; i <= steps; i += 1.0)
		{
			s1 = -rimH + ds * i;
			g1 = s1 + CarveSample(q0 + slope * s1, kk, rot, el, facet, snap, toB, fromB, b0);
			if (g1 >= 0.0)
				break;
			s0 = s1;
			g0 = g1;
		}
		float sh = g1 > g0 && !snap ? mix(s0, s1, clamp(-g0 / (g1 - g0), 0.0, 1.0)) : s1;
		vec2 qh = q0 + slope * sh;
		vec2 qn = CarveSnap(qh, snap, toB, fromB, b0); // (snapped: the block's normal, its middle's)
		float e = max(R * 0.06, 0.02);
		float h0 = CarveHeight(qn, kk, rot, el, facet);
		float hh = snap ? CarveSample(qh, kk, rot, el, facet, snap, toB, fromB, b0) : h0;
		vec2 g = vec2(CarveHeight(qn + vec2(e, 0.0), kk, rot, el, facet) - h0, CarveHeight(qn + vec2(0.0, e), kk, rot, el, facet) - h0) / e;
		bend = normalize(n - u4.xyz * g.x - v4.xyz * g.y) - n;
		shift = u4.xyz * (qh.x - q0.x) + v4.xyz * (qh.y - q0.y);
		float deep = clamp(-hh / D, 0.0, 1.0);
		float core = cv.w - 2.0 * shape;
		dark = 1.0 - 0.45 * deep * deep;
		if (core > 0.0)
			dark *= mix(0.22, 1.0, smoothstep(core * 0.55, core, length(qn) / R));
		dark = mix(1.0, dark, strength);
		light = normalize(n * 0.6 + v4.xyz * 0.8);
		return true;
	}
	if (nearest < 1.0)
	{
		Decal rim = Decals[rimIndex];
		vec3 n = rim.n.xyz, u = rim.u.xyz, v = rim.v.xyz;
		// Irregular bite along the perimeter. Sample in world space once,
		// so adjacent segments and both eyes agree even at a corner.
		vec3 phase = q * (1.0 / rim.carve.y);
		float ridge = 0.42*sin(dot(phase,vec3(2.62,3.83,2.15)))
		            + 0.28*sin(dot(phase,vec3(6.43,-4.79,7.91)))
		            + 0.17*sin(dot(phase,vec3(-12.2,15.31,9.6)));
		float span = clamp(0.73 + ridge + 0.29*(RimGrain(phase*5.7)-0.5),0.22,1.31);
		float width = rim.carve.y * span;
		float strength = fade * smoothstep(0.8, 3.0, width/foot);
		float depth = width * min(1.6, DecalCarve.x) * strength;
		vec3 ray = (view - n * dot(view,n)) / max(-dot(view,n),0.45);
		vec3 rel = q - rim.centre.xyz;
		vec3 across = rel - u * clamp(dot(rel,u),-rim.carve.z,rim.carve.z);
		float d = length(across);
		vec3 side = d > 0.02 ? across / d : v;
		// Intersect a stepped bevel, then interpolate the last interval.
		float s = -0.12, prev = s;
		for (int j=0; j<9; ++j)
		{
			float stepDepth = s * depth;
			float gap = s - RimHeight(q + ray*stepDepth, max(0.0,d+dot(ray,side)*stepDepth),width,rim.carve.y);
			if (gap >= 0.0)
			{
				s -= 0.15 * clamp(gap / max(0.0001,gap-prev),0.0,1.0);
				break;
			}
			prev=gap;
			s+=0.15;
		}
		shift = q-p + ray * (s * depth);
		vec3 hit = p+shift;
		float t = max(0.0,d+dot(ray,side)*s*depth);
		float h = RimHeight(hit,t,width,rim.carve.y);
		float e = width * 0.07;
		float gu = RimHeight(hit+u*e,t+dot(side,u)*e,width,rim.carve.y)-h;
		float gv = RimHeight(hit+v*e,t+dot(side,v)*e,width,rim.carve.y)-h;
		float mask = 1.0-smoothstep(0.72,0.98,nearest);
		bend = (normalize(n+(u*gu+v*gv)*(depth/e))-n)*mask;
		shift *= mask;
		float grain = RimGrain(hit * 1.45);
		float face = mix(1.68,0.34,smoothstep(0.34,1.0,h)) * (0.78 + grain*0.44);
		spall = strength * mask * smoothstep(0.01,0.085,abs(h));
		// Thin fractures radiate past the lip. Stable coordinates along
		// the wall keep the fissures in place between the two views.
		float x = dot(q,u)/rim.carve.y;
		float y = dot(q,v)/rim.carve.y;
		float lane = floor(x);
		float seed = RimGrain(vec3(lane, floor(dot(q,n)), 3.0));
		float fork = fract(seed*31.71);
		float reach = 0.43 + 0.57*fract(seed*17.53);
		float r = nearest;
		float kink = abs(fract(y*3.1+seed)-0.5)*0.109 + abs(fract(y*7.7-seed)-0.5)*0.042;
		float line = fract(x)-0.5 + (seed-0.5)*(r-0.38)*0.95 + kink-0.038;
		float branch = abs(line + (r-0.45)*(fork-0.5)*1.24 + 0.013*sin(y*42.0));
		float crack = min(abs(line), fork>0.45 && r>0.45 && r<reach*0.87 ? branch*1.65 : 1.0);
		float aa = max(0.004,foot/rim.carve.y*0.5);
		float ink = (1.0-smoothstep(0.0,0.018*(1.0-r)+aa,crack))*(1.0-smoothstep(reach-0.12,reach,r));
		dark = mix(1.0, face, spall) * (1.0 - ink * mask * strength * min(0.78,0.018/aa));
		light = normalize(n*0.80 - v*0.60);
		return true;
	}
	return false;
}

// The decals' colour on the texture at p (where the parallax mapping put it; q: the surface's own point there, facing
// its normal, dpdx and dpdy its derivatives across the screen). Blood decals union via min() so overlapping pools/flows
// never double-darken; non-blood decals (scorches, chips, scuffs) multiply normally.
vec3 DecalsAt(vec3 p, vec3 q, vec3 facing, vec3 dpdx, vec3 dpdy, out vec3 out_blood_m, out float out_blood_cover, out float out_blood_fresh)
{
	QVR_MP vec3 m = vec3(1.0);
	out_blood_m = vec3(1.0);
	out_blood_cover = 0.0;
	out_blood_fresh = 0.0;
	uint mask = DecalGrid[0];
	ivec3 c = ivec3(floor(p / float(mask >> 24)));
	mask &= 0xffffffu;
	uint h = (uint(c.x) * 73856093u) ^ (uint(c.y) * 19349663u) ^ (uint(c.z) * 83492791u);
	uint bucket = DecalGrid[1u + (h & mask)];
	uint first = 3u + mask + (bucket >> 8), count = bucket & 255u;
	const vec2 inset = vec2(0.5 / 2048.0, 0.5 / 1280.0);
	const vec2 cellsize = vec2(1.0 / 8.0, 1.0 / 5.0);
	const vec2 span = cellsize - 2.0 * inset;
	for (uint k = 0u; k < count; k++)
	{
		// read member by member, each test as soon as its members are in (qworld: most listed decals are rejected after
		// 2 of the 6 vec4 loads, not after all of them; the carve member never read)
		uint di = DecalGrid[first + k];
		Decal d;
		d.n = Decals[di].n;
		d.centre = Decals[di].centre;
		if (d.centre.w < 0.0 || dot(facing, d.n.xyz) < 0.5 || abs(dot(d.centre.xyz - q, facing)) > d.n.w) // its middle within n.w of this face's plane
			continue;
		// outside its rectangle at its full size (it only spreads to it; a little larger, for rounding): no more worked out
		vec3 off = p - d.centre.xyz;
		d.u = Decals[di].u;
		if (abs(dot(off, d.u.xyz)) > d.u.w * 1.001 + 0.01)
			continue;
		d.v = Decals[di].v;
		if (abs(dot(off, d.v.xyz)) > d.v.w * 1.001 + 0.01)
			continue;
		d.time = Decals[di].time;
		float age = DecalClock.x - d.time.x;
		float a = clamp((DecalClock.y - age) / 5.0, 0.0, 1.0);
		if (age < 0.0 || a <= 0.0)
			continue;
		bool run = d.time.w >= 1.5;
		float darken = run ? d.time.w - 2.0 : d.time.w;
		float s = 1.0;
		if (d.time.y > 0.0)
		{
			float t = 1.0 - min(1.0, age / d.time.y);
			s = d.time.z + (1.0 - d.time.z) * (1.0 - t * t);
		}
		float su = max(s, 1e-3), sv = run ? 1.0 : su;
		// where in it at its full size: drawn in towards where it spreads from (its middle; a run's top, its -u end)
		float from = run ? -d.u.w : 0.0;
		vec2 st = vec2((from + (dot(off, d.u.xyz) - from) / su) / d.u.w, dot(off, d.v.xyz) / (sv * d.v.w)) * 0.5 + 0.5;
		if (any(lessThan(st, vec2(0.0))) || any(greaterThan(st, vec2(1.0))))
			continue;
		int cell = int(d.centre.w + 0.5);
		bool blood = cell < 8 || (cell >= 16 && cell <= 28) || cell >= 31;
		// blood but a pool is baked as soon as it has spread (bakeSettled): darkened and dried by then, as it is baked; in
		// its own time with no layer to bake it (DecalClock.z 2)
		float settle = max(d.time.y, blood && !(cell >= 23 && cell <= 25) && DecalClock.z < 1.5 ? 0.25 : 8.0);
		float dark = 1.0 - darken * min(1.0, age / settle);
		float fresh = 1.0 - smoothstep(0.0, DecalClock.z < 1.5 ? min(BloodSheen.z, settle) : BloodSheen.z, age);
		vec2 at = vec2(float(cell % 8), float(cell / 8)) * cellsize + inset + st * span;
		vec2 k2 = 0.5 * span / vec2(su * d.u.w, sv * d.v.w);
		vec2 gx = vec2(dot(dpdx, d.u.xyz), dot(dpdx, d.v.xyz)) * k2;
		vec2 gy = vec2(dot(dpdy, d.u.xyz), dot(dpdy, d.v.xyz)) * k2;
		// with retro textures on decals (vr_retro): as the meshes' shader read them, the atlas's whole size its Quake
		// texels; blocky, pulled to the palette, premultiplied (not in the programs made without them, NO_DECAL_RETRO:
		// R_ChooseBModelProgram's while the decals have no retro set; the code alone cost a quarter of the marks' time)
#if !NO_DECAL_RETRO
		if (DecalClock.w > 0.5)
		{
			// the world's own retro set (its normal and specular maps are read after): kept, the decal's own used here
			int world_retro = Retro;
			vec4 world_p0 = RetroP0, world_p1 = RetroP1, world_p2 = RetroP2;
			vec2 world_grid = RetroGrid;
			float world_far = RetroFar;
			Retro = 0;
			RetroBegin(DecalClock.w, vec2(2048.0, 1280.0), gx, gy, dpdx, dpdy, facing);
			if (Retro > 0)
			{
				RetroLodReads = true;
				vec4 q = RetroQuantPremul(RetroSample(DecalAtlas, at, gx, gy, false) * vec4(vec3(a * dark), a), floor(at * RetroGrid));
				RetroLodReads = false;
				QVR_MP vec3 cm = q.rgb + (1.0 - q.a);
				if (blood)
				{
					out_blood_m = min(out_blood_m, cm);
					out_blood_cover = max(out_blood_cover, q.a);
					if (BloodSheen.w > 0.5)
						out_blood_fresh = max(out_blood_fresh, fresh * q.a);
				}
				else
					m *= cm;
			}
			bool decal_retro = Retro > 0;
			Retro = world_retro;
			RetroP0 = world_p0;
			RetroP1 = world_p1;
			RetroP2 = world_p2;
			RetroGrid = world_grid;
			RetroFar = world_far;
			if (decal_retro)
				continue;
		}
#endif
		// filtered over the pixel's footprint by hand: the mip level of its narrower way, up to 4 reads along the longer
		// (textureGrad's own, in llvmpipe, put a faint line along some rows of pixel quads)
		vec2 tx = gx * vec2(2048.0, 1280.0), ty = gy * vec2(2048.0, 1280.0);
		float lx = dot(tx, tx), ly = dot(ty, ty);
		vec2 major = lx > ly ? gx : gy;
		float lmajor = sqrt(max(lx, ly)), lminor = sqrt(min(lx, ly));
		float reads = clamp(ceil(lmajor / max(lminor, 1e-4)), 1.0, 4.0);
		float lod = log2(max(max(lminor, lmajor / reads), 1e-4));
		QVR_MP vec4 texel = vec4(0.0);
		for (float r = 0.0; r < reads; r += 1.0)
			texel += textureLod(DecalAtlas, at + major * ((r + 0.5) / reads - 0.5), lod);
		texel /= reads;
		QVR_MP vec3 cm = texel.rgb * (a * dark) + (1.0 - texel.a * a);
		if (blood)
		{
			float ba = texel.a * a;
			out_blood_m = min(out_blood_m, cm);
			out_blood_cover = max(out_blood_cover, ba);
			if (BloodSheen.w > 0.5)
				out_blood_fresh = max(out_blood_fresh, fresh * ba);
		}
		else
			m *= cm;
	}
	return m;
}
