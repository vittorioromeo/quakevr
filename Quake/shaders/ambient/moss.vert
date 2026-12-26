#include "common/framedata.glsl"
#include "ambient/rainmap.glsl"
#include "ambient/flash_open.glsl"
#include "ambient/wind.glsl"

#include "ambient/moss.glsl"

// a strand (vr_amb_moss.cpp MossInstance), instanced; its ribbon's corners by gl_VertexID (two a row, root to tip)
layout(location=0) in vec4 in_rootLen;    // xyz: its root on the face, w: its length (units)
layout(location=1) in vec4 in_lightWidth; // rgb: the face's baked light at the root, w: its half width
layout(location=2) in vec4 in_colorSeed;  // rgb: its colour, a: its kind (0 moss, 1 root, 2 a cut piece falling) + its seed
// (in_state. z: when the fire's front reaches it, cl.time: later than now while it waits for it. w: a hanging strand's:
// where the flame touched it, 0 its root..1 its tip; a falling piece's: its tilt)
layout(location=3) in vec4 in_state;      // x: the share of its length left (cut), y: burnt 0..1, z: when it catches, w: where / tilt
layout(location=4) in uvec4 in_styles;     // up to 4 light styles, each style * 256 + its share (0-255), as the grass's

layout(location=0) out vec3 out_color;
layout(location=1) out vec3 out_viewVec;
layout(location=2) out vec4 out_strand; // x: across (units), y: along (units), z: its length, w: its seed
layout(location=3) out vec4 out_fire;   // burnall, as the grass's: x: its burn 0..1, y: its embers 1..0, z: the glow (0: not alight), w: across, -1..1
layout(location=4) out vec3 out_front;  // the fire's two lines along it (0 root..1 tip): x the one going up, y the one going down; z: the far look's share (0 near)

#define QVR_STYLED_LIGHT_NAME MossStyledLight
#define QVR_STYLED_LIGHT_STYLES vec4(in_styles)
#define QVR_STYLED_LIGHT_TABLE MossLightStyles
#define QVR_STYLED_LIGHT_LO 0.04
#include "ambient/styled_light.glsl"

#include "ambient/fire_clock.glsl"

void main()
{
	vec3 root = in_rootLen.xyz;
	float dist = length(root - EyePos);
	float fade = 1.0 - smoothstep(MossParams0.w, MossParams0.z, dist);
	if (fade <= 0.001 || in_state.x <= 0.0)
	{
		gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
		out_color = vec3(0.0);
		out_viewVec = vec3(0.0);
		out_strand = vec4(0.0);
		out_fire = vec4(0.0);
		out_front = vec3(0.0);
		return;
	}
	int segs = int(MossParams1.y + 0.5);
	int row = min(gl_VertexIndex >> 1, segs);
	float t = float(row) / float(segs);
	float side = (gl_VertexIndex & 1) == 0 ? -1.0 : 1.0;
	float kind = floor(in_colorSeed.a);
	float seed = fract(in_colorSeed.a);
	// burnall: the grass's fire on a strand (QvrFireClock, QvrFireLight). It waits for the fire's front (age under 0: as
	// it was), then is alight for the fire's time: the fire's line leaves where the flame touched it (in_state.w), up the
	// strand quickly and down more slowly (out_front), the strand charring behind the two lines, shortening and stilling;
	// its edges and tip glow, then its embers die out. One burnt long ago (or with the glow at 0) is charred at once.
	float age = MossParams3.y - in_state.z;
	vec2 fire = QvrFireClock(clamp(age / MossParams3.w, 0.0, 1.0), seed);
	float burn = age < 0.0 ? 0.0 : in_state.y * fire.x; // (what it shows of its burn now)
	float touched = kind > 1.5 ? 1.0 : in_state.w;
	vec2 front = vec2(touched - 2.6 * fire.x, touched + 1.15 * fire.x);
	float L = in_rootLen.w * in_state.x * (1.0 - 0.55 * burn) * (0.35 + 0.65 * fade);

	// Hanging straight down (a falling piece tumbling: tilted), a root kinked a little along its length
	float a = seed * 6.2831853;
	vec3 down = kind > 1.5 ? vec3(sin(in_state.w) * cos(a), sin(in_state.w) * sin(a), -cos(in_state.w)) : vec3(0.0, 0.0, -1.0);
	vec3 P = root + down * (L * t);
	if (kind > 0.5 && kind < 1.5)
		P.xy += vec2(sin(seed * 41.0 + t * 11.0), cos(seed * 23.0 + t * 9.0)) * (0.9 * t);

	// The grass's wind (its strength and gusts): the strand swings from its root, more toward its tip; a burnt one barely
	float tg = MossParams0.x * MossParams1.x;
	float swing = MossParams0.y * MossParams3.x * (1.0 - 0.8 * burn) * t * t * L;
	if (swing > 0.001)
	{
		float gust = sin(root.x * 0.028 + root.y * 0.019 + tg * 2.0) * 0.55 + sin(root.x * 0.075 - root.y * 0.062 + tg * 3.7) * 0.25;
		float sway = sin(tg * 1.7 + seed * 6.2831853) * 0.35;
		vec2 windDir = MossParams4.w == 0.0 ? normalize(vec2(0.82, 0.57)) : vec2(cos(MossParams4.w - 10.0), sin(MossParams4.w - 10.0));
		vec2 perp = vec2(-windDir.y, windDir.x);
		P.xy += (windDir * (0.10 + 0.16 * gust) + perp * (0.12 * sway)) * swing;
	}
	// The map's gusts (vr_wind.hpp): blown out sideways, its length kept
	if (Wind[2].w > 0.0)
	{
		vec2 g = QvrGust(root.xy, 0.0) * (Wind[2].w * MossParams3.x * (1.0 - 0.8 * burn) * (1.0 + 0.2 * sin(tg * 8.0 + seed * 6.2831853)));
		float k = min(length(g) * t, 0.85);
		if (k > 0.001)
		{
			P.xy += normalize(g) * (k * t * L);
			P.z += (1.0 - sqrt(1.0 - k * k)) * t * L;
		}
	}

	// Pushed aside: out of each body's upright capsule round it (you, monsters, props, your hands and what they hold)
	int pushers = int(MossParams1.w + 0.5);
	if (pushers > 0 && t > 0.0)
	{
		vec2 push = vec2(0.0);
		for (int i = 0; i < pushers; i++)
		{
			vec4 pa = MossPusher[i];
			vec4 pb = MossPusherB[i];
			vec3 d = P - vec3(pa.xy, clamp(P.z, pa.z, pb.x));
			float d2 = dot(d, d);
			if (d2 < pa.w * pa.w)
			{
				// Continuous across the axis. The near side parts, the middle follows the sweep.
				float f = 1.0 - sqrt(d2) / pa.w;
				vec2 dir = d.xy / max(length(d.xy), 0.45 * pa.w) + pb.zw * f;
				push += dir * (pa.w * f * smoothstep(0.0, 0.35, f) * pb.y);
			}
		}
		push *= MossParams1.z * smoothstep(0.0, 0.4, t);
		// Fingers and props overlap. Limit their sum to the free length of the strand.
		float freeLen = max(L * t, 0.001);
		float pl = length(push);
		P.xy += push * (freeLen / max(freeLen, pl));
		P.z += min(pl, freeLen) * 0.3; // (swung aside: its tip rises a little)
	}

	// A ribbon facing the eye, tapering: moss in uneven clumps, a root to a point
	vec3 toEye = EyePos - P;
	vec3 right = cross(down, toEye);
	float rl = length(right);
	right = rl > 1e-4 ? right / rl : vec3(1.0, 0.0, 0.0);
	float W = in_lightWidth.w * (0.6 + 0.4 * fade);
	W *= kind < 0.5 ? (0.75 + 0.45 * sin(seed * 31.0 + t * 9.0)) * (1.0 - 0.75 * t * t) : (1.0 - 0.8 * t);
	vec3 worldPos = P + right * (side * W);

	// Lit as the face it hangs from (its light styles now), and by the dynamic lights (a spot light in its cone)
	vec3 light = MossStyledLight(in_lightWidth.rgb);
	int nd = int(MossParams2.x + 0.5);
	for (int i = 0; i < nd; i++)
	{
		vec4 dl = MossDlightPosRad[i];
		vec3 tl = dl.xyz - worldPos;
		float d = length(tl);
		if (d < dl.w)
		{
			float atten = 1.0 - d / dl.w;
			vec4 sp = MossDlightSpot[i];
			float lit = 1.0 - smoothstep(0.0, 1.0, sp.w + dot(sp.xyz, tl / max(d, 1e-3)));
			light += MossDlightColor[i].rgb * (atten * atten * lit);
		}
	}
#define QVR_FLASH_PLANT_WHERE worldPos
#include "ambient/flash_plant.glsl" // lightning on it
	vec3 alb = in_colorSeed.rgb * MossParams2.y;
	// (charred where the fire's lines have passed, scorched just ahead of them)
	float passed = age < 0.0 ? 0.0 : smoothstep(-0.12, 0.08, min(t - front.x, front.y - t));
	alb = mix(alb, vec3(0.035, 0.03, 0.026), smoothstep(0.15, 0.9, in_state.y) * passed);
	out_fire = (age >= 0.0 && fire.x > 0.0 && fire.y > 0.0) ? vec4(fire, min(in_state.y * 2.0, 1.0) * MossParams3.z, side) : vec4(0.0);
	// small1213: far off (MossParams4) the fire's line, edges and embers are a thin dotted line: the strand's whole length
	// alight comes in with the distance (the fragment shader), the near look as it was
	out_front = vec3(front, smoothstep(MossParams4.x, MossParams4.y, dist) * MossParams4.z);
	out_color = alb * light * (0.9 + 0.1 * side) * (0.8 + 0.2 * t);
	if (MossParams2.w > 0.5) // (Debug: moss green, roots orange, a falling piece red)
		out_color = out_color * 0.3 + (kind < 0.5 ? vec3(0.1, 0.8, 0.1) : kind < 1.5 ? vec3(0.9, 0.45, 0.05) : vec3(1.0, 0.0, 0.0));
	out_strand = vec4(side * W, t * L, L, seed);
	out_viewVec = worldPos - EyePos;
	gl_Position = ViewProj * vec4(worldPos, 1.0);
}
