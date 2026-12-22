#pragma once
#include "vr_api_types.h"
#include "cfgtext.h"
#ifdef __cplusplus
extern "C"
{
#endif
    void VR_ConfigMergeOthers(const char* path); // Host_WriteConfigurationToFile, the game folder's config: another
                                                 // copy's changes in it kept (vr_cvars.cpp)
    void VR_ConfigNoteWrite(
        void); // Host_WriteConfigurationToFile, the game folder's config: its settings as just written (kept for VR_ConfigWritten)
    void VR_ConfigNoteLive(void); // ... and as they are once it is built (the test scene's swapped back), for VR_ConfigWritten
    void VR_ConfigWritten(const char* path); // and after writing it (in place: not after a failed write)
    // Host_WriteConfigurationToFile (leftovers1203; vr_configsave.cpp): a config's text in memory, then written whole
    // through a temporary file replacing the old in one step, at once or, during a Save Default, on a job (then
    // nonzero: on its way). Prints "Wrote <name>." (or why not) once written; frees `text`.
    cfgtext_t* VR_CfgTextNew(void);
    int        VR_ConfigFileWrite(cfgtext_t* text, const char* name, const char* path, int mainconfig);
    // Host_WriteConfiguration (quit), a game change (`review` 0: the review file left to its frames): a Save Default
    // under way finished now
    void VR_ConfigSaveWait(int review);
    int  VR_ConfigSaves(const struct cvar_s* var); // Cvar_WriteVariables, an archived cvar: nonzero if the config gets
                                                   // its line (a vr_ one only if changed from its default)
    void VR_ServerRulesConfigWrite(
        int begin); // around Cvar_WriteVariables: a remote server's rules written as the player's own (vr_serverrules.cpp)
    void VR_ServerRulesLeft(void); // CL_Disconnect: a remote server's rules no longer govern: the player's own back;
                                   // CL_StopPlayback: what a demo's text set too (vr_serverrules.cpp)
    void VR_ScenarioConfigWrite(
        int begin); // around Cvar_WriteVariables: a test scene's settings written as they were before it (vr_scenario.cpp)
    const struct cvar_s* VR_TunableFind(const char* name); // Cvar_VariableValue/String, a name not found: a tuning
                                                           // constant's stand-in (vr_tunables.inc), or NULL
    int VR_TunableSetVar(struct cvar_s* var,
                         const char*    value); // Cvar_SetQuick, a cvar never registered: nonzero if it is a tuning
                                                // constant's stand-in, now set (a Tunables page row; vr_tunables.cpp)
    int VR_TunablesWrite(void); // Host_WriteConfiguration: tunables.cfg, the tuning constants set off their defaults (a
                                // development build); 0 when a write failed
    int VR_TunableCommand(
        void); // Cmd_ExecuteString, an unknown name: a tuning constant typed bare ("vr_x 0.2" sets, "vr_x" shows); nonzero if it was one
    int  VR_IsTunable(const char* name); // Cvar_Set's miss: nonzero if name is a tuning constant (a development build)
    int  VR_TunableSetByName(const char* name, const char* value); // the game code's tune_set: nonzero if set
    void VR_TunableTabList(const char* partial); // BuildTabList: the tuning constants matching partial
    int  VR_RetiredCvar(const char* name); // Cmd_ExecuteString, an unknown name: nonzero if it is a removed Quake VR
                                           // setting (a config's stale line, ignored quietly)
    const char* VR_CvarAlias(const char* name); // Cvar_FindVar, a name not found: a renamed setting's new name
                                                // (vr_carry_throw_inherit: vr_throw_inherit), or NULL
    struct cvar_s* VR_CvarStandIn(
        const char* name); // Cvar_FindVar, a name not found nor renamed: a data table value's stand-in by its old cvar
                           // name (vr_wofs_<key>_NN, vr_prop_<key>_NN: quakevr/data/weapons.txt, props.txt), or NULL
    int VR_StandInSet(struct cvar_s* var,
                      const char*    value); // Cvar_SetQuick, a cvar never registered nor a tuning constant's:
                                             // nonzero if it is a data table value's stand-in, now set
    void VR_ConfigWriteTables(cfgtext_t* f); // Cvar_WriteVariables, last: the data tables' values changed from their data
                                             // files (`vr_wofs_<key>_NN "value"`, `vr_prop_<key>_NN "value"` lines)
#ifdef __cplusplus
}
#endif
