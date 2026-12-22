// QVR: tests: vr_shader_reload compiles the engine's shaders again.
// Moved as it was out of gl_shaders.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
GL_ReloadShaders_f

QVR: tests: "vr_shader_reload [n]" compiles the engine's shaders again (gl_shaders.h, vr_glsl.h, vr_retro.h...), with
QVR_SHADER_AB n (0 by default): a change under "#if QVR_SHADER_AB" compared with the code before it in one run, on
the same frame (e.g. paused), for image diffs and timings.
=============
*/
void GL_ReloadShaders_f (void)
{
	gl_shader_ab = Cmd_Argc () > 1 ? atoi (Cmd_Argv (1)) : 0;
	gl_shaders_why = "vr_shader_reload";
	GL_DeleteShaders ();
	GL_CreateShaders ();
	Con_Printf ("shaders compiled again (QVR_SHADER_AB %d)\n", gl_shader_ab);
}

// QVR: tests (vr_program_cache_test, vr/vr_diskcache.cpp): the engine's set made again, as vr_shader_reload 0
void GL_ReloadShadersFor (const char *why)
{
	gl_shader_ab = 0;
	gl_shaders_why = why;
	GL_DeleteShaders ();
	GL_CreateShaders ();
}

/*
=============
GL_ReloadShadersQueued_f

QVR: "vr_shader_reload_queued" (Debug > Profiling and Memory): the set made again as a start under OpenGL ES makes it (queued, the
loading panel until done: QUEST_OPTIMISATIONS.md 6zi), on any profile; its timings in the "GL shaders queued" line.
=============
*/
void GL_ReloadShadersQueued_f (void)
{
	if (gl_queue_active)
		return;
	gl_shaders_why = "vr_shader_reload_queued";
	GL_DeleteShaders ();
	GL_CreateShadersAsync (false);
}

/*
=============
VR_InTileFragmentGLSL -- QVR

The in-tile pass's fragment shader (vr/vr_tonemap.cpp drawInTile): over an eye drawn straight into its swapchain
image, the post-process's steps after the tone curve (bullet time's look, the comfort vignette, the grade, the dither),
each pixel read where the scene left it (GL_EXT_shader_framebuffer_fetch: in the tile, on a tiler). The post-process's
own uniforms and snippets (vr/vr_glsl.h), so both look the same.
=============
*/
const char *VR_InTileFragmentGLSL (void)
{
	return
		"#version 430\n"
		"#extension GL_EXT_shader_framebuffer_fetch : require\n"
		NOISE_FUNCTIONS
		QVR_POSTPROCESS_UNIFORMS
		"layout(location=0) inout vec4 out_fragcolor; // (the pixel as the scene left it)\n"
		"\n"
		"void main()\n"
		"{\n"
		"	vec2 pp_size = PostView.xy;\n"
		QVR_POSTPROCESS_GRADE_DITHER
		"	out_fragcolor.a = 1.0;\n"
		"}\n";
}
