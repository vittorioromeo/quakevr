// QVR: consolemod: con_view, the console's buttons as a command, and its self-test.
// Moved as it was out of console.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
QVR (consolemod): con_view <clear | timestamps | font- | font+ | line- | line+ | reset | test> -- the status bar's
buttons as a command (alone: the settings)
================
*/

// The console's font size (scr_conscale) a step smaller or bigger (scr_conwidth, if set, cleared: the scale then counts).
static void Con_StepFont (int dir)
{
	float maxscale = q_max (1.f, vid.guiwidth / 320.f);
	float cur = scr_conwidth.value > 0 ? vid.guiwidth / scr_conwidth.value : (scr_conscale.value > 0 ? scr_conscale.value : 1.f);
	float next = CLAMP (1.f, (floorf (cur / CON_FONT_STEP + 0.5f) + dir) * CON_FONT_STEP, maxscale);
	if (scr_conwidth.value > 0)
		Cvar_SetValueQuick (&scr_conwidth, 0.f);
	Cvar_SetValueQuick (&scr_conscale, next);
}

static void Con_ViewTest (void);

static void Con_ViewAction (const char *arg)
{
	if (!q_strcasecmp (arg, "clear"))
		Con_Clear_f ();
	else if (!q_strcasecmp (arg, "timestamps"))
		Cvar_SetValueQuick (&con_timestamps, con_timestamps.value ? 0.f : 1.f);
	else if (!q_strcasecmp (arg, "font-") || !q_strcasecmp (arg, "font+"))
		Con_StepFont (arg[4] == '+' ? 1 : -1);
	else if (!q_strcasecmp (arg, "line-") || !q_strcasecmp (arg, "line+"))
		Cvar_SetValueQuick (&con_linespacing, CLAMP (0, (int) con_linespacing.value + (arg[4] == '+' ? 1 : -1), CON_MAX_SPACING));
	else if (!q_strcasecmp (arg, "reset"))
	{
		Cvar_SetQuick (&con_height, con_height.default_string);
		Cvar_SetQuick (&con_height_vr, con_height_vr.default_string);
		Cvar_SetQuick (&con_linespacing, con_linespacing.default_string);
		Cvar_SetQuick (&scr_conscale, scr_conscale.default_string);
		if (scr_conwidth.value > 0)
			Cvar_SetQuick (&scr_conwidth, scr_conwidth.default_string);
		con_backscroll = 0;
	}
	else if (!q_strcasecmp (arg, "test"))
		Con_ViewTest ();
	else
	{
		Con_Printf ("con_view <clear | timestamps | font- | font+ | line- | line+ | reset | test>\n");
		Con_Printf ("con_height %g, con_linespacing %g, con_timestamps %g, scr_conscale %g, con_theme %g\n",
			con_height.value, con_linespacing.value, con_timestamps.value, scr_conscale.value, con_theme.value);
	}
}

static void Con_View_f (void)
{
	Con_ViewAction (Cmd_Argc () > 1 ? Cmd_Argv (1) : "");
}

static void Con_TestCheck (qboolean ok, const char *what, int *passed, int *failed)
{
	if (ok)
		(*passed)++;
	else
	{
		(*failed)++;
		Con_Printf ("con_view test: FAIL %s\n", what);
	}
}

// The newest message whose first row starts with `marker`: its first line, and its rows (0: none in the last 400).
static int Con_TestFind (const char *marker, int *first)
{
	int j, n, len = (int) strlen (marker);
	for (j = con_current; j > con_current - 400 && j > con_current - con_used; j--)
	{
		if (!con_wrapped[j % con_totallines] && !strncmp (Con_GetLine (j), marker, len))
		{
			*first = j;
			for (n = 1; j + n <= con_current && con_wrapped[(j + n) % con_totallines]; n++)
				;
			return n;
		}
	}
	return 0;
}

// Its letters (not spaces), and whether every "wNN" is whole on one row.
static int Con_TestLetters (int first, int rows, qboolean *wordswhole)
{
	int n = 0, r, x;
	*wordswhole = true;
	for (r = 0; r < rows; r++)
	{
		const char *t = Con_GetLine (first + r);
		for (x = 0; x < con_linewidth; x++)
		{
			if ((t[x] & 0x7f) != ' ')
				n++;
			if (t[x] == 'w' && (x == 0 || t[x - 1] == ' ') &&
				(x + 2 >= con_linewidth || !q_isdigit (t[x + 1]) || !q_isdigit (t[x + 2])))
				*wordswhole = false;
		}
	}
	return n;
}

static void Con_ViewTest (void)
{
	int passed = 0, failed = 0, b, x0, x1, y0, y1, first = 0, rows, wide, savedwidth, savedvis = con_vislines, i;
	char savedheight[32], savedspacing[32], savedscale[32], savedstamps[32], longword[101], words[200];
	qboolean whole;
	conhit_t hit;
	conofs_t ofs;
	float maxscale = q_max (1.f, vid.guiwidth / 320.f);

	q_strlcpy (savedheight, Con_HeightVar ()->string, sizeof (savedheight));
	q_strlcpy (savedspacing, con_linespacing.string, sizeof (savedspacing));
	q_strlcpy (savedscale, scr_conscale.string, sizeof (savedscale));
	q_strlcpy (savedstamps, con_timestamps.string, sizeof (savedstamps));
	Cvar_SetQuick (&con_linespacing, "1");

	// the layout of a half-screen console
	con_vislines = vid.conheight / 2;
	con_backscroll = 0;
	Con_UpdateLayout ();
	Con_TestCheck (con_layout.rows > 0 && con_layout.logbottom < con_layout.prompttop &&
		con_layout.prompttop < con_layout.bartop && con_layout.rows * con_layout.pitch >= con_layout.logbottom - con_layout.top,
		"layout", &passed, &failed);

	// the mouse over each part
	for (b = 0; b < CB_COUNT; b++)
	{
		Con_ButtonRect (b, &x0, &x1, &y0, &y1);
		hit = Con_HitUI ((x0 + x1) / 2, (y0 + y1) / 2);
		Con_TestCheck (hit.kind == CUI_BUTTON && hit.button == b, va ("button %s hit", con_buttonlabels[b]), &passed, &failed);
	}
	hit = Con_HitUI (vid.conwidth / 2, vid.conheight - 1);
	Con_TestCheck (hit.kind == (con_forcedup ? CUI_NONE : CUI_RESIZE), "bottom edge hit", &passed, &failed);
	hit = Con_HitUI (vid.conwidth - 4, (con_layout.top + con_layout.logbottom) / 2);
	Con_TestCheck (hit.kind == CUI_SCROLL, "scroll bar hit", &passed, &failed);
	hit = Con_HitUI (vid.conwidth / 2, (con_layout.top + con_layout.logbottom) / 2);
	Con_TestCheck (hit.kind == CUI_NONE, "log not a part", &passed, &failed);
	Con_TestCheck (Con_CanvasToOffset (12, Con_RowY (1) + 3, &ofs, CT_INSIDE) && ofs.line == con_current - 1 && ofs.col == 0,
		"row 1 is the line before the newest", &passed, &failed);
	Con_TestCheck (!Con_CanvasToOffset (12, con_layout.inputy + 3, &ofs, CT_INSIDE), "the prompt not the log", &passed, &failed);

	// the buttons' actions
	Con_ViewAction ("line+");
	Con_TestCheck (con_linespacing.value == 2.f, "line+", &passed, &failed);
	Con_ViewAction ("line-");
	Con_ViewAction ("line-");
	Con_TestCheck (con_linespacing.value == 0.f, "line- twice", &passed, &failed);
	Cvar_SetQuick (&con_timestamps, "0");
	Con_ViewAction ("timestamps");
	Con_TestCheck (con_timestamps.value == 1.f, "timestamps on", &passed, &failed);
	Con_Printf ("con_view test: a stamped line\n");
	Con_TestCheck (con_stamps[(con_current - 1) % con_totallines] >= 0, "a line's time kept", &passed, &failed);
	Con_ViewAction ("timestamps");
	Con_TestCheck (con_timestamps.value == 0.f, "timestamps off", &passed, &failed);
	Con_ResizeTo (0.7f);
	Con_TestCheck (fabs (Con_HeightVar ()->value - 0.7f) < 0.001f, "drag to 70%", &passed, &failed);
	Con_ResizeTo (0.05f);
	Con_TestCheck (fabs (Con_HeightVar ()->value - CON_MIN_HEIGHT) < 0.001f, "drag stops at the least", &passed, &failed);
	Con_ResizeTo (2.f);
	Con_TestCheck (Con_HeightVar ()->value == 1.f, "drag stops at the whole screen", &passed, &failed);
	if (maxscale >= 1.25f)
	{
		Cvar_SetQuick (&scr_conscale, "1");
		Con_ViewAction ("font+");
		Con_TestCheck (scr_conscale.value == 1.25f, "font+", &passed, &failed);
		Con_ViewAction ("font-");
		Con_ViewAction ("font-");
		Con_TestCheck (scr_conscale.value == 1.f, "font- stops at 1", &passed, &failed);
	}
	Cvar_SetQuick (&con_linespacing, "5");
	Cvar_SetQuick (Con_HeightVar (), "0.9");
	Con_ViewAction ("reset");
	Con_TestCheck (!strcmp (Con_HeightVar ()->string, Con_HeightVar ()->default_string) &&
		!strcmp (con_linespacing.string, con_linespacing.default_string) &&
		!strcmp (scr_conscale.string, scr_conscale.default_string), "reset", &passed, &failed);

	// the scroll bar dragged to its ends
	for (i = 0; i < 80; i++)
		Con_Printf ("con_view test: filler %d\n", i);
	Con_UpdateLayout ();
	Con_ScrollTo (Con_ScrollTrackTop ());
	Con_TestCheck (con_backscroll == Con_MaxBackscroll () && con_backscroll > 0, "scroll bar to the top", &passed, &failed);
	Con_ScrollTo (con_layout.logbottom);
	Con_TestCheck (con_backscroll == 0, "scroll bar to the bottom", &passed, &failed);

	// the buffer re-wrapped, not cut, when narrower and wide again (a long word cut, words wrapped whole)
	for (i = 0; i < 100; i++)
		longword[i] = 'a' + i % 26;
	longword[100] = 0;
	q_strlcpy (words, "conflowB", sizeof (words));
	for (i = 0; i < 40; i++)
		q_strlcat (words, va (" w%02d", i), sizeof (words));
	Con_Printf ("conflowA %s\n%s\n", longword, words);
	Con_CheckResize (); // (the width for the font size now: the test changed it)
	savedwidth = vid.conwidth;
	wide = con_linewidth;
	for (i = 0; i < 2; i++)
	{
		vid.conwidth = i ? savedwidth : 320;
		Con_CheckResize ();
		rows = Con_TestFind ("conflowA", &first);
		Con_TestCheck (rows > 0 && Con_TestLetters (first, rows, &whole) == 108 && (i || rows >= 3),
			va ("long word kept at width %d (%d rows)", con_linewidth, rows), &passed, &failed);
		rows = Con_TestFind ("conflowB", &first);
		Con_TestCheck (rows > 0 && Con_TestLetters (first, rows, &whole) == 128 && whole,
			va ("words kept whole at width %d (%d rows)", con_linewidth, rows), &passed, &failed);
	}
	Con_TestCheck (con_linewidth == wide, "width back", &passed, &failed);

	Cvar_SetQuick (Con_HeightVar (), savedheight);
	Cvar_SetQuick (&con_linespacing, savedspacing);
	Cvar_SetQuick (&scr_conscale, savedscale);
	Cvar_SetQuick (&con_timestamps, savedstamps);
	con_vislines = savedvis;
	con_backscroll = 0;
	Con_Printf ("con_view test: %d passed, %d failed\n", passed, failed);
}
