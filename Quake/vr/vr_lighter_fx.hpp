// vr_lighter_fx.hpp -- the pocket lighter's flame. No entry in the general heat-source list.
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Lighter rendering is client-only"
#endif
#pragma once

#include <glm/vec3.hpp>

namespace qvr
{
class SeatCtx;
}
namespace qvr::lighterfx
{
// Once per seat after posing the hands. Hand -1 when loose. False when the local flame went out.
[[nodiscard]] bool update(const SeatCtx& view, int hand, const glm::vec3& wick, const glm::vec3& up, float scale = 1.f);
void               clear(const SeatCtx& view);
// Another player's lit lighter, once per visible player. Only the owner decides if it goes out.
void remote(const SeatCtx& view, int player, const glm::vec3& wick, const glm::vec3& up, float scale = 1.f);
} // namespace qvr::lighterfx
