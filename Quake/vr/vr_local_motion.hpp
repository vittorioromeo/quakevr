// Values copied from a listen server. No client can retain a VM pointer.
#pragma once
#include <glm/vec3.hpp>
namespace qvr::localmotion
{
struct Sample
{
    glm::vec3 origin{}, velocity{}, mins{}, maxs{};
    int       waterLevel{};
    bool      onGround{}, alive{}, noclip{}, valid{}, walking{};
};
// Local seats read the live loopback on demand. No sample is cached
// between input, prediction, physics, or drawing.
struct Host
{
    int (*serverSlot)(int seat);
    Sample (*sample)(int seat);
    float (*shoveSpeed)(int seat);
    int (*activeEntity)(int seat);
    void (*printStance)(int seat);
};
#if defined(QVR_SERVER_TU)
void registerHost();
#else
[[nodiscard]] const Host& host();
#endif
#ifndef QVR_CLIENT_TU
void attachHost(const Host& source);
#endif

// STAT_QVR_MOVESTATE bits 8..15 carry only the normalized contribution
// to the movement vignette. The server still owns the shove physics.
inline constexpr int   shoveShift = 8, shoveMax = 255;
inline constexpr float fullShove = 320.f;
} // namespace qvr::localmotion
