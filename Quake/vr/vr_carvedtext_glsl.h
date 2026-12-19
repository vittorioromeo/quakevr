// vr_carvedtext_glsl.h -- the cut letters' shader (vr_carvedtext.cpp), spliced into gl_shaders.h. Macros only.
//
// A letter's square on the surface; CarveField: the distance field, in texels, positive inside the letter (its own, or a
// neighbour's: the outlines of two letters meet). The cut's
// depth follows it (a V: as deep as the nearest edge is far, to a floor; its brink rounded over Cut.z texels). The
// eye's ray is walked down it (Cut.y deep at most) and the hit refined once, so the far wall slides over the near one
// as the head moves. Out: how many times brighter or darker the surface is there (the blend: dst * (rgb + 1 - a)).

#pragma once

// clang-format off

#define CARVEDTEXT_UBO                                                                                        \
    "layout(std140, binding=2) uniform CarvedTextUBO\n"                                                       \
    "{\n"                                                                                                     \
    "	vec4	Right; // xyz the line's way, w texels a unit\n"                                                  \
    "	vec4	Up; // xyz the letters' way up, w how strong the relief is (a greyed one's less)\n"               \
    "	vec4	Facing; // xyz out of the surface\n"                                                              \
    "	vec4	Cut; // x the walls' slope, y the floor's depth, z the brink's rounding (texels), w the lights\n" \
    "	vec4	Paint; // rgb what the cut's inside is multiplied by, w the light from all round\n"               \
    "	vec4	Rim; // rgb what the wood beside a letter is multiplied by\n"                                          \
    "	vec4	RimShape; // x how far it reaches (texels, 0 none), y 0 an even band 1 fading out, z how uneven\n"      \
    "	vec4	CutLights[8]; // xyz where, w how strong it is there on a face turned to it\n"                    \
    "};\n"

#define CARVEDTEXT_VERTEX_MAIN                                                                                    \
    "layout(location=0) in vec3 in_pos;\n"                                                                        \
    "layout(location=1) in vec2 in_line;\n"                                                                       \
    "layout(location=2) in vec3 in_own;\n"                                                                        \
    "layout(location=3) in vec3 in_before;\n"                                                                     \
    "layout(location=4) in vec3 in_next;\n"                                                                       \
    "\n"                                                                                                          \
    "layout(location=0) out vec3 out_pos;\n"                                                                      \
    "layout(location=1) out vec2 out_line;\n"                                                                     \
    "layout(location=2) flat out vec3 out_own;\n"                                                                 \
    "layout(location=3) flat out vec3 out_before;\n"                                                              \
    "layout(location=4) flat out vec3 out_next;\n"                                                                \
    "\n"                                                                                                          \
    "void main()\n"                                                                                               \
    "{\n"                                                                                                         \
    "	out_pos = in_pos;\n"                                                                                         \
    "	out_line = in_line;\n"     \
    "	out_own = in_own;\n"       \
    "	out_before = in_before;\n" \
    "	out_next = in_next;\n"     \
    "	// (over the surface, a little more far off, against z-fighting and the wood's own raised relief)\n"         \
    "	gl_Position = ViewProj * vec4(in_pos + Facing.xyz * (0.12 + length(in_pos - EyePos) * 0.0012), 1.0);\n"      \
    "}\n"

#define CARVEDTEXT_FRAGMENT_MAIN                                                                                       \
    "layout(binding=0) uniform sampler2D CarvedLetters;\n"                                                             \
    "\n"                                                                                                               \
    "layout(location=0) in vec3 in_pos;\n"                                                                             \
    "layout(location=1) in vec2 in_line;\n"          \
    "layout(location=2) flat in vec3 in_own;\n"      \
    "layout(location=3) flat in vec3 in_before;\n"   \
    "layout(location=4) flat in vec3 in_next;\n"     \
    "\n"                                                                                                               \
    "layout(location=0) out vec4 out_fragcolor;\n"                                                                     \
    "\n"                                                                                                               \
    "vec2 CarveFields(vec2 t, vec3 cell, float lod) // y how far outside the letter, straight\n" \
    "{\n"                                                                                         \
    "	vec2 uv = cell.xy + clamp(t - vec2(cell.z, 0.0), vec2(CARVE_LOW), vec2(CARVE_HIGH));\n"   \
    "	vec2 f = textureLod(CarvedLetters, uv / vec2(textureSize(CarvedLetters, 0)), lod).rg;\n" \
    "	return vec2((f.r * 255.0 - 128.0) / 127.0, f.g) * CARVE_SPREAD;\n"                        \
    "}\n"                                                                                         \
    "float CarveField(vec2 t, float lod)\n"                                                       \
    "{\n"                                                                                         \
    "	return CarveFields(t, in_own, lod).x;\n"                                                  \
    "}\n"                                                                                         \
    "float CarveDepth(vec2 t, float lod)\n"                                                                            \
    "{\n"                                                                                                              \
    "	float d = CarveField(t, lod), a = d + Cut.z;\n"                                                                   \
    "	float deep = Cut.x * (d >= Cut.z ? d : a <= 0.0 ? 0.0 : a * a / (4.0 * Cut.z));\n"                                \
    "	return min(deep, Cut.y) * Up.w;\n"                                                                                \
    "}\n"                                                                                                              \
    "\n"                                                                                                               \
    "void main()\n"                                                                                                    \
    "{\n"                                                                                                              \
    "	float texel = max(max(length(dFdx(in_line)), length(dFdy(in_line))), 1e-4); // texels a pixel\n"                \
    "	float lod = max(log2(texel) - 0.5, 0.0);\n"                                                                       \
    "	float relief = 1.0 - smoothstep(1.4, 4.0, texel); // (small on the screen: flat, the colour alone)\n"             \
    "	vec2 t = in_line;\n"                                                                                             \
    "	float light = 1.0, deepness = 0.5;\n"                                                                             \
    "	if (relief > 0.0)\n"                                                                                              \
    "	{\n"                                                                                                              \
    "		vec3 view = normalize(in_pos - EyePos);\n"                                                                       \
    "		vec2 run = vec2(dot(view, Right.xyz), -dot(view, Up.xyz)) / max(-dot(view, Facing.xyz), 0.2);\n"                 \
    "		float reach = Cut.y * Up.w, stride = reach / 8.0, z0 = 0.0, g0 = -CarveDepth(t, lod);\n"                           \
    "		if (g0 < 0.0)\n"                                                                                                 \
    "		{\n"                                                                                                             \
    "			float z1 = 0.0, g1 = g0;\n"                                                                                     \
    "			for (int i = 1; i <= 8; i++)\n"                                                                                 \
    "			{\n"                                                                                                            \
    "				z1 = stride * float(i);\n"                                                                                       \
    "				g1 = z1 - CarveDepth(in_line + run * z1, lod);\n"                                                             \
    "				if (g1 >= 0.0)\n"                                                                                              \
    "					break;\n"                                                                                                     \
    "				z0 = z1;\n"                                                                                                    \
    "				g0 = g1;\n"                                                                                                    \
    "			}\n"                                                                                                            \
    "			t = in_line + run * mix(z0, z1, clamp(-g0 / max(g1 - g0, 1e-4), 0.0, 1.0));\n"                                 \
    "		}\n"                                                                                                             \
    "		float e = max(0.75, texel * 0.5);\n"                                                                             \
    "		vec2 slope = vec2(CarveDepth(t + vec2(e, 0.0), lod) - CarveDepth(t - vec2(e, 0.0), lod),\n"                      \
    "			CarveDepth(t + vec2(0.0, e), lod) - CarveDepth(t - vec2(0.0, e), lod)) / (2.0 * e);\n"                          \
    "		vec3 n = normalize(Facing.xyz + Right.xyz * slope.x - Up.xyz * slope.y);\n"                                      \
    "		deepness = clamp(CarveDepth(t, lod) / max(reach, 1e-4), 0.0, 1.0);\n"                                            \
    "		float flat_light = Paint.w, cut_light = Paint.w * (1.0 - 0.45 * deepness);\n"                                    \
    "		for (int i = 0; i < int(Cut.w); i++)\n"                                                                          \
    "		{\n"                                                                                                             \
    "			vec3 to = normalize(CutLights[i].xyz - in_pos);\n"                                                              \
    "			flat_light += CutLights[i].w * max(dot(Facing.xyz, to), 0.12);\n"                                               \
    "			cut_light += CutLights[i].w * max(dot(n, to), 0.0);\n"                                                          \
    "		}\n"                                                                                                             \
    "		light = mix(1.0, clamp(cut_light / max(flat_light, 1e-3), 0.12, 2.2), relief);\n"                                \
    "	}\n"                                                                                                              \
    "	// (a little wider than cut once a stroke is a pixel or two: it stays legible)\n"                                 \
    "	float inside = clamp(CarveField(t, lod) / max(texel, 0.5) + 0.5 + 0.45 * smoothstep(1.0, 4.0, texel), 0.0, 1.0);\n" \
    "	vec3 wood = vec3(1.0);\n"                                                                              \
    "	if (RimShape.x > 0.0 && inside < 1.0)\n"                                                               \
    "	{\n"                                                                                                   \
    "		vec2 a = CarveFields(t, in_own, lod), b = CarveFields(t, in_before, lod), c = CarveFields(t, in_next, lod);\n" \
    "		float ragged = sin(t.x * 0.31 + 2.0 * sin(t.y * 0.23)) * sin(t.y * 0.37 + 1.7 * sin(t.x * 0.19));\n" \
    "		float reach = RimShape.x * (1.0 + RimShape.z * ragged);\n"                                         \
    "		float band = clamp((max(a.x, max(b.x, c.x)) + reach) / max(texel, 0.5) + 0.5, 0.0, 1.0);\n"        \
    "		float fading = smoothstep(0.0, 1.0, 1.0 - min(a.y, min(b.y, c.y)) / reach);\n"                     \
    "		wood = mix(wood, Rim.rgb, mix(band, fading, RimShape.y));\n"                                       \
    "	}\n"                                                                                                   \
    "	vec3 f = mix(wood, Paint.rgb * (1.0 - 0.25 * deepness * relief), inside) * light;\n"                         \
    "	float dark = clamp(1.0 - min(f.r, min(f.g, f.b)), 0.0, 1.0);\n"                                                   \
    "	out_fragcolor = vec4(max(f - 1.0 + dark, vec3(0.0)), dark);\n"                                                    \
    "}\n"
