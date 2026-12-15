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
// Synchronous local presentation and settings at the host boundary.
#include "q_stdinc.h"
#include "q_version.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "host.h"
#include "host_local.h"
#include "console.h"
#include "keys.h"
#include "client.h"
#include "screen.h"
#include "glquake.h"
#include "vr/vr_api_client.h"
#include "vr/vr_api_config.h"

#include "vr/iw/host_clearseats.c"

static qboolean WritePrimaryConfig (const char *name)
{
	cfgtext_t	*f; // QVR: the config's text, built in memory (cfgtext.h), then written (VR_ConfigFileWrite)

	if (host_initialized && !host_parms->errstate)
	{
		char fullname[MAX_OSPATH];
		const qboolean mainconfig = !strcmp (name, CONFIG_NAME); // QVR: merged with another copy's changes
		q_snprintf (fullname, sizeof (fullname), "%s/%s", com_gamedir, name);
		// QVR BEGIN: another copy's changes merged; the text built in memory
		if (mainconfig)
			VR_ConfigMergeOthers (fullname);
		f = VR_CfgTextNew (); // QVR: the text in memory, written whole by VR_ConfigFileWrite
		// QVR END

		Key_WriteBindings (f);
		VR_MenuSavePositions (); // QVR: the VR pages' selections and scrolls, into their cvar
		VR_ScenarioConfigWrite (1); // QVR: a test scene's settings written as they were before it (vr/vr_scenario.cpp)
		VR_ServerRulesConfigWrite (1); // QVR: a remote server's rules written as the player's own (vr/vr_serverrules.cpp)
		Cvar_WriteVariables (f);
		// QVR BEGIN: the settings as written (a test scene's still swapped in), for VR_ConfigWritten
		if (mainconfig)
			VR_ConfigNoteWrite (); // QVR: the settings as written (a test scene's still swapped in), for VR_ConfigWritten
		VR_ServerRulesConfigWrite (0);
		VR_ScenarioConfigWrite (0);
		// QVR END

		//johnfitz -- extra commands to preserve state
		CfgText_Printf (f, "vid_restart\n"); // QVR: into the text
		if (CL_SeatInputOf (0)->mlook.state & 1) CfgText_Printf (f, "+mlook\n"); // QVR: seat 0's (the config is the first player's)
		//johnfitz

		// QVR BEGIN: written to a temporary file, then replacing the config in one step (a full disk, a failed write or
		// a crash while writing never leaves a half-written config): here, or on a job during a Save Default
		// (VR_ConfigFileWrite: "Wrote <name>." or why not, once written; vr/vr_configsave.cpp)
		if (mainconfig)
			VR_ConfigNoteLive (); // the settings as they are now, for VR_ConfigWritten once the file is in place
		return VR_ConfigFileWrite (f, name, fullname, mainconfig) != 0; // QVR: the caller told of a failed write
		// QVR END
	}
	return false; // QVR: the caller told of a failed write
}


// Settings belong to the primary seat even if another player opened the menu.
static qboolean WriteConfig (const char *name)
{
	VR_ConfigSaveWait (1);
	const int was = CL_SeatSet (0);
	const qboolean ok = WritePrimaryConfig (name);
	CL_SeatSet (was);
	return ok;
}

static void ClearPrints (void)
{
	for (int i = 0; i < MAX_SPLITSEATS; ++i)
		SCR_SeatHudOf (i)->centertime_off = 0;
}

static void EndGame (qboolean error)
{
	clientseat_t *primary = CL_SeatNetIfMade (0);
	if (!error && primary->cstatic.demonum != -1 && primary->cstatic.demoloop)
		CL_NextDemo ();
	else
		CL_Disconnect ();
	if (error)
	{
		primary->cstatic.demonum = -1;
		primary->cstate.intermission = 0;
	}
}

const host_local_t cl_host = {
	.count = MAX_SPLITSEATS,
	.current = CL_SeatIndex,
	.selectSeat = CL_SeatSet,
	.menuOpened = VR_MenuSeatNote,
	.forward = CL_ForwardCommand,
	.print = Con_PresentLine,
	.link = Con_PresentLink,
	.addCompletion = Con_AddToTabList,
	.writeConfig = WriteConfig,
	.waitConfig = VR_ConfigSaveWait,
	.clearPrints = ClearPrints,
	.clearBoxes = R_ClearBoundingBoxes,
	.clearSky = Sky_ClearAll,
	.clearSeats = ClearSeats,
	.endLoading = SCR_EndLoadingPlaque,
	.endGame = EndGame,
};
