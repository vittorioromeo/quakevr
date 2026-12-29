// QVR: the VR main menu.
// Moved as it was out of menu.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

//=============================================================================
/* MAIN MENU */

int	m_main_cursor = 8; // QVR: MAIN_CAMPAIGNS (below): Singleplayer's first row (Select Campaign)
qboolean m_main_continue_offered; // QVR: the cursor put on Continue once, at the menu's first opening with a save to continue
qboolean m_main_autosaves; // QVR: an autosave to load (Load Autosave's row shown), as the menu's opening found
// QVR: how the main menu last opened and how its VR Hub row was answered, for M_Main_StartHub's console line (his
// e5start_2026-11-22_15-29-11: the hub's Start landed in Dimension of the Past, then the main menu's VR Hub confirm
// took him back 3.3 s later; not reproduced with the mock: the next time, the voice note's log says what did it).
static struct
{
	double time; // realtime it opened
	int from; // the menu state it opened from (-1: the game)
	int key; // the last key pressed before (key_lastpress)
	int rowkey; // the key that chose VR Hub
	double rowtime;
	float laserx, lasery; // the mouse (the laser) then
} m_main_opened = {0.0, -1, -1, -1, 0.0, 0.f, 0.f};

extern int m_singleplayer_cursor, m_multiplayer_cursor; // (menu.c, below: Single Player's and Multiplayer's rows)

// QVR (mainmenusect, his feedback 2026-12-05 item 8 and its mockup): the rows in sections, each under a header (a caret,
// its name in capitals, a red rule) that folds it away (a click or Enter on it, Left and Right too;
// vr_menu_main_collapsed remembers which), in the mockup's order. Single Player's and Multiplayer's rows are here
// (their pages are gone: M_Menu_SinglePlayer_f and M_Menu_MultiPlayer_f open this menu on their rows); Quit last in
// Settings & Custom Content (mainmenu3, his item 2).
enum
{
	MAIN_HDR_RESUME,
	MAIN_CONTINUE, // QVR: the newest save of a campaign's map (vr_continue.cpp); shown only when there is one
	MAIN_LOADAUTOSAVE, // QVR: Load Autosave, the rotating autosaves newest first (M_Menu_Autosaves_f); shown when there is one
	MAIN_HDR_FIRST,
	MAIN_VRCALIBRATION, // QVR: the first-time setup (vr_setup.hpp); in the headset only
	MAIN_VRTUTORIAL, // QVR: Play Tutorial: the tutorial (as the Play page's Tutorial), confirmed
	MAIN_VRHUB, // QVR: Go to Hub: the VR hub (vrstart, as the Play page's VR Hub), confirmed
	MAIN_HDR_SINGLE,
	MAIN_CAMPAIGNS, // QVR: Select Campaign, the official campaigns' page
	MAIN_SP_NEWGAME, // QVR: Single Player's rows (M_SinglePlayer_Key's, as they were)
	MAIN_SP_LOAD,
	MAIN_SP_SAVE,
	MAIN_HDR_MULTI,
	MAIN_MP_JOIN, // QVR: Multiplayer's rows (M_MultiPlayer_Key's, as they were)
	MAIN_MP_NEWGAME,
	MAIN_MP_COOP,
	MAIN_MP_APPEARANCE,
	MAIN_MP_SPLITSCREEN, // QVR: local multiplayer
	MAIN_HDR_SETTINGS,
	MAIN_OPTIONS,
	MAIN_VRADVANCED, // QVR: Advanced Settings (as the corner's button of that name)
	MAIN_MAPLIBRARY, // QVR: Download Maps, the map browser (vr_menu_maps.inc)
	MAIN_PLAYCUSTOM, // QVR: Play Custom Map, Ironwail's Levels (the maps installed)
	MAIN_QUIT, // QVR: no Help/Ordering row; Settings & Custom Content's last (mainmenu3, his item 2)

	MAIN_ITEMS,
};

// QVR: the sections (vr_menu_main_collapsed's bits), each item's and each one's header.
enum
{
	MAIN_SECT_RESUME,
	MAIN_SECT_FIRST,
	MAIN_SECT_SINGLE,
	MAIN_SECT_MULTI,
	MAIN_SECT_SETTINGS,

	MAIN_SECTIONS,
};
static const signed char m_main_section[MAIN_ITEMS] = {0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4};
static const int m_main_headers[MAIN_SECTIONS] = {MAIN_HDR_RESUME, MAIN_HDR_FIRST, MAIN_HDR_SINGLE, MAIN_HDR_MULTI, MAIN_HDR_SETTINGS};

// QVR: the rows as text, in the lettering of Quake's picture of them (gfx/mainmenu.lmp), cut from id's menu pictures
// (vr_bigfont.cpp), so that VR Calibration looks like the others; the headers in the small letters, as written.
static const char *const m_main_labels[MAIN_ITEMS] =
{
	"RESUME PLAYING", "Continue", "Load Autosave",
	"FIRST STEPS", "VR Calibration", "Play Tutorial", "Go to Hub", // QVR: his words 2026-11-30 (were VR Tutorial, VR Hub)
	"SINGLEPLAYER", "Select Campaign", "New Game", "Load", "Save",
	"MULTIPLAYER", "Join a Game", "New Game", "Co-op Settings", "Player Appearance", "Splitscreen",
	"SETTINGS & CUSTOM CONTENT", "Options", "Advanced Settings", "Download Maps", "Play Custom Map",
	"Quit",
};

static const char *M_Main_Label (int item)
{
	return item == MAIN_MP_SPLITSCREEN && VR_IsActive () ? "VR and flatscreen" : m_main_labels[item];
}

// QVR: a header's height (its caret and letters 8 tall, 2 down; its rule 12 down) and a row's letters'.
#define MAIN_HEADER_HEIGHT 16
#define MAIN_ROW_HEIGHT 20

// QVR: the headers' red (his mockup's rule and caret) and their letters' (a lighter red; white when selected); a pure
// red, no blue in it (mainmenu3, his item 3: the letters' 1, 0.32, 0.40 looked pinkish).
static const float m_main_red[3] = {0.78f, 0.06f, 0.03f};
static const float m_main_header_text[3] = {0.96f, 0.16f, 0.08f};

// QVR (mainmenu3, his item 4): how far each section is folded as drawn (0 open .. 1 folded), moved towards
// vr_menu_main_collapsed's each frame drawn by the settings pages' fold step (VR_MenuFoldStep: vr_menu_fold_time), and
// when it was last moved (realtime). Its rows' room closes eased, they fade as the pages' do (VR_MenuFoldFade).
static struct
{
	float folded[MAIN_SECTIONS];
	double stepped;
} m_main_fold; // QVR: seat-shared: the one main menu's

// QVR: vr_menu_main_collapsed as last read (M_Main_Layout), a bit a section.
static int m_main_collapsed; // QVR: seat-shared: the one main menu's

// QVR: the layout M_Main_Layout last made: each item's top (from the first's, unscrolled), the whole height, the height
// shown (less: it scrolls) and the rows' spacing; m_main_scroll how far it is scrolled (from the first item's top).
// sectEnd: each section's rows' bottom as they fold (what a folding section's rows are clipped to).
static struct
{
	int y[MAIN_ITEMS];
	int sectEnd[MAIN_SECTIONS];
	int content;
	int view;
} m_main_lay; // QVR: seat-shared: the one main menu's
static int m_main_scroll; // QVR: seat-shared: the one main menu's

const char *M_Main_RowLabel (void) // QVR: menu_vr pos
{
	return M_Main_Label (m_main_cursor);
}

static qboolean M_Main_IsHeader (int item)
{
	return m_main_section[item] >= 0 && m_main_headers[m_main_section[item]] == item;
}

static qboolean M_Main_Folded (int section)
{
	return section >= 0 && ((m_main_collapsed >> section) & 1);
}

// QVR: whether the menu offers an item, its section open or not (the Mods row and screen are gone: optfix, his item 12):
// a header when its section has a row offered.
static qboolean M_Main_Offered (int item)
{
	int i;

	if (M_Main_IsHeader (item))
	{
		for (i = item + 1; i < MAIN_ITEMS && m_main_section[i] == m_main_section[item]; i++)
			if (M_Main_Offered (i))
				return true;
		return false;
	}
	switch (item)
	{
	case MAIN_CONTINUE: // QVR: only with a save to continue (vr_continue.cpp)
		return VR_ContinueAvailable ();
	case MAIN_LOADAUTOSAVE: // QVR: only with an autosave to load
		return m_main_autosaves;
	case MAIN_VRCALIBRATION: // QVR: only with the headset on (none on a flat screen: his words 2026-11-30)
		return VR_IsActive ();
	case MAIN_MP_SPLITSCREEN: // QVR: splitscreen phase 10 (flatscreen)
		return true;
	default:
		return true;
	}
}

// QVR: whether an item is shown: offered, its section open (a header: offered).
static qboolean M_Main_Shown (int item)
{
	return M_Main_Offered (item) && (M_Main_IsHeader (item) || !M_Main_Folded (m_main_section[item]));
}

// QVR (mainmenu3): how far open an item's section is as drawn (0 folded .. 1; a header 1), and eased (its rows' room).
static float M_Main_Open (int item)
{
	return M_Main_IsHeader (item) ? 1.f : 1.f - m_main_fold.folded[m_main_section[item]];
}

static float M_Main_OpenEased (int item)
{
	const float t = M_Main_Open (item);
	return t * t * (3.f - 2.f * t);
}

// QVR (mainmenu3): whether an item is laid out and drawn: shown, or its section folding or opening (fading).
static qboolean M_Main_Drawn (int item)
{
	return M_Main_Offered (item) && M_Main_Open (item) > 0.f;
}

// QVR (mainmenu3): whether a section is folding or opening as drawn.
static qboolean M_Main_Folding (int section)
{
	return m_main_fold.folded[section] != (M_Main_Folded (section) ? 1.f : 0.f);
}

// QVR (mainmenu3): each section moved towards folded or open, at most once a frame; opened (M_Menu_Main_f): as it is.
static void M_Main_StepFolds (qboolean snap)
{
	const float dt = (float) (realtime - m_main_fold.stepped);
	int s;

	m_main_fold.stepped = realtime;
	for (s = 0; s < MAIN_SECTIONS; s++)
		m_main_fold.folded[s] = snap ? (M_Main_Folded (s) ? 1.f : 0.f)
			: 1.f - VR_MenuFoldStep (1.f - m_main_fold.folded[s], M_Main_Folded (s) ? 0.f : 1.f, dt);
}

// QVR: item `item`'s label (0 up), NULL when the menu does not offer it or past the last (vr_menu_quick_test:
// vr_menu_instances.inc); a folded section's rows still named.
const char *M_Main_ShownRow (int item)
{
	return item >= 0 && item < MAIN_ITEMS && M_Main_Offered (item) ? M_Main_Label (item) : NULL;
}

// QVR: the main menu's top (menu y: the flat banner's; the rows start MAIN_TITLE_SPACE below), as M_Main_Layout last
// placed it: Quake's 4, or in the headset higher, the title, rows and banner centred in the panel (the author's note:
// the VR main menu sat towards the panel's bottom). A flat screen keeps Quake's place (its corner buttons and notices
// stand above it, level with the title's row).
static int m_main_top = 4;

// QVR (menulayout3, his item 22): the rows this far under the menu's top: Quake's 28 was its "MAIN" plaque's, no longer
// drawn (its room reclaimed).
#define MAIN_TITLE_SPACE 4

// QVR: the sections' spacing: Quake's 20 between rows, a gap (vr_menu_main_gap) above each header but the first, half
// one above Download Maps (his mockup) and Quit (Settings' last: mainmenu3, his item 2); where the canvas is too short for them all (a flat screen's 200
// rows, the headset's panel at Menu Height 1) the gaps closer first (to 4), then the rows (to 16), then it scrolls
// (m_main_scroll, a scrollbar right of the rows). The whole panel's height is theirs (in the headset and on a flat
// screen alike: flatclassic) and the menu is centred in it when it fits (m_main_top).
void M_Main_Layout (int *step, int *gap)
{
	drawtransform_t transform;
	float left, top, right, bottom;
	int rows = 0, headers = 0, gaps = 0, halves = 0, i, avail, height, gapMax, gapMin, fixed, y, end, start, letters, cur;
	qboolean first = true;

	m_main_collapsed = (int) Cvar_VariableValue ("vr_menu_main_collapsed");
	for (i = 0; i < MAIN_ITEMS; i++)
	{
		if (!M_Main_Shown (i))
			continue;
		if (M_Main_IsHeader (i))
			headers++;
		else
			rows++;
		gaps += !first && M_Main_IsHeader (i);
		halves += !first && (i == MAIN_MAPLIBRARY || i == MAIN_QUIT);
		first = false;
	}
	Draw_GetCanvasTransform (CANVAS_MENU, &transform);
	Draw_GetTransformBounds (&transform, &left, &top, &right, &bottom);
	avail = (int)(bottom - 2 - (q_min (top, 0.f) + 4) - MAIN_TITLE_SPACE);
	gapMax = (int)(10 * VR_MenuMainGap () + 0.5f); // QVR: Menu Look's gap
	gapMin = q_min (4, gapMax);
	fixed = headers * MAIN_HEADER_HEIGHT + MAIN_ROW_HEIGHT; // (the last row's letters kept inside)
	*step = 20;
	*gap = gapMax;
	if (fixed + (rows - 1) * 20 + gaps * gapMax + halves * (gapMax / 2) > avail && 2 * gaps + halves > 0)
		*gap = CLAMP (gapMin, 2 * (avail - fixed - (rows - 1) * 20) / (2 * gaps + halves), gapMax);
	if (fixed + (rows - 1) * 20 + gaps * *gap + halves * (*gap / 2) > avail && rows > 1)
		*step = CLAMP (16, (avail - fixed - gaps * *gap - halves * (*gap / 2)) / (rows - 1), 20);

	// QVR (mainmenu3): the spacing above as the fitting for the sections' state wants it (above). A folding section's
	// rows keep their spacing and slide up under its header (a drawer): its room as far open as it is drawn (eased),
	// its rows moved up by what is closed (M_Main_Draw cuts them at the header and at the room's end, sectEnd).
	y = 0;
	first = true;
	end = 0;
	start = 0;
	letters = 0;
	cur = -1;
	for (i = 0; i <= MAIN_ITEMS; i++)
	{
		if (i == MAIN_ITEMS || M_Main_IsHeader (i))
		{
			if (cur >= 0) // the section above ends
			{
				const int full = y - start, closed = full - Q_rint ((float) full * M_Main_OpenEased (m_main_headers[cur] + 1));
				int j;
				for (j = m_main_headers[cur] + 1; j < i; j++)
					m_main_lay.y[j] -= closed;
				y -= closed;
				m_main_lay.sectEnd[cur] = q_max (y, letters - closed); // (the last row's letters kept inside)
				end = q_max (end, m_main_lay.sectEnd[cur]);
			}
			if (i == MAIN_ITEMS)
				break;
			m_main_lay.y[i] = y;
			if (!M_Main_Drawn (i))
			{
				cur = -1;
				continue;
			}
			if (!first)
				y += *gap;
			m_main_lay.y[i] = y;
			y += MAIN_HEADER_HEIGHT;
			start = letters = y;
			cur = m_main_section[i];
			first = false;
			continue;
		}
		m_main_lay.y[i] = y;
		if (!M_Main_Drawn (i))
			continue;
		if (i == MAIN_MAPLIBRARY || i == MAIN_QUIT)
			y += *gap / 2;
		m_main_lay.y[i] = y;
		letters = q_max (letters, y + MAIN_ROW_HEIGHT);
		y += *step;
	}
	m_main_lay.content = q_max (end, MAIN_ROW_HEIGHT);

	// the title's top to the last row's bottom, its middle at the panel's, never lower than Quake's place nor above the
	// panel's top; what does not fit scrolls
	height = MAIN_TITLE_SPACE + m_main_lay.content;
	m_main_top = CLAMP ((int) ceil (top + 4.f), Q_rint ((top + bottom - height) * 0.5f), 4);
	m_main_lay.view = CLAMP (MAIN_ROW_HEIGHT, (int)(bottom - 2) - (m_main_top + MAIN_TITLE_SPACE), m_main_lay.content);
	m_main_scroll = CLAMP (0, m_main_scroll, m_main_lay.content - m_main_lay.view);
}

// QVR: an item's top (menu y) as laid out and scrolled.
static int M_Main_ItemTop (int item)
{
	return m_main_top + MAIN_TITLE_SPACE + m_main_lay.y[item] - m_main_scroll;
}

// QVR: an item's height: a header's, a row's letters'.
static int M_Main_ItemHeight (int item)
{
	return M_Main_IsHeader (item) ? MAIN_HEADER_HEIGHT : MAIN_ROW_HEIGHT;
}

// QVR: whether an item shown is wholly in view (M_Main_Layout first).
static qboolean M_Main_InView (int item)
{
	return M_Main_Shown (item) && m_main_lay.y[item] >= m_main_scroll &&
		m_main_lay.y[item] + M_Main_ItemHeight (item) <= m_main_scroll + m_main_lay.view;
}

// QVR: scrolled to show an item (M_Main_Layout first): a section's first row with its header.
static void M_Main_ScrollTo (int item)
{
	int top = m_main_lay.y[item], bottom = top + M_Main_ItemHeight (item), s = m_main_section[item], i;

	if (s >= 0 && !M_Main_IsHeader (item))
	{
		for (i = m_main_headers[s] + 1; i < item && !M_Main_Shown (i); i++)
			;
		if (i == item)
			top = m_main_lay.y[m_main_headers[s]];
	}
	if (bottom > m_main_scroll + m_main_lay.view)
		m_main_scroll = bottom - m_main_lay.view;
	if (top < m_main_scroll)
		m_main_scroll = top;
	m_main_scroll = CLAMP (0, m_main_scroll, m_main_lay.content - m_main_lay.view);
}

// QVR: the cursor on an item shown: itself, else its section's header (folded), else the next item shown.
static void M_Main_Place (int item)
{
	int step, gap, i;

	if (!M_Main_Shown (item) && m_main_section[item] >= 0 && M_Main_Shown (m_main_headers[m_main_section[item]]))
		item = m_main_headers[m_main_section[item]];
	for (i = 0; i < MAIN_ITEMS && !M_Main_Shown (item); i++)
		item = (item + 1) % MAIN_ITEMS;
	m_main_cursor = item;
	M_Main_Layout (&step, &gap);
	M_Main_ScrollTo (m_main_cursor);
}

void M_Menu_Main_f (void)
{
	if (key_dest != key_menu || m_state != m_main) // QVR: when and from where it opened (M_Main_StartHub's line)
	{
		m_main_opened.time = realtime;
		m_main_opened.from = key_dest == key_menu ? (int) m_state : -1;
		m_main_opened.key = key_lastpress;
	}
	IN_DeactivateForMenu();
	key_dest = key_menu;
	m_state = m_main;
	m_entersound = true;

	// QVR: Continue (vr_continue.cpp): the saves looked at again; the cursor on it the first time it is offered, off it
	// when there is none (Singleplayer's first row)
	VR_ContinueRefresh ();
	m_main_autosaves = VR_AutosaveAny ();
	m_main_collapsed = (int) Cvar_VariableValue ("vr_menu_main_collapsed");
	M_Main_StepFolds (true); // QVR (mainmenu3): opened as it was left, no fold to watch
	if (M_Main_Shown (MAIN_CONTINUE) && !m_main_continue_offered)
	{
		m_main_continue_offered = true;
		m_main_cursor = MAIN_CONTINUE;
	}
	if (!M_Main_Offered (m_main_cursor) && (m_main_cursor == MAIN_CONTINUE || m_main_cursor == MAIN_LOADAUTOSAVE))
		m_main_cursor = MAIN_CAMPAIGNS;
	if (!M_Main_Offered (m_main_cursor) && m_main_cursor == MAIN_VRCALIBRATION) // (the headset taken off)
		m_main_cursor = MAIN_VRTUTORIAL;
	M_Main_Place (m_main_cursor);
}

// QVR (mainmenusect): the main menu opened on an item (Back from Single Player's and Multiplayer's pages: their rows
// are this menu's now), its section's header when folded.
static void M_Main_OpenAt (int item)
{
	M_Menu_Main_f ();
	M_Main_Place (item);
}

// QVR: each row's right end and bottom (menu x and y) as last drawn: M_ContentRightBelow (the corner's version box and
// update notice keep clear of them: vr_menubrand.cpp). A row not shown (or scrolled out of view): nothing.
static float m_main_row_right[MAIN_ITEMS], m_main_row_bottom[MAIN_ITEMS];

// QVR: the top (menu y) of the item shown under Continue (Load Autosave's, or the next section's header); 1e9 with none.
static float M_Main_NextRowTop (void)
{
	int i;

	for (i = MAIN_CONTINUE + 1; i < MAIN_ITEMS; i++)
		if (M_Main_Shown (i))
			return (float) M_Main_ItemTop (i);
	return 1e9f;
}

// QVR: Continue's save in two small lines right of its row (as far right as the canvas goes, or `limit`: the scrollbar),
// the row's right end moved to theirs (M_ContentRightBelow: the corner's version box keeps clear of them).
static void M_Main_DrawContinue (int row, float limit)
{
	drawtransform_t transform;
	float left, top, right, bottom;
	char title[96], detail[96];
	int x = (int) m_main_row_right[MAIN_CONTINUE] + 10, chars;

	VR_ContinueDescribe (title, sizeof (title), detail, sizeof (detail));
	{
		// menulayout3 (his item 29): the VR menu style's card, centred on the row, within the content column
		const float cardRight = VR_MenuDrawContinueCard ((float) x, (float) row + 10.f, title, detail, limit);
		if (cardRight > -1e8f)
		{
			m_main_row_right[MAIN_CONTINUE] = cardRight;
			return;
		}
	}
	Draw_GetCanvasTransform (CANVAS_MENU, &transform);
	Draw_GetTransformBounds (&transform, &left, &top, &right, &bottom);
	chars = (int) (q_min (right - 4, limit) - x) / 8;
	if (chars < 8)
		return;
	if ((int) strlen (title) > chars)
		title[chars] = 0;
	if ((int) strlen (detail) > chars)
		detail[chars] = 0;
	M_PrintWhite (x, row + 1, title);
	M_Print (x, row + 11, detail);
	m_main_row_right[MAIN_CONTINUE] = (float) (x + 8 * q_max ((int) strlen (title), (int) strlen (detail)));
}


// QVR: how far right of Quake's columns (left: negative) the rows, their cursor and a flat screen's banner are drawn,
// as M_Main_Draw last drew them (M_Main_Shift); and the rows' widest (from their left).
static int m_main_shift;
static float m_main_widest; // QVR: seat-shared: as m_main_shift

// QVR: a row's width as drawn (M_Main_DrawRow's right end from x): in the big letters (text), else the picture's or
// the mods' row's letters; a header's letters from 8 left of the rows. The selected row's highlight is this long
// (mainmenu3, his item 5: Setup's, a picture's row, was 16 a letter, short of the picture's letters).
static float M_Main_Width (int item, qboolean text)
{
	if (M_Main_IsHeader (item))
		return 8.f * (float) strlen (M_Main_Label (item)) - 8.f;
	if (text)
		return 1.f + VR_BigFont_WidthScaled (1.f, M_Main_Label (item));
	if (item == MAIN_QUIT || item == MAIN_OPTIONS)
		return (float) q_max (Draw_CachePic ("gfx/mainmenu.lmp")->width, 16 * (int) strlen (M_Main_Label (item)) + 2);
	if (item >= MAIN_SP_NEWGAME && item <= MAIN_SP_SAVE)
		return (float) Draw_CachePic ("gfx/sp_menu.lmp")->width;
	if (item >= MAIN_MP_JOIN && item <= MAIN_MP_NEWGAME)
		return (float) Draw_CachePic ("gfx/mp_menu.lmp")->width;
	return (float) (16 * (int) strlen (M_Main_Label (item)) + 2);
}

// QVR (mainmenu3, his item 5): the selected row's highlight from x0 to x1 (menu x), the rows from x: from the cursor's
// column to the letters' right end as drawn and a margin (their outline: Menu > Fonts), a header's to its rule's end.
static void M_Main_HighlightSpan (int item, int x, qboolean text, float ruleRight, float *x0, float *x1)
{
	*x0 = (float) (x - 22);
	*x1 = M_Main_IsHeader (item) ? ruleRight + 2.f : (float) x + M_Main_Width (item, text) + 6.f;
}

// QVR (mainmenucaret, his "Yes, fix both" 2026-12-05: the title cut, "The Slipgate Comp", where the menu scrolls): where
// Continue's save, right of its row from the rows' left x, would end whole (*full) and how far right it may go (*edge:
// the content column's or the canvas's right), as M_Main_DrawContinue draws it; false when Continue is not offered.
// m_main_continue_whole: whether the last draw had room for it whole (vr_menu_main_test).
static qboolean m_main_continue_whole; // QVR: seat-shared: the one main menu's

// MAIN_SCROLLBAR_ROOM: the scrollbar's column right of it (its x 10 right, its box 12 right of that, 2 spare).
#define MAIN_SCROLLBAR_ROOM 24.f

static qboolean M_Main_ContinueFit (int x, qboolean text, float *full, float *edge)
{
	drawtransform_t transform;
	float left, top, right, bottom;
	char title[96], detail[96];
	const float from = (float) x + M_Main_Width (MAIN_CONTINUE, text) + 10.f;

	if (!M_Main_Offered (MAIN_CONTINUE))
		return false;
	VR_ContinueDescribe (title, sizeof (title), detail, sizeof (detail));
	if (VR_MenuContinueCardFit (from, title, detail, full, edge))
		return true;
	Draw_GetCanvasTransform (CANVAS_MENU, &transform);
	Draw_GetTransformBounds (&transform, &left, &top, &right, &bottom);
	*full = from + 8.f * (float) q_max ((int) strlen (title), (int) strlen (detail));
	*edge = right - 4.f;
	return true;
}

// QVR: the main menu centred (the author's note: its rows sat right of the title, the menu looked misaligned): the rows
// from their cursor's column (Quake's 54) to the widest one's right end centred under the title (x 160), never right of
// Quake's place; no further left than x -54 (the VR menu style's corner buttons stand left of it: M_ContentLeft).
static int M_Main_Shift (qboolean text)
{
	float full, edge;
	int i, least = -54, shift;

	m_main_widest = 0.f;
	for (i = 0; i < MAIN_ITEMS; i++)
		if (M_Main_Offered (i)) // (folding a section moves nothing across)
			m_main_widest = q_max (m_main_widest, M_Main_Width (i, text));
	shift = CLAMP (least, Q_rint (160.f - (54.f + 72.f + m_main_widest) * 0.5f), 0);
	// QVR (mainmenucaret): further left, as far as that allows, where Continue's save would not fit whole right of its
	// row with a scrollbar's column after it (kept whether it scrolls or not: folding a section moves nothing across)
	if (M_Main_Offered (MAIN_CONTINUE) && M_Main_ContinueFit (72 + shift, text, &full, &edge) &&
		full + MAIN_SCROLLBAR_ROOM > edge)
		shift = q_min (shift, q_max (least, shift - (int) ceil (full + MAIN_SCROLLBAR_ROOM - edge)));
	return shift;
}

// QVR (mainmenusect): a section's header at y: its caret in the cursor's column, its name in small capitals, a red rule
// under it to `right`; brighter when selected. The caret (mainmenucaret, his "Yes, fix both" 2026-12-05) as his mockup
// draws it: a filled triangle pointing right, as tall as the name's capitals and nearly as wide (11 by 12 of the
// mockup's pixels), centred on them, on every header, open or folded (a folded section shows by its rows gone: the
// mockup has no other caret).
static void M_Main_DrawHeader (int item, int x, int y, float right, qboolean selected)
{
	const float cx = (float) (x - 17), cy = (float) y + 5.5f;
	const float caret[8] = {cx, cy - 3.25f, cx + 6.f, cy, cx + 6.f, cy, cx, cy + 3.25f};

	Draw_FillQuad (caret, selected ? m_main_header_text : m_main_red, 1.f);
	if (selected)
		Draw_PushCanvasColor (1.f, 0.92f, 0.90f, 1.f);
	else
		Draw_PushCanvasColor (m_main_header_text[0], m_main_header_text[1], m_main_header_text[2], 1.f);
	M_PrintWhite (x - 6, y + 2, M_Main_Label (item));
	Draw_PopCanvasColor ();
	Draw_FillEx ((float) (x - 6), (float) y + 12.f, right - (float) (x - 6), 1.f, m_main_red, 0.95f);
}

// QVR: a row's letters at y: in the big letters (text), else the picture's rows (their Help row left out) and the
// others in the mods' fallback row's letters. Its right end.
static float M_Main_DrawRow (int item, int x, int y, qboolean text)
{
	qpic_t *p;

	if (text)
		return x + 1.f + VR_BigFont_DrawScaled (x + 1, y, 1.f, M_Main_Label (item));
	switch (item)
	{
	case MAIN_OPTIONS:
		p = Draw_CachePic ("gfx/mainmenu.lmp");
		M_DrawSubpic (x, y, p, 0, 40, p->width, 20);
		break;
	case MAIN_QUIT:
		p = Draw_CachePic ("gfx/mainmenu.lmp");
		M_DrawSubpic (x, y, p, 0, 80, p->width, p->height - 80);
		break;
	case MAIN_SP_NEWGAME:
	case MAIN_SP_LOAD:
	case MAIN_SP_SAVE:
		p = Draw_CachePic ("gfx/sp_menu.lmp");
		M_DrawSubpic (x, y, p, 0, 20 * (item - MAIN_SP_NEWGAME), p->width, 20);
		return (float) (x + p->width);
	case MAIN_MP_JOIN:
	case MAIN_MP_NEWGAME:
		p = Draw_CachePic ("gfx/mp_menu.lmp");
		M_DrawSubpic (x, y, p, 0, 20 * (item - MAIN_MP_JOIN), p->width, 20);
		return (float) (x + p->width);
	default:
		{
			char upper[32];
			int i;
			for (i = 0; M_Main_Label (item)[i] && i < (int) sizeof (upper) - 1; i++)
				upper[i] = M_Main_Label (item)[i] >= 'a' && M_Main_Label (item)[i] <= 'z' ? (char) (M_Main_Label (item)[i] - 'a' + 'A') : M_Main_Label (item)[i];
			upper[i] = 0;
			M_PrintEx (x + 2, y + 1, 16, upper);
		}
		break;
	}
	return x + M_Main_Width (item, false);
}

// QVR: the scrollbar's column (menu x) right of the rows, as M_Main_Draw last drew it.
static int m_main_scrollbar_x; // QVR: seat-shared: the one main menu's

// QVR (mainmenu3): whether the last draw wrote the rows in the big letters (his item 1), and each row's letters' right
// end as drawn (-1e9: not drawn; vr_menu_main_test: the highlight covers them).
static qboolean m_main_text; // QVR: seat-shared: the one main menu's
static float m_main_text_right[MAIN_ITEMS]; // QVR: seat-shared: the one main menu's

// QVR (menufix1205): what the last draw clipped a folding or opening section's rows to: each row's clip top (menu y;
// 1e9: drawn unclipped or not drawn), and the selected row's highlight and cursor's (1e9 the same; -1e9 not drawn)
// (vr_menu_main_test: never above the section's header's rule).
static float m_main_clip_top[MAIN_ITEMS]; // QVR: seat-shared: the one main menu's
static float m_main_cursor_clip_top; // QVR: seat-shared: the one main menu's

// QVR (menufix1205, his "Clip folding rows to below their header in every look" of 2026-12-05): an item of a folding
// or opening section is cut at its header's foot (under its rule) and at its rows' room's end (they slide under the
// next section's header, never over it), its fade as the pages' rows. 0: not folding (drawn as it is); 1: clipped
// (Draw_SetClipRect; M_Main_FoldClipEnd after it); -1: nothing of it shows. Its rows, and the selected row's highlight
// bar and spinning cursor (opening, the cursor may be on a row still sliding out from under the header: they showed
// above the rule for an instant).
static int M_Main_FoldClipBegin (int item, float left, float right, int viewTop, int viewBottom, float *clipTop)
{
	const int s = m_main_section[item];
	float top, bottom, fade;

	*clipTop = 1e9f;
	if (s < 0 || M_Main_IsHeader (item) || !M_Main_Folding (s))
		return 0;
	top = (float) q_max (viewTop, M_Main_ItemTop (m_main_headers[s]) + MAIN_HEADER_HEIGHT);
	bottom = (float) q_min (viewBottom, m_main_top + MAIN_TITLE_SPACE + m_main_lay.sectEnd[s] - m_main_scroll);
	fade = VR_MenuFoldFade (M_Main_Open (item));
	if (fade <= 0.f || bottom <= top)
		return -1;
	*clipTop = top;
	Draw_SetClipRect (left, top, right - left, bottom - top);
	Draw_PushCanvasColor (1.f, 1.f, 1.f, fade);
	return 1;
}

static void M_Main_FoldClipEnd (float left, float right, int viewTop, qboolean scrolls)
{
	Draw_PopCanvasColor ();
	if (scrolls)
		Draw_SetClipRect (left, (float) viewTop, right - left, (float) m_main_lay.view);
	else
		Draw_ResetClipping ();
}

void M_Main_Draw (void)
{
	drawtransform_t transform;
	float left, top, right, bottom, ruleRight, full, edge; // QVR: ruleRight, full, edge
	int i, step, gap, x, viewTop, viewBottom, y; // QVR: i, step, gap, x, viewTop, viewBottom, y
	qboolean text, scrolls; // QVR: the rows as text (VR_BigFont_Draw); more than the view holds

	// QVR: the rows as text in the picture's letters when the pictures give every one (a mod's own pictures may not):
	// else the picture's rows, the others in the mods' fallback row's letters.
	text = true;
	for (i = 0; i < MAIN_ITEMS; i++)
		if (M_Main_Offered (i) && !M_Main_IsHeader (i) && !VR_BigFont_CanDraw (M_Main_Label (i)))
			text = false;

	m_main_text = text;

	m_main_collapsed = (int) Cvar_VariableValue ("vr_menu_main_collapsed");
	M_Main_StepFolds (false); // QVR (mainmenu3): a fold or opening under way moved on
	M_Main_Layout (&step, &gap);
	if (!M_Main_Shown (m_main_cursor)) // QVR: its section folded from the console (vr_menu_main_collapsed): its header
		M_Main_Place (m_main_cursor);
	m_main_shift = M_Main_Shift (text); // QVR: (room for Continue's save: M_Main_ContinueFit)
	x = 72 + m_main_shift; // QVR: the rows' left (Quake's 72), centred
	viewTop = m_main_top + MAIN_TITLE_SPACE;
	viewBottom = viewTop + m_main_lay.view;
	scrolls = m_main_lay.content > m_main_lay.view;
	ruleRight = x + m_main_widest + 4.f;
	m_main_scrollbar_x = (int) ruleRight + 10;
	m_main_continue_whole = true;
	if (M_Main_Shown (MAIN_CONTINUE) && M_Main_ContinueFit (x, text, &full, &edge))
	{
		// QVR (mainmenucaret): the scrollbar right of Continue's save where that is wider than the rows (it stood
		// between them: the title was cut short of it), within the canvas (M_Main_Shift made room where it could)
		if (scrolls)
			m_main_scrollbar_x = q_max (m_main_scrollbar_x, q_min ((int) ceil (full) + 10, (int) edge - 8));
		m_main_continue_whole = full <= q_min (edge, scrolls ? (float) (m_main_scrollbar_x - 6) : 1e9f) + 0.5f;
	}

	// QVR (menulayout3, his item 22): no vanilla title plaque ("MAIN")

	Draw_GetCanvasTransform (CANVAS_MENU, &transform);
	Draw_GetTransformBounds (&transform, &left, &top, &right, &bottom);
	if (scrolls) // QVR: the rows cut at the view's ends
		Draw_SetClipRect (left, (float) viewTop, right - left, (float) m_main_lay.view);

	for (i = 0; i < MAIN_ITEMS; i++)
	{
		m_main_row_right[i] = -1e9f;
		m_main_row_bottom[i] = -1e9f;
		m_main_text_right[i] = -1e9f;
		m_main_clip_top[i] = 1e9f;
	}
	m_main_cursor_clip_top = -1e9f;
	if (M_Main_Shown (m_main_cursor)) // QVR: Menu Look: a soft bar behind the selected row
	{
		float x0, x1, clipTop;
		const int clip = M_Main_FoldClipBegin (m_main_cursor, left, right, viewTop, viewBottom, &clipTop); // QVR (menufix1205)
		y = M_Main_ItemTop (m_main_cursor);
		M_Main_HighlightSpan (m_main_cursor, x, text, ruleRight, &x0, &x1);
		if (clip >= 0)
		{
			m_main_cursor_clip_top = clipTop;
			if (M_Main_IsHeader (m_main_cursor))
				VR_MenuDrawBigHighlight (x0, x1, y + 6.f, 7.f);
			else
				VR_MenuDrawBigHighlight (x0, x1, y + 10.f, 11.f);
		}
		if (clip > 0)
			M_Main_FoldClipEnd (left, right, viewTop, scrolls);
	}
	for (i = 0; i < MAIN_ITEMS; i++)
	{
		int folding;
		if (!M_Main_Drawn (i))
			continue;
		y = M_Main_ItemTop (i);
		if (y + M_Main_ItemHeight (i) <= viewTop || y >= viewBottom)
			continue; // (scrolled out of view)
		// QVR (mainmenu3, his item 4): a folding or opening section's rows fade as the pages' do, cut at its header and
		// at its rows' room's end (M_Main_FoldClipBegin)
		folding = M_Main_FoldClipBegin (i, left, right, viewTop, viewBottom, &m_main_clip_top[i]);
		if (folding < 0)
			continue;
		if (M_Main_IsHeader (i))
		{
			M_Main_DrawHeader (i, x, y, ruleRight, i == m_main_cursor && !VR_MenuSideFocus ());
			m_main_row_right[i] = ruleRight;
		}
		else
			m_main_row_right[i] = m_main_text_right[i] = M_Main_DrawRow (i, x, y, text);
		if (i == MAIN_SP_SAVE && VR_HostsWorld () && VR_RunIronman ()) // QVR: the run's Ironman: Save greyed (as Single Player's was)
			Draw_Fill (x - 2, y - 1, (int) M_Main_Width (i, text) + 4, 20, 0, 0.7f);
		m_main_row_bottom[i] = (float) q_min (y + M_Main_ItemHeight (i), viewBottom);
		// QVR: Continue's save beside it, small: its map, its campaign and when (vr_continue.cpp)
		if (i == MAIN_CONTINUE)
			M_Main_DrawContinue (y, scrolls ? (float) (m_main_scrollbar_x - 6) : 1e9f);
		if (folding > 0)
			M_Main_FoldClipEnd (left, right, viewTop, scrolls);
	}

	if (!VR_MenuSideFocus () && M_Main_Shown (m_main_cursor) && !M_Main_IsHeader (m_main_cursor))
	{
		float clipTop;
		const int clip = M_Main_FoldClipBegin (m_main_cursor, left, right, viewTop, viewBottom, &clipTop); // QVR (menufix1205)
		if (clip >= 0)
			M_DrawQuakeCursor (x - 18, M_Main_ItemTop (m_main_cursor));
		if (clip > 0)
			M_Main_FoldClipEnd (left, right, viewTop, scrolls);
	}

	if (scrolls)
	{
		// QVR: the scrollbar right of the rows, as the lists' (M_List_DrawScrollbar): its thumb as long as the view
		// is of the whole, 8 a line
		const int sbx = m_main_scrollbar_x, lines = q_max (2, (m_main_lay.view * m_main_lay.view / m_main_lay.content + 4) / 8);
		const int thumbTop = (int) ((float) m_main_scroll / (float) (m_main_lay.content - m_main_lay.view) *
			(float) (m_main_lay.view - 8 * lines) + 0.5f);
		Draw_ResetClipping ();
		VR_MenuScrollbarState (m_mousex >= sbx - 8 && m_mousex < sbx + 12 && m_mousey >= viewTop && m_mousey < viewBottom,
			viewTop, viewBottom);
		M_DrawTextBox (sbx - 4, viewTop + thumbTop - 4, 0, lines - 1);
		for (i = 0; i < MAIN_ITEMS; i++) // (the bar's column the rows', for what keeps clear of them)
			if (m_main_row_bottom[i] > -1e8f)
				m_main_row_right[i] = q_max (m_main_row_right[i], (float) (sbx + 12));
	}
}

// QVR: the main menu's rows' left and right ends as last drawn (menu x: from their cursor's column), for menu_vr pos.
void M_Main_RowsExtent (float *left, float *right)
{
	int i;

	*left = 54.f + m_main_shift;
	*right = -1e9f;
	for (i = 0; i < MAIN_ITEMS; i++)
		if (m_main_row_bottom[i] > -1e8f && i != MAIN_CONTINUE)
			*right = q_max (*right, m_main_row_right[i]);
}

// QVR: the main menu's top (the title's) and its last row's bottom as last drawn, and the canvas's top and bottom (menu
// y), for menu_vr pos.
void M_Main_RowsSpan (float *top, float *bottom, float *canvasTop, float *canvasBottom)
{
	drawtransform_t transform;
	float left, right;
	int i;

	*top = (float) m_main_top;
	*bottom = -1e9f;
	for (i = 0; i < MAIN_ITEMS; i++)
		*bottom = q_max (*bottom, m_main_row_bottom[i]);
	Draw_GetCanvasTransform (CANVAS_MENU, &transform);
	Draw_GetTransformBounds (&transform, &left, canvasTop, &right, canvasBottom);
}

// QVR: Continue's row's top and the next item's (Load Autosave's, or the next section's header) top (menu y), for
// vr_menu_layout_test (menulayout4: the Continue card clear of the row below). False without a Continue row.
qboolean M_Main_ContinueRows (float *top, float *nextTop)
{
	int step, gap;

	if (!M_Main_Shown (MAIN_CONTINUE))
		return false;
	M_Main_Layout (&step, &gap);
	*top = (float) M_Main_ItemTop (MAIN_CONTINUE);
	*nextTop = M_Main_NextRowTop ();
	return true;
}

// QVR (highlights): what the Update highlights panel keeps clear of (vr_updatepanel.cpp): the rows' right end (menu x: the
// longest's, their rules' and highlight's, the scrollbar's), and Continue's card (its right end, its top and bottom;
// right -1e9 without one). From the layout, not what is in view: the panel stays put while the rows scroll.
void M_Main_PanelRoom (float *rowsRight, float *cardRight, float *cardTop, float *cardBottom)
{
	const int continueTop = m_main_top + MAIN_TITLE_SPACE + m_main_lay.y[MAIN_CONTINUE];

	*rowsRight = (float) (72 + m_main_shift) + m_main_widest + 8.f;
	if (m_main_lay.content > m_main_lay.view)
		*rowsRight = q_max (*rowsRight, (float) (m_main_scrollbar_x + 12));
	*cardRight = m_main_row_right[MAIN_CONTINUE];
	*cardTop = (float) continueTop;
	*cardBottom = (float) (continueTop + MAIN_ROW_HEIGHT);
}

// QVR: the cursor to the next item shown up (-1) or down (1), round the ends; scrolled into view.
static void M_Main_MoveCursor (int dir)
{
	int i, step, gap;

	for (i = 0; i < MAIN_ITEMS; i++)
	{
		m_main_cursor = (m_main_cursor + dir + MAIN_ITEMS) % MAIN_ITEMS;
		if (M_Main_Shown (m_main_cursor))
			break;
	}
	M_Main_Layout (&step, &gap);
	M_Main_ScrollTo (m_main_cursor);
}

// QVR (mainmenusect): a section folded (fold true) or opened, remembered (vr_menu_main_collapsed); the cursor on its
// header when it folds.
static void M_Main_Fold (int section, qboolean fold)
{
	if (section < 0 || M_Main_Folded (section) == fold)
		return;
	m_main_collapsed ^= 1 << section;
	Cvar_SetValue ("vr_menu_main_collapsed", (float) m_main_collapsed);
	M_ThrottledSound ("misc/menu1.wav");
	M_Main_Place (fold ? m_main_headers[section] : m_main_cursor);
}

// QVR: the cursor scrolled out of view onto the nearest item wholly in view (the first below it, else the last).
static void M_Main_CursorIntoView (void)
{
	int i, best = -1;

	if (M_Main_InView (m_main_cursor))
		return;
	for (i = 0; i < MAIN_ITEMS; i++)
		if (M_Main_InView (i) && (best < 0 || i < m_main_cursor))
			best = i;
	if (best >= 0)
		m_main_cursor = best;
}

// QVR: the main menu scrolled by `rows` rows (the wheel, the VR stick: M_ScrollList), the cursor kept in view; 0 rows:
// only whether it can. False when it all fits.
qboolean M_Main_Scroll (int rows)
{
	int step, gap;

	M_Main_Layout (&step, &gap);
	if (m_main_lay.content <= m_main_lay.view)
		return false;
	if (!rows)
		return true;
	m_main_scroll = CLAMP (0, m_main_scroll + rows * step, m_main_lay.content - m_main_lay.view);
	M_Main_CursorIntoView ();
	return true;
}

// QVR: VR Calibration's confirmed: the menu closed, the calibration room (vr_setup.hpp).
static void M_Main_StartCalibration (void)
{
	IN_Activate ();
	key_dest = key_game;
	m_state = m_none;
	Cbuf_InsertText ("vr_setup\n"); // before anything queued (a test script's next commands)
}

// QVR: VR Tutorial's and VR Hub's confirmed: the menu closed, the map started (its command queued: vr_menu.cpp).
static void M_Main_StartTutorial (void)
{
	IN_Activate ();
	key_dest = key_game;
	m_state = m_none;
	VR_StartTutorial ();
}

// QVR: Continue's (confirmed when a game was running): the menu closed, the save loaded (its campaign first).
static void M_Main_Continue (void)
{
	IN_Activate ();
	key_dest = key_game;
	m_state = m_none;
	VR_ContinueStart ();
}

static void M_Main_StartHub (void)
{
	IN_Activate ();
	key_dest = key_game;
	m_state = m_none;
	Con_Printf ("[skipnotify]VR Hub: the main menu opened %.1f s ago (from %s, after key %s); VR Hub chosen by %s %.1f s ago "
		"(the mouse at %.0f %.0f), confirmed by %s\n", realtime - m_main_opened.time,
		m_main_opened.from < 0 ? "the game" : va ("menu %d", m_main_opened.from), Key_KeynumToString (m_main_opened.key),
		Key_KeynumToString (m_main_opened.rowkey), realtime - m_main_opened.rowtime, m_main_opened.laserx,
		m_main_opened.lasery, Key_KeynumToString (key_lastpress));
	VR_StartHub ();
}

void M_Main_Key (int key)
{
	int step, gap, viewTop;

	switch (key)
	{
	case K_ESCAPE:
	case K_BBUTTON:
	case K_MOUSE4:
	case K_MOUSE2:
		IN_Activate();
		key_dest = key_game;
		m_state = m_none;
		break;

	case K_DOWNARROW:
		M_ThrottledSound ("misc/menu1.wav");
		M_Main_MoveCursor (1); // QVR: past a row not shown (a folded section's)
		break;

	case K_UPARROW:
		M_ThrottledSound ("misc/menu1.wav");
		M_Main_MoveCursor (-1);
		break;

	// QVR BEGIN (mainmenusect): Left folds the selected item's section, Right opens a folded one's (a gamepad's d-pad)
	case K_LEFTARROW:
		M_Main_Fold (m_main_section[m_main_cursor], true);
		break;

	case K_RIGHTARROW:
		if (!M_Main_Folded (m_main_section[m_main_cursor]) && // QVR (highlights): nothing to open: to the panel's cards
			VR_UpdatePanelFocus ((float) M_Main_ItemTop (m_main_cursor) + MAIN_ROW_HEIGHT * 0.5f))
			break;
		M_Main_Fold (m_main_section[m_main_cursor], false);
		break;

	case K_MWHEELUP: // QVR: the wheel scrolls it when it does not fit (vr_menu_wheel_scroll)
	case K_MWHEELDOWN:
		M_Main_Layout (&step, &gap);
		{
			const int rows = VR_MenuWheelRows (m_main_lay.view / step) > 0 ? VR_MenuWheelRows (m_main_lay.view / step) : 3;
			M_Main_Scroll (key == K_MWHEELUP ? -rows : rows);
		}
		break;
	// QVR END

	case K_ENTER:
	case K_KP_ENTER:
	case K_ABUTTON:
	case K_MOUSE1:
		// QVR BEGIN (mainmenusect): a click in the scrollbar's column scrolls there (its thumb's middle to the mouse)
		M_Main_Layout (&step, &gap);
		viewTop = m_main_top + MAIN_TITLE_SPACE;
		if (key == K_MOUSE1 && m_main_lay.content > m_main_lay.view && m_mousex >= m_main_scrollbar_x - 8 &&
			m_mousex < m_main_scrollbar_x + 12 && m_mousey >= viewTop && m_mousey < viewTop + m_main_lay.view)
		{
			const float half = (float) m_main_lay.view * m_main_lay.view / m_main_lay.content * 0.5f;
			const float t = ((float) (m_mousey - viewTop) - half) / q_max (1.f, (float) m_main_lay.view - 2.f * half);
			m_main_scroll = CLAMP (0, Q_rint (t * (m_main_lay.content - m_main_lay.view)), m_main_lay.content - m_main_lay.view);
			M_Main_CursorIntoView ();
			break;
		}
		if (M_Main_IsHeader (m_main_cursor)) // a header folds or opens its section
		{
			M_Main_Fold (m_main_section[m_main_cursor], !M_Main_Folded (m_main_section[m_main_cursor]));
			break;
		}
		// QVR END
		m_entersound = true;

		switch (m_main_cursor)
		{
		case MAIN_CONTINUE: // QVR: the newest save (vr_continue.cpp); confirmed when a campaign's game is running
			if (VR_HostsWorld () && VR_AutosaveAllowed (VR_HostMapName ())) // (a campaign's map: not the hub, the tutorial...)
			{
				char title[96], detail[96];
				VR_ContinueDescribe (title, sizeof (title), detail, sizeof (detail));
				M_Confirm (va ("Continue from your last save?\n\nThe game in progress ends: you go to\n%s\n%s.", title, detail), 0.f, M_Main_Continue);
			}
			else
				M_Main_Continue ();
			break;

		case MAIN_LOADAUTOSAVE: // QVR: the rotating autosaves, newest first
			M_Menu_Autosaves_f ();
			break;

		case MAIN_VRCALIBRATION: // QVR: the calibration room (vr_setup)
			M_Confirm (VR_HostsWorld ()
				? "Start VR Calibration?\n\nThe game in progress ends: you go\nto the calibration room, and the\ncalibration starts by itself."
				: "Start VR Calibration?\n\nYou go to the calibration room, and\nthe calibration starts by itself:\nyour height, then your body.", 0.f, M_Main_StartCalibration);
			break;

		case MAIN_VRTUTORIAL: // QVR: the tutorial, as the Play page's Tutorial (VR_StartTutorial)
			M_Confirm (VR_HostsWorld ()
				? "Start the VR Tutorial?\n\nThe game in progress ends: you go\nto the tutorial's first lesson."
				: "Start the VR Tutorial?\n\nLessons on playing Quake in VR,\none after another.", 0.f, M_Main_StartTutorial);
			break;

		case MAIN_VRHUB: // QVR: the hub, as the Play page's VR Hub (VR_StartHub)
			m_main_opened.rowkey = key;
			m_main_opened.rowtime = realtime;
			m_main_opened.laserx = m_mousex;
			m_main_opened.lasery = m_mousey;
			M_Confirm (VR_HostsWorld ()
				? "Go to the VR Hub?\n\nThe game in progress ends: you go\nto the hub, where Quake VR starts."
				: "Go to the VR Hub?\n\nWhere Quake VR starts.", 0.f, M_Main_StartHub);
			break;

		case MAIN_CAMPAIGNS: // QVR: the official campaigns' page; Back from it to this menu
			VR_OpenCampaignSelector ();
			break;

		case MAIN_SP_NEWGAME: // QVR (mainmenusect): Single Player's rows, as its page did them (Back: here)
		case MAIN_SP_LOAD:
		case MAIN_SP_SAVE:
			m_singleplayer_cursor = m_main_cursor - MAIN_SP_NEWGAME;
			M_SinglePlayer_Key (K_ENTER);
			break;

		case MAIN_MP_JOIN: // QVR (mainmenusect): Multiplayer's rows, as its page did them (Back: here)
		case MAIN_MP_NEWGAME:
		case MAIN_MP_COOP:
		case MAIN_MP_APPEARANCE:
		case MAIN_MP_SPLITSCREEN:
			m_multiplayer_cursor = m_main_cursor - MAIN_MP_JOIN;
			M_MultiPlayer_Key (K_ENTER);
			break;

		case MAIN_MAPLIBRARY: // QVR
			VR_OpenMapLibrary ();
			break;

		case MAIN_PLAYCUSTOM: // QVR: Ironwail's Levels; Back from them to this menu
			M_Menu_LevelsFrom ();
			break;

		case MAIN_OPTIONS: // QVR: menumerge: the merged Options (the VR menu's root page); Back from it to this menu
			VR_Menu_OpenFromMain (0);
			break;

		case MAIN_VRADVANCED: // QVR
			VR_Menu_OpenFromMain (1);
			break;

		case MAIN_QUIT:
			M_Menu_Quit_f ();
			break;
		}
	}
}

// QVR: the item under the mouse (the laser's spot in the headset): each row from its top down a step, each header its
// height; in a gap between them, above the rows, below them or outside the view, the item selected stays.
void M_Main_Mousemove (float cx, float cy)
{
	int prev = m_main_cursor;
	int i, y, step, gap, viewTop;

	M_Main_Layout (&step, &gap);
	viewTop = m_main_top + MAIN_TITLE_SPACE;
	if (cy < viewTop || cy >= viewTop + m_main_lay.view)
		return;
	for (i = 0; i < MAIN_ITEMS; i++)
	{
		if (!M_Main_Shown (i))
			continue;
		y = M_Main_ItemTop (i);
		if (cy >= y && cy < y + (M_Main_IsHeader (i) ? MAIN_HEADER_HEIGHT : step))
			m_main_cursor = i;
	}
	if (m_main_cursor != prev)
		M_MouseSound ("misc/menu1.wav");
}

/*
================
vr_menu_main_test -- QVR (mainmenusect; Debug > Tests; archive/ROUND26.md, "mainmenusect")

The main menu's sections: the mockup's order (headers and rows), all open by default; a header's Enter (the keyboard),
A (a gamepad) and click (the mouse: M_Main_Mousemove onto it) fold and open its section, remembered in an archived
vr_menu_main_collapsed; Left and Right too; the arrows skip a folded section's rows; the cursor kept in view (it
scrolls where it does not fit); Single Player's Load and Multiplayer's Player Appearance opened from their rows, Back to them; a
folded section's rows not drawn; with a save, Continue's drawn whole (mainmenucaret: its title was cut where the menu
scrolls). mainmenu3: every row in the big letters, Quit in Settings & Custom Content (folded with it), each row's
highlight covering its letters; a fold from the console animated (a frame mid-fold with its rows drawn) and ended within
vr_menu_fold_time; the menu closed and reopened still folded, at once. menufix1205: every folding or opening row
drawn clipped from under its header's rule; both opened again, Down onto Select Campaign while it slides out: its
highlight and cursor clipped the same. Phases (each queues the next): start, open, loaded, folding (each frame until the
fold ends), folded, reopened, openkey, opening (each frame). vr_menu_main_collapsed is put back. Ends with
"main_menu_sections: N passed, M failed".
================
*/
static struct
{
	int passed, failed;
	float collapsed; // vr_menu_main_collapsed before it
	double foldStart; // mainmenu3: when the console folded two sections
	int foldFrames; // the frames the fold took
	qboolean midFold; // a frame seen mid-fold, its rows drawn
	int clipRows, clipBad; // menufix1205: folding or opening rows drawn clipped; of them, clipped above their header's rule
	int openFrames, cursorSliding, cursorBad; // the frames the opening took; the cursor on a sliding row; drawn unclipped
} m_main_test; // QVR: seat-shared: a console test's tally, run from one console

// QVR (menufix1205): the last draw's folding or opening rows: each clipped from under its header's rule (its foot,
// y + 13: M_Main_DrawHeader) down, never above it.
static void M_Main_TestClips (void)
{
	int i;

	for (i = 0; i < MAIN_ITEMS; i++)
	{
		if (m_main_clip_top[i] > 1e8f || m_main_section[i] < 0)
			continue;
		m_main_test.clipRows++;
		if (m_main_clip_top[i] < (float) (M_Main_ItemTop (m_main_headers[m_main_section[i]]) + 13))
		{
			m_main_test.clipBad++;
			Con_Printf ("main_menu_sections: \"%s\" clipped from %.1f, its header's rule at %d\n", M_Main_Label (i),
				m_main_clip_top[i], M_Main_ItemTop (m_main_headers[m_main_section[i]]) + 12);
		}
	}
}

static void M_Main_Check (qboolean ok, const char *what)
{
	if (ok)
		m_main_test.passed++;
	else
	{
		m_main_test.failed++;
		Con_Printf ("main_menu_sections: FAIL %s\n", what);
	}
}

// QVR: an item's middle (menu y) as laid out now, for the mouse.
static float M_Main_TestMiddle (int item)
{
	int step, gap;

	M_Main_Layout (&step, &gap);
	return (float) M_Main_ItemTop (item) + (float) (M_Main_IsHeader (item) ? MAIN_HEADER_HEIGHT : step) * 0.5f;
}

// QVR: the mockup's order: each section's header, then its rows (those offered everywhere)
static const int m_main_test_order[] = {MAIN_HDR_FIRST, MAIN_VRTUTORIAL, MAIN_VRHUB, MAIN_HDR_SINGLE, MAIN_CAMPAIGNS,
	MAIN_SP_NEWGAME, MAIN_SP_LOAD, MAIN_SP_SAVE, MAIN_HDR_MULTI, MAIN_MP_JOIN, MAIN_MP_NEWGAME, MAIN_MP_COOP, MAIN_MP_APPEARANCE, MAIN_MP_SPLITSCREEN,
	MAIN_HDR_SETTINGS, MAIN_OPTIONS, MAIN_VRADVANCED, MAIN_MAPLIBRARY, MAIN_PLAYCUSTOM, MAIN_QUIT};

static void M_Main_TestOpen (void)
{
	int i, n = 0, shown = 0, prevY = -1, step, gap;
	qboolean ordered = true;
	cvar_t *var = Cvar_FindVar ("vr_menu_main_collapsed");

	M_Main_Check (key_dest == key_menu && m_state == m_main, "the main menu shown");
	M_Main_Check (var && (var->flags & CVAR_ARCHIVE) && m_main_collapsed == 0, "vr_menu_main_collapsed archived, 0: all open");
	for (i = 0; i < (int) Q_COUNTOF (m_main_test_order); i++)
		ordered = ordered && M_Main_Offered (m_main_test_order[i]);
	M_Main_Layout (&step, &gap);
	for (i = 0; i < MAIN_ITEMS; i++)
	{
		if (!M_Main_Shown (i))
			continue;
		shown++;
		ordered = ordered && m_main_lay.y[i] > prevY;
		prevY = m_main_lay.y[i];
		Con_Printf ("main_menu_sections: %s \"%s\" at %d\n", M_Main_IsHeader (i) ? "header" : "row", M_Main_Label (i),
			m_main_lay.y[i]);
	}
	M_Main_Check (ordered, "every section and row of the mockup offered, in its order, top to bottom");
	for (i = 0; i < MAIN_ITEMS; i++)
		n += M_Main_Offered (i) && !M_Main_Shown (i);
	M_Main_Check (n == 0, "all open by default");
	Con_Printf ("main_menu_sections: %d shown, %d tall, %d in view (rows %d apart, gaps %d)\n", shown,
		m_main_lay.content, m_main_lay.view, step, gap);
	M_Main_Check (m_main_row_bottom[m_main_cursor] > -1e8f, "the selected item drawn (in view)");

	// mainmenu3: every row in the big letters (his item 1: New Game's N and Join a Game's J were missing, every row fell
	// back); Quit Settings & Custom Content's last (item 2); each row's highlight covers its letters as drawn (item 5)
	for (i = 0; i < MAIN_ITEMS; i++)
		if (M_Main_Offered (i) && !M_Main_IsHeader (i) && !VR_BigFont_CanDraw (M_Main_Label (i)))
			Con_Printf ("main_menu_sections: \"%s\" not in the big letters\n", M_Main_Label (i));
	M_Main_Check (m_main_text, "every row drawn in the big letters (none in the pictures or the console's letters)");
	M_Main_Check (m_main_section[MAIN_QUIT] == MAIN_SECT_SETTINGS && m_main_lay.y[MAIN_QUIT] > m_main_lay.y[MAIN_PLAYCUSTOM] &&
		m_main_lay.y[MAIN_QUIT] - m_main_lay.y[MAIN_PLAYCUSTOM] <= step + gap / 2,
		va ("Quit in Settings & Custom Content, after Play Custom Map (%d below it)", m_main_lay.y[MAIN_QUIT] - m_main_lay.y[MAIN_PLAYCUSTOM]));
	{
		int checked = 0, short_ = 0;
		for (i = 0; i < MAIN_ITEMS; i++)
		{
			float x0, x1;
			if (m_main_text_right[i] < -1e8f)
				continue;
			M_Main_HighlightSpan (i, 72 + m_main_shift, m_main_text, 0.f, &x0, &x1);
			checked++;
			if (x0 > (float) (72 + m_main_shift - 18) || x1 < m_main_text_right[i] + 2.f)
			{
				short_++;
				Con_Printf ("main_menu_sections: \"%s\" highlight %.0f..%.0f, its letters to %.0f\n", M_Main_Label (i), x0, x1,
					m_main_text_right[i]);
			}
		}
		M_Main_Check (checked > 0 && short_ == 0, va ("every row's highlight covers its letters and their outline (%d rows)", checked));
	}
	if (M_Main_Shown (MAIN_CONTINUE)) // (mainmenucaret: with a save; its title was cut where the menu scrolls)
	{
		char title[96], detail[96];
		VR_ContinueDescribe (title, sizeof (title), detail, sizeof (detail));
		Con_Printf ("main_menu_sections: Continue's save \"%s\" (rows from %d, its end %.0f, scrollbar %d)\n", title,
			72 + m_main_shift, m_main_row_right[MAIN_CONTINUE], m_main_lay.content > m_main_lay.view ? m_main_scrollbar_x : -1);
		M_Main_Check (m_main_continue_whole && m_main_row_right[MAIN_CONTINUE] > -1e8f, "Continue's save drawn whole (its title not cut)");
	}

	// the keyboard: Enter on Singleplayer's header folds it, Down skips its rows, Up back, Enter opens it
	M_Main_Place (MAIN_HDR_SINGLE);
	M_Keydown (K_ENTER, false);
	M_Main_Check (M_Main_Folded (MAIN_SECT_SINGLE) && Cvar_VariableValue ("vr_menu_main_collapsed") == 4.f &&
		m_main_cursor == MAIN_HDR_SINGLE && !M_Main_Shown (MAIN_SP_LOAD), "Enter on Singleplayer's header folds it (vr_menu_main_collapsed 4)");
	M_Keydown (K_DOWNARROW, false);
	M_Main_Check (m_main_cursor == MAIN_HDR_MULTI, va ("Down from it to Multiplayer's header, past its rows (on \"%s\")",
		M_Main_Label (m_main_cursor)));
	M_Keydown (K_UPARROW, false);
	M_Main_Check (m_main_cursor == MAIN_HDR_SINGLE, "Up back to it");
	M_Keydown (K_ENTER, false);
	M_Main_Check (!M_Main_Folded (MAIN_SECT_SINGLE) && Cvar_VariableValue ("vr_menu_main_collapsed") == 0.f &&
		M_Main_Shown (MAIN_SP_LOAD), "Enter again opens it");
	M_Keydown (K_DOWNARROW, false);
	M_Main_Check (m_main_cursor == MAIN_CAMPAIGNS, "Down from it to its first row, Select Campaign");

	// mainmenu3: Settings & Custom Content folds Quit away with its other rows
	M_Main_Place (MAIN_HDR_SETTINGS);
	M_Keydown (K_ENTER, false);
	M_Main_Check (M_Main_Folded (MAIN_SECT_SETTINGS) && !M_Main_Shown (MAIN_QUIT) && !M_Main_Shown (MAIN_OPTIONS),
		"Settings & Custom Content folded: Quit with its rows");
	M_Keydown (K_ENTER, false);
	M_Main_Check (!M_Main_Folded (MAIN_SECT_SETTINGS) && M_Main_Shown (MAIN_QUIT), "opened again: Quit back");
	M_Main_Place (0); // (scrolled back to the top where it scrolls: the classic look)

	// a gamepad: A on Multiplayer's header, the d-pad's Left on one of its rows and Right on the header
	M_Main_Place (MAIN_HDR_MULTI);
	M_Keydown (K_ABUTTON, false);
	M_Main_Check (M_Main_Folded (MAIN_SECT_MULTI) && !M_Main_Shown (MAIN_MP_APPEARANCE), "A on Multiplayer's header folds it");
	M_Keydown (K_ABUTTON, false);
	M_Main_Check (!M_Main_Folded (MAIN_SECT_MULTI) && M_Main_Shown (MAIN_MP_APPEARANCE), "A again opens it");
	M_Main_Place (MAIN_MP_APPEARANCE);
	M_Keydown (K_LEFTARROW, false);
	M_Main_Check (M_Main_Folded (MAIN_SECT_MULTI) && m_main_cursor == MAIN_HDR_MULTI, "Left on Player Appearance folds Multiplayer, the cursor on its header");
	M_Keydown (K_RIGHTARROW, false);
	M_Main_Check (!M_Main_Folded (MAIN_SECT_MULTI), "Right opens it");

	// the mouse: onto First Steps' header (the laser's spot the same), a click folds it, another opens it
	M_Main_Place (MAIN_CAMPAIGNS);
	M_Main_Mousemove (160.f, M_Main_TestMiddle (MAIN_HDR_FIRST));
	M_Main_Check (m_main_cursor == MAIN_HDR_FIRST, va ("the mouse over First Steps' header selects it (on \"%s\")", M_Main_Label (m_main_cursor)));
	M_Keydown (K_MOUSE1, false);
	M_Main_Check (M_Main_Folded (MAIN_SECT_FIRST) && !M_Main_Shown (MAIN_VRHUB), "a click on it folds First Steps");
	M_Main_Mousemove (160.f, M_Main_TestMiddle (MAIN_HDR_FIRST));
	M_Keydown (K_MOUSE1, false);
	M_Main_Check (!M_Main_Folded (MAIN_SECT_FIRST) && M_Main_Shown (MAIN_VRHUB), "another opens it");
	M_Main_Mousemove (160.f, M_Main_TestMiddle (MAIN_MP_JOIN));
	M_Main_Check (m_main_cursor == MAIN_MP_JOIN, "the mouse over Join a Game selects it");

	// the cursor kept in view: Up from the first item round to Quit, Down back
	M_Main_Place (0);
	M_Keydown (K_UPARROW, false);
	M_Main_Check (m_main_cursor == MAIN_QUIT && M_Main_InView (MAIN_QUIT), va ("Up from the top round to Quit, in view (scroll %d)", m_main_scroll));
	M_Keydown (K_DOWNARROW, false);
	M_Main_Check (M_Main_InView (m_main_cursor) && m_main_scroll == 0, "Down round to the top, in view, unscrolled");
	if (m_main_lay.content > m_main_lay.view)
	{
		M_Main_Check (M_Main_Scroll (1000) && m_main_scroll == m_main_lay.content - m_main_lay.view && M_Main_InView (m_main_cursor),
			"scrolled to the end (the wheel, the stick), the cursor moved into view");
		M_Main_Scroll (-1000);
	}
	else
		M_Main_Check (!M_Main_Scroll (1), "it fits: nothing to scroll");

	// The host can reach the rules directly and return to the same row.
	M_Main_Place (MAIN_MP_COOP);
	M_Keydown (K_ENTER, false);
	M_Main_Check (m_state == m_vr, "Co-op Settings opens the settings page");
	M_Keydown (K_BBUTTON, false);
	M_Main_Check (m_state == m_main && m_main_cursor == MAIN_MP_COOP, "Back to Co-op Settings");

	// Multiplayer's Player Appearance from its row (its page at once), Back to the row
	M_Main_Place (MAIN_MP_APPEARANCE);
	M_Keydown (K_ENTER, false);
	M_Main_Check (m_state == m_vr, "Player Appearance opens the settings page");
	M_Keydown (K_BBUTTON, false); // (Back: a flat screen's Escape with a game running is Back to game, by design)
	M_Main_Check (m_state == m_main && m_main_cursor == MAIN_MP_APPEARANCE, va ("Back from it to the main menu's Player Appearance row (on \"%s\"; menu %d, key_dest %d)",
		M_Main_Label (m_main_cursor), (int) m_state, (int) key_dest));

	// Single Player's Load from its row (menu_load, queued), Back next phase
	M_Main_Place (MAIN_SP_LOAD);
	M_Keydown (K_ENTER, false);
	Cbuf_AddText ("wait\nwait\nvr_menu_main_test loaded\n");
}

static void M_Main_Test_f (void)
{
	const char *phase = Cmd_Argc () > 1 ? Cmd_Argv (1) : "start";

	if (!strcmp (phase, "start"))
	{
		memset (&m_main_test, 0, sizeof (m_main_test));
		m_main_test.collapsed = Cvar_VariableValue ("vr_menu_main_collapsed");
		Cvar_SetValue ("vr_menu_main_collapsed", 0.f);
		Cbuf_AddText ("menu_main\nwait\nwait\nvr_menu_main_test open\n");
		return;
	}
	if (!strcmp (phase, "open"))
	{
		M_Main_TestOpen ();
		return;
	}
	if (!strcmp (phase, "loaded"))
	{
		M_Main_Check (m_state == m_load, va ("Load's row opens Single Player's Load (menu %d, key_dest %d)", (int) m_state, (int) key_dest));
		M_Keydown (K_BBUTTON, false); // (Back: see Player Appearance)
		M_Main_Check (m_state == m_main && m_main_cursor == MAIN_SP_LOAD, va ("Back from it to the main menu's Load row (on \"%s\")",
			M_Main_Label (m_main_cursor)));
		Cvar_SetValue ("vr_menu_main_collapsed", 4.f + 8.f); // (Singleplayer and Multiplayer folded, animated as drawn)
		m_main_test.foldStart = realtime;
		m_main_test.foldFrames = 0;
		m_main_test.midFold = false;
		Cbuf_AddText ("wait\nvr_menu_main_test folding\n");
		return;
	}
	if (!strcmp (phase, "folding")) // mainmenu3 (his item 4): each frame until the fold has ended (its own end)
	{
		const float time = CLAMP (0.f, Cvar_VariableValue ("vr_menu_fold_time"), 0.5f);
		if (M_Main_Folding (MAIN_SECT_SINGLE) || M_Main_Folding (MAIN_SECT_MULTI))
		{
			// mid-fold: Singleplayer's rows still drawn as they fold (its room part closed, the rows fading)
			if (m_main_fold.folded[MAIN_SECT_SINGLE] > 0.f && m_main_fold.folded[MAIN_SECT_SINGLE] < 0.5f &&
				m_main_row_bottom[MAIN_SP_NEWGAME] > -1e8f)
				m_main_test.midFold = true;
			M_Main_TestClips (); // menufix1205
			if (++m_main_test.foldFrames > 500) // (a safety net: the fold never ended)
			{
				M_Main_Check (false, "the fold ended (timed out)");
				Cbuf_AddText ("vr_menu_main_test folded\n");
				return;
			}
			Cbuf_AddText ("wait\nvr_menu_main_test folding\n");
			return;
		}
		Con_Printf ("main_menu_sections: the fold took %.3f s, %d frames (vr_menu_fold_time %.2f)\n",
			realtime - m_main_test.foldStart, m_main_test.foldFrames, time);
		M_Main_Check (time <= 0.f || m_main_test.midFold, "mid-fold: Singleplayer's rows drawn as they slide and fade");
		M_Main_Check (realtime - m_main_test.foldStart <= time + 4.f / 72.f,
			va ("the fold reached its end in %.3f s (vr_menu_fold_time %.2f, %d frames)", realtime - m_main_test.foldStart,
				time, m_main_test.foldFrames));
		Cbuf_AddText ("vr_menu_main_test folded\n");
		return;
	}
	if (!strcmp (phase, "folded"))
	{
		M_Main_Check (m_main_row_bottom[MAIN_HDR_SINGLE] > -1e8f && m_main_row_bottom[MAIN_HDR_MULTI] > -1e8f &&
			m_main_row_bottom[MAIN_SP_LOAD] < -1e8f && m_main_row_bottom[MAIN_MP_JOIN] < -1e8f,
			"folded: their headers drawn, their rows not");
		M_Main_Check (m_main_cursor == MAIN_HDR_SINGLE, va ("folded: the cursor from Load to its header (on \"%s\")", M_Main_Label (m_main_cursor)));
		// mainmenu3: the folds kept: the menu closed and opened again shows them folded at once (no fold to watch)
		key_dest = key_game;
		m_state = m_none;
		M_Menu_Main_f ();
		M_Main_Check (M_Main_Folded (MAIN_SECT_SINGLE) && M_Main_Folded (MAIN_SECT_MULTI) &&
			m_main_fold.folded[MAIN_SECT_SINGLE] == 1.f && m_main_fold.folded[MAIN_SECT_MULTI] == 1.f &&
			Cvar_VariableValue ("vr_menu_main_collapsed") == 12.f, "reopened: still folded, at once (vr_menu_main_collapsed 12)");
		Cbuf_AddText ("wait\nwait\nvr_menu_main_test reopened\n");
		return;
	}
	if (!strcmp (phase, "reopened"))
	{
		M_Main_Check (m_main_row_bottom[MAIN_HDR_SINGLE] > -1e8f && m_main_row_bottom[MAIN_SP_LOAD] < -1e8f &&
			m_main_row_bottom[MAIN_MP_JOIN] < -1e8f, "reopened: drawn folded");
		// menufix1205: both opened again, animated; a frame later Down from Singleplayer's header onto Select Campaign
		// while it still slides out from under the header
		Cvar_SetValue ("vr_menu_main_collapsed", 0.f);
		M_Main_Place (MAIN_HDR_SINGLE);
		m_main_test.openFrames = 0;
		Cbuf_AddText ("wait\nvr_menu_main_test openkey\n");
		return;
	}
	if (!strcmp (phase, "openkey"))
	{
		M_Main_Check (M_Main_Folding (MAIN_SECT_SINGLE) && !M_Main_Folded (MAIN_SECT_SINGLE), "opening: Singleplayer opening, animated");
		M_Keydown (K_DOWNARROW, false);
		M_Main_Check (m_main_cursor == MAIN_CAMPAIGNS, va ("opening: Down from its header onto Select Campaign (on \"%s\")",
			M_Main_Label (m_main_cursor)));
		Cbuf_AddText ("wait\nvr_menu_main_test opening\n");
		return;
	}
	if (!strcmp (phase, "opening")) // menufix1205: each frame until the opening has ended
	{
		if (M_Main_Folding (MAIN_SECT_SINGLE) || M_Main_Folding (MAIN_SECT_MULTI))
		{
			const float rule = (float) (M_Main_ItemTop (MAIN_HDR_SINGLE) + 13); // (its rule's foot: M_Main_DrawHeader)
			M_Main_TestClips ();
			if (m_main_cursor == MAIN_CAMPAIGNS && m_main_cursor_clip_top > -1e8f)
			{
				m_main_test.cursorSliding++;
				if (m_main_cursor_clip_top < rule || m_main_cursor_clip_top > 1e8f)
					m_main_test.cursorBad++;
			}
			if (++m_main_test.openFrames > 500) // (a safety net: the opening never ended)
				M_Main_Check (false, "the opening ended (timed out)");
			else
			{
				Cbuf_AddText ("wait\nvr_menu_main_test opening\n");
				return;
			}
		}
		Con_Printf ("main_menu_sections: folding/opening rows drawn clipped %d times, %d above their header's rule; "
			"the cursor on a sliding row %d frames, %d unclipped or above the rule\n", m_main_test.clipRows,
			m_main_test.clipBad, m_main_test.cursorSliding, m_main_test.cursorBad);
		M_Main_Check (m_main_test.clipRows > 0 && m_main_test.clipBad == 0,
			"every folding or opening row clipped under its header's rule (menufix1205)");
		M_Main_Check (m_main_test.cursorSliding > 0 && m_main_test.cursorBad == 0,
			"the selected sliding row's highlight and cursor clipped under its header's rule (menufix1205)");
		Cvar_SetValue ("vr_menu_main_collapsed", m_main_test.collapsed);
		Con_Printf ("main_menu_sections: %s\n", VR_IsActive () ? "in the headset" : "on a flat screen");
		Con_Printf ("main_menu_sections: %d passed, %d failed\n", m_main_test.passed, m_main_test.failed);
		return;
	}
	Con_Printf ("vr_menu_main_test: no phase \"%s\"\n", phase);
}
