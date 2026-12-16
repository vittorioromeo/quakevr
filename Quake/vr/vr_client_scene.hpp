#pragma once
#if !defined(QVR_CLIENT_TU)
    #error "Client scene data belongs to a client module"
#endif
#include "vr_mem_reset.hpp"
namespace qvr::mem
{
// Presentation state indexed by world entity, common to all local views. A seat joining
// or leaving cannot reset it. Reconstruct in place when client entity numbers are reused.
template <class T>
class ClientScene final
{
    T     value_{};
    Reset reset_;

public:
    explicit ClientScene(const char* label) noexcept :
        reset_(label, ResetEvent::ClientWorld, ResetPhase::State, Reset::ClearValue{}, value_)
    {
    }
    ClientScene(const ClientScene&)            = delete;
    ClientScene& operator=(const ClientScene&) = delete;
    T&           get()
    {
        return value_;
    }
    void clear()
    {
        reconstruct(value_);
    }
};
} // namespace qvr::mem
