#pragma once
#if defined(QVR_SERVER_TU) || defined(QVR_CLIENT_TU)
    #error "Replicated map storage belongs to shared modules"
#endif
#include "vr_map_authority.h"
#include "vr_mem_reset.hpp"

namespace qvr::mem
{
// One set of derived data for the local server OR the remote replica. A listen
// client's sign-on must never tear down the host's data. Clear runs on the main
// thread and can join readers or advance generation numbers before reuse.
template <class T, void (*Clear)()>
class ReplicatedMap final : public T
{
    Reset host_, replica_;

public:
    explicit ReplicatedMap(const char* hostName, const char* replicaName) :
        host_(hostName, ResetEvent::ServerWorld, ResetPhase::State, Clear),
        replica_(replicaName,
                 ResetEvent::ClientWorld,
                 ResetPhase::State,
                 []
    {
        if (!VR_HostsWorld())
            Clear();
    })
    {
    }
};
} // namespace qvr::mem
