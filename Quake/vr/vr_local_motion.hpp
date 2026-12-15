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
[[nodiscard]] float  shoveSpeed(int seat);
[[nodiscard]] Sample hosted(int seat);
[[nodiscard]] int    activeEntity(int seat);
void                 printStance(int seat);
} // namespace qvr::localmotion
