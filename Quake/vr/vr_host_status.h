#pragma once
#include "vr_map_authority.h"

// Listen host queries for the native menu and controller join flow.
#ifdef __cplusplus
extern "C"
{
#endif
    int         VR_ArenaNoSave(void);
    int         VR_HostCapacity(void);
    int         VR_HostCapacityLimit(void);
    const char* VR_HostMapName(void);
    int         VR_HostHasSave(void);
    const char* VR_HostModelName(void);

    typedef struct
    {
        double      mapTime;
        int         alive;
        int         autoloading;
        const char* cause;
    } vr_death_state_t;
    void VR_DeathNotice(const char* part, int first);

    // Single-player death screen. Bound by the host before the first frame.
    typedef struct
    {
        int (*state)(int seat, vr_death_state_t* out);
        int (*hold)(int hold); // consumes a pending request when holding
        int (*respawn)(void);
        int (*restartQueued)(void);
    } vr_death_menu_t;
    const vr_death_menu_t* VR_DeathMenu(void);
#ifdef __cplusplus
}
#endif
