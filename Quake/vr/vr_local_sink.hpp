#pragma once
#include "Zancle/Trait/IsTriviallyCopyable.hpp"

namespace qvr::seat
{
// Process-lifetime notification target for a listen client. No queues, no reply path.
// A dedicated host leaves the target empty. Copy the function table once at startup.
template <class T>
class LocalSink
{
    static_assert(za::isTriviallyCopyable<T>, "LocalSink must be a non-owning callback table");
    T    target_{};
    bool attached_{};

public:
    void attach(const T& target)
    {
        target_   = target;
        attached_ = true;
    }
    [[nodiscard]] const T* get() const
    {
        return attached_ ? &target_ : nullptr;
    }
};
} // namespace qvr::seat
