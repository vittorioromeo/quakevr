#include "common/framedata.glsl"
#include "ambient/rainmap.glsl"
#include "ambient/flash_open.glsl"
#include "ambient/wind.glsl"

#include "ambient/grass.glsl"

// The same 72-byte GrassInstance in both passes. The atlas needs a variable stride (every nth blade).
#if GRASS_SHADOW
QVR_BUFFER(0) readonly buffer ShadowBlades { vec2 BladeData[]; };
#else
layout(location=0) in vec4 in_posHeight;  // xyz: root world pos, w: base blade height
layout(location=1) in vec4 in_normYaw;    // xyz: floor normal, w: yaw (radians; forward splays out of the tuft)
layout(location=2) in vec4 in_lightWidth; // rgb: the floor's lightmap, a: +half width (land) or -half width (underwater)
layout(location=3) in vec4 in_floorSeed;  // rgb: the floor's colour under the tuft, a: the blade's seed [0, 1)
layout(location=4) in uvec4 in_lightStyles; // grassshade: up to 4 light styles, each style * 256 + its share of the light (0-255)
#endif
QVR_BLOCK
{
	// grassshade: the blades near you into the flashlight's shadow tile (depth only: vr_grass.cpp drawShadow)
	mat4 GrassShadowViewProj; // the tile's view-projection (vr_lighting.cpp viewProj)
	vec4 GrassShadowReach;    // xyz: where the reach is from (you), w: its radius (units)
	// The bend map (vr_grassbend.cpp), a texel a cell: x the push (snorm16 x2, times 8), y the crush and the bottom's
	// height (snorm16 x2, the height times 8192), z when written (float bits; 0 nothing), w its spring-back time and
	// the push's vertical reach (half x2)
	QVR_TEX GrassBendMap_;
	// The burn map (vr_grassburn.cpp): RGBA8 (r the burn, g grasscut's cut, b alight: 1 as it catches to 0), a texel a cell of 8 units, a 256-unit chunk a
	// 32x32 tile at its key mod 32
	QVR_TEX GrassBurnMap_;
	int GrassStride;
};
#define GrassBendMap QVR_U2D(GrassBendMap_)
#define GrassBurnMap QVR_2D(GrassBurnMap_)
#if !GRASS_SHADOW
// grassshade: the floor's light under the tuft at its light styles' levels now (as the world's lightmap); no styles:
// the light as it is (a marker's), a style left out (past the table) at its level 1
#define QVR_STYLED_LIGHT_NAME GrassStyledLight
#define QVR_STYLED_LIGHT_STYLES vec4(in_lightStyles)
#define QVR_STYLED_LIGHT_TABLE GrassLightStyles
#define QVR_STYLED_LIGHT_LO 0.06
#include "ambient/styled_light.glsl"
#endif

#include "ambient/grass_thin.glsl"

layout(location=0) out vec3 out_color;
layout(location=1) out vec3 out_viewVec;
layout(location=2) out vec4 out_blade; // x: across (units), y: along (units), z: its length, w: its seed
layout(location=3) out vec4 out_fire;  // grassfire: x: the blade's burn 0..1, y: its embers 1..0, z: the glow (0: not alight), w: across, -1..1

float GrassLuma(vec3 c)
{
	return dot(c, vec3(0.299, 0.587, 0.114));
}

#include "ambient/fire_clock.glsl"

// The dynamic lights' shadow maps (vr_lighting.cpp; the world's ShadowAtlas, unit 4)
QVR_VIEW_IMAGE(QVR_VI_SHADOWS) sampler2DShadow ShadowAtlas;

// How much of dynamic light i reaches pos (n: the floor's normal, the receiver's offset), 0..1: its shadow map read as
// the world reads it (lighting/shadows.glsl: SpotShadowAt for a spot's one tile, ShadowOffset + ShadowFace for six faces),
// a 2x2 filter; let through by its fading share as LightShadow
float GrassShadow(int i, vec3 pos, vec3 n)
{
	vec4 sh = GrassDlightShadow[i];
	float size = sh.z;
	vec3 d = pos - GrassDlightPosRad[i].xyz;
	float k = 1.0 - 8.0 / size; // (SHADOW_BORDER 4, SHADOW_NEAR 1)
	float grazing = 1.0 - clamp(dot(n, -d) / max(length(d), 1e-3), 0.0, 1.0);
	vec2 texel;
	float z;
	if (sh.w > 0.0)
	{
		vec3 fwd = normalize(GrassDlightSpot[i].xyz);
		vec3 right = normalize(cross(fwd, abs(fwd.z) < 0.9 ? vec3(0., 0., 1.) : vec3(1., 0., 0.)));
		vec3 up = cross(right, fwd);
		d += n * (2.0 * max(dot(d, fwd), 1.0) * sh.w / max(size - 8.0, 1.0)) * ShadowBias * (1.0 + grazing);
		z = max(dot(d, fwd), 1.0);
		vec2 st = clamp(vec2(dot(d, right), dot(d, up)) / (z * sh.w), -1.0, 1.0);
		texel = sh.xy + (st * (0.5 * k) + 0.5) * size;
	}
	else
	{
		vec3 a = abs(d);
		d += n * (2.0 * max(a.x, max(a.y, a.z)) / max(size - 8.0, 1.0)) * ShadowBias * (1.0 + grazing);
		a = abs(d);
		bool bx = a.x >= a.y && a.x >= a.z, by = !bx && a.y >= a.z;
		z = max(bx ? a.x : by ? a.y : a.z, 1.0);
		bool neg = (bx ? d.x : by ? d.y : d.z) <= 0.;
		vec2 st = bx ? vec2(d.y, d.z) : by ? vec2(d.x, d.z) : vec2(d.y, d.x);
		st.x = (bx != neg) ? -st.x : st.x;
		float cell = (bx ? 0. : by ? 2. : 4.) + (neg ? 1. : 0.);
		vec2 org = vec2(cell < 3. ? cell : cell - 3., cell < 3. ? 0. : 1.);
		texel = sh.xy + org * size + (st / z * (0.5 * k) + 0.5) * size;
	}
	float ref = 1.0 / z * (1.0 + 0.002 * ShadowBias);
	vec2 inv = 1.0 / vec2(textureSize(ShadowAtlas, 0));
	float lit = 0.25 * (texture(ShadowAtlas, vec3((texel + vec2(-0.5, -0.5)) * inv, ref)) + texture(ShadowAtlas, vec3((texel + vec2(0.5, -0.5)) * inv, ref))
		+ texture(ShadowAtlas, vec3((texel + vec2(-0.5, 0.5)) * inv, ref)) + texture(ShadowAtlas, vec3((texel + vec2(0.5, 0.5)) * inv, ref)));
	return mix(lit, 1.0, GrassDlightColor[i].w);
}

// A bend map texel's decay (vr_grassbend.cpp decay): 1 when written and held 0.15 s (HOLD), easing out over dur,
// swinging past upright
float GrassDecay(float ageWritten, float dur, float spring)
{
	float age = ageWritten - 0.15;
	if (age <= 0.0)
		return 1.0;
	if (age >= dur)
		return 0.0;
	float f = age / dur;
	float rem = 1.0 - f;
	return rem * rem * (1.0 + 2.0 * f) * (1.0 - spring + spring * cos(f * 9.42477796));
}

void main()
{
#if GRASS_SHADOW
	int i = gl_InstanceIndex * GrassStride * 9;
	vec4 in_posHeight = vec4(BladeData[i], BladeData[i+1]);
	vec4 in_normYaw = vec4(BladeData[i+2], BladeData[i+3]);
	vec4 in_lightWidth = vec4(BladeData[i+4], BladeData[i+5]);
	vec4 in_floorSeed = vec4(BladeData[i+6], BladeData[i+7]);
#endif
	vec3 rootPos = in_posHeight.xyz;
	vec3 surfNorm = normalize(in_normYaw.xyz);
	float yaw = in_normYaw.w;
	bool underwater = (in_lightWidth.a < 0.0);
	float baseWidth = abs(in_lightWidth.a);
	float seed = in_floorSeed.a;
	// grasscut: a clipping falling or lying (vr_grasscut.cpp, its seed + 2): its own length and axis (in_normYaw), no
	// wind, lean, bending, burn or cut
	bool clip = (seed >= 2.0);
	seed = fract(seed);

	float time = GrassParams0.x;
	float windStrength = GrassParams0.y;
	float maxDist = GrassParams0.z;
	float heightScale = GrassParams0.w;
	int segments = int(GrassParams1.y + 0.5);
	int numDlights = int(GrassParams2.x + 0.5);
	bool interactOn = (GrassParams2.y > 0.5);
	float bendStrength = GrassParams2.z;
	float leanScale = GrassParams2.w;
	float tg = time * GrassParams3.x; // (the gusts' time)
	float maxBend = GrassParams3.z;

#if GRASS_SHADOW
	float dist = length(rootPos - GrassShadowReach.xyz); // (you: no eye's frame data in a shadow pass)
#else
	float dist = length(rootPos - EyePos);
#endif
	float wide;
	float distFade = GrassSize(seed, dist, wide);
	if (clip)
	{
		wide = 1.0;
		distFade = 1.0 - smoothstep(GrassParams1.x, maxDist, dist);
	}
	if (distFade <= 0.001)
	{
		gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
		out_color = vec3(0.0);
		out_viewVec = vec3(0.0);
		out_blade = vec4(0.0);
		out_fire = vec4(0.0);
		return;
	}
#if GRASS_SHADOW
	// (a blade past the reach left out: past the clip volume, its triangles culled)
	vec3 fromReach = rootPos - GrassShadowReach.xyz;
	if (dot(fromReach, fromReach) > GrassShadowReach.w * GrassShadowReach.w)
	{
		gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
		return;
	}
#endif

	int numVerts = segments * 2 + 1;
	bool isTip = (gl_VertexIndex >= numVerts - 1);
	int row = isTip ? segments : (gl_VertexIndex >> 1);
	float t = float(row) / float(segments);
	float side = isTip ? 0.0 : ((gl_VertexIndex & 1) == 0 ? -1.0 : 1.0);

	// Burnt (vr_grassburn.cpp): the burn under the root, if its chunk is in the map's window (filtered: a soft edge);
	// a burnt blade is shorter, pressed down, barely moved by wind or bending, scorched then charred
	// grasscut: the cut under the root, in the same texel (g): the stub's height over the floor (uncut reads as the
	// tallest blade: a cut's edge slopes up to its neighbours over a cell)
	float burn = 0.0;
	float cutH = 1.0e4;
	// grassfire: the fire on this blade. The map's blue is its cell's fire (1 waiting for the front to reach it, falling
	// to 0 over the cell's burn), its alpha 1 on a cell alight: blue / alpha is the fire among the alight cells only (a
	// blade at a burn's rim waits with them, not half burnt at once). Each blade then catches and burns down at its
	// own moment within its cell's time (fireQ 0..1), and its embers die after it (fireE 1..0).
	float fireQ = 0.0;
	float fireE = 0.0;
	float fireOn = 0.0; // (how much of it is in alight cells)
	if (GrassBurn0.y > 0.5 && !clip)
	{
		vec2 ch = floor(rootPos.xy / 256.0) - GrassBurn0.zw;
		if (ch.x >= 0.0 && ch.y >= 0.0 && ch.x < 32.0 && ch.y < 32.0)
		{
			// Kelp grows in isolated tufts. Read the cut in the root's own 8-unit cell so
			// empty neighbours don't average away a hit. It never scorches or catches fire.
			vec2 samplePos = underwater ? (floor(rootPos.xy / 8.0) + 0.5) * 8.0 : rootPos.xy;
			vec4 bc = textureLod(GrassBurnMap, samplePos / GrassBurn0.x, 0.0);
			burn = underwater ? 0.0 : bc.r;
			if (bc.g > 0.002)
				cutH = GrassParams1.z * (1.0 - bc.g);
			if (!underwater && bc.a > 0.004)
			{
				vec2 fire = QvrFireClock(1.0 - clamp(bc.b / bc.a, 0.0, 1.0), seed); // (burnall: the moss's and the webs' too)
				fireQ = fire.x;
				fireE = fire.y;
				fireOn = min(bc.a, burn);
			}
		}
	}
	// (as the moss's strands) the fire takes a blade from its tip down: the blade shortens, leans and stills as the
	// fire leaves it (burnNow: the burn less what the alight cells have yet to burn)
	float burnNow = burn - fireOn * (1.0 - fireQ);
	float still = 1.0 - burnNow * GrassBurn1.w;
	windStrength *= clip ? 0.0 : still;

	float fullH = clip ? in_posHeight.w * distFade
	                   : in_posHeight.w * heightScale * distFade * (1.0 - burnNow * (1.0 - GrassBurn1.x));
	float H = min(fullH, cutH * distFade);
	// a leaf's outline: widest a little above the root, tapering to a point; a cut one its own outline up to the cut
	float tw = t * H / max(fullH, 0.001);
	float W = baseWidth * wide * (1.0 - pow(tw, 1.8)) * (0.8 + 0.4 * tw) * (0.5 + 0.5 * distFade);

	// Blade local basis anchored to floor normal
	float cy = cos(yaw);
	float sy = sin(yaw);
	vec3 rawRight = vec3(cy, sy, 0.0);
	vec3 bladeRight = normalize(rawRight - surfNorm * dot(rawRight, surfNorm));
	vec3 bladeFwd = normalize(cross(surfNorm, bladeRight));

	// Its own lean (leanXY): splayed out of its tuft (forward), a few drooping, then wind or current, curving toward
	// the tip; things pushing it (pushXY) tilt it from the root; something on it (crush) lays it nearly flat
	float lr = fract(seed * 13.73);
	vec2 bendXY = clip ? vec2(0.0) : bladeFwd.xy * (leanScale * (underwater ? 0.5 : 1.0) * (0.35 + 1.5 * lr * sqrt(lr)));
	vec2 rawPush = vec2(0.0);
	vec2 pushXY = vec2(0.0);
	float crushOn = 0.0;   // (the most crush on it, 0..1)
	float crushBack = 0.0; // (springing back past upright: the most, <= 0)
	if (windStrength > 0.001)
	{
		if (underwater)
		{
			float ph1 = rootPos.x * 0.025 + rootPos.y * 0.018 + tg * 1.15;
			float ph2 = rootPos.x * 0.015 - rootPos.y * 0.028 + tg * 0.85;
			bendXY += vec2(sin(ph1), cos(ph2)) * (0.42 * windStrength);
		}
		else
		{
			float gust = sin(rootPos.x * 0.028 + rootPos.y * 0.019 + tg * 2.0) * 0.55
			           + sin(rootPos.x * 0.075 - rootPos.y * 0.062 + tg * 3.7) * 0.25;
			float flutter = sin(rootPos.x * 0.17 + rootPos.y * 0.13 + tg * 5.3) * 0.10;
			vec2 windDir = GrassParams3.w == 0.0 ? normalize(vec2(0.82, 0.57)) : vec2(cos(GrassParams3.w - 10.0), sin(GrassParams3.w - 10.0));
			vec2 perpDir = vec2(-windDir.y, windDir.x);
			bendXY += (windDir * (0.20 + 0.30 * gust) + perpDir * flutter) * windStrength;
		}
	}
	// The map's gusts (vr_wind.hpp): bent over the way they blow, shivering
	if (Wind[2].z > 0.0 && !underwater && !clip)
	{
		vec2 g = QvrGust(rootPos.xy, 0.0) * (Wind[2].z * still);
		bendXY += g * (1.0 + 0.20 * sin(tg * 9.0 + seed * 6.2831853 + rootPos.x * 0.05))
		        + vec2(-g.y, g.x) * (0.22 * sin(tg * 7.0 + seed * 17.0 + rootPos.y * 0.06));
	}

	// Interactive bending (vr_grassbend.cpp): the bend map's texel under the root (you, monsters, props, ragdolls,
	// shots and blasts splatted into it each frame; what they left springing back by its age), if the root's cell is
	// in its window; fading out toward the window's edge
	if (interactOn && !clip)
	{
		vec2 cell = floor(rootPos.xy / GrassMap0.x);
		vec2 off = cell - GrassMap0.zw;
		float halfCells = GrassMap0.y * 0.5 - 1.0;
		if (abs(off.x) < halfCells && abs(off.y) < halfCells)
		{
			int cells = int(GrassMap0.y + 0.5);
			ivec2 tc = (ivec2(cell) + 65536) & (cells - 1);
			uvec4 m = texelFetch(GrassBendMap, tc, 0);
			vec2 dr = unpackHalf2x16(m.w);
			float age = time - uintBitsToFloat(m.z);
			if (m.z != 0u && age >= 0.0 && age < dr.x + 0.15)
			{
				vec2 cz = unpackSnorm2x16(m.y);
				float up = rootPos.z - cz.y * 8192.0; // (the root over the bottom of what did it)
				float reach = max(abs(dr.y), 8.0);
				// Negative reach marks a hand or prop. Only the blades it actually grazes move.
				bool tips = dr.y < 0.0 && up <= 0.0;
				float limit = tips ? H : reach * (up > 0.0 ? 1.1 : 1.6);
				if (abs(up) < limit)
				{
					vec2 mapMid = (GrassMap0.zw + 0.5) * GrassMap0.x;
					float k = GrassDecay(age, dr.x, GrassMap1.z)
					        * (1.0 - smoothstep(GrassMap1.x, GrassMap1.y, length(rootPos.xy - mapMid)));
					k *= 1.0 - smoothstep(tips ? H * 0.65 : (up > 0.0 ? 0.8 * reach : 1.15 * reach), limit, abs(up));
					rawPush = unpackSnorm2x16(m.x);
					pushXY = rawPush * (8.0 * k * bendStrength);
					float onTop = 1.0 - smoothstep(H * 0.5, H, -up);
					float c = cz.x * k * onTop;
					crushOn = max(c, 0.0);
					crushBack = min(c, 0.0);
				}
			}
		}
	}

	pushXY *= still;
	crushOn *= still;
	crushBack *= still;
	bendXY += bladeFwd.xy * (burnNow * GrassBurn1.z); // (burnt: pressed down, out of its tuft)

	// The spine (vr_grass.cpp bladeSpine): equal segments, the one at s (its middle: 0 root, 1 tip) tilted by its lean
	// times s^1.4 (curving to the tip) plus its push times (root share + the rest times s) (leaning over from the root,
	// curving on up); crushed, toward a line crushAng off upright, splayed out of its tuft. Each at most the most bend
	// and never past 88 degrees (never into the floor); its length kept.
	float crushAng = GrassParams4.x;
	float rootShare = GrassParams4.y;
	float kOn = (crushAng > 0.0) ? clamp(crushOn, 0.0, 1.0) : 0.0;
	float kBack = (crushAng > 0.0) ? crushBack : 0.0;
	// Flatten along the push, keeping the tuft's own splay where pushes cancel.
	vec2 crushXY = bladeFwd.xy * crushAng;
	if (kOn > 0.0 || kBack < 0.0)
	{
		// Keep the stroke direction even on a weak return. kBack supplies the sign below.
		vec2 comb = kBack < 0.0 ? rawPush * (8.0 * bendStrength) : pushXY;
		float p = length(comb);
		crushXY = mix(crushXY, comb * (crushAng / max(p, 0.001)), smoothstep(0.0, 0.32, p));
	}
	float cap = min(max(maxBend, crushAng * kOn), 1.536);
	float segLen = H / float(segments);
	vec3 spine = vec3(0.0);
	for (int k = 0; k < 8; k++)
	{
		if (k >= row)
			break;
		float s = (float(k) + 0.5) / float(segments);
		float pushShare = rootShare + (1.0 - rootShare) * s;
		vec2 tilt = bendXY * pow(s, 1.4) + pushXY * pushShare;
		tilt = mix(tilt, crushXY, kOn) + crushXY * (kBack * pushShare);
		float tLen = length(tilt);
		vec3 bDir = (tLen > 0.0001) ? vec3(tilt / tLen, 0.0) : bladeFwd;
		bDir = bDir - surfNorm * dot(bDir, surfNorm);
		bDir = (dot(bDir, bDir) > 0.000001) ? normalize(bDir) : bladeFwd;
		float ang = min(tLen, cap);
		spine += (surfNorm * cos(ang) + bDir * sin(ang)) * segLen;
	}
	vec3 worldPos = rootPos + spine + bladeRight * (side * W);
#if GRASS_SHADOW
	gl_Position = GrassShadowViewProj * vec4(worldPos, 1.0);
#else

	// Colour: an olive, khaki or dead-straw blade (the floor's own colour mixed in), washed out, lit by the floor's light;
	// the fragment shader adds the dark root, lighter tip and the blocky mottled texels
	float ps = fract(seed * 7.31);
	vec3 pal;
	if (underwater)
		pal = mix(vec3(0.10, 0.16, 0.11), vec3(0.19, 0.25, 0.15), ps);
	else if (ps < 0.18)
		pal = vec3(0.15, 0.16, 0.08); // dark olive
	else if (ps < 0.45)
		pal = vec3(0.20, 0.21, 0.10); // olive
	else if (ps < 0.72)
		pal = vec3(0.25, 0.24, 0.12); // khaki
	else if (ps < 0.90)
		pal = vec3(0.30, 0.28, 0.14); // pale khaki
	else
		pal = vec3(0.36, 0.32, 0.17); // dead straw
	// (as bright as the floor's own texel under the tuft, times the palette's step: never a lit lawn on a dark floor)
	vec3 floorCol = in_floorSeed.rgb;
	float floorL = clamp(GrassLuma(floorCol), 0.05, 0.40);
	pal *= floorL / 0.22;
	vec3 floorAtPal = floorCol * (GrassLuma(pal) / max(GrassLuma(floorCol), 0.02));
	vec3 alb = mix(pal, floorAtPal, GrassLook1.x);
	alb = mix(alb, vec3(GrassLuma(alb)), GrassLook0.x) * GrassLook0.y;
	// (the farthest grass toward the ground's own colour: its end is no line)
	if (!clip)
		alb = mix(alb, floorCol, smoothstep(0.6, 1.0, dist / maxDist));
	// Burnt: scorched brown, then charred black (a little each its own)
	if (burn > 0.0)
	{
		vec3 scorched = vec3(0.17, 0.11, 0.05) * (floorL / 0.22) * GrassLook0.y;
		// (charred above the fire first: its front goes from the tip, 1, down past the root)
		float front = 1.05 - 1.3 * fireQ;
		float burnAlb = burn - fireOn * (1.0 - max(fireQ, smoothstep(front, front + 0.2, t)));
		alb = mix(alb, scorched, smoothstep(0.0, 0.5, burnAlb) * GrassBurn1.y);
		alb = mix(alb, vec3(0.03, 0.026, 0.022) * (0.7 + 0.6 * ps), smoothstep(0.45, 1.0, burnAlb) * GrassBurn1.y);
	}

	// Facet contrast across the blade's width + baked lightmap + live dynamic lights, each within its spot cone (the
	// flashlight's: the world's SpotCone; 1 for a point light) and its shadow map, as the world and models are lit
	float sideShade = 0.92 + 0.10 * side;
	vec3 light = GrassStyledLight(in_lightWidth.rgb);
	for (int i = 0; i < numDlights; i++)
	{
		vec4 dl = GrassDlightPosRad[i];
		vec3 tl = dl.xyz - worldPos;
		float d = length(tl);
		if (d < dl.w)
		{
			float atten = 1.0 - d / dl.w;
			vec4 sp = GrassDlightSpot[i];
			float lit = 1.0 - smoothstep(0.0, 1.0, sp.w + dot(sp.xyz, tl / max(d, 1e-3)));
			if (lit > 0.0 && GrassDlightShadow[i].z > 0.0)
				lit *= GrassShadow(i, worldPos, surfNorm);
			light += GrassDlightColor[i].rgb * (atten * atten * 1.15 * lit);
		}
	}

#define QVR_FLASH_PLANT_WHERE worldPos + vec3(0.0, 0.0, 2.0)
#include "ambient/flash_plant.glsl" // lightning on it
	out_color = alb * light * sideShade;
	// grassshade: contact shading (GrassLook1.w, vr_grass_contact): the base darker, down among the other blades
	out_color *= 1.0 - GrassLook1.w * 0.4 * (1.0 - t) * (1.0 - t);
	// grassfire: alight (the fragment shader draws the fire: its line, the glowing edges and tip, the embers left)
	out_fire = (fireQ > 0.0 && fireE > 0.0) ? vec4(fireQ, fireE, min(fireOn * 2.0, 1.0) * GrassParams4.z, side) : vec4(0.0);
	// Debug > Grass > Show the Bend Map: the blades dimmed, red the crush, green the push, blue springing back
	if (GrassMap1.w > 0.5)
		out_color = out_color * 0.3 + vec3(clamp(crushOn, 0.0, 1.0), clamp(length(pushXY) / 1.5, 0.0, 1.0), clamp(-crushBack * 4.0, 0.0, 1.0));
	// Debug > Grass > Show the Burn Map: the blades dimmed, orange the burn, blue the cuts
	if (GrassBurn0.y > 1.5)
		out_color = out_color * 0.3 + vec3(burn, burn * 0.45, cutH < 1.0e3 ? 0.8 : 0.0);
	out_blade = vec4(side * W, t * H, H, seed);
	out_viewVec = worldPos - EyePos;
	gl_Position = ViewProj * vec4(worldPos, 1.0);
#endif
}
