/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2010-2014 QuakeSpasm developers

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/
// console.c

// QVR BEGIN: includes (includes rounds: explicit lists, quakedef.h split)
#include "q_version.h"
#include "q_stdinc.h"
#include <math.h>
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "wad.h"
#include "vid.h"
#include "screen.h"
#include "draw.h"
#include "q_sound.h"
#include "client.h"
#include "vr/vr_textedit.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "glquake.h"
#include "host.h"
#include "filelist.h"
#include "vr/vr_alloccount.h"
#include "SDL_assert.h"
#include "SDL_atomic.h"
#include "SDL_stdinc.h"
#include "SDL_clipboard.h"
#include "SDL_mouse.h"
#include "q_ctype.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_api_client.h"
#include "vr/vr_api_render.h"
#include "cvar_type.h"
// QVR END

#include <sys/types.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

// QVR: was extern qboolean keydown[256]; (splitscreen: per seat, Key_Seat)
int 		con_linewidth;

float		con_cursorspeed = 4;

#define		CON_TEXTSIZE (1024 * 1024) //ericw -- was 65536. johnfitz -- new default size
#define		CON_MINSIZE  16384 //johnfitz -- old default, now the minimum size
#define		CON_MARGIN   1

#define		CON_SCROLL_ZONE			(CHARSIZE * 2)
#define		CON_MAX_SCROLL_SPEED	32.f

int		con_buffersize; //johnfitz -- user can now override default

qboolean 	con_forcedup;		// because no entities to refresh

int		con_totallines;		// total lines in console scrollback
int		con_backscroll;		// lines up from bottom to display
int		con_current;		// where next message will be printed
int		con_x;				// offset in current line for next print
char		*con_text = NULL;

static float	con_scrollspeed;
static float	con_scrolldelta;

typedef struct
{
	int			line;
	int			col;
} conofs_t;

typedef struct
{
	const char	*path;
	conofs_t	begin;
	conofs_t	end;
} conlink_t;

typedef struct
{
	conofs_t		begin;
	conofs_t		end;
} conselection_t;

typedef enum
{
	// Used for link hover/clicking:
	// - picks the character that contains the cursor
	// - rejects areas outside the visible console region
	CT_INSIDE,

	// Used for text selection:
	// - picks the closest edge horizontally, on whichever line contains the cursor vertically
	// - clamps to the margins of the visible console region
	CT_NEAREST,
} contest_t;		// Console hit testing mode

typedef enum
{
	CMS_NOTPRESSED,
	CMS_PRESSED,
	CMS_DRAGGING,
} conmouse_t;

static conlink_t	**con_links = NULL;
static conlink_t	*con_hotlink = NULL;

static const double		DOUBLECLICK_TIME = 0.5;

static double			con_mouseclickdelay = 0.0;
static int				con_mouseclicks = 0;
static conmouse_t		con_mousestate = CMS_NOTPRESSED;
static conselection_t	con_mouseselection;
static conselection_t	con_selection;
static int				con_clickx;
static int				con_clicky;
static qboolean			con_inputpress;	// QVR: seat-shared: one console (QVR textedit: the press is on the line being typed)
static int Con_InputFirstShown (void);

cvar_t		con_notifytime = {"con_notifytime","3",CVAR_NONE};	//seconds
cvar_t		con_logcenterprint = {"con_logcenterprint", "1", CVAR_NONE}; //johnfitz
cvar_t		con_notifycenter = {"con_notifycenter", "0", CVAR_ARCHIVE};
cvar_t		con_notifyfade = {"con_notifyfade", "0", CVAR_ARCHIVE};
cvar_t		con_notifyfadetime = {"con_notifyfadetime", "0.5", CVAR_ARCHIVE};
cvar_t		con_maxcols = {"con_maxcols", "0", CVAR_ARCHIVE};

char		con_lastcenterstring[1024]; //johnfitz

#define	NUM_CON_TIMES 16	// QVR: kept for 16 lines (splitscreen: each seat's tile shows its own lines among them)
#define	CON_NOTIFY_LINES 4	// QVR: the notify lines shown (the original NUM_CON_TIMES)
double		con_times[NUM_CON_TIMES];	// realtime time the line was generated
						// for transparent notify lines
// QVR BEGIN: splitscreen's notify lines per seat; the wrist gadget's log
// QVR: splitscreen (splitmenu, item 4): the seats each notify line is for, a bit a seat: a server's print (svc_print)
// parsed by a seat's client is that seat's alone ("You got the cells" only in the tile of the player who picked them
// up); any other line every seat's (0xff). One seat in play: every line shown, as before.
static unsigned char	con_seats[NUM_CON_TIMES]; // QVR: seat-shared: the one console's lines, each marked with its seats
static qboolean Con_NotifyForSeat (int i);
static qboolean	con_allseats; // QVR: seat-shared: the server's print being printed is for every seat (a broadcast: Con_ServerPrint)

// QVR: the same for more lines, for the wrist gadget's log (vr_notify_wrist, Con_NotifyLine).
#define	VR_CON_TIMES 16
static double	vr_con_times[VR_CON_TIMES];
// And whether each came from the server (svc_print: Con_ServerPrint), and what is being printed: 1 the
// server's, -1 a centre print's echo (not for the log: the hologram shows the centre print), 0 else.
static unsigned char	vr_con_server[VR_CON_TIMES];
static int	vr_con_kind;
static void Con_NotifyInfo_f (void); // QVR: vr_notify_info
static void Con_TabSelftest_f (void); // QVR: con_tab_selftest
// QVR END

int			con_vislines;

qboolean	con_initialized;

#include "vr/iw/console_mod_state.c" // QVR: consolemod: the console's cvars, colours, layout and UI state (moved out as it was)


/*
================
Con_GetLine
================
*/
static const char *Con_GetLine (int line)
{
	return con_text + (line%con_totallines)*con_linewidth;
}

/*
================
Con_StrLen
================
*/
static size_t Con_StrLen (int line)
{
	const char *text;
	size_t len;
	if (line > con_current)
		return 0;
	text = Con_GetLine (line);
	len = con_linewidth;
	while (len > 0 && (char)(text[len - 1] & 0x7f) == ' ')
		len--;
	return len;
}

#include "vr/iw/console_layout.c" // QVR: consolemod: where the log, the prompt and the bar go (Con_UpdateLayout), the headset's pointer (moved out as it was)

static void Con_ScreenToCanvas (int x, int y, int *outx, int *outy)
{
	drawtransform_t	transform;
	float			px, py;

	// screen space to [-1..1]
	px = (x - glx) * 2.f / (float) glwidth - 1.f;
	py = (y - gly) * 2.f / (float) glheight - 1.f;
	py = -py;

	// [-1..1] to console canvas
	Draw_GetCanvasTransform (CANVAS_CONSOLE, &transform);
	px = (px - transform.offset[0]) / transform.scale[0];
	py = (py - transform.offset[1]) / transform.scale[1];
	x = (int) (px + 0.5f);
	y = (int) (py + 0.5f);

	*outx = x;
	*outy = y;
}

/*
================
Con_CanvasToOffset

Converts canvas coordinates to a console offset
Returns true if the offset is inside the visible portion of the console
================
*/
static qboolean Con_CanvasToOffset (int x, int y, conofs_t *ofs, contest_t testmode)
{
	qboolean ret = true;
	int sb = con_backscroll ? 1 : 0; // QVR: the bottom row then shows the scrollback's notice

	// QVR BEGIN: consolemod: the log's rows in the layout (con_layout)
	Con_UpdateLayout ();

// Apply rounding
	if (testmode == CT_NEAREST)
		x += 4;

// pixels to characters
	x >>= 3;
	// QVR (consolemod): rows con_layout.pitch high going up from the log's bottom (-1: below it)
	y = (y >= con_layout.logbottom) ? -1 : (con_layout.logbottom - 1 - y) / con_layout.pitch;

// apply margins and scrolling
	x -= CON_MARGIN;

	if (testmode == CT_INSIDE)
	{
		if (x < 0 || x >= con_linewidth)
			ret = false;
		if (y < sb || y >= con_layout.rows)
			ret = false;
	}
	else
	{
		// Allow the cursor to move one character past the end of the line
		// by clamping to con_linewidth instead of con_linewidth - 1
		x = CLAMP (0, x, con_linewidth);

		// Enable selecting the entire bottom line by allowing the cursor
		// to move to the beginning of the line below it (line -1)
		y = CLAMP (-1, y, con_layout.rows);
		if (y < 0)
			x = 0;

		// Enable selecting the entire line above the backscroll cutoff by
		// allowing the cursor to move to the beginning of the line below it
		if (sb && y < 1)
		{
			x = 0;
			y = 0;
	// QVR END
		}
	}

	y += con_backscroll;
	y = con_current - y;

	ofs->line = y;
	ofs->col = x;

	return ret;
}

/*
================
Con_ScreenToOffset

Converts screen (pixel) coordinates to a console offset
Returns true if the offset is inside the visible portion of the console
================
*/
static qboolean Con_ScreenToOffset (int x, int y, conofs_t *ofs, contest_t testmode)
{
	Con_ScreenToCanvas (x, y, &x, &y);
	return Con_CanvasToOffset (x, y, ofs, testmode);
}

/*
================
Con_OfsCompare

Performs a three-way comparison on console offsets
================
*/
static int Con_OfsCompare (const conofs_t *lhs, const conofs_t *rhs)
{
	if (lhs->line != rhs->line)
		return lhs->line - rhs->line;
	return lhs->col - rhs->col;
}

/*
================
Con_OfsInRange

Checks if an offset is within a half-open range
================
*/
static qboolean Con_OfsInRange (const conofs_t *ofs, const conofs_t *begin, const conofs_t *end)
{
	return Con_OfsCompare (ofs, begin) >= 0 && Con_OfsCompare (ofs, end) < 0;
}

/*
================
Con_GetCurrentRange
================
*/
static void Con_GetCurrentRange (conofs_t *begin, conofs_t *end)
{
	begin->line = con_current - con_totallines + 1;
	begin->col = 0;
	end->line = con_current + 1;
	end->col = 0;
}

/*
================
Con_IntersectRanges
================
*/
static qboolean Con_IntersectRanges (conofs_t *begin, conofs_t *end, const conofs_t *selbegin, const conofs_t *selend)
{
	if (Con_OfsCompare (selend, begin) <= 0)
		return false;
	if (Con_OfsCompare (end, selbegin) <= 0)
		return false;

	if (Con_OfsCompare (begin, selbegin) < 0)
		*begin = *selbegin;
	if (Con_OfsCompare (selend, end) < 0)
		*end = *selend;

	return true;
}

/*
================
Con_GetLinkAtOfs

Returns the link at the given offset, if any, or NULL otherwise
================
*/
static conlink_t *Con_GetLinkAtOfs (const conofs_t *ofs)
{
	size_t lo, hi;

// find the first link that ends after the offset
	lo = 0;
	hi = VEC_SIZE (con_links);
	while (lo < hi)
	{
		size_t mid = (lo + hi) / 2;
		if (Con_OfsCompare (ofs, &con_links[mid]->end) >= 0)
			lo = mid + 1;
		else
			hi = mid;
	}

	if (lo == VEC_SIZE (con_links))
		return NULL;

	if (Con_OfsCompare (ofs, &con_links[lo]->begin) >= 0)
		return con_links[lo];

	return NULL;
}

/*
================
Con_GetLinkAtPixel

Returns the link at the given pixel coordinates, if any, or NULL otherwise
================
*/
static conlink_t *Con_GetLinkAtPixel (int x, int y)
{
	conofs_t ofs;
	if (!Con_ScreenToOffset (x, y, &ofs, CT_INSIDE))
		return NULL;
	return Con_GetLinkAtOfs (&ofs);
}

/*
================
Con_SetHotLink

Changes the current hot link and updates the mouse cursor
================
*/
static void Con_SetHotLink (conlink_t *link)
{
	if (link == con_hotlink)
		return;
	con_hotlink = link;
}

/*
================
Con_ClearSelection
================
*/
static void Con_ClearSelection (void)
{
	memset (&con_selection, 0, sizeof (con_selection));
}

/*
================
Con_HasSelection
================
*/
static qboolean Con_HasSelection (void)
{
	return Con_OfsCompare (&con_selection.begin, &con_selection.end) != 0;
}

/*
================
Con_SelectAll
================
*/
void Con_SelectAll (void)
{
	Con_GetCurrentRange (&con_selection.begin, &con_selection.end);
	while (Con_HasSelection () && Con_StrLen (con_selection.begin.line) == 0)
		con_selection.begin.line++;
}

/*
================
Con_GetNormalizedSelection
================
*/
static qboolean Con_GetNormalizedSelection (conofs_t *begin, conofs_t *end)
{
	conofs_t	*selbegin = &con_selection.begin;
	conofs_t	*selend = &con_selection.end;
	conofs_t	tbegin, tend;

	if (Con_OfsCompare (selbegin, selend) > 0)
	{
		conofs_t *tmp = selbegin;
		selbegin = selend;
		selend = tmp;
	}
	*begin = *selbegin;
	*end = *selend;

	Con_GetCurrentRange (&tbegin, &tend);

	return Con_IntersectRanges (begin, end, &tbegin, &tend);
}

/*
================
Con_TestWordBoundary

Returns:
     < 0 if on a word boundary and non-whitespace characters are to the left
       0 if not on a word boundary
     > 0 if on a word boundary and non-whitespace characters are to the right
================
*/
static int Con_TestWordBoundary (int pos, const char *text, int len)
{
	if (pos <= 0)
		return 1;
	if (pos >= len)
		return -1;
	return q_isspace (text[pos - 1] & 0x7f) - q_isspace (text[pos] & 0x7f);
}

int IntSign (int i)
{
	if (i < 0)
		return -1;
	if (i > 0)
		return 1;
	return i;
}

/*
================
Con_ApplyMouseSelection
================
*/
static void Con_ApplyMouseSelection (void)
{
	const char	*line;
	int			len;

	con_selection = con_mouseselection;

	line = Con_GetLine (con_selection.begin.line);
	len = (int) Con_StrLen (con_selection.begin.line);

	// Clamp starting point to the end of the actual content (one character past it)
	// so that double-clicking beyond the end of the line selects the last word
	con_selection.begin.col = q_min (con_selection.begin.col, len);

	// Special case: if we're selecting whole words, the initial click was on a word boundary,
	// and the current selection hasn't advanced towards the actual content (either left or right),
	// then we nudge the starting point by one character so that the word adjacent to the initial click
	// is always selected.
	if (con_mouseclicks == 2)
	{
		int boundary = IntSign (Con_TestWordBoundary (con_selection.begin.col, line, len));
		int dir = IntSign (Con_OfsCompare (&con_selection.end, &con_selection.begin));
		if (boundary && boundary != dir)
			con_selection.begin.col += boundary;
	}

	// Swap begin/end if necessary
	if (Con_OfsCompare (&con_selection.begin, &con_selection.end) > 0)
	{
		conofs_t tmp = con_selection.begin;
		con_selection.begin = con_selection.end;
		con_selection.end = tmp;
	}

	// If the starting point is beyond the newline, move to the beginning of the next line
	line = Con_GetLine (con_selection.begin.line);
	len = (int) Con_StrLen (con_selection.begin.line);
	if (con_selection.begin.col > len)
	{
		con_selection.begin.line++;
		con_selection.begin.col = 0;
		// Fix up the end point if necessary
		if (Con_OfsCompare (&con_selection.begin, &con_selection.end) > 0)
			con_selection.end = con_selection.begin;
	}

	// Selecting character by character? Nothing left to do
	if (con_mouseclicks <= 1)
		return;

	// Quadruple click: select whole buffer
	if (con_mouseclicks >= 4)
	{
		Con_SelectAll ();
		return;
	}

	// Triple click: select whole lines
	if (con_mouseclicks == 3)
	{
		con_selection.begin.col = 0;
		con_selection.end.col = 0;
		con_selection.end.line = q_min (con_selection.end.line, con_current) + 1;
		return;
	}

	// Double click: select whole words

	// Move begin marker to the first word boundary to its left
	line = Con_GetLine (con_selection.begin.line);
	len = (int) Con_StrLen (con_selection.begin.line);
	while (!Con_TestWordBoundary (con_selection.begin.col, line, len))
		--con_selection.begin.col;

	// Move end marker to the first word boundary to its right
	if (con_selection.end.line <= con_current)
	{
		line = Con_GetLine (con_selection.end.line);
		len = (int) Con_StrLen (con_selection.end.line);
		while (!Con_TestWordBoundary (con_selection.end.col, line, len))
			++con_selection.end.col;
	}
}

/*
================
Con_SetMouseState
================
*/
#include "vr/iw/console_ui.c" // QVR: consolemod: the status bar's buttons, the bottom edge and the scroll bar under the mouse (moved out as it was)

static void Con_SetMouseState (conmouse_t state)
{
	int x, y;
	conofs_t pos;

	if (con_mousestate == state)
		return;

	// QVR BEGIN: consolemod: a press on the bar, the bottom edge or the scroll bar
	// QVR (consolemod): a press on the bar, the bottom edge or the scroll bar is theirs (no selection); its release
	// on the button pressed runs it
	if (state == CMS_PRESSED || con_uipress.kind != CUI_NONE)
	{
		Con_PointerState (&x, &y);
		Con_ScreenToCanvas (x, y, &con_clickx, &con_clicky);
		if (state == CMS_PRESSED)
			con_uipress = Con_HitUI (con_clickx, con_clicky);
		if (con_uipress.kind != CUI_NONE)
		{
			if (state == CMS_PRESSED)
			{
				Con_SetHotLink (NULL);
				con_resizegrab = (gly + scr_con_current) - y;
				Con_UIDrag (y, con_clicky);
			}
			else if (state == CMS_NOTPRESSED)
			{
				conhit_t hit = Con_HitUI (con_clickx, con_clicky);
				if (con_uipress.kind == CUI_BUTTON && hit.kind == CUI_BUTTON && hit.button == con_uipress.button)
				{
					Con_ViewAction (con_buttonargs[hit.button]);
					S_LocalSound ("misc/menu1.wav");
				}
				con_uipress.kind = CUI_NONE;
				con_scrolldelta = 0.f;
				con_scrollspeed = 0.f;
			}
			con_mousestate = state;
			Con_ForceMouseMove ();
			return;
		}
	}

	// QVR (textedit): a press on the line being typed places its caret (a double click a word, a triple the line;
	// Shift extends), a drag selects (vr/vr_textedit.h)
	if (state == CMS_PRESSED && con_clicky >= con_layout.prompttop && con_clicky < con_layout.prompttop + 8 + CON_PROMPT_PAD * 2)
	{
		textedit_t te = Key_LineEdit ();
		TextEdit_MouseDown (&te, TextEdit_PosAt (&te, (float) con_clickx, 8.f, 8.f, Con_InputFirstShown ()), Key_Seat ()->down[K_SHIFT]);
		Key_LineEditDone (&te, TEXTEDIT_HANDLED);
		con_inputpress = true;
		con_mousestate = state;
		VID_SetMouseCursor (MOUSECURSOR_IBEAM);
		return;
	}
	if (con_inputpress)
	{
		if (state == CMS_NOTPRESSED)
		{
			TextEdit_MouseUp ();
			con_inputpress = false;
		}
		con_mousestate = state;
		return;
	}

	// QVR END
	switch (state)
	{
	case CMS_PRESSED:
		Con_PointerState (&x, &y); // QVR: vrkeyboard: the headset's pointer stands in for the mouse
		Con_ScreenToCanvas (x, y, &con_clickx, &con_clicky);
		Con_CanvasToOffset (con_clickx, con_clicky, &pos, CT_NEAREST);

		if (con_mouseclicks == 0 || con_mouseclickdelay >= DOUBLECLICK_TIME || Con_OfsCompare (&pos, &con_mouseselection.end) != 0)
			con_mouseclicks = 1;
		else
			con_mouseclicks++;
		con_mouseclickdelay = 0.0;
		con_mouseselection.begin = con_mouseselection.end = pos;

		Con_ApplyMouseSelection ();

		if (con_mouseclicks >= 2)
			VID_SetMouseCursor (MOUSECURSOR_IBEAM);
		break;

	case CMS_DRAGGING:
		Con_SetHotLink (NULL);
		VID_SetMouseCursor (MOUSECURSOR_IBEAM);
		break;

	case CMS_NOTPRESSED:
		if (con_mousestate != CMS_DRAGGING && con_hotlink && !Sys_Explore (con_hotlink->path))
			S_LocalSound ("misc/menu2.wav");
		con_scrolldelta = 0.f;
		con_scrollspeed = 0.f;
		break;

	default:
		break;
	}

	con_mousestate = state;
	Con_ForceMouseMove ();
}

/*
================
Con_Mousemove
Mouse movement callback
================
*/
void Con_Mousemove (int x, int y)
{
	// QVR BEGIN: consolemod: the bottom edge or the scroll bar dragged
	if (con_uipress.kind != CUI_NONE) // QVR (consolemod): the bottom edge or the scroll bar dragged
	{
		int cx, cy;
		Con_ScreenToCanvas (x, y, &cx, &cy);
		Con_UIDrag (y, cy);
		return;
	}
	// QVR END
	if (con_mousestate == CMS_NOTPRESSED)
	{
		conofs_t ofs;
		// QVR BEGIN: consolemod: the canvas position; the UI's hover
		qboolean inside;
		int cx, cy;
		Con_ScreenToCanvas (x, y, &cx, &cy);
		con_uihover = Con_HitUI (cx, cy);
		if (con_uihover.kind != CUI_NONE)
		{
			Con_SetHotLink (NULL);
			VID_SetMouseCursor (con_uihover.kind == CUI_RESIZE ? MOUSECURSOR_MOVE : MOUSECURSOR_HAND);
			return;
		}
		inside = Con_ScreenToOffset (x, y, &ofs, CT_INSIDE);
		// QVR END
		Con_SetHotLink (Con_GetLinkAtPixel (x, y));
		VID_SetMouseCursor (con_hotlink ? MOUSECURSOR_HAND : inside ? MOUSECURSOR_IBEAM : MOUSECURSOR_DEFAULT);
	}
	else
	{
		int cx, cy, delta, mid, half; // QVR: consolemod: the log's middle and half height
		float frac;

		con_uihover.kind = CUI_NONE; // QVR: consolemod: no hover while dragging a selection
		Con_ScreenToCanvas (x, y, &cx, &cy);
		// QVR BEGIN: textedit: the line's selection dragged
		if (con_inputpress) // QVR (textedit): the line's selection dragged
		{
			textedit_t te = Key_LineEdit ();
			TextEdit_MouseDrag (&te, TextEdit_PosAt (&te, (float) cx, 8.f, 8.f, Con_InputFirstShown ()));
			Key_LineEditDone (&te, TEXTEDIT_HANDLED);
			if (con_mousestate == CMS_PRESSED)
				con_mousestate = CMS_DRAGGING;
			return;
		}
		// QVR END
		Con_CanvasToOffset (cx, cy, &con_mouseselection.end, CT_NEAREST);
		Con_ApplyMouseSelection ();
		if (Con_OfsCompare (&con_mouseselection.begin, &con_mouseselection.end) != 0)
			Con_SetMouseState (CMS_DRAGGING);

		// QVR BEGIN: consolemod: the log's auto-scroll range
		// Compute distance inside the auto-scroll range (QVR: the log's, consolemod)
		mid = (q_max (con_layout.top, 0) + con_layout.logbottom) / 2;
		half = (con_layout.logbottom - q_max (con_layout.top, 0)) / 2;
		delta = cy - mid;
		if (abs (delta) < half - CON_SCROLL_ZONE)
		// QVR END
			delta = 0;
		else
			delta -= IntSign (delta) * (half - CON_SCROLL_ZONE); // QVR: consolemod: the log's auto-scroll range
		delta = CLAMP (-CON_SCROLL_ZONE, delta, CON_SCROLL_ZONE);

		if (delta < 0)
		{
			// If the initial click was close to the top (inside the scroll range),
			// we don't want to immediately start scrolling.
			// Once we've started scrolling we gradually relax the restriction.
			// NOTE: This is not an issue on the bottom because of the input line and margin.
			int moved = cy - con_clicky;
			int scrolled = q_min (con_mouseselection.end.line - con_mouseselection.begin.line, 0) * CHARSIZE;
			delta = q_max (delta, moved + scrolled / 4);
			delta = q_min (delta, 0);
		}

		// Compute scroll speed
		frac = delta / (float) CON_SCROLL_ZONE;
		frac *= fabs (frac); // quadratic easing
		con_scrollspeed = -CON_MAX_SCROLL_SPEED * frac;
		if (!delta)
			con_scrolldelta = 0.0f;
	}
}

/*
================
Con_ForceMouseMove
================
*/
void Con_ForceMouseMove (void)
{
	int x, y;
	Con_PointerState (&x, &y); // QVR: vrkeyboard: the headset's pointer stands in for the mouse
	Con_Mousemove (x, y);
}

/*
================
Con_UpdateMouseState
================
*/
static void Con_UpdateMouseState (void)
{
	if (key_dest != key_console)
	{
		Con_SetHotLink (NULL);
		con_uipress.kind = CUI_NONE; // QVR (consolemod)
		con_uihover.kind = CUI_NONE;
		Con_SetMouseState (CMS_NOTPRESSED);
		Con_ClearSelection ();
		return;
	}

	if (!Key_Seat ()->down[K_MOUSE1]) // QVR: splitscreen: the seat's keys
		Con_SetMouseState (CMS_NOTPRESSED);
	else if (con_mousestate == CMS_NOTPRESSED)
		Con_SetMouseState (CMS_PRESSED);

	con_mouseclickdelay += host_rawframetime;

	// Handle auto-scrolling
	con_scrolldelta += con_scrollspeed * host_rawframetime;
	if (fabs (con_scrolldelta) >= 1.0f)
	{
		int lines = (int)con_scrolldelta;
		Con_Scroll (lines);
		con_scrolldelta -= lines;
	}
}

/*
================
Con_Quakebar -- johnfitz -- returns a bar of the desired length, but never wider than the console

includes a newline, unless len >= con_linewidth.
================
*/
const char *Con_Quakebar (int len)
{
	static char bar[42];
	int i;

	len = q_min(len, (int)sizeof(bar) - 2);
	len = q_min(len, con_linewidth);

	bar[0] = '\35';
	for (i = 1; i < len - 1; i++)
		bar[i] = '\36';
	bar[len-1] = '\37';

	if (len < con_linewidth)
	{
		bar[len] = '\n';
		bar[len+1] = 0;
	}
	else
		bar[len] = 0;

	return bar;
}

/*
================
Con_ToggleConsole_f
================
*/
extern int history_line; //johnfitz

void Con_ToggleConsole_f (void)
{
	// QVR BEGIN: splitscreen and mixedseats: one console, the desk seat's
	if (CL_SeatIndex () != 0 && CL_SeatIndex () != CL_SeatDesk ()) // QVR: splitscreen phase 9: the console is seat 1's (a seat 2-4's bind does nothing); mixedseats: the desk seat's too, in its view
		return;
	if (key_dest != key_console && VR_SeatKeyDestElsewhere (key_console) >= 0) // QVR: mixedseats phase 3: one console (its typing is one): not while the other player's is down
		return;
	// QVR END
	if (key_dest == key_console/* || (key_dest == key_game && con_forcedup)*/)
	{
		key_lines[edit_line][1] = 0;	// clear any typing
		key_linepos = 1;
		key_lineanchor = -1; // QVR: textedit: the selection dropped
		con_backscroll = 0; //johnfitz -- toggleconsole should return you to the bottom of the scrollback
		history_line = edit_line; //johnfitz -- it should also return you to the bottom of the command history
		key_tabhint[0] = '\0';			// clear tab hint
		Con_SetHotLink (NULL);

		if (cls.state == ca_connected)
		{
			IN_Activate();
			key_dest = key_game;
		}
		else
		{
			M_Menu_Main_f ();
		}
	}
	else
	{
		IN_DeactivateForConsole();
		key_dest = key_console;
	}

	SCR_EndLoadingPlaque ();
	memset (con_times, 0, sizeof(con_times));
	memset (vr_con_times, 0, sizeof(vr_con_times)); // QVR
}

/*
================
Con_Clear_f
================
*/
static void Con_Clear_f (void)
{
	size_t i;

	if (con_text)
		Q_memset (con_text, ' ', con_buffersize); //johnfitz -- con_buffersize replaces CON_TEXTSIZE

	con_backscroll = 0; //johnfitz -- if console is empty, being scrolled up is confusing
	// QVR BEGIN: consolemod: the timestamps and wraps cleared
	con_used = 1; // QVR (consolemod): the line being printed to
	if (con_stamps)
		memset (con_stamps, 0xff, sizeof (int) * (con_buffersize / CON_MIN_WIDTH + 1));
	if (con_wrapped)
		memset (con_wrapped, 0, con_buffersize / CON_MIN_WIDTH + 1);
	// QVR END

	Con_SetHotLink (NULL);
	for (i = 0; i < VEC_SIZE (con_links); i++)
		VR_HeapFree (con_links[i]); // QVR: the VR heap
	VEC_CLEAR (con_links);
}

/*
================
Con_CopySelectionToClipboard
================
*/
qboolean Con_CopySelectionToClipboard (void)
{
	conofs_t selbegin, selend;
	conofs_t cursor, eol;
	char *qtext = NULL;
	char *utf8 = NULL;
	size_t maxsize;

	S_LocalSound ("misc/menu2.wav");

	// Get forward selection range
	if (!Con_GetNormalizedSelection (&selbegin, &selend))
		return false;

	// Iterate through all lines in the selection
	for (cursor = selbegin; Con_OfsCompare (&cursor, &selend) <= 0; cursor.line++, cursor.col = 0)
	{
		const char *text = Con_GetLine (cursor.line);
		eol.line = cursor.line;
		eol.col = Con_StrLen (cursor.line);
		if (cursor.line == selend.line)
			eol.col = q_min (eol.col, selend.col);
		Vec_Append ((void **)&qtext, 1, text + cursor.col, eol.col - cursor.col);
		if (eol.line != selend.line)
			VEC_PUSH (qtext, '\n');
	}
	VEC_PUSH (qtext, '\0');

	// Convert to UTF-8
	maxsize = UTF8_FromQuake (NULL, 0, qtext);
	utf8 = (char *) VR_HeapMalloc (maxsize); // QVR: the VR heap
	if (!utf8)
		Sys_Error ("Con_CopySelectionToClipboard: out of memory on %" SDL_PRIu64 " bytes", (uint64_t)maxsize);
	UTF8_FromQuake (utf8, maxsize, qtext);

	// Copy the UTF-8 text to clipboard
	SDL_SetClipboardText (utf8);

	// Clean up temporary buffers
	VR_HeapFree (utf8); // QVR: the VR heap
	VEC_FREE (qtext);

	Con_ClearSelection ();

	return true;
}

/*
================
Con_Dump_f -- johnfitz -- adapted from quake2 source
================
*/
static void Con_Dump_f (void)
{
	int		l, x;
	const char	*line;
	FILE	*f;
	char	buffer[1024];
	char	relname[MAX_OSPATH];
	char	name[MAX_OSPATH];

	q_strlcpy (relname, Cmd_Argc () >= 2 ? Cmd_Argv (1) : "condump.txt", sizeof (relname));
	COM_AddExtension (relname, ".txt", sizeof (relname));
	q_snprintf (name, sizeof(name), "%s/%s", com_gamedir, relname);
	f = Sys_fopen (name, "w");
	if (!f)
	{
		Con_Printf ("ERROR: couldn't open file %s.\n", relname);
		return;
	}

	// skip initial empty lines
	for (l = con_current - con_totallines + 1; l <= con_current; l++)
	{
		line = con_text + (l % con_totallines)*con_linewidth;
		for (x = 0; x < con_linewidth; x++)
			if (line[x] != ' ')
				break;
		if (x != con_linewidth)
			break;
	}

	// write the remaining lines
	buffer[con_linewidth] = 0;
	for ( ; l <= con_current; l++)
	{
		line = con_text + (l%con_totallines)*con_linewidth;
		strncpy (buffer, line, con_linewidth);
		for (x = con_linewidth - 1; x >= 0; x--)
		{
			if (buffer[x] == ' ')
				buffer[x] = 0;
			else
				break;
		}
		for (x = 0; buffer[x]; x++)
			buffer[x] &= 0x7f;

		fprintf (f, "%s\n", buffer);
	}

	fclose (f);
	Con_SafePrintf ("Dumped console text to ");
	Con_LinkPrintf (name, "%s", relname);
	Con_SafePrintf (".\n");
}

/*
================
Con_ClearNotify
================
*/
void Con_ClearNotify (void)
{
	int		i;

	for (i = 0; i < NUM_CON_TIMES; i++)
		con_times[i] = 0;
	memset (vr_con_times, 0, sizeof(vr_con_times)); // QVR
}

#include "vr/iw/console_notifylines.c" // QVR: the wrist gadget's log and splitscreen's per-seat notify lines (Con_NotifyLine, Con_ServerPrint, Con_PrintSeats) (moved out as it was)


/*
================
Con_MessageMode_f
================
*/
static void Con_MessageMode_f (void)
{
	if (cls.state != ca_connected || cls.demoplayback)
		return;
	chat_team = false;
	key_dest = key_message;
}

/*
================
Con_MessageMode2_f
================
*/
static void Con_MessageMode2_f (void)
{
	if (cls.state != ca_connected || cls.demoplayback)
		return;
	chat_team = true;
	key_dest = key_message;
}

// QVR: was Con_RecalcOffset (dead upstream function, no callers; cleanup3 2026-12-08)



/*
================
Con_CheckResize

If the line width has changed, reformat the buffer.
================
*/
#include "vr/iw/console_reflow.c" // QVR: consolemod: Con_CheckResize's re-wrapping walk over the old buffer (moved out as it was)

void Con_CheckResize (void)
{
	// QVR BEGIN: consolemod: the buffer re-wrapped, not cut (each message's rows joined again; console_reflow.c)
	int	i, c, l, x, width, oldwidth, oldtotallines, numlines, slots, line, oldx;
	char	*tbuf; //johnfitz -- tbuf no longer a static array
	int		*sbuf;
	unsigned char	*wbuf;
	int mark; //johnfitz
	conreflow_t r, peek;

	width = (vid.conwidth >> 3) - CON_MARGIN*2; //johnfitz -- use vid.conwidth instead of vid.width

	if (width == con_linewidth)
		return;

	oldwidth = con_linewidth;
	con_linewidth = width;
	oldtotallines = con_totallines;
	con_totallines = con_buffersize / con_linewidth; //johnfitz -- con_buffersize replaces CON_TEXTSIZE
	numlines = q_min (con_used, oldtotallines);
	slots = con_buffersize / CON_MIN_WIDTH + 1;

	mark = Hunk_LowMark (); //johnfitz
	tbuf = (char *) Hunk_Alloc (con_buffersize); //johnfitz
	sbuf = (int *) Hunk_Alloc (slots * sizeof (int));
	wbuf = (unsigned char *) Hunk_Alloc (slots);

	Q_memcpy (tbuf, con_text, con_buffersize);//johnfitz -- con_buffersize replaces CON_TEXTSIZE
	Q_memcpy (sbuf, con_stamps, slots * sizeof (int));
	Q_memcpy (wbuf, con_wrapped, slots);
	Q_memset (con_text, ' ', con_buffersize);//johnfitz -- con_buffersize replaces CON_TEXTSIZE
	memset (con_stamps, 0xff, slots * sizeof (int));
	memset (con_wrapped, 0, slots);

	// QVR (consolemod): each message wrapped again to the new width, as Con_Print wraps (a word that fits a line goes
	// whole onto the next), rather than its rows cut at the new width; from the oldest line kept, numbered on from
	// con_totallines - 1 (the newest overwriting the oldest if they no longer fit)
	r.text = tbuf;
	r.wrapped = wbuf;
	r.width = oldwidth;
	r.total = oldtotallines;
	r.last = con_current;
	r.line = con_current - numlines + 1;
	line = con_totallines - 1;
	x = 0;
	while (numlines > 0 && r.line <= r.last)
	{
		qboolean boundary = true;
		Con_ReflowRow (&r);
		Con_ReflowFeed (&line, &x, 0, sbuf[r.line % oldtotallines]);
		while ((c = Con_ReflowNext (&r)) >= 0)
		{
			if ((c & 0x7f) <= ' ')
				boundary = true;
			else if (boundary)
			{
				// count word length
				peek = r;
				for (l = 1; l < con_linewidth; l++)
					if ((i = Con_ReflowNext (&peek)) < 0 || (i & 0x7f) <= ' ')
						break;
				if (l < con_linewidth && x > 0 && x + l > con_linewidth)
					Con_ReflowFeed (&line, &x, 1, con_stamps[line % con_totallines]);
				boundary = false;
			}
			if (x >= con_linewidth)
			{
				if ((c & 0x7f) == ' ')
					continue; // (a space where the row is cut: left out)
				Con_ReflowFeed (&line, &x, 2, con_stamps[line % con_totallines]);
			}
			con_text[(line % con_totallines) * con_linewidth + x++] = (char) c;
		}
		r.line++;
	}

	Hunk_FreeToLowMark (mark); //johnfitz

	// (the links' places are not followed through the re-wrapping: they are dropped)
	Con_SetHotLink (NULL);
	for (i = 0; i < (int) VEC_SIZE (con_links); i++)
		VR_HeapFree (con_links[i]);
	VEC_CLEAR (con_links);
	Con_ClearSelection ();
	memset (&con_mouseselection, 0, sizeof (con_mouseselection));

	Con_ClearNotify ();

	oldx = con_x;
	con_used = q_min (line - (con_totallines - 1), con_totallines);
	con_backscroll = 0;
	con_current = line;
	con_x = (oldx && x < con_linewidth) ? x : 0; // (a line being printed goes on where it now ends)
	// QVR END
}


/*
================
Con_Scroll
================
*/
void Con_Scroll (int lines)
{
	if (!lines)
		return;

	con_backscroll += lines;

	if (lines > 0)
	{
		if (con_backscroll > con_totallines - (vid.height>>3) - 1)
			con_backscroll = con_totallines - (vid.height>>3) - 1;
		con_backscroll = q_min (con_backscroll, Con_MaxBackscroll ()); // QVR (consolemod): not into the blank lines
	}
	else
	{
		if (con_backscroll < 0)
			con_backscroll = 0;
	}

	Con_ForceMouseMove ();
}


/*
================
Con_Init
================
*/
void Con_Init (void)
{
	int i;

	//johnfitz -- user settable console buffer size
	i = COM_CheckParm("-consize");
	if (i && i < com_argc-1) {
		con_buffersize = Q_atoi(com_argv[i+1])*1024;
		if (con_buffersize < CON_MINSIZE)
			con_buffersize = CON_MINSIZE;
	}
	else
		con_buffersize = CON_TEXTSIZE;
	//johnfitz

	con_text = (char *) Hunk_AllocName (con_buffersize, "context");//johnfitz -- con_buffersize replaces CON_TEXTSIZE // QVR: was Hunk_AllocNameNoFill (zone.c has none)
	Q_memset (con_text, ' ', con_buffersize);//johnfitz -- con_buffersize replaces CON_TEXTSIZE
	// QVR BEGIN: consolemod: each line's time and wrapping
	// QVR (consolemod): each line's time and wrapping, for as many lines as the narrowest console has
	con_stamps = (int *) Hunk_AllocName ((con_buffersize / CON_MIN_WIDTH + 1) * sizeof (int), "constamps");
	memset (con_stamps, 0xff, (con_buffersize / CON_MIN_WIDTH + 1) * sizeof (int));
	con_wrapped = (unsigned char *) Hunk_AllocName (con_buffersize / CON_MIN_WIDTH + 1, "conwrap");
	// QVR END
	con_linewidth = -1;

	//johnfitz -- no need to run Con_CheckResize here
	con_linewidth = 78;
	con_totallines = con_buffersize / con_linewidth;//johnfitz -- con_buffersize replaces CON_TEXTSIZE
	con_backscroll = 0;
	con_current = con_totallines - 1;
	//johnfitz

	Con_Printf ("Console initialized.\n");

	Cvar_RegisterVariable (&con_notifytime);
	Cvar_RegisterVariable (&con_notifycenter);
	Cvar_RegisterVariable (&con_notifyfade);
	Cvar_RegisterVariable (&con_notifyfadetime);
	Cvar_RegisterVariable (&con_logcenterprint); //johnfitz
	Cvar_RegisterVariable (&con_maxcols);
	// QVR BEGIN: consolemod's cvars and con_view; vr_notify_info
	Cvar_RegisterVariable (&con_height); // QVR (consolemod)
	Cvar_RegisterVariable (&con_height_vr);
	Cvar_RegisterVariable (&con_linespacing);
	Cvar_RegisterVariable (&con_timestamps);
	Cvar_RegisterVariable (&con_theme);
	Cmd_AddCommand ("con_view", Con_View_f);

	Cmd_AddCommand ("vr_notify_info", Con_NotifyInfo_f); // QVR
	Cmd_AddCommand ("con_tab_selftest", Con_TabSelftest_f); // QVR
	// QVR END

	Cmd_AddCommand ("toggleconsole", Con_ToggleConsole_f);
	Cmd_AddCommand ("messagemode", Con_MessageMode_f);
	Cmd_AddCommand ("messagemode2", Con_MessageMode2_f);
	Cmd_AddCommand ("clear", Con_Clear_f);
	Cmd_AddCommand ("condump", Con_Dump_f); //johnfitz
	con_initialized = true;
}


/*
===============
Con_Linefeed
===============
*/
static void Con_Linefeed (void)
{
	//johnfitz -- improved scrolling
	if (con_backscroll)
		con_backscroll++;
	if (con_backscroll > con_totallines - (glheight>>3) - 1)
		con_backscroll = con_totallines - (glheight>>3) - 1;
	//johnfitz

	con_x = 0;
	con_current++;
	Q_memset (&con_text[(con_current%con_totallines)*con_linewidth], ' ', con_linewidth);

	// QVR BEGIN: consolemod: the line's time and how it began
	// QVR (consolemod): the line's time and how it began
	if (con_stamps && con_current >= 0)
	{
		time_t now = time (NULL);
		if (now != con_stamptime)
		{
			struct tm tmv;
#ifdef _WIN32
			localtime_s (&tmv, &now);
#else
			localtime_r (&now, &tmv);
#endif
			con_stamptime = now;
			con_stampsecs = tmv.tm_hour * 3600 + tmv.tm_min * 60 + tmv.tm_sec;
		}
		con_stamps[con_current % con_totallines] = con_stampsecs;
		con_wrapped[con_current % con_totallines] = (unsigned char) con_wrapkind;
	}
	con_wrapkind = 0;
	con_used = q_min (con_used + 1, con_totallines);
	// QVR END
}

/*
================
Con_Print

Handles cursor positioning, line wrapping, etc
All console printing must go through this in order to be logged to disk
If no console is visible, the notify window will pop up.
================
*/
static void Con_Print (const char *txt)
{
	int		y;
	int		c, l;
	static int	cr;
	int		mask;
	qboolean	boundary, skipnotify;

	//con_backscroll = 0; //johnfitz -- better console scrolling

	if (txt[0] == 1)
	{
		mask = 128;		// go to colored text
		S_LocalSound ("misc/talk.wav");	// play talk wav
		txt++;
	}
	else if (txt[0] == 2)
	{
		mask = 128;		// go to colored text
		txt++;
	}
	else
		mask = 0;

	boundary = true;
	skipnotify = false;
	if (!Q_strncmp (txt, "[skipnotify]", 12))
	{
		skipnotify = true;
		txt += 12;
	}

	while ( (c = *txt) )
	{
		if (c <= ' ')
		{
			boundary = true;
		}
		else if (boundary)
		{
			// count word length
			for (l = 0; l < con_linewidth; l++)
				if (txt[l] <= ' ')
					break;

			// word wrap
			if (l != con_linewidth && (con_x + l > con_linewidth))
			{
				if (con_x)
					con_wrapkind = 1; // QVR (consolemod): a word wrapped
				con_x = 0;
			} // QVR: consolemod: a word wrapped

			boundary = false;
		}

		txt++;

		if (cr)
		{
			con_current--;
			cr = false;
		}

		if (!con_x)
		{
			Con_Linefeed ();
		// mark time for transparent overlay
			if (con_current >= 0)
				con_times[con_current % NUM_CON_TIMES] = skipnotify ? 0 : realtime;
			// QVR BEGIN: splitscreen: whose line; the server's prints for the wrist gadget
			if (con_current >= 0)
				con_seats[con_current % NUM_CON_TIMES] = Con_PrintSeats (); // QVR: (splitscreen: whose line)
			if (con_current >= 0)
			{
				vr_con_times[con_current % VR_CON_TIMES] = skipnotify || vr_con_kind < 0 ? 0 : realtime; // QVR
				vr_con_server[con_current % VR_CON_TIMES] = vr_con_kind > 0; // QVR
			}
			// QVR END
		}
		// QVR BEGIN: the server's print continuing a line; splitscreen: its seats
		if (vr_con_kind > 0 && con_current >= 0)
			vr_con_server[con_current % VR_CON_TIMES] = 1; // QVR: a server's print continuing a line
		if (con_current >= 0)
			con_seats[con_current % NUM_CON_TIMES] |= Con_PrintSeats (); // QVR: (a line another seat's print goes on)
		// QVR END

		switch (c)
		{
		case '\n':
			con_x = 0;
			con_wrapkind = 0; // QVR (consolemod)
			break;

		case '\r':
			con_x = 0;
			con_wrapkind = 0; // QVR: consolemod: a new message
			cr = 1;
			break;

		default:	// display character and advance
			y = con_current % con_totallines;
			con_text[y*con_linewidth+con_x] = c | mask;
			con_x++;
			if (con_x >= con_linewidth)
			{ // QVR: consolemod: a line too long, cut
				con_x = 0;
				con_wrapkind = 2; // QVR (consolemod): a line too long, cut
			}
			break;
		}
	}
}


// borrowed from uhexen2 by S.A. for new procs, LOG_Init, LOG_Close

static char	logfilename[MAX_OSPATH];	// current logfile name
static int	log_fd = -1;			// log file descriptor

#include "vr/iw/console_logbuf.c" // QVR: the buffered console log and the run's console.log (LOG_Flush, LOG_Tick) (moved out as it was)

/*
================
Con_DebugLog

Writes msg to log if -condebug was specified on the command line

Note: msg is expected to be in UTF-8, not Quake charset
================
*/
void Con_DebugLog(const char *msg)
{
	// QVR BEGIN: the buffered log and the run's console.log (console_logbuf.c)
	int len = (int) strlen (msg);

	// QVR: buffered (above); before the run's file is opened, kept for it while the buffer has room
	if (!len || (log_run_ready && log_fd == -1 && log_run_fd == -1))
		return;
	SDL_AtomicLock (&log_lock);
	if (log_len + len > (int) sizeof (log_buf))
	{
		if (log_run_ready)
			LOG_FlushLocked ();
		else
			len = 0; // (the buffer full before the run's file: the first 64 KB kept)
	}
	if (len > (int) sizeof (log_buf))
	{
		LOG_WriteFd (&log_fd, msg, len);
		LOG_WriteFd (&log_run_fd, msg, len);
	}
	else if (len)
	{
		memcpy (log_buf + log_len, msg, len);
		log_len += len;
	}
	SDL_AtomicUnlock (&log_lock);
	// QVR END
}


/*
================
Con_StripControlPrefixes
================
*/
static const char *Con_StripControlPrefixes (const char *txt)
{
	// colored text
	if (txt[0] == 1 || txt[0] == 2)
		txt++;

	// [skipnotify]
	if (!Q_strncmp (txt, "[skipnotify]", 12))
		txt += 12;

	return txt;
}


/*
================
Con_Printf

Handles cursor positioning, line wrapping, etc
================
*/
#define	MAXPRINTMSG	4096
// QVR BEGIN: a print's redraw while loading, rate-limited (Con_Printf)
static const double con_printredraw_gap = 0.1;	// QVR: seconds between two prints' redraws
static double con_lastprintredraw = -1.0;		// QVR: the last one's Sys_DoubleTime; seat-shared: the one window
// QVR END
void Con_Printf (const char *fmt, ...)
{
	va_list		argptr;
	char		msg[MAXPRINTMSG];
	static qboolean	inupdate;

	va_start (argptr, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, argptr);
	va_end (argptr);

// also echo to debugging console
	Sys_Printf ("%s", Con_StripControlPrefixes (msg));

	// QVR BEGIN: background threads log only (no console buffer, no GL)
	// QVR: background file/map parsing may log, but must not touch the console buffer or GL.
	if (!VR_OnMainThread ())
		return;

	VR_TestConsolePrint (msg); // QVR: vr_waitprint's wait for a line
	VR_NoteConsolePrint (msg); // QVR: the voice notes' console ring (vr_notectx.cpp)
	// QVR END

	if (!con_initialized)
		return;

	if (cls.state == ca_dedicated)
		return;		// no graphics mode

// write it to the scrollable buffer
	Con_Print (msg);

// update the screen if the console is displayed
	if (cls.signon != SIGNONS && !scr_disabled_for_loading && !VR_LoadPanelOwnsWindow ()) // QVR: not over the map load's panel (vr/vr_shaderload.cpp)
	{
	// protect against infinite loop if something in SCR_UpdateScreen calls
	// Con_Printd
		// QVR BEGIN: at most every con_printredraw_gap s (startupfast: a redraw for each line of a burst, 72 lines
		// while the hub spawned, was seconds of the start-up on a flat screen); the frame after the burst draws its end
		double now = Sys_DoubleTime ();
		if (!inupdate && now - con_lastprintredraw >= con_printredraw_gap)
		{
			inupdate = true;
			con_lastprintredraw = now;
		// QVR END
			SCR_UpdateScreen ();
			inupdate = false;
		}
	}
}

/*
================
Con_DWarning -- ericw
 
same as Con_Warning, but only prints if "developer" cvar is set.
use for "exceeds standard limit of" messages, which are only relevant for developers
targetting vanilla engines
================
*/
void Con_DWarning (const char *fmt, ...)
{
	va_list		argptr;
	char		msg[MAXPRINTMSG];

	if (!developer.value)
		return;			// don't confuse non-developers with techie stuff...

	va_start (argptr, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, argptr);
	va_end (argptr);

	Con_SafePrintf ("\x02Warning: ");
	Con_Printf ("%s", msg);
}

/*
================
Con_Warning -- johnfitz -- prints a warning to the console
================
*/
void Con_Warning (const char *fmt, ...)
{
	va_list		argptr;
	char		msg[MAXPRINTMSG];

	va_start (argptr, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, argptr);
	va_end (argptr);

	Con_SafePrintf ("\x02Warning: ");
	Con_Printf ("%s", msg);
}

/*
================
Con_DPrintf

A Con_Printf that only shows up if the "developer" cvar is set
================
*/
void Con_DPrintf (const char *fmt, ...)
{
	va_list		argptr;
	char		msg[MAXPRINTMSG];

	if (!developer.value)
		return;			// don't confuse non-developers with techie stuff...

	va_start (argptr, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, argptr);
	va_end (argptr);

	Con_SafePrintf ("%s", msg); //johnfitz -- was Con_Printf
}

/*
================
Con_DPrintf2 -- johnfitz -- only prints if "developer" >= 2

currently not used
================
*/
void Con_DPrintf2 (const char *fmt, ...)
{
	va_list		argptr;
	char		msg[MAXPRINTMSG];

	if (developer.value >= 2)
	{
		va_start (argptr, fmt);
		q_vsnprintf (msg, sizeof(msg), fmt, argptr);
		va_end (argptr);
		Con_Printf ("%s", msg);
	}
}


/*
==================
Con_LinkPrintf

Prints text that opens a link when clicked
==================
*/
void Con_LinkPrintf (const char *addr, const char *fmt, ...)
{
	conlink_t	*link;
	size_t		len;
	va_list		argptr;
	char		msg[MAXPRINTMSG];
	char		*text;

	// QVR BEGIN: a dedicated server has no console text
	if (!con_initialized) // QVR: a dedicated server has no console text (con_totallines 0, divided by below): the text alone
	{
		va_start (argptr, fmt);
		q_vsnprintf (msg, sizeof(msg), fmt, argptr);
		va_end (argptr);
		Con_SafePrintf ("%s", msg);
		return;
	}
	// QVR END

	len = strlen (addr);
	link = (conlink_t *) VR_HeapMalloc (sizeof (conlink_t) + len + 1); // QVR: the VR heap
	if (!link)
		Sys_Error ("Con_LinkPrintf: out of memory on %" SDL_PRIu64 " bytes", (uint64_t)(sizeof (conlink_t) + len + 1));
	
	memcpy (link + 1, addr, len + 1);
	link->path			= (const char *)(link + 1);
	link->begin.line	= con_current;
	link->begin.col		= con_x;
	link->end			= link->begin;

	va_start (argptr, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, argptr);
	va_end (argptr);

	Con_SafePrintf ("\x02%s", msg);

	link->end.line	= con_current;
	link->end.col	= con_x;
	VEC_PUSH (con_links, link);

// Because of wrapping our text might actually start on the next line, so we skip leading spaces
	text = con_text + (link->begin.line % con_totallines)*con_linewidth + link->begin.col;
	while (Con_OfsCompare (&link->begin, &link->end) < 0)
	{
		if ((*text & 0x7f) != ' ')
			break;
		text++;
		if (++link->begin.col == con_linewidth)
		{
			link->begin.col = 0;
			link->begin.line++;
		}
	}
}


/*
==================
Con_SafePrintf

Okay to call even when the screen can't be updated
==================
*/
void Con_SafePrintf (const char *fmt, ...)
{
	va_list		argptr;
	char		msg[MAXPRINTMSG];
	int		temp;

	va_start (argptr, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, argptr);
	va_end (argptr);

	// QVR BEGIN: background threads: no loading flag race
	// QVR: never race the main thread's loading flag; Con_Printf keeps worker output in the log.
	if (!VR_OnMainThread ())
	{
		Con_Printf ("%s", msg);
		return;
	}
	// QVR END

	temp = scr_disabled_for_loading;
	scr_disabled_for_loading = true;
	Con_Printf ("%s", msg);
	scr_disabled_for_loading = temp;
}

/*
================
Con_CenterPrintf -- johnfitz -- pad each line with spaces to make it appear centered
================
*/
void Con_CenterPrintf (int linewidth, const char *fmt, ...) FUNC_PRINTF(2,3);
void Con_CenterPrintf (int linewidth, const char *fmt, ...)
{
	va_list	argptr;
	char	msg[MAXPRINTMSG]; //the original message
	char	line[MAXPRINTMSG]; //one line from the message
	char	spaces[21]; //buffer for spaces
	char	*src, *dst;
	int		len, s;

	va_start (argptr, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, argptr);
	va_end (argptr);

	linewidth = q_min(linewidth, con_linewidth);
	for (src = msg; *src; )
	{
		dst = line;
		while (*src && *src != '\n')
			*dst++ = *src++;
		*dst = 0;
		if (*src == '\n')
			src++;

		len = strlen(line);
		if (len < linewidth)
		{
			s = (linewidth-len)/2;
			memset (spaces, ' ', s);
			spaces[s] = 0;
			Con_Printf ("%s%s\n", spaces, line);
		}
		else
			Con_Printf ("%s\n", line);
	}
}

/*
==================
Con_LogCenterPrint -- johnfitz -- echo centerprint message to the console
==================
*/
void Con_LogCenterPrint (const char *str)
{
	if (!strcmp(str, con_lastcenterstring))
		return; //ignore duplicates

	if (cl.gametype == GAME_DEATHMATCH && con_logcenterprint.value != 2)
		return; //don't log in deathmatch

	strcpy(con_lastcenterstring, str);

	if (con_logcenterprint.value)
	{
		qboolean trailing_newline = *str && str[strlen (str) - 1] == '\n';
		double vr_saved[VR_CON_TIMES]; // QVR: the wrist gadget's log keeps its lines (the echo is not in it)
		vr_con_kind = -1; // QVR
		Con_Printf ("%s", Con_Quakebar(40));
		Con_CenterPrintf (40, trailing_newline ? "%s" : "%s\n", str);
		Con_Printf ("%s", Con_Quakebar(40));
		vr_con_kind = 0; // QVR
		memcpy (vr_saved, vr_con_times, sizeof (vr_saved)); // QVR
		Con_ClearNotify ();
		memcpy (vr_con_times, vr_saved, sizeof (vr_saved)); // QVR
	}
}

/*
==============================================================================

	TAB COMPLETION

==============================================================================
*/

//johnfitz -- tab completion stuff
//unique defs
char key_tabpartial[MAXCMDLINE];
// QVR BEGIN: Ironwail PR 539 (Jesse Elliott): the tab matches ranked, the exact one first
enum ConsoleMatchRank
{
	EXACT,
	PREFIX,
	INTERNAL
};
// QVR END
typedef struct tab_s
{
	const char	*name;
	const char	*type;
	struct tab_s	*next;
	struct tab_s	*prev;
	int			count;
	enum ConsoleMatchRank	rank; // QVR: Ironwail PR 539 (Jesse Elliott)
} tab_t;
tab_t	*tablist;

// QVR BEGIN: the tab matches kept as found, sorted when wanted
// QVR: the matches as found (Con_AddToTabList), sorted into tablist only when it is wanted (Con_FinishTabList: not for
// the hint typing updates, key by key).
static tab_t	**con_tab_found;
static tab_t	**con_tab_sortbuf;
static qboolean	con_tab_listed;
// QVR END

//defs from elsewhere
extern	cmd_function_t	*cmd_functions;
#define	MAX_ALIAS_NAME	32
typedef struct cmdalias_s
{
	struct cmdalias_s	*next;
	char	name[MAX_ALIAS_NAME];
	char	*value;
} cmdalias_t;
extern	cmdalias_t	*cmd_alias;

// QVR BEGIN: Ironwail PR 539 (Jesse Elliott): the order of the tab list (Con_FinishTabList sorts by it; upstream inserts by it)
int Con_CompareTabEntry (enum ConsoleMatchRank rank, const char* name, const tab_t* t)
{
	if (rank != t->rank) {
		return rank - t->rank;
	}
	return q_strnaturalcmp (name, t->name);
}

int Con_MatchRank (const char *name, const char *partial)
{
	if (q_strcasestr (name, partial) != name) {
		return INTERNAL; // partial not at start of string
	}
	else if (name[strlen(partial)])
	{
		return PREFIX; // partial prefixes whole string
	}
	else {
		return EXACT; // partial matches string exactly
	}
}
// QVR END

/*
============
Con_AddToTabList -- johnfitz

tablist is a doubly-linked loop, alphabetized by name
============
*/

// bash_partial is the string that can be expanded,
// aka Linux Bash shell. -- S.A.
static char	bash_partial[80];
static qboolean	bash_singlematch;

void Con_AddToTabList (const char *name, const char *partial, const char *type)
{
	tab_t	*t; // QVR: the tab matches kept as found (Con_FinishTabList sorts)
	char	*i_bash, *i_bash2;
	const char *i_name, *i_name2;
	int		namelen, typelen; // QVR: the tab matches kept as found
	enum ConsoleMatchRank rank; // QVR: Ironwail PR 539 (Jesse Elliott)

	if (!Con_Match (name, partial))
		return;

	rank = Con_MatchRank (name, partial); // QVR: Ironwail PR 539 (Jesse Elliott)

	if (!*bash_partial && bash_singlematch)
	{
		q_strlcpy (bash_partial, name, sizeof (bash_partial));
	}
	else
	{
		bash_singlematch = 0;
		i_bash = q_strcasestr (bash_partial, partial);
		i_name = q_strcasestr (name, partial);
		SDL_assert (i_bash);
		SDL_assert (i_name);
		if (i_name && i_bash)
		{
			i_bash2 = i_bash;
			i_name2 = i_name;
			// find max common between bash_partial and name (right side)
			while (*i_bash && q_toupper (*i_bash) == q_toupper (*i_name))
			{
				i_bash++;
				i_name++;
			}
			*i_bash = 0;
			// find max common between bash_partial and name (left side)
			while (i_bash2 != bash_partial && i_name2 != name &&
				q_toupper (i_bash2[-1]) == q_toupper (i_name2[-1]))
			{
				i_bash2--;
				i_name2--;
			}
			if (i_bash2 != bash_partial)
				memmove (bash_partial, i_bash2, strlen (i_bash2) + 1);
		}
	}

	// QVR: was mark = Hunk_LowMark (); (the matches kept: con_tab_found)
	namelen = (int) strlen (name) + 1;
	typelen = type ? (int) strlen (type) + 1 : 0;
	t = (tab_t *) Hunk_AllocName (sizeof (tab_t) + namelen + typelen, "tablist");
	t->name = (const char *) (t + 1);
	memcpy ((char *) t->name, name, namelen);
	if (type)
	{
		t->type = t->name + namelen;
		memcpy ((char *) t->type, type, typelen);
	}
	t->count = 1;
	t->rank = rank; // QVR: Ironwail PR 539 (Jesse Elliott)

	// QVR BEGIN: the tab matches sorted only when the list is wanted (Con_FinishTabList); was the insertion into tablist
	VEC_PUSH (con_tab_found, t); // QVR: kept in the order found, sorted only when the list is wanted (Con_FinishTabList)
}

/*
============
Con_FinishTabList -- QVR

The matches found (con_tab_found, in the order Con_AddToTabList was given them) as tablist: sorted by
Con_CompareTabEntry (the rank, then q_strnaturalcmp: one name has one rank, so a name found again still lies in the
run of its equals), those equal in it in the order found, a name found again counted on its first (its type kept), as Ironwail's
insertion made it, match by match (each a walk along the list: thousands of matches, "v" in the console, took
a quarter of a second a key). A merge sort: stable, n log n.
============
*/
static void Con_FinishTabList (void)
{
	size_t	n, i, j, width, lo, mid, hi, a, b, k, first, kept;
	tab_t	**src, **dst, **swap;

	if (con_tab_listed)
		return;
	con_tab_listed = true;
	tablist = NULL;
	n = VEC_SIZE (con_tab_found);
	if (!n)
		return;

	VEC_CLEAR (con_tab_sortbuf);
	Vec_Grow ((void **) &con_tab_sortbuf, sizeof (tab_t *), n);
	VEC_HEADER (con_tab_sortbuf).size = n;
	src = con_tab_found;
	dst = con_tab_sortbuf;
	for (width = 1; width < n; width *= 2)
	{
		for (lo = 0; lo < n; lo += 2 * width)
		{
			mid = q_min (lo + width, n);
			hi = q_min (lo + 2 * width, n);
			a = lo;
			b = mid;
			k = lo;
			while (a < mid && b < hi)
				dst[k++] = Con_CompareTabEntry (src[b]->rank, src[b]->name, src[a]) < 0 ? src[b++] : src[a++];
			while (a < mid)
				dst[k++] = src[a++];
			while (b < hi)
				dst[k++] = src[b++];
		}
		swap = src;
		src = dst;
		dst = swap;
	}

	// a name found again: counted on its first (the run of names equal in the sort holds both)
	kept = 0;
	for (i = 0; i < n; )
	{
		first = kept;
		for (j = i; j < n && (j == i || !Con_CompareTabEntry (src[j]->rank, src[j]->name, src[i])); j++)
		{
			for (k = first; k < kept; k++)
			{
				if (!strcmp (src[j]->name, src[k]->name))
				{
					src[k]->count++;
					break;
				}
			}
			if (k == kept)
				src[kept++] = src[j];
		}
		i = j;
	}

	for (i = 0; i < kept; i++)
	{
		src[i]->next = src[(i + 1) % kept];
		src[i]->prev = src[(i + kept - 1) % kept];
	}
	tablist = src[0];
	// QVR END
}

/*
============
Con_Match
============
*/
qboolean Con_Match (const char *str, const char *partial)
{
	return q_strcasestr (str, partial) != NULL;
}

/*
============
ParseCommand
============
*/
static const char *ParseCommand (void)
{
	char buf[MAXCMDLINE];
	const char *str = key_lines[edit_line] + 1; 
	const char *end = str + key_linepos - 1;
	const char *ret = str;
	const char *quote = NULL;

	while (*str && str != end)
	{
		char c = *str++;
		if (c == '\"')
		{
			if (!quote)
			{
				quote = ret; // save previous command boundary
				ret = str; // new command
			}
			else
			{
				ret = quote; // restore saved cursor
				quote = NULL;
			}
		}
		else if (c == ';')
			ret = str;
		else if (!quote && c == '/' && *str == '/')
			break;
	}

	while (*ret == ' ')
		ret++;

	q_strlcpy (buf, ret, sizeof (buf));
	if ((uintptr_t) (end - ret) < sizeof (buf))
		buf[end - ret] = '\0';
	end = buf + strlen (buf);

	Cmd_TokenizeString (buf);
	// last arg should always be the one we're trying to complete,
	// so we add a new empty one if the command ends with a space
	if (end != buf && end[-1] == ' ')
		Cmd_AddArg ("");

	return ret;
}

static qboolean CompleteFileList (const char *partial, void *param)
{
	filelist_item_t *file, **list = (filelist_item_t **) param;
	for (file = *list; file; file = file->next)
		Con_AddToTabList (file->name, partial, NULL);
	return true;
}

static qboolean CompleteFileListSingle (const char *partial, void *param)
{
	if (Cmd_Argc () < 3)
		CompleteFileList (partial, param);
	return true;
}

static qboolean CompleteBindKeys (const char *partial, void *unused)
{
	int i;

	// fall back to default tab completion after 1st arg (key name)
	if (Cmd_Argc () > 2)
		return false;

	for (i = 0; i < MAX_KEYS; i++)
	{
		const char *name = Key_KeynumToString (i);
		if (strcmp (name, "<UNKNOWN KEYNUM>") != 0)
			Con_AddToTabList (name, partial, Key_Seat ()->bindings[i]); // QVR: splitscreen: the seat's bindings
	}

	return true;
}

static qboolean CompleteUnbindKeys (const char *partial, void *unused)
{
	int i;

	// disable completion after 1st arg (key name)
	if (Cmd_Argc () > 2)
		return true;

	for (i = 0; i < MAX_KEYS; i++)
	{
		if (Key_Seat ()->bindings[i]) // QVR: splitscreen: the seat's bindings
		{
			const char *name = Key_KeynumToString (i);
			if (strcmp (name, "<UNKNOWN KEYNUM>") != 0)
				Con_AddToTabList (name, partial, Key_Seat ()->bindings[i]); // QVR: splitscreen: the seat's bindings
		}
	}

	return true;
}

typedef struct arg_completion_type_s
{
	const char		*command;
	qboolean		(*function) (const char *partial, void *param);
	void			*param;
} arg_completion_type_t;

static const arg_completion_type_t arg_completion_types[] =
{
	{ "map",					CompleteFileListSingle,	&extralevels },
	{ "changelevel",			CompleteFileListSingle,	&extralevels },
	{ "game",					CompleteFileList,		&modlist },
	{ "record",					CompleteFileListSingle,	&demolist },
	{ "playdemo",				CompleteFileListSingle,	&demolist },
	{ "timedemo",				CompleteFileListSingle,	&demolist },
	{ "load",					CompleteFileListSingle,	&savelist },
	{ "save",					CompleteFileListSingle,	&savelist },
	{ "sky",					CompleteFileListSingle,	&skylist },
	{ "bind",					CompleteBindKeys,		NULL },
	{ "unbind",					CompleteUnbindKeys,		NULL },
};

static const int num_arg_completion_types = Q_COUNTOF(arg_completion_types);

/*
============
BuildTabList -- johnfitz
============
*/
static void BuildTabList (const char *partial)
{
	cmdalias_t		*alias;
	cvar_t			*cvar;
	cmd_function_t	*cmd;
	int				i;

	tablist = NULL;
	VEC_CLEAR (con_tab_found); // QVR
	con_tab_listed = false;

	bash_partial[0] = 0;
	bash_singlematch = 1;

	ParseCommand ();

	if (Cmd_Argc () >= 2)
	{
		cvar = Cvar_FindVar (Cmd_Argv (0));
		if (cvar)
		{
		// cvars can only have one argument
			if (Cmd_Argc () == 2 && cvar->completion)
				cvar->completion (cvar, partial);
			return;
		}

		cmd = Cmd_FindCommand (Cmd_Argv (0));
		if (cmd && cmd->completion)
		{
			cmd->completion (partial);
			return;
		}

		for (i=0; i<num_arg_completion_types; i++)
		{
		// arg_completion contains a command we can complete the arguments
		// for (like "map") and a list of all the maps.
			arg_completion_type_t arg_completion = arg_completion_types[i];

			if (!q_strcasecmp (Cmd_Argv (0), arg_completion.command))
			{
				if (arg_completion.function (partial, arg_completion.param))
					return;
				break;
			}
		}
	}

	if (!*partial)
		return;

	cvar = Cvar_FindVarAfter ("", CVAR_NONE);
	for ( ; cvar ; cvar=cvar->next)
		if (q_strcasestr (cvar->name, partial))
			Con_AddToTabList (cvar->name, partial, "cvar");

	for (cmd=cmd_functions ; cmd ; cmd=cmd->next)
		if (cmd->srctype != src_server && q_strcasestr (cmd->name, partial) && !Cmd_IsReservedName (cmd->name))
			Con_AddToTabList (cmd->name, partial, "command");

	for (alias=cmd_alias ; alias ; alias=alias->next)
		if (q_strcasestr (alias->name, partial))
			Con_AddToTabList (alias->name, partial, "alias");

	VR_TunableTabList (partial); // QVR: tuning constants typed bare
}

/*
============
Con_FormatTabMatch
============
*/
static void Con_FormatTabMatch (const tab_t *t, char *dst, size_t dstsize)
{
	char tinted[MAXCMDLINE];

	COM_TintSubstring (t->name, bash_partial, tinted, sizeof (tinted));

	if (!t->type)
		q_strlcpy (dst, tinted, dstsize);
	else if (t->type[0] == '#' && !t->type[1])
		q_snprintf (dst, dstsize, "%s (%d)", tinted, t->count);
	else
		q_snprintf (dst, dstsize, "%s (%s)", tinted, t->type);
}

/*
============
Con_PrintTabList
============
*/
static void Con_PrintTabList (void)
{
	char	buf[MAXCMDLINE];
	int		i, maxlen, cols, matches, total;
	tab_t	*t;

	Con_FinishTabList (); // QVR
// determine maximum item length
	matches = maxlen = 0;
	t = tablist;
	do
	{
		Con_FormatTabMatch (t, buf, sizeof (buf));
		total = (int) strlen (buf);
		maxlen = q_max (maxlen, total);
		t = t->next;
		++matches;
	} while (t != tablist);

// determine number of columns
	if (!maxlen)
		return;
	maxlen += 3;										// indent
	maxlen = q_max (maxlen, 8);							// min width
	maxlen = (maxlen + 3) & ~3;							// round up to multiple of 4
	cols = q_max (con_linewidth, maxlen) / maxlen;
	if (con_maxcols.value >= 1.f)
		cols = q_min (cols, (int) con_maxcols.value);	// apply user limit
	if (matches < 6)									// single column if fewer than 6 matches
		cols = 1;

// print all matches
	Con_SafePrintf("\n");
	i = total = 0;
	t = tablist;
	do
	{
		Con_FormatTabMatch (t, buf, sizeof (buf));
		if (++i == cols)
		{
			i = 0;
			Con_SafePrintf ("   %s\n", buf);
		}
		else
			Con_SafePrintf ("   %*s", -(maxlen-3), buf);
		if (t->type && t->type[0] == '#' && !t->type[1])
			total += t->count;
		t = t->next;
	} while (t != tablist);
	if (i != 0)
		Con_SafePrintf ("\n");

	if (total > 0)
		Con_SafePrintf ("   %d unique matches (%d total)\n", matches, total);

	Con_SafePrintf("\n");
}

/*
============
Con_TabComplete -- johnfitz
============
*/
void Con_TabComplete (tabcomplete_t mode)
{
	char	partial[MAXCMDLINE];
	const char	*match;
	static char	*c;
	tab_t		*t;
	int		mark, i;

	key_tabhint[0] = '\0';
	if (mode == TABCOMPLETE_AUTOHINT)
	{
		key_tabpartial[0] = '\0';

	// only show completion hint when the cursor is at the end of the line
		if ((size_t)key_linepos >= sizeof (key_lines[edit_line]) || key_lines[edit_line][key_linepos])
			return;
	}

// if editline is empty, return
	if (key_lines[edit_line][1] == 0)
		return;

// get partial string (space -> cursor)
	if (!key_tabpartial[0]) //first time through, find new insert point. (Otherwise, use previous.)
	{
		//work back from cursor until you find a space, quote, semicolon, or prompt
		c = key_lines[edit_line] + key_linepos - 1; //start one space left of cursor
		while (*c!=' ' && *c!='\"' && *c!=';' && c!=key_lines[edit_line])
			c--;
		c++; //start 1 char after the separator we just found
	}
	for (i = 0; c + i < key_lines[edit_line] + key_linepos; i++)
		partial[i] = c[i];
	partial[i] = 0;

//trim trailing space becuase it screws up string comparisons
	if (i > 0 && partial[i-1] == ' ')
		partial[i-1] = 0;

// find a match
	mark = Hunk_LowMark();
	if (!key_tabpartial[0]) //first time through
	{
		q_strlcpy (key_tabpartial, partial, MAXCMDLINE);
		BuildTabList (key_tabpartial);

		// QVR BEGIN: the hint wants only the match: no list sorted for it
		// QVR: the hint wants only the match when it is the only one (else bash_partial): no list sorted for it
		if (mode == TABCOMPLETE_AUTOHINT)
		{
			if (!VEC_SIZE (con_tab_found))
				return;
			match = bash_singlematch ? con_tab_found[0]->name : bash_partial;
		}
		else
		{
			Con_FinishTabList (); // QVR
			if (!tablist)
				return;

			// print list if length > 1 and action is user-initiated
			if (tablist->next != tablist && mode == TABCOMPLETE_USER)
				Con_PrintTabList ();

	//	match = tablist->name;
	// First time, just show maximum matching chars -- S.A.
			match = bash_singlematch ? tablist->name : bash_partial;
		}
		// QVR END
	}
	else
	{
		BuildTabList (key_tabpartial);
		Con_FinishTabList (); // QVR

		if (!tablist)
			return;

		//find current match -- can't save a pointer because the list will be rebuilt each time
		t = tablist;
		match = Key_Seat ()->down[K_SHIFT] ? t->prev->name : t->name; // QVR: splitscreen: the seat's keys
		do
		{
			if (!q_strcasecmp (t->name, partial))
			{
				match = Key_Seat ()->down[K_SHIFT] ? t->prev->name : t->next->name; // QVR: splitscreen: the seat's keys
				break;
			}
			t = t->next;
		} while (t != tablist);
	}

	if (mode == TABCOMPLETE_AUTOHINT)
	{
		size_t len = strlen (partial);
		match = q_strcasestr (match, partial);
		if (match && match[len])
			q_strlcpy (key_tabhint, match + len, sizeof (key_tabhint));
		Hunk_FreeToLowMark (mark);
		key_tabpartial[0] = '\0';
		return;
	}

// insert new match into edit line
	q_strlcpy (partial, match, MAXCMDLINE); //first copy match string
	q_strlcat (partial, key_lines[edit_line] + key_linepos, MAXCMDLINE); //then add chars after cursor
	*c = '\0';	//now copy all of this into edit line
	q_strlcat (key_lines[edit_line], partial, MAXCMDLINE);
	key_linepos = c - key_lines[edit_line] + Q_strlen(match); //set new cursor position
	if (key_linepos >= MAXCMDLINE)
		key_linepos = MAXCMDLINE - 1;

	match = NULL;
	Hunk_FreeToLowMark (mark);

// if cursor is at end of string, let's append a space to make life easier
	if (key_linepos < MAXCMDLINE - 1 &&
	    key_lines[edit_line][key_linepos] == 0 && bash_singlematch)
	{
		key_lines[edit_line][key_linepos] = ' ';
		key_linepos++;
		key_lines[edit_line][key_linepos] = 0;
		key_tabpartial[0] = 0; // restart cycle
	// S.A.: the map argument completion (may be in combination with the bash-style
	// display behavior changes, causes weirdness when completing the arguments for
	// the changelevel command. the line below "fixes" it, although I'm not sure about
	// the reason, yet, neither do I know any possible side effects of it:
		c = key_lines[edit_line] + key_linepos;

		Con_TabComplete (TABCOMPLETE_AUTOHINT);
	}
}

// QVR BEGIN: con_tab_selftest (the tab list's order: the exact match, the names the partial begins, those it lies inside)
/*
============
Con_TabSelftest_f -- QVR

con_tab_selftest: the tab list's order (the exact match first, then the names the partial begins, then those it
lies inside; natural order within each), a name found again counted on its first, what Tab, Tab again and Shift+Tab
put on the line, and the time of the list for "v" (thousands of names). Ends on "con_tab_selftest: N passed, M failed".
============
*/
static const struct { const char *name, *type; } con_tabtest_found[] =
{
	{"zabc", "cvar"}, {"abc10", "cvar"}, {"abc", "cvar"}, {"abc2", "command"}, {"xabcx", "cvar"},
	{"abc", "command"}, {"ABC", "alias"}, {"abcd", "cvar"}, {"aabc", "cvar"}, {"zabc", "alias"},
};
static const char *const con_tabtest_want[] = {"abc", "ABC", "abc2", "abc10", "abcd", "aabc", "xabcx", "zabc"};

static void Con_TabSelftest_Check (int counts[2], qboolean ok, const char *what)
{
	if (ok)
		counts[0]++;
	else
	{
		counts[1]++;
		Con_SafePrintf ("con_tab_selftest: FAILED %s\n", what);
	}
}

static void Con_TabSelftest_Reset (void)
{
	tablist = NULL;
	VEC_CLEAR (con_tab_found);
	con_tab_listed = false;
	bash_partial[0] = 0;
	bash_singlematch = 1;
}

// the list in order: no rank before a better one, natural order within a rank, no name twice, a closed loop
static qboolean Con_TabSelftest_Ordered (void)
{
	tab_t	*t, *u;

	if (!tablist)
		return false;
	t = tablist;
	do
	{
		if (t->next->prev != t)
			return false;
		if (t->next != tablist && Con_CompareTabEntry (t->rank, t->name, t->next) > 0)
			return false;
		for (u = t->next; u != tablist && !Con_CompareTabEntry (t->rank, t->name, u); u = u->next)
			if (!strcmp (t->name, u->name))
				return false;
		t = t->next;
	} while (t != tablist);
	return true;
}

static void Con_TabSelftest_SetLine (const char *text)
{
	q_snprintf (key_lines[edit_line], MAXCMDLINE, "]%s", text);
	key_linepos = (int) strlen (key_lines[edit_line]);
}

static qboolean Con_TabSelftest_LineIs (const char *text)
{
	return !strcmp (key_lines[edit_line] + 1, text);
}

static void Con_TabSelftest_f (void)
{
	const char	*partial = "volume"; // a cvar's whole name that also lies inside others (bgmvolume)
	char		savedline[MAXCMDLINE], savedpartial[MAXCMDLINE], savedhint[MAXCMDLINE];
	char		first[MAXCMDLINE], second[MAXCMDLINE], third[MAXCMDLINE], last[MAXCMDLINE], common[MAXCMDLINE];
	int			savedpos, mark, matches;
	size_t		i;
	qboolean	savedshift, ok;
	tab_t		*t;
	double		t0, best;
	int			counts[2] = {0, 0}; // passed, failed

	q_strlcpy (savedline, key_lines[edit_line], sizeof (savedline));
	q_strlcpy (savedpartial, key_tabpartial, sizeof (savedpartial));
	q_strlcpy (savedhint, key_tabhint, sizeof (savedhint));
	savedpos = key_linepos;
	savedshift = Key_Seat ()->down[K_SHIFT];
	Key_Seat ()->down[K_SHIFT] = false;

// the order and the names found twice, on a list given by hand
	mark = Hunk_LowMark ();
	Con_TabSelftest_Reset ();
	for (i = 0; i < countof (con_tabtest_found); i++)
		Con_AddToTabList (con_tabtest_found[i].name, "abc", con_tabtest_found[i].type);
	Con_FinishTabList ();
	ok = tablist != NULL;
	for (i = 0, t = tablist; ok && i < countof (con_tabtest_want); i++, t = t->next)
		ok = !strcmp (t->name, con_tabtest_want[i]);
	Con_TabSelftest_Check (counts, ok && t == tablist, "order: exact, then begins, then inside, natural within each");
	Con_TabSelftest_Check (counts, Con_TabSelftest_Ordered (), "hand list ordered, no name twice, a closed loop");
	Con_TabSelftest_Check (counts, tablist && tablist->count == 2 && tablist->type && !strcmp (tablist->type, "cvar"),
		"a name found again is counted on its first, whose type stays");
	Con_TabSelftest_Check (counts, tablist && tablist->next->count == 1 && !strcmp (tablist->next->type, "alias"),
		"a name differing only in case stays, after the one found before it");
	Con_TabSelftest_Check (counts, tablist && tablist->prev->count == 2 && !strcmp (tablist->prev->type, "cvar"),
		"a name found again among those the partial lies inside");
	Con_TabSelftest_Check (counts, !strcmp (bash_partial, "abc") && !bash_singlematch, "the common part of the hand list");
	Hunk_FreeToLowMark (mark);

// the real list: a cvar's name that lies inside other names
	first[0] = second[0] = third[0] = last[0] = '\0';
	Con_TabSelftest_SetLine (partial);
	mark = Hunk_LowMark ();
	BuildTabList (partial);
	Con_FinishTabList ();
	Con_TabSelftest_Check (counts, Cvar_FindVar (partial) && Cvar_FindVar ("bgmvolume") && tablist && tablist->next != tablist,
		"the cvars volume and bgmvolume are there");
	Con_TabSelftest_Check (counts, Con_TabSelftest_Ordered (), "real list ordered, no name twice, a closed loop");
	if (tablist)
	{
		q_strlcpy (first, tablist->name, sizeof (first));
		q_strlcpy (second, tablist->next->name, sizeof (second));
		q_strlcpy (third, tablist->next->next->name, sizeof (third));
		q_strlcpy (last, tablist->prev->name, sizeof (last));
		Con_TabSelftest_Check (counts, tablist->rank == EXACT && tablist->next->rank != EXACT && tablist->prev->rank == INTERNAL,
			"the exact match leads, one it lies inside is last");
	}
	Con_TabSelftest_Check (counts, !strcmp (first, partial), "the exact match is the list's first");
	Con_TabSelftest_Check (counts, !strcmp (bash_partial, partial) && !bash_singlematch, "the common part is the partial");
	Hunk_FreeToLowMark (mark);
	Con_SafePrintf ("con_tab_selftest: \"%s\" lists %s, %s, %s ... %s\n", partial, first, second, third, last);

// Tab, Tab again, Shift+Tab: what is on the line
	key_tabpartial[0] = '\0';
	Con_TabComplete (TABCOMPLETE_USER);
	Con_TabSelftest_Check (counts, Con_TabSelftest_LineIs (partial), "Tab: the common part (the line as typed)");
	Con_TabComplete (TABCOMPLETE_USER);
	Con_TabSelftest_Check (counts, Con_TabSelftest_LineIs (second), "Tab again: the one after the exact match");
	Con_TabComplete (TABCOMPLETE_USER);
	Con_TabSelftest_Check (counts, Con_TabSelftest_LineIs (third), "a third Tab: the next in the list");
	Key_Seat ()->down[K_SHIFT] = true;
	Con_TabComplete (TABCOMPLETE_USER);
	Con_TabSelftest_Check (counts, Con_TabSelftest_LineIs (second), "Shift+Tab: one back");
	Con_TabComplete (TABCOMPLETE_USER);
	Con_TabSelftest_Check (counts, Con_TabSelftest_LineIs (first), "Shift+Tab: back on the exact match");
	Con_TabComplete (TABCOMPLETE_USER);
	Con_TabSelftest_Check (counts, Con_TabSelftest_LineIs (last), "Shift+Tab from the exact match: the list's last");
	Key_Seat ()->down[K_SHIFT] = false;
	Con_TabComplete (TABCOMPLETE_USER);
	Con_TabSelftest_Check (counts, Con_TabSelftest_LineIs (first), "Tab from the last: around to the exact match");

// a partial no name equals: Tab gives the common part, Tab again the list's first (or the one after the common part,
// when that is a name)
	Con_TabSelftest_SetLine ("olum");
	mark = Hunk_LowMark ();
	BuildTabList ("olum");
	Con_FinishTabList ();
	q_strlcpy (common, bash_partial, sizeof (common));
	first[0] = '\0';
	if (tablist)
	{
		q_strlcpy (first, tablist->name, sizeof (first));
		t = tablist;
		do
		{
			if (!q_strcasecmp (t->name, common))
			{
				q_strlcpy (first, t->next->name, sizeof (first));
				break;
			}
			t = t->next;
		} while (t != tablist);
	}
	Con_TabSelftest_Check (counts, Con_TabSelftest_Ordered (), "the list for \"olum\" ordered, no name twice");
	Hunk_FreeToLowMark (mark);
	key_tabpartial[0] = '\0';
	Con_TabComplete (TABCOMPLETE_USER);
	Con_TabSelftest_Check (counts, common[0] && Con_TabSelftest_LineIs (common), "Tab on \"olum\": the common part");
	Con_TabComplete (TABCOMPLETE_USER);
	Con_TabSelftest_Check (counts, first[0] && Con_TabSelftest_LineIs (first), "Tab again on \"olum\": the first of the list");

// the time of the list for "v" (the most names): the best of 20
	Con_TabSelftest_SetLine ("v");
	matches = 0;
	best = 1e9;
	ok = true;
	for (i = 0; i < 20; i++)
	{
		mark = Hunk_LowMark ();
		t0 = Sys_DoubleTime ();
		BuildTabList ("v");
		Con_FinishTabList ();
		best = q_min (best, Sys_DoubleTime () - t0);
		if (!i)
		{
			matches = (int) VEC_SIZE (con_tab_found);
			ok = Con_TabSelftest_Ordered ();
		}
		Hunk_FreeToLowMark (mark);
	}
	Con_SafePrintf ("con_tab_selftest: \"v\" %d matches listed in %.2f ms (best of 20)\n", matches, best * 1000.0);
	Con_TabSelftest_Check (counts, ok, "the list for \"v\" ordered, no name twice");
	Con_TabSelftest_Check (counts, matches > 1000 && best < 0.05, "the list for \"v\": over 1000 names in under 50 ms");

	Con_TabSelftest_Reset ();
	q_strlcpy (key_lines[edit_line], savedline, MAXCMDLINE);
	q_strlcpy (key_tabpartial, savedpartial, sizeof (key_tabpartial));
	q_strlcpy (key_tabhint, savedhint, sizeof (key_tabhint));
	key_linepos = savedpos;
	Key_Seat ()->down[K_SHIFT] = savedshift;
	Con_SafePrintf ("con_tab_selftest: %d passed, %d failed\n", counts[0], counts[1]);
}
// QVR END

/*
==============================================================================

DRAWING

==============================================================================
*/

/*
================
Con_NotifyAlpha
================
*/
static float Con_NotifyAlpha (double time)
{
	float fade;
	if (!time)
		return 0.f;
	fade = q_max (con_notifyfade.value * con_notifyfadetime.value, 0.f);
	time += con_notifytime.value + fade - realtime;
	if (time <= 0.f)
		return 0.f;
	if (!fade)
		return 1.f;
	time = time / fade;
	return q_min (time, 1.0);
}

/*
================
Con_DrawNotify

Draws the last few lines of output transparently over the game top
================
*/
#include "vr/iw/console_notifyview.c" // QVR: the notify lines in view, per seat (Con_NotifyViewLine, Con_NotifyShown, vr_notify_info) (moved out as it was)

void Con_DrawNotify (void)
{
	int	i, x, v;
	const char	*text;
	float	alpha;
	qboolean	onwrist = VR_NotifyOnWrist (); // QVR: the wrist gadget shows them instead

	GL_SetCanvas (CANVAS_CONSOLE); //johnfitz
	v = vid.conheight; //johnfitz

	for (i = Con_NotifyFirst (); i <= con_current; i++) // QVR: (the current seat's tile's: splitscreen)
	{
		if (onwrist) // QVR: on the wrist
			continue;
		if (!(text = Con_NotifyViewLine (i, &alpha))) // QVR: (the hologram's or the console's alone)
			continue;

		clearnotify = 0;

		GL_SetCanvasColor (1.f, 1.f, 1.f, alpha);
		if (con_notifycenter.value)
		{
			int len = con_linewidth;
			while (len > 0 && text[len - 1] == ' ')
				--len;
			for (x = 0; x < len; x++)
				Draw_Character ((con_linewidth - len)*4 + x*8, v + 16, text[x]);
		}
		else
			for (x = 0; x < con_linewidth; x++)
				Draw_Character ((x+1)<<3, v, text[x]);
		GL_SetCanvasColor (1.f, 1.f, 1.f, 1.f);

		v += 8;

		scr_tileclear_updates = 0; //johnfitz
	}

	if (key_dest == key_message)
	{
		clearnotify = 0;

		if (chat_team)
		{
			Draw_String (8, v, "say_team:");
			x = 11;
		}
		else
		{
			Draw_String (8, v, "say:");
			x = 6;
		}

		// QVR (textedit): scrolled to the caret, the selection highlighted (vr/vr_textedit.h)
		{
			// QVR BEGIN: textedit: the chat line scrolled to its caret
			textedit_t te = Key_GetChatEdit ();
			int visible = q_max (con_linewidth - x - 1, 1);
			int first = TextEdit_FirstShown (&te, visible);
			TextEdit_DrawSelection (&te, first, visible, (float) (x<<3), (float) v, 8.f, 8.f, 0.6f);
			text = Key_GetChatBuffer() + first;
			for (i = 0; text[i] && i < visible; i++)
				Draw_Character ((x+i)<<3, v, text[i]);
			Draw_Character ((x + te.caret - first)<<3, v, 10 + ((int)(realtime*con_cursorspeed)&1));
			// QVR END
		}
		// QVR: was the cursor at the line's end (textedit: at the caret, above)
		v += 8;

		scr_tileclear_updates = 0; //johnfitz
	}
}

/*
================
Con_DrawInput -- johnfitz -- modified to allow insert editing

The input line scrolls horizontally if typing goes beyond the right edge
================
*/
extern	qpic_t *pic_ovr, *pic_ins; //johnfitz -- new cursor handling

#include "vr/iw/console_shapes.c" // QVR: consolemod: the menus' shapes on the console canvas (Con_Box, Con_DrawStringTint) (moved out as it was)

/*
================
Con_DrawInput -- johnfitz -- modified to allow insert editing

The input line scrolls horizontally if typing goes beyond the right edge
================
*/
// QVR BEGIN: consolemod: the line's first character shown
// The first character of the line shown (a long line scrolled to its caret).
static int Con_InputFirstShown (void)
{
	return key_linepos >= con_linewidth ? 1 + key_linepos - con_linewidth : 0;
}
// QVR END

void Con_DrawInput (void)
{
	const char *workline = key_lines[edit_line];
	// QVR BEGIN: consolemod and textedit: the prompt on its own row, the selection, the console's alpha
	int	i, ofs, len, y, boxtop, boxbottom;

	if (key_dest != key_console && !con_forcedup)
		return;		// don't draw anything

	// QVR (consolemod): the prompt on its own row, a box with the menus' selected-row edge, the ']' in the accent
	Con_UpdateLayout ();
	y = con_layout.inputy;
	boxtop = con_layout.prompttop;
	boxbottom = boxtop + 8 + CON_PROMPT_PAD * 2;
	Con_Box (4, boxtop, vid.conwidth - 10, boxbottom, con_rgb_track, 0.95f, 2);
	Con_Box (4, boxtop + 1, 6, boxbottom - 1, con_rgb_accent, 0.9f, 0);

// prestep if horizontally scrolling
	ofs = Con_InputFirstShown ();

	len = strlen (workline);

// QVR (textedit): the selection's highlight behind the letters
	{
		textedit_t te = Key_LineEdit ();
		TextEdit_DrawSelection (&te, ofs, con_linewidth, 8.f, (float) y, 8.f, 8.f, 0.6f * con_drawalpha);
	}

// draw input string
	for (i = 0; i+ofs < len; i++)
	{
		if (i + ofs == 0)
		{
			char prompt[2] = {workline[0], 0};
			Con_DrawStringTint ((i+1)<<3, y, prompt, con_rgb_accent, 1.f);
		}
		else
			Draw_Character ((i+1)<<3, y, workline[i+ofs]);
	}

// draw tab completion hint
	if (key_tabhint[0])
	{
		GL_PushCanvasColor (1.0f, 1.0f, 1.0f, 0.75f * con_drawalpha);
		for (i = 0; key_tabhint[i] && i+1+len-ofs < con_linewidth+CON_MARGIN*2; i++)
			Draw_Character ((i+1+len-ofs)<<3, y, key_tabhint[i] | 0x80);
		GL_PopCanvasColor ();
	}

// johnfitz -- new cursor handling
	if (!((int)((realtime-key_blinktime)*con_cursorspeed) & 1))
	{
		i = key_linepos - ofs;
		Draw_Pic ((i+1)<<3, y, key_insert ? pic_ins : pic_ovr);
	// QVR END
	}
}

/*
================
Con_DrawSelectionHighlight
================
*/
static void Con_DrawSelectionHighlight (int x, int y, int line, float alpha)
{
	conofs_t	selbegin, selend;
	conofs_t	begin, end;
	size_t		len;

	if (!Con_GetNormalizedSelection (&selbegin, &selend))
		return;

	len = Con_StrLen (line);
	begin.line = line;
	begin.col = 0;
	end.line = line;
	end.col = len;

	// Highlight line ends (as in Notepad, Visual Studio etc.)
	if (end.line != selend.line && end.col == len)
		end.col++;

	// ...unless we would end up overlapping the console margin
	end.col = q_min (end.col, con_linewidth);

	if (!Con_IntersectRanges (&begin, &end, &selbegin, &selend))
		return;

	// QVR (consolemod): the menus' accent, the row's whole height (y its top)
	Draw_FillEx (x + begin.col*8, y, (end.col-begin.col)*8, con_layout.pitch, con_rgb_accent, 0.38f * alpha);
}

#include "vr/iw/console_drawbar.c" // QVR: consolemod: the timestamps, the scroll bar and the status bar drawn (moved out as it was)

/*
================
Con_DrawConsole -- johnfitz -- heavy revision

Draws the console with the solid background
The typing input line at the bottom should only be drawn if typing is allowed
================
*/
void Con_DrawConsole (int lines, qboolean drawbg, qboolean drawinput)
{
	// QVR BEGIN: consolemod: the log in the layout's rows, timestamps, the scroll bar and the bar, the theme
	int	x, y, j, k, sb;
	const char	*text;
	qboolean forced;
	float alpha;
	char buf[64];

	Con_UpdateMouseState ();

	if (lines <= 0)
		return;

	con_vislines = lines * vid.conheight / glheight;
	GL_SetCanvas (CANVAS_CONSOLE);
	Con_UpdateLayout ();

// draw the background
	if (drawbg)
	{
		Draw_ConsoleBackground ();
		if (con_theme.value) // QVR (consolemod): the menus' warm dark over Quake's picture
		{
			con_drawalpha = 1.f;
			Con_Box (0, 0, vid.conwidth, vid.conheight, con_rgb_panel, 0.78f * (con_forcedup ? 1.f : scr_conalpha.value), 0);
		}
	}

// fade out during live previews for console options when there's no active game
	forced = con_forcedup && M_WantsConsole (&alpha);
	if (!forced)
		alpha = 1.f;
	con_drawalpha = alpha;
	GL_PushCanvasColor (1.f, 1.f, 1.f, alpha);

// draw the buffer text (QVR, consolemod: rows con_layout.pitch apart up from the log's bottom; the bottom one the
// scrollback's notice while scrolled back)
	sb = (con_backscroll) ? 1 : 0;

	for (k = sb; k < con_layout.rows; k++)
	{
		j = con_current - con_backscroll - k;
		if (j < 0 || j <= con_current - con_used)
			continue;
		Con_DrawSelectionHighlight (8, Con_RowY (k) - con_layout.textofs, j, alpha);
	}

	for (k = sb; k < con_layout.rows; k++)
	{
		conofs_t ofs;
		j = con_current - con_backscroll - k;
		if (j < 0 || j <= con_current - con_used)
			continue;
		y = Con_RowY (k);
		text = con_text + (j % con_totallines)*con_linewidth;
		ofs.line = j;
		for (x = 0; x < con_linewidth; x++)
		{
			char c = text[x];
			ofs.col = x;
			if (con_hotlink && Con_OfsInRange (&ofs, &con_hotlink->begin, &con_hotlink->end))
			{
				if (Key_Seat ()->down[K_MOUSE1])
					c &= 0x7f;
				Draw_Character ((x + 1)<<3, y + 2, '_' | (c & 0x80));
			}
			Draw_Character ((x + 1)<<3, y, c);
		}
		if (con_timestamps.value)
			Con_DrawStamp (j, y, k == con_layout.rows - 1);
	}

// draw the scrollback notice (QVR, consolemod: was a row of arrows)
	if (con_backscroll && con_layout.rows > 0)
	{
		y = Con_RowY (0);
		Con_Box (8, y - con_layout.textofs, vid.conwidth - 10, y - con_layout.textofs + con_layout.pitch, con_rgb_hover, 0.55f, 2);
		q_snprintf (buf, sizeof (buf), "%d lines below (Ctrl+End: back down)", con_backscroll);
		Con_DrawStringTint ((vid.conwidth - (int) strlen (buf) * 8) / 2, y, buf, con_rgb_accent, 1.f);
	}

// draw the input prompt, user text, and cursor
	if (drawinput)
		Con_DrawInput ();

// QVR (consolemod): the scroll bar, and the status bar (the version number in its bottom right)
	Con_DrawScrollbar ();
	Con_DrawBar ();

	GL_PopCanvasColor ();
	con_drawalpha = 1.f;
	// QVR END
}

#include "vr/iw/console_view.c" // QVR: consolemod: con_view, the console's buttons as a command, and its self-test (moved out as it was)

/*
==================
Con_NotifyBox
==================
*/
void Con_NotifyBox (const char *text)
{
	double		t1, t2;
	int		lastkey, lastchar;

// during startup for sound / cd warnings
	Con_Printf ("\n\n%s", Con_Quakebar(40)); //johnfitz
	Con_Printf ("%s", text);
	Con_Printf ("Press a key.\n");
	Con_Printf ("%s", Con_Quakebar(40)); //johnfitz

	IN_DeactivateForConsole();
	key_dest = key_console;

	Key_BeginInputGrab ();
	do
	{
		t1 = Sys_DoubleTime ();
		SCR_UpdateScreen ();
		Sys_SendKeyEvents ();
		Key_GetGrabbedInput (&lastkey, &lastchar);
		Sys_Sleep (16);
		t2 = Sys_DoubleTime ();
		realtime += t2-t1;		// make the cursor blink
	} while (lastkey == -1 && lastchar == -1);
	Key_EndInputGrab ();

	Con_Printf ("\n");
	IN_Activate();
	key_dest = key_game;
	realtime = 0;		// put the cursor back to invisible
}


void LOG_Init (quakeparms_t *parms)
{
	time_t	inittime;
	char	session[24];

	atexit (LOG_AtExit); // QVR: the buffered lines (above) out at exit() (Sys_Error's, the bug report's)
	if (!COM_CheckParm("-condebug"))
		return;

	inittime = time (NULL);
	strftime (session, sizeof(session), "%m/%d/%Y %H:%M:%S", localtime(&inittime));
	// QVR BEGIN: -condebugfile: the log elsewhere (the multiplayer harness)
	// QVR: -condebugfile <path>: the log there instead (several games sharing one basedir: the multiplayer harness)
	if (COM_CheckParm ("-condebugfile") && COM_CheckParm ("-condebugfile") + 1 < com_argc)
		q_strlcpy (logfilename, com_argv[COM_CheckParm ("-condebugfile") + 1], sizeof(logfilename));
	else
		q_snprintf (logfilename, sizeof(logfilename), "%s/qconsole.log", parms->basedir);
	// QVR END

//	unlink (logfilename);

	log_fd = open (logfilename, O_WRONLY | O_CREAT | O_TRUNC, 0666);
	if (log_fd == -1)
	{
		fprintf (stderr, "Error: Unable to create log file %s\n", logfilename);
		return;
	}

	Con_DebugLog (va("LOG started on: %s \n", session));

}

#include "vr/iw/console_logrun.c" // QVR: LOG_OpenRun, the run's console.log opened (moved out as it was)

void LOG_Close (void)
{
	// QVR BEGIN: the buffered log flushed and the run's console.log closed
	SDL_AtomicLock (&log_lock);
	LOG_FlushLocked ();
	if (log_fd != -1)
		close (log_fd);
	if (log_run_fd != -1)
		close (log_run_fd);
	log_fd = log_run_fd = -1;
	SDL_AtomicUnlock (&log_lock);
	// QVR END
}

