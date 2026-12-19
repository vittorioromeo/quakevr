// QVR: the loading panel's frames in the window (vr/vr_shaderload.cpp).
// Moved as it was out of gl_vidsdl.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=================
VID_LoadingSize, VID_LoadingSwap -- QVR

The loading panel's frames (vr/vr_shaderload.cpp: the shaders queued): the window's drawable size, its image shown.
=================
*/
void VID_LoadingSize (int *w, int *h)
{
	SDL_GL_GetDrawableSize (draw_context, w, h);
}

void VID_LoadingSwap (void)
{
	double swapstart;

	if (VR_NoWindow () || VR_SkipSwap ())
		return;
	swapstart = Sys_DoubleTime ();
	if (!VR_ReflexPresent (VID_PresentInterval ()))
		SDL_GL_SwapWindow (draw_context);
	VR_MirrorPresented (swapstart);
}

/*
=================
VID_LoadingLastFrame -- QVR

The loading panel's backdrop (flatloadbar2): the number of the last frame GL_EndRendering drew (0: none yet) and the
window's buffer that holds it: the front once presented, else the back (left unpresented: nothing drew there since, as
a load draws nothing). ES can't read its front buffer (and its back is undefined after a present): none.
=================
*/
unsigned VID_LoadingLastFrame (int *buffer)
{
	*buffer = vid_lastpresented ? GL_FRONT : GL_BACK;
#ifdef __ANDROID__
	if (vid_lastpresented)
		return 0;
#endif
	return vid_framesdrawn;
}

/*
=================
VID_ReadLastFrame -- QVR

Pixels of the last frame drawn (shotframe): `screenshot` runs between two frames, when that frame is in the front buffer
if it was presented, else still in the back one (VR_SkipSwap). After a swap the back buffer holds the frame of the
present before: one frame old when every frame is presented, dozens in a test's unpaced run (ten presents a second). Inside
a frame, before its present (VR_FrameDrawn): the back buffer. ES can't read its front buffer: the back, as it is.
RGB, the bottom row first, rows packed.
=================
*/
void VID_ReadLastFrame (int x, int y, int w, int h, void *rgb)
{
	GLint was = 0;

	glGetIntegerv (GL_READ_FRAMEBUFFER_BINDING, &was);
	GL_BindFramebufferFunc (GL_READ_FRAMEBUFFER, 0);
	glPixelStorei (GL_PACK_ALIGNMENT, 1);/* for widths that aren't a multiple of 4 */
#ifndef __ANDROID__
	if (vid_lastpresented)
		glReadBuffer (GL_FRONT);
#endif
	glReadPixels (x, y, w, h, GL_RGB, GL_UNSIGNED_BYTE, rgb);
#ifndef __ANDROID__
	if (vid_lastpresented)
		glReadBuffer (GL_BACK);
#endif
	GL_BindFramebufferFunc (GL_READ_FRAMEBUFFER, (GLuint) was);
}

int VID_LastFrameInFront (void) // (vr_shotframe_test)
{
	return vid_lastpresented;
}

