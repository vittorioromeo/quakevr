// liquids (vr/vr_water.cpp): waves, fresnel, glints, refraction, lava's glow, and caustics on what is under water.
// Everything is a function of the world position and the time (the same in both eyes) and of the view vector. Needs
// the frame data. The kind is in a call's flags (bits 3-5): 1 lava, 2 slime, 3 teleport, 4 water.
// LIQUID_SWELL, in the vertex shaders too: the geometric waves (vr_water_geo_waves).
uint LiquidKind(uint flags)
{
	return (flags >> 3) & 7u;
}

// The swells over a level liquid at p (the world's xy), Water2.w units high (0: off): xy the height's gradient, z the
// height. Long and slow, three sines; lava's bigger and slower, slime's small and sluggish, teleports' none.
vec3 LiquidSwell(vec2 p, uint kind)
{
	if (Water2.w <= 0. || kind == 3u)
		return vec3(0.);
	float scale = kind == 1u ? 1.8 : kind == 2u ? 1.2 : 1.0;
	float speed = kind == 1u ? 0.25 : kind == 2u ? 0.4 : 1.0;
	float amp = Water2.w * (kind == 1u ? 1.3 : kind == 2u ? 0.6 : 1.0);
	const vec2 dirs[3] = vec2[3](vec2(0.96, 0.28), vec2(-0.45, 0.89), vec2(0.6, -0.8));
	// the wavelengths 173, 109, 71 as constants: k = 2 pi / (length * scale), its speed sqrt(200 k) (no division or root
	// a wave a pixel: the kind's scale once)
	const float ks[3] = float[3](6.2831853 / 173., 6.2831853 / 109., 6.2831853 / 71.);
	const float ws[3] = float[3](sqrt(200. * 6.2831853 / 173.), sqrt(200. * 6.2831853 / 109.), sqrt(200. * 6.2831853 / 71.));
	const float shares[3] = float[3](0.5, 0.3, 0.2);
	float inv = 1.0 / scale, rootinv = sqrt(inv);
	vec3 r = vec3(0.);
	for (int i = 0; i < 3; i++)
	{
		float k = ks[i] * inv;
		float x = dot(dirs[i], p) * k + Time * (ws[i] * rootinv) * speed + float(i) * 2.3;
		float h = amp * shares[i];
		r.xy += dirs[i] * (h * k * cos(x));
		r.z += h * sin(x);
	}
	return r;
}

// The splashes' ripples (vr_water.cpp, vr_water_ripples; Ripple.x of them, 0: none) over a level liquid at pos: xy the
// height's gradient, z the height. Round each on a surface at pos.z, a ring of crests: a packet 0.7 wavelengths wide
// spreading at Ripple.y units/s, lower the farther it has spread, its crests running out through it twice as fast;
// with fine > 0, that much of ripples a third as long riding in it (the shading's). Lava's slow and long, slime's
// slower, teleports' none.
vec3 LiquidRipples(vec3 pos, uint kind, float fine)
{
	vec3 r = vec3(0.);
	int n = int(Ripple.x);
	if (n <= 0 || kind == 3u)
		return r;
	float speed = Ripple.y * (kind == 1u ? 0.35 : kind == 2u ? 0.7 : 1.0); // (vr_water.cpp's rippleSpeed)
	float k = Ripple.z / (kind == 1u ? 1.5 : 1.0);
	float amp = kind == 1u ? 0.6 : kind == 2u ? 0.8 : 1.0;
	float width = 4.4 / k;
	for (int i = 0; i < n; i++)
	{
		vec4 e = RippleAt[i];
		if (abs(pos.z - e.z) > 4.)
			continue;
		vec2 d = pos.xy - e.xy;
		float dist = length(d);
		float front = speed * e.w;
		float u = (dist - front) / width;
		if (abs(u) > 3.)
			continue;
		float a = amp * RippleAmp[i >> 2][i & 3] / sqrt(1.0 + dist * k * 0.16);
		float env = exp(-u * u);
		float denv = -2.0 * u / width * env;
		float ph = k * (dist - 2.0 * front);
		float h = -a * env * cos(ph);
		float dh = -a * (denv * cos(ph) - env * k * sin(ph));
		if (fine > 0.)
		{
			float phf = 3.0 * k * (dist - 1.6 * front) + 1.3;
			float af = 0.14 * a * fine;
			h -= af * env * cos(phf);
			dh -= af * (denv * cos(phf) - env * 3.0 * k * sin(phf));
		}
		r.z += h;
		r.xy += d * (dh / max(dist, 1e-3));
	}
	return r;
}

// A vertex of the swells' mesh (vr_water.cpp) raised: rim 1 + how far the pool's rim is in units (0: a face not held,
// or any other liquid face: attribute 4 unset); the pin 0 at the rim to 1 32 units in. Fading out from 512 to 1024
// units from the eye (vr_water.cpp's kFadeEnd). The splashes' ripples too (Ripple.w of them: none where the grid is
// too coarse for them).
vec3 LiquidDisplace(vec3 pos, float rim, uint kind)
{
	if (rim <= 0. || (Water2.w <= 0. && Ripple.x <= 0.))
		return pos;
	float fade = 1.0 - smoothstep(512.0, 1024.0, distance(pos, EyePos));
	if (fade == 0.) // beyond the swells, splashes and shoreline lift
		return pos;
	float pin = smoothstep(1.0, 33.0, rim);
	float swell = LiquidSwell(pos.xy, kind).z * pin * fade;
	float rip = Ripple.w > 0. ? LiquidRipples(pos, kind, 0.).z * Ripple.w * pin * fade : 0.;
	// a ripple's crest (or trough) kept off the eye: not within 6 units of its height where it is, more further out
	// (a body's splash round you, with your head just over the water)
	float above = EyePos.z - pos.z - swell;
	float room = max(abs(above) - 6.0, 0.0) + max(distance(pos.xy, EyePos.xy) - 24.0, 0.0);
	rip = above >= 0. ? min(rip, room) : max(rip, -room);
	// the wavy edge (Foam[i].w, LiquidFoam): the rim raised up its wall in slow curves drifting along the shore, up to
	// 0.6 of its units, fading out 12 units in; only up (no gap opens; a liquid seen opaque gets an uneven line too)
	int li = kind == 1u ? 1 : kind == 2u ? 2 : 0;
	float lift = 0.0;
	if (Foam[li].w > 0. && Foam[li].x > 0. && Water3.x > 0. && kind != 3u && rim < 13.0)
	{
		float t = Time * 0.5;
		float n = sin(pos.x * 0.11 + pos.y * 0.07 + t) * sin(pos.y * 0.13 - pos.x * 0.05 - t * 0.8) * 0.5 + 0.5;
		lift = 0.6 * Foam[li].w * n * (1.0 - smoothstep(1.0, 13.0, rim)) * fade;
	}
	return vec3(pos.xy, pos.z + swell + rip + lift);
}
