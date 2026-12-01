// QVR: consolemod: the timestamps, the scroll bar and the status bar drawn.
// Moved as it was out of console.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR (consolemod): line j's time right of its row (text y), when it starts a message and its time differs from the
// line above's (the top row's always): over a dark box where the row's text reaches under it.
static void Con_DrawStamp (int j, int y, qboolean toprow)
{
	char buf[16];
	int s, sx;

	if (j < 0 || !con_stamps)
		return;
	s = con_stamps[j % con_totallines];
	if (s < 0 || con_wrapped[j % con_totallines] || !Con_StrLen (j))
		return;
	if (!toprow && j > 0 && con_stamps[(j - 1) % con_totallines] == s)
		return;
	q_snprintf (buf, sizeof (buf), "%02d:%02d:%02d", s / 3600, s / 60 % 60, s % 60);
	sx = (CON_MARGIN + con_linewidth - 8) * 8;
	if ((int) Con_StrLen (j) > con_linewidth - 9)
		Con_Box (sx - 4, y - 1, sx + 65, y + 9, con_rgb_panel, 0.92f, 1);
	Con_DrawStringTint (sx, y, buf, con_rgb_thumb, 0.85f);
}

// QVR (consolemod): the scroll bar right of the log: its track, and a thumb where the log is scrolled back to
static void Con_DrawScrollbar (void)
{
	int top = Con_ScrollTrackTop (), bottom = con_layout.logbottom - 3;
	int x0 = vid.conwidth - 6, x1 = vid.conwidth - 3;
	int maxback = Con_MaxBackscroll (), visible = q_max (con_layout.rows, 1);
	int h = bottom - top, th, ty;
	qboolean lit = con_uihover.kind == CUI_SCROLL || con_uipress.kind == CUI_SCROLL;

	if (h < 8)
		return;
	Con_Box (x0, top, x1, bottom, con_rgb_track, 0.85f, 1);
	if (maxback <= 0)
		return; // (all of it shown)
	th = q_max (6, h * visible / (visible + maxback));
	ty = bottom - th - (int) ((h - th) * (float) q_min (con_backscroll, maxback) / maxback);
	Con_Box (x0 - lit, ty, x1 + lit, ty + th, lit ? con_rgb_accent : con_rgb_thumb, 0.9f, 1);
}

// The bar's right side: what the button or the edge under the mouse does, else the version.
static const char *Con_BarTip (char *buf, size_t size)
{
	conhit_t h = con_uipress.kind != CUI_NONE ? con_uipress : con_uihover;
	if (h.kind == CUI_RESIZE)
		q_snprintf (buf, size, "Drag: height %d%%", (int) (Con_HeightFraction () * 100.f + 0.5f));
	else if (h.kind == CUI_SCROLL)
		q_snprintf (buf, size, "Scrolled back %d lines", con_backscroll);
	else if (h.kind != CUI_BUTTON)
		return CONSOLE_TITLE_STRING;
	else switch (h.button)
	{
	case CB_CLEAR:		q_strlcpy (buf, "Clear the log", size); break;
	case CB_TIME:		q_snprintf (buf, size, "Timestamps: %s", con_timestamps.value ? "on" : "off"); break;
	case CB_FONTDOWN:
	case CB_FONTUP:		q_snprintf (buf, size, "Font size %.2f", (float) vid.guiwidth / q_max (vid.conwidth, 1)); break;
	case CB_LINEDOWN:
	case CB_LINEUP:		q_snprintf (buf, size, "Line spacing %d", CLAMP (0, (int) con_linespacing.value, CON_MAX_SPACING)); break;
	default:			q_strlcpy (buf, "Default height, font, spacing", size); break;
	}
	return buf;
}

// QVR (consolemod): the status bar: the buttons, a grip, the tip or version, the accent line along the bottom edge
static void Con_DrawBar (void)
{
	char buf[64];
	const char *tip;
	int b, x0, x1, y0, y1, tx, gx, gy, i;
	int bt = con_layout.bartop, w = vid.conwidth, h = vid.conheight;
	qboolean lit, on, edge;

	Con_Box (0, bt, w, h, con_rgb_panel, 0.9f, 0);
	Con_Box (0, bt, w, bt + 1, con_rgb_border, 0.7f, 0);
	for (b = 0; b < CB_COUNT; b++)
	{
		lit = (con_uihover.kind == CUI_BUTTON && con_uihover.button == b) ||
			(con_uipress.kind == CUI_BUTTON && con_uipress.button == b);
		on = b == CB_TIME && con_timestamps.value;
		Con_ButtonRect (b, &x0, &x1, &y0, &y1);
		Con_Box (x0, y0, x1, y1, (lit || on) ? con_rgb_accent : con_rgb_border, 1.f, 2);
		Con_Box (x0 + 1, y0 + 1, x1 - 1, y1 - 1, lit ? con_rgb_hover : con_rgb_track, 0.95f, 1);
		Con_DrawStringTint (x0 + 4, y0 + 1, con_buttonlabels[b], (lit || on) ? con_rgb_accent : con_rgb_label, 1.f);
	}

	tip = Con_BarTip (buf, sizeof (buf));
	tx = w - (int) strlen (tip) * 8 - 10;
	if (tx > Con_ButtonsRight () + 8)
		Con_DrawStringTint (tx, bt + 3, tip, tip == buf ? con_rgb_accent : con_rgb_knob, 0.9f);
	else
		tx = w;

	edge = con_uihover.kind == CUI_RESIZE || con_uipress.kind == CUI_RESIZE;
	if (!con_forcedup)
	{
		// the grip: three short lines in the bar's middle, across and down (menulayout3, his item 19: static, not
		// between the buttons and the tip, whose text changes under the mouse), where it clears them both
		gy = (bt + h - 2) / 2;
		gx = w / 2;
		if (gx - 8 > Con_ButtonsRight () + 4 && gx + 8 < tx - 4)
			for (i = 0; i < 3; i++)
				Con_Box (gx - 8, gy - 4 + i * 3, gx + 8, gy - 3 + i * 3, edge ? con_rgb_accent : con_rgb_knob, 0.6f, 0);
	}
	Con_Box (0, h - 2, w, h, con_rgb_accent, edge ? 1.f : (con_forcedup ? 0.35f : 0.75f), 0);
}
