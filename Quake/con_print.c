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
// console.c

// QVR: console formatting and output for every host.
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "console.h"
#include "host_local.h"
#include "host.h"
#include "cvar_type.h"
#include "vr/vr_api_runtime.h"

#define MAXPRINTMSG 4096

static const char *Con_StripControlPrefixes (const char *txt)
{
	// colored text
	if (txt[0] == 1 || txt[0] == 2)
		txt++;

	// [skipnotify]
	if (!Q_strncmp (txt, "[skipnotify]", 12))
		txt += 12;

	return txt;
}


qboolean Con_Ready (void)
{
	const host_local_t *local = Host_LocalClient ();
	return local && *local->consoleReady;
}

void Con_OfferCompletion (const char *name, const char *partial, const char *type)
{
	const host_local_t *local = Host_LocalClient ();
	if (local)
		local->addCompletion (name, partial, type);
}

static void Con_Emit (const char *msg, qboolean safe)
{
	const host_local_t *local;
	Sys_Printf ("%s", Con_StripControlPrefixes (msg));
	if (!VR_OnMainThread ())
		return; // Background threads only write to the log.
	VR_TestConsolePrint (msg);
	local = Host_LocalClient ();
	if (local)
		local->print (msg, safe);
	VR_TestVerdictPrint (msg); // QVR: a test's verdict also under its command's name (vr/vr_testverdict.cpp)
}

void Con_Printf (const char *fmt, ...)
{
	va_list args;
	char msg[MAXPRINTMSG];
	va_start (args, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, args);
	va_end (args);
	Con_Emit (msg, false);
}

void Con_SafePrintf (const char *fmt, ...)
{
	va_list args;
	char msg[MAXPRINTMSG];
	va_start (args, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, args);
	va_end (args);
	Con_Emit (msg, true);
}

void Con_DPrintf (const char *fmt, ...)
{
	va_list args;
	char msg[MAXPRINTMSG];
	if (!developer.value)
		return;
	va_start (args, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, args);
	va_end (args);
	Con_Emit (msg, true);
}

void Con_DPrintf2 (const char *fmt, ...)
{
	va_list args;
	char msg[MAXPRINTMSG];
	if (developer.value < 2)
		return;
	va_start (args, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, args);
	va_end (args);
	Con_Emit (msg, false);
}

void Con_Warning (const char *fmt, ...)
{
	va_list args;
	char msg[MAXPRINTMSG];
	va_start (args, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, args);
	va_end (args);
	Con_Emit ("\x02Warning: ", true);
	Con_Emit (msg, false);
}

void Con_DWarning (const char *fmt, ...)
{
	va_list args;
	char msg[MAXPRINTMSG];
	if (!developer.value)
		return;
	va_start (args, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, args);
	va_end (args);
	Con_Emit ("\x02Warning: ", true);
	Con_Emit (msg, false);
}

void Con_LinkPrintf (const char *addr, const char *fmt, ...)
{
	va_list args;
	char msg[MAXPRINTMSG];
	va_start (args, fmt);
	q_vsnprintf (msg, sizeof(msg), fmt, args);
	va_end (args);
	const host_local_t *local = VR_OnMainThread () ? Host_LocalClient () : NULL;
	if (local)
	{
		local->link (addr, msg);
		return;
	}
	Con_Emit (msg, true);
}
