QVR_VIEW_IMAGE(QVR_VI_OPAQUE_SCENE) sampler2DArray LiquidScene; // the opaque scene, while translucent liquids draw into the OIT buffers
QVR_VIEW_IMAGE(QVR_VI_LIQUID_VOLUME) sampler3D LiquidVolume; // where the water and slime are (1), a cell round them into walls
QVR_VIEW_IMAGE(QVR_VI_DISTANCES) sampler2DArray LiquidDepth; // how far the opaque scene is (vr_water.cpp: half the size), with LiquidScene
QVR_VIEW_IMAGE(QVR_VI_LIQUID_CUBE) samplerCube LiquidCube; // the room over the water (vr_envmap.cpp), each texel's distance in alpha
QVR_VIEW_IMAGE(QVR_VI_PORTALS) sampler2DArray PortalScene; // the view through a teleporter for this eye (vr_portals.cpp), by the eye's pixels; a view of both eyes: the second's in the other half of the layers

#include "world/liquid_swell.glsl"
// Quake's warp of the liquids' texture coordinates; lava's slower with the waves on.
vec2 LiquidWarp(vec2 uv, uint kind)
{
	float t = kind == 1u && Water.x > 0. ? Time * 0.35 : Time;
	return uv * 2.0 + 0.125 * sin(uv.yx * (3.14159265 * 2.0) + t);
}

// The waves: a sum of sines over the plane with normal n, in world units along the world axes the plane lies in (t, b).
// xy the height's gradient along t and b, z the height. Lava's are long and slow, slime's slower than water's.
vec2 LiquidSwellHere = vec2(0.); // the swell's height here, y 1 once LiquidWaves has it
vec2 LiquidSmall = vec2(0.); // the small waves' slope here, once LiquidWaves has it (for the moon's glints)
vec3 LiquidWaves(vec3 pos, vec3 n, uint kind)
{
	vec3 a = abs(n);
	vec2 p = a.z >= a.x && a.z >= a.y ? pos.xy : a.x >= a.y ? pos.yz : pos.xz;
	float scale = kind == 1u ? 2.5 : kind == 2u ? 1.5 : 1.0;
	float speed = kind == 1u ? 0.12 : kind == 2u ? 0.4 : 0.8;
	float steep = kind == 1u ? 0.05 : kind == 2u ? 0.06 : 0.07;
	const vec2 dirs[5] = vec2[5](vec2(0.87, 0.49), vec2(-0.57, 0.82), vec2(0.17, -0.98), vec2(-0.94, -0.33), vec2(0.62, 0.78));
	// the wavelengths 67, 41, 26, 16, 10 as constants: k = 2 pi / (length * scale), its speed sqrt(200 k), 1 / k (no
	// division or root a wave a pixel: the kind's scale once)
	const float ks[5] = float[5](6.2831853 / 67., 6.2831853 / 41., 6.2831853 / 26., 6.2831853 / 16., 6.2831853 / 10.);
	const float ws[5] = float[5](sqrt(200. * 6.2831853 / 67.), sqrt(200. * 6.2831853 / 41.), sqrt(200. * 6.2831853 / 26.),
		sqrt(200. * 6.2831853 / 16.), sqrt(200. * 6.2831853 / 10.));
	const float ls[5] = float[5](67. / 6.2831853, 41. / 6.2831853, 26. / 6.2831853, 16. / 6.2831853, 10. / 6.2831853);
	float inv = 1.0 / scale, rootinv = sqrt(inv);
	vec3 r = vec3(0.);
	for (int i = 0; i < 5; i++)
	{
		float k = ks[i] * inv;
		float x = dot(dirs[i], p) * k + Time * (ws[i] * rootinv) * speed + float(i) * 1.7;
		r.xy += dirs[i] * (steep * cos(x));
		r.z += steep * (ls[i] * scale) * sin(x);
	}
	r *= Water.x;
	LiquidSmall = r.xy;
	if (a.z >= a.x && a.z >= a.y)
	{
		vec3 swell = LiquidSwell(pos.xy, kind); // the geometric waves' slopes, whether this face's vertices rise or not
		LiquidSwellHere = vec2(swell.z, 1.0); // (for the foam)
		r += swell; // and the splashes' ripples' (Water3.y: how steep, times their shape's), finer ones close by
		if (Water3.y > 0.)
			r += LiquidRipples(pos, kind, 1.0 - smoothstep(300.0, 800.0, distance(pos, EyePos))) * Water3.y;
	}
	return r;
}

// The normal of the waves w over the flat surface facing (towards the eye).
vec3 LiquidNormal(vec3 w, vec3 facing)
{
	vec3 a = abs(facing);
	bool level = a.z >= a.x && a.z >= a.y; // the axes LiquidWaves takes
	vec3 t = !level && a.x >= a.y ? vec3(0., 1., 0.) : vec3(1., 0., 0.);
	vec3 b = level ? vec3(0., 1., 0.) : vec3(0., 0., 1.);
	return normalize(facing - (t * w.x + b * w.y));
}

// The room reflected at pos on a level liquid seen from above (vr_water_reflections; WaterCube: vr_envmap.cpp's water
// cube, made over the surface at WaterCube2.x), n the waves' normal, v towards the eye, rough how much the waves
// spread under the pixel: rgb the colour, a its share (0: none here, other heights, past WaterCube2.y from the
// cube). The reflected ray is followed out to the cube's distances (its alpha; Szirmay-Kalos' distance impostors):
// from the cube's centre the direction of where the ray meets the room is read, not the ray's own, so what is
// reflected is where it is and the same in both eyes. Blurrier where the waves are rough under the pixel and far off.
vec4 LiquidReflection(vec3 pos, vec3 n, vec3 v, float rough)
{
	if (WaterCube.w <= 0. || abs(pos.z - WaterCube2.x) > 6.0)
		return vec4(0.);
	vec3 o = pos - WaterCube.xyz;
	float fade = 1.0 - smoothstep(WaterCube2.y * 0.6, WaterCube2.y, length(o.xy));
	if (fade <= 0.)
		return vec4(0.);
	vec3 r = reflect(-v, n);
	r = normalize(vec3(r.xy, max(r.z, 0.02))); // a wave's back bent below the plane: skimming it
	float lod = clamp(WaterCube2.z + rough * 40.0 + log2(1.0 + distance(pos, EyePos) / 512.0), 0.0, WaterCube2.w);
	float b = dot(o, r), oo = dot(o, o);
	float t = textureLod(LiquidCube, r, lod).a;
	for (int i = 0; i < 3; i++)
	{
		float d = textureLod(LiquidCube, o + r * t, lod).a; // the room's distance from the centre that way
		float disc = b * b - oo + d * d; // where the ray is that far from the centre
		t = disc > 0. ? max(-b + sqrt(disc), 0.) : t;
	}
	return vec4(textureLod(LiquidCube, o + r * t, lod).rgb, WaterCube.w * fade);
}

// A teleporter showing where it leads (vr_portals; PortalPlane, PortalMin, PortalMax: vr_portals.cpp's side shown in this
// view): on that side's faces, seen from in front, the view through it (PortalScene: drawn for this eye, its pixels
// these), wavering a little as the teleporter's texture does; a its share (0: not this side, or none). eye: the eye's
// distance in front of its plane.
vec4 LiquidPortal(vec3 pos, vec3 facing, out float eye)
{
    for (int i = 0; i < 8; ++i)
    {
        if (PortalMin[i].w <= 0. || dot(facing, PortalPlane[i].xyz) < 0.9 || abs(dot(pos, PortalPlane[i].xyz) - PortalPlane[i].w) > 2.0 ||
            any(lessThan(pos, PortalMin[i].xyz - 2.0)) || any(greaterThan(pos, PortalMax[i].xyz + 2.0))) continue;
        vec2 size = vec2(textureSize(PortalScene, 0).xy);
        vec2 waver = vec2(sin(Time * 1.9 + dot(pos, vec3(0.071, 0.053, 0.089))), cos(Time * 1.6 + dot(pos, vec3(0.047, 0.083, 0.061))));
        vec2 uv = (QVR_FRAGCOORD.xy * PortalUV.z + PortalUV.xy) / size + waver * 0.0012;
        if (PortalUV.w > 1.0)
        {
            // A nested gate used to be enlarged with nearest filtering to the root view's size
            // before this linear tap. Keep that one-pixel blend at each texel boundary without
            // storing the enlarged picture. Elsewhere read the centre of the coarse texel.
            vec2 p = uv * size;
            vec2 edge = floor(p + 0.5);
            uv = (edge + clamp((p - edge) * PortalUV.w, -0.5, 0.5)) / size;
        }
        eye = dot(EyePos, PortalPlane[i].xyz) - PortalPlane[i].w;
        return vec4(textureLod(PortalScene, vec3(uv, float(i + QVR_VIEW * (textureSize(PortalScene, 0).z / 2))), 0.0).rgb, PortalMin[i].w); // (one level: textureLod, no derivatives in this loop)
    }
    eye = 0.;
    return vec4(0.);
}

#ifndef QVR_QUEST
QVR_VIEW_IMAGE(QVR_VI_GATE_PICTURE) sampler2D GatePictureTex; // the hub gate's picture (vr_gatepicture.cpp): the colour, how far (a)
// The hub's gate showing where it leads, on another map (GatePicture: vr_gatepicture.cpp): a still picture of the half
// sphere ahead of its eye, equal areas (x ahead, y right, z up), with how far each texel is. The gate stands at that eye:
// the pixel's ray is followed from the gate's face until it is as far from the eye as the picture says things are that
// way, in steps even in 1 / distance (so about as many texels each), then halved to the spot. A ray that went behind
// something near (well past it where it was met) goes on; one that never comes out takes what it last saw beyond it.
#include "common/gate_picture.glsl"
vec4 LiquidGatePicture(vec3 pos, vec3 facing, out float eye)
{
	eye = 0.;
	vec3 view = pos - EyePos;
	float away = length(view), spread = length(fwidth(view / away)); // (before the way out: a derivative)
	if (GatePicture[0].w <= 0. || abs(facing.z) > 0.5 || any(lessThan(pos, GatePicture[1].xyz - 2.0)) || any(greaterThan(pos, GatePicture[2].xyz + 2.0)))
		return vec4(0.);
	vec3 through = -facing, right = vec3(through.y, -through.x, 0.); // the picture's axes here, whichever side it is seen from
	vec3 off = pos - GatePicture[0].xyz;
	eye = dot(view, through);
	vec3 r = vec3(eye, dot(view, right), view.z) / away;
	r = normalize(r + vec3(0., sin(Time * 1.9 + dot(pos, vec3(0.071, 0.053, 0.089))), cos(Time * 1.6 + dot(pos, vec3(0.047, 0.083, 0.061)))) * 0.0015);
	vec3 o = vec3(0., dot(off, right), off.z);
	float texelsPerRadian = float(textureSize(GatePictureTex, 0).x) * 0.354;
	float b, k2;
	vec3 dir = GatePictureMeet(o, r, texelsPerRadian, b, k2);
	float dist = GatePictureFar(dir);
	float along = sqrt(max(dist * dist - k2, 0.)) - b;
	float lod = log2(max(spread * texelsPerRadian * (away + along) / dist, 1.0));
	return vec4(textureLod(GatePictureTex, GatePictureAt(dir), lod).rgb, GatePicture[0].w);
}
#endif

// The hub's arch: a glow along the edge of its opening, all round it (GatePicture[3]: the portal's violet, how strong; 0:
// no such gate): a, from its most at the stone to none GateGlowWidth further in, in the grain of the teleporter's texture,
// swelling slowly. The opening as its stones leave it (vrstart_gen.py): straight sides, then seven flat voussoirs.
vec4 GateGlow(vec3 pos, vec3 facing, vec3 tex)
{
	const float GateGlowWidth = 7.0, Stone = 3.14159265 / 7.0;
	vec3 lo = GatePicture[1].xyz, hi = GatePicture[2].xyz;
	if (GatePicture[3].w <= 0. || abs(facing.z) > 0.5 || any(lessThan(pos, lo - 2.0)) || any(greaterThan(pos, hi + 2.0)))
		return vec4(0.);
	vec3 size = hi - lo, off = abs(pos - 0.5 * (lo + hi));
	float radius = 0.5 * max(size.x, size.y), across = size.x > size.y ? off.x : off.y;
	float up = pos.z - (hi.z - radius), inside = radius - across; // up: over where the arch springs
	if (up > 0.)
		inside = radius * cos(0.5 * Stone) - length(vec2(across, up)) * cos(mod(atan(up, across), Stone) - 0.5 * Stone);
	float k = clamp(1.0 - min(inside, pos.z - lo.z) / GateGlowWidth, 0.0, 1.0);
	float grain = 0.8 + 0.6 * min(dot(tex, vec3(1.0)), 0.6), pulse = 0.88 + 0.12 * sin(Time * 1.5);
	return vec4(GatePicture[3].rgb, min(k * k * grain * pulse, 1.0) * GatePicture[3].w);
}

// A liquid's colour: tex its texture, lit that lit (light: by how much, 1 Quake's full light), n the waves' normal and
// facing the flat one (towards the eye), h the waves' height. alpha: its opacity, in and out. Water and slime are more
// see-through looking down and reflect a dim room colour at grazing angles (fresnel), glinting where the waves face a
// light from above; lava glows, its hot parts brightest (to bloom), pulsing slowly; teleports shimmer.
vec3 LiquidShade(vec3 tex, vec3 lit, vec3 light, vec3 pos, vec3 n, vec3 facing, float h, uint kind, inout float alpha)
{
	vec3 ndx = dFdx(n), ndy = QVR_DFDY(n); // QVR: the waves' spread under the pixel widens the glints (vr_specular_aa: Parallax.w)
	float nspread = min(0.25 * (dot(ndx, ndx) + dot(ndy, ndy)), 0.09); // (also the reflection's blur)
	float spread = nspread * Parallax.w;
	if (kind == 1u)
	{
		float hot = smoothstep(0.2, 0.6, dot(tex, vec3(0.3, 0.59, 0.11)));
		float pulse = 0.75 + 0.25 * sin(Time * 0.8 + h * 1.5 + dot(pos, vec3(0.011, 0.017, 0.0)));
		return mix(lit, max(lit, tex), min(Water2.x, 1.0)) * (1.0 + Water2.x * (0.3 + 1.2 * hot * pulse));
	}
	if (kind == 3u)
	{
		vec3 shimmer = lit * (1.0 + 0.2 * sin(Time * 3.0 + h * 8.0) * min(Water.x, 1.0));
		float eye;
		vec4 through = LiquidPortal(pos, facing, eye); // QVR: where it leads (vr_portals), a little of its shimmer over it
#ifndef QVR_QUEST
		if (through.a <= 0.)
			through = LiquidGatePicture(pos, facing, eye); // QVR: the hub's, where it leads on another map
#endif
		vec4 rim = GateGlow(pos, facing, tex); // QVR: the hub's arch: its edge glows
		if (through.a > 0.)
		{
			alpha = 1.0;
			float nearFade = TeleportLook.z > 0. ? clamp(eye / TeleportLook.z, 0.0, 1.0) : 1.0; // QVR: gone at the crossing
			return mix(mix(shimmer, through.rgb, through.a * (1.0 - 0.12 * TeleportLook.y * nearFade)), rim.rgb, rim.a);
		}
		alpha = mix(alpha * TeleportLook.y, 1.0, rim.a);
		return mix(shimmer, rim.rgb, rim.a);
	}
	vec3 v = normalize(EyePos - pos);
	float cosv = clamp(dot(n, v), 0.0, 1.0);
	float l = min(dot(light, vec3(1.0 / 3.0)), 1.5);
	float f, fresnel;
	vec3 env;
	if (Water2.z > 0.) // seen from inside: clear looking up, the murk mirrored past the critical angle
	{
		f = smoothstep(0.25, 0.4, 1.0 - cosv);
		env = l * (kind == 2u ? vec3(0.05, 0.16, 0.03) : vec3(0.1, 0.16, 0.15));
	}
	else
	{
		float m = 1.0 - cosv;
		f = 0.02 + 0.98 * m * m * m;
		env = l * (kind == 2u ? vec3(0.16, 0.22, 0.11) : vec3(0.22, 0.26, 0.3));
		if (facing.z > 0.9) // QVR: the room reflected (vr_water_reflections), slime's murkier and greener
		{
			vec4 room = LiquidReflection(pos, n, v, nspread);
			env = mix(env, room.rgb * (kind == 2u ? vec3(0.55, 0.8, 0.4) : vec3(1.0)), min(room.a, 1.0));
		}
	}
	fresnel = f * Water.y;
	vec3 c = mix(lit, env, fresnel);
	vec3 moon = vec3(FoamColor[0].w, FoamColor[1].w, FoamColor[2].w); // QVR: a map's moon (0: none): its path on the water
	vec3 hv = normalize((moon.z > 0. && facing.z > 0.9 ? moon : normalize(facing + vec3(0.25, 0.15, 0.0))) + v);
	// (a moon's: the small waves are five regular sines, and off their tops alone its path was rows of white dots; a
	// quarter of their slope leaves it one soft sheen, broken by the swell)
	vec3 gn = moon.z > 0. && facing.z > 0.9 ? normalize(n + vec3(LiquidSmall * 0.75, 0.)) : n;
	float nh = max(dot(gn, hv), 0.0);
	vec2 p = 1.0 / (vec2(1.0 / 200.0, 1.0 / 24.0) + spread); // QVR: Blinn's exponents widened, their energy kept (SpecularAA)
	float glint = dot(pow(vec2(nh), p) * (p + 1.0) / vec2(201.0, 25.0), moon.z > 0. ? vec2(0.9, 0.28) : vec2(2.0, 0.08)) * (0.15 + 0.85 * f) * (1.0 - Water2.z);
	c += glint * Water.w * (moon.z > 0. ? max(l, 0.5) : l) * (kind == 2u ? vec3(0.7, 1.0, 0.5) : vec3(1.0)); // (the moon's path crosses the hills' shadow too)
	alpha = mix(alpha * (1.0 - 0.3 * Water.y), 1.0, fresnel);
	if (kind == 2u)
		alpha = mix(alpha, 1.0, 0.3 * Water.y); // murky
	return c;
}

// The distance along the view (clip w) of the opaque scene at pixel p (LiquidDepth: half the size, the nearest of each
// four pixels).
float LiquidSceneDistance(vec2 p)
{
	ivec2 last = min(textureSize(LiquidDepth, 0).xy, ivec2((SceneViewport.xy + SceneViewport.zw + 1.0) * 0.5)) - 1; // (the scene's part)
	return texelFetch(LiquidDepth, ivec3(clamp(ivec2(p * 0.5), ivec2(SceneViewport.xy * 0.5), last), QVR_VIEW), 0).r;
}
vec2 LiquidSceneHere = vec2(0.); // ... at this pixel, read once (the foam's and the refraction's); y 1 once read
float LiquidSceneDistanceHere()
{
	if (LiquidSceneHere.y == 0.)
		LiquidSceneHere = vec2(LiquidSceneDistance(QVR_FRAGCOORD.xy), 1.0);
	return LiquidSceneHere.x;
}

// A translucent liquid over what is behind it, that bent by the waves (n, facing as above): read from the opaque scene
// (Water.z: how far, 0: nothing to read), the liquid then opaque over it. The bend is a shift in the world, projected.
// Only what is behind the surface is read (by the scene's distances, CausticsScale.w 1): where the shifted pixel is
// of something in front of it (a hand or a gun over the water, a monster, a text), the bend is shortened, or none,
// or that thing's colours would smear into the liquid round it, a halo; and it fades out where the liquid is shallow
// along the view (its edges, round what stands in it).
vec4 LiquidRefract(vec4 c, vec3 pos, vec3 n, vec3 facing, uint kind)
{
	if (Water.z <= 0. || c.a >= 1. || kind == 1u || kind == 3u)
		return c;
	float dist = distance(pos, EyePos);
	vec3 d = (n - facing) * (Water.z * min(dist * 0.08, 12.0) * (kind == 2u ? 0.5 : 1.0));
	vec4 c0 = ViewProj * vec4(pos, 1.0);
	vec4 c1 = c0 + ViewProj * vec4(d, 0.0);
	vec2 size = SceneViewport.zw; // the view's pixels (its targets may be larger: dynamic resolution's ceiling)
	vec2 tsize = vec2(textureSize(LiquidScene, 0).xy);
	vec2 shift = (c1.xy / c1.w - c0.xy / c0.w) * 0.5;
	if (CausticsScale.w != 0.)
	{
		shift *= smoothstep(0.0, 12.0, LiquidSceneDistanceHere() - c0.w);
		if (LiquidSceneDistance(QVR_FRAGCOORD.xy + shift * size) < c0.w)
			shift *= LiquidSceneDistance(QVR_FRAGCOORD.xy + shift * (0.3 * size)) < c0.w ? 0.0 : 0.3;
	}
	vec2 vlo = (SceneViewport.xy + 0.5) / tsize, vhi = (SceneViewport.xy + SceneViewport.zw - 0.5) / tsize; // its texels' centres
	vec2 buv = QVR_FRAGCOORD.xy / size + shift; // (the view the whole texture: as before)
	if (any(notEqual(size, tsize)) || any(notEqual(SceneViewport.xy, vec2(0.0)))) // a part of it: kept on the part's texels, as clamp-to-edge kept the whole's
		buv = clamp(QVR_FRAGCOORD.xy / tsize + shift * (size / tsize), vlo, vhi);
	vec3 behind = textureLod(LiquidScene, vec3(buv, QVR_VIEW), 0.0).rgb; // (no mips: textureLod, after an early return)
	return vec4(mix(behind, c.rgb, c.a), 1.0);
}

// Value noise, 0..1, on the lattice of whole p (an integer hash: the same everywhere in the world).
float LiquidNoise(vec2 p)
{
	vec2 i = floor(p), f = p - i;
	f = f * f * (3.0 - 2.0 * f);
	uvec2 q = uvec2(ivec2(i) + 65536);
	uvec4 h = uvec4(q.x, q.x + 1u, q.x, q.x + 1u) * 1597334677u ^ uvec4(q.y, q.y, q.y + 1u, q.y + 1u) * 3812015801u;
	h = (h ^ (h >> 16u)) * 2246822519u;
	vec4 v = vec4(h ^ (h >> 13u)) * (1.0 / 4294967296.0);
	return mix(mix(v.x, v.y, f.x), mix(v.z, v.w, f.x), f.y);
}

// Shoreline foam (Water3.x: vr_water_foam, 0 off) on a level liquid seen from above, where it meets walls, steps and
// things standing in it. How far the shore is: rim, from the swells' mesh (1 + the distance to the pool's rim in units,
// 0 unknown: brush entities' liquids), and with the scene's distances (CausticsScale.w) how far behind the surface
// the scene is along the view ray (a step, an object in the water, a wall seen at a slant). Water: white foam, its
// edge broken by a crawling noise, wider where the swells push against the shore, and faint whitecaps on the swells'
// crests; slime: a green scum; lava: a molten crust, hot at the rock (to bloom). Each liquid's own look (Foam[i],
// FoamColor[i], FoamBreath[i]; i 0 water, 1 lava, 2 slime: vr_water_foam_*, vr_lava_foam_*, vr_slime_foam_*), and
// its band breathing: wider and narrower in turn, each stretch of shore in its own phase (a slow noise in the world).
// Its wavy edge (Foam[i].w units): the shore's line drawn back in drifting curves, the liquid see-through past it
// (LiquidEdge; LiquidDisplace raises the rim alike, for liquids drawn opaque).
// All in the world (both eyes alike), fading out from 600 to 1000 units. tex the texture's colour, light the light on
// it (1 Quake's full); lit: the world program's (the unlit water's foam is as bright as its texture). alpha: its opacity.
float LiquidEdge = 1.0; // the wavy edge's opacity here (LiquidFoam), the liquid's whole output's alpha times it
vec3 LiquidFoam(vec3 c, vec3 tex, vec3 light, vec3 pos, vec3 facing, float h, float rim, uint kind, bool lit, inout float alpha)
{
	int li = kind == 1u ? 1 : kind == 2u ? 2 : 0;
	vec4 look = Foam[li];
	if (Water3.x <= 0. || look.x <= 0. || kind == 3u || facing.z < 0.7 || rim < 0.) // (rim < 0: a surface under more of the liquid)
		return c;
	float dist = distance(pos, EyePos);
	float fade = 1.0 - smoothstep(600.0, 1000.0, dist);
	if (fade <= 0.)
		return c;
	float amp = Water2.w * (kind == 1u ? 1.3 : kind == 2u ? 0.6 : 1.0);
	float swell = amp > 0. ? (LiquidSwellHere.y > 0. ? LiquidSwellHere.x : LiquidSwell(pos.xy, kind).z) / amp : 0.0; // -1 .. 1
	float width = (kind == 1u ? 8.0 : kind == 2u ? 7.0 : 10.0) * (0.5 + 0.5 * Water3.x) * (1.0 + 0.3 * swell + 0.1 * clamp(h, -1.0, 1.0)) * look.z; // (look.z: strength)
	vec4 breath = FoamBreath[li];
	if (breath.x > 0.) // breathing: a phase from a slow noise along the shore (z: how much it varies), a sine in time
	{
		float nb = LiquidNoise(pos.xy * 0.0125 + vec2(37.0 * float(li)));
		float s = sin(6.2831853 * (Time * 0.25 * breath.y + 2.0 * breath.z * nb)) * (1.0 - 0.5 * breath.z + breath.z * nb);
		width *= max(1.0 + breath.x * s, 0.1);
	}
	float d = rim > 0. ? rim - 1.0 : 1e4;
	if (CausticsScale.w != 0.)
	{
		float w = 1.0 / QVR_FRAGCOORD.w; // the surface's distance along the view
		float behind = LiquidSceneDistanceHere() - w;
		if (behind >= 0.) // (less: something in front, beside it)
			d = min(d, behind * dist / w);
	}
	if (look.w > 0. && d < look.w + 8.0) // the wavy edge (look.w units): the shore's line drawn back in slow curves
	{ // drifting along it, wider where the swells push in; the liquid see-through past it (LiquidEdge), the foam following it
		float te = Time * (kind == 1u ? 0.15 : kind == 2u ? 0.3 : 0.6);
		vec2 q = pos.xy * (0.5 + 0.5 * look.y);
		float e = LiquidNoise(q * 0.045 + vec2(te * 0.5, -te * 0.4)) * 0.65 + LiquidNoise(q * 0.13 - vec2(te * 0.7, te * 0.6)) * 0.35;
		float shift = look.w * fade * clamp((e - 0.3) * 2.0 + 0.3 * swell, 0.0, 1.0);
		float soft = 1.0 + dist * 0.003; // (wider far off: no shimmer)
		d -= shift;
		LiquidEdge = 1.0 - (1.0 - smoothstep(-soft, soft, d)) * min(shift / soft, 1.0);
	}
	float f = 1.0 - d / width; // 1 at the shore, 0 width away
	bool crest = kind == 4u && swell > 0.75;
	if (f <= -1. && !crest) // (to twice the width: flecks drifting off it)
		return c;
	float t = Time * (kind == 1u ? 0.25 : kind == 2u ? 0.4 : 1.0);
	vec2 p = pos.xy * look.y; // (frequency: how finely it is broken up)
	float n = LiquidNoise(p * 0.19 + vec2(t * 0.31, -t * 0.23)) * 0.6 + LiquidNoise(p * 0.47 - vec2(t * 0.47, t * 0.38)) * 0.4;
	float fine = LiquidNoise(p * 0.6 + vec2(t * 0.7, t * 0.5));
	float foam = smoothstep(n - 0.12, n + 0.12, f) * (0.6 + 0.4 * fine); // the foam reaches further where the noise is low
	foam = max(foam, smoothstep(0.78, 0.97, f)); // a line at the shore itself
	// and flecks (the shore's distance ends at 32 units, so a wide foam's are on all the open water beyond too: a lake
	// under a moon has none there, it stays calm)
	float flecks = FoamColor[2].w > 0. ? 1.0 - smoothstep(14.0, 30.0, d) : 1.0;
	foam = max(foam, smoothstep(0.7, 0.85, fine) * smoothstep(0.45, 0.6, n) * 0.5 * clamp(f + 1.0, 0.0, 1.0) * flecks);
	if (crest)
		foam = max(foam, smoothstep(0.75, 1.0, swell) * smoothstep(0.55, 0.8, n) * fine * 0.35);
	fade *= look.x; // (opacity)
	foam = min(foam * fade * min(Water3.x, 1.0), 1.0);
	float b = lit ? min(dot(light, vec3(1.0 / 3.0)), 1.3) : clamp(dot(tex, vec3(0.3, 0.59, 0.11)) * 3.0 + 0.2, 0.4, 1.0);
	vec3 col = FoamColor[li].rgb;
	if (kind == 1u) // lava: a molten crust in its colour, glowing (unlit), darker in its cracks; hot where it touches the rock
	{
		float hot = smoothstep(n * 0.7 + 0.2, n * 0.7 + 0.45, f) * (0.75 + 0.25 * sin(Time * 2.3 + n * 9.0));
		float glow = 0.6 + 0.6 * Water2.x;
		c = mix(c, col * (0.55 + 0.45 * fine) * glow, foam * 0.85 * (1.0 - 0.5 * hot));
		c *= 1.0 - 0.35 * foam * (1.0 - hot) * smoothstep(0.55, 0.85, 1.0 - fine);
		return c + col * (hot * fade * min(Water3.x, 1.0) * glow);
	}
	if (kind == 2u)
		col *= 0.7 + 0.3 * fine;
	alpha = mix(alpha, 1.0, foam * 0.9);
	return mix(c, col * b, foam * (kind == 2u ? 0.75 : 0.85));
}

// Blood in a liquid (BloodInfo.x clouds, 0 none: vr/vr_water.cpp's, vr_water_blood): dark red clouds on water (a
// brown on slime; none on lava or teleports), spreading from where something bled into it, thickest at the centre,
// their edges broken by a slowly drifting noise. On the surface (either side) over what is behind it: c the liquid as
// drawn (refracted), lit by b (1 Quake's full light). The clouds' list is short (16) and each is two tests away.
vec4 LiquidBlood(vec4 c, vec3 pos, vec3 facing, uint kind, float b)
{
	int n = int(BloodInfo.x);
	if (n <= 0 || kind == 1u || kind == 3u || abs(facing.z) < 0.5)
		return c;
	float k = 0.0, nz = -1.0;
	for (int i = 0; i < n; i++)
	{
		vec4 e = BloodAt[i];
		vec2 d = pos.xy - e.xy;
		float r2 = dot(d, d);
		if (r2 >= e.w * e.w * 1.3 || abs(pos.z - e.z) > 40.0)
			continue;
		if (nz < 0.)
		{
			float t = Time * (kind == 2u ? 0.4 : 1.0);
			vec2 p = pos.xy * 0.035 + vec2(t * 0.04, -t * 0.03);
			nz = LiquidNoise(p) * 0.75 + LiquidNoise(p * 2.3 - vec2(t * 0.07, t * 0.05)) * 0.25;
		}
		float r = sqrt(r2) / e.w + (nz - 0.5) * 0.5;
		float m = BloodAmp[i >> 2][i & 3] * (1.0 - smoothstep(0.3, 1.0, r)) * (1.15 - 0.3 * clamp(r, 0.0, 1.0));
		k += m * (1.0 - min(k, 1.0));
	}
	if (k <= 0.)
		return c;
	k = min(k * 0.75, 0.88) * (1.0 - smoothstep(1200.0, 2000.0, distance(pos, EyePos)));
	vec3 col = kind == 2u ? vec3(0.2, 0.09, 0.02) : vec3(0.25, 0.014, 0.01);
	return vec4(mix(c.rgb, col * min(b, 1.1), k), mix(c.a, 1.0, k));
}

// Caustics: the light on what is under water (the liquid a cell out from the surface, towards the eye) dappled by the
// waves above, 1 elsewhere; two warped
// sine lattices, bright along their lines, in the world (stretched down walls, weaker there: facing the surface's normal).
float LiquidCaustics(vec3 pos, vec3 facing)
{
	if (Water2.y <= 0.)
		return 1.0;
	float wet = textureLod(LiquidVolume, (pos + facing * CausticsOrigin.w - CausticsOrigin.xyz) * CausticsScale.xyz, 0.0).r; // a cell out (one level: textureLod, also after the alpha test's discard)
	if (wet <= 0.004)
		return 1.0;
	vec2 p = (pos.xy + pos.z * vec2(0.35, 0.25)) * 0.09;
	float t = Time * 0.7;
	vec2 s = sin(p + 0.6 * sin(p.yx * vec2(1.3, 1.1) + vec2(t, t * 1.3)));
	float l1 = 1.0 - abs(s.x + s.y) * 0.5;
	vec2 p2 = mat2(0.8, 0.6, -0.6, 0.8) * p * 1.31 + vec2(3.1, 1.7);
	s = sin(p2 + 0.6 * sin(p2.yx * vec2(1.3, 1.1) + vec2(t * 1.2 + 2.0, t * 1.56 + 2.0)));
	float l2 = 1.0 - abs(s.x + s.y) * 0.5;
	float lm = max(l1, l2);
	lm *= lm; lm *= lm;
	float c = lm * lm;
	return 1.0 + wet * Water2.y * (0.4 + 0.6 * abs(facing.z)) * (c * 1.6 - 0.5);
}
