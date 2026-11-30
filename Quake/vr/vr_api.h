/*
Copyright (C) 2020-2026 Vittorio Romeo and Quake VR contributors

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

// vr_api.h -- the interface between the engine and the Quake VR module (Quake/vr/, C++): the hooks
// every QuakeSpasm-lineage engine shares (host, filesystem, protocol, server, QuakeC, physics,
// menu). Engine code calls into VR only through these and vr_api_render.h, at call sites marked
// "QVR"; porting the module to another engine means placing the same calls (docs/vr-port/PORTING.md).
// The renderer's hooks, which each engine's renderer needs its own way, are in vr_api_render.h.

#ifndef QVR_VR_API_H
#define QVR_VR_API_H

// The engine headers it uses (C and C++ alike: each has its own extern "C"; includes-3)
#include "q_defs.h"
#include "q_filefwd.h" // QVR (includes-8): FILE without <stdio.h>
#include "cvar_type.h"
typedef struct gltexture_s gltexture_t; // (pointers only: the texture manager is gl_texmgr.h)

#ifdef __cplusplus
extern "C" {
#endif

struct client_s;
struct edict_s;
struct qmodel_s;
struct sizebuf_s;
struct entity_s; // (render.h)

// QVR (includes12): the engine types it names, forward (pointers and the like only): not progs.h, world.h, q_sound.h,
// modelgen.h, wad.h, zone.h, sys.h, pr_comp.h (a user that needs one includes it). The anonymous ones are tagged with
// their typedef's name (C++ names unchanged).
typedef struct edict_s edict_t;
typedef struct trace_t trace_t;
typedef struct qpic_t qpic_t;
typedef struct sfx_s sfx_t;
typedef struct channel_t channel_t;
typedef struct portable_samplepair_t portable_samplepair_t;
typedef struct stvert_t stvert_t;
typedef struct dtriangle_s dtriangle_t;
typedef struct trivertx_t trivertx_t;
typedef struct cache_user_s cache_user_t;
typedef int func_t;			// pr_comp.h
typedef int64_t qfileofs_t; // sys.h

// Teleporter brushes use water contents in BSP, but their interactions have no liquid effects.
int VR_LiquidContents(struct qmodel_s* model, const float* point, int contents);
int VR_NoLiquidEffects(struct qmodel_s* model, const float* point);

// PROTOCOL_RMQ flags (see vr/vr_protocol.hpp): the VR protocol (a server for VR clients, whatever
// its progs), and progs implementing Quake VR's gameplay (without it, VR in compatibility mode).
#define PRFL_QUAKEVR				(1 << 16)
#define PRFL_QUAKEVR_PROGS			(1 << 17)
#define VR_ENTITY_UPDATE_MAXSIZE	40		// bytes VR_WriteEntityUpdate may add
// Quake VR's network version, sent after NetQuake's in the connect request ("QVR", then this long; net_dgrm.c): a
// server whose protocol is the VR one rejects a client without it or with another, with the reason (MP_PLAN.md, B2).
// Raise it with any change to what client and server send each other.
#define QVR_NET_VERSION				52 // (52: splitmenu2, each player's Player Effects Hue: the "vr_hue" client command, a hue byte in QVR_SVC_PLAYERPOS's records; 51: 51: vr_player_plates a per-player preference, each player's armour look his own, vr_prefs's 35 values, splitmenu; QVR_SVC_PLAYERPOS 60, the other players' places for their markers, coopmarkers; 50: the avatar's ammo pouch's left half (kind, count) and the gun look's ammo-follows-its-rounds bit, ammomags; 49: Show Melee Arcs' armed humanoids' swings to the remote clients drawing them, QVR_SVC_MELEEARC 59 and the "vr_meleearcs_want" client command, mparcs; 48: weapon attachments: QVR_SVC_WEAPONATTACH 58, an attachment byte in each gun look and holstered gun of the avatar, attach1; 47: the move's .handsynth a short, 256 the flat two-fisted blow, flatmelee6; 46: each player's holsters' places in his avatar calibration, vr_avatarcal 5 and QVR_SVC_AVATARCAL's 84 fields, holstersync; 45: QVR_SVC_CAMPAIGN 57, the server's campaign to a joining client, mpcampaign; 44: the room-scale budget left in QVR_SVC_PREDICT, onecopy (review B6); 43: QVR_SVC_BOTPATH 53, flakehunt; QVR_SVC_HUMLOOK 54, humrepl; and 42 was two wires: syncfix4 coarsened the worn gear in the move and added QVR_SVC_EJECTOTHER 52 after ragsync had shipped 42, mpopen; 42: the ragdolls' parts in the snapshot, QVR_SVC_RAGPOSE, ragsync; a bot's weapons placed by the server in its avatar, bots3; the players' worn gear in the move and the avatar, their power-ups in its gear byte, a bot's holstered weapons, syncfix; 41: the players' guns' looks and torches in the avatar, their torch in the move, wpnsync; 40: a connect request gets a slot only with the server's cookie for its address, CCREP_CHALLENGE, mpfix A1; 39: the channels' first sequences drawn at random by each side, in the connect request and the accept, review 2026-11-18 finding 2; 38: what a remote client's hands hold, and where (QVR_SVC_HELDPLACE), B27; 37: the movers' exact places and the server's tick in the predict state, B24; 36: one server socket for every client, B23; 35: bots' hands solved by the clients, B11 part 3; 34: B13's selective acks, the version in the accept reply)
// A remote client's moves (vr/vr_netmove.hpp: quantized deltas with repeats; the loopback's stay clc_move; MP_PLAN.md, B7).
#define QVR_CLC_MOVES				16
// A client's voice frames (vr/vr_voicechat.hpp: Opus, 20 ms each; MP_PLAN.md, B10v), after his move.
#define QVR_CLC_VOICE				17
#define SOLID_NOT_BUT_TOUCHABLE		5		// Quake VR: not solid, but can be (hand) touched

// Host lifetime and pacing (host.c, main_sdl.c, gl_screen.c).
void VR_Init (void);		// after SV_Init (also on dedicated servers): registers cvars and commands
void VR_BeforeVideoInit (void);	// Linux, VID_Init before SDL's video init: SDL asked for X11/GLX when the OpenXR
								// runtime needs it (SteamVR: vr/vr_xr_runtime.hpp, beforeVideoInit)
void VR_NewMap (void);		// R_NewMap: a map loaded (the per-map data rebuilt, even for the same model)
void VR_SignonPrewarm (void);	// CL_SignonReply 3: the load's last frame behind the loading screen (vr_main.cpp)
void VR_Shutdown (void);	// client shutdown, before video shutdown
void VR_StopDownloads (void);	// Host_Shutdown, before NET_Shutdown (curl_global_cleanup): the map index's and the
								// map installer's threads cancelled and joined (vr_mapindex.cpp, vr_mapinstall.cpp)
void VR_BeginFrame (void);	// once per host frame, after input events and before console commands
void VR_MpTestInit (void);	// Host_Init, after VR_Init: the multiplayer test aids (vr_mptest.cpp: -cmdinbox, vr_mp_*)
void VR_MpTestFrame (void);	// once per host frame, before console commands: the inbox's new lines; vr_mp_watch
void VR_MpHeardSound (int entnum, int entchannel, const char *name, const float *origin); // S_StartSoundPitch: a sound started, kept for vr_mp_near (vr_mptest.cpp)
void VR_ServerStatusInit (void);	// Host_Init: vr_sv_status_now (vr_svstatus.cpp, B17)
void VR_ServerStatusFrame (void);	// once per host frame: a dedicated server's status line (vr_sv_status)
int VR_ClientPingMs (int slot);	// the server's mean ping of player `slot` in ms (ping_times): status, the status line
// The harness's lockstep (vr_mp_lockstep, vr_mptest.cpp; MP_PLAN B14b). Server: VR_LockstepFrameBegin decides at a
// frame's start whether the world steps (every client's next move read, the clients in, vr_mp_lockstep_until not reached);
// VR_LockstepHolds: it does not (no client thinks, no physics, no VR frame end); VR_LockstepRunMove: SV_RunClients, a
// stepping frame's one move of his, by number (vr_server.cpp). Client: VR_LockstepWaits, at a host frame's start: its
// moves vr_mp_lockstep_ahead ahead of the server's acknowledgement (the frame only reads: no time passes, no move).
// (B14e) A client's view is a function of its moves alone: its frames wait (no time passes) until it is in the game,
// then each waiting frame reads the server's messages up to the one that lets its next move go and no further
// (VR_LockstepReadsMore: 0 stops), a moving frame reads none (VR_LockstepReadHeld). The server sends a lockstep player
// one datagram when he is in and then one a step (VR_LockstepSkipsDatagram), and steps only with every player's reliable
// messages acknowledged: what a client has read when it makes move N is the same every run.
void VR_LockstepFrameBegin (void);
int VR_LockstepHolds (void);
void VR_LockstepRunMove (struct client_s *client);
int VR_LockstepWaits (void);
int VR_LockstepReadHeld (void);
int VR_LockstepReadsMore (void);
int VR_LockstepSkipsDatagram (int slot);
void VR_RunBufferedMoves (struct client_s *client); // SV_RunClients, after his messages: the move buffer's tick (vr_net_movebuffer, MP_PLAN B19)
void VR_MpNoteConnect (const char *host);	// CL_EstablishConnection: the address a client that leaves for the server's map package joins again (vr_mpdownload.cpp)
void VR_MpWritePackage (struct sizebuf_s *msg);	// SV_SendServerinfo, to a remote client: QVR_SVC_PACKAGE, the server's map package (vr_mpdownload.cpp)
// (B13) The server browser (vr_serverbrowser.cpp; menu.c's server list, Multiplayer > Join Game > Server Browser): the
// LAN's servers (NetQuake's slist broadcast) with the favourites and recent servers (vr_mp_favourites, vr_mp_recent),
// those asked by their address in the same search (net_dgrm.c). Rows: favourites, then recent, then the LAN's others.
int VR_BrowserAddressCount (void);	// net_dgrm.c: the addresses asked besides the broadcast ...
const char *VR_BrowserAddress (int i);	// ... each ("" out of range)
void VR_BrowserSearchDone (void);	// net_main.c: the search ended (its rows printed when vr_mp_browse asked)
// (review 2026-11-18, finding 6) A host name looked up on a worker, never on the game thread (vr_netlookup.cpp):
// 1 found (*netorder_ipv4 set), 0 not yet (under way, or none started: !mayStart), -1 failed (tried again after a
// back-off doubling from 2 s to 5 min). net_dgrm.c: the room service's name, the server browser's favourites.
int VR_NetLookup (const char *name, unsigned int *netorder_ipv4, int mayStart);
void VR_NetLookupInit (void);		// net_dgrm.c Datagram_Init: net_lookups
void VR_NetLookupShutdown (void);	// net_dgrm.c Datagram_Shutdown: a lookup under way waited for
void VR_BrowserRefresh (void);		// a new search
int VR_BrowserSearching (void);
int VR_BrowserCount (void);		// the rows (built again from the search's replies and the lists)
const char *VR_BrowserRowText (int row);	// its 35 columns: name, map, players, ping (or its address, "no reply")
const char *VR_BrowserRowNote (int row);	// why it can't be joined ("Needs Quake VR 1.2.0-beta7..."), "" it can
int VR_BrowserRowFavourite (int row);
int VR_BrowserRowRecent (int row);
void VR_BrowserToggleFavourite (int row);
void VR_BrowserForget (int row);	// off the recent list
void VR_BrowserJoin (int row);		// connect to its address
int VR_ServerSilence (void);			// (B16) after reading the server's messages: 0 heard, 1 silent over 3 s (the notice), 2 silent past vr_mp_client_timeout (the client drops it: VR_ServerSilenceReason; vr_nethud.cpp): cl_main.c
const char *VR_ServerSilenceReason (void);	// (B16) the console's line of that drop
const char *VR_NetHudLine (int line);	// (B13) the net HUD's line (vr_net_hud; NULL: none; vr_nethud.cpp): gl_screen.c
int VR_IsActive (void);		// nonzero while vr_enabled is set and a backend session is running and the current
							// seat plays in it (mixed seats: the desk seat plays flat; SPLITSCREEN.md)
int VR_HeadsetUp (void);	// nonzero while a backend session is running, whichever seat is current: the
							// runtime paces frames (no frame cap, no sleeping when unfocused)
int VR_Unpaced (void);		// nonzero while the mock headset runs frames unpaced (vr_mock_fast, the game's clock
							// fixed): no frame cap
int VR_SkipScreen (void);	// SCR_UpdateScreen: nonzero to skip this frame's drawing (vr_mock_fast 2: unpaced
							// frames aren't drawn)
void VR_HeadlessView (void);	// ... and instead: the eyes' views and view entities set up (what the game reads), no GL
int VR_DebugWindowUnfocused (void); // main loop: vr_debug_window_unfocused (the flat screen's background sleep, tests)
int VR_NoWindow (void);		// GL_EndRendering: Android with VR running: no window image nor present (vr_android_window)
int VR_SkipSwap (void);		// GL_EndRendering: nonzero to leave this frame unpresented (unpaced frames present
							// ten a second: a present waits for the display's refresh, the bulk of such a frame;
							// in VR the focused mirror at most once a refresh, vr_mirror_hz; unfocused vr_mirror_unfocused_hz)
void VR_MirrorPresented (double swapstart);	// GL_EndRendering: the window's swap, begun then, done (its time: OpenXR's timing line; vr_debug_mirror_vsync's wait)
int VR_SwapIntervalOverride (int *interval);	// VID_ApplyVSync: nonzero while VR runs (or unpaced frames), *interval 0 then:
							// a present never waits for the desktop's vsync
void VR_RenderDocPresented (void);	// GL_EndRendering, after the desktop window's present (RenderDoc's frame boundary; vr_renderdoc_status counts them)
void VR_FrameDrawn (void);	// GL_EndRendering, before the present: vr_screenshot_frames's screenshot of it
int VR_ModalMessageFrame (void); // SCR_ModalMessage's loop: with a headset, a frame showing the
							// dialog (the runtime paces it); zero without one (the loop sleeps)
int VR_TestModalAnswer (void);	// SCR_ModalMessage, M_Confirm: vr_test_modal_answer's answer once the dialog has shown half a
							// second (1 yes, 0 no; tests), else -1
double VR_FixedClockStarts (void);	// _Host_Frame (its start, after its commands): once, vr_fixed_frames found on: the fixed frame's length, else 0 (Host_FixedClockStart)
double VR_HostFrameTime (double time);	// start of _Host_Frame: the frame's time (a motion take's own while
							// it plays back, vr_motion_play: the same frames at any speed)
int VR_Box3DSteps (void);		// host_tickstats: Box3D's world steps so far (0 without a world)
int VR_ServerFrameOverride (double *frametime); // _Host_Frame: whether the server runs this frame: -1 as
							// usual; 0 no; 1 yes, for *frametime seconds (a take's recorded server frames)
// Slow motion (vr_timescale.cpp; archive/ROUND21.md, "Slow motion").
void VR_AdvanceTime (double dt);	// Host_AdvanceTime, after realtime: the time scale's ease, vr_gametime
double VR_TimeScale (void);		// the game's time per real second: 1 unless slow motion (vr_timescale, single player)
float VR_SndRate (void);		// the sounds' playback rate: VR_TimeScale with vr_timescale_sound, else 1
extern double vr_gametime;		// realtime slowed by the time scale (equal to it until slow motion is first used):
							// what VR's own client simulations step and time on (the player's body: real in Sandevistan)
double VR_PlayerMoveSpeedup (void);	// how many times faster than the world the player moves (1; Sandevistan,
							// vr_timescale_move_realtime: 1 over the scale)
double VR_PlayerRunBegin (void);	// Host_ServerFrame, round SV_RunClients: the player's moves in its own time;
void VR_PlayerRunEnd (double world);	// ... the world's frame put back (VR_PlayerRunBegin's result)
struct edict_s;
double VR_PhysicsEntityBegin (struct edict_s *ent, int num); // SV_Physics, round an entity's: the player and its
							// missiles in the player's own time (0: in the world's)
void VR_PhysicsEntityEnd (struct edict_s *ent, int num, double world); // ... its timers into the world's time
double VR_ThinkFrame (double frametime); // SV_RunThink: how far ahead a think is due (the world's frame, also
							// for an entity in the player's time)
void VR_HostFrameEnd (void);	// end of _Host_Frame, after the screen and the sound (the motion recorder's row)
void VR_OnHostError (void);	// Host_Error, Host_EndGame, before the server's shutdown and the longjmp: the frame-scoped
							// state the jump leaves open put back (cvars::Override scopes, slow motion's pair, the
							// profiler's scopes: vr/vr_hosterror.cpp)

// The frame cap (vr_sleep.cpp).
int VR_HiResSleepUntil (double endtime, double *now); // Sys_WaitUntil: sleeps on a high-resolution timer until its lateness before endtime; 0 without one

// The console (vr_cmdtoken.cpp); and the command system's high-water marks (cmd.c's cmd_limits, for vr_limits).
typedef struct
{
	int cbuf_peak;		// the command buffer's largest content, bytes
	int longest_line;	// the longest command line run
	int longest_token;	// the longest argument
	int max_argc;		// the most arguments in a command
} cmdlimits_t;
extern cmdlimits_t cmd_limits;	// cmd.c: the command system's high-water marks
const char *VR_ParseToken (const char *data, const char **token); // Cmd_TokenizeString: COM_Parse for an argument of any length

// Automated test runs (QVR_NO_ERROR_DIALOG; vr_crash.cpp, Windows only).
const char *VR_BuildVersion (void);	// vr_crash.cpp: this build: its version, the last commit's date and short hash ("1.0.0-dev (2026-10-07 9460b8e1)"; "-dirty": changed files)
const char *VR_Version (void);		// vr_crash.cpp: the version, the repository's VERSION file ("1.0.0"; docs/vr-port/RELEASING.md, "Versions")
int VR_VersionIsDev (void);		// vr_crash.cpp: 1 unless the release script built this (Misc/release/make_release.ps1)
const char *VR_BuildInfo (void);	// vr_crash.cpp: "1.1.0-dev build 4321 (abc1234+dirty) 2026-10-17 14:05": the version, the commit count, the commit, the build's local time
int VR_BuildNumber (void);			// vr_crash.cpp: the commit count (0 without git), always increasing
void VR_InstallCrashHandler (void);	// main, first: a crash, abort or a CRT fatal error writes quakevr/crash/<date>_<time>.txt (the stack, the map, the build) and .dmp, with a dialog naming them (test runs: none, and qvr_crash.txt too); Zancle's asserts reported (vr_zancle.cpp)
void VR_SetCrashDir (const char *gamedir);	// Host_Init: the reports go to <gamedir>/crash (before: quakevr/crash in the working directory)
void VR_ErrorReport (const char *message);	// Sys_ReportError: the error's report, the stack from Sys_Error's caller (VR_LastCrashReport names it)
void VR_FatalError (const char *message);	// Sys_ReportError off the main thread (Windows): the report, a dialog, the process ended there (no engine shutdown from a worker)
const char *VR_LastCrashReport (void);	// PL_ErrorDialog: the report written ("": none)
const char *VR_CrashReportDir (void);	// the folder the reports go to (VR_SetCrashDir's; vr_android_test)
int VR_ErrorDialogSuppressed (const char *errorMsg);	// PL_ErrorDialog: nonzero if written to qvr_error.txt instead

// Start-up and map-load timing (vr_startup.cpp: vr_startup_times, vr_walltime).
void VR_TimeStart (void);	// main, after Sys_Init: the process's start
void VR_TimeInit (void);	// VR_Init: the commands
void VR_BenchStateTraceTick (void);	// Host_Frame, after a server tick: vr_bench_statetrace's record (vr_bench.cpp)
void VR_TestTick (void);	// Host_Frame, after a server tick ("wait"'s): vr_waitquiton's held commands back when done (vr_testbatch.cpp)
void VR_TestConsolePrint (const char *text);	// Con_Printf (main thread): vr_waitprint's wait for a line (vr_testbatch.cpp)
int VR_LogFlushFrames (void);	// LOG_Tick: vr_log_flush_frames (the log out every frame; vr_testbatch.cpp)
void VR_NoteConsolePrint (const char *text);	// Con_Printf (main thread): the voice notes' console ring (vr_notectx.cpp)
struct cvar_s;
void VR_NoteCvarChanging (struct cvar_s *var, const char *value);	// Cvar_SetQuick: a setting about to change (vr_notectx.cpp)
void VR_TimeMark (const char *stage);	// a stage of the start-up or of a map's load just ended
void VR_TimeLoadBegin (const char *what);	// SV_SpawnServer, CL_ParseServerInfo: a map's load starts
void VR_TimeLoadCommand (const char *what);	// map, changelevel, restart, load: the load's timing starts at the command (its spawn continues it)
void VR_TimeQuitBegin (void);	// quit (Host_Quit_f), else Host_Shutdown: the quit's timing starts (vr_startup_times prints the last session's)
void VR_TimeQuitMark (const char *stage);	// a stage of the quit just ended
void VR_TimeQuitEnd (int error);	// Host_Shutdown's end: the quit's stages printed, kept for the next session (not after an error)
// "Loading..." in the headset before a level change (vr_loading.cpp, vr_loading_notice).
int VR_LoadingDefer (void);	// map, changelevel, restart, load: nonzero when the command is put off until the headset showed the notice (it runs again then)
int VR_LoadingWaiting (void);	// nonzero while such a command is put off (Host_AutoLoad: its load waits, not failed)
int VR_LoadingPlaque (void);	// SCR_UpdateScreen: nonzero to draw Quake's loading plaque while a command waits and no world is drawn
// Screenshots saved on the game's thread pool (vr/vr_voicenotes.cpp): SCR_ScreenShot_f hands a PNG's RGB rows (bottom
// up, malloc'd: the job frees them) to be written as <game dir>/<name> (1: taken); a name being written is pending
// (not free for the next screenshot); shutdown waits for them.
int VR_ScreenshotWrite (const char *name, unsigned char *rgb, int width, int height);
int VR_ScreenshotPending (const char *name);
int VR_OnMainThread (void);	// console buffer and screen updates are main-thread only; background messages still reach the log
// The engine's C loops on the game's thread pool (vr_jobs_engine.cpp): body(begin, end, ctx) over [0, count) in chunks
// of `chunk` (0: the pool's even share), the caller taking part, back when all ran; counted at the site (vr_jobs_sites).
// Each chunk must write only its own items (results the same on any number of threads, vr_jobs_parallel 0 included).
enum { VR_PF_SURFACES, VR_PF_ALIASSKINS };
void VR_ParallelFor (int site, int count, int chunk, void (*body) (int begin, int end, void *ctx), void *ctx);
void VR_TimeAdd (const char *what, double seconds);	// time spent in a kind of work (model loads, normal maps...), summed per stage group
#define VR_TIMED(what, statement) do { double vr_timed_t0 = Sys_DoubleTime (); statement; VR_TimeAdd (what, Sys_DoubleTime () - vr_timed_t0); } while (0) // the statement's time, as VR_TimeAdd
void VR_TimeFrameEnd (int signedon, int idle);	// end of _Host_Frame: the first frame ends the start-up, the first signed on a load; idle (no server, not connected) ends a load that failed
// The start-up trace (vr_startlog.cpp, vr_startup_log; quakevr/startup.log): steps of the start-up and the first map's
// load, each logged as it begins and ends with the time since the process started; a watchdog's "still in" line every
// 2 s while one runs past 2 s. Main thread only (calls elsewhere, or after the trace's end, do nothing).
void VR_StepBegin (const char *step);	// a step begins; VR_StepEnd, or a VR_TimeMark of the same name, ends it
void VR_StepEnd (void);	// the innermost step ends: its time logged
void VR_StepProgress (const char *fmt, ...) FUNC_PRINTF(1,2);	// where the innermost step is ("models 12/40: progs/ogre.mdl"): the heartbeat says it
void VR_StepNote (const char *fmt, ...) FUNC_PRINTF(1,2);	// a line in the trace (a pak's files, progs.dat's size and CRC)
void VR_StartupLogOpen (void);	// Host_Init after the file system: <game folder>/startup.log made anew, the trace so far written to it

// The loose files' presence while the game starts and a map loads (vr_fscache.cpp; COM_FindFile, Sys_fopen).
int VR_FileCacheHas (const char *path);	// 1 a file, 0 none, -1 not known (ask the file system)
int VR_FileCacheHasStem (const char *path);	// ... a file named `path` + "." + an extension (COM_StemNowhere)
void VR_FileCacheEnable (int on);	// VR_TimeStart, VR_TimeLoadBegin on; the first frame drawn off
void VR_FileCacheForget (void);	// every listing (a directory made, moved or removed; bulk work)
unsigned long long VR_FileCacheWindow (void);	// the main thread's listings' window (a number, new at each enable and VR_FileCacheForget), 0 if not in one: what's read in it stays true until the next
void VR_FileCacheForgetFile (const char *path);	// a file made, written or removed (after it): its directory's listing
void VR_FileCacheRegisterCommands (void);	// vr_fscache_test
int VR_FileCacheMissKnown (const char *name);	// COM_FindFile: `name` found nowhere earlier in this load (main thread, while loading)
void VR_FileCacheMissNote (const char *name);	// ... found nowhere now
void VR_FileCacheSearchChanged (void);	// the search paths, or which of them a lookup skips, changed: the misses known forgotten
void VR_FileCacheForgetMoved (const char *from, const char *to);	// a file moved (after it): both directories' listings (a directory moved: every one)
void VR_FileCacheDerived (int on);	// a limb model's load in play (VR_LatePrecacheModel, its monster's file read): the last window's listings and misses, kept, answer its lookups (1 then 0)

// The in-game relighting's line outside the menu on a flat screen (vr_relight.cpp; gl_screen.c SCR_DrawRelight): its text
// ("RELIGHT 3/12 45% 2:10") and how far it is (0..1), or null when none runs, the wrist gadget shows it, or a menu does.
const char *VR_RelightIndicator (float *fraction);
// Flat play's take light and rating prompt (vr_takes.cpp; gl_screen.c SCR_DrawTakes): its text, in *light whether a take
// runs (the red light), in *scale its size (vr_takes_light_size); null when nothing shows (vr_takes_light 0, no take and
// no prompt) or the headset shows it (in the headset alone: vr_stereo.cpp drawUi).
const char *VR_TakesIndicator (int *light, float *scale);

// The flatscreen ironsight (vr_flatsight.cpp, -flatscreenmode): the field of view to render at. For flatscreen play only
// -- a headset's field of view is its own, and there the answer is the base fov given, whatever the player pressed.
float VR_FlatAdsFov (float basefov);		// basefov narrowed by vr_flat_aim_fov while it is on, then widened by the speed FOV (vr_flat_speed_fov; vr_flatspeedfov.cpp); basefov unchanged when neither is on, and outside flatscreen play
float VR_FlatLookFov (float basefov);	// in_sdl.c IN_FovScale: basefov without the speed FOV's widening, so the look turns the same degrees at any speed
float VR_FlatAimSens (float lookfov, float hipfov);	// in_sdl.c IN_FovScale: its tangent ratio times this in the flatscreen ironsight (vr_flat_aim_sens, vr_flat_aim_sens_match; vr_flataimsens.cpp); exactly 1 otherwise and at their defaults
float VR_FlatAimStickScale (float lookfov);	// in_sdl.c IN_JoyMove: the stick's look slowed in the flatscreen ironsight as the mouse is; exactly 1 otherwise
float VR_FlatCrosshairAlpha (void);	// the crosshair's opacity: 1, faded to 0 over the flatscreen ironsight's travel; 1 outside it
void VR_FlatCrosshairShift (float* x, float* y);	// where the crosshair stands off the screen's centre: the flatscreen ironsight's picture moved (fractions of its height); 0 0 outside it
int VR_FlatXhairOn (void);	// SCR_DrawCrosshair: 1 while flatscreen play's visor crosshair (vr_flat_xhair; vr_flatxhair.cpp) is the crosshair: the 2D one is not drawn

// The flatscreen fly camera (vr_flycam.cpp, vr_flat_flycam): the view flown free while the player stands as he was.
void VR_FlatFlycamView (float* vieworg, float* viewangles);	// V_CalcRefdef, last: his own eye remembered, then (on) the view put at the camera
void VR_ReloadStudioView (float* vieworg, float* viewangles);	// V_CalcRefdef, after the fly camera: the Reload Studio's orbit camera round him while its window is open and its camera is on (vr/vr_reloadstudio.cpp; reloadstudio2); else the view is left as it is
void VR_FlatFlycamLook (const float* before, float* angles);	// CL_AccumulateCmd: (on) the frame's look turns the camera, and his angles go back to `before`
int VR_MoveJump (int jumpstate);	// CL_SendMove's jump bit: in_jump.state in, the bit out (flatscreen play, lying down: the jump press stands him up and no jump is sent: flatplay::jumpBit)
int VR_FlatFlycamOwnsInput (void);	// CL_SendMove: nonzero while the camera has the keys (no buttons, no impulse sent)

// Images decoded ahead on worker threads (vr_imgprefetch.cpp; image.c Image_LoadImage).
unsigned char *VR_ImagePrefetchTake (const char *name, FILE *f, int length, int *width, int *height);
void VR_ImagePrefetchNote (const char *name, double seconds);
void VR_ImagePrefetchEnd (void);	// the first map load's end: the workers joined, the rest freed, the list written
// Mod_LoadTextures (gl_model.c), before its loop: the textures' replacement images (and their glows, the external pack's
// maps) found and their files read, decoded on worker threads while the loop uploads them in order (vr_texture_prefetch).
// names: the miptex names; kinds: 0 none (the sky, no name), 1 a liquid, 2 a regular texture.
void VR_TexturePrefetchBegin (const char *mapname, const char *const *names, const int *kinds, int count);
void VR_TexturePrefetchEnd (void);	// ... after it: the workers joined, the images not asked for freed
int VR_ImageCacheHas (const char *name, FILE *f, int length); // VR_ImageCacheFind would find it (no copy)
int VR_ImageCacheHasName (const char *name); // ... it holds an image looked up by that name (the file not opened)
unsigned char *VR_ImageCacheFind (const char *name, FILE *f, int length, int *width, int *height, unsigned char *(*alloc) (int bytes, const char *what), const char *what); // decoded before (vr_imgcache.cpp): a copy from alloc, or NULL
int VR_ImageCachePut (const char *name, FILE *f, int length, unsigned char *pixels, int width, int height); // ... and kept now (1: the cache frees pixels)

// The normal maps made from skins, kept on disk (vr_texcache.cpp; gl_texmgr.c TexMgr_LoadImage32).
int VR_NormalCacheMode (void);	// vr_normalmap_cache: 0 off, 1 on, 2 check
int VR_NormalCacheLoad (const char *build, unsigned long long key, unsigned char *rgba, int width, int height);
void VR_NormalCacheStore (const char *build, unsigned long long key, const unsigned char *rgba, int width, int height);
int VR_ReliefCacheLoad (const char *build, unsigned long long key, unsigned char *rgba, int width, int height); // vr_skinrelief's (cache/reliefmaps)
void VR_ReliefCacheStore (const char *build, unsigned long long key, const unsigned char *rgba, int width, int height);
void VR_NoteModelLoad (const char *name, double seconds); // a model's load from its file; counted while a map is in play
void VR_TexCacheFinishWrites (void); // the cache files still being written finished (VR_Shutdown)
// The GL programs' binaries (gl_shaders.c; vr_diskcache.cpp; QUEST_OPTIMISATIONS.md, C4d): one pack file per GL driver under the
// cache root (<root>/programs/<driver hash>.bin), read once, written when a program was made: the Quest's ~51 s of
// shader compiles at every start. vr_program_cache (default 1: on on Android; 2 also on the PC; 0 off).
int VR_ProgCacheOn (void);
unsigned long long VR_ProgCacheKey (unsigned long long h, const char *text); // a program's key, part by part (h 0: the first)
void VR_ProgCacheBegin (const char *vendor, const char *renderer, const char *version); // GL_CreateShaders' start
const void *VR_ProgCacheFind (unsigned long long key, unsigned *format, int *length); // a binary, or NULL
void VR_ProgCacheReject (unsigned long long key); // the driver refused it (dropped; made again)
void VR_ProgCacheAdd (unsigned long long key, unsigned format, const void *data, int length);
void VR_ProgCacheEnd (void); // GL_CreateShaders' end: the pack written when one was added (later adds: at once)
void VR_ProgCacheFlush (void); // GL_ShadersPump: a queued set's programs done so far written (every few seconds)
void VR_ShadersLoaded (int programs, int frames, double ms, double maxwork, double maxgap); // GL_ShadersPump: a queued set done (vr_shaderload.cpp: its trace mark, the test's verdict)
int VR_MapLoadingWanted (void); // vr_hull.cpp settle: the loading panel can show during the map load's wait (vr_load_panel; VR running, the start's first frame, or a window to draw it in)
int VR_MapLoadingFrame (const char *heading, const char *detail, double done, double seconds); // ... one frame of it: what is being made, a line under the bar, how much is done (0-1) (nonzero: shown in the headset, the runtime waited on; vr_shaderload.cpp)
void VR_MapLoadingDone (const char *map, double seconds); // ... the wait over: its frames said (console)
// The loading panel through a whole map load (flatloadbar, vr_shaderload.cpp): its stages (VR_StepBegin, VR_TimeMark) in
// player words over a bar, once the load has run a second; drawn from inside the long stages, at most every 100 ms.
void VR_LoadCount (int done, int total); // the innermost stage's count (entities 312 of 1840, light grid layers, sounds): the bar's; then VR_LoadPump
void VR_LoadPump (void); // a long loop's point: the panel drawn if it is due (main thread; cheap when not)
int VR_LoadPanelOwnsWindow (void); // Con_Printf, SCR_UpdateScreen: flat-screen with the map load's panel up: no console frame drawn between its frames (flatloadbar2)
int VR_ShadersLoadingFrame (void); // host.c, SCR_UpdateScreen: while the shaders are queued, the set pumped and (still pending: nonzero) the loading panel's frame (vr_shaderload.cpp)
void VR_ProgCacheCounts (int *hits, int *misses); // the last batch's programs given back / compiled
unsigned long long VR_GLShaderHash (unsigned long long h, int count, const char *const *strings); // vr_glsafe.cpp: the text VR_GLShaderSource gives the driver
void VR_NormalCacheChecked (int same, const char *name);	// vr_normalmap_cache 2: a map made again against its file	// end of _Host_Frame: the first frame drawn ends the start-up, and a load once signed on

// Filesystem (common.c).
void VR_BeforeAddGameDirectory (const char *dir);	// start of COM_AddGameDirectory
void VR_AfterAddGameDirectory (const char *dir);	// end of COM_AddGameDirectory
void VR_OnGameDirChanged (void);	// COM_SwitchGame, after Mod_ResetAll and the renderer's reload: caches of models and game files emptied
int VR_SkipSearchPath (const char *filename, const char *path);	// COM_FindFile: nonzero to skip a search path
void COM_AddAddonPath (const char *path);
void VR_AddReliefsPath (void);	// COM_InitFilesystem: <last basedir>/reliefs (Setup's Dwell/Quoth reliefs) at the bottom of the base search path
void VR_CheckSpawnCampaignMap (const char *map);	// SV_SpawnServer: the map against the running campaign (Host_Error, never a switch)
void VR_ReloadVRGameKeepCampaign (void);	// vr_gamedir.cpp: the game folders rebuilt, the selected campaign kept
int VR_QuakeVRMounted (void);	// vr_gamedir.cpp: quakevr is on the search path	// common.c: a map package's folder on top of the search path (vr_mapinstall.cpp)
int VR_AddonForMapCommand (const char *map);	// Host_Map_f: the map package the map is played from made the active one (0: refused)
void VR_AddonForSave (const char *text, const char *savepath, const char *map);	// Host_Loadgame_f: the save's map package made the active one
void VR_AddonOnSave (const char *savepath);	// Host_Savegame_f: the active map package noted beside the save
void VR_NoteMapSpawn (const char *map);	// SV_SpawnServer: the map and the map package mounted, the crash report's context line
void VR_SetCrashContext (const char *what);	// vr_crash.cpp: that line (qvr_crash.txt's second)
void VR_SetCrashGpu (const char *line);	// vr_crash.cpp: GL_Init: the GPU, its driver's GL version and the safe mode, the report's "GPU:" line
void VR_SetCrashGlLimits (const char *line);	// vr_crash.cpp: GL_Init: the driver's limits (GL_DescribeLimits), the report's "GL limits:" line
void VR_SetCrashVr (const char *line);	// vr_crash.cpp: the OpenXR backend: the runtime, its version, the headset, the API layers, the step; the report's "VR:" line
// The GL start-up's breadcrumbs and safe mode (vr_glsafe.cpp; archive/ROUND21.md "AMD start-up crash").
enum
{
	VR_GLSAFE_BUFFER_STORAGE = 1 << 0,	// persistent, coherent mapped buffers (GL_ARB_buffer_storage)
	VR_GLSAFE_BINDLESS = 1 << 1,		// GL_ARB_bindless_texture
	VR_GLSAFE_MULTI_BIND = 1 << 2,		// GL_ARB_multi_bind
	VR_GLSAFE_CLIP_CONTROL = 1 << 3,	// GL_ARB_clip_control: reversed Z, float depth
	VR_GLSAFE_VIEWPORT_LAYER = 1 << 4,	// the shadow casters' layered draws (gl_ViewportIndex in vertex shaders)
	VR_GLSAFE_DEBUG_OUTPUT = 1 << 5,	// -gldebug's callback
	VR_GLSAFE_MSAA = 1 << 6,		// multisampled scene targets
	VR_GLSAFE_SHADOW_ATLAS = 1 << 7,	// the shadow atlas at most 4096
	VR_GLSAFE_VERTEX_ONLY = 1 << 8		// vertex-only programs (the depth passes); off: with an empty fragment shader (gl_shaders.c)
};
// -glescompat's own ES forms (VR_GLESForm); -glesdebug keep:<name> (QVR_GLES_DEBUG) keeps the PC form of some, to measure each
enum
{
	VR_GLES_FORM_GLSL = 1 << 0,		// every program as ES 3.2 GLSL, the image formats ES 3.1 has (VR_GLShaderSource, VR_GLESImageFormat)
	VR_GLES_FORM_FOVEATION = 1 << 1,	// no NVIDIA shading-rate image (vr_foveated.cpp)
	VR_GLES_FORM_VIEWS = 1 << 2		// no texture views (single-pass stereo's eye targets, the envmap's mipmaps)
};
int VR_GLESForm (int form);	// nonzero: -glescompat takes the ES form of `form` (VR_GLES_FORM_*) this run
// -glesdebug a,b,... (QVR_GLES_DEBUG=a,b,...): the ES profile's bring-up switches (vr_glsafe.cpp esDebugNames; docs/vr-port/LAUNCH_FLAGS.md)
enum
{
	VR_GLES_DEBUG_NOCLIPCONTROL = 1 << 0,	// noclipcontrol: Android's EXT_clip_control not used (shadows, reflections, portals off)
	VR_GLES_DEBUG_SHADERSET = 1 << 1,	// shaderset: the ES shader-set step in a test run too (the lite world's first set, the program check)
	VR_GLES_DEBUG_SRGBENCODE = 1 << 2,	// srgbencode: the driver's sRGB write encoding kept (EXT_sRGB_write_control not used)
	VR_GLES_DEBUG_STRUCTCOPY = 1 << 3,	// structcopy: the shaders' struct copies left whole, as the PC's (a driver workaround's A/B)
	VR_GLES_DEBUG_CENTROID = 1 << 4,	// centroid: the shaders' centroid qualifiers kept, as the PC's (a driver workaround's A/B)
	VR_GLES_DEBUG_VERBOSE = 1 << 5		// verbose: each ES compile error with its source line (the compile waited for)
};
int VR_GLESDebug (unsigned bit);	// nonzero: -glesdebug names that switch (VR_GLES_DEBUG_*); its keep:<name> entries: VR_GLESForm, the safe-mode features
enum // pcopt: the ES profile's program forms the PC takes too (vr_gl_pc_forms' bits; VR_GLLiteForms)
{
	VR_GL_PCFORM_MODELS = 1 << 0,		// the models' plain, gore and skin forms (vr_gl_alias_plain/gore/skin)
	VR_GL_PCFORM_PLAINLIGHTS = 1 << 1,	// the plain lights' loop while no light is shadowed (vr_gl_lights_plain)
	VR_GL_PCFORM_UNLIT = 1 << 2,		// the unlit world and its split by surface (vr_gl_world_unlit)
	VR_GL_PCFORM_LITEWORLD = 1 << 3		// the lite world: the settings' dead features compiled out (vr_gl_world_lite)
};
#define VR_GL_PCFORM_UNLIT_BIT (1 << 30) // VR_GLESWorldLite's bit on the PC: the unlit world's programs made (gl_shaders.c)
int VR_GLLiteForms (int part);	// vr_glsafe.cpp: nonzero: the program forms of `part` (VR_GL_PCFORM_*) in use (ES: all)
#define VR_ALIAS_GORE_NEEDS (4 | 8) // C4x: the features the models' gore form keeps (wounds and the wet coat, dents: vr_api_render.h VR_AliasPlainNeeds' bits)
#define VR_ALIAS_SKIN_NEEDS (1 | 4 | 8) // C4y: ... and its skin form (skin tone, gloves, nails too: your body, bare hands)
int VR_GLESDefineChanged (void);	// vr_glsafe.cpp: vr_gles_define changed since the ES shaders were made (C4m; GL_WorldLiteCheck)
int VR_GLESWorldLite (void);	// vr_glsafe.cpp: the world programs' lite form under the ES profile (bits: 1 no parallax, 2 no carved decals; 0 the whole)
int VR_GLESWorldLiteFirst (void);	// the lite form a set is made with: the start's first set takes the one the last session made last (gl_shader_set.txt), later sets VR_GLESWorldLite
void VR_GLShadersBegin (const char *why);	// GL_CreateShaders' start: a set counted, gl_startup.log's "shaders: set N begun" (a start stopped there is no failed start)
void VR_GLShadersEnd (int lite, int programs);	// GL_CreateShaders' end: its time, the program cache's hits; the lite form kept for the next start
void VR_GLStartupCrashed (void);	// the crash handler: "== crashed" in gl_startup.log while the game starts (the next start's safe mode)
void VR_GLStep (const char *fmt, ...) FUNC_PRINTF(1,2);	// a breadcrumb, before the GL call it names: the crash report's last steps; gl_startup.log while the game starts
int VR_GLRecentSteps (char *out, int outSize, int count);	// vr_crash.cpp: the last `count` breadcrumbs, a line each; how many
// Every run's logs (vr_runlogs.cpp): <game folder>/logs/<date>_<time>/, the last 5 runs kept; the bug report.
void VR_LogsBegin (void);	// Host_Init after the filesystem: the run's folder, console.log; -bugreport: the report made, exit
void VR_LogsEnd (void);	// Host_Shutdown: the OpenXR messages' summary
void VR_LogsSystemLine (const char *line);	// a line of the run's system.txt (the GPU, the runtime)
int VR_TerminalFd (int fd);	// Linux: the terminal's stdout (1) / stderr (2) while the OpenXR loader's output is caught, else -1 (vr_xr_runtime.cpp; signal-safe)
void VR_LogsIncident (const char *what);	// a VR start failed, a runtime crash caught, the game crashed: the runtimes' logs copied in
void VR_LogsInit (void);	// VR_Init: bugreport
// Diagnostics mode (vr_diagnostics.cpp): -diagnostics or vr_diagnostics 1.
void VR_DiagnosticsBegin (void);	// Host_Init after the filesystem (-diagnostics), VID_Init (vr_diagnostics): the folder made
void VR_DiagnosticsOwnOutput (int on);	// Sys_Printf around its OutputDebugString
int VR_DiagnosticsOn (void);	// nonzero: diagnostics mode this run
const char *VR_DiagnosticsDir (void);	// its folder ("" when off)
void VR_DiagnosticsGL (unsigned source, unsigned type, unsigned id, unsigned severity, const char *message);	// a GL debug message: gl_debug.log
void VR_DiagnosticsXr (const char *severity, const char *messageId, const char *function, const char *message);	// an OpenXR debug message (any thread): the run's openxr_debug.log (vr_runlogs.cpp)
void VR_DiagnosticsNote (const char *line);	// a line of the backend's in openxr_debug.log (vr_runlogs.cpp)
void VR_DiagnosticsEnd (int crashed);	// Host_Shutdown (0), the crash handler (1): summaries, the logs copied
void VR_DiagnosticsInit (void);	// VR_Init: vr_diagnostics_status
void VR_GLStartupBegin (void);	// VID_Init, before the window: the last start's log read, safe mode decided
void VR_GLStartupVendor (const char *vendor, const char *renderer, const char *version);	// GL_Init: the vendor's workarounds
int VR_GLSafeOff (int feature);	// nonzero: VR_GLSAFE_* off this run (safe mode or a vendor workaround; logged once)
int VR_GLSafeMode (void);	// nonzero: safe mode this run
const char *VR_GLSafeDescribe (void);	// "off", "on (-glsafe)", ...
void VR_GLFrame (void);	// GL_EndRendering, before the swap
void VR_GLMapSpawned (const char *map);	// VR_NoteMapSpawn
void VR_GLStartupShutdown (int error);	// Host_Shutdown: the start-up's log ended (a quit, an error)
void VR_GLSafeInit (void);	// VR_Init: vr_glsafe_retry, vr_glsafe_status, vr_gles_report
void VR_GLESInstallForms (void);	// GL_Init, the functions loaded: -glescompat: glMultiDrawElementsIndirect as a glDrawElementsIndirect loop
const char *VR_AndroidStart (int argc, char **argv);	// main, first: on Android (or -fakeandroid on the PC) the base folder and the crash reports' folder (<base>/quakevr/crash; the handler: vr_crash.cpp's); the base folder to use, or NULL (vr_android.cpp; QUEST_OPTIMISATIONS.md C2c, C3)
int VR_Android (void);	// nonzero: an Android build, or the PC's fake-Android mode (-fakeandroid, QVR_FAKE_ANDROID)
void VR_AndroidDataCheck (void);	// Host_Init: the game data's version stamp (quakevr/data_version.txt, Setup's) against the app's, a warning if not (vr_android.cpp)
void VR_AndroidDataNote (void);	// ... that warning again (Host_Error: missing files are its likely cause)
const char *VR_AndroidDataNotice (void);	// ... its centre print, once (null: none; vr_progs.cpp loadNoticeFrame)
void VR_AndroidQuitBound (void);	// Host_Shutdown on Android, once the config and the save are written: the rest bounded (a watchdog ends the process 2.5 s on: vr_android.cpp)
void VR_AndroidLog (const char *text);	// Sys_Printf on Android: the console's text into logcat, a line a message (vr_android.cpp)
int VR_AndroidFirstRun (void);	// Host_Init's end: nonzero on Android's first run (no config in the game folder yet): vr_standalone_preset 0 follows quake.rc
int VR_HideMirror (void);	// nonzero: -hidemirror (old name -vr-hide-mirror): no desktop window, always "focused" (a standalone headset's, the Steam Frame's; vr_main.cpp)
int VR_Unattended (void);	// nonzero: -unattended (old name -vr-unattended): nobody wears the headset (its presence sensor ignored; the Quest's unmanned runs)
int VR_ChildProcesses (void);	// nonzero: processes of our own may start (relighting's light, the motion review's evaluation copy); 0 on Android (and -fakeandroid)
void VR_AndroidInit (void);	// VR_Init: vr_android_test
int VR_GLESCompat (void);	// nonzero: -glescompat, the renderer kept to what OpenGL ES 3.2 has (vr_glsafe.cpp; QUEST_OPTIMISATIONS.md)
void VR_GLShaderSource (unsigned int shader, int count, const char *const *strings);	// glShaderSource for every program: -glescompat: as "#version 320 es" with precisions
unsigned VR_GLESImageFormat (unsigned format);	// an image (load/store) texture's format: -glescompat: one ES 3.1 has (rg32ui as rgba32ui, r8ui as r32ui, r8 as rgba8)
int VR_GLESShaderError (const char *message);	// -glescompat: a program's compile or link error printed and counted (vr_gles_report), 1; else 0
void VR_GLPolygonMode (unsigned mode);	// glPolygonMode on both faces; -glescompat: nothing (ES has no polygon modes: debug wireframes draw filled)
void VR_GLGetTexImage (unsigned target, int level, unsigned format, unsigned type, void *pixels);	// glGetTexImage of the bound texture; -glescompat: its ES form, a framebuffer and glReadPixels (vr_glutil.cpp gfx::readTexImage)
int VR_GLReadTexImageSame (unsigned target, int level, unsigned format, unsigned type, const char *what);	// vr_gles_readback_test: the bound texture read both ways; 1 same, 0 differ, -1 skipped (gfx::readTexImageSame)
void VR_SimdTestInit (void);	// VR_Init: vr_simd_test (vr_simd_test.cpp)
unsigned VR_DescribeCallers (char *out, int outSize, int skip, int depth);	// vr_crash.cpp: the caller's stack as one line ("fn (file.c:12) < caller ..."); a hash of it (0: none; not Windows)
const char *VR_ModelFile (const char *name);	// Mod_LoadModel, Mod_LoadLighting: the file to load a model from (relit maps)
int VR_ModelReplacementOk (const char *name, const char *md5mesh);	// loadMd5Replacement: 0 refuses a jointed hand the rig can't use (vr_handrig.cpp)
char *VR_ModelReplacementExtend (const char *name, const char *md5mesh); // ... then the file to load instead (VR_HeapFree it), or NULL: the jointed hand's with its gloves' shells (vr_handrig.cpp gloveShells)
void VR_AliasPosesLoaded (const char *name, void *aliashdr, const stvert_t *stverts, const dtriangle_t *tris, trivertx_t **poses); // Mod_LoadAliasModel, after the frames

// Server QuakeC (pr_edict.c, pr_cmds.c, sv_main.c, host_cmd.c).
void VR_OnProgsLoaded (void);			// end of PR_LoadProgs, with the loaded qcvm current
void VR_OnSpawnServerBeforeLoad (void);	// SV_SpawnServer, before ED_LoadFromFile
void VR_OnEntitySpawned (edict_t *ent);	// ED_LoadFromFile, after an entity's spawn function ran
int VR_Run_MonsterSpawning (edict_t *ent);	// ED_LoadFromFile, before a map's entity spawns: Randomized Enemies' swap, Enemy Count's copies of it (vr_runsetup.cpp)
void VR_Run_MonsterRefused (edict_t *ent);	// ... a swapped-in kind's spawn left nothing: refused on the map (vr_runsetup.cpp)
int VR_Run_MonsterCopy (edict_t *copy, edict_t *orig, int k);	// ... after the map: its copy k (its keys parsed again) placed beside it, 0: no room (vr_runsetup.cpp)
void VR_Run_MonsterCopied (edict_t *copy, edict_t *orig);	// ... and spawned: its own box tested where it stands (vr_runsetup.cpp)
void VR_Footsteps_Frame (void);		// SV_Physics, after the edicts: the enemies' footsteps (vr_footsteps.cpp)
void VR_MonsterHealth_Frame (void);	// SV_Physics, after the edicts: Monster Health's cut on monsters seen first (vr_mgroups.cpp)
int VR_AD_PelletsPass (const struct edict_s *mover, const struct edict_s *target); // AD support: projectile pellets pass one another
int VR_AD_RulesOn (void);				// AD support (vr_ad.cpp): the map spawning plays by Arcane Dimensions' rules
const char *VR_Rules_SpawnName (const char *classname, int ours);	// the spawn function's name by the map's ruleset (vr_rules.cpp): Quake VR's, an imported ruleset's (ad_<classname>) or NULL
const char *VR_Rules_KeyPrefix (void);	// the map's ruleset's imported prefix ("ad_", "cu_") for its own map keys' fields, or NULL (vr_rules.cpp)
int VR_Rules_ToolgunPrefixed (const char *classname, const char **plain); // the toolgun's ad_/cu_ variants: 0 none, 1 spawns, -1 refused (vr_rules.cpp)
int VR_AD_SpawnsOutside (const char *classname);	// AD support: outside AD's rules, AD's ad_<classname> spawns it (an artifact, a pickup, a ladder)
int VR_AD_ToolgunSpawnsOutside (const char *classname); // AD support: and the toolgun's (AD's backpacks too)
int VR_AD_SpawnOutsideNow (void);				// AD support: AD's world setup once a map, before the first such
void VR_AD_TintBlend (float *r, float *g, float *b, float *a, float percent);	// AD support: V_CalcBlend, AD's screen tint over Quake's colour shifts (0-255 colour, 0-1 alpha)
float VR_AD_SkyFog (float mapOwn);	// AD support: Fog_SetupFrame, the sky fog AD set (STAT_QVR_ADSKYFOG), else mapOwn
void VR_OnSpawnServerSpawned (void);		// SV_SpawnServer, after ED_LoadFromFile (before the settling frames)
void VR_OnClearMemory (void);			// Host_ClearMemory, before the hunk (edicts, cl_entities, models) is freed: every pointer into it forgotten
void VR_OnShutdownServer (void);		// Host_ShutdownServer (a game switch's Mod_ResetAll follows, no Host_ClearMemory): the pool's reads of the world joined
void VR_OnModelsResetting (void);	// COM_SwitchGameInternal, before Mod_ResetAll: the same (a server never active skips the above)
void VR_MonsterFell (edict_t *ent, float speed);	// SV_Physics_Step, a walking monster landed at `speed` (QC VR_Monster_Fall)
void VR_OnEdictFree (edict_t *ed);	// ED_Free (any VM's)
void VR_OnEdictAlloc (edict_t *ed);	// ED_Alloc (any VM's), the edict cleared: when the server's was made (.vr_born; vr_cheats.cpp)
// The edict index (vr_edictindex.cpp): find() on .classname and findflags() on a few fields without walking every edict.
// Every change to an edict's free flag, classname or watched fields reaches it through these (server VM; others ignored).
void VR_EdictIndex_Touch (edict_t *ed);		// the engine changed the edict (freed, taken, cleared, parsed, its classname set)
void VR_EdictIndex_Reset (void);			// everything read again at the next query (a load)
void VR_EdictIndex_StringSlot (int slot, int stable); // a known string's slot (re)assigned: stable when its text is never changed (PR_AllocString)
void VR_EdictIndex_Address (int ofs, int watched);	// OP_ADDRESS of a watched field (fieldwatch's value): its store to come
void VR_EdictIndex_Stored (int ofs);		// OP_STOREP into ofs while some are pending (watchpending)
qboolean VR_QCCpp_Run (func_t fnum);		// vr_qccpp.cpp: the game code (Quake/game) runs the outermost call fnum (true: ran)
void VR_QCCpp_ProgsLoaded (void);			// PR_LoadProgs: check the game code against the new progs
byte *VR_QCCpp_BuiltinProgs (const char *filename, qfileofs_t *size, int *crc, qboolean fatal); // vr_qccpp.cpp: the server progs, the built-in image, *crc progs.dat's at the switch (nullptr: refused: CSQC, a mod's own progs.dat)
qboolean VR_QCCpp_BuiltinLoaded (void); // vr_qccpp.cpp: the server's progs came from the built-in image (vr_progs.cpp's game code check)
void VR_QCCpp_Init (void);
void VR_EdictIndex_TopLevelDone (void);		// PR_ExecuteProgram, the server's outermost call returned
int VR_EdictIndex_Find (int start, int field, const char *s);	// PF_Find: the next match after start (0: none), -1 to walk
int VR_EdictIndex_FindFlags (int start, int field, int flags);	// PF_findflags: the same
// SV_Physics's loop through the awake edicts only (questopt5-4; vr_edictindex.cpp physActive): the first awake edict in
// [from, end) (end: none; -1: no index, walk), a visit done (asleep again if it left nothing to do), a think's frame
// macro (OP_STATE: .nextthink set in C), a watched float field written in C (.modelindex, .nextthink, .movetype...).
int VR_EdictIndex_NextPhysics (int from, int end);
void VR_EdictIndex_PhysicsVisited (int e);
void VR_EdictIndex_Thinks (edict_t *ed);
void VR_EdictIndex_FieldStored (edict_t *ed, int field);
void VR_EdictIndex_PhysicsCheck (void);	// vr_edictindex_physcheck: the sleeping edicts checked (SV_Physics's start)
// SV_Physics's start (questopt5-5): the MOVETYPE_NONE edicts asleep until their think (.nextthink, .nextthink2) can fall
// due woken for this frame (sv_perf_off 256: no such sleep).
void VR_EdictIndex_PhysicsWake (void);
// The next edict after `from` in use with .modelindex not 0 (0: none; -1: no index or sv_perf_off 128: walk): the entity
// send and Box3D's sync step through the edicts with a model (questopt5-4).
int VR_EdictIndex_NextModel (int from);
// findradius through the area grid (vr_findradius.cpp): an edict is tested by itself while it is "dirty" (its origin,
// size or solid changed since it was linked, or it isn't linked); the rest are found through the grid.
edict_t *VR_FindRadius (const float *org, float rad);	// PF_findradius: the chain (the walk's, exactly)
edict_t *VR_FindRadiusMoving (const float *org, float rad, float minSpeed); // QC findradiusmoving: only what flies
void VR_FindRadius_Dirty (edict_t *ed);		// the engine changed the edict's origin, size or solid, or unlinked it
void VR_FindRadius_Linked (edict_t *ed);	// SV_LinkEdict: its abs box set, about to go into the grid
void VR_FindRadius_Reset (void);			// SV_ClearWorld: nothing linked
int VR_FindRadius_MoverNear (const float *org, float rad); // QC movernear: a mover within rad (this frame's or the last's movers)
int VR_MonsterFrozen (struct edict_s *ent);	// SV_Physics, past the clients: a living monster frozen (vr_freeze_monsters): skipped
void VR_OnSpawnServerAfterLoad (void);	// SV_SpawnServer, after serverinfo is sent
int VR_ServerMusicTrack (int mapTrack);	// SV_SendServerinfo: the CD track (QC vr_music_track, set by target_vr_music; else the map's)
void VR_OnBeginLoadGame (void);			// Host_Loadgame_f, before SV_SpawnServer
void VR_CheckLoadedReferences (int num_edicts);	// Host_Loadgame_f, the edicts parsed: an entity reference past them is the world (a dev warning)
void VR_OnLoadGame (void);				// Host_Loadgame_f, after globals and edicts are restored
// Saved games: after the light styles, `// qvr_save <format> progs <crc> build <build>` and `// qvr_model <i> <name>` for
// the model precache list (SaveData_WriteHeader). VR_SAVE_FORMAT goes up when a save this build writes would load wrong
// in an older one; a save of a newer format is refused (VR_ReadSaveInfo). A single player save is still written as format
// 1 (VR_SAVE_FORMAT_SINGLE: older builds load it as before); a coop save is format 2 (older builds refuse it: they would
// load its players' edicts as a single player game's).
#define VR_SAVE_FORMAT 2
#define VR_SAVE_FORMAT_SINGLE 1
int VR_ReadSaveInfo (const char *text, const char *relname);	// Host_Loadgame_f, before the old game ends: the save's build and models read (0: refused)
// Coop saves (vr/vr_coopsave.cpp, MP_PLAN.md B4): per-player blocks in a save of more than one player.
const char *VR_SaveCoopLines (void);	// SaveData_Fill: the `// qvr_coop` lines ("" for a single player game; valid until the next fill)
int VR_ReadCoopLines (const char *text, const char *relname);	// VR_ReadSaveInfo: the loading save's blocks read (0: refused)
int VR_CoopSaveClients (void);	// the loading save's players (its maxclients), 0 for a single player save
int VR_CoopSaveIsCoop (void);	// the loading coop save's `coop`
void VR_CoopApplyLoad (void);	// Host_Loadgame_f, the edicts loaded: each slot's saved spawn parms given to it
int VR_CoopSlotLoaded (int slot);	// a loaded game: that slot's edict is a loaded player's (1 for every slot of a single player save's)
int VR_CoopSlotSpawned (int slot);	// Host_Spawn_f: that slot spawned; 1: the loaded game may run (no saved player still connecting)
int VR_CoopSlotDropped (int slot);	// SV_DropClient: a saved player still to spawn left; 1: the loaded coop game may run now
const char *VR_SaveBrushLines (void);	// SaveData_Fill: the runtime brushes as the save's "// qvrb" lines (vr_brushes.cpp; "" none)
const char *VR_SaveWetLines (void);	// SaveData_Fill: what is wet as the save's "// qvrwet" lines (vr_drips.cpp; "" none)
const char *VR_SavePermanentLines (void);	// SaveData_Fill: the map's permanent entities as the save's "// qvrperm" lines (vr_permanent.cpp; "" none)
const char *VR_SaveDecalLines (void);	// SaveData_Fill: the permanent decals as the save's "// qvrdecals" and "// qvrd" lines (vr_permdecals.cpp; "" none)
void VR_SaveFlashlightState (void); // before a save snapshot or changelevel parms are captured
void VR_OnFreshStart (void);			// Host_Map_f, Host_Loadgame_f: a game started afresh or loaded, not a changelevel (the flashlight off)
void VR_RunNewGame (void);			// Host_Map_f: a new game; begun without the Run Setup's Start, the screen's mutators made the run's
void VR_StoreSpawnParms (int client);	// after parm1..16 are copied from globals into a client_t
void VR_RestoreSpawnParms (int client);	// after parm1..16 are copied from a client_t into globals
int VR_ServerRandom (void);			// the server's own rand() (vr_srvrandom.cpp): 0..0x7fff, apart from the client's effects' C library rand()
void VR_ServerRandomMapLoad (void);	// SV_SpawnServer: the server's stream seeded (sv_random_seed; 0: the clock)
extern cvar_t sv_random_seed;			// pr_cmds.c: the server's random numbers' seed at each map load (tests; 0: the clock's)
int VR_ProbeRandom (void);			// QC's random() while the kinds that can appear are made as a map loads (vr_progs.cpp): its own numbers, 0..0x7fff; -1 otherwise
int VR_AllowLatePrecache (void);		// nonzero if precaches are allowed after map load
int VR_LatePrecacheModel (const char *name); // precache index for setmodel, or -1 if not allowed
int VR_ModelIndexNotPrecached (const char *name); // SV_ModelIndex of a name never precached: late (0: unloadable), -1: the error
int VR_DropToFloor (void);				// start of PF_droptofloor: nonzero if it handled the call
void VR_OnMakeStatic (edict_t *ent);	// PF_makestatic, before the entity is freed (a static torch or flame: vr_debris.cpp)
int VR_TossKeepsGround (struct edict_s *ent);	// SV_Physics_Toss, when on the ground: nonzero to stay
int VR_RigidToss (struct edict_s *ent);		// SV_Physics_Toss, after thinking: nonzero if it moved the entity (.vr_rigid)
void VR_PortalToss (struct edict_s *ent);	// SV_Physics_Toss, before the move: through a teleporter (vr_portals.cpp)
void VR_PortalMonsterCross (struct edict_s *ent);	// SV_Physics_Step, after its think: a monster through a paired teleporter (vr_portals.cpp)
void VR_PortalTraceBegin (void);			// PF_traceline: the last portal trace's crossings forgotten
void VR_PortalTrace (const float start[3], const float end[3], int type, struct edict_s *passedict, trace_t *trace); // ... MOVE_PORTALS: on through the teleporters it crosses
void VR_SelfShotMove (struct edict_s *missile, trace_t *trace, const float end[3]); // SV_PushEntity: a hand's missile meeting its shooter's own drawn body first (vr_selfshot.cpp)
int VR_PortalHitsOwner (struct edict_s *missile); // SV_MoveRun: nonzero if a missile was carried through a teleporter (VR_PortalToss): it meets its owner (Quake's owner rule off)
void VR_PhysicsFrameEnd (void);				// end of SV_Physics's entity loop: Box3D's world steps (vr_box3d.cpp)
int VR_PushSkips (struct edict_s *ent);		// SV_PushMove: nonzero for an entity it must not move (a Box3D body: lifts carry it by contact)
void VR_PlayerBumps (struct edict_s *ent, struct edict_s *other, const float *normal); // SV_FlyMove, a move stopped by a plane of `other`: a player walking into a solid prop's side shoves it (vr_box3d_player_shove)
int VR_PropLetsOut (struct edict_s *mover, struct edict_s *touch, const float *start, const float *mins, const float *maxs,
	const float *end, int shaped); // SV_ClipToLinks, a move (his box mins, maxs; shaped: met by VR_PropClip) starting inside `touch`: nonzero if it doesn't block (a player in a solid prop: vr_box3d_player_unstick; vr_box3d_player_hold: not with his feet a little into its top, nor going deeper)
int VR_DragPasses (struct edict_s *mover, struct edict_s *touch); // SV_ClipToLinks, a body's move: nonzero if `mover` is a player dragging `touch` (a prop or a body) with H at the grab's arm (vr_flat_grab_push): his box passes it, his walk pushes it through his hands
int VR_OwnPropMeets (struct edict_s *mover, struct edict_s *touch); // SV_ClipToLinks, `touch` is `mover`'s (Quake's owner rule): nonzero if it still meets it (a player and a solid prop he threw: vr_box3d_player_hold)
int VR_PropClip (struct edict_s *mover, struct edict_s *touch, const float *start, const float *mins, const float *maxs,
	const float *boxmins, const float *boxmaxs, const float *end, trace_t *trace); // SV_ClipToLinks: a player's own box (mins, maxs; boxmins, boxmaxs as it meets entities) against a solid prop's drawn box, turned (vr_box3d_player_shape): nonzero if traced
int VR_PropShotClip (struct edict_s *mover, struct edict_s *touch, const float *start, const float *mins, const float *maxs,
	const float *end, int type, trace_t *trace); // SV_ClipToLinks: a shot or a missile (type: SV_Move's, with its flags; mover: the passedict) against a solid prop's drawn box, turned (vr_box3d_shot_shape; the flying grappling hook always): nonzero if traced
int VR_ItemShotClip (struct edict_s *mover, struct edict_s *touch, const float *start, const float *mins, const float *maxs,
	const float *end, trace_t *trace); // SV_ClipToLinks: a flying missile against a dropped pickup lying loose (a backpack: touchable, FL_ITEM) at its drawn box as it lies (vr_box3d_shot_shape): -1 not one (Quake's rules), 0 passes it, 1 met (trace filled)
void VR_MissileHitDebug (struct edict_s *ent, struct edict_s *other, const trace_t *trace); // SV_PushEntity: a flying thing's move met other (vr_debug_missiles prints it)
int VR_StandsOn (struct edict_s *ent, struct edict_s *ground, const float *normal);	// SV_FlyMove, a floor that isn't SOLID_BSP (met at normal): nonzero if it is ground to ent (a player on a solid Box3D prop's face no steeper than vr_box3d_player_slope)
int VR_CorpseBox (struct edict_s *mover, struct edict_s *touch, const float *start, const float *mins, const float *maxs,
	float *boxmins, float *boxmaxs); // SV_ClipToLinks, a body's move (mover's box mins, maxs from start) and a touchable `touch`: nonzero if it is a corpse in its way (vr_corpse_collide_player, _monsters; vr_box3d.cpp), the box it meets (from its origin) in boxmins, boxmaxs

// Protocol (cl_input.c, cl_parse.c, cl_tent.c, cl_main.c, cl_demo.c, sv_user.c, sv_main.c, host.c,
// host_cmd.c).
int VR_MoveMainFire (int lmb);					// CL_SendMove's attack bit: +attack's state in, the main hand's trigger out (flatscreen play: flatplay::routeFire, the mouse's buttons by what the hands hold; otherwise as it came)
void VR_WriteMoveExtras (struct sizebuf_s *buf, int forward, int side, int up, int buttons, int impulse); // end of CL_SendMove (a remote client's: the whole move rewritten as QVR_CLC_MOVES)
void VR_WriteVoice (struct sizebuf_s *buf);			// CL_SendMove: voice chat's frames waiting, after the move (vr_voicechat.cpp)
int VR_ReadVoice (struct client_s *client);			// SV_ReadClientMessage's QVR_CLC_VOICE: 0 a malformed one
void VR_WriteVoiceTo (struct sizebuf_s *msg, struct client_s *client); // SV_SendClientDatagram: the other players' voices
void VR_WriteMeleeArcs (struct sizebuf_s *msg, struct client_s *client); // SV_SendClientDatagram: Show Melee Arcs' armed swings this frame, to a remote client drawing them (vr_meleeshow.cpp)
void VR_WritePlayerPositions (struct sizebuf_s *msg, struct client_s *client); // SV_SendClientDatagram: the other players' places for the player markers (never in deathmatch; vr_coopmarkers.cpp)
unsigned char *VR_VoicechatSound (const char *name, int *size); // S_LoadSound: a speaker's looping ring (VR_SndMemory)
int VR_ReadQvrMoves (struct client_s *client);			// SV_ReadClientMessage's QVR_CLC_MOVES: 0 a malformed one (vr_netmove.cpp)
int VR_AcceptsStaleMoves (struct client_s *client);		// (B20) a remote client sending QVR_CLC_MOVES under the move buffer: his overtaken datagrams read
void VR_ReadStaleQvrMoves (struct client_s *client);		// (B20) an overtaken datagram's QVR_CLC_MOVES: only moves the buffer still waits for (vr_netmove.cpp)
void VR_ApplyClientMove (struct client_s *client, float time, const float *angles, int forward, int side, int up, int buttons, int impulse); // sv_user.c: a move's NetQuake part run (SV_ReadClientMove's, read)
void VR_WriteMoveAck (struct sizebuf_s *msg, struct client_s *client); // SV_SendClientDatagram: QVR_SVC_MOVEACK (vr_netmove.cpp)
void VR_PredictBeginRead (struct client_s *client);	// SV_RunClients, before his message: the last frame's queued moves dropped (vr_predict.cpp, B8)
int VR_PredictThink (struct edict_s *ent);			// SV_ClientThink, alive: 1 if this frame's walk runs his moves one by one (no SV_AirMove)
int VR_PredictWalks (struct edict_s *ent);			// SV_Physics_Client: this frame's walk runs his moves one by one
void VR_PredictPhysics (struct edict_s *ent);		// SV_Physics_Client, walking: his queued moves through vr_pmove.cpp (gravity, the walk, the room-scale walk)
void VR_PmoveTrace (struct edict_s *ent);			// SV_Physics_Client's end: vr_pmove_trace's line for this player (B11b)
void VR_WritePredict (struct sizebuf_s *msg, struct client_s *client); // SV_SendClientDatagram, in the snapshot: QVR_SVC_PREDICT
void VR_WriteHeldPlaces (struct sizebuf_s *msg, struct client_s *client); // SV_SendClientDatagram, in the snapshot: QVR_SVC_HELDPLACE (vr_held.cpp, B27)
void VR_PredictRelink (int num, float *origin);		// CL_RelinkEntities, each entity placed: our own predicted, the lift we stand on at its newest
int VR_FlatHudOn (void);						// Sbar_Draw, the modern status bar at hudstyle 1: 1 while flatscreen play draws its own layout (vr_flat_hud; vr_flathud.cpp)
int VR_VisorOn (void);							// Sbar_Draw, SCR_CalcRefdef: 1 while flatscreen play's visor is the HUD (vr_flat_visor; vr_visor.cpp): no status bar, no room kept for it
void VR_VisorSignon (void);						// CL_ParseUpdate, the client fully signed on (a new map, a changelevel, a loaded save, a restart): the visor boots (vr_flat_visor_boot_seq)
int VR_FlatHudClip (int left, int *clip, int *clipSize);	// flatscreen play reloading (vr_flat_reload): 1 when the left (1) or right (0) hand's gun has a clip, which the status bars draw big with the reserve small beside it; its rounds and its size
int VR_FlatHudHand (int left, int *count, int *ammoPic);	// that layout's counter of the left (1) or right (0) hand: 0 for none (an empty hand, a weapon with no ammo); the count, and its ammo's picture (0..3 shells, nails, rockets, cells; -1 none)
int VR_FlatHudTime (float *level, int *state);			// its bullet time bar: 0 while bullet time is off (vr_bullettime_enabled); the meter 0..1 and its state (0 filling, 1 ready, 2 running, 3 cooling)
void VR_WriteDemoState (struct sizebuf_s *msg);			// CL_Record_f, recording mid-game
void VR_AdjustMove (float *forwardmove, float *sidemove, float *upmove); // CL_SendCmd: thumbstick locomotion
int VR_ButtonSwapKey (int key);						// Key_KeynumToFriendlyString: with VR on and vr_button_swap 1, a face button's or stick click's key as the button it comes from (ABUTTON: X...); else `key`
void VR_SpeedPressed (void);						// IN_SpeedDown, on the speed button's going down (not a second key's, not a repeat): vr_sprint_toggle's switch
int VR_SpeedButton (int held);						// every run-or-walk choice (cl_input.c, in_sdl.c, VR_AdjustMove): the speed button's state, held (in_speed's) in, vr_sprint_toggle's switch out while it is on
void VR_ReadMoveExtras (struct client_s *client);		// end of SV_ReadClientMove
void VR_NoteEntitiesBegin (void);				// SV_WriteEntitiesToClient: a client's walk of the entities begins
void VR_NoteEntityInSight (int ent);				// ... this one is in its PVS (its messages go to it: VR_WriteScoped)
void VR_WriteScoped (struct sizebuf_s *msg, int local, int snap);	// SV_SendClientDatagram after the broadcast: the messages about entities it sees (an armed humanoid's pose; the avatars unless they went in its snapshot)
// A remote client's snapshot (vr_netsnap.cpp; MP_PLAN.md, B7b): SV_SendClientDatagram asks whether this datagram's player
// state and entities go as one (a client sending QVR_CLC_MOVES); its writers then cut each record they wrote from `at` on
// off the message into it (key 0 the player state, an entity's number); VR_SnapEnd adds the avatars it sees and writes it.
int VR_SnapBegin (struct client_s *client);
void VR_SnapTake (struct sizebuf_s *msg, int at, int key);
int VR_LagCompBegin (struct edict_s *shooter); // PF_traceline (a MOVE_HITMODEL trace): the targets where he saw them (vr/vr_lagcomp.cpp)
void VR_LagCompEnd (void);                     // ... and back
void VR_SnapEnd (struct sizebuf_s *msg);
// (B13c) A remote snapshot client's send rate (vr_net_sendhz): SV_SendClientMessages sends his datagram this frame (1),
// or holds his share of the frame's broadcast for the next one (0: VR_HoldBroadcast; VR_WriteHeldBroadcast writes it).
int VR_SendsDatagramNow (struct client_s *client);
void VR_HoldBroadcast (struct client_s *client);
void VR_WriteHeldBroadcast (struct sizebuf_s *msg, struct client_s *client);
int VR_HeldBroadcastBytes (int slot);
void VR_ClearHeldBroadcast (int slot); // (a new connection's, a new map's: vr_netsnap.cpp serverReset)
void VR_InterpFrame (void);				// CL_RelinkEntities, before the entities: the interpolation buffer's clock (vr_netsnap.cpp)
int VR_InterpEntity (int num, float *origin, float *angles); // ... entity `num` placed from it (a remote server's others, a delay behind): 1, or 0 NetQuake's lerp
int VR_MoveMerges (struct client_s *client);			// SV_ReadClientMove, at its buttons: not the first move since the server's last frame (its buttons ORed)
void VR_ClientLoadedBits (struct client_s *client);		// SV_ConnectClient into a loaded game: the saved player's held grips (no new press)
void VR_ClientReset (struct client_s *client);			// SV_ConnectClient, SV_DropClient: the slot's per-client VR state cleared
int VR_GuestMay (const char *what);				// (B28) a client command that acts on everyone's game (kick, pause, scene cleaning) from host_client: 1 when he is the listen host's own client or vr_mp_guest_admin allows guests, else 0 and he is told
int VR_GuestMayTalk (void);					// (B28) say, say_team, tell from host_client: 0 (he is told) while a guest's flood guard holds him
int VR_ClientCommandBudget (const char *s);	// a remote client's string command s from host_client within his budget: 1 run it, 0 dropped (a flood: vr_avatarcal, name, ...)
void VR_CalcStats (struct client_s *client, int *statsi, float *statsf); // end of SV_CalcStats
int VR_AmmoStat (struct edict_s *ent);				// SV_WriteClientdataToMessage: the status bar's ammo count (the VR progs' .currentammo is the main hand's ammo type: their counter instead)
int VR_ActiveWeaponStat (struct edict_s *ent);			// SV_WriteClientdataToMessage: the active weapon item bit
int VR_EntityUpdateBits (struct edict_s *ent);			// SV_WriteEntitiesToClient, before U_EXTEND*
void VR_WriteEntityUpdate (struct sizebuf_s *msg, struct edict_s *ent, int bits); // after the update
int VR_StepMovesEveryFrame (struct edict_s *ent);		// a stepping monster in the air (moved every server frame): sent with U_QVR_MOVEFRAME, its move drawn over the frame (vr_server.cpp; the hit model's too)
int VR_StepRidesLift (struct edict_s *ent);				// SV_WriteEntitiesToClient: a stepping monster on a moving lift, sent without U_STEP (drawn as the lift is; vr_server.cpp)
void VR_ParseEntityUpdate (int num, int bits);			// CL_ParseUpdate, after the fitz fields
int VR_ParseServerMessage (int cmd);					// unknown svc: nonzero if handled
void VR_NoteServerMessage (int kind);					// CL_ReadFromServer: a message read (1 reliable, 2 unreliable): the byte counts (vr_netsnap.cpp, vr_net_bytes)
void VR_NoteServerCommand (int at);						// CL_ParseServerMessage: the next command begins at `at` (the message's size: its end)
int VR_ParseBeamEntity (int ent);						// CL_ParseBeam: beam key for an entity
enum { QVR_DLIGHT_MUZZLE, QVR_DLIGHT_ROCKET, QVR_DLIGHT_EXPLOSION };
enum { QVR_DECAL_TE_GUNSHOT, QVR_DECAL_TE_EXPLOSION, QVR_DECAL_TE_SPIKE, QVR_DECAL_TE_SUPERSPIKE, QVR_DECAL_TE_MONSTERSPIKE };
void VR_DecalTempEntity (int what, const float *pos);	// cl_tent.c: a wall hit or an explosion (QVR_DECAL_TE_*) leaves a mark, carved as what made it
void VR_ImpactTempEntity (int what, const float *pos);	// cl_tent.c: a bullet's or a nail's wall hit (QVR_DECAL_TE_*): what the surface's material throws up (vr_impacts.cpp)
void VR_ImpactBeam (const struct qmodel_s *model, int ent, const float *start, const float *end); // CL_ParseBeam: the thunderbolt's ozone haze where it plays (vr_impacts.cpp)
void VR_DebugImpactSound (int ent, int channel, const char *sample, int volume, float attenuation); // PF_sound: vr_debug_impacts prints it (vr_impacts.cpp)
int VR_GibTrail (int ent, int zombie);					// CL_RelinkEntities: a gib's blood (a trail, drops on the floor, splats where it hits); nonzero if it drew the trail (not Quake's)
void VR_ExplosionDebrisTrail (int ent);					// CL_RelinkEntities, an entity without a trail of Quake's: an explosion's chunk's fire trail (vr_explosiondebris.cpp)
int VR_GrenadeTrail (int ent);						// CL_RelinkEntities: whether a grenade model smokes (not a hand grenade with its pin in: vr_grenade.qc)
int VR_BulletHoleSprite (int ent);						// CL_RelinkEntities: Hipnotic's bullet hole sprite, a chip decal instead; nonzero if it is not drawn
void VR_TuneDlight (int kind, int ent, void *dlight);	// after Quake sets a muzzle flash, rocket or explosion light up: size, colour, fade (the local player's flash at the gun)
void VR_ProjectileLight (int ent);						// CL_RelinkEntities, after the trails: glowing projectiles (hell knight flames, scrag spit, vore balls, lasers) light up the room
void VR_DistortionTrail (int ent);						// CL_RelinkEntities, after VR_ProjectileLight: bullet time's distortion trail follows a projectile (vr_bttrails.cpp)
void VR_ProjectileImpactLight (int kind, const float *pos); // cl_tent.c: a scrag's (0) or a hell knight's (1) spike hitting a wall flashes
void VR_HazeExplosion (const float *pos, float size);	// cl_tent.c: an explosion's heat haze (vr_haze.cpp; size 1 a rocket's)
int VR_ModelSpins (int ent);							// CL_RelinkEntities: nonzero to spin a model as EF_ROTATE (a weapon pickup drawn as its prop)
int VR_SuppressModelRotate (int ent);					// CL_RelinkEntities: nonzero to keep an EF_ROTATE model's angles (rigid bodies)
void VR_RelinkHeld (void);								// end of CL_RelinkEntities: the local player's held objects drawn in the hands (vr_held.cpp)
float VR_BeamScale (struct qmodel_s *model);				// CL_UpdateTEnts: scale of a beam's segments
int VR_UpdateBeam (int ent, float *start, float *end);	// CL_UpdateTEnts: moves the player's own beams with the gun; nonzero: a rope (no random roll)
int VR_BeamGone (int ent);								// CL_UpdateTEnts: nonzero if a hand's lightning outlived its gun there (thrown, dropped, holstered): ended at once
float VR_BeamLife (int ent);							// CL_ParseBeam: seconds a new beam keyed `ent` is drawn (Quake's 0.2; Dwell's Crystal Lance's bolt lingers: vr_lancecharge.cpp)
int VR_DrawRope (int ent, struct qmodel_s *model, const float *start, const float *end); // CL_UpdateTEnts: a grappling hook's rope, drawn in one piece along its curve (vr_rope.cpp); zero if the beam is not one (drawn as any beam)
void VR_ForgetEndedRopes (void); // CL_UpdateTEnts, before the beams: the ropes whose beams ended forgotten, the frame's ropes put anew
void VR_BeamLights (int index, struct qmodel_s *model, const float *start, const float *end); // CL_UpdateTEnts: a lightning beam lights the room along its length (vr_beam_lights)
void VR_BeamDrawn (int index, struct qmodel_s *model, const float *start, const float *end); // CL_UpdateTEnts: a lightning beam's ends as drawn this frame: Quad Damage's arcs along it (vr_beam_arcs)
void VR_WallTorchFlames (void);							// CL_ReadFromServer, after the temp entities: the taken wall torches' flames (vr_walltorch.cpp)
void VR_TestEffects (void);								// ... vr_particle_test quake's explosion sprite (vr_client.cpp)
#include "vr_modelmetadata.h" // shared model identities/traits and loader invalidation
// A campaign switch keeps the alias models whose files are the same in its game folders (vr_modelkeep.cpp)
void VR_ModelSourcesBegin (struct qmodel_s *mod, const char *file); // Mod_LoadModel, an alias model's: its lookups recorded (its own file, just found, first)
void VR_ModelSourcesEnd (struct qmodel_s *mod);			// ... to its loader's end
void VR_ModelSourcesForget (const struct qmodel_s *mod);	// its slot reloaded or emptied
void VR_FileLookupNoted (const char *name, int found);		// COM_FindFile, while com_lookups_noted: a lookup (com_filesource, file_from_pak, com_fileoffset its file)
void VR_ModelsKeepBefore (int campaign);				// COM_SwitchGame, before the game folders change: the palette's and colormap's files noted
void VR_ModelsKeepDecide (void);					// ... after: the alias models every lookup of which finds the same file again, kept
int VR_ModelKept (const struct qmodel_s *mod);			// nonzero: kept (Mod_ResetAll, Cache_FlushExcept, TexMgr_NewGame, GLMesh_DeleteVertexBuffers leave it)
qboolean VR_ModelCacheKept (cache_user_t *c);			// Cache_FlushExcept's test: a kept model's cache entry
void VR_ModelsKeepEnd (void);						// ... the switch done: none kept any more (their records stay)
// Every map keeps the item boxes' brush models (maps/b_*.bsp) and their textures, under host_hunklevel (vr_modelkeep.cpp)
int VR_MapModelsLoad (void);					// SV_SpawnServer, after Host_ClearMemory: none kept, they are loaded now; nonzero if any (the hunk's floor goes over them)
int VR_MapModelsCheck (void);					// Host_ClearMemory, before Mod_ClearAll: nonzero if the kept ones stay (the game's search paths and their files the same); 0: forgotten
int VR_MapModelKept (const struct qmodel_s *mod);			// Mod_ClearAll: nonzero for a kept one (left loaded, its textures too)
int VR_SyntheticModel (struct qmodel_s *mod);				// Mod_LoadModel: a model made in memory from another ("<model>#rag": a ragdoll's skinned body, vr_ragdoll.cpp); nonzero if made
int VR_RuntimeBrushModel (struct qmodel_s *mod);			// Mod_LoadModel: a runtime brush's model ("*qvrbrush/<id>", vr_brushes.cpp), made from its brush; nonzero if one
void VR_RagdollSwap (void);								// end of CL_RelinkEntities: the server's ragdolls drawn with their skinned models (vr_ragdoll.cpp)
void VR_RelinkArmedGrunts (void);						// end of CL_RelinkEntities: armed grunts' weapons drawn on their drawn hands (vr_hitreact.cpp)
void VR_Rig2Swap (void);								// after VR_RelinkArmedGrunts: live grunts and the Rig Studio's subject drawn on the authored rig (vr_rig2_game.cpp)
void VR_AliasLerpNow (struct entity_s *e, int *pose1, int *pose2, float *blend); // r_alias.c: its frame lerp advanced as drawing it would (vr_rig2_game.cpp)
void VR_Rig2Restore (void);								// after SCR_UpdateScreen: the entities swapped to the authored rig's copy given their own models back (vr_rig2.cpp)
void VR_Rig2Latch (void);								// SV_SpawnServer: vr_rig2 read for the map (the grunt's rig, authored or old: vr_rig2.cpp)
void VR_RelinkWornTanks (void);							// ... then their back tanks on their drawn backs (vr_adtank.cpp)
void VR_RagdollRestore (void);							// CL_ReadFromServer, first: their own models back before the server's messages
unsigned char *VR_DerivedModelFile (const char *name, unsigned int *path_id); // Mod_LoadModel: a model made from another's file (a taken torch's flame), or NULL
unsigned char *VR_LoadModelFile (const char *name, unsigned int *path_id); // a model's file as Mod_LoadModel reads it: made (VR_DerivedModelFile), else the game's (relit maps); VR_HeapFree it; NULL: none
const char *VR_ModelSkinName (const char *name);			// Mod_LoadAllSkins: the model name its external skins are found by
void VR_TorchLights (void);								// CL_ReadFromServer, after the temp entities: torches and flames flicker a small light onto the room (vr_torch_lights)
void VR_FlameLights (void);								// CL_ReadFromServer, after VR_TorchLights: the flamethrowers' streams light the room, a few smoothed lights from their flames (vr_flame_lights)
void VR_OnClientClearState (void);						// CL_ParseServerInfo, after CL_ClearState
void VR_FlatPortalAngle (const float *before, float *angles);	// svc_setangle: a flat-screen walk through a teleporter: the view goes on as it was
void VR_OnSetAngle (float yaw);							// svc_setangle: the server turned the view
void VR_WriteClientSpawnState (struct sizebuf_s *msg);	// Host_Spawn_f, before the client data
void VR_ServerFrameBegin (void);						// Host_ServerFrame, before the clients run (the host's own view state into his slot)
void VR_ServerFrameEnd (int worldran);					// Host_ServerFrame, before sending; worldran: SV_Physics ran this frame (not paused: a menu, the console, pause)
void VR_WriteRecentPrecaches (struct sizebuf_s *msg);	// SV_SendClientDatagram: late precaches before their use
// The unreliable broadcast's room (vr_server.cpp): a full sv.datagram drops whole messages, never part of one.
void VR_BroadcastClear (void);							// SV_ClearDatagram: clears sv.datagram
void VR_BroadcastQCRun (void);							// PR_ExecuteProgram, a server QuakeC run from the engine (not nested)
struct sizebuf_s *VR_BroadcastDest (int len);			// WriteDest's MSG_BROADCAST: where a QuakeC write of at most len bytes goes
void VR_BroadcastWritten (struct sizebuf_s *dest);		// ... after it
void VR_BroadcastMessageEnd (void);						// after the engine wrote a whole message to sv.datagram: a boundary
int VR_GoreSoundMutes (int ent, int channel);			// SV_StartSoundPitch: 1 drops it (a choking monster's cry: vr_goresound.cpp)
void VR_SoundLog (int ent, int channel, const char *sample, int volume, int dropped); // SV_StartSoundPitch: vr_debug_sound_log's line (vr_server.cpp; dropped: 0 sent, 1 not precached, 2 datagram full, 3 muted)
int VR_SoundLoopNote (int ent, int channel, int num);	// SV_StartSoundPitch: 1 sends it reliably (a looping sound's end: vr_server.cpp)
void VR_SoundLoopsFreed (edict_t *ed);					// ED_Free: the loops still playing on it stopped (vr_server.cpp)
int VR_BroadcastSendable (int before, int room);		// SV_SendClientDatagram: how much of sv.datagram fits in a datagram with room bytes left (before: its bytes so far)
void VR_NoteClientSight (const edict_t *clent, const byte *pvs, const float *eye);	// SV_WriteEntitiesToClient: his fat PVS and eye, for his broadcast's culling (B13b)
void VR_WriteBroadcast (struct sizebuf_s *msg, int local, const edict_t *clent);	// SV_SendClientDatagram: the broadcast, a remote client's culled by his sight (vr_net_cullbroadcast)
void VR_ReliableSent (void);								// SV_SendClientMessages, before sv.reliable_datagram goes to the clients
// (mpoverflow) A client's reliable stream backed up (no acknowledgement from him for a while: a Quest paused or loading a
// map, a Wi-Fi stall) past half its 64000 B goes on to a backlog of whole frames' messages, sent on in parts of at most
// MAX_MSGLEN as he acknowledges (it overflowed: SZ_GetSpace, the client dropped). vr_server.cpp.
int VR_ReliableBacklog (struct client_s *client, int maysend); // SV_SendClientMessages, each client at the frame's end: 1 handled (its send done here, or held), 0 the engine's own path
void VR_ReliableOverflowed (struct client_s *client);	// SV_SendClientMessages: his stream overflowed: why printed, and told to him, before he is dropped
int VR_ReliableBacklogBytes (int slot);					// bytes waiting in that client's backlog
void VR_ForwardToServer (const char *text);				// Cmd_ForwardToServer: a typed command onto cls.message, or held for a later frame when it is full (vr_client.cpp)
void VR_FlushHeldCommands (void);						// CL_SendCmd, before the reliable message goes: held commands that now fit
void VR_ClientReliableStats (void);						// vr_net_stats: the client's own reliable stream (its peak, the commands held)
// (mpoverflow) CL_SendMove's buffer: a VR player's whole move (no base acknowledged: after a stall) with its repeats
// outgrew its 1024 B. The moves keep to about 1 KB by cutting their older repeats (netmove::writeMoves), a lone whole
// move may take more, up to this; the voice frames after them still keep to 1024 B.
#define QVR_MOVE_BUFFER	4096

// Server physics (sv_phys.c, sv_user.c, world.c).
int VR_RunThink2 (struct edict_s *ent);				// start of SV_RunThink: 0 if the entity was freed
int VR_ThinkSpreadDefer (struct edict_s *ent);			// SV_RunThink, its think due: 1 to leave it for the next frame (vr_think_spread)
void VR_ThinkSpreadRan (struct edict_s *ent, double statements);	// SV_RunThink, after the think (vr_think_spread_stats)
void VR_ThinkSpreadStats (void);				// vr_think_spread_stats [reset]
void VR_ClientPreMove (struct edict_s *ent);			// SV_Physics_Client: hand and weapon touches
void VR_FoeGrabPreThink (struct edict_s *ent);			// SV_Physics_Client, after VR_ClimbPreThink: holds on enemies taken and let go (vr_foegrab.cpp)
void VR_ClimbPreThink (struct edict_s *ent);			// SV_Physics_Client, before PlayerPreThink: ledge holds taken and let go (vr_climb.cpp)
int VR_PortalLerpFrom (const float older[3], const float newer[3], float from[3], float *yaw); // CL_RelinkEntities: 1 when
							// the older place carried through a teleporter (from; the gate's yaw) lands by the newer
int VR_ClientSpecialMove (struct edict_s *ent);		// SV_Physics_Client, before the move: 1 teleported, hung or mantled instead (to the post-think), -1 freed
int VR_ClimbHangsFrom (struct edict_s *check, struct edict_s *pusher);	// SV_PushMove: nonzero for a player hanging from (or mantling onto) the pusher: it rides it
int VR_ClimbCarryBlocked (struct edict_s *check, struct edict_s *pusher, const float *from, const float *move); // SV_PushMove: its ride stopped short: nonzero blocks the pusher (vr_climb_mover_crush), else it lets go
void VR_ClimbCarried (struct edict_s *pusher, const float *move);	// SV_PushMove, moved: the holds on it moved with it
void VR_ClientRoomscaleMove (struct edict_s *ent);		// SV_Physics_Client, after the move
void VR_UnstickMonster (struct edict_s *ent);			// SV_Physics_Step: a monster inside the map, not moving, for a while: to the nearest free spot (vr_unstick_monsters; vr_unstick.cpp)
int VR_Unstick (struct edict_s *ent);				// SV_CheckStuck, found in solid: nonzero if moved to the nearest free spot (vr_unstick; vr_unstick.cpp)
void VR_WalkMoveDebug (struct edict_s *ent, const char *what, const trace_t *trace); // SV_WalkMove, SV_FlyMove: the first player's move printed (vr_debug_walkmove; vr_unstick.cpp)
void VR_BeforePlayerPostThink (struct edict_s *ent);	// SV_Physics_Client, before PlayerPostThink
void VR_AfterPlayerPostThink (struct edict_s *ent);	// and after it
float *VR_MoveAngles (struct edict_s *ent, float *fallback); // angles steering walk/swim moves
int VR_NoclipAngles (struct edict_s *ent, float *out); // SV_NoclipMove: a headset's: the head's yaw, level (vr_cheats.cpp); 0: Quake's .v_angle
float VR_WaterStickScale (struct edict_s *ent, int swimming); // SV_ClientThink, before SV_WaterMove / SV_AirMove: the stick's speed in water
float VR_CarryMoveScale (struct edict_s *ent); // solid held props: mass/bulk stick locomotion fraction
float VR_CrouchSpeedMax (struct edict_s *ent, float maxspeed); // SV_AirMove: crouched, slower (vr_crouch_speed; vr_hull.cpp)
int VR_SlideStepUp (struct edict_s *ent); // SV_WalkMove: nonzero while a slide is on the ground (flatscreen or vr_slide; vr_slide.cpp): a step it meets is climbed on every move (Quake's "don't stair up while jumping" took FL_ONGROUND, off every other move at a slide's speed, and the step's face stopped the slide)
int VR_SlideMove (struct edict_s *ent, int onground, const float *wishdir, float wishspeed, float *velocity); // SV_AirMove: a slide (vr_flat_slide flatscreen, vr_slide a headset; vr_slide.cpp): nonzero when it moved him on the ground this frame (no friction, no walk)
int VR_LeanHitBoxes (struct edict_s *touch, float (*boxes)[6]); // SV_MoveRun: a flat-screen player's leant upper body (vr_flat_lean_hit; vr_flatmove.cpp), world boxes (mins, maxs) out of his own box; their count (0: none)
float VR_FlatCrouchSwim (void); // CL_BaseMove: flat play's crouch keys held in water swim down too (vr_flat_crouch_swim; vr_flatplay.cpp): 1, else 0
int VR_FlatKeyOwned (int key); // Key_Event: a key flatscreen play reads itself (vr_flatmove.cpp): its bind does not run while the mode runs
// The flat keys (vr_flat_key_*; vr_flatmove.cpp), Options > Controls' "Quake VR (flat screen)" group (menu.c): index i in the
// menu's order, each with VR_FLATKEY_SLOTS keys (slot 0, 1). Get: a slot's key (-1 none); Set: a slot's key, -1 clears it (the
// slots stay packed); For: the flat key on `key` other than `skip` (-1 none).
#define VR_FLATKEY_SLOTS 2 // (the keyboard's: flatplay::keySlots less the gamepad's button, which these leave as it is; padflat)
int VR_FlatKeyCount (void);
const char *VR_FlatKeyLabel (int i);
const char *VR_FlatKeyCvarName (int i);
int VR_FlatKeyGet (int i, int slot);
void VR_FlatKeySet (int i, int slot, int key);
int VR_FlatKeyFor (int key, int skip);
void VR_FlatKeysReset (void); // every flat key back to its default
int VR_FlatStickCursor (float x, float y, float dt); // IN_JoyMove: 1 the right stick is flatscreen play's open holster menu's or weapon wheel's cursor (padflat): the view does not turn
int VR_MenuPadStick (float x, float y, float dt); // IN_Commands in a menu: 1 the left stick moved the menu's gamepad cursor (vr_pad_cursor; vr_menuui.cpp): no emulated arrow keys
int VR_MenuPadKey (int key, int down); // IN_JoyKeyEvent: the key a gamepad button sends (in a menu A: the left mouse button while the cursor shows, its release too; -1 none); the d-pad hides the cursor
void VR_MenuPadHide (void); // the mouse moved or a key was pressed in a menu: the gamepad cursor hidden
void M_Menu_Keys_At (const char *row); // menu.c: Options > Controls with the cursor on a row (a command, a name, a vr_flat_key_* cvar): the VR menu's Flat Keys button
int VR_FlatToolgunMouse (int dx, int dy); // IN_MouseMotion: 1 the mouse is flatscreen play's toolgun's (its panel's cursor, its adjust key held; vr_flatplay.cpp): the view does not turn
int VR_FlatToolgunEscape (void); // Key_Event's Esc in the game: 1 it closed flatscreen play's toolgun panel (no menu)
void VR_FlatMoveScale (float *forwardmove, float *sidemove); // CL_BaseMove: leaning, the move keys slower (vr_flat_lean_speed; vr_flatmove.cpp)
float VR_FlatBobScale (void); // V_CalcRefdef: Quake's view bob times this (sliding: vr_flat_slide_bob of it; vr_flatplay.cpp)
void VR_FlatViewLean (float *vieworg, float *viewangles); // V_CalcRefdef, after VR_FlatViewDrop: the lean's eye moved sideways and the view rolled (vr_flatmove.cpp)
void VR_FlatThirdPersonView (float *vieworg, float *viewangles, float bob); // V_CalcRefdef, after VR_FlatViewLean: the over-the-shoulder camera (vr_flat_tp; vr_flattp.cpp); the view untouched with it off and outside flatscreen play
int VR_FlatLookTurn (float *right, float *down); // IN_MouseMove, IN_JoyMove, IN_GyroMove: the look's turn (degrees: right, down) along the screen as last seen rolled (vr_flat_lean_mouse; vr_flatmove.cpp); 0 left as it was (no roll, not the mode)
float VR_StaminaSpeedScale (struct edict_s *ent);	// SV_AirMove: tired, times the most walking speed (sv_maxspeed; vr_stamina_speed)
float VR_HeavyMoveScale (struct edict_s *ent);		// SV_AirMove: holding the hammer or the mace, times it (vr_admelee_heavy_speed)
void VR_CloseQuartersMove (struct edict_s *ent, float *wishvel); // SV_AirMove, walking: near a live enemy, the move straight at it slowed (vr_closequarters.cpp)
void VR_AfterWaterMove (struct edict_s *ent, float forwardmove, float sidemove, float upmove); // after SV_WaterMove: swimming strokes (the stick steering them)
void VR_AfterCrawlMove (struct edict_s *ent, float forwardmove, float sidemove); // after SV_AirMove: lying down, the arms' crawl (vr_prone_crawl) and the stick's share of it
void VR_GroundPlaneMet (struct edict_s *ent, const float *normal); // SV_FlyMove, SV_WalkMove: a player met walkable floor (vr_slope_walk)
void VR_GroundGravity (struct edict_s *ent, const float *before); // SV_Physics_Client, gravity added: on a walkable slope, only its part into the slope (vr_slope_walk)
float VR_StepSize (float fallback);					// SV_WalkMove step height
void VR_OnWaterLevelChange (struct edict_s *ent, float oldwaterlevel); // end of SV_CheckWater
int VR_AllowWaterSplash (struct edict_s *ent);			// SV_CheckWaterTransition splash sounds
int VR_TouchLinks (struct edict_s *ent);				// start of SV_TouchLinks: nonzero if handled
int VR_ExpandAbsBox (struct edict_s *ent);				// SV_LinkEdict: nonzero if it set the abs box
float VR_MissileExtent (float fallback);				// SV_Move MOVE_MISSILE box extent
// Portal body traces clip the actual box to one halfspace; they do not skip entire brushes.
int VR_PortalBodyMove(struct edict_s* ent, const float* start, const float* mins, const float* maxs,
    const float* end, int type, trace_t* trace);
int VR_HullClipPortal(struct edict_s* ent, const float* start, const float* mins, const float* maxs,
    const float* end, const float* plane, const float* turned, trace_t* trace);
// A player narrower than hull 1 against BSP models (vr_hull_width; vr_hull.cpp, docs/vr-port/HULLS.md).
int VR_HullMoveBox (struct edict_s *passedict, const float *mins, const float *maxs, float *boxmins, float *boxmaxs); // SV_Move: nonzero if its BSP clips use this box
int VR_HullOverDropoff (struct edict_s *ent, const float *origin, const float *vel, float speed); // SV_UserFriction's ledge test: nonzero if the floor drops away ahead (vr_hull_edge_probe: from the narrow box's leading edge; a point in solid has floor)
int VR_HullClipBSP (struct edict_s *ent, const float *start, const float *boxmins, const float *boxmaxs, const float *end,
	trace_t *trace);								// SV_ClipMoveToEntity for SOLID_BSP: nonzero if it traced (else the hull)
int VR_HullEntBox (struct edict_s *passedict, const float *mins, const float *maxs, float *boxmins, float *boxmaxs); // SV_Move: nonzero if the player's box meets other entities' boxes narrowed (vr_hull_ent_width)
int VR_MonsterAvoidsField (struct edict_s *ent, const float *from, const float *to); // SV_movestep: a monster's step nearer a hurting field (QC .vr_monster_avoid; vr_hull.cpp): nonzero refuses it
int VR_MonsterShaftStep (struct edict_s *ent, const float *from, const float *to); // SV_movestep: a monster's step into (or deeper into) a raised lift's shaft with no reason there (vr_navshaft.cpp, vr_shaft): nonzero refuses it
float VR_MonsterShaftOut (struct edict_s *ent); // SV_MoveToGoal: the yaw a monster on the ground walks out of a raised lift's shaft by (no reason there, or it blocked the lift), -1 none (vr_navshaft.cpp)
int VR_HullFootprint (struct edict_s *ent, float *absmins, float *absmaxs); // SV_CheckBottom: a monster's corners narrowed to its width (vr_mhull_ledges): nonzero if narrowed
int VR_HullTouchBox (struct edict_s *touch, struct edict_s *mover, float *boxmins, float *boxmaxs); // a player's box, narrowed, as a body moving into it meets it: nonzero if narrowed
float VR_HullTouchTop (struct edict_s *ent); // SV_TouchLinks: the top triggers meet (lying down: the lying box's; else absmax)
float VR_HullWaistZ (struct edict_s *ent); // SV_CheckWater's middle point's height (lying down: the lying box's middle)
int VR_HullHitBox (struct edict_s *touch, float *boxmins, float *boxmaxs, int projectile); // ... and as a shot or missile meets it (vr_hull_hit_width; a bullet or missile, `projectile`: to his head, vr_hull_hit_head): nonzero if changed
// A player's body against monsters' (vr_bodycontact.cpp; archive/ROUND22.md, "Closer to enemies").
int VR_BodyContactHull (struct edict_s *mover, struct edict_s *touch, const float *mins, const float *maxs,
	float *hullmins, float *hullmaxs); // SV_ClipMoveToBoxEntityQVR, a body's move (its own box): nonzero if a player's and a monster's, the hull they meet with filled in (each box's level sides in by vr_body_monster_inset)
int VR_BodyContactLetsOut (struct edict_s *mover, struct edict_s *touch, const float *hullmins, const float *hullmaxs,
	const float *start, const float *end); // ... a move starting in that hull (start, end: from touch's origin): nonzero if it passes (the mover is in it already and the move never goes deeper)
int VR_BodyContactPasses (struct edict_s *mover, struct edict_s *touch, const float *mins, const float *maxs); // SV_ClipToLinks, a body's move (its own box): nonzero if a player and an enemy his hand holds (vr_foegrab_step_in): they don't meet
// Precise hit detection (vr_hitmodel.cpp): monsters' models, not their boxes, for moves with MOVE_HITMODEL (world.h).
float VR_HitModelTolerance (int type);				// SV_Move: the tolerance of the move's class; -1: not precise (the option off)
int VR_HitModelTarget (struct edict_s *ent);			// SV_ClipToLinks: nonzero if its model is what is hit
int VR_HitModelClip (struct edict_s *ent, const float *start, const float *mins, const float *maxs, const float *end, int type,
	float tolerance, float maxfraction, trace_t *trace);	// nonzero: hit (trace filled); zero: the move goes through its box
int VR_HitModelMoveFlags (struct edict_s *ent);		// SV_PushEntity: the flags a projectile's move adds
#define VR_SHOT_TARGET_REACH 16	// units: the most a shot target's cube reaches from its middle (.vr_shot_radius; SV_Move grows a shot's box by it)
int VR_ShotTargetClip (struct edict_s *mover, struct edict_s *touch, const float *start, const float *mins, const float *maxs,
	const float *end, int type, trace_t *trace);	// SV_ClipToLinks: a shot or missile (type: SV_Move's, with its flags) against a grenade shots set off (.vr_shot_radius): -1 not one (Quake's rules), 0 passes it, 1 met (trace filled)
int VR_PlayerShotClip (struct edict_s *touch, const float *start, const float *mins, const float *maxs, const float *end,
	int hittype, float hitmodel, int hitgibs, trace_t *trace);	// SV_ClipToLinks: a shot, missile or thrown thing against another player's body as drawn (vr_playerhit.cpp): -1 his box decides, 0 missed, 1 met (trace filled)
int VR_ChainShotClip (const float *start, const float *mins, const float *maxs, const float *end, struct edict_s *pass,
	trace_t *trace);	// SV_Move (ropes8c): a gun's shot, a melee blow or a missile against the chains' links (vr_climbrope.cpp): 1 met before trace's fraction (trace filled, its ent the chain), 0 not
int VR_PoleSolidLedge (struct edict_s *touch, struct edict_s *mover, const trace_t *trace);	// SV_ClipToLinks (ropes11): nonzero if player mover's move met pole box `touch` on a ledge of a steep pole's box staircase: passed (vr_climbrope.cpp solidLedge)
int VR_PoleSolidPasses (struct edict_s *touch, struct edict_s *mover);	// SV_ClipToLinks (ropes8d): nonzero if player `mover` is let through pole box `touch` (a climber on it: vr_climbrope.cpp passSolids)

// Client effects (r_part.c): Quake VR's particles in place of Quake's (nonzero if they took it).
int VR_RunParticleEffect (const float *org, const float *dir, int color, int count);	// impacts, blood (svc_particle)
int VR_ParticleExplosion (const float *org);										// TE_EXPLOSION
int VR_ParticleExplosion2 (const float *org, int colorStart, int colorLength);	// TE_EXPLOSION2
int VR_BlobExplosion (const float *org);											// TE_TAREXPLOSION
int VR_LavaSplash (const float *org);												// TE_LAVASPLASH
int VR_TeleportSplash (const float *org);											// TE_TELEPORT
int VR_EntityTrail (int ent, int type);											// CL_RocketTrail: rockets, lava balls, grenades, blood, scrag/knight/vore trails (R_RocketTrail's types)

// Client view (view.c): runs on the main thread, before the renderer.
void VR_SetupViewEntities (void);						// V_RenderView, before R_RenderView
void VR_AddMpAvatars (void);							// V_RenderView, after VR_SetupViewEntities: the other players' hands and weapons (vr_mpavatar.cpp)
int VR_BloodActive (void); // peripheral feedback; independent of screen tints
void VR_BloodBind (void); // uniforms 2..4 in viewblend/warpscale
void VR_OnDamage (int armor, int blood, const float *from);	// V_ParseDamage: a hit knocks the drawn hands, the controllers buzz (vr_painknock.cpp)
void VR_FlatHitDraw (void);							// SCR_UpdateScreen: flatscreen play's marks round the crosshair toward where hits came from (vr_flathit.cpp)
void VR_CoopMarkersDraw (void);						// the seat's 2D pass, flatscreen: the other players' markers over its view (vr_coopmarkers.cpp)
void VR_PermanentLabelsDraw (void);					// the seat's 2D pass, flatscreen: the toolgun's permanent entities' labels (vr_permanent.cpp)

// Console (console.c).
int VR_NotifyOnWrist (void);							// Con_DrawNotify: nonzero to leave the notify lines to the wrist gadget's log
int VR_GameLineOnWrist (const char *text, int length);	// Con_DrawNotify: a server's line: nonzero to leave it to the hologram (vr_messages_hologram_only)
int VR_ConsoleLogLine (const char *text, int length, int server);	// Con_DrawNotify: nonzero to leave a line to the console (vr_hud_console_log 0: not a game message)
void VR_NotifyLogInfo (void);						// vr_notify_info: prints the wrist gadget's log lines

// Screen (gl_screen.c).
const char *VR_ExpandMessageTokens (const char *text);	// SCR_CenterPrint: the text with its {flat} wording and {key:} binds resolved (vr_msgtokens.cpp); `text` itself when it has none, else valid until the next call
void VR_GameCenterPrint (const char *str);				// SCR_CenterPrint: a centre print, for the wrist gadget's hologram (vr_gadget.cpp)
int VR_CenterPrintOnWrist (void);						// SCR_CheckDrawCenterString: nonzero while that hologram shows it (not in view)
int VR_CenterPrintInView (const char *text, float alpha);	// SCR_CheckDrawCenterString: nonzero when the headset shows it on its head-following panel in the visor popup's style (vr_panel.cpp, vr_center_panel), not on the 2D canvas
int VR_CenterPrintOnVisor (const char *text, float alpha);	// SCR_CheckDrawCenterString: nonzero when flatscreen play's visor shows it in its popup (vr_visor.cpp)

// Sound (cl_parse.c).
int VR_GameSound (int entnum, struct sfx_s *sfx);		// CL_ParseStartSoundPacket: nonzero when the wrist gadget plays it instead (its notification)

// Menu (menu.c).
void VR_Menu_Open (void);								// Options (the merged Options: the VR menu's root page; menu.c M_Menu_Options_f)
int M_Options_IdOf (const char *id);					// menu.c (menumerge): Ironwail's option "OPT_GAMMA"'s number, -1 none
const char *M_Options_Name (int id);					// menu.c: its label in Ironwail's Options
int M_Options_Value (int id, char *buf, int size, float *frac);	// menu.c: its value as drawn: 0 text, 1 bar (*frac), 2 switch
void M_Options_Adjust (int id, int dir);				// menu.c: left (-1) or right (+1) on it
qboolean M_SetSliderValue (int option, float f);		// menu.c: a bar's option set from where on the bar (0..1): the mouse's drag
qboolean M_Options_Opens (int id);						// menu.c: it opens a screen or does something (enter: M_Options_Enter)
void M_Options_Enter (int id);							// menu.c: enter on it
qboolean M_Options_Enabled (int id);					// menu.c: it can be changed now (not a seat 2-4's machine setting...)
int M_Options_Cvars (int id, cvar_t **out, int max);	// menu.c (ironwailrows): the settings its row changes, its own first (0: a screen, an action)
void VR_Menu_OpenFromMain (int advanced);				// the main menu's VR Settings (advanced: Advanced Settings) row: Back returns there
void VR_NavJump (int state);							// a jump to Ironwail's menu `state` (Levels: Play Custom Map, the corner's): Back from it returns here
void VR_NavEntered (int state, int previous);			// M_Menu_Maps_f: opened by a jump or by Back (kept), else from its own way in
int VR_NavBack (int state);								// its Back: nonzero if it went back where the jump came from
void VR_ScreenOpened (int state);						// one of Ironwail's screens or the bind setup opening (m_state still its opener): Back returns there
int VR_MenuMouseOnButtons (float x, float y);			// M_Mousemove: the spot (menu x, y) on one of the corner's buttons (the menu's rows left alone)
void VR_StartTutorial (void);							// the main menu's VR Tutorial, confirmed: as the Play page's Tutorial (its map's command queued)
void VR_StartHub (void);								// the main menu's VR Hub, confirmed: as the Play page's VR Hub (vr_campaign_hub: vrstart)
void VR_OpenMapLibrary (void);							// Single Player > Map Library: the map browser page (vr_menu_maps.inc)
void VR_RunSetupNewGame (void);							// Single Player > New Game: the Run Setup screen, its Start then M_NewGameStart (vr_menu_runsetup.inc)
void VR_RunSetupLevel (const char *map);					// the Levels list (menu.c): the Run Setup screen for that map, its Start then M_LevelStart
void M_LevelStart (const char *map, int skill);				// menu.c: a fresh start of a map (skill -1: left as it is: the map's own halls choose), the Run Setup screen's Start
void M_NewGameStart (void);								// menu.c: the new game itself (map start), the Run Setup screen's Start
int VR_RunIronman (void);								// the run's Ironman is on (vr_runsetup.cpp): no saving, the menus' Save greyed, no autosaves
int VR_CoopPickSlot (const char *name, const char *key, int islocal);	// SV_CheckForNewClients: the slot a new player takes (-1: the first free; the host's own: 0; vr_coopsave.cpp)
void VR_CoopNoteLeave (int slot);					// SV_DropClient (B15): a player leaving a coop game in progress: what he has kept for his return by name
void VR_CoopRejoinParms (int slot, const char *name, const char *key);	// SV_ConnectClient, a new player: one back by name and game key gets his level-start parms (a respawn's)
void VR_CoopRejoinSpawn (int slot);					// Host_Spawn_f, the parms in the globals: one back by name gets what he had when he left
void VR_CoopLevelChangeParms (void);				// SV_SaveSpawnparms (a level change): each leaver's level-start parms what he carries into it
void VR_CoopNoteBots (void);						// SV_SaveSpawnparms (MP bots): a coop game's bots at a level change: what each has kept by name, as a leaver's
int VR_CoopBotParms (int slot, const char *name);	// QC botcarryparms (FrikBot's BotConnect, after SetNewParms): a bot of that name kept so -> what it had in the parm globals (1)
void VR_CoopForgetLeavers (void);					// Host_ShutdownServer: the leavers' things forgotten (a new game or a load)
int VR_ServerIntermission (void);					// Host_Savegame_f: the server's QC is in its intermission (intermission_running; vr_progs.cpp)
int VR_ArenaNoSave (void);								// in Arena Mode (vrarena): no saving of any kind
int VR_RunIronmanRefusesSave (void);					// Host_Savegame_f: 1 when Ironman refuses it (said on the console and the screen)
void VR_Menu_Draw (void);								// M_Draw, m_vr
// Several menu panels (vr_menu.cpp; MULTI_MENU.md): M_Draw draws the first panel's menu (the 2D layer's canvas) whichever
// is focused, the others drawn into their own canvases (vr_panel.cpp, M_DrawPanel). Select: the instance to restore
// (-1: none, the one drawn is the focused); Restore: nonzero when it switched back (the menu's bounds laid out again).
int VR_MenuDrawSelect (void);
int VR_MenuDrawRestore (int was);
void VR_Menu_Key (int key, int repeat);				// M_Keydown, m_vr (repeat: the key's auto-repeat)
void VR_Menu_Mousemove (float cx, float cy);			// M_Mousemove, m_vr
void VR_Menu_Char (int key);							// M_Charinput, m_vr: a typed character (the Search page's box)
int VR_Menu_TextEntry (void);							// M_TextEntry, m_vr: a textmode_t (the Search page takes typing)
// The Controller Bindings screen (vr_bindsetup.cpp, m_bindsetup). VR_BindSetup_Open: Options > Controller Bindings, the
// VR menu's Controls, the main menu's Setup Bindings for a controller (the keyboard: Options > Controls).
void VR_BindSetup_Open (void);
void VR_BindSetup_Draw (void);
void VR_BindSetup_Key (int key);
void VR_BindSetup_Char (int key);
int VR_BindSetup_TextEntry (void);						// the action list is open: typing searches it
int IN_GetGamepadSdlType (void);						// in_sdl.c: SDL's type of the gamepad in use (-1: none)
int IN_GamepadLastUsed (void);							// in_sdl.c: a gamepad connected and the device last used
// The VR menu style's widgets (vr_menuui.cpp): nonzero if they drew it in place of Quake's.
int VR_MenuDrawSlider (int x, int y, float range, float marker, const char *desc); // M_DrawSliderWithMarkers (marker < 0: none)
void VR_MenuPanelInFront (void);						// the death menu opening: the menu panel in front of the head (not where a hand left it)
int VR_MenuDrawCheckbox (int x, int y, int on);			// M_DrawCheckbox: a switch
void VR_MenuScrollbarState (int state, int trackTop, int trackBottom); // the next scrollbar thumb drawn (M_DrawTextBox, width 0): 1 hovered, 2 dragged; its track's top and bottom (menu y)
int VR_MenuDrawTextBox (int x, int y, int width, int lines); // M_DrawTextBox: a panel
int VR_MenuDrawHighlight (int cx, int cy);				// M_DrawArrowCursor: the selected row's highlight; nonzero: no cursor (the corner's buttons have the selection)
int VR_MenuDrawHighlightTo (int cx, int cy, float right);	// as VR_MenuDrawHighlight, the bar ending at right (the level list's short of its scrollbar)
float VR_MenuDrawContinueCard (float x, float yc, const char *title, const char *detail); // M_Main_Draw: Continue's save in a card right of its row (menulayout3); its right end, -1e9 where not drawn (Quake's own two lines then)
void VR_MenuDrawBigHighlight (float x0, float x1, float yc, float half); // Menu Look: a big-letter menu's selected row's soft bar (vr_menu_big_hl)
int VR_MenuWheelRows (int visible);						// the rows a wheel notch scrolls a list with a scroll bar (vr_menu_wheel_scroll; 0: off)
float VR_MenuMainGap (void);								// Menu Look: the main menu's groups' gap over Quake's (vr_menu_main_gap)
int VR_MenuDrawButton (int x0, int x1, int y, int selected);	// M_Confirm's buttons (x0..x1 across, the label's row y): the VR menu style's; nonzero if drawn
// The corner's buttons (vr_menuui.cpp): "Back to game" closing the menu from any page, which reopens
// there; "Advanced Settings" and "Levels" jumping to those from any page.
void VR_MenuDrawStatus (void);							// M_Draw, last: the status box (vr_menu_status) in the top right corner
void VR_MenuDrawOverlay (void);							// M_Draw, after the menu: the buttons
// The flat screen's VR menu layout (vr_menu_flat_vr_style; vr_menuui.cpp, FlatPanel): the menu canvas in a panel of the window.
int VR_MenuFlatViewport (int *x, int *y, int *w, int *h);	// GL_SetCanvas, Draw_SetClipRect, M_Mousemove: nonzero while it is shown, its rect in the window's pixels (x, y its top left, from glx, gly's top)
int VR_MenuFlatMouse (int screenx, int screeny);		// M_Mousemove, first: the window's mouse seen; nonzero if it took the move (a corner of the panel dragged)
void VR_MenuDrawFlatPanel (void);						// M_Draw, before the page: the panel's background
void VR_MenuDrawFlatFrame (void);						// M_Draw, last: the panel's frame and corner handles, on the window (CANVAS_DEFAULT, out of the panel's viewport)
int VR_MenuHidesPlaque (void);							// M_DrawTransPic: the options pages' vertical Quake plaque left out (the VR menu style)
// The menus' branding (vr_menubrand.cpp): the Quake VR banner in place of Quake's plaque, and their browns turned red.
int VR_MenuDrawBanner (int x, int y);					// M_DrawPlaque: the banner where the plaque's top left would be; nonzero if drawn (0: no image, draw the plaque)
int VR_MenuBannerExtent (int x, float *left, float *right); // M_Main_Draw: where M_DrawPlaque (x, y) puts the banner (or the plaque) across (menu x); 0 if nothing
void VR_MenuDrawBannerColumn (void);					// M_Draw, before the page: the VR menu style's banner, in the left column under the corner's buttons
void VR_MenuDrawColumn (void);							// M_Draw, before the page: the VR menu style's content column (menulayout3: a subtle panel round the menu's contents)
void VR_MenuBrandPreload (void);					// Host_Init, after Draw_Init: the menus' images (the banner, Ko-fi's logo) loaded, not at the first menu draw
void VR_MenuDrawVersion (void);						// M_Draw, before the page: "Quake VR: UNLEASHED - v1.0" / "by Vittorio Romeo" / a "Support on Ko-fi" link, in a box in the bottom right corner (vr_menu_version)
void VR_MenuRecolor (float *params);					// Draw_SetMenuRecolor: the gui shader's MenuRecolor (vr_menu_recolor; x 0: off)
void VR_HumStudioDraw2D (void);					// SCR_UpdateScreen's 2D pass: the Texture Studio's skin view while it paints (vr_humstudio.cpp)
int VR_WorldUiAttack (int pressed);					// IN_AttackDown/Up: a map's menu panel at the view's middle takes the press as its click (vr_worldui.cpp; 1: eaten)
int VR_ClientOnlyClass (const char *classname);		// ED_LoadFromFile: a map entity only the client reads (func_vr_worldui): freed quietly, no spawn function
int VR_HumStudioAttack (int pressed);					// IN_AttackDown/Up: the Texture Studio's stroke while it paints (vr_humstudio.cpp; 1: eaten)
int VR_MenuKey (int key, int repeat);					// M_Keydown: nonzero if the buttons took the key (a click on one, the sticks' selection on them)
void VR_MenuBounds (int *left, int *top, int *width, int *height);	// M_UpdateBounds: the menus laid out from the canvas's bounds beside the corner's buttons
void VR_MenuSavePositions (void);						// Host_WriteConfigurationToFile: each VR page's selection and scroll into vr_menu_positions
void VR_ConfigMergeOthers (const char *path);			// Host_WriteConfigurationToFile, the game folder's config: another copy's changes in it kept (vr_cvars.cpp)
void VR_ConfigNoteWrite (void);						// Host_WriteConfigurationToFile, the game folder's config: its settings as just written (kept for VR_ConfigWritten)
void VR_ConfigWritten (const char *path);				// and after writing it (in place: not after a failed write)
int VR_ConfigSaves (const struct cvar_s *var);			// Cvar_WriteVariables, an archived cvar: nonzero if the config gets its line (a vr_ one only if changed from its default)
void VR_ServerRulesConfigWrite (int begin);		// around Cvar_WriteVariables: a remote server's rules written as the player's own (vr_serverrules.cpp)
void VR_ServerRulesLeft (void);				// CL_Disconnect: a remote server's rules no longer govern: the player's own back (vr_serverrules.cpp)
void VR_ScenarioConfigWrite (int begin);			// around Cvar_WriteVariables: a test scene's settings written as they were before it (vr_scenario.cpp)
const struct cvar_s *VR_TunableFind (const char *name);	// Cvar_VariableValue/String, a name not found: a tuning constant's stand-in (vr_tunables.inc), or NULL
int VR_TunableSetVar (struct cvar_s *var, const char *value);	// Cvar_SetQuick, a cvar never registered: nonzero if it is a tuning constant's stand-in, now set (a Tunables page row; vr_tunables.cpp)
int VR_TunablesWrite (void);							// Host_WriteConfiguration: tunables.cfg, the tuning constants set off their defaults (a development build); 0 when a write failed
int VR_TunableCommand (void);					// Cmd_ExecuteString, an unknown name: a tuning constant typed bare ("vr_x 0.2" sets, "vr_x" shows); nonzero if it was one
void VR_TunableTabList (const char *partial);	// BuildTabList: the tuning constants matching partial
int VR_RetiredCvar (const char *name);					// Cmd_ExecuteString, an unknown name: nonzero if it is a removed Quake VR setting (a config's stale line, ignored quietly)
const char *VR_CvarAlias (const char *name);			// Cvar_FindVar, a name not found: a renamed setting's new name (vr_carry_throw_inherit: vr_throw_inherit), or NULL
struct cvar_s *VR_CvarStandIn (const char *name);		// Cvar_FindVar, a name not found nor renamed: a data table value's stand-in by its old cvar name (vr_wofs_<key>_NN, vr_prop_<key>_NN: quakevr/data/weapons.txt, props.txt), or NULL
int VR_StandInSet (struct cvar_s *var, const char *value);	// Cvar_SetQuick, a cvar never registered nor a tuning constant's: nonzero if it is a data table value's stand-in, now set
void VR_ConfigWriteTables (FILE *f);					// Cvar_WriteVariables, last: the data tables' values changed from their data files (`vr_wofs_<key>_NN "value"`, `vr_prop_<key>_NN "value"` lines)
int VR_MenuReopen (void);								// M_ToggleMenu_f, opening: nonzero if it reopened the page left
int VR_MenuToggleCloses (void);							// M_ToggleMenu_f, in a menu: nonzero if it closes from this page at once (VR Calibration waiting on Body Calibration's page), not to the main menu first
int VR_MenuRunsGame (void);								// Host_ServerFrame: nonzero if a single player game runs on under the menu (live preview)
int VR_RuntimeMenuPause (void);							// Host_ServerFrame, SV_RunClients: nonzero while the runtime's menu pauses a single player game (vr_xr_unfocused_pause)
int VR_RagtoolHolds (void);								// Host_ServerFrame: nonzero while the ragdoll tool is paused (vr_ragtool.cpp; its single steps run)
int VR_RagtoolView (float *origin, float *angles);		// V_CalcRefdef: the ragdoll tool's orbit camera set over the view (nonzero: set)
void VR_FlatViewDrop (float *vieworg, const float *viewangles);	// V_CalcRefdef: a flatscreen player holding his crouch sees from lower (vr_flatplay.cpp), and from wherever vr_flat_cam_fwd / vr_flat_cam_up / vr_flat_cam_side put his eye -- forward, up and the view's own right, in the frame of the view being drawn; the crosshair's ray that every aiming measurement of the mode uses is taken from this same view (flatplay::crosshairRay), so the gun and the crosshair move with it. His origin, his collision box and his body are not touched. Outside the mode the view is left as it was
void VR_FlatDeathView (float *vieworg, float *viewangles);	// V_CalcRefdef: dead, the view in the ragdoll's head as the headset's (vr_death_view 2, Vomit Mode; flatscreen play only)
void VR_FlatOrbitView (float *vieworg, float *viewangles);	// V_CalcRefdef: vr_flat_orbit, the view off him looking back at his own pose (flatscreen play only)
float VR_FlatPitchClamp (float pitch);					// CL_AccumulateCmd, once the frame's looking has all landed in cl.viewangles: the flatscreen look's window, vr_flat_pitch_up / vr_flat_pitch_down (vr_flatplay.cpp); outside the mode the angle comes back as it was, so plain play and a headset are bounded by cl_maxpitch / cl_minpitch alone
int VR_RagtoolKey (int key, int down);					// Key_Event in the game: nonzero if the ragdoll tool took the key
int VR_ArenaCardsKey (int key, int down);				// Key_Event in the game: nonzero if the Survival Arena's perk cards took the key (1 .. their count)
void VR_RagtoolOverlay (void);							// V_RenderView, after R_RenderView: the debug lines over a flat view while the ragdoll tool runs
int VR_ImGuiEvent (const void *sdlEvent, int quakeKey);	// IN_SendKeyEvents, each SDL event first: nonzero when a flat-screen tool's ImGui took it (vr_imgui.cpp; the game skips it). quakeKey: a key event's game key (-1 none): one bound to a tool's toggle (vr_armourstudio_window) is the game's too
int VR_ImGuiTextMode (void);							// Key_TextEntry in the game: -1 no tool's ImGui; else a textmode_t (SDL's text input on while a tool is open: ImGui's fields get typed chars)
void VR_ImGuiRender (void);								// GL_EndRendering, before the swap: the flat-screen tools' ImGui windows drawn (vr_imgui.cpp)
int VR_RigStudioView (float *origin, float *angles);	// V_CalcRefdef: the Rig Studio's camera over the view (nonzero: set; vr_rigstudio.cpp)
int VR_RigStudioHolds (void);							// Host_ServerFrame: nonzero while the Rig Studio holds the game still (its scene frozen)
int VR_WeaponStudioView (float *origin, float *angles);	// V_CalcRefdef: the Weapon Studio's camera flown out of his eyes over the view, while its window is open (nonzero: set; vr_weaponstudio.cpp). While its camera is `off` -- the default, and what its Close and its reset leave -- the view is left exactly where the engine put it
// The main menu's lettering as a font (vr_bigfont.cpp): its letters cut from id's menu pictures in the pak, rows of text
// 24 pixels high whose small capitals end on row 15.
int VR_BigFont_CanDraw (const char *text);				// M_Main_Draw: nonzero if every letter of `text` is there
int VR_BigFont_Draw (int x, int y, const char *text);	// M_Main_Draw: draws it (its cell's top at y); returns its width
float VR_BigFont_DrawScaled (int x, int y, float scale, const char *text); // as VR_BigFont_Draw, `scale` times the size (the main menu's rows closer than 15); its width
float VR_BigFont_WidthScaled (float scale, const char *text); // M_Main_Draw: the width VR_BigFont_DrawScaled would draw it (nothing drawn)
int VR_BigFont_DrawPicture (int x, int y, const char *name); // M_DrawRowsPic: the picture of menu rows `name` in the Menu > Fonts style, placed as Draw_Pic would; 0: not drawn (draw it as it is)
// The 2D font restyled (vr_fontstyle.cpp; Menu > Fonts): upscaled 4x and drawn smooth, outlined and shadowed.
void VR_FontStyle_Rebuild (void);						// Draw_LoadPics: conchars (char_texture_data) and the text box restyled again
gltexture_t *VR_FontStyle_Chars (gltexture_t *conchars); // the restyled font to draw for char_texture `conchars`, or NULL (draw it)
int VR_FontStyle_CharCell (gltexture_t *font, int num, float *s, float *t, float *size, float *grow); // character num in it: s, t, size (texture coordinates of the square to draw), grow (the quad that much bigger round the glyph each side, over its size); 1: its outline and shadow, 3: with an outline of its own
qpic_t *VR_FontStyle_Pic (const char *name, qpic_t *pic); // M_DrawTextBox: the restyled piece `name` (gfx/box_*.lmp), or `pic`

// Hardcoded limits (vr_limits.cpp, the vr_limits command): a limit whose overflow used to be silent is counted, and warned
// about once a session.
enum
{
	QVR_LIMIT_TEMPENTS,	// CL_NewTempEntity: MAX_TEMP_ENTITIES full, the entity not drawn
	QVR_LIMIT_DLIGHTS,	// CL_AllocDlight: MAX_DLIGHTS full, the first light taken over
	QVR_LIMIT_PACKET,	// SV_WriteEntitiesToClient: the datagram full, the farther entities not sent this frame
	QVR_LIMIT_COUNT
};
void VR_LimitHit (int limit);
// SV_WriteEntitiesToClient: a client's entity kept from the other clients (a dead player whose ragdoll body lies there,
// vr_deathview.cpp).
int VR_SV_HiddenFromOthers (edict_t *ent);
// SV_WriteEntitiesToClient: an entity sent to every client wherever it stands, past the PVS (one of a Survival Arena
// wave's last foes, outlined through walls: vr_arenaxray.cpp).
int VR_SV_SendPastPVS (edict_t *ent);
// SV_WriteEntitiesToClient: the entities sent to `clent` this frame of those in its sight, their bytes, the datagram's
// room (vr_net_stats, vr_server.cpp).
void VR_NetStatsEntities (edict_t *clent, int sent, int insight, int bytes, int maxsize);

// Spatial audio (vr_audio.cpp: Steam Audio's HRTF, occlusion and reverb, Doppler, the near field, the hands' sounds),
// over Quake's mixer (snd_dma.c, snd_mix.c). Each does nothing with vr_snd_spatial 0, outside VR, or without phonon.dll,
// except the listener (the head, in VR) and the hands' and moving sounds (VR_SndSpatialize).
void VR_SndListener (float *origin, float *forward, float *right, float *up);	// S_Update: the listener (in VR, the head)
int VR_SndSpatialize (channel_t *ch);				// start of SND_Spatialize: nonzero if it set the volumes (a hand's sound); moves a sound following its entity
int VR_SndHandOf (const channel_t *ch, float *hand);	// snd_show 2: the hand (0 main, 1 off; -1 not a hand's) a channel plays from, `hand` its place
void VR_SndStarted (channel_t *ch);					// end of S_StartSound: a new sound on the channel
int VR_SndShot (int entnum, int entchannel, sfx_t *sfx, const float *origin, float *fvol, float attenuation, float *pitch); // start of S_StartSound: a gun's shot varied and its layers started, an empty gun's click (vr_gunsfx.cpp); 0: not played
void VR_SndStopAll (void);							// S_StopAllSounds, the channels cleared: every voice let go (none left on a cleared channel)
int VR_SndHoldsSfx (const sfx_t *sfx);				// S_ForgetGameSounds: nonzero: the game-time render still plays it (kept)
void VR_SndRebase (int delta);						// S_RebaseSoundTime: paintedtime moved back by delta (its wrap): the voices' carried render with it
int VR_SndKeepStatics (void);						// S_Update: nonzero: the static sounds of one sample not combined (each has its place)
int VR_SndMixEnd (int painted, int endtime);		// S_Update_ (its paintedtime): the mix-ahead's end, rounded down to whole frames of the voices
void VR_SndPaint (portable_samplepair_t *buffer, int start, int end);	// S_PaintChannels, each chunk: the voices' mix added
int VR_SndOwns (const channel_t *ch);				// S_PaintChannels: nonzero for a channel a voice renders (Quake skips it)
int VR_VoicechatChannel (const channel_t *ch);		// S_PaintChannels: 1 a voice chat speaker's sound (painted apart, round Quake's 11 kHz lowpass: voicemic2)
void VR_SndBus (portable_samplepair_t *buffer, int count);		// S_PaintChannels, the effects' sum: clipped (wider with vr_snd_limiter), then halved
void VR_SndLimit (portable_samplepair_t *buffer, int count);		// S_PaintChannels, the whole mix before the transfer: vr_snd_limiter
void VR_SndCapture (const portable_samplepair_t *buffer, int count);	// S_PaintChannels, before the transfer: vr_snd_capture's recording
int VR_DeskAudioMode (void);						// S_Update: mixedseats: the desk player's sound (vr_deskaudio.cpp): 0 none, 1 shared with the headset's output, 2 his own output
float VR_DeskAudioLevel (void);						// S_Update, shared: the desk listener's share (vr_coop_flatseat_audio_level)
void VR_DeskAudioOut (const portable_samplepair_t *buffer, int count);	// S_PaintChannels, mode 2: the desk mix's chunk (8.8 fixed point, as the paint buffer) to his output
void VR_SndShadow (int count);						// S_PaintChannels, each chunk before the music: the game-time render's share of it (vr_timescale_wav, vr_snd_capture_game)
void VR_SndGameMix (const portable_samplepair_t *buffer, int count);	// the game-time render's samples: its limiter, vr_snd_capture_game, the WAV
byte *VR_SndMemory (const char *name, int *size);	// S_LoadSound, no file of `name`: a WAV file made in memory (VR_HeapMalloc'd; the wrist gadget's Doom's sounds, "doom/..."), or NULL
byte *VR_SndLayered (const char *name, int *size);	// S_LoadSound, no file of `name`: a WAV file layered in memory from Quake's own sounds (vr_audio.cpp layeredSounds; VR_HeapMalloc'd: the plasma gun's, the revolver's shots), or NULL
short *VR_SndVoice (const char *name, const byte *pcm, int width, int samples, int rate, int loopstart, int outrate, int *outsamples, int *outloop); // S_LoadSound: one of the player's voice sounds with vr_voice 1, made feminine (vr_voice.cpp): its 16-bit samples at `outrate` (VR_HeapMalloc'd), or NULL (as it is)
const char *VR_SndDerived (const char *name, float *rate);	// S_LoadSound, no file of `name`: the Quake sound it is made from, played at `rate` (slower: lower), or NULL
int VR_SndFullBand (void);							// vr_snd_fullband: 0 Quake's 11 kHz lowpass on every sound, 1 not on the voices, 2 on none (Quake's channels painted from the band-limited copy)
void VR_SndBypass (portable_samplepair_t *buffer, int count);	// S_PaintChannels, after Quake's lowpass: the voices held out of it (vr_snd_fullband) added, halved as VR_SndBus
void VR_SndAddVoices (portable_samplepair_t *buffer, const portable_samplepair_t *voices, int count); // S_PaintChannels, after Quake's lowpass: voice chat's channels painted apart added, halved as VR_SndBus (voicemic2)
float VR_SndFullBandAt (const short *data, int length, int loopstart, double pos);	// SND_PaintChannelRate, vr_snd_fullband 2: a band-limited copy between its samples (windowed sinc)
void VR_SndBandLimit (const unsigned char *data, int width, int samples, int loopstart, int fracstep, short *out, int outcount);	// S_LoadSound: the sound resampled band-limited (ResampleSfx's timing: `fracstep`/256 of its samples an output sample)
double VR_SndBenchNow (void);						// vr_snd_bench (vr_audiobench.cpp): the time, 0 when no bench is recording
int VR_SndJobPost (void (*fn) (void *));			// S_MixKick: fn on the game's thread pool (one at a time); 0 without a pool (not posted)
void VR_SndJobWait (void);							// S_MixJoin: the posted fn done (run here if no worker has started it)
void VR_SndMixRace (const char *file, int line);	// S_MixCheckAt (development builds): the channels read at file:line
							// on the main thread with the mix on the pool, unjoined: the crash report (vr_snd_mixcheck_test counts it)
void VR_SndBenchAdd (int stage, double since);		// vr_snd_bench: now - since into this frame's stage (VR_SNDBENCH_*: vr_audiobench.hpp's Stage)
enum { VR_SNDBENCH_PAINT = 3, VR_SNDBENCH_QUAKE = 12, VR_SNDBENCH_FILTERS = 13 };

int VR_PortalReachMove(struct edict_s* player, const float* start, const float* mins, const float* maxs, const float* end, int type, trace_t* trace);

void VR_RegisterPackStatus(void);
int VR_CanLoadCampaignMap(const char *map);
void VR_TutorialSinglePlayer(const char *map); // Host_Map_f, no server running: vrtutorial always a single-player game
int VR_IsVrMap(const char *map);			// vrstart, vrtutorial, vrfiringrange: Quake VR's own maps, run in Quake's campaign
const char *VR_HubMap(void);				// the hub the game starts in and returns to: vrstart
int VR_CanChangeCampaignMap(const char *map);
int VR_CanLoadCampaignSave(const char *text);
int VR_CanLoadSaveMap(const char *map, const char *text);	// Host_Loadgame_f: the save's map in its campaign (vr_save_campaign), not its name's

// Official campaign context and read-only source roots.
const char *VR_GameDirectoryRoot(const char *dir, int index);
void VR_QuakeVRGameDir(char *out, size_t size);	// "<base>/quakevr": Quake VR's own folder (its rigs, anims), also under a mod (com_gamedir its)
void VR_PrepareCampaignDirectories(const char *paths);
void VR_InitCampaignDirectories(void);
int VR_IsCampaignDirectory(const char *dir);	// id1, hipnotic, rogue or a campaign of the selector's (common.c COM_AddVRGameArg)
void VR_NoteGameDataMissing(const char *exedir);	// COM_AddVRGameArg: no base dir has Quake VR's game data (the menus' status box, a centre print)
const char *VR_GameDataMissingFolder(void);	// ... the folder named then (null: found; vr_gamedata_notice 1 previews it)
const char *VR_GameDataMissingNotice(void);	// ... its centre print, once (null: none; vr_progs.cpp loadNoticeFrame)
char *VR_LoadOwnedLocalization(const char *file);
// "owned/<folder>/<path>": a file of a discovered Dopa/MG1/MG3 folder read in place, unmounted (COM_FindFile).
int VR_OwnedFile(const char *name, char *out, int size, int *offset, int *length, int *packed);
int VR_IsNativeCampaignLaunch(void);
int VR_IsNewCampaignDirectory(const char *dir);
int VR_ShouldMountCampaignDirectory(const char *dir);
int VR_HasNativeCampaignDirectory(const char *paths);
int VR_CampaignDataAvailable(const char *dir);
void VR_OpenCampaignSelector(void);
const char *VR_CampaignLabel(int index);
const char *VR_CampaignTag(int index);   // its status in a word or two ("missing"); "" when it is just ready
const char *VR_CampaignHelp(int index);
void VR_SelectCampaign(int index);
int VR_CampaignUnavailable(int index);
int VR_CampaignInstalled(int index); // data complete, and any campaign's it needs (Quoth: AD's) (the experimental rows are offered on this alone)
int VR_CampaignExperimental(int index); // AD's, Dwell's: a notice first, then their developer launch
// Setup's preparation's walk through the campaigns (vr_prepare.cpp).
int VR_CampaignCount(void);
const char *VR_CampaignFolder(int index);
const char *VR_CampaignStartMap(int index);
int VR_CampaignFolderOnlyWhenActive(int index);	// its folder searched only while it is the active campaign (dopa, mg1, mg3)
int VR_SelectCampaignNoMap(int index);			// made the active one, no map started (0: it cannot be played; nothing changed)
int VR_SelectCampaignNoMapNative(int index);	// the same, an experimental one (AD, Dwell, Quoth) too, as vr_campaign_native (tests)
// A remote client plays the server's campaign (vr_mpdownload.cpp; vr_gamedir.cpp, mpcampaign).
int VR_CampaignIndexOf(const char *folder);		// a campaign's index by its folder ("rogue": 2), -1 none
const char *VR_CampaignMissingForJoin(int index); // why this game can't play it for a server ("" it can)
int VR_JoinCampaign(int index, int rebuild);	// made the active one (1); 0: it needs the folders rebuilt and !rebuild, or failed
int VR_LeaveJoinedCampaign(void);				// the client's own campaign back: its index, -1 nothing changed
int VR_JoinedCampaignHeld(void);				// a server's campaign is active in place of the client's own
void VR_ForgetJoinedCampaign(void);				// the client's own no longer brought back (he started a game here)
void VR_GameFolderName(const char *path, char *out, size_t size); // a search path's game folder ("C:/Quake/hipnotic/pak0.pak": hipnotic)
int VR_SaveCampaign(const char *text);			// a save's campaign (vr_save_campaign), -1 if VR_CanLoadCampaignSave would refuse it (quiet)
const char *VR_CampaignTitle(int index);		// "Quake", "Scourge of Armagon", ...
int VR_ActiveCampaign(void);
int VR_CampaignForMap(const char *map);			// the campaign a map's name says it is of (e1m1: Quake; start: the active one's): the map's own check only, never a save's campaign

// Continue and the autosaves (vr_continue.cpp): the newest save of a campaign's map (manual or automatic: Ironwail's
// sv_autosave, plus one as each level starts), offered by the main menu's Continue row and the hub's Continue button.
// One save folder: autosave/<map> (Quake's), autosave/<campaign folder>~<map> (the others'), autosave/<package>~<map>
// (a Map Library package's: its sha256's first 16).
void VR_AutosaveName(const char *map, char *out, size_t size); // the running game's: the active campaign, the mounted map package
// Continue on the launch rows (vr_continue.cpp): Select Campaign's campaign rows and the Map Library's packages each
// offer their game's newest loadable autosave (sha "" or NULL: the campaign's, no package; else that package's).
void VR_LaunchContinueRefresh(void);                                  // the autosaves read again (the page built)
// part 0: "Continue (12 min ago): Hard / Classic", 1: "Continue (12 min ago)", 2: "Hard / Classic" (its run),
// 3: "12 min ago"; NULL: none
const char *VR_LaunchContinueLabel(int campaign, const char *sha, int part);
const char *VR_LaunchContinueHelp(int campaign, const char *sha);    // its help line; NULL: none
const char *VR_LaunchContinueSave(int campaign, const char *sha);    // the save's name ("autosave/e1m3"); NULL: none
int VR_LaunchContinueLoad(int campaign, const char *sha);            // loaded next (1), or none (0)
// vr_continue_rows_test's fixture: `save` copied to `copy` as a map package `sha`'s autosave (that package taken as
// installed); save NULL: `copy` removed and the package forgotten. 1: done.
int VR_LaunchContinueTestFixture(const char *save, const char *copy, const char *sha);
void VR_SaveContext(char *out, size_t size);	// SaveData_Fill: the save's context lines (// qvr_campaign, qvr_package, ...)
int VR_SavePackage(const char *text, const char *savepath, char *sha, size_t size); // the save's map package ("": none); 0: it doesn't say
int VR_SavePackageReady(const char *text, const char *savepath); // 0 (said, on screen too) when its map package is not installed
int VR_SaveMenuLabel(const char *path, char *out, size_t size);	// the Load/Save menus' line: "Dimension of the Machine - The Gateway"
int VR_AutosaveAllowed(const char *map);		// 0 on Quake VR's own maps (vr*: the hub, the tutorial, the calibration room...)
void VR_ContinueRefresh(void);					// looks for the newest loadable save again (the main menu opened, a VR map spawned)
int VR_ContinueAvailable(void);
void VR_ContinueDescribe(char *title, size_t titlesize, char *detail, size_t detailsize); // "the Installation (e1m2)", "Quake, 5 minutes ago"
void VR_ContinueStart(void);					// loads it (its campaign made the active one first: VR_CanLoadCampaignSave)
void VR_RegisterContinue(void);
// The rotating autosaves: vr_autosave_slots per map, autosave/<name>.sav the newest, <name>@2.sav, @3... older.
void VR_AutosaveRotate(const char *path);		// Host_Savegame_f's `save <name> 0 rotate`: each kept one a slot older, the oldest replaced
int VR_AutosaveAny(void);						// nonzero if autosave/ has one (the main menu's Load Autosave row; not read)
int VR_AutosaveListRefresh(void);				// the loadable autosaves, newest first (the Load Autosave menu, the death menu): how many
void VR_AutosaveDescribe(int i, char *line1, size_t size1, char *line2, size_t size2); // "e1m3: The Necropolis", "Health 65 Armor 50, 3:12 in, 5 min ago"
int VR_AutosaveListHidden(void);				// the loadable autosaves of other games the last refresh left out (vr_autosave_list_all 0)
void VR_AutosaveListScope(char *out, size_t size);	// what the list shows: the game played now's title, or "All Games"
int VR_AutosaveListToggleAll(void);			// vr_autosave_list_all flipped, the list read again: how many
void VR_AutosaveLoad(int i);					// the i-th of that list loaded (queued)

// Music read in place (vr_music.cpp): a CD track from the game folders on the search path, or from the owned
// rerelease/store installs where they are (never mounted, copied or written), per campaign.
typedef struct vr_musicfile_s
{
    char path[MAX_OSPATH];   // the track's file, or the pak that holds it
    long offset, length;     // the track inside `path` (a loose file: 0 and its size)
    int pak;
    char ext[16];            // its extension: the codec bgmusic opens it with
    char name[64];           // "music/track02.ogg": the stream's name
    char source[MAX_OSPATH]; // where it was found, for the log: a game folder or an owned install's root
} vr_musicfile_t;
int VR_FindMusicTrack(int track, const char *const *exts, int numExts, vr_musicfile_t *out);
int VR_MusicCampaignTrack(const char *folder, int track); // a campaign's own track's number (vr_music.cpp), or 0
const char *VR_ActiveCampaignFolder(void);
const char *VR_OwnedReadRoot(int index);

#ifdef __cplusplus
}
#endif



#endif // QVR_VR_API_H
