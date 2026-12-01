// QVR: the in-game relighting's progress (vr_relight.cpp).
// Moved as it was out of gl_screen.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==============
SCR_DrawRelight -- QVR: the in-game relighting's progress, under the saving disc's corner (vr_relight.cpp)
==============
*/
static void SCR_DrawRelight (void)
{
	float fraction = 0.f;
	const char *text = VR_RelightIndicator (&fraction);
	int x, w;

	if (!text)
		return;

	GL_SetCanvas (CANVAS_TOPRIGHT);
	w = 8 * (int) strlen (text);
	x = 320 - 8 - w;
	Draw_String (x, 40, text);
	Draw_Fill (x, 50, w, 2, 4, 1.f);
	Draw_Fill (x, 50, (int) (w * CLAMP (0.f, fraction, 1.f)), 2, 192, 1.f);
}

/*
==============
SCR_DrawTakes -- QVR: flat play's take light and rating prompt, small in the top right corner (vr_takes.cpp)
==============
*/
static void SCR_DrawTakes (void)
{
	const float red[3] = {1.f, 0.1f, 0.1f};
	int light = 0;
	float s = 1.f, x;
	const char *text = VR_TakesIndicator (&light, &s);

	if (!text)
		return;

	GL_SetCanvas (CANVAS_TOPRIGHT); // (the top left holds the notify lines)
	x = 320.f - 4.f - 8.f * s * (float) strlen (text);
	if (light && fmod (realtime, 1.0) < 0.7)
		Draw_FillEx (x - 8.f * s, 4.f, 6.f * s, 6.f * s, red, 1.f);
	Draw_StringEx (x, 4.f, 8.f * s, text);
}

