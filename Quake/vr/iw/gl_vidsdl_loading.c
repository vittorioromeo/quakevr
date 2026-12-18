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

