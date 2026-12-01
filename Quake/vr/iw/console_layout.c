// QVR: consolemod: where the log, the prompt and the bar go (Con_UpdateLayout), the headset's pointer.
// Moved as it was out of console.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
Con_UpdateLayout -- QVR (consolemod): where the log, the prompt and the bar go for con_vislines
================
*/
static void Con_UpdateLayout (void)
{
	conlayout_t *l = &con_layout;
	int spacing = CLAMP (0, (int) con_linespacing.value, CON_MAX_SPACING);

	l->pitch = 8 + spacing;
	l->textofs = (spacing + 1) / 2;
	l->top = vid.conheight - con_vislines;
	l->bartop = vid.conheight - CON_BAR_HEIGHT;
	l->prompttop = l->bartop - 3 - (8 + CON_PROMPT_PAD * 2);
	l->inputy = l->prompttop + CON_PROMPT_PAD;
	l->logbottom = l->prompttop - CON_LOG_GAP;
	l->rows = q_max (0, (l->logbottom - l->top + l->pitch - 1) / l->pitch);
}

// The text's y of the log's row k (0: the newest shown, at the bottom).
static int Con_RowY (int k)
{
	return con_layout.logbottom - (k + 1) * con_layout.pitch + con_layout.textofs;
}

// The furthest back the log scrolls: its oldest line in the top row.
static int Con_MaxBackscroll (void)
{
	return q_max (0, con_used - q_max (con_layout.rows, 1));
}

// QVR (vrkeyboard): a headset's laser on the console's panel stands in for the desktop mouse (Con_VRPointer, from
// vr/vr_menuui.cpp): its window position while on, else SDL's mouse.
static qboolean	con_vrpointer;					// QVR: seat-shared: the one console's, the headset's laser
static int		con_vrpointerx;					// QVR: seat-shared: as con_vrpointer
static int		con_vrpointery;					// QVR: seat-shared: as con_vrpointer

void Con_VRPointer (qboolean on, int x, int y)
{
	con_vrpointer = on;
	con_vrpointerx = x;
	con_vrpointery = y;
}

static void Con_PointerState (int *x, int *y)
{
	if (con_vrpointer)
	{
		*x = con_vrpointerx;
		*y = con_vrpointery;
		return;
	}
	SDL_GetMouseState (x, y);
}
