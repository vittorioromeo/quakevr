#pragma once
#if !defined(QVR_SERVER_TU)
    #error "Server counters belong to the server"
#endif

namespace qvr::mem
{
// Diagnostics sampled by difference across maps and loads. No setter or reference
// to the count. Gameplay state lives in a world or on a connection.
class ServerCounter final
{
    unsigned count_{};

public:
    ServerCounter()                                = default;
    ServerCounter(const ServerCounter&)            = delete;
    ServerCounter& operator=(const ServerCounter&) = delete;
    void           record()
    {
        ++count_;
    }
    [[nodiscard]] int value() const
    {
        return static_cast<int>(count_);
    }
};
} // namespace qvr::mem
