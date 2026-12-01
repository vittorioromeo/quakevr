// QVR: flatscale: the scene's viewport and drawn size without a glGet.
// Moved as it was out of gl_rmain.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
R_SceneViewport -- QVR

The viewport R_SetupGL sets for the scene (x, y, width, height), without a glGet.
=============
*/
void R_SceneViewport (int viewport[4])
{
	if (!GL_NeedsSceneEffects ())
	{
		viewport[0] = glx + r_refdef.vrect.x;
		viewport[1] = gly + glheight - r_refdef.vrect.y - r_refdef.vrect.height;
		viewport[2] = r_refdef.vrect.width;
		viewport[3] = r_refdef.vrect.height;
	}
	else
	{
		viewport[0] = 0;
		viewport[1] = 0;
		R_SceneDrawnSize (&viewport[2], &viewport[3]);
	}
}

/*
=============
R_SceneDrawnSize -- QVR (flatscale)

The scene's drawn part, from its targets' corner: r_refdef.vrect at 1/r_refdef.scale (vr_flat_render_scale's for the
window, a gate's deeper view's), within the targets.
=============
*/
void R_SceneDrawnSize (int *w, int *h)
{
	float scale = r_refdef.scale > 0.f ? r_refdef.scale : 1.f;
	if (VR_DlssDrawn ()) // QVR: DLSS wrote the view back at its full size (vr/vr_dlss.cpp): the warp takes it as native
		scale = 1.f;
	*w = (int) (r_refdef.vrect.width / scale + 0.001f);
	*h = (int) (r_refdef.vrect.height / scale + 0.001f);
	if (framebufs.scene_width > 0)
	{
		*w = q_min (*w, framebufs.scene_width);
		*h = q_min (*h, framebufs.scene_height);
	}
	*w = q_max (*w, 1);
	*h = q_max (*h, 1);
}

