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

The loading panel's backdrop (flatloadbar2): the number of the last frame GL_EndRendering drew (0: none yet), which the
window's image holds till the panel draws into it.
=================
*/
unsigned VID_LoadingLastFrame (void)
{
	return vid_framesdrawn;
}

/*
=================
VID_FrameBegun -- QVR

Whether a frame is being drawn: GL_BeginRendering was, GL_EndRendering is still to come. By the core's number, so an error that
jumps out of a frame leaves nothing behind once the host has ended the core's (host.c).
=================
*/
qboolean VID_FrameBegun (void)
{
	return vid_framebegun == qvk_frame_number ();
}

/*
=================
VID_ReadPicture -- QVR

Pixels of an image with GL's rows: RGB, the bottom row first, rows packed. Black beyond its edges: after a change of the mode the
window's image has its new size before the next frame sets glwidth and glheight.
=================
*/
void VID_ReadPicture (qvk_image picture, int x, int y, int w, int h, void *rgb)
{
	const qvk_image_desc *d = qvk_image_info (picture);
	const int			  x0 = CLAMP (0, x, d->width), y0 = CLAMP (0, y, d->height);
	const qvk_rect		  part = {x0, y0, CLAMP (0, x + w, d->width) - x0, CLAMP (0, y + h, d->height) - y0};
	byte				 *rgba;
	int					  row, i;

	memset (rgb, 0, (size_t) w * h * 3);
	if (!picture.id || part.w <= 0 || part.h <= 0)
		return;
	rgba = (byte *) malloc ((size_t) part.w * part.h * 4);
	if (!rgba)
		Sys_Error ("VID_ReadPicture: out of memory");
	if (qvk_read (picture, 0, 0, part, QVK_RGBA8, rgba))
		for (row = 0; row < part.h; row++)
		{
			const byte *from = rgba + (size_t) row * part.w * 4;
			byte	   *to = (byte *) rgb + ((size_t) (row + part.y - y) * w + (part.x - x)) * 3;
			for (i = 0; i < part.w; i++)
				memcpy (to + i * 3, from + i * 4, 3);
		}
	free (rgba);
}

/*
=================
VID_ReadLastFrame -- QVR

Pixels of the last frame drawn (shotframe), presented or not: the window's own image (vk/vk_window.c), which stays till the
next frame draws into it.
=================
*/
void VID_ReadLastFrame (int x, int y, int w, int h, void *rgb)
{
	VID_ReadPicture (VR_NoWindow () ? (qvk_image) {0} : qvk_window_image (), x, y, w, h, rgb);
}

int VID_LastFrameInFront (void) // (vr_shotframe_test)
{
	return vid_lastpresented;
}

