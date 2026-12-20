// QVR: the Load Autosave menu.
// Moved as it was out of menu.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

//=============================================================================
/* LOAD AUTOSAVE MENU */ // QVR

// QVR: Load Autosave (the main menu's row, Options > Saves and Autosaves, menu_autosaves) and the death menu (single
// player, on request or after vr_death_menu_delay in Automatic mode: M_CheckDeathMenu; player feedback: an autosave in an ambush trapped
// them). The rotating autosaves (vr_continue.cpp), newest first, each in two lines: its map and title; health, armor,
// time into the level and how long ago. The death menu has Respawn (as fire does: the last save loaded, sv_autoload,
// else the level again) and Restart the Level above them; Back from it to the dead player (a press opens it again: only
// its choices respawn).
// (The author, 2026-10-22: it sat low on the VR menu's canvas, its rows crammed: the title now near the canvas's top,
// the rows further apart.)
// (menufilter3, his item 6 of 2026-12-05: a scrollbar and the filter panel right of the rows, as the settings pages and
// Play Custom Map have them; the rows the panel's text matches (their two lines), the death menu's all; no "more
// below...")
#define AUTOSAVES_PAD	16	// the title below the canvas's top
#define AUTOSAVES_TITLEH	36	// the title's room (its big letters at AUTOSAVES_TITLESCALE, and a gap below)
#define AUTOSAVES_TITLESCALE	1.25f
#define AUTOSAVES_ROWH	32	// a row's height (two lines; the laser's target): 4 scrollbar steps (M_List_*'s 8)
#define AUTOSAVES_MAXRIGHT	472	// the rows' right (menu x) at most, the scrollbar there, the filter panel right of it

static struct
{
	qboolean	death;			// the death menu
	qboolean	dismissed;		// closed while dead: not opened again until the player lives
	qboolean	respawning;		// held back for this death: a respawn under way (logged once)
	double		deadsince;		// sv.time the player was first seen dead (0: alive)
	int			count;			// autosaves listed
	int			cursor;			// the row (the death menu's actions first)
	int			first;			// the first row drawn (scrolled)
	int			*shown;			// the autosaves listed (VEC): those the filter panel's text matches (menufilter3)
	int			filterversion;	// the text they are for (VR_ListFilterVersion; -1: listed again)
	qboolean	scrollgrab;		// the scrollbar dragged
	double protectUntil;
	qboolean released, prompted;
	int deaths, elapsed, kills, monsters, secrets, totalSecrets, difficulty;
	char level[MAX_QPATH], cause[96];
} autosavesmenu;

static qboolean M_DeathAcceptDown (void)
{
	return Key_Seat ()->down[K_MOUSE1] || Key_Seat ()->down[K_ENTER] ||
		Key_Seat ()->down[K_KP_ENTER] || Key_Seat ()->down[K_ABUTTON];
}

// Gate the whole overlay, including quickload, before any toolbar can take the opening click.
static qboolean M_DeathGuard (int key)
{
	if (m_state != m_autosaves || !autosavesmenu.death ||
		(key != K_MOUSE1 && key != K_ENTER && key != K_KP_ENTER && key != K_ABUTTON))
		return false;
	return !autosavesmenu.released || realtime < autosavesmenu.protectUntil;
}

// Load Autosave has the filter panel; the death menu not (its rows few and urgent). (vr_menu_listfilter.inc)
int M_Autosaves_Filterable (void)
{
	return m_state == m_autosaves && !autosavesmenu.death;
}

static void M_Autosaves_KeepVisible (void);

// The autosaves listed again when the panel's text changed (or the list was read again): those it matches, the best
// selected as you type.
static void M_Autosaves_Filter (void)
{
	char line1[96], line2[96];
	int i, best, version = autosavesmenu.death ? 0 : VR_ListFilterVersion (VR_LISTFILTER_AUTOSAVES);

	if (version == autosavesmenu.filterversion)
		return;
	best = autosavesmenu.filterversion != -1; // (the text changed: its best match selected)
	autosavesmenu.filterversion = version;
	VEC_CLEAR (autosavesmenu.shown);
	VR_ListFilterBegin (VR_LISTFILTER_AUTOSAVES);
	for (i = 0; i < autosavesmenu.count; i++)
	{
		VR_AutosaveDescribe (i, line1, sizeof (line1), line2, sizeof (line2));
		if (autosavesmenu.death || VR_ListFilterAdd (VR_LISTFILTER_AUTOSAVES, i, line1, line2))
			VEC_PUSH (autosavesmenu.shown, i);
	}
	// (the cursor on a row still listed: fewer matched, none, gemrev2 2.4)
	autosavesmenu.cursor = CLAMP (0, autosavesmenu.cursor, (autosavesmenu.death ? 3 : 1) + (int) VEC_SIZE (autosavesmenu.shown) - 1);
	if (!best)
		return;
	best = VR_ListFilterBest (VR_LISTFILTER_AUTOSAVES);
	for (i = 0; i < (int) VEC_SIZE (autosavesmenu.shown); i++)
		if (autosavesmenu.shown[i] == best)
			autosavesmenu.cursor = i + (autosavesmenu.death ? 3 : 1); // (after the actions: M_Autosaves_Actions)
	M_Autosaves_KeepVisible ();
}

// The rows above the autosaves: the death menu's Respawn and Restart, then which games' autosaves are listed (this
// game's or every game's: vr_autosave_list_all; selecting it switches).
static int M_Autosaves_Actions (void)
{
	return autosavesmenu.death ? 3 : 1;
}

static int M_Autosaves_ScopeRow (void)
{
	return M_Autosaves_Actions () - 1;
}

static int M_Autosaves_Rows (void)
{
	M_Autosaves_Filter ();
	return M_Autosaves_Actions () + (int) VEC_SIZE (autosavesmenu.shown);
}

// Row `row`'s autosave (VR_AutosaveDescribe's index), -1 for an action's.
static int M_Autosaves_Index (int row)
{
	row -= M_Autosaves_Actions ();
	return row >= 0 && row < (int) VEC_SIZE (autosavesmenu.shown) ? autosavesmenu.shown[row] : -1;
}

// The canvas's top and bottom as shown (the VR panel's canvas reaches far above and below Quake's 320 x 200; a flat
// screen's at least that).
static void M_Autosaves_Bounds (float *top, float *bottom)
{
	drawtransform_t transform;
	float left, right;

	Draw_GetCanvasTransform (CANVAS_MENU, &transform);
	Draw_GetTransformBounds (&transform, &left, top, &right, bottom);
	*top = CLAMP (-400.f, *top, 0.f);
	*bottom = CLAMP (200.f, *bottom, 600.f);
}

// The title's y (near the canvas's top) and the first row's (below it).
static int M_Autosaves_TitleY (void)
{
	float top, bottom;

	M_Autosaves_Bounds (&top, &bottom);
	return (int) top + AUTOSAVES_PAD + (autosavesmenu.death && bottom-top>280.f ? 28 : 0);
}

static int M_Autosaves_Top (void)
{
	return M_Autosaves_TitleY () + AUTOSAVES_TITLEH + (autosavesmenu.death ? 54 : 0);
}

// How many rows the canvas has room for, below the title (the scrollbar beside them says there are more).
static int M_Autosaves_Visible (void)
{
	float top, bottom;

	M_Autosaves_Bounds (&top, &bottom);
	return q_max (autosavesmenu.death ? 2 : 3, (int) (bottom - 8 - M_Autosaves_Top ()) / AUTOSAVES_ROWH);
}

// The rows' right (menu x): the scrollbar's column, inside the centre area (listpanelpos: the filter panel stands in
// the right column, out of it).
static int M_Autosaves_Right (void)
{
	return q_max (264, q_min (AUTOSAVES_MAXRIGHT, VR_MenuContentRight ()));
}

// The scrollbar's list (M_List_*: 8 units a step, a row 4 of them).
static void M_Autosaves_ScrollList (menulist_t *list)
{
	memset (list, 0, sizeof (*list));
	list->numitems = M_Autosaves_Rows () * (AUTOSAVES_ROWH / 8);
	list->viewsize = M_Autosaves_Visible () * (AUTOSAVES_ROWH / 8);
	list->scroll = autosavesmenu.first * (AUTOSAVES_ROWH / 8);
}

// The first row shown kept in range (a scroll, a shorter list).
static void M_Autosaves_ClampFirst (void)
{
	autosavesmenu.first = CLAMP (0, autosavesmenu.first, q_max (0, M_Autosaves_Rows () - M_Autosaves_Visible ()));
}

// The scrollbar's thumb put at menu y `y` (a press on it, a drag).
static void M_Autosaves_UseScrollbar (int y)
{
	menulist_t list;

	M_Autosaves_ScrollList (&list);
	if (!M_List_UseScrollbar (&list, y - M_Autosaves_Top ()))
		return;
	autosavesmenu.first = (list.scroll + AUTOSAVES_ROWH / 16) / (AUTOSAVES_ROWH / 8);
	M_Autosaves_ClampFirst ();
}

static void M_Autosaves_KeepVisible (void)
{
	int visible = M_Autosaves_Visible ();

	if (autosavesmenu.cursor < autosavesmenu.first)
		autosavesmenu.first = autosavesmenu.cursor;
	if (autosavesmenu.cursor >= autosavesmenu.first + visible)
		autosavesmenu.first = autosavesmenu.cursor - visible + 1;
	M_Autosaves_ClampFirst ();
}

static void M_Menu_Autosaves_Open (qboolean death)
{
	IN_DeactivateForMenu ();
	key_dest = key_menu;
	m_state = m_autosaves;
	m_entersound = true;
	autosavesmenu.death = death;
	autosavesmenu.protectUntil = realtime + 0.35;
	autosavesmenu.released = false;
	autosavesmenu.count = VR_AutosaveListRefresh ();
	autosavesmenu.filterversion = -1; // (listed again: M_Autosaves_Filter)
	autosavesmenu.scrollgrab = false;
	autosavesmenu.cursor = !death && M_Autosaves_Rows () > M_Autosaves_Actions () ? M_Autosaves_Actions () : 0; // (the newest autosave; Respawn)
	autosavesmenu.first = 0;
	Con_DPrintf ("%s: %d autosaves (title at y %d, rows from y %d, %d apart)\n", death ? "Death menu" : "Load Autosave",
		autosavesmenu.count, M_Autosaves_TitleY (), M_Autosaves_Top (), AUTOSAVES_ROWH);
}

void M_Menu_Autosaves_f (void)
{
	M_Menu_Autosaves_Open (Cmd_Argc () > 1 && !q_strcasecmp (Cmd_Argv (1), "death"));
}

static void M_Autosaves_Close (void)
{
	IN_Activate ();
	key_dest = key_game;
	m_state = m_none;
}

// A line cut to the canvas's right edge from x.
static int M_DeathLeft (void)
{
	return M_Autosaves_Right () >= 410 ? -80 : 10;
}

static void M_Autosaves_Print (int x, int y, qboolean white, const char *text)
{
	drawtransform_t transform;
	float left, top, right, bottom;
	char line[128];
	int chars;

	Draw_GetCanvasTransform (CANVAS_MENU, &transform);
	Draw_GetTransformBounds (&transform, &left, &top, &right, &bottom);
	chars = CLAMP (8, ((autosavesmenu.death ? 320-M_DeathLeft() : M_Autosaves_Right ()) - 10 - x) / 8, (int) sizeof (line) - 1); // (short of the scrollbar)
	q_strlcpy (line, text, sizeof (line));
	if ((int) strlen (line) > chars)
		line[chars] = 0;
	if (white)
		M_PrintWhite (x, y, line);
	else
		M_Print (x, y, line);
}

static void M_DeathSummary (int y)
{
	const char *skills[] = {"Easy", "Normal", "Hard", "Nightmare"};
	const char *labels[] = {"Time", "Kills", "Secrets", "Deaths", "Skill"};
	char values[5][24];
	int i;
	const char *cause = autosavesmenu.cause[0] ? autosavesmenu.cause : "You fell in battle";
	int cell = (160 - M_DeathLeft ()) * 2 / 5;
	int x0 = 160 - cell*5/2;
	int font = cell > 60 ? 8 : 6;
	int size = (int)strlen(cause)*8 > cell*5 ? 6 : 8;
	M_PrintWhiteEx (160 - size * (int)strlen (cause) / 2, y, size, cause);
	q_snprintf (values[0], sizeof(values[0]), "%d:%02d", autosavesmenu.elapsed / 60, autosavesmenu.elapsed % 60);
	q_snprintf (values[1], sizeof(values[1]), "%d/%d", autosavesmenu.kills, autosavesmenu.monsters);
	q_snprintf (values[2], sizeof(values[2]), "%d/%d", autosavesmenu.secrets, autosavesmenu.totalSecrets);
	q_snprintf (values[3], sizeof(values[3]), "%d", autosavesmenu.deaths);
	q_strlcpy (values[4], skills[autosavesmenu.difficulty], sizeof(values[4]));
	Draw_Fill (x0, y+13, cell*5, 35, 0, .66f);
	Draw_Fill (x0, y+13, cell*5, 1, 106, .9f);
	Draw_Fill (x0, y+47, cell*5, 1, 106, .9f);
	for (i=0;i<5;i++)
	{
		int x = x0+cell/2+cell*i;
		if (i) Draw_Fill (x0+i*cell, y+18, 1, 25, 106, .5f);
		M_PrintEx (x - font*(int)strlen(labels[i])/2, y+19, font, labels[i]);
		M_PrintWhiteEx (x - font*(int)strlen(values[i])/2, y+33, font, values[i]);
	}
}

void M_Autosaves_Draw (void)
{
	const char *title = autosavesmenu.death ? "You Died" : "Load Autosave";
	char line1[96], line2[96], scope[64];
	const int left = autosavesmenu.death ? M_DeathLeft () : 10;
	const int textX = left + (autosavesmenu.death ? 20 : 14);
	int i, row, y, visible = M_Autosaves_Visible (), titley = M_Autosaves_TitleY (), rowstop = M_Autosaves_Top ();

	if (VR_BigFont_CanDraw (title))
		VR_BigFont_DrawScaled ((int) (160.f - VR_BigFont_WidthScaled (AUTOSAVES_TITLESCALE, title) * 0.5f), titley,
			AUTOSAVES_TITLESCALE, title);
	else // (the big letters lack the capital Y and I: twice the menu's letters)
		M_PrintWhiteEx (160 - 8 * (int) strlen (title), titley + 4, 16, title);

	M_Autosaves_ClampFirst ();
	if (autosavesmenu.death)
	{
		if (!M_DeathAcceptDown ()) autosavesmenu.released = true;
		M_DeathSummary (titley + AUTOSAVES_TITLEH);
	}
	if (!Key_Seat ()->down[K_MOUSE1])
		autosavesmenu.scrollgrab = false;
	for (i = 0; i < visible; i++)
	{
		row = autosavesmenu.first + i;
		if (row >= M_Autosaves_Rows ())
			break;
		y = rowstop + i * AUTOSAVES_ROWH + 5; // (two lines 9 apart in the row's middle, a gap above and below)
		if (autosavesmenu.death)
		{
			const int width = 2 * (160 - left);
			const qboolean selected = row == autosavesmenu.cursor;
			Draw_Fill (left, y-2, width, 26, selected ? 68 : 0, selected ? .58f : .45f);
			Draw_Fill (left, y-2, 2, 26, selected ? 79 : 106, .9f);
			if (selected) M_PrintWhite (left+6, y+7, ">");
		}
		if (row == M_Autosaves_ScopeRow ())
		{
			VR_AutosaveListScope (scope, sizeof (scope));
			q_snprintf (line1, sizeof (line1), "Showing: %s", scope);
			if (Cvar_VariableValue ("vr_autosave_list_all"))
				q_strlcpy (line2, "Select: only the game you are playing", sizeof (line2));
			else if (VR_AutosaveListHidden ())
				q_snprintf (line2, sizeof (line2), "Select: all games (%d more)", VR_AutosaveListHidden ());
			else
				q_strlcpy (line2, "Select: all games", sizeof (line2));
			M_Autosaves_Print (textX, y + 1, true, line1);
			M_Autosaves_Print (textX, y + 10, false, line2);
		}
		else if (row < M_Autosaves_Actions ())
		{
			M_Autosaves_Print (textX, y + 1, true, row == 0 ? "Respawn" : "Restart Level");
			M_Autosaves_Print (textX, y + 11, false, row ? "Start over without loading a save" :
				VR_HostHasSave () && sv_autoload.value >= 2.f ? "Return to your last save" : "Return to the level or checkpoint");
		}
		else
		{
			VR_AutosaveDescribe (M_Autosaves_Index (row), line1, sizeof (line1), line2, sizeof (line2));
			M_Autosaves_Print (textX, y + 1, true, line1);
			M_Autosaves_Print (textX, y + 10, false, line2);
		}
		if (!autosavesmenu.death && row == autosavesmenu.cursor)
			M_DrawArrowCursor (12, y + 6);
	}
	if (!autosavesmenu.count)
		M_Autosaves_Print (textX, rowstop + M_Autosaves_Actions () * AUTOSAVES_ROWH + 11, false, VR_AutosaveListHidden () ? "No autosaves of this game yet." : "No autosaves yet.");
	else if (M_Autosaves_Rows () == M_Autosaves_Actions ())
		M_Autosaves_Print (textX, rowstop + M_Autosaves_Actions () * AUTOSAVES_ROWH + 11, false, "No autosave matches the filter.");
	// The scrollbar right of the rows (no "more below...": menufilter3), the filter panel right of it.
	{
		menulist_t list;
		int right = M_Autosaves_Right ();

		M_Autosaves_ScrollList (&list);
		if (M_List_GetOverflow (&list) > 0)
		{
			if (autosavesmenu.scrollgrab)
				VR_MenuScrollbarState (2, rowstop, rowstop + list.viewsize * 8);
			M_List_DrawScrollbar (&list, right - 4, rowstop);
		}
		if (!autosavesmenu.death)
			VR_ListFilterDraw (VR_LISTFILTER_AUTOSAVES, (float) (right + 4)); // (as every screen's: filterPanelPlace)
	}
}

// The autosaves listed (those the filter panel's text matches) and the one selected, -1 for none (vr_menu_listfilter_test).
int M_Autosaves_ShownCount (void)
{
	return M_Autosaves_Rows () - M_Autosaves_Actions ();
}

int M_Autosaves_CursorIndex (void)
{
	return M_Autosaves_Index (autosavesmenu.cursor);
}

int M_Autosaves_CursorRow (void)
{
	M_Autosaves_Filter (); // (as the menu would list them now)
	return autosavesmenu.cursor;
}

int M_Autosaves_RowCount (void)
{
	return M_Autosaves_Rows ();
}

// A letter typed: into the filter panel's box.
void M_Autosaves_Char (int key)
{
	if (!autosavesmenu.death)
		VR_ListFilterChar (VR_LISTFILTER_AUTOSAVES, key);
}

textmode_t M_Autosaves_TextEntry (void)
{
	return autosavesmenu.death || autosavesmenu.scrollgrab ? TEXTMODE_OFF : TEXTMODE_NOPOPUP;
}

void M_Autosaves_Key (int key)
{
	int rows = M_Autosaves_Rows (), i, taken;

	// The filter panel's keys first (a click on it, X, its text's Backspace and Escape; a match picked there selected),
	// then a press on the scrollbar (menufilter3).
	taken = autosavesmenu.death ? VR_LISTFILTER_NOTTAKEN : VR_ListFilterKey (VR_LISTFILTER_AUTOSAVES, key);
	if (taken != VR_LISTFILTER_NOTTAKEN)
	{
		rows = M_Autosaves_Rows ();
		for (i = 0; taken >= 0 && i < rows; i++)
			if (M_Autosaves_Index (i) == taken)
				autosavesmenu.cursor = i;
		autosavesmenu.cursor = CLAMP (0, autosavesmenu.cursor, q_max (0, rows - 1));
		M_Autosaves_KeepVisible ();
		return;
	}
	if (key == K_MOUSE1 && autosavesmenu.death && m_mousex < M_Autosaves_Right () - 12)
	{
		const int row = (int)floor((m_mousey - M_Autosaves_Top()) / AUTOSAVES_ROWH);
		if (m_mousex<M_DeathLeft() || m_mousex>=320-M_DeathLeft() || row<0 || row>=M_Autosaves_Visible() || row+autosavesmenu.first>=rows) return;
		autosavesmenu.cursor = row + autosavesmenu.first;
	}
	if (key == K_MOUSE1 && autosavesmenu.death && m_mousex >= M_Autosaves_Right () - 12 &&
		(m_mousex>=M_Autosaves_Right()+2 || rows<=M_Autosaves_Visible() || m_mousey<M_Autosaves_Top())) return;
	if (key == K_MOUSE1 && m_mousex >= M_Autosaves_Right () - 12 && m_mousex < M_Autosaves_Right () + 2 &&
		m_mousey >= M_Autosaves_Top () && rows > M_Autosaves_Visible ())
	{
		autosavesmenu.scrollgrab = true;
		M_Autosaves_UseScrollbar (m_mousey);
		return;
	}
	if (autosavesmenu.scrollgrab)
	{
		if (key == K_ESCAPE || key == K_BBUTTON || key == K_MOUSE4 || key == K_MOUSE2)
			autosavesmenu.scrollgrab = false;
		return;
	}

	switch (key)
	{
	case K_ESCAPE:
	case K_BBUTTON:
	case K_MOUSE4:
	case K_MOUSE2:
		if (autosavesmenu.death) // back to the dead player: a press opens it again (M_CheckDeathMenu)
		{
			autosavesmenu.dismissed = true;
			M_Autosaves_Close ();
		}
		else
			M_Menu_Main_f ();
		break;

	case K_ENTER:
	case K_KP_ENTER:
	case K_ABUTTON:
	case K_MOUSE1:
		if (autosavesmenu.cursor >= rows)
			break;
		M_ThrottledSound ("misc/menu2.wav");
		if (autosavesmenu.cursor == M_Autosaves_ScopeRow ()) // this game's autosaves or every game's: the list again
		{
			autosavesmenu.count = VR_AutosaveListToggleAll ();
			autosavesmenu.filterversion = -1; // (listed again)
			break;
		}
		M_Autosaves_Close ();
		// (Respawn: QC's respawn, as a press did: a checkpoint's, else the restart; a progs without it, the restart)
		if (autosavesmenu.cursor == 0 && autosavesmenu.death && autosavesmenu.deadsince && VR_DeathMenu ()->respawn ())
			Con_DPrintf ("Death menu: Respawn\n");
		else if (autosavesmenu.cursor < M_Autosaves_Actions ())
			Cbuf_InsertText (autosavesmenu.cursor == 0 ? "restart\n" : "restart fresh\n"); // (next, before any command queued)
		else
			VR_AutosaveLoad (M_Autosaves_Index (autosavesmenu.cursor));
		break;

	case K_UPARROW:
	case K_LEFTARROW:
	case K_MWHEELUP:
		if (rows <= 0)
			break;
		M_ThrottledSound ("misc/menu1.wav");
		autosavesmenu.cursor = (autosavesmenu.cursor - 1 + rows) % rows;
		M_Autosaves_KeepVisible ();
		break;

	case K_DOWNARROW:
	case K_RIGHTARROW:
	case K_MWHEELDOWN:
		if (rows <= 0)
			break;
		M_ThrottledSound ("misc/menu1.wav");
		autosavesmenu.cursor = (autosavesmenu.cursor + 1) % rows;
		M_Autosaves_KeepVisible ();
		break;
	}
}

void M_Autosaves_Mousemove (float cx, float cy)
{
	int prev = autosavesmenu.cursor;
	int row = (int) floor ((cy - M_Autosaves_Top ()) / AUTOSAVES_ROWH);

	if (autosavesmenu.scrollgrab) // (the scrollbar dragged: menufilter3)
	{
		if (!Key_Seat ()->down[K_MOUSE1])
			autosavesmenu.scrollgrab = false;
		else
			M_Autosaves_UseScrollbar ((int) cy);
		return;
	}
	if (autosavesmenu.death && (cx<M_DeathLeft() || cx>=320-M_DeathLeft())) return;
	if (!autosavesmenu.death && VR_ListFilterMouse (VR_LISTFILTER_AUTOSAVES, cx, cy)) // (over the filter panel)
		return;
	if (row < 0 || row >= M_Autosaves_Visible () || autosavesmenu.first + row >= M_Autosaves_Rows ())
		return;
	autosavesmenu.cursor = autosavesmenu.first + row;
	if (autosavesmenu.cursor != prev)
		M_MouseSound ("misc/menu1.wav");
}

// Single-player only. Fire requests the menu, Automatic may also open it on a timer.
void M_CheckDeathMenu (void)
{
	vr_death_state_t state;
	qboolean asked;

	// (On every map, Quake VR's own too: they had none, and a press respawned there: author's notes 2026-10-20, 2026-10-22,
	// on vrfiringrange and vrragtriggers. A map with checkpoints respawns at its latest: QC's respawn.)
	if (cls.signon != SIGNONS || !VR_DeathMenu ()->state (CL_SeatIndex (), &state))
		return;
	const client_state_t *view = &CL_SeatNetOf (CL_SeatIndex ())->cstate;
	if (strcmp (autosavesmenu.level, view->mapname))
	{
		q_strlcpy (autosavesmenu.level, view->mapname, sizeof(autosavesmenu.level));
		autosavesmenu.deaths = 0;
		autosavesmenu.deadsince = 0;
	}
	if (state.alive || cl.intermission)
	{
		// (alive again another way: its death menu closed; one opened alive, Debug's, stays)
		if (autosavesmenu.deadsince && m_state == m_autosaves && autosavesmenu.death && key_dest == key_menu)
			M_Autosaves_Close ();
		if (autosavesmenu.deadsince)
			VR_DeathMenu ()->hold (0);
		autosavesmenu.deadsince = 0.;
		autosavesmenu.dismissed = false;
		autosavesmenu.respawning = false;
		return;
	}
	if (!autosavesmenu.deadsince)
	{
		autosavesmenu.deadsince = q_max (state.mapTime, 0.001);
		autosavesmenu.prompted = false;
		autosavesmenu.deaths++;
		autosavesmenu.elapsed = (int)state.mapTime;
		autosavesmenu.kills = view->stats[STAT_MONSTERS];
		autosavesmenu.monsters = view->stats[STAT_TOTALMONSTERS];
		autosavesmenu.secrets = view->stats[STAT_SECRETS];
		autosavesmenu.totalSecrets = view->stats[STAT_TOTALSECRETS];
		autosavesmenu.difficulty = CLAMP(0,(int)Cvar_VariableValue("skill"),3);
		q_strlcpy(autosavesmenu.cause,state.cause,sizeof(autosavesmenu.cause));
		autosavesmenu.cause[strcspn(autosavesmenu.cause,"\r\n")]=0;
		if (strlen(autosavesmenu.cause)>52) q_strlcpy(autosavesmenu.cause+49,"...",4);
		Con_DPrintf ("Death menu: the player died (key_dest %d, menu %d)\n", (int) key_dest, (int) m_state);
	}
	// The menu holds the respawn: a press only opens it (QC's PlayerDeathThink: vr_death_menu_asked), and only its
	// choices respawn (author's note 2026-10-22). Off, or a load under way: a press respawns as in Quake.
	// (Ironman: none either: no saves to load, and a press restarts the level: QC's respawn, vr_run_ironman.qc.)
	if (!Cvar_VariableValue ("vr_death_menu") || state.autoloading || VR_RunIronman ())
	{
		VR_DeathMenu ()->hold (0);
		return;
	}
	asked = VR_DeathMenu ()->hold (1) != 0;
	if (asked)
	{
		autosavesmenu.dismissed = false; // (closed with Back: a press opens it again)
		Con_DPrintf ("Death menu: a press asked for it\n");
	}
	if (autosavesmenu.dismissed)
		return;
	if (!asked && Cvar_VariableValue ("vr_death_menu") >= 2)
	{
		if (!autosavesmenu.prompted && key_dest == key_game && state.mapTime - autosavesmenu.deadsince >= 1.5)
		{
			SCR_CenterPrint ("Press Fire for death options");
			autosavesmenu.prompted = true;
		}
		return;
	}
	if (!asked && state.mapTime - autosavesmenu.deadsince < Cvar_VariableValue ("vr_death_menu_delay"))
		return;
	// (In the game, whatever m_state says: a map or a load started from a menu leaves key_dest key_game and m_state the
	// menu it came from, and the death menu never opened in play, only in tests started by a script: author's note
	// 2026-10-20. Not once a press asked for a respawn, QC's respawn: its restart, or the load it makes, under way.)
	if (key_dest != key_game)
		return;
	if (VR_DeathMenu ()->restartQueued () || VR_LoadingWaiting ())
	{
		if (!autosavesmenu.respawning)
			Con_DPrintf ("Death menu: not opened: a respawn is under way\n");
		autosavesmenu.respawning = true;
		return;
	}
	Con_DPrintf ("Death menu: opening (menu %d before)\n", (int) m_state);
	M_Menu_Autosaves_Open (true);
	VR_MenuPanelInFront ();
}

