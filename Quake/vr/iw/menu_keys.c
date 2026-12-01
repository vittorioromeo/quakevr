// QVR: the Controls menu's flat keys, its rows by name, the bindings' actions.
// Moved as it was out of menu.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: the Controller Bindings screen's list of actions (menu.h).
void M_Keys_EachAction (void (*add) (const char *command, const char *name))
{
	size_t i;
	keydevicemask_t mask = keysmenu.devicemask;

	M_Keys_LoadCustomItems ();
	keysmenu.devicemask = KDM_ANY;
	M_Keys_Populate ();
	for (i = 0; i < VEC_SIZE (keysmenu.filtered_items); i++)
	{
		const menukeybind_t *item = &keysmenu.filtered_items[i];
		if (item->command[0] && item->command[0] != '*' && item->flatkey == 0)
			add (item->command, item->description);
	}
	keysmenu.devicemask = mask;
	M_Keys_Populate ();
}

void M_GetBounds (int *left, int *top, int *width, int *height)
{
	M_UpdateBounds ();
	*left = m_left;
	*top = m_top;
	*width = m_width;
	*height = m_height;
}

// The mod's own actions (bindlist.lst) read again into keysmenu.custom_items.
static void M_Keys_LoadCustomItems (void)
{
	size_t i;
	char *file;

	// free custom items
	for (i = 0; i < VEC_SIZE (keysmenu.custom_items); i++)
	{
		menukeybind_t *item = &keysmenu.custom_items[i];
		VR_HeapFree ((void *)item->command);
		VR_HeapFree ((void *)item->description);
	}
	VEC_CLEAR (keysmenu.custom_items);

	// load custom items from bindlist.lst
	file = (char*) COM_LoadMallocFile ("bindlist.lst", NULL);
	if (file)
	{
		char *text = file;
		char *line;

		while (COM_ParseMutableLine (&text, &line))
		{
			const char *cmd, *desc;
			Cmd_TokenizeString (line);
			cmd = Cmd_Argv (0);
			desc = Cmd_Argv (1);
			/*tip = Cmd_Argv(2); unused in quakespasm*/

			M_Keys_AddCustomEntry( cmd, desc );
		}

		VR_HeapFree (file);
	}
}

// QVR: the Controls menu with its cursor on a row: its command or name (a flat key's: its cvar, vr_flat_key_*), on the
// keyboard's tab for a flat key. The VR menu's Flat Keys button; "menu_keys <row>".
static void M_Keys_GetKeys (const menukeybind_t *item, int *threekeys);
static qboolean M_Keys_Clash (const menukeybind_t *item, int key, char *out, size_t size);
void M_Menu_Keys_At (const char *rowarg)
{
	int i;
	char row[64];

	// (a copy: M_Menu_Keys_f tokenizes bindlist.lst, over the Cmd_Argv string rowarg may be)
	q_strlcpy (row, rowarg ? rowarg : "", sizeof (row));
	M_Menu_Keys_f ();
	if (!row[0])
		return;
	if (!q_strncasecmp (row, "vr_flat_key_", 12) && keysmenu.devicemask != KDM_KEYBOARD_AND_MOUSE)
	{
		keysmenu.devicemask = KDM_KEYBOARD_AND_MOUSE;
		M_Keys_Populate ();
	}
	for (i = 0; i < keysmenu.list.numitems; i++)
	{
		const menukeybind_t *item = &keysmenu.filtered_items[i];
		if (item->command[0] && (!q_strcasecmp (item->command, row) || !q_strcasecmp (item->description, row)))
		{
			int keys[3], j;
			char clash[96] = "";
			keysmenu.list.cursor = i;
			M_List_AutoScroll (&keysmenu.list);
			M_Keys_GetKeys (item, keys);
			for (j = 0; j < 3 && keys[j] != -1; j++)
				if (M_Keys_Clash (item, keys[j], clash, sizeof (clash)))
					break;
			Con_DPrintf ("menu_keys: at \"%s\" (%s) %s\n", item->description, item->command, clash); // (the tests: flatkeybind_test.sh)
			return;
		}
	}
	Con_Printf ("menu_keys: no row \"%s\"\n", row);
}

static void M_Menu_Keys_Cmd_f (void)
{
	M_Menu_Keys_At (Cmd_Argc () > 1 ? Cmd_Argv (1) : NULL);
}


// QVR: a row's flat key's index (vr_flat_key_*), -1 a bind's row
static int M_Keys_FlatIndex (const menukeybind_t *item)
{
	return item->flatkey > 0 ? item->flatkey - 1 : -1;
}

// QVR: a row's keys (a flat key's row: its VR_FLATKEY_SLOTS keys, packed, -1 past the last)
static void M_Keys_GetKeys (const menukeybind_t *item, int *threekeys)
{
	int flat = M_Keys_FlatIndex (item);
	int slot;
	if (flat < 0)
	{
		M_FindKeysForCommand (item->command, threekeys);
		return;
	}
	for (slot = 0; slot < 3; slot++)
		threekeys[slot] = slot < VR_FLATKEY_SLOTS ? VR_FlatKeyGet (flat, slot) : -1;
}

// QVR: the flat key row's slot Enter and Backspace act on: the one picked with Left/Right, but never past the first empty
// one (the slots stay packed: a second key only once there is a first)
static int M_Keys_FlatSlot (const menukeybind_t *item)
{
	int keys[3], used = 0;
	M_Keys_GetKeys (item, keys);
	while (used < VR_FLATKEY_SLOTS && keys[used] != -1)
		used++;
	return q_min (keysmenu.flatslot, q_min (used, VR_FLATKEY_SLOTS - 1));
}

// QVR: a bound command's name as the list shows it (else the command itself)
static const char *M_Keys_CommandName (const char *command)
{
	size_t i;
	for (i = 0; i < VEC_SIZE (keysmenu.filtered_items); i++)
		if (keysmenu.filtered_items[i].flatkey == 0 && keysmenu.filtered_items[i].command[0] && !strcmp (keysmenu.filtered_items[i].command, command))
			return keysmenu.filtered_items[i].description;
	return command;
}

// QVR: whether a row's key clashes: a flat key's is another flat key's or has a bind, a bind's is a flat key; out (if not
// NULL): what it does instead, the one rule (in flat play the flat key wins, VR_FlatKeyOwned; the bind runs elsewhere)
static qboolean M_Keys_Clash (const menukeybind_t *item, int key, char *out, size_t size)
{
	int flat = M_Keys_FlatIndex (item);
	int other;
	const char *flatname, *bindname;

	if (key <= 0 || key >= MAX_KEYS)
		return false;
	// QVR: a gamepad button both a flat key's and bound is meant so (padflat): the bind is the headset's controllers' (they
	// send the same keys), the flat key a pad's in flat play; only two flat keys on one button clash
	if (key >= K_GAMEPAD_BEGIN && key < K_GAMEPAD_END && (flat < 0 || VR_FlatKeyFor (key, flat) < 0))
		return false;
	if (flat >= 0)
	{
		other = VR_FlatKeyFor (key, flat);
		if (other >= 0)
		{
			if (out)
				q_snprintf (out, size, "! %s is also %s", Key_KeynumToFriendlyString (key), VR_FlatKeyLabel (other));
			return true;
		}
		if (!Key_Seat ()->bindings[key] || !Key_Seat ()->bindings[key][0])
			return false;
		flatname = VR_FlatKeyLabel (flat);
		bindname = M_Keys_CommandName (Key_Seat ()->bindings[key]);
	}
	else
	{
		other = VR_FlatKeyFor (key, -1);
		if (other < 0)
			return false;
		flatname = VR_FlatKeyLabel (other);
		bindname = item->description;
	}
	if (out)
	{
		q_snprintf (out, size, "! %s in flat play: %s, not %s", Key_KeynumToFriendlyString (key), flatname, bindname);
		if (strlen (out) > 40)
			q_snprintf (out, size, "! Flat play: %s, not %s", flatname, bindname);
	}
	return true;
}
