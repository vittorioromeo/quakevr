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

#ifndef __CONSOLE_H
#define __CONSOLE_H

// QVR BEGIN: includes (includes rounds) and C linkage for the C++ files
#include "q_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

// QVR END
//
// console
//
extern int con_totallines;
extern int con_backscroll;
extern	qboolean con_forcedup;	// because no entities to refresh
extern qboolean con_initialized;
extern byte *con_chars;

extern char con_lastcenterstring[]; //johnfitz

void Con_CheckResize (void);
void Con_Scroll (int lines);
void Con_Init (void);
// QVR BEGIN: interactive console sinks
qboolean Con_Ready (void);
void Con_OfferCompletion (const char *name, const char *partial, const char *type);
void Con_PresentLine (const char *msg, qboolean safe);
void Con_PresentLink (const char *addr, const char *msg);
// QVR END
void Con_DrawConsole (int lines, qboolean drawbg, qboolean drawinput);
float Con_HeightFraction (void);	// QVR (consolemod): the console's height while down, a part of the screen's (con_height)
qboolean Con_Resizing (void);		// its bottom edge being dragged (the height then follows at once)
void Con_Printf (const char *fmt, ...) FUNC_PRINTF(1,2);
void Con_DWarning (const char *fmt, ...) FUNC_PRINTF(1,2); //ericw
void Con_Warning (const char *fmt, ...) FUNC_PRINTF(1,2); //johnfitz
void Con_DPrintf (const char *fmt, ...) FUNC_PRINTF(1,2);
void Con_DPrintf2 (const char *fmt, ...) FUNC_PRINTF(1,2); //johnfitz
void Con_LinkPrintf (const char *addr, const char *fmt, ...) FUNC_PRINTF(2,3);
void Con_SafePrintf (const char *fmt, ...) FUNC_PRINTF(1,2);
void Con_DrawNotify (void);
qboolean Con_NotifyShown (const char *text); // QVR: a notify line holding `text` shown in the current seat's view (splitscreen: its own lines)
void Con_ClearNotify (void);
void Con_ToggleConsole_f (void);

void Con_NotifyBox (const char *text);	// during startup for sound / cd warnings

typedef enum {
	TABCOMPLETE_AUTOHINT,
	TABCOMPLETE_USER,
} tabcomplete_t;

const char *Con_Quakebar (int len);
void Con_TabComplete (tabcomplete_t mode);
void Con_AddToTabList (const char *name, const char *partial, const char *type);
qboolean Con_Match (const char *str, const char *partial);
void Con_LogCenterPrint (const char *str);
void Con_ServerPrint (const char *str); // QVR: svc_print: printed, its lines marked as the server's (game messages: the wrist gadget's hologram)

void Con_Mousemove (int x, int y);
void Con_VRPointer (qboolean on, int x, int y); // QVR (vrkeyboard): the laser as the console's mouse
qboolean Con_ButtonWindowCentre (const char *arg, int *x, int *y); // QVR (vrkeyboard): tests
void Con_ForceMouseMove (void);
void Con_SelectAll (void);
qboolean Con_CopySelectionToClipboard (void);

//
// debuglog
//
void LOG_Init (const char *basedir); // QVR: the debug file lives under this directory
void LOG_Close (void);
void LOG_OpenRun (const char *path); // QVR: the run's console.log (vr/vr_runlogs.cpp)
void LOG_Flush (void); // QVR: the buffered lines out now (never waits: the crash reporter's)
void LOG_Tick (void); // QVR: Host_Frame: the lines a second old out
void Con_DebugLog (const char *msg);

#ifdef __cplusplus // QVR: C linkage for the C++ files
}
#endif
#endif	/* __CONSOLE_H */

