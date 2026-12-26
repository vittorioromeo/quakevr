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

// vr_api_fs.h -- vr_api.h's fs hooks (includes12: vr_api.h by area; a file includes the areas it
// calls): filesystem, safe mode, run logs, diagnostics.

#ifndef QVR_VR_API_FS_H
#define QVR_VR_API_FS_H

#include "vr_api_types.h"
#include "../q_filefwd.h" // FILE without <stdio.h>

#ifdef __cplusplus
extern "C"
{
#endif

    // Filesystem (common.c).
    void VR_BeforeAddGameDirectory(const char* dir); // start of COM_AddGameDirectory
    void VR_AfterAddGameDirectory(const char* dir);  // end of COM_AddGameDirectory
    void VR_OnGameDirChanged(
        void); // COM_SwitchGame, after Mod_ResetAll and the renderer's reload: caches of models and game files emptied
    int  VR_SkipSearchPath(const char* filename, const char* path); // COM_FindFile: nonzero to skip a search path
    void COM_AddAddonPath(const char* path);
    void VR_AddReliefsPath(
        void); // COM_InitFilesystem: <last basedir>/reliefs (Setup's Dwell/Quoth reliefs) at the bottom of the base search path
    void VR_CheckSpawnCampaignMap(const char* map, int savedCampaign); // SV_SpawnServer: the map against the running
                                                                       // campaign (Host_Error, never a switch)
    void VR_ReloadVRGameKeepCampaign(void); // vr_gamedir.cpp: the game folders rebuilt, the selected campaign kept
    int  VR_QuakeVRMounted(void); // vr_gamedir.cpp: quakevr is on the search path	// common.c: a map package's folder
                                  // on top of the search path (vr_mapinstall.cpp)
    int VR_AddonForMapCommand(const char* map); // Host_Map_f: the map package the map is played from made the active one (0: refused)
    void VR_AddonForSave(const char* text,
                         const char* savepath,
                         const char* map); // Host_Loadgame_f: the save's map package made the active one
    int  VR_SyncFile(FILE* f); // Host_WriteSnapshot: files::syncFile (a file's bytes on the disk before its rename)
    void VR_AddonOnSave(const char* savepath); // Host_Savegame_f: the active map package noted beside the save
    void VR_NoteMapSpawn(const char* map); // SV_SpawnServer: the map and the map package mounted, the crash report's context line
    void VR_SetCrashContext(const char* what); // vr_crash.cpp: that line (qvr_crash.txt's second)
    void VR_SetCrashGpu(const char* line); // vr_crash.cpp: GL_Init: the GPU, its driver's GL version and the safe mode, the report's "GPU:" line
    void VR_SetCrashVr(const char* line); // vr_crash.cpp: the OpenXR backend: the runtime, its version, the headset,
                                          // the API layers, the step; the report's "VR:" line
    // The renderer's start-up breadcrumbs and safe mode (vr_glsafe.cpp; archive/ROUND21.md "AMD start-up crash").
    enum
    {
        VR_GLSAFE_EXTRAS       = 1 << 0, // the device's optional extensions and the second queue (qvk_init_desc.plain)
        VR_GLSAFE_PIPELINES    = 1 << 1, // the pipelines' file of the last runs read (qvk_init_desc.fresh)
        VR_GLSAFE_MSAA         = 1 << 2, // multisampled scene targets
        VR_GLSAFE_SHADOW_ATLAS = 1 << 3  // the shadow atlas above 4096
    };
    enum // pcopt: the ES profile's program forms the PC takes too (vr_gl_pc_forms' bits; VR_GLLiteForms)
    {
        VR_GL_PCFORM_MODELS      = 1 << 0, // the models' plain, gore and skin forms (vr_gl_alias_plain/gore/skin)
        VR_GL_PCFORM_PLAINLIGHTS = 1 << 1, // the plain lights' loop while no light is shadowed (vr_gl_lights_plain)
        VR_GL_PCFORM_UNLIT       = 1 << 2, // the unlit world and its split by surface (vr_gl_world_unlit)
        VR_GL_PCFORM_LITEWORLD   = 1 << 3 // the lite world: the settings' dead features compiled out (vr_gl_world_lite)
    };
#define VR_GL_PCFORM_UNLIT_BIT \
    (1 << 30) // VR_GLESWorldLite's bit on the PC: the unlit world's programs made (gl_shaders.c)
#define VR_GL_LITE_MEDIUMP_BIT \
    (1 << 6) // VR_GLESWorldLite's bit under the ES profile: colours and light terms at medium precision (vr_gl_mediump)
#define VR_GL_LITE_NOFB_BIT (1 << 29) // ... the models' variant without the fullbright read (vr_gl_alias_nofb)
#define VR_GL_LITE_FLAT_BIT (1 << 30) // ... and the one without the dynamic lights' loop (vr_gl_alias_flat)
    int VR_GLLiteForms(int part); // vr_glsafe.cpp: nonzero: the program forms of `part` (VR_GL_PCFORM_*) in use (ES: all)
#define VR_ALIAS_GORE_NEEDS \
    (4 | 8) // C4x: the features the models' gore form keeps (wounds and the wet coat, dents: vr_api_render.h VR_AliasPlainNeeds' bits)
#define VR_ALIAS_SKIN_NEEDS \
    (1 | 4 | 8)                 // C4y: ... and its skin form (skin tone, gloves, nails too: your body, bare hands)
    int VR_GLESWorldLite(void); // vr_glsafe.cpp: the world programs' lite form under the ES profile (bits: 1 no parallax, 2 no carved decals; 0 the whole)
    void VR_GLStartupCrashed(
        void); // the crash handler: "== crashed" in startup_steps.log while the game starts (the next start's safe mode)
    void VR_GLStep(const char* fmt, ...) FUNC_PRINTF(1, 2); // a breadcrumb, before the GL call it names: the crash
                                                            // report's last steps; startup_steps.log while the game starts
    int VR_GLRecentSteps(char* out, int outSize, int count); // vr_crash.cpp: the last `count` breadcrumbs, a line each; how many
    // Every run's logs (vr_runlogs.cpp): <game folder>/logs/<date>_<time>/, the last 5 runs kept; the bug report.
    void VR_LogsBegin(void); // Host_Init after the filesystem: the run's folder, console.log; -bugreport: the report made, exit
    void VR_LogsEnd(void);                    // Host_Shutdown: the OpenXR messages' summary
    void VR_LogsSystemLine(const char* line); // a line of the run's system.txt (the GPU, the runtime)
    int  VR_TerminalFd(int fd); // Linux: the terminal's stdout (1) / stderr (2) while the OpenXR loader's output is
                                // caught, else -1 (vr_xr_runtime.cpp; signal-safe)
    void VR_LogsIncident(
        const char* what);  // a VR start failed, a runtime crash caught, the game crashed: the runtimes' logs copied in
    void VR_LogsInit(void); // VR_ServerInit: bugreport
    // Diagnostics mode (vr_diagnostics.cpp): -diagnostics or vr_diagnostics 1.
    void VR_DiagnosticsBegin(void); // Host_Init after the filesystem (-diagnostics), VID_Init (vr_diagnostics): the folder made
    void VR_DiagnosticsOwnOutput(int on); // Sys_Printf around its OutputDebugString
    int  VR_DiagnosticsOn(void);          // nonzero: diagnostics mode this run
    void VR_DiagnosticsVulkan(unsigned type, unsigned id, unsigned severity, const char* name, const char* message);
    void VR_DiagnosticsXr(
        const char* severity,
        const char* messageId,
        const char* function,
        const char* message); // an OpenXR debug message (any thread): the run's openxr_debug.log (vr_runlogs.cpp)
    void        VR_DiagnosticsNote(const char* line); // a line of the backend's in openxr_debug.log (vr_runlogs.cpp)
    void        VR_DiagnosticsEnd(int crashed); // Host_Shutdown (0), the crash handler (1): summaries, the logs copied
    void        VR_DiagnosticsInit(void);       // VR_ServerInit: vr_diagnostics_status
    void        VR_GLStartupBegin(void);   // VID_Init, before the window: the last start's log read, safe mode decided
    int         VR_GLSafeOff(int feature); // nonzero: VR_GLSAFE_* off this run (safe mode; logged once)
    int         VR_GLSafeMode(void);       // nonzero: safe mode this run
    const char* VR_GLSafeDescribe(void);   // "off", "on (-glsafe)", ...
    void        VR_GLFrame(void);          // GL_EndRendering, before the swap
    void        VR_GLMapSpawned(const char* map);       // VR_NoteMapSpawn
    void        VR_GLStartupShutdown(int error);        // Host_Shutdown: the start-up's log ended (a quit, an error)
    void        VR_GLSafeInit(void);                    // VR_ClientInit: vr_glsafe_retry, vr_glsafe_status
    const char* VR_AndroidStart(int argc, char** argv); // main, first: on Android (or -fakeandroid on the PC) the base
                                                        // folder and the crash reports' folder (<base>/quakevr/crash;
                                                        // the handler: vr_crash.cpp's); the base folder to use, or NULL
                                                        // (vr_android.cpp; QUEST_OPTIMISATIONS.md C2c, C3)
    int  VR_Android(void); // nonzero: an Android build, or the PC's fake-Android mode (-fakeandroid, QVR_FAKE_ANDROID)
    void VR_AndroidDataCheck(void); // Host_Init: the game data's version stamp (quakevr/data_version.txt, Setup's)
                                    // against the app's, a warning if not (vr_android.cpp)
    void VR_AndroidDataNote(void);  // ... that warning again (Host_Error: missing files are its likely cause)
    const char* VR_AndroidDataNotice(void); // ... its centre print, once (null: none; vr_progs_client.cpp VR_ShowLoadNotice)
    void VR_AndroidQuitBound(void); // Host_Shutdown on Android, once the config and the save are written: the rest
                                    // bounded (a watchdog ends the process 2.5 s on: vr_android.cpp)
    void VR_AndroidLog(const char* text); // Sys_Printf on Android: the console's text into logcat, a line a message (vr_android.cpp)
    const char* VR_StandaloneFirstPreset(
        void); // Android's first run: the Standalone level of the headset's chip, as a command (vr_gfxpresets.cpp)
    int VR_AndroidFirstRun(void); // Host_Init's end: nonzero on Android's first run (no config in the game folder yet):
                                  // VR_StandaloneFirstPreset's follows quake.rc
    int VR_HideMirror(void); // nonzero: -hidemirror (old name -vr-hide-mirror): no desktop window, always "focused" (a
                             // standalone headset's, the Steam Frame's; vr_main.cpp)
    int VR_Unattended(void); // nonzero: -unattended (old name -vr-unattended): nobody wears the headset (its presence
                             // sensor ignored; the Quest's unmanned runs)
    int VR_ChildProcesses(void);    // nonzero: processes of our own may start (relighting's light, the motion review's
                                    // evaluation copy); 0 on Android (and -fakeandroid)
    void     VR_AndroidInit(void);  // VR_ServerInit: vr_android_test
    void     VR_SimdTestInit(void); // VR_ServerInit: vr_simd_test (vr_simd_test.cpp)
    unsigned VR_DescribeCallers(char* out,
                                int   outSize,
                                int   skip,
                                int   depth); // vr_crash.cpp: the caller's stack as one line ("fn (file.c:12) < caller
                                              // ..."); a hash of it (0: none; not Windows)
    int VR_ModelReplacementOk(
        const char* name,
        const char* md5mesh); // loadMd5Replacement: 0 refuses a jointed hand the rig can't use (vr_handrig.cpp)
    char* VR_ModelReplacementExtend(const char* name,
                                    const char* md5mesh); // ... then the file to load instead (VR_HeapFree it), or NULL:
                                                          // the jointed hand's with its gloves' shells (vr_handrig.cpp gloveShells)
    void VR_AliasPosesLoaded(const char*        name,
                             void*              aliashdr,
                             const stvert_t*    stverts,
                             const dtriangle_t* tris,
                             trivertx_t**       poses); // Mod_LoadAliasModel, after the frames

#ifdef __cplusplus
}
#endif

#endif // QVR_VR_API_FS_H
