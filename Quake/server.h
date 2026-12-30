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

#ifndef QUAKE_SERVER_H
#define QUAKE_SERVER_H

#if (defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU))
#error "server.h is unavailable on this side of the engine"
#endif

// QVR BEGIN: includes and C linkage (the quakedef.h split; C++ includers)
#include "q_defs.h"
#include "q_items.h"
#include "progs.h"

#ifdef __cplusplus
extern "C" {
#endif
// QVR END

// server.h

typedef struct
{
	int			maxclients;
	int			maxclientslimit;
	struct client_s	*clients;		// [maxclients]
	int			serverflags;		// episode completion information
	qboolean	changelevel_issued;	// cleared when at SV_SpawnServer
	unsigned int	vr_lives;		// QVR: the entities there have been, in every map and game (ED_NewLife)
} server_static_t;

//=============================================================================

#define MAX_SIGNON_BUFFERS 256

typedef enum {ss_loading, ss_active} server_state_t;

typedef struct
{
	qboolean	active;				// false if only a net client

	qboolean	paused;
	qboolean	stands;				// QVR: the last frame did not run the world (paused, single player's menu or console)
	qboolean	loadgame;			// handle connections specially
	qboolean	nomonsters;			// server started with 'nomonsters' cvar active

	int			lastcheck;			// used by PF_checkclient
	double		lastchecktime;

	qcvm_t		qcvm;				// Spike: entire qcvm state

	char		name[64];			// map name
	char		modelname[64];		// maps/<name>.bsp, for model_precache[0]
	struct qmodel_s	*worldmodel;
	struct sv_leafnode_s *leafnodes; // QVR: compact splits for SV_FindTouchedLeafs, rebuilt with the world
	const char	*model_precache[MAX_MODELS];	// NULL terminated
	struct qmodel_s	*models[MAX_MODELS];
	const char	*sound_precache[MAX_SOUNDS];	// NULL terminated
	// QVR BEGIN: cleared with the precache, even if the next map reuses the same world model.
	unsigned short	sound_index[2 * MAX_SOUNDS];	// indices into sound_precache, zero for an empty slot
	int		sounds_indexed;
	// QVR END
	const char	*lightstyles[MAX_LIGHTSTYLES];
	server_state_t	state;			// some actions are only valid during load

	sizebuf_t	datagram;
	byte		datagram_buf[MAX_DATAGRAM];

	sizebuf_t	reliable_datagram;	// copied to all clients at end of frame
	byte		reliable_datagram_buf[MAX_DATAGRAM];

	sizebuf_t	*signon;
	int			num_signon_buffers;
	sizebuf_t	*signon_buffers[MAX_SIGNON_BUFFERS];

	unsigned	protocol; //johnfitz
	unsigned	protocolflags;

	struct svcustomstat_s
	{
		int idx;
		int type;
		int fld;
		eval_t *ptr;
	} customstats[MAX_CL_STATS*2];	//strings or numeric...
	size_t		numcustomstats;

	char		lastsave[MAX_OSPATH];
	qboolean	autoloading;

	struct
	{
		float	secret_boost;
		float	teleport_boost;
		float	prev_health;
		int		prev_secrets;
		double	time;					// last autosave time
		double	hurt_time;				// last time the player was hurt
		double	shoot_time;				// last time the player attacked
		double	cheat;					// time spent with cheats active since last autosave
		qboolean	level_started;		// QVR: the level's start autosaved, or not to be (a loaded game: vr_autosave_level_start)
		double	wait_since;				// QVR: an autosave due waiting since (unsafe: Host_AutosaveWait), 0 none
		const char	*wait_reason;		// QVR: why, as last logged
	}			autosave;

	struct
	{
		qboolean	active;
		int			numwarnings;

		const char	*changelevel;
		int			trigger_changelevel;
		int			valid_changelevel;
		int			intermission;
		int			skill_triggers;
		int			coop_spawns;
		int			dm_spawns;
		int			skill_ents[3];
	}			mapchecks;				// additional map checks (for level designers)
} server_t;


#define	NUM_PING_TIMES		16

enum sendsignon_e
{
	PRESPAWN_DONE,
	PRESPAWN_FLUSH=1,
	PRESPAWN_SIGNONBUFS,
	PRESPAWN_SIGNONMSG,
};

typedef struct client_s
{
	qboolean		active;				// false = client is free
	qboolean		spawned;			// false = don't send datagrams
	char			heldcmds[512];		// QVR: god, notarget, noclip, fly, give, setpos sent before spawning (a script's
										// "map x; god"): run once spawned, as the spawn's edict reset would undo them (host_cmd.c)
	qboolean		dropasap;			// has been told to go to another level
	enum sendsignon_e	sendsignon;			// only valid before spawned
	int				signonidx;
	// QVR BEGIN: the models' names the server info had no room for, sent after it (VR_SendModelNames)
	const char		**modelnames;		// the next one, in sv.model_precache; NULL: none, or all sent
	int				modelnamesat;		// its index
	// QVR END
	qboolean		serverinfo_unsent;	// QVR: this level's svc_serverinfo is still in .message: a prespawn, spawn or
										// begin read now was the client's reply to the level before (SV_SignonReplyStale)

	double			last_message;		// reliable messages must be sent
										// periodically

	struct qsocket_s *netconnection;	// communications handle

	usercmd_t		cmd;				// movement
	vec3_t			wishdir;			// intended motion calced from cmd

	sizebuf_t		message;			// can be added to at any time,
										// copied and clear once per frame
	byte			msgbuf[MAX_MSGLEN];
	edict_t			*edict;				// EDICT_NUM(clientnum+1)
	char			name[32];			// for printing to other people
	int				colors;

	float			ping_times[NUM_PING_TIMES];
	int				num_pings;			// ping_times[num_pings%NUM_PING_TIMES]

// spawn parms are carried from level to level
	float			spawn_parms[NUM_SPAWN_PARMS];

// client known data for deltas
	int				old_frags;

	int				oldstats_i[MAX_CL_STATS];		//previous values of stats. if these differ from the current values, reflag resendstats.
	float			oldstats_f[MAX_CL_STATS];		//previous values of stats. if these differ from the current values, reflag resendstats.
	char			*oldstats_s[MAX_CL_STATS];
} client_t;


//=============================================================================

// edict->movetype values
typedef enum
{
	MOVETYPE_NONE				= 0,	// never moves
	MOVETYPE_ANGLENOCLIP		= 1,
	MOVETYPE_ANGLECLIP			= 2,
	MOVETYPE_WALK				= 3,	// gravity
	MOVETYPE_STEP				= 4,	// gravity, special edge handling
	MOVETYPE_FLY				= 5,
	MOVETYPE_TOSS				= 6,	// gravity
	MOVETYPE_PUSH				= 7,	// no clip to world, push and crush
	MOVETYPE_NOCLIP				= 8,
	MOVETYPE_FLYMISSILE			= 9,	// extra size to monsters
	MOVETYPE_BOUNCE				= 10,
	MOVETYPE_GIB				= 11,	// 2021 rerelease gibs
} emovetype_t;

// edict->solid values
typedef enum
{
	SOLID_NOT					= 0,	// no interaction with other objects
	SOLID_TRIGGER				= 1,	// touch on edge, but not blocking
	SOLID_BBOX					= 2,	// touch on edge, block
	SOLID_SLIDEBOX				= 3,	// touch on edge, but not an onground
	SOLID_BSP					= 4,	// bsp clip, touch on edge, block
} esolid_t;

// edict->deadflag values
typedef enum
{
	DEAD_NO						= 0,
	DEAD_DYING					= 1,
	DEAD_DEAD					= 2,
	DEAD_RESPAWNABLE			= 3,
} edeadflag_t;

// edict->takedamage
typedef enum
{
	DAMAGE_NO					= 0,
	DAMAGE_YES					= 1,
	DAMAGE_AIM					= 2,
} etakedamage_t;

#include "q_edict_flags.h" // QVR: edict flags shared with client movement prediction

#include "q_entity_effects.h" // QVR: entity effects shared by the wire format and rendering

// spawnflags
typedef enum
{
	SPAWNFLAG_NOT_EASY			= 256,
	SPAWNFLAG_NOT_MEDIUM		= 512,
	SPAWNFLAG_NOT_HARD			= 1024,
	SPAWNFLAG_NOT_DEATHMATCH	= 2048,
} spawnflags_t;

//============================================================================

// QVR BEGIN: shared game setup declarations
#include "vr/vr_game_settings.h"
// QVR END
extern	cvar_t	sv_perf_off; // QVR (questopt5): the server's speed-ups off by bit, for A/B (world.c)

extern	server_static_t	svs;				// persistant server info
extern	server_t		sv;					// local server

extern	client_t	*host_client;

extern	edict_t		*sv_player;

//===========================================================

void SV_Init (void);
void SV_CheckAutosave (void); // QVR: server tick, after sending snapshots
qboolean SV_IsLocalClient (const client_t *client); // QVR: the listen host's own client (the loopback's server side: NET_QSocketIsLocal)

void SV_StartParticle (vec3_t org, vec3_t dir, int color, int count);
void SV_StartSound (edict_t *entity, int channel, const char *sample, int volume,
    float attenuation);
// QVR BEGIN: pitched sounds and the start-sound message on its own
void SV_StartSoundPitch (edict_t *entity, int channel, const char *sample, int volume,
    float attenuation, float pitch); // at a playback rate (protocol.h SND_PITCH)
qboolean SV_WriteSound (sizebuf_t *buf, int ent, int channel, int sound_num, int volume, float attenuation,
    const vec3_t origin, float pitch); // the start-sound message (SV_StartSound's; the physics sounds')
// QVR END
void SV_LocalSound (client_t *client, const char *sample); // for 2021 rerelease
qboolean SV_VisibleToClient (edict_t *client, edict_t *test, struct qmodel_s *worldmodel); // QVR: declared for vr_server.cpp

void SV_DropClient (qboolean crash);

void SV_SendClientMessages (void);
void SV_ClearDatagram (void);
void SV_ReserveSignonSpace (int numbytes);

int SV_ModelIndex (const char *name);

void SV_SetIdealPitch (edict_t *ent); // QVR: (the player it is about, was sv_player)

void SV_AddUpdates (void);

void SV_ClientThink (void);
void SV_AddClientToServer (struct qsocket_s	*ret);

void SV_ClientPrintf (const char *fmt, ...) FUNC_PRINTF(1,2);
void SV_RunClientCommand (client_t *sender, const char *text); // QVR: explicit client command origin
void SV_BroadcastPrintf (const char *fmt, ...) FUNC_PRINTF(1,2);

void SV_Physics (void);

qboolean SV_CheckBottom (edict_t *ent);
qboolean SV_movestep (edict_t *ent, vec3_t move, qboolean relink);

void SV_WriteClientdataToMessage (edict_t *ent, sizebuf_t *msg);

void SV_MoveToGoal (void);

void SV_CheckForNewClients (void);
void SV_RunClients (void);
void SV_SaveSpawnparms (void);
void SV_SendServerinfo (client_t *client); // QVR: declared for host_cmd.c's held commands and vr_server.cpp
void SV_SpawnServer (const char *server, int savedCampaign); // QVR: -1 outside a campaign save

#ifdef __cplusplus // QVR: closes the C linkage above
}
#endif
#endif	/* QUAKE_SERVER_H */
