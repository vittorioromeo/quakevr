// QVR: (B13) the server browser's page and its search, in place of Ironwail's Search and server list menus.
// Moved as it was out of menu.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

//=============================================================================
/* SEARCH MENU */
// QVR: (B13) the search runs on the server browser's page (its rows fill in as the replies come): m_search goes there (nothing
// sets m_search since: mpreview D4 removed its draw and key handlers)

void M_Menu_Search_f (void)
{
	VR_BrowserRefresh ();
	M_Menu_ServerList_f ();
}


//=============================================================================
/* SLIST MENU */
// QVR: (B13) the server browser (vr/vr_serverbrowser.cpp): the favourite servers (a star), the recent ones and the LAN's,
// a row each (name, map, players, ping; a listed one that did not answer: its address, "no reply"); the last row
// searches again. Enter (A, a click) joins; Y or F, or a click on the star's column, makes it a favourite or not; Del
// forgets a recent one; X or Space searches again. NetQuake's: the LAN's servers found, Enter joined.

#define SLIST_TOP		40
#define SLIST_VIEW		13
#define SLIST_STAR_X	16	// the favourite's star; the rows' text from SLIST_STAR_X + 8

static menulist_t	slist_list;
static int			slist_mouse_x;

static int M_ServerList_Count (void)
{
	return VR_BrowserCount () + 1; // (the last row: Search Again)
}

void M_Menu_ServerList_f (void)
{
	IN_DeactivateForMenu();
	key_dest = key_menu;
	m_state = m_slist;
	m_entersound = true;
	m_return_onerror = false;
	m_return_reason[0] = 0;
	slist_list.cursor = 0;
	slist_list.scroll = 0;
	slist_list.viewsize = SLIST_VIEW;
	slist_list.numitems = M_ServerList_Count ();
	slist_list.isactive_fn = NULL;
}


void M_ServerList_Draw (void)
{
	int		i, first, count, row, y;

	slist_list.numitems = M_ServerList_Count ();
	if (slist_list.cursor >= slist_list.numitems)
		slist_list.cursor = slist_list.numitems - 1;
	M_List_Rescroll (&slist_list);

	// QVR (menulayout3, his item 22): no vanilla title plaque
	M_PrintWhite (SLIST_STAR_X + 8, SLIST_TOP - 10, "Server         Map      Plyrs Ping");

	M_List_GetVisibleRange (&slist_list, &first, &count);
	for (i = 0; i < count; i++)
	{
		row = first + i;
		y = SLIST_TOP + i * 8;
		if (row == slist_list.numitems - 1)
			M_Print (SLIST_STAR_X + 8, y, VR_BrowserSearching () ? "Searching..." : "Search again");
		else
		{
			if (VR_BrowserRowFavourite (row))
				M_PrintWhite (SLIST_STAR_X, y, "*");
			M_Print (SLIST_STAR_X + 8, y, VR_BrowserRowText (row));
		}
	}
	M_List_DrawScrollbar (&slist_list, 316, SLIST_TOP);
	M_DrawArrowCursor (0, SLIST_TOP + (slist_list.cursor - first) * 8);

	y = SLIST_TOP + SLIST_VIEW * 8 + 4;
	M_Print (8, y, va ("%s join  %s favourite  %s search",
		Key_KeynumToFriendlyString (K_ABUTTON), Key_KeynumToFriendlyString (K_YBUTTON),
		Key_KeynumToFriendlyString (K_XBUTTON)));
	// QVR: (netmismatch) why the last join failed (a refusal's whole reason), else why the row under the cursor can't
	// be joined (another Quake VR version: the release it needs)
	if (*m_return_reason)
		M_PrintWordWrap (8, y + 12, m_return_reason, 304, 32, false);
	else if (slist_list.cursor < slist_list.numitems - 1 && *VR_BrowserRowNote (slist_list.cursor))
		M_PrintWordWrap (8, y + 12, VR_BrowserRowNote (slist_list.cursor), 304, 24, false);
}


void M_ServerList_Key (int k)
{
	int			row = slist_list.cursor;
	qboolean	searchRow = row >= slist_list.numitems - 1;

	switch (k)
	{
	case K_ESCAPE:
	case K_BBUTTON:
	case K_MOUSE4:
	case K_MOUSE2:
		M_Menu_LanConfig_f ();
		break;

	case K_SPACE:
	case K_XBUTTON:
		M_ThrottledSound ("misc/menu2.wav");
		VR_BrowserRefresh ();
		break;

	case 'f':
	case 'F':
	case K_YBUTTON:
		if (searchRow)
			break;
		M_ThrottledSound ("misc/menu3.wav");
		VR_BrowserToggleFavourite (row);
		break;

	case K_DEL:
	case K_KP_DEL:
	case K_BACKSPACE:
		if (searchRow || !VR_BrowserRowRecent (row))
			break;
		M_ThrottledSound ("misc/menu3.wav");
		VR_BrowserForget (row);
		break;

	case K_ENTER:
	case K_KP_ENTER:
	case K_ABUTTON:
	case K_MOUSE1:
		if (searchRow)
		{
			M_ThrottledSound ("misc/menu2.wav");
			VR_BrowserRefresh ();
			break;
		}
		if (k == K_MOUSE1 && slist_mouse_x < SLIST_STAR_X + 8)
		{
			M_ThrottledSound ("misc/menu3.wav");
			VR_BrowserToggleFavourite (row);
			break;
		}
		M_ThrottledSound ("misc/menu2.wav");
		m_return_state = m_state;
		m_return_onerror = true;
		IN_Activate();
		key_dest = key_game;
		m_state = m_none;
		VR_BrowserJoin (row);
		break;

	default:
		M_List_Key (&slist_list, k); // (the arrows, the pages, the wheel)
		break;
	}

}


void M_ServerList_Mousemove (float cx, float cy)
{
	int prev = slist_list.cursor;
	slist_mouse_x = (int) cx;
	M_List_Mousemove (&slist_list, (int) cy - SLIST_TOP);
	if (slist_list.cursor != prev)
		M_MouseSound ("misc/menu1.wav");
}
