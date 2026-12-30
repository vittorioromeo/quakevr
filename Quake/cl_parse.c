/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
Copyright (C) 2010-2014 QuakeSpasm developers
Copyright (C) 2016      Spike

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
// cl_parse.c  -- parse a message received from the server

// QVR BEGIN: includes (the includes rounds: quakedef.h split; the VR API)
#include "q_defs.h"
#include <stdlib.h>
#include <string.h>
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "protocol.h"
#include "net.h"
#include "cmd.h"
#include "vr/vr_map_authority.h" // QVR: read only the local server status
#include "console.h"
#include "vid.h"
#include "screen.h"
#include "render.h"
#include "view.h"
#include "sbar.h"
#include "q_sound.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "cdaudio.h"
#include "vr/vr_profile.h"
#include "glquake.h"
#include "host.h"
#include "bgmusic.h"
#include "steam.h"
#include "vr/vr_api_host.h" // QVR: VR_AchievementAwarded
#include "vr/vr_api_core.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_client.h"
#include "vr/vr_api_content.h"
// QVR END

const char *svc_strings[] = // seat-shared: the messages' names (QVR: splitscreen's seat_state check)
{
	"svc_bad",
	"svc_nop",
	"svc_disconnect",
	"svc_updatestat",
	"svc_version",		// [long] server version
	"svc_setview",		// [short] entity number
	"svc_sound",			// <see code>
	"svc_time",			// [float] server time
	"svc_print",			// [string] null terminated string
	"svc_stufftext",		// [string] stuffed into client's console buffer
						// the string should be \n terminated
	"svc_setangle",		// [vec3] set the view angle to this absolute value

	"svc_serverinfo",		// [long] version
						// [string] signon string
						// [string]..[0]model cache [string]...[0]sounds cache
						// [string]..[0]item cache
	"svc_lightstyle",		// [byte] [string]
	"svc_updatename",		// [byte] [string]
	"svc_updatefrags",	// [byte] [short]
	"svc_clientdata",		// <shortbits + data>
	"svc_stopsound",		// <see code>
	"svc_updatecolors",	// [byte] [byte]
	"svc_particle",		// [vec3] <variable>
	"svc_damage",			// [byte] impact [byte] blood [vec3] from

	"svc_spawnstatic",
	"OBSOLETE svc_spawnbinary",
	"svc_spawnbaseline",

	"svc_temp_entity",		// <variable>
	"svc_setpause",
	"svc_signonnum",
	"svc_centerprint",
	"svc_killedmonster",
	"svc_foundsecret",
	"svc_spawnstaticsound",
	"svc_intermission",
	"svc_finale",			// [string] music [string] text
	"svc_cdtrack",			// [byte] track [byte] looptrack
	"svc_sellscreen",
	"svc_cutscene",
//johnfitz -- new server messages
	"",	// 35
	"",	// 36
	"svc_skybox", // 37					// [string] skyname
	"svc_botchat", // 38 (2021 RE-RELEASE)
	"", // 39
	"svc_bf", // 40						// no data
	"svc_fog", // 41					// [byte] density [byte] red [byte] green [byte] blue [float] time
	"svc_spawnbaseline2", //42			// support for large modelindex, large framenum, alpha, using flags
	"svc_spawnstatic2", // 43			// support for large modelindex, large framenum, alpha, using flags
	"svc_spawnstaticsound2", //	44		// [coord3] [short] samp [byte] vol [byte] aten
//johnfitz

// 2021 RE-RELEASE:
	"svc_setviews", // 45
	"svc_updateping", // 46
	"svc_updatesocial", // 47
	"svc_updateplinfo", // 48
	"svc_rawprint", // 49
	"svc_servervars", // 50
	"svc_seq", // 51
	"svc_achievement", // 52
	"svc_chat", // 53
	"svc_levelcompleted", // 54
	"svc_backtolobby", // 55
	"svc_localsound" // 56
};
#define NUM_SVC_STRINGS Q_COUNTOF(svc_strings)

#define warn_about_nehahra_protocol (cl_seat->warn_nehahra) // QVR: the current seat's connection's (client.h)


//=============================================================================

/*
===============
CL_EntityNum

This error checks and tracks the total number of entities
===============
*/
entity_t	*CL_EntityNum (int num)
{
	//johnfitz -- check minimum number too
	if (num < 0)
		Host_Error ("CL_EntityNum: %i is an invalid number",num);
	//john

	if (num >= cl.num_entities)
	{
		if (num >= cl_max_edicts) //johnfitz -- no more MAX_EDICTS
			Host_Error ("CL_EntityNum: %i is an invalid number",num);
		while (cl.num_entities<=num)
		{
			cl_entities[cl.num_entities].colormap = vid.colormap;
			cl_entities[cl.num_entities].lerpflags |= LERP_RESETMOVE|LERP_RESETANIM; //johnfitz
			cl_entities[cl.num_entities].baseline.scale = ENTSCALE_DEFAULT;
			cl.num_entities++;
		}
	}

	return &cl_entities[num];
}


/*
==================
CL_ParseStartSoundPacket
==================
*/
void CL_ParseStartSoundPacket(void)
{
	vec3_t	pos;
	int	channel, ent;
	int	sound_num;
	int	volume;
	int	field_mask;
	float	attenuation;
	float	pitch; // QVR
	int	i;
	sfx_t	*sfx; // QVR

	field_mask = MSG_ReadByte();

	// QVR BEGIN: louder than full (protocol.h), clamped to SND_VOLUME_MAX
	if (field_mask & SND_LOUD)
	{
		volume = (unsigned short) MSG_ReadShort ();
		volume = q_min (volume, SND_VOLUME_MAX);
	}
	// QVR END
	else if (field_mask & SND_VOLUME)
		volume = MSG_ReadByte ();
	else
		volume = DEFAULT_SOUND_PACKET_VOLUME;

	if (field_mask & SND_ATTENUATION)
		attenuation = MSG_ReadByte () / 64.0;
	else
		attenuation = DEFAULT_SOUND_PACKET_ATTENUATION;

	// QVR BEGIN: its playback rate (protocol.h)
	if (field_mask & SND_PITCH) // QVR: its playback rate (protocol.h)
		pitch = (unsigned short) MSG_ReadShort () / 4000.f;
	else
		pitch = 1.f;
	// QVR END

	//johnfitz -- PROTOCOL_FITZQUAKE
	if (field_mask & SND_LARGEENTITY)
	{
		ent = MSG_ReadIndex (2, cl_max_edicts, "CL_ParseStartSoundPacket: entity"); // QVR
		channel = MSG_ReadByte ();
	}
	else
	{
		channel = (unsigned short) MSG_ReadShort ();
		ent = channel >> 3;
		channel &= 7;
	}

	sound_num = MSG_ReadIndex ((field_mask & SND_LARGESOUND) ? 2 : 1, MAX_SOUNDS, "CL_ParseStartSoundPacket: sound"); // QVR
	//johnfitz

	if (ent >= cl_max_edicts) //johnfitz -- no more MAX_EDICTS (QVR (MP_PLAN B26): >=, was >)
		Host_Error ("CL_ParseStartSoundPacket: ent = %i", ent);

	for (i = 0; i < 3; i++)
		pos[i] = MSG_ReadCoord (cl.protocolflags);

	// QVR BEGIN: truncated packet or out-of-range channel; the player's own volume (vr/vr_ownvolume.cpp; silent: no notification either); the wrist gadget's notification
	if (msg_badread || channel < 0 || channel > SND_MAX_CHANNEL)
		return;
	sfx = cl.sound_precache[sound_num];
	if (VR_SndOwnVolume (sfx, &volume, &attenuation) && (CL_SeatHeadless () || !VR_GameSound (ent, sfx)))
		S_StartSoundPitch (ent, channel, sfx, pos, volume/255.0, attenuation, pitch);
	// QVR END
}

/*
==================
CL_ParseLocalSound - for 2021 rerelease
==================
*/
void CL_ParseLocalSound(void)
{
	int field_mask, sound_num;
	const sfx_t *sfx; // QVR

	field_mask = MSG_ReadByte();
	sound_num = MSG_ReadIndex ((field_mask & SND_LARGESOUND) ? 2 : 1, MAX_SOUNDS, "CL_ParseLocalSound"); // QVR

	sfx = cl.sound_precache[sound_num];
	if (sfx) // QVR: NULL: not precached, or no sound at all (S_PrecacheSound)
		S_LocalSound (sfx->name);
}

/*
==================
CL_KeepaliveMessage

When the client is taking a long time to load stuff, send keepalive messages
so the server doesn't disconnect.
==================
*/
static byte	net_olddata[NET_MAXMESSAGE]; // seat-shared: scratch, within one call (QVR: splitscreen's seat_state check)
void CL_KeepaliveMessage (void)
{
	float	time;
	static float lastmsg;
	int		ret;
	sizebuf_t	old;
	byte	*olddata;

	if (VR_HostsWorld () /* QVR: local server */)
		return;		// no need if server is local
	if (cls.demoplayback)
		return;

// read messages from server, should just be nops
	olddata = net_olddata;
	old = net_message;
	memcpy (olddata, net_message.data, net_message.cursize);

	do
	{
		ret = CL_GetMessage ();
		switch (ret)
		{
		default:
			Host_Error ("CL_KeepaliveMessage: CL_GetMessage failed");
		case 0:
			break;	// nothing waiting
		case 1:
			Host_Error ("CL_KeepaliveMessage: received a message");
			break;
		case 2:
			if (cl_stalemessage) // QVR: (mpjitter) an overtaken datagram: nothing to read while loading
				break;
			if (MSG_ReadByte() != svc_nop)
				Host_Error ("CL_KeepaliveMessage: datagram wasn't a nop");
			break;
		}
	} while (ret);

	net_message = old;
	memcpy (net_message.data, olddata, net_message.cursize);

// check time
	time = Sys_DoubleTime ();
	if (time - lastmsg < 5)
		return;
	lastmsg = time;

	// QVR BEGIN: not while a reliable message is in flight (it keeps the connection alive itself): a send then restarted the
	// reliable window past the unacked chunks (net_dgrm.c sendChunkBase), and the resend's offsets wrapped (a crash of a
	// lagged client loading a big map: mp_predictclimb, MP_PLAN B12)
	if (!NET_CanSendMessage (cls.netcon))
		return;
	// QVR END

// write out a nop
	Con_Printf ("--> client to server keepalive\n");

	MSG_WriteByte (&cls.message, clc_nop);
	NET_SendMessage (cls.netcon, &cls.message);
	SZ_Clear (&cls.message);
}

/*
==================
CL_ParseServerInfo
==================
*/
static void CL_ParseServerInfoRun (void);

// QVR: a map's load, a scope of its own for the profiler (its hitch log).
void CL_ParseServerInfo (void)
// QVR BEGIN: profile (the rest in CL_ParseServerInfoRun)
{
	VR_ProfileBegin ("map load"); // QVR: profile (the rest in CL_ParseServerInfoRun)
	CL_ParseServerInfoRun ();
	VR_ProfileEnd ();
}

static void CL_ParseServerInfoRun (void)
// QVR END
{
	const char	*str;
	int		i;
	int		nummodels, numsounds;
	char	model_precache[MAX_MODELS][MAX_QPATH];
	char	sound_precache[MAX_SOUNDS][MAX_QPATH];

	Con_DPrintf ("Serverinfo packet received.\n");
	VR_TimeLoadBegin ("client"); // QVR: load timing (vr_startup_times)

// ericw -- bring up loading plaque for map changes within a demo.
//          it will be hidden in CL_SignonReply.
	if (cls.demoplayback)
		SCR_BeginLoadingPlaque();
	// QVR BEGIN: a changelevel can leave a frame between the loading plaque and serverinfo.
	// Stop the old map's channels before forgetting their owners. Only the first seat owns the mixer.
	else if (!CL_SeatHeadless ())
		S_StopAllSounds (false);
	// QVR END

//
// wipe the client_state_t struct
//
	if (!CL_SeatHeadless ()) // QVR: this level starts unpaused
		BGM_ResumeFor (BGM_PAUSE_GAME); // QVR
	CL_ClearState ();
	VR_OnClientClearState (); // QVR

// parse protocol version number
	i = MSG_ReadLong ();
	//johnfitz -- support multiple protocols
	if (i != PROTOCOL_NETQUAKE && i != PROTOCOL_FITZQUAKE && i != PROTOCOL_RMQ) {
		Con_Printf ("\n"); //because there's no newline after serverinfo print
		Host_Error ("Server returned version %i, not %i or %i or %i", i, PROTOCOL_NETQUAKE, PROTOCOL_FITZQUAKE, PROTOCOL_RMQ);
	}
	cl.protocol = i;
	//johnfitz

	if (cl.protocol == PROTOCOL_RMQ)
	{
		const unsigned int supportedflags = (PRFL_SHORTANGLE | PRFL_FLOATANGLE | PRFL_24BITCOORD | PRFL_FLOATCOORD | PRFL_EDICTSCALE | PRFL_INT32COORD
			| PRFL_QUAKEVR | PRFL_QUAKEVR_PROGS | PRFL_QUAKEVR_CLIENT_FX); // QVR
		
		// mh - read protocol flags from server so that we know what protocol features to expect
		cl.protocolflags = (unsigned int) MSG_ReadLong ();
		
		if (0 != (cl.protocolflags & (~supportedflags)))
		{
			Con_Warning("PROTOCOL_RMQ protocolflags %i contains unsupported flags\n", cl.protocolflags);
		}
	}
	else cl.protocolflags = 0;
	VR_ReplicaMap (CL_SeatIndex (), NULL, cl.protocolflags, 0); // QVR: protocol known before loading model shapes

// parse maxclients
	cl.maxclients = MSG_ReadByte ();
	if (cl.maxclients < 1 || cl.maxclients > MAX_SCOREBOARD)
	{
		Host_Error ("Bad maxclients (%u) from server", cl.maxclients);
	}
	// QVR BEGIN: a fixed-size scoreboard survives same-map reconnects
	// Same-world seat reconnects reuse the scoreboard. A world clear drops the pointer.
	scoreboard_t **scores = &cl.scores;
	if (!*scores)
		*scores = (scoreboard_t *) Hunk_AllocName (MAX_SCOREBOARD * sizeof (**scores), "scores");
	else
		memset (*scores, 0, MAX_SCOREBOARD * sizeof (**scores));
	// QVR END

// parse gametype
	cl.gametype = MSG_ReadByte ();

// parse signon message
	str = MSG_ReadString ();
	q_strlcpy (cl.levelname, str, sizeof(cl.levelname));

// seperate the printfs so the server message can have a color
	Con_Printf ("\n%s\n", Con_Quakebar(40)); //johnfitz
	Con_Printf ("%c%s\n", 2, str);

//johnfitz -- tell user which protocol this is
	Con_Printf ("Using protocol %i\n", i);

// first we go through and touch all of the precache data that still
// happens to be in the cache, so precaching something else doesn't
// needlessly purge it

// precache models
	memset (cl.model_precache, 0, sizeof(cl.model_precache));
	for (nummodels = 1 ; ; nummodels++)
	{
		str = MSG_ReadString ();
		if (!str[0])
			break;
		if (nummodels == MAX_MODELS)
		{
			Host_Error ("Server sent too many model precaches");
		}
		if (strlen (str) >= MAX_QPATH) // QVR
			Host_Error ("Server sent a model name too long");
		q_strlcpy (model_precache[nummodels], str, MAX_QPATH);
		Mod_TouchModel (str);
	}

	if (nummodels == 1) // QVR: a damaged message (model_precache[1], the world, is read below)
		Host_Error ("Server sent no world model");

	//johnfitz -- check for excessive models
	if (nummodels >= 2048)
		Con_Warning ("%i models exceeds QS limit of 2048 (max = %d).\n", nummodels, MAX_MODELS);
	else if (nummodels >= 256)
		Con_DWarning ("%i models exceeds standard limit of 256 (max = %d).\n", nummodels, MAX_MODELS);
	//johnfitz

// precache sounds
	memset (cl.sound_precache, 0, sizeof(cl.sound_precache));
	for (numsounds = 1 ; ; numsounds++)
	{
		str = MSG_ReadString ();
		if (!str[0])
			break;
		if (numsounds == MAX_SOUNDS)
		{
			Host_Error ("Server sent too many sound precaches");
		}
		if (strlen (str) >= MAX_QPATH) // QVR: S_FindName's Sys_Error closed the program
			Host_Error ("Server sent a sound name too long");
		q_strlcpy (sound_precache[numsounds], str, MAX_QPATH);
		S_TouchSound (str);
	}

	//johnfitz -- check for excessive sounds
	if (numsounds >= 256)
		Con_DWarning ("%i sounds exceeds standard limit of 256 (max = %d).\n", numsounds, MAX_SOUNDS);
	//johnfitz

//
// now we try to load everything else until a cache allocation fails
//

	// copy the naked name of the map file to the cl structure -- O.S
	COM_StripExtension (COM_SkipPath(model_precache[1]), cl.mapname, sizeof(cl.mapname));

	VR_StepBegin ("client: models precached"); // QVR: the start-up trace (vr_startlog.cpp)
	for (i = 1; i < nummodels; i++)
	{
		VR_StepProgress ("model %d of %d: %s", i, nummodels - 1, model_precache[i]); // QVR
		VR_LoadCount (i - 1, nummodels - 1); // QVR: the loading panel's (flatloadbar)
		cl.model_precache[i] = Mod_ForName (model_precache[i], false);
		if (i == 1) VR_ReplicaMap (CL_SeatIndex (), cl.model_precache[i], cl.protocolflags, 0); // QVR: inline models need the map
		if (cl.model_precache[i] == NULL)
		{
			Host_Error ("Model %s not found", model_precache[i]);
		}
		CL_KeepaliveMessage ();
	}

	S_BeginPrecaching ();
	VR_TimeMark ("client: models precached"); // QVR
	VR_StepBegin ("client: sounds precached"); // QVR
	for (i = 1; i < numsounds; i++)
	{
		VR_StepProgress ("sound %d of %d: %s", i, numsounds - 1, sound_precache[i]); // QVR
		VR_LoadCount (i - 1, numsounds - 1); // QVR: the loading panel's (flatloadbar)
		cl.sound_precache[i] = S_PrecacheGameSound (sound_precache[i]); // QVR: (forgotten at a game switch)
		CL_KeepaliveMessage ();
	}
	S_EndPrecaching ();
	VR_TimeMark ("client: sounds precached"); // QVR

// local state
	cl_entities[0].model = cl.worldmodel = cl.model_precache[1];
	VR_ReplicaMap (CL_SeatIndex (), cl.worldmodel, cl.protocolflags, 1); // QVR: world resources ready

	// QVR BEGIN: startup timing; splitscreen: the shared renderer's map is seat 0's to set up
	VR_StepBegin ("client: R_NewMap"); // QVR
	if (!CL_SeatHeadless ()) // QVR: splitscreen: the shared renderer's map is seat 0's to set up (phase 7: each seat's view)
		R_NewMap ();
	VR_TimeMark ("client: R_NewMap"); // QVR
	// QVR END

	//johnfitz -- clear out string; we don't consider identical
	//messages to be duplicates if the map has changed in between
	con_lastcenterstring[0] = 0;
	//johnfitz

	Hunk_Check ();		// make sure nothing is hurt

	// QVR: movement flags reset with the rest of the seat stats.

	warn_about_nehahra_protocol = true; //johnfitz -- warn about nehahra protocol hack once per server connection

//johnfitz -- reset developer stats
	memset(&dev_stats, 0, sizeof(dev_stats));
	memset(&dev_peakstats, 0, sizeof(dev_peakstats));
	memset(&dev_overflows, 0, sizeof(dev_overflows));
}

/*
==================
CL_ParseUpdate

Parse an entity update message from the server
If an entities model or origin changes from frame to frame, it must be
relinked.  Other attributes can change without relinking.
==================
*/
void CL_ParseUpdate (int bits)
{
	int		i;
	qmodel_t	*model;
	int		modnum;
	qboolean	forcelink;
	entity_t	*ent;
	int		num;
	int		skin;
	int		prevframe;

	cl_entityupdates++; // QVR: an entity may have become a brush entity the client has (worldtrace::world)

	if (cls.signon == SIGNONS - 1)
	{	// first update is the final signon stage
		cls.signon = SIGNONS;
		CL_SignonReply ();
		VR_VisorSignon (); // QVR: the flatscreen visor boots (vr/vr_visor.cpp)
	}

	if (bits & U_MOREBITS)
	{
		i = MSG_ReadByte ();
		bits |= (i<<8);
	}

	//johnfitz -- PROTOCOL_FITZQUAKE
	if (cl.protocol == PROTOCOL_FITZQUAKE || cl.protocol == PROTOCOL_RMQ)
	{
		if (bits & U_EXTEND1)
			bits |= MSG_ReadByte() << 16;
		if (bits & U_EXTEND2)
			bits |= (int)((unsigned)MSG_ReadByte() << 24); // QVR: protocol 71 uses bit 31
	}
	//johnfitz

	num = MSG_ReadIndex ((bits & U_LONGENTITY) ? 2 : 1, cl_max_edicts, "CL_ParseUpdate: entity"); // QVR

	ent = CL_EntityNum (num);

	if (ent->msgtime != cl.mtime[1])
		forcelink = true;	// no previous frame to lerp from
	else
		forcelink = false;

	//johnfitz -- lerping
	if (ent->msgtime + 0.2 < cl.mtime[0]) //more than 0.2 seconds since the last message (most entities think every 0.1 sec)
		ent->lerpflags |= LERP_RESETANIM; //if we missed a think, we'd be lerping from the wrong frame
	//johnfitz

	ent->msgtime = cl.mtime[0];

	if (bits & U_MODEL)
	{
		modnum = MSG_ReadIndex (1, MAX_MODELS, "CL_ParseUpdate: model"); // QVR (its high byte: checked below)
	}
	else
		modnum = ent->baseline.modelindex;

	prevframe = ent->frame;
	if (bits & U_FRAME)
		ent->frame = MSG_ReadByte ();
	else
		ent->frame = ent->baseline.frame;

	if (bits & U_COLORMAP)
		i = MSG_ReadIndex (1, MAX_SCOREBOARD + 1, "CL_ParseUpdate: colormap"); // QVR (and below)
	else
		i = ent->baseline.colormap;
	if (!i)
		ent->colormap = vid.colormap;
	else
	{
		if (i > cl.maxclients) // QVR (MP_PLAN B18): a bad server message ends the game, not the program
			Host_Error ("CL_ParseUpdate: colormap %i > cl.maxclients", i);
		ent->colormap = cl.scores[i-1].translations;
	}
	ent->qvr_colour_player = (byte)i; // QVR: retain the validated translation index for body ownership
	if (bits & U_SKIN)
		skin = MSG_ReadByte();
	else
		skin = ent->baseline.skin;
	if (skin != ent->skinnum)
	{
		ent->skinnum = skin;
		if (num > 0 && num <= cl.maxclients)
			R_TranslateNewPlayerSkin (num - 1); //johnfitz -- was R_TranslatePlayerSkin
	}
	if (bits & U_EFFECTS)
		ent->effects = MSG_ReadByte();
	else
		ent->effects = ent->baseline.effects;

// shift the known values for interpolation
	VectorCopy (ent->msg_origins[0], ent->msg_origins[1]);
	VectorCopy (ent->msg_angles[0], ent->msg_angles[1]);

	if (bits & U_ORIGIN1)
		ent->msg_origins[0][0] = MSG_ReadCoord (cl.protocolflags);
	else
		ent->msg_origins[0][0] = ent->baseline.origin[0];
	if (bits & U_ANGLE1)
		ent->msg_angles[0][0] = MSG_ReadAngle(cl.protocolflags);
	else
		ent->msg_angles[0][0] = ent->baseline.angles[0];

	if (bits & U_ORIGIN2)
		ent->msg_origins[0][1] = MSG_ReadCoord (cl.protocolflags);
	else
		ent->msg_origins[0][1] = ent->baseline.origin[1];
	if (bits & U_ANGLE2)
		ent->msg_angles[0][1] = MSG_ReadAngle(cl.protocolflags);
	else
		ent->msg_angles[0][1] = ent->baseline.angles[1];

	if (bits & U_ORIGIN3)
		ent->msg_origins[0][2] = MSG_ReadCoord (cl.protocolflags);
	else
		ent->msg_origins[0][2] = ent->baseline.origin[2];
	if (bits & U_ANGLE3)
		ent->msg_angles[0][2] = MSG_ReadAngle(cl.protocolflags);
	else
		ent->msg_angles[0][2] = ent->baseline.angles[2];

	//johnfitz -- lerping for movetype_step entities
	if (bits & U_STEP)
	{
		ent->lerpflags |= LERP_MOVESTEP;
		ent->forcelink = true;
	}
	else
		ent->lerpflags &= ~LERP_MOVESTEP;
	//johnfitz

	//johnfitz -- PROTOCOL_FITZQUAKE and PROTOCOL_NEHAHRA
	if (cl.protocol == PROTOCOL_FITZQUAKE || cl.protocol == PROTOCOL_RMQ)
	{
		if (bits & U_ALPHA)
			ent->alpha = MSG_ReadByte();
		else
			ent->alpha = ent->baseline.alpha;
		if (bits & U_SCALE)
			ent->scale = MSG_ReadByte();
		else
			ent->scale = ent->baseline.scale;
		if (bits & U_FRAME2)
			ent->frame = (ent->frame & 0x00FF) | (MSG_ReadByte() << 8);
		if (bits & U_MODEL2)
			modnum = (modnum & 0x00FF) | (MSG_ReadByte() << 8);
		if (bits & U_LERPFINISH)
		{
			ent->lerpfinish = ent->msgtime + ((float)(MSG_ReadByte()) / 255);
			ent->lerpflags |= LERP_FINISH;
		}
		else
			ent->lerpflags &= ~LERP_FINISH;
		VR_ParseEntityUpdate (num, bits); // QVR
	}
	else if (cl.protocol == PROTOCOL_NETQUAKE)
	{
		//HACK: if this bit is set, assume this is PROTOCOL_NEHAHRA
		if (bits & U_TRANS)
		{
			float a, b;

			if (warn_about_nehahra_protocol)
			{
				Con_Warning ("nonstandard update bit, assuming Nehahra protocol\n");
				warn_about_nehahra_protocol = false;
			}

			a = MSG_ReadFloat();
			b = MSG_ReadFloat(); //alpha
			if (a == 2)
				MSG_ReadFloat(); //fullbright (not using this yet)
			ent->alpha = ENTALPHA_ENCODE(b);
		}
		else
			ent->alpha = ent->baseline.alpha;
		ent->scale = ent->baseline.scale;
	}
	//johnfitz

	//johnfitz -- moved here from above
	if (modnum < 0 || modnum >= MAX_MODELS) // QVR: U_MODEL2's high byte past the precache list (a damaged message: mp_fuzz, MP_PLAN B19)
		Host_Error ("CL_ParseUpdate: bad modnum %d", modnum);
	model = cl.model_precache[modnum];
	// QVR BEGIN: single-skin dynamite uses the skin byte for its fuse. Cache
	// the model check (bit 8) until the entity slot changes models.
	if (model != ent->model)
		ent->qvr_fuse = model && (!strcmp(model->name, "progs/vr_dynamite.mdl") ||
		                           !strcmp(model->name, "progs/vr_dynbundle.mdl")) ? 256 : 0;
	if (ent->qvr_fuse)
	{
		ent->qvr_fuse = 256 | skin;
		ent->skinnum = 0;
	}
	// QVR END
	if (model != ent->model)
	{
		ent->model = model;
	// automatic animation (torches, etc) can be either all together
	// or randomized
		if (model)
		{
			if (model->synctype == ST_FRAMETIME)
				ent->syncbase = -cl.time;
			else if (model->synctype == ST_RAND)
				ent->syncbase = (float)(rand()&0x7fff) / 0x7fff;
			else
				ent->syncbase = 0.0;
		}
		else
			forcelink = true;	// hack to make null model players work
		if (num > 0 && num <= cl.maxclients)
			R_TranslateNewPlayerSkin (num - 1); //johnfitz -- was R_TranslatePlayerSkin

		ent->lerpflags |= LERP_RESETANIM; //johnfitz -- don't lerp animation across model changes
	}
	//johnfitz
	else if (model && model->synctype == ST_FRAMETIME && ent->frame != prevframe)
		ent->syncbase = -cl.time;

	if ( forcelink )
	{	// didn't have an update last message
		VectorCopy (ent->msg_origins[0], ent->msg_origins[1]);
		VectorCopy (ent->msg_origins[0], ent->origin);
		VectorCopy (ent->msg_angles[0], ent->msg_angles[1]);
		VectorCopy (ent->msg_angles[0], ent->angles);
		ent->forcelink = true;
	}
}

/*
==================
CL_ParseBaseline
==================
*/
void CL_ParseBaseline (entity_t *ent, int version) //johnfitz -- added argument
{
	int	i;
	int bits; //johnfitz

	//johnfitz -- PROTOCOL_FITZQUAKE
	bits = (version == 2) ? MSG_ReadByte() : 0;
	ent->baseline.modelindex = MSG_ReadIndex ((bits & B_LARGEMODEL) ? 2 : 1, MAX_MODELS, "CL_ParseBaseline: model"); // QVR
	ent->baseline.frame = (bits & B_LARGEFRAME) ? MSG_ReadShort() : MSG_ReadByte();
	//johnfitz

	ent->baseline.colormap = MSG_ReadByte();
	ent->baseline.skin = MSG_ReadByte();
	for (i = 0; i < 3; i++)
	{
		ent->baseline.origin[i] = MSG_ReadCoord (cl.protocolflags);
		ent->baseline.angles[i] = MSG_ReadAngle (cl.protocolflags);
	}

	ent->baseline.alpha = (bits & B_ALPHA) ? MSG_ReadByte() : ENTALPHA_DEFAULT; //johnfitz -- PROTOCOL_FITZQUAKE
	ent->baseline.scale = (bits & B_SCALE) ? MSG_ReadByte() : ENTSCALE_DEFAULT;
}

#define CL_SetHudStat(stat) cl.statsf[stat] = cl.stats[stat]

/*
==================
CL_ParseClientdata

Server information pertaining to this client only
==================
*/
void CL_ParseClientdata (void)
{
	int		i, j;
	int		bits; //johnfitz

	bits = (unsigned short)MSG_ReadShort (); //johnfitz -- read bits here isntead of in CL_ParseServerMessage()

	//johnfitz -- PROTOCOL_FITZQUAKE
	if (bits & SU_EXTEND1)
		bits |= (MSG_ReadByte() << 16);
	if (bits & SU_EXTEND2)
		bits |= (MSG_ReadByte() << 24);
	//johnfitz

	if (bits & SU_VIEWHEIGHT)
		cl.viewheight = MSG_ReadChar ();
	else
		cl.viewheight = DEFAULT_VIEWHEIGHT;

	if (bits & SU_IDEALPITCH)
		cl.idealpitch = MSG_ReadChar ();
	else
		cl.idealpitch = 0;

	// preserve initial angles (mostly for savegames)
	if (cls.signon < SIGNONS)
		V_StopPitchDrift ();

	VectorCopy (cl.mvelocity[0], cl.mvelocity[1]);
	for (i = 0; i < 3; i++)
	{
		if (bits & (SU_PUNCH1<<i) )
			cl.punchangle[i] = MSG_ReadChar();
		else
			cl.punchangle[i] = 0;

		if (bits & (SU_VELOCITY1<<i) )
			cl.mvelocity[0][i] = MSG_ReadChar()*16;
		else
			cl.mvelocity[0][i] = 0;
	}

	//johnfitz -- update V_SeatView ()->punchangles // QVR: was v_punchangles (the seat's view)
	if (V_SeatView ()->punchangles[0][0] != cl.punchangle[0] || V_SeatView ()->punchangles[0][1] != cl.punchangle[1] || V_SeatView ()->punchangles[0][2] != cl.punchangle[2])
	{
		VectorCopy (V_SeatView ()->punchangles[0], V_SeatView ()->punchangles[1]); // QVR: the seat's view
		VectorCopy (cl.punchangle, V_SeatView ()->punchangles[0]);
		cl.punchtime = cl.time;
	}
	//johnfitz

// [always sent]	if (bits & SU_ITEMS)
		i = MSG_ReadLong ();

	if (cl.items != i)
	{	// set flash times
		Sbar_Changed ();
		for (j = 0; j < 32; j++)
			if ( (i & (1<<j)) && !(cl.items & (1<<j)))
				cl.item_gettime[j] = cl.time;
		cl.items = i;
		cl.stats[STAT_ITEMS] = i;
	}

	cl.onground = (bits & SU_ONGROUND) != 0;
	cl.inwater = (bits & SU_INWATER) != 0;

	if (bits & SU_WEAPONFRAME)
		cl.stats[STAT_WEAPONFRAME] = MSG_ReadByte ();
	else
		cl.stats[STAT_WEAPONFRAME] = 0;

	if (bits & SU_ARMOR)
		i = MSG_ReadByte ();
	else
		i = 0;
	if (cl.stats[STAT_ARMOR] != i)
	{
		cl.stats[STAT_ARMOR] = i;
		Sbar_Changed ();
	}

	if (bits & SU_WEAPON)
		i = MSG_ReadByte ();
	else
		i = 0;
	if (cl.stats[STAT_WEAPON] != i)
	{
		cl.stats[STAT_WEAPON] = i;
		Sbar_Changed ();
	}

	i = MSG_ReadShort ();
	if (cl.stats[STAT_HEALTH] != i)
	{
		cl.stats[STAT_HEALTH] = i;
		Sbar_Changed ();
	}

	i = MSG_ReadByte ();
	if (cl.stats[STAT_AMMO] != i)
	{
		cl.stats[STAT_AMMO] = i;
		Sbar_Changed ();
	}

	for (i = 0; i < 4; i++)
	{
		j = MSG_ReadByte ();
		if (cl.stats[STAT_SHELLS+i] != j)
		{
			cl.stats[STAT_SHELLS+i] = j;
			Sbar_Changed ();
		}
	}

	i = MSG_ReadByte ();

	if (standard_quake)
	{
		if (cl.stats[STAT_ACTIVEWEAPON] != i)
		{
			cl.stats[STAT_ACTIVEWEAPON] = i;
			Sbar_Changed ();
		}
	}
	else
	{
		if (cl.stats[STAT_ACTIVEWEAPON] != (1<<i))
		{
			cl.stats[STAT_ACTIVEWEAPON] = (1<<i);
			Sbar_Changed ();
		}
	}

	//johnfitz -- PROTOCOL_FITZQUAKE
	if (bits & SU_WEAPON2)
		cl.stats[STAT_WEAPON] |= (MSG_ReadByte() << 8);
	if (bits & SU_ARMOR2)
		cl.stats[STAT_ARMOR] |= (MSG_ReadByte() << 8);
	if (bits & SU_AMMO2)
		cl.stats[STAT_AMMO] |= (MSG_ReadByte() << 8);
	if (bits & SU_SHELLS2)
		cl.stats[STAT_SHELLS] |= (MSG_ReadByte() << 8);
	if (bits & SU_NAILS2)
		cl.stats[STAT_NAILS] |= (MSG_ReadByte() << 8);
	if (bits & SU_ROCKETS2)
		cl.stats[STAT_ROCKETS] |= (MSG_ReadByte() << 8);
	if (bits & SU_CELLS2)
		cl.stats[STAT_CELLS] |= (MSG_ReadByte() << 8);
	if (bits & SU_WEAPONFRAME2)
		cl.stats[STAT_WEAPONFRAME] |= (MSG_ReadByte() << 8);
	if (bits & SU_WEAPONALPHA)
		cl.viewent.alpha = MSG_ReadByte();
	else
		cl.viewent.alpha = ENTALPHA_DEFAULT;
	//johnfitz

	CL_SetHudStat (STAT_WEAPONFRAME);
	CL_SetHudStat (STAT_ARMOR);
	CL_SetHudStat (STAT_WEAPON);
	CL_SetHudStat (STAT_ACTIVEWEAPON);
	CL_SetHudStat (STAT_HEALTH);
	CL_SetHudStat (STAT_AMMO);
	CL_SetHudStat (STAT_SHELLS);
	CL_SetHudStat (STAT_NAILS);
	CL_SetHudStat (STAT_ROCKETS);
	CL_SetHudStat (STAT_CELLS);

	//johnfitz -- lerping
	//ericw -- this was done before the upper 8 bits of cl.stats[STAT_WEAPON] were filled in, breaking on large maps like zendar.bsp
	// QVR BEGIN: a damaged message (MP_PLAN B19)
	if (cl.stats[STAT_WEAPON] < 0 || cl.stats[STAT_WEAPON] >= MAX_MODELS) // QVR: a damaged message (MP_PLAN B19)
	{
		int bad = cl.stats[STAT_WEAPON];
		cl.stats[STAT_WEAPON] = 0;
		Host_Error ("CL_ParseClientdata: bad weapon model %d", bad);
	}
	// QVR END
	if (cl.viewent.model != cl.model_precache[cl.stats[STAT_WEAPON]])
	{
		cl.viewent.lerpflags |= LERP_RESETANIM; //don't lerp animation across model changes
	}
	//johnfitz
}

/*
=====================
CL_NewTranslation
=====================
*/
void CL_NewTranslation (int slot)
{
	int		i, j;
	int		top, bottom;
	byte	*dest, *source;

	if (slot < 0 || slot >= cl.maxclients) // QVR (MP_PLAN B18): was > and Sys_Error
		Host_Error ("CL_NewTranslation: slot %i >= cl.maxclients", slot);
	dest = cl.scores[slot].translations;
	source = vid.colormap;
	memcpy (dest, vid.colormap, sizeof(cl.scores[slot].translations));
	top = cl.scores[slot].colors & 0xf0;
	bottom = (cl.scores[slot].colors &15)<<4;
	R_TranslatePlayerSkin (slot);

	for (i = 0; i < VID_GRADES; i++, dest += 256, source+=256)
	{
		if (top < 128)	// the artists made some backwards ranges.  sigh.
			memcpy (dest + TOP_RANGE, source + top, 16);
		else
		{
			for (j = 0; j < 16; j++)
				dest[TOP_RANGE+j] = source[top+15-j];
		}

		if (bottom < 128)
			memcpy (dest + BOTTOM_RANGE, source + bottom, 16);
		else
		{
			for (j = 0; j < 16; j++)
				dest[BOTTOM_RANGE+j] = source[bottom+15-j];
		}
	}
}

/*
=====================
CL_ParseStatic
=====================
*/
void CL_ParseStatic (int version) //johnfitz -- added a parameter
{
	entity_t *ent;
	int		i;

	i = cl.num_statics;
	if (i >= MAX_STATIC_ENTITIES)
		Host_Error ("Too many static entities");

	ent = &cl_static_entities[i];
	cl.num_statics++;
	CL_ParseBaseline (ent, version); //johnfitz -- added second parameter

// copy it to the current state

	ent->model = cl.model_precache[ent->baseline.modelindex];
	ent->lerpflags |= LERP_RESETANIM; //johnfitz -- lerping
	ent->frame = ent->baseline.frame;

	ent->colormap = vid.colormap;
	ent->skinnum = ent->baseline.skin;
	ent->effects = ent->baseline.effects;
	ent->alpha = ent->baseline.alpha; //johnfitz -- alpha
	ent->scale = ent->baseline.scale;
	VectorCopy (ent->baseline.origin, ent->origin);
	VectorCopy (ent->baseline.angles, ent->angles);
	if (!CL_SeatHeadless ()) // QVR: (the world's leaves are shared: a headless seat links nothing into them)
		R_AddEfrags (ent);
}

/*
===================
CL_ParseStaticSound
===================
*/
void CL_ParseStaticSound (int version) //johnfitz -- added argument
{
	vec3_t		org;
	int			sound_num, vol, atten;
	int			i;

	for (i = 0; i < 3; i++)
		org[i] = MSG_ReadCoord (cl.protocolflags);

	//johnfitz -- PROTOCOL_FITZQUAKE
	sound_num = MSG_ReadIndex (version == 2 ? 2 : 1, MAX_SOUNDS, "CL_ParseStaticSound"); // QVR
	//johnfitz

	vol = MSG_ReadByte ();
	atten = MSG_ReadByte ();

	S_StaticSound (cl.sound_precache[sound_num], org, vol, atten);
}


#if 0	/* for debugging. from fteqw. */
static void CL_DumpPacket (void)
{
	int			i, pos;
	unsigned char	*packet = net_message.data;

	Con_Printf("CL_DumpPacket, BEGIN:\n");
	pos = 0;
	while (pos < net_message.cursize)
	{
		Con_Printf("%5i ", pos);
		for (i = 0; i < 16; i++)
		{
			if (pos >= net_message.cursize)
				Con_Printf(" X ");
			else	Con_Printf("%2x ", packet[pos]);
			pos++;
		}
		pos -= 16;
		for (i = 0; i < 16; i++)
		{
			if (pos >= net_message.cursize)
				Con_Printf("X");
			else if (packet[pos] == 0)
				Con_Printf(".");
			else	Con_Printf("%c", packet[pos]);
			pos++;
		}
		Con_Printf("\n");
	}

	Con_Printf("CL_DumpPacket, --- END ---\n");
}
#endif	/* CL_DumpPacket */

#define SHOWNET(x) if(cl_shownet.value==2)Con_Printf ("%3i:%s\n", msg_readcount-1, x);

//mods and servers might not send the \n instantly.
//some mods bug out and omit the \n entirely, this function helps prevent the damage from spreading too much.
//some servers or mods use //prefixed commands as extensions to avoid spam about unrecognised commands.
//proquake has its own extension coding thing.
static void CL_ParseStuffText(const char *msg)
{
	const char *str;
	// QVR BEGIN: a line too long to end in here dropped (the full buffer took none of the lines after it either)
	char *const pending = cl.stuffcmdbuf;
	const size_t room = sizeof(cl.stuffcmdbuf);
	if (q_strlcat(pending, msg, room) >= room && !strchr(pending, '\n'))
		pending[0] = 0;
	// QVR END
	for (; (str = strchr(cl.stuffcmdbuf, '\n')); memmove(cl.stuffcmdbuf, str, Q_strlen(str)+1))
	{
		qboolean handled = false;

		str++;//skip past the \n

		if (*cl.stuffcmdbuf == 0x01 && cl.protocol == PROTOCOL_NETQUAKE) //proquake message, just strip this and try again (doesn't necessarily have a trailing \n straight away)
		{
			for (str = cl.stuffcmdbuf+1; *str >= 0x01 && *str <= 0x1f; str++)
				;//FIXME: parse properly
			continue;
		}

		//handle special commands
		if (cl.stuffcmdbuf[0] == '/' && cl.stuffcmdbuf[1] == '/')
		{
			handled = Cmd_ExecuteString(cl.stuffcmdbuf+2, src_server);
			if (!handled)
				Con_DPrintf("Server sent unknown command %s\n", Cmd_Argv(0));
		}
		else
			handled = Cmd_ExecuteString(cl.stuffcmdbuf, src_server);

		//let the server exec general user commands (massive security hole)
		if (!handled && !VR_RemoteServerText(pending, str-pending)) // QVR: a server in another process, a demo: a short list only (vr/vr_servertext.cpp)
			Cbuf_AddTextLen(cl.stuffcmdbuf, str-cl.stuffcmdbuf);
	}
}

/*
=====================
CL_ParseServerMessage
=====================
*/
void CL_ParseServerMessage (void)
{
	int			cmd;
	int			i;
	const char		*str; //johnfitz
	int			lastcmd; //johnfitz
	int			staleEnd = 0; // QVR: (mpjitter) an overtaken datagram's events' end

//
// if recording demos, copy the message out
//
	if (cl_shownet.value == 1)
		Con_Printf ("%i ",net_message.cursize);
	else if (cl_shownet.value == 2)
		Con_Printf ("------------------\n");

//	cl.onground = false;	// unless the server says otherwise

//
// parse the message
//
	MSG_BeginReading ();
	// QVR BEGIN: (mpjitter) an overtaken datagram: only its span of one-shot events (sounds, temporary entities,
	// particles: the server's broadcast) is read; its state (time, player, entities) is older than what was read
	if (cl_stalemessage && (cls.signon < SIGNONS || !VR_StaleEventSpan (&staleEnd)))
		return;
	// QVR END

	lastcmd = 0;
	while (1)
	{
		if (msg_badread)
			Host_Error ("CL_ParseServerMessage: Bad server message");
		if (cl_stalemessage && msg_readcount >= staleEnd) // QVR: (mpjitter) its events read
			return;

		VR_NoteServerCommand (msg_readcount); // QVR: the byte counts by kind (vr_net_bytes)
		cmd = MSG_ReadByte ();

		if (cmd == -1)
		{
			SHOWNET("END OF MESSAGE");

			if (*cl.stuffcmdbuf && net_message.cursize < 512)
				CL_ParseStuffText("\n");	//there's a few mods that forget to write \ns, that then fuck up other things too. So make sure it gets flushed to the cbuf. the cursize check is to reduce backbuffer overflows that would give a false positive.

			CL_FinishDemoFrame ();
			return;		// end of message
		}

	// if the high bit of the command byte is set, it is a fast update
		if (cmd & U_SIGNAL) //johnfitz -- was 128, changed for clarity
		{
			SHOWNET("fast update");
			CL_ParseUpdate (cmd&127);
			continue;
		}

		if (cmd < (int)NUM_SVC_STRINGS) {
			SHOWNET(svc_strings[cmd]);
		}

	// other commands
		switch (cmd)
		{
		default:
			if (VR_ParseServerMessage (cmd)) // QVR
				break;
		//	CL_DumpPacket ();
			Host_Error ("Illegible server message %d (previous was %s)", cmd, svc_strings[lastcmd]); //johnfitz -- added svc_strings[lastcmd]
			break;

		case svc_nop:
		//	Con_Printf ("svc_nop\n");
			break;

		case svc_time:
			cl.mtime[1] = cl.mtime[0];
			cl.mtime[0] = MSG_ReadFloat ();
			// QVR BEGIN: a damaged message's time (NaN, negative, past ~115 days) ends the game, not the program: it made
			// the texture animations' and light styles' frame negative (R_TextureAnimation's Sys_Error, an
			// out-of-bounds light style read; mp_fuzz)
			if (!(cl.mtime[0] >= 0.0 && cl.mtime[0] < 1.0e7))
				Host_Error ("CL_ParseServerMessage: bad svc_time %g", cl.mtime[0]);
			// QVR END
			cl.fixangle = false;
			break;

		case svc_clientdata:
			CL_ParseClientdata (); //johnfitz -- removed bits parameter, we will read this inside CL_ParseClientdata()
			break;

		case svc_version:
			i = MSG_ReadLong ();
			//johnfitz -- support multiple protocols
			if (i != PROTOCOL_NETQUAKE && i != PROTOCOL_FITZQUAKE && i != PROTOCOL_RMQ)
				Host_Error ("Server returned version %i, not %i or %i or %i", i, PROTOCOL_NETQUAKE, PROTOCOL_FITZQUAKE, PROTOCOL_RMQ);
			cl.protocol = i;
			//johnfitz
			break;

		case svc_disconnect:
			// QVR BEGIN: splitscreen: a seat 1-3 is out of the game (it joins the next local one)
			if (CL_SeatIndex () > 0) // QVR: splitscreen: a seat 1-3 is out of the game (it joins the next local one)
			{
				CL_SeatDisconnect ();
				return;
			}
			// QVR END
			Host_EndGame ("Server disconnected\n");

		case svc_print:
			Con_ServerPrint (MSG_ReadString ()); // QVR: marked as the server's (the wrist gadget's hologram)
			break;

		case svc_centerprint:
			//johnfitz -- log centerprints to console
			str = MSG_ReadString ();
			SCR_CenterPrint (str);
			Con_LogCenterPrint (str);
			//johnfitz
			break;

		case svc_stufftext:
			CL_ParseStuffText (MSG_ReadString ());
			break;

		case svc_damage:
			V_ParseDamage ();
			break;

		case svc_serverinfo:
			CL_ParseServerInfo ();
			vid.recalc_refdef = true;	// leave intermission full screen
			break;

		case svc_setangle:
			{
			vec3_t viewBefore; // QVR: a flat-screen walk through a teleporter goes on from it (VR_FlatPortalAngle)
			VectorCopy (cl.viewangles, viewBefore);
			for (i=0 ; i<3 ; i++)
				cl.viewangles[i] = MSG_ReadAngle (cl.protocolflags);
			VR_FlatPortalAngle (viewBefore, cl.viewangles); // QVR
			}
			cl.fixangle = true;
			VR_OnSetAngle (cl.viewangles[YAW]); // QVR: turn the play space to face this way
			break;

		case svc_setview:
			// QVR (MP_PLAN B26): checked, was taken as sent: a corrupt or hostile number put the view entity outside
			// cl_entities, read by the next frame's view and hands (an access violation, mp_fuzz)
			cl.viewentity = MSG_ReadIndex (2, cl_max_edicts, "svc_setview");
			break;

		case svc_lightstyle:
			i = MSG_ReadIndex (1, MAX_LIGHTSTYLES, "svc_lightstyle"); // QVR
			CL_SetLightstyle (i, MSG_ReadString ());
			break;

		case svc_sound:
			CL_ParseStartSoundPacket();
			break;

		case svc_stopsound:
			i = (unsigned short) MSG_ReadShort(); // QVR: unsigned so entities 4096..8191 do not sign-extend
			if (!CL_SeatHeadless ()) // QVR: splitscreen (only seat 0 stops shared channels)
				S_StopSound(i>>3, i&7);
			break;

		case svc_updatename:
			Sbar_Changed ();
			i = MSG_ReadIndex (1, cl.maxclients, "svc_updatename"); // QVR
			q_strlcpy (cl.scores[i].name, MSG_ReadString(), MAX_SCOREBOARDNAME);
			break;

		case svc_updatefrags:
			Sbar_Changed ();
			i = MSG_ReadIndex (1, cl.maxclients, "svc_updatefrags"); // QVR
			cl.scores[i].frags = MSG_ReadShort ();
			break;

		case svc_updatecolors:
			Sbar_Changed ();
			i = MSG_ReadIndex (1, cl.maxclients, "svc_updatecolors"); // QVR
			cl.scores[i].colors = MSG_ReadByte ();
			CL_NewTranslation (i);
			break;

		case svc_particle:
			R_ParseParticleEffect ();
			break;

		case svc_spawnbaseline:
			i = MSG_ReadIndex (2, cl_max_edicts, "svc_spawnbaseline"); // QVR
			// must use CL_EntityNum() to force cl.num_entities up
			CL_ParseBaseline (CL_EntityNum(i), 1); // johnfitz -- added second parameter
			break;

		case svc_spawnstatic:
			CL_ParseStatic (1); //johnfitz -- added parameter
			break;

		case svc_temp_entity:
		// QVR BEGIN: splitscreen: a later seat's same event: its effects taken back
		{
			seatfxmark_t fxmark; // QVR: splitscreen: a later seat's same event: its effects taken back (CL_SeatFxEnd)
			CL_SeatFxBegin (&fxmark, msg_readcount);
			CL_ParseTEnt ();
			CL_SeatFxEnd (&fxmark);
			break;
		}
		// QVR END

		case svc_setpause:
			cl.paused = MSG_ReadByte ();
			if (CL_SeatHeadless ()) // QVR: (the music is seat 0's)
				break;
			if (cl.paused)
			{
				CDAudio_Pause ();
				BGM_PauseFor (BGM_PAUSE_GAME); // QVR: leave a manual music pause alone
			}
			else
			{
				CDAudio_Resume ();
				BGM_ResumeFor (BGM_PAUSE_GAME); // QVR
			}
			break;

		case svc_signonnum:
			i = MSG_ReadByte ();
			if (i <= cls.signon)
				Host_Error ("Received signon %i when at %i", i, cls.signon);
			cls.signon = i;
			//johnfitz -- if signonnum==2, signon packet has been fully parsed, so check for excessive static ents and efrags
			if (i == 2)
			{
				if (cl.num_statics > 128)
					Con_DWarning ("%i static entities exceeds standard limit of 128 (max = %d).\n", cl.num_statics, MAX_STATIC_ENTITIES);
				if (!CL_SeatHeadless ()) // QVR
					R_CheckEfrags ();
			}
			//johnfitz
			CL_SignonReply ();
			break;

		case svc_killedmonster:
			cl.stats[STAT_MONSTERS]++;
			cl.statsf[STAT_MONSTERS] = cl.stats[STAT_MONSTERS];
			break;

		case svc_foundsecret:
			cl.stats[STAT_SECRETS]++;
			cl.statsf[STAT_SECRETS] = cl.stats[STAT_SECRETS];
			break;

		case svc_updatestat:
			i = MSG_ReadIndex (1, MAX_CL_STATS, "svc_updatestat"); // QVR
			cl.stats[i] = MSG_ReadLong ();
			cl.statsf[i] = cl.stats[i];
			// QVR BEGIN: view.c indexes the models by it (MP_PLAN B19)
			if (i == STAT_WEAPON && (cl.stats[i] < 0 || cl.stats[i] >= MAX_MODELS)) // QVR: view.c indexes the models by it (MP_PLAN B19)
			{
				int bad = cl.stats[i];
				cl.stats[i] = 0;
				Host_Error ("svc_updatestat: bad weapon model %d", bad);
			}
			// QVR END
			break;

		case svc_spawnstaticsound:
			CL_ParseStaticSound (1); //johnfitz -- added parameter
			break;

		case svc_cdtrack:
			cl.cdtrack = MSG_ReadByte ();
			cl.looptrack = MSG_ReadByte ();
			Con_DPrintf ("svc_cdtrack: track %d (at %.1f)\n", cl.cdtrack, cl.time); // QVR (the tests)
			if (CL_SeatHeadless ()) // QVR: (the music is seat 0's)
				break;
			if ( (cls.demoplayback || cls.demorecording) && (cls.forcetrack != -1) )
				BGM_PlayCDtrack ((byte)cls.forcetrack, true);
			else
				BGM_PlayCDtrack ((byte)cl.cdtrack, true);
			break;

		case svc_intermission:
			cl.intermission = 1;
			cl.completed_time = cl.time;
			vid.recalc_refdef = true;	// go to full screen
			V_RestoreAngles ();
			break;

		case svc_finale:
			cl.intermission = 2;
			cl.completed_time = cl.time;
			vid.recalc_refdef = true;	// go to full screen
			//johnfitz -- log centerprints to console
			str = MSG_ReadString ();
			SCR_CenterPrint (str);
			Con_LogCenterPrint (str);
			//johnfitz
			V_RestoreAngles ();
			break;

		case svc_cutscene:
			cl.intermission = 3;
			cl.completed_time = cl.time;
			vid.recalc_refdef = true;	// go to full screen
			//johnfitz -- log centerprints to console
			str = MSG_ReadString ();
			SCR_CenterPrint (str);
			Con_LogCenterPrint (str);
			//johnfitz
			V_RestoreAngles ();
			break;

		case svc_sellscreen:
			Cmd_ExecuteString ("help", src_command);
			break;

		//johnfitz -- new svc types
		case svc_skybox:
			str = MSG_ReadString (); // QVR: (a headless seat reads it, loads nothing: the sky is seat 0's)
			if (!CL_SeatHeadless ())
				Sky_LoadSkyBox (str);
			break;

		case svc_bf:
			Cmd_ExecuteString ("bf", src_command);
			break;

		case svc_fog:
			Fog_ParseServerMessage ();
			break;

		case svc_spawnbaseline2: //PROTOCOL_FITZQUAKE
			i = MSG_ReadIndex (2, cl_max_edicts, "svc_spawnbaseline2"); // QVR
			// must use CL_EntityNum() to force cl.num_entities up
			CL_ParseBaseline (CL_EntityNum(i), 2);
			break;

		case svc_spawnstatic2: //PROTOCOL_FITZQUAKE
			CL_ParseStatic (2);
			break;

		case svc_spawnstaticsound2: //PROTOCOL_FITZQUAKE
			CL_ParseStaticSound (2);
			break;
		//johnfitz

		//used by the 2021 rerelease
		case svc_achievement:
			str = MSG_ReadString();
			if (cls.demoplayback)
				Con_DPrintf ("Ignoring svc_achievement (%s)\n", str);
			else
				VR_AchievementAwarded (str); // QVR: listed (vr_achievements), and sent to Steam when it may be
			break;
		case svc_localsound:
			CL_ParseLocalSound();
			break;
		}

		lastcmd = cmd; //johnfitz
	}
}

