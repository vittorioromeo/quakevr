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
#include "host_session.h"
#include "vid.h"
#include "q_sound.h"
#include "net_loop.h"
#include "console.h"
#include "keys.h"
#include "client.h"
#include "screen.h"
#include "menu.h"
#include "input.h"
#include "strl_fn.h"
#include "gl_model_view.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_host.h"
#include "glquake.h"
#include "vr/vr_api_client.h"
#include "vr/vr_api_config.h"
#include "vr/vr_map_authority.h" // QVR: VR_HostsWorld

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

// QVR: a save loaded (Host_Loadgame_f): as CL_Disconnect, the crouch toggle kept
static void LoadDisconnect (void)
{
	VR_CrouchLoading (1);
	CL_Disconnect ();
	VR_CrouchLoading (0);
}

// Scoped by the command dispatcher, including server-sent reconnect on a secondary connection.
static clientseat_t *CommandClient (void)
{
	return CL_SeatNetOf (CL_SeatIndex ());
}

/*
==================
Host_Reconnect_f

This command causes the client to wait for the signon messages again.
This is sent just before a server changes levels
==================
*/
static void Host_Reconnect_f (void)
{
	client_static_t *demo = &CommandClient ()->cstatic;
	if (demo->demoplayback)	// cross-map demo playback fix from Baker
		return;

	if (!CL_SeatHeadless ()) // QVR: (the loading plaque is seat 0's screen)
		SCR_BeginLoadingPlaque ();
	if (demo->signon == SIGNONS && !VR_HostsWorld ()) // QVR: (in his game: not the first join, Host_Connect_f)
		VR_OnRemoteLevelChange ();
	CL_ClearSignons ();		// need new connection messages
}

/*
=====================
Host_Connect_f

User command to connect to server
=====================
*/
static void Host_Connect_f (void)
{
	client_static_t *demo = &CommandClient ()->cstatic;
	char	name[MAX_QPATH];

	demo->demonum = -1;		// stop demo loop in case this fails
	if (demo->demoplayback)
	{
		CL_StopPlayback ();
		CL_Disconnect ();
	}
	q_strlcpy (name, Cmd_Argv(1), sizeof(name));
	CL_EstablishConnection (name);
	Host_Reconnect_f ();
}


/*
==================
Host_Viewmodel_f
==================
*/
static void Host_Viewmodel_f (void)
{
	int index;
	float *frame = Host_Session ()->viewFrame (&index);
	qmodel_t	*m;

	if (!frame || index < 0 || index >= MAX_MODELS)
		return;

	m = Mod_ForName (Cmd_Argv(1), false);
	if (!m)
	{
		Con_Printf ("Can't load %s\n", Cmd_Argv(1));
		return;
	}

	*frame = 0;
	CommandClient ()->cstate.model_precache[index] = m;
}

/*
==================
Host_Viewframe_f
==================
*/
static void Host_Viewframe_f (void)
{
	int index;
	float *frame = Host_Session ()->viewFrame (&index);
	int		f;
	qmodel_t	*m;

	if (!frame || index < 0 || index >= MAX_MODELS)
		return;
	m = CommandClient ()->cstate.model_precache[index];
	if (!m || m->type != mod_alias || !m->numframes)
		return;

	f = atoi(Cmd_Argv(1));
	if (f < 0)
		f = 0;
	if (f >= m->numframes)
		f = m->numframes - 1;

	*frame = f;
}

static void PrintFrameName (qmodel_t *m, int frame)
{
	aliashdr_t 			*hdr;
	maliasframedesc_t	*pframedesc;

	hdr = (aliashdr_t *)Mod_Extradata (m);
	if (!hdr)
		return;
	pframedesc = &hdr->frames[frame];

	Con_Printf ("frame %i: %s\n", frame, pframedesc->name);
}

/*
==================
Host_Viewnext_f
==================
*/
static void Host_Viewnext_f (void)
{
	int index;
	float *frame = Host_Session ()->viewFrame (&index);
	qmodel_t	*m;

	if (!frame || index < 0 || index >= MAX_MODELS)
		return;
	m = CommandClient ()->cstate.model_precache[index];
	if (!m || m->type != mod_alias || !m->numframes)
		return;

	*frame = *frame + 1;
	if (*frame >= m->numframes)
		*frame = m->numframes - 1;

	PrintFrameName (m, *frame);
}

/*
==================
Host_Viewprev_f
==================
*/
static void Host_Viewprev_f (void)
{
	int index;
	float *frame = Host_Session ()->viewFrame (&index);
	qmodel_t	*m;

	if (!frame || index < 0 || index >= MAX_MODELS)
		return;

	m = CommandClient ()->cstate.model_precache[index];
	if (!m || m->type != mod_alias || !m->numframes)
		return;

	*frame = *frame - 1;
	if (*frame < 0)
		*frame = 0;

	PrintFrameName (m, *frame);
}

/*
===============================================================================

DEMO LOOP CONTROL

===============================================================================
*/

/*
==================
Host_Startdemos_f
==================
*/
static void Host_Startdemos_f (void)
{
	client_static_t *demo = &CommandClient ()->cstatic;
	int		i, c;


	c = Cmd_Argc() - 1;
	if (c > MAX_DEMOS)
	{
		Con_Printf ("Max %i demos in demoloop\n", MAX_DEMOS);
		c = MAX_DEMOS;
	}
	Con_Printf ("%i demo(s) in loop\n", c);

	for (i = 1; i < c + 1; i++)
		q_strlcpy (demo->demos[i-1], Cmd_Argv(i), sizeof(demo->demos[0]));

	if (!VR_HostsWorld () && demo->demonum != -1 && !demo->demoplayback)
	{
		/* QVR: the attract-mode demos never play (the author's decision, 2026-11-19: neither on PC nor Quest, VR or
		   flat; cl_startdemos is ignored): startdemos (quake.rc, a mod's quake.rc) goes straight to the menu. An
		   explicit playdemo, timedemo or demos still plays. */
		Cbuf_InsertText ("menu_main\n");
		demo->demonum = -1; // QVR: was the cl_startdemos check and CL_NextDemo
		return;
	}
	else
	{
		demo->demonum = -1;
	}
}

/*
==================
Host_Demos_f

Return to looping demos
==================
*/
static void Host_Demos_f (void)
{
	client_static_t *demo = &CommandClient ()->cstatic;
	if (demo->demonum == -1)
		demo->demonum = 1;
	CL_Disconnect_f ();
	CL_NextDemo ();
}

/*
==================
Host_Stopdemo_f

Return to looping demos
==================
*/
static void Host_Stopdemo_f (void)
{
	client_static_t *demo = &CommandClient ()->cstatic;
	if (!demo->demoplayback)
		return;
	CL_StopPlayback ();
	CL_Disconnect ();
}

/*
==================
Host_Resetdemos

Clear looping demo list (called on game change)
==================
*/
static void Host_Resetdemos (void)
{
	client_static_t *demo = &CommandClient ()->cstatic;
	memset (demo->demos, 0, sizeof (demo->demos));
	demo->demonum = 0;
}


#include "vr/iw/gl_model_surfhash.c"

static void InitLocalClient (void)
{
	// The interactive host starts with its primary client disconnected. Other seats
	// are initialized when they join, and dedicated processes have no local client.
	CommandClient ()->cstatic.state = ca_disconnected;
	Cmd_AddCommand ("mod_surfhash", Mod_SurfHash_f);
	Cmd_AddCommand ("connect", Host_Connect_f);
	Cmd_AddCommand_Console ("reconnect", Host_Reconnect_f);
	Cmd_AddCommand ("startdemos", Host_Startdemos_f);
	Cmd_AddCommand ("demos", Host_Demos_f);
	Cmd_AddCommand ("stopdemo", Host_Stopdemo_f);

	Cmd_AddCommand ("viewmodel", Host_Viewmodel_f);
	Cmd_AddCommand ("viewframe", Host_Viewframe_f);
	Cmd_AddCommand ("viewnext", Host_Viewnext_f);
	Cmd_AddCommand ("viewprev", Host_Viewprev_f);
}

static qboolean ConfirmQuit (void)
{
	if (key_dest == key_console || getenv ("QVR_TEST_BACKGROUND"))
		return true;
	M_Menu_Quit_f ();
	return false;
}

static void QuitClient (void)
{
	// Avoid redrawing the console over the last frame during disconnect.
	scr_disabled_for_loading = true;
	VID_QuitBegin ();
	CL_Disconnect ();
}

static qboolean Connected (void)
{
	return CommandClient ()->cstatic.state == ca_connected;
}

static qboolean InDemo (void)
{
	return CommandClient ()->cstatic.demoplayback;
}

static void PauseDemo (void)
{
	client_static_t *demo = &CommandClient ()->cstatic;
	demo->demopaused = !demo->demopaused;
}

static qboolean InIntermission (void)
{
	return CommandClient ()->cstate.intermission != 0;
}

static qboolean PrintMap (qboolean verbose)
{
	clientseat_t *seat = CommandClient ();
	if (seat->cstatic.state != ca_connected)
		return false;
	if (verbose)
		Con_Printf ("Current map: %s ( %s )\n", seat->cstate.levelname, seat->cstate.mapname);
	else
		Con_Printf ("\"mapname\" is \"%s\"\n", seat->cstate.mapname);
	return true;
}

static qboolean ConfirmLoad (void)
{
	return SCR_ModalMessage ("Load last save? (y/n)", 0.f);
}

static void StopLoop (void)
{
	CommandClient ()->cstatic.demonum = -1;
}

static void Activate (void)
{
	IN_Activate ();
	key_dest = key_game;
}

static void CloseMenu (void)
{
	if (key_dest == key_menu)
		M_ToggleMenu_f ();
}

static void FinishLoad (qboolean connect)
{
	if (connect)
	{
		CL_EstablishConnection ("local");
		Host_Reconnect_f ();
	}
	if (key_dest == key_game)
		IN_Activate ();
}

static void ConnectMap (const char *parms)
{
	q_strlcpy (CommandClient ()->cstatic.spawnparms, parms, MAX_MAPSTRING);
	Cmd_ExecuteString ("connect local", src_command);
}

static int AllowsInput (int multiplayer)
{
    return (!VR_RuntimeMenuPause () && !VR_SeatMenusPause () &&
        (multiplayer || key_dest == key_game || VR_MenuRunsGame ()));
}
static double FrameInterval (void)
{
	if (VR_Unpaced ()) // QVR: a test run's fixed-step frames, as fast as they come (vr_mock_fast)
		return 0.0;

	if (VR_HeadsetUp ()) // QVR: the runtime paces a headset; host_maxfps (Frame Rate Limit) is the flat screen's only, never a cap on it (fpscap)
		return 0.0;

	const client_static_t *state = &CommandClient ()->cstatic;
	if ((host_maxfps.value || state->state == ca_disconnected) && !state->timedemo)
	{
		float maxfps;
		if (state->state == ca_disconnected) // QVR: the runtime paces a headset
		{
			maxfps = vid.refreshrate ? vid.refreshrate : 60.f;
			if (host_maxfps.value)
				maxfps = q_min (maxfps, host_maxfps.value);
			maxfps = CLAMP (10.f, maxfps, 1000.f);
		}
		else
		{
			maxfps = CLAMP (10.f, host_maxfps.value, 1000.f);
		}

		if (VR_ReflexPaces (1.0 / maxfps)) // QVR: NVIDIA Reflex's sleep mode limits the frames itself (vr/vr_reflex.cpp)
			return 0.0;
		return 1.0 / maxfps;
	}

	VR_ReflexPaces (0.0); // QVR: (no cap: Reflex's sleep mode none either)
	return 0.0;
}

const host_local_t cl_host = {
	.frameInterval = FrameInterval,
	.allowsInput = AllowsInput,
	.models = &gl_model_view,
	.browserAddressCount = VR_BrowserAddressCount,
	.browserAddress = VR_BrowserAddress,
	.browserSearchDone = VR_BrowserSearchDone,
	.consoleReady = &con_initialized,
	.joinMix = S_MixJoinAt,
	.loopback = &loop_driver,
	.initClient = InitLocalClient,
	.resetDemos = Host_Resetdemos,
	.confirmQuit = ConfirmQuit,
	.quit = QuitClient,
	.connected = Connected,
	.inDemo = InDemo,
	.pauseDemo = PauseDemo,
	.intermission = InIntermission,
	.seatsPlaying = CL_SeatsInPlay,
	.printMap = PrintMap,
	.deferLoading = VR_LoadingDefer,
	.leaveLevel = VR_GateLeave, // QVR
	.buttonCommand = VR_GateButton, // QVR
	.loadingWaiting = VR_LoadingWaiting,
	.confirmLoad = ConfirmLoad,
	.freshStart = VR_OnFreshStart,
	.saveEquipment = VR_SaveFlashlightState,
	.stopLoop = StopLoop,
	.disconnect = CL_Disconnect,
	.loadDisconnect = LoadDisconnect,
	.activate = Activate,
	.loadCount = VR_LoadCount,
	.beginLoading = SCR_BeginLoadingPlaque,
	.closeMenu = CloseMenu,
	.finishLoad = FinishLoad,
	.connectMap = ConnectMap,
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
