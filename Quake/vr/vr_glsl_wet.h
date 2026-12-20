// vr_glsl_wet.h -- the wet look on whatever rain can reach (vr_weather.hpp: a map's `wet` and `puddles`; the world's
// fragment shader, gl_shaders.h): any texture of the map, from the rain's height map (vr_rainmap.cpp). Tops get darker
// and glossier, walls less (those the wind blows at more), undersides and what is under a roof not at all. Water
// gathers in the low texels of the texture's own height (its normal map's alpha), so it lies between stones and in
// wood's seams. The map's own lights near you (its flames, its lanterns, the moon) lie on it in long streaks towards
// the eye: a highlight each, stretched along the way one looks. In whole world units, as Quake's texels. Behind AmbientLight.w,
// which is 0 on a map without it. Not in the ES shaders (the Quest): they have neither the block nor the code.
#pragma once

#define QVR_WET_UNIT   19 // (the rain's height map: vr_rainmap.cpp bind)
#define QVR_WET_BLOCK  6
#define QVR_WET_LIGHTS 16 // the most lights mirrored on it (vr_wetlights.hpp)

// The rain's height map and how to read it: the world's, the liquids', the grass's and the moss's shaders.
#define QVR_RAINMAP_GLSL                                                                                                                                          \
    "#ifndef GL_ES\n"                                                                                                                                             \
    "layout(std140, binding=6) uniform WetBlock\n"                                                                                                                \
    "{\n"                                                                                                                                                         \
    "	vec4	WetMap; // xy the rain map's corner, z one over a cell, w units a height step\n"                                                                       \
    "	vec4	WetDims; // xy its cells, z wetness, w puddles\n"                                                                                                      \
    "	vec4	WetFall; // xy units across for each unit down, zw the way the wind blows\n"                                                                           \
    "	vec4	WetSky; // rgb the sky's light, for its reflection\n"                                                                                                  \
    "	vec4	WetLook; // x how much the sheen grows at flat angles, y its lobe times the dry one's (under 1: broader), z the lights mirrored, w how dark it gets\n" \
    "	vec4	WetStreak; // x a streak's length, y its breadth (slopes), z its strength, w the light mirrored fades out over this way\n"                             \
    "	vec4	WetLights[32]; // each: xyz (w 1: where it is, 0: the way to it), then rgb\n"                                                                          \
    "};\n"                                                                                                                                                        \
    "layout(binding=19) uniform isampler2D WetRain;\n"                                                                                                            \
    "float WetCell(ivec2 g, float z) // whether rain reaches height z in cell g\n"                                                                                \
    "{\n"                                                                                                                                                         \
    "	if (any(lessThan(g, ivec2(0))) || any(greaterThanEqual(g, ivec2(WetDims.xy))))\n"                                                                           \
    "		return 0.0;\n"                                                                                                                                             \
    "	ivec4 q = texelFetch(WetRain, g, 0);\n"                                                                                                                     \
    "	if (q.x == -32768)\n"                                                                                                                                       \
    "		return 0.0;\n"                                                                                                                                             \
    "	z += 14.0; // (a step's foot, a slope in the cell)\n"                                                                                                       \
    "	bool second = q.z != -32768 && z < float(q.y) * WetMap.w && z < float(q.z) * WetMap.w;\n"                                                                   \
    "	return z >= float((second ? q.w : q.y) & ~1) * WetMap.w ? 1.0 : 0.0;\n"                                                                                     \
    "}\n"                                                                                                                                                         \
    "#endif\n"

#define QVR_WORLD_FS_WET_FUNCTIONS                                                                                                                                             \
    QVR_RAINMAP_GLSL                                                                                                                                                           \
    "#if !defined(GL_ES) && MODE != 2\n"                                                                                                                                       \
    "#define QVR_WET\n"                                                                                                                                                        \
    "float WetHash(vec2 p)\n"                                                                                                                                                  \
    "{\n"                                                                                                                                                                      \
    "	vec3 p3 = fract(vec3(p.xyx) * 0.1031);\n"                                                                                                                                \
    "	p3 += dot(p3, p3.yzx + 33.33);\n"                                                                                                                                        \
    "	return fract((p3.x + p3.y) * p3.z);\n"                                                                                                                                   \
    "}\n"                                                                                                                                                                      \
    "float WetNoise(vec2 p) // 0..1, smooth: where the ground lies low\n"                                                                                                      \
    "{\n"                                                                                                                                                                      \
    "	vec2 i = floor(p), f = p - i;\n"                                                                                                                                         \
    "	f = f * f * (3.0 - 2.0 * f);\n"                                                                                                                                          \
    "	return mix(mix(WetHash(i), WetHash(i + vec2(1.0, 0.0)), f.x), mix(WetHash(i + vec2(0.0, 1.0)), WetHash(i + vec2(1.0)), f.x), f.y);\n"                                    \
    "}\n"                                                                                                                                                                      \
    "float WetReach(vec3 p, vec3 n) // 0 dry .. 1 rained on, thinning out over some 20 units: four cells blended and one 12 units to each side\n"                              \
    "{\n"                                                                                                                                                                      \
    "	// Mostly every cell it could read says the same: the rows past the cells' have the heights that settle it\n"                                                            \
    "	ivec2 cell = ivec2(floor((p.xy + WetFall.xy * p.z - WetMap.xy) * WetMap.z));\n"                                                                                          \
    "	if (all(greaterThanEqual(cell, ivec2(0))) && all(lessThan(cell, ivec2(WetDims.xy))))\n"                                                                                  \
    "	{\n"                                                                                                                                                                     \
    "		ivec4 reach = texelFetch(WetRain, cell + ivec2(0, int(WetDims.y)), 0); // (vr_rainmap.cpp Reach)\n"                                                                     \
    "		ivec2 settled = n.z > 0.7 ? reach.xy : reach.zw;\n"                                                                                                                     \
    "		float z = p.z + 14.0; // (WetCell's)\n"                                                                                                                                 \
    "		if (settled.x == 32767 || z < float(settled.x) * WetMap.w)\n"                                                                                                           \
    "			return 0.0;\n"                                                                                                                                                         \
    "		if (settled.y != -32767 && z >= float(-settled.y) * WetMap.w)\n"                                                                                                        \
    "			return 1.0;\n"                                                                                                                                                         \
    "	}\n"                                                                                                                                                                     \
    "	vec2 q = p.xy + p.z * vec2(0.61, 0.47); // (down a wall too)\n"                                                                                                          \
    "	vec2 off = (vec2(WetNoise(q / 26.0), WetNoise(q.yx / 26.0 + 37.0)) - 0.5) * 26.0 + (vec2(WetNoise(q / 8.0), WetNoise(q.yx / 8.0 + 71.0)) - 0.5) * 9.0;\n"                \
    "	off -= n.xy * dot(off, n.xy); // (along a wall, not through it)\n"                                                                                                       \
    "	vec2 c = (p.xy + off + WetFall.xy * p.z - WetMap.xy) * WetMap.z - 0.5;\n"                                                                                                \
    "	ivec2 g = ivec2(floor(c));\n"                                                                                                                                            \
    "	vec2 t = c - floor(c);\n"                                                                                                                                                \
    "	float r = mix(mix(WetCell(g, p.z), WetCell(g + ivec2(1, 0), p.z), t.x),\n"                                                                                               \
    "	              mix(WetCell(g + ivec2(0, 1), p.z), WetCell(g + ivec2(1, 1), p.z), t.x), t.y);\n"                                                                           \
    "	float s = 12.0 * WetMap.z;\n"                                                                                                                                            \
    "	vec2 a = abs(n.x) > 0.7 ? vec2(0.0, s) : vec2(s, 0.0), b = abs(n.y) > 0.7 ? vec2(s, 0.0) : vec2(0.0, s);\n"                                                              \
    "	return (2.0 * r + WetCell(ivec2(floor(c + 0.5 + a)), p.z) + WetCell(ivec2(floor(c + 0.5 - a)), p.z) +\n"                                                                 \
    "	        WetCell(ivec2(floor(c + 0.5 + b)), p.z) + WetCell(ivec2(floor(c + 0.5 - b)), p.z)) / 6.0;\n"                                                                     \
    "}\n"                                                                                                                                                                      \
    "float WetPool(vec2 at, float h, float much) // 0 dry .. 1 under water: vr_puddles.cpp's wetness(); in_puddle.x the texture's own level (times much, at the wet's edge)\n" \
    "{\n"                                                                                                                                                                      \
    "	float level = in_puddle.x * mix(0.6, 1.0, much);\n"                                                                                                                      \
    "	float low = 0.5 + (WetNoise(at / 72.0) * 0.65 + WetNoise(at / 23.0) * 0.35 - 0.5) * max(in_puddle.y, 0.0);\n"                                                            \
    "	if (in_puddle.y < 0.0 || LightTweak.w <= 0.0) // (no heights: the water lies in soft patches of its own)\n"                                                              \
    "		h = 0.15 + 0.7 * smoothstep(0.2, 0.8, 0.5 * WetNoise(at / 19.0) + 0.5 * WetNoise(at / 7.0));\n"                                                                         \
    "	return max(smoothstep(0.0, 0.12, level * (low * 1.9 - 0.25) - h + 0.06), 0.8 * smoothstep(0.0, 0.1, level * (1.1 + 0.4 * low) - h)); // (standing; in the joints)\n"     \
    "}\n"                                                                                                                                                                      \
    "#endif\n"

// After the normal map and the specular map, before the baked light's sheen (QVR_WORLD_FS_LIGHT): the texture darker,
// its bumps drowned where water stands, the sheen's lobe (SpecLobe) tighter and stronger, the sky and the lights on it.
#define QVR_WORLD_FS_WET                                                                                                                                                                                                                                        \
    "#ifdef QVR_WET\n"                                                                                                                                                                                                                                          \
    "	float wet_film = 0.0; // how much water lies on it, for its sheen (QVR_WORLD_FS_WET_SHEEN)\n"                                                                                                                                                             \
    "	float wet_pool = 0.0; // ... standing in it\n"                                                                                                                                                                                                            \
    "	vec3 wet_sky = vec3(0.0); // the sky's and the lights' reflections\n"                                                                                                                                                                                     \
    "	vec3 wet_up = facing; // the water's own normal: level on gentle ground, whatever way each of its triangles leans (no seams)\n"                                                                                                                           \
    "	if (AmbientLight.w > 0.0)\n"                                                                                                                                                                                                                              \
    "	{\n"                                                                                                                                                                                                                                                      \
    "		wet_up = normalize(mix(facing, vec3(0.0, 0.0, 1.0), smoothstep(0.55, 0.85, facing.z)));\n"                                                                                                                                                               \
    "		float wet_side = 0.3 + 0.7 * max(dot(facing.xy, -WetFall.zw), 0.0);\n"                                                                                                                                                                                   \
    "		float wet_face = facing.z > 0.0 ? mix(wet_side, 1.0, smoothstep(0.1, 0.6, facing.z)) : mix(wet_side, 0.0, smoothstep(0.05, 0.4, -facing.z));\n"                                                                                                          \
    "		vec3 wet_at = floor(in_pos + facing * 0.25) + 0.5; // (whole units)\n"                                                                                                                                                                                   \
    "		float wet_near = wet_face > 0.0 ? WetReach(wet_at + facing * ((1.0 - abs(facing.z)) / WetMap.z), facing) : 0.0;\n"                                                                                                                                       \
    "		float wet_reach = wet_face * smoothstep(0.35, 0.9, wet_near); // (the rest of the way out: only damp)\n"                                                                                                                                                 \
    "		if (wet_near > 0.0)\n"                                                                                                                                                                                                                                   \
    "		{\n"                                                                                                                                                                                                                                                     \
    "			float wet_h = LightTweak.w > 0.0 ? textureGrad(NormalTex, QVR_WUV(puv), duvdx, duvdy).a : 1.0; // the texel's height\n"                                                                                                                                 \
    "			if (in_puddle.x > 0.0 && facing.z > 0.55 && wet_near > 0.2) // (else the terms before WetPool are 0)\n"                                                                                                                                                 \
    "				wet_pool = wet_face * smoothstep(0.2, 0.5, wet_near) * smoothstep(0.55, 0.8, facing.z) * WetPool(wet_at.xy, wet_h, smoothstep(0.3, 0.9, wet_near));\n"                                                                                                 \
    "			float wet_damp = 0.3 * WetLook.w * wet_face * smoothstep(0.05, 0.35, wet_near) * (1.0 - smoothstep(0.35, 0.9, wet_near)) * min(4.0 * max(WetDims.z, WetDims.w), 1.0);\n"                                                                                \
    "			float wet_all = wet_reach * WetDims.z * (0.8 + 0.2 * (1.0 - wet_h));\n"                                                                                                                                                                                 \
    "			wet_film = min(max(wet_all, wet_pool), 1.0);\n"                                                                                                                                                                                                         \
    "			float wet_lum = dot(result.rgb, vec3(0.299, 0.587, 0.114));\n"                                                                                                                                                                                          \
    "			result.rgb = max(mix(vec3(wet_lum), result.rgb, 1.0 + 0.3 * wet_all), 0.0) * (1.0 - max(WetLook.w * wet_film, wet_damp)) * (1.0 - 0.3 * wet_pool);\n"                                                                                                   \
    "			bumped = normalize(mix(bumped, wet_up, max(0.85 * wet_pool, 0.2 * wet_all)));\n"                                                                                                                                                                        \
    "			float wet_lobe = SpecLobe.x * mix(1.0, WetLook.y * (1.0 + wet_pool), wet_film);\n"                                                                                                                                                                      \
    "			SpecLobe = vec2(wet_lobe, SpecLobe.y * (wet_lobe + 1.0) / (SpecLobe.x + 1.0) * (1.0 + 0.6 * wet_all + 0.4 * wet_pool));\n"                                                                                                                              \
    "			vec3 wet_eye = normalize(EyePos - wet_at);\n"                                                                                                                                                                                                           \
    "			float wet_graze = 1.0 - max(dot(bumped, wet_eye), 0.0);\n"                                                                                                                                                                                              \
    "			float wet_g2 = wet_graze * wet_graze;\n"                                                                                                                                                                                                                \
    "			wet_sky = WetSky.rgb * ((0.03 + 0.97 * wet_g2 * wet_g2 * wet_graze) * (0.35 * wet_all + 0.65 * wet_pool) * max(reflect(-wet_eye, bumped).z, 0.0));\n"                                                                                                   \
    "			// The lights: how far the half-way direction leans off the face, along the way one looks and across it.\n"                                                                                                                                             \
    "			vec3 wet_along = wet_eye - wet_up * dot(wet_eye, wet_up);\n"                                                                                                                                                                                            \
    "			wet_along /= max(length(wet_along), 0.001);\n"                                                                                                                                                                                                          \
    "			vec3 wet_across = cross(wet_up, wet_along);\n"                                                                                                                                                                                                          \
    "			vec3 wet_lean = (bumped - wet_up) * 0.28; // (the stones' own bumps break the streak up)\n"                                                                                                                                                             \
    "			vec2 wet_tight = vec2(0.5) / (WetStreak.xy * WetStreak.xy) * (1.0 + 1.5 * wet_pool);\n"                                                                                                                                                                 \
    "			float wet_mirror = WetStreak.z * (0.45 * wet_film + 0.75 * wet_pool) * (0.35 + 0.65 * wet_g2) * mix(0.3, 1.0, smoothstep(0.2, 0.8, facing.z)) * (1.0 - smoothstep(0.7, 1.3, distance(EyePos, wet_at) / WetStreak.w)); // (none glints on far cliffs)\n" \
    "			int wet_n = int(WetLook.z);\n"                                                                                                                                                                                                                          \
    "			if (wet_mirror > 0.001 && wet_n > 0)\n"                                                                                                                                                                                                                 \
    "			{\n"                                                                                                                                                                                                                                                    \
    "				vec3 wet_lit = vec3(0.0);\n"                                                                                                                                                                                                                           \
    "				for (int i = 0; i < wet_n; i++)\n"                                                                                                                                                                                                                     \
    "				{\n"                                                                                                                                                                                                                                                   \
    "					vec4 at = WetLights[i * 2];\n"                                                                                                                                                                                                                        \
    "					vec3 to = at.xyz - wet_at * at.w;\n"                                                                                                                                                                                                                  \
    "					float far = length(to);\n"                                                                                                                                                                                                                            \
    "					to /= max(far, 0.001);\n"                                                                                                                                                                                                                             \
    "					float near = max(1.0 - at.w * far / WetStreak.w, 0.0), above = dot(to, wet_up);\n"                                                                                                                                                                    \
    "					if (near <= 0.0 || above <= 0.0) // (out of reach, or behind the surface: it adds exactly 0)\n"                                                                                                                                                       \
    "						continue;\n"                                                                                                                                                                                                                                         \
    "					vec3 h = to + wet_eye;\n"                                                                                                                                                                                                                             \
    "					float up = dot(h, wet_up);\n"                                                                                                                                                                                                                         \
    "					vec2 lean = vec2(dot(h, wet_along), dot(h, wet_across)) / max(up, 0.001) - vec2(dot(wet_lean, wet_along), dot(wet_lean, wet_across));\n"                                                                                                              \
    "					wet_lit += WetLights[i * 2 + 1].rgb * (exp(-dot(lean * lean, wet_tight)) * near * smoothstep(0.0, 0.15, above));\n"                                                                                                                                   \
    "				}\n"                                                                                                                                                                                                                                                   \
    "				wet_sky += wet_lit * wet_mirror;\n"                                                                                                                                                                                                                    \
    "			}\n"                                                                                                                                                                                                                                                    \
    "		}\n"                                                                                                                                                                                                                                                     \
    "	}\n"                                                                                                                                                                                                                                                      \
    "#endif\n"

// Once every light's sheen is in specular_light: water's grows the flatter one looks over it, so the lights far over the
// ground lie on it in long streaks and what is at one's feet stays dark; it has the light's colour, whatever the
// texture's own shine map says, and levels off at about 0.6 in that colour, so that no light on it goes white.
#define QVR_WORLD_FS_WET_SHEEN                                                                                                  \
    "#ifdef QVR_WET\n"                                                                                                          \
    "	if (wet_film > 0.0)\n"                                                                                                    \
    "	{\n"                                                                                                                      \
    "		float wet_flat = 1.0 - min(abs(dot(wet_up, normalize(EyePos - in_pos))), 1.0);\n"                                        \
    "		wet_flat *= wet_flat;\n"                                                                                                 \
    "		specular_map = mix(specular_map, max(specular_map, vec3(0.35)), wet_film);\n"                                            \
    "		specular_light = specular_light * specular_map * mix(1.0, 0.1 + WetLook.x * wet_flat * wet_flat, wet_film) + wet_sky;\n" \
    "		specular_map = vec3(1.0 / (1.0 + 1.6 * wet_film * max(specular_light.r, max(specular_light.g, specular_light.b))));\n"   \
    "	}\n"                                                                                                                      \
    "#endif\n"
