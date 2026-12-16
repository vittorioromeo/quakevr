#pragma once
#ifdef QVR_SERVER_TU
    #error "Servers cannot publish replica map state"
#endif
struct qmodel_s;
extern "C"
{
    int  VR_ReplicaWorldReady(void);
    void VR_SetReplicaWorld(struct qmodel_s* model, unsigned flags, int ready);
}
