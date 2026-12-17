// QVR: the framebuffer bindings' shadow (GL_BoundDrawFramebuffer: no glGet on NVIDIA's threaded driver).
// Moved as it was out of gl_vidsdl.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: the framebuffer bindings' shadow (glquake.h, GL_BoundDrawFramebuffer). The driver's own function behind the
// engine's pointer, which every bind goes through (vr_foveated.cpp wraps it again for a scene, and puts this back).
static void (APIENTRYP gl_driverbindframebuffer) (GLenum target, GLuint framebuffer);
static GLuint gl_drawframebuffer, gl_readframebuffer;

static void APIENTRY GL_ShadowBindFramebuffer (GLenum target, GLuint framebuffer)
{
	if (vr_glpass_trace && target != GL_READ_FRAMEBUFFER && framebuffer != gl_drawframebuffer)
		VR_GLPassBind (framebuffer); // QVR: vr_gl_passes (vr/vr_profile.cpp)
	if (target != GL_READ_FRAMEBUFFER)
		gl_drawframebuffer = framebuffer;
	if (target != GL_DRAW_FRAMEBUFFER)
		gl_readframebuffer = framebuffer;
	gl_driverbindframebuffer (target, framebuffer);
}

// QVR: vr_gl_passes' render pass breakers (qfov3): the calls a tiler may end its render pass at (compute between draws,
// blits, buffer and texture updates, invalidations), noted in the frame's order with the binds while it traces.
static void (APIENTRYP gl_driverdispatchcompute) (GLuint x, GLuint y, GLuint z);
static void (APIENTRYP gl_driverblitframebuffer) (GLint sx0, GLint sy0, GLint sx1, GLint sy1, GLint dx0, GLint dy0, GLint dx1, GLint dy1, GLbitfield mask, GLenum filter);
static void (APIENTRYP gl_driverbuffersubdata) (GLenum target, GLintptr offset, GLsizeiptr size, const GLvoid *data);
static void (APIENTRYP gl_drivertexsubimage3d) (GLenum target, GLint level, GLint x, GLint y, GLint z, GLsizei w, GLsizei h, GLsizei d, GLenum format, GLenum type, const GLvoid *pixels);
static void (APIENTRYP gl_drivergeneratemipmap) (GLenum target);

static void APIENTRY GL_ShadowDispatchCompute (GLuint x, GLuint y, GLuint z)
{
	if (vr_glpass_trace)
		VR_GLPassBreak ("compute");
	gl_driverdispatchcompute (x, y, z);
}

static void APIENTRY GL_ShadowBlitFramebuffer (GLint sx0, GLint sy0, GLint sx1, GLint sy1, GLint dx0, GLint dy0, GLint dx1, GLint dy1, GLbitfield mask, GLenum filter)
{
	if (vr_glpass_trace)
		VR_GLPassBreak ("blit");
	gl_driverblitframebuffer (sx0, sy0, sx1, sy1, dx0, dy0, dx1, dy1, mask, filter);
}

static void APIENTRY GL_ShadowBufferSubData (GLenum target, GLintptr offset, GLsizeiptr size, const GLvoid *data)
{
	if (vr_glpass_trace)
		VR_GLPassBreak ("buffer update");
	gl_driverbuffersubdata (target, offset, size, data);
}

static void APIENTRY GL_ShadowTexSubImage3D (GLenum target, GLint level, GLint x, GLint y, GLint z, GLsizei w, GLsizei h, GLsizei d, GLenum format, GLenum type, const GLvoid *pixels)
{
	if (vr_glpass_trace)
		VR_GLPassBreak ("texture update (3D)");
	gl_drivertexsubimage3d (target, level, x, y, z, w, h, d, format, type, pixels);
}

static void APIENTRY GL_ShadowGenerateMipmap (GLenum target)
{
	if (vr_glpass_trace)
		VR_GLPassBreak ("mipmaps");
	gl_drivergeneratemipmap (target);
}

#define GL_INSTALL_SHADOW(name, driver) \
	if (GL_##name##Func && GL_##name##Func != GL_Shadow##name) /* (loaded anew by a vid_restart's GL_CheckExtensions) */ \
		driver = GL_##name##Func; \
	if (driver) \
		GL_##name##Func = GL_Shadow##name;

static void GL_InstallFramebufferShadow (void)
{
	GL_INSTALL_SHADOW (DispatchCompute, gl_driverdispatchcompute) // QVR: vr_gl_passes' breakers (qfov3)
	GL_INSTALL_SHADOW (BlitFramebuffer, gl_driverblitframebuffer)
	GL_INSTALL_SHADOW (BufferSubData, gl_driverbuffersubdata)
	GL_INSTALL_SHADOW (TexSubImage3D, gl_drivertexsubimage3d)
	GL_INSTALL_SHADOW (GenerateMipmap, gl_drivergeneratemipmap)
	if (GL_BindFramebufferFunc != GL_ShadowBindFramebuffer) // (loaded anew by a vid_restart's GL_CheckExtensions)
		gl_driverbindframebuffer = GL_BindFramebufferFunc;
	GL_BindFramebufferFunc = GL_ShadowBindFramebuffer;
	GL_BindFramebufferFunc (GL_FRAMEBUFFER, 0); // a known start
}

GLuint GL_BoundDrawFramebuffer (void)
{
	return gl_drawframebuffer;
}

GLuint GL_BoundReadFramebuffer (void)
{
	return gl_readframebuffer;
}

void GL_CheckBoundFramebuffers (const char *where)
{
	GLint draw = 0, read = 0;
	glGetIntegerv (GL_DRAW_FRAMEBUFFER_BINDING, &draw);
	glGetIntegerv (GL_READ_FRAMEBUFFER_BINDING, &read);
	if ((GLuint) draw != gl_drawframebuffer || (GLuint) read != gl_readframebuffer)
		Con_Printf ("glstate: %s: framebuffers draw %d read %d bound, the engine believes %u, %u\n", where, draw, read,
			gl_drawframebuffer, gl_readframebuffer);
}

