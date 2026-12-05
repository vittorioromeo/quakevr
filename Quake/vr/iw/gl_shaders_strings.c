// QVR: a shader's strings, shared by GL_CreateShader and the program cache's key.
// Moved as it was out of gl_shaders.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

static int GL_ShaderStrings (GLenum type, const char *source, const char *extradefs, char *header, size_t headersize, const char **strings)
{ // QVR: a shader's strings (GL_CreateShader; the program cache's key, GL_ProgramKey)
	int numstrings = 0;
	q_snprintf (header, headersize,
		"#version 430\n"
		"\n"
		"#define BINDLESS %d\n"
		"#define REVERSED_Z %d\n"
		"#define QVR_SHADER_AB %d\n" // QVR: tests (vr_shader_reload)
		"#define QVR_MP %s\n", // QVR: qworld, the ES profile's medium precision for colours and light terms (vr_gl_mediump: lite bit 29); nothing elsewhere
		gl_bindless_able,
		gl_clipcontrol_able,
		gl_shader_ab,
		(gl_world_lite & (1 << 29)) ? "mediump" : ""
	);
	strings[numstrings++] = header;
	if (*VR_GLLimitDefines ()) // QVR (ssbo16): the features the driver's storage limits leave out (vr/vr_gllimits.cpp)
		strings[numstrings++] = VR_GLLimitDefines ();
	if (gl_multiview_compile) // QVR: a multiview twin (single-pass stereo): both eyes from each draw
		strings[numstrings++] = type == GL_VERTEX_SHADER ?
			"#extension GL_OVR_multiview2 : require\nlayout(num_views = 2) in;\n#define QVR_MULTIVIEW 1\n#define QVR_VIEW int(gl_ViewID_OVR)\n" :
			"#extension GL_OVR_multiview2 : require\n#define QVR_MULTIVIEW 1\n#define QVR_VIEW int(gl_ViewID_OVR)\n";

	if (extradefs && *extradefs)
		strings[numstrings++] = extradefs;
	strings[numstrings++] = source;
	return numstrings;
}

