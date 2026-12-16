#pragma once
#include "vr_map_authority.h"

// Listen host queries for the native menu and controller join flow.
#ifdef __cplusplus
extern "C"
{
#endif
    int         VR_HostCapacity(void);
    int         VR_HostCapacityLimit(void);
    const char* VR_HostMapName(void);
    int         VR_HostHasSave(void);

    typedef struct
    {
        double      mapTime;
        int         alive;
        int         autoloading;
        const char* cause;
    } vr_death_state_t;
    void VR_DeathNotice(const char* part, int first);

    int VR_DeathMenuState(int seat, vr_death_state_t* out);
    int VR_DeathMenuHold(int hold); // consumes a pending request when holding
    int VR_DeathMenuRespawn(void);
    int VR_DeathMenuRestartQueued(void);
#ifdef __cplusplus
}
#endif
