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
	const qvk_image_desc *d = qvk_image_info (qvk_window_image ());
	*w = d->width;
	*h = d->height;
}

void VID_LoadingSwap (void)
{
	double swapstart;

	if (!VR_NoWindow () && !VR_SkipSwap ())
	{
		swapstart = Sys_DoubleTime ();
		if (!VR_ReflexPresent (VID_PresentInterval ()))
			VID_ShowPicture ();
		VR_MirrorPresented (swapstart);
	}
	VID_EndCoreFrame ();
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

Pixels of the last frame drawn (shotframe), presented or not: the window's own image (vk/vk_window.c), which stays till the
next frame draws into it. RGB, the bottom row first, rows packed.
=================
*/
void VID_ReadLastFrame (int x, int y, int w, int h, void *rgb)
{
	const int count = w * h;
	byte	 *rgba = (byte *) malloc ((size_t) count * 4), *out = (byte *) rgb;
	int		  i;

	if (!rgba)
		Sys_Error ("VID_ReadLastFrame: out of memory");
	if (!qvk_read (qvk_window_image (), 0, 0, (qvk_rect) {x, y, w, h}, QVK_RGBA8, rgba))
		memset (rgba, 0, (size_t) count * 4);
	for (i = 0; i < count; i++)
	{
		out[i * 3] = rgba[i * 4];
		out[i * 3 + 1] = rgba[i * 4 + 1];
		out[i * 3 + 2] = rgba[i * 4 + 2];
	}
	free (rgba);
}

int VID_LastFrameInFront (void) // (vr_shotframe_test)
{
	return vid_lastpresented;
}

