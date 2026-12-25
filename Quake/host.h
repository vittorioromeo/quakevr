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
*/

#ifndef HOST_H
#define HOST_H

// QVR (depaudit): no SDL_assert.h (SDL_stdinc.h, SDL_config.h: ~20 ms in each of its ~280 files); Host_Error breaks
// with sys.h's Q_TriggerBreakpoint, what SDL_TriggerBreakpoint expands to on these compilers.

// host.c / host_cmd.c: the host's parameters, state and functions (quakedef.h's, includes-1).

#include "q_defs.h"
#include "q_limits.h"
#include "cvar.h"
#include "sys.h"

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct quakeparms_s
    {
        const char* basedir;
        const char* userdir; // user's directory on UNIX platforms.
                             // if user directories are enabled, basedir
                             // and userdir will point to different
                             // memory locations, otherwise to the same.
        const char* exedir;
        int         argc;
        char**      argv;
        int numcpus; // QVR: no membase/memsize: the heap has no size since nohunk (their 0 made the sound 8-bit)
        int errstate;
    } quakeparms_t;

    // the host system specifies the base of the directory tree, the
    // command line parms passed to the program, and the amount of memory
    // available for the program to use

    // QVR: noclip is a property of the current player (CL_NoclipActive).

    //
    // host
    //
    extern quakeparms_t* host_parms;

    extern cvar_t sys_ticrate;
    extern cvar_t sys_nostdout;
    extern cvar_t developer;
    extern cvar_t map_checks;
    extern cvar_t max_edicts; // johnfitz

    extern qboolean host_initialized; // true if into command execution
    extern double   host_frametime;
    extern double   host_netinterval; // QVR: the server's tick (1/72 s; 0: every frame), host.c
    extern cvar_t   host_maxfps;
    extern cvar_t   host_timescale;
    extern cvar_t   host_fixedtick; // QVR
    extern double   host_rawframetime;
    extern byte*    host_colormap;
    extern int      host_framecount; // incremented every frame, never reset
    extern double   realtime;        // not bounded in any way, changed at
                                     // start of every frame, never reset

    void Host_ClearMemory(void);
    void Host_KeepMapModels(void); // QVR
    void Host_ServerFrame(void);
    void Host_InitCommands(void);
    void Host_Init(void);
    void Host_Shutdown(void);
    void Host_Callback_Notify(cvar_t* var); /* callback function for CVAR_NOTIFY */

    FUNC_NORETURN void Host_ReportError(const char* error, ...) FUNC_PRINTF(1, 2);
    FUNC_NORETURN void Host_EndGame(const char* message, ...) FUNC_PRINTF(1, 2);
#ifdef __WATCOMC__
    #pragma aux Host_Error   aborts;
    #pragma aux Host_EndGame aborts;
#endif

#define Host_Error(...)                \
    do                                 \
    {                                  \
        if (Sys_IsDebuggerPresent())   \
            Q_TriggerBreakpoint();     \
        Host_ReportError(__VA_ARGS__); \
    } while (0)

    double   Host_GetFrameInterval(void);
    void     Host_Frame(double time);
    void     Host_Quit_f(void);
    void     Host_ClientCommands(const char* fmt, ...) FUNC_PRINTF(1, 2);
    void     Host_ShutdownServer(qboolean crash);
    qboolean Host_WriteConfiguration(void); // QVR: true when the config and tunables.cfg are on disk as they are now
    qboolean Host_WriteConfigurationToFile(
        const char* name);             // QVR: one config file (vr_config_test: the game folder's, failing on purpose)
    float* Host_ViewFrame(int* index); // QVR: local viewthing preview
    void   Host_ReloadGame(const char* paths, qboolean vrCampaign); // QVR: validated game directories

    // QVR: save comments are internal to pr_edict.c.
    void     Host_WaitForSaveThread(void);
    void     Host_ShutdownSave(void);
    void     Host_ReleaseSaveBuffer(void); // QVR: at a map change, no save being written
    int      Host_SaveBufferBytes(void);   // QVR: vr_memstats
    qboolean Host_IsSaving(void);
    qboolean Host_IsSavingTo(const char* path); // QVR: that save is being written (its file is the one before it)

    // QVR: a skill's name as the skill menu gives it (0 Easy .. 3 Nightmare), any other value as its number.
    const char* Host_SkillName(int level);

    extern int current_skill; // skill level for currently loaded level (in case
                              //  the user changes the cvar while the level is
                              //  running, this reflects the level actually in use)

    extern qboolean isDedicated;


    void Host_InvokeOnMainThread(void (*func)(void* param), void* param);

#ifdef __cplusplus
}
#endif
#endif /* HOST_H */
