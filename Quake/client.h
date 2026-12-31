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

#ifndef _CLIENT_H_
#define _CLIENT_H_

#if (defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU))
#error "client.h is unavailable on this side of the engine"
#endif

// QVR BEGIN: includes (the includes rounds: quakedef.h split) and C linkage for the C++ callers
#include "q_defs.h"
#include "q_filefwd.h" // QVR (includes-8): FILE without <stdio.h>
#include "cfgtext.h" // QVR (leftovers1203): the config's text in memory
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "protocol.h"
#include "vid.h"
#include "render.h"
#include "q_sound.h"
#include "client_seat.h"

#ifdef __cplusplus
extern "C" {
#endif
// QVR END

// client.h

typedef struct
{
	int		length;
	char	map[MAX_STYLESTRING];
	char	average; //johnfitz
	char	peak; //johnfitz
} lightstyle_t;

typedef struct
{
	char	name[MAX_SCOREBOARDNAME];
	float	entertime;
	int		frags;
	int		colors;			// two 4 bit fields
	byte	translations[VID_GRADES*256];
} scoreboard_t;

// QVR: was cshift_t and cshift_empty here (client_seat.h: a seat's)

#define	CSHIFT_CONTENTS	0
#define	CSHIFT_DAMAGE	1
#define	CSHIFT_BONUS	2
#define	CSHIFT_POWERUP	3
#define	NUM_CSHIFTS		4

#define	NAME_LENGTH	64


//
// client_state_t should hold all pieces of the client state
//

#define	SIGNONS		4			// signon messages to receive before connected

#define	MAX_DLIGHTS		64 //johnfitz -- was 32
typedef struct
{
	vec3_t	origin;
	float	radius;
	float	spawn;				// stop lighting before this time
	float	die;				// stop lighting after this time
	float	decay;				// drop this each second
	float	minlight;			// don't add when contributing less
	int		key;
	vec3_t	color;				//johnfitz -- lit support via lordhavoc
	// QVR BEGIN: store lighting parameters with their owning seat
	// Renderer metadata lives and resets with this seat's light (CL_AllocDlight).
	struct {
		vec3_t dir;
		float cosInner, cosOuter;
	} spot;
	float ambient, fade;
	qboolean tuned, rig, noShadow, cutoutsOnly;
	// QVR END
} dlight_t;


#define	MAX_BEAMS	32 //johnfitz -- was 24
typedef struct
{
	int		entity;
	struct qmodel_s	*model;
	float	starttime;
	float	endtime;
	vec3_t	start, end;
} beam_t;

#define	MAX_MAPSTRING	2048
#define	MAX_DEMOS		8
#define	MAX_DEMONAME	16

typedef enum {
ca_dedicated, 		// a dedicated server with no ability to start a client
ca_disconnected, 	// full screen console with no connection
ca_connected		// valid netcon, talking to a server
} cactive_t;

//
// the client_static_t structure is persistant through an arbitrary number
// of server connections
//
typedef struct
{
	cactive_t	state;

// personalization data sent to server
	char		spawnparms[MAX_MAPSTRING];	// to restart a level

// demo loop control
	qboolean	demoloop;
	int			demonum;		// -1 = don't play demos
	char		demos[MAX_DEMOS][MAX_DEMONAME];	// when not playing

// demo recording info must be here, because record is started before
// entering a map (and clearing client_state_t)
	qboolean	demorecording;
	qboolean	demoplayback;

// did the user pause demo playback? (separate from cl.paused because we don't
// want a svc_setpause inside the demo to actually pause demo playback).
	qboolean	demopaused;

// demo playback speed (<0 = rewinding; 0 = paused; >0 = forward)
	float		demospeed;

// base demo speed; different from demospeed when fast-forwarding/rewinding or when playback is paused
// (we want to be able to set playback speed to 1/2x, pause, and then resume playback at 1/2x not 1x)
	float		basedemospeed;

	qboolean	timedemo;
	int		forcetrack;		// -1 = use normal cd track
	char		demofilename[MAX_OSPATH];
	FILE		*demofile;
	qfileofs_t	demofilestart;	// for demos in pak files
	qfileofs_t	demofilesize;
	int		td_lastframe;		// to meter out one message a frame
	int		td_startframe;		// host_framecount at start
	float		td_starttime;		// realtime at second frame of timedemo

// connection information
	int		signon;			// 0 to SIGNONS
	struct qsocket_s	*netcon;
	sizebuf_t	message;		// writing buffer to send to server

} client_static_t;

// QVR: was extern client_static_t cls; (the current seat's: #define below, with cl's)

//
// the client_state_t structure is wiped completely at every
// server signon
//
typedef struct client_state_s // QVR: explicit recipient for per-seat message parsers
{
	int			movemessages;	// since connecting to this server
								// throw out the first couple, so the player
								// doesn't accidentally do something the
								// first frame
	usercmd_t	cmd;			// last command sent to the server
	usercmd_t	pendingcmd;		// accumulated state from mice+joysticks.

// information for local display
	int			stats[MAX_CL_STATS];	// health, etc
	float		statsf[MAX_CL_STATS];
	char		*statss[MAX_CL_STATS];
	int			items;			// inventory bit flags
	float	item_gettime[32];	// cl.time of aquiring item, for blinking
	float		faceanimtime;	// use anim frame if cl.time < this

	cshift_t	cshifts[NUM_CSHIFTS];	// color shifts for damage, powerups
	cshift_t	prev_cshifts[NUM_CSHIFTS];	// and content types

// the client maintains its own idea of view angles, which are
// sent to the server each frame.  The server sets punchangle when
// the view is temporarliy offset, and an angle reset commands at the start
// of each level and after teleporting.
	vec3_t		mviewangles[2];	// during demo playback viewangles is lerped
								// between these
	vec3_t		viewangles;

	vec3_t		mvelocity[2];	// update by server, used for lean+bob
								// (0 is newest)
	vec3_t		velocity;		// lerped between mvelocity[0] and [1]

	vec3_t		punchangle;		// temporary offset
	double		punchtime;

// pitch drifting vars
	float		idealpitch;
	float		pitchvel;
	qboolean	nodrift;
	float		driftmove;
	double		laststop;
	double		lastcenterstart;	// last time centerview was called

	float		wheel_pitch;	// for looking up/down using the mouse wheel

	float		viewheight;
	float		crouch;			// local amount for smoothing stepups

	qboolean	paused;			// send over by server
	qboolean	onground;
	qboolean	inwater;
	qboolean	fixangle;		// freeze view angle until next server frame

	int			intermission;	// don't change view angle, full screen, etc
	int			completed_time;	// latched at intermission start

	double		mtime[2];		// the timestamp of last two messages
	double		time;			// clients view of time, should be between
								// servertime and oldservertime to generate
								// a lerp point for other data
	double		oldtime;		// previous cl.time, time-oldtime is used
								// to decay light values and smooth step ups


	float		last_received_message;	// (realtime) for net trouble icon
	float		spawntime;		// time when signon 4 was received

//
// information that is static for the entire time connected to a server
//
	struct qmodel_s		*model_precache[MAX_MODELS];
	struct sfx_s		*sound_precache[MAX_SOUNDS];

	char		mapname[128];
	char		levelname[128];	// for display on solo scoreboard //johnfitz -- was 40.
	int			viewentity;		// cl_entitites[cl.viewentity] = player
	int			maxclients;
	int			gametype;

// refresh related state
	struct qmodel_s	*worldmodel;	// cl_entitites[0].model
	int			num_efrags;
	int			num_entities;	// held in cl_entities array
	int			num_statics;	// held in cl_staticentities array
	entity_t	viewent;			// the gun model

	int			cdtrack, looptrack;	// cd audio

// frag scoreboard
	scoreboard_t	*scores;		// [cl.maxclients]

	unsigned	protocol; //johnfitz
	unsigned	protocolflags;

	qboolean	sendprespawn;

	char		stuffcmdbuf[1024];	//comment-extensions are a thing with certain servers, make sure we can handle them properly without further hacks/breakages. there's also some server->client only console commands that we might as well try to handle a bit better, like reconnect

	// QVR: no unused client VM per seat

	float		zoom;
	float		zoomdir;

	qboolean	forceunderwater;	// force underwater warping/sound distortion even when camera is not submerged (e.g. alk1.2 liquidbrush)

	// QVR BEGIN: the other players' places as the server last sent them (QVR_SVC_PLAYERPOS: vr/vr_coopmarkers.cpp), for the
	// player markers of players out of this client's sight; qvr_playerpos_time: cl.mtime[0] when read (0: none)
	vec3_t		qvr_playerpos[MAX_SCOREBOARD];
	double		qvr_playerpos_time[MAX_SCOREBOARD];
	int			qvr_playerhue[MAX_SCOREBOARD];	// splitmenu2: each player's Player Effects Hue byte in QVR_SVC_PLAYERCOLOURS, + 1 (0: none; vr_playercolour.hpp)
	int			qvr_playersat[MAX_SCOREBOARD];	// fxhsl: ... and his Player Effects Saturation and Lightness bytes, + 1 (0: none,
	int			qvr_playerlight[MAX_SCOREBOARD];	// his defaults: an older server's QVR_SVC_PLAYERPOS; vr_playercolour.hpp)
	int			qvr_playerflags[MAX_SCOREBOARD];	// clothhue: his colour's flags (QVR_SVC_PLAYERCOLOURS), + 1 (0: none: an older server's, drawn as before)
	int			qvr_teammode;	// clothhue: 1 the server's game is a team game (deathmatch with teamplay): colours by team (vr_playercolour.hpp)
	int			qvr_playerscheme[MAX_SCOREBOARD];	// nameicons: each player's control scheme in QVR_SVC_PLAYERCOLOURS (0: none; vr_playerscheme.hpp)
	int			qvr_playerpos_count;	// the messages read (vr_coop_markers_report)
	qboolean	qvr_aimthrough;	// throughgate: the server follows a teleport's aim through teleporters itself (vr_teleport_aim.hpp serverWriteAll; an older one never says so)
	// QVR END
} client_state_t;


//
// cvars
//
extern	cvar_t	cl_name;
extern	cvar_t	cl_color;

extern	cvar_t	cl_upspeed;
extern	cvar_t	cl_forwardspeed;
extern	cvar_t	cl_backspeed;
extern	cvar_t	cl_sidespeed;

extern	cvar_t	cl_movespeedkey;

extern	cvar_t	cl_yawspeed;
extern	cvar_t	cl_pitchspeed;

extern	cvar_t	cl_anglespeedkey;

extern	cvar_t	cl_alwaysrun; // QuakeSpasm

extern	cvar_t	cl_autofire;

extern	cvar_t	cl_shownet;
extern	cvar_t	cl_nolerp;

extern	cvar_t	cfg_unbindall;

extern	cvar_t	cl_pitchdriftspeed;
extern	cvar_t	freelook;
extern	cvar_t	lookspring;
extern	cvar_t	lookstrafe;
extern	cvar_t	sensitivity;

extern	cvar_t	m_pitch;
extern	cvar_t	m_yaw;
extern	cvar_t	m_forward;
extern	cvar_t	m_side;

extern	cvar_t	cl_startdemos;
extern	cvar_t	cl_confirmquit;


#define	MAX_TEMP_ENTITIES	256		//johnfitz -- was 64
#define	MAX_STATIC_ENTITIES	4096	//ericw -- was 512	//johnfitz -- was 128
#define	MAX_VISEDICTS		16384	// larger, now we support BSP2

// QVR BEGIN: (splitscreen phase 5, docs/vr-port/SPLITSCREEN.md): a seat's client, its connection and its client state
// QVR (splitscreen phase 5, docs/vr-port/SPLITSCREEN.md): a seat's client, its connection and its client world: Ironwail's
// cls, cl and the entity tables (once cl_main.c's, cl_tent.c's and cl_parse.c's globals), one a seat (vr_seat.hpp's
// Seat::net). The names below are the current seat's (cl_seat: seat::Scope and CL_SeatSet move it), so the code's
// thousands of `cl.` and `cls.` read as before. With one seat cl_seat is seat 0's, always. Because `cl` and `cls` are
// macros, nothing else may be named so (a local or a member named so fails to compile: rename it).
// The entities worth a look for the effects that look at every one each frame, by what their model is: their numbers,
// ascending (vr/iw/cl_entlists.c). CL_EntLists () makes them again when an entity update came since.
typedef enum
{
	ENTLIST_MODEL,	// any model
	ENTLIST_BRUSH,	// a brush model (doors, lifts, carved pieces, .bsp items)
	ENTLIST_FIRE,	// a flame, a candle, a lantern, a brazier, a wall torch
	ENTLIST_TANK,	// a flamethrower's fuel tank
	ENTLIST_COUNT
} clentlist_t;
typedef struct
{
	int				*nums[ENTLIST_COUNT];	// (each with room for every entity: with the entity table, on the hunk)
	int				count[ENTLIST_COUNT];
	int				num_entities;			// what they were made from: cl.num_entities,
	unsigned int	updates;				// and the seat's entityupdates
} clentlists_t;

typedef struct clientseat_s
{
	client_static_t	cstatic;	// cls
	client_state_t	cstate;		// cl
	entity_t		static_entities[MAX_STATIC_ENTITIES];
	lightstyle_t	lightstyle[MAX_LIGHTSTYLES];
	dlight_t		dlights[MAX_DLIGHTS];
	entity_t		temp_entities[MAX_TEMP_ENTITIES];
	int				num_temp_entities;
	// Draw-only models are never world visedicts (fire, fly attractors, etc.).
	entity_t		previews[MAX_TEMP_ENTITIES];
	int				numpreviews;
	beam_t			beams[MAX_BEAMS];
	entity_t		*visedicts[MAX_VISEDICTS];
	int				numvisedicts;
	unsigned int	entityupdates;	// CL_ParseUpdate calls so far (worldtrace::world's brush entity list, entlists)
	clentlists_t	entlists;
	entity_t		*entities;		//johnfitz -- was a static array, now on hunk
	int				max_edicts;		//johnfitz -- only changes when new map loads
	qboolean		warn_nehahra;	// cl_parse.c's warning, once a connection
	qboolean		ready;			// seats 1-3: made ready on first use (CL_SeatNetReady)
	byte			messagebuf[4096];	// seats 1-3's cls.message (seat 0's is CL_Init's, on the hunk as before)
	// the seat's loopback pair (net_loop.c; phase 6): its client side (cls.netcon once connected), the server's side,
	// and a connect waiting for the server to take it
	struct qsocket_s	*loopclient;
	struct qsocket_s	*loopserver;
	qboolean		loopconnect;
	int				clockrun;		// which run of cl.time this is: a new number each time it starts again (vr_clientstamp.hpp)
} clientseat_t;

extern	clientseat_t	*cl_seat;	// the current seat's (vr_seat.cpp)
clientseat_t *CL_SeatNetOf (int seat);	// seat 0..3's, made ready (vr_seat.cpp)
void CL_ClockRestarted (void);	// the current seat's cl.time starts again (vr_seat.cpp)
void CL_SeatNetReady (clientseat_t *net);	// a fresh seat's: disconnected, its message buffer (cl_main.c)

#define	cls					(cl_seat->cstatic)
#define	cl					(cl_seat->cstate)
#define	cl_static_entities	(cl_seat->static_entities)
#define	cl_lightstyle		(cl_seat->lightstyle)
#define	cl_dlights			(cl_seat->dlights)
#define	cl_temp_entities	(cl_seat->temp_entities)
#define	cl_previews			(cl_seat->previews)
#define	cl_numpreviews		(cl_seat->numpreviews)
#define	num_temp_entities	(cl_seat->num_temp_entities)
#define	cl_beams			(cl_seat->beams)
#define	cl_visedicts		(cl_seat->visedicts)
#define	cl_numvisedicts		(cl_seat->numvisedicts)
#define	cl_entityupdates	(cl_seat->entityupdates)
#define	cl_entities			(cl_seat->entities)
#define	cl_max_edicts		(cl_seat->max_edicts)
#define	cl_entlists			(cl_seat->entlists)
#define	CL_EntLists()		CL_EntListsOf (cl_seat)

const clentlists_t *CL_EntListsOf (const clientseat_t *net); // made again first if they may have changed
// QVR END

//=============================================================================

//
// cl_main
//
dlight_t *CL_AllocDlight (int key);
void	CL_DecayLights (void);
void	CL_SetLightstyle (int i, const char *str);

void CL_Init (void);

void CL_EstablishConnection (const char *host);

void CL_ForwardCommand (void); // QVR: local console to the current connection
void CL_Disconnect (void);
void CL_Disconnect_f (void);
void CL_NextDemo (void);

//
// cl_input
//
// QVR BEGIN: splitscreen: the seats' input, view, HUD, joins and menus (was kbutton_t, in_mlook...: client_seat.h)
seatinput_t *CL_SeatInput (void);			// the current seat's (vr_seat.cpp)
seatinput_t *CL_SeatInputOf (int seat);	// seat 0..3's (seat 0's: the config's +mlook line)

seatview_t *V_SeatView (void);				// the current seat's (vr_seat.cpp)
seatview_t *V_SeatViewOf (int seat);
seathud_t *SCR_SeatHud (void);				// the current seat's
seathud_t *SCR_SeatHudOf (int seat);

int CL_SeatIndex (void);					// the current seat (0 outside a seat loop)
int CL_SeatSet (int seat);					// makes a seat current, returns the one that was (C's seat::Scope: set it back)
int CL_SeatCount (void);					// the seats there are (seat::maxSeats)
int CL_SeatsInPlay (void);					// the seats playing (seat::inPlay; seat 0 always)
// Phase 6 (docs/vr-port/SPLITSCREEN.md): seats 1-3 join the local game and leave it (vr/vr_seatplay.cpp), each over its
// own loopback connection (net_loop.c) into a server slot of its own; the host frame runs each playing seat's client
// frame with that seat current (host.c). Until phase 7's per-seat render they run headless: no view, sound, music,
// particles or links into the shared world (CL_SeatHeadless).
int CL_SeatPlays (int seat);				// seat 0..3 in play
int CL_SeatPad (int seat);					// the pad that joined seat 1..3 (-1: none)
int CL_SeatDesk (void);					// mixedseats: the seat the desktop's keyboard, mouse and spare pads drive (the desk seat beside
										// a headset; 0 otherwise: seat 1, the keyboard player, as ever)
qboolean CL_SeatHeadless (void);			// the current seat is one of seats 1-3: no sound, music, particles or links into
											// the shared world (seat 0's world has them; phases 7-8 for the rest)
qboolean CL_SeatDrawn (void);				// the current seat's view is drawn (seat 0, or any seat in a tile: phase 7):
											// its entities relinked each frame
// Phase 7 part 3: the drawn seats' listeners for the sounds (snd_dma.c; seatview_t's drawnorg and drawnright, the seat's
// player's entity): their count, 0 unless seats are drawn in tiles (the one listener, as before).
int CL_SeatListeners (vec3_t org[MAX_SPLITSEATS], vec3_t right[MAX_SPLITSEATS], int ent[MAX_SPLITSEATS], int seat[MAX_SPLITSEATS]);
// mixedseats phase 4: the desk seat's listener beside a headset (its drawn view; its player's entity): 0 with no desk
// seat drawn and signed on
int CL_DeskListener (vec3_t org, vec3_t right, int *ent);
// Phase 7 part 3: a server event's effects fed once (Quake VR's spawners: gore, impacts, the gun effects, ...). Around a
// temporary entity's or a Quake VR message's parse (cl_parse.c, vr_client.cpp): the bytes read are the event (the same in
// every seat's client that reads it); a later seat's identical one this frame has the particles it spawned (both pools)
// taken back. Seats in tiles only (else nothing: one seat as before).
// Phase 8: known as the parse begins (repeat: the length of an identical event another drawn seat fed this frame, found
// by looking ahead in the message; 0: a first), so the parsers whose memories are all shared (gore, wounds, hit reactions,
// gore sounds) skip a repeat's bytes, and others (tracers, shocks, casings) keep only their seat's own part of it.
typedef struct { int readcount, vrparticles, particles, on, repeat, prevrepeat; } seatfxmark_t;
void CL_SeatFxBegin (seatfxmark_t *mark, int readcount);
void CL_SeatFxEnd (const seatfxmark_t *mark);
int CL_SeatFxRepeat (void);					// inside a parse (CL_SeatFxBegin/End): the repeat's length, 0 if none
int R_ParticleCount (void);
void R_ParticleTruncate (int n);
clientseat_t *CL_SeatNetIfMade (int seat);	// seat 0..3's client if ever made (NULL: never used)
void CL_SeatName (int seat, char *out, size_t size);	// the player's name for seat n: cl_name, then its own or "<cl_name> <n+1>"
// splitmenu (vr/vr_seatlook.cpp): each seat's own look (name, colours, Player Appearance), in the cvars while it is current
const char *VR_SeatLookName (int seat);		// seat 1..3's own name (NULL: none, it is "<seat 1's> <n+1>")
const char *VR_SeatLookName1 (void);		// seat 0's name (cl_name as seat 0 has it, whichever seat is current)
void VR_SeatLookWrite (cfgtext_t *f);			// the config's seat_look lines (Key_WriteBindings)
void CL_SeatFrame (void);					// once a host frame: seats joining (connecting) or gone (vr_seatplay.cpp)
void VR_SeatDropIn (int pad);				// split11: a free pad's Start or A in a running local game: it joins as the next free seat
// Splitscreen (vr_seatmenu.cpp; phase 9, splitopts): the menus are every seat's. The seat that opens them owns them while
// they are open: drawn in its tile, driven by its pad, its own preferences current (CVAR_SEATPREF); one seat's menu at a
// time. Seat 1 has the console. scr_splitmenu 0 (default): so; 1: the whole window and any pad, as before phase 9.
int VR_SeatMenusOn (void);					// scr_splitmenu 0 with more than one seat in play: the menu is its opener's
int VR_MenuSeatOwner (void);				// the seat (0-3) that opened the open menu (seat menus on: its keys and tile)
int VR_SeatOwnKeyDest (void);				// mixedseats phase 3: a desk seat is set: key_dest is each seat's own (swapped with the seat)
int VR_SeatKeyDestElsewhere (int dest);		// ... then the other seat in play whose key_dest is dest (-1: none, or no desk seat)
int VR_MenuSeat (void);						// the seat 1..3 whose tile and pad have the open menu (0: none, seat 1's or the window's)
int VR_MenuSeatMay (void);					// the current seat may open or shut the menu (no other seat's open; seat 1's console)
void VR_MenuSeatNote (void);				// after a key or a command: the menu just opened is the current seat's
void VR_PlayerColourSignon (void);			// splitmenu2: CL_SignonReply: _cl_color made from the seat's hue before it is sent (vr_playercolour.cpp)
int VR_PlayerColourOf (float hue, float saturation, float lightness);	// ... the colours (shirt * 16 + pants) a player colour makes (fxhsl; the Setup menu's preview)
int VR_PlayerTeamRow (void);	// clothhue: a team game: the current seat's team (its trousers' row, 0-15), else -1
int VR_MenuDrawHere (void);					// M_Draw: the menu drawn here (the window's pass, or its seat's tile)
void VR_SeatMenuDraw (void);				// the current seat's menu (or the pause's note) in its tile (gl_screen.c's seat pass)
void VR_SightsApply (void);					// the iron sights' colour the current seat's (vr_sights.cpp: before its view's drawn)
struct gltexture_s;
extern int vr_sightprobe;				// (sightmixed: vr_seat_mixed_test) nonzero: r_alias.c reports the skins it binds
void VR_SightProbeBound (struct gltexture_s *skin, struct gltexture_s *glow); // ... a sighted skin's images bound (vr_sights.cpp)
void VR_FlatFeetSeatDrawn (int seat);		// a seat's view just drawn, its bodies posed (vr_flatfeet.cpp: vr_flat_feet_test's samples)
int VR_SeatPrefsExchanging (void);			// a seat's preferences being swapped in or out (their callbacks run: vr_seatlook.cpp)
int VR_SeatHueProbeOn (void);				// vr_seat_opts_test counts each tile's pixels by hue (SCR_SeatProbe's read-back)
void VR_SeatHueProbe (const unsigned char *rgb, int w, int h); // ... the current seat's tile's view, read back
void VR_SeatSeparators (void);			// splitview: the visor-styled lines between the seats' tiles (scr_splitlines; gl_screen.c, the window's 2D)
qboolean CL_NoclipActive (void); // QVR: current seat, local or remote
int VR_SeatMenusPause (void);				// scr_splitpause: a menu open (seat 1's full one or a seat menu) holds the local game
void CL_SeatConnectLocal (void);			// the current seat (1-3) connects to the local server (cl_main.c)
void CL_SeatDisconnect (void);				// the current seat (1-3) leaves its server, the game running on (cl_main.c)
qboolean Host_SeatsMaySave (const char *name);	// more than one seat: the level-start coop autosave only (host_cmd.c)
float CL_KeyState (kbutton_t *key);			// a button's share of the frame held (clears its edges)
// QVR END

void CL_InitInput (void);
void CL_AccumulateCmd (void);
void CL_SendCmd (void);
void CL_SendMove (const usercmd_t *cmd);
int  CL_ReadFromServer (void);
void CL_ReadLockstep (void); // QVR: a lockstep client's waiting frame's reading (vr_mp_lockstep_ahead, B14e)
void CL_AdjustAngles (void);
void CL_BaseMove (usercmd_t *cmd);
void CL_ReleaseMoveButtons (void); // QVR: every held movement button let go (a menu opened over the running game)
int  CL_MoveButtonsHeld (void);    // QVR: how many are held (vr_menu_stop_test)
qboolean CL_InCutscene (void);

qboolean CL_IsPlayerEnt (const entity_t *ent);

void CL_ParseTEnt (void);
void CL_UpdateTEnts (void);

void CL_FreeState(void);
void CL_ClearState (void);
void CL_ForgetModels (void); // QVR: COM_SwitchGameInternal, the models reset: the client's state as at start-up

//
// cl_demo.c
//
void CL_StopPlayback (void);
int CL_GetMessage (void);
extern qboolean cl_stalemessage; // QVR: (mpjitter) CL_GetMessage's message came overtaken: its events only (CL_ParseServerMessage)
void CL_ClearSignons (void);
void CL_AdvanceTime (void);
void CL_FinishDemoFrame (void);
void CL_AddDemoRewindSound (int entnum, int channel, sfx_t *sfx, vec3_t pos, int vol, float atten);

void CL_Stop_f (void);
void CL_Record_f (void);
void CL_PlayDemo_f (void);
void CL_TimeDemo_f (void);

//
// cl_parse.c
//
void CL_ParseServerMessage (void);
void CL_NewTranslation (int slot);

//
// view
//
void V_StartPitchDrift (void);
void V_StopPitchDrift (void);

void V_RenderView (void);
void V_ParseDamage (void);
void V_SetContentsColor (int contents);

//
// cl_tent
//
void CL_InitTEnts (void);
void CL_SignonReply (void);

//
// chase
//
extern	cvar_t	chase_active;

void Chase_Init (void);
void TraceLine (vec3_t start, vec3_t end, vec3_t impact);
void Chase_UpdateForClient (void);	//johnfitz
void Chase_UpdateForDrawing (void);	//johnfitz

#ifdef __cplusplus // QVR: C++ callers
}
#endif
#endif	/* _CLIENT_H_ */

