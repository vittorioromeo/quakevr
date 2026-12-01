// QVR: the wrist gadget's log and splitscreen's per-seat notify lines (Con_NotifyLine, Con_ServerPrint, Con_PrintSeats).
// Moved as it was out of console.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
Con_NotifyLine

QVR: for the wrist gadget's log (vr_notify_wrist), the console line `age` lines back from the
newest (0): its text (con_linewidth characters, padded with spaces) and the seconds since it was
printed. 0 when there is no such line, or it is not a notify line (cleared, or [skipnotify]).
================
*/
int Con_NotifyLine (int age, const char **text, int *length, double *seconds, int *server)
{
	int line = con_current - age;
	double time;

	if (!con_initialized || age < 0 || age >= VR_CON_TIMES || age >= con_totallines || line < 0)
		return 0;
	if (!Con_NotifyForSeat (line)) // QVR: splitscreen: another seat's (the flat visor's log in each tile: its own)
		return 0;
	time = vr_con_times[line % VR_CON_TIMES];
	if (!time)
		return 0;
	*text = con_text + (line % con_totallines) * con_linewidth;
	*length = con_linewidth;
	*seconds = realtime - time;
	*server = vr_con_server[line % VR_CON_TIMES];
	return 1;
}

/*
================
Con_ServerPrint

QVR: a server's print (svc_print), its lines marked as the server's: the game's messages (pickups,
deaths, chat) for the wrist gadget's hologram (vr_messages_hologram).
================
*/
void Con_ServerPrint (const char *str)
{
	// QVR: splitscreen: "[allseats]": a broadcast (bprint), sent to one of the local seats for all of them (host.c
	// SV_BroadcastPrintf): every tile's line, not that seat's alone (Con_PrintSeats)
	con_allseats = !Q_strncmp (str, "[allseats]", 10);
	vr_con_kind = 1;
	Con_Printf ("%s", con_allseats ? str + 10 : str);
	vr_con_kind = 0;
	con_allseats = false;
}

/*
================
Con_PrintSeats, Con_NotifyForSeat

QVR: splitscreen (splitmenu, item 4): the seats the text being printed is for (con_seats): a server's print the current
seat's alone while more than one seat plays (each seat's client parses the prints the server sent that player: sprint,
and its own copy of a bprint), anything else every seat's. And whether line i is shown in the current seat's tile.
================
*/
static unsigned char Con_PrintSeats (void)
{
	if (vr_con_kind > 0 && !con_allseats && CL_SeatsInPlay () > 1)
		return (unsigned char) (1u << CL_SeatIndex ());
	return 0xff;
}

static qboolean Con_NotifyForSeat (int i)
{
	return CL_SeatsInPlay () <= 1 || (con_seats[i % NUM_CON_TIMES] & (1u << CL_SeatIndex ())) != 0;
}
