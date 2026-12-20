// vr_glsl_flash.h -- lightning in the shaders (vr_lightning.hpp): the frame data's Flash and Bolt. All of it behind
// Flash[1].w (the sky) and Flash[0].w (the ground), 0 but for the moments of a strike.
#pragma once

#define QVR_BOLT_MAIN     16   // a bolt's pieces from the cloud to the ground
#define QVR_BOLT_BRANCHES 3    // ... its branches,
#define QVR_BOLT_BRANCH   5    // ... and the pieces of each
#define QVR_BOLT_SEGMENTS 31   // together
#define QVR_FLASH_TOP     0.8f // the most light a flash brings anything to (0.5: Quake's full light)

// The sky's colour `c` the way `d` (a unit vector, the world's): its clouds lit, most round the strike (light added to
// what is neither dark nor bright: the moon and the stars shine no more than they did), and the bolt on it, in squares
// as coarse as the sky's own texels. After FRAMEDATA_BUFFER.
#define QVR_FLASH_SKY_GLSL                                                                                             \
    "vec3 QvrSkyFlash(vec3 c, vec3 d)\n"                                                                               \
    "{\n"                                                                                                              \
    "	if (Flash[1].w <= 0.0)\n"                                                                                        \
    "		return c;\n"                                                                                                    \
    "	float at = max(dot(d, Flash[1].xyz), 0.0);\n"                                                                    \
    "	float glow = min(Flash[1].w * (0.3 + 0.35 * at + 0.9 * at * at * at * at * at * at), 0.9);\n"                    \
    "	float own = dot(c, vec3(0.3, 0.59, 0.11));\n"                                                                    \
    "	float cloud = own * (1.0 - smoothstep(0.12, 0.42, own));\n"                                                      \
    "	c += vec3(0.62, 0.7, 0.95) * (glow * (0.14 * (1.0 - smoothstep(0.2, 0.5, own)) + 3.6 * cloud));\n"               \
    "	float w = dot(d.xy, Flash[2].xy);\n"                                                                             \
    "	if (Flash[2].z <= 0.0 || w < 0.3)\n"                                                                             \
    "		return c;\n"                                                                                                    \
    "	vec2 p = vec2(dot(d.xy, vec2(Flash[2].y, -Flash[2].x)), d.z) / w;\n"                                             \
    "	p = (floor(p * 320.0) + 0.5) / 320.0;\n"                                                                         \
    "	if (abs(p.x) > 0.9 || p.y > 1.1)\n"                                                                              \
    "		return c;\n"                                                                                                    \
    "	float core = 0.0, halo = 0.0;\n"                                                                                 \
    "	for (int i = 0; i < 31; i++)\n" /* (QVR_BOLT_SEGMENTS, the first 16 its main way) */                           \
    "	{\n"                                                                                                             \
    "		vec2 a = Bolt[i].xy, ab = Bolt[i].zw - a, ap = p - a;\n"                                                        \
    "		float off = length(ap - ab * clamp(dot(ap, ab) / max(dot(ab, ab), 1e-8), 0.0, 1.0));\n"                         \
    "		float much = i < 16 ? 1.0 : 0.55;\n"                                                                            \
    "		core = max(core, much * (1.0 - smoothstep(0.0016 * much, 0.0016 * much + 0.0022, off)));\n"                     \
    "		halo = max(halo, much * exp(-off * 34.0));\n"                                                                   \
    "	}\n"                                                                                                             \
    "	return mix(c + vec3(0.35, 0.42, 0.75) * (halo * 0.4 * Flash[2].z), vec3(0.95, 0.97, 1.0), core * Flash[2].z);\n" \
    "}\n"

// How much of the flash falls on p from the sky (after QVR_RAINMAP_GLSL; desktop GL's): 0 or 1 by the rain's cell there.
// And a liquid's answer to it: its colour brighter, the sky's flash on it at flat angles, the strike's own way of glints.
#define QVR_FLASH_OPEN_GLSL                                                                   \
    "#ifndef GL_ES\n"                                                                         \
    "float QvrFlashOpen(vec3 p)\n"                                                            \
    "{\n"                                                                                     \
    "	return WetCell(ivec2(floor((p.xy + WetFall.xy * p.z - WetMap.xy) * WetMap.z)), p.z);\n" \
    "}\n"                                                                                     \
    "#endif\n"
#define QVR_FLASH_LIQUID_GLSL                                                                                              \
    "vec3 QvrLiquidFlash(vec3 c, vec3 p, vec3 n)\n"                                                                        \
    "{\n"                                                                                                                  \
    "#ifndef GL_ES\n"                                                                                                      \
    "	if (Flash[0].w > 0.0)\n"                                                                                             \
    "	{\n"                                                                                                                 \
    "		vec3 v = normalize(EyePos - p);\n"                                                                                  \
    "		float flat_on = 1.0 - min(abs(dot(v, n)), 1.0);\n"                                                                  \
    "		float glint = pow(max(dot(reflect(-v, n), Flash[1].xyz), 0.0), 20.0);\n"                                            \
    "		vec3 more = Flash[0].rgb * QvrFlashOpen(p) * (c * 1.4 + 0.04 + 0.4 * flat_on * flat_on * flat_on + 0.7 * glint);\n" \
    "		c = max(c, min(c + more, vec3(0.8)));\n"                                                                            \
    "	}\n"                                                                                                                 \
    "#endif\n"                                                                                                             \
    "	return c;\n"                                                                                                         \
    "}\n"

// The world's light (its fragment shader, after every other light, before the doubling): the clouds' from all over, more on
// what faces the strike; where the rain's map says the sky is open, thinning out at a roof's edge as the wet ground does.
#define QVR_WORLD_FS_FLASH                                                                                                        \
    "#ifdef QVR_WET\n"                                                                                                            \
    "	if (Flash[0].w > 0.0)\n"                                                                                                    \
    "	{\n"                                                                                                                        \
    "		vec3 flash_at = floor(in_pos + facing * 0.25) + 0.5 + facing * ((1.0 - abs(facing.z)) / WetMap.z);\n"                      \
    "		float flash_open = smoothstep(0.1, 0.9, WetReach(flash_at, facing));\n"                                                    \
    "		float flash_face = (0.5 + 0.25 * facing.z) * (facing.z < -0.3 ? 0.3 : 1.0) + 0.6 * max(dot(bumped, Flash[1].xyz), 0.0);\n" \
    "		total_light = max(total_light, min(total_light + Flash[0].rgb * (flash_open * flash_face), vec3(0.8)));\n"                 \
    "	}\n"                                                                                                                        \
    "#endif\n"
// ... and the translucent liquids' through the world's shader, after their look.
#define QVR_WORLD_FS_FLASH_LIQUID \
    "#if MODE == " QS_STRINGIFY(WORLDSHADER_WATER) "\n" \
    "	result.rgb = QvrLiquidFlash(result.rgb, in_pos, bumped);\n" \
    "#endif\n"

// A plant's light (the grass's and the moss's vertex shaders) under the open sky at `where`.
#define QVR_FLASH_PLANT(where)                                  \
    "#ifndef GL_ES\n"                                           \
    "	if (Flash[0].w > 0.0)\n"                                  \
    "		light += Flash[0].rgb * (1.5 * QvrFlashOpen(" where \
    "));\n"                                                     \
    "#endif\n"

// What a liquid's own shader needs of it.
#define QVR_FLASH_LIQUID_FUNCTIONS QVR_RAINMAP_GLSL QVR_FLASH_OPEN_GLSL QVR_FLASH_LIQUID_GLSL
