// QVR: the menus' recolour (vr_menu_recolor).
// Moved as it was out of gl_draw.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
Draw_SetMenuRecolor -- QVR

While on, what is drawn has the menus' browns turned towards the shader's target hue (vr_menu_recolor:
VR_MenuRecolor gives the uniform; gl_shaders.h, MenuRecolor). M_Draw turns it on for the menus and off after
them, and off around the banner (in its own colours). Returns whether it was on.
================
*/
qboolean Draw_SetMenuRecolor (qboolean on)
{
	float params[4] = {0.f, 0.f, 0.f, 0.f};
	qboolean was = draw_menurecolor_on;

	if (on)
		VR_MenuRecolor (params);
	draw_menurecolor_on = on;
	if (memcmp (params, draw_menurecolor, sizeof (params)) != 0)
	{
		Draw_Flush ();
		memcpy (draw_menurecolor, params, sizeof (params));
	}
	return was;
}

