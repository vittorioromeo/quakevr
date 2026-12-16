// Incoming state lives with a server connection, across map changes. Never key it
// by the local view or the current VM. The engine clears a slot on both join and leave.
#pragma once
#if !defined(QVR_SERVER_TU)
    #error "PerConnection belongs to the server"
#endif
#include "vr_mem_reset.hpp"
#include "vr_replication.hpp"
#include "q_types.h"
#include "q_limits.h"
#include "sys.h"

namespace qvr::seat
{
template <class T, Replication policy>
class PerConnection final
{
    static_assert(policy == Replication::Authoritative || policy == Replication::Replicated,
                  "connection state must declare authority or replication");
    T          entries_[MAX_SCOREBOARD]{};
    mem::Reset reset_;

public:
    explicit PerConnection(const char* name) :
        reset_(name, this, [](void* storage, int slot) {
            mem::reconstruct(static_cast<PerConnection*>(storage)->get(slot));
        })
    {
    }
    [[nodiscard]] T& get(int slot)
    {
        if (static_cast<unsigned>(slot) >= MAX_SCOREBOARD)
            Sys_Error("Invalid server slot %d", slot);
        return entries_[slot];
    }
};

// Input edges, timestamps and entity links expire on map changes and save loads,
// even for clients that stay connected. The normal slot reset still handles reuse.
template <class T, Replication policy>
class PerMapConnection final
{
    PerConnection<T, policy> slots_;
    mem::Reset               world_;

public:
    explicit PerMapConnection(const char* name) :
        slots_(name),
        world_(name,
               mem::ResetEvent::ServerWorld,
               mem::ResetPhase::State,
               &slots_,
               [](void* owner)
    {
        auto& slots = *static_cast<PerConnection<T, policy>*>(owner);
        for (int i = 0; i < MAX_SCOREBOARD; ++i)
            mem::reconstruct(slots.get(i));
    })
    {
    }
    [[nodiscard]] T& get(int slot)
    {
        return slots_.get(slot);
    }
};
} // namespace qvr::seat
