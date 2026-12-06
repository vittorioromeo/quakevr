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

// vr_api_runtime.h -- vr_api.h's runtime hooks (includes12: vr_api.h by area; a file includes the areas it
// calls): build info, start-up timing and trace, screenshots, jobs, loose files, flat-screen views, images, GL programs' cache, the loading panel.

#ifndef QVR_VR_API_RUNTIME_H
#define QVR_VR_API_RUNTIME_H

#include "vr_api_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    // Automated test runs (QVR_NO_ERROR_DIALOG; vr_crash.cpp, Windows only).
    const char* VR_BuildVersion(void); // vr_crash.cpp: this build: its version, the last commit's date and short hash
                                       // ("1.0.0-dev (2026-10-07 9460b8e1)"; "-dirty": changed files)
    const char* VR_Version(
        void); // vr_crash.cpp: the version, the repository's VERSION file ("1.0.0"; docs/vr-port/RELEASING.md, "Versions")
    int VR_VersionIsDev(void); // vr_crash.cpp: 1 unless the release script built this (Misc/release/make_release.ps1)
    const char* VR_BuildInfo(void); // vr_crash.cpp: "1.1.0-dev build 4321 (abc1234+dirty) 2026-10-17 14:05": the
                                    // version, the commit count, the commit, the build's local time
    int VR_BuildNumber(void);       // vr_crash.cpp: the commit count (0 without git), always increasing
    void VR_InstallCrashHandler(void); // main, first: a crash, abort or a CRT fatal error writes quakevr/crash/<date>_<time>.txt
                                       // (the stack, the map, the build) and .dmp, with a dialog naming them (test runs:
                                       // none, and qvr_crash.txt too); Zancle's asserts reported (vr_zancle.cpp)
    void VR_SetCrashDir(
        const char* gamedir); // Host_Init: the reports go to <gamedir>/crash (before: quakevr/crash in the working directory)
    void VR_ErrorReport(const char* message); // Sys_ReportError: the error's report, the stack from Sys_Error's caller (VR_LastCrashReport names it)
    void VR_FatalError(const char* message); // Sys_ReportError off the main thread (Windows): the report, a dialog, the
                                             // process ended there (no engine shutdown from a worker)
    const char* VR_LastCrashReport(void);    // PL_ErrorDialog: the report written ("": none)
    const char* VR_CrashReportDir(void);     // the folder the reports go to (VR_SetCrashDir's; vr_android_test)
    int VR_ErrorDialogSuppressed(const char* errorMsg); // PL_ErrorDialog: nonzero if written to qvr_error.txt instead

    // Start-up and map-load timing (vr_startup.cpp: vr_startup_times, vr_walltime).
    void VR_TimeStart(void);           // main, after Sys_Init: the process's start
    void VR_TimeInit(void);            // VR_Init: the commands
    void VR_BenchStateTraceTick(void); // Host_Frame, after a server tick: vr_bench_statetrace's record (vr_bench.cpp)
    void VR_TestTick(void); // Host_Frame, after a server tick ("wait"'s): vr_waitquiton's held commands back when done (vr_testbatch.cpp)
    void VR_TestConsolePrint(const char* text); // Con_Printf (main thread): vr_waitprint's wait for a line (vr_testbatch.cpp)
    int VR_LogFlushFrames(void); // LOG_Tick: vr_log_flush_frames (the log out every frame; vr_testbatch.cpp)
    void VR_NoteConsolePrint(const char* text); // Con_Printf (main thread): the voice notes' console ring (vr_notectx.cpp)
    struct cvar_s;
    void VR_NoteCvarChanging(struct cvar_s* var,
                             const char*    value); // Cvar_SetQuick: a setting about to change (vr_notectx.cpp)
    void VR_TimeMark(const char* stage);            // a stage of the start-up or of a map's load just ended
    void VR_TimeLoadBegin(const char* what);        // SV_SpawnServer, CL_ParseServerInfo: a map's load starts
    void VR_TimeLoadCommand(
        const char* what); // map, changelevel, restart, load: the load's timing starts at the command (its spawn continues it)
    void VR_TimeQuitBegin(
        void); // quit (Host_Quit_f), else Host_Shutdown: the quit's timing starts (vr_startup_times prints the last session's)
    void VR_TimeQuitMark(const char* stage); // a stage of the quit just ended
    void VR_TimeQuitEnd(int error); // Host_Shutdown's end: the quit's stages printed, kept for the next session (not after an error)
    // "Loading..." in the headset before a level change (vr_loading.cpp, vr_loading_notice).
    int VR_LoadingDefer(void); // map, changelevel, restart, load: nonzero when the command is put off until the headset showed the notice (it runs again then)
    int VR_LoadingWaiting(void); // nonzero while such a command is put off (Host_AutoLoad: its load waits, not failed)
    int VR_LoadingPlaque(void); // SCR_UpdateScreen: nonzero to draw Quake's loading plaque while a command waits and no world is drawn
    // Screenshots saved on the game's thread pool (vr/vr_voicenotes.cpp): SCR_ScreenShot_f hands a PNG's RGB rows
    // (bottom up, malloc'd: the job frees them) to be written as <game dir>/<name> (1: taken); a name being written is
    // pending (not free for the next screenshot); shutdown waits for them.
    int VR_ScreenshotWrite(const char* name, unsigned char* rgb, int width, int height);
    int VR_ScreenshotPending(const char* name);
    int VR_OnMainThread(void); // console buffer and screen updates are main-thread only; background messages still reach the log
    // The engine's C loops on the game's thread pool (vr_jobs_engine.cpp): body(begin, end, ctx) over [0, count) in chunks
    // of `chunk` (0: the pool's even share), the caller taking part, back when all ran; counted at the site (vr_jobs_sites).
    // Each chunk must write only its own items (results the same on any number of threads, vr_jobs_parallel 0 included).
    enum
    {
        VR_PF_SURFACES,
        VR_PF_ALIASSKINS
    };
    void VR_ParallelFor(int site, int count, int chunk, void (*body)(int begin, int end, void* ctx), void* ctx);
    void VR_TimeAdd(const char* what,
                    double seconds); // time spent in a kind of work (model loads, normal maps...), summed per stage group
#define VR_TIMED(what, statement)                         \
    do                                                    \
    {                                                     \
        double vr_timed_t0 = Sys_DoubleTime();            \
        statement;                                        \
        VR_TimeAdd(what, Sys_DoubleTime() - vr_timed_t0); \
    } while (0) // the statement's time, as VR_TimeAdd
    void VR_TimeFrameEnd(int signedon, int idle); // end of _Host_Frame: the first frame ends the start-up, the first signed
                                                  // on a load; idle (no server, not connected) ends a load that failed
    // IN_SendKeyEvents' event polls (vr_startup.cpp, warmload): Android stops a paused app's main thread inside SDL's
    // poll (the headset asleep or taken off) until it resumes; that wait is kept out of the start-up's and the loads'
    // stages (a line of its own). VR_AppPollBegin before the polls (vr_debug_app_pause's armed pause, as if paused);
    // VR_AppPoll after each: its time, what it returned (1 SDL_APP_DIDENTERBACKGROUND, 2 SDL_APP_DIDENTERFOREGROUND, 0 else).
    void VR_AppPollBegin(void);
    void VR_AppPoll(double seconds, int what);
    // The start-up trace (vr_startlog.cpp, vr_startup_log; quakevr/startup.log): steps of the start-up and the first
    // map's load, each logged as it begins and ends with the time since the process started; a watchdog's "still in"
    // line every 2 s while one runs past 2 s. Main thread only (calls elsewhere, or after the trace's end, do nothing).
    void VR_StepBegin(const char* step); // a step begins; VR_StepEnd, or a VR_TimeMark of the same name, ends it
    void VR_StepEnd(void);               // the innermost step ends: its time logged
    void VR_StepProgress(const char* fmt, ...)
        FUNC_PRINTF(1, 2); // where the innermost step is ("models 12/40: progs/ogre.mdl"): the heartbeat says it
    void VR_StepNote(const char* fmt, ...)
        FUNC_PRINTF(1, 2);        // a line in the trace (a pak's files, progs.dat's size and CRC)
    int  VR_StartupTracing(void); // 1 while the start-up trace runs (the start-up and its first map's load)
    void VR_StepSlowCommand(const char* line, double seconds); // Cbuf_Execute: a command that took 20 ms or more,
                                                               // noted with its time (a slow config line found)
    void VR_StartupLogOpen(
        void); // Host_Init after the file system: <game folder>/startup.log made anew, the trace so far written to it

    // The loose files' presence while the game starts and a map loads (vr_fscache.cpp; COM_FindFile, Sys_fopen).
    int  VR_FileCacheHas(const char* path);      // 1 a file, 0 none, -1 not known (ask the file system)
    int  VR_FileCacheHasStem(const char* path);  // ... a file named `path` + "." + an extension (COM_StemNowhere)
    void VR_FileCacheEnable(int on);             // VR_TimeStart, VR_TimeLoadBegin on; the first frame drawn off
    void VR_FileCacheForget(void);               // every listing (a directory made, moved or removed; bulk work)
    unsigned long long VR_FileCacheWindow(void); // the main thread's listings' window (a number, new at each enable and
                                                 // VR_FileCacheForget), 0 if not in one: what's read in it stays true until the next
    void VR_FileCacheForgetFile(const char* path); // a file made, written or removed (after it): its directory's listing
    void VR_FileCacheRegisterCommands(void);       // vr_fscache_test
    int  VR_FileCacheMissKnown(
        const char* name); // COM_FindFile: `name` found nowhere earlier in this load (main thread, while loading)
    void VR_FileCacheMissNote(const char* name); // ... found nowhere now
    void VR_FileCacheSearchChanged(void); // the search paths, or which of them a lookup skips, changed: the misses known forgotten
    void VR_FileCacheForgetMoved(
        const char* from,
        const char* to); // a file moved (after it): both directories' listings (a directory moved: every one)
    void VR_FileCacheDerived(int on); // a limb model's load in play (VR_LatePrecacheModel, its monster's file read):
                                      // the last window's listings and misses, kept, answer its lookups (1 then 0)

    // The in-game relighting's line outside the menu on a flat screen (vr_relight.cpp; gl_screen.c SCR_DrawRelight): its text
    // ("RELIGHT 3/12 45% 2:10") and how far it is (0..1), or null when none runs, the wrist gadget shows it, or a menu does.
    const char* VR_RelightIndicator(float* fraction);
    // Flat play's take light and rating prompt (vr_takes.cpp; gl_screen.c SCR_DrawTakes): its text, in *light whether a
    // take runs (the red light), in *scale its size (vr_takes_light_size); null when nothing shows (vr_takes_light 0,
    // no take and no prompt) or the headset shows it (in the headset alone: vr_stereo.cpp drawUi).
    const char* VR_TakesIndicator(int* light, float* scale);
    // The flat screen's voice note line (vr_voicenotes.cpp; gl_screen.c SCR_DrawVoiceNote): "REC 0:12  voice note"
    // while a note records (*recording 1: the red light), then a short confirmation ("Voice note saved"); null in a
    // headset (its own floats in the view), until the note's screenshot is taken, and when nothing shows.
    const char* VR_VoiceNoteIndicator(int* recording);

    // The flatscreen ironsight (vr_flatsight.cpp, -flatscreenmode): the field of view to render at. For flatscreen play only
    // -- a headset's field of view is its own, and there the answer is the base fov given, whatever the player pressed.
    float VR_FlatAdsFov(float basefov); // basefov narrowed by vr_flat_aim_fov while it is on, then widened by the speed
                                        // FOV (vr_flat_speed_fov; vr_flatspeedfov.cpp); basefov unchanged when neither
                                        // is on, and outside flatscreen play
    float VR_FlatLookFov(float basefov); // in_sdl.c IN_FovScale: basefov without the speed FOV's widening, so the look turns the same degrees at any speed
    float VR_FlatAimSens(
        float lookfov,
        float hipfov); // in_sdl.c IN_FovScale: its tangent ratio times this in the flatscreen ironsight (vr_flat_aim_sens,
                       // vr_flat_aim_sens_match; vr_flataimsens.cpp); exactly 1 otherwise and at their defaults
    float VR_FlatAimStickScale(float lookfov); // in_sdl.c IN_JoyMove: the stick's look slowed in the flatscreen
                                               // ironsight as the mouse is; exactly 1 otherwise
    float VR_FlatCrosshairAlpha(void); // the crosshair's opacity: 1, faded to 0 over the flatscreen ironsight's travel; 1 outside it
    void VR_FlatCrosshairShift(float* x, float* y); // where the crosshair stands off the screen's centre: the flatscreen
                                                    // ironsight's picture moved (fractions of its height); 0 0 outside it
    int VR_FlatXhairOn(void); // SCR_DrawCrosshair: 1 while flatscreen play's visor crosshair (vr_flat_xhair;
                              // vr_flatxhair.cpp) is the crosshair: the 2D one is not drawn

    // The flatscreen fly camera (vr_flycam.cpp, vr_flat_flycam): the view flown free while the player stands as he was.
    void VR_FlatFlycamView(float* vieworg,
                           float* viewangles); // V_CalcRefdef, last: his own eye remembered, then (on) the view put at the camera
    void VR_DeathStudioView(float* vieworg,
                            float* viewangles); // V_CalcRefdef, last: the Death Studio's orbit camera round its subject
                                                // while its window is open (vr/vr_deathstudio.cpp); else the view is left
    void VR_ReloadStudioView(float* vieworg,
                             float* viewangles); // V_CalcRefdef, after the fly camera: the Reload Studio's orbit camera
                                                 // round him while its window is open and its camera is on (vr/vr_reloadstudio.cpp;
                                                 // reloadstudio2); else the view is left as it is
    void VR_LegsCamView(float* vieworg,
                        float* viewangles); // V_CalcRefdef, last: vr_body_legs_cam's camera following the body, looking
                                            // at its legs (vr/vr_avatar_legstest.cpp; legs3); else the view is left
    void VR_FlatFlycamLook(const float* before, float* angles); // CL_AccumulateCmd: (on) the frame's look turns the
                                                                // camera, and his angles go back to `before`
    int VR_MoveJump(int jumpstate);   // CL_SendMove's jump bit: in_jump.state in, the bit out (flatscreen play, lying
                                      // down: the jump press stands him up and no jump is sent: flatplay::jumpBit)
    int VR_FlatFlycamOwnsInput(void); // CL_SendMove: nonzero while the camera has the keys (no buttons, no impulse sent)

    // Images decoded ahead on worker threads (vr_imgprefetch.cpp; image.c Image_LoadImage).
    unsigned char* VR_ImagePrefetchTake(const char* name, FILE* f, int length, int* width, int* height);
    void           VR_ImagePrefetchNote(const char* name, double seconds);
    void VR_ImagePrefetchEnd(void); // the first map load's end: the workers joined, the rest freed, the list written
    // Mod_LoadTextures (gl_model.c), before its loop: the textures' replacement images (and their glows, the external pack's
    // maps) found and their files read, decoded on worker threads while the loop uploads them in order (vr_texture_prefetch).
    // names: the miptex names; kinds: 0 none (the sky, no name), 1 a liquid, 2 a regular texture.
    void VR_TexturePrefetchBegin(const char* mapname, const char* const* names, const int* kinds, int count);
    void VR_TexturePrefetchEnd(void); // ... after it: the workers joined, the images not asked for freed
    int  VR_ImageCacheHas(const char* name, FILE* f, int length); // VR_ImageCacheFind would find it (no copy)
    int  VR_ImageCacheHasName(const char* name); // ... it holds an image looked up by that name (the file not opened)
    unsigned char* VR_ImageCacheFind(
        const char* name,
        FILE*       f,
        int         length,
        int*        width,
        int*        height,
        unsigned char* (*alloc)(int bytes, const char* what),
        const char* what); // decoded before (vr_imgcache.cpp): a copy from alloc, or NULL
    int VR_ImageCachePut(const char*    name,
                         FILE*          f,
                         int            length,
                         unsigned char* pixels,
                         int            width,
                         int            height); // ... and kept now (1: the cache frees pixels)

    // The normal maps made from skins, kept on disk (vr_texcache.cpp; gl_texmgr.c TexMgr_LoadImage32).
    int VR_NormalCacheMode(void); // vr_normalmap_cache: 0 off, 1 on, 2 check
    int VR_NormalCacheLoad(const char* build, unsigned long long key, unsigned char* rgba, int width, int height);
    void VR_NormalCacheStore(const char* build, unsigned long long key, const unsigned char* rgba, int width, int height);
    int VR_ReliefCacheLoad(const char*        build,
                           unsigned long long key,
                           unsigned char*     rgba,
                           int                width,
                           int                height); // vr_skinrelief's (cache/reliefmaps)
    void VR_ReliefCacheStore(const char* build, unsigned long long key, const unsigned char* rgba, int width, int height);
    void VR_NoteModelLoad(const char* name, double seconds); // a model's load from its file; counted while a map is in play
    void VR_TexCacheFinishWrites(void); // the cache files still being written finished (VR_Shutdown)
    // The GL programs' binaries (gl_shaders.c; vr_diskcache.cpp; QUEST_OPTIMISATIONS.md, C4d): one pack file per GL driver under the
    // cache root (<root>/programs/<driver hash>.bin), read once, written when a program was made: the Quest's ~51 s of
    // shader compiles at every start; Intel's ~100 s on the PC. vr_program_cache (default 1: on, but on the PC not under
    // -glescompat nor GL safe mode; 2 there too; 0 off). Never where the driver has no binary format (VR_ProgCacheFormats).
    int  VR_ProgCacheOn(void);
    void VR_ProgCacheFormats(int formats);     // GL_NUM_PROGRAM_BINARY_FORMATS (0: the cache off this run)
    void VR_ProgCacheClear_f(void);            // vr_program_cache_clear: every pack removed
    void VR_ProgCacheTest_f(void);             // vr_program_cache_test: damaged packs rebuilt (ROUND26 "startupcache")
    void VR_ModelCacheClear_f(void);           // vr_model_cache_clear: the packed products removed (vr_diskpack.cpp)
    void VR_DiskPackTest_f(void);              // vr_disk_pack_test: the packs' layer (ROUND26 "diskcache")
    void GL_ReloadShadersFor(const char* why); // (gl_shaders.c) the engine's set made again (vr_program_cache_test)
    unsigned long long VR_ProgCacheKey(unsigned long long h, const char* text); // a program's key, part by part (h 0: the first)
    void VR_ProgCacheBegin(const char* vendor, const char* renderer, const char* version); // GL_CreateShaders' start
    const void* VR_ProgCacheFind(unsigned long long key, unsigned* format, int* length);   // a binary, or NULL
    void        VR_ProgCacheReject(unsigned long long key); // the driver refused it (dropped; made again)
    void        VR_ProgCacheAdd(unsigned long long key, unsigned format, const void* data, int length);
    void VR_ProgCacheEnd(void);   // GL_CreateShaders' end: the pack written when one was added (later adds: at once)
    void VR_ProgCacheFlush(void); // GL_ShadersPump: a queued set's programs done so far written (every few seconds)
    void VR_ShadersLoaded(
        int    programs,
        int    frames,
        double ms,
        double maxwork,
        double maxgap); // GL_ShadersPump: a queued set done (vr_shaderload.cpp: its trace mark, the test's verdict)
    int VR_MapLoadingWanted(void); // vr_hull.cpp settle: the loading panel can show during the map load's wait
                                   // (vr_load_panel; VR running, the start's first frame, or a window to draw it in)
    int VR_MapLoadingFrame(
        const char* heading,
        const char* detail,
        double      done,
        double      seconds); // ... one frame of it: what is being made, a line under the bar, how much is done (0-1)
                              // (nonzero: shown in the headset, the runtime waited on; vr_shaderload.cpp)
    void VR_MapLoadingDone(const char* map, double seconds); // ... the wait over: its frames said (console)
    // The loading panel through a whole map load (flatloadbar, vr_shaderload.cpp): its stages (VR_StepBegin, VR_TimeMark) in
    // player words over a bar, once the load has run a second; drawn from inside the long stages, at most every 100 ms.
    void VR_LoadCount(int done,
                      int total); // the innermost stage's count (entities 312 of 1840, light grid layers, sounds): the bar's; then VR_LoadPump
    void VR_LoadPump(void); // a long loop's point: the panel drawn if it is due (main thread; cheap when not)
    int  VR_LoadPanelOwnsWindow(void); // Con_Printf, SCR_UpdateScreen: flat-screen with the map load's panel up: no
                                       // console frame drawn between its frames (flatloadbar2)
    int VR_ShadersLoadingFrame(void);  // host.c, SCR_UpdateScreen: while the shaders are queued, the set pumped and
                                       // (still pending: nonzero) the loading panel's frame (vr_shaderload.cpp)
    void VR_ProgCacheCounts(int* hits, int* misses); // the last batch's programs given back / compiled
    unsigned long long VR_GLShaderHash(unsigned long long h,
                                       int                count,
                                       const char* const* strings); // vr_glsafe.cpp: the text VR_GLShaderSource gives the driver
    void VR_NormalCacheChecked(
        int         same,
        const char* name); // vr_normalmap_cache 2: a map made again against its file	// end of _Host_Frame: the first
                           // frame drawn ends the start-up, and a load once signed on

    // vr_servertick.cpp (svthread1; docs/vr-port/SERVER_THREAD.md): the audit for a server tick on a worker
    // (vr_server_thread_check: the server's state touched outside the tick, the main thread's inside it, by the frame's
    // phase) and the threaded order on the main thread (vr_server_thread 2). Off, each check point tests one int.
    extern int vr_servertick_checking;
    void       VR_ServerTickPhase(const char* phase); // _Host_Frame: the frame's phase (input, commands, screen, ...)
    void       VR_ServerTickBegin(void);              // _Host_Frame: around Host_ServerFrame
    void       VR_ServerTickEnd(void);
    void       VR_ServerAccess(const char* what); // the server's state touched (noted outside the tick)
    void       VR_MainAccess(const char* what);   // the main thread's state or services used (noted inside the tick)
    int        VR_ServerTickDefer(void); // vr_server_thread 2: this frame's last tick and the read after the screen
#define VR_SERVERTICK_PHASE(phase)     \
    do                                 \
    {                                  \
        if (vr_servertick_checking)    \
            VR_ServerTickPhase(phase); \
    } while (0)
#define VR_SERVER_ACCESS(what)      \
    do                              \
    {                               \
        if (vr_servertick_checking) \
            VR_ServerAccess(what);  \
    } while (0)
#define VR_MAIN_ACCESS(what)        \
    do                              \
    {                               \
        if (vr_servertick_checking) \
            VR_MainAccess(what);    \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif // QVR_VR_API_RUNTIME_H
