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
// host_session.c -- common frame clock, error recovery, configuration and orderly shutdown.
#include "q_version.h"
#include "q_stdinc.h"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"
#include "net.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "host_session.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_api_host.h"
#include "vr/vr_api_config.h"
#include "vr/vr_api_runtime.h"

double host_lastrealtime;
int host_tickcount;
jmp_buf host_abortserver;
static host_session_t session;
static qboolean inerror;
void Host_BindSession (host_session_t value)
{
	session = value;
}
const host_session_t *Host_Session (void)
{
	return &session;
}
const host_local_t *Host_LocalClient (void)
{
	return session.view;
}
// 0 = no, 1 = ask, 2 = when dead, 3 = always
cvar_t sv_autoload = {"sv_autoload", "2", CVAR_ARCHIVE};

/*
===================
Host_GetFrameInterval
===================
*/
double Host_GetFrameInterval (void)
{
	const host_local_t *local = Host_LocalClient ();
	if (local)
		return local->frameInterval ();
	return host_maxfps.value ? 1.0 / CLAMP (10.f, host_maxfps.value, 1000.f) : 0.0;
}
int VR_HostAllowsInput (int multiplayer)
{
	const host_local_t *local = Host_LocalClient ();
	return !local || local->allowsInput (multiplayer);
}

/*
==================
Host_ClockTo -- QVR (setuppics, ROUND28): the clock at `t`, between two frames: what is told from realtime (the mock
poses, lights that pulse) is then the same from there on, however many frames went before. Forward only.
==================
*/
void Host_ClockTo (double t)
{
	if (t > realtime)
		realtime = host_lastrealtime = vr_gametime = t;
}

// QVR BEGIN: configuration files describe the local client, even while hosting.
qboolean Host_WriteConfigurationToFile (const char *name)
{
	const host_local_t *local = Host_LocalClient ();
	return local && local->writeConfig (name);
}
// QVR END
/*
===============
Host_WriteConfiguration

Writes key bindings and archived cvars to engine config file
QVR: and tunables.cfg. The one path for quit, a game change and the menu's Save Default (vr_propose_defaults: kept on
disk right away, should the game crash). True when both are on disk as they are now (false: -noconfigwrite, the
config not loaded, or a write failed; each prints why but -noconfigwrite).
===============
*/
qboolean Host_WriteConfiguration (void) // QVR: whether the config was written
{
	const host_local_t *local = Host_LocalClient (); // QVR BEGIN: finish outstanding local writes before checking flags
	if (local)
		local->waitConfig (1);
	// QVR END
	// QVR BEGIN: a second copy of the game (the motion review's re-evaluation) leaves the config alone. -evalcopy implies
	// -noconfigwrite: the copy is started with -evalcopy, so it never writes a config of its own (the line naming the
	// implication is printed once, COM_CheckParmImplied).
	if (COM_CheckParmImplied ("-noconfigwrite", "-evalcopy", "the evaluation's copy of the game never writes the config"))
		return false;
	if (config_not_loaded) // QVR: the saved config could not be run (Cmd_Exec_f): writing this game's defaults would lose it
	{
		Con_Printf ("Not writing %s: it was not loaded\n", CONFIG_NAME);
		return false;
	}
	const qboolean config = Host_WriteConfigurationToFile (CONFIG_NAME);
	const qboolean tunables = VR_TunablesWrite (); // QVR: tunables.cfg, the tuning constants set off their defaults (a development build)
	return config && tunables;
	// QVR END
}

/*
================
Host_EndGame
================
*/
void Host_EndGame (const char *message, ...)
{
	va_list		argptr;
	char		string[1024];

	va_start (argptr,message);
	q_vsnprintf (string, sizeof(string), message, argptr);
	va_end (argptr);
	Con_DPrintf ("Host_EndGame: %s\n",string);

	if (session.unwind)
		session.unwind ();
	// QVR BEGIN: only a local client has seats, demos and a display to restore.
	const host_local_t *local = Host_LocalClient ();
	if (local)
		local->selectSeat (0);
	if (session.shutdown)
		session.shutdown (false);
	if (!local)
		Sys_Error ("Host_EndGame: %s\n", string);
	NET_RestoreMessage ();
	local->endGame (false);
	// QVR END

	Temp_FreeToMark (0); // QVR: (as Host_Error)
	longjmp (host_abortserver, 1);
}

/*
================
Host_ReportError

This shuts down both the client and server
================
*/
void Host_ReportError (const char *error, ...)
{
	va_list		argptr;
	char		string[1024];


	if (inerror)
		Sys_Error ("Host_Error: recursively entered");
	inerror = true;

	if (session.unwind)
		session.unwind ();
	// QVR BEGIN: an error can interrupt any seat.
	const host_local_t *local = Host_LocalClient ();
	if (local)
	{
		local->selectSeat (0);
		local->endLoading ();
	}
	// QVR END

	va_start (argptr,error);
	q_vsnprintf (string, sizeof(string), error, argptr);
	va_end (argptr);
	Con_Printf ("Host_Error: %s\n",string);
	// QVR BEGIN: the Quest's game data from another version than the app: said again (vr_android.cpp)
	VR_AndroidDataNote (); // QVR: the Quest's game data from another version than the app: said again (vr_android.cpp)
	{
		// QVR: where it came from (the caller's stack, symbols from ironwail.pdb; vr_crash.cpp)
		char stack[1024];
		if (VR_DescribeCallers (stack, sizeof (stack), 1, 10))
			Con_Printf ("  from %s\n", stack);
	}
	// QVR END

	if (session.shutdown)
		session.shutdown (false);

	// QVR BEGIN: dedicated hosts exit without touching a view.
	if (!local)
		Sys_Error ("Host_Error: %s\n", string);
	NET_RestoreMessage ();
	local->endGame (true);
	// QVR END

	inerror = false;

	Temp_FreeToMark (0); // QVR: whatever held temporary lists (a touch's QuakeC that erred) is unwound
	longjmp (host_abortserver, 1);
}

/*
==================
Host_Quit_f
==================
*/
void Host_Quit_f (void)
{
	// QVR BEGIN: a local view can request confirmation and disconnect before shutdown.
	const host_local_t *local = Host_LocalClient ();
	if (local && !local->confirmQuit ())
		return;
	VR_TimeQuitBegin ();
	if (local)
		local->quit ();
	// QVR END
	VR_TimeQuitMark ("client disconnected"); // QVR
	session.shutdown (false);
	VR_TimeQuitMark ("server shut down"); // QVR

	Sys_Quit ();
}

const debug_queries_t *Host_DebugQueries (void)
{
	return &session.debug;
}
