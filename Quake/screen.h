#if defined(__cplusplus) && (defined(QVR_SHARED_TU) || defined(QVR_SERVER_TU)) // QVR BEGIN: compilation boundary
#error "Unavailable in this module"
#endif // QVR END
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

#ifndef _QUAKE_SCREEN_H
#define _QUAKE_SCREEN_H

// QVR BEGIN: includes (includes rounds) and C linkage for the C++ files
#include "cvar.h"
#include "vid.h"

#ifdef __cplusplus
extern "C" {
#endif
// QVR END

// screen.h

void SCR_Init (void);
void SCR_LoadPics (void);

void SCR_UpdateScreen (void); // QVR: nothing while a frame is being drawn
void SCR_AbortUpdate (void); // QVR: an error left the frame

void SCR_UpdateZoom (void);
void SCR_CenterPrint (const char *str);
// QVR BEGIN: splitscreen tiles, timed centre prints and the tips (vr_seat_test, vr_tips.cpp)
void SCR_CenterPrintFor (const char *str, float seconds); // QVR: shown `seconds` at least (a view message without a headset)
void SCR_ClearCenterString (void); // QVR: the current seat's centre print gone (vr_seat_test)
// QVR: splitscreen phase 7 (docs/vr-port/SPLITSCREEN.md section 15): each seat in play drawn in its tile of the window.
void SCR_SeatRect (int seat, vrect_t *out); // seat's tile of the window (top-left origin; one seat: the whole window)
void SCR_SeatWindow (vrect_t *out);	// the window the tiles are laid out in (0, 0, its width and height)
int SCR_SeatsDrawn (void);			// the seats laid out in tiles (1: the window is seat 0's, as always)
int SCR_ViewsDrawn (void);			// the seats whose views are drawn this frame: the tiles, or (mixedseats) the headset's and the desk seat's
int SCR_DeskConsoleDraws (void);	// mixedseats phase 3: the frames the console was drawn in the desk seat's view (vr_seat_mixed_test)
void SCR_SceneTargetSize (int *w, int *h); // split11: the size the scene targets were made for (the window's vid size, also in a seat's pass; R_WarpScaleView)
int SCR_SplitLayout (void);			// the layout drawn: 1 side by side, 2 stacked, 3 one wide on top, 4 grid (scr_splitlayout)
int SCR_SplitLayoutFor (int n);		// phase 10: the layout n seats would have (the join screen's preview)
void SCR_LayoutTileOf (int n, int i, int w, int h, vrect_t *out); // tile i of n seats in a w x h window (SCR_SplitLayoutFor's)
void SCR_LayoutTileAs (int layout, int n, int i, int w, int h, vrect_t *out); // splitmenu3: as `layout` has it (0: Auto's)
qboolean SCR_MenuWindowBegin (int *left, int *top); // splitmenu2: a seat 2-4's menu's tile made the window for the menus' input (true: swapped); left, top: its corner, window pixels top down
void SCR_MenuWindowEnd (qboolean began); // ... and back
qboolean SCR_CenterPrintShowing (void); // QVR: a centre print is up (the tips wait: vr_tips.cpp)
// QVR END

void SCR_BeginLoadingPlaque (void);
void SCR_EndLoadingPlaque (void);

int SCR_ModalMessage (const char *text, float timeout); //johnfitz -- added timeout

extern	float		scr_con_current;
extern	float		scr_conlines;		// lines of console to display

extern	int			sb_lines;

extern	int			clearnotify;	// set to 0 whenever notify text is drawn
extern	qboolean	scr_disabled_for_loading;
extern	qboolean	scr_skipupdate;

extern	cvar_t		scr_viewsize;

extern	cvar_t		scr_sbaralpha; //johnfitz

//johnfitz -- stuff for 2d drawing control
typedef enum {
	CANVAS_NONE,
	CANVAS_DEFAULT,
	CANVAS_CONSOLE,
	CANVAS_MENU,
	CANVAS_INFO,
	CANVAS_SBAR,
	CANVAS_SBAR_QW_INV,
	CANVAS_SBAR2,
	CANVAS_CROSSHAIR,
	CANVAS_BOTTOMLEFT,
	CANVAS_BOTTOMRIGHT,
	CANVAS_TOPRIGHT,
	// QVR: no client VM canvas
	CANVAS_INVALID = -1
} canvastype;

typedef struct drawtransform_s
{
	float				scale[2];
	float				offset[2];
} drawtransform_t;

typedef struct glcanvas_s {
	canvastype			type;
	float				left, right, bottom, top;
	drawtransform_t		transform;
	uint32_t			colorstack[8];
	int					colorstacktop;
	unsigned			blendmode;
	struct gltexture_s	*texture;
} glcanvas_t;

extern	glcanvas_t	glcanvas;

typedef enum menubg_t
{
	MENUBG_GLQUAKE,
	MENUBG_WINQUAKE,
	MENUBG_WINQUAKE_SCALED,
	MENUBG_DOSQUAKE,

	MENUBG_NUMTYPES,
} menubgstyle_t;

extern	cvar_t		scr_menuscale;
extern	cvar_t		scr_menubgalpha;
extern	cvar_t		scr_menubgstyle;
extern	cvar_t		scr_centerprintbg;
extern	cvar_t		scr_sbarscale;
extern	cvar_t		scr_conwidth;
extern	cvar_t		scr_conscale;
extern	cvar_t		scr_conalpha;
extern	cvar_t		scr_conbrightness;
extern	cvar_t		scr_crosshairscale;
extern	cvar_t		scr_infoscale;
extern	cvar_t		scr_usekfont;
//johnfitz

typedef enum hudstyle_t
{
	HUD_CLASSIC,
	HUD_MODERN_CENTERAMMO,		// Modern 1
	HUD_MODERN_SIDEAMMO,		// Modern 2
	HUD_QUAKEWORLD,

	HUD_COUNT,
} hudstyle_t;

extern	cvar_t		scr_hudstyle;
extern	hudstyle_t	hudstyle;

extern int scr_tileclear_updates; //johnfitz

// QVR BEGIN: C linkage for the C++ files
#ifdef __cplusplus
}
#endif
// QVR END
#endif	/* _QUAKE_SCREEN_H */

