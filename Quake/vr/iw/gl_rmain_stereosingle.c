// QVR: single-pass stereo's multiview pass (vr/vr_stereo_single.cpp).
// Moved as it was out of gl_rmain.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
R_RenderStereoSingle -- QVR

Single-pass stereo's multiview pass (vr/vr_stereo_single.cpp, docs/vr-port/STEREO.md): the view set up once for both
eyes (the first eye's r_refdef, a frustum and PVS holding both, both eyes' light clusters), then the passes ported so
far drawn once into both layers of the eyes' arrays. Each eye's own R_RenderView follows and draws the rest.
================
*/
void R_RenderStereoSingle (void)
{
	int view_numvisedicts = cl_numvisedicts;
	memcpy (r_view_visedicts, cl_visedicts, view_numvisedicts * sizeof(cl_visedicts[0]));

	VR_ProfileBeginGPU ("setup view"); // QVR: profile
	R_SetupView ();
	VR_DebugViewTrace (1); // vr_debug_views (vr/vr_viewtrace.cpp)
	VR_ProfileEnd ();
	VR_ProfileBeginGPU ("scene");
	R_PreMergeBModelCalls (); // a scene of its own (questopt6f): else its flushes took the last scene's plans, merged from the
							  // right eye's cull the frame before, and the left eye lost what only it sees
	{
		framesetup_t saved = framesetup;
		VR_StereoSingleBeginScene ();
		framesetup.scene_fbo = GL_BoundDrawFramebuffer (); // (a pass that binds the scene again binds the arrays)
		Fog_EnableGFog ();
		R_DrawEntitiesOnList (false);
		VR_StereoSingleEndScene ();
		framesetup = saved;
	}
	VR_ProfileEnd ();

	memcpy (cl_visedicts, r_view_visedicts, view_numvisedicts * sizeof(cl_visedicts[0]));
	cl_numvisedicts = view_numvisedicts;
}

