// QVR: splitscreen: the seat loop's next seat.
// Moved as it was out of host.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==================
Host_NextSeat

QVR: splitscreen (docs/vr-port/SPLITSCREEN.md, phase 6): the seat loop. The host frame runs each playing seat's part of
the client frame (the prespawn, the look and move gathered, the move sent, the server's messages read) with that seat
current, seat 0 first, then seat 0 current again; with one seat, seat 0's alone, as before. The next playing seat after
s (-1: none).
==================
*/
static int Host_NextSeat (int s)
{
	for (s++; s < CL_SeatCount (); s++)
		if (CL_SeatPlays (s))
			return s;
	return -1;
}
