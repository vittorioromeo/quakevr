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
// gl_vidsdl.c -- SDL GL vid component

// QVR BEGIN: includes (includes rounds: explicit lists, quakedef.h split)
#include "q_version.h"
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "platform.h"
#include "console.h"
#include "wad.h"
#include "vid.h"
#include "screen.h"
#include "view.h"
#include "sbar.h"
#include "q_sound.h"
#include "client.h"
#include "gl_texmgr.h"
#include "keys.h"
#include "input.h"
#include "cdaudio.h"
#include "vr/vr_profile.h"
#include "glquake.h"
#include "host.h"
#include "filelist.h"
// QVR END
#include "cfgfile.h"
#include "bgmusic.h"
#include "resource.h"
// QVR BEGIN: includes (the VR modules' C API, Tracy)
#include "vr/vr_tracy.h"
#include "vr/vr_api_host.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_api_client.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
#include "vr/vr_eyecheck.h"
#include "vk/qvk.h"
#include "vk/vk_selftest.h"
// QVR END
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#else
#include "SDL.h"
#endif
// QVR: the core asks for the device's version itself (vk/vk_device.c)
#define MAXWIDTH		10000
#define MAXHEIGHT		10000 // QVR: (no window flags of its own: VID_SetMode)

#define DEFAULT_REFRESHRATE	60

// (their names are older than Vulkan) QVR: the device's API, its name and its driver
const char *gl_vendor;
const char *gl_renderer;
const char *gl_version; // QVR: (one text; no list of extensions)

vmode_t	modelist[MAX_MODE_LIST];
int		nummodes;

static qboolean	vid_initialized = false;
static uint64_t	vid_framebegun; // QVR: seat-shared: the window's; the core's frame that VID_BeginRendering began in (VID_FrameBegun)
static unsigned	vid_framesdrawn; // QVR: seat-shared: the window's; QVR: frames VID_EndRendering drew (VID_LoadingLastFrame: the loading panel's backdrop)
static qboolean	vid_lastpresented; // QVR: seat-shared: the window's; QVR: the last of them presented (else left out: VR_SkipSwap)

static SDL_Window	*draw_context; // QVR: (its GL context is gone)
static qboolean		vid_corestarted; // QVR: qvk_init has run
static SDL_Cursor		*cursor_arrow;
static SDL_Cursor		*cursor_hand;
static SDL_Cursor		*cursor_ibeam;
static SDL_Cursor		*cursor_move; // QVR: the flat screen's VR menu panel's corners

static qboolean	vid_locked = false; //johnfitz
static qboolean vid_changed = false;
// QVR BEGIN: -window (-w) on the command line: a normal window with its title bar and borders, to drag and resize, whatever
// vid_borderless says (kept as it is: the next launch without -window is borderless again if it was)
static qboolean vid_cmdline_window = false;
// QVR: -windowpos <x> <y> on the command line: a window (not fullscreen) placed with its inside's top-left there, in
// desktop pixels (the title bar above it), instead of centred; several games side by side (Misc/quakevr/mp/mp_local.ps1)
static qboolean vid_cmdline_haspos = false;
static int vid_cmdline_x = 0, vid_cmdline_y = 0;
extern cvar_t vid_borderless; // (below)
static qboolean VID_Borderless (void)
{
	return vid_borderless.value && !vid_cmdline_window;
}
// QVR END

void VID_Menu_Init (void); //johnfitz

static void ClearAllStates (void); // QVR: (GL_Init, GL_SetupState: VID_StartRenderer)

viddef_t	vid;				// global video state
modestate_t	modestate = MS_UNINIT;
qboolean	scr_skipupdate;

float gl_max_anisotropy = 16.f; // QVR: every device that runs this has it

//====================================

//johnfitz -- new cvars
cvar_t		vid_fullscreen = {"vid_fullscreen", "0", CVAR_ARCHIVE};	// QuakeSpasm, was "1"
cvar_t		vid_width = {"vid_width", "800", CVAR_ARCHIVE};		// QuakeSpasm, was 640
cvar_t		vid_height = {"vid_height", "600", CVAR_ARCHIVE};	// QuakeSpasm, was 480
cvar_t		vid_refreshrate = {"vid_refreshrate", "60", CVAR_ARCHIVE};
cvar_t		vid_vsync = {"vid_vsync", "0", CVAR_ARCHIVE};
cvar_t		vid_fsaa = {"vid_fsaa", "0", CVAR_ARCHIVE}; // QuakeSpasm
cvar_t		vid_fsaamode = {"vid_fsaamode", "0", CVAR_ARCHIVE};
cvar_t		vid_desktopfullscreen = {"vid_desktopfullscreen", "0", CVAR_ARCHIVE}; // QuakeSpasm
cvar_t		vid_borderless = {"vid_borderless", "0", CVAR_ARCHIVE}; // QuakeSpasm
static cvar_t	vid_alwaysontop = {"vid_alwaysontop", "0", CVAR_ARCHIVE}; // QVR: the window above the taskbar while focused
//johnfitz
cvar_t		vid_saveresize = {"vid_saveresize", "0", CVAR_ARCHIVE};

cvar_t		vid_gamma = {"gamma", "1", CVAR_ARCHIVE}; //johnfitz -- moved here from view.c
cvar_t		vid_contrast = {"contrast", "1", CVAR_ARCHIVE}; //QuakeSpasm, MarkV

void TexMgr_Anisotropy_f (cvar_t *var); // QVR: Vulkan
void SCR_PixelAspect_f (cvar_t *cvar);

void VID_RecalcInterfaceSize (void);

extern cvar_t gl_texture_anisotropy;
extern cvar_t gl_texturemode; // QVR: Vulkan
extern cvar_t gl_lodbias;
extern cvar_t r_softemu_metric;
extern cvar_t r_particles;
extern cvar_t r_dynamic;
extern cvar_t host_maxfps;
extern cvar_t scr_showfps;
extern cvar_t scr_pixelaspect;

//==========================================================================
//
//  Mouse cursors
//
//==========================================================================

static void VID_InitMouseCursors (void)
{
	cursor_arrow = SDL_CreateSystemCursor (SDL_SYSTEM_CURSOR_ARROW);
	cursor_hand = SDL_CreateSystemCursor (SDL_SYSTEM_CURSOR_HAND);
	cursor_ibeam = SDL_CreateSystemCursor (SDL_SYSTEM_CURSOR_IBEAM);
	cursor_move = SDL_CreateSystemCursor (SDL_SYSTEM_CURSOR_SIZEALL); // QVR
}

static void VID_FreeMouseCursors (void)
{
	SDL_FreeCursor (cursor_arrow);
	SDL_FreeCursor (cursor_hand);
	SDL_FreeCursor (cursor_ibeam);
	SDL_FreeCursor (cursor_move); // QVR
	cursor_arrow = NULL;
	cursor_hand = NULL;
	cursor_ibeam = NULL;
	cursor_move = NULL; // QVR
}

void VID_SetMouseCursor (mousecursor_t cursor)
{
	switch (cursor)
	{
	case MOUSECURSOR_DEFAULT:
		SDL_SetCursor (cursor_arrow);
		return;

	case MOUSECURSOR_HAND:
		SDL_SetCursor (cursor_hand);
		return;

	case MOUSECURSOR_IBEAM:
		SDL_SetCursor (cursor_ibeam);
		return;

	// QVR BEGIN: the move cursor (a VR menu's drag)
	case MOUSECURSOR_MOVE: // QVR
		SDL_SetCursor (cursor_move);
		return;

	// QVR END
	default:
		return;
	}
}

//==========================================================================
//
//  HARDWARE GAMMA -- johnfitz
//
//==========================================================================

#define MIN_GAMMA		0.1f
// QVR: vid_fsaa supplies the sample count directly. Host_Init handles -fsaa.

/*
================
VID_Gamma_f -- called when gamma changes
================
*/
static void VID_Gamma_f (cvar_t *var)
{
	if (var->value < MIN_GAMMA)
	{
		Con_SafePrintf ("%s %g is too low, clamping to %g\n", var->name, var->value, MIN_GAMMA);
		Cvar_SetValueQuick (var, MIN_GAMMA);
	}
}

/*
================
VID_Gamma_Init -- call on init
================
*/
static void VID_Gamma_Init (void)
{
	Cvar_RegisterVariable (&vid_gamma);
	Cvar_SetCallback (&vid_gamma, VID_Gamma_f);
	Cvar_RegisterVariable (&vid_contrast);
}

/*
======================
VID_GetCurrentWidth
======================
*/
static int VID_GetCurrentWidth (void)
{
	int w = 0, h = 0;
	SDL_GetWindowSize(draw_context, &w, &h);
	return w;
}

/*
=======================
VID_GetCurrentHeight
=======================
*/
static int VID_GetCurrentHeight (void)
{
	int w = 0, h = 0;
	SDL_GetWindowSize(draw_context, &w, &h);
	return h;
}

/*
====================
VID_GetCurrentRefreshRate
====================
*/
static int VID_GetCurrentRefreshRate (void)
{
	SDL_DisplayMode mode;
	int current_display;

	current_display = SDL_GetWindowDisplayIndex(draw_context);

	if (0 != SDL_GetCurrentDisplayMode(current_display, &mode))
		return DEFAULT_REFRESHRATE;

	return mode.refresh_rate;
}


/*
====================
VID_GetCurrentBPP
====================
*/
static int VID_GetCurrentBPP (void)
{
	const Uint32 pixelFormat = SDL_GetWindowPixelFormat(draw_context);
	return SDL_BITSPERPIXEL(pixelFormat);
}

/*
====================
VID_GetFullscreen
 
returns true if we are in regular fullscreen or "desktop fullscren"
====================
*/
static qboolean VID_GetFullscreen (void)
{
	return (SDL_GetWindowFlags(draw_context) & SDL_WINDOW_FULLSCREEN) != 0;
}

/*
====================
VID_GetDesktopFullscreen
 
returns true if we are specifically in "desktop fullscreen" mode
====================
*/
static qboolean VID_GetDesktopFullscreen (void)
{
	return (SDL_GetWindowFlags(draw_context) & SDL_WINDOW_FULLSCREEN_DESKTOP) == SDL_WINDOW_FULLSCREEN_DESKTOP;
}

/*
====================
VID_GetWindow

used by pl_win.c
====================
*/
void *VID_GetWindow (void)
{
	return draw_context;
}

/*
====================
VID_SetWindowTitle
====================
*/
void VID_SetWindowTitle (const char *title)
{
	SDL_SetWindowTitle (draw_context, title);
}

/*
====================
VID_HasMouseOrInputFocus
====================
*/
qboolean VID_HasMouseOrInputFocus (void)
{
	return (SDL_GetWindowFlags(draw_context) & (SDL_WINDOW_MOUSE_FOCUS | SDL_WINDOW_INPUT_FOCUS)) != 0;
}

// QVR BEGIN: the keyboard's focus alone (the menus' "not focused" warning: the mouse over the window is not the focus)
qboolean VID_HasInputFocus (void)
{
	return draw_context && (SDL_GetWindowFlags(draw_context) & SDL_WINDOW_INPUT_FOCUS) != 0;
}

// Keep a windowed capture above the taskbar only while the game has keyboard focus.
void VID_UpdateAlwaysOnTop (void)
{
#if SDL_VERSION_ATLEAST(2, 0, 16)
	if (draw_context)
		SDL_SetWindowAlwaysOnTop (draw_context,
			vid_alwaysontop.value && VID_HasInputFocus () && !VID_GetFullscreen () ? SDL_TRUE : SDL_FALSE);
#endif
}

static void VID_AlwaysOnTop_f (cvar_t *var)
{
	VID_UpdateAlwaysOnTop ();
}
// QVR END

/*
====================
VID_IsMinimized
====================
*/
qboolean VID_IsMinimized (void)
{
	return !(SDL_GetWindowFlags(draw_context) & SDL_WINDOW_SHOWN);
}

/*
================
VID_SDL2_GetDisplayMode

Returns a pointer to a statically allocated SDL_DisplayMode structure
if there is one with the requested params on the default display.
Otherwise returns NULL.

This is passed to SDL_SetWindowDisplayMode to specify a pixel format
with the requested bpp. If we didn't care about bpp we could just pass NULL.
================
*/
static SDL_DisplayMode *VID_SDL2_GetDisplayMode(int width, int height, int refreshrate)
{
	static SDL_DisplayMode mode;
	const int sdlmodes = SDL_GetNumDisplayModes(0);
	int i;

	for (i = 0; i < sdlmodes; i++)
	{
		if (SDL_GetDisplayMode(0, i, &mode) != 0)
			continue;

		if (mode.w == width && mode.h == height
			&& SDL_BITSPERPIXEL(mode.format) >= 24
			&& mode.refresh_rate == refreshrate)
		{
			return &mode;
		}
	}
	return NULL;
}

/*
================
VID_ValidMode
================
*/
static qboolean VID_ValidMode (int width, int height, int refreshrate, qboolean fullscreen)
{
// ignore width / height if vid_desktopfullscreen is enabled
	if (fullscreen && vid_desktopfullscreen.value)
		return true;

	if (width < 320)
		return false;

	if (height < 200)
		return false;

	if (fullscreen && VID_SDL2_GetDisplayMode(width, height, refreshrate) == NULL)
		return false;

	return true;
}

// QVR BEGIN: the Vulkan core (vk/qvk.h)
static int VID_PresentInterval (void);

// Vulkan's surfaces want a window made for them. Where SDL's video driver has none (its dummy one) or nobody asks (-novkwindow): a plain one.
static SDL_Window *VID_CreateWindow (const char *title, int x, int y, int width, int height, Uint32 flags)
{
	SDL_Window *window = COM_CheckParm ("-novkwindow") ? NULL : SDL_CreateWindow (title, x, y, width, height, flags | SDL_WINDOW_VULKAN);
	return window ? window : SDL_CreateWindow (title, x, y, width, height, flags);
}

static void VID_StartCore (void)
{
	const qvk_init_desc desc = {
		.window = SDL_GetWindowFlags (draw_context) & SDL_WINDOW_VULKAN ? draw_context : NULL,
		.vr = !COM_CheckParm ("-flatscreenmode"),
		.validate = COM_CheckParm ("-vkdebug") != 0 || VR_DiagnosticsOn (),
		.diagnostic = VR_DiagnosticsOn () ? VR_DiagnosticsVulkan : NULL,
		.mobile = COM_CheckParm ("-vkmobile") != 0,
		.plain = VR_GPUSafeOff (VR_GPU_SAFE_EXTRAS),
		.fresh = VR_GPUSafeOff (VR_GPU_SAFE_PIPELINES),
	};
	if (!qvk_init (&desc))
		Sys_Error ("Vulkan could not be started");
	vid_corestarted = true;
}

static void VID_TellCore (void) // the window's size or vsync changed
{
	const qboolean none = VR_NoWindow (); // (nobody sees its image, and all of it would be backed: a token of one, as R_SizeWindowTargets')
	const qvk_window_mode mode = {.width = none ? 16 : vid.width, .height = none ? 16 : vid.height, .vsync = VID_PresentInterval (), .output = VR_FlatHdrOutput ()};
	if (vid_corestarted)
		qvk_window_set (&mode);
}

static qboolean VID_ShowPicture (void) // the window's image, as it is now, to the screen
{
	VID_TellCore (); // (VR may have started or stopped: VID_PresentInterval)
	return qvk_present ();
}

void VID_EndCoreFrame (void)
{
	if (!qvk_frame_end ())
		Sys_Error ("The graphics device was lost");
}
// QVR END

/*
================
VID_SetMode
================
*/
static qboolean VID_SetMode (int width, int height, int refreshrate, qboolean fullscreen)
{
	int		temp;
	Uint32	flags;
	char		caption[64]; // QVR: was char caption[50] (Quake VR's longer title)
	int		previous_display;

	// so Con_Printfs don't mess us up by forcing vid and snd updates
	temp = scr_disabled_for_loading;
	scr_disabled_for_loading = true;

	CDAudio_Pause ();
	BGM_PauseFor (BGM_PAUSE_VIDEO); // QVR: video-mode pause bit (bgmusic.h)

	q_snprintf(caption, sizeof(caption), WINDOW_TITLE_STRING); // QVR: (no GL attributes)

	/* Create the window if needed, hidden */
	if (!draw_context)
	{
		flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE; // QVR: no SDL_WINDOW_OPENGL: Vulkan's (VID_CreateWindow)

		if (VID_Borderless ()) // QVR: was vid_borderless.value (-window wins: VID_Borderless)
			flags |= SDL_WINDOW_BORDERLESS;

		draw_context = VID_CreateWindow (caption, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height, flags); // QVR
		if (!draw_context)
			Sys_Error ("Couldn't create window");

		SDL_SetWindowMinimumSize (draw_context, 320, 240);

		previous_display = -1;
	}
	else
	{
		previous_display = SDL_GetWindowDisplayIndex(draw_context);
	}

	/* Ensure the window is not fullscreen */
	if (VID_GetFullscreen ())
	{
		if (SDL_SetWindowFullscreen (draw_context, 0) != 0)
			Sys_Error("Couldn't set fullscreen state mode");
	}

	/* Set window size and display mode */
	SDL_SetWindowSize (draw_context, width, height);
	if (previous_display >= 0)
		SDL_SetWindowPosition (draw_context, SDL_WINDOWPOS_CENTERED_DISPLAY(previous_display), SDL_WINDOWPOS_CENTERED_DISPLAY(previous_display));
	else
		SDL_SetWindowPosition(draw_context, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
	SDL_SetWindowDisplayMode (draw_context, VID_SDL2_GetDisplayMode(width, height, refreshrate));
	SDL_SetWindowBordered (draw_context, VID_Borderless () ? SDL_FALSE : SDL_TRUE);
	if (vid_cmdline_haspos && !fullscreen) // QVR: -windowpos
		SDL_SetWindowPosition (draw_context, vid_cmdline_x, vid_cmdline_y);

	/* Make window fullscreen if needed, and show the window */

	if (fullscreen) {
		const Uint32 flag = vid_desktopfullscreen.value ?
				SDL_WINDOW_FULLSCREEN_DESKTOP : SDL_WINDOW_FULLSCREEN;
		if (SDL_SetWindowFullscreen (draw_context, flag) != 0)
			Sys_Error ("Couldn't set fullscreen state mode");
	}

	// QVR BEGIN: automated test runs can stay hidden (never shown)
	if (getenv ("QVR_TEST_HIDDEN") || COM_PrepareRun () || VR_HideMirror ()) // QVR: automated test runs can stay hidden (never shown on the desktop); the installer's preparation run too (vr_prepare.cpp); a standalone headset's (-hidemirror: the Steam Frame, its GL context without a desktop window; vr_main.cpp, windowUnfocused)
	{
	}
	else if (getenv ("QVR_TEST_BACKGROUND")) // QVR: automated test runs open without taking the focus
	{
		SDL_SetHint (SDL_HINT_WINDOW_NO_ACTIVATION_WHEN_SHOWN, "1");
		SDL_ShowWindow (draw_context);
	}
	else
	{
		SDL_ShowWindow (draw_context);
		SDL_RaiseWindow (draw_context);
	}
	VID_UpdateAlwaysOnTop ();
	// QVR END

	// QVR BEGIN: the device, once
	if (!vid_corestarted)
	{
		VID_StartCore ();
	}
	// QVR END

	vid.width = VID_GetCurrentWidth();
	vid.height = VID_GetCurrentHeight();
	VID_TellCore (); // QVR
	// QVR: was vid.maxscale = q_max (4, vid.height / 240); (flatscale: vr_flat_render_scale replaced r_scale)
	vid.refreshrate = VID_GetCurrentRefreshRate();
	vid.conwidth = vid.width & 0xFFFFFFF8;
	vid.conheight = vid.conwidth * vid.height / vid.width;
	vid.numpages = 2;

	VID_RecalcInterfaceSize (); // QVR: (no depth bits of the window's to read)

	modestate = VID_GetFullscreen() ? MS_FULLSCREEN : MS_WINDOWED;

	CDAudio_Resume ();
	BGM_ResumeFor (BGM_PAUSE_VIDEO); // QVR: video-mode pause bit (bgmusic.h)
	scr_disabled_for_loading = temp;

// fix the leftover Alt from any Alt-Tab or the like that switched us away
	ClearAllStates ();

	Con_SafePrintf ("Video mode: %d x %d %dbit %dHz\n", // QVR: (no depth buffer of the window's to name)
				VID_GetCurrentWidth(),
				VID_GetCurrentHeight(),
				VID_GetCurrentBPP(), // QVR: (no depth or stencil: the window has none)
				VID_GetCurrentRefreshRate());

	vid.recalc_refdef = 1;

// no pending changes
	vid_changed = false;

	return true;
}

/*
=================
VID_ApplyVSync
=================
*/
// QVR: 0 never waits for the display, 1 and more do, below 0 only a frame that is in time does (vk/vk_window.c: the next present)
static void VID_ApplyVSync (void)
{
	VID_TellCore (); // QVR
}

/*
=================
VID_VSync_f

Called when vid_vsync changes
=================
*/
static void VID_VSync_f (cvar_t *cvar)
{
	VID_ApplyVSync ();
}

/*
=================
VID_FSAA_f

Called when vid_fsaa changes
=================
*/
static void VID_FSAA_f (cvar_t *cvar)
{
	if (!host_initialized)
		return;
	R_SizeWindowTargets (); // QVR
	gl_lodbias.callback (&gl_lodbias);
}

/*
=================
VID_FSAAMode_f

Called when vid_fsaamode changes
=================
*/
static void VID_FSAAMode_f (cvar_t *cvar)
{
	if (!host_initialized)
		return; // QVR: (the scene's passes read the cvar: qvk_pass.shading)
	gl_lodbias.callback (&gl_lodbias);
}

/*
===================
VID_Changed_f -- kristian -- notify us that a value has changed that requires a vid_restart
===================
*/
void VID_Changed_f (cvar_t *var)
{
	if (vid_initialized && !vid_locked && key_dest != key_menu)
		Con_SafePrintf ("%s %s will be applied after a vid_restart\n", var->name, var->string);
	vid_changed = true;
}

void VID_RecalcConsoleSize (void)
{
	// QVR BEGIN: in the headset the console fills the menus' central zone
	float zx, zy, zw, zh;
	// QVR: in the headset the console fills the menus' central zone: its width counts, the font size (scr_conscale) as in the zone
	qboolean inzone = VR_ConsoleZone (&zx, &zy, &zw, &zh);
	float basew = inzone ? zw : vid.guiwidth;
	vid.conwidth = (scr_conwidth.value > 0) ? (int)scr_conwidth.value : (scr_conscale.value > 0) ? (int)(basew/scr_conscale.value) : (int)basew;
	vid.conwidth = CLAMP (320, vid.conwidth, (int)q_max (basew, 320.f));
	// QVR END
	vid.conwidth &= 0xFFFFFFF8;
	vid.conheight = inzone ? (int)(vid.conwidth * zh / zw) : vid.conwidth * vid.guiheight / vid.guiwidth; // QVR: in the headset, the console's height from the menus' central zone (above)
}

void VID_RecalcInterfaceSize (void)
{
	vid.guipixelaspect = 1.f;
	if (scr_pixelaspect.string && *scr_pixelaspect.string)
	{
		float num, denom;
		if (sscanf (scr_pixelaspect.string, "%f:%f", &num, &denom) == 2)
		{
			if (num && denom)
				vid.guipixelaspect = CLAMP (0.5f, num / denom, 2.f);
		}
		else if (scr_pixelaspect.value)
			vid.guipixelaspect = CLAMP (0.5f, scr_pixelaspect.value, 2.f);
	}
	vid.guiwidth = vid.width / q_max (vid.guipixelaspect, 1.f);
	vid.guiheight = vid.height * q_min (vid.guipixelaspect, 1.f);
	if (vid.width && vid.height)
		VID_RecalcConsoleSize ();
}

/*
===================
VID_Restart -- johnfitz -- change video modes on the fly
===================
*/
static void VID_Restart (void)
{
	int width, height, refreshrate;
	qboolean fullscreen;

	if (vid_locked || !vid_changed)
		return;

	width = (int)vid_width.value;
	height = (int)vid_height.value;
	refreshrate = (int)vid_refreshrate.value;
	fullscreen = vid_fullscreen.value ? true : false;

//
// validate new mode
//
	if (!VID_ValidMode (width, height, refreshrate, fullscreen))
	{
		Con_Printf ("%dx%d %dHz %s is not a valid mode\n",
				width, height, refreshrate, fullscreen? "fullscreen" : "windowed");
		return;
	}

	// QVR: the window's targets are sized after the mode is set

//
// set new mode
//
	VID_SetMode (width, height, refreshrate, fullscreen);

	//conwidth and conheight need to be recalculated
	VID_RecalcInterfaceSize ();

	R_SizeWindowTargets (); // QVR
//
// keep cvars in line with actual mode
//
	VID_SyncCvars();
//
// update mouse grab
//
	if (key_dest == key_console)
		IN_DeactivateForConsole();
	else if (key_dest == key_menu)
		IN_DeactivateForMenu();
}

/*
================
VID_Test -- johnfitz -- like vid_restart, but asks for confirmation after switching modes
================
*/
static void VID_Test (void)
{
	int old_width, old_height, old_refreshrate, old_fullscreen;

	if (vid_locked || !vid_changed)
		return;
//
// now try the switch
//
	old_width = VID_GetCurrentWidth();
	old_height = VID_GetCurrentHeight();
	old_refreshrate = VID_GetCurrentRefreshRate();
	old_fullscreen = VID_GetFullscreen() ? true : false;

	VID_Restart ();

	//pop up confirmation dialoge
	if (!SCR_ModalMessage("Would you like to keep this\nvideo mode? (y/n)\n", 5.0f))
	{
		//revert cvars and mode
		Cvar_SetValueQuick (&vid_width, old_width);
		Cvar_SetValueQuick (&vid_height, old_height);
		Cvar_SetValueQuick (&vid_refreshrate, old_refreshrate);
		Cvar_SetQuick (&vid_fullscreen, old_fullscreen ? "1" : "0");
		VID_Restart ();
	}
}

/*
================
VID_Unlock -- johnfitz
================
*/
static void VID_Unlock (void)
{
	VID_SyncCvars();
	vid_locked = false;
}

/*
================
VID_Lock -- ericw

Subsequent changes to vid_* mode settings, and vid_restart commands, will
be ignored until the "vid_unlock" command is run.

Used when changing gamedirs so the current settings override what was saved
in the config.cfg.
================
*/
void VID_Lock (void)
{
	vid_locked = true;
}

//==============================================================================
//
//	THE RENDERER (QVR: was OPENGL STUFF)
//
//==============================================================================

// QVR BEGIN: the device's name and what it has; what was GL_Init
/*
===============
VID_Shaders_f -- QVR

vk_shaders <file> (started with -vkpack): another shader pack, taken while the game runs (pack.py's; the same programs and settings).
===============
*/
static void VID_Shaders_f (void)
{
	if (Cmd_Argc () != 2 || !vk_pipelines_reload (Cmd_Argv (1)))
		Con_Printf ("vk_shaders <file>: not taken\n");
}

/*
===============
VID_Info_f -- QVR
===============
*/
static void VID_Info_f (void)
{
	const qvk_caps *caps = qvk_device ();
	Con_Printf ("Device: %s\n", caps->name);
	Con_Printf ("Driver: %s\n", caps->driver);
	Con_Printf ("Memory: %u MB\n", (unsigned) (caps->memory >> 20));
	Con_Printf ("Has:   %s%s%s%s%s%s%s%s samples %d, images up to %d\n", caps->tiler ? " tiles," : "", caps->foveation ? " foveation," : "",
		caps->subsampled ? " subsampled images," : "", caps->multiview ? " multiview," : "", caps->dynamic_blend ? " dynamic blend," : "",
		caps->viewport_index ? " viewport index," : "", caps->hdr ? " HDR metadata," : "", caps->second_queue ? " a second queue," : "",
		caps->max_samples, caps->max_image);
}

/*
===============
VID_StartRenderer -- QVR

What the renderer needs once: after the first VID_SetMode.
===============
*/
static void VID_StartRenderer (void)
{
	const qvk_caps *caps = qvk_device ();
	const char *gpu;

	gl_vendor = "Vulkan";
	gl_renderer = caps->name;
	gl_version = caps->driver;
	VR_EyeCheckStart (gl_renderer, gl_version); // the way of drawing that gave this chip a picture (vr/vr_eyecheck.cpp)
	gpu = va ("%s | driver %s | Vulkan", caps->name, caps->driver);
	VR_SetCrashGpu (gpu); // the crash report's "GPU:" line
	VR_StepNote ("GPU: %s", gpu); // the start-up trace's (vr/vr_startlog.cpp)
	VR_LogsSystemLine (va ("GPU: %s\n", gpu)); // the run's system.txt (vr/vr_runlogs.cpp)

	R_SizeWindowTargets ();
	VR_PipelinesStart ();
	VR_GPUStep ("renderer started");
}
// QVR END

/*
=================
VID_BeginRendering -- sets values of glx, gly, glwidth, glheight -- QVR: Vulkan frame boundary
=================
*/
void VID_BeginRendering (int *x, int *y, int *width, int *height) // QVR: Vulkan frame boundary
{
	VID_TellCore (); // QVR: (VR may have started or stopped: VR_NoWindow)
	vid_framebegun = qvk_frame_number (); // QVR
	if (vid.resized)
	{
		vid.resized = false;
		vid.recalc_refdef = true;
		if (vid_saveresize.value)
		{
			qboolean was_locked = vid_locked;
			vid_locked = true; // avoid "vid_width will be applied after a vid_restart" spam
			Cvar_SetValueQuick (&vid_width, vid.width);
			Cvar_SetValueQuick (&vid_height, vid.height);
			vid_locked = was_locked;
		}
		VID_RecalcInterfaceSize ();
		R_SizeWindowTargets (); // QVR
	}
	// QVR BEGIN: release the window images while the headset owns presentation.
	if (framebufs.token != VR_WindowTargetsToken ())
		R_SizeWindowTargets ();
	if (framebufs.token)
		qvk_window_suspend ();
	// QVR END

	*x = *y = 0;
	*width = vid.width;
	*height = vid.height;

	// QVR BEGIN: Vulkan palette buffers
	VR_TracyBegin ("palette, texture settings", 0); // QVR: (profiling builds)
	VR_TracyBegin ("palette table", 0); // QVR: (profiling builds)
	RPalette_UpdateLookupTable ();
	VR_TracyEnd (); // QVR
	VR_TracyBegin ("texture settings", 0); // QVR: (profiling builds)
	// QVR END
	TexMgr_ApplySettings ();
	// QVR BEGIN
	VR_TracyEnd ();
	VR_FlatHdrFrame (); // flat-screen HDR output's choice for this frame and its float target (vr/vr_flathdr.cpp)
	VID_TellCore ();
	VR_TracyEnd ();
	// QVR END
}

// QVR BEGIN: the window's vsync interval, overridden in VR.
static int VID_PresentInterval (void)
{
	int interval = (int) vid_vsync.value;
	VR_SwapIntervalOverride (&interval);
	// QVR: old configs can request several refreshes. Vulkan selects by sign.
	return CLAMP (-1, interval, 1);
}

// QVR END
/*
=================
VID_EndRendering -- QVR: Vulkan frame boundary
=================
*/
void VID_EndRendering (void) // QVR: Vulkan frame boundary
{
	// QVR BEGIN: finish the desktop view with its own seat active
	if (!framebufs.token) // QVR: Android with VR running: no window image (VR_NoWindow, vr/vr_main.cpp)
	{
		// The headset's 2D pass restored its own seat. Finish the window with the
		// same post settings, target and blend that SCR_DrawDeskSeat used.
		const int desk = CL_SeatDesk ();
		const int was = desk > 0 ? CL_SeatSet (desk) : 0;
		R_PostProcess ();
		if (desk > 0)
			CL_SeatSet (was);
	}
	// QVR END

	if (!scr_skipupdate)
		// QVR BEGIN: the flat-screen tools' windows (the Rig Studio), last (vr/vr_imgui.cpp)
		VR_ImGuiRender (); // QVR: the flat-screen tools' windows (the Rig Studio), last (vr/vr_imgui.cpp)
	VR_FlatHdrResolve (); // QVR: flat-screen HDR output: the float target's SDR picture into the window's image (vr/vr_flathdr.cpp)
	vid_lastpresented = false; // QVR: until it is (scr_skipupdate's frame isn't)
	if (!scr_skipupdate)
		VR_FrameDrawn (); // QVR: vr_screenshot_frames

	VR_GPUFrame (); // QVR: the start-up's breadcrumbs (vr/vr_glsafe.cpp)
	if (!scr_skipupdate) // QVR
		// QVR END
	{
		// QVR BEGIN: unpaced test frames present only now and then
		vid_framesdrawn++;
	}
	if (!scr_skipupdate && !VR_SkipSwap ()) // QVR: unpaced test frames present only now and then
	{
		const double swapstart = Sys_DoubleTime (); // QVR: the swap's time (VR_MirrorPresented)
		VR_ReflexBeforePresent (); // QVR
		vid_lastpresented = VID_ShowPicture (); // QVR
		VR_ReflexAfterPresent (Sys_DoubleTime () - swapstart); // QVR
		VR_MirrorPresented (swapstart, vid_lastpresented); // QVR
		if (vid_lastpresented) // QVR
			VR_RenderDocPresented (); // QVR: the frame boundary RenderDoc sees
		// QVR END
	}
	VID_EndCoreFrame (); // QVR
}


#include "vr/iw/gl_vidsdl_loading.c" // QVR: the loading panel's frames in the window (vr/vr_shaderload.cpp) (moved out as it was)
// QVR BEGIN: the player sees the game closed at once, whatever the shutdown still waits for
void VID_QuitBegin (void)
{
	if (!vid_initialized)
		return;
	if (draw_context)
		SDL_HideWindow (draw_context);
	if (vid_corestarted)
		qvk_pipelines_stop ();
}
// QVR END

void	VID_Shutdown (void)
{
	if (vid_initialized)
	{
		VID_FreeMouseCursors();
		VR_TracyAbort(); // QVR: Tracy's open zones
		// QVR BEGIN: the core before its window
		if (vid_corestarted)
			qvk_shutdown ();
		vid_corestarted = false;
		// QVR END
		SDL_DestroyWindow(draw_context);
		draw_context = NULL;
		SDL_QuitSubSystem(SDL_INIT_VIDEO);
		draw_context = NULL;
		PL_VID_Shutdown(); // QVR: (no GL context to forget)
	}
}

/*
===================================================================

MAIN WINDOW

===================================================================
*/

/*
================
ClearAllStates
================
*/
static void ClearAllStates (void)
{
	Key_ClearStates ();
	IN_ClearStates ();
}


//==========================================================================
//
//  COMMANDS
//
//==========================================================================

/*
=================
VID_DescribeCurrentMode_f
=================
*/
static void VID_DescribeCurrentMode_f (void)
{
	if (draw_context)
		Con_Printf("   %d x %d | %d bit | %d Hz | %s\n",
			VID_GetCurrentWidth(),
			VID_GetCurrentHeight(),
			VID_GetCurrentBPP(),
			VID_GetCurrentRefreshRate(),
			VID_GetFullscreen() ? "fullscreen" : "windowed");
}

/*
=================
VID_DescribeModes_f -- johnfitz -- changed formatting, and added refresh rates after each mode.
=================
*/
static void VID_DescribeModes_f (void)
{
	int	i;
	int	lastwidth, lastheight, lastbpp, count;

	lastwidth = lastheight = lastbpp = count = 0;

	for (i = 0; i < nummodes; i++)
	{
		if (lastwidth != modelist[i].width || lastheight != modelist[i].height || lastbpp != modelist[i].bpp)
		{
			if (count > 0)
				Con_SafePrintf ("\n");
			Con_SafePrintf ("  %5i x %4i | %2i bit | %i Hz", modelist[i].width, modelist[i].height, modelist[i].bpp, modelist[i].refreshrate);
			lastwidth = modelist[i].width;
			lastheight = modelist[i].height;
			lastbpp = modelist[i].bpp;
			count++;
		}
	}
	Con_Printf ("\n%i modes\n", count);
}

//==========================================================================
//
//  INIT
//
//==========================================================================

/*
================
VID_CompleteModeField
================
*/
static void VID_CompleteModeField (cvar_t *cvar, const char *partial, size_t ofs)
{
	int i;

	#define GET_FIELD_FOR_MODE(idx)		*(int*)((uintptr_t)&modelist[idx] + ofs)

	for (i = 0; i < nummodes; i++)
	{
		char buf[64];
		if (i > 0 && GET_FIELD_FOR_MODE (i) == GET_FIELD_FOR_MODE (i-1))
			continue;
		q_snprintf (buf, sizeof (buf), "%d", GET_FIELD_FOR_MODE (i));
		Con_AddToTabList (buf, partial, cvar->value == GET_FIELD_FOR_MODE (i) ? "current" : NULL);
	}

	#undef GET_FIELD_FOR_MODE
}

/*
================
VID_Width_Completion_f
================
*/
static void VID_Width_Completion_f (cvar_t *cvar, const char *partial)
{
	VID_CompleteModeField (cvar, partial, offsetof (vmode_t, width));
}

/*
================
VID_Height_Completion_f
================
*/
static void VID_Height_Completion_f (cvar_t *cvar, const char *partial)
{
	VID_CompleteModeField (cvar, partial, offsetof (vmode_t, height));
}

/*
================
VID_Refresh_Completion_f
================
*/
static void VID_Refresh_Completion_f (cvar_t *cvar, const char *partial)
{
	VID_CompleteModeField (cvar, partial, offsetof (vmode_t, refreshrate));
}

/*
=================
VID_InitModelist
=================
*/
static void VID_InitModelist (void)
{
	const int sdlmodes = SDL_GetNumDisplayModes(0);
	int i;

	nummodes = 0;
	for (i = 0; i < sdlmodes; i++)
	{
		SDL_DisplayMode mode;

		if (nummodes >= MAX_MODE_LIST)
			break;
		if (SDL_GetDisplayMode(0, i, &mode) == 0 && SDL_BITSPERPIXEL (mode.format) >= 24)
		{
			modelist[nummodes].width = mode.w;
			modelist[nummodes].height = mode.h;
			modelist[nummodes].bpp = SDL_BITSPERPIXEL(mode.format);
			modelist[nummodes].refreshrate = mode.refresh_rate;
			nummodes++;
		}
	}
}

// QVR BEGIN: resize tests use the same path as a drag on the window border.
static void VID_WindowResize_f (void)
{
	if (draw_context && Cmd_Argc () == 3)
	{
		const int w = atoi (Cmd_Argv (1)), h = atoi (Cmd_Argv (2));
		if (w > 0 && h > 0)
			SDL_SetWindowSize (draw_context, w, h);
	}
}
// QVR END

/*
===================
VID_Init
===================
*/
void	VID_Init (void)
{
	static char vid_center[] = "SDL_VIDEO_CENTERED=center";
	int		p, width, height, refreshrate;
	int		display_width, display_height, display_refreshrate;
	qboolean	fullscreen; // QVR: (no GL library to load)
	const char	*read_vars[] =
	{
		"vid_fullscreen",
		"vid_width",
		"vid_height",
		"vid_refreshrate",
		"vid_vsync",
		"vid_fsaa",
		"vid_desktopfullscreen",
		"vid_borderless",
		"vid_alwaysontop",
		"gl_texture_anisotropy", // QVR: Vulkan
		"r_softemu_metric",
		"scr_pixelaspect",
		// QVR BEGIN: safe mode, decided before the window opens (vr/vr_glsafe.cpp)
		"vr_glsafe", // QVR: safe mode, decided before the window opens (vr/vr_glsafe.cpp)
		"vr_diagnostics", // QVR: diagnostics mode, from before the window (vr/vr_diagnostics.cpp)
		// QVR END
	};
#define num_readvars	Q_COUNTOF(read_vars)

	Con_SafePrintf ("\nVideo initialization\n");
	// QVR BEGIN: -vkselftest <name>: the Vulkan core's own tests, no window, no game
	if (VK_SelfTestAsked ())
	{
		const int failed = VK_SelfTest ();
		fflush (NULL);
		exit (failed);
	}
	// QVR END

	Cvar_RegisterVariable (&vid_fullscreen); //johnfitz
	Cvar_RegisterVariable (&vid_width); //johnfitz
	Cvar_RegisterVariable (&vid_height); //johnfitz
	Cvar_RegisterVariable (&vid_refreshrate); //johnfitz
	Cvar_RegisterVariable (&vid_vsync); //johnfitz
	Cvar_RegisterVariable (&vid_fsaa); //QuakeSpasm
	Cvar_RegisterVariable (&vid_fsaamode);
	Cvar_RegisterVariable (&vid_desktopfullscreen); //QuakeSpasm
	Cvar_RegisterVariable (&vid_borderless); //QuakeSpasm
	Cvar_RegisterVariable (&vid_alwaysontop); // QVR: above the taskbar while focused
	Cvar_SetCallback (&vid_alwaysontop, VID_AlwaysOnTop_f);
	Cvar_RegisterVariable (&vid_saveresize);
	Cvar_SetCallback (&vid_fullscreen, VID_Changed_f);
	Cvar_SetCallback (&vid_width, VID_Changed_f);
	Cvar_SetCallback (&vid_height, VID_Changed_f);
	Cvar_SetCallback (&vid_refreshrate, VID_Changed_f);
	Cvar_SetCallback (&vid_vsync, VID_VSync_f);
	Cvar_SetCallback (&vid_fsaa, VID_FSAA_f);
	Cvar_SetCallback (&vid_fsaamode, VID_FSAAMode_f);
	Cvar_SetCallback (&vid_desktopfullscreen, VID_Changed_f);
	Cvar_SetCallback (&vid_borderless, VID_Changed_f);

	Cvar_SetCompletion (&vid_width, VID_Width_Completion_f);
	Cvar_SetCompletion (&vid_height, VID_Height_Completion_f);
	Cvar_SetCompletion (&vid_refreshrate, VID_Refresh_Completion_f);

	Cvar_RegisterVariable (&gl_texture_anisotropy);
	Cvar_SetCallback (&gl_texture_anisotropy, &TexMgr_Anisotropy_f);

	Cvar_RegisterVariable (&r_softemu_metric); // QVR: Vulkan

	Cvar_RegisterVariable (&scr_pixelaspect);
	Cvar_SetCallback (&scr_pixelaspect, SCR_PixelAspect_f);

	Cmd_AddCommand ("vid_window_resize", VID_WindowResize_f); // QVR: scripted window resize
	Cmd_AddCommand ("vid_unlock", VID_Unlock); //johnfitz
	Cmd_AddCommand ("vid_restart", VID_Restart); //johnfitz
	Cmd_AddCommand ("vid_test", VID_Test); //johnfitz
	Cmd_AddCommand ("vid_describecurrentmode", VID_DescribeCurrentMode_f);
	Cmd_AddCommand ("vid_describemodes", VID_DescribeModes_f);

	putenv (vid_center);	/* SDL_putenv is problematic in versions <= 1.2.9 */

// QVR BEGIN: the OpenXR runtime can choose the Vulkan instance, GPU and device.
	{
		const char *vr_vars[] = {"vr_enabled", "vr_xr_runtime", "vr_xr_runtime_json", "vr_xr_runtime_fallback",
			"vr_xr_test", "vr_xr_test_runtimes", "vr_xr_test_active", "vr_xr_test_processes", "vr_xr_debug",
			"vr_xr_vendor_profiles", "vr_foveated_gaze", "vr_xr_api_layers"};
		if (CFG_OpenConfig(CONFIG_NAME) == 0 || CFG_OpenConfig("config.cfg") == 0)
		{
			CFG_ReadCvars(vr_vars, Q_COUNTOF(vr_vars));
			CFG_CloseConfig();
		}
		CFG_ReadCvarOverrides(vr_vars, Q_COUNTOF(vr_vars));
		VR_BeforeVideoInit ();
	}
// QVR END
	if (SDL_InitSubSystem(SDL_INIT_VIDEO) < 0)
		Sys_Error("Couldn't init SDL video: %s", SDL_GetError());

	{
		SDL_DisplayMode mode;
		if (SDL_GetDesktopDisplayMode(0, &mode) != 0)
			Sys_Error("Could not get desktop display mode");

		display_width = mode.w;
		display_height = mode.h;
		display_refreshrate = mode.refresh_rate;
	}

	Cvar_SetValueQuick (&vid_width, (float)display_width);
	Cvar_SetValueQuick (&vid_height, (float)display_height);
	Cvar_SetValueQuick (&vid_refreshrate, (float)display_refreshrate);

	if (CFG_OpenConfig(CONFIG_NAME) == 0 || CFG_OpenConfig("config.cfg") == 0)
	{
		CFG_ReadCvars(read_vars, num_readvars);
		CFG_CloseConfig();
	}
	CFG_ReadCvarOverrides(read_vars, num_readvars);
	VR_DiagnosticsBegin (); // QVR: vr_diagnostics 1 (-diagnostics began it already: vr/vr_diagnostics.cpp)
	VR_GPUStartupBegin (); // QVR: the last start's startup_steps.log read, this one's begun, safe mode decided

	VID_InitModelist();
	VID_InitMouseCursors();

	width = (int)vid_width.value;
	height = (int)vid_height.value;
	refreshrate = (int)vid_refreshrate.value;
	fullscreen = (int)vid_fullscreen.value;
	// QVR: Host_Init applies -fsaa after the configs, before the command line's +commands.

	if (COM_CheckParm("-current"))
	{
		width = display_width;
		height = display_height;
		refreshrate = display_refreshrate;
		fullscreen = true;
	}
	else
	{
		p = COM_CheckParm("-width");
		if (p && p < com_argc-1)
		{
			width = Q_atoi(com_argv[p+1]);

			if(!COM_CheckParm("-height"))
				height = width * 3 / 4;
		}

		p = COM_CheckParm("-height");
		if (p && p < com_argc-1)
		{
			height = Q_atoi(com_argv[p+1]);

			if(!COM_CheckParm("-width"))
				width = height * 4 / 3;
		}

		p = COM_CheckParm("-refreshrate");
		if (p && p < com_argc-1)
			refreshrate = Q_atoi(com_argv[p+1]);

		if (COM_CheckParm("-window") || COM_CheckParm("-w"))
		// QVR BEGIN: -window: a normal window (vid_cmdline_window)
		{
			fullscreen = false;
			vid_cmdline_window = true;
		}
		// QVR END
		else if (COM_CheckParm("-fullscreen") || COM_CheckParm("-f"))
			fullscreen = true;
	}

	// QVR BEGIN: -windowpos: the window placed (several games side by side)
	p = COM_CheckParm ("-windowpos"); // QVR
	if (p && p < com_argc-2)
	{
		vid_cmdline_haspos = true;
		vid_cmdline_x = atoi (com_argv[p+1]);
		vid_cmdline_y = atoi (com_argv[p+2]);
	}

	// QVR END
	if (!VID_ValidMode(width, height, refreshrate, fullscreen))
	{
		width = (int)vid_width.value;
		height = (int)vid_height.value;
		refreshrate = (int)vid_refreshrate.value;
		fullscreen = (int)vid_fullscreen.value;
	}

	if (!VID_ValidMode(width, height, refreshrate, fullscreen))
	{
		width = 640;
		height = 480;
		refreshrate = display_refreshrate;
		fullscreen = false;
	}

	vid_initialized = true;

	vid.colormap = host_colormap;
	vid.fullbright = 256 - LittleLong (*((int *)vid.colormap + 2048));

	VR_GPUStep ("window and Vulkan device (VID_SetMode %dx%d, fullscreen %d)", width, height, fullscreen); // QVR
	VID_SetMode (width, height, refreshrate, fullscreen);
	VR_GPUStep ("vsync (VID_ApplyVSync)"); // QVR
	VID_ApplyVSync ();

	PL_SetWindowIcon(draw_context); // QVR: pass the window directly

	VID_StartRenderer (); // QVR
	// QVR BEGIN
	Cmd_AddCommand ("vk_info", VID_Info_f); // was gl_info
	if (COM_CheckParm ("-vkpack"))
		Cmd_AddCommand ("vk_shaders", VID_Shaders_f); // shader trials
	Cmd_AddCommand ("vr_load_panel_wrapped", VR_LoadPanelWrapped_f); // a test
	// QVR END

	//johnfitz -- removed code creating "glquake" subdirectory

	VID_Gamma_Init(); //johnfitz
	VID_Menu_Init(); //johnfitz

	//QuakeSpasm: current vid settings should override config file settings.
	//so we have to lock the vid mode from now until after all config files are read.
	vid_locked = true;
}

// new proc by S.A., called by alt-return key binding.
void	VID_Toggle (void)
{
	// QVR BEGIN: fullscreen changes must rebuild the Vulkan swapchain
	S_ClearBuffer ();
	Cvar_SetQuick (&vid_fullscreen, VID_GetFullscreen() ? "0" : "1");
	Cbuf_AddText ("vid_restart\n");
	// QVR END
}

/*
================
VID_SyncCvars -- johnfitz -- set vid cvars to match current video mode
================
*/
void VID_SyncCvars (void)
{
	if (draw_context)
	{
		if (!VID_GetDesktopFullscreen())
		{
			Cvar_SetValueQuick (&vid_width, VID_GetCurrentWidth());
			Cvar_SetValueQuick (&vid_height, VID_GetCurrentHeight());
		}
		Cvar_SetValueQuick (&vid_refreshrate, VID_GetCurrentRefreshRate());
		Cvar_SetQuick (&vid_fullscreen, VID_GetFullscreen() ? "1" : "0");
		// don't sync vid_desktopfullscreen, it's a user preference that
		// should persist even if we are in windowed mode.
	}

	vid_changed = false;
}
