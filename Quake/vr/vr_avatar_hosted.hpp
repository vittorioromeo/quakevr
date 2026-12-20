// Only diagnostic scenes need to manipulate a listen server's avatar.
#pragma once
#include "vr_avatar_probe.hpp"
#include <glm/vec3.hpp>
namespace qvr::avatarhost
{
struct Host
{
    avatar::detail::Hull (&hull)(int seat);
    int (&clearField)();
    void (&place)(int seat, const glm::vec3& origin);
    int (&faceObserver)(int seat, int other, float yaw);
};
} // namespace qvr::avatarhost
