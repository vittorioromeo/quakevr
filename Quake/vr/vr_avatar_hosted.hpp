// Synchronous local body observations and scene controls.
#pragma once
#include "vr_playersteps_hosted.hpp"
#include "vr_avatar_probe.hpp"
#include <glm/vec3.hpp>
namespace qvr::avatarhost
{
struct Host
{
    int (&deathDoll)(int player, bool* hidden);
    playersteps::Contact (&contact)(int seat);
    avatar::detail::Hull (&hull)(int seat);
    int (&clearField)();
    void (&place)(int seat, const glm::vec3& origin);
    int (&faceObserver)(int seat, int other, float yaw);
};
} // namespace qvr::avatarhost
