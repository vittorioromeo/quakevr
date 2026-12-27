// QVR: (B13) the net HUD under the clock and the frame rate (vr_net_hud).
// Moved as it was out of gl_screen.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==============
SCR_DrawNetHud -- QVR: (B13) the net HUD under the clock and the frame rate, its lines right-aligned (vr_net_hud;
vr/vr_nethud.cpp)
==============
*/
static void SCR_DrawNetHud (void)
{
	const char	*line;
	int		i, x, y;

	if (con_forcedup || scr_viewsize.value >= 130)
		return;
	for (i = 0; (line = VR_NetHudLine (i)) != NULL; i++)
	{
		if (hudstyle != HUD_CLASSIC)
		{
			y = 8 + 8 * i;
			if (SCR_IsClockVisible ()) y += 8;
			if (scr_showfps.value) y += 8;
			x = 320 - 16 - ((int) strlen (line) << 3);
			Draw_SetCanvas (CANVAS_TOPRIGHT);
		}
		else
		{
			y = 200 - 8 - 8 * i;
			if (SCR_IsClockVisible ()) y -= 8;
			if (scr_showfps.value) y -= 8;
			x = 320 - ((int) strlen (line) << 3);
			Draw_SetCanvas (CANVAS_BOTTOMRIGHT);
		}
		Draw_String (x, y, line);
		scr_tileclear_updates = 0;
	}
}

