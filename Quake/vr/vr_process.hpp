#pragma once
#if defined(QVR_SERVER_TU) || defined(QVR_CLIENT_TU)
    #error "Process services belong to shared process modules"
#endif

namespace qvr::mem
{
// One address for the duration of this process. No registration, allocation or per-map teardown.
// Only for services common to every world and seat. Each instance needs an ownership review.
template <class T>
struct Process final : T
{
    Process()                          = default;
    Process(const Process&)            = delete;
    Process& operator=(const Process&) = delete;
    using T::operator=;
};
} // namespace qvr::mem
