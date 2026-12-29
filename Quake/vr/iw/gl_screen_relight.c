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

	Draw_SetCanvas (CANVAS_TOPRIGHT);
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

	Draw_SetCanvas (CANVAS_TOPRIGHT); // (the top left holds the notify lines)
	x = 320.f - 4.f - 8.f * s * (float) strlen (text);
	if (light && fmod (realtime, 1.0) < 0.7)
		Draw_FillEx (x - 8.f * s, 4.f, 6.f * s, 6.f * s, red, 1.f);
	Draw_StringEx (x, 4.f, 8.f * s, text);
}

/*
==============
SCR_DrawVoiceNote -- QVR (flatvoice): the flat screen's voice note line, "REC 0:12" with a blinking red light while a
note records, then "Voice note saved", at the top middle of the screen (vr_voicenotes.cpp)
==============
*/
static void SCR_DrawVoiceNote (void)
{
	const float red[3] = {1.f, 0.1f, 0.1f};
	const float green[3] = {0.45f, 1.f, 0.55f};
	const float black[3] = {0.f, 0.f, 0.f};
	int rec = 0;
	float s, w, x, y, light;
	const char *text = VR_VoiceNoteIndicator (&rec);
	const qboolean talking = !VR_IsActive () && VR_VoicechatTalking ();

	if (!text && !talking)
		return;

	// (the top middle of the screen, at the console's text scale and a quarter more: clear of the HUD's corners)
	Draw_SetCanvas (CANVAS_DEFAULT);
	s = 1.25f * (float) vid.guiwidth / (float) vid.conwidth;
	y = 8.f * s;
	if (text)
	{
		light = rec ? 12.f * s : 0.f;
		w = 8.f * s * (float) strlen (text);
		x = ((float) vid.guiwidth - w + light) * 0.5f;
		Draw_FillEx (x - light - 4.f * s, y - 4.f * s, w + light + 8.f * s, 16.f * s, black, 0.6f);
		if (rec && fmod (realtime, 1.0) < 0.7)
			Draw_FillEx (x - light, y, 8.f * s, 8.f * s, red, 1.f);
		Draw_StringEx (x, y, 8.f * s, text);
		y += 20.f * s;
	}
	if (talking)
	{
		const char *label = "TALKING";
		light = 12.f * s;
		w = 8.f * s * (float) strlen (label);
		x = ((float) vid.guiwidth - w + light) * 0.5f;
		Draw_FillEx (x - light - 4.f * s, y - 4.f * s, w + light + 8.f * s, 16.f * s, black, 0.6f);
		Draw_FillEx (x - light, y, 8.f * s, 8.f * s, green, 1.f);
		Draw_StringEx (x, y, 8.f * s, label);
	}
}

