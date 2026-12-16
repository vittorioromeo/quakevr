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
    void VR_SetHostWorld(struct qmodel_s* world, unsigned flags, int active);
    void VR_ReleaseHostWorld(void);
    int  VR_ReplicaWorldReady(void);
    void VR_SetReplicaWorld(struct qmodel_s* model, unsigned flags, int ready);
#ifdef __cplusplus
}
#endif
