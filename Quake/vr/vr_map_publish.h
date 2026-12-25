// World lifecycle entry points. Consumers use vr_map_resources.hpp.
#pragma once
#if defined(QVR_CLIENT_TU)
    #error "Client views cannot publish authoritative map state"
#endif
struct qmodel_s;
#ifdef __cplusplus
extern "C"
{
#endif
    // Bound once to process-lifetime fields, never to a player or map allocation.
    void VR_InitHostInfo(void);
    void VR_SetHostWorld(struct qmodel_s* world, unsigned flags, int active);
    void VR_ReleaseHostWorld(void);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
    #include "vr_host_info.hpp"
    #include "vr_host_status.h"
    #include "q_types.h"
namespace qvr::svstatus
{
// Process-lifetime fields only. An edict, client slot or model could be freed during a transition.
struct Source
{
    const int*      capacity{};
    const int*      limit{};
    const char*     name{""};
    const char*     modelName{""};
    const char*     lastSave{""};
    const qboolean* active{};
    const qboolean* paused{};
    const qboolean* stands{};
    const qboolean* noMonsters{};
    const qboolean* changelevelIssued{};
    const double*   time{};
    const int*      edicts{};
    const bool*     vrProgs{};
    Queries         details{};
    vr_death_menu_t death{};
};
void bind(const Source& source);
} // namespace qvr::svstatus
#endif
