// QVR: the driver's threads compile a set: its statuses checked once, at its end.
// Moved as it was out of gl_shaders.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
GL_DeferredCheck -- QVR

The deferred programs' statuses (gl_shaders_deferred), in the order they were made: each one's shaders' compile, then
its link; the first failure reported as GL_CreateShader and GL_CreateProgramFromShaders would have.
=============
*/
static void GL_DeferredCheck (void)
{
	int i;
	for (i = 0; i < gl_num_deferred; i++)
		GL_DeferredCheckOne (&gl_deferred[i]);
	gl_num_deferred = 0;
}

static void GL_CreateShadersAll (void);

static const char *gl_shaders_why = "start-up"; // QVR: why the next GL_CreateShaders runs (VR_GLShadersBegin: the start-up's sets counted)

static void GL_CreateShadersBegin (void)
{
	VR_GLShadersBegin (gl_shaders_why); // QVR: a set's begin and end in gl_startup.log (a start stopped mid-compile is no failed start)
	gl_shaders_why = "start-up";
	if (!gl_progcache_formats_read) // QVR: a driver with no binary format has no program cache
	{
		GLint formats = 0;
		gl_progcache_formats_read = true;
		glGetIntegerv (GL_NUM_PROGRAM_BINARY_FORMATS, &formats);
		VR_ProgCacheFormats (formats);
	}
	gl_progcache_on = VR_ProgCacheOn () != 0; // QVR: the program cache (vr_program_cache; vr/vr_diskcache.cpp)
	if (gl_progcache_on)
		VR_ProgCacheBegin (gl_vendor, gl_renderer, gl_version);
}

static void GL_CreateShadersEnd (void)
{
	if (gl_progcache_on)
		VR_ProgCacheEnd (); // (the pack written when a program was made)
	VR_GLShadersEnd (gl_world_lite, gl_num_programs); // QVR
}

