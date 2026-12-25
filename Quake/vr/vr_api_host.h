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

// vr_api_host.h -- vr_api.h's host hooks (includes12: vr_api.h by area; a file includes the areas it
// calls): host lifetime, pacing, lockstep, LAN servers, slow motion, frame cap, console.

#ifndef QVR_VR_API_HOST_H
#define QVR_VR_API_HOST_H

#include "vr_api_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    // Host lifetime and pacing (host.c, main_sdl.c, gl_screen.c).
    void VR_ServerInit(void);          // after SV_Init (always): registers cvars, jobs, server/shared commands
    void VR_ServerShutdown(void);      // Host_Shutdown: joins worker loads, cache writes, and jobs pool
    void VR_ClientAttach(void);        // interactive only, before VR_ServerInit: attaches local client sinks
    void VR_ClientInit(void);          // interactive only, after VR_ServerInit: registers client commands and services
    void VR_ClientStopDownloads(void); // interactive only, before NET_Shutdown: cancels client downloads
    void VR_ClientShutdown(void);      // interactive only, before VR_ServerShutdown: shuts down client subsystems
    void VR_BeforeVideoInit(void);     // Linux, VID_Init before SDL's video init: SDL asked for X11/GLX when the OpenXR
                                       // runtime needs it (SteamVR: vr/vr_xr_runtime.hpp, beforeVideoInit)
    void VR_NewMap(void);              // R_NewMap: a map loaded (the per-map data rebuilt, even for the same model)
    void VR_SignonPrewarm(void);   // CL_SignonReply 3: the load's last frame behind the loading screen (vr_main.cpp)
    void VR_UpdateBrushView(void); // after placed entities, before console commands
    void VR_BeginFrame(void);      // once per host frame, after input events and before console commands
    void VR_MpTestInit(void); // Host_Init, after VR_ClientInit: multiplayer test aids (vr_mptest.cpp: -cmdinbox, vr_mp_*)
    void VR_MpTestFrame(void); // once per host frame, before console commands: the inbox's new lines; vr_mp_watch
    void VR_MpTestViewInit(void);
    void VR_MpTestViewFrame(void);
    void VR_MpHeardSound(int         entnum,
                         int         entchannel,
                         const char* name,
                         const float* origin); // S_StartSoundPitch: a sound started, kept for vr_mp_near (vr_mptest.cpp)
    void VR_ServerStatusInit(void);            // Host_Init: vr_sv_status_now (vr_svstatus.cpp, B17)
    void VR_ServerStatusFrame(void);           // once per host frame: a dedicated server's status line (vr_sv_status)
    int VR_ClientPingMs(int slot); // the server's mean ping of player `slot` in ms (ping_times): status, the status line
    // The harness's lockstep (vr_mp_lockstep, vr_mptest.cpp; MP_PLAN B14b). Server: VR_LockstepFrameBegin decides at a
    // frame's start whether the world steps (every client's next move read, the clients in, vr_mp_lockstep_until not
    // reached); VR_LockstepHolds: it does not (no client thinks, no physics, no VR frame end); VR_LockstepRunMove:
    // SV_RunClients, a stepping frame's one move of his, by number (vr_server.cpp). Client: VR_LockstepWaits, at a host
    // frame's start: its moves vr_mp_lockstep_ahead ahead of the server's acknowledgement (the frame only reads: no
    // time passes, no move). (B14e) A client's view is a function of its moves alone: its frames wait (no time passes)
    // until it is in the game, then each waiting frame reads the server's messages up to the one that lets its next
    // move go and no further (VR_LockstepReadsMore: 0 stops), a moving frame reads none (VR_LockstepReadHeld). The
    // server sends a lockstep player one datagram when he is in and then one a step (VR_LockstepSkipsDatagram), and
    // steps only with every player's reliable messages acknowledged: what a client has read when it makes move N is the
    // same every run.
    void VR_LockstepFrameBegin(void);
    int  VR_LockstepHolds(void);
    void VR_LockstepRunMove(struct client_s* client);
    int  VR_LockstepWaits(void);
    int  VR_LockstepReadHeld(void);
    int  VR_LockstepReadsMore(void);
    int  VR_LockstepSkipsDatagram(int slot);
    void VR_RunBufferedMoves(struct client_s* client); // SV_RunClients, after his messages: the move buffer's tick
                                                       // (vr_net_movebuffer, MP_PLAN B19)
    void VR_MpNoteConnect(const char* host); // CL_EstablishConnection: the address a client that leaves for the
                                             // server's map package joins again (vr_mpdownload.cpp)
    void VR_MpWritePackage(
        struct sizebuf_s* msg); // SV_SendServerinfo, to a remote client: QVR_SVC_PACKAGE, the server's map package (vr_mpdownload.cpp)
    void VR_GeomodNetAsk(void); // CL_SignonReply 2: a remote client replays the carved world (vr_geomod_net.cpp)
    void VR_MapCheckAsk(void); // CL_SignonReply 2: a Quake VR server's map files asked for (QVR_SVC_MAPCHECK; vr_mapcheck.cpp)
    void VR_MapCheckSignedOn(void); // CL_SignonReply 4: an ask never answered (an older server) said
    // (B13) The server browser (vr_serverbrowser.cpp; menu.c's server list, Multiplayer > Join a Game > Server Browser): the
    // LAN's servers (NetQuake's slist broadcast) with the favourites and recent servers (vr_mp_favourites, vr_mp_recent),
    // those asked by their address in the same search (net_dgrm.c). Rows: favourites, then recent, then the LAN's others.
    int         VR_BrowserAddressCount(void); // net_dgrm.c: the addresses asked besides the broadcast ...
    const char* VR_BrowserAddress(int i);     // ... each ("" out of range)
    void        VR_BrowserSearchDone(void);   // net_main.c: the search ended (its rows printed when vr_mp_browse asked)
    // (review 2026-11-18, finding 6) A host name looked up on a worker, never on the game thread (vr_netlookup.cpp):
    // 1 found (*netorder_ipv4 set), 0 not yet (under way, or none started: !mayStart), -1 failed (tried again after a
    // back-off doubling from 2 s to 5 min). net_dgrm.c: the room service's name, the server browser's favourites.
    int         VR_NetLookup(const char* name, unsigned int* netorder_ipv4, int mayStart);
    void        VR_NetLookupInit(void);     // net_dgrm.c Datagram_Init: net_lookups
    void        VR_NetLookupShutdown(void); // net_dgrm.c Datagram_Shutdown: a lookup under way waited for
    void        VR_BrowserRefresh(void);    // a new search
    int         VR_BrowserSearching(void);
    int         VR_BrowserCount(void);      // the rows (built again from the search's replies and the lists)
    const char* VR_BrowserRowText(int row); // its 35 columns: name, map, players, ping (or its address, "no reply")
    const char* VR_BrowserRowNote(int row); // why it can't be joined ("Needs Quake VR 1.2.0-beta7..."), "" it can
    int         VR_BrowserRowFavourite(int row);
    int         VR_BrowserRowRecent(int row);
    void        VR_BrowserToggleFavourite(int row);
    void        VR_BrowserForget(int row); // off the recent list
    void        VR_BrowserJoin(int row);   // connect to its address
    int         VR_ServerSilence(
        void); // (B16) after reading the server's messages: 0 heard, 1 silent over 3 s (the notice), 2 silent past
               // vr_mp_client_timeout (the client drops it: VR_ServerSilenceReason; vr_nethud.cpp): cl_main.c
    const char* VR_ServerSilenceReason(void); // (B16) the console's line of that drop
    const char* VR_NetHudLine(int line); // (B13) the net HUD's line (vr_net_hud; NULL: none; vr_nethud.cpp): gl_screen.c
    void VR_HostClearPrints(void);
    int  VR_HostAllowsInput(int multiplayer);
    int  VR_IsActive(void);     // nonzero while vr_enabled is set and a backend session is running and the current
                                // seat plays in it (mixed seats: the desk seat plays flat; SPLITSCREEN.md)
    int VR_HeadsetUp(void);     // nonzero while a backend session is running, whichever seat is current: the
                                // runtime paces frames (no frame cap, no sleeping when unfocused)
    int VR_Unpaced(void);       // nonzero while the mock headset runs frames unpaced (vr_mock_fast, the game's clock
                                // fixed): no frame cap
    int VR_SkipScreen(void);    // SCR_UpdateScreen: nonzero to skip this frame's drawing (vr_mock_fast 2: unpaced
                                // frames aren't drawn)
    void VR_HeadlessView(void); // ... and instead: the eyes' views and view entities set up (what the game reads), no GL
    int VR_DebugWindowUnfocused(void); // main loop: vr_debug_window_unfocused (the flat screen's background sleep, tests)
    int VR_UnfocusedFullRate(void); // main loop: vr_window_unfocused_rate 1: no sleep for a lost focus on a flat screen
    int VR_NoWindow(void); // GL_EndRendering: Android with VR running: no window image nor present (vr_android_window)
    int VR_SkipSwap(void); // GL_EndRendering: nonzero to leave this frame unpresented (unpaced frames present
                           // ten a second: a present waits for the display's refresh, the bulk of such a frame;
                           // in VR the mirror at most once a refresh, vr_mirror_hz; unfocused vr_window_unfocused_rate)
    void VR_MirrorPresented(double swapstart);  // GL_EndRendering: the window's swap, begun then, done (its time:
                                                // OpenXR's timing line; vr_debug_mirror_vsync's wait)
    int VR_SwapIntervalOverride(int* interval); // VID_ApplyVSync: nonzero while VR runs (or unpaced frames), *interval
                                                // 0 then: a present never waits for the desktop's vsync
    // NVIDIA Reflex in flat-screen play (vr_flat_reflex; vr/vr_reflex.cpp, vr/vr_d3dbridge.cpp: the window presents
    // through a D3D11 flip swapchain while it runs)
    int VR_ReflexPaces(double interval); // Host_GetFrameInterval: the cap's interval; nonzero: Reflex limits the frames itself (no wait)
    void VR_ReflexFrameBegin(void); // _Host_Frame's top, before the input: Reflex's sleep, the simulation's start marker
    void VR_ReflexMark(int marker); // a latency marker (1 simulation end, 2 render submit start, 6 input sample)
    int VR_ReflexPresent(int interval); // GL_EndRendering, VID_LoadingSwap: presented through the bridge (0: present through GL)
    void VR_RenderDocPresented(
        void); // GL_EndRendering, after the desktop window's present (RenderDoc's frame boundary; vr_renderdoc_status counts them)
    void VR_ShotFrameTest_f(void);    // vr_shotframe_test (vr_shotframe_test.cpp)
    void VR_ShotFrameTestDrawn(void); // VR_FrameDrawn: vr_shotframe_test's stamp
    void VR_FrameDrawn(void);         // GL_EndRendering, before the present: vr_screenshot_frames's screenshot of it
    int  VR_ModalMessageFrame(void);  // SCR_ModalMessage's loop: with a headset, a frame showing the
                                      // dialog (the runtime paces it); zero without one (the loop sleeps)
    int VR_TestModalAnswer(void);     // SCR_ModalMessage, M_Confirm: vr_test_modal_answer's answer once the dialog has
                                      // shown half a second (1 yes, 0 no; tests), else -1
    double VR_FixedClockStarts(void); // _Host_Frame (its start, after its commands): once, vr_fixed_frames found on:
                                      // the fixed frame's length, else 0 (Host_FixedClockStart)
    double VR_HostFrameTime(double time);          // start of _Host_Frame: the frame's time (a motion take's own while
                                                   // it plays back, vr_motion_play: the same frames at any speed)
    int VR_Box3DSteps(void);                       // host_tickstats: Box3D's world steps so far (0 without a world)
    int VR_ServerFrameOverride(double* frametime); // _Host_Frame: whether the server runs this frame: -1 as
                                                   // usual; 0 no; 1 yes, for *frametime seconds (a take's recorded server frames)
    // Slow motion (vr_timescale.cpp; archive/ROUND21.md, "Slow motion").
    void   VR_AdvanceTime(double dt); // Host_AdvanceTime, after realtime: the time scale's ease, vr_gametime
    double VR_TimeScale(void); // the game's time per real second: 1 unless slow motion (vr_timescale, single player)
    float  VR_SndRate(void);   // the sounds' playback rate: VR_TimeScale with vr_timescale_sound, else 1
    void   Host_ClockTo(double t); // realtime forward to t, between two frames (vr/iw/host_fixedclock.c)
    extern double vr_gametime; // realtime slowed by the time scale, standing while the local game is paused (menupause):
                               // what VR's own client simulations step and time on (the player's body: real in Sandevistan)
    double VR_PlayerMoveSpeedup(void);    // how many times faster than the world the player moves (1; Sandevistan,
                                          // vr_timescale_move_realtime: 1 over the scale)
    double VR_PlayerRunBegin(void);       // Host_ServerFrame, round SV_RunClients: the player's moves in its own time;
    void   VR_PlayerRunEnd(double world); // ... the world's frame put back (VR_PlayerRunBegin's result)
    struct edict_s;
    double VR_PhysicsEntityBegin(struct edict_s* ent, int num); // SV_Physics, round an entity's: the player and its
                                                                // missiles in the player's own time (0: in the world's)
    void   VR_PhysicsEntityEnd(struct edict_s* ent, int num, double world); // ... its timers into the world's time
    double VR_ThinkFrame(double frametime); // SV_RunThink: how far ahead a think is due (the world's frame, also
                                            // for an entity in the player's time)
    // The host frame in named steps (vr_framewatch.cpp): a frame that stood still is told in the log, with the step it stood in.
    void VR_FrameWatchBegin(int playing);     // _Host_Frame's top (playing: the map up, no load)
    void VR_FrameWatchStep(const char* name); // the time since the last step was `name`'s
    void VR_FrameWatchEnd(int playing);
    void VR_HostFrameEnd(void); // end of _Host_Frame, after the screen and the sound (the motion recorder's row)
    void VR_OnHostError(void);  // Host_Error, Host_EndGame, before the server's shutdown and the longjmp: the
                                // frame-scoped state the jump leaves open put back (cvars::Override scopes, slow
                                // motion's pair, the profiler's scopes: vr/vr_hosterror.cpp)

    // The frame cap (vr_sleep.cpp).
    int VR_HiResSleepUntil(
        double endtime,
        double* now); // Sys_WaitUntil: sleeps on a high-resolution timer until its lateness before endtime; 0 without one

    // The console (vr_cmdtoken.cpp); and the command system's high-water marks (cmd.c's cmd_limits, for vr_limits).
    typedef struct
    {
        int cbuf_peak;     // the command buffer's largest content, bytes
        int longest_line;  // the longest command line run
        int longest_token; // the longest argument
        int max_argc;      // the most arguments in a command
    } cmdlimits_t;
    extern cmdlimits_t cmd_limits; // cmd.c: the command system's high-water marks
    const char*        VR_ParseToken(const char*  data,
                                     const char** token); // Cmd_TokenizeString: COM_Parse for an argument of any length

#ifdef __cplusplus
}
#endif

#endif // QVR_VR_API_HOST_H
