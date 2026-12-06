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

#ifndef _QUAKE_MENU_H
#define _QUAKE_MENU_H

// QVR BEGIN: includes and extern "C" (the split headers it uses; the vr/*.cpp callers)
#include "q_defs.h"
#include "wad.h"
#include "keys.h"

#ifdef __cplusplus
extern "C" {
#endif
// QVR END

enum m_state_e {
	m_none,
	m_main,
	m_singleplayer,
	m_load,
	m_save,
	m_maps,
	m_skill,
	m_multiplayer,
	m_setup,
	// QVR: was m_net (the Net menu is cut)
	m_options,
	m_video,
	m_graphics,
	m_interface,
	m_game,
	m_keys,
	m_calibration,
	m_gamepad,
	// QVR: was m_mods, m_modinfo (the Mods menus are cut)
	m_help,
	m_quit,
	m_lanconfig,
	m_gameoptions,
	m_search,
	m_slist,
	// QVR BEGIN: Quake VR's screens
	m_vr, // QVR: vr/vr_menu.cpp
	m_credits, // QVR: native official campaign ending
	m_confirm, // QVR: a question over the menu it came from, with two buttons (M_Confirm)
	m_autosaves, // QVR: Load Autosave, and the death menu (M_Menu_Autosaves_f, M_CheckDeathMenu)
	m_splitscreen, // QVR: Multiplayer > Splitscreen, the join screen (vr/vr_splitjoin.cpp)
	m_bindsetup // QVR: the Controller Bindings screen (vr/vr_bindsetup.cpp)
	// QVR END
};

// QVR BEGIN: Quake VR's menu entry points (splitscreen, the bounds, the Controls' actions)
// QVR: splitscreen phase 10 (docs/vr-port/SPLITSCREEN.md): the join screen (vr/vr_splitjoin.cpp)
void M_Menu_MultiPlayer_f (void);
void M_Menu_Splitscreen_f (void);
void M_Splitscreen_Draw (void);
void M_Splitscreen_Key (int key);
void M_Splitscreen_Mousemove (int cx, int cy);
qboolean M_Splitscreen_Open (void);		// the join screen is up (seat 1's menu)
qboolean M_Splitscreen_OwnsPads (void);	// it reads every pad (IN_Commands sends no pad's keys)
void M_Splitscreen_Pads (void);			// IN_Commands, while it owns them: the pads' presses (joins, leaves...)
qboolean M_Splitscreen_Shown (void);	// Multiplayer has the Splitscreen row (flatscreen; not with a headset)
int M_NetLevelCount (void);				// the Host Game page's levels (the game's own: id1, hipnotic, rogue)
const char *M_NetLevelName (int i);
const char *M_NetLevelDesc (int i);
// QVR (splitmenu3): Play Custom Map's list as a map picker (Splitscreen's and Multiplayer > New Game's Map): its filter
// panel, the list from `current`; Enter, A or a click on a map calls done (name), Back calls done (NULL); done reopens
// the screen it came from. M_MapTitle: a map's title as the list shows it ("" unknown).
void M_Menu_MapsPick (const char *current, void (*done) (const char *name));
qboolean M_Maps_Picking (void);
const char *M_MapTitle (const char *name);
qboolean M_MapExists (const char *name);
const char *M_GameOptions_MapName (void); // Multiplayer > New Game's map (Begin Game's)
extern int gameoptions_cursor; // its row (vr_split_menu_test)
void M_Menu_GameOptions_f (void); // and it opened

// QVR: the menus' bounds as last laid out (menu x, y; the Controller Bindings screen lays out in them).
void M_GetBounds (int *left, int *top, int *width, int *height);
// QVR: every action Options > Controls lists for either device (bindlist.lst's too; not the flat keys), in its order:
// `add` called with each one's command and name (the strings last until the Controls menu opens again).
void M_Keys_EachAction (void (*add) (const char *command, const char *name));
// QVR END

extern enum m_state_e m_state;
extern enum m_state_e m_return_state;

// QVR BEGIN: asks `text` over the current menu (or the game), with a button for the action (`yes`: it calls `action`) and one
// against (`no`); answered no by itself after `timeout` seconds (0: never). menu.c, the confirmation dialog.
void M_Confirm (const char *text, const char *yes, const char *no, float timeout, void (*action) (void));
int M_Confirm_PrevState (void); // the menu under it
qboolean M_Confirm_ButtonSpot (int which, float *x, float *y); // a button's middle (0 the action's, 1 Cancel), while it is up
qboolean M_DialogBox (float *x0, float *y0, float *x1, float *y1, float *unit); // the dialog shown (M_Confirm's, Quit's): its box as last drawn, in the 2D pass's pixels, and its pixels per menu unit (menu_vr pos)
// QVR END

extern qboolean m_entersound;

//
// menus
//
void M_Init (void);
void M_Keydown (int key, qboolean repeat);
void M_Charinput (int key);
void M_Mousemove (int x, int y);
// QVR BEGIN: the VR menu's panels and the menus' look
void M_DrawPanel (void);		// QVR: the current menu drawn as M_Draw does, into a menu panel's own canvas (MULTI_MENU.md)
qboolean M_BeginMenuLook (void);	// QVR: the menus' look (the red, the text's outline) on: every menu, seat 1's and splitscreen's seat menus
void M_EndMenuLook (qboolean was);	// QVR: ... off again (Begin's return)
void M_RefreshBounds (void);	// QVR: the current menu's bounds laid out again (after another panel's menu was drawn)
// QVR END
enum textmode_t M_TextEntry (void);
qboolean M_WaitingForKeyBinding (void);
void M_VRKeyCapture (qboolean on);	// QVR: a VR page's key row waits for a key (Voice Chat's Push-to-Talk): VR_Menu_Key takes it
qboolean M_RebindCommand (const char *command, int key); // QVR (tutbinds): `key` becomes `command`'s one keyboard and mouse key
qboolean M_WantsConsole (float *alpha);
qboolean M_ForcedCenterPrint (float *alpha);
qboolean M_ForcedUnderwater (void);
void M_ServerLost (const char *reason);	// QVR: (B16) the server browser opened with why the game ended (a vanished server: cl_main.c)
void M_ToggleMenu_f (void);

// QVR: was M_RefreshMods, M_OnModInstall (the Mods menu is cut)

void M_Menu_Main_f (void);
void M_Menu_Autosaves_f (void);	// QVR: Load Autosave (menu_autosaves; "menu_autosaves death": the death menu)
void M_CheckDeathMenu (void);	// QVR: each server frame: the death menu opened when the player has been dead a moment
void M_Menu_Options_f (void);
void M_Menu_Quit_f (void);

void M_Print (int cx, int cy, const char *str);
void M_PrintWhite (int cx, int cy, const char *str);
void M_PrintEx (int cx, int cy, int dim, const char *str); // QVR: letters `dim` pixels (Menu Look's sizes)
void M_PrintWhiteEx (int cx, int cy, int dim, const char *str);

void M_Draw (void);
void M_DrawCharacter (int cx, int line, int num);

void M_DrawPic (int x, int y, qpic_t *pic);
void M_DrawSubpic (int x, int y, qpic_t *pic, int left, int top, int width, int height);
void M_DrawTransPic (int x, int y, qpic_t *pic);
void M_DrawCheckbox (int x, int y, float value);
void M_DrawTextBox (int x, int y, int width, int lines);

#ifdef __cplusplus // QVR: (extern "C" for vr/*.cpp)
}
#endif
#endif	/* _QUAKE_MENU_H */

