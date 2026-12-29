/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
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

// QVR BEGIN: includes (includes rounds: explicit lists, quakedef.h split)
#include "q_stdinc.h"
#include "q_items.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "vid.h"
#include "screen.h"
#include "client.h"
#include "vr/vr_textedit.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "glquake.h"
#include "host.h"
#include "filelist.h"
#include "arch_def.h"
#include "q_ctype.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_phys.h"
#include "vr/vr_api_client.h"
// QVR END

/* key up events are sent even if in console mode */

#define		HISTORY_FILE_NAME "history.txt"

char		key_lines[CMDLINES][MAXCMDLINE];
char		key_tabhint[MAXCMDLINE];

int		key_linepos;
int		key_insert = 1;	//johnfitz -- insert key toggle (for editing)
double		key_blinktime; //johnfitz -- fudge cursor blinking to make it easier to spot in certain cases

int		edit_line = 0;
int		history_line = 0;

keydest_t	key_dest;

// QVR BEGIN: splitscreen: the seat's key destination; was keybindings[], consolekeys[], menubound[], keydown[] (per seat: seatkeys_t)
// QVR: splitscreen phase 9 (keys.h): where the current seat's keys go
keydest_t Key_SeatDest (void)
{
	int seat = CL_SeatIndex ();
	if (VR_SeatOwnKeyDest ()) // (mixedseats phase 3: beside a desk seat key_dest is the seat's own)
		return key_dest;
	if (!VR_SeatMenusOn ())
		return key_dest;
	if (key_dest == key_menu)
		return seat == VR_MenuSeatOwner () ? key_menu : key_game; // (splitopts: the menu is its opener's)
	return seat == 0 ? key_dest : key_game;
}

qboolean	consolekeys[MAX_KEYS];	// if true, can't be rebound while in console -- seat-shared: a table set once (Key_Init)
qboolean	menubound[MAX_KEYS];	// if true, can't be rebound while in menu -- seat-shared: a table set once (Key_Init)
// QVR: splitscreen: keydown[] and keybindings[] are a seat's (seatkeys_t, keys.h; Key_Seat)
int		key_lastpress = -1; // QVR: the last key pressed (Key_EventWithKeycode)
// QVR END

typedef struct
{
	const char	*name;
	int		keynum;
} keyname_t;

static const keyname_t keynames[] =
{
	{"TAB", K_TAB},
	{"ENTER", K_ENTER},
	{"ESCAPE", K_ESCAPE},
	{"SPACE", K_SPACE},
	{"BACKSPACE", K_BACKSPACE},
	{"UPARROW", K_UPARROW},
	{"DOWNARROW", K_DOWNARROW},
	{"LEFTARROW", K_LEFTARROW},
	{"RIGHTARROW", K_RIGHTARROW},

	{"ALT", K_ALT},
	{"CTRL", K_CTRL},
	{"SHIFT", K_SHIFT},

	{"KP_NUMLOCK", K_KP_NUMLOCK},
	{"KP_SLASH", K_KP_SLASH},
	{"KP_STAR", K_KP_STAR},
	{"KP_MINUS", K_KP_MINUS},
	{"KP_HOME", K_KP_HOME},
	{"KP_UPARROW", K_KP_UPARROW},
	{"KP_PGUP", K_KP_PGUP},
	{"KP_PLUS", K_KP_PLUS},
	{"KP_LEFTARROW", K_KP_LEFTARROW},
	{"KP_5", K_KP_5},
	{"KP_RIGHTARROW", K_KP_RIGHTARROW},
	{"KP_END", K_KP_END},
	{"KP_DOWNARROW", K_KP_DOWNARROW},
	{"KP_PGDN", K_KP_PGDN},
	{"KP_ENTER", K_KP_ENTER},
	{"KP_INS", K_KP_INS},
	{"KP_DEL", K_KP_DEL},

	{"F1", K_F1},
	{"F2", K_F2},
	{"F3", K_F3},
	{"F4", K_F4},
	{"F5", K_F5},
	{"F6", K_F6},
	{"F7", K_F7},
	{"F8", K_F8},
	{"F9", K_F9},
	{"F10", K_F10},
	{"F11", K_F11},
	{"F12", K_F12},

	{"INS", K_INS},
	{"DEL", K_DEL},
	{"PGDN", K_PGDN},
	{"PGUP", K_PGUP},
	{"HOME", K_HOME},
	{"END", K_END},

	{"COMMAND", K_COMMAND},

	{"CAPSLOCK", K_CAPSLOCK},
	{"SCROLLLOCK", K_SCROLLLOCK},
	{"NUMLOCK", K_KP_NUMLOCK}, // Note: added a second time, without the KP_ prefix, for consistency with the other LOCK keys

	{"PRINTSCREEN", K_PRINTSCREEN},

	{"MOUSE1", K_MOUSE1},
	{"MOUSE2", K_MOUSE2},
	{"MOUSE3", K_MOUSE3},
	{"MOUSE4", K_MOUSE4},
	{"MOUSE5", K_MOUSE5},

	{"PAUSE", K_PAUSE},

	{"MWHEELUP", K_MWHEELUP},
	{"MWHEELDOWN", K_MWHEELDOWN},

	{"SEMICOLON", ';'},	// because a raw semicolon seperates commands

	{"BACKQUOTE", '`'},	// because a raw backquote may toggle the console
	{"TILDE", '~'},		// because a raw tilde may toggle the console

	{"LTHUMB", K_LTHUMB},
	{"RTHUMB", K_RTHUMB},
	{"LSHOULDER", K_LSHOULDER},
	{"RSHOULDER", K_RSHOULDER},
	{"DPAD_UP", K_DPAD_UP},
	{"DPAD_DOWN", K_DPAD_DOWN},
	{"DPAD_LEFT", K_DPAD_LEFT},
	{"DPAD_RIGHT", K_DPAD_RIGHT},
	{"ABUTTON", K_ABUTTON},
	{"BBUTTON", K_BBUTTON},
	{"XBUTTON", K_XBUTTON},
	{"YBUTTON", K_YBUTTON},
	{"LTRIGGER", K_LTRIGGER},
	{"RTRIGGER", K_RTRIGGER},
	{"MISC1", K_MISC1},
	{"PADDLE1", K_PADDLE1},
	{"PADDLE2", K_PADDLE2},
	{"PADDLE3", K_PADDLE3},
	{"PADDLE4", K_PADDLE4},
	{"TOUCHPAD", K_TOUCHPAD},

	// Gamepad "Start" and "Back" buttons are always mapped to ESC/TAB.
	// We don't expose the key names in order to avoid having the player bind them in the console.
	//{"JOY_START", K_START},
	//{"JOY_BACK", K_BACK},
	{"BACK", K_BACK}, // QVR: a gamepad's Back / View / Select (padflat; in_sdl.c sent Tab for it)

	// Gamepad buttons with the "alt modifier" pressed
	{"LTHUMB_ALT", K_LTHUMB_ALT},
	{"RTHUMB_ALT", K_RTHUMB_ALT},
	{"LSHOULDER_ALT", K_LSHOULDER_ALT},
	{"RSHOULDER_ALT", K_RSHOULDER_ALT},
	{"DPAD_UP_ALT", K_DPAD_UP_ALT},
	{"DPAD_DOWN_ALT", K_DPAD_DOWN_ALT},
	{"DPAD_LEFT_ALT", K_DPAD_LEFT_ALT},
	{"DPAD_RIGHT_ALT", K_DPAD_RIGHT_ALT},
	{"ABUTTON_ALT", K_ABUTTON_ALT},
	{"BBUTTON_ALT", K_BBUTTON_ALT},
	{"XBUTTON_ALT", K_XBUTTON_ALT},
	{"YBUTTON_ALT", K_YBUTTON_ALT},
	{"LTRIGGER_ALT", K_LTRIGGER_ALT},
	{"RTRIGGER_ALT", K_RTRIGGER_ALT},
	{"MISC1_ALT", K_MISC1_ALT},
	{"PADDLE1_ALT", K_PADDLE1_ALT},
	{"PADDLE2_ALT", K_PADDLE2_ALT},
	{"PADDLE3_ALT", K_PADDLE3_ALT},
	{"PADDLE4_ALT", K_PADDLE4_ALT},
	{"TOUCHPAD_ALT", K_TOUCHPAD_ALT},

	{NULL,		0}
};

static const char *const xbox_names[K_GAMEPAD_COUNT] =
{
	#define GAMEPAD_KEY_NAME(keycode, value, xboxname, psname, nintendoname) xboxname,
	GAMEPAD_KEY_LIST (GAMEPAD_KEY_NAME)
	#undef GAMEPAD_KEY_NAME
};

static const char *const ps_names[K_GAMEPAD_COUNT] =
{
	#define GAMEPAD_KEY_NAME(keycode, value, xboxname, psname, nintendoname) psname,
	GAMEPAD_KEY_LIST (GAMEPAD_KEY_NAME)
	#undef GAMEPAD_KEY_NAME
};

static const char *const nintendo_names[K_GAMEPAD_COUNT] =
{
	#define GAMEPAD_KEY_NAME(keycode, value, xboxname, psname, nintendoname) nintendoname,
	GAMEPAD_KEY_LIST (GAMEPAD_KEY_NAME)
	#undef GAMEPAD_KEY_NAME
};

/*
==============================================================================

			LINE TYPING INTO THE CONSOLE

==============================================================================
*/

// QVR BEGIN: textedit: the console line edited by the one text-field editor; was PasteToConsole, Key_IsWordSeparator, Key_FindWordBoundary
// QVR (textedit): the line is edited by the one text-field editor every text entry uses (vr/vr_textedit.h): Shift
// selects, Ctrl moves and deletes by word, typing replaces the selection, Ctrl+A/C/X/V/Z/Y. The console's own keys
// (Enter, Tab completion, the history on Up and Down, Ctrl+Home/End and Page Up/Down scrolling, Insert's overtype,
// Right at the line's end taking the last line's letter) come first.
extern	char *con_text, key_tabpartial[MAXCMDLINE];
int		key_lineanchor = -1;	// QVR: seat-shared: the console is seat 1's (the line's selection's other end, -1: none)

static qboolean Key_CtrlDown (void)
{
#if defined(PLATFORM_OSX) || defined(PLATFORM_MAC)
	if (Key_Seat ()->down[K_COMMAND])
		return true;
#endif
	return Key_Seat ()->down[K_CTRL];
}

textedit_t Key_LineEdit (void)
{
	textedit_t te = TextEdit_Make (key_lines[edit_line], MAXCMDLINE, 1);
	te.caret = key_linepos;
	te.anchor = key_lineanchor;
	te.overtype = !key_insert;
	te.id = key_lines;	// (one field whichever history line is edited)
	TextEdit_Clamp (&te);
	return te;
}

void Key_LineEditDone (const textedit_t *te, int result)
{
	key_linepos = te->caret;
	key_lineanchor = TextEdit_Selection (te, NULL, NULL) ? te->anchor : -1;
	if (result == TEXTEDIT_CHANGED)
		key_tabpartial[0] = 0;
	if (result != TEXTEDIT_IGNORED)
	{
		key_blinktime = realtime;
		Con_TabComplete (TABCOMPLETE_AUTOHINT);
	}
}
// QVR END

/*
====================
Key_Console -- johnfitz -- heavy revision

Interactive line editing and console scrollback
====================
*/
// QVR: was extern char *con_text, key_tabpartial[MAXCMDLINE]; (moved up: textedit)
extern	int con_current, con_linewidth, con_vislines;

static	char key_currentline[MAXCMDLINE] = "";	// QVR: seat-shared: the console is seat 1's (the line typed while the history is walked)

void Key_Console (int key)
{
	// QVR: was static char current[MAXCMDLINE] (file scope: key_currentline)
	int	history_line_last;
	size_t		len;
	char *workline = key_lines[edit_line];
	// QVR BEGIN: textedit: the editor and the modifiers
	const qboolean ctrl = Key_CtrlDown ();
	const qboolean shift = Key_Seat ()->down[K_SHIFT];
	textedit_t te;
	int result;
	// QVR END

	switch (key)
	{
	case K_ENTER:
	case K_KP_ENTER:
	case K_ABUTTON:
		key_tabpartial[0] = 0;
		key_lineanchor = -1; // QVR: textedit: the selection dropped
		Cbuf_AddText (workline + 1);	// skip the prompt
		Cbuf_AddText ("\n");
		Con_Printf ("%s\n", workline);

		// If the last two lines are identical, skip storing this line in history 
		// by not incrementing edit_line
		if (strcmp(workline, key_lines[(edit_line - 1) & (CMDLINES - 1)]))
			edit_line = (edit_line + 1) & (CMDLINES - 1);

		history_line = edit_line;
		key_lines[edit_line][0] = ']';
		key_lines[edit_line][1] = 0; //johnfitz -- otherwise old history items show up in the new edit line
		key_linepos = 1;
		key_tabhint[0] = '\0';
		if (cls.state == ca_disconnected)
			SCR_UpdateScreen (); // force an update, because the command may take some time
		return;

	case K_TAB:
		key_lineanchor = -1; // QVR: textedit: the selection dropped
		Con_TabComplete (TABCOMPLETE_USER);
		return;

	// QVR: was the Backspace and Delete cases (textedit: TextEdit_Key)
	case K_HOME:
		if (ctrl && !shift) // QVR: textedit: Ctrl alone (Shift selects)
		{
			//skip initial empty lines
			int i, x;
			char *line;

			for (i = con_current - con_totallines + 1; i <= con_current; i++)
			{
				line = con_text + (i % con_totallines) * con_linewidth;
				for (x = 0; x < con_linewidth; x++)
				{
					if (line[x] != ' ')
						break;
				}
				if (x != con_linewidth)
					break;
			}
			con_backscroll = CLAMP(0, con_current-i%con_totallines-2, con_totallines-(glheight>>3)-1);
			Con_ForceMouseMove (); // QVR: textedit: the caret moves are the editor's
			return;
		}
		break; // QVR: textedit: the editor moves the caret

	case K_END:
		if (ctrl && !shift) // QVR: textedit: Ctrl alone (Shift selects)
		{
			con_backscroll = 0;
			// QVR BEGIN: textedit: the editor moves the caret
			Con_ForceMouseMove ();
			return;
		}
		break;
			// QVR END

	case K_PGUP:
	case K_MWHEELUP:
		Con_Scroll (ctrl ? ((con_vislines>>3) - 4) : 2); // QVR: textedit: Key_CtrlDown
		return;

	case K_PGDN:
	case K_MWHEELDOWN:
		Con_Scroll (ctrl ? -((con_vislines>>3) - 4) : -2); // QVR: textedit: Key_CtrlDown
		return;

	// QVR: was case K_LEFTARROW: (textedit: the arrows below)
	case K_DPAD_LEFT:
		key = K_LEFTARROW; // QVR: textedit: the editor moves the caret (was the word jump)
		break;

	case K_RIGHTARROW:
	case K_DPAD_RIGHT:
		key = K_RIGHTARROW; // QVR: textedit: the editor moves the caret
		len = strlen(workline);
		if ((int)len == key_linepos && !shift && !ctrl && key_lineanchor < 0) // QVR: textedit: the history's letter only with no selection or modifier
		{
			// at the line's end: the last line's letter in that column // QVR: textedit
			len = strlen(key_lines[(edit_line + (CMDLINES - 1)) & (CMDLINES - 1)]);
			if ((int)len <= key_linepos)
				return; // no character to get
			workline += key_linepos;
			*workline = key_lines[(edit_line + (CMDLINES - 1)) & (CMDLINES - 1)][key_linepos];
			workline[1] = 0;
			key_linepos++;
			Con_TabComplete (TABCOMPLETE_AUTOHINT); // QVR: textedit: the editor moves the caret otherwise
			return;
		}
		break; // QVR: textedit: was the word jump

	case K_UPARROW:
	case K_DPAD_UP:
		key_lineanchor = -1; // QVR: textedit: the selection dropped
		if (history_line == edit_line)
			Q_strcpy(key_currentline, workline); // QVR: no function-local static: key_currentline

		history_line_last = history_line;
		do
		{
			history_line = (history_line - 1) & (CMDLINES - 1);
		} while (history_line != edit_line && !key_lines[history_line][1]);

		if (history_line == edit_line)
		{
			history_line = history_line_last;
			return;
		}

		key_tabpartial[0] = 0;
		len = strlen(key_lines[history_line]);
		memmove(workline, key_lines[history_line], len+1);
		key_linepos = (int)len;
		Con_TabComplete (TABCOMPLETE_AUTOHINT);
		return;

	case K_DOWNARROW:
	case K_DPAD_DOWN:
		key_lineanchor = -1; // QVR: textedit: the selection dropped
		if (history_line == edit_line)
			return;

		key_tabpartial[0] = 0;

		do
		{
			history_line = (history_line + 1) & (CMDLINES - 1);
		} while (history_line != edit_line && !key_lines[history_line][1]);

		if (history_line == edit_line)
		{
			len = strlen(key_currentline); // QVR: no function-local static: key_currentline
			memcpy(workline, key_currentline, len+1);
		}
		else
		{
			len = strlen(key_lines[history_line]);
			memmove(workline, key_lines[history_line], len+1);
		}
		key_linepos = (int)len;
		Con_TabComplete (TABCOMPLETE_AUTOHINT);
		return;

	case K_INS:
		if (!shift && !ctrl) // QVR: textedit: Insert's overtype unmodified; was Shift+Ins paste
		{
			key_insert ^= 1; // QVR: textedit: was Ctrl+Ins copy and paste (the editor's Ctrl+C/V)
			return;
		}
		if (ctrl && !shift && key_lineanchor < 0) // QVR: textedit: Ctrl+C copies the console text with no line selection
		{
			Con_CopySelectionToClipboard (); // (no selection on the line: the console text's)
			return;
		}
		break;

	case 'a':
	case 'A':
		// QVR BEGIN: textedit: Ctrl+A selects the line, again the console text
		if (ctrl)
		{
			// Ctrl+A: the line selected; again (or an empty line): the console's whole text
			te = Key_LineEdit ();
			if (workline[1] && !(TextEdit_Selection (&te, NULL, NULL) && key_linepos == (int)strlen (workline) && key_lineanchor == 1))
				break;
			key_lineanchor = -1;
			Con_SelectAll ();
		// QVR END
			return;
		}
		break;

	case 'c':
	case 'C':
		if (ctrl && key_lineanchor < 0) // QVR: textedit: Ctrl+C with no line selection
		{
			/* Ctrl+C: the console text's selection copied, else the line dropped -- S.A */
			if (Con_CopySelectionToClipboard ())
				return;
			Con_Printf ("%s\n", workline);
			workline[0] = ']';
			workline[1] = 0;
			key_linepos = 1;
			history_line= edit_line;
			key_tabhint[0] = '\0';
			return;
		}
		break;
	}

	// QVR BEGIN: textedit: the other keys go to the editor
	te = Key_LineEdit ();
	result = TextEdit_Key (&te, key, shift, ctrl);
	Key_LineEditDone (&te, result);
	if (result != TEXTEDIT_IGNORED && (key == K_HOME || key == K_END))
		Con_ForceMouseMove ();
	// QVR END
}

void Char_Console (int key)
{
	textedit_t te = Key_LineEdit (); // QVR: textedit: typing is the editor's
	Key_LineEditDone (&te, TextEdit_Char (&te, key));
}

// QVR BEGIN: textedit: the console key in a menu (key_eatchar, Key_IsConsoleToggle)
//============================================================================

// QVR (textedit): the console key pressed in a menu: the character the system sends after it dropped (Char_Event)
static qboolean	key_eatchar;		// QVR: seat-shared: one desk keyboard
static int		key_eatkey = -1;	// QVR: seat-shared: (as key_eatchar) the key, its release ends the wait

// The key runs toggleconsole (its binding, the menus' seat).
qboolean Key_IsConsoleToggle (int key)
{
	const char *kb;
	if (key < 0 || key >= MAX_KEYS || key >= K_MOUSE_BEGIN)
		return false;
	kb = Key_Seat ()->bindings[key];
	return kb && !q_strcasecmp (kb, "toggleconsole");
}

// QVR (flatvoice): the key records a voice note while held (+voicenote, vr/vr_voicenotes.cpp): it does so in a menu too.
static qboolean Key_IsVoiceNote (int key)
{
	const char *kb;
	if (key < 0 || key >= MAX_KEYS)
		return false;
	kb = Key_Seat ()->bindings[key];
	return kb && !q_strcasecmp (kb, "+voicenote");
}
// QVR END

qboolean	chat_team = false;
static char	chat_buffer[MAXCMDLINE];
// QVR BEGIN: textedit: chat's caret and selection; was chat_bufferlen
static int	chat_caret = 0;		// QVR: seat-shared: chat is seat 1's (QVR textedit: its caret and selection, vr/vr_textedit.h)
static int	chat_anchor = -1;	// QVR: seat-shared: (as chat_caret)

static textedit_t Key_ChatEdit (void)
{
	textedit_t te = TextEdit_Make (chat_buffer, sizeof (chat_buffer), 0);
	te.caret = chat_caret;
	te.anchor = chat_anchor;
	TextEdit_Clamp (&te);
	return te;
}

static void Key_ChatEditDone (const textedit_t *te)
{
	chat_caret = te->caret;
	chat_anchor = TextEdit_Selection (te, NULL, NULL) ? te->anchor : -1;
}
// QVR END

const char *Key_GetChatBuffer (void)
{
	return chat_buffer;
}

int Key_GetChatMsgLen (void)
{
	// QVR BEGIN: textedit: the chat line's length and its editor field
	return (int) strlen (chat_buffer);
}

textedit_t Key_GetChatEdit (void)
{
	return Key_ChatEdit ();
	// QVR END
}

void Key_EndChat (void)
{
	key_dest = key_game;
	// QVR: was chat_bufferlen = 0; (textedit)
	chat_buffer[0] = 0;
	chat_caret = 0; // QVR: textedit
	chat_anchor = -1;
}

void Key_Message (int key)
{
	textedit_t te; // QVR: textedit

	switch (key)
	{
	case K_ENTER:
	case K_KP_ENTER:
		if (chat_team)
			Cbuf_AddText ("say_team \"");
		else
			Cbuf_AddText ("say \"");
		Cbuf_AddText(chat_buffer);
		Cbuf_AddText("\"\n");

		Key_EndChat ();
		return;

	case K_ESCAPE:
		Key_EndChat ();
		return;
	// QVR: was the Backspace case (textedit: TextEdit_Key)
	}

	// QVR BEGIN: textedit: chat's keys go to the editor
	te = Key_ChatEdit ();
	TextEdit_Key (&te, key, Key_Seat ()->down[K_SHIFT], Key_CtrlDown ());
	Key_ChatEditDone (&te);
	// QVR END
}

void Char_Message (int key)
{
	textedit_t te = Key_ChatEdit (); // QVR: textedit: typing is the editor's (was chat_bufferlen)
	TextEdit_Char (&te, key);
	Key_ChatEditDone (&te);
}

//============================================================================


/*
===================
Key_StringToKeynum

Returns a key number to be used to index Key_Seat ()->bindings[] by looking at // QVR: splitscreen: the seat's bindings
the given string.  Single ascii characters return themselves, while
the K_* names are matched up.
===================
*/
int Key_StringToKeynum (const char *str)
{
	const keyname_t *kn;

	if (!str || !str[0])
		return -1;
	if (!str[1])
		return q_tolower (str[0]);

	for (kn=keynames ; kn->name ; kn++)
	{
		if (!q_strcasecmp(str,kn->name))
			return kn->keynum;
	}
	return -1;
}

/*
===================
Key_KeynumToString

Returns a string (either a single ascii char, or a K_* name) for the
given keynum.
FIXME: handle quote special (general escape sequence?)
===================
*/
const char *Key_KeynumToString (int keynum)
{
	static	char	tinystr[128][2];
	const keyname_t	*kn;

	if (keynum == -1)
		return "<KEY NOT FOUND>";
	if (keynum > 32 && keynum < 127)
	{	// printable ascii
		tinystr[keynum][0] = q_tolower (keynum);
		tinystr[keynum][1] = 0;
		return tinystr[keynum];
	}

	for (kn = keynames; kn->name; kn++)
	{
		if (keynum == kn->keynum)
			return kn->name;
	}

	return "<UNKNOWN KEYNUM>";
}

/*
===================
Key_KeynumToFriendlyString

Returns a user-facing string for the given keynum.
===================
*/
const char *Key_KeynumToFriendlyString (int keynum)
{
	keynum = VR_ButtonSwapKey (keynum); // QVR: vr_button_swap, a key named by the button that sends it
	if (keynum >= K_GAMEPAD_BEGIN && keynum < K_GAMEPAD_END)
	{
		const char *str = NULL;

		switch (IN_GetGamepadType ())
		{
		default:
		case GAMEPAD_XBOX:			str = xbox_names		[keynum - K_GAMEPAD_BEGIN]; break;
		case GAMEPAD_PLAYSTATION:	str = ps_names			[keynum - K_GAMEPAD_BEGIN]; break;
		case GAMEPAD_NINTENDO:		str = nintendo_names	[keynum - K_GAMEPAD_BEGIN]; break;
		}

		if (str && *str)
			return str;
	}

	return Key_KeynumToString (keynum);
}


/*
===================
Key_SetBinding
===================
*/
int key_bindgeneration; // QVR: counts the changes (a message naming a bound key resolves again: vr_msgtokens.cpp)

void Key_SetBinding (int keynum, const char *binding)
{
	if (keynum == -1)
		return;

	key_bindgeneration++; // QVR: the bound keys' change count (vr_msgtokens.cpp)

// free old bindings
	if (Key_Seat ()->bindings[keynum]) // QVR: splitscreen: the seat's bindings
	{
		Z_Free (Key_Seat ()->bindings[keynum]); // QVR: splitscreen: the seat's bindings
		Key_Seat ()->bindings[keynum] = NULL;
	}

// allocate memory for new binding
	if (binding)
		Key_Seat ()->bindings[keynum] = Z_Strdup(binding); // QVR: splitscreen: the seat's bindings
}

/*
===================
Key_GetDeviceForKeynum
===================
*/
keydevice_t Key_GetDeviceForKeynum (int keynum)
{
	if (keynum < 0 || keynum >= NUM_KEYCODES)
		return KD_NONE;
	if (keynum >= K_MOUSE_BEGIN && keynum < K_MOUSE_END)
		return KD_MOUSE;
	if (keynum >= K_GAMEPAD_BEGIN && keynum < K_GAMEPAD_END)
		return KD_GAMEPAD;
	return KD_KEYBOARD;
}

/*
===================
Key_GetDeviceMaskForKeynum
===================
*/
keydevicemask_t Key_GetDeviceMaskForKeynum (int keynum)
{
	keydevice_t device = Key_GetDeviceForKeynum (keynum);
	return device == KD_NONE ? KDM_NONE : (keydevicemask_t) (1 << (int)device);
}

/*
===================
Key_GetKeysForCommand
===================
*/
int Key_GetKeysForCommand (const char *command, int *keys, int maxkeys, keydevicemask_t devmask)
{
	int i, count;

	if (maxkeys <= 0)
		return 0;

	for (i = 0; i < maxkeys; i++)
		keys[i] = -1;
	count = 0;

	for (i = 0; i < MAX_KEYS; i++)
	{
		if (Key_Seat ()->bindings[i] && !strcmp (Key_Seat ()->bindings[i], command)) // QVR: splitscreen: the seat's bindings
		{
			if ((Key_GetDeviceMaskForKeynum (i) & devmask) == 0)
				continue;
			keys[count++] = i;
			if (count == maxkeys)
				break;
		}
	}

	return count;
}

/*
===================
Key_IsKeyGamepadAltModifier
===================
*/
qboolean Key_IsKeyGamepadAltModifier (int keynum)
{
	return Cmd_IsGamepadAltModifier( Key_Seat ()->bindings[keynum] ); // QVR: splitscreen: the seat's bindings
}

/*
===================
Key_GetGamepadAltModifierState
===================
*/
qboolean Key_GetGamepadAltModifierState (void)
{
	int keynum;
	for (keynum = 0; keynum < MAX_KEYS; keynum++)
		if (Key_Seat ()->down[keynum] && Key_IsKeyGamepadAltModifier (keynum)) // QVR: splitscreen: the seat's keys
			return true;
	return false;
}

/*
===================
Key_Unbind_f
===================
*/
void Key_Unbind_f (void)
{
	int	b;

	if (Cmd_Argc() != 2)
	{
		Con_Printf ("unbind <key> : remove commands from a key\n");
		return;
	}

	b = Key_StringToKeynum (Cmd_Argv(1));
	if (b == -1)
	{
		Con_Printf ("\"%s\" isn't a valid key\n", Cmd_Argv(1));
		return;
	}

	Key_SetBinding (b, NULL);
}

void Key_Unbindall_f (void)
{
	int	i;

	for (i = 0; i < MAX_KEYS; i++)
	{
		if (Key_Seat ()->bindings[i]) // QVR: splitscreen: the seat's bindings
			Key_SetBinding (i, NULL);
	}
}

/*
============
Key_Bindlist_f -- johnfitz
============
*/
void Key_Bindlist_f (void)
{
	int	i, count;

	count = 0;
	for (i = 0; i < MAX_KEYS; i++)
	{
		if (Key_Seat ()->bindings[i] && *Key_Seat ()->bindings[i]) // QVR: splitscreen: the seat's bindings
		{
			Con_SafePrintf ("   %s \"%s\"\n", Key_KeynumToString(i), Key_Seat ()->bindings[i]); // QVR: splitscreen: the seat's bindings
			count++;
		}
	}
	Con_SafePrintf ("%i bindings\n", count);
}

/*
===================
Key_Bind_f
===================
*/
void Key_Bind_f (void)
{
	int	i, c, b;
	char	cmd[1024];

	c = Cmd_Argc();

	if (c < 2)
	{
		Con_Printf ("bind <key> [command] : attach a command to a key\n");
		return;
	}
	b = Key_StringToKeynum (Cmd_Argv(1));
	if (b == -1)
	{
		Con_Printf ("\"%s\" isn't a valid key\n", Cmd_Argv(1));
		return;
	}

	if (c == 2)
	{
		if (Key_Seat ()->bindings[b]) // QVR: splitscreen: the seat's bindings
			Con_Printf ("\"%s\" = \"%s\"\n", Cmd_Argv(1), Key_Seat ()->bindings[b] );
		else
			Con_Printf ("\"%s\" is not bound\n", Cmd_Argv(1) );
		return;
	}

// copy the rest of the command line
	cmd[0] = 0;
	for (i = 2; i < c; i++)
	{
		q_strlcat (cmd, Cmd_Argv(i), sizeof(cmd));
		if (i != (c-1))
			q_strlcat (cmd, " ", sizeof(cmd));
	}

	Key_SetBinding (b, cmd);
}

/*
============
Key_WriteBindings

Writes lines containing "bind key value"
============
*/
void Key_WriteBindings (cfgtext_t *f) // QVR: into the config's text in memory (cfgtext.h)
{
	int	i;
	char **bindings = Key_SeatOf (0)->bindings; // QVR: seat 0's, the config's (the other seats': the profiles' phase)

	// unbindall before loading stored bindings:
	if (cfg_unbindall.value)
		CfgText_Printf (f, "unbindall\n"); // QVR: into the text
	for (i = 0; i < MAX_KEYS; i++)
	{
		if (bindings[i] && *bindings[i]) // QVR: splitscreen: the bindings passed in (a seat's)
			CfgText_Printf (f, "bind \"%s\" \"%s\"\n", Key_KeynumToString(i), bindings[i]);
	}
	Key_SeatWriteBindings (f); // QVR: split20: seats 2-4's own controller bindings, once their players changed them
	VR_SeatLookWrite (f); // QVR: splitmenu: seats 2-4's own looks (name, colours, Player Appearance), once changed
}


void History_Init (void)
{
	int i, c;
	FILE *hf;

	for (i = 0; i < CMDLINES; i++)
	{
		key_lines[i][0] = ']';
		key_lines[i][1] = 0;
	}
	key_linepos = 1;

	hf = Sys_fopen(va("%s/%s", host_parms->userdir, HISTORY_FILE_NAME), "rt");
	if (hf != NULL)
	{
		do
		{
			i = 1;
			do
			{
				c = fgetc(hf);
				key_lines[edit_line][i++] = c;
			} while (c != '\r' && c != '\n' && c != EOF && i < MAXCMDLINE);
			key_lines[edit_line][i - 1] = 0;
			edit_line = (edit_line + 1) & (CMDLINES - 1);
			/* for people using a windows-generated history file on unix: */
			if (c == '\r' || c == '\n')
			{
				do
					c = fgetc(hf);
				while (c == '\r' || c == '\n');
				if (c != EOF)
					ungetc(c, hf);
				else	c = 0; /* loop once more, otherwise last line is lost */
			}
		} while (c != EOF && edit_line < CMDLINES);
		fclose(hf);

		history_line = edit_line = (edit_line - 1) & (CMDLINES - 1);
		key_lines[edit_line][0] = ']';
		key_lines[edit_line][1] = 0;
	}
}

void History_Shutdown (void)
{
	int i;
	FILE *hf;

	hf = Sys_fopen(va("%s/%s", host_parms->userdir, HISTORY_FILE_NAME), "wt");
	if (hf != NULL)
	{
		i = edit_line;
		do
		{
			i = (i + 1) & (CMDLINES - 1);
		} while (i != edit_line && !key_lines[i][1]);

		while (i != edit_line && key_lines[i][1])
		{
			fprintf(hf, "%s\n", key_lines[i] + 1);
			i = (i + 1) & (CMDLINES - 1);
		}
		fclose(hf);
	}
}

/*
===================
Key_Init
===================
*/
void Key_Init (void)
{
	int	i;

	History_Init ();

	key_blinktime = realtime; //johnfitz

//
// initialize consolekeys[]
//
	for (i = 32; i < 127; i++) // ascii characters
		consolekeys[i] = true;
	consolekeys['`'] = false;
	consolekeys['~'] = false;
	consolekeys[K_TAB] = true;
	consolekeys[K_ENTER] = true;
	consolekeys[K_ESCAPE] = true;
	consolekeys[K_BACKSPACE] = true;
	consolekeys[K_UPARROW] = true;
	consolekeys[K_DOWNARROW] = true;
	consolekeys[K_LEFTARROW] = true;
	consolekeys[K_RIGHTARROW] = true;
	consolekeys[K_DPAD_UP] = true;
	consolekeys[K_DPAD_DOWN] = true;
	consolekeys[K_DPAD_LEFT] = true;
	consolekeys[K_DPAD_RIGHT] = true;
	consolekeys[K_CTRL] = true;
	consolekeys[K_SHIFT] = true;
	consolekeys[K_INS] = true;
	consolekeys[K_DEL] = true;
	consolekeys[K_PGDN] = true;
	consolekeys[K_PGUP] = true;
	consolekeys[K_HOME] = true;
	consolekeys[K_END] = true;
	consolekeys[K_KP_NUMLOCK] = true;
	consolekeys[K_KP_SLASH] = true;
	consolekeys[K_KP_STAR] = true;
	consolekeys[K_KP_MINUS] = true;
	consolekeys[K_KP_HOME] = true;
	consolekeys[K_KP_UPARROW] = true;
	consolekeys[K_KP_PGUP] = true;
	consolekeys[K_KP_PLUS] = true;
	consolekeys[K_KP_LEFTARROW] = true;
	consolekeys[K_KP_5] = true;
	consolekeys[K_KP_RIGHTARROW] = true;
	consolekeys[K_KP_END] = true;
	consolekeys[K_KP_DOWNARROW] = true;
	consolekeys[K_KP_PGDN] = true;
	consolekeys[K_KP_ENTER] = true;
	consolekeys[K_KP_INS] = true;
	consolekeys[K_KP_DEL] = true;
	consolekeys[K_MOUSE1] = true;
#if defined(PLATFORM_OSX) || defined(PLATFORM_MAC)
	consolekeys[K_COMMAND] = true;
#endif
	consolekeys[K_MWHEELUP] = true;
	consolekeys[K_MWHEELDOWN] = true;
	consolekeys[K_ABUTTON] = true;

//
// initialize menubound[]
//
	menubound[K_ESCAPE] = true;
	menubound[K_PRINTSCREEN] = true;
	for (i = 0; i < 12; i++)
		menubound[K_F1+i] = true;

//
// register our functions
//
	Cmd_AddCommand ("bindlist",Key_Bindlist_f); //johnfitz
	Cmd_AddCommand ("bind",Key_Bind_f);
	Cmd_AddCommand ("unbind",Key_Unbind_f);
	Cmd_AddCommand ("unbindall",Key_Unbindall_f);
}

static struct {
	qboolean active;
	int lastkey;
	int lastchar;
} key_inputgrab = { false, -1, -1 };

/*
===================
Key_BeginInputGrab
===================
*/
void Key_BeginInputGrab (void)
{
	Key_ClearStates ();

	key_inputgrab.active = true;
	key_inputgrab.lastkey = -1;
	key_inputgrab.lastchar = -1;

	IN_UpdateInputMode ();
}

/*
===================
Key_EndInputGrab
===================
*/
void Key_EndInputGrab (void)
{
	Key_ClearStates ();

	key_inputgrab.active = false;

	IN_UpdateInputMode ();
}

/*
===================
Key_GetGrabbedInput
===================
*/
void Key_GetGrabbedInput (int *lastkey, int *lastchar)
{
	if (lastkey)
		*lastkey = key_inputgrab.lastkey;
	if (lastchar)
		*lastchar = key_inputgrab.lastchar;
}

/*
===================
Key_Event

Called by the system between frames for both key up and key down events
Should NOT be called during an interrupt!
===================
*/
void Key_Event (int key, qboolean down)
{
	Key_EventWithKeycode (key, down, 0);
}

/*
===================
Key_EventWithKeycode

Called by the system between frames for both key up and key down events
Should NOT be called during an interrupt!
keycode parameter should have the key's actual keycode using the current keyboard layout,
not necessarily the US-keyboard-based scancode. Pass 0 if not applicable.
===================
*/
static void Key_EventSeat (int key, qboolean down, int keycode); // QVR: splitopts: the seat's key event

void Key_EventWithKeycode (int key, qboolean down, int keycode)
// QVR BEGIN: splitopts: a menu this key opened is its seat's
{
	Key_EventSeat (key, down, keycode);
	VR_MenuSeatNote (); // QVR: splitopts: a menu this key opened is its seat's
}

static void Key_EventSeat (int key, qboolean down, int keycode)
// QVR END
{
	char	*kb;
	char	cmd[1024];
	qboolean wasdown;
	// QVR BEGIN: splitscreen: the seat's key destination
	// QVR: splitscreen phase 9: the current seat's own destination (Key_SeatDest: the menu for the seat that opened it,
	// else the game; the console seat 1's), and the console forced up only for seat 1
	const qboolean seatmenu = CL_SeatIndex () != 0 && VR_SeatMenusOn ();
	const keydest_t dest = Key_SeatDest ();
	const qboolean forcedup = con_forcedup && !seatmenu;
	// QVR END

	if (key < 0 || key >= MAX_KEYS)
		return;

// handle fullscreen toggle
	if (down && (key == K_ENTER || key == K_KP_ENTER) && Key_Seat ()->down[K_ALT]) // QVR: splitscreen: the seat's keys
	{
		VID_Toggle();
		return;
	}

// evil hack for the gamepad alt modifier button, which turns K_x_BTN into K_x_BTN_ALT
	if (key >= K_LTHUMB && key < K_LTHUMB_ALT && !Key_IsKeyGamepadAltModifier (key)) // QVR: splitscreen: the seat's alt modifier
	{
		// QVR BEGIN: splitscreen: the seat's alt modifier; an _ALT key let go with its button
		int altkey = key + (K_LTHUMB_ALT - K_LTHUMB);
		// QVR: a button let go as its _ALT key went down lets go of that key (the alt button let go first: no _ALT key
		// left held, its next press no "autorepeat"); flatscreen play's actions on _ALT keys count as bound (padflat)
		if (!down && Key_Seat ()->down[altkey]) // (split21: the seat's keys and alt button)
			key = altkey;
		else if (down && Key_Seat ()->altmodifier)
		// QVR END
		{
			// make sure key is not the altmodifier itself (which we won't turn into *_ALT) // QVR: splitscreen: the seat's alt modifier
			// allow fallback to binding with non-alt key
			if (Key_Seat ()->bindings[altkey] != NULL || VR_FlatKeyOwned (altkey) || (Key_Seat ()->bindings[key] == NULL && !VR_FlatKeyOwned (key))) // QVR: splitscreen: the seat's bindings; flatscreen play's _ALT actions count as bound
				key = altkey;
		}
	}

// handle autorepeats and stray key up events
	if (down)
	{
		if (Key_Seat ()->down[key]) // QVR: splitscreen: the seat's keys
		{
			if (dest == key_game && !forcedup) // QVR: splitscreen: the seat's destination
				return; // ignore autorepeats in game mode
		}
		else if (key >= 200 && !Key_Seat ()->bindings[key] && dest == key_game && !cls.demoplayback && !VR_FlatKeyOwned (key) && !VR_WorldUiWaiting ()) // QVR: a flat key's button is not unbound (padflat); nor a key a world keys panel's row takes (gemrev3 2)
		{
			int optkey;
			if (Key_GetKeysForCommand ("menu_options", &optkey, 1, KDM_ANY))
				Con_Printf ("%s is unbound, hit %s to set.\n", Key_KeynumToFriendlyString (key), Key_KeynumToFriendlyString (optkey));
			else
				Con_Printf ("%s is unbound, use Options menu to set.\n", Key_KeynumToFriendlyString (key));
		}
	}
	else if (!Key_Seat ()->down[key]) // QVR: splitscreen: the seat's keys
		return; // ignore stray key up events

	// QVR BEGIN (tutbinds): a map's keys panel's row waits for a key (vr_worldui.cpp): a key going down is its alone,
	// never the game's, nor down for flat play (its release then a stray up, above)
	if (down && dest == key_game && !seatmenu && CL_SeatIndex () == 0 && VR_WorldUiCapture (key))
		return;
	// QVR END

	// QVR BEGIN: splitscreen: the seat's keys; the last key pressed
	wasdown = Key_Seat ()->down[key];
	Key_Seat ()->down[key] = down;
	if (down && dest == key_menu && !seatmenu && key < K_MOUSE_BEGIN) // QVR: the keyboard in a menu hides the gamepad's cursor (padflat; seat 1's full menu)
		VR_MenuPadHide ();
	if (down)
		key_lastpress = key; // QVR: the last key pressed (menu.c: what opened the main menu, its VR Hub line)
	// QVR END

	if (key_inputgrab.active && (dest == key_menu || (!seatmenu && key_dest != key_menu))) // QVR: (the menu's grab: its seat's keys)
	{
		if (down)
		{
			key_inputgrab.lastkey = key;
			if (keycode > 0)
				key_inputgrab.lastchar = keycode;
		}
		return;
	}

	// QVR BEGIN: textedit: the console key opens the console from a menu text field
	// QVR (textedit): the console's key (whatever runs toggleconsole) opens the console from a menu even while a menu
	// text field takes typing (Search, the filter box, the Map Library, the name fields): its character, which the
	// system sends after the key, is never typed into the field
	if (!down && key == key_eatkey)
		key_eatchar = false;
	if (dest == key_menu && !M_WaitingForKeyBinding () && Key_IsConsoleToggle (key))
	{
		if (down)
		{
			key_eatchar = true;
			key_eatkey = key;
			Cbuf_AddText ("toggleconsole\n");
		}
		return;
	}
	// QVR END

	// QVR BEGIN (flatvoice): the voice note key records with a menu open too, unless a text field takes typing (its
	// letter typed there) or a key binding is being set; its release always ends the note (below, or here in a menu)
	if (dest == key_menu && !M_WaitingForKeyBinding () && M_TextEntry () == TEXTMODE_OFF && Key_IsVoiceNote (key))
	{
		if (down != wasdown)
			Cbuf_AddText (va ("%cvoicenote %i\n", down ? '+' : '-', key));
		return;
	}
	// QVR END

// generate char events if we want text input without popping up an on-screen keyboard
// when a physical one isn't present, e.g. when using a searchable menu on the Steam Deck.
// Note: shift modifier is currently not supported for emulated char events.
	if (down && !Key_Seat ()->down[K_SHIFT] && IN_EmulatedCharEvents ()) // QVR: splitscreen: the seat's keys
		Char_Event (keycode);

// handle escape specialy, so the user can never unbind it
	if (key == K_ESCAPE)
	{
		if (!down)
			return;

		if (Key_Seat ()->down[K_SHIFT]) // QVR: splitscreen: the seat's keys
		{
			Con_ToggleConsole_f();
			return;
		}

		// QVR BEGIN: the flatscreen toolgun panel's Escape; splitscreen: the seat's destination
		if (dest == key_game && VR_FlatToolgunEscape ()) // QVR: closes flatscreen play's toolgun panel, no menu
			return;

		switch (dest)
		// QVR END
		{
		case key_message:
			Key_Message (key);
			break;
		case key_menu:
			M_Keydown (key, wasdown);
			break;
		case key_game:
		case key_console:
			M_ToggleMenu_f ();
			break;
		default:
			Sys_Error ("Bad dest"); // QVR: splitscreen: the seat's destination
		}

		return;
	}

// if Print Screen isn't bound, take a screenshot
	if (key == K_PRINTSCREEN && !Key_Seat ()->bindings[key]) // QVR: splitscreen: the seat's bindings
	{
		if (down && !wasdown)
			Cbuf_AddText ("screenshot\n");
		return;
	}

// QVR BEGIN: the ragdoll tool's and the other tools' keys in the game
// QVR: the ragdoll tool's keys in the game (vr_ragtool.cpp)
	if (dest == key_game && VR_RagtoolKey (key, down))
		return;

// QVR: the Survival Arena's perk cards: their number keys while they are shown (vr_arenacards.cpp)
	if (dest == key_game && VR_ArenaCardsKey (key, down))
		return;
// QVR END

// demo controls
	if (cls.demoplayback && dest == key_game) // QVR: splitscreen: the seat's destination
	{
		switch (key)
		{
		case K_SPACE:
		case K_YBUTTON:
			// Pause
			if (down > wasdown)
				cls.demopaused = !cls.demopaused;
			return;

		case K_UPARROW:
		case K_DPAD_UP:
			// Resume/increase speed
			if (down > wasdown)
			{
				if (!cls.demopaused)
					cls.basedemospeed = CLAMP (0.25f, cls.basedemospeed * 2.f, 8.f);
				cls.demopaused = false;
			}
			return;

		case K_DOWNARROW:
		case K_DPAD_DOWN:
			// Decrease speed/pause
			if (down > wasdown)
			{
				cls.basedemospeed *= 0.5f;
				if (cls.basedemospeed < 0.25f)
				{
					cls.basedemospeed = 0.25f;
					cls.demopaused = true;
				}
			}
			return;

		case K_LEFTARROW:
		case K_RIGHTARROW:
		case K_DPAD_LEFT:
		case K_DPAD_RIGHT:
		case K_SHIFT:
		case K_CTRL:
			// Temporary modifiers: they don't perform their actions on up/down events, but are queried per frame instead
			// to avoid having to manage state transitions (e.g. pressing esc while still holding left arrow to rewind).
			return;

		default:
			// Not a demo control key
			break;
		}
	}

// key up events only generate commands if the game key binding is
// a button command (leading + sign).  These will occur even in console mode,
// to keep the character from continuing an action started before a console
// switch.  Button commands include the kenum as a parameter, so multiple
// downs can be matched with ups
	if (!down)
	{
		kb = Key_Seat ()->bindings[key]; // QVR: splitscreen: the seat's bindings
		if (kb && kb[0] == '+')
		{
			q_snprintf (cmd, sizeof (cmd), "-%s %i\n", kb+1, key);
			Cbuf_AddText (cmd);
		}
		return;
	}

// during demo playback, most keys bring up the main menu
	if (cls.demoplayback && down && consolekeys[key] && dest == key_game && key != K_TAB) // QVR: splitscreen: the seat's destination
	{
		M_ToggleMenu_f ();
		return;
	}

// if not a consolekey, send to the interpreter no matter what mode is
	if ((dest == key_menu && menubound[key] && !M_WaitingForKeyBinding ()) || // QVR: splitscreen: the seat's destination
	    (dest == key_console && !consolekeys[key]) ||
	    (dest == key_game && (!forcedup || !consolekeys[key])))
	{
		// QVR BEGIN: the world UI and flatscreen play's own keys; splitscreen: the seat's bindings
		if (dest == key_game && VR_WorldUiKey (key, down)) // QVR: a map's menu panel at the view's middle takes the wheel (vr_worldui.cpp)
			return;
		if (dest == key_game && VR_FlatKeyOwned (key)) // QVR: flatscreen play reads this key itself (VR_FlatKeyOwned)
			return;
		kb = Key_Seat ()->bindings[key];
		// QVR END
		if (kb)
		{
			if (kb[0] == '+')
			{	// button commands add keynum as a parm
				q_snprintf (cmd, sizeof (cmd), "%s %i\n", kb, key);
				Cbuf_AddText (cmd);
			}
			else
			{
				Cbuf_AddText (kb);
				Cbuf_AddText ("\n");
			}
		}
		return;
	}

	if (!down)
		return;		// other systems only care about key down events

	switch (dest) // QVR: splitscreen: the seat's destination
	{
	case key_message:
		Key_Message (key);
		break;
	case key_menu:
		M_Keydown (key, wasdown);
		break;

	case key_game:
	case key_console:
		Key_Console (key);
		break;
	default:
		Sys_Error ("Bad dest"); // QVR: splitscreen: the seat's destination
	}
}

/*
===================
Char_Event

Called by the backend when the user has input a character.
===================
*/
void Char_Event (int key)
{
	if (key < 32 || key > 126)
		return;

#if defined(PLATFORM_OSX) || defined(PLATFORM_MAC)
	if (Key_Seat ()->down[K_COMMAND]) // QVR: splitscreen: the seat's keys
		return;
#endif
	if (Key_Seat ()->down[K_CTRL]) // QVR: splitscreen: the seat's keys
		return;

	// QVR BEGIN: textedit: the console key's character eaten
	if (key_eatchar) // QVR (textedit): the console key's character (Key_Event)
	{
		key_eatchar = false;
		return;
	}
	// QVR END

	if (key_inputgrab.active)
	{
		key_inputgrab.lastchar = key;
		return;
	}

	switch (key_dest)
	{
	case key_message:
		Char_Message (key);
		break;
	case key_menu:
		M_Charinput (key);
		break;
	case key_game:
		if (!con_forcedup)
			break;
		/* fallthrough */
	case key_console:
		Char_Console (key);
		break;
	default:
		break;
	}
}

/*
===================
Key_TextEntry
===================
*/
textmode_t Key_TextEntry (void)
{
	if (key_inputgrab.active)
	{
		// This path is used for simple single-letter inputs (y/n prompts) that also
		// accept controller input, so we don't want an onscreen keyboard for this case.
		return TEXTMODE_NOPOPUP;
	}

	switch (key_dest)
	{
	case key_message:
		return TEXTMODE_ON;
	case key_menu:
		return M_TextEntry();
	case key_game:
		// QVR BEGIN: a flat-screen tool's ImGui takes the keyboard
		// QVR: a flat-screen tool's ImGui (the Rig Studio) takes the keyboard: SDL's text input on, or its fields get
		// the keys but never the typed characters (SDL_TEXTINPUT)
		if (VR_ImGuiTextMode () >= 0)
			return (textmode_t) VR_ImGuiTextMode ();
		// QVR END
		// Don't return true even during con_forcedup, because that happens while starting a
		// game and we don't to trigger text input (and the onscreen keyboard on some devices)
		// during this.
		return TEXTMODE_OFF;
	case key_console:
		return TEXTMODE_ON;
	default:
		return TEXTMODE_OFF;
	}
}

/*
===================
Key_ClearStates
===================
*/
void Key_ClearStates (void)
{
	int	i, s, prev; // QVR: splitscreen: every seat's keys

	// QVR: every seat's keys let go (the window's focus, the input grab: all players' at once), each as its own seat so
	// its +command binds release its own buttons. One seat in play: seat 0's, as before; the others hold nothing.
	for (s = 0; s < CL_SeatCount (); s++)
	{
		// QVR BEGIN: splitscreen: every seat's keys let go
		const seatkeys_t *keys = Key_SeatOf (s);
		for (i = 0; i < MAX_KEYS && !keys->down[i]; ++i)
			;
		if (i == MAX_KEYS)
			continue;
		prev = CL_SeatSet (s);
		for (; i < MAX_KEYS; i++)
		{
			if (keys->down[i])
				Key_Event (i, false);
		}
		CL_SeatSet (prev);
		// QVR END
	}
}

/*
===================
Key_UpdateForDest
===================
*/
void Key_UpdateForDest (void)
{
	static qboolean forced = false;

	if (cls.state == ca_dedicated)
		return;

	switch (key_dest)
	{
	case key_console:
		if (forced && cls.state == ca_connected)
		{
			forced = false;
			IN_Activate();
			key_dest = key_game;
		}
		break;
	case key_game:
		if (cls.state != ca_connected)
		{
			forced = true;
			IN_DeactivateForConsole();
			key_dest = key_console;
			break;
		}
	/* fallthrough */
	default:
		forced = false;
		break;
	}
}

