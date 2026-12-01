// QVR: consolemod: the status bar's buttons, the bottom edge and the scroll bar under the mouse.
// Moved as it was out of console.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
QVR (consolemod): the status bar's buttons, the bottom edge and the scroll bar under the mouse
================
*/

// Button b's box (canvas pixels): left to right from the bar's left.
static void Con_ButtonRect (int b, int *x0, int *x1, int *y0, int *y1)
{
	int i, x = 4;
	for (i = 0; i < b; i++)
		x += (int) strlen (con_buttonlabels[i]) * 8 + 8 + 3;
	*x0 = x;
	*x1 = x + (int) strlen (con_buttonlabels[b]) * 8 + 8;
	*y0 = con_layout.bartop + 2;
	*y1 = con_layout.bartop + 12;
}

// QVR (vrkeyboard): button `arg`'s (con_buttonargs: "clear", "timestamps"...) middle in window pixels, for the
// tests; false when the console is not down or there is no such button.
qboolean Con_ButtonWindowCentre (const char *arg, int *x, int *y)
{
	drawtransform_t t;
	int b, x0, x1, y0, y1;
	float px, py;
	Con_UpdateLayout ();
	if (con_vislines <= 0)
		return false;
	for (b = 0; b < CB_COUNT && strcmp (con_buttonargs[b], arg); b++)
		;
	if (b >= CB_COUNT)
		return false;
	Con_ButtonRect (b, &x0, &x1, &y0, &y1);
	Draw_GetCanvasTransform (CANVAS_CONSOLE, &t);
	px = (x0 + x1) * 0.5f * t.scale[0] + t.offset[0];
	py = (y0 + y1) * 0.5f * t.scale[1] + t.offset[1];
	*x = glx + (int) ((px + 1.f) * 0.5f * glwidth);
	*y = gly + (int) ((1.f - py) * 0.5f * glheight);
	return true;
}

static int Con_ButtonsRight (void)
{
	int x0, x1, y0, y1;
	Con_ButtonRect (CB_COUNT - 1, &x0, &x1, &y0, &y1);
	return x1;
}

static int Con_ScrollTrackTop (void)
{
	return q_max (con_layout.top, 0) + 3;
}

static conhit_t Con_HitUI (int cx, int cy)
{
	conhit_t hit = {CUI_NONE, 0};
	int b, x0, x1, y0, y1;

	Con_UpdateLayout ();
	if (con_vislines <= 0)
		return hit;
	if (cy >= con_layout.bartop)
	{
		for (b = 0; b < CB_COUNT; b++)
		{
			Con_ButtonRect (b, &x0, &x1, &y0, &y1);
			if (cy < vid.conheight - 3 && cx >= x0 && cx < x1 && cy >= y0 - 1 && cy < y1 + 1)
			{
				hit.kind = CUI_BUTTON;
				hit.button = b;
				return hit;
			}
		}
		if (!con_forcedup) // (forced up: the whole screen's, not resized)
			hit.kind = CUI_RESIZE;
		return hit;
	}
	if (cx >= vid.conwidth - 8 && cy >= con_layout.top && cy < con_layout.logbottom)
		hit.kind = CUI_SCROLL;
	return hit;
}

// The cvar for the console's height here: the headset's (a part of the menus' central zone) or the screen's.
static cvar_t *Con_HeightVar (void)
{
	float x, y, w, h;
	return VR_ConsoleZone (&x, &y, &w, &h) ? &con_height_vr : &con_height;
}

// The console's height set by a drag of its bottom edge (a part of the screen's, kept to CON_MIN_HEIGHT..1).
static void Con_ResizeTo (float fraction)
{
	fraction = CLAMP (CON_MIN_HEIGHT, fraction, 1.f);
	cvar_t *var = Con_HeightVar ();
	if (fraction != var->value)
		Cvar_SetValueQuick (var, fraction);
}

// The scroll bar dragged or clicked at canvas y: the thumb's middle there.
static void Con_ScrollTo (int cy)
{
	int top = Con_ScrollTrackTop (), bottom = con_layout.logbottom - 3;
	int maxback = Con_MaxBackscroll ();
	float frac;
	if (bottom <= top)
		return;
	frac = (bottom - cy) / (float) (bottom - top);
	con_backscroll = CLAMP (0, (int) (frac * maxback + 0.5f), maxback);
}

static void Con_UIDrag (int wy, int cy)
{
	if (con_uipress.kind == CUI_RESIZE && glheight > 0)
		Con_ResizeTo ((wy + con_resizegrab - gly) / (float) glheight);
	else if (con_uipress.kind == CUI_SCROLL)
		Con_ScrollTo (cy);
}

qboolean Con_Resizing (void)
{
	return con_uipress.kind == CUI_RESIZE && key_dest == key_console;
}

float Con_HeightFraction (void)
{
	return CLAMP (CON_MIN_HEIGHT, Con_HeightVar ()->value, 1.f);
}
