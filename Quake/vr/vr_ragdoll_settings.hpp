#pragma once
#include "Zancle/Base/IntTypes.hpp"

namespace qvr::box3d
{
// Whether `model` is the head a ragdoll class's monster throws (h_guard.mdl: the grunt's; vr_ragdoll_settings.cpp ragdollClasses).
[[nodiscard]] bool monsterHead(const char* model);
// What the head `model` weighs as its monster's (its prop's Mass -1, Held Object Offsets): as that head cut off the
// class's ragdoll, the head's 7% of vr_ragdoll_<class>_mass times vr_limbs_mass_scale (limbPiece); 0: not a monster's
// head (estimated).
[[nodiscard]] float headPropMass(const char* model);

namespace detail
{
inline constexpr float headShare = 0.07f;
// Each class can override the global setting. A negative value selects the global default.
enum class Tune : za::U8
{
    Start,
    Mass,
    Friction,
    JointFriction,
    JointStiffness,
    Limits,
    Damping,
    Blast,
    Inherit,
    Count
};

[[nodiscard]] float classSetting(const char* classname, Tune t);
} // namespace detail
} // namespace qvr::box3d
