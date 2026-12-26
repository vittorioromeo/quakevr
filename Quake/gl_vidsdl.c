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
#include "q_gl.h"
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
#include "vr/vr_gltexels.h"
#include "vr/vr_eyecheck.h"
#include "vk/qvk.h"
#include "vk/vk_selftest.h"
// QVR END
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#else
#include "SDL.h"
#endif

//ericw -- for putting the driver into multithreaded mode
#ifdef __APPLE__
#include <OpenGL/OpenGL.h>
#endif

#define MAXWIDTH		10000
#define MAXHEIGHT		10000

#define DEFAULT_SDL_FLAGS	SDL_OPENGL

#define DEFAULT_REFRESHRATE	60

#define MAKE_GL_VERSION(major, minor)		(((major) << 16) | (minor))
#define MIN_GL_VERSION_MAJOR				4
#define MIN_GL_VERSION_MINOR				3
#define MIN_GL_VERSION						MAKE_GL_VERSION(MIN_GL_VERSION_MAJOR, MIN_GL_VERSION_MINOR)
#define MIN_GL_VERSION_STR					QS_STRINGIFY(MIN_GL_VERSION_MAJOR)"."QS_STRINGIFY(MIN_GL_VERSION_MINOR)

const char *gl_vendor;
const char *gl_renderer;
const char *gl_version;
static int gl_version_major;
static int gl_version_minor;
static int gl_version_number;
static int gl_num_extensions;

vmode_t	modelist[MAX_MODE_LIST];
int		nummodes;

static qboolean	vid_initialized = false;
static unsigned	vid_framesdrawn; // QVR: seat-shared: the window's; QVR: frames GL_EndRendering drew (VID_LoadingLastFrame: the loading panel's backdrop)
static qboolean	vid_lastpresented; // QVR: seat-shared: the window's; QVR: the last of them presented (else left out: VR_SkipSwap)

static SDL_Window	*draw_context;
static SDL_GLContext	gl_context;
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

static void ClearAllStates (void);
static void GL_Init (void);
static void GL_SetupState (void); //johnfitz

viddef_t	vid;				// global video state
modestate_t	modestate = MS_UNINIT;
qboolean	scr_skipupdate;

qboolean gl_anisotropy_able = false; //johnfitz
qboolean gl_buffer_storage_able = false;
qboolean gl_multi_bind_able = false;
qboolean gl_bindless_able = false;
qboolean gl_clipcontrol_able = false;
int gl_viewport_layer_able = 0; // QVR
qboolean gl_parallel_compile_able = false; // QVR
float gl_max_anisotropy; //johnfitz
int gl_stencilbits;

unsigned glstate;
GLint ssbo_align;
GLint ubo_align;
static GLuint globalvao;
unsigned int gl_attribserial; // QVR: seat-shared: the GL context's state. QVR (questopt5-12): every vertex attribute pointer set (glquake.h)

#define QGL_DEFINE_FUNC(ret, name, args) ret (APIENTRYP GL_##name##Func) args = NULL;
QGL_ALL_FUNCTIONS(QGL_DEFINE_FUNC)
#undef QGL_DEFINE_FUNC

#include "vr/iw/gl_vidsdl_fbshadow.c" // QVR: the framebuffer bindings' shadow (GL_BoundDrawFramebuffer: no glGet on NVIDIA's threaded driver) (moved out as it was)
typedef struct glfunc_t {
	void**			ptr;
	const char*		name;
} glfunc_t;

#define QGL_REGISTER_NAMED_FUNC(ret, name, args) { (void**)&GL_##name##Func, "gl" #name },
static const glfunc_t gl_core_functions[] =
{
	QGL_CORE_FUNCTIONS(QGL_REGISTER_NAMED_FUNC)
	{NULL, NULL}
};

static const glfunc_t gl_arb_buffer_storage_functions[] =
{
	QGL_ARB_buffer_storage_FUNCTIONS(QGL_REGISTER_NAMED_FUNC)
	{NULL, NULL}
};

static const glfunc_t gl_arb_multi_bind_functions[] =
{
	QGL_ARB_multi_bind_FUNCTIONS(QGL_REGISTER_NAMED_FUNC)
	{NULL, NULL}
};

static const glfunc_t gl_arb_bindless_texture_functions[] =
{
	QGL_ARB_bindless_texture_FUNCTIONS(QGL_REGISTER_NAMED_FUNC)
	{NULL, NULL}
};

static const glfunc_t gl_arb_clip_control_functions[] =
{
	QGL_ARB_clip_control_FUNCTIONS(QGL_REGISTER_NAMED_FUNC)
	{NULL, NULL}
};
#undef QGL_REGISTER_NAMED_FUNC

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
//johnfitz
cvar_t		vid_saveresize = {"vid_saveresize", "0", CVAR_ARCHIVE};

cvar_t		vid_gamma = {"gamma", "1", CVAR_ARCHIVE}; //johnfitz -- moved here from view.c
cvar_t		vid_contrast = {"contrast", "1", CVAR_ARCHIVE}; //QuakeSpasm, MarkV

void TexMgr_Anisotropy_f (cvar_t *var);
void TexMgr_CompressTextures_f (cvar_t *var);
void SCR_PixelAspect_f (cvar_t *cvar);

void VID_RecalcInterfaceSize (void);

extern cvar_t gl_texture_anisotropy;
extern cvar_t gl_texturemode;
extern cvar_t gl_compress_textures;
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

static int fsaa;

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

// QVR BEGIN: d3dfail: a new window for GL's own present after the Direct3D 12 bridge failed (vr_d3dbridge.cpp, letGo)
static void VID_ApplyVSync (void);

/*
====================
VID_ReplaceWindow

A window that held a DXGI flip swapchain keeps showing its last flipped image after the swapchain's release: GL's
SwapBuffers into it never reaches the screen (his frozen picture, 2026-12-04). A new window (the same size, place,
border, fullscreen state, title, visibility and focus) takes GL's context; the old one goes. GL's objects stay (the
context is the same); the mouse's relative mode is applied again to the new window.
====================
*/
qboolean VID_ReplaceWindow (void)
{
	SDL_Window		*old = draw_context;
	SDL_Window		*win;
	SDL_DisplayMode	mode;
	char			title[256];
	int				x, y, w, h;
	Uint32			oldflags, flags;
	qboolean		relative, havemode;

	if (!old || !gl_context)
		return false;
	oldflags = SDL_GetWindowFlags (old);
	SDL_GetWindowPosition (old, &x, &y);
	SDL_GetWindowSize (old, &w, &h);
	q_strlcpy (title, SDL_GetWindowTitle (old), sizeof (title));
	havemode = SDL_GetWindowDisplayMode (old, &mode) == 0;
	relative = SDL_GetRelativeMouseMode () ? true : false;

	flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE | (oldflags & SDL_WINDOW_BORDERLESS); // QVR: no SDL_WINDOW_OPENGL (gl_null.c)
	win = SDL_CreateWindow (title, x, y, w, h, flags);
	if (!win)
	{
		Con_Printf ("VID_ReplaceWindow: no new window (%s)\n", SDL_GetError ());
		return false;
	}
	if (SDL_GL_MakeCurrent (win, gl_context) != 0)
	{
		Con_Printf ("VID_ReplaceWindow: GL's context refused the new window (%s)\n", SDL_GetError ());
		SDL_DestroyWindow (win);
		SDL_GL_MakeCurrent (old, gl_context);
		return false;
	}
	SDL_SetWindowMinimumSize (win, 320, 240);
	if (relative)
		SDL_SetRelativeMouseMode (SDL_FALSE);
	draw_context = win;
	SDL_DestroyWindow (old); // (an exclusive fullscreen's display mode given back before the new window takes it)

	if (oldflags & SDL_WINDOW_FULLSCREEN)
	{
		if (havemode)
			SDL_SetWindowDisplayMode (win, &mode);
		SDL_SetWindowFullscreen (win, oldflags & SDL_WINDOW_FULLSCREEN_DESKTOP);
	}
	if (oldflags & SDL_WINDOW_SHOWN)
	{
		if (oldflags & SDL_WINDOW_INPUT_FOCUS)
		{
			SDL_ShowWindow (win);
			SDL_RaiseWindow (win);
		}
		else // (not taking the focus it didn't have: the hint as it was afterwards)
		{
			const char	*hint = SDL_GetHint (SDL_HINT_WINDOW_NO_ACTIVATION_WHEN_SHOWN);
			char		was[16];
			q_strlcpy (was, hint ? hint : "0", sizeof (was));
			SDL_SetHint (SDL_HINT_WINDOW_NO_ACTIVATION_WHEN_SHOWN, "1");
			SDL_ShowWindow (win);
			SDL_SetHint (SDL_HINT_WINDOW_NO_ACTIVATION_WHEN_SHOWN, was);
		}
	}
	VID_ApplyVSync ();
	if (relative)
		SDL_SetRelativeMouseMode (SDL_TRUE);
	return true;
}
// QVR END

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
		.validate = COM_CheckParm ("-vkdebug") != 0,
		.mobile = COM_CheckParm ("-vkmobile") != 0,
	};
	if (!qvk_init (&desc))
		Sys_Error ("Vulkan could not be started");
	vid_corestarted = true;
}

static void VID_TellCore (void) // the window's size or vsync changed
{
	const qvk_window_mode mode = {.width = vid.width, .height = vid.height, .vsync = VID_PresentInterval ()};
	if (vid_corestarted)
		qvk_window_set (&mode);
}

static void VID_ShowPicture (void) // the window's image, as it is now, to the screen
{
	VID_TellCore (); // (VR may have started or stopped: VID_PresentInterval)
	qvk_present ();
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
	int		depthbits, stencilbits;
	int		previous_display;

	// so Con_Printfs don't mess us up by forcing vid and snd updates
	temp = scr_disabled_for_loading;
	scr_disabled_for_loading = true;

	CDAudio_Pause ();
	BGM_Pause ();

	/* z-buffer depth */
	depthbits = 24;
	stencilbits = 8;
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, depthbits);
	SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, stencilbits);

	q_snprintf(caption, sizeof(caption), WINDOW_TITLE_STRING);

	/* Create the window if needed, hidden */
	if (!draw_context)
	{
		flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE; // QVR: no SDL_WINDOW_OPENGL: Vulkan's (VID_CreateWindow)

		if (VID_Borderless ()) // QVR: was vid_borderless.value (-window wins: VID_Borderless)
			flags |= SDL_WINDOW_BORDERLESS;

// QVR BEGIN: Android (the Quest): an OpenGL ES 3.2 context through EGL; the renderer's ES profile is on there
#ifdef __ANDROID__
		// QVR: Android (the Quest): an OpenGL ES 3.2 context through EGL; the renderer's ES profile is on there
		// (VR_GLESCompat, vr_glsafe.cpp; QUEST_OPTIMISATIONS.md)
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
#else
// QVR END
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, MIN_GL_VERSION_MAJOR);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, MIN_GL_VERSION_MINOR);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
#endif // QVR: Android's EGL context (above)
#ifndef NDEBUG
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
#else
		if (VR_DiagnosticsOn ()) // QVR: diagnostics mode: a debug context (every GL message; vr/vr_diagnostics.cpp)
			SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
#endif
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
	// QVR END

	/* Create GL context if needed */
	if (!gl_context) {
		gl_context = SDL_GL_CreateContext(draw_context);
		if (!gl_context)
		{
			// Couldn't create an OpenGL context with our minimum requirements.
			// Try again with the default attributes and see what we get,
			// so we have more meaningful information for the error message.
			int major, minor;
			const char *version;

			SDL_GL_ResetAttributes();
			gl_context = SDL_GL_CreateContext(draw_context);
			version = gl_context ? (const char *) glGetString(GL_VERSION) : NULL;
			if (!version || sscanf(version, "%d.%d", &major, &minor) != 2)
				major = minor = 0;

			if (major && MAKE_GL_VERSION(major, minor) < MIN_GL_VERSION)
				Sys_Error(
					"This engine requires OpenGL %d.%d, but only version %d.%d was found.\n"
					"Please make sure that your GPU (%s) meets the minimum requirements and that the graphics drivers are up to date.",
					MIN_GL_VERSION_MAJOR, MIN_GL_VERSION_MINOR, major, minor, (const char *) glGetString(GL_RENDERER)
				);
			else if (gl_context)
				Sys_Error(
					"Could not create OpenGL %d.%d context.\n"
					"Please make sure that your GPU (%s) meets the minimum requirements and that the graphics drivers are up to date.",
					MIN_GL_VERSION_MAJOR, MIN_GL_VERSION_MINOR, (const char *) glGetString(GL_RENDERER)
				);
			else
				Sys_Error(
					"Could not create OpenGL %d.%d context. " // no newline
					"Please make sure that your GPU meets the minimum requirements and that the graphics drivers are up to date.",
					MIN_GL_VERSION_MAJOR, MIN_GL_VERSION_MINOR
				);
		}
	}

	if (!vid_corestarted) // QVR
		VID_StartCore ();

	vid.width = VID_GetCurrentWidth();
	vid.height = VID_GetCurrentHeight();
	VID_TellCore (); // QVR
	// QVR: was vid.maxscale = q_max (4, vid.height / 240); (flatscale: vr_flat_render_scale replaced r_scale)
	vid.refreshrate = VID_GetCurrentRefreshRate();
	vid.conwidth = vid.width & 0xFFFFFFF8;
	vid.conheight = vid.conwidth * vid.height / vid.width;
	vid.numpages = 2;

	VID_RecalcInterfaceSize ();

// read the obtained z-buffer depth
	if (SDL_GL_GetAttribute(SDL_GL_DEPTH_SIZE, &depthbits) == -1)
		depthbits = 0;

// read stencil bits
	if (SDL_GL_GetAttribute(SDL_GL_STENCIL_SIZE, &gl_stencilbits) == -1)
		gl_stencilbits = 0;

	modestate = VID_GetFullscreen() ? MS_FULLSCREEN : MS_WINDOWED;

	CDAudio_Resume ();
	BGM_Resume ();
	scr_disabled_for_loading = temp;

// fix the leftover Alt from any Alt-Tab or the like that switched us away
	ClearAllStates ();

	Con_SafePrintf ("Video mode: %d x %d %dbit Z%d S%d %dHz\n",
				VID_GetCurrentWidth(),
				VID_GetCurrentHeight(),
				VID_GetCurrentBPP(),
				depthbits,
				gl_stencilbits,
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
static void VID_ApplyVSync (void)
{
	const int MAX_INTERVAL = 4;
	int interval = (int) vid_vsync.value;
	VID_TellCore (); // QVR
	if (abs(interval) > MAX_INTERVAL)
	{
		Con_SafePrintf ("VSync interval %d too high, clamping to %d\n", abs(interval), MAX_INTERVAL);
		interval = interval < 0 ? -MAX_INTERVAL : MAX_INTERVAL;
	}
	// QVR BEGIN: in VR the desktop window never waits for vsync (vid_vsync is the flat screen's)
	if (VR_SwapIntervalOverride (&interval)) // QVR: in VR the desktop window never waits for vsync (vid_vsync is the flat screen's)
	{
		SDL_GL_SetSwapInterval (interval);
		return;
	}
	// QVR END
	if (SDL_GL_SetSwapInterval (interval) != 0)
	{
		if (interval == 0)
			Con_SafePrintf ("Could not disable vsync\n");
		else
			Con_SafePrintf ("Could not set vsync interval to %d\n", interval);
	}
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
	GL_DeleteFrameBuffers ();
	GL_CreateFrameBuffers ();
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
		return;
	GL_MinSampleShadingFunc (cvar->value);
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

	GL_DeleteFrameBuffers ();

//
// set new mode
//
	VID_SetMode (width, height, refreshrate, fullscreen);

	//conwidth and conheight need to be recalculated
	VID_RecalcInterfaceSize ();

	GL_CreateFrameBuffers ();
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
//	OPENGL STUFF
//
//==============================================================================

/*
===============
GL_Info_Completion_f
===============
*/
static void GL_Info_Completion_f (const char *partial)
{
	int i;
	for (i = 0; i < gl_num_extensions; i++)
	{
		const char *ext = (const char *) GL_GetStringiFunc (GL_EXTENSIONS, i);
		Con_AddToTabList (ext, partial, NULL);
	}
}

/*
===============
GL_Info_f -- johnfitz
===============
*/
static void GL_Info_f (void)
{
	int i;
	Con_Printf ("GL_VENDOR:     %s\n", gl_vendor);
	Con_Printf ("GL_RENDERER:   %s\n", gl_renderer);
	Con_Printf ("GL_VERSION:    %s\n", gl_version);

	Con_Printf ("GL_EXTENSIONS: %d\n", gl_num_extensions);

	if (Cmd_Argc () >= 2)
	{
		const char *filter = Cmd_Argv (1);
		int filterlen = strlen (filter);
		int count = 0;
		for (i = 0; i < gl_num_extensions; i++)
		{
			const char *ext = (const char *) GL_GetStringiFunc (GL_EXTENSIONS, i);
			const char *match = q_strcasestr (ext, filter);
			if (match)
			{
				Con_Printf ("%3d. %.*s", i + 1, (int)(match - ext), ext);
				Con_Printf ("\x02%.*s", filterlen, match);
				Con_Printf ("%s\n", match + filterlen);
				count++;
			}
		}
		Con_Printf ("%3d extensions containing \"%s\"\n", count, filter);
	}
	else
	{
		for (i = 0; i < gl_num_extensions; i++)
			Con_Printf("%3d. %s\n", i + 1, GL_GetStringiFunc (GL_EXTENSIONS, i));
	}
}

/*
===============
GL_FindExtension
===============
*/
static qboolean GL_FindExtension (const char *name)
{
	int i;
	for (i = 0; i < gl_num_extensions; i++)
	{
		if (0 == strcmp(name, (const char*) GL_GetStringiFunc (GL_EXTENSIONS, i)))
		{
			if (Q_strncmp (name, "GL_", 3) == 0)
				name += 3;
			Con_SafePrintf ("FOUND: %s\n", name);
			return true;
		}
	}
	return false;
}

/*
=============
GL_BeginGroup
=============
*/
qboolean glmarkers = false; // QVR: -glmarkers, -gldebug: vr_gl_markers forced on (vr/vr_profile.cpp)
void GL_BeginGroup (const char *name)
{
	VR_EyeCheckPass (name); // QVR: GL errors by pass, a Quest map's first seconds (vr/vr_eyecheck.cpp)
	VR_GLMarkerBegin (name); // QVR: with vr_gl_markers (the GPU profile scopes' stack, so that each end pops its own)
}

/*
=============
GL_EndGroup
=============
*/
void GL_EndGroup (void)
{
	// QVR BEGIN: GPU profile markers (vr_gl_markers) and the framebuffers' debug labels
	VR_GLMarkerEnd (); // QVR
	VR_EyeCheckPass (NULL); // QVR
}

/*
=============
GL_LabelNewFramebuffer -- QVR

A framebuffer's debug label (frame debuggers name it), right after its glGenFramebuffers: bound once to become an
object (a name never bound can't take a label), the draw binding put back. At creation only.
=============
*/
void GL_LabelNewFramebuffer (GLuint fbo, const char *name)
{
	const GLuint prev = GL_BoundDrawFramebuffer ();
	GL_BindFramebufferFunc (GL_DRAW_FRAMEBUFFER, fbo);
	GL_ObjectLabelFunc (GL_FRAMEBUFFER, fbo, -1, name);
	GL_BindFramebufferFunc (GL_DRAW_FRAMEBUFFER, prev);
	// QVR END
}

/*
===============
GL_DebugCallback
===============
*/
static unsigned gl_debug_callers[64]; // GL_DebugCallback: the stacks already printed (VR_DescribeCallers' hashes) // QVR: GL_DebugCallback's stacks printed once (VR_DescribeCallers)
static int gl_debug_callers_count;

static void APIENTRY GL_DebugCallback (GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *message, const void *userParam)
{
	const char *str_source = "";
	const char *str_type = "";
	const char *str_severity = "";

	VR_DiagnosticsGL (source, type, id, severity, message); // QVR: diagnostics mode: gl_debug.log (vr/vr_diagnostics.cpp)

	switch (source)
	{
		case GL_DEBUG_SOURCE_API:				str_source = "api"; break;
		case GL_DEBUG_SOURCE_WINDOW_SYSTEM:		str_source = "window system"; break;
		case GL_DEBUG_SOURCE_SHADER_COMPILER:	str_source = "shader compiler"; break;
		case GL_DEBUG_SOURCE_THIRD_PARTY:		str_source = "third party"; break;
		case GL_DEBUG_SOURCE_APPLICATION:		str_source = "application"; break;
		case GL_DEBUG_SOURCE_OTHER:				str_source = "other"; break;
		default:
			break;
	}

	switch (type)
	{
		case GL_DEBUG_TYPE_PUSH_GROUP:
		case GL_DEBUG_TYPE_POP_GROUP:
			return;
		case GL_DEBUG_TYPE_ERROR:				str_type = "error "; break;
		case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:	str_type = "deprecated "; break;
		case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:	str_type = "undefined "; break;
		case GL_DEBUG_TYPE_PORTABILITY:			str_type = "portability "; break;
		case GL_DEBUG_TYPE_PERFORMANCE:			str_type = "performance "; break;
		case GL_DEBUG_TYPE_MARKER:				str_type = "marker "; break;
		case GL_DEBUG_TYPE_OTHER:				str_type = ""; break;
		default:
			break;
	}

	switch (severity)
	{
		case GL_DEBUG_SEVERITY_NOTIFICATION:	str_severity = "info"; break;
		case GL_DEBUG_SEVERITY_LOW:				str_severity = "low"; break;
		case GL_DEBUG_SEVERITY_MEDIUM:			str_severity = "med"; break;
		case GL_DEBUG_SEVERITY_HIGH:			str_severity = "high"; break;
		default:
			break;
	}

	if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
	{
		if (VR_DiagnosticsOn ()) // QVR: (in gl_debug.log; the driver's many notes kept off stdout)
			return;
		Sys_Printf ("GL %s %s[#%u/%s]: %s\n", str_source, str_type, id, str_severity, message);
	}
	else
	{
		Con_SafePrintf ("\x02GL %s %s[#%u/%s]: ", str_source, str_type, id, str_severity);
		Con_SafePrintf ("%s\n", message);
		// QVR BEGIN: an error or undefined behaviour names the code that caused it (synchronous output: the GL call is on
		// this thread's stack), once per distinct stack.
		if (type == GL_DEBUG_TYPE_ERROR || type == GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR)
		{
			char callers[1024];
			unsigned hash = VR_DescribeCallers (callers, sizeof (callers), 1, 12);
			int i;
			for (i = 0; hash && i < gl_debug_callers_count; i++)
				if (gl_debug_callers[i] == hash)
					break;
			if (hash && i == gl_debug_callers_count && gl_debug_callers_count < (int) countof (gl_debug_callers))
			{
				gl_debug_callers[gl_debug_callers_count++] = hash;
				Con_SafePrintf ("GL error caller: %s\n", callers);
			}
		}
		// QVR END
	}
}

/*
===============
GL_InitFunctions
===============
*/
// QVR BEGIN: GL_InitFunctions' ES names of core functions
#ifdef __ANDROID__
static const char *const gl_es_suffixes[] = {"EXT", "OES", "KHR"}; // QVR: GL_InitFunctions' ES names of core functions
#endif

// QVR END
qboolean GL_InitFunctions (const glfunc_t *funcs, qboolean required)
{
	qboolean ret = true;

	while (funcs->name)
	{
		if ((*funcs->ptr = SDL_GL_GetProcAddress (funcs->name)) == NULL)
		{
// QVR BEGIN: OpenGL ES: the extension's name of a desktop core function
#ifdef __ANDROID__
			// QVR: OpenGL ES: the extension's name of a desktop core function (glMultiDrawElementsIndirectEXT, ...), else
			// none: the ES profile never calls those (VR_GLESInstallForms puts its ES forms in after this), so only listed
			char esname[128];
			size_t s;
			for (s = 0; s < countof (gl_es_suffixes) && !*funcs->ptr; s++)
			{
				q_snprintf (esname, sizeof (esname), "%s%s", funcs->name, gl_es_suffixes[s]);
				*funcs->ptr = SDL_GL_GetProcAddress (esname);
			}
			Con_SafePrintf ("OpenGL ES: %s %s\n", funcs->name, *funcs->ptr ? va ("as %s", esname) : "not in the driver (the ES profile's form or unused)");
			funcs++;
			continue;
#endif
// QVR END
			if (required)
			{
				Sys_Error ("OpenGL function %s not found\n", funcs->name);
			}
			else
			{
				Con_Warning ("OpenGL function %s not found\n", funcs->name);
				ret = false;
			}
		}
		funcs++;
	}

	return ret;
}

/*
===============
GL_CheckExtensions
===============
*/
static void GL_CheckExtensions (void)
{
	GL_InitFunctions (gl_core_functions, true);

	if (COM_CheckParm ("-glmarkers"))
		glmarkers = true;

#ifdef NDEBUG
	if ((COM_CheckParm("-gldebug") || VR_DiagnosticsOn ()) && !VR_GLSafeOff (VR_GLSAFE_DEBUG_OUTPUT)) // QVR: safe mode, diagnostics
#else
	if (!VR_GLSafeOff (VR_GLSAFE_DEBUG_OUTPUT)) // QVR: safe mode
#endif
	{
		glmarkers = true;
		GL_DebugMessageCallbackFunc (&GL_DebugCallback, NULL);
		glEnable (GL_DEBUG_OUTPUT);
		glEnable (GL_DEBUG_OUTPUT_SYNCHRONOUS);
		// QVR BEGIN: diagnostics mode: one message of our own, so gl_debug.log shows the output works (vr/vr_diagnostics.cpp).
		if (VR_DiagnosticsOn ())
			GL_DebugMessageInsertFunc (GL_DEBUG_SOURCE_APPLICATION, GL_DEBUG_TYPE_MARKER, 1, GL_DEBUG_SEVERITY_NOTIFICATION, -1,
				"Quake VR diagnostics: GL debug output on (synchronous)");
		// QVR END
	}

	// anisotropic filtering
	//
	if (GL_FindExtension ("GL_EXT_texture_filter_anisotropic"))
	{
		float test1,test2;
		GLuint tex;

		// test to make sure we really have control over it
		// 1.0 and 2.0 should always be legal values
		glGenTextures(1, &tex);
		glBindTexture (GL_TEXTURE_2D, tex);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, 1.0f);
		glGetTexParameterfv (GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, &test1);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, 2.0f);
		glGetTexParameterfv (GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, &test2);
		glDeleteTextures(1, &tex);

		if (test1 == 1 && test2 == 2)
		{
			gl_anisotropy_able = true;
		}
		else
		{
			Con_Warning ("anisotropic filtering locked by driver. Current driver setting is %f\n", test1);
		}

		//get max value either way, so the menu and stuff know it
		glGetFloatv (GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &gl_max_anisotropy);
		if (gl_max_anisotropy < 2)
		{
			gl_anisotropy_able = false;
			gl_max_anisotropy = 1;
			Con_Warning ("anisotropic filtering broken: disabled\n");
		}
	}
	else
	{
		gl_max_anisotropy = 1;
		Con_Warning ("texture_filter_anisotropic not supported\n");
	}
	Cvar_SetValueQuick (&gl_texture_anisotropy, CLAMP (1.f, gl_texture_anisotropy.value, gl_max_anisotropy));

	gl_buffer_storage_able =
		!COM_CheckParm ("-nobufferstorage") &&
		!VR_GLSafeOff (VR_GLSAFE_BUFFER_STORAGE) && // QVR: safe mode, vendor workarounds (vr/vr_glsafe.cpp)
		(GL_FindExtension ("GL_ARB_buffer_storage") ||
		 (VR_Android () && GL_FindExtension ("GL_EXT_buffer_storage"))) && // QVR: ES's (glBufferStorageEXT, by GL_InitFunctions' ES names): without it every GL_Upload was a glBufferSubData into a buffer in use, which Adreno copies whole (the Quest's 1-2 FPS, QUEST_OPTIMISATIONS.md 6l)
		GL_InitFunctions (gl_arb_buffer_storage_functions, false)
	;

	gl_multi_bind_able =
		!COM_CheckParm ("-nomultibind") &&
		!VR_GLSafeOff (VR_GLSAFE_MULTI_BIND) && // QVR: safe mode, vendor workarounds (vr/vr_glsafe.cpp)
		GL_FindExtension ("GL_ARB_multi_bind") &&
		GL_InitFunctions (gl_arb_multi_bind_functions, false)
	;

	gl_bindless_able =
		!COM_CheckParm ("-nobindless") &&
		!VR_GLSafeOff (VR_GLSAFE_BINDLESS) && // QVR: safe mode, vendor workarounds (vr/vr_glsafe.cpp)
		GL_FindExtension ("GL_ARB_bindless_texture") &&
		GL_FindExtension ("GL_ARB_shader_draw_parameters") &&
		GL_InitFunctions (gl_arb_bindless_texture_functions, false)
	;

	gl_clipcontrol_able =
		!COM_CheckParm ("-noclipcontrol") &&
		!VR_GLSafeOff (VR_GLSAFE_CLIP_CONTROL) && // QVR: safe mode, vendor workarounds (vr/vr_glsafe.cpp)
		(GL_FindExtension ("GL_ARB_clip_control") || (VR_GLESCompat () && GL_FindExtension ("GL_EXT_clip_control"))) && // QVR: ES: glClipControlEXT (GL_InitFunctions' ES names), the same enums
		GL_InitFunctions (gl_arb_clip_control_functions, false)
	;
// QVR BEGIN: the shadow maps' casters drawn into all their faces at once (vr/vr_lighting.cpp, vr_shadow_layered)

	// QVR: the shadow maps' casters drawn into all their faces at once (vr/vr_lighting.cpp, vr_shadow_layered)
	gl_viewport_layer_able =
		COM_CheckParm ("-noviewportlayer") ? 0 :
		VR_GLSafeOff (VR_GLSAFE_VIEWPORT_LAYER) ? 0 : // safe mode; off on AMD/ATI (vr_gl_workarounds)
		GL_FindExtension ("GL_ARB_shader_viewport_layer_array") ? 1 :
		GL_FindExtension ("GL_AMD_vertex_shader_viewport_index") ? 2 :
		GL_FindExtension ("GL_NV_viewport_array2") ? 3 : 0
	;
// QVR END
}

/*
=============
GL_SetStateEx
=============
*/
static void GL_SetStateEx (unsigned mask, unsigned force)
{
	unsigned diff = (mask ^ glstate) | force;

	if (diff & GLS_MASK_BLEND)
	{
		switch (mask & GLS_MASK_BLEND)
		{
			default:
			case GLS_BLEND_OPAQUE:
				glBlendFunc(GL_ONE, GL_ZERO);
				break;
			case GLS_BLEND_ALPHA_OIT:
				if (R_GetEffectiveAlphaMode () == ALPHAMODE_OIT)
				{
					GL_BlendFunciFunc(0, GL_ONE, GL_ONE); // accum
					GL_BlendFunciFunc(1, GL_ZERO, GL_ONE_MINUS_SRC_COLOR); // revealage
					break;
				}
				// fallthrough!
			case GLS_BLEND_ALPHA:
				if (!VR_CanvasBlend ()) // QVR: the VR 2D canvas keeps a correct alpha channel
					glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
				break;
			case GLS_BLEND_MULTIPLY:
				glBlendFunc(GL_ZERO, GL_SRC_COLOR);
				break;
		}
	}

	if (diff & GLS_MASK_CULL)
	{
		unsigned cull = mask & GLS_MASK_CULL;
		if (cull == GLS_CULL_NONE)
		{
			glDisable(GL_CULL_FACE);
		}
		else
		{
			if ((glstate & GLS_MASK_CULL) == GLS_CULL_NONE || (force & GLS_MASK_CULL) != 0)
				glEnable(GL_CULL_FACE);
			if (cull == GLS_CULL_FRONT)
				glCullFace(GL_FRONT);
			else
				glCullFace(GL_BACK);
		}
	}

	if (diff & GLS_NO_ZTEST)
	{
		if (mask & GLS_NO_ZTEST)
			glDisable(GL_DEPTH_TEST);
		else
			glEnable(GL_DEPTH_TEST);
	}

	if (diff & GLS_NO_ZWRITE)
		glDepthMask((mask & GLS_NO_ZWRITE) == 0);

	if (diff & GLS_MASK_ATTRIBS)
	{
		int oldattribs = (glstate & GLS_MASK_ATTRIBS) >> GLS_ATTRIBS_SHIFT;
		int newattribs = (mask    & GLS_MASK_ATTRIBS) >> GLS_ATTRIBS_SHIFT;
		int i;

		if (force & GLS_MASK_ATTRIBS)
		{
			for (i = 0; i < GLS_ATTRIBS_MAXCOUNT; i++)
				if (i < newattribs)
					GL_EnableVertexAttribArrayFunc(i);
				else
					GL_DisableVertexAttribArrayFunc(i);
		}
		else
		{
			for (i = oldattribs; i < newattribs; i++)
				GL_EnableVertexAttribArrayFunc(i);
			for (i = newattribs; i < oldattribs; i++)
				GL_DisableVertexAttribArrayFunc(i);
		}
	}

	if (diff & GLS_MASK_INSTANCED_ATTRIBS)
	{
		int oldattribs = (glstate & GLS_MASK_INSTANCED_ATTRIBS) >> GLS_INSTANCED_ATTRIBS_SHIFT;
		int newattribs = (mask    & GLS_MASK_INSTANCED_ATTRIBS) >> GLS_INSTANCED_ATTRIBS_SHIFT;
		int i;

		if (force & GLS_MASK_INSTANCED_ATTRIBS)
		{
			for (i = 0; i < GLS_ATTRIBS_MAXCOUNT; i++)
				GL_VertexAttribDivisorFunc(i, i < newattribs);
		}
		else
		{
			for (i = oldattribs; i < newattribs; i++)
				GL_VertexAttribDivisorFunc(i, 1);
			for (i = newattribs; i < oldattribs; i++)
				GL_VertexAttribDivisorFunc(i, 0);
		}
	}

	glstate = mask;
}

/*
=============
GL_SetState
=============
*/
void GL_SetState (unsigned mask)
{
	GL_SetStateEx (mask, 0);
}

/*
=============
GL_ResetState
=============
*/
void GL_ResetState (void)
{
	GL_SetStateEx (GLS_DEFAULT_STATE, ~0u);
}

// QVR BEGIN: per-sample shading switchable (vr_gl_sample_shading) and off for the draws that ask
/*
=============
GL_SampleShading -- QVR

GL_SAMPLE_SHADING as Ironwail has it (on; its rate is vid_fsaamode's glMinSampleShading), unless vr_gl_sample_shading
is 0 (a probe, qlrz); off for the draws that ask (the particles, vr/vr_gfx_gl.cpp).
=============
*/
void GL_SampleShading (qboolean on)
{
	if (on && VR_GLSampleShading ())
		glEnable (GL_SAMPLE_SHADING);
	else
		glDisable (GL_SAMPLE_SHADING);
}

// QVR END
/*
===============
GL_SetupState -- johnfitz

does all the stuff from GL_Init that needs to be done every time a new GL render context is created
===============
*/
static void GL_SetupState (void)
{
	glClearColor (0.f, 0.f, 0.f, 0.f);
	if (gl_clipcontrol_able)
	{
		GL_ClipControlFunc (GL_LOWER_LEFT, GL_ZERO_TO_ONE);
		GL_ClearDepthfFunc (0.f); // QVR: the float form (ES has no other)
		glDepthFunc (GL_GEQUAL);
	}
	else
	{
		GL_ClearDepthfFunc (1.f); // QVR: was glClearDepth (1.f) (OpenGL ES has only glClearDepthf)
		glDepthFunc (GL_LEQUAL);
	}
	glFrontFace (GL_CW); //johnfitz -- glquake used CCW with backwards culling -- let's do it right
	VR_GLPolygonMode (GL_FILL); // QVR: none on ES
	GL_DepthRange (ZRANGE_FULL); //johnfitz -- moved here becuase gl_ztrick is gone.
	glEnable (GL_BLEND);
	if (!VR_GLESCompat ()) // QVR: always on in ES 3.x (no such switch there)
		glEnable (GL_TEXTURE_CUBE_MAP_SEAMLESS);
	GL_SampleShading (true); // QVR: (vr_gl_sample_shading)

	GL_ResetState ();
}

/*
===============
GL_Init
===============
*/
static void GL_Init (void)
{
	gl_vendor = (const char *) glGetString (GL_VENDOR);
	gl_renderer = (const char *) glGetString (GL_RENDERER);
	gl_version = (const char *) glGetString (GL_VERSION);
	glGetIntegerv (GL_NUM_EXTENSIONS, &gl_num_extensions);

	Con_SafePrintf ("GL_VENDOR:   %s\n", gl_vendor);
	Con_SafePrintf ("GL_RENDERER: %s\n", gl_renderer);
	Con_SafePrintf ("GL_VERSION:  %s\n", gl_version);
	// QVR BEGIN: the driver's limits a program can run out of (OpenGL ES may offer few storage blocks)
	{ // QVR: the driver's limits a program can run out of (OpenGL ES may offer few or no storage blocks to the vertex
	  // and fragment shaders; Intel's "Out of resource error" names none): here, in the run's system.txt and in the
	  // crash report; a failed link names them too (gl_shaders.c)
		char limits[640];
		GL_DescribeLimits (limits, sizeof (limits));
		Con_SafePrintf ("GL limits: %s\n", limits);
		VR_SetCrashGlLimits (limits);
		VR_LogsSystemLine (va ("GL limits: %s\n", limits));
	}
	VR_GLStartupVendor (gl_vendor, gl_renderer, gl_version); // QVR: breadcrumbs, AMD's workarounds (vr/vr_glsafe.cpp)
	VR_EyeCheckStart (gl_renderer, gl_version); // QVR: the way of drawing that gave this chip a picture (vr/vr_eyecheck.cpp)
	{
		char gpu[512];
		q_snprintf (gpu, sizeof (gpu), "%s | %s | GL %s", gl_vendor ? gl_vendor : "?", gl_renderer ? gl_renderer : "?", gl_version ? gl_version : "?");
		VR_SetCrashGpu (gpu); // QVR: the crash report's "GPU:" line
		VR_LogsSystemLine (va ("GPU: %s\n", gpu)); // QVR: the run's system.txt (vr/vr_runlogs.cpp)
		VR_LogsSystemLine (va ("GL safe mode: %s\n", VR_GLSafeDescribe ())); // QVR: (vr/vr_glsafe.cpp, decided at VID_Init)
	}
	// QVR END

// QVR BEGIN: an OpenGL ES context ("OpenGL ES 3.2 V@..."): ES 3.2 under the ES profile (VR_GLESCompat)
#ifdef __ANDROID__ // QVR: an OpenGL ES context ("OpenGL ES 3.2 V@..."): ES 3.2 under the ES profile (VR_GLESCompat)
	if (gl_version == NULL || sscanf(gl_version, "OpenGL ES %d.%d", &gl_version_major, &gl_version_minor) < 2)
	{
		gl_version_major = 0;
		gl_version_minor = 0;
	}
	gl_version_number = MAKE_GL_VERSION(gl_version_major, gl_version_minor);
	if (gl_version_number < MAKE_GL_VERSION(3, 2))
		Sys_Error("OpenGL ES 3.2 required, found %d.%d\n", gl_version_major, gl_version_minor);
#else
// QVR END
	if (gl_version == NULL || sscanf(gl_version, "%d.%d", &gl_version_major, &gl_version_minor) < 2)
	{
		gl_version_major = 0;
		gl_version_minor = 0;
	}
	gl_version_number = MAKE_GL_VERSION(gl_version_major, gl_version_minor);
	if (gl_version_number < MIN_GL_VERSION)
		Sys_Error("OpenGL " MIN_GL_VERSION_STR " required, found %d.%d\n", gl_version_major, gl_version_minor);
#endif // QVR: the ES context's version check (above)

	VR_GLStep ("GL functions and extensions (GL_CheckExtensions)"); // QVR
	GL_CheckExtensions ();
	VR_GLLimitsDecide (); // QVR (ssbo16): the storage limits, the features past them off (vr/vr_gllimits.cpp)
	GL_InstallFramebufferShadow (); // QVR
	VR_GLESInstallForms (); // QVR: -glescompat: the ES forms of calls ES lacks (vr/vr_glsafe.cpp)

	VR_GLStep ("vertex array, buffer alignments"); // QVR
	GL_GenVertexArraysFunc (1, &globalvao);
	GL_BindVertexArrayFunc (globalvao);
	GL_ObjectLabelFunc (GL_VERTEX_ARRAY, globalvao, -1, "global vao"); // QVR

	glGetIntegerv (GL_SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT, &ssbo_align);
	glGetIntegerv (GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT, &ubo_align);
	if (COM_CheckParm ("-tracecompat"))
	{
		// overalign SSBO/UBO offsets so that API traces captured on GPUs
		// with lower requirements can be played back on more restrictive ones
		ubo_align = q_max (ubo_align, 256);
		ssbo_align = q_max (ssbo_align, 256);
	}
	ssbo_align = q_max (ssbo_align, VR_GLTexelsAlign ()); // QVR: (vr/vr_gltexels.cpp: few storage blocks, the Quest 2's)
	--ssbo_align;
	--ubo_align;

#ifdef __APPLE__
	// ericw -- enable multi-threaded OpenGL, gives a decent FPS boost.
	// https://developer.apple.com/library/mac/technotes/tn2085/
	if (host_parms->numcpus > 1 &&
	    kCGLNoError != CGLEnable(CGLGetCurrentContext(), kCGLCEMPEngine))
	{
		Con_Warning ("Couldn't enable multi-threaded OpenGL");
	}
#endif

	//johnfitz -- intel video workarounds from Baker
	if (!strcmp(gl_vendor, "Intel"))
	{
		Con_SafePrintf ("Intel Display Adapter detected, enabling gl_clear\n");
		Cbuf_AddText ("gl_clear 1");
	}
	//johnfitz

	// QVR BEGIN: GL_KHR_parallel_shader_compile (or ARB's): the engine's shaders compiled and linked by the driver's threads,
	// as many as it likes, every status read at GL_CreateShaders' end (not after each)
	{
		qboolean khr = GL_FindExtension ("GL_KHR_parallel_shader_compile");
		if (COM_CheckParm ("-noparallelshaders")) // QVR: tests: the drivers without it (one program at a time)
			Con_SafePrintf ("-noparallelshaders: the driver's parallel shader compile not used\n");
		else if (khr || GL_FindExtension ("GL_ARB_parallel_shader_compile"))
		{
			void (APIENTRY *maxthreads) (GLuint count) = (void (APIENTRY *) (GLuint)) SDL_GL_GetProcAddress (khr ? "glMaxShaderCompilerThreadsKHR" : "glMaxShaderCompilerThreadsARB");
			if (maxthreads)
			{
				maxthreads (0xFFFFFFFFu);
				gl_parallel_compile_able = true;
			}
		}
	}
	if (GL_ShadersAsyncOn ()) // QVR: queued: made over the loading panel's frames (GL_ShadersPump; QUEST_OPTIMISATIONS.md 6zi)
		VR_TIMED ("shaders and VR programs queued (GL_CreateShadersAsync)", GL_CreateShadersAsync (true));
	else
	{
		VR_TIMED ("shaders compiled and linked (GL_CreateShaders)", GL_CreateShaders ()); // QVR: start-up timing (vr_startup_times)
		VR_TIMED ("VR programs compiled and linked (VR_PrecompilePrograms)", VR_PrecompilePrograms ()); // QVR: none at a first draw in play
	}
	VR_GLStep ("framebuffers (GL_CreateFrameBuffers)"); // QVR: breadcrumbs (vr/vr_glsafe.cpp)
	// QVR END
	GL_CreateFrameBuffers ();
	VR_GLStep ("light tiles (GLLight_CreateResources)"); // QVR: the start-up's GL steps logged (VR_GLStep)
	GLLight_CreateResources ();
	VR_GLStep ("palette (GLPalette_CreateResources)"); // QVR: the start-up's GL steps logged (VR_GLStep)
	GLPalette_CreateResources ();

	GL_ClearBufferBindings ();
	VR_GLStep ("frame resources (GL_CreateFrameResources: %s buffers)", gl_buffer_storage_able ? "persistent mapped" : "plain"); // QVR: the start-up's GL steps logged (VR_GLStep)
	GL_CreateFrameResources ();
	VR_GLStep ("GL_Init done"); // QVR: the start-up's GL steps logged (VR_GLStep)
}

/*
=================
GL_BeginRendering -- sets values of glx, gly, glwidth, glheight
=================
*/
void GL_BeginRendering (int *x, int *y, int *width, int *height)
{
	if (vid.resized)
	{
		vid.resized = false;
		vid.recalc_refdef = true;
		VID_TellCore (); // QVR
		if (vid_saveresize.value)
		{
			qboolean was_locked = vid_locked;
			vid_locked = true; // avoid "vid_width will be applied after a vid_restart" spam
			Cvar_SetValueQuick (&vid_width, vid.width);
			Cvar_SetValueQuick (&vid_height, vid.height);
			vid_locked = was_locked;
		}
		VID_RecalcInterfaceSize ();
		GL_DeleteFrameBuffers ();
		GL_CreateFrameBuffers ();
	}
	GL_RefreshFrameBuffers (); // QVR

	*x = *y = 0;
	*width = vid.width;
	*height = vid.height;

	// reset state/bindings, just in case some other process
	// injects code that makes changes without cleaning up
	GL_ResetState ();
	GL_ClearBindings ();
	GL_ClearBufferBindings ();
	GL_ClearCachedProgram ();

	VR_TracyBegin ("frame resources, palette, texture settings", 0); // QVR: (profiling builds)
	GL_AcquireFrameResources ();
	VR_TracyBegin ("palette table", 0); // QVR: (profiling builds)
	GLPalette_UpdateLookupTable ();
	VR_TracyEnd (); // QVR
	VR_TracyBegin ("texture settings", 0); // QVR: (profiling builds)
	TexMgr_ApplySettings ();
	VR_TracyEnd (); // QVR
	VR_FlatHdrFrame (); // QVR: flat-screen HDR output's choice for this frame and its float target (vr/vr_flathdr.cpp)
	VR_TracyEnd (); // QVR

	GL_BindFramebufferFunc (GL_FRAMEBUFFER, GL_NeedsPostprocess () ? framebufs.composite.fbo : 0);
}

// QVR BEGIN: the window's vsync interval for the D3D12 bridge's present (VR_ReflexPresent)
/*
=================
VID_PresentInterval -- QVR

The window's vsync interval for a present through the D3D12 bridge (VR_ReflexPresent): vid_vsync's, 0 in VR.
=================
*/
static int VID_PresentInterval (void)
{
	int interval = (int) vid_vsync.value;
	VR_SwapIntervalOverride (&interval);
	return interval;
}

// QVR END
/*
=================
GL_EndRendering
=================
*/
void GL_EndRendering (void)
{
	if (!framebufs.token) // QVR: Android with VR running: no window image (VR_NoWindow, vr/vr_main.cpp)
		GL_PostProcess ();
	GL_ReleaseFrameResources ();

	if (!scr_skipupdate)
		// QVR BEGIN: the flat-screen tools' windows (the Rig Studio), last (vr/vr_imgui.cpp)
		VR_ImGuiRender (); // QVR: the flat-screen tools' windows (the Rig Studio), last (vr/vr_imgui.cpp)
	VR_FlatHdrResolve (); // QVR: flat-screen HDR output: the float target's SDR picture into the back buffer (vr/vr_flathdr.cpp)
	vid_lastpresented = false; // QVR: in the back buffer, until swapped (scr_skipupdate's frame too: VID_ReadLastFrame)
	if (!scr_skipupdate)
		VR_FrameDrawn (); // QVR: vr_screenshot_frames

	VR_GLFrame (); // QVR: the start-up's breadcrumbs (vr/vr_glsafe.cpp)
	if (!scr_skipupdate) // QVR
		// QVR END
	{
		// QVR BEGIN: unpaced test frames present only now and then
		vid_framesdrawn++;
	}
	if (!scr_skipupdate && !VR_SkipSwap ()) // QVR: unpaced test frames present only now and then
	{
		const double swapstart = Sys_DoubleTime (); // QVR: the swap's time (VR_MirrorPresented)
		if (!VR_ReflexPresent (VID_PresentInterval ())) // QVR: NVIDIA Reflex: through the D3D12 bridge (GL's back buffer, never swapped, keeps the frame)
		{
			VID_ShowPicture (); // QVR
			vid_lastpresented = true; // QVR
		}
		VR_MirrorPresented (swapstart); // QVR
		VR_RenderDocPresented (); // QVR: the frame boundary RenderDoc sees
		// QVR END
	}
	VID_EndCoreFrame (); // QVR
}


#include "vr/iw/gl_vidsdl_loading.c" // QVR: the loading panel's frames in the window (vr/vr_shaderload.cpp) (moved out as it was)
void	VID_Shutdown (void)
{
	if (vid_initialized)
	{
		VID_FreeMouseCursors();
		VR_TracyGLShutdown(); // QVR: Tracy's GPU zones shut down
		// QVR BEGIN: the core before its window
		if (vid_corestarted)
			qvk_shutdown ();
		vid_corestarted = false;
		// QVR END
		SDL_GL_DeleteContext(gl_context);
		gl_context = NULL;
		SDL_DestroyWindow(draw_context);
		draw_context = NULL;
		SDL_QuitSubSystem(SDL_INIT_VIDEO);
		draw_context = NULL;
		gl_context = NULL;
		PL_VID_Shutdown();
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
	qboolean	fullscreen;
	cmd_function_t	*cmd;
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
		"gl_texture_anisotropy",
		"gl_compress_textures",
		"r_softemu_metric",
		"scr_pixelaspect",
		// QVR BEGIN: GL safe mode, decided before the window opens (vr/vr_glsafe.cpp)
		"vr_glsafe", // QVR: GL safe mode, decided before the window opens (vr/vr_glsafe.cpp)
		"vr_diagnostics", // QVR: diagnostics mode, from before the window (vr/vr_diagnostics.cpp)
		"vr_gl_workarounds",
		"vr_program_cache", // QVR: the GL programs' binaries, used by GL_CreateShaders (vr/vr_diskcache.cpp)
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

	Cvar_RegisterVariable (&gl_compress_textures);
	Cvar_SetCallback (&gl_compress_textures, TexMgr_CompressTextures_f);

	Cvar_RegisterVariable (&r_softemu_metric);

	Cvar_RegisterVariable (&scr_pixelaspect);
	Cvar_SetCallback (&scr_pixelaspect, SCR_PixelAspect_f);

	Cmd_AddCommand ("vid_unlock", VID_Unlock); //johnfitz
	Cmd_AddCommand ("vid_restart", VID_Restart); //johnfitz
	Cmd_AddCommand ("vid_test", VID_Test); //johnfitz
	Cmd_AddCommand ("vid_describecurrentmode", VID_DescribeCurrentMode_f);
	Cmd_AddCommand ("vid_describemodes", VID_DescribeModes_f);
	Cmd_AddCommand ("vr_shader_reload", GL_ReloadShaders_f); // QVR: tests (gl_shaders.c)
	Cmd_AddCommand ("vr_shader_reload_queued", GL_ReloadShadersQueued_f); // QVR: the loading panel (gl_shaders.c; Debug > Profiling and Memory)

	putenv (vid_center);	/* SDL_putenv is problematic in versions <= 1.2.9 */

// QVR BEGIN: the OpenXR runtime may need SDL on X11 with GLX (SteamVR: vr/vr_xr_runtime.hpp)
#ifndef _WIN32
	// QVR: the OpenXR runtime may need SDL on X11 with GLX (SteamVR: vr/vr_xr_runtime.hpp, beforeVideoInit): the
	// config's runtime settings first (and the runtime test environment's, from the command line: TESTING.md).
	{
		const char *vr_vars[] = {"vr_xr_runtime", "vr_xr_runtime_json", "vr_xr_runtime_fallback", "vr_xr_test",
			"vr_xr_test_runtimes", "vr_xr_test_active", "vr_xr_test_processes", "vr_xr_debug"};
		if (CFG_OpenConfig(CONFIG_NAME) == 0 || CFG_OpenConfig("config.cfg") == 0)
		{
			CFG_ReadCvars(vr_vars, Q_COUNTOF(vr_vars));
			CFG_CloseConfig();
		}
		CFG_ReadCvarOverrides(vr_vars, Q_COUNTOF(vr_vars));
		VR_BeforeVideoInit ();
	}
#endif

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
	VR_GLStartupBegin (); // QVR: the last start's gl_startup.log read, this one's begun, safe mode decided

	VID_InitModelist();
	VID_InitMouseCursors();

	width = (int)vid_width.value;
	height = (int)vid_height.value;
	refreshrate = (int)vid_refreshrate.value;
	fullscreen = (int)vid_fullscreen.value;
	fsaa = (int)vid_fsaa.value;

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

	p = COM_CheckParm ("-fsaa");
	if (p && p < com_argc-1)
		fsaa = atoi(com_argv[p+1]);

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

	VR_GLStep ("window and GL 4.3 core context (VID_SetMode %dx%d, fullscreen %d)", width, height, fullscreen); // QVR
	VID_SetMode (width, height, refreshrate, fullscreen);
	VR_GLStep ("vsync (VID_ApplyVSync)"); // QVR
	VID_ApplyVSync ();

	PL_SetWindowIcon(draw_context); // QVR: pass the window directly

	GL_Init ();
	VR_GLStep ("GL state (GL_SetupState)"); // QVR
	GL_SetupState ();
	cmd = Cmd_AddCommand ("gl_info", GL_Info_f); //johnfitz
	if (cmd)
		cmd->completion = GL_Info_Completion_f;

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
	// disabling the fast path completely because SDL_SetWindowFullscreen was changing
	// the window size on SDL2/WinXP and we weren't set up to handle it. --ericw
	//
	// TODO: Clear out the dead code, reinstate the fast path using SDL_SetWindowFullscreen
	// inside VID_SetMode, check window size to fix WinXP issue. This will
	// keep all the mode changing code in one place.
	static qboolean vid_toggle_works = false;
	qboolean toggleWorked;
	Uint32 flags = 0;

	S_ClearBuffer ();

	if (!vid_toggle_works)
		goto vrestart;

	if (!VID_GetFullscreen()) {
		flags = vid_desktopfullscreen.value ? SDL_WINDOW_FULLSCREEN_DESKTOP : SDL_WINDOW_FULLSCREEN;
	}

	toggleWorked = SDL_SetWindowFullscreen(draw_context, flags) == 0;

	if (toggleWorked)
	{
		Sbar_Changed ();	// Sbar seems to need refreshing

		modestate = VID_GetFullscreen() ? MS_FULLSCREEN : MS_WINDOWED;

		VID_SyncCvars();

		// update mouse grab
		if (key_dest == key_console)
			IN_DeactivateForConsole();
		else if (key_dest == key_menu)
			IN_DeactivateForMenu();
	}
	else
	{
		vid_toggle_works = false;
		Con_DPrintf ("SDL_WM_ToggleFullScreen failed, attempting VID_Restart\n");
	vrestart:
		Cvar_SetQuick (&vid_fullscreen, VID_GetFullscreen() ? "0" : "1");
		Cbuf_AddText ("vid_restart\n");
	}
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
