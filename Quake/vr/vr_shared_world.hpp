#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server world storage is unavailable on this side of the engine"
#endif
#pragma once
#include "vr_mem_reset.hpp"
#include "vr_replication.hpp"

namespace qvr::seat
{
// Small world values with a common lifetime, cleared on every map/load. Use a named
// mem::Reset instead for ordered teardown or resources requiring custom cleanup.
template <class T, Replication policy, mem::ResetEvent event = mem::ResetEvent::ServerWorld>
class SharedWorld
{
    static_assert(event == mem::ResetEvent::ServerWorld || event == mem::ResetEvent::ClientWorld ||
                      event == mem::ResetEvent::Test,
                  "world state cannot follow an individual seat or connection");
    static_assert(policy == Replication::Authoritative || policy == Replication::Replicated,
                  "world state must declare server authority or replication");
    T          value_{};
    mem::Reset reset_;

public:
    explicit SharedWorld(const char* name) :
        reset_(name, event, mem::ResetPhase::State, mem::Reset::ClearValue{}, value_)
    {
    }
    [[nodiscard]] T& get()
    {
        return value_;
    }
    [[nodiscard]] const T& get() const
    {
        return value_;
    }
};
} // namespace qvr::seat
