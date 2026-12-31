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
// cl_main.c  -- client main loop

// QVR BEGIN: includes (the includes rounds: quakedef.h split; the VR API)
#include "q_defs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "q_limits.h"
#include "q_items.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "net.h"
#include "cmd.h"
#include "q_entity_effects.h" // QVR: protocol effects
#include "vr/vr_map_authority.h" // QVR: read only the local server status
#include "console.h"
#include "screen.h"
#include "render.h"
#include "view.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "cdaudio.h"
#include "vr/vr_profile.h"
#include "glquake.h"
#include "host.h"
#include "host_session.h" // QVR: close the local world synchronously
#include "vr/vr_alloccount.h"
#include "SDL_clipboard.h"
#include "SDL_timer.h"
#include "vr/vr_tracy.h"
#include "cl_window.h"
#include "SDL_error.h"
#include "bgmusic.h"
#include "vr/vr_api_host.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_phys.h"
#include "vr/vr_api_client.h"
#include "vr/vr_api_content.h"
#include "cvar_type.h"
#include "vr/vr_modelmetadata.h" // QVR: the entities by kind (vr/iw/cl_entlists.c)
// QVR END

// we need to declare some mouse variables here, because the menu system
// references them even when on a unix system.

// these two are not intended to be set directly
cvar_t	cl_name = {"_cl_name", "player", CVAR_ARCHIVE};
cvar_t	cl_color = {"_cl_color", "0", CVAR_ARCHIVE};

cvar_t	cl_shownet = {"cl_shownet","0",CVAR_NONE};	// can be 0, 1, or 2
cvar_t	cl_nolerp = {"cl_nolerp","0",CVAR_NONE};

cvar_t	cfg_unbindall = {"cfg_unbindall", "1", CVAR_ARCHIVE};

cvar_t	freelook = {"freelook","1", CVAR_ARCHIVE};
cvar_t	lookspring = {"lookspring","0", CVAR_ARCHIVE};
cvar_t	lookstrafe = {"lookstrafe","0", CVAR_ARCHIVE};
cvar_t	sensitivity = {"sensitivity","3", CVAR_ARCHIVE|CVAR_SEATPREF}; // QVR: (splitopts: each player's)

cvar_t	m_pitch = {"m_pitch","0.022", CVAR_ARCHIVE};
cvar_t	m_yaw = {"m_yaw","0.022", CVAR_ARCHIVE};
cvar_t	m_forward = {"m_forward","1", CVAR_ARCHIVE};
cvar_t	m_side = {"m_side","0.8", CVAR_ARCHIVE};

cvar_t	cl_maxpitch = {"cl_maxpitch", "90", CVAR_ARCHIVE}; //johnfitz -- variable pitch clamping
cvar_t	cl_minpitch = {"cl_minpitch", "-90", CVAR_ARCHIVE}; //johnfitz -- variable pitch clamping

cvar_t	cl_mwheelpitch = {"cl_mwheelpitch", "5", CVAR_ARCHIVE};

cvar_t	cl_startdemos = {"cl_startdemos", "1", CVAR_ARCHIVE};
cvar_t	cl_confirmquit = {"cl_confirmquit", "2", CVAR_ARCHIVE}; // 0=off; 1=simple; 2=classic

// QVR BEGIN: cls, cl, the entity tables: the current seat's (client.h's clientseat_t, splitscreen phase 5)

/*
=====================
CL_SeatNetReady

QVR: a seat's client made ready on its first use (seats 1-3; seat 0's is the game's own, CL_Init's and
Host_Init's): disconnected, out of the demo loop, its message buffer its own.
=====================
*/
void CL_SeatNetReady (clientseat_t *net)
{
	if (net->ready)
		return;
	net->ready = true;
	net->cstatic.state = ca_disconnected;
	net->cstatic.demonum = -1;
	net->cstatic.message.data = net->messagebuf;
	net->cstatic.message.maxsize = (int) sizeof (net->messagebuf);
	net->cstatic.message.cursize = 0;
}
// QVR END

extern cvar_t	r_lerpmodels, r_lerpmove; //johnfitz // QVR: was also host_netinterval, v_punchangles (host.h; the seat's view)


#include "vr/iw/cl_entlists.c" // QVR: the client's entities by kind (CL_EntLists), for the effects that look at every one each frame

// QVR BEGIN: release one seat, retaining its scoreboard only within a world.
static clientseat_t *CL_ResetState (qboolean keepScores)
{
	const int seat = CL_SeatIndex ();
	clientseat_t *net = CL_SeatNetIfMade (seat);
	scoreboard_t *scores = keepScores ? net->cstate.scores : NULL;
	int i;
	for (i = 0; i < MAX_CL_STATS; i++)
		VR_HeapFree (cl.statss[i]); // QVR: was free (counted: vr_alloccount)
	// QVR: no client VM
	VR_ReplicaMap (seat, NULL, 0, 0); // QVR: release the shared world before freeing its models
	memset (&cl, 0, sizeof(cl));
	net->cstate.scores = scores;
	return net;
}

void CL_FreeState(void)
{
	CL_ResetState (false);
}
// QVR END

/*
=====================
CL_ClearState

=====================
*/
void CL_ClearState (void)
{
	// QVR: was CSQC_Shutdown run here (Quake VR runs no CSQC)
	if (!VR_HostsWorld () /* QVR: local server */)
		Host_Session ()->clearMemory (); // QVR: synchronous local lifecycle

// wipe the entire cl structure
	clientseat_t *net = CL_ResetState (true); // QVR: reuse the scoreboard across seat reconnects
	CL_ClockRestarted (); // QVR: a time kept from the last map is long ago in this one (vr_clientstamp.hpp)

	SZ_Clear (&cls.message);

// clear other arrays
	memset (cl_dlights, 0, sizeof(cl_dlights));
	memset (cl_lightstyle, 0, sizeof(cl_lightstyle));
	memset (cl_temp_entities, 0, sizeof(cl_temp_entities));
	cl_numpreviews = 0; // QVR: drop draw-only previews
	memset (cl_beams, 0, sizeof(cl_beams));

	//johnfitz -- cl_entities is now dynamically allocated
	// QVR BEGIN: reuse this seat's entity table until the level hunk is freed
	const int wanted = CLAMP (MIN_EDICTS,(int)max_edicts.value,MAX_EDICTS);
	if (!net->entities || wanted > net->max_edicts)
	{
		cl_max_edicts = wanted;
		net->entities = (entity_t *) Hunk_AllocName (cl_max_edicts*sizeof(entity_t), "cl_entities");
		cl_entlists.nums[0] = NULL;
	}
	else
		memset (net->entities, 0, net->max_edicts * sizeof (*net->entities));
	// QVR END
	//johnfitz
	CL_AllocEntLists (&cl_entlists, cl_max_edicts, cl_entityupdates); // QVR: the entities by kind

	// QVR BEGIN: the seat's view
	memset (V_SeatView ()->punchangles, 0, sizeof (V_SeatView ()->punchangles)); // QVR: the seat's view
}

/*
=====================
CL_ForgetModels

QVR: the models were reset (a game or campaign switch: COM_SwitchGameInternal, after Mod_ResetAll, the client
disconnected): nothing of the client's points at them any more. Its state as at start-up, before any map: what a map's
load does first (CL_ClearState), without freeing the memory (the hunk is the next map's to free). Frames run before the
next map (the "Loading..." notice's, vr_loading.cpp; the menus) then see no world, as at start-up, not a world model
whose slot was cleared (no nodes: "Mod_PointInLeaf: bad model"; archive/ROUND22.md, "The Loading... crash, root cause").
=====================
*/
static void CL_ForgetSeatModels (void)
{
	int i;

	CL_FreeState (); // cl.worldmodel, the model precaches, the static entities, the view model, the stats

	memset (cl_dlights, 0, sizeof(cl_dlights));
	memset (cl_lightstyle, 0, sizeof(cl_lightstyle));
	memset (cl_temp_entities, 0, sizeof(cl_temp_entities));
	cl_numpreviews = 0; // QVR: drop draw-only previews
	memset (cl_beams, 0, sizeof(cl_beams));
	if (cl_entities)
		for (i = 0; i < cl_max_edicts; i++)
			cl_entities[i].model = NULL;
	cl_numvisedicts = 0;
}

void CL_ForgetModels (void)
{
	int seat, was = CL_SeatIndex ();

	CL_ForgetSeatModels ();
	for (seat = 0; seat < CL_SeatCount (); seat++) // splitscreen: the other seats' clients had the same models
	{
		if (seat == was || !CL_SeatNetIfMade (seat))
			continue;
		CL_SeatSet (seat);
		cls.signon = 0; // (not drawn before its next map; the seat lets go of the ended game in CL_SeatFrame)
		CL_ForgetSeatModels ();
	}
	CL_SeatSet (was);
	// QVR END
}

/*
=====================
CL_Disconnect

Sends a disconnect message to the server
This is also called on Host_Error, so it shouldn't cause any errors
=====================
*/
void CL_Disconnect (void)
{
	if (key_dest == key_message)
		Key_EndChat ();	// don't get stuck in chat mode

// stop sounds (especially looping!)
	S_StopAllSounds (true);
	BGM_PauseFor (BGM_PAUSE_DISCONNECT); // QVR: distinct disconnect pause bit so XR/vidmode cannot resume stale map music

// if running a local server, shut it down
	if (cls.demoplayback)
		CL_StopPlayback ();
	else if (cls.state == ca_connected)
	{
		if (cls.demorecording)
			CL_Stop_f ();

		Con_DPrintf ("Sending clc_disconnect\n");
		SZ_Clear (&cls.message);
		MSG_WriteByte (&cls.message, clc_disconnect);
		NET_SendUnreliableMessage (cls.netcon, &cls.message);
		SZ_Clear (&cls.message);
		NET_Close (cls.netcon);

		cls.state = ca_disconnected;
		// QVR BEGIN: disconnect the local world and reset the primary seat
		if (VR_HostsWorld ())
			Host_Session ()->shutdown (false); // QVR: listen host only
		if (CL_SeatIndex () == 0)
			VR_CrouchDisconnected (); // QVR END: a game left (CL_EstablishConnection comes through here again)
	}

	cls.demoplayback = cls.timedemo = false;
	cls.demopaused = false;
	cl.intermission = 0;
	cl.sendprespawn = false;
	CL_ClearSignons ();
	VR_ReplicaMap (CL_SeatIndex (), NULL, 0, 0); // QVR: the old map is no longer connected
	// QVR BEGIN
	if (CL_SeatIndex () == 0)
	{
		VR_ServerRulesLeft (); // a remote server's rules no longer govern: the player's own back
	}
	// QVR END

	V_ResetEffects ();
}

void CL_Disconnect_f (void)
{
	CL_Disconnect ();
	BGM_Stop ();
	CDAudio_Stop ();
	if (VR_HostsWorld () /* QVR: local server */)
		Host_Session ()->shutdown (false); // QVR: listen host only
}


/*
=====================
CL_EstablishConnection

Host should be either "local" or a net address to be passed on
=====================
*/
void CL_EstablishConnection (const char *host)
{
	net_connect_t request = {0}; // QVR: per-attempt feedback
	if (cls.state == ca_dedicated)
		return;

	if (cls.demoplayback)
		return;

	CL_Disconnect ();

	// QVR BEGIN: capture the initiating seat once, before the driver can pump the screen
	request.seat = CL_SeatIndex ();
	CL_SeatName (request.seat, request.name, sizeof (request.name));
	request.progress = SCR_UpdateScreen;
	cls.netcon = NET_Connect (host, &request);
	M_ConnectResult (cls.netcon != NULL, request.reason);
	// QVR END
	// QVR BEGIN: (netmismatch) a server that refused: its reason said
	if (!cls.netcon && q_strcasecmp (host, "local"))
	{
		// QVR: (netmismatch) a server that refused (its reason: another Quake VR version, full, banned...) or didn't
		// answer (the driver said so): expected, said once and plainly, the game ended without Host_Error's stack trace
		// (kept for a failed "local", a real error). The menu shows the reason too (m_return_reason).
		const char *refusal = NET_ConnectRefusal ();
		if (*refusal)
			Con_Printf ("\nCouldn't join %s: %s\n\n", host, refusal);
		Host_EndGame ("CL_Connect: couldn't join %s%s%s", host, *refusal ? ": " : "", refusal);
	}
	// QVR END
	if (!cls.netcon)
		Host_Error ("CL_Connect: connect failed");
	Con_DPrintf ("CL_EstablishConnection: connected to %s\n", host);
	NET_AcceptStale (cls.netcon, 2); // QVR: (mpjitter) a datagram overtaken on the way: its one-shot events still played
	VR_MpNoteConnect (host); // QVR: where to join again after mounting the server's map package (vr/vr_mpdownload.cpp)

	cls.demonum = -1;			// not in the demo loop now
	cls.state = ca_connected;
	CL_ClearSignons ();			// need all the signon messages before playing
	MSG_WriteByte (&cls.message, clc_nop);	// NAT Fix from ProQuake
}

#include "vr/iw/cl_main_seats.c" // QVR: splitscreen seats 1-3 join and leave the local game; a seat's own name (CL_SeatName, CL_SeatConnectLocal, CL_SeatDisconnect) (moved out as it was)

/*
=====================
CL_SignonReply

An svc_signonnum has been received, perform a client side setup
=====================
*/
void CL_SignonReply (void)
{
	char 	str[8192];

	Con_DPrintf ("CL_SignonReply: %i\n", cls.signon);

	switch (cls.signon)
	{
	case 1:
		cl.sendprespawn = true;
		break;

	case 2:
		MSG_WriteByte (&cls.message, clc_stringcmd);
		CL_SeatName (CL_SeatIndex (), str, sizeof (str)); // QVR: (splitscreen: seat n's own)
		MSG_WriteString (&cls.message, va("name %s\n", Cmd_Quote (str)));

		VR_PlayerColourSignon (); // QVR: splitmenu2: the colours are the hue's (no setting of their own)
		MSG_WriteByte (&cls.message, clc_stringcmd);
		MSG_WriteString (&cls.message, va("color %i %i\n", ((int)cl_color.value)>>4, ((int)cl_color.value)&15));

		MSG_WriteByte (&cls.message, clc_stringcmd);
		sprintf (str, "spawn %s", cls.spawnparms);
		MSG_WriteString (&cls.message, str);
		// QVR BEGIN: a Quake VR server's map files asked for (vr/vr_mapcheck.cpp): after "spawn", which clears his
		// reliable message, so the answer comes with its signon 3, read before "begin" puts him in the game; and the
		// carved world's edits replayed here (vr/vr_geomod_net.cpp), from the map's first
		VR_MapCheckAsk ();
		VR_GeomodNetAsk ();
		// QVR END
		break;

	case 3:
		MSG_WriteByte (&cls.message, clc_stringcmd);
		MSG_WriteString (&cls.message, "begin");
		Cache_Report ();		// print remaining memory
		if (!CL_SeatHeadless ()) // QVR: (a headless seat draws nothing: phase 7)
			VR_SignonPrewarm ();	// QVR: the first frame's first-use work, still behind the loading screen
		break;

	case 4:
		cl.spawntime = cl.mtime[0];
		// QVR BEGIN: an older server's unanswered map check said (vr/vr_mapcheck.cpp)
		if (CL_SeatIndex () == 0)
			VR_ShowLoadNotice ();
		VR_MapCheckSignedOn (); // QVR: an older server's unanswered map check said (vr/vr_mapcheck.cpp)
		Con_DPrintf ("Client signed on: %s\n", cl.mapname); // QVR: (changelevel_signon_test.sh waits on it)
		if (!CL_SeatHeadless ()) // QVR: (seat 0's screen: phase 7 gives the others theirs)
			SCR_EndLoadingPlaque ();		// allow normal screen updates
		// QVR END
		break;
	}
}

/*
=====================
CL_NextDemo

Called to play the next demo in the demo loop
=====================
*/
void CL_NextDemo (void)
{
	char	str[1024];

	if (cls.demonum == -1)
		return;		// don't play demos

	if (!cls.demos[cls.demonum][0] || cls.demonum == MAX_DEMOS)
	{
		cls.demonum = 0;
		if (!cls.demos[cls.demonum][0])
		{
			Con_Printf ("No demos listed with startdemos\n");
			cls.demonum = -1;
			CL_Disconnect();
			return;
		}
	}

	SCR_BeginLoadingPlaque ();

	sprintf (str,"playdemo %s 1\n", cls.demos[cls.demonum]);
	Cbuf_InsertText (str);
	cls.demonum++;
}

/*
==============
CL_PrintEntities_f
==============
*/
void CL_PrintEntities_f (void)
{
	entity_t	*ent;
	int			i;

	if (cls.state != ca_connected)
		return;

	for (i=0,ent=cl_entities ; i<cl.num_entities ; i++,ent++)
	{
		Con_Printf ("%3i:",i);
		if (!ent->model)
		{
			Con_Printf ("EMPTY\n");
			continue;
		}
		Con_Printf ("%s:%2i  (%5.1f,%5.1f,%5.1f) [%5.1f %5.1f %5.1f]\n"
		,ent->model->name,ent->frame, ent->origin[0], ent->origin[1], ent->origin[2], ent->angles[0], ent->angles[1], ent->angles[2]);
	}
}

/*
===============
CL_IsPlayerEnt
===============
*/
qboolean CL_IsPlayerEnt (const entity_t *ent)
{
	return PTR_IN_RANGE (ent, cl_entities + 1, cl_entities + 1 + cl.maxclients);
}

/*
===============
CL_SetLightstyle

Sets the lightstyle map and updates the length, peak, and average values
===============
*/
void CL_SetLightstyle (int i, const char *str)
{
	q_strlcpy (cl_lightstyle[i].map, str, MAX_STYLESTRING);
	cl_lightstyle[i].length = Q_strlen(cl_lightstyle[i].map);
	//johnfitz -- save extra info
	if (cl_lightstyle[i].length)
	{
		int j, total = 0;
		cl_lightstyle[i].peak = 'a';
		for (j=0; j<cl_lightstyle[i].length; j++)
		{
			total += cl_lightstyle[i].map[j] - 'a';
			cl_lightstyle[i].peak = q_max(cl_lightstyle[i].peak, cl_lightstyle[i].map[j]);
		}
		cl_lightstyle[i].average = total / cl_lightstyle[i].length + 'a';
	}
	else
		cl_lightstyle[i].average = cl_lightstyle[i].peak = 'm';
	//johnfitz
}

/*
===============
CL_AllocDlight

===============
*/
dlight_t *CL_AllocDlight (int key)
{
	int		i;
	dlight_t	*dl;

// first look for an exact key match
	if (key)
	{
		dl = cl_dlights;
		for (i=0 ; i<MAX_DLIGHTS ; i++, dl++)
		{
			if (dl->key == key)
			{
				memset (dl, 0, sizeof(*dl));
				dl->key = key;
				dl->color[0] = dl->color[1] = dl->color[2] = 1; //johnfitz -- lit support via lordhavoc
				dl->spawn = cl.time - 0.001;
				return dl;
			}
		}
	}

// then look for anything else
	dl = cl_dlights;
	for (i=0 ; i<MAX_DLIGHTS ; i++, dl++)
	{
		if (dl->die < cl.time || dl->spawn > cl.time)
		{
			memset (dl, 0, sizeof(*dl));
			dl->key = key;
			dl->color[0] = dl->color[1] = dl->color[2] = 1; //johnfitz -- lit support via lordhavoc
			dl->spawn = cl.time - 0.001;
			return dl;
		}
	}

	VR_LimitHit (QVR_LIMIT_DLIGHTS); // QVR: counted and warned (was silent: the first light taken over)
	dl = &cl_dlights[0];
	memset (dl, 0, sizeof(*dl));
	dl->key = key;
	dl->color[0] = dl->color[1] = dl->color[2] = 1; //johnfitz -- lit support via lordhavoc
	dl->spawn = cl.time - 0.001;
	return dl;
}


/*
===============
CL_DecayLights

===============
*/
void CL_DecayLights (void)
{
	int			i;
	dlight_t	*dl;
	float		time;

	time = cl.time - cl.oldtime;

	dl = cl_dlights;
	for (i=0 ; i<MAX_DLIGHTS ; i++, dl++)
	{
		if (dl->die < cl.time || dl->spawn > cl.time || !dl->radius)
			continue;

		dl->radius -= time*dl->decay;
		if (dl->radius < 0)
			dl->radius = 0;
	}
}


/*
===============
CL_LerpPoint

Determines the fraction between the last two messages that the objects
should be put at.
===============
*/
float	CL_LerpPoint (void)
{
	float	f, frac;

	f = cl.mtime[0] - cl.mtime[1];

	if (!f || cls.timedemo || (VR_HostsWorld () /* QVR: local server */ && !host_netinterval))
	{
		cl.time = cl.mtime[0];
		return 1;
	}

	if (f > 0.1) // dropped packet, or start of demo
	{
		cl.mtime[1] = cl.mtime[0] - 0.1;
		f = 0.1;
	}

	frac = (cl.time - cl.mtime[1]) / f;

	if (frac < 0)
	{
		if (frac < -0.01)
			cl.time = cl.mtime[1];
		frac = 0;
	}
	else if (frac > 1)
	{
		if (frac > 1.01)
			cl.time = cl.mtime[0];
		frac = 1;
	}

	//johnfitz -- better nolerp behavior
	if (cl_nolerp.value)
		return 1;
	//johnfitz

	return frac;
}

/*
===============
CL_ResetTrail
===============
*/
static void CL_ResetTrail (entity_t *ent)
{
	ent->traildelay = 1.f / 72.f;
	VectorCopy (ent->origin, ent->trailorg);
}

/*
===============
CL_RocketTrail

Rate-limiting wrapper over R_RocketTrail
===============
*/
static void CL_RocketTrail (entity_t *ent, int type)
{
	ent->traildelay -= cl.time - cl.oldtime;
	if (ent->traildelay > 0.f)
		return;
	// QVR: splitscreen: the entity's trail drawn from one seat's client a frame (CL_SeatEffectFirst)
	if (CL_SeatEffectFirst (SEATFX_TRAIL, (int)(ent - cl_entities), NULL) && !VR_EntityTrail ((int)(ent - cl_entities), type)) // QVR: Quake VR's particles
		R_RocketTrail (ent->trailorg, ent->origin, type);
	CL_ResetTrail (ent);
}

/*
===============
CL_RelinkEntities
===============
*/
void CL_RelinkEntities (void)
{
	const client_state_t *snapshot = &cl; // QVR: this seat's entity timestamps and trail protocol
	entity_t	*ent;
	int			i, j;
	float		frac, f, d;
	vec3_t		delta;
	float		bobjrotate;
	dlight_t	*dl;

// determine partial update time
	frac = CL_LerpPoint ();
	VR_InterpFrame (); // QVR: a remote server's interpolation buffer: its clock (vr/vr_netsnap.cpp)

	cl_numvisedicts = 0;

//
// interpolate player info
//
	for (i=0 ; i<3 ; i++)
		cl.velocity[i] = cl.mvelocity[1][i] +
			frac * (cl.mvelocity[0][i] - cl.mvelocity[1][i]);

	SCR_UpdateZoom ();

	if (cls.demoplayback)
	{
	// interpolate the angles
		for (j=0 ; j<3 ; j++)
		{
			d = cl.mviewangles[0][j] - cl.mviewangles[1][j];
			if (d > 180)
				d -= 360;
			else if (d < -180)
				d += 360;
			cl.viewangles[j] = cl.mviewangles[1][j] + frac*d;
		}
	}

	bobjrotate = anglemod(100*cl.time);

// start on the entity after the world
	for (i=1,ent=cl_entities+1 ; i<cl.num_entities ; i++,ent++)
	{
		if (!ent->model)
		{	// empty slot
			
			// ericw -- efrags are only used for static entities in GLQuake
			// ent can't be static, so this is a no-op.
			//if (ent->forcelink)
			//	R_RemoveEfrags (ent);	// just became empty
			continue;
		}

// if the object wasn't included in the last packet, remove it
		if (ent->msgtime != snapshot->mtime[0]) // QVR
		{
			ent->model = NULL;
			ent->lerpflags |= LERP_RESETMOVE|LERP_RESETANIM; //johnfitz -- next time this entity slot is reused, the lerp will need to be reset
			continue;
		}

		// QVR BEGIN: a remote server's others (not stepping monsters: the renderer lerps their steps): from the interpolation
		// buffer, a delay behind the newest message (vr/vr_netsnap.cpp; MP_PLAN.md, B7b)
		if (!(r_lerpmove.value && (ent->lerpflags & LERP_MOVESTEP)) && VR_InterpEntity (i, ent->origin, ent->angles))
		{	// (placed)
		}
		else if (ent->forcelink)
		{	// the entity was not updated in the last message
		// QVR END
			// so move to the final spot
			VectorCopy (ent->msg_origins[0], ent->origin);
			VectorCopy (ent->msg_angles[0], ent->angles);
		}
		else
		{	// if the delta is large, assume a teleport and don't lerp
			vec3_t	from;		// QVR: where the lerp starts
			float	turn = 0.f;	// QVR: ... and the yaw a teleporter turned the entity by
			f = frac;
			VectorCopy (ent->msg_origins[1], from); // QVR
			for (j=0 ; j<3 ; j++)
			{
				delta[j] = ent->msg_origins[0][j] - ent->msg_origins[1][j];
				if (delta[j] > 100 || delta[j] < -100)
				{
					f = 1;		// assume a teleportation, not a motion
					ent->lerpflags |= LERP_RESETMOVE; //johnfitz -- don't lerp teleports
				}
			}
			// QVR BEGIN: carried through a teleporter (vr_portals_walk): the lerp goes on from the older place carried
			// through it, not a snap to the newer (a tick ahead, then still for a frame: vr/vr_portals.cpp)
			if (f == 1 && VR_PortalLerpFrom (ent->msg_origins[1], ent->msg_origins[0], from, &turn))
			{
				f = frac;
				VectorSubtract (ent->msg_origins[0], from, delta);
			}
			// QVR: ... and between gates under 100 units apart (no snap: Quake's lerp went straight through the wall
			// between them), when the older place carried lands much nearer the newer than it was
			else if (f != 1 && VectorLength (delta) > 24.f)
			{
				float	t = 0.f;
				vec3_t	c;
				if (VR_PortalLerpFrom (ent->msg_origins[1], ent->msg_origins[0], c, &t))
				{
					vec3_t	rest;
					VectorSubtract (ent->msg_origins[0], c, rest);
					if (VectorLength (rest) < 0.5f * VectorLength (delta))
					{
						VectorCopy (c, from);
						VectorCopy (rest, delta);
						turn = t;
					}
				}
			}
			// QVR END

			//johnfitz -- don't cl_lerp entities that will be r_lerped
			if (r_lerpmove.value && (ent->lerpflags & LERP_MOVESTEP))
				f = 1;
			//johnfitz

		// interpolate the origin and angles
			for (j=0 ; j<3 ; j++)
			{
				ent->origin[j] = from[j] + f*delta[j]; // QVR: (from: msg_origins[1], or it carried through a teleporter)

				d = ent->msg_angles[0][j] - ent->msg_angles[1][j] - (j == YAW ? turn : 0.f); // QVR: (turn)
				if (d > 180)
					d -= 360;
				else if (d < -180)
					d += 360;
				ent->angles[j] = ent->msg_angles[1][j] + (j == YAW ? turn : 0.f) + f*d; // QVR: (turn)
			}
		}

		VR_PredictRelink (i, ent->origin); // QVR: our own walk predicted; the lift we stand on at its newest (vr/vr_predict.cpp, B8)

		if (ent->forcelink || ent->lerpflags & LERP_RESETMOVE)
			CL_ResetTrail (ent);

// rotate binary objects locally
		if (((ent->model->flags & EF_ROTATE) || VR_ModelSpins (i)) && !VR_SuppressModelRotate (i)) // QVR: rigid bodies keep their angles; weapon pickups drawn as their props spin
			ent->angles[1] = bobjrotate;

		if (ent->effects & EF_BRIGHTFIELD)
			R_EntityParticles (ent);

		if (ent->effects & EF_MUZZLEFLASH)
		{
			vec3_t		fv, rv, uv;

			dl = CL_AllocDlight (i);
			VectorCopy (ent->origin,  dl->origin);
			dl->origin[2] += 16;
			AngleVectors (ent->angles, fv, rv, uv);

			VectorMA (dl->origin, 18, fv, dl->origin);
			dl->radius = 200 + (rand()&31);
			dl->minlight = 32;
			dl->die = cl.time + 0.1;
			VR_TuneDlight (QVR_DLIGHT_MUZZLE, i, dl); // QVR: at the gun, bigger, coloured, fading

			//johnfitz -- assume muzzle flash accompanied by muzzle flare, which looks bad when lerped
			if (r_lerpmodels.value != 2)
			{
			if (ent == &cl_entities[cl.viewentity])
				cl.viewent.lerpflags |= LERP_RESETANIM|LERP_RESETANIM2; //no lerping for two frames
			else
				ent->lerpflags |= LERP_RESETANIM|LERP_RESETANIM2; //no lerping for two frames
			}
			//johnfitz
		}
		if (ent->effects & EF_BRIGHTLIGHT)
		{
			dl = CL_AllocDlight (i);
			VectorCopy (ent->origin,  dl->origin);
			dl->origin[2] += 16;
			dl->radius = 400 + (rand()&31);
			dl->die = cl.time + 0.001;
		}
		if (ent->effects & EF_DIMLIGHT)
		{
			dl = CL_AllocDlight (i);
			VectorCopy (ent->origin,  dl->origin);
			dl->radius = 200 + (rand()&31);
			dl->die = cl.time + 0.001;
		}
		if (ent->effects & EF_QEX_QUADLIGHT)
		{
			dl = CL_AllocDlight (i);
			VectorCopy (ent->origin,  dl->origin);
			dl->radius = 200 + (rand()&31);
			dl->die = cl.time + 0.001;
			dl->color[0] = 0.25f;
			dl->color[1] = 0.25f;
			dl->color[2] = 1.0f;
		}
		if (ent->effects & EF_QEX_PENTALIGHT)
		{
			dl = CL_AllocDlight (i);
			VectorCopy (ent->origin,  dl->origin);
			dl->radius = 200 + (rand()&31);
			dl->die = cl.time + 0.001;
			dl->color[0] = 1.0f;
			dl->color[1] = 0.25f;
			dl->color[2] = 0.25f;
		}

		if (ent->model->flags & EF_GIB)
		// QVR BEGIN: Quake VR's blood trail, drops and splats
		{
			if (VR_GibTrail (i, 0)) // QVR: Quake VR's blood trail, drops and splats
				CL_ResetTrail (ent);
			else
				CL_RocketTrail (ent, 2);
		}
		else if (ent->model->flags & EF_ZOMGIB)
		{
			if (VR_GibTrail (i, 1)) // QVR
				CL_ResetTrail (ent);
			else
				CL_RocketTrail (ent, 4);
		}
		// QVR END
		else if (ent->model->flags & EF_TRACER)
			CL_RocketTrail (ent, 3);
		else if (ent->model->flags & EF_TRACER2)
			CL_RocketTrail (ent, 5);
		else if (ent->model->flags & EF_ROCKET)
		{
			CL_RocketTrail (ent, 0);
			dl = CL_AllocDlight (i);
			VectorCopy (ent->origin, dl->origin);
			dl->radius = 200;
			dl->die = cl.time + 0.01;
			VR_TuneDlight (QVR_DLIGHT_ROCKET, i, dl); // QVR
		}
		else if (ent->model->flags & EF_GRENADE)
		// QVR BEGIN: not a hand grenade with its pin in
		{
			if (VR_GrenadeTrail (i)) // QVR: not a hand grenade with its pin in
				CL_RocketTrail (ent, 1);
			else
				CL_ResetTrail (ent);
		}
		// QVR END
		else if (ent->model->flags & EF_TRACER3)
			CL_RocketTrail (ent, 6);
		else
		{
			// QVR BEGIN: splitscreen: one seat's trail a frame; explosion debris and underwater projectile bubble trails
			VR_ExplosionDebrisTrail (i); // an explosion's chunk: its fire trail (one seat's), each seat's own glow
			if (CL_SeatEffectFirst (SEATFX_DEBRIS, i, NULL))
			{
				VR_BrainChunkTrail (i, ent->model); // a brain chunk's blood: drops, splats where it lands (vr/vr_decals.cpp)
				VR_ProjectileTrail (i, ent, snapshot->protocolflags); // plasma sparks and underwater projectile wakes
			}
			// QVR END
			CL_ResetTrail (ent);
		}
		VR_ProjectileLight (i); // QVR: hell knight flames, scrag spit, vore balls and lasers light up the room
		VR_DistortionTrail (i); // QVR: bullet time's distortion trail behind a projectile (vr/vr_bttrails.cpp)

		ent->forcelink = false;

		if (i == cl.viewentity && !chase_active.value)
			continue;

		if (VR_BulletHoleSprite (i)) // QVR: a chip decal in its place
			continue;

		if (cl_numvisedicts < MAX_VISEDICTS)
		{
			cl_visedicts[cl_numvisedicts] = ent;
			cl_numvisedicts++;
		}
	}

	// QVR BEGIN: profile (the relink's own parts: archive/PERF_1102.md)
	VR_ProfileBegin ("relink: held"); // QVR: profile (the relink's own parts: archive/PERF_1102.md)
	VR_RelinkHeld (); // QVR: what the local player carries is drawn in the hands
	VR_ProfileEnd ();
	VR_ProfileBegin ("relink: ragdoll swap");
	VR_RagdollSwap (); // QVR: the ragdolls drawn with their skinned models (vr/vr_ragdoll.cpp)
	VR_ProfileEnd ();
	VR_ProfileBegin ("relink: armed arms");
	VR_RelinkArmedGrunts (); // QVR: armed grunts' weapons on their drawn hands (vr/vr_hitreact.cpp)
	VR_ProfileEnd ();
	VR_ProfileBegin ("relink: rig2 swap");
	VR_Rig2Swap (); // QVR: live grunts and enforcers drawn on the authored rig, and the Rig Studio's subject (vr/vr_rig2_game.cpp)
	VR_ProfileEnd ();
	VR_RelinkWornTanks (); // QVR: their back tanks on their drawn backs (vr/vr_adtank.cpp)
}


/*
===============
CL_ReadLockstep

QVR: a lockstep client's waiting frame (vr_mp_lockstep_ahead, vr_mptest.cpp B14e): the server's messages read up to the
one that lets its next move go (or that ends its signon), nothing relinked, no time passing; its signon replies sent.
===============
*/
/*
===============
CL_CheckServerSilence

QVR: (B16) a vanished server: a remote server silent past vr_mp_client_timeout (a crash, a lost link: NetQuake's own
net_messagetimeout is 5 minutes) ends the game here, back to the server browser with the reason (vr/vr_nethud.cpp: the
notice before it). Never a listen host's or single player's game (a loopback connection).
===============
*/
static void CL_CheckServerSilence (void)
{
	if (cls.state != ca_connected || VR_ServerSilence () < 2)
		return;
	Con_Printf ("%s\n", VR_ServerSilenceReason ());
	M_ServerLost ("Server stopped responding");
	Host_EndGame ("%s", VR_ServerSilenceReason ());
}

void CL_ReadLockstep (void)
{
	int ret;

	VR_RagdollRestore ();
	while (cls.state == ca_connected && VR_LockstepReadsMore ())
	{
		ret = CL_GetMessage ();
		if (ret == -1)
			Host_Error ("CL_ReadLockstep: lost server connection");
		if (!ret)
			break;
		cl.last_received_message = realtime;
		VR_NoteServerMessage (ret);
		CL_ParseServerMessage ();
	}
	CL_CheckServerSilence (); // QVR: (B16)
	if (cls.state == ca_connected && cls.signon < SIGNONS && cls.message.cursize && NET_CanSendMessage (cls.netcon))
	{
		if (NET_SendMessage (cls.netcon, &cls.message) == -1)
			Host_Error ("CL_ReadLockstep: lost server connection");
		SZ_Clear (&cls.message);
	}
}
	// QVR END

/*
===============
CL_ReadFromServer

Read all incoming data from the server
===============
*/
int CL_ReadFromServer (void)
{
	int			ret; // QVR: was also extern int num_temp_entities (the seat's: client.h)
	int			num_beams = 0; //johnfitz
	int			num_dlights = 0; //johnfitz
	beam_t		*b; //johnfitz
	dlight_t	*l; //johnfitz
	int			i; //johnfitz

	VR_RagdollRestore (); // QVR: the ragdolls' and authored-rig grunts' own models back (vr/vr_ragdoll.cpp): each seat's own
						  // (split18: seats 2-4's were never put back, drawn in their rest pose every other frame)
	CL_AdvanceTime ();
	// QVR BEGIN: (splitrender): a splitscreen seat's clock is seat 1's
	if (CL_SeatIndex () > 0 && VR_HostsWorld () /* QVR: local server */ && !cls.demoplayback) // QVR (splitrender): a splitscreen seat's clock is seat 1's
	{
		// Every local seat reads the one server's messages in the same host frame, but each clock was set on its own (its
		// signon's CL_LerpPoint snapped it to a server time sent as a float, then frames added): seat 2's ran some 3e-8 s
		// off seat 1's, so a moving entity's lerp (R_MoveLerpBlend) put it a float step apart in the two tiles (the
		// seat_render test's ragdoll hashed apart in 1-3 frames of 16). Seat 1 read first this frame (host.c's seat loop).
		const clientseat_t *lead = CL_SeatNetOf (0);
		if (lead->cstatic.state == ca_connected && !lead->cstatic.demoplayback)
		{
			cl.oldtime = lead->cstate.oldtime;
			cl.time = lead->cstate.time;
		}
	}
	// QVR END

	if (!VR_LockstepReadHeld ()) // QVR: a lockstep client's moving frame reads nothing (its waiting frames: CL_ReadLockstep)
	do
	{
		ret = CL_GetMessage ();
		if (ret == -1)
			Host_Error ("CL_ReadFromServer: lost server connection");
		if (!ret)
			break;

		cl.last_received_message = realtime;
		VR_NoteServerMessage (ret); // QVR: the byte counts by kind (vr_net_bytes)
		VR_ProfileBegin ("parse"); // QVR: profile
		CL_ParseServerMessage ();
		VR_ProfileEnd (); // QVR
	} while (ret && cls.state == ca_connected);

	if (cl_shownet.value)
		Con_Printf ("\n");
	// QVR BEGIN: (B16) the server's silence; splitscreen seats; profile; VR lights and effects
	CL_CheckServerSilence (); // QVR: (B16)
	if (!CL_SeatDrawn ()) // QVR: splitscreen: a seat not drawn keeps its client world as read (a seat in a tile relinks its own)
		return 0;
	if (SCR_ViewsDrawn () > 1) // QVR: splitscreen: the relink's choices by the eye (the lights near it) from this seat's own
		VectorCopy (V_SeatView ()->drawnorg, r_refdef.vieworg); // (its tile's pass sets the refdef again)

	VR_ProfileBegin ("relink"); // QVR: profile
	CL_RelinkEntities ();
	VR_ProfileEnd (); // QVR
	VR_ProfileBegin ("temp entities"); // QVR: profile
	CL_UpdateTEnts ();
	VR_ProfileEnd (); // QVR
	VR_WallTorchFlames (); // QVR: taken wall torches' flames (vr_walltorch.cpp), among each drawn seat's temp entities
	if (!CL_SeatHeadless ()) // QVR: splitscreen: (a test's: seat 0's)
		VR_TestEffects (); // QVR: vr_particle_test quake's sprite (vr_client.cpp)
	VR_TorchLights (); // QVR: torches and flames flicker light onto the room (each drawn seat's own lights: phase 7)
	VR_FlameLights (); // QVR: the flamethrowers' streams light the room (vr/vr_emissive.cpp)
	// QVR END

//johnfitz -- devstats

	//visedicts
	if (cl_numvisedicts > 256 && dev_peakstats.visedicts <= 256)
		Con_DWarning ("%i visedicts exceeds standard limit of 256 (max = %d).\n", cl_numvisedicts, MAX_VISEDICTS);
	dev_stats.visedicts = cl_numvisedicts;
	dev_peakstats.visedicts = q_max(cl_numvisedicts, dev_peakstats.visedicts);

	//temp entities
	if (num_temp_entities > 64 && dev_peakstats.tempents <= 64)
		Con_DWarning ("%i tempentities exceeds standard limit of 64 (max = %d).\n", num_temp_entities, MAX_TEMP_ENTITIES);
	dev_stats.tempents = num_temp_entities;
	dev_peakstats.tempents = q_max(num_temp_entities, dev_peakstats.tempents);

	//beams
	for (i=0, b=cl_beams ; i< MAX_BEAMS ; i++, b++)
		if (b->model && b->starttime <= cl.time && b->endtime >= cl.time)
			num_beams++;
	if (num_beams > 24 && dev_peakstats.beams <= 24)
		Con_DWarning ("%i beams exceeded standard limit of 24 (max = %d).\n", num_beams, MAX_BEAMS);
	dev_stats.beams = num_beams;
	dev_peakstats.beams = q_max(num_beams, dev_peakstats.beams);

	//dlights
	for (i=0, l=cl_dlights ; i<MAX_DLIGHTS ; i++, l++)
		if (l->die >= cl.time && l->spawn <= cl.time && l->radius)
			num_dlights++;
	if (num_dlights > 32 && dev_peakstats.dlights <= 32)
		Con_DWarning ("%i dlights exceeded standard limit of 32 (max = %d).\n", num_dlights, MAX_DLIGHTS);
	dev_stats.dlights = num_dlights;
	dev_peakstats.dlights = q_max(num_dlights, dev_peakstats.dlights);

//johnfitz

//
// bring the links up to date
//
	return 0;
}

/*
=================
CL_UpdateViewAngles

Spike: split from CL_SendCmd, to do clientside viewangle changes separately from outgoing packets.
=================
*/
void CL_AccumulateCmd (void)
{
	if (cls.signon == SIGNONS)
	{
		vec3_t lookbefore; // QVR: the angles before this frame's look (the flatscreen fly camera takes the look)
		VectorCopy (cl.viewangles, lookbefore);

		//basic keyboard looking
		CL_AdjustAngles ();

		//accumulate movement from other devices
		IN_Move (&cl.pendingcmd);

		// QVR BEGIN: the flatscreen fly camera (vr_flat_flycam; vr/vr_flycam.cpp): while it flies the look just taken turns the
		// camera, and his own angles go back to what they were -- he does not turn.
		VR_FlatFlycamLook (lookbefore, cl.viewangles);

		// QVR: flatscreen play looks within vr_flat_pitch_up / vr_flat_pitch_down (vr/vr_flatplay.cpp). The look keys, the
		// arrow keys and the wheel (CL_AdjustAngles, just above) and the mouse, the stick and the gyro (IN_Move, just above)
		// have all had their say by here, so one bound covers every way of looking, before the frame's move is sent
		// (CL_SendCmd) and before the view is built. Outside the mode the angle comes back as it was, so plain play and a
		// headset are bounded by cl_maxpitch / cl_minpitch alone -- and those each ran first this frame, so the mode's
		// window only ever narrows what they let through.
		cl.viewangles[PITCH] = VR_FlatPitchClamp (cl.viewangles[PITCH]); // QVR
		// QVR END
	}
}

/*
=================
CL_SendCmd
=================
*/
void CL_SendCmd (void)
{
	usercmd_t		cmd;

	VR_FlushHeldCommands (); // QVR: (mpoverflow) commands held while cls.message was full, as room comes (none when not connected)
	if (cls.state != ca_connected)
		return;

	if (cls.signon == SIGNONS)
	{
	// get basic movement from keyboard
		CL_BaseMove (&cmd);

	// allow mice or other external controllers to add to the move
		cmd.forwardmove	+= cl.pendingcmd.forwardmove;
		cmd.sidemove	+= cl.pendingcmd.sidemove;
		cmd.upmove		+= cl.pendingcmd.upmove;
		VR_AdjustMove (&cmd.forwardmove, &cmd.sidemove, &cmd.upmove); // QVR

	// send the unreliable message
		CL_SendMove (&cmd);
	}
	else
		CL_SendMove (NULL);
	memset(&cl.pendingcmd, 0, sizeof(cl.pendingcmd));

	if (cls.demoplayback)
	{
		SZ_Clear (&cls.message);
		return;
	}

// send the reliable message
	if (!cls.message.cursize)
		return;		// no message at all

	if (!NET_CanSendMessage (cls.netcon))
	{
		Con_DPrintf ("CL_SendCmd: can't send\n");
		return;
	}

	if (NET_SendMessage (cls.netcon, &cls.message) == -1)
		Host_Error ("CL_SendCmd: lost server connection");

	SZ_Clear (&cls.message);
}

/*
=============
CL_Tracepos_f -- johnfitz

display impact point of trace along VPN
=============
*/
void CL_Tracepos_f (void)
{
	vec3_t	v, w;

	if (cls.state != ca_connected)
		return;

	VectorMA(r_refdef.vieworg, 8192.0, vpn, v);
	TraceLine(r_refdef.vieworg, v, w);

	if (VectorLength(w) == 0)
		Con_Printf ("Tracepos: trace didn't hit anything\n");
	else
		Con_Printf ("Tracepos: (%i %i %i)\n", (int)w[0], (int)w[1], (int)w[2]);
}

/*
=============
CL_Viewpos_f -- johnfitz

display client's position and angles
=============
*/
void CL_Viewpos_f (void)
{
	char buf[256];
	if (cls.state != ca_connected)
		return;

	// player position
	q_snprintf (buf, sizeof (buf),
		"(%.0f %.0f %.0f) %.0f %.0f %.0f",
		cl_entities[cl.viewentity].origin[0],
		cl_entities[cl.viewentity].origin[1],
		cl_entities[cl.viewentity].origin[2],
		cl.viewangles[PITCH],
		cl.viewangles[YAW],
		cl.viewangles[ROLL]
	);
	Con_SafePrintf ("Player pos: %s\n", buf);

	if (Cmd_Argc () >= 2 && !q_strcasecmp (Cmd_Argv (1), "copy"))
		if (SDL_SetClipboardText (buf) < 0)
			Con_SafePrintf ("Clipboard copy failed: %s\n", SDL_GetError ());

	// camera position
	Con_SafePrintf ("Camera pos: (%.0f %.0f %.0f) %.0f %.0f %.0f\n",
		r_refdef.vieworg[0],
		r_refdef.vieworg[1],
		r_refdef.vieworg[2],
		r_refdef.viewangles[PITCH],
		r_refdef.viewangles[YAW],
		r_refdef.viewangles[ROLL]
	);

	// sun mangle
	Con_SafePrintf ("Sun mangle: %.0f %.0f %.0f\n",
		NormalizeAngle (r_refdef.viewangles[YAW]) + 180.f,
		r_refdef.viewangles[PITCH],
		r_refdef.viewangles[ROLL]
	);
}

/*
===============
CL_Viewpos_Completion_f -- tab completion for the viewpos command
===============
*/
static void CL_Viewpos_Completion_f (const char *partial)
{
	if (Cmd_Argc () != 2)
		return;
	Con_AddToTabList ("copy", partial, NULL);
}

/*
=============
CL_SetStat_f
=============
*/
void CL_SetStat_f (void)
{
	int i, argc, stnum;
	double value;

	for (i = 1, argc = Cmd_Argc (); i + 1 < argc; i += 2)
	{
		stnum = atoi (Cmd_Argv (i));
		if (stnum < 0 || stnum >= MAX_CL_STATS)
			Host_Error ("CL_SetStat_f: stnum(%d) >= MAX_CL_STATS\n", stnum);

		value = atof (Cmd_Argv (i + 1));
		// QVR: the weapon in the hand is a model's number (V_CalcRefdef's cl.model_precache[]), as in svc_updatestat
		if (stnum == STAT_WEAPON && !(value >= 0 && value < MAX_MODELS))
			Host_Error ("CL_SetStat_f: weapon model %g >= MAX_MODELS\n", value);
		cl.statsf[stnum] = (float)value;
		cl.stats[stnum] = (int)value;
	}
}

/*
=============
CL_SetStatString_f
=============
*/
void CL_SetStatString_f (void)
{
	int i, argc, stnum;

	for (i = 1, argc = Cmd_Argc (); i + 1 < argc; i += 2)
	{
		stnum = atoi (Cmd_Argv (i));
		if (stnum < 0 || stnum >= MAX_CL_STATS)
			Host_Error ("CL_SetStatString_f: stnum(%d) >= MAX_CL_STATS\n", stnum);

		VR_HeapFree (cl.statss[stnum]); // QVR: was free (counted)
		cl.statss[stnum] = strdup (Cmd_Argv (i + 1));
	}
}

/*
=================
V_Water_f
=================
*/
void V_Water_f (void)
{
	if (Cmd_Argc () < 2)
		return;
	cl.forceunderwater = atoi (Cmd_Argv (1));
}

/*
=================
CL_Init
=================
*/
void CL_Init (void)
{
	cmd_function_t *cmd;

	SZ_Alloc (&cls.message, 4096); // QVR: was 1024; the VR client's own commands (prefs, held poses) are up to 1 KB each

	CL_InitInput ();
	CL_InitTEnts ();

	Cvar_RegisterVariable (&cl_name);
	Cvar_RegisterVariable (&cl_color);
	Cvar_RegisterVariable (&cl_upspeed);
	Cvar_RegisterVariable (&cl_forwardspeed);
	Cvar_RegisterVariable (&cl_backspeed);
	Cvar_RegisterVariable (&cl_sidespeed);
	Cvar_RegisterVariable (&cl_movespeedkey);
	Cvar_RegisterVariable (&cl_yawspeed);
	Cvar_RegisterVariable (&cl_pitchspeed);
	Cvar_RegisterVariable (&cl_anglespeedkey);
	Cvar_RegisterVariable (&cl_shownet);
	Cvar_RegisterVariable (&cl_nolerp);
	Cvar_RegisterVariable (&freelook);
	Cvar_RegisterVariable (&lookspring);
	Cvar_RegisterVariable (&lookstrafe);
	Cvar_RegisterVariable (&sensitivity);
	
	Cvar_RegisterVariable (&cl_alwaysrun);

	Cvar_RegisterVariable (&m_pitch);
	Cvar_RegisterVariable (&m_yaw);
	Cvar_RegisterVariable (&m_forward);
	Cvar_RegisterVariable (&m_side);

	Cvar_RegisterVariable (&cfg_unbindall);

	Cvar_RegisterVariable (&cl_maxpitch); //johnfitz -- variable pitch clamping
	Cvar_RegisterVariable (&cl_minpitch); //johnfitz -- variable pitch clamping

	Cvar_RegisterVariable (&cl_mwheelpitch);

	Cvar_RegisterVariable (&cl_startdemos);
	Cvar_RegisterVariable (&cl_confirmquit);

	Cmd_AddCommand ("entities", CL_PrintEntities_f);
	Cmd_AddCommand ("disconnect", CL_Disconnect_f);
	Cmd_AddCommand ("record", CL_Record_f);
	Cmd_AddCommand ("stop", CL_Stop_f);
	Cmd_AddCommand ("playdemo", CL_PlayDemo_f);
	Cmd_AddCommand ("timedemo", CL_TimeDemo_f);

	Cmd_AddCommand ("tracepos", CL_Tracepos_f); //johnfitz
	cmd = Cmd_AddCommand ("viewpos", CL_Viewpos_f); //johnfitz
	if (cmd)
		cmd->completion = CL_Viewpos_Completion_f;

	Cmd_AddCommand_ServerCommand ("st", CL_SetStat_f);
	Cmd_AddCommand_ServerCommand ("sts", CL_SetStatString_f);

	Cmd_AddCommand_ServerCommand ("v_water", V_Water_f);
}


// QVR BEGIN: client forwarding moved from cmd.c
void CL_ForwardCommand (void)
{
	if (cls.state != ca_connected)
	{
		Con_Printf ("Can't \"%s\", not connected\n", Cmd_Argv(0));
		return;
	}

	if (cls.demoplayback)
		return;		// not really connected

	// QVR: (mpoverflow) written with no check, it overflowed cls.message (4096 B) when the client's own commands, or
	// many forwarded ones while the server had not acknowledged the last message, had filled it: a Host_Error, the game
	// gone. Now one whole command, held for a later frame while it does not fit (vr/vr_client.cpp).
	{
		// QVR: forwarded as one message, one too long refused (VR_ForwardToServer); was SZ_Print of the name, then the args
		const qboolean named = q_strcasecmp (Cmd_Argv(0), "cmd") != 0;
		const char *args = Cmd_Argc() > 1 ? Cmd_Args() : "\n";
		char text[4000];
		const int n = q_snprintf (text, sizeof (text), "%s%s%s", named ? Cmd_Argv(0) : "", named ? " " : "", args ? args : "");
		if (n < 0 || n >= (int) sizeof (text))
		{
			Con_Printf ("\x02" "\"%s\" not sent: %d characters, more than a message holds\n", Cmd_Argv(0), n);
			return;
		}
		VR_ForwardToServer (text);
	}
}
// QVR END

// QVR BEGIN: interactive pacing belongs to the window, outside the server loop.
void CL_IdleWindow (void)
{
	const qboolean testbg = getenv ("QVR_TEST_BACKGROUND") != NULL;
	const qboolean unfocused = !VR_UnfocusedFullRate () &&
		(VR_DebugWindowUnfocused () || (!testbg && !VID_HasMouseOrInputFocus ()));

	// The headset runtime paces its own frames, even with an unfocused mirror.
	if ((unfocused || (cl.paused && !testbg)) && !VR_HeadsetUp ())
	{
		VR_TRACY_DETAIL (1, "frame: unfocused sleep", SDL_Delay(16));
	}
	scr_skipupdate = !testbg && VID_IsMinimized () && !VR_HeadsetUp ();
	if (scr_skipupdate)
	{
		VR_TRACY_DETAIL (1, "frame: minimized sleep", SDL_Delay(32));
	}
}
// QVR END
