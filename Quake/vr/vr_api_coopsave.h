#pragma once
#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Coop save slots belong to the server"
#endif
#include "vr_api_types.h"
#ifdef __cplusplus
extern "C"
{
#endif
    int  VR_ReadPlayerSave(int slot, int spawned);
    void VR_WritePlayerSave(int slot, int loaded, struct sizebuf_s* msg);
    int  VR_CoopCanKeepClients(void);
    int  VR_CoopPickSlot(const char* name,
                         const char* key,
                         int         islocal); // SV_CheckForNewClients: the slot a new player
                                               // takes (-1: first free, maxclients: no unreserved slot)
    void VR_CoopNoteLeave(
        int slot); // SV_DropClient (B15): a player leaving a coop game in progress: what he has kept for his return by profile
    void VR_CoopRejoinParms(int         slot,
                            const char* name,
                            const char* key); // SV_ConnectClient, a new player: one back by
                                              // game key gets his level-start parms (a respawn's)
    void VR_CoopRejoinSpawn(int slot); // Host_Spawn_f, the parms in the globals: one back by profile gets what he had when he left
    void VR_CoopLevelChangeParms(void); // SV_SaveSpawnparms (a level change): each leaver's level-start parms what he carries into it
    void VR_CoopNoteBots(
        void); // SV_SaveSpawnparms (MP bots): a coop game's bots at a level change: what each has kept by name, as a leaver's
    int VR_CoopBotParms(int slot, const char* name); // QC botcarryparms (FrikBot's BotConnect, after SetNewParms): a
                                                     // bot of that name kept so -> what it had in the parm globals (1)
    void VR_CoopForgetLeavers(void); // Host_ShutdownServer: the leavers' things forgotten (a new game or a load)
#ifdef __cplusplus
}
#endif
