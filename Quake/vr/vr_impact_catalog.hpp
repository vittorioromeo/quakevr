// Shared by server precaching and client-only debris playback.
#pragma once
#include "vr_physsound.hpp"

namespace qvr::physsound
{
struct Set
{
    const char* files[5];
    int         count;
};

constexpr int       materialCount = static_cast<int>(Material::Count);
extern const Set    impactSets[materialCount][3];
extern const float  materialGain[materialCount];
[[nodiscard]] float master();
} // namespace qvr::physsound
