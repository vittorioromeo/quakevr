// QVR: the command buffer that grows (Cbuf_Reserve) and its seat markers (splitscreen).
// Moved as it was out of cmd.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
============
Cbuf_Compact -- QVR

The text Cbuf_Execute already ran removed from the front.
============
*/
static void Cbuf_Compact (void)
{
	if (!cbuf_start)
		return;
	cmd_text.cursize -= cbuf_start;
	memmove (cmd_text.data, cmd_text.data + cbuf_start, cmd_text.cursize);
	cbuf_start = 0;
}

/*
============
Cbuf_Reserve -- QVR

Room for l more bytes (and a terminator); false (and a message) only when the memory can't be had.
============
*/
static qboolean Cbuf_Reserve (int l)
{
	int newsize;
	byte *newdata;

	Cbuf_Compact ();
	if (l < 0 || cmd_text.cursize + l >= cmd_text.maxsize)
	{
		if (l < 0 || l > (1 << 30) - cmd_text.cursize)
		{
			Con_Printf ("\x02" "Cbuf_AddText: overflow: %d more bytes of commands can't be held\n", l);
			return false;
		}
		newsize = cmd_text.maxsize;
		while (cmd_text.cursize + l >= newsize)
			newsize *= 2;
		newdata = (byte *) VR_HeapRealloc (cmd_text.data, newsize);
		if (!newdata)
		{
			Con_Printf ("\x02" "Cbuf_AddText: overflow: out of memory for %d bytes of commands\n", newsize);
			return false;
		}
		cmd_text.data = newdata;
		cmd_text.maxsize = newsize;
	}
	if (cmd_text.cursize + l > cmd_limits.cbuf_peak)
		cmd_limits.cbuf_peak = cmd_text.cursize + l;
	return true;
}

/*
============
Cbuf_WriteSeat, Cbuf_MarkSeat, Cbuf_SeatAtEnd -- QVR (splitscreen: see cbuf_headseat)

A marker line at the end (its own line: text before it may lack its newline); one only where the queueing seat is
not the one the buffer's end already runs as; the seat the buffer's end runs as, read from its markers.
============
*/
static qboolean Cbuf_WriteSeat (int seat)
{
	char	m[16];
	int		l = q_snprintf (m, sizeof (m), "\n_seat %d\n", seat);

	if (!Cbuf_Reserve (l))
		return false;
	SZ_Write (&cmd_text, m, l);
	return true;
}

static void Cbuf_MarkSeat (void)
{
	const cmd_seats_t *seats = Host_CommandSeats ();
	int seat = seats ? seats->current () : 0;

	if (seat != cbuf_tailseat && Cbuf_WriteSeat (seat))
		cbuf_tailseat = seat;
}

static int Cbuf_SeatAtEnd (void)
{
	const char	*t = (const char *) cmd_text.data;
	int			i, seat = cbuf_headseat;

	for (i = cbuf_start; i + 6 < cmd_text.cursize; i++)
		if ((i == cbuf_start || t[i - 1] == '\n') && !strncmp (t + i, "_seat ", 6))
			seat = Q_atoi (t + i + 6);
	return seat;
}
