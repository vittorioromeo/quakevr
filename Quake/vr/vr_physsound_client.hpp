#pragma once
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Local sound playback belongs to the interactive client"
#endif
#include "vr_physsound.hpp"

namespace qvr::physsound
{
// The client's own impacts (no entity, no network: a crater's rubble, vr_rubble.cpp): `material`'s knock of `weight`
// (0 light, 1 medium, 2 heavy) at `at`, `volume` loud (before vr_physsound), at playback rate `pitch`. localPrecache:
// the recordings found (a map's load: none loads in the middle of a blast).
void localImpact(Material material, int weight, const glm::vec3& at, float volume, float pitch);
void localPrecache();
void registerPreviews();
} // namespace qvr::physsound
