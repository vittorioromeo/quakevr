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

// QVR BEGIN: includes (the includes rounds: quakedef.h split; the VR API; the download fences' socket headers)
#include "q_version.h"
#include "q_stdinc.h"
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "net.h"
#include "cmd.h"
#include "progs.h"
#include "savedata.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "vr/vr_textedit.h"
#include "vr/vr_profile.h"
#include "host.h"
#include "host_local.h"
#include "keys.h" // MAXCMDLINE
#include "filelist.h"
#include "download.h"
#include "vr/vr_alloccount.h"
#include "q_sdl.h"
#include "vr/vr_tracy.h"
#include "q_ctype.h"
#include "json.h"
#include "vr/vr_api_host.h"
#include "vr/vr_levelexit.h" // QVR
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_api_progs.h"
#include "vr/vr_api_coopsave.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_client.h"
#include "vr/vr_api_content.h"
#include "cvar_type.h"
#include <time.h>
#ifndef WITHOUT_CURL
#include "q_winsock.h" // (before curl.h, whose <winsock2.h> is all of <windows.h>; inet_pton, sockaddr_in6: Download_LocalHost)
#include <curl/curl.h>
#ifndef _WIN32
#include <arpa/inet.h>
#include <netinet/in.h>
#endif
#endif
// QVR END
#define MAX_URL	2048

extern cvar_t	pausable;
extern cvar_t	nomonsters;

#include "host_session.h" // QVR: save preference and session shutdown
int	current_skill;

// QVR: quit and disconnect coordinated by host_session.c

// QVR: map and content indexing moved to filelist.c
//==============================================================================

/*
=============
Host_Mapname_f -- johnfitz
=============
*/
static void Host_Mapname_f (void)
{
	if (sv.active)
	{
		Con_Printf ("\"mapname\" is \"%s\"\n", sv.name);
		return;
	}

	// QVR BEGIN: a remote map belongs to the calling seat.
	if (Host_LocalClient () && Host_LocalClient ()->printMap (false))
		return;
	// QVR END
	Con_Printf ("no map loaded\n");
}

/*
==================
Host_Status_f
==================
*/
static void Host_Status_f (void)
{
	void	(*print_fn) (const char *fmt, ...)
				 FUNCP_PRINTF(1,2);
	client_t	*client;
	int			seconds;
	int			minutes;
	int			hours = 0;
	int			j;

	if (cmd_source == src_command)
	{
		if (!sv.active)
		{
			Cmd_ForwardToServer ();
			return;
		}
		print_fn = Con_Printf;
	}
	else
		print_fn = SV_ClientPrintf;

	print_fn ("host:    %s\n", Cvar_VariableString ("hostname"));
	print_fn ("version: %4.2f\n", VERSION);
	if (tcpipAvailable)
		print_fn ("tcp/ip:  %s\n", my_tcpip_address);
	if (ipxAvailable)
		print_fn ("ipx:     %s\n", my_ipx_address);
	print_fn ("map:     %s\n", sv.name);
	print_fn ("players: %i active (%i max)\n\n", net_activeconnections, svs.maxclients);
	for (j = 0, client = svs.clients; j < svs.maxclients; j++, client++)
	{
		if (!client->active)
			continue;
		seconds = (int)(net_time - NET_QSocketGetTime(client->netconnection));
		minutes = seconds / 60;
		if (minutes)
		{
			seconds -= (minutes * 60);
			hours = minutes / 60;
			if (hours)
				minutes -= (hours * 60);
		}
		else
			hours = 0;
		// QVR (MP_PLAN B17): each player's ping too, the server's measure of his moves (as `ping`'s)
		print_fn ("#%-2u %-16.16s  %3i  %2i:%02i:%02i  %4i ms\n", j+1, client->name, (int)client->edict->v.frags, hours, minutes, seconds, VR_ClientPingMs (j));
		print_fn ("   %s\n", NET_QSocketGetAddressString(client->netconnection));
	}
}

/*
==================
Host_God_f

Sets client to godmode
==================
*/
#include "vr/iw/host_cmd_heldcmds.c" // QVR: SV_HeldUntilSpawned: (test scripts) a player cheat sent before the spawn is held until then (moved out as it was)

static void Host_God_f (void)
{
	if (cmd_source == src_command)
	{
		Cmd_ForwardToServer ();
		return;
	}

	if (pr_global_struct->deathmatch)
		return;
	if (SV_HeldUntilSpawned ()) // QVR
		return;

	//johnfitz -- allow user to explicitly set god mode to on or off
	switch (Cmd_Argc())
	{
	case 1:
		sv_player->v.flags = (int)sv_player->v.flags ^ FL_GODMODE;
		if (!((int)sv_player->v.flags & FL_GODMODE) )
			SV_ClientPrintf ("godmode OFF\n");
		else
			SV_ClientPrintf ("godmode ON\n");
		break;
	case 2:
		if (Q_atof(Cmd_Argv(1)))
		{
			sv_player->v.flags = (int)sv_player->v.flags | FL_GODMODE;
			SV_ClientPrintf ("godmode ON\n");
		}
		else
		{
			sv_player->v.flags = (int)sv_player->v.flags & ~FL_GODMODE;
			SV_ClientPrintf ("godmode OFF\n");
		}
		break;
	default:
		Con_Printf("god [value] : toggle god mode. values: 0 = off, 1 = on\n");
		break;
	}
	//johnfitz
}

// QVR BEGIN: infstamina, the infinite stamina cheat (god's rules; vr_fatigue.cpp)
/*
==================
Host_InfStamina_f

QVR: infstamina: every stamina the player has stays full (vr_fatigue.cpp). God's rules: not in deathmatch, his own.
==================
*/
static void Host_InfStamina_f (void)
{
	qboolean on;

	if (cmd_source == src_command)
	{
		Cmd_ForwardToServer ();
		return;
	}

	if (pr_global_struct->deathmatch)
		return;
	if (SV_HeldUntilSpawned ())
		return;

	switch (Cmd_Argc())
	{
	case 1:
		on = !VR_InfiniteStamina (sv_player);
		break;
	case 2:
		on = Q_atof(Cmd_Argv(1)) != 0;
		break;
	default:
		Con_Printf("infstamina [value] : toggle infinite stamina. values: 0 = off, 1 = on\n");
		return;
	}
	VR_SetInfiniteStamina (sv_player, on);
	SV_ClientPrintf (on ? "Infinite stamina ON\n" : "Infinite stamina OFF\n");
}
// QVR END

/*
==================
Host_Notarget_f
==================
*/
static void Host_Notarget_f (void)
{
	if (cmd_source == src_command)
	{
		Cmd_ForwardToServer ();
		return;
	}

	if (pr_global_struct->deathmatch)
		return;
	if (SV_HeldUntilSpawned ()) // QVR
		return;

	//johnfitz -- allow user to explicitly set notarget to on or off
	switch (Cmd_Argc())
	{
	case 1:
		sv_player->v.flags = (int)sv_player->v.flags ^ FL_NOTARGET;
		if (!((int)sv_player->v.flags & FL_NOTARGET) )
			SV_ClientPrintf ("notarget OFF\n");
		else
			SV_ClientPrintf ("notarget ON\n");
		break;
	case 2:
		if (Q_atof(Cmd_Argv(1)))
		{
			sv_player->v.flags = (int)sv_player->v.flags | FL_NOTARGET;
			SV_ClientPrintf ("notarget ON\n");
		}
		else
		{
			sv_player->v.flags = (int)sv_player->v.flags & ~FL_NOTARGET;
			SV_ClientPrintf ("notarget OFF\n");
		}
		break;
	default:
		Con_Printf("notarget [value] : toggle notarget mode. values: 0 = off, 1 = on\n");
		break;
	}
	//johnfitz
}

// QVR: movement and cheat state are per player, reported by STAT_QVR_MOVESTATE.

/*
==================
Host_Noclip_f
==================
*/
static void Host_Noclip_f (void)
{
	if (cmd_source == src_command)
	{
		Cmd_ForwardToServer ();
		return;
	}

	if (pr_global_struct->deathmatch)
		return;
	if (SV_HeldUntilSpawned ()) // QVR
		return;

	// QVR BEGIN: toggle only this player. Both the local and remote views use the resulting movetype.
	if (Cmd_Argc () > 2)
	{
		Con_Printf ("noclip [value] : toggle noclip mode. values: 0 = off, 1 = on\n");
		return;
	}
	const qboolean enabled = Cmd_Argc () == 1 ? sv_player->v.movetype != MOVETYPE_NOCLIP : Q_atof (Cmd_Argv (1)) != 0;
	sv_player->v.movetype = enabled ? MOVETYPE_NOCLIP : MOVETYPE_WALK;
	SV_ClientPrintf ("noclip %s\n", enabled ? "ON" : "OFF");
	// QVR END
}

/*
====================
Host_SetPos_f

adapted from fteqw, originally by Alex Shadowalker
====================
*/
#define SETPOS_MARGIN		4096	// QVR: setpos: how far outside the world's bounds a place may be
#define SETPOS_MAX_ANGLE	36000	// QVR: setpos: an angle's largest size (degrees)

static void Host_SetPos_f(void)
{
	int		i, numargs;
	float	args[6];

	if (cmd_source == src_command)
	{
		Cmd_ForwardToServer ();
		return;
	}

	if (pr_global_struct->deathmatch)
		return;
	if (SV_HeldUntilSpawned ()) // QVR
		return;

	for (i = 1, numargs = 0; i < Cmd_Argc (); i++)
	{
		const char *str = Cmd_Argv (i);
		if (strcmp (str, "(") == 0 || strcmp (str, ")") == 0)
			continue;
		if (++numargs <= 6)
			args[numargs - 1] = atof (str);
	}

	if (numargs != 6 && numargs != 3)
	{
		SV_ClientPrintf("usage:\n");
		SV_ClientPrintf("   setpos <x> <y> <z>\n");
		SV_ClientPrintf("   setpos <x> <y> <z> <pitch> <yaw> <roll>\n");
		SV_ClientPrintf("current values:\n");
		SV_ClientPrintf("   %i %i %i %i %i %i\n",
			Q_rint (sv_player->v.origin[0]),
			Q_rint (sv_player->v.origin[1]),
			Q_rint (sv_player->v.origin[2]),
			Q_rint (sv_player->v.v_angle[0]),
			Q_rint (sv_player->v.v_angle[1]),
			Q_rint (sv_player->v.v_angle[2]));
		return;
	}

	// QVR BEGIN: a value not finite, a place far off the map or an angle past any turn refused (a client's "setpos nan" was
	// reset by SV_CheckVelocity, but "setpos 1e30 ..." kept him there, his origin sent to every client; its angles
	// overflowed the integer casts writing them)
	for (i = 0; i < numargs; i++)
	{
		if (!isfinite (args[i]) ||
			(i < 3 && sv.worldmodel && (args[i] < sv.worldmodel->mins[i] - SETPOS_MARGIN || args[i] > sv.worldmodel->maxs[i] + SETPOS_MARGIN)) ||
			(i >= 3 && fabs (args[i]) > SETPOS_MAX_ANGLE))
		{
			SV_ClientPrintf ("setpos: refused, a value not finite, off the map (more than %d units) or past %d degrees\n",
				SETPOS_MARGIN, SETPOS_MAX_ANGLE);
			return;
		}
	}
	// QVR END

	if (sv_player->v.movetype != MOVETYPE_NOCLIP)
	{
		// QVR: the new movetype also sets this player's flight controls.
		sv_player->v.movetype = MOVETYPE_NOCLIP;
		SV_ClientPrintf ("noclip ON\n");
	}

	//make sure they're not going to whizz away from it
	sv_player->v.velocity[0] = 0;
	sv_player->v.velocity[1] = 0;
	sv_player->v.velocity[2] = 0;

	sv_player->v.origin[0] = args[0];
	sv_player->v.origin[1] = args[1];
	sv_player->v.origin[2] = args[2];

	if (numargs == 6)
	{
		sv_player->v.angles[0] = args[3];
		sv_player->v.angles[1] = args[4];
		sv_player->v.angles[2] = args[5];
		sv_player->v.fixangle = 1;
	}

	SV_LinkEdict (sv_player, false);
}

/*
==================
Host_Fly_f

Sets client to flymode
==================
*/
static void Host_Fly_f (void)
{
	if (cmd_source == src_command)
	{
		Cmd_ForwardToServer ();
		return;
	}

	if (pr_global_struct->deathmatch)
		return;
	if (SV_HeldUntilSpawned ()) // QVR
		return;

	//johnfitz -- allow user to explicitly set noclip to on or off
	switch (Cmd_Argc())
	{
	case 1:
		if (sv_player->v.movetype != MOVETYPE_FLY)
		{
			sv_player->v.movetype = MOVETYPE_FLY;
			SV_ClientPrintf ("flymode ON\n");
		}
		else
		{
			sv_player->v.movetype = MOVETYPE_WALK;
			SV_ClientPrintf ("flymode OFF\n");
		}
		break;
	case 2:
		if (Q_atof(Cmd_Argv(1)))
		{
			sv_player->v.movetype = MOVETYPE_FLY;
			SV_ClientPrintf ("flymode ON\n");
		}
		else
		{
			sv_player->v.movetype = MOVETYPE_WALK;
			SV_ClientPrintf ("flymode OFF\n");
		}
		break;
	default:
		Con_Printf("fly [value] : toggle fly mode. values: 0 = off, 1 = on\n");
		break;
	}
	//johnfitz
}

/*
==================
Host_Ping_f

==================
*/
static void Host_Ping_f (void)
{
	int		i; // QVR: was i, j; float total (the ping is VR_ClientPingMs's, review S3)
	client_t	*client;

	if (cmd_source == src_command)
	{
		Cmd_ForwardToServer ();
		return;
	}

	SV_ClientPrintf ("Client ping times:\n");
	for (i = 0, client = svs.clients; i < svs.maxclients; i++, client++)
	{
		if (!client->active)
			continue;
		SV_ClientPrintf ("%4i %s\n", VR_ClientPingMs (i), client->name); // QVR: (review S3) the one mean (vr_svstatus.cpp)
	}
}

/*
===============================================================================

SERVER TRANSITIONS

===============================================================================
*/

/*
======================
Host_Map_f

handle a
map <servername>
command from the console.  Active clients are kicked off.
======================
*/
static void Host_Map_f (void)
{
	const host_local_t *local = Host_LocalClient (); // QVR: optional presentation
	int		i;
	char	name[MAX_QPATH], *p;
	char	parms[MAX_MAPSTRING] = {0}; // QVR: preserved across nested commands

	if (Cmd_Argc() < 2)	//no map name given
	{
		if (!Host_LocalClient ()) // QVR: server console
		{
			if (sv.active)
				Con_Printf ("Current map: %s\n", sv.name);
			else
				Con_Printf ("Server not active\n");
		}
		else if (!local->printMap (true)) // QVR: map of the local connection
		{
			Con_Printf ("map <levelname>: start a new server\n");
		}
		return;
	}

	if (cmd_source != src_command)
		return;

	// QVR BEGIN: "Loading..." shown in the headset first (vr_loading.cpp): this runs again then
	if (local && local->deferLoading ()) // QVR: "Loading..." shown in the headset first (vr_loading.cpp): this runs again then
		return;
	// Disconnect and game-folder changes can run commands and replace Cmd_Argv.
	q_strlcpy (name, Cmd_Argv(1), sizeof(name));
	for (i = 2; i < Cmd_Argc(); i++)
	{
		q_strlcat (parms, Cmd_Argv(i), sizeof(parms));
		q_strlcat (parms, " ", sizeof(parms));
	}
	VR_TimeLoadCommand (va ("map %s", name)); // QVR: load timing from the command (vr_startup_times)
	if (!VR_AddonForMapCommand(name)) // QVR: a map package's folder mounted, or the stock game's again
		return;
	VR_TimeMark ("map: map package folders"); // QVR
	if (!VR_CanLoadCampaignMap(name))
		return;
	VR_TimeMark ("map: campaign (game folders)"); // QVR

	if (local) local->freshStart (); // QVR
	VR_RunNewGame (name); // QVR: a new game: the run's choices (vr_runsetup.cpp: the Run Setup's, never the last run's)
	// QVR END
	if (local) local->stopLoop (); // QVR: stop the demo loop in case this fails

	if (local) local->disconnect (); // QVR: keep music
	Host_ShutdownServer(false);
	VR_TutorialSinglePlayer (name); // QVR: the tutorial always a single-player game (vr_gamedir.cpp)
	VR_TimeMark ("map: disconnect, old server shut down"); // QVR

	// QVR BEGIN: input and the plaque belong to the local view.
	if (local)
	{
		local->activate ();
		local->beginLoading ();
	}
	// QVR END

	svs.serverflags = 0;			// haven't completed an episode yet
	// QVR: name captured before disconnect
	// remove (any) trailing ".bsp" from mapname -- S.A.
	p = strstr(name, ".bsp");
	if (p && p[4] == '\0')
		*p = '\0';
	PR_SwitchQCVM(&sv.qcvm);
	SV_SpawnServer (name, -1); // QVR: no save campaign
	PR_SwitchQCVM(NULL);
	if (!sv.active)
		return;

	// QVR BEGIN: spawn parameters captured before disconnect.
	if (local)
		local->connectMap (parms);
	// QVR END
}

/*
======================
Host_Randmap_f

Loads a random map from the "maps" list.
======================
*/
static void Host_Randmap_f (void)
{
	int	i, randlevel, numlevels;
	filelist_item_t	*level;

	if (cmd_source != src_command)
		return;

	for (level = extralevels, numlevels = 0; level; level = level->next)
		numlevels++;

	if (numlevels == 0)
	{
		Con_Printf ("no maps\n");
		return;
	}

	randlevel = (rand() % numlevels);

	for (level = extralevels, i = 0; level; level = level->next, i++)
	{
		if (i == randlevel)
		{
			Con_Printf ("Starting map %s...\n", level->name);
			Cbuf_AddText (va("map %s\n", Cmd_Quote (level->name))); // QVR: Cmd_Quote
			return;
		}
	}
}

/*
==================
Host_AutoLoad
==================
*/
static qboolean Host_AutoLoad (void)
{
	// QVR BEGIN: autoload prompts are local.
	const host_local_t *local = Host_LocalClient ();
	char	cmdline[MAX_QPATH * 2]; // QVR

	if (!sv_autoload.value || !sv.lastsave[0] || svs.maxclients != 1 || (local && local->intermission ())) // QVR: local intermission
		return false;
	// QVR END

	if (sv_autoload.value < 2.f)
	{
		if (!local || !local->confirmLoad ()) // QVR: unattended servers cannot confirm
		{
			sv.lastsave[0] = '\0';
			return false;
		}
	}
	else if (sv_autoload.value < 3.f && sv_player->v.health > 0.f)
		return false;

	// QVR: the caller's command line, tokenized again after the commands run below: its own "Loading..." deferral
	// (VR_LoadingDefer) reads it, and had a load put off left the last one run there ("wait"), the restart was lost
	q_snprintf (cmdline, sizeof (cmdline), "%s %s", Cmd_Argv (0), Cmd_Args () ? Cmd_Args () : "");
	sv.autoloading = true;
	Con_Printf ("Autoloading...\n");
	Cbuf_AddText (va ("load %s\n", Cmd_Quote (sv.lastsave))); // QVR: Cmd_Quote
	Cbuf_Execute ();
	Cmd_TokenizeString (cmdline); // QVR: the autoload's own arguments back (the load tokenized its own)

	if (sv.autoloading)
	{
		sv.autoloading = false;
		// QVR BEGIN: put off for "Loading..." (vr_loading.cpp) is not a failure: the caller's own deferral takes its place and
		// runs it again then, autoloading
		if (!local || !local->loadingWaiting ())
			Con_Printf ("Autoload failed!\n");
		// QVR END
		return false;
	}

	return true;
}

/*
==================
Host_Changelevel_f

Goes to a new map, taking all clients along
==================
*/
static void Host_Changelevel_f (void)
{
	const host_local_t *local = Host_LocalClient (); // QVR: optional presentation
	char	level[MAX_QPATH];

	if (Cmd_Argc() != 2)
	{
		Con_Printf ("changelevel <levelname> : continue game on a new level\n");
		return;
	}
	if (!sv.active || (local && local->inDemo ())) // QVR: demo playback is local
	{
		Con_Printf ("Only the server may changelevel\n");
		return;
	}

	if (!VR_CanChangeCampaignMap(Cmd_Argv(1))) // QVR: the active campaign's maps only
		return;
	//johnfitz -- check for client having map before anything else
	q_snprintf (level, sizeof(level), "maps/%s.bsp", Cmd_Argv(1));
	if (!COM_FileExists(level, NULL))
		Host_Error ("cannot find map %s", level);
	//johnfitz

	q_strlcpy (level, Cmd_Argv(1), sizeof(level));
	if (!strcmp (sv.name, level) && Host_AutoLoad ())
		return;
	if (local && local->deferLoading ()) // QVR: "Loading..." shown in the headset first (vr_loading.cpp): this runs again then
		return VR_LevelExitGuard (); // QVR: (nothing hurts the player meanwhile: vr/vr_levelexit.cpp)
	VR_TimeLoadCommand (va ("changelevel %s", level)); // QVR: load timing from the command (vr_startup_times)

	if (local) local->activate (); // QVR: dismiss console/menu
	PR_SwitchQCVM(&sv.qcvm);
	if (local) local->saveEquipment (1); // QVR: the flashlight carried over, switched off
	SV_SaveSpawnparms ();
	SV_SpawnServer (level, -1); // QVR: no save campaign
	PR_SwitchQCVM(NULL);
	// also issue an error if spawn failed -- O.S.
	if (!sv.active)
		Host_Error ("cannot run map %s", level);
}

/*
==================
Host_Restart_f

Restarts the current server for a dead player
("restart fresh": never the last save, whatever sv_autoload: QVR, MG1 Horde's arena)
==================
*/
static void Host_Restart_f (void)
{
	const host_local_t *local = Host_LocalClient (); // QVR: optional presentation
	char	mapname[MAX_QPATH];

	if (!sv.active || (local && local->inDemo ())) // QVR: demo playback is local
		return;

	if (cmd_source != src_command)
		return;

	// QVR BEGIN: a restart queued before an autoload's load (Host_AutoLoad runs the commands ahead of it first) is the same
	// dead player's request: each would load the save again, one after another (archive/ROUND22.md, "Respawn loaded the map
	// several times")
	if (sv.autoloading)
		return;

	if (!(Cmd_Argc () > 1 && !q_strcasecmp (Cmd_Argv (1), "fresh")) && Host_AutoLoad ())
		return;
	// QVR END

	if (local && local->deferLoading ()) // QVR: "Loading..." shown in the headset first (vr_loading.cpp): this runs again then
		return;
	q_strlcpy (mapname, sv.name, sizeof(mapname));	// mapname gets cleared in spawnserver
	VR_TimeLoadCommand (va ("restart %s", mapname)); // QVR: load timing from the command (vr_startup_times)
	PR_SwitchQCVM(&sv.qcvm);
	SV_SpawnServer (mapname, -1); // QVR: no save campaign
	PR_SwitchQCVM(NULL);
	if (!sv.active)
		Host_Error ("cannot restart map %s", mapname);
}

// QVR: client connection commands registered in cl_host.c.
/*
===============================================================================

LOAD / SAVE GAME

===============================================================================
*/

static savedata_t		save_data;
// QVR BEGIN: only the writer touches the VM. Coordination is process-wide.
#include "save_queue.h"
static void Host_InvalidateSave (const char *relname)
{
	if (!strcmp (sv.lastsave, relname))
		sv.lastsave[0] = '\0';
}

void Host_ShutdownSave (void)
{
	if (SaveQueue_Shutdown ())
		SaveData_Clear (&save_data);
}

// The last save's buffer given back with its map (Host_ClearMemory, its write done: PR_ClearProgs waits for it): a big
// map's is 40 to 120 MB, and the next map's first save makes one of its own size.
void Host_ReleaseSaveBuffer (void)
{
	VR_HeapFree (save_data.buffer);
	save_data.buffer = NULL;
	save_data.buffersize = 0;
}

int Host_SaveBufferBytes (void) // (vr_memstats)
{
	return save_data.buffersize;
}

static void Host_SaveIdle (void)
{
	if (save_data.abort.value) // QVR: was only while sv.lastsave was set, and never cleared: a later load's name was forgotten too
	{
		sv.lastsave[0] = '\0';
		if (save_data.abort.value < 0)
		// QVR: the save's error said (pr_save_error); was Con_Printf ("Save error.\n");
		{
			Con_Printf ("Save error.%s%s\n", pr_save_error[0] ? " " : "", pr_save_error);
			pr_save_error[0] = 0;
		}
		save_data.abort.value = 0; // QVR: told once
	}
}

// The first reason the save stopped, said by Host_SaveIdle (the save thread's: no console here).
static void Host_SaveFailed (savedata_t *save, const char *why)
{
	if (SDL_AtomicCAS (&save->abort, 0, -1))
		q_strlcpy (pr_save_error, why, sizeof (pr_save_error));
}

// The whole new save in the old one's place. Windows refuses while another program (or a menu's look at the saves) has
// the old one open: tried for a second.
static qboolean Host_ReplaceSave (const savedata_t *save)
{
	int tries;
	for (tries = 0; Sys_ReplaceFile (save->temp, save->path) != 0; tries++)
	{
		if (tries == 20)
			return false;
		SDL_Delay (50);
	}
	return true;
}

// Written beside the save it replaces (save->temp) and swapped in only once whole: a crash, a power cut, a full disk or
// an abort leaves the save before it as it was.
static void Host_WriteSnapshot (void)
{
	savedata_t *save = &save_data;
	edict_t *ed;
	int i;
	qboolean abort = false;
	qboolean written;

	PR_SwitchQCVM (&sv.qcvm);
	SaveData_WriteHeader (save);
	for (i = 0, ed = save->edicts; i < save->num_edicts; i++, ed = NEXT_EDICT (ed))
	{
		if (SDL_AtomicGet(&save->abort))
		{
			abort = true;
			break;
		}
		ED_Write (save, ed);
		fflush (save->file);
	}
	if (SDL_AtomicGet (&save->abort)) // (the last edict's too)
		abort = true;
	if (!abort)
		fprintf (save->file, "// %d edicts\n", save->num_edicts);
	PR_SwitchQCVM (NULL);

	written = !abort && fflush (save->file) == 0 && !ferror (save->file); // (ferror: any write before it that failed)
	if (written)
		(void) VR_SyncFile (save->file); // (a disk that can't be told to is no reason to refuse the save)
	if (fclose (save->file) != 0)
		written = false;
	save->file = NULL;
	if (!written)
	{
		if (!abort)
			Host_SaveFailed (save, "It could not be written (a full disk?): the save before it was kept.");
		Sys_remove (save->temp);
	}
	else if (!Host_ReplaceSave (save))
		Host_SaveFailed (save, "The save before it could not be replaced and was kept: the new one is beside it (.sav.tmp).");
}

static void Host_InitSaveThread (void)
{
	SaveData_Init (&save_data);
	SaveQueue_Init (Host_WriteSnapshot, Host_SaveIdle);
}
// QVR END

/*
===============
Host_Savegame_f
===============
*/
// QVR BEGIN: the perf recorder's saves (Host_Savegame_f runs Host_SavegameRun)
static void Host_SavegameRun (void);
static void Host_Savegame_f (void) // QVR: the perf recorder's saves (the rest below)
{
	double t0;

	if (!VR_PerfRecording())
	{
		Host_SavegameRun ();
		return;
	}
	t0 = Sys_DoubleTime ();
	Host_SavegameRun ();
	VR_PerfEvent (VR_PERF_SAVE, (Sys_DoubleTime () - t0) * 1000.0, Cmd_Argc () > 1 ? Cmd_Argv (1) : "save");
}

static void Host_SavegameRun (void)
// QVR END
{
	const host_local_t *local = Host_LocalClient (); // QVR: optional presentation
	VR_TRACY_SCOPE("Save game"); // QVR: profiling
	char		relname[MAX_OSPATH];
	char		name[MAX_OSPATH];
	const char	*skipnotify;
	FILE		*f;
	int			i;

	if (cmd_source != src_command)
		return;

	if (!sv.active)
	{
		Con_Printf ("Not playing a local game.\n");
		return;
	}

	if (sv.nomonsters)
	{
		Con_Printf ("Can't save when using \"nomonsters\".\n");
		return;
	}

	// QVR BEGIN: the run's Ironman: no saving (the quick and auto saves come here too)
	if (VR_RunIronmanRefusesSave ()) // QVR: the run's Ironman: no saving (the quick and auto saves come here too)
		return;

	if ((local && local->intermission ()) || VR_ServerIntermission ()) // QVR: the server's QC too (a dedicated server has no client)
	{
		Con_Printf ("Can't save in intermission.\n");
		return;
	}
	// QVR END

	// QVR: a coop game is saved with each player's block (vr/vr_coopsave.cpp, MP_PLAN.md B4); deathmatch is not
	if (svs.maxclients != 1 && deathmatch.value)
	{
		Con_Printf ("Can't save deathmatch games.\n"); // QVR: was "Can't save multiplayer games." (co-op saves)
		return;
	}

	if (Cmd_Argc() < 2)
	{
		Con_Printf ("save <savename> : save a game\n");
		return;
	}

	// QVR BEGIN: splitscreen: the level-start autosave only (as network coop plays)
	if (!Host_SeatsMaySave (Cmd_Argv (1))) // QVR: splitscreen: the level-start autosave only (as network coop plays)
	{
		Con_Printf ("Can't save in splitscreen: the level-start autosave keeps the game.\n");
		return;
	}
	// QVR END

	if (strstr(Cmd_Argv(1), ".."))
	{
		Con_Printf ("Relative pathnames are not allowed.\n");
		return;
	}

	for (i=0 ; i<svs.maxclients ; i++)
	{
		if (svs.clients[i].active && (svs.clients[i].edict->v.health <= 0) )
		{
			Con_Printf ("Can't savegame with a dead player\n");
			return;
		}
	}

	q_strlcpy (relname, Cmd_Argv(1), sizeof(relname));
	COM_AddExtension (relname, ".sav", sizeof(relname));
	q_snprintf (name, sizeof(name), "%s/%s", com_gamedir, relname);
	// QVR BEGIN: `save <name> 0 rotate` (Host_CheckAutosave's): the autosaves kept each a slot older first, once any save still
	// being written is done (VR_AutosaveRotate: vr_autosave_slots, the oldest replaced)
	if (Cmd_Argc () >= 4 && !strcmp (Cmd_Argv (3), "rotate"))
	{
		Host_WaitForSaveThread (); // QVR: wait for the previous snapshot
		VR_AutosaveRotate (name);
	}
	// QVR END

	// second argument, if present, indicates whether or not text should be printed to the notification area
	skipnotify = (Cmd_Argc () < 3 || atof (Cmd_Argv (2))) ? "" : "[skipnotify]";
	Con_SafePrintf ("%sSaving game to ", skipnotify);
	Con_LinkPrintf (name, "%s%s", skipnotify, relname);
	Con_SafePrintf ("%s...\n", skipnotify);

	if (!strcmp (relname, sv.lastsave) && Host_IsSaving ())
	{
		SDL_AtomicCAS (&save_data.abort, 0, 1);
		Host_WaitForSaveThread (); // QVR: wait for the previous snapshot
	}

	// QVR BEGIN: the main thread alone prepares the next snapshot; written beside the save, which is replaced once the new
	// one is whole (Host_WriteSnapshot)
	Host_WaitForSaveThread ();
	Host_SaveIdle (); // (the one before failed: said now, before this one's result takes its place)
	if (save_data.file) // (a Host_Error between a save's opening and its writing)
	{
		fclose (save_data.file);
		save_data.file = NULL;
	}

	f = NULL;
	if ((size_t) q_snprintf (save_data.temp, sizeof (save_data.temp), "%s.tmp", name) < sizeof (save_data.temp))
		f = Sys_fopen (save_data.temp, "w");
	if (!f)
	{
		Con_Printf ("ERROR: couldn't open.\n");
		return;
	}
	VR_AddonOnSave (name); // <save>.addon names the map package it was made in
	// QVR END

	q_strlcpy (save_data.path, name, sizeof (save_data.path));
	save_data.file = f;
	save_data.abort.value = 0;

	VR_RigStudioBeforeSave (); // QVR: (rigposes) the Rig Studio's Compare grid never in a save
	PR_SwitchQCVM (&sv.qcvm);
	if (local) local->saveEquipment (0); // QVR: the flashlight saved
	VR_ClimbRopeBeforeSave (); // QVR: (ropefray) loose cut ropes saved as they lie
	VR_GeomodBeforeSave (); // QVR: (geomodsave) the craters under way and queued carved whole first
	SaveData_Fill (&save_data);
	PR_SwitchQCVM (NULL);

	SaveQueue_Submit (save_data.path); // QVR: publish the complete snapshot

	q_strlcpy (sv.lastsave, relname, sizeof (sv.lastsave));
	COM_StripExtension (sv.lastsave, relname, sizeof (relname));
	SaveList_Add (relname); // QVR: saved game in the completion list
}

/*
===============
Host_Loadgame_f
===============
*/
static void Host_Loadgame_f (void)
{
	const host_local_t *local = Host_LocalClient (); // QVR: optional presentation
	VR_TRACY_SCOPE("Load game"); // QVR: profiling
	static char	*start;
	
	char	name[MAX_OSPATH];
	char	relname[MAX_OSPATH];
	char	mapname[MAX_QPATH];
	int savedCampaign; // QVR: scoped to this load, even if it is refused before spawning
	float	time, tfloat;
	const char	*data;
	int	i;
	edict_t	*ent;
	int	entnum;
	int	version;
	float	spawn_parms[NUM_SPAWN_PARMS];
	qboolean kexonly = false;
	int	coopclients;	// QVR: the save's players (0: a single player save)
	qboolean keepclients;	// QVR: the players connected kept (a coop save of this game's number of players)

	if (cmd_source != src_command)
		return;

	if (Cmd_Argc() < 2)
	{
		Con_Printf ("load <savename> : load a game\n");
		return;
	}
	
	if (strstr(Cmd_Argv(1), ".."))
	{
		Con_Printf ("Relative pathnames are not allowed.\n");
		return;
	}

	// When loading a file that doesn't belong to a mod dir we only accept KEX saves
	if (Cmd_Argc () >= 3 && q_strcasecmp (Cmd_Argv (2), "kex") == 0)
		kexonly = true;
	VR_TimeLoadCommand (va ("load %s", Cmd_Argv(1))); // QVR: load timing from the command (vr_startup_times)

	if (nomonsters.value)
	{
		Con_Warning ("\"%s\" disabled automatically.\n", nomonsters.name);
		Cvar_SetValueQuick (&nomonsters, 0.f);
	}

	if (local) local->stopLoop (); // QVR: stop the demo loop in case this fails

	q_strlcpy (relname, Cmd_Argv(1), sizeof(relname));
	COM_AddExtension (relname, ".sav", sizeof(relname));

	// QVR BEGIN: a save still being written in the background (a load right after a save) is finished first: read half
	// written, it fails with "ED_ParseEntity: EOF without closing brace" (collectfx_test.sh's batched case found it)
	Host_WaitForSaveThread ();
	Host_SaveIdle (); // (had it failed: said now, and not taken for this load's failure)
	// QVR END

	q_snprintf (name, sizeof(name), "%s/%s", com_gamedir, relname);

	// Look for savefile in basedirs instead of gamedir
	if (kexonly || !Sys_FileExists (name))
	{
		for (i = com_numbasedirs - 1; i >= 0; i--)
		{
			q_snprintf (name, sizeof(name), "%s/%s", com_basedirs[i], relname);
			if (Sys_FileExists (name))
			{
				kexonly = true;
				break;
			}
		}
	}

	if (!Sys_FileExists (name))
	{
		Con_Printf ("ERROR: %s not found.\n", relname);
		Host_InvalidateSave (relname);
		return;
	}
	if (local && local->deferLoading ()) // QVR: "Loading..." shown in the headset first (vr_loading.cpp): this runs again then
		return;

	Con_SafePrintf ("Loading game from ");
	Con_LinkPrintf (name, "%s", relname);
	Con_SafePrintf ("...\n");

	if (local) local->beginLoading (); // QVR: local plaque

// avoid leaking if the previous Host_Loadgame_f failed with a Host_Error
	if (start != NULL)
		VR_HeapFree (start); // QVR: was free (counted)
	
	start = (char *) COM_LoadMallocFile_TextMode_OSPath(name, NULL);
	if (start == NULL)
	{
		Con_Printf ("ERROR: couldn't open.\n");
		Host_InvalidateSave (relname);
		if (local) local->endLoading (); // QVR: local plaque
		return;
	}

	// QVR BEGIN: its map package installed, its campaign made the active one, its build and model list
	if (!VR_SavePackageReady (start, name) || !VR_CanLoadCampaignSave(start) || !VR_ReadSaveInfo (start, relname))
    {
        VR_HeapFree(start);
        start = NULL;
        if (local) local->endLoading (); // QVR: local plaque
        return;
    }
	// QVR END

	data = start;
	data = COM_ParseIntNewline (data, &version);
	if (version == SAVEGAME_VERSION_KEX)
	{
		extern char com_gamenames[];
		const char *game = *com_gamenames ? com_gamenames : GAMENAME;
		data = COM_ParseStringNewline (data);
		if (strcmp (game, com_token) != 0)
		{
			if (!Modlist_IsInstalled (com_token))
			{
				Con_Printf ("ERROR: mod \"%s\" is not installed.\n", com_token);
				VR_HeapFree (start); // QVR: the text freed and the plaque taken down, as by the other refusals
				start = NULL;
				if (local) local->endLoading (); // QVR: local plaque
				return;
			}
			COM_SwitchGame (com_token);
			Cbuf_Execute ();
			if (local) local->closeMenu (); // QVR: local menu
		}
	}
	else if (version != SAVEGAME_VERSION || kexonly)
	{
		int expected = kexonly ? SAVEGAME_VERSION_KEX : SAVEGAME_VERSION;
		VR_HeapFree (start); // QVR: was free (counted)
		start = NULL;
		if (sv.autoloading)
			Con_Printf ("ERROR: Savegame is version %i, not %i\n", version, expected);
		else
			Host_Error ("Savegame is version %i, not %i", version, expected);
		Host_InvalidateSave (relname);
		if (local) local->endLoading (); // QVR: local plaque
		return;
	}
	data = COM_ParseStringNewline (data);
	for (i = 0; i < NUM_SPAWN_PARMS; i++)
		data = COM_ParseFloatNewline (data, &spawn_parms[i]);
// this silliness is so we can load 1.06 save files, which have float skill values
	data = COM_ParseFloatNewline(data, &tfloat);
	current_skill = (int)(tfloat + 0.1);
	Cvar_SetValue ("skill", (float)current_skill);

	data = COM_ParseStringNewline (data);
	q_strlcpy (mapname, com_token, sizeof(mapname));
	data = COM_ParseFloatNewline (data, &time);
	// QVR BEGIN: the save's map package mounted; a save played with its own number of players
	VR_AddonForSave (start, name, mapname); // QVR: the map package the save was made in, mounted (before the disconnect below)
	if (!VR_CanLoadSaveMap (mapname, start, &savedCampaign)) // QVR: the save's campaign kept for its map: SV_SpawnServer never switches
	{
		VR_HeapFree (start);
		start = NULL;
		if (local) local->endLoading (); // QVR: local plaque
		return;
	}

	// QVR: a save is played with its own number of players: the edicts after theirs are numbered from it (a coop save's
	// `// qvr_coop` line, vr/vr_coopsave.cpp; a single player save's 1). The players are kept when that is this game's
	// number already: they reconnect, each in his slot, as at a changelevel.
	coopclients = VR_CoopSaveClients ();
	if (coopclients > svs.maxclientslimit)
	{
		Con_Printf ("ERROR: %s is a coop save of %d players; this game takes %d at most: not loaded\n", relname,
			coopclients, svs.maxclientslimit);
		VR_HeapFree (start);
		start = NULL;
		if (local) local->endLoading (); // QVR: local plaque
		return;
	}
	keepclients = coopclients > 1 && sv.active && svs.maxclients == coopclients;

	if (!keepclients)
	{
	// Note: calling CL_Disconnect instead of CL_Disconnect_f to avoid stopping the music
		if (local) local->loadDisconnect (); // QVR: keep music
		if (sv.active)
			Host_ShutdownServer (false);
		if (svs.maxclients != q_max (coopclients, 1))
		{
			Cmd_ExecuteString (va ("maxplayers %d", q_max (coopclients, 1)), src_command);
			if (coopclients <= 1)
				Cvar_Set ("coop", "0");
		}
	}
	if (coopclients > 1)
	{
		Cvar_Set ("deathmatch", "0");
		Cvar_Set ("coop", VR_CoopSaveIsCoop () ? "1" : "0");
	}
	// QVR END

	PR_SwitchQCVM(&sv.qcvm);
	VR_OnBeginLoadGame (); // QVR
	if (local) local->freshStart (); // QVR
	SV_SpawnServer (mapname, savedCampaign); // QVR: campaign captured by this load

	if (!sv.active)
	{
		PR_SwitchQCVM(NULL);
		VR_HeapFree (start); // QVR: was free (counted)
		start = NULL;
		if (local) local->endLoading (); // QVR: local plaque
		Con_Printf ("Couldn't load map\n");
		return;
	}
	sv.paused = true;		// pause until all clients connect
	sv.loadgame = true;

// load the light styles
	for (i = 0; i < MAX_LIGHTSTYLES; i++)
	{
		data = COM_ParseStringNewline (data);
		sv.lightstyles[i] = (const char *)Hunk_Strdup (com_token, "lightstyles");
	}

// load the edicts out of the savegame file
	entnum = -1;		// -1 is the globals
	while (*data)
	{
		data = COM_Parse (data);
		if (!com_token[0])
			break;		// end of file
		if (strcmp(com_token,"{"))
		{
			Host_Error ("First token isn't a brace");
		}

		if (entnum == -1)
		{	// parse the global vars
			data = ED_ParseGlobals (data);
		}
		else
		{	// parse an edict
			ent = EDICT_NUM(entnum);
			if (entnum < qcvm->num_edicts)
			{
				ED_ClearEdict (ent);
			}
			else
			{
				memset (ent, 0, qcvm->edict_size);
				ent->baseline.scale = ENTSCALE_DEFAULT;
				ED_NewLife (ent); // QVR
				// QVR BEGIN: the edict being parsed is a live one from here on, for the code its parse and link run (ED_Free
				// of a free one: VR_OnEdictFree): past the map's own edicts, it was outside num_edicts until the end
				// of the load (a free edict past them was a Host_Error, "NUM_FOR_EDICT: bad pointer")
				qcvm->num_edicts = entnum + 1;
				// QVR END
			}
			data = ED_ParseEdict (data, ent);

			// link it into the bsp tree
			if (!ent->free)
				SV_LinkEdict (ent, false);
		}

		entnum++;
	}

	// Free edicts allocated during map loading but no longer used after restoring saved game state
	// Note: we use ED_ClearEdict instead of ED_Free to avoid placing entities >= num_edicts in the free list
	// This is different from QuakeSpasm, which doesn't use a free list
	for (i = entnum; i < qcvm->num_edicts; i++)
		ED_ClearEdict (EDICT_NUM (i));

	qcvm->num_edicts = entnum;
	VR_CheckLoadedReferences (entnum); // QVR: a reference past the loaded edicts is the world (a dev warning)
	qcvm->time = time;
	sv.autosave.time = time;
	sv.autosave.level_started = true; // QVR: a loaded game is not a level's start (vr_continue.cpp)

	VR_HeapFree (start); // QVR: was free (counted)
	start = NULL;

	for (i = 0; i < NUM_SPAWN_PARMS; i++)
		svs.clients->spawn_parms[i] = spawn_parms[i];
	VR_OnLoadGame (); // QVR
	VR_CoopApplyLoad (); // QVR: a coop save's players' parms to their slots (vr/vr_coopsave.cpp)
	VR_TimeMark ("load: the saved game's entities"); // QVR

	PR_SwitchQCVM(NULL);

	q_strlcpy (sv.lastsave, relname, sizeof (sv.lastsave));

	// QVR BEGIN: the players kept were sent the map's serverinfo before the save's edicts
	if (keepclients)
	{
		// QVR: the players kept were sent the map's serverinfo before the save's edicts (and the models they precache)
		// were loaded: sent again now, as to a player connecting to the loaded game
		PR_SwitchQCVM (&sv.qcvm);
		for (i = 0; i < svs.maxclients; i++)
		{
			if (!svs.clients[i].active)
				continue;
			SZ_Clear (&svs.clients[i].message);
			SV_SendServerinfo (&svs.clients[i]);
		}
		PR_SwitchQCVM (NULL);
	}
	if (local)
		local->finishLoad (!keepclients);
	// QVR END
}

//============================================================================

/*
======================
Host_Name_f
======================
*/
static void Host_Name_f (void)
{
	char	newName[32];

	if (Cmd_Argc () == 1)
	{
		Con_Printf ("\"name\" is \"%s\"\n", Cvar_VariableString ("_cl_name")); // QVR: registered profile cvar
		return;
	}
	if (Cmd_Argc () == 2)
		q_strlcpy(newName, Cmd_Argv(1), sizeof(newName));
	else
		q_strlcpy(newName, Cmd_Args(), sizeof(newName));
	newName[15] = 0;	// client_t structure actually says name[32].

	if (cmd_source == src_command)
	{
		if (Q_strcmp(Cvar_VariableString ("_cl_name"), newName) == 0) // QVR: registered profile cvar
			return;
		Cvar_Set ("_cl_name", newName);
		if (Host_LocalClient () && Host_LocalClient ()->connected ()) // QVR: sending seat
			Cmd_ForwardToServer ();
		return;
	}

	if (host_client->name[0] && strcmp(host_client->name, "unconnected") )
	{
		if (Q_strcmp(host_client->name, newName) != 0)
			Con_Printf ("%s renamed to %s\n", host_client->name, newName);
	}
	Q_strcpy (host_client->name, newName);
	host_client->edict->v.netname = PR_SetEngineString(host_client->name);

// send notification to all clients
	MSG_WriteByte (&sv.reliable_datagram, svc_updatename);
	MSG_WriteByte (&sv.reliable_datagram, host_client - svs.clients);
	MSG_WriteString (&sv.reliable_datagram, host_client->name);
}

static void Host_Say(qboolean teamonly)
{
	int		j;
	client_t	*client;
	client_t	*save;
	const char	*p;
	char		text[MAXCMDLINE], *p2;
	qboolean	quoted;
	qboolean	fromServer = false;

	if (cmd_source == src_command)
	{
		if (Host_LocalClient ()) // QVR: local chat
		{
			Cmd_ForwardToServer ();
			return;
		}
		fromServer = true;
		teamonly = false;
	}

	if (Cmd_Argc () < 2)
		return;
	if (!fromServer && !VR_GuestMayTalk ()) // QVR: (B28) a guest's flood guard (QuakeWorld's: 4 messages in 8 s)
		return;

	save = host_client;

	p = Cmd_Args();
// remove quotes if present
	quoted = false;
	if (*p == '\"')
	{
		p++;
		quoted = true;
	}
// turn on color set 1
	if (!fromServer)
		q_snprintf (text, sizeof(text), "\001%s: %s", save->name, p);
	else
		q_snprintf (text, sizeof(text), "\001<%s> %s", hostname.string, p);

// check length & truncate if necessary
	j = (int) strlen(text);
	if (j >= (int) sizeof(text) - 1)
	{
		text[sizeof(text) - 2] = '\n';
		text[sizeof(text) - 1] = '\0';
	}
	else
	{
		p2 = text + j;
		while ((const char *)p2 > (const char *)text &&
			(p2[-1] == '\r' || p2[-1] == '\n' || (p2[-1] == '\"' && quoted)) )
		{
			if (p2[-1] == '\"' && quoted)
				quoted = false;
			p2[-1] = '\0';
			p2--;
		}
		p2[0] = '\n';
		p2[1] = '\0';
	}

	for (j = 0, client = svs.clients; j < svs.maxclients; j++, client++)
	{
		if (!client || !client->active || !client->spawned)
			continue;
		if (teamplay.value && teamonly && client->edict->v.team != save->edict->v.team)
			continue;
		host_client = client;
		SV_ClientPrintf("%s", text);
	}
	host_client = save;

	if (!Host_LocalClient ()) // QVR: server console
		Sys_Printf("%s", &text[1]);
}

static void Host_Say_f(void)
{
	Host_Say(false);
}

static void Host_Say_Team_f(void)
{
	Host_Say(true);
}

static void Host_Tell_f(void)
{
	int		j;
	client_t	*client;
	client_t	*save;
	const char	*p;
	char		text[MAXCMDLINE], *p2;
	qboolean	quoted;

	if (cmd_source == src_command)
	{
		Cmd_ForwardToServer ();
		return;
	}

	if (Cmd_Argc () < 3)
		return;
	if (!VR_GuestMayTalk ()) // QVR: (B28) a guest's flood guard (Host_Say's)
		return;

	p = Cmd_Args();
// remove quotes if present
	quoted = false;
	if (*p == '\"')
	{
		p++;
		quoted = true;
	}
	q_snprintf (text, sizeof(text), "%s: %s", host_client->name, p);

// check length & truncate if necessary
	j = (int) strlen(text);
	if (j >= (int) sizeof(text) - 1)
	{
		text[sizeof(text) - 2] = '\n';
		text[sizeof(text) - 1] = '\0';
	}
	else
	{
		p2 = text + j;
		while ((const char *)p2 > (const char *)text &&
			(p2[-1] == '\r' || p2[-1] == '\n' || (p2[-1] == '\"' && quoted)) )
		{
			if (p2[-1] == '\"' && quoted)
				quoted = false;
			p2[-1] = '\0';
			p2--;
		}
		p2[0] = '\n';
		p2[1] = '\0';
	}

	save = host_client;
	for (j = 0, client = svs.clients; j < svs.maxclients; j++, client++)
	{
		if (!client->active || !client->spawned)
			continue;
		if (q_strcasecmp(client->name, Cmd_Argv(1)))
			continue;
		host_client = client;
		SV_ClientPrintf("%s", text);
		break;
	}
	host_client = save;
}

/*
==================
Host_Color_f
==================
*/
static void Host_Color_f(void)
{
	int		top, bottom;
	int		playercolor;

	if (Cmd_Argc() == 1)
	{
		const int color = (int)Cvar_VariableValue ("_cl_color"); // QVR: registered profile cvar
		Con_Printf ("\"color\" is \"%i %i\"\n", color >> 4, color & 0x0f); // QVR
		Con_Printf ("color <0-13> [0-13]\n");
		return;
	}

	if (Cmd_Argc() == 2)
		top = bottom = atoi(Cmd_Argv(1));
	else
	{
		top = atoi(Cmd_Argv(1));
		bottom = atoi(Cmd_Argv(2));
	}

	top &= 15;
	if (top > 13)
		top = 13;
	bottom &= 15;
	if (bottom > 13)
		bottom = 13;

	playercolor = top*16 + bottom;

	if (cmd_source == src_command)
	{
		Cvar_SetValue ("_cl_color", playercolor);
		if (Host_LocalClient () && Host_LocalClient ()->connected ()) // QVR: sending seat
			Cmd_ForwardToServer ();
		return;
	}

	host_client->colors = playercolor;
	host_client->edict->v.team = bottom + 1;

// send notification to all clients
	MSG_WriteByte (&sv.reliable_datagram, svc_updatecolors);
	MSG_WriteByte (&sv.reliable_datagram, host_client - svs.clients);
	MSG_WriteByte (&sv.reliable_datagram, host_client->colors);
}

/*
==================
Host_Kill_f
==================
*/
static void Host_Kill_f (void)
{
	if (cmd_source == src_command)
	{
		Cmd_ForwardToServer ();
		return;
	}

	if (sv_player->v.health <= 0)
	{
		SV_ClientPrintf ("Can't suicide -- already dead!\n");
		return;
	}

	pr_global_struct->time = qcvm->time;
	pr_global_struct->self = EDICT_TO_PROG(sv_player);
	PR_ExecuteProgram (pr_global_struct->ClientKill);
}

/*
==================
Host_Pause_f
==================
*/
static void Host_Pause_f (void)
{
	const host_local_t *local = Host_LocalClient (); // QVR: optional presentation
//ericw -- demo pause support (inspired by MarkV)
	if (local && local->inDemo ()) // QVR: local playback
	{
		local->pauseDemo (); // QVR: current demo
		return;
	}

	if (cmd_source == src_command)
	{
		Cmd_ForwardToServer ();
		return;
	}
	if (!pausable.value)
		SV_ClientPrintf ("Pause not allowed.\n");
	else if (!VR_GuestMay ("pause")) // QVR: (B28) a guest's pause stops everyone's game: the host's own (vr_mp_guest_admin)
		;
	else
	{
		sv.paused ^= 1;

		if (sv.paused)
		{
			SV_BroadcastPrintf ("%s paused the game\n", PR_GetString(sv_player->v.netname));
		}
		else
		{
			SV_BroadcastPrintf ("%s unpaused the game\n",PR_GetString(sv_player->v.netname));
		}

	// send notification to all clients
		MSG_WriteByte (&sv.reliable_datagram, svc_setpause);
		MSG_WriteByte (&sv.reliable_datagram, sv.paused);
	}
}

//===========================================================================

#include "vr/iw/host_cmd_signonstale.c" // QVR: SV_SignonReplyStale: a signon reply that answers the level before is ignored (moved out as it was)

/*
==================
Host_PreSpawn_f
==================
*/
static void Host_PreSpawn_f (void)
{
	if (cmd_source == src_command)
	{
		Con_Printf ("prespawn is not valid from the console\n");
		return;
	}
	if (SV_SignonReplyStale ("prespawn")) // QVR
		return;

	if (host_client->spawned)
	{
		Con_Printf ("prespawn not valid -- already spawned\n");
		return;
	}

	host_client->sendsignon = PRESPAWN_SIGNONBUFS;
	host_client->signonidx = 0;
}

/*
==================
Host_Spawn_f
==================
*/
static void Host_Spawn_f (void)
{
	int		i;
	client_t	*client;
	edict_t	*ent;
	int		loadedslot; // QVR: co-op: this client's slot loaded from the save (was sv.loadgame)

	if (cmd_source == src_command)
	{
		Con_Printf ("spawn is not valid from the console\n");
		return;
	}
	if (SV_SignonReplyStale ("spawn")) // QVR
		return;

	if (host_client->spawned)
	{
		Con_Printf ("Spawn not valid -- already spawned\n");
		return;
	}

// run the entrance script
	// QVR: a coop save's empty slot (vr/vr_coopsave.cpp) is a new player's: entered as in a level started
	loadedslot = VR_CoopSlotLoaded (host_client - svs.clients);
	if (loadedslot)
	{	// loaded games are fully inited already
		// if this is the last client to be connected, unpause (QVR: of a coop save's players still connected)
		if (VR_CoopSlotSpawned (host_client - svs.clients))
			sv.paused = false;
	}
	else
	{
		// set up the edict
		ent = host_client->edict;

		memset (&ent->v, 0, qcvm->progs->entityfields * 4);
		ED_NewLife (ent); // QVR: another player
		VR_EdictIndex_Touch (ent); // QVR
		ent->v.colormap = NUM_FOR_EDICT(ent);
		ent->v.team = (host_client->colors & 15) + 1;
		ent->v.netname = PR_SetEngineString(host_client->name);

		// copy spawn parms out of the client_t
		for (i=0 ; i< NUM_SPAWN_PARMS ; i++)
			(&pr_global_struct->parm1)[i] = host_client->spawn_parms[i];
		VR_RestoreSpawnParms (host_client - svs.clients); // QVR
		VR_CoopRejoinSpawn (host_client - svs.clients); // QVR: (B15) one back in a game he left: what he had then
		// call the spawn function
		pr_global_struct->time = qcvm->time;
		pr_global_struct->self = EDICT_TO_PROG(sv_player);
		PR_ExecuteProgram (pr_global_struct->ClientConnect);

		if ((Sys_DoubleTime() - NET_QSocketGetTime(host_client->netconnection)) <= qcvm->time)
			Sys_Printf ("%s entered the game\n", host_client->name);

		PR_ExecuteProgram (pr_global_struct->PutClientInServer);
		if (sv.loadgame && VR_CoopSlotSpawned (host_client - svs.clients))
			sv.paused = false; // QVR: (a new player in a loaded coop game)
	}

// send all current names, colors, and frag counts
	SZ_Clear (&host_client->message);

// send time of update
	MSG_WriteByte (&host_client->message, svc_time);
	MSG_WriteFloat (&host_client->message, qcvm->time);

	for (i = 0, client = svs.clients; i < svs.maxclients; i++, client++)
	{
		MSG_WriteByte (&host_client->message, svc_updatename);
		MSG_WriteByte (&host_client->message, i);
		MSG_WriteString (&host_client->message, client->name);
		MSG_WriteByte (&host_client->message, svc_updatefrags);
		MSG_WriteByte (&host_client->message, i);
		MSG_WriteShort (&host_client->message, client->old_frags);
		MSG_WriteByte (&host_client->message, svc_updatecolors);
		MSG_WriteByte (&host_client->message, i);
		MSG_WriteByte (&host_client->message, client->colors);
	}

// send all current light styles
	for (i = 0; i < MAX_LIGHTSTYLES; i++)
	{
		MSG_WriteByte (&host_client->message, svc_lightstyle);
		MSG_WriteByte (&host_client->message, (char)i);
		MSG_WriteString (&host_client->message, sv.lightstyles[i]);
	}

//
// send some stats
//
	MSG_WriteByte (&host_client->message, svc_updatestat);
	MSG_WriteByte (&host_client->message, STAT_TOTALSECRETS);
	MSG_WriteLong (&host_client->message, pr_global_struct->total_secrets);

	MSG_WriteByte (&host_client->message, svc_updatestat);
	MSG_WriteByte (&host_client->message, STAT_TOTALMONSTERS);
	MSG_WriteLong (&host_client->message, pr_global_struct->total_monsters);

	MSG_WriteByte (&host_client->message, svc_updatestat);
	MSG_WriteByte (&host_client->message, STAT_SECRETS);
	MSG_WriteLong (&host_client->message, pr_global_struct->found_secrets);

	MSG_WriteByte (&host_client->message, svc_updatestat);
	MSG_WriteByte (&host_client->message, STAT_MONSTERS);
	MSG_WriteLong (&host_client->message, pr_global_struct->killed_monsters);

//
// send a fixangle
// Never send a roll angle, because savegames can catch the server
// in a state where it is expecting the client to correct the angle
// and it won't happen if the game was just loaded, so you wind up
// with a permanent head tilt
	ent = EDICT_NUM( 1 + (host_client - svs.clients) );
	// QVR BEGIN: native official fog (vr_campaign 3-5) sent to a new client
	// Native official fog is applied by spawnpoint/trigger QC and saved on the player. Spawn QC's reliable
	// messages were cleared above; copy its resulting state here for new clients and completed save loads.
	if (Cvar_VariableValue("vr_campaign") >= 3 && Cvar_VariableValue("vr_campaign") <= 5)
	{
		eval_t *valid = GetEdictFieldValueByName(ent, "MG_fog_valid");
		eval_t *density = GetEdictFieldValueByName(ent, "fog_density");
		eval_t *color = GetEdictFieldValueByName(ent, "fog_color");
		if (valid && valid->_float && density && color)
		{
			MSG_WriteByte (&host_client->message, svc_fog);
			MSG_WriteByte (&host_client->message, (int)(CLAMP(0.f, density->_float, 1.f) * 255.f + 0.5f));
			for (i = 0; i < 3; ++i)
				MSG_WriteByte (&host_client->message, (int)(CLAMP(0.f, color->vector[i], 1.f) * 255.f + 0.5f));
			MSG_WriteShort (&host_client->message, 0);
		}
	}
	// QVR END
	MSG_WriteByte (&host_client->message, svc_setangle);
	for (i = 0; i < 2; i++)
		if (loadedslot) // QVR: was sv.loadgame
			MSG_WriteAngle (&host_client->message, ent->v.v_angle[i], sv.protocolflags );
		else
			MSG_WriteAngle (&host_client->message, ent->v.angles[i], sv.protocolflags );
	MSG_WriteAngle (&host_client->message, 0, sv.protocolflags );

	VR_WriteClientSpawnState (&host_client->message); // QVR
	SV_WriteClientdataToMessage (sv_player, &host_client->message);

	MSG_WriteByte (&host_client->message, svc_signonnum);
	MSG_WriteByte (&host_client->message, 3);
	host_client->sendsignon = PRESPAWN_FLUSH;
}

/*
==================
Host_Begin_f
==================
*/
static void Host_Begin_f (void)
{
	if (cmd_source == src_command)
	{
		Con_Printf ("begin is not valid from the console\n");
		return;
	}
	if (SV_SignonReplyStale ("begin")) // QVR
		return;

	host_client->spawned = true;
	// QVR BEGIN: the cheats it sent before it spawned (SV_HeldUntilSpawned), in order
	if (host_client->heldcmds[0])
	{
		char held[sizeof (host_client->heldcmds)];
		char *line, *next;
		q_strlcpy (held, host_client->heldcmds, sizeof (held));
		host_client->heldcmds[0] = 0;
		for (line = held; line && *line; line = next)
		{
			next = strchr (line, '\n');
			if (next)
				*next++ = 0;
			SV_RunClientCommand (host_client, line);
		}
	}
	// QVR END
}

//===========================================================================

/*
==================
Host_Kick_f

Kicks a user off of the server
==================
*/
static void Host_Kick_f (void)
{
	const char	*who;
	const char	*message = NULL;
	client_t	*save;
	int		i;
	qboolean	byNumber = false;

	if (cmd_source == src_command)
	{
		if (!sv.active)
		{
			Cmd_ForwardToServer ();
			return;
		}
	}
	else if (pr_global_struct->deathmatch)
		return;
	else if (!VR_GuestMay ("kick")) // QVR: (B28) NetQuake let any coop client kick the others: the host's own (vr_mp_guest_admin)
		return;

	save = host_client;

	if (Cmd_Argc() > 2 && Q_strcmp(Cmd_Argv(1), "#") == 0)
	{
		i = Q_atof(Cmd_Argv(2)) - 1;
		if (i < 0 || i >= svs.maxclients)
			return;
		if (!svs.clients[i].active)
			return;
		host_client = &svs.clients[i];
		byNumber = true;
	}
	else
	{
		for (i = 0, host_client = svs.clients; i < svs.maxclients; i++, host_client++)
		{
			if (!host_client->active)
				continue;
			if (q_strcasecmp(host_client->name, Cmd_Argv(1)) == 0)
				break;
		}
	}

	if (i < svs.maxclients)
	{
		if (cmd_source == src_command)
			if (!Host_LocalClient ()) // QVR: server console
				who = "Console";
			else
				who = Cvar_VariableString ("_cl_name"); // QVR: registered profile cvar
		else
			who = save->name;

		// can't kick yourself!
		if (host_client == save)
			return;

		if (Cmd_Argc() > 2)
		{
			message = COM_Parse(Cmd_Args());
			if (byNumber)
			{
				message++;			// skip the #
				while (*message == ' ')		// skip white space
					message++;
				message += strlen(Cmd_Argv(2));	// skip the number
			}
			while (*message && *message == ' ')
				message++;
		}
		if (message)
			SV_ClientPrintf ("Kicked by %s: %s\n", who, message);
		else
			SV_ClientPrintf ("Kicked by %s\n", who);
		SV_DropClient (false);
	}

	host_client = save;
}

/*
===============================================================================

DEBUGGING TOOLS

===============================================================================
*/

dfunction_t *VR_ED_FindFunction (const char *fn_name); // QVR: pr_edict.c (Host_Give_f's counters)

/*
==================
Host_Give_f
==================
*/
static void Host_Give_f (void)
{
	const char	*t;
	int	v;
	eval_t	*val;

	if (cmd_source == src_command)
	{
		Cmd_ForwardToServer ();
		return;
	}

	if (pr_global_struct->deathmatch)
		return;
	if (SV_HeldUntilSpawned ()) // QVR
		return;

	t = Cmd_Argv(1);
	v = atoi (Cmd_Argv(2));

	switch (t[0])
	{
	case '0':
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9':
		// MED 01/04/97 added hipnotic give stuff
		if (hipnotic)
		{
		    if (t[0] == '6')
		    {
			if (t[1] == 'a')
			    sv_player->v.items = (int)sv_player->v.items | HIT_PROXIMITY_GUN;
			else
			    sv_player->v.items = (int)sv_player->v.items | IT_GRENADE_LAUNCHER;
		    }
		    else if (t[0] == '9')
			sv_player->v.items = (int)sv_player->v.items | HIT_LASER_CANNON;
		    else if (t[0] == '0')
			sv_player->v.items = (int)sv_player->v.items | HIT_MJOLNIR;
		    else if (t[0] >= '2')
			sv_player->v.items = (int)sv_player->v.items | (IT_SHOTGUN << (t[0] - '2'));
		}
		else
		{
		    if (t[0] >= '2')
			sv_player->v.items = (int)sv_player->v.items | (IT_SHOTGUN << (t[0] - '2'));
		}
		break;

	case 's':
		if (rogue)
		{
		    val = GetEdictFieldValueByName(sv_player, "ammo_shells1");
		    if (val)
			val->_float = v;
		}
		sv_player->v.ammo_shells = v;
		break;

	case 'n':
		if (rogue)
		{
		    val = GetEdictFieldValueByName(sv_player, "ammo_nails1");
		    if (val)
		    {
			val->_float = v;
			if (sv_player->v.weapon <= IT_LIGHTNING)
			    sv_player->v.ammo_nails = v;
		    }
		}
		else
		{
		    sv_player->v.ammo_nails = v;
		}
		break;

	case 'l':
		if (rogue)
		{
		    val = GetEdictFieldValueByName(sv_player, "ammo_lava_nails");
		    if (val)
		    {
			val->_float = v;
			if (sv_player->v.weapon > IT_LIGHTNING)
			    sv_player->v.ammo_nails = v;
		    }
		}
		break;

	case 'r':
		if (rogue)
		{
		    val = GetEdictFieldValueByName(sv_player, "ammo_rockets1");
		    if (val)
		    {
			val->_float = v;
			if (sv_player->v.weapon <= IT_LIGHTNING)
			    sv_player->v.ammo_rockets = v;
		    }
		}
		else
		{
		    sv_player->v.ammo_rockets = v;
		}
		break;

	case 'm':
		if (rogue)
		{
		    val = GetEdictFieldValueByName(sv_player, "ammo_multi_rockets");
		    if (val)
		    {
			val->_float = v;
			if (sv_player->v.weapon > IT_LIGHTNING)
			    sv_player->v.ammo_rockets = v;
		    }
		}
		// QVR BEGIN: multi-rockets in every game (Quake VR's progs)
		else if ((val = GetEdictFieldValueByName(sv_player, "ammo_multi_rockets")) != NULL)
		{
		    // Quake VR's progs carry multi-rockets in every game (the back pouch's multi-grenade: the weapon
		    // wheel's CLUSTER, wheelgrenade): "give m 5" gives them outside the mission pack too.
		    val->_float = v;
		}
		// QVR END
		break;

	case 'h':
		sv_player->v.health = v;
		break;

	case 'c':
		if (rogue)
		{
		    val = GetEdictFieldValueByName(sv_player, "ammo_cells1");
		    if (val)
		    {
			val->_float = v;
			if (sv_player->v.weapon <= IT_LIGHTNING)
			    sv_player->v.ammo_cells = v;
		    }
		}
		else
		{
		    sv_player->v.ammo_cells = v;
		}
		break;

	case 'p':
		if (rogue)
		{
		    val = GetEdictFieldValueByName(sv_player, "ammo_plasma");
		    if (val)
		    {
			val->_float = v;
			if (sv_player->v.weapon > IT_LIGHTNING)
			    sv_player->v.ammo_cells = v;
		    }
		}
		break;

	//johnfitz -- give armour
	case 'a':
		if (v > 150)
		{
		    sv_player->v.armortype = 0.8;
		    sv_player->v.armorvalue = v;
		    sv_player->v.items = sv_player->v.items -
					((int)(sv_player->v.items) & (int)(IT_ARMOR1 | IT_ARMOR2 | IT_ARMOR3)) +
					IT_ARMOR3;
		}
		else if (v > 100)
		{
		    sv_player->v.armortype = 0.6;
		    sv_player->v.armorvalue = v;
		    sv_player->v.items = sv_player->v.items -
					((int)(sv_player->v.items) & (int)(IT_ARMOR1 | IT_ARMOR2 | IT_ARMOR3)) +
					IT_ARMOR2;
		}
		else if (v >= 0)
		{
		    sv_player->v.armortype = 0.3;
		    sv_player->v.armorvalue = v;
		    sv_player->v.items = sv_player->v.items -
					((int)(sv_player->v.items) & (int)(IT_ARMOR1 | IT_ARMOR2 | IT_ARMOR3)) +
					IT_ARMOR1;
		}
		break;
		//johnfitz
	}

	// QVR BEGIN: not with the VR progs. Their .currentammo is the main hand's ammo id (AID_*, W_SetCurrentAmmoFor), the count on
	// the status bar is .ammocounter, and .weapon is a weapon id, not an IT_ bit (the shotgun, 4, is IT_NAILGUN): this
	// switch left a count where the game keeps an id, and the next shot that updates the counters (one with no magazine:
	// all of them in flat-screen play) asked for "ammo id 40" (VR_AmmoUtil_GetAmmoCountByAmmoId's assertion).
	// The hands' counters (the visor's reserve, the gun's ammo screen) read the new pools at once: the game updates them
	// when a hand's weapon changes or it reloads, so a scene's `give s 50` read 0 until the first reload (fixes1206).
	if (GetEdictFieldValueByName (sv_player, "ammocounter"))
	{
		dfunction_t *update = VR_ED_FindFunction ("updateAmmoCounters");
		if (update)
		{
			const int oldSelf = pr_global_struct->self;
			pr_global_struct->self = EDICT_TO_PROG (sv_player);
			pr_global_struct->time = qcvm->time;
			PR_ExecuteProgram (update - qcvm->functions);
			pr_global_struct->self = oldSelf;
		}
		return;
	}
	// QVR END

	//johnfitz -- update currentammo to match new ammo (so statusbar updates correctly)
	switch ((int)(sv_player->v.weapon))
	{
	case IT_SHOTGUN:
	case IT_SUPER_SHOTGUN:
		sv_player->v.currentammo = sv_player->v.ammo_shells;
		break;
	case IT_NAILGUN:
	case IT_SUPER_NAILGUN:
	case RIT_LAVA_SUPER_NAILGUN:
		sv_player->v.currentammo = sv_player->v.ammo_nails;
		break;
	case IT_GRENADE_LAUNCHER:
	case IT_ROCKET_LAUNCHER:
	case RIT_MULTI_GRENADE:
	case RIT_MULTI_ROCKET:
		sv_player->v.currentammo = sv_player->v.ammo_rockets;
		break;
	case IT_LIGHTNING:
	case HIT_LASER_CANNON:
	case HIT_MJOLNIR:
		sv_player->v.currentammo = sv_player->v.ammo_cells;
		break;
	case RIT_LAVA_NAILGUN: //same as IT_AXE
		if (rogue)
			sv_player->v.currentammo = sv_player->v.ammo_nails;
		break;
	case RIT_PLASMA_GUN: //same as HIT_PROXIMITY_GUN
		if (rogue)
			sv_player->v.currentammo = sv_player->v.ammo_cells;
		if (hipnotic)
			sv_player->v.currentammo = sv_player->v.ammo_rockets;
		break;
	}
	//johnfitz
}

// QVR BEGIN: client model preview commands use only the selected frame and precache index.
float *Host_ViewFrame (int *index)
{
	int		i;
	edict_t	*e = NULL;

	PR_SwitchQCVM(&sv.qcvm);
	for (i=0 ; i<qcvm->num_edicts ; i++)
	{
		e = EDICT_NUM(i);
		if ( !strcmp (PR_GetString(e->v.classname), "viewthing") )
			break;
	}

	if (i == qcvm->num_edicts)
	{
		e = NULL;
		Con_Printf ("No viewthing on map\n");
	}

	PR_SwitchQCVM(NULL);
	if (!e)
		return NULL;
	*index = (int)e->v.modelindex;
	return &e->v.frame;
}
// QVR END

//=============================================================================

/*
==================
Host_InitCommands
==================
*/
void Host_InitCommands (void)
{
	Host_InitSaveThread ();
	// QVR BEGIN: presentation commands only exist on interactive hosts.
	if (Host_LocalClient ())
		Host_LocalClient ()->initClient ();
	// QVR END

	FileList_RegisterCommands (); // QVR: commands for local content
	Cmd_AddCommand ("mapname", Host_Mapname_f); //johnfitz
	Cmd_AddCommand ("randmap", Host_Randmap_f); //ericw

	Cmd_AddCommand_ClientCommand ("status", Host_Status_f);
	Cmd_AddCommand ("quit", Host_Quit_f);
	Cmd_AddCommand_ClientCommand ("god", Host_God_f);
	Cmd_AddCommand_ClientCommand ("notarget", Host_Notarget_f);
	Cmd_AddCommand_ClientCommand ("infstamina", Host_InfStamina_f); // QVR
	Cmd_AddCommand_ClientCommand ("fly", Host_Fly_f);
	Cmd_AddCommand ("map", Host_Map_f);
	Cmd_AddCommand ("restart", Host_Restart_f);
	Cmd_AddCommand ("changelevel", Host_Changelevel_f);
	// QVR: connect and reconnect are local commands.
	Cmd_AddCommand_ClientCommand ("name", Host_Name_f);
	Cmd_AddCommand_ClientCommand ("noclip", Host_Noclip_f);
	Cmd_AddCommand_ClientCommand ("setpos", Host_SetPos_f); //QuakeSpasm

	Cmd_AddCommand_ClientCommand ("say", Host_Say_f);
	Cmd_AddCommand_ClientCommand ("say_team", Host_Say_Team_f);
	Cmd_AddCommand_ClientCommand ("tell", Host_Tell_f);
	Cmd_AddCommand_ClientCommand ("color", Host_Color_f);
	Cmd_AddCommand_ClientCommand ("kill", Host_Kill_f);
	Cmd_AddCommand_ClientCommand ("pause", Host_Pause_f);
	Cmd_AddCommand_ClientCommand ("spawn", Host_Spawn_f);
	Cmd_AddCommand_ClientCommand ("begin", Host_Begin_f);
	Cmd_AddCommand_ClientCommand ("prespawn", Host_PreSpawn_f);
	Cmd_AddCommand_ClientCommand ("kick", Host_Kick_f);
	Cmd_AddCommand_ClientCommand ("ping", Host_Ping_f);
	Cmd_AddCommand ("load", Host_Loadgame_f);
	Cmd_AddCommand ("save", Host_Savegame_f);
	Cmd_AddCommand_ClientCommand ("give", Host_Give_f);

	// QVR: demo loop commands registered by the client.
	// QVR: viewthing preview commands registered there too.
}

