// QVR: splitscreen seats 1-3 join and leave the local game; a seat's own name (CL_SeatName, CL_SeatConnectLocal, CL_SeatDisconnect).
// Moved as it was out of cl_main.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=====================
CL_SeatName, CL_SeatConnectLocal, CL_SeatDisconnect

QVR: splitscreen (docs/vr-port/SPLITSCREEN.md, phase 6). A seat 1-3 joins the local game over its own loopback pair
(net_loop.c) and takes a free server slot as a network player does, under its own name (coop's "back by name" rules
apply to it); it leaves without touching the game (CL_Disconnect would end the server and every other seat's game).
=====================
*/
void CL_SeatName (int seat, char *out, size_t size)
{
	// QVR: splitmenu: a seat's own name once its player set one (vr_seatlook.cpp), else seat 1's with its number;
	// seat 1's whichever seat is current (a seat's own is in cl_name while it is)
	const char *own = seat > 0 ? VR_SeatLookName (seat) : NULL;
	if (size > 16)
		size = 16; // Same identity at connect, signon and co-op rejoin.
	if (seat <= 0)
		q_strlcpy (out, VR_SeatLookName1 (), size);
	else if (own)
		q_strlcpy (out, own, size);
	else
		q_snprintf (out, size, "%.13s %d", VR_SeatLookName1 (), seat + 1);
}

void CL_SeatConnectLocal (void)
{
	net_connect_t request = {0};
	request.seat = CL_SeatIndex ();
	if (request.seat == 0 || cls.state == ca_connected)
		return;
	CL_SeatName (request.seat, request.name, sizeof (request.name));
	cls.netcon = NET_Connect ("local", &request);
	if (!cls.netcon)
	{
		Con_Printf ("seat %d: no connection to the local game\n", CL_SeatIndex () + 1);
		return;
	}
	cls.demonum = -1;
	cls.state = ca_connected;
	CL_ClearSignons ();
	MSG_WriteByte (&cls.message, clc_nop);
}

void CL_SeatDisconnect (void)
{
	if (CL_SeatIndex () == 0)
		return;
	if (cls.state == ca_connected)
	{
		SZ_Clear (&cls.message);
		MSG_WriteByte (&cls.message, clc_disconnect);
		NET_SendUnreliableMessage (cls.netcon, &cls.message);
		SZ_Clear (&cls.message);
		NET_Close (cls.netcon);
		cls.netcon = NULL;
		cls.state = ca_disconnected;
	}
	cl.intermission = 0;
	cl.sendprespawn = false;
	CL_ClearSignons ();
}
