// QVR: menumerge: an option row's value caught from its drawing (M_Options_Value).
// Moved as it was out of menu.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: menumerge: Ironwail's options as rows of the merged Options (vr_menu.cpp Item::Classic; docs/vr-port/MENUS.md): an
// item's value read by drawing it with its drawing caught (M_Options_Value), so the row shows what this menu would.
static struct
{
	qboolean	on;
	int			kind;	// 0 text, 1 a bar (frac), 2 a switch (frac 0 or 1)
	float		frac;
	char		text[64];
} m_options_capture; // seat-shared: one read at a time, as a row is drawn (the one open menu)

static void M_OptCap_Text (int kind, float frac, const char *str)
{
	m_options_capture.kind = kind;
	m_options_capture.frac = frac;
	q_strlcpy (m_options_capture.text, str ? str : "", sizeof (m_options_capture.text));
}
static void M_OptCap_Print (int x, int y, const char *str)
{
	if (m_options_capture.on) M_OptCap_Text (0, 0.f, str); else M_Print (x, y, str);
}
static void M_OptCap_PrintWhite (int x, int y, const char *str)
{
	if (m_options_capture.on) M_OptCap_Text (0, 0.f, str); else M_PrintWhite (x, y, str);
}
static void M_OptCap_PrintAligned (int x, int y, int align, const char *str)
{
	if (!m_options_capture.on) M_PrintAligned (x, y, align, str); // (the label: the row has its own)
}
static void M_OptCap_Slider (int x, int y, float range, const char *desc)
{
	if (m_options_capture.on) M_OptCap_Text (1, CLAMP (0.f, range, 1.f), desc); else M_DrawSlider (x, y, range, desc);
}
static void M_OptCap_Checkbox (int x, int y, float value)
{
	if (m_options_capture.on) M_OptCap_Text (2, value ? 1.f : 0.f, value ? "On" : "Off"); else M_DrawCheckbox (x, y, value);
}
static void M_OptCap_Threshold (int x, int y, float range, qboolean enabled, float live, const char *desc)
{
	if (m_options_capture.on) M_OptCap_Text (1, CLAMP (0.f, range, 1.f), desc); else M_DrawThresholdSlider (x, y, range, enabled, live, desc);
}
static int M_OptCap_WordWrap (int x, int y, const char *text, int width, int height, qboolean color)
{
	if (m_options_capture.on) { M_OptCap_Text (0, 0.f, text); return 0; }
	return M_PrintWordWrap (x, y, text, width, height, color);
}
