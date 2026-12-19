// vr_glsl_wet.h -- the wet look on whatever rain can reach (vr_weather.hpp: a map's `wet` and `puddles`; the world's
// fragment shader, gl_shaders.h): any texture of the map, from the rain's height map (vr_rainmap.cpp). Tops get darker
// and glossier, walls less (those the wind blows at more), undersides and what is under a roof not at all. Water
// gathers in the low texels of the texture's own height (its normal map's alpha), so it lies between stones and in
// wood's seams. In whole world units, as Quake's texels. Behind AmbientLight.w, which is 0 on a map without it. Not in
// the ES shaders (the Quest): they have neither the block nor the code.
#pragma once

#define QVR_WET_UNIT  19 // (the rain's height map: vr_rainmap.cpp bind)
#define QVR_WET_BLOCK 6

#define QVR_WORLD_FS_WET_FUNCTIONS                                                                                                          \
    "#if !defined(GL_ES) && MODE != 2\n"                                                                                                    \
    "#define QVR_WET\n"                                                                                                                     \
    "layout(std140, binding=6) uniform WetBlock\n"                                                                                          \
    "{\n"                                                                                                                                   \
    "	vec4	WetMap; // xy the rain map's corner, z one over a cell, w units a height step\n"                                                 \
    "	vec4	WetDims; // xy its cells, z wetness, w puddles\n"                                                                                \
    "	vec4	WetFall; // xy units across for each unit down, zw the way the wind blows\n"                                                     \
    "	vec4	WetSky; // rgb the sky's light, for its reflection\n"                                                                            \
    "	vec4	WetLook; // x how much the sheen grows at flat angles, y its lobe times the dry one's (under 1: broader)\n"                      \
    "};\n"                                                                                                                                  \
    "layout(binding=19) uniform isampler2D WetRain;\n"                                                                                      \
    "float WetCell(ivec2 g, float z) // whether rain reaches height z in cell g\n"                                                          \
    "{\n"                                                                                                                                   \
    "	if (any(lessThan(g, ivec2(0))) || any(greaterThanEqual(g, ivec2(WetDims.xy))))\n"                                                     \
    "		return 0.0;\n"                                                                                                                       \
    "	ivec4 q = texelFetch(WetRain, g, 0);\n"                                                                                               \
    "	if (q.x == -32768)\n"                                                                                                                 \
    "		return 0.0;\n"                                                                                                                       \
    "	z += 14.0; // (a step's foot, a slope in the cell)\n"                                                                                 \
    "	bool second = q.z != -32768 && z < float(q.y) * WetMap.w && z < float(q.z) * WetMap.w;\n"                                             \
    "	return z >= float((second ? q.w : q.y) & ~1) * WetMap.w ? 1.0 : 0.0;\n"                                                               \
    "}\n"                                                                                                                                   \
    "float WetReach(vec3 p) // 0 dry .. 1 rained on: four cells blended, a soft edge a cell wide\n"                                         \
    "{\n"                                                                                                                                   \
    "	vec2 c = (p.xy + WetFall.xy * p.z - WetMap.xy) * WetMap.z - 0.5;\n"                                                                   \
    "	ivec2 g = ivec2(floor(c));\n"                                                                                                         \
    "	vec2 t = c - floor(c);\n"                                                                                                             \
    "	return mix(mix(WetCell(g, p.z), WetCell(g + ivec2(1, 0), p.z), t.x),\n"                                                               \
    "	           mix(WetCell(g + ivec2(0, 1), p.z), WetCell(g + ivec2(1, 1), p.z), t.x), t.y);\n"                                           \
    "}\n"                                                                                                                                   \
    "float WetHash(vec2 p)\n"                                                                                                               \
    "{\n"                                                                                                                                   \
    "	vec3 p3 = fract(vec3(p.xyx) * 0.1031);\n"                                                                                             \
    "	p3 += dot(p3, p3.yzx + 33.33);\n"                                                                                                     \
    "	return fract((p3.x + p3.y) * p3.z);\n"                                                                                                \
    "}\n"                                                                                                                                   \
    "float WetNoise(vec2 p) // 0..1, smooth: where the ground lies low\n"                                                                   \
    "{\n"                                                                                                                                   \
    "	vec2 i = floor(p), f = p - i;\n"                                                                                                      \
    "	f = f * f * (3.0 - 2.0 * f);\n"                                                                                                       \
    "	return mix(mix(WetHash(i), WetHash(i + vec2(1.0, 0.0)), f.x), mix(WetHash(i + vec2(0.0, 1.0)), WetHash(i + vec2(1.0)), f.x), f.y);\n" \
    "}\n"                                                                                                                                   \
    "#endif\n"

// After the normal map and the specular map, before the baked light's sheen (QVR_WORLD_FS_LIGHT): the texture darker,
// its bumps drowned where water stands, the sheen's lobe (SpecLobe) tighter and stronger, the sky on it.
#define QVR_WORLD_FS_WET                                                                                                                                      \
    "#ifdef QVR_WET\n"                                                                                                                                        \
    "	float wet_film = 0.0; // how much water lies on it, for its sheen (QVR_WORLD_FS_WET_SHEEN)\n"                                                           \
    "	vec3 wet_sky = vec3(0.0);\n"                                                                                                                            \
    "	if (AmbientLight.w > 0.0)\n"                                                                                                                            \
    "	{\n"                                                                                                                                                    \
    "		float wet_side = 0.4 + 0.4 * max(dot(facing.xy, -WetFall.zw), 0.0);\n"                                                                                 \
    "		float wet_face = facing.z > 0.0 ? mix(wet_side, 1.0, smoothstep(0.1, 0.6, facing.z)) : mix(wet_side, 0.0, smoothstep(0.05, 0.4, -facing.z));\n"        \
    "		vec3 wet_at = floor(in_pos + facing * 0.25) + 0.5; // (whole units)\n"                                                                                 \
    "		float wet_reach = wet_face > 0.0 ? wet_face * WetReach(wet_at + facing * ((1.0 - abs(facing.z)) / WetMap.z)) : 0.0;\n"                                 \
    "		if (wet_reach > 0.0)\n"                                                                                                                                \
    "		{\n"                                                                                                                                                   \
    "			float wet_h = LightTweak.w > 0.0 ? textureGrad(NormalTex, QVR_WUV(puv), duvdx, duvdy).a : 1.0; // the texel's height\n"                               \
    "			float wet_low = WetNoise(wet_at.xy / 72.0) * 0.65 + WetNoise(wet_at.xy / 23.0) * 0.35;\n"                                                             \
    "			float wet_level = WetDims.w * (wet_low * 1.9 - 0.25);\n"                                                                                              \
    "			float wet_pool = wet_reach * smoothstep(0.6, 0.9, facing.z) * smoothstep(0.0, 0.12, wet_level - wet_h + 0.06);\n"                                     \
    "			float wet_all = wet_reach * WetDims.z * (0.8 + 0.2 * (1.0 - wet_h));\n"                                                                               \
    "			float wet_lum = dot(result.rgb, vec3(0.299, 0.587, 0.114));\n"                                                                                        \
    "			result.rgb = max(mix(vec3(wet_lum), result.rgb, 1.0 + 0.25 * wet_all), 0.0) * (1.0 - 0.45 * max(wet_all, wet_pool)) * (1.0 - 0.15 * wet_pool);\n"     \
    "			bumped = normalize(mix(bumped, facing, max(0.85 * wet_pool, 0.2 * wet_all)));\n"                                                                      \
    "			float wet_lobe = SpecLobe.x * mix(1.0, WetLook.y * (1.0 + wet_pool), min(max(wet_all, wet_pool), 1.0));\n"                                            \
    "			SpecLobe = vec2(wet_lobe, SpecLobe.y * (wet_lobe + 1.0) / (SpecLobe.x + 1.0) * (1.0 + 0.6 * wet_all + 0.4 * wet_pool));\n"                            \
    "			vec3 wet_eye = normalize(EyePos - in_pos);\n"                                                                                                         \
    "			float wet_graze = 1.0 - max(dot(bumped, wet_eye), 0.0);\n"                                                                                            \
    "			wet_film = min(max(wet_all, wet_pool), 1.0);\n"                                                                                                       \
    "			float wet_g2 = wet_graze * wet_graze;\n"                                                                                                              \
    "			wet_sky = WetSky.rgb * ((0.03 + 0.97 * wet_g2 * wet_g2 * wet_graze) * (0.35 * wet_all + 0.65 * wet_pool) * max(reflect(-wet_eye, bumped).z, 0.0));\n" \
    "		}\n"                                                                                                                                                   \
    "	}\n"                                                                                                                                                    \
    "#endif\n"

// Once every light's sheen is in specular_light: water's grows the flatter one looks over it, so the lights far over the
// ground lie on it in long streaks and what is at one's feet stays dark; it has the light's colour, whatever the
// texture's own shine map says, and levels off under 0.9 in that colour, so that no light on it goes white.
#define QVR_WORLD_FS_WET_SHEEN                                                                                                   \
    "#ifdef QVR_WET\n"                                                                                                           \
    "	if (wet_film > 0.0)\n"                                                                                                     \
    "	{\n"                                                                                                                       \
    "		float wet_flat = 1.0 - min(abs(dot(facing, normalize(EyePos - in_pos))), 1.0);\n"                                         \
    "		wet_flat *= wet_flat;\n"                                                                                                  \
    "		specular_map = mix(specular_map, max(specular_map, vec3(0.5)), wet_film);\n"                                              \
    "		specular_light = specular_light * specular_map * mix(1.0, 0.15 + WetLook.x * wet_flat * wet_flat, wet_film) + wet_sky;\n" \
    "		specular_map = vec3(1.0 / (1.0 + 1.15 * wet_film * max(specular_light.r, max(specular_light.g, specular_light.b))));\n"   \
    "	}\n"                                                                                                                       \
    "#endif\n"
