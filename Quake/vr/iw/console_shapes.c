// QVR: consolemod: the menus' shapes on the console canvas (Con_Box, Con_DrawStringTint).
// Moved as it was out of console.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
QVR (consolemod): the menus' shapes on the console canvas, faded with the console (con_drawalpha)
================
*/

// A box x0..x1, y0..y1 (canvas pixels), its corners rounded by r.
static void Con_Box (int x0, int y0, int x1, int y1, const float *rgb, float alpha, int r)
{
	int i, inset;
	alpha *= con_drawalpha;
	if (x1 <= x0 || y1 <= y0)
		return;
	r = q_min (r, q_min ((x1 - x0) / 2, (y1 - y0) / 2));
	for (i = 0; i < r; i++)
	{
		inset = r - 1 - i;
		Draw_FillEx (x0 + inset, y0 + i, x1 - x0 - 2 * inset, 1, rgb, alpha);
		Draw_FillEx (x0 + inset, y1 - 1 - i, x1 - x0 - 2 * inset, 1, rgb, alpha);
	}
	Draw_FillEx (x0, y0 + r, x1 - x0, y1 - y0 - 2 * r, rgb, alpha);
}

static void Con_DrawStringTint (int x, int y, const char *s, const float *rgb, float alpha)
{
	Draw_PushCanvasColor (rgb[0], rgb[1], rgb[2], alpha * con_drawalpha);
	for (; *s; s++, x += 8)
		Draw_Character (x, y, *s);
	Draw_PopCanvasColor ();
}
