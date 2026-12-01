// QVR: the notify lines in view, per seat (Con_NotifyViewLine, Con_NotifyShown, vr_notify_info).
// Moved as it was out of console.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: console line i's text when it is a notify line drawn in view (its alpha), else NULL: not the hologram's
// alone (vr_messages_hologram_only), nor the console's alone (vr_hud_console_log 0: not a game message).
static const char *Con_NotifyViewLine (int i, float *alpha)
{
	const char	*text;
	int		server;

	if (i < 0 || i <= con_current - NUM_CON_TIMES || !Con_NotifyForSeat (i)) // (splitscreen: another seat's line)
		return NULL;
	*alpha = Con_NotifyAlpha (con_times[i % NUM_CON_TIMES]);
	if (*alpha <= 0.f)
		return NULL;
	text = con_text + (i % con_totallines)*con_linewidth;
	server = vr_con_server[i % VR_CON_TIMES];
	if (server && VR_GameLineOnWrist (text, con_linewidth)) // the hologram's alone
		return NULL;
	if (VR_ConsoleLogLine (text, con_linewidth, server)) // the console's alone
		return NULL;
	return text;
}

// QVR: the first console line the notify lines are drawn from: the last CON_NOTIFY_LINES lines, as ever; while more
// than one seat plays, as far back as the newest CON_NOTIFY_LINES the current seat's tile shows (its own among the
// others': Con_NotifyForSeat), within the NUM_CON_TIMES lines kept.
static int Con_NotifyFirst (void)
{
	int		i, shown = 0;
	float	alpha;

	if (CL_SeatsInPlay () <= 1)
		return con_current - CON_NOTIFY_LINES + 1;
	for (i = con_current; i > con_current - NUM_CON_TIMES && i >= 0; i--)
		if (Con_NotifyViewLine (i, &alpha) && ++shown == CON_NOTIFY_LINES)
			return i;
	return i + 1;
}

// QVR: whether a notify line holding `text` is shown now in the current seat's view (vr_seat_look_test)
qboolean Con_NotifyShown (const char *text)
{
	char	line[256];
	int		i, len;
	float	alpha;
	const char	*t;

	for (i = Con_NotifyFirst (); i <= con_current; i++)
	{
		if (!(t = Con_NotifyViewLine (i, &alpha)))
			continue;
		len = q_min (con_linewidth, (int) sizeof (line) - 1);
		memcpy (line, t, len);
		line[len] = 0;
		if (strstr (line, text))
			return true;
	}
	for (i = 0; i < VR_CON_TIMES; i++) // (the flat visor's log and the wrist's: Con_NotifyLine)
	{
		double	seconds;
		int		server;
		if (!Con_NotifyLine (i, &t, &len, &seconds, &server))
			continue;
		len = q_min (len, (int) sizeof (line) - 1);
		memcpy (line, t, len);
		line[len] = 0;
		if (strstr (line, text))
			return true;
	}
	return false;
}

/*
================
Con_NotifyInfo_f

QVR: vr_notify_info (tests, Debug menu): the notify lines shown now, in view (or the flat screen's top) and in the
wrist gadget's log, printed to the console alone ([skipnotify]).
================
*/
static void Con_NotifyInfo_f (void)
{
	char	lines[NUM_CON_TIMES][256];
	int		i, len, count = 0;
	float	alpha;
	const char	*text;

	for (i = Con_NotifyFirst (); i <= con_current; i++) // QVR: (the current seat's: splitscreen)
	{
		if (!(text = Con_NotifyViewLine (i, &alpha)))
			continue;
		len = q_min (con_linewidth, (int) sizeof (lines[0]) - 1);
		memcpy (lines[count], text, len);
		while (len > 0 && (lines[count][len - 1] & 127) == ' ')
			len--;
		lines[count][len] = 0;
		count++;
	}
	Con_Printf ("[skipnotify]vr_notify_info: view %d line(s)%s\n", count, VR_NotifyOnWrist () ? " (not drawn: on the wrist)" : "");
	for (i = 0; i < count; i++)
		Con_Printf ("[skipnotify]  view: %s\n", lines[i]);
	VR_NotifyLogInfo ();
}
