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

*/

// QVR BEGIN: includes (the includes rounds: quakedef.h split; the VR API)
#include "q_version.h"
#include "q_stdinc.h"
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#ifdef USE_SSE2
#include <emmintrin.h> // (its SSE2 paths)
#endif
#include "cvar.h"
#include "vid.h"
#include "screen.h"
#include "client.h"
#include "host.h"
#include "vr/vr_tracy.h" // QVR: the frame loop's zones
#include "vr/vr_api_host.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_fs.h"
// QVR END: includes
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#else
#include "SDL.h"
#endif
#include <stdio.h>

static void Sys_AtExit (void)
{
	SDL_Quit();
}

static void Sys_InitSDL (void)
{
	SDL_version v;
	SDL_version *sdl_version = &v;
	SDL_GetVersion(&v);

	Sys_Printf("Found SDL version %i.%i.%i\n",sdl_version->major,sdl_version->minor,sdl_version->patch);

	if (SDL_Init(0) < 0) {
		Sys_Error("Couldn't init SDL: %s", SDL_GetError());
	}
	atexit(Sys_AtExit);
}

/*
==================
Sys_WaitUntil
==================
*/
static double Sys_WaitUntil (double endtime)
{
	static double estimate = 1e-3;
	static double mean = 1e-3;
	static double m2 = 0.0;
	static double count = 1.0;

	double now = Sys_DoubleTime ();
	double before, observed, delta, stddev;
	qboolean hires; // QVR

	endtime -= 1e-6; // allow finishing 1 microsecond earlier than requested

	hires = VR_HiResSleepUntil (endtime, &now); // QVR: one sleep on a high-resolution timer (vr/vr_sleep.cpp); without one, SDL_Delay's below
	while (!hires && now + estimate < endtime) // QVR: !hires
	{
		before = now;
		SDL_Delay (1);
		now = Sys_DoubleTime ();

		// Determine Sleep(1) mean duration & variance using Welford's algorithm
		// https://blog.bearcats.nl/accurate-sleep-function/
		if (count < 1e6) // skip this if we already have more than enough samples
		{
			++count;
			observed = now - before;
			delta = observed - mean;
			mean += delta / count;
			m2 += delta * (observed - mean);
			stddev = sqrt (m2 / (count - 1.0));
			estimate = mean + 1.5 * stddev;

			// Previous frame-limiting code assumed a duration of 2 msec.
			// We don't want to burn more cycles in order to be more accurate
			// in case the actual duration is higher.
			estimate = q_min (estimate, 2e-3);
		}
	}
	
	while (now < endtime)
	{
#ifdef USE_SSE2
		_mm_pause (); _mm_pause (); _mm_pause (); _mm_pause ();
		_mm_pause (); _mm_pause (); _mm_pause (); _mm_pause ();
		_mm_pause (); _mm_pause (); _mm_pause (); _mm_pause ();
		_mm_pause (); _mm_pause (); _mm_pause (); _mm_pause ();
#endif
		now = Sys_DoubleTime ();
	}
	
	return now;
}

/*
==================
Sys_Throttle
==================
*/
static double Sys_Throttle (double oldtime)
{
	return Sys_WaitUntil (oldtime + Host_GetFrameInterval ());
}

// QVR: DEFAULT_MEMORY (the 384 MiB hunk) is gone: the hunk is the heap (archive/ROUND25.md, "nohunk")

static quakeparms_t	parms;

// On OS X we call SDL_main from the launcher, but SDL2 doesn't redefine main
// as SDL_main on OS X anymore, so we do it ourselves.
#if defined(__APPLE__)
#define main SDL_main
#endif

int main(int argc, char *argv[])
{
// QVR: int t (the -heapsize parse) is gone
	double		time, oldtime, newtime;

	host_parms = &parms;
	parms.basedir = ".";

	parms.argc = argc;
	parms.argv = argv;

	parms.errstate = 0;

	COM_InitArgv(parms.argc, parms.argv);

	// QVR BEGIN: dedicated builds have no interactive frame loop.
#ifdef QVR_DEDICATED
	isDedicated = true;
	if (COM_CheckParm ("--version"))
	{
		printf ("Quake VR dedicated server %s\n", VR_BuildInfo ());
		return 0;
	}
#else
	isDedicated = (COM_CheckParm("-dedicated") != 0);
#endif
	// QVR END

	// QVR BEGIN: the frame loop's VR hooks
	{ // QVR: on Android (or -fakeandroid on the PC) the external files folder and the Android crash handler (vr_android.cpp)
		const char *androidBase = VR_AndroidStart (argc, argv);
		if (androidBase)
			parms.basedir = androidBase;
	}

	VR_InstallCrashHandler (); // QVR: a crash or fatal error writes a report with its stack (quakevr/crash; vr_crash.cpp)

	// QVR END
	Sys_InitSDL ();

	Sys_Init();
	VR_TimeStart (); // QVR: start-up timing (vr_startup_times)

	Sys_Printf("Initializing Ironwail v%s\n", IRONWAIL_VER_STRING);
	Sys_Printf("Quake VR %s\n", VR_BuildInfo ()); // QVR

	// QVR: no -heapsize block: the hunk and the cache are the heap (archive/ROUND25.md, "nohunk")
	if (COM_CheckParm ("-heapsize") || COM_CheckParm ("-minmemory"))
		Sys_Printf ("-heapsize and -minmemory are ignored: the hunk is the heap\n");

	Sys_Printf("Host_Init\n");
	VR_TimeMark ("SDL, heap"); // QVR
	Host_Init();

	oldtime = Sys_DoubleTime();
	if (isDedicated)
	{
		while (1)
		{
			newtime = Sys_DoubleTime ();
			time = newtime - oldtime;

			// QVR BEGIN: the frame loop's VR hooks
			// QVR: with host_fixedtick, a frame each server tick (72 Hz) rather than sys_ticrate's (20 Hz): every
			// move a client sends is used, and the clients' updates come evenly
			const double ticrate = host_fixedtick.value && host_netinterval ? q_min ((double)sys_ticrate.value, host_netinterval) : sys_ticrate.value;
			while (time < ticrate )
			// QVR END
			{
				SDL_Delay(1);
				newtime = Sys_DoubleTime ();
				time = newtime - oldtime;
			}

			newtime = Sys_Throttle (oldtime);
			time = newtime - oldtime;

			Host_Frame (time);
			oldtime = newtime;
		}
	}
#ifndef QVR_DEDICATED // QVR: interactive loop only
	else
	while (1)
	{
		/* If we have no input focus at all, sleep a bit */
		// QVR BEGIN: the frame loop's VR hooks
		// QVR: never while VR runs (the runtime's xrWaitFrame paces the frames; the headset needs every one), nor for a
		// test run in the background (its hidden window), unless vr_debug_window_unfocused acts out a lost focus; nor
		// with Window Frame Rate When Not Focused at Same as When Focused (vr_window_unfocused_rate 1)
		const qboolean testbg = getenv ("QVR_TEST_BACKGROUND") != NULL;
		const qboolean unfocused = !VR_UnfocusedFullRate () && (VR_DebugWindowUnfocused () || (!testbg && !VID_HasMouseOrInputFocus ()));
		// QVR: profiling builds: the loop's waits outside the host frame as zones (perf 2026-11-09: hitches between frames)
		if ((unfocused || (cl.paused && !testbg)) && !VR_HeadsetUp ())
		// QVR END
		{
			VR_TRACY_DETAIL (1, "frame: unfocused sleep", SDL_Delay(16)); // QVR: a profiling zone
		}
		/* If we're minimised, sleep a bit more */
		if (VID_IsMinimized() && !VR_HeadsetUp () && !getenv ("QVR_TEST_BACKGROUND")) // QVR: a test run's hidden window draws too
		{
			scr_skipupdate = 1;
			VR_TRACY_DETAIL (1, "frame: minimized sleep", SDL_Delay(32)); // QVR: a profiling zone
		}
		else
		{
			scr_skipupdate = 0;
		}

		VR_TRACY_DETAIL (1, "frame: throttle", newtime = Sys_Throttle (oldtime)); // QVR: a profiling zone
		time = newtime - oldtime;

		Host_Frame (time);

		oldtime = newtime;
	}
#endif // QVR: interactive loop only

	return 0;
}
