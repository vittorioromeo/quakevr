#pragma once
#if !defined(QVR_CLIENT_TU)
    #error "Device resources belong to a client module"
#endif
namespace qvr::mem
{
// One physical device shared by the rendered views. Never store seat or gameplay state here.
template <class T>
struct Device final : T
{
    Device()                         = default;
    Device(const Device&)            = delete;
    Device& operator=(const Device&) = delete;
};
} // namespace qvr::mem
