// QVR: splitscreen: the other seats' clients forgotten with the old world.
// Moved as it was out of host.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
Host_ClearOtherSeats -- QVR: splitscreen (split12): the other seats' clients had the old world too (their cl.worldmodel,
entities, signon): each forgotten as the current seat's is, else a seat's client frame before its reconnect read the
freed world (the crash of 2026-11-23 at a level exit: VR_TorchLights' Mod_PointInLeaf on seat 2's old world model).
Their VR client state went before the free, with the current seat's (VR_OnClearMemory: a reset may read the old world).
================
*/
static void Host_ClearOtherSeats (void)
{
	int seat, was = CL_SeatIndex ();
	for (seat = 0; seat < CL_SeatCount (); seat++)
	{
		if (seat == was || !CL_SeatNetIfMade (seat))
			continue;
		CL_SeatSet (seat);
		cl_entities = NULL;
		cl_numvisedicts = 0; // (pointers into them)
		cl_max_edicts = 0;
		cls.signon = 0;
		CL_FreeState ();
	}
	CL_SeatSet (was);
}
