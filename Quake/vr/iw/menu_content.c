// QVR: the shown menu's extents (M_ContentLeft...) for the VR menu's corner buttons and banner.
// Moved as it was out of menu.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: the left edge of what the menu shown draws (menu x): Ironwail's lists laid out from the canvas's width (levels)
// reach further left than Quake's 320 columns; the others stay within them. The VR menu
// style's corner buttons stand left of it (vr_menuui.cpp).
int M_ContentLeft (void)
{
	switch (M_GetBaseState (m_state))
	{
	case m_maps:
	case m_bindsetup: // QVR
		return q_min (m_left, 0);
	default:
		return 0;
	}
}

// QVR: how far right and down (menu x and y) the menu shown draws, for the corner's version label to keep clear of it
// (vr_menubrand.cpp): Quake's menus within its 320 x 200; Options' and the key bindings' lists down to their last row
// (their scroll bar, search box and hint under it); Ironwail's lists laid out from the canvas's width as wide and as
// tall as the menu's bounds. (The VR pages: qvr::menu::contentRightBelow.)
void M_ContentExtent (float *right, float *bottom)
{
	*right = 320.f;
	*bottom = 200.f;
	switch (M_GetBaseState (m_state))
	{
	case m_maps:
	case m_bindsetup: // QVR
		*right = (float) q_max (320, m_left + m_width);
		*bottom = (float) q_max (200, m_top + m_height);
		break;
	case m_options:
		*bottom = (float) q_max (200, optionsmenu.y + OPTIONS_LISTOFS + optionsmenu.yofs + optionsmenu.list.viewsize * 8 + 8);
		break;
	case m_keys:
		*bottom = (float) q_max (200, keysmenu.y + KEYLIST_TOP + keysmenu.list.viewsize * 8 + KEYLIST_BOTTOM);
		break;
	default:
		break;
	}
}

// QVR: how far right the menu shown draws below y (menu y), -1e9 where nothing it draws reaches below y: the main
// menu's rows as last drawn (they reach the canvas's bottom on a flat screen), the others as M_ContentExtent says.
float M_ContentRightBelow (float y)
{
	float right, bottom;
	int i;

	if (m_state == m_main)
	{
		right = -1e9f;
		for (i = 0; i < MAIN_ITEMS; i++)
			if (m_main_row_bottom[i] > y && m_main_row_right[i] > right)
				right = m_main_row_right[i];
		return right;
	}
	M_ContentExtent (&right, &bottom);
	return y < bottom ? right : -1e9f;
}

// QVR: and how far left, 1e9 where nothing it draws reaches below y: the main menu's rows as last drawn (from their
// cursor's column), the others as M_ContentLeft and M_ContentExtent say. A flat screen's Recording button in the bottom
// left corner keeps left of it (vr_menuui.cpp).
float M_ContentLeftBelow (float y)
{
	float right, bottom;
	int i;

	if (m_state == m_main)
	{
		for (i = 0; i < MAIN_ITEMS; i++)
			if (m_main_row_bottom[i] > y)
				return 54.f + m_main_shift; // (M_DrawQuakeCursor's column, centred: M_Main_Shift)
		return 1e9f;
	}
	M_ContentExtent (&right, &bottom);
	return y < bottom ? (float) M_ContentLeft () : 1e9f;
}

// QVR: where the menu shown draws its leftmost text, for the flat screen's banner (vr_menubrand.cpp): the lists' left
// (their cursor's column); Quake's menus, laid out round the plaque's column, 320 (nothing in its way).
int M_TextLeft (void)
{
	switch (m_state)
	{
	case m_maps:
		return mapsmenu.x - 8;
	default:
		return 320;
	}
}
