#pragma once
#if !defined(QVR_CLIENT_TU)
    #error "Client measurements belong to a client module"
#endif
#include "Zancle/Trait/IsTriviallyCopyable.hpp"

namespace qvr::mem
{
// Totals across rendered frames and maps until explicitly sampled or reset.
// No entity references, per-view state or inputs to simulation.
template <class T>
class ClientMetrics final : public T
{
    static_assert(za::isTriviallyCopyable<T>);

public:
    ClientMetrics()                                = default;
    ClientMetrics(const ClientMetrics&)            = delete;
    ClientMetrics& operator=(const ClientMetrics&) = delete;
    void           clear()
    {
        static_cast<T&>(*this) = T{};
    }
};
} // namespace qvr::mem
