// QVR: the confirmation dialog (M_Confirm), in place of SCR_ModalMessage's.
// Moved as it was out of menu.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/* CONFIRMATION DIALOG */ // QVR

// QVR: a question over the menu it came from (VR Calibration, the tutorial, the hub, a new game, Reset to Defaults,
// Quit in the headset), with a button for each answer: the action's (left) and Cancel (right), pointed at with the laser
// and the trigger in the headset, clicked with the mouse on a flat screen; or the keys: y, n; Escape, B (no); the
// arrows choose the button Enter or A answers with (the action's at first). In place of SCR_ModalMessage's loop, whose
// frames had no host frame (the game stood still under it: NOTES.md vrstart_2026-10-09_18-21-02): the game goes on.
typedef void (*m_confirm_action_t) (void);

static struct
{
	enum m_state_e		prevstate;		// the menu under it (m_none: opened in game: back to the game)
	char				text[320];
	char				label[2][24];	// the buttons': 0 the action's, 1 Cancel
	m_confirm_action_t	action;			// for the action's button
	double				deadline;		// realtime it answers Cancel by itself (0: never)
	int					cursor;			// the button Enter takes
} confirmdlg;

#define CONFIRM_YES	0
#define CONFIRM_NO	1

// QVR: where the dialog shown (M_Confirm's, the flat screen's Quit message) last drew its box, in the 2D pass's pixels
// (Draw_CanvasToPixels: the window's, or the headset's canvas): menu_vr pos prints it (tests: centred on the menu, its scale).
static struct
{
	float				x0, y0, x1, y1;	// the box's corners
	float				unit;			// pixels per menu unit across
	enum m_state_e		state;			// the dialog's (m_confirm, m_quit)
} m_dialogbox;

static void M_NoteDialogBox (int x, int y, int cols, int lines)
{
	float ux, uy;
	Draw_CanvasToPixels ((float) x, (float) y, &m_dialogbox.x0, &m_dialogbox.y0);
	Draw_CanvasToPixels ((float) (x + cols * 8 + 16), (float) (y + lines * 8 + 16), &m_dialogbox.x1, &m_dialogbox.y1);
	Draw_CanvasToPixels ((float) (x + 1), (float) y, &ux, &uy);
	m_dialogbox.unit = ux - m_dialogbox.x0;
	m_dialogbox.state = m_state;
}

qboolean M_DialogBox (float *x0, float *y0, float *x1, float *y1, float *unit)
{
	if (key_dest != key_menu || (m_state != m_confirm && m_state != m_quit) || m_dialogbox.state != m_state)
		return false;
	*x0 = m_dialogbox.x0;
	*y0 = m_dialogbox.y0;
	*x1 = m_dialogbox.x1;
	*y1 = m_dialogbox.y1;
	*unit = m_dialogbox.unit;
	return true;
}

typedef struct
{
	int x, y, cols, lines;	// the box (M_DrawTextBox's)
	int textlines;
	int rowy;				// the buttons' row
	int bx[2], bw, bcols;	// the buttons' left edges, width, and characters inside
} confirmlayout_t;

void M_Confirm (const char *text, const char *yes, const char *no, float timeout, m_confirm_action_t action)
{
	if (m_state == m_confirm)
		return;
	confirmdlg.prevstate = key_dest == key_menu ? m_state : m_none;
	q_strlcpy (confirmdlg.text, text, sizeof (confirmdlg.text));
	q_strlcpy (confirmdlg.label[CONFIRM_YES], yes, sizeof (confirmdlg.label[CONFIRM_YES]));
	q_strlcpy (confirmdlg.label[CONFIRM_NO], no, sizeof (confirmdlg.label[CONFIRM_NO]));
	confirmdlg.action = action;
	confirmdlg.deadline = timeout > 0.f ? realtime + timeout : 0.0;
	confirmdlg.cursor = CONFIRM_YES;
	if (key_dest != key_menu)
		IN_DeactivateForMenu ();
	key_dest = key_menu;
	m_state = m_confirm;
	m_entersound = true;
}

int M_Confirm_PrevState (void)
{
	return confirmdlg.prevstate;
}

// The text's lines and widest line, the box round them and a row for the buttons (a row free above and below it), in
// Quake's 320 x 200 middle.
static void M_Confirm_Layout (confirmlayout_t *l)
{
	const char *s;
	int len = 0, cols = 0, inner, i;

	l->textlines = 0;
	for (s = confirmdlg.text; ; s++)
	{
		if (*s == '\n' || !*s)
		{
			cols = q_max (cols, len);
			if (len > 0 || *s)
				l->textlines++;
			len = 0;
			if (!*s)
				break;
		}
		else
			len++;
	}
	l->bcols = 0;
	for (i = 0; i < 2; i++)
		l->bcols = q_max (l->bcols, (int) strlen (confirmdlg.label[i]) + 2);
	l->bcols = (l->bcols + 1) & ~1; // (M_DrawTextBox's width: even)
	l->bw = l->bcols * 8 + 16;
	inner = q_max (cols * 8, 2 * l->bw + 16);
	l->cols = ((inner + 15) / 16) * 2;
	l->lines = l->textlines + 3;
	l->x = 160 - (l->cols * 8 + 16) / 2;
	l->y = 100 - (l->lines * 8 + 16) / 2;
	l->rowy = l->y + 8 + (l->textlines + 1) * 8;
	l->bx[CONFIRM_YES] = 160 - 8 - l->bw;
	l->bx[CONFIRM_NO] = 160 + 8;
}

// The button at a spot of the menu (x, y), or -1.
static int M_Confirm_ButtonAt (float x, float y)
{
	confirmlayout_t l;
	int i;

	M_Confirm_Layout (&l);
	if (y < l.rowy - 6 || y >= l.rowy + 14)
		return -1;
	for (i = 0; i < 2; i++)
		if (x >= l.bx[i] && x < l.bx[i] + l.bw)
			return i;
	return -1;
}

// A button's middle (menu x, y), while the dialog is up: vr_mock_laser yes|no and vr_mock_mouse (tests).
qboolean M_Confirm_ButtonSpot (int which, float *x, float *y)
{
	confirmlayout_t l;

	if (key_dest != key_menu || m_state != m_confirm || which < 0 || which > 1)
		return false;
	M_Confirm_Layout (&l);
	*x = l.bx[which] + l.bw * 0.5f;
	*y = l.rowy + 4.f;
	return true;
}

static void M_Confirm_Answer (int button)
{
	m_confirm_action_t action = confirmdlg.action;

	m_state = confirmdlg.prevstate;
	m_entersound = true;
	if (m_state == m_none) // opened in game: back to it
	{
		IN_Activate ();
		key_dest = key_game;
	}
	if (button == CONFIRM_YES && action)
		action ();
}

static void M_Confirm_Draw (void)
{
	confirmlayout_t l;
	const char *s;
	int i, len, answer;

	answer = VR_TestModalAnswer (); // vr_test_modal_answer (tests)
	if (answer >= 0)
	{
		M_Confirm_Answer (answer ? CONFIRM_YES : CONFIRM_NO);
		return;
	}
	if (confirmdlg.deadline && realtime > confirmdlg.deadline)
	{
		M_Confirm_Answer (CONFIRM_NO);
		return;
	}

	if (confirmdlg.prevstate != m_none) // the menu under it, faded
	{
		m_state = confirmdlg.prevstate;
		m_recursiveDraw = true;
		M_Draw ();
		m_state = m_confirm;
		Draw_FadeScreen (1.f);
	}

	GL_SetCanvas (CANVAS_MENU);
	M_Confirm_Layout (&l);
	M_DrawTextBox (l.x, l.y, l.cols, l.lines);
	M_NoteDialogBox (l.x, l.y, l.cols, l.lines);
	for (s = confirmdlg.text, i = 0; i < l.textlines; i++)
	{
		char line[48];
		for (len = 0; s[len] && s[len] != '\n'; len++)
			;
		q_strlcpy (line, s, q_min (len + 1, (int) sizeof (line)));
		M_PrintWhite (160 - (int) strlen (line) * 4, l.y + 8 + i * 8, line);
		s += len;
		if (*s)
			s++;
	}
	for (i = 0; i < 2; i++)
	{
		const char *label = confirmdlg.label[i];
		const int selected = i == confirmdlg.cursor;
		const int tx = l.bx[i] + (l.bw - (int) strlen (label) * 8) / 2;
		if (!VR_MenuDrawButton (l.bx[i], l.bx[i] + l.bw, l.rowy, selected))
		{
			M_DrawTextBox (l.bx[i], l.rowy - 8, l.bcols, 1);
			if (selected)
				M_DrawCharacter (tx - 10, l.rowy, 12 + ((int)(realtime * 4) & 1));
		}
		if (selected)
			M_PrintWhite (tx, l.rowy, label);
		else
			M_Print (tx, l.rowy, label);
	}
}

static void M_Confirm_Key (int key)
{
	int button;

	switch (key)
	{
	case K_ESCAPE:
	case K_BBUTTON:
	case K_MOUSE2:
	case K_MOUSE4:
		M_Confirm_Answer (CONFIRM_NO);
		break;

	case K_LEFTARROW:
	case K_RIGHTARROW:
	case K_UPARROW:
	case K_DOWNARROW:
	case K_TAB:
		M_ThrottledSound ("misc/menu1.wav");
		confirmdlg.cursor ^= 1;
		break;

	case K_ENTER:
	case K_KP_ENTER:
	case K_ABUTTON:
		M_Confirm_Answer (confirmdlg.cursor);
		break;

	case K_MOUSE1: // the mouse, or the laser's trigger (it moved the mouse there first): on a button only
		button = M_Confirm_ButtonAt (m_mousex, m_mousey);
		if (button >= 0)
			M_Confirm_Answer (button);
		break;

	default:
		break;
	}
}

static void M_Confirm_Char (int key)
{
	if (key == 'y' || key == 'Y')
		M_Confirm_Answer (CONFIRM_YES);
	else if (key == 'n' || key == 'N')
		M_Confirm_Answer (CONFIRM_NO);
}

static void M_Confirm_Mousemove (float x, float y)
{
	int button = M_Confirm_ButtonAt (x, y);

	if (button >= 0 && button != confirmdlg.cursor)
	{
		confirmdlg.cursor = button;
		M_MouseSound ("misc/menu1.wav");
	}
}
