// QVR: M_ScrollList, M_ListPosition: the current menu's list for the VR controllers.
// Moved as it was out of menu.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
M_ScrollList, M_ListPosition -- QVR

The current menu's scrolling list, for the VR controllers (vr/vr_menuui.cpp): scrolled by `rows`
as the mouse wheel does, the selection kept in view (rows 0: only whether it can scroll); and its
selection and scroll read or restored (reopening a menu where it was left). False without one.
================
*/
static menulist_t *M_CurrentList (void)
{
	switch (M_GetBaseState (m_state))
	{
	case m_maps:	return &mapsmenu.list;
	case m_options:	return &optionsmenu.list;
	case m_keys:	return &keysmenu.list;
	default:		return NULL;
	}
}

qboolean M_ScrollList (int rows) // QVR
{
	menulist_t *list = M_CurrentList ();
	if (m_state == m_main) // (mainmenusect: the main menu's sections, when they do not fit)
		return M_Main_Scroll (rows);
	if (!list || bind_grab || list->numitems <= 0 || M_List_GetOverflow (list) <= 0)
		return false;
	list->scroll = CLAMP (0, list->scroll + rows, M_List_GetOverflow (list));
	if (list->cursor < list->scroll)
		M_List_SelectNextActive (list, list->scroll, 1, false);
	else if (list->cursor >= list->scroll + list->viewsize)
		M_List_SelectNextActive (list, list->scroll + list->viewsize - 1, -1, false);
	return true;
}

qboolean M_ListPosition (int *cursor, int *scroll, qboolean set)
{
	menulist_t *list = M_CurrentList ();
	if (!list || list->numitems <= 0)
		return false;
	if (!set)
	{
		*cursor = list->cursor;
		*scroll = list->scroll;
		return true;
	}
	list->cursor = CLAMP (0, *cursor, list->numitems - 1);
	list->scroll = CLAMP (0, *scroll, list->numitems - 1);
	if (list->isactive_fn && !list->isactive_fn (list->cursor))
		M_List_SelectNextActive (list, list->cursor, 1, true);
	M_List_Rescroll (list);
	return true;
}
