// vr_carvedtext_glsl.h -- the cut letters' shader (vr_carvedtext.cpp), spliced into gl_shaders.h. Macros only.
//
// A letter's square on the surface; CarveField: the distance field, in texels, positive inside the letter. The cut's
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
    "	vec4	CutLights[8]; // xyz where, w how strong it is there on a face turned to it\n"                    \
    "};\n"

#define CARVEDTEXT_VERTEX_MAIN                                                                                    \
    "layout(location=0) in vec3 in_pos;\n"                                                                        \
    "layout(location=1) in vec2 in_texel;\n"                                                                      \
    "layout(location=2) in vec4 in_cell;\n"                                                                       \
    "\n"                                                                                                          \
    "layout(location=0) out vec3 out_pos;\n"                                                                      \
    "layout(location=1) out vec2 out_texel;\n"                                                                    \
    "layout(location=2) flat out vec4 out_cell;\n"                                                                \
    "\n"                                                                                                          \
    "void main()\n"                                                                                               \
    "{\n"                                                                                                         \
    "	out_pos = in_pos;\n"                                                                                         \
    "	out_texel = in_texel;\n"                                                                                     \
    "	out_cell = in_cell;\n"                                                                                       \
    "	// (over the surface, a little more far off, against z-fighting and the wood's own raised relief)\n"         \
    "	gl_Position = ViewProj * vec4(in_pos + Facing.xyz * (0.12 + length(in_pos - EyePos) * 0.0012), 1.0);\n"      \
    "}\n"

#define CARVEDTEXT_FRAGMENT_MAIN                                                                                       \
    "layout(binding=0) uniform sampler2D CarvedLetters;\n"                                                             \
    "\n"                                                                                                               \
    "layout(location=0) in vec3 in_pos;\n"                                                                             \
    "layout(location=1) in vec2 in_texel;\n"                                                                           \
    "layout(location=2) flat in vec4 in_cell;\n"                                                                       \
    "\n"                                                                                                               \
    "layout(location=0) out vec4 out_fragcolor;\n"                                                                     \
    "\n"                                                                                                               \
    "float CarveField(vec2 t, float lod)\n"                                                                            \
    "{\n"                                                                                                              \
    "	vec2 uv = clamp(t, in_cell.xy, in_cell.zw) / vec2(textureSize(CarvedLetters, 0));\n"                              \
    "	return (textureLod(CarvedLetters, uv, lod).r * 255.0 - 128.0) * (CARVE_SPREAD / 127.0);\n"                        \
    "}\n"                                                                                                              \
    "float CarveDepth(vec2 t, float lod)\n"                                                                            \
    "{\n"                                                                                                              \
    "	float d = CarveField(t, lod), a = d + Cut.z;\n"                                                                   \
    "	float deep = Cut.x * (d >= Cut.z ? d : a <= 0.0 ? 0.0 : a * a / (4.0 * Cut.z));\n"                                \
    "	return min(deep, Cut.y) * Up.w;\n"                                                                                \
    "}\n"                                                                                                              \
    "\n"                                                                                                               \
    "void main()\n"                                                                                                    \
    "{\n"                                                                                                              \
    "	float texel = max(max(length(dFdx(in_texel)), length(dFdy(in_texel))), 1e-4); // texels a pixel\n"                \
    "	float lod = max(log2(texel) - 0.5, 0.0);\n"                                                                       \
    "	float relief = 1.0 - smoothstep(2.5, 7.0, texel); // (small on the screen: flat, the colour alone)\n"             \
    "	vec2 t = in_texel;\n"                                                                                             \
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
    "				g1 = z1 - CarveDepth(in_texel + run * z1, lod);\n"                                                             \
    "				if (g1 >= 0.0)\n"                                                                                              \
    "					break;\n"                                                                                                     \
    "				z0 = z1;\n"                                                                                                    \
    "				g0 = g1;\n"                                                                                                    \
    "			}\n"                                                                                                            \
    "			t = in_texel + run * mix(z0, z1, clamp(-g0 / max(g1 - g0, 1e-4), 0.0, 1.0));\n"                                 \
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
    "	vec3 f = mix(vec3(1.0), Paint.rgb * (1.0 - 0.25 * deepness * relief), inside) * light;\n"                         \
    "	float dark = clamp(1.0 - min(f.r, min(f.g, f.b)), 0.0, 1.0);\n"                                                   \
    "	out_fragcolor = vec4(max(f - 1.0 + dark, vec3(0.0)), dark);\n"                                                    \
    "}\n"
