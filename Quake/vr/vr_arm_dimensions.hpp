#pragma once
#include <glm/vec3.hpp>
namespace qvr::bodycal
{
inline constexpr glm::vec3 defaultShoulders{-0.04f, 0.f, 0.f};
}
namespace qvr::avatar
{
inline constexpr float upperArmM = 0.29f, forearmM = 0.26f;
// An arm bone's drawn length (world units) from the model's (`modelLen`: world units at the body's scale): measured
// (`measuredCm` real centimetres; 0: not measured) or the model's times `armLength` (vr_body_arm_length, 0.5..2), the
// tweak (`tweakCm`) on top, at least 5 cm; `cm` the world units of a centimetre. The drawn arms' rule (armLengths) and
// a dead player's ragdoll's (vr_avatar_rig.cpp).
[[nodiscard]] float armBoneLength(float modelLen, float armLength, float measuredCm, float tweakCm, float cm);
} // namespace qvr::avatar
