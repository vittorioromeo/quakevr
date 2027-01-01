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

// screen.c -- master for refresh, status bar, console, chat, notify, etc

// QVR BEGIN: includes (includes rounds: explicit lists, quakedef.h split)
#include "q_version.h"
#include "q_defs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progdefs.h"
#include "q_debug_boxes.h"
#include "vr/vr_host_status.h"
#include "console.h"
#include "wad.h"
#include "vid.h"
#include "screen.h"
#include "draw.h"
#include "view.h"
#include "sbar.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "keys.h"
#include "image.h"
#include "menu.h"
#include "vr/vr_profile.h"
#include "glquake.h"
#include "host.h"
#include "vr/vr_alloccount.h"
// QVR END
#include "steam.h"
// QVR BEGIN: includes (the VR modules' C API)
#include "vr/vr_api_host.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_client.h"
#include "r_passes.h"
#include "vid_rect.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
// QVR END
#include <time.h>

/*

background clear
rendering
turtle/net/ram icons
sbar
centerprint / slow centerprint
notify lines
intermission / finale overlay
loading plaque
console
menu

required background clears
required update regions


syncronous draw mode or async
One off screen buffer, with updates either copied or xblited
Need to double buffer?


async draw will require the refresh area to be cleared, because it will be
xblited, but sync draw can just ignore it.

sync
draw

CenterPrint ()
SlowPrint ()
Screen_Update ();
Con_Printf ();

net
turn off messages option

the refresh is allways rendered, unless the console is full screen


console is:
	notify lines
	half
	full

*/


// QVR: seat-shared: the window's (its size, the loading plaque, the dialog, the pics, the HUD style cvar's)
int			glx, gly, glwidth, glheight;

float		scr_con_current;
float		scr_conlines;		// lines of console to display

//johnfitz -- new cvars
cvar_t		scr_menuscale = {"scr_menuscale", "1", CVAR_ARCHIVE};
cvar_t		scr_menubgalpha = {"scr_menubgalpha", "0.7", CVAR_ARCHIVE};
cvar_t		scr_menubgstyle = {"scr_menubgstyle", "-1", CVAR_ARCHIVE};
cvar_t		scr_centerprintbg = {"scr_centerprintbg", "2", CVAR_ARCHIVE}; // 0 = off; 1 = text box; 2 = menu box; 3 = menu strip
cvar_t		scr_sbarscale = {"scr_sbarscale", "1", CVAR_ARCHIVE};
cvar_t		scr_sbaralpha = {"scr_sbaralpha", "0.75", CVAR_ARCHIVE|CVAR_SEATPREF}; // QVR: (splitopts: each player's)
cvar_t		scr_conwidth = {"scr_conwidth", "0", CVAR_ARCHIVE};
cvar_t		scr_conscale = {"scr_conscale", "1", CVAR_ARCHIVE};
cvar_t		scr_crosshairscale = {"scr_crosshairscale", "1", CVAR_ARCHIVE};
cvar_t		scr_infoscale = {"scr_infoscale", "2.0", CVAR_ARCHIVE};
cvar_t		scr_pixelaspect = {"scr_pixelaspect", "1", CVAR_ARCHIVE};
cvar_t		scr_showfps = {"scr_showfps", "0", CVAR_ARCHIVE};
cvar_t		scr_showspeed = {"scr_showspeed", "0", CVAR_ARCHIVE};
cvar_t		scr_showspeed_ofs = {"scr_showspeed_ofs", "0", CVAR_ARCHIVE};
cvar_t		scr_clock = {"scr_clock", "0", CVAR_ARCHIVE};
//johnfitz
cvar_t		scr_usekfont = {"scr_usekfont", "0", CVAR_NONE}; // 2021 re-release

cvar_t		scr_hudstyle = {"hudstyle", "2", CVAR_ARCHIVE|CVAR_SEATPREF}; // QVR: (splitopts: each player's)
cvar_t		cl_screenshotname = {"cl_screenshotname", "screenshots/%map%_%date%_%time%", CVAR_ARCHIVE};
cvar_t		scr_demobar_timeout = {"scr_demobar_timeout", "1", CVAR_ARCHIVE};

cvar_t		scr_viewsize = {"viewsize","100", CVAR_ARCHIVE};
// QVR BEGIN: splitscreen phase 7 (docs/vr-port/SPLITSCREEN.md section 15): the seats' tiles. 0: from the window's aspect (an
// ultrawide, 2:1 or wider: side by side; else 2 seats stacked, 3 one wide on top and two below, 4 a grid); 1 side by
// side, 2 stacked, 3 one wide on top and the others below, 4 a 2x2 grid.
cvar_t		scr_splitlayout = {"scr_splitlayout", "0", CVAR_ARCHIVE};
cvar_t		scr_splitlines = {"scr_splitlines", "1", CVAR_ARCHIVE}; // QVR: splitview: the visor-styled lines between the seats' tiles (VR_SeatSeparators)
cvar_t		scr_seatmarkers = {"scr_seatmarkers", "0", CVAR_NONE}; // QVR: each tile marked with its seat's colour (1); 2 also read back after the frame (vr_seat_render_test)
cvar_t		scr_fov = {"fov","90",CVAR_ARCHIVE|CVAR_SEATPREF}; // QVR: (splitopts: each player's)	// 10 - 170
// QVR END
cvar_t		scr_fov_adapt = {"fov_adapt","1",CVAR_ARCHIVE};
cvar_t		scr_zoomfov = {"zoom_fov","30",CVAR_ARCHIVE};	// 10 - 170
cvar_t		scr_zoomspeed = {"zoom_speed","8",CVAR_ARCHIVE};
cvar_t		scr_conspeed = {"scr_conspeed","2000",CVAR_ARCHIVE};
cvar_t		scr_centertime = {"scr_centertime","2",CVAR_NONE};
cvar_t		scr_showturtle = {"showturtle","0",CVAR_NONE};
cvar_t		scr_showpause = {"showpause","1",CVAR_NONE};
cvar_t		scr_printspeed = {"scr_printspeed","8",CVAR_NONE};
cvar_t		gl_triplebuffer = {"gl_triplebuffer", "1", CVAR_ARCHIVE};

cvar_t		cl_gun_fovscale = {"cl_gun_fovscale","1",CVAR_ARCHIVE}; // Qrack
cvar_t		cl_gun_x = {"cl_gun_x","0",CVAR_ARCHIVE};
cvar_t		cl_gun_y = {"cl_gun_y","0",CVAR_ARCHIVE};
cvar_t		cl_gun_z = {"cl_gun_z","0",CVAR_ARCHIVE};

extern	char	crosshair_char;
extern	cvar_t	crosshair;
extern	cvar_t	con_notifyfade;
extern	cvar_t	con_notifyfadetime;

extern debug_boxes_t bbox_edicts; // QVR: local developer overlay
extern	cvar_t	r_showfields;
extern	cvar_t	r_showfields_align;

// QVR: seat-shared: the window's (its size, the loading plaque, the dialog, the pics, the HUD style cvar's)
qboolean	scr_initialized;		// ready to draw

// QVR: seat-shared: the window's (its size, the loading plaque, the dialog, the pics, the HUD style cvar's)
qpic_t		*scr_net;
// QVR: seat-shared: the window's (its size, the loading plaque, the dialog, the pics, the HUD style cvar's)
qpic_t		*scr_turtle;

int			clearconsole;
// QVR: removed clearnotify, which nothing read.

// QVR: was vrect_t scr_vrect; (splitscreen: each seat's view rect, V_SeatView)

// QVR: seat-shared: the window's (its size, the loading plaque, the dialog, the pics, the HUD style cvar's)
qboolean	scr_disabled_for_loading;
// QVR: seat-shared: the window's (its size, the loading plaque, the dialog, the pics, the HUD style cvar's)
qboolean	scr_drawloading;
// QVR: seat-shared: the window's (its size, the loading plaque, the dialog, the pics, the HUD style cvar's)
float		scr_disabled_time;

// QVR: seat-shared: the window's (its size, the loading plaque, the dialog, the pics, the HUD style cvar's)
int	scr_tileclear_updates = 0; //johnfitz

// QVR: seat-shared: the window's (its size, the loading plaque, the dialog, the pics, the HUD style cvar's)
hudstyle_t	hudstyle;

static void SCR_ScreenShot_f (void);

/*
===============================================================================

CENTER PRINTING

===============================================================================
*/

// QVR: splitscreen phase 3: the centre print (scr_centerstring, its times and sizes) is the seat's HUD (seathud_t,
// client.h); scr_vrect the seat's view (seatview_t's viewrect).

/*
==============
SCR_GetCenterPrintWrapLimit

Returns the maximum number of chars to be printed on a single line.
==============
*/
static int SCR_GetCenterPrintWrapLimit (void)
{
	drawtransform_t transform;
	float left, top, right, bottom;
	float width;

	Draw_GetCanvasTransform (CANVAS_MENU, &transform);
	Draw_GetTransformBounds (&transform, &left, &top, &right, &bottom);
	width = right - left;

	// avoid overlong lines
	width = LERP (320.0f, width, 0.25f);
	width = CLAMP (320.0f, width, 400.0f);

	return ((int) width) >> 3;
}

/*
==============
SCR_CenterPrint

Called for important messages that should stay in the center of the screen
for a few moments
==============
*/
void SCR_CenterPrint (const char *str) //update centerprint data
{
	seathud_t *hud = SCR_SeatHud (); // QVR: splitscreen: the current seat's
	int cols;

	str = VR_ExpandMessageTokens (str); // QVR: its flat-screen wording and the player's keys (vr_msgtokens.cpp)
	VR_GameCenterPrint (str); // QVR: the wrist gadget's hologram shows the game's

	cols = scr_usekfont.value ? SCR_GetCenterPrintWrapLimit () : 0;
	COM_WordWrap (hud->centerstring, str, sizeof (hud->centerstring), cols); // QVR: splitscreen: the seat's HUD (seathud_t)

	if (!hud->centerstring[0]) // QVR: splitscreen: the seat's HUD (seathud_t)
	{
		hud->center_lines = 0; // QVR: splitscreen: the seat's HUD (seathud_t)
		hud->center_maxcols = 0;
		return;
	}

	hud->centertime_off = scr_centertime.value; // QVR: splitscreen: the seat's HUD (seathud_t)
	hud->centertime_start = cl.time;
	if (!cl.intermission)
		hud->centertime_off += q_max (0.f, con_notifyfade.value * con_notifyfadetime.value); // QVR: splitscreen: the seat's HUD (seathud_t)

// count the number of lines for centering
	hud->center_lines = 1; // QVR: splitscreen: the seat's HUD (seathud_t)
	hud->center_maxcols = 0;
	str = hud->centerstring;
	cols = 0;
	while (*str)
	{
		if (*str == '\n')
		{
			hud->center_lines++; // QVR: splitscreen: the seat's HUD (seathud_t)
			hud->center_maxcols = q_max (hud->center_maxcols, cols);
			cols = -1; // compensate the following ++
		}
		str++;
		cols++;
	}
	hud->center_maxcols = q_max (hud->center_maxcols, cols); // QVR: splitscreen: the seat's HUD (seathud_t)
}

static void SCR_DrawCenterStringBG (seathud_t *hud, int y, float alpha) // QVR: splitscreen: the seat's HUD (seathud_t)
{
	const char *str;
	int i, len, lines, x;

	if (cl.intermission || q_min (hud->center_lines, hud->center_maxcols) <= 0 || alpha <= 0.f) // QVR: splitscreen: the seat's HUD (seathud_t)
		return;

	// skip leading empty lines (might be there just to reposition the text)
	str = hud->centerstring; // QVR: splitscreen: the seat's HUD (seathud_t)
	while (*str == '\n')
	{
		str++;
		y += CHARSIZE;
	}

	// skip trailing empty lines
	len = (int) strlen (str);
	while (len > 0 && str[len - 1] == '\n')
		--len;

	// count remaining lines
	for (i = 0, lines = 1; i < len; i++)
		if (str[i] == '\n')
			lines++;

	// draw the background
	switch ((int)scr_centerprintbg.value)
	{
	case 1:
		len = (hud->center_maxcols + 3) & ~1; // QVR: splitscreen: the seat's HUD (seathud_t)
		x = (320 - len * 8) / 2;
		Draw_PushCanvasColor (1.f, 1.f, 1.f, alpha * scr_menubgalpha.value); // QVR: Vulkan canvas state
		M_DrawTextBox (x - 8, y - 12, len, lines + 1);
		Draw_PopCanvasColor (); // QVR: Vulkan canvas state
		break;

	case 2:
		len = hud->center_maxcols + 2; // QVR: splitscreen: the seat's HUD (seathud_t)
		x = (320 - len* 8) / 2;
		Draw_PartialFadeScreen (x, x + len * 8, y - 4, y + lines * 8 + 4, alpha);
		break;

	case 3:
		Draw_PartialFadeScreen (glcanvas.left, glcanvas.right, y - 4, y + lines * 8 + 4, alpha);
		break;

	default:
		return;
	}
}

// QVR BEGIN: the centre print's fade out at the end of its time (con_notifyfade; shared with the visor's popup)
static float SCR_CenterPrintFade (seathud_t *hud)
{
	float fade = q_max (con_notifyfade.value * con_notifyfadetime.value, 0.f);
	return fade ? q_min (hud->centertime_off / fade, 1.f) : 1.f;
}

static void SCR_DrawCenterString (seathud_t *hud) //actually do the drawing
// QVR END
{
	char	*start;
	int		l;
	int		j;
	int		x, y;
	int		remaining;
	int		capx; // QVR: keycaps: the cap's left (its start mark's), -1 none
	float	alpha, forcedalpha;

	Draw_SetCanvas (CANVAS_MENU); //johnfitz // QVR: Vulkan canvas state

// the finale prints the characters one at a time
	if (cl.intermission)
	{
		remaining = scr_printspeed.value * (cl.time - hud->centertime_start); // QVR: splitscreen: the seat's HUD (seathud_t)
		alpha = 1.f;
	}
	else
	{
		// QVR: was float fade = ...; (SCR_CenterPrintFade: shared with the wrist's hologram)
		remaining = 9999;
		alpha = SCR_CenterPrintFade (hud); // QVR: the fade shared with the wrist's hologram (SCR_CenterPrintFade)
	}

	if (M_ForcedCenterPrint (&forcedalpha))
		alpha *= forcedalpha * forcedalpha;

	Draw_PushCanvasColor (1.f, 1.f, 1.f, alpha); // QVR: Vulkan canvas state

	hud->erase_center = 0; // QVR: splitscreen: the seat's HUD (seathud_t)
	start = hud->centerstring;

	if (hud->center_lines <= 4) // QVR: splitscreen: the seat's HUD (seathud_t)
		y = 200*0.35;	//johnfitz -- 320x200 coordinate system
	else
		y = 48;
	if (crosshair.value && scr_viewsize.value < 130)
		y -= 8;

	SCR_DrawCenterStringBG (hud, y, alpha); // QVR: splitscreen: the seat's HUD (seathud_t)

	do
	{
	// scan the width of the line
		for (l=0 ; start[l] ; l++)
			if (start[l] == '\n')
				break;
		x = (320 - l*8)/2;	//johnfitz -- 320x200 coordinate system
		capx = -1; // QVR: keycaps
		for (j=0 ; j<l ; j++, x+=8)
		{
			// QVR BEGIN: keycaps (VR_ExpandMessageTokens' marks round a key's label: its cap's sides, vr_ctrlicons.hpp)
			if (start[j] == 1)
			{
				capx = x;
				continue;
			}
			if (start[j] == 2)
			{
				if (capx >= 0)
					VR_DrawKeyCap2D (capx, y, (x + 8 - capx) / 8, alpha);
				capx = -1;
				continue;
			}
			if (start[j] == 3 && j + 1 < l) // keycaps2: a mouse button's icon (its mark and code: 2 characters' room)
			{
				VR_DrawMarkedIcon2D (x, y, start[j + 1], alpha);
				j++;
				x += 8;
				continue;
			}
			// QVR END
			Draw_Character (x, y, start[j]);	//johnfitz -- stretch overlays
			if (!remaining--)
				return;
		}

		y += 8;
		start += l;

		if (!*start)
			break;
		start++;		// skip the \n
	} while (1);

	Draw_PopCanvasColor (); // QVR: Vulkan canvas state
}

// QVR: a centre print shown `seconds` at least (QC viewmessage without a headset: vr_worldtext.cpp).
void SCR_CenterPrintFor (const char *str, float seconds)
{
	// QVR BEGIN: splitscreen: the current seat's HUD
	seathud_t *hud = SCR_SeatHud (); // QVR: splitscreen: the current seat's
	SCR_CenterPrint (str);
	if (hud->center_lines > 0)
		hud->centertime_off = q_max (hud->centertime_off, seconds);
}

static void SCR_CheckDrawCenterString (seathud_t *hud)
{
	if (hud->center_lines > hud->erase_lines)
		hud->erase_lines = hud->center_lines;
	// QVR END

	hud->centertime_off -= host_frametime; // QVR: splitscreen: the seat's HUD (seathud_t)

	if ((hud->centertime_off <= 0 || VR_RecordingClean ()) && !cl.intermission) // QVR: splitscreen: the seat's HUD (seathud_t); recording mode: none
		return;
	if (!M_ForcedCenterPrint (NULL))
	{
		if (Key_SeatDest () != key_game) // QVR: splitscreen phase 9: the seat's own (its seat menu, or seat 1's menus)
			return;
		if (cl.paused) //johnfitz -- don't show centerprint during a pause
			return;
		// QVR BEGIN: the wrist gadget's hologram shows it
		if (VR_CenterPrintOnWrist ()) // QVR: the wrist gadget's hologram shows it
			return;
		if (VR_CenterPrintOnVisor (hud->centerstring, SCR_CenterPrintFade (hud))) // QVR: flatscreen play's visor's popup shows it
			return;
		if (VR_CenterPrintInView (hud->centerstring, SCR_CenterPrintFade (hud))) // QVR: the headset's panel, in the flat visor popup's style (vr_panel.cpp)
			return;
		// QVR END
	}

	// QVR BEGIN: a centre print is up (in view or in the wrist's hologram): new tips wait until it is gone (vr_tips.cpp)
	SCR_DrawCenterString (hud);
}

// QVR: a centre print is up (in view or in the wrist's hologram): new tips wait until it is gone (vr_tips.cpp).
qboolean SCR_CenterPrintShowing (void)
{
	seathud_t *hud = SCR_SeatHud (); // QVR: splitscreen: the current seat's
	return hud->center_lines > 0 && hud->centertime_off > 0.f && !cl.intermission;
	// QVR END
}

void SCR_ClearCenterString (void)
{
	seathud_t *hud = SCR_SeatHud (); // QVR: splitscreen: the current seat's
	hud->centertime_off = 0;
}

//=============================================================================

/*
====================
SCR_ToggleZoom_f
====================
*/
static void SCR_ToggleZoom_f (void)
{
	if (cl.zoomdir)
		cl.zoomdir = -cl.zoomdir;
	else
		cl.zoomdir = cl.zoom > 0.5f ? -1.f : 1.f;
}

/*
====================
SCR_ZoomDown_f
====================
*/
static void SCR_ZoomDown_f (void)
{
	cl.zoomdir = 1.f;
}

/*
====================
SCR_ZoomUp_f
====================
*/
static void SCR_ZoomUp_f (void)
{
	cl.zoomdir = -1.f;
}

/*
====================
SCR_UpdateZoom
====================
*/
void SCR_UpdateZoom (void)
{
	float speed = scr_zoomspeed.value > 0.f ? scr_zoomspeed.value : 1e6;
	float delta = cl.zoomdir * speed * (cl.time - cl.oldtime);
	if (!delta)
		return;
	cl.zoom += delta;
	if (cl.zoom >= 1.f)
	{
		cl.zoom = 1.f;
		cl.zoomdir = 0.f;
	}
	else if (cl.zoom <= 0.f)
	{
		cl.zoom = 0.f;
		cl.zoomdir = 0.f;
	}
	vid.recalc_refdef = 1;
}

/*
====================
AdaptFovx
Adapt a 4:3 horizontal FOV to the current screen size using the "Hor+" scaling:
2.0 * atan(width / height * 3.0 / 4.0 * tan(fov_x / 2.0))
====================
*/
float AdaptFovx (float fov_x, float width, float height)
{
	float	a, x;

	if (fov_x < 1 || fov_x > 179)
		Sys_Error ("Bad fov: %f", fov_x);

	if (!scr_fov_adapt.value)
		return fov_x;
	if ((x = height / width) == 0.75)
		return fov_x;
	a = atan(0.75 / x * tan(fov_x / 360 * M_PI));
	a = a * 360 / M_PI;
	return a;
}

/*
====================
CalcFovy
====================
*/
float CalcFovy (float fov_x, float width, float height)
{
	float	a, x;

	if (fov_x < 1 || fov_x > 179)
		Sys_Error ("Bad fov: %f", fov_x);

	x = width / tan(fov_x / 360 * M_PI);
	a = atan(height / x);
	a = a * 360 / M_PI;
	return a;
}

/*
=================
SCR_CalcRefdef

Must be called whenever vid changes
Internal use only
=================
*/
#include "vr/iw/gl_screen_seattiles.c" // QVR: splitscreen phase 7: each seat's tile of the window (SCR_SeatRect) (moved out as it was)
static void SCR_CalcRefdef (void)
{
	float		size, scale; //johnfitz -- scale
	float		zoom;
	// QVR BEGIN: splitscreen: the seat's view, drawn in its window area
	seatview_t	*sv = V_SeatView (); // QVR: splitscreen: the seat's view, drawn in its window area
	vrect_t		area = {0, 0, glwidth, glheight}; // QVR: the window, or the seat's tile while its pass makes it the window
	vrect_t		*rect = &area;

	SCR_SeatRect (CL_SeatIndex (), &sv->rect); // QVR: (its tile in the window)
	// QVR END

// force the status bar to redraw
	Sbar_Changed ();

	scr_tileclear_updates = 0; //johnfitz

// bound viewsize
	if (scr_viewsize.value < 30)
		Cvar_SetQuick (&scr_viewsize, "30");
	if (scr_viewsize.value > 130)
		Cvar_SetQuick (&scr_viewsize, "130");

// bound fov
	if (scr_fov.value < 10)
		Cvar_SetQuick (&scr_fov, "10");
	if (scr_fov.value > 170)
		Cvar_SetQuick (&scr_fov, "170");
	if (scr_zoomfov.value < 10)
		Cvar_SetQuick (&scr_zoomfov, "10");
	if (scr_zoomfov.value > 170)
		Cvar_SetQuick (&scr_zoomfov, "170");

	vid.recalc_refdef = 0;

	//johnfitz -- rewrote this section
	size = scr_viewsize.value;
	scale = CLAMP (1.0f, scr_sbarscale.value, (float)rect->width / 320.0f); // QVR: the seat's area (was glwidth)
	scale *= (float) vid.height / vid.guiheight;

	if (size >= 120 || cl.intermission || scr_sbaralpha.value < 1 || hudstyle != HUD_CLASSIC //johnfitz -- scr_sbaralpha.value
		|| VR_VisorOn ()) // QVR: flatscreen play's visor HUD keeps no status bar's room (vr/vr_visor.cpp)
		sb_lines = 0;
	else if (size >= 110)
		sb_lines = 24 * scale;
	else
		sb_lines = 48 * scale;

	size = q_min(scr_viewsize.value, 100.f) / 100;
	//johnfitz

	//johnfitz -- rewrote this section
	// QVR BEGIN: in the seat's window area (the whole window with one seat: glwidth, glheight as before)
	r_refdef.vrect.width = q_max(rect->width * size, 96.0f); //no smaller than 96, for icons
	r_refdef.vrect.height = q_min((int)(rect->height * size), rect->height - sb_lines); //make room for sbar
	r_refdef.vrect.x = rect->x + (rect->width - r_refdef.vrect.width)/2;
	r_refdef.vrect.y = rect->y + (rect->height - sb_lines - r_refdef.vrect.height)/2;
	// QVR END
	//johnfitz

	zoom = cl.zoom;
	zoom *= zoom * (3.f - 2.f * zoom); // smoothstep
	// QVR BEGIN: on a flatscreen (vr_flatplay.cpp) the ironsight narrows this (vr_flat_aim_fov, vr_flatsight.cpp); in the
	// headset, or with it off, VR_FlatAdsFov returns the LERP unchanged. in_sdl.c IN_FovScale reads basefov, so the
	// mouse look's speed and the crosshair's distance on the screen keep their measure.
	r_refdef.basefov = VR_FlatAdsFov (LERP (scr_fov.value, scr_zoomfov.value, zoom));
	// QVR END
	r_refdef.fov_x = AdaptFovx (r_refdef.basefov, vid.width, vid.height);
	r_refdef.fov_y = CalcFovy (r_refdef.fov_x, r_refdef.vrect.width, r_refdef.vrect.height);

	sv->viewrect = r_refdef.vrect; // QVR: the seat's (scr_vrect)
}


/*
=================
SCR_SizeUp_f

Keybinding command
=================
*/
void SCR_SizeUp_f (void)
{
	Cvar_SetValueQuick (&scr_viewsize, scr_viewsize.value+10);
}


/*
=================
SCR_SizeDown_f

Keybinding command
=================
*/
void SCR_SizeDown_f (void)
{
	Cvar_SetValueQuick (&scr_viewsize, scr_viewsize.value-10);
}

static void SCR_Callback_refdef (cvar_t *var)
{
	vid.recalc_refdef = 1;
}

/*
==================
SCR_Conwidth_f -- johnfitz -- called when scr_conwidth or scr_conscale changes
==================
*/
void SCR_Conwidth_f (cvar_t *var)
{
	vid.recalc_refdef = 1;
	VID_RecalcConsoleSize ();
}

/*
==================
SCR_AutoScale_f

Sets UI scale cvars to an automatic value based on resolution
==================
*/
void SCR_AutoScale_f (void)
{
	float scale = q_min (glwidth / 640.f, glheight / 480.f);
	scale = q_max (1.f, scale);
	Cvar_SetValueQuick (&scr_conscale, scale);
	Cvar_SetValueQuick (&scr_menuscale, scale);
	Cvar_SetValueQuick (&scr_sbarscale, scale);
	Cvar_SetValueQuick (&scr_crosshairscale, scale);
}

/*
==================
SCR_PixelAspect_f
==================
*/
void SCR_PixelAspect_f (cvar_t *cvar)
{
	vid.recalc_refdef = 1;
	VID_RecalcInterfaceSize ();
}

/*
==================
SCR_HUDStyle_f

Updates hudstyle variable and invalidates refdef when scr_hudstyle changes
==================
*/
void SCR_HUDStyle_f (cvar_t *cvar)
{
	int val = (int) cvar->value;
	hudstyle = (hudstyle_t) CLAMP (0, val, (int) HUD_COUNT - 1);
	vid.recalc_refdef = 1;
}

//============================================================================

/*
==================
SCR_LoadPics -- johnfitz
==================
*/
void SCR_LoadPics (void)
{
	scr_net = Draw_PicFromWad ("net");
	scr_turtle = Draw_PicFromWad ("turtle");
}

/*
==================
SCR_Init
==================
*/
void SCR_Init (void)
{
	//johnfitz -- new cvars
	Cvar_RegisterVariable (&scr_menuscale);
	Cvar_RegisterVariable (&scr_menubgalpha);
	Cvar_RegisterVariable (&scr_menubgstyle);
	Cvar_RegisterVariable (&scr_centerprintbg);
	Cvar_RegisterVariable (&scr_sbarscale);
	Cvar_SetCallback (&scr_sbaralpha, SCR_Callback_refdef);
	Cvar_RegisterVariable (&scr_sbaralpha);
	Cvar_SetCallback (&scr_conwidth, &SCR_Conwidth_f);
	Cvar_SetCallback (&scr_conscale, &SCR_Conwidth_f);
	Cvar_RegisterVariable (&scr_conwidth);
	Cvar_RegisterVariable (&scr_conscale);
	Cvar_RegisterVariable (&scr_crosshairscale);
	Cvar_RegisterVariable (&scr_infoscale);
	Cvar_RegisterVariable (&scr_showfps);
	Cvar_RegisterVariable (&scr_showspeed);
	Cvar_RegisterVariable (&scr_showspeed_ofs);
	Cvar_RegisterVariable (&scr_clock);
	Cvar_RegisterVariable (&cl_screenshotname);
	Cvar_RegisterVariable (&scr_demobar_timeout);
	//johnfitz
	Cvar_RegisterVariable (&scr_usekfont); // 2021 re-release
	Cvar_SetCallback (&scr_fov, SCR_Callback_refdef);
	Cvar_SetCallback (&scr_fov_adapt, SCR_Callback_refdef);
	Cvar_SetCallback (&scr_zoomfov, SCR_Callback_refdef);
	Cvar_SetCallback (&scr_viewsize, SCR_Callback_refdef);
	Cvar_SetCallback (&scr_hudstyle, SCR_HUDStyle_f);
	Cvar_RegisterVariable (&scr_hudstyle);
	Cvar_RegisterVariable (&scr_fov);
	Cvar_RegisterVariable (&scr_fov_adapt);
	Cvar_RegisterVariable (&scr_zoomfov);
	Cvar_RegisterVariable (&scr_zoomspeed);
	Cvar_RegisterVariable (&scr_viewsize);
	Cvar_RegisterVariable (&scr_splitlayout); // QVR
	Cvar_RegisterVariable (&scr_splitlines); // QVR: splitview
	Cvar_RegisterVariable (&scr_seatmarkers); // QVR
	Cvar_RegisterVariable (&scr_conspeed);
	Cvar_RegisterVariable (&scr_showturtle);
	Cvar_RegisterVariable (&scr_showpause);
	Cvar_RegisterVariable (&scr_centertime);
	Cvar_RegisterVariable (&scr_printspeed);
	Cvar_RegisterVariable (&gl_triplebuffer);
	Cvar_RegisterVariable (&cl_gun_fovscale);
	Cvar_RegisterVariable (&cl_gun_x);
	Cvar_RegisterVariable (&cl_gun_y);
	Cvar_RegisterVariable (&cl_gun_z);

	Cmd_AddCommand ("scr_autoscale",SCR_AutoScale_f);

	Cmd_AddCommand ("screenshot",SCR_ScreenShot_f);
	Cmd_AddCommand ("sizeup",SCR_SizeUp_f);
	Cmd_AddCommand ("sizedown",SCR_SizeDown_f);

	Cmd_AddCommand ("togglezoom", SCR_ToggleZoom_f);
	Cmd_AddCommand ("+zoom", SCR_ZoomDown_f);
	Cmd_AddCommand ("-zoom", SCR_ZoomUp_f);

	SCR_LoadPics (); //johnfitz

	scr_initialized = true;
}

//============================================================================

/*
==============
SCR_IsClockVisible
==============
*/
static qboolean SCR_IsClockVisible (void)
{
	return scr_clock.value || Sbar_ShowingScores ();
}

/*
==============
SCR_DrawFPS -- johnfitz
==============
*/
static void SCR_DrawFPS (void)
{
	static double	oldtime = 0;
	static double	lastfps = 0;
	static struct { int frames; unsigned generated; } previous; // QVR: one sample for the window
	const unsigned generated = VR_FrameGenShown ();
	double	elapsed_time;
	int	frames;

	if (con_forcedup)
	{
		oldtime = realtime;
		previous.frames = host_framecount; // QVR: one frame across all seats and views
		previous.generated = generated;
		lastfps = 0;
		return;
	}

	elapsed_time = realtime - oldtime;
	frames = host_framecount - previous.frames; // QVR: count frames, not views

	if (elapsed_time < 0 || frames < 0)
	{
		oldtime = realtime;
		previous.frames = host_framecount; // QVR: one frame across all seats and views
		previous.generated = generated;
		return;
	}
	// update value every 3/4 second
	if (elapsed_time > 0.75)
	{
		lastfps = (frames + (generated - previous.generated)) / elapsed_time; // QVR: include only generated frames actually displayed
		oldtime = realtime;
		previous.frames = host_framecount; // QVR: one frame across all seats and views
		previous.generated = generated;
	}

	if (scr_showfps.value && scr_viewsize.value < 130 && lastfps)
	{
		char	st[16];
		int	x, y;
		if (scr_showfps.value > 0.f)
			sprintf (st, "%4.0f fps", lastfps);
		else
			sprintf (st, "%.2f ms", 1000.f / lastfps);
		x = 320 - (strlen(st)<<3);
		if (hudstyle != HUD_CLASSIC)
		{
			x = 320 - 16 - (strlen(st)<<3);
			y = 8;
			if (SCR_IsClockVisible ()) y += 8; //make room for clock
			Draw_SetCanvas (CANVAS_TOPRIGHT); // QVR: Vulkan canvas state
		}
		else
		{
			x = 320 - (strlen(st)<<3);
			y = 200 - 8;
			if (SCR_IsClockVisible ()) y -= 8; //make room for clock
			Draw_SetCanvas (CANVAS_BOTTOMRIGHT); // QVR: Vulkan canvas state
		}
		Draw_String (x, y, st);
		scr_tileclear_updates = 0;
	}
}

#include "vr/iw/gl_screen_nethud.c" // QVR: (B13) the net HUD under the clock and the frame rate (vr_net_hud) (moved out as it was)
/*
==============
SCR_DrawSpeed
==============
*/
static void SCR_DrawSpeed (void)
{
	if (cl.intermission || CL_InCutscene () || scr_viewsize.value >= 130)
		return;

	const float show_speed_interval_value = 0.05f;
	static float maxspeed = 0, display_speed = -1;
	static double lastrealtime = 0;
	float speed;
	vec3_t vel;

	if (lastrealtime > realtime)
	{
		lastrealtime = 0;
		display_speed = -1;
		maxspeed = 0;
	}

	VectorCopy (cl.velocity, vel);
	vel[2] = 0;
	speed = VectorLength (vel);

	if (speed > maxspeed)
		maxspeed = speed;

	if (scr_showspeed.value)
	{
		if (display_speed >= 0)
		{
			float y;
			char str[12];

			sprintf (str, "%d", (int) display_speed);
			Draw_SetCanvas (CANVAS_CROSSHAIR); // QVR: Vulkan canvas state
			y = CLAMP (glcanvas.top, 4.f + scr_showspeed_ofs.value, glcanvas.bottom - 8.f);
			Draw_String (-(int)strlen(str)*4, y, str);
		}
	}

	if (realtime - lastrealtime >= show_speed_interval_value)
	{
		lastrealtime = realtime;
		display_speed = maxspeed;
		maxspeed = 0;
	}
}

/*
==============
SCR_DrawClock -- johnfitz
==============
*/
static void SCR_DrawClock (void)
{
	char	str[12];

	if (SCR_IsClockVisible () && scr_viewsize.value < 130)
	{
		int minutes, seconds;

		minutes = cl.time / 60;
		seconds = ((int)cl.time)%60;

		sprintf (str,"%i:%i%i", minutes, seconds/10, seconds%10);
	}
	else
		return;

	//draw it
	if (hudstyle == HUD_CLASSIC)
	{
		Draw_SetCanvas (CANVAS_BOTTOMRIGHT); // QVR: Vulkan canvas state
		Draw_String (320 - (strlen(str)<<3), 200 - 8, str);
	}
	else
	{
		Draw_SetCanvas (CANVAS_TOPRIGHT); // QVR: Vulkan canvas state
		Draw_String (320 - 16 - (strlen(str)<<3), 8, str);
	}

	scr_tileclear_updates = 0;
}

/*
==============
SCR_PrintMirrored
==============
*/
static void SCR_PrintMirrored (int x, int y, const char *str)
{
	x += strlen (str) * 8;
	while (*str)
	{
		Draw_CharacterEx (x, y, -8, 8, 0x80 ^ (*str++));
		x -= 8;
	}
}

/*
==============
SCR_DrawDemoControls
==============
*/
static void SCR_DrawDemoControls (void)
{
	static const int	TIMEBAR_CHARS = 38;
	static float		prevspeed = 1.0f;
	static float		prevbasespeed = 1.0f;
	static float		showtime = 1.0f;
	int					i, len, x, y, min, sec;
	float				frac;
	const char			*str;
	char				name[31]; // size chosen to avoid overlap with side text

	if (!cls.demoplayback || scr_demobar_timeout.value < 0.f)
	{
		showtime = 0.f;
		return;
	}

	// Determine for how long the demo playback info should be displayed
	if (cls.demospeed != prevspeed || cls.basedemospeed != prevbasespeed ||			// speed/base speed changed
		fabs (cls.demospeed) > cls.basedemospeed ||									// fast forward/rewind
		!scr_demobar_timeout.value)													// controls always shown
	{
		prevspeed = cls.demospeed;
		prevbasespeed = cls.basedemospeed;
		showtime = scr_demobar_timeout.value > 0.f ? scr_demobar_timeout.value : 1.f;
	}
	else
	{
		showtime -= host_rawframetime;
		if (showtime < 0.f)
		{
			showtime = 0.f;
			return;
		}
	}

	// Approximate the fraction of the demo that's already been played back
	// based on the current file offset and total demo size
	// Note: we need to take into account the starting offset for pak files
	frac = (Sys_ftell (cls.demofile) - cls.demofilestart) / (double)cls.demofilesize;
	frac = CLAMP (0.f, frac, 1.f);

	if (cl.intermission)
	{
		Draw_SetCanvas (CANVAS_MENU); // QVR: Vulkan canvas state
		y = LERP (glcanvas.bottom, glcanvas.top, 0.125f) + 8;
	}
	else
	{
		Draw_SetCanvas (CANVAS_SBAR); // QVR: Vulkan canvas state
		y = glcanvas.bottom - 68;
	}
	x = (glcanvas.left + glcanvas.right) / 2 - TIMEBAR_CHARS / 2 * 8;

	// Draw status box background
	Draw_SetCanvasColor (1.f, 1.f, 1.f, scr_sbaralpha.value); // QVR: Vulkan canvas state
	M_DrawTextBox (x - 8, y - 8, TIMEBAR_CHARS, 1);
	Draw_SetCanvasColor (1.f, 1.f, 1.f, 1.f); // QVR: Vulkan canvas state

	// Print playback status on the left (paused/playing/fast-forward/rewind)
	// Note: character #13 works well as a forward symbol, but Alkaline 1.2 changes it to a disk.
	// If we have a custom conchars texture we switch to a safer alternative, the '>' character.
	if (!cls.demospeed)
		str = "II";
	else if (fabs (cls.demospeed) > 1.f)
		str = custom_conchars ? ">>" : "\xD\xD";
	else 
		str = custom_conchars ? ">" : "\xD";
	if (cls.demospeed >= 0.f)
		M_Print (x, y, str);
	else
		SCR_PrintMirrored (x, y, str);

	// Print base playback speed on the right
	if (!cls.basedemospeed)
		str = "";
	else if (fabs (cls.basedemospeed) >= 1.f)
		str = va ("%gx", fabs (cls.basedemospeed));
	else
		str = va ("1/%gx", 1.f / fabs (cls.basedemospeed));
	M_Print (x + (TIMEBAR_CHARS - strlen (str)) * 8, y, str);

	// Print demo name in the center
	COM_StripExtension (COM_SkipPath (cls.demofilename), name, sizeof (name));
	x = (glcanvas.left + glcanvas.right) / 2;
	M_Print (x - strlen (name) * 8 / 2, y, name);

	// Draw seek bar rail
	x = (glcanvas.left + glcanvas.right) / 2 - TIMEBAR_CHARS / 2 * 8;
	y -= 8;
	Draw_Character (x - 8, y, 128);
	for (i = 0; i < TIMEBAR_CHARS; i++)
		Draw_Character (x + i * 8, y, 129);
	Draw_Character (x + i * 8, y, 130);

	// Draw seek bar cursor
	x += (TIMEBAR_CHARS - 1) * 8 * frac;
	Draw_Character (x, y, 131);

	// Print current time above the cursor
	y -= 11;
	sec = (int) cl.time;
	min = sec / 60;
	sec %= 60;
	str = va ("%i:%02i", min, sec);
	x -= (strchr (str, ':') - str) * 8; // align ':' with cursor
	len = strlen (str);
	// M_DrawTextBox effectively rounds width up to a multiple of 2,
	// so if our length is odd we pad by half a character on each side
	Draw_SetCanvasColor (1.f, 1.f, 1.f, scr_sbaralpha.value); // QVR: Vulkan canvas state
	M_DrawTextBox (x - 8 - (len & 1) * 8 / 2, y - 8, len + (len & 1), 1);
	Draw_SetCanvasColor (1.f, 1.f, 1.f, 1.f); // QVR: Vulkan canvas state
	Draw_String (x, y, str);
}

/*
==============
SCR_DrawDevStats
==============
*/
static void SCR_DrawDevStats (void)
{
	char	str[40];
	int		y = 25-10; //10=number of lines to print
	int		x = 0; //margin

	if (!devstats.value)
		return;

	Draw_SetCanvas (CANVAS_BOTTOMLEFT); // QVR: Vulkan canvas state

	Draw_Fill (x, y*8, 21*8, 10*8, 0, 0.5); //dark rectangle

	sprintf (str, "devstats | Curr  Peak");
	Draw_String (x, (y++)*8-x, str);

	sprintf (str, "---------+-----------");
	Draw_String (x, (y++)*8-x, str);

	sprintf (str, "Edicts   |%5i %5i", dev_stats.edicts, dev_peakstats.edicts);
	Draw_String (x, (y++)*8-x, str);

	sprintf (str, "Packet   |%5i %5i", dev_stats.packetsize, dev_peakstats.packetsize);
	Draw_String (x, (y++)*8-x, str);

	sprintf (str, "Visedicts|%5i %5i", dev_stats.visedicts, dev_peakstats.visedicts);
	Draw_String (x, (y++)*8-x, str);

	sprintf (str, "Efrags   |%5i %5i", dev_stats.efrags, dev_peakstats.efrags);
	Draw_String (x, (y++)*8-x, str);

	sprintf (str, "Dlights  |%5i %5i", dev_stats.dlights, dev_peakstats.dlights);
	Draw_String (x, (y++)*8-x, str);

	sprintf (str, "Beams    |%5i %5i", dev_stats.beams, dev_peakstats.beams);
	Draw_String (x, (y++)*8-x, str);

	sprintf (str, "Tempents |%5i %5i", dev_stats.tempents, dev_peakstats.tempents);
	Draw_String (x, (y++)*8-x, str);

	sprintf (str, "VK upload|%4iK %4iK", dev_stats.gpu_upload/1024, dev_peakstats.gpu_upload/1024); // QVR: Vulkan transfer counters
	Draw_String (x, (y++)*8-x, str);
}

/*
==============
SCR_DrawTurtle
==============
*/
static void SCR_DrawTurtle (void)
{
	static int	count;

	if (!scr_showturtle.value)
		return;

	if (host_frametime < 0.1)
	{
		count = 0;
		return;
	}

	count++;
	if (count < 3)
		return;

	Draw_SetCanvas (CANVAS_DEFAULT); //johnfitz // QVR: Vulkan canvas state

	Draw_Pic (V_SeatView ()->viewrect.x, V_SeatView ()->viewrect.y, scr_turtle); // QVR: the seat's view
}

/*
==============
SCR_DrawNet
==============
*/
static void SCR_DrawNet (void)
{
	if (realtime - cl.last_received_message < 0.3)
		return;
	if (cls.demoplayback)
		return;

	Draw_SetCanvas (CANVAS_DEFAULT); //johnfitz // QVR: Vulkan canvas state

	Draw_Pic (V_SeatView ()->viewrect.x+64, V_SeatView ()->viewrect.y, scr_net); // QVR: the seat's view
}

/*
==============
DrawPause
==============
*/
static void SCR_DrawPause (void)
{
	qpic_t	*pic;
	float	alpha;
	qboolean recolor; // QVR

	if (!cl.paused)
		return;

	if (!scr_showpause.value)		// turn off for screenshots
		return;

	if (M_ForcedCenterPrint (&alpha))
	{
		alpha = 1.f - alpha;
		if (alpha <= 0.f)
			return;
	}
	else
		alpha = 1.f;

	Draw_SetCanvas (CANVAS_MENU); //johnfitz
	Draw_PushCanvasColor (1.f, 1.f, 1.f, alpha);
	recolor = Draw_SetMenuRecolor (true); // QVR: in the menus' red

	pic = Draw_CachePic ("gfx/pause.lmp");
	Draw_Pic ( (320 - pic->width)/2, (240 - 48 - pic->height)/2, pic); //johnfitz -- stretched menus

	Draw_SetMenuRecolor (recolor); // QVR
	Draw_PopCanvasColor ();

	scr_tileclear_updates = 0; //johnfitz
}

/*
==============
SCR_DrawLoading
==============
*/
static void SCR_DrawLoading (void)
{
	qpic_t	*pic;
	qboolean recolor; // QVR

	if (!scr_drawloading)
		return;

	Draw_SetCanvas (CANVAS_MENU); //johnfitz
	recolor = Draw_SetMenuRecolor (true); // QVR: in the menus' red

	pic = Draw_CachePic ("gfx/loading.lmp");
	Draw_Pic ( (320 - pic->width)/2, (240 - 48 - pic->height)/2, pic); //johnfitz -- stretched menus
	Draw_SetMenuRecolor (recolor); // QVR

	scr_tileclear_updates = 0; //johnfitz
}

/*
==============
SCR_DrawSaving
==============
*/
static void SCR_DrawSaving (void)
{
	int x, y;

	if (!Host_IsSaving ())
		return;

	Draw_SetCanvas (CANVAS_TOPRIGHT); // QVR: Vulkan canvas state

	x = 320 - 16 - draw_disc->width;
	y = 8;
	if (hudstyle != HUD_CLASSIC && scr_viewsize.value < 130)
	{
		if (SCR_IsClockVisible ()) y += 8;
		if (scr_showfps.value) y += 8;
		if (y != 8)
			y += 8;
	}

	Draw_Pic (x, y, draw_disc);
}

#include "vr/iw/gl_screen_relight.c" // QVR: the in-game relighting's progress (vr_relight.cpp) (moved out as it was)
/*
==============
SCR_DrawCrosshair -- johnfitz
==============
*/
static void SCR_DrawCrosshair (void)
{
	if (cl.intermission || CL_InCutscene () || !crosshair.value || scr_viewsize.value >= 130)
		return;
	if (VR_FlatXhairOn ()) // QVR: flatscreen play's visor crosshair instead (vr/vr_flatxhair.cpp)
		return;

	Draw_SetCanvas (CANVAS_CROSSHAIR);
	// QVR BEGIN: the flatscreen ironsight's picture moved on the screen takes the crosshair with it (0 0 outside it).
	float shiftx, shifty;
	VR_FlatCrosshairShift (&shiftx, &shifty);
	const float canvas = vid.guiheight / CLAMP (1.0f, scr_crosshairscale.value, 10.0f);
	// QVR: and the ironsight fades it out over its own travel, back in on release (1 outside it).
	const float alpha = VR_FlatCrosshairAlpha ();
	if (alpha <= 0.f)
		return;
	Draw_PushCanvasColor (1.f, 1.f, 1.f, alpha);
	Draw_Character(-4 + (int)(shiftx * canvas), -4 + (int)(shifty * canvas), crosshair_char);
	Draw_PopCanvasColor ();
	// QVR END
}

typedef struct
{
	float	scale[2];
	float	offset[2];
} canvasmap_t;

/*
==============
SCR_SetupProjToCanvasMap

Computes mapping from NDC coordinates (-1..1) to canvas coordinates
Note: canvas Y increases from top to bottom, GL Y is bottom to top
==============
*/
static void SCR_SetupProjToCanvasMap (canvasmap_t *remap)
{
	float	xmin, ymin, width, height;

	width = r_refdef.vrect.width / (float)glwidth * (glcanvas.right - glcanvas.left);
	height = r_refdef.vrect.height / (float)glheight * (glcanvas.top - glcanvas.bottom);
	xmin = glcanvas.left + (r_refdef.vrect.x / (float)glwidth) * (glcanvas.right - glcanvas.left);
	ymin = glcanvas.bottom - ((glheight - r_refdef.vrect.y - r_refdef.vrect.height) / (float)glheight) * (glcanvas.bottom - glcanvas.top);

	remap->scale[0]  = width * 0.5f;
	remap->offset[0] = width * 0.5f + xmin;
	remap->scale[1]  = height * 0.5f;
	remap->offset[1] = height * 0.5f + ymin;
}

/*
==============
SCR_ProjToCanvas
==============
*/
static void SCR_ProjToCanvas (const vec3_t proj, const canvasmap_t *remap, float *outx, float *outy)
{
	*outx = proj[0] * remap->scale[0] + remap->offset[0];
	*outy = proj[1] * remap->scale[1] + remap->offset[1];
}

/*
==============
SCR_GetEntityBottom
==============
*/
// QVR BEGIN: read the local debug snapshot instead of switching into the server VM
static void SCR_GetEntityBottom (const debug_box_t *ed, vec3_t pos)
{
	pos[0] = ed->origin[0] + (ed->mins[0] + ed->maxs[0]) * 0.5f;
	pos[1] = ed->origin[1] + (ed->mins[1] + ed->maxs[1]) * 0.5f;
	pos[2] = ed->origin[2] + ed->mins[2];

	// If it's a point entity, move anchor point down by 8 units to avoid overlapping debug visualization
	if (VectorCompare (ed->mins, ed->maxs))
		pos[2] -= 8.f;
}

/*
==============
SCR_GetEntityCenter
==============
*/
static void SCR_GetEntityCenter (const debug_box_t *ed, vec3_t pos)
{
	if (!VectorCompare (ed->mins, ed->maxs))
	{
		pos[0] = ed->origin[0] + (ed->mins[0] + ed->maxs[0]) * 0.5f;
		pos[1] = ed->origin[1] + (ed->mins[1] + ed->maxs[1]) * 0.5f;
		pos[2] = ed->origin[2] + (ed->mins[2] + ed->maxs[2]) * 0.5f;
	}
	else
	{
		VectorCopy (ed->origin, pos);
	}
}

/*
==============
SCR_ClipToFrustum

Clips the position to the view frustum towards a reference point.
==============
*/
static void SCR_ClipToFrustum (vec3_t pos, const vec3_t ref)
{
	int i;

	for (i = 0; i < 4; i++)
	{
		mplane_t *plane = &frustum[i];
		float dist = DotProduct (plane->normal, pos) - plane->dist;
		if (dist < 0.f)
		{
			float ref_dist = DotProduct (plane->normal, ref) - plane->dist;
			if (ref_dist != dist)
				VectorLerp (pos, ref, -dist / (ref_dist - dist), pos);
		}
	}
}

/*
==============
SCR_DrawKeyValueOverlay
==============
*/
static void SCR_DrawKeyValueOverlay (float x, float y, const char *multistr, const vec3_t bgcolor)
{
	int			ofs, numlines, keylen, vallen, maxkey, maxval;
	const char	*key, *val;

	// Compute column widths and total number of lines
	for (ofs = numlines = maxkey = maxval = 0; ofs < (int) VEC_SIZE (multistr); numlines++)
	{
		key = multistr + ofs;
		keylen = (int) strlen (key);
		ofs += keylen + 1;

		val = multistr + ofs;
		vallen = (int) strlen (val);
		ofs += vallen + 1;

		if (keylen == 0)
		{
			// empty key, value is printed centered
			keylen = vallen * CHARSIZE / 2;
			maxkey = q_max (maxkey, keylen);
			maxval = q_max (maxval, keylen);
		}
		else
		{
			// key/value pair, we leave half a character on each side for spacing
			maxkey = q_max (maxkey, keylen * CHARSIZE + CHARSIZE / 2);
			maxval = q_max (maxval, vallen * CHARSIZE + CHARSIZE / 2);
		}
	}

	// Try to keep as much text as possible on screen
	if (y > glcanvas.bottom - numlines * CHARSIZE)
		y = glcanvas.bottom - numlines * CHARSIZE;
	if (y < glcanvas.top)
		y = glcanvas.top;
	if (x > glcanvas.right - maxval)
		x = glcanvas.right - maxval;
	if (x < glcanvas.left + maxkey)
		x = glcanvas.left + maxkey;

	// Draw background box
	Draw_FillEx (x - maxkey, y, maxkey + maxval, numlines * CHARSIZE, bgcolor, 0.75f);

	// Print each line
	for (ofs = 0; ofs < (int) VEC_SIZE (multistr); y += CHARSIZE)
	{
		key = multistr + ofs;
		keylen = (int) strlen (key);
		ofs += keylen + 1;

		val = multistr + ofs;
		vallen = (int) strlen (val);
		ofs += vallen + 1;

		if (keylen == 0)
		{
			// empty key, center-print the value
			Draw_StringEx (x - vallen * CHARSIZE / 2, y, CHARSIZE, val);
		}
		else
		{
			// key/value pair, leave half a character on each side for spacing
			Draw_StringEx (x - CHARSIZE / 2 - keylen * CHARSIZE, y, CHARSIZE, key);
			Draw_StringEx (x + CHARSIZE / 2, y, CHARSIZE, val);
		}
	}
}

/*
==============
SCR_DrawEdictInfo

Show info for the highlighted entity with r_showfields/r_showbboxes
==============
*/

static char *scr_edictoverlaystrings = NULL;

static void SCR_DrawEdictInfo (void)
{
	char		tinted[1024];
	int			i;
	float		x, y;
	canvasmap_t	proj2canvas;
	vec3_t		crosshair, focus, anchor, proj, bgcolor;
	const debug_box_t *ed;

	if (VEC_SIZE (bbox_edicts.linked) == 0 && VEC_SIZE (r_pointfile) == 0)
		return;

	Draw_SetCanvas (CANVAS_INFO);
	SCR_SetupProjToCanvasMap (&proj2canvas);
	VectorMA (r_origin, 8.f, vpn, crosshair);

	// If a pointfile was loaded, print "Leak" at the beginning
	if (VEC_SIZE (r_pointfile) != 0)
	{
		VectorCopy (r_pointfile[0], anchor);
		SCR_ClipToFrustum (anchor, crosshair);
		ProjectVector (anchor, r_matviewproj, proj);
		SCR_ProjToCanvas (proj, &proj2canvas, &x, &y);

		VEC_CLEAR (scr_edictoverlaystrings);
		MultiString_Append (&scr_edictoverlaystrings, "");
		COM_TintString ("Leak", tinted, sizeof (tinted));
		MultiString_Append (&scr_edictoverlaystrings, tinted);

		SCR_DrawKeyValueOverlay (x, y, scr_edictoverlaystrings, rgb_black);
	}

	if (VEC_SIZE (bbox_edicts.linked) == 0)
		return;

	SCR_GetEntityCenter (&bbox_edicts.boxes[bbox_edicts.linked[0]], focus);
	SCR_ClipToFrustum (focus, crosshair);

	// Show edict numbers and classnames for all highlighted entities.
	// Note: reversed order, so that the focused entity is drawn last,
	// on top of all the others.
	for (i = (int) VEC_SIZE (bbox_edicts.linked) - 1; i >= 0; i--)
	{
		ed = &bbox_edicts.boxes[bbox_edicts.linked[i]];

		// Compute anchor point
		if (i == 0)
		{
			// With r_showfields_align 0 the field overlay tracks the focused entity,
			// so we disable the simple one (number + classname) to avoid overlap.
			if (!r_showfields_align.value)
				continue;
			//SCR_GetEntityBottom (ed, anchor);
			SCR_GetEntityCenter (ed, anchor);
			SCR_ClipToFrustum (anchor, crosshair);
		}
		else
		{
			SCR_GetEntityCenter (ed, anchor);
			SCR_ClipToFrustum (anchor, focus);
		}
		ProjectVector (anchor, r_matviewproj, proj);
		SCR_ProjToCanvas (proj, &proj2canvas, &x, &y);

		// Simple overlay: centered edict number and classname (if not empty)
		VEC_CLEAR (scr_edictoverlaystrings);
		MultiString_Append (&scr_edictoverlaystrings, "");
		MultiString_Append (&scr_edictoverlaystrings, va ("edict %d", ed->number));
		if (bbox_edicts.names[ed->name])
		{
			MultiString_Append (&scr_edictoverlaystrings, "");
			MultiString_Append (&scr_edictoverlaystrings, bbox_edicts.names + ed->name);
		}

		// Set background color based on link type
		switch (ed->links)
		{
		default:
		case SHOWBBOX_LINK_NONE:		VectorSet (bgcolor, 0.f,	0.f,	0.f); break;
		case SHOWBBOX_LINK_INCOMING:	VectorSet (bgcolor, 0.25f,	0.125f,	0.125f); break;
		case SHOWBBOX_LINK_OUTGOING:	VectorSet (bgcolor, 0.125f,	0.125f,	0.25f); break;
		case SHOWBBOX_LINK_BOTH:		VectorSet (bgcolor, 0.25f,	0.125f,	0.25f); break;
		}

		SCR_DrawKeyValueOverlay (x, y, scr_edictoverlaystrings, bgcolor);
	}

	// Show all relevant entity fields for the highlighted entity (first in bbox_edicts.linked)
	if (r_showfields.value)
	{
		ed = &bbox_edicts.boxes[bbox_edicts.linked[0]];

		// Compute anchor point
		SCR_GetEntityBottom (ed, anchor);
		ProjectVector (anchor, r_matviewproj, proj);
		SCR_ProjToCanvas (proj, &proj2canvas, &x, &y);

		// r_showfields_align 1 locks the overlay to the bottom-right
		if (r_showfields_align.value)
		{
			x = glcanvas.right;
			y = glcanvas.bottom;
		}

		// Build overlay text: first 2 lines are entity number and classname
		VEC_CLEAR (scr_edictoverlaystrings);
		MultiString_Append (&scr_edictoverlaystrings, "Edict");
		MultiString_Append (&scr_edictoverlaystrings, va ("%d", ed->number));
		COM_TintString ("classname", tinted, sizeof (tinted));
		MultiString_Append (&scr_edictoverlaystrings, tinted);
		MultiString_Append (&scr_edictoverlaystrings, bbox_edicts.names + ed->name);

		// Add all relevant fields, excluding classname (already added to the header)
		for (size_t offset = 0; offset < VEC_SIZE (bbox_edicts.fields);)
		{
			stringview_t line;
			const char *key = bbox_edicts.fields + offset;
			const char *val = key + strlen (key) + 1;
			offset += strlen (key) + strlen (val) + 2;
			COM_TintString (key, tinted, sizeof (tinted));
			while (COM_ParseLine (&val, &line))
			{
				MultiString_Append (&scr_edictoverlaystrings, tinted);
				MultiString_AppendN (&scr_edictoverlaystrings, line.data, line.len);
				tinted[0] = ' ';
				tinted[1] = '\0';
			}
		}

		SCR_DrawKeyValueOverlay (x, y, scr_edictoverlaystrings, rgb_black);
	}
	// QVR END
}


//=============================================================================


/*
==================
SCR_SetUpToDrawConsole
==================
*/
// QVR BEGIN: mixedseats phase 3: the seat whose console is shown (beside a desk seat key_dest is each seat's own: the desk
// player's console is drawn in his view, the headset player's in the headset; kept while it goes up)
static int scr_conseat; // QVR: seat-shared: the one console's
static int scr_deskconsoledraws; // QVR: seat-shared: the console drawn in the desk seat's view (vr_seat_mixed_test)

int SCR_DeskConsoleDraws (void)
{
	return scr_deskconsoledraws;
}
// QVR END

static void SCR_SetUpToDrawConsole (void)
{
	int other; // QVR
	//johnfitz -- let's hack away the problem of slow console when host_timescale is <0
	extern cvar_t host_timescale;
	float timescale, conspeed;
	//johnfitz

	VID_RecalcConsoleSize (); // QVR: (in the headset the menus' zone it fills may have changed)
	Con_CheckResize ();

	if (scr_drawloading)
		return;		// never a console with loading plaque

// decide on the height of the console
	con_forcedup = !cl.worldmodel || cls.signon != SIGNONS;

	// QVR BEGIN: mixedseats phase 3: the desk player's console (or the headset player's)
	other = VR_SeatKeyDestElsewhere (key_console); // QVR: mixedseats phase 3: the desk player's console (or the headset player's)
	if (con_forcedup || key_dest == key_console || !VR_SeatOwnKeyDest ())
		scr_conseat = CL_SeatIndex ();
	else if (other >= 0)
		scr_conseat = other;

	// QVR END
	if (con_forcedup)
	{
		scr_conlines = glheight; //full screen //johnfitz -- glheight instead of vid.height
		scr_con_current = scr_conlines;
	}
	else if (key_dest == key_console || other >= 0 || M_WantsConsole (NULL)) // QVR: (mixedseats: or the other player's)
		scr_conlines = glheight * Con_HeightFraction (); // QVR (consolemod): con_height (was half the screen)
	else
		scr_conlines = 0; //none visible

	if (Con_Resizing ()) // QVR (consolemod): its bottom edge dragged: there at once
		scr_con_current = scr_conlines;

	timescale = (host_timescale.value > 0) ? host_timescale.value : 1; //johnfitz -- timescale
	conspeed = (scr_conspeed.value > 0 && !cls.timedemo) ? scr_conspeed.value : 1e6f;

	// make sure the console isn't too slow to come down if we're forcing it open to preview a specific option
	if (key_dest == key_menu)
		conspeed = q_max (conspeed, 2000.f);

	if (scr_conlines < scr_con_current)
	{
		// ericw -- (glheight/600.0) factor makes conspeed resolution independent, using 800x600 as a baseline
		scr_con_current -= conspeed*(glheight/600.0)*host_frametime/timescale; //johnfitz -- timescale
		if (scr_conlines > scr_con_current)
			scr_con_current = scr_conlines;
	}
	else if (scr_conlines > scr_con_current)
	{
		// ericw -- (glheight/600.0)
		scr_con_current += conspeed*(glheight/600.0)*host_frametime/timescale; //johnfitz -- timescale
		if (scr_conlines < scr_con_current)
			scr_con_current = scr_conlines;
	}

	if (clearconsole++ < vid.numpages)
		Sbar_Changed ();

	if (!con_forcedup && scr_con_current)
		scr_tileclear_updates = 0; //johnfitz
}

/*
==================
SCR_DrawConsole
==================
*/
static void SCR_DrawConsole (void)
{
	if (scr_con_current && (!VR_SeatOwnKeyDest () || scr_conseat == CL_SeatIndex ())) // QVR: (mixedseats: its own seat's view)
	{
		if (key_dest != key_menu || (!con_forcedup || M_WantsConsole (NULL)))
			Con_DrawConsole (scr_con_current, true, key_dest == key_console);
		else
			Draw_ConsoleBackground ();
		clearconsole = 0;
	}
	else
	{
		if (key_dest == key_game || key_dest == key_message)
			Con_DrawNotify ();	// only draw notify in game
	}
}


/*
==============================================================================

SCREEN SHOTS

==============================================================================
*/

/*
==================
SCR_GetCleanMapTitle
==================
*/
static void SCR_GetCleanMapTitle (char *buf, size_t maxchars)
{
	char clean[countof (cl.levelname)];
	size_t i, j;

	for (i = j = 0; i + 1 < countof (cl.levelname) && cl.levelname[i]; i++)
	{
		char c = cl.levelname[i] & 0x7f;
		switch (c)
		{
		case '/':
		case '|':
		case ':':
		case '\n':
			c = '-';
			break;
		case '*':
			c = '=';
			break;
		case '<':
			c = '[';
			break;
		case '>':
			c = ']';
			break;
		case '?':
		case '!':
			c = '.';
			break;
		case '"':
			c = '\'';
			break;
		case '\t':
			c = ' ';
			break;
		case '\\':
			if (i + 1 < countof (cl.levelname) && cl.levelname[i] == 'n')
				i++;
			c = '-';
			break;
		default:
			break;
		}
		// remove leading spaces, replace consecutive spaces with a single one
		if (c != ' ' || (j > 0 && clean[j - 1] != c))
			clean[j++] = c;
	}
	clean[j++] = '\0';

	UTF8_FromQuake (buf, maxchars, clean);
}

/*
==================
SCR_ExpandVariables

Returns true if format contains any variables
==================
*/
static qboolean SCR_ExpandVariables (const char *fmt, char *dst, size_t maxchars)
{
	time_t		now;
	struct tm	*lt;
	char		var[256];
	size_t		i, j, k, numvars;

	if (!maxchars)
		return false;
	--maxchars;

	time (&now);
	lt = localtime (&now);

	for (i = j = numvars = 0; j < maxchars && fmt[i]; /**/)
	{
		if (fmt[i] != '%')
		{
			dst[j++] = fmt[i];
			i++;
			continue;
		}

		i++;
		if (fmt[i] == '%')
		{
			dst[j++] = '%';
			i++;
			continue;
		}

		// find closing %
		for (k = 0; fmt[i + k]; k++)
			if (fmt[i + k] == '%')
				break;

		#define IS_VAR(s)	(k == strlen (s) && q_strncasecmp (fmt + i, s, k) == 0)

		if (IS_VAR ("map"))
		{
			if (cls.state == ca_connected && cls.signon == SIGNONS)
				q_strlcpy (var, cl.mapname, sizeof (var));
			else if (key_dest == key_menu)
				q_strlcpy (var, "menu", sizeof (var));
			else
				q_strlcpy (var, "console", sizeof (var));
		}
		else if (IS_VAR ("maptitle"))
		{
			if (cls.state == ca_connected && cls.signon == SIGNONS)
				SCR_GetCleanMapTitle (var, sizeof (var));
			else if (key_dest == key_menu)
				q_strlcpy (var, "menu", sizeof (var));
			else
				q_strlcpy (var, "console", sizeof (var));
		}
		else if (IS_VAR ("date"))
			q_snprintf (var, sizeof (var), "%04d-%02d-%02d", lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday);
		else if (IS_VAR ("time"))
			q_snprintf (var, sizeof (var), "%02d-%02d-%02d", lt->tm_hour, lt->tm_min, lt->tm_sec);
		else if (IS_VAR ("year"))
			q_snprintf (var, sizeof (var), "%04d", lt->tm_year + 1900);
		else if (IS_VAR ("month"))
			q_snprintf (var, sizeof (var), "%02d", lt->tm_mon + 1);
		else if (IS_VAR ("day"))
			q_snprintf (var, sizeof (var), "%02d", lt->tm_mday);
		else if (IS_VAR ("hour"))
			q_snprintf (var, sizeof (var), "%02d", lt->tm_hour);
		else if (IS_VAR ("min"))
			q_snprintf (var, sizeof (var), "%02d", lt->tm_min);
		else if (IS_VAR ("sec"))
			q_snprintf (var, sizeof (var), "%02d", lt->tm_sec);
		else // unknown variable, write name and percentage signs
			q_snprintf (var, sizeof (var), "%%%.*s%%", (int)k, fmt + i);

		#undef IS_VAR

		// advance format cursor
		i += k;
		if (fmt[i]) // skip closing %
			i++;

		// append variable value
		k = strlen (var);
		if (k > maxchars - j)
			k = maxchars - j;
		memcpy (dst + j, var, k);
		j += k;
		numvars++;
	}

	dst[j++] = '\0';

	return numvars != 0;
}

static void SCR_ScreenShot_Usage (void)
{
	Con_Printf ("usage: screenshot <format> <quality>\n");
	Con_Printf ("   format must be \"png\" or \"tga\" or \"jpg\"\n");
	Con_Printf ("   quality must be 1-100\n");
}

/*
==================
SCR_ScreenShot_f
==================
*/
static void SCR_ScreenShot_f (void)
{
	byte	*buffer;
	char	ext[4];
	int		i, quality;

	Q_strncpy (ext, "png", sizeof(ext));

	if (Cmd_Argc () >= 2)
	{
		const char	*requested_ext = Cmd_Argv (1);

		if (!q_strcasecmp ("png", requested_ext)
		    || !q_strcasecmp ("tga", requested_ext)
		    || !q_strcasecmp ("jpg", requested_ext))
			Q_strncpy (ext, requested_ext, sizeof(ext));
		else
		{
			SCR_ScreenShot_Usage ();
			return;
		}
	}

// read quality as the 3rd param (only used for JPG)
	quality = 90;
	if (Cmd_Argc () >= 3)
		quality = Q_atoi (Cmd_Argv(2));
	if (quality < 1 || quality > 100)
	{
		SCR_ScreenShot_Usage ();
		return;
	}

//get data
	if (!(buffer = (byte *) VR_HeapMalloc(glwidth*glheight*3))) // QVR: the counted heap (vr_alloccount.h)
	{
		Con_Printf ("SCR_ScreenShot_f: Couldn't allocate memory\n");
		return;
	}

	if (scr_viewsize.value >= 130)
	{
		qboolean oldskip = scr_skipupdate;
		Con_ClearNotify ();
		SCR_ClearCenterString ();
		scr_skipupdate = 1; // don't swap buffers at end of frame
		SCR_UpdateScreen ();
		scr_skipupdate = oldskip;
	}

	VID_ReadLastFrame (glx, gly, glwidth, glheight, buffer); // QVR: from the buffer that holds the frame just drawn (gl_vidsdl_loading.c)

// now write the file
	if (!Steam_SaveScreenshot (buffer, glwidth, glheight))
	{
		char		basename[MAX_OSPATH];
		char		imagename[MAX_OSPATH];
		char		checkname[MAX_OSPATH];
		qboolean	ok, has_vars;

	// find a file name to save it to
		has_vars = SCR_ExpandVariables (cl_screenshotname.string, basename, sizeof (basename));
		if (!basename[0])
			q_strlcpy (basename, SCREENSHOT_PREFIX, sizeof (basename));

		if (!has_vars)
			goto append_index;

		q_snprintf (imagename, sizeof (imagename), "%s.%s", basename, ext);
		q_snprintf (checkname, sizeof (checkname), "%s/%s", com_gamedir, imagename);
		if (Sys_FileType (checkname) != FS_ENT_NONE || VR_ScreenshotPending (imagename)) // base name already used, try appending an index (QVR: or being written)
		{
		append_index:
			// append underscore if basename ends with a digit
			i = (int) strlen (basename);
			if (i && i + 1 < (int) countof (basename) && (unsigned int)(basename[i - 1] - '0') < 10u)
			{
				basename[i] = '_';
				basename[i + 1] = '\0';
			}

			for (i = has_vars; i < 10000; i++)
			{
				q_snprintf (imagename, sizeof (imagename), "%s%04i.%s", basename, i, ext);
				q_snprintf (checkname, sizeof (checkname), "%s/%s", com_gamedir, imagename);
				if (Sys_FileType (checkname) == FS_ENT_NONE && !VR_ScreenshotPending (imagename)) // QVR: nor being written
					break;	// file doesn't exist
			}
			if (i == 10000)
			{
				Con_Printf ("SCR_ScreenShot_f: Couldn't find an unused filename\n");
				VR_HeapFree (buffer); // QVR: the counted heap (vr_alloccount.h)
				return;
			}
		}

		// QVR BEGIN: a PNG is encoded and saved on the game's thread pool (most of a screenshot's time: a hitch in the
		// headset, a voice note's): the job owns the buffer; it is saved under another name, renamed when complete
		if (!q_strncasecmp (ext, "png", sizeof(ext)) && VR_ScreenshotWrite (imagename, buffer, glwidth, glheight))
		{
			UTF8_ToQuake (basename, sizeof (basename), imagename);
			Con_SafePrintf ("Wrote ");
			Con_LinkPrintf (va("%s/%s", com_gamedir, imagename), "%s", basename);
			Con_SafePrintf ("\n");
			return;
		}
		// QVR END
		if (!q_strncasecmp (ext, "png", sizeof(ext)))
			ok = Image_WritePNG (imagename, buffer, glwidth, glheight, 24, false);
		else if (!q_strncasecmp (ext, "tga", sizeof(ext)))
			ok = Image_WriteTGA (imagename, buffer, glwidth, glheight, 24, false);
		else if (!q_strncasecmp (ext, "jpg", sizeof(ext)))
			ok = Image_WriteJPG (imagename, buffer, glwidth, glheight, 24, quality, false);
		else
			ok = false;

		UTF8_ToQuake (basename, sizeof (basename), imagename);
		if (ok)
		{
			Con_SafePrintf ("Wrote ");
			Con_LinkPrintf (va("%s/%s", com_gamedir, imagename), "%s", basename);
			Con_SafePrintf ("\n");
		}
		else
			Con_Printf ("SCR_ScreenShot_f: Couldn't create %s\n", basename);
	}

	VR_HeapFree (buffer); // QVR: the counted heap (vr_alloccount.h)
}


//=============================================================================


/*
===============
SCR_BeginLoadingPlaque

================
*/
void SCR_BeginLoadingPlaque (void)
{
	int i; // QVR

	S_StopAllSounds (true);

	if (cls.state != ca_connected)
		return;
	if (cls.signon != SIGNONS)
		return;

// redraw with no console and the loading plaque
	if (key_dest != key_console)
	{
		Con_ClearNotify ();
		// don't reset console when advancing to a new demo while previewing a console option
		if (!M_WantsConsole (NULL))
			scr_con_current = 0;
		scr_drawloading = true;
	}

	for (i = 0; i < 4; i++) // QVR: splitscreen: every seat's centre print
		SCR_SeatHudOf (i)->centertime_off = 0;
	Sbar_Changed ();
	SCR_UpdateScreen ();
	scr_drawloading = false;

	scr_disabled_for_loading = true;
	scr_disabled_time = realtime;
}

/*
===============
SCR_EndLoadingPlaque

================
*/
void SCR_EndLoadingPlaque (void)
{
	scr_disabled_for_loading = false;
	Con_ClearNotify ();
}

//=============================================================================

// QVR: seat-shared: the window's (its size, the loading plaque, the dialog, the pics, the HUD style cvar's)
const char	*scr_notifystring;
// QVR: seat-shared: the window's (its size, the loading plaque, the dialog, the pics, the HUD style cvar's)
qboolean	scr_drawdialog;

static void SCR_DrawNotifyString (void)
{
	const char	*start;
	int		l;
	int		j;
	int		x, y;

	Draw_SetCanvas (CANVAS_MENU); //johnfitz // QVR: Vulkan canvas state

	start = scr_notifystring;

	y = 200 * 0.35; //johnfitz -- stretched overlays

	do
	{
	// scan the width of the line
		for (l=0 ; l<40 ; l++)
			if (start[l] == '\n' || !start[l])
				break;
		x = (320 - l*8)/2; //johnfitz -- stretched overlays
		for (j=0 ; j<l ; j++, x+=8)
			Draw_Character (x, y, start[j]);

		y += 8;

		while (*start && *start != '\n')
			start++;

		if (!*start)
			break;
		start++;		// skip the \n
	} while (1);
}

/*
==================
SCR_ModalMessage

Displays a text string in the center of the screen and waits for a Y or N
keypress.
==================
*/
int SCR_ModalMessage (const char *text, float timeout) //johnfitz -- timeout
{
	double time1, time2; //johnfitz -- timeout
	int lastkey, lastchar;
	qboolean vrframes = false; // QVR: a headset's frames drawn meanwhile

	if (cls.state == ca_dedicated)
		return true;

	scr_notifystring = text;

// draw a fresh screen
	scr_drawdialog = true;
	SCR_UpdateScreen ();
	scr_drawdialog = false;

	S_ClearBuffer ();		// so dma doesn't loop current sound

	time1 = Sys_DoubleTime () + timeout; //johnfitz -- timeout
	time2 = 0.0f; //johnfitz -- timeout

	Key_BeginInputGrab ();
	do
	{
		Sys_SendKeyEvents ();
		// QVR BEGIN: a headset's frames go on, showing the dialog
		if (!VR_ModalMessageFrame ()) // QVR: a headset's frames go on, showing the dialog
			Sys_Sleep (16);
		else
			vrframes = true;
		// QVR END
		Key_GetGrabbedInput (&lastkey, &lastchar);
		// QVR: Sys_Sleep (16) above, unless a headset's frame was drawn
		if (timeout) time2 = Sys_DoubleTime (); //johnfitz -- zero timeout means wait forever.
	} while (lastchar != 'y' && lastchar != 'Y' &&
		 lastchar != 'n' && lastchar != 'N' &&
		 lastkey != K_ESCAPE &&
		 lastkey != K_ABUTTON &&
		 lastkey != K_BBUTTON &&
		 lastkey != K_MOUSE2 &&
		 lastkey != K_MOUSE4 &&
		 time2 <= time1);
	Key_EndInputGrab ();
	if (vrframes) // QVR: the host frame goes on as a frame of its own, not the dialog's last (VR_ModalMessageFrame)
		host_framecount++;

//	SCR_UpdateScreen (); //johnfitz -- commented out

	//johnfitz -- timeout
	if (time2 > time1)
		return false;
	//johnfitz

	return (lastchar == 'y' || lastchar == 'Y' || lastkey == K_ABUTTON);
}


//=============================================================================

/*
==================
SCR_TileClear
johnfitz -- modified to use glwidth/glheight instead of vid.width/vid.height
	    also fixed the dimentions of right and top panels
	    also added scr_tileclear_updates
==================
*/
static void SCR_TileClear (void)
{
	//ericw -- added check for glsl gamma. TODO: remove this ugly optimization?
	if (scr_tileclear_updates >= vid.numpages && !gl_clear.value && vid_gamma.value == 1)
		return;
	scr_tileclear_updates++;

	if (r_refdef.vrect.x > 0)
	{
		// left
		Draw_TileClear (0,
						0,
						r_refdef.vrect.x,
						glheight - sb_lines);
		// right
		Draw_TileClear (r_refdef.vrect.x + r_refdef.vrect.width,
						0,
						glwidth - r_refdef.vrect.x - r_refdef.vrect.width,
						glheight - sb_lines);
	}

	if (r_refdef.vrect.y > 0)
	{
		// top
		Draw_TileClear (r_refdef.vrect.x,
						0,
						r_refdef.vrect.width,
						r_refdef.vrect.y);
		// bottom
		Draw_TileClear (r_refdef.vrect.x,
						r_refdef.vrect.y + r_refdef.vrect.height,
						r_refdef.vrect.width,
						glheight - r_refdef.vrect.y - r_refdef.vrect.height - sb_lines);
	}
}

#include "vr/iw/gl_screen_drawsbar.c" // QVR: the HUD drawn apart from the headset and per seat (SCR_DrawSbar) (moved out as it was)
/*
==================
SCR_UpdateScreen

This is called every frame, and can also be called explicitly to flush
text to the screen.

WARNING: be very careful calling this from elsewhere, because the refresh
needs almost the entire 256k of stack space!
==================
*/
int SCR_InPlay (void) { return cls.signon == SIGNONS; } // QVR (geomodquest2): the map up, not loading (vr/vr_normalmaps.cpp)

static void SCR_DrawFrame (void) // QVR: was SCR_UpdateScreen's (below)
{
	seathud_t *hud = SCR_SeatHud (); // QVR: splitscreen: the seat's HUD, passed to its draws
	qboolean split; // QVR: splitscreen: the seats in tiles (SCR_DrawSeats), each its view and HUD
	vid.numpages = (gl_triplebuffer.value) ? 3 : 2;

	if (scr_disabled_for_loading)
	{
		if (realtime - scr_disabled_time > 60)
		{
			scr_disabled_for_loading = false;
			Con_Printf ("load failed.\n");
		}
		else
			return;
	}

	if (!scr_initialized || !con_initialized)
		return;				// not initialized yet
	// QVR BEGIN: a print's redraw (Con_PresentLine) out of a frame that is being drawn: no frame ends inside a pass
	if (R_OpenPass (NULL))
		return;
	// QVR END
	if (VR_GateTransitionFrame ()) // QVR: the load behind the hub's portal: the window and the headset keep what covers it (vr/vr_gatetransition.cpp)
		return;

	// QVR BEGIN: the load's work on the job threads committed before anything is drawn (vr/vr_normalmaps.cpp)
	VR_ProfileBegin ("load jobs join"); // QVR (geomodquest2)
	VR_LoadJobsJoinFrame (); // QVR: the load's work on the job threads committed before anything is drawn (vr/vr_normalmaps.cpp; in play, only what is done: geomodquest2)
	VR_ProfileEnd ();
	if (cls.signon != SIGNONS && VR_LoadPanelOwnsWindow ()) // QVR: flat, the map load's panel up: its frames alone until the signon (vr/vr_shaderload.cpp)
		return;
	if (VR_PipelinesPending ()) // QVR: the start's pipelines are being made: the loading panel instead (vr/vr_shaderload.cpp)
	{
		VR_ShadersLoadingFrame ();
		return;
	}

	if (VR_SkipScreen ()) // QVR: a test run's unpaced frames, not drawn (vr_mock_fast 2): the view set up alone
	{
		// The console forced down as SCR_SetUpToDrawConsole decides it (not called here): else it keeps the last drawn
		// frame's value, and a run that drew no frame in a map (a take replayed first after start-up) set up no view.
		if (!scr_drawloading)
			con_forcedup = !cl.worldmodel || cls.signon != SIGNONS;
		VR_HeadlessView ();
		return;
	}

	// QVR END

	// QVR BEGIN: use the new window dimensions when laying out the tiles
	VID_BeginRendering (&glx, &gly, &glwidth, &glheight);
	scr_window.width = glwidth; // QVR: splitscreen: the tiles' window (a seat's pass shrinks glwidth to its tile)
	scr_window.height = glheight;
	split = SCR_SeatsDrawn () > 1; // QVR
	// QVR END

	//
	// determine size of refresh window
	//
	if (vid.recalc_refdef)
		SCR_CalcRefdef ();
	r_refdef.scale = VR_FlatViewDivisor (); // QVR (flatscale): 1 / vr_flat_render_scale (vr/vr_upscale.cpp)

//
// do 3D refresh drawing, and then update the screen
//
	SCR_SetUpToDrawConsole ();

	V_UpdateBlend (); //johnfitz -- V_UpdatePalette cleaned up and renamed

	// QVR BEGIN: the views drawn: splitscreen's seats, or the headset's eyes and mirror; frame generation's HUD-less copy
	VR_WaterUiMaskFrame (split ? SCR_SeatsDrawn () : 1); // QVR: flat under water: the 2D layers keep their coverage, so the post-process's warp leaves them alone (splitscreen: each tile warped by its seat's view)
	VR_ProfileBeginGPU ("3D"); // QVR: profile
	if (!split) // QVR (sightmixed): the one seat's iron sights in its colour: the headset's eyes the headset seat's, not the
		VR_SightsApply (); // desk seat's left by its pass (SCR_DrawDeskSeat), nor the last tile's after a seat left
	if (!split)
		VR_GatePictureBefore (); // QVR: the world's entities, for the hub gate's picture (vr/vr_gatepicture.cpp)
	if (split) // QVR: splitscreen: each seat's view and HUD in its tile (flatscreen play)
		SCR_DrawSeats ();
	else
	{
		const int eyes = VR_RenderView ();
		// A headset may skip its layers. The window still belongs to the desk player.
		if (CL_SeatDesk () > 0)
			SCR_DrawDeskSeat ();
		else if (!eyes && VR_NoWindow ())
		{
			// A paused headset needs no desktop image. Keep the view and hand poses
			// current without compiling flat world pipelines for an invisible window.
			if (!con_forcedup)
				V_SetupView ();
		}
		else if (!eyes)
		{
			VR_WindowViewBegin ();
			VR_FlatRenderView (CL_SeatIndex (), 1);
			VR_WindowViewEnd ();
			VR_FlatFeetSeatDrawn (0);
		}
	}
	if (!split) // QVR: splitscreen: the one seat's drawn view, the whole window (SCR_DrawSeats records each tile's)
	{
		seatview_t *sv = V_SeatView ();
		SCR_SeatWindow (&sv->drawnrect);
		VectorCopy (r_refdef.vieworg, sv->drawnorg);
		sv->drawnframes++;
	}
	VR_GatePictureAfter (); // QVR: the hub gate's picture taken, read, shown (vr/vr_gatepicture.cpp)
	VR_ProfileEnd (); // QVR
	if (!split)
		VR_FrameGenHudless (); // QVR: DLSS Frame Generation's test frame (its HUD-less copy: VR_FrameGenView, R_RenderView) (vr/vr_dlssfg.cpp)
	// QVR END

	VR_GPUMarkerBegin ("2D"); // QVR
	VR_ProfileBeginGPU ("2D"); // QVR: profile

	VR_Begin2D (); // QVR: to a canvas shown in the headset
	Draw_Set2D ();
	// QVR BEGIN: flat under water: the 2D layer's coverage kept, so the post-process's warp leaves it alone
	VR_WaterUiMaskBegin (!split); // (splitscreen: each seat's tile was cleared in its pass, its HUD there)
	// QVR END

	//FIXME: only call this when needed
	// QVR BEGIN: splitscreen: the tiles are the seats'
	if (!split) // QVR: (the tiles are the seats')
		SCR_TileClear ();
	if (split) // QVR: splitview: the lines between the tiles (vr/vr_seatview.cpp), under the shared 2D
		VR_SeatSeparators ();
	// QVR END

	if (scr_drawdialog) //new game confirm
	{
		if (con_forcedup)
			Draw_ConsoleBackground ();
		else
			SCR_DrawSbar (); // QVR
		Draw_FadeScreen (1.f);
		SCR_DrawNotifyString ();
	}
	else if (scr_drawloading || VR_LoadingPlaque ()) //loading (QVR: or a level change waiting for the headset's notice, no world drawn)
	{
		qboolean waited = !scr_drawloading; // QVR
		scr_drawloading = true; // QVR: (SCR_DrawLoading draws only then)
		SCR_DrawLoading ();
		if (waited) // QVR
			scr_drawloading = false;
		SCR_DrawSbar (); // QVR
		M_Draw ();
	}
	else if (!split && cl.intermission == 1 && key_dest == key_game) //end of level (QVR: a seat's in its tile with splitscreen)
	{
		Draw_PushCanvasColor (1.f, 1.f, 1.f, VR_GateTransitionOverlay ()); // QVR: with the view as a level's change covers it (vr/vr_gatetransition.cpp)
		Sbar_IntermissionOverlay ();
		Draw_PopCanvasColor (); // QVR
		SCR_DrawDemoControls ();
	}
	else if (!split && cl.intermission == 2 && key_dest == key_game) //end of episode // QVR: splitscreen: no seat's intermission screen over the tiles (was cl.intermission == 2 && ...)
	{
		Draw_PushCanvasColor (1.f, 1.f, 1.f, VR_GateTransitionOverlay ()); // QVR: as above
		Sbar_FinaleOverlay ();
		SCR_CheckDrawCenterString (hud); // QVR: splitscreen: the seat's HUD
		Draw_PopCanvasColor (); // QVR
		SCR_DrawDemoControls ();
	}
	else
	{
		// QVR BEGIN: splitscreen: each seat's in its tile (SCR_DrawSeatHud)
		if (!split) // QVR: (splitscreen: each seat's in its tile, SCR_DrawSeatHud)
		{
			VR_FlatHitDraw (); // QVR: flatscreen play's marks of where hits came from (vr_flathit.cpp)
			VR_CoopMarkersDraw (); // QVR: the other players' markers (vr/vr_coopmarkers.cpp; not in a headset)
			VR_FallenCamDraw (); // QVR: a co-op arena's fallen player: whose view it is, the keys (vr/vr_fallencam.cpp)
			VR_PermanentLabelsDraw (); // QVR: the toolgun's permanent entities' labels (vr/vr_permanent.cpp)
			SCR_DrawCrosshair (); //johnfitz
		}
		// QVR END
		SCR_DrawNet ();
		SCR_DrawTurtle ();
		SCR_DrawPause ();
		// QVR BEGIN: splitscreen: each seat's centre print and HUD in its tile (SCR_DrawSeatHud)
		if (!split) // QVR
		{
			SCR_CheckDrawCenterString (hud);
			SCR_DrawSbar (); // QVR
		}
		// QVR END
		SCR_DrawDevStats (); //johnfitz
		SCR_DrawClock (); //johnfitz
		SCR_DrawDemoControls ();
		SCR_DrawSpeed ();
		SCR_DrawEdictInfo ();
		SCR_DrawConsole ();
		M_Draw ();
		SCR_DrawFPS (); //johnfitz
		SCR_DrawNetHud (); // QVR
		SCR_DrawSaving ();
		// QVR BEGIN: the relighting's progress, the take light, a voice note's REC, the Texture Studio's skin view
		SCR_DrawRelight (); // QVR
		SCR_DrawTakes (); // QVR
		SCR_DrawVoiceNote (); // QVR (flatvoice): a voice note's REC and "Voice note saved" (vr/vr_voicenotes.cpp)
		VR_HumStudioDraw2D (); // QVR: the Texture Studio's skin view while it paints (vr/vr_humstudio.cpp)
		// QVR END
	}

	Draw_ResetClipping (); // QVR: (and flushed) a clip rectangle left on (a mod's QC without drawresetcliparea) would cut the canvas's draw into the window and the next frame's clears
	VR_End2D (SCR_DrawWindowHud); // QVR
	// QVR BEGIN: (the usual blend back)
	VR_WaterUiMaskEnd ();
	Draw_EndWindow (); // QVR: Vulkan: before the post-process
	// QVR END
	VR_ProfileEnd (); // QVR

	VR_GPUMarkerEnd (); // QVR

	VR_ProfileBegin ("swap"); // QVR: profile
	VID_EndRendering ();
	VR_ProfileEnd (); // QVR
}

// QVR BEGIN: a print's redraw (Con_PresentLine) out of a frame that is being drawn would draw a second one into its open
// passes and end it: the line shows in the next frame
static qboolean scr_updating; // seat-shared: the window's

void SCR_AbortUpdate (void) { scr_updating = false; } // an error's longjmp left the frame (Host_UnwindGame)

void SCR_UpdateScreen (void)
{
	if (scr_updating)
		return;
	scr_updating = true;
	SCR_DrawFrame ();
	scr_updating = false;
}
// QVR END

