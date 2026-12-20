// vr_glsl_gatepicture.h -- following a ray into the hub gate's picture (vr_gatepicture.cpp: the half sphere ahead of its
// eye, equal areas, x ahead, y right, z up; a: how far each texel is): for the gate's faces (vr_glsl_surface.h,
// LiquidGatePicture) and the step through it (vr_gatetransition.cpp). Needs `uniform sampler2D GatePictureTex`.
#pragma once

// clang-format off
#define QVR_GATE_PICTURE_GLSL \
    "vec2 GatePictureAt(vec3 d)\n" \
    "{\n" \
    "	return d.yz / sqrt(1.0 + max(d.x, 0.0)) * 0.5 + 0.5;\n" \
    "}\n" \
    "float GatePictureFar(vec3 d)\n" \
    "{\n" \
    "	ivec2 size = textureSize(GatePictureTex, 0);\n" \
    "	return texelFetch(GatePictureTex, clamp(ivec2(GatePictureAt(d) * vec2(size)), ivec2(0), size - 1), 0).a;\n" \
    "}\n" \
    "// The way from the picture's eye to what a ray meets (r, from o off that eye). k2: the ray's distance from the eye,\n" \
    "// squared; b: how far along it (from o, backwards) it is nearest.\n" \
    "vec3 GatePictureMeet(vec3 o, vec3 r, float texelsPerRadian, out float b, out float k2)\n" \
    "{\n" \
    "	b = dot(o, r);\n" \
    "	k2 = max(dot(o, o) - b * b, 0.); // the ray at q = 1 / its distance from the eye: o q + r (sqrt(1 - k2 q q) - b q)\n" \
    "	float q0 = 1.0 / max(length(o), 40.0);\n" \
    "	int steps = clamp(int(sqrt(k2) * q0 * texelsPerRadian / 6.0) + 2, 3, 48);\n" \
    "	float q = q0, last = q0;\n" \
    "	vec3 seen = r, dir = r;\n" \
    "	bool behind = false;\n" \
    "	for (int i = 1; i <= steps; ++i)\n" \
    "	{\n" \
    "		q = q0 * (1.0 - float(i) / float(steps));\n" \
    "		dir = o * q + r * (sqrt(1.0 - k2 * q * q) - b * q);\n" \
    "		bool met = i == steps || GatePictureFar(dir) * q <= 1.0;\n" \
    "		if (met && !behind)\n" \
    "		{\n" \
    "			float near = last, beyond = q;\n" \
    "			for (int j = 0; j < 6; ++j)\n" \
    "			{\n" \
    "				float mid = 0.5 * (near + beyond);\n" \
    "				vec3 d = o * mid + r * (sqrt(1.0 - k2 * mid * mid) - b * mid);\n" \
    "				if (GatePictureFar(d) * mid <= 1.0)\n" \
    "					beyond = mid;\n" \
    "				else\n" \
    "					near = mid;\n" \
    "			}\n" \
    "			dir = o * beyond + r * (sqrt(1.0 - k2 * beyond * beyond) - b * beyond);\n" \
    "			seen = o * near + r * (sqrt(1.0 - k2 * near * near) - b * near);\n" \
    "			if (GatePictureFar(dir) * beyond > 0.9 || i == steps)\n" \
    "				break;\n" \
    "			behind = true;\n" \
    "		}\n" \
    "		else if (!met)\n" \
    "			behind = false;\n" \
    "		if (i == steps)\n" \
    "			dir = seen;\n" \
    "		last = q;\n" \
    "	}\n" \
    "	return dir;\n" \
    "}\n"
// clang-format on
