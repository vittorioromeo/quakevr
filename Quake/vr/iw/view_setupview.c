// QVR: V_SetupView, the view's refdef and entities without drawing (split out of V_RenderView).
// Moved as it was out of view.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==================
V_SetupView -- QVR

The view's refdef and the view entities, without drawing (V_RenderView; VR_HeadlessView's frames)
==================
*/
void V_SetupView (void) // QVR
{
	{
		VR_TRACY_SCOPE ("view: calc refdef"); // QVR: profiling builds only
		if (cl.intermission)
			V_CalcIntermissionRefdef ();
		else if (!cl.paused /* && (cl.maxclients > 1 || key_dest == key_game) */)
			V_CalcRefdef (V_SeatView ()); // QVR: splitscreen: the seat's view
	}

	//johnfitz -- removed lcd code

	VR_SetupViewEntities (); // QVR
	VR_AddMpAvatars (); // QVR: the other players' hands and weapons, as their clients drew them
}
