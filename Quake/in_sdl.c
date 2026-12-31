/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2005 John Fitzgibbons and others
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

gyro related code is based on
https://github.com/yquake2/yquake2/blob/master/src/client/input/sdl.c

*/

// QVR BEGIN: includes (includes rounds: explicit lists, quakedef.h split)
#include "q_stdinc.h"
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "vr/vr_host_status.h"
#include "console.h"
#include "wad.h"
#include "vid.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "vr/vr_textedit.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "glquake.h"
#include "host.h"
#include "filelist.h"
#include "vr/vr_api_host.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_phys.h"
#include "vr/vr_api_client.h"
#include "cvar_type.h"
// QVR END
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#else
#include "SDL.h"
#endif

extern cvar_t ui_mouse;
extern cvar_t language;

static qboolean windowhasfocus = true;	//just in case sdl fails to tell us... -- seat-shared: the window's
static textmode_t textmode = TEXTMODE_OFF;	// QVR: seat-shared: the window's text input (the console and menus': one, phase 9)
static keydevice_t lastactivetype = KD_NONE;	// QVR: seat-shared: the menus' button glyphs (one menu, phase 9)
// QVR BEGIN: nameicons: each seat's own last device (a pad's use in the pad's seat; the keyboard's and the mouse's in the
// desk seat), for its control scheme (IN_SeatUsesGamepad: the player markers' icons, vr/vr_playerscheme.cpp)
static keydevice_t seatlastactive[MAX_SPLITSEATS];	// QVR: seat-shared: by seat

static void IN_NoteActive (keydevice_t type, int seat)
{
	lastactivetype = type;
	if (seat >= 0 && seat < MAX_SPLITSEATS)
		seatlastactive[seat] = type;
}
// QVR END

static cvar_t in_debugkeys = {"in_debugkeys", "0", CVAR_NONE};

#ifdef __APPLE__
/* Mouse acceleration needs to be disabled on OS X */
#define MACOS_X_ACCELERATION_HACK
#endif

#ifdef MACOS_X_ACCELERATION_HACK
#include <IOKit/IOTypes.h>
#include <IOKit/hidsystem/IOHIDLib.h>
#include <IOKit/hidsystem/IOHIDParameter.h>
#include <IOKit/hidsystem/event_status_driver.h>
#endif

// the gamepad alt modifier button is pressed
// => K_x_BTN turns into K_x_BTN_ALT
// QVR: splitscreen: a seat's (seatkeys_t altmodifier)

// SDL2 Game Controller cvars
cvar_t	joy_deadzone_look = { "joy_deadzone_look", "0.175", CVAR_ARCHIVE };
cvar_t	joy_deadzone_move = { "joy_deadzone_move", "0.175", CVAR_ARCHIVE };
cvar_t	joy_outer_threshold_look = { "joy_outer_threshold_look", "0.02", CVAR_ARCHIVE };
cvar_t	joy_outer_threshold_move = { "joy_outer_threshold_move", "0.02", CVAR_ARCHIVE };
cvar_t	joy_deadzone_trigger = { "joy_deadzone_trigger", "0.2", CVAR_ARCHIVE };
cvar_t	joy_sensitivity_yaw = { "joy_sensitivity_yaw", "240", CVAR_ARCHIVE|CVAR_SEATPREF }; // QVR: (splitopts: each player's)
cvar_t	joy_sensitivity_pitch = { "joy_sensitivity_pitch", "130", CVAR_ARCHIVE|CVAR_SEATPREF };
cvar_t	joy_invert = { "joy_invert", "0", CVAR_ARCHIVE|CVAR_SEATPREF };
cvar_t	joy_exponent = { "joy_exponent", "2", CVAR_ARCHIVE };
cvar_t	joy_exponent_move = { "joy_exponent_move", "2", CVAR_ARCHIVE };
cvar_t	joy_swapmovelook = { "joy_swapmovelook", "0", CVAR_ARCHIVE };
cvar_t	joy_flick = { "joy_flick", "0", CVAR_ARCHIVE };
cvar_t	joy_flick_time = { "joy_flick_time", "0.125", CVAR_ARCHIVE };
cvar_t	joy_flick_recenter = { "joy_flick_recenter", "0.0", CVAR_ARCHIVE };
cvar_t	joy_flick_deadzone = { "joy_flick_deadzone", "0.9", CVAR_ARCHIVE };
cvar_t	joy_flick_noise_thresh = { "joy_flick_noise_thresh", "2.0", CVAR_ARCHIVE };
cvar_t	joy_flick_adjust_speed = { "joy_flick_adjust_speed", "30.0", CVAR_ARCHIVE };
cvar_t	joy_rumble = { "joy_rumble", "0.3", CVAR_ARCHIVE };
cvar_t	joy_device = { "joy_device", "0", CVAR_ARCHIVE };
cvar_t	joy_always_active = { "joy_always_active", "0", CVAR_ARCHIVE };

cvar_t gyro_enable = {"gyro_enable", "1", CVAR_ARCHIVE};
cvar_t gyro_mode = {"gyro_mode", "2", CVAR_ARCHIVE}; // 2 = GYRO_BUTTON_DISABLES (see gyromode_t)
cvar_t gyro_turning_axis = {"gyro_turning_axis", "0", CVAR_ARCHIVE};

cvar_t gyro_yawsensitivity = {"gyro_yawsensitivity", "2.5", CVAR_ARCHIVE};
cvar_t gyro_pitchsensitivity= {"gyro_pitchsensitivity", "2.5", CVAR_ARCHIVE};

cvar_t gyro_calibration_x = {"gyro_calibration_x", "0", CVAR_ARCHIVE};
cvar_t gyro_calibration_y = {"gyro_calibration_y", "0", CVAR_ARCHIVE};
cvar_t gyro_calibration_z = {"gyro_calibration_z", "0", CVAR_ARCHIVE};

cvar_t gyro_noise_thresh = {"gyro_noise_thresh", "1.5", CVAR_ARCHIVE};

// QVR BEGIN: splitscreen: up to four pads, each its own state (joypad_t); was joy_active_*, gyro_*, flick (pad 0's)
typedef struct joyaxis_s
{
	float x;
	float y;
} joyaxis_t;

typedef struct joy_buttonstate_s
{
	qboolean buttondown[SDL_CONTROLLER_BUTTON_MAX];
} joybuttonstate_t;

typedef struct axisstate_s
{
	float axisvalue[SDL_CONTROLLER_AXIS_MAX]; // normalized to +-1
} joyaxisstate_t;

typedef struct joyflick_s
{
	float	yaw;
	float	pitch;
	float	yaw_delta;
	float	prev_lerp_frac;
	float	prev_angle;
	float	prev_scale;
} joyflick_t;

// QVR: splitscreen (docs/vr-port/SPLITSCREEN.md, phase 2): up to four game controllers open at once, each driving a
// seat (Ironwail opened one: the joy_active_* globals, now pad 0's fields). Pad 0 is the controller Ironwail would
// use (joy_device, IN_UseNextGamepad: chosen as before); pads 1-3 are the others plugged in. The keyboard and mouse
// are always seat 0's; controllers join as the seats after it (IN_PadSeat): with one seat in play pad 0 drives seat
// 0, exactly as before, and the other pads are open but drive nothing.
typedef struct joypad_s
{
	SDL_GameController	*controller;	// NULL: no controller here (a mock pad has none either)
	SDL_JoystickID		instanceid;
	int					device;			// its SDL device index, -1: none
	gamepadtype_t		type;
	char				name[256];		// (SDL_GameControllerName returns NULL once unplugged)
	qboolean			has_rumble;
	qboolean			gyro_present;
	joybuttonstate_t	buttonstate;
	joyaxisstate_t		axisstate;
	double				buttontimer[SDL_CONTROLLER_BUTTON_MAX];
	double				emulatedkeytimer[6];
	double				scrolltimer;	// the look stick scrolling the console
	float				gyro_yaw, gyro_pitch, gyro_raw_mag;
	float				gyro_center_frac, gyro_center_amount;
	joyflick_t			flick;
	int					seat;			// the seat it drove at its last poll (-1: none): let go of there when that changes
	qboolean			mock;			// vr_seat_test's pad: its buttons and sticks from IN_MockPad*, no controller
	joybuttonstate_t	mockbuttons;
	joyaxisstate_t		mockaxes;
	qboolean			unseated;		// split11: it left its seat: drives none, its Start or A joins (IN_PadSetUnseated)
	qboolean			joinheld;		// ... its Start or A held at the last look (a press joins once)
	qboolean			heldover[SDL_CONTROLLER_BUTTON_MAX];	// QVR: pressed while the game waited for SteamVR: up for the game till let go (IN_HoldOverPads)
	qboolean			heldtrigger[2];		// QVR: ... the same for the left and right triggers (released for the game till let go)
	float				cursorfrac[2];	// split11: the look stick's motion of a flat-play cursor not yet a whole count
} joypad_t;

#define MAX_JOYPADS 4
static joypad_t joy_pads[MAX_JOYPADS] = // QVR: seat-shared: the controllers open, each driving the seat IN_PadSeat names
{
	{NULL, -1, -1}, {NULL, -1, -1}, {NULL, -1, -1}, {NULL, -1, -1}
};
#define joy_primary (&joy_pads[0])
static void IN_PadKeepAsRead (joypad_t *pad); // QVR: splitscreen (below)
// QVR END

static qboolean	no_mouse = false; // QVR: seat-shared: the system's mouse (-nomouse)

static const int buttonremap[] =
{
	K_MOUSE1,	/* left button		*/
	K_MOUSE3,	/* middle button	*/
	K_MOUSE2,	/* right button		*/
	K_MOUSE4,	/* back button		*/
	K_MOUSE5	/* forward button	*/
};

// QVR: the mouse's motion since the last move is seat 0's (seatkeys_t mouse_dx, mouse_dy: was total_dx, total_dy);
// the gyro's readings, centring and the flick stick are each pad's (joypad_t).

// used for gyro calibration
#define GYRO_CALIBRATION_SAMPLES	300
static float gyro_accum[3] = {0.f, 0.f, 0.f};	// QVR: seat-shared: the calibration's (pad 0's: the Options menu's gamepad)
static unsigned int updates_countdown = 0;		// QVR: seat-shared: the calibration's

// QVR BEGIN: splitscreen: the pads' seats (IN_PadSeat, IN_SeatPad); the flick state per pad
// split11: pad k left its seat in the local multiplayer game running now (IN_PadSetUnseated): it drives no seat
static qboolean IN_PadIsUnseated (int k)
{
	return joy_pads[k].unseated && VR_HostsWorld () && VR_HostCapacity () > 1 && !cls.demoplayback;
}

static void IN_ResetFlickState (joypad_t *pad)
{
	memset (&pad->flick, 0, sizeof (pad->flick));
}

/*
================
IN_PadSeat -- QVR (splitscreen)

The seat pad k drives, -1 none. Seat 0 is the keyboard and mouse; a pad that joined seat 1-3 drives it, and the
lowest pad slot no seat has drives seat 0 (the keyboard player's own pad: with one seat, pad 0, as before).
================
*/
int IN_PadSeat (int k)
{
	int s, j;

	if (k < 0 || k >= MAX_JOYPADS || (!joy_pads[k].controller && !joy_pads[k].mock))
		return -1;
	// QVR: splitscreen (phase 6): a pad that joined seat 1-3 drives it (seat_join); the lowest pad slot no seat has
	// drives seat 0 with the keyboard and mouse (one seat: pad 0, as before)
	for (s = 1; s < CL_SeatCount (); s++)
		if (CL_SeatPlays (s) && CL_SeatPad (s) == k)
			return s;
	for (j = 0; j < MAX_JOYPADS; j++)
	{
		if (IN_PadIsUnseated (j)) // split11: a pad that left its seat is no spare of seat 0's (its Start or A joins)
			continue;
		for (s = 1; s < CL_SeatCount () && !(CL_SeatPlays (s) && CL_SeatPad (s) == j); s++)
			;
		if (s == CL_SeatCount ())
			break;
	}
	return k == j ? CL_SeatDesk () : -1; // (mixedseats: the desk seat's beside a headset)
}

void IN_PadSetUnseated (int k, qboolean unseated)
{
	if (k >= 0 && k < MAX_JOYPADS)
	{
		joy_pads[k].unseated = unseated;
		joy_pads[k].joinheld = true; // (the press that left, or joined, is no join: a fresh press is)
	}
}

// the pad driving a seat (NULL: none)
static joypad_t *IN_SeatPad (int seat)
{
	int k;

	for (k = 0; k < MAX_JOYPADS; k++)
		if (IN_PadSeat (k) == seat)
			return &joy_pads[k];
	return NULL;
}

static int IN_PadIndex (const joypad_t *pad)
{
	return (int) (pad - joy_pads);
}
// QVR END

static int SDLCALL IN_FilterMouseEvents (const SDL_Event *event)
{
	switch (event->type)
	{
	case SDL_MOUSEMOTION:
	// case SDL_MOUSEBUTTONDOWN:
	// case SDL_MOUSEBUTTONUP:
		if (key_dest == key_menu && VR_MenuSeat () == CL_SeatDesk ()) // QVR: (splitopts: the mouse is seat 1's -- mixedseats: the desk seat's; a seat 2-4's menu has its pad)
		{
			VR_MenuPadHide (); // QVR: the gamepad's menu cursor hidden (padflat)
			M_Mousemove (event->motion.x, event->motion.y);
		} // QVR: the gamepad cursor hidden (padflat)
		else if (key_dest == key_console)
			Con_Mousemove (event->motion.x, event->motion.y);
		return 0;
	}

	return 1;
}

static int SDLCALL IN_SDL2_FilterMouseEvents (void *userdata, SDL_Event *event)
{
	return IN_FilterMouseEvents (event);
}

void IN_ShowCursor (void)
{
	VID_SetMouseCursor (MOUSECURSOR_DEFAULT);

	if (!SDL_GetRelativeMouseMode ())
		return;
	if (SDL_SetRelativeMouseMode (SDL_FALSE) != 0)
		Con_Printf ("WARNING: could not disable relative mouse mode (%s).\n", SDL_GetError ());

	if (!ui_mouse.value)
	{
		SDL_Window *window = (SDL_Window *) VID_GetWindow ();
		int width, height;
		SDL_GetWindowSize (window, &width, &height);
		SDL_WarpMouseInWindow (window, width/2, height/2);
	}
}

void IN_HideCursor (void)
{
#ifdef __APPLE__
	{
		// Work around https://github.com/sezero/quakespasm/issues/48
		int width, height;
		SDL_GetWindowSize((SDL_Window*) VID_GetWindow(), &width, &height);
		SDL_WarpMouseInWindow((SDL_Window*) VID_GetWindow(), width / 2, height / 2);
	}
#endif
	if (SDL_SetRelativeMouseMode(SDL_TRUE) != 0)
		Con_Printf("WARNING: could not enable relative mouse mode (%s).\n", SDL_GetError());
}

static void IN_BeginIgnoringMouseEvents(void)
{
	SDL_EventFilter currentFilter = NULL;
	void *currentUserdata = NULL;
	SDL_GetEventFilter(&currentFilter, &currentUserdata);
	if (currentFilter != IN_SDL2_FilterMouseEvents)
		SDL_SetEventFilter(IN_SDL2_FilterMouseEvents, NULL);
}

static void IN_EndIgnoringMouseEvents(void)
{
	SDL_EventFilter currentFilter;
	void *currentUserdata;
	if (SDL_GetEventFilter(&currentFilter, &currentUserdata) == SDL_TRUE)
		SDL_SetEventFilter(NULL, NULL);
}

#ifdef MACOS_X_ACCELERATION_HACK
static cvar_t in_disablemacosxmouseaccel = {"in_disablemacosxmouseaccel", "1", CVAR_ARCHIVE};
static double originalMouseSpeed = -1.0;

static io_connect_t IN_GetIOHandle(void)
{
	io_connect_t iohandle = MACH_PORT_NULL;
	io_service_t iohidsystem = MACH_PORT_NULL;
	mach_port_t masterport;
	kern_return_t status;

	status = IOMasterPort(MACH_PORT_NULL, &masterport);
	if (status != KERN_SUCCESS)
		return 0;

	iohidsystem = IORegistryEntryFromPath(masterport, kIOServicePlane ":/IOResources/IOHIDSystem");
	if (!iohidsystem)
		return 0;

	status = IOServiceOpen(iohidsystem, mach_task_self(), kIOHIDParamConnectType, &iohandle);
	IOObjectRelease(iohidsystem);

	return iohandle;
}

static void IN_DisableOSXMouseAccel (void)
{
	io_connect_t mouseDev = IN_GetIOHandle();
	if (mouseDev != 0)
	{
		if (IOHIDGetAccelerationWithKey(mouseDev, CFSTR(kIOHIDMouseAccelerationType), &originalMouseSpeed) == kIOReturnSuccess)
		{
			if (IOHIDSetAccelerationWithKey(mouseDev, CFSTR(kIOHIDMouseAccelerationType), -1.0) != kIOReturnSuccess)
			{
				Cvar_Set("in_disablemacosxmouseaccel", "0");
				Con_Printf("WARNING: Could not disable mouse acceleration (failed at IOHIDSetAccelerationWithKey).\n");
			}
		}
		else
		{
			Cvar_Set("in_disablemacosxmouseaccel", "0");
			Con_Printf("WARNING: Could not disable mouse acceleration (failed at IOHIDGetAccelerationWithKey).\n");
		}
		IOServiceClose(mouseDev);
	}
	else
	{
		Cvar_Set("in_disablemacosxmouseaccel", "0");
		Con_Printf("WARNING: Could not disable mouse acceleration (failed at IO_GetIOHandle).\n");
	}
}

static void IN_ReenableOSXMouseAccel (void)
{
	io_connect_t mouseDev = IN_GetIOHandle();
	if (mouseDev != 0)
	{
		if (IOHIDSetAccelerationWithKey(mouseDev, CFSTR(kIOHIDMouseAccelerationType), originalMouseSpeed) != kIOReturnSuccess)
			Con_Printf("WARNING: Could not re-enable mouse acceleration (failed at IOHIDSetAccelerationWithKey).\n");
		IOServiceClose(mouseDev);
	}
	else
	{
		Con_Printf("WARNING: Could not re-enable mouse acceleration (failed at IO_GetIOHandle).\n");
	}
	originalMouseSpeed = -1;
}
#endif /* MACOS_X_ACCELERATION_HACK */


void IN_Activate (void)
{
	if (no_mouse)
		return;

#ifdef MACOS_X_ACCELERATION_HACK
	/* Save the status of mouse acceleration */
	if (originalMouseSpeed == -1 && in_disablemacosxmouseaccel.value)
		IN_DisableOSXMouseAccel();
#endif

	IN_HideCursor();
	IN_EndIgnoringMouseEvents();

	Key_SeatOf (CL_SeatDesk ())->mouse_dx = 0; // QVR: the mouse is seat 0's (mixedseats: the desk seat's)
	Key_SeatOf (CL_SeatDesk ())->mouse_dy = 0;
}

void IN_Deactivate (qboolean free_cursor)
{
	if (no_mouse)
		return;

#ifdef MACOS_X_ACCELERATION_HACK
	if (originalMouseSpeed != -1)
		IN_ReenableOSXMouseAccel();
#endif

	if (free_cursor)
		IN_ShowCursor();
	else
		IN_HideCursor();

	/* discard all mouse events when input is deactivated */
	IN_BeginIgnoringMouseEvents();
}

void IN_DeactivateForConsole (void)
{
	IN_Deactivate(true);
}

void IN_DeactivateForMenu (void)
{
	IN_Deactivate(modestate == MS_WINDOWED || ui_mouse.value);
}

// QVR BEGIN: release the disconnected controller before reassigning its seat
static void IN_PadEmit (joypad_t *, const joybuttonstate_t *, const joyaxisstate_t *);

// Release in the old seat while its key history still exists.
static void IN_ReleasePad (joypad_t *pad)
{
	if (pad->seat >= 0)
	{
		const joybuttonstate_t buttons = {0};
		const joyaxisstate_t axes = {0};
		const int prev = CL_SeatSet (pad->seat);
		IN_PadEmit (pad, &buttons, &axes);
		CL_SeatSet (prev);
	}
}
// QVR END
// QVR BEGIN: splitscreen: a pad closed (was IN_UseController's close of the one pad)
static void IN_ClosePad (joypad_t *pad)
{
	if (pad->controller)
	{
		IN_ReleasePad (pad);
#if SDL_VERSION_ATLEAST (2, 0, 9)
		if (pad->has_rumble)
			SDL_GameControllerRumble (pad->controller, 0, 0, 100);
#if SDL_VERSION_ATLEAST(2, 0, 14)
		if (SDL_GameControllerHasLED (pad->controller))
			SDL_GameControllerSetLED (pad->controller, 0, 0, 0);
#endif // SDL_VERSION_ATLEAST (2, 0, 14)
#endif // SDL_VERSION_ATLEAST (2, 0, 9)
		SDL_GameControllerClose (pad->controller);
	}
	memset (pad, 0, sizeof (*pad));
	pad->instanceid = -1;
	pad->device = -1;
	pad->type = GAMEPAD_NONE;
}
// QVR END

// QVR BEGIN: splitscreen: the pad of an instance; a controller opened into any pad (was IN_UseController's open)
// QVR: the pad holding a controller instance (NULL: none)
static joypad_t *IN_PadForInstance (SDL_JoystickID id)
{
	int k;

	for (k = 0; k < MAX_JOYPADS; k++)
		if (joy_pads[k].controller && joy_pads[k].instanceid == id)
			return &joy_pads[k];
	return NULL;
}

// QVR: a controller opened into a pad (Ironwail's IN_UseController's opening, for any pad)
static qboolean IN_OpenPad (joypad_t *pad, int device_index)
{
	SDL_GameController *gamecontroller;
	const char *controllername;
// QVR END

	gamecontroller = SDL_GameControllerOpen (device_index);
	if (!gamecontroller)
	{
		Con_Warning ("couldn't open gamepad device %d\n", device_index);
		return false;
	}

	controllername = SDL_GameControllerName (gamecontroller);
	if (!controllername)
		controllername = "[Unknown gamepad]";
	// QVR BEGIN: splitscreen: the other pads' names
	if (pad == joy_primary)
		Con_Printf ("Using gamepad: %s\n", controllername);
	else
		Con_Printf ("Gamepad %d (splitscreen): %s\n", IN_PadIndex (pad) + 1, controllername);
	// QVR END

	// QVR BEGIN: splitscreen: the pad's
	IN_ClosePad (pad);
	pad->controller = gamecontroller;
	pad->instanceid = SDL_JoystickInstanceID (SDL_GameControllerGetJoystick (gamecontroller));
	pad->device = device_index;
	// QVR END
	// Save controller name so we can print it when unplugged (SDL_GameControllerName would return NULL)
	q_strlcpy (pad->name, controllername, sizeof (pad->name)); // QVR: splitscreen: the pad's

	// Save controller family so we can show more appropriate button names
#if SDL_VERSION_ATLEAST(2, 0, 12)
	switch (SDL_GameControllerGetType (pad->controller)) // QVR: splitscreen: the pad's
	{
	default:
	case SDL_CONTROLLER_TYPE_XBOX360:
	case SDL_CONTROLLER_TYPE_XBOXONE:
		pad->type = GAMEPAD_XBOX; // QVR: splitscreen: the pad's
		break;

	case SDL_CONTROLLER_TYPE_PS3:
	case SDL_CONTROLLER_TYPE_PS4:
	case SDL_CONTROLLER_TYPE_PS5:
		pad->type = GAMEPAD_PLAYSTATION; // QVR: splitscreen: the pad's
		break;

	case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO:
#if SDL_VERSION_ATLEAST(2, 24, 0)
	case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
	case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
	case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
#endif // SDL_VERSION_ATLEAST(2, 24, 0)
		pad->type = GAMEPAD_NINTENDO; // QVR: splitscreen: the pad's
		break;
	}
#else
	// No controller type info (old SDL headers), assume Xbox-compatible
	pad->type = GAMEPAD_XBOX; // QVR: splitscreen: the pad's
#endif // SDL_VERSION_ATLEAST(2, 0, 12)

#if SDL_VERSION_ATLEAST(2, 0, 14)
	if (SDL_GameControllerHasLED (pad->controller)) // QVR: splitscreen: the pad's
	{
		// orange LED, seemed fitting for Quake
		SDL_GameControllerSetLED (pad->controller, 80, 20, 0); // QVR: splitscreen: the pad's
	}
	if (SDL_GameControllerHasSensor (pad->controller, SDL_SENSOR_GYRO) // QVR: splitscreen: the pad's
		&& !SDL_GameControllerSetSensorEnabled (pad->controller, SDL_SENSOR_GYRO, SDL_TRUE))
	{
		pad->gyro_present = true; // QVR: splitscreen: the pad's
#if SDL_VERSION_ATLEAST(2, 0, 16)
		Con_Printf ("Gyro sensor enabled at %g Hz\n", SDL_GameControllerGetSensorDataRate (pad->controller, SDL_SENSOR_GYRO)); // QVR: splitscreen: the pad's
#else
		Con_printf ("Gyro sensor enabled.\n")
#endif // SDL_VERSION_ATLEAST(2, 0, 16)
	}
	else
	{
		Con_Printf ("Gyro sensor not found\n");
	}
#endif // SDL_VERSION_ATLEAST(2, 0, 14)

#if SDL_VERSION_ATLEAST (2, 0, 9)
	pad->has_rumble = SDL_GameControllerHasRumble (pad->controller); // QVR: splitscreen: the pad's
#endif // SDL_VERSION_ATLEAST (2, 0, 9)
	return true;
}

#include "vr/iw/in_sdl_extrapads.c" // QVR: IN_RefreshExtraPads, splitscreen's pads 1-3 opened and closed (moved out as it was)

// QVR BEGIN: splitscreen: pad 0's controller through IN_OpenPad / IN_ClosePad (another pad gives it up)
static qboolean IN_UseController (int device_index)
{
	joypad_t *other;

	if (device_index == joy_primary->device)
		return true;

	if (joy_primary->device != -1)
	{
		// Only show "gamepad removed" message when disabling the gamepad altogether,
		// not when switching to a different device
		if (device_index == -1)
			Con_Printf ("Gamepad removed: %s\n", joy_primary->name);

		IN_ClosePad (joy_primary);
		Cvar_SetValueQuick (&joy_device, -1);
	}

	if (device_index == -1)
		return true;

	if (device_index < 0 || device_index >= SDL_NumJoysticks ())
		return false;

	// QVR: open already as another pad: that pad gives it up (IN_RefreshExtraPads opens the one pad 0 had in its place)
	other = IN_PadForInstance (SDL_JoystickGetDeviceInstanceID (device_index));
	if (other && other != joy_primary)
		IN_ClosePad (other);

	if (!IN_OpenPad (joy_primary, device_index))
		return false;
	Cvar_SetValueQuick (&joy_device, device_index);
	return true;
}
// QVR END

static void IN_SetupJoystick (void)
{
	int	count = SDL_NumJoysticks ();
	int	device_index = CLAMP (-1, (int)joy_device.value, count - 1);
	IN_UseController (device_index);
	IN_RefreshExtraPads (); // QVR: splitscreen: the other controllers
}

static qboolean IN_RemapJoystick (void)
{
	int i, count;

	if (joy_primary->instanceid == -1) // QVR: splitscreen: pad 0's
		return false;

	for (i = 0, count = SDL_NumJoysticks (); i < count; i++)
	{
		if (SDL_JoystickGetDeviceInstanceID (i) == joy_primary->instanceid) // QVR: splitscreen: pad 0's
		{
			joy_primary->device = i; // QVR: splitscreen: pad 0's
			Cvar_SetValueQuick (&joy_device, i);
			return true;
		}
	}

	return false;
}

void IN_StartupJoystick (void)
{
    int i;
    int nummappings;
    char controllerdb[MAX_OSPATH];

    if (COM_CheckParm("-nojoy") || COM_PrepareRun ()) // QVR: (a hidden preparation run plays nothing: no device asked, which can wait on its driver)
        return;

#if SDL_VERSION_ATLEAST(2, 0, 12)
	SDL_SetHint (SDL_HINT_JOYSTICK_HIDAPI_GAMECUBE, "1");
#endif
#if SDL_VERSION_ATLEAST(2, 0, 14)
	SDL_SetHint (SDL_HINT_JOYSTICK_HIDAPI_PS5, "1");
#endif
#if SDL_VERSION_ATLEAST(2, 0, 22)
	SDL_SetHint (SDL_HINT_JOYSTICK_HIDAPI, "1");
	SDL_SetHint (SDL_HINT_JOYSTICK_HIDAPI_PS4, "1");
	SDL_SetHint (SDL_HINT_JOYSTICK_HIDAPI_SWITCH, "1");
	SDL_SetHint (SDL_HINT_JOYSTICK_HIDAPI_JOY_CONS, "1");

	// Enable rumble and motion sensors for PS4 and PS5 controllers while uder Bluetooth connectivitiy
	SDL_SetHint (SDL_HINT_JOYSTICK_HIDAPI_PS4_RUMBLE, "1");
	SDL_SetHint (SDL_HINT_JOYSTICK_HIDAPI_PS5_RUMBLE, "1");
#endif
#if SDL_VERSION_ATLEAST(2, 23, 2)
	SDL_SetHint (SDL_HINT_JOYSTICK_HIDAPI_COMBINE_JOY_CONS, "1");
#endif
#if SDL_VERSION_ATLEAST(2, 25, 1)
	SDL_SetHint (SDL_HINT_JOYSTICK_HIDAPI_PS3, "1");
#endif
#if SDL_VERSION_ATLEAST(2, 26, 0)
	SDL_SetHint (SDL_HINT_JOYSTICK_HIDAPI_WII, "1");
#endif
#if SDL_VERSION_ATLEAST(2, 0, 18)
	SDL_SetHint (SDL_HINT_JOYSTICK_RAWINPUT, "1");
	SDL_SetHint (SDL_HINT_JOYSTICK_RAWINPUT_CORRELATE_XINPUT, "1");
#endif

    if (SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER) == -1)
    {
        Con_Warning("could not initialize SDL Game Controller\n");
        return;
    }

    // Load additional SDL2 controller definitions from gamecontrollerdb.txt
    for (i = 0; i < com_numbasedirs; i++)
    {
        q_snprintf(controllerdb, sizeof(controllerdb), "%s/gamecontrollerdb.txt", com_basedirs[i]);
        nummappings = SDL_GameControllerAddMappingsFromFile(controllerdb);
        if (nummappings > 0)
            Con_Printf("%d mappings loaded from gamecontrollerdb.txt\n", nummappings);
    }

    IN_SetupJoystick();
}

void IN_ShutdownJoystick (void)
{
	int k; // QVR: splitscreen: every pad

	IN_UseController (-1);
	for (k = 1; k < MAX_JOYPADS; k++) // QVR: splitscreen: the other pads
		IN_ClosePad (&joy_pads[k]);
	SDL_QuitSubSystem(SDL_INIT_GAMECONTROLLER);
}

// QVR: the menus' gamepad (its name, type, rumble, gyro; the gyro's calibration) is pad 0's: one menu (SPLITSCREEN.md,
// phase 9)
qboolean IN_HasGamepad (void)
{
	return joy_primary->controller != NULL; // QVR: splitscreen: pad 0's
}

const char *IN_GetGamepadName (void)
{
	return joy_primary->controller ? joy_primary->name : NULL; // QVR: splitscreen: pad 0's
}

gamepadtype_t IN_GetGamepadType (void)
{
	// QVR BEGIN: splitscreen: pad 0's type; the seat's pad's SDL type and last use (vr_bindsetup.cpp, vr_bindpanel.cpp)
	return joy_primary->type;
}

// QVR: SDL's own type of the gamepad in use (SDL_GameControllerType; -1: none, 0: unknown): the Controller Bindings
// screen's picture (vr/vr_bindsetup.cpp). split20: the current seat's pad (seat 0: the keyboard player's own pad, pad 0
// with one seat); a mock pad (the tests') is an unknown one (0).
int IN_GetGamepadSdlType (void)
{
	joypad_t *pad = IN_SeatPad (CL_SeatIndex ());

	if (!pad)
		return -1;
	if (!pad->controller)
		return pad->mock ? 0 : -1;
#if SDL_VERSION_ATLEAST(2, 0, 12)
	return (int) SDL_GameControllerGetType (pad->controller);
#else
	return 0;
#endif
}

// QVR: nonzero when a gamepad is connected and is the device last used (the bindings reminder panels show its buttons
// then: vr/vr_bindpanel.cpp).
int IN_GamepadLastUsed (void)
{
	return IN_SeatPad (CL_SeatIndex ()) != NULL && IN_GetLastActiveDeviceType () == KD_GAMEPAD; // (split20: the current seat's pad)
	// QVR END
}

// QVR BEGIN: nameicons: nonzero when seat plays on a gamepad: a pad's seat (no keyboard drives it), or the desk seat
// (the keyboard player's) when its own pad was the device it last used (vr/vr_playerscheme.cpp: his marker's icon)
int IN_SeatUsesGamepad (int seat)
{
	if (seat < 0 || seat >= MAX_SPLITSEATS)
		return 0;
	if (seat != CL_SeatDesk ())
		return 1;
	return IN_SeatPad (seat) != NULL && seatlastactive[seat] == KD_GAMEPAD;
}
// QVR END

void IN_UseNextGamepad (int dir, qboolean allow_disable)
{
	int i, j, numiter, numdev;

	numdev = SDL_NumJoysticks ();
	numiter = allow_disable ? numdev : numdev - 1;

	for (i = 0, j = joy_primary->device + dir; i < numiter; i++, j += dir) // QVR: splitscreen: pad 0's
	{
		if (j < -1)
			j = numdev - 1;
		else if (j < 0)
			j = allow_disable ? -1 : numdev - 1;
		else if (j >= numdev)
			j = allow_disable ? -1 : 0;

		if ((j == -1 || SDL_IsGameController (j)) && IN_UseController (j))
			break; // QVR: was return (the other pads brought up to date below)
	}
	IN_RefreshExtraPads (); // QVR: splitscreen: the one pad 0 gave up opened as another pad
}

// QVR BEGIN: optfix: the game's haptic events on the gamepads
// QVR: optfix: a game haptic event on the gamepads (flat screen): motor 0 the low (off hand), 1 the high (main hand),
// `amount` 0..1 (Vibration Strength applied) for `seconds`; the strongest of those under way kept.
static struct
{
	double	until[2];
	float	amount[2];
} in_haptic[MAX_SPLITSEATS]; // QVR: seat-shared: a table by seat: an event plays on the pad of the seat it came for (the current one: haptics::pulse)

void IN_HapticPulse (int motor, float seconds, float amount)
{
	const int seat = CL_SeatIndex ();
	motor = motor ? 1 : 0;
	if (realtime >= in_haptic[seat].until[motor] || amount > in_haptic[seat].amount[motor])
		in_haptic[seat].amount[motor] = amount;
	in_haptic[seat].until[motor] = q_max (in_haptic[seat].until[motor], realtime + q_max (seconds, 0.05f));
// QVR END
}

// QVR: until when the pad's own seat's haptic event drives `motor` (0: a pad no seat has)
static double IN_HapticUntil (const joypad_t *pad, int motor)
{
	const int seat = IN_PadSeat (IN_PadIndex (pad));
	return seat >= 0 && seat < MAX_SPLITSEATS ? in_haptic[seat].until[motor] : 0.0;
}

qboolean IN_HasRumble (void)
{
	return joy_primary->has_rumble; // QVR: splitscreen: pad 0's
}

// QVR: splitscreen: the gyro and alt modifier buttons are the seat's whose bind runs them (seatkeys_t)
void IN_GyroActionDown (void)
{
	Key_Seat ()->gyrobutton = true; // QVR: splitscreen: the seat's gyro button
}

void IN_GyroActionUp (void)
{
	Key_Seat ()->gyrobutton = false; // QVR: splitscreen: the seat's gyro button
}

static void IN_JoyAltModifierDown (void)
{
	Key_Seat ()->altmodifier = true; // QVR: splitscreen: the seat's alt modifier
}

static void IN_JoyAltModifierUp (void)
{
	Key_Seat ()->altmodifier = false; // QVR: splitscreen: the seat's alt modifier
}

#include "vr/iw/in_sdl_mockpads.c" // QVR: IN_Pads_f and the tests' mock pads (IN_MockPad*, vr_seat_test) (moved out as it was)

/*
================
Joy_Device_f

Called when joy_device changes
================
*/
static void Joy_Device_f (cvar_t *cvar)
{
	if ((int)cvar->value != joy_primary->device) // QVR: splitscreen: pad 0's
		IN_SetupJoystick ();
}

/*
================
Joy_Device_Completion_f

Tab completion for the joy_device cvar
================
*/
static void Joy_Device_Completion_f (cvar_t *cvar, const char *partial)
{
	int i, count;

	for (i = 0, count = SDL_NumJoysticks (); i < count; i++)
		if (SDL_IsGameController (i))
			Con_AddToTabList (va ("%d", i), partial, SDL_GameControllerNameForIndex (i));
}

/*
================
Joy_Flick_f

Called when joy_flick changes
================
*/
static void Joy_Flick_f (cvar_t *cvar)
{
	// QVR BEGIN: splitscreen: every pad's flick state
	int k;

	for (k = 0; k < MAX_JOYPADS; k++) // QVR: every pad's
		IN_ResetFlickState (&joy_pads[k]);
	// QVR END
}

/*
================
IN_UpdateSDLTextInput

Calls SDL_StartTextInput/StopTextInput as needed
based on textmode and the device type
================
*/
static void IN_UpdateSDLTextInput (void)
{
	// For devices with an on-screen keyboard (e.g. Steam Deck) we only start text input
	// if requested explicitly (TEXTMODE_ON) in order to avoid having the OSK pop up
	// in searchable menus (Options, Maps, or Mods), which use emulated char events instead.
	// For all the other devices we start text input if not disabled explicitly (TEXTMODE_OFF).
	// In other words, TEXTMODE_NOPOPUP is treated as OFF on Steam Deck, ON on desktop.
	qboolean enabled = SDL_HasScreenKeyboardSupport () ? textmode == TEXTMODE_ON : textmode != TEXTMODE_OFF;
	if (enabled)
		SDL_StartTextInput ();
	else
		SDL_StopTextInput ();
}

/*
================
IN_Init
================
*/
void IN_Init (void)
{
	textmode = Key_TextEntry();
	IN_UpdateSDLTextInput ();

	if (safemode || COM_CheckParm("-nomouse"))
	{
		no_mouse = true;
		/* discard all mouse events when input is deactivated */
		IN_BeginIgnoringMouseEvents();
	}

#ifdef MACOS_X_ACCELERATION_HACK
	Cvar_RegisterVariable(&in_disablemacosxmouseaccel);
#endif
	Cvar_RegisterVariable(&in_debugkeys);
	Cvar_RegisterVariable(&joy_sensitivity_yaw);
	Cvar_RegisterVariable(&joy_sensitivity_pitch);
	Cvar_RegisterVariable(&joy_deadzone_look);
	Cvar_RegisterVariable(&joy_deadzone_move);
	Cvar_RegisterVariable(&joy_outer_threshold_look);
	Cvar_RegisterVariable(&joy_outer_threshold_move);
	Cvar_RegisterVariable(&joy_deadzone_trigger);
	Cvar_RegisterVariable(&joy_invert);
	Cvar_RegisterVariable(&joy_exponent);
	Cvar_RegisterVariable(&joy_exponent_move);
	Cvar_RegisterVariable(&joy_swapmovelook);
	Cvar_RegisterVariable(&joy_flick);
	Cvar_SetCallback (&joy_flick, Joy_Flick_f);
	Cvar_RegisterVariable(&joy_flick_time);
	Cvar_RegisterVariable(&joy_flick_recenter);
	Cvar_RegisterVariable(&joy_flick_deadzone);
	Cvar_RegisterVariable(&joy_flick_noise_thresh);
	Cvar_RegisterVariable(&joy_flick_adjust_speed);
	Cvar_RegisterVariable(&joy_rumble);
	Cvar_RegisterVariable(&joy_device);
	Cvar_SetCallback(&joy_device, Joy_Device_f);
	Cvar_SetCompletion(&joy_device, Joy_Device_Completion_f);
	Cvar_RegisterVariable(&joy_always_active);

	Cvar_RegisterVariable(&gyro_enable);
	Cvar_RegisterVariable(&gyro_mode);
	Cvar_RegisterVariable(&gyro_turning_axis);

	Cvar_RegisterVariable(&gyro_yawsensitivity);
	Cvar_RegisterVariable(&gyro_pitchsensitivity);

	Cvar_RegisterVariable(&gyro_calibration_x);
	Cvar_RegisterVariable(&gyro_calibration_y);
	Cvar_RegisterVariable(&gyro_calibration_z);
	Cvar_RegisterVariable(&gyro_noise_thresh);

	Cmd_AddCommand ("+gyroaction", IN_GyroActionDown);
	Cmd_AddCommand ("-gyroaction", IN_GyroActionUp);
	Cmd_AddCommand ("+altmodifier", IN_JoyAltModifierDown);
	Cmd_AddCommand ("-altmodifier", IN_JoyAltModifierUp);
	Cmd_AddCommand ("in_pads", IN_Pads_f); // QVR: splitscreen: the controllers open, the seat each drives

	IN_Activate();
	IN_StartupJoystick();
	// QVR BEGIN: the key filter only with the keyboard's focus
	// QVR: only with the keyboard's focus (else on SDL_WINDOWEVENT_FOCUS_GAINED). The hook is the whole desktop's:
	// each key press in any program waits until this thread services it (it pumps once a frame, not at all through
	// a load), up to Windows' LowLevelHooksTimeout. A window never focused (a test run's, hidden or in the background)
	// never had a focus loss to take it off, and its loads held up every key the desktop's player pressed.
	if (SDL_GetWindowFlags ((SDL_Window *) VID_GetWindow ()) & SDL_WINDOW_INPUT_FOCUS)
		Sys_ActivateKeyFilter(true);
	// QVR END
}

void IN_Shutdown (void)
{
	Sys_ActivateKeyFilter(false);
	IN_Deactivate(true);
	IN_ShutdownJoystick();
}

extern cvar_t v_centerspeed;
extern cvar_t cl_maxpitch; /* johnfitz -- variable pitch clamping */
extern cvar_t cl_minpitch; /* johnfitz -- variable pitch clamping */
extern cvar_t scr_fov;

static float IN_FovScale (void)
{
	// QVR BEGIN: flatscreen play's look FOV and aim sensitivity
	// QVR: without flatscreen play's speed FOV (vr_flatspeedfov.cpp): a degree of mouse stays a degree of turn at any speed.
	// In its ironsight, times vr_flat_aim_sens and the match distance's correction (vr_flataimsens.cpp; 1 at their defaults).
	// (mixedseats: a seat whose view was never drawn flat, the desk seat beside a headset, has no base fov yet: scr_fov's)
	const float lookfov = VR_FlatLookFov (r_refdef.basefov > 0.f ? r_refdef.basefov : scr_fov.value);
	return tan (DEG2RAD (lookfov) * 0.5f) / tan (DEG2RAD (scr_fov.value) * 0.5f) * VR_FlatAimSens (lookfov, scr_fov.value);
	// QVR END
}

// QVR: splitscreen: the mouse is seat 0's (its motion goes to seat 0's mouse_dx/dy whichever seat is current)
void IN_MouseMotion(int dx, int dy)
{
	seatkeys_t *mouse = Key_SeatOf (CL_SeatDesk ()); // (mixedseats: the desk seat's beside a headset) // QVR: mixedseats: the desk seat's mouse

	if (!windowhasfocus)
		dx = dy = 0;	//don't change view angles etc while unfocused.
	if (cls.state != ca_connected || cls.signon != SIGNONS || key_dest != key_game || CL_InCutscene ())
	{
		mouse->mouse_dx = 0; // QVR: splitscreen: the seat's mouse (was total_dx, total_dy)
		mouse->mouse_dy = 0;
		return;
	}
	// QVR BEGIN: flatscreen play's toolgun panel cursor; the seat's mouse
	if (VR_FlatToolgunMouse (dx, dy)) // QVR: flatscreen play's toolgun panel cursor, or its adjust key held: not the view's
		return;
	mouse->mouse_dx += dx;
	mouse->mouse_dy += dy;
	if (abs (dx) + abs (dy) >= 2) // nameicons: a mouse look counts as the desk seat's mouse in use (not a menu's glyphs')
		seatlastactive[CLAMP (0, CL_SeatDesk (), MAX_SPLITSEATS - 1)] = KD_MOUSE;
	// QVR END
}

// QVR: the tests' mouse (vr_flatleanmouse_test; vr/vr_flatmove.cpp): counts as if the mouse moved, the window's focus
// aside (the headless window has none). Seat 0's, as the mouse.
// QVR BEGIN: the tests' mouse (vr_flatleanmouse_test)
void IN_MockMouseMotion (int dx, int dy)
{
	if (cls.state != ca_connected || cls.signon != SIGNONS || key_dest != key_game)
		return;
	Key_SeatOf (CL_SeatDesk ())->mouse_dx += dx;
	Key_SeatOf (CL_SeatDesk ())->mouse_dy += dy;
}
// QVR END

// QVR: was the joyaxisstate_t typedef (moved up), joy_buttonstate, joy_axisstate, joy_buttontimer, joy_emulatedkeytimer (per pad: joypad_t)

#ifdef __WATCOMC__ /* OW1.9 doesn't have powf() / sqrtf() */
#define powf pow
#define sqrtf sqrt
#endif

/*
================
IN_AxisMagnitude

Returns the vector length of the given joystick axis
================
*/
static vec_t IN_AxisMagnitude(joyaxis_t axis)
{
	vec_t magnitude = sqrtf((axis.x * axis.x) + (axis.y * axis.y));
	return magnitude;
}

/*
================
IN_ApplyEasing

assumes axis values are in [-1, 1] and the vector magnitude has been clamped at 1.
Raises the axis values to the given exponent, keeping signs.
================
*/
static joyaxis_t IN_ApplyEasing(joyaxis_t axis, float exponent)
{
	joyaxis_t result = {0};
	vec_t eased_magnitude;
	vec_t magnitude = IN_AxisMagnitude(axis);
	
	if (magnitude == 0)
		return result;
	
	eased_magnitude = powf(magnitude, exponent);
	
	result.x = axis.x * (eased_magnitude / magnitude);
	result.y = axis.y * (eased_magnitude / magnitude);
	return result;
}

/*
================
IN_ApplyDeadzone

in: raw joystick axis values converted to floats in +-1
out: applies a circular inner deadzone and a circular outer threshold and clamps the magnitude at 1
     (my 360 controller is slightly non-circular and the stick travels further on the diagonals)

deadzone is expected to satisfy 0 < deadzone < 1 - outer_threshold
outer_threshold is expected to satisfy 0 < outer_threshold < 1 - deadzone

from https://github.com/jeremiah-sypult/Quakespasm-Rift
and adapted from http://www.third-helix.com/2013/04/12/doing-thumbstick-dead-zones-right.html
================
*/
static joyaxis_t IN_ApplyDeadzone(joyaxis_t axis, float deadzone, float outer_threshold)
{
	joyaxis_t result = {0};
	vec_t magnitude = IN_AxisMagnitude(axis);
	
	if ( magnitude > deadzone ) {
		// rescale the magnitude so deadzone becomes 0, and 1-outer_threshold becomes 1
		const vec_t new_magnitude = q_min(1.0, (magnitude - deadzone) / (1.0 - deadzone - outer_threshold));
		const vec_t scale = new_magnitude / magnitude;
		result.x = axis.x * scale;
		result.y = axis.y * scale;
	}
	
	return result;
}

/*
================
IN_KeyForControllerButton
================
*/
static int IN_KeyForControllerButton(SDL_GameControllerButton button)
{
	switch (button)
	{
		case SDL_CONTROLLER_BUTTON_A: return K_ABUTTON;
		case SDL_CONTROLLER_BUTTON_B: return K_BBUTTON;
		case SDL_CONTROLLER_BUTTON_X: return K_XBUTTON;
		case SDL_CONTROLLER_BUTTON_Y: return K_YBUTTON;
		// Note: back and start are always mapped to TAB/ESC, the player cannot rebind them
		case SDL_CONTROLLER_BUTTON_BACK: return K_BACK; // QVR: its own key (Tab before), bindable (padflat: the alt layer; vr_bindings.cfg)
		case SDL_CONTROLLER_BUTTON_START: return K_ESCAPE;
		case SDL_CONTROLLER_BUTTON_LEFTSTICK: return K_LTHUMB;
		case SDL_CONTROLLER_BUTTON_RIGHTSTICK: return K_RTHUMB;
		case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: return K_LSHOULDER;
		case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: return K_RSHOULDER;
		case SDL_CONTROLLER_BUTTON_DPAD_UP: return K_DPAD_UP;
		case SDL_CONTROLLER_BUTTON_DPAD_DOWN: return K_DPAD_DOWN;
		case SDL_CONTROLLER_BUTTON_DPAD_LEFT: return K_DPAD_LEFT;
		case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: return K_DPAD_RIGHT;
		case SDL_CONTROLLER_BUTTON_MISC1: return K_MISC1;
		case SDL_CONTROLLER_BUTTON_PADDLE1: return K_PADDLE1;
		case SDL_CONTROLLER_BUTTON_PADDLE2: return K_PADDLE2;
		case SDL_CONTROLLER_BUTTON_PADDLE3: return K_PADDLE3;
		case SDL_CONTROLLER_BUTTON_PADDLE4: return K_PADDLE4;
		case SDL_CONTROLLER_BUTTON_TOUCHPAD: return K_TOUCHPAD;
		default: return 0;
	}
}

/*
================
IN_JoyKeyEvent

Sends a Key_Event if a unpressed -> pressed or pressed -> unpressed transition occurred,
and generates key repeats if the button is held down.

Adapted from DarkPlaces by lordhavoc
================
*/
// QVR BEGIN: padflat: a gamepad's key event through the menus' gamepad cursor
// QVR: a gamepad's key event, through the menus' gamepad cursor (padflat; vr/vr_menuui.cpp): A clicks while it shows
static void IN_PadKeyEvent (int key, qboolean down)
{
	key = VR_MenuPadKey (key, down);
	if (key >= 0)
		Key_Event (key, down);
}

// QVR END
static void IN_JoyKeyEvent(qboolean wasdown, qboolean isdown, int key, double *timer)
{
	static const double repeatdelay = 0.5; // time (in seconds) between initial press and first repetition
	static const double repeatrate = 32.0; // ticks per second

	// we can't use `realtime` for key repeats because it is not monotomic
	const double currenttime = Sys_DoubleTime();
	
	if (wasdown)
	{
		if (isdown)
		{
			if (currenttime >= *timer)
			{
				*timer = currenttime + 1.0 / repeatrate;
				IN_NoteActive (KD_GAMEPAD, CL_SeatIndex ()); // QVR: nameicons: (and the pad's seat's: the current one)
				IN_PadKeyEvent(key, true); // QVR: padflat: through the menus' gamepad cursor
			}
		}
		else
		{
			*timer = 0;
			IN_NoteActive (KD_GAMEPAD, CL_SeatIndex ()); // QVR: nameicons: (and the pad's seat's: the current one)
			IN_PadKeyEvent(key, false); // QVR: padflat: through the menus' gamepad cursor
		}
	}
	else
	{
		if (isdown)
		{
			*timer = currenttime + repeatdelay;
			IN_NoteActive (KD_GAMEPAD, CL_SeatIndex ()); // QVR: nameicons: (and the pad's seat's: the current one)
			IN_PadKeyEvent(key, true); // QVR: padflat: through the menus' gamepad cursor
		}
	}
}

static joyaxis_t IN_GetLookAxis (const joyaxisstate_t *state) // QVR: const: a pad's state passed read-only
{
	joyaxis_t axis;
	axis.x = state->axisvalue[joy_swapmovelook.value ? SDL_CONTROLLER_AXIS_LEFTX : SDL_CONTROLLER_AXIS_RIGHTX];
	axis.y = state->axisvalue[joy_swapmovelook.value ? SDL_CONTROLLER_AXIS_LEFTY : SDL_CONTROLLER_AXIS_RIGHTY];
	return axis;
}

static joyaxis_t IN_GetMoveAxis (const joyaxisstate_t *state) // QVR: const: a pad's state passed read-only
{
	joyaxis_t axis;
	axis.x = state->axisvalue[joy_swapmovelook.value ? SDL_CONTROLLER_AXIS_RIGHTX : SDL_CONTROLLER_AXIS_LEFTX];
	axis.y = state->axisvalue[joy_swapmovelook.value ? SDL_CONTROLLER_AXIS_RIGHTY : SDL_CONTROLLER_AXIS_LEFTY];
	return axis;
}

// QVR: splitscreen: a pad counts as in use (its gyro, its rumble): driving seat 0, as Ironwail's pad did (always, or
// after the last device used was a gamepad); driving a controller's seat, always
static qboolean IN_JoyActive (joypad_t *pad)
{
	if (!pad || (!pad->controller && !pad->mock)) // QVR: splitscreen: the pad's (a mock pad too)
		return false;
	return joy_always_active.value || lastactivetype == KD_GAMEPAD || IN_PadSeat (IN_PadIndex (pad)) > 0;
}

/*
================
IN_PadEmit -- QVR (splitscreen: Ironwail's IN_Commands' events, for any pad)

A pad's new buttons and sticks: key events for what changed, in the current seat (the pad's), then kept as its state // QVR: splitscreen
================
*/
static void IN_PadEmit (joypad_t *pad, const joybuttonstate_t *newbuttons, const joyaxisstate_t *newaxisstate) // QVR: splitscreen: a pad's events (was IN_Commands)
{
	// QVR: was joyaxisstate_t newaxisstate; (a parameter)
	int i;
	const float stickthreshold = 0.9;
	const float triggerthreshold = joy_deadzone_trigger.value;
	// QVR: was if (!joy_active_controller) return; (IN_PadPoll reads the pad)

	// emit key events for controller buttons
	for (i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++)
	{
		// QVR BEGIN: splitscreen: the pad's buttons
		qboolean newstate = newbuttons->buttondown[i];
		qboolean oldstate = pad->buttonstate.buttondown[i];

		pad->buttonstate.buttondown[i] = newstate;

		// QVR END
		// NOTE: This can cause a reentrant call of IN_Commands, via SCR_ModalMessage when confirming a new game.
		IN_JoyKeyEvent(oldstate, newstate, IN_KeyForControllerButton((SDL_GameControllerButton)i), &pad->buttontimer[i]); // QVR: splitscreen: the pad's
	}
// QVR BEGIN: split21: the menu's gamepad cursor

	// emit emulated arrow keys so the analog sticks can be used in the menu
	// QVR: split21: the menu's gamepad cursor (padflat) is seat 1's full menu's; a seat 2-4 pad's own seat menu takes the
	// emulated arrows (splitscreen phase 9: Key_SeatDest is the pad's seat's)
	if (Key_SeatDest () == key_menu && VR_MenuPadStick (IN_ApplyDeadzone (IN_GetMoveAxis (newaxisstate), 0.f, joy_outer_threshold_move.value).x,
			IN_ApplyDeadzone (IN_GetMoveAxis (newaxisstate), 0.f, joy_outer_threshold_move.value).y, (float) host_rawframetime))
// QVR END
	{
		// QVR: the left stick moved the menu's gamepad cursor (padflat; the d-pad still steps the rows)
		if (IN_AxisMagnitude (IN_GetMoveAxis (newaxisstate)) > joy_deadzone_move.value)
			IN_NoteActive (KD_GAMEPAD, CL_SeatIndex ()); // QVR: nameicons: (and the pad's seat's: the current one)
	}
	else if (Key_SeatDest () != key_game) // QVR: split21: the seat's destination
	{
		// QVR BEGIN: splitscreen: the pad's
		joyaxis_t old_move = IN_GetMoveAxis (&pad->axisstate);
		joyaxis_t new_move = IN_GetMoveAxis (newaxisstate);
		IN_JoyKeyEvent(old_move.x < -stickthreshold, new_move.x < -stickthreshold, K_LEFTARROW,		&pad->emulatedkeytimer[0]);
		IN_JoyKeyEvent(old_move.x >  stickthreshold, new_move.x >  stickthreshold, K_RIGHTARROW,	&pad->emulatedkeytimer[1]);
		IN_JoyKeyEvent(old_move.y < -stickthreshold, new_move.y < -stickthreshold, K_UPARROW,		&pad->emulatedkeytimer[2]);
		IN_JoyKeyEvent(old_move.y >  stickthreshold, new_move.y >  stickthreshold, K_DOWNARROW,		&pad->emulatedkeytimer[3]);
		// QVR END
	}
	else if (lastactivetype != KD_GAMEPAD || seatlastactive[CLAMP (0, CL_SeatIndex (), MAX_SPLITSEATS - 1)] != KD_GAMEPAD) // QVR: nameicons: (the pad's seat's own too)
	{
		if (IN_AxisMagnitude (IN_GetLookAxis (newaxisstate)) > joy_deadzone_look.value || // QVR: splitscreen: the pad's
			IN_AxisMagnitude (IN_GetMoveAxis (newaxisstate)) > joy_deadzone_move.value)
			IN_NoteActive (KD_GAMEPAD, CL_SeatIndex ()); // QVR: nameicons: (and the pad's seat's: the current one)
	}

	// QVR BEGIN: splitscreen: the triggers' keys and the kept state (moved up); IN_PadPoll, the rest of IN_Commands for any pad
	// emit emulated keys for the analog triggers
	IN_JoyKeyEvent(pad->axisstate.axisvalue[SDL_CONTROLLER_AXIS_TRIGGERLEFT] > triggerthreshold,  newaxisstate->axisvalue[SDL_CONTROLLER_AXIS_TRIGGERLEFT] > triggerthreshold, K_LTRIGGER, &pad->emulatedkeytimer[4]);
	IN_JoyKeyEvent(pad->axisstate.axisvalue[SDL_CONTROLLER_AXIS_TRIGGERRIGHT] > triggerthreshold, newaxisstate->axisvalue[SDL_CONTROLLER_AXIS_TRIGGERRIGHT] > triggerthreshold, K_RTRIGGER, &pad->emulatedkeytimer[5]);

	pad->axisstate = *newaxisstate;
}

/*
================
IN_PadPoll -- QVR (splitscreen: the rest of Ironwail's IN_Commands, for any pad)

A pad read (its controller, or a mock pad's set state), its events emitted in the current seat (the pad's), the look
stick scrolling the console, the rumble
================
*/
static void IN_PadPoll (joypad_t *pad)
{
	joybuttonstate_t newbuttons;
	joyaxisstate_t newaxisstate;
	int i;

	for (i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++)
	{
		newbuttons.buttondown[i] = pad->mock ? pad->mockbuttons.buttondown[i] : SDL_GameControllerGetButton(pad->controller, (SDL_GameControllerButton)i);
		pad->heldover[i] = pad->heldover[i] && newbuttons.buttondown[i]; // QVR: a button pressed in the wait for SteamVR: the game's once let go
		newbuttons.buttondown[i] = newbuttons.buttondown[i] && !pad->heldover[i];
	}
	for (i = 0; i < SDL_CONTROLLER_AXIS_MAX; i++)
		newaxisstate.axisvalue[i] = pad->mock ? pad->mockaxes.axisvalue[i] : SDL_GameControllerGetAxis(pad->controller, (SDL_GameControllerAxis)i) / 32768.0f;
	for (i = 0; i < 2; i++) // QVR: a trigger pulled in the wait for SteamVR: the game's once let go (IN_HoldOverPads)
	{
		const int axis = i ? SDL_CONTROLLER_AXIS_TRIGGERRIGHT : SDL_CONTROLLER_AXIS_TRIGGERLEFT;
		pad->heldtrigger[i] = pad->heldtrigger[i] && newaxisstate.axisvalue[axis] > joy_deadzone_trigger.value;
		if (pad->heldtrigger[i])
			newaxisstate.axisvalue[axis] = 0.f;
	}

	IN_PadEmit (pad, &newbuttons, &newaxisstate);

	// QVR END
	// scroll console with look stick
	if (Key_SeatDest () == key_console) // QVR: (seat 1's console only)
	{
		const float scrollthreshold = 0.1f;
		const float maxscrollspeed = 72.f; // lines per second
		const float scrollinterval = 1.f / maxscrollspeed; // QVR: no function-local static: the pad's scrolltimer
		joyaxis_t raw, deadzone, eased;
		float scale;

		raw = IN_GetLookAxis (&pad->axisstate); // QVR: splitscreen: the pad's
		deadzone = IN_ApplyDeadzone (raw, joy_deadzone_look.value, joy_outer_threshold_look.value);
		eased = IN_ApplyEasing (deadzone, joy_exponent.value);
		if (joy_invert.value)
			eased.y = -eased.y;

		scale = fabs (eased.y);
		if (scale > scrollthreshold)
		{
			scale = (scale - scrollthreshold) / (1.f - scrollthreshold);
			pad->scrolltimer -= scale * host_rawframetime; // QVR: splitscreen: the pad's
			if (pad->scrolltimer < 0.0)
			{
				int ticks = (int) ceil (-pad->scrolltimer / scrollinterval); // QVR: splitscreen: the pad's
				pad->scrolltimer += ticks * scrollinterval;
				Con_Scroll (eased.y < 0.0f ? ticks : -ticks);
			}
		}
		else
		{
			pad->scrolltimer = 0.0; // QVR: splitscreen: the pad's
		}
	}

// QVR: was the triggers' keys and joy_axisstate = newaxisstate (moved up: IN_PadEmit)
#if SDL_VERSION_ATLEAST (2, 0, 9)
	// QVR BEGIN: optfix: the game's haptic events
	// QVR: optfix: the game's haptic events (shots, holsters, impacts: vr_main.cpp haptics::pulse) on the flat screen too,
	// over the sound's rumble (joy_rumble), the off hand's on the low motor, the main hand's on the high one
	if (pad->controller && pad->has_rumble && !IN_IsCalibratingGyro () && IN_JoyActive (pad) &&
		(joy_rumble.value > 0.f || IN_HapticUntil (pad, 0) > realtime || IN_HapticUntil (pad, 1) > realtime))
	// QVR END
	{
		float strength = CLAMP (0.f, joy_rumble.value, 1.f) * 0xffff;
		// QVR BEGIN: seatlocal: the pad's seat's sound; the game's haptic events
		float lolevel, hilevel, lofreq, hifreq;
		S_GetSeatFreqLevels (IN_PadSeat (IN_PadIndex (pad)), &lolevel, &hilevel); // QVR: seatlocal: what its own seat hears (one seat: the mix)
		lofreq = GetClampedFraction (lolevel, 0.067f, 0.45f) * strength;
		hifreq = GetClampedFraction (hilevel, 0.061f, 0.45f);
		hifreq *= hifreq * strength;
		if (realtime < IN_HapticUntil (pad, 0))
			lofreq = q_max (lofreq, CLAMP (0.f, in_haptic[IN_PadSeat (IN_PadIndex (pad))].amount[0], 1.f) * 0xffff);
		if (realtime < IN_HapticUntil (pad, 1))
			hifreq = q_max (hifreq, CLAMP (0.f, in_haptic[IN_PadSeat (IN_PadIndex (pad))].amount[1], 1.f) * 0xffff);
		SDL_GameControllerRumble (pad->controller, lofreq, hifreq, 100);
		// QVR END
	}
#endif // SDL_VERSION_ATLEAST (2, 0, 9)
}

#include "vr/iw/in_sdl_joinscreen.c" // QVR: the pads on the splitscreen join screen (IN_PadsToJoinScreen, IN_PadName, IN_PadDown, IN_PadAxis) (moved out as it was)
#include "vr/iw/in_sdl_padpoll.c" // QVR: a pad no seat polls kept as read, and split11's drop-in (IN_PadKeepAsRead, IN_PadDropIn) (moved out as it was)

/*
================
IN_Commands

Emit key events for game controller buttons, including emulated buttons for analog sticks/triggers

QVR: splitscreen: every pad's, each with its seat current (IN_PadSeat: the device names its seat), so its binds
press that seat's buttons. A pad whose seat changed (seats joined or left, unplugged) lets go there first.
================
*/
// QVR BEGIN: splitscreen: every pad polled in its seat (Ironwail's body is IN_PadPoll / IN_PadEmit)
void IN_Commands (void)
{
	joybuttonstate_t nobuttons;
	joyaxisstate_t noaxes;
	joypad_t *pad;
	int k, seat, prev;

	memset (&nobuttons, 0, sizeof (nobuttons));
	memset (&noaxes, 0, sizeof (noaxes));
	IN_RescanPads (); // QVR (splitfix): a controller whose device-added event was missed, opened
	if (M_Splitscreen_OwnsPads ()) // QVR: splitscreen phase 10: the join screen reads every pad itself
	{
		IN_PadsToJoinScreen (&nobuttons, &noaxes);
		return;
	}
	joy_joinscreen = false;
	for (k = 0; k < MAX_JOYPADS; k++)
	{
		pad = &joy_pads[k];
		seat = IN_PadSeat (k);
		if (seat != pad->seat)
		{
			IN_ReleasePad (pad);
			pad->seat = seat;
			if (seat > 0 && !Key_SeatHasBindings (seat)) // a controller's seat with no bindings yet: seat 0's to start
				Key_SeatCopyBindings (seat, 0);
		}
		if (seat < 0)
		{
			IN_PadDropIn (k);
			continue;
		}
		prev = CL_SeatSet (seat);
		IN_PadPoll (pad);
		CL_SeatSet (prev);
	}
}
// QVR END


/*
================
IN_FlickStickEasing
================
*/
static float IN_FlickStickEasing (float frac)
{
	frac = 1.f - frac;
	frac = 1.f - frac * frac;
	return frac;
}

/*
================
IN_JoyMove
================
*/
void IN_JoyMove (usercmd_t *cmd)
{
	float	speed;
	joyaxis_t moveRaw, moveDeadzone, moveEased;
	joyaxis_t lookRaw, lookDeadzone, lookEased;
	extern	cvar_t	sv_maxspeed;
	joypad_t *pad = IN_SeatPad (CL_SeatIndex ()); // QVR: splitscreen: the pad driving the seat moving

	if (!pad) // QVR: splitscreen: the seat's pad
		return;

	if (cl.paused || Key_SeatDest () != key_game) // QVR: splitscreen phase 9: the moving seat's (its seat menu open: no move)
		return;

	moveRaw = IN_GetMoveAxis (&pad->axisstate); // QVR: splitscreen: the pad's
	lookRaw = IN_GetLookAxis (&pad->axisstate);

	moveDeadzone = IN_ApplyDeadzone(moveRaw, joy_deadzone_move.value, joy_outer_threshold_move.value);
	lookDeadzone = IN_ApplyDeadzone(lookRaw, joy_deadzone_look.value, joy_outer_threshold_look.value);

	moveEased = IN_ApplyEasing(moveDeadzone, joy_exponent_move.value);
	lookEased = IN_ApplyEasing(lookDeadzone, joy_exponent.value);

	if (VR_SpeedButton (CL_SeatInput()->speed.state & 1) ^ (cl_alwaysrun.value != 0.0 || cl_forwardspeed.value >= sv_maxspeed.value)) // QVR: VR_SpeedButton (vr_sprint_toggle)
		// running
		speed = sv_maxspeed.value;
	else if (cl_forwardspeed.value >= sv_maxspeed.value)
		// not running, with always run = vanilla
		speed = q_min(sv_maxspeed.value, cl_forwardspeed.value / cl_movespeedkey.value);
	else
		// not running, with always run = off or quakespasm
		speed = cl_forwardspeed.value;

	cmd->sidemove += speed * moveEased.x;
	cmd->forwardmove -= speed * moveEased.y;

	if (CL_InCutscene ())
		return;

	// QVR BEGIN: flatscreen play's stick cursor (padflat)
	// QVR: flatscreen play's open weapon wheel or holster menu: the right stick is their cursor (padflat; vr_flatplay.cpp;
	// split21: the pad's seat's wheel and menu, its own cursor's remainder)
	if (VR_FlatStickCursor (lookDeadzone.x, lookDeadzone.y, (float) host_rawframetime))
	{
		pad->cursorfrac[0] = pad->cursorfrac[1] = 0.f;
		IN_ResetFlickState (pad);
		return;
	}
	// QVR: split11: flat play's toolgun panel open: the look stick moves its cursor, as the mouse does (a controller seat
	// has no mouse); the view stays
	{
		const float speed = 900.f * (float) host_rawframetime; // counts a second at full tilt (a window pixel each)
		int dx, dy;
		pad->cursorfrac[0] += lookEased.x * speed;
		pad->cursorfrac[1] += lookEased.y * speed;
		dx = (int) pad->cursorfrac[0];
		dy = (int) pad->cursorfrac[1];
		if (VR_FlatToolgunMouse (dx, dy))
		{
			pad->cursorfrac[0] -= (float) dx;
			pad->cursorfrac[1] -= (float) dy;
			return;
		}
		pad->cursorfrac[0] = pad->cursorfrac[1] = 0.f;
	}

	// QVR END
	// handle flick stick if enabled
	if (joy_flick.value && pad->gyro_present && gyro_enable.value) // QVR: splitscreen: the pad's
	{
		float		angle, scale, lerp_frac, delta;
		qboolean	isactive, wasactive;

		// get current stick position in polar coordinates
		angle = NormalizeAngle (RAD2DEG (atan2 (lookRaw.y, lookRaw.x)) + 90.f);
		scale = IN_AxisMagnitude (lookRaw);

		// handle state transitions
		isactive = scale > joy_flick_deadzone.value;
		wasactive = pad->flick.prev_scale > joy_flick_deadzone.value; // QVR: splitscreen: the pad's
		if (isactive != wasactive)
		{
			if (!wasactive) // start new flick
			{
				pad->flick.prev_lerp_frac = 0.f; // QVR: splitscreen: the pad's
				pad->flick.yaw = angle;
				pad->flick.pitch = cl.viewangles[PITCH];
			}
		}
		else if (isactive) // continuous adjustments
		{
			delta = AngleDifference (angle, pad->flick.prev_angle); // QVR: splitscreen: the pad's
			if (joy_flick_noise_thresh.value > 0.f) // filter small movements
			{
				float filter_scale = fabs (delta) / joy_flick_noise_thresh.value;
				if (filter_scale < 1.f)
				{
					filter_scale = LERP (0.05f, 1.f, filter_scale * filter_scale);
					delta *= filter_scale;
					angle = NormalizeAngle (pad->flick.prev_angle + delta); // QVR: splitscreen: the pad's
				}
			}
			pad->flick.yaw_delta += delta; // QVR: splitscreen: the pad's
		}

		// apply yaw adjustment
		if (joy_flick_adjust_speed.value > 0.f)
			delta = pad->flick.yaw_delta * q_min (1.0, host_rawframetime * joy_flick_adjust_speed.value); // QVR: splitscreen: the pad's
		else
			delta = pad->flick.yaw_delta; // QVR: splitscreen: the pad's
		if (fabs (delta) > 0.01)
		{
			cl.viewangles[YAW] -= delta;
			pad->flick.yaw_delta -= delta; // QVR: splitscreen: the pad's
		}

		// advance angle animation
		if (joy_flick_time.value > 0.f)
		{
			lerp_frac = pad->flick.prev_lerp_frac + host_rawframetime / joy_flick_time.value; // QVR: splitscreen: the pad's
			lerp_frac = CLAMP (0.f, lerp_frac, 1.f);
		}
		else
			lerp_frac = 1.f;

		delta = IN_FlickStickEasing (lerp_frac) - IN_FlickStickEasing (pad->flick.prev_lerp_frac); // QVR: splitscreen: the pad's
		cl.viewangles[YAW] -= pad->flick.yaw * delta;
		cl.viewangles[PITCH] -= pad->flick.pitch * delta * CLAMP (0.f, joy_flick_recenter.value, 1.f);

		// update state
		pad->flick.prev_scale = scale; // QVR: splitscreen: the pad's
		pad->flick.prev_angle = angle;
		pad->flick.prev_lerp_frac = lerp_frac;
	}
	else // traditional joystick look
	{
		// QVR BEGIN: flatscreen play's ironsight; splitopts: the seat's invert
		float right, down;
		// QVR: flatscreen play's ironsight slows the stick as it does the mouse (vr_flataimsens.cpp); exactly 1 otherwise
		// QVR: splitopts: a seat 2-4's own sensitivity and invert are its joy_ settings (CVAR_SEATPREF)
		const float aim = VR_FlatAimStickScale (VR_FlatLookFov (r_refdef.basefov));
		const qboolean invert = joy_invert.value != 0.f;

		IN_ResetFlickState (pad);
		// QVR END

		// QVR BEGIN: flatscreen play's rolled view and ironsight; splitscreen: the pad's flick
		right = lookEased.x * joy_sensitivity_yaw.value * host_rawframetime * aim;
		down = lookEased.y * joy_sensitivity_pitch.value * (invert ? -1.0 : 1.0) * host_rawframetime * aim;
		if (VR_FlatLookTurn (&right, &down)) // QVR: flatscreen play's view rolled: along the rolled screen (see IN_MouseMove)
		{
			cl.viewangles[YAW] -= right;
			cl.viewangles[PITCH] += down;
		}
		else
		{
			cl.viewangles[YAW] -= lookEased.x * joy_sensitivity_yaw.value * host_rawframetime * aim;
			cl.viewangles[PITCH] += lookEased.y * joy_sensitivity_pitch.value * (invert ? -1.0 : 1.0) * host_rawframetime * aim;
		}
		// QVR END

		if (lookEased.x != 0 || lookEased.y != 0)
			V_StopPitchDrift();
	}

	/* johnfitz -- variable pitch clamping */
	if (cl.viewangles[PITCH] > cl_maxpitch.value)
		cl.viewangles[PITCH] = cl_maxpitch.value;
	if (cl.viewangles[PITCH] < cl_minpitch.value)
		cl.viewangles[PITCH] = cl_minpitch.value;
}

static float IN_RecenterEasing (float frac)
{
	return frac * frac;
}

void IN_GyroMove(usercmd_t *cmd)
{
	float scale, duration, lerp_frac;
	joypad_t *pad = IN_SeatPad (CL_SeatIndex ()); // QVR: splitscreen: the pad driving the seat moving
	if (!gyro_enable.value)
		return;

	if (!IN_JoyActive (pad)) // QVR: splitscreen: the pad's
		return;

	if (cl.paused || Key_SeatDest () != key_game) // QVR: splitscreen phase 9: the moving seat's (its seat menu open: no move)
		return;

	if (CL_InCutscene ())
		return;

	scale = (180.f / M_PI) * host_rawframetime * IN_FovScale ();
	switch ((int)gyro_mode.value)
	{
	case GYRO_BUTTON_DISABLES:
		if (Key_Seat ()->gyrobutton) // QVR: splitscreen: the seat's gyro button
			return;
		break;
	case GYRO_BUTTON_ENABLES:
		if (!Key_Seat ()->gyrobutton) // QVR: splitscreen: the seat's gyro button
			return;
		break;
	case GYRO_BUTTON_INVERTS_DIR:
		if (Key_Seat ()->gyrobutton) // QVR: splitscreen: the seat's gyro button
			scale = -scale;
		break;
	default:
		break;
	}

	// apply gyro
	// QVR BEGIN: flatscreen play's rolled view; splitscreen: the pad's gyro
	{
		float right = -(scale * pad->gyro_yaw * gyro_yawsensitivity.value);
		float down = -(scale * pad->gyro_pitch * gyro_pitchsensitivity.value);
		if (VR_FlatLookTurn (&right, &down)) // QVR: flatscreen play's view rolled: along the rolled screen (see IN_MouseMove)
		{
			cl.viewangles[YAW] -= right;
			cl.viewangles[PITCH] += down;
		}
		else
		{
			cl.viewangles[YAW] += scale * pad->gyro_yaw * gyro_yawsensitivity.value;
			cl.viewangles[PITCH] -= scale * pad->gyro_pitch * gyro_pitchsensitivity.value;
		}
	}
	// QVR END

	// Default pitch drift code tries to move towards the ideal pitch
	// every frame, which means it is always fighting the player's input.
	// When gyro is active we disable the default behavior, and instead
	// we perform "additive" camera centering by storing the delta
	// between the ideal pitch and the current pitch when centerview is used,
	// and injecting that delta over some amount of time.

	// stop standard pitch drifting
	V_StopPitchDrift ();

	// store angle delta and reset centering anim if centerview was used this frame
	if (cl.lastcenterstart == cl.time)
	{
		pad->gyro_center_frac = 0.f; // QVR: splitscreen: the pad's
		pad->gyro_center_amount = cl.idealpitch - cl.viewangles[PITCH];
	}

	// try to roughly mimic the look of the default pitch drift code
	if (pad->gyro_center_amount != 0.f && v_centerspeed.value > 0.f) // QVR: splitscreen: the pad's
	{
		duration = fabs (pad->gyro_center_amount / v_centerspeed.value); // QVR: splitscreen: the pad's
		lerp_frac = pad->gyro_center_frac + host_rawframetime / duration;
		lerp_frac = CLAMP (0.f, lerp_frac, 1.f);
	}
	else
		lerp_frac = 1.f;
	scale = IN_RecenterEasing (lerp_frac) - IN_RecenterEasing (pad->gyro_center_frac); // QVR: splitscreen: the pad's
	pad->gyro_center_frac = lerp_frac;
	cl.viewangles[PITCH] += pad->gyro_center_amount * scale;

	/* johnfitz -- variable pitch clamping */
	if (cl.viewangles[PITCH] > cl_maxpitch.value)
		cl.viewangles[PITCH] = cl_maxpitch.value;
	if (cl.viewangles[PITCH] < cl_minpitch.value)
		cl.viewangles[PITCH] = cl_minpitch.value;
}

void IN_MouseMove(usercmd_t *cmd)
{
	float		dmx, dmy;
	float		sens;
	qboolean	mlook = (CL_SeatInput()->mlook.state & 1) || freelook.value; // QVR: splitscreen: the seat's

	sens = sensitivity.value * IN_FovScale ();

	// QVR BEGIN: consume only this seat's mouse motion
	// QVR: splitscreen: the current seat's mouse motion (seat 0's: the mouse's; the others have none)
	dmx = Key_Seat ()->mouse_dx * sens;
	dmy = Key_Seat ()->mouse_dy * sens;

	Key_Seat ()->mouse_dx = 0; // QVR: splitscreen: the seat's mouse
	Key_Seat ()->mouse_dy = 0;
	// QVR END

	// QVR BEGIN: flatscreen play's rolled view; splitscreen: the seat's
	if (mlook && !(CL_SeatInput()->strafe.state & 1) && !lookstrafe.value)
	{
		// QVR: flatscreen play's view rolled (a lean, a strafe, a hit): the mouse turns it along the rolled screen, straight
		// up the tilted screen for straight up (vr_flat_lean_mouse; vr/vr_flatmove.cpp). Not rolled: Quake's own, below.
		float right = m_yaw.value * dmx, down = m_pitch.value * dmy;
		if (VR_FlatLookTurn (&right, &down))
		{
			cl.viewangles[YAW] -= right;
			if (dmx || dmy)
				V_StopPitchDrift ();
			cl.viewangles[PITCH] += down;
			if (cl.viewangles[PITCH] > cl_maxpitch.value)
				cl.viewangles[PITCH] = cl_maxpitch.value;
			if (cl.viewangles[PITCH] < cl_minpitch.value)
				cl.viewangles[PITCH] = cl_minpitch.value;
			return;
		}
	}

	if ((CL_SeatInput()->strafe.state & 1) || (lookstrafe.value && mlook))
	// QVR END
		cmd->sidemove += m_side.value * dmx;
	else
		cl.viewangles[YAW] -= m_yaw.value * dmx;

	if (mlook)
	{
		if (dmx || dmy)
			V_StopPitchDrift ();
	}

	if (mlook && !(CL_SeatInput()->strafe.state & 1)) // QVR: splitscreen: the seat's
	{
		cl.viewangles[PITCH] += m_pitch.value * dmy;
		/* johnfitz -- variable pitch clamping */
		if (cl.viewangles[PITCH] > cl_maxpitch.value)
			cl.viewangles[PITCH] = cl_maxpitch.value;
		if (cl.viewangles[PITCH] < cl_minpitch.value)
			cl.viewangles[PITCH] = cl_minpitch.value;
	}
	else
	{
		if ((CL_SeatInput()->strafe.state & 1) && CL_NoclipActive()) // QVR: splitscreen: the seat's
			cmd->upmove -= m_forward.value * dmy;
		else
			cmd->forwardmove -= m_forward.value * dmy;
	}
}

void IN_Move(usercmd_t *cmd)
{
	IN_JoyMove(cmd);
	IN_GyroMove(cmd);
	IN_MouseMove(cmd);
}

void IN_ClearStates (void)
{
}

void IN_UpdateInputMode (void)
{
	textmode_t want_textmode = Key_TextEntry();
	if (textmode != want_textmode)
	{
		textmode = want_textmode;
		IN_UpdateSDLTextInput ();
	}
}

qboolean IN_EmulatedCharEvents (void)
{
	return textmode == TEXTMODE_NOPOPUP && !SDL_IsTextInputActive ();
}

keydevice_t IN_GetLastActiveDeviceType (void)
{
	return lastactivetype;
}

static inline int IN_SDL2_ScancodeToQuakeKey(SDL_Scancode scancode)
{
	switch (scancode)
	{
	case SDL_SCANCODE_TAB: return K_TAB;
	case SDL_SCANCODE_RETURN: return K_ENTER;
	case SDL_SCANCODE_RETURN2: return K_ENTER;
	case SDL_SCANCODE_ESCAPE: return K_ESCAPE;
	case SDL_SCANCODE_SPACE: return K_SPACE;

	case SDL_SCANCODE_A: return 'a';
	case SDL_SCANCODE_B: return 'b';
	case SDL_SCANCODE_C: return 'c';
	case SDL_SCANCODE_D: return 'd';
	case SDL_SCANCODE_E: return 'e';
	case SDL_SCANCODE_F: return 'f';
	case SDL_SCANCODE_G: return 'g';
	case SDL_SCANCODE_H: return 'h';
	case SDL_SCANCODE_I: return 'i';
	case SDL_SCANCODE_J: return 'j';
	case SDL_SCANCODE_K: return 'k';
	case SDL_SCANCODE_L: return 'l';
	case SDL_SCANCODE_M: return 'm';
	case SDL_SCANCODE_N: return 'n';
	case SDL_SCANCODE_O: return 'o';
	case SDL_SCANCODE_P: return 'p';
	case SDL_SCANCODE_Q: return 'q';
	case SDL_SCANCODE_R: return 'r';
	case SDL_SCANCODE_S: return 's';
	case SDL_SCANCODE_T: return 't';
	case SDL_SCANCODE_U: return 'u';
	case SDL_SCANCODE_V: return 'v';
	case SDL_SCANCODE_W: return 'w';
	case SDL_SCANCODE_X: return 'x';
	case SDL_SCANCODE_Y: return 'y';
	case SDL_SCANCODE_Z: return 'z';

	case SDL_SCANCODE_1: return '1';
	case SDL_SCANCODE_2: return '2';
	case SDL_SCANCODE_3: return '3';
	case SDL_SCANCODE_4: return '4';
	case SDL_SCANCODE_5: return '5';
	case SDL_SCANCODE_6: return '6';
	case SDL_SCANCODE_7: return '7';
	case SDL_SCANCODE_8: return '8';
	case SDL_SCANCODE_9: return '9';
	case SDL_SCANCODE_0: return '0';

	case SDL_SCANCODE_MINUS: return '-';
	case SDL_SCANCODE_EQUALS: return '=';
	case SDL_SCANCODE_LEFTBRACKET: return '[';
	case SDL_SCANCODE_RIGHTBRACKET: return ']';
	case SDL_SCANCODE_BACKSLASH: return '\\';
	case SDL_SCANCODE_NONUSHASH: return '#';
	case SDL_SCANCODE_SEMICOLON: return ';';
	case SDL_SCANCODE_APOSTROPHE: return '\'';
	case SDL_SCANCODE_GRAVE: return '`';
	case SDL_SCANCODE_COMMA: return ',';
	case SDL_SCANCODE_PERIOD: return '.';
	case SDL_SCANCODE_SLASH: return '/';
	case SDL_SCANCODE_NONUSBACKSLASH: return '\\';

	case SDL_SCANCODE_BACKSPACE: return K_BACKSPACE;
	case SDL_SCANCODE_UP: return K_UPARROW;
	case SDL_SCANCODE_DOWN: return K_DOWNARROW;
	case SDL_SCANCODE_LEFT: return K_LEFTARROW;
	case SDL_SCANCODE_RIGHT: return K_RIGHTARROW;

	case SDL_SCANCODE_LALT: return K_ALT;
	case SDL_SCANCODE_RALT: return K_ALT;
	case SDL_SCANCODE_LCTRL: return K_CTRL;
	case SDL_SCANCODE_RCTRL: return K_CTRL;
	case SDL_SCANCODE_LSHIFT: return K_SHIFT;
	case SDL_SCANCODE_RSHIFT: return K_SHIFT;

	case SDL_SCANCODE_F1: return K_F1;
	case SDL_SCANCODE_F2: return K_F2;
	case SDL_SCANCODE_F3: return K_F3;
	case SDL_SCANCODE_F4: return K_F4;
	case SDL_SCANCODE_F5: return K_F5;
	case SDL_SCANCODE_F6: return K_F6;
	case SDL_SCANCODE_F7: return K_F7;
	case SDL_SCANCODE_F8: return K_F8;
	case SDL_SCANCODE_F9: return K_F9;
	case SDL_SCANCODE_F10: return K_F10;
	case SDL_SCANCODE_F11: return K_F11;
	case SDL_SCANCODE_F12: return K_F12;
	case SDL_SCANCODE_INSERT: return K_INS;
	case SDL_SCANCODE_DELETE: return K_DEL;
	case SDL_SCANCODE_PAGEDOWN: return K_PGDN;
	case SDL_SCANCODE_PAGEUP: return K_PGUP;
	case SDL_SCANCODE_HOME: return K_HOME;
	case SDL_SCANCODE_END: return K_END;

	case SDL_SCANCODE_NUMLOCKCLEAR: return K_KP_NUMLOCK;
	case SDL_SCANCODE_KP_DIVIDE: return K_KP_SLASH;
	case SDL_SCANCODE_KP_MULTIPLY: return K_KP_STAR;
	case SDL_SCANCODE_KP_MINUS: return K_KP_MINUS;
	case SDL_SCANCODE_KP_7: return K_KP_HOME;
	case SDL_SCANCODE_KP_8: return K_KP_UPARROW;
	case SDL_SCANCODE_KP_9: return K_KP_PGUP;
	case SDL_SCANCODE_KP_PLUS: return K_KP_PLUS;
	case SDL_SCANCODE_KP_4: return K_KP_LEFTARROW;
	case SDL_SCANCODE_KP_5: return K_KP_5;
	case SDL_SCANCODE_KP_6: return K_KP_RIGHTARROW;
	case SDL_SCANCODE_KP_1: return K_KP_END;
	case SDL_SCANCODE_KP_2: return K_KP_DOWNARROW;
	case SDL_SCANCODE_KP_3: return K_KP_PGDN;
	case SDL_SCANCODE_KP_ENTER: return K_KP_ENTER;
	case SDL_SCANCODE_KP_0: return K_KP_INS;
	case SDL_SCANCODE_KP_PERIOD: return K_KP_DEL;

	case SDL_SCANCODE_LGUI: return K_COMMAND;
	case SDL_SCANCODE_RGUI: return K_COMMAND;

	case SDL_SCANCODE_CAPSLOCK: return K_CAPSLOCK;
	case SDL_SCANCODE_SCROLLLOCK: return K_SCROLLLOCK;

	case SDL_SCANCODE_PRINTSCREEN: return K_PRINTSCREEN;

	case SDL_SCANCODE_PAUSE: return K_PAUSE;

	default: return 0;
	}
}

static void IN_DebugTextEvent(SDL_Event *event)
{
	Con_Printf ("SDL_TEXTINPUT '%s' time: %g\n", event->text.text, Sys_DoubleTime());
}

static void IN_DebugKeyEvent(SDL_Event *event)
{
	const char *eventtype = (event->key.state == SDL_PRESSED) ? "SDL_KEYDOWN" : "SDL_KEYUP";
	Con_Printf ("%s scancode: '%s' keycode: '%s' time: %g\n",
		eventtype,
		SDL_GetScancodeName(event->key.keysym.scancode),
		SDL_GetKeyName(event->key.keysym.sym),
		Sys_DoubleTime());
}

void IN_StartGyroCalibration (void)
{
#if SDL_VERSION_ATLEAST (2, 0, 9)
	// Disable rumble temporarily
	if (joy_primary->has_rumble) // QVR: splitscreen: pad 0's
		SDL_GameControllerRumble (joy_primary->controller, 0, 0, 100);
#endif // SDL_VERSION_ATLEAST (2, 0, 9)

	gyro_accum[0] = 0.0;
	gyro_accum[1] = 0.0;
	gyro_accum[2] = 0.0;

	updates_countdown = GYRO_CALIBRATION_SAMPLES;

	// Note: we modify updates_countdown first, before printing the message to the console,
	// because Con_Printf triggers a redraw, which in turn calls M_Calibration_Draw,
	// which would see that updates_countown is 0 and consider that calibration must be done.
	// Alternatively, we could use Con_SafePrintf (which doesn't refresh the screen).

	Con_Printf ("Calibrating, please wait...\n");
}

static qboolean IN_UpdateGyroCalibration (const float newsample[3])
{
	if (!updates_countdown)
		return false;

	gyro_accum[0] += newsample[0];
	gyro_accum[1] += newsample[1];
	gyro_accum[2] += newsample[2];

	updates_countdown--;
	if (!updates_countdown)
	{
		const float inverseSamples = 1.f / GYRO_CALIBRATION_SAMPLES;
		Cvar_SetValue("gyro_calibration_x", gyro_accum[0] * inverseSamples);
		Cvar_SetValue("gyro_calibration_y", gyro_accum[1] * inverseSamples);
		Cvar_SetValue("gyro_calibration_z", gyro_accum[2] * inverseSamples);

		Con_Printf("Calibration results:\n X=%f Y=%f Z=%f\n",
			gyro_calibration_x.value,
			gyro_calibration_y.value,
			gyro_calibration_z.value);

		Con_Printf("Calibration finished\n");

		return false;
	}

	return true;
}

qboolean IN_HasGyro (void)
{
	return joy_primary->gyro_present; // QVR: splitscreen: pad 0's
}

float IN_GetRawGyroMagnitude (void)
{
	if (!joy_primary->gyro_present) // QVR: splitscreen: pad 0's
		return 0.f;
	return joy_primary->gyro_raw_mag; // QVR: splitscreen: pad 0's
}

float IN_GetRawLookMagnitude (void)
{
	joyaxis_t axis;
	if (!joy_primary->controller) // QVR: splitscreen: pad 0's
		return 0.f;

	axis.x = joy_primary->axisstate.axisvalue[joy_swapmovelook.value ? SDL_CONTROLLER_AXIS_LEFTX : SDL_CONTROLLER_AXIS_RIGHTX]; // QVR: splitscreen: pad 0's
	axis.y = joy_primary->axisstate.axisvalue[joy_swapmovelook.value ? SDL_CONTROLLER_AXIS_LEFTY : SDL_CONTROLLER_AXIS_RIGHTY];

	return IN_AxisMagnitude (axis);
}

float IN_GetRawMoveMagnitude (void)
{
	joyaxis_t axis;
	if (!joy_primary->controller) // QVR: splitscreen: pad 0's
		return 0.f;

	axis.x = joy_primary->axisstate.axisvalue[joy_swapmovelook.value ? SDL_CONTROLLER_AXIS_RIGHTX : SDL_CONTROLLER_AXIS_LEFTX]; // QVR: splitscreen: pad 0's
	axis.y = joy_primary->axisstate.axisvalue[joy_swapmovelook.value ? SDL_CONTROLLER_AXIS_RIGHTY : SDL_CONTROLLER_AXIS_LEFTY];

	return IN_AxisMagnitude (axis);
}

float IN_GetRawTriggerMagnitude (void)
{
	float left, right;
	if (!joy_primary->controller) // QVR: splitscreen: pad 0's
		return 0.f;

	left = fabs (joy_primary->axisstate.axisvalue[SDL_CONTROLLER_AXIS_TRIGGERLEFT]); // QVR: splitscreen: pad 0's
	right = fabs (joy_primary->axisstate.axisvalue[SDL_CONTROLLER_AXIS_TRIGGERRIGHT]);

	return q_max (left, right);

}

qboolean IN_IsCalibratingGyro (void)
{
	return updates_countdown != 0;
}

float IN_GetGyroCalibrationProgress (void)
{
	return (GYRO_CALIBRATION_SAMPLES - updates_countdown) / (float) GYRO_CALIBRATION_SAMPLES;
}

static float IN_FilterGyroSample (float prev, float cur)
{
	float thresh = DEG2RAD (gyro_noise_thresh.value);
	float d = fabs (cur - prev);
	if (d < thresh)
	{
		d /= thresh;
		cur = LERP (prev, cur, 0.01f + 0.99f * d * d);
	}
	return cur;
}

#include "vr/iw/in_sdl_mockkey.c" // QVR: IN_MockKeyboardKey, vr_seat_test's keyboard (moved out as it was)

void IN_SendKeyEvents (void)
{
	SDL_Event event;
	int key;
	qboolean down;
	// QVR BEGIN: splitscreen: the keyboard's and mouse's events are the desk seat's; sound in the headset
	// QVR: splitscreen: the events here are the keyboard's and the mouse's (the pads are polled: IN_Commands), always
	// seat 0's: its keys, its binds (the device names its seat)
	int seat = CL_SeatSet (CL_SeatDesk ()); // (mixedseats: the desk seat's beside a headset)

	// QVR: in the headset the sounds play on without the window's focus (the player is in the headset, not at the
	// desktop): never blocked then, nor left blocked from a flat screen's lost focus as VR starts
	if (VR_HeadsetUp () && !windowhasfocus)
		S_UnblockSound ();
	// QVR END

	// QVR BEGIN: each poll timed: Android's pause (the headset asleep or taken off) waits inside one (VR_AppPoll)
	VR_AppPollBegin ();
	for (;;)
	{
		const double pollstart = Sys_DoubleTime ();
		const int polled = SDL_PollEvent (&event);
		VR_AppPoll (Sys_DoubleTime () - pollstart, !polled ? 0 : event.type == SDL_APP_DIDENTERBACKGROUND ? 1 : event.type == SDL_APP_DIDENTERFOREGROUND ? 2 : 0);
		if (!polled)
			break;
	// QVR END
		if (VR_StartWaitTakes (&event)) // QVR: the rest of a press made while the game waited for SteamVR (vr_startmode.cpp)
			continue;
		if (VR_ImGuiEvent (&event, (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) ? IN_SDL2_ScancodeToQuakeKey (event.key.keysym.scancode) : -1)) // QVR: a flat-screen tool's ImGui took it (the Rig Studio: vr/vr_imgui.cpp); the key, so a key bound to a tool's toggle still reaches its binding
			continue;
		switch (event.type)
		{
		case SDL_WINDOWEVENT:
			if (event.window.event == SDL_WINDOWEVENT_FOCUS_GAINED)
			{
				VID_UpdateAlwaysOnTop (); // QVR: keep the window on top only while focused
				Sys_ActivateKeyFilter(true);
				windowhasfocus = true;
				S_UnblockSound();
			}
			else if (event.window.event == SDL_WINDOWEVENT_FOCUS_LOST)
			{
				VID_UpdateAlwaysOnTop (); // QVR: keep the window on top only while focused
				windowhasfocus = false;
				if (!VR_HeadsetUp ()) // QVR: see above
					S_BlockSound();
				Sys_ActivateKeyFilter(false);
			}
			else if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
			{
				vid.width = event.window.data1;
				vid.height = event.window.data2;
				vid.resized = true;
			}
			break;
		case SDL_TEXTINPUT:
			IN_NoteActive (KD_KEYBOARD, CL_SeatDesk ()); // QVR: nameicons: (and the desk seat's)

			if (in_debugkeys.value)
				IN_DebugTextEvent(&event);

		// SDL2: We use SDL_TEXTINPUT for typing in the console / chat.
		// SDL2 uses the local keyboard layout and handles modifiers
		// (shift for uppercase, etc.) for us.
			{
				unsigned char *ch;
				for (ch = (unsigned char *)event.text.text; *ch; ch++)
					if ((*ch & ~0x7F) == 0)
						Char_Event (*ch);
			}
			break;
		case SDL_KEYDOWN:
		case SDL_KEYUP:
			down = (event.key.state == SDL_PRESSED);

			IN_NoteActive (KD_KEYBOARD, CL_SeatDesk ()); // QVR: nameicons: (and the desk seat's)

			if (in_debugkeys.value)
				IN_DebugKeyEvent(&event);

		// SDL2: we interpret the keyboard as the US layout, so keybindings
		// are based on key position, not the label on the key cap.
			key = IN_SDL2_ScancodeToQuakeKey(event.key.keysym.scancode);

		// also pass along the underlying keycode using the proper current layout for Y/N prompts.
			Key_EventWithKeycode (key, down, event.key.keysym.sym);
			break;

		case SDL_MOUSEBUTTONDOWN:
		case SDL_MOUSEBUTTONUP:
			if (event.button.button < 1 ||
			    event.button.button > Q_COUNTOF(buttonremap))
			{
				Con_Printf ("Ignored event for mouse button %d\n",
							event.button.button);
				break;
			}
			IN_NoteActive (KD_MOUSE, CL_SeatDesk ()); // QVR: nameicons: (and the desk seat's)
			if (key_dest == key_menu && VR_MenuSeat () == CL_SeatDesk ()) // QVR: (splitopts; mixedseats: the desk seat's menu)
				M_Mousemove (event.button.x, event.button.y);
			else if (key_dest == key_console)
				Con_Mousemove (event.button.x, event.button.y);
			Key_Event(buttonremap[event.button.button - 1], event.button.state == SDL_PRESSED);
			break;

		case SDL_MOUSEWHEEL:
			IN_NoteActive (KD_MOUSE, CL_SeatDesk ()); // QVR: nameicons: (and the desk seat's)
			if (event.wheel.y > 0)
			{
				Key_Event(K_MWHEELUP, true);
				Key_Event(K_MWHEELUP, false);
			}
			else if (event.wheel.y < 0)
			{
				Key_Event(K_MWHEELDOWN, true);
				Key_Event(K_MWHEELDOWN, false);
			}
			break;

		case SDL_MOUSEMOTION:
			IN_MouseMotion(event.motion.xrel, event.motion.yrel);
			break;

#if SDL_VERSION_ATLEAST(2, 0, 14)
		case SDL_CONTROLLERSENSORUPDATE:
			if (event.csensor.sensor == SDL_SENSOR_GYRO && IN_PadForInstance (event.csensor.which)) // QVR: any pad's
			{
				joypad_t *pad = IN_PadForInstance (event.csensor.which); // QVR: splitscreen: the sensor's pad
				float prev_yaw = pad->gyro_yaw;
				float prev_pitch = pad->gyro_pitch;

				if (pad == joy_primary && IN_UpdateGyroCalibration (event.csensor.data)) // QVR: the calibration: pad 0's
					break;

				if (!gyro_turning_axis.value)
					pad->gyro_yaw = event.csensor.data[1] - gyro_calibration_y.value; // yaw // QVR: splitscreen: the pad's
				else
					pad->gyro_yaw = -(event.csensor.data[2] - gyro_calibration_z.value); // roll // QVR: splitscreen: the pad's
				pad->gyro_pitch = event.csensor.data[0] - gyro_calibration_x.value;

				// Save unfiltered magnitude to display in the UI
				pad->gyro_raw_mag = RAD2DEG (sqrt (pad->gyro_yaw*pad->gyro_yaw + pad->gyro_pitch*pad->gyro_pitch)); // QVR: splitscreen: the pad's

				pad->gyro_yaw = IN_FilterGyroSample (prev_yaw, pad->gyro_yaw); // QVR: splitscreen: the pad's
				pad->gyro_pitch = IN_FilterGyroSample (prev_pitch, pad->gyro_pitch);
			}
			break;

#endif // SDL_VERSION_ATLEAST(2, 0, 14)

		case SDL_CONTROLLERDEVICEADDED:
			if (!IN_RemapJoystick ())
				IN_UseController (event.jdevice.which);
			IN_RefreshExtraPads (); // QVR: splitscreen: or opened as another pad
			break;
		case SDL_CONTROLLERDEVICEREMOVED:
		case SDL_CONTROLLERDEVICEREMAPPED:
			if (!IN_RemapJoystick ())
				IN_SetupJoystick ();
			IN_RefreshExtraPads (); // QVR: splitscreen: the other pads' gone ones closed
			break;
#if SDL_VERSION_ATLEAST (2, 0, 14)
		case SDL_LOCALECHANGED:
			if (!q_strcasecmp (language.string, "auto"))
				language.callback (&language);
			break;
#endif

		case SDL_QUIT:
			VID_QuitBegin (); // QVR
			CL_Disconnect ();
			Sys_Quit ();
			break;

		default:
			break;
		}
	}
	CL_SeatSet (seat); // QVR
}

